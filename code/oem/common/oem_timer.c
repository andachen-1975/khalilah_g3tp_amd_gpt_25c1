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

/**
 * @brief Handles the system delay timer event.
 *
 * This function manages a system delay timer by decrementing the timer value
 * if the system is powered on and the delay timer is not zero. When the timer
 * reaches zero, it issues a delay timer event. If the system is powered off,
 * the delay timer is reset to zero.
 *
 * The timer base is 100ms and BIOS ASL use delay timer to polling battery
 * information after battery plug-in
 *
 * Event Issued:
 * - Q_DLY_TIMER_EVENT via ECQEvent() when the timer underflows and the system is on.
 *
 * Globals Used:
 * - u8POWER_FLAG1: Flag register indicating power status.
 * - u16SYS_DELAY_TIMER: The system delay timer counter.
 *
 * Preconditions:
 * - The macros IS_MASK_SET, power_on, Q_DLY_TIMER_EVENT, and SCIMODE_NORMAL must be defined.
 * - ECQEvent() function must be implemented to handle the timer event.
 */
void SystemDleayTimerEvt(void)		// [CHECKED]
{
	/* delay timer event handling routine */
	if ((IS_MASK_SET(u8POWER_FLAG1, power_on)) && (u16SYS_DELAY_TIMER != 0))
	{
		/* down counter */
		if ((--u16SYS_DELAY_TIMER) == 0)
		{
			/* issue event if the timer underflow */
			ECQEvent(Q_DLY_TIMER_EVENT, SCIMODE_NORMAL);
		}
	}
	else
	{
		/* reset delay timer if system off */
		u16SYS_DELAY_TIMER = 0;
	}
}


