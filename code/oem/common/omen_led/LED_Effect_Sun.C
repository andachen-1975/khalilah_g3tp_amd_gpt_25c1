/*
 * Copyright (c) Quanta Computer Inc. All rights reserved.
 *
 * LED_Effect_Sun.C
 *
 * This file implements the keyboard backlight "Sunlight" LED effect.
 * The Sunlight effect creates a smooth, cyclical color transition across
 * four LED zones, simulating the natural progression of sunlight throughout
 * the day. Each zone independently transitions through predefined color
 * patterns at configurable speeds.
 *
 * Key Features:
 * - Multi-zone support (4 independent LED zones)
 * - Configurable animation speed (slow/medium/fast)
 * - Smooth color interpolation between patterns
 * - Randomized initial zone states for natural variation
 * - Frame-rate controlled rendering (25 fps)
 *
 * Technical Implementation:
 * - Color patterns cycle through warm/cool transitions
 * - Linear interpolation for smooth color blending
 * - Optimized for 10ms tick-based systems
 * - Memory-efficient zone state management
 *
 * For more details on keyboard backlight effects and LED control,
 * please contact Quanta Computer Inc.
 */
#include "..\include.h"

#if (HP_4ZONE_ANIMATION_26C1)


#define LED_Sunlight        LED_Zoom            // 0x0120 ~ 0x0127, share with zoom variables
// sLED_ZONE   Color;          // 0-2
// BYTE        Speed;          // 3
// BYTE        Step;           // 4
// BYTE        Duration;       // 5
// BYTE        PattLen;        // 6
// BYTE        Direct;         // 7
#define SunlightColor   LED_Sunlight.PattLen // 0x0126   Zone1: bit 1, 0, Z2: bit3, 2, Z3: bit 5, 4, Z4: bit 7, 6 
#define Sunlight_Zx     LED_Star_x           // 0x0149 ~ 0x014C, bit0-6 for counter, bit7 for direction 0:up, 1: down

const BYTE Sunlight_Pattern[4][3] =
{
	{0xFA, 0x0A, 0x0A},
	{0xFA, 0x28, 0x0A},
	{0xFA, 0x46, 0x0A},
	{0xFA, 0x5A, 0x0A},
};

/**
 * @brief Configures the sunlight LED effect speed based on the current speed setting.
 *
 * This function translates the user-defined speed level (0-2) into an internal
 * speed value used by the sunlight LED effect. The mapping is as follows:
 * - Speed 0 (slow): Sets internal speed to 2
 * - Speed 1 (middle): Sets internal speed to 3
 * - Speed 2 (quick): Sets internal speed to 5
 * - Any other value defaults to 2 (slow speed)
 *
 * @note Modifies the LED_Sunlight.Speed global variable in-place.
 * @note Higher internal speed values result in faster LED animation.
 */
void Setup_Sunlight_Speed(void)
{
	switch (LED_Sunlight.Speed)
	{
	case 0:                     // slow speed
		LED_Sunlight.Speed = 2;
		break;

	case 1:                     // middle speed
		LED_Sunlight.Speed = 3;
		break;

	case 2:                     // quick speed
		LED_Sunlight.Speed = 5;
		break;

	default:
		LED_Sunlight.Speed = 2;    // other for middle speed
	}
}

/**
 * @brief Get the total number of steps for the sunlight LED effect animation.
 *
 * Calculates the total animation steps based on the configured speed setting.
 * The step count determines the granularity of the sunlight effect progression.
 *
 * @return BYTE The total number of steps for the animation:
 *              - Returns 127 when Speed is 0 or 1 (maximum steps for slowest/default speed)
 *              - Returns 128/Speed for other speed values (faster speeds = fewer steps)
 *
 * @note Step values range from 0 to the returned total step count
 * @note Higher speed values result in fewer steps and faster animation
 */
BYTE GetSunlightTotalStep(void)
{
	if (LED_Sunlight.Speed == 1 || LED_Sunlight.Speed == 0)
	{
		return  127;                // return max step 127, from 0 - 127
	}
	else
	{
		return 128/LED_Sunlight.Speed; // return total step
	}
}

/**
 * @brief Initializes the sunlight zone pattern with random starting values.
 *
 * This function generates a random sunlight effect pattern by:
 * - Randomizing start counters for different sunlight zones (Sunlight_Zx[0], [2], [1], [3])
 * - Initializing a color pattern value randomly
 * - Ensuring color pattern avoids specific uniform values (0x00, 0x55, 0xAA, 0xFF)
 *   by defaulting to 0xD8 (11011000 in binary) when these values are encountered
 * - Computing the maximum step value and using it to set the final zone counter
 *
 * @note The function relies on ITempB05 as a temporary variable for calculations
 * @note Uses rand() for random number generation, ensure srand() is called before use
 * @note Modifies global variables: Sunlight_Zx[], SunlightColor, and ITempB05
 */
void ProduceSunlightZoneX_Pattern()
{
	Sunlight_Zx[0].byte = rand() % ITempB05; // random to get start counter
	SunlightColor = rand();                       // init the color pattern by random
	Sunlight_Zx[2].byte = rand() % ITempB05; // random to get start counter

	if (SunlightColor == 0x00 || SunlightColor == 0x55 || SunlightColor == 0xAA || SunlightColor == 0xFF)   // 4 zone the same pattern to manual assign pagger
	{
		SunlightColor = 0xD8;       // 11011000
	}

	Sunlight_Zx[1].byte = rand() % ITempB05; // random to get start counter
	ITempB05 = GetSunlightTotalStep();  // get max step
	Sunlight_Zx[3].byte = ITempB05 - ((rand() % ITempB05)); // random to get start counter
}

/**
 * @brief Adjusts a color value gradually towards a target color value based on a step parameter.
 *
 * This function calculates an intermediate color value between the current color and target color
 * by applying a proportional adjustment based on the given step value. The adjustment is normalized
 * using the constant ITempB05.
 *
 * @param bCurColor The current color value (0-255)
 * @param bTagetColor The target color value to transition towards (0-255)
 * @param bStep The step value that determines the rate of transition (0-ITempB05)
 *              When bStep equals ITempB05, the function returns bTagetColor
 *              When bStep equals 0, the function returns bCurColor
 *
 * @return BYTE The adjusted color value between bCurColor and bTagetColor
 *
 * @note The function performs linear interpolation from current to target color
 * @note ITempB05 is used as the normalization factor for the step calculation
 */
BYTE AdjustmentSunlightColor(BYTE bCurColor, BYTE bTagetColor, BYTE bStep)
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
 * @brief Applies a sunlight color effect to a specified LED zone with smooth color transitions
 *
 * This function implements a dynamic sunlight effect by transitioning between predefined color
 * patterns. It extracts the current color pattern for the specified zone, calculates the next
 * pattern, and performs color interpolation based on a counter value.
 *
 * @param bZone The LED zone index to apply the sunlight effect (0-3)
 * @param SunLight Pointer to a star variable structure containing the animation counter
 *                 - field.Count: Animation frame counter, incremented each call
 *
 * @note The function performs the following operations:
 *       1. Extracts 2-bit color index for the specified zone from SunlightColor
 *       2. Determines the next color pattern index (wraps around using modulo 4)
 *       3. Increments the animation counter
 *       4. Interpolates RGB values between current and next patterns using AdjustmentSunlightColor
 *       5. Updates SunlightColor when counter reaches ITempB05 threshold
 *       6. Writes final RGB values to the LED data buffer using zone mapping from LED_Array_Table
 *
 * @warning Depends on global variables: ITempB03, ITempB04, ITempB05, SunlightColor,
 *          LED_Sunlight, SMB_LedD_WrDATA, LED_Array_Table, LedIcType, Sunlight_Pattern
 */
void SunlightZone(BYTE bZone, strStarVar *SunLight)
{
	ITempB04 = (SunlightColor >> (bZone*2)) & 0x03;        // get color index, [0]bit0,1 - [1]bit2,3 - [2]bit4,5 - [3]bit6,7
	ITempB03 = (ITempB04+1)&0x03;                       // next pattern
	SunLight->field.Count++;                                // increment counter by 1
	LED_Sunlight.Color.bRed = AdjustmentSunlightColor(Sunlight_Pattern[ITempB04][0], Sunlight_Pattern[ITempB03][0],SunLight->field.Count);
	LED_Sunlight.Color.bGreen = AdjustmentSunlightColor(Sunlight_Pattern[ITempB04][1], Sunlight_Pattern[ITempB03][1],SunLight->field.Count);
	LED_Sunlight.Color.bBlue = AdjustmentSunlightColor(Sunlight_Pattern[ITempB04][2], Sunlight_Pattern[ITempB03][2],SunLight->field.Count);

	if (SunLight->field.Count >= ITempB05)
	{
		SunLight->field.Count = 0;
		SunlightColor = (SunlightColor & (~(0x03 << (bZone*2)))) + (ITempB03 << (bZone*2));
	}

	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][0]] = LED_Sunlight.Color.bRed;   //R
	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][1]] = LED_Sunlight.Color.bGreen; //G
	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][2]] = LED_Sunlight.Color.bBlue;  //B
}

/**
 * @brief Initializes the sunlight LED effect mode
 *
 * This function sets up the sunlight LED effect by initializing the zone pattern,
 * configuring the sunlight animation speed, and setting the LED mode flag.
 * The speed configuration is determined by OGH (OMEN Gaming Hub) or the application.
 *
 * @note This function should be called every 10ms during operation
 * @note Sets the global LED_Mode_Flag to _Def_Mode_Sun
 *
 */
void Sun_Init()            // 10ms
{
	ProduceSunlightZoneX_Pattern();
	Setup_Sunlight_Speed();                 // setup by OGH/App
	// Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode_Sun;
}

/**
 * @brief Service routine for the Sunlight LED effect, called every 10ms.
 *
 * This function implements a frame-rate limited service routine that processes
 * the Sunlight LED effect at approximately 25 frames per second (every 40ms).
 * It updates all four sunlight zones and loads the LED driver IC with the new data.
 *
 * @note This function should be called at 10ms intervals, but only executes
 *       the main logic every 4th call (40ms) to maintain 25 fps.
 *
 * @details The function performs the following operations:
 *          - Checks the time base to ensure 40ms has elapsed
 *          - Resets the LED main time base counter
 *          - Retrieves the total step count for the sunlight effect
 *          - Processes all four sunlight zones (0-3) sequentially
 *          - Preloads the LED driver IC with the calculated data
 *
 */
void Sun_Service()         // 10ms
{
	if (Led_Main_TimeBase % 4)	                // about 40ms, as 25 fps
	{
		return;
	}

	Led_Main_TimeBase = 0;
	ITempB05 = GetSunlightTotalStep();
	SunlightZone(0, &Sunlight_Zx[0]);          // processing zone 1
	SunlightZone(1, &Sunlight_Zx[1]);          // processing zone 2
	SunlightZone(2, &Sunlight_Zx[2]);          // processing zone 3
	SunlightZone(3, &Sunlight_Zx[3]);          // processing zone 4
	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef LED_Sunlight             // LED_Zoom            // share with zoom variables
#undef SunlightColor            // LED_Sunlight.PattLen // 0x0126   Zone1: bit 1, 0, Z2: bit3, 2, Z3: bit 5, 4, Z4: bit 7, 6 
#undef Sunlight_Zx               // LED_Star_x          // 0x0149 ~ 0x014C, bit0-6 for counter, bit7 for direction 0:up, 1: down

#endif
