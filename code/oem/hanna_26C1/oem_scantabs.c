/*-----------------------------------------------------------------
 * TITLE: OEM_SCANTABS.C - RC Table(s) for Scan Matix
 *
 * Copyright (c) 1983-2007, Insyde Software Corporation. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Insyde Software Corporation.
 *----------------------------------------------------------------*/
/* Include all header file */
#include "..\include.h"
#include "oem_include.h"

/*
 * Local Parameter Process Definition
 */
#define DEBUG_KEY_SCAN			FALSE
//#define WEB_OS_SUPPORT

/*
 * Depends on parameter definition
 */
#if (DEBUG_KEY_SCAN)
	#define KSCAN_RamDebug(x)		RamDebug(x)
#else
	#define KSCAN_RamDebug(x)   	{}
#endif
/**
     MY0   MY1    MY2    MY3    MY4    MY5    MY6    MY7    MY8    MY9    MY10   MY11   MY12   MY13   MY14   MY15
   +------+------+------+------+------+------+------+------+------+------+------+------+------+------+------+------+
MX0|      |      |      |      | RAlt | Esc  | F1   | F2   | F3   |  F4  |  F5  |  F6  |  F7  |  F8  |  F9  | F10  |
   |      |      |      |      | [62] |[110] |[112] |[113] |[114] |[115] |[116] |[117] |[118] |[119] |[120] |[121] |
---+------+------+------+------+------+------+------+------+------+------+------+------+------+------+------+------+
MX1|      |      | LWIN |      |      |      |Backsp|Insert|      | =+   | JP_1 |      |  Co  |DELET |PrtSc |PLAY  |
   |      |      | [127]|      |      |      | [15] |[126] |      | [13] | [14] |      | pilot| [76] |[128] |[125] |
---+------+------+------+------+------+------+------+------+------+------+------+------+------+------+------+------+
MX2|      |LCtrl |      |      |      |  `~  |      | 6^   | 7&   |  8*  |  9(  |  0)  | -_   |ENTER |Calcul|      |
   |      | [58] |      |      |      | [1]  |      | [7]  | [8]  | [9]  | [10] | [11] | [12] | [43] | [75] | [80] |
---+------+------+------+------+------+------+------+------+------+------+------+------+------+------+------+------+
MX3|      |      |      |      |      | TAB  |  T   |  Y   |  U   |  I   |  O   |  P   | [{   |  ]}  |Print |      |
   |      |      |      |      |      | [16] | [21] | [22] | [23] | [24] | [25] | [26] | [27] | [28] |[124] | [81] |
---+------+------+------+------+------+------+------+------+------+------+------+------+------+------+------+------+
MX4|      |RCTRL |      |      |      |CapsLk|  <,  |  H   |  J   |  K   |  L   |  ;:  | '"   |  \|  |7/HOME| 8/UP |
   |      |[64]  |      |      |      | [30] | [53] | [36] | [37] | [38] | [39] | [40] | [41] |[29/42| [91] | [96] |
---+------+------+------+------+------+------+------+------+------+------+------+------+------+------+------+------+
MX5|      |      |      |LShift|      |      |  X   | 6/RT |  B   |  N   |  M   |      | >.   |  /?  |4/LEFT|  5   |
   |      |      |      | [44] |      | [45] | [47] |[102] | [50] | [51] | [52] |      | [54] | [55] | [92] | [97] |
---+------+------+------+------+------+------+------+------+------+------+------+------+------+------+------+------+
MX6|      |      |      |      | LAlt | Fn   | JP_2 |1/END |2/DOWN|0/INS |./DEL | JP_4 | JP_5 | Ro   |MouseR| R-FN |
   |      |      |      |      | [60] | [59] |[131] | [93] | [98] | [99] |[104] |[132] |[133] | [56] |[129] |[59-1]|
---+------+------+------+------+------+------+------+------+------+------+------+------+------+------+------+------+
MX7|  1!  |      |      |RShift|      | 2@   | 3#   | 4$   | Left | UP   | Down |RIGHT | 5%   |  G   |  Z   |  C   |
   | [2]  |      |      | [57] |      | [3]  | [4]  | [5]  | [79] | [83] | [84] | [89] | [6]  | [35] | [46] | [48] |
---+------+------+------+------+------+------+------+------+------+------+------+------+------+------+------+------+
**/


// For HP Small keyboard
const UINT8 Keyboard_Tables[] =
{
	// 0    1    2    3    4    5    6    7    8    9    A    B    C    D    E    F
	0x00,0x00,0x00,0x00,0x8B,0xEC,0xAD,0xAE,0xAF,0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,
	0x00,0x00,0x82,0x00,0x00,0x00,0x66,0xE3,0x00,0x55,0x6A,0x00,0xC1,0xE2,0xF2,0xF8,
	0x00,0x8C,0x00,0x00,0x00,0x0E,0x00,0x36,0x3D,0x3E,0x46,0x45,0x4E,0x5A,0xF5,0xE8,
	0x00,0x00,0x00,0x00,0x00,0x0D,0x2C,0x35,0x3C,0x43,0x44,0x4D,0x54,0x5B,0x91,0xEB,
	0x00,0x8D,0x00,0x00,0x00,0x58,0x41,0x33,0x3B,0x42,0x4B,0x4C,0x52,0x5D,0x6C,0x75,
	0x00,0x00,0x00,0x88,0x00,0x61,0x22,0x74,0x32,0x31,0x3A,0x00,0x49,0x4A,0x6B,0x73,
	0x00,0x00,0x00,0x00,0x8A,0x8E,0x67,0x69,0x72,0x70,0x71,0x64,0x13,0x51,0x84,0x90,
	0x16,0x00,0x00,0x89,0x00,0x1E,0x26,0x25,0xE6,0xE4,0xE5,0xE7,0x2E,0x34,0x1A,0x21,
};

const UINT8 Keyboard_US2_Tables[] =
{
#if 1
	// 0    1    2    3    4    5    6    7    8    9    A    B    C    D    E    F
	0x00,0x00,0x00,0x00,0x8B,0xEC,0xAD,0xAE,0xAF,0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,
	0x00,0x00,0x82,0x00,0x00,0x00,0x66,0xE3,0x00,0x55,0x6A,0x00,0xC1,0xE2,0xF2,0xF8,
	0x00,0x8C,0x00,0x00,0x00,0x0E,0x00,0x36,0x3D,0x3E,0x46,0x45,0x4E,0x5A,0xF5,0xE8,
	0x00,0x00,0x00,0x00,0x00,0x0D,0x2C,0x35,0x3C,0x43,0x44,0x4D,0x54,0x5B,0x91,0xEB,
	0x00,0x8D,0x00,0x00,0x00,0x58,0x41,0x33,0x3B,0x42,0x4B,0x4C,0x52,0x5D,0x6C,0x75,
	0x00,0x00,0x00,0x88,0x00,0x61,0x22,0x74,0x32,0x31,0x3A,0x00,0x49,0x4A,0x6B,0x73,
	0x00,0x00,0x00,0x00,0x8A,0x8E,0x67,0x69,0x72,0x70,0x71,0x64,0x13,0x51,0x84,0x90,
	0x16,0x00,0x00,0x89,0x00,0x1E,0x26,0x25,0xE6,0xE4,0xE5,0xE7,0x2E,0x34,0x1A,0x21,
#else
	//  Scanner Table 1
	//    0    1    2    3    4    5    6    7    8    9    A    B    C    D    E    F
	0x00,0x00,0x00,0x00,0x8B,0xEC,0xAD,0xAE,0xAF,0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,
	0x00,0x00,0x82,0x00,0x00,0x00,0x66,0xF2,0x00,0x55,0x6A,0x00,0x00,0xE2,0xF4,0xF5,
	0x00,0x8C,0x00,0x00,0x00,0x0E,0x00,0x36,0x3D,0x3E,0x46,0x45,0x4E,0x5A,0xE3,0xE8,
	0x00,0x00,0x00,0x00,0x00,0x0D,0x2C,0x35,0x3C,0x43,0x44,0xF1,0x54,0x5B,0x91,0xEB,	/* Fn + P */
	0x00,0xC1,0x00,0x00,0x00,0x58,0xBC,0x33,0x3B,0x42,0xF7,0x4C,0x52,0x5D,0x6C,0x75,	/* ALT+53 and Fn+L key*/
	0x00,0x00,0x00,0x88,0x00,0x61,0x22,0x74,0x32,0x31,0x3A,0x00,0xBD,0x4A,0x6B,0x73,
	0x00,0x00,0x00,0x00,0x8A,0x8E,0x67,0x69,0x72,0x70,0x71,0x64,0x13,0x51,0x84,0x61,
	0x16,0x00,0x00,0x89,0x00,0x1E,0x26,0x25,0xE6,0x98,0x99,0xE7,0x2E,0x34,0x1A,0x21,
#endif
};

const UINT8 Keyboard_US6_Tables[] =
{
#if 1
	// 0    1    2    3    4    5    6    7    8    9    A    B    C    D    E    F
	0x00,0x00,0x00,0x00,0x8B,0xEC,0xAD,0xAE,0xAF,0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,
	0x00,0x00,0x82,0x00,0x00,0x00,0x66,0xE3,0x00,0x55,0x6A,0x00,0xC1,0xE2,0xF2,0xF8,
	0x00,0x8C,0x00,0x00,0x00,0x0E,0x00,0x36,0x3D,0x3E,0x46,0x45,0x4E,0x5A,0xF5,0xE8,
	0x00,0x00,0x00,0x00,0x00,0x0D,0x2C,0x35,0x3C,0x43,0x44,0x4D,0x54,0x5B,0x91,0xEB,
	0x00,0x8D,0x00,0x00,0x00,0x58,0x41,0x33,0x3B,0x42,0x4B,0x4C,0x52,0x5D,0x6C,0x75,
	0x00,0x00,0x00,0x88,0x00,0x61,0x22,0x74,0x32,0x31,0x3A,0x00,0x49,0x4A,0x6B,0x73,
	0x00,0x00,0x00,0x00,0x8A,0x8E,0x67,0x69,0x72,0x70,0x71,0x64,0x13,0x51,0x84,0x90,
	0x16,0x00,0x00,0x89,0x00,0x1E,0x26,0x25,0xE6,0xE4,0xE5,0xE7,0x2E,0x34,0x1A,0x21,
#else
	//    0    1    2    3    4    5    6    7    8    9    A    B    C    D    E    F
	0x00,0x00,0x00,0x00,0xBF,0xEC,0xAD,0xAE,0xAF,0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,
	0x00,0x00,0x82,0x00,0x00,0x00,0x66,0xF2,0x00,0x55,0x6A,0x00,0x00,0xE2,0xF4,0xF5,
	0x00,0x8C,0x00,0x00,0x00,0x0E,0x00,0x36,0x3D,0x3E,0x46,0x45,0x4E,0x5A,0xE3,0xE8,
	0x00,0x00,0x00,0x00,0x00,0x0D,0x2C,0x35,0x3C,0x43,0x44,0xF1,0x54,0x5B,0x91,0xEB,	/* Fn + P */
	0x00,0xC1,0x00,0x00,0x00,0x58,0x41,0x33,0x3B,0x42,0x4B,0x4C,0x52,0x5D,0x6C,0x75,
	0x00,0x00,0x00,0x88,0x00,0x61,0x22,0x74,0x32,0x31,0x3A,0x00,0x49,0x4A,0x6B,0x73,
	0x00,0x00,0x00,0x00,0xBE,0x8E,0x67,0x69,0x72,0x70,0x71,0x64,0x13,0x51,0x84,0x90,
	0x16,0x00,0x00,0x89,0x00,0x1E,0x26,0x25,0xE6,0x98,0x99,0xE7,0x2E,0x34,0x1A,0x21,
#endif
};

const UINT8 Keyboard_BZ_Tables[] =
{
#if 1
	// 0    1    2    3    4    5    6    7    8    9    A    B    C    D    E    F
	0x00,0x00,0x00,0x00,0x8B,0xEC,0xAD,0xAE,0xAF,0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,
	0x00,0x00,0x82,0x00,0x00,0x00,0x66,0xE3,0x00,0x55,0x6A,0x00,0xC1,0xE2,0xF2,0xF8,
	0x00,0x8C,0x00,0x00,0x00,0x0E,0x00,0x36,0x3D,0x3E,0x46,0x45,0x4E,0x5A,0xF5,0xE8,
	0x00,0x00,0x00,0x00,0x00,0x0D,0x2C,0x35,0x3C,0x43,0x44,0x4D,0x54,0x5B,0x91,0xEB,
	0x00,0x8D,0x00,0x00,0x00,0x58,0x41,0x33,0x3B,0x42,0x4B,0x4C,0x52,0x5D,0x6C,0x75,
	0x00,0x00,0x00,0x88,0x00,0x61,0x22,0x74,0x32,0x31,0x3A,0x00,0x49,0x4A,0x6B,0x73,
	0x00,0x00,0x00,0x00,0x8A,0x8E,0x67,0x69,0x72,0x70,0x71,0x64,0x13,0x51,0x84,0x90,
	0x16,0x00,0x00,0x89,0x00,0x1E,0x26,0x25,0xE6,0xE4,0xE5,0xE7,0x2E,0x34,0x1A,0x21,
#else
	//  Scanner Table 1
	// 0    1    2    3    4    5    6    7    8    9    A    B    C    D    E    F
	0x00,0x00,0x00,0x00,0x8B,0xEC,0xAD,0xAE,0xAF,0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,
	0x00,0x00,0x82,0x00,0x00,0x00,0x66,0xF2,0x00,0x55,0x6A,0x00,0x00,0xE2,0xF4,0xF5,
	0x00,0x8C,0x00,0x00,0x00,0x0E,0x00,0x36,0xBA,0xBB,0x46,0x45,0x4E,0x5A,0xE3,0xE8,
	0x00,0x00,0x00,0x00,0x00,0x0D,0x2C,0x35,0x3C,0x43,0x44,0xF1,0x54,0x5B,0x91,0xEB,	/* Fn + P */
	0x00,0xC1,0x00,0x00,0x00,0x58,0x41,0x33,0x3B,0x42,0xF7,0x4C,0x52,0x5D,0x6C,0x75,	/* Fn+L key*/
	0x00,0x00,0x00,0x88,0x00,0x61,0x22,0x74,0x32,0x31,0x3A,0x00,0x49,0x51,0x6B,0x73,
	0x00,0x00,0x00,0x00,0x8A,0x8E,0x67,0x69,0x72,0x70,0x71,0x64,0x13,0x51,0x84,0x4A,
	0x16,0x00,0x00,0x89,0x00,0x1E,0x26,0x25,0xE6,0x98,0x99,0xE7,0x2E,0x34,0x1A,0x21,
#endif
};

/**
	 MY16  MY17
   +------+------+
MX0| F11  | F12  |
   |[122] |[123] |
---+------+------+
MX1|	  |NumLck|
   |	  | [90] |
---+------+------+
MX2|PageUp| /	 |
   | [85] | [95] |
---+------+------+
MX3|PageDn|  *	 |
   | [86] |[100] |
---+------+------+
MX4|9/PgUp|  -	 |
   |[101] |[105] |
---+------+------+
MX5|	  |  +	 |
   |	  |[106] |
---+------+------+
MX6|3/PgDn|NumEnt|
   |[103] |[108] |
---+------+------+
MX7|  V   |Space |
   | [49] | [61] |
---+------+------+
**/

const UINT8 Ext_Keyboard_Tables[] =
{
	//16   17   18          // 19X8 Scan Table
	0xB7,0xB8,/*q*/0x15,
	0x00,0x77,/*w*/0x1D,
	0xE9,0xED,/*e*/0x24,
	0xEA,0x7C,/*r*/0x2D,
	0x7D,0x7B,/*a*/0x1C,
	0x00,0xF6,/*s*/0x1B,
	0x7A,0x81,/*d*/0x23,
	0x2A,0x29,/*f*/0x2B,
};

//-----------------------------------------------------------------
// The function of checking boot hotkey
//-----------------------------------------------------------------
//#define Crisiskey_Comb_B      		0x8E  	// Fn
//#define Crisiskey_LWin      		0xEC 	// ESC
#define Crisiskey_Comb_B        0x32    // Combination "B" key
#define Crisiskey_LWin         	0x82    // "Left Window" key
#define Crisiskey_F11         	0xB7    // 'F11'
#define Crisiskey_LCtrl         0x8C    // "Left Ctrl
#define Crisiskey_LAlt         	0x8A    // "Left Alt
#define Crisiskey_RCtrl         0x8D    // "Right Ctrl
#define Crisiskey_RAlt         	0x8B    // "Right Alt

#define Debugkey_D          	0x23    // "D" key
#define Startup_Esc         	0xEC    // ESC
#define ClearCMOS_V       		0x2A    // "V" key
#define Ship_Storage_LWin       0x82    // "Left Window" key
#define Ship_storage_BS      	0x66    // "Backspace" key

#define BIOS_Menu_LCtrl    		0x8C    // "Left Ctrl" key
#define BIOS_Menu_F10     		0xB6    // "F10" key

#ifdef UART_DEBUG
/*
 *
 */
void TxMsg_PState_Event_8E(UINT8 Value)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_Power))
	{
		static const char msgQ8E[] = "Q8E event, Power State:%d \n\r ";
		my_print2(0, msgQ8E, Value);
	}
}

/*
 *
 */
void TxMsg_PState_Event_8F(UINT8 Value)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_Power))
	{
		static const char msgQ8F[] = "Q8F event, Power State:%d \n\r ";
		my_print2(0, msgQ8F, Value);
	}
}
#endif

/**
 * @brief Handles the Crisis Hotkey Combination B event.
 *
 * This function updates the status of the crisis key based on the event type.
 * If the event is BREAK_EVENT, it clears the corresponding bit in u8CRISIS_KEY_STATUS.
 * If the event is MAKE_EVENT, it sets the corresponding bit in u8CRISIS_KEY_STATUS.
 *
 * @param event The event type, expected to be either BREAK_EVENT or MAKE_EVENT.
 */
void CrisisHotkey_Comb_B(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		u8CRISIS_KEY_STATUS &= (~0x01);
	}
	else if (event == MAKE_EVENT)
	{
		u8CRISIS_KEY_STATUS |= 0x01;
	}
}

/**
 * @brief Handles the Crisis Hotkey event for the Left Windows (LWin) key.
 *
 * This function updates the global crisis key status variable (`u8CRISIS_KEY_STATUS`)
 * based on the event type for the LWin key. If the event is a key release (`BREAK_EVENT`),
 * it clears the corresponding bit (bit 2, mask 0x04). If the event is a key press (`MAKE_EVENT`),
 * it sets the corresponding bit.
 *
 * @param event The event type for the LWin key. Expected values are `BREAK_EVENT` for key release
 *              and `MAKE_EVENT` for key press.
 */
void CrisisHotkey_LWin(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		u8CRISIS_KEY_STATUS &= (~0x04);
	}
	else if (event == MAKE_EVENT)
	{
		u8CRISIS_KEY_STATUS |= 0x04;
	}
}

/**
 * @brief Handles the Left Control (LCtrl) key events for the Crisis Hotkey feature.
 *
 * This function updates the status of the Crisis Hotkey when the Left Control key
 * is pressed (MAKE_EVENT) or released (BREAK_EVENT). It manipulates the status
 * step and key status variables using bitwise operations to track the key state.
 *
 * @param event The key event type. Expected values:
 *              - MAKE_EVENT: Indicates the key is pressed.
 *              - BREAK_EVENT: Indicates the key is released.
 *
 * Global Variables Modified:
 * - u8CrisisKey_Status_Step: Bitfield tracking the step/status of crisis keys.
 * - u8CRISIS_KEY_STATUS: Bitfield indicating the current status of crisis keys.
 */
void CrisisHotkey_LCtrl(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		u8CrisisKey_Status_Step &= (~0x10);

		if (!(u8CrisisKey_Status_Step & 0x50))
		{
			u8CRISIS_KEY_STATUS &= (~0x10);
		}
	}
	else if (event == MAKE_EVENT)
	{
		u8CrisisKey_Status_Step |= 0x10;
		u8CRISIS_KEY_STATUS |= 0x10;
	}
}

/**
 * @brief Handles the Left Alt (LAlt) crisis hotkey events.
 *
 * This function updates the status of the crisis key when the Left Alt key event occurs.
 * It modifies the `u8CrisisKey_Status_Step` and `u8CRISIS_KEY_STATUS` variables based on
 * whether the event is a key press (MAKE_EVENT) or key release (BREAK_EVENT).
 *
 * @param event The key event type. Should be either MAKE_EVENT (key press) or BREAK_EVENT (key release).
 *
 * - On BREAK_EVENT:
 *   - Clears the 0x20 bit in `u8CrisisKey_Status_Step`.
 *   - If neither the 0x20 nor 0x80 bits are set in `u8CrisisKey_Status_Step`, clears the 0x20 bit in `u8CRISIS_KEY_STATUS`.
 * - On MAKE_EVENT:
 *   - Sets the 0x20 bit in both `u8CrisisKey_Status_Step` and `u8CRISIS_KEY_STATUS`.
 */
void CrisisHotkey_LAlt(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		u8CrisisKey_Status_Step &= (~0x20);

		if (!(u8CrisisKey_Status_Step & 0xA0))
		{
			u8CRISIS_KEY_STATUS &= (~0x20);
		}
	}
	else if (event == MAKE_EVENT)
	{
		u8CrisisKey_Status_Step |= 0x20;
		u8CRISIS_KEY_STATUS |= 0x20;
	}
}

/**
 * @brief Handles the Right Control (RCtrl) crisis hotkey events.
 *
 * This function updates the crisis key status variables based on the event type
 * (MAKE_EVENT or BREAK_EVENT) for the Right Control key. It sets or clears specific
 * bits in the status variables to reflect the current state of the key.
 *
 * @param event The event type for the RCtrl key. Expected values:
 *              - MAKE_EVENT: Key is pressed.
 *              - BREAK_EVENT: Key is released.
 *
 * Global Variables Modified:
 * - u8CrisisKey_Status_Step: Bitmask updated to track key state.
 * - u8CRISIS_KEY_STATUS: Bitmask updated to indicate crisis key status.
 */
void CrisisHotkey_RCtrl(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		u8CrisisKey_Status_Step &= (~0x40);

		if (!(u8CrisisKey_Status_Step & 0x50))
		{
			u8CRISIS_KEY_STATUS &= (~0x10);
		}
	}
	else if (event == MAKE_EVENT)
	{
		u8CrisisKey_Status_Step |= 0x40;
		u8CRISIS_KEY_STATUS |= 0x10;
	}
}

/**
 * @brief Handles the crisis hotkey event for the Right Alt (RAlt) key.
 *
 * This function updates the status of crisis key handling based on the event type
 * (MAKE_EVENT for key press, BREAK_EVENT for key release). It manipulates the
 * u8CrisisKey_Status_Step and u8CRISIS_KEY_STATUS variables to reflect the current
 * state of the RAlt key in the crisis key detection logic.
 *
 * @param event The event type, typically MAKE_EVENT (key press) or BREAK_EVENT (key release).
 */
void CrisisHotkey_RAlt(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		u8CrisisKey_Status_Step &= (~0x80);

		if (!(u8CrisisKey_Status_Step & 0xA0))
		{
			u8CRISIS_KEY_STATUS &= (~0x20);
		}
	}
	else if (event == MAKE_EVENT)
	{
		u8CrisisKey_Status_Step |= 0x80;
		u8CRISIS_KEY_STATUS |= 0x20;
	}
}

/**
 * @brief Handles the F11 crisis hotkey event + power button to toggle BIOS recovery mode.
 *
 * This function is triggered when the F11 hotkey event occurs. Depending on the event type,
 * it sets or clears the BIOS recovery mode flag in the u8BIOS_OPTION_MODE variable.
 *
 * @param event The type of key event. Expected values:
 *              - MAKE_EVENT: Key is pressed, enables BIOS recovery mode.
 *              - BREAK_EVENT: Key is released, disables BIOS recovery mode.
 */
void CrisisHotkey_F11(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		CLEAR_MASK(u8BIOS_OPTION_MODE, bios_recovery_mode);
	}
	else if (event == MAKE_EVENT)
	{
		SET_MASK(u8BIOS_OPTION_MODE, bios_recovery_mode);
	}
}

/**
 * @brief Handles the debug hotkey D event.
 *
 * This function updates the crisis key status based on the received event.
 * If the event is BREAK_EVENT, it clears the corresponding bit in u8CRISIS_KEY_STATUS.
 * If the event is MAKE_EVENT, it sets the corresponding bit in u8CRISIS_KEY_STATUS.
 *
 * @param event The event type (e.g., MAKE_EVENT or BREAK_EVENT).
 */
void DebugHotkey_D(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		u8CRISIS_KEY_STATUS &= (~0x02);
	}
	else if (event == MAKE_EVENT)
	{
		u8CRISIS_KEY_STATUS |= 0x02;
	}
}

/**
 * @brief Handles the ESC hotkey debug event.
 *
 * This function processes the ESC hotkey event by setting or clearing
 * the `bios_power_esc_mode` bit in the `u8BIOS_OPTION_MODE` variable,
 * depending on whether the event is a key press (MAKE_EVENT) or key release (BREAK_EVENT).
 *
 * @param event The event type, expected to be either MAKE_EVENT (key press)
 *              or BREAK_EVENT (key release).
 */
void DebugHotkey_Esc(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		CLEAR_MASK(u8BIOS_OPTION_MODE, bios_power_esc_mode);
	}
	else if (event == MAKE_EVENT)
	{
		SET_MASK(u8BIOS_OPTION_MODE, bios_power_esc_mode);
	}
}

/**
 * @brief Handles the debug hotkey event for the 'V' key.
 *
 * This function updates the crisis key status based on the received event.
 * If the event is BREAK_EVENT, it clears the highest bit (0x80) of u8CRISIS_KEY_STATUS.
 * If the event is MAKE_EVENT, it sets the highest bit (0x80) of u8CRISIS_KEY_STATUS.
 *
 * @param event The event type, typically MAKE_EVENT or BREAK_EVENT, indicating key press or release.
 */
void DebugHotkey_V(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		u8CRISIS_KEY_STATUS &= (~0x80);
	}
	else if (event == MAKE_EVENT)
	{
		u8CRISIS_KEY_STATUS |= (0x80);
	}
}

/**
 * @brief Sets or clears the battery Ship/Storage mode  window hotkey flag based on the event.
 *
 * This function updates the `u8SHIP_HotKey` variable by setting or clearing
 * its least significant bit (bit 0) depending on the input event.
 *
 * @param event The event type that triggers the hotkey update.
 *              - If `event` is `BREAK_EVENT`, the hotkey flag is cleared.
 *              - If `event` is `MAKE_EVENT`, the hotkey flag is set.
 *
 * @note Assumes `u8SHIP_HotKey` is a global variable and `BREAK_EVENT` and `MAKE_EVENT`
 *       are defined event constants.
 */
void Ship_Storage_Set_Win(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		u8SHIP_HotKey &= (~0x01);
	}
	else if (event == MAKE_EVENT)
	{
		u8SHIP_HotKey |= (0x01);
	}
}

/**
 * @brief Sets or clears the Back Space (Bit 1) flag in the u8SHIP_HotKey variable based on the event type.
 *
 * This function modifies the second bit (bit 1, mask 0x02) of the global variable u8SHIP_HotKey.
 * - If the event is BREAK_EVENT, the bit is cleared.
 * - If the event is MAKE_EVENT, the bit is set.
 *
 * @param event The event type that determines whether to set or clear the BS flag.
 *              Expected values: BREAK_EVENT or MAKE_EVENT.
 */
void Ship_Storage_Set_BS(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		u8SHIP_HotKey &= (~0x02);
	}
	else if (event == MAKE_EVENT)
	{
		u8SHIP_HotKey |= (0x02);
	}
}

/**
 * @brief Handles the BIOS menu Left Control (LCtrl) hotkey state based on the given event.
 *
 * This function updates the `u8BIOS_Menu_HotKey` variable to reflect the state of the LCtrl hotkey.
 * If the event is `BREAK_EVENT`, the LCtrl bit (bit 0) is cleared.
 * If the event is `MAKE_EVENT`, the LCtrl bit (bit 0) is set.
 *
 * @param event The event indicating the key action. Expected values are `MAKE_EVENT` (key press)
 *              or `BREAK_EVENT` (key release).
 */
void BIOS_Setting_LCtrl(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		u8BIOS_Menu_HotKey &= (~0x01);
	}

	if (event == MAKE_EVENT)
	{
		u8BIOS_Menu_HotKey |= (0x01);
	}
}

/**
 * @brief Handles the F10 key event for BIOS settings.
 *
 * This function updates the BIOS menu hotkey status based on the received event.
 * When the BREAK_EVENT is received, it clears the F10 bit in the hotkey status.
 * When the MAKE_EVENT is received, it sets the F10 bit. If both F2 and F10 bits
 * are set (hotkey status equals 0x03), it enables the BIOS advanced mode option.
 *
 * @param event The key event type (MAKE_EVENT or BREAK_EVENT).
 */
void BIOS_Setting_F10(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		u8BIOS_Menu_HotKey &= (~0x02);
	}

	if (event == MAKE_EVENT)
	{
		u8BIOS_Menu_HotKey |= (0x02);

		if (u8BIOS_Menu_HotKey == 0x03)
		{
			SET_MASK(u8BIOS_OPTION_MODE, bios_advance_mode);
		}
	}
}

const sBootHotKeyStruct asBootHotKeyStruct[]=
{
	{ Crisiskey_Comb_B	, CrisisHotkey_Comb_B	},
	{ Crisiskey_LWin	, CrisisHotkey_LWin		},
	{ Crisiskey_F11		, CrisisHotkey_F11		},
	{ Crisiskey_LCtrl	, CrisisHotkey_LCtrl	},
	{ Crisiskey_LAlt	, CrisisHotkey_LAlt		},
	{ Crisiskey_RCtrl	, CrisisHotkey_RCtrl	},
	{ Crisiskey_RAlt	, CrisisHotkey_RAlt		},
	{ Debugkey_D		, DebugHotkey_D			},
	{ Startup_Esc		, DebugHotkey_Esc		},
	{ ClearCMOS_V		, DebugHotkey_V			},
};

const sBootHotKeyStruct asS5HotKeyStruct[]=
{
	{ Ship_Storage_LWin	, Ship_Storage_Set_Win	},
	{ Ship_storage_BS	, Ship_Storage_Set_BS	},
};
const sBootHotKeyStruct asBIOSdebugHotKeyStruct[]=
{
	{ BIOS_Menu_LCtrl	, BIOS_Setting_LCtrl	},
	{ BIOS_Menu_F10		, BIOS_Setting_F10		},
};

/**
 * @brief Checks if a boot hotkey event matches any registered hotkey and executes its associated function.
 *
 * This function iterates through the array of boot hotkey structures (`asBootHotKeyStruct`),
 * comparing the provided `matrix` value with each entry's `matrix` field. If a match is found,
 * the corresponding function pointer (`pfunction`) is called with the given `event` parameter.
 * If no match is found, the global variable `u8CRISIS_KEY_STATUS` is reset to 0.
 *
 * @param matrix The matrix value representing the key event to check.
 * @param event The event code to pass to the hotkey function if a match is found.
 */
void CheckBootHotKey(UINT8 matrix, UINT8 event)
{
	UINT8 index;

	for (index = 0x00; index<(sizeof(asBootHotKeyStruct)/sizeof(sBootHotKeyStruct)); index++)
	{
		if (matrix == asBootHotKeyStruct[index].matrix)
		{
			(asBootHotKeyStruct[index].pfunction)(event);
			return;
		}
	}

	u8CRISIS_KEY_STATUS = 0x00;
}

/**
 * @brief Checks if the given matrix value matches any entry in the asS5HotKeyStruct array,
 *        and if so, calls the associated function pointer with the provided event.
 *
 * @param matrix The matrix value to check against the hotkey structure array.
 * @param event The event value to pass to the matched hotkey function.
 *
 * This function iterates through the asS5HotKeyStruct array, comparing the input matrix
 * value with each entry's matrix field. If a match is found, the corresponding function
 * pointer (pfunction) is called with the event parameter. The function returns immediately
 * after the first match and function call.
 */
void CheckS0HotKey(UINT8 matrix, UINT8 event)
{
	UINT8 index;

	for (index = 0x00; index<(sizeof(asS5HotKeyStruct)/sizeof(sBootHotKeyStruct)); index++)
	{
		if (matrix == asS5HotKeyStruct[index].matrix)
		{
			(asS5HotKeyStruct[index].pfunction)(event);
			return;
		}
	}
}

/**
 * @brief Checks if a BIOS debug hotkey has been pressed and triggers the corresponding function.
 *
 * This function iterates through the BIOS debug hotkey structure array to determine
 * if the provided matrix value matches any registered hotkey. If a match is found,
 * it calls the associated function pointer with the given event parameter.
 *
 * @param matrix The matrix value representing the key press to check.
 * @param event The event code to pass to the hotkey function if a match is found.
 */
void CheckBiosDebugHotKey(UINT8 matrix, UINT8 event)
{
	UINT8 index;

	for (index = 0x00; index<(sizeof(asBIOSdebugHotKeyStruct)/sizeof(sBootHotKeyStruct)); index++)
	{
		if (matrix == asBIOSdebugHotKeyStruct[index].matrix)
		{
			(asBIOSdebugHotKeyStruct[index].pfunction)(event);
			return;
		}
	}
}
#define DisableMEkey_LWin		0x82	// Left Window key
#define DisableMEkey_LArrow		0xE6	// Left arrow
#define DisableMEkey_RArrow		0xE7	// Right arrow

/**
 * @brief Enables or disables the ME Hotkey for the Left Windows key based on the event type.
 *
 * This function sets or clears the DME_Hotkey1 bit in the u8Disable_ME_Hotkey variable
 * depending on whether the event is a key press (MAKE_EVENT) or key release (BREAK_EVENT).
 *
 * @param event The event type indicating key action. Expected values:
 *              - MAKE_EVENT: Key is pressed, disables the ME Hotkey.
 *              - BREAK_EVENT: Key is released, enables the ME Hotkey.
 */
void DisableMEHotkey_LWin(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		CLEAR_MASK(u8Disable_ME_Hotkey, DME_Hotkey1);
	}
	else if (event == MAKE_EVENT)
	{
		SET_MASK(u8Disable_ME_Hotkey, DME_Hotkey1);
	}
}

/**
 * @brief Enables or disables the ME Hotkey for the Left Arrow key based on the event type.
 *
 * This function sets or clears the DME_Hotkey2 bit in the u8Disable_ME_Hotkey variable
 * depending on whether the event is a MAKE_EVENT (key press) or BREAK_EVENT (key release).
 *
 * @param event The event type indicating key press (MAKE_EVENT) or key release (BREAK_EVENT).
 */
void DisableMEHotkey_LArrow(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		CLEAR_MASK(u8Disable_ME_Hotkey, DME_Hotkey2);
	}
	else if (event == MAKE_EVENT)
	{
		SET_MASK(u8Disable_ME_Hotkey, DME_Hotkey2);
	}
}

/**
 * @brief Enables or disables the ME Hotkey for the right arrow key based on the event type.
 *
 * This function sets or clears the DME_Hotkey3 bit in the u8Disable_ME_Hotkey variable
 * depending on whether the event is a MAKE_EVENT (key press) or BREAK_EVENT (key release).
 *
 * @param event The event type indicating key press (MAKE_EVENT) or key release (BREAK_EVENT).
 */
void DisableMEHotkey_RArrow(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		CLEAR_MASK(u8Disable_ME_Hotkey, DME_Hotkey3);
	}
	else if (event == MAKE_EVENT)
	{
		SET_MASK(u8Disable_ME_Hotkey, DME_Hotkey3);
	}
}

const sBootHotKeyStruct asDisableMEHotKey[]=
{
	{ DisableMEkey_LWin		, DisableMEHotkey_LWin		},
	{ DisableMEkey_LArrow	, DisableMEHotkey_LArrow	},
	{ DisableMEkey_RArrow	, DisableMEHotkey_RArrow	},
};

/**
 * @brief Checks if the specified matrix matches any entry in the asDisableMEHotKey table,
 *        and if so, calls the associated function with the given event.
 *
 * This function iterates through the asDisableMEHotKey array, comparing the provided
 * matrix value with each entry's matrix field. If a match is found, it invokes the
 * corresponding function pointer (pfunction) with the event parameter and returns.
 * If no match is found, it resets the u8Disable_ME_Hotkey variable to 0x00.
 *
 * @param matrix The matrix identifier to check against the asDisableMEHotKey table.
 * @param event  The event value to pass to the matched function pointer.
 */
void CheckDisableME(UINT8 matrix, UINT8 event)
{
	UINT8 index;

	for (index = 0x00; index<(sizeof(asDisableMEHotKey)/sizeof(sBootHotKeyStruct)); index++)
	{
		if (matrix == asDisableMEHotKey[index].matrix)
		{
			(asDisableMEHotKey[index].pfunction)(event);
			return;
		}
	}

	u8Disable_ME_Hotkey = 0x00;
}

/**
 * @brief Delays the power-on sequence in DC mode based on battery state of charge.
 *
 * This function checks if the system is operating in DC mode (i.e., the adapter is not plugged in).
 * If so, and if the first battery's relative state of charge (RSOC) is greater than 50%,
 * it sets a delay for the power-on sequence by calling SetDelayDoPowerSeqTime with a value of 50.
 */
void DCModeDelayPowerOn(void)
{
	if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))  // DC mode
	{
		if (u8BAT1_RSOC > 50)
		{
			SetDelayDoPowerSeqTime(50);
		}
	}
}

//-----------------------------------------------------------------
// The function of checking to generate BSOD by hotkey
//-----------------------------------------------------------------
#define BSODHotkey_RCtrl    0x8D        // RIGHT CTRL
#define BSODHotkey_RShift   0x89        // RIGHT SHIFT
//#define BSODHotkey_RCtrl    0x8C        // Left CTRL
//#define BSODHotkey_RShift   0x88        // Left SHIFT
#define BSODHotkey_LWin     0x82        // Left Window
#define BSODHotkey_Esc      0xEC        // ESC

/**
 * @brief Handles the BSOD hotkey event for the right control key.
 *
 * This function sets or clears the BSOD_Hotkey1 bit in the u8BSOD_Hotkey variable
 * depending on the type of event received. If the event is BREAK_EVENT, the bit is cleared.
 * If the event is MAKE_EVENT, the bit is set.
 *
 * @param event The event type, typically MAKE_EVENT (key press) or BREAK_EVENT (key release).
 */
void FuncBSODHotkey_RCtrl(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		CLEAR_MASK(u8BSOD_Hotkey, BSOD_Hotkey1);
	}
	else if (event == MAKE_EVENT)
	{
		SET_MASK(u8BSOD_Hotkey, BSOD_Hotkey1);
	}
}

/**
 * @brief Handles the BSOD hotkey state for the right Shift key event.
 *
 * This function updates the BSOD hotkey status based on the event type
 * received for the right Shift key. If the event is BREAK_EVENT, it clears
 * the BSOD_Hotkey2 mask from u8BSOD_Hotkey. If the event is MAKE_EVENT,
 * it sets the BSOD_Hotkey2 mask in u8BSOD_Hotkey.
 *
 * @param event The key event type (e.g., MAKE_EVENT for key press, BREAK_EVENT for key release).
 */
void FuncBSODHotkey_RShift(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		CLEAR_MASK(u8BSOD_Hotkey, BSOD_Hotkey2);
	}
	else if (event == MAKE_EVENT)
	{
		SET_MASK(u8BSOD_Hotkey, BSOD_Hotkey2);
	}
}

/**
 * @brief Handles the BSOD hotkey state for the Left Windows (LWin) key event.
 *
 * This function updates the BSOD hotkey status variable (`u8BSOD_Hotkey`) by setting or clearing
 * the `BSOD_Hotkey3` mask depending on the type of key event received.
 *
 * @param event The key event type. Expected values:
 *              - MAKE_EVENT: Indicates the key is pressed.
 *              - BREAK_EVENT: Indicates the key is released.
 *
 * When the event is BREAK_EVENT, the function clears the BSOD_Hotkey3 mask.
 * When the event is MAKE_EVENT, the function sets the BSOD_Hotkey3 mask.
 */
void FuncBSODHotkey_LWin(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		CLEAR_MASK(u8BSOD_Hotkey, BSOD_Hotkey3);
	}
	else if (event == MAKE_EVENT)
	{
		SET_MASK(u8BSOD_Hotkey, BSOD_Hotkey3);
	}
}

/**
 * @brief Handles the BSOD hotkey (Escape key) events.
 *
 * This function sets or clears the BSOD_Hotkey4 bit in the u8BSOD_Hotkey variable
 * depending on the type of keyboard event received.
 *
 * @param event The keyboard event type. Expected values:
 *              - MAKE_EVENT: Key press event, sets the BSOD_Hotkey4 bit.
 *              - BREAK_EVENT: Key release event, clears the BSOD_Hotkey4 bit.
 */
void FuncBSODHotkey_Esc(UINT8 event)
{
	if (event == BREAK_EVENT)
	{
		CLEAR_MASK(u8BSOD_Hotkey, BSOD_Hotkey4);
	}
	else if (event == MAKE_EVENT)
	{
		SET_MASK(u8BSOD_Hotkey, BSOD_Hotkey4);
	}
}

const sBootHotKeyStruct asBSODHotKey[]=
{
	{ BSODHotkey_RCtrl	, FuncBSODHotkey_RCtrl	},
	{ BSODHotkey_RShift	, FuncBSODHotkey_RShift	},
	{ BSODHotkey_LWin	, FuncBSODHotkey_LWin	},
	{ BSODHotkey_Esc	, FuncBSODHotkey_Esc	},
};

/**
 * @brief Checks if a BSOD (Blue Screen of Death) hotkey combination has been pressed and triggers the corresponding action.
 *
 * This function iterates through the list of BSOD hotkey definitions (`asBSODHotKey`) and, if the provided `matrix`
 * matches an entry, calls the associated function pointer with the given `event`. After processing, it checks if all
 * BSOD hotkeys have been pressed (by comparing `u8BSOD_Hotkey` to the sum of all hotkey constants). If so, it triggers
 * a PCI SERR (System Error) pulse and resets the hotkey state.
 *
 * @param matrix The matrix value representing the key or key combination pressed.
 * @param event  The event code associated with the key press.
 */
void CheckBSODHotKey(UINT8 matrix,UINT8 event)
{
	UINT8 index;

	for (index = 0x00; index<(sizeof(asBSODHotKey)/sizeof(sBootHotKeyStruct)); index++)
	{
		if (matrix == asBSODHotKey[index].matrix)
		{
			(asBSODHotKey[index].pfunction)(event);
			break;
		}
	}

	if (u8BSOD_Hotkey == (BSOD_Hotkey1+BSOD_Hotkey2+BSOD_Hotkey3+BSOD_Hotkey4))
	{
		PulsePCI_SERR();
		u8BSOD_Hotkey = 0x00;
	}
}

// Fn key scan code ++>>
#define FnKeyID		0x8E
#define FnKey1ID	0x90

/**
 * @brief Checks if a function key (FnKey or FnKey1) has been pressed and triggers the corresponding action.
 *
 * This function evaluates the provided matrix identifier to determine if it matches
 * the predefined function key IDs (FnKeyID or FnKey1ID). If a match is found and the event
 * is not a repeat event (REPEAT_EVENT), it calls the simple_code function with a specific
 * code (0x20 for FnKey, 0x28 for FnKey1) and the event value, which likely corresponds to
 * function keys F16 and F17, respectively.
 *
 * @param matrix The identifier of the key matrix to check.
 * @param event The event type associated with the key press (e.g., press, release, repeat).
 */
void CheckFnKeyPressed(UINT8 matrix, UINT8 event)
{
	if (matrix == FnKeyID)
	{
		if (event != REPEAT_EVENT)
		{
			simple_code(0x20, event);       // (F16)
		}
	}

	if (matrix == FnKey1ID)
	{
		if (event != REPEAT_EVENT)
		{
			simple_code(0x28, event);       // (F17)
		}
	}
}

/**
 * @brief Handles key event hooks and dispatches actions based on system state and key event.
 *
 * This function processes key events by checking the current system power state and
 * dispatching the event to appropriate handlers. It supports different behaviors for
 * S0 (working), S5 (soft off), and DS5 (deep sleep) states, and includes platform-specific
 * and feature-specific hotkey checks.
 *
 * @param table_entry The key table entry representing the key that was pressed.
 * @param event       The event type associated with the key press.
 *
 * Behavior:
 * - In S5 or DS5 states, checks for boot hotkeys and, on Intel platforms, disables ME if needed.
 * - In S0 state:
 *   - If ACPI OS is present, checks for BSOD hotkey (if enabled).
 *   - Otherwise, checks for S0 hotkeys and BIOS debug hotkeys.
 *   - Additionally, checks for Fn key or UEFI diagnostics hotkey if corresponding flags are set.
 */
void OEM_Hook_Send_Key(UINT8 table_entry, UINT8 event)
{
	//if(SystemNotS0)
	if (SystemIsS5 || SystemIsDS5)
	{
		CheckBootHotKey(table_entry, event);
#if (PLATFORM_ID == INTEL_PLATFORM)
		CheckDisableME(table_entry, event);
#endif
	}

	if (SystemIsS0)
	{
		if (IS_MASK_SET(u8SYS_MISC1, acpi_os))
		{
#ifdef HP_BSOD_HOTKEY
			CheckBSODHotKey(table_entry, event);
#endif
		}
		else
		{
			CheckS0HotKey(table_entry, event);
			CheckBiosDebugHotKey(table_entry, event);
		}

		if (IS_MASK_SET(u8FACTORY_MODE, FnKeyScanCode) || IS_MASK_SET(u8BIOS_OPTION_MODE, uefi_F2_HP_diag))
		{
			CheckFnKeyPressed(table_entry,event);
		}
	}
}

/**
 * @brief Handles the Fn + F1 hotkey events.
 *
 * This function processes events related to the Fn + F1 hotkey. It triggers an ECQ event
 * when the key is pressed or held, and manages a timer for repeat events.
 *
 * @param event The type of event received. Expected values:
 *              - MAKE_EVENT: Key press event.
 *              - REPEAT_EVENT: Key repeat event (key held down).
 *
 * Behavior:
 * - On MAKE_EVENT: Triggers ECQEvent with Q_FN_P and SCIMODE_NORMAL, and resets the timer.
 * - On REPEAT_EVENT: If the timer modulo 3 equals 1, triggers ECQEvent and resets the timer.
 *
 * Globals:
 * - u8Fn_P_Timer: Used to track timing for repeat events.
 */
void HotKey_Fn_F1(UINT8 event)
{
	if (event == MAKE_EVENT)
	{
		ECQEvent(Q_FN_P, SCIMODE_NORMAL);
		u8Fn_P_Timer = 0;
	}
	else if (event == REPEAT_EVENT)
	{
		if ((u8Fn_P_Timer % 3) == 1)
		{
			ECQEvent(Q_FN_P, SCIMODE_NORMAL);
			u8Fn_P_Timer = 0;
		}
	}
}

/**
 * @brief Handles the Fn + F2 hotkey event.
 *
 * This function processes the Fn + F2 hotkey event based on certain system flags.
 * If the system is in factory mode or the ACPI/OS flag is not set, it sends a simple OMEN key code (F18).
 * Otherwise, if the event is a "make" event, it sets the WMI hotkey event and queues an OMCC event in normal mode.
 *
 * @param event The event type (e.g., MAKE_EVENT or BREAK_EVENT) associated with the OMEN hotkey.
 */
void HotKey_Fn_F2(UINT8 event)
{
	// NEED TO CHECK USE ACPI FLAG OR UEFI F2 FLAG?
	if (IS_MASK_SET(u8FACTORY_MODE, FnKeyScanCode) || IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
	{
		simple_code(0x30, event);	/* OMEN Key (F18) */
	}
	else
	{
		if (event == MAKE_EVENT)
		{
			u8WMI_HOTKEY = WMI_VoodooKey_event;
			ECQEvent(Q_OMCC, SCIMODE_NORMAL);
		}
	}
}

/**
 * @brief Handles the Fn + F3 hotkey event.
 *
 * This function is triggered when the Fn + F3 hotkey is pressed or released.
 * If the event is not a BREAK_EVENT, it sets the hotkey indicator and triggers
 * a brightness down event (Q10) in normal scan code mode. It also sends the appropriate
 * E0 prefix code (0xE0 0x2B) for the key event.
 *
 * @param event The key event type (e.g., MAKE_EVENT or BREAK_EVENT).
 */
void HotKey_Fn_F3(UINT8 event)
{
	if (event != BREAK_EVENT)
	{
		u8KBC_HOTKEY = 2;
		ECQEvent(Q_BRIGHTNESS_DOWN, SCIMODE_NORMAL);
	}

	e0_prefix_code(0x5D, event);		/* E0 2B */
}

/**
 * @brief Handles the Fn + F4 hotkey event.
 *
 * This function is triggered when the Fn + F4 key combination is pressed or released.
 * If the event is not a BREAK_EVENT (i.e., key press), it sets the hotkey indicator
 * and triggers a brightness up event (Q11) in normal mode. Regardless of the event type,
 * it sends the appropriate E0 prefix code (0xE0 0x2B) for the key event.
 *
 * @param event The key event type (e.g., press or release).
 */
void HotKey_Fn_F4(UINT8 event)
{
	if (event != BREAK_EVENT)
	{
		u8KBC_HOTKEY = 3;
		ECQEvent(Q_BRIGHTNESS_UP, SCIMODE_NORMAL);
	}

	e0_prefix_code(0x5D, event);		/* E0 2B */
}

/**
 * @brief Handles the hotkey event for Fn + F5. (Mute)
 *
 * This function is triggered when the Fn + F5 hotkey is pressed.
 * If the event is not a repeat event, it sets the hotkey indicator
 * and sends the scan code for the "Mute" function.
 *
 * @param event The type of key event (e.g., press, release, repeat).
 */
void HotKey_Fn_F5(UINT8 event)
{
	if (event != REPEAT_EVENT)
	{
		u8KBC_HOTKEY = 5;
		e0_prefix_code(0x23, event);		/* Mute Scan code */
	}
}

/**
 * @brief Handles the hotkey event for Fn + F6 (Volume Down).
 *
 * This function is triggered when the Fn + F6 hotkey is pressed.
 * It sets the hotkey identifier to 6 and sends the corresponding
 * scan code for the Volume Down key event.
 *
 * @param event The event type or code associated with the key action.
 */
void HotKey_Fn_F6(UINT8 event)
{
	u8KBC_HOTKEY = 6;
	e0_prefix_code(0x21, event);			/* VolDn Scan code */
}

/**
 * @brief Handles the Fn + F7 hotkey event. (Volume Up)
 *
 * This function is triggered when the Fn + F7 hotkey is pressed.
 * It sets the hotkey identifier to 7 and sends the scan code for the "Volume Up" key
 * using the e0_prefix_code function.
 *
 * @param event The event type or code associated with the hotkey action.
 */
void HotKey_Fn_F7(UINT8 event)
{
	u8KBC_HOTKEY = 7;
	e0_prefix_code(0x32, event);			/* VolUp Scan code */
}

/**
 * @brief Handles the hotkey event for Fn + F8 (typically display toggle or Win+P).
 *
 * This function processes the Fn+F8 key event based on the current system state and configuration flags.
 * It supports both HP action key mode and non-action key mode, and sends the appropriate scan codes
 * for display switching (e.g., Win+P) or triggers a Qevent if the system is not in the expected OS state.
 *
 * Behavior depends on:
 * - OS flags (win7_os, acpi_os)
 * - Action key enable flag (action_key_en)
 * - Scanner state (ALT, FN)
 * - Event type (MAKE_EVENT, REPEAT_EVENT, etc.)
 *
 * In action key mode:
 *   - Sends Win+P scan code sequence, with special handling if ALT is pressed.
 *   - Introduces a delay for the Win key break scan code if required.
 *
 * In non-action key mode:
 *   - Handles scan code sending differently based on FN and ALT states.
 *   - Manages FN key break state for correct scan code sequencing.
 *
 * If not in the expected OS state:
 *   - Triggers a display toggle Qevent instead of sending scan codes.
 *
 * @param event The key event type (e.g., MAKE_EVENT, REPEAT_EVENT).
 */
void HotKey_Fn_F8(UINT8 event)
{
	if (IS_MASK_SET(u8POWER_FLAG2, win7_os) && IS_MASK_SET(u8SYS_MISC1, acpi_os))
	{
		if (IS_MASK_SET(u8SYS_MISC1, action_key_en))	/* HP action key */
		{
			if (event == MAKE_EVENT)					/* send win+P scan code */
			{
				if (Action_Key_Delay_BreakWin == 0x00)
				{
					/* for HP request */
					if (Scanner_State_ALT)
					{
						e0_prefix_code(0x1F, event);
						simple_code(0x11, event);
						simple_code(0x4D, event);
					}
					else
					{
						e0_prefix_code(0x1F, event);
						simple_code(0x4D, event);
					}
				}
				else
				{
					simple_code(0x4D, event);
				}
			}
			else
			{
				simple_code(0x4D, event);
			}

			if (IS_MASK_SET(u8SYS_MISC1, action_key_en))
			{
				Action_Key_Delay_BreakWin = 120;		/* Delay 1.2 sec for win key break scan code */
			}
		}
		else											/* non-action mode */
		{
			if (!Scanner_State_FN)
			{
				if (event == REPEAT_EVENT)
				{
					simple_code(0x4D, event);
				}
				else
				{
					if (event == MAKE_EVENT)
					{
						if (Scanner_State_ALT)
						{
							e0_prefix_code(0x1F, event);
							simple_code(0x11, event);
							simple_code(0x4D, event);
						}
						else
						{
							e0_prefix_code(0x1F, event);
							simple_code(0x4D, event);
						}
					}
					else
					{
						if (Scanner_State_ALT)
						{
							simple_code(0x4D, event);
							simple_code(0x11, event);
							e0_prefix_code(0x1F, event);
						}
						else
						{
							simple_code(0x4D, event);
							e0_prefix_code(0x1F, event);
						}
					}
				}
			}
			else
			{
				if (event == MAKE_EVENT)				/* send win+P scan code */
				{
					if (FN_Key_Break != 0x4D)
					{
						e0_prefix_code(0x1F, event);

						if (Scanner_State_ALT)
						{
							simple_code(0x11, event);
						}

						FN_Key_Break = 0x4D;
						FN_Key_Break_HS = 0xFF;
					}

					simple_code(0x4D, event);
				}
				else
				{
					if (FN_Key_Break == 0x4D)
					{
						simple_code(0x4D, event);
						FN_Key_Break_HS = 0x00;
					}
				}
			}
		}
	}
	else
	{
		if (event == MAKE_EVENT)						/* send Qevent */
		{
			ECQEvent(Q_DISPLAY_TOGGLE, SCIMODE_NORMAL);
		}
	}

	u8KBC_HOTKEY = 4;
}

/**
 * @brief Handles the Fn + F9 hotkey event. (Play/Pause)
 *
 * This function is triggered when the Fn + F9 key combination is pressed.
 * If the event is not a repeat event, it sets the hotkey identifier to 9
 * and sends the Play/Pause media key code using the e0_prefix_code function.
 *
 * @param event The key event type (e.g., press, release, repeat).
 */

/**
 * @brief Handles the Fn+F9 hotkey event for keyboard backlight control.
 *
 * This function manages the keyboard backlight (KB BL) brightness cycling and related
 * status updates when the Fn+F9 hotkey is pressed. The behavior depends on various
 * compile-time options and runtime flags, supporting different hardware configurations
 * (e.g., 4-zone RGB, 1-zone RGB) and special test/diagnostic modes.
 *
 * Key features:
 * - Disables hotkey if factory LED test mode is active.
 * - Handles diagnostic wave test and disables brightness switching during test.
 * - For HP_KB_BL_HOTKEY_25C1:
 *   - Supports short and long press detection with delay timing.
 *   - Cycles backlight brightness: OFF -> 50% -> 100% (and back to OFF).
 *   - Updates OOBE (Out-Of-Box Experience) flags and notifies OGH if needed.
 *   - Handles special cases for connected standby and timeout recovery.
 * - For other configurations:
 *   - Cycles backlight brightness: OFF -> 100% -> 50% (and back to OFF).
 *   - Updates OOBE flags and notifies OGH if needed.
 *   - Handles connected standby and timeout recovery.
 * - For Linux OS, sends appropriate scan codes for the event.
 *
 * @param event The hotkey event type (MAKE_EVENT, REPEAT_EVENT, BREAK_EVENT).
 *
 * @note
 * - Uses various global variables and macros for status and flag management.
 * - Behavior is controlled by compile-time flags such as HP_4ZONE_DIAG_WAVE_TEST,
 *   HP_KB_BL_HOTKEY_25C1, and HP_CONNECTEDSTANDBY.
 * - Intended for use in embedded controller firmware for HP keyboards.
 */
void HotKey_Fn_F9(UINT8 event)
{
#if 1

	if (IS_MASK_SET(u8FACTORY_LED_TEST1, factory_led_mode))
	{
		return;
	}

#if (HP_4ZONE_DIAG_WAVE_TEST)

	/* Disable KB BL brightness switch hotkey during F2 diag KB BL wave test item */
	if ((u8SKU_ID == FourZone_RGB)
			&& IS_MASK_SET(u8BIOS_OPTION_MODE, uefi_F2_HP_diag)
			&& IS_MASK_SET(u8Led4ZoneTestMode, u8Led4ZoneTestMode)
	   )
	{
		return;
	}

#endif
#if (HP_KB_BL_HOTKEY_25C1)

	if (u8Hotkey_Delay_Time == 0)
	{
		if (event == MAKE_EVENT)
		{
			u8WMI_HOTKEY = WMI_HP_KBBL_ShortPress;
			/* Long press duration: 1 sec */
			u8Hotkey_Delay_Time = 10;
		}
		else if (event == REPEAT_EVENT)
		{
			if ((u8WMI_HOTKEY != WMI_HP_KBBL_LongPress) && (u8KBLed_Status_Last != KBBL_OFF))
			{
				u8WMI_HOTKEY = WMI_HP_KBBL_LongPress;
				ECQEvent(Q_HP_KBBL, SCIMODE_NORMAL);
			}
		}
	}

	if (event == BREAK_EVENT)
	{
		if (u8Hotkey_Delay_Time != 0)
		{
			ECQEvent(Q_HP_KBBL, SCIMODE_NORMAL);
#ifdef HP_CONNECTEDSTANDBY

			/* Service F11 key backlit function!! */
			if ((IS_MASK_CLEAR(u8KBLed_Event, CS_Leave_LED) && IS_MASK_CLEAR(u8KBLed_Event, KB_BL_OFF_BY_Timeout))
					|| (IS_MASK_CLEAR(u8KBLed_Event, CS_Leave_LED)
						&& IS_MASK_SET(u8KBLed_Event, KB_BL_OFF_BY_Timeout)
						&& (u8KBLed_Status_Last == KBBL_OFF))
			   )
#else

			/* Service F11 key backlit function!! */
			if (IS_MASK_CLEAR(u8KBLed_Event, KB_BL_OFF_BY_Timeout)
					|| (IS_MASK_SET(u8KBLed_Event, KB_BL_OFF_BY_Timeout)
						&& (u8KBLed_Status_Last == KBBL_OFF))
			   )
#endif /*HP_CONNECTEDSTANDBY*/
			{
				/* Clear OOBE flag and status!! */
				if (IS_MASK_SET(u8SYS_MODEL, oobe_status))
				{
					CLEAR_MASK(u8SYSTEM_FLAG1, oobe_kbled_status);
					CLEAR_MASK(u8SYS_MODEL, oobe_status);
				}

#if (HP_25C2_RGB_KB_OOBE_ANIMATION)
				u8LEDSpecialModeForce = FALSE;
#endif

				/* Change Backlit status!!
				   25C1: OFF -> 50% -> 100% */
				switch (u8KBLed_Status_Last)
				{
				case KBBL_OFF:
					u8KBLed_Status_Last = KBBL_HALF;
					break;

				case KBBL_HALF:
					u8KBLed_Status_Last = KBBL_FULL;
					break;

				case KBBL_FULL:
				default:
					u8KBLed_Status_Last = KBBL_OFF;
					break;
				}

				/* Only for OGH get KB Brightness status */
				if ((u8SKU_ID == FourZone_RGB) || (u8SKU_ID == OneZone_RGB))
				{
					if (u8KBLed_Status_Last == KBBL_FULL)
					{
						u8Wmi_Brightness = 100;
						u8Wmi_Brightness_ON_OFF = (OMCC_ON_OFF + u8Wmi_Brightness);
						u8Wmi_Brightness_ON_OFF_back = (OMCC_ON_OFF + u8Wmi_Brightness);
					}
					else if (u8KBLed_Status_Last == KBBL_HALF)
					{
						u8Wmi_Brightness = 50;
						u8Wmi_Brightness_ON_OFF = (OMCC_ON_OFF + u8Wmi_Brightness);
						u8Wmi_Brightness_ON_OFF_back = (OMCC_ON_OFF + u8Wmi_Brightness);
					}
					else
					{
						u8Wmi_Brightness = 0;
						u8Wmi_Brightness_ON_OFF = u8Wmi_Brightness;
						u8Wmi_Brightness_ON_OFF_back = u8Wmi_Brightness;
					}

					/* Delay 50ms to notify OGH KB BL status, to avoid two q-event is too close */
					u8Notify_OGH_Delay_Time = 5;
					//ECQEvent(Q_KB_BRIGHTNESS_STATUS, SCIMODE_NORMAL);
				}
			}

#ifdef HP_CONNECTEDSTANDBY
			else
			{
				/* recovery status after timeout */
				e0_prefix_code(0x3F, event);		/* E0 5F */
				CLEAR_MASK(u8KBLed_Event, CS_Leave_LED);
			}

#else
			else
			{
				/*
				 * Time out flag is set and backlit was not in off mode!!
				 * need restore the previous status!!
				 */
			}

#endif /*HP_CONNECTEDSTANDBY*/
		}

		u8Hotkey_Delay_Time = 0;
	}

#else

	if (event == MAKE_EVENT)
	{
#ifdef HP_CONNECTEDSTANDBY

		/* Service F11 key backlit function!! */
		if ((IS_MASK_CLEAR(u8KBLed_Event, CS_Leave_LED) && IS_MASK_CLEAR(u8KBLed_Event, KB_BL_OFF_BY_Timeout))
				|| (IS_MASK_CLEAR(u8KBLed_Event, CS_Leave_LED)
					&& IS_MASK_SET(u8KBLed_Event, KB_BL_OFF_BY_Timeout)
					&& (u8KBLed_Status_Last == KBBL_OFF))
		   )
#else

		/* Service F11 key backlit function!! */
		if (IS_MASK_CLEAR(u8KBLed_Event, KB_BL_OFF_BY_Timeout)
				|| (IS_MASK_SET(u8KBLed_Event, KB_BL_OFF_BY_Timeout)
					&& (u8KBLed_Status_Last == KBBL_OFF))
		   )
#endif /*HP_CONNECTEDSTANDBY*/
		{
			/* Clear OOBE flag and status!! */
			if (IS_MASK_SET(u8SYS_MODEL, oobe_status))
			{
				CLEAR_MASK(u8SYSTEM_FLAG1, oobe_kbled_status);
				CLEAR_MASK(u8SYS_MODEL, oobe_status);
			}

#if (HP_25C2_RGB_KB_OOBE_ANIMATION)
			u8LEDSpecialModeForce = FALSE;
#endif
#if 1

			/* Change Backlit status!!
			   25C1: OFF -> 50% -> 100% */
			switch (u8KBLed_Status_Last)
			{
			case KBBL_OFF:
				u8KBLed_Status_Last = KBBL_HALF;
				break;

			case KBBL_HALF:
				u8KBLed_Status_Last = KBBL_FULL;
				break;

			case KBBL_FULL:
			default:
				u8KBLed_Status_Last = KBBL_OFF;
				break;
			}

#else

			/* Change Backlit status!!
			   Before 25C1: OFF -> 100% -> 50% */
			if (u8KBLed_Status_Last < KBBL_HALF)
			{
				u8KBLed_Status_Last++;
			}
			else
			{
				u8KBLed_Status_Last = KBBL_OFF;
			}

#endif

			/* Only for OGH get KB Brightness status */
			if ((u8SKU_ID == FourZone_RGB) || (u8SKU_ID == OneZone_RGB))
			{
				if (u8KBLed_Status_Last == KBBL_FULL)
				{
					u8Wmi_Brightness = 100;
					u8Wmi_Brightness_ON_OFF = (OMCC_ON_OFF + u8Wmi_Brightness);
					u8Wmi_Brightness_ON_OFF_back = (OMCC_ON_OFF + u8Wmi_Brightness);
				}
				else if (u8KBLed_Status_Last == KBBL_HALF)
				{
					u8Wmi_Brightness = 50;
					u8Wmi_Brightness_ON_OFF = (OMCC_ON_OFF + u8Wmi_Brightness);
					u8Wmi_Brightness_ON_OFF_back = (OMCC_ON_OFF + u8Wmi_Brightness);
				}
				else
				{
					u8Wmi_Brightness = 0;
					u8Wmi_Brightness_ON_OFF = u8Wmi_Brightness;
					u8Wmi_Brightness_ON_OFF_back = u8Wmi_Brightness;
				}

				ECQEvent(Q_KB_BRIGHTNESS_STATUS, SCIMODE_NORMAL);
			}
		}

#ifdef HP_CONNECTEDSTANDBY
		else
		{
			/* recovery status after timeout */
			e0_prefix_code(0x3F, event);		/* E0 5F */
			CLEAR_MASK(u8KBLed_Event, CS_Leave_LED);
		}

#else
		else
		{
			/*
			 * Time out flag is set and backlit was not in off mode!!
			 * need restore the previous status!!
			 */
		}

#endif /*HP_CONNECTEDSTANDBY*/
	}

#endif

	if (IS_MASK_SET(u8POWER_FLAG2, linux_os))
	{
		if (event != REPEAT_EVENT)
		{
			e0_prefix_code(0x3F, event);		/* E0 5F */
		}
		else
		{
			simple_code(0x03, event);			/* F5 */
		}
	}

#else

	if (event != REPEAT_EVENT)
	{
		u8KBC_HOTKEY = 9;
		e0_prefix_code(0x34, event);		/* Play/Pause */
	}

#endif
}

/**
 * @brief Handles the Fn + F10 hotkey event for toggling the Windows key lock.
 *
 * This function processes the Fn + F10 hotkey event, specifically for HP systems.
 * According to HP requirements, the Windows key lock hotkey should be disabled
 * in the HP F2 Diagnostics environment. The function checks the current system
 * state and, if allowed, toggles the Windows key lock status when the hotkey event occurs.
 * It updates relevant flags, triggers WMI hotkey events, and notifies the EC queue.
 * Additional handling for gaming keyboards is present but currently disabled.
 *
 * @param event The hotkey event type (e.g., MAKE_EVENT for key press).
 */
void HotKey_Fn_F10(UINT8 event)
{
	/*
	 * From HP customer issue, the win key no function in windows and HP F2
	 * Diag. The HP new require , disable winkey lock hotkey in HP F2 Diag.
	 */
	if (!(IS_MASK_CLEAR(u8SYS_MISC1, acpi_os) && IS_MASK_SET(u8BIOS_OPTION_MODE, uefi_F2_HP_diag)))
	{
		if (event == MAKE_EVENT)
		{
			if (IS_MASK_SET(u8POWER_FLAG3, win_key_lock))
			{
				CLEAR_MASK(u8POWER_FLAG3, win_key_lock);
				u8WMI_HOTKEY = WMI_WinKey_En_event;
				ECQEvent(Q_BEZEL, SCIMODE_NORMAL);
#if 0 //(HP_GAMING_EXT_MCU_KEYBOARD)
				MCUKB_FSM = MCUKB_FSM_wr_Winlock_mode;
				mcukeyboard_fsm_handler();
#endif
			}
			else
			{
				SET_MASK(u8POWER_FLAG3, win_key_lock);
				u8WMI_HOTKEY = WMI_WinKey_Dis_event;
				ECQEvent(Q_BEZEL, SCIMODE_NORMAL);
#if 0 //(HP_GAMING_EXT_MCU_KEYBOARD)
				MCUKB_FSM = MCUKB_FSM_wr_Winlock_mode;
				mcukeyboard_fsm_handler();
#endif
			}
		}
	}
}

/**
 * @brief Handles the F11 hotkey event to toggle the touchpad state. (Touchpad ON/OFF)
 *
 * This function is triggered when the F11 hotkey is pressed. It toggles the touchpad
 * between enabled and disabled states. When the touchpad is enabled, the corresponding
 * LED is turned off and related events are triggered. When the touchpad is disabled,
 * the LED is turned on (if certain conditions are met), and appropriate events are sent.
 *
 * @param event The event type (e.g., MAKE_EVENT) indicating the hotkey action.
 *
 * Behavior:
 * - If the touchpad is currently disabled, it will be enabled, the LED will turn off,
 *   and related events will be triggered.
 * - If the touchpad is currently enabled, it will be disabled, the LED will turn on
 *   (if the screen is on and ACPI OS is present), and related events will be triggered.
 */
void HotKey_Fn_F11(UINT8 event)
{
	if (event == MAKE_EVENT)
	{
		// 1 touchpad off, 0: touchpad on (default)
		if (IS_MASK_SET(u8POWER_FLAG3, touchpad_disable))
		{
			CLEAR_MASK(u8POWER_FLAG3, touchpad_disable);	// set touchpad on
			TP_LED_OFF();
			u8WMI_HOTKEY = WMI_TP_En_event;
			ECQEvent(Q_BEZEL, SCIMODE_NORMAL);
			TP_DISABLE_OFF();
		}
		else
		{
			SET_MASK(u8POWER_FLAG3, touchpad_disable);	// set touchpad off
			u8WMI_HOTKEY = WMI_TP_Dis_event;
			ECQEvent(Q_BEZEL, SCIMODE_NORMAL);
			TP_DISABLE_ON();
			TP_LED_ON();
		}
	}
}

void HotKey_Fn_F12(UINT8 event)
{
	u8KBC_HOTKEY = 18;

	if (event == MAKE_EVENT)
	{
		e0_prefix_code(0x1F, MAKE_EVENT);	// WIN key
		simple_code(0x43, MAKE_EVENT);		// I key
		simple_code(0x43, BREAK_EVENT); 	// I key
		e0_prefix_code(0x1F, BREAK_EVENT);	// WIN key
	}
}

/**
 * @brief Handles the Fn+ESC hotkey event.
 *
 * According to the 24C1 HP common specification, pressing Fn+ESC should drop the scancode
 * and use a Q-Event to notify the WMI Event ID 0x1D (8615) for the system information hotkey.
 *
 * When the event is a MAKE_EVENT and the SKU is not PerKey:
 * - Sets the WMI hotkey event to WMI_FNESC_event (ID 0x46 in EC RAM 0x3A2).
 * - Triggers a Q-Event (Q_FN_ESC) in normal scan code mode (SCIMODE_NORMAL).
 *
 * @param event The event type (e.g., MAKE_EVENT).
 */
void HotKey_Fn_ESC(UINT8 event)
{
	/* 24C1 HP common spec change
	 * Fn+ESC drops scancode and use Q-Event to notify WMI Event ID 0x1D (8615)
	 * for the system information hotkey
	 */
	if (event == MAKE_EVENT)
	{
		if (u8SKU_ID != PerKey)
		{
			/* USB HID = LCtrl+LAlt+S */
			u8WMI_HOTKEY = WMI_FNESC_event;			// ID 0x46 in EC RAM 0x3A2
			ECQEvent(Q_FN_ESC, SCIMODE_NORMAL);		// Q61
		}
	}
}

/**
 * @brief Handles the "Function Up" hotkey event.
 *
 * This function is called when the "Fn UP" hotkey is triggered.
 *
 * @param event The event code associated with the hotkey action.
 */
void HotKey_Fn_UP(UINT8 event)
{
}

/**
 * @brief Handles the "Fn DOWN" hotkey event.
 *
 * This function is called when the "Fn DOWN" hotkey is triggered.
 * The specific behavior for the event should be implemented here.
 *
 * @param event The event code associated with the hotkey press.
 */
void HotKey_Fn_DOWN(UINT8 event)
{
}

/**
 * @brief Handles the "Fn + LEFT" hotkey event.
 *
 * This function processes the event triggered by pressing the "Fn + LEFT" hotkey.
 * If the DisTurboBoost feature flag is set, and the event is a MAKE_EVENT,
 * it checks if u8DPLX is non-zero. If so, it triggers an OVP (Over Voltage Protection)
 * off event in normal SCIMODE and, if UART_DEBUG is enabled, sends a debug message.
 * Otherwise, it sends the appropriate E0-prefixed scan code for the LEFT key event.
 *
 * @param event The event type (e.g., MAKE_EVENT or BREAK_EVENT).
 */
void HotKey_Fn_LEFT(UINT8 event)
{
	if (IS_MASK_SET(u8Feature_Flag,DisTurboBoost))
	{
		if (event == MAKE_EVENT)
		{
			if (u8DPLX != 0)
			{
				ECQEvent(Q_SYS_OVP_OFF, SCIMODE_NORMAL);
#ifdef UART_DEBUG
				TxMsg_PState_Event_8F(u8DPLX);
#endif
			}

			//e0_prefix_code(0x78, MAKE_EVENT);     // to set1 "E0 57"
			//e0_prefix_code(0x78, BREAK_EVENT);        // to set1 "E0 D7"
		}
	}
	else
	{
		e0_prefix_code(0x6C, event);				/* E0 6C (Home) */
	}
}

/**
 * @brief Handles the "Fn + RIGHT" hotkey event.
 *
 * This function processes the event triggered by pressing the "Fn + RIGHT" hotkey.
 * If the DisTurboBoost feature flag is set, and the event is a MAKE_EVENT,
 * it checks if the current duplex value (u8DPLX) is less than its maximum (u8DPLX_MAX).
 * If so, it triggers a system over-voltage protection event (Q_SYS_OVP_ON) in normal mode,
 * and optionally sends a debug message if UART_DEBUG is enabled.
 * If the DisTurboBoost feature flag is not set, it sends the appropriate E0-prefixed scan code
 * for the RIGHT key event.
 *
 * @param event The event type (e.g., MAKE_EVENT or BREAK_EVENT).
 */
void HotKey_Fn_RIGHT(UINT8 event)
{
	if (IS_MASK_SET(u8Feature_Flag,DisTurboBoost))
	{
		if (event == MAKE_EVENT)
		{
			if (u8DPLX < u8DPLX_MAX)
			{
				ECQEvent(Q_SYS_OVP_ON, SCIMODE_NORMAL);
#ifdef UART_DEBUG
				TxMsg_PState_Event_8E(u8DPLX);
#endif
			}

			//e0_prefix_code(0x07, MAKE_EVENT);     // to set1 "E0 58"
			//e0_prefix_code(0x07, BREAK_EVENT);        // to set1 "E0 D8"
		}
	}
	else
	{
		e0_prefix_code(0x69, event);				/* E0 69 (End) */
	}
}

/**
 * @brief Dummy handler for hotkey events.
 *
 * This function is intended as a placeholder for hotkey event handling.
 * It currently does nothing and can be replaced or extended as needed.
 *
 * @param event The event code associated with the hotkey action.
 */
void HotKey_Dummy(UINT8 event)
{
}

/**
 * @brief Handles the "Fn_P" hotkey events.
 *
 * This function processes events related to the "Fn_P" hotkey. It triggers an ECQ event
 * when the key is pressed or held, and manages a timer for repeat events.
 *
 * @param event The type of event received. Expected values:
 *              - MAKE_EVENT: Key press event.
 *              - REPEAT_EVENT: Key repeat event (key held down).
 *
 * Behavior:
 * - On MAKE_EVENT: Triggers ECQEvent with Q_FN_P and SCIMODE_NORMAL, and resets the timer.
 * - On REPEAT_EVENT: If the timer modulo 3 equals 1, triggers ECQEvent and resets the timer.
 *
 * Globals:
 * - u8Fn_P_Timer: Used to track timing for repeat events.
 */
void HotKey_Fn_P(UINT8 event)
{
	if (event == MAKE_EVENT)
	{
		ECQEvent(Q_FN_P, SCIMODE_NORMAL);
		u8Fn_P_Timer = 0;
	}
	else if (event == REPEAT_EVENT)
	{
		if ((u8Fn_P_Timer%3) == 1)
		{
			ECQEvent(Q_FN_P, SCIMODE_NORMAL);
			u8Fn_P_Timer = 0;
		}
	}
}

/**
 * @brief Handles the event triggered by pressing the Fn + Space hotkey combination.
 *
 * This function is intended to process the specified event when the user presses
 * the Fn key together with the Space key. The specific behavior for each event
 * should be implemented within this function.
 *
 * @param event The event code associated with the hotkey press.
 */
void HotKey_Fn_Space(UINT8 event)
{
}

/**
 * @brief Handles the hotkey function for Print Screen (PrtSc) or Insert key based on panel size.
 *
 * This function checks if the system is configured with a 14" panel by evaluating the ace_14 bit
 * in the u8SYS_MISC4 variable. If the panel is 14", it sends the PrtSc scan code (0x7C) using
 * e0_prefix_code. Otherwise, it sends the Insert scan code (0x70).
 *
 * @param event The event code associated with the hotkey action.
 */
void HotKey_Fn_PrtSc(UINT8 event)
{
	e0_prefix_code(0x7C, event);		/* PrtSc scan code */
	//e0_prefix_code(0x70, event);		/* Insert scan code */
}

/**
 * @brief Handles the HotKey Fn+Insert event.
 *
 * This function is intended to process the event triggered when the Fn and Insert keys
 * are pressed together. The specific behavior for this event should be implemented here.
 *
 * @param event The event code or identifier associated with the Fn+Insert key press.
 */
void HotKey_Fn_Insert(UINT8 event)
{
}

/**
 * @brief Handles the hotkey event for Key45 (Europe 2 key) with special handling for Right ALT.
 *
 * This function processes the event for Key45, typically the "Europe 2" key on keyboards,
 * in combination with the Right ALT key (often used for AltGr functionality).
 * When the event is either a key press (MAKE_EVENT) or a key repeat (REPEAT_EVENT),
 * and the key scan buffer has enough space, the function:
 *   - Sends a Right ALT break sequence.
 *   - Sends the make and break codes for Key45.
 *   - Sends a Right ALT make sequence as a workaround.
 *
 * @param event The key event type (e.g., MAKE_EVENT, REPEAT_EVENT).
 */
void HotKey_Fn_Key45(UINT8 event)
{
	if ((event == MAKE_EVENT) || (event == REPEAT_EVENT))
	{
		if (check_keyscan_buffer_enough())
		{
			/* Right ALT Break */
			Buffer_Key(0xE0);
			Buffer_Key(0xF0);
			Buffer_Key(0x11);
			/* Key45 Make/Break (Europe 2) */
			Buffer_Key(0x61);
			Buffer_Key(0xF0);
			Buffer_Key(0x61);
			/* Right ALT Make - Workaround */
			Buffer_Key(0xE0);
			Buffer_Key(0x11);
		}
	}
}

/**
 * @brief Handles the key event for HotKey 53 based on keyboard layout and event type.
 *
 * This function processes the key event for HotKey 53, with special handling for
 * specific keyboard layouts (KB_US4_LA and KB_US2_EMEA_UK). When the event is a MAKE_EVENT,
 * and the keyscan buffer has enough space, it generates a sequence of key codes,
 * including handling the RALT modifier if it is set in the system control key state.
 * For other keyboard layouts, it simply sends a key code corresponding to the event.
 *
 * @param event The key event type (e.g., MAKE_EVENT or BREAK_EVENT).
 */
void HotKey_Key53(BYTE event)
{
	if ((u8KB_ID == KB_US4_LA) || (u8KB_ID == KB_US2_EMEA_UK))
	{
		if (event==MAKE_EVENT)
		{
			if (check_keyscan_buffer_enough())
			{
				if (IS_MASK_SET(u8Sys_Ctrl_Key,RALT_MAKE))
				{
					// RALT Break
					e0_prefix_code(0x11, BREAK_EVENT);
				}
				else
				{
					simple_code(0x11, BREAK_EVENT);
				}

				// Key45 Make/Break
				simple_code(0x61, MAKE_EVENT);
				simple_code(0x61, BREAK_EVENT);

				if (IS_MASK_SET(u8Sys_Ctrl_Key,RALT_MAKE))
				{
					// RALT Make
					e0_prefix_code(0x11, MAKE_EVENT);
				}
				else
				{
					simple_code(0x11, MAKE_EVENT);
				}
			}
		}
	}
	else
	{
		simple_code(0x41, event);
	}
}

/**
 * @brief Handles the hotkey event for key 54 based on keyboard ID and factory mode.
 *
 * This function processes the key event for key 54, with special handling for certain keyboard IDs
 * (KB_US4_LA and KB_US2_EMEA_UK) when the factory mode's FnKeyScanCode is not set. If the event is a MAKE_EVENT
 * and the key scan buffer has enough space, it simulates a sequence of key make/break events, including
 * handling for the right Alt (RALT) key if it is pressed. For other cases, it sends a simple key event.
 *
 * @param event The key event type (e.g., MAKE_EVENT or BREAK_EVENT).
 */
void HotKey_Key54(BYTE event)
{
	if (((u8KB_ID == KB_US4_LA) || (u8KB_ID == KB_US2_EMEA_UK)) && (IS_MASK_CLEAR(u8FACTORY_MODE, FnKeyScanCode)))
	{
		if (event==MAKE_EVENT)
		{
			if (check_keyscan_buffer_enough())
			{
				if (IS_MASK_SET(u8Sys_Ctrl_Key,RALT_MAKE))
				{
					// RALT Break
					e0_prefix_code(0x11, BREAK_EVENT);
				}
				else
				{
					simple_code(0x11, BREAK_EVENT);
				}

				// Key45 Make/Break
				simple_code(0x12, MAKE_EVENT);
				simple_code(0x61, MAKE_EVENT);
				simple_code(0x61, BREAK_EVENT);
				simple_code(0x12, BREAK_EVENT);

				if (IS_MASK_SET(u8Sys_Ctrl_Key,RALT_MAKE))
				{
					// RALT Make
					e0_prefix_code(0x11, MAKE_EVENT);
				}
				else
				{
					simple_code(0x11, MAKE_EVENT);
				}
			}
		}
	}
	else
	{
		simple_code(0x49, event);
	}
}

/**
 * @brief Handles the "Fn + L" hotkey event for different keyboard layouts.
 *
 * This function processes the "Fn + L" hotkey event based on the current keyboard ID (`u8KB_ID`).
 * It sends a specific key code using the `simple_code` function, depending on the keyboard layout:
 *   - For EMEA UK keyboards (US2) and EMEA UK keyboards with Copilot (US5), it sends code 0x61.
 *   - For Brazil keyboards (US3) and Brazil keyboards with Copilot (US7), it sends code 0x4A.
 *   - For all other layouts, it sends code 0x4B.
 *
 * @param event The event code associated with the hotkey action.
 */
void HotKey_Fn_L(BYTE event)
{
	switch (u8KB_ID)
	{
	case KB_US2_EMEA_UK : 		/* EMEA UK keyboard(US2) */
	case KB_US5_Europe : 		/* EMEA UK keyboard with Copilot (US5) */
		simple_code(0x61,event);
		break;

	case KB_US3_BRZL :			/* BZRL keyboard (US3) */
	case KB_US7_Brazil :		/* BZRL keyboard with Copilot (US7) */
		simple_code(0x4A,event);
		break;

	default:					/* L Key */
		simple_code(0x4B,event);
		break;
	}
}

/**
 * @brief Handles the hotkey event for Copilot functionality.
 *
 * This function processes the specified hotkey event and triggers different key sequences
 * based on the current system mode and state. It supports factory mode, BIOS diagnostic mode,
 * and a special ACPI OS mode when the system is in S0 (working) state.
 *
 * @param event The type of key event (e.g., MAKE_EVENT, REPEAT_EVENT, BREAK_EVENT).
 *
 * Behavior:
 * - If the system is in factory mode or BIOS F2 diagnostic mode, sends the F23 key code.
 * - If the system is in ACPI OS mode and in S0 state, sends a combination of Win, Shift, and F23 key codes,
 *   with the order depending on the event type.
 * - If AcDc_AutoMode is enabled, clears the auto mode event pending flag and resets related timers.
 */
void HotKey_Copilot(BYTE event)
{
	if (IS_MASK_SET(u8FACTORY_MODE, FnKeyScanCode) || IS_MASK_SET(u8BIOS_OPTION_MODE, uefi_F2_HP_diag))
	{
		/* F2 Diag Mode and factory mode */
		simple_code(0x57, event);		/* F23 */
	}
	else if (IS_MASK_SET(u8SYS_MISC1,acpi_os) && SystemIsS0)
	{
		switch (event)
		{
		case MAKE_EVENT:
		case REPEAT_EVENT:
			e0_prefix_code(0x1F, event);  	/* win key */
			simple_code(0x12, event);		/* shift key */
			simple_code(0x57, event);		/* F23 */
			break;

		case BREAK_EVENT:
			simple_code(0x57, event);		/* F23 */
			simple_code(0x12, event);		/* shift key */
			e0_prefix_code(0x1F, event);	/* win key */
			break;
		}
	}

#ifdef AcDc_AutoMode
	CLEAR_MASK(u8EVENT_PENDING,acdc_auto_mode_en);
	u16AutoMode_OffTimer = 0;
	u16AutoMode_OnTimer = 0;
#endif
}

/**
 * @brief Handles the LATL hotkey event. (Left-ALT Key for KOR keyboard)
 *
 * This function processes the specified hotkey event. If the event is a MAKE_EVENT,
 * it buffers the key code 0xF1.
 *
 * @param event The event type to handle (e.g., MAKE_EVENT).
 */
void HotKey_LATL(BYTE event)
{
	if (event == MAKE_EVENT)
	{
		Buffer_Key(0xF1);
	}
}

/**
 * @brief Handles the HotKey event for RATL. (Right-ALT Key for KOR keyboard)
 *
 * This function processes a hotkey event identified by the parameter `event`.
 * If the event is a MAKE_EVENT (key press), it buffers the key code 0xF2.
 *
 * @param event The event type (e.g., MAKE_EVENT for key press).
 */
void HotKey_RATL(BYTE event)
{
	if (event == MAKE_EVENT)
	{
		Buffer_Key(0xF2);
	}
}

/**
 * @brief Handles the "Plus" key event on the keypad for different keyboard layouts. (Keypad + for BZ keyboard)
 *
 * This function processes the "Plus" key event based on the current keyboard ID (`u8KB_ID`).
 * For Brazilian keypads (KB_US3_BRZL and KB_US7_Brazil), it sends a specific scan code (0x6D).
 * For all other keypads, it sends the standard keypad plus scan code (0x79).
 *
 * @param event The event code associated with the key press or release.
 */
void HotKey_Keypad_Plus(BYTE event)
{
	switch (u8KB_ID)
	{
	/* Brazilian Keypad . */
	case KB_US3_BRZL:		/* BZRL keyboard (US3) */
	case KB_US7_Brazil:		/* BZRL keyboard with Copilot (US7) */
		simple_code(0x6D, event);
		break;

	/* Keypad + */
	default:
		simple_code(0x79,event);
		break;
	}
}

/**
 * @brief Handles the OMEN hotkey (Fn+OMEN) event.
 *
 * This function processes the OMEN hotkey event based on certain system flags.
 * If the system is in factory mode or the ACPI/OS flag is not set, it sends a simple OMEN key code (F18).
 * Otherwise, if the event is a "make" event, it sets the WMI hotkey event and queues an OMCC event in normal mode.
 *
 * @param event The event type (e.g., MAKE_EVENT or BREAK_EVENT) associated with the OMEN hotkey.
 */
void HotKey_Fn_OMEN(BYTE event)
{
	// NEED TO CHECK USE ACPI FLAG OR UEFI F2 FLAG?
	if (IS_MASK_SET(u8FACTORY_MODE, FnKeyScanCode) || IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
	{
		simple_code(0x30, event);	/* OMEN Key (F18) */
	}
	else
	{
		if (event == MAKE_EVENT)
		{
			u8WMI_HOTKEY = WMI_VoodooKey_event;
			ECQEvent(Q_OMCC, SCIMODE_NORMAL);
		}
	}
}

/**
 * @brief Processes a calculator event and triggers the e0_prefix_code function if the event is not a repeat.
 *
 * This function checks if the provided event is not a REPEAT_EVENT. If so, it calls
 * the e0_prefix_code function with a fixed code (0x2B) and the given event.
 *
 * @param event The event code to process. If this is REPEAT_EVENT, no action is taken.
 */
void Calculator(BYTE event)
{
	if (event != REPEAT_EVENT)
	{
		e0_prefix_code(0x2B, event);
	}
}

void Play_Pause(UINT8 event)
{
	if (event != REPEAT_EVENT)
	{
		e0_prefix_code(0x34, event);
	}
}

const FUNCT_PTR_V_B HotKey_Fn_Fx[] =
{
	HotKey_Fn_F1,       // Fn + F1          [D0]
	HotKey_Fn_F2,       // Fn + F2          [D1]
	HotKey_Fn_F3,       // Fn + F3          [D2]
	HotKey_Fn_F4,       // Fn + F4          [D3]
	HotKey_Fn_F5,       // Fn + F5          [D4]
	HotKey_Fn_F6,       // Fn + F6          [D5]
	HotKey_Fn_F7,       // Fn + F7          [D6]
	HotKey_Fn_F8,       // Fn + F8          [D7]
	HotKey_Fn_F9,       // Fn + F9          [D8]
	HotKey_Fn_F10,      // Fn + F10         [D9]
	HotKey_Fn_F11,      // Fn + F11         [DA]
	HotKey_Fn_F12,      // Fn + F12         [DB]
	HotKey_Fn_ESC,      // Fn + ESC         [DC]
	HotKey_Fn_UP,       // Fn + up arrow    [DD]
	HotKey_Fn_DOWN,     // Fn + down arrow  [DE]
	HotKey_Fn_LEFT,     // Fn + left arrow  [DF]
	HotKey_Fn_RIGHT,    // Fn + right arrow [E0]
	HotKey_Fn_P,		// Fn + P 			[E1]
	HotKey_Fn_Space,    // Fn + spcae       [E2]
	HotKey_Fn_PrtSc,    // Fn + PrtSc       [E3]
	HotKey_Fn_Insert,	// Fn + Insert		[E4]
	HotKey_Fn_OMEN,	    // OGH Key          [E5] (Inform OMEN command)
	Calculator, 		// Calculator		[E6] (Calculator)
	HotKey_Fn_Key45,	// Key45			[E7]
	HotKey_Copilot,		// Copilot          [E8]
	HotKey_Fn_L,       	// Fn + L           [E9]
	HotKey_Key53,	  	// ALT Key53		[EA]
	HotKey_Key54,	  	// ALT Key54		[EB]
	HotKey_LATL,	  	// Fn + LALT 		[EC]
	HotKey_RATL,	  	// Fn + RALT		[ED]
	HotKey_Keypad_Plus,	// Fn + Keypad_+	[EE]
	Play_Pause, 		// Play/Pause Key	[EF]
};


/* ----------------------------------------------------------------------------
 * FUNCTION: sskey2_A2_table
 *
 * The A2_TABLE structure contains the following.
 *
 * UINT8 comb;  Bit   Setting Combination Key
 *            ---   -----------------------
 *             7    reserved
 *             6    HP_Fn
 *             5    Fn
 *             4    Numlock
 *             3    Ctrl
 *             2    Alt
 *             1    Shift
 *             0    reserved
 *
 * UINT8 *pntr; Pointer to array for key.
 * ------------------------------------------------------------------------- */
//---------------------------------------------------------------------------
//  Numpad 7 Home   [B0h]
//  Numpad 8 UP     [B1h]
//  Numpad 9 PGUp   [B2h]
//  Numpad *        [B3h]
//  Numpad 4 Left   [B4h]
//  Numpad 5        [B5h]
//  Numpad 6 Right  [B6h]
//  Numpad -        [B7h]
//  Numpad 1 End    [B8h]
//  Numpad 2 Down   [B9h]
//  Numpad 3 PGDn   [BAh]
//  Numpad +        [BBh]
//  Numpad 0 Ins    [BCh]
//  Numpad . Del    [BDh]
//  Numpad /        [BEh]
//---------------------------------------------------------------------------

const UINT8 ss2_9C[] =  // Numpad 7
{
	0x3D,   // Normal       // 7
	0xB0,   // Numlock
	0xB0,   // Fn
	0xB0    // Fn+Numlock
};

const UINT8 ss2_9D[] =  // Numpad 8
{
	0x3E,   // Normal       // 8
	0xB1,   // Numlock
	0xB1,   // Fn
	0xB1    // Fn+Numlock
};

const UINT8 ss2_9E[] =  // Numpad 9
{
	0x46,   // Normal       // 9
	0xB2,   // Numlock
	0xB2,   // Fn
	0xB2    // Fn+Numlock
};

const UINT8 ss2_9F[] =  // Numpad 0
{
	0x45,   // Normal       // 0
	0xBE,   // Numlock
	0xBE,   // Fn
	0xBE    // Fn+Numlock
};

const UINT8 ss2_A0[] =  // Numpad U
{
	0x3C,   // Normal       // U
	0xB4,   // Numlock
	0xB4,   // Fn
	0xB4    // Fn+Numlock
};

const UINT8 ss2_A1[] =  // Numpad I
{
	0x43,   // Normal       // I
	0xB5,   // Numlock
	0xB5,   // Fn
	0xB5    // Fn+Numlock
};

const UINT8 ss2_A2[] =  // Numpad O
{
	0x44,   // Normal       // O
	0xB6,   // Numlock
	0xB6,   // Fn
	0xB6    // Fn+Numlock
};

const UINT8 ss2_A3[] =  // Numpad P
{
	0x4D,   // Normal       // P
	0xB3,   // Numlock
	0xB3,   // Fn
	0xB3    // Fn+Numlock
};

const UINT8 ss2_A4[] =  // Numpad J
{
	0x3B,   // Normal       // J
	0xB8,   // Numlock
	0xB8,   // Fn
	0xB8    // Fn+Numlock
};

const UINT8 ss2_A5[] =  // Numpad K
{
	0x42,   // Normal       // K
	0xB9,   // Numlock
	0xB9,   // Fn
	0xB9    // Fn+Numlock
};

const UINT8 ss2_A6[] =  // Numpad L
{
	0x4B,   // Normal       // L
	0xBA,   // Numlock
	0xBA,   // Fn
	0xBA    // Fn+Numlock
};

const UINT8 ss2_A7[] =  // Numpad ;:
{
	0x4C,   // Normal       // ;:
	0xB7,   // Numlock
	0xB7,   // Fn
	0xB7    // Fn+Numlock
};

const UINT8 ss2_A8[] =  // Numpad M
{
	0x3A,   // Normal       // M
	0xBC,   // Numlock
	0xBC,   // Fn
	0xBC    // Fn+Numlock
};

const UINT8 ss2_A9[] =  // Numpad ,<
{
	0x41,   // Normal       // ,<
	0x41,   // Numlock
	0x41,   // Fn
	0x41    // Fn+Numlock
};

const UINT8 ss2_AA[] =  // Numpad .>
{
	0x49,   // Normal       // .>
	0xBD,   // Numlock
	0xBD,   // Fn
	0xBD    // Fn+Numlock
};

const UINT8 ss2_AB[] =  // Numpad /?
{
	0x4A,   // Normal       // /?
	0xBB,   // Numlock
	0xBB,   // Fn
	0xBB    // Fn+Numlock
};

const UINT8 ss2_AC[] =
{
	0x5A,   // Normal
	0x81,   // Fn
};
//----------------------------------------------------------------
// Function key F1 ~ F12
//----------------------------------------------------------------
const UINT8 ss2_AD[] =  // F1
{
	0x05,   // Normal
	0xD0,   // Fn
	0xD0,   // Fn
	0x05,   // Fn
};

const UINT8 ss2_AE[] =  // F2
{
	0x06,   // Normal
	0xD1,   // Fn
	0xD1,   // Fn
	0x06,   // Fn
};

const UINT8 ss2_AF[] =  // F3
{
	0x04,   // Normal
	0xD2,   // Fn
	0xD2,   // Fn
	0x04,   // Fn
};

const UINT8 ss2_B0[] =  // F4
{
	0x0C,   // Normal
	0xD3,   // Fn
	0xD3,   // Fn
	0x0C,   // Fn
};

const UINT8 ss2_B1[] =  // F5
{
	0x03,   // Normal
	0xD4,   // Fn
	0xD4,   // Fn
	0x03,   // Fn
};

const UINT8 ss2_B2[] =  // F6
{
	0x0B,   // Normal
	0xD5,   // Fn
	0xD5,   // Fn
	0x0B,   // Fn
};

const UINT8 ss2_B3[] =  // F7
{
	0x80,   // Normal
	0xD6,   // Fn
	0xD6,   // Fn
	0x80,   // Fn
};

const UINT8 ss2_B4[] =  // F8
{
	0x0A,   // Normal
	0xD7,   // Fn
	0xD7,   // Fn
	0x0A,   // Fn
};

const UINT8 ss2_B5[] =  // F9
{
	0x01,   // Normal
	0xD8,   // Fn
	0xD8,   // Fn
	0x01,   // Fn
};

const UINT8 ss2_B6[] =  // F10
{
	0x09,   // Normal
	0xD9,   // Fn
	0xD9,   // Fn
	0x09,   // Fn
};

const UINT8 ss2_B7[] =  // F11
{
	0x78,   // Normal
	0xDA,   // Fn
	0xDA,   // Fn
	0x78,   // Fn
};

const UINT8 ss2_B8[] =  // F12
{
	0x07,   // Normal
	0xDB,   // Fn
	0xDB,   // Fn
	0x07,   // Fn
};

const UINT8 ss2_B9[] =  // Shift/Pause/Break
{
	0x89,   // Normal
	0x89,   // Ctrl
	0x91,   // Fn
	0x92,   // Ctrl+Fn
};

const UINT8 ss2_BA[] =
{
	0x3D,
	0xE7,   /* Key 45 */
};

const UINT8 ss2_BB[] =
{
	0x3E,
	0xC6,   /* LShift + key 45 */
};

/* , and Alt + , */
const UINT8 ss2_BC[] =
{
	0x41,
	0xEA,   /* ALT + key 53 */
};

/* . and Alt + . */
const UINT8 ss2_BD[] =
{
	0x49,
	0xEB,   /* ALT + key 54 */
};

/* US6 LALT Lang 2 "Hanguel/English" */
const UINT8 ss2_BE[] =
{
	0x8A,
	0xEC,
};

/* US6 RALT Lang 1 "Hanja" */
const UINT8 ss2_BF[] =
{
	0x8B,
	0xED,
};

const UINT8 ss2_C0[] =
{
	0x00,
};

/* Copilot & Fn+Copilot -> App */
const UINT8 ss2_C1[] =
{
	0xE8,	/* Copilot	*/
	//0xE8,	/* Copilot	*/
	0x84,	/* App		*/
};

const UINT8 ss2_C2[] =
{
	0x00,
};

const UINT8 ss2_C3[] =
{
	0x00,
};

const UINT8 ss2_C4[] =
{
	0x00,
};

const UINT8 ss2_C5[] =
{
	0x00,
};

const UINT8 ss2_C6[] =
{
	0x00,
};

const UINT8 ss2_C7[] =
{
	0x00,
};

const UINT8 ss2_C8[] =
{
	0x00,
};

const UINT8 ss2_C9[] =
{
	0x00,
};

const UINT8 ss2_CA[] =
{
	0x00,
};

const UINT8 ss2_CB[] =
{
	0x00,
};

const UINT8 ss2_CC[] =
{
	0x00,
};

const UINT8 ss2_CD[] =
{
	0x00,
};

const UINT8 ss2_CE[] =
{
	0x00,
};

const UINT8 ss2_CF[] =
{
	0x00,
};

const UINT8 ss2_D0[] =
{
	0x00,
};

const UINT8 ss2_D1[] =
{
	0x00,
};

const UINT8 ss2_D2[] =
{
	0x00,
};

const UINT8 ss2_D3[] =
{
	0x00,
};

const UINT8 ss2_D4[] =
{
	0x00,
};

const UINT8 ss2_D5[] =
{
	0x00,
};

const UINT8 ss2_D6[] =
{
	0x00,
};

const UINT8 ss2_D7[] =
{
	0x00,
};

const UINT8 ss2_D8[] =
{
	0x00,
};

const UINT8 ss2_D9[] =
{
	0x00,
};

const UINT8 ss2_DA[] =
{
	0x00,
};

const UINT8 ss2_DB[] =
{
	0x00,
};

const UINT8 ss2_DC[] =
{
	0x00,
};

const UINT8 ss2_DD[] =
{
	0x00,
};

const UINT8 ss2_DE[] =
{
	0x00,
};

const UINT8 ss2_DF[] =
{
	0x00,
};


/* ----------------------------------------------------------------------------
 * FUNCTION: sskey2_A2_table
 *
 * The A2_TABLE structure contains the following.
 *
 * UINT8 comb;  Bit   Setting Combination Key
 *            ---   -----------------------
 *             7    reserved
 *             6    reserved
 *             5    Fn
 *             4    Numlock
 *             3    Ctrl
 *             2    Alt
 *             1    Shift
 *             0    reserved
 *
 * UINT8 *pntr; Pointer to array for key.
 * ------------------------------------------------------------------------- */
const A2_TABLE sskey2_A2_table[] =
{
	// Keyboard matrix index
	// Keypad -->
#if 0
	{0x30, ss2_9C },    /* index = 00h */   // 0x9C
	{0x30, ss2_9D },    /* index = 01h */   // 0x9D
	{0x30, ss2_9E },    /* index = 02h */   // 0x9E
	{0x30, ss2_9F },    /* index = 03h */   // 0x9F
	{0x30, ss2_A0 },    /* index = 04h */   // 0xA0
	{0x30, ss2_A1 },    /* index = 05h */   // 0xA1
	{0x30, ss2_A2 },    /* index = 06h */   // 0xA2
	{0x30, ss2_A3 },    /* index = 07h */   // 0xA3
	{0x30, ss2_A4 },    /* index = 08h */   // 0xA4
	{0x30, ss2_A5 },    /* index = 09h */   // 0xA5
	{0x30, ss2_A6 },    /* index = 0Ah */   // 0xA6
	{0x30, ss2_A7 },    /* index = 0Bh */   // 0xA7
	{0x30, ss2_A8 },    /* index = 0Ch */   // 0xA8
	{0x30, ss2_A9 },    /* index = 0Dh */   // 0xA9
	{0x30, ss2_AA },    /* index = 0Eh */   // 0xAA
	{0x30, ss2_AB },    /* index = 0Fh */   // 0xAB
	{0x20, ss2_AC },    /* index = 10h */   // 0xAC
#endif
	{0x00, ss2_9C },    /* index = 00h */   // 0x9C
	{0x00, ss2_9D },    /* index = 01h */   // 0x9D
	{0x00, ss2_9E },    /* index = 02h */   // 0x9E
	{0x00, ss2_9F },    /* index = 03h */   // 0x9F
	{0x00, ss2_A0 },    /* index = 04h */   // 0xA0
	{0x00, ss2_A1 },    /* index = 05h */   // 0xA1
	{0x00, ss2_A2 },    /* index = 06h */   // 0xA2
	{0x00, ss2_A3 },    /* index = 07h */   // 0xA3
	{0x00, ss2_A4 },    /* index = 08h */   // 0xA4
	{0x00, ss2_A5 },    /* index = 09h */   // 0xA5
	{0x00, ss2_A6 },    /* index = 0Ah */   // 0xA6
	{0x00, ss2_A7 },    /* index = 0Bh */   // 0xA7
	{0x00, ss2_A8 },    /* index = 0Ch */   // 0xA8
	{0x00, ss2_A9 },    /* index = 0Dh */   // 0xA9
	{0x00, ss2_AA },    /* index = 0Eh */   // 0xAA
	{0x00, ss2_AB },    /* index = 0Fh */   // 0xAB
	{0x00, ss2_AC },    /* index = 10h */   // 0xAC
	// Keypad <--

	// F1~F12 hotkeys -->
	{0x60, ss2_AD },    /* index = 11h */   // 0xAD
	{0x60, ss2_AE },    /* index = 12h */   // 0xAE
	{0x60, ss2_AF },    /* index = 13h */   // 0xAF
	{0x60, ss2_B0 },    /* index = 14h */   // 0xB0
	{0x60, ss2_B1 },    /* index = 15h */   // 0xB1
	{0x60, ss2_B2 },    /* index = 16h */   // 0xB2
	{0x60, ss2_B3 },    /* index = 17h */   // 0xB3
	{0x60, ss2_B4 },    /* index = 18h */   // 0xB4
	{0x60, ss2_B5 },    /* index = 19h */   // 0xB5
	{0x60, ss2_B6 },    /* index = 1Ah */   // 0xB6
	{0x60, ss2_B7 },    /* index = 1Bh */   // 0xB7
	{0x60, ss2_B8 },    /* index = 1Ch */   // 0xB8
	// F1~F12 hotkeys <--
	{0x28, ss2_B9 },    /* index = 1Dh */   // 0xB9 Pause/Break
	{0x80, ss2_BA },    /* index = 1Eh */   // 0xBA
	{0x80, ss2_BB },    /* index = 1Fh */   // 0xBB
	{0x04, ss2_BC },    /* index = 20h */   // 0xBC (ALT + 53)
	{0x04, ss2_BD },    /* index = 21h */   // 0xBD (ALT + 54)
	{0x20, ss2_BE },    /* index = 22h */   // 0xBE (Fn + L-ALT)
	{0x20, ss2_BF },    /* index = 23h */   // 0xBF (Fn + R-ALT)

	{0x00, ss2_C0 },    /* index = 24h */   // 0xC0
	{0x20, ss2_C1 },    /* index = 25h */   // 0xC1 (Copilot)
	{0x00, ss2_C2 },    /* index = 26h */   // 0xC2
	{0x00, ss2_C3 },    /* index = 27h */   // 0xC3
	{0x00, ss2_C4 },    /* index = 28h */   // 0xC4
	{0x00, ss2_C5 },    /* index = 29h */   // 0xC5
	{0x00, ss2_C6 },    /* index = 2Ah */   // 0xC6
	{0x00, ss2_C7 },    /* index = 2Bh */   // 0xC7
	{0x00, ss2_C8 },    /* index = 2Ch */   // 0xC8
	{0x00, ss2_C9 },    /* index = 2Dh */   // 0xC9
	{0x00, ss2_CA },    /* index = 2Eh */   // 0xCA
	{0x00, ss2_CB },    /* index = 2Fh */   // 0xCB
	{0x00, ss2_CC },    /* index = 30h */   // 0xCC
	{0x00, ss2_CD },    /* index = 31h */   // 0xCD
	{0x00, ss2_CE },    /* index = 32h */   // 0xCE
	{0x00, ss2_CF },    /* index = 33h */   // 0xCF
	{0x00, ss2_D0 },    /* index = 34h */   // 0xD0
	{0x00, ss2_D1 },    /* index = 35h */   // 0xD1
	{0x00, ss2_D2 },    /* index = 36h */   // 0xD2
	{0x00, ss2_D3 },    /* index = 37h */   // 0xD3
	{0x00, ss2_D4 },    /* index = 38h */   // 0xD4
	{0x00, ss2_D5 },    /* index = 39h */   // 0xD5
	{0x00, ss2_D6 },    /* index = 3Ah */   // 0xD6
	{0x00, ss2_D7 },    /* index = 3Bh */   // 0xD7
	{0x00, ss2_D8 },    /* index = 3Ch */   // 0xD8
	{0x00, ss2_D9 },    /* index = 3Dh */   // 0xD9
	{0x00, ss2_DA },    /* index = 3Eh */   // 0xDA
	{0x00, ss2_DB },    /* index = 3Fh */   // 0xDB
	{0x00, ss2_DC },    /* index = 40h */   // 0xDC
	{0x00, ss2_DD },    /* index = 41h */   // 0xDD
	{0x00, ss2_DE },    /* index = 42h */   // 0xDE
	{0x00, ss2_DF }     /* index = 43h */   // 0xDF
};


/* ----------------------------------------------------------------------------
 * FUNCTION: sskey2_overlay_table
 * ------------------------------------------------------------------------- */
const UINT8 sskey2_overlay_table[] =
{
	//  Normal      Fn              // Keyboard matrix index
	0xC3, 0xC2, //  Print Scr       Insert          // 0xE0
	0x77, 0x7E, //  Num Lk          Scr LK          // 0xE1
	0xC0, 0xC0, //  Del             Del             // 0xE2
	0xC2, 0xC2, //  Insert          Insert          // 0xE3
	0x98, 0x96, //  Up arrow        PgUp            // 0xE4
	0x99, 0x97, //  Down arrow      PgDn            // 0xE5
	0x9A, 0xDF, //  Left arrow      Home            // 0xE6
	0x9B, 0xE0, //  Right arrow     End             // 0xE7
	0x94, 0x94, //  Home            Home            // 0xE8
	0x96, 0x96, //  PgUp            PgUp            // 0xE9
	0x97, 0x97, //  PgDn            PgDn            // 0xEA
	0x95, 0x95, //  End             End             // 0xEB
	0x76, 0xDC, //  ESC             ESC             // 0xEC
	0xBE, 0xBE, //  KeyPad_/        KeyPad_/        // 0xED
	0xC4, 0xC4, //  Euro Sign       Euro Sign       // 0xEE
	0xC5, 0xC5, //  Dollar Sign     Dollar Sign     // 0xEF
	0x89, 0x91, //  R-Shift         Pause           // 0xF0
	//0x32, 0xE1, //  B               Fn_B            // 0xF1
	0x4D, 0xE1, //  P               Fn_P            // 0xF1
	//0xC3, 0xC3, //  Print Scr     Print Scr       // 0xF2
	0xC3, 0xE3, //  Print Scr       Fn+Print Scr    // 0xF2
	0x29, 0xE2, //  space           Fn_space        // 0xF3
	0xE5, 0xE5, //	OGH Key		    OGH Key         // 0xF4
	0xE6, 0xE6, //	calc key 		calc key 		// 0xF5
	0x79, 0xEE, //  Keypad_+        Fn+Keypad_+     // 0xF6
	0x4B, 0xE9, //  L        		HotKey_Fn_L     // 0xF7
	0xEF, 0xEF, //  Play/Pause 		Play/Pause      // 0xF8
};

// Reserved 0xF1 ~ 0xFF

/* ----------------------------------------------------------------------------
 * Insyde Software Key Number 2
 *
 * 00h         Null
 * 01h - 7Fh   Same as IBM Scan Code, Set2
 * 80h - BFh   Pre-Index for generation Scan Code, Set2
 * C0h - DFh   Pre-Index for PPK function
 * C0h - DFh   Pre-Index for SMI function
 * ------------------------------------------------------------------------- */
/* ----------------------------------------------------------------------------
 * FUNCTION: sskey3_80_table - Insyde Software Key Number 2
 * 80h - BFh   Pre-Index for generation Scan Code, Set2
 * ------------------------------------------------------------------------- */
const UINT8 sskey3_80_table[] =
{
	//-----------------------------------------------------------------
	// Index from keyboard matrix
	//-----------------------------------------------------------------
	// Keyboard matrix index
	0x83,   DO_SIMPLE_CODE,             // [80h] F7 (118)
	0x5A,   DO_E0_PREFIX_CODE,          // [81h] Numpad Enter (108)
	0x1F,   DO_E0_PREFIX_CODE,          // [82h] Windows Left
	0x27,   DO_E0_PREFIX_CODE,          // [83h] Windows Right
	0x2F,   DO_E0_PREFIX_CODE,          // [84h] Application
	0x37,   DO_E0_PREFIX_CODE,          // [85h] Power event
	0x3F,   DO_E0_PREFIX_CODE,          // [86h] Sleep event
	0x5E,   DO_E0_PREFIX_CODE,          // [87h] Wake event
	LShift, DO_CONTROL_EFFECT,          // [88h] 12 Shift(L)
	RShift, DO_CONTROL_EFFECT,          // [89h] 59 Shift(R)
	LAlt,   DO_CONTROL_EFFECT,          // [8Ah] 11 Alt(L)
	RAlt,   DO_CONTROL_EFFECT_E0,       // [8Bh] E0 11 Alt(R)
	LCtrl,  DO_CONTROL_EFFECT,          // [8Ch] 14 Crtl(L)
	RCtrl,  DO_CONTROL_EFFECT_E0,       // [8Dh] E0 14 Ctrl(R)
	FN,     DO_CONTROL_EFFECT,          // [8Eh] Fn
	OVLAY,  DO_CONTROL_EFFECT,          // [8Fh] Overlay
	0x00,   DO_SIMPLE_CODE,             // [90h] Reserved
	0x00,   DO_SPECIAL_CODE,            // [91h] Pause (126)
	0x01,   DO_SPECIAL_CODE,            // [92h] Break
	0x84,   DO_SIMPLE_CODE,             // [93h] (124) Alt-Case (SysRq)
	0x6C,   DO_E0_PREFIX_CODE,          // [94h] Home
	0x69,   DO_E0_PREFIX_CODE,          // [95h] End
	0x7D,   DO_E0_PREFIX_CODE,          // [96h] Page up
	0x7A,   DO_E0_PREFIX_CODE,          // [97h] Page down
	0x75,   DO_E0_PREFIX_CODE,          // [98h] UP arrow
	0x72,   DO_E0_PREFIX_CODE,          // [99h] Down arrow
	0x6B,   DO_E0_PREFIX_CODE,          // [9Ah] Left arrow
	0x74,   DO_E0_PREFIX_CODE,          // [9Bh] Right arrow

	//-----------------------------------------------------------------
	// For MicroSoft enhance keyboard feature.
	//-----------------------------------------------------------------
	0x4D, DO_E0_PREFIX_CODE,            // [9Ch] Next Track event
	0x15, DO_E0_PREFIX_CODE,            // [9Dh] Prev Track event
	0x3B, DO_E0_PREFIX_CODE,            // [9Eh] Stop event
	0x34, DO_E0_PREFIX_CODE,            // [9Fh] Play/Pause event
	0x23, DO_E0_PREFIX_CODE,            // [A0h] Mute event
	0x32, DO_E0_PREFIX_CODE,            // [A1h] Volume Up event
	0x21, DO_E0_PREFIX_CODE,            // [A2h] Volume Down event
	0x48, DO_E0_PREFIX_CODE,            // [A3h] Mail event
	0x10, DO_E0_PREFIX_CODE,            // [A4h] Search event
	0x3A, DO_E0_PREFIX_CODE,            // [A5h] Web/Home event
	0x38, DO_E0_PREFIX_CODE,            // [A6h] Back event
	0x30, DO_E0_PREFIX_CODE,            // [A7h] Forward event
	0x28, DO_E0_PREFIX_CODE,            // [A8h] Stop event
	0x20, DO_E0_PREFIX_CODE,            // [A9h] Refresh event
	0x18, DO_E0_PREFIX_CODE,            // [AAh] Favorites event
	0x2B, DO_E0_PREFIX_CODE,            // [ABh] Caluator event
	0x40, DO_E0_PREFIX_CODE,            // [ACh] My Computer event
	0x50, DO_E0_PREFIX_CODE,            // [ADh] Media event
	0x00, DO_SIMPLE_CODE,               // [AEh] Reserved
	0x00, DO_SIMPLE_CODE,               // [AFh] Reserved

	//-----------------------------------------------------------------
	// Index from sskey2_A2_table
	//-----------------------------------------------------------------
	0x6C, DO_SIMPLE_CODE,               // Numpad 7 Home    [B0h]
	0x75, DO_SIMPLE_CODE,               // Numpad 8 UP      [B1h]
	0x7D, DO_SIMPLE_CODE,               // Numpad 9 PGUp    [B2h]
	0x7C, DO_SIMPLE_CODE,               // Numpad *         [B3h]
	0x6B, DO_SIMPLE_CODE,               // Numpad 4 Left    [B4h]
	0x73, DO_SIMPLE_CODE,               // Numpad 5         [B5h]
	0x74, DO_SIMPLE_CODE,               // Numpad 6 Right   [B6h]
	0x7B, DO_SIMPLE_CODE,               // Numpad -         [B7h]
	0x69, DO_SIMPLE_CODE,               // Numpad 1 End     [B8h]
	0x72, DO_SIMPLE_CODE,               // Numpad 2 Down    [B9h]
	0x7A, DO_SIMPLE_CODE,               // Numpad 3 PGDn    [BAh]
	0x79, DO_SIMPLE_CODE,               // Numpad +         [BBh]
	0x70, DO_SIMPLE_CODE,               // Numpad 0 Ins     [BCh]
	0x71, DO_SIMPLE_CODE,               // Numpad . Del     [BDh]
	0x4A, DO_E0_PREFIX_CODE,            // Numpad /         [BEh]
	0x00, DO_SIMPLE_CODE,               // Reserved         [BFh]

	0x71, DO_E0_PREFIX_CODE,            // Delete           [C0h]
	0x84, DO_SIMPLE_CODE,               // SysRq            [C1h]
	0x70, DO_E0_PREFIX_CODE,            // Insert           [C2h]
	0x7C, DO_E0_PREFIX_CODE,            // Print Screen     [C3h]
	0x41, DO_E0_PREFIX_CODE,            // Euro Sign        [C4h]
	0x49, DO_E0_PREFIX_CODE,            // Dollar Sign      [C5h]
	0x03, DO_SPECIAL_CODE,              // BZ - Shift+key45	[C6h]
	0x00, DO_SIMPLE_CODE,               // Reserved         [C7h]
	0x00, DO_SIMPLE_CODE,               // Reserved         [C8h]
	0x00, DO_SIMPLE_CODE,               // Reserved         [C9h]
	0x00, DO_SIMPLE_CODE,               // Reserved         [CAh]
	0x00, DO_SIMPLE_CODE,               // Reserved         [CBh]
	0x00, DO_SIMPLE_CODE,               // Reserved         [CCh]
	0x00, DO_SIMPLE_CODE,               // Reserved         [CDh]
	0x00, DO_SIMPLE_CODE,               // Reserved         [CEh]
	0x00, DO_SIMPLE_CODE,               // Reserved         [CFh]

	// Function key F1 ~ F12
	0, DO_COSTOMER_FUNCTION,            // Function key F1          [D0h]
	1, DO_COSTOMER_FUNCTION,            // Function key F2          [D1h]
	2, DO_COSTOMER_FUNCTION,            // Function key F3          [D2h]
	3, DO_COSTOMER_FUNCTION,            // Function key F4          [D3h]
	4, DO_COSTOMER_FUNCTION,            // Function key F5          [D4h]
	5, DO_COSTOMER_FUNCTION,            // Function key F6          [D5h]
	6, DO_COSTOMER_FUNCTION,            // Function key F7          [D6h]
	7, DO_COSTOMER_FUNCTION,            // Function key F8          [D7h]
	8, DO_COSTOMER_FUNCTION,            // Function key F9          [D8h]
	9, DO_COSTOMER_FUNCTION,            // Function key F10         [D9h]
	10, DO_COSTOMER_FUNCTION,           // Function key F11         [DAh]
	11, DO_COSTOMER_FUNCTION,           // Function key F12         [DBh]
	12, DO_COSTOMER_FUNCTION,           // Function key Esc         [DCh]
	13, DO_COSTOMER_FUNCTION,           // Function key Up arrow    [DDh]
	14, DO_COSTOMER_FUNCTION,           // Function key Down arrow  [DEh]
	15, DO_COSTOMER_FUNCTION,           // Function key Left arrow  [DFh]
	16, DO_COSTOMER_FUNCTION,           // Function key Right arrow [E0h]
	17, DO_COSTOMER_FUNCTION,           // Function key B           [E1h]
	18, DO_COSTOMER_FUNCTION,           // Function key Space       [E2h]
	19, DO_COSTOMER_FUNCTION,           // Function PrtSc           [E3h]
	20, DO_COSTOMER_FUNCTION,           // Function Insert          [E4h]
	21, DO_COSTOMER_FUNCTION,           // Function OGH Key         [E5h]
	22, DO_COSTOMER_FUNCTION,			// Function Calculator		[E6h]
	23, DO_COSTOMER_FUNCTION,			// Function Key45			[E7h]
	24, DO_COSTOMER_FUNCTION,			// Function Copilot         [E8h]
	25, DO_COSTOMER_FUNCTION,           // Function + L	      		[E9h]
	26, DO_COSTOMER_FUNCTION,           // ALT + 53		     		[EAh]
	27, DO_COSTOMER_FUNCTION,           // ALT + 54		      		[EBh]
	28, DO_COSTOMER_FUNCTION,           // Function key + LALT		[ECh]
	29, DO_COSTOMER_FUNCTION,           // Function key + RALT		[EDh]
	30, DO_COSTOMER_FUNCTION,           // Function key + Keypad_+	[EEh]
	31, DO_COSTOMER_FUNCTION,           // Play/Pause               [EFh]
};

// Reserved 0xE0 ~ 0xFF
/**
 * @brief Checks for a keyboard S3 wake event and triggers the appropriate wake-up sequence.
 *
 * This function sets the keyboard wake bit in the system wake source variable,
 * logs the wake-up reason, and then initiates the system wake-up process.
 * Depending on the build configuration, it either generates an ACPI SCI interrupt
 * or pulses the system power button to wake the system.
 *
 * @note
 * - If WIN11_24H2_WAKE_EVENT is defined, the function generates an ACPI SCI interrupt.
 * - Otherwise, it pulses the system power button for a predefined duration.
 */
void CheckKBS3Wake(void)
{
	SET_MASK(u8SYS_WAKE_SOURCE,kbd_wake);
	WakeUpReasonFIFO(u8SYS_WAKE_SOURCE);
#ifdef WIN11_24H2_WAKE_EVENT
	/*
	 * SCI pin to wake up system
	 */
	ACPI_Gen_Int(QeventSCI);
#else
	PulseSBPowerButton(T_MS_WAKE);
#endif
}

/**
 * @brief Handles keyboard hook events for system wake functionality.
 *
 * This function processes keyboard scan values and determines if the system should wake from S3 (suspend to RAM)
 * or handle special wake/debug events, depending on the current power state and configuration.
 *
 * @param KSIValus The keyboard scan input value (KSI).
 * @param KSOValus The keyboard scan output value (KSO).
 *
 * @note
 * - If EC_S3_KBD_WAKE_SUPPORT is enabled and the system is in S3, checks if the lid is open and any key wake is enabled,
 *   then calls CheckKBS3Wake().
 * - If AMD_MS_WAKE_DEBUG is enabled and the system is in S0, checks for a specific LED event and updates the wake code,
 *   pushing it to the wake reason FIFO if appropriate.
 */
void Hook_keyboard(UINT8 KSIValus, UINT8 KSOValus)
{
#if (EC_S3_KBD_WAKE_SUPPORT)

	if (SystemIsS3)
	{
		if (IS_MASK_CLEAR(u8EVENT_STATUS,evt_lid) && IS_MASK_SET(u8EC_PSW,ec_anykey_wake)) // LID open
		{
			CheckKBS3Wake();
		}
	}

#ifdef AMD_MS_WAKE_DEBUG

	if (SystemIsS0)
	{
		if (IS_MASK_SET(u8KBLed_Event,CS_Leave_LED))
		{
			if ((u8MSWake_Code != 0x0C) && IS_MASK_CLEAR(u8SYS_WAKE_SOURCE,kbd_wake))
			{
				u8MSWake_Code = 0x0C;
				WakeUpReasonFIFO(u8MSWake_Code);
			}
		}
	}

#endif
#endif
}

#ifndef KB_HW_KeyScan   // Firmware scan keyboard
/**
 * @brief Handles keyboard hook events, specifically for S3 (suspend to RAM) wake support.
 *
 * This function checks if the system is in S3 state and, if so, determines whether
 * a keyboard event should trigger a wake-up. It verifies that the lid is open and
 * that the "any key wake" feature is enabled before calling the wake check function.
 *
 * @param KSIValus The value representing the current KSI (keyboard scan in) state.
 * @param KSOValus The value representing the current KSO (keyboard scan out) state.
 */
void Et_Hook_keyboard(UINT8 KSIValus, UINT8 KSOValus)
{
#if (EC_S3_KBD_WAKE_SUPPORT)

	if (SystemIsS3)
	{
		if (IS_MASK_CLEAR(u8EVENT_STATUS,evt_lid) && IS_MASK_SET(u8EC_PSW,ec_anykey_wake)) // LID open
		{
			CheckKBS3Wake();
		}
	}

#endif
}
#endif

/**
 * @brief Sets up the scanner table pointer based on the current keyboard ID.
 *
 * This function assigns the appropriate scanner table pointer (`Scanner_Table_Pntr`)
 * according to the value of `u8KB_ID`, which represents the keyboard type.
 * It selects the correct keyboard scan table from various predefined tables,
 * such as `Keyboard_Tables`, `Keyboard_US2_Tables`, `Keyboard_US6_Tables`, or `Keyboard_BZ_Tables`.
 * If the keyboard ID does not match any specific case, it defaults to `Keyboard_Tables`.
 * Additionally, it sets the extended key table pointer (`Extendkey_Table_Pntr`)
 * to the start of the `Ext_Keyboard_Tables` array.
 *
 * @note This function should be called whenever the keyboard type changes to ensure
 *       the correct scan table is used for key processing.
 */
void Hook_Setup_Scanner_Pntr(void)
{
	switch (u8KB_ID)
	{
	case KB_Non_Jap_Keyboard :	/* 0 */
	case KB_Jap_Keyboard :		/* 2 */
	case KB_UK2_BRZL :			/* 4 */
		Scanner_Table_Pntr = &Keyboard_Tables[0];
		break;

	case KB_US2_EMEA_UK :		/* 3 */
	case KB_US4_LA :			/* 6 */
	case KB_US5_Europe :		/* 7 */
		Scanner_Table_Pntr = &Keyboard_US2_Tables[0];
		break;

	case KB_US6_Korea :			/* 8 */
		Scanner_Table_Pntr = &Keyboard_US6_Tables[0];
		break;

	case KB_US3_BRZL :			/* 5 */
	case KB_US7_Brazil :		/* 9 */
		Scanner_Table_Pntr = &Keyboard_BZ_Tables[0];
		break;

	default:
		Scanner_Table_Pntr = &Keyboard_Tables[0];
		break;
	}

	Extendkey_Table_Pntr = &Ext_Keyboard_Tables[0];
}


#if (GPO_EXT_MATRIX)
/**
 * @brief Sets the GPIO scan pin to high state.
 *
 * This function sets the GPIO scan pin (GPOKeyPin1) to a high logic level.
 * The code for conditional execution based on GPO_EXT_MATRIX is currently commented out.
 * Intended for use in GPIO matrix scanning routines.
 */
void Hook_SetGPIOScanPinH(void)
{
	//if(GPO_EXT_MATRIX)
	//{
	GPOKeyPin1H;
	//}
}

/**
 * @brief Sets the GPIO scan pin to low state.
 *
 * This function is intended to set a specific GPIO pin (used for scanning purposes)
 * to a low logic level. The actual pin and logic may depend on the hardware configuration.
 * The commented-out code suggests that this function may be conditionally compiled or
 * executed based on the state of GPO_EXT_MATRIX.
 *
 * Note: The macro or function `GPOKeyPin1L` is assumed to perform the actual pin operation.
 */
void Hook_SetGPIOScanPinL(void)
{
	//if(GPO_EXT_MATRIX)
	//{
	GPOKeyPin1L;
	//}
}

/**
 * @brief Sets the control value for the GPIO scan pin.
 *
 * This function configures the GPIO scan pin control register (GPOKeyPin1Ctl)
 * to set the pin as an output. The code for conditional configuration based on
 * GPO_EXT_MATRIX is currently commented out, so the pin is always set to output.
 *
 * @note The function currently sets GPOKeyPin1Ctl to 0x40 unconditionally.
 */
void Hook_SetGPIOScanPinCtrl(void)
{
	//if(GPO_EXT_MATRIX)
	//{
	GPOKeyPin1Ctl = 0x40;       // output
	//}
}

#endif

/**
 * @brief Processes the break (release) scan code event for the Windows key.
 *
 * This function checks if the system is in the S0 (working) state and if there is a pending
 * delay for the Windows key break event. If the delay counter (`Action_Key_Delay_BreakWin`)
 * is non-zero, it decrements the counter. When the counter reaches zero, it triggers the
 * break event for the Windows key by calling `e0_prefix_code` with the appropriate parameters.
 *
 * Preconditions:
 * - `SystemIsS0` must indicate the system is in the S0 state.
 * - `Action_Key_Delay_BreakWin` is a delay counter for the Windows key break event.
 *
 * Side Effects:
 * - May call `e0_prefix_code` to signal a Windows key break event.
 */
void ProcessWinKeyBreakScanCode(void)		// [CHECKED]
{
	if (SystemIsS0)
	{
		if (Action_Key_Delay_BreakWin != 0x00)
		{
			if (--Action_Key_Delay_BreakWin == 0x00)
			{
				e0_prefix_code(0x1F, BREAK_EVENT);	// win key
			}
		}
	}
}

/**
 * @brief Decrements the hotkey debounce timer if it is not zero.
 *
 * This function checks the value of the global variable `u8Hotkey_Delay_Time`.
 * If the value is not zero, it decrements the timer by one. This is typically
 * used to implement a debounce mechanism for hotkey inputs, ensuring that
 * hotkey events are not triggered too frequently.
 */
void Hook_HotkeyDebounceTime(void)		// [CHECKED]
{
	if (u8Hotkey_Delay_Time != 0)
	{
		u8Hotkey_Delay_Time--;
	}
}

/**
 * @brief Calculates the index for a combination key event with BIT6 consideration.
 *
 * This function checks if the HP action key feature is enabled (when HP_ACTION_KEY is defined).
 * If the HP hotkey is present and the action key is enabled, it further checks if none of the
 * modifier keys (Ctrl, Alt, Shift, Win) are pressed. If so, it returns 0xFF to indicate a special
 * combination. Otherwise, it returns 0x00.
 *
 * @return BYTE Returns 0xFF if the HP action key is enabled and no modifier keys are pressed,
 *              otherwise returns 0x00.
 */
BYTE Hook_calc_index_comb_BIT6(void)
{
#ifdef HP_ACTION_KEY			//OEM_IN_KERNAL

	// Combination has HP hotkey.
	if (IS_MASK_SET(u8SYS_MISC1,acpi_os))
	{
		if (IS_MASK_SET(u8SYS_MISC1, action_key_en)) // HP action key
		{
			if ((Scanner_State&=(BIT1+BIT2+BIT3+BIT4))==0x00 && WindowsKey==0)	 // Ctrl or Alt or Shift Win are not pressed
			{
				return 0xFF;
			}
		}
	}

#endif					//OEM_IN_KERNAL
	return (0x00);
}

/**
 * @brief Handles special key combinations for Brazilian keyboard layouts.
 *
 * This function processes key events for specific table entries and events,
 * particularly for the Brazilian keyboard layouts (KB_US3_BRZL and KB_US7_Brazil).
 * It manages the state of control flags related to the Right Alt (RALT) key and
 * the '7' and '8' keys, enabling or disabling special behavior when these keys
 * are pressed in combination.
 *
 * - On MAKE_EVENT, sets the corresponding bit in the control flag for the key.
 * - On BREAK_EVENT, clears the corresponding bit.
 * - If RALT and both '7' and '8' are pressed, sets the RALT_BZ_En flag and returns 0xFF.
 * - On REPEAT_EVENT, if RALT_BZ_En is set, returns 0xFF.
 * - On BREAK_EVENT, if RALT_BZ_En is set and both '7' and '8' are released, clears RALT_BZ_En.
 * - For non-Brazilian layouts, clears related flags if RALT_BZ_En and both '7' and '8' are set.
 *
 * @param p_table_entry The table entry representing the key.
 * @param p_event The event type (MAKE_EVENT, BREAK_EVENT, REPEAT_EVENT).
 * @return BYTE Returns 0xFF if the special combination is handled, otherwise 0.
 */
BYTE Hook_calc_index_comb_BIT7(BYTE p_table_entry, BYTE p_event)
{
	if ((u8KB_ID == KB_US3_BRZL) || (u8KB_ID == KB_US7_Brazil))
	{
		if (p_event == MAKE_EVENT)
		{
			uControl_Flag |= BIT(p_table_entry-0xBA+1);		/* RALT_7_Make OR RALT_8_Make */
		}
		else if ((p_event == BREAK_EVENT))
		{
			uControl_Flag &= ~(BIT(p_table_entry-0xBA+1));	/* RALT_7_Make OR RALT_8_Make */
		}

		if (p_event == MAKE_EVENT)
		{
			if (IS_MASK_SET(uControl_Flag, CTRLB_RALT)
					&& IS_MASK_SET(uControl_Flag, (RALT_7_Make+RALT_8_Make)))
			{
				SET_MASK(uControl_Flag, RALT_BZ_En);
				return 0xFF;
			}
		}
		else if (p_event == REPEAT_EVENT)
		{
			if (IS_MASK_SET(uControl_Flag, RALT_BZ_En))
			{
				return 0xFF;
			}
		}
		else if (p_event == BREAK_EVENT)
		{
			if (IS_MASK_SET(uControl_Flag, RALT_BZ_En))
			{
				if (IS_MASK_CLEAR(uControl_Flag, (RALT_7_Make+RALT_8_Make)))
				{
					CLEAR_MASK(uControl_Flag, RALT_BZ_En);
				}

				return 0xFF;
			}
		}
	}
	else
	{
		if (IS_MASK_SET(uControl_Flag, RALT_BZ_En)
				&& IS_MASK_SET(uControl_Flag, (RALT_7_Make+RALT_8_Make)))
		{
			CLEAR_MASK(uControl_Flag, RALT_BZ_En);
			CLEAR_MASK(uControl_Flag, RALT_7_Make);
			CLEAR_MASK(uControl_Flag, RALT_8_Make);
			return 0xFF;
		}
	}

	return 0;
}

/**
 * ****************************************************************************

* @parameter, state flags
*		 event = Contact event (MAKE_EVENT, BREAK_EVENT, or REPEAT_EVENT)
*		 temp_scanner_state
*
*  The following bits are defined for state flags and temp_scanner_state:
*		NUM_LOCK
*		LEFT
*		RIGHT
*		ALT
*		CONTROL
*		OVERLAY
*		FN
 * ****************************************************************************
 */
/**
 * @brief Handles the effect of a control key event.
 *
 * This function processes the state of control keys and applies the necessary
 * actions or sets specific flags based on the key state. The implementation
 * may include handling for keys such as Left Alt (LAlt), but currently, this
 * logic is disabled via preprocessor directives.
 *
 * @param state The current state of the control keys, typically represented as a bitmask.
 */
void Hook_Control_Effect_KeyMake(BYTE state)
{
	//OEM_IN_KERNAL
#if 0
	if (state &LAlt)
	{
		SET_MASK(US4_Special_key,US4_LALT_Make);
	}

#endif
	//OEM_IN_KERNAL
}

/**
 * @brief Handles the break (release) event for the Control Effect Key, particularly the Fn key.
 *
 * This function processes the key break event for the Fn key and manages related state variables.
 * It checks for specific key break codes and handles the release of associated keys, sending
 * appropriate scan codes for break events. Additionally, it manages model-specific behavior for
 * Fn+F2 key break events.
 *
 * @param state The current state of the key matrix, with relevant modifier bits (e.g., FN, LAlt).
 *
 * Key behaviors:
 * - If the FN key is active, checks FN_Key_Break and FN_Key_Break_HS to determine which scan codes
 *   to send and how to reset state.
 * - If the system model indicates a Fn+F2 make event occurred, sends the Fn+F2 break scan code and
 *   clears the relevant flag.
 * - Contains commented-out logic for handling LAlt key break state.
 */
void Hook_Control_Effect_KeyBreak(BYTE state)
{
	//OEM_IN_KERNAL
	if (state & FN)
	{
		if (FN_Key_Break == 0x4D)
		{
			if (FN_Key_Break_HS==0x00)
			{
				FN_Key_Break = 0x00;
				e0_prefix_code(0x1F, BREAK_EVENT);
			}
			else
			{
				FN_Key_Break = 0x00;
				FN_Key_Break_HS = 0x00;
				simple_code(0x4D, BREAK_EVENT);
				e0_prefix_code(0x1F, BREAK_EVENT);
			}
		}
		else
		{
			FN_Key_Break = 0x00;
			FN_Key_Break_HS = 0x00;
		}

		if (IS_MASK_SET(u8SYS_MODEL,fnf2_1st_make))
		{
			// send Fn+F2 break scan code
			e0_prefix_code(0x13,BREAK_EVENT);
			CLEAR_MASK(u8SYS_MODEL,fnf2_1st_make);
		}
	}
	else
	{
#if 0

		if (state &LAlt)
		{
			CLEAR_MASK(US4_Special_key,US4_LALT_Make);
		}

#endif
	}

	//OEM_IN_KERNAL
}

/**
 * @brief Handles the "Control Effect E0" key make event.
 *
 * This function processes the key make event for a specific control effect (E0).
 * The implementation may set special key flags or perform other actions based on the
 * input state. Currently, the code for handling the right Alt (RAlt) key is disabled.
 *
 * @param state The current state of the key(s), typically a bitmask indicating which keys are active.
 */
void Hook_Control_Effect_E0_KeyMake(BYTE state)
{
	//OEM_IN_KERNAL
#if 0
	if (state &RAlt)
	{
		SET_MASK(US4_Special_key,US4_RALT_Make);
	}

#endif
	//OEM_IN_KERNAL
}

/**
 * @brief Handles the key break event for the E0 control effect.
 *
 * This function is intended to process the key break (release) event for a specific
 * control key (E0) in the keyboard scan code handling logic. The function currently
 * contains conditional code (disabled with #if 0) that would clear the US4_RALT_Make
 * mask from the US4_Special_key variable if the right Alt (RAlt) key state is detected.
 *
 * @param state The current state of the keyboard, typically a bitmask indicating which keys are active.
 */
void Hook_Control_Effect_E0_KeyBreak(BYTE state)
{
	//OEM_IN_KERNAL
#if 0
	if (state &RAlt)
	{
		CLEAR_MASK(US4_Special_key,US4_RALT_Make);
	}

#endif
	//OEM_IN_KERNAL
}

/**
code_byte : HotKey_Fn_Fx[] pntr
**/

/**
 * @brief Handles customer-specific key event actions, particularly for HP action key mode.
 *
 * This function processes key events based on the provided scan code and event type.
 * If the HP action key mode is enabled (checked via the action_key_en mask in u8SYS_MISC1),
 * and the scan code corresponds to F1~F12 (code_byte < 12), it sets the
 * ActionMode_AnyHotkeyMake flag to indicate a key "make" (press) event.
 *
 * @param code_byte The scan code of the key event (expected: 0-11 for F1~F12).
 * @param event The type of key event (e.g., MAKE_EVENT or BREAK_EVENT).
 */
void Hook_costomer_function(BYTE code_byte, BYTE event)
{
	//OEM_IN_KERNAL
	if (IS_MASK_SET(u8SYS_MISC1, action_key_en)) // HP action key mode
	{
		if (code_byte<12)                   // F1 ~ F12
		{
			if (event==BREAK_EVENT)
			{
				//ActionMode_AnyHotkeyMake = 0x00;  // Break
			}
			else
			{
				ActionMode_AnyHotkeyMake = 0x01;    // Make
			}
		}
	}

	//OEM_IN_KERNAL
}

#ifdef HP_FnLockToggling

/**
 * @brief Updates the Fn Lock status and manages the hotkey inhibit state.
 *
 * This function determines whether the Fn Lock and associated hotkey functionality
 * should be inhibited based on various system and event status flags. It checks
 * for conditions such as tablet mode, lid status, system power states, BIOS commands,
 * and key combinations (Fn, Shift, Alt, Ctrl, Windows). Depending on these conditions,
 * it sets or clears the inhibit state and updates the scan_action_key_mode accordingly.
 *
 * The function also ensures that in certain power states (e.g., S5 or when PCH power is off),
 * the inhibit is cleared to avoid leakage. The inhibit state is then used to enable or disable
 * hotkey functionality by setting or clearing the hotkey_disable flag.
 *
 * @return BYTE Returns the current inhibit state (1 if inhibited, 0 otherwise).
 */
void Oem_Update_FnLock_status()
{
	BYTE inhibit = 0;
	BYTE mode = 0;

	if ((xEC_HostCSFlg)
#if (HP_X360_MODEL)
			|| (IS_MASK_SET(KBTPMISC2, TPDSendOK))	   //  Tablet mode
#endif
			|| IS_MASK_SET(u8EVENT_STATUS,evt_lid)
			|| IS_MASK_SET(sEVT_STATUS, evt_LID_TABLET)
	   )
	{
		inhibit = 1;
	}

	if (SystemNotS0&&SystemNotS3)
	{
		inhibit = 1;
	}

	if (IS_MASK_SET(u8EVENT_STATUS,evt_lid))
	{
		inhibit = 1;
	}

	if (Ccb42_DISAB_KEY == 1)
	{
		inhibit = 1;
	}

	if (bBiosCmd==0x5E)
	{
		inhibit = 1;
	}

	if (IS_MASK_SET(sEVT_STATUS, evt_LID_TABLET))
	{
		inhibit = 1;
	}

	//if(IS_MASK_SET(temp_scanner_state.byte,(LAlt|RAlt|LCtrl|RCtrl)))
	//	inhibit = 1;

	if (IS_MASK_CLEAR(u8SYS_MISC1,acpi_os))
	{
		inhibit = 1;
	}
	else
	{
		/*
		// inhibit | action(b2),  Fn(b1),  shift/alt/ctrl/win(b0)
		//	 on    |	0			0		   0
		//	 on    |	0			0		   1
		//	off    |	0			1		   0
		//	off    |	0			1		   1
		//	off    |	1			0		   0
		//	 on    |	1			0		   1
		//	 on    |	1			1		   0
		//	off    |	1			1		   1
		//		   |
		//		   |
		//		   |
		*/
		mode = 0;

		if (IS_MASK_SET(u8SYS_MISC1,action_key_en))
		{
			mode|=BIT2;
		}

		if (IS_MASK_SET(temp_scanner_state.byte,FN) || FnStickKey)
		{
			mode|=BIT1;
		}

		if (IS_MASK_SET(temp_scanner_state.byte,(LAlt|RAlt|LCtrl|RCtrl|LShift|RShift))||WindowsKey)
		{
			mode|=BIT0;
		}

		scan_action_key_mode = mode;

		//if(IS_MASK_SET(temp_scanner_state.byte,(LAlt|RAlt|LCtrl|RCtrl))||WindowsKey)
		//	inhibit = 1;
		if (((mode <=4)&&(mode >= 2))||(mode ==7))
		{
		}
		else
		{
			inhibit = 1;
		}

#if 0

		if (((mode <=4)&&(mode >= 2)))
		{
			//			inhibit = 0;
		}
		else if (mode ==7)
		{
#if 0

			if (IS_MASK_SET(temp_scanner_state.byte,(LShift|RShift)))
			{
				if (IS_MASK_SET(temp_scanner_state.byte,(LAlt|RAlt|LCtrl|RCtrl))||WindowsKey)
				{
				}
				else
				{
					inhibit = 1;
				}
			}

#endif
		}
		else
		{
			inhibit = 1;
		}

#endif
	}

	if (SystemIsS5 //inhibit set low, avoid leakage in S5.
			|| IS_MASK_CLEAR(PowerSeqFlag1, PCH_Power_On))	// to avoid Fn_Lock_EC leakage
	{
		inhibit = 0;
	}

	if (inhibit)
	{
		inhibit_on();
	}
	else
	{
		inhibit_off();
	}

	if (inhibit)
	{
		SET_MASK(scan_action_key_status,hotkey_disable);
	}
	else
	{
		CLEAR_MASK(scan_action_key_status,hotkey_disable);
	}

	return inhibit;
}

#endif

/**
 * @brief Handles keyboard event updates for key press and release.
 *
 * This function updates the keyboard LED event and timer status based on the
 * received event type. When a key is pressed (MAKE_EVENT), it sets the
 * KB_Press mask in u8KBLed_Event, resets the u8KBLed_Timer, and clears the
 * KB_BL_OFF_BY_Timeout mask. When a key is released (BREAK_EVENT), it clears
 * the KB_Press mask.
 *
 * If HP_FnLockToggling is defined, it also updates the Fn Lock status.
 *
 * @param event The keyboard event type (MAKE_EVENT for press, BREAK_EVENT for release).
 */
void Hook_SendKey_update(BYTE event)
{
	if (event == MAKE_EVENT)
	{
		SET_MASK(u8KBLed_Event, KB_Press);		/* Use for timeout count */
		u8KBLed_Timer = 0;						/* Recovery status after timeout */
		CLEAR_MASK(u8KBLed_Event, KB_BL_OFF_BY_Timeout);
	}
	else if (event == BREAK_EVENT)
	{
		CLEAR_MASK(u8KBLed_Event, KB_Press);
	}

#ifdef HP_FnLockToggling
	Oem_Update_FnLock_status();
#endif
}
