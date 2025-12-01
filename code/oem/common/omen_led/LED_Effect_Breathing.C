//*****************************************************************************
//
// Copyright (c) 2012-2024 Quanta Computer Inc.
//
// Module Name:
//   LED_Effect_Breathing.C
//
// Abstract:
//   Keyboard backlight breathing effect implementation
//
// Description:
//   This module implements the breathing LED effect for keyboard backlighting.
//   It provides smooth fade-in and fade-out animations with configurable speed,
//   color themes, and zone-based patterns for 4-zone LED systems.
//
//*****************************************************************************
#include "..\include.h"

#if (HP_4ZONE_ANIMATION_26C1)
#define BreathTmpPattern            LedPattern      // 00180 ~ 0018E for temp LED buffer

#define CBreahSpeedSlow             3
#define CBreahSpeedMedium           4
#define CBreahSpeedFast             5

BYTE DarkPendingTime;
BYTE DarkPendingDelay;

/**
 * @brief Selects and configures the breathing LED color pattern based on the current theme or custom settings.
 *
 * This function determines the appropriate color pattern for the breathing LED effect by checking
 * various theme and custom color configurations. It updates either the Led_Pntr to point to
 * predefined theme patterns or populates the LedZone array with custom color values.
 *
 * Theme Selection Priority:
 * - Volcano theme (0x02): Points to Dojo_Color_code[0]
 * - Forest theme (0x03): Points to Dojo_Color_code[1]
 * - Ocean theme (0x04): Points to Dojo_Color_code[2]
 *
 * Custom Color Handling:
 * - Custom Advance mode: Copies RGB values from WmiLightZone to LedZone (4 zones × 3 colors)
 * - Custom 1-4 modes: Copies corresponding number of zones from omem_custom array,
 *   remaining zones are set to black (0,0,0)
 * - Default: Falls back to Custom 1 if no valid custom mode is detected
 *
 * @param None
 * @return None
 *
 * @note Modifies global variables: Led_Pntr and LedZone array
 * @note LED_Breath is a global parameter used for theme/mode detection
 * @note LedZone array contains 4 zones with RGB color values
 */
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

/**
 * @brief Configures the breathing LED effect speed based on the current speed setting.
 *
 * This function sets the breathing speed and dark pending delay values according to
 * the speed configuration stored in LED_Breath.Speed. The function maps OGH speed
 * constants to corresponding breathing speed constants and adjusts timing parameters.
 *
 * @note The function modifies global variables LED_Breath.Speed and DarkPendingDelay.
 * @note If an invalid speed value is provided, defaults to medium speed settings.
 *
 * Speed mappings:
 * - OGH_Speed_Slow (0): Sets slow breathing with 16 delay cycles
 * - OGH_Speed_Medium (1): Sets medium breathing with 13 delay cycles
 * - OGH_Speed_Fast (2): Sets fast breathing with 10 delay cycles
 * - Default: Falls back to medium speed with 16 delay cycles
 *
 * @param None
 * @return None
 */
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

/**
 * @brief Updates the breathing LED effect color based on the current theme and stage.
 *
 * This function manages color transitions for the breathing LED effect by updating
 * LED_Breath.KeepC with RGB values from either a theme-specific color pattern or
 * from the LedZone array. It automatically advances to the next stage after setting colors.
 *
 * For theme-based effects (Volcano, Forest, Ocean):
 * - Retrieves RGB values from Led_Pntr based on current stage (0-2)
 * - Cycles through 3 stages in sequential order
 *
 * For zone-based effects:
 * - Searches through up to 4 zones to find a non-zero RGB pattern
 * - Skips zones with all-zero RGB values
 * - Cycles through 4 zones in sequential order
 *
 * @note Modifies LED_Breath.Stage and LED_Breath.KeepC global structures
 * @note Stage wraps around (0-2 for themes, 0-3 for zones)
 */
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

/**
 * @brief Calculates the total number of steps for the LED breathing effect.
 *
 * This function determines the total step count based on the breathing speed setting.
 * When speed is 0 or 1, it returns the maximum step count minus one (255).
 * For other speed values, it divides the maximum step count by the speed value
 * to create a proportionally faster breathing cycle.
 *
 * @return WORD The total number of steps for the breathing effect cycle.
 *              - Returns (CBreathMaxStep - 1) when Speed is 0 or 1 (255 for max of 256)
 *              - Returns (CBreathMaxStep / Speed) for other speed values
 *              Example: Speed=3 returns 0x155, Speed=4 returns 0xFF
 *
 * @note The function uses the global LED_Breath structure to access the speed setting.
 * @note CBreathMaxStep is assumed to be a constant defining the maximum breathing steps (likely 256 or 1024).
 */
#define CBreathMaxStep      1024
UINT16 GetBreathingTotalStep(void)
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

/**
 * @brief Processes a single step of the breathing LED effect animation.
 *
 * This function manages the breathing effect timing based on the configured speed
 * (slow, medium, or fast). It calculates timing steps, handles fade in/out durations,
 * and determines whether to proceed to the next animation step or wait.
 *
 * The function uses different total step counts for each speed:
 * - Slow: 420 steps (8400ms total duration)
 * - Medium: 300 steps (6000ms total duration)
 * - Fast: 234 steps (4680ms total duration)
 *
 * When the total step count is less than the per-key timing step, the function
 * extends the fade in/out time using the light bar (LBar) to maintain smooth
 * animation transitions.
 *
 * @return TRUE if the breath counter should decrement and proceed to next step
 * @return FALSE if the current step should be held/repeated for timing synchronization
 * @note Assumes 20ms polling time for step calculations
 */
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

			if (b3WaitOne && wBreathCnt < (wTotalCnt - 10) && wBreathCnt > (wTotalCnt - ITempB06 - 10))
			{
				b3WaitOne = 0;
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

			if (b3WaitOne && wBreathCnt < (wTotalCnt - 10) && wBreathCnt > (wTotalCnt - ITempB06 - 10))
			{
				b3WaitOne = 0;
				return FALSE;                       // keep step one times
			}

			if ((bLoopCnt % 10) == 0)
			{
				if (b3WaitOne && (wBreathCnt == 30 || wBreathCnt == 31 || wBreathCnt == 32))
				{
					b3WaitOne = 0;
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

			if (b3WaitOne && wBreathCnt < (wTotalCnt - 10) && wBreathCnt > (wTotalCnt - ITempB06 - 10))
			{
				b3WaitOne = 0;
				return FALSE;                       // keep step one times
			}

			if ((bLoopCnt % 4) == 0)
			{
				if (b3WaitOne && (wBreathCnt == 30))
				{
					b3WaitOne = 0;
					return FALSE;                       // keep step one times
				}
			}
		}

		break;

	default:
		break;
	}

	wBreathCnt--;                           // down counter by 1
	b3WaitOne = 1;                         // default need wait
	return TRUE;
}

/**
 * @brief Monitors and synchronizes breath mode lighting effects between per-key and light bar.
 *
 * This function checks if the current lighting effect is per-key breathing mode and validates
 * whether the per-key configuration matches with the light bar configuration. It compares
 * theme types and speed settings between per-key and light bar (UnSyncSpeed) to determine
 * synchronization status.
 *
 * @details The function performs the following checks:
 * - Verifies if OGH_LightingEffect is set to Perkey_Breathing
 * - Based on OGH_ShowMode (theme), validates matching conditions:
 *   - Perkey_Theme_Voicano: Checks IsThemeVolcano(LED_Breath) and speed match
 *   - Perkey_Theme_Jungle: Checks IsThemeForest(LED_Breath) and speed match
 *   - Perkey_Theme_Ocean: Checks IsThemeOcean(LED_Breath) and speed match
 * - Sets b9UnSyncMatch to TRUE when theme and speed configurations match
 *
 * @note Custom single/multi color modes and galaxy theme currently have no validation logic
 * @note b9UnSyncMatch is initialized to FALSE at function start
 *
 * @pre OGH_LightingEffect, OGH_ShowMode, OGH_Speed, and UnSyncSpeed must be initialized
 * @post b9UnSyncMatch flag is updated based on configuration matching status
 *
 * @global b9UnSyncMatch Flag indicating synchronization match status
 * @global OGH_LightingEffect Current lighting effect mode
 * @global OGH_ShowMode Current theme/show mode
 * @global OGH_Speed Per-key speed setting
 * @global UnSyncSpeed Light bar speed setting
 */
void BreathModeMonitorWithPerkey(void)
{
	b9UnSyncMatch = FALSE;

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
				b9UnSyncMatch = TRUE;    // theme and speed the same , set match config
			}

			break;

		case Perkey_Theme_Jungle:   // 3: theme jungle
			if (IsThemeForest(LED_Breath) && OGH_Speed == UnSyncSpeed)   // perkey speed compare with LBar speed
			{
				b9UnSyncMatch = TRUE;    // theme and speed the same , set match config
			}

			break;

		case Perkey_Theme_Ocean:    // 4: theme ocean
			if (IsThemeOcean(LED_Breath) && OGH_Speed == UnSyncSpeed)   // perkey speed compare with LBar speed
			{
				b9UnSyncMatch = TRUE;    // theme and speed the same , set match config
			}

			break;

		case Perkey_Theme_Galaxxy:  // 5: theme galaxy
			break;
		}
	}
}

/**
 * @brief Handles unsynchronized breathing LED effect execution on line 7.
 *
 * This function monitors and synchronizes the breathing effect between per-key
 * and light bar modes. When modes match, it runs the effect in line 7 with
 * synchronized speed. When modes don't match after previously matching, it
 * restores the original configuration and resets the breathing effect.
 *
 * @return TRUE if running in line 7 control mode (synchronized per-key mode)
 * @return FALSE if running in EC control mode (normal mode)
 *
 * @note Sets Led_Sync_Speed to 2 (20ms) when running synchronized mode
 * @note Updates b10UnSyncMatchRun flag to track synchronized running state
 * @note Restores UnSyncSpeed and reinitializes breathing effect when exiting sync mode
 */
BYTE UnSyncBreahRunInLine7(void)
{
	BreathModeMonitorWithPerkey();      // compare Perkey and LBar mode state

	if (b9UnSyncMatch)                  // at unsync mode equal perkey mode?
	{
		b10UnSyncMatchRun = 1;           // unsync running line 7
		Led_Sync_Speed = 2;             // line 7 speed as 2*10ms = 20ms
		WithPerkeySync_Service();       // display line 7
		return TRUE;                    // runing line 7 control mode
	}
	else if (b10UnSyncMatchRun)
	{
		LED_Breath.Speed = UnSyncSpeed; // recovery the OGH config
		Breathing_1_Init();             // reset breathing effect
	}

	return FALSE;                       // running EC control mode
}       // UnSyncBreahRunInLine7()

/**
 * @brief Initializes the Breathing LED effect (Mode 1).
 *
 * This function sets up all necessary parameters and state variables for the breathing
 * LED effect to begin execution. It configures the breathing speed, color selection,
 * and initializes all counters and flags required for the effect cycle.
 *
 * @note This function should be called once before starting the breathing effect loop.
 *       It is typically called every 10ms as indicated by the timing comment.
 *
 * @details The initialization process includes:
 *          - Recording the original speed setting from LED_Breath.Speed
 *          - Setting up the breathing speed parameters
 *          - Initializing the stage to 0 (first color)
 *          - Setting color selection to 1 (gradually brighten mode)
 *          - Calculating total breathing steps
 *          - Selecting and validating the color theme
 *          - Resetting timing and loop counters
 *          - Setting the LED mode flag to breathing mode
 *
 * @return void
 */
void Breathing_1_Init(void)             // 10ms / 1
{
	//b10UnSyncMatchRun = 0;               // unsync running EC strategy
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
	b3WaitOne = 1;                     // default waiting one step or Double the color level
	bLoopCnt = 0;
	// Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode1_Breathing;
}

/**
 * @brief Breathing LED effect service routine, called every 10ms
 *
 * This function implements a breathing LED effect that gradually fades LEDs in and out.
 * It runs at approximately 25fps (40ms intervals) and controls the RGB color intensity
 * of all LEDs to create a smooth breathing animation.
 *
 * The breathing cycle consists of two phases:
 * - Phase 0 (ColSel == 0): Gradually darken from full brightness to off
 * - Phase 1 (ColSel == 1): Gradually brighten from off to full brightness
 *
 * The function performs the following operations:
 * 1. Throttles execution to run at 25fps using Led_Main_TimeBase
 * 2. Handles dark pending time delays between breathing cycles
 * 3. Calculates total breathing steps and processes current step
 * 4. Updates LED color based on current breathing phase and step count
 * 5. Applies calculated RGB values to all LEDs via LED_Array_Table
 * 6. Triggers LED driver update via PreLaunchLedDriver()
 *
 * @note This function should be called every 10ms from a timer interrupt or main loop
 * @note Uses global variables: LED_Breath, wBreathCnt, wTotalCnt, bLoopCnt, DarkPendingTime
 * @note Color transitions use linear interpolation based on step count
 *
 */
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
