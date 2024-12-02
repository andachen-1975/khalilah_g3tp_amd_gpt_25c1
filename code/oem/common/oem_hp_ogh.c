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
				u8THERMAL_MODE &= 0xF0;	/* timeout to deafult mode */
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


