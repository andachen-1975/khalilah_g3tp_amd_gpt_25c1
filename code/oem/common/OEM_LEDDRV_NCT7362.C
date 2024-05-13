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
	// (Byte)
	//	cmd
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
	LED_Driver = 0;

	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr)||IS_MASK_SET(u8KBLed_Event,CS_Leave_LED))
	{
		return;
	}

	if ((u8SKU_ID == OneZone_White)||(IS_MASK_SET(LED_Driver, NCT7362Y_INIT)))
	{
		return;
	}

	KbledRamDebug(0x10);
	SET_MASK(LED_Driver, NCT7362Y_INIT);
	SET_MASK(LED_Driver, NCT7362Y_STOP);
	/* Setup polarity of GPIO #0 */
	I2C_WR_BUFFER[0] = NCT7362_REG_GPIO0_DOUT_POL;
	I2C_WR_BUFFER[1] = 0xFF;	// GPIO 0/1/2/3 = PWM
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	/* Setup polarity of GPIO #1 */
	I2C_WR_BUFFER[0] = NCT7362_REG_GPIO1_DOUT_POL;
	I2C_WR_BUFFER[1] = 0xFF;	// GPIO 0/1/2/3 = PWM
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
#if HP_NEW_4ZONE_PWRON_LED

	if (IS_MASK_SET(xLEDSpecialMode, LedPwrOn_Animation))
	{
		CLEAR_MASK(xLEDSpecialMode, LedPwrOn_Animation);
		NXP9955B_FourZoneKBBL_Off();
		NCT7362_Led_On_Off(0xFF, 0xFF, 0xFF, 0xAA, 0xAA, 0xAA, 0x3F);	  /* set all channels on */
		SET_MASK(xLEDSpecialMode, LedPwrOn_Animation);
		return;
	}

#endif

	switch (u8ColorMode)
	{
	case Mode0:
	case Mode1:
	case Mode2:
		if (u8KBLed_Status_Last == KBBL_FULL)
		{
			NCT7362_LedWmiMode4Pattern(100);
		}
		else if (u8KBLed_Status_Last == KBBL_HALF)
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
		CLEAR_MASK(u8Sys_Model, oobe_status);
		CLEAR_MASK(u8System_Flag1, oobe_kbled_status);
		CLEAR_MASK(u8KBLed_Event, KB_BL_OFF_BY_Timeout);
		u8KBLed_Timer = 0;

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
	KbledRamDebug(0x13);
}

void NCT7362_OGH_Led_Task_4ZoneKBLighting(void)
{
	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr))
	{
		return;
	}

	if (u8Mpm_LED_flag1 & 0x80)          //for factory LED test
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
			&& IS_MASK_CLEAR(u8Event_Status, evt_lid)
			&& (!u8Host_CS_Flag)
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
#if (HP_NEW_4ZONE_PWRON_LED)

	if (IS_MASK_SET(xLEDSpecialMode, LedPwrOn_Animation|LedPwrOn_DelaySync))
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
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	I2C_WR_BUFFER[0] = NCT7362_REG_EN_PWM1;
	I2C_WR_BUFFER[1] = 0x0F;	// SET PWM8 ~ 11 EN

	if (!I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0))
	{
		CLEAR_MASK(LED_Driver, NCT7362Y_INIT);
	}

	// GPIO function configuration Register
	I2C_WR_BUFFER[0] = NCT7362_REG_GPIO_SEL0;
	I2C_WR_BUFFER[1] = 0x55;	// GPIO 0/1/2/3 = PWM
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	I2C_WR_BUFFER[0] = NCT7362_REG_GPIO_SEL1;
	I2C_WR_BUFFER[1] = 0x55;	// GPIO 4/5/6/7 = PWM
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	I2C_WR_BUFFER[0] = NCT7362_REG_GPIO_SEL2;
	I2C_WR_BUFFER[1] = 0x55;	// GPIO 10/11/12/13 = PWM
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	KbledRamDebug(0x17);
}

void NCT7362_LedWmiMode4Pattern(UINT8 percent)
{
	UINT8 i;

	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr))
	{
		return;
	}

#if (HP_NEW_4ZONE_PWRON_LED)

	if (IS_MASK_SET(xLEDSpecialMode, LedPwrOn_Animation|LedPwrOn_DelaySync))
	{
		return;
	}

#endif

	if (SystemIsS0 && (!u8Host_CS_Flag))
	{
#if 0
		//Check OGH color to patch
		NXP9955B_UpdateRGB_OGHPatch(&RedColor, &GreenColor, &BlueColor, &RedColor, &GreenColor, &BlueColor);
		NXP9955B_UpdateRGB_OGHPatch(&RedColor1, &GreenColor1, &BlueColor1, &RedColor1, &GreenColor1, &BlueColor1);
		NXP9955B_UpdateRGB_OGHPatch(&RedColor2, &GreenColor2, &BlueColor2, &RedColor2, &GreenColor2, &BlueColor2);
		NXP9955B_UpdateRGB_OGHPatch(&RedColor3, &GreenColor3, &BlueColor3, &RedColor3, &GreenColor3, &BlueColor3);
#endif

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
			percent = 100;
		}

		KbledRamDebug(0x18);
		KbledRamDebug(percent);
#if 1
		ColorZone[0] = (UINT16)((u8Red_Color0*percent)/100);
		ColorZone[1] = (UINT16)((u8Green_Color0*percent)/100);
		ColorZone[2] = (UINT16)((u8Blue_Color0*percent)/100);
		ColorZone[3] = (UINT16)((u8Red_Color1*percent)/100);
		ColorZone[4] = (UINT16)((u8Green_Color1*percent)/100);
		ColorZone[5] = (UINT16)((u8Blue_Color1*percent)/100);
		ColorZone[6] = (UINT16)((u8Red_Color2*percent)/100);
		ColorZone[7] = (UINT16)((u8Green_Color2*percent)/100);
		ColorZone[8] = (UINT16)((u8Blue_Color2*percent)/100);
		ColorZone[9] = (UINT16)((u8Red_Color3*percent)/100);
		ColorZone[10]= (UINT16)((u8Green_Color3*percent)/100);
		ColorZone[11]= (UINT16)((u8Blue_Color3*percent)/100);
#else
		ColorZone[0] = u8Red_Color0;
		ColorZone[1] = u8Green_Color0;
		ColorZone[2] = u8Blue_Color0;
		ColorZone[3] = u8Red_Color1;
		ColorZone[4] = u8Green_Color1;
		ColorZone[5] = u8Blue_Color1;
		ColorZone[6] = u8Red_Color2;
		ColorZone[7] = u8Green_Color2;
		ColorZone[8] = u8Blue_Color2;
		ColorZone[9] = u8Red_Color3;
		ColorZone[10]= u8Green_Color3;
		ColorZone[11]= u8Blue_Color3;
#endif

		//=======================
		//	 ZONE 1 ~ ZONE 4
		//=======================
		for (i=0x00; i<(sizeof(NCT_Led_4Zone_Controltable)); i++)
		{
			// all default. 21K
			//SET PWM11 (FSCPxDUTY)
			I2C_WR_BUFFER[0] = NCT_Led_4Zone_Controltable[i];
			I2C_WR_BUFFER[1] = ~(ColorZone[i]);

			if (!I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0))
			{
				CLEAR_MASK(LED_Driver, NCT7362Y_INIT);
			}
		}
	}

	KbledRamDebug(0x19);
}

void NCT7362_ClearAllLedBuffer(void)
{
	BYTE i;

	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr))
	{
		return;
	}

#if (HP_NEW_4ZONE_PWRON_LED)

	if (IS_MASK_SET(xLEDSpecialMode, LedPwrOn_Animation|LedPwrOn_DelaySync))
	{
		return;
	}

#endif
	KbledRamDebug(0x1A);

	for (i=0x00; i<(sizeof(NCT_Led_4Zone_Controltable)); i++)
	{
		I2C_WR_BUFFER[0] = NCT_Led_4Zone_Controltable[i];
		I2C_WR_BUFFER[1] = 0xFF;

		if (!I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0))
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
		if (u8KBLed_Status_Last == KBBL_FULL)
		{
			NCT7362_LedWmiMode4Pattern(100);
		}
		else if (u8KBLed_Status_Last == KBBL_HALF)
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

void NCT7362_Factory_4Zone_Lighting_Control(UINT8 Red, UINT8 Green, UINT8 Blue)
{
	BYTE i;

	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr))
	{
		return;
	}

#if (HP_NEW_4ZONE_PWRON_LED)

	if (IS_MASK_SET(xLEDSpecialMode, LedPwrOn_Animation|LedPwrOn_DelaySync))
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
	for (i=0x00; i<(sizeof(NCT_Led_4Zone_Controltable)); i++)
	{
		I2C_WR_BUFFER[0] = NCT_Led_4Zone_Controltable[i];
		I2C_WR_BUFFER[1] = ~(ColorZone[i]);

		if (!I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0))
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

#if (HP_NEW_4ZONE_PWRON_LED)

	if (IS_MASK_SET(xLEDSpecialMode, LedPwrOn_Animation|LedPwrOn_DelaySync))
	{
		return;
	}

#endif
	KbledRamDebug(0x1E);
	NCT7362_ClearAllLedBuffer();
	// NEED TO CHECK 0502
	//=======================
	//		ZONE 1
	//=======================
	//SET PWM0 (FSCPxDUTY)	R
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
	NCT7362_Get_4Zone_KBBL_RGB((FourZoneKBBLMode1 & 0x0F), &Red, &Green, &Blue);
	ColorZone[0] = Red;
	ColorZone[1] = Green;
	ColorZone[2] = Blue;
	/*
	I2C_WR_BUFFER[0] = NCT_Zone1_Red;
	I2C_WR_BUFFER[1] = Red;		// duty 0x7F+1 / 256	50%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	//SET PWM1 (FSCPxDUTY)	G
	I2C_WR_BUFFER[0] = NCT_Zone1_Green;
	I2C_WR_BUFFER[1] = Green;	// duty 0xC0+1 / 256	75%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	//SET PWM2 (FSCPxDUTY)	B
	I2C_WR_BUFFER[0] = NCT_Zone1_Blue;
	I2C_WR_BUFFER[1] = Blue;	// duty 0xC0+1 / 256	25%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	*/
	//=======================
	//		ZONE 2
	//=======================
	//SET PWM3 (FSCPxDUTY)	R
	NCT7362_Get_4Zone_KBBL_RGB((FourZoneKBBLMode1 >> 4), &Red, &Green, &Blue);
	ColorZone[3] = Red;
	ColorZone[4] = Green;
	ColorZone[5] = Blue;
	/*
	I2C_WR_BUFFER[0] = NCT_Zone2_Red;
	I2C_WR_BUFFER[1] = Red;		// duty 0x7F+1 / 256	50%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	//SET PWM4 (FSCPxDUTY)	G
	I2C_WR_BUFFER[0] = NCT_Zone2_Green;
	I2C_WR_BUFFER[1] = Green;	// duty 0xC0+1 / 256	75%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	//SET PWM5 (FSCPxDUTY)	B
	I2C_WR_BUFFER[0] = NCT_Zone2_Blue;
	I2C_WR_BUFFER[1] = Blue;	// duty 0xC0+1 / 256	25%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	*/
	//=======================
	//		ZONE 3
	//=======================
	//SET PWM6 (FSCPxDUTY)	R
	NCT7362_Get_4Zone_KBBL_RGB((FourZoneKBBLMode2 & 0x0F), &Red, &Green, &Blue);
	ColorZone[6] = Red;
	ColorZone[7] = Green;
	ColorZone[8] = Blue;
	/*
	I2C_WR_BUFFER[0] = NCT_Zone3_Red;
	I2C_WR_BUFFER[1] = Red;		// duty 0x7F+1 / 256	50%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	//SET PWM7 (FSCPxDUTY)	G
	I2C_WR_BUFFER[0] = NCT_Zone3_Green;
	I2C_WR_BUFFER[1] = Green;	// duty 0xC0+1 / 256	75%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	//SET PWM8 (FSCPxDUTY)	B
	I2C_WR_BUFFER[0] = NCT_Zone3_Blue;
	I2C_WR_BUFFER[1] = Blue;	// duty 0xC0+1 / 256	25%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	*/
	//=======================
	//		ZONE 4
	//=======================
	//SET PWM9 (FSCPxDUTY)	R
	NCT7362_Get_4Zone_KBBL_RGB((FourZoneKBBLMode2 >> 4), &Red, &Green, &Blue);
	ColorZone[9] = Red;
	ColorZone[10] = Green;
	ColorZone[11] = Blue;
	/*
	I2C_WR_BUFFER[0] = NCT_Zone4_Red;
	I2C_WR_BUFFER[1] = Red;		// duty 0x7F+1 / 256	50%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	//SET PWM10 (FSCPxDUTY)	G
	I2C_WR_BUFFER[0] = NCT_Zone4_Green;
	I2C_WR_BUFFER[1] = Green;	// duty 0xC0+1 / 256	75%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	//SET PWM11 (FSCPxDUTY)	B
	I2C_WR_BUFFER[0] = NCT_Zone4_Blue;
	I2C_WR_BUFFER[1] = Blue;	// duty 0xC0+1 / 256	25%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0);
	*/
	KbledRamDebug(0x1F);

	//=======================
	//	 ZONE 1 ~ ZONE 4
	//=======================
	for (i=0x00; i<(sizeof(NCT_Led_4Zone_Controltable)); i++)
	{
		I2C_WR_BUFFER[0] = NCT_Led_4Zone_Controltable[i];
		I2C_WR_BUFFER[1] = ~(ColorZone[i]);

		if (!I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &I2C_WR_BUFFER[0], 0, 0))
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
		*RedValue = 0x00;
		*GreenValue = 0xFF;
		*BlueValue = 0xFF;
		break;

	case Backlight_Green:
		*RedValue = 0xFF;
		*GreenValue = 0x00;
		*BlueValue = 0xFF;
		break;

	case Backlight_Blue:
		*RedValue = 0xFF;
		*GreenValue = 0xFF;
		*BlueValue = 0x00;
		break;

	case Backlight_White:
		*RedValue = 0x00;
		*GreenValue = 0x00;
		*BlueValue = 0x00;
		break;

	case Backlight_Off:
	default:
		*RedValue = 0xFF;
		*GreenValue = 0xFF;
		*BlueValue = 0xFF;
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

