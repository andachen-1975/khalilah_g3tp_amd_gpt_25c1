/*
 * TITLE: OEM_BATTERY.C - battery charging / discharging function code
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

/*
 * Local Parameter Process Definition
 */
#define DEBUG_BAT            FALSE

/*
 * Depends on parameter definition
 */

#if (DEBUG_BAT)
	#define BAT_RamDebug(x)      RamDebug(x)
#else
	#define BAT_RamDebug(x)      {}
#endif

#ifdef UART_DEBUG
/*
 * UART Message : Battery Charger Process Control Step
 */
void TxMsg_ChgStepFlow(void)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_Battery))
	{
		if (u8SBC_Step_Last != u8Charge_Proc_Step)
		{
			u8SBC_Step_Last = u8Charge_Proc_Step;
			static const char msgSBC_Step[] = "SBC Charger Step:0x%x \n\r ";
			my_print2(0,msgSBC_Step,(UINT16)u8Charge_Proc_Step);
		}
	}
}
#endif

/*
 * Local Parameter Definition
 */
#if (BAT_CHARGER_SUPPORT)

/**
 * @brief Configures the system for battery insertion events.
 *
 * This function performs the following actions:
 * - Sets the battery-in status flag.
 * - Clears the battery valid flag, which will be set after retrieving battery information.
 * - Clears the factory stop charge flag.
 * - Clears the battery-in-charge status flag.
 * - Exits debug mode by masking specific bits in the miscellaneous status register.
 * - Sets the WMI charger mode value.
 * - Initiates reading of battery information from the SMBus (typically every 100ms).
 *
 * This function should be called when a battery is inserted to ensure all related
 * status flags and configurations are properly initialized.
 */
void ConfigBATIn(void)
{
	/* Set battery in flag */
	SET_MASK(u8BAT1_STATUS,bat_in);
	/* Clear battery valid flag and set after get battery information */
	CLEAR_MASK(u8BAT1_MISC3,bat1_valid);
	/* Clear factory flag */
	CLEAR_MASK(u8BAT1_MISC,bat1_factory_stop_charge);
	/* Clear battery in charged flag */
	CLEAR_MASK(u8BAT1_CHARGE_STATUS,bat_incharge);
	/* Exit debug mode */
	u8BAT1_MISC &= 0xE1;
	/* WMI Charger Mode Value */
	u8WMI_CHARGE_MODE=0x80;
	// if (u8BAT1_Data_Ready_Time==0)
	{
		/* read battery information from SMBus, per 100ms */
		ReadBatteryInformation();
	}
}

/**
 * @brief Configures the system to indicate that the battery is not present or has been removed.
 *
 * This function performs a comprehensive reset of all battery-related status flags, variables,
 * and hardware states. It disables charging, clears battery status and error flags, resets
 * battery measurement values (such as voltage, current, temperature, capacity), and ensures
 * that all battery SMBus communication flags are cleared. It also exits debug mode and resets
 * any battery learning or factory commands to their default states.
 *
 * Typical use case is when the battery is physically removed or needs to be logically
 * disconnected from the system for safety or maintenance purposes.
 *
 * Steps performed:
 * - Disables battery charging and charger hardware.
 * - Clears all battery status, error, and presence flags.
 * - Resets battery measurement and state variables to zero or default values.
 * - Clears SMBus communication flags related to the battery.
 * - Exits battery debug mode and resets battery learning commands.
 * - Resets battery cell voltages and cell count.
 * - Sets WMI charge mode to default.
 * - Calls ResetSMBInfoBuff() to clear SMBus information buffer.
 */
void ConfigBATOut(void)
{
	TurnOffChgBAT1();
	DisableCharger();
	u8Mfg_Charge_Flow = 0;
	/* Reset Factory Battery learning command and set default 66% */
	u8Mfg_RSOC = 60;
	CLEAR_MASK(u8BAT1_MISC3,bat1_valid);
	/* set no battery flag */
	CLEAR_MASK(u8BAT1_STATUS,bat_in);
	/* clear battery destroy flag */
	CLEAR_MASK(u8BAT1_STATUS,bat_destroy);
	/* S3 Bat Low Wake */
	CLEAR_MASK(u8BAT1_STATUS,bat_critical_in_s3);
	CLEAR_MASK(u8BAT1_STATE,bat_critical);
	CLEAR_MASK(u8BAT1_MISC,bat1_low_wake_on_s3);
	/* clear battery full flag */
	CLEAR_MASK(u8BAT1_STA_L,sta_fully_charge);
	/* Clear battery low temperature flag */
	CLEAR_MASK(u8BAT1_MISC3,bat1_low_temp);
#if (HP_BLTE_BEHAVIOR)
	CLEAR_MASK(u8BAT1_MISC5,BAT_LowTempEnv);
#endif
	/* reset battery SMBus flag */
	u8SMBus1_Flag2 = 0;
	u8SMBus1_Flag3 = 0;
	u8SMBus1_Flag4 = 0;
	/* reset battery status */
	u16BAT1_Status = 0;
	u8BAT1_STA_L = 0;
	u8BAT1_STA_H = 0;
	/* reset battery temperature */
	u16BAT1_Temp = 0;
	u8BAT1_TEMP_L = 0;
	u8BAT1_TEMP_H = 0;
	/* reset battery chargning current */
	u16BAT1_CC = 0;
	u8BAT1_CC_L = 0;
	u8BAT1_CC_H = 0;
	/* reset battery chargning voltage */
	u16BAT1_CV = 0;
	u8BAT1_CV_L = 0;
	u8BAT1_CV_H = 0;
	/* reset battery FCC */
	u16BAT1_FCC = 0;
	/* reset battery design voltage */
	u16BAT1_DVOLT = 0;
	/* reset battery design capacity */
	u16BAT1_DCAP = 0;
	/* reset battery remaining cap */
	u16BAT1_RmCap = 0;
	u8BAT1_RMCAP_L = 0;
	u8BAT1_RMCAP_H = 0;
	/* reset battery current */
	u16BAT1_Rate = 0;
	u8BAT1_RATE_L = 0;
	u8BAT1_RATE_H = 0;
	/* reset battery voltage */
	u16BAT1_Volt = 0;
	u8BAT1_VOLT_L = 0;
	u8BAT1_VOLT_H = 0;
	/* clear battery RSOC */
	u8BAT1_RSOC = 0;
	u8BAT1_FAIL_ID=0;
	U16Cell1_Volt = 0;
	u16Cell2_Volt = 0;
	u16Cell3_Volt = 0;
	u16Cell4_Volt = 0;
	/* exit debug mode */
	u8BAT1_MISC &= 0xE1;
	/* WMICHG */
	u8WMI_CHARGE_MODE = 0x80;
	/* clear battery cell */
	u8BAT1_Cell = 0;
	ResetSMBInfoBuff();
#ifdef PLATFORM_OCP_SUPPORT
	HookPlatformOCPLimit();
#endif
#if (PLATFORM_ID == AMD_PLATFORM)
	/* AMD power management of AC out */
	// ApuSetPowerState(ps_clear);
	AmdSetSystemPowerState(PState_BATOut);
	ApuOcpLevelMethod(DPLX_SET_POWER_STATE);
#endif
}

#if (BAT_CSP_SUPPORT)
/**
 * @brief Enables the Battery CSP (Cell Swelling Protection) mode.
 *
 * This function sends a command to the battery via SMBus to enable CSP mode.
 * It prepares a 2-byte command (0x51, 0x42) and writes it to the battery.
 * If the SMBus write operation fails, it sets the SET_CSP_ENABLE_FAIL flag
 * in the u8BAT1_CSP_Debug variable.
 *
 * Enable CSP function with command code:  0x4D with 1 word data: 0x4251
 */
void SetBatCSPModeEnable(void)
{
	UINT8 wTemp[2];
	wTemp[0] = 0x51;
	wTemp[1] = 0x42;

	if (!bRWSMBus(SmBat_Ch, SMbusWW, SmBat_Addr, C_SET_CSP_MODE, &wTemp[0], SMBus_NoPEC))
	{
		SET_MASK(u8BAT1_CSP_Debug, SET_CSP_ENABLE_FAIL);
	}
}

/**
 * @brief Disables the Battery CSP (Cell Swelling Protection) mode by sending a specific command over SMBus.
 *
 * This function prepares a 2-byte command and writes it to the battery using the SMBus protocol.
 * If the SMBus write operation fails, it sets the SET_CSP_DISABLE_FAIL flag in the u8BAT1_CSP_Debug variable.
 *
 * Disable CSP function with command code: 0x4D with 1 word data: 0x9115
 */
void SetBatCSPModeDisable(void)
{
	UINT8 wTemp[2];
	wTemp[0] = 0x15;
	wTemp[1] = 0x91;

	if (!bRWSMBus(SmBat_Ch, SMbusWW, SmBat_Addr, C_SET_CSP_MODE, &wTemp[0], SMBus_NoPEC))
	{
		SET_MASK(u8BAT1_CSP_Debug,SET_CSP_DISABLE_FAIL);
	}
}

/**
 * @brief Checks and updates the Battery CSP (Cell Swelling Protection) mode state.
 *
 * This function verifies the battery status and validity, then attempts to read the CSP mode status
 * from the battery via SMBus. If the read fails, it sets a debug flag and exits. Otherwise, it updates
 * the CSP active state and synchronizes the CSP enable state between the battery and system.
 * If the battery is not present or valid, it resets all CSP-related status and debug variables.
 *
 * - Checks if the battery is present and valid.
 * - Reads the CSP mode status from the battery.
 * - Updates CSP active state flag.
 * - Synchronizes CSP enable state by enabling or disabling CSP mode as needed.
 * - Resets CSP status and debug variables if the battery is not present or valid.
 *
 * Reading CSP enable BIT by followed Read Word sequence
 * Read command : 0x4C
 * b[0] = CSP function enable
 * b[1] = CSP function meet the cycle count threshold
 * b[6] = CSP function active (Voltage Step down)
 *
 * BIOS checking
 * WMI Command Type 0x56 of Command 1 (Read BIOS Config)
 */
void CheckBatCSPModeState(void)		// [CHECKED] NEED TO CHECK
{
	if (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
	{
		if (!bRWSMBus(SmBat_Ch, SMbusRW, SmBat_Addr, C_GET_CSP_MODE, &u8BAT1_CSP_Status_L, SMBus_NoPEC))
		{
			SET_MASK(u8BAT1_CSP_Debug, GET_CSP_STATUS_FAIL);
			return;
		}

		if (IS_MASK_SET(u8BAT1_CSP_Status_L, bat_csp_actived))
		{
			SET_MASK(u8BAT1_CSP_STA, BCU_BAT_CSP_ACTIVED);
		}
		else
		{
			CLEAR_MASK(u8BAT1_CSP_STA, BCU_BAT_CSP_ACTIVED);
		}

		if (IS_MASK_SET(u8BAT1_CSP_Status_L, bat_csp_enable) != IS_MASK_SET(u8BAT1_MISC3, bat1_csp_en))
		{
			if (IS_MASK_SET(u8BAT1_MISC3, bat1_csp_en))
			{
				SetBatCSPModeEnable();
			}
			else
			{
				SetBatCSPModeDisable();
			}
		}
	}
	else
	{
		u8BAT1_CSP_Status_L = 0;
		u8BAT1_CSP_Status_H = 0;
		u8BAT1_CSP_STA = 0;
		u8BAT1_CSP_Debug = 0;
		u8BAT1_CSP_Data_Status = 0;
	}
}

/**
 * @brief Retrieves extended information from the battery CSP (Cell Swelling Protection).
 *
 * This function performs a two-step SMBus communication sequence to obtain extended
 * information from the battery's CSP. It first writes a specific command to the battery,
 * then reads a block of data if the battery is present and valid. The function manages
 * status and debug flags to indicate the success or failure of the operation.
 *
 * Operation steps:
 * 1. Checks if the extended info retrieval is enabled via the flag.
 * 2. Verifies that the battery is present and valid.
 * 3. Sends a word command (0x00) with data (0x0066) to the battery.
 * 4. If the write succeeds, reads 28 bytes of block data from command 0x23.
 * 5. Updates status and debug flags based on the outcome of each operation.
 *
 * Flags and status variables are used to track the progress and result of the operation.
 *
 */
void GetBatCSPExtInfo(void)		// [CHECKED] NEED TO CHECK ECRAM ADDRESS FOR BIOS READ
{
	UINT8 bTemp[2];

	if (IS_MASK_SET(u8BAT1_CSP_Flag, GET_CSP_EXT_INFO_EN))
	{
		CLEAR_MASK(u8BAT1_CSP_Flag, GET_CSP_EXT_INFO_EN);

		if (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
		{
			/*
			 * Step 1: Write Word Command 0x00 with 1 word data 0x0066
			 */
			bTemp[0] = 0x66;
			bTemp[1] = 0x00;

			if (bRWSMBus(SmBat_Ch, SMbusWW, SmBat_Addr, 0x00, &bTemp[0], SMBus_NoPEC))
			{
				/*
				 * Step 2: Read Block Data by Command 0x23
				 */
				CLEAR_MASK(u8BAT1_CSP_Debug, SET_CSP_EXT_INFO_FAIL);

				if (bRSMBusBlock(SmBat_Ch, SMbusRBK, SmBat_Addr, 0x23, &BAT1_CSP_ExtInfo[0], 28))
				{
					SET_MASK(u8BAT1_CSP_Flag, GET_CSP_EXT_INFO_DONE);
					CLEAR_MASK(u8BAT1_CSP_Debug, GET_CSP_EXT_INFO_FAIL);
					u8BAT1_CSP_Data_Status = READ_CSP_DATA_DONE;
				}
				else
				{
					SET_MASK(u8BAT1_CSP_Debug, GET_CSP_EXT_INFO_FAIL);
					u8BAT1_CSP_Data_Status = READ_CSP_DATA_FAIL;
				}
			}
			else
			{
				SET_MASK(u8BAT1_CSP_Debug, SET_CSP_EXT_INFO_FAIL);
				u8BAT1_CSP_Data_Status = READ_CSP_DATA_FAIL;
			}
		}
		else
		{
			u8BAT1_CSP_Data_Status = READ_CSP_DATA_FAIL;
		}
	}
}

/**
 * @brief Clears the BAT1_CSP_ExtInfo buffer and resets related flags.
 *
 * This function sets all elements of the BAT1_CSP_ExtInfo array to zero,
 * effectively clearing any extended information stored for the battery CSP.
 * It also clears the GET_CSP_EXT_INFO_EN and GET_CSP_EXT_INFO_DONE flags
 * in the u8BAT1_CSP_Flag variable using the CLEAR_MASK macro.
 *
 * @note Assumes BAT1_CSP_ExtInfo is an array of at least 28 elements.
 */
void ClrBatCSPExtInfo(void)
{
	UINT8 i;

	for (i = 0; i < 28; i++)
	{
		BAT1_CSP_ExtInfo[i] = 0;
	}

	CLEAR_MASK(u8BAT1_CSP_Flag, GET_CSP_EXT_INFO_EN);
	CLEAR_MASK(u8BAT1_CSP_Flag, GET_CSP_EXT_INFO_DONE);
}
#endif

/**
 * @brief Manages the polling and flag setting for BAT1 battery data.
 *
 * This function checks if the BAT1 battery is valid, not in ship mode, and the SMBus is not stopped.
 * If all conditions are met, it sets various flags to request battery data polling, such as temperature,
 * status, charge/discharge current, voltage, full capacity, RSOC, remaining capacity, cell voltages,
 * cycle count, and maximum error.
 *
 * Additional flags are set based on battery design voltage and the presence of certain battery information
 * (CT label and manufacturer name).
 *
 */
void Bat1DataManager(void)		// [CHECKED]
{
	UINT8 i;

	if (IS_MASK_SET(u8BAT1_MISC3, bat1_valid)
			&& IS_MASK_CLEAR(u8RTM_EVENT, stop_smbus)
			&& IS_MASK_CLEAR(u8BAT1_MISC3, bat1_shipmode))
	{
		/* Polling battery data */
		u8SMBus1_Flag3 |= (F_BAT1_Temp+F_BAT1_Status+F_BAT1_Chg_Curr+F_BAT1_Volt+F_BAT1_Chg_Volt+F_BAT1_Dsg_Volt+F_BAT1_Dsg_Cap+F_BAT1_Curr);
		u8SMBus1_Flag4 |= (F_BAT1_Full_Cap+F_BAT1_RSOC+F_BAT1_Rem_Cap+F_BAT1_Cell1_Volt+F_BAT1_Cell2_Volt+F_BAT1_Cell3_Volt+F_BAT1_Cycle_Count);
		u8SMBus1_Flag2 |= (F_BAT1_Max_Error);

		if (u16BAT1_DVOLT > BAT_4CELL_VOLT)
		{
			/* design voltage over 14000mV for 4S */
			u8SMBus1_Flag4 |= F_BAT1_Cell4_Volt;
		}

		if (IS_MASK_CLEAR(u8BAT1_MISC3, bat1_hp_ct_label))
		{
			for (i = 0; i < sizeof(BAT1_CT_LABEL); i++)
			{
				BAT1_CT_LABEL[i] = 0;
			}

			u8SMBus1_Flag2 |= (F_BAT1_CT_Label);
		}

		if (IS_MASK_CLEAR(u8BAT1_MISC3, bat1_manufactor_name))
		{
			for (i = 0; i < 32; i++)
			{
				BAT1_MNAME[i] = 0;
			}

			u8SMBus1_Flag2 |= (F_BAT1_Mfg_Name);
		}
	}
}

/**
 * @brief Handles the PCU (Power Control Unit) mode operations for Battery 1.
 *
 * This function checks if the system should enter PCU mode for Battery 1 by evaluating
 * specific status and control flags. If entry conditions are met and the PCU mode is not
 * already running, it further checks the battery status and validity. Depending on whether
 * a force discharge is requested, it either initiates a forced discharge or a forced charge
 * sequence by controlling hardware pins and calling the appropriate routines. If the battery
 * is not present or valid, it clears the PCU mode and related flags.
 *
 * Flags and operations:
 * - Checks and sets/clears `pcu_mode_enter`, `pcu_mode_run`, and `bat1_force_dischg` in `u8BAT1_MISC`.
 * - Checks battery presence (`bat_in` in `u8BAT1_STATUS`) and validity (`bat1_valid` in `u8BAT1_MISC3`).
 * - Calls hardware control functions: `Adp150_OUT()`, `Adp150_IN()`, `SetBatDisChgPin()`, and `ProcessBatDischarging()`.
 */
void WMI_Bat_2009(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8BAT1_MISC, pcu_mode_enter))
	{
		/* Enter PCU Mode */
		if (IS_MASK_CLEAR(u8BAT1_MISC, pcu_mode_run))
		{
			/* Run PCU Command */
			if (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
			{
				if (IS_MASK_SET(u8BAT1_MISC, bat1_force_dischg))
				{
					/* PCU Force Discharge command */
					Adp150_OUT();
					SetBatDisChgPin();
					ProcessBatDischarging();
				}
				else
				{
					/* PCU Force Charge command */
					Adp150_IN();
					SetBatDisChgPin();
				}

				SET_MASK(u8BAT1_MISC, pcu_mode_run);
			}
			else
			{
				/* Clear PCU Flag */
				CLEAR_MASK(u8BAT1_MISC, pcu_mode_enter);
				CLEAR_MASK(u8BAT1_MISC, pcu_mode_run);
				CLEAR_MASK(u8BAT1_MISC, bat1_force_dischg);
			}
		}
	}
}

/**
 * @brief Checks and decrements the battery ship wait counter.
 *
 * This function checks if the battery ship wait counter (`u8BSHP_WaitFinish`) is non-zero.
 * Waitting battery exit ship mode and ready to read battery correct information.
 * If so, it decrements the counter. When the counter reaches zero and the system is in S5 state,
 * additional actions (currently disabled by preprocessor directive) may be performed, such as
 * clearing the battery-in status and reading battery alarm status via SMBus.
 *
 */
void CheckBatShipComplete(void)		// [CHECKED]
{
	if (u8BSHP_WaitFinish != 0)
	{
		u8BSHP_WaitFinish--;
#if 0

		if ((u8BSHP_WaitFinish == 0) && (SystemIsS5))
		{
			CLEAR_MASK(u8BAT1_STATUS,bat_in);
			(bRWSMBus(SmBat_Ch, SMbusRW, SmBat_Addr,C_RC_ALARM, &Test_RAM1, 0)) ;
		}

#endif
	}
}

/**
 * @brief Processes the manufacturing autocharge logic for the battery.
 *
 * This function manages the automatic charging and discharging of the battery in manufacturing mode.
 * It checks the battery status and adapter connection, and then determines whether to charge,
 * discharge, or stop charging the battery based on the current Relative State of Charge (RSOC)
 * compared to the manufacturing target RSOC (u8Mfg_RSOC).
 *
 * Logic:
 * - If the battery is present and the adapter is connected:
 *   - If the current RSOC is less than the target RSOC, charging is initiated.
 *   - If the current RSOC is greater than the target RSOC, forced discharging is initiated.
 *   - If the current RSOC equals the target RSOC, charging is stopped.
 *   - In each case, the manufacturing charge flow status (u8Mfg_Charge_Flow) is updated accordingly.
 * - If the battery or adapter is not present, an error state is set in the manufacturing charge flow.
 *
 * The function also interacts with various hardware control functions and updates several status flags
 * to reflect the current charging/discharging state.
 */
void ProcessMfgAutocharge(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
	{
		if (u8BAT1_RSOC < (u8Mfg_RSOC & 0x7F))
		{
			CLEAR_MASK(u8BAT1_MISC, bat1_force_dischg);
			Adp150_IN();
			/* Set charging flag for OS */
			SET_MASK(u8BAT1_STATE, bat_charging);
			SET_MASK(u8BAT1_CHARGE_STATUS, bat_incharge);
			SetFastChargeControl();
			CheckTimerProtect();
			CheckFastChrgVoltage();
			/* Reset Mfg charge mode */
			u8Mfg_Charge_Flow &= 0x0F;
			/* Set bit4 = charge */
			u8Mfg_Charge_Flow |= 0x10;
		}
		else if (u8BAT1_RSOC > (u8Mfg_RSOC & 0x7F))
		{
			SET_MASK(u8BAT1_MISC, bat1_force_dischg);
			Adp150_OUT();
			/* handle battery discharging */
			ProcessBatDischarging();
			/* Reset Mfg charge mode */
			u8Mfg_Charge_Flow &= 0x0F;
			/* Set bit5 = discharge */
			u8Mfg_Charge_Flow |= 0x20;
		}
		else if (u8BAT1_RSOC == (u8Mfg_RSOC & 0x7F))
		{
			CLEAR_MASK(u8BAT1_MISC, bat1_force_dischg);
			Adp150_IN();
			TurnOffChgBAT1();
			/* Reset Mfg charge mode */
			u8Mfg_Charge_Flow &= 0x0F;
			/* Set bit6 = stop charge */
			u8Mfg_Charge_Flow |= 0x40;
		}
	}
	else
	{
		/* Reset Mfg charge mode */
		u8Mfg_Charge_Flow &= 0x0F;
		/* Set bit7 = error */
		u8Mfg_Charge_Flow |= 0x80;
	}
}

/**
 * @brief Processes the battery discharging state and handles related actions.
 *
 * This function manages the battery discharging process. If the battery is not currently
 * discharging but is present, it turns off charging and sets the discharging flag.
 * Otherwise, it performs a series of battery management tasks, including:
 * - Setting the battery low level for small memory
 * - Executing the battery discharge method
 * - Handling critical low battery conditions
 * - Managing discharge OTP (One-Time Programmable) operations
 * - (If enabled) Handling GPU dynamic boost for nVidia DBDC support
 * - Waking up the system on S3 state if battery is low and wake-on-S3 is not set
 * - (If enabled) Handling battery low shutdown procedures
 *
 * Conditional compilation is used to include or exclude features such as GPU dynamic boost
 * and battery low shutdown support.
 */
void ProcessBatDischarging(void)		// [CHECKED]
{
	/*
	 * Process battery discharging
	 */
	if (IS_MASK_CLEAR(u8BAT1_STATE, bat_discharging) && IS_MASK_SET(u8BAT1_STATUS, bat_in))
	{
		/* if not in discharging */
		TurnOffChgBAT1();
		/* set battery discharging flag */
		SET_MASK(u8BAT1_STATE, bat_discharging);
	}
	else
	{
		/* Bat Low Level of Small Memory */
		SetBatLowLevel();
		BatteryDischargeMethod();
		BatteryCriticalLowMethod();
		DischargeBatOTP();
#if (nVidia_DBDC_SUPPORT)
		GpuDynamicBoostHandle();
#endif

		if (IS_MASK_CLEAR(u8BAT1_MISC, bat1_low_wake_on_s3))
		{
			/* S3 Bat Low Wake */
			BatLowWakeUp();
		}

#if (BAT_LOW_SHUTDOWN_SUPPORT)
		/* don't support battery very low shutdown */
		BatLowShutdown();
#endif
	}
}

/**
 * @brief Handles battery low wake-up events during S3 (suspend to RAM) state.
 *
 * This function monitors the battery's remaining state of charge (RSOC) and, if it falls
 * below a defined threshold while the system is in S3, initiates a wake-up event.
 * Depending on the platform configuration, it either generates an ACPI SCI event or
 * pulses the power button to wake the system. It also sets various status and state flags
 * to indicate a critical battery condition to the OS and BIOS, and manages debounce timers.
 *
 * Conditions checked:
 * - Battery RSOC is less than or equal to the S3 wake-up capacity threshold.
 * - System is currently in S3 state.
 * - Battery 1 is valid.
 *
 * Actions performed on battery low:
 * - Decrements the S3 wake timer and, if expired, triggers a wake event.
 * - Sets flags for battery low wake, battery critical state, and S3 critical low status.
 * - Resets the debounce timer.
 *
 * If conditions are not met, the S3 wake timer is reset and the low wake flag is cleared.
 */
void BatLowWakeUp(void)		// [CHCECKED]
{
	if ((u8BAT1_RSOC <= u8BAT_S3WAKE_CAP)
			&& (SystemIsS3)
			&& IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
	{
		if ((--u8BAT1_S3WAKE_Time) == 0)
		{
			if (SystemIsS3)
			{
#ifdef WIN11_24H2_WAKE_EVENT
				/*
				 * AMD suggestion Q-event to notify system when battery low
				 * event in M.S
				 */
				ACPI_Gen_Int(QEVENT_SCI);
				SET_MASK(u8SYS_WAKE_SOURCE, bat_wake);
				WakeUpReasonFIFO(u8SYS_WAKE_SOURCE);
#else
				/* send a power button to wake up system */
				PulseSBPowerButton(T_MS_WAKE);
				SET_MASK(u8SYS_WAKE_SOURCE, bat_wake);
#endif /* end of (AMD_MODERN_STANDBY_S3) */
			}

			u8BAT1_S3Wake_Delay_Time = 15;
			SET_MASK(u8BAT1_MISC, bat1_low_wake_on_s3);
			/* Report battery Critical to OS */
			SET_MASK(u8BAT1_STATE, bat_critical);
			/* For BIOS recognize S3 Critical Low */
			SET_MASK(u8BAT1_STATUS, bat_critical_in_s3);
			/* reload debounce timer */
			u8BAT1_S3WAKE_Time = 10;
		}
	}
	else
	{
		u8BAT1_S3WAKE_Time = 10;
		CLEAR_MASK(u8BAT1_MISC, bat1_low_wake_on_s3);
	}
}

/**
 * @brief Checks the status of the SMBus battery and manages charging state.
 *
 * This function monitors the battery status via SMBus and updates the charging
 * state accordingly. If the battery gauge is valid and has been charging for at least
 * 5 seconds, it checks if the battery is fully charged and transfers to the terminate
 * charge state if so. Otherwise, it sets the charger flow to waiting, resets the full
 * time counter, sets charging flags, triggers a power management event, and wakes up
 * the battery charging process.
 *
 * If the battery gauge is not valid, and 30 seconds have elapsed, it sets a timer to
 * re-enable charging current. There is also a disabled code block for retrying SMBus
 * communication and reading battery information if needed.
 */
void CheckSMBusStatus(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
	{
		/* battery gauge is working, enter precharge and type ready */
		if (u16Charge_Time >= 5)		/* Change to 5 sec for meet HP spec. */
		{
			if (IS_MASK_SET(u8BAT1_STA_L, sta_fully_charge))
			{
				Transfer2TerminateChrg();
			}
			else
			{
				SetChargerFlowState(WaitingCharge);
				u8BAT1_Full_Time = 0;
				/* set charging flag for OS */
				SET_MASK(u8BAT1_STATE, bat_charging);
				SET_MASK(u8BAT1_CHARGE_STATUS, bat_incharge);
				ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
				WakeUpChargeBattery();
			}
		}
	}
	else
	{
#if 0

		if (bRWSMBus(SmBat_Ch, SMbusRW, SmBat_Addr,C_RSOC, &u8BAT1_RSOC_L, 0))    // Re-try reading smbus
		{
			if (u8BAT1_Id_Task_Flag!=0xFF)
			{
				//if(u8BAT1_Id_Task_Flag!=0xDD)    // Battery isn't OK
				{
					ReadBatteryInformation();
				}
			}
		}
		else
#endif
		{
			if (IS_MASK_CLEAR(u8BAT1_MISC3, bat1_valid) && (u16Charge_Time == 30))
			{
				/* Count 30 Sec */
				/* To make sure charge currnet return to 256 mA after 30 sec */
				u8SBC_ReWrTimer = (SCStep_ReEnableCounter - 30);
			}
		}
	}
}

/**
 * @brief Transfers the charging process to fast charge mode.
 *
 * This function sets the charger flow state to normal charge, resets the battery full,
 * over-voltage protection (OVP), and under-voltage protection (UVP) timers, and then
 * initiates the normal battery charging process.
 */
void Transfer2FastCharge(void)		// [CHECKED]
{
	SetChargerFlowState(NormalCharge);
	u8BAT1_Full_Time = 0;
	u8BAT1_OVP_Time = 0;
	u8BAT1_UVP_Time = 0;
	NormalChargeBattery();
}

/**
 * @brief Transitions the charging process to the "Terminate Charge" state.
 *
 * This function performs the following actions:
 * - Clears the charging flag for the battery (no charging flag for OS).
 * - Switches the charger flow state to "TerminateChrg".
 * - Disables the charger hardware.
 * - Notifies the power management system of the state change in normal SCI mode.
 *
 * This function is typically called when the battery charging process needs to be safely terminated.
 */
void Transfer2TerminateChrg(void)		// [CHECKED]
{
	/* no charging flag for OS */
	CLEAR_MASK(u8BAT1_STATE, bat_charging);
	/* switch to terminate charge step */
	SetChargerFlowState(TerminateChrg);
	DisableCharger();
	ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
}

#if (HP_BAT_CARE_SUPPORT)
/**
 * @brief Checks the battery's Relative State of Charge (RSOC) and updates charging status flags.
 *
 * This function monitors the battery's RSOC against configured high and low limits.
 * - If the RSOC exceeds the high limit and the battery is not already marked as fully charged,
 *   it sets the fully charged flag and initiates the transition to terminate charging,
 *   unless the high limit is set to 100 (special case).
 * - If the RSOC drops below the low limit while the fully charged flag is set,
 *   it clears the fully charged flag.
 * - If the fully charged flag is set but the charging process is not in the terminate state,
 *   it triggers the transition to terminate charging.
 *
 */
void CheckBatteryRSOC(void)		// [CHECKED]
{
	if (u8BAT1_RSOC_Chg_HiLimit)
	{
		if (IS_MASK_CLEAR(u8HP_Sys_Flag, HP_FullyCharged))
		{
			if (u8BAT1_RSOC >= u8BAT1_RSOC_Chg_HiLimit)
			{
				if (u8BAT1_RSOC_Chg_HiLimit != 100)
				{
					SET_MASK(u8HP_Sys_Flag, HP_FullyCharged);
					Transfer2TerminateChrg();
				}
			}
		}
		else if (u8BAT1_RSOC < u8BAT1_RSOC_Chg_LoLimit)
		{
			CLEAR_MASK(u8HP_Sys_Flag, HP_FullyCharged);
		}
		else
		{
			if (u8Charge_Proc_Step != TerminateChrg)
			{
				Transfer2TerminateChrg();
			}
		}
	}
}
#endif

/**
 * @brief Handles the battery recharge process.
 *
 * This function checks if the battery recharge flag (`bat_recharge`) is set in `u8BAT1_CHARGE_STATUS`.
 * If the flag is set, it increments the `u8RECHARGE_TIMER`. When the timer exceeds the predefined
 * recharge time (`T_BAT_RECHG_TIME`), it resets the timer, clears the recharge flag, and logs the
 * event by calling `BAT_RamDebug` twice with the value `0xCC`.
 */
void ReChargeBattery(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8BAT1_CHARGE_STATUS, bat_recharge))
	{
		u8RECHARGE_TIMER++;

		if (u8RECHARGE_TIMER > T_BAT_RECHG_TIME)
		{
			u8RECHARGE_TIMER = 0;
			CLEAR_MASK(u8BAT1_CHARGE_STATUS, bat_recharge);
			BAT_RamDebug(0xCC);
			BAT_RamDebug(0xCC);
		}
	}
}

/**
 * @brief Turns off charging for Battery 1 (BAT1).
 *
 * This function clears all charging and discharging flags associated with BAT1,
 * updates the charge status, and disables the charger hardware.
 * It ensures BAT1 is neither charging nor discharging after execution.
 */
void TurnOffChgBAT1(void)		// [CHECKED]
{
	/* Clr all charging flags, and setting pins */
	CLEAR_MASK(u8BAT1_STATE, bat_charging);
	/* clear battery discharging flag */
	CLEAR_MASK(u8BAT1_STATE, bat_discharging);
	CLEAR_MASK(u8BAT1_CHARGE_STATUS, bat_incharge);
	DisableCharger();
}

/**
 * @brief Handles battery identification completion and configures battery parameters.
 *
 * This function is called when battery identification is completed. It sets the battery as valid,
 * clears any ship mode errors, sets the OTP (Over-Temperature Protection) default value, and
 * configures the OCP (Over-Current Protection) limit. Based on the detected battery design voltage,
 * it determines the number of cells and sets the corresponding over-voltage protection (OVP),
 * under-voltage protection (UVP), and pre-charge threshold values.
 *
 * - For batteries with voltage greater than BAT_4CELL_VOLT, it assumes a 4-cell configuration.
 * - For other voltages, it configures for 3-cell or 2-cell batteries depending on the presence of
 *   the SUP_2S_Battery macro.
 *
 * @note The configuration for 2-cell batteries is only available if SUP_2S_Battery is defined.
 */
void BatIdentifyDoneMethod(void)		// [CHECKED]
{
	SET_MASK(u8BAT1_MISC3, bat1_valid);
	/* ship mode for SMBus error */
	CLEAR_MASK(u8BAT1_STATUS, bat_shipmode_error);
	/* set OTP default to 55'C (2732+550) New battery OTP */
	u16BAT1_OTP = T_SMB_55;

	if (u16BAT1_DVOLT > BAT_4CELL_VOLT)
	{
		/* design voltage > 14000mV for 4SxP */
		u8BAT1_Cell = 4;
		/* 17.8V pre-cell 4.45V */
		u16BAT1_OVP = 17800;
		/* 11.8V pre-cell 2.95V */
		u16BAT1_UVP = 11800;
		/* 12V pre-cell 3.0V */
		u16PreCharge_Threshold = 12000;
	}

#ifndef SUP_2S_Battery
	else
	{
		u8BAT1_Cell = 3;
		/* 13.35V pre-cell 4.45V */
		u16BAT1_OVP = 13350;
		/* 11.8V pre-cell 2.95V */
		u16BAT1_UVP = 8850;
		/* 9V pre-cell 3.0V */
		u16PreCharge_Threshold = 9000;
	}

#else
	else if (u16BAT1_DVOLT > BAT_3CELL_VOLT)
	{
		u8BAT1_Cell = 3;
		/* 13.35V pre-cell 4.45V */
		u16BAT1_OVP = 13350;
		/* 11.8V pre-cell 2.95V */
		u16BAT1_UVP = 8850;
		/* 9V pre-cell 3.0V */
		u16PreCharge_Threshold = 9000;
	}
	else
	{
		u8BAT1_Cell = 2;
		/* 13.35V pre-cell 4.45V */
		u16BAT1_OVP = 9000;
		/* 11.8V pre-cell 2.95V */
		u16BAT1_UVP = 5900;
		/* 9V pre-cell 3.0V */
		u16PreCharge_Threshold = 6000;
	}

#endif
#ifdef PLATFORM_OCP_SUPPORT
	HookPlatformOCPLimit();
#endif
	SetBatOCPLimit();
#ifdef SUP_Low_Power_OCP
	InitBatOCPLimitChange();
#endif
#if (PLATFORM_ID == AMD_PLATFORM)
	/* AMD power management of AC in */
	// ApuSetPowerState(ps_clear);
	AmdSetSystemPowerState(PState_BATIn);
	ApuOcpLevelMethod(DPLX_SET_POWER_STATE);
#endif
}

#ifdef SUP_Low_Power_OCP
void InitBatOCPLimitChange(void)
{
	if (u8BAT1_RSOC_L > AC_BAT_OCP_LOW_STEP)
	{
		CLEAR_MASK(BatOCPStep, AcBatOCPStep);	// 40%
	}
	else
	{
		SET_MASK(BatOCPStep, AcBatOCPStep);		// 30%
	}
}
void BatOCPLimitChange(void)
{
	//BYTE fChange = 0;
	if (IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
	{
		if (u8BAT1_RSOC_L > AC_BAT_OCP_LOW_R_STEP)	// 40%
		{
			if (IS_MASK_SET(BatOCPStep, AcBatOCPStep))
			{
				CLEAR_MASK(BatOCPStep, AcBatOCPStep);
				IntelSetSystemPowerState(PState_ACDC_30);
			}
		}
		else if (u8BAT1_RSOC_L < AC_BAT_OCP_LOW_STEP)	// 30%
		{
			if (IS_MASK_CLEAR(BatOCPStep, AcBatOCPStep))
			{
				SET_MASK(BatOCPStep, AcBatOCPStep);
				IntelSetSystemPowerState(PState_ACDC_40);
			}
		}
	}
}
#endif

#if (HP_BAT_COUNTERFEIT_SUPPORT)
/**
 * @brief Checks for counterfeit battery by verifying specific patterns in manufacturer name and CT label.
 *
 * This function inspects the global arrays `BAT1_MNAME` and `BAT1_CT_LABEL` to determine if the battery
 * matches known patterns that indicate authenticity or possible counterfeiting. It sets or clears specific
 * bits in the `u8BAT1_MISC3` variable using the `SET_MASK` and `CLEAR_MASK` macros:
 *
 * - If the manufacturer name (`BAT1_MNAME`) matches the pattern "-A" followed by five null bytes
 *   at positions 9 to 15, the `bat1_manufactor_name` bit is set; otherwise, it is cleared.
 * - If the CT label (`BAT1_CT_LABEL`) has '6' at position 0, 0x00 at position 14, and 0x01 at position 15,
 *   the `bat1_hp_ct_label` bit is set; otherwise, it is cleared.
 *
 * This function is used to help identify counterfeit or non-genuine batteries.
 */
void CheckBatteryCounterfeit(void)		// [CHECKED]
{
	if ((BAT1_MNAME[9] == '-')
			&& (BAT1_MNAME[10] == 'A')
			&& (BAT1_MNAME[11] == 0x00)
			&& (BAT1_MNAME[12] == 0x00)
			&& (BAT1_MNAME[13] == 0x00)
			&& (BAT1_MNAME[14] == 0x00)
			&& (BAT1_MNAME[15] == 0x00))
	{
		SET_MASK(u8BAT1_MISC3, bat1_manufactor_name);
	}
	else
	{
		CLEAR_MASK(u8BAT1_MISC3, bat1_manufactor_name);
	}

	if ((BAT1_CT_LABEL[00] == '6')
			&& (BAT1_CT_LABEL[14] == 0x00)
			&& (BAT1_CT_LABEL[15] == 0x01))
	{
		SET_MASK(u8BAT1_MISC3, bat1_hp_ct_label);
	}
	else
	{
		CLEAR_MASK(u8BAT1_MISC3, bat1_hp_ct_label);
	}
}
#endif

/**
 * @brief Reads and initializes battery information.
 *
 * Read battery information and store at EC space for ACPI OS
 * This routine will setup a 100ms polling job in SMBus access.
 * And follow the table define to read battery data.
 *
 * This function performs the following actions:
 * - Initiates a 100ms SMBus polling interval when the battery is inserted and the gauge is operational.
 * - Starts the battery identification polling process.
 * - Resets the battery 1 identification retry counter.
 * - Sets the battery 1 identification data table index to 0.
 * - Clears the battery 1 status register.
 * - Sets the battery 1 identification read step to retrieve a valid ID.
 * - Sets the battery 1 status flag in the SMBus flag register.
 *
 * This function is typically called during battery initialization or insertion events.
 */
void ReadBatteryInformation(void)		// [CHECKED]
{
	/*
	 * Initial a 100ms SMBus polling while battery insert and gauge working
	 */
	/* Start battery id polling */
	u8BAT1_Id_Task_Flag = 0xFF;
	/* battery 1 identify re-try counter */
	u8BAT1_Id_Time = 100;
	/* table index=0x00 */
	u8BAT1_Id_Data_Index = 0x00;
	u8BAT1_STA_L = 0;
	u8BAT1_Id_Read_Step = BAT_ID_GET_VALID;
	SET_MASK(u8SMBus1_Flag3,F_BAT1_Status);
}

const POLL_BAT_STEP BAT1_ID_RDWD_TBL[] =
{
	{F_BAT1_Status,				&u8SMBus1_Flag3},
	{F_BAT1_Temp,				&u8SMBus1_Flag3},
	{F_BAT1_RSOC,				&u8SMBus1_Flag4},
	{F_BAT1_Dsg_Volt,			&u8SMBus1_Flag3},
	{F_BAT1_Dsg_Cap,			&u8SMBus1_Flag3},
	{F_BAT1_Rem_Cap,			&u8SMBus1_Flag4},
	{F_BAT1_Full_Cap,			&u8SMBus1_Flag4},
	{F_BAT1_Chg_Curr,			&u8SMBus1_Flag3},
	{F_BAT1_Chg_Volt,			&u8SMBus1_Flag3},
	{F_BAT1_Max_Error,			&u8SMBus1_Flag2},
	{F_BAT1_Cycle_Count,		&u8SMBus1_Flag4},
	{F_BAT1_Date,				&u8SMBus1_Flag2},
	{F_BAT1_Spec,				&u8SMBus1_Flag2},
	{F_BAT1_Chem,				&u8SMBus1_Flag2},
	{F_BAT1_Dev_Name,			&u8SMBus1_Flag2},
	{F_BAT1_CT_Label,			&u8SMBus1_Flag2},
	{F_BAT1_Mfg_Name,			&u8SMBus1_Flag2},
	{F_BAT1_SN,					&u8SMBus1_Flag2}
};

/**
 * @brief Polls and processes the identification data for Battery 1.
 *
 * This function manages the state machine for reading and validating the identification
 * data from Battery 1. It checks various flags and timers to determine if the battery
 * data is ready to be processed, handles error conditions, and steps through the process
 * of reading and validating battery identification data. The function also supports
 * additional features such as battery counterfeit detection, low temperature behavior,
 * and automation for power-on checks if enabled by compile-time flags.
 *
 * The function performs the following steps:
 * 1. Checks if the battery identification task should proceed based on flags and timers.
 * 2. Handles battery read failure events and updates failure counters.
 * 3. Steps through a state machine to:
 *    - Validate battery status.
 *    - Set up read conditions.
 *    - Wait for read completion.
 *    - Validate the read data.
 *    - Finalize the identification process.
 * 4. If enabled, triggers automation for power-on checks when conditions are met.
 *
 * @note This function depends on several global variables and compile-time feature flags.
 *       It is intended to be called periodically to poll the battery identification status.
 */
void PollBat1IdentifyData(void)		// [CHECKED]
{
	UINT8 tbl_len = 0;
	UINT8 idx = 0;

	if (u8BSHP_WaitFinish != 0)
	{
		return;
	}

	if (u8BAT1_Id_Task_Flag != 0xFF)
	{
		return;
	}
	else
	{
		if (u8BAT1_Data_Ready_Time != 0)
		{
			u8BAT1_Data_Ready_Time--;
			return;
		}
	}

	if (IS_MASK_SET(u8EVENT_PENDING,evt_bat_read_fail))
	{
		CLEAR_MASK(u8EVENT_PENDING,evt_bat_read_fail);
		SetBatFailCounter();
	}

	tbl_len = (sizeof(BAT1_ID_RDWD_TBL) / sizeof(POLL_BAT_STEP));

	switch (u8BAT1_Id_Read_Step)
	{
	case BAT_ID_GET_VALID :
		if (IS_MASK_CLEAR(u8SMBus1_Flag3, F_BAT1_Status))
		{
			if (IS_MASK_SET(u8BAT1_STA_L, sta_initialized))
			{
				u8BAT1_Id_Read_Step = BAT_ID_SET_READ;
			}
			else
			{
				SET_MASK(u8SMBus1_Flag3, F_BAT1_Status);
			}
		}

		break;

	case BAT_ID_SET_READ:
		for (idx = 0; idx < tbl_len; idx++)
		{
			SET_MASK(*BAT1_ID_RDWD_TBL[idx].ConditionVar, BAT1_ID_RDWD_TBL[idx].Conditionflag);
		}

		u8SMBus1_Index = 0;
		u8BAT1_Id_Read_Step = BAT_ID_READ_COMPLETE;
		break;

	case BAT_ID_READ_COMPLETE:
		for (idx = 0; idx < tbl_len; idx++)
		{
			if (IS_MASK_SET(*BAT1_ID_RDWD_TBL[idx].ConditionVar, BAT1_ID_RDWD_TBL[idx].Conditionflag))
			{
				break;
			}
		}

		if (idx == tbl_len)
		{
			u8BAT1_Id_Read_Step = BAT_ID_READ_VALID;
		}

		break;

	case BAT_ID_READ_VALID:
		if (IS_MASK_SET(u8BAT1_STA_L, sta_initialized))
		{
			BatIdentifyDoneMethod();
#if (HP_BAT_COUNTERFEIT_SUPPORT)
			CheckBatteryCounterfeit();
#endif
#if (HP_BLT_SUPPORT)
			/* check LTemp status if battery data is vaild!! */
			BatLowTempBehavior();
#endif
			u8BAT1_Id_Read_Step = BAT_ID_READ_DONE;
		}
		else
		{
			u8BAT1_Id_Read_Step = BAT_ID_SET_READ;
		}

		break;

	case BAT_ID_READ_DONE:
		u8BAT1_Id_Task_Flag = 0xDD;
		u8BAT1_Id_Read_Step = BAT_ID_SET_READ;
		break;

	default:
		break;
	}

#if (EC_ELPM_SUPPORT)

	if (IS_MASK_SET(u8PowerSeq_Flag, eLPM_PWRBTN)
			/*
			 * ok or fail, it should be go to next step for power on check.
			 */
			&& ((u8BAT1_Id_Task_Flag == 0xDD) || (u8BAT1_Id_Task_Flag == 0xEE)))
	{
		SET_MASK(u8EC_PSW, ec_automation);
		u8AUTOMATION_RESUME = 1;
		/*
		 * The battery information should be ok,
		 * it can check power on condition immediately.
		 */
		ECAutoMation();
	}

#endif /* EC_ELPM_SUPPORT */
}

/**
 * @brief Handles the battery discharge process and updates battery status flags.
 *
 * This function checks the current battery and power status, and manages the
 * battery low and critical flags based on the remaining state of charge (RSOC)
 * and other conditions. It also triggers a power management event when the battery
 * level drops below a warning threshold, and sets a critical flag if the battery
 * is at or below the S3 wake capacity. The function resets warning and timer values
 * if the battery or power status is invalid. For AMD platforms, it calls a platform-
 * specific hook when operating in battery mode.
 *
 * Conditions checked:
 * - Battery and power-on flags must be set.
 * - If battery RSOC is less than or equal to the low capacity threshold, the low
 *   timer exceeds 10, and the adapter is not connected, the battery low flag is set.
 * - If the warning capacity changes, a power management event is triggered.
 * - If RSOC is at or below the S3 wake threshold, the battery critical flag is set.
 * - If battery or power-on flags are not set, the low timer and warning capacity
 *   are reset to default values.
 * - On AMD platforms, an additional hook is called in battery mode.
 */
void BatteryDischargeMethod(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8POWER_FLAG1, power_on) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
	{
		/* assume not in low state */
		CLEAR_MASK(u8BAT1_STATUS, bat_low);

		if ((u8BAT1_RSOC <= u8BAT_LOW_CAP) && ((++u8BAT1_LOW_TIMER) > 10) && IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))
		{
			/* set battery low flag */
			SET_MASK(u8BAT1_STATUS, bat_low);

			if (u8BAT_WARN_CAP != u8BAT1_RSOC)
			{
				u8BAT_WARN_CAP = u8BAT1_RSOC;
				ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);

				if (u8BAT1_RSOC <= u8BAT_S3WAKE_CAP)
				{
					/* Bat Low Level of Small Memory */
					SET_MASK(u8BAT1_STATE, bat_critical);
				}
			}
		}
	}
	else
	{
		u8BAT1_LOW_TIMER = 0;
		u8BAT_WARN_CAP = u8BAT_LOW_CAP;
	}

#if (PLATFORM_ID == AMD_PLATFORM)
	HookDplxInBatteryMode();
#endif
}

/**
 * @brief Handles actions when the battery reaches critical low levels.
 *
 * This function checks if the battery's remaining state of charge (RSOC) is less than or equal to
 * the S3 wake capacity threshold and the adapter is not connected. If so, it sets specific flags
 * in u8BAT1_Critical_Action when the RSOC matches the threshold or is one or two units below it.
 * Additionally, if any of these critical low flags are set and the RSOC is below the threshold,
 * it increments the critical low timer up to a defined maximum.
 *
 * Conditions:
 * - Only operates when the adapter is not connected.
 * - Sets flags for RSOC at threshold, threshold-1, and threshold-2.
 * - Increments the critical low timer if any critical low flag is set and RSOC is below threshold.
 */
void BatteryCriticalLowMethod(void)		// [CHECKED]
{
	if ((u8BAT1_RSOC <= u8BAT_S3WAKE_CAP) && IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))
	{
		if (u8BAT1_RSOC == u8BAT_S3WAKE_CAP)
		{
			SET_MASK(u8BAT1_Critical_Action, Reach_low_0);
		}

		if (u8BAT1_RSOC == (u8BAT_S3WAKE_CAP-1))
		{
			SET_MASK(u8BAT1_Critical_Action, Reach_low_1);
		}

		if (u8BAT1_RSOC == (u8BAT_S3WAKE_CAP-2))
		{
			SET_MASK(u8BAT1_Critical_Action, Reach_low_2);
		}

		if ((u8BAT1_RSOC <= (u8BAT_S3WAKE_CAP-1))
				&& (IS_MASK_SET(u8BAT1_Critical_Action, Reach_low_0)
					|| IS_MASK_SET(u8BAT1_Critical_Action, Reach_low_1)
					|| IS_MASK_SET(u8BAT1_Critical_Action, Reach_low_2)))
		{
			if (u8BAT1_Critical_Time <= T_BAT_CRT_LOW_TIME)
			{
				u8BAT1_Critical_Time++;
			}
		}
	}
}

/**
 * @brief Sets the discharge pin state and reports AC line status accordingly.
 *
 * This function sets the discharge pin based on the provided state.
 * If the state is non-zero, it reports AC Off-line by calling SetACOffLine().
 * If the state is zero, it checks if the system adapter is not too small and if the adapter pin flag is set.
 *   - If both conditions are true, it reports AC On-line by calling SetACOnLine().
 *   - Otherwise, it reports AC Off-line by calling SetACOffLine().
 *
 * @param state The desired state of the discharge pin (non-zero for active, zero for inactive).
 */
void SetDischargePin(UINT8 state)		// [CHECKED]
{
	if (state)
	{
		/* Report AC Off-line */
		SetACOffLine();
	}
	else
	{
		if ((!CheckSystemAdpTooSmall()) && IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
		{
			/* Report AC On-line */
			SetACOnLine();
		}
		else
		{
			/* Report AC Off-line */
			SetACOffLine();
		}
	}
}

/**
 * @brief Controls the battery discharge pin based on adapter and battery status.
 *
 * This function manages the battery discharge logic depending on various power and battery conditions.
 * - If the system detects that the adapter is too small and the adapter pin is set:
 *   - If the system is powered on, it forces battery discharge, disables Type-C PD power if supported,
 *     switches adapter output, and reloads battery learning settings.
 *   - If not powered on, it disables the discharge pin.
 * - Otherwise, it checks a series of conditions related to power state, battery validity, and adapter status
 *   to determine whether to enable or disable the discharge pin and reloads battery learning settings as needed.
 * - Additionally, if the battery's remaining state of charge (RSOC) is below 1% and remaining capacity is low
 *   while the adapter pin is set, it resets the force discharge mode and clears related battery state flags.
 *
 * The function relies on several macros and external variables to determine the system's power and battery state.
 */
void SetBatDisChgPin(void)		// [CHECKED]
{
	if (CheckSystemAdpTooSmall() && IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
	{
		/* 45W adapter switch to battery mode */
		if (IS_MASK_SET(u8POWER_FLAG1, power_on))
		{
			SET_MASK(u8BAT1_MISC, bat1_force_dischg);
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & (IFX_PD | RTK_PD)) && (TYPEC_PD_CHARGER))

			switch (System_Pd_type)
			{
			case IFX_PD:
			case RTK_PD:
				/* Disable port0(portA) */
				PD_SetPowerDisable(0);
				/* Disable port1(portB) */
#if (PD_PortAll >= 2)
				PD_SetPowerDisable(1);
#endif
				break;
			}

#endif
			Adp150_OUT();
			ReloadLearnSetting();
		}
		else
		{
			SetDischargePin(FALSE);
		}
	}
	else
	{
		if (IS_MASK_SET(u8POWER_FLAG1, power_on)
				&& IS_MASK_SET(u8BAT1_MISC, bat1_force_dischg)
				&& IS_MASK_SET(u8POWER_FLAG1, adapter_pin)
				&& IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
		{
			ReloadLearnSetting();
			SetDischargePin(TRUE);
		}
		else if (IS_MASK_SET(u8BAT1_MISC3, bat1_valid)
				 && IS_MASK_SET(u8PsTime_Status, PS_DisableAdapter))
		{
			ReloadLearnSetting();
			SetDischargePin(TRUE);
		}
		else if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin)
				 && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
		{
			ReloadLearnSetting();
			SetDischargePin(TRUE);
		}
		else
		{
			SetDischargePin(FALSE);
		}

		/*
		 * when battery below 1% EC will reset force discharge mode
		 */
		if ((u8BAT1_RSOC < 0x01)
				&& (u16BAT1_RmCap < 0x0100)
				&& IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
		{
			CLEAR_MASK(u8BAT1_MISC, bat1_force_dischg);
			Adp150_IN();
			CLEAR_MASK(u8BAT1_STATE,bat_critical);
			CLEAR_MASK(u8BAT1_MISC, pcu_mode_enter);
			CLEAR_MASK(u8BAT1_MISC, pcu_mode_run);
		}
	}
}

/**
 * @brief Sets the battery failure state and records the failure ID.
 *
 * This function updates the battery status to indicate a failure, sets the charger flow state
 * to terminate charging, and stores the provided failure ID. It also updates the battery ID task flag
 * if it is not already set to 0xDD.
 *
 * @param FailID The identifier for the specific battery failure.
 */
void SetBatteryFail(UINT8 FailID)		// NEED TO CHECK
{
	SetChargerFlowState(TerminateChrg);
	SET_MASK(u8BAT1_STATUS, bat_destroy);
	u8BAT1_FAIL_ID = FailID;

	if (u8BAT1_Id_Task_Flag != 0xDD)
	{
		u8BAT1_Id_Task_Flag = 0xEE;
	}
}

/**
 * @brief Checks the battery Over-Temperature Protection (OTP) status and handles OTP events.
 *
 * This function monitors the battery temperature and triggers OTP protection if the temperature
 * exceeds the defined threshold for a specified duration. When OTP is triggered, it sets the
 * appropriate status flags and performs additional actions based on compile-time feature support:
 * - If BAT_OTP_PSTATE_SUPPORT is enabled, it may disable NV DBDC and/or adjust P-State.
 * - Otherwise, it increases the OTP threshold and initiates system protection mechanisms.
 * The function also supports optional UART debug messaging.
 *
 * @param Now_Step Current step or level in the OTP handling process.
 * @param Max_Step Maximum step or level allowed for OTP handling.
 */
void CheckBatOTPOn(UINT8 Now_Step,UINT8 Max_Step)
{
	if (u16BAT1_Temp >= u16BAT1_OTP)
	{
		if ((++u8BAT1_OTP_On_Time) >= T_BAT_OTP_LIMIT)
		{
			SET_MASK(u8BAT1_MISC3,bat1_otp);
			u8BAT1_OTP_On_Time = 0;
#if (BAT_OTP_PSTATE_SUPPORT)
			/* G3S power team requirement : When battery otp occur
			 * 1. disable NV DBDC
			  *2. down P-State
			 */
#if (nVidia_DBDC_SUPPORT)

			if (IS_MASK_CLEAR(u8NV_DB20_Status,NV_DBDC_Disable))
			{
				SET_MASK(u8NV_DB20_Status,NV_DBDC_Otp);
				SET_MASK(u8NV_DB20_Status,NV_DBDC_Disable);
				ECQEvent(Q_DBDC_Disable, SCIMODE_NORMAL);
			}
			else
#endif
			{
				if (Now_Step < Max_Step)
				{
					u8OTP_DPLX++;
				}
			}

#else
			/* change 0.5'C to 0.3'C */
			u16BAT1_OTP = u16BAT1_OTP + 3;
			u8Throttle_Cause = throttle_bat_otp_on;
			EnableDCAPUProcHot();
			EnableSysProtect();
#endif
#ifdef UART_DEBUG
			TxMsg_PS_Change(u8Throttle_Cause);
#endif
		}
	}
	else
	{
		u8BAT1_OTP_On_Time = 0;
	}
}

/**
 * @brief Checks and handles the battery Over-Temperature Protection (OTP) off condition.
 *
 * This function monitors the battery's OTP status and temperature. If the OTP condition is set
 * and the battery temperature falls below a defined threshold (T_SMB_54), it increments a timer.
 * When the timer exceeds a preset limit (T_BAT_OTP_LIMIT), it performs actions to release the OTP state,
 * such as clearing OTP flags, adjusting power states, and disabling protection mechanisms.
 * Additional actions may be taken depending on compile-time feature flags (e.g., BAT_OTP_PSTATE_SUPPORT,
 * nVidia_DBDC_SUPPORT, UART_DEBUG).
 *
 * - If BAT_OTP_PSTATE_SUPPORT is enabled, the function may adjust P-State and NV DBDC status.
 * - If not, it clears the OTP flag, updates throttle cause, and disables protection features.
 * - If UART_DEBUG is enabled, it sends a debug message about the power state change.
 *
 * The OTP off timer is reset if the temperature rises above the threshold.
 */
void CheckBatOTPOff(void)
{
	if (IS_MASK_SET(u8BAT1_MISC3,bat1_otp))
	{
		wTemp1 = T_SMB_54;

		if (u16BAT1_Temp <= wTemp1)
		{
			if ((++u8BAT1_OTP_Off_Time) >= T_BAT_OTP_LIMIT)
			{
#if (BAT_OTP_PSTATE_SUPPORT)

				/* G3S power team requirement : When battery otp release
				 * 1. up P-State
				  *2. enable NV DBDC
				 */
				if (u8OTP_DPLX == 0)
				{
#if (nVidia_DBDC_SUPPORT)

					if (IS_MASK_SET(u8NV_DB20_Status,NV_DBDC_Otp))
					{
						CLEAR_MASK(u8NV_DB20_Status,NV_DBDC_Otp);
					}

#endif
					CLEAR_MASK(u8BAT1_MISC3, bat1_otp);
				}
				else
				{
					u8OTP_DPLX--;
				}

				u8BAT1_OTP_Off_Time=0;
#else
				CLEAR_MASK(u8BAT1_MISC3,bat1_otp);
				u16BAT1_OTP = T_SMB_55;
				u8Throttle_Cause = throttle_bat_otp_off;
				DisableDCAPUProcHot();
				DisableSysProtect();
#endif
#ifdef UART_DEBUG
				TxMsg_PS_Change(u8Throttle_Cause);
#endif
			}
		}
		else
		{
			u8BAT1_OTP_Off_Time = 0;
		}
	}
}

/**
 * @brief Handles the discharge process for the battery Over-Temperature Protection (OTP).
 *
 * This function checks if the battery is valid and the power is on. If so, it performs OTP checks
 * (platform-dependent), and manages the S5 timer for battery over-temperature events. If the battery
 * temperature exceeds a defined threshold (T_SMB_594) for a specified duration (T_BAT_OTP_S5_LIMIT),
 * it triggers a system transition to S4/S5 state due to battery overheating. If the temperature is
 * below the threshold, it resets the S5 timer and clears the hot event flag.
 *
 * If the battery is not valid or the power is off, it clears the OTP flag and resets the OTP temperature.
 *
 * @note Platform-specific OTP checks are performed based on PLATFORM_ID.
 */
void DischargeBatOTP(void)		// NEED TO CHECK
{
	if (IS_MASK_SET(u8BAT1_MISC3,bat1_valid) && IS_MASK_SET(u8POWER_FLAG1,power_on))
	{
#if (PLATFORM_ID == AMD_PLATFORM)
		CheckBatOTPOn(u8OTP_DPLX,u8DPLX_MAX);
#else
		CheckBatOTPOn(u8DPLX,u8DPLX_MAX);
#endif
		CheckBatOTPOff();

		if (u16BAT1_Temp >= T_SMB_594)
		{
			if ((++u8BAT1_OTP_S5_Time) >= T_BAT_OTP_S5_LIMIT)
			{
				u8BAT1_OTP_S5_Time=0;
				SET_MASK(u8RTM_EVENT,bat_hot_to_s4);
				Oem_RequestTriggerS0S5(SC_BatteryOTP, TurnOffRVCC);
			}
		}
		else
		{
			u8BAT1_OTP_S5_Time=0;
			CLEAR_MASK(u8RTM_EVENT,bat_hot_to_s4);
		}
	}
	else
	{
		/* power off and battery not ready */
		CLEAR_MASK(u8BAT1_MISC3,bat1_otp);
		u16BAT1_OTP = T_SMB_55;
	}
}

/**
 * @brief Sets the battery low level thresholds.
 *
 * This function configures the battery capacity thresholds for different battery states:
 * - u8BAT_LOW_CAP: Set to HP_Low_battery_level (typically 8%), triggers blinking battery LED.
 * - u8BAT_BOOT_CAP: Set to HP_Reserve_battery_level (typically 6%), indicates reserve capacity where device cannot power on.
 * - u8BAT_S3WAKE_CAP: Set to HP_Critical_battery_level (typically 3%), used for S3 battery low wake events.
 *
 * Bat Low Level of Small Memory
 *
 * 4GB or less memory system:
 * Low Battery Level= AC & DC: 10%
 * Critical Battery Level = AC & DC: 5%
 *
 * More than 4GB memory system:
 * Low Battery Level= AC & DC: 12%
 * Critical Battery Level = AC & DC: 7%

 * These thresholds are used to manage battery status indications and system behavior based on battery level.
 */
void SetBatLowLevel(void)		// [CHECKED]
{
	/* 8% Blinking Bat LED */
	u8BAT_LOW_CAP = HP_Low_battery_level;
	/* 6% Reserve cap Can NOT power on level */
	u8BAT_BOOT_CAP = HP_Reserve_battery_level;
	/* 3% S3 Bat Low Wake */
	u8BAT_S3WAKE_CAP = HP_Critical_battery_level;
}

/**
 * @brief Resets the WMI charge control mode if it is not set to 0x80.
 *
 * This function checks the value of the global variable `u8WMI_CHARGE_MODE`.
 * If it is not equal to 0x80, the function sets it to 0x40, effectively resetting
 * the WMI charge control mode to its default or safe state.
 */
void ResetWMIChargeControl(void)
{
	if (u8WMI_CHARGE_MODE!=0x80)
	{
		u8WMI_CHARGE_MODE = 0x40;
	}
}

/**
 * @brief Controls the normal battery charging process based on system and battery status.
 *
 * This function determines the appropriate charging current and voltage for the battery,
 * taking into account various system states and protection mechanisms. It handles special
 * cases such as disabling charging in NVDC mode, limiting current during overcurrent protection (OCP),
 * and applying specific limits when the system is in S0 state and the battery's relative state of charge (RSOC) is low.
 * The function also ensures that the charging current does not exceed the maximum allowed value,
 * and applies minimum current constraints for certain charger ICs (e.g., BQ24800).
 * Finally, it sets the charging voltage based on the battery's charge voltage or a default value if not available.
 *
 * Conditional compilation is used to support different hardware configurations and features.
 */
void NormalChargeBattery(void)
{
	UINT16 wTemp = 0;
#if (SUPPORT_S0_0p7C_LIMIT)
	UINT16 wTemp_0p7C = 0;
#endif
	wTemp = CURR_CHG_128;

	if (IS_MASK_SET(u8Charger_Status, NVDC_Disable_Charger))
	{
		/* set charge currnt to 0 when NVDC mode need disable hybrid power!! */
		wTemp = 0;
	}
	else if (SystemIsS0 && (IS_MASK_SET(u8SYS_MISC2, cpu_prochot) || IS_MASK_SET(u8BAT1_CHARGE_STATUS, bat_recharge)))
	{
		/* set charge current to 128mA when OCP occurred. */
		wTemp = CURR_CHG_128;
	}
	else
	{
#if (SUPPORT_S0_0p7C_LIMIT)
		wTemp_0p7C = ((u16BAT1_DCAP * 7) / 10);
#ifdef SUPPORT_2S_0p7C_LIMIT

		if ((u8BAT1_RSOC <= 50) && (u8BAT1_Cell == 2))
#else
		if (SystemIsS0 && (u8BAT1_RSOC <= 50))
#endif
		{
			if (u16BAT1_CC < wTemp_0p7C)
			{
				wTemp = SBC_ChargeCurrent(u16BAT1_CC);
			}
			else
			{
				wTemp = SBC_ChargeCurrent(wTemp_0p7C);
			}
		}
		else
		{
			wTemp = SBC_ChargeCurrent(u16BAT1_CC);
		}

#else
		wTemp = SBC_ChargeCurrent(u16BAT1_CC);
#endif

		if (wTemp > CURR_MAXCHG)
		{
			/* Modify from 3600 mA to 3920 mA */
			wTemp = CURR_MAXCHG;
		}
	}

#ifdef BQ24800

	/* Since BQ24800 0x14 = 0x40 (64mA/10mOhm) is treat as 0 that 0x14 minimum value is 0x80 */
	if ((wTemp < CURR_MINCHG) && (wTemp != 0))
	{
		wTemp = CURR_MINCHG;
	}

#endif
	u16SBC_Chg_Curr_Last = wTemp;
	u16SBC_Charge_Current = wTemp;
#ifdef SUP_CV_NOT_ZERO

	if (u16BAT1_CV != 0)
	{
		u16SBC_Charge_Voltage = u16BAT1_CV;
	}
	else
	{
		u16SBC_Charge_Voltage = VOLT_WUCHG;
	}

#else
	u16SBC_Charge_Voltage = u16BAT1_CV;
#endif
	//	u16SBC_Input_Current = u16SBC_InCurr;
	EnableConfigSmartCharger();
}

/**
 * @brief Determines and sets the appropriate pre-charge current and voltage for the battery.
 *
 * This function calculates the pre-charge current (`u16SBC_Charge_Current`) and voltage (`u16SBC_Charge_Voltage`)
 * based on the current battery charge current (`u16BAT1_CC`), battery design capacity (`u16BAT1_DCAP`),
 * and other system states such as `SystemIsS0` and battery relative state of charge (`u8BAT1_RSOC`).
 * It applies different charging current limits depending on the battery's current and system configuration.
 * If the `SUPPORT_S0_0p7C_LIMIT` macro is enabled, additional limits are applied when the system is in S0 state
 * and the battery RSOC is less than or equal to 50%. The function also ensures that the charge current does not
 * exceed the maximum allowed (`CURR_MAXCHG`). For systems using the BQ24800 charger, a minimum charge current
 * threshold is enforced.
 *
 * After determining the appropriate values, the function enables the smart charger configuration.
 */
void PreChargeBattery(void)
{
	UINT16 wTemp = 0;
#if (SUPPORT_S0_0p7C_LIMIT)
	UINT16 wTemp_0p7C = 0;
#endif
	wTemp = CURR_PRECHG_128;

	if (u16BAT1_CC <= 150)
	{
		/* 0~150 mA -> Set 128 mA */
		wTemp = CURR_PRECHG_128;
	}
	else if (u16BAT1_CC < 256)
	{
		/* 151~255 mA -> Set 192 mA */
		wTemp = CURR_PRECHG_192;
	}
	else if (u16BAT1_CC < 300)
	{
		/* 256~299 mA -> Set 256 mA */
		wTemp = CURR_PRECHG;
	}
	else
	{
#if (SUPPORT_S0_0p7C_LIMIT)
		wTemp_0p7C = ((u16BAT1_DCAP * 7) / 10);
#ifdef SUPPORT_2S_0p7C_LIMIT

		if ((u8BAT1_RSOC <= 50) && (u8BAT1_Cell == 2))
#else
		if (SystemIsS0 && (u8BAT1_RSOC <= 50))
#endif
		{
			if (u16BAT1_CC < wTemp_0p7C)
			{
				wTemp = SBC_ChargeCurrent(u16BAT1_CC);
			}
			else
			{
				wTemp = SBC_ChargeCurrent(wTemp_0p7C);
			}
		}
		else
		{
			wTemp = SBC_ChargeCurrent(u16BAT1_CC);
		}

#else
		wTemp = SBC_ChargeCurrent(u16BAT1_CC);
#endif

		if (wTemp > CURR_MAXCHG)
		{
			/* Modify from 3600 mA to 3920 mA */
			wTemp = CURR_MAXCHG;
		}
	}

#ifdef BQ24800

	/* Since BQ24800 0x14 = 0x40 (64mA/10mOhm) is treat as 0 that 0x14 minimum value is 0x80 */
	if ((wTemp < CURR_MINCHG) && (wTemp != 0))
	{
		wTemp = CURR_MINCHG;
	}

#endif
	u16SBC_Charge_Current = wTemp;
	u16SBC_Charge_Voltage = u16BAT1_CV;
	//	u16SBC_Input_Current = u16SBC_InCurr;
	EnableConfigSmartCharger();
}

/**
 * @brief Clears the BAT1 failure counter.
 *
 * This function resets the BAT1 failure counter variable (u16BAT1_Fail_Count) to zero.
 * It is typically used to clear any recorded BAT1 failure events.
 */
void clear_bat1_fail_counter(void)
{
	u16BAT1_Fail_Count = 0x00;
}

/*
 * Report selector state.
 * SELECTOR_STATE:
 *  B[0] : First battery exist                    B[8] : First battery in discharging
 *  B[1] : Second battery exist                   B[9] : Second battery in discharging
 *  B[2] :                                        B[A] : (11XX) Charging battery
 *  B[3] :                                        B[B] : (00XX) stop charging battery
 *  B[4] : Charge first battery by host request   B[C] : First battery connected to SMBus
 *  B[5] : charge second battery by host request  B[D] : Second battery connected to SMBus
 *  B[6] : (11XX) AC adapter plugged in           B[E] :
 *  B[7] : (00XX) AC adapter remove               B[F] :
 */
#if 0
const sGetSelState code asGetSelState[]=
{
	//{BIT4,  &SELECTOR_STATE2,   abat_inUSE,         &ABAT_MISC      },
	//{BIT5,  &SELECTOR_STATE2,   bbat_inUSE,         &BBAT_MISC      },
	{BIT5,  &SELECTOR_STATE2,   bat_in,        	&u8BAT1_STATUS },
	{BIT0,  &SELECTOR_STATE2,   bat_discharging,    &u8BAT1_STATE     },
	{BIT1,  &SELECTOR_STATE2,   bbat_dischg,        &BBAT_STATUS    },

	{BIT4,  &SELECTOR_STATE1,   bat1_force_dischg,        &u8BAT1_MISC      },
	//{BIT5,  &SELECTOR_STATE1,   force_chgB,         &BBAT_MISC      },
	{BIT0,  &SELECTOR_STATE1,   bat_in,        	&u8BAT1_STATUS },
	{BIT1,  &SELECTOR_STATE1,   bbat_in,            &BBAT_STATUS    }
};

/**
 * @brief Updates the selector state variables based on specific conditions.
 *
 * This function iterates through the asGetSelState array and sets or clears
 * specific bits in selector state variables according to the conditions defined
 * in each entry. It also toggles bits in SELECTOR_STATE1 and SELECTOR_STATE2
 * based on battery charge status and adapter input flags.
 *
 */
void GetSelectorState(void)
{
	SELECTOR_STATE1=0x00;
	SELECTOR_STATE2=0x00;
	ITempB01 = 0x00;

	while (ITempB01<(sizeof(asGetSelState)/sizeof(sGetSelState)))
	{
		if (IS_MASK_SET(*asGetSelState[ITempB01].ConditionVar,asGetSelState[ITempB01].Conditionflag))
		{
			SET_MASK(*asGetSelState[ITempB01].Var,asGetSelState[ITempB01].flag);
		}
		else
		{
			CLEAR_MASK(*asGetSelState[ITempB01].Var,asGetSelState[ITempB01].flag);
		}

		ITempB01++;
	}

	if (IS_MASK_SET(u8BAT1_CHARGE_STATUS,bat_incharge))
	{
		SELECTOR_STATE2^=0x0F;
	}

	if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
	{
		SELECTOR_STATE1^=0xF0;
	}
}
#endif

/*
 * bit0 	: AC flag,
 * bit1 	: Bat flag,
 * bit2 	: charging,
 * bit3 	: Discharging
 * bit4 	: Bat warn,
 * bit5 	: Bat low,
 * bit6/7 	: reserved
 */
const sMBatState  asMBatState[]=
{
	{BIT0,  adapter_in,        		&u8POWER_FLAG1        	},
	{BIT1,  bat_in,          		&u8BAT1_STATUS     	},
	{BIT2,  bat_incharge,      		&u8BAT1_CHARGE_STATUS 	},
	{BIT3,  bat_discharging, 		&u8BAT1_STATE      	},
	{BIT5,  bat_low,         		&u8BAT1_STATUS     	},
};

/**
 * @brief Retrieves the ACPI status flags for Battery 1.
 *
 * This function iterates through the asMBatState array, checking each battery state condition.
 * If the condition specified by ConditionVar and Conditionflag is met, the corresponding flag
 * is set in the returned index variable. The result is a bitmask representing the ACPI status
 * flags for Battery 1.
 *
 * @return UINT8 Bitmask of ACPI status flags for Battery 1.
 */
UINT8 GetBat1AcpiStatus(void)
{
	UINT8 index;
	UINT8 counter;
	index = 0x00;
	counter = 0x00;

	while (counter<(sizeof(asMBatState)/sizeof(sMBatState)))
	{
		if (IS_MASK_SET(*asMBatState[counter].ConditionVar,asMBatState[counter].Conditionflag))
		{
			SET_MASK(index,asMBatState[counter].flag);
		}

		counter++;
	}

	return (index);
}

#if (BAT_LOW_SHUTDOWN_SUPPORT)
/**
 * @brief Checks battery status and initiates system shutdown if battery is critically low.
 *
 * This function is intended to be called when the system is in S0 (working) state.
 * It monitors the battery's remaining state of charge (RSOC) and capacity.
 * If the system is running on DC power (adapter not present), the battery RSOC is 0,
 * the remaining battery capacity is less than 20 (interpreted as <50mAh), and the battery is valid,
 * it increments a dead time counter. If this condition persists for more than 5 cycles,
 * it triggers a shutdown request to transition the system from S0 to S5 state to prevent
 * unexpected power loss. The dead time counter is reset if the shutdown condition is not met.
 *
 * @note This function should only be called in S0 state.
 */
void BatLowShutdown(void)		// [CHECKED]
{
	UINT8 checkshutdown;

	if (SystemIsS0)
	{
		/* S0 only */
		/* Pre-clear shutdown flag. */
		checkshutdown = 0x00;

		if ((u8BAT1_RSOC == 0x00) && IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin))
		{
			/* DC mode and RSOC ==0 */
			if ((u16BAT1_RmCap < 20) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
			{
				/* battery remaining capacity < 50mAh */
				checkshutdown = 0x01;
			}
		}

		if (checkshutdown == 0x01)
		{
			if (++u8BAT1_Dead_Time > 5)
			{
				Oem_RequestTriggerS0S5(SC_BatLow, TurnOffRVCC);
				u8BAT1_Dead_Time = 0x00;
			}
		}
		else
		{
			u8BAT1_Dead_Time = 0x00;
		}
	}
}
#endif /* (BAT_LOW_SHUTDOWN_SUPPORT) */

#if (EC_HP_WMI07_SUPPORT)
/**
 * @brief Resets the SMBInfoBuff buffer by setting all its elements to zero.
 *
 * This function iterates through the SMBInfoBuff array and assigns a value of 0
 * to each of its 96 elements, effectively clearing or resetting the buffer.
 *
 * @note Assumes that SMBInfoBuff is an array of at least 96 elements.
 */
void ResetSMBInfoBuff(void)
{
	UINT8 i;

	for (i=0; i<96; i++)
	{
		SMBInfoBuff[i] = 0;
	}
}

/**
 * @brief Resets the battery data buffer.
 *
 * This function sets all 32 bytes of the SMB_DATA buffer within the
 * uACPI_EC_SMBus structure to zero, effectively clearing any previously
 * stored battery data.
 */
void ResetBatDataBuff(void)
{
	UINT8 i;

	for (i=0; i<32; i++)
	{
		uACPI_EC_SMBus.SMB_DATA[i] = 0;
	}
}

/**
 * @brief Copies a segment of battery data from SMBInfoBuff to uACPI_EC_SMBus.SMB_DATA.
 *
 * This function copies a specified number of bytes (`size`) starting from a given
 * index (`start`) in the SMBInfoBuff array to the SMB_DATA array within the
 * uACPI_EC_SMBus structure. It is typically used to process and transfer battery
 * data for further handling.
 *
 * @param start The starting index in SMBInfoBuff from which to begin copying.
 * @param size The number of bytes to copy from SMBInfoBuff to SMB_DATA.
 */
void ProcBatData(UINT8 start,UINT8 size)
{
	UINT8 i;

	for (i=0; i<size; i++)
	{
		uACPI_EC_SMBus.SMB_DATA[i] = SMBInfoBuff[start+i];
	}
}

/**
 * @brief Processes battery information commands and updates SMBus data accordingly.
 *
 * This function handles various battery information commands specified by the `cmd` parameter.
 * Depending on the command, it writes the corresponding battery data to the SMBus data buffer,
 * or calls helper functions to process and copy battery data blocks. If the command is not supported,
 * it writes 0xFFFF to the SMBus data buffer.
 *
 * After processing, it clears the command flag to indicate data is ready for BIOS retrieval.
 *
 * Input:	cmd = WMI 0x07 get command
 * Output:	battery information
 *
 * @param cmd The battery information command to process. Supported commands include:
 *   - C_TEMP:      Battery temperature (2 bytes)
 *   - C_VOLT:      Battery voltage (2 bytes)
 *   - C_CURRENT:   Battery current (2 bytes)
 *   - C_AVG_I:     Average battery current (2 bytes)
 *   - C_MAX_ERR:   Maximum error (2 bytes)
 *   - C_RMCAP:     Remaining capacity (2 bytes)
 *   - C_FCCAP:     Full charge capacity (2 bytes)
 *   - C_CHG_I:     Charging current (2 bytes)
 *   - C_CHG_VOLT:  Charging voltage (2 bytes)
 *   - C_BATSTS:    Battery status (2 bytes)
 *   - C_CYCLE:     Cycle count (2 bytes)
 *   - C_DCAP:      Design capacity (2 bytes)
 *   - C_DVOLT:     Design voltage (2 bytes)
 *   - C_SPEC:      Battery specification (2 bytes)
 *   - C_DATE:      Manufacture date (2 bytes)
 *   - C_SNO:       Serial number (2 bytes)
 *   - C_MNAME:     Manufacturer name (18 bytes)
 *   - C_DNAME:     Device name (9 bytes)
 *   - C_DCHEM:     Device chemistry (4 bytes)
 *   - C_CELL4V:    Cell 4 voltage (2 bytes)
 *   - C_CELL3V:    Cell 3 voltage (2 bytes)
 *   - C_CELL2V:    Cell 2 voltage (2 bytes)
 *   - C_CELL1V:    Cell 1 voltage (2 bytes)
 *   - C_CT_LABEL:  Custom label (16 bytes)
 *   - default:     Unsupported command (returns 0xFFFF)
 *
 * @note This function assumes that the SMBus data buffer and battery data variables are properly initialized.
 */
void ProcBatInfo(UINT8 cmd)
{
	switch (cmd)
	{
	case C_TEMP:		/* 0x08 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_Temp;
		break;

	case C_VOLT:    	/* 0x09 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_Volt;
		break;

	case C_CURRENT: 	/* 0x0A 2bytes */
	case C_AVG_I:   	/* 0x0B 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_Rate;
		break;

	case C_MAX_ERR: 	/* 0x0C 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = *(UINT16 *)&BAT1_MAXERR;
		break;

	case C_RMCAP:   	/* 0x0F 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_RmCap;
		break;

	case C_FCCAP:   	/* 0x10 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_FCC;
		break;

	case C_CHG_I:   	/* 0x14 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_CC;
		break;

	case C_CHG_VOLT:	/* 0x15 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_CV;
		break;

	case C_BATSTS:      /* 0x16 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_Status;
		break;

	case C_CYCLE:       /* 0x17 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_CYCLE;
		break;

	case C_DCAP:        /* 0x18 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_DCAP;
		break;

	case C_DVOLT:       /* 0x19 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_DVOLT;
		break;

	case C_SPEC: 		/* 0x1A 2bytes */
		ProcBatData(8,2);
		break;

	case C_DATE:        /* 0x1B 2bytes */
		ProcBatData(6,2);
		break;

	case C_SNO:         /* 0x1C 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_SN;
		break;

	case C_MNAME:       /* 0x20 18bytes */
		ProcBatData(64,18);
		uACPI_EC_SMBus.SMB_BCNT = 18;
		break;

	case C_DNAME:       /* 0x21 9bytes */
		ProcBatData(32,9);
		uACPI_EC_SMBus.SMB_BCNT = 9;
		break;

	case C_DCHEM:       /* 0x22 4bytes */
		ProcBatData(10,4);
		uACPI_EC_SMBus.SMB_BCNT = 4;
		break;

	case C_CELL4V:      /* 0x3C 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16Cell4_Volt;
		break;

	case C_CELL3V:      /* 0x3D 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16Cell3_Volt;
		break;

	case C_CELL2V:      /* 0x3E 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16Cell2_Volt;
		break;

	case C_CELL1V:      /* 0x3F 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = U16Cell1_Volt;
		break;

	case C_CT_LABEL:    /* 0x70 16bytes */
		ProcBatData(48,16);
		uACPI_EC_SMBus.SMB_BCNT = 16;
		break;

	default:			/* Not support */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = 0xFFFF;
		break;
	}

	/* Data ready to use, and clear to inform bios to get information. */
	u8BAT1_INFO_CMD = 0;
}

/**
 * @brief Handles the retrieval and processing of Battery 1 information.
 *
 * This function resets the battery data buffer and then reads and processes
 * Battery 1 data using the specified command (u8BAT1_INFO_CMD).
 * It is typically used as a hook to update or refresh Battery 1 information.
 */
void Hook_AB_Bat1Information(void)
{
	/* reset buffer */
	ResetBatDataBuff();
	/* read bat data by u8BAT1_INFO_CMD */
	ProcBatInfo(u8BAT1_INFO_CMD);
}
#endif /* (EC_HP_WMI07_SUPPORT) */

/**
 * @brief Sets the battery charge current based on battery status.
 *
 * This function checks if the battery is present and valid. If the battery is not fully charged,
 * it sets the charge current to 128mA immediately by calling NormalChargeBattery().
 *
 * Conditions checked:
 * - Battery is present (u8BAT1_STATUS & bat_in)
 * - Battery is valid (u8BAT1_MISC3 & bat1_valid)
 * - Battery is not fully charged (u8BAT1_STA_L & sta_fully_charge is clear)
 */
void OCPSetChargeCurrent(void)
{
	if (IS_MASK_SET(u8BAT1_STATUS,bat_in) && IS_MASK_SET(u8BAT1_MISC3,bat1_valid))
	{
		if (IS_MASK_CLEAR(u8BAT1_STA_L,sta_fully_charge))
		{
			/* set charge current to 128mA immediatly. */
			NormalChargeBattery();
		}
	}
}

/**
 * @brief Increments the battery failure counter and triggers a battery failure event if the limit is reached.
 *
 * This function checks if the battery status does not indicate a ship mode error,
 * the battery data ready timer is zero, and the ship mode wait finish flag is zero.
 * If all these conditions are met, it increments the battery failure counter.
 * If the counter reaches or exceeds the defined failure limit (T_BAT_FAIL_LIMIT),
 * it calls SetBatteryFail() with the Bat_SMBUSError parameter to indicate a battery SMBus error.
 */
void SetBatFailCounter(void)
{
	if (IS_MASK_CLEAR(u8BAT1_STATUS,bat_shipmode_error) && (u8BAT1_Data_Ready_Time==0) && (u8BSHP_WaitFinish==0))
	{
		if (++u16BAT1_Fail_Count >= T_BAT_FAIL_LIMIT)
		{
			/* >= 600 times */
			SetBatteryFail(Bat_SMBUSError);
		}
	}
}

#if (Note_BIOS_Batlow)
/**
 * @brief Handles the battery low event.
 *
 * This function checks if the adapter is not connected (using the u8POWER_FLAG1 flag and adapter_in mask).
 * If the adapter is not present, it ensures that the low battery threshold (u8BAT1_ROSC_Low) is set.
 * If the current battery state of charge (u8BAT1_RSOC) falls below the threshold, it triggers a battery low event
 * by calling ECQEvent with Q_BATTERY_LOW and SCIMODE_NORMAL, and updates the threshold to the current state of charge.
 */
void BatteryLowEvent(void)
{
	if (IS_MASK_CLEAR(u8POWER_FLAG1,adapter_in)))
	{
		if (u8BAT1_ROSC_Low==0)
		{
			u8BAT1_ROSC_Low = u8BAT_LOW_CAP;
		}

		if (u8BAT1_RSOC < u8BAT1_ROSC_Low)
		{
			ECQEvent(Q_BATTERY_LOW, SCIMODE_NORMAL);
			u8BAT1_ROSC_Low = u8BAT1_RSOC;
		}
	}
}
#endif /*(Note_BIOS_Batlow)*/
#endif /*(BAT_CHARGER_SUPPORT)*/

/**
 * @brief Handles the Battery Trip Point (BTP) function.
 *
 * ACPI Battery Trip Point function
 * Windows Set Trip Point reference battery fully charge capacity and remaining
 * capacity. The Trip Point method need use remaining capacity in ACPI OS not
 * real remaining capacity of battery.
 *
 * This function monitors the battery charging state and the remaining battery capacity
 * to determine if a Battery Trip Point (BTP) event should be triggered.
 * - If the adapter is connected and the battery is charging:
 *   - Triggers a BTP event if the high byte of the remaining capacity equals the high byte
 *     of the trip point and the low byte exceeds the trip point low byte.
 *   - Also triggers if the high byte of the remaining capacity exceeds the trip point high byte.
 * - If the adapter is not connected or the battery is not charging:
 *   - Triggers a BTP event if the high byte of the remaining capacity equals the high byte
 *     of the trip point and the low byte is less than the trip point low byte.
 *   - Also triggers if the high byte of the remaining capacity is less than the trip point high byte.
 *
 * When the conditions are met, the function calls ECQEvent() with Q_BTP_EVENT and
 * SCIMODE_ACPI_SMBUS to signal the event.
 */
void BTP_Function(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in) && IS_MASK_SET(u8BAT1_STATE, bat_charging))
	{
		/* battery in charged */
		if (u8BAT1_RMCAP_H == u16BAT_TRIP_POINT_Hi)             //rm>btp
		{
			if (u8BAT1_RMCAP_L > u16BAT_TRIP_POINT_Lo)
			{
				ECQEvent(Q_BTP_EVENT, SCIMODE_ACPI_SMBUS);
			}
		}
		else if (u8BAT1_RMCAP_H > u16BAT_TRIP_POINT_Hi)
		{
			ECQEvent(Q_BTP_EVENT, SCIMODE_ACPI_SMBUS);
		}
		else
		{
		}
	}
	else
	{
		/* battery in discharged */
		if (u8BAT1_RMCAP_H == u16BAT_TRIP_POINT_Hi)             //rm>btp
		{
			if (u8BAT1_RMCAP_L < u16BAT_TRIP_POINT_Lo)
			{
				ECQEvent(Q_BTP_EVENT, SCIMODE_ACPI_SMBUS);
			}
		}
		else if (u8BAT1_RMCAP_H < u16BAT_TRIP_POINT_Hi)
		{
			ECQEvent(Q_BTP_EVENT, SCIMODE_ACPI_SMBUS);
		}
		else
		{
		}
	}
}

#ifdef HP_CONNECTEDSTANDBY
#if (BAT_CHARGER_SUPPORT)
const sbatFirstData  BAT1_InCsInfo[ ] =
{
	{C_RSOC,        &u8BAT1_RSOC_L    		},
	{C_CURRENT, 	&u8BAT1_RATE_L    		},
	{C_VOLT, 		&u8BAT1_VOLT_L    		},
	{C_BATSTS,   	&u8BAT1_STA_L     		},
	{C_RMCAP, 		&u8BAT1_RMCAP_L      	},
	{C_TEMP, 		&u8BAT1_TEMP_L    		},

};

/**
 * @brief Reads battery information in a sequence of steps and handles battery failure.
 *
 * This function checks if the battery is present and, if so, attempts to read a series of
 * battery information commands using SMBus. If a read operation fails repeatedly and exceeds
 * a predefined failure limit, it triggers a shutdown sequence to protect the system.
 *
 * Operation steps:
 * 1. Checks if the battery-in status bit is clear; if so, exits early.
 * 2. Iterates through a list of battery information commands (BAT1_InCsInfo).
 * 3. Attempts to read each command using the SMBus protocol.
 * 4. If a read fails, increments a failure counter. If the counter exceeds the failure limit,
 *    initiates a shutdown by resetting relevant flags and calling the shutdown trigger function.
 * 5. Advances to the next command step or resets the step counter if all commands are processed.
 *
 * @note This function should be called periodically to ensure battery status is monitored.
 */
void ReadBatInCs(void)
{
	if (IS_MASK_CLEAR(u8BAT1_STATUS, bat_in))
	{
		return;
	}

	if (u8CS_BAT1_Info_Step < (sizeof(BAT1_InCsInfo)/sizeof(sbatFirstData)))
	{
		if (!bRWSMBus(SmBat_Ch, SMbusRW, SmBat_Addr, BAT1_InCsInfo[u8CS_BAT1_Info_Step].Cmd, BAT1_InCsInfo[u8CS_BAT1_Info_Step].Var, SMBus_NoPEC))
		{
			if (++u16BAT1_Fail_Count>=T_BAT_FAIL_LIMIT)
			{
				//Shutdown
				u8HOST_CS_FLAG = 0;
				ExternalTimerIRQ = 0;
				Oem_DoTriggerS0S5(SC_CS_BatFail, TurnOffRVCC);
			}
		}
		else
		{
			if (BAT1_InCsInfo[u8CS_BAT1_Info_Step].Cmd == C_RMCAP)
			{
				if (IS_MASK_SET(u8BAT1_STA_L, sta_fully_charge))
				{
					u8BAT1_RMCAP_L = (UINT8)u16BAT1_FCC;
					u8BAT1_RMCAP_H = (UINT8)(u16BAT1_FCC >> 8);
				}
				else
				{
					u8BAT1_RMCAP_L = (UINT8)u16BAT1_RmCap;
					u8BAT1_RMCAP_H = (UINT8)(u16BAT1_RmCap >> 8);
				}
			}

			if (BAT1_InCsInfo[u8CS_BAT1_Info_Step].Cmd == C_RSOC)
			{
				u8BAT1_RSOC=u8BAT1_RSOC_L;
				u8BAT1_HP_RSOC_L=u8BAT1_RSOC_L;
			}
		}

		u8CS_BAT1_Info_Step++;
	}
	else
	{
		u8CS_BAT1_Info_Step = 0;
	}
}
#endif /*BAT_CHARGER_SUPPORT*/
#endif /*HP_CONNECTEDSTANDBY*/

#if (HP_BLT_SUPPORT)
/**
 * @brief Waits until the SMBus (battery bus) is free before proceeding.
 *
 * This function introduces a delay loop (approximately 300 microseconds)
 * and repeatedly checks the status of the SMBus using CheckSMBusFree().
 * The function will continue to delay and poll until the bus is no longer busy.
 *
 * The delay is implemented using nested loops and dummy writes to WNCKR
 * to achieve the required timing.
 *
 * @note The actual delay timing depends on the system clock and the implementation
 *       of the WNCKR register write.
 */
void CheckBatBusFree(void)
{
	UINT8 delay;

	/* Delay 300us */
	do
	{
		for (delay=0x00; delay<5; delay++)
		{
			/* Delay 15.26 us */
			WNCKR = 0x00;
			/* Delay 15.26 us */
			WNCKR = 0x00;
			/* Delay 15.26 us */
			WNCKR = 0x00;
			/* Delay 15.26 us */
			WNCKR = 0x00;
		}
	}
	while (CheckSMBusFree(SmBat_Ch)==SMBus_Busy);
}

/**
 * @brief Handles battery low temperature behavior.
 *
 * This function checks the status of the battery and performs I2C communication
 * to determine if the battery is in a low temperature state. If the battery is not present,
 * not valid, or in ship mode, it clears the low temperature flag and returns.
 * Otherwise, it communicates with the battery via I2C to read specific registers.
 * If the battery reports a low temperature condition, the corresponding flag is set
 * and the current battery temperature is stored. If not, the flag is cleared.
 *
 * The function ensures the I2C bus is free before performing read operations.
 * Error conditions during I2C communication are indicated by setting specific bits
 * in the buffer.
 *
 */
void BatLowTempBehavior(void)		// NEED TO CHECK
{
	UINT8 u8_i2c_rd_byte_count;
	UINT8 u8_i2c_wr_byte_count;

	if (IS_MASK_CLEAR(u8BAT1_STATUS,bat_in)
			|| IS_MASK_CLEAR(u8BAT1_MISC3, bat1_valid)
			|| IS_MASK_SET(u8BAT1_MISC3,bat1_shipmode))
	{
		CLEAR_MASK(u8BAT1_MISC3,bat1_low_temp);
		return;
	}

	PD_I2C_Write_Buffer[0] = 0x00;
	PD_I2C_Write_Buffer[1] = 0x56;
	PD_I2C_Write_Buffer[2] = 0x00;
	PD_I2C_Write_Buffer[7] = 0x00;
	u8_i2c_wr_byte_count = 3;
	u8_i2c_rd_byte_count = 0;

	if (!I2CCompatibleWrite2Read(SmBat_Ch, SmBat_Addr,
								 u8_i2c_wr_byte_count, &PD_I2C_Write_Buffer[0],
								 u8_i2c_rd_byte_count, &PD_I2C_Write_Buffer[8]))
	{
		PD_I2C_Write_Buffer[7] |= 0x0F;
	}

	/* make sure bus is free. */
	CheckBatBusFree();
	u8_i2c_wr_byte_count = 1;
	u8_i2c_rd_byte_count = 8;
	PD_I2C_Write_Buffer[0] = 0x44;

	if (!I2CCompatibleWrite2Read(SmBat_Ch, SmBat_Addr,
								 u8_i2c_wr_byte_count, &PD_I2C_Write_Buffer[0],
								 u8_i2c_rd_byte_count, &PD_I2C_Write_Buffer[8]))
	{
		PD_I2C_Write_Buffer[7] |= 0xF0;
	}

	if (PD_I2C_Write_Buffer[7] == 0)
	{
		if (PD_I2C_Write_Buffer[0x0D]&0x40)
		{
			SET_MASK(u8BAT1_MISC3,bat1_low_temp);
			u16LTB_Point = u16BAT1_Temp;
		}
		else
		{
			CLEAR_MASK(u8BAT1_MISC3,bat1_low_temp);
		}
	}
}

/**
 * @brief Handles battery alert messaging based on battery status and conditions.
 *
 * This function checks the current battery status, including capacity and temperature,
 * and sets or clears specific alert message flags accordingly. It also manages a flag
 * to notify the BIOS of battery changes, which the BIOS is expected to clear after reading.
 *
 * The function performs the following:
 * - Updates the battery alert message flag for BIOS read.
 * - Checks if the battery is present and valid.
 * - Determines if the battery capacity is low and/or if the battery temperature is low.
 * - Sets or clears alert message flags (`bat_msg_601`, `bat_msg_607`) based on battery capacity,
 *   temperature, and adapter status.
 * - Optionally sets a battery changed flag if the battery has changed and matches specific IDs
 *   (when `HP_25C1_BATTERY_CHANGED` is defined).
 * - Calls debug functions to log the alert message status.
 *
 */
void BatteryAlertMessage(void)
{
	UINT8 bBatCapLow, bBatLowTemp;
	/* Keep battery changed notice flag for BIOS read.
	 * Request BIOS to clear this flag after BIOS read */
	u8BAT1_ALERT_MSG &= bat1_msg_changed;

	if (IS_MASK_SET(u8BAT1_STATUS,bat_in) && IS_MASK_SET(u8BAT1_MISC3,bat1_valid))
	{
		if ((u16BAT1_DCAP >> 2) >= u16BAT1_FCC)
		{
			/* (Battery DC/4) >= Battery FCC */
			bBatCapLow = TRUE;
		}
		else
		{
			bBatCapLow = FALSE;
		}

		if (IS_MASK_SET(u8BAT1_MISC3,bat1_low_temp))
		{
			bBatLowTemp = TRUE;
		}
		else
		{
			bBatLowTemp = FALSE;
		}

		if (bBatCapLow == TRUE)
		{
			if (bBatLowTemp == TRUE)
			{
				if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin))
				{
					CLEAR_MASK(u8BAT1_ALERT_MSG,bat_msg_601);
					SET_MASK(u8BAT1_ALERT_MSG,bat_msg_607);
				}
				else
				{
					CLEAR_MASK(u8BAT1_ALERT_MSG,bat_msg_601);
					CLEAR_MASK(u8BAT1_ALERT_MSG,bat_msg_607);
				}
			}
			else
			{
				SET_MASK(u8BAT1_ALERT_MSG,bat_msg_601);
				CLEAR_MASK(u8BAT1_ALERT_MSG,bat_msg_607);
			}
		}
		else
		{
			CLEAR_MASK(u8BAT1_ALERT_MSG,bat_msg_601);
			CLEAR_MASK(u8BAT1_ALERT_MSG,bat_msg_607);
		}

#ifdef HP_25C1_BATTERY_CHANGED

		if (CheckBatteryChanged()
				&& ((u8BAT1_CHD_ID0 == 'Q')
					&& (u8BAT1_CHD_ID1 == 'C')
					&& (u8BAT1_CHD_ID2 == 'I')))
		{
			SET_MASK(u8BAT1_ALERT_MSG,bat1_msg_changed);
		}

#endif
	}
	else
	{
		CLEAR_MASK(u8BAT1_ALERT_MSG,bat_msg_601);
		CLEAR_MASK(u8BAT1_ALERT_MSG,bat_msg_607);
	}

	BAT_RamDebug(0x7B);
	BAT_RamDebug(u8BAT1_ALERT_MSG);
}
#endif

/**
 * @brief Clears and resets system current and power measurement buffers and related variables.
 *
 * This function initializes the averaging buffers for system current (u8SYSI_Avg_Buf) and
 * system power (u16SYSW_Avg_Buf) by setting all their elements to zero. It also resets
 * associated indices, average values, throttle timing variables, and OCP (Over Current Protection)
 * peak time to zero. Additionally, it clears the 'sys_i_ok' flag in the system flag register.
 *
 * Typical usage is to call this function when a fresh measurement cycle is required or after
 * a system reset to ensure all related variables and buffers are in a known state.
 */
void ClearSystemIBuffer(void)
{
	int i;

	for (i = 0; i < 16; i++)
	{
		u16SYSW_Avg_Buf[i] = 0x00;
		u8SYSI_Avg_Buf[i] = 0x00;
	}

	u8SYSW_Index = 0;
	u16SYSI_Average = 0;
	u16SYSW_Average = 0;
	u8Throttle_On_Time = 0;
	u16Throttle_Off_Time = 0;
	u8OCP_Peak_Time = 0;
	//	CLEAR_MASK(u8SYSTEM_STATUS, SysTurboOff);
	CLEAR_MASK(u8SYSTEM_FLAG1,sys_i_ok);
}

/**
 * @brief Clears the status and steps related to Ship and Storage mode failures.
 *
 * This function resets all relevant variables associated with the Ship and Storage mode process,
 * including LED mode, step counters, and timers. It is typically called to clear any failure
 * statuses and prepare the system for a fresh Ship/Storage mode operation.
 *
 * Variables reset:
 * - u8SHIP_LED_Mode: Ship LED display mode.
 * - u8BAT1_SHIP_MODE_STEP: Step counter for Ship mode sequence.
 * - u8BAT1_STORAGE_MODE_STEP: Step counter for Storage mode sequence.
 * - u16SHIP_T5min_Time: 5-minute timer for Ship mode.
 * - u8SHIP_T12HR_Time: 12-hour timer for Ship mode.
 * - u16SHIP_LED_Behavior: LED behavior status.
 */
void ClearShipStorageModeFailStatus(void)		// [CHECKED]
{
	u8SHIP_LED_Mode = 0;
	u8BAT1_SHIP_MODE_STEP = 0;
	u8BAT1_STORAGE_MODE_STEP = 0;
	u16SHIP_T5min_Time = 0;
	u8SHIP_T12HR_Time = 0;
	u16SHIP_LED_Behavior = 0;
}

#ifdef HP_BAT_SHIP_MODE
/**
 * @brief Manages the battery ship mode entry process based on various system and battery conditions.
 *
 * This function checks multiple conditions to determine whether the system should enter battery ship mode.
 * Ship mode is typically used to reduce battery drain when the device is powered off or in a low-power state.
 *
 * The function handles the following scenarios:
 *
 * 1. **Manufacturing Command Trigger (Condition-1):**
 *    - If a manufacturing command is received (indicated by `u8BAT1_SHIP_MODE_STEP` not being `Bat_Ship_mode_Stop`),
 *      and the battery is valid, the system is not connected to AC power, and the system is in S4, S5, or DS5 state,
 *      and the battery current is zero or negative, and PD service is done,
 *      then the function initiates the ship mode process.
 *    - For specific platforms (e.g., `HP_BAT_SHIP_MODE_23C1`), additional checks on battery RSOC and storage mode are performed.
 *    - If conditions are not met, the function may set an LED indicator and update status flags.
 *
 * 2. **Critical Battery Level Trigger (Condition-2):**
 *    - If the battery RSOC drops below a critical threshold (`u8BAT_S3WAKE_CAP-1`), the system is not on AC power,
 *      the battery is valid, and the system is in S4, S5, or DS5, the function starts a timer.
 *    - After a short delay (to allow EC to enter deep sleep), ship mode is triggered and a flag is set to indicate
 *      that LED blinking is not required.
 *
 * 3. **Critical Battery Level in S3/S0 State (Condition-3):**
 *    - If the battery RSOC is below the critical threshold and the system is not on AC power,
 *      the function monitors the system state:
 *      - In S0: Tracks time spent in S0 with low battery and sets flags if the condition persists.
 *      - In S3: Tracks time spent in S3 with low battery, sets flags, and may trigger a wake event (e.g., via ACPI SCI).
 *      - In S4/S5/DS5: Resets timers.
 *
 * @note This function relies on several global variables and macros for system state, battery status, and platform-specific behavior.
 * @note Some platform-specific features (e.g., `WIN11_24H2_WAKE_EVENT`) may trigger additional actions such as ACPI events.
 */
void BatShipModeManager(void)
{
	/*
	 * Condition-1: MFG get command then enter ship mode.
	 */
	if (u8BAT1_SHIP_MODE_STEP != Bat_Ship_mode_Stop)  // 0x361
	{
		//if (bRWSMBus(SmBat_Ch, SMbusRW, SmBat_Addr, C_BATSTS, &u8BAT1_STA_L, 0))
		//{
		//	//            display_char(u8BAT1_STA_L);
		//}
		if (bRWSMBus(SmBat_Ch, SMbusRW, SmBat_Addr, C_CURRENT, (UINT8 *)&u16BAT1_Rate, 0))
		{
			;
		}

		if (IS_MASK_SET(u8BAT1_MISC3,bat1_valid))
		{
			if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin))
					&& (!Read_ACIN())
					&& (SystemIsS4 || SystemIsS5 || SystemIsDS5)
					//&& IS_MASK_SET(u8BAT1_STA_L,sta_discharging)
					&& ((u16BAT1_Rate == 0) || (u16BAT1_Rate & 0x8000))
					&& (u8PD_SrvDone_Time == 0))
			{
#if (HP_BAT_SHIP_MODE_23C1)

				if ((u8BAT1_SHIP_MODE_STEP == Bat_Ship_mode_Start_SCU)
						|| (u8BAT1_SHIP_MODE_STEP == Bat_Ship_mode_Start))
				{
#if (HP_BAT_SHIP_MODE_25C2)

					if (1)
#else
					if (((u8BAT1_RSOC >= 40) && (u8BAT1_RSOC <= 86))
							|| (IS_MASK_SET(u8STORAGE_MISC, ModeByBatLow)))
#endif
					{
						if (u8BAT1_SHIP_MODE_STEP == Bat_Ship_mode_Start_SCU)
						{
							u8BAT1_SHIP_MODE_STEP = Bat_Ship_mode_Start;
						}

						u8SHIP_LED_Mode = 0;
						BatShipModeMethod();
					}
					else
					{
						if (u8SHIP_LED_Mode == 0)
						{
							u8SHIP_LED_Mode = 1;
							u16SHIP_LED_Behavior = 0x8000;
							u8SHIP_Index = 0;
						}

						SET_MASK(u8SMBus1_Flag4, u8BAT1_RSOC);
					}
				}

#else
				BatShipModeMethod();
#endif	/* (HP_BAT_SHIP_MODE_23C1) */
			}
		}
	}

#if (HP_BAT_CRITICAL_MODE == ENTER_BAT_SHIP_MODE)

	/*
	 * Condition-2: When battery RSOC lower than critical level, then need
	 * enter ship mode.
	 */
	if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin)
			&& IS_MASK_SET(u8BAT1_MISC3,bat1_valid)
			&& (u8BAT1_SHIP_MODE_STEP == Bat_Ship_mode_Stop)
			&& (SystemIsS4 || SystemIsS5 || SystemIsDS5)
			&& (u8BAT1_RSOC <= (u8BAT_S3WAKE_CAP-1)))
	{
		if (u8BSHP_Start_Time < 0x10)
		{
			u8BSHP_Start_Time ++;
		}

		if (u8BSHP_Start_Time > 2)
		{
			/*
			 * just check 2 second, becasue EC enter deep sleep within 3 seconds.
			 */
			u8BAT1_SHIP_MODE_STEP = Bat_Ship_mode_Start;
			/* set flag, did not need blink LED. */
			SET_MASK(u8STORAGE_MISC,ModeByBatLow);
		}
	}
	else
	{
		u8BSHP_Start_Time = 0;
	}

	/*
	 * Condition-3: When battery RSOC lower than critical level, but system had
	 * enter S3 mode, EC need trigger _HOT event.
	 */
	if ((u8BAT1_SHIP_MODE_STEP == Bat_Ship_mode_Stop)
			&& (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin))
			&& IS_MASK_SET(u8BAT1_MISC3,bat1_valid)
			&& (u8BAT1_RSOC <= u8BAT_S3WAKE_CAP))
	{
		if (SystemIsS0)
		{
			u8BSHP_WakeS3_Time=0;
			u8SHIP_EnterS3_Time++;
			CLEAR_MASK(u8STORAGE_MISC,ModeByBatS3Enter);

			if (u8SHIP_EnterS3_Time >= 30) 		/* 1s*30 = 30sec. */
			{
				SET_MASK(u8STORAGE_MISC,ModeByBatS0);
				SET_MASK(u8PLATFORM_MISC,critical_action_in_s3);
			}
		}
		else if (SystemIsS3)
		{
			u8SHIP_EnterS3_Time=0;
			u8BSHP_WakeS3_Time++;
			SET_MASK(u8STORAGE_MISC,ModeByBatS3Enter);

			if (u8BSHP_WakeS3_Time >= 30) 		/* 1s*30 = 30sec */
			{
				SET_MASK(u8STORAGE_MISC,ModeByBatS3);
				/* send a power button to wake up system */
#ifdef WIN11_24H2_WAKE_EVENT
				/*
				 * AMD suggestion Q-event to notify system when battery low
				 * event in M.S
				 */
				ACPI_Gen_Int(QEVENT_SCI);
				SET_MASK(u8SYS_WAKE_SOURCE, bat_wake);
				WakeUpReasonFIFO(u8SYS_WAKE_SOURCE);
				//PulseSBPowerButton(T_MS_WAKE);
#endif
			}
		}
		else if (SystemIsS4 || SystemIsS5 || SystemIsDS5)
		{
			u8SHIP_EnterS3_Time = 0;
			u8BSHP_WakeS3_Time = 0;
		}
	}

#endif	/* (HP_BAT_CRITICAL_MODE == ENTER_BAT_SHIP_MODE) */
}

/**
 * @brief Handles the transition of the battery system into "Ship Mode".
 *
 * This function manages the process of entering ship mode, which is a low-power state
 * intended for battery storage and shipping. It performs the following actions:
 * - Turns off all LEDs and disables interrupts.
 * - Disables external watchdog timer and S5_ON if supported.
 * - Handles hardware reset for power switch if supported.
 * - Logs the reason for entering ship mode (re-entry, factory command, or battery low).
 * - Manages LED indication for ship/storage mode.
 * - Monitors AC adapter and power button status with debounce logic.
 * - If both AC adapter is plugged in and power button is pressed, logs the event and triggers an external watchdog reset.
 * - Loops indefinitely, checking for exit conditions and updating ship mode steps as needed.
 *
 * @note This function does not return; it enters an infinite loop until a reset condition is met.
 * @see TurnOffAllLED, DisableAllInterrupt, DisableExternalWDT, DisableS5_ON, SetBatShipModeStep,
 *      ProcessShipStorageModeLED, OEM_BatteryStorgeModeLogUpdate, Read_ACIN, Read_NBSW, DelayXms
 */
void BatShipModeMethod(void)
{
	UINT8 ada_in = 0;
	UINT8 pwr_btn_press = 0;
	u8SHIP_AC_DEBOUNCE = 0;
	u8SHIP_PSW_DEBOUNCE = 0;

	if (u8SHIP_LED_Mode == 1)
	{
		return;
	}

	TurnOffAllLED();
	DisableAllInterrupt();
#if (EC_EXTWD_SUPPORT)
	DisableExternalWDT();
#endif
	DisableS5_ON();
#ifdef PWRSW_8S_HWRST_SUPPORT
	/* reset PWSW1EN2 */
	SET_MASK(GCR9, BIT2);
#endif
#if (EC_ROM_LOG_SUPPORT)
	/* Show AC LED indicate */
	u8SHIP_LED_Mode=0;
	u8SHIP_Index = 1;
	u16SHIP_LED_Behavior=0x0800;

	if (u8STORAGE_ReEnter)
	{
		/* Save enter ship mode event!! */
		OEM_BatteryStorgeModeLogUpdate(0, ShipModeEnterFromReEnter);
	}
	else if (u8BAT1_RSOC >= u8BAT_S3WAKE_CAP)
	{
		/* Save enter ship mode event!! */
		OEM_BatteryStorgeModeLogUpdate(0, ShipModeEnterFromFACmd);
	}
	else
	{
		/* Save enter ship mode event!! */
		OEM_BatteryStorgeModeLogUpdate(0, ShipModeEnterFromBatLow);
	}

#endif

	while (1)
	{
		if ((u8STORAGE_ReEnter == 0)
				&& (IS_MASK_CLEAR(u8STORAGE_MISC,ModeByBatLow)))
		{
			/* Check if enter ship mode event is NOT re-entery!! */
			ProcessShipStorageModeLED();
		}

		if ((u16SHIP_T5min_Time >=30) /* 3 Sec */
				|| (u8STORAGE_ReEnter == 1)
				|| (IS_MASK_SET(u8STORAGE_MISC,ModeByBatLow))
		   )
		{
			SetBatShipModeStep(u8BAT1_SHIP_MODE_STEP,&u8BAT1_SHIP_MODE_STEP);
		}

		if (Read_ACIN())
		{
			/* Check Ac Adapter in */
			u8SHIP_AC_DEBOUNCE++;

			if (u8SHIP_AC_DEBOUNCE > T_AC_SHIP_IN)
			{
				ada_in = 1;
			}
		}
		else
		{
			u8SHIP_AC_DEBOUNCE = 0;
		}

		if (Read_NBSW())
		{
			/* Check power button pressed */
			u8SHIP_PSW_DEBOUNCE++;

			if (u8SHIP_PSW_DEBOUNCE > T_PWR_SW_SHIP_IN)
			{
				pwr_btn_press = 1;
			}
		}
		else
		{
			u8SHIP_PSW_DEBOUNCE = 0;
		}

		if (ada_in&&pwr_btn_press)
		{
			BRAM[63]=0x55;
#if (EC_ROM_LOG_SUPPORT)
			OEM_BatteryStorgeModeLogUpdate(0, StorgeStopFromPwrBtn);
#endif
			ExternalWDTNow();
		}

		DelayXms(100);
	}
}

/**
 * @brief Handles the process of entering battery ship mode through a multi-step state machine.
 *
 * This function manages the sequence of operations required to safely transition the battery
 * into ship mode. The process is divided into several steps, each represented by a command
 * (`cmd`) and tracked by the `bat_ship_mode_step` variable. The function performs actions
 * such as stopping battery charging, sending the ship mode command, waiting for the battery
 * to enter ship mode, and verifying the result.
 *
 * @param cmd The current step/command in the ship mode process. Possible values:
 *            - Bat_Ship_mode_Start: Initiate ship mode sequence.
 *            - Bat_Ship_mode_StopCharge: Stop charging or polling before entering ship mode.
 *            - Bat_Ship_mode_SendCmd: Send the ship mode command to the battery.
 *            - Bat_Ship_mode_Delay: Wait for the battery to process the ship mode command.
 *            - Bat_Ship_mode_Check_NACK: Check for SMBus NACK to confirm ship mode entry.
 *            - Bat_Ship_mode_Success: Ship mode entered successfully.
 *            - Bat_Ship_mode_Fail: Ship mode entry failed.
 *            - Bat_Ship_mode_Stop: End of the process.
 * @param bat_ship_mode_step Pointer to the variable tracking the current step in the process.
 *                           This will be updated by the function to indicate the next step.
 *
 * @warning This function is hardware-dependent and assumes the presence of specific global
 *          variables, macros, and SMBus communication routines.
 */
void SetBatShipModeStep(UINT8 cmd, UINT8 * bat_ship_mode_step)
{
	UINT16 temp_w;

	switch (cmd)
	{
	case  Bat_Ship_mode_Start:

		/*
		 * battery ship mode : start command (0x01)
		 */
		if (IS_MASK_SET(u8BAT1_STATUS,bat_in))
		{
			SET_MASK(u8BAT1_MISC3,bat1_shipmode);

			/* disable EC deep sleep */
			if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
			{
				TurnOffChgBAT1();
				u8BSHP_WaitStopChg_Time = 50; 	/* 5 sec */
				u8BSHP_StopChg_Time = 3;  		/* 3 times */
				*bat_ship_mode_step = Bat_Ship_mode_StopCharge;
			}
			else
			{
				u8BSHP_WaitStopChg_Time = 50; 	/* 5 sec */
				*bat_ship_mode_step = Bat_Ship_mode_StopCharge;
			}
		}
		else
		{
			*bat_ship_mode_step = Bat_Ship_mode_Fail;
		}

		break;

	case  Bat_Ship_mode_StopCharge:

		/*
		 * battery ship mode : stop charge (0x02)
		 * stop charging in AC adapter / stop bat polling in bat mode
		 */
		if (u8BSHP_WaitStopChg_Time)
		{
			u8BSHP_WaitStopChg_Time--;

			if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
			{
				if (bRWSMBus(SmBat_Ch, SMbusRW, SmBat_Addr, C_CURRENT, (UINT8 *)&u16BAT1_Rate, 0))
				{
					if (u16BAT1_Rate == 0 || (u16BAT1_Rate & 0x8000))
					{
						if (u8BSHP_StopChg_Time)
						{
							u8BSHP_StopChg_Time--;
						}
						else
						{
							*bat_ship_mode_step = Bat_Ship_mode_SendCmd;
						}
					}
				}
			}
			else
			{
				if ((u8SMBus1_Flag2==0) && (u8SMBus1_Flag3==0) && (u8SMBus1_Flag4==0))
				{
					*bat_ship_mode_step = Bat_Ship_mode_SendCmd;
				}
			}
		}
		else
		{
			*bat_ship_mode_step = Bat_Ship_mode_Fail;
		}

		break;

	case Bat_Ship_mode_SendCmd :
#if (EC_ROM_LOG_SUPPORT)
		/* Save enter ship mode event!! */
		OEM_BatteryStorgeModeLogUpdate(0, ShipModeEnterFromHotkey);
#endif
		/*
		 * battery ship mode : ship command (0x03)
		 * send ship command to battery enter ship mode
		 */
		temp_w = Bat_Ship_mode_data;

		if (bRWSMBus(SmBat_Ch, SMbusWW, SmBat_Addr, BattCmdShipMode, (UINT8 *)&temp_w, 0))
		{
			if (bRWSMBus(SmBat_Ch, SMbusWW, SmBat_Addr, BattCmdShipMode, (UINT8 *)&temp_w, 0))
			{
				u8BSHP_Wait_Time = 20;	/* 2 sec */
				ShipMode_On();
				*bat_ship_mode_step = Bat_Ship_mode_Delay;
			}
		}

		break;

	case  Bat_Ship_mode_Delay:

		/*
		 * battery ship mode : ship mode (0x04)
		 * wait battery enter ship mode
		 */
		if (u8BSHP_Wait_Time)
		{
			u8BSHP_Wait_Time--;
		}
		else
		{
			u16BSHP_Complete_Time = 300; // 30sec
			u8SHIP_Nack_Time = 0;
			*bat_ship_mode_step = Bat_Ship_mode_Check_NACK;
		}

		break;

	case  Bat_Ship_mode_Check_NACK:

		/*
		 * battery ship mode : ship mode (0x05)
		 * check battery nack
		 */
		if (u16BSHP_Complete_Time)
		{
			u16BSHP_Complete_Time--;

			if (!bRWSMBus(SmBat_Ch, SMbusRW, SmBat_Addr, C_CURRENT, (UINT8 *)&u16BAT1_Rate, 0))
			{
				/* check smbus NACK */
				u8SHIP_Nack_Time++;

				if (u8SHIP_Nack_Time>3)
				{
					*bat_ship_mode_step = Bat_Ship_mode_Success;
				}
			}
		}
		else
		{
			ReadBatteryInformation();
			*bat_ship_mode_step = Bat_Ship_mode_Fail;
		}

		break;

	case  Bat_Ship_mode_Success:
		/*
		 * battery ship mode : ship mode success (0x10)
		 * battery enter ship mode success
		 */
		CLEAR_MASK(u8BAT1_MISC3,bat1_shipmode);
		ShipMode_Off();
		break;

	case  Bat_Ship_mode_Fail:       /* 0x11 */
		/*
		 * battery ship mode : ship mode fail (0x11)
		 * battery enter ship mode fail
		 */
		CLEAR_MASK(u8BAT1_MISC3,bat1_shipmode);
		ShipMode_Off();
		*bat_ship_mode_step = Bat_Ship_mode_Stop;
		/* show error AC LED indicate!! */
		u8SHIP_LED_Mode = 1;
		u8SHIP_Index = 0;
		u16SHIP_LED_Behavior = 0x8000;
		BRAM[55] = 0x55;
		break;

	case  Bat_Ship_mode_Stop:
		break;

	default:
		ShipMode_Off();
		break;
	}
}

/**
 * @brief Handles the hotkey-triggered battery ship mode operation.
 *
 * This function checks if the hotkey for entering battery ship mode is pressed.
 * If the hotkey is not pressed, the function returns immediately.
 * If the hotkey is pressed, it proceeds to set the battery ship mode step
 * using the provided command.
 *
 * @param cmd The command value to set the battery ship mode step.
 */
void HotkeyBatShipMode(UINT8 cmd)		// NEED TO CHECK
{
	if (IS_MASK_CLEAR(u8BAT1_STATUS,bat_hotkey_shipmode))
	{
		/* no hotkey pressed */
		return;
	}

	SetBatShipModeStep(cmd, &u8SHP_Control_Hotkey);
}
#endif	/* HP_BAT_SHIP_MODE */


// Hook at 1 sec
#ifdef HP_BAT_STORAGE_MODE
/**
 * @brief Manages the battery storage mode transitions based on various system and battery conditions.
 *
 * This function checks several conditions to determine whether the system should enter battery storage mode.
 * The conditions include:
 *
 * 1. **MFG Command Triggered Storage Mode:**
 *    If the battery storage mode step is not stopped, and certain SMBus and battery status flags are set,
 *    the system may enter storage mode via `BatStorageModeMethod()`.
 *
 * 2. **Critical RSOC Level Triggered Storage Mode:**
 *    (Enabled if `HP_BAT_CRITICAL_MODE == ENTER_BAT_STORAGE_MODE`)
 *    If the battery's RSOC (Relative State of Charge) falls below a critical threshold while on DC power
 *    and in a low-power state (S4/S5/DS5), the system will initiate storage mode after a short delay.
 *    Also manages wake and enter times for S3/S0 states and may trigger a _HOT event or system wake-up if needed.
 *
 * 3. **Lid Close Triggered Auto Storage Mode:**
 *    (Enabled if `HP_LID_BAT_STORAGE_MODE` is defined)
 *    If the system is in S4/S5/DS5, the lid is closed, and other wake sources are disabled, the system will
 *    enter storage mode after a specified period, provided the battery RSOC is above the critical threshold.
 *
 * The function uses various state and flag variables to track progress and ensure that storage mode is only
 * entered under the correct circumstances. It also manages timers and flags for debounce and event signaling.
 *
 */
void BatStorageModeManager(void)		// NEED TO CHECK
{
	/*
	 * Condition-1: MFG get command then enter storage mode.
	 */
	if (u8BAT1_STORAGE_MODE_STEP != Bat_Storage_mode_Stop)  // 0x34C
	{
		//if (bRWSMBus(SmBat_Ch, SMbusRW, SmBat_Addr, C_BATSTS, &u8BAT1_STA_L, 0))
		//{
		//	//            display_char(u8BAT1_STA_L);
		//}
		if (bRWSMBus(SmBat_Ch, SMbusRW, SmBat_Addr, C_CURRENT, (UINT8 *)&u16BAT1_Rate, 0))
		{
			;
		}

		if (IS_MASK_SET(u8BAT1_MISC3,bat1_valid))
		{
			if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin)) && (!Read_ACIN())
					&& (SystemIsS4 || SystemIsS5 || SystemIsDS5)
					//&& IS_MASK_SET(u8BAT1_STA_L,sta_discharging)
					&& ((u16BAT1_Rate == 0) || (u16BAT1_Rate & 0x8000))
					&& (u8PD_SrvDone_Time == 0))
			{
				BatStorageModeMethod();
			}
		}
	}

#if (HP_BAT_CRITICAL_MODE == ENTER_BAT_STORAGE_MODE)

	/*
	 * Condition-2: When battery RSOC lower than critical level, then need enter
	 * storage mode.
	 */
	if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin)
			&& IS_MASK_SET(u8BAT1_MISC3,bat1_valid)
			&& (u8BAT1_STORAGE_MODE_STEP == Bat_Storage_mode_Stop)
			&& (SystemIsS4 || SystemIsS5 || SystemIsDS5)
			&& (u8BAT1_RSOC <= (u8BAT_S3WAKE_CAP-1)))
	{
		if (u8STORAGE_Start_Time < 0x10)
		{
			u8STORAGE_Start_Time ++;
		}

		if (u8STORAGE_Start_Time > 2)
		{
			/* just check 2 second, becasue EC enter deep sleep within 3 seconds. */
			u8BAT1_STORAGE_MODE_STEP = Bat_Storage_mode_Start;
			/* set flag, did not need blink LED. */
			SET_MASK(u8STORAGE_MISC,ModeByBatLow);
		}
	}
	else
	{
		u8STORAGE_Start_Time = 0;
	}

	/*
	 * Condition-3: When battery RSOC lower than critical level, but system had
	 * enter S3 mode, EC need trigger _HOT event.
	 */
	if ((u8BAT1_STORAGE_MODE_STEP == Bat_Storage_mode_Stop)
			&& (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin))
			&& IS_MASK_SET(u8BAT1_MISC3,bat1_valid)
			&& (u8BAT1_RSOC <= u8BAT_S3WAKE_CAP))
	{
		if (SystemIsS0)
		{
			u8STORAGE_WakeS3_Time = 0;
			u8STORAGE_EnterS3_Time++;
			CLEAR_MASK(u8STORAGE_MISC,ModeByBatS3Enter);

			if (u8STORAGE_EnterS3_Time >= 30) 	/* 1s*30 = 30sec. */
			{
				SET_MASK(u8STORAGE_MISC,ModeByBatS0);
				SET_MASK(u8PLATFORM_MISC,critical_action_in_s3);
			}
		}
		else if (SystemIsS3)
		{
			u8STORAGE_EnterS3_Time = 0;
			u8STORAGE_WakeS3_Time++;
			SET_MASK(u8STORAGE_MISC,ModeByBatS3Enter);

			if (u8STORAGE_WakeS3_Time >= 30) 	/* 1s*30 = 30sec */
			{
				SET_MASK(u8STORAGE_MISC,ModeByBatS3);
#ifdef WIN11_24H2_WAKE_EVENT
				/*
				 * AMD suggestion Q-event to notify system when battery low
				 * event in M.S
				 */
				ACPI_Gen_Int(QEVENT_SCI);
				SET_MASK(u8SYS_WAKE_SOURCE, bat_wake);
				WakeUpReasonFIFO(u8SYS_WAKE_SOURCE);
				/* send a power button to wake up system */
				//PulseSBPowerButton(T_MS_WAKE);
#endif
			}
		}
		else if (SystemIsS4 || SystemIsS5 || SystemIsDS5)
		{
			u8STORAGE_EnterS3_Time = 0;
			u8STORAGE_WakeS3_Time = 0;
		}
	}

#endif
#if (HP_LID_BAT_STORAGE_MODE)

	/*
	 * Condition-3: "Auto_storage_mode" When system is in S4/S5 and lid is close after 10's, then enter storage mode
	 */
	if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin))				/* System is DC mode */
			&& IS_MASK_SET(u8BAT1_MISC3,bat1_valid)					/* Battery is valid */
			&& IS_MASK_CLEAR(u8EC_PSW,ec_lan_wake)
			&& IS_MASK_CLEAR(u8EC_PSW,ec_rtc_wake)
			&& IS_MASK_CLEAR(u8EC_PSW,ec_bt_wake)
			&& IS_MASK_CLEAR(u8EC_PSW,ec_intel_debug)	/* RTC or others wake up event are disable */
			&& IS_MASK_CLEAR(u8SYS_MISC5,acin_auto_poweron)			/* Auto power on when adapter detected function is disable */
			&& IS_MASK_SET(u8SYS_MISC4,sku_6u)					/* Only for 6U SKU */
			&& (u8BAT1_SHIP_MODE_STEP == Bat_Ship_mode_Stop)
			&& (u8BAT1_STORAGE_MODE_STEP == Bat_Storage_mode_Stop)
			&& (SystemIsS4 || SystemIsS5 || SystemIsDS5)		/* System is S5 */
			&& (u8BAT1_RSOC >= u8BAT_S3WAKE_CAP)		/* Battery RSOC >= Battery critical level */
			&& IS_MASK_SET(u8EVENT_STATUS,evt_lid))					/* Lid is close */
	{
		if (u8STORAGE_Start_Time < AutoStorageMode_Cnt)
		{
			u8STORAGE_Start_Time++;
		}

		u8STORAGE_Start_Time += u8AutoStorage_Wake;

		if (u8STORAGE_Start_Time >= AutoStorageMode_Cnt)
		{
			if (!Read_LID())
			{
				return;
			}
			else
			{
				u8BAT1_STORAGE_MODE_STEP = Bat_Storage_mode_Start_LID;
			}
		}
	}
	else
	{
		u8STORAGE_Start_Time = 0;
		u8AutoStorage_Wake = 0;
	}

#endif	/* (HP_LID_BAT_STORAGE_MODE) */
}

/**
 * @brief Handles the battery storage mode process, including LED indication, logging,
 *        and entering storage/ship mode based on battery state and external events.
 *
 * This function manages the transitions and behaviors required to safely enter and maintain
 * battery storage mode (or ship mode) for the system. It checks battery RSOC (Relative State of Charge),
 * handles different entry points (factory, SCU, lid, or low battery), updates LED indicators,
 * logs events, and disables interrupts and watchdogs as needed.
 *
 * The function enters an infinite loop to monitor for events that should interrupt storage mode,
 * such as AC adapter insertion, power button press, or Type-C PD (Power Delivery) events.
 * If such an event is detected, the external watchdog is triggered to reset the system.
 *
 * Key behaviors:
 * - Checks battery RSOC to determine if storage mode can be entered.
 * - Updates LED indicators and logs the entry/exit reasons.
 * - Disables all interrupts and external watchdogs for safe mode entry.
 * - Waits for a defined period or specific conditions before sending the storage mode command to the battery.
 * - Continuously monitors for AC, power button, or PD events to potentially exit storage mode.
 *
 * @note This function does not return; it contains an infinite loop for monitoring exit conditions.
 * @note Conditional compilation is used for different hardware configurations and features.
 */
void BatStorageModeMethod(void)
{
	UINT8 ada_in = 0;
	UINT8 pwr_btn_press = 0;
	UINT8 PD_in = 0;

	if (u8BAT1_STORAGE_MODE_STEP == Bat_Storage_mode_Start_SCU)
	{
#if (HP_BAT_SHIP_MODE_25C2)

		if (1)
#else
		if ((u8BAT1_RSOC >= 40) && (u8BAT1_RSOC <= 86))
#endif
		{
			u8SHIP_LED_Mode =0;
			u8SHIP_Index = 1;
			u16SHIP_LED_Behavior = 0x0800;
#if (EC_ROM_LOG_SUPPORT)

			if (u8STORAGE_ReEnter)
			{
				OEM_BatteryStorgeModeLogUpdate(0, StorgeEnterFromReEnter);
			}
			else
			{
				OEM_BatteryStorgeModeLogUpdate(0, StorgeEnterFromHotkey);
			}

#endif
		}
		else
		{
			if (u8SHIP_LED_Mode==0)
			{
				u16SHIP_LED_Behavior = 0x8000;
			}

			if (u8SHIP_LED_Mode != 1)
			{
				u8SHIP_LED_Mode = 1;
				BRAM[55] = 0x55;
#if (EC_ROM_LOG_SUPPORT)
				OEM_BatteryStorgeModeLogUpdate(0, StorgeExitFromRSOC);
#endif
			}

			return;
		}
	}
	else if (u8BAT1_STORAGE_MODE_STEP == Bat_Storage_mode_Start)
	{
#if (HP_BAT_SHIP_MODE_25C2)

		if (1)
#else
#if (HP_BAT_CRITICAL_MODE == ENTER_BAT_SHIP_MODE)
		if ((u8BAT1_RSOC >= 40) && (u8BAT1_RSOC <= 86))
#elif (HP_BAT_CRITICAL_MODE == ENTER_BAT_STORAGE_MODE)
		if (((u8BAT1_RSOC >= 40) && (u8BAT1_RSOC <= 86))
				|| IS_MASK_SET(u8STORAGE_MISC, ModeByBatLow))
#endif
#endif
		{
			u8SHIP_LED_Mode =0;
			u8SHIP_Index = 1;
			u16SHIP_LED_Behavior = 0x0800;
#if (EC_ROM_LOG_SUPPORT)

			if (u8STORAGE_ReEnter)
			{
				OEM_BatteryStorgeModeLogUpdate(0, StorgeEnterFromReEnter);
			}
			else if (u8BAT1_RSOC >= u8BAT_S3WAKE_CAP)
			{
				OEM_BatteryStorgeModeLogUpdate(0, StorgeEnterFromFACmd);
			}
			else
			{
				OEM_BatteryStorgeModeLogUpdate(0, StorgeEnterFromBatLow);
			}

#endif
		}
		else
		{
			if (u8SHIP_LED_Mode==0)
			{
				u16SHIP_LED_Behavior = 0x8000;
			}

			if (u8SHIP_LED_Mode != 1)
			{
				u8SHIP_LED_Mode = 1;
				BRAM[55] = 0x55;
#if (EC_ROM_LOG_SUPPORT)
				OEM_BatteryStorgeModeLogUpdate(0, StorgeExitFromRSOC);
#endif
			}

			return;
		}
	}

#if (HP_LID_BAT_STORAGE_MODE)
	else if (u8BAT1_STORAGE_MODE_STEP == Bat_Storage_mode_Start_LID)
	{
		u8SHIP_LED_Mode =0;
		u8SHIP_Index = 1;
		u16SHIP_LED_Behavior = 0x0800;
#if (EC_ROM_LOG_SUPPORT)
		OEM_BatteryStorgeModeLogUpdate(0, StorgeEnterFromLid);
#endif
	}

#endif
	u8SHIP_AC_DEBOUNCE = 0;
	u8SHIP_PSW_DEBOUNCE = 0;
	PD_IRQ_DEBOUNCE = 0;
	TurnOffAllLED();
	DisableAllInterrupt();
#if (EC_EXTWD_SUPPORT)
	DisableExternalWDT();
#endif

	while (1)
	{
		switch (u8BAT1_STORAGE_MODE_STEP)
		{
		case  Bat_Storage_mode_Start:         /* 0x01 */
		case  Bat_Storage_mode_Start_SCU:     /* 0x02 */
#if (HP_LID_BAT_STORAGE_MODE)
		case  Bat_Storage_mode_Start_LID:     /* 0x04 */
#endif
			/*
			 * Check if factory / SCU command then need wait 30 counter
			 * - if battery low
			 * - if EC need re-enter again
			 */
#if (HP_BAT_CRITICAL_MODE == ENTER_BAT_SHIP_MODE)
			if ((u16SHIP_T5min_Time >= 30) || (u8STORAGE_ReEnter == 1))
#elif (HP_BAT_CRITICAL_MODE == ENTER_BAT_STORAGE_MODE)
			if ((u16SHIP_T5min_Time >= 30) || (IS_MASK_SET(u8STORAGE_MISC,ModeByBatLow))
					|| (u8STORAGE_ReEnter == 1))
#endif
			{
				ECWTemp0 = Bat_Storage_mode_data;

				if (bRWSMBus(SmBat_Ch, SMbusWW, SmBat_Addr, BattCmdStorageMode, (UINT8 *)&ECWTemp0, 0))
				{
					u8BAT1_STORAGE_MODE_STEP = Bat_Storage_mode_WaitOff;
				}
				else
				{
					u8SHIP_LED_Mode =1;
					BRAM[55]=0x55;
				}
			}

			break;

		case  Bat_Storage_mode_WaitOff:       /* 0x03 */
			Set_EC_SMBUS0(Set_SMBUS2OUTPUT_LOW);
			break;

		default:
			break;
		}

#if (HP_BAT_CRITICAL_MODE == ENTER_BAT_SHIP_MODE)

		if (u8STORAGE_ReEnter == 0)
#elif (HP_BAT_CRITICAL_MODE == ENTER_BAT_STORAGE_MODE)
		if ((u8STORAGE_ReEnter == 0) && (IS_MASK_CLEAR(u8STORAGE_MISC,ModeByBatLow)))
#endif
		{
			/* Check if enter ship mode event is NOT re-entery!! */
			ProcessShipStorageModeLED();
		}

		/* Check power button pressed */
		if (Read_NBSW())
		{
			u8SHIP_PSW_DEBOUNCE++;

			if (u8SHIP_PSW_DEBOUNCE > T_PD_IN)
			{
				pwr_btn_press = 1;
			}
		}
		else
		{
			u8SHIP_PSW_DEBOUNCE = 0;
		}

		if (Read_ACIN())
		{
			/* Check Ac in */
			u8SHIP_AC_DEBOUNCE++;

			if (u8SHIP_AC_DEBOUNCE > T_AC_STORAGE_IN)
			{
				ada_in = 1;
			}
		}
		else
		{
			u8SHIP_AC_DEBOUNCE = 0;
		}

#if (TYPEC_PD_SUPPORT)

		if (IS_PD1_IRQ_ASSERT())
		{
			/* Check PD in */
			PD_IRQ_DEBOUNCE++;

			if (PD_IRQ_DEBOUNCE > T_PWR_SW_STORAGE_IN)
			{
				PD_in = 1;
			}
		}
		else
		{
			PD_IRQ_DEBOUNCE = 0;
		}

#endif

		if (ada_in|pwr_btn_press|PD_in)
		{
			ExternalWDTNow();
		}

		DelayXms(100);
	}
}

/**
 * @brief Exit battery storage mode when AC power is detected
 *
 * This function handles the exit sequence from battery storage mode when AC input is detected.
 * It performs two main operations:
 *
 * 1. If EC_ROM_LOG_SUPPORT is enabled and the system is in S4, S5, or DS5 state:
 *    - Retrieves the resume reason from the battery ROM log
 *    - Extracts storage mode entry and exit status from the log data
 *    - Verifies if the mode was entered via FAT command, re-entry, or hotkey
 *    - Confirms exit was triggered by lid event or unknown cause
 *    - Updates the battery storage mode log if conditions are met
 *
 * 2. If ship mode LED is active:
 *    - Disables the ship mode LED indicator
 *    - Sets battery storage mode to stopped state
 *
 * @return void
 */
void ExitBatStorageModeOnACin(void)
{
#if (EC_ROM_LOG_SUPPORT)

	if (SystemIsS4 || SystemIsS5 || SystemIsDS5)
	{
		u8Check_Resume_Ren1 = EC_BatRomLog[1];
		ECBTemp2 = EC_BatRomLog[u8Check_Resume_Ren1 + 1];
		ECBTemp3 = (ECBTemp2 & 0xF0) >> 4;
		ECBTemp4 = (ECBTemp2 & 0x0F);

		if (((ECBTemp3==StorgeEnterFromFACmd)
				|| (ECBTemp3==StorgeEnterFromReEnter)
				|| (ECBTemp3==StorgeEnterFromHotkey))
				&& ((ECBTemp4 == StorgeExitFromLid)
					|| (ECBTemp4 == StorgeExitFromUnknow)))
		{
			OEM_BatteryStorgeModeLogUpdate(0, StorgeStopFromACIn);
		}
	}

#endif

	if (u8SHIP_LED_Mode)
	{
		u8SHIP_LED_Mode = 0;
		u8BAT1_STORAGE_MODE_STEP = Bat_Storage_mode_Stop;
	}
}

/**
 * @brief Checks conditions to determine if the battery storage mode should trigger a sleep state transition.
 *
 * This function evaluates several system and battery states to decide if the system is allowed
 * to enter or remain in a sleep state related to battery storage mode. It checks for:
 * 1. Adapter presence, storage mode step progress, and current system power states (S4, S5, or Deep S5).
 * 2. Specific storage mode flags triggered from S3 entry, S0, or S3 states.
 * 3. The state of the resume condition flag (`u8Check_Resume_Ren3`).
 *
 * @return UINT8 Returns 0x00 if any of the storage mode sleep conditions are met; otherwise returns 0x01.
 */
UINT8 CheckBatStorageModeEnterSleep(void)
{
	UINT8 result = 0;

	if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in)
			&& (u8BAT1_STORAGE_MODE_STEP != 0x00)
			&& (SystemIsS4 || SystemIsS5 || SystemIsDS5))
	{
		result = 0x01;
	}

	if (IS_MASK_SET(u8STORAGE_MISC, ModeByBatS3Enter)
			|| IS_MASK_SET(u8STORAGE_MISC, ModeByBatS0)
			|| IS_MASK_SET(u8STORAGE_MISC, ModeByBatS3))
	{
		result = 0x01;
	}

	if (u8Check_Resume_Ren3 != 0)
	{
		result = 0x01;
	}

	return result;
}

/**
 * @brief Handles logic for re-entering battery storage mode after a lid close event.
 *
 * This function checks if the system is in a low-power state (S4, S5, or DS5) and
 * examines the EC ROM log to determine if the battery storage mode was previously
 * exited due to the lid being opened. If the exit reason matches specific criteria
 * (storage entered via FA command, Re-Enter, or Hotkey) and the current storage
 * mode step allows it, it sets a resume flag (`u8Check_Resume_Ren3`) to
 * potentially re-trigger storage mode.
 *
 * @note This function is only active when EC_ROM_LOG_SUPPORT is enabled.
 */
void EnterBatStorageModeFromLidClose(void)
{
#if (EC_ROM_LOG_SUPPORT)

	if (SystemIsS4 || SystemIsS5 || SystemIsDS5)
	{
		u8Check_Resume_Ren1 = EC_BatRomLog[1];
		ECBTemp2 = EC_BatRomLog[u8Check_Resume_Ren1+1];
		ECBTemp3 = (ECBTemp2&0xF0) >> 4;
		ECBTemp4 = (ECBTemp2&0x0F);

		if (((ECBTemp3==StorgeEnterFromFACmd)
				|| (ECBTemp3==StorgeEnterFromReEnter)
				|| (ECBTemp3==StorgeEnterFromHotkey))
				&& (ECBTemp4 ==StorgeExitFromLid))
		{
			if (u8BAT1_STORAGE_MODE_STEP == Bat_Storage_mode_Stop)
			{
				u8Check_Resume_Ren3 = 100;
			}
		}
	}

#endif
}


#endif	/* (HP_BAT_STORAGE_MODE) */

/*-----------------------------------------------------------------------------
 * End of OEM_BATTERY.C */
