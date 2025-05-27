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
#if (CONFIG_RICHTEK_RT3674)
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

/**
 * @brief Checks if the RT3674 ROM data exists at the specified memory address.
 *
 * This function verifies the presence of ROM data for the RT3674 PMIC by comparing
 * the customer string in the ROM header with a predefined string. If the ROM data
 * exists, it initializes several global variables with values from the ROM header.
 *
 * @return UINT8 Returns 1 if the ROM data exists and matches the expected customer string, 0 otherwise.
 */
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

/**
 * @brief Writes a page of data to the RT3674 PMIC via I2C.
 *
 * This function reads a sequence of commands and data from a predefined memory
 * location (pointed to by RICHTEK_BIN_ADDRESS and offset by the size of the header),
 * and writes them to the RT3674 PMIC using the I2CCompatibleWrite2Read function.
 * Each command consists of a command byte, a length byte, and the associated data.
 * The function attempts to write each command up to 3 times in case of failure.
 *
 * @return UINT8 Returns 1 on successful completion of all commands, 0 otherwise.
 *
 * @note The function updates the global variable u16update_cmd_cnt with the number
 *       of successfully written commands.
 * @note The function relies on the global variables u16RT_cmd_cnt_check and
 *       u16update_cmd_cnt.
 */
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
		/* the edata define
		 * edata[i] : command
		 * edata[i+1] : data length
		 * edata[i+2] : data
		 */
		I2C_WR_BUFFER[0] = edata[i];
		len = edata[i+1];
		memcpy((unsigned char*)&I2C_WR_BUFFER[1],
			   (unsigned char*)&edata[i+2],
			   len);

		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3674_Addr, (len+1), I2C_WR_BUFFER, 0, 0))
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

/**
 * @brief Sets the current page for the RT3674 PMIC by writing to the NVM page register.
 *
 * This function attempts to set the page number of the RT3674 PMIC by sending a command
 * over I2C. It retries up to 3 times if the operation fails.
 *
 * @param PageNo The page number to set.
 * @return TRUE if the page was successfully set, FALSE otherwise.
 */
UINT8 RT_Set_Page(UINT8 PageNo)
{
	UINT8 u8Retry = 0;
	I2C_WR_BUFFER[0] = RT_NVM_PAGE_REG;	/* Command Code */
	I2C_WR_BUFFER[1] = PageNo;

	do
	{
		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3674_Addr, 2, I2C_WR_BUFFER, 0, 0))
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

/**
 * @brief Writes data to a register of the RT3674 device via I2C.
 *
 * This function sends a command and associated data bytes to the RT3674 device using the I2C interface.
 * It supports writing either one or two data bytes, depending on the value of ByteCount.
 * The function retries the write operation up to 3 times if it fails.
 *
 * @param Cmd        The command code to send to the device.
 * @param ByteCount  The number of data bytes to write (1 or 2).
 * @param LowByte    The low byte of data to write.
 * @param HighByte   The high byte of data to write (used only if ByteCount is 2).
 *
 * @return TRUE if the write operation succeeds, FALSE otherwise.
 */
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

		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3674_Addr, (ByteCount+1), I2C_WR_BUFFER, 0, 0))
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

/**
 * @brief Reads data from a register of the RT3674 PMIC via I2C.
 *
 * This function sends a command to the RT3674 PMIC and reads one or two bytes of data
 * from the specified register using the I2C interface. It attempts the read operation
 * up to three times in case of failure.
 *
 * @param Cmd       The command code (register address) to read from.
 * @param Data      Pointer to a variable where the read data will be stored.
 *                  If ByteCount is 1, only the lower 8 bits are valid.
 *                  If ByteCount is 2, both bytes are combined into a 16-bit value.
 * @param ByteCount Number of bytes to read (1 or 2).
 *
 * @return TRUE if the read operation is successful, FALSE otherwise.
 */
UINT8 RT_Read_Reg(UINT8 Cmd, UINT8 *Data, UINT8 ByteCount)
{
	UINT8 u8Retry = 0;
	I2C_RD_BUFFER[0] = 0x00;	/* Clear Read Buffer */
	I2C_RD_BUFFER[1] = 0x00;
	I2C_WR_BUFFER[0] = Cmd;		/* Command Code */

	do
	{
		DelayXms(1);

		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3674_Addr, 1, I2C_WR_BUFFER, ByteCount, I2C_RD_BUFFER))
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

/**
 * @brief Retrieves and verifies the product ID from the RT3674 PMIC.
 *
 * This function reads the product ID register of the RT3674 PMIC and compares
 * it against the expected product ID (RT_PRODUCT_ID). If the read operation is
 * successful and the product ID matches, the function returns TRUE. Otherwise,
 * it returns FALSE.
 *
 * @return TRUE if the product ID is successfully read and matches RT_PRODUCT_ID, FALSE otherwise.
 */
UINT8 RT_GET_PROC_ID(void)
{
	if (RT_Read_Reg(RT_PRODUCT_ID_REG, &u8RT_PRODUCT_ID, 1) == TRUE)
	{
		if (u8RT_PRODUCT_ID == RT_PRODUCT_ID)
		{
			return TRUE;
		}
	}

	return FALSE;
}

/**
 * @brief Checks the NVM (Non-Volatile Memory) status by verifying data consistency via I2C communication.
 *
 * This function reads a sequence of commands and data from a predefined memory region and communicates with
 * a PMIC device using I2C. For each command, it writes or reads data to/from the device and verifies that the
 * data read matches the expected values. The function retries failed operations up to three times.
 *
 * @return TRUE if all commands are successfully verified and match the expected data; FALSE otherwise.
 */
UINT8 RT_Check_NVM_Status(void)
{
	ulong_32 p_start_addr = RICHTEK_BIN_ADDRESS+ sizeof(richtek_header);
	const unsigned char *edata = (const unsigned char *)(p_start_addr);
	UINT8 retry = 3;
	UINT16 update_cmd_cnt = 0;
	UINT32 i ;
	UINT16 len, index;
	i = 0;

	do
	{
		I2C_WR_BUFFER[0] = edata[i];
		len = edata[i+1];
		memcpy((unsigned char*)&I2C_WR_BUFFER[1],
			   (unsigned char*)&edata[i+2],
			   len);

		if (I2C_WR_BUFFER[0] == RT_NVM_PAGE_REG)
		{
			/* set page command */
			if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3674_Addr, 2, I2C_WR_BUFFER, 0, 0))
			{
				i = i+len+1+1;	// data size + data len  + cmd
				update_cmd_cnt++;
			}
			else
			{
				retry--;
			}
		}
		else
		{
			if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3674_Addr, 1, I2C_WR_BUFFER, len, I2C_RD_BUFFER))
			{
				index = 0;

				while (index < len)
				{
					if (I2C_RD_BUFFER[index] != edata[i+2+index])
					{
						/* the data is not matched */
						retry = 0;
						break;
					}

					index ++;

					if (index == len)
					{
						i = i+len+1+1;	// data size + data len  + cmd
						update_cmd_cnt++;
					}
				}
			}
			else
			{
				retry--;
			}
		}
	}
	while ((update_cmd_cnt<u16RT_cmd_cnt_check) && (retry>0));

	u16update_cmd_cnt = update_cmd_cnt;

	if ((!retry)||(update_cmd_cnt!=u16RT_cmd_cnt_check))
	{
		return FALSE;
	}

	return TRUE;
}

/**
 * @brief Checks the firmware version of the RT3674 PMIC.
 *
 * This function reads the firmware version registers (LSB and MSB) from the RT3674 PMIC
 * and compares them with the expected values. If the read operation fails or the values
 * do not match the expected firmware version, the function returns FALSE and updates
 * the failure status. Otherwise, it returns TRUE.
 *
 * @return TRUE if the firmware version matches the expected values and all I2C reads succeed,
 *         FALSE otherwise.
 */
UINT8 RT_Check_FW_Version(void)
{
	// 0xEF - FW_VERSION
	if (RT_Read_Reg(RT_FW_VERSION_LSB_REG, &u8RT_FW_VERSION_LSB, 1))
	{
		if (u8RT_FW_VERSION_LSB != RT_FW_VERSION_LSB)
		{
			return FALSE;
		}
	}
	else
	{
		u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_I2C_Fail_3;
		return FALSE;
	}

	if (RT_Read_Reg(RT_FW_VERSION_MSB_REG, &u8RT_FW_VERSION_MSB, 1))
	{
		if (u8RT_FW_VERSION_MSB != RT_FW_VERSION_MSB)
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

/**
 * @brief Checks the CRC1 value read from the hardware register against the expected CRC1 value.
 *
 * This function reads the CRC1 value from the RT_NVM_CRC1_REG register and compares it to the
 * predefined RT_CRC1 constant. If the read operation is successful and the values match,
 * the function returns TRUE. Otherwise, it returns FALSE.
 *
 * @return TRUE if the CRC1 value matches the expected value, FALSE otherwise.
 */
UINT8 RT_Check_CRC1_CRC2(void)
{
	if (RT_Read_Reg(RT_NVM_CRC1_REG, &u8RT_CRC1, 1))
	{
		if (u8RT_CRC1 == RT_CRC1_VALUE) // Compare to expected CRC value
		{
			return TRUE;
		}
	}

	return FALSE;
}

/**
 * @brief Unlocks the NVM (Non-Volatile Memory) by writing a specific unlock sequence to the NVM lock/unlock register.
 *
 * This function attempts to unlock the NVM by sequentially writing three unlock values
 * (RT_NVM_Unlock_1, RT_NVM_Unlock_2, RT_NVM_Unlock_3) to the RT_NVM_Lock_Unlock_REG register.
 * Each write operation must succeed for the unlock process to complete successfully.
 *
 * @return TRUE if all unlock steps succeed and the NVM is unlocked; FALSE otherwise.
 */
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

/**
 * @brief Updates the RT3674 PMIC firmware and configuration.
 *
 * This function performs a multi-step update process for the RT3674 PMIC, including:
 * - Checking for the existence of ROM data.
 * - Performing a sequence of steps to unlock, write, store, and lock NVM (Non-Volatile Memory).
 * - Verifying firmware version and CRC values before and after update.
 * - Handling I2C communication and error conditions at each step.
 * - Managing update state through a state machine implemented with a switch-case structure.
 *
 * The function uses several helper functions and macros for hardware interaction, error handling,
 * and state management. It ensures that the update process is robust by retrying certain steps
 * and triggering system-level actions if repeated failures occur.
 *
 * @return TRUE Always returns TRUE after the update process completes.
 */
UINT8 RT3674_Update_Function(void)
{
	//if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
	{
		if (!check_rt_romdata_exist())
		{
			return TRUE;
		}

		u8RT_VR_Update_Step = RT_Get_PR_Id;
		SET_MASK(u8RTM_EVENT, stop_smbus);	/* Avoid SMbus cmd overlap */
		RTK_VR_FW_ON();						/* Need RTK_VR_FW turn to high to perform update FW */

		while (u8RT_VR_Update_Step != RT_Update_Done)
		{
			switch (u8RT_VR_Update_Step)
			{
			case RT_Get_PR_Id :

				/* STEP 4 :  read production id */
				if (RT_GET_PROC_ID())
				{
					u8RT_VR_Update_Step = RT_Get_CRC1_CRC2;
				}
				else
				{
					if (RT_GET_PROC_ID())
					{
						/* STEP 5 : retry to read production id */
						u8RT_VR_Update_Step = RT_Get_CRC1_CRC2;
					}
					else
					{
						u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_STEP5;
						u8RT_VR_Update_Step = RT_Update_Done;
					}
				}

				break;

			case RT_Get_CRC1_CRC2:

				/* STEP 6 : check CRC */
				if (RT_Check_CRC1_CRC2())
				{
					u8RT_VR_Update_Step = RT_Get_FW_Version;
				}
				else
				{
					DelayXms(1);

					if (RT_Check_CRC1_CRC2())
					{
						u8RT_VR_Update_Step = RT_Get_FW_Version;
					}
					else
					{
						u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_STEP6;
						u8RT_VR_Update_Step = RT_Update_Done;
					}
				}

				break;

			case RT_Get_FW_Version:
				/* Add read FW version */
				RT_Set_Page(RT_PAGE02);

				if (RT_Check_FW_Version())
				{
					u8RT_VR_Update_Step = RT_Set_Unlock_NVM;
				}
				else
				{
					u8RT_VR_Update_Step = RT_Set_Unlock_NVM;
					//u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_STEP5;
				}

				break;

			case RT_Get_NVM_Status:
				// SETP 3
				u8RT_VR_Fail_Status = 0;

				if (RT_Check_NVM_Status())
				{
					u8RT_VR_Update_Step = RT_Set_Unlock_NVM;
				}
				else
				{
					u8RT_VR_Update_Step = RT_Update_Done;
					u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_STEP3;
				}

				break;

			case RT_Set_Unlock_NVM:

				/* STEP 7 : NVM Unlock mode */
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

				/* STEP 8 : NVM Write data */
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
				/* STEP 17 : NVM Store register data */
				I2C_WR_BUFFER[0] = RT_NVM_Store_REG;
				I2C_WR_BUFFER[1] = RT_NVM_Store;

				if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3674_Addr, 2, I2C_WR_BUFFER, 0, 0))
				{
					// STEP 10
					DelayXms(200);
					DelayXms(250);
					I2C_WR_BUFFER[0] = RT_NVM_Check_ReStore_REG;
					I2C_WR_BUFFER[1] = RT_NVM_Check_ReStore;

					if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3674_Addr, 2, I2C_WR_BUFFER, 0, 0))
					{
						u8RT_VR_Update_Step = RT_ReStore_NVM;
					}
				}
				else
				{
					u8RT_VR_Fail_Status = Err_STEP9|Err_I2C_Fail_6;
				}

				break;

			case RT_ReStore_NVM:
				/* STEP 19 : NVM Restore mode */
				I2C_WR_BUFFER[0] = RT_NVM_Store_REG;
				I2C_WR_BUFFER[1] = RT_NVM_ReStore;

				if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3674_Addr, 2, I2C_WR_BUFFER, 0, 0))
				{
					DelayXms(1);
					/* STEP 21 : check status */
					I2C_WR_BUFFER[0] = RT_NVM_STATUS_REG;

					if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3674_Addr, 1, I2C_WR_BUFFER, 1, I2C_RD_BUFFER))
					{
						u8RT_NVM_STATUS = I2C_RD_BUFFER[0];

						if (I2C_RD_BUFFER[0] == RT_NVM_ReStore_Value)
						{
							/* STEP 23 : Read validation */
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
					}
				}
				else
				{
					u8RT_VR_Fail_Status = Err_STEP12|Err_I2C_Fail_7;
				}

				break;

			case RT_Get_FW_Version_af:
				/* Add read FW version */
				RT_Set_Page(RT_PAGE02);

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

				/* add to read CRC */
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

				/* STEP 25 : NVM Unlock */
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

#endif	/* end of (CONFIG_RICHTEK_RT3674) */
#endif	/* end of (PMIC_FW_UPDATE_RICHTEK) */

