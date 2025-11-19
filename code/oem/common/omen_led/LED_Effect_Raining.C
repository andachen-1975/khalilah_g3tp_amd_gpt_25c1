#include "..\include.h"

#if (HP_OMEN_KB_BL_ANIMATION)


#define LED_Rain        LED_Zoom                // 0x0120~0x012F
// sLED_ZONE   Color;          // 0-2
// BYTE        Speed;          // 3
// BYTE        Step;           // 4
// BYTE        Duration;       // 5
// BYTE        PattLen;        // 6
// BYTE        Direct;         // 7
#define LED_Rain2       LED_Wave                // 0x0128~0x012F
// sLED_ZONE   Color;          // 0-2
// BYTE        Speed;          // 3
// BYTE        Step;           // 4
// BYTE        Duration;       // 5
// BYTE        Theme;          // 6         // 0x012E
// BYTE        Direct;         // 7

#define bRainColor  LED_Rain2.Direct   // 0x012F, color index, [0]bit0,1 - [1]bit2,3 - [2]bit4,5 - [3]bit6,7
#define LED_Rain_Zx LED_Star_x          // 0x0149 ~ 0x014C, share with star variable

#define CRainSpeedSlow          5       //11
#define CRainSpeedMedium        6       //13
#define CRainSpeedFast          7       //14

// =========================================================
// @subroutine - Init_RainDrop_Pattern
// @function - Init_RainDrop_Pattern
// @Upstream - Star_Init
// @input    -
// @return   -
// @note     - init the Rain Drop pattern
// =========================================================
void Init_RainDrop_Pattern(void)
{
	BYTE    i, j;
	BYTE   *desPtr, *pSrc;

	if (IsColorCustom(LED_Rain2))
	{
		// custom assign AS OGH custom and advance selected
		if (IsCustomAdvance(LED_Rain2))
		{
			desPtr = (BYTE*)&LedZone[0].bRed;
			pSrc = (BYTE*)&WmiLightZone[0].bRed;

			for (i = 0; i<4*3; i++)
			{
				*(desPtr+i) = *(pSrc+i);
			}
		}
		else
		{
			if (IsColorCustom1(LED_Rain2)) { i = 1; }          // user has set one color
			else if (IsColorCustom2(LED_Rain2)) { i = 2; }          // user set 2 colors
			else if (IsColorCustom3(LED_Rain2)) { i = 3; }          // user set 3 colors
			else if (IsColorCustom4(LED_Rain2)) { i = 4; }          // use  set 4 colors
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
	}
	else    // theme assign
	{
		if (IsThemeVolcano(LED_Rain2))
		{
			Led_Pntr = &omen_color_code[0][0][0];    // Volcano 1st pattern
		}
		else if (IsThemeForest(LED_Rain2))
		{
			Led_Pntr = &omen_color_code[1][0][0];    // Jungle 1st pattern
		}
		else if (IsThemeOcean(LED_Rain2))
		{
			Led_Pntr = &omen_color_code[2][0][0];    // Ocean 1st pattern
		}
		else
		{
			Led_Pntr = &omen_color_code[0][0][0];    // for default Volcano 1st pattern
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
// @subroutine - Setup_RainDrop_Speed
// @function - Setup_RainDrop_Speed
// @Upstream - Raining_Init
// @input    -
// @return   -
// @note     - init the speed for OGH/AP set (only 0: slow, 1: middle, 2: quick)
// =========================================================
void Setup_RainDrop_Speed(void)
{
	switch (LED_Rain.Speed)
	{
	case OGH_Speed_Slow:        // 0: slow speed
		LED_Rain.Speed = CRainSpeedSlow;        // 3;
		break;

	case OGH_Speed_Medium:      // 1: middle speed
		LED_Rain.Speed = CRainSpeedMedium;      // 4;
		break;

	case OGH_Speed_Fast:        // 2: quick speed
		LED_Rain.Speed = CRainSpeedFast;        // 5;
		break;

	default:
		LED_Rain.Speed = CRainSpeedMedium;      // 4;    // other for middle speed
	}
}

// =========================================================
// @subroutine - GetRainDropTotalStep
// @function - GetRainDropTotalStep
// @Upstream - Raining_Service
// @input    -
// @return   -
// @note     - get total max step, change by speed set
// =========================================================
BYTE GetRainDropTotalStep(void)
{
	if (LED_Rain.Speed == 1 || LED_Rain.Speed == 0)
	{
		LED_Rain.Speed = 1;         // mini-speed is 1
		return  127;                // return max step 127, from 0 - 127
	}
	else
	{
		return 128/LED_Rain.Speed; // return total step
	}
}

// =========================================================
// @subroutine - GetRainDropPattern
// @function - GetRainDropPattern
// @Upstream - Raining_Service
// @input    -
// @return   -
// @note     - to get new pattern by random
// =========================================================
BYTE GetRainDropPattern()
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
// @subroutine - GetRainDropNewZone
// @function - GetRainDropNewZone
// @Upstream - Raining_Service
// @input    -
// @return   -
// @note     - to get the raindrop new zone by random
// =========================================================
BYTE GetRainDropNewZone(void)
{
	BYTE bZone, bRetry = 0;

	do                                          // random to get star zone
	{
		bZone = rand() & 0x03;                  // only zone 1-4
		bRetry++;                               // retry increment by 1

		if (bRetry > 20)                        // avoid dead lock, same zone over 20 times, to set next zone
		{
			bZone = (LED_Rain.Duration+((rand()&0x01)+2)) % 4;  // onlly zone 1-4
		}
	}
	while ((bZone == LED_Rain.Duration) || LED_Rain_Zx[bZone].byte);         // check zone same or not, zone running?

	LED_Rain.Duration = bZone;                  // record current zone
	return bZone;                               // return new zone
}

// =========================================================
// @subroutine - Rain_process
// @function - Rain_process
// @Upstream - Raining_Service
// @input    -
// @return   -
// @note     - to process the raindrop effect
// =========================================================
void Rain_process(BYTE bZone, strStarVar *rain)
{
	LED_Rain.Color.bRed = LED_Rain.Color.bGreen = LED_Rain.Color.bBlue = 0;

	if (rain->byte)                             // RainDrop has been generated in zone x(x=1-4)
	{
		ITempB04 = (bRainColor >> (bZone*2)) & 0x03;        // get color index, [0]bit0,1 - [1]bit2,3 - [2]bit4,5 - [3]bit6,7
		ITempB06 = rain->field.Count;                       // get every zone current step, bit(0~6) as 0~127
		LED_Rain.Color.bRed = (LedZone[ITempB04].bRed * ITempB06) / 128;
		LED_Rain.Color.bGreen = (LedZone[ITempB04].bGreen * ITempB06) / 128;
		LED_Rain.Color.bBlue = (LedZone[ITempB04].bBlue * ITempB06) / 128;
		ITempB01 = rain->field.Count;                       // get rain running counter
		ITempB02 = LED_Rain.Speed;                          // how many color scale for every step

		if (rain->field.Dir == 0)                           // going up?
		{
			if (ITempB01 + ITempB02 >= 127)                 // if next counter over or equal max-counter
			{
				ITempB01 = 0x7F;                            // max-counter
				rain->field.Dir = 1;                        // direction will be changed to entry the dark
			}
			else
			{
				ITempB01 += ITempB02;                       // counter up
			}

			rain->field.Count = ITempB01;                       // update new counter
		}
		else                                                // going down
		{
			if (ITempB01 <= ITempB02)                       // if next counter below or equal minimal-counter
			{
				ITempB01 = 0;                               //
				rain->byte = 0;                             // clear zone variable, finish this zone alive
			}
			else
			{
				ITempB01 -= ITempB02;
				rain->field.Count = ITempB01;               // update new counter
			}
		}
	}

	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][0]] = LED_Rain.Color.bRed;   //R
	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][1]] = LED_Rain.Color.bGreen; //G
	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][2]] = LED_Rain.Color.bBlue;  //B
}

// =========================================================
// @subroutine - NeedProduceNewRainZone
// @function - NeedProduceNewRainZone
// @Upstream - Raining_Service
// @input    -
// @return   -
// @note     - to check the new znoe need to produce or not
// =========================================================
BYTE NeedProduceNewRainZone(void)
{
	BYTE bZone;

	if (LED_Rain.Speed <= CRainSpeedMedium)
		// if( LED_Rain.Speed <= CRainSpeedFast )
	{
		// single zone display
		for (bZone=0; bZone<4; bZone++)
		{
			if (LED_Rain_Zx[bZone].byte) { return FALSE; }
		}
	}
	else
	{
		// mutil zone display
		for (bZone=0; bZone<4; bZone++)
		{
			if (!LED_Rain_Zx[bZone].byte) { return (LED_Rain.Step == 0); }
		}

		return FALSE;
	}

	return (LED_Rain.Step == 0);                            // generator new zone by all step are stop.
}

// =========================================================
// @subroutine -Raining_Init
// @function - Raining_Init
// @Upstream - Service_Led_Main_Func
// @input    -
// @return   -
// @note     - speed control by OGH UI or tool
// =========================================================
void Raining_Init(void)     // 10ms               // 0x13 , 19
{
	Init_RainDrop_Pattern();               // initialize the OGH pattern
	Setup_RainDrop_Speed();                 // setup by OGH/App
	LED_Rain.Color.bRed = 0;
	LED_Rain.Color.bGreen = 0;
	LED_Rain.Color.bBlue = 0;
	LED_Rain_Zx[0].byte = 0;
	LED_Rain_Zx[1].byte = 0;
	LED_Rain_Zx[2].byte = 0;
	LED_Rain_Zx[3].byte = 0;
	LED_Rain.Duration = 99;
	LED_Rain.Step = 0;
	LED_Rain.Direct = 0;        // 0: going up, 1: going down
	LED_Rain.PattLen = 0;      //
	bRainColor = 0;
	// Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode_Raining;
}

// =========================================================
// @subroutine -Raining_Service
// @function - Raining_Service
// @Upstream - Service_Led_Main_Func
// @input    -
// @return   -
// @note     -
// =========================================================
void Raining_Service(void)     // 10ms        // 0x13 , 19
{
	if (Led_Main_TimeBase % 4)	        // about 4*10ms = 40ms.
	{
		return;
	}

	Led_Main_TimeBase = 0;
	ITempB05 = GetRainDropTotalStep();

	// if(LED_Rain.Step == 0)           // complete the rain step need to generator a new rain pattern for zone close
	if (NeedProduceNewRainZone())       // complete the rain step need to generator a new rain pattern for zone close
	{
		// LED_Rain.PattLen = 70 + (rand() & 0x0f);    // random to get star alive time
		// if( LED_Rain.Speed <= CRainSpeedMedium )
		if (LED_Rain.Speed <= CRainSpeedFast)
		{
			LED_Rain.PattLen = ITempB05;    // alive time is set as max-step
		}
		else
		{
			LED_Rain.PattLen = ITempB05/4 + (rand() & 0x0f);    // random to get star alive time
		}

		ITempB06 = GetRainDropPattern();            // random to get new color pattern
		ITempB04 = GetRainDropNewZone();            // random to get new zone
		LED_Rain_Zx[ITempB04].field.Count = 1;      // star begin the zone to light
		ITempB04 *= 2;                              // trans to zone working bit
		bRainColor = (bRainColor & (~(0x03 << ITempB04))) | ITempB06 << ITempB04;   // save color for every zone
		LED_Rain.Step = 1;
	}
	else
	{
		if (LED_Rain.Step)
		{
			LED_Rain.Step++;

			if (LED_Rain.Step > LED_Rain.PattLen)       // Check whether the time is up and regenerate new starlight
			{
				LED_Rain.Step = 0;    // next leep need to generator new zone and pattern for rain
			}
		}
	}

	Rain_process(0, &LED_Rain_Zx[0]);                   // Processing zoe 1 starlight
	Rain_process(1, &LED_Rain_Zx[1]);                   // Processing zoe 2 starlight
	Rain_process(2, &LED_Rain_Zx[2]);                   // Processing zoe 3 starlight
	Rain_process(3, &LED_Rain_Zx[3]);                   // Processing zoe 4 starlight
	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef LED_Rain                     // LED_Zoom                 // 0x0120~0x012F
#undef LED_Rain2                    // LED_Wave                // 0x0128~0x012F
#undef bRainColor                   // LED_Rain2.Direct   // 0x012F, color index, [0]bit0,1 - [1]bit2,3 - [2]bit4,5 - [3]bit6,7
#undef LED_Rain_Zx                  // LED_Star_x          // 0x0149 ~ 0x014C, share with star variable

#endif
