#include "..\include.h"

#if (HP_OMEN_KB_BL_ANIMATION)


#define LED_Confetti            LED_Zoom            // 0x0120 ~ 0x0127, share with zoom variables
// sLED_ZONE   Color;          // 0-2
// BYTE        Speed;          // 3
// BYTE        Step;           // 4
// BYTE        Duration;       // 5
// BYTE        PattLen;        // 6
// BYTE        Direct;         // 7
//#define ConfettiColor   LED_Confetti.Duration // 0x0125   Zone1: bit 1, 0, Z2: bit3, 2, Z3: bit 5, 4, Z4: bit 7, 6
#define ConfettiColor   LED_Confetti.Duration   // 0x0125   Zone1: bit 0~3, Zone2: bit 4~7
#define ConfettiColor2  LED_Confetti.PattLen    // 0x0126   Zone3: bit 0~3, Zone4: bit 4~7
#define Confetti_x      LED_Star_x          // 0x0149 ~ 0x014C, bit0-6 for counter, bit7 for direction 0:up, 1: down

const BYTE Confetti_Pattern[][3] =
{
	//  Red         Green       Blue
	{255-20, 0, 0          },
	{0, 255-90, 0          },
	{0, 0, 255-80     },
	{ (255-20)/2, (255-90)/2, 0          },
	{ 0, (255-90)/2, (255-80)/2 },
	{ (255-20)/2, (255-90)/2, 0          },
};

// =========================================================
// @subroutine - Setup_Confetti_Speed
// @function - Setup_Confetti_Speed
// @Upstream - Confetti_Init
// @input    -
// @return   -
// @note     - init the speed for OGH/AP set (only 0: slow, 1: middle, 2: quick)
// =========================================================
void Setup_Confetti_Speed(void)
{
	switch (LED_Confetti.Speed)
	{
	case 0:                     // slow speed
		LED_Confetti.Speed = 7;
		break;

	case 1:                     // middle speed
		LED_Confetti.Speed = 11;
		break;

	case 2:                     // quick speed
		LED_Confetti.Speed = 21;
		break;

	default:
		LED_Confetti.Speed = 7;    // other for middle speed
	}
}

// =========================================================
// @subroutine - GetConfettiTotalStep
// @function - GetConfettiTotalStep
// @Upstream - Confetti_Service
// @input    -
// @return   -
// @note     - get total max step, change by speed set
// =========================================================
BYTE GetConfettiTotalStep(void)
{
	if (LED_Confetti.Speed == 1 || LED_Confetti.Speed == 0)
	{
		return  127;                // return max step 127, from 0 - 127
	}
	else
	{
		return 128/LED_Confetti.Speed; // return total step
	}
}

// =========================================================
// @subroutine - GeneratorZoneX_Pattern
// @function - GeneratorZoneX_Pattern
// @Upstream - Confetti_Init
// @input    -
// @return   -
// @note     - init counter and color pattern
// =========================================================
void GeneratorZoneX_Pattern()
{
	ITempB05 = GetConfettiTotalStep();  // get max step
	Confetti_x[0].byte = rand() % ITempB05; // random to get start counter
	ITempB01 = rand() & 0x07;               // zone1: init the color pattern by random

	if (ITempB01 >= 6)                      // if over 6 colors
	{
		ITempB01 = (rand() & 0x03) + (rand() & 0x01);    // random to 0-4
	}

	ITempB02 = (rand() & 0x70);               // zone2: init the color pattern by random
	Confetti_x[2].byte = rand() % ITempB05; // random to get start counter

	if (ITempB02 >= 0x60)                   // if over 6 colors
	{
		ITempB02 = (rand() & 0x30) + (rand() & 0x10) + 1;    // random to 1-5
	}

	ConfettiColor = ITempB01+ITempB02;
	// generator zone3/4 pattern color
	ITempB01 = rand() & 0x07;               // zone3: init the color pattern by random

	if (ITempB01 >= 6)                      // if over 6 colors
	{
		ITempB01 = (rand() & 0x03) + (rand() & 0x01);     // random to 0-4
	}

	ITempB02 = rand() & 0x70;               // zone4: init the color pattern by random
	Confetti_x[3].byte = ITempB05 - (rand() % ITempB05); // random to get start counter

	if (ITempB02 >= 0x60)                   // if over 6 colors
	{
		ITempB02 = (rand() & 0x30) + (rand() & 0x10) + 1;    // random to 1-5
	}

	ConfettiColor2 = ITempB01+ITempB02;     // init the color pattern by random
	Confetti_x[1].byte = rand() % ITempB05; // random to get start counter
}

// =========================================================
// @subroutine - AdjustmentConfettiColor
// @function - AdjustmentConfettiColor
// @Upstream - ConfettiZone
// @input    - ITempB05 for max step
// @return   -
// @note     - The current color chases the next set of colors
// =========================================================
BYTE AdjustmentConfettiColor(BYTE bCurColor, BYTE bTagetColor, BYTE bStep)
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

BYTE GetCurrentZoneColorStage(BYTE bZone)
{
	switch (bZone)
	{
	case 0:             // zone 1
		return  ConfettiColor & 0xf;                // bit 0 ~ 3

	case 1:             // zone 2
		return (ConfettiColor>>4) & 0xf;            // bit 4 ~ 7

	case 2:             // zone 3
		return  ConfettiColor2 & 0xf;               // bit 0 ~ 3

	case 3:             // zone 4
		return (ConfettiColor2 >> 4) & 0xf;         // bit 4 ~ 7
	}

	return  ConfettiColor & 0xf;                        // default bit0~3
}

void StoreCurrentZoneColorStage(BYTE bZone, BYTE bStage)
{
	switch (bZone)
	{
	case 0:             // zone 1
		ConfettiColor = (ConfettiColor & 0xf0) + bStage;              // bit 0 ~ 3
		break;

	case 1:             // zone 2
		ConfettiColor = (ConfettiColor & 0x0f) + (bStage << 4);       // bit 4 ~ 7
		break;

	case 2:             // zone 3
		ConfettiColor2 = (ConfettiColor2 & 0xf0) + bStage;            // bit 0 ~ 3
		break;

	case 3:             // zone 4
		ConfettiColor2 = (ConfettiColor2 & 0x0f) + (bStage << 4);     // bit 4 ~ 7
		break;
	}
}

// =========================================================
// @subroutine - ConfettiZone
// @function - ConfettiZone
// @Upstream - ConfettiZone
// @input    - ITempB05 for max step
// @return   -
// @note     - Get the next color value
// =========================================================
void ConfettiZone(BYTE bZone, strStarVar *Confet)
{
	ITempB04 = GetCurrentZoneColorStage(bZone);        // get color index,
	ITempB03 = (ITempB04+1)&0x0f;                       // next pattern

	if (ITempB03 >= 6) { ITempB03 = 0; }                // max 6 patterns

	Confet->field.Count++;                                // increment counter by 1
	LED_Confetti.Color.bRed = 20+AdjustmentConfettiColor(Confetti_Pattern[ITempB04][0], Confetti_Pattern[ITempB03][0],Confet->field.Count);
	// if( ITempB04 == 0 ) LED_Confetti.Color.bRed += 20;
	LED_Confetti.Color.bGreen = 90+AdjustmentConfettiColor(Confetti_Pattern[ITempB04][1], Confetti_Pattern[ITempB03][1],Confet->field.Count);
	// if( ITempB04 == 1 ) LED_Confetti.Color.bGreen += 90;
	LED_Confetti.Color.bBlue = 80+AdjustmentConfettiColor(Confetti_Pattern[ITempB04][2], Confetti_Pattern[ITempB03][2],Confet->field.Count);

	// if( ITempB04 == 2 ) LED_Confetti.Color.bBlue += 80;
	if (Confet->field.Count >= ITempB05)
	{
		Confet->field.Count = 0;
		StoreCurrentZoneColorStage(bZone, ITempB03);        // update stage
	}

	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][0]] = LED_Confetti.Color.bRed;   //R
	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][1]] = LED_Confetti.Color.bGreen; //G
	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][2]] = LED_Confetti.Color.bBlue;  //B
}

// =========================================================
// @subroutine - Confetti_Init
// @function - Confetti_Init
// @Upstream - Service_Led_Main_Func
// @input    -
// @return   -
// @note     - OGH UI only speed
// =========================================================
void Confetti_Init()            // 14
{
	Setup_Confetti_Speed();                     // setup by OGH / App
	GeneratorZoneX_Pattern();
	// Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode_Confetti;
}

// =========================================================
// @subroutine - Confetti_Service
// @function - Confetti_Service
// @Upstream - Service_Led_Main_Func
// @input    -
// @return   -
// @note     - Takes 1.14ms
// =========================================================
void Confetti_Service()         // 10ms     // 14
{
	if (Led_Main_TimeBase % 4)	                // about 40ms, as 25 fps
	{
		return;
	}

	Led_Main_TimeBase = 0;
	ITempB05 = GetConfettiTotalStep();
	ConfettiZone(0, &Confetti_x[0]);          // processing zone 1
	ConfettiZone(1, &Confetti_x[1]);          // processing zone 2
	ConfettiZone(2, &Confetti_x[2]);          // processing zone 3
	ConfettiZone(3, &Confetti_x[3]);          // processing zone 4
	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef LED_Confetti             // LED_Zoom            // share with zoom variables
#undef ConfettiColor            // LED_Confetti.Duration   // 0x0125   Zone1: bit 0~3, Zone2: bit 4~7
#undef ConfettiColor2           // LED_Confetti.PattLen    // 0x0126   Zone3: bit 0~3, Zone4: bit 4~7
#undef Confetti_x               // LED_Star_x          // 0x0149 ~ 0x014C, bit0-6 for counter, bit7 for direction 0:up, 1: down

#endif
