/*
 * Copyright (c) Quanta Computer Inc. All rights reserved.
 *
 * This file contains the implementation of keyboard LED color cycle effects.
 * It provides functionality for smooth color transitions and cycling patterns
 * across multiple LED zones with configurable speed and color schemes.
 *
 * For more details, please contact Quanta Computer Inc.
 */
#include "..\include.h"

#if (HP_4ZONE_ANIMATION_26C1)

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

/**
 * @brief Initializes the color cycle pattern for LED zones based on user settings or theme selection.
 *
 * This function configures the LED color pattern for up to 4 LED zones. It supports two main modes:
 * 1. Custom color mode: Uses user-defined colors from WmiLightZone or omem_custom arrays
 * 2. Theme mode: Uses predefined color patterns from Dojo_Color_code array
 *
 * Custom Mode Behavior:
 * - If custom advance is enabled, copies RGB values directly from WmiLightZone to LedZone
 * - Otherwise, copies 1-4 custom colors from omem_custom based on configuration flags,
 *   and sets remaining zones to black (0,0,0)
 *
 * Theme Mode Behavior:
 * - Selects one of three predefined themes: Volcano, Forest (Jungle), or Ocean
 * - Copies the theme's color pattern to the first 3 LED zones
 * - Sets the 4th zone to black (0,0,0)
 *
 * @note Modifies global LedZone array with RGB values for each zone
 * @note Uses LED_Cycle parameter to determine configuration mode and settings
 * @note Each LED zone contains bRed, bGreen, and bBlue components (3 bytes per zone)
 */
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

/**
 * @brief Configures the color cycle speed based on the current LED_Cycle.Speed setting.
 *
 * This function translates the OGH speed enumeration values into actual speed constants
 * that determine how many steps are taken in the color cycle animation. The speed affects
 * the transition rate through the color spectrum.
 *
 * Speed mappings:
 * - OGH_Speed_Slow (0): Sets speed to CColorCycleSpeedSlow (2) for ~128 color steps
 * - OGH_Speed_Medium (1): Sets speed to CColorCycleSpeedMedium (4) for ~64 color steps
 * - OGH_Speed_Fast (2): Sets speed to CColorCycleSpeedFast (8) for ~32 color steps
 * - Default: Falls back to medium speed for any unrecognized value
 *
 * @note The function modifies the global LED_Cycle.Speed variable in-place.
 * @note Higher speed values result in fewer steps and faster color transitions.
 */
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

/**
 * @brief Changes the color cycle pattern to the next available non-zero color.
 *
 * This function iterates through up to 3 color patterns to find the next valid
 * (non-zero) RGB color configuration. It updates the LED_Cycle.Duration index
 * in a circular manner (0-3) and sets the LED_Cycle.Color to the selected pattern.
 *
 * @note The function checks a maximum of 3 patterns before settling on one.
 * @note Duration index wraps around using modulo 4 (values 0-3).
 * @note A valid pattern is one where at least one RGB component is non-zero.
 * @note If no valid pattern is found within 3 iterations, uses the last checked pattern.
 *
 * @param None
 * @return None
 *
 * @pre LedZone array must be initialized with color patterns
 * @post LED_Cycle.Duration is updated to next pattern index
 * @post LED_Cycle.Color contains RGB values from selected LedZone pattern
 */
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

/**
 * @brief Calculates the total number of steps for a color cycle animation.
 *
 * This function determines the total step count based on the current cycle speed
 * and whether single custom colors are being used. The step count controls the
 * duration and smoothness of the color transition.
 *
 * @return WORD The total number of steps for the current color cycle configuration.
 *              - For slow speed: Returns sum of ColorTiming[index][0] and ColorTiming[index][3]
 *              - For medium speed: Returns ColorTiming[index][1]
 *              - For fast speed: Returns ColorTiming[index][2]
 *              where index is 1 if single custom colors are used, otherwise 0.
 *
 * @note The function uses LED_Cycle.Speed to determine which timing values to use.
 */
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

/**
 * @brief Adjusts a color value from current to target based on cycle steps
 *
 * This function calculates an intermediate color value between a current color
 * and a target color, based on the current step in the LED cycle animation.
 * The interpolation speed depends on the configured cycle speed setting.
 *
 * @param bCurColor The current color value (0-255)
 * @param bTagetColor The target color value to transition towards (0-255)
 *
 * @return BYTE The adjusted color value interpolated between current and target
 *
 * @note When speed is set to CColorCycleSpeedSlow, the total steps are fixed at 254
 * @note Uses global variables: LedCycleSteps, LedTempSteps, LED_Cycle.Speed
 * @note The interpolation is linear between current and target values
 */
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

/**
 * @brief Finds the next non-zero color pattern in the LED zone cycle.
 *
 * This function searches for the next valid color pattern by iterating through
 * up to 3 subsequent stages in the LedZone array. A valid pattern is one where
 * at least one of the RGB components (Red, Green, or Blue) is non-zero.
 *
 * The function uses modulo arithmetic to wrap around after 4 color patterns,
 * ensuring the stage index stays within valid bounds (0-3).
 *
 * @param bStage The current stage index in the color cycle (0-3).
 *
 * @note The function modifies global variables ITempB01, ITempB02, and ITempB03
 *       to store the RGB values of the found pattern.
 * @note If no valid pattern is found after checking 3 stages, the function
 *       returns the color values at the last checked stage.
 *
 * @globals ITempB01 Set to the red component of the next pattern
 * @globals ITempB02 Set to the green component of the next pattern
 * @globals ITempB03 Set to the blue component of the next pattern
 * @globals LedZone Array containing LED color patterns with bRed, bGreen, and bBlue members
 */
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

/**
 * @brief Adjusts the color pattern for the LED color cycle effect.
 *
 * This function retrieves the next color pattern in the cycle based on the current
 * duration and gradually adjusts the current RGB color values towards the target
 * color values. The adjustment is performed independently for each color channel
 * (Red, Green, Blue) using a gradual transition algorithm.
 *
 * @note The function modifies the global variables ITempB01, ITempB02, and ITempB03
 *       which represent the current RGB color state.
 * @note Depends on LED_Cycle structure containing Duration and Color (bRed, bGreen, bBlue).
 *
 */
void GetColorCycleAdjustPattern()
{
	GetNextCyclePattern(LED_Cycle.Duration);                        // get the next pattern color
	ITempB01 = AdjustmentColor(LED_Cycle.Color.bRed, ITempB01);     // Red, The current color tends to move to the next color
	ITempB02 = AdjustmentColor(LED_Cycle.Color.bGreen, ITempB02);   // Green, The current color tends to move to the next color
	ITempB03 = AdjustmentColor(LED_Cycle.Color.bBlue, ITempB03);    // Blue, The current color tends to move to the next color
}

/**
 * @brief Processes a single step of the color cycle LED effect
 *
 * This function manages the progression of color cycling animation based on the configured
 * speed setting. It calculates timing offsets and determines whether to advance to the
 * next animation step or maintain the current state.
 *
 * The function handles three speed modes:
 * - Slow: 5760ms per key cycle (144 steps at 40ms polling)
 * - Medium: 3840ms per key cycle (96 steps at 40ms polling)
 * - Fast: 1920ms per key cycle (48 steps at 40ms polling)
 *
 * For cases where total steps are less than per-key timing steps, the function extends
 * fade in/out timing for the light bar and may pause progression for one cycle.
 *
 * @return TRUE if the color cycle should advance to the next step
 * @return FALSE if the current step should be maintained for one more cycle
 *
 * @note Uses global variables: LED_Cycle.Speed, LedTempSteps, LedCycleSteps,
 *       ITempB06, b3WaitOne, ColorTiming
 * @note Modifies: LedCycleSteps (incremented), b3WaitOne (reset to 1), ITempB06 (timing offset)
 */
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

			if (b3WaitOne && LedCycleSteps < (LedTempSteps - OFFSET) && LedCycleSteps > (LedTempSteps - ITempB06 - OFFSET))
			{
				b3WaitOne = 0;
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

			if (b3WaitOne && LedCycleSteps < (LedTempSteps - OFFSET) && LedCycleSteps > (LedTempSteps - ITempB06 - OFFSET))
			{
				b3WaitOne = 0;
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

			if (b3WaitOne && LedCycleSteps < (LedTempSteps - OFFSET) && LedCycleSteps > (LedTempSteps - ITempB06 - OFFSET))
			{
				b3WaitOne = 0;
				return FALSE;                       // keep step one times
			}
		}

		break;

	default:
		break;
	}

	LedCycleSteps++;                           // up counter by 1
	b3WaitOne = 1;                             // default need wait
	return TRUE;
}

/**
 * @brief Monitors and synchronizes Color Cycle mode between per-key lighting and light bar
 *
 * This function checks if the current lighting effect is Per-key Color Cycling mode and
 * verifies whether the per-key theme and speed settings match the light bar (UnSync) settings.
 * When both theme and speed match, it sets the b9UnSyncMatch flag to TRUE to indicate
 * synchronization compatibility.
 *
 * @note The function initializes b9UnSyncMatch to FALSE at the start
 *
 * Supported theme matching:
 * - Perkey_Theme_Voicano (2): Matches with Volcano theme using IsThemeVolcano()
 * - Perkey_Theme_Jungle (3): Matches with Forest theme using IsThemeForest()
 * - Perkey_Theme_Ocean (4): Matches with Ocean theme using IsThemeOcean()
 *
 * Themes without synchronization support:
 * - Perkey_Custom_Single (0): Custom single color mode
 * - Perkey_Custom_Mutil (1): Custom multi-color mode
 * - Perkey_Theme_Galaxxy (5): Galaxy theme mode
 *
 * @pre OGH_LightingEffect must be set to a valid lighting effect mode
 * @pre OGH_ShowMode must be set to a valid theme mode
 *
 */
void CCcyleModeMonitorWithPerkey(void)
{
	b9UnSyncMatch = FALSE;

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
				b9UnSyncMatch = TRUE;    // theme and speed the same , set match config
			}

			break;

		case Perkey_Theme_Jungle:   // 3: theme jungle
			if (IsThemeForest(LED_Cycle) && OGH_Speed == UnSyncSpeed)   // perkey speed compare with LBar speed
			{
				b9UnSyncMatch = TRUE;    // theme and speed the same , set match config
			}

			break;

		case Perkey_Theme_Ocean:    // 4: theme ocean
			if (IsThemeOcean(LED_Cycle) && OGH_Speed == UnSyncSpeed)   // perkey speed compare with LBar speed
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
 * @brief Handles unsynchronized color cycle running in Line 7 mode.
 *
 * This function monitors and manages the color cycle effect when operating in
 * unsynchronized mode with per-key lighting. It coordinates between per-key
 * and light bar modes, adjusting speed and display settings accordingly.
 *
 * @return BYTE Returns TRUE if Line 7 control mode is active and running,
 *              FALSE if EC (Embedded Controller) control mode is running.
 *
 * @note When unsync mode matches per-key mode (b9UnSyncMatch):
 *       - Sets b10UnSyncMatchRun flag to indicate Line 7 is running
 *       - Configures Led_Sync_Speed to 2 (20ms timing: 2*10ms)
 *       - Activates synchronized per-key display service
 *
 * @note When exiting unsync match mode (b10UnSyncMatchRun previously set):
 *       - Restores LED_Cycle.Speed from UnSyncSpeed configuration
 *       - Reinitializes the breathing effect via Color_Cycle_2_Init()
 *
 */
BYTE UnSyncCCycleRunInLine7(void)
{
	CCcyleModeMonitorWithPerkey();      // compare Perkey and LBar mode state

	if (b9UnSyncMatch)                  // at unsync mode equal perkey mode?
	{
		b10UnSyncMatchRun = 1;           // unsync running line 7
		Led_Sync_Speed = 2;             // line 7 speed as 2*10ms = 20ms
		WithPerkeySync_Service();       // display line 7
		return TRUE;                    // runing line 7 control mode
	}
	else if (b10UnSyncMatchRun)
	{
		LED_Cycle.Speed = UnSyncSpeed;  // recovery the OGH config
		Color_Cycle_2_Init();           // reset breathing effect
	}

	return FALSE;                       // running EC control mode
}       // UnSyncBreahRunInLine7()

/**
 * @brief Initializes the Color Cycle 2 LED effect mode.
 *
 * This function sets up the color cycle animation for LED lighting effects.
 * It configures the animation speed, initializes color patterns, and sets
 * the starting color values for the LED zones.
 *
 * The function performs the following operations:
 * - Resets the unsynchronized match run flag
 * - Records the configured speed from OGH (OMEN Gaming Hub)
 * - Monitors breath mode with per-key lighting support
 * - Initializes the color cycle pattern
 * - Configures the color cycle speed
 * - Sets the initial duration and cycle steps to zero
 * - Initializes RGB color values from the first LED zone
 * - Resets the loop counter
 * - Sets the LED mode flag to Color Cycle mode (Mode 2)
 *
 * @note This function should be called before starting the Color Cycle 2 effect.
 */
void Color_Cycle_2_Init(void) // 2
{
	b10UnSyncMatchRun = 0;               // unsync running EC strategy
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

/**
 * @brief Service routine for Color Cycle 2 LED effect, called every 10ms.
 *
 * This function manages the color cycling animation for LED effects. It handles:
 * - Frame rate control (25fps for single custom colors, 50fps for multi-color)
 * - Color cycle step progression
 * - Pattern transitions when a cycle completes
 * - RGB color value calculations and adjustments
 * - Distribution of RGB values to all LED channels
 *
 * The function operates in two modes:
 * - Single custom color mode: Updates every 40ms (i=4) with breathing effect
 * - Multi-color mode: Updates every 20ms (i=2) for smooth transitions
 *
 * @note This function should be called from a 10ms timer interrupt or task.
 * @note Requires Led_Main_TimeBase, LedCycleSteps, and related LED state variables
 *       to be properly initialized before use.
 *
 */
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
