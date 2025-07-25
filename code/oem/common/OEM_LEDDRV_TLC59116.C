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

void TLC59116_LedenterS3(void)
{
	TLC59116_ClearAllLedBuffer();
}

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

void TLC59116_Initial_Data(void)
{
}

#endif // #ifdef SUPPORT_LEDDRV_TLC59116
#endif // #if (LIGHTING_CONTROL)

