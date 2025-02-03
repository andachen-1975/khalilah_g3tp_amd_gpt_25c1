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

#if (HP_GAMING_MODEL)
/*
 * Initialize variable for HP OGH
 */
void HpOghInit(void)
{
	u8HP_OGH_FLAG = 0;
	u8MISC_FLAG1 = 0;
	u8SET_FAN1_PWM = 0xFF;
	u8SET_FAN2_PWM = 0xFF;
	u8HP_OGH_TIMER = 0;
	InitThermalTable1();
	InitThermalTable2();
}

/*
 * Check HP OGH status, if OGH work, the OGH will clear EC OGH Timer under 120sec
 */
void HpOghStatus(void)
{
	if (SystemIsS0)
	{
		/* OGH Timer initialize */
		if (IS_MASK_SET(u8HP_OGH_FLAG,HP_OGH_is_Touched))
		{
			CLEAR_MASK(u8HP_OGH_FLAG,HP_OGH_is_Touched);
			SET_MASK(u8HP_OGH_FLAG,HP_OGH_is_Existed);

			if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE,thermal_factory_mode))
			{
				u8HP_OGH_TIMER = T_OGH_TIMEOUT;
			}
		}

		/* OGH Timer counting */
		if (u8HP_OGH_TIMER > 0)
		{
			u8HP_OGH_TIMER --;

			if (u8HP_OGH_TIMER == 0)
			{
				CLEAR_MASK(u8HP_OGH_FLAG, HP_OGH_is_Touched);
				CLEAR_MASK(u8HP_OGH_FLAG, HP_OGH_is_Existed);
				CLEAR_MASK(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN);
				CLEAR_MASK(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN_LAST);
				CLEAR_MASK(u8MISC_FLAG1, FAN_FORCE_MAX_SPEED_EN);
				CLEAR_MASK(u8MISC_FLAG1, FAN_FORCE_MAX_SPEED_EN_LAST);
				u8SET_FAN1_PWM = 0xFF;
				u8SET_FAN2_PWM = 0xFF;
				//				u8THERMAL_MODE &= 0xF0;	/* timeout to deafult mode */
				u8THERMAL_MODE = balance_mode;	/* timeout to balance mode */
				CLEAR_MASK(u8OGH_STATUS, fan_automode_ogh_en);
				HpOghClearDplxSetting();
				ECQEvent(Q_OMCC_TIMEOUT, SCIMODE_NORMAL);
			}
		}

		if (IS_MASK_SET(u8HP_OGH_FLAG,HP_OGH_is_Existed)
				!= IS_MASK_SET(u8HP_OGH_FLAG,HP_OGH_is_Existed_Last))
		{
#if (PLATFORM_ID == AMD_PLATFORM)
			AmdSetSystemPowerState(PState_OGHChange);
#else
			IntelSetSystemPowerState(PState_OGHChange);
#endif
			InitThermalTable1();
			InitThermalTable2();

			if (IS_MASK_SET(u8HP_OGH_FLAG,HP_OGH_is_Existed))
			{
				SET_MASK(u8HP_OGH_FLAG,HP_OGH_is_Existed_Last);
			}
			else
			{
				CLEAR_MASK(u8HP_OGH_FLAG,HP_OGH_is_Existed_Last);
			}
		}
	}
}
#endif
/* HP Omen Gaming Hub thermal control method -
 * Thermal control mode from OGH to default mode when OGH touch timeout
 * clear SPL/sPPT/fPPT of OGH setting
 */
void HpOghClearDplxSetting(void)
{
#if (PLATFORM_ID == AMD_PLATFORM)
	u8WMI_OGH_SPL = 0;
	u8WMI_OGH_sPPT = 0;
	u8WMI_OGH_fPPT = 0;
	CLEAR_MASK(u8NV_DB20_Status, NV_DB20_SPL);
	CLEAR_MASK(u8NV_DB20_Status, NV_DB20_sPPT);
	CLEAR_MASK(u8NV_DB20_Status, NV_DB20_fPPT);
	u8APML_Update_Time = 3;	// 100ms * 3 = 300ms
#else
	u8WMI_OGH_PL1 = 0;
	u8WMI_OGH_PL2 = 0;
	u8WMI_OGH_PL4 = 0;
#endif
}


