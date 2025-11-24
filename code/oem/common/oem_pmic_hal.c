/*
 * TITLE: OEM_PMIC_UPDATE.C - charger ic control routine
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

#if (PMIC_FW_UPDATE)

void pmic_device_check(void)
{
	UINT8 pmic_type = pmic_unknow;
#if (PMIC_FW_UPDATE_MPS_CPU)
	pmic_type = pmic_mps_cpu;
#endif
#if (PMIC_FW_UPDATE_MPS_GPU)
	pmic_type = pmic_mps_gpu;
#endif
#if (PMIC_FW_UPDATE_UPI)
	pmic_type = pmic_upi;
#endif
#if (PMIC_FW_UPDATE_RICHTEK)
	pmic_type = pmic_ricktek;
#endif
#if (PMIC_FW_UPDATE_AOS)
	pmic_type = pmic_aos;
#endif
#if (PMIC_FW_UPDATE_AOZ)
	pmic_type = pmic_aoz;
#endif
	u8_PMIC_Device_Type = pmic_type;
}

void pmic_fw_update_check(void)
{
#if (PMIC_FW_UPDATE_MPS_CPU)

	if (u8_PMIC_Device_Type == pmic_mps_cpu)
	{
	}

#endif
#if (PMIC_FW_UPDATE_UPI)

	if (u8_PMIC_Device_Type == pmic_upi)
	{
	}

#endif
#if (PMIC_FW_UPDATE_MPS_GPU)

	if (u8_PMIC_Device_Type == pmic_mps_gpu)
	{
	}

#endif
#if (PMIC_FW_UPDATE_RICHTEK)

	if (u8_PMIC_Device_Type == pmic_ricktek)
	{
#if CONFIG_RICHTEK_RT3700
#endif
#if CONFIG_RICHTEK_RT3645
#endif
#if CONFIG_RICHTEK_DEFAULT
#endif
	}

#endif
#if (PMIC_FW_UPDATE_AOS)

	if (u8_PMIC_Device_Type == pmic_aos)
	{
	}

#endif
#if (PMIC_FW_UPDATE_AOZ)

	if (u8_PMIC_Device_Type == pmic_aoz)
	{
	}

#endif
}

void pmic_handler(void)		// NEED TO CHECK
{
#if (PMIC_FW_UPDATE_MPS_CPU)

	if (u8_PMIC_Device_Type == pmic_mps_cpu)
	{
		MPS_CPU_Handler();
	}

#endif
#if (PMIC_FW_UPDATE_MPS_GPU)

	if (u8_PMIC_Device_Type == pmic_mps_gpu)
	{
		MPS_GPU_Handler();
	}

#endif
#if (PMIC_FW_UPDATE_UPI)

	if (u8_PMIC_Device_Type == pmic_upi)
	{
		UPI_Handler();
	}

#endif
#if (PMIC_FW_UPDATE_RICHTEK)

	if (u8_PMIC_Device_Type == pmic_ricktek)
	{
#if CONFIG_RICHTEK_DEFAULT
		RTVCore_Handler();
#endif
	}

#endif
#if (PMIC_FW_UPDATE_AOS)

	if (u8_PMIC_Device_Type == pmic_aos)
	{
	}

#endif
#if (PMIC_FW_UPDATE_AOZ)

	if (u8_PMIC_Device_Type == pmic_aoz)
	{
	}

#endif
}

void pmic_Init_to_s0(void)
{
#if (PMIC_FW_UPDATE_MPS_CPU)

	if (u8_PMIC_Device_Type == pmic_mps_cpu)
	{
		MPS_CPU_Sx_to_S0_init();
	}

#endif
#if (PMIC_FW_UPDATE_MPS_GPU)

	if (u8_PMIC_Device_Type == pmic_mps_gpu)
	{
		MPS_GPU_Sx_to_S0_init();
	}

#endif
#if (PMIC_FW_UPDATE_UPI)

	if (u8_PMIC_Device_Type == pmic_upi)
	{
		UPI_Sx_to_S0_init();
	}

#endif
#if (PMIC_FW_UPDATE_RICHTEK)

	if (u8_PMIC_Device_Type == pmic_ricktek)
	{
#if CONFIG_RICHTEK_RT3700
#endif
#if CONFIG_RICHTEK_RT3645
#endif
#if CONFIG_RICHTEK_DEFAULT
#endif
	}

#endif
#if (PMIC_FW_UPDATE_AOS)

	if (u8_PMIC_Device_Type == pmic_aos)
	{
		AOS_Sx_to_S0_init();
	}

#endif
#if (PMIC_FW_UPDATE_AOZ)

	if (u8_PMIC_Device_Type == pmic_aoz)
	{
		AOZ_Sx_to_S0_init();
	}

#endif
}

void pmic_Init_to_sX(void)
{
#if (PMIC_FW_UPDATE_MPS_CPU)

	if (u8_PMIC_Device_Type == pmic_mps_cpu)
	{
	}

#endif
#if (PMIC_FW_UPDATE_MPS_GPU)

	if (u8_PMIC_Device_Type == pmic_mps_gpu)
	{
	}

#endif
#if (PMIC_FW_UPDATE_UPI)

	if (u8_PMIC_Device_Type == pmic_upi)
	{
	}

#endif
#if (PMIC_FW_UPDATE_RICHTEK)

	if (u8_PMIC_Device_Type == pmic_ricktek)
	{
	}

#endif
#if (PMIC_FW_UPDATE_AOS)

	if (u8_PMIC_Device_Type == pmic_aos)
	{
	}

#endif
#if (PMIC_FW_UPDATE_AOZ)

	if (u8_PMIC_Device_Type == pmic_aoz)
	{
	}

#endif
}

#endif

