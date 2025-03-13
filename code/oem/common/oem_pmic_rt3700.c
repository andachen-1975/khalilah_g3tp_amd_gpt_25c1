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

#if (PMIC_FW_UPDATE_RICHTEK)
#if (CONFIG_RICHTEK_RT3700)
#define RICHTEK_BIN_ADDRESS		0x003D000
typedef struct richtek_header_struct
{
	char	customer[13];				/*	   Quanta	*/
	char	signture[10];				/*	   G7JC_UMA_x	*/
	char	device_ic[10];				/*	   RTQ3700FD	*/
	char	date[8];					/*	  20250227	*/
	unsigned short	payload_length;		/*	  Full payload bytescount	*/
	unsigned char	checksum0[9];		/*	 GUI	*/
	unsigned char	CompatNum[3];		/*	 Definedin RIMS spec.	*/
	unsigned char	checksum1[8];		/*	 GUI	*/
	unsigned short	page_count;			/*	 Page switch count	*/
	unsigned short	cmd_count;			/*	 CMD count	*/
	unsigned char	address;			/*	 PMBus7-bits Address	*/
	unsigned char	reserved[60];		/*	 Fixed	*/
} richtek_header;

UINT16 u16RT_page_cnt ;
UINT16 u16RT_cmd_cnt ;
UINT8 u8RT_Addr ;

const char rts_customer_str[] = "Quanta     ";
UINT8 check_rt_romdata_exist(void)
{
	UINT8 exist = 0;
	ulong_32 p_start_addr = RICHTEK_BIN_ADDRESS;
	const richtek_header *header = (const richtek_header *)(p_start_addr);

	if (!memcmp((const char *)&header->customer, &rts_customer_str[0], sizeof(rts_customer_str)-1))
	{
		u16RT_page_cnt = header->page_count;
		u16RT_cmd_cnt = header->cmd_count;
		u16RT_cmd_cnt_check = (u16RT_cmd_cnt >> 8) | (u16RT_cmd_cnt << 8);
		//u16RT_cmd_cnt_check = (u16RT_cmd_cnt_check - 3);
		u8RT_Addr = header->address<<1;
		exist = 1;
	}

	return exist;
}

UINT8 RT_Write_PageData(void)
{
	ulong_32 p_start_addr = RICHTEK_BIN_ADDRESS+ sizeof(richtek_header);
	const unsigned char *edata = (const unsigned char *)(p_start_addr);
	UINT8 retry = 3;
	UINT16 update_cmd_cnt = 0;
	UINT32 i ;
	UINT16 len ;
	i = 0;

	do
	{
		I2C_WR_BUFFER[0] = edata[i];
		len = edata[i+1];
		memcpy((unsigned char*)&I2C_WR_BUFFER[1],
			   (unsigned char*)&edata[i+2],
			   len);

		//i = i+len+1+1;	// data size + data len  + cmd
		//update_cmd_cnt++;

		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3700_Addr, (len+1), I2C_WR_BUFFER, 0, 0))
		{
			i = i+len+1+1;	// data size + data len  + cmd
			update_cmd_cnt++;
		}
		else
		{
			retry--;
		}
	}
	while ((update_cmd_cnt<u16RT_cmd_cnt_check) && (retry>0));

	u16update_cmd_cnt = update_cmd_cnt;

	if ((!retry)||(update_cmd_cnt!=u16RT_cmd_cnt_check))
	{
		return 0;
	}

	return 1;
}

UINT8 RT_Set_Page(UINT8 PageNo)
{
	UINT8 u8Retry = 0;
	I2C_WR_BUFFER[0] = 0x00;		/* Command Code */
	I2C_WR_BUFFER[1] = PageNo;

	do
	{
		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3700_Addr, 2, I2C_WR_BUFFER, 0, 0))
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

UINT8 RT_Write_Reg(UINT8 Cmd, UINT8 ByteCount, UINT8 LowByte, UINT8 HighByte)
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

		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3700_Addr, (ByteCount+1), I2C_WR_BUFFER, 0, 0))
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

UINT8 RT_Read_Reg(UINT8 Cmd, UINT16 *Data, UINT8 ByteCount)
{
	UINT8 u8Retry = 0;
	I2C_RD_BUFFER[0] = 0x00;	/* Clear Read Buffer */
	I2C_RD_BUFFER[1] = 0x00;
	I2C_WR_BUFFER[0] = Cmd;		/* Command Code */

	do
	{
		DelayXms(1);

		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3700_Addr, 1, I2C_WR_BUFFER, ByteCount, I2C_RD_BUFFER))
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

UINT8 RT_MFR_Read_Reg(UINT8 Cmd, UINT16 *Data, UINT8 ByteCount)
{
	UINT8 u8Retry = 0;
	I2C_RD_BUFFER[0] = 0x00;	/* Clear Read Buffer */
	I2C_RD_BUFFER[1] = 0x00;
	I2C_WR_BUFFER[0] = Cmd;		/* Command Code */

	do
	{
		DelayXms(1);

		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3700_Addr, 1, I2C_WR_BUFFER, (ByteCount+1), I2C_RD_BUFFER))
		{
			*Data = I2C_RD_BUFFER[1];

			if (ByteCount > 1)
			{
				*Data = *Data | (I2C_RD_BUFFER[2] << 8);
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
UINT8 RT_Check_NVM_Status(void)
{
	UINT8 u8Error_retry = 0;

	do
	{
		if (RT_Read_Reg(RT_NVM_STATUS_REG, (UINT16*)&u8RT_NVM_STATUS, RT_BYTE))
		{
			if (u8RT_VR_Update_Step == RT_Get_NVM_Status)
			{
				if (IS_MASK_CLEAR(u8RT_NVM_STATUS, BIT7))
				{
					DelayXms(1);
					u8Error_retry ++;
				}
				else
				{
					return TRUE;
				}
			}

			if (u8RT_VR_Update_Step == RT_Store_NVM)
			{
				if (IS_MASK_CLEAR(u8RT_NVM_STATUS, BIT6))
				{
					DelayXms(100);
					u8Error_retry ++;
				}
				else
				{
					return TRUE;
				}
			}

			if (u8RT_VR_Update_Step == RT_ReStore_NVM)
			{
				if (IS_MASK_CLEAR(u8RT_NVM_STATUS,  BIT7+BIT6+BIT5)) // 0xE0
				{
					DelayXms(1);
					u8Error_retry ++;
				}
				else
				{
					return TRUE;
				}
			}
		}
		else
		{
			DelayXms(1);
			u8Error_retry ++;
			u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_I2C_Fail_1;
		}
	}
	while (u8Error_retry < 3);

	return FALSE;
}

UINT8 RT_Check_MFR_Status(void)
{
	// 0x99 - MFR_ID
	if (RT_MFR_Read_Reg(RT_MFR_ID_REG, &u16RT_MFR_ID, RT_WORD))
	{
		if (RT_MFR_Read_Reg(RT_MFR_MODEL_REG, &u16RT_MFR_MODEL, RT_WORD))
		{
			if (RT_MFR_Read_Reg(RT_MFR_REVISION_REG, &u16RT_MFR_REVISION, RT_WORD))
			{
				if (RT_MFR_Read_Reg(RT_MFR_CONFIG_ID_REG, &u16RT_MFR_CONFIG_ID, RT_BYTE))
				{
					if (u16RT_MFR_ID != RT_MFR_ID)
					{
						return FALSE;
					}
				}
			}
		}
	}
	else
	{
		u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_I2C_Fail_2;
		return FALSE;
	}

	// 0x9A - MFR_MODEL
	if (RT_MFR_Read_Reg(RT_MFR_MODEL_REG, &u16RT_MFR_MODEL, RT_WORD))
	{
		if (u16RT_MFR_MODEL != RT_MFR_MODEL)
		{
			return FALSE;
		}
	}
	else
	{
		return FALSE;
	}

	// 0x9B - MFR_REVISION
	if (RT_MFR_Read_Reg(RT_MFR_REVISION_REG, &u16RT_MFR_REVISION, RT_WORD))
	{
		if (u16RT_MFR_REVISION != RT_MFR_REVISION)
		{
			return FALSE;
		}
	}
	else
	{
		return FALSE;
	}

	// 0x9E - MFR_CONFIG_ID
	if (RT_MFR_Read_Reg(RT_MFR_CONFIG_ID_REG, &u16RT_MFR_CONFIG_ID, RT_BYTE))
	{
		if (u16RT_MFR_CONFIG_ID != RT_MFR_CONFIG_ID)
		{
			return FALSE;
		}
	}
	else
	{
		return FALSE;
	}

	return TRUE;
}


UINT8 RT_Check_Checksum_and_Ver(void)
{
	// 0xEF - FW_VERSION
	if (RT_Read_Reg(RT_FW_VERSION_REG, (UINT16*)&u8RT_FW_VERSION, RT_BYTE))
	{
		if (u8RT_FW_VERSION != RT_FW_VERSION)
		{
			return FALSE;
		}
	}
	else
	{
		u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_I2C_Fail_3;
		return FALSE;
	}

	// 0xF0 - NVM_CHECKSUM
	if (RT_Read_Reg(RT_NVM_CHECKSUM_REG, &u16RT_NVM_CHECKSUM, RT_WORD))
	{
		if (u16RT_NVM_CHECKSUM != RT_NVM_CHECKSUM)
		{
			return FALSE;
		}
	}
	else
	{
		u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_I2C_Fail_4;
		return FALSE;
	}

	return TRUE;
}

UINT8 RT3700_Update_Function(void)
{
	//if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
	{
		if (u8Phase_Id != DB_Phase)
		{
			return TRUE;
		}

		if (!check_rt_romdata_exist())
		{
			return TRUE;
		}

		u8RT_VR_Update_Step = RT_Get_NVM_Status;
		SET_MASK(u8RTM_EVENT, stop_smbus);	/* Avoid SMbus cmd overlap */
		RTK_VR_FW_ON();						/* Need RTK_VR_FW turn to high to perform update FW */

		while (u8RT_VR_Update_Step != RT_Update_Done)
		{
			switch (u8RT_VR_Update_Step)
			{
			case RT_Get_NVM_Status:
				// SETP 3
				u8RT_VR_Fail_Status = 0;
				RT_Set_Page(RT_PAGE50);

				if (RT_Check_NVM_Status())
				{
					u8RT_VR_Update_Step = RT_Get_MFR_Status;
				}
				else
				{
					u8RT_VR_Update_Step = RT_Update_Done;
					u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_STEP3;
				}

				break;

			case RT_Get_MFR_Status:
				// SETP 4 and SETP 5
				RT_Set_Page(RT_PAGE0);

				if (RT_Check_MFR_Status())
				{
					u8RT_VR_Update_Step = RT_Get_Checksum_and_Ver;
				}
				else
				{
					u8RT_VR_Update_Step = RT_Update_Done;
					u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_STEP4n5;
				}

				break;

			case RT_Get_Checksum_and_Ver:
				// STEP 6
				RT_Set_Page(RT_PAGE0);

				if (RT_Check_Checksum_and_Ver())
				{
					u8RT_VR_Update_Step = RT_Update_Done;
				}
				else
				{
					u8RT_VR_Update_Step = RT_Unlock_NVM;
				}

				break;

			case RT_Unlock_NVM:
				// STEP 7
				RT_Set_Page(RT_PAGE0);

				if (RT_Write_Reg(RT_NVM_Lock_Unlock_REG, RT_WORD, (UINT8)(RT_NVM_Unlock & 0xFF), (UINT8)(RT_NVM_Unlock >> 8)))
				{
					u8RT_VR_Update_Step = RT_Write_Data;
				}
				else
				{
					u8RT_VR_Update_Step = RT_Update_Done;
					u8RT_VR_Fail_Status = Err_STEP7|Err_I2C_Fail_5;
				}

				break;

			case RT_Write_Data:

				// STEP 8
				if (RT_Write_PageData())
				{
					u8RT_VR_Update_Step = RT_Store_NVM;
				}
				else
				{
					u8RT_VR_Update_Step = RT_Update_Done;
					u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_STEP8;
				}

				break;

			case RT_Store_NVM:
				// STEP 9
				RT_Set_Page(RT_PAGE50);
				I2C_WR_BUFFER[0] = RT_NVM_Store;

				if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3700_Addr, 1, I2C_WR_BUFFER, 0, 0))
				{
					// STEP 10
					DelayXms(250);
					DelayXms(252);

					// STEP 11
					if (RT_Check_NVM_Status())
					{
						u8RT_VR_Update_Step = RT_ReStore_NVM;
					}
					else
					{
						RamDebug(0xA2);
						u8RT_VR_Update_Step = RT_Update_Done;

						if (IS_MASK_SET(u8RT_NVM_STATUS, BIT1))
						{
							u8RT_VR_Update_Step = RT_Write_Data;
						}

						u8RT_VR_Fail_Status = Err_STEP11;
					}
				}
				else
				{
					u8RT_VR_Fail_Status = Err_STEP9|Err_I2C_Fail_6;
				}

				break;

			case RT_ReStore_NVM:
				// STEP 12
				RT_Set_Page(RT_PAGE50);
				I2C_WR_BUFFER[0] = RT_NVM_ReStore;

				if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3700_Addr, 1, I2C_WR_BUFFER, 0, 0))
				{
					// STEP 13
					DelayXms(1);

					// STEP 14
					if (RT_Check_NVM_Status())
					{
						u8RT_VR_Update_Step = RT_Get_Checksum_and_Ver_af;
					}
					else
					{
						if (IS_MASK_SET(u8RT_NVM_STATUS,  BIT0))
						{
							u8RT_VR_Update_Step = RT_ReStore_NVM;
						}

						u8RT_VR_Fail_Status = Err_STEP14;
					}
				}
				else
				{
					u8RT_VR_Fail_Status = Err_STEP12|Err_I2C_Fail_7;
				}

				break;

			case RT_Get_Checksum_and_Ver_af:
				// STEP 15
				RT_Set_Page(RT_PAGE0);

				if (RT_Check_Checksum_and_Ver())
				{
					u8RT_VR_Update_Step = RT_Lock_NVM;
					u8RT_NVM_ErrorCNT = 0;
				}
				else
				{
					u8RT_NVM_ErrorCNT++;

					if (u8RT_NVM_ErrorCNT < 3)
					{
						u8RT_VR_Update_Step = RT_Update_Done;
					}
					else
					{
						if (IS_MASK_SET(u8RT_NVM_STATUS,  BIT2))
						{
							u8RT_VR_Update_Step = RT_Update_Done;
						}
						else
						{
							Oem_TriggerS0S5(SC_RT_VCore_WA, TurnOffRVCC);
							u8EC_Auto_Power_On = 1;
						}

						u8RT_NVM_ErrorCNT = 0;
					}

					u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_STEP15;
				}

				break;

			case RT_Lock_NVM:
				// STEP 16
				RT_Set_Page(RT_PAGE0);

				if (RT_Write_Reg(RT_NVM_Lock_Unlock_REG, RT_WORD, (UINT8)(RT_NVM_Lock & 0xFF), (UINT8)(RT_NVM_Lock >> 8)))
				{
					u8RT_VR_Update_Step = RT_Update_Done;
				}
				else
				{
					u8RT_VR_Update_Step = RT_Update_Done;
					u8RT_VR_Fail_Status = Err_STEP16|Err_I2C_Fail_8;
				}

				break;

			case RT_Update_Done:
				break;
			}
		}
	}
	RTK_VR_FW_OFF();
	CLEAR_MASK(u8RTM_EVENT, stop_smbus);
	return TRUE;
}

#endif
#endif

