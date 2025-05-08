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
};

void NCT7362_Led_Init(void)
{
	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr) || IS_MASK_SET(u8KBLed_Event, CS_Leave_LED))
	{
		return;
	}

	if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE,thermal_factory_mode))
	{
		if ((u8SKU_ID == OneZone_White) || (IS_MASK_SET(LED_Driver, NCT7362Y_INIT)))
		{
			return;
		}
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
	if (u8Wmi_Brightness_ON_OFF_back != u8Wmi_Brightness_ON_OFF)
	{
		/* Clear OOBE status when OGH cmd is coming */
		CLEAR_MASK(u8SYS_MODEL, oobe_status);
		CLEAR_MASK(u8SYSTEM_FLAG1, oobe_kbled_status);
		CLEAR_MASK(u8KBLed_Event, KB_BL_OFF_BY_Timeout);
		u8KBLed_Timer = 0;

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

//void NCT7362_LedenterS3(void)
//{
//	NCT7362_ClearAllLedBuffer();
//}

#if (HP_4ZONE_PWRON_ANIMATION)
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


void NCT7362_Initial_Data(void)
{
}

//==============================================================================//

#if 0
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

