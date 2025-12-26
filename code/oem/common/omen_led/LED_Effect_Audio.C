/*
 * Copyright (c) Quanta Computer Inc. All rights reserved.
 *
 * Keyboard backlight audio wave visualization effect implementation.
 * This module provides audio-reactive LED effects for keyboard backlighting,
 * mapping audio frequency bands to LED zones for dynamic visualization.
 */
#include "..\include.h"

#if (HP_4ZONE_ANIMATION_26C1)

#define LED_Preview				LED_Zoom            // 0x0120 ~ 0x0127, share with zoom variables
// sLED_ZONE   Color;          // 0-2       // 0x0120 ~ 0x0122
// BYTE        Speed;          // 3         // 0x0123
// BYTE        Step;           // 4         // 0x0124
// BYTE        Duration;       // 5         // 0x0125
// BYTE        PattLen;        // 6         // 0x0126
// BYTE        Direct;         // 7         // 0x0127

#define LED_Audio               LED_Breath              // 11, 0x010D ~ 0x0117 share with LED_Breath variables
// sLED_ZONE   KeepC;          // 0-2
// sLED_ZONE   Color;          // 3-5
// BYTE        Speed;          // 6
// BYTE        Theme;          // 7                 // 0x0114
// BYTE        ColSel;         // 8
// BYTE        Cnt;            // 9
// BYTE        Stage;          // 10
#define Audio_step              LED_Audio.Stage         // 0x0113
#define Audio_Count             LED_Audio.Cnt           // 0x0112
#define Audio_Base              LED_Audio.KeepC         // 0x010D ~ 0x010F sound of base
#define Audio_Treble            LED_Audio.Color         // 0x0110 ~ 0x0112 sound of treble
#define Base_Intensity          LedZone[0]              // 0x0130 ~ 0x0132 base of intensity
#define Treble_Intensity        LedZone[1]              // 0x0133 ~ 0x0135 Treble of intensity

const BYTE Audio_Base_code[] =
{
	0x00, 0x4b, 0x1f, 0x1c, 0x1e, 0x11, 0x13, 0x0b, 0x10, 0x10,
	0x1c, 0x1e, 0x18, 0x13, 0x0f, 0x0b, 0x0f, 0x10, 0x07, 0x07,
	0x0a, 0x0e, 0x10, 0x34, 0x25, 0x26, 0x39, 0x2d, 0x15, 0x16,
	0x18, 0x0e, 0x29, 0x33, 0x1b, 0x26, 0x18, 0x13, 0x10, 0x08,
	0x0f, 0x09, 0x12, 0x31, 0x3a, 0x10, 0x13, 0x19, 0x13, 0x16,
	0x17, 0x11, 0x0f, 0x1d, 0x29, 0x2d, 0x3e, 0x4d, 0x4d, 0x59,
	0x64, 0x64, 0x34, 0x2a, 0x56, 0x5f, 0x2a, 0x2d, 0x28, 0x64,
	0x36, 0x3a, 0x2e, 0x24, 0x5b, 0x5f, 0x34, 0x4f, 0x3b, 0x1e,
	0x1d, 0x29, 0x16, 0x28, 0x1b, 0x2c, 0x3a, 0x64, 0x64, 0x50,
	0x50, 0x4c, 0x4e, 0x5c, 0x4f, 0x30, 0x64, 0x35, 0x4d, 0x4e,
	0x3b, 0x00, 0x00
};

const BYTE Audio_Treble_code[] =
{
	0x00, 0x12, 0x09, 0x13, 0x06, 0x07, 0x07, 0x08, 0x08, 0x04,
	0x08, 0x25, 0x0e, 0x0b, 0x09, 0x05, 0x04, 0x07, 0x03, 0x04,
	0x04, 0x05, 0x04, 0x1b, 0x17, 0x09, 0x16, 0x0b, 0x06, 0x13,
	0x0a, 0x0a, 0x25, 0x18, 0x14, 0x08, 0x07, 0x0a, 0x03, 0x09,
	0x0e, 0x09, 0x08, 0x2f, 0x1f, 0x19, 0x18, 0x11, 0x17, 0x0e,
	0x07, 0x0a, 0x07, 0x0a, 0x0a, 0x1f, 0x24, 0x14, 0x48, 0x4e,
	0x3c, 0x09, 0x15, 0x10, 0x4b, 0x64, 0x40, 0x21, 0x2f, 0x24,
	0x2b, 0x21, 0x26, 0x1e, 0x50, 0x64, 0x48, 0x34, 0x1c, 0x20,
	0x22, 0x16, 0x16, 0x07, 0x1f, 0x0f, 0x32, 0x4c, 0x3a, 0x59,
	0x14, 0x64, 0x1d, 0x2f, 0x24, 0x22, 0x4f, 0x3d, 0x3f, 0x0d,
	0x2d, 0x00, 0x00
};

const BYTE AudioPattern[7][2][3] =
{
	// Color1(foreground)   Color2(Background)
	{ {0xFA, 0x0F, 0x0F}, {0x0F, 0x0F, 0xFA} },         //
	{ {0xFA, 0x0F, 0x0F}, {0x0F, 0xFA, 0x0F} },         //
	{ {0xFA, 0x0F, 0xFA}, {0x0F, 0xFA, 0xFA} },         //
	{ {0x0F, 0xFA, 0x0F}, {0x0F, 0x0F, 0xFA} },         //
	{ {0xFA, 0xFA, 0x0F}, {0x0F, 0xFA, 0xFA} },         //
	{ {0x0F, 0xFA, 0xFA}, {0xFA, 0x0F, 0xFA} },         //
	{ {0x7F, 0x0F, 0x0F}, {0xFA, 0xFA, 0xFA} }          //
};

/**
 * @brief Initializes the audio pattern for LED zones.
 *
 * This function configures LED zone colors based on the audio pattern settings.
 * It supports two modes:
 * 1. Custom Advance Mode: Copies color data (RGB values) from WmiLightZone to LedZone
 *    for 4 zones (12 bytes total: 4 zones × 3 color channels).
 * 2. Standard Mode (WTF): Uses predefined AudioPattern themes. Validates and resets
 *    the theme index if out of range (>6), then copies foreground/background colors
 *    from the selected theme pattern. Only the first 2 zones get theme colors,
 *    remaining zones are cleared.
 *
 * @note Requires SUPPORT_WTF to be defined for standard mode functionality.
 * @note Assumes LED_Audio global structure contains current audio LED settings.
 * @note LedZone array must have space for at least 4 zones with RGB components.
 */
void Init_Audio_Pattern(void)
{
	if (IsCustomAdvance(LED_Audio))
	{
		OGH_RGB_Conversion();
	}
	else
	{
#if SUPPORT_WTF

		if (LED_Audio.Theme > 6)
		{
			LED_Audio.Theme = 0;
		}

		Led_Pntr = &AudioPattern[LED_Audio.Theme][0][0];
		desPtr = &LedZone[0];                               // get Led_Zone pattern buffer address

		for (i=0; i<4*3; i++)                               // only two set color(foreground/background)
		{
			if (i < 2*3)
			{
				*desPtr++ = *Led_Pntr++;    // only two set color(foreground/background)
			}
			else
			{
				*desPtr++ = 0;    //
			}
		}

#endif
	}
}

void Init_Audio_Preview(void)
{
	if (IS_MASK_SET(u8KBA_MISC, Audio_Preview_Enable) && IS_MASK_CLEAR(u8KBA_MISC, Audio_Preview_Inprogress))
	{
		LED_Preview.Speed = 0;                               //
		LED_Preview.Direct = 1;                              // 1 for up, 0 for down.
		SET_MASK(u8KBA_MISC, Audio_Preview_Inprogress);
	}
}

void Audio_Preview(void)
{
	UINT8 i;

	if (Led_Main_TimeBase % 4)						 // about 40ms as 25fps
	{
		return;
	}

	Led_Main_TimeBase = 0;

	if (LED_Preview.Direct)					// light up
	{
		LED_Preview.Speed++;

		if (LED_Preview.Speed >= 10)		// 400ms
		{
			LED_Preview.Speed = 12;
			LED_Preview.Direct = 0;			// going down the light
		}
	}
	else									// light down
	{
		LED_Preview.Speed--;

		if (LED_Preview.Speed == 0)			// warm up finished ?
		{
			CLEAR_MASK(u8KBA_MISC, Audio_Preview_Enable+Audio_Preview_Inprogress);
			//LED_Mode_Flag = 0;
			//LED_Run_Mode = _Def_Mode_Dark;	// turn off all of the LED
			//b0AnimationOn = 1;			 // has been ran.
		}
	}

	for (i = 0; i < 2; i++)
	{
		if (LED_Preview.Direct)
		{
			SMB_LedD_WrDATA[LED_Array_Table[(0+i*2)+LedIcType][0]] = LedZone[0].bRed;
			SMB_LedD_WrDATA[LED_Array_Table[(0+i*2)+LedIcType][1]] = LedZone[0].bGreen;
			SMB_LedD_WrDATA[LED_Array_Table[(0+i*2)+LedIcType][2]] = LedZone[0].bBlue;
			SMB_LedD_WrDATA[LED_Array_Table[(1+i*2)+LedIcType][0]] = LedZone[1].bRed;
			SMB_LedD_WrDATA[LED_Array_Table[(1+i*2)+LedIcType][1]] = LedZone[1].bGreen;
			SMB_LedD_WrDATA[LED_Array_Table[(1+i*2)+LedIcType][2]] = LedZone[1].bBlue;
		}
		else
		{
			SMB_LedD_WrDATA[LED_Array_Table[(0+i*2)+LedIcType][0]] = LedZone[0].bRed * LED_Preview.Speed / 12;   //R
			SMB_LedD_WrDATA[LED_Array_Table[(0+i*2)+LedIcType][1]] = LedZone[0].bGreen * LED_Preview.Speed / 12; //G
			SMB_LedD_WrDATA[LED_Array_Table[(0+i*2)+LedIcType][2]] = LedZone[0].bBlue * LED_Preview.Speed / 12;  //B
			SMB_LedD_WrDATA[LED_Array_Table[(1+i*2)+LedIcType][0]] = LedZone[1].bRed * LED_Preview.Speed / 12;   //R
			SMB_LedD_WrDATA[LED_Array_Table[(1+i*2)+LedIcType][1]] = LedZone[1].bGreen * LED_Preview.Speed / 12; //G
			SMB_LedD_WrDATA[LED_Array_Table[(1+i*2)+LedIcType][2]] = LedZone[1].bBlue * LED_Preview.Speed / 12;  //B
		}
	}

	PreLaunchLedDriver();				// Load Driver IC Data here.
}
/**
 * @brief Initializes the audio visualization LED effect mode.
 *
 * This function sets up the initial parameters for the audio-driven LED effect.
 * It initializes the audio pattern, sets the animation speed to 200ms (20 * 10ms),
 * resets the step counter and audio counter to zero, and sets the LED mode flag
 * to audio mode.
 *
 * @note The LED buffer clearing code is currently commented out.
 * @note Maximum brightness setting is commented out.
 *
 */
void Audio_Init()
{
	//if (IS_MASK_CLEAR(u8HP_OGH_FLAG, HP_OGH_is_Existed))
	{
		OGH_LedSetting_Recovery(&LED_OGH_BK_AudioPulse, OGH_09_0B_Audio);
	}
	Init_Audio_Pattern();
	LED_Audio.Speed = 20;           // as 20*10m = 200ms
	Audio_step = 0;                 // start step 0
	Audio_Count = 0;                //
	//     // clear buffer.
	// for(x=0; x<_ALL_LEDs; x++ )						//PWM0 ~ PWM14
	// {
	//     SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][0]] = 0x00; //R
	//     SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][1]] = 0x00; //G
	//     SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][2]] = 0x00; //B
	// }
	// Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode_Audio;
	Init_Audio_Preview();
}

/**
 * @brief Services the audio-reactive LED effect by updating LED colors based on audio intensity levels.
 *
 * This function implements an audio visualization effect that maps audio frequency bands (base and treble)
 * to different LED zones. It operates on a time-based interval controlled by LED_Audio.Speed.
 *
 * @details The function performs the following operations:
 * - Checks if enough time has elapsed (Led_Main_TimeBase >= LED_Audio.Speed, ~200ms interval)
 * - Calculates LED color intensities by scaling base colors with audio level values (AudioBase09_0B, AudioTreble09_0B)
 * - Maps audio base frequencies to LED zones 2 and 3 (Z2, Z3)
 * - Maps audio treble frequencies to LED zones 1 and 4 (Z1, Z4)
 * - Updates the SMB_LedD_WrDATA buffer with RGB values for each zone
 * - Triggers the LED driver to apply the changes
 *
 * @note Zone 1 and Zone 4 use treble intensity values
 * @note Zone 2 and Zone 3 use base intensity values
 * @note Color intensity is calculated as: (Base_Color * Audio_Level) / 100
 * @note The function returns early if the timing interval hasn't elapsed
 *
 */
void Audio_Service()
{
	if (IS_MASK_SET(u8KBA_MISC, Audio_Preview_Enable))
	{
		Audio_Preview();
		return;
	}

	if (Led_Main_TimeBase < LED_Audio.Speed)	// about 20*10=200ms
	{
		return;
	}

	Led_Main_TimeBase = 0;
	// if(Audio_step >= sizeof(Audio_Base_code)) Audio_step = 0;
	// Audio_Base.bRed = Base_Intensity.bRed * Audio_Base_code[Audio_step] / 100;
	// Audio_Base.bGreen = Base_Intensity.bGreen * Audio_Base_code[Audio_step] / 100;
	// Audio_Base.bBlue = Base_Intensity.bBlue * Audio_Base_code[Audio_step] / 100;
	// Audio_Treble.bRed = Treble_Intensity.bRed * Audio_Treble_code[Audio_step] / 100;
	// Audio_Treble.bGreen = Treble_Intensity.bGreen * Audio_Treble_code[Audio_step] / 100;
	// Audio_Treble.bBlue = Treble_Intensity.bBlue * Audio_Treble_code[Audio_step] / 100;
	// Audio_step++;
	Audio_Base.bRed = Base_Intensity.bRed * AudioBase09_0B / 100;
	Audio_Base.bGreen = Base_Intensity.bGreen * AudioBase09_0B / 100;
	Audio_Base.bBlue = Base_Intensity.bBlue * AudioBase09_0B / 100;
	Audio_Treble.bRed = Treble_Intensity.bRed * AudioTreble09_0B / 100;
	Audio_Treble.bGreen = Treble_Intensity.bGreen * AudioTreble09_0B / 100;
	Audio_Treble.bBlue = Treble_Intensity.bBlue * AudioTreble09_0B / 100;
	SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][0]] = Audio_Base.bRed;       // Z1-R
	SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][1]] = Audio_Base.bGreen;     // Z1-G
	SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][2]] = Audio_Base.bBlue;      // Z1-B
	SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][0]] = Audio_Treble.bRed;     // Z2-R
	SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][1]] = Audio_Treble.bGreen;   // Z2-G
	SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][2]] = Audio_Treble.bBlue;    // Z2-B
	SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][0]] = Audio_Base.bRed;       // Z3-R
	SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][1]] = Audio_Base.bGreen;     // Z3-G
	SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][2]] = Audio_Base.bBlue;      // Z3-B
	SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][0]] = Audio_Treble.bRed;     // Z4-R
	SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][1]] = Audio_Treble.bGreen;   // Z4-G
	SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][2]] = Audio_Treble.bBlue;    // Z4-B
	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef LED_Preview				// LED_Zoom            // 0x0120 ~ 0x0127, share with zoom variables
#undef LED_Audio                // LED_Zoom                // share with LED_Zoom variables
#undef Audio_step               // LED_Audio.Step
#undef Audio_Count              // LED_Audio.Duration

#endif
