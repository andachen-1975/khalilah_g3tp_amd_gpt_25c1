/*
 * TITLE: OEM_SW_WATCHDOG.C - software watchdog function code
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

void ResetSystem(void)		// [CHECKED]
{
	ShutdownCauseFIFO(0x06);
	Oem_DoTriggerS0S5(SC_WDTReset, TurnOffRVCC);
	Delay1MS(200);
	Delay1MS(200);
	Delay1MS(200);
	Delay1MS(200);
	Delay1MS(200);
	u8EC_Auto_Power_On = 1;
}

/*
 * Avid 24C1 MVR find warning message hang in BIOS POST. The warning message
 * code in not in production BIOS. BIOS will add watchdog to restart system if
 * find the warning message in M1 BIOS.
 */
#ifdef WA_BIOS_WATCHDOG
/**
 * @brief Handles the BIOS software watchdog timer logic.
 *
 * This function manages a watchdog timer to monitor system behavior and trigger a system reset
 * if certain conditions are met. The timer is started, stopped, or reset based on power and crisis
 * flags, watchdog enable status, and timeout events.
 *
 * Function Logic:
 * - If the `power_on` flag is not set, or `u8CRISIS_KEY_STATUS` is non-zero,
 *   or the watchdog timer expired (`u16BIOS_WD_TIMER == 0`):
 *   - Stop the watchdog timer.
 *   - If `u8BIOS_WATCHDOG` is greater than zero, restart the timer with a new countdown:
 *     `u16BIOS_WD_TIMER = u8BIOS_WATCHDOG * 100;`
 * - Else (when power, status, and timers are all ready):
 *   - If `u8BIOS_WATCHDOG` is zero, stop the watchdog timer.
 *   - Otherwise, decrement the timer. If it expires (reaches zero) and the `wake_on_s3` flag is not set:
 *     - Disable the watchdog.
 *     - Reset the timer.
 *     - Increment the watchdog reset counter.
 *     - Call `ResetSystem()` to initiate a system reset.
 *
 * Note:
 * - Depends on macros (e.g., IS_MASK_CLEAR) and global/static variables (e.g., u8POWER_FLAG1, u8BIOS_WATCHDOG).
 * - Intended for system reliability; handles power events, critical key presses, and timeout-driven reset.
 */
void M1BiosWatchdog(void)
{
	if (IS_MASK_CLEAR(u8POWER_FLAG1, power_on) || (u8CRISIS_KEY_STATUS != 0) || (u16BIOS_WD_TIMER == 0))
	{
		u16BIOS_WD_TIMER = 0;

		if (u8BIOS_WATCHDOG > 0)
		{
			u16BIOS_WD_TIMER = u8BIOS_WATCHDOG * 100;
		}
	}
	else
	{
		if (u8BIOS_WATCHDOG == 0)
		{
			/* stop BIOS watchdog couning */
			u16BIOS_WD_TIMER = 0;
		}
		else if (((--u16BIOS_WD_TIMER) == 0) && IS_MASK_CLEAR(u8POWER_FLAG3, wake_on_s3))
		{
			u8BIOS_WATCHDOG = 0;
			u16BIOS_WD_TIMER = 0;
			u8BIOS_WD_TIMES ++;
			ResetSystem();
		}
	}
}
#endif

#ifdef AMD_FW18_WA
/*
 * AMD PHX/HPT FW18 issue
 * EC Add watchdog to restart system when timeout (3sec)
 * clear watchdog timer when host access EC eSPI
 */
/**
 * @brief Firmware watchdog handler for FW18.
 *
 * This function manages a software watchdog timer. It decrements the
 * `u8APU_FW18_WDT` counter if it is non-zero. When the counter reaches zero,
 * it triggers a system reset by calling `ResetSystem()`. There are also
 * commented-out options to trigger an RTC reset or system auto power-on
 * by writing to specific BRAM registers.
 *
 * Typical usage: Call this function periodically (e.g., in a timer interrupt
 * or main loop) to monitor system health and ensure timely resets if the
 * watchdog is not refreshed.
 */
void FW18EcWatchdog(void)
{
	if (u8APU_FW18_WDT)
	{
		u8APU_FW18_WDT--;

		if (!u8APU_FW18_WDT)
		{
			// To trigger RTC reset before system power on
			//ASM_WriteDoubleMappingReg(&BRAM[56],0x55);
			/* To trigger system auto power on */
			//ASM_WriteDoubleMappingReg(&BRAM[63],0x55);
			//ExternalWDTNow();
			ResetSystem();
		}
	}
}

/**
 * @brief Clears the FW18 EC watchdog timer flag.
 *
 * This function checks if the FW18 EC watchdog timer flag (`u8APU_FW18_WDT`) is set.
 * If the flag is set (non-zero), it resets the flag to 0, effectively clearing the watchdog timer.
 *
 * This is typically used to prevent the watchdog from triggering a system reset or other
 * corrective action by indicating that the monitored process is still running as expected.
 */
void ClearFW18EcWatchdog(void)
{
	if (u8APU_FW18_WDT)
	{
		u8APU_FW18_WDT = 0;
	}
}
#endif


/*
 * SystemWatchdogTimer at 100ms timer
 * To monitor the system watchdog timer and restart system.
 */
/**
 * @brief Software watchdog timer for system power-up monitoring.
 *
 * This function implements a software watchdog mechanism to monitor the system's power-up state.
 * It checks various flags and counters to determine if the system is in a valid power-on state.
 * If the system is not powered on, a crisis key is active, or the watchdog counter is zero,
 * the watchdog counter is reset. Otherwise, the watchdog counter is decremented. If the counter
 * reaches zero and the system is not in the 'wake on S3' state, the system is reset to recover
 * from a potential hang-up.
 *
 * Optionally, this function also calls additional watchdog routines for BIOS and firmware
 * workarounds if the corresponding macros are defined.
 *
 * @note This function should be called periodically (e.g., every 100ms) to ensure proper
 *       watchdog operation.
 */
void SystemWatchdogTimer(void)		// [CHECKED]
{
	/* software watchdog for system power up */
	if (IS_MASK_CLEAR(u8POWER_FLAG1, power_on) || (u8CRISIS_KEY_STATUS != 0) || (u8WDT_100MS == 0))
	{
		u8WDT_100MS = 0;
	}
	else
	{
		/* power up again to work around for system hangup */
		if (((--u8WDT_100MS) == 0) && IS_MASK_CLEAR(u8POWER_FLAG3, wake_on_s3))
		{
			ResetSystem();
		}
	}

#ifdef WA_BIOS_WATCHDOG
	M1BiosWatchdog();
#endif
#ifdef AMD_FW18_WA
	FW18EcWatchdog();
#endif
}

