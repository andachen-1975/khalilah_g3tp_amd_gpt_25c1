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
}

