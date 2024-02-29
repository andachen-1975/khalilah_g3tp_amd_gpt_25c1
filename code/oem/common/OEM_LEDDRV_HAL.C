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
	{TLC_SMB_ADDR,		TLC59116_Addr,	tlc59116_led_init},	// Bit0 ; OMEN set 1 ; Victus17 set 0
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B
	{NXP_SMB_ADDR,		NXP9955B_Addr,	NXP9955B_led_init},	// Bit1 ; OMEN set 1 ; Victus17 set 0
#endif
#ifdef SUPPORT_LEDDRV_NCT7362
	{NCT7362_SMB_ADDR,	NCT7362Y_Addr,	NCT7362_led_init},	// Bit2 ; OMEN set 0 ; Victus17 set 1
#endif
};

void KB_BL_4ZoneAddrScan(void)
{
	BYTE i;

	for (i=0x00; i<(sizeof(Led_4Zone_Addresstable)/sizeof(BL_Addr)); i++)
	{
		if (I2CCompatibleWrite2Read(SmLed_Ch,	Led_4Zone_Addresstable[i].Address,1,0,0,0))
		{
			SET_MASK(LED_Address,Led_4Zone_Addresstable[i].ACK);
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
		tlc59116_ClearAllLedbuffer();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B

	case NXP9955B_Addr :
		NXP9955B_Clear_AllLedbuffer();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NCT7362

	case NCT7362Y_Addr :
		NCT7362_Clear_AllLedbuffer();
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
	u8Wmi_Brightness = 100;
	//2017/6/29 Johnny add for OCC adjust percent +
	//PercentZone5 = 100;
	//PercentZone6 = 100;
	//PercentZone7 = 100;
	//PercentZone8 = 100;
	//2017/6/29 Johnny add for OCC adjust percent -
#ifdef SUPPORT_LEDDRV_TLC59116
	TLC59116_initial_data();
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B
	NXP9955B_initial_data();
#endif
#ifdef SUPPORT_LEDDRV_NCT7362
	NCT7362_initial_data();
#endif
}
/*
 */
void LedWmiMode4Pattern(void)
{
	switch (LED_Address)
	{
#ifdef SUPPORT_LEDDRV_TLC59116

	case TLC59116_Addr :
		tlc59116_LedWmiMode4Pattern();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B

	case NXP9955B_Addr :
		NXP9955B_LedWmiMode4Pattern();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NCT7362

	case NCT7362Y_Addr :
		NCT7362_LedWmiMode4Pattern();
		break;
#endif
	}
}

void FactoryFourZoneControl(void)
{
	switch (LED_Address)
	{
#ifdef SUPPORT_LEDDRV_TLC59116

	case TLC59116_Addr :
		tlc59116_New_Factory_4Zone_Control();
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

void FactoryLightingFourZoneControlZone(UINT8 Red, UINT8 Green, UINT8 Blue)
{
	switch (LED_Address)
	{
#ifdef SUPPORT_LEDDRV_TLC59116

	case TLC59116_Addr :
		tlc59116_factory_lighting4Zone_control_zone(Red, Green, Blue);
		break;
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B

	case NXP9955B_Addr :
		NXP9955B_factory_lighting4Zone_control_zone(Red, Green, Blue);
		break;
#endif
#ifdef SUPPORT_LEDDRV_NCT7362

	case NCT7362Y_Addr :
		//		Red ^= 0xFF;
		//		Green ^= 0xFF;
		//		Blue ^= 0xFF;
		NCT7362_factory_lighting4Zone_control_zone(Red, Green, Blue);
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
		tlc59116_ClearAllLedbuffer();
		tlc59116_LedWmiModeReset();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B

	case NXP9955B_Addr :
		NXP9955B_Clear_AllLedbuffer();
		NXP9955B_LedWmiModeReset();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NCT7362

	case NCT7362Y_Addr :
		NCT7362_Clear_AllLedbuffer();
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
		if (IS_MASK_CLEAR(LED_DRIVER, TLC59116_INIT))
		{
			tlc59116_led_init();	// initial fail retry 100ms
		}
		else if (u8SKU_ID != KBLED_Normal)
		{
			OMCC_led_task_reload();
			OMCC_led_task_4zoneKBlighting();
		}

		break;
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B

	case NXP9955B_Addr :
		if (IS_MASK_CLEAR(LED_DRIVER, NXP9955B_INIT))
		{
			NXP9955B_led_init();	// initial fail retry 100ms
		}
		else if (u8SKU_ID != KBLED_Normal)
		{
			NXP9955B_OMCC_led_task_reload();
			NXP9955B_OMCC_led_task_4zoneKBlighting();
		}

		break;
#endif
#ifdef SUPPORT_LEDDRV_NCT7362

	case NCT7362Y_Addr :
		if (IS_MASK_CLEAR(LED_DRIVER, NCT7362Y_INIT))
		{
			NCT7362_led_init();		// initial fail retry 100ms
		}
		else if (u8SKU_ID != KBLED_Normal)
		{
			NCT7362_OMCC_led_task_reload();
			NCT7362_OMCC_led_task_4zoneKBlighting();
		}

		break;
#endif
	}
}
#endif
