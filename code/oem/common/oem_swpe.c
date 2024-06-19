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
