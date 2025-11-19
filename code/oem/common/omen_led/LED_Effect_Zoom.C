#include "..\include.h"

#if (HP_OMEN_KB_BL_ANIMATION)

const BYTE Zoom_ZoomPattern[6][4]=
{
	// LED1,LED2,LED3,LED4
	{ 00,  00,  00,  00},
	{ 00,  01,  01,  00},
	{ 01,  01,  01,  01},
	{ 01,  01,  01,  01},
	{ 00,  01,  01,  00},
	{ 00,  00,  00,  00}
};
#if 0
const BYTE code Zoom_HedgePattern[4][4]=
{
	// LED1,LED2,LED3,LED4
	{ 01,  00,  00,  01},
	{ 00,  01,  01,  00},
	{ 00,  01,  01,  00},
	{ 01,  00,  00,  01}
};
#endif
const BYTE Zoom_HedgePattern[7][4]=
{
	// LED1,LED2,LED3,LED4
	{ 01,  01,  01,  01},
	{ 01,  01,  01,  01},
	{ 00,  01,  01,  00},
	{ 00,  01,  01,  00},
	{ 00,  00,  00,  00},
	{ 00,  00,  00,  00},
	{ 00,  00,  00,  00}
};

void Zoom_5_Init(BYTE Pattern_No)
{
	LED_Zoom.Color.bRed = 0x55;
	LED_Zoom.Color.bGreen = 0xAA;
	LED_Zoom.Color.bBlue = 0xFF;
	LED_Zoom.Speed = 10;
	LED_Zoom.Duration =  1;
	LED_Zoom.Step = 0;
	LED_Zoom.Direct = Pattern_No;

	//HotKey_KBBL_LEVEL = 4;
	// Led_Max_Brightness = 0xFF;
	if (LED_Zoom.Direct == _Zoom_Zoom)
	{
		LED_Zoom.PattLen = sizeof(Zoom_ZoomPattern)/4;
	}
	else if (LED_Zoom.Direct == _Zoom_Hedge)
	{
		LED_Zoom.PattLen = sizeof(Zoom_HedgePattern)/4;
	}

	LED_Mode_Flag = _Def_Mode5_Zoom;
}

void Zoom_Service(BYTE Pattern_No)
{
	BYTE i,j;
	//WORD Calculate_BR;

	if (Led_Main_TimeBase % LED_Zoom.Speed)
	{
		return;
	}

	Led_Main_TimeBase = 0;
	LED_Zoom.Step++;

	if (LED_Zoom.Step>=LED_Zoom.PattLen)
	{
		LED_Zoom.Step = 0;
	}

	for (i=0; i<_ALL_LEDs; i++)						//PWM0 ~ PWM14
	{
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = 0x00; //R
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = 0x00; //G
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = 0x00; //B

		if (Pattern_No == _Zoom_Zoom)
		{
			j = Zoom_ZoomPattern[LED_Zoom.Step][i];
		}
		else if (Pattern_No == _Zoom_Hedge)
		{
			j = Zoom_HedgePattern[LED_Zoom.Step][i];
		}

		if (j)
		{
			SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = LED_Zoom.Color.bRed; //R
			SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = LED_Zoom.Color.bGreen; //G
			SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = LED_Zoom.Color.bBlue; //B
		}
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#endif
