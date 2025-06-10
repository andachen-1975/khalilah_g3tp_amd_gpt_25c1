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


void TDP_DefaultSetting(void)
{
	// Initial power limit 1/2/4
	BYTE Index;

	// if in Non-ACPI Mode!!
	if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			PowerLimit1TDP = (DPL1_15WCPU_DC_NON_ACPI_TABLE[0] * 8);
			PowerLimit2Max = (DPL2_15WCPU_DC_NON_ACPI_TABLE[0] * 8);
			PowerLimit4Max = (DPL4_15WCPU_DC_NON_ACPI_TABLE[0] * 8);
		}
		else
		{
			PowerLimit1TDP = (DPL1_15WCPU_AC_NON_ACPI_TABLE[0] * 8);
			PowerLimit2Max = (DPL2_15WCPU_AC_NON_ACPI_TABLE[0] * 8);
			PowerLimit4Max = (DPL4_15WCPU_AC_NON_ACPI_TABLE[0] * 8);
		}
	}
	else
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			// DC mode!!
			switch (u8Board_Id)
			{
			default:
				PowerLimit1TDP = (DPL1_15WCPU_DC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_15WCPU_DC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_15WCPU_DC_TABLE[0] * 8);
				break;
			}
		}
		else
		{
			// AC mode!!
			switch (u8Board_Id)
			{
			default:
				PowerLimit1TDP = (DPL1_15WCPU_AC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_15WCPU_AC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_15WCPU_AC_TABLE[0] * 8);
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
	// if in Non-ACPI Mode!!
	if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			PowerLimit1TDP = (DPL1_15WCPU_DC_NON_ACPI_TABLE[u8DPLX] * 8);
			PowerLimit2Max = (DPL2_15WCPU_DC_NON_ACPI_TABLE[u8DPLX] * 8);
			PowerLimit4Max = (DPL4_15WCPU_DC_NON_ACPI_TABLE[u8DPLX] * 8);
		}
		else
		{
			PowerLimit1TDP = (DPL1_15WCPU_AC_NON_ACPI_TABLE[u8DPLX] * 8);
			PowerLimit2Max = (DPL2_15WCPU_AC_NON_ACPI_TABLE[u8DPLX] * 8);
			PowerLimit4Max = (DPL4_15WCPU_AC_NON_ACPI_TABLE[u8DPLX] * 8);
		}
	}
	else
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			// DC mode!!
			switch (u8Board_Id)
			{
			default:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_15WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_15WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_15WCPU_DC_TABLE[u8DPLX] * 8);
				break;
			}
		}
		else
		{
			// AC mode!!
			switch (u8Board_Id)
			{
			default:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_15WCPU_AC_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_15WCPU_AC_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_15WCPU_AC_TABLE[u8DPLX] * 8);
				break;
			}
		}
	}
}

void SetCPUPLxSetting(void)
{
	UINT8 Index;

	// if in Non-ACPI Mode!!
	if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			PowerLimit1TDP = (DPL1_15WCPU_DC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
			PowerLimit2Max = (DPL2_15WCPU_DC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
			PowerLimit4Max = (DPL4_15WCPU_DC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
		}
		else
		{
			PowerLimit1TDP = (DPL1_15WCPU_AC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
			PowerLimit2Max = (DPL2_15WCPU_AC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
			PowerLimit4Max = (DPL4_15WCPU_AC_NON_ACPI_TABLE[u8DPLX_MIN] * 8);
		}
	}
	else
	{
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			if (IS_MASK_SET(u8BAT1_STATUS, bat_in)
					&& IS_MASK_SET(u8BAT1_MISC3, bat1_valid)
					//&& IS_MASK_SET(BatOCPStep, AcBatOCPStep))
			   )
			{
				PowerLimit1TDP = (DPL1_15WCPU_AC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_15WCPU_AC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_15WCPU_AC_TABLE[u8DPLX_MIN] * 8);
			}
			else
			{
				PowerLimit1TDP = (DPL1_15WCPU_AC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_15WCPU_AC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_15WCPU_AC_TABLE[u8DPLX_MIN] * 8);
			}
		}
		else
		{
			PowerLimit1TDP = (DPL1_15WCPU_DC_TABLE[u8DPLX_MIN] * 8);
			PowerLimit2Max = (DPL2_15WCPU_DC_TABLE[u8DPLX_MIN] * 8);
			PowerLimit4Max = (DPL4_15WCPU_DC_TABLE[u8DPLX_MIN] * 8);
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
				u8DPLX_MIN = DPLX_AC_LIGHT;
				break;

			case ADP_WMI_Small :	/* DC Mode */
			case ADP_WMI_Unknow :
				u8DPLX_MIN = DPLX_DC_MODE;
				break;

			case ADP_WMI_Regular:
			default:
#if (HP_GAMING_MODEL)
				if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE, thermal_factory_mode))
				{
					if (IS_MASK_CLEAR(u8HP_OGH_FLAG, HP_OGH_is_Existed))
					{
						/* ADP_WMI_Regular Adapter and control by default */
						u8DPLX_MIN = DPLX_NO_OGH_HPCC;
					}
					else
					{
						/* ADP_WMI_Regular Adapter and control by OGH */
						switch (u8THERMAL_MODE & 0x0F)
						{
						case balance_mode :
							u8DPLX_MIN = DPLX_BALANCE;
							break;

						case performance_mode :
						case extreme_mode :
							u8DPLX_MIN = DPLX_PERFORMANCE;
							break;

						default:
							u8DPLX_MIN = DPLX_NO_OGH_HPCC;
							break;
						}
					}
				}
				else
				{
					u8DPLX_MIN = DPLX_PERFORMANCE;
				}

#else
				u8DPLX_MIN = DPLX_INITIAL;
#endif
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
	u16PL1_HiLimit_Watt = (30*8);
	u16PL1_LoLimit_Watt = (15*8);
	u8Thermistor_Temp_HiLimit = 63;
	u8Thermistor_Temp_LoLimit = 60;
}

UINT8 PECI_Dynamic_Temp(void)
{
	return u8THERMISTOR1_TEMP;	//TM6
}


#endif // (SEPARATE_POWER_LIMIT)
