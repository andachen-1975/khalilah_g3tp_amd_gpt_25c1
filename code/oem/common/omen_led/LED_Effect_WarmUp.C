#include "..\include.h"

#if (HP_OMEN_KB_BL_ANIMATION)


#define LED_WarmUp          LED_Zoom            // 0x0120 ~ 0x0127, share with zoom variables
// sLED_ZONE   Color;          // 0-2       // 0x0120 ~ 0x0122
// BYTE        Speed;          // 3         // 0x0123
// BYTE        Step;           // 4         // 0x0124
// BYTE        Duration;       // 5         // 0x0125
// BYTE        PattLen;        // 6         // 0x0126
// BYTE        Direct;         // 7         // 0x0127

#define CMaxWarmupStep      50                 // about 50*40ms = 2S

void WarmUp_Init(void)
{
	LedZone[0].bRed = KB_Default_Red_Color;
	LedZone[0].bGreen = KB_Default_Green_Color;
	LedZone[0].bBlue = KB_Default_Blue_Color;
	LedZone[1].bRed = KB_Default_Red_Color;
	LedZone[1].bGreen = KB_Default_Green_Color;
	LedZone[1].bBlue = KB_Default_Blue_Color;
	LedZone[2].bRed = KB_Default_Red_Color;
	LedZone[2].bGreen = KB_Default_Green_Color;
	LedZone[2].bBlue = KB_Default_Blue_Color;
	LedZone[3].bRed = KB_Default_Red_Color;
	LedZone[3].bGreen = KB_Default_Green_Color;
	LedZone[3].bBlue = KB_Default_Blue_Color;
	LED_WarmUp.Speed = 0;                               //
	LED_WarmUp.Direct = 1;                              // 1 for up, 0 for down.
	Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode20_AnimationOn;
}

void WarmUp_Service(void)
{
	BYTE i;

	if (Led_Main_TimeBase % 4)	                     // about 40ms as 25fps
	{
		return;
	}

	Led_Main_TimeBase = 0;

	if (LED_WarmUp.Direct)                  // light up
	{
		LED_WarmUp.Speed+=2;

		if (LED_WarmUp.Speed >= 10)
		{
			LED_WarmUp.Direct = 0;          // going down the light
		}
	}
	else                                    // light down
	{
		LED_WarmUp.Speed--;

		if (LED_WarmUp.Speed == 0)          // warm up finished ?
		{
			LED_Mode_Flag = 0;
			LED_Run_Mode = _Def_Mode_Dark;  // turn off all of the LED
			//Fg_AnimationOn = 1;             // has been ran.
		}
	}

	for (i=0; i<4; i++)
	{
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = LedZone[i].bRed * LED_WarmUp.Speed / 10;   //R
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = LedZone[i].bGreen * LED_WarmUp.Speed / 10; //G
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = LedZone[i].bBlue * LED_WarmUp.Speed / 10;  //B
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
}

void LightingStaticWhite_Init(void)
{
	LED_WarmUp.Speed = 0;                               //
	LED_WarmUp.Direct = 1;                              // 1 for up, 0 for down.
	LedZone[0].bRed = 15;
	LedZone[0].bGreen = 132;
	LedZone[0].bBlue = 250;
	LedZone[1].bRed = 113;
	LedZone[1].bGreen = 15;
	LedZone[1].bBlue = 250;
	LedZone[2].bRed = 249;
	LedZone[2].bGreen = 53;
	LedZone[2].bBlue = 15;
	LedZone[3].bRed = 250;
	LedZone[3].bGreen = 172;
	LedZone[3].bBlue = 15;
	Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode_White;
}

void LightingStaticWhite_Service(void)
{
	BYTE i;

	if (Led_Main_TimeBase % 4)	                     // about 40ms as 25fps
	{
		return;
	}

	Led_Main_TimeBase = 0;

	if (LED_WarmUp.Direct)                  // light up
	{
		LED_WarmUp.Speed++;

		if (LED_WarmUp.Speed >= CMaxWarmupStep)
		{
			LED_WarmUp.Direct = 0;          // going down the light
		}
	}
	else                                    // light down
	{
		return;                             // do nothing, keep white
	}

	for (i=0; i<_ALL_LEDs; i++)
	{
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = LedZone[i].bRed * LED_WarmUp.Speed / CMaxWarmupStep;    //R
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = LedZone[i].bGreen * LED_WarmUp.Speed / CMaxWarmupStep;  //G
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = LedZone[i].bBlue * LED_WarmUp.Speed / CMaxWarmupStep;   //B
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#endif
