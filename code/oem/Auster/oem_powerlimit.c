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

#if (PROJECT_PLATFORM == ENVY_HPT_GPT)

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

#endif //(PROJECT_PLATFORM == ENVY_HPT_GPT)

#if (PLATFORM_ID==INTEL_PLATFORM)
void TDP_DefaultSetting(void)
{
	// Initial power limit 1/2/4
	BYTE Index;
#if (PROJECT_PLATFORM == ENVY_HPT_GPT)

	// if in Non-ACPI Mode!!
	if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			{
				PowerLimit1TDP = (DPL1_45WCPU_DC_NON_ACPI_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_45WCPU_DC_NON_ACPI_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_45WCPU_DC_NON_ACPI_TABLE[0] * 8);
			}
		}
		else
		{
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
				PowerLimit1TDP = (DPL1_45WCPU_DC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_45WCPU_DC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_45WCPU_DC_TABLE[0] * 8);
				break;
			}
		}
		else
		{
			// AC mode!!
			switch (u8Board_Id)
			{
			default:
				PowerLimit1TDP = (DPL1_45WCPU_AC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_45WCPU_AC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_45WCPU_AC_TABLE[0] * 8);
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


void Set_PLx_OCP_Buff(void)
{
#if (PROJECT_PLATFORM == ENVY_HPT_GPT)

	// if in Non-ACPI Mode!!
	if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			{
				PowerLimit1TDP = (DPL1_45WCPU_DC_NON_ACPI_TABLE[u8DPLX] * 8);
				PowerLimit2Max = (DPL2_45WCPU_DC_NON_ACPI_TABLE[u8DPLX] * 8);
				PowerLimit4Max = (DPL4_45WCPU_DC_NON_ACPI_TABLE[u8DPLX] * 8);
			}
		}
		else
		{
			{
				PowerLimit1TDP = (DPL1_15WCPU_AC_NON_ACPI_TABLE[u8DPLX] * 8);
				PowerLimit2Max = (DPL2_15WCPU_AC_NON_ACPI_TABLE[u8DPLX] * 8);
				PowerLimit4Max = (DPL4_15WCPU_AC_NON_ACPI_TABLE[u8DPLX] * 8);
			}
			else
			{
				PowerLimit1TDP = (DPL1_45WCPU_AC_NON_ACPI_TABLE[u8DPLX] * 8);
				PowerLimit2Max = (DPL2_45WCPU_AC_NON_ACPI_TABLE[u8DPLX] * 8);
				PowerLimit4Max = (DPL4_45WCPU_AC_NON_ACPI_TABLE[u8DPLX] * 8);
			}
		}
	}
	else
#endif //((PROJECT_PLATFORM == ENVY_HPT_GPT)
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			// DC mode!!
			switch (u8Board_Id)
			{
			default:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_45WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_45WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_45WCPU_DC_TABLE[u8DPLX] * 8);
				break;
			}
		}
		else
		{
			// AC mode!!
			switch (u8Board_Id)
			{
			default:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_45WCPU_AC_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_45WCPU_AC_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_45WCPU_AC_TABLE[u8DPLX] * 8);
				break;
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
#if (PROJECT_PLATFORM == ENVY_HPT_GPT)

	// if in Non-ACPI Mode!!
	if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			{
				PowerLimit1TDP = (DPL1_45WCPU_DC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_45WCPU_DC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_45WCPU_DC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
			}
		}
		else
		{
			{
				PowerLimit1TDP = (DPL1_45WCPU_AC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_45WCPU_AC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_45WCPU_AC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
			}
		}
	}
	else
#endif
	{
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			if (IS_MASK_SET(u8BAT1_STATUS, bat_in)
					&& IS_MASK_SET(u8BAT1_MISC3, bat1_valid)
					//&& IS_MASK_SET(BatOCPStep, AcBatOCPStep))
			   )
			{
#ifdef Sup_Low_power_OCP
				PowerLimit1TDP = (DPL1_15WCPU_ACDC_10P_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_15WCPU_ACDC_10P_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_15WCPU_ACDC_10P_TABLE[u8DPLX_MIN] * 8);
#else
				{
					PowerLimit1TDP = (DPL1_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
				}
#endif
			}
			else
			{
				{
					PowerLimit1TDP = (DPL1_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
				}
			}
		}
		else
		{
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

#endif //(PLATFORM_ID==INTEL_PLATFORM)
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
			{
				if (u8Adapter_Id == ADP_PD_65W)
				{
					u8DPLX_MIN = DPLX_AC_LIGHT_65W;
				}
				else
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

	//RamDebug(0xFA);
	//RamDebug(u8PState_Table_Id);
	//RamDebug(u8DPLX_MIN);
	SetCPUPLxSetting();
#endif
}

#endif	/* end of (PLATFORM_ID==INTEL_PLATFORM) */

void PECI_Dynamic_Set(void)
{
#if (PROJECT_PLATFORM == ENVY_HPT_GPT)
	u16PL1_HiLimit_Watt = (60*8);		// 60W
	u16PL1_LoLimit_Watt = (40*8);		// 40W
	u8Thermistor_Temp_HiLimit = 70;
	u8Thermistor_Temp_LoLimit = 67;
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
#if (PROJECT_PLATFORM == ENVY_HPT_GPT)
	return u8THERMISTOR1_TEMP;	//TM6
#endif
}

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
#if 0//ndef NV_TSP_SUPPORT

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

#endif // (SEPARATE_POWER_LIMIT)
