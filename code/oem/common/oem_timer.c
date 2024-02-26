/*
 * TITLE: OEM_TIMER.C - Timer access function code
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
#define DEBUG_EC_TIMER			FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_TIMER)
	#define TIMER_RamDebug(x)		RamDebug(x)
#else
	#define TIMER_RamDebug(x)   		{}
#endif

/* ----------------------------------------------------------------------------
 Name : SystemDelayTimerEvt
        The time base is 100ms, When the timer is underflow the event Q09 will
        be generated to notify host a event SCI.
---------------------------------------------------------------------------- */
void SystemDleayTimerEvt(void)
{
	/* delay timer event handling routine */
	if ((IS_MASK_SET(u8Power_Flag1,power_on)) && (u16Sys_Delay_Time != 0))
	{
		/* down counter */
		if ((--u16Sys_Delay_Time) == 0)
		{
			/* issue event if the timer underflow */
			ECQEvent(Q_DLY_TIMER_EVENT, SCIMODE_NORMAL);
			//   SysRamDebug(Q_DLY_TIMER_EVENT);
		}
	}
	else
	{
		/* reset delay timer if system off */
		u16Sys_Delay_Time = 0;
	}
}


