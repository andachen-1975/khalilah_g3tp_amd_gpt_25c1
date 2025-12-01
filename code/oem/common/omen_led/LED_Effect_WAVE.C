/*
 * *****************************************************************************
 * Copyright (c) [Year] Quanta Computer Inc.
 * All rights reserved.
 *
 * This software contains confidential information of Quanta Computer Inc.
 * The software may not be copied and the information contained herein may not
 * be used or disclosed except with the written permission of Quanta Computer Inc.
 *
 * Module Name: LED_Effect_WAVE.C
 *
 * Abstract:
 *     Keyboard backlight wave effect implementation
 *     Provides wave animation effects for HP 4-zone LED keyboard backlight
 *     including:
 *     - Multiple wave directions (Left, Right, FadeIn, FadeOut, Up, Down)
 *     - Theme support (Volcano, Forest, Ocean, Starry)
 *     - Custom color patterns
 *     - Variable speed control (Slow, Medium, Fast)
 *     - Per-key synchronization support
 *
 * *****************************************************************************
 */
#include "..\include.h"

#if (HP_4ZONE_ANIMATION_26C1)


// extern sLED_Wave        LED_Wave;            // 8,  0x0128 ~ 0x012F
// sLED_ZONE   Color;          // 0-2   // 0x0128 ~ 0x012A
// BYTE        Speed;          // 3     // 0x012B
// BYTE        Step;           // 4     // 0x012C
// BYTE        Duration;       // 5     // 0x012D
// BYTE        Theme;          // 6     // 0x012E
// BYTE        Direct;         // 7     // 0x012F

#define Wave_Debug_Type     LED_Light_Bar       // 0x0101, 0: Normal(3-4zone wave), 1: 2-1 wave, 2: 2-2 wave.
#define WavePattern         LedPattern      // 00180 ~ 0018E for temp LED buffer

#if 0
	#define _WAVE_Interval      1

	#define _WAVE_to_Right      1
	#define _WAVE_to_Left       2
	#define _WAVE_to_FadeOut    3
	#define _WAVE_to_FadeIn     4
	#define _WAVE_to_Up         5
	#define _WAVE_to_Down       6

	#define _WAVE_SPEED_SLOW    2
	#define _WAVE_SPEED_Mid     4
	#define _WAVE_SPEED_Fast    6

#endif
#define IsThemeStag(x)      ( ((x) == 5) || ((x) == 0) || ((x) == 1) )
#define Is3MajorTheme(x)    (IsThemeVolcano(x) || IsThemeForest(x) || IsThemeOcean(x))  // Volcano, Jungle, Ocean
#define _WaveStage(x)       (x)

#define Theme_1st_Color_Stage       5           // as Wave_Volcano[5] patten({0xFA, 0xD0, 0x0F}) stage 5
#define Theme_2nd_Color_Stage       0           // as Wave_Volcano[0] patten({0xFA, 0x80, 0x0F}) stage 0
#define Theme_3rd_Color_Stage       1           // as Wave_Volcano[1] patten({0xFA, 0x20, 0x0F}) stage 1

#define CWave_Max_Stage             6       // normal wave maximal stages
#define CWave_Max_3Zone_Stage       8       // normal wave maximal stages
#define CWave_Max_Specical_Stage    12      // for wave 2 zone animation show

const BYTE  Wave_4Zone_Pattern[6][3]=
{
	// R,  G,  B
	{255,000,000},      // stage 0
	{128,127,000},      // stage 1
	{000,255,000},      // stage 2
	{000,128,127},      // stage 3
	{000,000,255},      // stage 4
	{127,000,128},      // stage 5
};

const BYTE  Wave_Volcano[][3]=
{
	//R,    G,    B
	{0xFA, 0x80, 0x0F},      // stage 0
	{0xFA, 0x20, 0x0F},      // stage 1
	{0x00, 0x00, 0x00},      // stage 2
	{0x00, 0x00, 0x00},      // stage 3
	{0x00, 0x00, 0x00},      // stage 4
	{0xFA, 0xD0, 0x0F},      // stage 5
};

const BYTE  Wave_Volcano2[][3]=
{
	//R,    G,    B
	{0xFA, 0xD0, 0x0F},      // stage 0
	{0xFA, 0x20, 0x0F},      // stage 1
	{0x00, 0x00, 0x00},      // stage 2
	{0x00, 0x00, 0x00},      // stage 3
	{0x00, 0x00, 0x00},      // stage 4
};

const BYTE  Wave_Volcano3[][3]=
{
	//R,    G,    B
	{0xFA, 0xD0, 0x0F},      // stage 0
	{0xFA, 0x80, 0x0F},      // stage 1
	{0xFA, 0x20, 0x0F},      // stage 2
	{0x00, 0x00, 0x00},      // stage 3
};

const BYTE  Wave_Forest[][3]=
{
	//R,    G,    B
	{0x80, 0xFA, 0x0F},      // stage 0
	{0x20, 0xFA, 0x0F},      // stage 1
	{0x00, 0x00, 0x00},      // stage 2
	{0x00, 0x00, 0x00},      // stage 3
	{0x00, 0x00, 0x00},      // stage 4
	{0xD0, 0xFA, 0x0F},      // stage 5
};

const BYTE  Wave_Forest2[][3]=
{
	//R,    G,    B
	{0xD0, 0xFA, 0x0F},      // stage 0
	{0x20, 0xFA, 0x0F},      // stage 1
	{0x00, 0x00, 0x00},      // stage 2
	{0x00, 0x00, 0x00},      // stage 3
	{0x00, 0x00, 0x00},      // stage 4
};

const BYTE  Wave_Forest3[][3]=
{
	//R,    G,    B
	{0xD0, 0xFA, 0x0F},      // stage 0
	{0x80, 0xFA, 0x0F},      // stage 1
	{0x20, 0xFA, 0x0F},      // stage 2
	{0x00, 0x00, 0x00},      // stage 3
};

const BYTE  Wave_Ocean[][3]=
{
	//R,    G,    B
	{0x80, 0x0F, 0xFA},      // stage 0
	{0x20, 0x0F, 0xFA},      // stage 1
	{0x00, 0x00, 0x00},      // stage 2
	{0x00, 0x00, 0x00},      // stage 3
	{0x00, 0x00, 0x00},      // stage 4
	{0xD0, 0x0F, 0xFA},      // stage 5
};

const BYTE  Wave_Ocean2[][3]=
{
	//R,    G,    B
	{0xD0, 0x0F, 0xFA},      // stage 0
	{0x20, 0x0F, 0xFA},      // stage 1
	{0x00, 0x00, 0x00},      // stage 2
	{0x00, 0x00, 0x00},      // stage 3
	{0x00, 0x00, 0x00},      // stage 4
};

const BYTE  Wave_Ocean3[][3]=
{
	//R,    G,    B
	{0xD0, 0x0F, 0xFA},      // stage 0
	{0x80, 0x0F, 0xFA},      // stage 1
	{0x20, 0x0F, 0xFA},      // stage 2
	{0x00, 0x00, 0x00},      // stage 3
};

// const BYTE code Wave_Custom[4][3] =
// {	//R,    G,    B
//     {0x0F, 0xD3, 0xFA},      // custome 1
//     {0xFA, 0xAC, 0x0F},      // custome 2
//     {0x71, 0x0F, 0xFA},      // custome 3
//     {0x0F, 0xFA, 0x84},      // custome 4
// };

const BYTE  Wave_Incre_Decre[6][3] =
{
	{ -_WAVE_Interval, +_WAVE_Interval,             000},
	{ -_WAVE_Interval, +_WAVE_Interval,             000},
	{             000, -_WAVE_Interval, +_WAVE_Interval},
	{             000, -_WAVE_Interval, +_WAVE_Interval},
	{ +_WAVE_Interval,             000, -_WAVE_Interval},
	{ +_WAVE_Interval,             000, -_WAVE_Interval},
};

const BYTE  Wave_Reverse_Incre_Decre[6][3] =
{
	{ -_WAVE_Interval,             000, +_WAVE_Interval},
	{ +_WAVE_Interval, -_WAVE_Interval,             000},
	{ +_WAVE_Interval, -_WAVE_Interval,             000},
	{             000, +_WAVE_Interval, -_WAVE_Interval},
	{             000, +_WAVE_Interval, -_WAVE_Interval},
	{ -_WAVE_Interval,             000, +_WAVE_Interval},
};

/**
 * @brief Configures the wave animation speed based on the selected speed setting.
 *
 * This function translates the high-level speed setting (Slow/Medium/Fast) from LED_Wave.Speed
 * into actual timing values. The medium speed has special handling for 3-major themes
 * (Volcano, Forest, Ocean) and custom color configurations.
 *
 * @note For medium speed:
 *       - 3-major themes in 3-zone mode (Wave_Debug_Type == 0): Speed = 3
 *       - Custom color mode: Speed = 3
 *       - Default medium: Speed = _WAVE_SPEED_Mid (4)
 *
 * @pre LED_Wave.Speed must contain a valid OGH_Speed_* value
 * @post LED_Wave.Speed is updated with the corresponding _WAVE_SPEED_* constant
 *
 * @return void
 */
void Setup_Wave_Speed(void)
{
	switch (LED_Wave.Speed)
	{
	case OGH_Speed_Slow:        // 0: slow speed
		LED_Wave.Speed = _WAVE_SPEED_SLOW;      // 2
		break;

	case OGH_Speed_Medium:      // 1: middle speed
		if (Is3MajorTheme(LED_Wave) && Wave_Debug_Type == 0)    // 2: Volcano 3: Forest 4: Ocean, and Wave_Debug_Type 0:3zone mode 1: 1 and 1/2 zone, 2: 2zone
		{
			LED_Wave.Speed = 3;    // 3
		}
		else if (IsColorCustom(LED_Wave))
		{
			LED_Wave.Speed = 3;    // 3
		}
		else
		{
			LED_Wave.Speed = _WAVE_SPEED_Mid;    // 4
		}

		break;

	case OGH_Speed_Fast:        // 2: quick speed
		LED_Wave.Speed = _WAVE_SPEED_Fast;      // 6
		break;

	default:
		LED_Wave.Speed = _WAVE_SPEED_Mid;      // 4
		break;
	}
}

/**
 * @brief Calculates the LED stage value for a wave effect based on zone and direction.
 *
 * This function determines the current stage of a wave LED effect for a given zone,
 * taking into account the wave direction, duration, and theme type. The stage value
 * is used to control LED brightness or color transitions in wave animations.
 *
 * @param bZone The zone index for which to calculate the LED stage.
 *
 * @return BYTE The calculated LED stage value, which varies based on:
 *         - Wave direction (Right/Left/FadeOut/FadeIn/Up/Down)
 *         - Theme type (3-zone or standard)
 *         - Debug type for special staging
 *         Range depends on the wave configuration:
 *         - Standard: 0-5 (CWave_Max_Stage)
 *         - 3-Zone: 0-7 (CWave_Max_3Zone_Stage)
 *         - Special: 0-9 or 0-11 (CWave_Max_Specical_Stage)
 *
 * @note The function uses modulo arithmetic to create cyclic wave patterns.
 * @note Global variable ITempB03 is used to store the intermediate result.
 * @note LED_Wave.Duration represents the current animation time/frame.
 * @note LED_Wave.Direct determines the wave propagation direction.
 */
BYTE GetWaveLedStag(BYTE bZone)
{
	switch (LED_Wave.Direct)
	{
	case _WAVE_to_Right:
		if (Is3MajorTheme(LED_Wave))
			if (Wave_Debug_Type)
			{
				ITempB03 = (LED_Wave.Duration + CWave_Max_Specical_Stage - bZone*2) % CWave_Max_Specical_Stage;    // only 0 ~ 9
			}
			else
			{
				ITempB03 = (LED_Wave.Duration + CWave_Max_3Zone_Stage - bZone) % CWave_Max_3Zone_Stage;    // only 0 ~ 7
			}
		else
		{
			ITempB03 = (LED_Wave.Duration + CWave_Max_Stage - bZone) % CWave_Max_Stage;    // only 0 ~ 5
		}

		break;

	case _WAVE_to_Left:
		if (Is3MajorTheme(LED_Wave))
		{
			if (Wave_Debug_Type)
			{
				ITempB03 = (LED_Wave.Duration + CWave_Max_Specical_Stage + bZone*2) % CWave_Max_Specical_Stage;    // only 0 ~ 11
			}
			else
			{
				ITempB03 = (LED_Wave.Duration + CWave_Max_3Zone_Stage + bZone) % CWave_Max_3Zone_Stage;    // only 0 ~ 5
			}
		}
		else
		{
			ITempB03 = (LED_Wave.Duration + CWave_Max_Stage + bZone) % CWave_Max_Stage;    // only 0 ~ 5
		}

		break;

	case _WAVE_to_FadeOut:
		if (bZone<2)
		{
			ITempB03 = (LED_Wave.Duration + CWave_Max_Stage + bZone) % CWave_Max_Stage;    // only 0 ~ 5
		}
		else
		{
			ITempB03 = (LED_Wave.Duration + CWave_Max_Stage-bZone+3) % CWave_Max_Stage;    // only 0 ~ 5
		}

		break;

	case _WAVE_to_FadeIn:
		if (bZone<2)
		{
			ITempB03 = (LED_Wave.Duration + CWave_Max_Stage - bZone) % CWave_Max_Stage;    // only 0 ~ 5
		}
		else
		{
			ITempB03 = (LED_Wave.Duration +CWave_Max_Stage +bZone-3) % CWave_Max_Stage;    // only 0 ~ 5
		}

		break;

	case _WAVE_to_Up:
		ITempB03 = LED_Wave.Duration % CWave_Max_Stage;
		break;

	case _WAVE_to_Down:
		ITempB03 = (5 - LED_Wave.Duration) % CWave_Max_Stage;
		break;

	default:
		ITempB03 = 0;
		break;
	}

	return ITempB03;
}       // GetWaveLedStag

/**
 * @brief Retrieves the LED wave pattern based on the current theme and color settings.
 *
 * This function determines which wave pattern to return based on the LED_Wave theme configuration.
 * It supports predefined themes (Volcano, Forest, Ocean) and custom color patterns.
 *
 * For custom patterns, it handles both advanced and basic custom modes:
 * - Advanced mode: Copies pattern data from WmiLightZone to LedZone
 * - Basic mode: Fills LedZone with custom colors based on the number of selected colors
 *
 * @return const BYTE* Pointer to the selected wave pattern array:
 *         - Volcano theme: Wave_Volcano3 pattern
 *         - Forest theme: Wave_Forest3 pattern
 *         - Ocean theme: Wave_Ocean3 pattern
 *         - Custom colors: LedZone pattern (if custom_source is defined)
 *         - Default: Wave_4Zone_Pattern
 *
 * @note In custom mode with custom_source defined, the function also updates LED_Wave.Color
 *       with the RGB values from the first LED zone.
 * @note The function processes up to 4 LED zones with RGB (3 bytes) per zone.
 */
const BYTE *GetWavePattern(void)
{
	BYTE i;
	BYTE   *desPtr, *pSrc;

	if (IsThemeVolcano(LED_Wave)) { return  &Wave_Volcano3[0][0]; }

	if (IsThemeForest(LED_Wave)) { return  &Wave_Forest3[0][0]; }

	if (IsThemeOcean(LED_Wave)) { return  &Wave_Ocean3[0][0]; }

	if (IsColorCustom(LED_Wave))
	{
		// get custom pattern
		if (IsCustomAdvance(LED_Wave))
		{
			desPtr = &LedZone[0].bRed;
			pSrc = &WmiLightZone[0].bRed;

			for (i = 0; i<4*3; i++)
			{
				*(desPtr+i) = *(pSrc+i);
			}
		}
		else
		{
			for (i=0; i<4; i++)
			{
				if ((LED_Wave.Theme - Color_Custom1) >= i)      // Depends on how many custom colors are selected
				{
					// selected custom color
					LedZone[i].bRed = omem_custom[i][0];        // get red pattern
					LedZone[i].bGreen = omem_custom[i][1];      // get green pattern
					LedZone[i].bBlue = omem_custom[i][2];       // get blue pattern
				}
				else
				{
					// non-select custom color
					LedZone[i].bRed = 0;                        // clear red value
					LedZone[i].bGreen = 0;                      // clear green value
					LedZone[i].bBlue = 0;                       // clear blue value
				}
			}
		}

#if custom_source
		LED_Wave.Color.bRed = LedZone[0].bRed;              // will be displayed red value
		LED_Wave.Color.bGreen = LedZone[0].bGreen;          // will be displayed Green value
		LED_Wave.Color.bBlue = LedZone[0].bBlue;            // will be displayed Blue value
		return &LedZone[0];                     // for XRAM address
#endif
	}

	return &Wave_4Zone_Pattern[0][0];
}

/**
 * @brief Initializes the wave direction change effect for LED animation.
 *
 * This function sets up the initial state for the wave LED effect based on the
 * current wave direction setting. It configures the starting pattern duration,
 * retrieves the appropriate wave pattern data, and initializes all LED RGB values.
 *
 * @details The function handles six wave directions:
 * - _WAVE_to_Right: Wave moves from right to left (5->0->1->2->3->4)
 * - _WAVE_to_Left: Wave moves from left to right (2->1->0->5->4->3)
 * - _WAVE_to_FadeOut: Wave fades out
 * - _WAVE_to_FadeIn: Wave fades in
 * - _WAVE_to_Up: Wave moves upward
 * - _WAVE_to_Down: Wave moves downward
 *
 * For each direction, the function sets LED_Wave.Duration based on:
 * - Whether a custom color scheme is used (IsColorCustom)
 * - Whether a major theme is applied (Is3MajorTheme)
 * - The Wave_Debug_Type setting (for zone configuration)
 *
 * After determining the pattern, the function:
 * 1. Retrieves the wave pattern pointer via GetWavePattern()
 * 2. Iterates through all LEDs (_ALL_LEDs)
 * 3. For each LED, gets its stage offset and calculates RGB values
 * 4. Updates both WavePattern[] array and SMB_LedD_WrDATA[] buffer
 *
 * @note Custom color schemes initialize with RGB values set to 0 (cleared)
 * @note Uses temporary variables ITempB01-04 for intermediate calculations
 * @note Accesses LED_Array_Table with LedIcType offset for hardware mapping
 *
 */
void WaveDirectionChangeInit(void)
{
	BYTE bb;

	switch (LED_Wave.Direct)
	{
	case _WAVE_to_Right:    // 5->0->1->2->3->4
		if (IsColorCustom(LED_Wave)) { LED_Wave.Duration = 0; }  // Custom, zone1 start at 1st pattern, from 0-4
		else if (Is3MajorTheme(LED_Wave))
		{
			if (Wave_Debug_Type !=0)    // for 2zone
			{
				LED_Wave.Duration = 0;    // Volcano, zone1 start at 1th pattern, if not theme stary
			}
			else
			{
				LED_Wave.Duration = 0;    // Volcano, zone1 start at 6th pattern, if not theme stary
			}

			// LED_Wave.Duration = 5;  // Volcano, zone1 start at 6th pattern, if not theme stary
		}
		else { LED_Wave.Duration = 5; } //0;  // Stary, zone1 start at 6th pattern

		break;

	case _WAVE_to_Left:     // 2->1->0->5->4->3
		if (IsColorCustom(LED_Wave)) { LED_Wave.Duration = 3; }  // Custom, zone1 start at 4th pattern, from 0-4
		else if (Is3MajorTheme(LED_Wave))
		{
			if (Wave_Debug_Type !=0)    // for 2 zone
			{
				LED_Wave.Duration = 6;    // Volcano, zone1 start at 6th pattern, if not theme stary
			}
			else
			{
				LED_Wave.Duration = 2;    // Volcano, Jungle, Oscean zone1 start at 2nd pattern, if not theme stary
			}
		}
		else { LED_Wave.Duration = 0; } // Stary, zone1 start at 3rd pattern

		break;

	case _WAVE_to_FadeOut:
		if (IsColorCustom(LED_Wave)) { LED_Wave.Duration = 5; }  // zone1 start at 3rd pattern, only 0,1,2
		else { LED_Wave.Duration = 5; } // zone1 start at 6th pattern

		break;

	case _WAVE_to_FadeIn:
		if (IsColorCustom(LED_Wave)) { LED_Wave.Duration = 0; }  // zone1 start at 1st pattern, only 0,1,2
		else { LED_Wave.Duration = 0; } // zone1 start at 1st pattern

		break;

	case _WAVE_to_Up:
		LED_Wave.Duration =  0;                 // zone1 start at 0 pattern
		break;

	case _WAVE_to_Down:
		LED_Wave.Duration =  5;                 // zone1 start at 6th pattern
		break;

	default:
		LED_Wave.Direct = _WAVE_to_Right;
		LED_Wave.Duration =  3;                 // zone1 start at 4th pattern
		break;
	}

	Led_Pntr = GetWavePattern();

	for (bb=0; bb<_ALL_LEDs; bb++)						//PWM0 ~ PWM14
	{
		ITempB04 = GetWaveLedStag(bb);

		if (IsColorCustom(LED_Wave))
		{
			// initial time to clear all RGB
			ITempB01 = ITempB02 = ITempB03 = 0;             // RGB will be clear
		}
		else
		{
			ITempB01 = *(Led_Pntr+ITempB04*3+0);            //R
			ITempB02 = *(Led_Pntr+ITempB04*3+1);            //G
			ITempB03 = *(Led_Pntr+ITempB04*3+2);            //B
		}

		WavePattern[bb].bRed = ITempB01;                    //R
		WavePattern[bb].bGreen = ITempB02;                  //G
		WavePattern[bb].bBlue = ITempB03;                   //B
		SMB_LedD_WrDATA[LED_Array_Table[bb+LedIcType][0]] = ITempB01; //R
		SMB_LedD_WrDATA[LED_Array_Table[bb+LedIcType][1]] = ITempB02; //G
		SMB_LedD_WrDATA[LED_Array_Table[bb+LedIcType][2]] = ITempB03; //B
	}
}

/**
 * @brief Calculates the total number of steps for the wave LED effect animation.
 *
 * This function determines the total animation steps based on the current wave theme,
 * speed setting, and debug mode. The step count controls the smoothness and duration
 * of the wave effect transition.
 *
 * @return BYTE The total number of animation steps calculated as:
 *         - For 3 major themes (Volcano/Forest/Ocean): Base value divided by
 *           (_WAVE_Interval * LED_Wave.Speed), where base value varies by speed
 *           (0x88-0xCC for debug mode, 0xCC for normal mode)
 *         - For custom color theme: 256/(_WAVE_Interval * LED_Wave.Speed) or 255 if divisor is 1
 *         - For starry theme: 128/(_WAVE_Interval * LED_Wave.Speed)
 *
 * @note The function updates debug registers (QUANTA_LEDBUG0, QUANTA_LEDBUG3,
 *       QUANTA_LEDBUG4, QUANTA_LEDBUG5) for diagnostic purposes.
 * @note Division by zero is not handled; caller must ensure (_WAVE_Interval * LED_Wave.Speed) != 0
 *       except for the custom color case which has explicit check for divisor == 1.
 */
BYTE GetWaveTotalStep(void)
{
	BYTE bTotal;

	if (Is3MajorTheme(LED_Wave))  // 2: Volcano 3: Forest 4: Ocean
	{
		switch (LED_Wave.Speed)
		{
		case _WAVE_SPEED_SLOW:      // slow speed
			if (Wave_Debug_Type)
			{
				bTotal = 0x88;    //
			}
			else
			{
				bTotal = 0xCC;    //
			}

			break;

		case _WAVE_SPEED_Mid:       // middle speed
			if (Wave_Debug_Type)
			{
				bTotal = 0xB6;    //
			}
			else
			{
				bTotal = 0xCC;    //
			}

			break;

		case _WAVE_SPEED_Fast:      // quick speed
			if (Wave_Debug_Type)
			{
				bTotal = 0x84;    //
			}
			else
			{
				bTotal = 0xCC;    //
			}

			break;

		default:
			if (Wave_Debug_Type)
			{
				bTotal = 0x88;    //
			}
			else
			{
				bTotal = 0xCC;    //
			}

			break;
		}

		QUANTA_LEDBUG0 = bTotal/(_WAVE_Interval*LED_Wave.Speed);
		QUANTA_LEDBUG3 ++;
		// return (0xD0-0x80)/(_WAVE_Interval*LED_Wave.Speed);     // total step
		return bTotal/(_WAVE_Interval*LED_Wave.Speed);     // total step
		// return (128)/(_WAVE_Interval*LED_Wave.Speed);     // total step
	}
	else if (IsColorCustom(LED_Wave))
	{
		QUANTA_LEDBUG4 ++;

		if ((_WAVE_Interval*LED_Wave.Speed) != 1)
		{
			return (256/(_WAVE_Interval*LED_Wave.Speed));    //
		}
		else
		{
			return 255;    //
		}
	}
	else// if( IsThemeStarry(LED_Wave) )                                // 5: starry
	{
		QUANTA_LEDBUG5 ++;
		QUANTA_LEDBUG0 = (128/(_WAVE_Interval*LED_Wave.Speed));
		return (128/(_WAVE_Interval*LED_Wave.Speed));           //
	}
}

/**
 * @brief Adjusts a color value incrementally towards a target color value based on wave step.
 *
 * This function calculates an intermediate color value between the current color and target color
 * by applying a proportional adjustment based on the LED_Wave.Step value and ITempB05 constant.
 * The adjustment is done linearly, either increasing or decreasing the current color value
 * towards the target.
 *
 * @param bCurColor The current color value (0-255)
 * @param bTagetColor The target color value to transition towards (0-255)
 * @return BYTE The adjusted color value, stepped towards the target color
 *
 * @note The adjustment speed is controlled by LED_Wave.Step divided by ITempB05
 * @note If current color equals target color, the function returns the current color
 */
BYTE AdjustmentWaveStepColor(BYTE bCurColor, BYTE bTagetColor)
{
	BYTE bColor;

	if (bCurColor <= bTagetColor)       // current color value <= next color value
	{
		bColor = (bTagetColor - bCurColor) * LED_Wave.Step / ITempB05;
		return bCurColor + bColor;
	}
	else                                // current color value > next color value
	{
		bColor = (bCurColor - bTagetColor) * LED_Wave.Step / ITempB05;
		return bCurColor - bColor;
	}
}

/**
 * @brief Calculates the transitional color value for a wave effect by decrementing it by one step.
 *
 * This function computes the color transition for a wave LED effect by calculating a single step
 * decrement value based on the original color intensity and maximum number of steps. The current
 * color value is then reduced by this step amount.
 *
 * @param bOrgColor The original/starting color intensity value (0-255)
 * @param bCurColor The current color intensity value (0-255)
 * @param bMaxStep The maximum number of steps for the complete wave transition
 *
 * @return BYTE The new color value after decrementing by one step, or 0 if the result would be negative
 *
 * @note Uses global variable ITempB06 to store the calculated step value
 * @note Minimum step value is clamped to 1 to prevent division by zero effects
 * @note Returns 0 when the current color value is less than or equal to the step size
 */
BYTE TransWaveColor(BYTE bOrgColor, BYTE bCurColor, BYTE bMaxStep)
{
	ITempB06 = bOrgColor / bMaxStep;        // one step color value

	if (ITempB06 == 0) { ITempB06 = 1; }

	if (bCurColor > ITempB06)
	{
		return (bCurColor - ITempB06);
	}
	else
	{
		return 0;
	}
}

/**
 * @brief Handles wave theme LED color transitions for a specific zone
 *
 * This function manages the color transitions through different stages of a wave pattern
 * (volcano/jungle/ocean themes). It calculates RGB color values based on the current
 * wave stage and applies them to the specified LED zone.
 *
 * The wave animation consists of 4 stages:
 * - Stage 0: Fade in from black to first color
 * - Stage 1: Transition from first to second color
 * - Stage 2: Transition from second to third color
 * - Stage 3: Fade out from third color to black
 *
 * @param bZone The LED zone index to apply the wave theme to
 *
 * @note Uses global variable ITempB04 to determine the current wave stage
 * @note Modifies global variables ITempB01, ITempB02, ITempB03 for RGB calculations
 * @note Updates the WavePattern array with the calculated RGB values for the zone
 *
 */
void DealWaveTheme(BYTE bZone)          // for volcano/jungle/ocean
{
	Led_Pntr = GetWavePattern();

	switch (ITempB04)
	{
	case _WaveStage(0):                     // at pattern stage 0, Make colors brighter step by step
		ITempB01 = AdjustmentWaveStepColor(0, *(Led_Pntr+_WaveStage(0)*3+_R));    // let red color 1 to light
		ITempB02 = AdjustmentWaveStepColor(0, *(Led_Pntr+_WaveStage(0)*3+_G));    // let green color 1 to light
		ITempB03 = AdjustmentWaveStepColor(0, *(Led_Pntr+_WaveStage(0)*3+_B));    // let blue color 1 to light
		break;

	case _WaveStage(1):                     // at pattern stage 1
		ITempB01 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(0)*3+_R), *(Led_Pntr+_WaveStage(1)*3+_R));    // let red color 1 to light
		ITempB02 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(0)*3+_G), *(Led_Pntr+_WaveStage(1)*3+_G));    // let green color 1 to light
		ITempB03 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(0)*3+_B), *(Led_Pntr+_WaveStage(1)*3+_B));    // let blue color 1 to light
		break;

	case _WaveStage(2):                     // at pattern stage 2
		ITempB01 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(1)*3+_R), *(Led_Pntr+_WaveStage(2)*3+_R));    // let red color 1 to light
		ITempB02 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(1)*3+_G), *(Led_Pntr+_WaveStage(2)*3+_G));    // let green color 1 to light
		ITempB03 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(1)*3+_B), *(Led_Pntr+_WaveStage(2)*3+_B));    // let blue color 1 to light
		break;

	case _WaveStage(3):                     // at pattern stage 3
		ITempB01 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(2)*3+_R), 0);    // let red color 1 to light
		ITempB02 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(2)*3+_G), 0);    // let green color 1 to light
		ITempB03 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(2)*3+_B), 0);    // let blue color 1 to light
		break;

	default:                                // over pattern stage to set color black.
		ITempB01 = 0;                   //R
		ITempB02 = 0;                   //G
		ITempB03 = 0;                   //B
		break;
	}

	WavePattern[bZone].bRed = ITempB01;                    //R
	WavePattern[bZone].bGreen = ITempB02;                  //G
	WavePattern[bZone].bBlue = ITempB03;                   //B
}

/**
 * @brief Handles Wave Theme 2 LED pattern animation for a specific zone.
 *
 * This function processes the wave animation effect by transitioning through different stages,
 * adjusting RGB color values at each stage to create a smooth wave pattern. The function reads
 * pattern data and interpolates colors based on the current stage (ITempB04).
 *
 * @param bZone The LED zone index to apply the wave theme effect to.
 *
 * @details Stage progression:
 *          - Stage 0: Gradually increases brightness from 0 to the first color in the pattern
 *          - Stage 1: Transitions from the first color (stage 0) to the third color (stage 2)
 *          - Stage 2: Gradually decreases brightness from the third color back to 0
 *          - Default: Sets all RGB values to 0 (black) when stage is out of range
 *
 * @note Uses global variables:
 *       - Led_Pntr: Pointer to wave pattern data
 *       - ITempB04: Current wave stage indicator
 *       - ITempB01-ITempB03: Temporary storage for RGB values
 *       - WavePattern[]: Array storing final RGB values for each zone
 *
 */
void DealWaveTheme2(BYTE bZone)
{
	Led_Pntr = GetWavePattern();

	switch (ITempB04)
	{
	case _WaveStage(0):                     // at pattern stage 0, Make colors brighter step by step
		ITempB01 = AdjustmentWaveStepColor(0, *(Led_Pntr+_WaveStage(0)*3+_R));    // let red color 1 to light
		ITempB02 = AdjustmentWaveStepColor(0, *(Led_Pntr+_WaveStage(0)*3+_G));    // let green color 1 to light
		ITempB03 = AdjustmentWaveStepColor(0, *(Led_Pntr+_WaveStage(0)*3+_B));    // let blue color 1 to light
		break;

	case _WaveStage(1):                     // at pattern stage 1
		ITempB01 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(0)*3+_R), *(Led_Pntr+_WaveStage(2)*3+_R));    // let red color 1 to light
		ITempB02 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(0)*3+_G), *(Led_Pntr+_WaveStage(2)*3+_G));    // let green color 1 to light
		ITempB03 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(0)*3+_B), *(Led_Pntr+_WaveStage(2)*3+_B));    // let blue color 1 to light
		break;

	case _WaveStage(2):                     // at pattern stage 3
		ITempB01 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(2)*3+_R), 0);    // let red color 1 to light
		ITempB02 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(2)*3+_G), 0);    // let green color 1 to light
		ITempB03 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(2)*3+_B), 0);    // let blue color 1 to light
		break;

	default:                                // over pattern stage to set color black.
		ITempB01 = 0;                   //R
		ITempB02 = 0;                   //G
		ITempB03 = 0;                   //B
		break;
	}

	WavePattern[bZone].bRed = ITempB01;                    //R
	WavePattern[bZone].bGreen = ITempB02;                  //G
	WavePattern[bZone].bBlue = ITempB03;                   //B
}

const BYTE  Wave_SlowCorrection_table[] = { 4, 12, 20, 28, 36, 44, 52, 60 };
const BYTE  Wave_MidCorrection_table[] = { 8, 16 };
const BYTE  Wave_FastCorrection_table[] = { 8 };

/**
 * @brief Handles wave effect step progression and timing adjustments based on speed settings.
 *
 * This function manages the wave LED effect animation by controlling step increments
 * and frame timing for different speed modes (slow, mid, fast). It implements speed-specific
 * logic to adjust the wave progression rate.
 *
 * @param bZone The LED zone identifier (0-based index)
 *
 * @return BYTE Returns FALSE to skip frame change in most cases, TRUE to maintain current
 *         frame (only in mid-speed mode with specific conditions)
 *
 * @note The function modifies global variables:
 *       - ITempB05: Step increment value (1 or 2)
 *       - LED_Wave.Step: Current wave animation step
 *       - b3WaitOne: Synchronization flag for multi-zone effects
 *
 * @details Speed-specific behavior:
 *          - SLOW: Doubles step value and skips frame
 *          - MID: Decrements step to maintain current frame
 *          - FAST: Doubles step value and skips frame
 *
 * @warning Contains disabled legacy correction code blocks (#if 0) that include
 *          duration-based and loop-count-based timing adjustments
 */
BYTE WaveStopOnce(BYTE bZone)
{
	ITempB05 = 1;                                       // normal step value

	if (LED_Wave.Speed == _WAVE_SPEED_SLOW)
	{
#if 0

		if (bZone == 0)
		{
			if (b3WaitOne)
			{
				for (ITempB06 = 0; ITempB06 < sizeof(Wave_SlowCorrection_table); ITempB06++)
				{
					if (LED_Wave.Step == Wave_SlowCorrection_table[ITempB06])
					{
						b3WaitOne = 0;
						LED_Wave.Step++;                // extra add one step
						ITempB05 = 2;                   // increase step value x 2
						return FALSE;                   // return don't change to next frame
					}
				}

				if ((LED_Wave.Step == 32 &&  LED_Wave.Duration < 3)  ||
						(LED_Wave.Step == 32 &&  LED_Wave.Duration == 3))
				{
					b3WaitOne = 0;
					LED_Wave.Step++;                    // extra add one step
					ITempB05 = 2;                       // increase step value x 2
					return FALSE;                       // return don't change to next frame
				}
			}
		}
		else if (!b3WaitOne)
		{
			ITempB05 = 2;                               // increase step value x 2
			return FALSE;
		}

#else
		LED_Wave.Step++;                    // extra add one step
		ITempB05 = 2;                               // increase step value x 2
		return FALSE;
#endif
	}
	else if (LED_Wave.Speed == _WAVE_SPEED_Mid)
	{
#if 0

		if (bZone == 0)
		{
			if (b3WaitOne)
			{
				for (ITempB06 = 0; ITempB06 < sizeof(Wave_MidCorrection_table); ITempB06++)
				{
					if (LED_Wave.Step == Wave_MidCorrection_table[ITempB06])
					{
						b3WaitOne = 0;
						LED_Wave.Step--;                // keep current step once
						return TRUE;                    // return don't change to next frame
					}
				}

				if (LED_Wave.Step == 24)                //
				{
					if (LED_Wave.Duration < 5)
					{
						b3WaitOne = 0;
						LED_Wave.Step--;                    // keep current step once
						return TRUE;                        // return don't change to next frame
					}
					else if (LED_Wave.Duration == 5 && (bLoopCnt % 8 != 0))      // do 7/8
					{
						b3WaitOne = 0;
						LED_Wave.Step--;                    // keep current step once
						return TRUE;                        // return don't change to next frame
					}
				}
			}
		}
		else if (!b3WaitOne)
		{
			return TRUE;
		}

#else
		LED_Wave.Step--;                // keep current step once
		return TRUE;                    // return don't change to next frame
#endif
	}
	else if (LED_Wave.Speed == _WAVE_SPEED_Fast)
	{
#if 0

		if (bZone == 0)
		{
			if (b3WaitOne)
			{
				for (ITempB06 = 0; ITempB06 < sizeof(Wave_FastCorrection_table); ITempB06++)
				{
					if (LED_Wave.Step == Wave_FastCorrection_table[ITempB06])
					{
						b3WaitOne = 0;
						LED_Wave.Step++;                // extra add one step
						ITempB05 = 2;                   // increase step value x 2
						return FALSE;                   // return don't change to next frame
					}
				}

				if ((bLoopCnt % 2 == 0) && LED_Wave.Step == 16 &&  LED_Wave.Duration == 3)
					if (LED_Wave.Step == 16)
					{
						if (LED_Wave.Duration == 3 && (bLoopCnt % 2 == 0))
						{
							b3WaitOne = 0;
							LED_Wave.Step++;                    // extra add one step
							ITempB05 = 2;                       // increase step value x 2
							return FALSE;                       // return don't change to next frame
						}
					}

				if (LED_Wave.Duration < 3 && (bLoopCnt >= 19))   // every 10loop to increase 3 step( 1oop have 6 duration)
				{
					b3WaitOne = 0;
					bLoopCnt = 0;
					LED_Wave.Step++;                    // extra add one step
					ITempB05 = 2;                       // increase step value x 2
					return FALSE;                       // return don't change to next frame
				}
			}
		}
		else if (!b3WaitOne)
		{
			ITempB05 = 2;                               // increase step value x 2
			return FALSE;
		}

#endif
		LED_Wave.Step++;                // extra add one step
		ITempB05 = 2;                   // increase step value x 2
		return FALSE;                   // return don't change to next frame
	}

	//b3WaitOne = 1;
	return FALSE;
}

/**
 * @brief Handles the wave starry LED effect for a specific zone.
 *
 * This function calculates and updates the RGB color values for a given LED zone
 * based on the current wave effect parameters. It supports both initialization
 * (Step 0) and incremental color transitions with directional wave movement.
 *
 * @param bZone The LED zone index to process (0-based zone identifier)
 *
 * @details
 * - On Step 0: Initializes RGB values from the Wave_4Zone_Pattern array
 * - On subsequent steps: Calculates new RGB values based on:
 *   - Current WavePattern values for the zone
 *   - Wave direction (_WAVE_to_Down or upward)
 *   - Wave speed and increment/decrement patterns
 *   - Stop condition checked via WaveStopOnce()
 *
 * @note Uses global variables:
 * - LED_Wave: Contains Step, Direct, and Speed parameters
 * - ITempB01-05: Temporary variables for R, G, B calculations and indexing
 * - WavePattern: Array storing current RGB values per zone
 * - Wave_4Zone_Pattern, Wave_Incre_Decre, Wave_Reverse_Incre_Decre: Lookup tables
 *
 */
void DealWaveStarry(BYTE bZone)
{
	if (LED_Wave.Step == 0)
	{
		ITempB01 = Wave_4Zone_Pattern[ITempB04][0]; //R
		ITempB02 = Wave_4Zone_Pattern[ITempB04][1]; //G
		ITempB03 = Wave_4Zone_Pattern[ITempB04][2]; //B
	}
	else
	{
		ITempB01 = WavePattern[bZone].bRed;
		ITempB02 = WavePattern[bZone].bGreen;
		ITempB03 = WavePattern[bZone].bBlue;

		if (!WaveStopOnce(bZone))
		{
			if (LED_Wave.Direct == _WAVE_to_Down)
			{
				ITempB01 += Wave_Reverse_Incre_Decre[ITempB04][0]*LED_Wave.Speed*ITempB05; //R
				ITempB02 += Wave_Reverse_Incre_Decre[ITempB04][1]*LED_Wave.Speed*ITempB05; //G
				ITempB03 += Wave_Reverse_Incre_Decre[ITempB04][2]*LED_Wave.Speed*ITempB05; //B
			}
			else
			{
				ITempB01 += Wave_Incre_Decre[ITempB04][0]*LED_Wave.Speed*ITempB05; //R
				ITempB02 += Wave_Incre_Decre[ITempB04][1]*LED_Wave.Speed*ITempB05; //G
				ITempB03 += Wave_Incre_Decre[ITempB04][2]*LED_Wave.Speed*ITempB05; //B
			}
		}
	}

	WavePattern[bZone].bRed = ITempB01;                    //R
	WavePattern[bZone].bGreen = ITempB02;                  //G
	WavePattern[bZone].bBlue = ITempB03;                   //B
}

/**
 * @brief Retrieves and sets the next custom color pattern for the LED wave effect.
 *
 * This function cycles through available custom patterns (indices 0-3) to find the next
 * valid pattern with non-zero RGB values. If the LED_Wave is configured for custom colors,
 * it updates the LED_Wave color settings with the selected custom pattern's RGB values.
 *
 * The function will:
 * - Check if custom color mode is enabled for LED_Wave
 * - Iterate through up to 4 custom pattern slots
 * - Select the first pattern with at least one non-zero RGB component
 * - Update LED_Wave's RGB color values with the selected pattern
 *
 * @note CustomPtnIdx is incremented and wrapped around using modulo 4 operation
 * @note If no valid custom pattern is found after checking all 4 slots, the last
 *       checked pattern will be used regardless of its values
 *
 * @pre CustomPtnIdx should be initialized before first call
 * @pre LedZone array must contain valid RGB data for indices 0-3
 *
 * @post LED_Wave.Color is updated with the selected custom pattern's RGB values
 * @post CustomPtnIdx points to the currently selected custom pattern
 */
void GetCustomPattern(void)
{
	BYTE bb;

	if (IsColorCustom(LED_Wave))
	{
		for (bb=0; bb<4; bb++)
		{
			CustomPtnIdx++;
			CustomPtnIdx %= 4;      // only custom 1~4

			if (LedZone[CustomPtnIdx].bRed !=0 ||
					LedZone[CustomPtnIdx].bGreen !=0 ||
					LedZone[CustomPtnIdx].bBlue !=0)
			{
				break;                          // custom pattern set, break loop
			}
		}

		LED_Wave.Color.bRed = LedZone[CustomPtnIdx].bRed;       // will be displayed red value
		LED_Wave.Color.bGreen = LedZone[CustomPtnIdx].bGreen;   // will be displayed Green value
		LED_Wave.Color.bBlue = LedZone[CustomPtnIdx].bBlue; // will be displayed Blue value
	}
}

/**
 * @brief Hook function to handle custom duration for LED wave effects
 *
 * This function manages custom RGB pattern loading at specific duration points
 * for different wave directions. It intercepts and modifies the duration counter
 * to control when custom patterns are applied.
 *
 * @details The function handles four wave directions:
 * - _WAVE_to_Right: Loads custom pattern at duration 5 and resets to 0
 * - _WAVE_to_Left: Loads custom pattern at duration 2 and skips to 3
 * - _WAVE_to_FadeOut: Loads custom pattern at duration 2 and skips to 5
 * - _WAVE_to_FadeIn: Loads custom pattern at duration 3+ and resets to 0
 *
 * @note This function only executes when the LED_Wave effect is in custom color mode
 * @warning Modifies LED_Wave.Duration to bypass certain duration values
 */
void HookCustomDruation(void)
{
	if (IsColorCustom(LED_Wave))
	{
		switch (LED_Wave.Direct)
		{
		case _WAVE_to_Right:
			if (LED_Wave.Duration >= 5)
			{
				GetCustomPattern();                     // get new custom RGB pattern
				LED_Wave.Duration = 0;                  // bypass dutrion 5
			}

			break;

		case _WAVE_to_Left:
			if (LED_Wave.Duration == 2)
			{
				GetCustomPattern();                     // get new custom RGB pattern
				LED_Wave.Duration = 3;                  // bypass dutrion 2
			}

			break;

		case _WAVE_to_FadeOut:
			if (LED_Wave.Duration == 2)
			{
				GetCustomPattern();                     // get new custom RGB pattern
				LED_Wave.Duration = 5;                  // bypass dutrion 2,3,4
			}

			break;

		case _WAVE_to_FadeIn:
			if (LED_Wave.Duration >= 3)
			{
				GetCustomPattern();                     // get new custom RGB pattern
				LED_Wave.Duration = 0;                  // bypass dutrion 3,4,5
			}

			break;
		}

		//        if( (LED_Wave.Direct == _WAVE_to_FadeOut) || (LED_Wave.Direct == _WAVE_to_FadeIn) )
		//        {
		//            if( LED_Wave.Duration >= 3 )
		//                LED_Wave.Duration = CWave_Max_Stage;              // bypass dutrion 3,4,5
		//        }
		//        else
		//        {
		//        }
	}
}

/**
 * @brief Handles custom wave LED effect for a specific zone
 *
 * This function calculates RGB color values for a wave animation effect based on the current
 * state (ITempB04) and step position (LED_Wave.Step). The wave effect creates a smooth
 * transition by gradually lighting up and dimming down LEDs.
 *
 * @param bZone The LED zone index to apply the wave effect to
 *
 * @details The function operates in three states:
 *          - State 0: Light up phase - Colors increase proportionally from 0 to target color
 *          - State 1: Light down phase - Colors decrease proportionally from target to 0
 *          - Default: Dark phase - All colors set to 0
 *
 *          Uses global variables:
 *          - ITempB04: Current wave animation state
 *          - ITempB05: Maximum step count for normalization
 *          - ITempB01-03: Temporary RGB calculation results
 *          - LED_Wave.Step: Current step in the animation
 *          - LED_Wave.Color: Target RGB color values
 *          - WavePattern[]: Output array storing calculated RGB values per zone
 */
void DealWaveCustom(BYTE bZone)
{
	switch (ITempB04)           // current state
	{
	case 0:                 // stage 0 , light up
		ITempB01 = LED_Wave.Color.bRed * LED_Wave.Step / ITempB05;
		ITempB02 = LED_Wave.Color.bGreen * LED_Wave.Step / ITempB05;
		ITempB03 = LED_Wave.Color.bBlue * LED_Wave.Step / ITempB05;
		break;

	case 1:                 // stage 0 , light down
		ITempB01 = LED_Wave.Color.bRed * (ITempB05 - LED_Wave.Step) / ITempB05;
		ITempB02 = LED_Wave.Color.bGreen * (ITempB05 - LED_Wave.Step) / ITempB05;
		ITempB03 = LED_Wave.Color.bBlue * (ITempB05 - LED_Wave.Step) / ITempB05;
		break;

	default:                // other stage will be dark the LED
		ITempB01 = 0;
		ITempB02 = 0;
		ITempB03 = 0;
		break;
	}

	WavePattern[bZone].bRed = ITempB01;                    //R
	WavePattern[bZone].bGreen = ITempB02;                  //G
	WavePattern[bZone].bBlue = ITempB03;                   //B
}

/**
 * @brief Monitors and validates Wave mode settings for per-key lighting effects.
 *
 * This function checks if the current lighting configuration matches the Wave effect
 * requirements by validating multiple parameters in sequence:
 * 1. Effect mode - Verifies if Perkey_Wave mode is active and brightness is non-zero
 * 2. Theme mode - Validates against supported themes (Volcano, Jungle, Ocean, Galaxy)
 * 3. Speed synchronization - Checks if speed is set to UnSyncSpeed
 * 4. Direction - Validates wave direction (Left or Right)
 *
 * @note Sets global variable b9UnSyncMatch to TRUE if all conditions match, FALSE otherwise.
 * @note Custom single and multi-color themes are recognized but not processed.
 *
 * @return void
 */
void WaveModeMonitorWithPerkey(void)
{
	BYTE bMatch = FALSE;

	// step 1: effect mode check
	if (OGH_LightingEffect == Perkey_Wave && LightBrightness != 0)  // perkey animation mode
	{
		// step 2: theme check
		switch (OGH_ShowMode)               // perkey theme mode
		{
		case Perkey_Custom_Single:  // 0: custom single color
			break;

		case Perkey_Custom_Mutil:   // 1: custom mutil color
			break;

		case Perkey_Theme_Voicano:  // 2: theme Volcano
			if (IsThemeVolcano(LED_Wave))
			{
				bMatch = TRUE;
			}

			break;

		case Perkey_Theme_Jungle:   // 3: theme jungle
			if (IsThemeForest(LED_Wave))
			{
				bMatch = TRUE;
			}

			break;

		case Perkey_Theme_Ocean:    // 4: theme ocean
			if (IsThemeOcean(LED_Wave))
			{
				bMatch = TRUE;
			}

			break;

		case Perkey_Theme_Galaxxy:  // 5: theme galaxy
			if (IsThemeStarry(LED_Wave))
			{
				bMatch = TRUE;
			}

			break;
		}

		if (bMatch)
		{
			// step 3: Speed check
			if (OGH_Speed == UnSyncSpeed)           // perkey speed compare with LBar speed
			{
				// step 4: direction check
				switch (OGH_Direction)              // prekey direction mode
				{
				case Perkey_Direct_Right:           // about 3, Left to right
					if (LED_Wave.Direct == _WAVE_to_Right)
					{
						b9UnSyncMatch = TRUE;
						return;
					}

					break;

				case Perkey_Direct_Left:            // about 2, right to left
					if (LED_Wave.Direct == _WAVE_to_Left)
					{
						b9UnSyncMatch = TRUE;
						return;
					}

					break;

				default:
					break;
				}
			}
		}
	}

	b9UnSyncMatch = FALSE;
}

/**
 * @brief Manages unsynchronized wave LED effect execution in Line 7 mode.
 *
 * This function monitors the synchronization state between per-key and light bar modes
 * for wave effects. When synchronized, it runs Line 7 control mode with a fixed speed.
 * When desynchronized, it switches back to EC (Embedded Controller) control mode with
 * the original unsynchronized speed settings.
 *
 * @return TRUE if running in Line 7 control mode (synchronized per-key mode)
 * @return FALSE if running in EC control mode (unsynchronized mode)
 *
 * @note The function uses global flags b9UnSyncMatch and b10UnSyncMatchRun to track
 *       synchronization state transitions.
 * @note Line 7 speed is fixed at 2 units (20ms when multiplied by 10ms base).
 */
BYTE UnSyncWaveRunInLine7(void)
{
	WaveModeMonitorWithPerkey();        // compare Perkey and LBar mode state

	if (b9UnSyncMatch)                  // at unsync mode equal perkey mode?
	{
		b10UnSyncMatchRun = 1;           // unsync running line 7
		Led_Sync_Speed = 2;             // line 7 speed as 2*10ms = 20ms
		WithPerkeySync_Service();       // display line 7
		return TRUE;                    // runing line 7 control mode
	}
	else if (b10UnSyncMatchRun)
	{
		LED_Wave.Speed = UnSyncSpeed;   // recovery the OGH speed config
		Wave_3_Init();                  // unsync running EC strategy
	}

	return FALSE;                       // running EC control mode
}

/**
 * @brief Initializes the Wave 3 LED effect mode.
 *
 * This function sets up the initial state for Wave 3 LED effect including:
 * - Resets unsynchronized matching run flag and speed tracking
 * - Configures wave speed parameters via OGH/app settings
 * - Initializes step counter, custom pattern index, and loop counter
 * - Sets default wait state and debug type for volcano/jungle/ocean effects
 * - Validates and sets wave direction (defaults to right if invalid)
 * - Performs direction change initialization
 * - Sets the LED mode flag to Wave mode
 *
 * The function is called periodically at 10ms intervals divided by 3.
 *
 * @note Valid wave directions are between _WAVE_to_Right and _WAVE_to_Down
 * @note Default wave direction is _WAVE_to_Right (left to right)
 * @note Wave_Debug_Type is set to 2 for volcano/jungle/ocean effects
 */
void Wave_3_Init(void)              // 10ms / 3
{
	b10UnSyncMatchRun = 0;                   // unsync running EC strategy
	UnSyncSpeed = LED_Wave.Speed;           // to record speed	/* 0x203A */
	//WaveModeMonitorWithPerkey();            //
	Setup_Wave_Speed();                     // setup speed by OGH /app
	LED_Wave.Step = 0;                      //
	CustomPtnIdx = 0;                       // init at custom first pattern
	bLoopCnt = 0;                           //
	b3WaitOne = 1;                         // default waiting one step or Double the color level
	Wave_Debug_Type = 2;                    // volcano/jungle/ocean set effect 2

	if ((LED_Wave.Direct < _WAVE_to_Right) || (LED_Wave.Direct > _WAVE_to_Down))
	{
		LED_Wave.Direct = _WAVE_to_Right;    // left to right
	}

	WaveDirectionChangeInit();              //
	// Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode3_Wave;
}

/**
 * @brief Wave LED effect service routine, called every 10ms/3 (~3.33ms)
 *
 * This function implements the Wave LED effect animation by:
 * - Managing animation step progression and duration tracking
 * - Handling different wave themes (3-zone themes like Volcano/Forest/Ocean,
 *   Starry theme, and custom color themes)
 * - Updating LED colors for all LEDs based on current wave stage
 * - Supporting synchronized and unsynchronized per-key animations
 *
 * The function cycles through animation stages, incrementing duration counters
 * and resetting when max stages are reached. Different themes use different
 * maximum stage counts (CWave_Max_3Zone_Stage, CWave_Max_Specical_Stage, or
 * CWave_Max_Stage).
 *
 * For each LED, the function:
 * 1. Determines the current wave stage for that LED
 * 2. Calculates RGB values based on the active theme
 * 3. Writes the RGB data to the LED driver buffer
 *
 * @note This is part of the OMEN LED control system
 * @note Requires LED_Wave global state structure to be properly initialized
 */
void Wave_3_Service(void)              // 10ms / 3
{
	BYTE i;

	if (UnSyncWaveRunInLine7()) { return; }     // display at line7 mode, return;

	// if( FgUnSyncWithPerkey && LED_Wave.Duration >= 11 )     // 0x0DF8.6 = 1 to do unsync chase perkey
	// {
	//     Perkey_GetVirtualKey7Row();                     // get line7 data to sync with perkey
	//     if( LedZone[3].bGreen || LedZone[3].bRed || LedZone[3].bBlue )
	//     {
	//         return;
	//     }
	//     if( LedZone[0].bGreen==0 && LedZone[0].bRed==0 && LedZone[0].bBlue==0 )
	//     {
	//         return;
	//     }
	//     LED_Wave.Duration = 0;
	//     LED_Wave.Step = 0;
	// }
	LED_Wave.Step++;
	ITempB05 = GetWaveTotalStep();                  // total step

	if (LED_Wave.Step >= ITempB05)
	{
		LED_Wave.Duration++;
		HookCustomDruation();

		if (Is3MajorTheme(LED_Wave))    // 2: Volcano 3: Forest 4: Ocean
		{
			if (Wave_Debug_Type != 0)
			{
				i = CWave_Max_Specical_Stage;
			}
			else
			{
				i = CWave_Max_3Zone_Stage;
			}
		}
		else
		{
			i = CWave_Max_Stage;
		}

		if (LED_Wave.Duration >= i)
		{
			LED_Wave.Duration = 0;
			bLoopCnt++;
		}

		LED_Wave.Step = 0;
	}

	for (i=0; i<_ALL_LEDs; i++)						//PWM0 ~ PWM14
	{
		ITempB04 = GetWaveLedStag(i);               // get theme stage

		if (Is3MajorTheme(LED_Wave))    // 2: Volcano 3: Forest 4: Ocean
		{
			if (Wave_Debug_Type == 2)
			{
				DealWaveTheme(i);    // 2 zone effect
			}
			else if (Wave_Debug_Type == 1)
			{
				DealWaveTheme2(i);    // two in 1 zone effect
			}
			else
			{
				DealWaveTheme(i);
			}
		}
		else if (IsColorCustom(LED_Wave))
		{
			DealWaveCustom(i);
		}
		else// if( IsThemeStarry(LED_Wave) )                                  // 5: starry
		{
			DealWaveStarry(i);
		}

		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = ITempB01;              // R
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = ITempB02;              // G
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = ITempB03;              // B
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef WavePattern          // LedPattern      // 00180 ~ 0018E for temp LED buffer

#endif
