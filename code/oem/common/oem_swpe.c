/*
 * TITLE: OEM_SWPE.C - factory test function code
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
#define DEBUG_EC_SWPE			FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_SWPE)
	#define SWPE_RamDebug(x)		RamDebug(x)
#else
	#define SWPE_RamDebug(x)   		{}
#endif

/**
 * @brief Monitors the MCPP watchdog timer and manages system hang or BSOD scenarios.
 *
 * This function should be called periodically to:
 * - Increment internal watchdog timers when MCPP is enabled and the system is in S0 state.
 * - Send a Q34 event to BIOS every 2 minutes if the watchdog is active.
 * - Detect if the BIOS fails to clear the mcpp_bios_write flag within a specified timeout period,
 *   indicating a possible system hang or BSOD, and trigger a system power cycle if necessary.
 * - Reset timers and flags if MCPP is not enabled or the system is not in S0 state.
 *
 * Behavior:
 * - If `SystemIsS0` is true and the MCPP watchdog is enabled (mcpp_en flag set), timers are incremented.
 * - If 2 minutes have passed (`u8MCPP_WA_Time2` >= 2), a Q34 event is sent to BIOS.
 * - If the BIOS clears the mcpp_bios_write flag, the main timeout timer is reset.
 * - If the BIOS does not clear the mcpp_bios_write flag and the timeout is reached,
 *   a system S0->S5 transition is triggered and auto power-on is set.
 * - Timers and related flags are reset if MCPP is not enabled or the system is not in S0.
 *
 * Note: All timer units and timeout thresholds are based on external configuration and periodic call rate.
 */
void MCPP_WDT(void)		// [CHECKED]
{
	if (SystemIsS0)
	{
		if (IS_MASK_SET(u8MCPP_WA, mcpp_en))
		{
			u8MCPP_WA_Time1++;
			u8MCPP_WA_Time2++;

			// every 2min, send Q34
			if (u8MCPP_WA_Time2 >= 2)   // 0x78
			{
				ECQEvent(Q_NOTIFY_BIOS, SCIMODE_NORMAL); // send Q34
				u8MCPP_WA_Time2 = 0;
			}

			if (IS_MASK_SET(u8MCPP_WA, mcpp_bios_write))
			{
				CLEAR_MASK(u8MCPP_WA, mcpp_bios_write);
				u8MCPP_WA_Time1 = 0;
			}
			else    // BIOS did not write this flag, assume system hang up or BSOD in MCPP process
			{
				if (u8MCPP_WA_Time1 >= u8MCPP_TimeOut_Time)  // over u8MCPP_TimeOut_Time, default indicator over 5 minutes.
				{
					u8MCPP_WA_Time1 = 0;
					Oem_RequestTriggerS0S5(SC_MCPP_0xAF, TurnOffRVCC);
					u8EC_Auto_Power_On = 1;
				}
			}
		}
		else
		{
			u8MCPP_WA_Time1 = 0;
			u8MCPP_WA_Time2 = 0;
			CLEAR_MASK(u8MCPP_WA, mcpp_bios_write);
			CLEAR_MASK(u8MCPP_WA, mcpp_lan_boot);
		}
	}
	else
	{
		u8MCPP_WA_Time1 = 0;
		u8MCPP_WA_Time2 = 0;
		CLEAR_MASK(u8MCPP_WA, mcpp_bios_write);
		CLEAR_MASK(u8MCPP_WA, mcpp_lan_boot);
	}
}

/**
 * @brief Handles unexpected shutdowns while in S5 state with watchdog timer logic.
 *
 * This function checks if the system is currently in the S5 (soft off) state.
 * If so, and if the 'autopoweron_in_s5' mask is set in 'u8MCPP_WA', it increments
 * the watchdog timer counter 'u8Reboot_WDT_Time'. If this counter reaches or exceeds
 * the configured timeout value 'u8Reboot_WDT_Timeout_Time', it resets the counter
 * and triggers a transition from S5 to S0 state via 'Oem_TriggerS5S0()'.
 * If the system is not in S5, the watchdog timer counter is reset to zero.
 */
void UnexpectedShutdown_wD(void)		// [CHECKED]
{
	if (SystemIsS5)
	{
		if (IS_MASK_SET(u8MCPP_WA, autopoweron_in_s5))
		{
			u8Reboot_WDT_Time++;

			if (u8Reboot_WDT_Time >= u8Reboot_WDT_Timeout_Time)
			{
				u8Reboot_WDT_Time = 0;
				Oem_TriggerS5S0();
			}
		}
	}
	else
	{
		u8Reboot_WDT_Time = 0;
	}
}
