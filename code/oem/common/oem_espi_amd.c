/**
 * @file
 * @copyright Copyright (c) Quanta Computer Inc. All rights reserved.
 * @brief OEM eSPI AMD EC Access Interface
 *
 * This file provides the interface and implementation details for accessing the Embedded Controller (EC)
 * via the Enhanced Serial Peripheral Interface (eSPI) on AMD platforms. The code is tailored for OEM
 * requirements and enables communication between the host and the EC for various system management tasks.
 *
 * The functions and definitions in this file facilitate low-level eSPI transactions, command handling,
 * and data exchange with the EC, ensuring reliable and efficient access in compliance with AMD eSPI
 * specifications. This code is intended for use in Quanta OEM firmware and system software.
 */

/* Include all header file */
#include "..\include.h"
#include "oem_include.h"

#if (PLATFORM_ID == AMD_PLATFORM)


#if (ESPI_INTERFACE_SUPPORT)
/**
 * @brief Checks if the AMD SoC (System on Chip) is in a specific sleep state (Z8/Z9/etc).
 *
 * This function evaluates the current APU (Accelerated Processing Unit) Z-state and determines
 * if the SoC has entered a sleep state such as Z8 or Z9. It updates the system flags accordingly
 * and may trigger additional tasks when entering or exiting these states.
 *
 * The function detect the APU enter/exit Z state from eSPI VW 33H (51)
 *
 * @return UINT8 Returns TRUE if the SoC is in a Zx sleep state, FALSE otherwise.
 */
UINT8 ApuEspiSocInZx(void)		// [CHECKED]
{
	UINT8 soc_in_zx = FALSE;
#ifdef APU_Z8_SUPPORT
	u8APU_Z_State = VW_SMTSVWD;

	if (IS_MASK_SET(u8APU_Z_State, F_VWIDX33_Z8_VAILID))
	{
		/*
		 * detect AMD CPU enter sleep state(Z8/Z9/...)
		 */
		if (IS_MASK_SET(u8APU_Z_State, F_VWIDX33_Z8))
		{
			if (IS_MASK_CLEAR(u8SYSTEM_FLAG3, F_AmdInZ8))
			{
				CpuReadPassTask();
				//CAPLED_ON();
				//SysRamDebug(0x13);
			}

			SET_MASK(u8SYSTEM_FLAG3, F_AmdInZ8);
			soc_in_zx = TRUE;
		}
		else
		{
			if (IS_MASK_SET(u8SYSTEM_FLAG3, F_AmdInZ8))
			{
				CpuReadPassTask();
				//CAPLED_OFF();
				//SysRamDebug(0x31);
			}

			CLEAR_MASK(u8SYSTEM_FLAG3, F_AmdInZ8);
		}
	}

#endif
	return soc_in_zx;
}
#endif
#endif

