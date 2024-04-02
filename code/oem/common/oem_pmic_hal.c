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
#include "oem_pmic_aos.h"
#include "oem_pmic_mps.h"
#include "oem_pmic_richtek.h"
#include "oem_pmic_upi.h"

#if (PMIC_FW_UPDATE)

enum pmic_enum
{
	pmic_mps = 1,
	pmic_upi,
	pmic_aos,
	pmic_ricktek,
	pmic_unknow,

};

UINT8 u8_PMIC_Device_Type;
UINT8 u8_PMIC_Device_Status;


//#define PMIC_FW_UPDATE_MPS
//#define PMIC_FW_UPDATE_UPI
//#define PMIC_FW_UPDATE_RICHTEK
//#define PMIC_FW_UPDATE_AOS


void pmic_device_check(void)
{
	UINT8 pmic_type = pmic_unknow;
#if (PMIC_FW_UPDATE_MPS)
	pmic_type = pmic_mps;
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
	u8_PMIC_Device_Type = pmic_type;
}




void pmic_fw_update_check(void)
{
#if (PMIC_FW_UPDATE_MPS)

	if (u8_PMIC_Device_Type == pmic_mps)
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
}



void pmic_handler(void)		// NEED TO CHECK
{
#if (PMIC_FW_UPDATE_MPS)

	if (u8_PMIC_Device_Type == pmic_mps)
	{
		MPS_Handler();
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
		RTVCore_Handler();
	}

#endif
#if (PMIC_FW_UPDATE_AOS)

	if (u8_PMIC_Device_Type == pmic_aos)
	{
	}

#endif
}


void pmic_Init_to_s0(void)
{
#if (PMIC_FW_UPDATE_MPS)

	if (u8_PMIC_Device_Type == pmic_mps)
	{
		MPS_Sx_to_S0_init();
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
	}

#endif
#if (PMIC_FW_UPDATE_AOS)

	if (u8_PMIC_Device_Type == pmic_aos)
	{
		AOS_Sx_to_S0_init();
	}

#endif
}

void pmic_Init_to_sX(void)
{
#if (PMIC_FW_UPDATE_MPS)

	if (u8_PMIC_Device_Type == pmic_mps)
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
}

#endif

