/*
 * TITLE: OEM_HPPLN.C - HP SSD PLN function code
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

/*
 *
 * What is power loss protection (PLP)?
 * PLP is the methodology that protects data in storage devices against sudden
 * power loss. During solid-state drive (SSD) operation, data is temporarily
 * stored in the DRAM cache memory in the SSD to reduce the performance gap
 * between the host interface and the NAND flash memory.
 *
 * In the normal power off process when the STANDBY command is transmitted to
 * the SSD device, there’s a step to flush data from the DRAM to the NAND flash
 * memory, updating the latest metadata and user data.
 *
 * In cases of unexpected sudden power loss, such as unplugging the power to
 * the system without prior notification, unexpected power outages, sudden
 * battery loss or unplugging devices from the system, the flushing process
 * cannot be completed and, depending on the type of cached data in the DRAM
 * memory, sudden power loss can cause serious device failure.
 *
 * PLP is a way to create more time for the data flushing process under sudden
 * power off situations by using dedicated capacitor components. These
 * capacitors are charged during power on and offer charged power to the SSD
 * circuit when external power is off so that the data flush can be completed.
 *
 * M.2 NVMe SSD PLN mode control :
 * 1. Disassert PLN high before MAIN_ON(SSD_ON) 10ms
 * 2. Assert PLN low after MAIN_ON(SSD_ON) > 10ms
 * 3. Aassert PLN low when power button press 2 sec and
 * 4. disassert PLN high if hold power button over 2 sec and under 4 sec in
 *    system on.
 * 5. OS shutdown hold power button over 4 sec.
 */
#if HP_PLN_SUPPORT
void NVMe_SSD_PLN_Mode(BYTE u8_pln_mode)
{
	//	if (IS_MASK_SET(u8DEVICE_FLAG1,bios_pln_en))
	//	{
	switch (u8_pln_mode)
	{
	/*
	 * In normal case
	 */
	case pln_Mode_main_on:
		u16SSD_PLN_PSW_Timer = 0;
		SSD_PLN_OFF();
#if (PLATFORM_ID == INTEL_PLATFORM)
		Delay1MS(10);
#endif
		break;

	case pln_Mode_ssd1_on:
		u16SSD_PLN_PSW_Timer = 0;
		u8SSD1_On_Timer = 10;
		SSD_PLN_OFF();
		break;

	case pln_Mode_ssd2_on:
		u16SSD_PLN_PSW_Timer = 0;
		u8SSD2_On_Timer = 10;
		SSD_PLN_OFF();
		break;

	case pln_Mode_pwrsw_press:
		break;

	case pln_Mode_pwrsw_hold:
		u16SSD_PLN_PSW_Timer ++;

		if (u16SSD_PLN_PSW_Timer == T_NON_CS_PLN)
		{
			SSD_PLN_ON();
		}

		break;

	case pln_Mode_pwrsw_release:
		u16SSD_PLN_PSW_Timer = 0;

		if (SystemIsS0)
		{
			SSD_PLN_OFF();
		}

		break;
	}

	//	}
}

void NVME_SSD_PLN_PowerOn(void)
{
	if (u8SSD1_On_Timer > 0)
	{
		u8SSD1_On_Timer --;

		if (u8SSD1_On_Timer == 0)
		{
			SSD1_PWR_ON();
		}
	}

	if (u8SSD2_On_Timer > 0)
	{
		u8SSD2_On_Timer --;

		if (u8SSD2_On_Timer == 0)
		{
			SSD2_PWR_ON();
		}
	}

	if (u8PLN_Off_Timer > 0)
	{
		u8PLN_Off_Timer --;

		if (u8PLN_Off_Timer == 0)
		{
			u16SSD_PLN_PSW_Timer = 0;
			SSD_PLN_ON();
		}
	}
}

#endif

/*-----------------------------------------------------------------------------
 * End of OEM_ECPDM.C */
