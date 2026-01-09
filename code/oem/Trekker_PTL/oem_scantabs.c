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



// For HP Small keyboard
const UINT8 Keyboard_Tables[] =
{
	//MY0   1    2    3    4    5    6    7    8    9   10   11   12   13   14   15
	0x00,0x58,0xAD,0x00,0x32,0xB4,0x51,0x00,0x31,0x00,0x55,0xB8,0x00,0x8B,0xF7,0xCC,
	0x00,0xEC,0xB0,0x82,0x34,0xB3,0x00,0x00,0x33,0x00,0x52,0xB7,0x00,0x00,0x66,0x00,
	0x8C,0x0D,0xAF,0x00,0x2C,0xB2,0x5B,0x00,0x35,0x00,0x54,0xB6,0x00,0x00,0x77,0xE8,
	0x00,0x0E,0xAE,0x00,0x2E,0xB1,0x61,0x8E,0x36,0x00,0x4E,0xB5,0x84,0x00,0x5D,0xF5,
	0xC1,0x1C,0x23,0x6A,0x2B,0x1B,0x42,0x00,0x3B,0x00,0x4C,0x4B,0x6A,0x00,0x5A,0x00,
	0x00,0x1A,0x21,0x67,0x2A,0x22,0x41,0x00,0x3A,0xF9,0x4A,0x49,0x67,0x00,0xF3,0xEB,
	0x00,0x16,0x26,0x64,0x25,0x1E,0x3E,0x00,0x3D,0x00,0x45,0x46,0x64,0x8A,0xC7,0xC9,
	0x00,0x15,0x24,0x13,0x2D,0x1D,0x43,0x00,0x3C,0xB9,0x4D,0x44,0x13,0x00,0xC6,0xC8,
};
const UINT8 Keyboard_Tables_TrekkerX[] =
{
	//MY0   1    2    3    4    5    6    7    8    9   10   11   12   13   14   15
	0x00,0x58,0xAD,0x00,0x32,0xB4,0x51,0x00,0x31,0x00,0x55,0xB8,0x00,0x8B,0xE2,0xE3,
	0x00,0xEC,0xB0,0x82,0x34,0xB3,0x00,0x00,0x33,0x00,0x52,0xB7,0x00,0x00,0x66,0x00,
	0x8C,0x0D,0xAF,0x00,0x2C,0xB2,0x5B,0x00,0x35,0x00,0x54,0xB6,0x00,0x00,0x77,0xE8,
	0x00,0x0E,0xAE,0x00,0x2E,0xB1,0x61,0x8E,0x36,0x00,0x4E,0xB5,0x84,0x00,0x5D,0xF5,
	0xC1,0x1C,0x23,0x6A,0x2B,0x1B,0x42,0x00,0x3B,0x00,0x4C,0x4B,0x6A,0x00,0x5A,0x00,
	0x00,0x1A,0x21,0x67,0x2A,0x22,0x41,0x00,0x3A,0xF9,0x4A,0x49,0x67,0x00,0xF3,0xEB,
	0x00,0x16,0x26,0x64,0x25,0x1E,0x3E,0x00,0x3D,0x00,0x45,0x46,0x64,0x8A,0xC7,0xC9,
	0x00,0x15,0x24,0x13,0x2D,0x1D,0x43,0x00,0x3C,0xF0,0x4D,0x44,0x13,0x00,0xC6,0xC8,
};
const UINT8 Keyboard_JP_Tables[] =
{
	//MY0   1    2    3    4    5    6    7    8    9   10   11   12   13   14   15
	0x00,0x58,0xAD,0x00,0x32,0xB4,0x51,0x00,0x31,0x00,0x55,0xB8,0x00,0x8B,0xF7,0xCC,
	0x00,0xEC,0xB0,0x82,0x34,0xB3,0x00,0x00,0x33,0x00,0x52,0xB7,0x00,0x00,0x66,0x00,
	0x8C,0x0D,0xAF,0x00,0x2C,0xB2,0x5B,0x00,0x35,0x00,0x54,0xB6,0x00,0x00,0x77,0xE8,
	0x00,0x0E,0xAE,0x00,0x2E,0xB1,0x61,0x8E,0x36,0x00,0x4E,0xB5,0x84,0x00,0x5D,0xF5,
	0xC1,0x1C,0x23,0x6A,0x2B,0x1B,0x42,0x00,0x3B,0x00,0x4C,0x4B,0x6A,0x00,0x5A,0x00,
	0x00,0x1A,0x21,0x67,0x2A,0x22,0x41,0x00,0x3A,0xF9,0x4A,0x49,0x67,0x00,0xF3,0xEB,
	0x00,0x16,0x26,0x64,0x25,0x1E,0x3E,0x00,0x3D,0x00,0x45,0x46,0x64,0x8A,0xC7,0xCB,
	0x00,0x15,0x24,0x13,0x2D,0x1D,0x43,0x00,0x3C,0xB9,0x4D,0x44,0x13,0x00,0xC6,0xCA,
};

const UINT8 Keyboard_US2_Tables[] =
{
	//MY0   1    2    3    4    5    6    7    8    9   10   11   12   13   14   15
	0x00,0x58,0xAD,0x00,0x32,0xB4,0x51,0x00,0x31,0x00,0x55,0xB8,0x00,0x8B,0xF7,0xCC,
	0x00,0xEC,0xB0,0x82,0x34,0xB3,0x00,0x00,0x33,0x00,0x52,0xB7,0x00,0x00,0x66,0x00,
	0x8C,0x0D,0xAF,0x00,0x2C,0xB2,0x5B,0x00,0x35,0x00,0x54,0xB6,0x00,0x00,0x77,0xE8,
	0x00,0x0E,0xAE,0x00,0x2E,0xB1,0x61,0x8E,0x36,0x00,0x4E,0xB5,0x84,0x00,0x5D,0xF5,
	0xC1,0x1C,0x23,0x6A,0x2B,0x1B,0x42,0x00,0x3B,0x00,0x4C,0x4B,0x6A,0x00,0x5A,0x00,
	0x00,0x1A,0x21,0x67,0x2A,0x22,0xBF,0x00,0x3A,0xF9,0x4A,0xC0,0x67,0x00,0xF3,0xEB,
	0x00,0x16,0x26,0x64,0x25,0x1E,0x3E,0x00,0x3D,0x00,0x45,0x46,0x64,0x8A,0xC7,0xC9,
	0x00,0x15,0x24,0x13,0x2D,0x1D,0x43,0x00,0x3C,0xB9,0x4D,0x44,0x13,0x00,0xC6,0xC8,
};

const UINT8 Keyboard_BZ_Tables[] =
{
	//MY0   1    2    3    4    5    6    7    8    9   10   11   12   13   14   15
	0x00,0x58,0xAD,0x00,0x32,0xB4,0x51,0x00,0x31,0x00,0x55,0xB8,0x00,0x8B,0xF7,0xCC,
	0x00,0xEC,0xB0,0x82,0x34,0xB3,0x00,0x00,0x33,0x00,0x52,0xB7,0x00,0x00,0x66,0x00,
	0x8C,0x0D,0xAF,0x00,0x2C,0xB2,0x5B,0x00,0x35,0x00,0x54,0xB6,0x00,0x00,0x77,0xE8,
	0x00,0x0E,0xAE,0x00,0x2E,0xB1,0x61,0x8E,0x36,0x00,0x4E,0xB5,0x84,0x00,0x5D,0xF5,
	0xC1,0x1C,0x23,0x6A,0x2B,0x1B,0x42,0x00,0x3B,0x00,0x4C,0xC3,0x6A,0x00,0x5A,0x00,
	0x00,0x1A,0x21,0x67,0x2A,0x22,0x41,0x00,0x3A,0xF9,0x51,0x49,0x67,0x00,0xF3,0xEB,
	0x00,0x16,0x26,0x64,0x25,0x1E,0xBE,0x00,0xBD,0x00,0x45,0x46,0x64,0x8A,0xC7,0xC9,
	0x00,0x15,0x24,0x13,0x2D,0x1D,0x43,0x00,0x3C,0xB9,0x4D,0x44,0x13,0x00,0xC6,0xC8,
};
const UINT8 Keyboard_BZ_Tables_TrekkerX[] =
{
	//MY0   1    2    3    4    5    6    7    8    9   10   11   12   13   14   15
	0x00,0x58,0xAD,0x00,0x32,0xB4,0x51,0x00,0x31,0x00,0x55,0xB8,0x00,0x8B,0xE2,0xE3,
	0x00,0xEC,0xB0,0x82,0x34,0xB3,0x00,0x00,0x33,0x00,0x52,0xB7,0x00,0x00,0x66,0x00,
	0x8C,0x0D,0xAF,0x00,0x2C,0xB2,0x5B,0x00,0x35,0x00,0x54,0xB6,0x00,0x00,0x77,0xE8,
	0x00,0x0E,0xAE,0x00,0x2E,0xB1,0x61,0x8E,0x36,0x00,0x4E,0xB5,0x84,0x00,0x5D,0xF5,
	0xC1,0x1C,0x23,0x6A,0x2B,0x1B,0x42,0x00,0x3B,0x00,0x4C,0xC3,0x6A,0x00,0x5A,0x00,
	0x00,0x1A,0x21,0x67,0x2A,0x22,0x41,0x00,0x3A,0xF9,0x51,0x49,0x67,0x00,0xF3,0xEB,
	0x00,0x16,0x26,0x64,0x25,0x1E,0xBE,0x00,0xBD,0x00,0x45,0x46,0x64,0x8A,0xC7,0xC9,
	0x00,0x15,0x24,0x13,0x2D,0x1D,0x43,0x00,0x3C,0xF0,0x4D,0x44,0x13,0x00,0xC6,0xC8,
};
const UINT8 Keyboard_US4_Tables[] =
{
	//MY0   1    2    3    4    5    6    7    8    9   10   11   12   13   14   15
	0x00,0x58,0xAD,0x00,0x32,0xB4,0x51,0x00,0x31,0x00,0x55,0xB8,0x00,0x8B,0xF7,0xCC,
	0x00,0xEC,0xB0,0x82,0x34,0xB3,0x00,0x00,0x33,0x00,0x52,0xB7,0x00,0x00,0x66,0x00,
	0x8C,0x0D,0xAF,0x00,0x2C,0xB2,0x5B,0x00,0x35,0x00,0x54,0xB6,0x00,0x00,0x77,0xE8,
	0x00,0x0E,0xAE,0x00,0x2E,0xB1,0x61,0x8E,0x36,0x00,0x4E,0xB5,0x84,0x00,0x5D,0xF5,
	0xC1,0x1C,0x23,0x6A,0x2B,0x1B,0x42,0x00,0x3B,0x00,0x4C,0x4B,0x6A,0x00,0x5A,0x00,
	0x00,0x1A,0x21,0x67,0x2A,0x22,0xBF,0x00,0x3A,0xF9,0x4A,0xC0,0x67,0x00,0xF3,0xEB,
	0x00,0x16,0x26,0x64,0x25,0x1E,0x3E,0x00,0x3D,0x00,0x45,0x46,0x64,0x8A,0xC7,0xC9,
	0x00,0x15,0x24,0x13,0x2D,0x1D,0x43,0x00,0x3C,0xB9,0x4D,0x44,0x13,0x00,0xC6,0xC8,

};
const UINT8 Keyboard_US4_Tables_TrekkerX[] =
{
	//MY0   1    2    3    4    5    6    7    8    9   10   11   12   13   14   15
	0x00,0x58,0xAD,0x00,0x32,0xB4,0x51,0x00,0x31,0x00,0x55,0xB8,0x00,0x8B,0xE2,0xE3,
	0x00,0xEC,0xB0,0x82,0x34,0xB3,0x00,0x00,0x33,0x00,0x52,0xB7,0x00,0x00,0x66,0x00,
	0x8C,0x0D,0xAF,0x00,0x2C,0xB2,0x5B,0x00,0x35,0x00,0x54,0xB6,0x00,0x00,0x77,0xE8,
	0x00,0x0E,0xAE,0x00,0x2E,0xB1,0x61,0x8E,0x36,0x00,0x4E,0xB5,0x84,0x00,0x5D,0xF5,
	0xC1,0x1C,0x23,0x6A,0x2B,0x1B,0x42,0x00,0x3B,0x00,0x4C,0x4B,0x6A,0x00,0x5A,0x00,
	0x00,0x1A,0x21,0x67,0x2A,0x22,0xBF,0x00,0x3A,0xF9,0x4A,0xC0,0x67,0x00,0xF3,0xEB,
	0x00,0x16,0x26,0x64,0x25,0x1E,0x3E,0x00,0x3D,0x00,0x45,0x46,0x64,0x8A,0xC7,0xC9,
	0x00,0x15,0x24,0x13,0x2D,0x1D,0x43,0x00,0x3C,0xF0,0x4D,0x44,0x13,0x00,0xC6,0xC8,

};
const UINT8 Keyboard_US5_Tables[] =
{
	//MY0   1    2    3    4    5    6    7    8    9   10   11   12   13   14   15
	0x00,0x58,0xAD,0x00,0x32,0xB4,0x51,0x00,0x31,0x00,0x55,0xB8,0x00,0x8B,0xF7,0xCC,
	0x00,0xEC,0xB0,0x82,0x34,0xB3,0x00,0x00,0x33,0x00,0x52,0xB7,0x00,0x00,0x66,0x00,
	0x8C,0x0D,0xAF,0x00,0x2C,0xB2,0x5B,0x00,0x35,0x00,0x54,0xB6,0x00,0x00,0x77,0xE8,
	0x00,0x0E,0xAE,0x00,0x2E,0xB1,0x61,0x8E,0x36,0x00,0x4E,0xB5,0x84,0x00,0x5D,0xF5,
	0xC1,0x1C,0x23,0x6A,0x2B,0x1B,0x42,0x00,0x3B,0x00,0x4C,0xC2,0x6A,0x00,0x5A,0x00,
	0x00,0x1A,0x21,0x67,0x2A,0x22,0x41,0x00,0x3A,0xF9,0x4A,0x49,0x67,0x00,0xF3,0xEB,
	0x00,0x16,0x26,0x64,0x25,0x1E,0x3E,0x00,0x3D,0x00,0x45,0x46,0x64,0x8A,0xC7,0xC9,
	0x00,0x15,0x24,0x13,0x2D,0x1D,0x43,0x00,0x3C,0xB9,0x4D,0x44,0x13,0x00,0xC6,0xC8,

};
const UINT8 Keyboard_US5_Tables_TrekkerX[] =
{
	//MY0   1    2    3    4    5    6    7    8    9   10   11   12   13   14   15
	0x00,0x58,0xAD,0x00,0x32,0xB4,0x51,0x00,0x31,0x00,0x55,0xB8,0x00,0x8B,0xE2,0xE3,
	0x00,0xEC,0xB0,0x82,0x34,0xB3,0x00,0x00,0x33,0x00,0x52,0xB7,0x00,0x00,0x66,0x00,
	0x8C,0x0D,0xAF,0x00,0x2C,0xB2,0x5B,0x00,0x35,0x00,0x54,0xB6,0x00,0x00,0x77,0xE8,
	0x00,0x0E,0xAE,0x00,0x2E,0xB1,0x61,0x8E,0x36,0x00,0x4E,0xB5,0x84,0x00,0x5D,0xF5,
	0xC1,0x1C,0x23,0x6A,0x2B,0x1B,0x42,0x00,0x3B,0x00,0x4C,0xC2,0x6A,0x00,0x5A,0x00,
	0x00,0x1A,0x21,0x67,0x2A,0x22,0x41,0x00,0x3A,0xF9,0x4A,0x49,0x67,0x00,0xF3,0xEB,
	0x00,0x16,0x26,0x64,0x25,0x1E,0x3E,0x00,0x3D,0x00,0x45,0x46,0x64,0x8A,0xC7,0xC9,
	0x00,0x15,0x24,0x13,0x2D,0x1D,0x43,0x00,0x3C,0xF0,0x4D,0x44,0x13,0x00,0xC6,0xC8,

};
const UINT8 Keyboard_US6_Tables[] =
{
	//MY0   1    2    3    4    5    6    7    8    9   10   11   12   13   14   15
	0x00,0x58,0xAD,0x00,0x32,0xB4,0x51,0x00,0x31,0x00,0x55,0xB8,0x00,0xC5,0xF7,0xCC,
	0x00,0xEC,0xB0,0x82,0x34,0xB3,0x00,0x00,0x33,0x00,0x52,0xB7,0x00,0x00,0x66,0x00,
	0x8C,0x0D,0xAF,0x00,0x2C,0xB2,0x5B,0x00,0x35,0x00,0x54,0xB6,0x00,0x00,0x77,0xE8,
	0x00,0x0E,0xAE,0x00,0x2E,0xB1,0x61,0x8E,0x36,0x00,0x4E,0xB5,0x84,0x00,0x5D,0xF5,
	0xC1,0x1C,0x23,0x6A,0x2B,0x1B,0x42,0x00,0x3B,0x00,0x4C,0x4B,0x6A,0x00,0x5A,0x00,
	0x00,0x1A,0x21,0x67,0x2A,0x22,0x41,0x00,0x3A,0xF9,0x4A,0x49,0x67,0x00,0xF3,0xEB,
	0x00,0x16,0x26,0x64,0x25,0x1E,0x3E,0x00,0x3D,0x00,0x45,0x46,0x64,0xC4,0xC7,0xC9,
	0x00,0x15,0x24,0x13,0x2D,0x1D,0x43,0x00,0x3C,0xB9,0x4D,0x44,0x13,0x00,0xC6,0xC8,

};
const UINT8 Keyboard_US6_Tables_TrekkerX[] =
{
	//MY0   1    2    3    4    5    6    7    8    9   10   11   12   13   14   15
	0x00,0x58,0xAD,0x00,0x32,0xB4,0x51,0x00,0x31,0x00,0x55,0xB8,0x00,0xC5,0xE2,0xE3,
	0x00,0xEC,0xB0,0x82,0x34,0xB3,0x00,0x00,0x33,0x00,0x52,0xB7,0x00,0x00,0x66,0x00,
	0x8C,0x0D,0xAF,0x00,0x2C,0xB2,0x5B,0x00,0x35,0x00,0x54,0xB6,0x00,0x00,0x77,0xE8,
	0x00,0x0E,0xAE,0x00,0x2E,0xB1,0x61,0x8E,0x36,0x00,0x4E,0xB5,0x84,0x00,0x5D,0xF5,
	0xC1,0x1C,0x23,0x6A,0x2B,0x1B,0x42,0x00,0x3B,0x00,0x4C,0x4B,0x6A,0x00,0x5A,0x00,
	0x00,0x1A,0x21,0x67,0x2A,0x22,0x41,0x00,0x3A,0xF9,0x4A,0x49,0x67,0x00,0xF3,0xEB,
	0x00,0x16,0x26,0x64,0x25,0x1E,0x3E,0x00,0x3D,0x00,0x45,0x46,0x64,0xC4,0xC7,0xC9,
	0x00,0x15,0x24,0x13,0x2D,0x1D,0x43,0x00,0x3C,0xF0,0x4D,0x44,0x13,0x00,0xC6,0xC8,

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
	0xED,0x6C,/*q*/0x15,
	0x7C,0x75,/*w*/0x1D,
	0x7B,0x7D,/*e*/0x24,
	0x74,0x79,/*r*/0x2D,
	0x71,0x7A,/*a*/0x1C,
	0x73,0x72,/*s*/0x1B,
	0x6B,0x69,/*d*/0x23,
	0x70,0x81,/*f*/0x2B,
};

const UINT8 Ext_Keyboard_BZ_Tables[] =
{
	//16   17   18          // 19X8 Scan Table
	0xED,0x6C,/*q*/0x15,
	0x7C,0x75,/*w*/0x1D,
	0x7B,0x7D,/*e*/0x24,
	0x74,0xF6,/*r*/0x2D,
	0x71,0x7A,/*a*/0x1C,
	0x73,0x72,/*s*/0x1B,
	0x6B,0x69,/*d*/0x23,
	0x70,0x81,/*f*/0x2B,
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

/*
 * The Left Window Key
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

/*
 * The Left Ctrl Key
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

/*
 * The Left Alt Key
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

/*
 * The Right Ctrl Key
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

/*
 * The Right Alt Key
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

// F11 + power button --> System Recovery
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
#define DisableMEkey_LArrow		0xC8	// Left arrow
#define DisableMEkey_RArrow		0xC9	// Right arrow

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
//#define BSODHotkey_RCtrl    0x8D        // RIGHT CTRL
//#define BSODHotkey_RShift   0x89        // RIGHT SHIFT
#define BSODHotkey_RCtrl    0x8C        // Left CTRL
#define BSODHotkey_RShift   0xF9        // Left SHIFT
#define BSODHotkey_LWin     0x82        // Left Window
#define BSODHotkey_Esc      0xEC        // ESC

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

//----------------------------------------------------------------------------
//
//----------------------------------------------------------------------------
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


//----------------------------------------------------------------------------
// The function of hotkey Fn + F1 (Monitor/Display Toggle)
//----------------------------------------------------------------------------
void Monitor_Toggle(UINT8 event)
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

//----------------------------------------------------------------------------
// The function of hotkey Fn + F5 (Keyboard backlit)
//----------------------------------------------------------------------------
void Keyboard_Backlit(UINT8 event)
{
	if ((IS_MASK_SET(u8FACTORY_LED_TEST1, factory_led_mode)) ||(u8HOST_CS_FLAG))
	{
		return;
	}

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
#if 0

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

#else //(HP_KB_BL_HOTKEY_25C1)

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

			/* Change Backlit status!! */
			if (u8KBLed_Status_Last < KBBL_HALF)
			{
				u8KBLed_Status_Last++;
			}
			else
			{
				u8KBLed_Status_Last = KBBL_OFF;
			}

			/* Only for OGH get KB Brightness status */
			if (u8SKU_ID == FourZone_RGB)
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

#endif // (HP_KB_BL_HOTKEY_25C1)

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
}

//----------------------------------------------------------------------------
// The function of hotkey Fn + F3 (Brightness Down)
//----------------------------------------------------------------------------
void Brightness_Down(UINT8 event)
{
	if (event != BREAK_EVENT)
	{
		u8KBC_HOTKEY = 3;
		ECQEvent(Q_BRIGHTNESS_DOWN, SCIMODE_NORMAL);
	}

	e0_prefix_code(0x5D, event);		/* E0 2B */
}
//----------------------------------------------------------------------------
// The function of hotkey Fn + F4 (Brightness Up)
//----------------------------------------------------------------------------
void Brightness_Up(UINT8 event)
{
	if (event != BREAK_EVENT)
	{
		u8KBC_HOTKEY = 4;
		ECQEvent(Q_BRIGHTNESS_UP, SCIMODE_NORMAL);
	}

	e0_prefix_code(0x5D, event);		/* E0 2B */
}


//----------------------------------------------------------------------------
// The function of hotkey Fn + F6 (Speaker mute)
//----------------------------------------------------------------------------
void Speaker_Mute(UINT8 event)
{
	if (event != REPEAT_EVENT)
	{
		u8KBC_HOTKEY = 6;
		e0_prefix_code(0x23, event);		/* Mute Scan code */
	}
}

//----------------------------------------------------------------------------
// The function of hotkey Fn + F7 (Speaker volume down)
//----------------------------------------------------------------------------
void Volume_Down(UINT8 event)
{
	u8KBC_HOTKEY = 7;
	e0_prefix_code(0x21,event);                 // VolDn Scan code
}

//----------------------------------------------------------------------------
// The function of hotkey Fn + F8 (Speaker volume up)
//----------------------------------------------------------------------------
void Volume_Up(UINT8 event)
{
	u8KBC_HOTKEY = 8;
	e0_prefix_code(0x32,event);                 // VolUp Scan code                 // VolDn Scan code
}
//----------------------------------------------------------------------------
// The function of hotkey Fn + F (Previous track)
//----------------------------------------------------------------------------
void Previous_Key(UINT8 event)
{
	u8KBC_HOTKEY = 9;
	e0_prefix_code(0x15,event);                 // Previous Track
}
//----------------------------------------------------------------------------
// The function of hotkey Fn + F10 (Play/Pause)
//----------------------------------------------------------------------------
void Play_Pause(UINT8 event)
{
	if (event!=REPEAT_EVENT)
	{
		u8KBC_HOTKEY = 10;
		e0_prefix_code(0x34,event);             // Play/Pause
	}
}
//----------------------------------------------------------------------------
// The function of hotkey Fn + F10 (Next track)
//----------------------------------------------------------------------------
void Next_Key(UINT8 event)
{
	u8KBC_HOTKEY = 11;
	e0_prefix_code(0x4D,event);                 // Next Track
}

//----------------------------------------------------------------------------
// The function of hotkey Fn + F10 (Mic Mute)
//----------------------------------------------------------------------------
void Mic_Mute(UINT8 event)
{
	if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
	{
		return;
	}

	// Make code = 0xE002
	// Break code = 0xE00258

	if (event != REPEAT_EVENT)
	{
		u8WMI_HOTKEY = WMI_MIC_MUTE_event;
		e0_prefix_code(0x16, event);            // E0 02
	}

	if (event == BREAK_EVENT)
	{
		simple_code(0x07, event);               // F12, 0x58
		ECQEvent(Q_BEZEL, SCIMODE_NORMAL);      // Q60
	}
}
//----------------------------------------------------------------------------
// The function of hotkey Fn + F10 (Screen shot)
//----------------------------------------------------------------------------
void PrtScCut(UINT8 event)
{
	//WIN+SHIFT+S
	if (event == MAKE_EVENT)
	{
		u8KBC_HOTKEY = 14;
		//e0_prefix_code(0x1F, event);//'WIN'
		//e0_prefix_code(0x12, event);//'SHIFT'
		//simple_code(0x1B, event);	//'S'
		// WIN Make
		Buffer_Key(0xE0);
		Buffer_Key(0x1F);
		// SHIFT Make
		Buffer_Key(0x59);
		// S Make/Break
		Buffer_Key(0x1B);
		Buffer_Key(0xF0);
		Buffer_Key(0x1B);
		// SHIFT Break
		Buffer_Key(0xF0);
		Buffer_Key(0x59);
		// WIN Break
		Buffer_Key(0xE0);
		Buffer_Key(0xF0);
		Buffer_Key(0x1F);
	}
}

//----------------------------------------------------------------------------
// The function of hotkey Fn + F2 (Emoji)
//----------------------------------------------------------------------------
void EmojiKey(UINT8 event)
{
	//WIN+CTRL+ALT+SHIFT+SPACE form 23C2
	u8KBC_HOTKEY = 15;

	if (event == MAKE_EVENT)
	{
		e0_prefix_code(0x1F, MAKE_EVENT);  	// WIN key
		simple_code(0x14, MAKE_EVENT);		// CTRL key
		simple_code(0x11, MAKE_EVENT);		// ALT key
		simple_code(0x59, MAKE_EVENT);		// SHIFT key
		simple_code(0x29, MAKE_EVENT);		// SPACE key
		simple_code(0x29, BREAK_EVENT);		// SPACE key
		simple_code(0x59, BREAK_EVENT);		// SHIFT key
		simple_code(0x11, BREAK_EVENT);		// ALT key
		simple_code(0x14, BREAK_EVENT);		// CTRL key
		e0_prefix_code(0x1F, BREAK_EVENT);  	// WIN key
	}
}
//----------------------------------------------------------------------------
// The function of hotkey Fn + F12 (Settings)
//----------------------------------------------------------------------------
void SettingsKey(UINT8 event)
{
	u8KBC_HOTKEY = 18;

	if (event == MAKE_EVENT)
	{
		e0_prefix_code(0x1F, MAKE_EVENT);  	// WIN key
		simple_code(0x43, MAKE_EVENT);		// I key
		simple_code(0x43, BREAK_EVENT);		// I key
		e0_prefix_code(0x1F, BREAK_EVENT);  // WIN key
	}
}
//----------------------------------------------------------------------------
// The function of hotkey HP Hub hotkey
//----------------------------------------------------------------------------
void HP_Hub_Hotkey(UINT8 event)//HP Hub Hotkey
{
	if (u8Hotkey_Delay_Time == 0)
	{
		if (event == MAKE_EVENT)
		{
			u8KBC_HOTKEY = 16;
			u8WMI_HOTKEY = WMI_HP_HUB_ShortPress;   //@520800-1
			//ECQEvent(Q_BEZEL, SCIMODE_NORMAL);	 //@520800-1
			u8Hotkey_Delay_Time = 10; //@520800-1
		}
		else if (event == REPEAT_EVENT)
		{
			if (u8WMI_HOTKEY != WMI_HP_HUB_LongPress)
			{
				u8KBC_HOTKEY = 17;
				u8WMI_HOTKEY = WMI_HP_HUB_LongPress;	  //@520800-1
				ECQEvent(Q_HP_HUB, SCIMODE_NORMAL);  //@520800-1
			}
		}
	}

	if (event == BREAK_EVENT)
	{
		if (u8Hotkey_Delay_Time != 0)
		{
			ECQEvent(Q_HP_HUB, SCIMODE_NORMAL);  //@520800-1
		}

		u8Hotkey_Delay_Time = 0;
	}
}




//----------------------------------------------------------------------------
// The function of hotkey Fn + F1 (Display switch request)
//----------------------------------------------------------------------------
void HotKey_Fn_F1(UINT8 event)
{
	Monitor_Toggle(event);
}

//----------------------------------------------------------------------------
// The function of hotkey Fn + F2 (Emoji key)
//----------------------------------------------------------------------------
void HotKey_Fn_F2(UINT8 event)
{
	/* Emoji key */
	if (IS_MASK_SET(u8BAT1_MISC3, scu_mode))
	{
		return;
	}
	else
	{
#ifdef SUP_TREKKER_CHECK_X_7

		if (Read_Trekker_X())
		{
			PrtScCut(event);
		}
		else
#endif
		{
			EmojiKey(event);
		}
	}
}

//----------------------------------------------------------------------------
// The function of hotkey Fn + F3 (Brightness Down)
//----------------------------------------------------------------------------
void HotKey_Fn_F3(UINT8 event)
{
	Brightness_Down(event);
}

//----------------------------------------------------------------------------
// The function of hotkey Fn + F4 (Brightness Up)
//----------------------------------------------------------------------------
void HotKey_Fn_F4(UINT8 event)
{
	Brightness_Up(event);
}

//----------------------------------------------------------------------------
// The function of hotkey Fn + F5 (Keyboard Backlight)
//----------------------------------------------------------------------------
void HotKey_Fn_F5(UINT8 event)
{
#ifdef SUP_TREKKER_CHECK_X_7

	if (Read_Trekker_X())
	{
		Play_Pause(event);
	}
	else
#endif
	{
		Keyboard_Backlit(event);
	}
}

//----------------------------------------------------------------------------
// The function of hotkey Fn + F6 (Volume Mute)
//----------------------------------------------------------------------------
void HotKey_Fn_F6(UINT8 event)
{
	Speaker_Mute(event);
}

//----------------------------------------------------------------------------
// The function of hotkey Fn + F7 (Volume Down)
//----------------------------------------------------------------------------
void HotKey_Fn_F7(UINT8 event)
{
	Volume_Down(event);
}

//----------------------------------------------------------------------------
// The function of hotkey Fn + F8 (Volumn Up)
//----------------------------------------------------------------------------
void HotKey_Fn_F8(UINT8 event)
{
	Volume_Up(event);
}
//----------------------------------------------------------------------------
// The function of hotkey Fn + F9 (Mic Mute)
//----------------------------------------------------------------------------
void HotKey_Fn_F9(UINT8 event)
{
	/* Mic Mute */
	Mic_Mute(event);
}

//----------------------------------------------------------------------------
// The function of hotkey Fn + F10 (Play/Pause)
//----------------------------------------------------------------------------
void HotKey_Fn_F10(UINT8 event)
{
#ifdef SUP_TREKKER_CHECK_X_7

	if (Read_Trekker_X())
	{
		Keyboard_Backlit(event);
	}
	else
#endif
	{
		Play_Pause(event);
	}
}

//----------------------------------------------------------------------------
// The function of hotkey Fn + F11 (HP Hub key)
//----------------------------------------------------------------------------
void HotKey_Fn_F11(UINT8 event)
{
	/* HP Hub key */
	HP_Hub_Hotkey(event);
}

//----------------------------------------------------------------------------
// The function of hotkey Fn + F12 (Screen shot)
//----------------------------------------------------------------------------
void HotKey_Fn_F12(UINT8 event)
{
	/* Screen shot */
	if (IS_MASK_SET(u8BAT1_MISC3, scu_mode))
	{
		return;
	}
	else
	{
#ifdef SUP_TREKKER_CHECK_X_7

		if (Read_Trekker_X())
		{
			SettingsKey(event);
		}
		else
#endif
		{
			PrtScCut(event);
		}
	}
}

//----------------------------------------------------------------------------
// The function of hotkey Fn + ESC
//----------------------------------------------------------------------------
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

//----------------------------------------------------------------------------
// The function of hotkey Fn + up arrow
//----------------------------------------------------------------------------
void HotKey_Fn_UP(UINT8 event)
{
}

//----------------------------------------------------------------------------
// The function of hotkey Fn + down arrow
//----------------------------------------------------------------------------
void HotKey_Fn_DOWN(UINT8 event)
{
}

//----------------------------------------------------------------------------
// The function of hotkey Fn + left arrow
//----------------------------------------------------------------------------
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
		e0_prefix_code(0x6B, event);                // E0 6B
	}
}

//----------------------------------------------------------------------------
// The function of hotkey Fn + right arrow
//----------------------------------------------------------------------------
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
		e0_prefix_code(0x74, event);                // E0 74
	}
}

void HotKey_Dummy(UINT8 event)
{
}

void HotKey_Fn_B(UINT8 event)
{
}

void HotKey_Fn_Space(UINT8 event)
{
}

void HotKey_Fn_PrtSc(UINT8 event)
{
	if (IS_MASK_SET(u8SYS_MISC4,ace_14))  // if panel size is 14"
	{
		e0_prefix_code(0x7C, event);     // PrtSc scan code
	}
	else
	{
		e0_prefix_code(0x70, event);    // Insert scan code
	}
}

void HotKey_Fn_Insert(UINT8 event)
{
}

void HotKey_Fn_Key45(UINT8 event)
{
	if ((event == MAKE_EVENT) || (event == REPEAT_EVENT))
	{
		if (check_keyscan_buffer_enough())
			// RALT Break
		{
			Buffer_Key(0xE0);    // Right Alt break
			Buffer_Key(0xF0);
			Buffer_Key(0x11);
			// Key45 Make/Break				// Europe 2
			Buffer_Key(0x61);
			Buffer_Key(0xF0);
			Buffer_Key(0x61);
			// RALT Make - workaround		// Right Alt make
			Buffer_Key(0xE0);
			Buffer_Key(0x11);
		}
	}
}

void HotKey_Key53(UINT8 event)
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

void HotKey_Key54(UINT8 event)
{
	if (IS_MASK_CLEAR(u8FACTORY_MODE, FnKeyScanCode))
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

void HotKey_LATL(UINT8 event)
{
	if (event == MAKE_EVENT)
	{
		Buffer_Key(0xF1);
	}
}

void HotKey_RATL(UINT8 event)
{
	if (event == MAKE_EVENT)
	{
		Buffer_Key(0xF2);
	}
}

void HotKey_Fn_L(UINT8 event)
{
}

//----------------------------------------------------------------------------
// The function of hotkey Copilot
//----------------------------------------------------------------------------
void HotKey_Copilot(UINT8 event)
{
	u8KBC_HOTKEY = 17;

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

//----------------------------------------------------------------------------
// The function of OMEN Key
//----------------------------------------------------------------------------
void HotKey_Fn_OMEN(UINT8 event)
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

//----------------------------------------------------------------------------
// The function of Shift Key (Fn lock)
//----------------------------------------------------------------------------
void HotKey_Fn_LSHIFT(UINT8 event)
{
	if (u8BIOS_CMD == 0x5E
			|| IS_MASK_CLEAR(u8SYS_MISC1, fn_switch_auto))
	{
		return;
	}

	if (event==MAKE_EVENT)
	{
		u8WMI_HOTKEY = WMI_ACTION_MODE;

		if (IS_MASK_SET(u8SYS_MISC1, action_key_en))
		{
			CLEAR_MASK(u8SYS_MISC1, action_key_en);
		}
		else
		{
			SET_MASK(u8SYS_MISC1, action_key_en);
		}

		FnLock_LED_Control();
		ECQEvent(Q_FN_SHIFT, SCIMODE_NORMAL);
	}
}
//----------------------------------------------------------------------------
// The function of Calculator
//----------------------------------------------------------------------------
void Calculator(UINT8 event)
{
	if (event != REPEAT_EVENT)
	{
		e0_prefix_code(0x2B, event);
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
	HotKey_Fn_B,		// Fn + B 			[E1]
	HotKey_Fn_Space,    // Fn + spcae       [E2]
	HotKey_Fn_PrtSc,    // Fn + PrtSc       [E3]
	HotKey_Fn_Insert,	// Fn + Insert		[E4]
	HotKey_Fn_OMEN,	    // OGH Key          [E5] (Inform OMEN command)
	Calculator, 		// Calculator		[E6] (Calculator)
	HotKey_Fn_Key45,	// Key45			[E7]
	HotKey_Fn_LSHIFT,     // Fn + Shift     [E8h]
	HotKey_Copilot,       // Copilot        [E9h]
	HotKey_Fn_L,       	  // Fn + L         [EAh]
	HotKey_Key53,	  	  // ALT Key53		[EBh]
	HotKey_Key54,	  	  // ALT Key54		[ECh]
	HotKey_LATL,	  	  // Fn + LALT 		[EDh]
	HotKey_RATL,	  	  // Fn + RALT		[EEh]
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

const UINT8 ss2_B9[] =  // Shift
{
	0x89,   // Normal (Shift)
#if(PROJECT_PLATFORM==Agusta_PTL_UMA)
	0xC3,   // Fn (PRT SCR)
#else
	0x89,   // Fn (Shift)
#endif
};

const UINT8 ss2_BA[] =
{
	0x00,
};

const UINT8 ss2_BB[] =
{
	0x00,
};

const UINT8 ss2_BC[] =
{
	0x00,
};

// for aviod call wrong index.
const UINT8 ss2_BD[] =
{
	0x3D,
	0xE7,   // Key 45
};

const UINT8 ss2_BE[] =
{
	0x3E,
	0xC6,   // LShift + key 45
};

/* , and Alt + , */
const UINT8 ss2_BF[] =
{
	0x41,
	0xEB,   /* ALT + key 53 */
};

const UINT8 ss2_C0[] =
{
	0x49,
	0xEC,   /* ALT + key 54 */
};

/* Copilot & Fn+Copilot -> App */
const UINT8 ss2_C1[] =
{
	0xE9,	/* Copilot	*/
	0xE9,	/* Copilot	*/
	//0x84,	/* App		*/
};

/* US5 L & Fn L (Europe 2 "<>")*/
const UINT8 ss2_C2[] =
{
	0x4B,	// "L"
	0x61,	// "<>"
};

/* US7 L & Fn L ()*/
const UINT8 ss2_C3[] =
{
	0x4B,	// "L"
	0x4A,	// Br ":;(/?)"
};

/* US6 LALT Lang 2 "Hanguel/English" */
const UINT8 ss2_C4[] =
{
	0x8A,
	0xED,	// (Fn)
};

/* US6 RALT Lang 1 "Hanja" */
const UINT8 ss2_C5[] =
{
	0x8B,
	0xEE,	// (Fn)
};

/* Up arrow & PageUp(Fn)*/
const UINT8 ss2_C6[] =
{
	0x98,	// Up arrow
	0x96,	// PageUp (Fn)
};

/* Down arrow & PageDn(Fn)*/
const UINT8 ss2_C7[] =
{
	0x99,	// Down arrow
	0x97,	// PageDn (Fn)
};

const UINT8 ss2_C8[] =
{
	0x9A,	// Left arrow
#if(PROJECT_PLATFORM==Agusta_PTL_UMA)
	0x94,	// Home (Fn)
#else
	0x9A,	// Left arrow
#endif
};

const UINT8 ss2_C9[] =
{
	0x9B,	// Right arrow
#if(PROJECT_PLATFORM==Agusta_PTL_UMA)
	0x95,	// END (Fn)
#else
	0x9B,	// Right arrow
#endif
};

const UINT8 ss2_CA[] =
{
	0x9A,	// Left arrow
	0x94,	// Home (Fn)
};

const UINT8 ss2_CB[] =
{
	0x9B,	// Right arrow
	0x95,	// END (Fn)
};

const UINT8 ss2_CC[] =
{
#if(PROJECT_PLATFORM==Agusta_PTL_UMA)
	0xC0,	// Del
	0xC2,	// Insert
#else
	0xC3,	// Print Scr
	0xC3,	// Print Scr
#endif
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
	{0x20, ss2_B9 },    /* index = 1Dh */   // 0xB9 Pause/Break
	{0x00, ss2_BA },    /* index = 1Eh */   // 0xBA
	{0x00, ss2_BB },    /* index = 1Fh */   // 0xBB
	{0x00, ss2_BC },    /* index = 20h */   // 0xBC
	{0x80, ss2_BD },    /* index = 21h */   // 0xBD
	{0x80, ss2_BE },    /* index = 22h */   // 0xBE
	{0x04, ss2_BF },    /* index = 23h */   // 0xBF (ALT + 53)
	{0x04, ss2_C0 },    /* index = 24h */   // 0xC0 (ALT + 54)
	{0x20, ss2_C1 },    /* index = 25h */   // 0xC1 (Copilot)
	{0x20, ss2_C2 },    /* index = 26h */   // 0xC2
	{0x20, ss2_C3 },    /* index = 27h */   // 0xC3
	{0x20, ss2_C4 },    /* index = 28h */   // 0xC4
	{0x20, ss2_C5 },    /* index = 29h */   // 0xC5
	{0x20, ss2_C6 },    /* index = 2Ah */   // 0xC6
	{0x20, ss2_C7 },    /* index = 2Bh */   // 0xC7
	{0x20, ss2_C8 },    /* index = 2Ch */   // 0xC8
	{0x20, ss2_C9 },    /* index = 2Dh */   // 0xC9
	{0x20, ss2_CA },    /* index = 2Eh */   // 0xCA
	{0x20, ss2_CB },    /* index = 2Fh */   // 0xCB
	{0x20, ss2_CC },    /* index = 30h */   // 0xCC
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
	//  Normal      	Fn              // Keyboard matrix index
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
#ifdef SUP_TREKKER_CHECK_X_7
	0x89, 0xC3, //  R-Shift         Print Scr       // 0xF0
#else
	0x89, 0x91, //  R-Shift         Pause           // 0xF0
#endif
	0x32, 0xE1, //  B               Fn_B            // 0xF1
	0xC3, 0xC3, //  Print Scr     Print Scr       // 0xF2
	//0xC3, 0xE3, //  Print Scr       Fn+Print Scr    // 0xF2
	0x29, 0xE2, //  space           Fn_space        // 0xF3
	0xE5, 0xE5, //	OGH Key		    OGH Key         // 0xF4
	0xE6, 0xE6, //	calc key 		calc key 		// 0xF5
	0x79, 0x6D, //  Keypad_+        BZ_Keypad_.     // 0xF6
	0xC0, 0xC2, //  Del        		Insert     		// 0xF7
	0x4B, 0xEA, //  L        		HotKey_Fn_L     // 0xF8
	0x88, 0xE8, //  LShift        	HotKey_Fn_LShift// 0xF9
};

// Reserved 0xFA ~ 0xFF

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
	0x03, DO_SPECIAL_CODE,              // BZ- Shift+key45	[C6h]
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
	24, DO_COSTOMER_FUNCTION,           // Function Fn+Shift        [E8h]
	25, DO_COSTOMER_FUNCTION,           // Function Copilot      	[E9h]
	26, DO_COSTOMER_FUNCTION,           // Function + L	      		[EAh]
	27, DO_COSTOMER_FUNCTION,           // ALT + 53		     		[EBh]
	28, DO_COSTOMER_FUNCTION,           // ALT + 54		      		[ECh]
	29, DO_COSTOMER_FUNCTION,           // Function key + LALT		[EDh]
	30, DO_COSTOMER_FUNCTION,           // Function key + RALT		[EEh]
};

// Reserved 0xE0 ~ 0xFF
//-----------------------------------------------------------------------------
// Keyboard wake up system from S3
//-----------------------------------------------------------------------------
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


//-----------------------------------------------------------------------------
// Keyboard hook function
//-----------------------------------------------------------------------------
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

#endif
}

#ifndef KB_HW_KeyScan   // Firmware scan keyboard
//-----------------------------------------------------------------------------
// Keyboard hook function
//-----------------------------------------------------------------------------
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

/* ---------------------------------------------------------------------------
 * FUNCTION: Hook_Setup_Scanner_Pntr - to define the possible scanner tables
 *
 *     0   Rc_RAM_Table
 *     1   ROM Table 1
 *     ...
 * ------------------------------------------------------------------------ */
void Hook_Setup_Scanner_Pntr(void)
{
	switch (u8KB_ID)
	{
	case 0: //Non-JP Keyboard_Table
#ifdef SUP_TREKKER_CHECK_X_7
		if (Read_Trekker_X())
		{
			Scanner_Table_Pntr = &Keyboard_Tables_TrekkerX[0];
		}
		else
#endif
		{
			Scanner_Table_Pntr = &Keyboard_Tables[0];
		}

		break;

	case 2: // JP keyboard
#ifdef SUP_TREKKER_CHECK_X_7
		if (Read_Trekker_X())
		{
			Scanner_Table_Pntr = &Keyboard_Tables_TrekkerX[0];
		}
		else
#endif
		{
			Scanner_Table_Pntr = &Keyboard_Tables[0];
		}

		break;

	case 3: // EMEA UK keyboard(US2)
		Scanner_Table_Pntr = &Keyboard_US2_Tables[0];
		break;

	case 4: // BZ keyboard(UK2)
		Scanner_Table_Pntr = &Keyboard_Tables[0];
		break;

	case 5:	// BZ keyboard (US3)
		Scanner_Table_Pntr = &Keyboard_BZ_Tables[0];
		break;

	case 6:	// US4 "<" ">"
#ifdef SUP_TREKKER_CHECK_X_7
		if (Read_Trekker_X())
		{
			Scanner_Table_Pntr = &Keyboard_US4_Tables_TrekkerX[0];
		}
		else
#endif
		{
			Scanner_Table_Pntr = &Keyboard_US4_Tables[0];
		}

		break;

	case 7: // US5 "L"
#ifdef SUP_TREKKER_CHECK_X_7
		if (Read_Trekker_X())
		{
			Scanner_Table_Pntr = &Keyboard_US5_Tables_TrekkerX[0];
		}
		else
#endif
		{
			Scanner_Table_Pntr = &Keyboard_US5_Tables[0];
		}

		break;

	case 8: // US6 "Korea keyboard"
#ifdef SUP_TREKKER_CHECK_X_7
		if (Read_Trekker_X())
		{
			Scanner_Table_Pntr = &Keyboard_US6_Tables_TrekkerX[0];
		}
		else
#endif
		{
			Scanner_Table_Pntr = &Keyboard_US6_Tables[0];
		}

		break;

	case 9:	// US7 "BZ keyboard"
#ifdef SUP_TREKKER_CHECK_X_7
		if (Read_Trekker_X())
		{
			Scanner_Table_Pntr = &Keyboard_BZ_Tables_TrekkerX[0];
		}
		else
#endif
		{
			Scanner_Table_Pntr = &Keyboard_BZ_Tables[0];
		}

		break;

	default:
#ifdef SUP_TREKKER_CHECK_X_7
		if (Read_Trekker_X())
		{
			Scanner_Table_Pntr = &Keyboard_Tables_TrekkerX[0];
		}
		else
#endif
		{
			Scanner_Table_Pntr = &Keyboard_Tables[0];
		}

		break;
	}

	if ((u8KB_ID == KB_US3_BRZL) || (u8KB_ID == KB_US7_Brazil))
	{
		Extendkey_Table_Pntr = &Ext_Keyboard_BZ_Tables[0];	// BZ keyboard (US3)
	}
	else
	{
		Extendkey_Table_Pntr = &Ext_Keyboard_Tables[0];
	}

#ifdef HP_GAMING_EXT_MCU_KEYBOARD
	SET_MASK(u8MCUKB_MISC1, MCUKB_UpdateKBType);
#endif
}


#if (GPO_EXT_MATRIX)
//-----------------------------------------------------------------------------
// The function of setting GPIO scan pin to high
//-----------------------------------------------------------------------------
void Hook_SetGPIOScanPinH(void)
{
	//if(GPO_EXT_MATRIX)
	//{
	GPOKeyPin1H;
	//}
}

//-----------------------------------------------------------------------------
// The function of setting GPIO scan pin to low
//-----------------------------------------------------------------------------
void Hook_SetGPIOScanPinL(void)
{
	//if(GPO_EXT_MATRIX)
	//{
	GPOKeyPin1L;
	//}
}

//-----------------------------------------------------------------------------
// The function of setting GPIO scan pin output
//-----------------------------------------------------------------------------
void Hook_SetGPIOScanPinCtrl(void)
{
	//if(GPO_EXT_MATRIX)
	//{
	GPOKeyPin1Ctl = 0x40;       // output
	//}
}

#endif

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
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

//-----------------------------------------------------------------------------
// for hotkey de-bounce time
//-----------------------------------------------------------------------------
void Hook_HotkeyDebounceTime(void)		// [CHECKED]
{
	if (u8Hotkey_Delay_Time != 0)
	{
		u8Hotkey_Delay_Time--;
	}
}

//-----------------------------------------------------------------------------
// Return : 0xFF --> sskey2_A2_table contains bit6
//-----------------------------------------------------------------------------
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

//-----------------------------------------------------------------------------
// Return : 0xFF --> sskey2_A2_table contains bit7
//-----------------------------------------------------------------------------
BYTE Hook_calc_index_comb_BIT7(BYTE p_table_entry, BYTE p_event)
{
	//BYTE BR_Flag = 0;

	//if(IS_MASK_SET(Control_Byte_status, US_KB_Support_BR)) // For BR specail key 7 & 8
	if ((u8KB_ID == KB_US3_BRZL) || (u8KB_ID == KB_US7_Brazil))
	{
		if (p_event == MAKE_EVENT)
		{
			uControl_Flag |= BIT(p_table_entry-0xBD+1); // RALT_7_Make OR RALT_8_Make
		}
		else if ((p_event == BREAK_EVENT))
		{
			uControl_Flag &= ~(BIT(p_table_entry-0xBD+1)); // RALT_7_Make OR RALT_8_Make
		}

		if (p_event == MAKE_EVENT)
		{
			if (IS_MASK_SET(uControl_Flag,CTRLB_RALT)
					&& IS_MASK_SET(uControl_Flag,(RALT_7_Make + RALT_8_Make)))
			{
				SET_MASK(uControl_Flag,RALT_BZ_En);
				return 0xFF;
			}
		}
		else if (p_event == REPEAT_EVENT)
		{
			if (IS_MASK_SET(uControl_Flag,RALT_BZ_En))
			{
				return 0xFF;
			}
		}
		else if (p_event == BREAK_EVENT)
		{
			if (IS_MASK_SET(uControl_Flag,RALT_BZ_En))
			{
				if (IS_MASK_CLEAR(uControl_Flag,(RALT_7_Make + RALT_8_Make)))
				{
					CLEAR_MASK(uControl_Flag,RALT_BZ_En);
				}

				return 0xFF;
			}
		}
	}
	else
	{
		if (IS_MASK_SET(uControl_Flag,RALT_BZ_En)
				&& IS_MASK_SET(uControl_Flag,RALT_7_Make+RALT_8_Make))
		{
			CLEAR_MASK(uControl_Flag,RALT_BZ_En);
			CLEAR_MASK(uControl_Flag,RALT_7_Make);
			CLEAR_MASK(uControl_Flag,RALT_8_Make);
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

//-----------------------------------------------------------------------------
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

//-----------------------------------------------------------------------------
// control effect key break
//-----------------------------------------------------------------------------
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

//-----------------------------------------------------------------------------
// control effect key break
//-----------------------------------------------------------------------------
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

//OEM_IN_KERNAL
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
