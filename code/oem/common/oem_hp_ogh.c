/******************************************************************************
 * Copyright (c) 2024 Quanta Computer Corp., Ltd.
 * All rights reserved.
 *
 * This file is part of the OEM HP Omen Gaming Hub (OGH) thermal control module.
 * Unauthorized copying or distribution of this file, via any medium, is strictly prohibited.
 * Proprietary and confidential.
 ******************************************************************************/

/* Include all header file */
#include "..\include.h"
#include "oem_include.h"

/*
 * HP Omen Gaming Hub (OGH) Feature Overview:
 *
 * The HP OGH module provides advanced thermal and fan control for HP gaming laptops.
 * Key functionalities:
 *  - Initializes and manages OGH-specific flags and timers.
 *  - Monitors OGH activity and handles timeout (default: 120 seconds).
 *  - On OGH timeout, resets fan speeds, thermal mode, and clears OGH-specific settings.
 *  - Supports both AMD and Intel platforms with platform-specific power state handling.
 *  - Provides functions to clear OGH-related power limits (SPL, sPPT, fPPT, PL1, PL2, PL4).
 *  - Ensures system returns to default/balance thermal mode when OGH is inactive.
 */
#if (HP_GAMING_MODEL)
/**
 * @brief Initializes the HP OGH (Overheat Protection) module.
 *
 * This function resets the HP OGH flag, miscellaneous flag,
 * and sets both FAN1 and FAN2 PWM values to their default (0xFF).
 * It also resets the HP OGH timer and initializes the thermal tables.
 *
 * Functions called:
 * - InitThermalTable1()
 * - InitThermalTable2()
 */
void HpOghInit(void)
{
	u8HP_OGH_FLAG = 0;
#if defined(SUPPORT_FAN_CLEAN) && defined(FAN_CLEAN_BY_EC)
	u8MISC_FLAG1 &= 0xC0;
#else
	u8MISC_FLAG1 = 0;
#endif
	u8SET_FAN1_PWM = 0xFF;
	u8SET_FAN2_PWM = 0xFF;
	u8HP_OGH_TIMER = 0;
	InitThermalTable1();
	InitThermalTable2();
}

/**
 * @brief Handles the status and timeout logic for the HP OGH (Hot Plug Overheat Guard) feature.
 *
 * This function manages the OGH timer, updates related flags, and controls fan behavior based on the OGH status.
 * It performs the following operations when the system is in S0 state:
 *   - Initializes the OGH timer when a touch event is detected and sets the existence flag.
 *   - Starts or decrements the OGH timer if it is active.
 *   - On timer expiration, clears OGH and fan control flags, sets fans to maximum speed, resets thermal mode,
 *     clears OGH status, resets duplex settings, and triggers an OMCC timeout event.
 *   - Detects changes in the OGH existence flag and updates the system power state and thermal tables accordingly.
 * 	 - The timeout is 120 seconds.
 *
 * Platform-specific power state changes are handled for AMD and Intel platforms.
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

/**
 * @brief Clears the DPLX (Dynamic Power Limit Extension) settings for the platform.
 *
 * This function resets various OGH (OEM Generic Handler) related power limit variables
 * and status flags to their default values, depending on the platform.
 * - For AMD platforms, it clears SPL, sPPT, and fPPT values and their corresponding status bits,
 *   and sets the APML update time to 300ms.
 * - For other platforms, it clears PL1, PL2, and PL4 power limit values.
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


