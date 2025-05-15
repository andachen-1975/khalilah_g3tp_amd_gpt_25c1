/*
 * TITLE: OEM_CSMODE.C - connect standby function code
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
#define DEBUG_MODEM_STANDBY		FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_MODEM_STANDBY)
	#define ECMS_RamDebug(x)     	RamDebug(x)
#else
	#define ECMS_RamDebug(x)     	{}
#endif

#ifdef HP_CONNECTEDSTANDBY

/*
 * The hook function of EC send runtime sci to BIOS to wake up from CS.
 * For CS feature use.
 */
void Hook_ECCSModeExitNotify(void)
{
	/*
	 * Send runtime SCI to wake
	 */
	//Hook_SCION();
	//WNCKR = 0x00;               // Delay 15.26 us
	//WNCKR = 0x00;               // Delay 15.26 us
	//Hook_SCIOFF();
	ACPI_Gen_Int(ACPI_CMD_SCI);
}



/*
 * The hook function of EC prepare to enter idle mode.
 * For OEM feature use.
 */
UINT8 Hook_ECCheckWakeSource(void)
{
	UINT8 WakeFlg = FALSE;

	if (u16EC_CS_WAKE_SOURCE & 0x7FFF)
	{
		WakeFlg = TRUE;
	}

	if (IS_MASK_SET(PM2STS, P_IBF))
	{
		/* 68/6C input buffer full */
		F_Service_PCI3 = 1;
		WakeFlg = TRUE;
	}
	else if (IS_MASK_SET(PM1STS, P_IBF))
	{
		/* 62/66 input buffer full */
		F_Service_PCI2 = 1;
		WakeFlg = TRUE;
	}

	return WakeFlg;
}

/*
 * The hook function of checking EC can enter any power down mode or not.
 * For OEM feature use.
 *
 * return :
 *      "EC_PD_Idle"        EC can enter idle mode
 *      "EC_PD_DeepDoze"    EC can enter deep doze mode
 *      "EC_PD_DeepSleep"   EC can enter deep sleep mode
 *      "EC_PD_Normal"      EC no power down mode
 *
 */
UINT8 Hook_ECAllowPowerDownMode(void)
{
	UINT8 ECLastPDMode;
	ECLastPDMode = EC_PD_Normal;    /* Pre-set normal mode */
	/*
	 * To add OEM feature condition for Idle / deep doze / deep sleep
	 */
#if (HP_INTEL_FAN_POLICY_25C1)

	if ((u8HOST_CS_FLAG && u8CS_INTERNAL_FLAG)
			/*
			 * modified for may enter Doze when EC WRST
			 */
			&& IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in)
			&& ((u16Target_RPM1 == 0) && (u8Fan1_Value == 0))
			&& ((u16Target_RPM2 == 0) && (u8Fan2_Value == 0))
#if (IR_SENSOR_SUPPORT && IR_SENSOR_SLEEP_SUPPORT)
			&& (!u8IR_Debounce2)
#endif
			&& IS_MASK_CLEAR(u8BAT1_STATUS, bat_low))
#else
	if ((u8HOST_CS_FLAG && u8CS_INTERNAL_FLAG)
			/*
			 * modified for may enter Doze when EC WRST
			 */
			&& IS_MASK_CLEAR(u8BAT1_CHARGE_STATUS,bat_incharge)
#if (IR_SENSOR_SUPPORT && IR_SENSOR_SLEEP_SUPPORT)
			&& (!u8IR_Debounce2)
#endif
			&& IS_MASK_CLEAR(u8BAT1_STATUS,bat_low))
#endif
	{
		ECLastPDMode = EC_PD_DeepDoze;
	}
	else
	{
		/* set normal mode */
		ECLastPDMode = EC_PD_Normal;
	}

#if (TYPEC_PD_SUPPORT)

	if (Is_Pd_Processing(PD_PortAll))
	{
		/* set normal mode */
		ECLastPDMode = EC_PD_Normal;
	}

#endif

	if (ECLastPDMode != EC_PD_Normal)
	{
		/*
		 * To set externel timer2 for period wake up EC from power down mode here.
		 */
		SetPeriodWakeUpTimerForPDMode(EC_PD_RemainDuration, EC_PD_KeepWakeDuration);
	}

	return (ECLastPDMode);
}

/*  After "xSec_delay" , OEM feature allow firmware enter power down mode
 *  xSec_delay : The time of EC work in normal mode and wait enter deep doze
 *  u8OEMDelay_PowerDownMode : The time same as xSec_delay and the timebase is
 *  500ms follow "ECPowerDownModeManager"
 *
 *  - xSec_delay : time based is 1 sec.
 *  - u8OEMDelay_PowerDownMode : the time based is 500ms
 *
 */
void Hook_OEMDelayPowerDownMode(UINT8 xSec_delay)
{
	WORD tmpTime = xSec_delay*2;

	if ((tmpTime > u8OEMDelay_PowerDownMode) || (tmpTime = 0x00))
	{
		u8OEMDelay_PowerDownMode = tmpTime;
	}
}


/*
 * The hook function of setting externel timer 3 for period wake up EC from power down mode.
 * For OEM feature use.
 *
 * period : The time is EC work in deep doze mode and setup in ET3 before enter deep doze
 * keepwakeuptime : The time is EC work in mormal mode and timeout to enter deep doze
 *
 *  parameter :
 *  	period : 0          --> disable externel timer. No period wake up EC from power down mode.
 *               1 ~ 120    --> wake up EC per 1 ~ 120 seconds.
 *               Other      --> wake up EC per 120 seconds.
 *               Time based is 1 second.
 *
 *      keepwakeuptime : 0 ~ 65536
 *               Time based is 1 second.
 */
void SetPeriodWakeUpTimerForPDMode(UINT8 period, UINT8 keepwakeuptime)
{
	if (period > 120)
	{
		u8ECPowerDown_PeriodWakeUpTime = 120;
	}
	else
	{
		u8ECPowerDown_PeriodWakeUpTime = period;
	}

	Hook_OEMDelayPowerDownMode(keepwakeuptime);
}

/*
 * EC power down mode manager :
 * 		Management EC power down mode
 *  	Doze/Deep Doze/Sleep mode
 */
void ECPowerDownModeManager(void)
{
	UINT8 NewPDMode;
	/* EC normal/idle/deep doze/deep sleep mode. */
	NewPDMode = ECAllowPowerDownMode();
	/* EC enter normal/idle/deep doze/deep sleep mode. */
	ECPowerDownModeSelection(NewPDMode);
}

/*
 * Finel check kernel code can enter which power down mode.
 *
 * -EC_KernelEventClear : Kernel code no timer event pending
 * -EC_KernelEventPending : Timer event pending of kernel code
 */
UINT8 KernelEnterPowerDownMode(void)
{
	if (IS_MASK_SET(KBHISR, IBF) || IS_MASK_SET(PM1STS, P_IBF)
			//		||IS_MASK_SET(PSSTS3, TDS) || IS_MASK_SET(PSSTS2, TDS)
			||IS_MASK_SET(PSSTS1, TDS)||Read_NBSW())
	{
		if (IS_MASK_SET(PM1STS, P_IBF))
		{
			F_Service_PCI2=1;
		}

		return (EC_KernelEventPending);
	}
	else
	{
		return (EC_KernelEventClear);
	}
}



/*
 * The EC enter deep doze mode.
 */
void ECEnterDeepDozeMode(void)
{
	if (KernelEnterPowerDownMode() == EC_KernelEventPending)
	{
		EnableAllInterrupt();
	}
	else
	{
#if (IR_SENSOR_SUPPORT && IR_SENSOR_SLEEP_SUPPORT)

		if (IS_MASK_CLEAR(u8IR_Sensor_Ctrl, IRSleep))
		{
			Oem_SetOtiIRSleep();
		}

#endif
		ECPrepareEnterDeepDozeMode();
#if (EXT3_WAKE_SUPPORT)
		ECPowerDownEnableExternalTimer3();
#endif
		u8ECPowerDown_CurrentMode = EC_PD_DeepDoze;

		if (IS_MASK_SET(PM1STS, P_IBF))
		{
			F_Service_PCI2=1;
		}

#if (ESPI_INTERFACE_SUPPORT)
		else if (IS_MASK_CLEAR(GPDMRM, ESPI_CS_PIN))
		{
		}

#endif /* (ESPI_INTERFACE_SUPPORT) */
		else
		{
			do
			{
				PowerM_DeepDoze();		/* enter deep doze mode */
				_nop_();
				_nop_();
				_nop_();
				_nop_();
				_nop_();
				_nop_();
				_nop_();
				_nop_();
			}
			while (((!u16EC_CS_WAKE_SOURCE)
					&&(IS_MASK_CLEAR(PM1STS, P_IBF))
					&& (IS_MASK_CLEAR(PM2STS, P_IBF)))
					&&(u8HOST_CS_FLAG));
		}

		PLLCTRL = 1;                /* restore to default */
		ECExitDeepDozeMode();
		ReEnableExtTimer2();		/* WA */
		u8ECPowerDown_CurrentMode = EC_PD_Normal;
	}
}



/*
 * The EC power down mode selection
 *
 * - "EC_PD_Idle"        EC enter idle mode
 * - "EC_PD_DeepDoze"    EC enter deep doze mode
 * - "EC_PD_DeepSleep"   EC enter deep sleep mode
 */
void ECPowerDownModeSelection(UINT8 PDMode)
{
	if (PDMode == EC_PD_DeepDoze)
	{
		ECEnterDeepDozeMode();
		u8Cs_Exit_SyncRTC = 20;

		if (Hook_ECCheckWakeSource())
		{
			Hook_ECCSModeExitNotify();
		}

		CsTimer1msCounter = 0;
		CsTimer5msCounter = 0;
	}
}

/*
 * After "x10ms_delay" x 1 sec, kernel allow firmware enter power down mode
 *  Note : time based is 1 sec.
 */
void KernelDelayPowerDownMode(UINT8 x1sec_delay)
{
	if ((x1sec_delay > u8KernelDelay_PowerDownMode) || (x1sec_delay = 0x00))
	{
		u8KernelDelay_PowerDownMode = x1sec_delay;
	}
}

/* To check kernel code can enter which power down mode.
 *
 * -EC_KernelEventClear : Kernel code no timer event pending
 * -EC_KernelEventPending : Timer event pending of kernel code
 */
UINT8 KernelTimerEventPending(void)
{
	UINT8 eventpending;
	F_Service_MS_1=0;      		/* F_Service_MS_1 */
	F_Service_Low_LV=0;    		/* F_Service_Low_LV */
#ifdef SMBUS_CENTER_SUPPORT

	if (CheckEventPending() || (CheckSMBusNeedService() == SMBus_NeedService))
#else
	if (CheckEventPending())
#endif /* (SMBUS_CENTER_SUPPORT) */
	{
		eventpending = 0x01;
	}
	else if (Read_NBSW())
	{
		/*
		 * Check if NBpower button is assert low,
		 * that let system did NOT enter deep doze mode!!
		 */
		eventpending = 0x01;
	}
	else
	{
		eventpending = 0x00;

		/* Keyboard buffer */
		if (scan.kbf_tail != scan.kbf_head)
		{
			eventpending++;
		}

		/* PS2 interface data pending */
		if (MSPending == 0x33)
		{
			eventpending++;
		}

		/* EC scaning internel keyboard */
		if (Timer_A.fbit.TMR_SCAN != 0)
		{
			eventpending++;
		}

		/* PS/2 device plug */
		if (AUXInactiveCounter != 0x00)
		{
			eventpending++;
		}

		/* PS/2 device pending */
		if (IS_MASK_SET(PSSTS1, SS)
				//			|| IS_MASK_SET(PSSTS2, SS) || IS_MASK_SET(PSSTS3, SS)
		   )
		{
			eventpending++;
		}

		/* KBC 8042/ACPI interface */
		if (IS_MASK_SET(KBHISR, IBF) || IS_MASK_SET(PM1STS, P_IBF))
		{
			eventpending++;
		}
	}

	/*
	 * no event pending
	 */
	if (eventpending == 0x00)
	{
		if (u8KernelDelay_PowerDownMode != 0x00)
		{
			u8KernelDelay_PowerDownMode--;
		}

		if (u8OEMDelay_PowerDownMode != 0x00)
		{
			u8OEMDelay_PowerDownMode--;
		}

		if ((u8KernelDelay_PowerDownMode == 0x00) && (u8OEMDelay_PowerDownMode == 0x00))
		{
			return (EC_KernelEventClear);
		}
		else
		{
			return (EC_KernelEventPending);
		}
	}
	else
	{
		return (EC_KernelEventPending);
	}
}

/*
 * To check EC can enter any power down mode or not.
 *      "EC_PD_Idle"        EC can enter idle mode
 *      "EC_PD_DeepDoze"    EC can enter deep doze mode
 *      "EC_PD_DeepSleep"   EC can enter deep sleep mode
 *      "EC_PD_Normal"      EC no power down mode
 */

UINT8 ECAllowPowerDownMode(void)
{
	UINT8 PDMode;
	/* Pre-set normal mode */
	PDMode = EC_PD_Normal;

	if (KernelTimerEventPending() == EC_KernelEventClear)
	{
		/* If no kernel event pending
		 * Hook function of checking power down condition.
		 */
		PDMode = Hook_ECAllowPowerDownMode();
	}
	else
	{
		/* kernel doesn't allow EC enter power down mode. */
	}

	return (PDMode);
}

/*
 * The EC prepare to enter deep doze mode.
 */
void ECPrepareEnterDeepDozeMode(void)
{
	DisableAllInterrupt();
	IER0=0x00;
	IER1=0x00;
	IER2=0x00;
	IER3=0x00;
	IER4=0x00;
	u16EC_CS_WAKE_SOURCE = 0;
#if (EC_EXTWD_SUPPORT)
	DisableExternalWDT();
#endif
	DisableAdcChannel();
	//DACPDREG=0x3F;
	CGCTRL1R = 0xBF;
	CGCTRL2R = 0xFF;
	CGCTRL3R = 0xFF;
	EnablePowerButtonWakeEvent();
	EnableACINWakeEvent();
	EnableADPINWakeEvent();
	EnableLidWakeEvent();
	EnableIKBWakeEvent();
	EnableITPDWakeEvent();
	EnableSLP_S3WakeEvent();
	EnableSLP_S4WakeEvent();
	EnableHWPGWakeEvent();
#if (HP_X360_MODEL)
	Enable_WakeFromDisableKB();
#endif
#if (TYPEC_PD_SUPPORT)
	EnablePD1AlertWakeEvent();
#endif
#if (LPCRST_WUI4_Support)
	Disable_WUI4();
#endif
#if (PLTRST_WUI63_Support)
	Disable_WUI63();
#endif
	Enable_HostAccess_Wake();
#if ((IO8013_SUPPORT) || (IO830x_SUPPORT))

	if (IS_MASK_SET(u8IO_Status, IO_InitOK))
	{
		EnableIOExtenderWakeEevnt();
	}

#endif
	/* clear wakeup status */
	WUESR1 = 0xFF;
	WUESR2 = 0xFF;
	WUESR3 = 0xFF;
	WUESR4 = 0xFF;
	WUESR6 = 0xFF;
	WUESR7 = 0xFF;
	WUESR8 = 0xFF;
	WUESR9 = 0xFF;
	WUESR10 = 0xFF;
	WUESR11 = 0xFF;
	WUESR12 = 0xFF;
	WUESR13 = 0xFF;
	WUESR14 = 0xFF;
}

/*
 * The EC exit deep doze mode.
 */
void ECExitDeepDozeMode(void)
{
	WUENR1 = 0x00;
	//WUENR2 = 0x00;
	WUENR3 = 0x00;
	WUENR4 = 0x00;
	//WUENR6 = 0x00;
	//WUENR7 = 0x00;
	//WUENR8 = 0x00;
	//WUENR9 = 0x00;
	IER0=0x00;
	IER1=0x00;
	IER2=0x00;
	IER3=0x00;
	IER4=0x00;
	IER6=0x00;
#if (EC_RTC_TIMER_SUPPORT)
	/* Enable external timer 2 interrupt */
	SET_MASK(IER7, Int_ET2Intr);
#else
	IER7=0x00;
#endif
	IER8=0x00;
	IER9=0x00;
	IER10 = 0x00;
	IER11 = 0x00;
	/* clear wakeup status */
	WUESR1 = 0xFF;
	WUESR2 = 0xFF;
	WUESR3 = 0xFF;
	WUESR4 = 0xFF;
	WUESR6 = 0xFF;
	WUESR7 = 0xFF;
	WUESR8 = 0xFF;
	WUESR9 = 0xFF;
	Disable_HostAccess_Wake();
	/*
	 * Disable external timer 1 interrupt
	 */
#if (EXT3_WAKE_SUPPORT)
	DisableExternalTimer3();
#endif
	DisablePowerButtonWakeEvent();
	DisableACINWakeEvent();
	DisableADPINWakeEvent();
	DisableLidWakeEvent();
	DisableITPDWakeEvent();
	DisableIKBWakeEvent();
	DisableSLP_S3WakeEvent();
	DisableSLP_S4WakeEvent();
	DisableHWPGWakeEvent();
#if (HP_X360_MODEL)
	Disable_WakeFromDisableKB();
#endif
#if ((IO8013_SUPPORT) || (IO830x_SUPPORT))

	if (IS_MASK_SET(u8IO_Status, IO_InitOK))
	{
		DisableIOExtenderWakeEevnt();
	}

#endif
#if (TYPEC_PD_SUPPORT)
	DisablePD1AlertWakeEvent();
#endif
#if (LPCRST_WUI4_Support)
	Enable_WUI4();
#endif
#if (PLTRST_WUI63_Support)
	Enable_WUI63();
#endif
#if (EC_ADC_SUPPORT)
	EnableAdcChannel(); 	/* enable ADC */
	//DACPDREG=0x00;          /* disable DAC */
#endif
	Enable_Any_Key_Irq();   /* Enable Keyboard */
	Init_Timers();
	//  Bat1DataManager();
#ifdef KB_HW_KeyScan

	if (IS_MASK_SET(SDSR, SDV))
	{
		F_Service_KEY = 1;
	}

#endif
#if (EC_EXTWD_SUPPORT)
	EnableExternalWDT();
#endif
	CGCTRL1R = 000;
	CGCTRL2R = 0x00;
	CGCTRL3R = 0x00;
}

/*
 * To enable external timer 1 for period wake up EC from power down mode.
 */
void ECPowerDownEnableExternalTimer3(void)
{
	UINT32 timersetting;

	if (u8ECPowerDown_PeriodWakeUpTime!=0x00)
	{
		timersetting = (UINT32)(u8ECPowerDown_PeriodWakeUpTime*32);
		InitExternalTimer3(timersetting);
	}

	ExternalTimerIRQ = 0;
}

/*
 * The CS User Absent mode is the connect standby mode state between EC standard mode
 * and Pervasive idle (< 5mW).
 * When system in CS User Absent mode
 * - User is absent
 * - OS in CS mode
 * - CPU in C10
 * - Peripheral in D3
 */
void CS_User_Absent(void)
{
	if (SystemIsS0)
	{
		switch (u8CS_ABSENT_STATUS)
		{
		case 0x00:
			/*
			 * EC Standard operation
			 */
#ifdef SUP_KB_LED_OFF_ONLY_INTO_MS
			if (u8HOST_CS_FLAG)
#endif
			{
				if (IS_MASK_CLEAR(u8HP_WMI0,sys_screen_on) && IS_MASK_SET(u8SYS_MISC1,acpi_os))
				{
					if (u16PanelOff_LEDOff_Time!=0)
					{
						u16PanelOff_LEDOff_Time--;
						break;
					}

					if (u16PanelOff_LEDOff_Time==0)
					{
						SET_MASK(u8KBLed_Event, CS_Leave_LED);
						CLEAR_MASK(u8KBLed_Event, TP_work_onoff);
						NUMLED_OFF();
						CAPLED_OFF();
						TP_LED_OFF();
						FNLK_LED_OFF();
						EnterKBLedOffState();
#ifdef SUP_KB_LED_PWR
						KB_LED_PWR_OFF();
#endif
#if (PROJECT_PLATFORM == ENVY_PTL_UMA)
						PM_PWRDN_ON();
#endif
					}
				}

				if (u8HOST_CS_FLAG)
				{
					if ((u8CPU_RTL_TEMP > EC_CSTEMP_CRITICAL_1))
					{
						return;
					}

#if 0	// NEED TO CHECK
					// Clear CPU/IR average buffer index, to avoid fan active after resume.
					bTemp8SIndex = 0;
					CPU_8S_Temp = 0;
					CPU_16S_Temp = 0;
					CPU_64S_Temp = 0;
					u8CPU_TEMP = 0;
#if (IR_SENSOR_SUPPORT)
					u8IR_8S_Index = 0;
					u8IR_8S_Temp = 0;
					u8IR_SENSOR_TEMP = 0;
#endif
#endif
					u8CS_ABSENT_STATUS = 0x01;
					u16CS_Wait_Thermal_Ready = 600;		/* Delay 3s for wait thermal table ready */
#if (HP_INTEL_FAN_POLICY_25C1)
#if (HP_GAMING_MODEL)
					u8HP_OGH_FLAG = 0;
					u8MISC_FLAG1 = 0;
					u8SET_FAN1_PWM = 0xFF;
					u8SET_FAN2_PWM = 0xFF;
					u8HP_OGH_TIMER = 0;
#endif
#if (IR_SENSOR_SUPPORT)
					u8Thermal_Id_Last = u8Thermal_Id;
					u8Thermal_Id = Use_Thermistor;		/* change to select board sensor */
					InitThermalTable1();
					InitThermalTable2();
#endif
#else
					Fan1FullOff();
					Fan2FullOff();
#endif
					SET_MASK(u8KBLed_Event, CS_Leave_LED);
					CLEAR_MASK(u8KBLed_Event, TP_work_onoff);
					NUMLED_OFF();
					CAPLED_OFF();
					TP_LED_OFF();
					FNLK_LED_OFF();
					EnterKBLedOffState();
#if (SUPER_KB_SUPPORT)

					if (IS_MASK_CLEAR(u8EVENT_STATUS,evt_lid))
					{
						LED_DimmingMode_Enable();
					}
					else
					{
						LED_DimmingMode_Disable();
						PWRLED1_OFF();
					}

#else
					/* Power LED at the outside of keyboard */
					/* Always dimming due to LED outside of keyboard */
					LED_DimmingMode_Enable();
#endif
#if (TYPEC_PD_SUPPORT)
					oem_pd_S0ToS0iX();
#endif
				}
			}

			break;

		case 0x01:
			if (u16CS_Wait_Thermal_Ready)
			{
				if (--u16CS_Wait_Thermal_Ready)
				{
					return;
				}
			}

			/*
			 * User Absent
			 */
			if (u8HOST_CS_FLAG)
			{
				if ((u8CPU_RTL_TEMP < EC_CSTEMP_CRITICAL_1)
						&& (u8THERMISTOR1_TEMP < EC_TM6_CSTEMP_CRITICAL_1))
				{
					u8CS_INTERNAL_FLAG = TRUE;
					u8CS_ABSENT_STATUS = 0x02;
				}
			}
			else
			{
				/*
				 * Host back to Normal S0
				 */
				u8CS_ABSENT_STATUS = 0x00;
				u8CS_INTERNAL_FLAG = FALSE;
#if (HP_INTEL_FAN_POLICY_25C1)
#if (IR_SENSOR_SUPPORT)
				u8Thermal_Id = u8Thermal_Id_Last;
				InitThermalTable1();
				InitThermalTable2();
#endif
#endif
			}

			break;

		case 0x02:

			/*
			 * EC Pervasive Idle
			 */
			if (u8HOST_CS_FLAG)
			{
				if (u8CS_INTERNAL_FLAG)
				{
#if (HP_INTEL_FAN_POLICY_25C1)

					if ((u8CPU_RTL_TEMP > EC_CSTEMP_CRITICAL)
							|| (u8THERMISTOR1_TEMP > EC_TM6_CSTEMP_CRITICAL))
#else
					if (u8CPU_RTL_TEMP > EC_CSTEMP_CRITICAL)
#endif
					{
						u8CS_INTERNAL_FLAG = FALSE;
						u8CS_ABSENT_STATUS = 0x01;
#if (HP_INTEL_FAN_POLICY_25C1)
						ExternalTimerIRQ = 0x00;
#endif
					}
				}
				else
				{
					/* Wake source to notify host */
					u8CS_INTERNAL_FLAG = TRUE;
				}
			}
			else
			{
				/* Host back to Normal S0 */
				u8CS_INTERNAL_FLAG = FALSE;
				u8CS_ABSENT_STATUS = 0x00;
#if (HP_INTEL_FAN_POLICY_25C1)
#if (IR_SENSOR_SUPPORT)
				u8Thermal_Id = u8Thermal_Id_Last;
				InitThermalTable1();
				InitThermalTable2();
#endif
#endif
			}

			break;

		default:
			break;
		}
	}
	else
	{
		u8CS_ABSENT_STATUS = 0;
		u8CS_INTERNAL_FLAG = FALSE;
		u8HOST_CS_FLAG = FALSE;
	}
}

/*
 *
 */
void ChkCsExitVar(void)		// NEED TO CHECK DDS PWM
{
	if (IS_MASK_SET(u8FACTORY_LED_TEST1, factory_led_mode))
	{
		/* For factory LED test */
		return;
	}

	if (SystemIsS0)
	{
		/* Check non-CS mode, clamshell mode, docking, display ON */
		if ((!u8Cs_Entry_LedOff)
				&& (!u8HOST_CS_FLAG)
				&& IS_MASK_SET(u8HP_WMI0, sys_screen_on)				/* screen on */
				&& IS_MASK_CLEAR(u8EVENT_STATUS, evt_lid) 				/* lid on */
				&& IS_MASK_CLEAR(u8KBTP_MISC2, kb_disable_by_sensor))	/* clamshell mode */
		{
			TurnOnAllLED();
#if (PROJECT_PLATFORM == ENVY_PTL_UMA)
			PM_PWRDN_OFF();
#endif
		}

		if ((!u8Cs_Entry_LedOff) && (!u8HOST_CS_FLAG))
		{
#if (TYPEC_PD_SUPPORT)
			oem_pd_S0iXToS0();
#endif
		}
	}
}



void service_CsSpecial500ms()
{
	ECPowerDownModeManager();
	//Hook_WOT_ScanCode();
}

void service_CsSpecial50ms()
{
#if (HP_INTEL_FAN_POLICY_25C1)
#if (EC_ADC_SUPPORT)
	ScanAdcFixChannel1();
	ScanAdcFixChannel2();
#endif
#endif
#if (IR_SENSOR_SUPPORT && IR_SENSOR_SLEEP_SUPPORT)

	if (u8IR_Debounce2)
	{
		u8IR_Debounce2--;
	}

#endif
	CS_User_Absent();
	//Read Battery Info
	ReadBatInCs();
#if (TYPEC_PD_SUPPORT)

	if (IS_PD1_IRQ_ASSERT()||IS_PD2_IRQ_ASSERT())
	{
		ExternalTimerIRQ = 0;
	}

#endif
}

void service_CsSpecial1000ms()
{
#if (HP_INTEL_FAN_POLICY_25C1)
#if (EC_THERMISTOR_SUPPORT)
	/* read thermistor1 temp */
	Thermistor1_ADC();
	/* read thermistor2 temp */
	Thermistor2_ADC();
	/* read thermistor3 temp */
	Thermistor3_ADC();
#endif
#endif

	//Read CPU TEMP
	if (IS_MASK_CLEAR(u8RTM_EVENT,cpu_hot_to_s4)
			&& IS_MASK_CLEAR(u8RTM_EVENT,bat_hot_to_s4)
			&& IS_MASK_CLEAR(u8RTM_EVENT,stop_smbus)
			&& IS_MASK_CLEAR(u8SYS_MISC1,local_hot_to_s4))
	{
#ifdef PECI_SUPPORT
#if (PECI_RD_CPU_TEMP)

		if (u16PECI_Task_Time==0x00
				//	&& IS_MASK_CLEAR(u8KBLed_Event, CS_Stop_PECI)
		   )
		{
			if (u8CPU_TjMax==0x00)		  // Need to read CPU Tjmax
			{
				PECI_ReadCPUTJMAX();

				if (u8CPU_TjMax)
				{
#if (AC_TURBO_ALGORITHM)
					SetPECIPowerCtrlStep(PECI_Step_Start);
#endif
				}
			}
			else
			{
				PECI_ReadCPUTemp(); 	// Use PECI interface to read cpu temperature
			}
		}

#endif
#endif
	}

	//#if 0
	BTP_Function();     // battery trip point function
	//#endif
}



void service_CsSpecial1ms(void)
{
	CsTimer1msCounter++;

	if (CsTimer1msCounter>=10)
	{
		CsTimer1msCounter = 0x00;
	}

#ifdef PWRSW_8S_HWRST_SUPPORT
	/* monitor LID_EC pin if low, it mean's LID is close
	 * that need disable HW power button WDT to avoid power button to reset system!! */
#if (DISABLE_PWRBTNRST_BY_LID)

	if (Read_LID())
	{
		SET_MASK(GCR9, BIT2);	/* reset PWSW1EN2 */
	}

#endif
#endif
	SystemStateManager();       // System Power Control
#if (EC_EXTWD_SUPPORT)
	ResetExternalWDT();
#endif

	if (SystemNotS0)
	{
		u8HOST_CS_FLAG = FALSE;
		ExternalTimerIRQ = 0;
		return;
	}
	else
	{
#if (IO830x_SUPPORT)
		IOExtender_Service(); // 1ms
#endif
	}

	EventManager(CsTimer1msCounter);      // Polling system event

	if ((CsTimer1msCounter%5)==0x00)
	{
		CsTimer5msCounter++;

		if ((CsTimer5msCounter%10)==0) 	// 50 ms
		{
			service_CsSpecial50ms();
		}

		if ((CsTimer5msCounter%100)==0)	// 500 ms
		{
			service_CsSpecial500ms();
		}

		if ((CsTimer5msCounter>=200))
		{
			service_CsSpecial1000ms();
			CsTimer5msCounter = 0x00;
		}
	}
}
#endif

