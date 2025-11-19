#include "..\include.h"

#if (HP_OMEN_KB_BL_ANIMATION)


// extern sLED_Wave        LED_Wave;            // 8,  0x0128 ~ 0x012F
// sLED_ZONE   Color;          // 0-2   // 0x0128 ~ 0x012A
// BYTE        Speed;          // 3     // 0x012B
// BYTE        Step;           // 4     // 0x012C
// BYTE        Duration;       // 5     // 0x012D
// BYTE        Theme;          // 6     // 0x012E
// BYTE        Direct;         // 7     // 0x012F

#define Wave_Debug_Type     LED_Light_Bar       // 0x0101, 0: Normal(3-4zone wave), 1: 2-1 wave, 2: 2-2 wave.
#define WavePattern         LedPattern      // 00180 ~ 0018E for temp LED buffer

#if 0
	#define _WAVE_Interval      1

	#define _WAVE_to_Right      1
	#define _WAVE_to_Left       2
	#define _WAVE_to_FadeOut    3
	#define _WAVE_to_FadeIn     4
	#define _WAVE_to_Up         5
	#define _WAVE_to_Down       6

	#define _WAVE_SPEED_SLOW    2
	#define _WAVE_SPEED_Mid     4
	#define _WAVE_SPEED_Fast    6

#endif
#define IsThemeStag(x)      ( ((x) == 5) || ((x) == 0) || ((x) == 1) )
#define Is3MajorTheme(x)    (IsThemeVolcano(x) || IsThemeForest(x) || IsThemeOcean(x))  // Volcano, Jungle, Ocean
#define _WaveStage(x)       (x)

#define Theme_1st_Color_Stage       5           // as Wave_Volcano[5] patten({0xFA, 0xD0, 0x0F}) stage 5
#define Theme_2nd_Color_Stage       0           // as Wave_Volcano[0] patten({0xFA, 0x80, 0x0F}) stage 0
#define Theme_3rd_Color_Stage       1           // as Wave_Volcano[1] patten({0xFA, 0x20, 0x0F}) stage 1

#define CWave_Max_Stage             6       // normal wave maximal stages
#define CWave_Max_3Zone_Stage       8       // normal wave maximal stages
#define CWave_Max_Specical_Stage    12      // for wave 2 zone animation show

const BYTE  Wave_4Zone_Pattern[6][3]=
{
	// R,  G,  B
	{255,000,000},      // stage 0
	{128,127,000},      // stage 1
	{000,255,000},      // stage 2
	{000,128,127},      // stage 3
	{000,000,255},      // stage 4
	{127,000,128},      // stage 5
};

const BYTE  Wave_Volcano[][3]=
{
	//R,    G,    B
	{0xFA, 0x80, 0x0F},      // stage 0
	{0xFA, 0x20, 0x0F},      // stage 1
	{0x00, 0x00, 0x00},      // stage 2
	{0x00, 0x00, 0x00},      // stage 3
	{0x00, 0x00, 0x00},      // stage 4
	{0xFA, 0xD0, 0x0F},      // stage 5
};

const BYTE  Wave_Volcano2[][3]=
{
	//R,    G,    B
	{0xFA, 0xD0, 0x0F},      // stage 0
	{0xFA, 0x20, 0x0F},      // stage 1
	{0x00, 0x00, 0x00},      // stage 2
	{0x00, 0x00, 0x00},      // stage 3
	{0x00, 0x00, 0x00},      // stage 4
};

const BYTE  Wave_Volcano3[][3]=
{
	//R,    G,    B
	{0xFA, 0xD0, 0x0F},      // stage 0
	{0xFA, 0x80, 0x0F},      // stage 1
	{0xFA, 0x20, 0x0F},      // stage 2
	{0x00, 0x00, 0x00},      // stage 3
};

const BYTE  Wave_Forest[][3]=
{
	//R,    G,    B
	{0x80, 0xFA, 0x0F},      // stage 0
	{0x20, 0xFA, 0x0F},      // stage 1
	{0x00, 0x00, 0x00},      // stage 2
	{0x00, 0x00, 0x00},      // stage 3
	{0x00, 0x00, 0x00},      // stage 4
	{0xD0, 0xFA, 0x0F},      // stage 5
};

const BYTE  Wave_Forest2[][3]=
{
	//R,    G,    B
	{0xD0, 0xFA, 0x0F},      // stage 0
	{0x20, 0xFA, 0x0F},      // stage 1
	{0x00, 0x00, 0x00},      // stage 2
	{0x00, 0x00, 0x00},      // stage 3
	{0x00, 0x00, 0x00},      // stage 4
};

const BYTE  Wave_Forest3[][3]=
{
	//R,    G,    B
	{0xD0, 0xFA, 0x0F},      // stage 0
	{0x80, 0xFA, 0x0F},      // stage 1
	{0x20, 0xFA, 0x0F},      // stage 2
	{0x00, 0x00, 0x00},      // stage 3
};

const BYTE  Wave_Ocean[][3]=
{
	//R,    G,    B
	{0x80, 0x0F, 0xFA},      // stage 0
	{0x20, 0x0F, 0xFA},      // stage 1
	{0x00, 0x00, 0x00},      // stage 2
	{0x00, 0x00, 0x00},      // stage 3
	{0x00, 0x00, 0x00},      // stage 4
	{0xD0, 0x0F, 0xFA},      // stage 5
};

const BYTE  Wave_Ocean2[][3]=
{
	//R,    G,    B
	{0xD0, 0x0F, 0xFA},      // stage 0
	{0x20, 0x0F, 0xFA},      // stage 1
	{0x00, 0x00, 0x00},      // stage 2
	{0x00, 0x00, 0x00},      // stage 3
	{0x00, 0x00, 0x00},      // stage 4
};

const BYTE  Wave_Ocean3[][3]=
{
	//R,    G,    B
	{0xD0, 0x0F, 0xFA},      // stage 0
	{0x80, 0x0F, 0xFA},      // stage 1
	{0x20, 0x0F, 0xFA},      // stage 2
	{0x00, 0x00, 0x00},      // stage 3
};

// const BYTE code Wave_Custom[4][3] =
// {	//R,    G,    B
//     {0x0F, 0xD3, 0xFA},      // custome 1
//     {0xFA, 0xAC, 0x0F},      // custome 2
//     {0x71, 0x0F, 0xFA},      // custome 3
//     {0x0F, 0xFA, 0x84},      // custome 4
// };

const BYTE  Wave_Incre_Decre[6][3] =
{
	{ -_WAVE_Interval, +_WAVE_Interval,             000},
	{ -_WAVE_Interval, +_WAVE_Interval,             000},
	{             000, -_WAVE_Interval, +_WAVE_Interval},
	{             000, -_WAVE_Interval, +_WAVE_Interval},
	{ +_WAVE_Interval,             000, -_WAVE_Interval},
	{ +_WAVE_Interval,             000, -_WAVE_Interval},
};

const BYTE  Wave_Reverse_Incre_Decre[6][3] =
{
	{ -_WAVE_Interval,             000, +_WAVE_Interval},
	{ +_WAVE_Interval, -_WAVE_Interval,             000},
	{ +_WAVE_Interval, -_WAVE_Interval,             000},
	{             000, +_WAVE_Interval, -_WAVE_Interval},
	{             000, +_WAVE_Interval, -_WAVE_Interval},
	{ -_WAVE_Interval,             000, +_WAVE_Interval},
};

// =========================================================
// @subroutine - Setup_Wave_Speed
// @function - Setup_Wave_Speed
// @Upstream - Wave_3_Init
// @input    -
// @return   -
// @note     - init the speed for OGH/AP set (only 0: slow, 1: middle, 2: quick)
// =========================================================
void Setup_Wave_Speed(void)
{
	switch (LED_Wave.Speed)
	{
	case OGH_Speed_Slow:        // 0: slow speed
		LED_Wave.Speed = _WAVE_SPEED_SLOW;      // 2
		break;

	case OGH_Speed_Medium:      // 1: middle speed
		if (Is3MajorTheme(LED_Wave) && Wave_Debug_Type == 0)    // 2: Volcano 3: Forest 4: Ocean, and Wave_Debug_Type 0:3zone mode 1: 1 and 1/2 zone, 2: 2zone
		{
			LED_Wave.Speed = 3;    // 3
		}
		else if (IsColorCustom(LED_Wave))
		{
			LED_Wave.Speed = 3;    // 3
		}
		else
		{
			LED_Wave.Speed = _WAVE_SPEED_Mid;    // 4
		}

		break;

	case OGH_Speed_Fast:        // 2: quick speed
		LED_Wave.Speed = _WAVE_SPEED_Fast;      // 6
		break;

	default:
		LED_Wave.Speed = _WAVE_SPEED_Mid;      // 4
		break;
	}
}

// =========================================================
// @subroutine - GetWaveLedStag
// @function - GetWaveLedStag
// @Upstream - WaveDirectionChangeInit
// @input    -
// @return   -
// @note     -
// =========================================================
BYTE GetWaveLedStag(BYTE bZone)
{
	switch (LED_Wave.Direct)
	{
	case _WAVE_to_Right:
		if (Is3MajorTheme(LED_Wave))
			if (Wave_Debug_Type)
			{
				ITempB03 = (LED_Wave.Duration + CWave_Max_Specical_Stage - bZone*2) % CWave_Max_Specical_Stage;    // only 0 ~ 9
			}
			else
			{
				ITempB03 = (LED_Wave.Duration + CWave_Max_3Zone_Stage - bZone) % CWave_Max_3Zone_Stage;    // only 0 ~ 7
			}
		else
		{
			ITempB03 = (LED_Wave.Duration + CWave_Max_Stage - bZone) % CWave_Max_Stage;    // only 0 ~ 5
		}

		break;

	case _WAVE_to_Left:
		if (Is3MajorTheme(LED_Wave))
		{
			if (Wave_Debug_Type)
			{
				ITempB03 = (LED_Wave.Duration + CWave_Max_Specical_Stage + bZone*2) % CWave_Max_Specical_Stage;    // only 0 ~ 11
			}
			else
			{
				ITempB03 = (LED_Wave.Duration + CWave_Max_3Zone_Stage + bZone) % CWave_Max_3Zone_Stage;    // only 0 ~ 5
			}
		}
		else
		{
			ITempB03 = (LED_Wave.Duration + CWave_Max_Stage + bZone) % CWave_Max_Stage;    // only 0 ~ 5
		}

		break;

	case _WAVE_to_FadeOut:
		if (bZone<2)
		{
			ITempB03 = (LED_Wave.Duration + CWave_Max_Stage + bZone) % CWave_Max_Stage;    // only 0 ~ 5
		}
		else
		{
			ITempB03 = (LED_Wave.Duration + CWave_Max_Stage-bZone+3) % CWave_Max_Stage;    // only 0 ~ 5
		}

		break;

	case _WAVE_to_FadeIn:
		if (bZone<2)
		{
			ITempB03 = (LED_Wave.Duration + CWave_Max_Stage - bZone) % CWave_Max_Stage;    // only 0 ~ 5
		}
		else
		{
			ITempB03 = (LED_Wave.Duration +CWave_Max_Stage +bZone-3) % CWave_Max_Stage;    // only 0 ~ 5
		}

		break;

	case _WAVE_to_Up:
		ITempB03 = LED_Wave.Duration % CWave_Max_Stage;
		break;

	case _WAVE_to_Down:
		ITempB03 = (5 - LED_Wave.Duration) % CWave_Max_Stage;
		break;

	default:
		ITempB03 = 0;
		break;
	}

	return ITempB03;
}       // GetWaveLedStag

// =========================================================
// @subroutine - GetWavePattern
// @function - GetWavePattern
// @Upstream - WaveDirectionChangeInit
// @input    -
// @return   -
// @note     -
// =========================================================
const BYTE *GetWavePattern(void)
{
	BYTE i;
	BYTE   *desPtr, *pSrc;

	if (IsThemeVolcano(LED_Wave)) { return  &Wave_Volcano3[0][0]; }

	if (IsThemeForest(LED_Wave)) { return  &Wave_Forest3[0][0]; }

	if (IsThemeOcean(LED_Wave)) { return  &Wave_Ocean3[0][0]; }

	if (IsColorCustom(LED_Wave))
	{
		// get custom pattern
		if (IsCustomAdvance(LED_Wave))
		{
			desPtr = &LedZone[0].bRed;
			pSrc = &WmiLightZone[0].bRed;

			for (i = 0; i<4*3; i++)
			{
				*(desPtr+i) = *(pSrc+i);
			}
		}
		else
		{
			for (i=0; i<4; i++)
			{
				if ((LED_Wave.Theme - Color_Custom1) >= i)      // Depends on how many custom colors are selected
				{
					// selected custom color
					LedZone[i].bRed = omem_custom[i][0];        // get red pattern
					LedZone[i].bGreen = omem_custom[i][1];      // get green pattern
					LedZone[i].bBlue = omem_custom[i][2];       // get blue pattern
				}
				else
				{
					// non-select custom color
					LedZone[i].bRed = 0;                        // clear red value
					LedZone[i].bGreen = 0;                      // clear green value
					LedZone[i].bBlue = 0;                       // clear blue value
				}
			}
		}

#if custom_source
		LED_Wave.Color.bRed = LedZone[0].bRed;              // will be displayed red value
		LED_Wave.Color.bGreen = LedZone[0].bGreen;          // will be displayed Green value
		LED_Wave.Color.bBlue = LedZone[0].bBlue;            // will be displayed Blue value
		return &LedZone[0];                     // for XRAM address
#endif
	}

	return &Wave_4Zone_Pattern[0][0];
}

// =========================================================
// @subroutine - WaveDirectionChangeInit
// @function - WaveDirectionChangeInit
// @Upstream - Wave_3_Init
// @input    -
// @return   -
// @note     -
// =========================================================
void WaveDirectionChangeInit(void)
{
	BYTE bb;

	switch (LED_Wave.Direct)
	{
	case _WAVE_to_Right:    // 5->0->1->2->3->4
		if (IsColorCustom(LED_Wave)) { LED_Wave.Duration = 0; }  // Custom, zone1 start at 1st pattern, from 0-4
		else if (Is3MajorTheme(LED_Wave))
		{
			if (Wave_Debug_Type !=0)    // for 2zone
			{
				LED_Wave.Duration = 0;    // Volcano, zone1 start at 1th pattern, if not theme stary
			}
			else
			{
				LED_Wave.Duration = 0;    // Volcano, zone1 start at 6th pattern, if not theme stary
			}

			// LED_Wave.Duration = 5;  // Volcano, zone1 start at 6th pattern, if not theme stary
		}
		else { LED_Wave.Duration = 5; } //0;  // Stary, zone1 start at 6th pattern

		break;

	case _WAVE_to_Left:     // 2->1->0->5->4->3
		if (IsColorCustom(LED_Wave)) { LED_Wave.Duration = 3; }  // Custom, zone1 start at 4th pattern, from 0-4
		else if (Is3MajorTheme(LED_Wave))
		{
			if (Wave_Debug_Type !=0)    // for 2 zone
			{
				LED_Wave.Duration = 6;    // Volcano, zone1 start at 6th pattern, if not theme stary
			}
			else
			{
				LED_Wave.Duration = 2;    // Volcano, Jungle, Oscean zone1 start at 2nd pattern, if not theme stary
			}
		}
		else { LED_Wave.Duration = 0; } // Stary, zone1 start at 3rd pattern

		break;

	case _WAVE_to_FadeOut:
		if (IsColorCustom(LED_Wave)) { LED_Wave.Duration = 5; }  // zone1 start at 3rd pattern, only 0,1,2
		else { LED_Wave.Duration = 5; } // zone1 start at 6th pattern

		break;

	case _WAVE_to_FadeIn:
		if (IsColorCustom(LED_Wave)) { LED_Wave.Duration = 0; }  // zone1 start at 1st pattern, only 0,1,2
		else { LED_Wave.Duration = 0; } // zone1 start at 1st pattern

		break;

	case _WAVE_to_Up:
		LED_Wave.Duration =  0;                 // zone1 start at 0 pattern
		break;

	case _WAVE_to_Down:
		LED_Wave.Duration =  5;                 // zone1 start at 6th pattern
		break;

	default:
		LED_Wave.Direct = _WAVE_to_Right;
		LED_Wave.Duration =  3;                 // zone1 start at 4th pattern
		break;
	}

	Led_Pntr = GetWavePattern();

	for (bb=0; bb<_ALL_LEDs; bb++)						//PWM0 ~ PWM14
	{
		ITempB04 = GetWaveLedStag(bb);

		if (IsColorCustom(LED_Wave))
		{
			// initial time to clear all RGB
			ITempB01 = ITempB02 = ITempB03 = 0;             // RGB will be clear
		}
		else
		{
			ITempB01 = *(Led_Pntr+ITempB04*3+0);            //R
			ITempB02 = *(Led_Pntr+ITempB04*3+1);            //G
			ITempB03 = *(Led_Pntr+ITempB04*3+2);            //B
		}

		WavePattern[bb].bRed = ITempB01;                    //R
		WavePattern[bb].bGreen = ITempB02;                  //G
		WavePattern[bb].bBlue = ITempB03;                   //B
		SMB_LedD_WrDATA[LED_Array_Table[bb+LedIcType][0]] = ITempB01; //R
		SMB_LedD_WrDATA[LED_Array_Table[bb+LedIcType][1]] = ITempB02; //G
		SMB_LedD_WrDATA[LED_Array_Table[bb+LedIcType][2]] = ITempB03; //B
	}
}

// =========================================================
// @subroutine - GetWaveTotalStep
// @function - GetWaveTotalStep
// @Upstream -
// @input    -
// @return   -
// @note     -
// =========================================================
BYTE GetWaveTotalStep(void)
{
	BYTE bTotal;

	if (Is3MajorTheme(LED_Wave))  // 2: Volcano 3: Forest 4: Ocean
	{
		switch (LED_Wave.Speed)
		{
		case _WAVE_SPEED_SLOW:      // slow speed
			if (Wave_Debug_Type)
			{
				bTotal = 0x88;    //
			}
			else
			{
				bTotal = 0xCC;    //
			}

			break;

		case _WAVE_SPEED_Mid:       // middle speed
			if (Wave_Debug_Type)
			{
				bTotal = 0xB6;    //
			}
			else
			{
				bTotal = 0xCC;    //
			}

			break;

		case _WAVE_SPEED_Fast:      // quick speed
			if (Wave_Debug_Type)
			{
				bTotal = 0x84;    //
			}
			else
			{
				bTotal = 0xCC;    //
			}

			break;

		default:
			if (Wave_Debug_Type)
			{
				bTotal = 0x88;    //
			}
			else
			{
				bTotal = 0xCC;    //
			}

			break;
		}

		QUANTA_LEDBUG0 = bTotal/(_WAVE_Interval*LED_Wave.Speed);
		QUANTA_LEDBUG3 ++;
		// return (0xD0-0x80)/(_WAVE_Interval*LED_Wave.Speed);     // total step
		return bTotal/(_WAVE_Interval*LED_Wave.Speed);     // total step
		// return (128)/(_WAVE_Interval*LED_Wave.Speed);     // total step
	}
	else if (IsColorCustom(LED_Wave))
	{
		QUANTA_LEDBUG4 ++;

		if ((_WAVE_Interval*LED_Wave.Speed) != 1)
		{
			return (256/(_WAVE_Interval*LED_Wave.Speed));    //
		}
		else
		{
			return 255;    //
		}
	}
	else// if( IsThemeStarry(LED_Wave) )                                // 5: starry
	{
		QUANTA_LEDBUG5 ++;
		QUANTA_LEDBUG0 = (128/(_WAVE_Interval*LED_Wave.Speed));
		return (128/(_WAVE_Interval*LED_Wave.Speed));           //
	}
}

// =========================================================
// @subroutine - AdjustmentWaveStepColor
// @function - AdjustmentColor
// @Upstream -
// @input    -
// @return   -
// @note     - theme of wave to get next step color
// =========================================================
BYTE AdjustmentWaveStepColor(BYTE bCurColor, BYTE bTagetColor)
{
	BYTE bColor;

	if (bCurColor <= bTagetColor)       // current color value <= next color value
	{
		bColor = (bTagetColor - bCurColor) * LED_Wave.Step / ITempB05;
		return bCurColor + bColor;
	}
	else                                // current color value > next color value
	{
		bColor = (bCurColor - bTagetColor) * LED_Wave.Step / ITempB05;
		return bCurColor - bColor;
	}
}

BYTE TransWaveColor(BYTE bOrgColor, BYTE bCurColor, BYTE bMaxStep)
{
	ITempB06 = bOrgColor / bMaxStep;        // one step color value

	if (ITempB06 == 0) { ITempB06 = 1; }

	if (bCurColor > ITempB06)
	{
		return (bCurColor - ITempB06);
	}
	else
	{
		return 0;
	}
}

// ==================================================================
// @subroutine - DealWaveTheme
// @function - DealWaveTheme
// @Upstream - Wave_3_Service
// @input    - ITempB05 for total steps, ITempB04 for pattern stage
// @return   - R: ITempB01, G: ITempB02, B: ITempB03
// @note     - theme state 1(_WaveStage(0)) = pattern state [5], theme state 2_WaveStage(1) = pattern state[0]
//             theme state 3(_WaveStage(2)) = pattern state [1], theme state 4-10 = RGB(0,0,0)
// ==================================================================
void DealWaveTheme(BYTE bZone)          // for volcano/jungle/ocean
{
	Led_Pntr = GetWavePattern();

	switch (ITempB04)
	{
	case _WaveStage(0):                     // at pattern stage 0, Make colors brighter step by step
		ITempB01 = AdjustmentWaveStepColor(0, *(Led_Pntr+_WaveStage(0)*3+_R));    // let red color 1 to light
		ITempB02 = AdjustmentWaveStepColor(0, *(Led_Pntr+_WaveStage(0)*3+_G));    // let green color 1 to light
		ITempB03 = AdjustmentWaveStepColor(0, *(Led_Pntr+_WaveStage(0)*3+_B));    // let blue color 1 to light
		break;

	case _WaveStage(1):                     // at pattern stage 1
		ITempB01 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(0)*3+_R), *(Led_Pntr+_WaveStage(1)*3+_R));    // let red color 1 to light
		ITempB02 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(0)*3+_G), *(Led_Pntr+_WaveStage(1)*3+_G));    // let green color 1 to light
		ITempB03 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(0)*3+_B), *(Led_Pntr+_WaveStage(1)*3+_B));    // let blue color 1 to light
		break;

	case _WaveStage(2):                     // at pattern stage 2
		ITempB01 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(1)*3+_R), *(Led_Pntr+_WaveStage(2)*3+_R));    // let red color 1 to light
		ITempB02 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(1)*3+_G), *(Led_Pntr+_WaveStage(2)*3+_G));    // let green color 1 to light
		ITempB03 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(1)*3+_B), *(Led_Pntr+_WaveStage(2)*3+_B));    // let blue color 1 to light
		break;

	case _WaveStage(3):                     // at pattern stage 3
		ITempB01 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(2)*3+_R), 0);    // let red color 1 to light
		ITempB02 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(2)*3+_G), 0);    // let green color 1 to light
		ITempB03 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(2)*3+_B), 0);    // let blue color 1 to light
		break;

	default:                                // over pattern stage to set color black.
		ITempB01 = 0;                   //R
		ITempB02 = 0;                   //G
		ITempB03 = 0;                   //B
		break;
	}

	WavePattern[bZone].bRed = ITempB01;                    //R
	WavePattern[bZone].bGreen = ITempB02;                  //G
	WavePattern[bZone].bBlue = ITempB03;                   //B
}

// ==================================================================
// @subroutine - DealWaveTheme2
// @function - DealWaveTheme
// @Upstream - Wave_3_Service
// @input    - ITempB05 for total steps, ITempB04 for pattern stage
// @return   - R: ITempB01, G: ITempB02, B: ITempB03
// @note     - theme state 1(_WaveStage(0)) = pattern state [5], theme state 2_WaveStage(1) = pattern state[0]
//             theme state 3(_WaveStage(2)) = pattern state [1], theme state 4-10 = RGB(0,0,0)
// ==================================================================
void DealWaveTheme2(BYTE bZone)
{
	Led_Pntr = GetWavePattern();

	switch (ITempB04)
	{
	case _WaveStage(0):                     // at pattern stage 0, Make colors brighter step by step
		ITempB01 = AdjustmentWaveStepColor(0, *(Led_Pntr+_WaveStage(0)*3+_R));    // let red color 1 to light
		ITempB02 = AdjustmentWaveStepColor(0, *(Led_Pntr+_WaveStage(0)*3+_G));    // let green color 1 to light
		ITempB03 = AdjustmentWaveStepColor(0, *(Led_Pntr+_WaveStage(0)*3+_B));    // let blue color 1 to light
		break;

	case _WaveStage(1):                     // at pattern stage 1
		ITempB01 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(0)*3+_R), *(Led_Pntr+_WaveStage(2)*3+_R));    // let red color 1 to light
		ITempB02 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(0)*3+_G), *(Led_Pntr+_WaveStage(2)*3+_G));    // let green color 1 to light
		ITempB03 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(0)*3+_B), *(Led_Pntr+_WaveStage(2)*3+_B));    // let blue color 1 to light
		break;

	case _WaveStage(2):                     // at pattern stage 3
		ITempB01 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(2)*3+_R), 0);    // let red color 1 to light
		ITempB02 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(2)*3+_G), 0);    // let green color 1 to light
		ITempB03 = AdjustmentWaveStepColor(*(Led_Pntr+_WaveStage(2)*3+_B), 0);    // let blue color 1 to light
		break;

	default:                                // over pattern stage to set color black.
		ITempB01 = 0;                   //R
		ITempB02 = 0;                   //G
		ITempB03 = 0;                   //B
		break;
	}

	WavePattern[bZone].bRed = ITempB01;                    //R
	WavePattern[bZone].bGreen = ITempB02;                  //G
	WavePattern[bZone].bBlue = ITempB03;                   //B
}

const BYTE  Wave_SlowCorrection_table[] = { 4, 12, 20, 28, 36, 44, 52, 60 };
const BYTE  Wave_MidCorrection_table[] = { 8, 16 };
const BYTE  Wave_FastCorrection_table[] = { 8 };

BYTE WaveStopOnce(BYTE bZone)
{
	ITempB05 = 1;                                       // normal step value

	if (LED_Wave.Speed == _WAVE_SPEED_SLOW)
	{
#if 0

		if (bZone == 0)
		{
			if (Fg_WaitOne)
			{
				for (ITempB06 = 0; ITempB06 < sizeof(Wave_SlowCorrection_table); ITempB06++)
				{
					if (LED_Wave.Step == Wave_SlowCorrection_table[ITempB06])
					{
						Fg_WaitOne = 0;
						LED_Wave.Step++;                // extra add one step
						ITempB05 = 2;                   // increase step value x 2
						return FALSE;                   // return don't change to next frame
					}
				}

				if ((LED_Wave.Step == 32 &&  LED_Wave.Duration < 3)  ||
						(LED_Wave.Step == 32 &&  LED_Wave.Duration == 3))
				{
					Fg_WaitOne = 0;
					LED_Wave.Step++;                    // extra add one step
					ITempB05 = 2;                       // increase step value x 2
					return FALSE;                       // return don't change to next frame
				}
			}
		}
		else if (!Fg_WaitOne)
		{
			ITempB05 = 2;                               // increase step value x 2
			return FALSE;
		}

#else
		LED_Wave.Step++;                    // extra add one step
		ITempB05 = 2;                               // increase step value x 2
		return FALSE;
#endif
	}
	else if (LED_Wave.Speed == _WAVE_SPEED_Mid)
	{
#if 0

		if (bZone == 0)
		{
			if (Fg_WaitOne)
			{
				for (ITempB06 = 0; ITempB06 < sizeof(Wave_MidCorrection_table); ITempB06++)
				{
					if (LED_Wave.Step == Wave_MidCorrection_table[ITempB06])
					{
						Fg_WaitOne = 0;
						LED_Wave.Step--;                // keep current step once
						return TRUE;                    // return don't change to next frame
					}
				}

				if (LED_Wave.Step == 24)                //
				{
					if (LED_Wave.Duration < 5)
					{
						Fg_WaitOne = 0;
						LED_Wave.Step--;                    // keep current step once
						return TRUE;                        // return don't change to next frame
					}
					else if (LED_Wave.Duration == 5 && (bLoopCnt % 8 != 0))      // do 7/8
					{
						Fg_WaitOne = 0;
						LED_Wave.Step--;                    // keep current step once
						return TRUE;                        // return don't change to next frame
					}
				}
			}
		}
		else if (!Fg_WaitOne)
		{
			return TRUE;
		}

#else
		LED_Wave.Step--;                // keep current step once
		return TRUE;                    // return don't change to next frame
#endif
	}
	else if (LED_Wave.Speed == _WAVE_SPEED_Fast)
	{
#if 0

		if (bZone == 0)
		{
			if (Fg_WaitOne)
			{
				for (ITempB06 = 0; ITempB06 < sizeof(Wave_FastCorrection_table); ITempB06++)
				{
					if (LED_Wave.Step == Wave_FastCorrection_table[ITempB06])
					{
						Fg_WaitOne = 0;
						LED_Wave.Step++;                // extra add one step
						ITempB05 = 2;                   // increase step value x 2
						return FALSE;                   // return don't change to next frame
					}
				}

				if ((bLoopCnt % 2 == 0) && LED_Wave.Step == 16 &&  LED_Wave.Duration == 3)
					if (LED_Wave.Step == 16)
					{
						if (LED_Wave.Duration == 3 && (bLoopCnt % 2 == 0))
						{
							Fg_WaitOne = 0;
							LED_Wave.Step++;                    // extra add one step
							ITempB05 = 2;                       // increase step value x 2
							return FALSE;                       // return don't change to next frame
						}
					}

				if (LED_Wave.Duration < 3 && (bLoopCnt >= 19))   // every 10loop to increase 3 step( 1oop have 6 duration)
				{
					Fg_WaitOne = 0;
					bLoopCnt = 0;
					LED_Wave.Step++;                    // extra add one step
					ITempB05 = 2;                       // increase step value x 2
					return FALSE;                       // return don't change to next frame
				}
			}
		}
		else if (!Fg_WaitOne)
		{
			ITempB05 = 2;                               // increase step value x 2
			return FALSE;
		}

#endif
		LED_Wave.Step++;                // extra add one step
		ITempB05 = 2;                   // increase step value x 2
		return FALSE;                   // return don't change to next frame
	}

	//Fg_WaitOne = 1;
	return FALSE;
}

// ==================================================================
// @subroutine - DealWaveStarry
// @function - DealWaveStarry
// @Upstream - Wave_3_Service
// @input    - ITempB04 for pattern stage
// @return   - R: ITempB01, G: ITempB02, B: ITempB03
// @note     -
// if( B=0, R>B ) {if(R>Inter) R=R-Inter; else R=0;    G=G+Inter; }
// else if( R=0, G>R ) {G=G-Inter; B=B+Inter; }
// else if( G=0, B>G ) {B=B-Inter; R=R+Inter; }
// perkey start pattern L2R, 0x61 0x00 0x9C, 0x00 0x3C 0xC1, 0x00 0xFC 0x01, 0xFE 0x00 0x00
// R2L:                      0xFE 0x00 0x00, 0x5C 0xA1 0x00, 0x00 0x9C 0x61, 0x61 0x00 0x9C
// ==================================================================
void DealWaveStarry(BYTE bZone)
{
	if (LED_Wave.Step == 0)
	{
		ITempB01 = Wave_4Zone_Pattern[ITempB04][0]; //R
		ITempB02 = Wave_4Zone_Pattern[ITempB04][1]; //G
		ITempB03 = Wave_4Zone_Pattern[ITempB04][2]; //B
	}
	else
	{
		ITempB01 = WavePattern[bZone].bRed;
		ITempB02 = WavePattern[bZone].bGreen;
		ITempB03 = WavePattern[bZone].bBlue;

		if (!WaveStopOnce(bZone))
		{
			if (LED_Wave.Direct == _WAVE_to_Down)
			{
				ITempB01 += Wave_Reverse_Incre_Decre[ITempB04][0]*LED_Wave.Speed*ITempB05; //R
				ITempB02 += Wave_Reverse_Incre_Decre[ITempB04][1]*LED_Wave.Speed*ITempB05; //G
				ITempB03 += Wave_Reverse_Incre_Decre[ITempB04][2]*LED_Wave.Speed*ITempB05; //B
			}
			else
			{
				ITempB01 += Wave_Incre_Decre[ITempB04][0]*LED_Wave.Speed*ITempB05; //R
				ITempB02 += Wave_Incre_Decre[ITempB04][1]*LED_Wave.Speed*ITempB05; //G
				ITempB03 += Wave_Incre_Decre[ITempB04][2]*LED_Wave.Speed*ITempB05; //B
			}
		}
	}

	WavePattern[bZone].bRed = ITempB01;                    //R
	WavePattern[bZone].bGreen = ITempB02;                  //G
	WavePattern[bZone].bBlue = ITempB03;                   //B
}

// ==================================================================
// @subroutine - GetCustomPattern
// @function - GetCustomPattern
// @Upstream - Wave_3_Service
// @input    -
// @return   - LED_Wave.Color[]
// @note     -
// ==================================================================
void GetCustomPattern(void)
{
	BYTE bb;

	if (IsColorCustom(LED_Wave))
	{
		for (bb=0; bb<4; bb++)
		{
			CustomPtnIdx++;
			CustomPtnIdx %= 4;      // only custom 1~4

			if (LedZone[CustomPtnIdx].bRed !=0 ||
					LedZone[CustomPtnIdx].bGreen !=0 ||
					LedZone[CustomPtnIdx].bBlue !=0)
			{
				break;                          // custom pattern set, break loop
			}
		}

		LED_Wave.Color.bRed = LedZone[CustomPtnIdx].bRed;       // will be displayed red value
		LED_Wave.Color.bGreen = LedZone[CustomPtnIdx].bGreen;   // will be displayed Green value
		LED_Wave.Color.bBlue = LedZone[CustomPtnIdx].bBlue; // will be displayed Blue value
	}
}

void HookCustomDruation(void)
{
	if (IsColorCustom(LED_Wave))
	{
		switch (LED_Wave.Direct)
		{
		case _WAVE_to_Right:
			if (LED_Wave.Duration >= 5)
			{
				GetCustomPattern();                     // get new custom RGB pattern
				LED_Wave.Duration = 0;                  // bypass dutrion 5
			}

			break;

		case _WAVE_to_Left:
			if (LED_Wave.Duration == 2)
			{
				GetCustomPattern();                     // get new custom RGB pattern
				LED_Wave.Duration = 3;                  // bypass dutrion 2
			}

			break;

		case _WAVE_to_FadeOut:
			if (LED_Wave.Duration == 2)
			{
				GetCustomPattern();                     // get new custom RGB pattern
				LED_Wave.Duration = 5;                  // bypass dutrion 2,3,4
			}

			break;

		case _WAVE_to_FadeIn:
			if (LED_Wave.Duration >= 3)
			{
				GetCustomPattern();                     // get new custom RGB pattern
				LED_Wave.Duration = 0;                  // bypass dutrion 3,4,5
			}

			break;
		}

		//        if( (LED_Wave.Direct == _WAVE_to_FadeOut) || (LED_Wave.Direct == _WAVE_to_FadeIn) )
		//        {
		//            if( LED_Wave.Duration >= 3 )
		//                LED_Wave.Duration = CWave_Max_Stage;              // bypass dutrion 3,4,5
		//        }
		//        else
		//        {
		//        }
	}
}

// ==================================================================
//  @subroutine - DealWaveCustom
//  @function - DealWaveCustom
//  @Upstream - Wave_3_Service
//  @input    - ITempB04 for pattern stage 0 ~ 5,, ITempB05 max step
//  @return   - R: ITempB01, G: ITempB02, B: ITempB03
//  @note     - stage 0: color lighting up, state 1: lighting down, stage 2,3,4,5 light dark
// ==================================================================
void DealWaveCustom(BYTE bZone)
{
	switch (ITempB04)           // current state
	{
	case 0:                 // stage 0 , light up
		ITempB01 = LED_Wave.Color.bRed * LED_Wave.Step / ITempB05;
		ITempB02 = LED_Wave.Color.bGreen * LED_Wave.Step / ITempB05;
		ITempB03 = LED_Wave.Color.bBlue * LED_Wave.Step / ITempB05;
		break;

	case 1:                 // stage 0 , light down
		ITempB01 = LED_Wave.Color.bRed * (ITempB05 - LED_Wave.Step) / ITempB05;
		ITempB02 = LED_Wave.Color.bGreen * (ITempB05 - LED_Wave.Step) / ITempB05;
		ITempB03 = LED_Wave.Color.bBlue * (ITempB05 - LED_Wave.Step) / ITempB05;
		break;

	default:                // other stage will be dark the LED
		ITempB01 = 0;
		ITempB02 = 0;
		ITempB03 = 0;
		break;
	}

	WavePattern[bZone].bRed = ITempB01;                    //R
	WavePattern[bZone].bGreen = ITempB02;                  //G
	WavePattern[bZone].bBlue = ITempB03;                   //B
}

// ==================================================================
//  @subroutine - WaveModeMonitorWithPerkey
//  @function - WaveModeMonitorWithPerkey
//  @Upstream - Wave_3_Service
//  @input    -
//  @return   -
//  @note     -
// ==================================================================
void WaveModeMonitorWithPerkey(void)
{
	BYTE bMatch = FALSE;

	// step 1: effect mode check
	if (OGH_LightingEffect == Perkey_Wave && LightBrightness != 0)  // perkey animation mode
	{
		// step 2: theme check
		switch (OGH_ShowMode)               // perkey theme mode
		{
		case Perkey_Custom_Single:  // 0: custom single color
			break;

		case Perkey_Custom_Mutil:   // 1: custom mutil color
			break;

		case Perkey_Theme_Voicano:  // 2: theme Volcano
			if (IsThemeVolcano(LED_Wave))
			{
				bMatch = TRUE;
			}

			break;

		case Perkey_Theme_Jungle:   // 3: theme jungle
			if (IsThemeForest(LED_Wave))
			{
				bMatch = TRUE;
			}

			break;

		case Perkey_Theme_Ocean:    // 4: theme ocean
			if (IsThemeOcean(LED_Wave))
			{
				bMatch = TRUE;
			}

			break;

		case Perkey_Theme_Galaxxy:  // 5: theme galaxy
			if (IsThemeStarry(LED_Wave))
			{
				bMatch = TRUE;
			}

			break;
		}

		if (bMatch)
		{
			// step 3: Speed check
			if (OGH_Speed == UnSyncSpeed)           // perkey speed compare with LBar speed
			{
				// step 4: direction check
				switch (OGH_Direction)              // prekey direction mode
				{
				case Perkey_Direct_Right:           // about 3, Left to right
					if (LED_Wave.Direct == _WAVE_to_Right)
					{
						FgUnSyncMatch = TRUE;
						return;
					}

					break;

				case Perkey_Direct_Left:            // about 2, right to left
					if (LED_Wave.Direct == _WAVE_to_Left)
					{
						FgUnSyncMatch = TRUE;
						return;
					}

					break;

				default:
					break;
				}
			}
		}
	}

	FgUnSyncMatch = FALSE;
}

// ==================================================================
//  @subroutine - UnSyncWaveRunInLine7
//  @function - UnSyncWaveRunInLine7
//  @Upstream - Wave_3_Service
//  @input    -
//  @return   -
//  @note     -
// ==================================================================
BYTE UnSyncWaveRunInLine7(void)
{
	WaveModeMonitorWithPerkey();        // compare Perkey and LBar mode state

	if (FgUnSyncMatch)                  // at unsync mode equal perkey mode?
	{
		FgUnSyncMatchRun = 1;           // unsync running line 7
		Led_Sync_Speed = 2;             // line 7 speed as 2*10ms = 20ms
		WithPerkeySync_Service();       // display line 7
		return TRUE;                    // runing line 7 control mode
	}
	else if (FgUnSyncMatchRun)
	{
		LED_Wave.Speed = UnSyncSpeed;   // recovery the OGH speed config
		Wave_3_Init();                  // unsync running EC strategy
	}

	return FALSE;                       // running EC control mode
}

// ==================================================================
//  @subroutine - Wave_3_Init
//  @function - Wave_3_Init
//  @Upstream - Service_Led_Main_Func
//  @input    -
//  @return   -
//  @note     -
// ==================================================================
void Wave_3_Init(void)              // 10ms / 3
{
	FgUnSyncMatchRun = 0;                   // unsync running EC strategy
	UnSyncSpeed = LED_Wave.Speed;           // to record speed	/* 0x203A */
	//WaveModeMonitorWithPerkey();            //
	Setup_Wave_Speed();                     // setup speed by OGH /app
	LED_Wave.Step = 0;                      //
	CustomPtnIdx = 0;                       // init at custom first pattern
	bLoopCnt = 0;                           //
	Fg_WaitOne = 1;                         // default waiting one step or Double the color level
	Wave_Debug_Type = 2;                    // volcano/jungle/ocean set effect 2

	if ((LED_Wave.Direct < _WAVE_to_Right) || (LED_Wave.Direct > _WAVE_to_Down))
	{
		LED_Wave.Direct = _WAVE_to_Right;    // left to right
	}

	WaveDirectionChangeInit();              //
	// Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode3_Wave;
}

// ==================================================================
//  @subroutine - Wave_3_Service
//  @function - Wave_3_Service
//  @Upstream - Service_Led_Main_Func
//  @input    -
//  @return   -
//  @note     -
// ================================================================
void Wave_3_Service(void)              // 10ms / 3
{
	BYTE i;

	if (UnSyncWaveRunInLine7()) { return; }     // display at line7 mode, return;

	// if( FgUnSyncWithPerkey && LED_Wave.Duration >= 11 )     // 0x0DF8.6 = 1 to do unsync chase perkey
	// {
	//     Perkey_GetVirtualKey7Row();                     // get line7 data to sync with perkey
	//     if( LedZone[3].bGreen || LedZone[3].bRed || LedZone[3].bBlue )
	//     {
	//         return;
	//     }
	//     if( LedZone[0].bGreen==0 && LedZone[0].bRed==0 && LedZone[0].bBlue==0 )
	//     {
	//         return;
	//     }
	//     LED_Wave.Duration = 0;
	//     LED_Wave.Step = 0;
	// }
	LED_Wave.Step++;
	ITempB05 = GetWaveTotalStep();                  // total step

	if (LED_Wave.Step >= ITempB05)
	{
		LED_Wave.Duration++;
		HookCustomDruation();

		if (Is3MajorTheme(LED_Wave))    // 2: Volcano 3: Forest 4: Ocean
		{
			if (Wave_Debug_Type != 0)
			{
				i = CWave_Max_Specical_Stage;
			}
			else
			{
				i = CWave_Max_3Zone_Stage;
			}
		}
		else
		{
			i = CWave_Max_Stage;
		}

		if (LED_Wave.Duration >= i)
		{
			LED_Wave.Duration = 0;
			bLoopCnt++;
		}

		LED_Wave.Step = 0;
	}

	for (i=0; i<_ALL_LEDs; i++)						//PWM0 ~ PWM14
	{
		ITempB04 = GetWaveLedStag(i);               // get theme stage

		if (Is3MajorTheme(LED_Wave))    // 2: Volcano 3: Forest 4: Ocean
		{
			if (Wave_Debug_Type == 2)
			{
				DealWaveTheme(i);    // 2 zone effect
			}
			else if (Wave_Debug_Type == 1)
			{
				DealWaveTheme2(i);    // two in 1 zone effect
			}
			else
			{
				DealWaveTheme(i);
			}
		}
		else if (IsColorCustom(LED_Wave))
		{
			DealWaveCustom(i);
		}
		else// if( IsThemeStarry(LED_Wave) )                                  // 5: starry
		{
			DealWaveStarry(i);
		}

		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = ITempB01;              // R
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = ITempB02;              // G
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = ITempB03;              // B
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef WavePattern          // LedPattern      // 00180 ~ 0018E for temp LED buffer

#endif
