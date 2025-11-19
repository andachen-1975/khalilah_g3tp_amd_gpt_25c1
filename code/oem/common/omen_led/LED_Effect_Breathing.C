#include "..\include.h"

#if (HP_OMEN_KB_BL_ANIMATION)
#define BreathTmpPattern            LedPattern      // 00180 ~ 0018E for temp LED buffer

#define CBreahSpeedSlow             3
#define CBreahSpeedMedium           4
#define CBreahSpeedFast             5

BYTE DarkPendingTime;
BYTE DarkPendingDelay;
// =========================================================
// @subroutine - BreathingColorSelect
// @function - BreathingColorSelect
// @Upstream - Breathing_1_Init
// @input    -
// @return   -
// @note     - init the pattern for OGH/AP setup
// =========================================================
void BreathingColorSelect(void)
{
	BYTE i,j;
	uchar_8   *desPtr, *pSrc;

	if (IsThemeVolcano(LED_Breath))		/* 0x02 */
	{
		Led_Pntr = &Dojo_Color_code[0][0][0];    // Volcano 1st pattern
	}
	else if (IsThemeForest(LED_Breath))	/* 0x03 */
	{
		Led_Pntr = &Dojo_Color_code[1][0][0];    // Jungle 1st pattern
	}
	else if (IsThemeOcean(LED_Breath))	/* 0x04 */
	{
		Led_Pntr = &Dojo_Color_code[2][0][0];    // Ocean 1st pattern
	}
	else
	{
		if (IsCustomAdvance(LED_Breath))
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
			if (IsColorCustom1(LED_Breath)) { i = 1; }
			else if (IsColorCustom2(LED_Breath)) { i = 2; }
			else if (IsColorCustom3(LED_Breath)) { i = 3; }
			else if (IsColorCustom4(LED_Breath)) { i = 4; }
			else { i = 1; }

			for (j=0; j<i; j++)
			{
				LedZone[j].bRed = omem_custom[j][0];
				LedZone[j].bGreen = omem_custom[j][1];
				LedZone[j].bBlue = omem_custom[j][2];
			}

			for (j=i; j<4; j++)
			{
				LedZone[j].bRed = 0;
				LedZone[j].bGreen = 0;
				LedZone[j].bBlue = 0;
			}
		}
	}
}

// =========================================================
// @subroutine - Setup_Breathing_Speed
// @function - Setup_Breathing_Speed
// @Upstream - Breathing_1_Init
// @input    -
// @return   -
// @note     - init the speed for OGH/AP set (only 0: slow, 1: middle, 2: quick)
// =========================================================
void Setup_Breathing_Speed(void)
{
	switch (LED_Breath.Speed)	/* 0x2013 */
	{
	case OGH_Speed_Slow:        // 0: slow speed
		LED_Breath.Speed = CBreahSpeedSlow;
		DarkPendingDelay = 16;
		break;

	case OGH_Speed_Medium:      // 1: middle speed
		LED_Breath.Speed = CBreahSpeedMedium;
		DarkPendingDelay = 13;
		break;

	case OGH_Speed_Fast:        // 2: quick speed
		LED_Breath.Speed = CBreahSpeedFast;
		DarkPendingDelay = 10;
		break;

	default:
		LED_Breath.Speed = CBreahSpeedMedium;    // other for middle speed
		DarkPendingDelay = 16;
	}
}

// =========================================================
// @subroutine - Breathing_Color_Chk
// @function - Breathing_Color_Chk
// @Upstream - Breathing_1_Init / Breathing_Service
// @input    -
// @return   -
// @note     - get next pattern
// =========================================================
void Breathing_Color_Chk(void)
{
	//BYTE code *bPtr;
	const unsigned char *bPtr;
	BYTE i;

	if (IsThemeVolcano(LED_Breath) || IsThemeForest(LED_Breath) || IsThemeOcean(LED_Breath))
	{
		bPtr = Led_Pntr+LED_Breath.Stage*3;
		LED_Breath.KeepC.bRed = *bPtr++;                // Red
		LED_Breath.KeepC.bGreen = *bPtr++;              // Green
		LED_Breath.KeepC.bBlue = *bPtr;                 // Blue

		if (LED_Breath.Stage >= 2)
		{
			LED_Breath.Stage = 0;
		}
		else
		{
			LED_Breath.Stage++;
		}
	}
	else
	{
		for (i=0; i<4; i++)
		{
			if (LedZone[LED_Breath.Stage].bRed !=0 ||
					LedZone[LED_Breath.Stage].bGreen !=0 ||
					LedZone[LED_Breath.Stage].bBlue !=0)
			{
				break;                          // got pattern, break
			}

			LED_Breath.Stage++;
			LED_Breath.Stage %= 4;
		}

		LED_Breath.KeepC.bRed = LedZone[LED_Breath.Stage].bRed;     // Red
		LED_Breath.KeepC.bGreen = LedZone[LED_Breath.Stage].bGreen; // Green
		LED_Breath.KeepC.bBlue = LedZone[LED_Breath.Stage].bBlue;   // Blue
		LED_Breath.Stage++;
		LED_Breath.Stage %= 4;
	}
}

// =========================================================
// @subroutine - GetBreathingTotalStep
// @function - GetBreathingTotalStep
// @Upstream - Breathing_Service
// @input    -
// @return   -
// @note     - get max step
// =========================================================
#define CBreathMaxStep      1024
WORD GetBreathingTotalStep()
{
	if (LED_Breath.Speed == 1 || LED_Breath.Speed == 0)
	{
		return  CBreathMaxStep-1;                // return max step 255
	}
	else
	{
		return CBreathMaxStep/LED_Breath.Speed; // return total step /* 1024/3 = 0x155 or 1024/4 = 0xFF or 0xCC */
	}
}

// =========================================================
// @subroutine - ProcessBreathingStep
// @function - ProcessBreathingStep
// @Upstream - Breathing_Service
// @input    -
// @return   -
// @note     - In order to synchronize the asynchronous mode with the per-key speed
// =========================================================
BYTE ProcessBreathingStep(void)
{
	switch (LED_Breath.Speed)
	{
	case CBreahSpeedSlow:                     // slow speed

		// perkey up/down 600ms*2 => 8400ms/20ms polling time = 420 step
		if (wTotalCnt > 420)
		{
			ITempB06 = wTotalCnt - 420;
		}
		else
		{
			// total step < perkey timing step, need the LBar to extend the fade in/out time
			ITempB06 = 420 - wTotalCnt;

			if (Fg_WaitOne && wBreathCnt < (wTotalCnt - 10) && wBreathCnt > (wTotalCnt - ITempB06 - 10))
			{
				Fg_WaitOne = 0;
				return FALSE;                       // keep step one times
			}
		}

		break;

	case CBreahSpeedMedium:                     // middle speed

		// perkey up/down 600ms*2 => 6000ms/20ms polling time = 300 step
		if (wTotalCnt > 300)
		{
			ITempB06 = wTotalCnt - 300;
		}
		else
		{
			// total step < perkey timing step, need the LBar to extend the fade in/out time
			ITempB06 = 300 - wTotalCnt;

			if (Fg_WaitOne && wBreathCnt < (wTotalCnt - 10) && wBreathCnt > (wTotalCnt - ITempB06 - 10))
			{
				Fg_WaitOne = 0;
				return FALSE;                       // keep step one times
			}

			if ((bLoopCnt % 10) == 0)
			{
				if (Fg_WaitOne && (wBreathCnt == 30 || wBreathCnt == 31 || wBreathCnt == 32))
				{
					Fg_WaitOne = 0;
					return FALSE;                       // keep step one times
				}
			}
		}

		break;

	case CBreahSpeedFast:                     // quick speed

		// perkey up/down 600ms*2 => 4680ms/20ms polling time = 234 step
		if (wTotalCnt > 234)
		{
			ITempB06 = wTotalCnt - 234;
		}
		else
		{
			// total step < perkey timing step, need the LBar to extend the fade in/out time
			ITempB06 = 234 - wTotalCnt;

			if (Fg_WaitOne && wBreathCnt < (wTotalCnt - 10) && wBreathCnt > (wTotalCnt - ITempB06 - 10))
			{
				Fg_WaitOne = 0;
				return FALSE;                       // keep step one times
			}

			if ((bLoopCnt % 4) == 0)
			{
				if (Fg_WaitOne && (wBreathCnt == 30))
				{
					Fg_WaitOne = 0;
					return FALSE;                       // keep step one times
				}
			}
		}

		break;

	default:
		break;
	}

	wBreathCnt--;                           // down counter by 1
	Fg_WaitOne = 1;                         // default need wait
	return TRUE;
}


// ==================================================================
//  @subroutine - BreathModeMonitorWithPerkey
//  @function - BreathModeMonitorWithPerkey
//  @Upstream - Breathing_Service
//  @input    -
//  @return   -
//  @note     -
// ==================================================================
void BreathModeMonitorWithPerkey(void)
{
	FgUnSyncMatch = FALSE;

	// step 1: effect mode check
	if (OGH_LightingEffect == Perkey_Breathing)  // perkey animation mode
	{
		// step 2: theme check and speed check
		switch (OGH_ShowMode)               // perkey theme mode
		{
		case Perkey_Custom_Single:  // 0: custom single color
			break;

		case Perkey_Custom_Mutil:   // 1: custom mutil color
			break;

		case Perkey_Theme_Voicano:  // 2: theme Volcano
			if (IsThemeVolcano(LED_Breath) && OGH_Speed == UnSyncSpeed)   // perkey speed compare with LBar speed
			{
				FgUnSyncMatch = TRUE;    // theme and speed the same , set match config
			}

			break;

		case Perkey_Theme_Jungle:   // 3: theme jungle
			if (IsThemeForest(LED_Breath) && OGH_Speed == UnSyncSpeed)   // perkey speed compare with LBar speed
			{
				FgUnSyncMatch = TRUE;    // theme and speed the same , set match config
			}

			break;

		case Perkey_Theme_Ocean:    // 4: theme ocean
			if (IsThemeOcean(LED_Breath) && OGH_Speed == UnSyncSpeed)   // perkey speed compare with LBar speed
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
//  @subroutine - UnSyncBreahRunInLine7
//  @function - UnSyncBreahRunInLine7
//  @Upstream - Breathing_Service
//  @input    -
//  @return   -
//  @note     -
// ==================================================================
BYTE UnSyncBreahRunInLine7(void)
{
	BreathModeMonitorWithPerkey();      // compare Perkey and LBar mode state

	if (FgUnSyncMatch)                  // at unsync mode equal perkey mode?
	{
		FgUnSyncMatchRun = 1;           // unsync running line 7
		Led_Sync_Speed = 2;             // line 7 speed as 2*10ms = 20ms
		WithPerkeySync_Service();       // display line 7
		return TRUE;                    // runing line 7 control mode
	}
	else if (FgUnSyncMatchRun)
	{
		LED_Breath.Speed = UnSyncSpeed; // recovery the OGH config
		Breathing_1_Init();             // reset breathing effect
	}

	return FALSE;                       // running EC control mode
}       // UnSyncBreahRunInLine7()

// =========================================================
// @subroutine - Breathing_1_Init
// @function - Breathing_1_Init
// @Upstream - Service_Led_Main_Func
// @input    -
// @return   -
// @note     - Initilize the Breathing for begin
// =========================================================
void Breathing_1_Init(void)             // 10ms / 1
{
	//FgUnSyncMatchRun = 0;               // unsync running EC strategy
	UnSyncSpeed = LED_Breath.Speed;			/* to record OGH orignal speed */
	//BreathModeMonitorWithPerkey();      //
	Setup_Breathing_Speed();				/* Set Breathing Speed */
	LED_Breath.Stage = 0;					/* First color */
	LED_Breath.ColSel = 1;					/* gradually brighten */
	wBreathCnt = GetBreathingTotalStep();	/* Get total step */
	BreathingColorSelect();					/* Select color theme */
	Breathing_Color_Chk();
	LED_Breath.Cnt = 1;
	DarkPendingTime = 0;
	Fg_WaitOne = 1;                     // default waiting one step or Double the color level
	bLoopCnt = 0;
	// Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode1_Breathing;
}

// =========================================================
// @subroutine - Breathing_Service
// @function - Breathing_Service
// @Upstream - Service_Led_Main_Func
// @input    -
// @return   -
// @note     - service the Breathing
// =========================================================
void Breathing_Service(void)            // 10ms / 1
{
	BYTE i;
	//	WORD Calculate_BR;

	//if (UnSyncBreahRunInLine7()) { return; }    // if need display at line7 mode, return;

	if (Led_Main_TimeBase % 2)	                 // about 40ms as 25fps
	{
		return;
	}

	Led_Main_TimeBase = 0;

	if (DarkPendingTime)
	{
		DarkPendingTime--;
		return;
	}

	wTotalCnt = GetBreathingTotalStep();                  // total step

	if (wBreathCnt)
	{
		// In order to synchronize the asynchronous mode with the per-key speed
		if (ProcessBreathingStep() == FALSE) { return; }      // false for need keep current step one times
	}
	else
	{
		Breathing_Color_Chk();
		wBreathCnt = wTotalCnt;                      // max step
		bLoopCnt++;
	}

	if (LED_Breath.ColSel == 0)
	{
		// gradually darken
		LED_Breath.Color.bRed = (BYTE)((UINT32)((UINT32)LED_Breath.KeepC.bRed * (UINT32)wBreathCnt) / (UINT32)wTotalCnt);
		LED_Breath.Color.bGreen = (BYTE)((UINT32)((UINT32)LED_Breath.KeepC.bGreen * (UINT32)wBreathCnt) / (UINT32)wTotalCnt);
		LED_Breath.Color.bBlue = (BYTE)((UINT32)((UINT32)LED_Breath.KeepC.bBlue * (UINT32)wBreathCnt) / (UINT32)wTotalCnt);

		//-------------------------------------------
		if ((LED_Breath.Color.bRed == 0) && (LED_Breath.Color.bGreen == 0) && (LED_Breath.Color.bBlue == 0)&&(wBreathCnt==0))
		{
			LED_Breath.ColSel = 1;
			wBreathCnt = 0;
			DarkPendingTime = DarkPendingDelay;        //
		}
	}
	else
	{
		// gradually brighten
		LED_Breath.Color.bRed = (BYTE)((UINT32)((UINT32)LED_Breath.KeepC.bRed * (UINT32)(wTotalCnt - wBreathCnt)) / (UINT32)wTotalCnt);
		LED_Breath.Color.bGreen = (BYTE)((UINT32)((UINT32)LED_Breath.KeepC.bGreen * (UINT32)(wTotalCnt - wBreathCnt)) / (UINT32)wTotalCnt);
		LED_Breath.Color.bBlue = (BYTE)((UINT32)((UINT32)LED_Breath.KeepC.bBlue * (UINT32)(wTotalCnt - wBreathCnt)) / (UINT32)wTotalCnt);

		//-------------------------------------------
		if ((LED_Breath.Color.bRed == LED_Breath.KeepC.bRed) && (LED_Breath.Color.bGreen == LED_Breath.KeepC.bGreen) && (LED_Breath.Color.bBlue == LED_Breath.KeepC.bBlue))
		{
			LED_Breath.ColSel = 0;
			wBreathCnt = wTotalCnt;
			//            DarkPendingTime = DarkPendingDelay;        //
		}
	}

	ITempB01 = LED_Breath.Color.bRed;
	ITempB02 = LED_Breath.Color.bGreen;
	ITempB03 = LED_Breath.Color.bBlue;

	for (i=0; i<_ALL_LEDs; i++)					//PWM0 ~ PWM14
	{
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = ITempB01;  //R
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = ITempB02;  //G
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = ITempB03;  //B
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef BreathTmpPattern             // LedPattern      // 00180 ~ 0018E for temp LED buffer
#endif
