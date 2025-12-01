/*
 * Copyright (c) Quanta Computer Inc. All rights reserved.
 *
 * LED_Effect_Zoom.C
 *
 * This file implements the keyboard backlight zoom effect functionality.
 * It provides animation patterns and control logic for creating dynamic
 * zoom-in and zoom-out visual effects on keyboard LED zones.
 *
 * For more details about the keyboard backlight zoom effect implementation,
 * please refer to Quanta Computer Inc. documentation.
 */

#include "..\include.h"

#if (HP_4ZONE_ANIMATION_26C1)

const BYTE Zoom_ZoomPattern[6][4]=
{
	// LED1,LED2,LED3,LED4
	{ 00,  00,  00,  00},
	{ 00,  01,  01,  00},
	{ 01,  01,  01,  01},
	{ 01,  01,  01,  01},
	{ 00,  01,  01,  00},
	{ 00,  00,  00,  00}
};
#if 0
const BYTE code Zoom_HedgePattern[4][4]=
{
	// LED1,LED2,LED3,LED4
	{ 01,  00,  00,  01},
	{ 00,  01,  01,  00},
	{ 00,  01,  01,  00},
	{ 01,  00,  00,  01}
};
#endif
const BYTE Zoom_HedgePattern[7][4]=
{
	// LED1,LED2,LED3,LED4
	{ 01,  01,  01,  01},
	{ 01,  01,  01,  01},
	{ 00,  01,  01,  00},
	{ 00,  01,  01,  00},
	{ 00,  00,  00,  00},
	{ 00,  00,  00,  00},
	{ 00,  00,  00,  00}
};

/**
 * @brief Initialize the Zoom LED effect (Mode 5) with specified pattern.
 *
 * This function sets up the Zoom LED effect parameters including color (RGB),
 * animation speed, duration, and pattern type. It configures the LED system
 * to display either a Zoom or Hedge pattern based on the input parameter.
 *
 * @param Pattern_No The pattern type to display:
 *                   - _Zoom_Zoom: Activates the Zoom pattern
 *                   - _Zoom_Hedge: Activates the Hedge pattern
 *
 * @note The function initializes the following LED_Zoom properties:
 *       - Color: R=0x55, G=0xAA, B=0xFF (cyan-ish blue)
 *       - Speed: 10
 *       - Duration: 1
 *       - Step: 0 (reset animation step counter)
 *
 * @note Sets the global LED_Mode_Flag to _Def_Mode5_Zoom to indicate
 *       the active LED mode.
 *
 */
void Zoom_5_Init(BYTE Pattern_No)
{
	LED_Zoom.Color.bRed = 0x55;
	LED_Zoom.Color.bGreen = 0xAA;
	LED_Zoom.Color.bBlue = 0xFF;
	LED_Zoom.Speed = 10;
	LED_Zoom.Duration =  1;
	LED_Zoom.Step = 0;
	LED_Zoom.Direct = Pattern_No;

	//HotKey_KBBL_LEVEL = 4;
	// Led_Max_Brightness = 0xFF;
	if (LED_Zoom.Direct == _Zoom_Zoom)
	{
		LED_Zoom.PattLen = sizeof(Zoom_ZoomPattern)/4;
	}
	else if (LED_Zoom.Direct == _Zoom_Hedge)
	{
		LED_Zoom.PattLen = sizeof(Zoom_HedgePattern)/4;
	}

	LED_Mode_Flag = _Def_Mode5_Zoom;
}

/**
 * @brief Executes the Zoom LED effect service routine
 *
 * This function implements a time-based LED animation pattern that creates zoom effects
 * on the keyboard LEDs. It updates LED colors based on predefined patterns at intervals
 * determined by the configured speed setting.
 *
 * @param Pattern_No The pattern type to execute:
 *                   - _Zoom_Zoom: Uses Zoom_ZoomPattern for animation
 *                   - _Zoom_Hedge: Uses Zoom_HedgePattern for animation
 *
 * @note The function operates on a time-base system and only executes when the
 *       Led_Main_TimeBase modulo LED_Zoom.Speed equals zero, effectively controlling
 *       the animation speed.
 *
 * @note The function cycles through LED_Zoom.PattLen steps before wrapping back to 0.
 *
 * @note For each LED in the array (_ALL_LEDs), the function:
 *       1. Clears all RGB channels
 *       2. Checks the pattern value for the current step
 *       3. Sets RGB values from LED_Zoom.Color if pattern indicates LED should be lit
 *
 * @note After updating all LED data, PreLaunchLedDriver() is called to commit changes
 *       to the LED driver IC.
 */
void Zoom_Service(BYTE Pattern_No)
{
	BYTE i,j;
	//WORD Calculate_BR;

	if (Led_Main_TimeBase % LED_Zoom.Speed)
	{
		return;
	}

	Led_Main_TimeBase = 0;
	LED_Zoom.Step++;

	if (LED_Zoom.Step>=LED_Zoom.PattLen)
	{
		LED_Zoom.Step = 0;
	}

	for (i=0; i<_ALL_LEDs; i++)						//PWM0 ~ PWM14
	{
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = 0x00; //R
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = 0x00; //G
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = 0x00; //B

		if (Pattern_No == _Zoom_Zoom)
		{
			j = Zoom_ZoomPattern[LED_Zoom.Step][i];
		}
		else if (Pattern_No == _Zoom_Hedge)
		{
			j = Zoom_HedgePattern[LED_Zoom.Step][i];
		}

		if (j)
		{
			SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = LED_Zoom.Color.bRed; //R
			SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = LED_Zoom.Color.bGreen; //G
			SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = LED_Zoom.Color.bBlue; //B
		}
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#endif
