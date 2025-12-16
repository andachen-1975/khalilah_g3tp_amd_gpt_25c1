/*
 * COPYRIGHT(c) QUANTA COMPUTER INC. ALL RIGHTS RESERVED.
 *
 * This file contains proprietary information of Quanta Computer Inc.
 * and is protected by copyright laws and international treaties.
 *
 * Keyboard Backlight Star Light Effect Implementation
 *
 * This module implements the StarLight LED animation effect for keyboard backlighting,
 * featuring randomized twinkling stars across multiple LED zones with configurable
 * speed, color patterns, and themes.
 */
#include "..\include.h"

#if (HP_4ZONE_ANIMATION_26C1)


BYTE bStarUpColorStep;
#define LED_Star        LED_Zoom                // 0x0120~0x0127
// sLED_ZONE   Color;          // 0-2
// BYTE        Speed;          // 3
// BYTE        Step;           // 4
// BYTE        Duration;       // 5
// BYTE        PattLen;        // 6
// BYTE        Direct;         // 7
#define LED_Star2       LED_Wave                // 0x0128~0x012F
// sLED_ZONE   Color;          // 0-2
// BYTE        Speed;          // 3
// BYTE        Step;           // 4
// BYTE        Duration;       // 5
// BYTE        Theme;          // 6         // 0x012E
// BYTE        Direct;         // 7

#define bStarColor  LED_Star2.Step      // 0x012C, color index, [0]bit0,1 - [1]bit2,3 - [2]bit4,5 - [3]bit6,7
#define bStarDir    LED_Star2.Direct    // 0x012F, light directoin(dark/light), [0]bit0,1 - [1]bit2,3 - [2]bit4,5 - [3]bit6,7

#define CMaxStarStep            255
#define CStar_Up_Slow_Step      19      // color up interval step, need 1,2,4,8,16,32
#define CStar_Up_Middle_Step    8       // color up interval step, need 1,2,4,8,16,32
#define CStar_Up_Fast_Step      16      // color up interval step, need 1,2,4,8,16,32

#define CStarSpeedSlow          2
#define CStarSpeedMedium        4
#define CStarSpeedFast          8

/**
 * @brief Initializes the StarLight LED pattern based on configuration settings.
 *
 * This function configures LED zones for the StarLight effect based on three possible modes:
 * 1. Custom Advance mode - copies LED color data directly from WmiLightZone to LedZone
 * 2. Custom Color mode - assigns 1-4 custom colors from omem_custom array to LED zones
 * 3. Theme mode - selects predefined color patterns (Volcano, Forest, or Ocean) from Dojo_Color_code
 *
 * @details
 * - Custom Advance: Copies RGB values for 4 zones (12 bytes total) from WmiLightZone
 * - Custom Color: Supports 1-4 custom colors, remaining zones are set to black (0,0,0)
 * - Theme: Loads 3 zones from the selected theme pattern, 4th zone set to black
 *
 * @note The function modifies the global LedZone array with RGB color values
 * @note Default theme is Volcano if no specific theme is selected
 *
 * @return void
 */
void Init_StarLight_Pattern(void)
{
	BYTE    i, j;
	BYTE   *desPtr, *pSrc;

	if (IsCustomAdvance(LED_Star2))
	{
		desPtr = &LedZone[0].bRed;
		pSrc = &WmiLightZone[0].bRed;

		for (i = 0; i<4*3; i++)
		{
			*(desPtr+i) = *(pSrc+i);
		}
	}
	//    if( IsColorCustom(LED_Star2) )
	else if (IsColorCustom(LED_Star2))
	{
		// custom assign AS OGH custom and advance selected
		if (IsColorCustom1(LED_Star2)) { i = 1; }          // user has set one color
		else if (IsColorCustom2(LED_Star2)) { i = 2; }          // user set 2 colors
		else if (IsColorCustom3(LED_Star2)) { i = 3; }          // user set 3 colors
		else if (IsColorCustom4(LED_Star2)) { i = 4; }          // use  set 4 colors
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
	else    // theme assign
	{
		if (IsThemeVolcano(LED_Star2))
		{
			Led_Pntr = &Dojo_Color_code[0][0][0];    // Volcano 1st pattern
		}
		else if (IsThemeForest(LED_Star2))
		{
			Led_Pntr = &Dojo_Color_code[1][0][0];    // Jungle 1st pattern
		}
		else if (IsThemeOcean(LED_Star2))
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
 * @brief Configures the starlight LED effect speed settings.
 *
 * This function sets the speed parameters for the starlight LED effect based on
 * the current speed setting in LED_Star.Speed. It adjusts both the overall effect
 * speed and the color transition step value accordingly.
 *
 * The function maps the following speed modes:
 * - OGH_Speed_Slow: Sets slow speed with slower color transitions
 * - OGH_Speed_Medium: Sets medium speed with moderate color transitions
 * - OGH_Speed_Fast: Sets fast speed with quicker color transitions
 * - Default: Falls back to medium speed for any undefined speed values
 *
 * @note Modifies global variables LED_Star.Speed and bStarUpColorStep
 * @note If an invalid speed value is provided, defaults to medium speed
 */
void Setup_StarLight_Speed(void)
{
	switch (LED_Star.Speed)
	{
	case OGH_Speed_Slow:        // 0: slow speed
		LED_Star.Speed = CStarSpeedSlow;
		bStarUpColorStep = CStar_Up_Slow_Step;
		break;

	case OGH_Speed_Medium:      // 1: middle speed
		LED_Star.Speed = CStarSpeedMedium;
		bStarUpColorStep = CStar_Up_Middle_Step;
		break;

	case OGH_Speed_Fast:        // 2: quick speed
		LED_Star.Speed = CStarSpeedFast;
		bStarUpColorStep = CStar_Up_Fast_Step;
		break;

	default:
		LED_Star.Speed = CStarSpeedMedium;    // other for middle speed
		bStarUpColorStep = CStar_Up_Middle_Step;
		break;
	}
}


/**
 * @brief Generates a random LED zone index for the starlight effect pattern.
 *
 * This function iterates through LED zones 1-3 and finds the first zone where
 * all color components (red, green, blue) are zero (off). It then returns a
 * random zone index between 0 and the index of the first "off" zone (exclusive).
 *
 * @return A random BYTE value in the range [0, i), where i is the index of the
 *         first LED zone with all color components set to zero, or 4 if all zones
 *         are active. Returns 0 if zone 1 is off, random(0-1) if zone 2 is off,
 *         or random(0-2) if zone 3 is off, or random(0-3) if all zones are on.
 *
 * @note This function depends on the global LedZone array being properly initialized.
 * @note Uses rand() function which should be seeded appropriately before use.
 */
BYTE GetStarLightPattern()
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
 * @brief Generates a new random zone for the starlight LED effect.
 *
 * This function randomly selects a zone (0-3) for the starlight effect, ensuring
 * that the selected zone is different from the current zone and that the zone is
 * not already active (LED_Star_x[bZone].byte is zero).
 *
 * The function implements a retry mechanism to avoid dead locks:
 * - If the same zone is randomly selected more than 2 times, it automatically
 *   selects the next sequential zone (current zone + 1) modulo 4.
 *
 * @return BYTE The newly selected zone number (0-3) for the starlight effect.
 *
 * @note The function updates LED_Star.Duration with the newly selected zone.
 * @note Only zones 0-3 (4 zones total) are valid.
 * @note The function guarantees termination by forcing a different zone after
 *       2 failed attempts.
 */
BYTE GetStarLightNewZone(void)
{
	BYTE bZone, bRetry = 0;

	do                                          // random to get star zone
	{
		bZone = rand() & 0x03;                  // only zone 1-4
		bRetry++;                               // retry increment by 1

		// if(bRetry > 20)                         // avoid dead lock, same zone over 20 times, to set next zone
		if (bRetry > 2)                        // avoid dead lock, same zone over 2 times, to set next zone
		{
			bZone = (LED_Star.Duration+1) % 4;  // onlly zone 1-4
		}
	}
	while (bZone == LED_Star.Duration || LED_Star_x[bZone].byte);         // check zone same or not

	LED_Star.Duration = bZone;                  // record current zone
	return bZone;                               // return new zone
}

/**
 * @brief Calculates the total number of steps for the starlight LED effect based on the current speed setting.
 *
 * This function determines how many steps are required for the starlight animation cycle.
 * The speed value controls the granularity of the animation - lower speeds result in more steps
 * for smoother transitions, while higher speeds reduce the number of steps for faster animations.
 *
 * @return BYTE The total number of steps for the starlight effect:
 *         - Returns CMaxStarStep if speed is 0 or 1 (minimum speed, maximum steps)
 *         - Returns (CMaxStarStep+1)/LED_Star.Speed for other speed values
 *
 * @note Speed is clamped to a minimum value of 1 to prevent division by zero
 * @note CMaxStarStep is typically 127 or 255, representing the maximum step count
 * @note The function modifies LED_Star.Speed when it's 0 or 1, setting it to 1
 */
BYTE GetStarLightTotalStep(void)
{
	if (LED_Star.Speed == 1 || LED_Star.Speed == 0)
	{
		LED_Star.Speed = 1;         // mini-speed is 1
		return  CMaxStarStep;                // return max step 127 or 255, from 0 - 127(or 255)
	}
	else
	{
		return (CMaxStarStep+1)/LED_Star.Speed; // return total step
	}
}

/**
 * @brief Checks if a new star zone needs to be produced in the LED star light effect.
 *
 * This function iterates through all available star zones (0-3) to determine if a new
 * star zone should be created. A new star zone is needed when an empty zone is found
 * (indicated by LED_Star_x[bZone].byte being 0) and the LED star step is at its initial
 * position (Step == 0).
 *
 * @return BYTE Returns TRUE (non-zero) if a new star zone should be produced when an
 *              empty zone is found and LED_Star.Step is 0, otherwise returns FALSE.
 *
 * @note This function checks up to 4 star zones (indices 0-3).
 * @note The function depends on global variables LED_Star_x[] and LED_Star.
 */
BYTE NeedProduceNewStarZone(void)
{
	BYTE bZone;

	for (bZone=0; bZone<4; bZone++)
	{
		if (!LED_Star_x[bZone].byte) { return (LED_Star.Step == 0); }
	}

	return FALSE;
}

/**
 * @brief Generates and updates a starlight effect for a specific LED zone.
 *
 * This function controls the brightness fade-in and fade-out animation for a single
 * LED zone to create a twinkling star effect. It manages the color intensity based
 * on the current animation state and updates the LED data buffer accordingly.
 *
 * @param bZone The LED zone index (0-3) to apply the starlight effect to
 * @param Star Pointer to the star variable structure containing the current brightness
 *             state (0-255) for this zone. A value of 0 means no active starlight.
 *
 * @details The function performs the following operations:
 *          - Extracts color index and direction (fade-in/fade-out) from global state
 *          - Calculates RGB values based on current brightness level
 *          - Handles fade-in phase: increases brightness by bStarUpColorStep until 255
 *          - Handles fade-out phase: decreases brightness by LED_Star.Speed steps
 *          - Updates the LED data buffer with calculated RGB values
 *          - Manages state transitions between light-up and light-down phases
 *
 * @note Uses global variables: bStarColor, bStarDir, LedZone, LED_Star,
 *       bStarUpColorStep, SMB_LedD_WrDATA, LED_Array_Table, LedIcType
 * @note Modifies global state: bStarDir (direction bits for the specified zone)
 */
void Star_Star(BYTE bZone, strStarVar *Star)
{
	LED_Star.Color.bRed = LED_Star.Color.bGreen = LED_Star.Color.bBlue = 0;

	if (Star->byte)                     // Starlight has been generated in zone x(x=1-4)
	{
		ITempB04 = (bStarColor >> (bZone*2)) & 0x03;        // get color index, [0]bit0,1 - [1]bit2,3 - [2]bit4,5 - [3]bit6,7
		ITempB03 = (bStarDir >> (bZone*2)) & 0x03;          // get light direction(dark/light) [0]bit0,1 - [1]bit2,3 - [2]bit4,5 - [3]bit6,7
		ITempB01 = Star->byte;                              // get every zone current step, bit(0~7) as 0~255
		LED_Star.Color.bRed = (LedZone[ITempB04].bRed * ITempB01) / 255;
		LED_Star.Color.bGreen = (LedZone[ITempB04].bGreen * ITempB01) / 255;
		LED_Star.Color.bBlue = (LedZone[ITempB04].bBlue * ITempB01) / 255;
		ITempB02 = LED_Star.Speed;                          // how many color scale for every step

		if (ITempB03 == 0)                                  // light up time
		{
			if (ITempB01 == 255)                            // arrive top light?
			{
				bStarDir = (bStarDir | (1 << (bZone*2)));    // save direction for current zone, direction will be change then entring dark
				Star->byte = 255;                           // for full light
			}
			else
			{
				if (Star->byte > (255-bStarUpColorStep))
				{
					Star->byte = 255;    // for full light
				}
				else
				{
					Star->byte += bStarUpColorStep;    // quick rise to full light by "bStarUpColorStep"
				}
			}
		}
		else                                                // light down time
		{
			if (ITempB01 <= ITempB02)                       // if next counter below or equal minimal-counter
			{
				Star->byte = 0;                             // clear zone variable, finish this zone alive
				bStarDir = bStarDir & (~(0x03 << (bZone*2)));
			}
			else
			{
				ITempB01 -= ITempB02;
				Star->byte = ITempB01;                      // update new counter
			}
		}
	}

	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][0]] = LED_Star.Color.bRed;   //R
	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][1]] = LED_Star.Color.bGreen; //G
	SMB_LedD_WrDATA[LED_Array_Table[bZone+LedIcType][2]] = LED_Star.Color.bBlue;  //B
}

/**
 * @brief Initializes the Star Light LED effect (Mode 7)
 *
 * This function sets up the starlight LED effect by initializing all related
 * parameters and configurations. It prepares the LED system for the starlight
 * animation pattern with default settings.
 *
 * Initialization includes:
 * - Initializes the starlight pattern from OGH configuration
 * - Sets up animation speed from OGH/application settings
 * - Resets RGB color values to zero (off state)
 * - Clears all star position registers (LED_Star_x[0-3])
 * - Sets duration to 99 cycles
 * - Resets animation step counter
 * - Configures direction to shift right
 * - Sets LED mode flag to starlight mode (Mode 7)
 * - Initializes color and direction tracking variables
 *
 * @note This function is called when transitioning to LED Mode 7 (Star effect)
 */
void Star_Init(void)                    // 7
{
	//if (IS_MASK_CLEAR(u8HP_OGH_FLAG, HP_OGH_is_Existed))
	{
		OGH_LedSetting_Recovery(&LED_OGH_BK_Starlight, OGH_09_0B_StarLight);
	}
	Init_StarLight_Pattern();               // initialize the OGH pattern
	Setup_StarLight_Speed();                // setup by OGH/app
	LED_Star.Color.bRed = 0;
	LED_Star.Color.bGreen = 0;
	LED_Star.Color.bBlue = 0;
	LED_Star_x[0].byte = 0;
	LED_Star_x[1].byte = 0;
	LED_Star_x[2].byte = 0;
	LED_Star_x[3].byte = 0;
	LED_Star.Duration = 99;
	LED_Star.Step = 0;
	LED_Star.Direct = 0;        // 0: going up, 1: going down
	LED_Star.PattLen = 0;      //
	bStarColor = 0;
	bStarDir = 0;
	// Led_Max_Brightness = 0xFF;
	LED_Star.Direct = _Shift_To_Right;
	LED_Mode_Flag = _Def_Mode7_Star;
}

/**
 * @brief Service routine for starlight LED effect, called every 10ms
 *
 * This function manages the starlight LED effect by:
 * - Running at approximately 40ms intervals (every 4th call)
 * - Generating new star zones at specific intervals with randomized parameters
 * - Managing star lifecycle including fade-in timing and pattern length
 * - Processing starlight effects for all 4 LED zones
 * - Updating LED driver with calculated starlight data
 *
 * The function uses a time-based state machine that:
 * 1. Determines when to create a new star zone (NeedProduceNewStarZone)
 * 2. Randomly selects zone location, color pattern, and duration
 * 3. Tracks star effect progression through step counter
 * 4. Processes each zone's starlight effect independently
 * 5. Loads the final data into the LED driver IC
 *
 * @note Called every 10ms but executes main logic every ~40ms
 * @note Manages 4 independent star zones with randomized parameters

 */
void Star_Service(void)         // 10ms     //7
{
	if (Led_Main_TimeBase % 4)	        // about 4*10ms = 40ms.
	{
		return;
	}

	Led_Main_TimeBase = 0;
	ITempB05 = GetStarLightTotalStep();

	if (NeedProduceNewStarZone())               // at start step to generator a new star for zone
	{
		// LED_Star.PattLen = 70 + (rand() & 0x0f);    // random to get star alive time
		// if( LED_Star.Speed <= 4 )
		//     LED_Star.PattLen = ITempB05;    // alive time is set as max-step
		// else
		LED_Star.PattLen = ITempB05/2 + (rand() & 0x0f);    // time random to generate next star
		ITempB06 = GetStarLightPattern();           // random to get new color pattern
		ITempB04 = GetStarLightNewZone();           // random to get new zone star
		LED_Star_x[ITempB04].field.Count = bStarUpColorStep;    // star begin light
		ITempB04 *= 2;                              // trans to zone working bit
		bStarColor = (bStarColor & (~(0x03 << ITempB04))) | ITempB06 << ITempB04;   // save color for every zone
		LED_Star.Step = 1;
	}
	else
	{
		LED_Star.Step++;

		if (LED_Star.Step > LED_Star.PattLen)       // Check whether the time is up and regenerate new starlight
		{
			LED_Star.Step = 0;    // next leep need to generator new zone and pattern for rain
		}
	}

	Star_Star(0, &LED_Star_x[0]);                   // Processing zone 1 starlight
	Star_Star(1, &LED_Star_x[1]);                   // Processing zone 2 starlight
	Star_Star(2, &LED_Star_x[2]);                   // Processing zone 3 starlight
	Star_Star(3, &LED_Star_x[3]);                   // Processing zone 4 starlight
	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef LED_Star         // LED_Zoom                 // 0x0120~0x0127
#undef LED_Star2        // LED_Wave                 // 0x0128~0x012F
#undef bStarColor       // LED_Star2.Direct         // 0x012C, 
#undef bStarDir         // LED_Star2.Direct         // 0x012F, light directoin(dark/light), [0]bit0,1 - [1]bit2,3 - [2]bit4,5 - [3]bit6,7

#endif
