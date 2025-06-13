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

/**
 * @brief Controls the Privacy Panel based on system and privacy status.
 *
 * This function checks if the privacy SKU is enabled. If so, and the system is in S0 state
 * with the ACPI OS present, it reloads the privacy panel status and turns the privacy panel
 * ON or OFF accordingly. If the system is not in S0 state or ACPI OS is not present, it ensures
 * the privacy panel is turned OFF to avoid leakage current.
 *
 * Preconditions:
 * - The macros IS_MASK_SET, PRIVACY_ON, PRIVACY_OFF, and the variables u8SYS_MISC1, u8SYS_MISC3,
 *   privacy_sku, privacy_status, acpi_os, and SystemIsS0 must be defined elsewhere.
 */
void PrivacyPanelControl(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8SYS_MISC3, privacy_sku))
	{
		if (SystemIsS0 && IS_MASK_SET(u8SYS_MISC1, acpi_os))
		{
			/* Re-Load Privacy panel status!! */
			if (IS_MASK_SET(u8SYS_MISC3, privacy_status))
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

