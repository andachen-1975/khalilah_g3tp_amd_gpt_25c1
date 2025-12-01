/*
 * Copyright (c) Quanta Computer Inc. All rights reserved.
 *
 * This file contains proprietary information related to keyboard backlight
 * per-key synchronization effects. Unauthorized copying, modification,
 * distribution, or use of this file is strictly prohibited.
 *
 * For more details about keyboard backlight per-key sync effects,
 * please contact Quanta Computer Inc.
 */
#include "..\include.h"

#if (HP_4ZONE_ANIMATION_26C1)

/**
 * @brief Initializes the per-key LED synchronization settings.
 *
 * This function configures the LED synchronization parameters for per-key lighting mode.
 * It sets the sync speed to achieve a 50fps refresh rate (20ms per frame) and
 * initializes the LED mode to synchronized mode 13.
 *
 * @note The sync speed value of 2 corresponds to 20ms intervals (50fps).
 *       A value of 4 would correspond to 40ms intervals (25fps).
 *
 * @return void
 */
void WithPerkeySync_Init()
{
	Led_Sync_Speed = 2;                 // about 4*10ms = 40ms as 25fps, 2: 20ms as 50fps
	LED_Mode_Flag = _Def_Mode13_Sync;
}

/**
 * @brief Services the per-key LED synchronization functionality.
 *
 * This function manages the LED synchronization service based on a time-based trigger.
 * It performs the following operations:
 * - Checks if sufficient time has elapsed based on Led_Sync_Speed
 * - Resets the main timebase counter
 * - Retrieves per-key brightness and virtual key data (when perkey_sync is enabled)
 * - Updates the LED driver data buffer with RGB values for 4 LED zones
 * - Launches the LED driver to apply the updated configuration
 *
 * @note This function returns early if Led_Main_TimeBase hasn't reached Led_Sync_Speed
 * @note The LED IC type offset is determined by LedIcType variable
 * @note Requires perkey_sync to be defined for per-key brightness synchronization
 *
 * @return void
 */
void WithPerkeySync_Service()
{
	BYTE i;

	if (Led_Main_TimeBase < Led_Sync_Speed)
	{
		return;
	}

	Led_Main_TimeBase = 0;
#if perkey_sync
	Perkey_GetBrightness();					// sync mode, get perkey brightness
	Perkey_GetVirtualKey7Row();
#endif

	for (i=0; i<4; i++)
	{
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = LedZone[i].bRed;
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = LedZone[i].bGreen;
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = LedZone[i].bBlue;
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#endif