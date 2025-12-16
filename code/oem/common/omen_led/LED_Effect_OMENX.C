/*
 * Copyright (c) Quanta Computer Inc. All rights reserved.
 *
 * LED_Effect_OMENX.C
 *
 * This file contains the implementation of the OmenX keyboard backlight effect.
 * The OmenX effect creates a dynamic lighting pattern across multiple LED zones,
 * cycling through different lighting configurations with customizable colors.
 *
 * For more details about keyboard backlight Omen effects, please contact Quanta.
 */
#include "..\include.h"

#if (HP_4ZONE_ANIMATION_26C1)
extern const BYTE omem_custom[4][3];
extern const BYTE Dojo_Color_code[3][3][3];
extern const BYTE LED_Array_Table[12][3];


extern BYTE B_Count;
extern BYTE G_Color;
extern BYTE B_Color;
extern BYTE R_Color;
extern BYTE Sel_i;
extern BYTE Sel_test;

#define LED_OmenX               LED_Zoom            // share with zoom variables
#define LightZone               LED_OmenX.Direct

/**
 * @brief Initializes the OmenX LED effect mode
 *
 * This function sets up the initial state for the OmenX LED lighting effect by:
 * - Setting the animation speed to 5
 * - Resetting the light zone to 0
 * - Initializing color values (G_Color = 104, B_Color = 8)
 * - Resetting the B_Count counter
 * - Setting all LED channels (PWM0-PWM14) to maximum brightness (0xFF) for RGB
 * - Setting the LED mode flag to OmenX mode (_Def_Mode_OmenX)
 *
 * @note This function configures all LEDs defined by _ALL_LEDs constant
 * @note LED array mapping is determined by LED_Array_Table based on LedIcType
 */
void OmenX_Init()
{
	BYTE x;
	LED_OmenX.Speed = 5;
	LightZone = 0;
	G_Color = 104;
	B_Color= 8;
	B_Count = 0;

	for (x=0; x<_ALL_LEDs; x++)						//PWM0 ~ PWM14
	{
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][0]] = 0xFF; //R
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][1]] = 0xFF; //G
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][2]] = 0xFF; //B
	}

	// Led_Max_Brightness = 0xAF;
	LED_Mode_Flag = _Def_Mode_OmenX;
}

/**
 * @brief Service routine for OmenX LED effect
 *
 * This function manages the OmenX LED lighting effect by controlling individual LED zones
 * in a timed sequence. It cycles through 4 lighting zones and applies RGB color values
 * based on the current zone pattern.
 *
 * @details The function performs the following operations:
 * - Checks if enough time has elapsed based on LED_OmenX.Speed
 * - Generates a new lighting zone (0-3) using timer ticks
 * - Clears all LED colors initially
 * - Selects color serial configuration
 * - Updates B_Count for 3-cycle tracking
 * - Applies RGB colors to specific LEDs based on the active lighting zone:
 *   - Zone 0: Lights LED 1
 *   - Zone 1: Lights LEDs 0 and 2
 *   - Zone 2: Lights LEDs 1 and 3
 *   - Zone 3: Lights LED 2
 * - Sends updated LED data to the driver IC
 *
 * @note This function should be called periodically from the main LED service loop
 * @note Uses global variables: Led_Main_TimeBase, Sel_i, LightZone, B_Count, R_Color, G_Color, B_Color
 * @note Modifies SMB_LedD_WrDATA buffer which contains LED driver data
 */
void OmenX_Service()
{
	BYTE x;

	if (Led_Main_TimeBase < LED_OmenX.Speed)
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

	// if(G_Color == 50 || B_Color == 0){
	//     SMB_LedD_WrDATA[LED_Array_Table[LightZone+LedIcType][0]] = 0x00; // R
	//     SMB_LedD_WrDATA[LED_Array_Table[LightZone+LedIcType][1]] = 0x00; // G
	//     SMB_LedD_WrDATA[LED_Array_Table[LightZone+LedIcType][2]] = 0x00; // B
	//     LED_Mode_Flag = 0xFF;
	// }
	//ColorSerial_Selection(TL0%3);
	ColorSerial_Selection(TIMER_1MS_TICKS%3);
	B_Count += 1;

	if (B_Count == 3)
	{
		B_Count = 0;
		// LED_Mode_Flag = 0xFF;
	}

	switch (LightZone)
	{
	case 0x00:
		SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][0]] = R_Color;       // R
		SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][1]] = G_Color ; // G
		SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][2]] = B_Color;  // B
		break;

	case 0x01:
		SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][0]] = R_Color;       // R
		SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][1]] = G_Color ; // G
		SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][2]] = B_Color;  // B
		SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][0]] = R_Color;       // R
		SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][1]] = G_Color ; // G
		SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][2]] = B_Color;  // B
		break;

	case 0x02:
		SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][0]] = R_Color;       // R
		SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][1]] = G_Color ; // G
		SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][2]] = B_Color;  // B
		SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][0]] = R_Color;       // R
		SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][1]] = G_Color ; // G
		SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][2]] = B_Color;  // B
		break;

	case 0x03:
		SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][0]] = R_Color;       // R
		SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][1]] = G_Color ; // G
		SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][2]] = B_Color;  // B
		break;
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef  LED_OmenX               // LED_Zoom            // share with zoom variables
#undef  LightZone               // LED_OmenX.Direct

#endif
