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
#if (PROJECT_PLATFORM == G3W_RPL_HXR)
const UINT16 DPL1_45WCPU_AC_TABLE[] =
{
	125,  55,  45,  35,  25,  20,
};
const UINT16 DPL2_45WCPU_AC_TABLE[] =
{
	130, 130,  56,  45,  35,  30,
};
const UINT16 DPL4_45WCPU_AC_TABLE[] =
{
	200, 200,  90,  70,  55,  47,
};
#elif (PROJECT_PLATFORM == G3WA_ARL_HXR)
const UINT16 DPL1_45WCPU_AC_TABLE[] =
{
	110,  55,  45,  35,  25,  20,
};
const UINT16 DPL2_45WCPU_AC_TABLE[] =
{
	160, 160,  56,  45,  35,  30,
};
const UINT16 DPL4_45WCPU_AC_TABLE[] =
{
	291, 291,  90,  70,  55,  47,
};
#else // (PROJECT_PLATFORM == G3WB_PTL_H)
const UINT16 DPL1_45WCPU_AC_TABLE[] =
{
	65,  45,  45,  35,  25,  21,
};
const UINT16 DPL2_45WCPU_AC_TABLE[] =
{
	80,  80,  56,  45,  35,  30,
};
const UINT16 DPL4_45WCPU_AC_TABLE[] =
{
	239, 239,  90,  70,  55,  47,
};
#endif

const UINT16 DPL1_45WCPU_AC_LIGHT_UMA_TABLE[] =
{
	45,  45,  45,  45,  25,  21,
};
const UINT16 DPL2_45WCPU_AC_LIGHT_UMA_TABLE[] =
{
	70,  70,  70,  70,  35,  30,
};
const UINT16 DPL4_45WCPU_AC_LIGHT_UMA_TABLE[] =
{
	100, 100, 100, 100,  55,  47,
};

const UINT16 DPL1_45WCPU_AC_LIGHT_PD_60W_TABLE[] =
{
	25,  25,  25,  25,  15,  10,
};
const UINT16 DPL2_45WCPU_AC_LIGHT_PD_60W_TABLE[] =
{
	30,  30,  30,  30,  23,  15,
};
const UINT16 DPL4_45WCPU_AC_LIGHT_PD_60W_TABLE[] =
{
	45,  45,  45,  45,  35,  25,
};

const UINT16 DPL1_45WCPU_DC_TABLE[] =
{
	35,  30,  25,  25,  15,  10,
};
const UINT16 DPL2_45WCPU_DC_TABLE[] =
{
	45,  40,  35,  30,  15,  10,
};
const UINT16 DPL4_45WCPU_DC_TABLE[] =
{
	70,  60,  55,  30,  15,  10,
};

const UINT16 NV_DPL1_45WCPU_DC_TABLE[] =
{
	45,  30,  25,  25,  15,  10,
};
const UINT16 NV_DPL2_45WCPU_DC_TABLE[] =
{
	56,  40,  35,  30,  15,  10,
};
const UINT16 NV_DPL4_45WCPU_DC_TABLE[] =
{
	70,  60,  55,  30,  15,  10,
};

void TDP_DefaultSetting(void)
{
#if 1
	BYTE Index;

	//if (IS_MASK_CLEAR(POWER_FLAG1, adapter_in))
	if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in) || (u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
	{
		/* DC mode or AC source is a small adapter */
		if (IS_MASK_SET(u8NV_Status, nv_driver_en))
		{
			PowerLimit1TDP = (NV_DPL1_45WCPU_DC_TABLE[0] * 8);
			PowerLimit2Max = (NV_DPL2_45WCPU_DC_TABLE[0] * 8);
			PowerLimit4Max = (NV_DPL4_45WCPU_DC_TABLE[0] * 8);
		}
		else
		{
			PowerLimit1TDP = (DPL1_45WCPU_DC_TABLE[0] * 8);
			PowerLimit2Max = (DPL2_45WCPU_DC_TABLE[0] * 8);
			PowerLimit4Max = (DPL4_45WCPU_DC_TABLE[0] * 8);
		}
	}
	else
	{
		/* AC mode */
		PowerLimit1TDP = (DPL1_45WCPU_AC_TABLE[0] * 8);
		PowerLimit2Max = (DPL2_45WCPU_AC_TABLE[0] * 8);
		PowerLimit4Max = (DPL4_45WCPU_AC_TABLE[0] * 8);
	}

#else
	// Initial power limit 1/2/4
	UINT8 Index;

	if (IS_MASK_SET(u8SYS_MISC1, acpi_os))
	{
		// if in ACPI Mode!!
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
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
		else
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
	}
	else
	{
		// if in Non-ACPI Mode!!
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			// AC mode!!
			switch (u8Board_Id)
			{
			default:
				PowerLimit1TDP = (45 * 8);
				PowerLimit2Max = (77 * 8);
				PowerLimit4Max = (168 * 8);
				break;
			}
		}
		else
		{
			// DC mode!!
			switch (u8Board_Id)
			{
			default:
				PowerLimit1TDP = (39 * 8);
				PowerLimit2Max = (49 * 8);
				PowerLimit4Max = (74 * 8);
				break;
			}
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

void Set_PLx_OCP_Buff(void)
{
	if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in) || (u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
	{
		/* DC mode or AC source is a small adapter */
		if (IS_MASK_SET(u8NV_Status, nv_driver_en))
		{
			switch (u8Board_Id)
			{
			default:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (NV_DPL1_45WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (NV_DPL2_45WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (NV_DPL4_45WCPU_DC_TABLE[u8DPLX] * 8);
				break;
			}
		}
		else
		{
			switch (u8Board_Id)
			{
			default:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_45WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_45WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_45WCPU_DC_TABLE[u8DPLX] * 8);
				break;
			}
		}
	}
	else
	{
		switch (u8Board_Id)
		{
		default:
			if (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PortEnable)
					&& (IS_MASK_SET(asPDDataS[PD_Port1].Status3, Pd_PortEnable)
						|| IS_MASK_SET(asPDDataS[PD_Port2].Status3, Pd_PortEnable))
					&& (u16PD_SysWatt == (65*2)))
			{
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_45WCPU_AC_LIGHT_PD_60W_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_45WCPU_AC_LIGHT_PD_60W_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_45WCPU_AC_LIGHT_PD_60W_TABLE[u8DPLX] * 8);
			}
			else if (IS_MASK_SET(u8SYSTEM_FLAG1, uma_only_mode)
					 && (u8SMART_ADAPTER_STATUS == ADP_WMI_Light))
			{
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_45WCPU_AC_LIGHT_UMA_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_45WCPU_AC_LIGHT_UMA_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_45WCPU_AC_LIGHT_UMA_TABLE[u8DPLX] * 8);
			}
			else
			{
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_45WCPU_AC_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_45WCPU_AC_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_45WCPU_AC_TABLE[u8DPLX] * 8);
			}

			break;
		}
	}

	//Check Non ACPI mode protect
	//if (IS_MASK_SET(u8BIOS_OPTION_MODE, uefi_F2_HP_diag))
	//{
	//PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = DPL1_45WCPU_SHELL_TABLE[Curr_PS];
	//PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = DPL2_45WCPU_SHELL_TABLE[Curr_PS];
	//	PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (NV_DPL1_45WCPU_DC_TABLE[u8DPLX] * 8);
	//	PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (NV_DPL2_45WCPU_DC_TABLE[u8DPLX] * 8);
	//	PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (NV_DPL4_45WCPU_DC_TABLE[u8DPLX] * 8);
	//}
	if (IS_MASK_SET(u8Factory_MODS, MODS_ON))
	{
		PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (35*8);
	}
}

void SetCPUPLxSetting(void)
{
	UINT8 Index;

	if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in) || (u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
	{
		/* DC mode or AC source is a small adapter */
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
	else
	{
		/* AC mode */
		if (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PortEnable)
				&& (IS_MASK_SET(asPDDataS[PD_Port1].Status3, Pd_PortEnable)
					|| IS_MASK_SET(asPDDataS[PD_Port2].Status3, Pd_PortEnable))
				&& (u16PD_SysWatt == (65*2)))
		{
			PowerLimit1TDP = (DPL1_45WCPU_AC_LIGHT_PD_60W_TABLE[u8DPLX_MIN] * 8);
			PowerLimit2Max = (DPL2_45WCPU_AC_LIGHT_PD_60W_TABLE[u8DPLX_MIN] * 8);
			PowerLimit4Max = (DPL4_45WCPU_AC_LIGHT_PD_60W_TABLE[u8DPLX_MIN] * 8);
		}
		else if (IS_MASK_SET(u8SYSTEM_FLAG1, uma_only_mode)
				 && (u8SMART_ADAPTER_STATUS == ADP_WMI_Light))
		{
			PowerLimit1TDP = (DPL1_45WCPU_AC_LIGHT_UMA_TABLE[u8DPLX_MIN] * 8);
			PowerLimit2Max = (DPL2_45WCPU_AC_LIGHT_UMA_TABLE[u8DPLX_MIN] * 8);
			PowerLimit4Max = (DPL4_45WCPU_AC_LIGHT_UMA_TABLE[u8DPLX_MIN] * 8);
		}
		else
		{
			PowerLimit1TDP = (DPL1_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
			PowerLimit2Max = (DPL2_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
			PowerLimit4Max = (DPL4_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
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
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			u8EC_GPU_DX_STATE = 0xD1;
		}
		else
		{
			u8EC_GPU_DX_STATE = 0xD1;
		}

		break;

	case 1:
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			u8EC_GPU_DX_STATE = 0xD1;
		}
		else
		{
			u8EC_GPU_DX_STATE = 0xD1;
		}

		break;

	case 2:
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			u8EC_GPU_DX_STATE = 0xD1;
		}
		else
		{
			u8EC_GPU_DX_STATE = 0xD1;
		}

		break;

	case 3:
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			u8EC_GPU_DX_STATE = 0xD2;
		}
		else
		{
			u8EC_GPU_DX_STATE = 0xD1;
		}

		break;

	case 4:
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			u8EC_GPU_DX_STATE = 0xD2;
		}
		else
		{
			u8EC_GPU_DX_STATE = 0xD5;
		}

		break;

	case 5:
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			u8EC_GPU_DX_STATE = 0xD5;
		}
		else
		{
			u8EC_GPU_DX_STATE = 0xD5;
		}

		break;

	default:
		break;
	}

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in)
			&& IS_MASK_CLEAR(u8Barrel_Status3, Adp_PortEnable)
			&& (IS_MASK_SET(asPDDataS[PD_Port1].Status3, Pd_PortEnable)
				|| IS_MASK_SET(asPDDataS[PD_Port2].Status3, Pd_PortEnable))
			&& (u16PD_SysWatt == (65*2)))
	{
		u8EC_GPU_DX_STATE = 0xD5;
	}

	if ((u8BIOS_GPU_DX_STATE != u8EC_GPU_DX_STATE) && IS_MASK_SET(u8SYS_MISC1, dgpu_en))
	{
		if (u8EC_GPU_DX_STATE >= u8OGH_GPU_DX_STATE)
		{
			/* send event to BIOS throttling VGA STATE */
			ECQEvent(Q_OCP_VGA_DSTATE, SCIMODE_NORMAL);
		}
		else
		{
			u8BIOS_GPU_DX_STATE = u8EC_GPU_DX_STATE;
		}
	}
}

void IntelSetSystemPowerState(UINT8 table_id)
{
#if (PLATFORM_ID == INTEL_PLATFORM)
	u8PState_Table_Id = table_id;

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
	{
		switch (u8SMART_ADAPTER_STATUS)
		{
		case ADP_WMI_Light:
			u8DPLX_MIN = DPLX_AC_LIGHT;

			if (GetGpuIdToDxState())
			{
				SetupGPUDxState();
			}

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
