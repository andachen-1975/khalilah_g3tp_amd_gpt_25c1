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

