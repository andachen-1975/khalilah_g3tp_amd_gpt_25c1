/*
 * Copyright (c) Quanta Computer Inc. All rights reserved.
 *
 * LED Shift/Swipe Effect Implementation
 *
 * This file contains the implementation of keyboard backlight shift effects,
 * including swipe animations with configurable speed, direction, and color patterns.
 * Supports 4-zone keyboard layouts with multiple animation modes such as:
 * - Horizontal shifts (left/right)
 * - Fade transitions (in/out)
 * - Synchronized per-key lighting effects
 *
 * For more details on keyboard backlight effects, please refer to
 * Quanta Computer Inc. technical documentation.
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

const BYTE Shift_ShiftPattern[][4]=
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

const BYTE Shift_FadePattern4Zone[][4]=
{
	/* for 4zone keyboard used only */
	// LED1,LED2,LED3,LED4
	{ 00,  00,  00,  00},
	{ 01,  00,  01,  01},
	{ 01,  01,  01,  01},
	{ 01,  01,  01,  01},
	{ 00,  01,  00,  00},
	{ 00,  00,  00,  00}
};

const BYTE Shift_FadePattern[][4]=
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

const BYTE SwipePattern[7][2][3] =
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
void Init_Swipe_Pattern(void)
{
	BYTE    i;
	BYTE   *desPtr, *pSrc;

	if (IsCustomAdvance(LED_Swipe))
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
		if (LED_Swipe.Theme > 6)
		{
			LED_Swipe.Theme = 0;
		}

		Led_Pntr = &SwipePattern[LED_Swipe.Theme][0][0];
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
void Setup_Swipe_Speed(void)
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
void SwipeDirectionChangeInit(void)
{
	switch (LED_Shift.Direct)               // new direction
	{
	case _Shift_To_Right:
		SwipeLen = sizeof(Shift_ShiftPattern)/4;
		LED_Shift.Step = 0;
		break;

	case _Shift_To_Left:
		SwipeLen = sizeof(Shift_ShiftPattern)/4;
		LED_Shift.Step = SwipeLen;
		break;

	case _Shift_FadeIn:
		SwipeLen = sizeof(Shift_FadePattern)/4;
		LED_Shift.Step = 0;
		break;

	case _Shift_FadeOut:
		SwipeLen = sizeof(Shift_FadePattern)/4;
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
void CorrectoinSwipeSpeed()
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
void SwipeStepControl(void)
{
	bEffect_Speed = LED_Shift.Speed;

	switch (LED_Shift.Direct)               // new direction
	{
	case _Shift_To_Right:
	case _Shift_FadeIn:
		LED_Shift.Step++;

		if (LED_Shift.Step >= SwipeLen)
		{
			CorrectoinSwipeSpeed();     // for Correction 40ms per loop
			LED_Shift.Step = 0;
		}

		break;

	case _Shift_To_Left:
	case _Shift_FadeOut:
		if (LED_Shift.Step == 0)
		{
			LED_Shift.Step = SwipeLen-1;
			CorrectoinSwipeSpeed();     // for Correction 40ms per loop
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
BYTE GetSwipePattern(BYTE bZone)
{
	switch (LED_Shift.Direct)               // new direction
	{
	case _Shift_To_Right:
	case _Shift_To_Left:
		return Shift_ShiftPattern[LED_Shift.Step][bZone];

	case _Shift_FadeIn:
	case _Shift_FadeOut:
#if perkey_sync
		if (RGB_KB_DET_ID == KBD_IS_4Zone)
		{
			return Shift_FadePattern4Zone[LED_Shift.Step][bZone];    // 4zone keyboard
		}
		else
		{
			return Shift_FadePattern[LED_Shift.Step][bZone];    // lightbar
		}

#else
		return Shift_FadePattern4Zone[LED_Shift.Step][bZone];    // 4zone keyboard
#endif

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
 * @brief Monitors and validates synchronization conditions between per-key swipe mode and light bar
 *
 * This function determines whether the per-key lighting effect should be synchronized with
 * the light bar by checking multiple conditions in sequence:
 *
 * 1. Verifies the lighting effect is set to per-key swipe mode
 * 2. Checks if the speed matches the unsynchronized speed setting
 * 3. Validates that the direction (left-to-right or right-to-left) matches between
 *    per-key mode and LED shift direction
 * 4. Ensures the two pattern colors (Color_1 and Color_2) are different to allow synchronization
 *
 * The function sets the global flag b9UnSyncMatch to TRUE if all conditions are met,
 * indicating that the per-key effect should sync with the light bar. The flag is set to
 * FALSE if any condition fails or if both colors are identical.
 *
 * @note Modifies global variable b9UnSyncMatch
 * @note Depends on global variables: OGH_LightingEffect, OGH_Speed, OGH_Direction,
 *       OGH_Color_1, OGH_Color_2, LED_Shift.Direct
 */
void SwipeModeMonitorWithPerkey(void)
{
	b9UnSyncMatch = FALSE;

	// step 1: effect mode check
	if (OGH_LightingEffect == Perkey_Swipe)  // perkey animation mode
	{
		// step 2: Speed check
		if (OGH_Speed == UnSyncSpeed)           // perkey speed compare with LBar speed
		{
			// step 3: direction check
			switch (OGH_Direction)              // prekey direction mode
			{
			case Perkey_Direct_Right:           // about 3, Left to right
				if (LED_Shift.Direct == _Shift_To_Right)     // 1
				{
					b9UnSyncMatch = TRUE;
				}

				break;

			case Perkey_Direct_Left:            // about 2, right to left
				if (LED_Shift.Direct == _Shift_To_Left)      // 2
				{
					b9UnSyncMatch = TRUE;
				}

				break;

			default:
				break;
			}

			// Step 4: check two pattern color is the same or not
			if (b9UnSyncMatch)  // all config is the same to check perkey backgorund and foreground RGB
			{
				if (OGH_Color_1[0] == OGH_Color_2[0] &&     // check Perkey color1 and color2 of red
						OGH_Color_1[1] == OGH_Color_2[1] &&     // check Perkey color1 and color2 of Green
						OGH_Color_1[2] == OGH_Color_2[2])       // check Perkey color1 and color2 of Blue
				{
					b9UnSyncMatch = FALSE;                  // both color are the same, don't sync
				}
			}
		}
	}
}

/**
 * @brief Executes unsynchronized swipe animation for line 7 LEDs.
 *
 * This function handles the unsynchronized swipe effect for a specific line (line 7) of LEDs.
 * It monitors the per-key mode state and updates LED colors based on the swipe animation pattern.
 *
 * @return TRUE if the function is handling the animation in unsync mode (line 7 control),
 *         FALSE if control should fall back to EC control mode.
 *
 * @details The function performs the following operations:
 *          - Monitors per-key and light bar mode synchronization state
 *          - Updates LED colors at 40ms intervals (every 4th time base tick)
 *          - Compares current per-key colors against OGH_Color_1 to determine
 *            whether to apply foreground (LED_Shift.Color) or background (SwipeBackGround) colors
 *          - Writes color data to LED driver IC data buffer
 *          - If unsync mode ends, recovers speed settings and reinitializes shift mode
 *
 * @note This function relies on global state variables:
 *       - b9UnSyncMatch: Indicates if unsync mode matches per-key mode
 *       - b10UnSyncMatchRun: Indicates if unsync is currently running for line 7
 *       - Led_Main_TimeBase: Timer for animation updates
 */
BYTE UnSyncSwipeRunInLine7(void)
{
	BYTE i;
	SwipeModeMonitorWithPerkey();       // compare Perkey and LBar mode state

	if (b9UnSyncMatch)                  // at unsync mode equal perkey mode?
	{
		b10UnSyncMatchRun = 1;           // unsync running line 7

		if (Led_Main_TimeBase % 4)
		{
			return TRUE;    // 40ms update once,other time return.
		}

#if perkey_sync
		Perkey_GetVirtualKey7Row();
#endif

		for (i=0; i<4; i++)
		{
			if (OGH_Color_1[0] == LedZone[i].bRed   &&      // check Perkey color1 of red
					OGH_Color_1[1] == LedZone[i].bGreen &&      // check Perkey color1 of Green
					OGH_Color_1[2] == LedZone[i].bBlue)        // check Perkey color1 of Blue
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
		return TRUE;                    // runing line 7 control mode
	}
	else if (b10UnSyncMatchRun)
	{
		LED_Shift.Speed = UnSyncSpeed;  // recovery the OGH speed config
		Shift_4_Init(_Shift_Shift);     // unsync running EC strategy
	}

	return FALSE;                       // running EC control mode
}

/**
 * @brief Initializes the Shift Mode 4 LED effect (Swipe pattern).
 *
 * This function sets up the initial state for the Shift/Swipe LED animation effect,
 * including color configuration, speed settings, direction, and pattern initialization.
 * The effect runs at a 10ms/4 time base.
 *
 * @param Pattern_No The pattern number to initialize (currently unused in function body)
 *
 * @details The function performs the following initialization steps:
 *          - Disables unsynchronized EC strategy running
 *          - Records the current LED shift speed
 *          - Initializes swipe mode monitoring for per-key configuration
 *          - Sets up swipe pattern and speed based on OGH/App settings
 *          - Configures foreground color from LedZone[0] (RGB values)
 *          - Configures background color from LedZone[1] (RGB values)
 *          - Resets old direction tracker and loop counter
 *          - Calculates swipe length from pattern array
 *          - Sets initial step position based on direction:
 *            * Right direction: starts at step 0
 *            * Left direction (or default): starts at SwipeLen
 *          - Configures LED timing and mode flags
 *
 * @note If direction is 0, it defaults to _Shift_To_Left
 * @note Sets LED_Mode_Flag to _Def_Mode4_Swipe upon completion
 */
void Shift_4_Init(BYTE Pattern_No)      // 10ms / 4
{
	b10UnSyncMatchRun = 0;                   // unsync running EC strategy
	UnSyncSpeed = LED_Shift.Speed;          // to record speed
	SwipeModeMonitorWithPerkey();           //
	Init_Swipe_Pattern();                               // Temporarily replaces WMI
	Setup_Swipe_Speed();                                // speed setup by OGH / App
	LED_Shift.Color.bRed = LedZone[0].bRed;             // for foreground of red
	LED_Shift.Color.bGreen = LedZone[0].bGreen;		    // for foreground of Green
	LED_Shift.Color.bBlue = LedZone[0].bBlue;           // for foreground of Blue
	SwipeBackGround.bRed = LedZone[1].bRed;             // for background of red
	SwipeBackGround.bGreen = LedZone[1].bGreen;         // for background of Green
	SwipeBackGround.bBlue = LedZone[1].bBlue;           // for background of Blue
	LED_Shift.SwipeOldDir = 99;
	bLoopCnt = 0;
	SwipeLen = sizeof(Shift_ShiftPattern)/4;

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
	// Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode4_Swipe;
}

/**
 * @brief Swipe LED effect service handler for 4-zone keyboard layout
 *
 * This function implements a swipe/shift animation effect across LED zones.
 * It controls the LED color transitions based on the swipe direction and speed,
 * creating a moving pattern effect across the keyboard zones.
 *
 * @param Pattern_No Pattern number identifier (currently unused in function body)
 *
 * @details
 * - Runs at 10ms / 4 time base
 * - Checks for unsynchronized swipe in line7 mode and returns early if needed
 * - Controls timing based on bEffect_Speed and Led_Main_TimeBase
 * - Detects direction changes and reinitializes swipe parameters accordingly
 * - Applies acceleration timing when direction changes
 * - Updates all LED zones (_ALL_LEDs) with either:
 *   - Foreground color (LED_Shift.Color) for active swipe pattern
 *   - Background color (SwipeBackGround) for inactive areas
 * - Special handling for 4-zone keyboard: last LED zone uses pattern from zone 2
 * - Launches LED driver with updated data after processing
 *
 * @note Function returns early if timing conditions are not met or if line7 mode is active
 */
void Shift_4_Service(BYTE Pattern_No)       // swipe        // 10ms / 4
{
	BYTE i,j;
	//WORD Calculate_BR;

	if (UnSyncSwipeRunInLine7()) { return; }    // if need display at line7 mode, return;

	if (Led_Main_TimeBase % bEffect_Speed)
	{
		return;
	}

	Led_Main_TimeBase = 0;

	if (LED_Shift.Direct != LED_Shift.SwipeOldDir)          // direction change?
	{
		LED_Shift.SwipeOldDir = LED_Shift.Direct;           // backup last direction
		SwipeDirectionChangeInit();
		Led_Main_TimeBase = bEffect_Speed - 2;              // Acceleration starts displaying time
		return;
	}

	SwipeStepControl();

	for (i=0; i<_ALL_LEDs; i++)					//PWM0 ~ PWM14
	{
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = 0x00; //R
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = 0x00; //G
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = 0x00; //B
		j = GetSwipePattern(i);
		//if (RGB_KB_DET_ID == KBD_IS_4Zone)
		{
			// overwrite zone number for 4zone
			if (i == (_ALL_LEDs-1))
				//((LED_Shift.Direct == _Shift_To_Left) || (LED_Shift.Direct == _Shift_To_Right)))
			{
				j = GetSwipePattern(2);
			}
		}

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

#undef LED_Swipe            // LED_Shift               // 0x0118 ~ 0x011F
#undef SwipeBackGround      // LedPattern[0]           // 0x0180 ~ 0x0182
#undef SwipeOldDir          // Duration                // 0x011D = 0x0118 + 5
#undef SwipeLen             // xbBIOS_Direct           // 0x0147

#endif
