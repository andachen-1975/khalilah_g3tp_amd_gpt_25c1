/*
 * Copyright (c) Quanta Computer Inc. All rights reserved.
 *
 * Keyboard Backlight Ripple Effect Implementation
 *
 * This file contains the implementation of the ripple LED effect for keyboard backlighting.
 * The ripple effect creates a wave-like animation that spreads outward from a randomly
 * selected zone across the keyboard LED zones.
 */
#include "..\include.h"

#if (HP_4ZONE_ANIMATION_26C1)


#define LED_Ripple              LED_Breath            // share with Breathing variables
#define LightZone_Up            LED_Ripple.Theme        // 0x017D+7 = 0x0184
#define LightZone_Down          LED_Ripple.Cnt          // 0x017D+9 = 0x0186
#define LightZone               LED_Ripple.Stage        // 0x017D+10= 0x0187
#define LastZone                LED_Ripple.ColSel       // 0x017D+8 = 0x0185

/**
 * @brief Initializes the Ripple LED effect mode.
 *
 * This function sets up the initial state for the Ripple LED effect by:
 * - Setting the ripple speed to 5
 * - Generating a random light zone based on timer ticks (0-3)
 * - Resetting the up/down zone counters to 0
 * - Setting all LED channels (R, G, B) to maximum brightness (0xFF)
 * - Setting the active LED mode flag to Ripple mode
 *
 * @note This function configures _ALL_LEDs number of LEDs using the LED_Array_Table
 *       to map LED indices to their corresponding RGB channel addresses.
 * @note The light zone is pseudo-randomly selected using TIMER_1MS_TICKS modulo 4.
 */
void Ripple_Init()
{
	BYTE x;
	LED_Ripple.Speed = 5;
	//LightZone = TL0 % 4;            // generator a new key
	LightZone = TIMER_1MS_TICKS % 4;            // generator a new key
	LightZone_Up = 0;
	LightZone_Down = 0;

	for (x=0; x<_ALL_LEDs; x++)						//PWM0 ~ PWM14
	{
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][0]] = 0xFF; //R
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][1]] = 0xFF; //G
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][2]] = 0xFF; //B
	}

	// Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode_Ripple;
	// Ripple_Flag = 0x00;
}

/**
 * @brief Service routine for the Ripple LED effect animation.
 *
 * This function implements a ripple-style LED animation effect that spreads outward
 * from a randomly selected zone. The effect creates a wave-like pattern across the LEDs.
 *
 * @details The function performs the following operations:
 * - Checks if enough time has elapsed based on the configured speed setting
 * - Clears all LED color data at the start of each cycle
 * - Randomly selects a starting light zone (0-3) when beginning a new ripple
 * - Cycles through color selections based on the current time
 * - Animates LEDs in the selected zone by spreading the ripple effect both
 *   upward and downward from the origin point
 * - Resets the effect when the ripple reaches the boundaries
 * - Updates the LED driver IC with the new color data
 *
 * @note This function should be called periodically from the main LED service loop.
 * @note The ripple speed is controlled by LED_Ripple.Speed parameter.
 * @note Uses global variables: Led_Main_TimeBase, LED_Ripple, LightZone,
 *       LightZone_Up, LightZone_Down, R_Color, G_Color, B_Color, Sel_i,
 *       Sel_test, B_Count, LedIcType
 *
 * @return void
 */
void Ripple_Service()
{
	BYTE x, y;
	int d;

	if (Led_Main_TimeBase < LED_Ripple.Speed)
	{
		return;
	}

	Led_Main_TimeBase = 0;

	for (x=0; x<_ALL_LEDs; x++)						//PWM0 ~ PWM14
	{
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][0]] = 0x00; //R
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][1]] = 0x00; //G
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][2]] = 0x00; //B
	}

	if (Sel_i == 0)
	{
		//LightZone = TL0 % 4;            // generator a new key
		LightZone = TIMER_1MS_TICKS % 4;            // generator a new key
		LightZone_Down = LightZone;
		LightZone_Up = LightZone;
	}

	// ---------------------------------------------------------------
	//ColorSerial_Selection(TL0 % 3);
	ColorSerial_Selection(TIMER_1MS_TICKS % 3);
	B_Count += 1;

	if (B_Count >= 3)
	{
		B_Count = 0;
	}

	// ---------------------------------------------------------------
	switch (LightZone)
	{
	case 0x00:
		if (LightZone_Up >= 4)
		{
			Sel_test = 0;
			Sel_i = 0;
			R_Color = 0;
			G_Color = 0;
			B_Color = 0;
		}

		for (y = 0; y < LightZone_Up+1; y++)
		{
			SMB_LedD_WrDATA[LED_Array_Table[y+LedIcType][0]] = R_Color; //R
			SMB_LedD_WrDATA[LED_Array_Table[y+LedIcType][1]] = G_Color; //G
			SMB_LedD_WrDATA[LED_Array_Table[y+LedIcType][2]] = B_Color; //B
		}

		break;

	case 0x01:
		if (LightZone_Up >= 4)
		{
			Sel_test = 0;
			Sel_i = 0;
			R_Color = 0;
			G_Color = 0;
			B_Color = 0;
		}
		else if (LightZone_Down < 0)
		{
			LightZone_Down = 0;
		}

		for (d = 1; d >= LightZone_Down; d--)
		{
			SMB_LedD_WrDATA[LED_Array_Table[d+LedIcType][0]] = R_Color; //R
			SMB_LedD_WrDATA[LED_Array_Table[d+LedIcType][1]] = G_Color; //G
			SMB_LedD_WrDATA[LED_Array_Table[d+LedIcType][2]] = B_Color; //B
		}

		for (y = 1; y < LightZone_Up+1; y++)
		{
			SMB_LedD_WrDATA[LED_Array_Table[y+LedIcType][0]] = R_Color; //R
			SMB_LedD_WrDATA[LED_Array_Table[y+LedIcType][1]] = G_Color; //G
			SMB_LedD_WrDATA[LED_Array_Table[y+LedIcType][2]] = B_Color; //B
		}

		break;

	case 0x02:
		if (LightZone_Down < 0)
		{
			Sel_test = 0;
			Sel_i = 0;
			R_Color = 0;
			G_Color = 0;
			B_Color = 0;
		}
		else if (LightZone_Up == 4)
		{
			LightZone_Up = 3;
		}

		for (d = 2; d >= LightZone_Down; d--)
		{
			SMB_LedD_WrDATA[LED_Array_Table[d+LedIcType][0]] = R_Color; //R
			SMB_LedD_WrDATA[LED_Array_Table[d+LedIcType][1]] = G_Color; //G
			SMB_LedD_WrDATA[LED_Array_Table[d+LedIcType][2]] = B_Color; //B
		}

		for (y = 2; y < LightZone_Up+1; y++)
		{
			SMB_LedD_WrDATA[LED_Array_Table[y+LedIcType][0]] = R_Color; //R
			SMB_LedD_WrDATA[LED_Array_Table[y+LedIcType][1]] = G_Color; //G
			SMB_LedD_WrDATA[LED_Array_Table[y+LedIcType][2]] = B_Color; //B
		}

		break;

	case 0x03:
		if (LightZone_Down < 0)
		{
			Sel_test = 0;
			Sel_i = 0;
			R_Color = 0;
			G_Color = 0;
			B_Color = 0;
		}

		for (d = 3; d >= LightZone_Down; d--)
		{
			SMB_LedD_WrDATA[LED_Array_Table[d+LedIcType][0]] = R_Color; //R
			SMB_LedD_WrDATA[LED_Array_Table[d+LedIcType][1]] = G_Color; //G
			SMB_LedD_WrDATA[LED_Array_Table[d+LedIcType][2]] = B_Color; //B
		}

		break;
	}

	if (Sel_test%3 == 0 && Sel_test != 0)
	{
		LightZone_Up += 1;
		LightZone_Down -= 1;
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef  LED_Ripple              // LED_Breath            // share with Breathing variables
#undef  LightZone_Up            // LED_Ripple.Theme        // 0x017D+7 = 0x0184
#undef  LightZone_Down          // LED_Ripple.Cnt          // 0x017D+9 = 0x0186
#undef  LightZone               // LED_Ripple.Stage        // 0x017D+10= 0x0187

#endif
