/*-----------------------------------------------------------------------------
 * TITLE: OEM_LEDDRV_TLC59116.C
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
#ifdef SUPPORT_LEDDRV_TLC59116

/**
 * @brief Initializes the TLC59116 LED driver and sets the initial LED state.
 *
 * This function performs the following steps:
 * - Checks if the LED driver address is valid and if the CS_Leave_LED event is not set.
 * - Skips initialization if the system is in thermal factory mode or if the SKU is OneZone_White or the driver is already initialized.
 * - Resets the LED_Driver status.
 * - Attempts to write to the TLC59116 MODE1 register via SMBus. Sets or clears initialization flags based on the result.
 * - If HP_4ZONE_PWRON_ANIMATION is enabled and the power-on animation mode is active, runs the animation pattern and turns all channels on.
 * - Otherwise, sets the LED pattern based on the current color mode and keyboard LED status (full, half, or off).
 * - Finally, ensures all LED channels are turned on.
 *
 * @note This function relies on several global variables and macros for hardware status and configuration.
 * @note The function is hardware-specific and assumes the presence of the TLC59116 LED driver.
 */
void TLC59116_Led_Init(void)
{
	UINT8 u8Temp = 0xA1;

	if (IS_MASK_CLEAR(LED_Address, TLC59116_Addr) || IS_MASK_SET(u8KBLed_Event, CS_Leave_LED))	// NEED TO CHECK 0430
	{
		return;
	}

	if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE,thermal_factory_mode))
	{
		if ((u8SKU_ID == OneZone_White) || (IS_MASK_SET(LED_Driver, TLC59116_INIT)))
		{
			return;
		}
	}

	LED_Driver = 0;

	if (bRWSMBus(SmLed_Ch, SMbusWB, TLC_SMB_ADDR, TLC59116_MODE1, &u8Temp, 0))
	{
		SET_MASK(LED_Driver, TLC59116_INIT);
		SET_MASK(LED_Driver, TLC59116_STOP);
	}
	else
	{
		CLEAR_MASK(LED_Driver, TLC59116_INIT);
		CLEAR_MASK(LED_Driver, TLC59116_STOP);
		return;
	}

#if (HP_4ZONE_PWRON_ANIMATION)

	if (IS_MASK_SET(u8LEDSpecialMode, LedPwrOn_Animation))
	{
		CLEAR_MASK(u8LEDSpecialMode, LedPwrOn_Animation);
		TLC59116_LedWmiMode4Pattern(0);
		TLC59116_Led_On_Off(0xFF, 0xFF, 0xFF, 0xFF);    /* set all channels on */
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
			TLC59116_LedWmiMode4Pattern(100);
		}
		else if (u8KBLed_Status == KBBL_HALF)
		{
			TLC59116_LedWmiMode4Pattern(50);
		}
		else
		{
			TLC59116_LedWmiMode4Pattern(0);
		}

		break;

	default:
		break;
	}

	TLC59116_Led_On_Off(0xFF, 0xFF, 0xFF, 0xFF);    /* set all channels on */
}

/**
 * @brief Reloads the LED task state for the TLC59116 driver based on current commands and status.
 *
 * This function checks the LED address mask and processes incoming WMI commands to update
 * the LED color mode and driver state. It also handles changes in the OMCC lighting mode
 * (STATIC/OFF), updating brightness, clearing OOBE (Out-Of-Box Experience) statuses, and
 * managing keyboard backlight timers and status flags accordingly.
 *
 * Behavior:
 * - Returns immediately if the LED address mask is not set.
 * - If a BIOS OK command is received, updates the color mode and clears relevant flags.
 * - Detects changes in the ON/OFF state for brightness:
 *   - Clears OOBE and keyboard backlight timeout statuses.
 *   - Resets the keyboard backlight timer.
 *   - If turning ON and the last status was OFF, sets brightness to 100 and updates status.
 *   - If turning OFF, sets brightness to 0 and updates status.
 *   - Synchronizes the backup ON/OFF state variable.
 */
void TLC59116_OGH_Led_Task_Reload(void)
{
	if (IS_MASK_CLEAR(LED_Address, TLC59116_Addr))
	{
		return;
	}

	if (IS_MASK_SET(u8Led_WmiCmd, Led_Bios_OK))
	{
		u8ColorMode = u8Wmi_ColorMode;
		CLEAR_MASK(LED_Driver, TLC59116_STOP);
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
				u8KBLed_Status_Last = KBBL_FULL;
			}
		}
		else
		{
			u8Wmi_Brightness = 0;
			u8KBLed_Status_Last = KBBL_OFF;
		}

		u8Wmi_Brightness_ON_OFF_back = u8Wmi_Brightness_ON_OFF;
	}

	//OMCC Lighting MODE STATIC/OFF change<<<<<
}

/**
 * @brief Handles the LED task for 4-zone keyboard lighting using the TLC59116 driver.
 *
 * This function manages the state and color mode updates for the 4-zone keyboard LEDs.
 * It performs several checks before updating the LED pattern:
 * - Verifies the LED address is valid.
 * - Skips operation if the factory LED test mode is active.
 * - Ensures the system is in S0 state, the LED driver is initialized, the lid event is not set,
 *   the host communication flag is clear, and the screen is on.
 * - If all conditions are met and the color mode is Mode0, updates the RGB values for the LEDs
 *   and sets the stop flag to prevent redundant updates.
 *
 * @note This function is intended to be called periodically as part of the LED control task.
 */
void TLC59116_OGH_Led_Task_4ZoneKBLighting(void)
{
	if (IS_MASK_CLEAR(LED_Address, TLC59116_Addr))
	{
		return;
	}

	if (u8FACTORY_LED_TEST1 & 0x80)          //for factory LED test
	{
		return;
	}

	/* BIOS will set wmi command ok bit5 after wmi called,
	 * then EC will do the reload led color mode, once reloaded clear bit5.
	 */
	if (SystemIsS0
			&& IS_MASK_SET(LED_Driver, TLC59116_INIT)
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
			if (IS_MASK_CLEAR(LED_Driver, TLC59116_STOP))
			{
				TLC59116_LedWmiMode4Pattern(0xFF);		/* Update RGB value only */
				SET_MASK(LED_Driver, TLC59116_STOP);
			}

			break;

		default:
			break;
		}
	}
}

/**
 * @brief Controls the ON/OFF state of four LEDs connected to the TLC59116 LED driver.
 *
 * This function writes the provided values to the LED output registers (LEDOUT0 to LEDOUT3)
 * of the TLC59116 device via SMBus. Each parameter corresponds to the output state of one LED.
 * If the power-on animation or delay synchronization mode is active (as indicated by
 * u8LEDSpecialMode flags), the function returns immediately without changing LED states.
 *
 * @param led0 Value to set for LED output 0 (register LEDOUT0).
 * @param led1 Value to set for LED output 1 (register LEDOUT1).
 * @param led2 Value to set for LED output 2 (register LEDOUT2).
 * @param led3 Value to set for LED output 3 (register LEDOUT3).
 */
void TLC59116_Led_On_Off(UINT8 led0, UINT8 led1, UINT8 led2, UINT8 led3)
{
#if (HP_4ZONE_PWRON_ANIMATION)

	if (IS_MASK_SET(u8LEDSpecialMode, LedPwrOn_Animation|LedPwrOn_DelaySync))
	{
		return;
	}

#endif
	bRWSMBus(SmLed_Ch, SMbusWB, TLC_SMB_ADDR, TLC59116_LEDOUT0, &led0, 0);
	bRWSMBus(SmLed_Ch, SMbusWB, TLC_SMB_ADDR, TLC59116_LEDOUT1, &led1, 0);
	bRWSMBus(SmLed_Ch, SMbusWB, TLC_SMB_ADDR, TLC59116_LEDOUT2, &led2, 0);
	bRWSMBus(SmLed_Ch, SMbusWB, TLC_SMB_ADDR, TLC59116_LEDOUT3, &led3, 0);
}
/* BIOS will set wmi command ok bit5 after wmi called,
 * then EC will do the reload led color mode, once reloaded clear bit5.
 */


/**
 * @brief Sets the LED pattern for WMI Mode 4 using the TLC59116 LED driver.
 *
 * This function configures the PWM duty cycles for up to 16 LED channels based on the provided
 * brightness percentage. It updates the LED color pattern using the PatchColorZone array and
 * writes the configuration to the TLC59116 device via I2C. If the percent parameter is 0, all
 * PWM channels are turned off. If percent is 0xFF, only the RGB values are updated without
 * changing the brightness. If percent is greater than 100, it is capped at 100.
 *
 * The function includes platform-specific behavior for AMD platforms and checks for special
 * LED modes and system power state before proceeding.
 *
 * @param percent The brightness percentage (0-100) to set for the LEDs. Special value 0xFF updates only RGB values.
 */
void TLC59116_LedWmiMode4Pattern(UINT8 percent)
{
	UINT8 u8Temp_duty;

	if (IS_MASK_CLEAR(LED_Address, TLC59116_Addr))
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

		if (percent != 0)
		{
			I2C_WR_BUFFER[0] = 0xA2;
			I2C_WR_BUFFER[1] = PatchColorZone[0];	// PWM0 duty
			I2C_WR_BUFFER[2] = PatchColorZone[1];	// PWM1 duty
			I2C_WR_BUFFER[3] = PatchColorZone[2];	// PWM2 duty
			I2C_WR_BUFFER[4] = PatchColorZone[3];	// PWM3 duty
			I2C_WR_BUFFER[5] = PatchColorZone[4];	// PWM4 duty
			I2C_WR_BUFFER[6] = PatchColorZone[5];	// PWM5 duty
			I2C_WR_BUFFER[7] = PatchColorZone[6];	// PWM6 duty
			I2C_WR_BUFFER[8] = PatchColorZone[7];	// PWM7 duty
			I2C_WR_BUFFER[9] = PatchColorZone[8];	// PWM8 duty
			I2C_WR_BUFFER[10] = PatchColorZone[9];	// PWM9 duty
			I2C_WR_BUFFER[11] = PatchColorZone[10];	// PWM10 duty
			I2C_WR_BUFFER[12] = PatchColorZone[11];	// PWM11 duty
			I2C_WR_BUFFER[13] = 0x00;				// PWM12 duty
			I2C_WR_BUFFER[14] = 0x00;				// PWM13 duty
			I2C_WR_BUFFER[15] = 0x00;				// PWM14 duty
			I2C_WR_BUFFER[16] = 0x00;				// PWM15 duty
		}
		else
		{
			I2C_WR_BUFFER[0] = 0xA2;
			I2C_WR_BUFFER[1] = 0x00;				// PWM0 duty
			I2C_WR_BUFFER[2] = 0x00;				// PWM1 duty
			I2C_WR_BUFFER[3] = 0x00;				// PWM2 duty
			I2C_WR_BUFFER[4] = 0x00;				// PWM3 duty
			I2C_WR_BUFFER[5] = 0x00;				// PWM4 duty
			I2C_WR_BUFFER[6] = 0x00;				// PWM5 duty
			I2C_WR_BUFFER[7] = 0x00;				// PWM6 duty
			I2C_WR_BUFFER[8] = 0x00;				// PWM7 duty
			I2C_WR_BUFFER[9] = 0x00;				// PWM8 duty
			I2C_WR_BUFFER[10] = 0x00;				// PWM9 duty
			I2C_WR_BUFFER[11] = 0x00;				// PWM10 duty
			I2C_WR_BUFFER[12] = 0x00;				// PWM11 duty
			I2C_WR_BUFFER[13] = 0x00;				// PWM12 duty
			I2C_WR_BUFFER[14] = 0x00;				// PWM13 duty
			I2C_WR_BUFFER[15] = 0x00;				// PWM14 duty
			I2C_WR_BUFFER[16] = 0x00;				// PWM15 duty
		}

		I2CCompatibleWrite2Read(SmLed_Ch, TLC_SMB_ADDR, 17, &I2C_WR_BUFFER[0], 0, 0);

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

			u8Temp_duty = (UINT16)((0xFF * percent)/100);

			if (bRWSMBus(SmLed_Ch, SMbusWB, TLC_SMB_ADDR, TLC59116_GRPPWM, &u8Temp_duty, 0))
			{
			}
		}
	}
}

/**
 * @brief Clears (sets to zero) the PWM duty cycle buffer for all LEDs controlled by the TLC59116 device.
 *
 * This function prepares a write buffer to set all 16 PWM channels (PWM0 to PWM15) of the TLC59116 LED driver to 0,
 * effectively turning off all LEDs. It first checks if the LED address is valid and, if enabled, whether any special
 * LED power-on animation or delay synchronization modes are active. If any of these conditions are met, the function
 * returns early without modifying the buffer.
 *
 * The function then fills the I2C write buffer with the appropriate command and data to clear all PWM channels and
 * initiates an I2C write transaction to the TLC59116 device.
 *
 * @note The function depends on macros and variables such as IS_MASK_CLEAR, IS_MASK_SET, LED_Address, TLC59116_Addr,
 *       u8LEDSpecialMode, LedPwrOn_Animation, LedPwrOn_DelaySync, I2C_WR_BUFFER, SmLed_Ch, TLC_SMB_ADDR, and
 *       I2CCompatibleWrite2Read, which must be defined elsewhere in the codebase.
 */
void TLC59116_ClearAllLedBuffer(void)
{
	if (IS_MASK_CLEAR(LED_Address, TLC59116_Addr))
	{
		return;
	}

#if (HP_4ZONE_PWRON_ANIMATION)

	if (IS_MASK_SET(u8LEDSpecialMode, LedPwrOn_Animation|LedPwrOn_DelaySync))
	{
		return;
	}

#endif
	I2C_WR_BUFFER[0] = 0xA2;
	I2C_WR_BUFFER[1] = 0x00;     // PWM0 duty
	I2C_WR_BUFFER[2] = 0x00;     // PWM1 duty
	I2C_WR_BUFFER[3] = 0x00;     // PWM2 duty
	I2C_WR_BUFFER[4] = 0x00;     // PWM3 duty
	I2C_WR_BUFFER[5] = 0x00;     // PWM4 duty
	I2C_WR_BUFFER[6] = 0x00;     // PWM5 duty
	I2C_WR_BUFFER[7] = 0x00;     // PWM6 duty
	I2C_WR_BUFFER[8] = 0x00;     // PWM7 duty
	I2C_WR_BUFFER[9] = 0x00;     // PWM8 duty
	I2C_WR_BUFFER[10] = 0x00;    // PWM9 duty
	I2C_WR_BUFFER[11] = 0x00;    // PWM10 duty
	I2C_WR_BUFFER[12] = 0x00;    // PWM11 duty
	I2C_WR_BUFFER[13] = 0x00;    // PWM12 duty
	I2C_WR_BUFFER[14] = 0x00;    // PWM13 duty
	I2C_WR_BUFFER[15] = 0x00;    // PWM14 duty
	I2C_WR_BUFFER[16] = 0x00;    // PWM15 duty
	I2CCompatibleWrite2Read(SmLed_Ch, TLC_SMB_ADDR, 17, &I2C_WR_BUFFER[0], 0, 0);
}

/**
 * @brief Resets the LED WMI mode for the TLC59116 LED driver.
 *
 * This function checks if the specified LED address is valid and, if so,
 * sets the LED color mode based on the current WMI color mode. For Mode0,
 * it adjusts the LED pattern according to the keyboard LED status:
 * - If the keyboard backlight is fully on, sets the pattern to 100%.
 * - If the keyboard backlight is half on, sets the pattern to 50%.
 * - Otherwise, sets the pattern to 0%.
 *
 * No action is taken for other color modes.
 */
void TLC59116_LedWmiModeReset(void)
{
	if (IS_MASK_CLEAR(LED_Address, TLC59116_Addr))
	{
		return;
	}

	u8ColorMode = u8Wmi_ColorMode;

	switch (u8ColorMode)
	{
	case Mode0:
		if (u8KBLed_Status == KBBL_FULL)
		{
			TLC59116_LedWmiMode4Pattern(100);
		}
		else if (u8KBLed_Status == KBBL_HALF)
		{
			TLC59116_LedWmiMode4Pattern(50);
		}
		else
		{
			TLC59116_LedWmiMode4Pattern(0);
		}

		break;

	default:
		break;
	}
}

/**
 * @brief Prepares the TLC59116 LED driver for S3 (suspend to RAM) state.
 *
 * This function clears all LED buffers by calling TLC59116_ClearAllLedBuffer(),
 * ensuring that the LEDs are properly turned off or reset before entering the S3 power state.
 *
 * @note This function should be called as part of the system's power management sequence.
 */
void TLC59116_LedenterS3(void)
{
	TLC59116_ClearAllLedBuffer();
}

/**
 * @brief Sets the color values for the LED power-on animation and writes them to the TLC59116 LED driver via I2C.
 *
 * This function prepares a buffer with color data for four LEDs, each with three color channels (presumably RGB),
 * and sends the data to the TLC59116 device using an I2C-compatible write operation. It also sets the group PWM
 * register to maximum brightness (0xFF) after writing the color data.
 *
 * The function first checks if the LED address is valid using the IS_MASK_CLEAR macro. If not, it returns immediately.
 * Otherwise, it fills the I2C write buffer with color values from the LEDSpecialBuf array and sends the buffer to the
 * TLC59116 device. Finally, it sets the group PWM register to 0xFF.
 *
 * @note The function assumes that the LEDSpecialBuf array and I2C_WR_BUFFER are properly defined and initialized elsewhere.
 * @note The function uses external functions/macros: IS_MASK_CLEAR, I2CCompatibleWrite2Read, and bRWSMBus.
 */
void TLC59116_LedPwrOnAnimationColorSet(void)
{
	UINT8 bTemp;

	if (IS_MASK_CLEAR(LED_Address, TLC59116_Addr))
	{
		return;
	}

	I2C_WR_BUFFER[0] = 0xA2;
	I2C_WR_BUFFER[1] = LEDSpecialBuf[0].Color[0];
	I2C_WR_BUFFER[2] = LEDSpecialBuf[0].Color[1];
	I2C_WR_BUFFER[3] = LEDSpecialBuf[0].Color[2];
	I2C_WR_BUFFER[4] = LEDSpecialBuf[1].Color[0];
	I2C_WR_BUFFER[5] = LEDSpecialBuf[1].Color[1];
	I2C_WR_BUFFER[6] = LEDSpecialBuf[1].Color[2];
	I2C_WR_BUFFER[7] = LEDSpecialBuf[2].Color[0];
	I2C_WR_BUFFER[8] = LEDSpecialBuf[2].Color[1];
	I2C_WR_BUFFER[9] = LEDSpecialBuf[2].Color[2];
	I2C_WR_BUFFER[10] = LEDSpecialBuf[3].Color[0];
	I2C_WR_BUFFER[11] = LEDSpecialBuf[3].Color[1];
	I2C_WR_BUFFER[12] = LEDSpecialBuf[3].Color[2];
	I2C_WR_BUFFER[13] = 0x00;
	I2C_WR_BUFFER[14] = 0x00;
	I2C_WR_BUFFER[15] = 0x00;
	I2C_WR_BUFFER[16] = 0x00;
	I2CCompatibleWrite2Read(SmLed_Ch, TLC_SMB_ADDR, 17, &I2C_WR_BUFFER[0], 0, 0);
	bTemp = 0xFF;

	if (bRWSMBus(SmLed_Ch, SMbusWB, TLC_SMB_ADDR, TLC59116_GRPPWM, &bTemp, 0))
	{
	}
}

/**
 * @brief Controls the lighting of a 4-zone LED setup using the TLC59116 driver.
 *
 * This function sets the RGB values for each of the 4 zones (total 16 channels) by
 * writing the specified Red, Green, and Blue intensity values to the TLC59116 PWM registers.
 * The function first checks if the LED address is valid and if any special LED modes
 * (such as power-on animation or delay sync) are active, in which case it returns early.
 * Otherwise, it prepares the I2C write buffer with the RGB values for all 16 channels
 * and sends the data to the TLC59116 device via I2C. It also sets the group PWM register
 * to maximum brightness.
 *
 * @param Red   The intensity value for the Red channel (0-255).
 * @param Green The intensity value for the Green channel (0-255).
 * @param Blue  The intensity value for the Blue channel (0-255).
 */
void TLC59116_Factory_4Zone_Lighting_Control(UINT8 Red, UINT8 Green, UINT8 Blue)
{
	UINT8 bTemp;

	if (IS_MASK_CLEAR(LED_Address, TLC59116_Addr))
	{
		return;
	}

#if (HP_4ZONE_PWRON_ANIMATION)

	if (IS_MASK_SET(u8LEDSpecialMode, LedPwrOn_Animation|LedPwrOn_DelaySync))
	{
		return;
	}

#endif
	//TLC59116_ClearAllLedBuffer();
	I2C_WR_BUFFER[0] = 0xA2;
	I2C_WR_BUFFER[1] = Red;     // PWM0 duty  R
	I2C_WR_BUFFER[2] = Green;   // PWM1 duty  G
	I2C_WR_BUFFER[3] = Blue;    // PWM2 duty  B
	I2C_WR_BUFFER[4] = Red;     // PWM3 duty  R
	I2C_WR_BUFFER[5] = Green;   // PWM4 duty  G
	I2C_WR_BUFFER[6] = Blue;    // PWM5 duty  B
	I2C_WR_BUFFER[7] = Red;     // PWM6 duty  R
	I2C_WR_BUFFER[8] = Green;   // PWM7 duty  G
	I2C_WR_BUFFER[9] = Blue;    // PWM8 duty  B
	I2C_WR_BUFFER[10] = Red;    // PWM9 duty  R
	I2C_WR_BUFFER[11] = Green;  // PWM10 duty G
	I2C_WR_BUFFER[12] = Blue;   // PWM11 duty B
	I2C_WR_BUFFER[13] = Red;    // PWM12 duty R
	I2C_WR_BUFFER[14] = Green;  // PWM13 duty G
	I2C_WR_BUFFER[15] = Blue;   // PWM14 duty B
	I2C_WR_BUFFER[16] = Red;    // PWM15 duty R
	I2CCompatibleWrite2Read(SmLed_Ch, TLC_SMB_ADDR, 17, &I2C_WR_BUFFER[0], 0, 0);
	bTemp = 0xFF;

	if (bRWSMBus(SmLed_Ch, SMbusWB, TLC_SMB_ADDR, TLC59116_GRPPWM, &bTemp, 0))
	{
	}
}

/**
 * @brief Controls the RGB values for a 4-zone LED configuration using the TLC59116 driver.
 *
 * This function sets the PWM duty cycles for up to four LED zones by retrieving
 * the RGB values for each zone and writing them to the I2C write buffer. It then
 * sends the buffer to the TLC59116 device via I2C. The function also sets the group
 * PWM register to maximum brightness.
 *
 * The function performs the following steps:
 * 1. Checks if the TLC59116 device address is valid; returns if not.
 * 2. If power-on animation or delay sync mode is active, returns early.
 * 3. Clears the LED buffer.
 * 4. Retrieves and sets RGB values for each of the four zones.
 * 5. Fills unused PWM channels with zeros.
 * 6. Writes the buffer to the TLC59116 via I2C.
 * 7. Sets the group PWM register to 0xFF (maximum).
 *
 * @note Relies on global variables and macros such as LED_Address, TLC59116_Addr,
 *       u8LEDSpecialMode, LedPwrOn_Animation, LedPwrOn_DelaySync, u8FourZoneKBBLMode1,
 *       u8FourZoneKBBLMode2, I2C_WR_BUFFER, SmLed_Ch, TLC_SMB_ADDR, TLC59116_GRPPWM,
 *       and functions TLC59116_ClearAllLedBuffer(), TLC59116_Get_4Zone_KBBL_RGB(),
 *       I2CCompatibleWrite2Read(), bRWSMBus().
 */
void TLC59116_New_Factory_4Zone_Control(void)
{
	UINT8 Red, Green, Blue, bTemp;

	if (IS_MASK_CLEAR(LED_Address, TLC59116_Addr))
	{
		return;
	}

#if (HP_4ZONE_PWRON_ANIMATION)

	if (IS_MASK_SET(u8LEDSpecialMode, LedPwrOn_Animation|LedPwrOn_DelaySync))
	{
		return;
	}

#endif
	TLC59116_ClearAllLedBuffer();
	I2C_WR_BUFFER[0] = 0xA2;
	// For Zone1 test
	TLC59116_Get_4Zone_KBBL_RGB((u8FourZoneKBBLMode1 & 0x0F), &Red, &Green, &Blue);
	I2C_WR_BUFFER[1] = Red;     // PWM0 duty  R
	I2C_WR_BUFFER[2] = Green;   // PWM1 duty  G
	I2C_WR_BUFFER[3] = Blue;    // PWM2 duty  B
	// For Zone2 test
	TLC59116_Get_4Zone_KBBL_RGB((u8FourZoneKBBLMode1 >> 4), &Red, &Green, &Blue);
	I2C_WR_BUFFER[4] = Red;     // PWM3 duty  R
	I2C_WR_BUFFER[5] = Green;   // PWM4 duty  G
	I2C_WR_BUFFER[6] = Blue;    // PWM5 duty  B
	// For Zone3 test
	TLC59116_Get_4Zone_KBBL_RGB((u8FourZoneKBBLMode2 & 0x0F), &Red, &Green, &Blue);
	I2C_WR_BUFFER[7] = Red;     // PWM6 duty  R
	I2C_WR_BUFFER[8] = Green;   // PWM7 duty  G
	I2C_WR_BUFFER[9] = Blue;    // PWM8 duty  B
	// For Zone4 test
	TLC59116_Get_4Zone_KBBL_RGB((u8FourZoneKBBLMode2 >> 4), &Red, &Green, &Blue);
	I2C_WR_BUFFER[10] = Red;    // PWM9 duty  R
	I2C_WR_BUFFER[11] = Green;  // PWM10 duty G
	I2C_WR_BUFFER[12] = Blue;   // PWM11 duty B
	I2C_WR_BUFFER[13] = 0;      // PWM12 duty R
	I2C_WR_BUFFER[14] = 0;      // PWM13 duty G
	I2C_WR_BUFFER[15] = 0;      // PWM14 duty B
	I2C_WR_BUFFER[16] = 0;      // PWM15 duty R
	I2CCompatibleWrite2Read(SmLed_Ch, TLC_SMB_ADDR, 17, &I2C_WR_BUFFER[0], 0, 0);
	bTemp = 0xFF;

	if (bRWSMBus(SmLed_Ch, SMbusWB, TLC_SMB_ADDR, TLC59116_GRPPWM, &bTemp, 0))
	{
	}
}

/**
 * @brief Sets the RGB values for 4-zone keyboard backlight based on the specified color mode.
 *
 * This function assigns the appropriate red, green, and blue intensity values
 * to the provided pointers according to the selected backlight color mode.
 * If the LED address is not set (as determined by IS_MASK_CLEAR), the function returns without modifying the values.
 *
 * @param ColorMode   The desired backlight color mode. Supported values:
 *                    - Backlight_Red
 *                    - Backlight_Green
 *                    - Backlight_Blue
 *                    - Backlight_White
 *                    - Backlight_Off
 * @param RedValue    Pointer to store the resulting red intensity (0x00 - 0xFF).
 * @param GreenValue  Pointer to store the resulting green intensity (0x00 - 0xFF).
 * @param BlueValue   Pointer to store the resulting blue intensity (0x00 - 0xFF).
 */
void TLC59116_Get_4Zone_KBBL_RGB(UINT8 ColorMode, UINT8 *RedValue, UINT8 *GreenValue, UINT8 *BlueValue)
{
	if (IS_MASK_CLEAR(LED_Address, TLC59116_Addr))
	{
		return;
	}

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
}

/**
 * @brief Initializes the TLC59116 LED driver with default data/settings.
 *
 * This function is intended to set up the initial configuration or data
 * required for the TLC59116 LED driver to operate correctly. It should
 * be called during system initialization before using any other TLC59116
 * driver functions.
 *
 * @note The implementation is currently empty and should be completed
 *       with the necessary initialization code.
 */
void TLC59116_Initial_Data(void)
{
}

#endif // #ifdef SUPPORT_LEDDRV_TLC59116
#endif // #if (LIGHTING_CONTROL)

