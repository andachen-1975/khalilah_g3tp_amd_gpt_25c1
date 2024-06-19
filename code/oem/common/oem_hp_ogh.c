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
	u8SET_FAN1_PERCENT = 0xFF;
	u8SET_FAN2_PERCENT = 0xFF;
	u8HP_OGH_TIMER = 0;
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
			u8HP_OGH_TIMER = 120;
		}

		/* OGH Timer counting */
		if (u8HP_OGH_TIMER > 0)
		{
			u8HP_OGH_TIMER --;

			if (u8HP_OGH_TIMER == 0)
			{
				CLEAR_MASK(u8HP_OGH_FLAG,HP_OGH_is_Touched);
				CLEAR_MASK(u8HP_OGH_FLAG,HP_OGH_is_Existed);
				CLEAR_MASK(u8MISC_FLAG1,FAN_FORCE_FULL_SPEED_EN);
				//	CLEAR_MASK(u8MISC_FLAG1,FAN_FORCE_FULL_SPEED_EN_LAST);
				CLEAR_MASK(u8MISC_FLAG1,FAN_FORCE_MAX_SPEED_EN);
				//	CLEAR_MASK(u8MISC_FLAG1,FAN_FORCE_MAX_SPEED_EN_LAST);
				u8SET_FAN1_PERCENT = 0xFF;
				u8SET_FAN2_PERCENT = 0xFF;
				u8THERMAL_MODE &= 0xF0;	/* timeout to deafult mode */
			}
		}

		if (IS_MASK_SET(u8HP_OGH_FLAG,HP_OGH_is_Existed)
				!= IS_MASK_SET(u8HP_OGH_FLAG,HP_OGH_is_Existed_Last))
		{
#if (PLATFORM_ID == AMD_PLATFORM)
			AmdSetSystemPowerState(PState_OGHChange);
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
