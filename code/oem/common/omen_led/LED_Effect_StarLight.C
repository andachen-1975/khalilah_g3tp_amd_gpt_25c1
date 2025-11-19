#include "..\include.h"

#if (HP_OMEN_KB_BL_ANIMATION)


BYTE bStarUpColorStep;
#define LED_Star        LED_Zoom                // 0x0120~0x0127
// sLED_ZONE   Color;          // 0-2
// BYTE        Speed;          // 3
// BYTE        Step;           // 4
// BYTE        Duration;       // 5
// BYTE        PattLen;        // 6
// BYTE        Direct;         // 7
#define LED_Star2       LED_Wave                // 0x0128~0x012F
// sLED_ZONE   Color;          // 0-2
// BYTE        Speed;          // 3
// BYTE        Step;           // 4
// BYTE        Duration;       // 5
// BYTE        Theme;          // 6         // 0x012E
// BYTE        Direct;         // 7

#define bStarColor  LED_Star2.Step      // 0x012C, color index, [0]bit0,1 - [1]bit2,3 - [2]bit4,5 - [3]bit6,7
#define bStarDir    LED_Star2.Direct    // 0x012F, light directoin(dark/light), [0]bit0,1 - [1]bit2,3 - [2]bit4,5 - [3]bit6,7

#define CMaxStarStep            255
#define CStar_Up_Slow_Step      19      // color up interval step, need 1,2,4,8,16,32
#define CStar_Up_Middle_Step    8       // color up interval step, need 1,2,4,8,16,32
#define CStar_Up_Fast_Step      16      // color up interval step, need 1,2,4,8,16,32

#define CStarSpeedSlow          2
#define CStarSpeedMedium        4
#define CStarSpeedFast          8

// =========================================================
// @subroutine - Init_StarLight_Pattern
// @function - Init_StarLight_Pattern
// @Upstream - Star_Init
// @input    -
// @return   -
// @note     - init the star light pattern
// =========================================================
void Init_StarLight_Pattern(void)
{
	BYTE    i, j;
	BYTE   *desPtr, *pSrc;

	if (IsCustomAdvance(LED_Star2))
	{
		desPtr = &LedZone[0].bRed;
		pSrc = &WmiLightZone[0].bRed;

		for (i = 0; i<4*3; i++)
		{
			*(desPtr+i) = *(pSrc+i);
		}
	}
	//    if( IsColorCustom(LED_Star2) )
	else if (IsColorCustom(LED_Star2))
	{
		// custom assign AS OGH custom and advance selected
		if (IsColorCustom1(LED_Star2)) { i = 1; }          // user has set one color
		else if (IsColorCustom2(LED_Star2)) { i = 2; }          // user set 2 colors
		else if (IsColorCustom3(LED_Star2)) { i = 3; }          // user set 3 colors
		else if (IsColorCustom4(LED_Star2)) { i = 4; }          // use  set 4 colors
		else { i = 1; }         // default one color set

		for (j=0; j<4; j++)
		{
			if (j<i)
			{
				LedZone[j].bRed = omem_custom[j][0];
				LedZone[j].bGreen = omem_custom[j][1];
				LedZone[j].bBlue = omem_custom[j][2];
			}
			else
			{
				LedZone[j].bRed = 0;
				LedZone[j].bGreen = 0;
				LedZone[j].bBlue = 0;
			}
		}
	}
	else    // theme assign
	{
		if (IsThemeVolcano(LED_Star2))
		{
			Led_Pntr = &Dojo_Color_code[0][0][0];    // Volcano 1st pattern
		}
		else if (IsThemeForest(LED_Star2))
		{
			Led_Pntr = &Dojo_Color_code[1][0][0];    // Jungle 1st pattern
		}
		else if (IsThemeOcean(LED_Star2))
		{
			Led_Pntr = &Dojo_Color_code[2][0][0];    // Ocean 1st pattern
		}
		else
		{
			Led_Pntr = &Dojo_Color_code[0][0][0];    // for default Volcano 1st pattern
		}

		desPtr = (BYTE*)&LedZone[0];                                // get Led_Zone pattern buffer address

		for (i=0; i<4*3; i++)
		{
			if (i < 3*3)
			{
				*desPtr++ = *Led_Pntr++;    // mov theme pattern to LedZone pattern buffer
			}
			else
			{
				*desPtr++ = 0;    //
			}
		}
	}
}

// =========================================================
// @subroutine - Setup_StarLight_Speed
// @function - Setup_StarLight_Speed
// @Upstream - Star_Init
// @input    -
// @return   -
// @note     - init the speed for OGH/AP set (only 0: slow, 1: middle, 2: quick)
// =========================================================
void Setup_StarLight_Speed(void)
{
	switch (LED_Star.Speed)
	{
	case OGH_Speed_Slow:        // 0: slow speed
		LED_Star.Speed = CStarSpeedSlow;
		bStarUpColorStep = CStar_Up_Slow_Step;
		break;

	case OGH_Speed_Medium:      // 1: middle speed
		LED_Star.Speed = CStarSpeedMedium;
		bStarUpColorStep = CStar_Up_Middle_Step;
		break;

	case OGH_Speed_Fast:        // 2: quick speed
		LED_Star.Speed = CStarSpeedFast;
		bStarUpColorStep = CStar_Up_Fast_Step;
		break;

	default:
		LED_Star.Speed = CStarSpeedMedium;    // other for middle speed
		bStarUpColorStep = CStar_Up_Middle_Step;
		break;
	}
}

// =========================================================
// @subroutine - GetStarLightPattern
// @function - GetStarLightPattern
// @Upstream - Star_Service
// @input    -
// @return   -
// @note     - to generation a new pattern for star display
// =========================================================
BYTE GetStarLightPattern()
{
	BYTE i;

	for (i=1; i<4; i++)
	{
		if (!LedZone[i].bRed && !LedZone[i].bGreen && !LedZone[i].bBlue)
		{
			break;
		}
	}

	return (rand() % i);
}

// =========================================================
// @subroutine - GetStarLightNewZone
// @function - GetStarLightNewZone
// @Upstream - Star_Service
// @input    -
// @return   -
// @note     - to generation a new zone for star display
// =========================================================
BYTE GetStarLightNewZone(void)
{
	BYTE bZone, bRetry = 0;

	do                                          // random to get star zone
	{
		bZone = rand() & 0x03;                  // only zone 1-4
		bRetry++;                               // retry increment by 1

		// if(bRetry > 20)                         // avoid dead lock, same zone over 20 times, to set next zone
		if (bRetry > 2)                        // avoid dead lock, same zone over 2 times, to set next zone
		{
			bZone = (LED_Star.Duration+1) % 4;  // onlly zone 1-4
		}
	}
	while (bZone == LED_Star.Duration || LED_Star_x[bZone].byte);         // check zone same or not

	LED_Star.Duration = bZone;                  // record current zone
	return bZone;                               // return new zone
}

// =========================================================
// @subroutine - GetStarLightTotalStep
// @function - GetStarLightTotalStep
// @Upstream - Star_Service
// @input    -
// @return   -
// @note     - get total max step, change by speed set
// =========================================================
BYTE GetStarLightTotalStep(void)
{
	if (LED_Star.Speed == 1 || LED_Star.Speed == 0)
	{
		LED_Star.Speed = 1;         // mini-speed is 1
		return  CMaxStarStep;                // return max step 127 or 255, from 0 - 127(or 255)
	}
	else
	{
		return (CMaxStarStep+1)/LED_Star.Speed; // return total step
	}
}

// =========================================================
// @subroutine - NeedProduceNewStarZone
// @function - NeedProduceNewStarZone
// @Upstream - Star_Service
// @input    -
// @return   -
// @note     - to check the new znoe need to produce or not
// =========================================================
BYTE NeedProduceNewStarZone(void)
{
	BYTE bZone;

	for (bZone=0; bZone<4; bZone++)
	{
		if (!LED_Star_x[bZone].byte) { return (LED_Star.Step == 0); }
	}

	return FALSE;
}

// =========================================================
// @subroutine - Star_Star
// @function - Star_Star
// @Upstream - Star_Service
// @input    -
// @return   -
// @note     - to process star behave
// =========================================================
void Star_Star(BYTE bZone, strStarVar *Star)
{
	LED_Star.Color.bRed = LED_Star.Color.bGreen = LED_Star.Color.bBlue = 0;

	if (Star->byte)                     // Starlight has been generated in zone x(x=1-4)
	{
		ITempB04 = (bStarColor >> (bZone*2)) & 0x03;        // get color index, [0]bit0,1 - [1]bit2,3 - [2]bit4,5 - [3]bit6,7
		ITempB03 = (bStarDir >> (bZone*2)) & 0x03;          // get light direction(dark/light) [0]bit0,1 - [1]bit2,3 - [2]bit4,5 - [3]bit6,7
		ITempB01 = Star->byte;                              // get every zone current step, bit(0~7) as 0~255
		LED_Star.Color.bRed = (LedZone[ITempB04].bRed * ITempB01) / 255;
		LED_Star.Color.bGreen = (LedZone[ITempB04].bGreen * ITempB01) / 255;
		LED_Star.Color.bBlue = (LedZone[ITempB04].bBlue * ITempB01) / 255;
		ITempB02 = LED_Star.Speed;                          // how many color scale for every step

		if (ITempB03 == 0)                                  // light up time
		{
			if (ITempB01 == 255)                            // arrive top light?
			{
				bStarDir = (bStarDir | (1 << (bZone*2)));    // save direction for current zone, direction will be change then entring dark
				Star->byte = 255;                           // for full light
			}
			else
			{
				if (Star->byte > (255-bStarUpColorStep))
				{
					Star->byte = 255;    // for full light
				}
				else
				{
					Star->byte += bStarUpColorStep;    // quick rise to full light by "bStarUpColorStep"
				}
			}
		}
		else                                                // light down time
		{
			if (ITempB01 <= ITempB02)                       // if next counter below or equal minimal-counter
			{
				Star->byte = 0;                             // clear zone variable, finish this zone alive
				bStarDir = bStarDir & (~(0x03 << (bZone*2)));
			}
			else
			{
				ITempB01 -= ITempB02;
				Star->byte = ITempB01;                      // update new counter
			}
		}
	}

	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][0]] = LED_Star.Color.bRed;   //R
	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][1]] = LED_Star.Color.bGreen; //G
	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][2]] = LED_Star.Color.bBlue;  //B
}

// =========================================================
// @subroutine - Star_Init
// @function - Star_Init
// @Upstream - Service_Led_Main_Func
// @input    -
// @return   -
// @note     - Initilize the starlight for begin
// =========================================================
void Star_Init(void)                    // 7
{
	Init_StarLight_Pattern();               // initialize the OGH pattern
	Setup_StarLight_Speed();                // setup by OGH/app
	LED_Star.Color.bRed = 0;
	LED_Star.Color.bGreen = 0;
	LED_Star.Color.bBlue = 0;
	LED_Star_x[0].byte = 0;
	LED_Star_x[1].byte = 0;
	LED_Star_x[2].byte = 0;
	LED_Star_x[3].byte = 0;
	LED_Star.Duration = 99;
	LED_Star.Step = 0;
	LED_Star.Direct = 0;        // 0: going up, 1: going down
	LED_Star.PattLen = 0;      //
	bStarColor = 0;
	bStarDir = 0;
	// Led_Max_Brightness = 0xFF;
	LED_Star.Direct = _Shift_To_Right;
	LED_Mode_Flag = _Def_Mode7_Star;
}

// =========================================================
// @subroutine - Star_Service
// @function - Star_Service
// @Upstream - Service_Led_Main_Func
// @input    -
// @return   -
// @note     - service the starlight
// =========================================================
void Star_Service(void)         // 10ms     //7
{
	if (Led_Main_TimeBase % 4)	        // about 4*10ms = 40ms.
	{
		return;
	}

	Led_Main_TimeBase = 0;
	ITempB05 = GetStarLightTotalStep();

	if (NeedProduceNewStarZone())               // at start step to generator a new star for zone
	{
		// LED_Star.PattLen = 70 + (rand() & 0x0f);    // random to get star alive time
		// if( LED_Star.Speed <= 4 )
		//     LED_Star.PattLen = ITempB05;    // alive time is set as max-step
		// else
		LED_Star.PattLen = ITempB05/2 + (rand() & 0x0f);    // time random to generate next star
		ITempB06 = GetStarLightPattern();           // random to get new color pattern
		ITempB04 = GetStarLightNewZone();           // random to get new zone star
		LED_Star_x[ITempB04].field.Count = bStarUpColorStep;    // star begin light
		ITempB04 *= 2;                              // trans to zone working bit
		bStarColor = (bStarColor & (~(0x03 << ITempB04))) | ITempB06 << ITempB04;   // save color for every zone
		LED_Star.Step = 1;
	}
	else
	{
		LED_Star.Step++;

		if (LED_Star.Step > LED_Star.PattLen)       // Check whether the time is up and regenerate new starlight
		{
			LED_Star.Step = 0;    // next leep need to generator new zone and pattern for rain
		}
	}

	Star_Star(0, &LED_Star_x[0]);                   // Processing zone 1 starlight
	Star_Star(1, &LED_Star_x[1]);                   // Processing zone 2 starlight
	Star_Star(2, &LED_Star_x[2]);                   // Processing zone 3 starlight
	Star_Star(3, &LED_Star_x[3]);                   // Processing zone 4 starlight
	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef LED_Star         // LED_Zoom                 // 0x0120~0x0127
#undef LED_Star2        // LED_Wave                 // 0x0128~0x012F
#undef bStarColor       // LED_Star2.Direct         // 0x012C, 
#undef bStarDir         // LED_Star2.Direct         // 0x012F, light directoin(dark/light), [0]bit0,1 - [1]bit2,3 - [2]bit4,5 - [3]bit6,7

#endif
