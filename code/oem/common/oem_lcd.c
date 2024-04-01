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

#if 0
void Hook_Setup_F0_DDS_Settin_reg(void)
{
	if ((BoardID != GPU_ID1_NV_GN21X6) && (BoardID != GPU_ID2_NV_GN21X4)
			&& (BoardID != GPU_ID3_NV_GN21X2))
	{
		return;
	}

	if (IS_MASK_SET(MPLT_MISC,MVboard_ID))
		//if (GPU_TYPE == AMD_R22M_E65_75_MV)
	{
		PANEL_DDS_Off();	//EC_PWM

		if (IS_MASK_CLEAR(SYS_MISC1,ACPI_OS))
		{
			SET_MASK(DeviceFlag, BIOS_Panel_reset);
			IO_PANEL_RST_OFF();
		}
		else
		{
			if (IS_MASK_SET(DeviceFlag, BIOS_Panel_reset))
			{
				IO_PANEL_RST_OFF();
			}
			else
			{
				IO_PANEL_RST_ON();
			}
		}

		if (IS_MASK_SET(DeviceFlag, BIOS_MUX_CNTL))
		{
			IO_MUX_CTRL_BIOS_ON();
		}
		else
		{
			IO_MUX_CTRL_BIOS_OFF();
		}
	}
}

void Hook_B8_DDS_PWM(void)
{
	if (IS_MASK_SET(MPLT_MISC, Cybug_GPU_E7))
	{
		DDS_EC_PWM = (BIOS_set_DDS*2) ;
	}
}
#endif
