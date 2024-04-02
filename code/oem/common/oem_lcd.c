/*
 * TITLE: OEM_LCD.C - panel control function code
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
#define DEBUG_EC_LCD		FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_LCD)
	#define ECLCD_RamDebug(x)	RamDebug(x)
#else
	#define ECLCD_RamDebug(x)   {}
#endif

void PrivacyPanelControl(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8Uni_Status, privacy_sku))
	{
		if (SystemIsS0 && IS_MASK_SET(u8Sys_Ctrl1, acpi_os))
		{
			/* Re-Load Privacy panel status!! */
			if (IS_MASK_SET(u8Uni_Status, privacy_status))
			{
				PRIVACY_ON();
			}
			else
			{
				PRIVACY_OFF();
			}
		}
		else
		{
			// Turn off Privacy pin to avoid leakage current!!
			PRIVACY_OFF();
		}
	}
}
