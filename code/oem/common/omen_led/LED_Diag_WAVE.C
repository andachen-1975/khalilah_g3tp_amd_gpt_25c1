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

/*
 * extern 		sLED_Wave      	LED_Wave;
 * sLED_ZONE   	Color;          // 0-2
 * BYTE        	Speed;          // 3
 * BYTE        	Step;           // 4
 * BYTE        	Duration;       // 5
 * BYTE        	Theme;          // 6
 * BYTE        	Direct;         // 7
 */

#define Wave_Debug_Type     	LED_Light_Bar  	/* 0: Normal(3-4zone wave), 1: 2-1 wave, 2: 2-2 wave. */
#define WavePattern         	LedPattern      /* temp LED buffer */

#define CDiagWave_Max_Stage             6       /* normal wave maximal stages */
#define CDiagWave_Max_3Zone_Stage       8       /* normal wave maximal stages */
#define CDiagWave_Max_Specical_Stage    12      /* for wave 2 zone animation show */

/**
 * @brief Configures the speed of the diagnostic wave LED effect.
 *
 * This function sets the speed of the LED wave effect based on the
 * current speed setting in the LED_Wave structure. It maps predefined
 * speed constants to internal speed values used for animation timing.
 *
 * The function supports three speed settings:
 * - OGH_Speed_Slow: Sets the wave speed to slow (value 2)
 * - OGH_Speed_Medium: Sets the wave speed to medium (value 3)
 * - OGH_Speed_Fast: Sets the wave speed to fast (value 6)
 *
 * If an unrecognized speed setting is encountered, the function defaults
 * to a medium speed (value 4).
 *
 * @note The function modifies the global LED_Wave.Speed variable.
 */
void SetupDiagWaveSpeed(void)
{
	switch (LED_Wave.Speed)
	{
	case OGH_Speed_Slow:        // 0: slow speed
		LED_Wave.Speed = _WAVE_SPEED_SLOW;      // 2
		break;

	case OGH_Speed_Medium:      // 1: middle speed
		LED_Wave.Speed = 3;    // 3
		break;

	case OGH_Speed_Fast:        // 2: quick speed
		LED_Wave.Speed = _WAVE_SPEED_Fast;      // 6
		break;

	default:
		LED_Wave.Speed = _WAVE_SPEED_Mid;      // 4
		break;
	}
}


/**
 * @brief Calculates the current LED wave stage for a specific zone based on the wave direction and duration.
 *
 * This function determines the current animation stage (an index from 0 to CDiagWave_Max_Stage-1)
 * for a given LED zone. It handles various wave directions including traversing right, left,
 * fading out (center-out), fading in (center-in), up, and down. The calculation relies on
 * the global `LED_Wave` structure state and the constant `CDiagWave_Max_Stage`.
 *
 * @param bZone The index of the LED zone for which to calculate the stage.
 *              Typically ranges from 0 to a defined maximum zone count.
 *
 * @return BYTE The calculated stage index (0 to 5) for the specified zone.
 *         Returns 0 if the wave direction is undefined.
 *
 * @note The function uses a global temporary variable `ITempB03` for calculation
 *       before returning it.
 */
BYTE GetDiagWaveLedStag(BYTE bZone)
{
	switch (LED_Wave.Direct)
	{
	case _WAVE_to_Right:
		ITempB03 = (LED_Wave.Duration + CDiagWave_Max_Stage - bZone) % CDiagWave_Max_Stage;    // only 0 ~ 5
		break;

	case _WAVE_to_Left:
		ITempB03 = (LED_Wave.Duration + CDiagWave_Max_Stage + bZone) % CDiagWave_Max_Stage;    // only 0 ~ 5
		break;

	case _WAVE_to_FadeOut:
		if (bZone<2)
		{
			ITempB03 = (LED_Wave.Duration + CDiagWave_Max_Stage + bZone) % CDiagWave_Max_Stage;    // only 0 ~ 5
		}
		else
		{
			ITempB03 = (LED_Wave.Duration + CDiagWave_Max_Stage-bZone+3) % CDiagWave_Max_Stage;    // only 0 ~ 5
		}

		break;

	case _WAVE_to_FadeIn:
		if (bZone<2)
		{
			ITempB03 = (LED_Wave.Duration + CDiagWave_Max_Stage - bZone) % CDiagWave_Max_Stage;    // only 0 ~ 5
		}
		else
		{
			ITempB03 = (LED_Wave.Duration +CDiagWave_Max_Stage +bZone-3) % CDiagWave_Max_Stage;    // only 0 ~ 5
		}

		break;

	case _WAVE_to_Up:
		ITempB03 = LED_Wave.Duration % CDiagWave_Max_Stage;
		break;

	case _WAVE_to_Down:
		ITempB03 = (5 - LED_Wave.Duration) % CDiagWave_Max_Stage;
		break;

	default:
		ITempB03 = 0;
		break;
	}

	return ITempB03;
}


/**
 * @brief Initializes the LED wave effect parameters based on the selected wave direction.
 *
 * This function configures the initial `Duration` property of the `LED_Wave` structure
 * according to the current direction (`_WAVE_to_Right`, `_WAVE_to_Left`, etc.).
 * It sets the starting phase/pattern offset for the wave animation.
 *
 * After setting the direction parameters, it iterates through all LEDs to:
 * 1. Determine the initial stage for each LED using `GetDiagWaveLedStag`.
 * 2. Reset the RGB color components in the `WavePattern` array to 0 (off).
 * 3. Clear the SMBus write data buffer (`SMB_LedD_WrDATA`) for the corresponding R, G, and B
 *    channels associated with each LED index.
 *
 * @note If an invalid direction is found in `LED_Wave.Direct`, it defaults to `_WAVE_to_Right`.
 */
void DiagWaveDirectionChangeInit(void)
{
	BYTE bb;

	switch (LED_Wave.Direct)
	{
	case _WAVE_to_Right:    		/* 5->0->1->2->3->4 */
		LED_Wave.Duration = 0;  	/* Custom, zone1 start at 1st pattern, from 0-4 */
		break;

	case _WAVE_to_Left:     		/* 2->1->0->5->4->3 */
		LED_Wave.Duration = 3;  	/* Custom, zone1 start at 4th pattern, from 0-4 */
		break;

	case _WAVE_to_FadeOut:
		LED_Wave.Duration = 5;   	/* zone1 start at 3rd pattern, only 0,1,2 */
		break;

	case _WAVE_to_FadeIn:
		LED_Wave.Duration = 0;   	/* zone1 start at 1st pattern, only 0,1,2 */
		break;

	case _WAVE_to_Up:
		LED_Wave.Duration =  0;		/* zone1 start at 0 pattern */
		break;

	case _WAVE_to_Down:
		LED_Wave.Duration =  5;     /* zone1 start at 6th pattern */
		break;

	default:
		LED_Wave.Direct = _WAVE_to_Right;
		LED_Wave.Duration =  3;                 /* zone1 start at 4th pattern */
		break;
	}

	for (bb=0; bb<_ALL_LEDs; bb++)						//PWM0 ~ PWM14
	{
		u8KBLED_Stage = GetDiagWaveLedStag(bb);
		WavePattern[bb].bRed = 0x00;                    //R
		WavePattern[bb].bGreen = 0x00;                  //G
		WavePattern[bb].bBlue = 0x00;                   //B
		SMB_LedD_WrDATA[LED_Array_Table[bb+LedIcType][0]] = 0x00; //R
		SMB_LedD_WrDATA[LED_Array_Table[bb+LedIcType][1]] = 0x00; //G
		SMB_LedD_WrDATA[LED_Array_Table[bb+LedIcType][2]] = 0x00; //B
	}
}


/**
 * @brief  Calculates the maximum step count for the diagnostic LED wave animation.
 *
 * This function determines the total number of steps in a wave cycle based on the
 * configured wave interval and speed.
 *
 * @note   If the product of `_WAVE_Interval` and `LED_Wave.Speed` is 1, the function
 *         returns 255 to prevent division issues or logic errors associated with small steps.
 *         Otherwise, it calculates the count by dividing 256 by the calculated step size.
 *
 * @return BYTE The total number of steps for the current diagnosis wave settings.
 */
BYTE GetDiagWaveMaxStep(void)
{
	if ((_WAVE_Interval*LED_Wave.Speed) != 1)
	{
		return (256/(_WAVE_Interval*LED_Wave.Speed));    //
	}
	else
	{
		return 255;    //
	}
}


/**
 * @brief Retrieves the custom RGB pattern for the diagnostic wave effect from the gaming data buffer.
 *
 * This function extracts RGB color values from specific indices in the `u8HPGamingDataBuf`
 * array and assigns them to the `LED_Wave.Color` structure. The RGB values are located
 * at bytes 7, 8, and 9 of the gaming data buffer.
 *
 * The extracted values represent the custom color pattern that will be displayed
 * during the wave animation effect.
 */
void GetDiagWavePattern(void)
{
	LED_Wave.Color.bRed = u8HPGamingDataBuf[7];     /* will be displayed red value */
	LED_Wave.Color.bGreen = u8HPGamingDataBuf[8]; 	/* will be displayed Green value */
	LED_Wave.Color.bBlue = u8HPGamingDataBuf[9]; 	/* will be displayed Blue value */
}

/**
 * @brief Adjusts the duration of the diagnostic wave effect based on specific conditions.
 *
 * This function modifies the `Duration` property of the `LED_Wave` structure
 * to create specific timing effects for different wave directions. It checks
 * the current direction and adjusts the duration to skip certain values,
 * effectively changing the speed and pattern of the wave animation.
 *
 * The adjustments are as follows:
 * - For `_WAVE_to_Right`: If duration is 5 or greater, it resets to 0.
 * - For `_WAVE_to_Left`: If duration is 2, it changes to 3.
 * - For `_WAVE_to_FadeOut`: If duration is 2, it changes to 5.
 * - For `_WAVE_to_FadeIn`: If duration is 3 or greater, it resets to 0.
 */
void HookDiagCustomDruation(void)
{
	switch (LED_Wave.Direct)
	{
	case _WAVE_to_Right:
		if (LED_Wave.Duration >= 5)
		{
			GetDiagWavePattern();                     // get new custom RGB pattern
			LED_Wave.Duration = 0;                  // bypass dutrion 5
		}

		break;

	case _WAVE_to_Left:
		if (LED_Wave.Duration == 2)
		{
			GetDiagWavePattern();                     // get new custom RGB pattern
			LED_Wave.Duration = 3;                  // bypass dutrion 2
		}

		break;

	case _WAVE_to_FadeOut:
		if (LED_Wave.Duration == 2)
		{
			GetDiagWavePattern();                     // get new custom RGB pattern
			LED_Wave.Duration = 5;                  // bypass dutrion 2,3,4
		}

		break;

	case _WAVE_to_FadeIn:
		if (LED_Wave.Duration >= 3)
		{
			GetDiagWavePattern();                     // get new custom RGB pattern
			LED_Wave.Duration = 0;                  // bypass dutrion 3,4,5
		}

		break;
	}
}

/**
 * @brief Sets the LED wave effect parameters based on the OGH WMI command 0x20009_0B.
 *
 * This function configures the LED wave effect by interpreting the effect mode
 * and associated configuration settings from the OGH WMI command. It sets the speed,
 * theme, and direction of the wave effect according to the selected mode.
 *
 * @param SettingSrc Pointer to the source LED settings structure containing color information.
 *
 * The function handles various effect modes including:
 * - Color Cycling
 * - Rainbow
 * - RainDrop
 * - Audio
 * - Confetti
 * - SunShine
 * - Swipe
 * - DiagWave (Diagnostic Wave Mode)
 *
 * Depending on the mode, it may also copy RGB color values from the source settings
 * to the global light zone structure.
 */
void DiagWaveCustomMethod(BYTE bZone)
{
	switch (u8KBLED_Stage)           // current state
	{
	case 0:                 // stage 0 , light up
		WavePattern[bZone].bRed = LED_Wave.Color.bRed * LED_Wave.Step / u8KBLED_Max_Step;
		WavePattern[bZone].bGreen = LED_Wave.Color.bGreen * LED_Wave.Step / u8KBLED_Max_Step;
		WavePattern[bZone].bBlue = LED_Wave.Color.bBlue * LED_Wave.Step / u8KBLED_Max_Step;
		break;

	case 1:                 // stage 0 , light down
		WavePattern[bZone].bRed = LED_Wave.Color.bRed * (u8KBLED_Max_Step - LED_Wave.Step) / u8KBLED_Max_Step;
		WavePattern[bZone].bGreen = LED_Wave.Color.bGreen * (u8KBLED_Max_Step - LED_Wave.Step) / u8KBLED_Max_Step;
		WavePattern[bZone].bBlue = LED_Wave.Color.bBlue * (u8KBLED_Max_Step - LED_Wave.Step) / u8KBLED_Max_Step;
		break;

	default:                // other stage will be dark the LED
		WavePattern[bZone].bRed = 0;
		WavePattern[bZone].bGreen = 0;
		WavePattern[bZone].bBlue = 0;
		break;
	}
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
		OGH_LedSetting_Recovery(&LED_OGH_BK_Wave, OGH_09_0B_DiagWave);
	}
	UnSyncSpeed = LED_Wave.Speed;           /* to record speed */
	SetupDiagWaveSpeed();                   // setup speed by OGH /app
	LED_Wave.Step = 0;                      //
	bLoopCnt = 0;                           //
	b3WaitOne = 1;                         	// default waiting one step or Double the color level

	if ((LED_Wave.Direct < _WAVE_to_Right) || (LED_Wave.Direct > _WAVE_to_Down))
	{
		LED_Wave.Direct = _WAVE_to_Right;    // left to right
	}

	DiagWaveDirectionChangeInit();          /* */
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
	UINT8 zone_index = 0;
	LED_Wave.Step++;
	u8KBLED_Max_Step = GetDiagWaveMaxStep();                  // total step

	if (LED_Wave.Step >= u8KBLED_Max_Step)
	{
		LED_Wave.Duration++;
		HookDiagCustomDruation();

		if (LED_Wave.Duration >= CDiagWave_Max_Stage)
		{
			LED_Wave.Duration = 0;
			bLoopCnt++;
		}

		LED_Wave.Step = 0;
	}

	for (zone_index=0; zone_index<_ALL_LEDs; zone_index++)			//PWM0 ~ PWM14
	{
		u8KBLED_Stage = GetDiagWaveLedStag(zone_index);             // get theme stage
		DiagWaveCustomMethod(zone_index);
		SMB_LedD_WrDATA[LED_Array_Table[zone_index+LedIcType][0]] = WavePattern[zone_index].bRed;	// R
		SMB_LedD_WrDATA[LED_Array_Table[zone_index+LedIcType][1]] = WavePattern[zone_index].bGreen; // G
		SMB_LedD_WrDATA[LED_Array_Table[zone_index+LedIcType][2]] = WavePattern[zone_index].bBlue;  // B
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef WavePattern          // LedPattern      // 00180 ~ 0018E for temp LED buffer

#endif
