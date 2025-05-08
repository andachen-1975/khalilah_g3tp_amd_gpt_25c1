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
#ifdef HP_4ZONE_COLOR_TUNING
	// 1. Red
	u8IdTune4z1R = 255;
	u8IdTune4z1G = 1;
	u8IdTune4z1B = 0;
	// 2. Omen Red
	u8IdTune4z2R = 255;
	u8IdTune4z2G = 14;
	u8IdTune4z2B = 3;
	// 3. Orange
	u8IdTune4z3R = 255;
	u8IdTune4z3G = 41;
	u8IdTune4z3B = 0;
	// 4. Mustard
	u8IdTune4z4R = 255;
	u8IdTune4z4G = 121;
	u8IdTune4z4B = 0;
	// 5. Yellow
	u8IdTune4z5R = 255;
	u8IdTune4z5G = 145;
	u8IdTune4z5B = 0;
	// 6. Bright Yellow
	u8IdTune4z6R = 255;
	u8IdTune4z6G = 207;
	u8IdTune4z6B = 0;
	// 7. Lime
	u8IdTune4z7R = 95;
	u8IdTune4z7G = 255;
	u8IdTune4z7B = 0;
	// 8. Green
	u8IdTune4z8R = 10;
	u8IdTune4z8G = 255;
	u8IdTune4z8B = 6;
	// 9. Teal
	u8IdTune4z9R = 45;
	u8IdTune4z9G = 255;
	u8IdTune4z9B = 73;
	// 10. Cyan
	u8IdTune4z10R = 20;
	u8IdTune4z10G = 250;
	u8IdTune4z10B = 130;
	// 11. Baby Blue
	u8IdTune4z11R = 15;
	u8IdTune4z11G = 197;
	u8IdTune4z11B = 255;
	// 12. Blue
	u8IdTune4z12R = 2;
	u8IdTune4z12G = 69;
	u8IdTune4z12B = 255;
	// 13. Dark
	u8IdTune4z13R = 0;
	u8IdTune4z13G = 0;
	u8IdTune4z13B = 255;
	// 14. Purple
	u8IdTune4z14R = 81;
	u8IdTune4z14G = 0;
	u8IdTune4z14B = 255;
	// 15. Magenta
	u8IdTune4z15R = 207;
	u8IdTune4z15G = 35;
	u8IdTune4z15B = 255;
	// 16. Pink
	u8IdTune4z16R = 255;
	u8IdTune4z16G = 0;
	u8IdTune4z16B = 180;
	// 17. Barbie
	u8IdTune4z17R = 255;
	u8IdTune4z17G = 0;
	u8IdTune4z17B = 60;
	// 18. White
	u8IdTune4z18R = 240;
	u8IdTune4z18G = 255;
	u8IdTune4z18B = 255;
#endif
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

void LedWmiModeReset(void)
{
	switch (LED_Address)
	{
#ifdef SUPPORT_LEDDRV_TLC59116

	case TLC59116_Addr :
		TLC59116_LedWmiModeReset();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B

	case NXP9955B_Addr :
		NXP9955B_LedWmiModeReset();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NCT7362

	case NCT7362Y_Addr :
		NCT7362_LedWmiModeReset();
		break;
#endif
	}
}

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
	ClearLEDBuffer();
	LedWmiModeReset();
}

/*
 * ** Keyboard Backlight LED Driver IC Manager **
 * 100ms Task
 */
void KBLedDrvManager(void)
{
#if (HP_4ZONE_DIAG_WAVE_TEST)
	HPDiagKBLedTestMode();
#endif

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

#if (HP_4ZONE_PWRON_ANIMATION)
#define LED_DELAY_SYNC_T0		100
#define LED_DELAY_SYNC_T1		50

const U_RGB_Data PwrOnRGBZone0[] =		// Zone 0 (Right)
{
	{{ 255,  50,   0 }},
	{{ 255,  10,  48 }},
	{{ 191,  15, 250 }},
	{{   0,  12, 245 }},
	{{  15, 255, 120 }},
	{{  21, 255,  10 }},
	{{ 255, 255,  10 }},
	{{ 255,  50,   0 }},
};

const U_RGB_Data PwrOnRGBZone1[] =		// Zone 1 (Mid)
{
	{{ 255,  15,   1 }},
	{{ 255,   4,  94 }},
	{{  90,   0, 255 }},
	{{   0,  50, 150 }},
	{{   0, 232,  61 }},
	{{  28, 250,   0 }},
	{{ 255, 180,   0 }},
	{{ 255,  15,   1 }},
};

const U_RGB_Data PwrOnRGBZone2[] =		// Zone 2 (Left)
{
	{{ 255,   1,   1 }},
	{{ 250,  15, 132 }},
	{{  37,   0, 216 }},
	{{  35, 142, 251 }},
	{{  40, 255,  50 }},
	{{  90, 255,   5 }},
	{{ 255, 133,   0 }},
	{{ 255,   1,   1 }},
};

const U_RGB_Data PwrOnRGBZone3[] =		// Zone 3 (WASD)
{
	{{ 255,  10,  22 }},
	{{ 250,  15, 230 }},
	{{   0,   0, 255 }},
	{{  10, 255, 242 }},
	{{  20, 255,   5 }},
	{{ 155, 255,  10 }},
	{{ 255,  50,   0 }},
	{{ 255,  10,  22 }},
};

const UINT8 PwrOnLedFPS[8] =
{
	15,
	15,
	15,
	15,
	15,
	15,
	15,
	10,
};

const U_RGB_Data *PwrOnRGBZone[] =
{
	PwrOnRGBZone0,
	PwrOnRGBZone1,
	PwrOnRGBZone2,
	PwrOnRGBZone3,
};

void LedPwrOnAnimationColorSet(void)
{
	switch (LED_Address)
	{
#ifdef SUPPORT_LEDDRV_TLC59116

	case TLC59116_Addr :
		TLC59116_LedPwrOnAnimationColorSet();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NXP9955B

	case NXP9955B_Addr :
		NXP9955B_LedPwrOnAnimationColorSet();
		break;
#endif
#ifdef SUPPORT_LEDDRV_NCT7362

	case NCT7362Y_Addr :
		NCT7362_LedPwrOnAnimationColorSet();
		break;
#endif
	}
}

void LedPwrOnDelaySyncDefaultInit(void)
{
	SET_MASK(u8LEDSpecialMode, LedPwrOn_DelaySync);
	u8LEDSpecialModeDlyCnt = LED_DELAY_SYNC_T0;
}

void LedPwrOnDelaySyncDefaultRun(void)
{
	if (u8LEDSpecialModeDlyCnt)
	{
		u8LEDSpecialModeDlyCnt--;

		if (u8LEDSpecialModeDlyCnt == LED_DELAY_SYNC_T1)
		{
			/* Set all off */
			CLEAR_MASK(u8LEDSpecialMode, LedPwrOn_DelaySync);
			ClearLEDBuffer();
			SET_MASK(u8LEDSpecialMode, LedPwrOn_DelaySync);
		}

		if (!u8LEDSpecialModeDlyCnt)
		{
			/* Restore LED settings */
			CLEAR_MASK(u8LEDSpecialMode, LedPwrOn_DelaySync);
			//if (FourZoneKBBLTestMode)	// NEED TO CHECK 0517
			//{
			//	NewFactoryFourZoneControl();
			//}
			//else
			{
				LedWmiModeReset();
			}
		}
	}
}

void LedPwrOnAnimationDefaultLoad(UINT8 TurnOnLED)
{
	/* Zone 0 */
	LEDSpecialBuf[0].Color[0] = PwrOnRGBZone0[0].Color[0];
	LEDSpecialBuf[0].Color[1] = PwrOnRGBZone0[0].Color[1];
	LEDSpecialBuf[0].Color[2] = PwrOnRGBZone0[0].Color[2];
	/* Zone 1 */
	LEDSpecialBuf[1].Color[0] = PwrOnRGBZone1[0].Color[0];
	LEDSpecialBuf[1].Color[1] = PwrOnRGBZone1[0].Color[1];
	LEDSpecialBuf[1].Color[2] = PwrOnRGBZone1[0].Color[2];
	/* Zone 2 */
	LEDSpecialBuf[2].Color[0] = PwrOnRGBZone2[0].Color[0];
	LEDSpecialBuf[2].Color[1] = PwrOnRGBZone2[0].Color[1];
	LEDSpecialBuf[2].Color[2] = PwrOnRGBZone2[0].Color[2];
	/* Zone 3 */
	LEDSpecialBuf[3].Color[0] = PwrOnRGBZone3[0].Color[0];
	LEDSpecialBuf[3].Color[1] = PwrOnRGBZone3[0].Color[1];
	LEDSpecialBuf[3].Color[2] = PwrOnRGBZone3[0].Color[2];
	SET_MASK(u8LEDSpecialMode, LedLoadPwrOnDefault);
	u8LEDSpecialModeTableSize = sizeof(PwrOnRGBZone3)/sizeof(U_RGB_Data);
	//u8LEDSpecialModeDlyCnt 	= 100;
	u8LEDSpecialModeDlyCnt = 0;
	u8LEDSpecialModeIndex = 0;
	u8LEDSpecialModeStep = 0;

	if (!TurnOnLED)
	{
		return;
	}

	LedPwrOnAnimationColorSet();
}


void LedPwrOnAnimationColorRun(void)
{
	UINT8 i,j;
	UINT8 Frame = 0;
	UINT16 TargetColor = 0;
	UINT16 CurrentColor = 0;
	UINT16 Delta = 0;
	const U_RGB_Data *Temp_Zone;
	const U_RGB_Data *TargetRGB;
	const U_RGB_Data *CurrentRGB;
	Frame = PwrOnLedFPS[u8LEDSpecialModeIndex];

	if (IS_MASK_CLEAR(u8LEDSpecialMode, LedLoadPwrOnDefault))
	{
		LedPwrOnAnimationDefaultLoad(1);
		return;
	}

	if (u8LEDSpecialModeDlyCnt)
	{
		u8LEDSpecialModeDlyCnt--;
		return;
	}

	for (i = 0 ; i < 4; i++)	// Zone
	{
		Temp_Zone = PwrOnRGBZone[i];

		if ((u8LEDSpecialModeIndex+1) >= u8LEDSpecialModeTableSize)
		{
			TargetRGB = &Temp_Zone[0];
		}
		else
		{
			TargetRGB = &Temp_Zone[u8LEDSpecialModeIndex+1];
		}

		CurrentRGB = &Temp_Zone[u8LEDSpecialModeIndex];

		for (j = 0 ; j < 3 ; j++)	// RGB
		{
			CurrentColor = CurrentRGB->Color[j];
			TargetColor = TargetRGB->Color[j];
			LEDSpecialTargetBuf[i].Color[j] = TargetColor;

			if (TargetColor >= CurrentColor)
			{
				Delta = TargetColor-CurrentColor;
			}
			else
			{
				Delta = CurrentColor-TargetColor;
			}

			if (u8LEDSpecialModeStep < Frame)
			{
				wTemp1 = (Delta*u8LEDSpecialModeStep)/Frame;

				if (TargetColor >= CurrentColor)
				{
					LEDSpecialBuf[i].Color[j] = CurrentColor + wTemp1;
				}
				else
				{
					LEDSpecialBuf[i].Color[j] = CurrentColor - wTemp1;
				}
			}
			else
			{
				LEDSpecialBuf[i].Color[j] = TargetColor;
			}
		}
	}

	//u8LEDSpecialModeDlyCnt = 4;
	u8LEDSpecialModeDlyCnt = 3;
	u8LEDSpecialModeStep++;

	if (u8LEDSpecialModeStep>=Frame)
	{
		u8LEDSpecialModeStep = 0;
		u8LEDSpecialModeIndex++;

		if (u8LEDSpecialModeIndex >= u8LEDSpecialModeTableSize)
		{
			if (u8LEDSpecialModeRunCnt && IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
			{
				if (u8LEDSpecialModeRunCnt)
				{
					u8LEDSpecialModeRunCnt--;
				}

				LedPwrOnAnimationDefaultLoad(0);
			}
			else
			{
				/* End */
				u8LEDSpecialModeRunCnt = 0;
				u8LEDSpecialModeIndex = 0;
				CLEAR_MASK(u8LEDSpecialMode, LedPwrOn_Animation+LedLoadPwrOnDefault);
				LedPwrOnDelaySyncDefaultInit();
			}
		}
	}

	LedPwrOnAnimationColorSet();
}

void FourZoneLed_SpecialCtrl(void)
{
	if ((u8SKU_ID != FourZone_RGB) || (LED_Init != Init_Done) || (!u8LEDSpecialMode))
	{
		return;
	}

	if (IS_MASK_SET(u8LEDSpecialMode, LedPwrOn_Animation))
	{
		LedPwrOnAnimationColorRun();
		return;
	}

	if (IS_MASK_SET(u8LEDSpecialMode, LedPwrOn_DelaySync))
	{
		LedPwrOnDelaySyncDefaultRun();
		return;
	}
}

#endif
#if (HP_4ZONE_OGH_RGB_PATCH)
const Led_RGB OGH_Org_Color[] =
{
	{ 234,   0,  42 },	/* Red				0xEA/0x00/0x2A	*/
	{ 249,  53,  15 },	/* Omen Red			0xF9/0x35/0x0F	*/
	{ 250, 113,  15 },	/* Orange			0xFA/0x71/0x0F	*/
	{ 250, 172,  15 },	/* Mustard			0xFA/0xAC/0x0F	*/
	{ 250, 211,  15 },	/* Yellow			0xFA/0xD3/0x0F	*/
	{ 250, 250,  15 },	/* Bright Yellow	0xFA/0xFA/0x0F	*/
	{ 132, 250,  15 },	/* Lime				0x84/0xFA/0x0F	*/
	{  15, 250,  54 },	/* Green			0x0F/0xFA/0x36	*/
	{  15, 250, 132 },	/* Teal				0x0F/0xFA/0x84	*/
	{  15, 250, 211 },	/* Cyan				0x0F/0xFA/0xD3	*/
	{  15, 211, 250 },	/* Baby Blue		0x0F/0xD3/0xFA	*/
	{  15, 132, 250 },	/* Blue				0x0F/0x84/0xFA	*/
	{  15,  54, 250 },	/* Dark Bule		0x0F/0x36/0xFA	*/
	{ 113,  15, 250 },	/* Purple			0x71/0x0F/0xFA	*/
	{ 191,  15, 250 },	/* Magenta			0xBF/0x0F/0xFA	*/
	{ 250,  15, 231 },	/* Pink				0xFA/0x0F/0xE7	*/
	{ 250,  15, 132 },	/* Barbie			0xFA/0x0F/0x84	*/
	{ 255, 255, 255 },	/* White			0xFF/0xFF/0xFF	*/
};

const Led_RGB OGH_Patch_Color[] =
{
	{ 255,   0,   0 },	/* Red				0xFF/0x00/0x00	*/
	{ 255,  15,   1 },	/* Omen Red			0xFF/0x0F/0x01	*/
	{ 255,  50,   0 },	/* Orange			0xFF/0x32/0x00	*/
	{ 255, 133,   0 },	/* Mustard			0xFF/0x85/0x00	*/
	{ 255, 180,   0 },	/* Yellow			0xFF/0xB4/0x00	*/
	{ 255, 255,  10 },	/* Bright Yellow	0xFF/0xFF/0x0A	*/
	{  90, 255,   5 },	/* Lime				0x5A/0xFF/0x05	*/
	{  20, 255,   5 },	/* Green			0x14/0xFF/0x05	*/
	{  40, 255,  50 },	/* Teal				0x28/0xFF/0x32	*/
	{  15, 255, 120 },	/* Cyan				0x0F/0xFF/0x78	*/
	{   0,   0,   0 },	/* Baby Blue		*/
	{   0,  50, 150 },	/* Blue				0x00/0x32/0x96	*/
	{   0,   0, 255 },	/* Dark Bule		0x00/0x00/0xFF	*/
	{  90,   0, 255 },	/* Purple			0x5A/0x00/0xFF	*/
	{   0,   0,   0 },	/* Magenta			*/
	{   0,   0,   0 },	/* Pink				*/
	{   0,   0,   0 },	/* Barbie			*/
	{   0,   0,   0 },	/* White			*/
};
#endif

void FourZoneLed_OGH_RGB_Patch(UINT8 *RGB_Org, UINT8 *RGB_Mod)
{
#if (HP_4ZONE_OGH_RGB_PATCH)
	UINT8 i, j;

	/* i = 0~3 => Zone1/2/3/4 */
	for (i = 0; i < 4; i++)
	{
		if (IS_MASK_CLEAR(OGH_RGB_Patch_MISC, SkipPatch))
		{
			/* Set orignal OGH RGB first */
			*((RGB_Mod+(i*3))+0) = *((RGB_Org+(i*3))+0);		/* Red		*/
			*((RGB_Mod+(i*3))+1) = *((RGB_Org+(i*3))+1);		/* Green	*/
			*((RGB_Mod+(i*3))+2) = *((RGB_Org+(i*3))+2);		/* Blue 	*/

			/* To find OGH path color */
			for (j = 0; j < (sizeof(OGH_Org_Color)/sizeof(Led_RGB)); j++)
			{
				if ((OGH_Org_Color[j].Red == *((RGB_Org+(i*3))+0))
						&& (OGH_Org_Color[j].Green == *((RGB_Org+(i*3))+1))
						&& (OGH_Org_Color[j].Blue == *((RGB_Org+(i*3))+2)))
				{
					if ((OGH_Patch_Color[j].Red == 0x00)
							&& (OGH_Patch_Color[j].Green == 0x00)
							&& (OGH_Patch_Color[j].Blue == 0x00))
					{
						/* If RGB patch code = 0x00, use orignal OGH RGB */
						*((RGB_Mod+(i*3))+0) = *((RGB_Org+(i*3))+0);		/* Red		*/
						*((RGB_Mod+(i*3))+1) = *((RGB_Org+(i*3))+1);		/* Green	*/
						*((RGB_Mod+(i*3))+2) = *((RGB_Org+(i*3))+2);		/* Blue		*/
					}
					else
					{
						*((RGB_Mod+(i*3))+0) = OGH_Patch_Color[j].Red;
						*((RGB_Mod+(i*3))+1) = OGH_Patch_Color[j].Green;
						*((RGB_Mod+(i*3))+2) = OGH_Patch_Color[j].Blue;
					}

					break;
				}
			}
		}
		else
		{
			/* Skip OGH RGB patch */
			*((RGB_Mod+(i*3))+0) = *((RGB_Org+(i*3))+0);		/* Red		*/
			*((RGB_Mod+(i*3))+1) = *((RGB_Org+(i*3))+1);		/* Green	*/
			*((RGB_Mod+(i*3))+2) = *((RGB_Org+(i*3))+2);		/* Blue		*/
		}
	}

#else
	UINT8 i;

	/* i = 0~3 => Zone1/2/3/4 */
	for (i = 0; i < 4; i++)
	{
		*((RGB_Mod+(i*3))+0) = *((RGB_Org+(i*3))+0);		/* Red		*/
		*((RGB_Mod+(i*3))+1) = *((RGB_Org+(i*3))+1);		/* Green	*/
		*((RGB_Mod+(i*3))+2) = *((RGB_Org+(i*3))+2);		/* Blue		*/
	}

#endif
}
#endif

#if (HP_4ZONE_DIAG_WAVE_TEST)
/* From centre to sides */
const Diag_Test_Mode LEDWaveTest_0[] =
{
	{{   0,   0,   0,   0}},
	{{	 0, 100,   0,	0}},
	{{ 100, 100, 100, 100}},
	{{ 100,   0, 100, 100}},
};

/* From sides to centre */
const Diag_Test_Mode LEDWaveTest_1[] =
{
	{{   0,   0,   0,   0}},
	{{ 100,   0, 100, 100}},
	{{ 100, 100, 100, 100}},
	{{	 0, 100,   0,	0}},
};

/* From right to left */
const Diag_Test_Mode LEDWaveTest_2[] =
{
	{{   0,   0,   0,   0}},
	{{ 100,   0,   0,   0}},
	{{ 100, 100,   0,   0}},
	{{ 100, 100, 100, 100}},
	{{   0, 100, 100, 100}},
	{{	 0,   0, 100, 100}},
};

/* From left to right */
const Diag_Test_Mode LEDWaveTest_3[] =
{
	{{   0,   0,   0,   0}},
	{{   0,   0, 100, 100}},
	{{   0, 100, 100, 100}},
	{{ 100, 100, 100, 100}},
	{{ 100, 100,   0,   0}},
	{{ 100,   0,   0,   0}},
};

void ClearHPDiagKBLedTestMode(void)
{
	u8Led4ZoneWaveTestCmd = 0;
	u8Led4ZoneWaveMode = 0;
	u8Led4ZoneTestMode = 0;
	u8Led4ZoneTestDelay = 0;
	u8Led4ZoneTestDir = 0;
	u8Led4ZoneTesIndex = 0;
	u8Led4ZoneTestRed = 0;
	u8Led4ZoneTestGreen = 0;
	u8Led4ZoneTestBlue = 0;
}

void HPDiagKBLedTestMode(void)
{
	if ((u8SKU_ID == FourZone_RGB) && IS_MASK_SET(u8BIOS_OPTION_MODE, uefi_F2_HP_diag))
	{
		if (u8Led4ZoneWaveTestCmd)
		{
			if (u8Led4ZoneWaveTestCmd == TestMode_Enable)
			{
				u8Led4ZoneTestDir = u8Led4ZoneWaveMode;
				u8Led4ZoneTestMode = WaveTest_Enable;
			}

			if (u8Led4ZoneWaveTestCmd == TestMode_Disable)
			{
				ClearHPDiagKBLedTestMode();
				LedWmiModeReset();
			}

			u8Led4ZoneWaveTestCmd = 0x00;
		}

		if (IS_MASK_SET(u8Led4ZoneTestMode, WaveTest_Enable))
		{
#if 0// 1
			u8Led4ZoneTestRed = u8Red_Color0;
			u8Led4ZoneTestGreen = u8Green_Color0;
			u8Led4ZoneTestBlue = u8Blue_Color0;
#endif
			ProcessTestModeLed();
			LedPwrOnAnimationColorSet();
		}
	}
	else
	{
		/* Not 4 zone KB or System not in UEFI F2 diag mode */
		ClearHPDiagKBLedTestMode();
	}
}

void ProcessTestModeLed(void)
{
	const Diag_Test_Mode *LED_Test;
	UINT8 u8LED_Test_Size;

	if (IS_MASK_CLEAR(u8Led4ZoneTestMode, WaveTest_Init))
	{
		SET_MASK(u8Led4ZoneTestMode, WaveTest_Init);
		u8Led4ZoneTesIndex = 0;
		u8Led4ZoneTestDelay = 0;
		u8KBLed_Timer = 0x00;
		u8KBLed_Event = 0x00;
	}

	switch (u8Led4ZoneTestDir)
	{
	case From_Centre_To_Sides:
	default:
		LED_Test = LEDWaveTest_0;
		u8LED_Test_Size = (sizeof(LEDWaveTest_0)/(sizeof(Diag_Test_Mode)));
		break;

	case From_Sides_To_Centre:
		LED_Test = LEDWaveTest_1;
		u8LED_Test_Size = (sizeof(LEDWaveTest_1)/(sizeof(Diag_Test_Mode)));
		break;

	case From_Right_To_Left:
		LED_Test = LEDWaveTest_2;
		u8LED_Test_Size = (sizeof(LEDWaveTest_2)/(sizeof(Diag_Test_Mode)));
		break;

	case From_Left_To_Right:
		LED_Test = LEDWaveTest_3;
		u8LED_Test_Size = (sizeof(LEDWaveTest_3)/(sizeof(Diag_Test_Mode)));
		break;
	}

	LEDSpecialBuf[0].Color[0] = ((int)LED_Test[u8Led4ZoneTesIndex].color[0]*u8Led4ZoneTestRed)/100;
	LEDSpecialBuf[0].Color[1] = ((int)LED_Test[u8Led4ZoneTesIndex].color[0]*u8Led4ZoneTestGreen)/100;
	LEDSpecialBuf[0].Color[2] = ((int)LED_Test[u8Led4ZoneTesIndex].color[0]*u8Led4ZoneTestBlue)/100;
	LEDSpecialBuf[1].Color[0] = ((int)LED_Test[u8Led4ZoneTesIndex].color[1]*u8Led4ZoneTestRed)/100;
	LEDSpecialBuf[1].Color[1] = ((int)LED_Test[u8Led4ZoneTesIndex].color[1]*u8Led4ZoneTestGreen)/100;
	LEDSpecialBuf[1].Color[2] = ((int)LED_Test[u8Led4ZoneTesIndex].color[1]*u8Led4ZoneTestBlue)/100;
	LEDSpecialBuf[2].Color[0] = ((int)LED_Test[u8Led4ZoneTesIndex].color[2]*u8Led4ZoneTestRed)/100;
	LEDSpecialBuf[2].Color[1] = ((int)LED_Test[u8Led4ZoneTesIndex].color[2]*u8Led4ZoneTestGreen)/100;
	LEDSpecialBuf[2].Color[2] = ((int)LED_Test[u8Led4ZoneTesIndex].color[2]*u8Led4ZoneTestBlue)/100;
	LEDSpecialBuf[3].Color[0] = ((int)LED_Test[u8Led4ZoneTesIndex].color[3]*u8Led4ZoneTestRed)/100;
	LEDSpecialBuf[3].Color[1] = ((int)LED_Test[u8Led4ZoneTesIndex].color[3]*u8Led4ZoneTestGreen)/100;
	LEDSpecialBuf[3].Color[2] = ((int)LED_Test[u8Led4ZoneTesIndex].color[3]*u8Led4ZoneTestBlue)/100;

	if (u8Led4ZoneTestDelay < 10)	/* Time duration: 1 second */
	{
		u8Led4ZoneTestDelay++;
		return;
	}
	else
	{
		u8Led4ZoneTestDelay = 0 ;
	}

	if ((u8Led4ZoneTesIndex+1) >= u8LED_Test_Size)
	{
		u8Led4ZoneTesIndex = 0;
	}
	else
	{
		u8Led4ZoneTesIndex++;
	}
}
#endif

