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
#if (CONFIG_RICHTEK_RT3645)
#define RICHTEK_BIN_ADDRESS		0x003D000
#define RICHTEK_BIN_SIZE		0x200



typedef struct richtek_header_struct
{
	char	customer[13];				/*	   Quanta	*/
#if 0
	char	signture[10];				/*	   G7JC_UMA_x	*/
	char	device_ic[10];				/*	   RTQ3700FD	*/
#else
	char	signture[20];/*	   G7JC_UMA_RTQ3700FD*/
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


typedef struct board_pmic_fw_info_struct
{
	UINT8   BOARD_ID;
	UINT8	signture[20];
} board_pmic_fw_info;

/*
need update build.bat merge pimc bin
*/
const struct board_pmic_fw_info_struct board_pmic_info[]=
{
#if ((PROJECT_PLATFORM == ENVY_PTL_DIS) || (PROJECT_PLATFORM == ENVY_PTL_UMA))
	{0,"G7JC_UMA_H484_H444  "},
	{1,"G7JC_UMA_H404      	"},
	{2,"G7JC_UMA_H12Xe      "},
	{3,"G7JD_DIS_H12Xe      "},
#else
	{0,"G7KB_UMA_H484_H444  "}, // only H484
	{1,"G7KB_UMA_H12xe      "}, // H12Xe with H444
	{2,"G7KB_UMA_H404       "},
#endif
};

#define BOARD_PMIC_ROM_TABLE_COUNT  sizeof(board_pmic_info)/sizeof(struct board_pmic_fw_info_struct)




UINT8 get_board_select_index(void)
{
#if ((PROJECT_PLATFORM == ENVY_PTL_DIS) || (PROJECT_PLATFORM == ENVY_PTL_UMA))

	switch (u8Board_Id)
	{
	case PTL_H_UMA_H444_4Xe :
	case PTL_H_UMA_H484_4Xe :
		return 0;
		break;

	case PTL_H_UMA_H204_2Xe :
	case PTL_H_UMA_H404_4Xe :
		return 1;
		break;

	case PTL_H_UMA_H444_10Xe :
	case PTL_H_UMA_H12Xe :
		return 2;
		break;

	case PTL_H_DIS :
		return 3;
		break;

	default:
		return 0;
		break;
	}

#else

	switch (u8Board_Id)
	{
	case PTL_H_UMA_H484_4Xe :
		return 0;
		break;

	case PTL_H_UMA_H444_10Xe :
	case PTL_H_UMA_H12Xe :
		return 1;
		break;

	case PTL_H_UMA_H404_4Xe :
		return 2;
		break;

	default:
		return 1;
		break;
	}

#endif
}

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
	ulong_32 p_start_addr = u32_PMIC_Flash_Addr+ sizeof(richtek_header);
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

		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3645_Addr, (len+1), I2C_WR_BUFFER, 0, 0))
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
	I2C_WR_BUFFER[0] = 0xEF;		/* Command Code */
	I2C_WR_BUFFER[1] = PageNo;

	do
	{
		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3645_Addr, 2, I2C_WR_BUFFER, 0, 0))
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

		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3645_Addr, (ByteCount+1), I2C_WR_BUFFER, 0, 0))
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

		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3645_Addr, 1, I2C_WR_BUFFER, ByteCount, I2C_RD_BUFFER))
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

UINT8 RT_MFR_Read_Reg(UINT8 Cmd, UINT8 *Data, UINT8 ByteCount)
{
	UINT8 u8Retry = 0;
	I2C_RD_BUFFER[0] = 0x00;	/* Clear Read Buffer */
	I2C_RD_BUFFER[1] = 0x00;
	I2C_WR_BUFFER[0] = Cmd;		/* Command Code */

	do
	{
		DelayXms(1);

		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3645_Addr, 1, I2C_WR_BUFFER, (ByteCount+1), I2C_RD_BUFFER))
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
		if (RT_Read_Reg(RT_NVM_STATUS_REG, &u8RT_NVM_STATUS, RT_BYTE))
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
	// 0xFE - PRODUCT_ID
	if (RT_Read_Reg(RT_PRODUCT_ID_REG, &u8RT_PRODUCT_ID, RT_BYTE))
	{
		if (u8RT_PRODUCT_ID != RT_PRODUCT_ID)
		{
			return FALSE;
		}
	}
	else
	{
		u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_I2C_Fail_2;
		return FALSE;
	}

	// 0xFA - CONFIG_ID
	if (RT_Read_Reg(RT_CONFIG_ID_REG, &u8RT_CONFIG_ID, RT_BYTE))
	{
		if (u8RT_CONFIG_ID != RT_CONFIG_ID)
		{
			return FALSE;
		}
	}
	else
	{
		return FALSE;
	}

	// 0xE0 - REVISION_ID
	if (RT_Read_Reg(RT_REVISION_ID_REG, &u8RT_REVISION_ID, RT_BYTE))
	{
		if (u8RT_REVISION_ID != RT_REVISION_ID)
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


UINT8 RT_Check_FW_Version(void)
{
	// 0xEF - FW_VERSION
	if (RT_Read_Reg(RT_FW_VERSION_REG, &u8RT_FW_VERSION, RT_BYTE))
	{
		if (u8RT_FW_VERSION != u8RT_FW_VERSION_Tbl)
		{
			return FALSE;
		}
	}
	else
	{
		u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_I2C_Fail_3;
		return FALSE;
	}

	return TRUE;
}
void RT_GET_CRC_FW_VER(void)
{
#if ((PROJECT_PLATFORM == ENVY_PTL_DIS) || (PROJECT_PLATFORM == ENVY_PTL_UMA))

	switch (u8Board_Id)
	{
	case PTL_H_UMA_H444_4Xe :
	case PTL_H_UMA_H484_4Xe :
		u8RT_CRC1_Tbl = 0x10;
		u8RT_CRC2_Tbl = 0xDF;
		u8RT_FW_VERSION_Tbl = 0x08;
		break;

	case PTL_H_UMA_H204_2Xe :
	case PTL_H_UMA_H404_4Xe :
		u8RT_CRC1_Tbl = 0xBF;
		u8RT_CRC2_Tbl = 0xDF;
		u8RT_FW_VERSION_Tbl = 0x09;
		break;

	case PTL_H_UMA_H444_10Xe :
	case PTL_H_UMA_H12Xe :
		u8RT_CRC1_Tbl = 0x0F;
		u8RT_CRC2_Tbl = 0xDF;
		u8RT_FW_VERSION_Tbl = 0x03;
		break;

	case PTL_H_DIS :
		u8RT_CRC1_Tbl = 0xFF;
		u8RT_CRC2_Tbl = 0xDF;
		u8RT_FW_VERSION_Tbl = 0x07;
		break;

	default:
		u8RT_VR_Fail_Status = 0xCE;
		break;
	}

#else

	switch (u8Board_Id)
	{
	case PTL_H_UMA_H484_4Xe :
		u8RT_CRC1_Tbl = 0xE8;
		u8RT_CRC2_Tbl = 0xDF;
		u8RT_FW_VERSION_Tbl = 0x0B;
		break;

	case PTL_H_UMA_H444_10Xe :
	case PTL_H_UMA_H12Xe :
		u8RT_CRC1_Tbl = 0x02;
		u8RT_CRC2_Tbl = 0xBB;
		u8RT_FW_VERSION_Tbl = 0x0A;
		break;

	case PTL_H_UMA_H404_4Xe :
		u8RT_CRC1_Tbl = 0xF1;
		u8RT_CRC2_Tbl = 0xDF;
		u8RT_FW_VERSION_Tbl = 0x0C;
		break;

	default:
		u8RT_VR_Fail_Status = 0xCE;
		break;
	}

#endif
}

UINT8 RT_Check_CRC1_CRC2(void)
{
	// 0x0A - CRC1
	if (RT_Read_Reg(RT_NVM_CRC1_REG, &u8RT_CRC1, RT_BYTE))
	{
		RT_Set_Page(RT_PAGE0E);

		// 0x0F - CRC2
		if (RT_Read_Reg(RT_NVM_CRC2_REG, &u8RT_CRC2, RT_BYTE))
		{
			if ((u8RT_CRC1 != u8RT_CRC1_Tbl) || (u8RT_CRC2 != u8RT_CRC2_Tbl))
			{
				return FALSE;
			}
		}
		else
		{
			u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_I2C_Fail_4;
			return FALSE;
		}
	}

	return TRUE;
}
UINT8 RT_Unlock_NVM(void)
{
	if (RT_Write_Reg(RT_NVM_Lock_Unlock_REG, RT_BYTE, (UINT8)(RT_NVM_Unlock_1 & 0xFF), 0))
	{
		if (RT_Write_Reg(RT_NVM_Lock_Unlock_REG, RT_BYTE, (UINT8)(RT_NVM_Unlock_2 & 0xFF), 0))
		{
			if (RT_Write_Reg(RT_NVM_Lock_Unlock_REG, RT_BYTE, (UINT8)(RT_NVM_Unlock_3 & 0xFF), 0))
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
			return FALSE;
		}
	}
	else
	{
		return FALSE;
	}
}
UINT8 RT3645_Update_Function(void)
{
	//if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
	{
		//if (u8Phase_Id >= SI_Phase)
		{
			//return TRUE;
		}

		if (!check_rt_romdata_exist())
		{
			return TRUE;
		}

		u8RT_VR_Update_Step = RT_Get_NVM_Status;
		SET_MASK(u8RTM_EVENT, stop_smbus);	/* Avoid SMbus cmd overlap */
		RTK_VR_FW_ON();						/* Need RTK_VR_FW turn to high to perform update FW */
		RT_GET_CRC_FW_VER();

		while (u8RT_VR_Update_Step != RT_Update_Done)
		{
			switch (u8RT_VR_Update_Step)
			{
			case RT_Get_NVM_Status:
				// SETP 3
				u8RT_VR_Fail_Status = 0;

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

				// SETP 4
				if (RT_Check_MFR_Status())
				{
					u8RT_VR_Update_Step = RT_Get_FW_Version;
				}
				else
				{
					u8RT_VR_Update_Step = RT_Update_Done;
					u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_STEP4;
				}

				break;

			case RT_Get_FW_Version:
				// STEP 5
				RT_Set_Page(RT_PAGE08);

				if (RT_Check_FW_Version())
				{
					u8RT_VR_Update_Step = RT_Get_CRC1_CRC2;
				}
				else
				{
					u8RT_VR_Update_Step = RT_Set_Unlock_NVM;
					//u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_STEP5;
				}

				break;

			case RT_Get_CRC1_CRC2:

				// STEP 6
				if (RT_Check_CRC1_CRC2())
				{
					u8RT_VR_Update_Step = RT_Update_Done;
				}
				else
				{
					u8RT_VR_Update_Step = RT_Set_Unlock_NVM;
				}

				break;

			case RT_Set_Unlock_NVM:

				// STEP 7
				if (RT_Unlock_NVM())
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
				I2C_WR_BUFFER[0] = RT_NVM_Store_REG;
				I2C_WR_BUFFER[1] = RT_NVM_Store;

				if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3645_Addr, 2, I2C_WR_BUFFER, 0, 0))
				{
					// STEP 10
					DelayXms(200);
					DelayXms(250);

					// STEP 11
					if (RT_Check_NVM_Status())
					{
						u8RT_VR_Update_Step = RT_ReStore_NVM;
					}
					else
					{
						RamDebug(0xA2);
						u8RT_VR_Update_Step = RT_Update_Done;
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
				I2C_WR_BUFFER[0] = RT_NVM_Store_REG;
				I2C_WR_BUFFER[1] = RT_NVM_ReStore;

				if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3645_Addr, 2, I2C_WR_BUFFER, 0, 0))
				{
					// STEP 13
					DelayXms(1);

					// STEP 14
					if (RT_Check_NVM_Status())
					{
						u8RT_VR_Update_Step = RT_Get_FW_Version_af;
					}
					else
					{
						if (IS_MASK_CLEAR(u8RT_NVM_STATUS, BIT0+BIT1+BIT2))
						{
							u8RT_VR_Update_Step = RT_Set_Unlock_NVM;
						}
						else
						{
							u8RT_VR_Update_Step = RT_Update_Done;
							u8RT_VR_Fail_Status = Err_STEP14;
						}
					}
				}
				else
				{
					u8RT_VR_Fail_Status = Err_STEP12|Err_I2C_Fail_7;
				}

				break;

			case RT_Get_FW_Version_af:
				// STEP 15
				RT_Set_Page(RT_PAGE08);

				if (RT_Check_FW_Version())
				{
					u8RT_VR_Update_Step = RT_Get_CRC_CRC2_af;
					u8RT_NVM_ErrorCNT = 0;
				}
				else
				{
					u8RT_NVM_ErrorCNT++;

					if (u8RT_NVM_ErrorCNT < 4)
					{
						u8RT_VR_Update_Step = RT_Set_Unlock_NVM;
					}
					else
					{
						u8RT_NVM_ErrorCNT = 0;
						u8EC_Auto_Power_On = 1;
						Oem_TriggerS0S5(SC_RT_VCore_WA, TurnOffRVCC);
					}

					u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_STEP15;
				}

				break;

			case RT_Get_CRC_CRC2_af:

				// STEP 16
				if (RT_Check_CRC1_CRC2())
				{
					u8RT_VR_Update_Step = RT_Lock_NVM;
				}
				else
				{
					u8RT_NVM_ErrorCNT++;

					if (u8RT_NVM_ErrorCNT < 4)
					{
						u8RT_VR_Update_Step = RT_Set_Unlock_NVM;
					}
					else
					{
						u8RT_NVM_ErrorCNT = 0;
						u8EC_Auto_Power_On = 1;
						Oem_TriggerS0S5(SC_RT_VCore_WA, TurnOffRVCC);
					}

					u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_STEP16;
				}

			case RT_Lock_NVM:

				// STEP 17
				if (RT_Write_Reg(RT_NVM_Lock_Unlock_REG, RT_BYTE, (UINT8)(RT_NVM_Lock & 0xFF), 0))
				{
					u8RT_VR_Update_Step = RT_Update_Done;
				}
				else
				{
					u8RT_VR_Update_Step = RT_Update_Done;
					u8RT_VR_Fail_Status = Err_STEP17|Err_I2C_Fail_8;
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





