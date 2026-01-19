/*
 * *****************************************************************************
 * Copyright (c) [Year] Quanta Computer Inc.
 * All rights reserved.
 *
 * This software contains confidential information of Quanta Computer Inc.
 * The software may not be copied and the information contained herein may not
 * be used or disclosed except with the written permission of Quanta Computer Inc.
 *
 * Module Name: LED_Effect_WAVE.C
 *
 * Abstract:
 *     Keyboard backlight wave effect implementation
 *     Provides wave animation effects for HP 4-zone LED keyboard backlight
 *     including:
 *     - Multiple wave directions (Left, Right, FadeIn, FadeOut, Up, Down)
 *     - Theme support (Volcano, Forest, Ocean, Starry)
 *     - Custom color patterns
 *     - Variable speed control (Slow, Medium, Fast)
 *     - Per-key synchronization support
 *
 * *****************************************************************************
 */
#include "..\include.h"

#if (HP_4ZONE_ANIMATION_26C1)

#define LED_Swipe           LED_Shift               // 0x0118 ~ 0x011F
// sLED_ZONE   Color;          // 0-2   , 0x0118~0x011A
// BYTE        Speed;          // 3     , 0x0011B
// BYTE        Step;           // 4     , 0x0011C
// BYTE        Duration;       // 5     , 0x0011D
// BYTE        Theme;          // 6     , 0x0011E
// BYTE        Direct;         // 7     , 0x0011F
#define SwipeBackGround     LedPattern[0]           // 0x0180 ~ 0x0182
#define SwipeOldDir         Duration                // 0x011D = 0x0118 + 5
#define SwipeLen            xbBIOS_Direct           // 0x0147

#define _ShiftTable_Max	10

// FW 19
// #define CSwipeSpeedSlow             180-1
// #define CSwipeSpeedMedium           120-1
// #define CSwipeSpeedFast             60-1
// FW 20
// #define CSwipeSpeedSlow             141
// #define CSwipeSpeedMedium           97
// #define CSwipeSpeedFast             52
// FW 21
#define CSwipeSpeedSlow             145//150
#define CSwipeSpeedMedium           102//105
#define CSwipeSpeedFast             58//55

const BYTE Diag_ShiftPattern[][4]=
{
	// LED1,LED2,LED3,LED4
	{ 01,  01,  01,  00},
	{ 01,  01,  01,  01},
	{ 00,  01,  01,  01},
	{ 00,  00,  01,  01},
	{ 00,  00,  00,  01},
	{ 00,  00,  00,  00},
	{ 01,  00,  00,  00},
	{ 01,  01,  00,  00},
};

const BYTE Diag_FadePattern4Zone[][4]=
{
	/* for 4zone keyboard used only */
	// LED1,LED2,LED3,LED4
	{ 00,  00,  00,  00},
	{ 01,  01,  00,  01},
	{ 01,  01,  01,  01},
	{ 01,  01,  01,  01},
	{ 00,  00,  01,  00},
	{ 00,  00,  00,  00}
};

const BYTE Diag_Shift_FadePattern[][4]=
{
	/* for 4zone keyboard used only */
	// LED1,LED2,LED3,LED4
	{ 00,  00,  00,  00},
	{ 01,  00,  00,  01},
	{ 01,  01,  01,  01},
	{ 01,  01,  01,  01},
	{ 00,  01,  01,  00},
	{ 00,  00,  00,  00}
};

const BYTE DiagPattern[7][2][3] =
{
	// Color1(Background)   Color2(foreground)
	{ {0xFE, 0x00, 0x00}, {0xFE, 0xFE, 0xFE} },     //
	{ {0xEB, 0x00, 0xDB}, {0x00, 0xEB, 0x17} },     //
	{ {0xFA, 0x0F, 0xD3}, {0x36, 0xFA, 0x0F} },      //
	{ {0xEA, 0x00, 0x2A}, {0x0F, 0x36, 0xFA} },     //
	{ {0xFA, 0xAC, 0x0F}, {0xFA, 0x0F, 0xE7} },     //
	{ {0xBF, 0x0F, 0xFA}, {0x84, 0xFA, 0x0F} },      //
	{ {0x0F, 0xFA, 0xD3}, {0x0F, 0x36, 0xFA} }      //
};

/**
 * @brief Initializes the LED swipe pattern configuration.
 *
 * This function sets up the color pattern for LED zones used in swipe effects.
 * It operates in two modes:
 *
 * 1. Custom Advance Mode: If LED_Swipe has custom advance settings enabled,
 *    copies RGB color data directly from WmiLightZone to LedZone (12 bytes total
 *    for 4 zones × 3 color components).
 *
 * 2. Preset Theme Mode: If custom advance is disabled, selects a predefined
 *    theme pattern from SwipePattern array. The theme index is validated
 *    (max 6) and only the first 2 zones (6 bytes) are copied from the pattern,
 *    while zones 3-4 are cleared to zero.
 *
 * @note Operates on global variables: LED_Swipe, LedZone, WmiLightZone,
 *       SwipePattern, and Led_Pntr
 * @note Assumes 4 LED zones with 3 color components (RGB) each
 */
void Init_Diag_Pattern(void)
{
	UINT8 i;
	UINT8 *desPtr;

	if (IsCustomAdvance(LED_Swipe))
	{
		OGH_RGB_Conversion();
	}
	else
	{
		if (LED_Swipe.Theme > 6)
		{
			LED_Swipe.Theme = 0;
		}

		Led_Pntr = &DiagPattern[LED_Swipe.Theme][0][0];
		desPtr = (BYTE*)&LedZone[0];                               // get Led_Zone pattern buffer address

		for (i=0; i<4*3; i++)                               // only two set color(foreground/background)
		{
			if (i < 2*3)
			{
				*desPtr++ = *Led_Pntr++;    // only two set color(foreground/background)
			}
			else
			{
				*desPtr++ = 0;    //
			}
		}
	}
}

/**
 * @brief Sets up the swipe animation speed based on the configured LED shift speed.
 *
 * This function converts the abstract speed setting (slow/medium/fast) stored in
 * LED_Shift.Speed into a concrete timing value used for the swipe effect animation.
 * The resulting speed is stored back into LED_Shift.Speed and copied to bEffect_Speed.
 *
 * Speed mappings:
 * - OGH_Speed_Slow (0)   -> CSwipeSpeedSlow
 * - OGH_Speed_Medium (1) -> CSwipeSpeedMedium
 * - OGH_Speed_Fast (2)   -> CSwipeSpeedFast
 * - Default/other values -> CSwipeSpeedMedium
 *
 * @note This function modifies the global LED_Shift.Speed and bEffect_Speed variables.
 * @note Invalid speed values default to medium speed.
 */
void Setup_Diag_Speed(void)
{
	switch (LED_Shift.Speed)
	{
	case OGH_Speed_Slow:        // 0: slow speed
		LED_Shift.Speed = CSwipeSpeedSlow;
		break;

	case OGH_Speed_Medium:      // 1: middle speed
		LED_Shift.Speed = CSwipeSpeedMedium;
		break;

	case OGH_Speed_Fast:        // 2: slow speed
		LED_Shift.Speed = CSwipeSpeedFast;
		break;

	default:
		LED_Shift.Speed = CSwipeSpeedMedium;    // other for middle speed
	}

	bEffect_Speed = LED_Shift.Speed;
}

/**
 * @brief Initializes the swipe direction change parameters for LED effects.
 *
 * This function configures the swipe length and step position based on the current
 * direction specified in LED_Shift.Direct. It handles different directional animations
 * including horizontal shifts (left/right) and fade transitions (in/out).
 *
 * @details The function sets up:
 * - SwipeLen: The total length of the animation pattern
 * - LED_Shift.Step: The starting position in the animation sequence
 *
 * Supported directions:
 * - _Shift_To_Right: Initializes right shift animation from start
 * - _Shift_To_Left: Initializes left shift animation from end
 * - _Shift_FadeIn: Initializes fade-in animation from start
 * - _Shift_FadeOut: Initializes fade-out animation from end
 * - _Shift_Up: Currently not implemented
 * - _Shift_Down: Currently not implemented
 *
 * @note SwipeLen is calculated as array size divided by 4 (likely 32-bit element size)
 * @note Vertical directions (_Shift_Up, _Shift_Down) have no implementation yet
 */
void DiagDirectionChangeInit(void)
{
	switch (LED_Shift.Direct)               // new direction
	{
	case _Shift_To_Right:
		SwipeLen = sizeof(Diag_ShiftPattern)/4;
		LED_Shift.Step = 0;
		break;

	case _Shift_To_Left:
		SwipeLen = sizeof(Diag_ShiftPattern)/4;
		LED_Shift.Step = SwipeLen;
		break;

	case _Shift_FadeIn:
		SwipeLen = sizeof(Diag_FadePattern4Zone)/4;
		LED_Shift.Step = 0;
		break;

	case _Shift_FadeOut:
		SwipeLen = sizeof(Diag_FadePattern4Zone)/4;
		LED_Shift.Step = SwipeLen;
		break;

	case _Shift_Up:
		break;

	case _Shift_Down:
		break;

	default:
		break;
	}
}

/**
 * @brief Corrects the swipe speed effect based on the current LED shift speed setting.
 *
 * This function adjusts the effect speed by incrementing or decrementing bEffect_Speed
 * based on the current LED_Shift.Speed value and a loop counter. The adjustment pattern
 * varies depending on whether the loop count is divisible by 3.
 *
 * Speed adjustments:
 * - CSwipeSpeedSlow: Increases effect speed by 3 (when bLoopCnt % 3 != 0) or 2 (when bLoopCnt % 3 == 0)
 * - CSwipeSpeedMedium: Decreases effect speed by 2 (when bLoopCnt % 3 != 0) or 4 (when bLoopCnt % 3 == 0)
 * - CSwipeSpeedFast: Increases effect speed by 4 (when bLoopCnt % 3 != 0) or 5 (when bLoopCnt % 3 == 0)
 *
 * @note The function increments bLoopCnt on each call for timing calculations.
 * @note Speed correction is designed for a 20ms per loop timing.
 * @note Function name contains a typo: "Correctoin" should likely be "Correction".
 *
 */
void CorrectoinDiagSpeed()
{
	bLoopCnt++;

	switch (LED_Shift.Speed)
	{
	case CSwipeSpeedSlow:        // slow speed
		if (bLoopCnt % 3) { bEffect_Speed += 3; }//5;
		else { bEffect_Speed += 2; } //6;         // FW 20 for Correction 20ms per loop

		break;

	case CSwipeSpeedMedium:      // middle speed
		if (bLoopCnt % 3) { bEffect_Speed -= 2; }//1;
		else { bEffect_Speed -= 4; } //2;         // FW 20 for Correction 20ms per loop

		break;

	case CSwipeSpeedFast:        // fast speed
		if (bLoopCnt % 3) { bEffect_Speed += 4; }//2;
		else { bEffect_Speed += 5; } //1;         // FW 20 for Correction 20ms per loop

		break;
	}
}

/**
 * @brief Controls the step progression for LED swipe/shift effects
 *
 * This function manages the animation step counter for LED shift effects based on
 * the current direction setting. It updates the step position and handles wrapping
 * at boundaries while applying speed corrections.
 *
 * @note The function uses global variables:
 *       - bEffect_Speed: Updated with current LED shift speed
 *       - LED_Shift.Speed: Source speed value
 *       - LED_Shift.Direct: Current shift direction
 *       - LED_Shift.Step: Current animation step (modified by this function)
 *       - SwipeLen: Maximum length of the swipe animation
 *
 * Direction behaviors:
 * - _Shift_To_Right/_Shift_FadeIn: Increments step, wraps to 0 at SwipeLen
 * - _Shift_To_Left/_Shift_FadeOut: Decrements step, wraps to SwipeLen-1 at 0
 * - _Shift_Up/_Shift_Down: Currently not implemented (no operation)
 *
 * @remarks Calls CorrectoinSwipeSpeed() at wrap boundaries to maintain 40ms per loop timing
 */
void DiagStepControl(void)
{
	bEffect_Speed = LED_Shift.Speed;

	switch (LED_Shift.Direct)               // new direction
	{
	case _Shift_To_Right:
	case _Shift_FadeIn:
		LED_Shift.Step++;

		if (LED_Shift.Step >= SwipeLen)
		{
			CorrectoinDiagSpeed();     // for Correction 40ms per loop
			LED_Shift.Step = 0;
		}

		break;

	case _Shift_To_Left:
	case _Shift_FadeOut:
		if (LED_Shift.Step == 0)
		{
			LED_Shift.Step = SwipeLen-1;
			CorrectoinDiagSpeed();     // for Correction 40ms per loop
		}
		else
		{
			LED_Shift.Step--;
		}

		break;

	case _Shift_Up:
		break;

	case _Shift_Down:
		break;

	default:
		break;
	}
}

/**
 * @brief Retrieves the swipe pattern value for a specified zone based on the current shift direction and step.
 *
 * This function determines the appropriate LED pattern to apply to a given zone depending on the
 * current shift direction (stored in LED_Shift.Direct) and the current animation step (LED_Shift.Step).
 * It supports various shift directions including horizontal shifts (left/right), fade effects (in/out),
 * and vertical shifts (up/down).
 *
 * @param bZone The zone index for which to retrieve the pattern value.
 *
 * @return BYTE The pattern value for the specified zone. Returns 0 if the direction is not handled
 *              or not yet implemented (e.g., _Shift_Up, _Shift_Down).
 *
 * @note For fade effects, the function differentiates between 4-zone keyboards and lightbar configurations
 *       when perkey_sync is enabled, selecting the appropriate pattern table accordingly.
 * @note Some shift directions like _Shift_Up, _Shift_Down, _Shift_Center_Out, and _Shift_Out_Center
 *       are not fully implemented and will return 0.
 */
BYTE GetDiagPattern(BYTE bZone)
{
	switch (LED_Shift.Direct)               // new direction
	{
	case _Shift_To_Right:
	case _Shift_To_Left:
		return Diag_ShiftPattern[LED_Shift.Step][bZone];

	case _Shift_FadeIn:
	case _Shift_FadeOut:
		return Diag_FadePattern4Zone[LED_Shift.Step][bZone];    // 4zone keyboard

	case _Shift_Up:
		break;

	case _Shift_Down:
		break;

	//        case _Shift_Center_Out:
	//            return Shift_CenterPattern[LED_Shift.Step][bZone];
	//            break;
	//        case _Shift_Out_Center:
	//            return Shift_OutPattern[LED_Shift.Step][bZone];
	//            break;
	default:
		break;
	}

	return 0;
}

/**
 * @brief Initializes the Diagnostic Wave LED effect.
 *
 * This function sets up the initial state for the diagonal wave animation pattern.
 * It performs the following operations:
 * - Restores OGH LED settings for the wave effect.
 * - Records the unsynchronized speed from the `LED_Wave` structure.
 * - Sets up the specific wave speed via `SetupDiagWaveSpeed`.
 * - Resets the animation step, pattern index, and loop counters.
 * - Validates and sanitizes the wave direction (defualting to `_WAVE_to_Right` if invalid).
 * - Initializes direction-specific parameters via `DiagWaveDirectionChangeInit`.
 * - Updates the global `LED_Mode_Flag` to indicate the current mode is Diagnostic Wave.
 *
 * @note This function appears to be called on a 10ms interval or similar timer based on the inline comments.
 */
void DiagWaveInit(void)              // 10ms / 3
{
	//if (IS_MASK_CLEAR(u8HP_OGH_FLAG, HP_OGH_is_Existed))
	{
		OGH_LedSetting_Recovery(&LED_OGH_BK_Swipe, OGH_09_0B_DiagWave);
	}
	UnSyncSpeed = LED_Shift.Speed;          // to record speed
	Init_Diag_Pattern();                               // Temporarily replaces WMI
	Setup_Diag_Speed();                                // speed setup by OGH / App
	LED_Shift.Color.bRed = LedZone[0].bRed;             // for foreground of red
	LED_Shift.Color.bGreen = LedZone[0].bGreen;		    // for foreground of Green
	LED_Shift.Color.bBlue = LedZone[0].bBlue;           // for foreground of Blue
	SwipeBackGround.bRed = 0x00;            // for background of red
	SwipeBackGround.bGreen = 0x00;         // for background of Green
	SwipeBackGround.bBlue = 0x00;          // for background of Blue
	LED_Shift.SwipeOldDir = 99;
	bLoopCnt = 0;
	SwipeLen = sizeof(Diag_ShiftPattern)/4;

	if (LED_Shift.Direct == _Shift_To_Right)
	{
		LED_Shift.Step = 0;
	}
	else
	{
		if (LED_Shift.Direct == 0) { LED_Shift.Direct = _Shift_To_Left; }

		LED_Shift.Step = SwipeLen;
	}

	Led_Main_TimeBase = bEffect_Speed - 2;              // Acceleration starts displaying time
	LED_Mode_Flag = _Def_Mode_Diag_Wave;	/* set current mode flag */
}


/**
 * @brief Handles the diagnostic LED wave effect animation service.
 *
 * This function updates the state of the LED wave pattern animation. It manages the current step
 * and duration of the animation cycle. If the current step exceeds the maximum defined steps,
 * it advances the duration stage, potentially resetting the cycle and incrementing the loop count.
 *
 * The function iterates through all defined LED zones (`_ALL_LEDs`), calculates the color values
 * for each zone based on the current stage and custom wave methods, and updates the SMBus write
 * buffer (`SMB_LedD_WrDATA`) with the calculated Red, Green, and Blue values.
 *
 * Finally, it calls `PreLaunchLedDriver()` to prepare the driver IC with the updated data.
 *
 * @note This function appears to be scheduled periodically (e.g., every ~3.33ms based on the 10ms/3 comment).
 */
void DiagWaveService(void)              // 10ms / 3
{
	BYTE i,j;

	if (Led_Main_TimeBase % bEffect_Speed)
	{
		return;
	}

	Led_Main_TimeBase = 0;

	if (LED_Shift.Direct != LED_Shift.SwipeOldDir)          // direction change?
	{
		LED_Shift.SwipeOldDir = LED_Shift.Direct;           // backup last direction
		DiagDirectionChangeInit();
		Led_Main_TimeBase = bEffect_Speed - 2;              // Acceleration starts displaying time
		return;
	}

	DiagStepControl();

	for (i=0; i<_ALL_LEDs; i++)					//PWM0 ~ PWM14
	{
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = 0x00; //R
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = 0x00; //G
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = 0x00; //B
		j = GetDiagPattern(i);

		if (j)
		{
			// color 1, background
			SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = LED_Shift.Color.bRed; //R
			SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = LED_Shift.Color.bGreen; //G
			SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = LED_Shift.Color.bBlue; //B
		}
		else
		{
			// color 2, foreground
			SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = SwipeBackGround.bRed;
			SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = SwipeBackGround.bGreen;
			SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = SwipeBackGround.bBlue;
		}
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef WavePattern          // LedPattern      // 00180 ~ 0018E for temp LED buffer

#endif
