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

#if (SUPPORT_DDS_PANEL)
void Hook_F0_DDS_Mode(void)
{
	//if (IS_MASK_SET(MPLT_MISC, Cybug_GPU_E7))
	{
		if (IS_MASK_SET(u8DEVICE_FLAG, BIOS_DDS_mode))
		{
			DDS_PANEL_PWM_ON();
			IO_EC_BKOFF_ON();
			IO_EN_PWM_MUX_ON();

			if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
			{
				SET_MASK(u8DEVICE_FLAG, BIOS_Panel_reset);
				IO_PANEL_RESET_OFF();
			}
			else
			{
				if (IS_MASK_SET(u8DEVICE_FLAG, BIOS_Panel_reset))
				{
					IO_PANEL_RESET_OFF();
				}
				else
				{
					IO_PANEL_RESET_ON();
				}
			}

			if (IS_MASK_SET(u8DEVICE_FLAG, BIOS_MUX_CNTL))
			{
				IO_MUX_CNTL_BIOS_ON();
			}
			else
			{
				IO_MUX_CNTL_BIOS_OFF();
			}
		}
		else
		{
			if (IS_MASK_SET(u8DEVICE_FLAG, BIOS_Discrete_mode))
			{
				IO_MUX_CNTL_BIOS_ON();
			}
			else
			{
				IO_MUX_CNTL_BIOS_OFF();
			}

			DDS_PANEL_PWM_OFF();
			IO_EC_BKOFF_ON();
			SET_MASK(u8DEVICE_FLAG, BIOS_Panel_reset);
			IO_PANEL_RESET_OFF();
			IO_EN_PWM_MUX_OFF();
		}
	}
}

void Hook_B8_DDS_PWM(void)
{
	//if (IS_MASK_SET(MPLT_MISC, Cybug_GPU_E7))
	{
		DDS_EC_PWM = (u8BIOS_DDS_PWM*2) ;
	}
}
#endif
