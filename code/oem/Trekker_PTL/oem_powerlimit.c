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
const UINT8 HWPM_DPL1_DC_70W_TABLE[] =
{
	40,  30,  30,  30,
};
const UINT8 HWPM_DPL1_DC_83W_TABLE[] =
{
	45,  36,  30,  30,
};

const UINT8 HWPM_DPL2_DC_70W_TABLE[] =
{
	50,  38,  38,  38,
};
const UINT8 HWPM_DPL2_DC_83W_TABLE[] =
{
	56,  45,  38,  38,
};

const UINT8 HWPM_DPL4_DC_70W_TABLE[] =
{
	75,  57,  57,  57,
};
const UINT8 HWPM_DPL4_DC_83W_TABLE[] =
{
	84,  67,  57,  57,
};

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
	35,  30,  25,  20,  15,  10,  10,  10, 		//write to CPU DPL1 u32Adp_Watt (DPL W)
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
	35,  30,  25,  20,  15,  10,  10,  10, 			//write to CPU DPL1 u32Adp_Watt (DPL W)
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

#else //(PROJECT_PLATFORM == ENVY_PTL_UAM)

//==========================================================
//					UMA
//==========================================================

// Create by HWPM Ward
const UINT8 HWPM_DPL1_DC_70W_TABLE[] =
{
	50,  50,  50,  45,
};
const UINT8 HWPM_DPL1_DC_83W_TABLE[] =
{
	60,  55,  50,  45,
};

const UINT8 HWPM_DPL2_DC_70W_TABLE[] =
{
	65,  65,  60,  55,
};
const UINT8 HWPM_DPL2_DC_83W_TABLE[] =
{
	65,  65,  60,  55,
};

const UINT8 HWPM_DPL4_DC_70W_TABLE[] =
{
	140,  135,  125,  110,
};
const UINT8 HWPM_DPL4_DC_83W_TABLE[] =
{
	155,  145,  130,  115,
};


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
	75,  56,  35,  25,  19,  13,  10,  10,  		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const UINT8 DPL4_45WCPU_AC_TABLE[] =
{
	//step 	00   01   02   03   04   05   06   07
	//===========================================//
	115, 84,  53,  38,  28,  19,  10,  10,  		//write to CPU DPL4 u32Adp_Watt (DPL W)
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
#endif //(PROJECT_PLATFORM == ENVY_PTL_DIS)

void TDP_DefaultSetting(void)
{
	// Initial power limit 1/2/4
	BYTE Index;

	if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
	{
		// DC mode!!
		switch (u8Board_Id)
		{
		default:
#if (PROJECT_PLATFORM == ENVY_PTL_DIS)
			PowerLimit1TDP = (DPL1_45WCPU_AC_TABLE[0] * 8);
			PowerLimit2Max = (DPL2_45WCPU_AC_TABLE[0] * 8);
			PowerLimit4Max = (DPL4_45WCPU_AC_TABLE[0] * 8);
#else	//(PROJECT_PLATFORM == ENVY_PTL_UAM)
			PowerLimit1TDP = (DPL1_45WCPU_AC_TABLE[0] * 8);
			PowerLimit2Max = (DPL2_45WCPU_AC_TABLE[0] * 8);
			PowerLimit4Max = (DPL4_45WCPU_AC_TABLE[0] * 8);
#endif
			break;
		}
	}
	else
	{
		// AC mode!!
		switch (u8Board_Id)
		{
		default:
#if (PROJECT_PLATFORM == ENVY_PTL_DIS)
			PowerLimit1TDP = (DPL1_45WCPU_DC_TABLE[0] * 8);
			PowerLimit2Max = (DPL2_45WCPU_DC_TABLE[0] * 8);
			PowerLimit4Max = (DPL4_45WCPU_DC_TABLE[0] * 8);
#else	//(PROJECT_PLATFORM == ENVY_PTL_UAM)
			PowerLimit1TDP = (DPL1_45WCPU_DC_TABLE[0] * 8);
			PowerLimit2Max = (DPL2_45WCPU_DC_TABLE[0] * 8);
			PowerLimit4Max = (DPL4_45WCPU_DC_TABLE[0] * 8);
#endif
			break;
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
	if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
	{
		// DC mode!!
		switch (u8Board_Id)
		{
		default:
#if (PROJECT_PLATFORM == ENVY_PTL_DIS)
			PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_45WCPU_AC_TABLE[u8DPLX] * 8);
			PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_45WCPU_AC_TABLE[u8DPLX] * 8);
			PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_45WCPU_AC_TABLE[u8DPLX] * 8);
#else	//(PROJECT_PLATFORM == ENVY_PTL_UAM)
			PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_45WCPU_AC_TABLE[u8DPLX] * 8);
			PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_45WCPU_AC_TABLE[u8DPLX] * 8);
			PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_45WCPU_AC_TABLE[u8DPLX] * 8);
#endif
			break;
		}
	}
	else
	{
		// AC mode!!
		switch (u8Board_Id)
		{
		default:
#if (PROJECT_PLATFORM == ENVY_PTL_DIS)
			PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_45WCPU_DC_TABLE[u8DPLX] * 8);
			PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_45WCPU_DC_TABLE[u8DPLX] * 8);
			PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_45WCPU_DC_TABLE[u8DPLX] * 8);
#else	//(PROJECT_PLATFORM == ENVY_PTL_UAM)
			PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_45WCPU_DC_TABLE[u8DPLX] * 8);
			PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_45WCPU_DC_TABLE[u8DPLX] * 8);
			PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_45WCPU_DC_TABLE[u8DPLX] * 8);
#endif
			break;
		}
	}
}

void SetCPUPLxSetting(void)
{
	UINT8 Index;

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
					PowerLimit1TDP = (45 * 8);
					PowerLimit2Max = (56 * 8);
					PowerLimit4Max = (84 * 8);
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
			}

#endif
			/*
						if (u16BAT1_DCAP <= 4550)
						{
							if (u8BAT1_RSOC >= 70) // >= 70%
							{
								PowerLimit4Max = (HWPM_DPL4_DC_70W_TABLE[0] * 8);
							}
							else if (u8BAT1_RSOC >= 40) // >= 40%
							{
								PowerLimit4Max = (HWPM_DPL4_DC_70W_TABLE[1] * 8);
							}
							else if (u8BAT1_RSOC >= 20) // >= 20%
							{
								PowerLimit4Max = (HWPM_DPL4_DC_70W_TABLE[2] * 8);
							}
							else // < 20%
							{
								PowerLimit4Max = (HWPM_DPL4_DC_70W_TABLE[3] * 8);
							}

							PowerLimit4Max += (u16PD_SysWatt/2) * 8;

							if (PowerLimit4Max >= (170 * 8))
							{
								PowerLimit4Max = (170 * 8);
							}
						}
						else
						{
							if (u8BAT1_RSOC >= 70) // >= 70%
							{
								PowerLimit4Max = (HWPM_DPL4_DC_83W_TABLE[0] * 8);
							}
							else if (u8BAT1_RSOC >= 40) // >= 40%
							{
								PowerLimit4Max = (HWPM_DPL4_DC_83W_TABLE[1] * 8);
							}
							else if (u8BAT1_RSOC >= 20) // >= 20%
							{
								PowerLimit4Max = (HWPM_DPL4_DC_83W_TABLE[2] * 8);
							}
							else // < 20%
							{
								PowerLimit4Max = (HWPM_DPL4_DC_83W_TABLE[3] * 8);
							}

							PowerLimit4Max += (u16PD_SysWatt/2) * 8;

							if (PowerLimit4Max >= (154 * 8))
							{
								PowerLimit4Max = (154 * 8);
							}
						}
			*/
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
		}
		else
		{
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
		}
	}

	/*
		if (((IS_MASK_SET(u8PLATFORM_MISC,dptf_off_mode)
				|| IS_MASK_CLEAR(u8PLATFORM_MISC,dptf_driver_en))
				|| IS_MASK_CLEAR(u8SYS_MISC1,acpi_os))
				&& (!u8HOST_CS_FLAG)
				&& (IS_MASK_CLEAR(u8BIOS_OPTION_MODE,thermal_factory_mode))
		   )
		{
			PowerLimit1TDP = (45 * 8);
		}
	*/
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
#if (PROJECT_PLATFORM == ENVY_PTL_UMA)
				if (u8Adapter_Id == ADP_PD_65W)
				{
					u8DPLX_MIN = DPLX_AC_LIGHT_65W;
				}
				else
#endif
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

#endif	/* end of (PLATFORM_ID==INTEL_PLATFORM) */

void PECI_Dynamic_Set(void)
{
#if (PROJECT_PLATFORM == ENVY_PTL_DIS)
	u16PL1_HiLimit_Watt = 45;		// 45W
	u16PL1_LoLimit_Watt = 25;		// 25W
	u8Thermistor_Temp_HiLimit = 60;
	u8Thermistor_Temp_LoLimit = 55;
#else //(PROJECT_PLATFORM == ENVY_PTL_UMA)
	u16PL1_HiLimit_Watt = DPL1_PTL_UMA_Max;
	u16PL1_LoLimit_Watt = DPL1_PTL_UMA_Min;
	u8Thermistor_Temp_HiLimit = ThermistorTriggerPoint_PTL_UMA;
	u8Thermistor_Temp_LoLimit = ThermistorReleasePoint_PTL_UMA;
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
