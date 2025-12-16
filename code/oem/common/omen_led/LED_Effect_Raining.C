/*
 * *****************************************************************************
 * Copyright (c) Quanta Computer Inc.
 *
 * Project: Keyboard Backlight Rain Effect
 *
 * This file contains the implementation of the rain drop LED effect for
 * keyboard backlighting. It provides functions to initialize, configure,
 * and animate a rain drop pattern across multiple LED zones with customizable
 * colors, speeds, and themes.
 *
 * Features:
 * - Multiple rain drop zones with independent animation
 * - Customizable color patterns and themes (Volcano, Forest, Ocean)
 * - Variable speed settings (Slow, Medium, Fast)
 * - Fade in/out effects for realistic rain drop simulation
 * - Random pattern generation for natural appearance
 *
 * *****************************************************************************
 */
#include "..\include.h"

#if (HP_4ZONE_ANIMATION_26C1)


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

/**
 * @brief Initializes the rain drop pattern for LED effects.
 *
 * This function configures the LED zones with colors based on either custom user settings
 * or predefined theme patterns. It supports two main modes:
 *
 * 1. Custom Color Mode (when IsColorCustom(LED_Rain2) is true):
 *    - If custom advance mode is enabled, copies colors directly from WmiLightZone to LedZone
 *    - Otherwise, applies 1-4 custom colors from omem_custom array based on user configuration
 *    - Unused zones are set to black (RGB: 0,0,0)
 *
 * 2. Theme Mode (when IsColorCustom(LED_Rain2) is false):
 *    - Applies predefined color patterns based on selected theme:
 *      * Volcano theme: Uses omen_color_code[0]
 *      * Forest/Jungle theme: Uses omen_color_code[1]
 *      * Ocean theme: Uses omen_color_code[2]
 *    - Copies first 9 bytes (3 zones × 3 RGB values) from theme pattern
 *    - Sets the 4th zone to black
 *
 * @note Modifies global LedZone array with RGB values for 4 LED zones
 * @note Uses global Led_Pntr to reference theme color patterns
 */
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

/**
 * @brief Sets up the rain drop speed based on the current LED_Rain.Speed setting.
 *
 * This function maps the speed setting from OGH (OMEN Gaming Hub) speed levels
 * to internal rain speed constants. The LED_Rain.Speed value is modified in-place
 * to reflect the corresponding internal speed constant.
 *
 * @note The function modifies LED_Rain.Speed directly.
 *
 * Mapping:
 * - OGH_Speed_Slow (0) -> CRainSpeedSlow (3)
 * - OGH_Speed_Medium (1) -> CRainSpeedMedium (4)
 * - OGH_Speed_Fast (2) -> CRainSpeedFast (5)
 * - Default/Other values -> CRainSpeedMedium (4)
 *
 * @return void
 */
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

/**
 * @brief Calculates the total number of steps for a raindrop animation based on speed.
 *
 * This function determines the total animation steps for a raindrop effect by dividing
 * a fixed value (128) by the current rain speed. If the speed is 0 or 1, it enforces
 * a minimum speed of 1 and returns the maximum step count of 127.
 *
 * @return BYTE The total number of steps for the raindrop animation.
 *              - Returns 127 when speed is 0 or 1 (minimum speed case)
 *              - Returns 128/Speed for all other speed values
 *
 * @note This function has a side effect: it modifies LED_Rain.Speed to 1 if it was 0 or 1.
 * @note The valid step range is from 0 to the returned value.
 */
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

/**
 * @brief Generates a random rain drop pattern index by finding available LED zones.
 *
 * This function searches through LED zones 1-3 to find the first zone with all color
 * components (Red, Green, Blue) turned off. It then returns a random index between
 * 0 and the first available zone index (exclusive).
 *
 * @return A random byte value in the range [0, i) where i is the index of the first
 *         LED zone with all colors off, or 4 if all zones are active. Returns 0 if
 *         zone 1 is available, [0-1] if zone 2 is first available, or [0-2] if zone 3
 *         is first available, or [0-3] if all zones are occupied.
 *
 * @note The function uses zones 1-3 (not including zone 0).
 * @note Depends on the global LedZone array and rand() function.
 */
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

/**
 * @brief Generates a random zone index for a new raindrop animation.
 *
 * This function randomly selects a zone (0-3) for a raindrop effect, ensuring:
 * - The selected zone is different from the previously used zone
 * - The selected zone is not currently running an animation
 *
 * If the random selection fails after 20 attempts (to avoid infinite loops),
 * it deterministically selects the next available zone based on the last zone.
 *
 * @return BYTE The selected zone index (0-3) for the new raindrop animation.
 *
 * @note This function updates LED_Rain.Duration with the newly selected zone.
 * @note Uses rand() for random number generation.
 */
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

/**
 * @brief Processes the rain effect for a specific LED zone.
 *
 * This function calculates and updates the LED color values for a raindrop effect
 * in a given zone. The raindrop fades in (going up) and fades out (going down)
 * based on the current step counter and speed settings.
 *
 * @param bZone The LED zone index (0-3) to process the rain effect for
 * @param rain Pointer to the raindrop state structure containing:
 *             - byte: Indicates if a raindrop is active in this zone
 *             - field.Count: Current brightness step (0-127)
 *             - field.Dir: Direction of effect (0=fading in, 1=fading out)
 *
 * @details The function performs the following operations:
 *          1. Resets the LED color to black (0,0,0)
 *          2. If a raindrop is active in the zone:
 *             - Extracts the color index from bRainColor based on zone
 *             - Calculates RGB values scaled by current brightness step
 *             - Updates the brightness counter based on speed and direction
 *             - Handles direction changes at min/max brightness thresholds
 *          3. Writes the final RGB values to the LED data array
 *
 * @note Uses global variables: LED_Rain, bRainColor, LedZone, LED_Array_Table,
 *       LedIcType, SMB_LedD_WrDATA, ITempB01, ITempB02, ITempB04, ITempB06
 */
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

/**
 * @brief Determines if a new rain zone should be produced based on current rain effect state.
 *
 * This function checks whether the LED rain effect should generate a new rain zone
 * by evaluating the current speed setting and the status of existing zones.
 *
 * For slower speeds (≤ CRainSpeedMedium):
 *   - Single zone display mode: Returns TRUE only when all 4 zones are inactive
 *     and the step counter is at 0.
 *
 * For faster speeds (> CRainSpeedMedium):
 *   - Multi-zone display mode: Returns TRUE only if at least one zone is inactive
 *     and the step counter is at 0.
 *
 * @return TRUE if a new rain zone should be produced, FALSE otherwise.
 */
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

/**
 * @brief Initializes the Raining LED effect mode.
 *
 * This function sets up the initial state for the raining LED effect by:
 * - Initializing the raindrop pattern from OGH (OMEN Gaming Hub)
 * - Configuring the raindrop animation speed based on OGH/App settings
 * - Resetting all RGB color values to 0 (black)
 * - Clearing all raindrop zone states (LED_Rain_Zx[0-3])
 * - Setting the effect duration to 99
 * - Resetting step counter and direction (0 = going up)
 * - Clearing pattern length and rain color flags
 * - Setting the LED mode flag to Raining mode
 *
 * @note This function is called at 10ms intervals
 * @note Mode ID: 0x13 (19)
 *
 * @return void
 */
void Raining_Init(void)     // 10ms               // 0x13 , 19
{
	//if (IS_MASK_CLEAR(u8HP_OGH_FLAG, HP_OGH_is_Existed))
	{
		OGH_LedSetting_Recovery(&LED_OGH_BK_RainDrop, OGH_09_0B_RainDrop);
	}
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

/**
 * @brief Services the raining LED effect at a 40ms interval (4 * 10ms timebase)
 *
 * This function implements a raining drop effect across 4 LED zones. It manages:
 * - Timing control using a 40ms update cycle
 * - Rain drop pattern generation and lifecycle management
 * - Zone selection and color pattern assignment
 * - Step-based animation progression
 *
 * @details Operation flow:
 * 1. Checks if 40ms interval has elapsed (4 * 10ms timebase)
 * 2. Determines if a new rain zone needs to be created
 * 3. If new zone needed:
 *    - Calculates pattern length based on speed setting
 *    - Randomly selects color pattern and zone
 *    - Initializes zone counter and saves color mapping
 * 4. If continuing existing pattern:
 *    - Increments step counter
 *    - Resets when pattern length exceeded
 * 5. Processes rain effect for all 4 zones
 * 6. Updates LED driver IC with new data
 *
 * @note This function should be called every 10ms as part of the LED service routine
 * @note Effect ID: 0x13 (19)
 */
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
