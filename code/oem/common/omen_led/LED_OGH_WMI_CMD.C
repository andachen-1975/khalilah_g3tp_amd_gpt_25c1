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

/*
 * Local Parameter Process Definition
 */
#define DEBUG_LED_OGH_WMI			TRUE//FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_LED_OGH_WMI)
	#define LedOGHWMI_RamDebug(x)	RamDebug(x)
#else
	#define LedOGHWMI_RamDebug(x)	{}
#endif


#if (HP_4ZONE_ANIMATION_26C1)
/**
 * @brief Converts OGH theme configuration to internal theme representation.
 *
 * This function maps the global OGH_ThemeConfig value to the corresponding
 * internal theme identifier used by the system.
 *
 * @return BYTE Internal theme identifier:
 *         - Theme_Starry (5) if OGH_Theme_Galaxy is selected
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
	case OGH_Theme_Galaxy:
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
void OGH_RGB_Conversion(void)
{
	std_memcpy(&LedZone[0].bRed, &WmiLightZone[0].bRed, 4*3);

	for (ITempB05 = 0; ITempB05 < 4; ITempB05++)		/* For zone 1 to zone 4 */
	{
		for (ITempB06 = 0; ITempB06 < 18; ITempB06++)	/* For OGH static 18 color */
		{
			if ((WmiLightZone[ITempB05].bRed == Static_18_Color[ITempB06].OGH.bRed)
					&& (WmiLightZone[ITempB05].bGreen == Static_18_Color[ITempB06].OGH.bGreen)
					&& (WmiLightZone[ITempB05].bBlue == Static_18_Color[ITempB06].OGH.bBlue)
			   )	/* Check OGH static color is standard 18 color or not */
			{
				LedZone[ITempB05].bRed = Static_18_Color[ITempB06].PATCH.bRed;
				LedZone[ITempB05].bGreen = Static_18_Color[ITempB06].PATCH.bGreen;
				LedZone[ITempB05].bBlue = Static_18_Color[ITempB06].PATCH.bBlue;
				break;
			}
		}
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

	LedZone[0].bRed = u8HPGamingDataBuf[5];
	LedZone[0].bGreen = u8HPGamingDataBuf[6];
	LedZone[0].bBlue = u8HPGamingDataBuf[7];
	LedZone[1].bRed = u8HPGamingDataBuf[8];
	LedZone[1].bGreen = u8HPGamingDataBuf[9];
	LedZone[1].bBlue = u8HPGamingDataBuf[10];
	LedZone[2].bRed = u8HPGamingDataBuf[11];
	LedZone[2].bGreen = u8HPGamingDataBuf[12];
	LedZone[2].bBlue = u8HPGamingDataBuf[13];
	LedZone[3].bRed = u8HPGamingDataBuf[14];
	LedZone[3].bGreen = u8HPGamingDataBuf[15];
	LedZone[3].bBlue = u8HPGamingDataBuf[16];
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
 */
BYTE IsOGH_BehaviorChange(void)
{
	if ((u8HPGamingDataBuf[0] == EffectModet09_0B)					/* Check lightbar or 4 zone */
			&& (u8HPGamingDataBuf[1] == EffectModeSelect09_0B)		/* Check animation mode change? */
			&& (u8HPGamingDataBuf[2] == EffectConfig09_0B)			/* Check effect speed/directino/theme change? */
			&& (u8HPGamingDataBuf[6] == CustomColorCount09_0B)		/* Check color count change? */
	   )
	{
		/* all mode / speed / direction / theme are the same to check color */
		if (EffectModeSelect09_0B == OGH_09_0B_Audio)		/* Audio pulse mode? */
		{
			AudioTreble09_0B = u8HPGamingDataBuf[4];		/* Get OGH treble intensity(0-100%) */
			AudioBase09_0B   = u8HPGamingDataBuf[5];		/* Get OGH bass intensity(0-100%) */

			if ((u8HPGamingDataBuf[4] != AudioTreble09_0B) || (u8HPGamingDataBuf[5] != AudioBase09_0B))
			{
				return TRUE;								/* Lighting effects changed */
			}
		}

		/* check color change? */
		for (ITempB01 = 0; ITempB01 < CustomColorCount09_0B; ITempB01++)		/* Compare the custom color change? */
		{
			ITempB02 = ITempB01 * 3 + 7;					/* OGH color set begin byte 7, 1 color have 3 value(RGB) */

			if ((u8HPGamingDataBuf[ITempB02+_R] !=  WmiLightZone[ITempB01].bRed)
					|| (u8HPGamingDataBuf[ITempB02+_G] !=  WmiLightZone[ITempB01].bGreen)
					|| (u8HPGamingDataBuf[ITempB02+_B] !=  WmiLightZone[ITempB01].bBlue)
			   )
			{
				return TRUE;								/* Lighting effects changed */
			}
		}

		/* all parameter are the same, to check brighness */
		if (u8HPGamingDataBuf[3] != u8Wmi_Brightness)		/* check brightness change ? */
		{
			/* only brightness change */
			return TRUE;									/* Lighting effects changed */
		}

		return FALSE;										/* Lighting effects has not changed */
	}

	return TRUE;											/* Lighting effects changed */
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
	for (ITempB01 = 0; ITempB01 < 4; ITempB01++)		/* Custom color count number(0~3) */
	{
		ITempB02 = ITempB01 * 3 + 7;					/* OGH color set begin byte 7, 1 color have 3 value(RGB) */

		if (ITempB01 < CustomColorCount09_0B)			/* Check OGH color count set */
		{
			WmiLightZone[ITempB01].bRed   = u8HPGamingDataBuf[ITempB02+_R];			/* Red		*/
			WmiLightZone[ITempB01].bGreen = u8HPGamingDataBuf[ITempB02+_G];			/* Green	*/
			WmiLightZone[ITempB01].bBlue  = u8HPGamingDataBuf[ITempB02+_B];			/* Blue		*/
		}
		else
		{
			WmiLightZone[ITempB01].bRed   = 0;			/* Clear value for Red		*/
			WmiLightZone[ITempB01].bGreen = 0;			/* Clear value for Green	*/
			WmiLightZone[ITempB01].bBlue  = 0;			/* Clear value for Blue		*/
		}
	}
}




const sLED_Template OGH_Led_Static_default_setting =
{
	/*
		AnimationCfg,Brightness,ColorCount
	*/
	0x00,0x64,0x04,
	{
		/*Color RGB*/
		{0xFA,0xAC,0x0F},
		{0xF9,0x35,0x0F},
		{0x71,0x0F,0xFA},
		{0x0F,0x84,0xFA},
	}
};

const sLED_Template OGH_Led_Static_default_ColorCycling =
{
	/*
		AnimationCfg,Brightness,ColorCount
	*/
	0x29,0x64,0x00,
};

const sLED_Template OGH_Led_Static_default_StarLight =
{
	/*
		AnimationCfg,Brightness,ColorCount
	*/
	0x49,0x64,0x00,
};

const sLED_Template OGH_Led_Static_default_Breathing =
{
	/*
		AnimationCfg,Brightness,ColorCount
	*/
	0x29,0x64,0x00,
};

const sLED_Template OGH_Led_Static_default_Wave =
{
	/*
		AnimationCfg,Brightness,ColorCount
	*/
	0x19,0x64,0x00,
};

const sLED_Template OGH_Led_Static_default_RainDrop =
{
	/*
		AnimationCfg,Brightness,ColorCount
	*/
	0x49,0x64,0x00,
};

const sLED_Template OGH_Led_Static_default_AudioPulse =
{
	/*
		AnimationCfg,Brightness,ColorCount
	*/
	0x55,0x64,0x02,
	/*Color RGB*/
	{
		{0x0F,0x36,0xFA},
		{0xFA,0x0F,0xE7},
	}
};

const sLED_Template OGH_Led_Static_default_Confetti =
{
	/*
		AnimationCfg,Brightness,ColorCount
	*/
	0x19,0x64,0x00,
};
const sLED_Template OGH_Led_Static_default_SunShine =
{
	/*
		AnimationCfg,Brightness,ColorCount
	*/
	0x19,0x64,0x00,
};

const sLED_Template OGH_Led_Static_default_Swipe =
{
	/*
		AnimationCfg,Brightness,ColorCount
	*/
	0x59,0x64,0x02,
	/*Color RGB*/
	{
		{0xFF,0x00,0x00},
		{0x00,0x00,0xFF},
	}
};

void OGH_LedSetting_LoadDefault()
{
	memcpy((unsigned char*)&LED_OGH_BK_Static     	,(unsigned char*)&OGH_Led_Static_default_setting, (OGH_Led_Static_default_setting.ColorCount*3+3));
	memcpy((unsigned char*)&LED_OGH_BK_ColorCycling	,(unsigned char*)&OGH_Led_Static_default_ColorCycling, (OGH_Led_Static_default_ColorCycling.ColorCount*3+3));
	memcpy((unsigned char*)&LED_OGH_BK_Starlight	,(unsigned char*)&OGH_Led_Static_default_StarLight, (OGH_Led_Static_default_StarLight.ColorCount*3+3));
	memcpy((unsigned char*)&LED_OGH_BK_Breathing	,(unsigned char*)&OGH_Led_Static_default_Breathing, (OGH_Led_Static_default_Breathing.ColorCount*3+3));
	memcpy((unsigned char*)&LED_OGH_BK_Wave			,(unsigned char*)&OGH_Led_Static_default_Wave, (OGH_Led_Static_default_Wave.ColorCount*3+3));
	memcpy((unsigned char*)&LED_OGH_BK_RainDrop		,(unsigned char*)&OGH_Led_Static_default_RainDrop, (OGH_Led_Static_default_RainDrop.ColorCount*3+3));
	memcpy((unsigned char*)&LED_OGH_BK_Swipe		,(unsigned char*)&OGH_Led_Static_default_Swipe, (OGH_Led_Static_default_Swipe.ColorCount*3+3));
	memcpy((unsigned char*)&LED_OGH_BK_Confetti		,(unsigned char*)&OGH_Led_Static_default_Confetti, (OGH_Led_Static_default_Confetti.ColorCount*3+3));
	memcpy((unsigned char*)&LED_OGH_BK_SunShine		,(unsigned char*)&OGH_Led_Static_default_SunShine, (OGH_Led_Static_default_SunShine.ColorCount*3+3));
	memcpy((unsigned char*)&LED_OGH_BK_AudioPulse	,(unsigned char*)&OGH_Led_Static_default_AudioPulse, (OGH_Led_Static_default_AudioPulse.ColorCount*3+3));
}


void OGH_LedSetting_Backup(void *src)
{
#define COLOR_ZONE_MAX	4
	UINT8 i, j;
	sLED_Template *temp = src;
	temp->AnimationCfg = EffectConfig09_0B;
	temp->Brightness = u8HPGamingDataBuf[3];
	temp->ColorCount = CustomColorCount09_0B;

	switch (EffectModeSelect09_0B)
	{
	default:
	case OGH_09_0B_Confetti:
	case OGH_09_0B_SunShine:
		break;

	case OGH_09_0B_Static:
	case OGH_09_0B_SyncPerkey:
	case OGH_09_0B_ColorCycling:
	case OGH_09_0B_StarLight:
	case OGH_09_0B_Breathing:
	case OGH_09_0B_Wave:
	case OGH_09_0B_RainDrop:
	case OGH_09_0B_Audio:
	case OGH_09_0B_Swipe:
	case OGH_09_0B_DiagWave:
		for (i = 0; i < COLOR_ZONE_MAX; i++)
		{
			j = i * 3 + 7;						/* OGH color set begin byte 7, 1 color have 3 value(RGB) */

			if (i < CustomColorCount09_0B)
			{
				temp->Color[i].bRed   =  u8HPGamingDataBuf[j+_R]; 		/* Red		*/
				temp->Color[i].bGreen =  u8HPGamingDataBuf[j+_G]; 		/* Green	*/
				temp->Color[i].bBlue  =  u8HPGamingDataBuf[j+_B]; 		/* Blue 	*/
			}
			else
			{
				temp->Color[i].bBlue  = 0;			/* Clear value for Red		*/
				temp->Color[i].bGreen = 0;			/* Clear value for Green	*/
				temp->Color[i].bRed   = 0;			/* Clear value for Blue 	*/
			}
		}

		break;
	}
}

void OGH_LedSetting_Recovery(sLED_Template * SettingSrc, UINT8 EffectMode)
{
	UINT8 copy_rgb = 1;
	EffectConfig09_0B = SettingSrc->AnimationCfg;		/* Restore animation configuration */
	AnimationConfig = EffectConfig09_0B;				/* for upward compatibility */
	CustomColorCount09_0B = SettingSrc->ColorCount;		/* Restore OGH costom color count */

	switch (EffectMode)						/* Judge the animation set by OGH */
	{
	case OGH_09_0B_Static:								/* 0 */
		break;

	case OGH_09_0B_SyncPerkey:
		break;

	default:											/* If not support mode to switch as ColorCycling mode */
	case OGH_09_0B_ColorCycling:						/* 2 */
		LED_Wave.Speed = OGH_09_0B_SpeedConfig;			/* used LED_Wave, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast */
		LED_Wave.Theme = OghThemeNumCovert2MyTheme();	/* color cycle, share with LED_Wave variable */
		break;

	case OGH_09_0B_StarLight:							/* 3 */
		LED_Zoom.Speed = OGH_09_0B_SpeedConfig;			/* used LED_Zoom, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast */
		LED_Wave.Theme = OghThemeNumCovert2MyTheme();	/* used LED_Wave */
		break;

	case OGH_09_0B_Breathing:							/* 4 */
		LED_Breath.Speed = OGH_09_0B_SpeedConfig;		/* get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast */
		LED_Breath.Theme = OghThemeNumCovert2MyTheme();	/* used LED_Wave */
		break;

	case OGH_09_0B_Wave:								/* 6 */
		LED_Wave.Speed = OGH_09_0B_SpeedConfig;			/* get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast */
		LED_Wave.Theme = OghThemeNumCovert2MyTheme();	/* used LED_Wave */

		if (OGH_09_0B_DirectConfig == OGH_09_0B_Direct_Left)	/* check OGH direction config */
		{
			LED_Wave.Direct = _WAVE_to_Left;			/* wave from right to left */
		}
		else
		{
			LED_Wave.Direct = _WAVE_to_Right;			/* wave from left to right */
		}

		break;

	case OGH_09_0B_RainDrop:							/* 7 */
		LED_Zoom.Speed = OGH_09_0B_SpeedConfig;			/* co-use LED_Zoom, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast */
		LED_Wave.Theme = OghThemeNumCovert2MyTheme();	/* co-use LED_Wave variable */
		break;

	case OGH_09_0B_Audio:								/* 8 */
		LED_Breath.Theme = Custom_Theme;				/* co-use LED_Breath variable */
		break;

	case OGH_09_0B_Confetti:							/* 9 */
		LED_Zoom.Speed = OGH_09_0B_SpeedConfig;			/* co-use LED_Zoom, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast */
		copy_rgb = 0;
		break;

	case OGH_09_0B_SunShine:							/* 10 */
		LED_Zoom.Speed = OGH_09_0B_SpeedConfig;			/* co-use LED_Zoom, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast */
		copy_rgb = 0;
		break;

	case OGH_09_0B_Swipe:								/* 11 */
		LED_Shift.Speed = OGH_09_0B_SpeedConfig;		/* get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast */
		LED_Shift.Theme = Custom_Theme;					/* co-use LED_Wave variable */

		if (OGH_09_0B_DirectConfig == OGH_09_0B_Direct_Left)	/* Check OGH direction config */
		{
			LED_Shift.Direct = _Shift_To_Left;			/* Swipe from right to left */
		}
		else
		{
			LED_Shift.Direct = _Shift_To_Right;			/* Swipe from left to right */
		}

		break;

	case OGH_09_0B_DiagWave:							/* 0xFF Diagnostic Wave Mode */
		LED_Shift.Speed = OGH_09_0B_SpeedConfig;		/* get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast */
		LED_Shift.Theme = Custom_Theme;					/* co-use LED_Wave variable */

		if (OGH_09_0B_DirectConfig == OGH_09_0B_Shift_FadeIn)	/* Check OGH direction config */
		{
			LED_Shift.Direct = _Shift_FadeIn;			/* Swipe from out to in */
		}
		else if (OGH_09_0B_DirectConfig == OGH_09_0B_Direct_Left)
		{
			LED_Shift.Direct = _Shift_To_Left;			/* Swipe from right to left */
		}
		else if (OGH_09_0B_DirectConfig == OGH_09_0B_Direct_Right)
		{
			LED_Shift.Direct = _Shift_To_Right;			/* Swipe from left to right */
		}
		else
		{
			LED_Shift.Direct = _Shift_FadeOut;			/* Swipe from in to out */
		}

		break;
	}

	if (copy_rgb)
	{
		memcpy(&WmiLightZone[0].bRed, &SettingSrc->Color[0].bRed, 4*3);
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
	switch (EffectModeSelect09_0B)			/* Judge the animation set by OGH */
	{
	case OGH_09_0B_Static:								/* 0 */
#ifdef HP_OGH_STATIC_ONOFF_WA
		if (KeyboardBrightness != 0x40)
#endif
		{
			OGH_LedSetting_Backup((void*)&LED_OGH_BK_Static);
		}

		OGH_RGB_Conversion();
		LED_Run_Mode = _Def_Mode6_Static;				/* mode 6 */
		break;

	case OGH_09_0B_SyncPerkey:							/* 1 */
		LED_Run_Mode = _Def_Mode13_Sync;				/* Sync mode (ignore Byte 0, 2~12) */
		break;

	default:											/* If not support mode to switch as ColorCycling mode */
	case OGH_09_0B_ColorCycling:						/* 2 */
		LED_Wave.Speed = OGH_09_0B_SpeedConfig;			/* used LED_Wave, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast */
		LED_Wave.Theme = OghThemeNumCovert2MyTheme();	/* color cycle, share with LED_Wave variable */
		OGH_LedSetting_Backup((void*)&LED_OGH_BK_ColorCycling);
		LED_Run_Mode = _Def_Mode2_ColorCycle;			/* mode 2 */
		break;

	case OGH_09_0B_StarLight:							/* 3 */
		LED_Zoom.Speed = OGH_09_0B_SpeedConfig;			/* used LED_Zoom, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast */
		LED_Wave.Theme = OghThemeNumCovert2MyTheme();	/* used LED_Wave */
		OGH_LedSetting_Backup((void*)&LED_OGH_BK_Starlight);
		LED_Run_Mode = _Def_Mode7_Star;					/* mode 7 */
		break;

	case OGH_09_0B_Breathing:							/* 4 */
		LED_Breath.Speed = OGH_09_0B_SpeedConfig;		/* get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast */
		LED_Breath.Theme = OghThemeNumCovert2MyTheme();	/* used LED_Wave */
		OGH_LedSetting_Backup((void*)&LED_OGH_BK_Breathing);
		LED_Run_Mode = _Def_Mode1_Breathing;			/* mode 1 */
		break;

	case OGH_09_0B_Wave:								/* 6 */
		LED_Wave.Speed = OGH_09_0B_SpeedConfig;			/* get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast */
		LED_Wave.Theme = OghThemeNumCovert2MyTheme();	/* used LED_Wave */
		OGH_LedSetting_Backup((void*)&LED_OGH_BK_Wave);

		if (OGH_09_0B_DirectConfig == OGH_09_0B_Direct_Left)	/* check OGH direction config */
		{
			LED_Wave.Direct = _WAVE_to_Left;			/* wave from right to left */
		}
		else
		{
			LED_Wave.Direct = _WAVE_to_Right;			/* wave from left to right */
		}

		LED_Run_Mode = _Def_Mode3_Wave;					/* mode 3 */
		break;

	case OGH_09_0B_RainDrop:							/* 7 */
		LED_Zoom.Speed = OGH_09_0B_SpeedConfig;			/* co-use LED_Zoom, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast */
		LED_Wave.Theme = OghThemeNumCovert2MyTheme();	/* co-use LED_Wave variable */
		OGH_LedSetting_Backup((void*)&LED_OGH_BK_RainDrop);
		LED_Run_Mode = _Def_Mode_Raining;				/* mode 19 */
		break;

	case OGH_09_0B_Audio:								/* 8 */
		if (Previous_LED_Run_Mode != _Def_Mode_Audio)
		{
			SET_MASK(u8KBA_MISC, Audio_Preview_Enable);		/* Audio Preview Enable */
			CLEAR_MASK(u8KBA_MISC, Audio_Preview_Inprogress);
		}

		LED_Breath.Theme = Custom_Theme;				/* co-use LED_Breath variable */
		LED_Run_Mode = _Def_Mode_Audio;					/* mode 15 */
		OGH_LedSetting_Backup((void*)&LED_OGH_BK_AudioPulse);
		break;

	case OGH_09_0B_Confetti:							/* 9 */
		LED_Zoom.Speed = OGH_09_0B_SpeedConfig;			/* co-use LED_Zoom, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast */
		LED_Run_Mode = _Def_Mode_Confetti;				/* mode 14 */
		OGH_LedSetting_Backup((void*)&LED_OGH_BK_Confetti);
		break;

	case OGH_09_0B_SunShine:							/* 10 */
		LED_Zoom.Speed = OGH_09_0B_SpeedConfig;			/* co-use LED_Zoom, get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast */
		LED_Run_Mode = _Def_Mode_Sun;					/* mode 12 */
		OGH_LedSetting_Backup((void*)&LED_OGH_BK_SunShine);
		break;

	case OGH_09_0B_Swipe:								/* 11 */
		LED_Shift.Speed = OGH_09_0B_SpeedConfig;		/* get AnimationConfig bit 0,1, 0: slow, 1: medium, 2: fast */
		LED_Shift.Theme = Custom_Theme;					/* co-use LED_Wave variable */
		OGH_LedSetting_Backup((void*)&LED_OGH_BK_Swipe);

		if (OGH_09_0B_DirectConfig == OGH_09_0B_Direct_Left)	/* Check OGH direction config */
		{
			LED_Shift.Direct = _Shift_To_Left;			/* Swipe from right to left */
		}
		else
		{
			LED_Shift.Direct = _Shift_To_Right;			/* Swipe from left to right */
		}

		LED_Run_Mode = _Def_Mode4_Swipe;				/* mode 4 */
		break;

	case OGH_09_0B_DiagWave:							/* 0x20 */
		LED_Shift.Speed = OGH_09_0B_SpeedConfig;				/* Fix middle speed to HP F2 Diag */
		LED_Shift.Theme = Custom_Theme;					/* Fix custom theme to HP F2 Diag */
		OGH_LedSetting_Backup((void*)&LED_OGH_BK_Swipe);

		if (OGH_09_0B_DirectConfig == OGH_09_0B_Shift_FadeIn)	/* Check OGH direction config */
		{
			LED_Shift.Direct = _Shift_FadeIn;			/* Swipe from out to in */
		}
		else if (OGH_09_0B_DirectConfig == OGH_09_0B_Direct_Left)
		{
			LED_Shift.Direct = _Shift_To_Left;			/* Swipe from right to left */
		}
		else if (OGH_09_0B_DirectConfig == OGH_09_0B_Direct_Right)
		{
			LED_Shift.Direct = _Shift_To_Right;			/* Swipe from left to right */
		}
		else
		{
			LED_Shift.Direct = _Shift_FadeOut;			/* Swipe from in to out */
		}

		LED_Run_Mode = _Def_Mode_Diag_Wave;				/* mode 3 */
		break;
	}

	Previous_LED_Run_Mode = LED_Run_Mode;				/* Save the previous animation status */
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
		WmiLightZone[ITempB01].bRed = u8HPGamingDataBuf[ITempB02+_R];             // value for red
		WmiLightZone[ITempB01].bGreen = u8HPGamingDataBuf[ITempB02+_G];           // value for green
		WmiLightZone[ITempB01].bBlue = u8HPGamingDataBuf[ITempB02+_B];            // value for blue
	}

	// coverter to the OGH defined 18 color
	OGH_RGB_Conversion();          // 4Zone KBD device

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
		u8HPGamingDataBuf[ITempB02+_R] = SMB_LedD_WrDATA[LED_Array_Table[ITempB01+LedIcType][0]];    //R
		u8HPGamingDataBuf[ITempB02+_G] = SMB_LedD_WrDATA[LED_Array_Table[ITempB01+LedIcType][1]];    //G
		u8HPGamingDataBuf[ITempB02+_B] = SMB_LedD_WrDATA[LED_Array_Table[ITempB01+LedIcType][2]];    //B
	}
}

#ifdef HP_OGH_STATIC_ONOFF_WA
void Static_BL_ON_OFF_WA(void)
{
	UINT8 i, u8ResetDefault;
	sLED_Template *temp = &LED_OGH_BK_Static;

	if (LED_Mode_Flag == _Def_Mode6_Static)
	{
		if (KeyboardBrightness != 0x40)
		{
			for (i = 0; i < 4; i++)
			{
				if ((temp->Color[i].bRed == 0) && (temp->Color[i].bGreen == 0) && (temp->Color[i].bBlue == 0))
				{
					u8ResetDefault = TRUE;
				}
				else
				{
					u8ResetDefault = FALSE;
					break;
				}
			}

			if (u8ResetDefault == TRUE)
			{
				memcpy((unsigned char*)&LED_OGH_BK_Static		,(unsigned char*)&OGH_Led_Static_default_setting, (OGH_Led_Static_default_setting.ColorCount*3+3));
				RamDebug(0x56);
			}

			LED_Run_Mode = _Def_Mode6_Static;
			RamDebug(0x55);
		}
	}
}
#endif

enum OMENCENTER_CMD
{
	ENUM_OGH_GET_PLATFORM_INFO = 0x01,
	ENUM_OGH_GET_KB_BRIGHTNESS_LEVEL = 0x04,
	ENUM_OGH_SET_KB_BRIGHTNESS_LEVEL = 0x05,
	ENUM_OGH_GET_LED_ANIMATION = 0x06,
	ENUM_OGH_SET_LED_ANIMATION = 0x07,
	ENUM_OGH_GET_LED_ANIMATION_HYPERX = 0x08,
	ENUM_OGH_SET_LED_ANIMATION_HYPERX = 0x09,
	ENUM_OGH_SET_LED_HYPERX  = 0x0a,
	ENUM_OGH_SET_LIGHTBAR_ANIMATION  = 0x0b,
	ENUM_OGH_GET_4ZONE_ANIMATION_MODE = 0x0c,
};

void Gaming20009hCMD(void)
{
	switch (u8HPGamingWMI_Type)
	{
	case ENUM_OGH_SET_LIGHTBAR_ANIMATION:
		if (u8SKU_ID == FourZone_RGB)
		{
			if (IsOGH_BehaviorChange() == FALSE)
			{
				u8HPGamingWMI_Flag = 2;
				break;			/* this time same as last animation behavior , to skip this time, return. */
			}

			// Set Lighting bar Animation (command 0Bh)
			// Byte 0 = (0: lightbar ; 1: 4 zone)
			// Byte 1 = Mode (Static, Sync, Color cycling, etc.)
			//			0: Static (ignore Byte 2, 4, 5)
			//			(Note: Custom color setting refer Byte 6 �V 18)
			//			1: Sync (ignore Byte 0, 2~12)
			//			2: Color Cycling (Refer to OGH lighting Spec)
			//			3: Starlight
			//			4: Breathing
			//			6: Wave
			//			7: Raindrop
			//			8: Audio Pulse
			//			(Note: Animation Theme Custom, Color count =2,
			//			Treble: Byte 7-9
			//			Bass: Byte 10-12)
			//			9: Confetti
			//			10: Sun
			//			11: Swipe
			// Byte 2 = Animation Configuration
			//			Bit 0-1: Animation Speed
			//			00: Slow
			//			01: Medium
			//			10: Fast
			//          Bit 2-3: Animation Direction
			//			01: Left
			//			10: Right
			//          Bit 4-7: Animation Theme
			//			1: Galaxy
			//			2: Vocano
			//			3: Jungle
			//			4: Ocean
			//			5: Custom
			//			(Note: Custom color setting refer Byte 6 - 18)
			// Byte 3 = Brightness (value from 0 to 100)
			// Byte 4 = Treble Intensity (value from 0 to 100) (For Audio Pulse mode only)
			// Byte 5 = Bass Intensity (value from 0 to 100) (For Audio Pulse mode only)
			// Byte 6 = Color count // 1-4 (For Static and Animation Theme Custom)
			// Byte 7~9 = R/G/B (0-255) for color #0(Zone1)
			// Byte 10~12 = R/G/B (0-255) for color #1(Zone2)
			// Byte 13~15 = R/G/B (0-255) for color #2(Zone3)
			// Byte 16~18 = R/G/B (0-255) for color #3(Zone4)
			EffectModet09_0B = u8HPGamingDataBuf[0];				/* Byte 0 = (0: lightbar ; 1: 4 zone) */

			if (EffectModet09_0B == OGH_09_0B_Effect_4Zone)
			{
				KeyboardBrightness = u8HPGamingDataBuf[3];			/* Byte 3 = Brightness (value from 0 to 100) */

				if ((u8HPGamingDataBuf[1] == OGH_09_0B_Static)
						&& (KeyboardBrightness == 0x00)				/* For OGH lighting OFF */
				   )
				{
					/* OGH set keyboard backlight to OFF, only set backlight step to OFF, keep orignal effect mode */
					u8KBLed_Status = KBBL_OFF;
					u8KBLed_Status_Last = KBBL_OFF;
					Set_Wmi_Brightness(0);
				}
				else
				{
					u8KBA_WMI_Timeout_Cnt = 0;
					EffectModeSelect09_0B = u8HPGamingDataBuf[1];		/* Byte 1 = Mode (Static, Sync, Color cycling, etc.) */
					EffectConfig09_0B = u8HPGamingDataBuf[2];			/* Byte 2 = Animation Configuration */
					AudioTreble09_0B = u8HPGamingDataBuf[4];			/* Byte 4 = Treble Intensity (value from 0 to 100) (For Audio Pulse mode only) */
					AudioBase09_0B = u8HPGamingDataBuf[5];				/* Byte 5 = Bass Intensity (value from 0 to 100) (For Audio Pulse mode only) */
					CustomColorCount09_0B = u8HPGamingDataBuf[6];		/* Byte 6 = Color count // 1-4 (For Static and Animation Theme Custom) */
					AnimationConfig = EffectConfig09_0B;				/* for upward compatibility */
					//u8Wmi_Brightness = KeyboardBrightness;				/* Save KB brightness to orignal ECRAM */
#if 0

					if ((u8KBLed_Status_Last == KBBL_OFF) && (KeyboardBrightness != 0))
					{
						if (KeyboardBrightness == 100)
						{
							u8KBLed_Status = KBBL_FULL;
							u8KBLed_Status_Last = KBBL_FULL;
							Set_Wmi_Brightness(100);
							ECQEvent(Q_KB_BRIGHTNESS_STATUS, SCIMODE_NORMAL);
						}
						else if (KeyboardBrightness == 50)
						{
							u8KBLed_Status = KBBL_HALF;
							u8KBLed_Status_Last = KBBL_HALF;
							Set_Wmi_Brightness(50);
							ECQEvent(Q_KB_BRIGHTNESS_STATUS, SCIMODE_NORMAL);
						}
					}

#else

					if ((u8KBLed_Status_Last == KBBL_OFF) && (KeyboardBrightness != 0))
					{
						u8KBLed_Status = KBBL_FULL;
						u8KBLed_Status_Last = KBBL_FULL;
						Set_Wmi_Brightness(100);
						ECQEvent(Q_KB_BRIGHTNESS_STATUS, SCIMODE_NORMAL);
					}

					SetupOGH_CustomColor(); 							/* Set OGH RGB value to WmiLightZone[] */
					Set_LightBar_Animation_200009_0B(); 				/* Run the animation */
				}
			}
			else if (EffectModet09_0B == OGH_09_0B_Effect_Lightbar)
			{
				;
			}
		}

		u8HPGamingWMI_Flag = 2;
		break;

	case ENUM_OGH_GET_4ZONE_ANIMATION_MODE:

		/*
		 * Get 4 zone animation mode
		 * On Output:
		 * 	Byte 0 -1= Animation mode support
		 * 		1: Static
		 * 		2: Color Cycling
		 * 		3: Starlight
		 * 		4: Breathing
		 * 		6: Wave
		 * 		7: Raindrop
		 * 		8: Audio Pulse
		 * 		9: Confetti
		 * 		10: Sun
		 * 		11: Swipe
		 *
		 *  Byte 2-3 = Reserved
		 * 	Note: when user use hotkey , BIOS must update the current animation mode immediately.
		 */
		if (EffectModeSelect09_0B == OGH_09_0B_Static)
		{
			u8HPGamingDataBuf[1] = 0x01;		/* return 0x01 to meet wmi spec. */
		}
		else
		{
			u8HPGamingDataBuf[0] = EffectModeSelect09_0B;
		}

		u8HPGamingDataBuf[1] = 0x00;
		u8HPGamingDataBuf[2] = 0x00;
		u8HPGamingDataBuf[3] = 0x00;
		u8HPGamingWMI_Flag = 3;
		break;

	default:
		/* Undefined Command Type */
		u8HPGamingWMI_Flag = 0xFE;
		break;
	}
}

/**
 * @brief Handles the HP Diagnostic Wave Test Mode for 4-Zone RGB keyboard lighting.
 *
 * This function checks if the SKU is configured for FourZone RGB and if the BIOS
 * option mode includes the HP diagnostic flag (UEFI F2). If a wave test command
 * is pending (`u8Led4ZoneWaveTestCmd`), it processes the command to either enable
 * or disable the wave test animation.
 *
 * When enabling the test mode (`TestMode_Enable`):
 * - Maps the requested wave direction (`u8Led4ZoneWaveMode`) to specific internal
 *   wave opcodes (e.g., `From_Centre_To_Sides` maps to `_WAVE_to_FadeOut`).
 * - Populates the `u8HPGamingDataBuf` with parameters for the animation effect,
 *   including effect type, speed, brightness, color count, and RGB values.
 * - Triggers an OGH WMI command (`ENUM_OGH_SET_LIGHTBAR_ANIMATION`) to apply the settings.
 *
 * When disabling the test mode (`TestMode_Disable`):
 * - Reverts the lighting effect to a static state.
 * - Triggers the corresponding OGH WMI command.
 *
 * The pending command flag (`u8Led4ZoneWaveTestCmd`) is cleared after processing.
 *
 */
/*void HPDiagWaveTestMode(void)
{
	if ((u8SKU_ID == FourZone_RGB) && IS_MASK_SET(u8BIOS_OPTION_MODE, uefi_F2_HP_diag))
	{
		if (u8Led4ZoneWaveTestCmd)
		{
			if (u8Led4ZoneWaveTestCmd == TestMode_Enable)
			{
				switch (u8Led4ZoneWaveMode)
				{
				case From_Centre_To_Sides:
					u8Led4ZoneWaveMode = _WAVE_to_FadeOut;
					break;

				case From_Sides_To_Centre:
					u8Led4ZoneWaveMode = _WAVE_to_FadeIn;
					break;

				case From_Right_To_Left:
					u8Led4ZoneWaveMode = _WAVE_to_Right;
					break;

				case From_Left_To_Right:
					u8Led4ZoneWaveMode = _WAVE_to_Left;
					break;

				default:
					u8Led4ZoneWaveMode = _WAVE_to_Right;
					break;
				}

				u8HPGamingDataBuf[0] = OGH_09_0B_Effect_4Zone;
				u8HPGamingDataBuf[1] = OGH_09_0B_DiagWave;
				u8HPGamingDataBuf[2] = (u8Led4ZoneWaveMode << 2) | OGH_Speed_Medium;
				u8HPGamingDataBuf[3] = 100;		// Brightness
				u8HPGamingDataBuf[6] = 1;		// Color count
				u8HPGamingDataBuf[7] = u8Led4ZoneTestRed;
				u8HPGamingDataBuf[8] = u8Led4ZoneTestGreen;
				u8HPGamingDataBuf[9] = u8Led4ZoneTestBlue;
				u8HPGamingWMI_Type = ENUM_OGH_SET_LIGHTBAR_ANIMATION;
				u8HPGamingWMI_CMD = 0x00020009;
				u8HPGamingWMI_Flag = 1;
				u8Led4ZoneWaveTestCmd = 0;
			}
			else if (u8Led4ZoneWaveTestCmd == TestMode_Disable)
			{
				LedOGHWMI_RamDebug(0x20);
				LedOGHWMI_RamDebug(0x09);
				LedOGHWMI_RamDebug(u8HPGamingWMI_Type);
				LedOGHWMI_RamDebug(u8HPGamingDataBuf[0]);
				LedOGHWMI_RamDebug(u8HPGamingDataBuf[1]);
				LedOGHWMI_RamDebug(u8HPGamingDataBuf[2]);
				LedOGHWMI_RamDebug(u8HPGamingDataBuf[3]);
				LedOGHWMI_RamDebug(u8HPGamingDataBuf[4]);
				LedOGHWMI_RamDebug(u8HPGamingDataBuf[5]);
				LedOGHWMI_RamDebug(u8HPGamingDataBuf[6]);
				LedOGHWMI_RamDebug(u8HPGamingDataBuf[7]);
				LedOGHWMI_RamDebug(u8HPGamingDataBuf[8]);
				LedOGHWMI_RamDebug(u8HPGamingDataBuf[9]);
				Gaming20009hCMD();
			}
			else
			{
				/* Undefined Command */
				/*u8HPGamingWMI_Flag = 0xFE;
				u8HPGamingDataBuf[0] = OGH_09_0B_Effect_4Zone;
				u8HPGamingDataBuf[1] = OGH_09_0B_Static;
				u8HPGamingDataBuf[2] = ((u8Led4ZoneWaveMode-1) << 2) | OGH_Speed_Medium;
				u8HPGamingWMI_Type = ENUM_OGH_SET_LIGHTBAR_ANIMATION;
				u8HPGamingWMI_CMD = 0x00020009;
				u8HPGamingWMI_Flag = 1;
				u8Led4ZoneWaveTestCmd = 0;
			}
		}
	}
}*/

/**
 * @brief Main gaming loop handler, executed every 10ms.
 *
 * This function handles the communication interface between the BIOS and the Embedded Controller (EC)
 * via WMI regarding gaming features (specifically OMEN LED control). It processes incoming WMI
 * commands when the system is in the S0 (active) state.
 *
 * It checks the synchronization flag `u8HPGamingWMI_Flag` to determine if BIOS has provided data.
 * Depending on the command ID (`u8HPGamingWMI_CMD`), it dispatches execution to specific handler functions.
 *
 * @note The flag `u8HPGamingWMI_Flag` states are:
 *       - 0: None (Idle).
 *       - 1: BIOS has data ready; waiting for EC to receive.
 *       - 2: EC has received data.
 *       - 3: EC has data ready to return to BIOS.
 *       - FE: Error state.
 *
 * Finally, it executes `HPDiagWaveTestMode()` unconditionally if System is S0.
 */
void GamingMain(void)		/* 10ms */
{
	/*
	 * u8HPGamingWMI_Flag :
	 *	0x00 : none
	 *  0x01 : BIOS had ready WMI data and wait EC to receive
	 *  0x02 : EC had receive data
	 *  0x03 : EC had ready data to return
	 *  0xFE : error
	 */
	if (SystemIsS0)
	{
		if (u8HPGamingWMI_Flag == 1)	/* Check BIOS pass command to EC */
		{
			switch (u8HPGamingWMI_CMD)
			{
			case 0x00020008:
				RamDebug(0x20);
				RamDebug(0x08);
				//Gaming20008hCMD();
				break;

			case 0x00020009:
				RamDebug(0x20);
				RamDebug(0x09);
				RamDebug(u8HPGamingWMI_Type);
				Gaming20009hCMD();
				break;

			default:
				/* Undefined Command */
				u8HPGamingWMI_Flag = 0xFE;
				break;
			}
		}

		//HPDiagWaveTestMode();
	}
}

#endif
