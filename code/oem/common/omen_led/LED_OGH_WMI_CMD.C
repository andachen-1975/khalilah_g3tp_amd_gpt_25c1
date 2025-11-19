#include "..\include.h"

#if (HP_OMEN_KB_BL_ANIMATION)

#define IsOGH_Static()      (!(AnimationConfig || /*AnimationMode||*/ AnimationModeSelect))        // when all config is 0 zone for static set.

// =========================================================
// @subroutine - OghThemeNumCovert2MyTheme
// @function - OghThemeNumCovert2MyTheme
// @Upstream - HookAinmationProcess
// @input    -
// @return   -
// @note     - covert the OGH theme number to my define theme number
// =========================================================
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

// =========================================================
// @subroutine - RunOGH_AnimationRequire
// @function - RunOGH_AnimationRequire
// @Upstream - Set_LightBar_Animation -> Gaming20008hCMD
// @input    -
// @return   -
// @note     - process OGH animation command
// =========================================================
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

// =========================================================
// @subroutine - Set_LightBar_Animation
// @function - Set_LightBar_Animation
// @Upstream - Gaming20008hCMD
// @input    -
// @return   -
// @note     - process OGH command
// =========================================================
void Set_LightBar_Animation(void)
{
	if (IS_MASK_SET(AnimationMode, b1_Animation_On))        // animation on
	{
		// if( IS_MASK_SET(AnimationMode, b0_OGH_UI_On) )      // OGH UI on
		{
			// if( !Fg_AnimationOn )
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

// =========================================================
// @subroutine - GetLightZoneColor
// @function - GetLightZoneColor
// @Upstream - Gaming20008hCMD
// @input    -
// @return   -
// @note     - process OGH command 20008H 0x04 cmd OGH get light zone current color
// =========================================================
void GetLightZoneColor(BYTE *ptr)
{
	BYTE bZone = *ptr;
	*ptr++ = SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][0]];            // return zone1 R value
	*ptr++ = SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][1]];            // return zone1 G value
	*ptr   = SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][2]];            // return zone1 B value
}

// =========================================================
// @subroutine - OGH_to_IEC_Color_conversion
// @function - OGH_to_IEC_Color_conversion
// @Upstream - HookAinmationProcess
// @input    -
// @return   -
// @note     - conversion the 18 static color from OGH pattern to IEC pattern
// =========================================================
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

// =========================================================
// @subroutine - HookAinmationProcess
// @function - Hook from comand 20008H sub-0x05 , when all zone color set, then sent to animation mode.
// @Upstream - Gaming20008hCMD
// @input    -
// @return   -
// @note     - process OGH command 20008H 0x05 cmd OGH set light zone new color
// =========================================================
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

// =========================================================
// @subroutine - IsOGH_BehaviorChange
// @function - IsOGH_BehaviorChange
// @Upstream - Set_LightBar_Animation_200009_0B
// @input    -
// @return   -
// @note     - to check effect mode / speed / direction /theme /color whether to change
// =========================================================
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

// =========================================================
// @subroutine - SetupOGH_CustomColor
// @function - SetupOGH_CustomColor
// @Upstream - Set_LightBar_Animation_200009_0B
// @input    -
// @return   -
// @note     - copy OGH color set to EC color set
//             Byte 7 = R (0-255) for color #0
// =========================================================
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

// =========================================================
// @subroutine - Set_LightBar_Animation_200009_0B
// @function - Set_LightBar_Animation_200009_0B
// @Upstream - Gaming20009hCMD command type 0x0B
// @input    -
// @return   -
// @note     - process OGH command
// Some command examples here:
// Static - All Zone - Medium - Left - Galaxy - Brightness 100 - Red: Input(00, 00, 15, 64, 00, 00, 04, FF,00,00,  FF,00,00,  FF,00,00,  FF,00,00, ...)
// Sync : Input(00, 01, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00...)
// Color Cycle - Medium - Left - Galaxy - Brightness 10: Input (00, 02, 15, 0A, 00, 00, 00, 00...)
// Starlight - Medium - Left - Brightness 100  - Custom (Red, Green, Blue, White) : Input (00, 03, 15, 64, 00, 00, 04, FF,00,00, 00,FF,00, 00,00,FF, FF,FF,FF)
// Set Lighting bar Animation
// Byte 0 = (Reserve for Zone )
// Byte 1 = Mode (Static, Sync, Color cycling, etc.)
// Byte 2: Animation Configuration
// Byte 3 = Brightness (value from 0 to 100)
// Byte 4 = Treble Intensity (value from 0 to 100) (For Audio Pulse mode only)
// Byte 5 = Bass Intensity (value from 0 to 100) (For Audio Pulse mode only)
// Byte 6 = Color count // 1-4 (For Static and Animation Theme Custom)
// Byte 7~9 = R/G/B (0-255) for color #0(Zone1)
// Byte 10~12 = R/G/B (0-255) for color #1(Zone2)
// Byte 13~15 = R/G/B (0-255) for color #2(Zone3)
// Byte 16~18 = R/G/B (0-255) for color #3(Zone4)
// =========================================================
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

// =========================================================
// @subroutine - ProcessOGH_4ZoneColor
// @function - ProcessOGH_4ZoneColor
// @Upstream - Gaming20009hCMD command type 0x03
// @input    -
// @return   -
// @note     - process OGH command
// Blue region(Right): color # 8 (byte 25 ~ 27) (Zone 1)
// Purple region(Middle): color # 9 (byte 28 ~ 30) (Zone 2)
// Orange region(Left): color # 10 (byte 31 ~ 33) (Zone 3)
// Yellow region (WASD): color # 11 (byte 34 ~ 36) (Zone 4)
// =========================================================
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

// =========================================================
// @subroutine - Get_4ZoneColorRGB
// @function - Get_4ZoneColorRGB
// @Upstream - Gaming20009hCMD command type 0x02
// @input    -
// @return   -
// @note     - process OGH command
// Blue region(Right): color # 8 (byte 25 ~ 27) (Zone 1)
// Purple region(Middle): color # 9 (byte 28 ~ 30) (Zone 2)
// Orange region(Left): color # 10 (byte 31 ~ 33) (Zone 3)
// Yellow region (WASD): color # 11 (byte 34 ~ 36) (Zone 4)
// =========================================================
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