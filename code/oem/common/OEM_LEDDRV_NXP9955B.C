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

void NXP9955B_led_init(void)
{
	UINT8 BUF[2];
	BUF[0] = 0xA1;
	LED_DRIVER = 0;

	if (IS_MASK_CLEAR(LED_Address, NXP9955B_Addr) || IS_MASK_SET(u8KBLed_Event,CS_Leave_LED))
	{
		return;
	}

	if ((u8SKU_ID == KBLED_Normal)||(IS_MASK_SET(LED_DRIVER, NXP9955B_INIT)))
	{
		return;
	}

	SET_MASK(LED_DRIVER, NXP9955B_INIT);
	SET_MASK(LED_DRIVER, NXP9955B_STOP);

	if (!bRWSMBus(SmLed_Ch,SMbusWB,NXP_SMB_ADDR,NXP9955B_MODE1,&BUF[0], 0))
	{
		//LED_DRIVER = 0xFE;	// TBD_20230605
		CLEAR_MASK(LED_DRIVER, NXP9955B_INIT);
		return;
	}

	switch (u8ColorMode)
	{
	case Mode0:
	case Mode1:
	case Mode2:
		if (u8KBLed_Status_Last == KBBL_FULL)
		{
			//NXP9955B_LedWmiMode4Pattern();
		}
		else
		{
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
		}

		break;

	default:
		break;
	}

	if (!I2CCompatibleWrite2Read(SmLed_Ch, NXP_SMB_ADDR,13, &I2C_WR_BUFFER[0], 0, 0))
	{
		CLEAR_MASK(LED_DRIVER, NXP9955B_INIT);
	}

	NXP9955B_led_on_off(0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0x3F);    /* set all channels on */
}

void NXP9955B_OMCC_led_task_reload(void)
{
	if (IS_MASK_CLEAR(LED_Address, NXP9955B_Addr))
	{
		return;
	}

	if (IS_MASK_SET(u8Led_WmiCmd, Led_Bios_OK))
	{
		u8ColorMode = u8Wmi_ColorMode;
		CLEAR_MASK(LED_DRIVER, NXP9955B_STOP);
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
}

void NXP9955B_OMCC_led_task_4zoneKBlighting(void)
{
	if (IS_MASK_CLEAR(LED_Address, NXP9955B_Addr))
	{
		return;
	}

	if (u8Mpm_LED_flag1&0x80)          //for factory LED test
	{
		return;
	}

	/* BIOS will set wmi command ok bit5 after wmi called,
	 * then EC will do the reload led color mode, once reloaded clear bit5.
	 */
	if (SystemIsS0 && IS_MASK_SET(LED_DRIVER, NXP9955B_INIT))
	{
		switch (u8ColorMode)
		{
		case Mode0:
			if (IS_MASK_CLEAR(LED_DRIVER, NXP9955B_STOP))
			{
				if (u8KBLed_Status_Last == KBBL_FULL)
				{
					NXP9955B_LedWmiMode4Pattern();
				}

				SET_MASK(LED_DRIVER, NXP9955B_STOP);
			}

			break;

		default:
			break;
		}
	}
}

void NXP9955B_led_on_off(UINT8 led0, UINT8 led1, UINT8 led2, UINT8 led3, UINT8 led4, UINT8 led5, UINT8 iref)
{
	bRWSMBus(SmLed_Ch,SMbusWB,NXP_SMB_ADDR,NXP9955B_LEDOUT0,&led0, 0);
	bRWSMBus(SmLed_Ch,SMbusWB,NXP_SMB_ADDR,NXP9955B_LEDOUT1,&led1, 0);
	bRWSMBus(SmLed_Ch,SMbusWB,NXP_SMB_ADDR,NXP9955B_LEDOUT2,&led2, 0);
	bRWSMBus(SmLed_Ch,SMbusWB,NXP_SMB_ADDR,NXP9955B_LEDOUT3,&led3, 0);
	bRWSMBus(SmLed_Ch,SMbusWB,NXP_SMB_ADDR,NXP9955B_LEDOUT4,&led4, 0);
	bRWSMBus(SmLed_Ch,SMbusWB,NXP_SMB_ADDR,NXP9955B_LEDOUT5,&led5, 0);
	bRWSMBus(SmLed_Ch,SMbusWB,NXP_SMB_ADDR,NXP9955B_IREFALL,&iref, 0);
	//======================================================================
}
/* BIOS will set wmi command ok bit5 after wmi called,
 * then EC will do the reload led color mode, once reloaded clear bit5.
 */


void NXP9955B_LedWmiMode4Pattern(void)
{
	WORD percent_zone;

	if (IS_MASK_CLEAR(LED_Address, NXP9955B_Addr))
	{
		return;
	}

	percent_zone = u8Wmi_Brightness;
	I2C_WR_BUFFER[0] = 0x8A;
	I2C_WR_BUFFER[1] = u8Red_Color0;        // PWM0 duty
	I2C_WR_BUFFER[2] = u8Green_Color0;      // PWM1 duty
	I2C_WR_BUFFER[3] = u8Blue_Color0;       // PWM2 duty
	I2C_WR_BUFFER[4] = u8Red_Color1;       // PWM3 duty
	I2C_WR_BUFFER[5] = u8Green_Color1;     // PWM4 duty
	I2C_WR_BUFFER[6] = u8Blue_Color1;      // PWM5 duty
	I2C_WR_BUFFER[7] = u8Red_Color2;       // PWM6 duty
	I2C_WR_BUFFER[8] = u8Green_Color2;     // PWM7 duty
	I2C_WR_BUFFER[9] = u8Blue_Color2;      // PWM8 duty
	I2C_WR_BUFFER[10] =u8Red_Color3;       // PWM9 duty
	I2C_WR_BUFFER[11] =u8Green_Color3;     // PWM10 duty
	I2C_WR_BUFFER[12] =u8Blue_Color3;      // PWM11 duty
	I2CCompatibleWrite2Read(SmLed_Ch, NXP_SMB_ADDR,13, &I2C_WR_BUFFER[0], 0, 0);
}

void NXP9955B_Clear_AllLedbuffer(void)
{
	//	BYTE i;
	if (IS_MASK_CLEAR(LED_Address, NXP9955B_Addr))
	{
		return;
	}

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
	I2CCompatibleWrite2Read(SmLed_Ch, NXP_SMB_ADDR,13, &I2C_WR_BUFFER[0], 0, 0);
	//============================================================================
}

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
		NXP9955B_LedWmiMode4Pattern();
		break;

	default:
		break;
	}
}

void NXP9955B_LedenterS3(void)
{
	NXP9955B_Clear_AllLedbuffer();
}

void NXP9955B_factory_lighting4Zone_control_zone(UINT8 Red, UINT8 Green, UINT8 Blue)
{
	if (IS_MASK_CLEAR(LED_Address, NXP9955B_Addr))
	{
		return;
	}

	NXP9955B_Clear_AllLedbuffer();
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
	I2CCompatibleWrite2Read(SmLed_Ch, NXP_SMB_ADDR,13, &I2C_WR_BUFFER[0], 0, 0);
}

void NXP9955B_New_Factory_4Zone_Control(void)
{
	BYTE Red, Green, Blue;

	if (IS_MASK_CLEAR(LED_Address, NXP9955B_Addr))
	{
		return;
	}

	NXP9955B_Clear_AllLedbuffer();
	I2C_WR_BUFFER[0] = 0x8A;
	// For Zone1 test
	NXP9955B_Get_4Zone_KBBL_RGB((FourZoneKBBLMode1 & 0x0F), &Red, &Green, &Blue);
	I2C_WR_BUFFER[1] = Red;     // PWM0 duty  R
	I2C_WR_BUFFER[2] = Green;   // PWM1 duty  G
	I2C_WR_BUFFER[3] = Blue;    // PWM2 duty  B
	// For Zone2 test
	NXP9955B_Get_4Zone_KBBL_RGB((FourZoneKBBLMode1 >> 4), &Red, &Green, &Blue);
	I2C_WR_BUFFER[4] = Red;     // PWM3 duty  R
	I2C_WR_BUFFER[5] = Green;   // PWM4 duty  G
	I2C_WR_BUFFER[6] = Blue;    // PWM5 duty  B
	// For Zone3 test
	NXP9955B_Get_4Zone_KBBL_RGB((FourZoneKBBLMode2 & 0x0F), &Red, &Green, &Blue);
	I2C_WR_BUFFER[7] = Red;     // PWM6 duty  R
	I2C_WR_BUFFER[8] = Green;   // PWM7 duty  G
	I2C_WR_BUFFER[9] = Blue;    // PWM8 duty  B
	// For Zone4 test
	NXP9955B_Get_4Zone_KBBL_RGB((FourZoneKBBLMode2 >> 4), &Red, &Green, &Blue);
	I2C_WR_BUFFER[10] = Red;    // PWM9 duty  R
	I2C_WR_BUFFER[11] = Green;  // PWM10 duty G
	I2C_WR_BUFFER[12] = Blue;   // PWM11 duty B
	I2CCompatibleWrite2Read(SmLed_Ch, NXP_SMB_ADDR,13, &I2C_WR_BUFFER[0], 0, 0);
}

void NXP9955B_Get_4Zone_KBBL_RGB(BYTE ColorMode, BYTE *RedValue, BYTE *GreenValue, BYTE *BlueValue)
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

void NXP9955B_initial_data(void)
{
	RedColor4 = 0x00;
	GreenColor4 = 0xFF;
	BlueColor4 =  0x00;
}

#endif // #ifdef SUPPORT_LEDDRV_NXP9955B
#endif // #if (LIGHTING_CONTROL)

