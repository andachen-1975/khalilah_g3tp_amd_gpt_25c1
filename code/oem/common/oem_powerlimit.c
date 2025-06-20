/*
 * TITLE: OEM_POWRRLIMIT.C - intel PECI control function code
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


#ifdef SEPARATE_POWER_LIMIT

const UINT8 DPL1_45WCPU_AC_TABLE[] =
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	77,  45,  45,  35,  25,  21,  10,    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_45WCPU_AC_TABLE[] =
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	77,  77,  56,  45,  35,  30,  10,    		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_45WCPU_AC_TABLE[] =
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	168, 168,  90,  70,  55,  47,  10,    		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

const UINT8 DPL1_45WCPU_DC_TABLE[] =
{
	//step 00    01   02   03   04   05   06   07
	//============================================
	39,  30,  24,  19,  15,  12,  10,   		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_45WCPU_DC_TABLE[] =
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	49,  38,  32,  27,  23,  20,  10,    		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_45WCPU_DC_TABLE[] =
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	74,  63,  53,  45,  39,  33,  10,    		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

/**
 * @brief Initializes the default TDP (Thermal Design Power) and power limit settings.
 *
 * This function sets the initial values for power limits (PL1, PL2, PL4) based on the system's
 * ACPI mode status and power source (AC or DC). It uses different tables or fixed values depending
 * on whether the system is in ACPI mode or not, and whether it is running on AC or DC power.
 *
 * The computed power limits are stored in global variables and are also copied into PECI buffer arrays.
 *
 * Power limit selection logic:
 * - In ACPI mode:
 *   - If on AC power, use values from DPL*_45WCPU_AC_TABLE.
 *   - If on DC power, use values from DPL*_45WCPU_DC_TABLE.
 * - In non-ACPI mode:
 *   - If on AC power, use fixed values (PL1=45W, PL2=77W, PL4=168W, multiplied by 8).
 *   - If on DC power, use fixed values (PL1=39W, PL2=49W, PL4=74W, multiplied by 8).
 *
 * The results are assigned to both global variables and PECI buffer arrays for further usage.
 */
void TDP_DefaultSetting(void)
{
	// Initial power limit 1/2/4
	BYTE Index;

	if (IS_MASK_SET(u8SYS_MISC1,acpi_os))
	{
		// if in ACPI Mode!!
		if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
		{
			// AC mode!!
			switch (u8Board_Id)
			{
			default:
				PowerLimit1TDP = (DPL1_45WCPU_AC_TABLE[0] << 3);
				PowerLimit2Max = (DPL2_45WCPU_AC_TABLE[0] << 3);
				PowerLimit4Max = (DPL4_45WCPU_AC_TABLE[0] << 3);
				break;
			}
		}
		else
		{
			// DC mode!!
			switch (u8Board_Id)
			{
			default:
				PowerLimit1TDP = (DPL1_45WCPU_DC_TABLE[0] << 3);
				PowerLimit2Max = (DPL2_45WCPU_DC_TABLE[0] << 3);
				PowerLimit4Max = (DPL4_45WCPU_DC_TABLE[0] << 3);
				break;
			}
		}
	}
	else
	{
		// if in Non-ACPI Mode!!
		if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
		{
			// AC mode!!
			switch (u8Board_Id)
			{
			default:
				PowerLimit1TDP = (45*8);
				PowerLimit2Max = (77*8);
				PowerLimit4Max = (168*8);
				break;
			}
		}
		else
		{
			// DC mode!!
			switch (u8Board_Id)
			{
			default:
				PowerLimit1TDP = (39*8);
				PowerLimit2Max = (49*8);
				PowerLimit4Max = (74*8);
				break;
			}
		}
	}

	u16PECI_PL1Watts = PowerLimit1TDP;
	u16PECI_PL2Watts = PowerLimit2Max;
	u16PECI_PL4Watts = PowerLimit4Max;

	for (Index=0; Index<4; Index++)
	{
		PECI_WPL1_Buffer[Index] = PowerLimit1TDP;
		PECI_WPL2_Buffer[Index] = PowerLimit2Max;
		PECI_WPL4_Buffer[Index] = PowerLimit4Max;
	}
}
#endif

/**
 * @brief Adjusts the system P-state (u8SYS_DPLX) based on battery mode and thermal conditions.
 *
 * This function sets the system's dynamic power level (P-state) according to the current battery status,
 * battery validity, and thermal mode. It checks if the system is running on battery and if the battery is valid.
 * Depending on the thermal mode and the battery's remaining state of charge (RSOC), it assigns an appropriate
 * value to u8SYS_DPLX to optimize power consumption and system performance.
 *
 * - In "quiet mode", if RSOC > 10%, sets u8SYS_DPLX to 4; otherwise, sets it to 5.
 * - In other modes, if RSOC > 85%, sets u8SYS_DPLX to 0.
 *   - If RSOC < 10%, sets u8SYS_DPLX to 4.
 *   - Otherwise, sets u8SYS_DPLX to 0.
 *
 * No return value.
 */
#if (PLATFORM_ID == AMD_PLATFORM)
void HookDplxInBatteryMode(void)
{
#ifndef NV_TSP_SUPPORT

	/* setup P-state follow battery capacity */
	if (IS_MASK_SET(u8BAT1_STATUS,bat_in) && IS_MASK_SET(u8BAT1_MISC3,bat1_valid))
	{
		switch (u8THERMAL_MODE & 0x0F)
		{
		case quiet_mode :
			if (u8BAT1_RSOC > 10)
			{
				u8SYS_DPLX = 4;
			}
			else
			{
				u8SYS_DPLX = 5;
			}

			break;

		default:
			if (u8BAT1_RSOC > 85)
			{
				u8SYS_DPLX = 0;
			}
			else
			{
				if (u8BAT1_RSOC < 10)
				{
					u8SYS_DPLX = 4;
				}
				else
				{
					u8SYS_DPLX = 0;
				}
			}

			break;
		}
	}

#endif	/* end of NV_TSP_SUPPORT */
}
#endif	/* end of AMD_PLATFORM */

