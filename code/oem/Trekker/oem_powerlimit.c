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

#if (PROJECT_PLATFORM == ENVY_ARL_DIS)
//==========================================================
//					Discrete
//==========================================================
const UINT8 DPL1_45WCPU_AC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	45,  35,  30,  20,  15,  10,  10,  10,    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_45WCPU_AC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	56,  44,  38,  25,  19,  13,  13,  13,  		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_45WCPU_AC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	84,  66,  56,  38,  28,  19,  19,  19,  		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

const UINT8 DPL1_45WCPU_DC_TABLE[] =
{
	//step  00   01   02   03   04   05   06   07
	//============================================
	30,  30,  25,  20,  15,  10,  10,  10, 		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_45WCPU_DC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	44,  38,  31,  25,  19,  13,  13,  13,  		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_45WCPU_DC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	66,  56,  47,  38,  28,  19,  19,  19,  		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

const UINT8 NV_DPL1_45WCPU_DC_TABLE[] =
{
	//step 00    01   02   03   04   05   06   07
	//============================================
	30,  30,  25,  20,  15,  10,  10,  10, 			//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 NV_DPL2_45WCPU_DC_TABLE[] =
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	44,  38,  31,  25,  19,  13,  13,  13,			//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 NV_DPL4_45WCPU_DC_TABLE[] =
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	66,  56,  47,  38,  28,  19,  19,  19,			//write to CPU DPL4 u32Adp_Watt (DPL W)
};

#elif (PROJECT_PLATFORM == ENVY_ARL_UMA_14)
//==========================================================
//					ARL-H UMA 28W
//==========================================================
const UINT8 DPL1_45WCPU_AC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	60,  45,  28,  20,  15,  10,  10,  10,    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_45WCPU_AC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	92,  92,  75,  50,  38,  25,  10,  10,  		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_45WCPU_AC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	140, 140, 113,  75,  56,  38,  10,  10,  		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

const UINT8 DPL1_45WCPU_DC_TABLE[] =
{
	//step  00   01   02   03   04   05   06   07
	//============================================
	35,  31,  28,  25,  22,  20,  20,  20,  		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_45WCPU_DC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	44,  38,  31,  25,  19,  13,  13,  13,  		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_45WCPU_DC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	66,  56,  47,  37,  28,  19,  19,  19,   		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

const UINT8 NV_DPL1_45WCPU_DC_TABLE[] =
{
	//step 00    01   02   03   04   05   06   07
	//============================================
	35,  30,  25,  20,  15,  10,  10,  10,			//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 NV_DPL2_45WCPU_DC_TABLE[] =
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	44,  38,  31,  25,  19,  13,  13,  13,			//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 NV_DPL4_45WCPU_DC_TABLE[] =
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	66,  56,  47,  38,  28,  19,  19,  19,			//write to CPU DPL4 u32Adp_Watt (DPL W)
};

//==========================================================
//					ARL-H UMA 28W NON-ACPI
//==========================================================
const UINT8 DPL1_45WCPU_AC_NON_ACPI_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	40,  30,  20,  15,  10,  9,  8,  8,    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_45WCPU_AC_NON_ACPI_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	92,  75,  50,  38,  25,  25, 8,  8,  		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_45WCPU_AC_NON_ACPI_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	140, 113,  75,  56,  38,  38, 8, 8,  		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

const UINT8 DPL1_45WCPU_DC_NON_ACPI_TABLE[] =
{
	//step  00   01   02   03   04   05   06   07
	//============================================
	35,  30,  25,  20,  15,  10,  10,  10,  		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_45WCPU_DC_NON_ACPI_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	44,  38,  31,  25,  19,  13,  10,  10,  		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_45WCPU_DC_NON_ACPI_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	66,  56,  47,  37,  28,  19,  10,  10,   		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

//==========================================================
//					ARL-U UMA 15W
//==========================================================

const UINT8 DPL1_15WCPU_AC_TABLE[] =
{
	//00   01   02   03   04   05   06   07
	//===========================================//
	30,  25,  22,  20,  18,  16,  6,	6    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_15WCPU_AC_TABLE[] =
{
	//00   01   02   03   04   05   06   07
	//===========================================//
	57,  53,  48,  42,  38,  34,  6,  6,  		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_15WCPU_AC_TABLE[] =
{
	//00   01   02   03   04   05   06   07
	//===========================================//
	90,  80,  71,  63,  56,  50,  6,  6,  		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

const UINT8 DPL1_15WCPU_DC_TABLE[] =
{
	//00   01   02   03   04   05   06   07
	//============================================
	25,  22,  20,  18,  16,  14,  6,  6, 			//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_15WCPU_DC_TABLE[] =
{
	//00   01   02   03   04   05   06   07
	//===========================================//
	43,  39,  34,  31,  27,  24,  6,  6,  		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_15WCPU_DC_TABLE[] =
{
	//00   01   02   03   04   05   06   07
	//===========================================//
	65,  58,  51,  46,  41,  36,  6,  6,  		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

//==========================================================
//					ARL-U UMA 15W NON ACPI
//==========================================================

const UINT8 DPL1_15WCPU_AC_NON_ACPI_TABLE[] =
{
	//00   01   02   03   04   05   06   07
	//===========================================//
	15,  13,  12,  11,  9,  8,  6,	6    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_15WCPU_AC_NON_ACPI_TABLE[] =
{
	//00   01   02   03   04   05   06   07
	//===========================================//
	57,  53,  48,  42,  38,  34,  6,  6,  		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_15WCPU_AC_NON_ACPI_TABLE[] =
{
	//00   01   02   03   04   05   06   07
	//===========================================//
	90,  80,  71,  63,  56,  50,  6,  6,  		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

const UINT8 DPL1_15WCPU_DC_NON_ACPI_TABLE[] =
{
	//00   01   02   03   04   05   06   07
	//============================================
	15,  13,  12,  11,  9,  8,  6,	6 			//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_15WCPU_DC_NON_ACPI_TABLE[] =
{
	//00   01   02   03   04   05   06   07
	//===========================================//
	43,  39,  34,  31,  27,  24,  6,  6,  		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_15WCPU_DC_NON_ACPI_TABLE[] =
{
	//00   01   02   03   04   05   06   07
	//===========================================//
	65,  58,  51,  46,  41,  36,  6,  6,  		//write to CPU DPL4 u32Adp_Watt (DPL W)
};


#elif (PROJECT_PLATFORM == ENVY_RPL_14)

//==========================================================
//					UMA
//==========================================================
const UINT8 DPL1_45WCPU_AC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	60,  45,  30,  20,  15,  10,  10,  10,    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_45WCPU_AC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	92,  92,  75,  50,  38,  25,  10,  10,  		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_45WCPU_AC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	140, 140, 113,  75,  56,  38,  10,  10,  		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

//---------------- ROSC < 30% Start-----------------------------------------------------------------------
const UINT8 DPL2_45WCPU_AC_30_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	80,  80,  60,  50,  38,  25,  10,  10,  		//write to CPU DPL2 u32Adp_Watt (DPL W)
};

const UINT8 DPL4_45WCPU_AC_30_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	110, 110, 90,  75,  56,  38,  10,  10,  		//write to CPU DPL4 u32Adp_Watt (DPL W)
};
//---------------- ROSC < 30% End-----------------------------------------------------------------------

const UINT8 DPL1_45WCPU_DC_TABLE[] =
{
	//step  00   01   02   03   04   05   06   07
	//============================================
	35,  30,  25,  20,  15,  10,  10,  10, 		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_45WCPU_DC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	44,  38,  31,  25,  19,  13,  10,  10,  		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_45WCPU_DC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	66,  56,  47,  38,  28,  19,  10,  10,  		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

const UINT8 NV_DPL1_45WCPU_DC_TABLE[] =
{
	//step 00    01   02   03   04   05   06   07
	//============================================
	35,  30,  25,  20,  15,  10,  10,  10,			//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 NV_DPL2_45WCPU_DC_TABLE[] =
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	44,  38,  31,  25,  19,  13,  10,  10,			//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 NV_DPL4_45WCPU_DC_TABLE[] =
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	66,  56,  47,  38,  28,  19,  10,  10,			//write to CPU DPL4 u32Adp_Watt (DPL W)
};
//==========================================================
//					UMA NON-ACPI
//==========================================================
const UINT8 DPL1_45WCPU_AC_NON_ACPI_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	40,  30,  20,  15,  10,  9,  9,  9, 		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_45WCPU_AC_NON_ACPI_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	92,  75,  50,  38,  25,  25, 9,  9,  		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_45WCPU_AC_NON_ACPI_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	140, 113,  75,  56,  38, 38,  9,  9,  		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

const UINT8 DPL1_45WCPU_DC_NON_ACPI_TABLE[] =
{
	//step  00   01   02   03   04   05   06   07
	//============================================
	35,  30,  25,  20,  15,  10,  10,  10, 		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_45WCPU_DC_NON_ACPI_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	44,  38,  31,  25,  19,  13,  10,  10,  		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_45WCPU_DC_NON_ACPI_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	66,  56,  47,  38,  28,  19,  10,  10,  		//write to CPU DPL4 u32Adp_Watt (DPL W)
};
#else //(PROJECT_PLATFORM == ENVY_ARL_UMA) (PROJECT_PLATFORM == ENVY_RPL)

//==========================================================
//					UMA
//==========================================================
const UINT8 DPL1_45WCPU_AC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	60,  45,  30,  20,  15,  10,  10,  10,    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_45WCPU_AC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	75,  56,  38,  25,  19,  13,  10,  10,  		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_45WCPU_AC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	120, 90,  60,  40,  30,  20,  10,  10,  		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

const UINT8 DPL1_45WCPU_DC_TABLE[] =
{
	//step  00   01   02   03   04   05   06   07
	//============================================
	35,  30,  25,  20,  15,  10,  10,  10, 		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_45WCPU_DC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	44,  38,  31,  25,  19,  13,  10,  10,  		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_45WCPU_DC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	66,  56,  47,  38,  28,  19,  10,  10,  		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

const UINT8 NV_DPL1_45WCPU_DC_TABLE[] =
{
	//step 00    01   02   03   04   05   06   07
	//============================================
	35,  30,  25,  20,  15,  10,  10,  10,			//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 NV_DPL2_45WCPU_DC_TABLE[] =
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	44,  38,  31,  25,  19,  13,  13,  13,			//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 NV_DPL4_45WCPU_DC_TABLE[] =
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	66,  56,  47,  38,  28,  19,  19,  19,			//write to CPU DPL4 u32Adp_Watt (DPL W)
};
#endif //(PROJECT_PLATFORM == ENVY_ARL_DIS)

void TDP_DefaultSetting(void)
{
	// Initial power limit 1/2/4
	BYTE Index;
#if ((PROJECT_PLATFORM == ENVY_ARL_UMA_14) || (PROJECT_PLATFORM == ENVY_RPL_14))

	// if in Non-ACPI Mode!!
	if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
#if (PROJECT_PLATFORM == ENVY_ARL_UMA_14)

			if (u8Board_Id == ARL_U_UMA)
			{
				PowerLimit1TDP = (DPL1_15WCPU_DC_NON_ACPI_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_15WCPU_DC_NON_ACPI_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_15WCPU_DC_NON_ACPI_TABLE[0] * 8);
			}
			else
#endif // (PROJECT_PLATFORM == ENVY_ARL_UMA_14)
			{
				PowerLimit1TDP = (DPL1_45WCPU_DC_NON_ACPI_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_45WCPU_DC_NON_ACPI_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_45WCPU_DC_NON_ACPI_TABLE[0] * 8);
			}
		}
		else
		{
#if (PROJECT_PLATFORM == ENVY_ARL_UMA_14)

			if (u8Board_Id == ARL_U_UMA)
			{
				PowerLimit1TDP = (DPL1_15WCPU_AC_NON_ACPI_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_15WCPU_AC_NON_ACPI_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_15WCPU_AC_NON_ACPI_TABLE[0] * 8);
			}
			else
#endif // (PROJECT_PLATFORM == ENVY_ARL_UMA_14)
			{
				PowerLimit1TDP = (DPL1_45WCPU_AC_NON_ACPI_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_45WCPU_AC_NON_ACPI_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_45WCPU_AC_NON_ACPI_TABLE[0] * 8);
			}
		}
	}
	else
#endif
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			// DC mode!!
			switch (u8Board_Id)
			{
			default:
#if (PROJECT_PLATFORM == ENVY_ARL_DIS)
				PowerLimit1TDP = (DPL1_45WCPU_DC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_45WCPU_DC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_45WCPU_DC_TABLE[0] * 8);
#else
				PowerLimit1TDP = (DPL1_45WCPU_DC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_45WCPU_DC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_45WCPU_DC_TABLE[0] * 8);
#endif
				break;
#if (PROJECT_PLATFORM == ENVY_ARL_UMA_14)

			case ARL_U_UMA:
				PowerLimit1TDP = (DPL1_15WCPU_DC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_15WCPU_DC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_15WCPU_DC_TABLE[0] * 8);
				break;
#endif
			}
		}
		else
		{
			// AC mode!!
			switch (u8Board_Id)
			{
			default:
#ifdef SUP_Low_Power_OCP
				if (IS_MASK_SET(BatOCPStep, AcBatOCPStep))
				{
					PowerLimit1TDP = (DPL1_45WCPU_AC_TABLE[0] * 8);
					PowerLimit2Max = (DPL2_45WCPU_AC_30_TABLE[0] * 8);
					PowerLimit4Max = (DPL4_45WCPU_AC_30_TABLE[0] * 8);
				}
				else
#endif
				{
#if (PROJECT_PLATFORM == ENVY_ARL_DIS)
					PowerLimit1TDP = (DPL1_45WCPU_AC_TABLE[0] * 8);
					PowerLimit2Max = (DPL2_45WCPU_AC_TABLE[0] * 8);
					PowerLimit4Max = (DPL4_45WCPU_AC_TABLE[0] * 8);
#else
					PowerLimit1TDP = (DPL1_45WCPU_AC_TABLE[0] * 8);
					PowerLimit2Max = (DPL2_45WCPU_AC_TABLE[0] * 8);
					PowerLimit4Max = (DPL4_45WCPU_AC_TABLE[0] * 8);
#endif
				}

				break;
#if (PROJECT_PLATFORM == ENVY_ARL_UMA_14)

			case ARL_U_UMA:
				PowerLimit1TDP = (DPL1_15WCPU_AC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_15WCPU_AC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_15WCPU_AC_TABLE[0] * 8);
				break;
#endif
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


void Set_PLx_OCP_Buff(void)
{
#if ((PROJECT_PLATFORM == ENVY_ARL_UMA_14) || (PROJECT_PLATFORM == ENVY_RPL_14))

	// if in Non-ACPI Mode!!
	if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
#if (PROJECT_PLATFORM == ENVY_ARL_UMA_14)

			if (u8Board_Id == ARL_U_UMA)
			{
				PowerLimit1TDP = (DPL1_15WCPU_DC_NON_ACPI_TABLE[u8DPLX] * 8);
				PowerLimit2Max = (DPL2_15WCPU_DC_NON_ACPI_TABLE[u8DPLX] * 8);
				PowerLimit4Max = (DPL4_15WCPU_DC_NON_ACPI_TABLE[u8DPLX] * 8);
			}
			else
#endif // (PROJECT_PLATFORM == ENVY_ARL_UMA_14)
			{
				PowerLimit1TDP = (DPL1_45WCPU_DC_NON_ACPI_TABLE[u8DPLX] * 8);
				PowerLimit2Max = (DPL2_45WCPU_DC_NON_ACPI_TABLE[u8DPLX] * 8);
				PowerLimit4Max = (DPL4_45WCPU_DC_NON_ACPI_TABLE[u8DPLX] * 8);
			}
		}
		else
		{
#if (PROJECT_PLATFORM == ENVY_ARL_UMA_14)

			if (u8Board_Id == ARL_U_UMA)
			{
				PowerLimit1TDP = (DPL1_15WCPU_AC_NON_ACPI_TABLE[u8DPLX] * 8);
				PowerLimit2Max = (DPL2_15WCPU_AC_NON_ACPI_TABLE[u8DPLX] * 8);
				PowerLimit4Max = (DPL4_15WCPU_AC_NON_ACPI_TABLE[u8DPLX] * 8);
			}
			else
#endif // (PROJECT_PLATFORM == ENVY_ARL_UMA_14)
			{
				PowerLimit1TDP = (DPL1_45WCPU_AC_NON_ACPI_TABLE[u8DPLX] * 8);
				PowerLimit2Max = (DPL2_45WCPU_AC_NON_ACPI_TABLE[u8DPLX] * 8);
				PowerLimit4Max = (DPL4_45WCPU_AC_NON_ACPI_TABLE[u8DPLX] * 8);
			}
		}
	}
	else
#endif //((PROJECT_PLATFORM == ENVY_ARL_UMA_14) || (PROJECT_PLATFORM == ENVY_RPL_14))
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			// DC mode!!
			switch (u8Board_Id)
			{
			default:
#if (PROJECT_PLATFORM == ENVY_ARL_DIS)
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_45WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_45WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_45WCPU_DC_TABLE[u8DPLX] * 8);
#else
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_45WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_45WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_45WCPU_DC_TABLE[u8DPLX] * 8);
#endif
				break;
#if (PROJECT_PLATFORM == ENVY_ARL_UMA_14)

			case ARL_U_UMA:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_15WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_15WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_15WCPU_DC_TABLE[u8DPLX] * 8);
				break;
#endif
			}
		}
		else
		{
			// AC mode!!
			switch (u8Board_Id)
			{
			default:
#ifdef SUP_Low_Power_OCP
				if (IS_MASK_SET(BatOCPStep, AcBatOCPStep))
				{
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_45WCPU_AC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_45WCPU_AC_30_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_45WCPU_AC_30_TABLE[u8DPLX] * 8);
				}
				else
#endif
				{
#if (PROJECT_PLATFORM == ENVY_ARL_DIS)
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_45WCPU_AC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_45WCPU_AC_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_45WCPU_AC_TABLE[u8DPLX] * 8);
#else
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_45WCPU_AC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_45WCPU_AC_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_45WCPU_AC_TABLE[u8DPLX] * 8);
#endif
				}

				break;
#if (PROJECT_PLATFORM == ENVY_ARL_UMA_14)

			case ARL_U_UMA:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_15WCPU_AC_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_15WCPU_AC_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_15WCPU_AC_TABLE[u8DPLX] * 8);
				break;
#endif
			}
		}
	}

#ifdef SUP_MODS_PLX

	if (IS_MASK_SET(u8Factory_MODS, MODS_ON))
	{
		PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_45WCPU_AC_TABLE[1] * 8);
		PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_45WCPU_AC_TABLE[1] * 8);
		PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_45WCPU_AC_TABLE[1] * 8);
	}

#endif //SUP_MODS_PLX
}

void SetCPUPLxSetting(void)
{
	UINT8 Index;
#if ((PROJECT_PLATFORM == ENVY_ARL_UMA_14) || (PROJECT_PLATFORM == ENVY_RPL_14))

	// if in Non-ACPI Mode!!
	if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
#if (PROJECT_PLATFORM == ENVY_ARL_UMA_14)

			if (u8Board_Id == ARL_U_UMA)
			{
				PowerLimit1TDP = (DPL1_15WCPU_DC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_15WCPU_DC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_15WCPU_DC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
			}
			else
#endif // (PROJECT_PLATFORM == ENVY_ARL_UMA_14)
			{
				PowerLimit1TDP = (DPL1_45WCPU_DC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_45WCPU_DC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_45WCPU_DC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
			}
		}
		else
		{
#if (PROJECT_PLATFORM == ENVY_ARL_UMA_14)

			if (u8Board_Id == ARL_U_UMA)
			{
				PowerLimit1TDP = (DPL1_15WCPU_AC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_15WCPU_AC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_15WCPU_AC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
			}
			else
#endif // (PROJECT_PLATFORM == ENVY_ARL_UMA_14)
			{
				PowerLimit1TDP = (DPL1_45WCPU_AC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_45WCPU_AC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_45WCPU_AC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
			}
		}
	}
	else
#endif //((PROJECT_PLATFORM == ENVY_ARL_UMA_14) || (PROJECT_PLATFORM == ENVY_RPL_14))
	{
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			if (IS_MASK_SET(u8BAT1_STATUS, bat_in)
					&& IS_MASK_SET(u8BAT1_MISC3, bat1_valid)
					//&& IS_MASK_SET(BatOCPStep, AcBatOCPStep))
			   )
			{
#ifdef SUP_Low_Power_OCP

				if (IS_MASK_SET(BatOCPStep, AcBatOCPStep))
				{
					PowerLimit1TDP = (DPL1_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_45WCPU_AC_30_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_45WCPU_AC_30_TABLE[u8DPLX_MIN] * 8);
				}
				else
#endif
				{
#if (PROJECT_PLATFORM == ENVY_ARL_UMA_14)

					if (u8Board_Id == ARL_U_UMA)
					{
						PowerLimit1TDP = (DPL1_15WCPU_AC_TABLE[u8DPLX_MIN] * 8);
						PowerLimit2Max = (DPL2_15WCPU_AC_TABLE[u8DPLX_MIN] * 8);
						PowerLimit4Max = (DPL4_15WCPU_AC_TABLE[u8DPLX_MIN] * 8);
					}
					else
#endif // (PROJECT_PLATFORM == ENVY_ARL_UMA_14)
					{
						PowerLimit1TDP = (DPL1_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
						PowerLimit2Max = (DPL2_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
						PowerLimit4Max = (DPL4_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
					}
				}
			}
			else
			{
#if (PROJECT_PLATFORM == ENVY_ARL_UMA_14)

				if (u8Board_Id == ARL_U_UMA)
				{
					PowerLimit1TDP = (DPL1_15WCPU_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_15WCPU_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_15WCPU_AC_TABLE[u8DPLX_MIN] * 8);
				}
				else
#endif // (PROJECT_PLATFORM == ENVY_ARL_UMA_14)
				{
					PowerLimit1TDP = (DPL1_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
				}
			}
		}
		else
		{
#if (PROJECT_PLATFORM == ENVY_ARL_UMA_14)

			if (u8Board_Id == ARL_U_UMA)
			{
				PowerLimit1TDP = (DPL1_15WCPU_DC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_15WCPU_DC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_15WCPU_DC_TABLE[u8DPLX_MIN] * 8);
			}
			else
#endif // (PROJECT_PLATFORM == ENVY_ARL_UMA_14)
			{
				if (IS_MASK_SET(u8NV_Status, nv_driver_en))
				{
					PowerLimit1TDP = (NV_DPL1_45WCPU_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (NV_DPL2_45WCPU_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (NV_DPL4_45WCPU_DC_TABLE[u8DPLX_MIN] * 8);
				}
				else
				{
					PowerLimit1TDP = (DPL1_45WCPU_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_45WCPU_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_45WCPU_DC_TABLE[u8DPLX_MIN] * 8);
				}
			}
		}
	}

	u16PECI_PL1Watts = PowerLimit1TDP;
	u16PECI_PL2Watts = PowerLimit2Max;
	u16PECI_PL4Watts = PowerLimit4Max;

	for (Index = 0; Index < 4; Index++)
	{
		PECI_WPL1_Buffer[Index] = PowerLimit1TDP;
		PECI_WPL2_Buffer[Index] = PowerLimit2Max;
		PECI_WPL4_Buffer[Index] = PowerLimit4Max;
	}
}


/*
 * Setup GPU D-stae
 */
#if (PLATFORM_ID==INTEL_PLATFORM)
void SetupGPUDxState(void)
{
	switch (u8DPLX)
	{
	case 0:
		if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD1;
		}
		else
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD2;
		}

		break;

	case 1:
		if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD1;
		}
		else
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD2;
		}

		break;

	case 2:
		if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD1;
		}
		else
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD2;
		}

		break;

	case 3:
		if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD2;
		}
		else
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD3;
		}

		break;

	case 4:
		if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD2;
		}
		else
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD4;
		}

		break;

	case 5:
		if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD5;
		}
		else
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD5;
		}

		break;

	case 6:
		GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD5;
		SET_MASK(u8SYS_MISC2,gpu_ocp_protect);
		break;

	default:
		break;
	}

	//gpu_set_dx_buffer();
}

void IntelSetSystemPowerState(UINT8 table_id)
{
#ifdef SUP_Reload_PLx_Delay_AC

	if (DPLx_AC_Delay_Cnt != 0)
	{
		return;
	}

#endif //SUP_Reload_PLx_Delay_AC
#if (PLATFORM_ID == INTEL_PLATFORM)
	u8PState_Table_Id = table_id;

	if (IS_MASK_SET(u8BIOS_OPTION_MODE, thermal_factory_mode))
	{
		u8DPLX_MIN = DPLX_PERFORMANCE;
	}
	else
	{
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			switch (u8SMART_ADAPTER_STATUS)
			{
			case ADP_WMI_Light:
#if (PROJECT_PLATFORM == ENVY_ARL_UMA_14)
				if (u8Board_Id == ARL_U_UMA)
				{
					u8DPLX_MIN = DPLX_AC_LIGHT_15W;
				}
				else
#endif
				{
#if ((PROJECT_PLATFORM == ENVY_ARL_UMA)	|| (PROJECT_PLATFORM == ENVY_RPL) || (PROJECT_PLATFORM == ENVY_ARL_UMA_14) || (PROJECT_PLATFORM == ENVY_RPL_14))

					if (u8Adapter_Id == ADP_PD_65W)
					{
						u8DPLX_MIN = DPLX_AC_LIGHT_65W;
					}
					else
#endif
					{
						u8DPLX_MIN = DPLX_AC_LIGHT;
					}
				}

				break;

			case ADP_WMI_Small :	/* DC Mode */
			case ADP_WMI_Unknow :
				u8DPLX_MIN = DPLX_DC_MODE;
				break;

			case ADP_WMI_Regular:
			default:
#ifdef SUP_PROT_NVDC
				if (IS_MASK_SET(u8SYS_MISC5, EC_Prot_NVDC))
				{
					u8DPLX_MIN = DPLX_PROT_NVDC;
				}
				else
#endif
				{
					if (u8THERMAL_MODE == performance_mode)
					{
						u8DPLX_MIN = DPLX_PERFORMANCE;
					}
					else
					{
#if (PROJECT_PLATFORM == ENVY_ARL_UMA_14)

						if (u8Board_Id == ARL_U_UMA)
						{
							u8DPLX_MIN = DPLX_INITIAL_15W;
						}
						else
#endif
						{
							u8DPLX_MIN = DPLX_INITIAL;
						}
					}
				}

				break;
			}
		}
		else
		{
			/* DC mode. */
			u8DPLX_MIN = DPLX_DC_MODE;
		}
	}

	RamDebug(0xFA);
	RamDebug(u8PState_Table_Id);
	//RamDebug(u8DPLX_MIN);
	SetCPUPLxSetting();
#endif
}

#ifdef SUP_Reload_PLx_Delay_AC
void Reload_PLx_Delay_AC(void)
{
	if (DPLx_AC_Delay_Cnt != 0)
	{
		DPLx_AC_Delay_Cnt--;

		if (DPLx_AC_Delay_Cnt == 0)
		{
			IntelSetSystemPowerState(PState_ACIn_Delay);
		}
	}
}
#endif //SUP_Reload_PLx_Delay_AC

#endif	/* end of (PLATFORM_ID==INTEL_PLATFORM) */

void PECI_Dynamic_Set(void)
{
#if (PROJECT_PLATFORM == ENVY_ARL_DIS)
	u16PL1_HiLimit_Watt = (45*8);		// 45W
	u16PL1_LoLimit_Watt = (25*8);		// 25W
	u8Thermistor_Temp_HiLimit = 59;
	u8Thermistor_Temp_LoLimit = 55;
#elif (PROJECT_PLATFORM == ENVY_ARL_UMA)
	u16PL1_HiLimit_Watt = (60*8);		// 60W
	u16PL1_LoLimit_Watt = (45*8);		// 45W
	u8Thermistor_Temp_HiLimit = 57;
	u8Thermistor_Temp_LoLimit = 53;
#elif (PROJECT_PLATFORM == ENVY_RPL)
	u16PL1_HiLimit_Watt = (60*8);		// 60W
	u16PL1_LoLimit_Watt = (45*8);		// 45W
	u8Thermistor_Temp_HiLimit = 57;
	u8Thermistor_Temp_LoLimit = 53;
#elif (PROJECT_PLATFORM == ENVY_ARL_UMA_14)

	if (u8Board_Id == ARL_U_UMA)
	{
		u16PL1_HiLimit_Watt = (30*8);
		u16PL1_LoLimit_Watt = (15*8);
		u8Thermistor_Temp_HiLimit = 52;
		u8Thermistor_Temp_LoLimit = 49;
	}
	else
	{
		u16PL1_HiLimit_Watt = (60*8);		// 60W
		u16PL1_LoLimit_Watt = (40*8);		// 40W
		u8Thermistor_Temp_HiLimit = 55;
		u8Thermistor_Temp_LoLimit = 52;
	}

#else // (PROJECT_PLATFORM == ENVY_RPL_14)
	u16PL1_HiLimit_Watt = (60*8);		// 60W
	u16PL1_LoLimit_Watt = (40*8);		// 40W
	u8Thermistor_Temp_HiLimit = 55;
	u8Thermistor_Temp_LoLimit = 52;
#endif
}

#ifdef SUP_PROT_NVDC

#define DEBUG_PROT_NVDC					FALSE

#if (DEBUG_PROT_NVDC)
	#define PROT_NVDC_RamDebug(x)          RamDebug(x)
#else
	#define PROT_NVDC_RamDebug(x)          {}
#endif

void Protect_NVDC_Detect(void)
{
	// AC+DC
	if ((IS_MASK_SET(u8POWER_FLAG1, adapter_in))
			&& (IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
			&& (IS_MASK_CLEAR(u8BIOS_OPTION_MODE, thermal_factory_mode))
	   )
	{
		if ((u8Adapter_Id == ADP_PD_100W)
				|| (u8Adapter_Id == ADP_PD_90W)
		   )
		{
			if (PROT_NVDC_Timer != 0)
			{
				PROT_NVDC_Timer--;
			}
			else
			{
				if (IS_MASK_CLEAR(u8SYS_MISC5, EC_Prot_NVDC))
				{
					if ((u8BAT1_RSOC <= PROT_NVDC_EN_RSOC)
							&& ((u16BAT1_Rate < 100) || (u16BAT1_Rate & 0x8000))
					   )
					{
						SET_MASK(u8SYS_MISC5, EC_Prot_NVDC);
						IntelSetSystemPowerState(PState_Prot_NVDC_En);
						PROT_NVDC_RamDebug(0xCA);
					}
				}
				else
				{
					if (u8BAT1_RSOC >= PROT_NVDC_DIS_RSOC)
					{
						CLEAR_MASK(u8SYS_MISC5, EC_Prot_NVDC);
						IntelSetSystemPowerState(PState_Prot_NVDC_Dis);
						PROT_NVDC_RamDebug(0xCB);
					}
				}
			}
		}
		else
		{
			if (IS_MASK_SET(u8SYS_MISC5, EC_Prot_NVDC))
			{
				CLEAR_MASK(u8SYS_MISC5, EC_Prot_NVDC);
				IntelSetSystemPowerState(PState_Prot_NVDC_Dis);
			}

			PROT_NVDC_Timer = PROT_NVDC_Timer_Limit;
		}
	}
	else
	{
		if (IS_MASK_SET(u8SYS_MISC5, EC_Prot_NVDC))
		{
			CLEAR_MASK(u8SYS_MISC5, EC_Prot_NVDC);
			IntelSetSystemPowerState(PState_Prot_NVDC_Dis);
		}

		PROT_NVDC_Timer = PROT_NVDC_Timer_Limit;
	}
}
#endif //SUP_PROT_NVDC

UINT8 PECI_Dynamic_Temp(void)
{
#if (PROJECT_PLATFORM == ENVY_ARL_DIS)
	return u8THERMISTOR3_TEMP;	//TM6
#elif (PROJECT_PLATFORM == ENVY_ARL_UMA)
	return u8THERMISTOR1_TEMP;	//TM6
#elif (PROJECT_PLATFORM == ENVY_RPL)
	return u8THERMISTOR1_TEMP;	//TM6
#elif (PROJECT_PLATFORM == ENVY_ARL_UMA_14)

	if (u8Board_Id == ARL_U_UMA)
	{
		return u8THERMISTOR1_TEMP;	//TM6
	}
	else
	{
		return u8THERMISTOR1_TEMP;	//TM6
	}

#else // (PROJECT_PLATFORM == ENVY_RPL_14)
	return u8THERMISTOR1_TEMP;	//TM6
#endif
}


#endif // (SEPARATE_POWER_LIMIT)
