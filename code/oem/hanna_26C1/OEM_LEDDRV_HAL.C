/******************************************************************************
 * @file    OEM_LEDDRV_HAL.C
 * @brief   Hardware Abstraction Layer (HAL) for Keyboard Backlight LED Driver
 * @author  Quanta Computer Inc.
 * @version 1.0
 * @date    YYYY-MM-DD
 *
 * @copyright (c) Quanta Computer Inc. All rights reserved.
 *            This file is the confidential and proprietary information of
 *            Quanta Computer Inc. ("Confidential Information"). You shall not
 *            disclose such Confidential Information and shall use it only in
 *            accordance with the terms of the license agreement you entered
 *            into with Quanta.
 *
 * @details
 *   This file implements the HAL for the OEM keyboard backlight LED driver,
 *   supporting multiple LED driver ICs (such as TLC59116, NXP9955B, NCT7362)
 *   for 4-zone RGB keyboard backlighting. It provides initialization,
 *   configuration, animation, and diagnostic routines for the keyboard
 *   backlight system, abstracting hardware-specific operations and enabling
 *   flexible support for different hardware platforms.
 *
 *   Key Features:
 *     - Scans and initializes supported LED driver ICs via I2C.
 *     - Provides color and brightness control for each backlight zone.
 *     - Supports power-on animation and color tuning for enhanced user
 *       experience.
 *     - Includes diagnostic wave test modes for manufacturing and field
 *       diagnostics.
 *     - Offers patching mechanism for color correction and customization.
 *     - Ensures modularity and scalability for future LED driver ICs.
 *
 *   This HAL layer is intended to be used by higher-level OEM firmware modules
 *   to control keyboard backlighting in a hardware-agnostic manner.
 *
 *   Modification History:
 *     - YYYY-MM-DD: Initial version by Quanta OEM firmware team.
 *
 ******************************************************************************/
#include "..\include.h"
#include "oem_include.h"
#if 0
#if (LIGHTING_CONTROL)

const BL_Addr Led_4Zone_Addresstable[] =
{
	//		Address				ACK
#ifdef SUPPORT_LEDDRV_TLC59116
	{TLC_SMB_ADDR,		TLC59116_Addr,	TLC59116_Led_Init},	// Bit0 ; OMEN set 1 ; Victus17 set 0
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B
	{NXP_SMB_ADDR,		NXP9955B_Addr,	NXP9955B_Led_Init},	// Bit1 ; OMEN set 1 ; Victus17 set 0
#endif
#ifdef SUPPORT_LEDDRV_NCT7362
	{NCT7362_SMB_ADDR,	NCT7362Y_Addr,	NCT7362_Led_Init},	// Bit2 ; OMEN set 0 ; Victus17 set 1
#endif
};

/**
 * @brief Scans and initializes 4-zone keyboard backlight addresses.
 *
 * Iterates through the Led_4Zone_Addresstable array, attempting to communicate with each device
 * using I2CCompatibleWrite2Read. If a device responds, its corresponding ACK bit is set in LED_Address,
 * its initialization function is called, and the LED_Init flag is set to Init_Done.
 */
void KB_BL_4ZoneAddrScanT50ms(void)
{
	BYTE i;

	for (i = 0x00; i < (sizeof(Led_4Zone_Addresstable)/sizeof(BL_Addr)); i++)
	{
		if (I2CCompatibleWrite2Read(SmLed_Ch, Led_4Zone_Addresstable[i].Address, 1, 0, 0, 0))
		{
			SET_MASK(LED_Address, Led_4Zone_Addresstable[i].ACK);
			(Led_4Zone_Addresstable[i].Init)();
			LED_Init = Init_Done;
		}
	}
}

/**
 * @brief Initializes the keyboard LED power and color settings.
 *
 * This function sets up the default color mode, color values for four zones,
 * and brightness levels for the keyboard LEDs. It also initializes the LED driver
 * hardware if supported (TLC59116, NXP9955B, NCT7362). If HP 4-zone color tuning
 * is enabled, it sets up the default RGB values for 18 predefined color presets.
 *
 * The function should be called during system initialization to ensure the keyboard
 * backlight is configured with the correct default values and hardware is properly initialized.
 *
 * @note This function relies on several global variables and conditional compilation
 *       flags to determine which hardware and features are initialized.
 */
void KBLedPowerInit(void)
{
	u8Wmi_ColorMode = Mode0;
	u8ColorMode = u8Wmi_ColorMode;
	/* OGH FourZone Default Value */
	u8Red_Color0 = 0x0F;
	u8Green_Color0 = 0x84;
	u8Blue_Color0 = 0xFA;
	u8Red_Color1 = 0x71;
	u8Green_Color1 = 0x0F;
	u8Blue_Color1 =  0xFA;
	u8Red_Color2 = 0xF9;
	u8Green_Color2 = 0x35;
	u8Blue_Color2 = 0x0F;
	u8Red_Color3 = 0xFA;
	u8Green_Color3 = 0xAC;
	u8Blue_Color3 = 0x0F;
	u8Wmi_Brightness = 0;
	u8Wmi_Brightness_ON_OFF = u8Wmi_Brightness;
	u8Wmi_Brightness_ON_OFF_back = u8Wmi_Brightness;
#ifdef SUPPORT_LEDDRV_TLC59116
	TLC59116_Initial_Data();
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B
	NXP9955B_Initial_Data();
#endif
#ifdef SUPPORT_LEDDRV_NCT7362
	NCT7362_Initial_Data();
#endif
#ifdef HP_4ZONE_COLOR_TUNING
	// 1. Red
	u8IdTune4z1R = 255;
	u8IdTune4z1G = 1;
	u8IdTune4z1B = 0;
	// 2. Omen Red
	u8IdTune4z2R = 255;
	u8IdTune4z2G = 14;
	u8IdTune4z2B = 3;
	// 3. Orange
	u8IdTune4z3R = 255;
	u8IdTune4z3G = 41;
	u8IdTune4z3B = 0;
	// 4. Mustard
	u8IdTune4z4R = 255;
	u8IdTune4z4G = 121;
	u8IdTune4z4B = 0;
	// 5. Yellow
	u8IdTune4z5R = 255;
	u8IdTune4z5G = 145;
	u8IdTune4z5B = 0;
	// 6. Bright Yellow
	u8IdTune4z6R = 255;
	u8IdTune4z6G = 207;
	u8IdTune4z6B = 0;
	// 7. Lime
	u8IdTune4z7R = 95;
	u8IdTune4z7G = 255;
	u8IdTune4z7B = 0;
	// 8. Green
	u8IdTune4z8R = 10;
	u8IdTune4z8G = 255;
	u8IdTune4z8B = 6;
	// 9. Teal
	u8IdTune4z9R = 45;
	u8IdTune4z9G = 255;
	u8IdTune4z9B = 73;
	// 10. Cyan
	u8IdTune4z10R = 20;
	u8IdTune4z10G = 250;
	u8IdTune4z10B = 130;
	// 11. Baby Blue
	u8IdTune4z11R = 15;
	u8IdTune4z11G = 197;
	u8IdTune4z11B = 255;
	// 12. Blue
	u8IdTune4z12R = 2;
	u8IdTune4z12G = 69;
	u8IdTune4z12B = 255;
	// 13. Dark
	u8IdTune4z13R = 0;
	u8IdTune4z13G = 0;
	u8IdTune4z13B = 255;
	// 14. Purple
	u8IdTune4z14R = 81;
	u8IdTune4z14G = 0;
	u8IdTune4z14B = 255;
	// 15. Magenta
	u8IdTune4z15R = 207;
	u8IdTune4z15G = 35;
	u8IdTune4z15B = 255;
	// 16. Pink
	u8IdTune4z16R = 255;
	u8IdTune4z16G = 0;
	u8IdTune4z16B = 180;
	// 17. Barbie
	u8IdTune4z17R = 255;
	u8IdTune4z17G = 0;
	u8IdTune4z17B = 60;
	// 18. White
	u8IdTune4z18R = 240;
	u8IdTune4z18G = 255;
	u8IdTune4z18B = 255;
#endif
}

/**
 * @brief Clears the LED buffer for the currently selected LED driver.
 *
 * This function checks the current LED driver address (LED_Address) and calls the appropriate
 * function to clear the LED buffer for the corresponding driver. Supported drivers are
 * conditionally compiled based on the following macros:
 * - SUPPORT_LEDDRV_TLC59116: Calls TLC59116_ClearAllLedBuffer() if TLC59116_Addr is selected.
 * - SUPPORT_LEDDRV_NXP9955B: Calls NXP9955B_ClearAllLedBuffer() if NXP9955B_Addr is selected.
 * - SUPPORT_LEDDRV_NCT7362: Calls NCT7362_ClearAllLedBuffer() if NCT7362Y_Addr is selected.
 *
 * @note Ensure that the appropriate SUPPORT_LEDDRV_* macros are defined to enable support
 *       for the corresponding LED drivers.
 */
void ClearLEDBuffer(void)
{
	switch (LED_Address)
	{
#ifdef SUPPORT_LEDDRV_TLC59116

	case TLC59116_Addr :
		TLC59116_ClearAllLedBuffer();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B

	case NXP9955B_Addr :
		NXP9955B_ClearAllLedBuffer();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NCT7362

	case NCT7362Y_Addr :
		NCT7362_ClearAllLedBuffer();
		break;
#endif
	}
}

/**
 * @brief Resets the WMI (Windows Management Instrumentation) mode for the currently selected LED driver.
 *
 * This function checks the current LED driver address (LED_Address) and calls the appropriate
 * reset function for the detected LED driver. Supported drivers include TLC59116, NXP9955B, and NCT7362,
 * depending on which macros are enabled at compile time.
 *
 * The function does nothing if the current LED driver address does not match any supported driver.
 *
 */
void LedWmiModeReset(void)
{
	switch (LED_Address)
	{
#ifdef SUPPORT_LEDDRV_TLC59116

	case TLC59116_Addr :
		TLC59116_LedWmiModeReset();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B

	case NXP9955B_Addr :
		NXP9955B_LedWmiModeReset();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NCT7362

	case NCT7362Y_Addr :
		NCT7362_LedWmiModeReset();
		break;
#endif
	}
}

/**
 * @brief Sets the LED pattern for WMI Mode 4 based on the specified brightness percentage.
 *
 * This function selects the appropriate LED driver based on the current LED address
 * and applies the WMI Mode 4 pattern with the given brightness percentage.
 * The function supports multiple LED drivers, including TLC59116, NXP9955B, and NCT7362,
 * depending on the compile-time configuration.
 *
 * @param percent The brightness percentage to set for the WMI Mode 4 pattern (0-100).
 */
void LedWmiMode4Pattern(UINT8 percent)
{
	switch (LED_Address)
	{
#ifdef SUPPORT_LEDDRV_TLC59116

	case TLC59116_Addr :
		TLC59116_LedWmiMode4Pattern(percent);
		break;
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B

	case NXP9955B_Addr :
		NXP9955B_LedWmiMode4Pattern(percent);
		break;
#endif
#ifdef SUPPORT_LEDDRV_NCT7362

	case NCT7362Y_Addr :
		NCT7362_LedWmiMode4Pattern(percent);
		break;
#endif
	}
}

/**
 * @brief Controls the four-zone LED configuration for different LED driver ICs.
 *
 * This function selects the appropriate four-zone control routine based on the current
 * LED driver address (`LED_Address`). It supports multiple LED driver ICs, such as TLC59116,
 * NXP9955B, and NCT7362, depending on which drivers are enabled at compile time.
 *
 * The function delegates the actual control logic to the corresponding driver-specific
 * function for each supported IC.
 *
 * @note The available driver routines are included conditionally based on the
 *       SUPPORT_LEDDRV_TLC59116, SUPPORT_LEDDRV_NXP9955B, and SUPPORT_LEDDRV_NCT7362
 *       preprocessor macros.
 */
void NewFactoryFourZoneControl(void)
{
	switch (LED_Address)
	{
#ifdef SUPPORT_LEDDRV_TLC59116

	case TLC59116_Addr :
		TLC59116_New_Factory_4Zone_Control();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B

	case NXP9955B_Addr :
		NXP9955B_New_Factory_4Zone_Control();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NCT7362

	case NCT7362Y_Addr :
		NCT7362_New_Factory_4Zone_Control();
		break;
#endif
	}
}

/**
 * @brief Controls the lighting for four zones using the specified RGB values.
 *
 * This function selects the appropriate LED driver based on the global LED_Address
 * and applies the specified Red, Green, and Blue intensity values to control the
 * lighting of four zones. The actual implementation is delegated to the driver-specific
 * function depending on the hardware support enabled at compile time.
 *
 * @param Red   The intensity value for the red color channel (0-255).
 * @param Green The intensity value for the green color channel (0-255).
 * @param Blue  The intensity value for the blue color channel (0-255).
 */
void FactoryFourZoneLightingControl(UINT8 Red, UINT8 Green, UINT8 Blue)
{
	switch (LED_Address)
	{
#ifdef SUPPORT_LEDDRV_TLC59116

	case TLC59116_Addr :
		TLC59116_Factory_4Zone_Lighting_Control(Red, Green, Blue);
		break;
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B

	case NXP9955B_Addr :
		NXP9955B_Factory_4Zone_Lighting_Control(Red, Green, Blue);
		break;
#endif
#ifdef SUPPORT_LEDDRV_NCT7362

	case NCT7362Y_Addr :
		NCT7362_Factory_4Zone_Lighting_Control(Red, Green, Blue);
		break;
#endif
	}
}

/**
 * @brief Exits the factory four-zone LED control mode.
 *
 * This function clears the LED buffer and resets the LED WMI mode,
 * restoring the LED system to its default state after factory four-zone control operations.
 */
void ExitFactoryFourZoneControl(void)
{
	ClearLEDBuffer();
	LedWmiModeReset();
}

/**
 * @brief Manages the keyboard LED driver based on the detected LED controller address.
 *
 * This function selects the appropriate LED driver (TLC59116, NXP9955B, or NCT7362) based on the
 * value of LED_Address and performs initialization or lighting tasks depending on the current state.
 * If the driver is not initialized, it attempts to initialize it. If the driver is already initialized
 * and the SKU supports FourZone_RGB or OneZone_RGB, it reloads and updates the lighting tasks.
 *
 * Conditional compilation is used to include support for specific LED drivers.
 *
 * @note If HP_4ZONE_DIAG_WAVE_TEST is enabled, diagnostic test mode is executed before driver management.
 */
void KBLedDrvManagerT100ms(void)
{
#if (HP_4ZONE_DIAG_WAVE_TEST)
	HPDiagKBLedTestMode();
#endif

	switch (LED_Address)
	{
#ifdef SUPPORT_LEDDRV_TLC59116

	case TLC59116_Addr :
		if (IS_MASK_CLEAR(LED_Driver, TLC59116_INIT))
		{
			TLC59116_Led_Init();	// initial fail retry 100ms
		}
		else if ((u8SKU_ID == FourZone_RGB) || (u8SKU_ID == OneZone_RGB))
		{
			TLC59116_OGH_Led_Task_Reload();
			TLC59116_OGH_Led_Task_4ZoneKBLighting();
		}

		break;
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B

	case NXP9955B_Addr :
		if (IS_MASK_CLEAR(LED_Driver, NXP9955B_INIT))
		{
			NXP9955B_Led_Init();	// initial fail retry 100ms
		}
		else if ((u8SKU_ID == FourZone_RGB) || (u8SKU_ID == OneZone_RGB))
		{
			NXP9955B_OGH_Led_Task_Reload();
			NXP9955B_OGH_Led_Task_4ZoneKBLighting();
		}

		break;
#endif
#ifdef SUPPORT_LEDDRV_NCT7362

	case NCT7362Y_Addr :
		if (IS_MASK_CLEAR(LED_Driver, NCT7362Y_INIT))
		{
			NCT7362_Led_Init();		// initial fail retry 100ms
		}
		else if ((u8SKU_ID == FourZone_RGB) || (u8SKU_ID == OneZone_RGB))
		{
#if (HP_4ZONE_ANIMATION_26C1)
			Service_Led_Main_Func();
#else
			NCT7362_OGH_Led_Task_Reload();
			NCT7362_OGH_Led_Task_4ZoneKBLighting();
#endif
		}

		break;
#endif
	}
}

#if (HP_4ZONE_PWRON_ANIMATION)
#define LED_DELAY_SYNC_T0		100
#define LED_DELAY_SYNC_T1		50

const U_RGB_Data PwrOnRGBZone0[] =		// Zone 0 (Right)
{
	{{ 255,  50,   0 }},
	{{ 255,  10,  48 }},
	{{ 191,  15, 250 }},
	{{   0,  12, 245 }},
	{{  15, 255, 120 }},
	{{  21, 255,  10 }},
	{{ 255, 255,  10 }},
	{{ 255,  50,   0 }},
};

const U_RGB_Data PwrOnRGBZone1[] =		// Zone 1 (Mid)
{
	{{ 255,  15,   1 }},
	{{ 255,   4,  94 }},
	{{  90,   0, 255 }},
	{{   0,  50, 150 }},
	{{   0, 232,  61 }},
	{{  28, 250,   0 }},
	{{ 255, 180,   0 }},
	{{ 255,  15,   1 }},
};

const U_RGB_Data PwrOnRGBZone2[] =		// Zone 2 (Left)
{
	{{ 255,   1,   1 }},
	{{ 250,  15, 132 }},
	{{  37,   0, 216 }},
	{{  35, 142, 251 }},
	{{  40, 255,  50 }},
	{{  90, 255,   5 }},
	{{ 255, 133,   0 }},
	{{ 255,   1,   1 }},
};

const U_RGB_Data PwrOnRGBZone3[] =		// Zone 3 (WASD)
{
	{{ 255,  10,  22 }},
	{{ 250,  15, 230 }},
	{{   0,   0, 255 }},
	{{  10, 255, 242 }},
	{{  20, 255,   5 }},
	{{ 155, 255,  10 }},
	{{ 255,  50,   0 }},
	{{ 255,  10,  22 }},
};

const UINT8 PwrOnLedFPS[8] =
{
	15,
	15,
	15,
	15,
	15,
	15,
	15,
	10,
};

const U_RGB_Data *PwrOnRGBZone[] =
{
	PwrOnRGBZone0,
	PwrOnRGBZone1,
	PwrOnRGBZone2,
	PwrOnRGBZone3,
};

/**
 * @brief Sets the power-on animation color for the LED driver based on the current LED address.
 *
 * This function selects the appropriate LED driver implementation to set the power-on animation color,
 * depending on the value of the global variable `LED_Address`. The supported drivers are conditionally
 * compiled based on the corresponding preprocessor macros:
 * - SUPPORT_LEDDRV_TLC59116: Calls TLC59116_LedPwrOnAnimationColorSet() for TLC59116_Addr.
 * - SUPPORT_LEDDRV_NXP9955B: Calls NXP9955B_LedPwrOnAnimationColorSet() for NXP9955B_Addr.
 * - SUPPORT_LEDDRV_NCT7362: Calls NCT7362_LedPwrOnAnimationColorSet() for NCT7362Y_Addr.
 *
 * @note Ensure that the appropriate SUPPORT_LEDDRV_* macro is defined for the target hardware.
 * @note The function relies on the global variable `LED_Address` to determine which driver to use.
 */
void LedPwrOnAnimationColorSet(void)
{
	switch (LED_Address)
	{
#ifdef SUPPORT_LEDDRV_TLC59116

	case TLC59116_Addr :
		TLC59116_LedPwrOnAnimationColorSet();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B

	case NXP9955B_Addr :
		NXP9955B_LedPwrOnAnimationColorSet();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NCT7362

	case NCT7362Y_Addr :
		NCT7362_LedPwrOnAnimationColorSet();
		break;
#endif
	}
}

/**
 * @brief Initializes the LED power-on delay synchronization to its default state.
 *
 * This function sets the LED special mode to enable power-on delay synchronization
 * and initializes the delay counter to the default value defined by LED_DELAY_SYNC_T0.
 *
 * It is typically called during system initialization to ensure the LED power-on
 * sequence is properly synchronized.
 */
void LedPwrOnDelaySyncDefaultInit(void)
{
	SET_MASK(u8LEDSpecialMode, LedPwrOn_DelaySync);
	u8LEDSpecialModeDlyCnt = LED_DELAY_SYNC_T0;
}

/**
 * @brief Handles the power-on delay synchronization logic for the LED driver.
 *
 * This function manages the countdown for a special LED mode delay counter.
 * When the counter reaches a predefined threshold (LED_DELAY_SYNC_T1),
 * it clears and then sets the power-on delay sync status, and resets the LED buffer.
 * When the delay counter reaches zero, it restores normal LED behavior by clearing the
 * power-on delay sync status and resetting the LED mode (invoking LedWmiModeReset).
 * Intended to be called periodically (e.g., in a main loop or timer interrupt).
 *
 * Global Variables:
 * - u8LEDSpecialModeDlyCnt: Counter tracking remaining delay ticks.
 * - u8LEDSpecialMode: Bit flags indicating special LED modes.
 *
 * Functions/macros used:
 * - ClearLEDBuffer(): Clears current LED buffer state.
 * - LedWmiModeReset(): Resets LED state/mode to default.
 *
 * Preconditions:
 * - Caller should ensure this function is triggered at regular intervals.
 * - LED_DELAY_SYNC_T1 constant must be defined.
 */
void LedPwrOnDelaySyncDefaultRun(void)
{
	if (u8LEDSpecialModeDlyCnt)
	{
		u8LEDSpecialModeDlyCnt--;

		if (u8LEDSpecialModeDlyCnt == LED_DELAY_SYNC_T1)
		{
			/* Set all off */
			CLEAR_MASK(u8LEDSpecialMode, LedPwrOn_DelaySync);
			ClearLEDBuffer();
			SET_MASK(u8LEDSpecialMode, LedPwrOn_DelaySync);
		}

		if (!u8LEDSpecialModeDlyCnt)
		{
			/* Restore LED settings */
			CLEAR_MASK(u8LEDSpecialMode, LedPwrOn_DelaySync);
			//if (FourZoneKBBLTestMode)	// NEED TO CHECK 0517
			//{
			//	NewFactoryFourZoneControl();
			//}
			//else
			{
				LedWmiModeReset();
			}
		}
	}
}

/**
 * @brief Loads the default power-on animation colors into the LED buffer for each zone.
 *
 * This function initializes the LEDSpecialBuf array with the default RGB color values
 * for each LED zone (Zone 0 to Zone 3) using the predefined PwrOnRGBZone arrays.
 * It also sets up the LED special mode state variables for the power-on animation.
 * If the TurnOnLED parameter is non-zero, the function proceeds to set the LED colors
 * by calling LedPwrOnAnimationColorSet(). If TurnOnLED is zero, the function returns
 * without updating the LEDs.
 *
 * @param TurnOnLED Non-zero to apply the power-on animation colors to the LEDs,
 *                  zero to only load the default values without updating the LEDs.
 */
void LedPwrOnAnimationDefaultLoad(UINT8 TurnOnLED)
{
	/* Zone 0 */
	LEDSpecialBuf[0].Color[0] = PwrOnRGBZone0[0].Color[0];
	LEDSpecialBuf[0].Color[1] = PwrOnRGBZone0[0].Color[1];
	LEDSpecialBuf[0].Color[2] = PwrOnRGBZone0[0].Color[2];
	/* Zone 1 */
	LEDSpecialBuf[1].Color[0] = PwrOnRGBZone1[0].Color[0];
	LEDSpecialBuf[1].Color[1] = PwrOnRGBZone1[0].Color[1];
	LEDSpecialBuf[1].Color[2] = PwrOnRGBZone1[0].Color[2];
	/* Zone 2 */
	LEDSpecialBuf[2].Color[0] = PwrOnRGBZone2[0].Color[0];
	LEDSpecialBuf[2].Color[1] = PwrOnRGBZone2[0].Color[1];
	LEDSpecialBuf[2].Color[2] = PwrOnRGBZone2[0].Color[2];
	/* Zone 3 */
	LEDSpecialBuf[3].Color[0] = PwrOnRGBZone3[0].Color[0];
	LEDSpecialBuf[3].Color[1] = PwrOnRGBZone3[0].Color[1];
	LEDSpecialBuf[3].Color[2] = PwrOnRGBZone3[0].Color[2];
	SET_MASK(u8LEDSpecialMode, LedLoadPwrOnDefault);
	u8LEDSpecialModeTableSize = sizeof(PwrOnRGBZone3)/sizeof(U_RGB_Data);
	//u8LEDSpecialModeDlyCnt 	= 100;
	u8LEDSpecialModeDlyCnt = 0;
	u8LEDSpecialModeIndex = 0;
	u8LEDSpecialModeStep = 0;

	if (!TurnOnLED)
	{
		return;
	}

	LedPwrOnAnimationColorSet();
}

/**
 * @brief Executes the power-on LED animation by smoothly transitioning LED colors across zones.
 *
 * This function handles the animation sequence for powering on LEDs, updating the color values
 * for each zone and each RGB channel based on the current animation step. It interpolates between
 * the current and target colors, manages animation frames, handles delays, and updates animation
 * state variables. When the animation completes, it either restarts or resets the animation state
 * depending on the run count and system state.
 *
 * The function assumes the existence of several global variables and helper functions:
 * - u8LEDSpecialMode, u8LEDSpecialModeIndex, u8LEDSpecialModeTableSize, u8LEDSpecialModeStep,
 *   u8LEDSpecialModeDlyCnt, u8LEDSpecialModeRunCnt, u8SYS_MISC1, PwrOnLedFPS, PwrOnRGBZone,
 *   LEDSpecialTargetBuf, LEDSpecialBuf, LedPwrOnAnimationDefaultLoad(), LedPwrOnDelaySyncDefaultInit(),
 *   LedPwrOnAnimationColorSet(), IS_MASK_CLEAR(), CLEAR_MASK(), etc.
 *
 * The animation is performed for 4 zones, each with 3 color channels (RGB).
 *
 * @note This function should be called periodically (e.g., from a timer interrupt or main loop)
 *       to advance the animation.
 */
void LedPwrOnAnimationColorRun(void)
{
	UINT8 i,j;
	UINT8 Frame = 0;
	UINT16 TargetColor = 0;
	UINT16 CurrentColor = 0;
	UINT16 Delta = 0;
	const U_RGB_Data *Temp_Zone;
	const U_RGB_Data *TargetRGB;
	const U_RGB_Data *CurrentRGB;
	Frame = PwrOnLedFPS[u8LEDSpecialModeIndex];

	if (IS_MASK_CLEAR(u8LEDSpecialMode, LedLoadPwrOnDefault))
	{
		LedPwrOnAnimationDefaultLoad(1);
		return;
	}

	if (u8LEDSpecialModeDlyCnt)
	{
		u8LEDSpecialModeDlyCnt--;
		return;
	}

	for (i = 0 ; i < 4; i++)	// Zone
	{
		Temp_Zone = PwrOnRGBZone[i];

		if ((u8LEDSpecialModeIndex+1) >= u8LEDSpecialModeTableSize)
		{
			TargetRGB = &Temp_Zone[0];
		}
		else
		{
			TargetRGB = &Temp_Zone[u8LEDSpecialModeIndex+1];
		}

		CurrentRGB = &Temp_Zone[u8LEDSpecialModeIndex];

		for (j = 0 ; j < 3 ; j++)	// RGB
		{
			CurrentColor = CurrentRGB->Color[j];
			TargetColor = TargetRGB->Color[j];
			LEDSpecialTargetBuf[i].Color[j] = TargetColor;

			if (TargetColor >= CurrentColor)
			{
				Delta = TargetColor-CurrentColor;
			}
			else
			{
				Delta = CurrentColor-TargetColor;
			}

			if (u8LEDSpecialModeStep < Frame)
			{
				wTemp1 = (Delta*u8LEDSpecialModeStep)/Frame;

				if (TargetColor >= CurrentColor)
				{
					LEDSpecialBuf[i].Color[j] = CurrentColor + wTemp1;
				}
				else
				{
					LEDSpecialBuf[i].Color[j] = CurrentColor - wTemp1;
				}
			}
			else
			{
				LEDSpecialBuf[i].Color[j] = TargetColor;
			}
		}
	}

	//u8LEDSpecialModeDlyCnt = 4;
	u8LEDSpecialModeDlyCnt = 3;
	u8LEDSpecialModeStep++;

	if (u8LEDSpecialModeStep>=Frame)
	{
		u8LEDSpecialModeStep = 0;
		u8LEDSpecialModeIndex++;

		if (u8LEDSpecialModeIndex >= u8LEDSpecialModeTableSize)
		{
			if (u8LEDSpecialModeRunCnt && IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
			{
				if (u8LEDSpecialModeRunCnt)
				{
					u8LEDSpecialModeRunCnt--;
				}

				LedPwrOnAnimationDefaultLoad(0);
			}
			else
			{
				/* End */
				u8LEDSpecialModeRunCnt = 0;
				u8LEDSpecialModeIndex = 0;
				CLEAR_MASK(u8LEDSpecialMode, LedPwrOn_Animation+LedLoadPwrOnDefault);
				LedPwrOnDelaySyncDefaultInit();
			}
		}
	}

	LedPwrOnAnimationColorSet();
}

/**
 * @brief Handles special control logic for Four Zone LED every 10ms.
 *
 * This function checks the current SKU, LED initialization status, and special mode flags.
 * If the conditions are met, it executes specific LED animations or delay synchronization
 * routines based on the active special mode bits.
 *
 * - If the power-on animation mode is set, runs the power-on animation color sequence.
 * - If the power-on delay sync mode is set, runs the default delay synchronization routine.
 * - If none of the special modes are active or prerequisites are not met, the function exits.
 *
 * @note This function should be called periodically every 10ms.
 */
void FourZoneLed_SpecialCtrlT10ms(void)
{
	if ((u8SKU_ID != FourZone_RGB) || (LED_Init != Init_Done) || (!u8LEDSpecialMode))
	{
		return;
	}

	if (IS_MASK_SET(u8LEDSpecialMode, LedPwrOn_Animation))
	{
		LedPwrOnAnimationColorRun();
		return;
	}

	if (IS_MASK_SET(u8LEDSpecialMode, LedPwrOn_DelaySync))
	{
		LedPwrOnDelaySyncDefaultRun();
		return;
	}
}

#endif
#if (HP_4ZONE_OGH_RGB_PATCH)
const Led_RGB OGH_Org_Color[] =
{
	{ 234,   0,  42 },	/* Red				0xEA/0x00/0x2A	*/
	{ 249,  53,  15 },	/* Omen Red			0xF9/0x35/0x0F	*/
	{ 250, 113,  15 },	/* Orange			0xFA/0x71/0x0F	*/
	{ 250, 172,  15 },	/* Mustard			0xFA/0xAC/0x0F	*/
	{ 250, 211,  15 },	/* Yellow			0xFA/0xD3/0x0F	*/
	{ 250, 250,  15 },	/* Bright Yellow	0xFA/0xFA/0x0F	*/
	{ 132, 250,  15 },	/* Lime				0x84/0xFA/0x0F	*/
	{  15, 250,  54 },	/* Green			0x0F/0xFA/0x36	*/
	{  15, 250, 132 },	/* Teal				0x0F/0xFA/0x84	*/
	{  15, 250, 211 },	/* Cyan				0x0F/0xFA/0xD3	*/
	{  15, 211, 250 },	/* Baby Blue		0x0F/0xD3/0xFA	*/
	{  15, 132, 250 },	/* Blue				0x0F/0x84/0xFA	*/
	{  15,  54, 250 },	/* Dark Bule		0x0F/0x36/0xFA	*/
	{ 113,  15, 250 },	/* Purple			0x71/0x0F/0xFA	*/
	{ 191,  15, 250 },	/* Magenta			0xBF/0x0F/0xFA	*/
	{ 250,  15, 231 },	/* Pink				0xFA/0x0F/0xE7	*/
	{ 250,  15, 132 },	/* Barbie			0xFA/0x0F/0x84	*/
	{ 255, 255, 255 },	/* White			0xFF/0xFF/0xFF	*/
};

const Led_RGB OGH_Patch_Color[] =
{
	{ 255,   0,   0 },	/* Red				0xFF/0x00/0x00	*/
	{ 255,  15,   1 },	/* Omen Red			0xFF/0x0F/0x01	*/
	{ 255,  50,   0 },	/* Orange			0xFF/0x32/0x00	*/
	{ 255, 133,   0 },	/* Mustard			0xFF/0x85/0x00	*/
	{ 255, 180,   0 },	/* Yellow			0xFF/0xB4/0x00	*/
	{ 255, 255,  10 },	/* Bright Yellow	0xFF/0xFF/0x0A	*/
	{  90, 255,   5 },	/* Lime				0x5A/0xFF/0x05	*/
	{  20, 255,   5 },	/* Green			0x14/0xFF/0x05	*/
	{  40, 255,  50 },	/* Teal				0x28/0xFF/0x32	*/
	{  15, 255, 120 },	/* Cyan				0x0F/0xFF/0x78	*/
	{   0,   0,   0 },	/* Baby Blue		*/
	{   0,  50, 150 },	/* Blue				0x00/0x32/0x96	*/
	{   0,   0, 255 },	/* Dark Bule		0x00/0x00/0xFF	*/
	{  90,   0, 255 },	/* Purple			0x5A/0x00/0xFF	*/
	{   0,   0,   0 },	/* Magenta			*/
	{   0,   0,   0 },	/* Pink				*/
	{   0,   0,   0 },	/* Barbie			*/
	{   0,   0,   0 },	/* White			*/
};
#endif

void FourZoneLed_OGH_RGB_Patch(UINT8 *RGB_Org, UINT8 *RGB_Mod)
{
#if (HP_4ZONE_OGH_RGB_PATCH)
	UINT8 i, j;

	/* i = 0~3 => Zone1/2/3/4 */
	for (i = 0; i < 4; i++)
	{
		if (IS_MASK_CLEAR(OGH_RGB_Patch_MISC, SkipPatch))
		{
			/* Set orignal OGH RGB first */
			*((RGB_Mod+(i*3))+0) = *((RGB_Org+(i*3))+0);		/* Red		*/
			*((RGB_Mod+(i*3))+1) = *((RGB_Org+(i*3))+1);		/* Green	*/
			*((RGB_Mod+(i*3))+2) = *((RGB_Org+(i*3))+2);		/* Blue 	*/

			/* To find OGH path color */
			for (j = 0; j < (sizeof(OGH_Org_Color)/sizeof(Led_RGB)); j++)
			{
				if ((OGH_Org_Color[j].Red == *((RGB_Org+(i*3))+0))
						&& (OGH_Org_Color[j].Green == *((RGB_Org+(i*3))+1))
						&& (OGH_Org_Color[j].Blue == *((RGB_Org+(i*3))+2)))
				{
					if ((OGH_Patch_Color[j].Red == 0x00)
							&& (OGH_Patch_Color[j].Green == 0x00)
							&& (OGH_Patch_Color[j].Blue == 0x00))
					{
						/* If RGB patch code = 0x00, use orignal OGH RGB */
						*((RGB_Mod+(i*3))+0) = *((RGB_Org+(i*3))+0);		/* Red		*/
						*((RGB_Mod+(i*3))+1) = *((RGB_Org+(i*3))+1);		/* Green	*/
						*((RGB_Mod+(i*3))+2) = *((RGB_Org+(i*3))+2);		/* Blue		*/
					}
					else
					{
						*((RGB_Mod+(i*3))+0) = OGH_Patch_Color[j].Red;
						*((RGB_Mod+(i*3))+1) = OGH_Patch_Color[j].Green;
						*((RGB_Mod+(i*3))+2) = OGH_Patch_Color[j].Blue;
					}

					break;
				}
			}
		}
		else
		{
			/* Skip OGH RGB patch */
			*((RGB_Mod+(i*3))+0) = *((RGB_Org+(i*3))+0);		/* Red		*/
			*((RGB_Mod+(i*3))+1) = *((RGB_Org+(i*3))+1);		/* Green	*/
			*((RGB_Mod+(i*3))+2) = *((RGB_Org+(i*3))+2);		/* Blue		*/
		}
	}

#else
	UINT8 i;

	/* i = 0~3 => Zone1/2/3/4 */
	for (i = 0; i < 4; i++)
	{
		*((RGB_Mod+(i*3))+0) = *((RGB_Org+(i*3))+0);		/* Red		*/
		*((RGB_Mod+(i*3))+1) = *((RGB_Org+(i*3))+1);		/* Green	*/
		*((RGB_Mod+(i*3))+2) = *((RGB_Org+(i*3))+2);		/* Blue		*/
	}

#endif
}
#endif

#if (HP_4ZONE_DIAG_WAVE_TEST)
/* From centre to sides */
const Diag_Test_Mode LEDWaveTest_0[] =
{
	{{   0,   0,   0,   0}},
	{{	 0, 100,   0,	0}},
	{{ 100, 100, 100, 100}},
	{{ 100,   0, 100, 100}},
};

/* From sides to centre */
const Diag_Test_Mode LEDWaveTest_1[] =
{
	{{   0,   0,   0,   0}},
	{{ 100,   0, 100, 100}},
	{{ 100, 100, 100, 100}},
	{{	 0, 100,   0,	0}},
};

/* From right to left */
const Diag_Test_Mode LEDWaveTest_2[] =
{
	{{   0,   0,   0,   0}},
	{{ 100,   0,   0,   0}},
	{{ 100, 100,   0,   0}},
	{{ 100, 100, 100, 100}},
	{{   0, 100, 100, 100}},
	{{	 0,   0, 100, 100}},
};

/* From left to right */
const Diag_Test_Mode LEDWaveTest_3[] =
{
	{{   0,   0,   0,   0}},
	{{   0,   0, 100, 100}},
	{{   0, 100, 100, 100}},
	{{ 100, 100, 100, 100}},
	{{ 100, 100,   0,   0}},
	{{ 100,   0,   0,   0}},
};

void ClearHPDiagKBLedTestMode(void)
{
	u8Led4ZoneWaveTestCmd = 0;
	u8Led4ZoneWaveMode = 0;
	u8Led4ZoneTestMode = 0;
	u8Led4ZoneTestDelay = 0;
	u8Led4ZoneTestDir = 0;
	u8Led4ZoneTesIndex = 0;
	u8Led4ZoneTestRed = 0;
	u8Led4ZoneTestGreen = 0;
	u8Led4ZoneTestBlue = 0;
}

void HPDiagKBLedTestMode(void)
{
	if ((u8SKU_ID == FourZone_RGB) && IS_MASK_SET(u8BIOS_OPTION_MODE, uefi_F2_HP_diag))
	{
		if (u8Led4ZoneWaveTestCmd)
		{
			if (u8Led4ZoneWaveTestCmd == TestMode_Enable)
			{
				u8Led4ZoneTestDir = u8Led4ZoneWaveMode;
				u8Led4ZoneTestMode = WaveTest_Enable;
			}

			if (u8Led4ZoneWaveTestCmd == TestMode_Disable)
			{
				ClearHPDiagKBLedTestMode();
				LedWmiModeReset();
			}

			u8Led4ZoneWaveTestCmd = 0x00;
		}

		if (IS_MASK_SET(u8Led4ZoneTestMode, WaveTest_Enable))
		{
#if 0// 1
			u8Led4ZoneTestRed = u8Red_Color0;
			u8Led4ZoneTestGreen = u8Green_Color0;
			u8Led4ZoneTestBlue = u8Blue_Color0;
#endif
			ProcessTestModeLed();
			LedPwrOnAnimationColorSet();
		}
	}
	else
	{
		/* Not 4 zone KB or System not in UEFI F2 diag mode */
		ClearHPDiagKBLedTestMode();
	}
}

void ProcessTestModeLed(void)
{
	const Diag_Test_Mode *LED_Test;
	UINT8 u8LED_Test_Size;

	if (IS_MASK_CLEAR(u8Led4ZoneTestMode, WaveTest_Init))
	{
		SET_MASK(u8Led4ZoneTestMode, WaveTest_Init);
		u8Led4ZoneTesIndex = 0;
		u8Led4ZoneTestDelay = 0;
		u8KBLed_Timer = 0x00;
		u8KBLed_Event = 0x00;
	}

	switch (u8Led4ZoneTestDir)
	{
	case From_Centre_To_Sides:
	default:
		LED_Test = LEDWaveTest_0;
		u8LED_Test_Size = (sizeof(LEDWaveTest_0)/(sizeof(Diag_Test_Mode)));
		break;

	case From_Sides_To_Centre:
		LED_Test = LEDWaveTest_1;
		u8LED_Test_Size = (sizeof(LEDWaveTest_1)/(sizeof(Diag_Test_Mode)));
		break;

	case From_Right_To_Left:
		LED_Test = LEDWaveTest_2;
		u8LED_Test_Size = (sizeof(LEDWaveTest_2)/(sizeof(Diag_Test_Mode)));
		break;

	case From_Left_To_Right:
		LED_Test = LEDWaveTest_3;
		u8LED_Test_Size = (sizeof(LEDWaveTest_3)/(sizeof(Diag_Test_Mode)));
		break;
	}

	LEDSpecialBuf[0].Color[0] = ((int)LED_Test[u8Led4ZoneTesIndex].color[0]*u8Led4ZoneTestRed)/100;
	LEDSpecialBuf[0].Color[1] = ((int)LED_Test[u8Led4ZoneTesIndex].color[0]*u8Led4ZoneTestGreen)/100;
	LEDSpecialBuf[0].Color[2] = ((int)LED_Test[u8Led4ZoneTesIndex].color[0]*u8Led4ZoneTestBlue)/100;
	LEDSpecialBuf[1].Color[0] = ((int)LED_Test[u8Led4ZoneTesIndex].color[1]*u8Led4ZoneTestRed)/100;
	LEDSpecialBuf[1].Color[1] = ((int)LED_Test[u8Led4ZoneTesIndex].color[1]*u8Led4ZoneTestGreen)/100;
	LEDSpecialBuf[1].Color[2] = ((int)LED_Test[u8Led4ZoneTesIndex].color[1]*u8Led4ZoneTestBlue)/100;
	LEDSpecialBuf[2].Color[0] = ((int)LED_Test[u8Led4ZoneTesIndex].color[2]*u8Led4ZoneTestRed)/100;
	LEDSpecialBuf[2].Color[1] = ((int)LED_Test[u8Led4ZoneTesIndex].color[2]*u8Led4ZoneTestGreen)/100;
	LEDSpecialBuf[2].Color[2] = ((int)LED_Test[u8Led4ZoneTesIndex].color[2]*u8Led4ZoneTestBlue)/100;
	LEDSpecialBuf[3].Color[0] = ((int)LED_Test[u8Led4ZoneTesIndex].color[3]*u8Led4ZoneTestRed)/100;
	LEDSpecialBuf[3].Color[1] = ((int)LED_Test[u8Led4ZoneTesIndex].color[3]*u8Led4ZoneTestGreen)/100;
	LEDSpecialBuf[3].Color[2] = ((int)LED_Test[u8Led4ZoneTesIndex].color[3]*u8Led4ZoneTestBlue)/100;

	if (u8Led4ZoneTestDelay < 10)	/* Time duration: 1 second */
	{
		u8Led4ZoneTestDelay++;
		return;
	}
	else
	{
		u8Led4ZoneTestDelay = 0 ;
	}

	if ((u8Led4ZoneTesIndex+1) >= u8LED_Test_Size)
	{
		u8Led4ZoneTesIndex = 0;
	}
	else
	{
		u8Led4ZoneTesIndex++;
	}
}
#endif

#endif

#if (HP_4ZONE_ANIMATION_26C1)

const BL_Addr Led_4Zone_Addresstable[] =
{
	//		Address				ACK
#ifdef SUPPORT_LEDDRV_TLC59116
	{TLC_SMB_ADDR,		TLC59116_Addr,	TLC59116_Led_Init},	// Bit0 ; OMEN set 1 ; Victus17 set 0
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B
	{NXP_SMB_ADDR,		NXP9955B_Addr,	NXP9955B_Led_Init},	// Bit1 ; OMEN set 1 ; Victus17 set 0
#endif
#ifdef SUPPORT_LEDDRV_NCT7362
	{NCT7362_SMB_ADDR,	NCT7362Y_Addr,	NCT7362_Led_Init},	// Bit2 ; OMEN set 0 ; Victus17 set 1
#endif
};

/**
 * @brief Scans and initializes 4-zone keyboard backlight addresses.
 *
 * Iterates through the Led_4Zone_Addresstable array, attempting to communicate with each device
 * using I2CCompatibleWrite2Read. If a device responds, its corresponding ACK bit is set in LED_Address,
 * its initialization function is called, and the LED_Init flag is set to Init_Done.
 */
void KB_BL_4ZoneAddrScanT50ms(void)
{
	BYTE i;

	for (i = 0x00; i < (sizeof(Led_4Zone_Addresstable)/sizeof(BL_Addr)); i++)
	{
		if (I2CCompatibleWrite2Read(SmLed_Ch, Led_4Zone_Addresstable[i].Address, 1, 0, 0, 0))
		{
			SET_MASK(LED_Address, Led_4Zone_Addresstable[i].ACK);
			(Led_4Zone_Addresstable[i].Init)();
			LED_Init = Init_Done;
		}
	}
}

/**
 * @brief Initializes the keyboard LED power and color settings.
 *
 * This function sets up the default color mode, color values for four zones,
 * and brightness levels for the keyboard LEDs. It also initializes the LED driver
 * hardware if supported (TLC59116, NXP9955B, NCT7362). If HP 4-zone color tuning
 * is enabled, it sets up the default RGB values for 18 predefined color presets.
 *
 * The function should be called during system initialization to ensure the keyboard
 * backlight is configured with the correct default values and hardware is properly initialized.
 *
 * @note This function relies on several global variables and conditional compilation
 *       flags to determine which hardware and features are initialized.
 */
void KBLedPowerInit(void)
{
	u8Wmi_ColorMode = Mode0;
	u8ColorMode = u8Wmi_ColorMode;
	/* OGH FourZone Default Value */
	u8Wmi_Brightness = 0;
	u8Wmi_Brightness_ON_OFF = u8Wmi_Brightness;
	u8Wmi_Brightness_ON_OFF_back = u8Wmi_Brightness;
#ifdef SUPPORT_LEDDRV_TLC59116
	TLC59116_Initial_Data();
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B
	NXP9955B_Initial_Data();
#endif
#ifdef SUPPORT_LEDDRV_NCT7362
	NCT7362_Initial_Data();
#endif
}

/**
 * @brief Clears the LED buffer for the currently selected LED driver.
 *
 * This function checks the current LED driver address (LED_Address) and calls the appropriate
 * function to clear the LED buffer for the corresponding driver. Supported drivers are
 * conditionally compiled based on the following macros:
 * - SUPPORT_LEDDRV_TLC59116: Calls TLC59116_ClearAllLedBuffer() if TLC59116_Addr is selected.
 * - SUPPORT_LEDDRV_NXP9955B: Calls NXP9955B_ClearAllLedBuffer() if NXP9955B_Addr is selected.
 * - SUPPORT_LEDDRV_NCT7362: Calls NCT7362_ClearAllLedBuffer() if NCT7362Y_Addr is selected.
 *
 * @note Ensure that the appropriate SUPPORT_LEDDRV_* macros are defined to enable support
 *       for the corresponding LED drivers.
 */
void ClearLEDBuffer(void)
{
	switch (LED_Address)
	{
#ifdef SUPPORT_LEDDRV_TLC59116

	case TLC59116_Addr :
		TLC59116_ClearAllLedBuffer();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B

	case NXP9955B_Addr :
		NXP9955B_ClearAllLedBuffer();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NCT7362

	case NCT7362Y_Addr :
		NCT7362_ClearAllLedBuffer();
		break;
#endif
	}
}

/**
 * @brief Resets the WMI (Windows Management Instrumentation) mode for the currently selected LED driver.
 *
 * This function checks the current LED driver address (LED_Address) and calls the appropriate
 * reset function for the detected LED driver. Supported drivers include TLC59116, NXP9955B, and NCT7362,
 * depending on which macros are enabled at compile time.
 *
 * The function does nothing if the current LED driver address does not match any supported driver.
 *
 */
void LedWmiModeReset(void)
{
	switch (LED_Address)
	{
#ifdef SUPPORT_LEDDRV_TLC59116

	case TLC59116_Addr :
		TLC59116_LedWmiModeReset();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B

	case NXP9955B_Addr :
		NXP9955B_LedWmiModeReset();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NCT7362

	case NCT7362Y_Addr :
		NCT7362_LedWmiModeReset();
		break;
#endif
	}
}

/**
 * @brief Sets the LED pattern for WMI Mode 4 based on the specified brightness percentage.
 *
 * This function selects the appropriate LED driver based on the current LED address
 * and applies the WMI Mode 4 pattern with the given brightness percentage.
 * The function supports multiple LED drivers, including TLC59116, NXP9955B, and NCT7362,
 * depending on the compile-time configuration.
 *
 * @param percent The brightness percentage to set for the WMI Mode 4 pattern (0-100).
 */
void LedWmiMode4Pattern(UINT8 percent)
{
	switch (LED_Address)
	{
#ifdef SUPPORT_LEDDRV_TLC59116

	case TLC59116_Addr :
		TLC59116_LedWmiMode4Pattern(percent);
		break;
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B

	case NXP9955B_Addr :
		NXP9955B_LedWmiMode4Pattern(percent);
		break;
#endif
#ifdef SUPPORT_LEDDRV_NCT7362

	case NCT7362Y_Addr :
		NCT7362_LedWmiMode4Pattern(percent);
		break;
#endif
	}
}

/**
 * @brief Controls the four-zone LED configuration for different LED driver ICs.
 *
 * This function selects the appropriate four-zone control routine based on the current
 * LED driver address (`LED_Address`). It supports multiple LED driver ICs, such as TLC59116,
 * NXP9955B, and NCT7362, depending on which drivers are enabled at compile time.
 *
 * The function delegates the actual control logic to the corresponding driver-specific
 * function for each supported IC.
 *
 * @note The available driver routines are included conditionally based on the
 *       SUPPORT_LEDDRV_TLC59116, SUPPORT_LEDDRV_NXP9955B, and SUPPORT_LEDDRV_NCT7362
 *       preprocessor macros.
 */
void NewFactoryFourZoneControl(void)
{
	switch (LED_Address)
	{
#ifdef SUPPORT_LEDDRV_TLC59116

	case TLC59116_Addr :
		TLC59116_New_Factory_4Zone_Control();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B

	case NXP9955B_Addr :
		NXP9955B_New_Factory_4Zone_Control();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NCT7362

	case NCT7362Y_Addr :
		NCT7362_New_Factory_4Zone_Control();
		break;
#endif
	}
}

/**
 * @brief Controls the lighting for four zones using the specified RGB values.
 *
 * This function selects the appropriate LED driver based on the global LED_Address
 * and applies the specified Red, Green, and Blue intensity values to control the
 * lighting of four zones. The actual implementation is delegated to the driver-specific
 * function depending on the hardware support enabled at compile time.
 *
 * @param Red   The intensity value for the red color channel (0-255).
 * @param Green The intensity value for the green color channel (0-255).
 * @param Blue  The intensity value for the blue color channel (0-255).
 */
void FactoryFourZoneLightingControl(UINT8 Red, UINT8 Green, UINT8 Blue)
{
	switch (LED_Address)
	{
#ifdef SUPPORT_LEDDRV_TLC59116

	case TLC59116_Addr :
		TLC59116_Factory_4Zone_Lighting_Control(Red, Green, Blue);
		break;
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B

	case NXP9955B_Addr :
		NXP9955B_Factory_4Zone_Lighting_Control(Red, Green, Blue);
		break;
#endif
#ifdef SUPPORT_LEDDRV_NCT7362

	case NCT7362Y_Addr :
		NCT7362_Factory_4Zone_Lighting_Control(Red, Green, Blue);
		break;
#endif
	}
}

/**
 * @brief Exits the factory four-zone LED control mode.
 *
 * This function clears the LED buffer and resets the LED WMI mode,
 * restoring the LED system to its default state after factory four-zone control operations.
 */
void ExitFactoryFourZoneControl(void)
{
	ClearLEDBuffer();
	LedWmiModeReset();
}


#if (HP_4ZONE_OGH_RGB_PATCH)
const Led_RGB OGH_Org_Color[] =
{
	{ 234,   0,  42 },	/* Red				0xEA/0x00/0x2A	*/
	{ 249,  53,  15 },	/* Omen Red			0xF9/0x35/0x0F	*/
	{ 250, 113,  15 },	/* Orange			0xFA/0x71/0x0F	*/
	{ 250, 172,  15 },	/* Mustard			0xFA/0xAC/0x0F	*/
	{ 250, 211,  15 },	/* Yellow			0xFA/0xD3/0x0F	*/
	{ 250, 250,  15 },	/* Bright Yellow	0xFA/0xFA/0x0F	*/
	{ 132, 250,  15 },	/* Lime				0x84/0xFA/0x0F	*/
	{  15, 250,  54 },	/* Green			0x0F/0xFA/0x36	*/
	{  15, 250, 132 },	/* Teal				0x0F/0xFA/0x84	*/
	{  15, 250, 211 },	/* Cyan				0x0F/0xFA/0xD3	*/
	{  15, 211, 250 },	/* Baby Blue		0x0F/0xD3/0xFA	*/
	{  15, 132, 250 },	/* Blue				0x0F/0x84/0xFA	*/
	{  15,  54, 250 },	/* Dark Bule		0x0F/0x36/0xFA	*/
	{ 113,  15, 250 },	/* Purple			0x71/0x0F/0xFA	*/
	{ 191,  15, 250 },	/* Magenta			0xBF/0x0F/0xFA	*/
	{ 250,  15, 231 },	/* Pink				0xFA/0x0F/0xE7	*/
	{ 250,  15, 132 },	/* Barbie			0xFA/0x0F/0x84	*/
	{ 255, 255, 255 },	/* White			0xFF/0xFF/0xFF	*/
};

const Led_RGB OGH_Patch_Color[] =
{
	{ 255,   0,   0 },	/* Red				0xFF/0x00/0x00	*/
	{ 255,  15,   1 },	/* Omen Red			0xFF/0x0F/0x01	*/
	{ 255,  50,   0 },	/* Orange			0xFF/0x32/0x00	*/
	{ 255, 133,   0 },	/* Mustard			0xFF/0x85/0x00	*/
	{ 255, 180,   0 },	/* Yellow			0xFF/0xB4/0x00	*/
	{ 255, 255,  10 },	/* Bright Yellow	0xFF/0xFF/0x0A	*/
	{  90, 255,   5 },	/* Lime				0x5A/0xFF/0x05	*/
	{  20, 255,   5 },	/* Green			0x14/0xFF/0x05	*/
	{  40, 255,  50 },	/* Teal				0x28/0xFF/0x32	*/
	{  15, 255, 120 },	/* Cyan				0x0F/0xFF/0x78	*/
	{   0,   0,   0 },	/* Baby Blue		*/
	{   0,  50, 150 },	/* Blue				0x00/0x32/0x96	*/
	{   0,   0, 255 },	/* Dark Bule		0x00/0x00/0xFF	*/
	{  90,   0, 255 },	/* Purple			0x5A/0x00/0xFF	*/
	{   0,   0,   0 },	/* Magenta			*/
	{   0,   0,   0 },	/* Pink				*/
	{   0,   0,   0 },	/* Barbie			*/
	{   0,   0,   0 },	/* White			*/
};
#endif

void FourZoneLed_OGH_RGB_Patch(UINT8 *RGB_Org, UINT8 *RGB_Mod)
{
#if (HP_4ZONE_OGH_RGB_PATCH)
	UINT8 i, j;

	/* i = 0~3 => Zone1/2/3/4 */
	for (i = 0; i < 4; i++)
	{
		if (IS_MASK_CLEAR(OGH_RGB_Patch_MISC, SkipPatch))
		{
			/* Set orignal OGH RGB first */
			*((RGB_Mod+(i*3))+0) = *((RGB_Org+(i*3))+0);		/* Red		*/
			*((RGB_Mod+(i*3))+1) = *((RGB_Org+(i*3))+1);		/* Green	*/
			*((RGB_Mod+(i*3))+2) = *((RGB_Org+(i*3))+2);		/* Blue 	*/

			/* To find OGH path color */
			for (j = 0; j < (sizeof(OGH_Org_Color)/sizeof(Led_RGB)); j++)
			{
				if ((OGH_Org_Color[j].Red == *((RGB_Org+(i*3))+0))
						&& (OGH_Org_Color[j].Green == *((RGB_Org+(i*3))+1))
						&& (OGH_Org_Color[j].Blue == *((RGB_Org+(i*3))+2)))
				{
					if ((OGH_Patch_Color[j].Red == 0x00)
							&& (OGH_Patch_Color[j].Green == 0x00)
							&& (OGH_Patch_Color[j].Blue == 0x00))
					{
						/* If RGB patch code = 0x00, use orignal OGH RGB */
						*((RGB_Mod+(i*3))+0) = *((RGB_Org+(i*3))+0);		/* Red		*/
						*((RGB_Mod+(i*3))+1) = *((RGB_Org+(i*3))+1);		/* Green	*/
						*((RGB_Mod+(i*3))+2) = *((RGB_Org+(i*3))+2);		/* Blue		*/
					}
					else
					{
						*((RGB_Mod+(i*3))+0) = OGH_Patch_Color[j].Red;
						*((RGB_Mod+(i*3))+1) = OGH_Patch_Color[j].Green;
						*((RGB_Mod+(i*3))+2) = OGH_Patch_Color[j].Blue;
					}

					break;
				}
			}
		}
		else
		{
			/* Skip OGH RGB patch */
			*((RGB_Mod+(i*3))+0) = *((RGB_Org+(i*3))+0);		/* Red		*/
			*((RGB_Mod+(i*3))+1) = *((RGB_Org+(i*3))+1);		/* Green	*/
			*((RGB_Mod+(i*3))+2) = *((RGB_Org+(i*3))+2);		/* Blue		*/
		}
	}

#else
	UINT8 i;

	/* i = 0~3 => Zone1/2/3/4 */
	for (i = 0; i < 4; i++)
	{
		*((RGB_Mod+(i*3))+0) = *((RGB_Org+(i*3))+0);		/* Red		*/
		*((RGB_Mod+(i*3))+1) = *((RGB_Org+(i*3))+1);		/* Green	*/
		*((RGB_Mod+(i*3))+2) = *((RGB_Org+(i*3))+2);		/* Blue		*/
	}

#endif
}

#endif


