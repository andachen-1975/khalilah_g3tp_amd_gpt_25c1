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

/**
 * @brief Notifies the system of Microsoft M.S exit by generating an ACPI SCI interrupt.
 *
 * This function is intended to be called when exiting Microsoft M.S. It sends a runtime
 * System Control Interrupt (SCI) via the ACPI_Gen_Int function with the ACPI_CMD_SCI
 * command. Previously, additional hooks and delays were present but are currently
 * commented out.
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

/**
 * @brief Checks the wake source for the Embedded Controller (EC) and sets service flags accordingly.
 *
 * This function examines specific hardware status registers and flags to determine if a wake event has occurred.
 * It checks the EC wake source and the input buffer full status of PM2 and PM1. If any of these conditions are met,
 * it sets the corresponding service flags and returns TRUE.
 *
 * @return UINT8 Returns TRUE if a wake source is detected or input buffer is full; otherwise, returns FALSE.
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

/**
 * @brief Determines if the EC (Embedded Controller) is allowed to enter a power down mode.
 *
 * This function evaluates various system and hardware conditions to decide whether the EC
 * can transition into a deeper power saving mode (such as Deep Doze) or should remain in
 * normal mode. The decision is based on factors such as fan status, battery status, adapter
 * presence, IR sensor state, and Type-C PD (Power Delivery) processing.
 *
 * If the conditions for entering a power down mode are met, the function sets up a periodic
 * wake-up timer to allow the EC to periodically wake from the power down state.
 *
 * @return UINT8 Returns the selected EC power down mode:
 *         - EC_PD_Normal: Remain in normal mode.
 *         - EC_PD_DeepDoze: Enter deep doze mode (if conditions are met).
 * 		   - EC_PD_DeepSleep : EC can enter deep sleep mode
 * 		   - EC_PD_Idle : EC can enter idle mode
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

	if (Is_Pd_Int_Active())
	{
		/* set normal mode */
		ECLastPDMode = EC_PD_Normal;
	}

	if (Is_Pd_Processing(PD_PortAll))
	{
		/* set normal mode */
		ECLastPDMode = EC_PD_Normal;
	}

	if (u8PD_SrvDone_Time != 0)
	{
		/* set normal mode */
		ECLastPDMode = EC_PD_Normal;
	}

#endif

	/* Check ACIN delay is completed. */
	if ((IS_MASK_SET(u8POWER_FLAG1, adapter_in)) != (Read_ACIN()))
	{
		/* set normal mode */
		ECLastPDMode = EC_PD_Normal;
	}

	/* Check Adp_in delay is completed. */
	if (IS_MASK_SET(u8Barrel_Status3, Adp_PowerSource) != (Read_Barrel_In()))
	{
		/* set normal mode */
		ECLastPDMode = EC_PD_Normal;
	}

#if (HP_NEW_ACIN_FLOW)

	if (IS_MASK_SET(u8EVT_Status1, Barrel_In) && IS_MASK_SET(u8POWER_FLAG1, adpid_unknown))
	{
		/* set normal mode */
		ECLastPDMode = EC_PD_Normal;
	}

#endif

	/* Check battery delay is completed. */
	if (IS_MASK_SET(u8BAT1_STATUS, bat_in) != (!Read_BAT1_In()))
	{
		/* set normal mode */
		ECLastPDMode = EC_PD_Normal;
	}

	if (ECLastPDMode != EC_PD_Normal)
	{
		/*
		 * To set externel timer2 for period wake up EC from power down mode here.
		 */
		SetPeriodWakeUpTimerForPDMode(EC_PD_RemainDuration, EC_PD_KeepWakeDuration);
	}

	return (ECLastPDMode);
}

/**
 * @brief Sets a delay (in seconds) before entering power down mode.
 *
 * This function updates the global variable `u8OEMDelay_PowerDownMode` with a new delay value,
 * calculated as twice the input parameter `xSec_delay` (i.e., each unit represents 0.5 seconds).
 * The update occurs only if the new delay is greater than the current value or if the new delay is zero.
 *
 * u8OEMDelay_PowerDownMode : The time same as xSec_delay and the timebase is 500ms follow "ECPowerDownModeManager"
 *
 * @param xSec_delay The desired delay before power down, in seconds.
 */
void Hook_OEMDelayPowerDownMode(UINT8 xSec_delay)
{
	WORD tmpTime = xSec_delay*2;

	if ((tmpTime > u8OEMDelay_PowerDownMode) || (tmpTime = 0x00))
	{
		u8OEMDelay_PowerDownMode = tmpTime;
	}
}

/**
 * @brief Sets the period for the wake-up timer in power-down mode.
 *
 * This function configures the wake-up timer period for power-down mode.
 * If the specified period exceeds 120, it will be capped at 120.
 * After setting the period, it calls a hook to delay power-down mode
 * based on the specified keep wake-up time.
 *
 * @param period The desired wake-up period (maximum value is 120).
 * 				 0          --> disable externel timer. No period wake up EC from power down mode.
 * 				 Other      --> wake up EC per 120 seconds.
 * @param keepwakeuptime The duration to keep the system awake before entering power-down mode.
 * 				 0 ~ 65536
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

/**
 * @brief Manages the EC (Embedded Controller) power down modes.
 *
 * This function determines the appropriate power down mode for the EC
 * (such as normal, idle, deep doze, or deep sleep) by calling ECAllowPowerDownMode(),
 * and then sets the EC to the selected mode using ECPowerDownModeSelection().
 */
void ECPowerDownModeManager(void)
{
	UINT8 NewPDMode;
	/* EC normal/idle/deep doze/deep sleep mode. */
	NewPDMode = ECAllowPowerDownMode();
	/* EC enter normal/idle/deep doze/deep sleep mode. */
	ECPowerDownModeSelection(NewPDMode);
}

/**
 * @brief Checks if the system can safely enter power down mode.
 *
 * This function evaluates several hardware status registers and input buffer flags
 * to determine if there are any pending events or conditions that would prevent
 * the system from entering power down mode. If any of the following conditions are true:
 *   - Keyboard input buffer is full (KBHISR, IBF)
 *   - Power management input buffer is full (PM1STS, P_IBF)
 *   - Power status 1 register indicates TDS (PSSTS1, TDS)
 *   - The NBSW (non-blocking switch) is active (Read_NBSW())
 * then the function returns EC_KernelEventPending, indicating that power down mode
 * should not be entered. If PM1STS, P_IBF is set, it also sets F_Service_PCI2 to 1.
 * Otherwise, it returns EC_KernelEventClear, indicating it is safe to enter power down mode.
 *
 * @return UINT8 Returns EC_KernelEventPending if any event is pending, otherwise EC_KernelEventClear.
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

/**
 * @brief Enters the Embedded Controller (EC) Deep Doze power-saving mode.
 *
 * This function manages the transition of the EC into Deep Doze mode, a low-power state.
 * It first attempts to enter a kernel power-down mode. If a kernel event is pending,
 * it enables all interrupts and exits. Otherwise, it prepares for Deep Doze mode,
 * handles optional IR sensor and external timer features, and sets the current power-down mode.
 *
 * The function checks for pending input buffer flags and handles PCI2 service requests if needed.
 * If the eSPI interface is supported, it checks the eSPI chip select pin status.
 * Otherwise, it repeatedly enters Deep Doze mode until a wake source is detected or host chip select flag is cleared.
 *
 * Upon exiting Deep Doze mode, it restores the PLL control, calls exit routines, and re-enables external timer 2.
 * The EC power-down mode is then set back to normal.
 *
 * @note This function relies on several compile-time feature macros and hardware-specific registers.
 * @see KernelEnterPowerDownMode, ECPrepareEnterDeepDozeMode, PowerM_DeepDoze, ECExitDeepDozeMode, ReEnableExtTimer2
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

/**
 * @brief Selects and enters the EC power down mode based on the specified mode.
 *
 * This function checks if the requested power down mode is Deep Doze. If so, it enters
 * Deep Doze mode, sets the RTC synchronization exit counter, checks for wake sources,
 * notifies the system of CS mode exit if a wake source is detected, and resets timer counters.
 *
 * @param PDMode The power down mode to select. If set to EC_PD_DeepDoze, the EC enters Deep Doze mode.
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

/**
 * @brief Sets the kernel delay for entering power down mode.
 *
 * This function updates the global variable `u8KernelDelay_PowerDownMode` with the specified delay value
 * (in seconds), if the provided delay is greater than the current value or if the delay is zero.
 *
 * @param x1sec_delay The delay value (in seconds) to set for power down mode.
 */
void KernelDelayPowerDownMode(UINT8 x1sec_delay)
{
	if ((x1sec_delay > u8KernelDelay_PowerDownMode) || (x1sec_delay = 0x00))
	{
		u8KernelDelay_PowerDownMode = x1sec_delay;
	}
}

/**
 * @brief Checks if there are any pending kernel timer events.
 *
 * This function evaluates multiple sources to determine if any system events are pending
 * that require kernel attention. It checks for service events, power button status, keyboard
 * buffer activity, PS/2 interface data, internal keyboard scanning, PS/2 device plug/pending,
 * and KBC 8042/ACPI interface status. If no events are pending, it manages power-down mode
 * delay counters and returns the appropriate event status.
 *
 * @return
 *   - EC_KernelEventPending: If any event is pending or delay counters are not zero.
 *   - EC_KernelEventClear: If no event is pending and all delay counters have expired.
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

/**
 * @brief Determines if the Embedded Controller (EC) is allowed to enter power down mode.
 *
 * This function checks if there are any pending kernel timer events. If no events are pending,
 * it calls a hook function to determine if power down mode is allowed based on additional conditions.
 * Otherwise, it defaults to normal mode, indicating that power down is not permitted.
 *
 * @return UINT8 Returns the power down mode status:
 *         - EC_PD_Normal: Normal mode (power down not allowed)
 *         - Value returned by Hook_ECAllowPowerDownMode(): Indicates if power down is allowed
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

/**
 * @brief Prepares the Embedded Controller (EC) to enter Deep Doze mode.
 *
 * This function disables all interrupts and various hardware modules to reduce power consumption,
 * clears wake sources, and enables specific wake events to allow the system to wake up from Deep Doze mode.
 * It also clears all wakeup status registers to ensure a clean state before entering the low-power mode.
 *
 * The function conditionally disables or enables features based on compile-time configuration macros,
 * such as external watchdog timer, Type-C PD support, and IO extenders.
 *
 * Steps performed:
 * - Disables all interrupts and interrupt enable registers.
 * - Clears EC chip select wake source.
 * - Disables external watchdog timer (if supported).
 * - Disables ADC channels.
 * - Configures clock gating control registers for low power.
 * - Enables various wake events (power button, AC in, lid, keyboard, etc.).
 * - Handles model-specific and feature-specific wake events and disables.
 * - Enables host access wake event.
 * - Enables IO extender wake event if IO is initialized and supported.
 * - Clears all wakeup event status registers.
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
#ifdef HP_GAMING_EXT_MCU_KEYBOARD
	EnableKBMCUWakeEvent();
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

/**
 * @brief Exits the EC (Embedded Controller) Deep Doze Mode and restores normal operation.
 *
 * This function disables all wake-up sources and interrupt enables that were set for Deep Doze Mode,
 * clears wake-up status registers, and re-enables necessary interrupts and wake events for normal operation.
 * It also performs hardware-specific re-initializations and enables features such as ADC, keyboard IRQ,
 * and external watchdog timer if supported.
 *
 * The function handles conditional features based on compile-time macros, such as RTC timer support,
 * external timer interrupts, IO extenders, Type-C PD, and various wake events.
 *
 * Steps performed:
 * - Disables wake-up sources and interrupts by clearing relevant registers.
 * - Clears wake-up status registers to acknowledge any pending wake events.
 * - Disables host access and various wake events (power button, ACIN, ADPIN, lid, ITPD, IKB, SLP_S3, SLP_S4, HWPG, etc.).
 * - Handles model-specific and feature-specific wake event disables/enables.
 * - Re-enables ADC channel and keyboard IRQ if supported.
 * - Initializes timers and external watchdog timer if supported.
 * - Resets clock gating control registers.
 *
 * @note Some features and register operations are conditionally compiled based on hardware support macros.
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
#ifndef SUPPORT_ACOK_INT
	DisableACINWakeEvent();
#else
	EnableACINWakeEvent();
#endif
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
#ifdef HP_GAMING_EXT_MCU_KEYBOARD
	DisableKBMCUWakeEvent();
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

/**
 * @brief Enables the external timer 3 for EC power down wake-up functionality.
 *
 * This function checks if the EC power down period wake-up time is set (non-zero).
 * If set, it calculates the timer setting by multiplying the wake-up time by 32,
 * and initializes external timer 3 with this value. Finally, it resets the
 * external timer interrupt request flag.
 *
 * @note The function assumes that `u8ECPowerDown_PeriodWakeUpTime` is a global variable
 *       representing the wake-up period, and that `InitExternalTimer3` and `ExternalTimerIRQ`
 *       are available in the current context.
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

/**
 * @brief Handles the "User Absent" scenario in Connected Standby (CS) mode.
 *
 * This function manages the embedded controller (EC) behavior when the system detects that the user is absent
 * while in the S0 (working) state. It transitions through several internal states to control keyboard LEDs,
 * power LEDs, fans, and thermal management based on various flags and temperature readings.
 *
 * The function operates as a state machine using the `u8CS_ABSENT_STATUS` variable:
 *   - 0x00: Standard EC operation. If the user is absent and the screen is off, it initiates a timer to turn off
 *           keyboard and other LEDs, and powers down certain components. If the host signals user absence,
 *           it prepares for thermal management and fan control, and transitions to the next state.
 *   - 0x01: Waits for thermal readiness (with a delay timer). If thermal conditions are safe, transitions to
 *           the "User Absent" state; otherwise, returns to normal operation if the host is present.
 *   - 0x02: EC enters a low-power idle state ("Pervasive Idle") and monitors thermal conditions. If temperatures
 *           rise above critical thresholds, it returns to the previous state to handle thermal events.
 *           If the host resumes, returns to normal operation.
 *
 * The function also manages platform-specific features such as keyboard LED power, fan policies, IR sensor support,
 * and Type-C PD support, depending on compile-time configuration macros.
 *
 * If the system is not in S0, it resets all CS-related flags and states.
 *
 * The CS User Absent mode is the connect standby mode state between EC standard mode and Pervasive idle (< 5mW).
 * When system in CS User Absent mode
 * - User is absent
 * - OS in CS mode
 * - CPU in C10
 * - Peripheral in D3
 *
 * @note This function relies on several global variables and macros for state management, hardware control,
 *       and platform-specific features.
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
							RamDebug(0xCB);
							RamDebug(0x07);
#endif
						}

						break;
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
#if defined(SUPPORT_FAN_CLEAN) && defined(FAN_CLEAN_BY_EC)
					u8MISC_FLAG1 &= 0xC0;
#else
					u8MISC_FLAG1 = 0;
#endif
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
#if (SUPPORT_DDS_PANEL)

					if (IS_MASK_SET(u8DEVICE_FLAG, BIOS_DDS_mode))
					{
						DDS_PANEL_PWM_OFF();
					}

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

/**
 * @brief Checks and handles the exit conditions for CS (Connected Standby) mode.
 *
 * This function evaluates various system states to determine if the system should exit CS mode
 * and perform related actions such as turning on all LEDs, powering down certain components,
 * or handling Type-C PD transitions. It first checks if the system is in a factory LED test mode,
 * in which case it returns immediately. Otherwise, if the system is in S0 (working) state,
 * it checks for non-CS mode conditions, clamshell mode, docking, and display status.
 * Depending on the platform and feature support, it may call platform-specific functions.
 *
 * @note
 * - The function relies on several macros and global variables to determine system state.
 * - Platform-specific and feature-specific code is conditionally compiled.
 * - The function is intended to be called when evaluating CS mode exit scenarios.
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
#if (TYPEC_PD_SUPPORT)
			oem_pd_S0iXToS0();
#endif
#if (SUPPORT_DDS_PANEL)

			if (IS_MASK_SET(u8DEVICE_FLAG, BIOS_DDS_mode))
			{
				DDS_PANEL_PWM_ON();
			}

#endif
		}

		if ((!u8Cs_Entry_LedOff)
				&& (!u8HOST_CS_FLAG)
				&& IS_MASK_SET(u8EVENT_STATUS, evt_lid))				/* lid close */
		{
#if (TYPEC_PD_SUPPORT)
			oem_pd_S0iXToS0();
#endif
		}
	}
}

/**
 * @brief Executes periodic 500ms special service tasks for CS mode.
 *
 * This function is intended to be called every 500 milliseconds.
 * It manages power-down mode operations by invoking ECPowerDownModeManager().
 * Additional functionality, such as scanning codes via Hook_WOT_ScanCode(),
 * can be enabled if needed.
 */
void service_CsSpecial500ms()
{
	ECPowerDownModeManager();
	//Hook_WOT_ScanCode();
}

/**
 * @brief Service routine executed every 50ms for CS (Customer Specific) mode operations.
 *
 * This function performs periodic tasks required for CS mode, including:
 * - Scanning ADC channels if the relevant policies and support are enabled.
 * - Handling IR sensor debounce logic if IR sensor and sleep support are enabled.
 * - Checking for user absence.
 * - Reading battery information.
 * - Handling Type-C PD (Power Delivery) interrupt requests if supported.
 *
 * Conditional compilation is used to include or exclude features based on build-time configuration macros.
 */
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

/**
 * @brief Service routine executed every 1000ms for special control and monitoring tasks.
 *
 * This function performs periodic hardware monitoring and control tasks, including:
 * - Reading thermistor temperatures if the relevant hardware policies and support are enabled.
 * - Reading the CPU temperature using the PECI interface, provided certain system events are not active.
 *   - If the CPU TjMax value is not yet read, it initiates a read for TjMax and may trigger power control steps.
 *   - Otherwise, it reads the current CPU temperature.
 * - Invokes the battery trip point (BTP) function to monitor battery-related thresholds.
 *
 * Conditional compilation is used to include or exclude functionality based on system configuration macros.
 */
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
#ifdef THERMISTOR4_SUPPORT
	/* read thermistor4 temp */
	Thermistor4_ADC();
#endif
#endif
#endif

	//Read CPU TEMP
	if (IS_MASK_CLEAR(u8RTM_EVENT,cpu_hot_to_s4)
			&& IS_MASK_CLEAR(u8RTM_EVENT,bat_hot_to_s4)
			&& IS_MASK_CLEAR(u8RTM_EVENT,stop_smbus)
			&& IS_MASK_CLEAR(u8SYS_MISC1,local_hot_to_s4)
			&& IS_MASK_CLEAR(u8RTM_EVENT, fan_lock_hot_to_s4)
			&& Read_SLP_S0())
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



/**
 * @brief Service routine called every 1ms for system management tasks.
 *
 * This function is intended to be called at a 1ms interval. It increments the 1ms timer counter,
 * manages power and system state, and triggers periodic service routines at 50ms, 500ms, and 1000ms intervals.
 *
 * Main responsibilities:
 * - Increments and resets the 1ms timer counter (CsTimer1msCounter) every 10ms.
 * - Optionally monitors the LID_EC pin to disable hardware power button watchdog timer when the lid is closed.
 * - Calls SystemStateManager() for system power control.
 * - Optionally resets the external watchdog timer if supported.
 * - Handles system state transitions; if not in S0 state, clears relevant flags and returns early.
 * - Optionally calls IOExtender_Service() if IO extender support is enabled.
 * - Calls EventManager() for polling system events.
 * - Every 5ms, increments a secondary timer (CsTimer5msCounter) and:
 *   - Every 50ms, calls service_CsSpecial50ms().
 *   - Every 500ms, calls service_CsSpecial500ms().
 *   - Every 1000ms, calls service_CsSpecial1000ms() and resets the 5ms counter.
 *
 * Conditional compilation is used to include or exclude features based on build configuration macros.
 */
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

