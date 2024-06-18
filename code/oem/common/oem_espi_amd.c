/*
 * TITLE: OEM_ESPI_IF.C - eSPI function routine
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

#if (PLATFORM_ID == AMD_PLATFORM)


#if (ESPI_INTERFACE_SUPPORT)
/*
 * The function detect the APU enter/exit Z state from eSPI VW 33H (51)
 * include MS/Z8/Z9/Z10 status.
 * When APU enter Z8 state, the SBI bus power will turn off. EC need stop
 * Thermal polling and APML access.
 * EC must stop I2C access if I2C communication not complete.
 */
UINT8 ApuEspiSocInZx(void)		// [CHECKED]
{
	UINT8 soc_in_zx = FALSE;
	u8APU_Z_State = VW_SMTSVWD;

	if (IS_MASK_SET(u8APU_Z_State, F_VWIDX33_Z8_VAILID))
	{
		/*
		 * detect AMD CPU enter sleep state(Z8/Z9/...)
		 */
		if (IS_MASK_SET(u8APU_Z_State, F_VWIDX33_Z8))
		{
			if (IS_MASK_CLEAR(u8System_Flag3, F_AmdInZ8))
			{
				CpuReadPassTask();
				//CAPLED_ON();
				//SysRamDebug(0x13);
			}

			SET_MASK(u8System_Flag3, F_AmdInZ8);
			soc_in_zx = TRUE;
		}
		else
		{
			if (IS_MASK_SET(u8System_Flag3, F_AmdInZ8))
			{
				CpuReadPassTask();
				//CAPLED_OFF();
				//SysRamDebug(0x31);
			}

			CLEAR_MASK(u8System_Flag3, F_AmdInZ8);
		}
	}

	return soc_in_zx;
}
#endif
#endif

