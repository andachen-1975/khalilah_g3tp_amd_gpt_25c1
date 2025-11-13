/*
 * TITLE: OEM_CHARGER.C - Battery charger control routine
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
#define DEBUG_CHARGER           FALSE


/*
 * Depends on parameter definition
 */
#if (DEBUG_CHARGER)
	#define BATCHG_RamDebug(x)     	RamDebug(x)
#else
	#define BATCHG_RamDebug(x)     	{}
#endif

/**
 * @brief Controls the wakeup sequence for the charger.
 *
 * This function increments the SBC re-write timer counter. When the counter
 * reaches or exceeds the predefined threshold (SCStep_ReEnableCounter),
 * it triggers the wake-up process for charging the battery by calling
 * WakeUpChargeBattery(). The timebase is 1 sec
 *
 * @note The function assumes that u8SBC_ReWrTimer and SCStep_ReEnableCounter
 *       are properly defined and accessible in the current context.
 */
void SetWakeupChargerControl(void)		// [CHECKED]
{
	u8SBC_ReWrTimer++;

	if (u8SBC_ReWrTimer >= SCStep_ReEnableCounter)
	{
		WakeUpChargeBattery();
	}
}

/**
 * @brief Checks if the wakeup charge timeout has been exceeded.
 *
 * This function compares the current charge time (`u16Charge_Time`) with the predefined
 * wake charge timeout (`WakeChargeTimeout`). If the charge time exceeds the timeout,
 * it sets the battery failure state to `Bat_WakeChargeTimeout`. Otherwise, it increments
 * the charge time counter.
 *
 * normally, charge to battery gasage wakeup when power source plug
 *
 * @note This function should be called periodically to monitor the charging process.
 */
void CheckWakeupChargeTimeout(void)		// [CHECKED]
{
	if (u16Charge_Time > WakeChargeTimeout)
	{
		SetBatteryFail(Bat_WakeChargeTimeout);
	}
	else
	{
		u16Charge_Time++;
	}
}

/*
 * The function of waking up charge
 */
/**
 * @brief Sets the appropriate charge voltage and current for waking up and charging the battery,
 *        based on the number of battery cells detected.
 *
 * This function determines the correct charge voltage for the battery by checking the number of cells
 * (u8BAT1_Cell). It supports configurations for 2S, 3S, and 4S batteries, with conditional compilation
 * for 2S battery support (SUP_2S_Battery). The charge current is set to a predefined value, and for
 * BQ24800 charger ICs, ensures the current does not fall below a minimum threshold. Finally, it enables
 * the smart charger configuration.
 *
 */
void WakeUpChargeBattery(void)		// [CHECKED]
{
	if (u8BAT1_Cell == 4)
	{
		u16SBC_Charge_Voltage = VOLT_WUCHG_4S;
	}

#ifndef SUP_2S_Battery
	else
	{
		u16SBC_Charge_Voltage = VOLT_WUCHG_3S;
	}

#else
	else if (u8BAT1_Cell == 3)
	{
		u16SBC_Charge_Voltage = VOLT_WUCHG_3S;
	}
	else
	{
		u16SBC_Charge_Voltage = VOLT_WUCHG_2S;
	}

#endif // (SUP_2S_Battery)
	u16SBC_Charge_Current = CURR_WUCHG;
#ifdef BQ24800

	/* Since BQ24800 0x14 = 0x40 (64mA/10mOhm) is treat as 0 that 0x14 minimum value is 0x80 */
	if ((u16SBC_Charge_Current < CURR_MINCHG) && (u16SBC_Charge_Current != 0))
	{
		u16SBC_Charge_Current = CURR_MINCHG;
	}

#endif
	//	u16SBC_Input_Current = u16SBC_InCurr;
	EnableConfigSmartCharger();
}

/**
 * @brief Reads the current charging current value for battery 1.
 *
 * This function assigns the value of the battery 1 charge current control register (u16BAT1_CC)
 * to the variable that holds the current charging current (u16BAT1_Chg_Current).
 * It is used to update the charging current measurement for battery 1.
 */
void ReadChargeCurrent(void)		// [CHECKED]
{
	u16BAT1_Chg_Current = u16BAT1_CC;
}

/**
 * @brief Sets the Over Voltage Protection (OVP) threshold based on the battery design voltage.
 *
 * This function updates the OVP value to support battery CSP (Cell Sense Protection) functionality.
 * The OVP threshold is selected according to the detected battery configuration:
 * - For 4-cell batteries (design voltage > BAT_4CELL_VOLT), sets OVP to 18V (4.5V per cell).
 * - For 3-cell batteries (design voltage between 10,000mV and BAT_4CELL_VOLT), sets OVP to 13.5V (4.5V per cell).
 * - For 2-cell batteries (design voltage < 10,000mV), sets OVP to 9V (4.5V per cell).
 *
 * The function updates the global variable u16BAT1_OVP accordingly.
 */
void SetChargeOVP(void)				// [CHECKED]
{
	/*
	 * Update OVP to support battery CSP function
	 */
	if (u16BAT1_DVOLT > BAT_4CELL_VOLT)
	{
		/*
		 * design voltage > 14000mV for 4S battery
		 * 18V pre-cell 4.5V for 4 cells
		 */
		u16BAT1_OVP = OverVoltProtection_4S_18000;
	}
	else if (u16BAT1_DVOLT > 10000)
	{
		/*
		 * design voltage 10000mV ~ 14000mV for 3S battery
		 * 13.5V pre-cell 4.5V for 3 cells
		 */
		u16BAT1_OVP = OverVoltProtection_3S_13500;
	}
	else
	{
		/*
		 * design voltage < 10000mV  for 2S battery
		 * 9V pre-cell 4.5V for 2 cells
		 */
		u16BAT1_OVP = OverVoltProtection_2S_9000;
	}
}

/**
 * @brief Checks conditions to enter the pre-charge state for the battery.
 *
 * This function evaluates several battery status and temperature conditions to determine
 * the appropriate charging state transition:
 * - If the battery is detected as destroyed (`bat_destroy` flag set in `u8BAT1_STATUS`),
 *   it sets the charger flow state to `PrepareCharge`.
 * - If the battery charge current (`u16BAT1_CC`) is zero, it clears the charging state,
 *   and transitions to charge termination.
 * - If the battery temperature (`u16BAT1_Temp`) is within the safe pre-charge range
 *   (`T_SMB_0` < Temp < `T_SMB_45`), it resets OVP/UVP/Full timers, enters pre-charge
 *   state, and initiates pre-charging.
 * - Otherwise, it disables the charger.
 */
void CheckEnterPreCharge(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8BAT1_STATUS, bat_destroy))
	{
		SetChargerFlowState(PrepareCharge);
	}
	else if (u16BAT1_CC == 0)
	{
		CLEAR_MASK(u8BAT1_STATE, bat_charging);
		Transfer2TerminateChrg();
	}
	else if ((u16BAT1_Temp < T_SMB_45)&&(u16BAT1_Temp > T_SMB_0))
	{
		u8BAT1_OVP_Time = 0;
		u8BAT1_UVP_Time = 0;
		u8BAT1_Full_Time = 0;
		/* Enter pre-charging state */
		SetChargerFlowState(PreCharge);
		PreChargeBattery();
	}
	else
	{
		DisableCharger();
	}
}

/**
 * @brief Checks if the battery is fully charged and manages the full charge counter.
 *
 * This function verifies whether the battery is valid and fully charged by checking specific status flags.
 * If both conditions are met, it increments the full charge counter (`u8BAT1_Full_Time`). Once the counter reaches
 * the defined threshold (`BattFullTime`), it triggers the transition to terminate charging by calling
 * `Transfer2TerminateChrg()`. If the battery is not valid or not fully charged, the counter is reset to zero.
 *
 */
void CheckBatteryFull(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8BAT1_MISC3, bat1_valid) && IS_MASK_SET(u8BAT1_STA_L, sta_fully_charge))
	{
		/* increase counter */
		u8BAT1_Full_Time++;

		if (u8BAT1_Full_Time >= BattFullTime)
		{
			/* battery real fully */
			Transfer2TerminateChrg();
		}
	}
	else
	{
		u8BAT1_Full_Time = 0;
	}
}

/**
 * @brief Reloads the learning settings for the smart charger.
 *
 * This function increments the SBC (Smart Battery Charger) rewrite timer counter.
 * When the counter reaches or exceeds the predefined threshold (SCStep_ReEnableCounter),
 * it re-enables the smart charger configuration by calling EnableConfigSmartCharger().
 *
 * @note This function is marked as [CHECKED].
 */
void ReloadLearnSetting(void)		// [CHECKED]
{
	u8SBC_ReWrTimer++;

	if (u8SBC_ReWrTimer >= SCStep_ReEnableCounter)
	{
		EnableConfigSmartCharger();
	}
}

/**
 * @brief Controls the pre-charge process for the battery.
 *
 * This function increments the re-write timer counter (`u8SBC_ReWrTimer`).
 * When the counter reaches or exceeds the predefined threshold (`SCStep_ReEnableCounter`),
 * it calls the `PreChargeBattery()` function to initiate the pre-charging of the battery.
 *
 */
void SetPreChargeControl(void)		// [CHECKED]
{
	u8SBC_ReWrTimer++;

	if (u8SBC_ReWrTimer >= SCStep_ReEnableCounter)
	{
		PreChargeBattery();
	}
}

/**
 * @brief Checks if the pre-charge phase has exceeded its timeout limit.
 *
 * This function compares the current charge time (`u16Charge_Time`) with the predefined
 * pre-charge timeout value (`PreChargeTimeout`). If the charge time exceeds the timeout,
 * it sets the battery failure status to indicate a pre-charge timeout using `SetBatteryFail(Bat_PreChargeTimeout)`.
 * Otherwise, it increments the charge time counter.
 *
 * @note This function should be called periodically during the pre-charge phase.
 */
void CheckPreChargeTimeout(void)		// [CHECKED]
{
	if (u16Charge_Time > PreChargeTimeout)
	{
		SetBatteryFail(Bat_PreChargeTimeout);
	}
	else
	{
		u16Charge_Time++;
	}
}

/**
 * @brief Checks the battery voltage during pre-charge phase and handles over-voltage protection (OVP).
 *
 * This function monitors the battery voltage (`u16BAT1_Volt`) and performs the following actions:
 * - If the battery voltage exceeds or equals the over-voltage protection threshold (`u16BAT1_OVP`),
 *   an over-voltage timer (`u8BAT1_OVP_Time`) is incremented. If this timer reaches the preset limit
 *   (`T_PRECHG_OVP_LIMIT`), the battery pre-charge OVP failure is set by calling `SetBatteryFail(Bat_PreChargeOVP)`.
 * - If the battery voltage is below the OVP threshold, the OVP timer is reset.
 *   - If the voltage is above the pre-charge threshold (`u16PreCharge_Threshold`), the charge current
 *     is sufficiently high (`u16BAT1_CC > 0x200`), and charging has continued for at least 3 units
 *     (`u16Charge_Time >= 3`), the charging mode is switched to fast charge by calling `Transfer2FastCharge()`.
 *   - If the battery rate is zero (`u16BAT1_Rate == 0`) and charge time equals 30 units (`u16Charge_Time == 30`),
 *     the SBC rewrite timer (`u8SBC_ReWrTimer`) is updated to re-enable after a calculated delay.
 *
 * Note: This function is called to ensure safe handling of the battery during the pre-charge operation,
 * including transition to fast charge and protection from over-voltage conditions.
 */
void CheckPreChgVolt(void)		// [CHECKED]
{
	/* */
	if (u16BAT1_Volt >= u16BAT1_OVP)
	{
		u8BAT1_OVP_Time++;

		if (u8BAT1_OVP_Time >= T_PRECHG_OVP_LIMIT)
		{
			u8BAT1_OVP_Time = 0;
			SetBatteryFail(Bat_PreChargeOVP);
		}
	}
	else
	{
		u8BAT1_OVP_Time = 0;

		if ((u16BAT1_Volt > u16PreCharge_Threshold) && (u16BAT1_CC > 0x200) && (u16Charge_Time >= 3))
		{
			/*
			 * 1. PreChargeThreshold < bat voltage < OverVoltProtection_4S
			 * 2. charge current > 512
			 */
			Transfer2FastCharge();
		}
		else if ((u16BAT1_Rate == 0)  && (u16Charge_Time == 30))
		{
			/*
			 * To make sure charge currnet return to 256 mA after 30 sec
			 */
			u8SBC_ReWrTimer = (SCStep_ReEnableCounter - 30);
		}
	}
}

/**
 * @brief Controls the fast charging process for the battery.
 *
 * This function manages the fast charge control logic based on the current
 * battery charging current (`u16BAT1_CC`), the last set charging current
 * (`u16SBC_Chg_Curr_Last`), and various system and battery status flags.
 *
 * - If the battery charging current is not zero, it checks if the charging current
 *   has changed, and if certain system and battery conditions are met.
 * - If so, it calls `NormalChargeBattery()` to update the charging process.
 * - If the conditions are not met, it increments a timer (`u8SBC_ReWrTimer`).
 * - When the timer exceeds a threshold (`SCStep_ReEnableCounter`), it calls
 *   `NormalChargeBattery()` again to re-enable normal charging.
 *
 * Preconditions:
 * - Assumes that all referenced variables and macros are properly defined and updated elsewhere.
 *
 * No return value.
 */
void SetFastChargeControl(void)		// [CHECKED]
{
	if (u16BAT1_CC != 0)
	{
		if ((u16SBC_Chg_Curr_Last != u16BAT1_CC)
				&& IS_MASK_CLEAR(u8SYS_MISC2, cpu_prochot)
				&& IS_MASK_CLEAR(u8BAT1_CHARGE_STATUS, bat_recharge))
		{
			NormalChargeBattery();
		}
		else
		{
			u8SBC_ReWrTimer++;

			if (u8SBC_ReWrTimer >= SCStep_ReEnableCounter)
			{
				NormalChargeBattery();
			}
		}
	}
}

/**
 * @brief Sets the fast charge current for the battery.
 *
 * This function checks if the battery charge current (u16BAT1_CC) is non-zero.
 * If it is zero, it initiates the transfer to terminate charging by calling
 * Transfer2TerminateChrg(). Otherwise, no action is taken.
 *
 * @note The actual setting of the fast charge current is not implemented in this function.
 */
void SetFastChargeCurrent(void)		// [CHECKED]
{
	if (u16BAT1_CC != 0)
	{
	}
	else
	{
		Transfer2TerminateChrg();
	}
}

/**
 * @brief Checks the charging timer and handles protection logic.
 *
 * This function monitors the charging time (`u16Charge_Time`) and compares it against
 * the fast charge timeout threshold (`FastChargeTimeout`). If the charging time exceeds
 * the allowed timeout, it triggers the termination of charging by calling
 * `Transfer2TerminateChrg()` and sets a battery failure status using `SetBatteryFail()`
 * with the `Bat_FastChargeTimeout` reason.
 *
 * If the charging time has not exceeded the timeout, the function checks the battery
 * rate (`u16BAT1_Rate`). If the battery is detected as discharged (i.e., `u16BAT1_Rate`
 * is greater than or equal to 0x8000), it resets the charging time counter to zero.
 * Otherwise, it increments the charging time counter.
 */
void CheckTimerProtect(void)		// [CHECKED]
{
	if (u16Charge_Time >= FastChargeTimeout)
	{
		Transfer2TerminateChrg();
		SetBatteryFail(Bat_FastChargeTimeout);
	}
	else
	{
		if (u16BAT1_Rate >= 0x8000)
		{
			/* Battery is discharged then reset u16Charge_Time from power request */
			u16Charge_Time = 0;
		}
		else
		{
			u16Charge_Time++;
		}
	}
}

/**
 * @brief Checks the battery voltage for over-voltage and under-voltage protection during fast charging.
 *
 * This function monitors the battery voltage (`u16BAT1_Volt`) and compares it against
 * predefined over-voltage (`u16BAT1_OVP`) and under-voltage (`u16BAT1_UVP`) thresholds.
 * If the voltage exceeds the over-voltage threshold for a specified duration (`T_FASTCHG_OVP_LIMIT`),
 * it triggers an over-voltage protection failure via `SetBatteryFail(Bat_FastChargeOVP)`.
 * Similarly, if the voltage falls below the under-voltage threshold for a specified duration
 * (`T_FASTCHG_UVP_LIMIT`), it triggers an under-voltage protection failure via
 * `SetBatteryFail(Bat_FastChargeUVP)`.
 *
 * The function uses counters (`u8BAT1_OVP_Time` and `u8BAT1_UVP_Time`) to ensure that
 * transient voltage spikes do not cause false triggers.
 */
void CheckFastChrgVoltage(void)		// [CHECKED]
{
	/*
	 * Check Over voltage
	 */
	if (u16BAT1_Volt >= u16BAT1_OVP)
	{
		/*
		 * Battery OVP
		 */
		u8BAT1_OVP_Time++;

		if (u8BAT1_OVP_Time > T_FASTCHG_OVP_LIMIT)
		{
			u8BAT1_OVP_Time = 0;
			SetBatteryFail(Bat_FastChargeOVP);
		}
	}
	else
	{
		u8BAT1_OVP_Time = 0;
	}

	/*
	 * Check under voltage
	 */
	if (u16BAT1_Volt <= u16BAT1_UVP)
	{
		/*
		 * Battery UVP
		 */
		u8BAT1_UVP_Time++;

		if (u8BAT1_UVP_Time > T_FASTCHG_UVP_LIMIT)
		{
			u8BAT1_UVP_Time = 0;
			SetBatteryFail(Bat_FastChargeUVP);
		}
	}
	else
	{
		u8BAT1_UVP_Time = 0;
	}
}

/**
 * @brief Terminates the charging process.
 *
 * This function turns off the charging for BAT1 by calling TurnOffChgBAT1().
 * It is used to safely stop the charging operation.
 */
void TerminateCharging(void)		// [CHECKED]
{
	TurnOffChgBAT1();
}

/**
 * @brief Checks if the battery temperature and status allow switching to fast charging mode.
 *
 * This function evaluates several conditions related to battery temperature, status, and charge current.
 * If all conditions are met, it initiates the transition to fast charging by calling Transfer2FastCharge().
 *
 * @note
 * - If HP_BAT_CARE_SUPPORT is enabled, the function also checks if the system is not fully charged.
 * - The temperature must be between T_SMB_0 and T_SMB_45.
 * - The battery must not be destroyed (bat_destroy flag is clear).
 * - The battery charge current (u16BAT1_CC) must be non-zero.
 *
 * @see Transfer2FastCharge()
 */
void CheckBatTemp4Fast(void)		// [CHECKED]
{
#if (HP_BAT_CARE_SUPPORT)

	if ((u16BAT1_Temp < T_SMB_45)
			&& (u16BAT1_Temp > T_SMB_0)
			&& IS_MASK_CLEAR(u8BAT1_STATUS, bat_destroy)
			&& (u16BAT1_CC != 0)
			&& IS_MASK_CLEAR(u8HP_Sys_Flag, HP_FullyCharged))
#else
	if ((u16BAT1_Temp < T_SMB_45)
			&& (u16BAT1_Temp > T_SMB_0)
			&& IS_MASK_CLEAR(u8BAT1_STATUS, bat_destroy)
			&& (u16BAT1_CC != 0))
#endif
	{
		Transfer2FastCharge();
	}
}

/**
 * @brief Checks if the battery is fully charged and updates charging status.
 *
 * This function checks if the battery is fully charged by evaluating the
 * `sta_fully_charge` flag in `u8BAT1_STA_L`. If the battery is fully charged
 * and currently in the charging state (`bat_charging` flag in `u8BAT1_STATE`),
 * it clears the charging status flags (`bat_incharge` and `bat_charging`) and
 * disables the charger by calling `DisableCharger()`. This ensures that the
 * system does not display the charging flag in the OS when the battery is
 * already fully charged.
 */
void CheckBatFull_Wmi(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8BAT1_STA_L, sta_fully_charge))
	{
		if (IS_MASK_SET(u8BAT1_STATE, bat_charging))
		{
			CLEAR_MASK(u8BAT1_CHARGE_STATUS, bat_incharge);
			/* not show charging flag in OS */
			CLEAR_MASK(u8BAT1_STATE, bat_charging);
			DisableCharger();
		}
	}
}

/**
 * @brief Handles the WMI (Windows Management Instrumentation) battery charging logic.
 *
 * This function manages the charging state of the battery based on several conditions:
 * - Checks if the adapter is connected.
 * - Determines if the battery is present and valid.
 * - Handles battery fully charged state.
 * - Initiates normal charging when appropriate.
 * - Wakes up the battery charging process if necessary.
 * - If WMI charge mode is active, performs additional checks for battery full and fast charge voltage.
 *
 * Charging states and flags are updated accordingly, and related charging functions are called as needed.
 *
 * No parameters or return value.
 */
void DoWmiCharge(void)		// [CHECKED]
{
	CLEAR_MASK(u8BAT1_STATE, bat_discharging);

	if ((u8WMI_CHARGE_MODE & 0x80) == 0x00)
	{
		if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin))
		{
			u8WMI_CHARGE_MODE = (Cmd_Fail + WMI_Charge);
			CLEAR_MASK(u8BAT1_CHARGE_STATUS, bat_incharge);
			CLEAR_MASK(u8BAT1_STATE, bat_charging);
		}
		else if (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
		{
			if (IS_MASK_SET(u8BAT1_STA_L, sta_fully_charge))
			{
				/* check battery full */
				u8WMI_CHARGE_MODE = (Cmd_Fail + WMI_Charge);
				CLEAR_MASK(u8BAT1_CHARGE_STATUS, bat_incharge);
				CLEAR_MASK(u8BAT1_STATE, bat_charging);
				DisableCharger();
			}
			else
			{
				u8WMI_CHARGE_MODE = (Cmd_Ok + WMI_Charge);
				SET_MASK(u8BAT1_CHARGE_STATUS, bat_incharge);
				SET_MASK(u8BAT1_STATE, bat_charging);
				NormalChargeBattery();
			}
		}
		else
		{
			u8WMI_CHARGE_MODE = (Cmd_SMBFail + WMI_Charge);
			CLEAR_MASK(u8BAT1_CHARGE_STATUS, bat_incharge);
			CLEAR_MASK(u8BAT1_STATE, bat_charging);
			WakeUpChargeBattery();
		}
	}
	else
	{
		CheckBatFull_Wmi();
		CheckFastChrgVoltage();
	}
}

/**
 * @brief Handles the WMI discharge process for the battery.
 *
 * This function checks the current battery status and sets the WMI charge mode accordingly.
 * If the battery is present and valid, it sets the charge mode to indicate a successful discharge command.
 * Otherwise, it sets the charge mode to indicate a failure.
 * The function then disables the charger, clears the in-charge and charging status flags,
 * and sets the discharging status flag for the battery.
 *
 */
void DoWmiDisCharge(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
	{
		u8WMI_CHARGE_MODE = (Cmd_Ok + WMI_DisCharge);
	}
	else
	{
		u8WMI_CHARGE_MODE = (Cmd_SMBFail + WMI_DisCharge);
	}

	DisableCharger();
	CLEAR_MASK(u8BAT1_CHARGE_STATUS, bat_incharge);
	CLEAR_MASK(u8BAT1_STATE, bat_charging);
	SET_MASK(u8BAT1_STATE, bat_discharging);
	/* For RCTO WMI issue:
	 * It takes more than 10 seconds for the battery icon to switch to DC mode after discharge command.
	 */
	SetACOffLine();
	ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
}

/**
 * @brief Handles the WMI trickle charge process for the battery.
 *
 * This function manages the state transitions and actions required for trickle charging
 * the battery based on various hardware and status flags. It checks the current charge mode,
 * adapter connection, battery status, and validity, and updates the charge mode and status
 * accordingly. If the adapter is not connected or the battery is fully charged, it disables
 * charging. If the battery is present and valid, it enables trickle charging. Otherwise,
 * it sets the charge mode to indicate a failure. If the charge mode indicates a different
 * state, it calls functions to check for battery full status and fast charge voltage.
 *
 * The following actions are performed based on conditions:
 * - If not in a special charge mode and adapter is disconnected, set charge mode to fail and clear charging status.
 * - If battery is fully charged, set charge mode to fail, clear charging status, and disable charger.
 * - If battery is present and valid, set charge mode to OK, set charging status, and wake up charging.
 * - Otherwise, set charge mode to SMBus fail and clear charging status.
 * - If in a special charge mode, check for battery full and fast charge voltage.
 */
void DoWmiTrickleCharge(void)		// [CHECKED]
{
	if ((u8WMI_CHARGE_MODE & 0x80) == 0x00)
	{
		if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin))
		{
			u8WMI_CHARGE_MODE = (Cmd_Fail + WMI_TrickleCharge);
			CLEAR_MASK(u8BAT1_CHARGE_STATUS, bat_incharge);
			CLEAR_MASK(u8BAT1_STATE, bat_charging);
		}
		else if (IS_MASK_SET(u8BAT1_STA_L, sta_fully_charge))
		{
			/* check battery full */
			u8WMI_CHARGE_MODE = (Cmd_Fail + WMI_TrickleCharge);
			CLEAR_MASK(u8BAT1_CHARGE_STATUS, bat_incharge);
			CLEAR_MASK(u8BAT1_STATE, bat_charging);
			DisableCharger();
		}
		else if (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
		{
			u8WMI_CHARGE_MODE = (Cmd_Ok + WMI_TrickleCharge);
			SET_MASK(u8BAT1_CHARGE_STATUS, bat_incharge);
			SET_MASK(u8BAT1_STATE, bat_charging);
			WakeUpChargeBattery();
		}
		else
		{
			u8WMI_CHARGE_MODE = (Cmd_SMBFail + WMI_TrickleCharge);
			CLEAR_MASK(u8BAT1_CHARGE_STATUS, bat_incharge);
			CLEAR_MASK(u8BAT1_STATE, bat_charging);
		}
	}
	else
	{
		CheckBatFull_Wmi();
		CheckFastChrgVoltage();
	}
}

/**
 * @brief Handles the WMI charge idle state for BAT1.
 *
 * This function checks if the battery is currently charging and disables the charger if needed.
 * It then turns off charging for BAT1. Afterwards, it evaluates the battery's status and validity:
 * - If the battery is present and valid, sets the WMI charge mode to indicate a successful idle state.
 * - Otherwise, sets the WMI charge mode to indicate a failure in the SMB communication during idle.
 */
void DoWmiChargeIdle(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8BAT1_CHARGE_STATUS, bat_incharge))
	{
		DisableCharger();
	}

	TurnOffChgBAT1();

	if (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
	{
		u8WMI_CHARGE_MODE = (Cmd_Ok + WMI_ChargeIdle);
	}
	else
	{
		u8WMI_CHARGE_MODE = (Cmd_SMBFail + WMI_ChargeIdle);
	}
}

/*
 * WMI battery charging / discharging function
 */
/**
 * @brief Handles the WMI (Windows Management Instrumentation) charge mode operations.
 *
 * This function processes the current WMI charge mode by evaluating the lower 4 bits of the
 * u8WMI_CHARGE_MODE variable. Depending on the mode, it performs the appropriate charging,
 * discharging, or idle operations, and updates the charger flow state and control signals.
 *
 * The function supports the following modes:
 *   - WMI_Normal / WMI_ChargeReset: Resets the charge mode, sets the charger flow state to
 *     NoBatteryToCharging, and turns off BAT1 charging.
 *   - WMI_Charge: Executes the charge routine and, if the battery is in charge, enables fast
 *     charge control.
 *   - WMI_DisCharge: Executes the discharge routine.
 *   - WMI_TrickleCharge: Executes the trickle charge routine and, if the battery is in charge,
 *     enables wakeup charger control.
 *   - WMI_ChargeIdle: Executes the charge idle routine.
 *
 * Additionally, if the mode is WMI_DisCharge and the battery is present and valid, it sets
 * the force discharge flag and switches the ADP150 output. Otherwise, it clears the force
 * discharge flag and switches the ADP150 input.
 *
 * Finally, the function sets the highest bit of u8WMI_CHARGE_MODE to indicate that the EC
 * (Embedded Controller) has completed the command.
 */
void WmiChargeMode(void)		// [CHECKED]
{
	UINT8 bTemp3;
	bTemp3 = u8WMI_CHARGE_MODE & 0x0F;

	switch (bTemp3)
	{
	case WMI_Normal:
	case WMI_ChargeReset:
		u8WMI_CHARGE_MODE = 0x00;
		SetChargerFlowState(NoBatteryToCharging);
#ifdef HP_BAT_SHIP_MODE
		u8BAT1_SHIP_MODE_STEP = 0x00;
#endif
#ifdef HP_BAT_STORAGE_MODE
		u8BAT1_STORAGE_MODE_STEP = 0x00;
#endif
		TurnOffChgBAT1();
		break;

	case WMI_Charge:
		DoWmiCharge();

		if (IS_MASK_SET(u8BAT1_CHARGE_STATUS, bat_incharge))
		{
			SetFastChargeControl();
		}

		break;

	case WMI_DisCharge:
		DoWmiDisCharge();
		break;

	case WMI_TrickleCharge:
		DoWmiTrickleCharge();

		if (IS_MASK_SET(u8BAT1_CHARGE_STATUS, bat_incharge))
		{
			SetWakeupChargerControl();
		}

		break;

	case WMI_ChargeIdle:
		DoWmiChargeIdle();
		break;

	case WMI_ShipModeCmd:
#ifdef HP_BAT_SHIP_MODE
		u8BAT1_SHIP_MODE_STEP = Bat_Ship_mode_Start;
#endif
		break;

	case WMI_StorageModeCmd:
#ifdef HP_BAT_STORAGE_MODE
		u8BAT1_STORAGE_MODE_STEP = Bat_Storage_mode_Start;
#endif
		break;

	default:
		break;
	}

	if ((bTemp3 == WMI_DisCharge)
			&& (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid)))
	{
		SET_MASK(u8BAT1_MISC, bat1_force_dischg);
		Adp150_OUT();
	}
	else
	{
		CLEAR_MASK(u8BAT1_MISC, bat1_force_dischg);
		Adp150_IN();
	}

	/* set EC had done the command */
	u8WMI_CHARGE_MODE |= 0x80;
}

/**
 * @brief Sets the current charger flow state and updates related status flags.
 *
 * This function updates the global charger process step to the specified value.
 * If the new step is `PrepareCharge`, it sets the battery charging status flag
 * and clears the battery discharging status flag. It also resets the charge time counter.
 *
 * @param charge_step The new charger process step to set.
 */
void SetChargerFlowState(UINT8 charge_step)	// [CHECKED]
{
	u8Charge_Proc_Step = charge_step;

	if (u8Charge_Proc_Step == PrepareCharge)
	{
		SET_MASK(u8BAT1_CHARGE_STATUS, bat_incharge);
		CLEAR_MASK(u8BAT1_STATE, bat_discharging);
	}

	u16Charge_Time = 0;
}

/**
 * @brief Manages the charger state machine and controls battery charging flow.
 *
 * This function is the main entry point for charger management logic. It determines
 * the appropriate charging state based on various system and battery conditions,
 * such as WMI commands, factory stop charge requests, battery learning mode,
 * adapter presence, and safety lock status. It transitions between different
 * charging states (e.g., PrepareCharge, MfgStopCharge, NormalCharge, etc.) and
 * invokes the corresponding handler for each state.
 *
 * The function also handles special cases such as Peak Shift, battery safety lock,
 * and manufacturing auto charge/stop commands. It ensures that charging is
 * performed safely and according to system requirements, including support for
 * HP battery safety and care features if enabled.
 *
 * State transitions are performed by calling SetChargerFlowState(), and events
 * are reported via ECQEvent(). The function also manages battery discharging,
 * pre-charging, normal charging, and termination of charging as needed.
 *
 * Conditional compilation is used to support optional features such as HP battery
 * safety, HP battery care, and UART SMBus support.
 *
 * @note This function should be called periodically to ensure proper charger management.
 */
void ChargerManager(void)		// [CHECK]
{
	WMI_Bat_2009();
#ifdef SUP_Low_Power_OCP
	BatOCPLimitChange();
#endif

	/*
	 * Check u8Charge_Proc_Step status!!
	 */

	if ((u8WMI_CHARGE_MODE & 0x40) == 0x40)
	{
		/*
		 * WMI Charge Mode command
		 */
		if (u8Charge_Proc_Step != WmiChargeFlow)
		{
			SetChargerFlowState(WmiChargeFlow);
			ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
#if (HP_BAT_SAFETY_SUPPORT)

			if (IS_MASK_SET(u8BAT1_Safty_Status, SafyChgLock))
			{
				if ((u8WMI_CHARGE_MODE & 0xC0) == 0x40)
				{
					u8WMI_CHARGE_MODE |= 0x90;     			// cmd fail
				}

				SetChargerFlowState(SafyLockCharge);
			}

#endif
		}
	}
	else if (IS_MASK_SET(u8BAT1_MISC, bat1_factory_stop_charge)
			 || IS_MASK_SET(u8BAT1_CHARGE_STATUS, bat_block_charge)
			 || IS_MASK_SET(u8BAT1_STATUS, bat_hotkey_shipmode)
			 || IS_MASK_SET(u8BAT1_MISC3, bat1_shipmode))
	{
		/*
		 * Stop factorty charging function
		 */
		if (u8Charge_Proc_Step != MfgStopCharge)
		{
			SetChargerFlowState(MfgStopCharge);
			ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
		}
	}
	else if ((u8Mfg_RSOC & 0x80) == 0x80)
	{
		/*
		 * Battery Learning command
		 */
#if (HP_BAT_SAFETY_SUPPORT)
		if (IS_MASK_SET(u8BAT1_Safty_Status, SafyChgLock))
		{
			u8Mfg_Charge_Flow = 0;
			SetChargerFlowState(SafyLockCharge);
		}
		else
#endif
		{
			if (((u8Mfg_RSOC & 0x7F) <= 90) && ((u8Mfg_RSOC & 0x7F) >= 20))
			{
				/*
				 * battery capacity in range of learning mode
				 */
				if (u8Charge_Proc_Step != MfgAutoCharge)
				{
					SetChargerFlowState(MfgAutoCharge);
					CLEAR_MASK(u8BAT1_STATE, bat_discharging);
					ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
				}
			}
			else
			{
				/*
				 * Reset MfgAutoCharge mode if have wrong command
				 */
				u8Mfg_RSOC = 60;
				u8Mfg_Charge_Flow = 0;
				CLEAR_MASK(u8BAT1_MISC, bat1_force_dischg);
				Adp150_IN();
				SetChargerFlowState(PrepareCharge);
			}
		}
	}
	else if ((IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
			 && (!CheckSystemAdpTooSmall())
			 && IS_MASK_SET(u8BAT1_STATUS, bat_in)
			 && IS_MASK_CLEAR(u8BAT1_MISC, bat1_force_dischg))
	{
		/*
		 * without WMI/Factory requirment
		 * EC standard charge process !!
		 */
		if (IS_MASK_SET(u8PsTime_Status, PS_DisableAdapter))
		{
			/*
			 * Peak Shift disable adapter
			 * Power source from battery discharge
			 */
			if (u8Charge_Proc_Step != PeakShiftDischarge)
			{
				SetChargerFlowState(PeakShiftDischarge);
				ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
			}
		}
		else if (IS_MASK_SET(u8PsTime_Status, PS_DisableCharging))
		{
			/*
			 * Peak Shift diable charging
			 * Power source from adapter
			 */
			if (u8Charge_Proc_Step != PeakShiftStopCharge)
			{
				SetChargerFlowState(PeakShiftStopCharge);
				ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
			}
		}

#if (HP_BAT_CARE_SUPPORT)
		else if (IS_MASK_CLEAR(u8BAT1_CHARGE_STATUS, bat_incharge)
				 && IS_MASK_CLEAR(u8BAT1_STA_L, sta_fully_charge)
				 && (u16BAT1_CC != 0)
				 && IS_MASK_CLEAR(u8HP_Sys_Flag, HP_FullyCharged))
			/* Add for swelling issue */
#else
		else if (IS_MASK_CLEAR(u8BAT1_CHARGE_STATUS, bat_incharge)
				 && IS_MASK_CLEAR(u8BAT1_STA_L, sta_fully_charge)
				 && (u16BAT1_CC != 0))
#endif
		{
			SetChargerFlowState(PrepareCharge);
		}
		else if ((u8Charge_Proc_Step == MfgStopCharge) && IS_MASK_CLEAR(u8BAT1_CHARGE_STATUS, bat_block_charge))
		{
			SetChargerFlowState(PrepareCharge);
		}
		else
		{
			if ((u8Charge_Proc_Step == NoBatteryToCharging)
					|| (u8Charge_Proc_Step == PeakShiftDischarge)
					|| (u8Charge_Proc_Step == PeakShiftStopCharge))
			{
				SetChargerFlowState(PrepareCharge);
			}
		}
	}
	else
	{
		/*
		 * if AC adapter or Force discharge
		 */
		SetChargerFlowState(NoBatteryToCharging);
		CLEAR_MASK(u8BAT1_CHARGE_STATUS, bat_incharge);
	}

#if (HP_BAT_SAFETY_SUPPORT)

	if (IS_MASK_SET(u8BAT1_Safty_Status, SafyChgLock))
	{
		SetChargerFlowState(SafyLockCharge);
	}

#endif /* HP_BAT_SAFETY_SUPPORT */
#if UART_SMBUS_SUPPORT
	TxMsg_ChgStepFlow();
#endif /* UART_SMBUS_SUPPORT */

	/*
	 * Charger Flow control
	 */
	switch (u8Charge_Proc_Step)
	{
	case NoBatteryToCharging:
		/* handle battery discharging */
		ProcessBatDischarging();
		break;
#if (HP_BAT_SAFETY_SUPPORT)

	case SafyLockCharge:
		if (SystemIsS0)
		{
			if (IS_MASK_SET(u8BAT1_Safty_Status, SaftChgLockatFirst))
			{
				SET_MASK(u8BAT1_MISC, bat1_force_dischg);
				/* handle battery discharging */
				ProcessBatDischarging();
				ReloadLearnSetting();
			}
			else
			{
				CLEAR_MASK(u8BAT1_MISC, bat1_force_dischg);
				TurnOffChgBAT1();
			}
		}
		else
		{
			/* S3/S4/S5 */
			if (u8BAT1_RSOC > 10)
			{
				SET_MASK(u8BAT1_MISC, bat1_force_dischg);
				ReloadLearnSetting();
			}
			else
			{
				CLEAR_MASK(u8BAT1_MISC, bat1_force_dischg);
				TurnOffChgBAT1();
			}
		}

		break;
#endif

	case MfgStopCharge:
		/* Charger Stop By Mfg Utility */
		TurnOffChgBAT1();
		break;

	case MfgAutoCharge:
		ProcessMfgAutocharge();
		break;

	case PrepareCharge:

		/* prepare to charging when AC is in */
		if (IS_MASK_CLEAR(u8BAT1_STATUS, bat_destroy))
		{
			/* start charging from wakeup charging */
			SetChargerFlowState(WakeUpCharge);
			WakeUpChargeBattery();
		}

		break;

	case WakeUpCharge:
		/* wakeup charging : wake battery gasage*/
		SetWakeupChargerControl();
		CheckWakeupChargeTimeout();
		CheckSMBusStatus();
		break;

	case WaitingCharge:
		/* Waiting for system charging */
		ReadChargeCurrent();
		SetChargeOVP();
		CheckEnterPreCharge();
		CheckBatteryFull();
#if (HP_BAT_CARE_SUPPORT)
		/* swelling issue */
		CheckBatteryRSOC();
#endif
		break;

	case PreCharge:
		/* precharging : charge to 3V/Cell */
		SetPreChargeControl();
		SetChargeOVP();
		CheckPreChargeTimeout();
		CheckPreChgVolt();
		CheckBatteryFull();
#if (HP_BAT_CARE_SUPPORT)
		/* swelling issue */
		CheckBatteryRSOC();
#endif
		break;

	case NormalCharge:
		/* normal charging, slow and fast charging */
		SetFastChargeControl();
		SetChargeOVP();
		SetFastChargeCurrent();
		CheckTimerProtect();
		CheckFastChrgVoltage();
		CheckBatteryFull();
#if (HP_BAT_CARE_SUPPORT)
		/* swelling issue */
		CheckBatteryRSOC();
#endif
		break;

	case TerminateChrg:
		/* stop charging : battery fully or error */
		TerminateCharging();
		CheckBatTemp4Fast();
#if (HP_BAT_CARE_SUPPORT)
		/* swelling issue */
		CheckBatteryRSOC();
#endif
		break;

	case WmiChargeFlow:
		WmiChargeMode();
		break;

	case PeakShiftStopCharge:
		TurnOffChgBAT1();
		break;

	case PeakShiftDischarge:
		ProcessBatDischarging();
		break;

	default:
		break;
	}
}


