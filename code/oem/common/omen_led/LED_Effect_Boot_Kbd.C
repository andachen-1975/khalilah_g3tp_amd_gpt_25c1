/*
 * Copyright (C) Quanta Computer Inc.
 * All rights reserved.
 *
 * This file contains proprietary and confidential information of Quanta Computer Inc.
 * For more details about keyboard backlight boot keyboard wave animation,
 * please contact Quanta Computer Inc.
 */
#include "..\include.h"

#if (HP_4ZONE_ANIMATION_26C1)
#define     Boot_Kbd_Round              xbBIOS_Direct            // 0x0147 

#define     Boot_4ZoneKBD_LOOP_TIMES    3                       // 3 round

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
void BIOS_POST_Kbd_Init(void)       // 10ms     // 21
{
	xwBIOS_Step = 0;                                        // 4zone kbd animation step begin from 0
	Boot_Kbd_Round = 0;                                     // need 3 loop , 1oop 4S, 3loop = 12S
	// Led_Max_Brightness = 0xFF;                              // full brighenss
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
void BIOS_POST_Kbd_Service(void)    // 10ms     // 21
{
	BYTE *pSrc;

	if (Led_Main_TimeBase % 4)	                    // only 40ms
	{
		return;
	}

	Led_Main_TimeBase = 0;

	// if(bBootDelay)        // boot delay time about LED_Command_ESPI*40ms.
	// {
	//     bBootDelay--;
	//     return;
	// }

	if (xwBIOS_Step>=sizeof(Boot_Kbd_code)/sizeof(s4ZONE))
	{
		xwBIOS_Step = 0;                                    // re-run again
		Boot_Kbd_Round++;                                   // loop counter incremnet by 1,

		if (Boot_Kbd_Round >= Boot_4ZoneKBD_LOOP_TIMES)     // is it arrive 3 round ?
		{
			Boot_Kbd_Round = 0;
			LED_Mode_Flag = 0;                              // clear animation behave
#if first_start_up

			if (FgEC_FirstSU)                           // EC power lost then first poewr on to turn off the LED when boot animation finish
			{
				//                LED_Run_Mode = _Def_Mode_Dark;
				LED_Run_Mode = _Def_Mode_White;
				FgEC_FirstSU = 0;

				if (IS_MASK_SET(KBC_FLAG03, bOobeSetted))
				{
					b14FourZoneOobeRebootOff = 1; // disabled 4zone backlit after reboot boot animation
					b15FourZoneOobeOffIgnore = 1; // ignored ogh off command during oobe
				}
			}
			else
			{
				LED_Run_Mode = _Def_Mode6_Static;                 // default white light change to 4 color set for every zone.

				if (b14FourZoneOobeRebootOff == 1)
				{
					b14FourZoneOobeRebootOff = 0;
					CLEAR_MASK(GamingCtrlFlag0, Keyboard_Backlight_ON); // 4zone keyboard and lightbar off
					//KBBL_LEVEL_SET = vbacklit2C18_0p;  // forced keyboard & lightbar off
				}
			}

#else
			LED_Run_Mode = _Def_Mode6_Static;                 // default white light change to 4 color set for every zone.
#endif
			return;
		}
	}

	pSrc = (BYTE*)&Boot_Kbd_code[xwBIOS_Step++];
	SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][0]] = *pSrc++; // Z1 - R
	SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][1]] = *pSrc++; // Z1 - G
	SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][2]] = *pSrc++; // Z1 - B
	SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][0]] = *pSrc++; // Z2 - R
	SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][1]] = *pSrc++; // Z2 - G
	SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][2]] = *pSrc++; // Z2 - B
	SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][0]] = *pSrc++; // Z3 - R
	SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][1]] = *pSrc++; // Z3 - G
	SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][2]] = *pSrc++; // Z3 - B
	SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][0]] = *pSrc++; // Z4 - R
	SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][1]] = *pSrc++; // Z4 - G
	SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][2]] = *pSrc;   // Z4 - B
	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef     Boot_Kbd_Round               // xbBIOS_Direct            // 0x0147     
#endif
