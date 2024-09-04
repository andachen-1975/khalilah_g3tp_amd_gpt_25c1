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




/*
 * Set charger ic parameter for battery wakeup charging
 * The re-configure time < charger re-configure timeout
 * The timebase is 1 sec
 */
void SetWakeupChargerControl(void)		// [CHECKED]
{
	u8SBC_ReWrTimer++;

	if (u8SBC_ReWrTimer >= SCStep_ReEnableCounter)
	{
		WakeUpChargeBattery();
	}
}

/*
 * The wakeup charger timeout
 * normally, battery gasage wakeup when power source enter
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
void WakeUpChargeBattery(void)		// [CHECKED]
{
	if (u8BAT1_Cell == 4)
	{
		u16SBC_Charge_Voltage = VOLT_WUCHG_4S;
	}
	else
	{
		u16SBC_Charge_Voltage = VOLT_WUCHG_3S;
	}

	u16SBC_Charge_Current = CURR_WUCHG;
#ifdef BQ24800	// NEED TO CHECK 0617

	if ((u16SBC_Charge_Current < CURR_CHG_256) && (u16SBC_Charge_Current != 0))
	{
		u16SBC_Charge_Current = CURR_CHG_256;
	}

#endif
	u16SBC_Input_Current = u16SBC_InCurr;
	EnableConfigSmartCharger();
}

/*
 * read battery chargeing current
 */
void ReadChargeCurrent(void)		// [CHECKED]
{
	u16BAT1_Chg_Current = u16BAT1_CC;
}

/*
 * setup battery over voltage protection value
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

/*
 * check batery is valid to enter pre-charge state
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

/*
 * Check battery had fullyed charging.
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

/*
 *
 */
void ReloadLearnSetting(void)		// [CHECKED]
{
	u8SBC_ReWrTimer++;

	if (u8SBC_ReWrTimer >= SCStep_ReEnableCounter)
	{
		EnableConfigSmartCharger();
	}
}

/*
 * Set charger ic parameter for battery pre charging
 * The re-configure time < charger re-configure timeout
 * The timebase is 1 sec
 */
void SetPreChargeControl(void)		// [CHECKED]
{
	u8SBC_ReWrTimer++;

	if (u8SBC_ReWrTimer >= SCStep_ReEnableCounter)
	{
		PreChargeBattery();
	}
}

/*
 * Check Pre-charge timeout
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

/*
 * Check Pre-charge voltage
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

/*
 * Set charger ic parameter for battery fast charging
 * The re-configure time < charger re-configure timeout
 * The timebase is 1 sec
 */
void SetFastChargeControl(void)		// [CHECKED]
{
	if (u16CellOVP_Curr == 0)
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
	else
	{
		if (u16SBC_Chg_Curr_Last != u16CellOVP_Curr)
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

/*
 *
 */
void SetFastChargeCurrent(void)		// [CHECKED]
{
	if (u16CellOVP_Curr == 0)
	{
		if (u16BAT1_CC != 0)
		{
		}
		else
		{
			Transfer2TerminateChrg();
		}
	}
	else
	{
		Transfer2TerminateChrg();
	}
}

/*
 * Check fast charging timeout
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

/*
 * Check battery voltage in fast charging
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

/*
 * Turn off baatery charger
 */
void TerminateCharging(void)		// [CHECKED]
{
	TurnOffChgBAT1();
}

/*
 * Terminate battery fast charger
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

/*
 * detect battery fully charged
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

/*
 * WMI battery charging commnad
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

/*
 * WMI battery discharging command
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
}

/*
 * battery smart current charging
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

/*
 * WMI Stop battery charging function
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

/*
 * Step charger state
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


/*
 * ChargerManager(),  time base 1 sec
 * - Forcedischarge = 1, discharging battery with AC.
 * - process battery charging and battery information update
 */
void ChargerManager(void)		// [CHECK]
{
	WMI_Bat_2009();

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
	UartMsg_ChgStepFlow();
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
		//CheckCellOVP();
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
		//CheckCellOVP();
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


