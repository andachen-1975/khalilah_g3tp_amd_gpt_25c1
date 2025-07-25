/*-----------------------------------------------------------------------------
 * TITLE: OEM_LEDDRV_NXP9955B.C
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
#ifdef SUPPORT_LEDDRV_NXP9955B

/**
 * @brief Initializes the NXP9955B LED driver.
 *
 * This function performs the initialization sequence for the NXP9955B LED driver.
 * It checks various hardware and software conditions before proceeding with initialization.
 * The function configures the LED driver registers, handles special power-on animation modes,
 * and sets the LED pattern and state based on the current color mode and keyboard LED status.
 *
 * Key behaviors:
 * - Skips initialization if the LED address is not set or if a specific event flag is active.
 * - Skips initialization in thermal factory mode or for certain SKU/driver states.
 * - Writes to the NXP9955B driver via SMBus and updates driver status flags accordingly.
 * - Handles special power-on animation if enabled.
 * - Sets LED patterns based on color mode and keyboard LED status.
 * - Ensures all LED channels are turned on at the end of initialization.
 *
 * @note This function relies on several global variables and macros for hardware state and configuration.
 */
void NXP9955B_Led_Init(void)
{
	UINT8 u8Temp = 0xA1;

	if (IS_MASK_CLEAR(LED_Address, NXP9955B_Addr) || IS_MASK_SET(u8KBLed_Event, CS_Leave_LED))	// NEED TO CHECK 0430
	{
		return;
	}

	if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE,thermal_factory_mode))
	{
		if ((u8SKU_ID == OneZone_White) || (IS_MASK_SET(LED_Driver, NXP9955B_INIT)))
		{
			return;
		}
	}

	LED_Driver = 0;

	if (bRWSMBus(SmLed_Ch, SMbusWB, NXP_SMB_ADDR, NXP9955B_MODE1, &u8Temp, 0))
	{
		SET_MASK(LED_Driver, NXP9955B_INIT);
		SET_MASK(LED_Driver, NXP9955B_STOP);
	}
	else
	{
		CLEAR_MASK(LED_Driver, NXP9955B_INIT);
		CLEAR_MASK(LED_Driver, NXP9955B_STOP);
		return;
	}

#if (HP_4ZONE_PWRON_ANIMATION)

	if (IS_MASK_SET(u8LEDSpecialMode, LedPwrOn_Animation))
	{
		CLEAR_MASK(u8LEDSpecialMode, LedPwrOn_Animation);
		NXP9955B_LedWmiMode4Pattern(0);
		NXP9955B_Led_On_Off(0xFF, 0xFF, 0xFF, 0xAA, 0xAA, 0xAA, 0x3F);	  /* set all channels on */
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
			NXP9955B_LedWmiMode4Pattern(100);
		}
		else if (u8KBLed_Status == KBBL_HALF)
		{
			NXP9955B_LedWmiMode4Pattern(50);
		}
		else
		{
			NXP9955B_LedWmiMode4Pattern(0);
		}

		break;

	default:
		break;
	}

	NXP9955B_Led_On_Off(0xFF, 0xFF, 0xFF, 0xAA, 0xAA, 0xAA, 0x3F);    /* set all channels on */
}

/**
 * @brief Handles the LED task reload for the NXP9955B driver based on OGH commands.
 *
 * This function checks the LED address validity and processes incoming WMI commands
 * related to LED color mode and BIOS OK status. It also manages the OMCC lighting mode
 * changes (STATIC/OFF), updating brightness and status flags accordingly. When a change
 * in the ON/OFF state is detected, it clears OOBE-related statuses, resets the keyboard
 * LED timer, and updates the brightness and last status variables.
 *
 * @note This function manipulates several global variables and hardware-related flags.
 *       It should be called periodically or in response to relevant events.
 */
void NXP9955B_OGH_Led_Task_Reload(void)
{
	if (IS_MASK_CLEAR(LED_Address, NXP9955B_Addr))
	{
		return;
	}

	if (IS_MASK_SET(u8Led_WmiCmd, Led_Bios_OK))
	{
		u8ColorMode = u8Wmi_ColorMode;
		CLEAR_MASK(LED_Driver, NXP9955B_STOP);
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
 * @brief Handles the LED task for 4-zone keyboard lighting using the NXP9955B driver.
 *
 * This function manages the state and color mode updates for the 4-zone keyboard backlight,
 * interfacing with the NXP9955B LED driver. It performs several checks before updating the LED state:
 * - Verifies that the LED driver address is valid.
 * - Skips operation if the factory LED test mode is enabled.
 * - Ensures the system is in S0 state, the LED driver is initialized, the lid is open,
 *   the host communication flag is clear, and the screen is on.
 *
 * When all conditions are met and the color mode is set to Mode0, it updates the RGB values
 * for the LEDs and sets a stop flag to prevent repeated updates until the mode changes.
 *
 * @note This function is intended to be called periodically as part of the LED control task.
 */
void NXP9955B_OGH_Led_Task_4ZoneKBLighting(void)
{
	if (IS_MASK_CLEAR(LED_Address, NXP9955B_Addr))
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
			&& IS_MASK_SET(LED_Driver, NXP9955B_INIT)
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
			if (IS_MASK_CLEAR(LED_Driver, NXP9955B_STOP))
			{
				NXP9955B_LedWmiMode4Pattern(0xFF);		/* Update RGB value only */
				SET_MASK(LED_Driver, NXP9955B_STOP);
			}

			break;

		default:
			break;
		}
	}
}

/**
 * @brief Controls the ON/OFF state of up to six LEDs and sets the current reference for the NXP9955B LED driver.
 *
 * This function writes the provided LED state values and current reference to the NXP9955B LED driver via SMBus.
 * If the power-on animation or delay synchronization mode is active (as indicated by the u8LEDSpecialMode flags),
 * the function returns immediately without updating the LED states.
 *
 * @param led0  State value for LED 0.
 * @param led1  State value for LED 1.
 * @param led2  State value for LED 2.
 * @param led3  State value for LED 3.
 * @param led4  State value for LED 4.
 * @param led5  State value for LED 5.
 * @param iref  Current reference value for all LEDs.
 */
void NXP9955B_Led_On_Off(UINT8 led0, UINT8 led1, UINT8 led2, UINT8 led3, UINT8 led4, UINT8 led5, UINT8 iref)
{
#if (HP_4ZONE_PWRON_ANIMATION)

	if (IS_MASK_SET(u8LEDSpecialMode, LedPwrOn_Animation|LedPwrOn_DelaySync))
	{
		return;
	}

#endif
	bRWSMBus(SmLed_Ch, SMbusWB, NXP_SMB_ADDR, NXP9955B_LEDOUT0, &led0, 0);
	bRWSMBus(SmLed_Ch, SMbusWB, NXP_SMB_ADDR, NXP9955B_LEDOUT1, &led1, 0);
	bRWSMBus(SmLed_Ch, SMbusWB, NXP_SMB_ADDR, NXP9955B_LEDOUT2, &led2, 0);
	bRWSMBus(SmLed_Ch, SMbusWB, NXP_SMB_ADDR, NXP9955B_LEDOUT3, &led3, 0);
	bRWSMBus(SmLed_Ch, SMbusWB, NXP_SMB_ADDR, NXP9955B_LEDOUT4, &led4, 0);
	bRWSMBus(SmLed_Ch, SMbusWB, NXP_SMB_ADDR, NXP9955B_LEDOUT5, &led5, 0);
	bRWSMBus(SmLed_Ch, SMbusWB, NXP_SMB_ADDR, NXP9955B_IREFALL, &iref, 0);
}
/* BIOS will set wmi command ok bit5 after wmi called,
 * then EC will do the reload led color mode, once reloaded clear bit5.
 */


/**
 * @brief Sets the LED pattern for WMI Mode 4 on the NXP9955B LED driver.
 *
 * This function configures the PWM duty cycles for a 4-zone LED pattern based on the provided
 * brightness percentage. It updates the RGB values and writes them to the LED driver via I2C.
 * If the percent parameter is 0xFF, only the RGB values are updated without changing the brightness.
 * If percent is greater than 100, it is capped at 100.
 *
 * The function performs several platform and mode checks before applying the pattern:
 * - Returns immediately if the LED address is not set.
 * - Skips if special LED modes (power-on animation or delay sync) are active.
 * - For AMD platforms, disables keyboard LEDs in S0 state with specific UUID.
 * - For other platforms, disables if the system is in S0 and the host CS flag is not set.
 *
 * @param percent The desired brightness percentage (0-100). If set to 0xFF, only RGB values are updated.
 */
void NXP9955B_LedWmiMode4Pattern(UINT8 percent)
{
	UINT8 u8Temp_duty;

	if (IS_MASK_CLEAR(LED_Address, NXP9955B_Addr))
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
			I2C_WR_BUFFER[0] = 0x8A;
			I2C_WR_BUFFER[1] = PatchColorZone[0];		// PWM0 duty
			I2C_WR_BUFFER[2] = PatchColorZone[1];		// PWM1 duty
			I2C_WR_BUFFER[3] = PatchColorZone[2];		// PWM2 duty
			I2C_WR_BUFFER[4] = PatchColorZone[3];		// PWM3 duty
			I2C_WR_BUFFER[5] = PatchColorZone[4];		// PWM4 duty
			I2C_WR_BUFFER[6] = PatchColorZone[5];		// PWM5 duty
			I2C_WR_BUFFER[7] = PatchColorZone[6];		// PWM6 duty
			I2C_WR_BUFFER[8] = PatchColorZone[7];		// PWM7 duty
			I2C_WR_BUFFER[9] = PatchColorZone[8];		// PWM8 duty
			I2C_WR_BUFFER[10] = PatchColorZone[9];		// PWM9 duty
			I2C_WR_BUFFER[11] = PatchColorZone[10];		// PWM10 duty
			I2C_WR_BUFFER[12] = PatchColorZone[11];		// PWM11 duty
		}
		else
		{
			I2C_WR_BUFFER[0] = 0x8A;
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
		}

		I2CCompatibleWrite2Read(SmLed_Ch, NXP_SMB_ADDR, 13, &I2C_WR_BUFFER[0], 0, 0);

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

			if (bRWSMBus(SmLed_Ch, SMbusWB, NXP_SMB_ADDR, NXP9955B_GRPPWM, &u8Temp_duty, 0))
			{
			}
		}
	}
}

/**
 * @brief Clears the LED buffer for the NXP9955B LED driver by setting all PWM channels to zero.
 *
 * This function checks if the LED address is valid and, if certain power-on animation modes are active,
 * it exits early without clearing the buffer. Otherwise, it prepares an I2C write buffer to set all
 * PWM duty cycles (PWM0 to PWM11) to zero and sends the buffer to the LED driver via I2C.
 *
 * @note The function respects special LED modes such as power-on animation and delay sync, and will not
 *       clear the buffer if these modes are active.
 *
 * @see I2CCompatibleWrite2Read
 */
void NXP9955B_ClearAllLedBuffer(void)
{
	if (IS_MASK_CLEAR(LED_Address, NXP9955B_Addr))
	{
		return;
	}

#if (HP_4ZONE_PWRON_ANIMATION)

	if (IS_MASK_SET(u8LEDSpecialMode, LedPwrOn_Animation|LedPwrOn_DelaySync))
	{
		return;
	}

#endif
	I2C_WR_BUFFER[0] = 0x8A;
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
	I2CCompatibleWrite2Read(SmLed_Ch, NXP_SMB_ADDR, 13, &I2C_WR_BUFFER[0], 0, 0);
}

/**
 * @brief Resets the LED WMI mode for the NXP9955B LED driver.
 *
 * This function checks if the LED address is valid and, if so, resets the LED WMI mode
 * based on the current color mode and keyboard LED status. For Mode0, it sets the LED
 * pattern according to the keyboard backlight status (full, half, or off).
 *
 * @note The function does nothing if the LED address is not set.
 *
 * @see NXP9955B_LedWmiMode4Pattern
 */
void NXP9955B_LedWmiModeReset(void)
{
	if (IS_MASK_CLEAR(LED_Address, NXP9955B_Addr))
	{
		return;
	}

	u8ColorMode = u8Wmi_ColorMode;

	switch (u8ColorMode)
	{
	case Mode0:
		if (u8KBLed_Status == KBBL_FULL)
		{
			NXP9955B_LedWmiMode4Pattern(100);
		}
		else if (u8KBLed_Status == KBBL_HALF)
		{
			NXP9955B_LedWmiMode4Pattern(50);
		}
		else
		{
			NXP9955B_LedWmiMode4Pattern(0);
		}

		break;

	default:
		break;
	}
}

/**
 * @brief Puts the NXP9955B LED driver into S3 (sleep) mode.
 *
 * This function clears all LED buffers, effectively turning off all LEDs
 * and preparing the NXP9955B LED driver for low-power S3 state.
 *
 * @note This function should be called before entering system sleep or low-power modes
 * to ensure LEDs are properly managed.
 */
void NXP9955B_LedenterS3(void)
{
	NXP9955B_ClearAllLedBuffer();
}

/**
 * @brief Sets the color values for the power-on animation of the NXP9955B LED driver.
 *
 * This function prepares and writes a sequence of color values from the LEDSpecialBuf array
 * to the NXP9955B LED driver via I2C. It first checks if the LED address is valid, then
 * fills the I2C write buffer with the color data for up to four LEDs (each with three color channels).
 * After sending the color data, it sets the group PWM register to maximum brightness (0xFF).
 *
 * @note The function assumes that LEDSpecialBuf contains at least four elements, each with a Color array of size 3.
 * @note The function uses global buffers and hardware-specific I2C communication routines.
 *
 * @return None.
 */
void NXP9955B_LedPwrOnAnimationColorSet(void)
{
	UINT8 bTemp;

	if (IS_MASK_CLEAR(LED_Address, NXP9955B_Addr))
	{
		return;
	}

	I2C_WR_BUFFER[0] = 0x8A;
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
	I2CCompatibleWrite2Read(SmLed_Ch, NXP_SMB_ADDR, 13, &I2C_WR_BUFFER[0], 0, 0);
	bTemp = 0xFF;

	if (bRWSMBus(SmLed_Ch, SMbusWB, NXP_SMB_ADDR, NXP9955B_GRPPWM, &bTemp, 0))
	{
	}
}

/**
 * @brief Controls the lighting of a 4-zone LED setup using the NXP9955B driver.
 *
 * This function sets the Red, Green, and Blue PWM duty cycles for each of the 4 zones
 * (total 12 PWM channels) by writing the specified color values to the I2C write buffer.
 * It then sends the buffer to the NXP9955B device over I2C. The function also updates
 * the group PWM register to apply the changes.
 *
 * The function performs several checks before proceeding:
 * - Verifies that the LED address is valid.
 * - If power-on animation or delay sync modes are active, the function returns early.
 *
 * @param Red   The PWM duty cycle value for the Red channel (0-255).
 * @param Green The PWM duty cycle value for the Green channel (0-255).
 * @param Blue  The PWM duty cycle value for the Blue channel (0-255).
 */
void NXP9955B_Factory_4Zone_Lighting_Control(UINT8 Red, UINT8 Green, UINT8 Blue)
{
	UINT8 bTemp;

	if (IS_MASK_CLEAR(LED_Address, NXP9955B_Addr))
	{
		return;
	}

#if (HP_4ZONE_PWRON_ANIMATION)

	if (IS_MASK_SET(u8LEDSpecialMode, LedPwrOn_Animation|LedPwrOn_DelaySync))
	{
		return;
	}

#endif
	//NXP9955B_ClearAllLedBuffer();
	I2C_WR_BUFFER[0] = 0x8A;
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
	I2CCompatibleWrite2Read(SmLed_Ch, NXP_SMB_ADDR, 13, &I2C_WR_BUFFER[0], 0, 0);
	bTemp = 0xFF;

	if (bRWSMBus(SmLed_Ch, SMbusWB, NXP_SMB_ADDR, NXP9955B_GRPPWM, &bTemp, 0))
	{
	}
}

/**
 * @brief Controls the NXP9955B LED driver for a 4-zone keyboard backlight in factory mode.
 *
 * This function sets the RGB PWM values for four independent zones of a keyboard backlight
 * using the NXP9955B LED driver. It first checks if the LED address is valid and if any
 * special LED modes (such as power-on animation or delay sync) are active, in which case
 * it exits early. Otherwise, it clears the LED buffer, calculates the RGB values for each
 * zone using the current mode settings, and writes the values to the I2C write buffer.
 * The function then sends the buffer to the LED driver via I2C and sets the group PWM
 * register to maximum brightness.
 *
 * @note This function is intended for use in factory or test modes and assumes that
 *       the necessary global variables and macros are defined elsewhere.
 *
 * @see NXP9955B_Get_4Zone_KBBL_RGB
 * @see NXP9955B_ClearAllLedBuffer
 * @see I2CCompatibleWrite2Read
 * @see bRWSMBus
 */
void NXP9955B_New_Factory_4Zone_Control(void)
{
	UINT8 Red, Green, Blue, bTemp;

	if (IS_MASK_CLEAR(LED_Address, NXP9955B_Addr))
	{
		return;
	}

#if (HP_4ZONE_PWRON_ANIMATION)

	if (IS_MASK_SET(u8LEDSpecialMode, LedPwrOn_Animation|LedPwrOn_DelaySync))
	{
		return;
	}

#endif
	NXP9955B_ClearAllLedBuffer();
	I2C_WR_BUFFER[0] = 0x8A;
	// For Zone1 test
	NXP9955B_Get_4Zone_KBBL_RGB((u8FourZoneKBBLMode1 & 0x0F), &Red, &Green, &Blue);
	I2C_WR_BUFFER[1] = Red;     // PWM0 duty  R
	I2C_WR_BUFFER[2] = Green;   // PWM1 duty  G
	I2C_WR_BUFFER[3] = Blue;    // PWM2 duty  B
	// For Zone2 test
	NXP9955B_Get_4Zone_KBBL_RGB((u8FourZoneKBBLMode1 >> 4), &Red, &Green, &Blue);
	I2C_WR_BUFFER[4] = Red;     // PWM3 duty  R
	I2C_WR_BUFFER[5] = Green;   // PWM4 duty  G
	I2C_WR_BUFFER[6] = Blue;    // PWM5 duty  B
	// For Zone3 test
	NXP9955B_Get_4Zone_KBBL_RGB((u8FourZoneKBBLMode2 & 0x0F), &Red, &Green, &Blue);
	I2C_WR_BUFFER[7] = Red;     // PWM6 duty  R
	I2C_WR_BUFFER[8] = Green;   // PWM7 duty  G
	I2C_WR_BUFFER[9] = Blue;    // PWM8 duty  B
	// For Zone4 test
	NXP9955B_Get_4Zone_KBBL_RGB((u8FourZoneKBBLMode2 >> 4), &Red, &Green, &Blue);
	I2C_WR_BUFFER[10] = Red;    // PWM9 duty  R
	I2C_WR_BUFFER[11] = Green;  // PWM10 duty G
	I2C_WR_BUFFER[12] = Blue;   // PWM11 duty B
	I2CCompatibleWrite2Read(SmLed_Ch, NXP_SMB_ADDR, 13, &I2C_WR_BUFFER[0], 0, 0);
	bTemp = 0xFF;

	if (bRWSMBus(SmLed_Ch, SMbusWB, NXP_SMB_ADDR, NXP9955B_GRPPWM, &bTemp, 0))
	{
	}
}

/**
 * @brief Retrieves the RGB values for a specified keyboard backlight color mode.
 *
 * This function sets the red, green, and blue values according to the selected
 * backlight color mode for a 4-zone keyboard backlight using the NXP9955B LED driver.
 * If the LED address is not set (checked via IS_MASK_CLEAR), the function returns without modifying the values.
 *
 * @param ColorMode   The desired backlight color mode. Supported values:
 *                    - Backlight_Red
 *                    - Backlight_Green
 *                    - Backlight_Blue
 *                    - Backlight_White
 *                    - Backlight_Off
 * @param RedValue    Pointer to a variable where the red component value will be stored (0x00-0xFF).
 * @param GreenValue  Pointer to a variable where the green component value will be stored (0x00-0xFF).
 * @param BlueValue   Pointer to a variable where the blue component value will be stored (0x00-0xFF).
 *
 * @note If an unsupported ColorMode is provided, the function will turn off all colors (set all values to 0).
 */
void NXP9955B_Get_4Zone_KBBL_RGB(UINT8 ColorMode, UINT8 *RedValue, UINT8 *GreenValue, UINT8 *BlueValue)
{
	if (IS_MASK_CLEAR(LED_Address, NXP9955B_Addr))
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
 * @brief Initializes the NXP9955B LED driver data.
 *
 * This function is intended to perform any necessary setup or initialization
 * of data structures or hardware registers required for the NXP9955B LED driver.
 * Call this function before using other driver functions to ensure proper operation.
 */
void NXP9955B_Initial_Data(void)
{
}

#endif // #ifdef SUPPORT_LEDDRV_NXP9955B
#endif // #if (LIGHTING_CONTROL)

