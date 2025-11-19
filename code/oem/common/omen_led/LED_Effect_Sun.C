#include "..\include.h"

#if (HP_OMEN_KB_BL_ANIMATION)


#define LED_Sunlight        LED_Zoom            // 0x0120 ~ 0x0127, share with zoom variables
// sLED_ZONE   Color;          // 0-2
// BYTE        Speed;          // 3
// BYTE        Step;           // 4
// BYTE        Duration;       // 5
// BYTE        PattLen;        // 6
// BYTE        Direct;         // 7
#define SunlightColor   LED_Sunlight.PattLen // 0x0126   Zone1: bit 1, 0, Z2: bit3, 2, Z3: bit 5, 4, Z4: bit 7, 6 
#define Sunlight_Zx     LED_Star_x           // 0x0149 ~ 0x014C, bit0-6 for counter, bit7 for direction 0:up, 1: down

const BYTE Sunlight_Pattern[4][3] =
{
	{0xFA, 0x0A, 0x0A},
	{0xFA, 0x28, 0x0A},
	{0xFA, 0x46, 0x0A},
	{0xFA, 0x5A, 0x0A},
};

// =========================================================
// @subroutine - Setup_Sunlight_Speed
// @function - Setup_Sunlight_Speed
// @Upstream - Sun_Init
// @input    -
// @return   -
// @note     - init the speed for OGH/AP set (only 0: slow, 1: middle, 2: quick)
// =========================================================
void Setup_Sunlight_Speed(void)
{
	switch (LED_Sunlight.Speed)
	{
	case 0:                     // slow speed
		LED_Sunlight.Speed = 2;
		break;

	case 1:                     // middle speed
		LED_Sunlight.Speed = 3;
		break;

	case 2:                     // quick speed
		LED_Sunlight.Speed = 5;
		break;

	default:
		LED_Sunlight.Speed = 2;    // other for middle speed
	}
}

// =========================================================
// @subroutine - GetSunlightTotalStep
// @function - GetSunlightTotalStep
// @Upstream - Sunlight_Service
// @input    -
// @return   -
// @note     - get total max step, change by speed set
// =========================================================
BYTE GetSunlightTotalStep(void)
{
	if (LED_Sunlight.Speed == 1 || LED_Sunlight.Speed == 0)
	{
		return  127;                // return max step 127, from 0 - 127
	}
	else
	{
		return 128/LED_Sunlight.Speed; // return total step
	}
}

// =========================================================
// @subroutine - ProduceSunlightZoneX_Pattern
// @function - ProduceSunlightZoneX_Pattern
// @Upstream - Sunlight_Init
// @input    -
// @return   -
// @note     - init counter and color pattern
// =========================================================
void ProduceSunlightZoneX_Pattern()
{
	Sunlight_Zx[0].byte = rand() % ITempB05; // random to get start counter
	SunlightColor = rand();                       // init the color pattern by random
	Sunlight_Zx[2].byte = rand() % ITempB05; // random to get start counter

	if (SunlightColor == 0x00 || SunlightColor == 0x55 || SunlightColor == 0xAA || SunlightColor == 0xFF)   // 4 zone the same pattern to manual assign pagger
	{
		SunlightColor = 0xD8;       // 11011000
	}

	Sunlight_Zx[1].byte = rand() % ITempB05; // random to get start counter
	ITempB05 = GetSunlightTotalStep();  // get max step
	Sunlight_Zx[3].byte = ITempB05 - ((rand() % ITempB05)); // random to get start counter
}

// =========================================================
// @subroutine - AdjustmentSunlightColor
// @function - AdjustmentSunlightColor
// @Upstream - SunlightZone
// @input    - ITempB05 for max step
// @return   -
// @note     - The current color chases the next set of colors
// =========================================================
BYTE AdjustmentSunlightColor(BYTE bCurColor, BYTE bTagetColor, BYTE bStep)
{
	BYTE bColor;

	if (bCurColor <= bTagetColor)
	{
		bColor = (bTagetColor - bCurColor) * bStep / ITempB05;
		return bCurColor + bColor;
	}
	else
	{
		bColor = (bCurColor - bTagetColor) * bStep / ITempB05;
		return bCurColor - bColor;
	}
}

// =========================================================
// @subroutine - SunlightZone
// @function - SunlightZone
// @Upstream - Sunlight_Service
// @input    - ITempB05 for max step
// @return   -
// @note     - Get the next color value
// =========================================================
void SunlightZone(BYTE bZone, strStarVar *SunLight)
{
	ITempB04 = (SunlightColor >> (bZone*2)) & 0x03;        // get color index, [0]bit0,1 - [1]bit2,3 - [2]bit4,5 - [3]bit6,7
	ITempB03 = (ITempB04+1)&0x03;                       // next pattern
	SunLight->field.Count++;                                // increment counter by 1
	LED_Sunlight.Color.bRed = AdjustmentSunlightColor(Sunlight_Pattern[ITempB04][0], Sunlight_Pattern[ITempB03][0],SunLight->field.Count);
	LED_Sunlight.Color.bGreen = AdjustmentSunlightColor(Sunlight_Pattern[ITempB04][1], Sunlight_Pattern[ITempB03][1],SunLight->field.Count);
	LED_Sunlight.Color.bBlue = AdjustmentSunlightColor(Sunlight_Pattern[ITempB04][2], Sunlight_Pattern[ITempB03][2],SunLight->field.Count);

	if (SunLight->field.Count >= ITempB05)
	{
		SunLight->field.Count = 0;
		SunlightColor = (SunlightColor & (~(0x03 << (bZone*2)))) + (ITempB03 << (bZone*2));
	}

	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][0]] = LED_Sunlight.Color.bRed;   //R
	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][1]] = LED_Sunlight.Color.bGreen; //G
	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][2]] = LED_Sunlight.Color.bBlue;  //B
}

// =========================================================
// @subroutine -Sunlight_Init
// @function - Sunlight_Init
// @Upstream - Service_Led_Main_Func
// @input    -
// @return   -
// @note     - OGH UI only speed
// =========================================================
void Sun_Init()            // 10ms
{
	ProduceSunlightZoneX_Pattern();
	Setup_Sunlight_Speed();                 // setup by OGH/App
	// Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode_Sun;
}

// =========================================================
// @subroutine - Sunlight_Service
// @function - Sunlight_Service
// @Upstream - Service_Led_Main_Func
// @input    -
// @return   -
// @note     - Takes 1.14ms
// =========================================================
void Sun_Service()         // 10ms
{
	if (Led_Main_TimeBase % 4)	                // about 40ms, as 25 fps
	{
		return;
	}

	Led_Main_TimeBase = 0;
	ITempB05 = GetSunlightTotalStep();
	SunlightZone(0, &Sunlight_Zx[0]);          // processing zone 1
	SunlightZone(1, &Sunlight_Zx[1]);          // processing zone 2
	SunlightZone(2, &Sunlight_Zx[2]);          // processing zone 3
	SunlightZone(3, &Sunlight_Zx[3]);          // processing zone 4
	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef LED_Sunlight             // LED_Zoom            // share with zoom variables
#undef SunlightColor            // LED_Sunlight.PattLen // 0x0126   Zone1: bit 1, 0, Z2: bit3, 2, Z3: bit 5, 4, Z4: bit 7, 6 
#undef Sunlight_Zx               // LED_Star_x          // 0x0149 ~ 0x014C, bit0-6 for counter, bit7 for direction 0:up, 1: down

#endif
