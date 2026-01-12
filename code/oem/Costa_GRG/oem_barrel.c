/*
 * TITLE: OEM_ADAPTER.C - AC Power Adapter Device Manager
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
#define DEBUG_BARREL           FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_BARREL)
	#define BARREL_RamDebug(x)     RamDebug(x)
#else
	#define BARREL_RamDebug(x)     {}
#endif

const pBARREL_ID_DATA ADC_BARREL_ID_TBL[] =
{
	/*			ADC_Lo_Limit,	ADC_Hi_Limit,	Barrel_Id,			u16HpAdp_Watt,	Barrel_Voltage,	Barrel_OCP  		*/
	/*01*/	{	ADP_45W_L,		ADP_45W_H,		ADP_BARL_45W,		BARREL_45W,		BARREL_VOLT,	BARREL_45W_OCP,		},
	/*02*/	{	ADP_65W_L,		ADP_65W_H,		ADP_BARL_65W,		BARREL_65W,		BARREL_VOLT,	BARREL_65W_OCP,		},
	/*03*/	{	ADP_90W_L,		ADP_90W_H,		ADP_BARL_90W,		BARREL_90W,		BARREL_VOLT,	BARREL_90W_OCP,		},
	/*04*/	{	ADP_120W_L,		ADP_120W_H,		ADP_BARL_120W,		BARREL_120W,	BARREL_VOLT,	BARREL_120W_OCP,	},
	/*05*/	{	ADP_135W_L,		ADP_135W_H,		ADP_BARL_135W,		BARREL_135W,	BARREL_VOLT,	BARREL_135W_OCP,	},
	/*06*/	{	ADP_150W_L,		ADP_150W_H,		ADP_BARL_150W,		BARREL_150W,	BARREL_VOLT,	BARREL_150W_OCP,	},
	/*07*/	{	ADP_180W_L,		ADP_180W_H,		ADP_BARL_180W,		BARREL_180W,	BARREL_VOLT,	BARREL_180W_OCP,	},
	/*08*/	{	ADP_200W_L,		ADP_200W_H,		ADP_BARL_200W,		BARREL_200W,	BARREL_VOLT,	BARREL_200W_OCP,	},
	/*09*/	{	ADP_230W_L,		ADP_230W_H,		ADP_BARL_230W,		BARREL_230W,	BARREL_VOLT,	BARREL_230W_OCP,	},
	/*10*/	{	ADP_280W_L,		ADP_280W_H,		ADP_BARL_280W,		BARREL_280W,	BARREL_VOLT_20,	BARREL_280W_OCP,	},
	/*11*/	{	ADP_330W_L,		ADP_330W_H,		ADP_BARL_330W,		BARREL_330W,	BARREL_VOLT_20,	BARREL_330W_OCP,	},
	/*12*/	{	ADP_Unknow_L,	ADP_Unknow_H,	ADP_BARL_45W,		BARREL_45W,		BARREL_VOLT,	BARREL_45W_OCP,		},
};

const pPD_ID_DATA WATT_PD_ID_TBL[] =
{
	/*			bPDW_Lo_Limit	bPDW_Hi_Limit	bPD_Id 		*/
	/*01*/	{	PD_5W_L,		PD_5W_H,		ADP_PD_Under5W,		},
	/*02*/	{	PD_15W_L,		PD_15W_H,		ADP_PD_Under15W,	},
#ifdef SUP_25C1_PD_MSG_25W
	/*03*/	{	PD_25W_L,		PD_25W_H,		ADP_PD_25W,			},
#else
#ifdef SUP_20W_PD_ADP
	/*03*/	{	PD_20W_L,		PD_20W_H,		ADP_PD_20W,			},
#else
	/*03*/	{	PD_30W_L,		PD_30W_H,		ADP_PD_30W,			},
#endif
#endif
	/*04*/	{	PD_45W_L,		PD_45W_H,		ADP_PD_45W,			},
	/*05*/	{	PD_65W_L,		PD_65W_H,		ADP_PD_65W,			},
	/*06*/	{	PD_90W_L,		PD_90W_H,		ADP_PD_90W,			},
	/*07*/	{	PD_100W_L,		PD_100W_H,		ADP_PD_100W,		},
	/*08*/	{	PD_140W_L,		PD_140W_H,		ADP_PD_140W,		},
};


/**
 * @brief Checks the AC icon status and clears it if necessary.
 *
 * This function verifies if the adapter is connected, the system adapter is too small,
 * and the power is on. If all conditions are met, it delays for 10 seconds (handled elsewhere)
 * and then clears the AC icon by calling SetACOffLine(). It also triggers a power management
 * event in normal SCI mode.
 *
 * Conditions checked:
 * - Adapter is connected (adapter_in flag is set in u8POWER_FLAG1)
 * - System adapter is too small (CheckSystemAdpTooSmall() returns true)
 * - Power is on (power_on flag is set in u8POWER_FLAG1)
 *
 * Actions performed:
 * - Calls SetACOffLine() to clear the AC icon
 * - Triggers ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL)
 */
void CheckAcIcon(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in)
			&& CheckSystemAdpTooSmall()
			&& IS_MASK_SET(u8POWER_FLAG1, power_on))
	{
		/*
		 * delay 10 seconds to clear AC ICON
		 */
		SetACOffLine();
		ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
	}
}

/**
 * @brief Configures system behavior when AC power is connected (AC In).
 *
 * This function performs a series of operations required when AC power is plugged in,
 * including:
 * - Waking up the battery from storage or ship mode (if supported).
 * - Clearing battery discharging and critical status flags.
 * - Handling platform-specific power management for AMD or Intel platforms.
 * - Managing Type-C PD charger or barrel adapter OCP (over-current protection).
 * - Clearing system I-buffer and turning off battery charging (if supported).
 * - Managing charger LED behavior and DBDC OTP status (if supported).
 * - Handling wake events for Windows 11 24H2 and AMD MS Wake Debug (if enabled).
 * - Clearing ship/storage mode failure status and duplex settings.
 * - Clearing IEC 62368 safety and thermal flags (if supported).
 * - Checking AC-in power-on status.
 * - Resetting SRDY retry counters for TI PD controllers (if supported).
 * - Resetting learn mode status and counters (if supported).
 *
 * The function is heavily dependent on compile-time feature flags and platform-specific
 * macros to determine which operations are performed.
 */
void ConfigACIn(void)
{
	/* wakeup battery from storage mode */
#ifdef HP_BAT_STORAGE_MODE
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

#endif /* HP_BAT_STORAGE_MODE */
	/*
	 * clear disachrging flags of battery
	 */
	CLEAR_MASK(u8BAT1_MISC, bat1_low_wake_on_s3);
	CLEAR_MASK(u8BAT1_MISC, bat1_force_dischg);
	CLEAR_MASK(u8BAT1_MISC, pcu_mode_run);
	CLEAR_MASK(u8BAT1_MISC, pcu_mode_enter);
	CLEAR_MASK(u8BAT1_STATUS, bat_low);
	CLEAR_MASK(u8BAT1_STATUS, bat_critical_in_s3);
	CLEAR_MASK(u8BAT1_STATE, bat_critical);
	CLEAR_MASK(u8BAT1_CHARGE_STATUS, bat_incharge);
	CLEAR_MASK(u8BAT1_MISC3, bat1_otp);
#if (HP_BLT_SUPPORT)
	CLEAR_MASK(u8BAT1_ALERT_MSG, bat_msg_607);
#endif
	u8BAT1_SHIP_MODE_STEP = Bat_Ship_mode_Stop;

	//u8DC_Prochot_Time = 0;
	//PCH_PROCHOT_OFF();
	//CLEAR_MASK(u8CPU_Prochot_Cause,AC_DC_Event);
	if (u8BAT1_FAIL_ID == Bat_SMBUSError)
	{
		/* (workaround)
		 * re-trigger read battery method for battery enter ship mode with external monitor (with power)
		 * when battery fail by SMBUS read fail.
		 */
		u8BAT1_FAIL_ID = 0;
		clear_bat1_fail_counter();
		CLEAR_MASK(u8BAT1_STATUS, bat_destroy);
		ReadBatteryInformation();
	}

	CheckAdapterID();
#if (TYPEC_PD_CHARGER)

	if (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PortEnable)
			&& Is_Pd_Port_Enable())
	{
		SetPDAdpOcpMode();
	}
	else
	{
		SetBarrelAdpOCP();
	}

#else
	SetBarrelAdpOCP();
#endif	/* End of PD Charger Support */
#if (PLATFORM_ID == AMD_PLATFORM)
	/* AMD power management of AC in */
	ApuSetPowerState(ps_clear);
	AmdSetSystemPowerState(PState_ACIn);
	ApuOcpLevelMethod(DPLX_SET_POWER_STATE);
#else
	/* Intel power management of AC in*/
	IntelSetSystemPowerState(PState_ACIn);
#ifdef PECI_SUPPORT
	//TDP_DefaultSetting();

	if (SystemIsS0)
	{
		u8PECI_Error_Time = 0;
		SetPECIPowerCtrlStep(PECI_Step_WritePL1);
	}

#endif	/* Enf of PECI_SUPPORT */
#endif
	/* For SMBUS_2ST_SUPPORT */
	ClearSystemIBuffer();
#if (BAT_CHARGER_SUPPORT)
	TurnOffChgBAT1();
	/* For 3C14 battery charge LED behavior */
	ChargerManager();
#endif
#if (nVidia_DBDC_SUPPORT)
	CLEAR_MASK(u8NV_DB20_Status, NV_DBDC_Otp);
#endif
#ifdef WIN11_24H2_WAKE_EVENT

	if (SystemIsS3)
	{
		/*
		 * AMD suggestion Q-event to wakeup system when AC change in M.S
		 */
		ACPI_Gen_Int(QEVENT_SCI);
		SET_MASK(u8SYS_WAKE_SOURCE, acin_wake);
		WakeUpReasonFIFO(u8SYS_WAKE_SOURCE);
	}
	else
#endif
	{
#ifdef AMD_MS_WAKE_DEBUG

		if (IS_MASK_SET(u8KBLed_Event,CS_Leave_LED)
				&& IS_MASK_CLEAR(u8SYS_WAKE_SOURCE, acin_wake))
		{
			WakeUpReasonFIFO(0x24);
		}

#endif
		ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
	}

	//bPD_Message_ID_CNT = 0;
#ifdef HP_CONNECTEDSTANDBY
	u8Cs_Entry_LedOff = 0;
#endif /*HP_CONNECTEDSTANDBY*/
	ClearShipStorageModeFailStatus();
	HpOghClearDplxSetting();
	GpuClearDplxSetting();
#if (IEC62368_SUPPORT)
	CLEAR_MASK(u8SYS_MISC6, thm_iec_62368);
	CLEAR_MASK(u8CPU_Prochot_Cause, Safety_62368);
	CLEAR_MASK(Thermal62368Status, Trigger62368SetWatt);
#endif
#if (HP_6U_ACIN_PWRON)
	SET_MASK(u8Auto_Power_On_Status, AC_IN_Trigger);
#endif
#if (SUPPORT_SRDY_RETRY)
	TI_SRDY_Retry_Cnt[0] = Default_SDRY_Retry_Cnt;
#if (PD_PortAll >= 2)
	TI_SRDY_Retry_Cnt[1] = Default_SDRY_Retry_Cnt;
#endif
#endif
#ifdef SUP_WA_LEARN_MODE
	u8learn_mode_status = 0;
	u8learn_mode_cnt=0;
#endif //(SUP_WA_LEARN_MODE)
}

/**
 * @brief Handles system configuration and state reset when AC power is removed (AC out event).
 *
 * This function performs a comprehensive reset and reconfiguration of various system states,
 * flags, and hardware controls when the AC adapter is unplugged. It manages battery charging,
 * adapter identification, power management (AMD/Intel), Type-C PD charger, system buffers,
 * and platform-specific features. It also clears error and status flags, resets manufacturing
 * and learning mode variables, and triggers appropriate system events or interrupts as needed.
 *
 * Key operations include:
 * - Disabling battery charger if supported.
 * - Resetting adapter ID and status.
 * - Clearing battery-related flags and status bits.
 * - Resetting charging control flow and checking adapter ID.
 * - Handling platform-specific (AMD/Intel) power management for AC out.
 * - Managing Type-C PD charger OCP mode if supported.
 * - Clearing system I-buffer and nVidia DBDC status if supported.
 * - Turning off battery charging if supported.
 * - Handling Windows 11 24H2 wake event and generating ACPI SCI if required.
 * - Clearing BIOS factory mode and manufacturing charge flow variables.
 * - Resetting battery learning command and related variables.
 * - Clearing various system, safety, and thermal status bits.
 * - Resetting retry counters for SRDY if supported.
 * - Clearing learn mode status and counters if supported.
 * - Invoking platform-specific functions for power, GPU, and DPLX settings.
 *
 * This function is typically called when the system detects that AC power has been removed,
 * ensuring the system transitions safely and correctly to battery-only operation.
 */
void ConfigACOut(void)
{
#if (BAT_CHARGER_SUPPORT)
	DisableCharger();
#endif
	u8SMART_ADAPTER_ID = No_ADP;            		/* reset Adapter ID */
	u8SMART_ADAPTER_STATUS = ADP_WMI_Unknow;
	CLEAR_MASK(u8BAT1_MISC, pcu_mode_enter);
	CLEAR_MASK(u8BAT1_MISC, bat1_force_dischg);    /* clear force discharge flag */
	CLEAR_MASK(u8BAT1_MISC, bat1_factory_stop_charge);
	CLEAR_MASK(u8BAT1_MISC3, bat1_otp);      		/* New battery OTP */
	/* reset charging control flow */
	SetChargerFlowState(NoBatteryToCharging);
	CheckAdapterID();
#if (TYPEC_PD_CHARGER)
	SetPDAdpOcpMode();
#endif
#if (PLATFORM_ID == AMD_PLATFORM)
	/* AMD power management of AC out */
	ApuSetPowerState(ps_clear);
	AmdSetSystemPowerState(PState_ACOut);
	ApuOcpLevelMethod(DPLX_SET_POWER_STATE);
#else
	/* Intel power management of AC out */
	IntelSetSystemPowerState(PState_ACOut);
#ifdef PECI_SUPPORT
	//TDP_DefaultSetting();

	if (SystemIsS0)
	{
		u8PECI_Error_Time = 0;
		SetPECIPowerCtrlStep(PECI_Step_WritePL1);
	}

#endif
#endif
	ClearSystemIBuffer();
#if (nVidia_DBDC_SUPPORT)
	CLEAR_MASK(u8NV_DB20_Status, NV_DBDC_Otp);
#endif
#if (BAT_CHARGER_SUPPORT)
	TurnOffChgBAT1();
#endif
#ifdef WIN11_24H2_WAKE_EVENT

	if (SystemIsS3)
	{
		/*
		 * AMD suggestion Q-event to notify system when AC change in M.S
		 */
		ACPI_Gen_Int(QEVENT_SCI);
		SET_MASK(u8SYS_WAKE_SOURCE, acin_wake);
#ifdef AMD_MS_WAKE_DEBUG
		WakeUpReasonFIFO(0x30);
#else
		WakeUpReasonFIFO(u8SYS_WAKE_SOURCE);
#endif
	}
	else
#endif
	{
		ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
	}

	/* Clear this bit when AC out.
	 * (FY23-OPP and PAV-G7Hx(RPL) issue-SIO2153051-[SIT][BIOS][RPL-P][W11]The unit can not automatically reset to normal operation after remove AC if set factory mode via WMI command 0x29.)
	 */
	CLEAR_MASK(u8BIOS_OPTION_MODE, bios_factory_mode);
	u8Mfg_Charge_Flow = 0;
	/* modify Reset Factory Battery learning command and set default 66% */
	u8Mfg_RSOC = 60;
	CLEAR_MASK(u8MCPP_WA, autopoweron_in_s5);
	u8PD_MESSAGE_ID = 0;
	u8PDO1_Retry_Time = 0;
	u8PDO2_Retry_Time = 0;

	if ((u8BAT1_FAIL_ID != Bat_PreChargeOVP)
			&& (u8BAT1_FAIL_ID != Bat_FastChargeOVP)
			&& (u8BAT1_FAIL_ID != Bat_FastChargeUVP))
	{
		u8BAT1_FAIL_ID = 0;
		CLEAR_MASK(u8BAT1_STATUS, bat_destroy);
	}

#ifdef HP_CONNECTEDSTANDBY
	u8Cs_Entry_LedOff = 0;
#endif /*HP_CONNECTEDSTANDBY*/
	Adp150_OUT();
#if 0
	GPU_Dx_Data_Buf[F_ACDC_Index] = 0xD2;
	gpu_set_dx_buffer();
#endif
#if (IEC62368_SUPPORT)
	CLEAR_MASK(u8SYS_MISC6, thm_iec_62368);
	CLEAR_MASK(u8CPU_Prochot_Cause, Safety_62368);
	CLEAR_MASK(Thermal62368Status, Trigger62368SetWatt);
#endif
	HpOghClearDplxSetting();
	GpuClearDplxSetting();
#if (nVidia_DBDC_SUPPORT)
	GpuDynamicBoostEvent();
#endif
#if (SUPPORT_SRDY_RETRY)
	TI_SRDY_Retry_Cnt[0] = Default_SDRY_Retry_Cnt;
#if (PD_PortAll >= 2)
	TI_SRDY_Retry_Cnt[1] = Default_SDRY_Retry_Cnt;
#endif
#endif
#ifdef SUP_WA_LEARN_MODE
	u8learn_mode_status = 0;
	u8learn_mode_cnt=0;
#endif //(SUP_WA_LEARN_MODE)
#if (HP_6U_ACIN_PWRON)
	CLEAR_MASK(u8Auto_Power_On_Status, AC_IN_Trigger);
#endif
}

/**
 * @brief Sets the adapter type by assigning the given adapter ID.
 *
 * This function updates the global variable `u8Adapter_Id` with the provided adapter ID.
 *
 * @param Adp_ID The adapter ID to set.
 */
void SetAdapterType(UINT8 Adp_ID)
{
	u8Adapter_Id=Adp_ID;
}

/**
 * @brief Sets the barrel adapter type parameters (wattage, voltage, current).
 *
 * This function updates global variables representing the barrel adapter's
 * voltage, current, and wattage, as well as their low and high byte representations.
 * The input values are converted to specific units:
 *   - Voltage is stored in units of 50mV.
 *   - Current is stored in units of 10mA.
 *   - Wattage is stored in units of 0.5W.
 *
 * @param BarrelAdp_W The adapter wattage in watts.
 * @param BarrelAdp_V The adapter voltage in units of 50mV.
 * @param BarrelAdp_C The adapter current in mA.
 */
void SetBarrelAdapterType(UINT16 BarrelAdp_W, UINT16 BarrelAdp_V, UINT16 BarrelAdp_C)
{
	u16Barrel_Volt = BarrelAdp_V;                      /* unit is 50mV */
	u8Barrel_Volt_L	= (UINT8)(u16Barrel_Volt);
	u8Barrel_Volt_H = (UINT8)(u16Barrel_Volt >> 8);
	u16Barrel_Curr = (BarrelAdp_C / 10);               /* unit is 10mA */
	u8Barrel_Curr_L = (UINT8)(u16Barrel_Curr);
	u8Barrel_Curr_H = (UINT8)(u16Barrel_Curr >> 8);
	u16Barrel_Watt = (BarrelAdp_W * 2);                /* unit is 0.5W */
	u8Barrel_Watt_L = (UINT8)(u16Barrel_Watt);
	u8Barrel_Watt_H = (UINT8)(u16Barrel_Watt >> 8);
}

/**
 * @brief Checks if the given PDValue (multiplied by 2) is within the specified boundaries.
 *
 * This function evaluates whether the input value `PDValue`, when doubled, falls within
 * the inclusive range defined by `LoBoundary * 2` and `UpBoundary * 2`.
 *
 * @param PDValue     The value to be checked.
 * @param UpBoundary  The upper boundary for the range check.
 * @param LoBoundary  The lower boundary for the range check.
 * @return TRUE if (PDValue * 2) is within [LoBoundary * 2, UpBoundary * 2], FALSE otherwise.
 */
UINT8 ReadPD_W(UINT8 PDValue, UINT8 UpBoundary,UINT8 LoBoundary)
{
	if ((PDValue >= (LoBoundary*2)) && (PDValue <= (UpBoundary*2)))
	{
		return (TRUE);
	}

	return (FALSE);
}

/**
 * @brief Determines and sets the smart adapter ID based on the current power source.
 *
 * This function identifies the type of power adapter currently connected to the system.
 * It supports both barrel (traditional) and USB Type-C PD (Power Delivery) chargers.
 * The function reads the adapter type via ADC for barrel adapters or queries PD data
 * structures for Type-C PD adapters. It updates global variables to reflect the detected
 * adapter's voltage, current, and wattage, and sets the smart adapter status and ID.
 *
 * Behavior:
 * - For barrel adapters: Reads the adapter type via ADC and sets the status and ID accordingly.
 * - For Type-C PD adapters: Iterates through available PD ports, checks for power source presence,
 *   and sets the adapter's voltage, current, and wattage. It distinguishes between HP and non-HP
 *   adapters (currently always assumes HP due to commented-out code).
 * - Updates the global smart adapter ID with a combination of the detected adapter ID and
 *   suitable adapter ID.
 * - The PD adapter power unit is 0.5W
 *
 * @warning This function uses preprocessor checks for TYPEC_PD_CHARGER and assumes certain
 *          global state and hardware-specific definitions.
 */
void GetSmartAdapterID(void)
{
#if (TYPEC_PD_CHARGER)
	UINT8 i, pd_adp_in = 0;
	UINT8 OFFSET;					/* non-HP PD adapter need +8 */
#endif
	UINT8 Temp_AD_TYPE_ADC;
	u8Adapter_Id = ADP_Oths1;		/* set default is unknown */
#if (TYPEC_PD_CHARGER)

	if (IS_MASK_SET(u8Barrel_Status3, Adp_PowerSource))
	{
#endif
		Temp_AD_TYPE_ADC = (UINT8)(Read_AD_TYPE()/4);
		u8SMART_ADAPTER_STATUS = ADP_WMI_Regular;	/* default normal adapter */
		GetBarrelSmartId(Temp_AD_TYPE_ADC, FALSE);
#if (TYPEC_PD_CHARGER)
	}
	else
	{
		for (i = 0 ; i < PD_PortAll ; i++)
		{
			if (IS_MASK_SET(asPDDataS[i].Status3, Pd_PowerSource))
			{
				pd_adp_in = 1;
				u32PDAdp_Volt = u16PD_SysVoltage;
				u32PDAdp_Curr = u16PD_SysCurrent;
				u16PD_SysWatt = ((u32PDAdp_Volt * u32PDAdp_Curr)/1000);
				//if (asPDDataS[u8_pd_port].SVID != HP_SVID)
				//{
				//	/* Non HP adapter plug in!! */
				//	OFFSET = 8;
				//}
				//else
				//{
				/* HP adapter plug in!! */
				OFFSET = 0;
				//}
			}

			if (pd_adp_in)
			{
				GetPDSmartId(u16PD_SysWatt, OFFSET);
			}
		}

		if (!pd_adp_in)
		{
			u16PD_SysWatt = 0;
		}
	}

	//#else
	//		Temp_AD_TYPE_ADC = (UINT8)(Read_AD_TYPE()/4);
	//		GetBarrelSmartId(Temp_AD_TYPE_ADC,FALSE);
#endif
	u8SMART_ADAPTER_ID = u8Adapter_Id + (u8SUITABLE_ADAPTER_ID << 4);
}

/**
 * @brief Sets the system state to indicate that AC power is online.
 *
 * This function updates power-related flags and variables to reflect that the system
 * is connected to AC power. For AMD platforms, it includes a workaround to ensure
 * the P-State is updated every second by checking and setting the adapter-in flag,
 * updating the system power state, and invoking the APU OCP level method.
 * Regardless of platform, it sets the adapter-in flag and updates the battery
 * power source register to indicate AC is online.
 *
 * Platform-specific behavior:
 * - On AMD platforms, ensures P-State updates and power state transitions.
 *
 * Globals modified:
 * - u8POWER_FLAG1: Adapter-in flag is set.
 * - u8BAT1_PSR: Set to indicate AC is online.
 *
 */
void SetACOnLine(void)
{
#if (PLATFORM_ID == AMD_PLATFORM)

	/* WA : Fix P-State not update every second */
	if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))
	{
		SET_MASK(u8POWER_FLAG1, adapter_in);	/* set default AC IN */
		AmdSetSystemPowerState(PState_ACIn);
		ApuOcpLevelMethod(DPLX_SET_POWER_STATE);
	}

#else

	/* WA : Fix P-State not update every second */
	if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))
	{
		SET_MASK(u8POWER_FLAG1, adapter_in);	/* set default AC IN */
		/* Intel power management of AC in*/
		IntelSetSystemPowerState(PState_ACIn);
	}

#endif
	SET_MASK(u8POWER_FLAG1, adapter_in);		/* set default AC IN */
	u8BAT1_PSR = AC_On_Line;				/* set default AC on line */
}

/**
 * @brief Handles the transition of the system to AC offline state.
 *
 * This function is responsible for updating system flags and states when the AC power is disconnected.
 * - For AMD platforms, it applies a workaround to ensure the P-State is updated every second by:
 *   - Checking if the adapter is currently detected as present.
 *   - Clearing the adapter-in flag and updating the system power state to AC out.
 *   - Adjusting the APU OCP level accordingly.
 * - Regardless of platform, it clears the adapter-in flag and sets the battery power status register
 *   to indicate AC is offline.
 */
void SetACOffLine(void)
{
#if (PLATFORM_ID == AMD_PLATFORM)

	/* WA : Fix P-State not update every second */
	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
	{
		CLEAR_MASK(u8POWER_FLAG1, adapter_in);	/* set default AC IN */
		AmdSetSystemPowerState(PState_ACOut);
		ApuOcpLevelMethod(DPLX_SET_POWER_STATE);
	}

#else

	/* WA : Fix P-State not update every second */
	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
	{
		CLEAR_MASK(u8POWER_FLAG1, adapter_in);	/* set default AC IN */
		/* Intel power management of AC out */
		IntelSetSystemPowerState(PState_ACOut);
	}

#endif
	CLEAR_MASK(u8POWER_FLAG1, adapter_in);		/* report AC absent */
	u8BAT1_PSR = AC_Off_Line;				/* AC off-line */
}

/**
 * @brief Checks the adapter ID and updates system power status accordingly.
 *
 * This function performs the following operations:
 * - Sets the WMI charge mode to a default value.
 * - Retrieves the smart adapter ID.
 * - Checks if the adapter pin is set, indicating an adapter is present.
 *   - If the system adapter is too small, sets the AC offline.
 *   - Otherwise, depending on battery safety support, sets the AC online if safe.
 *   - Sets or clears the smart adapter error flag based on the adapter ID.
 * - If no adapter is detected, sets the AC offline, resets the adapter ID,
 *   clears the smart adapter error flag, and updates the smart adapter ID.
 *
 * @note Some code sections are conditionally compiled based on project-specific macros,
 *       such as HP_BAT_SAFETY_SUPPORT and PECI_SUPPORT.
 */
void CheckAdapterID(void)
{
	u8WMI_CHARGE_MODE = 0x80;
	/* Check Adapter ID support */
	GetSmartAdapterID();

	/* Check System power support */
	//u8SMART_ADAPTER_ID = u8Adapter_Id + 0xC0;
	//u8SMART_ADAPTER_ID = u8Adapter_Id + (u8SUITABLE_ADAPTER_ID & 0xF0);

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
	{
		if (CheckSystemAdpTooSmall())
		{
			SetACOffLine();
		}
		else
		{
#if (HP_BAT_SAFETY_SUPPORT)

			if (IS_MASK_CLEAR(u8BAT1_Safty_Status, SafyChgLock))
			{
				/* set AC ICON to enable */
				SetACOnLine();
			}

#else
			/* set AC ICON to enable */
			SetACOnLine();
#endif
		}

		if ((u8Adapter_Id == ADP_Oths1) || (u8Adapter_Id == ADP_Oths))
		{
			SET_MASK(u8POWER_FLAG2, smart_adp_error);
		}
		else
		{
			CLEAR_MASK(u8POWER_FLAG2, smart_adp_error);
		}
	}
	else
	{
		SetACOffLine();
		u8Adapter_Id = No_ADP;
		u8SMART_ADAPTER_ID &= 0xF0;
		CLEAR_MASK(u8POWER_FLAG2, smart_adp_error);
	}

	/* For OPP 0PA/0P5 project only */
	//#ifdef PECI_SUPPORT
	//	TDP_DefaultSetting();
	//#endif
}

/**
 * @brief Re-detects the adapter ID and manages power state transitions accordingly.
 *
 * This function checks the current adapter and power status, and performs necessary actions
 * such as re-detecting the smart adapter ID, handling learn mode, managing debounce timing,
 * enabling/disabling smart charger configuration, and updating system power state.
 *
 * Re-detect method use to detect 1st and 2nd power source plug and unplug events.
 *
 * Key operations:
 * - Handles learn mode status if enabled (SUP_WA_LEARN_MODE).
 * - If a smart adapter error is detected and the adapter pin is present:
 *   - Calls GetSmartAdapterID() to re-detect the adapter.
 *   - If the system adapter is too small, sets AC offline and triggers a power management event.
 *   - Otherwise, sets AC online.
 *   - Debounces adapter ID changes and enables smart charger configuration after a stable period.
 *   - For AMD platforms, may invoke ApuOcpLevelMethod() if ACPI OS is present.
 * - For systems with TYPEC_PD_CHARGER:
 *   - Switches OCP (Over Current Protection) mode between PD and barrel adapters as needed.
 *   - Clears forced battery discharge if a suitable smart adapter is detected.
 * - Updates the system power state (P-state) after adapter detection, using platform-specific methods.
 *
 * @note This function relies on several global variables and macros for status checks and actions.
 * @note Platform-specific and feature-specific code is conditionally compiled.
 */
void ReDetectAdapterID(void)
{
#ifdef SUP_WA_LEARN_MODE

	if (IS_MASK_SET(u8learn_mode_status,pd_chger_set_learn))
	{
		if (IS_MASK_CLEAR(u8learn_mode_status,pd_chger_set_learn_done))
		{
			return;
		}
	}

#endif

	if (IS_MASK_SET(u8POWER_FLAG2, smart_adp_error) && IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
	{
		GetSmartAdapterID();

		if (CheckSystemAdpTooSmall())
		{
			SetACOffLine();
			ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
			CLEAR_MASK(u8POWER_FLAG2, smart_adp_error);
		}
		else
		{
			SetACOnLine();      /* set AC ICON to enable */
		}

		if ((u8Adapter_Id != ADP_Oths1) && (u8Adapter_Id != ADP_Oths))
		{
			/* Add debounce time 250 * 10 ms = 2.5 s */
			if (u8Adapter_Id == u8Adapter_Id_Last)
			{
				u8ACIn_Delay++;

				if (u8ACIn_Delay >= 250)
				{
					u8ACIn_Delay = 0;
					EnableConfigSmartCharger();
					CLEAR_MASK(u8POWER_FLAG2, smart_adp_error);
#if	(PLATFORM_ID == AMD_PLATFORM)

					if (IS_MASK_SET(u8SYS_MISC1,acpi_os))
					{
						ApuOcpLevelMethod(DPLX_SET_POWER_STATE);
					}

#endif
				}
			}
			else
			{
				u8Adapter_Id_Last = u8Adapter_Id;
				u8ACIn_Delay = 0;
			}
		}

#if (TYPEC_PD_CHARGER)

		if (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PortEnable)
				&& (IS_MASK_SET(asPDDataS[PD_Port1].Status3, Pd_PortEnable) || IS_MASK_SET(asPDDataS[PD_Port2].Status3, Pd_PortEnable)))
		{
			SetPDAdpOcpMode();
		}
		else
		{
			SetBarrelAdpOCP();

			if ((u8SMART_ADAPTER_STATUS == ADP_WMI_Light)
					|| (u8SMART_ADAPTER_STATUS == ADP_WMI_Regular)
					|| (u8SMART_ADAPTER_STATUS == ADP_WMI_Low_Performance))
			{
				/*
				 * clear force_discharge feature after detect power adapter and
				 * the power adapter capacity enough to chargeing battery
				 */
				CLEAR_MASK(u8BAT1_MISC, bat1_force_dischg);
			}
		}

#endif
		/* P-state update after power adapter detected */
#if (PLATFORM_ID == AMD_PLATFORM)
		AmdSetSystemPowerState(PState_ACId);
#else
		IntelSetSystemPowerState(PState_ACId);
#endif
	}
}

/**
 * @brief Determines and sets the PD (Power Delivery) Smart ID based on the given wattage and offset.
 *
 * This function iterates through the WATT_PD_ID_TBL table to find an entry where the provided
 * pd_watt value (multiplied by 2) falls within the lower and upper wattage limits of the table entry.
 * If a match is found, it retrieves the corresponding PD ID, adds the pd_offset to it, and sets the
 * adapter type using SetAdapterType().
 *
 * @param pd_watt   The power delivery wattage value to be checked (UINT8).
 * @param pd_offset The offset to be added to the found PD ID before setting the adapter type (UINT8).
 */
void GetPDSmartId(UINT8 pd_watt, UINT8 pd_offset)
{
	UINT8 index, pd_id;

	for (index = 0; index < (sizeof(WATT_PD_ID_TBL)/sizeof(pPD_ID_DATA)); index++)
	{
		if ((pd_watt >= (WATT_PD_ID_TBL[index].bPDW_Lo_Limit*2))
				&& (pd_watt <= (WATT_PD_ID_TBL[index].bPDW_Hi_Limit*2)))
		{
			pd_id = WATT_PD_ID_TBL[index].bPD_Id;
			SetAdapterType(pd_id+pd_offset);
		}
	}
}

/**
 * @brief Detects the barrel smart ID/type based on ADC value and sets the corresponding adapter parameters.
 *
 * This function iterates through the ADC barrel ID table to find a matching range for the given ADC value.
 * If a match is found:
 *   - If @p is_set_barrel_type is non-zero, it sets the barrel adapter's wattage, voltage, and overcurrent protection.
 *   - Otherwise, it sets the adapter type using the detected ID.
 *
 * @param barrel_adc The ADC value to identify the barrel type.
 * @param is_set_barrel_type Flag indicating whether to set barrel parameters (non-zero) or just the adapter type (zero).
 */
void GetBarrelSmartId(UINT8 barrel_adc, UINT8 is_set_barrel_type)
{
	UINT8 index;

	/* detect barrel id/type via ADC */
	for (index = 0; index < (sizeof(ADC_BARREL_ID_TBL)/sizeof(pBARREL_ID_DATA)); index++)
	{
		if ((barrel_adc >= ADC_BARREL_ID_TBL[index].u8ADC_Lo_Limit)
				&& (barrel_adc <= ADC_BARREL_ID_TBL[index].u8ADC_Hi_Limit))
		{
			if (is_set_barrel_type)
			{
				/* setup barrel watt / voltage / current*/
				SetBarrelAdapterType(ADC_BARREL_ID_TBL[index].u16HpAdp_Watt,
									 ADC_BARREL_ID_TBL[index].u16HpAdp_Volt,
									 ADC_BARREL_ID_TBL[index].u16HpAdp_Ocp);
			}
			else
			{
				/* setup adapter type */
				SetAdapterType(ADC_BARREL_ID_TBL[index].u8HpAdp_Id);
			}

			break;
		}
	}
}

/**
 * @brief Checks if the system adapter is too small during power-on.
 *
 * This function determines whether the currently connected power adapter
 * (either via barrel jack or Type-C PD) provides sufficient wattage for
 * the system requirements based on the adapter ID. It returns a non-zero
 * value if the adapter is considered too small, otherwise returns zero.
 *
 * @return UINT8 Returns 1 if the adapter is too small, 0 otherwise.
 */
UINT8 CheckSystemAdpTooSmall_PWR_ON(void)
{
#if (TYPEC_PD_CHARGER)
	UINT8 resault,ada;
	UINT16 adp_watt = 0;
	resault = 0x00;
	ada = 0;

	if (Read_Barrel_In())
	{
		adp_watt = u16Barrel_Watt;
		ada = 1;
	}
	else
	{
		adp_watt = u16PD_SysWatt;
		ada = 1;
	}

	if (ada)
	{
		switch (u8SUITABLE_ADAPTER_ID)
		{
		case (System_65W):		/* X36 65W */
		case (System_45W):		/* X36 65W */
			if (adp_watt >= (45*2))
			{
				resault = 0;
			}
			else
			{
				resault = 1;
			}

			break;

		case (System_90W):		/* X38 90W */
			if (adp_watt >= (65*2))
			{
				resault = 0;
			}
			else
			{
				resault = 1;
			}

			break;

		case (System_100W):		/* X38C 150W */
			if (adp_watt >= (65*2))
			{
				resault = 0;
			}
			else
			{
				resault = 1;
			}

			break;

		default:
			resault = 0;
			break;
		}
	}

	return resault;
#else

	if (u8SMART_ADAPTER_STATUS >= ADP_WMI_Small)
	{
		return 1;
	}

	return 0;
#endif
}

/**
 * According HP spec "HPQ_Consumer_Smart_Adapter_ID_Detection_Specification_Rev_0.6(official)"
 *
 *  3.4.Small Smart Adapter Range
 *
 * Platform and small smart adapter with this combination is able to charge battery
 * in power off (S4/ S5) and sleep (S3) mode, but power on notebook from battery
 * pack when original notebook is off.
 *
 * @brief Checks if the system adapter (barrel or Type-C PD) is too small for the current system state and requirements.
 *
 * This function determines whether the currently connected power adapter (either barrel or Type-C PD charger)
 * provides sufficient power for the system, based on the system's power state and the required adapter wattage.
 * It evaluates the adapter's wattage against predefined thresholds for different system power states (S0, S3, S4, S5, DS5)
 * and suitable adapter IDs (e.g., 45W, 65W, 90W, 100W, 150W, 230W).
 *
 * @return UINT8
 *         - 1: The adapter is too small for the current system requirements.
 *         - 0: The adapter is sufficient or not present, or the system is in a low-power state where adapter size is not critical.
 *
 * @note
 * - The function handles both barrel and Type-C PD adapters, depending on the build configuration.
 * - For Type-C PD, it checks all available PD ports.
 * - The function uses several macros and external variables to determine system state and adapter characteristics.
 * - The thresholds for sufficient wattage may vary depending on system state and adapter type.
 */
UINT8 CheckSystemAdpTooSmall(void)
{
#if (TYPEC_PD_CHARGER)
	BYTE u8_pd_port;

	//if (IS_MASK_SET(u8Barrel_Status3, Adp_PortEnable))		/* Barrel adapter plug in */
	if (IS_MASK_SET(u8Barrel_Status3, Adp_PowerSource))		/* Barrel adapter plug in */
	{
		if (SystemIsS0)
		{
			switch (u8SUITABLE_ADAPTER_ID)
			{
			case (System_45W):
				if (u16Barrel_Watt >= (25*2))
				{
					return 0;
				}
				else
				{
					return 1;
				}

				break;

			case (System_65W):
				if (u16Barrel_Watt >= (45*2))
				{
					return 0;
				}
				else
				{
					return 1;
				}

				break;

			case (System_150W):
				if (u16Barrel_Watt >= (65*2))
				{
					return 0;
				}
				else
				{
					return 1;
				}

				break;

			case (System_200W):
				if (u16Barrel_Watt >= (120*2))
				{
					return 0;
				}
				else
				{
					return 1;
				}

				break;

			case (System_230W):
				if (u16Barrel_Watt >= (135*2))
				{
					return 0;
				}
				else
				{
					return 1;
				}

				break;

			case (System_280W):
				if (u16Barrel_Watt >= (150*2))
				{
					return 0;
				}
				else
				{
					return 1;
				}

				break;

			default:
				break;
			}
		}
		else if (SystemIsS3 || SystemIsS4 || SystemIsS5 || SystemIsDS5 || (u8System_Pwr_State == SYSTEM_S5_S0))
		{
			return 0;
		}

		return 0;
	}

	for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
	{
		if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3, Pd_PowerSource))
		{
			if (SystemIsS0)
			{
				switch (u8SUITABLE_ADAPTER_ID)
				{
				case (System_45W):
#ifdef HYBRID_CHARGER_VOLT_LIMIT
					if ((u16PD_SysVoltage >= 300) && (u16PD_SysWatt >= (30*2)))
#else
					if (u16PD_SysWatt >= (30*2))
#endif
					{
						return 0;
					}
					else
					{
						return 1;
					}

					break;

				case (System_65W):
#ifdef SUP_25C1_PD_MSG_25W
					if (u16PD_SysWatt >= (25*2))
#else
#ifdef HYBRID_CHARGER_VOLT_LIMIT
					if ((u16PD_SysVoltage >= 300) && (u16PD_SysWatt >= (45*2)))
#else
					if (u16PD_SysWatt >= (45*2))
#endif
#endif
					{
						return 0;
					}
					else
					{
						return 1;
					}

					break;

				case (System_90W):
				case (System_100W):
#ifdef SUP_20W_PD_ADP
					if (u16PD_SysWatt >= (20*2))
#else
#ifdef HYBRID_CHARGER_VOLT_LIMIT
					if ((u16PD_SysVoltage >= 300) && (u16PD_SysWatt >= (65*2)))
#else
					if (u16PD_SysWatt >= (65*2))
#endif
#endif
					{
						return 0;
					}
					else
					{
						return 1;
					}

					break;

				case (System_150W):
					if (u16PD_SysWatt >= (65*2))
					{
						return 0;
					}
					else
					{
						return 1;
					}

					break;

				case (System_200W):
					if (u16PD_SysWatt >= (65*2))
					{
						return 0;
					}
					else
					{
						return 1;
					}

					break;

				case (System_230W):
					if (u16PD_SysWatt >= (K_TYPEC_ADAPTER_MIN))
					{
						return 0;
					}
					else
					{
						return 1;
					}

					break;

				case (System_280W):
					if (u16PD_SysWatt >= (90*2))
					{
						return 0;
					}
					else
					{
						return 1;
					}

					break;

				default:
					break;
				}

				return 1;
			}
			else if (SystemIsS3 || SystemIsS4 || SystemIsS5 || SystemIsDS5 || (u8System_Pwr_State == SYSTEM_S5_S0))
			{
				switch (u8SUITABLE_ADAPTER_ID)
				{
				case (System_45W):
				case (System_65W):
#ifdef HYBRID_CHARGER_VOLT_LIMIT
					if ((u16PD_SysVoltage >= 300) && (u16PD_SysWatt != 0))
#else
					if (u16PD_SysWatt >= (45*2))
#endif
					{
						return 0;
					}
					else
					{
						return 1;
					}

					break;

				case (System_90W):
				case (System_100W):
#ifdef HYBRID_CHARGER_VOLT_LIMIT
					if ((u16PD_SysVoltage >= 300) && (u16PD_SysWatt != 0))
#else
					if (u16PD_SysWatt >= (45*2))
#endif
					{
						return 0;
					}
					else
					{
						return 1;
					}

					break;

				case (System_150W):
				case (System_200W):
				case (System_230W):
				case (System_280W):
					if (u16PD_SysWatt >= (15*2))
					{
						return 0;
					}
					else
					{
						return 1;
					}

					break;

				default:
					break;
				}

				return 1;
			}

			return 0;
		}
	}

#else

	/* Barreal Only */
	if (u8SMART_ADAPTER_STATUS >= ADP_WMI_Small)
	{
		if ((u8Adapter_Id == ADP_Oths1) || (u8Adapter_Id == ADP_Oths))
		{
			return 0;
		}
		else
		{
			if ((SystemIsS3) || (SystemIsS4) || (SystemIsS5) || (SystemIsDS5))
			{
				return 0;
			}
			else
			{
				return 1;
			}
		}
	}

#endif
	return 0;
}

