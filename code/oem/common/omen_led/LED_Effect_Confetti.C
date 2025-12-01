/*
 * Copyright (c) Quanta Computer Inc. All Rights Reserved.
 *
 * This file contains proprietary code for keyboard backlight confetti effect implementation.
 * For more details about the keyboard backlight confetti effect, please contact Quanta Computer Inc.
 *
 * Unauthorized copying, modification, distribution, or use of this file, via any medium,
 * is strictly prohibited without the express written permission of Quanta Computer Inc.
 */

#include "..\include.h"

#if (HP_4ZONE_ANIMATION_26C1)


#define LED_Confetti            LED_Zoom            // 0x0120 ~ 0x0127, share with zoom variables
// sLED_ZONE   Color;          // 0-2
// BYTE        Speed;          // 3
// BYTE        Step;           // 4
// BYTE        Duration;       // 5
// BYTE        PattLen;        // 6
// BYTE        Direct;         // 7
//#define ConfettiColor   LED_Confetti.Duration // 0x0125   Zone1: bit 1, 0, Z2: bit3, 2, Z3: bit 5, 4, Z4: bit 7, 6
#define ConfettiColor   LED_Confetti.Duration   // 0x0125   Zone1: bit 0~3, Zone2: bit 4~7
#define ConfettiColor2  LED_Confetti.PattLen    // 0x0126   Zone3: bit 0~3, Zone4: bit 4~7
#define Confetti_x      LED_Star_x          // 0x0149 ~ 0x014C, bit0-6 for counter, bit7 for direction 0:up, 1: down

const BYTE Confetti_Pattern[][3] =
{
	//  Red         Green       Blue
	{255-20, 0, 0          },
	{0, 255-90, 0          },
	{0, 0, 255-80     },
	{ (255-20)/2, (255-90)/2, 0          },
	{ 0, (255-90)/2, (255-80)/2 },
	{ (255-20)/2, (255-90)/2, 0          },
};

/**
 * @brief Configures the speed parameter for the LED confetti effect.
 *
 * This function maps the speed setting (0-2) to actual speed values used
 * by the confetti LED effect. The speed values determine the animation rate.
 *
 * Speed mappings:
 * - 0: Slow speed (maps to 7)
 * - 1: Middle speed (maps to 11)
 * - 2: Quick speed (maps to 21)
 * - Default: Falls back to slow speed (7)
 *
 * @note Modifies the global LED_Confetti.Speed variable directly.
 * @note Any invalid speed value will default to slow speed (7).
 */
void Setup_Confetti_Speed(void)
{
	switch (LED_Confetti.Speed)
	{
	case 0:                     // slow speed
		LED_Confetti.Speed = 7;
		break;

	case 1:                     // middle speed
		LED_Confetti.Speed = 11;
		break;

	case 2:                     // quick speed
		LED_Confetti.Speed = 21;
		break;

	default:
		LED_Confetti.Speed = 7;    // other for middle speed
	}
}

/**
 * @brief Calculates the total number of steps for the confetti LED effect based on speed setting.
 *
 * This function determines the total step count for the confetti animation cycle.
 * The step count is inversely proportional to the speed - higher speed values result
 * in fewer total steps, creating a faster animation effect.
 *
 * @return BYTE The total number of steps for the confetti effect:
 *         - Returns 127 (maximum steps) when speed is 0 or 1 (slowest animation)
 *         - Returns 128 divided by speed value for other speeds (faster animation with higher speed)
 *
 * @note Speed value of 0 or 1 produces the same result (127 steps)
 * @note Higher speed values (2-128) will produce proportionally fewer steps
 * @note A speed value of 2 would return 64 steps, speed of 4 returns 32 steps, etc.
 */
BYTE GetConfettiTotalStep(void)
{
	if (LED_Confetti.Speed == 1 || LED_Confetti.Speed == 0)
	{
		return  127;                // return max step 127, from 0 - 127
	}
	else
	{
		return 128/LED_Confetti.Speed; // return total step
	}
}

/**
 * @brief Generates random color patterns and initial counters for four confetti zones.
 *
 * This function initializes the confetti effect by:
 * - Setting random starting positions (counters) for zones 0, 1, 2, and 3
 * - Generating random color patterns for zones 1-2 (stored in ConfettiColor)
 * - Generating random color patterns for zones 3-4 (stored in ConfettiColor2)
 *
 * Color pattern generation logic:
 * - Zone 1 & 3: Random value 0-7, clamped to 0-4 if >= 6
 * - Zone 2 & 4: Random value 0-7 (shifted by 4 bits), clamped to 1-5 if >= 6
 * - Final color is the sum of two zone values
 *
 * Counter initialization:
 * - Zones 0, 1, 2: Random value within [0, max_step)
 * - Zone 3: Reversed random value (max_step - random)
 *
 * @note Uses global variables: ITempB01, ITempB02, ITempB05, Confetti_x[],
 *       ConfettiColor, ConfettiColor2
 * @note Depends on GetConfettiTotalStep() to determine maximum step count
 * @see GetConfettiTotalStep()
 */
void GeneratorZoneX_Pattern()
{
	ITempB05 = GetConfettiTotalStep();  // get max step
	Confetti_x[0].byte = rand() % ITempB05; // random to get start counter
	ITempB01 = rand() & 0x07;               // zone1: init the color pattern by random

	if (ITempB01 >= 6)                      // if over 6 colors
	{
		ITempB01 = (rand() & 0x03) + (rand() & 0x01);    // random to 0-4
	}

	ITempB02 = (rand() & 0x70);               // zone2: init the color pattern by random
	Confetti_x[2].byte = rand() % ITempB05; // random to get start counter

	if (ITempB02 >= 0x60)                   // if over 6 colors
	{
		ITempB02 = (rand() & 0x30) + (rand() & 0x10) + 1;    // random to 1-5
	}

	ConfettiColor = ITempB01+ITempB02;
	// generator zone3/4 pattern color
	ITempB01 = rand() & 0x07;               // zone3: init the color pattern by random

	if (ITempB01 >= 6)                      // if over 6 colors
	{
		ITempB01 = (rand() & 0x03) + (rand() & 0x01);     // random to 0-4
	}

	ITempB02 = rand() & 0x70;               // zone4: init the color pattern by random
	Confetti_x[3].byte = ITempB05 - (rand() % ITempB05); // random to get start counter

	if (ITempB02 >= 0x60)                   // if over 6 colors
	{
		ITempB02 = (rand() & 0x30) + (rand() & 0x10) + 1;    // random to 1-5
	}

	ConfettiColor2 = ITempB01+ITempB02;     // init the color pattern by random
	Confetti_x[1].byte = rand() % ITempB05; // random to get start counter
}

/**
 * @brief Adjusts a color value towards a target color value with a specified step.
 *
 * This function gradually transitions a current color component value towards a target
 * color component value by calculating the difference and applying a step-based adjustment.
 * The adjustment is scaled by dividing by ITempB05.
 *
 * @param bCurColor The current color component value (0-255).
 * @param bTagetColor The target color component value (0-255) to transition towards.
 * @param bStep The step value used to calculate the rate of transition (0-ITempB05).
 *              Higher values result in faster transitions.
 *
 * @return BYTE The adjusted color component value, moved closer to the target by
 *              an amount proportional to bStep/ITempB05.
 *
 * @note The function works bidirectionally - it increases bCurColor if below target,
 *       and decreases it if above target.
 * @note ITempB05 is used as a divisor for scaling the adjustment step.
 */
BYTE AdjustmentConfettiColor(BYTE bCurColor, BYTE bTagetColor, BYTE bStep)
{
	BYTE bColor;

	if (bCurColor <= bTagetColor)
	{
		bColor = (bTagetColor - bCurColor) * bStep / ITempB05;
		return bCurColor + bColor;
	}
	else
	{
		bColor = (bCurColor - bTagetColor) * bStep / ITempB05;
		return bCurColor - bColor;
	}
}

/**
 * @brief Retrieves the current color stage for a specified LED zone in the confetti effect.
 *
 * This function extracts a 4-bit color stage value from packed byte variables
 * (ConfettiColor and ConfettiColor2) based on the zone index. Each byte stores
 * color stage information for two zones using nibbles (4-bit segments).
 *
 * @param bZone The zone index (0-3) for which to retrieve the color stage.
 *              - Zone 0: Uses bits 0-3 of ConfettiColor
 *              - Zone 1: Uses bits 4-7 of ConfettiColor
 *              - Zone 2: Uses bits 0-3 of ConfettiColor2
 *              - Zone 3: Uses bits 4-7 of ConfettiColor2
 *
 * @return A 4-bit value (0x0-0xF) representing the current color stage for the zone.
 *         Returns bits 0-3 of ConfettiColor as default for invalid zone indices.
 */
BYTE GetCurrentZoneColorStage(BYTE bZone)
{
	switch (bZone)
	{
	case 0:             // zone 1
		return  ConfettiColor & 0xf;                // bit 0 ~ 3

	case 1:             // zone 2
		return (ConfettiColor>>4) & 0xf;            // bit 4 ~ 7

	case 2:             // zone 3
		return  ConfettiColor2 & 0xf;               // bit 0 ~ 3

	case 3:             // zone 4
		return (ConfettiColor2 >> 4) & 0xf;         // bit 4 ~ 7
	}

	return  ConfettiColor & 0xf;                        // default bit0~3
}

/**
 * @brief Stores the current color stage for a specific LED zone in the confetti effect.
 *
 * This function updates the color stage information for one of four zones by packing
 * the stage value into specific nibbles (4-bit sections) of two global variables:
 * ConfettiColor and ConfettiColor2. Each zone's stage is stored in a 4-bit field.
 *
 * @param bZone The zone identifier (0-3):
 *              - 0: Zone 1 (stored in lower nibble of ConfettiColor, bits 0-3)
 *              - 1: Zone 2 (stored in upper nibble of ConfettiColor, bits 4-7)
 *              - 2: Zone 3 (stored in lower nibble of ConfettiColor2, bits 0-3)
 *              - 3: Zone 4 (stored in upper nibble of ConfettiColor2, bits 4-7)
 * @param bStage The color stage value to store (typically 0-15 for 4-bit storage)
 *
 * @note This function modifies global variables ConfettiColor and ConfettiColor2.
 * @note Only the lower 4 bits of bStage are used when stored in lower nibbles.
 */
void StoreCurrentZoneColorStage(BYTE bZone, BYTE bStage)
{
	switch (bZone)
	{
	case 0:             // zone 1
		ConfettiColor = (ConfettiColor & 0xf0) + bStage;              // bit 0 ~ 3
		break;

	case 1:             // zone 2
		ConfettiColor = (ConfettiColor & 0x0f) + (bStage << 4);       // bit 4 ~ 7
		break;

	case 2:             // zone 3
		ConfettiColor2 = (ConfettiColor2 & 0xf0) + bStage;            // bit 0 ~ 3
		break;

	case 3:             // zone 4
		ConfettiColor2 = (ConfettiColor2 & 0x0f) + (bStage << 4);     // bit 4 ~ 7
		break;
	}
}

/**
 * @brief Applies a confetti lighting effect to a specified LED zone with smooth color transitions.
 *
 * This function creates a dynamic confetti effect by transitioning between predefined color patterns.
 * It interpolates between the current and next color pattern based on a counter, creating smooth
 * color animations. The RGB values are adjusted with base offsets to enhance visibility.
 *
 * @param bZone The LED zone index to apply the confetti effect to
 * @param Confet Pointer to a strStarVar structure containing the animation state (counter)
 *
 * @note The function cycles through up to 6 predefined color patterns from Confetti_Pattern array
 * @note Base color offsets: Red +20, Green +90, Blue +80
 * @note Uses global variables: ITempB03, ITempB04, ITempB05, LED_Confetti, SMB_LedD_WrDATA
 * @note The counter in Confet->field.Count is incremented each call and resets when reaching ITempB05
 * @note Final RGB values are written to SMB_LedD_WrDATA array using LED_Array_Table lookup
 */
void ConfettiZone(BYTE bZone, strStarVar *Confet)
{
	ITempB04 = GetCurrentZoneColorStage(bZone);        // get color index,
	ITempB03 = (ITempB04+1)&0x0f;                       // next pattern

	if (ITempB03 >= 6) { ITempB03 = 0; }                // max 6 patterns

	Confet->field.Count++;                                // increment counter by 1
	LED_Confetti.Color.bRed = 20+AdjustmentConfettiColor(Confetti_Pattern[ITempB04][0], Confetti_Pattern[ITempB03][0],Confet->field.Count);
	// if( ITempB04 == 0 ) LED_Confetti.Color.bRed += 20;
	LED_Confetti.Color.bGreen = 90+AdjustmentConfettiColor(Confetti_Pattern[ITempB04][1], Confetti_Pattern[ITempB03][1],Confet->field.Count);
	// if( ITempB04 == 1 ) LED_Confetti.Color.bGreen += 90;
	LED_Confetti.Color.bBlue = 80+AdjustmentConfettiColor(Confetti_Pattern[ITempB04][2], Confetti_Pattern[ITempB03][2],Confet->field.Count);

	// if( ITempB04 == 2 ) LED_Confetti.Color.bBlue += 80;
	if (Confet->field.Count >= ITempB05)
	{
		Confet->field.Count = 0;
		StoreCurrentZoneColorStage(bZone, ITempB03);        // update stage
	}

	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][0]] = LED_Confetti.Color.bRed;   //R
	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][1]] = LED_Confetti.Color.bGreen; //G
	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][2]] = LED_Confetti.Color.bBlue;  //B
}

/**
 * @brief Initializes the Confetti LED effect mode.
 *
 * This function sets up the Confetti LED effect by configuring the speed settings,
 * generating the zone pattern, and setting the appropriate LED mode flag.
 * The function is called when the Confetti effect (mode 14) needs to be initialized.
 *
 * @note The maximum brightness setting is commented out and not currently applied.
 * @note Speed settings are configured through OGH (OMEN Gaming Hub) or App.
 */
void Confetti_Init()            // 14
{
	Setup_Confetti_Speed();                     // setup by OGH / App
	GeneratorZoneX_Pattern();
	// Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode_Confetti;
}

/**
 * @brief Service routine for the Confetti LED effect
 *
 * This function is called every 10ms but executes the confetti animation at
 * approximately 40ms intervals (25 fps) by checking the Led_Main_TimeBase modulo 4.
 *
 * The function processes four separate confetti zones, updates their positions,
 * and loads the resulting LED data into the driver IC.
 *
 * @note This function should be called from a 10ms timer interrupt or periodic task
 * @note The actual execution rate is ~25 fps (every 40ms)
 *
 */
void Confetti_Service()         // 10ms     // 14
{
	if (Led_Main_TimeBase % 4)	                // about 40ms, as 25 fps
	{
		return;
	}

	Led_Main_TimeBase = 0;
	ITempB05 = GetConfettiTotalStep();
	ConfettiZone(0, &Confetti_x[0]);          // processing zone 1
	ConfettiZone(1, &Confetti_x[1]);          // processing zone 2
	ConfettiZone(2, &Confetti_x[2]);          // processing zone 3
	ConfettiZone(3, &Confetti_x[3]);          // processing zone 4
	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef LED_Confetti             // LED_Zoom            // share with zoom variables
#undef ConfettiColor            // LED_Confetti.Duration   // 0x0125   Zone1: bit 0~3, Zone2: bit 4~7
#undef ConfettiColor2           // LED_Confetti.PattLen    // 0x0126   Zone3: bit 0~3, Zone4: bit 4~7
#undef Confetti_x               // LED_Star_x          // 0x0149 ~ 0x014C, bit0-6 for counter, bit7 for direction 0:up, 1: down

#endif
