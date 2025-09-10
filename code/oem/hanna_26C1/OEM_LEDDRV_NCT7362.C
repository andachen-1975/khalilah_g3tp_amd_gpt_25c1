/*-----------------------------------------------------------------------------
 * TITLE: OEM_LEDDRV_NCT7362.C
 *
 * Copyright (c) 1988-2022, Quanta Computer Corporation. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Corporation.
 *---------------------------------------------------------------------------*/
#include "..\include.h"
#include "oem_include.h"

#if (LIGHTING_CONTROL)
#ifdef SUPPORT_LEDDRV_NCT7362

/*
 * Local Parameter Process Definition
 */
#define DEBUG_KBLED            		FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_KBLED)
	#define KbledRamDebug(x)      	RamDebug(x)
#else
	#define KbledRamDebug(x)      	{}
#endif

const UINT8 NCT_Led_4Zone_Controltable[] =
{
#ifdef KBBL_ZONE_INVERSE
	NCT_Zone4_Red	,
	NCT_Zone4_Green	,
	NCT_Zone4_Blue	,
	NCT_Zone3_Red	,
	NCT_Zone3_Green	,
	NCT_Zone3_Blue	,
	NCT_Zone2_Red	,
	NCT_Zone2_Green	,
	NCT_Zone2_Blue	,
	NCT_Zone1_Red	,
	NCT_Zone1_Green	,
	NCT_Zone1_Blue	,
#else
	NCT_Zone1_Red	,
	NCT_Zone1_Green	,
	NCT_Zone1_Blue	,
	NCT_Zone2_Red	,
	NCT_Zone2_Green	,
	NCT_Zone2_Blue	,
	NCT_Zone3_Red	,
	NCT_Zone3_Green	,
	NCT_Zone3_Blue	,
	NCT_Zone4_Red	,
	NCT_Zone4_Green	,
	NCT_Zone4_Blue	,
#endif
};

/**
 * @brief Initializes the NCT7362 LED driver and configures GPIO polarity for LED control.
 *
 * This function performs the following steps:
 * - Checks if the LED address and event conditions are met; returns early if not.
 * - Checks BIOS option mode and SKU ID to determine if initialization should proceed.
 * - Sets debug information and initializes the LED driver state.
 * - Configures the polarity of GPIO #0 and GPIO #1 to PWM mode via I2C.
 * - If power-on animation is enabled and active, runs the animation and returns.
 * - Sets LED patterns based on the current color mode and keyboard LED status.
 * - Turns on/off the LEDs as required and logs the operation.
 *
 * @note This function depends on several global variables and macros for hardware state,
 *       and interacts with the NCT7362 LED controller over I2C.
 */
void NCT7362_Led_Init(void)
{
	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr) || IS_MASK_SET(u8KBLed_Event, CS_Leave_LED))
	{
		return;
	}

	if ((u8SKU_ID == OneZone_White) || (IS_MASK_SET(LED_Driver, NCT7362Y_INIT)))
	{
		return;
	}

	KbledRamDebug(0x10);
	LED_Driver = 0;
	SET_MASK(LED_Driver, NCT7362Y_INIT);
	SET_MASK(LED_Driver, NCT7362Y_STOP);
	/* Setup polarity of GPIO #0 */
	I2C_WR_BUFFER[0] = NCT7362_REG_GPIO0_DOUT_POL;
	I2C_WR_BUFFER[1] = 0xFF;	// GPIO 0/1/2/3 = PWM
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR, 2, &I2C_WR_BUFFER[0], 0, 0);
	/* Setup polarity of GPIO #1 */
	I2C_WR_BUFFER[0] = NCT7362_REG_GPIO1_DOUT_POL;
	I2C_WR_BUFFER[1] = 0xFF;	// GPIO 0/1/2/3 = PWM
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR, 2, &I2C_WR_BUFFER[0], 0, 0);
#if (HP_4ZONE_PWRON_ANIMATION)

	if (IS_MASK_SET(u8LEDSpecialMode, LedPwrOn_Animation))
	{
		CLEAR_MASK(u8LEDSpecialMode, LedPwrOn_Animation);
		NCT7362_LedWmiMode4Pattern(0);
		NCT7362_Led_On_Off();		/* set all channels on */
		SET_MASK(u8LEDSpecialMode, LedPwrOn_Animation);
		return;
	}

#endif

	switch (u8ColorMode)
	{
	case Mode0:
	case Mode1:
	case Mode2:
		if (u8KBLed_Status == KBBL_FULL)
		{
			NCT7362_LedWmiMode4Pattern(100);
		}
		else if (u8KBLed_Status == KBBL_HALF)
		{
			NCT7362_LedWmiMode4Pattern(50);
		}
		else
		{
			NCT7362_LedWmiMode4Pattern(0);
		}

		break;

	default:
		break;
	}

	NCT7362_Led_On_Off();
	KbledRamDebug(0x11);
}

/**
 * @brief Handles the LED task reload for the NCT7362 OGH LED driver.
 *
 * This function manages the state and behavior of the keyboard backlight LED
 * based on various system and command flags. It performs the following actions:
 * - Checks if the LED address is valid; returns early if not.
 * - Handles BIOS OK command by updating color mode and clearing relevant flags.
 * - Detects changes in the OMCC lighting mode (STATIC/OFF) and updates
 *   backlight status, brightness, and related system flags accordingly.
 * - Clears OOBE (Out-Of-Box Experience) status when a new OGH command is received.
 * - Updates internal state variables to reflect the current LED and system status.
 *
 * Debug information is sent at key points for diagnostic purposes.
 */
void NCT7362_OGH_Led_Task_Reload(void)
{
	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr))
	{
		return;
	}

	KbledRamDebug(0x12);

	if (IS_MASK_SET(u8Led_WmiCmd, Led_Bios_OK))
	{
		u8ColorMode = u8Wmi_ColorMode;
		CLEAR_MASK(LED_Driver, NCT7362Y_STOP);
		CLEAR_MASK(u8Led_WmiCmd, Led_Bios_OK);
	}

	//OMCC Lighting MODE STATIC/OFF change>>>>>
	//if (u8Wmi_Brightness_ON_OFF_back != u8Wmi_Brightness_ON_OFF)
	if (IS_MASK_SET(u8Wmi_Brightness_ON_OFF_back, OMCC_ON_OFF) != IS_MASK_SET(u8Wmi_Brightness_ON_OFF, OMCC_ON_OFF))
	{
		/* Clear OOBE status when OGH cmd is coming */
		CLEAR_MASK(u8SYS_MODEL, oobe_status);
		CLEAR_MASK(u8SYSTEM_FLAG1, oobe_kbled_status);
		CLEAR_MASK(u8KBLed_Event, KB_BL_OFF_BY_Timeout);
		u8KBLed_Timer = 0;
#if (HP_25C2_RGB_KB_OOBE_ANIMATION)
		u8LEDSpecialModeForce = FALSE;
#endif

		if (IS_MASK_SET(u8Wmi_Brightness_ON_OFF, OMCC_ON_OFF))
		{
			if (u8KBLed_Status_Last == KBBL_OFF)
			{
				u8Wmi_Brightness = 100;
				u8KBLed_Status = KBBL_FULL;
				u8KBLed_Status_Last = KBBL_FULL;
			}
		}
		else
		{
			u8Wmi_Brightness = 0;
			u8KBLed_Status = KBBL_OFF;
			u8KBLed_Status_Last = KBBL_OFF;
		}

		u8Wmi_Brightness_ON_OFF_back = u8Wmi_Brightness_ON_OFF;
	}

	//OMCC Lighting MODE STATIC/OFF change<<<<<
	KbledRamDebug(0x13);
}

/**
 * @brief Handles the LED lighting task for a 4-zone keyboard using the NCT7362 controller.
 *
 * This function manages the LED update process for a 4-zone keyboard. It performs several checks:
 * - Verifies if the LED address is valid.
 * - Skips processing if the factory LED test mode is active.
 * - Checks system state and various flags to determine if the LED color mode should be reloaded.
 * - If conditions are met and the color mode is Mode0, updates the RGB values and sets a stop flag.
 *
 * Debug information is logged at key points for diagnostic purposes.
 *
 * @note The function is intended to be called periodically as part of the keyboard lighting task.
 */
void NCT7362_OGH_Led_Task_4ZoneKBLighting(void)
{
	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr))
	{
		return;
	}

	if (u8FACTORY_LED_TEST1 & 0x80)          //for factory LED test
	{
		return;
	}

	KbledRamDebug(0x14);

	/* BIOS will set wmi command ok bit5 after wmi called,
	 * then EC will do the reload led color mode, once reloaded clear bit5.
	 */
	if (SystemIsS0
			&& IS_MASK_SET(LED_Driver, NCT7362Y_INIT)
			/* NEED TO CHECK 0430 */
			&& IS_MASK_CLEAR(u8EVENT_STATUS, evt_lid)
			&& (!u8HOST_CS_FLAG)
			&& IS_MASK_SET(u8HP_WMI0, sys_screen_on)
			/* NEED TO CHECK 0430 */
	   )
	{
		switch (u8ColorMode)
		{
		case Mode0:
			if (IS_MASK_CLEAR(LED_Driver, NCT7362Y_STOP))
			{
				NCT7362_LedWmiMode4Pattern(0xFF);		/* Update RGB value only */
				SET_MASK(LED_Driver, NCT7362Y_STOP);
			}

			break;

		default:
			break;
		}
	}

	KbledRamDebug(0x15);
}

/**
 * @brief Turns on the LEDs by configuring the NCT7362 LED driver.
 *
 * This function enables the PWM channels and configures the GPIO pins to function as PWM outputs
 * for the NCT7362 LED driver. It first checks if the power-on animation or delay sync mode is active,
 * in which case it returns early. Otherwise, it enables PWM channels 0-11 and sets the corresponding
 * GPIO pins to PWM mode. If any I2C write operation fails, it clears the NCT7362Y_INIT flag in the LED_Driver.
 *
 * Debug codes are sent before and after the configuration for diagnostic purposes.
 *
 * @note This function assumes that the I2C_WR_BUFFER, SmLed_Ch, NCT7362_SMB_ADDR, and related macros
 *       and functions are defined elsewhere in the codebase.
 */
void NCT7362_Led_On_Off(void)
{
#if (HP_4ZONE_PWRON_ANIMATION)

	if (IS_MASK_SET(u8LEDSpecialMode, LedPwrOn_Animation|LedPwrOn_DelaySync))
	{
		return;
	}

#endif
	KbledRamDebug(0x16);
	/*
	I2C_WR_BUFFER[0] = NCT7362_REG_GPIO0_DIR;
	I2C_WR_BUFFER[1] = 0x00;	// SET PWM0 ~ 7 EN
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	*/
	// PWM  Enable Register
	I2C_WR_BUFFER[0] = NCT7362_REG_EN_PWM0;
	I2C_WR_BUFFER[1] = 0xFF;	// SET PWM0 ~ 7 EN
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR, 2, &I2C_WR_BUFFER[0], 0, 0);
	I2C_WR_BUFFER[0] = NCT7362_REG_EN_PWM1;
	I2C_WR_BUFFER[1] = 0x0F;	// SET PWM8 ~ 11 EN

	if (!I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		CLEAR_MASK(LED_Driver, NCT7362Y_INIT);
	}

	// GPIO function configuration Register
	I2C_WR_BUFFER[0] = NCT7362_REG_GPIO_SEL0;
	I2C_WR_BUFFER[1] = 0x55;	// GPIO 0/1/2/3 = PWM
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR, 2, &I2C_WR_BUFFER[0], 0, 0);
	I2C_WR_BUFFER[0] = NCT7362_REG_GPIO_SEL1;
	I2C_WR_BUFFER[1] = 0x55;	// GPIO 4/5/6/7 = PWM
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR, 2, &I2C_WR_BUFFER[0], 0, 0);
	I2C_WR_BUFFER[0] = NCT7362_REG_GPIO_SEL2;
	I2C_WR_BUFFER[1] = 0x55;	// GPIO 10/11/12/13 = PWM
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR, 2, &I2C_WR_BUFFER[0], 0, 0);
	KbledRamDebug(0x17);
}

/**
 * @brief Sets the LED pattern for WMI Mode 4 on the NCT7362 LED driver.
 *
 * This function configures the RGB values for a 4-zone LED setup based on the provided brightness percentage.
 * It handles special cases for color tuning, power-on animation, and platform-specific behavior.
 * The function updates the LED color zones and writes the values to the LED driver via I2C.
 *
 * @param percent
 *        The brightness percentage (0-100). If set to 0xFF, the function updates the RGB values based on the
 *        current keyboard LED status (full, half, or off). Values greater than 100 are clamped to 100.
 *
 * @note
 * - If the LED address is not set, the function returns immediately.
 * - Handles different behavior depending on platform and animation status.
 * - Supports HP 4-zone color tuning if enabled.
 * - Writes updated color values to the LED driver using I2C.
 * - Clears the color tuning enable flag after applying custom colors.
 */
void NCT7362_LedWmiMode4Pattern(UINT8 percent)
{
	UINT8 i;
#ifdef HP_4ZONE_COLOR_TUNING
	UINT16 R, G, B;
#endif

	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr))
	{
		return;
	}

#if (HP_4ZONE_PWRON_ANIMATION)

	if (IS_MASK_SET(u8LEDSpecialMode, LedPwrOn_Animation|LedPwrOn_DelaySync))
	{
		return;
	}

#endif
#if (PLATFORM_ID==AMD_PLATFORM)

	/* AMD Platform need turn off keyboard when system in S0 and NS UUID F5 */
	if (SystemIsS0)
#else
	if (SystemIsS0 && (!u8HOST_CS_FLAG))
#endif
	{
		FourZoneLed_OGH_RGB_Patch(&u8Red_Color0, &PatchColorZone[0]);

		/*
		 * If percent = 0xFF, only update RGB value
		 * If percent > 100, set percent to 100
		 */
		if (percent != 0xFF)
		{
			if (percent > 100)
			{
				percent = 100;
			}
		}
		else
		{
			if (u8KBLed_Status == KBBL_FULL)
			{
				percent = 100;
			}
			else if (u8KBLed_Status == KBBL_HALF)
			{
				percent = 50;
			}
			else
			{
				percent = 0;
			}
		}

#ifdef HP_4ZONE_COLOR_TUNING

		if (IS_MASK_SET(u8IdTune4zStatus, ID_TUNE_4Z_EN))
		{
			R = u8IdTune4zR;
			G = u8IdTune4zG;
			B = u8IdTune4zB;
			R = R * percent / 100;
			G = G * percent / 100;
			B = B * percent / 100;
			ColorZone[0] = R;
			ColorZone[1] = G;
			ColorZone[2] = B;
			ColorZone[3] = R;
			ColorZone[4] = G;
			ColorZone[5] = B;
			ColorZone[6] = R;
			ColorZone[7] = G;
			ColorZone[8] = B;
			ColorZone[9] = R;
			ColorZone[10]= G;
			ColorZone[11]= B;
		}
		else
#endif
		{
			KbledRamDebug(0x18);
			KbledRamDebug(percent);
			ColorZone[0] = (UINT16)((PatchColorZone[0]*percent)/100);
			ColorZone[1] = (UINT16)((PatchColorZone[1]*percent)/100);
			ColorZone[2] = (UINT16)((PatchColorZone[2]*percent)/100);
			ColorZone[3] = (UINT16)((PatchColorZone[3]*percent)/100);
			ColorZone[4] = (UINT16)((PatchColorZone[4]*percent)/100);
			ColorZone[5] = (UINT16)((PatchColorZone[5]*percent)/100);
			ColorZone[6] = (UINT16)((PatchColorZone[6]*percent)/100);
			ColorZone[7] = (UINT16)((PatchColorZone[7]*percent)/100);
			ColorZone[8] = (UINT16)((PatchColorZone[8]*percent)/100);
			ColorZone[9] = (UINT16)((PatchColorZone[9]*percent)/100);
			ColorZone[10]= (UINT16)((PatchColorZone[10]*percent)/100);
			ColorZone[11]= (UINT16)((PatchColorZone[11]*percent)/100);
		}

		//=======================
		//	 ZONE 1 ~ ZONE 4
		//=======================
		for (i = 0x00; i<(sizeof(NCT_Led_4Zone_Controltable)); i++)
		{
			// all default. 21K
			//SET PWM11 (FSCPxDUTY)
			I2C_WR_BUFFER[0] = NCT_Led_4Zone_Controltable[i];
			I2C_WR_BUFFER[1] = ~(ColorZone[i]);

			if (!I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR, 2, &I2C_WR_BUFFER[0], 0, 0))
			{
				CLEAR_MASK(LED_Driver, NCT7362Y_INIT);
			}
		}

#ifdef HP_4ZONE_COLOR_TUNING

		if (IS_MASK_SET(u8IdTune4zStatus, ID_TUNE_4Z_EN))
		{
			CLEAR_MASK(u8IdTune4zStatus, ID_TUNE_4Z_EN);
		}

#endif
	}

	KbledRamDebug(0x19);
}

/**
 * @brief Clears all LED buffer registers for the NCT7362 LED driver.
 *
 * This function iterates through the NCT_Led_4Zone_Controltable and writes 0xFF to each
 * corresponding register via I2C, effectively clearing the LED buffer. The function first checks
 * if the NCT7362Y address is valid and, if enabled, skips clearing during power-on animation or
 * delay synchronization modes. Debug markers are set before and after the clearing process.
 *
 * If the I2C write operation fails for any register, the NCT7362Y_INIT flag in LED_Driver is cleared.
 *
 * @note The function is guarded by several conditionals to avoid unnecessary operations.
 */
void NCT7362_ClearAllLedBuffer(void)
{
	UINT8 i;

	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr))
	{
		return;
	}

#if (HP_4ZONE_PWRON_ANIMATION)

	if (IS_MASK_SET(u8LEDSpecialMode, LedPwrOn_Animation|LedPwrOn_DelaySync))
	{
		return;
	}

#endif
	KbledRamDebug(0x1A);

	for (i = 0x00; i<(sizeof(NCT_Led_4Zone_Controltable)); i++)
	{
		I2C_WR_BUFFER[0] = NCT_Led_4Zone_Controltable[i];
		I2C_WR_BUFFER[1] = 0xFF;

		if (!I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR, 2, &I2C_WR_BUFFER[0], 0, 0))
		{
			CLEAR_MASK(LED_Driver, NCT7362Y_INIT);
		}
	}

	KbledRamDebug(0x1B);
}

/**
 * @brief Resets the LED WMI mode for the NCT7362 controller.
 *
 * This function checks if the LED address is valid and, if so, resets the LED WMI mode
 * based on the current color mode and keyboard LED status. It sets the LED pattern
 * accordingly for full, half, or off states. Debug information is logged before and after
 * the reset operation.
 *
 * @note The function does nothing if the LED address is not set.
 */
void NCT7362_LedWmiModeReset(void)
{
	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr))
	{
		return;
	}

	KbledRamDebug(0x1C);
	u8ColorMode = u8Wmi_ColorMode;

	switch (u8ColorMode)
	{
	case Mode0:
		if (u8KBLed_Status == KBBL_FULL)
		{
			NCT7362_LedWmiMode4Pattern(100);
		}
		else if (u8KBLed_Status == KBBL_HALF)
		{
			NCT7362_LedWmiMode4Pattern(50);
		}
		else
		{
			NCT7362_LedWmiMode4Pattern(0);
		}

		break;

	default:
		break;
	}

	KbledRamDebug(0x1D);
}

#if (HP_4ZONE_PWRON_ANIMATION)
/**
 * @brief Sets the color values for the LED power-on animation for the NCT7362 LED driver.
 *
 * This function initializes the color zones for the LED power-on animation by copying color values
 * from the LEDSpecialBuf buffer into the ColorZone array. It then iterates through the NCT_Led_4Zone_Controltable,
 * writing the inverted color values to the LED driver via I2C. If the I2C write operation fails,
 * the NCT7362Y_INIT flag in the LED_Driver is cleared.
 *
 * Preconditions:
 * - The LED_Address must have the NCT7362Y_Addr bit set; otherwise, the function returns immediately.
 *
 * Side Effects:
 * - Updates the ColorZone array with new color values.
 * - Communicates with the LED driver hardware via I2C.
 * - May clear the NCT7362Y_INIT flag in LED_Driver if I2C communication fails.
 */
void NCT7362_LedPwrOnAnimationColorSet(void)
{
	UINT8 i;

	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr))
	{
		return;
	}

	ColorZone[0] = LEDSpecialBuf[0].Color[0];
	ColorZone[1] = LEDSpecialBuf[0].Color[1];
	ColorZone[2] = LEDSpecialBuf[0].Color[2];
	ColorZone[3] = LEDSpecialBuf[1].Color[0];
	ColorZone[4] = LEDSpecialBuf[1].Color[1];
	ColorZone[5] = LEDSpecialBuf[1].Color[2];
	ColorZone[6] = LEDSpecialBuf[2].Color[0];
	ColorZone[7] = LEDSpecialBuf[2].Color[1];
	ColorZone[8] = LEDSpecialBuf[2].Color[2];
	ColorZone[9] = LEDSpecialBuf[3].Color[0];
	ColorZone[10]= LEDSpecialBuf[3].Color[1];
	ColorZone[11]= LEDSpecialBuf[3].Color[2];

	for (i = 0x00; i<(sizeof(NCT_Led_4Zone_Controltable)); i++)
	{
		I2C_WR_BUFFER[0] = NCT_Led_4Zone_Controltable[i];
		I2C_WR_BUFFER[1] = ~(ColorZone[i]);

		if (!I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR, 2, &I2C_WR_BUFFER[0], 0, 0))
		{
			CLEAR_MASK(LED_Driver, NCT7362Y_INIT);
		}
	}
}
#endif

/**
 * @brief Controls the lighting of a 4-zone LED system using the NCT7362 driver.
 *
 * This function sets the color of four LED zones by specifying the Red, Green, and Blue
 * intensity values. The function first checks if the LED address is valid and whether
 * any special LED modes (such as power-on animation or delay sync) are active. If these
 * checks pass, it assigns the provided RGB values to the corresponding color zones and
 * sends the data to the LED driver via I2C communication.
 *
 * @param Red   The intensity value for the Red color channel (UINT8).
 * @param Green The intensity value for the Green color channel (UINT8).
 * @param Blue  The intensity value for the Blue color channel (UINT8).
 *
 * @note The function assumes that the color zones and I2C communication buffers are
 *       properly initialized elsewhere. It also performs debug logging at key steps.
 *       If I2C communication fails, the driver initialization mask is cleared.
 */
void NCT7362_Factory_4Zone_Lighting_Control(UINT8 Red, UINT8 Green, UINT8 Blue)
{
	UINT8 i;

	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr))
	{
		return;
	}

#if (HP_4ZONE_PWRON_ANIMATION)

	if (IS_MASK_SET(u8LEDSpecialMode, LedPwrOn_Animation|LedPwrOn_DelaySync))
	{
		return;
	}

#endif
	KbledRamDebug(0x20);
	//NCT7362_ClearAllLedBuffer();
	ColorZone[0] = Red;
	ColorZone[1] = Green;
	ColorZone[2] = Blue;
	ColorZone[3] = Red;
	ColorZone[4] = Green;
	ColorZone[5] = Blue;
	ColorZone[6] = Red;
	ColorZone[7] = Green;
	ColorZone[8] = Blue;
	ColorZone[9] = Red;
	ColorZone[10]= Green;
	ColorZone[11]= Blue;

	//=======================
	//	 ZONE 1 ~ ZONE 4
	//=======================
	for (i = 0x00; i<(sizeof(NCT_Led_4Zone_Controltable)); i++)
	{
		I2C_WR_BUFFER[0] = NCT_Led_4Zone_Controltable[i];
		I2C_WR_BUFFER[1] = ~(ColorZone[i]);

		if (!I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR, 2, &I2C_WR_BUFFER[0], 0, 0))
		{
			CLEAR_MASK(LED_Driver, NCT7362Y_INIT);
		}
	}

	KbledRamDebug(0x21);
}

/**
 * @brief Controls the 4-zone RGB LED lighting for the NCT7362 device in factory mode.
 *
 * This function sets the RGB values for each of the four LED zones based on the current
 * mode settings (`u8FourZoneKBBLMode1` and `u8FourZoneKBBLMode2`). It first checks if the
 * LED address is valid and if any special LED modes (such as power-on animation or delay sync)
 * are active, in which case it exits early. Otherwise, it clears the LED buffer, retrieves
 * the RGB values for each zone, and updates the hardware registers accordingly via I2C.
 *
 * The function also handles error checking for I2C communication and clears the initialization
 * mask if a write operation fails.
 *
 * @note This function assumes that all required global variables and macros are properly defined
 *       and initialized elsewhere in the codebase.
 *
 * @return None.
 */
void NCT7362_New_Factory_4Zone_Control(void)
{
	UINT8 Red, Green, Blue;
	UINT8 i;

	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr))
	{
		return;
	}

#if (HP_4ZONE_PWRON_ANIMATION)

	if (IS_MASK_SET(u8LEDSpecialMode, LedPwrOn_Animation|LedPwrOn_DelaySync))
	{
		return;
	}

#endif
	KbledRamDebug(0x1E);
	NCT7362_ClearAllLedBuffer();
	//=======================
	//		ZONE 1
	//=======================
	//SET PWM0 (FSCPxDUTY)	R
	NCT7362_Get_4Zone_KBBL_RGB((u8FourZoneKBBLMode1 & 0x0F), &Red, &Green, &Blue);
	ColorZone[0] = Red;
	ColorZone[1] = Green;
	ColorZone[2] = Blue;
	//=======================
	//		ZONE 2
	//=======================
	//SET PWM3 (FSCPxDUTY)	R
	NCT7362_Get_4Zone_KBBL_RGB((u8FourZoneKBBLMode1 >> 4), &Red, &Green, &Blue);
	ColorZone[3] = Red;
	ColorZone[4] = Green;
	ColorZone[5] = Blue;
	//=======================
	//		ZONE 3
	//=======================
	//SET PWM6 (FSCPxDUTY)	R
	NCT7362_Get_4Zone_KBBL_RGB((u8FourZoneKBBLMode2 & 0x0F), &Red, &Green, &Blue);
	ColorZone[6] = Red;
	ColorZone[7] = Green;
	ColorZone[8] = Blue;
	//=======================
	//		ZONE 4
	//=======================
	//SET PWM9 (FSCPxDUTY)	R
	NCT7362_Get_4Zone_KBBL_RGB((u8FourZoneKBBLMode2 >> 4), &Red, &Green, &Blue);
	ColorZone[9] = Red;
	ColorZone[10] = Green;
	ColorZone[11] = Blue;
	KbledRamDebug(0x1F);

	//=======================
	//	 ZONE 1 ~ ZONE 4
	//=======================
	for (i = 0x00; i<(sizeof(NCT_Led_4Zone_Controltable)); i++)
	{
		I2C_WR_BUFFER[0] = NCT_Led_4Zone_Controltable[i];
		I2C_WR_BUFFER[1] = ~(ColorZone[i]);

		if (!I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR, 2, &I2C_WR_BUFFER[0], 0, 0))
		{
			CLEAR_MASK(LED_Driver, NCT7362Y_INIT);
		}
	}
}

/**
 * @brief Sets the RGB values for 4-zone keyboard backlight based on the specified color mode.
 *
 * This function assigns the appropriate red, green, and blue intensity values to the provided pointers
 * according to the selected backlight color mode. If the LED address is not set (as determined by IS_MASK_CLEAR),
 * the function returns immediately without modifying the RGB values.
 *
 * @param ColorMode   The desired backlight color mode. Supported values:
 *                    - Backlight_Red
 *                    - Backlight_Green
 *                    - Backlight_Blue
 *                    - Backlight_White
 *                    - Backlight_Off (or any other value for off)
 * @param RedValue    Pointer to a UINT8 variable to receive the red intensity (0x00 - 0xFF).
 * @param GreenValue  Pointer to a UINT8 variable to receive the green intensity (0x00 - 0xFF).
 * @param BlueValue   Pointer to a UINT8 variable to receive the blue intensity (0x00 - 0xFF).
 *
 * @note The function uses KbledRamDebug for debugging purposes at the start and end.
 * @note If the LED address is not valid, the function returns without setting any values.
 */
void NCT7362_Get_4Zone_KBBL_RGB(UINT8 ColorMode, UINT8 *RedValue, UINT8 *GreenValue, UINT8 *BlueValue)
{
	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr))
	{
		return;
	}

	KbledRamDebug(0x22);

	switch (ColorMode)
	{
	case Backlight_Red:
		*RedValue = 0xFF;
		*GreenValue = 0x00;
		*BlueValue = 0x00;
		break;

	case Backlight_Green:
		*RedValue = 0x00;
		*GreenValue = 0xFF;
		*BlueValue = 0x00;
		break;

	case Backlight_Blue:
		*RedValue = 0x00;
		*GreenValue = 0x00;
		*BlueValue = 0xFF;
		break;

	case Backlight_White:
		*RedValue = 0xFF;
		*GreenValue = 0xFF;
		*BlueValue = 0xFF;
		break;

	case Backlight_Off:
	default:
		*RedValue = 0x00;
		*GreenValue = 0x00;
		*BlueValue = 0x00;
		break;
	}

	KbledRamDebug(0x23);
}


/**
 * @brief Initializes the data or configuration for the NCT7362 LED driver.
 *
 * This function is intended to set up initial values or perform any required
 * initialization steps for the NCT7362 LED driver hardware. It should be called
 * before using any other functions that interact with the NCT7362 device.
 *
 * @note The implementation is currently empty and should be completed as needed.
 */
void NCT7362_Initial_Data(void)
{
}

//==============================================================================//

#if 0
/**
 * @brief Tests and configures the NCT7362 LED driver PWM outputs and GPIO modes.
 *
 * This function performs the following actions:
 * - Checks if the StevenTest0 flag is set; if not, it returns immediately.
 * - Clears the StevenTest0 flag to prevent repeated execution.
 * - Iterates over the PWM register addresses (0xA6, 0xA8, 0xAA) and sets their duty cycle using the value in Test_RAM5.
 * - (Commented out) Example code for setting specific PWM duty cycles for PWM11, PWM12, and PWM13.
 * - Configures GPIO13, GPIO14, and GPIO15 to PWM mode by writing to the appropriate GPIO selection registers.
 * - Enables PWM outputs 11, 12, and 13.
 *
 * The function communicates with the NCT7362 device over I2C using the I2CCompatibleWrite2Read function.
 *
 * @note This function assumes that the I2C_WR_BUFFER, SmLed_Ch, NCT7362_SMB_ADDR,
 *       NCT7362_REG_GPIO_SEL2, NCT7362_REG_GPIO_SEL3, NCT7362_REG_EN_PWM1, and Test_RAM5
 *       variables/macros are defined elsewhere in the codebase.
 */
void NCT7362_Test(void)
{
	BYTE i;

	if (!StevenTest0)
	{
		return;
	}

	StevenTest0 = 0;

	for (i=0xA6; i<=0xAA; i+=2)
	{
		// all default. 21K
		//SET PWM11 (FSCPxDUTY)
		I2C_WR_BUFFER[0] = i;
		I2C_WR_BUFFER[1] = Test_RAM5;	// duty 0x7F+1 / 256  50%
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	}

	/*
	// all default. 21K
	//SET PWM11 (FSCPxDUTY)
	I2C_WR_BUFFER[0] = 0xA6;
	I2C_WR_BUFFER[1] = 0x00;	// duty 0x7F+1 / 256  50%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	//SET PWM12 (FSCPxDUTY)
	I2C_WR_BUFFER[0] = 0xA8;
	I2C_WR_BUFFER[1] = 0x00;	// duty 0xC0+1 / 256	75%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	//SET PWM13 (FSCPxDUTY)
	I2C_WR_BUFFER[0] = 0xAA;
	I2C_WR_BUFFER[1] = 0x00;	// duty 0xC0+1 / 256	25%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	*/
	//set gpio mode
	//GPIO13	Blue ->SET PWM11
	//GPIO14	Green->SET PWM12
	//GPIO15	Red	->SET PWM	13
	I2C_WR_BUFFER[0] = NCT7362_REG_GPIO_SEL2;
	I2C_WR_BUFFER[1] = 0x40;	// GPIO 13 = PWM
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	I2C_WR_BUFFER[0] = NCT7362_REG_GPIO_SEL3;
	I2C_WR_BUFFER[1] = 0x05;	// GPIO 14,15 = PWM
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	I2C_WR_BUFFER[0] = NCT7362_REG_EN_PWM1;
	I2C_WR_BUFFER[1] = 0x38;	// SET PWM11 12 13 EN
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
}

#endif // #if 0

#if 0
/**
 * @brief Tests and configures the NCT7362 LED driver based on test flags.
 *
 * This function performs different configurations on the NCT7362 LED driver depending on the values
 * of the global test flags `StevenTest0`, `StevenTest1`, and `StevenTest2`. It communicates with the
 * device via I2C to set GPIO modes, PWM outputs, and output states for specific pins.
 *
 * - If `StevenTest0` is not set, the function returns immediately.
 * - If `StevenTest1` is 1, it configures GPIO11 as output (Blue), GPIO12 as PWM10 (Green), and GPIO13 as PWM11 (Red),
 *   sets PWM parameters, and sets GPIO11 output high.
 * - If `StevenTest1` is 2, it configures all three pins as GPIOs and sets their output state according to `StevenTest2`.
 *
 * The function uses the following global variables and constants:
 *   - `StevenTest0`, `StevenTest1`, `StevenTest2`: Test control flags.
 *   - `I2C_WR_BUFFER`: Buffer for I2C write operations.
 *   - `SmLed_Ch`, `NCT7362_SMB_ADDR`: I2C channel and device address.
 *   - Register constants such as `NCT7362_REG_GPIO_SEL2`, `NCT7362_REG_GPIO1_DIR`, etc.
 *   - `I2CCompatibleWrite2Read()`: Function to perform I2C write operations.
 */
void NCT7362_Test(void)
{
	if (!StevenTest0)
	{
		return;
	}

	StevenTest0 = 0;

	if (StevenTest1 == 1)
	{
		//set gpio mode
		//GPIO11: Blue
		//GPIO12: Green->SET PWM10
		//GPIO13: Red	->SET PWM11
		I2C_WR_BUFFER[0] = NCT7362_REG_GPIO_SEL2;
		I2C_WR_BUFFER[1] = 0x50;	// SET 13 12 PWM , 11 GPIO
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
		I2C_WR_BUFFER[0] = NCT7362_REG_GPIO1_DIR;
		I2C_WR_BUFFER[1] = 0xFD;	// SET 11 GPIO	11111101
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
		I2C_WR_BUFFER[0] = NCT7362_REG_EN_PWM1;
		I2C_WR_BUFFER[1] = 0x0C;	// SET PWM10 11 EN
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
		//FSCPxCFG
		//use default  : PWM resolution is 1/256, duty control by (FSCPxDUTY),PWM output is not inverse
		I2C_WR_BUFFER[0] = 0xB0+5;
		I2C_WR_BUFFER[1] = 0x44;
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
		//FSCPxDIV
		//use default  : PWM freq = 21K?
		I2C_WR_BUFFER[0] = 0xA5;
		I2C_WR_BUFFER[1] = 0x02;
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
		I2C_WR_BUFFER[0] = 0xA7;
		I2C_WR_BUFFER[1] = 0x02;
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
		//SET PWM10 (FSCPxDUTY)
		I2C_WR_BUFFER[0] = 0xA4;
		I2C_WR_BUFFER[1] = 0x7F;	// duty 0x7F+1 / 256  50%
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
		//SET PWM11 (FSCPxDUTY)
		I2C_WR_BUFFER[0] = 0xA6;
		I2C_WR_BUFFER[1] = 0xC0;	// duty 0xC0+1 / 256	75%
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
		//SET GPIO11 OUTPUT HIGH
		I2C_WR_BUFFER[0] = NCT7362_REG_GPIO1_DOUT;
		I2C_WR_BUFFER[1] = 0x02;
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	}

	if (StevenTest1 == 2)
	{
		//set all gpio mode and use StevenTest2 ctrol high low
		//GPIO11: Blue
		//GPIO12: Green
		//GPIO13: Red
		I2C_WR_BUFFER[0] = NCT7362_REG_GPIO_SEL2;
		I2C_WR_BUFFER[1] = 0x00;
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
		I2C_WR_BUFFER[0] = NCT7362_REG_GPIO1_DIR;
		I2C_WR_BUFFER[1] = 0xF1;
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
		//SET GPIO11 OUTPUT HIGH
		I2C_WR_BUFFER[0] = NCT7362_REG_GPIO1_DOUT;
		I2C_WR_BUFFER[1] = StevenTest2;
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	}
}
#endif // #if 0
//==============================================================================//

#endif // #ifdef SUPPORT_LEDDRV_NCT7362
#endif // #if (LIGHTING_CONTROL)

