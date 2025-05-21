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

#if (PLATFORM_ID == AMD_PLATFORM)
/**
 * @brief Adjusts the system duplex (P-state) settings based on battery mode and status.
 *
 * This function configures the system's duplex mode (u8SYS_DPLX) according to the current
 * battery status, board ID, and thermal mode. It is intended to optimize power usage
 * when the system is running on battery.
 *
 * - For boards with ID K_BOARD_ID_G3TP (with NV TSP function), no action is taken.
 * - For other boards (without NV TSP function), if the battery is present and valid:
 *   - In quiet thermal mode:
 *     - If battery relative state of charge (u8BAT1_RSOC) is above 10%, set duplex to 4.
 *     - Otherwise, set duplex to 5.
 *   - In other thermal modes:
 *     - If battery RSOC > 85%, set duplex to 0.
 *     - If battery RSOC < 10%, set duplex to 4.
 *     - Otherwise, set duplex to 0.
 *
 */
void HookDplxInBatteryMode(void)
{
	switch (u8PMIC_MPS_Id)
	{
	case K_BOARD_ID_G3TP : /* G3TP with NV TSP function*/
		break;

	default : /* w/o NV TSP function */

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

				//#if (PROJECT_PLATFORM != OMEN_G3V)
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

				//#endif
				break;
			}
		}

		break;
	}
}
#endif	/* end of AMD_PLATFORM */

