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

/**
 * @brief Initializes the keyboard LED driver on power-on.
 *
 * This function initializes the appropriate LED driver based on the LED_Address
 * configuration. It supports multiple LED driver types including TLC59116,
 * NXP9955B, and NCT7362Y. The function attempts initialization if the driver
 * hasn't been initialized yet, and sets the appropriate LED run mode upon
 * successful initialization.
 *
 * @note If initialization has already been completed (init flag is set),
 *       the function will skip re-initialization.
 *
 * @note Upon successful initialization, the LED run mode is set based on the
 *       SKU_ID: FourZone_RGB mode uses _Def_Mode_POST_4Zone_Kbd, otherwise
 *       _Def_Mode_BIOS_POST is used.
 *
 * @pre LED_Address must be set to one of the supported driver addresses
 * @pre Corresponding SUPPORT_LEDDRV_* macro must be defined for the target driver
 *
 * @post LED driver is initialized if not previously done
 * @post LED_Run_Mode is set according to SKU_ID if initialization succeeds
 *
 */
void KBLed_PwrOn_Init(void)
{
	BYTE init_done = FALSE;

	//#if (HP_4ZONE_DIAG_WAVE_TEST)
	//	HPDiagKBLedTestMode();
	//#endif
	switch (LED_Address)
	{
	case TLC59116_Addr :
#ifdef SUPPORT_LEDDRV_TLC59116
		if (IS_MASK_CLEAR(LED_Driver, TLC59116_INIT))
		{
			TLC59116_Led_Init();	// initial fail retry 100ms
		}
		else
		{
			init_done = TRUE;
		}

#endif
		break;

	case NXP9955B_Addr :
#ifdef SUPPORT_LEDDRV_NXP9955B
		if (IS_MASK_CLEAR(LED_Driver, NXP9955B_INIT))
		{
			NXP9955B_Led_Init();	// initial fail retry 100ms
		}
		else
		{
			init_done = TRUE;
		}

#endif
		break;

	case NCT7362Y_Addr:
#ifdef SUPPORT_LEDDRV_NCT7362
		if (IS_MASK_CLEAR(LED_Driver, NCT7362Y_INIT))
		{
			NCT7362_Led_Init(); 	// initial fail retry 100ms
		}
		else
		{
			init_done = TRUE;
		}

#endif
		break;
	}

	if (init_done==TRUE)
	{
		//change mode.
		if (u8SKU_ID == FourZone_RGB)
		{
			LED_Run_Mode = _Def_Mode_POST_4Zone_Kbd;        // for 4 zone kbd
		}
		else
		{
			LED_Run_Mode = _Def_Mode_BIOS_POST;
		}
	}
}



#if 0
1: Static
2: Color Cycling
3: Starlight
4: Breathing
6: Wave
7: Raindrop
8: Audio Pulse
9: Confetti
10: Sun
11: Swipe
#endif

const BYTE Fn_Space_mode_change_map[] =
{

	0xFF				,			// _Def_Mode_None = 0, 				0 	no mode
	_Def_Mode8_Wave		,			// _Def_Mode1_Breathing = 1,		1
	_Def_Mode7_Star		,			// _Def_Mode2_ColorCycle,			2	color cycle
	_Def_Mode_Raining	,			// _Def_Mode3_Wave,					3
	_Def_Mode6_Static	,			// _Def_Mode4_Swipe,				4	swipe
	0xFF				,			// _Def_Mode5_Zoom,					5
	_Def_Mode2_ColorCycle,			// _Def_Mode6_Static,				6
	_Def_Mode1_Breathing,			// _Def_Mode7_Star,					7
	0xFF				,			// _Def_Mode8_Wave,					8
	0xFF				,			// _Def_Mode_Init, 					9
	0xFF				,			// _Def_Mode_BIOS_POST,				10
	0xFF				,			// _Def_Mode_Dark, 					11
	_Def_Mode4_Swipe	,			// _Def_Mode_Sun,					12
	0xFF				,			// _Def_Mode13_Sync,				13
	_Def_Mode_Sun		,			// _Def_Mode_Confetti, 				14
	_Def_Mode_Confetti	,			// _Def_Mode_Audio,					15
	0xFF				,			// _Def_Mode_Ghosting, 				16
	0xFF				,			// _Def_Mode_OmenX,					17
	0xFF				,			// _Def_Mode_Ripple,				18
	_Def_Mode_Audio		,			// _Def_Mode_Raining,				19
	0xFF				,			// _Def_Mode20_AnimationOn,			20
	0xFF				,			// _Def_Mode_POST_4Zone_Kbd,		21
	0xFF				,			// _Def_Mode_White,					22

};


const BYTE LED_Array_Table[8][3] =
{
	//      R                   G                   B
	// TLC59116 array
	{ Zone1_R09-1,        Zone1_G10-1,        Zone1_B11-1 }, // LED of Zone1
	{ Zone2_R06-1,        Zone2_G07-1,        Zone2_B08-1 }, // LED of Zone2
	{ Zone3_R03-1,        Zone3_G04-1,        Zone3_B05-1 }, // LED of Zone3
	{ Zone4_R00-1,        Zone4_G01-1,        Zone4_B02-1 }, // LED of Zone4
	// NXP9955x array
	{ NXP_Zone1_R09-5,    NXP_Zone1_G10-5,    NXP_Zone1_B11-5 }, // NXP9955x LED of Zone1
	{ NXP_Zone2_R06-5,    NXP_Zone2_G07-5,    NXP_Zone2_B08-5 }, // NXP9955x LED of Zone2
	{ NXP_Zone3_R03-5,    NXP_Zone3_G04-5,    NXP_Zone3_B05-5 }, // NXP9955x LED of Zone3
	{ NXP_Zone4_R00-5,    NXP_Zone4_G01-5,    NXP_Zone4_B02-5 }, // NXP9955x LED of Zone4
};


const BYTE Dojo_Color_code[3][3][3] =
{
	//      Color1              Color2              Color3
	{ {0xF8, 0xE8, 0x02}, {0xF8, 0x32, 0x02}, {0xF8, 0x02, 0x02} },     // Volcano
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


//-----------------------------------------------------------------------------
// PreLaunchLedDriver()
// Note: Load Driver IC Data here.
//-----------------------------------------------------------------------------
extern const UINT8 NCT_Led_4Zone_Controltable[12] ;
void PreLaunchLedDriver(void)
{
	UINT8 brightness_percent = 0;

	switch (LED_Address)
	{
	case TLC59116_Addr :
#ifdef SUPPORT_LEDDRV_TLC59116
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

		TLC59116_RGB_LedPatternWrite(brightness_percent);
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
		switch (u8KBLed_Status)
		{
		case KBBL_FULL:
			ColorZone[0] = SMB_LedD_WrDATA[(LED_Array_Table[0+LedIcType][0])];
			ColorZone[1] = SMB_LedD_WrDATA[(LED_Array_Table[0+LedIcType][1])];
			ColorZone[2] = SMB_LedD_WrDATA[(LED_Array_Table[0+LedIcType][2])];
			ColorZone[3] = SMB_LedD_WrDATA[(LED_Array_Table[1+LedIcType][0])];
			ColorZone[4] = SMB_LedD_WrDATA[(LED_Array_Table[1+LedIcType][1])];
			ColorZone[5] = SMB_LedD_WrDATA[(LED_Array_Table[1+LedIcType][2])];
			ColorZone[6] = SMB_LedD_WrDATA[(LED_Array_Table[2+LedIcType][0])];
			ColorZone[7] = SMB_LedD_WrDATA[(LED_Array_Table[2+LedIcType][1])];
			ColorZone[8] = SMB_LedD_WrDATA[(LED_Array_Table[2+LedIcType][2])];
			ColorZone[9] = SMB_LedD_WrDATA[(LED_Array_Table[3+LedIcType][0])];
			ColorZone[10]= SMB_LedD_WrDATA[(LED_Array_Table[3+LedIcType][1])];
			ColorZone[11]= SMB_LedD_WrDATA[(LED_Array_Table[3+LedIcType][2])];
			break;

		case KBBL_HALF:
			ColorZone[0] = SMB_LedD_WrDATA[(LED_Array_Table[0+LedIcType][0])]>>1;
			ColorZone[1] = SMB_LedD_WrDATA[(LED_Array_Table[0+LedIcType][1])]>>1;
			ColorZone[2] = SMB_LedD_WrDATA[(LED_Array_Table[0+LedIcType][2])]>>1;
			ColorZone[3] = SMB_LedD_WrDATA[(LED_Array_Table[1+LedIcType][0])]>>1;
			ColorZone[4] = SMB_LedD_WrDATA[(LED_Array_Table[1+LedIcType][1])]>>1;
			ColorZone[5] = SMB_LedD_WrDATA[(LED_Array_Table[1+LedIcType][2])]>>1;
			ColorZone[6] = SMB_LedD_WrDATA[(LED_Array_Table[2+LedIcType][0])]>>1;
			ColorZone[7] = SMB_LedD_WrDATA[(LED_Array_Table[2+LedIcType][1])]>>1;
			ColorZone[8] = SMB_LedD_WrDATA[(LED_Array_Table[2+LedIcType][2])]>>1;
			ColorZone[9] = SMB_LedD_WrDATA[(LED_Array_Table[3+LedIcType][0])]>>1;
			ColorZone[10]= SMB_LedD_WrDATA[(LED_Array_Table[3+LedIcType][1])]>>1;
			ColorZone[11]= SMB_LedD_WrDATA[(LED_Array_Table[3+LedIcType][2])]>>1;
			break;

		case KBBL_OFF:
			ColorZone[0] = 0x00;
			ColorZone[1] = 0x00;
			ColorZone[2] = 0x00;
			ColorZone[3] = 0x00;
			ColorZone[4] = 0x00;
			ColorZone[5] = 0x00;
			ColorZone[6] = 0x00;
			ColorZone[7] = 0x00;
			ColorZone[8] = 0x00;
			ColorZone[9] = 0x00;
			ColorZone[10]= 0x00;
			ColorZone[11]= 0x00;
			break;
		}

		NCT7362_RGB_LedPatternWrite();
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
	BYTE i;

	for (i=0; i<_ALL_LEDs; i++)
	{
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = 0; //R
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = 0; //G
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = 0; //B
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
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
void Service_Led_Main_Func(void)    // 10ms
{
	Led_Main_TimeBase ++;

	if (Led_Main_TimeBase > 199)
	{
		Led_Main_TimeBase = 0;
	}

	switch (LED_Run_Mode)
	{
	case _Def_Mode1_Breathing:			// 0x01 - Breathing
		Breathing_1_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode2_ColorCycle:         // 0x02 - Color Cycle
		Color_Cycle_2_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode3_Wave:	    		// 0x03 - Color Wave
		Wave_3_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode4_Swipe:				// 0x04 - Shift change to swipe
		Shift_4_Init(_Shift_Shift);
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode5_Zoom: 				// 0x05 - Zoom
		Zoom_5_Init(_Zoom_Zoom);
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode6_Static:				// 0x06 - Static
		Static_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode7_Star:               // 0x07 - Star
		Star_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode8_Wave:	// Test Only
		Shift_4_Init(_Shift_Wave);
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Init:                    // 9

		//Init_TI59116();
		//KBLed_PwrOn_Init();
		if (LED_Init != Init_Done)
		{
			KB_BL_4ZoneAddrScanT50ms();
		}
		else
		{
			//change mode.
			if (u8SKU_ID == FourZone_RGB)
			{
				LED_Run_Mode = _Def_Mode_POST_4Zone_Kbd;        // for 4 zone kbd
			}
			else
			{
				LED_Run_Mode = _Def_Mode_BIOS_POST;
			}
		}

		break;

	case _Def_Mode_BIOS_POST:               // 10
		BIOS_POST_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_POST_4Zone_Kbd:          // 21
		BIOS_POST_Kbd_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Dark:                    // 11
		DarkAllLED();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Sun:                     //12
		Sun_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode13_Sync:                  // 13
		WithPerkeySync_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Confetti:                // 14
		Confetti_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Audio:                   // 15
		Audio_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Ghosting:                // 16
		Ghosting_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_OmenX:                   // 17
		OmenX_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Ripple:                  // 18
		Ripple_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Raining:                 // 19
		Raining_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode20_AnimationOn:           // 20 lightbar animation on,  warming up
		WarmUp_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_White:                   // 22 lighting static white
		LightingStaticWhite_Init();
		LED_Run_Mode = 0xFF;
		break;

	default:
		//something wrong !
		break;
	}

	switch (LED_Mode_Flag)
	{
	case _Def_Mode1_Breathing:
		Breathing_Service();
		break;

	case _Def_Mode2_ColorCycle:         // 2
		Color_Cycle_2_Service();
		break;

	case _Def_Mode3_Wave:
		Wave_3_Service();
		break;

	case _Def_Mode4_Swipe:
		Shift_4_Service(_Shift_Shift);          // effect as swipe
		break;

	case _Def_Mode5_Zoom:
		Zoom_Service(LED_Zoom.Direct);
		break;

	case _Def_Mode6_Static:
		Static_Service();
		break;

	case _Def_Mode7_Star:
		Star_Service();
		break;

	case _Def_Mode8_Wave:
		Shift_4_Service(_Shift_Wave);
		break;

	case _Def_Mode_BIOS_POST:               // 10
		BIOS_POST_Service();
		break;

	case _Def_Mode_POST_4Zone_Kbd:          // 21
		BIOS_POST_Kbd_Service();
		break;

	case _Def_Mode_Sun:                     // 12
		Sun_Service();
		break;

	case _Def_Mode13_Sync:                  // 13
		WithPerkeySync_Service();
		break;

	case _Def_Mode_Confetti:                // 14
		Confetti_Service();
		break;

	case _Def_Mode_Audio:                   // 15
		Audio_Service();
		break;

	case _Def_Mode_Ghosting:                // 16
		Ghosting_Service();
		break;

	case _Def_Mode_OmenX:                   // 17
		OmenX_Service();
		break;

	case _Def_Mode_Ripple:                  // 18
		Ripple_Service();
		break;

	case _Def_Mode_Raining:                 // 19
		Raining_Service();
		break;

	case _Def_Mode20_AnimationOn:           // 20 lightbar animation on,  warming up
		WarmUp_Service();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_White:                   // 22 lighting static white
		LightingStaticWhite_Service();
		LED_Run_Mode = 0xFF;
		break;

	default:
		//something wrong !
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
void Keyboard_chg_effects(void)
{
	BYTE next_mode  ;

	if (LED_Run_Mode==0xff)
	{
		next_mode = Fn_Space_mode_change_map[LED_Mode_Flag];
	}
	else
	{
		next_mode = Fn_Space_mode_change_map[LED_Run_Mode];
	}

	if (next_mode!=0xff)
	{
		LED_Run_Mode = next_mode;
	}
}

#endif

#if 0
#if TI59116_Support

const wInitLedDriverStruct code NXP_InitLedTable[] =
{
	// #if LED_DRIVER_USED == LED_NXP9955B
	//        reg		    Data
	{ NXP_LEDMODE1,     0x81        },  // 0x01 for AllCall I2C 0xE0
	{ NXP_LEDMODE2,     CLR_ERROR   },
	{ NXP_LEDOUT0,      0xFF        },
	{ NXP_LEDOUT1,      0xFF        },
	{ NXP_LEDOUT2,      0xFF        },
	{ NXP_LEDOUT3,      0x00        },
	{ NXP_LEDGRPPWM,    0x00        }, // Group PWM
	{ NXP_LEDGRPFREQ,   0x00        },
	{ Zone4_R00,    0x00        }, // B1
	{ Zone4_G01,    0x00        }, // G1
	{ Zone4_B02,    0x00        }, // R1
	{ Zone3_R03,    0x00        }, // B2
	{ Zone3_G04,    0x00        }, // G2
	{ Zone3_B05,    0x00        }, // R2
	{ Zone2_R06,    0x00        }, // B3
	{ Zone2_G07,    0x00        }, // G3
	{ Zone2_B08,    0x00        }, // R3
	{ Zone1_R09,    0x00        }, // B4
	{ Zone1_G10,    0x00        }, // G4
	{ Zone1_B11,    0x00        }, // R4
	{ NXP_LEDPWM12,     0x00        },
	{ NXP_LEDPWM13,     0x00        },
	{ NXP_LEDPWM14,     0x00        },
	{ NXP_LEDPWM15,     0x00        },
	{ NXP_LEDIREF0,     0xFF        },
	{ NXP_LEDIREF1,     0xFF        },
	{ NXP_LEDIREF2,     0xFF        },
	{ NXP_LEDIREF3,     0xFF        },
	{ NXP_LEDIREF4,     0xFF        },
	{ NXP_LEDIREF5,     0xFF        },
	{ NXP_LEDIREF6,     0xFF        },
	{ NXP_LEDIREF7,     0xFF        },
	{ NXP_LEDIREF8,     0xFF        },
	{ NXP_LEDIREF9,     0xFF        },
	{ NXP_LEDIREF10,    0xFF        },
	{ NXP_LEDIREF11,    0xFF        },
	{ NXP_LEDIREF12,    0x00        },
	{ NXP_LEDIREF13,    0x00        },
	{ NXP_LEDIREF14,    0x00        },
	{ NXP_LEDIREF15,    0x00        },
};
// #else   // TI TLC59116
const wInitLedDriverStruct code InitLedTable[] =
{
	//        reg		    Data
	{	LEDMODE1, 	0x01	},
	{ 	LEDMODE2, 	0x00	},
	{  Zone4_R00,	0x00	}, // B1
	{  Zone4_G01,	0x00	}, // G1
	{  Zone4_B02,	0x00	}, // R1
	{  Zone3_R03,	0x00	}, // B2
	{  Zone3_G04,	0x00    }, // G2
	{  Zone3_B05,	0x00	}, // R2
	{  Zone2_R06,	0x00	}, // B3
	{  Zone2_G07,	0x00	}, // G3
	{  Zone2_B08,	0x00	}, // R3
	{  Zone1_R09,	0x00	}, // B4
	{  Zone1_G10,	0x00	}, // G4
	{  Zone1_B11,	0x00	}, // R4
	{  LEDPWM12,	0x00    },
	{  LEDPWM13,	0x00	},
	{  LEDPWM14,	0x00	},
	{  LEDPWM15,	0x00	},
	{ 	LEDGRPPWM, 	0x00	},
	{ 	LEDGRPFREQ, 0x00	},
	{ 	LEDOUT0, 	0xFF	},
	{	LEDOUT1,	0xFF	},
	{	LEDOUT2,	0xFF	},
	{  LEDOUT3,	0xFF	},
	{ 	SUBADR1, 	0xD2	},
	{	SUBADR2,	0xD4	},
	{	SUBADR3,	0xD8	},
	{  ALLCALLADR,	0xD0	}
	// #endif  // LED_DRIVER_USED == LED_NXP9955B
};

const BYTE code LED_Array_Table[][3] =
{
	//      R                   G                   B
	// TLC59116 array
	{ Zone1_R09-1,        Zone1_G10-1,        Zone1_B11-1 }, // LED of Zone1
	{ Zone2_R06-1,        Zone2_G07-1,        Zone2_B08-1 }, // LED of Zone2
	{ Zone3_R03-1,        Zone3_G04-1,        Zone3_B05-1 }, // LED of Zone3
	{ Zone4_R00-1,        Zone4_G01-1,        Zone4_B02-1 }, // LED of Zone4
	// NXP9955x array
	{ NXP_Zone1_R09-5,    NXP_Zone1_G10-5,    NXP_Zone1_B11-5 }, // NXP9955x LED of Zone1
	{ NXP_Zone2_R06-5,    NXP_Zone2_G07-5,    NXP_Zone2_B08-5 }, // NXP9955x LED of Zone2
	{ NXP_Zone3_R03-5,    NXP_Zone3_G04-5,    NXP_Zone3_B05-5 }, // NXP9955x LED of Zone3
	{ NXP_Zone4_R00-5,    NXP_Zone4_G01-5,    NXP_Zone4_B02-5 }, // NXP9955x LED of Zone4
};

const BYTE code omen_color_code[3][3][3] =
{
	//      Color1              Color2              Color3
	{ {0xEC, 0xDD, 0x02}, {0xEC, 0x30, 0x02}, {0xEC, 0x02, 0x02} },     // Volcano
	{ {0x02, 0xEC, 0x02}, {0x30, 0xEC, 0x02}, {0xA9, 0xEC, 0x02} },     // Jungle
	{ {0x02, 0xDD, 0xEC}, {0x30, 0x30, 0xEC}, {0xEC, 0x02, 0xEC} }      // Ocean
	// { {0xF9, 0x35, 0x0F}, {0xF9, 0x98, 0x0F}, {0xF9, 0xCE, 0x0F} },     // Volcano
	// { {0x36, 0xF9, 0x0F}, {0xA0, 0xC8, 0x0F}, {0xF9, 0xBE, 0x0F} },     // Jungle
	// { {0x0F, 0xF9, 0xF9}, {0x0F, 0x0F, 0xF9}, {0x84, 0x0F, 0xF9} }      // Ocean
};

const BYTE code Dojo_Color_code[3][3][3] =
{
	//      Color1              Color2              Color3
	{ {0xF8, 0xE8, 0x02}, {0xF8, 0x32, 0x02}, {0xF8, 0x02, 0x02} },     // Volcano
	{ {0x02, 0xF8, 0x02}, {0x32, 0xF8, 0x02}, {0xB2, 0xF8, 0x02} },     // Jungle
	{ {0x02, 0xE8, 0xF8}, {0x32, 0x32, 0xF8}, {0xF8, 0x02, 0xF8} }      // Ocean
};

const BYTE code omem_custom[4][3] =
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

const OGH_Static_18_Color code Static_18_Color[18] =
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


//-----------------------------------------------------------------------------
// OOBE_SetInit()
// set by oobe
//-----------------------------------------------------------------------------
void OOBE_PerkeyInit(XBYTE oobe_sts)
{
	if (0 == b12BootAnimation)
	{
		return;
	}

	if (RGB_KB_DET_ID == KBD_IS_4Zone)
	{
		if (TRUE == oobe_sts)
		{
			FgEC_FirstSU = 1;
			KeyboardZoneBrightness = LightBrightness = 100; // forced backlit enable
			Led_Max_Brightness = 255;
		}

		Perkey_BootAnimationGo();               // inform the perkey ready to execute the boot animation
		LED_Run_Mode = _Def_Mode_POST_4Zone_Kbd;
	}
	else
	{
		if (TRUE == oobe_sts)
		{
			// forced turn backlit on during oobe
			KeyboardZoneBrightness = LightBrightness = 100;
			Led_Max_Brightness = 255;
		}

		LED_Run_Mode = _Def_Mode_BIOS_POST;   // set boot animation start
	}

	//Fg_PerkeyBootAnimation = 0;
}

BYTE GotLightingDeivce()
{
	// check light bar ID - after EC_KB_BLON pin to read
	// Change to Board1/Board2 ID to check
	//if(Read_LBAR_ID())
	if (IS_MASK_SET(bSysFlag2, ProjectIdF) || b1ForceLightBarMount) // device for lightbar
	{
		SET_MASK(EcUseByteE0, LightBarPresent);     // Light bar ID present on BD1
		return TRUE;
	}
	else
	{
		CLEAR_MASK(EcUseByteE0, LightBarPresent);   // No Light bar ID on BD2

		//       if(CHK_KB_ID_C == 200)                      // lighting device detect time is up
		//       {
		//          LED_Run_Mode = 0;                       // non lighting device found, exit init stage.
		//      }
		if (RGB_KB_DET_ID == KBD_IS_4Zone || b2Force4ZoneKbdMount)     // got lighting device for 4Zone KBD?
		{
			return TRUE;                            // 4 zone KBD detected,  retur ture for got the lighting deivce
		}
		else if (RGB_KB_DET_ID == KBD_IS_Perkey)
		{
			return TRUE;
		}
	}

	return  FALSE;                                  // no lighting device mount now, return false
}

#define LBAR_PWROFF_TEST        FALSE               // for formal release need to set false

//-----------------------------------------------------------------------------
// Init_TI59116()
//-----------------------------------------------------------------------------
void Init_TI59116(void)
{
	BYTE i;
#if     LBAR_PWROFF_TEST
	b1ForceLightBarMount = 1;          // for test lightbar
	// b2Force4ZoneKbdMount = 1;          // for test 4 zone kbd
	EC_KB_BLON_HI();                    // for test , to force turn on Light LED power
	FgSkipLightFnKey = 1;               // for test,
	//LightBrightness = 100;              // for test,
#endif  // _LBAR_PWROFF_TEST

	if (!GotLightingDeivce()) { return; } // lightbar or 4Zone not jet detected, keep init stage. until the detection time is up

	b7LightLedOn = 1;                  // for test, force lighting on.
	//     if( FgEC_FirstSU )                  // EC power lose first time power on
	//         KeyboardZoneBrightness = 100;   // initial default set OGH brighness 100%
	SET_MASK(GamingCtrlFlag0, Keyboard_Backlight_ON);   // initial time to set timeout backlit on

	if (b6LedIcNonMount) { return; }     // no LED driver IC mount to skip init.

	ResetSMBus(SMBusCh_LED_DRIVER_IC);    //setup GPIO alternate function

	if (b4LedIcUseNXP)              // the LED driver IC is NXP9955x
	{
		Address_LED_DEIVER_IC = NXP_Address_LED_DEIVER_IC;      // assign the NXP9955x I2C address
		SMB_LedD_WrDATA[0] = NXP_LEDMODE1 | 0x80;	            //Auto-Increment from register LEDMODE1

		for (i=1; i<NXP_InitRegSize; i++)
		{
			SMB_LedD_WrDATA[i] = NXP_InitLedTable[i-1].wLedata; // Initialize the NXP9955x register
		}

		I2CLed_LEDWrLen = NXP_InitLenght;
		i = 0;
		LKB_I2C_Write(Address_LED_DEIVER_IC, LEDPWMALL, &i);    // all channel PWM set 0 as dark
		i = 0xff;
		LKB_I2C_Write(Address_LED_DEIVER_IC, LEDIREFALL, &i);    // all channel IREF set full
		LedIcType = 4;                                          // array table begin from position 3
	}
	else                            // the LED driver IC is TI TLC59116
	{
		Address_LED_DEIVER_IC = TI_Address_LED_DEIVER_IC;       // assign the NXP9955x I2C address
		SMB_LedD_WrDATA[0] = LEDMODE1 | 0x80;	                //Auto-Increment

		for (i=1; i<_InitRegSize; i++)
		{
			SMB_LedD_WrDATA[i] = InitLedTable[i-1].wLedata;
		}

		I2CLed_LEDWrLen = _InitLenght;
		LedIcType = 0;                                          // array table begin from position 0
	}

	I2CLed_LEDDriverICMode = I2C_Compatible_Write_FIFO_Start;
	SET_MASK(SMB_LedDriver_Service, LEDDriverIC_Update);
	b11LedDriverIniting = 1;
	b0AnimationOn = 0;
	b12BootAnimation = 0;

	if (RGB_KB_DET_ID == KBD_IS_4Zone || b2Force4ZoneKbdMount)
	{
		LED_Run_Mode = _Def_Mode_POST_4Zone_Kbd;        // for 4 zone kbd
		b12BootAnimation = 1; // default disable lightbar, check it after OOBE flag be set
	}
	else if (IS_MASK_SET(EcUseByteE0, LightBarPresent) || b1ForceLightBarMount)
	{
		LED_Run_Mode = _Def_Mode_BIOS_POST;             // for lightbar, _Def_Mode_Dark;
		b12BootAnimation = 1; // default disable lightbar, check it after OOBE flag be set
	}
	else if (IS_MASK_CLEAR(bSysFlag2, ProjectIdF) && RGB_KB_DET_ID == KBD_IS_Perkey)
	{
		LED_Run_Mode = _Def_Mode_BIOS_POST;
		b12BootAnimation = 1;
	}
	else
	{
		LED_Run_Mode = 0;                               // non lighting device found
	}

	//#ifdef Perkey_I2C_Support
	//    // stored keyboard backlit into ec bram, 20250114
	//    // by hp brandon's comment :
	//    if( IS_MASK_SET(MBRAM0x8E, bGetMB_Backlit) )
	//    {
	//        RamDebug(0x12);
	//        RamDebug(0x34);
	//        RamDebug(MBRAM0x8E);
	//        CLEAR_MASK(MBRAM0x8E, bGetMB_Backlit);
	//        SET_MASK(GamingCtrlFlag0, Keyboard_Backlight_ON);
	//        b12BootAnimation = 1;
	//        OOBE_PerkeyInit(TRUE);  // set boot animation here
	//        Perkey_NB_Mode(_PerkeyOOBE);
	//    }
	//#endif //Perkey_I2C_Support
}

//-----------------------------------------------------------------------------
// LED_Driver_IC_Detect()
// detect every 100ms
//-----------------------------------------------------------------------------
void LED_Driver_IC_Detect(void)     // 100ms
{
	BYTE bRetData;

	if (!b5LedIcDetected)   // Already recognized the LED driver IC?No, do detect
	{
		if (LedIcDetCount < 10)
		{
			LedIcDetCount++;                            // incrment the detect counter by 1

			if (LKB_I2C_Read(NXP_Address_LED_DEIVER_IC, NXP_LEDMODE1, &bRetData))       // to detect NXP9955B first
			{
				// got respond data, indicator the LED DRIVER IC is NXP9955B
				b4LedIcUseNXP = 1;                      // indicator the LED driver IC is NXP9955
				b5LedIcDetected = 1;
			}
			else if (LKB_I2C_Read(NXP_Address_LED_DEIVER_IC, NXP_LEDMODE1, &bRetData))       // to detect TLC59116 last
			{
				// got respond data, indicator the LED DRIVER IC is TI TLC59116
				b4LedIcUseNXP = 0;                      // indicator the LED driver IC is TLC59116
				b5LedIcDetected = 1;
			}
		}
		else                                            // over detect
		{
			b6LedIcNonMount = 0;                        // non exist any LED driver IC
			b5LedIcDetected = 1;
		}
	}
}

//-----------------------------------------------------------------------------
// GetKbd_ID()
//-----------------------------------------------------------------------------
void GetKbd_ID()
{
	RGB_KB_DET_ID = 0xAA;
	/*
	    VCH0CTL = DATVAL+SELIN_CHANNEL_0;                   // enable ADC channnel 0
	    SET_MASK(ADCCFG, ADCEN);                            // eanble ADC convert
	    for(ITempB01 = 0; ITempB01 < 33; ITempB01++)        // delay about 33*15.26us = 500us
	    {
	        WNCKR = 0x00;                                   // Delay 15.26 us
	    }
	    ADC_DataVariable[0] = ((VCH0DATM << 8) + VCH0DATL); // get ADC channel 0 data(KBD_DET_ID)
	    VCH0CTL = DATVAL+SELIN_DISABLED;                    // disable ADC 0
	    // CLEAR_MASK(ADCCFG, ADCEN);                          // disable ADC module, mark for S0 AC in ADP_ID will be unknow 0xFF issue
	*/
	ChRgbKB_DET_ID();                                   // to get KBD ID(1:4 Zone KB/3:Perkey/4:1zone kB)
}

//-----------------------------------------------------------------------------
// LightBarBrightnessControl()
// Note: brightness general control
//-----------------------------------------------------------------------------
void LightBarBrightnessControl(void)
{
	BYTE bBright = 255;

	if (IS_MASK_SET(bAPFlag1,MB_LED_TEST_EN))
	{
		Led_Max_Brightness = 255;
		return;
	}

	if (b7LightLedOn && IS_MASK_SET(EC_RAM83,bMask_oLIDS)   &&
			IS_MASK_SET(GamingCtrlFlag0, Keyboard_Backlight_ON))    // Lighting on and Lid open and sytem set backlit on by timeout
	{
		if (RGB_KB_DET_ID == KBD_IS_4Zone || b2Force4ZoneKbdMount)     //  4Zone KBD
		{
			if (IS_MASK_SET(KBBL_FLAG00, FacTestKbLED))
			{
				// force to turn on backlit to 100% in factory testing and f2 diag testing
				KBBL_LEVEL_SET = vbacklit2C18_100p;
			}

			if (!FgSkipLightFnKey) // && !GamingF2DiagMode)
			{
				switch (KBBL_LEVEL_SET)
				{
				case vbacklit2C18_100p:                         // 100% to keep current brightness set.
					bBright = 255;
					break;

				case vbacklit2C18_50p:
					bBright = 128;                               // 50% brightness set.
					break;

				case vbacklit2C18_0p:
					bBright = 0;                                // 0% brightness for lighting off
					break;

				default:
					bBright = 255;
					break;
				}
			}

			bBright = bBright * 255 / 255;    // from OGH brightness set 0-100 for(0%~100%)
			bBright = KeyboardZoneBrightness * bBright /100;    // from OGH brightness set 0-100 for(0%~100%)
		}
		else            // perkey + lightBar
		{
			if (b13OghSetSyncMode)
			{
				bBright = LightBrightness * 255 /100;               // perkey brightness (0%~100%), by Function key (DOJO for Fn+F4) , 3 stage 0(0%), 128(50%), 255(100%)
			}
			else
			{
				if (IS_MASK_SET(LightBarPreStFlag, Pre_Command_Is_OGH))
				{
					bBright = KeyboardZoneBrightness * 255  / 100;    // from OGH brightness set 0-100 for(0%~100%)
				}
				else
				{
					bBright = LightBrightness * 255 /100;               // perkey brightness (0%~100%), by Function key (DOJO for Fn+F4) , 3 stage 0(0%), 128(50%), 255(100%)
				}
			}
		}

		Led_Max_Brightness = bBright;                   // final brightness value
	}
	else
	{
		Led_Max_Brightness = 0;                         // turn off the lighting brightness
	}
}

//-----------------------------------------------------------------------------
// Kbd_4Zone_BackLit_Process()
// Note: process the 4zone kbd backlit brighness.
//-----------------------------------------------------------------------------
void Kbd_4Zone_BackLit_Process()
{
	if (b11LedDriverIniting) { return; }                                 // at LED driver IC init time, return;

	if (RGB_KB_DET_ID == KBD_IS_4Zone || b2Force4ZoneKbdMount)     //  4Zone KBD
	{
		Last4ZoneBright = Led_Max_Brightness;
		LightBarBrightnessControl();

		if (Led_Max_Brightness != Last4ZoneBright)
		{
			PreLaunchLedDriver();
		}
	}
}

//-----------------------------------------------------------------------------
// PreLaunchLedDriver()
// Note: Load Driver IC Data here.
//-----------------------------------------------------------------------------
void PreLaunchLedDriver(void)
{
	LightBarBrightnessControl();                        // to get the final brightness value

	if (b4LedIcUseNXP)              // the LED driver IC is NXP9955x
	{
		SMB_LedD_WrDATA[0] = NXP_LEDGRPPWM | 0x80;      //Auto-Increment
		SMB_LedD_WrDATA[1] = Led_Max_Brightness;        // LEDGRPPWM
		SMB_LedD_WrDATA[2] = 0x00;                      // LEDGRPFREQ non used
	}
	else                            // the LED driver IC is TI TLC59116
	{
		SMB_LedD_WrDATA[0]  = LEDPWM0 | 0x80;           //Auto-Increment
		SMB_LedD_WrDATA[16] = 0x00;                     // PWM15
		SMB_LedD_WrDATA[17] = Led_Max_Brightness;       // LEDGRPPWM
	}

	I2CLed_LEDDriverICMode = I2C_Compatible_Write_FIFO_Start;
	I2CLed_LEDWrLen = _PWMControlLength;
	SET_MASK(SMB_LedDriver_Service, LEDDriverIC_Update);
}

//-----------------------------------------------------------------------------
// rand()
//-----------------------------------------------------------------------------
#define RAND_MAX(x)		((x)+1)

BYTE rand(void)	 			// 	used dwOEM_TMP_VAR1, dwOEM_TMP_VAR2, dwOEM_TMP_VAR3
{
	return  TL0+TL1+TH0;            // timer0 and timer1 counter
	// LWORD   dwOEM_TMP_VAR1, dwOEM_TMP_VAR2, dwOEM_TMP_VAR3, dwSeekRand;
	//     dwSeekRand = (unsigned long)TL0;
	// if(dwSeekRand == 0)
	// 	dwSeekRand = 123459876;
	// dwOEM_TMP_VAR1 = dwSeekRand / 127773; 			// Hi
	// dwOEM_TMP_VAR2 = dwSeekRand % 127773;	   		// Lo
	// dwOEM_TMP_VAR3 = 16807 * dwOEM_TMP_VAR2 - 2863 * dwOEM_TMP_VAR1;
	// if( dwOEM_TMP_VAR3 && 0x80000000 )
	// 	dwOEM_TMP_VAR3 += 0x7fffffff;
	// return ( (dwSeekRand=dwOEM_TMP_VAR3) % RAND_MAX(255));
}

#include "LED_Perkey_Sync.C"
#include "LED_Effect_Breathing.C"
#include "LED_Effect_StarLight.C"
#include "LED_Effect_Shift.C"
#include "LED_Effect_Zoom.C"
#include "LED_Effect_Boot.C"
#include "LED_Effect_Boot_Kbd.C"
#include "LED_Effect_ColorCycle.C"
#include "LED_Effect_WAVE.C"
#include "LED_Effect_Static.C"
#include "LED_Effect_Sun.C"
#include "LED_Effect_Raining.C"
#include "LED_Effect_Confetti.C"
#include "LED_Effect_Audio.C"
#include "LED_Effect_Ghosting.C"
#include "LED_Effect_OMENX.C"
#include "LED_Effect_Ripple.C"
#include "LED_Effect_WarmUp.C"
#include "LED_OGH_WMI_CMD.C"

void DarkAllLED(void)
{
	BYTE i;

	for (i=0; i<_ALL_LEDs; i++)
	{
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = 0; //R
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = 0; //G
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = 0; //B
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
	LED_Mode_Flag = _Def_Mode_Dark;
}

//-----------------------
// Factory test Light Bar R/G/B LED
// Red   0x01
// Green 0x02
// Blue  0x03
//-----------------------
void FactoryAllLED(XBYTE Color)
{
	BYTE i, ValueR, ValueG, ValueB;
	LED_Run_Mode = _Def_Mode6_Static;       // change effect mode to static mode
	ValueR = ValueG = ValueB = 0x00;

	if (Color == 0x01)
	{
		// Red
		ValueR = 255;
	}
	else if (Color == 0x02)
	{
		// Green
		ValueG = 255;
	}
	else
	{
		// Blue
		ValueB = 255;
	}

	for (i=0; i<_ALL_LEDs; i++)
	{
		LedZone[i].bRed = ValueR;   //R
		LedZone[i].bGreen = ValueG; //G
		LedZone[i].bBlue = ValueB;  //B
	}

	/* force to turn on backlit to 100% in factory testing */
	KeyboardZoneBrightness = 100;
	KBBL_LEVEL_SET = vbacklit2C18_100p;
	SET_MASK(GamingCtrlFlag0, Keyboard_Backlight_ON);
}

/*-----------------------------------------------------------------------------
 * @description - Process LED Effect - R, G, B Color
 * @function - Service_Led_Main_Func
 * @upstream - Hook_Timer2_5msEvent()	- 2.5ms hook
 * @input    - None
 * @return   - None
 *---------------------------------------------------------------------------*/
void Service_Led_Main_Func(void)    // 10ms
{
	Led_Main_TimeBase ++;

	if (Led_Main_TimeBase > 199)
	{
		Led_Main_TimeBase = 0;
	}

	switch (LED_Run_Mode)
	{
	case _Def_Mode1_Breathing:			// 0x01 - Breathing
		Breathing_1_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode2_ColorCycle:         // 0x02 - Color Cycle
		Color_Cycle_2_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode3_Wave:	    		// 0x03 - Color Wave
		Wave_3_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode4_Swipe:				// 0x04 - Shift change to swipe
		Shift_4_Init(_Shift_Shift);
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode5_Zoom: 				// 0x05 - Zoom
		Zoom_5_Init(_Zoom_Zoom);
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode6_Static:				// 0x06 - Static
		Static_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode7_Star:               // 0x07 - Star
		Star_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode8_Wave:	// Test Only
		Shift_4_Init(_Shift_Wave);
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Init:                    // 9
		Init_TI59116();
		break;

	case _Def_Mode_BIOS_POST:               // 10
		BIOS_POST_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_POST_4Zone_Kbd:          // 21
		BIOS_POST_Kbd_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Dark:                    // 11
		DarkAllLED();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Sun:                     //12
		Sun_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode13_Sync:                  // 13
		WithPerkeySync_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Confetti:                // 14
		Confetti_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Audio:                   // 15
		Audio_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Ghosting:                // 16
		Ghosting_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_OmenX:                   // 17
		OmenX_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Ripple:                  // 18
		Ripple_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_Raining:                 // 19
		Raining_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode20_AnimationOn:           // 20 lightbar animation on,  warming up
		WarmUp_Init();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_White:                   // 22 lighting static white
		LightingStaticWhite_Init();
		LED_Run_Mode = 0xFF;
		break;
	}

	switch (LED_Mode_Flag)
	{
	case _Def_Mode1_Breathing:
		Breathing_Service();
		break;

	case _Def_Mode2_ColorCycle:         // 2
		Color_Cycle_2_Service();
		break;

	case _Def_Mode3_Wave:
		Wave_3_Service();
		break;

	case _Def_Mode4_Swipe:
		Shift_4_Service(_Shift_Shift);          // effect as swipe
		break;

	case _Def_Mode5_Zoom:
		Zoom_Service(LED_Zoom.Direct);
		break;

	case _Def_Mode6_Static:
		Static_Service();
		break;

	case _Def_Mode7_Star:
		Star_Service();
		break;

	case _Def_Mode8_Wave:
		Shift_4_Service(_Shift_Wave);
		break;

	case _Def_Mode_BIOS_POST:               // 10
		BIOS_POST_Service();
		break;

	case _Def_Mode_POST_4Zone_Kbd:          // 21
		BIOS_POST_Kbd_Service();
		break;

	case _Def_Mode_Sun:                     // 12
		Sun_Service();
		break;

	case _Def_Mode13_Sync:                  // 13
		WithPerkeySync_Service();
		break;

	case _Def_Mode_Confetti:                // 14
		Confetti_Service();
		break;

	case _Def_Mode_Audio:                   // 15
		Audio_Service();
		break;

	case _Def_Mode_Ghosting:                // 16
		Ghosting_Service();
		break;

	case _Def_Mode_OmenX:                   // 17
		OmenX_Service();
		break;

	case _Def_Mode_Ripple:                  // 18
		Ripple_Service();
		break;

	case _Def_Mode_Raining:                 // 19
		Raining_Service();
		break;

	case _Def_Mode20_AnimationOn:           // 20 lightbar animation on,  warming up
		WarmUp_Service();
		LED_Run_Mode = 0xFF;
		break;

	case _Def_Mode_White:                   // 22 lighting static white
		LightingStaticWhite_Service();
		LED_Run_Mode = 0xFF;
		break;
	}
}

BYTE IsLedPatternChange()
{
	BYTE i;

	if (b11LedDriverIniting) { return TRUE; }        // at init time , don't check pattern data.

	if (LED_Mode_Flag != _Def_Mode13_Sync)
	{
		for (i=0; i<32; i++)
		{
			if (Last_SMB_LedD_WrDATA[i] != SMB_LedD_WrDATA[i])
			{
				break;
			}
		}

		if (i >= 32) { return FALSE; }              // if all the same, don't issue sMBUS to LED driver.
	}

	std_memcpy(&Last_SMB_LedD_WrDATA[0], &SMB_LedD_WrDATA[0], 32);
	return TRUE;
}

void StepByStepDebug(void)
{
	if (LogTest(0x0170))
	{
		while (LogTest(0x017F) == 0);

		LogTest(0x017F) = 0;
	}
}

void SMBusAHousekeeper(void)    // 10ms
{
	BYTE f;
	Perkey_BacklitBrightness();                             // to monitor the Fn+F4 brightness change?

	if (IS_MASK_CLEAR(bSysFlag2, ProjectIdF) && RGB_KB_DET_ID == KBD_IS_Perkey)	{ return; }

	Kbd_4Zone_BackLit_Process();

	if (IS_MASK_SET(SMB_LedDriver_Service, LEDDriverIC_Update))
	{
		switch (I2CLed_LEDDriverICMode)
		{
		case I2C_Compatible_Write_FIFO_Start:

			// StepByStepDebug();                       // only test used
			if (!IsLedPatternChange()) { break; }           // no data chagne , do nothing, return.

			f = I2C_CHx_WrStream(SMBusCh_LED_DRIVER_IC,
								 Address_LED_DEIVER_IC,
								 &SMB_LedD_WrDATA[0],
								 I2CLed_LEDWrLen,0);

			if ((I2CLed_LEDWrLen == _InitLenght || I2CLed_LEDWrLen == NXP_InitLenght) && !f)
			{
				LED_Run_Mode = _Def_Mode_Init;    // initial fialure, re-initial TI59116
			}

			b11LedDriverIniting = 0;
			I2CLed_LEDDriverICMode = I2C_Compatible_Write_FIFO_wait;
			break;

		case I2C_Compatible_Write_FIFO_wait:
			break;

		case I2C_Compatible_Write_FIFO_Done:
			I2CLed_LEDDriverICMode = I2C_Compatible_Write_FIFO_Stop;
			CLEAR_MASK(SMB_LedDriver_Service, LEDDriverIC_Update);
			break;

		default:
			break;
		}
	}
}

#endif /* TI59116_Support */

#endif
