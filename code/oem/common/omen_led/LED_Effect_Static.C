/******************************************************************************
* Copyright (c) Quanta Computer Inc., All Rights Reserved.
*
* Module Name:
*   LED_Effect_Static.C
*
* Abstract:
*   This module implements the static effect for keyboard backlight.
*   The static effect maintains a constant color across LED zones without
*   animation or dynamic transitions.
*
******************************************************************************/
#include "..\include.h"

#if (HP_4ZONE_ANIMATION_26C1)

/**
 * @brief Initializes the static LED effect mode.
 *
 * This function sets up the static LED mode by configuring the LED_Mode_Flag
 * to the predefined static mode constant (_Def_Mode6_Static). In static mode,
 * LEDs typically maintain a constant color or state without animation or effects.
 *
 * @note This function should be called before using the static LED effect.
 */
void Static_Init(void)
{
	if (u8FACTORY_LIGHT_LED_TEST == 0x00)
	{
		//if (IS_MASK_CLEAR(u8HP_OGH_FLAG, HP_OGH_is_Existed))
		{
#ifdef HP_OGH_STATIC_ONOFF_WA

			if (KeyboardBrightness != 0x40)
#endif
			{
				OGH_LedSetting_Recovery(&LED_OGH_BK_Static, OGH_09_0B_Static);
			}

			OGH_RGB_Conversion();
		}
	}

	LED_Mode_Flag = _Def_Mode6_Static;
}

/**
 * @brief Services the static LED effect by updating LED driver data with zone colors.
 *
 * This function updates the LED driver write buffer with RGB color values from
 * the LedZone array for up to 4 zones. The color data is mapped to the appropriate
 * LED controller registers using the LED_Array_Table lookup table, then the LED
 * driver is launched to apply the changes.
 *
 * @note The function contains disabled code (under #if 0) that previously handled
 *       special logic for 4-zone keyboards and F2 diagnostic mode color restoration.
 *
 * @details
 * - Iterates through 4 LED zones
 * - Maps each zone's RGB values to the correct LED IC registers
 * - Uses LED_Array_Table to determine register offsets based on LedIcType
 * - Calls PreLaunchLedDriver() to commit changes to the LED hardware
 *
 */
void Static_Service(void)
{
	UINT8 i;
#if 0

	if (RGB_KB_DET_ID == KBD_IS_4Zone && GamingF2DiagMode == 0x00
			&& IS_MASK_SET(LightBarPreStFlag, Et_F2_KB_BL_Color))
	{
		std_memcpy(&LedZone[0].bRed, &F2_BLightTs_Pre_Color[0].bRed, 4*3);
		CLEAR_MASK(LightBarPreStFlag, Et_F2_KB_BL_Color);
	}

#endif

	for (i = 0; i < 4; i++)
	{
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = LedZone[i].bRed;   //R
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = LedZone[i].bGreen; //G
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = LedZone[i].bBlue;  //B
	}

	PreLaunchLedDriver();
}

#endif
