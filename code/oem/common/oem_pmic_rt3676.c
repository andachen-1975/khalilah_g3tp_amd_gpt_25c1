/*
 * TITLE: OEM_PMIC_UPDATE.C - cpu power ic control routine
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
#if (CONFIG_RICHTEK_RT3676)
#define RICHTEK_BIN_ADDRESS		0x0039800
#define RICHTEK_BIN_SIZE		0x1800
typedef struct richtek_header_struct
{
	char	customer[13];				/*	 Quanta	*/
	char	signture[20];				/*	 G7JC_UMA_x	*/
	char	date[8];					/*	 20250227	*/
	unsigned short	payload_length;		/*	 Full payload bytescount	*/
	unsigned char	checksum0[9];		/*	 GUI	*/
	unsigned char	CompatNum[3];		/*	 Definedin RIMS spec.	*/
	unsigned char	checksum1[8];		/*	 GUI	*/
	unsigned short	page_count;			/*	 Page switch count	*/
	unsigned short	cmd_count;			/*	 CMD count	*/
	unsigned char	address;			/*	 PMBus7-bits Address	*/
	unsigned char	reserved[60];		/*	 Fixed	*/
} richtek_header;

UINT16 u16RT_cmd_cnt ;

const char rts_customer_str[] = "Quanta";



#define BOARD_PMIC_ROM_TABLE_COUNT  sizeof(board_pmic_info)/sizeof(struct board_pmic_fw_info_struct)


/**
 * @brief Checks if the RT3676 ROM data exists at the specified memory address.
 *
 * This function verifies the presence of ROM data for the RT3676 PMIC by comparing
 * the customer string in the ROM header with a predefined string. If the ROM data
 * exists, it initializes several global variables with values from the ROM header.
 *
 * @return UINT8 Returns 1 if the ROM data exists and matches the expected customer string, 0 otherwise.
 */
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

		if (!memcmp(header->customer, &rts_customer_str[0], sizeof(rts_customer_str)-1))
		{
			//if (!memcmp(header->signture, &board_pmic_info[prj_index].signture[0], sizeof(board_pmic_info[prj_index].signture)-1))
			if (!memcmp(header->signture, &board_pmic_info[prj_index].signture[0], 8))
			{
				u8RT_PageCount = header->page_count;
				u16RT_cmd_cnt = header->cmd_count;
				u16RT_cmd_cnt_check = (u16RT_cmd_cnt >> 8) | (u16RT_cmd_cnt << 8);
				u8RT_PmicAddress = header->address<<1;
				u32_PMIC_Flash_Addr = (p_start_addr+(RICHTEK_BIN_SIZE*i));
				exist = 1;
				break;
			}
		}
	}

	return exist;
}

/**
 * @brief Writes a rom data to the RT3676 PMIC via I2C.
 *
 * This function reads a sequence of commands and data from a predefined memory
 * location (pointed to by RICHTEK_BIN_ADDRESS and offset by the size of the header),
 * and writes them to the RT3676 PMIC using the I2CCompatibleWrite2Read function.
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
	ulong_32 p_start_addr = u32_PMIC_Flash_Addr+ sizeof(richtek_header);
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

		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3676_Addr, (len+1), I2C_WR_BUFFER, 0, 0))
		{
			i = i+len+1+1;	// data size + data len  + cmd
			update_cmd_cnt++;
			DelayXms(1);
		}
		else
		{
			DelayXms(5);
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
 * @brief Sets the current page for the RT3676 PMIC by writing to the NVM page register.
 *
 * This function attempts to set the page number of the RT3676 PMIC by sending a command
 * over I2C. It retries up to 3 times if the operation fails.
 *
 * @param PageNo The page number to set.
 * @return TRUE if the page was successfully set, FALSE otherwise.
 */
UINT8 RT_Set_Page(UINT8 PageNo)
{
	UINT8 u8Retry = 0;
	I2C_WR_BUFFER[0] = RT3676_NVM_PAGE_REG;	/* Command Code */
	I2C_WR_BUFFER[1] = PageNo;

	do
	{
		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3676_Addr, 2, I2C_WR_BUFFER, 0, 0))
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
 * @brief Writes byte/word to a register of the RT3676 device via I2C.
 *
 * This function sends a command and associated data byte or word to the RT3676 device using the I2C interface.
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

		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3676_Addr, (ByteCount+1), I2C_WR_BUFFER, 0, 0))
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
 * @brief Block read from a register using SMBus protocol.
 *
 * This function attempts to read a block of data from a specified register address
 * via the SMBus interface. It retries up to 3 times in case of failure, with a 1 ms delay
 * between each attempt.
 *
 * @param Cmd       The command or register address to read from.
 * @param Data      Pointer to the buffer where the read data will be stored.
 * @param ByteCount Number of bytes to read (not used in this implementation).
 *
 * @return TRUE if the read operation is successful, FALSE otherwise.
 */
UINT8 RT_Read_RegBlock(UINT8 Cmd, UINT8 *Data, UINT8 ByteCount)
{
	UINT8 u8Retry = 0;

	do
	{
		DelayXms(1);

		if (bRSMBusBlock(RTVcore_SMBusCh, SMbusRBK, RTVcore3676_Addr, Cmd, Data, 0))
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
 * @brief Reads data from a register of the RT3676 PMIC via I2C protocol.
 *
 * This function sends a command to the RT3676 PMIC and reads one or two bytes of data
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

		if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3676_Addr, 1, I2C_WR_BUFFER, ByteCount, Data))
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
 * @brief Checks the processor ID by verifying manufacturer configuration and project code.
 *
 * This function reads the manufacturer configuration ID and project code from their respective
 * registers using RT_Read_Reg. It compares the read values with predefined constants to ensure
 * they match the expected processor identification. If either check fails, the function returns FALSE.
 * If both checks pass, the function returns TRUE.
 *
 * @return UINT8 Returns TRUE if both manufacturer configuration ID and project code match the expected values,
 *               otherwise returns FALSE.
 */
UINT8 RT_GET_PROC_ID(void)
{
	/* STEP 4 : Check MFR_CONFIG_ID */
	if (RT_Read_RegBlock(RT3676_MFR_CONFIG_ID_REG, (UINT8 *) &u8RT_MFR_CONFIG_ID, 1) == TRUE)
	{
		if (u8RT_MFR_CONFIG_ID != RT3676_MFR_CONFIG_ID)
		{
			return FALSE;
		}
	}

	/* STEP 4 : Check MFR_PROJECT_CODE */
	if (RT_Read_RegBlock(RT3676_MFR_PROJ_CODE_REG, (UINT8 *) &u16RT_MFR_PROJ_CODE, 1) == TRUE)
	{
		if (u16RT_MFR_PROJ_CODE != RT3676_MFR_PROJ_CODE)
		{
			return FALSE;
		}
	}

	return TRUE;
}

/**
 * @brief Checks the manufacturer ID, model, and revision of the RT3676 PMIC.
 *
 * This function reads the manufacturer ID, model, and revision registers of the RT3676 PMIC.
 * It compares the read values with the expected constants (RT3676_MFR_ID, RT3676_MFR_MODEL, RT3676_MFR_REVISION).
 * If any of the values do not match the expected constants, the function returns FALSE.
 * If all values match, the function returns TRUE.
 *
 * @return TRUE if all manufacturer information matches the expected values, FALSE otherwise.
 */
UINT8 RT_GET_MFR_ID(void)
{
	/* STEP 4 : Check MFR_ID (0x99) */
	if (RT_Read_RegBlock(RT3676_MFR_ID_REG, (UINT8 *) &u16RT_MFR_ID, 2) == TRUE)
	{
		if (u16RT_MFR_ID != RT3676_MFR_ID)
		{
			return FALSE;
		}
	}

	/* STEP 4 : Check MFR_MODEL (0x9A) */
	if (RT_Read_RegBlock(RT3676_MFR_MODEL_REG, (UINT8 *) &u16RT_MFR_MODEL, 2) == TRUE)
	{
		if (u16RT_MFR_MODEL != RT3676_MFR_MODEL)
		{
			return FALSE;
		}
	}

	/* STEP 4 : Check MFR_REVISION (0x9B)*/
	if (RT_Read_RegBlock(RT3676_MFR_REVISION_REG, (UINT8 *) &u16RT_MFR_REVISION, 2) == TRUE)
	{
		if (u16RT_MFR_REVISION != RT3676_MFR_REVISION)
		{
			return FALSE;
		}
	}

	return TRUE;
}

/**
 * @brief Checks the NVM (Non-Volatile Memory) status of the RT3676 device.
 *
 * This function sets the device page to RT3676_PAGE50 and attempts to read the NVM status register
 * up to two times. If the register is successfully read and the 'nvm_not_reload' mask is set,
 * the function sets the page back to RT3676_PAGE0 and returns TRUE, indicating that the NVM has not reloaded.
 * If the register read fails, it waits for 1 ms before retrying. If both attempts fail or the mask is not set,
 * the function returns FALSE.
 *
 * @return TRUE if NVM status indicates 'not reloaded', FALSE otherwise.
 */
UINT8 RT3676_GET_NVM_Status(void)
{
	UINT8 i = 0;
	RT_Set_Page(RT3676_PAGE50);

	for (i = 0; i < 2 ; i++)
	{
		if (RT_Read_Reg(RT3676_NVM_STATUS_REG, &u8RT_NVM_STATUS, 1))
		{
			if (IS_MASK_SET(u8RT_NVM_STATUS,nvm_not_reload))
			{
				RT_Set_Page(RT3676_PAGE0);
				return TRUE;
			}
		}
		else
		{
			DelayXms(1);
		}
	}

	return FALSE;
}

/**
 * @brief Checks the firmware version of the RT3676 PMIC.
 *
 * This function reads the firmware version registers (LSB and MSB) from the RT3676 PMIC
 * and compares them with the expected values. If the read operation fails or the values
 * do not match the expected firmware version, the function returns FALSE and updates
 * the failure status. Otherwise, it returns TRUE.
 *
 * @return TRUE if the firmware version matches the expected values and all I2C reads succeed,
 *         FALSE otherwise.
 */
UINT8 RT_GET_FW_Version(void)
{
	/* STEP 5/14 : Check FW_VERSION (0xEF)*/
	if (RT_Read_Reg(RT3676_FW_VERSION_REG, (UINT8 *) &u16RT_FW_VERSION, 2))
	{
		if (u16RT_FW_VERSION != RT3676_FW_VERSION)
		{
			u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_I2C_Fail_3;
			return FALSE;
		}
	}
	else
	{
		u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_I2C_Fail_3;
		return FALSE;
	}

	/* STEP 5/14 : Check Checksum (0xF0) */
	if (RT_Read_Reg(RT3676_NVM_CRC_REG, (UINT8 *) &u32RT_CRC, 4))
	{
		if ((UINT16)u32RT_CRC != u16RT_CRC_Value) // Compare to expected CRC value
		{
			u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_I2C_Fail_3;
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
 * @brief Reads and verifies the manufacturer project code from the RT3676 PMIC.
 *
 * This function reads the manufacturer project code register from the RT3676 PMIC.
 * If the read operation is successful and the value matches the expected project code,
 * the function returns TRUE. Otherwise, it returns FALSE.
 *
 * @return TRUE if the manufacturer project code matches the expected value, FALSE otherwise.
 */
UINT8 RT_GET_MFR_PROJ_CODE(void)
{
	/* STEP 14 : Check MFR_PROJECT_CODE (0x9F) */
	if (RT_Read_RegBlock(RT3676_MFR_PROJ_CODE_REG, (UINT8 *) &u16RT_MFR_PROJ_CODE, 1)== TRUE)
	{
		if (u16RT_MFR_PROJ_CODE == RT3676_MFR_PROJ_CODE) // Compare to expected MFR_PROJ_CODE value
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
UINT8 RT_SET_Unlock_NVM(void)
{
	if (RT_Write_Reg(RT3676_NVM_Lock_Unlock_REG, RT_WORD, RT3676_NVM_Unlock_LSB, RT3676_NVM_Unlock_MSB))
	{
		return TRUE;
	}

	return FALSE;
}

/**
 * @brief Checks the status of the NVM operation for the RT3676 PMIC.
 *
 * This function reads the NVM status register of the RT3676 PMIC via I2C.
 * It checks if the 'nvm_not_finished' bit is set in the register value,
 * indicating that the NVM operation is still in progress.
 *
 * @return TRUE if the NVM operation is not finished, FALSE otherwise.
 */
UINT8 RT_GET_NVM_Status_af(void)
{
	if (RT_Read_Reg(RT3676_NVM_STATUS_REG, I2C_RD_BUFFER, 1))
	{
		if (IS_MASK_SET(I2C_RD_BUFFER[0],nvm_not_finished))
		{
			return TRUE;
		}
	}

	return FALSE;
}

/**
 * @brief Checks if the NVM restore operation is complete.
 *
 * This function reads the NVM status register of the RT3676 PMIC via I2C.
 * If the register value matches the expected restore value, it returns TRUE,
 * indicating that the NVM restore operation is done. Otherwise, it returns FALSE.
 *
 * @return TRUE if NVM restore is complete, FALSE otherwise.
 */
UINT8 RT_GET_NVM_Status_done(void)
{
	if (RT_Read_Reg(RT3676_NVM_STATUS_REG, I2C_RD_BUFFER, 1))
	{
		if (I2C_RD_BUFFER[0] == RT3676_NVM_ReStore_Value)
		{
			return TRUE;
		}
	}

	return FALSE;
}


/**
 * @brief Updates the RT3676 PMIC firmware and configuration.
 *
 * This function performs a multi-step update process for the RT3676 PMIC, including:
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
UINT8 RT3676_Update_Function(void)
{
	//if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
	{
		if (!check_rt_romdata_exist())
		{
			return TRUE;
		}

		/* NVM -> RAM store time */
		DelayXms(5);
		u8RT_VR_Update_Step = RT_Check_NVM_Status_Id;
		SET_MASK(u8RTM_EVENT, stop_smbus);	/* Avoid SMbus cmd overlap */
		RTK_VR_FW_ON();						/* Need RTK_VR_FW turn to high to perform update FW */

		while (u8RT_VR_Update_Step != RT_Update_Finish)
		{
			switch (u8RT_VR_Update_Step)
			{
			case RT_Check_NVM_Status_Id :

				/* STEP 3 : check NVM status */
				if (RT3676_GET_NVM_Status())
				{
					u8RT_VR_Update_Step = RT_Check_MFR_Id;
				}
				else
				{
					DelayXms(1);

					if (RT3676_GET_NVM_Status())
					{
						u8RT_VR_Update_Step = RT_Check_MFR_Id;
					}
					else
					{
						/* reload data from NVM to register is not done */
						u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_STEP3;
						u8RT_VR_Update_Step = RT_Update_Done;
					}
				}

				break;

			case RT_Check_MFR_Id :

				/* STEP 4 :  Check MFR_ID, MFR_MODEL, MFR_REVISION */
				if (RT_GET_MFR_ID())
				{
					u8RT_VR_Update_Step = RT_Check_PR_Id;
				}
				else
				{
					if (RT_GET_MFR_ID())
					{
						/* STEP 5 : retry to read production id */
						u8RT_VR_Update_Step = RT_Check_PR_Id;
					}
					else
					{
						/* The product is not correct */
						u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_STEP4;
						u8RT_VR_Update_Step = RT_Update_Done;
					}
				}

				break;

			case RT_Check_PR_Id :

				/* STEP 5 :  check MFR_CONFIG_ID and MFR_PROJECT_CODE */
				if (RT_GET_PROC_ID())
				{
					u8RT_VR_Update_Step = RT_Check_FW_Version;
				}
				else
				{
					if (RT_GET_PROC_ID())
					{
						/* STEP 5 : retry to read production id */
						u8RT_VR_Update_Step = RT_Check_FW_Version;
					}
					else
					{
						u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_STEP5;
						u8RT_VR_Update_Step = RT_Update_Done;
					}
				}

				break;

			case RT_Check_FW_Version:

				/* STEP 5 : check FW version */
				if (RT_GET_FW_Version())
				{
					u8RT_VR_Update_Step = RT_Update_Done;
					//u8RT_VR_Update_Step = RT_Unlock_NVM;
				}
				else
				{
					u8RT_VR_Update_Step = RT_Unlock_NVM;
				}

				break;

			case RT_Unlock_NVM:

				/* STEP 7 : NVM Unlock mode */
				if (RT_SET_Unlock_NVM())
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
				/* STEP 9 : NVM Store register data */
				RT_Set_Page(RT3676_PAGE50);
				I2C_WR_BUFFER[0] = RT3676_NVM_Store;

				if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3676_Addr, 1, I2C_WR_BUFFER, 0, 0))
				{
					/* STEP 10 : wait RAM to NVM store time */
					DelayXms(250);
					DelayXms(250);

					/* STEP 11 : */
					if (RT_GET_NVM_Status_af())
					{
						u8RT_VR_Update_Step = RT_ReStore_NVM;
					}
					else
					{
						DelayXms(100);

						if (RT_GET_NVM_Status_af())
						{
							u8RT_VR_Update_Step = RT_ReStore_NVM;
						}
						else
						{
							u8RT_VR_Update_Step = RT_Lock_NVM;
							u8RT_VR_Fail_Status = Err_STEP11|Err_I2C_Fail_4;
						}
					}
				}
				else
				{
					u8RT_VR_Update_Step = RT_Lock_NVM;
					u8RT_VR_Fail_Status = Err_STEP9|Err_I2C_Fail_6;
				}

				break;

			case RT_ReStore_NVM:
				/* STEP 12 : NVM Restore mode */
				RT_Set_Page(RT3676_PAGE50);
				I2C_WR_BUFFER[0] = RT3676_NVM_ReStore;

				if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore3676_Addr, 1, I2C_WR_BUFFER, 0, 0))
				{
					/* STEP 13 : wait restore time from NVM to RAM */
					DelayXms(1);

					/* STEP 14 : Check NVM Status */
					if (RT_GET_NVM_Status_done())
					{
						u8RT_VR_Update_Step = RT_Check_FW_Version_af;
					}
					else
					{
						DelayXms(1);

						if (RT_GET_NVM_Status_done())
						{
							u8RT_VR_Update_Step = RT_Check_FW_Version_af;
						}
						else
						{
							u8RT_VR_Fail_Status = Err_STEP14|Err_I2C_Fail_4;
							u8RT_VR_Update_Step = RT_Lock_NVM;
						}
					}
				}
				else
				{
					u8RT_VR_Fail_Status = Err_STEP12|Err_I2C_Fail_7;
					u8RT_VR_Update_Step = RT_Lock_NVM;
				}

				break;

			case RT_Check_FW_Version_af:
				/* Add read FW version */
				RT_Set_Page(RT3676_PAGE0);

				if (RT_GET_FW_Version())
				{
					u8RT_VR_Update_Step = RT_Check_CRC_CRC2_af;
					u8RT_NVM_ErrorCNT = 0;
				}
				else
				{
					u8RT_NVM_ErrorCNT++;

					if (u8RT_NVM_ErrorCNT < 4)
					{
						u8RT_VR_Update_Step = RT_Unlock_NVM;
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

			case RT_Check_CRC_CRC2_af:
				RT_Set_Page(RT3676_PAGE0);

				/* add to read NFR PROJECT CODE */
				if (RT_GET_MFR_PROJ_CODE())
				{
					u8RT_VR_Update_Step = RT_Lock_NVM;
				}
				else
				{
					u8RT_NVM_ErrorCNT++;

					if (u8RT_NVM_ErrorCNT < 4)
					{
						u8RT_VR_Update_Step = RT_Unlock_NVM;
					}
					else
					{
						u8RT_NVM_ErrorCNT = 0;
						u8EC_Auto_Power_On = 1;
						Oem_TriggerS0S5(SC_RT_VCore_WA, TurnOffRVCC);
					}

					u8RT_VR_Fail_Status = u8RT_VR_Fail_Status|Err_STEP15;
				}

			case RT_Lock_NVM:
				RT_Set_Page(RT3676_PAGE0);

				/* STEP 25 : NVM Unlock */
				if (RT_Write_Reg(RT3676_NVM_Lock_Unlock_REG, RT_WORD, 0x00, 0x00))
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
				HookRT_FW_Offset();
				u8RT_VR_Update_Step = RT_Update_Finish;
				break;
			}
		}
	}
	RTK_VR_FW_OFF();
	CLEAR_MASK(u8RTM_EVENT, stop_smbus);
	return TRUE;
}
#endif	/* end of (CONFIG_RICHTEK_RT3676) */
#endif	/* end of (PMIC_FW_UPDATE_RICHTEK) */