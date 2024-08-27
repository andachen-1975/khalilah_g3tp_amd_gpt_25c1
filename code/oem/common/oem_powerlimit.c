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


#ifdef Seperate_Power_Limit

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
