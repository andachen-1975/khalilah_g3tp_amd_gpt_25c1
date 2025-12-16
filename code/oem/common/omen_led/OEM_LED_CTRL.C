//*****************************************************************************
// Copyright (c) Quanta Computer Inc. All Rights Reserved.
//
// Project: Keyboard Backlight LED Control
// Module:  OEM_LED_CTRL.C
//
// This file contains the implementation of keyboard backlight LED control
// for 4-zone RGB keyboards, including:
// - LED driver initialization (TLC59116, NXP9955B, NCT7362Y)
// - LED effect management (Breathing, Color Cycle, Wave, etc.)
// - Brightness control
// - Factory test support
//
//*****************************************************************************
#include "..\include.h"

const unsigned char *Led_Pntr ;

#if (HP_4ZONE_ANIMATION_26C1)

const sEFFECT_MODE Fn_Space_mode_change_map[] =
{
	{ 0xFF					/* _Def_Mode_None          = 0*/,	OGH_09_0B_Default		/* Default			*/	},
	{ _Def_Mode3_Wave		/* _Def_Mode1_Breathing    = 1*/,	OGH_09_0B_Wave			/* 06: Wave			*/	},
	{ _Def_Mode7_Star		/* _Def_Mode2_ColorCycle   = 2*/,	OGH_09_0B_StarLight		/* 03: Starlight	*/	},
	{ _Def_Mode_Raining		/* _Def_Mode3_Wave         = 3*/,	OGH_09_0B_RainDrop		/* 07: Raindrop		*/	},
	{ _Def_Mode2_ColorCycle	/* _Def_Mode4_Swipe        = 4*/,	OGH_09_0B_ColorCycling	/* 02: Color Cycle	*/	},
	{ 0xFF					/* _Def_Mode5_Zoom         = 5*/,	OGH_09_0B_Default		/* Default			*/	},
	{ _Def_Mode2_ColorCycle	/* _Def_Mode6_Static       = 6*/,	OGH_09_0B_ColorCycling	/* 02: Color Cycle	*/	},
	{ _Def_Mode1_Breathing	/* _Def_Mode7_Star         = 7*/,	OGH_09_0B_Breathing		/* 04: Breathing	*/	},
	{ 0xFF					/* _Def_Mode8_Wave         = 8*/,	OGH_09_0B_Default		/* Default			*/	},
	{ 0xFF					/* _Def_Mode_Init          = 9*/,	OGH_09_0B_Default		/* Default			*/	},
	{ 0xFF					/* _Def_Mode_BIOS_POST     = 10*/,	OGH_09_0B_Default		/* Default			*/	},
	{ 0xFF					/* _Def_Mode_Dark          = 11*/,	OGH_09_0B_Default		/* Default			*/	},
	{ _Def_Mode4_Swipe		/* _Def_Mode_Sun           = 12*/,	OGH_09_0B_Swipe			/* 11: Swipe		*/	},
	{ 0xFF					/* _Def_Mode13_Sync        = 13*/,	OGH_09_0B_Default		/* Default			*/	},
	{ _Def_Mode_Sun			/* _Def_Mode_Confetti      = 14*/,	OGH_09_0B_SunShine		/* 10: Sun			*/	},
	{ _Def_Mode_Confetti	/* _Def_Mode_Audio         = 15*/,	OGH_09_0B_Confetti		/* 09: Confetti		*/	},
	{ 0xFF					/* _Def_Mode_Ghosting      = 16*/,	OGH_09_0B_Default		/* Default			*/	},
	{ 0xFF					/* _Def_Mode_OmenX         = 17*/,	OGH_09_0B_Default		/* Default			*/	},
	{ 0xFF					/* _Def_Mode_Ripple        = 18*/,	OGH_09_0B_Default		/* Default			*/	},
	{ _Def_Mode_Audio		/* _Def_Mode_Raining       = 19*/,	OGH_09_0B_Audio			/* 08: Audio Pulse	*/	},
	{ 0xFF					/* _Def_Mode20_AnimationOn = 20*/,	OGH_09_0B_Default		/* Default			*/	},
	{ 0xFF					/* _Def_Mode_POST_4Zone_Kbd= 21*/,	OGH_09_0B_Default		/* Default			*/	},
	{ 0xFF					/* _Def_Mode_White         = 22*/,	OGH_09_0B_Default		/* Default			*/	},
};

const UINT8 LED_Array_Table[12][3] =		// TODO: CHECK TI TCL5911
{
	/* R				G					B				*/
	/* TLC59116 array	*/
	{ TLC_Zone1_R00-1,	TLC_Zone1_G01-1,	TLC_Zone1_B02-1 },	/* TLC59116 LED of Zone1	*/
	{ TLC_Zone2_R03-1,	TLC_Zone2_G04-1,	TLC_Zone2_B05-1 },	/* TLC59116 LED of Zone2	*/
	{ TLC_Zone3_R06-1,	TLC_Zone3_G07-1,	TLC_Zone3_B08-1 },	/* TLC59116 LED of Zone3	*/
	{ TLC_Zone4_R09-1,	TLC_Zone4_G10-1,	TLC_Zone4_B11-1 },	/* TLC59116 LED of Zone4	*/
	/* NXP9955x array	*/
	{ NXP_Zone1_R09-5,	NXP_Zone1_G10-5,	NXP_Zone1_B11-5	},	/* NXP9955x LED of Zone1	*/
	{ NXP_Zone2_R06-5,	NXP_Zone2_G07-5,	NXP_Zone2_B08-5 },	/* NXP9955x LED of Zone2	*/
	{ NXP_Zone3_R03-5,	NXP_Zone3_G04-5,	NXP_Zone3_B05-5 },	/* NXP9955x LED of Zone3 	*/
	{ NXP_Zone4_R00-5,	NXP_Zone4_G01-5,	NXP_Zone4_B02-5 },	/* NXP9955x LED of Zone4	*/
	/* NCT7362 array	*/
	{ NCT_Zone1_R00,	NCT_Zone1_G01,		NCT_Zone1_B02	},	/* NCT7362 LED of Zone1		*/
	{ NCT_Zone2_R03,	NCT_Zone2_G04,		NCT_Zone2_B05	},	/* NCT7362 LED of Zone2		*/
	{ NCT_Zone3_R06,	NCT_Zone3_G07,		NCT_Zone3_B08	},	/* NCT7362 LED of Zone3		*/
	{ NCT_Zone4_R09,	NCT_Zone4_G10,		NCT_Zone4_B11	},	/* NCT7362 LED of Zone4		*/
};


const UINT8 Dojo_Color_code[3][3][3] =
{
	//      Color1              Color2              Color3
	//{ {0xF8, 0xE8, 0x02}, {0xF8, 0x32, 0x02}, {0xF8, 0x02, 0x02} },     // Volcano
	{ {0xF8, 0xB9, 0x02}, {0xF8, 0x32, 0x02}, {0xF8, 0x02, 0x02} },     // Volcano
	{ {0x02, 0xF8, 0x02}, {0x32, 0xF8, 0x02}, {0xB2, 0xF8, 0x02} },     // Jungle
	{ {0x02, 0xE8, 0xF8}, {0x32, 0x32, 0xF8}, {0xF8, 0x02, 0xF8} }      // Ocean
};

const BYTE omen_color_code[3][3][3] =
{
	//      Color1              Color2              Color3
	{ {0xEC, 0xDD, 0x02}, {0xEC, 0x30, 0x02}, {0xEC, 0x02, 0x02} },     // Volcano
	{ {0x02, 0xEC, 0x02}, {0x30, 0xEC, 0x02}, {0xA9, 0xEC, 0x02} },     // Jungle
	{ {0x02, 0xDD, 0xEC}, {0x30, 0x30, 0xEC}, {0xEC, 0x02, 0xEC} }      // Ocean
	// { {0xF9, 0x35, 0x0F}, {0xF9, 0x98, 0x0F}, {0xF9, 0xCE, 0x0F} },     // Volcano
	// { {0x36, 0xF9, 0x0F}, {0xA0, 0xC8, 0x0F}, {0xF9, 0xBE, 0x0F} },     // Jungle
	// { {0x0F, 0xF9, 0xF9}, {0x0F, 0x0F, 0xF9}, {0x84, 0x0F, 0xF9} }      // Ocean
};

const BYTE omem_custom[4][3] =
{
	// {0x9F, 0xFC, 0xFD},
	// {0xFD, 0xD3, 0x2D},
	// {0xC6, 0x2A, 0xFD},
	// {0x97, 0xFD, 0xA0},
	{0xDB, 0xEB, 0x00},
	{0x00, 0xAC, 0xEB},
	{0xFA, 0x0F, 0xD3},
	{0x36, 0xFA, 0x0F},
};

const OGH_Static_18_Color Static_18_Color[18] =
{
	// 20250117 ID re-write
	// OGH color           IEC color            IEC 4Zone
	{ { 255,    0,    0 }, { 255,    0,   0 }, { 255,    0,   0 } },             // color 1
	{ { 249,   53,   15 }, { 255,    5,   0 }, { 255,   17,   2 } },             // color 2
	{ { 250,  113,   15 }, { 255,   38,   0 }, { 255,   58,   0 } },             // color 3
	{ { 250,  172,   15 }, { 255,  104,   0 }, { 255,  140,   0 } },             // color 4
	{ { 250,  211,   15 }, { 255,  126,   0 }, { 255,  235,   0 } },             // color 5
	{ { 250,  250,   15 }, { 255,  201,   0 }, { 230,  255,   0 } },             // color 6
	{ { 132,  250,   15 }, { 120,  255,   0 }, {  50,  255,   0 } },             // color 7
	{ {  15,  250,   54 }, {  24,  255,   0 }, {  10,  255,   3 } },             // color 8
	{ {  15,  250,  132 }, {  63,  255,  56 }, {  25,  255,  50 } },             // color 9
	{ {  15,  250,  211 }, {  30,  255, 136 }, {  10,  255, 110 } },             // color 10
	{ {  15,  211,  250 }, {  14,  174, 255 }, {  15,  220, 255 } },             // color 11
	{ {  15,  132,  250 }, {   6,   69, 255 }, {   8,   95, 255 } },             // color 12
	{ {  15,   54,  250 }, {   0,    0, 255 }, {   0,    0, 255 } },             // color 13
	{ { 113,   15,  250 }, { 111,    0, 255 }, {  70,    0, 255 } },             // color 14
	{ { 191,   15,  250 }, { 225,   11, 255 }, { 140,   25, 255 } },             // color 15
	{ { 250,   15,  231 }, { 255,    0, 141 }, { 255,    0, 220 } },             // color 16
	{ { 250,   15,  132 }, { 255,    0,  48 }, { 255,    0,  88 } },             // color 17
	{ { 255,  255,  255 }, { 255,  164, 219 }, { 190,  255, 255 } },
	//    { { 255,    0,    0 }, { 255,    0,   0 }, { 255,    0,   0 } },             // color 1
	//    { { 249,   53,   15 }, { 255,    5,   0 }, { 255,    2,   0 } },             // color 2
	//    { { 250,  113,   15 }, { 255,   38,   0 }, { 255,   65,   0 } },             // color 3
	//    { { 250,  172,   15 }, { 255,  104,   0 }, { 255,  175,   0 } },             // color 4
	//    { { 250,  211,   15 }, { 255,  126,   0 }, { 255,  210,   0 } },             // color 5
	//    { { 250,  250,   15 }, { 255,  201,   0 }, { 210,  255,   0 } },             // color 6
	//    { { 132,  250,   15 }, { 120,  255,   0 }, {  70,  255,   0 } },             // color 7
	//    { {  15,  250,   54 }, {  24,  255,   0 }, {  10,  255,   0 } },             // color 8
	//    { {  15,  250,  132 }, {  63,  255,  56 }, {  41,  255,  55 } },             // color 9
	//    { {  15,  250,  211 }, {  30,  255, 136 }, {  21,  255, 130 } },             // color 10
	//    { {  15,  211,  250 }, {  14,  174, 255 }, {  15,  220, 255 } },             // color 11
	//    { {  15,  132,  250 }, {   6,   69, 255 }, {   8,   95, 255 } },             // color 12
	//    { {  15,   54,  250 }, {   0,    0, 255 }, {   0,    0, 255 } },             // color 13
	//    { { 113,   15,  250 }, { 111,    0, 255 }, {  98,    6, 255 } },             // color 14
	//    { { 191,   15,  250 }, { 225,   11, 255 }, { 170,   25, 255 } },             // color 15
	//    { { 250,   15,  231 }, { 255,    0, 141 }, { 255,    0, 220 } },             // color 16
	//    { { 250,   15,  132 }, { 255,    0,  48 }, { 255,    2,  62 } },             // color 17
	//    { { 255,  255,  255 }, { 255,  164, 219 }, { 190,  255, 255 } },             // color 18
};

UINT8 IsLedPatternChange(void)
{
	UINT8 i;
	//if (b11LedDriverIniting) { return TRUE; }		 // at init time , don't check pattern data.
	//if (LED_Mode_Flag != _Def_Mode13_Sync)
	{
		for (i = 0; i < 32; i++)
		{
			if (Last_SMB_LedD_WrDATA[i] != SMB_LedD_WrDATA[i])
			{
				break;
			}
		}

		if (i >= 32)
		{
			return FALSE;	/* if all the same, don't issue SMBUS to LED driver */
		}
	}
	std_memcpy(&Last_SMB_LedD_WrDATA[0], &SMB_LedD_WrDATA[0], 32);
	return TRUE;
}


//-----------------------------------------------------------------------------
// PreLaunchLedDriver()
// Note: Load Driver IC Data here.
//-----------------------------------------------------------------------------
extern const UINT8 NCT_Led_4Zone_Controltable[12] ;
void PreLaunchLedDriver(void)
{
	UINT8 i, brightness_percent = 0;

	switch (LED_Address)
	{
	case TLC59116_Addr :
#ifdef SUPPORT_LEDDRV_TLC59116
		switch (u8KBLed_Status)
		{
		case KBBL_FULL:
			brightness_percent = 0xFF;
			break;

		case KBBL_HALF:
			brightness_percent = 0x80;
			break;

		case KBBL_OFF:
			brightness_percent = 0x00;
			break;
		}

#if 1
		SMB_LedD_WrDATA[0] = 0x82;
		SMB_LedD_WrDATA[13] = 0x00;
		SMB_LedD_WrDATA[14] = 0x00;
		SMB_LedD_WrDATA[15] = 0x00;
		SMB_LedD_WrDATA[16] = 0x00;
		SMB_LedD_WrDATA[17] = brightness_percent;

		if (!IsLedPatternChange())
		{
			break;		/* No data change, do nothing */
		}

		if (I2CCompatibleWrite2Read(SmLed_Ch, TLC_SMB_ADDR, 18, SMB_LedD_WrDATA, 0, 0))
		{
		}

#endif
#if 0
		ColorZone[0] = 0xA2;
		ColorZone[1] = SMB_LedD_WrDATA[(LED_Array_Table[0+LedIcType][0])];
		ColorZone[2] = SMB_LedD_WrDATA[(LED_Array_Table[0+LedIcType][1])];
		ColorZone[3] = SMB_LedD_WrDATA[(LED_Array_Table[0+LedIcType][2])];
		ColorZone[4] = SMB_LedD_WrDATA[(LED_Array_Table[1+LedIcType][0])];
		ColorZone[5] = SMB_LedD_WrDATA[(LED_Array_Table[1+LedIcType][1])];
		ColorZone[6] = SMB_LedD_WrDATA[(LED_Array_Table[1+LedIcType][2])];
		ColorZone[7] = SMB_LedD_WrDATA[(LED_Array_Table[2+LedIcType][0])];
		ColorZone[8] = SMB_LedD_WrDATA[(LED_Array_Table[2+LedIcType][1])];
		ColorZone[9] = SMB_LedD_WrDATA[(LED_Array_Table[2+LedIcType][2])];
		ColorZone[10] = SMB_LedD_WrDATA[(LED_Array_Table[3+LedIcType][0])];
		ColorZone[11] = SMB_LedD_WrDATA[(LED_Array_Table[3+LedIcType][1])];
		ColorZone[12] = SMB_LedD_WrDATA[(LED_Array_Table[3+LedIcType][2])];
		ColorZone[13] = 0x00;
		ColorZone[14] = 0x00;
		ColorZone[15] = 0x00;
		ColorZone[16] = 0x00;
		TLC59116_RGB_LedPatternWrite(brightness_percent);
#endif
#endif
		break;

	case NXP9955B_Addr :
#ifdef SUPPORT_LEDDRV_NXP9955B
		ColorZone[0] = 0xBA;
		ColorZone[1] = SMB_LedD_WrDATA[(LED_Array_Table[0+LedIcType][0])];
		ColorZone[2] = SMB_LedD_WrDATA[(LED_Array_Table[0+LedIcType][1])];
		ColorZone[3] = SMB_LedD_WrDATA[(LED_Array_Table[0+LedIcType][2])];
		ColorZone[4] = SMB_LedD_WrDATA[(LED_Array_Table[1+LedIcType][0])];
		ColorZone[5] = SMB_LedD_WrDATA[(LED_Array_Table[1+LedIcType][1])];
		ColorZone[6] = SMB_LedD_WrDATA[(LED_Array_Table[1+LedIcType][2])];
		ColorZone[7] = SMB_LedD_WrDATA[(LED_Array_Table[2+LedIcType][0])];
		ColorZone[8] = SMB_LedD_WrDATA[(LED_Array_Table[2+LedIcType][1])];
		ColorZone[9] = SMB_LedD_WrDATA[(LED_Array_Table[2+LedIcType][2])];
		ColorZone[10] = SMB_LedD_WrDATA[(LED_Array_Table[3+LedIcType][0])];
		ColorZone[11]= SMB_LedD_WrDATA[(LED_Array_Table[3+LedIcType][1])];
		ColorZone[12]= SMB_LedD_WrDATA[(LED_Array_Table[3+LedIcType][2])];

		switch (u8KBLed_Status)
		{
		case KBBL_FULL:
			brightness_percent = 100;
			break;

		case KBBL_HALF:
			brightness_percent = 50;
			break;

		case KBBL_OFF:
			brightness_percent = 0;
			break;
		}

		NXP9955B_RGB_LedPatternWrite(brightness_percent);
#endif
		break;

	case NCT7362Y_Addr:
#ifdef SUPPORT_LEDDRV_NCT7362
		for (i = 0; i <_ALL_LEDs; i++) 					//PWM0 ~ PWM14
		{
			if (u8KBLed_Status == KBBL_FULL)
			{
				;
			}
			else if (u8KBLed_Status == KBBL_HALF)
			{
				SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] >> 1; //R
				SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] >> 1; //G
				SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] >> 1; //B
			}
			else
			{
				SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = 0x00; //R
				SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = 0x00; //G
				SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = 0x00; //B
			}
		}

		if (!IsLedPatternChange())
		{
			break;		/* No data change, do nothing */
		}

		Test_RAM8++;

		for (i = 0x00; i<(sizeof(NCT_Led_4Zone_Controltable)); i++)
		{
			// all default. 21K
			//SET PWM11 (FSCPxDUTY)
			I2C_WR_BUFFER[0] = NCT_Led_4Zone_Controltable[i];
			I2C_WR_BUFFER[1] = ~(SMB_LedD_WrDATA[i]);

			if (!I2CCompatibleWrite2Read(SmLed_Ch, NCT7362_SMB_ADDR, 2, &I2C_WR_BUFFER[0], 0, 0))
			{
				CLEAR_MASK(LED_Driver, NCT7362Y_INIT);
			}
		}

		//NCT7362_RGB_LedPatternWrite();
#endif
		break;
	}

	//	if (u8KBLed_Status == KBBL_FULL)
	//	{
	//		I2C_WR_BUFFER[1] = (~ColorZone[i]);
	//	}
	//	else if (u8KBLed_Status == KBBL_HALF)
	//	{
	//		I2C_WR_BUFFER[1] = (~ColorZone[i])>>1;
	//	}
	//	else
	//	{
	//		I2C_WR_BUFFER[1] = (~0x00);
	//	}
}



/**
 * @brief Turns off all LEDs by setting their RGB values to zero.
 *
 * This function iterates through all LEDs defined by _ALL_LEDs constant and
 * sets their Red, Green, and Blue color values to 0 in the SMB_LedD_WrDATA buffer.
 * The LED indices are retrieved from LED_Array_Table based on the current LED IC type.
 * After updating all LED values, it loads the data to the LED driver IC and sets
 * the LED mode flag to dark mode.
 *
 * @note This function modifies the global SMB_LedD_WrDATA buffer and LED_Mode_Flag.
 * @note PreLaunchLedDriver() must be called to apply the changes to the hardware.
 *
 * @param None
 * @return None
 */
void DarkAllLED(void)
{
	UINT8 i;

	for (i = 0; i <_ALL_LEDs; i++)
	{
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = 0;	/* R */
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = 0;	/* G */
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = 0;	/* B */
	}

	PreLaunchLedDriver();
	LED_Mode_Flag = _Def_Mode_Dark;
}

/**
 * @brief Main LED service function that manages LED lighting modes and effects
 *
 * This function is called every 10ms to handle LED mode initialization and ongoing
 * service routines. It maintains a time base counter and implements a state machine
 * for various LED lighting effects.
 *
 * The function operates in two phases:
 * 1. Mode initialization - When LED_Run_Mode matches a specific mode, the corresponding
 *    initialization function is called and LED_Run_Mode is set to 0xFF
 * 2. Mode service - Based on LED_Mode_Flag, the corresponding service routine is called
 *    to maintain the active LED effect
 *
 * @note This function should be called every 10ms
 * @note Led_Main_TimeBase wraps around at 199 (providing a 2 second cycle)
 * @note After initialization, LED_Run_Mode is set to 0xFF to prevent re-initialization
 *
 * Supported LED modes:
 * - Mode 1: Breathing effect
 * - Mode 2: Color Cycle
 * - Mode 3: Wave effect
 * - Mode 4: Swipe effect
 * - Mode 5: Zoom effect
 * - Mode 6: Static color
 * - Mode 7: Star effect
 * - Mode 8: Wave (test mode)
 * - Mode 9: Initialization
 * - Mode 10: BIOS POST
 * - Mode 11: Dark (all LEDs off)
 * - Mode 12: Sun effect
 * - Mode 13: Sync with per-key
 * - Mode 14: Confetti effect
 * - Mode 15: Audio reactive
 * - Mode 16: Ghosting effect
 * - Mode 17: OmenX effect
 * - Mode 18: Ripple effect
 * - Mode 19: Raining effect
 * - Mode 20: Animation/Warm-up
 * - Mode 21: POST 4-Zone Keyboard
 * - Mode 22: Static white
 *
 */
void Service_Led_Main_Func(void)		/* 10ms */
{
	Led_Main_TimeBase ++;

	if (Led_Main_TimeBase > 199)
	{
		Led_Main_TimeBase = 0;
	}

	switch (LED_Run_Mode)
	{
	case _Def_Mode1_Breathing:				/* 01 - Breathing		*/
		Breathing_1_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode2_ColorCycle:				/* 02 - Color Cycle		*/
		Color_Cycle_2_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode3_Wave:					/* 03 - Color Wave		*/
		Wave_3_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode4_Swipe:					/* 04 - Swipe			*/
		Shift_4_Init(_Shift_Shift);
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode5_Zoom:					/* 05 - Zoom (no use)	*/
		Zoom_5_Init(_Zoom_Zoom);
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode6_Static:					/* 06 - Static			*/
		Static_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode7_Star:					/* 07 - Star			*/
		Star_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode8_Wave:					/* 08 - Test only (no use)	*/
		Shift_4_Init(_Shift_Wave);
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Init:					/* 09 - Init			*/
		if (LED_Init != Init_Done)
		{
			KB_BL_4ZoneAddrScanT50ms();
		}
		else
		{
			/* Set power on animation after initial */
			if (u8SKU_ID == FourZone_RGB)
			{
				LED_Run_Mode = _Def_Mode_POST_4Zone_Kbd;
			}
			else
			{
				LED_Run_Mode = _Def_Mode_Dark;
			}
		}

		break;

	case _Def_Mode_BIOS_POST:				/* 10 - For lightbar power on animation	*/
		//BIOS_POST_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Dark:					/* 11 - All off 		*/
		DarkAllLED();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Sun:						/* 12 - Sun				*/
		Sun_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode13_Sync:					/* 13 - Sync mode with perkey (no use)		*/
		WithPerkeySync_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Confetti:				/* 14 - Confetti		*/
		Confetti_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Audio:					/* 15 - Audio pulse		*/
		Audio_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Ghosting:				/* 16 - Ghosting (no use)	*/
		Ghosting_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_OmenX:					/* 17 - OMENX (no use)	*/
		OmenX_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Ripple:					/* 18 - Ripple (no use)	*/
		Ripple_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Raining:					/* 19 - Raindrop		*/
		Raining_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode20_AnimationOn:			/* 20 - For lightbar animation on,  warming up (no use)	*/
		WarmUp_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_POST_4Zone_Kbd:			/* 21 - For 4 zone power on animation	*/
		BIOS_POST_Kbd_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_White:					/* 22 - For lightbat static (no use)	*/
		LightingStaticWhite_Init();
		LED_Run_Mode = 0xFF;
		break;

	default:
		/* something wrong!	*/
		break;
	}

	switch (LED_Mode_Flag)
	{
	case _Def_Mode1_Breathing:				/* 01 - Breathing		*/
		Breathing_Service();
		break;

	case _Def_Mode2_ColorCycle:				/* 02 - Color Cycle		*/
		Color_Cycle_2_Service();
		break;

	case _Def_Mode3_Wave:					/* 03 - Color Wave		*/
		Wave_3_Service();
		break;

	case _Def_Mode4_Swipe:					/* 04 - Swipe			*/
		Shift_4_Service(_Shift_Shift);
		break;

	case _Def_Mode5_Zoom:					/* 05 - Zoom (no use)	*/
		Zoom_Service(LED_Zoom.Direct);
		break;

	case _Def_Mode6_Static:					/* 06 - Static			*/
		Static_Service();
		break;

	case _Def_Mode7_Star:					/* 07 - Star			*/
		Star_Service();
		break;

	case _Def_Mode8_Wave:					/* 08 - Test only (no use)	*/
		Shift_4_Service(_Shift_Wave);
		break;

	case _Def_Mode_BIOS_POST:				/* 10 - For lightbar power on animation	*/
		//BIOS_POST_Service();
		break;

	case _Def_Mode_Sun:						/* 12 - Sun				*/
		Sun_Service();
		break;

	case _Def_Mode13_Sync:					/* 13 - Sync mode with perkey (no use)		*/
		WithPerkeySync_Service();
		break;

	case _Def_Mode_Confetti:				/* 14 - Confetti		*/
		Confetti_Service();
		break;

	case _Def_Mode_Audio:					/* 15 - Audio pulse		*/
		Audio_Service();
		break;

	case _Def_Mode_Ghosting:				/* 16 - Ghosting (no use)	*/
		Ghosting_Service();
		break;

	case _Def_Mode_OmenX:					/* 17 - OMENX (no use)	*/
		OmenX_Service();
		break;

	case _Def_Mode_Ripple:					/* 18 - Ripple (no use)	*/
		Ripple_Service();
		break;

	case _Def_Mode_Raining:					/* 19 - Raindrop		*/
		Raining_Service();
		break;

	case _Def_Mode20_AnimationOn:			/* 20 - For lightbar animation on,  warming up (no use)	*/
		WarmUp_Service();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_POST_4Zone_Kbd:			/* 21 - For 4 zone power on animation	*/
		BIOS_POST_Kbd_Service();
		break;

	case _Def_Mode_White:					/* 22 - For lightbat static (no use)	*/
		LightingStaticWhite_Service();
		LED_Run_Mode = 0xFF;
		break;

	default:
		/* something wrong!	*/
		break;
	}
}

/**
 * @brief Changes the keyboard LED effects to the next mode in the sequence.
 *
 * This function determines the next LED effect mode based on the current mode state
 * and updates the running mode accordingly. It uses a mode change map to determine
 * the transition between different LED effects.
 *
 * @details The function operates as follows:
 * - If LED_Run_Mode is 0xff (uninitialized/default), it uses LED_Mode_Flag as the
 *   index to lookup the next mode in Fn_Space_mode_change_map
 * - Otherwise, it uses the current LED_Run_Mode as the index
 * - If a valid next mode is found (not 0xff), LED_Run_Mode is updated to this new mode
 * - If the next mode is 0xff (invalid), no change is made to LED_Run_Mode
 *
 * @note This function modifies the global variable LED_Run_Mode
 * @note Depends on global variables: LED_Run_Mode, LED_Mode_Flag, and Fn_Space_mode_change_map
 *
 * @return void
 */
void Keyboard_Effects_Change(void)
{
	UINT8 u8EC_Mode, u8OGH_Mode;

	if ((u8SKU_ID != FourZone_RGB)
			|| (LED_Run_Mode == _Def_Mode_Init)
			|| (LED_Run_Mode == _Def_Mode_POST_4Zone_Kbd)
			|| (LED_Mode_Flag == _Def_Mode_POST_4Zone_Kbd)
			|| (u8FACTORY_LIGHT_LED_TEST != 0x00)
	   )
	{
		return;
	}

	if (LED_Run_Mode == 0xFF)
	{
		u8EC_Mode = Fn_Space_mode_change_map[LED_Mode_Flag].Next_Mode_EC;
		u8OGH_Mode = Fn_Space_mode_change_map[LED_Mode_Flag].Next_Mode_OGH;
	}
	else
	{
		u8EC_Mode = Fn_Space_mode_change_map[LED_Run_Mode].Next_Mode_EC;
		u8OGH_Mode = Fn_Space_mode_change_map[LED_Run_Mode].Next_Mode_OGH;
	}

	if (u8EC_Mode != 0xFF)
	{
#if 1
		//if (IS_MASK_CLEAR(u8HP_OGH_FLAG, HP_OGH_is_Existed))
		{
			LED_Run_Mode = u8EC_Mode;
			Previous_LED_Run_Mode = u8EC_Mode;
		}
#endif
		u8OGH_Next_KBAM = u8OGH_Mode;
		ECQEvent(Q_HP_OGH_NEXT_KBAM, SCIMODE_NORMAL);
	}
}

#endif

