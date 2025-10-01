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
#if (CONFIG_RICHTEK_RT3638)
#define RICHTEK_BIN_ADDRESS		0x003D000
#define RICHTEK_BIN_SIZE		0x200



typedef struct richtek_header_struct
{
	char	customer[13];				/*	   Quanta	*/
#if 0
	char	signture[10];				/*	   G7JC_UMA_x	*/
	char	device_ic[10];				/*	   RTQ3700FD	*/
#else
	char	signture[20];				/*	   G7JC_UMA_RTQ3700FD*/
#endif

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

/*strings are the same as rom data (update) richtek_header*/
const char rts_customer_str[] = "Quanta     ";

#define BOARD_PMIC_ROM_TABLE_COUNT  sizeof(board_pmic_info)/sizeof(struct board_pmic_fw_info_struct)

UINT8 check_rt_romdata_exist(void)
{
	UINT8 exist = 0;
	UINT8 i;
	ulong_32 p_start_addr = RICHTEK_BIN_ADDRESS;
	UINT8 list_count = BOARD_PMIC_ROM_TABLE_COUNT;
	UINT8 prj_index = get_board_select_index();	//get from board id

	for (i = 0; i < list_count; i++)
	{
		const richtek_header *header = (const richtek_header *)(p_start_addr+(RICHTEK_BIN_SIZE*i));

		//if (!memcmp((const char *)&header->customer, &rts_customer_str[0], sizeof(rts_customer_str)-1))
		if (!memcmp(header->customer, &rts_customer_str[0], sizeof(rts_customer_str)-1))
		{
			if (!memcmp(header->signture, &board_pmic_info[prj_index].signture[0], sizeof(board_pmic_info[prj_index].signture)-1))
			{
				u16RT_page_cnt = header->page_count;
				u16RT_cmd_cnt = header->cmd_count;
				u16RT_cmd_cnt_check = (u16RT_cmd_cnt >> 8) | (u16RT_cmd_cnt << 8);
				//u16RT_cmd_cnt_check = (u16RT_cmd_cnt_check - 3);
				u8RT_Addr = header->address<<1;
				exist = 1;
				u32_PMIC_Flash_Addr = (p_start_addr+(RICHTEK_BIN_SIZE*i));
				//RamDebug(0x55);
				//RamDebug(u32_PMIC_Flash_Addr>>24);
				//RamDebug(u32_PMIC_Flash_Addr>>16);
				//RamDebug(u32_PMIC_Flash_Addr>>8);
				//RamDebug(u32_PMIC_Flash_Addr);
				break;
			}
		}
	}

	return exist;
}

UINT8 RT_Write_PageData(void)
{
	//	ulong_32 p_start_addr = RICHTEK_BIN_ADDRESS+ sizeof(richtek_header);
	ulong_32 p_start_addr = u32_PMIC_Flash_Addr + sizeof(richtek_header);
	const unsigned char *edata = (const unsigned char *)(p_start_addr);
	UINT8 retry = 3;
	UINT16 update_cmd_cnt = 0;
	UINT32 i;
	UINT16 len;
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

		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3638_Addr, (len+1), I2C_WR_BUFFER, 0, 0))
		{
			i = i+len+1+1;	// data size + data len  + cmd
			update_cmd_cnt++;
		}
		else
		{
			retry--;
		}
	}
	while ((update_cmd_cnt < u16RT_cmd_cnt_check) && (retry > 0));

	u16update_cmd_cnt = update_cmd_cnt;

	if ((!retry) || (update_cmd_cnt != u16RT_cmd_cnt_check))
	{
		return 0;
	}

	return 1;
}

UINT8 RT_Set_Page(UINT8 PageNo)
{
	UINT8 u8Retry = 0;
	I2C_WR_BUFFER[0] = 0xEF;		/* Command Code */
	I2C_WR_BUFFER[1] = PageNo;

	do
	{
		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3638_Addr, 2, I2C_WR_BUFFER, 0, 0))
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

		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3638_Addr, (ByteCount+1), I2C_WR_BUFFER, 0, 0))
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

UINT8 RT_Read_Reg(UINT8 Cmd, UINT8 *Data, UINT8 ByteCount)
{
	UINT8 u8Retry = 0;
	I2C_RD_BUFFER[0] = 0x00;	/* Clear Read Buffer */
	I2C_RD_BUFFER[1] = 0x00;
	I2C_WR_BUFFER[0] = Cmd;		/* Command Code */

	do
	{
		DelayXms(1);

		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3638_Addr, 1, I2C_WR_BUFFER, ByteCount, I2C_RD_BUFFER))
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

UINT8 RT_Check_NVM_Status(void)
{
	UINT8 u8Error_retry = 0;

	do
	{
		if (RT_Read_Reg(RT_NVM_STATUS_REG, &u8RT_NVM_STATUS, RT_BYTE))
		{
			if (u8RT_VR_Update_Step == RT_Get_NVM_Status)
			{
				if (IS_MASK_CLEAR(u8RT_NVM_STATUS, BIT7))
				{
					DelayXms(1);
					u8Error_retry++;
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

			if (u8RT_VR_Update_Step == RT_ReLoad_NVM)
			{
				if (IS_MASK_CLEAR(u8RT_NVM_STATUS, BIT7+BIT6+BIT5))	/* 0xE0 */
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
			u8RT_VR_Fail_Status |= Err_I2C_Fail_1;
		}
	}
	while (u8Error_retry < 20);

	return FALSE;
}

UINT8 RT_Check_Product_ID(void)
{
	/* 0x74 - PRODUCT_ID */
	if (RT_Read_Reg(RT_PRODUCT_ID_REG, &u8RT_PRODUCT_ID, RT_BYTE))
	{
		if (u8RT_PRODUCT_ID == RT_PRODUCT_ID)
		{
			return TRUE;
		}
		else
		{
			return FALSE;
		}
	}
	else
	{
		u8RT_VR_Fail_Status |= Err_I2C_Fail_2;
		return FALSE;
	}
}

UINT8 RT_Check_FW_Version(void)
{
	/* 0x70 - FW_VERSION1 */
	if (RT_Read_Reg(RT_FW_VERSION1_REG, &u8RT_FW_VERSION, RT_BYTE))
	{
		/* 0x71 - FW_VERSION2 */
		if (RT_Read_Reg(RT_FW_VERSION2_REG, &u8RT_FW_VERSION_MSB, RT_BYTE))
		{
			if ((u8RT_FW_VERSION == u8RT_FW_VERSION_Tbl) && (u8RT_FW_VERSION_MSB == u8RT_FW_VERSION_MSB_Tbl))
			{
				return TRUE;
			}
			else
			{
				return FALSE;
			}
		}
		else
		{
			u8RT_VR_Fail_Status |= Err_I2C_Fail_3;
			return FALSE;
		}
	}
	else
	{
		u8RT_VR_Fail_Status |= Err_I2C_Fail_4;
		return FALSE;
	}
}

UINT8 RT_Check_CRC(void)
{
	/* 0x74 - CRC */
	if (RT_Read_Reg(RT_NVM_CRC_REG, &u8RT_CRC1, RT_BYTE))
	{
		if (u8RT_CRC1 == u8RT_CRC1_Tbl)
		{
			return TRUE;
		}
		else
		{
			return FALSE;
		}
	}
	else
	{
		u8RT_VR_Fail_Status |= Err_I2C_Fail_5;
		return FALSE;
	}
}

UINT8 RT_Unlock_NVM(void)
{
	if (RT_Write_Reg(RT_NVM_Lock_Unlock_REG, RT_BYTE, (UINT8)(RT_NVM_Unlock_1), 0))
	{
		if (RT_Write_Reg(RT_NVM_Lock_Unlock_REG, RT_BYTE, (UINT8)(RT_NVM_Unlock_2), 0))
		{
			if (RT_Write_Reg(RT_NVM_Lock_Unlock_REG, RT_BYTE, (UINT8)(RT_NVM_Unlock_3), 0))
			{
				return TRUE;
			}
		}
	}

	return FALSE;
}

UINT8 RT_Lock_I2C(void)
{
	if (RT_Write_Reg(RT_BACK_SVID_REG, RT_BYTE, (UINT8)(RT_BACK_SVID), 0))
	{
		if (RT_Write_Reg(RT_I2C_CONTROL_REG, RT_BYTE, (UINT8)(RT_I2C_LOCK), 0))
		{
			if (RT_Write_Reg(RT_NVM_Lock_Unlock_REG, RT_BYTE, (UINT8)(RT_NVM_Lock), 0))
			{
				return TRUE;
			}
		}
	}

	return FALSE;
}

UINT8 RT3638_Update_Function(void)
{
	UINT8 u8Result;
	//if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
	{
		if (!check_rt_romdata_exist())
		{
			return TRUE;
		}

		u8RT_VR_Update_Step = RT_Set_Unlock_I2C;
		SET_MASK(u8RTM_EVENT, stop_smbus);	/* Avoid SMbus cmd overlap */
		RTK_VR_FW_ON();						/* Need RTK_VR_FW turn to high to perform update FW */
		RT_GET_CRC_FW_VER();

		while (u8RT_VR_Update_Step != RT_Update_Done)
		{
			switch (u8RT_VR_Update_Step)
			{
			case RT_Set_Unlock_I2C:
				/* SETP 4 */
				u8RT_VR_Fail_Status = 0;
				u8RT_NVM_ErrorCNT = 0;

				if (RT_Write_Reg(RT_I2C_CONTROL_REG, RT_BYTE, (UINT8)(RT_I2C_UNLOCK), 0))
				{
					u8RT_VR_Update_Step = RT_Get_NVM_Status;
				}
				else
				{
					u8RT_VR_Update_Step = RT_Update_Done;
					u8RT_VR_Fail_Status |= Err_STEP4;
				}

				break;

			case RT_Get_NVM_Status:

				/* SETP 6 */
				if (RT_Check_NVM_Status())
				{
					u8RT_VR_Update_Step = RT_Set_Unlock_NVM;
				}
				else
				{
					u8RT_VR_Update_Step = RT_Update_Done;
					u8RT_VR_Fail_Status |= Err_STEP6;
				}

				break;

			case RT_Set_Unlock_NVM:

				/* STEP 7 */
				if (RT_Unlock_NVM())
				{
					u8RT_VR_Update_Step = RT_Set_Function_Page;
				}
				else
				{
					u8RT_VR_Update_Step = RT_Update_Done;
					u8RT_VR_Fail_Status |= Err_STEP7;
				}

				break;

			case RT_Set_Function_Page:

				/* STEP 8 */
				if (RT_Set_Page(RT_PAGE82))
				{
					u8RT_VR_Update_Step = RT_Check_Ver_PID_CRC;
				}
				else
				{
					u8RT_VR_Update_Step = RT_Update_Done;
					u8RT_VR_Fail_Status |= Err_STEP8;
				}

				break;

			case RT_Check_Ver_PID_CRC:
				/* STEP 9 */
				u8Result = FALSE;

				if (RT_Check_CRC())
				{
					if (RT_Check_FW_Version())
					{
						if (RT_Check_Product_ID())
						{
							/* CRC/FW Version/Product ID are match */
							u8Result = TRUE;
						}
					}
				}

				if (u8Result == TRUE)
				{
					if (IS_MASK_SET(u8RT_RT3638_MISC, RT3638_Force_Update))
					{
						CLEAR_MASK(u8RT_RT3638_MISC, RT3638_Force_Update);
						u8RT_VR_Update_Step = RT_Write_Data;
					}
					else
					{
						/* Go to Set the page back to SVID and Lock */
						u8RT_VR_Update_Step = RT_Lock_NVM;
					}
				}
				else if (u8Result == FALSE)
				{
					if ((u8RT_VR_Fail_Status & 0xF0) != 0)
					{
						/* I2C Fail */
						u8RT_VR_Update_Step = RT_Update_Done;
						u8RT_VR_Fail_Status |= Err_STEP9;
					}
					else
					{
						/* CRC or FW Version or Product ID is not match */
						u8RT_VR_Update_Step = RT_Write_Data;
					}
				}

				break;

			case RT_Write_Data:

				/* STEP 10 */
				if (RT_Write_PageData())
				{
					u8RT_VR_Update_Step = RT_Set_On_Status;
				}
				else
				{
					u8RT_VR_Update_Step = RT_Update_Done;
					u8RT_VR_Fail_Status |= Err_STEP10;
				}

				break;

			case RT_Set_On_Status:

				/* STEP 11 */
				if (RT_Write_Reg(RT_ON_STATUS_REG, RT_BYTE, (UINT8)(RT_ON_STATUS), 0))
				{
					u8RT_VR_Update_Step = RT_Store_NVM;
				}
				else
				{
					u8RT_VR_Update_Step = RT_Update_Done;
					u8RT_VR_Fail_Status |= Err_STEP11;
				}

				break;

			case RT_Store_NVM:
				/* STEP 12 */
				I2C_WR_BUFFER[0] = RT_NVM_Store_REG;
				I2C_WR_BUFFER[1] = RT_NVM_Store;

				if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3638_Addr, 2, I2C_WR_BUFFER, 0, 0))
				{
					/* STEP 13 */
					DelayXms(200);
					DelayXms(200);

					/* STEP 14 */
					if (RT_Check_NVM_Status())
					{
						u8RT_VR_Update_Step = RT_ReLoad_NVM;
					}
					else
					{
						u8RT_VR_Update_Step = RT_Update_Done;
						u8RT_VR_Fail_Status |= Err_STEP14;
					}
				}
				else
				{
					u8RT_VR_Update_Step = RT_Update_Done;
					u8RT_VR_Fail_Status |= (Err_STEP12 + Err_I2C_Fail_6);
				}

				break;

			case RT_ReLoad_NVM:
				/* STEP 15 */
				I2C_WR_BUFFER[0] = RT_NVM_Store_REG;
				I2C_WR_BUFFER[1] = RT_NVM_ReStore;

				if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3638_Addr, 2, I2C_WR_BUFFER, 0, 0))
				{
					/* STEP 16 */
					DelayXms(1);

					/* STEP 17 */
					if (RT_Check_NVM_Status())
					{
						u8RT_VR_Update_Step = RT_Check_Ver_CRC_After;
					}
					else
					{
						u8RT_VR_Update_Step = RT_Write_Data;
					}
				}
				else
				{
					u8RT_VR_Update_Step = RT_Update_Done;
					u8RT_VR_Fail_Status |= (Err_STEP15 + Err_I2C_Fail_7);
				}

				break;

			case RT_Check_Ver_CRC_After:
				/* STEP 18 */
				u8Result = FALSE;

				if (RT_Check_FW_Version())
				{
					if (RT_Check_CRC())
					{
						/* CRC/FW Version/Product ID are match */
						u8Result = TRUE;
					}
				}

				if (u8Result == TRUE)
				{
					/* Go to Set the page back to SVID and Lock */
					u8RT_VR_Update_Step = RT_Lock_NVM;
				}
				else if (u8Result == FALSE)
				{
					if ((u8RT_VR_Fail_Status & 0xF0) != 0)
					{
						/* I2C Fail */
						u8RT_VR_Update_Step = RT_Update_Done;
						u8RT_VR_Fail_Status |= Err_STEP18;
					}
					else
					{
						u8RT_NVM_ErrorCNT++;

						if (u8RT_NVM_ErrorCNT < 4)
						{
							u8RT_VR_Update_Step = RT_Write_Data;
						}
						else
						{
							u8RT_NVM_ErrorCNT = 0;
							u8EC_Auto_Power_On = 1;
							Oem_TriggerS0S5(SC_RT_VCore_WA, TurnOffRVCC);
						}
					}
				}

				break;

			case RT_Lock_NVM:

				/* STEP 19 */
				if (RT_Lock_I2C())
				{
					u8RT_VR_Update_Step = RT_Update_Done;
				}
				else
				{
					u8RT_VR_Update_Step = RT_Update_Done;
					u8RT_VR_Fail_Status |= Err_STEP19;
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