/*
 * Copyright (c) Quanta Computer Inc. All rights reserved.
 *
 * This file contains proprietary code for keyboard backlight ghosting effects.
 * The ghosting effect creates a dynamic animation where LED zones light up
 * with cycling color patterns, creating a "ghost" that moves across zones.
 *
 * For more details on keyboard backlight implementation and ghosting effects,
 * please refer to Quanta's technical documentation.
 */
#include "..\include.h"

#if (HP_4ZONE_ANIMATION_26C1)

#define LED_Ghosting            LED_Zoom            // share with zoom variables
#define LightZone               LED_Ghosting.Direct

BYTE B_Count;
BYTE G_Color;
BYTE B_Color;
BYTE R_Color;
BYTE Sel_i;
BYTE Sel_test;

const BYTE PerkeyColor_Array[5][3] =
{
	{0x35, 0x98, 0xCE}, // Volcano
	{0x36, 0xF9, 0xA0}, {0xC8, 0xF9, 0xBE}, // Jungle
	{0x0F, 0x0F, 0x84}, {0xF9, 0xF9, 0x0F}  // Ocean
};

/**
 * @brief Generates and manages color transitions for LED ghosting effect
 *
 * This function implements a two-phase color animation:
 * Phase 1 (Sel_i == 0): Initializes RGB color values based on the selected color pattern
 * Phase 2 (Sel_i == 1): Gradually darkens the colors over 50 steps to create a fading effect
 *
 * @param PerkeyColor_Sel Color pattern selector (0x00, 0x01, or 0x02)
 *                        - 0x00: Sets R=0xF9, G from array, B=0x0F
 *                        - 0x01: Sets R and G from array, B=0x0F
 *                        - 0x02: Sets R and G from array, B=0xF9
 *
 * @note Uses global variables:
 *       - Sel_i: State indicator (0=initialize, 1=darken)
 *       - Sel_test: Counter for darkening steps (0-50)
 *       - R_Color, G_Color, B_Color: Current RGB values
 *       - PerkeyColor_Array: Source color data array
 *       - B_Count: Index into color array
 *
 * @warning Color values are clamped to 0 as minimum to prevent underflow
 */
void ColorSerial_Selection(BYTE PerkeyColor_Sel)
{
	if (Sel_i == 0)         // generator a new patter
	{
		Sel_i = 1;
		Sel_test = 0;

		switch (PerkeyColor_Sel)
		{
		case 0x00:
			R_Color = 0xF9; // R
			G_Color = PerkeyColor_Array[PerkeyColor_Sel][B_Count]; // G
			B_Color = 0x0F; // B
			break;

		case 0x01:
			R_Color = PerkeyColor_Array[PerkeyColor_Sel][B_Count]; // R
			G_Color = PerkeyColor_Array[PerkeyColor_Sel+1][B_Count]; // G
			B_Color = 0x0F; // B
			break;

		case 0x02:
			R_Color = PerkeyColor_Array[PerkeyColor_Sel+1][B_Count]; // R
			G_Color = PerkeyColor_Array[PerkeyColor_Sel+2][B_Count]; // G
			B_Color = 0xF9; // B
			break;
		}
	}
	else if (Sel_i == 1)    // do pattern darken
	{
		R_Color = R_Color - (Sel_test*R_Color/50);
		G_Color = G_Color - (Sel_test*G_Color/50);
		B_Color = B_Color - (Sel_test*B_Color/50);

		if (R_Color <= 0) { R_Color = 0; }

		if (G_Color <= 0) { G_Color = 0; }

		if (B_Color <= 0) { B_Color = 0; }

		if (Sel_test > 50)
		{
			Sel_i = 0;
			Sel_test =0;
		}
		else
		{
			Sel_test += 1;
		}
	}
}

/**
 * @brief Initializes the Ghosting LED effect mode.
 *
 * This function sets up the initial state for the Ghosting LED effect by:
 * - Setting the ghosting speed to 5
 * - Resetting the light zone to 0
 * - Configuring all LEDs (PWM0 to PWM14) to full brightness (0xFF) for RGB channels
 * - Setting the LED mode flag to Ghosting mode
 *
 * @note All LED color channels (R, G, B) are initialized to maximum value (0xFF)
 * @note The Led_Max_Brightness line is commented out but would set brightness to 0xAF if enabled
 *
 * @return void
 */
void Ghosting_Init()
{
	BYTE x;
	LED_Ghosting.Speed = 5;
	LightZone = 0;

	for (x=0; x<_ALL_LEDs; x++)						//PWM0 ~ PWM14
	{
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][0]] = 0xFF; //R
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][1]] = 0xFF; //G
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][2]] = 0xFF; //B
	}

	// Led_Max_Brightness = 0xAF;
	LED_Mode_Flag = _Def_Mode_Ghosting;
}

/**
 * @brief Service routine for the Ghosting LED effect
 *
 * This function implements a ghosting animation effect for LEDs, where a single LED zone
 * lights up with a cycling color pattern. The effect creates a "ghost" that appears to
 * move across different zones.
 *
 * @details
 * - Checks if enough time has elapsed based on LED_Ghosting.Speed before processing
 * - Randomly selects a light zone (0-3) when Sel_i is 0 using the 1ms timer
 * - Clears all LED colors (R, G, B) for all LED positions
 * - Cycles through 3 different color patterns using ColorSerial_Selection()
 * - Illuminates only the selected zone with the current color pattern
 * - Updates the LED driver IC with the new data
 *
 * @note This function should be called periodically from the main LED service loop
 * @note The speed of the effect is controlled by LED_Ghosting.Speed
 * @note Uses global variables: Led_Main_TimeBase, Sel_i, LightZone, B_Count, LedIcType
 * @note Modifies global arrays: SMB_LedD_WrDATA
 *
 * @return void
 */
void Ghosting_Service()
{
	BYTE x;

	if (Led_Main_TimeBase < LED_Ghosting.Speed)
	{
		return;
	}

	Led_Main_TimeBase = 0;

	if (Sel_i == 0)                 // generator a new key
	{
		//LightZone = TL0 % 4;
		LightZone = TIMER_1MS_TICKS % 4;
	}

	for (x=0; x<_ALL_LEDs; x++)						//PWM0 ~ PWM14
	{
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][0]] = 0x00; //R
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][1]] = 0x00; //G
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][2]] = 0x00; //B
	}

	//ColorSerial_Selection(TL0 % 3);
	ColorSerial_Selection(TIMER_1MS_TICKS % 3);
	B_Count += 1;

	if (B_Count == 3)
	{
		B_Count = 0;
	}

	SMB_LedD_WrDATA[LED_Array_Table[LightZone+LedIcType][0]] = R_Color; // R
	SMB_LedD_WrDATA[LED_Array_Table[LightZone+LedIcType][1]] = G_Color; // G
	SMB_LedD_WrDATA[LED_Array_Table[LightZone+LedIcType][2]] = B_Color; // B
	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef          LED_Ghosting            // LED_Zoom            // share with zoom variables
#undef          LightZone               // LED_Ghosting.Direct

#endif
