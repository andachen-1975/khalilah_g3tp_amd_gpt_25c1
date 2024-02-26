/*
 * TITLE: OEM_HPPLN.C - HP SSD PLN function code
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
 * M.2 NVMe SSD PLN mode control :
 * In normal cause
 * 1. Disassert PLN high before MAIN_ON
 * 2. Assert PLN low before MAIN_ON
 * 3. In dos mode, assert PLN low when power button press 1 sec
 * 4. Aassert PLN low when power button press 2 sec and disassert PLN high
 * 	  hold power button over 2 sec and ubder 4 sec in system on.
 * 5. Aassert PLN low when power button press 2 sec and OS shutdown
 *    hold power button over 4 sec.
 *
 * In hang case
 * 1. System not shutdown when power button hold > 4.5 sec and EC shutdown
 *    system
 * 2. System not shutdown when power button hold > 10 sec and EC shutdown
 *    system and reset.
 */
#if HP_PLN_SUPPORT
void NVMe_SSD_PLN_Mode(BYTE u8_pln_mode)
{
	switch (u8_pln_mode)
	{
	/*
	 * In normal case
	 */
	case pln_Mode_main_on:
		u16SSD_PLN_Time = 0;
		PLN_ON_Hi();
		break;

	case pln_Mode_main_off:
		if (u16SSD_PLN_Time < T_NON_CS_PLN)
		{
			PLN_ON_Lo();
			u16SSD_PLN_Time = 0;
		}

		break;

	case pln_Mode_pwrsw_press:
		if (IS_MASK_CLEAR(u8Sys_Ctrl1,acpi_os))
		{
			PLN_ON_Lo();
		}

		break;

	case pln_Mode_pwrsw_hold:
		u16SSD_PLN_Time ++;

		if (u16SSD_PLN_Time == T_NON_CS_PLN)
		{
			PLN_ON_Lo();
		}

		break;

	case pln_Mode_pwrsw_release:
		if ((u16SSD_PLN_Time >= T_NON_CS_PLN) && SystemIsS0)
		{
			/* The power button hold > 2sec and  < 4 sec */
			PLN_ON_Hi();
		}

		u16SSD_PLN_Time = 0;
		break;

	case pln_Mode_sys_off:
		break;

	case pln_Mode_wdrst :
		break;
	}
}
#endif

/*-----------------------------------------------------------------------------
 * End of OEM_ECPDM.C */
