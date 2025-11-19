#include "..\include.h"

#if (HP_OMEN_KB_BL_ANIMATION)

#define LED_Cycle           LED_Wave            // 0x0128~ 0x012F, share with LED_Wave variables 

#define CColorCycleSpeedSlow             2
#define CColorCycleSpeedMedium           4
#define CColorCycleSpeedFast             8

WORD LedTempSteps = 0;
WORD LedCycleSteps = 0;

// timing config table
const BYTE ColorTiming[2][4] =
{
	//  slow     , middle,    fast speed,  slow offset
	{255,       192,        96,         33 }, // 20ms, in slow mode, 255 would be changed to 288 by slow offset
	{210,       150,       117,          0 }, // 40ms
};

// =========================================================
// @subroutine - IsSingleCustomColors
// @function - IsSingleCustomColors
// @Upstream - Service_Led_Main_Func
// @input    - Null
// @return   -
// @note     -
// =========================================================
BYTE IsSingleCustomColors(void)
{
	if (IsColorCustom(LED_Cycle))
	{
		if ((LedZone[1].bRed == 0) &&
				(LedZone[1].bGreen == 0) &&
				(LedZone[1].bBlue == 0))
		{
			return (TRUE);
		}
	}

	return (FALSE);
}

// =========================================================
// @subroutine - Init_ColorCycle_Pattern
// @function - Init_ColorCycle_Pattern
// @Upstream - Color_Cycle_2_Init
// @input    -
// @return   -
// @note     - init the color cycle pattern
// =========================================================
void Init_ColorCycle_Pattern(void)
{
	BYTE    i, j;
	BYTE   *desPtr, *pSrc;

	if (IsColorCustom(LED_Cycle))
	{
		// custom assign AS OGH custom and advance selected
		if (IsCustomAdvance(LED_Cycle))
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
			if (IsColorCustom1(LED_Cycle)) { i = 1; }          // user has set one color
			else if (IsColorCustom2(LED_Cycle)) { i = 2; }          // user set 2 colors
			else if (IsColorCustom3(LED_Cycle)) { i = 3; }          // user set 3 colors
			else if (IsColorCustom4(LED_Cycle)) { i = 4; }          // use  set 4 colors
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
		if (IsThemeVolcano(LED_Cycle))
		{
			Led_Pntr = &Dojo_Color_code[0][0][0];    // Volcano 1st pattern
		}
		else if (IsThemeForest(LED_Cycle))
		{
			Led_Pntr = &Dojo_Color_code[1][0][0];    // Jungle 1st pattern
		}
		else if (IsThemeOcean(LED_Cycle))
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
// @subroutine - Setup_Color_Cycle_Speed
// @function - Setup_Color_Cycle_Speed
// @Upstream - Color_Cycle_2_Init
// @input    -
// @return   -
// @note     - init the speed for OGH/AP set (only 0: slow, 1: middle, 2: quick)
// =========================================================
void Setup_Color_Cycle_Speed(void)
{
	switch (LED_Cycle.Speed)
	{
	case OGH_Speed_Slow:        // 0: slow speed
		LED_Cycle.Speed = CColorCycleSpeedSlow;     // 2, about 256/2=128 steps
		break;

	case OGH_Speed_Medium:      // 1: middle speed
		LED_Cycle.Speed = CColorCycleSpeedMedium;   // 4, about 256/4=64 steps
		break;

	case OGH_Speed_Fast:        // 2: quick speed
		LED_Cycle.Speed = CColorCycleSpeedFast;     // 8, about 256/8=32 steps
		break;

	default:
		LED_Cycle.Speed = CColorCycleSpeedMedium;    // other for middle speed
		break;
	}
}

// =========================================================
// @subroutine - ChangeColorCyclePattern
// @function - ChangeColorCyclePattern
// @Upstream - Color_Cycle_2_Service
// @input    -
// @return   -
// @note     - color cycle changes to next pattern color
// =========================================================
void ChangeColorCyclePattern(void)
{
	BYTE i;

	for (i=0; i<3; i++)                             // check next 3 pattern color
	{
		LED_Cycle.Duration++;                       // next color pattern, theme for 3, custorm from 0~3
		LED_Cycle.Duration %= 4;                    // max 4 set color pattern

		if (LedZone[LED_Cycle.Duration].bRed !=0 ||
				LedZone[LED_Cycle.Duration].bGreen !=0 ||
				LedZone[LED_Cycle.Duration].bBlue !=0)
		{
			break;                                  // got pattern, break
		}
	}

	LED_Cycle.Color.bRed = LedZone[LED_Cycle.Duration].bRed;     // new pattern color for Red
	LED_Cycle.Color.bGreen = LedZone[LED_Cycle.Duration].bGreen; // new pattern color for Green
	LED_Cycle.Color.bBlue = LedZone[LED_Cycle.Duration].bBlue;   // new pattern color for Blue
}

// =========================================================
// @subroutine - GetCycleTotalStep
// @function - GetCycleTotalStep
// @Upstream - Color_Cycle_2_Service
// @input    -
// @return   -
// @note     - get total max step, change by speed set
// =========================================================
WORD GetCycleTotalStep(void)
{
	BYTE index = 0;

	if (IsSingleCustomColors() == TRUE)
	{
		index = 1;
	}

	switch (LED_Cycle.Speed)
	{
	default:
	case CColorCycleSpeedSlow:
		return (ColorTiming[index][0] + ColorTiming[index][3]);

	case CColorCycleSpeedMedium:
		return (ColorTiming[index][1]);

	case CColorCycleSpeedFast:
		return (ColorTiming[index][2]);
	}

	//    if( LED_Cycle.Speed == 1 || LED_Cycle.Speed == 0 )
	//    {
	//        return  255;// return max step 255
	//    }
	//    else
	//    {
	//        return 128;//256/LED_Cycle.Speed; // return total step
	//    }
}

// =========================================================
// @subroutine - AdjustmentColor
// @function - AdjustmentColor
// @Upstream - GetColorCycleAdjustPattern
// @input    -
// @return   -
// @note     - color cycle to get next step color
// =========================================================
BYTE AdjustmentColor(BYTE bCurColor, BYTE bTagetColor)
{
	BYTE bColor;
	BYTE bSteps;
	BYTE eSteps;
	bSteps = (BYTE) LedCycleSteps;
	eSteps = (BYTE) LedTempSteps;

	if (LED_Cycle.Speed == CColorCycleSpeedSlow) //OGH_Speed_Slow)
	{
		eSteps = 254;

		if (LedCycleSteps >= 254)    { bSteps = 254; }
	}

	if (bCurColor <= bTagetColor)
	{
		bColor = (bTagetColor - bCurColor) * bSteps / eSteps;
		return bCurColor + bColor;
	}
	else
	{
		bColor = (bCurColor - bTagetColor) * bSteps / eSteps;
		return bCurColor - bColor;
	}
}

// =========================================================
// @subroutine - GetNextCyclePattern
// @function - GetNextCyclePattern
// @Upstream - GetColorCycleAdjustPattern
// @input    -
// @return   -
// @note     - get next pattern color
// =========================================================
void GetNextCyclePattern(BYTE bStage)
{
	BYTE i;

	for (i=0; i<3; i++)
	{
		bStage++;                           // next color pattern,
		bStage %= 4;                        // max 4 set color pattern

		if (LedZone[bStage].bRed !=0 ||
				LedZone[bStage].bGreen !=0 ||
				LedZone[bStage].bBlue !=0)
		{
			break;                          // got pattern, break
		}
	}

	ITempB01 = LedZone[bStage].bRed;        // return , next pattern color of red
	ITempB02 = LedZone[bStage].bGreen;      // return , next pattern color of Green
	ITempB03 = LedZone[bStage].bBlue;       // return , next pattern color of Blue
}

// =========================================================
// @subroutine - GetColorCycleAdjustPattern
// @function - GetColorCycleAdjustPattern
// @Upstream - Color_Cycle_2_Service
// @input    - Cur R: ITempB01, Cur G: ITempB02, Cur B: ITempB03
// @return   - R: ITempB01, G: ITempB02, B: ITempB03
// @note     -
// =========================================================
void GetColorCycleAdjustPattern()
{
	GetNextCyclePattern(LED_Cycle.Duration);                        // get the next pattern color
	ITempB01 = AdjustmentColor(LED_Cycle.Color.bRed, ITempB01);     // Red, The current color tends to move to the next color
	ITempB02 = AdjustmentColor(LED_Cycle.Color.bGreen, ITempB02);   // Green, The current color tends to move to the next color
	ITempB03 = AdjustmentColor(LED_Cycle.Color.bBlue, ITempB03);    // Blue, The current color tends to move to the next color
}

// =========================================================
// @subroutine - ProcessBreathingStep
// @function - ProcessBreathingStep
// @Upstream - Breathing_Service
// @input    - LedTempSteps for total step
// @return   -
// @note     - In order to synchronize the asynchronous mode with the per-key speed
// =========================================================
BYTE ProcessColorCycleStep(void)
{
#define OFFSET 2
	BYTE index = 0;

	if (IsSingleCustomColors() == TRUE)
	{
		index = 1;
	}

	switch (LED_Cycle.Speed)
	{
	case CColorCycleSpeedSlow:                     // slow speed, perkey 5760ms / 40ms = 144 -> 128

		// perkey  => 5760ms / 40ms polling time = 144 step
		if (LedTempSteps > (ColorTiming[index][0] + ColorTiming[index][3]))
		{
			ITempB06 = (BYTE)(LedTempSteps - (ColorTiming[index][0] + ColorTiming[index][3]));
		}
		else
		{
			// total step < perkey timing step, need the LBar to extend the fade in/out time
			ITempB06 =(BYTE)((ColorTiming[index][0] + ColorTiming[index][3]) - LedTempSteps);

			if (Fg_WaitOne && LedCycleSteps < (LedTempSteps - OFFSET) && LedCycleSteps > (LedTempSteps - ITempB06 - OFFSET))
			{
				Fg_WaitOne = 0;
				return FALSE;                       // keep step one times
			}
		}

		break;

	case CColorCycleSpeedMedium:                     // middle speed

		// perkey 3840ms/40ms polling time = 96 step
		if (LedTempSteps > ColorTiming[index][1])
		{
			ITempB06 = (BYTE)(LedTempSteps - ColorTiming[index][1]);
		}
		else
		{
			// total step < perkey timing step, need the LBar to extend the fade in/out time
			ITempB06 = (BYTE)(ColorTiming[index][1] - LedTempSteps);

			if (Fg_WaitOne && LedCycleSteps < (LedTempSteps - OFFSET) && LedCycleSteps > (LedTempSteps - ITempB06 - OFFSET))
			{
				Fg_WaitOne = 0;
				return FALSE;                       // keep step one times
			}
		}

		break;

	case CColorCycleSpeedFast:                     // quick speed

		// perkey 1920ms/40ms polling time = 48 step
		if (LedTempSteps > 234)
		{
			ITempB06 = (BYTE)(LedTempSteps - ColorTiming[index][2]);
		}
		else
		{
			// total step < perkey timing step, need the LBar to extend the fade in/out time
			ITempB06 = (BYTE)(ColorTiming[index][2] - LedTempSteps);

			if (Fg_WaitOne && LedCycleSteps < (LedTempSteps - OFFSET) && LedCycleSteps > (LedTempSteps - ITempB06 - OFFSET))
			{
				Fg_WaitOne = 0;
				return FALSE;                       // keep step one times
			}
		}

		break;

	default:
		break;
	}

	LedCycleSteps++;                           // up counter by 1
	Fg_WaitOne = 1;                             // default need wait
	return TRUE;
}

// ==================================================================
//  @subroutine - CCcyleModeMonitorWithPerkey
//  @function - CCcyleModeMonitorWithPerkey
//  @Upstream - Color_Cycle_2_Service
//  @input    -
//  @return   -
//  @note     -
// ==================================================================
void CCcyleModeMonitorWithPerkey(void)
{
	FgUnSyncMatch = FALSE;

	// step 1: effect mode check
	if (OGH_LightingEffect == Perkey_ColorCycling)  // perkey animation mode 4
	{
		// step 2: theme check and speed check
		switch (OGH_ShowMode)               // perkey theme mode
		{
		case Perkey_Custom_Single:  // 0: custom single color
			break;

		case Perkey_Custom_Mutil:   // 1: custom mutil color
			break;

		case Perkey_Theme_Voicano:  // 2: theme Volcano
			if (IsThemeVolcano(LED_Cycle) && OGH_Speed == UnSyncSpeed)   // perkey speed compare with LBar speed
			{
				FgUnSyncMatch = TRUE;    // theme and speed the same , set match config
			}

			break;

		case Perkey_Theme_Jungle:   // 3: theme jungle
			if (IsThemeForest(LED_Cycle) && OGH_Speed == UnSyncSpeed)   // perkey speed compare with LBar speed
			{
				FgUnSyncMatch = TRUE;    // theme and speed the same , set match config
			}

			break;

		case Perkey_Theme_Ocean:    // 4: theme ocean
			if (IsThemeOcean(LED_Cycle) && OGH_Speed == UnSyncSpeed)   // perkey speed compare with LBar speed
			{
				FgUnSyncMatch = TRUE;    // theme and speed the same , set match config
			}

			break;

		case Perkey_Theme_Galaxxy:  // 5: theme galaxy
			break;
		}
	}
}
// ==================================================================
//  @subroutine - UnSyncCCycleRunInLine7
//  @function - UnSyncCCycleRunInLine7
//  @Upstream - Color_Cycle_2_Service
//  @input    -
//  @return   -
//  @note     -
// ==================================================================
BYTE UnSyncCCycleRunInLine7(void)
{
	CCcyleModeMonitorWithPerkey();      // compare Perkey and LBar mode state

	if (FgUnSyncMatch)                  // at unsync mode equal perkey mode?
	{
		FgUnSyncMatchRun = 1;           // unsync running line 7
		Led_Sync_Speed = 2;             // line 7 speed as 2*10ms = 20ms
		WithPerkeySync_Service();       // display line 7
		return TRUE;                    // runing line 7 control mode
	}
	else if (FgUnSyncMatchRun)
	{
		LED_Cycle.Speed = UnSyncSpeed;  // recovery the OGH config
		Color_Cycle_2_Init();           // reset breathing effect
	}

	return FALSE;                       // running EC control mode
}       // UnSyncBreahRunInLine7()

// =========================================================
// @subroutine - Color_Cycle_2_Init
// @function - Color_Cycle_2_Init
// @Upstream - Service_Led_Main_Func
// @input    - LED_Cycle share with LED_Wave
// @return   -
// @note     -
// =========================================================
void Color_Cycle_2_Init(void) // 2
{
	FgUnSyncMatchRun = 0;               // unsync running EC strategy
	UnSyncSpeed = LED_Cycle.Speed;      // to record OGH speed config
	BreathModeMonitorWithPerkey();      //
	Init_ColorCycle_Pattern();
	Setup_Color_Cycle_Speed();
	LED_Cycle.Duration =  0;
	LedCycleSteps = 0;                                             // default full display
	LED_Cycle.Color.bRed = LedZone[LED_Cycle.Duration].bRed;        // Red
	LED_Cycle.Color.bGreen = LedZone[LED_Cycle.Duration].bGreen;    // Green
	LED_Cycle.Color.bBlue = LedZone[LED_Cycle.Duration].bBlue;      // Blue
	bLoopCnt = 0;
	// Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode2_ColorCycle;
}

// =========================================================
// @subroutine - Color_Cycle_2_Service
// @function - Color_Cycle_2_Service
// @Upstream - Service_Led_Main_Func
// @input    - LED_Cycle share with LED_Wave
// @return   -
// @note     -
// =========================================================
void Color_Cycle_2_Service(void)    // 10ms     // 2
{
	BYTE i;
	UnSyncCCycleRunInLine7();               // unsync mode to check perkey config to run line7 whne the same config

	if (IsSingleCustomColors() == TRUE)
	{
		i = 4;  // about 40ms as 25fps, in one color, changed to Breathing
	}
	else
	{
		i = 2;  // about 20ms as 50fps
	}

	if (Led_Main_TimeBase % i)     { return;  }

	Led_Main_TimeBase = 0;
	LedTempSteps = GetCycleTotalStep();                 // total step

	if (ProcessColorCycleStep() == FALSE) { return; }   //

	if (LedCycleSteps == LedTempSteps)                      // arsie to max step
	{
		LedCycleSteps = 0;                      // zero step
		bLoopCnt++;
		ChangeColorCyclePattern();                  // change next color pattern
	}

	GetColorCycleAdjustPattern();                   //

	for (i=0; i<_ALL_LEDs; i++)						//PWM0 ~ PWM14
	{
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = ITempB01; //R
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = ITempB02; //G
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = ITempB03; //B
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef  LED_Cycle               // LED_Wave            // 0x0128~ 0x012F, share with LED_Wave variables 
#endif
