/*
 * TITLE: OEM_PMIC_UPDATE.C - charger ic control routine
 *
 * Copyright (c) 2023- , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

/* Include all header file */
#include "..\include.h"
#include "oem_include.h"
#include "oem_pmic_mps_CPU.h"
#include "oem_pmic_mps_CPU_reg.h"

#if (PMIC_FW_UPDATE_MPS_CPU)

#define MPS_RamDebug(x)			//RamDebug(x)

UINT8 Get_MPS_CPU_Table_Index(void)
{
	UINT8 index;
#ifdef PMIC_MPS_2825
	index = u8PMIC_MPS_Id;
#else /* PMIC_MPS_2900 */

	switch (u8Board_Id)
	{
	case ARL_H_GN21_145W_4PHASE:
		index = 0;		/* 0 - G3T 4 Phase */
		break;

	case ARL_H_GN22_100W:
		index = 1;		/* 1 - G3U */
		break;

	case ARL_H_GN21_145W_5PHASE:
	case ARL_H_GN22_145W_5PHASE:
		index = 2;		/* 2 - G3T 5 Phase */
		break;

	default:
		index = 0xFF;	/* No support */
		break;
	}

#endif

	if ((u8MPS_CPU_Force_Index & 0xA0) == 0xA0)
	{
		index = (u8MPS_CPU_Force_Index & 0x0F);
	}

	return index;
}

UINT16 Get_MPS_CPU_CMD_Index(UINT8 PageCnt, UINT8 Cmd)
{
	MP2900_update *Update_Table;
	UINT16 i, u16Table_Size;
	UINT8 u8Table_Index;
	u8Table_Index = Get_MPS_CPU_Table_Index();
	Update_Table = (MP2900_update *)MPS_CPU_All_Table[u8Table_Index];
	u16Table_Size = MPS_CPU_All_Table_Size[u8Table_Index];

	for (i = 0; i < u16Table_Size; i++)
	{
		if (Update_Table[i].Reg == Cmd)
		{
			if (PageCnt == 0)
			{
				return i;
			}
			else
			{
				PageCnt--;
			}
		}
	}

	return 0xFF;	/* no found */
}

UINT8 MPS_Set_Page(UINT8 PageNo)
{
	UINT8 u8Retry = 0;
	I2C_WR_BUFFER[0] = 0x00;		/* Command Code */
	I2C_WR_BUFFER[1] = PageNo;

	do
	{
		DelayXms(1);

		if (I2CCompatibleWrite2Read(MPS_VR_SMBusCh, MP2900_Addr, 2, I2C_WR_BUFFER, 0, 0))
		{
			return TRUE;
		}
		else
		{
			u8Retry++;
		}
	}
	while (u8Retry < 3);

	return FALSE;
}

UINT8 MPS_Write_Reg(UINT8 Cmd, UINT8 ByteCount, UINT8 LowByte, UINT8 HighByte)
{
	UINT8 u8Retry = 0;
	I2C_WR_BUFFER[0] = Cmd;		/* Command Code */

	if (ByteCount == 0x02)
	{
		I2C_WR_BUFFER[1] = LowByte;
		I2C_WR_BUFFER[2] = HighByte;
	}
	else if (ByteCount == 0x01)
	{
		I2C_WR_BUFFER[1] = LowByte;
	}

	do
	{
		DelayXms(1);

		if (I2CCompatibleWrite2Read(MPS_VR_SMBusCh, MP2900_Addr, (ByteCount+1), I2C_WR_BUFFER, 0, 0))
		{
			return TRUE;
		}
		else
		{
			u8Retry++;
		}
	}
	while (u8Retry < 3);

	return FALSE;
}

UINT8 MPS_Read_Reg(UINT8 Cmd, UINT16 *Data, UINT8 ByteCount)
{
	UINT8 u8Retry = 0;
	I2C_RD_BUFFER[0] = 0x00;	/* Clear Read Buffer */
	I2C_RD_BUFFER[1] = 0x00;
	I2C_WR_BUFFER[0] = Cmd;		/* Command Code */

	do
	{
		DelayXms(1);

		if (I2CCompatibleWrite2Read(MPS_VR_SMBusCh, MP2900_Addr, 1, I2C_WR_BUFFER, ByteCount, I2C_RD_BUFFER))
		{
			*Data = I2C_RD_BUFFER[0];

			if (ByteCount > 1)
			{
				*Data = *Data | (I2C_RD_BUFFER[1] << 8);
			}

			return TRUE;
		}
		else
		{
			u8Retry++;
		}
	}
	while (u8Retry < 3);

	return FALSE;
}

void MPS_CPU_Update_Function(void)
{
	MP2900_update *Update_Table;
	UINT16 u16Table_Size, u16Status, u16MPS_PW, u16MPS_PW_R;
	UINT8 u8Table_Index, u8Result;
	UINT8 u8ID1_Index, u8ID2_Index, u8ID3_Index;
	UINT8 retry_All = 0;
	UINT8 u8Lock_Retry = 0;
	UINT8 u8Check_CRC_Fail = 0;
	UINT8 u8Checksum_Fail = 0;
	UINT8 u8Force_Update = FALSE;

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
	{
		u8Table_Index = Get_MPS_CPU_Table_Index();

		/* Early return for no found MPS table index or no support Board_ID */
		if (u8Table_Index == 0xFF)
		{
			MPS_RamDebug(0x99);
			MPS_RamDebug(0x0F);
			return;
		}

		Update_Table = (MP2900_update *)MPS_CPU_All_Table[u8Table_Index];
		u16Table_Size = MPS_CPU_All_Table_Size[u8Table_Index];
		u8MPS_CPU_Update_Step = MPS_Get_IC_ID;

		if (IS_MASK_SET(u8MPS_CPU_MSIC, MPS_CPU_Force_Update))
		{
			CLEAR_MASK(u8MPS_CPU_MSIC, MPS_CPU_Force_Update);
			//u8MPS_CPU_Update_Step = MPS_Get_IC_ID;
			u8Force_Update = TRUE;
		}

		SET_MASK(u8RTM_EVENT, stop_smbus);	/* Avoid SMbus cmd overlap */
		GPU_FW_ON();						/* Need GPU_FW_EC turn to high to perform update FW */

		/* 10. Restore waiting time MTP -> RAM (3ms) */
		//Delay1MS(5);	/* Delay 5ms */
		while (u8MPS_CPU_Update_Step != MPS_Update_Done)
		{
			switch (u8MPS_CPU_Update_Step)
			{
			case MPS_Get_IC_ID:
				u8Result = FALSE;
				u8MPS_CPU_Fail_Status = 0;

				/* Set to Page 0 */
				if (MPS_Set_Page(MPS_PAGE0))
				{
					/* Get 0x77 CHECK_SUM_USER (WORD) */
					if (MPS_Read_Reg(MPS_CHECK_SUM_USER, &u16MPS_CPU_Checksum, MPS_WORD))
					{
						/* Get 0x92 VENDOR_ID_PRODUCT_ID (WORD) */
						if (MPS_Read_Reg(MPS_VENDOR_ID, &u16MPS_CPU_Device_ID, MPS_WORD))
						{
							/* Get 0x93 PRODUCT_DATA_CODE (WORD) */
							if (MPS_Read_Reg(MPS_CONFIG_ID, &u16MPS_CPU_Config_ID, MPS_WORD))
							{
								/* Get 0x94 BIT[7:0] LOT_CODE_VR */
#ifdef PMIC_MPS_2825
								if (MPS_Set_Page(MPS_PAGE1))
								{
									if (MPS_Read_Reg(MPS_VERSION_ID, &u16MPS_CPU_Version_ID, MPS_WORD))
									{
										u8Result = TRUE;
										u16MPS_CPU_Version_ID = (u16MPS_CPU_Version_ID & 0x00FF);
									}
								}

								//MPS_Set_Page(MPS_PAGE0)
#else /* PMIC_MPS_2900 */

								if (MPS_Read_Reg(MPS_VERSION_ID, &u16MPS_CPU_Version_ID, MPS_WORD))
								{
									u8Result = TRUE;
									u16MPS_CPU_Version_ID = (u16MPS_CPU_Version_ID & 0x00FF);
								}

#endif
							}
						}
					}
				}

				/* SMBUS Fail */
				if (u8Result == FALSE)		// FAULT TEST OK
				{
					MPS_RamDebug(0x28);
					MPS_RamDebug(0xF0);
					u8MPS_CPU_Fail_Status = Err_SMBUS_Fail_0;
					u8MPS_CPU_Update_Step = MPS_Update_Done;
				}
				else
				{
					u8ID1_Index = Get_MPS_CPU_CMD_Index(MPS_PAGE0, MPS_VENDOR_ID);
					u8ID2_Index = Get_MPS_CPU_CMD_Index(MPS_PAGE0, MPS_CONFIG_ID);
					u8ID3_Index = Get_MPS_CPU_CMD_Index(MPS_PAGE1, MPS_VERSION_ID);

					if ((u8ID1_Index != 0xFF) && (u8ID2_Index != 0xFF) && (u8ID3_Index != 0xFF))
					{
						u16MPS_CPU_Device_ID_Tbl = (Update_Table[u8ID1_Index].H_Byte << 8) + Update_Table[u8ID1_Index].L_Byte;
						u16MPS_CPU_Config_ID_Tbl = (Update_Table[u8ID2_Index].H_Byte << 8) + Update_Table[u8ID2_Index].L_Byte;
						u16MPS_CPU_Version_ID_Tbl = (UINT16)Update_Table[u8ID3_Index].L_Byte;
						u16MPS_CPU_Checksum_Tbl = MPS_CPU_All_Table_Checksum[u8Table_Index];
						u8MPS_CPU_Update_Step = MPS_Check_Device_ID;
					}
					else
					{
						MPS_RamDebug(0x28);
						MPS_RamDebug(0xF1);
						u8MPS_CPU_Fail_Status = Err_No_Found_Table_Index;
						u8MPS_CPU_Update_Step = MPS_Update_Done;
					}
				}

				break;

			case MPS_Check_Device_ID:
				/* 4. Device ID Match? */
#ifdef PMIC_MPS_2825
#ifdef PMIC_MPS_2825F_A
				if ((u16MPS_CPU_Device_ID_Tbl & 0xFF00) == (u16MPS_CPU_Device_ID & 0xFF00)
						|| (0x7A00) == (u16MPS_CPU_Device_ID & 0xFF00) //Support 2825F flash 2825A
				   )
#else
				if ((u16MPS_CPU_Device_ID_Tbl & 0xFF00)== (u16MPS_CPU_Device_ID & 0xFF00))
#endif
				{
					u8MPS_CPU_Update_Step = MPS_PW_Unlock;
				}
				else
#else /* PMIC_MPS_2900 */
				if (u16MPS_CPU_Device_ID_Tbl == u16MPS_CPU_Device_ID)
				{
					u8MPS_CPU_Update_Step = MPS_Check_CRC_Fault;
				}
				else
#endif
				{
					/* Fault 1: The fault1 means the configure file is not matching the chip.
					 * User need check if the configure file is correct. */
					MPS_RamDebug(0x28);
					MPS_RamDebug(0xF2);
					u8MPS_CPU_Fail_Status = Err_DeviceID_Not_Match;
					u8MPS_CPU_Update_Step = MPS_Update_Done;
				}

				break;

			case MPS_Check_CRC_Fault:
				u8Result = FALSE;
				u16Status = 0;

				/* 11. Check If CRC Fault? */
				/* Set to Page 0 */
				if (MPS_Set_Page(MPS_PAGE0))
				{
					/* Get 0x7E STATUS_CML (WORD) */
					if (MPS_Read_Reg(MPS_STATUS_CML, &u16Status, MPS_WORD))
					{
						u8Result = TRUE;
						/* BIT4: MTP_CRC ERROR - Indicates the status of the CRC error during an MTP communication flag. */
#ifdef PMIC_MPS_2825

						if (IS_MASK_SET(u16Status, BIT(2)))
						{
							/* Page0 Clear Fault (03h) */
							u8MPS_CPU_Update_Step = MPS_Clear_Fault;		// FAULT CHECK OK REWRITE ONEC
						}
						else
#else /* PMIC_MPS_2900 */
						if (IS_MASK_SET(u16Status, BIT(4)))
						{
							/* Page0 Clear Fault (03h) */
							u8MPS_CPU_Update_Step = MPS_Clear_Fault;		// FAULT CHECK OK REWRITE ONEC
						}
						else
#endif
						{
							u8MPS_CPU_Update_Step = MPS_Check_Others_ID;
						}
					}
				}

				/* SMBUS Fail */
				if (u8Result == FALSE)
				{
					MPS_RamDebug(0x28);
					MPS_RamDebug(0xF3);
					u8MPS_CPU_Fail_Status = Err_SMBUS_Fail_2;
					u8MPS_CPU_Update_Step = MPS_Update_Done;
				}

				break;

			case MPS_Check_Others_ID:
				if ((u16MPS_CPU_Config_ID_Tbl == u16MPS_CPU_Config_ID)
						&& (u16MPS_CPU_Version_ID_Tbl == u16MPS_CPU_Version_ID)
						&& (u8Force_Update == FALSE))
				{
					u8MPS_CPU_Update_Step = MPS_Check_Checksum;
				}
				else
				{
#ifdef PMIC_MPS_2825
					u8MPS_CPU_Update_Step = MPS_Write_Data;
#else	/* PMIC_MPS_2900 */
					u8MPS_CPU_Update_Step = MPS_PW_Unlock;
#endif
				}

				break;

			case MPS_PW_Unlock:
				u8Result = FALSE;
				u16MPS_PW = MPS_DEFAULT_PW;		/* Password = 0x00A5 */

				/* Set to Page 0 */
				if (MPS_Set_Page(MPS_PAGE0))
				{
					if (MPS_Write_Reg(MPS_MFR_INPUT_PW, MPS_WORD, (UINT8)(u16MPS_PW & 0xFF), (UINT8)(u16MPS_PW >> 8)))
					{
						u8Result = TRUE;
#ifdef PMIC_MPS_2825
						u8MPS_CPU_Update_Step = MPS_Check_CRC_Fault;
#else /* PMIC_MPS_2900 */
						u8MPS_CPU_Update_Step = MPS_Write_Data;
#endif
					}
				}

				/* SMBUS Fail */
				if (u8Result == FALSE)
				{
					MPS_RamDebug(0x28);
					MPS_RamDebug(0xF4);
					u8MPS_CPU_Fail_Status = Err_SMBUS_Fail_4;
					u8MPS_CPU_Update_Step = MPS_Update_Done;
				}

				break;

			case MPS_Write_Data:
				do
				{
					if (MPS_CPU_Update_Write() == 1)
					{
						retry_All++;		  //if write data fail will update again
					}
					else
					{
						u8MPS_CPU_Update_Step = MP2900_Check_CRC_Fault_1;
						break;
					}
				}
				while (retry_All <= 2); //total retry 3 times

				if (retry_All >= 3)
				{
					MPS_RamDebug(0x28);
					MPS_RamDebug(0xF5);
					u8MPS_CPU_Fail_Status = Err_Write_Fail;			// FAULT CHECK OK
					u8MPS_CPU_Update_Step = MPS_Update_Done;
				}

				break;

			case MP2900_Check_CRC_Fault_1:
				u8Result = FALSE;
				u16Status = 0;

				/* 11. Check If CRC Fault? */
				/* Set to Page 0 */
				if (MPS_Set_Page(MPS_PAGE0))
				{
					/* Get 0x7E STATUS_CML (WORD) */
					if (MPS_Read_Reg(MPS_STATUS_CML, &u16Status, MPS_WORD))
					{
						u8Result = TRUE;

						/* BIT4: MTP_CRC ERROR - Indicates the status of the CRC error during an MTP communication flag. */
						if (IS_MASK_SET(u16Status, BIT(4)))
						{
							/* Page0 Clear Fault (03h) */
							/* If CRC fault, retry one time */
							if (u8Check_CRC_Fail == 0)
							{
								Delay1MS(2);
								u8Check_CRC_Fail++;
								u8MPS_CPU_Update_Step = MPS_Clear_Fault;
							}
							else
							{
								/* Fault 2: The chip is failed to record the correct configuration into the MTP. */
								MPS_RamDebug(0x28);
								MPS_RamDebug(0xF6);
								u8MPS_CPU_Fail_Status = Err_Check_CRC_Fail;		// FAULT CHECK OK
								u8MPS_CPU_Update_Step = MPS_Update_Done;
							}
						}
						else
						{
							u8MPS_CPU_Update_Step = MPS_Check_Checksum;
						}
					}
				}

				/* SMBUS Fail */
				if (u8Result == FALSE)
				{
					MPS_RamDebug(0x28);
					MPS_RamDebug(0xF7);
					u8MPS_CPU_Fail_Status = Err_SMBUS_Fail_6;
					u8MPS_CPU_Update_Step = MPS_Update_Done;
				}

				break;

			case MPS_Check_Checksum:
				u8Result = FALSE;

				/* 12. Checksum match? */
				/* Set to Page 0 */
				if (MPS_Set_Page(MPS_PAGE0))
				{
					/* Get 0x77 CHECK_SUM_USER (WORD) */
					if (MPS_Read_Reg(MPS_CHECK_SUM_USER, &u16MPS_CPU_Checksum_After, MPS_WORD))
					{
						u8Result = TRUE;

						if (u16MPS_CPU_Checksum_Tbl == u16MPS_CPU_Checksum_After)
						{
							MPS_Read_Reg(MPS_VENDOR_ID, &u16MPS_CPU_Device_ID_After, MPS_WORD);
							MPS_Read_Reg(MPS_CONFIG_ID, &u16MPS_CPU_Config_ID_After, MPS_WORD);
#ifdef PMIC_MPS_2825

							if (MPS_Set_Page(MPS_PAGE1))
							{
								MPS_Read_Reg(MPS_VERSION_ID, &u16MPS_CPU_Version_ID_After, MPS_WORD);
							}

							//MPS_Set_Page(MPS_PAGE0)
#else /* PMIC_MPS_2900 */
							MPS_Read_Reg(MPS_VERSION_ID, &u16MPS_CPU_Version_ID_After, MPS_WORD);
#endif
							u16MPS_CPU_Version_ID_After = (u16MPS_CPU_Version_ID_After & 0x00FF);
							u8MPS_CPU_Update_Step = MPS_PW_Lock;
						}
						else
						{
							if (u8Checksum_Fail == 0)
							{
								u8Checksum_Fail++;
#ifdef PMIC_MPS_2825
								u8MPS_CPU_Update_Step = MPS_Write_Data;
#else /* PMIC_MPS_2900 */
								u8MPS_CPU_Update_Step = MPS_PW_Unlock;
#endif
							}
							else
							{
								MPS_RamDebug(0x28);
								MPS_RamDebug(0xF8);
								u8MPS_CPU_Fail_Status = Err_Checksum_Fail;	// FAULT CHECK OK
								u8MPS_CPU_Update_Step = MPS_Update_Done;
							}
						}
					}
				}

				/* SMBUS Fail */
				if (u8Result == FALSE)
				{
					MPS_RamDebug(0x28);
					MPS_RamDebug(0xF9);
					u8MPS_CPU_Fail_Status = Err_SMBUS_Fail_7;
					u8MPS_CPU_Update_Step = MPS_Update_Done;
				}

				break;

			case MPS_PW_Lock:
				u8Result = FALSE;
				u16MPS_PW_R = 0xFFFF;

				/* 14. Password lock */
				/* Set to Page 0 */
				if (MPS_Set_Page(MPS_PAGE0))
				{
					/* Set 0x0000 to 0x51 MFR_INPUT_PASSWORD (WORD) */
					if (MPS_Write_Reg(MPS_MFR_INPUT_PW, MPS_WORD, 0x00, 0x00))
					{
						/* Get 0x50 MFR_SYS_PASSWORD (WORD) */
						if (MPS_Read_Reg(MPS_MFR_SYS_PW, &u16MPS_PW_R, MPS_WORD))
						{
							u8Result = TRUE;

							if (0x0000 == u16MPS_PW_R)
							{
								u8MPS_CPU_Update_Step = MPS_Update_Done;
								break;
							}
							else
							{
								if (u8Lock_Retry == 0)
								{
									Delay1MS(2);
									u8Lock_Retry++;
									u8MPS_CPU_Update_Step = MPS_PW_Lock;
									break;
								}
								else
								{
									MPS_RamDebug(0x28);
									MPS_RamDebug(0xFA);
									u8MPS_CPU_Fail_Status = Err_PW_Lock_Fail;		// FAULT CHECK OK
									u8MPS_CPU_Update_Step = MPS_Update_Done;
									break;
								}
							}
						}
					}
				}

				/* SMBUS Fail */
				if (u8Result == FALSE)
				{
					MPS_RamDebug(0x28);
					MPS_RamDebug(0xFB);
					u8MPS_CPU_Fail_Status = Err_SMBUS_Fail_8;
					u8MPS_CPU_Update_Step = MPS_Update_Done;
				}

				break;

			case MPS_Clear_Fault:
				u8Result = FALSE;

				/* Set to Page 0 */
				if (MPS_Set_Page(MPS_PAGE0))
				{
					if (MPS_Write_Reg(MPS_CLEAR_FAULTS, 0x00, 0x00, 0x00))
					{
						u8Result = TRUE;
#ifdef PMIC_MPS_2825
						u8MPS_CPU_Update_Step = MPS_Write_Data;
#else /* PMIC_MPS_2900 */
						u8MPS_CPU_Update_Step = MPS_PW_Unlock;
#endif
					}
				}

				/* SMBUS Fail */
				if (u8Result == FALSE)
				{
					MPS_RamDebug(0x28);
					MPS_RamDebug(0xFC);
					u8MPS_CPU_Fail_Status = Err_SMBUS_Fail_9;
					u8MPS_CPU_Update_Step = MPS_Update_Done;
				}

				break;

			case MPS_Update_Done:
				MPS_RamDebug(0x2);
				MPS_RamDebug(0xFF);
				u8Force_Update = FALSE;
				break;
			}
		}
	}

#if 0 //(DEVIE_INFO_GATHERING_SUPPORT)

	if (CONFIG_REV_MPS_after)
	{
		//Device_Info.MPS_INFO[0].Type = 1;//GPU_MPS;
		uDevice_Info.MPS_INFO[1].MPSversion[0] = CONFIG_REV_MPS_after>>8;
		uDevice_Info.MPS_INFO[1].MPSversion[1] = CONFIG_REV_MPS_after;
	}
	else
	{
		//Device_Info.MPS_INFO[0].Type = 1;//GPU_MPS;
		uDevice_Info.MPS_INFO[1].MPSversion[0] = CONFIG_REV_MPS_before>>8;
		uDevice_Info.MPS_INFO[1].MPSversion[1] = CONFIG_REV_MPS_before;
	}

#endif
	Test_RAM8 = 0;
	GPU_FW_OFF();
	CLEAR_MASK(u8RTM_EVENT, stop_smbus);
}

UINT8 MPS_CPU_Update_Write(void)
{
	MP2900_update *Update_Table;
	UINT16 index = 0, u16Table_Size;
	UINT8 Table_Index, retry_W = 0;
	Table_Index = Get_MPS_CPU_Table_Index();
	Update_Table = (MP2900_update *)MPS_CPU_All_Table[Table_Index];
	u16Table_Size = MPS_CPU_All_Table_Size[Table_Index];

	do
	{
		I2C_WR_BUFFER[0] = Update_Table[index].Reg;
		I2C_WR_BUFFER[1] = Update_Table[index].L_Byte;
		I2C_WR_BUFFER[2] = Update_Table[index].H_Byte;

		/* Write into FW register */
		if (I2CCompatibleWrite2Read(MPS_VR_SMBusCh, MP2900_Addr, (Update_Table[index].ByteCount+1), I2C_WR_BUFFER, 0, 0))
		{
			index++; //Pass
		}
		else /* Fail */
		{
			/* if first cmd is fail */
			if (index == 0)
			{
				/* Ignore other cmd and send 15 and 16 cmd directly to re-store date */
				index = u16Table_Size;
			}
			else
			{
				retry_W++;
				Delay1MS(2);

				/* Retry 10 times */
				if (retry_W == 10)
				{
					retry_W = 0;

					do
					{
						if (MPS_Write_Reg(MPS_RESTORE_USER_ALL, 0x00, 0x00, 0x00))
						{
							Delay1MS(2);
							/* Jump out to update FW date again */
							return (1);
						}
						else
						{
							/* if 16 cmd fail */
							retry_W++;
							Delay1MS(2);

							if (retry_W == 10)
							{
								/* Jump out to update FW date again */
								return (1);
							}
						}
					}
					while (retry_W <= 10);
				}
			}
		}
	}
	while (index < u16Table_Size); // Confirm the update is complete

	MPS_Write_Reg(MPS_STORE_USER_ALL, 0x00, 0x00, 0x00);
#ifdef PMIC_MPS_2825
	Delay1MS(520);
#else /* PMIC_MPS_2900 */
	Delay1MS(500);
#endif
	MPS_Write_Reg(MPS_RESTORE_USER_ALL, 0x00, 0x00, 0x00);
	Delay1MS(5);
	return (0);
}
BYTE MPS_CPU_Update_Read(void)
{
	UINT16 index = 0;
	//UINT8 Protocol;
	UINT8 cmd;
	UINT16 Var;
	UINT16 Var_readback;
	UINT8 retry_R=0;
	MP2900_update *Update_Table;
	UINT16 u16Table_Size;
	UINT8 Table_Index;
	Table_Index = Get_MPS_CPU_Table_Index();
	Update_Table = (MP2900_update *)MPS_CPU_All_Table[Table_Index];
	u16Table_Size = MPS_CPU_All_Table_Size[Table_Index];
	Delay1MS(2);

	do
	{
		if (Update_Table[index].Reg == 0x00)
		{
			MPS_Write_Reg(Update_Table[index].Reg, Update_Table[index].ByteCount, Update_Table[index].L_Byte, Update_Table[index].H_Byte);
		}

		cmd = Update_Table[index].Reg;
		Var = (Update_Table[index].H_Byte << 8) + Update_Table[index].L_Byte;
		MPS_Read_Reg(cmd, &Var_readback, Update_Table[index].ByteCount);

		if (Var_readback == Var)
		{
			index++; //PASS
		}
		else // Fail
		{
			retry_R++;
			Delay1MS(2);

			if (retry_R == 10) //retry 10 times
			{
				retry_R = 0;
				return (1);
			}
		}

		//}
	}
	while (index < u16Table_Size); // Confirm the date is correct

	return (0);
}

void MPS_CPU_Handler(void)
{
	//MPS_Manual_Compare();
}
void MPS_CPU_Sx_to_S0_init(void)
{
	MPS_CPU_Update_Function();
}
#endif
