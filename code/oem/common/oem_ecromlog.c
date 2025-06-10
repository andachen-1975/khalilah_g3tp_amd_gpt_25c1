/**
 * @copyright Copyright (c) Quanta Computer Inc.
 *
 * @file
 * @brief OEM EC ROM log access for C code files.
 *
 * This module provides functions and definitions to access the internal flash memory
 * of the Embedded Controller (EC) for logging purposes. It is designed for OEM use,
 * enabling secure and efficient read/write operations to the EC's internal ROM/flash.
 * The implementation ensures data integrity and supports log retrieval for debugging
 * and maintenance tasks.
 *
 * @note This code is intended for use with Quanta OEM EC firmware and may require
 * adaptation for other hardware platforms.
 */

/* Include all header file */
#include "..\include.h"
#include "oem_include.h"

/*
 * Local Parameter Process Definition
 */
#define DEBUG_ECROM_LOG			FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_ECROM_LOG)
	#define ECROM_LOG_RamDebug(x)	RamDebug(x)
#else
	#define ECROM_LOG_RamDebug(x)   {}
#endif

/*-----------------------------------------------------------------------------
 * Local Parameter Process Definition
 *---------------------------------------------------------------------------*/
/*
 * setting SPI flash read mode
 */
#if 0
/**
 * @brief Sets the SPI flash read mode by configuring the FLHCTRL1R register.
 *
 * This function clears the current SPI flash read mode bits (SPIFR0, SPIFR1, SPIFR2)
 * in the FLHCTRL1R register and sets them according to the specified read mode.
 *
 * @param Mode The desired SPI flash read mode. Possible values:
 *             - SPIReadMode_0: Standard read mode.
 *             - SPIReadMode_1: Fast read mode.
 *             - SPIReadMode_2: Fast Read Dual Output (DOFR).
 *             - SPIReadMode_3: Fast Read Dual Input/Output (DIOFR).
 *             - SPIReadMode_4: Fast Read Quad Input/Output (QIOFR).
 *
 * If an invalid mode is provided, the function does nothing.
 */
void set_spiflash_read_mode(UINT8 Mode)
{
	CLEAR_MASK(FLHCTRL1R, SPIFR0+SPIFR1+SPIFR2);

	switch (Mode)
	{
	case SPIReadMode_0:                     /* read mode */
		break;

	case SPIReadMode_1:                     /* Fast read mode */
		SET_MASK(FLHCTRL1R, SPIFR0);
		break;

	case SPIReadMode_2:                     /* DOFR (Fast Read Dual Output) */
		SET_MASK(FLHCTRL1R, SPIFR1);
		break;

	case SPIReadMode_3:                     /* DIOFR (Fast Read Dual Input/Output) */
		SET_MASK(FLHCTRL1R, SPIFR0+SPIFR1);
		break;

	case SPIReadMode_4:                     /* QIOFR (Fast Read Quad input/Output) */
		SET_MASK(FLHCTRL1R, SPIFR2);
		break;

	default:
		break;
	}
}

/**
 * @brief Changes the Serial Flash Discoverable Parameters (SFDP) mode based on the selected option.
 *
 * This function configures the HSPICTRL4 register to set the appropriate SFDP mode.
 * It first clears the BIT1 and BIT7 bits in HSPICTRL4, then sets the register to the initial SFDP value.
 * Depending on the 'select' parameter, it enables Quad or Dual I/O modes by setting the corresponding bits.
 *
 * @param select The SFDP mode to select. Possible values:
 *        - SFDP_NO_QD: No Quad or Dual I/O mode enabled.
 *        - SFDP_QuadEnable: Enables Quad I/O mode (sets BIT1).
 *        - SFDP_DualIOEnable: Enables Dual I/O mode (sets BIT7).
 */
void ChangeSFDP(BYTE select)
{
	CLEAR_MASK(HSPICTRL4, BIT1+BIT7);
	HSPICTRL4 = u8SFDP_Init;

	switch (select)
	{
	case SFDP_NO_QD:
		break;

	case SFDP_QuadEnable:
		SET_MASK(HSPICTRL4, BIT1);
		break;

	case SFDP_DualIOEnable:
		SET_MASK(HSPICTRL4, BIT7);
		break;

	default:
		break;
	}
}

//-----------------------------------------------------------------------------
// Check SPI ROM Vendor
//-----------------------------------------------------------------------------
const QuadSetting code QETalbe[]=
{
	//-----------------------------------------------------------------------------------------
	// | Vendor | Status number | Write Status1 | Write Status2 | Read Quad Command | Quad Flag
	//-----------------------------------------------------------------------------------------
	//{Winbond, 2,  0x00,   0x02,   0x35,   0x02},
	{EON,       1,  0x40,   0x00,   0x05,   0x40},
	//{MXIC,        1,  0x40,   0x00,   0x05,   0x40}

};

/**
 * @brief Enables Quad mode for the SPI flash device.
 *
 * This function reads the SPI flash device ID and searches for the corresponding
 * quad enable settings in the QETalbe array. If a matching VendorID is found,
 * it sets the appropriate status registers and command values, then enables
 * the Quad Enable (QE) bit for the device.
 *
 * The function performs the following steps:
 * 1. Reads the SPI device ID using Do_SPI_Read_ID().
 * 2. Iterates through the QETalbe array to find a matching VendorID.
 * 3. If a match is found, sets the status and command variables accordingly.
 * 4. Calls Do_SET_Quad_Enable_Bit() to enable the Quad mode.
 *
 * Note: The function assumes that QETalbe, SPIID, Status_Number, Status1,
 * Status2, QE_CMD, QE_BIT, and Do_SET_Quad_Enable_Bit() are defined elsewhere.
 */
void Quad_Enable(void)
{
	BYTE index;
	//OEM_SPI_Read_ID();      // To read SIP ID
	Do_SPI_Read_ID();

	for (index=0; index<(sizeof(QETalbe)/sizeof(QuadSetting)); index++)
	{
		if (SPIID == QETalbe[index].VendorID)
		{
			Status_Number = QETalbe[index].Statusnumber;
			Status1 = QETalbe[index].Status1;
			Status2 = QETalbe[index].Status2;
			QE_CMD  = QETalbe[index].QECMD;
			QE_BIT  = QETalbe[index].QEBIT;
			Do_SET_Quad_Enable_Bit();
			break;
		}
	}
}
#endif

//-----------------------------------------------------------------------------
#if (EC_ROM_LOG_SUPPORT)

/**
 * @brief Reads the EC ROM log into the SPI buffer.
 *
 * This function clears the SPI buffer, selects the internal SPI,
 * reads the SPI device ID, and then reads 256 bytes from the EC log address
 * into the SPI buffer. The functionality is enabled only if MIRROR_CODE_SUPPORT
 * is defined.
 */
void Oem_ReadECRomLog(void)
{
#ifdef MIRROR_CODE_SUPPORT
	memset(SPIBuffer,0,256);
	ec_select_internal_spi();
	Do_SPI_Read_ID();
	Do_SPI_Read_256Bytes(SPIBuffer,ECLOG_ADDR);
#else
#endif /*MIRROR_CODE_SUPPORT*/
}

/**
 * @brief Erases the EC ROM log area.
 *
 * This function erases a specific section of the EC ROM log, using either a 1KB or 4KB erase command
 * depending on the flash size configuration. It performs the following steps:
 *   1. Determines the appropriate erase command based on the flash size.
 *   2. Selects the internal SPI interface.
 *   3. Unlocks all SPI write protections.
 *   4. Enables SPI write operations.
 *   5. Issues the erase command to the specified EC log address.
 *   6. Disables SPI write operations.
 *
 * The function is only compiled if MIRROR_CODE_SUPPORT is defined.
 */
void Oem_EraseECRomLog(void)
{
#ifdef MIRROR_CODE_SUPPORT
	BYTE erase_cmd = SPICmd_Erase1KByte;

	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)>CnstFLHCTRL5R_EFlash_Size_256K)
	{
		erase_cmd = SPICmd_Erase4KByte;
	}

	ec_select_internal_spi();
	Do_SPI_Write_Status(SPIStatus_UnlockAll);
	Do_SPI_Write_Enable();
	Do_SPI_Erase(erase_cmd,ECLOG_ADDR);
	Do_SPI_Write_Disable();
#else
#endif /*MIRROR_CODE_SUPPORT*/
}


/**
 * @brief Saves the EC ROM log to flash memory.
 *
 * This function handles the process of saving the EC ROM log by erasing the appropriate
 * flash memory sector and writing the log data. The erase command used depends on the
 * detected flash size. The function performs the following steps:
 *   1. Determines the erase command based on the flash size.
 *   2. Selects the internal SPI interface.
 *   3. Reads the SPI flash ID.
 *   4. Unlocks all SPI flash status registers.
 *   5. Enables SPI write operations.
 *   6. Erases the target flash memory sector.
 *   7. Enables SPI write operations again.
 *   8. Writes 256 bytes from the SPI buffer to the target address.
 *   9. Disables SPI write operations.
 *
 * @note This function is only compiled if MIRROR_CODE_SUPPORT is defined.
 */
void Oem_SaveECRomLog(void)
{
#ifdef MIRROR_CODE_SUPPORT
	BYTE erase_cmd = SPICmd_Erase1KByte;

	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)>CnstFLHCTRL5R_EFlash_Size_256K)
	{
		erase_cmd = SPICmd_Erase4KByte;
	}

	ec_select_internal_spi();
	Do_SPI_Read_ID();
	Do_SPI_Write_Status(SPIStatus_UnlockAll);
	Do_SPI_Write_Enable();
	Do_SPI_Erase(erase_cmd,ECLOG_ADDR);
	Do_SPI_Write_Enable();
	Do_SPI_Write_256Bytes(SPIBuffer,ECLOG_ADDR);
	Do_SPI_Write_Disable();
#else
#endif /*MIRROR_CODE_SUPPORT*/
}

/**
 * @brief Updates the battery storage mode log in SPI buffer and saves it to ROM.
 *
 * This function manages the logging of battery storage mode events. It reads the current log,
 * optionally erases it, updates the log with the new event (based on the EnterCause), and saves
 * the updated log back to ROM. The function handles different storage mode events such as entering
 * or exiting storage mode due to power button, AC input, command, or RSOC (Relative State of Charge).
 *
 * @param EraseAll If non-zero, the entire log buffer will be erased before updating.
 * @param EnterCause The cause/event for entering or exiting storage mode. Possible values:
 *        - StorgeStopFromPwrBtn: Exit event triggered by power button.
 *        - StorgeStopFromACIn: Exit event triggered by AC input.
 *        - StorgeStartFromCmd: Enter event triggered by command.
 *        - StorgeExitFromRSOC: Enter event triggered by RSOC.
 *
 * @note The function maintains a queue index for log entries and wraps around if the index exceeds
 *       the buffer size. It also saves the current RSOC value for certain events.
 */
void OEM_BatteryStorgeModeLogUpdate(UINT8 EraseAll, UINT8 EnterCause)		// [CHECKED]
{
	UINT8 i = 0x00;
	UINT8 offset = 0x00;
	Oem_ReadECRomLog();

	/*
	 * set SPI buffer to 0x00 if first service or need erase all!!
	 */
	if (EraseAll || (SPIBuffer[ECLOG_STORGEMODE_FLG] == 0xFF))
	{
		for (i = 0; i < ECLOG_STORGEMODE_DATA_SIZE; i++)
		{
			SPIBuffer[i] = 0x00;
		}
	}

	/*
	 * set signature first!
	 */
	SPIBuffer[ECLOG_STORGEMODE_FLG] = BatStorgeModeSignature;

	/*
	 * check if Quene index is more than 32-2 = 30 byte then back to 0
	 */
	if ((0x02 + SPIBuffer[ECLOG_STORGEMODE_QUENE_IDX]) >= ECLOG_STORGEMODE_DATA_SIZE)
	{
		SPIBuffer[ECLOG_STORGEMODE_QUENE_IDX] = 0x00;
	}

	offset  = SPIBuffer[ECLOG_STORGEMODE_QUENE_IDX];

	if (EnterCause == StorgeStopFromPwrBtn)
	{
		/*
		 * if exit event is StorgeStopFromPwrBtn then clear signature!!
		 */
		SPIBuffer[ECLOG_STORGEMODE_DATA_IDX + offset] = (StorgeStopFromPwrBtn << 4) | StorgeStopFromPwrBtn;
		SPIBuffer[ECLOG_STORGEMODE_FLG] = 0;
	}
	else if (EnterCause == StorgeStopFromACIn)
	{
		/*
		 * if exit event is StorgeStopFromACIn then clear signature!!
		 */
		SPIBuffer[ECLOG_STORGEMODE_DATA_IDX + offset] = (StorgeStopFromACIn << 4) | StorgeStopFromACIn;
		SPIBuffer[ECLOG_STORGEMODE_FLG] = 0;
	}
	else if (EnterCause == StorgeStartFromCmd)
	{
		/*
		 * if enter event is StorgeStartFromCmd then clear signature and save current RSOC in ROM!!
		 */
		SPIBuffer[ECLOG_STORGEMODE_DATA_IDX + offset] = (StorgeStartFromCmd << 4) | StorgeStartFromCmd;
		SPIBuffer[ECLOG_STORGEMODE_FLG] = 0;
		SPIBuffer[ECLOG_STORGEMODE_QUENE_IDX] += 1;
		SPIBuffer[ECLOG_STORGEMODE_DATA_IDX + (offset + 1)] = u8BAT1_RSOC;
	}
	else if (EnterCause == StorgeExitFromRSOC)
	{
		/*
		 * if enter event is StorgeExitFromCmd then clear signature and save current RSOC in ROM!!
		 */
		SPIBuffer[ECLOG_STORGEMODE_DATA_IDX + offset] = (StorgeExitFromRSOC << 4) | StorgeExitFromRSOC;
		SPIBuffer[ECLOG_STORGEMODE_FLG] = 0;
		SPIBuffer[ECLOG_STORGEMODE_QUENE_IDX] += 1;
		SPIBuffer[ECLOG_STORGEMODE_DATA_IDX + (offset + 1)] = u8BAT1_RSOC;
	}
	else
	{
		SPIBuffer[ECLOG_STORGEMODE_DATA_IDX + offset] = (EnterCause << 4);
	}

	SPIBuffer[ECLOG_STORGEMODE_QUENE_IDX] += 1;

	for (i = 0; i < ECLOG_STORGEMODE_DATA_SIZE; i++)
	{
		EC_BatRomLog[i] = SPIBuffer[i];
	}

	Oem_SaveECRomLog();
}

/**
 * @brief Checks if the system has woken from Battery Storage Mode or Ship Mode and handles the transition.
 *
 * This function inspects the SPI buffer for a specific signature indicating a wake event from
 * Battery Storage Mode. Depending on the stored event and its source, it performs the following:
 * - If waking from Ship Mode, blocks battery charging, sets relevant status flags, and initiates a delay before re-entering Ship Mode if necessary.
 * - If waking from Storage Mode, clears the wake signature and updates status flags.
 * - Updates the SPI buffer and internal flags accordingly.
 * - Copies the EC ROM log from the internal SPI buffer to the EC_BatRomLog array for further processing.
 *
 * The function ensures proper handling of battery and power management states after a wake event,
 * following supplier recommendations for timing and data readiness.
 */
void CheckWakeFromBatStorageMode(void)
{
	BYTE i;

	if (SPIBuffer[ECLOG_STORGEMODE_FLG]==BatStorgeModeSignature)
	{
		/* System Wake from Battery Storage Mode */
		ECBTemp1 = SPIBuffer[ECLOG_STORGEMODE_QUENE_IDX];
		ECBTemp2 = SPIBuffer[ECLOG_STORGEMODE_DATA_IDX+ECBTemp1-1];

		if (ECBTemp2&0x0F)
		{
			/* Battery will enter Ship mode!! */
			if (((ECBTemp2>>4)==ShipModeEnterFromFACmd)
					|| ((ECBTemp2>>4)==ShipModeEnterFromReEnter))
			{
				/* Block battery charger and wait enter Ship Mode!! */
				SET_MASK(u8BAT1_CHARGE_STATUS,bat_block_charge);		/* for ship mode disable charger */
				SET_MASK(u8BAT1_CHARGE_STATUS,bat_wake_shipmode);
				/*
				 * delay 3s then re enter ship mode if ship mode status did NOT clear!!
				 */
				u8Check_Resume_Ren3 = 30;
			}
		}
		else
		{
			ECBTemp2 = (ECBTemp2&0xF0);

			if (((ECBTemp2>>4)==ShipModeEnterFromFACmd)
					|| ((ECBTemp2>>4)==ShipModeEnterFromReEnter)
					|| ((ECBTemp2>>4)==ShipModeEnterFromBatLow)
					|| ((ECBTemp2>>4)==ShipModeEnterFromHotkey))
			{
				/*
				 * Wake from Ship Mode!!
				 * Clear signature!!
				 */
				SPIBuffer[ECLOG_STORGEMODE_FLG] = 0x00;
				SET_MASK(u8BAT1_CHARGE_STATUS,bat_wake_shipmode);
				/*
				 * delay 1s then re enter ship mode if ship mode status did NOT clear!!
				 */
				u8BSHP_WaitFinish = 10;
				/*
				 * Battery supplier suggestion EC/Bios code should be after 3sec to
				 * report normal SMBus data for next interface (BIOS or others).
				 */
				u8BAT1_Data_Ready_Time = 40;
			}
			else
			{
				/*
				 * Wake from Storage Mode!!
				 * Clear signature!!
				 */
				SPIBuffer[ECLOG_STORGEMODE_FLG] = 0x00;
			}

			SPIBuffer[ECLOG_STORGEMODE_DATA_IDX+ECBTemp1-1] = ECBTemp2;
			SET_MASK(u8POWER_FLAG3,save_rom_flag);
		}
	}

	/* EC ROM Log from internal SPI Flash to EC_BatRomLog  */
	for (i = 0 ; i < ECLOG_STORGEMODE_DATA_SIZE ; i++)
	{
		EC_BatRomLog[i] = SPIBuffer[i];
	}
}

/**
 * @brief Clears the battery storage mode log.
 *
 * This function reads the current EC ROM log, clears the storage mode data
 * by setting all bytes in both SPIBuffer and EC_BatRomLog arrays to 0,
 * and then saves the cleared log back to EC ROM.
 *
 * It is typically used to reset or clear the battery storage mode log data.
 */
void OEM_BatteryStorgeModeLogClr(void)
{
	UINT8 i = 0x00;
	Oem_ReadECRomLog();

	for (i = 0 ; i < ECLOG_STORGEMODE_DATA_SIZE ; i++)
	{
		SPIBuffer[i] = 0x00;
		EC_BatRomLog[i] = 0x00;
	}

	Oem_SaveECRomLog();
}

/**
 * @brief Updates power flags based on SPI buffer values for PD firmware update, Top Swap, and SKU ID.
 *
 * This function checks specific indices in the SPIBuffer to determine if:
 * - The PD IC firmware needs to be updated, and sets or clears the corresponding flag.
 * - The Top Swap flag is set, and updates the relevant power flag accordingly.
 * - (If HP_LID_BAT_STORAGE_MODE is enabled) The SKU ID flag is checked and the SKU 6U flag is set or cleared.
 *
 * Flags are manipulated using SET_MASK and CLEAR_MASK macros.
 */
void OEM_Update_PD_Check(void)
{
	if (SPIBuffer[ECLOG_PD_IC_UPDATE] == 0x01)
	{
		SET_MASK(u8POWER_FLAG3, pd_fw_update);		/* 1: PD IC FW need to update */
	}
	else
	{
		CLEAR_MASK(u8POWER_FLAG3, pd_fw_update);	/* 0: PD IC FW don't need to update */
	}

	/* check Top Swap flag was be set or not!! */
	ECBTemp1 = SPIBuffer[ECLOG_TOPSWAP_FLG];

	switch (ECBTemp1)
	{
	case 1:
		SET_MASK(u8POWER_FLAG3,topswap_pin);
		break;

	default:
		CLEAR_MASK(u8POWER_FLAG3,topswap_pin);
		break;
	}

#if (HP_LID_BAT_STORAGE_MODE)
	u8SKU_ID_From_SPI = SPIBuffer[ECLOG_SKU_ID_FLG];

	if (u8SKU_ID_From_SPI == 0x5A)
	{
		SET_MASK(u8SYS_MISC4,sku_6u);
	}
	else
	{
		CLEAR_MASK(u8SYS_MISC4,sku_6u);
	}

#endif
}

#if (EC_ROM_LOG_SHUTDOWN_CODE)
/**
 * @brief Reads back the shutdown cause from the EC ROM log.
 *
 * This function scans the EC shutdown code log stored in SPI flash memory to retrieve
 * the most recent shutdown cause. It performs the following steps:
 * - Initializes the shutdown array to null values.
 * - Selects the internal SPI and reads the SPI ID.
 * - Iterates backward through the log blocks, reading each 256-byte block from SPI flash.
 * - For each block, performs a quick search in 64-byte pages to find the most recent
 *   non-empty shutdown record using a back-scan approach.
 * - Updates the shutdown code index and copies the found shutdown record into the
 *   shutdown array.
 * - Handles the case where the first byte of a record is written but the data is incomplete.
 *
 * The function stops scanning once a valid shutdown record is found or all blocks have been checked.
 *
 * @note
 * - Assumes that the shutdown log is organized in blocks of ECSHDNCODE_LOG_BLOCK_SIZE bytes.
 * - Uses global variables such as ShutDnArray, SPIBuffer, and u8SHDN_Code_Index.
 * - Relies on external functions: ec_select_internal_spi(), Do_SPI_Read_ID(), Do_SPI_Read_256Bytes().
 */
void OEM_ShutDownCauseReadBack(void)
{
	BYTE i,j,k;
	BYTE l,m;
	UINT32 ec_shutdown_code_addr;
	i = 0;
	j = ECSHDNCODE_LOG_SIZE / ECSHDNCODE_LOG_BLOCK_SIZE;
	ec_shutdown_code_addr = ECSHDNCODE_LOG_ADDR;
	/* The start address of last block (0x3FB00) */
	ec_shutdown_code_addr += 0x100 * ((ECSHDNCODE_LOG_SIZE/ECSHDNCODE_LOG_BLOCK_SIZE) - 1);

	for (i = 0 ; i < sizeof(ShutDnArray) ; i++)
	{
		ShutDnArray[i] = SC_NULL;
	}

	ec_select_internal_spi();
	Do_SPI_Read_ID();
	u8SHDN_Code_Index = 0;

	do
	{
		/*
		 * Raad a block data as 256-Byte
		 */
		Do_SPI_Read_256Bytes(SPIBuffer, ec_shutdown_code_addr);

		/*
		 * Searching u8SHDN_Code_Index
		 * To set one block size as ECSHDNCODE_LOG_BLOCK_SIZE (256-Byte)
		 * Using back scan apprach (since the last byte - siezof(ShutDnArray)) for each block
		 *
		 */
		if ((SPIBuffer[0]==0xff) && (SPIBuffer[ECSHDNCODE_LOG_BLOCK_SIZE - sizeof(ShutDnArray)]==0xff))
		{
			/*
			 * not this page.
			 */
		}
		else
		{
			/*
			 * Quick search for each page (64-Byte)
			 */
			if (SPIBuffer[192] != 0xFF)
			{
				l = 192;		//
				m = 256 - 8;	// To get the back scan index
				// 256 - 192
			}
			else if (SPIBuffer[128] != 0xFF)
			{
				l = 128;
				m = 192 - 8;
				// 192 - 128
			}
			else if (SPIBuffer[64] != 0xFF)
			{
				l = 64;
				m = 128 - 8;
				// 128 - 64
			}
			else
			{
				l = 0;
				m = 64 - 8;
				// 64  - 0
			}

			for (i = m ; i != l ; i -= sizeof(ShutDnArray))
			{
				if (SPIBuffer[i] != 0xFF)
				{
					u8SHDN_Code_Index = (j - 1) \
										* (ECSHDNCODE_LOG_BLOCK_SIZE / sizeof(ShutDnArray)) \
										+ (i >> 3) + 1;

					for (k = 0 ; k < sizeof(ShutDnArray) ; k++)
					{
						ShutDnArray[k] = SPIBuffer[i+k];
					}

					break;	// Exit the for-loop due to fetch the u8SHDN_Code_Index
				}
			}

			if ((!u8SHDN_Code_Index) && (SPIBuffer[l] != 0xFF))
			{
				/*
				 * Exception handler if the first byte has been wrote but SPIBuffer data is not completed
				 */
				u8SHDN_Code_Index = (j - 1) \
									* (ECSHDNCODE_LOG_BLOCK_SIZE / sizeof(ShutDnArray)) \
									+ (l >> 3) + 1;

				for (k = 0 ; k < sizeof(ShutDnArray) ; k++)
				{
					ShutDnArray[k] = SPIBuffer[k];
				}
			}
		}

		if ((!u8SHDN_Code_Index) && (j))
		{
			j -= 1;
			ec_shutdown_code_addr -= 0x100;
		}
	}
	while ((!u8SHDN_Code_Index) && (j));
}

/**
 * @brief Updates the shutdown cause log in eFlash memory.
 *
 * This function manages the logging of shutdown causes by writing entries from the
 * ShutDnArray to the eFlash memory. It selects the appropriate erase command based on
 * the flash size, unlocks the SPI flash, and writes the shutdown code. If the log is full,
 * it erases the log area before writing new entries. The function also manages the index
 * for the next log entry.
 */

/**
 * @brief Checks the system resume source and manages battery storage/ship mode transitions.
 *
 * This function monitors the resume source and decrements a counter to wait for the battery
 * to enter storage mode. Depending on the battery status and AC adapter presence, it updates
 * the state machine for battery storage or ship mode, and may trigger reading battery information.
 * The function uses several compile-time flags to enable or disable specific behaviors.
 */
void OEM_ShutDownCauseUpdate(void)
{
	BYTE i;
	UINT32 addr;
	BYTE erase_cmd = SPICmd_Erase1KByte;

	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)>CnstFLHCTRL5R_EFlash_Size_256K)
	{
		erase_cmd = SPICmd_Erase4KByte;
	}

	ec_select_internal_spi();
	Do_SPI_Read_ID();
	Do_SPI_Write_Status(SPIStatus_UnlockAll);

	if (u8SHDN_Code_Index >= (ECSHDNCODE_LOG_SIZE / sizeof(ShutDnArray)))
	{
		Do_SPI_Write_Enable();
		Do_SPI_Erase(erase_cmd, ECLOG_ADDR);
		u8SHDN_Code_Index = 0;
	}

	addr = ECSHDNCODE_LOG_ADDR;
	addr += u8SHDN_Code_Index * sizeof(ShutDnArray);

	for (i = 0 ; i < sizeof(ShutDnArray) ; i++)
	{
		/*
		 * Update shutdown code from ShutDnArray to eFlash with 8-Byte
		 */
		Do_SPI_Write_Enable();
		Do_SPI_Write_Byte(&ShutDnArray[i], addr + i);
	}

	Do_SPI_Write_Disable();
	u8SHDN_Code_Index += 1;
}
#endif /*(EC_ROM_LOG_SHUTDOWN_CODE)*/

/**
 * @brief Checks the source of system resume and manages battery storage/ship mode transitions.
 *
 * This function monitors the resume source by checking the `u8Check_Resume_Ren3` counter.
 * It handles battery storage and ship mode transitions based on battery charge status,
 * AC adapter presence, and specific compile-time flags (`HP_BAT_STORAGE_MODE`, `HP_BAT_SHIP_MODE`).
 *
 * - If the system is resuming and the battery is not in ship mode, it may initiate storage mode.
 * - If AC is plugged in during this process, storage mode is aborted.
 * - If the battery is in ship mode and charging is blocked, it may initiate ship mode or
 *   re-check AC presence to determine the next step.
 *
 */
void CheckSystemResumeSource(void)		// [CHECKED]
{
	if (u8Check_Resume_Ren3 != 0)
	{
		/*
		 * Wait Battery Enter Storage Mode
		 */
		u8Check_Resume_Ren3--;

		if (IS_MASK_CLEAR(u8BAT1_CHARGE_STATUS, bat_wake_shipmode))
		{
#ifdef HP_BAT_STORAGE_MODE

			if (u8Check_Resume_Ren3 == 0)
			{
				u8BAT1_STORAGE_MODE_STEP = Bat_Storage_mode_Start;
				u8STORAGE_ReEnter = TRUE;
			}

			if (Read_ACIN())
			{
				/* Check AC Adapter Plug-in */
				u8Check_Resume_Ren3 = 0;
				u8STORAGE_ReEnter = FALSE;
			}

#endif
		}
		else
		{
			if (IS_MASK_SET(u8BAT1_CHARGE_STATUS, bat_block_charge))
			{
#ifdef HP_BAT_SHIP_MODE

				if (u8Check_Resume_Ren3 == 0)
				{
					if (Read_ACIN())
					{
						u8Check_Resume_Ren3 = 1;
					}
					else
					{
						u8BAT1_SHIP_MODE_STEP = Bat_Ship_mode_Start;
						u8STORAGE_ReEnter = TRUE;
						ReadBatteryInformation();
					}
				}

#endif
			}
		}
	}
}

#endif /*(EC_ROM_LOG_SUPPORT)*/

#if (SUPPORT_PD_HEADER)
#if (PROJECT_PLATFORM == G3TA_RPL_HR)
	/* For PD_IC_1 */
	/* ------ Region 1 : Normal ------ */
	#define PD0_R1_Normal_Addr		0x007A8000		/* HP_DUMPROM_PD_FIRMWARE_BIOS_BINDING_OFFSET */

	/* ------ Region 1 : RMT --------- */
	#define PD0_R1_RMT_Addr			0x006A8000

	/* ------ Region 0 : Normal ------ */
	#define PD0_R0_Normal_Addr		0x007AC000		/* HP_DUMPROM_PD_FIRMWARE_UPDATE_OFFSET */

	/* ------ Region 0 : RMT --------- */
	#define PD0_R0_RMT_Addr			0x006AC000

	/* For PD_IC_2 */
	/* ------ Region 1 : Normal ------ */
	#define PD1_R1_Normal_Addr		0x007A8000		/* HP_DUMPROM_PD_FIRMWARE_BIOS_BINDING_OFFSET */

	/* ------ Region 1 : RMT --------- */
	#define PD1_R1_RMT_Addr			0x006A8000

	/* ------ Region 0 : Normal ------ */
	#define PD1_R0_Normal_Addr		0x007AC000		/* HP_DUMPROM_PD_FIRMWARE_UPDATE_OFFSET */

	/* ------ Region 0 : RMT --------- */
	#define PD1_R0_RMT_Addr			0x006AC000
#elif (PROJECT_PLATFORM == G3TC_RPL_HXR)
	/* For PD_IC_1 */
	/* ------ Region 1 : Normal ------ */
	#define PD0_R1_Normal_Addr		0x006A8000		/* HP_DUMPROM_PD_FIRMWARE_BIOS_BINDING_OFFSET */

	/* ------ Region 1 : RMT --------- */
	#define PD0_R1_RMT_Addr			0x005A8000

	/* ------ Region 0 : Normal ------ */
	#define PD0_R0_Normal_Addr		0x006AC000		/* HP_DUMPROM_PD_FIRMWARE_UPDATE_OFFSET */

	/* ------ Region 0 : RMT --------- */
	#define PD0_R0_RMT_Addr			0x005AC000

	/* For PD_IC_2 */
	/* ------ Region 1 : Normal ------ */
	#define PD1_R1_Normal_Addr		0x006A8000		/* HP_DUMPROM_PD_FIRMWARE_BIOS_BINDING_OFFSET */

	/* ------ Region 1 : RMT --------- */
	#define PD1_R1_RMT_Addr			0x005A8000

	/* ------ Region 0 : Normal ------ */
	#define PD1_R0_Normal_Addr		0x006AC000		/* HP_DUMPROM_PD_FIRMWARE_UPDATE_OFFSET */

	/* ------ Region 0 : RMT --------- */
	#define PD1_R0_RMT_Addr			0x005AC000
#endif

#define PD_Sign_Size			8
#define PD_FW_Size_offset		0x10
#define PD_FW_bin_offset		0x80

const UINT8 PD_Signature[PD_Sign_Size] = 		/* For PD Header */
{
	'$', '_', 'P', 'D', 'F', 'W', '_', '$'
};

const UINT32 aPD0_Addr[] =
{
	PD0_R1_Normal_Addr,		/* R1 Normal	*/
	PD0_R0_Normal_Addr,		/* R0 Normal	*/
	PD0_R1_RMT_Addr,		/* R1 RMT		*/
	PD0_R0_RMT_Addr,		/* R0 RMT		*/
};

const UINT32 aPD1_Addr[] =
{
	PD1_R1_Normal_Addr,		/* R1 Normal	*/
	PD1_R0_Normal_Addr,		/* R0 Normal	*/
	PD1_R1_RMT_Addr,		/* R1 RMT		*/
	PD1_R0_RMT_Addr,		/* R0 RMT		*/
};

/**
 * @brief Searches for a valid Power Delivery (PD) header in SPI flash memory for the specified port.
 *
 * This function scans through a list of possible PD header addresses for the given port number,
 * reads data from SPI flash, and compares it against a known PD signature. If a valid header is found,
 * it sets the global PD ROM address and size variables accordingly.
 *
 * @param Port_Num The port number to search for the PD header (0 or 1).
 * @return UINT8 Returns 1 if a valid PD header is found, 0 otherwise.
 *
 * @note This function interacts with SPI flash memory and relies on several global variables and
 *       external buffers. It also introduces a delay and performs SPI operations.
 */
UINT8 Oem_Search_PD_Header(UINT8 Port_Num)
{
	UINT8 i, j;
	UINT8 u8Temp, u8TblSize;
	UINT8 findit = 0;
	const UINT32 *ssPD_Addr;
	Mirror_SPILink();
	DelayXms(50);
	Do_SPI_Read_ID();

	if (Port_Num == 0)
	{
		u8TblSize = sizeof(aPD0_Addr)/sizeof(UINT32);
		ssPD_Addr = &aPD0_Addr[0];
	}
	else
	{
		u8TblSize = sizeof(aPD1_Addr)/sizeof(UINT32);
		ssPD_Addr = &aPD1_Addr[0];
	}

	for (u8Temp = 0; u8Temp < u8TblSize; u8Temp++)
	{
		Do_SPI_Read_256Bytes(SPIBuffer, ssPD_Addr[u8Temp]);
		i = 0;

		for (j = 0; j < PD_Sign_Size; j++)
		{
			{
				if (PD_Signature[j] != SPIBuffer[j])
				{
					i++;
				}
			}
		}

		if (i == 0)
		{
			findit = 1;
			u32PDROM_Addr = ssPD_Addr[u8Temp] + PD_FW_bin_offset;
			u32PDROM_Size = 0;
			u32PDROM_Size = (UINT32)(SPIBuffer[PD_FW_Size_offset + 3] << 24);
			u32PDROM_Size |= (UINT32)(SPIBuffer[PD_FW_Size_offset + 2] << 16);
			u32PDROM_Size |= (UINT32)(SPIBuffer[PD_FW_Size_offset + 1] << 8);
			u32PDROM_Size |= (UINT32)(SPIBuffer[PD_FW_Size_offset]);
			break;
		}
	}

	Mirror_SPITriState();
	return findit;
}
#endif

#ifdef HP_25C1_BATTERY_CHANGED
/**
 * @brief Retrieves and processes the latest battery change data from SPI flash memory.
 *
 * This function reads battery change data blocks from a designated SPI flash memory region.
 * It scans through each 256-byte block, searching for valid battery data entries.
 * The function identifies the last written battery data, checks for data validity,
 * and handles cases where the data is missing or corrupted.
 * If invalid data is detected, the corresponding flash memory region is erased.
 * The function updates global variables with the latest battery data and logs debug information.
 *
 * @note
 * - The function operates in a loop, processing up to 64 battery data entries.
 * - It uses a scan approach to locate the last valid battery data in each block.
 * - Flash erase size is determined based on the flash controller's configuration.
 * - Debug information is output via ECROM_LOG_RamDebug at various stages.
 *
 * @global
 * - u8HP_BAT1_INDEX: Updated with the index of the latest battery data.
 * - u8BAT1_CHD_ID0, u8BAT1_CHD_ID1, u8BAT1_CHD_ID2: Updated with battery data identifiers.
 * - u8HP_BAT1_DATA[]: Updated with the latest battery data array.
 *
 * @warning
 * - This function assumes that the SPIBuffer and related hardware access functions are properly initialized.
 * - Erasing flash memory is a destructive operation; ensure correct address and erase command.
 */
void GetBatteryChangedData(void)
{
	UINT32 bat1_data_last = 0;
	int page_index, data_index;
	UINT8 erase_cmd = SPICmd_Erase1KByte;
#ifdef MIRROR_CODE_SUPPORT
	bat1_data_last = ECBAT1DATA_LOG_ADDR;
	u8HP_BAT1_INDEX = 0;

	do
	{
		/* Raad a block data as 256-Byte */
		memset(SPIBuffer,0,256);
		ec_select_internal_spi();
		Do_SPI_Read_ID();
		Do_SPI_Read_256Bytes(SPIBuffer,bat1_data_last);

		/*
		 * Searching previous battery data
		 * To set one block size (64-Bytes) of one battery
		 * Using scan apprach (since the last byte - siezof(ShutDnArray)) for each block
		 *
		 */
		for (page_index = 0 ; page_index < 4 ; page_index++)
		{
			if ((SPIBuffer[K_ECBAT1DATA_PAGE * page_index] == 0xFF)
					&& (SPIBuffer[K_ECBAT1DATA_PAGE * page_index + 1] == 0xFF)
					&& (SPIBuffer[K_ECBAT1DATA_PAGE * page_index + 2] == 0xFF)
					&& (SPIBuffer[K_ECBAT1DATA_PAGE * page_index + 3] == 0xFF))
			{
				/* Last battery data in this block */
				ECROM_LOG_RamDebug(0x70);
				break;
			}
			else if ((SPIBuffer[K_ECBAT1DATA_PAGE * page_index] != 'Q')
					 && (SPIBuffer[K_ECBAT1DATA_PAGE * page_index + 1] != 'C')
					 && (SPIBuffer[K_ECBAT1DATA_PAGE * page_index + 2] != 'I'))
			{
				/* The data is incorrect */
				if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)>CnstFLHCTRL5R_EFlash_Size_256K)
				{
					erase_cmd = SPICmd_Erase4KByte;
				}

				ec_select_internal_spi();
				Do_SPI_Read_ID();
				Do_SPI_Write_Status(SPIStatus_UnlockAll);
				Do_SPI_Write_Enable();
				Do_SPI_Erase(erase_cmd,ECBAT1DATA_LOG_ADDR);
				Do_SPI_Write_Disable();
				break;
			}
			else
			{
				u8BAT1_CHD_ID0 = SPIBuffer[K_ECBAT1DATA_PAGE * page_index + 0];
				u8BAT1_CHD_ID1 = SPIBuffer[K_ECBAT1DATA_PAGE * page_index + 1];
				u8BAT1_CHD_ID2 = SPIBuffer[K_ECBAT1DATA_PAGE * page_index + 2];
				u8HP_BAT1_INDEX = SPIBuffer[K_ECBAT1DATA_PAGE * page_index + 3];

				for (data_index=0; data_index<K_ECBAT1DATA_SIZE; data_index++)
				{
					u8HP_BAT1_DATA[data_index] = SPIBuffer[K_ECBAT1DATA_PAGE * page_index + 0x10 + data_index];
				}

				ECROM_LOG_RamDebug(0x71);
				ECROM_LOG_RamDebug(SPIBuffer[K_ECBAT1DATA_PAGE * page_index]);
				ECROM_LOG_RamDebug(SPIBuffer[K_ECBAT1DATA_PAGE * page_index + 1]);
				ECROM_LOG_RamDebug(SPIBuffer[K_ECBAT1DATA_PAGE * page_index + 2]);
				ECROM_LOG_RamDebug(SPIBuffer[K_ECBAT1DATA_PAGE * page_index + 3]);
			}
		}

		if (page_index == 4)
		{
			/* select next page */
			bat1_data_last += 256;
			ECROM_LOG_RamDebug(0x72);
		}
		else
		{
			ECROM_LOG_RamDebug(0x73);
			break;
		}
	}
	while (u8HP_BAT1_INDEX  < 64);

#else
#endif /*MIRROR_CODE_SUPPORT*/
}

/**
 * @brief Checks if the battery data has changed.
 *
 * This function compares the current battery data with the previously stored data
 * to determine if the battery has changed. The check is only performed if the system
 * is not in thermal factory mode and the battery is present and valid.
 *
 * @return UINT8 Returns 1 if the battery data has changed, 0 otherwise.
 */
UINT8 CheckBatteryChanged(void)
{
	int i=0;

	if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE,thermal_factory_mode)
			&& (IS_MASK_SET(u8BAT1_STATUS,bat_in)
				&& IS_MASK_SET(u8BAT1_MISC3,bat1_valid)))
	{
		/* battery function not active in factory mode */
		for (i = 0 ; i < K_ECBAT1DATA_SIZE ; i++)
		{
			if (SMBInfoBuff[48+i] != u8HP_BAT1_DATA[i])
			{
				ECROM_LOG_RamDebug(0x74);
				return 1;
			}
		}
	}

	ECROM_LOG_RamDebug(0x75);
	return 0;
}

/**
 * @brief Handles the process of logging battery change data to external SPI flash memory.
 *
 * This function checks if the battery has changed using CheckBatteryChanged().
 * If a change is detected, it prepares the SPI flash for writing, erases a sector if necessary,
 * and writes the new battery data along with index and identification bytes.
 * The function supports different erase commands based on the flash size and maintains
 * an index to track the current write position. Debug codes are logged at various stages.
 *
 * @note This function is only compiled if MIRROR_CODE_SUPPORT is defined.
 *       It uses several external/global variables and functions for SPI operations,
 *       battery data handling, and debug logging.
 *
 * @return None.
 */
void SetBatteryChangedData(void)
{
	int i;
	UINT32 bat1_data_last;
	UINT8 erase_cmd = SPICmd_Erase1KByte;

	if (!CheckBatteryChanged())
	{
		return;
	}

#ifdef MIRROR_CODE_SUPPORT

	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)>CnstFLHCTRL5R_EFlash_Size_256K)
	{
		ECROM_LOG_RamDebug(0x76);
		erase_cmd = SPICmd_Erase4KByte;
	}

	ec_select_internal_spi();
	Do_SPI_Read_ID();
	Do_SPI_Write_Status(SPIStatus_UnlockAll);

	if (u8HP_BAT1_INDEX >= (ECBAT1DATA_LOG_SIZE / K_ECBAT1DATA_PAGE))
	{
		Do_SPI_Write_Enable();
		Do_SPI_Erase(erase_cmd,ECBAT1DATA_LOG_ADDR);
		u8HP_BAT1_INDEX = 0;
		ECROM_LOG_RamDebug(0x77);
		//Do_SPI_Write_Enable();
		//Do_SPI_Write_256Bytes(SPIBuffer,ECLOG_ADDR);
		//Do_SPI_Write_Disable();
	}

	bat1_data_last = ECBAT1DATA_LOG_ADDR + u8HP_BAT1_INDEX * K_ECBAT1DATA_PAGE;
	u8HP_BAT1_INDEX ++;
	ECROM_LOG_RamDebug(0x78);

	for (i = 0 ; i < K_ECBAT1DATA_SIZE ; i++)
	{
		u8HP_BAT1_DATA[i] = SMBInfoBuff[48+i];
	}

	ECROM_LOG_RamDebug(0x79);
	/* Write Battery Data Index */
	Do_SPI_Write_Enable();
	SPIBuffer[0] = 'Q';
	Do_SPI_Write_Byte(&SPIBuffer[0], (bat1_data_last));
	Do_SPI_Write_Enable();
	SPIBuffer[0] = 'C';
	Do_SPI_Write_Byte(&SPIBuffer[0], (bat1_data_last + 1));
	Do_SPI_Write_Enable();
	SPIBuffer[0] = 'I';
	Do_SPI_Write_Byte(&SPIBuffer[0], (bat1_data_last + 2));
	Do_SPI_Write_Enable();
	SPIBuffer[0] = u8HP_BAT1_INDEX;
	Do_SPI_Write_Byte(&SPIBuffer[0], (bat1_data_last + 3));
	ECROM_LOG_RamDebug(0x7A);
	/* Write new battery data */
	bat1_data_last += 0x10;

	for (i = 0 ; i < K_ECBAT1DATA_SIZE ; i++)
	{
		Do_SPI_Write_Enable();
		Do_SPI_Write_Byte(&u8HP_BAT1_DATA[i], (bat1_data_last + i));
	}

	u8BAT1_CHD_ID0 = 'Q';
	u8BAT1_CHD_ID1 = 'C';
	u8BAT1_CHD_ID2 = 'I';
	Do_SPI_Write_Disable();
#else
#endif
}
#endif	/* end of  (HP_25C1_BATTERY_CHANGED) */


/*-----------------------------------------------------------------------------
 * End of OEM_HSPI.C */
