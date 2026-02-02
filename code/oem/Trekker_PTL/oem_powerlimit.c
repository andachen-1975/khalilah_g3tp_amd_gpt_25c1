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

#if (PROJECT_PLATFORM == ENVY_PTL_DIS)
//==========================================================
//					Discrete
//==========================================================
// Create by HWPM Ward
const UINT8 HWPM_DPL1_DC_70W_DEF_TABLE[] =
{
	35,  35,  35,  30,
};
const UINT8 HWPM_DPL1_DC_83W_DEF_TABLE[] =
{
	40,  40,  40,  35,
};

const UINT8 HWPM_DPL1_DC_70W_PEF_TABLE[] =
{
	45,  45,  45,  40,
};
const UINT8 HWPM_DPL1_DC_83W_PEF_TABLE[] =
{
	50,  50,  50,  45,
};

const UINT8 HWPM_DPL2_DC_70W_TABLE[] =
{
	65,  65,  65,  65,
};
const UINT8 HWPM_DPL2_DC_83W_TABLE[] =
{
	65,  65,  65,  65,
};

const UINT8 HWPM_DPL4_DC_70W_TABLE[] =
{
	140,  135,  130,  115,
};
const UINT8 HWPM_DPL4_DC_83W_TABLE[] =
{
	155,  145,  135,  120,
};


#elif (PROJECT_PLATFORM == ENVY_PTL_UMA) //(PROJECT_PLATFORM == ENVY_PTL_UAM)

//==========================================================
//					UMA
//==========================================================

// Create by HWPM Ward
const UINT8 HWPM_DPL1_DC_70W_TABLE[] =
{
	45,  45,  45,  40,
};
const UINT8 HWPM_DPL1_DC_83W_TABLE[] =
{
	50,  50,  50,  45,
};

const UINT8 HWPM_DPL2_DC_70W_TABLE[] =
{
	65,  65,  65,  65,
};
const UINT8 HWPM_DPL2_DC_83W_TABLE[] =
{
	65,  65,  65,  65,
};

const UINT8 HWPM_DPL4_DC_70W_TABLE[] =
{
	140,  135,  125,  110,
};
const UINT8 HWPM_DPL4_DC_83W_TABLE[] =
{
	155,  145,  130,  115,
};

#else
//==========================================================
//					Agusta_PTL_UMA
//==========================================================

//=======================  AC  =============================

//=======================  ACPI  ===========================
const UINT8 DPL1_AC_TABLE[3][8] =
{
	//H12Xe/H484
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{60,  55,  45,  35,  25,  10,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H444
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{60,  55,  45,  35,  25,  10,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H404
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{28,  25,  22,  20,  18,  16,  10,  10,}    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_AC_TABLE[3][8] =
{
	//H12Xe/H484
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{80,  80,  64,  50,  40,  25,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H444
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{80,  80,  64,  50,  40,  25,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H404
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{55,  53,  48,  42,  38,  34,  10,  10,}    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_AC_TABLE[3][8] =
{
	//H12Xe/H484
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{140,  140,  96,  75,  60,  38,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H444
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{140,  140,  96,  75,  60,  38,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H404
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{90,  80,  71,  63,  56,  50,  10,  10,}    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};

//=======================  ACPI and Below 30% ===========================
const UINT8 DPL1_30P_AC_TABLE[2][8] =
{
	//H12Xe/H484
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{60,  55,  45,  35,  25,  10,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H444
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{60,  55,  45,  35,  25,  10,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_30P_AC_TABLE[2][8] =
{
	//H12Xe/H484
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{80,  80,  60,  50,  40,  25,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H444
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{80,  80,  60,  50,  40,  25,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_30P_AC_TABLE[2][8] =
{
	//H12Xe/H484
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{110,  110,  90,  75,  60,  38,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H444
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{110,  110,  90,  75,  60,  38,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};

//======================= DC ===============================
const UINT8 DPL1_DC_TABLE[3][8] =
{
	//H12Xe/H484
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{35,  30,  25,  20,  15,  10,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H444
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{35,  30,  25,  20,  15,  10,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H404
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{28,  22,  20,  18,  16,  14,  10,  10,}    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_DC_TABLE[3][8] =
{
	//H12Xe/H484
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{44,  38,  31,  25,  19,  13,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H444
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{44,  38,  31,  25,  19,  13,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H404
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{35,  31,  28,  25,  22,  20,  20,  20,}    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_DC_TABLE[3][8] =
{
	//H12Xe/H484
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{96,  82,  68,  55,  41,  27,  27,  27,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H444
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{96,  82,  68,  55,  41,  27,  27,  27,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H404
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{80,  71,  63,  56,  50,  45,  45,  45,}    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};

//=======================  Non ACPI  ========================

const UINT8 DPL1_AC_NON_ACPI_TABLE[2][8] =
{
	//H12Xe/H484/H444
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{40,  30,  20,  15,  10,  9,  9,  9,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H404
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{15,  13,  12,  11,  9,  8,  8,  8,}    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_AC_NON_ACPI_TABLE[2][8] =
{
	//H12Xe/H484/H444
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{92,  75,  50,  38,  25,  25,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H404
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{57,  53,  48,  42,  38,  34,  10,  10,}    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_AC_NON_ACPI_TABLE[2][8] =
{
	//H12Xe/H484/H444
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{140,  113,  75,  56,  38,  38,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H404
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{65,  58,  51,  46,  41,  36,  10,  10,}    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
//======================= DC ===============================
const UINT8 DPL1_DC_NON_ACPI_TABLE[2][8] =
{
	//H12Xe/H484/H444
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{35,  30,  25,  20,  15,  10,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H404
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{28,  22,  20,  18,  16,  14,  10,  10,}    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL2_DC_NON_ACPI_TABLE[2][8] =
{
	//H12Xe/H484/H444
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{44,  38,  31,  25,  19,  13,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H404
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{43,  39,  34,  31,  27,  24,  10,  10,}    			//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_DC_NON_ACPI_TABLE[2][8] =
{
	//H12Xe/H484/H444
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{66,  56,  47,  38,  28,  19,  10,  10,},    		//write to CPU DPL1 u32Adp_Watt (DPL W)
	//H404
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	{65,  58,  51,  46,  41,  36,  10,  10,}    		//write to CPU DPL1 u32Adp_Watt (DPL W)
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
#endif
void TDP_DefaultSetting(void)
{
#if (PROJECT_PLATFORM == Agusta_PTL_UMA)
	// Initial power limit 1/2/4
	BYTE Index;

	// if in Non-ACPI Mode!!
	if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			// DC mode!!
			switch (u8Board_Id)
			{
			case PTL_H_UMA_H12Xe    :
			case PTL_H_UMA_H484_4Xe :
			case PTL_H_UMA_H444_10Xe :
				PowerLimit1TDP = (DPL1_DC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_DC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_DC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				break;

			case PTL_H_UMA_H404_4Xe :
				PowerLimit1TDP = (DPL1_DC_NON_ACPI_TABLE[1][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_DC_NON_ACPI_TABLE[1][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_DC_NON_ACPI_TABLE[1][u8DPLX_MIN] * 8);
				break;

			default:
				PowerLimit1TDP = (DPL1_DC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_DC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_DC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				break;
			}
		}
		else
		{
			// AC mode!!
			switch (u8Board_Id)
			{
			case PTL_H_UMA_H12Xe    :
			case PTL_H_UMA_H484_4Xe :
			case PTL_H_UMA_H444_10Xe :
				PowerLimit1TDP = (DPL1_AC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_AC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_AC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				break;

			case PTL_H_UMA_H404_4Xe :
				PowerLimit1TDP = (DPL1_AC_NON_ACPI_TABLE[1][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_AC_NON_ACPI_TABLE[1][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_AC_NON_ACPI_TABLE[1][u8DPLX_MIN] * 8);
				break;

			default:
				PowerLimit1TDP = (DPL1_AC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_AC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_AC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				break;
			}
		}
	}
	else
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			// DC mode!!
			switch (u8Board_Id)
			{
			case PTL_H_UMA_H12Xe    :
			case PTL_H_UMA_H484_4Xe :
				PowerLimit1TDP = (DPL1_DC_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_DC_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_DC_TABLE[0][u8DPLX_MIN] * 8);
				break;

			case PTL_H_UMA_H444_10Xe :
				PowerLimit1TDP = (DPL1_DC_TABLE[1][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_DC_TABLE[1][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_DC_TABLE[1][u8DPLX_MIN] * 8);
				break;

			case PTL_H_UMA_H404_4Xe :
				PowerLimit1TDP = (DPL1_DC_TABLE[2][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_DC_TABLE[2][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_DC_TABLE[2][u8DPLX_MIN] * 8);
				break;

			default:
				PowerLimit1TDP = (DPL1_DC_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_DC_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_DC_TABLE[0][u8DPLX_MIN] * 8);
				break;
			}
		}
		else
		{
			// AC mode!!
			switch (u8Board_Id)
			{
			case PTL_H_UMA_H12Xe    :
			case PTL_H_UMA_H484_4Xe :
#ifdef SUP_Low_Power_OCP
				if (IS_MASK_SET(BatOCPStep, AcBatOCPStep))
				{
					PowerLimit1TDP = (DPL1_30P_AC_TABLE[0][u8DPLX] * 8);
					PowerLimit2Max = (DPL2_30P_AC_TABLE[0][u8DPLX] * 8);
					PowerLimit4Max = (DPL4_30P_AC_TABLE[0][u8DPLX] * 8);
				}
				else
#endif
				{
					PowerLimit1TDP = (DPL1_AC_TABLE[0][u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_AC_TABLE[0][u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_AC_TABLE[0][u8DPLX_MIN] * 8);
				}

				break;

			case PTL_H_UMA_H444_10Xe :
#ifdef SUP_Low_Power_OCP
				if (IS_MASK_SET(BatOCPStep, AcBatOCPStep))
				{
					PowerLimit1TDP = (DPL1_30P_AC_TABLE[0][u8DPLX] * 8);
					PowerLimit2Max = (DPL2_30P_AC_TABLE[0][u8DPLX] * 8);
					PowerLimit4Max = (DPL4_30P_AC_TABLE[0][u8DPLX] * 8);
				}
				else
#endif
				{
					PowerLimit1TDP = (DPL1_AC_TABLE[1][u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_AC_TABLE[1][u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_AC_TABLE[1][u8DPLX_MIN] * 8);
				}

				break;

			case PTL_H_UMA_H404_4Xe :
				PowerLimit1TDP = (DPL1_AC_TABLE[2][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_AC_TABLE[2][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_AC_TABLE[2][u8DPLX_MIN] * 8);
				break;

			default:
				PowerLimit1TDP = (DPL1_AC_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_AC_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_AC_TABLE[0][u8DPLX_MIN] * 8);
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

#endif
}


void Set_PLx_OCP_Buff(void)
{
#if (PROJECT_PLATFORM == Agusta_PTL_UMA)

	// if in Non-ACPI Mode!!
	if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			// DC mode!!
			switch (u8Board_Id)
			{
			case PTL_H_UMA_H12Xe    :
			case PTL_H_UMA_H484_4Xe :
			case PTL_H_UMA_H444_10Xe :
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_DC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_DC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_DC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				break;

			case PTL_H_UMA_H404_4Xe :
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_DC_NON_ACPI_TABLE[1][u8DPLX_MIN] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_DC_NON_ACPI_TABLE[1][u8DPLX_MIN] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_DC_NON_ACPI_TABLE[1][u8DPLX_MIN] * 8);
				break;

			default:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_DC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_DC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_DC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				break;
			}
		}
		else
		{
			// AC mode!!
			switch (u8Board_Id)
			{
			case PTL_H_UMA_H12Xe    :
			case PTL_H_UMA_H484_4Xe :
			case PTL_H_UMA_H444_10Xe :
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_AC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_AC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_AC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				break;

			case PTL_H_UMA_H404_4Xe :
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_AC_NON_ACPI_TABLE[1][u8DPLX_MIN] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_AC_NON_ACPI_TABLE[1][u8DPLX_MIN] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_AC_NON_ACPI_TABLE[1][u8DPLX_MIN] * 8);
				break;

			default:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_AC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_AC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_AC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				break;
			}
		}
	}
	else
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			// DC mode!!
			switch (u8Board_Id)
			{
			case PTL_H_UMA_H12Xe    :
			case PTL_H_UMA_H484_4Xe :
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_DC_TABLE[0][u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_DC_TABLE[0][u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_DC_TABLE[0][u8DPLX] * 8);
				break;

			case PTL_H_UMA_H444_10Xe :
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_DC_TABLE[1][u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_DC_TABLE[1][u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_DC_TABLE[1][u8DPLX] * 8);
				break;

			case PTL_H_UMA_H404_4Xe :
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_DC_TABLE[2][u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_DC_TABLE[2][u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_DC_TABLE[2][u8DPLX] * 8);
				break;

			default:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_DC_TABLE[0][u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_DC_TABLE[0][u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_DC_TABLE[0][u8DPLX] * 8);
				break;
			}
		}
		else
		{
			// AC mode!!
			switch (u8Board_Id)
			{
			case PTL_H_UMA_H12Xe    :
			case PTL_H_UMA_H484_4Xe :
				if (u8BAT1_RSOC >= 40)
				{
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_AC_TABLE[0][u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_AC_TABLE[0][u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_AC_TABLE[0][u8DPLX] * 8);
				}
				else
				{
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_30P_AC_TABLE[0][u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_30P_AC_TABLE[0][u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_30P_AC_TABLE[0][u8DPLX] * 8);
				}

				break;

			case PTL_H_UMA_H444_10Xe :
				if (u8BAT1_RSOC >= 40)
				{
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_AC_TABLE[1][u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_AC_TABLE[1][u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_AC_TABLE[1][u8DPLX] * 8);
				}
				else
				{
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_30P_AC_TABLE[1][u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_30P_AC_TABLE[1][u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_30P_AC_TABLE[1][u8DPLX] * 8);
				}

				break;

			case PTL_H_UMA_H404_4Xe :
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_AC_TABLE[2][u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_AC_TABLE[2][u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_AC_TABLE[2][u8DPLX] * 8);
				break;

			default:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_AC_TABLE[0][u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_AC_TABLE[0][u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_AC_TABLE[0][u8DPLX] * 8);
				break;
			}
		}
	}

#endif
}

void SetCPUPLxSetting(void)
{
	UINT8 Index;
#if (PROJECT_PLATFORM == Agusta_PTL_UMA)

	// if in Non-ACPI Mode!!
	if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			// DC mode!!
			switch (u8Board_Id)
			{
			case PTL_H_UMA_H12Xe    :
			case PTL_H_UMA_H484_4Xe :
			case PTL_H_UMA_H444_10Xe :
				PowerLimit1TDP = (DPL1_DC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_DC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_DC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				break;

			case PTL_H_UMA_H404_4Xe :
				PowerLimit1TDP = (DPL1_DC_NON_ACPI_TABLE[1][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_DC_NON_ACPI_TABLE[1][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_DC_NON_ACPI_TABLE[1][u8DPLX_MIN] * 8);
				break;

			default:
				PowerLimit1TDP = (DPL1_DC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_DC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_DC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				break;
			}
		}
		else
		{
			// AC mode!!
			switch (u8Board_Id)
			{
			case PTL_H_UMA_H12Xe    :
			case PTL_H_UMA_H484_4Xe :
			case PTL_H_UMA_H444_10Xe :
				PowerLimit1TDP = (DPL1_AC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_AC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_AC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				break;

			case PTL_H_UMA_H404_4Xe :
				PowerLimit1TDP = (DPL1_AC_NON_ACPI_TABLE[1][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_AC_NON_ACPI_TABLE[1][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_AC_NON_ACPI_TABLE[1][u8DPLX_MIN]* 8);
				break;

			default:
				PowerLimit1TDP = (DPL1_AC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_AC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_AC_NON_ACPI_TABLE[0][u8DPLX_MIN] * 8);
				break;
			}
		}
	}
	else
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			// DC mode!!
			switch (u8Board_Id)
			{
			case PTL_H_UMA_H12Xe    :
			case PTL_H_UMA_H484_4Xe :
				PowerLimit1TDP = (DPL1_DC_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_DC_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_DC_TABLE[0][u8DPLX_MIN] * 8);
				break;

			case PTL_H_UMA_H444_10Xe :
				PowerLimit1TDP = (DPL1_DC_TABLE[1][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_DC_TABLE[1][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_DC_TABLE[1][u8DPLX_MIN] * 8);
				break;

			case PTL_H_UMA_H404_4Xe :
				PowerLimit1TDP = (DPL1_DC_TABLE[2][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_DC_TABLE[2][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_DC_TABLE[2][u8DPLX_MIN] * 8);
				break;

			default:
				PowerLimit1TDP = (DPL1_DC_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_DC_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_DC_TABLE[0][u8DPLX_MIN] * 8);
				break;
			}
		}
		else
		{
			// AC mode!!
			switch (u8Board_Id)
			{
			case PTL_H_UMA_H12Xe    :
			case PTL_H_UMA_H484_4Xe :
#ifdef SUP_Low_Power_OCP
				if (IS_MASK_SET(BatOCPStep, AcBatOCPStep))
				{
					PowerLimit1TDP = (DPL1_30P_AC_TABLE[0][u8DPLX] * 8);
					PowerLimit2Max = (DPL2_30P_AC_TABLE[0][u8DPLX] * 8);
					PowerLimit4Max = (DPL4_30P_AC_TABLE[0][u8DPLX] * 8);
				}
				else
#endif
				{
					PowerLimit1TDP = (DPL1_AC_TABLE[0][u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_AC_TABLE[0][u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_AC_TABLE[0][u8DPLX_MIN] * 8);
				}

				break;

			case PTL_H_UMA_H444_10Xe :
#ifdef SUP_Low_Power_OCP
				if (IS_MASK_SET(BatOCPStep, AcBatOCPStep))
				{
					PowerLimit1TDP = (DPL1_30P_AC_TABLE[0][u8DPLX] * 8);
					PowerLimit2Max = (DPL2_30P_AC_TABLE[0][u8DPLX] * 8);
					PowerLimit4Max = (DPL4_30P_AC_TABLE[0][u8DPLX] * 8);
				}
				else
#endif
				{
					PowerLimit1TDP = (DPL1_AC_TABLE[1][u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_AC_TABLE[1][u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_AC_TABLE[1][u8DPLX_MIN] * 8);
				}

				break;

			case PTL_H_UMA_H404_4Xe :
				PowerLimit1TDP = (DPL1_AC_TABLE[2][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_AC_TABLE[2][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_AC_TABLE[2][u8DPLX_MIN] * 8);
				break;

			default:
				PowerLimit1TDP = (DPL1_AC_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_AC_TABLE[0][u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_AC_TABLE[0][u8DPLX_MIN] * 8);
				break;
			}
		}
	}

#else

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
	{
		// AC + DC
		if (IS_MASK_SET(u8BAT1_STATUS, bat_in)
				&& IS_MASK_SET(u8BAT1_MISC3, bat1_valid)
				//&& IS_MASK_SET(BatOCPStep, AcBatOCPStep))
		   )
		{
#if (PROJECT_PLATFORM == ENVY_PTL_DIS)

			if (u8BAT1_RSOC < 20)
			{
				PowerLimit1TDP = (((u16PD_SysWatt/2) - 5) * 8);
				PowerLimit2Max = PowerLimit1TDP;
				PowerLimit4Max = PowerLimit1TDP;
			}
			else
			{
				if ((u16PD_SysWatt >= (20*2)) && (u16PD_SysWatt <= (45*2)))
				{
					PowerLimit1TDP = (35 * 8);
					PowerLimit2Max = (45 * 8);
					PowerLimit4Max = (90 * 8);
				}
				else if ((u16PD_SysWatt >= (46*2)) && (u16PD_SysWatt <= (65*2)))
				{
					PowerLimit1TDP = (40 * 8);
					PowerLimit2Max = (50 * 8);
					PowerLimit4Max = (100 * 8);
				}
				else if ((u16PD_SysWatt >= (66*2)) && (u16PD_SysWatt <= (99*2)))
				{
					PowerLimit1TDP = (45 * 8);
					PowerLimit2Max = (55 * 8);
					PowerLimit4Max = (120 * 8);
				}
				else if (u16PD_SysWatt >= (100*2))
				{
					PowerLimit1TDP = (50 * 8);
					PowerLimit2Max = (65 * 8);
					PowerLimit4Max = (140 * 8);
				}
			}

#else

			if (u8BAT1_RSOC < 20)
			{
				PowerLimit1TDP = (((u16PD_SysWatt/2) - 5) * 8);
				PowerLimit2Max = PowerLimit1TDP;
				PowerLimit4Max = PowerLimit1TDP;
			}
			else
			{
				if ((u16PD_SysWatt >= (20*2)) && (u16PD_SysWatt <= (45*2)))
				{
					PowerLimit1TDP = (50 * 8);
					PowerLimit2Max = (63 * 8);
					PowerLimit4Max = (94 * 8);
				}
				else if ((u16PD_SysWatt >= (46*2)) && (u16PD_SysWatt <= (65*2)))
				{
					PowerLimit1TDP = (55 * 8);
					PowerLimit2Max = (68 * 8);
					PowerLimit4Max = (102 * 8);
				}
				else if ((u16PD_SysWatt >= (66*2)) && (u16PD_SysWatt <= (99*2)))
				{
					PowerLimit1TDP = (60 * 8);
					PowerLimit2Max = (75 * 8);
					PowerLimit4Max = (112 * 8);
				}
				else if (u16PD_SysWatt >= (100*2))
				{
					PowerLimit1TDP = (65 * 8);
					PowerLimit2Max = (80 * 8);
					PowerLimit4Max = (238 * 8);
				}

#ifdef HWPM_DEFINE_DPL2

				if (u8CPU_TEMP >= 97)
				{
					if (u8Dynamic_PL2_Cnt < 5)
					{
						u8Dynamic_PL2_Cnt++;
					}

					if (u8Dynamic_PL2_Cnt >= 5)
					{
						PowerLimit2Max = (70 * 8);
					}
				}
				else
				{
					u8Dynamic_PL2_Cnt = 0;
				}

#endif
			}

#endif
		}
		// AC only
		else
		{
			PowerLimit1TDP = (((u16PD_SysWatt/2) - 30) * 8);
			PowerLimit2Max = (((u16PD_SysWatt/2) - 20) * 8);
			//PowerLimit4Max = (u16PD_SysWatt/2) * 8;
#if (PROJECT_PLATFORM == ENVY_PTL_DIS)
			PowerLimit4Max = (84 * 8);
#else
			PowerLimit4Max = (238 * 8);
#endif
		}
	}
	// DC only
	else
	{
		if (u16BAT1_DCAP <= 4550)
		{
#if (PROJECT_PLATFORM == ENVY_PTL_DIS)

			if (u8BAT1_RSOC >= 70) // >= 70%
			{
				if (u8THERMAL_MODE == performance_mode)
				{
					PowerLimit1TDP = (HWPM_DPL1_DC_70W_PEF_TABLE[0] * 8);
				}
				else
				{
					PowerLimit1TDP = (HWPM_DPL1_DC_70W_DEF_TABLE[0] * 8);
				}

				PowerLimit2Max = (HWPM_DPL2_DC_70W_TABLE[0] * 8);
				PowerLimit4Max = (HWPM_DPL4_DC_70W_TABLE[0] * 8);
			}
			else if (u8BAT1_RSOC >= 40) // >= 40%
			{
				if (u8THERMAL_MODE == performance_mode)
				{
					PowerLimit1TDP = (HWPM_DPL1_DC_70W_PEF_TABLE[1] * 8);
				}
				else
				{
					PowerLimit1TDP = (HWPM_DPL1_DC_70W_DEF_TABLE[1] * 8);
				}

				PowerLimit2Max = (HWPM_DPL2_DC_70W_TABLE[1] * 8);
				PowerLimit4Max = (HWPM_DPL4_DC_70W_TABLE[1] * 8);
			}
			else if (u8BAT1_RSOC >= 20) // >= 20%
			{
				if (u8THERMAL_MODE == performance_mode)
				{
					PowerLimit1TDP = (HWPM_DPL1_DC_70W_PEF_TABLE[2] * 8);
				}
				else
				{
					PowerLimit1TDP = (HWPM_DPL1_DC_70W_DEF_TABLE[2] * 8);
				}

				PowerLimit2Max = (HWPM_DPL2_DC_70W_TABLE[2] * 8);
				PowerLimit4Max = (HWPM_DPL4_DC_70W_TABLE[2] * 8);
			}
			else // < 20%
			{
				if (u8THERMAL_MODE == performance_mode)
				{
					PowerLimit1TDP = (HWPM_DPL1_DC_70W_PEF_TABLE[3] * 8);
				}
				else
				{
					PowerLimit1TDP = (HWPM_DPL1_DC_70W_DEF_TABLE[3] * 8);
				}

				PowerLimit2Max = (HWPM_DPL2_DC_70W_TABLE[3] * 8);
				PowerLimit4Max = (HWPM_DPL4_DC_70W_TABLE[3] * 8);
			}

			if (u8THERMAL_MODE == power_saving_mode)
			{
				PowerLimit1TDP = (40 * 8);
				PowerLimit2Max = (65 * 8);
				PowerLimit4Max = (115 * 8);
			}

#else

			if (u8BAT1_RSOC >= 70) // >= 70%
			{
				PowerLimit1TDP = (HWPM_DPL1_DC_70W_TABLE[0] * 8);
				PowerLimit2Max = (HWPM_DPL2_DC_70W_TABLE[0] * 8);
				PowerLimit4Max = (HWPM_DPL4_DC_70W_TABLE[0] * 8);
			}
			else if (u8BAT1_RSOC >= 40) // >= 40%
			{
				PowerLimit1TDP = (HWPM_DPL1_DC_70W_TABLE[1] * 8);
				PowerLimit2Max = (HWPM_DPL2_DC_70W_TABLE[1] * 8);
				PowerLimit4Max = (HWPM_DPL4_DC_70W_TABLE[1] * 8);
			}
			else if (u8BAT1_RSOC >= 20) // >= 20%
			{
				PowerLimit1TDP = (HWPM_DPL1_DC_70W_TABLE[2] * 8);
				PowerLimit2Max = (HWPM_DPL2_DC_70W_TABLE[2] * 8);
				PowerLimit4Max = (HWPM_DPL4_DC_70W_TABLE[2] * 8);
			}
			else // < 20%
			{
				PowerLimit1TDP = (HWPM_DPL1_DC_70W_TABLE[3] * 8);
				PowerLimit2Max = (HWPM_DPL2_DC_70W_TABLE[3] * 8);
				PowerLimit4Max = (HWPM_DPL4_DC_70W_TABLE[3] * 8);
			}

#endif
		}
		else
		{
#if (PROJECT_PLATFORM == ENVY_PTL_DIS)

			if (u8BAT1_RSOC >= 70) // >= 70%
			{
				if (u8THERMAL_MODE == performance_mode)
				{
					PowerLimit1TDP = (HWPM_DPL1_DC_83W_PEF_TABLE[0] * 8);
				}
				else
				{
					PowerLimit1TDP = (HWPM_DPL1_DC_83W_DEF_TABLE[0] * 8);
				}

				PowerLimit2Max = (HWPM_DPL2_DC_83W_TABLE[0] * 8);
				PowerLimit4Max = (HWPM_DPL4_DC_83W_TABLE[0] * 8);
			}
			else if (u8BAT1_RSOC >= 40) // >= 40%
			{
				if (u8THERMAL_MODE == performance_mode)
				{
					PowerLimit1TDP = (HWPM_DPL1_DC_83W_PEF_TABLE[1] * 8);
				}
				else
				{
					PowerLimit1TDP = (HWPM_DPL1_DC_83W_DEF_TABLE[1] * 8);
				}

				PowerLimit2Max = (HWPM_DPL2_DC_83W_TABLE[1] * 8);
				PowerLimit4Max = (HWPM_DPL4_DC_83W_TABLE[1] * 8);
			}
			else if (u8BAT1_RSOC >= 20) // >= 20%
			{
				if (u8THERMAL_MODE == performance_mode)
				{
					PowerLimit1TDP = (HWPM_DPL1_DC_83W_PEF_TABLE[2] * 8);
				}
				else
				{
					PowerLimit1TDP = (HWPM_DPL1_DC_83W_DEF_TABLE[2] * 8);
				}

				PowerLimit2Max = (HWPM_DPL2_DC_83W_TABLE[2] * 8);
				PowerLimit4Max = (HWPM_DPL4_DC_83W_TABLE[2] * 8);
			}
			else // < 20%
			{
				if (u8THERMAL_MODE == performance_mode)
				{
					PowerLimit1TDP = (HWPM_DPL1_DC_83W_PEF_TABLE[3] * 8);
				}
				else
				{
					PowerLimit1TDP = (HWPM_DPL1_DC_83W_DEF_TABLE[3] * 8);
				}

				PowerLimit2Max = (HWPM_DPL2_DC_83W_TABLE[3] * 8);
				PowerLimit4Max = (HWPM_DPL4_DC_83W_TABLE[3] * 8);
			}

			if (u8THERMAL_MODE == power_saving_mode)
			{
				PowerLimit1TDP = (45 * 8);
				PowerLimit2Max = (65 * 8);
				PowerLimit4Max = (120 * 8);
			}

#else

			if (u8BAT1_RSOC >= 70) // >= 70%
			{
				PowerLimit1TDP = (HWPM_DPL1_DC_83W_TABLE[0] * 8);
				PowerLimit2Max = (HWPM_DPL2_DC_83W_TABLE[0] * 8);
				PowerLimit4Max = (HWPM_DPL4_DC_83W_TABLE[0] * 8);
			}
			else if (u8BAT1_RSOC >= 40) // >= 40%
			{
				PowerLimit1TDP = (HWPM_DPL1_DC_83W_TABLE[1] * 8);
				PowerLimit2Max = (HWPM_DPL2_DC_83W_TABLE[1] * 8);
				PowerLimit4Max = (HWPM_DPL4_DC_83W_TABLE[1] * 8);
			}
			else if (u8BAT1_RSOC >= 20) // >= 20%
			{
				PowerLimit1TDP = (HWPM_DPL1_DC_83W_TABLE[2] * 8);
				PowerLimit2Max = (HWPM_DPL2_DC_83W_TABLE[2] * 8);
				PowerLimit4Max = (HWPM_DPL4_DC_83W_TABLE[2] * 8);
			}
			else // < 20%
			{
				PowerLimit1TDP = (HWPM_DPL1_DC_83W_TABLE[3] * 8);
				PowerLimit2Max = (HWPM_DPL2_DC_83W_TABLE[3] * 8);
				PowerLimit4Max = (HWPM_DPL4_DC_83W_TABLE[3] * 8);
			}

#endif
		}
	}

#endif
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
				if (u8Adapter_Id == ADP_PD_65W)
				{
					u8DPLX_MIN = DPLX_AC_LIGHT_65W;
				}
				else
				{
					u8DPLX_MIN = DPLX_AC_LIGHT;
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
						u8DPLX_MIN = DPLX_INITIAL;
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

	//RamDebug(0xFA);
	//RamDebug(u8PState_Table_Id);
	//RamDebug(u8DPLX_MIN);
#if (PROJECT_PLATFORM == Agusta_PTL_UMA)
	SetCPUPLxSetting();
#endif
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
#if (PROJECT_PLATFORM == ENVY_PTL_DIS)
	u16PL1_HiLimit_Watt = 25;
#elif (PROJECT_PLATFORM == ENVY_PTL_UMA)
	u16PL1_HiLimit_Watt = 45;
#else

	switch (u8Board_Id)
	{
	case PTL_H_UMA_H12Xe    :
	case PTL_H_UMA_H484_4Xe :
		u16PL1_HiLimit_Watt = (60*8);
		u16PL1_LoLimit_Watt = (40*8);
		u8Thermistor_Temp_HiLimit = 69;
		u8Thermistor_Temp_LoLimit = 64;
		break;

	case PTL_H_UMA_H444_10Xe:
		u16PL1_HiLimit_Watt = (55*8);
		u16PL1_LoLimit_Watt = (37*8);
		u8Thermistor_Temp_HiLimit = 67;
		u8Thermistor_Temp_LoLimit = 62;
		break;

	case PTL_H_UMA_H404_4Xe :
		u16PL1_HiLimit_Watt = (28*8);
		u16PL1_LoLimit_Watt = (20*8);
		u8Thermistor_Temp_HiLimit = 65;
		u8Thermistor_Temp_LoLimit = 60;
		break;
	}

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
#if (PROJECT_PLATFORM == ENVY_PTL_DIS)
	return u8THERMISTOR1_TEMP;	//TM6
#else //(PROJECT_PLATFORM == ENVY_PTL_UMA)
	return u8THERMISTOR1_TEMP;	//TM6
#endif
}


#endif // (SEPARATE_POWER_LIMIT)
