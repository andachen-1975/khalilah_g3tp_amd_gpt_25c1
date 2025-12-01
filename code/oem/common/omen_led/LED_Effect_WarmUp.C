/*
 * Copyright (c) Quanta Computer Inc. All rights reserved.
 *
 * LED Warm-Up Effect Implementation
 * Keyboard Backlight Animation
 *
 * This file contains the implementation of LED warm-up effects for keyboard backlighting.
 * It provides initialization and service routines for gradual LED brightness transitions
 * and static white lighting modes.
 */

#include "..\include.h"

#if (HP_4ZONE_ANIMATION_26C1)


#define LED_WarmUp          LED_Zoom            // 0x0120 ~ 0x0127, share with zoom variables
// sLED_ZONE   Color;          // 0-2       // 0x0120 ~ 0x0122
// BYTE        Speed;          // 3         // 0x0123
// BYTE        Step;           // 4         // 0x0124
// BYTE        Duration;       // 5         // 0x0125
// BYTE        PattLen;        // 6         // 0x0126
// BYTE        Direct;         // 7         // 0x0127

#define CMaxWarmupStep      50                 // about 50*40ms = 2S

/**
 * @brief Initializes the Warm Up LED effect
 *
 * This function sets up the initial state for the Warm Up LED animation effect.
 * It configures all four LED zones with default RGB color values, sets the animation
 * speed and direction, and initializes the maximum brightness level.
 *
 * @note This function initializes:
 *       - LedZone[0-3]: Sets RGB values to default keyboard colors
 *       - LED_WarmUp.Speed: Set to 0 (no speed initially)
 *       - LED_WarmUp.Direct: Set to 1 (upward direction)
 *       - Led_Max_Brightness: Set to maximum (0xFF)
 *       - LED_Mode_Flag: Set to Mode 20 (Animation On)
 *
 * @return void
 */
void WarmUp_Init(void)
{
	LedZone[0].bRed = KB_Default_Red_Color;
	LedZone[0].bGreen = KB_Default_Green_Color;
	LedZone[0].bBlue = KB_Default_Blue_Color;
	LedZone[1].bRed = KB_Default_Red_Color;
	LedZone[1].bGreen = KB_Default_Green_Color;
	LedZone[1].bBlue = KB_Default_Blue_Color;
	LedZone[2].bRed = KB_Default_Red_Color;
	LedZone[2].bGreen = KB_Default_Green_Color;
	LedZone[2].bBlue = KB_Default_Blue_Color;
	LedZone[3].bRed = KB_Default_Red_Color;
	LedZone[3].bGreen = KB_Default_Green_Color;
	LedZone[3].bBlue = KB_Default_Blue_Color;
	LED_WarmUp.Speed = 0;                               //
	LED_WarmUp.Direct = 1;                              // 1 for up, 0 for down.
	Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode20_AnimationOn;
}

/**
 * @brief Services the LED warm-up animation effect.
 *
 * This function implements a warm-up animation that gradually brightens and dims
 * the LEDs over time. It runs at approximately 25 frames per second (40ms intervals).
 *
 * The animation consists of two phases:
 * 1. Light up phase: Speed increases from 0 to 10 (brightness increases)
 * 2. Light down phase: Speed decreases from 10 to 0 (brightness decreases)
 *
 * When the animation completes (speed reaches 0 in the down phase), the LED mode
 * is set to dark mode, turning off all LEDs.
 *
 * The function applies the current speed/brightness level to all 4 LED zones by
 * scaling the RGB values proportionally (RGB * Speed / 10) and writes the data
 * to the LED driver IC.
 *
 * @note This function uses a time-base check to control the frame rate.
 * @note The function modifies global variables: LED_WarmUp, LED_Mode_Flag, LED_Run_Mode
 * @note Assumes LED_Array_Table, LedZone, and SMB_LedD_WrDATA are properly initialized
 *
 */
void WarmUp_Service(void)
{
	int i;

	if (Led_Main_TimeBase % 4)	                     // about 40ms as 25fps
	{
		return;
	}

	Led_Main_TimeBase = 0;

	if (LED_WarmUp.Direct)                  // light up
	{
		LED_WarmUp.Speed+=2;

		if (LED_WarmUp.Speed >= 10)
		{
			LED_WarmUp.Direct = 0;          // going down the light
		}
	}
	else                                    // light down
	{
		LED_WarmUp.Speed--;

		if (LED_WarmUp.Speed == 0)          // warm up finished ?
		{
			LED_Mode_Flag = 0;
			LED_Run_Mode = _Def_Mode_Dark;  // turn off all of the LED
			//b0AnimationOn = 1;             // has been ran.
		}
	}

	for (i=0; i<4; i++)
	{
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = LedZone[i].bRed * LED_WarmUp.Speed / 10;   //R
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = LedZone[i].bGreen * LED_WarmUp.Speed / 10; //G
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = LedZone[i].bBlue * LED_WarmUp.Speed / 10;  //B
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
}

/**
 * @brief Initializes the static white lighting mode with predefined color zones.
 *
 * This function sets up the LED warm-up parameters and configures four LED zones
 * with specific RGB color values. It also sets the maximum brightness and LED mode flag.
 *
 * Zone colors:
 * - Zone 0: Blue-tinted (R:15, G:132, B:250)
 * - Zone 1: Purple-tinted (R:113, G:15, B:250)
 * - Zone 2: Red-orange (R:249, G:53, B:15)
 * - Zone 3: Orange-yellow (R:250, G:172, B:15)
 *
 * @note Sets LED_WarmUp.Speed to 0 (no animation)
 * @note Sets LED_WarmUp.Direct to 1 (upward direction)
 * @note Sets maximum brightness to 0xFF (255)
 * @note Sets LED mode to _Def_Mode_White
 *
 * @return void
 */
void LightingStaticWhite_Init(void)
{
	LED_WarmUp.Speed = 0;                               //
	LED_WarmUp.Direct = 1;                              // 1 for up, 0 for down.
	LedZone[0].bRed = 15;
	LedZone[0].bGreen = 132;
	LedZone[0].bBlue = 250;
	LedZone[1].bRed = 113;
	LedZone[1].bGreen = 15;
	LedZone[1].bBlue = 250;
	LedZone[2].bRed = 249;
	LedZone[2].bGreen = 53;
	LedZone[2].bBlue = 15;
	LedZone[3].bRed = 250;
	LedZone[3].bGreen = 172;
	LedZone[3].bBlue = 15;
	Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode_White;
}

/**
 * @brief Services the static white LED warm-up lighting effect.
 *
 * This function implements a warm-up animation for LEDs, gradually increasing
 * brightness from off to full white. It operates at approximately 25fps (40ms intervals).
 *
 * @details The function performs the following operations:
 * - Throttles execution to run approximately every 40ms based on Led_Main_TimeBase
 * - Manages LED brightness ramping using LED_WarmUp.Speed counter
 * - Increases brightness incrementally until reaching CMaxWarmupStep
 * - Once maximum brightness is reached, maintains steady white output
 * - Calculates RGB values proportionally based on current warm-up step
 * - Updates all LED zones through SMB_LedD_WrDATA array
 * - Triggers LED driver update via PreLaunchLedDriver()
 *
 * @note Function returns early if timing constraint not met or warm-up complete
 * @note Uses LED_Array_Table for LED IC type mapping
 * @note Brightness calculation: (color_value * Speed / CMaxWarmupStep)
 *
 * @pre LED_WarmUp structure must be initialized
 * @pre LedZone array must contain valid RGB values
 * @pre LED_Array_Table must be properly configured
 *
 * @return void
 */
void LightingStaticWhite_Service(void)
{
	BYTE i;

	if (Led_Main_TimeBase % 4)	                     // about 40ms as 25fps
	{
		return;
	}

	Led_Main_TimeBase = 0;

	if (LED_WarmUp.Direct)                  // light up
	{
		LED_WarmUp.Speed++;

		if (LED_WarmUp.Speed >= CMaxWarmupStep)
		{
			LED_WarmUp.Direct = 0;          // going down the light
		}
	}
	else                                    // light down
	{
		return;                             // do nothing, keep white
	}

	for (i=0; i<_ALL_LEDs; i++)
	{
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = LedZone[i].bRed * LED_WarmUp.Speed / CMaxWarmupStep;    //R
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = LedZone[i].bGreen * LED_WarmUp.Speed / CMaxWarmupStep;  //G
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = LedZone[i].bBlue * LED_WarmUp.Speed / CMaxWarmupStep;   //B
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#endif
