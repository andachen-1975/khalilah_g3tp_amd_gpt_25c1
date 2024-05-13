/*-----------------------------------------------------------------------------
 * TITLE: OEM_KBLED_HAL.C
 *
 * Author : RDC1
 *
 * The file is the hal file of keyboard backlight led
 *---------------------------------------------------------------------------*/

#include "..\include.h"
#include "oem_include.h"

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

void KB_BL_4ZoneAddrScan(void)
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

/*
 * Keyboard LED driver IC power on initialize variables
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
}
/*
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

void ExitFactoryFourZoneControl(void)
{
	switch (LED_Address)
	{
#ifdef SUPPORT_LEDDRV_TLC59116

	case TLC59116_Addr :
		TLC59116_ClearAllLedBuffer();
		TLC59116_LedWmiModeReset();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B

	case NXP9955B_Addr :
		NXP9955B_ClearAllLedBuffer();
		NXP9955B_LedWmiModeReset();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NCT7362

	case NCT7362Y_Addr :
		NCT7362_ClearAllLedBuffer();
		NCT7362_LedWmiModeReset();
		break;
#endif
	}
}

/*
 * ** Keyboard Backlight LED Driver IC Manager **
 * 100ms Task
 */
void KBLedDrvManager(void)
{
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
			NCT7362_OGH_Led_Task_Reload();
			NCT7362_OGH_Led_Task_4ZoneKBLighting();
		}

		break;
#endif
	}
}
#endif
