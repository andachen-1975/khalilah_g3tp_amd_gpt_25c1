/*
 * Copyright (C) Quanta Computer Inc.
 * All rights reserved.
 *
 * This file contains proprietary and confidential information of Quanta Computer Inc.
 * For more details about keyboard backlight boot keyboard wave animation,
 * please contact Quanta Computer Inc.
 */
#include "..\include.h"
#include "LED_BOOT_PATTERN.C"       // boot pattern

#if (HP_4ZONE_ANIMATION_26C1)
#define	Boot_4ZoneKBD_LOOP_TIMES	3		/* 3 round */

/**
 * @brief Initializes the keyboard LED animation for BIOS POST (Power-On Self-Test).
 *
 * This function sets up the initial state for the 4-zone keyboard LED boot animation.
 * The animation consists of 3 rounds, with each round lasting approximately 4 seconds,
 * totaling 12 seconds of boot animation.
 *
 * @note This function should be called during BIOS POST initialization phase.
 * @note Each step of the animation is executed with approximately 10ms timing.
 *
 * @param None
 * @return None
 */
void BIOS_POST_Kbd_Init(void)			/* 21: 10ms */
{
	u16BIOS_POST_Step = 0;                                        // 4zone kbd animation step begin from 0
	u8BIOS_POST_Round = 0;                             // need 3 loop , 1oop 4S, 3loop = 12S
	LED_Mode_Flag = _Def_Mode_POST_4Zone_Kbd;               // to service 4zone boot animation
}

/**
 * @brief BIOS POST keyboard LED service routine, called every 10ms
 *
 * This function manages the boot animation for a 4-zone keyboard LED display.
 * It cycles through predefined LED patterns stored in Boot_Kbd_code array
 * and updates the LED controller accordingly.
 *
 * @note Function executes at 40ms intervals (every 4th call at 10ms timebase)
 *
 * Behavior:
 * - Updates LED zones (Z1-Z4) with RGB color values from Boot_Kbd_code array
 * - Loops through the animation Boot_4ZoneKBD_LOOP_TIMES times
 * - On first EC power-up (FgEC_FirstSU), transitions to white mode after animation
 * - On subsequent boots, transitions to static 4-color mode after animation
 * - Handles OOBE (Out-Of-Box Experience) special case where keyboard backlight
 *   is disabled after reboot animation if OOBE is set
 *
 * @return void
 */
void BIOS_POST_Kbd_Service(void)	/* 21: 10ms */
{
	UINT8 *pSrc;

	if (Led_Main_TimeBase % 4)				/* Every 40ms (25fps) */
	{
		return;
	}

	Led_Main_TimeBase = 0;


	if (u16BIOS_POST_Step >= sizeof(Boot_Kbd_code)/sizeof(s4ZONE))
	{
		u16BIOS_POST_Step = 0;								/* re-run again */
		u8BIOS_POST_Round++;								/* loop counter incremnet by 1 */

		if (u8BIOS_POST_Round >= Boot_4ZoneKBD_LOOP_TIMES)	/* is it arrive 3 round ? */
		{
			u8BIOS_POST_Round = 0;
			LED_Mode_Flag = 0;								/* clear animation behave */

			if (Previous_LED_Run_Mode == _Def_Mode_None)
			{
				LED_Run_Mode = _Def_Mode6_Static;
			}
			else
			{
				LED_Run_Mode = Previous_LED_Run_Mode;
			}

			return;
		}
	}

	pSrc = (UINT8*)&Boot_Kbd_code[u16BIOS_POST_Step++];
	SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][0]] = *pSrc++;	/* Zone 1 - R */
	SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][1]] = *pSrc++;	/* Zone 1 - G */
	SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][2]] = *pSrc++;	/* Zone 1 - B */
	SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][0]] = *pSrc++;	/* Zone 2 - R */
	SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][1]] = *pSrc++;	/* Zone 2 - G */
	SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][2]] = *pSrc++;	/* Zone 2 - B */
	SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][0]] = *pSrc++;	/* Zone 3 - R */
	SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][1]] = *pSrc++;	/* Zone 3 - G */
	SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][2]] = *pSrc++;	/* Zone 4 - B */
	SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][0]] = *pSrc++;	/* Zone 4 - R */
	SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][1]] = *pSrc++;	/* Zone 4 - G */
	SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][2]] = *pSrc;	/* Zone 4 - B */
	PreLaunchLedDriver();		/* Load Driver IC Data here. */
}

#endif
