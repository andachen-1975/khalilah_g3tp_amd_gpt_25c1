/*
 * Copyright (c) Quanta Computer Inc. All rights reserved.
 *
 * LED_Effect_Boot.C
 *
 * Keyboard backlight boot effect implementation for HP 4-zone animation.
 * This module handles BIOS POST LED animations including initialization,
 * timing control, pattern sequencing, and synchronization with per-key
 * RGB keyboard controllers.
 */
#include "..\include.h"

#if (HP_4ZONE_ANIMATION_26C1)

BYTE    bBootDelay;

#define BOOT_USE_PATTERN        TRUE

#include "LED_BOOT_PATTERN.C"       // boot pattern

/**
 * @brief Initialize BIOS POST LED animation parameters
 *
 * This function initializes the BIOS POST (Power-On Self-Test) LED animation
 * by configuring timing parameters, animation direction, and synchronization
 * with per-key RGB keyboard controller.
 *
 * @note This function is called during system boot and expects to be invoked
 *       approximately every 10ms
 *
 * Initialization includes:
 * - Sets animation speed to 4 (resulting in ~40ms frame time for 25 fps)
 * - Resets animation step counter and direction
 * - Sets LED mode to BIOS POST mode
 * - Configures boot animation delay based on ESPI command (default 3, ~120ms)
 * - Enables keyboard backlight flag for per-key illumination
 * - Retrieves brightness settings from per-key controller (if enabled)
 * - Triggers per-key boot animation sequence (if enabled)
 * - Handles first startup and project ID detection logic
 *
 * @pre LED_Command_ESPI contains the delay configuration (0 for default)
 * @post LED animation parameters are configured and ready for execution
 *
 * @see Perkey_GetBrightness()
 * @see Perkey_BootAnimationGo()
 */
void BIOS_POST_Init(void)           // 10ms
{
	xbBIOS_Speed = 4;                       // about 4*10ms = 40ms as 25 fps
	xwBIOS_Step = 0;
	xbBIOS_Direct = 0;
	// Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode_BIOS_POST;

	if (LED_Command_ESPI == 0)              // for Fine-tune boot animation time
		// bBootDelay = 5;                     // delay 5*40 = 200ms to do the boot animation
	{
		bBootDelay = 3;    // delay 5*40 = 200ms to do the boot animation, FW V22 changed
	}
	else
	{
		bBootDelay = LED_Command_ESPI;    // for manual adjust delay the boot animation time
	}

	SET_MASK(GamingCtrlFlag0, Keyboard_Backlight_ON);       // on boot animation to force perkey inform EC backliht on flag set.
#if perkey_sync
	Perkey_GetBrightness();                 // before boot animation, should get keyboard brightness from perkey
	Perkey_BootAnimationGo();               // inform the perkey ready to execute the boot animation

	if (IS_MASK_CLEAR(bSysFlag2, ProjectIdF) && RGB_KB_DET_ID == KBD_IS_Perkey)
	{
		LED_Mode_Flag = _Def_Mode_None;
#if first_start_up

		if (FgEC_FirstSU)
		{
			FgEC_FirstSU = 0;
		}

#endif
	}

#else
	LED_Mode_Flag = _Def_Mode_None;
#endif
}

/**
 * @brief BIOS POST LED service routine called every 10ms
 *
 * This function manages the LED animation during BIOS POST (Power-On Self-Test).
 * It updates LED patterns at 40ms intervals and cycles through boot animation frames.
 *
 * @details
 * - Timing: Called every 10ms, executes LED updates every 40ms (when timebase % 4 == 0)
 * - Handles boot delay countdown before starting animation
 * - Cycles through PostBootPattern array to create boot animation
 * - Supports per-key synchronization mode if enabled
 * - Writes RGB values to 4 LED zones via SMB_LedD_WrDATA buffer
 * - Transitions to configured LED mode after animation completes
 * - On first startup (EC power lost), defaults to Sync mode with Color Cycle animation
 *
 * @return void
 */
void BIOS_POST_Service(void)        // 10ms
{
	BYTE *pSrc;

	if (Led_Main_TimeBase % 4)	                    // only 40ms
	{
		return;
	}

	Led_Main_TimeBase = 0;

	if (bBootDelay)       // boot delay time about LED_Command_ESPI*40ms.
	{
		bBootDelay--;
		return;
	}

	xwBIOS_Step++;
#if perkey_sync

	if (Previous_LED_Run_Mode == _Def_Mode_None || Previous_LED_Run_Mode == _Def_Mode13_Sync)
	{
		Perkey_GetVirtualKey7Row();
	}

#endif

	if (xwBIOS_Step>=sizeof(PostBootPattern)/sizeof(s4ZONE))
	{
		//if( LedZone[0].bRed != 0xFF && LedZone[0].bGreen != 0xFF && LedZone[0].bBlue != 0xFF &&
		//   LedZone[3].bRed != 0xFF && LedZone[3].bGreen != 0xFF && LedZone[3].bBlue != 0xFF    )
		//{
		xwBIOS_Step = 0;
		LED_Mode_Flag = 0;
#if perkey_sync
		GetPerkeyConfig();
#endif

		if (Previous_LED_Run_Mode == _Def_Mode_None)
		{
			LED_Run_Mode = _Def_Mode13_Sync;  // post display as sync mode
		}
		else
		{
			LED_Run_Mode = Previous_LED_Run_Mode;  // post display as Previous_LED_Run_Mode
		}

#if first_start_up

		if (FgEC_FirstSU)                           // EC power lost then first poewr on to turn off the LED when boot animation finish
		{
			LED_Run_Mode = _Def_Mode13_Sync;          // post display as sync mode
			FgEC_FirstSU = 0;

			if (AnimationConfig == 0)               // no OGH animation set, to load default as color-cycle, middle speed and themes volcano.
			{
				AnimationConfig = OGH_Speed_Medium +
								  OGH_Direct_Left +
								  OGH_Theme_Voicano; // deault volcano and medium speed
				EffectModeSelect09_0B = OGH_09_0B_ColorCycling; // defualt color cycle.
				EffectConfig09_0B = AnimationConfig;
			}
		}

#endif
		//}
		return;         // the boot animation finished, don't change, return
	}

	pSrc = (BYTE*)&PostBootPattern[xwBIOS_Step];
	SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][0]] = *pSrc++; //R
	SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][1]] = *pSrc++; //G
	SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][2]] = *pSrc++; //B
	SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][0]] = *pSrc++; //R
	SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][1]] = *pSrc++; //G
	SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][2]] = *pSrc++; //B
	SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][0]] = *pSrc++; //R
	SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][1]] = *pSrc++; //G
	SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][2]] = *pSrc++; //B
	SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][0]] = *pSrc++; //R
	SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][1]] = *pSrc++; //G
	SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][2]] = *pSrc; //B
	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#endif
