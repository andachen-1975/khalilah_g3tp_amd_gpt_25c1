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

void PrivacyPanelControl(void)
{
	if (uUni_Status.bit.F_PRIVACY_Sku)
	{
		if ((SystemIsS0) && (uSys_Misc1.bit.F_ACPI_OS))
		{
			/* Re-Load Privacy panel status!! */
			if (uUni_Status.bit.F_PRIVACY_STATUS)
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
