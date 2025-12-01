/*
 * *****************************************************************************
 * Copyright (C) [Year] Quanta Computer Inc.
 * All Rights Reserved.
 *
 * This software contains confidential information and trade secrets of Quanta
 * Computer Inc. Use, disclosure, or reproduction is prohibited without the
 * prior written authorization of Quanta Computer Inc.
 *
 * File: LED_OGH_WMI_CMD.C
 * Description: HP WMI command handler for keyboard backlight control via
 *              OMEN Gaming Hub (OGH). Processes LED animation modes, zone
 *              colors, and lighting effects for 4-zone keyboard configurations.
 * *****************************************************************************
 */
#include "..\include.h"

#if (HP_4ZONE_ANIMATION_26C1)

#define IsOGH_Static()      (!(AnimationConfig || /*AnimationMode||*/ AnimationModeSelect))        // when all config is 0 zone for static set.

/**
 * @brief Converts OGH theme configuration to internal theme representation.
 *
 * This function maps the global OGH_ThemeConfig value to the corresponding
 * internal theme identifier used by the system.
 *
 * @return BYTE Internal theme identifier:
 *         - Theme_Starry (5) if OGH_Theme_Galaxxy is selected
 *         - Theme_Volcano (2) if OGH_Theme_Voicano is selected
 *         - Theme_Forest (3) if OGH_Theme_Jungle is selected
 *         - Theme_Ocean (4) if OGH_Theme_Ocean is selected
 *         - Custom_Theme (66) if OGH_Theme_Custom is selected
 *         - Theme_Volcano (2) as default for any other value
 *
 * @note The function reads from the global variable OGH_ThemeConfig
 * @note Theme_Volcano is used as the default fallback theme
 */
BYTE OghThemeNumCovert2MyTheme(void)
{
	switch (OGH_ThemeConfig)
	{
	case OGH_Theme_Galaxxy:
		return  Theme_Starry;       // 5

	case OGH_Theme_Voicano:
		return  Theme_Volcano;      // 2

	case OGH_Theme_Jungle:
		return  Theme_Forest;       // 3

	case OGH_Theme_Ocean:
		return  Theme_Ocean;        // 4

	case OGH_Theme_Custom:
		return  Custom_Theme;       // 66

	default:
		break;
	}

	return  Theme_Volcano;              // 2
}

/**
 * @brief Processes and configures LED animation based on the selected OGH (Omen Gaming Hub) animation mode.
 *
 * This function evaluates the current AnimationModeSelect and configures the appropriate LED animation
 * parameters including speed, theme, direction, and run mode. It handles various animation effects such as
 * color cycling, breathing, wave, starlight, raindrop, confetti, and sunshine.
 *
 * @note Most animation modes only apply when OGH_ThemeConfig is not set to OGH_Theme_Custom.
 * @note Some modes (Ghosting, Ripple, OmenX, Audio, Swipe, Static) are currently disabled or unused.
 *
 * Supported Animation Modes:
 * - OGH_ColorCycling (4): Configures color cycling animation with LED_Wave
 * - OGH_StarLight (5): Configures starlight effect with LED_Zoom
 * - OGH_Breathing (6): Configures breathing effect with LED_Breath
 * - OGH_Ghosting (7): Currently unused/disabled
 * - OGH_Ripple (8): Currently unused/disabled
 * - OGH_Wave (9): Configures wave animation with directional support
 * - OGH_OmenX (10): Currently unused/disabled
 * - OGH_RainDrop (11): Configures raindrop effect with LED_Zoom
 * - OGH_Audio (12): Currently commented out/disabled
 * - OGH_Confetti (13): Configures confetti effect (speed only)
 * - OGH_SunShine (14): Configures sunshine effect (speed only)
 * - OGH_Swipe (15): Currently commented out/disabled
 * - OGH_Static (16): Currently commented out/disabled
 *
 */
void RunOGH_AnimationRequire()
{
	switch (AnimationModeSelect)
	{
	case OGH_ColorCycling:          // 4
		if (OGH_ThemeConfig != OGH_Theme_Custom)            // color is not a custom set
		{
			LED_Wave.Speed = OGH_SpeedConfig;               // used LED_Wave, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
			LED_Wave.Theme = OghThemeNumCovert2MyTheme();   // color cycle, share with LED_Wave variable
			LED_Run_Mode = _Def_Mode2_ColorCycle;           // mode 2
		}

		break;

	case OGH_StarLight:             // 5
		if (OGH_ThemeConfig != OGH_Theme_Custom)            // color is not a custom set
		{
			LED_Zoom.Speed = OGH_SpeedConfig;               // used LED_Zoom, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
			LED_Wave.Theme = OghThemeNumCovert2MyTheme();   // used LED_Wave
			LED_Run_Mode = _Def_Mode7_Star;                 // mode 7
		}

		break;

	case OGH_Breathing:             // 6
		if (OGH_ThemeConfig != OGH_Theme_Custom)            // color is not a custom set
		{
			LED_Breath.Speed = OGH_SpeedConfig;             // get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
			LED_Breath.Theme = OghThemeNumCovert2MyTheme(); // used LED_Wave
			LED_Run_Mode = _Def_Mode1_Breathing;            // mode 1
		}

		break;

	case OGH_Ghosting:              // 7                    // un-sync non used
		break;

	case OGH_Ripple:                // 8                    // un-sync non used
		break;

	case OGH_Wave:                  // 9
		if (OGH_ThemeConfig != OGH_Theme_Custom)            // color is not a custom set
		{
			LED_Wave.Speed = OGH_SpeedConfig;               // get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
			LED_Wave.Theme = OghThemeNumCovert2MyTheme();   // used LED_Wave

			if (OGH_DirectConfig == OGH_Direct_Left)        // check OGH direction config
			{
				LED_Wave.Direct = _WAVE_to_Left;    // wave from right to left
			}
			else
			{
				LED_Wave.Direct = _WAVE_to_Right;    // wave from left to right
			}

			LED_Run_Mode = _Def_Mode3_Wave;                 // mode 2
		}

		break;

	case OGH_OmenX:                 // 10                    // un-sync non used
		break;

	case OGH_RainDrop:              // 11
		if (OGH_ThemeConfig != OGH_Theme_Custom)            // color is not a custom set
		{
			LED_Zoom.Speed = OGH_SpeedConfig;               // co-use LED_Zoom, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
			LED_Wave.Theme = OghThemeNumCovert2MyTheme();   // co-use LED_Wave variable
			LED_Run_Mode = _Def_Mode_Raining;               // mode 19
		}

		break;

	case OGH_Audio:                 // 12
		// if( bZone == 2 )            // only 2 color pattern // color as custom set and last zone color set,
		// {
		//     LED_Shift.Theme = Custom_Theme;                 // co-use LED_Wave variable
		//     LED_Run_Mode = _Def_Mode_Audio;                 // mode 15
		// }
		break;

	case OGH_Confetti:              // 13                   // only speed
		LED_Zoom.Speed = OGH_SpeedConfig;                   // co-use LED_Zoom, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
		LED_Run_Mode = _Def_Mode_Confetti;                  // mode 14
		break;

	case OGH_SunShine:              // 14                   // non-open the color give user define
		LED_Zoom.Speed = OGH_SpeedConfig;                   // co-use LED_Zoom, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
		LED_Run_Mode = _Def_Mode_Sun;                       // mode 12
		break;

	case OGH_Swipe:                 // 15
		// if( bZone == 2 )            // only 2 color pattern // color as custom set and last zone color set,
		// {
		//     LED_Shift.Speed = OGH_SpeedConfig;              // get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
		//     LED_Shift.Theme = Custom_Theme;                 // co-use LED_Wave variable
		//     if( OGH_DirectConfig == OGH_Direct_Left )       // check OGH direction config
		//         LED_Shift.Direct = _Shift_To_Left;          // swipe from right to left
		//     else
		//         LED_Shift.Direct = _Shift_To_Right;         // swipe from left to right
		//     LED_Run_Mode = _Def_Mode4_Swipe;                // mode 4
		// }
		break;
		// case OGH_Static:                // 16
		// if( bZone == 4 )                                    // color as custom set and last zone color set,
		// {
		//     std_memcpy(&LedZone[0].bRed, &WmiLightZone[0].bRed, 4*3);
		//     if( LED_Mode_Flag != _Def_Mode6_Static )        // has been at static?, if no, set static mode
		//         LED_Run_Mode = _Def_Mode6_Static;           // mode 6
		// }
		break;
	}
}

/**
 * @brief Configures and activates the light bar animation mode based on current animation settings.
 *
 * This function evaluates the AnimationMode flags to determine the appropriate LED behavior:
 * - If animation is enabled (b1_Animation_On), it checks for synchronization mode:
 *   - If b2_Animation_Sync is set, the LED mode is set to sync mode (_Def_Mode13_Sync)
 *   - Otherwise, it runs the OGH animation requirement routine
 * - If animation is disabled, the light bar remains in its current state
 *
 * Additionally, when perkey_sync is enabled and the keyboard backlight is off,
 * this function notifies the perkey system to turn on the keyboard LED to match
 * the light bar behavior changes.
 *
 * @note The function contains commented-out code sections for OGH UI control and
 *       static mode handling that may be enabled in future implementations.
 *
 */
void Set_LightBar_Animation(void)
{
	if (IS_MASK_SET(AnimationMode, b1_Animation_On))        // animation on
	{
		// if( IS_MASK_SET(AnimationMode, b0_OGH_UI_On) )      // OGH UI on
		{
			// if( !b0AnimationOn )
			// {
			//     LED_Run_Mode = _Def_Mode20_AnimationOn;     // as lightbar warm-up mode
			// }
			// else
			{
				if (IS_MASK_SET(AnimationMode, b2_Animation_Sync))      // animation sync with perkey
				{
					LED_Run_Mode = _Def_Mode13_Sync;            // as sync mode
				}
				else                                                    // animation non-sync with perkey
				{
					RunOGH_AnimationRequire();              //
				}
			}
		}
		// else                                                // OGH UI Off
		// {
		//     RunOGH_AnimationRequire();                      //
		// }
	}
	else                                                    // animation off
	{
		// LED_Run_Mode = _Def_Mode6_Static;                   // as static mode
	}

#if perkey_sync

	if (IS_MASK_CLEAR(GamingCtrlFlag0, Keyboard_Backlight_ON))
	{
		Perkey_KbLight(0x01);                               // to inform perkey the OGH change lightbar behavior , need turn on KBD LED.
	}

#endif
}

/**
 * @brief Retrieves the RGB color values for a specified LED light zone.
 *
 * This function reads the zone index from the input pointer, then retrieves
 * the corresponding Red, Green, and Blue color values from the LED data array
 * and writes them sequentially to the provided buffer.
 *
 * @param[in,out] ptr Pointer to a buffer where:
 *                    - Input: First byte contains the zone index
 *                    - Output: First three bytes will contain R, G, B values respectively
 *
 * @note The function modifies the buffer in-place, overwriting the zone index
 *       with the RGB color values.
 * @note Assumes SMB_LedD_WrDATA and LED_Array_Table are properly initialized.
 * @note The zone index is offset by LedIcType when accessing LED_Array_Table.
 */
void GetLightZoneColor(BYTE *ptr)
{
	BYTE bZone = *ptr;
	*ptr++ = SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][0]];            // return zone1 R value
	*ptr++ = SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][1]];            // return zone1 G value
	*ptr   = SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][2]];            // return zone1 B value
}

/**
 * @brief Converts OGH (OMEN Gaming Hub) color values to IEC color format for keyboard LED zones
 *
 * This function performs color conversion from OGH format to IEC format for a 4-zone keyboard.
 * It first backs up existing colors if certain conditions are met (per-key sync mode), then
 * copies WMI light zone colors and converts any matching static colors from the 18-color palette.
 *
 * @param bKbdType The keyboard type identifier (e.g., KBD_IS_4Zone)
 *
 * @note The function operates on global arrays:
 *       - LedZone[]: Destination array for converted LED zone colors
 *       - WmiLightZone[]: Source array containing OGH color values
 *       - Static_18_Color[]: Lookup table containing OGH to IEC color mappings
 *
 * @note Uses global variables ITempB05 and ITempB06 as loop counters
 *
 * @note In per-key sync mode with 4-zone keyboard and specific diagnostic conditions,
 *       the function backs up previous colors to F2_BLightTs_Pre_Color array
 *
 * @note The function processes 4 zones and checks against 18 predefined static colors
 *       for exact RGB matches before performing conversion
 */
void OGH_to_IEC_Color_conversion(BYTE bKbdType)
{
#if perkey_sync

	if (RGB_KB_DET_ID == KBD_IS_4Zone && GamingF2DiagMode == 0x55
			&& IS_MASK_CLEAR(LightBarPreStFlag, Et_F2_KB_BL_Color))
	{
		std_memcpy(&F2_BLightTs_Pre_Color[0].bRed, &LedZone[0].bRed, 4*3);
		SET_MASK(LightBarPreStFlag, Et_F2_KB_BL_Color);
	}

#endif
	std_memcpy(&LedZone[0].bRed, &WmiLightZone[0].bRed, 4*3);

	for (ITempB05=0; ITempB05<4; ITempB05++)            // for zone 1 to zone 4
	{
		for (ITempB06=0; ITempB06<18; ITempB06++)       // for static 18 color
		{
			if (WmiLightZone[ITempB05].bRed == Static_18_Color[ITempB06].OGH.bRed &&
					WmiLightZone[ITempB05].bGreen == Static_18_Color[ITempB06].OGH.bGreen &&
					WmiLightZone[ITempB05].bBlue == Static_18_Color[ITempB06].OGH.bBlue)            // check OGH static color is standard 18 color or not
			{
#if 0

				if (bKbdType == KBD_IS_4Zone)
				{
					LedZone[ITempB05].bRed = Static_18_Color[ITempB06].IEC_4Z.bRed;                    // convers the OGH static red color to IEC red color
					LedZone[ITempB05].bGreen = Static_18_Color[ITempB06].IEC_4Z.bGreen;
					LedZone[ITempB05].bBlue = Static_18_Color[ITempB06].IEC_4Z.bBlue;
				}
				else
#endif
				{
					LedZone[ITempB05].bRed = Static_18_Color[ITempB06].IEC.bRed;                    // convers the OGH static red color to IEC red color
					LedZone[ITempB05].bGreen = Static_18_Color[ITempB06].IEC.bGreen;
					LedZone[ITempB05].bBlue = Static_18_Color[ITempB06].IEC.bBlue;
				}

				break;
			}
		}
	}
}

/**
 * @brief Processes and configures LED animation modes based on OGH (Omen Gaming Hub) settings.
 *
 * This function handles the transition between different LED animation modes for keyboard
 * lighting effects. It processes zone-based color settings and applies the appropriate
 * animation configuration based on the selected mode.
 *
 * @param bZone The zone index being configured (0-based, typically 0-3 for 4 zones)
 *
 * @note Special handling for static mode: When all zones are set (bZone == 3), it triggers
 *       color conversion and mode switching.
 *
 * @note Most animation modes only trigger when:
 *       - OGH_ThemeConfig is set to OGH_Theme_Custom
 *       - bZone equals 3 (last zone, indicating all zones are configured)
 *
 * @details Supported animation modes:
 *  - OGH_ColorCycling (4): Cycles through colors with configurable speed and theme
 *  - OGH_StarLight (5): Star-like lighting effect with speed and theme control
 *  - OGH_Breathing (6): Pulsing brightness effect with speed and theme control
 *  - OGH_Wave (9): Wave effect moving left or right with configurable direction
 *  - OGH_RainDrop (11): Raindrop effect with speed and theme control
 *  - OGH_Audio (12): Audio-reactive mode (requires 2 zones, triggers at bZone == 1)
 *  - OGH_Swipe (15): Swipe effect with directional control (requires 2 zones, triggers at bZone == 1)
 *
 * @details Unsupported/non-synchronized modes:
 *  - OGH_Ghosting (7)
 *  - OGH_Ripple (8)
 *  - OGH_OmenX (10)
 *  - OGH_Confetti (13)
 *  - OGH_SunShine (14)
 *
 */
void HookAinmationProcess(BYTE bZone)
{
	if (IsOGH_Static())
	{
		if (bZone == 4-1)                               // static last zone color set,
		{
			//OGH_to_IEC_Color_conversion(KBD_IS_Perkey);     // lightbar device
			OGH_to_IEC_Color_conversion(0);     // lightbar device

			if (LED_Mode_Flag != _Def_Mode6_Static)         // has been at static?, if no, set static mode
			{
				LED_Run_Mode = _Def_Mode6_Static;    // mode 6
			}
		}

		return;
	}

	switch (AnimationModeSelect)
	{
	case OGH_ColorCycling:          // 4
		if (OGH_ThemeConfig == OGH_Theme_Custom && bZone == 4-1)      // color as custom set and last zone color set
		{
			LED_Wave.Speed = OGH_SpeedConfig;               // used LED_Wave, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
			LED_Wave.Theme = OghThemeNumCovert2MyTheme();   // color cycle, share with LED_Wave variable
			LED_Run_Mode = _Def_Mode2_ColorCycle;           // mode 2
		}

		break;

	case OGH_StarLight:             // 5
		if (OGH_ThemeConfig == OGH_Theme_Custom && bZone == 4-1)      // color as custom set and last zone color set
		{
			LED_Zoom.Speed = OGH_SpeedConfig;               // used LED_Zoom, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
			LED_Wave.Theme = OghThemeNumCovert2MyTheme();   // used LED_Wave
			LED_Run_Mode = _Def_Mode7_Star;                 // mode 7
		}

		break;

	case OGH_Breathing:             // 6
		if (OGH_ThemeConfig == OGH_Theme_Custom && bZone == 4-1)      // color as custom set and last zone color set
		{
			LED_Breath.Speed = OGH_SpeedConfig;             // get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
			LED_Breath.Theme = OghThemeNumCovert2MyTheme(); // used LED_Wave
			LED_Run_Mode = _Def_Mode1_Breathing;            // mode 1
		}

		break;

	case OGH_Ghosting:              // 7                    // un-sync non used
		break;

	case OGH_Ripple:                // 8                    // un-sync non used
		break;

	case OGH_Wave:                  // 9
		if (OGH_ThemeConfig == OGH_Theme_Custom && bZone == 4-1)      // color as custom set and last zone color set
		{
			LED_Wave.Speed = OGH_SpeedConfig;               // get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
			LED_Wave.Theme = OghThemeNumCovert2MyTheme();   // used LED_Wave

			if (OGH_DirectConfig == OGH_Direct_Left)        // check OGH direction config
			{
				LED_Wave.Direct = _WAVE_to_Left;    // wave from right to left
			}
			else
			{
				LED_Wave.Direct = _WAVE_to_Right;    // wave from left to right
			}

			LED_Run_Mode = _Def_Mode3_Wave;                 // mode 2
		}

		break;

	case OGH_OmenX:                 // 10                    // un-sync non used
		break;

	case OGH_RainDrop:              // 11
		if (OGH_ThemeConfig == OGH_Theme_Custom && bZone == 4-1)      // color as custom set and last zone color set
		{
			LED_Zoom.Speed = OGH_SpeedConfig;               // co-use LED_Zoom, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
			LED_Wave.Theme = OghThemeNumCovert2MyTheme();   // co-use LED_Wave variable
			LED_Run_Mode = _Def_Mode_Raining;               // mode 19
		}

		break;

	case OGH_Audio:                 // 12
		if (bZone == 2-1)             // only 2 color pattern // color as custom set and last zone color set,
		{
			LED_Shift.Theme = Custom_Theme;                 // co-use LED_Wave variable
			LED_Run_Mode = _Def_Mode_Audio;                 // mode 15
		}

		break;

	case OGH_Confetti:              // 13                   // non-open the color give user define
		break;

	case OGH_SunShine:              // 14                   // non-open the color give user define
		break;

	case OGH_Swipe:                 // 15
		if (bZone == 2-1)             // only 2 color pattern // color as custom set and last zone color set,
		{
			LED_Shift.Speed = OGH_SpeedConfig;              // get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
			LED_Shift.Theme = Custom_Theme;                 // co-use LED_Wave variable

			if (OGH_DirectConfig == OGH_Direct_Left)        // check OGH direction config
			{
				LED_Shift.Direct = _Shift_To_Left;    // swipe from right to left
			}
			else
			{
				LED_Shift.Direct = _Shift_To_Right;    // swipe from left to right
			}

			LED_Run_Mode = _Def_Mode4_Swipe;                // mode 4
		}

		break;
		// case OGH_Static:                // 16
		//     if( bZone == 4-1 )                                    // color as custom set and last zone color set,
		//     {
		//         std_memcpy(&LedZone[0].bRed, &WmiLightZone[0].bRed, 4*3);
		//         if( LED_Mode_Flag != _Def_Mode6_Static )        // has been at static?, if no, set static mode
		//             LED_Run_Mode = _Def_Mode6_Static;           // mode 6
		//     }
		//     break;
	}
}

/**
 * @brief Configures LED zones with static colors from WMI gaming data buffer.
 *
 * This function sets up static LED mode and assigns RGB color values to four LED zones
 * from the gaming data buffer. If the current LED mode is not already static mode,
 * it transitions to static mode (_Def_Mode6_Static).
 *
 * @note The function reads color data from GamingDataBuffer starting at index 5.
 * @note Each LED zone (LedZone[0-3]) is configured with RGB values from consecutive
 *       buffer positions (3 bytes per zone: Red, Green, Blue).
 *
 * Buffer mapping:
 * - Zone 0: GamingDataBuffer[5-7]   (R, G, B)
 * - Zone 1: GamingDataBuffer[8-10]  (R, G, B)
 * - Zone 2: GamingDataBuffer[11-13] (R, G, B)
 * - Zone 3: GamingDataBuffer[14-16] (R, G, B)
 *
 * @pre GamingDataBuffer must contain valid RGB data at indices 5-16.
 * @post LED_Run_Mode is set to _Def_Mode6_Static if not already in static mode.
 * @post All four LedZone elements are updated with new RGB values.
 */
void OGH_Static_WMI_Test(void)
{
	if (LED_Mode_Flag != _Def_Mode6_Static)         // has been at static?, if no, set static mode
	{
		LED_Run_Mode = _Def_Mode6_Static;    // mode 6
	}

	LedZone[0].bRed = GamingDataBuffer[5];
	LedZone[0].bGreen = GamingDataBuffer[6];
	LedZone[0].bBlue = GamingDataBuffer[7];
	LedZone[1].bRed = GamingDataBuffer[8];
	LedZone[1].bGreen = GamingDataBuffer[9];
	LedZone[1].bBlue = GamingDataBuffer[10];
	LedZone[2].bRed = GamingDataBuffer[11];
	LedZone[2].bGreen = GamingDataBuffer[12];
	LedZone[2].bBlue = GamingDataBuffer[13];
	LedZone[3].bRed = GamingDataBuffer[14];
	LedZone[3].bGreen = GamingDataBuffer[15];
	LedZone[3].bBlue = GamingDataBuffer[16];
}

/**
 * @brief Checks if the OGH (Omen Gaming Hub) lighting behavior has changed.
 *
 * This function compares the current gaming data buffer with previously stored
 * lighting effect parameters to determine if any changes have occurred.
 *
 * @details The function checks for changes in:
 * - Animation mode
 * - Effect speed/direction/theme
 * - Custom color count
 * - Audio mode parameters (treble and base intensity for Audio Plus mode)
 * - Individual RGB color values for each custom color
 * - Brightness settings
 *
 * If all parameters match except brightness, the LED driver is reloaded to
 * update the brightness immediately.
 *
 * @return BYTE Returns TRUE if any lighting effect parameter has changed,
 *              FALSE if all parameters remain unchanged.
 *
 * @note Uses global variables:
 * - GamingDataBuffer[] - Input buffer containing new lighting parameters
 * - EffectModet09_0B, EffectModeSelect09_0B, EffectConfig09_0B - Current effect settings
 * - CustomColorCount09_0B - Number of custom colors
 * - AudioTreble09_0B, AudioBase09_0B - Audio mode intensity values
 * - WmiLightZone[] - Current color zone settings
 * - ITempB01, ITempB02 - Temporary iteration variables
 */
BYTE IsOGH_BehaviorChange(void)
{
	if (GamingDataBuffer[0] == EffectModet09_0B       &&        // reserve
			GamingDataBuffer[1] == EffectModeSelect09_0B  &&        // check animation mode change?
			GamingDataBuffer[2] == EffectConfig09_0B      &&        // check effect speed/directino/theme change?
			GamingDataBuffer[6] == CustomColorCount09_0B)           // check color count change?
	{
		// all mode / speed / direction / theme are the same to check color
		if (EffectModeSelect09_0B == OGH_09_0B_Audio)       // audio plus mode?
		{
			AudioTreble09_0B = GamingDataBuffer[4];         // get OgH treble intensity(0-100%)
			AudioBase09_0B =   GamingDataBuffer[5];         // get OgH Base intensity(0-100%)

			if (GamingDataBuffer[4] != AudioTreble09_0B || GamingDataBuffer[5] != AudioBase09_0B)
			{
				return TRUE;                                // return the Lighting effects change
			}
		}

		// check color change?
		for (ITempB01=0; ITempB01<CustomColorCount09_0B; ITempB01++)            // compare the custom color change?
		{
			ITempB02 = ITempB01 * 3 + 7;                    // OGH color set begin byte 7, 1 color have 3 value(RGB)

			if (GamingDataBuffer[ITempB02+_R] !=  WmiLightZone[ITempB01].bRed   ||
					GamingDataBuffer[ITempB02+_G] !=  WmiLightZone[ITempB01].bGreen ||
					GamingDataBuffer[ITempB02+_B] !=  WmiLightZone[ITempB01].bBlue)
			{
				return TRUE;                                // return the Lighting effects change
			}
		}

		// all parameter are the same, to check brighness
		//if (GamingDataBuffer[3] != KeyboardZoneBrightness)  // check brightness change ?
		{
			//	KeyboardZoneBrightness = GamingDataBuffer[3];           // only brightness change
			PreLaunchLedDriver();                           // Load Driver IC Data here.immediate update brigness
			return TRUE;                                    // return the Lighting effects change
		}
		return FALSE;                                       // return OGH behavior has not changed
	}

	return TRUE;                                            // return the Lighting effects change
}

/**
 * @brief Sets up custom color configurations for OGH (OMEN Gaming Hub) lighting zones.
 *
 * This function initializes up to 4 custom color zones by reading RGB values from the
 * GamingDataBuffer starting at byte 7. Each color is defined by 3 consecutive bytes
 * representing Red, Green, and Blue values.
 *
 * @details
 * - Processes up to 4 custom color zones (indexed 0-3)
 * - RGB data starts at byte 7 in GamingDataBuffer
 * - Each color occupies 3 bytes (R, G, B)
 * - If the zone index is less than CustomColorCount09_0B, RGB values are copied from GamingDataBuffer
 * - Otherwise, RGB values are cleared (set to 0)
 *
 * @note Uses global variables:
 *       - WmiLightZone[]: Array to store the RGB color values for each zone
 *       - GamingDataBuffer[]: Source buffer containing the color data
 *       - CustomColorCount09_0B: Number of active custom colors to configure
 *       - ITempB01, ITempB02: Temporary iteration variables
 *
 * @warning Assumes GamingDataBuffer has sufficient size (at least 19 bytes: 7 offset + 4 colors * 3 bytes)
 */
void SetupOGH_CustomColor()
{
	for (ITempB01=0; ITempB01<4; ITempB01++)            // custom color count number(0~3)
	{
		ITempB02 = ITempB01 * 3 + 7;                    // OGH color set begin byte 7, 1 color have 3 value(RGB)

		if (ITempB01 < CustomColorCount09_0B)           // check OGH color count set
		{
			WmiLightZone[ITempB01].bRed = GamingDataBuffer[ITempB02+_R];             // value for red
			WmiLightZone[ITempB01].bGreen = GamingDataBuffer[ITempB02+_G];           // value for green
			WmiLightZone[ITempB01].bBlue = GamingDataBuffer[ITempB02+_B];            // value for blue
		}
		else
		{
			WmiLightZone[ITempB01].bRed = 0;            // clear color value for red
			WmiLightZone[ITempB01].bGreen = 0;          // clear color value for green
			WmiLightZone[ITempB01].bBlue = 0;           // clear color value for blue
		}
	}
}

/**
 * @brief Sets the light bar animation mode based on OGH WMI command 0x20009_0B
 *
 * This function processes the effect mode selection and configures the appropriate
 * LED animation parameters including speed, theme, and direction. It handles various
 * animation modes such as static, breathing, wave, starlight, etc.
 *
 * Supported animation modes:
 * - Static (0): Converts OGH color to IEC color and sets static mode
 * - Sync Per-key (1): Synchronizes with per-key lighting
 * - Color Cycling (2): Cycles through colors with configurable speed
 * - Starlight (3): Star effect with configurable speed and theme
 * - Breathing (4): Breathing effect with configurable speed and theme
 * - Wave (6): Wave effect with configurable speed, theme, and direction
 * - Rain Drop (7): Rain drop effect with configurable speed and theme
 * - Audio (8): Audio-reactive mode
 * - Confetti (9): Confetti effect with configurable speed
 * - Sunshine (10): Sunshine effect with configurable speed
 * - Swipe (11): Swipe effect with configurable speed, theme, and direction
 *
 * @note The function uses global variables:
 *       - EffectModeSelect09_0B: Selected effect mode
 *       - OGH_09_0B_SpeedConfig: Speed configuration
 *       - OGH_09_0B_DirectConfig: Direction configuration
 *       - LED_Run_Mode: Current LED running mode (output)
 *       - Previous_LED_Run_Mode: Saves previous LED mode
 *
 * @note If perkey_sync is enabled and keyboard backlight is off, this function
 *       will turn on the keyboard LED to synchronize with the light bar changes
 *
 * @note OGH command
 * Some command examples here:
 * 	Static - All Zone - Medium - Left - Galaxy - Brightness 100 - Red: Input(00, 00, 15, 64, 00, 00, 04, FF,00,00,  FF,00,00,  FF,00,00,  FF,00,00, ...)
 * 	Sync : Input(00, 01, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00...)
 * 	Color Cycle - Medium - Left - Galaxy - Brightness 10: Input (00, 02, 15, 0A, 00, 00, 00, 00...)
 * 	Starlight - Medium - Left - Brightness 100  - Custom (Red, Green, Blue, White) : Input (00, 03, 15, 64, 00, 00, 04, FF,00,00, 00,FF,00, 00,00,FF, FF,FF,FF)
 * 	Set Lighting bar Animation
 * 		Byte 0 = (Reserve for Zone )
 * 		Byte 1 = Mode (Static, Sync, Color cycling, etc.)
 * 		Byte 2 = Animation Configuration
 * 		Byte 3 = Brightness (value from 0 to 100)
 * 		Byte 4 = Treble Intensity (value from 0 to 100) (For Audio Pulse mode only)
 * 		Byte 5 = Bass Intensity (value from 0 to 100) (For Audio Pulse mode only)
 * 		Byte 6 = Color count // 1-4 (For Static and Animation Theme Custom)
 * 		Byte 7~9 = R/G/B (0-255) for color #0(Zone1)
 * 		Byte 10~12 = R/G/B (0-255) for color #1(Zone2)
 * 		Byte 13~15 = R/G/B (0-255) for color #2(Zone3)
 * 		Byte 16~18 = R/G/B (0-255) for color #3(Zone4)
 * @return void
 */
void Set_LightBar_Animation_200009_0B(void)
{
	switch (EffectModeSelect09_0B)              // judge the animation set by OGH
	{
	default:                                // if not support mode to switch as static mode
	case OGH_09_0B_Static:                  // 0
		//OGH_to_IEC_Color_conversion(KBD_IS_Perkey);     // lightbar device
		OGH_to_IEC_Color_conversion(0);     // lightbar device
		LED_Run_Mode = _Def_Mode6_Static;           // mode 6
		break;

	case OGH_09_0B_SyncPerkey:              // 1            Sync (ignore Byte 0, 2~12)
		LED_Run_Mode = _Def_Mode13_Sync;                    // as sync mode
		break;

	case OGH_09_0B_ColorCycling:            // 2
		LED_Wave.Speed = OGH_09_0B_SpeedConfig;         // used LED_Wave, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
		LED_Wave.Theme = OghThemeNumCovert2MyTheme();   // color cycle, share with LED_Wave variable
		LED_Run_Mode = _Def_Mode2_ColorCycle;           // mode 2
		break;

	case OGH_09_0B_StarLight:               //3
		LED_Zoom.Speed = OGH_09_0B_SpeedConfig;         // used LED_Zoom, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
		LED_Wave.Theme = OghThemeNumCovert2MyTheme();   // used LED_Wave
		LED_Run_Mode = _Def_Mode7_Star;                 // mode 7
		break;

	case OGH_09_0B_Breathing:               // 4
		LED_Breath.Speed = OGH_09_0B_SpeedConfig;       // get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
		LED_Breath.Theme = OghThemeNumCovert2MyTheme(); // used LED_Wave
		LED_Run_Mode = _Def_Mode1_Breathing;            // mode 1
		break;

	case OGH_09_0B_Wave:                    // 6
		LED_Wave.Speed = OGH_09_0B_SpeedConfig;         // get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
		LED_Wave.Theme = OghThemeNumCovert2MyTheme();   // used LED_Wave

		if (OGH_09_0B_DirectConfig == OGH_09_0B_Direct_Left)    // check OGH direction config
		{
			LED_Wave.Direct = _WAVE_to_Left;    // wave from right to left
		}
		else
		{
			LED_Wave.Direct = _WAVE_to_Right;    // wave from left to right
		}

		LED_Run_Mode = _Def_Mode3_Wave;                 // mode 2
		break;

	case OGH_09_0B_RainDrop:                // 7
		LED_Zoom.Speed = OGH_09_0B_SpeedConfig;         // co-use LED_Zoom, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
		LED_Wave.Theme = OghThemeNumCovert2MyTheme();   // co-use LED_Wave variable
		LED_Run_Mode = _Def_Mode_Raining;               // mode 19
		break;

	case OGH_09_0B_Audio:                   // 8
		LED_Breath.Theme = Custom_Theme;                // co-use LED_Breath variable
		LED_Run_Mode = _Def_Mode_Audio;                 // mode 15
		break;

	case OGH_09_0B_Confetti:                // 9                   // only speed
		LED_Zoom.Speed = OGH_09_0B_SpeedConfig;             // co-use LED_Zoom, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
		LED_Run_Mode = _Def_Mode_Confetti;                  // mode 14
		break;

	case OGH_09_0B_SunShine:                // 10                   // non-open the color give user define
		LED_Zoom.Speed = OGH_09_0B_SpeedConfig;             // co-use LED_Zoom, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
		LED_Run_Mode = _Def_Mode_Sun;                       // mode 12
		break;

	case OGH_09_0B_Swipe:                   // 11
		LED_Shift.Speed = OGH_09_0B_SpeedConfig;        // get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast
		LED_Shift.Theme = Custom_Theme;                 // co-use LED_Wave variable

		if (OGH_09_0B_DirectConfig == OGH_09_0B_Direct_Left)    // check OGH direction config
		{
			LED_Shift.Direct = _Shift_To_Left;    // swipe from right to left
		}
		else
		{
			LED_Shift.Direct = _Shift_To_Right;    // swipe from left to right
		}

		LED_Run_Mode = _Def_Mode4_Swipe;                // mode 4
		break;
	}

	Previous_LED_Run_Mode = LED_Run_Mode;  // Save the previous light bar status.
#if perkey_sync

	if (IS_MASK_CLEAR(GamingCtrlFlag0, Keyboard_Backlight_ON))
	{
		Perkey_KbLight(0x01);                               // to inform perkey the OGH change lightbar behavior , need turn on KBD LED.
	}

#endif
}

/**
 * @brief Processes 4-zone color configuration from OGH (Omen Gaming Hub) WMI command data.
 *
 * This function extracts RGB color values for 4 keyboard zones from the gaming data buffer,
 * converts them to IEC color format, and sets the LED mode to static if not already set.
 *
 * The function performs the following operations:
 * 1. Iterates through 4 zones (0-3) to extract RGB color values
 * 2. Reads color data starting from byte 25 (0x19) in the gaming data buffer
 * 3. Each zone's color consists of 3 consecutive bytes (R, G, B)
 * 4. Converts OGH color format to IEC color format
 * 5. Sets LED mode to static (Mode 6) if not already in static mode
 *
 * @note Color data is expected to be in the GamingDataBuffer starting at offset 0x19
 * @note Each color zone requires 3 bytes (RGB) in the buffer
 * @note The function uses global variables: GamingDataBuffer, WmiLightZone, LED_Mode_Flag, LED_Run_Mode
 *
 * @note OGH command
 * Blue region(Right): 		color # 8 	(byte 25 ~ 27) (Zone 1)
 * Purple region(Middle): 	color # 9 	(byte 28 ~ 30) (Zone 2)
 * Orange region(Left): 	color # 10 	(byte 31 ~ 33) (Zone 3)
 * Yellow region (WASD): 	color # 11 	(byte 34 ~ 36) (Zone 4)
 *
 */
void ProcessOGH_4ZoneColor(void)
{
	for (ITempB01=0; ITempB01<4; ITempB01++)            // custom color count number(0~3)
	{
		ITempB02 = ITempB01 * 3 + 0x19;                 // OGH color set begin byte 25, 1 color have 3 value(RGB)
		WmiLightZone[ITempB01].bRed = GamingDataBuffer[ITempB02+_R];             // value for red
		WmiLightZone[ITempB01].bGreen = GamingDataBuffer[ITempB02+_G];           // value for green
		WmiLightZone[ITempB01].bBlue = GamingDataBuffer[ITempB02+_B];            // value for blue
	}

	// coverter to the OGH defined 18 color
	//OGH_to_IEC_Color_conversion(KBD_IS_4Zone);          // 4Zone KBD device
	OGH_to_IEC_Color_conversion(0);          // 4Zone KBD device

	// set static mode
	if (LED_Mode_Flag != _Def_Mode6_Static)         // has been at static?, if no, set static mode
	{
		LED_Run_Mode = _Def_Mode6_Static;    // mode 6
	}
}

/**
 * @brief Retrieves RGB color values for 4 LED zones and stores them in the gaming data buffer.
 *
 * This function iterates through 4 LED zones and extracts their RGB color values from the
 * SMB_LedD_WrDATA array based on the LED_Array_Table mapping. The color values are then
 * stored in the GamingDataBuffer starting at byte 25 (0x19).
 *
 * @note Each zone's color data consists of 3 bytes (Red, Green, Blue).
 * @note The starting position in GamingDataBuffer is 0x19 (byte 25).
 * @note Uses global variables: ITempB01, ITempB02, GamingDataBuffer, SMB_LedD_WrDATA,
 *       LED_Array_Table, and LedIcType.
 *
 * @note OGH command
 * Blue region(Right): 		color # 8 	(byte 25 ~ 27) (Zone 1)
 * Purple region(Middle): 	color # 9 	(byte 28 ~ 30) (Zone 2)
 * Orange region(Left): 	color # 10 	(byte 31 ~ 33) (Zone 3)
 * Yellow region (WASD): 	color # 11 	(byte 34 ~ 36) (Zone 4)
 *
 * @pre LED_Array_Table must be properly initialized with LED zone mappings.
 * @pre SMB_LedD_WrDATA must contain valid RGB color data.
 * @pre LedIcType must be set to the correct LED IC type index.
 *
 * @post GamingDataBuffer bytes [0x19 to 0x24] are populated with RGB values for 4 zones.
 */
void Get_4ZoneColorRGB(void)
{
	for (ITempB01=0; ITempB01<4; ITempB01++)
	{
		ITempB02 = ITempB01 * 3 + 0x19;                 // OGH color set begin byte 25, 1 color have 3 value(RGB)
		GamingDataBuffer[ITempB02+_R] = SMB_LedD_WrDATA[LED_Array_Table[ITempB01+LedIcType][0]];    //R
		GamingDataBuffer[ITempB02+_G] = SMB_LedD_WrDATA[LED_Array_Table[ITempB01+LedIcType][1]];    //G
		GamingDataBuffer[ITempB02+_B] = SMB_LedD_WrDATA[LED_Array_Table[ITempB01+LedIcType][2]];    //B
	}
}

#endif