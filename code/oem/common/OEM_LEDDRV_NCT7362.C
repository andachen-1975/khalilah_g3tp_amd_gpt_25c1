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

void NCT7362_led_init(void)
{
	BYTE i;
	LED_DRIVER = 0;

	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr)||IS_MASK_SET(u8KBLed_Event,CS_Leave_LED))
	{
		return;
	}

	if ((u8SKU_ID == KBLED_Normal)||(IS_MASK_SET(LED_DRIVER, NCT7362Y_INIT)))
	{
		return;
	}

	KbledRamDebug(0x10);
	SET_MASK(LED_DRIVER, NCT7362Y_INIT);
	SET_MASK(LED_DRIVER, NCT7362Y_STOP);
	/* Setup polarity of GPIO #0 */
	i2C_Ch2WrBuf[0] = NCT7362_REG_GPIO0_DOUT_POL;
	i2C_Ch2WrBuf[1] = 0xFF;	// GPIO 0/1/2/3 = PWM
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	/* Setup polarity of GPIO #1 */
	i2C_Ch2WrBuf[0] = NCT7362_REG_GPIO1_DOUT_POL;
	i2C_Ch2WrBuf[1] = 0xFF;	// GPIO 0/1/2/3 = PWM
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);

	switch (u8ColorMode)
	{
	case Mode0:
	case Mode1:
	case Mode2:
		if (u8KBLed_Status_Last == KBBL_FULL)
		{
			NCT7362_LedWmiMode4Pattern();
		}
		else
		{
			//=======================
			//	 ZONE 1 ~ ZONE 4
			//=======================
			for (i=0x00; i<(sizeof(NCT_Led_4Zone_Controltable)); i++)
			{
				i2C_Ch2WrBuf[0] = NCT_Led_4Zone_Controltable[i];
				i2C_Ch2WrBuf[1] = 0xFF;

				if (!I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0))
				{
					CLEAR_MASK(LED_DRIVER, NCT7362Y_INIT);
				}
			}
		}

		break;

	default:
		break;
	}

	NCT7362_led_on_off();
	KbledRamDebug(0x11);
}

void NCT7362_OMCC_led_task_reload(void)
{
	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr))
	{
		return;
	}

	KbledRamDebug(0x12);

	if (IS_MASK_SET(u8Led_WmiCmd, Led_Bios_OK))
	{
		u8ColorMode = u8Wmi_ColorMode;
		CLEAR_MASK(LED_DRIVER, NCT7362Y_STOP);
		CLEAR_MASK(u8Led_WmiCmd, Led_Bios_OK);
	}

	//OMCC Lighting MODE STATIC/OFF change>>>>>
	if (u8Wmi_Brightness_ON_OFF_back != u8Wmi_Brightness_ON_OFF)
	{
		if (IS_MASK_SET(u8Wmi_Brightness_ON_OFF, OMCC_ON_OFF))
		{
			u8KBLed_Status_Last = KBBL_FULL;
		}
		else
		{
			u8KBLed_Status_Last = KBBL_OFF;
		}

		u8Wmi_Brightness_ON_OFF_back = u8Wmi_Brightness_ON_OFF;
	}

	//OMCC Lighting MODE STATIC/OFF change<<<<<
	KbledRamDebug(0x13);
}

void NCT7362_OMCC_led_task_4zoneKBlighting(void)
{
	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr))
	{
		return;
	}

	if (u8Mpm_LED_flag1&0x80)          //for factory LED test
	{
		return;
	}

	KbledRamDebug(0x14);

	/* BIOS will set wmi command ok bit5 after wmi called,
	 * then EC will do the reload led color mode, once reloaded clear bit5.
	 */
	if (SystemIsS0 && IS_MASK_SET(LED_DRIVER, NCT7362Y_INIT))
	{
		switch (u8ColorMode)
		{
		case Mode0:
			if (IS_MASK_CLEAR(LED_DRIVER, NCT7362Y_STOP))
			{
				if (u8KBLed_Status_Last == KBBL_FULL)
				{
					NCT7362_LedWmiMode4Pattern();
				}

				SET_MASK(LED_DRIVER, NCT7362Y_STOP);
			}

			break;

		default:
			break;
		}
	}

	KbledRamDebug(0x15);
}

void NCT7362_led_on_off(void)
{
	KbledRamDebug(0x16);
	/*
	i2C_Ch2WrBuf[0] = NCT7362_REG_GPIO0_DIR;
	i2C_Ch2WrBuf[1] = 0x00;	// SET PWM0 ~ 7 EN
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	*/
	// PWM  Enable Register
	i2C_Ch2WrBuf[0] = NCT7362_REG_EN_PWM0;
	i2C_Ch2WrBuf[1] = 0xFF;	// SET PWM0 ~ 7 EN
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	i2C_Ch2WrBuf[0] = NCT7362_REG_EN_PWM1;
	i2C_Ch2WrBuf[1] = 0x0F;	// SET PWM8 ~ 11 EN

	if (!I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0))
	{
		CLEAR_MASK(LED_DRIVER, NCT7362Y_INIT);
	}

	// GPIO function configuration Register
	i2C_Ch2WrBuf[0] = NCT7362_REG_GPIO_SEL0;
	i2C_Ch2WrBuf[1] = 0x55;	// GPIO 0/1/2/3 = PWM
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	i2C_Ch2WrBuf[0] = NCT7362_REG_GPIO_SEL1;
	i2C_Ch2WrBuf[1] = 0x55;	// GPIO 4/5/6/7 = PWM
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	i2C_Ch2WrBuf[0] = NCT7362_REG_GPIO_SEL2;
	i2C_Ch2WrBuf[1] = 0x55;	// GPIO 10/11/12/13 = PWM
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	KbledRamDebug(0x17);
}

void NCT7362_LedWmiMode4Pattern(void)
{
	BYTE i;

	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr))
	{
		return;
	}

	KbledRamDebug(0x18);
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

	//=======================
	//	 ZONE 1 ~ ZONE 4
	//=======================
	for (i=0x00; i<(sizeof(NCT_Led_4Zone_Controltable)); i++)
	{
		// all default. 21K
		//SET PWM11 (FSCPxDUTY)
		i2C_Ch2WrBuf[0] = NCT_Led_4Zone_Controltable[i];
		i2C_Ch2WrBuf[1] = ~(ColorZone[i]);

		if (!I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0))
		{
			CLEAR_MASK(LED_DRIVER, NCT7362Y_INIT);
		}
	}

	KbledRamDebug(0x19);
}

void NCT7362_Clear_AllLedbuffer(void)
{
	BYTE i;

	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr))
	{
		return;
	}

	KbledRamDebug(0x1A);

	for (i=0x00; i<(sizeof(NCT_Led_4Zone_Controltable)); i++)
	{
		i2C_Ch2WrBuf[0] = NCT_Led_4Zone_Controltable[i];
		i2C_Ch2WrBuf[1] = 0xFF;

		if (!I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0))
		{
			CLEAR_MASK(LED_DRIVER, NCT7362Y_INIT);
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
		NCT7362_LedWmiMode4Pattern();
		break;

	default:
		break;
	}

	KbledRamDebug(0x1D);
}

//void NCT7362_LedenterS3(void)
//{
//	NCT7362_Clear_AllLedbuffer();
//}


void NCT7362_New_Factory_4Zone_Control(void)
{
	BYTE Red, Green, Blue;

	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr))
	{
		return;
	}

	KbledRamDebug(0x1E);
	NCT7362_Clear_AllLedbuffer();
	//=======================
	//		ZONE 1
	//=======================
	//SET PWM0 (FSCPxDUTY)	R
	NCT7362_Get_4Zone_KBBL_RGB((FourZoneKBBLMode1 & 0x0F), &Red, &Green, &Blue);
	i2C_Ch2WrBuf[0] = NCT_Zone1_Red;
	i2C_Ch2WrBuf[1] = Red;		// duty 0x7F+1 / 256	50%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	//SET PWM1 (FSCPxDUTY)	G
	i2C_Ch2WrBuf[0] = NCT_Zone1_Green;
	i2C_Ch2WrBuf[1] = Green;	// duty 0xC0+1 / 256	75%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	//SET PWM2 (FSCPxDUTY)	B
	i2C_Ch2WrBuf[0] = NCT_Zone1_Blue;
	i2C_Ch2WrBuf[1] = Blue;	// duty 0xC0+1 / 256	25%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	//=======================
	//		ZONE 2
	//=======================
	//SET PWM3 (FSCPxDUTY)	R
	NCT7362_Get_4Zone_KBBL_RGB((FourZoneKBBLMode1 >> 4), &Red, &Green, &Blue);
	i2C_Ch2WrBuf[0] = NCT_Zone2_Red;
	i2C_Ch2WrBuf[1] = Red;		// duty 0x7F+1 / 256	50%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	//SET PWM4 (FSCPxDUTY)	G
	i2C_Ch2WrBuf[0] = NCT_Zone2_Green;
	i2C_Ch2WrBuf[1] = Green;	// duty 0xC0+1 / 256	75%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	//SET PWM5 (FSCPxDUTY)	B
	i2C_Ch2WrBuf[0] = NCT_Zone2_Blue;
	i2C_Ch2WrBuf[1] = Blue;	// duty 0xC0+1 / 256	25%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	//=======================
	//		ZONE 3
	//=======================
	//SET PWM6 (FSCPxDUTY)	R
	NCT7362_Get_4Zone_KBBL_RGB((FourZoneKBBLMode2 & 0x0F), &Red, &Green, &Blue);
	i2C_Ch2WrBuf[0] = NCT_Zone3_Red;
	i2C_Ch2WrBuf[1] = Red;		// duty 0x7F+1 / 256	50%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	//SET PWM7 (FSCPxDUTY)	G
	i2C_Ch2WrBuf[0] = NCT_Zone3_Green;
	i2C_Ch2WrBuf[1] = Green;	// duty 0xC0+1 / 256	75%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	//SET PWM8 (FSCPxDUTY)	B
	i2C_Ch2WrBuf[0] = NCT_Zone3_Blue;
	i2C_Ch2WrBuf[1] = Blue;	// duty 0xC0+1 / 256	25%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	//=======================
	//		ZONE 4
	//=======================
	//SET PWM9 (FSCPxDUTY)	R
	NCT7362_Get_4Zone_KBBL_RGB((FourZoneKBBLMode2 >> 4), &Red, &Green, &Blue);
	i2C_Ch2WrBuf[0] = NCT_Zone4_Red;
	i2C_Ch2WrBuf[1] = Red;		// duty 0x7F+1 / 256	50%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	//SET PWM10 (FSCPxDUTY)	G
	i2C_Ch2WrBuf[0] = NCT_Zone4_Green;
	i2C_Ch2WrBuf[1] = Green;	// duty 0xC0+1 / 256	75%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	//SET PWM11 (FSCPxDUTY)	B
	i2C_Ch2WrBuf[0] = NCT_Zone4_Blue;
	i2C_Ch2WrBuf[1] = Blue;	// duty 0xC0+1 / 256	25%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	KbledRamDebug(0x1F);
}

void NCT7362_factory_lighting4Zone_control_zone(UINT8 Red, UINT8 Green, UINT8 Blue)
{
	BYTE i;

	if (IS_MASK_CLEAR(LED_Address, NCT7362Y_Addr))
	{
		return;
	}

	KbledRamDebug(0x20);
	NCT7362_Clear_AllLedbuffer();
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
		i2C_Ch2WrBuf[0] = NCT_Led_4Zone_Controltable[i];
		i2C_Ch2WrBuf[1] = ~(ColorZone[i]);

		if (!I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0))
		{
			CLEAR_MASK(LED_DRIVER, NCT7362Y_INIT);
		}
	}

	KbledRamDebug(0x21);
}

void NCT7362_Get_4Zone_KBBL_RGB(BYTE ColorMode, BYTE *RedValue, BYTE *GreenValue, BYTE *BlueValue)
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


void NCT7362_initial_data(void)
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
		i2C_Ch2WrBuf[0] = i;
		i2C_Ch2WrBuf[1] = Test_RAM5;	// duty 0x7F+1 / 256  50%
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	}

	/*
	// all default. 21K
	//SET PWM11 (FSCPxDUTY)
	i2C_Ch2WrBuf[0] = 0xA6;
	i2C_Ch2WrBuf[1] = 0x00;	// duty 0x7F+1 / 256  50%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	//SET PWM12 (FSCPxDUTY)
	i2C_Ch2WrBuf[0] = 0xA8;
	i2C_Ch2WrBuf[1] = 0x00;	// duty 0xC0+1 / 256	75%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	//SET PWM13 (FSCPxDUTY)
	i2C_Ch2WrBuf[0] = 0xAA;
	i2C_Ch2WrBuf[1] = 0x00;	// duty 0xC0+1 / 256	25%
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	*/
	//set gpio mode
	//GPIO13	Blue ->SET PWM11
	//GPIO14	Green->SET PWM12
	//GPIO15	Red	->SET PWM	13
	i2C_Ch2WrBuf[0] = NCT7362_REG_GPIO_SEL2;
	i2C_Ch2WrBuf[1] = 0x40;	// GPIO 13 = PWM
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	i2C_Ch2WrBuf[0] = NCT7362_REG_GPIO_SEL3;
	i2C_Ch2WrBuf[1] = 0x05;	// GPIO 14,15 = PWM
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	i2C_Ch2WrBuf[0] = NCT7362_REG_EN_PWM1;
	i2C_Ch2WrBuf[1] = 0x38;	// SET PWM11 12 13 EN
	I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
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
		i2C_Ch2WrBuf[0] = NCT7362_REG_GPIO_SEL2;
		i2C_Ch2WrBuf[1] = 0x50;	// SET 13 12 PWM , 11 GPIO
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
		i2C_Ch2WrBuf[0] = NCT7362_REG_GPIO1_DIR;
		i2C_Ch2WrBuf[1] = 0xFD;	// SET 11 GPIO	11111101
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
		i2C_Ch2WrBuf[0] = NCT7362_REG_EN_PWM1;
		i2C_Ch2WrBuf[1] = 0x0C;	// SET PWM10 11 EN
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
		//FSCPxCFG
		//use default  : PWM resolution is 1/256, duty control by (FSCPxDUTY),PWM output is not inverse
		i2C_Ch2WrBuf[0] = 0xB0+5;
		i2C_Ch2WrBuf[1] = 0x44;
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
		//FSCPxDIV
		//use default  : PWM freq = 21K?
		i2C_Ch2WrBuf[0] = 0xA5;
		i2C_Ch2WrBuf[1] = 0x02;
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
		i2C_Ch2WrBuf[0] = 0xA7;
		i2C_Ch2WrBuf[1] = 0x02;
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
		//SET PWM10 (FSCPxDUTY)
		i2C_Ch2WrBuf[0] = 0xA4;
		i2C_Ch2WrBuf[1] = 0x7F;	// duty 0x7F+1 / 256  50%
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
		//SET PWM11 (FSCPxDUTY)
		i2C_Ch2WrBuf[0] = 0xA6;
		i2C_Ch2WrBuf[1] = 0xC0;	// duty 0xC0+1 / 256	75%
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
		//SET GPIO11 OUTPUT HIGH
		i2C_Ch2WrBuf[0] = NCT7362_REG_GPIO1_DOUT;
		i2C_Ch2WrBuf[1] = 0x02;
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	}

	if (StevenTest1 == 2)
	{
		//set all gpio mode and use StevenTest2 ctrol high low
		//GPIO11: Blue
		//GPIO12: Green
		//GPIO13: Red
		i2C_Ch2WrBuf[0] = NCT7362_REG_GPIO_SEL2;
		i2C_Ch2WrBuf[1] = 0x00;
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
		i2C_Ch2WrBuf[0] = NCT7362_REG_GPIO1_DIR;
		i2C_Ch2WrBuf[1] = 0xF1;
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
		//SET GPIO11 OUTPUT HIGH
		i2C_Ch2WrBuf[0] = NCT7362_REG_GPIO1_DOUT;
		i2C_Ch2WrBuf[1] = StevenTest2;
		I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR,2, &i2C_Ch2WrBuf[0], 0, 0);
	}
}
#endif // #if 0
//==============================================================================//

#endif // #ifdef SUPPORT_LEDDRV_NCT7362
#endif // #if (LIGHTING_CONTROL)

