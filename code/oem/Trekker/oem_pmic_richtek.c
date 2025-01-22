/*
 * TITLE: OEM_PMIC_UPDATE.C - charger ic control routine
 *
 * Copyright (c) 2023- , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

/* Include all header file */
#include "..\include.h"
#include "oem_include.h"
#if (PMIC_FW_UPDATE_RICHTEK)

#define NO_SUPPORT_VCore_FW_UPDATE	0xFE

//=======================================
// For RT_VCORE Table
//=======================================
#if (PROJECT_PLATFORM==ENVY_ARL_DIS)

#if 1 // AG071
// check RTVcore_RevisionID first 0x01 is CJ?
#define RTVCore_CRC8_CJ_Value		0xCF
#define RTVCore_CRC8_CE_Value		0xCF
const RTVCore_update RT3634CE05_CmdTable[] =
{
	// cmd    		Date				Cmd name
	// Page 82 Registers
	{  0x00,				0x90   },
	{  0x01,				0x80   },
	{  0x02,				0xE0   },
	{  0x03,				0x00   },
	{  0x04,				0x00   },
	{  0x05,				0x00   },
	{  0x06,				0x61   },
	{  0x07,				0x10   },
	{  0x08,				0x00   },
	{  0x09,				0x07   },
	{  0x0A,				0x10   },
	{  0x10,				0xB6   },
	{  0x11,				0x22   },
	{  0x12,				0x28   },
	{  0x13,				0x28   },
	{  0x14,				0x00   },
	{  0x15,				0x24   },
	{  0x16,				0x3C   },
	{  0x17,				0xB7   },
	{  0x18,				0x00   },
	{  0x19,				0x20   },
	{  0x1A,				0x54   },
	{  0x1B,				0x31   },
	{  0x1C,				0xCC   },
	{  0x1D,				0x3B   },
	{  0x1E,				0x41   },
	{  0x1F,				0x00   },
	{  0x20,				0x16   },
	{  0x21,				0x05   },
	{  0x22,				0xD5   },
	{  0x23,				0x52   },
	{  0x24,				0x05   },
	{  0x25,				0xE0   },
	{  0x26,				0x20   },
	{  0x27,				0x20   },
	{  0x28,				0x44   },
	{  0x29,				0xF8   },
	{  0x2A,				0xC0   },
	{  0x2B,				0x43   },
	{  0x2C,				0x06   },
	{  0x2D,				0x8E   },
	{  0x2E,				0x80   },
	{  0x2F,				0x82   },
	{  0x30,				0xA1   },
	{  0x31,				0xA1   },
	{  0x32,				0xA1   },
	{  0x33,				0xA1   },
	{  0x34,				0xA1   },
	{  0x35,				0xA1   },
	{  0x36,				0x9A   },
	{  0x37,				0xCD   },
	{  0x38,				0x1B   },
	{  0x39,				0x6C   },
	{  0x3A,				0xD1   },
	{  0x3B,				0x7B   },
	{  0x3C,				0x23   },
	{  0x3D,				0xD7   },
	{  0x3E,				0x07   },
	{  0x3F,				0x00   },
	{  0x70,				0x07   },// RTVCore_P82_VERSION_PROJECT
	{  0x71,				0x10   },// RTVCore_P82_VERSION_TABLE
	{  0x72,				0x01   },
	{  0x73,				0x35   },
	{  0x74,				0x00   },
	{  0x7A,				0x03   },
	{  0x7B,				0x40   },
	{  0x7C,				0x00   },
	{  0x7D,				0x01   },
};
#else // vAG070

#define RTVCore_CRC8_CJ_Value		0x28
#define RTVCore_CRC8_CE_Value		0x28
const RTVCore_update RT3634CE05_CmdTable[] =
{
	// cmd    		Date				Cmd name
	// Page 82 Registers
	{  0x00,				0x90    },
	{  0x01,				0x80    },
	{  0x02,				0xE0    },
	{  0x03,				0x00    },
	{  0x04,				0x00    },
	{  0x05,				0x00    },
	{  0x06,				0x61    },
	{  0x07,				0x10    },
	{  0x08,				0x00    },
	{  0x09,				0x07    },
	{  0x0A,				0x10    },
	{  0x10,				0xB6    },
	{  0x11,				0x22    },
	{  0x12,				0x28    },
	{  0x13,				0x28    },
	{  0x14,				0x00    },
	{  0x15,				0x24    },
	{  0x16,				0x3C    },
	{  0x17,				0xB7    },
	{  0x18,				0x00    },
	{  0x19,				0x20    },
	{  0x1A,				0x54    },
	{  0x1B,				0x31    },
	{  0x1C,				0xCC    },
	{  0x1D,				0x7B    },
	{  0x1E,				0x41    },
	{  0x1F,				0x00    },
	{  0x20,				0x16    },
	{  0x21,				0x05    },
	{  0x22,				0xD5    },
	{  0x23,				0x52    },
	{  0x24,				0x05    },
	{  0x25,				0xE0    },
	{  0x26,				0x20    },
	{  0x27,				0x20    },
	{  0x28,				0x44    },
	{  0x29,				0xF8    },
	{  0x2A,				0xC0    },
	{  0x2B,				0x43    },
	{  0x2C,				0x06    },
	{  0x2D,				0x8E    },
	{  0x2E,				0x80    },
	{  0x2F,				0x82    },
	{  0x30,				0xA1    },
	{  0x31,				0xA1    },
	{  0x32,				0xA1    },
	{  0x33,				0xA1    },
	{  0x34,				0xA1    },
	{  0x35,				0xA1    },
	{  0x36,				0x9A    },
	{  0x37,				0xCD    },
	{  0x38,				0x1B    },
	{  0x39,				0x6C    },
	{  0x3A,				0xD1    },
	{  0x3B,				0x7B    },
	{  0x3C,				0x23    },
	{  0x3D,				0xD7    },
	{  0x3E,				0x07    },
	{  0x3F,				0x00    },
	{  0x70,				0x07    },// RTVCore_P82_VERSION_PROJECT
	{  0x71,				0x00    },// RTVCore_P82_VERSION_TABLE
	{  0x72,				0x01    },
	{  0x73,				0x35    },
	{  0x74,				0x00    },
	{  0x7A,				0x03    },
	{  0x7B,				0x40    },
	{  0x7C,				0x00    },
	{  0x7D,				0x01    },
};

#endif // Version
#elif (PROJECT_PLATFORM==ENVY_ARL_UMA) // ENVY_ARL_UMA

#if 1 // vAG061

#define RTVCore_CRC8_CJ_Value		0xA4
#define RTVCore_CRC8_CE_Value		0xA4
const RTVCore_update RT3634CE05_CmdTable[] =
{
	// cmd    		Date				Cmd name
	// Page 82 Registers
	{  0x00,				0x00    },
	{  0x01,				0xB0    },
	{  0x02,				0xE0    },
	{  0x03,				0x00    },
	{  0x04,				0x00    },
	{  0x05,				0x00    },
	{  0x06,				0x61    },
	{  0x07,				0x10    },
	{  0x08,				0x00    },
	{  0x09,				0x07    },
	{  0x0A,				0x10    },
	{  0x10,				0xB6    },
	{  0x11,				0x22    },
	{  0x12,				0x64    },
	{  0x13,				0x28    },
	{  0x14,				0x00    },
	{  0x15,				0x22    },
	{  0x16,				0x3C    },
	{  0x17,				0xB7    },
	{  0x18,				0x00    },
	{  0x19,				0x20    },
	{  0x1A,				0x54    },
	{  0x1B,				0x31    },
	{  0x1C,				0xCC    },
	{  0x1D,				0x78    },
	{  0x1E,				0x41    },
	{  0x1F,				0x00    },
	{  0x20,				0x16    },
	{  0x21,				0x05    },
	{  0x22,				0x58    },
	{  0x23,				0x52    },
	{  0x24,				0x05    },
	{  0x25,				0xE0    },
	{  0x26,				0x20    },
	{  0x27,				0x20    },
	{  0x28,				0x44    },
	{  0x29,				0xF8    },
	{  0x2A,				0xC0    },
	{  0x2B,				0x32    },
	{  0x2C,				0x06    },
	{  0x2D,				0x8E    },
	{  0x2E,				0x80    },
	{  0x2F,				0x82    },
	{  0x30,				0xA1    },
	{  0x31,				0xA1    },
	{  0x32,				0xA1    },
	{  0x33,				0xA1    },
	{  0x34,				0xA1    },
	{  0x35,				0xA1    },
	{  0x36,				0x9A    },
	{  0x37,				0xCD    },
	{  0x38,				0x1B    },
	{  0x39,				0x6C    },
	{  0x3A,				0xD1    },
	{  0x3B,				0x9B    },
	{  0x3C,				0x1B    },
	{  0x3D,				0xD7    },
	{  0x3E,				0x07    },
	{  0x3F,				0x00    },
	{  0x70,				0x06    },// RTVCore_P82_VERSION_PROJECT
	{  0x71,				0x10    },// RTVCore_P82_VERSION_TABLE
	{  0x72,				0x01    },
	{  0x73,				0x35    },
	{  0x74,				0x00    },
	{  0x7A,				0x03    },
	{  0x7B,				0x40    },
	{  0x7C,				0x00    },
	{  0x7D,				0x01    },
};
#else // vAG060

#define RTVCore_CRC8_CJ_Value		0x7B
#define RTVCore_CRC8_CE_Value		0x7B
const RTVCore_update RT3634CE05_CmdTable[] =
{
	{  0x00,				0x80    },
	{  0x01,				0x80    },
	{  0x02,				0x80    },
	{  0x03,				0x00    },
	{  0x04,				0x00    },
	{  0x05,				0x00    },
	{  0x06,				0x61    },
	{  0x07,				0x10    },
	{  0x08,				0x00    },
	{  0x09,				0x07    },
	{  0x0A,				0x10    },
	{  0x10,				0xB6    },
	{  0x11,				0x22    },
	{  0x12,				0x64    },
	{  0x13,				0x28    },
	{  0x14,				0x00    },
	{  0x15,				0x22    },
	{  0x16,				0x3C    },
	{  0x17,				0xB7    },
	{  0x18,				0x00    },
	{  0x19,				0x20    },
	{  0x1A,				0x54    },
	{  0x1B,				0x31    },
	{  0x1C,				0xCC    },
	{  0x1D,				0x78    },
	{  0x1E,				0x41    },
	{  0x1F,				0x00    },
	{  0x20,				0x16    },
	{  0x21,				0x05    },
	{  0x22,				0x55    },
	{  0x23,				0x52    },
	{  0x24,				0x05    },
	{  0x25,				0xE0    },
	{  0x26,				0x20    },
	{  0x27,				0x20    },
	{  0x28,				0x44    },
	{  0x29,				0xF8    },
	{  0x2A,				0xC0    },
	{  0x2B,				0x32    },
	{  0x2C,				0x06    },
	{  0x2D,				0x8E    },
	{  0x2E,				0x80    },
	{  0x2F,				0x82    },
	{  0x30,				0xA1    },
	{  0x31,				0xA1    },
	{  0x32,				0xA1    },
	{  0x33,				0xA1    },
	{  0x34,				0xA1    },
	{  0x35,				0xA1    },
	{  0x36,				0x8A    },
	{  0x37,				0xCE    },
	{  0x38,				0x09    },
	{  0x39,				0x24    },
	{  0x3A,				0xD1    },
	{  0x3B,				0x9C    },
	{  0x3C,				0x1B    },
	{  0x3D,				0xD7    },
	{  0x3E,				0x07    },
	{  0x3F,				0x00    },
	{  0x70,				0x06    },// RTVCore_P82_VERSION_PROJECT
	{  0x71,				0x00    },// RTVCore_P82_VERSION_TABLE
	{  0x72,				0x01    },
	{  0x73,				0x35    },
	{  0x74,				0x00    },
	{  0x7A,				0x03    },
	{  0x7B,				0x40    },
	{  0x7C,				0x00    },
	{  0x7D,				0x01    },
};
#endif // Version
#else // ENVY_ARL_UMA_14 (G7KA)

#if 1
#define RTVCore_CRC8_CJ_Value		0xA4

const RTVCore_update RT3634CE05_CmdTable[] =
{
	{  0x00,				0x00    },
	{  0x01,				0xB0    },
	{  0x02,				0xE0    },
	{  0x03,				0x00    },
	{  0x04,				0x00    },
	{  0x05,				0x00    },
	{  0x06,				0x61    },
	{  0x07,				0x10    },
	{  0x08,				0x00    },
	{  0x09,				0x07    },
	{  0x0A,				0x10    },
	{  0x10,				0xB6    },
	{  0x11,				0x22    },
	{  0x12,				0x64    },
	{  0x13,				0x28    },
	{  0x14,				0x00    },
	{  0x15,				0x22    },
	{  0x16,				0x3C    },
	{  0x17,				0xB7    },
	{  0x18,				0x00    },
	{  0x19,				0x20    },
	{  0x1A,				0x54    },
	{  0x1B,				0x31    },
	{  0x1C,				0xCC    },
	{  0x1D,				0x78    },
	{  0x1E,				0x41    },
	{  0x1F,				0x00    },
	{  0x20,				0x16    },
	{  0x21,				0x05    },
	{  0x22,				0x58    },
	{  0x23,				0x52    },
	{  0x24,				0x05    },
	{  0x25,				0xE0    },
	{  0x26,				0x20    },
	{  0x27,				0x20    },
	{  0x28,				0x44    },
	{  0x29,				0xF8    },
	{  0x2A,				0xC0    },
	{  0x2B,				0x32    },
	{  0x2C,				0x06    },
	{  0x2D,				0x8E    },
	{  0x2E,				0x80    },
	{  0x2F,				0x82    },
	{  0x30,				0xA1    },
	{  0x31,				0xA1    },
	{  0x32,				0xA1    },
	{  0x33,				0xA1    },
	{  0x34,				0xA1    },
	{  0x35,				0xA1    },
	{  0x36,				0x9A    },
	{  0x37,				0xCD    },
	{  0x38,				0x1B    },
	{  0x39,				0x6C    },
	{  0x3A,				0xD1    },
	{  0x3B,				0x9B    },
	{  0x3C,				0x1B    },
	{  0x3D,				0xD7    },
	{  0x3E,				0x07    },
	{  0x3F,				0x00    },
	{  0x70,				0x06    },// RTVCore_P82_VERSION_PROJECT
	{  0x71,				0x10    },// RTVCore_P82_VERSION_TABLE
	{  0x72,				0x01    },
	{  0x73,				0x35    },
	{  0x74,				0x00    },
	{  0x7A,				0x03    },
	{  0x7B,				0x40    },
	{  0x7C,				0x00    },
	{  0x7D,				0x01    },
};

// ARL-U

#define RTVCore_CRC8_CJ_Value_U		0x98

const RTVCore_update RT3634CE05_CmdTable_U[] =
{
	{  0x00,				0x00    },
	{  0x01,				0x90    },
	{  0x02,				0xC0    },
	{  0x03,				0x00    },
	{  0x04,				0x00    },
	{  0x05,				0x00    },
	{  0x06,				0x61    },
	{  0x07,				0x10    },
	{  0x08,				0x00    },
	{  0x09,				0x07    },
	{  0x0A,				0x10    },
	{  0x10,				0x58    },
	{  0x11,				0x22    },
	{  0x12,				0x28    },
	{  0x13,				0x28    },
	{  0x14,				0x00    },
	{  0x15,				0x22    },
	{  0x16,				0x32    },
	{  0x17,				0xB7    },
	{  0x18,				0x00    },
	{  0x19,				0x20    },
	{  0x1A,				0x54    },
	{  0x1B,				0x31    },
	{  0x1C,				0xCC    },
	{  0x1D,				0x78    },
	{  0x1E,				0x41    },
	{  0x1F,				0x00    },
	{  0x20,				0x16    },
	{  0x21,				0x05    },
	{  0x22,				0x58    },
	{  0x23,				0x12    },
	{  0x24,				0x05    },
	{  0x25,				0xE0    },
	{  0x26,				0x20    },
	{  0x27,				0x20    },
	{  0x28,				0x44    },
	{  0x29,				0xF8    },
	{  0x2A,				0xC0    },
	{  0x2B,				0x63    },
	{  0x2C,				0x06    },
	{  0x2D,				0x8E    },
	{  0x2E,				0x80    },
	{  0x2F,				0x82    },
	{  0x30,				0xA1    },
	{  0x31,				0xA1    },
	{  0x32,				0xA1    },
	{  0x33,				0xA1    },
	{  0x34,				0xA1    },
	{  0x35,				0xA1    },
	{  0x36,				0x78    },
	{  0x37,				0xAC    },
	{  0x38,				0x24    },
	{  0x39,				0x90    },
	{  0x3A,				0xD1    },
	{  0x3B,				0x7A    },
	{  0x3C,				0x26    },
	{  0x3D,				0xD7    },
	{  0x3E,				0x07    },
	{  0x3F,				0x00    },
	{  0x70,				0x09    },// RTVCore_P82_VERSION_PROJECT
	{  0x71,				0x10    },// RTVCore_P82_VERSION_TABLE
	{  0x72,				0x01    },
	{  0x73,				0x35    },
	{  0x74,				0x00    },
	{  0x7A,				0x03    },
	{  0x7B,				0x40    },
	{  0x7C,				0x00    },
	{  0x7D,				0x01    },
};

#else // ORG

#define RTVCore_CRC8_CJ_Value		0x7B

const RTVCore_update RT3634CE05_CmdTable[] =
{
	{  0x00,				0x80    },
	{  0x01,				0x80    },
	{  0x02,				0x80    },
	{  0x03,				0x00    },
	{  0x04,				0x00    },
	{  0x05,				0x00    },
	{  0x06,				0x61    },
	{  0x07,				0x10    },
	{  0x08,				0x00    },
	{  0x09,				0x07    },
	{  0x0A,				0x10    },
	{  0x10,				0xB6    },
	{  0x11,				0x22    },
	{  0x12,				0x64    },
	{  0x13,				0x28    },
	{  0x14,				0x00    },
	{  0x15,				0x22    },
	{  0x16,				0x3C    },
	{  0x17,				0xB7    },
	{  0x18,				0x00    },
	{  0x19,				0x20    },
	{  0x1A,				0x54    },
	{  0x1B,				0x31    },
	{  0x1C,				0xCC    },
	{  0x1D,				0x78    },
	{  0x1E,				0x41    },
	{  0x1F,				0x00    },
	{  0x20,				0x16    },
	{  0x21,				0x05    },
	{  0x22,				0x55    },
	{  0x23,				0x52    },
	{  0x24,				0x05    },
	{  0x25,				0xE0    },
	{  0x26,				0x20    },
	{  0x27,				0x20    },
	{  0x28,				0x44    },
	{  0x29,				0xF8    },
	{  0x2A,				0xC0    },
	{  0x2B,				0x32    },
	{  0x2C,				0x06    },
	{  0x2D,				0x8E    },
	{  0x2E,				0x80    },
	{  0x2F,				0x82    },
	{  0x30,				0xA1    },
	{  0x31,				0xA1    },
	{  0x32,				0xA1    },
	{  0x33,				0xA1    },
	{  0x34,				0xA1    },
	{  0x35,				0xA1    },
	{  0x36,				0x8A    },
	{  0x37,				0xCE    },
	{  0x38,				0x09    },
	{  0x39,				0x24    },
	{  0x3A,				0xD1    },
	{  0x3B,				0x9C    },
	{  0x3C,				0x1B    },
	{  0x3D,				0xD7    },
	{  0x3E,				0x07    },
	{  0x3F,				0x00    },
	{  0x70,				0x06    },// RTVCore_P82_VERSION_PROJECT
	{  0x71,				0x00    },// RTVCore_P82_VERSION_TABLE
	{  0x72,				0x01    },
	{  0x73,				0x35    },
	{  0x74,				0x00    },
	{  0x7A,				0x03    },
	{  0x7B,				0x40    },
	{  0x7C,				0x00    },
	{  0x7D,				0x01    },
};

// ARL-U

#define RTVCore_CRC8_CJ_Value_U		0x7B

const RTVCore_update RT3634CE05_CmdTable_U[] =
{
	{  0x00,				0x80    },
	{  0x01,				0x80    },
	{  0x02,				0x80    },
	{  0x03,				0x00    },
	{  0x04,				0x00    },
	{  0x05,				0x00    },
	{  0x06,				0x61    },
	{  0x07,				0x10    },
	{  0x08,				0x00    },
	{  0x09,				0x07    },
	{  0x0A,				0x10    },
	{  0x10,				0xB6    },
	{  0x11,				0x22    },
	{  0x12,				0x64    },
	{  0x13,				0x28    },
	{  0x14,				0x00    },
	{  0x15,				0x22    },
	{  0x16,				0x3C    },
	{  0x17,				0xB7    },
	{  0x18,				0x00    },
	{  0x19,				0x20    },
	{  0x1A,				0x54    },
	{  0x1B,				0x31    },
	{  0x1C,				0xCC    },
	{  0x1D,				0x78    },
	{  0x1E,				0x41    },
	{  0x1F,				0x00    },
	{  0x20,				0x16    },
	{  0x21,				0x05    },
	{  0x22,				0x55    },
	{  0x23,				0x52    },
	{  0x24,				0x05    },
	{  0x25,				0xE0    },
	{  0x26,				0x20    },
	{  0x27,				0x20    },
	{  0x28,				0x44    },
	{  0x29,				0xF8    },
	{  0x2A,				0xC0    },
	{  0x2B,				0x32    },
	{  0x2C,				0x06    },
	{  0x2D,				0x8E    },
	{  0x2E,				0x80    },
	{  0x2F,				0x82    },
	{  0x30,				0xA1    },
	{  0x31,				0xA1    },
	{  0x32,				0xA1    },
	{  0x33,				0xA1    },
	{  0x34,				0xA1    },
	{  0x35,				0xA1    },
	{  0x36,				0x8A    },
	{  0x37,				0xCE    },
	{  0x38,				0x09    },
	{  0x39,				0x24    },
	{  0x3A,				0xD1    },
	{  0x3B,				0x9C    },
	{  0x3C,				0x1B    },
	{  0x3D,				0xD7    },
	{  0x3E,				0x07    },
	{  0x3F,				0x00    },
	{  0x70,				0x06    },// RTVCore_P82_VERSION_PROJECT
	{  0x71,				0x00    },// RTVCore_P82_VERSION_TABLE
	{  0x72,				0x01    },
	{  0x73,				0x35    },
	{  0x74,				0x00    },
	{  0x7A,				0x03    },
	{  0x7B,				0x40    },
	{  0x7C,				0x00    },
	{  0x7D,				0x01    },
};

#endif
#endif // (PROJECT_PLATFORM==ENVY_ARL_DIS)

const UINT8 *RTVCore_All_Table[] =
{
	(UINT8*) &RT3634CE05_CmdTable,		// 0
#if (PROJECT_PLATFORM==ENVY_ARL_UMA_14)
	(UINT8*) &RT3634CE05_CmdTable_U,	// 1
#else
	(UINT8*) &RT3634CE05_CmdTable,		// 0
#endif
};

const UINT8 RTVCore_All_Table_Size[] =
{
	sizeof(RT3634CE05_CmdTable)/sizeof(RTVCore_update),	// 0
#if (PROJECT_PLATFORM==ENVY_ARL_UMA_14)
	sizeof(RT3634CE05_CmdTable_U)/sizeof(RTVCore_update),	// 1
#else
	sizeof(RT3634CE05_CmdTable)/sizeof(RTVCore_update),	// 0
#endif
};


BYTE Get_RTVCore_Table_Index(void)
{
	BYTE index;
	// TBD if not support
	// NO_SUPPORT_VCore_FW_UPDATE
	index = 0;
	return index;
}

BYTE Get_RTVCore_Index_DAT(BYTE cmd)
{
	BYTE i = 0;
	RTVCore_update *Update_Table;
	BYTE Table_Size, Table_Index;
	Table_Index = Get_RTVCore_Table_Index();
#if (PROJECT_PLATFORM==ENVY_ARL_UMA_14)

	if (u8Board_Id == ARL_U_UMA)
	{
		Update_Table = (RTVCore_update*)RTVCore_All_Table[1];
		Table_Size = RTVCore_All_Table_Size[1];
	}
	else
	{
		Update_Table = (RTVCore_update*)RTVCore_All_Table[0];
		Table_Size = RTVCore_All_Table_Size[0];
	}

#else
	Update_Table = (RTVCore_update*)RTVCore_All_Table[0];
	Table_Size = RTVCore_All_Table_Size[0];
#endif

	for (i = 0; i < Table_Size; i++)
	{
		if (Update_Table[i].cmd == cmd)
		{
			return Update_Table[i].Var;
		}
	}

	return 0xFF;		// no found
}

BYTE Check_RTVCore_Fail(UINT8 *failcount, BYTE limitvalue)
{
	if (*failcount < limitvalue)
	{
		(*failcount)++;

		if (*failcount == limitvalue)
		{
			return 1;
		}

		return 0;
	}

	return 0;
}

BYTE RTVCore_Write(BYTE wcmd,BYTE wdata,BYTE errorcnt)
{
	BYTE ret = 0;
	RTVCore_DATA[0] = wcmd;
	RTVCore_DATA[1] = wdata;
	RTVCore_Fail_Cnt = 0;

	do
	{
		DelayXms(1);

		if (!(I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore_SMBusAddr, 2, &RTVCore_DATA[0], 0, &RTVCore_DATA[0])))
		{
			if (Check_RTVCore_Fail(&RTVCore_Fail_Cnt,errorcnt))
			{
				SET_MASK(RTVCode_MISC1,REVCore_I2C_Error);
				//REVCore_I2C_Error = 1;
				return 0;
			}

			ret = 1;
		}
		else
		{
			ret = 0;
		}
	}
	while (ret);

	return 1;
}

BYTE RTVCore_Read(BYTE wcmd,BYTE errorcnt)
{
	BYTE ret = 0;
	RTVCore_CMD = wcmd;
	RTVCore_Fail_Cnt = 0;

	do
	{
		DelayXms(1);

		if (!(I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore_SMBusAddr, 1, &RTVCore_CMD, 1, &RTVCore_DATA[0])))
		{
			if (Check_RTVCore_Fail(&RTVCore_Fail_Cnt,errorcnt))
			{
				SET_MASK(RTVCode_MISC1,REVCore_I2C_Error);
				//REVCore_I2C_Error = 1;
				return 0;
			}

			ret = 1;
		}
		else
		{
			ret = 0;
		}
	}
	while (ret);

	return 1;
}

BYTE RTVCore_Read_Compare(BYTE wcmd,BYTE comdata,BYTE errorcnt,BYTE chkCRC)
{
	BYTE RTVCore_DBG = 0;
	BYTE ret = 0;
	RTVCore_CMD = wcmd;
	RTVCore_Fail_Cnt = 0;

	do
	{
		do
		{
			DelayXms(1);

			if (!(I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore_SMBusAddr, 1, &RTVCore_CMD, 1, &RTVCore_DATA[0])))
			{
				if (Check_RTVCore_Fail(&RTVCore_Fail_Cnt,errorcnt))
				{
					SET_MASK(RTVCode_MISC1,REVCore_I2C_Error);
					//REVCore_I2C_Error = 1;
					return 0;
				}

				ret = 1;
			}
			else
			{
				ret = 0;
			}
		}
		while (ret);

		RTVCore_DBG = RTVCore_DATA[0];

		if (RTVCore_CMD == RTVCore_NVM_PROGRAM_STATUS)
		{
			RTVcore_NVM_Status_RegEC = RTVCore_DATA[0];
		}

		ret = 0;

		if (!(IS_MASK_SETS(RTVCore_DBG,comdata)) || ((RTVCore_DBG&0x07) && chkCRC))	//[2:0] should be zero, non-zero means CRC error
			//if (RTVCore_DBG != comdata)
		{
			if (Check_RTVCore_Fail(&RTVCore_Fail_Cnt,errorcnt))
			{
				return 0;
			}

			ret = 1;
			DelayXms(9);
		}
		else
		{
			ret = 0;
		}
	}
	while (ret);

	return 1;
}

BYTE Compare_RTVCore(void)
{
	RTVCore_update *Update_Table;
	BYTE Table_Size, Table_Index;
	BYTE bIndex = 0;
	//BYTE bCNT = 0;
	Table_Index = Get_RTVCore_Table_Index();
	//Update_Table = RTVCore_All_Table[Table_Index];
	//Table_Size = RTVCore_All_Table_Size[Table_Index];
#if (PROJECT_PLATFORM==ENVY_ARL_UMA_14)

	if (u8Board_Id == ARL_U_UMA)
	{
		Update_Table = (RTVCore_update*)RTVCore_All_Table[1];
		Table_Size = RTVCore_All_Table_Size[1];
	}
	else
	{
		Update_Table = (RTVCore_update*)RTVCore_All_Table[0];
		Table_Size = RTVCore_All_Table_Size[0];
	}

#else

	if (RTVcore_RevisionID == 0x01)
	{
		Update_Table = (RTVCore_update*)RTVCore_All_Table[1];
		Table_Size = RTVCore_All_Table_Size[1];
	}
	else
	{
		Update_Table = (RTVCore_update*)RTVCore_All_Table[0];
		Table_Size = RTVCore_All_Table_Size[0];
	}

#endif
	//for (bIndex = 0; bIndex < RTVCore_BUF_SIZE; bIndex++)
	//{
	//	RTVCore_BUF[bIndex] = 0x00;
	//}

	for (bIndex = 0; bIndex < Table_Size; bIndex++)
	{
		if (Update_Table[bIndex].cmd == RTVCore_PAGE_CMD)
		{
			// Write page
			RTVCore_Write(Update_Table[bIndex].cmd,Update_Table[bIndex].Var,5);
		}
		else
		{
			// read data
			if (RTVCore_Read(Update_Table[bIndex].cmd,5))
			{
				if (Update_Table[bIndex].cmd == RTVCore_P82_VERSION_PROJECT)
				{
					RTVCore_Ver_after_Project = RTVCore_DATA[0];
				}

				if (Update_Table[bIndex].cmd == RTVCore_P82_VERSION_TABLE)
				{
					RTVCore_Ver_after_Table = RTVCore_DATA[0];
				}

				if (RTVCore_DATA[0] != Update_Table[bIndex].Var)
				{
					return FALSE;
				}
			}
			else
			{
				//REVCore_Update_Done = FALSE;
				//REVCore_Update_Failed = TRUE;
				CLEAR_MASK(RTVCode_MISC1,REVCore_Update_Done);
				SET_MASK(RTVCode_MISC1,REVCore_Update_Failed);
			}
		}
	}

	return TRUE;
}

BYTE RTVCore_Unlock(void)
{
	//--------------------------------------
	// Ready store to NVM
	//--------------------------------------
	RTVCore_STEP = 0x11;
	//REVCore_I2C_Error = 0;
	CLEAR_MASK(RTVCode_MISC1,REVCore_I2C_Error);
	// (1) Check RTVCore_STORE_ALLOW & RTVCore_STORE_ALLOW
	RTVcore_SMBusAddr=RTVcore3634_05_SMBusAddr;

	if (!RTVCore_Write(RTVCore_Unlock_CMD0,RTVCore_Unlock_SRT0,5))//0xFC, write 0x01
	{
		return 0;
	}

	RTVCore_STEP = 0x12;  //need wait 100 uS

	if (!RTVCore_Read_Compare(RTVCore_NVM_PROGRAM_STATUS,RTVCore_RESTORE_FLAG,5,0))
	{
		// When get fail, vendor suggestion check from step 1 after force update.
		//REVCore_Verify_Request = 1;	// get CRC error/ALLOW/RESTORE fail
		SET_MASK(RTVCode_MISC1,REVCore_Verify_Request);

		// When re-try not finish, bypass check RTVCore_NVM_PROGRAM_STATUS
		if (RTVCore_Retry >= RTVCore_ReTryTimes)
		{
			return 0;
		}
	}
	else
	{
		//REVCore_Verify_Request = 0;
		CLEAR_MASK(RTVCode_MISC1,REVCore_Verify_Request);
	}

	RTVCore_STEP = 0x13;

	if (RTVCore_Read(RTVCore_ProductID_REG,5))
	{
		RTVcore_ProduceID = (RTVCore_DATA[0]&0x7F);
	}

	if (RTVCore_Read(RTVCore_RevisionID_REG,5))
	{
		//if (RTVcore_NVM_Status_RegEC && 0x07)
		if (RTVcore_NVM_Status_RegEC & 0x07)
		{
			RTVcore_RevisionID = 0x01;  //if NVM_Status != 0 CRC error need to force update.
			//REVCore_Update_Force = 1;
			SET_MASK(RTVCode_MISC1,REVCore_Update_Force);
		}
		else
		{
			RTVcore_RevisionID = (RTVCore_DATA[0]&0x03); //check RevisionID OK
		}
	}

	/*if (RTVCore_Read(RTVCore_I2CFWVersion_REG,5))
	{
		//RTVcore_I2CFWVersion = (RTVCore_DATA[0]&0x0F);
	}*/
	// (2) Unlock (Hidden mode)
	RTVCore_STEP = 0x21;

	if (!RTVCore_Write(RTVCore_Unlock_CMD,RTVCore_Unlock_SRT1,5))//0xF1, write 0x24
	{
		return 0;
	}

	RTVCore_STEP = 0x22;

	if (!RTVCore_Write(RTVCore_Unlock_CMD,RTVCore_Unlock_SRT2,5))//0xF1, write 0x54
	{
		return 0;
	}

	RTVCore_STEP = 0x23;

	if (!RTVCore_Write(RTVCore_Unlock_CMD,RTVCore_Unlock_SRT3,5))//0xF1, write 0x02
	{
		return 0;
	}

	return 1;
}

void RTVCore_Read_Ver1(void)
{
	BYTE RTVCore_CRC = 0;
	BYTE RTVCore_CRC_value = 0;
	RTVCore_STEP = 0x24;
	RTVCore_Write(RTVCore_PAGE_CMD,RTVCore_PAGE_82,5);//0xEF, write 0x82
	RTVCore_STEP = 0x25;

	//RTVCore_CMD = RTVCore_P82_VERSION_PROJECT;
	//if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore_SMBusAddr, 1, &RTVCore_CMD, 1, &RTVCore_DATA[0]))
	if (RTVCore_Read(RTVCore_P82_VERSION_PROJECT,5))
	{
		RTVCore_VER_before_ID1 = RTVCore_DATA[0];
	}

	RTVCore_STEP = 0x26;

	//RTVCore_CMD = RTVCore_P82_VERSION_TABLE;
	//if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore_SMBusAddr, 1, &RTVCore_CMD, 1, &RTVCore_DATA[0]))
	if (RTVCore_Read(RTVCore_P82_VERSION_TABLE,5))
	{
		RTVCore_VER_before_ID2 = RTVCore_DATA[0];
	}

	RTVCore_STEP = 0x28;
	RTVCore_CRC = 0;
#if (PROJECT_PLATFORM==ENVY_ARL_UMA_14)

	if (u8Board_Id == ARL_U_UMA)
	{
		RTVCore_CRC_value = RTVCore_CRC8_CJ_Value_U;
	}
	else
	{
		RTVCore_CRC_value = RTVCore_CRC8_CJ_Value;
	}

#else

	if (RTVcore_RevisionID == 0x01)
	{
		RTVCore_CRC_value = RTVCore_CRC8_CJ_Value;
	}
	else
	{
		RTVCore_CRC_value = RTVCore_CRC8_CE_Value;
	}

#endif

	// Get CRC error
	if (RTVCore_Read(RTVCore_P82_CRC8,5))
	{
		RTVCore_CRC = RTVCore_DATA[0];
	}

	//Check CRC error, the value from table.
	if (RTVCore_CRC == RTVCore_CRC_value)	// Ver 003's CRC value
	{
		//REVCore_Update_Done = FALSE;
		//REVCore_Update_Failed = FALSE;
		CLEAR_MASK(RTVCode_MISC1,REVCore_Update_Done);
		CLEAR_MASK(RTVCode_MISC1,REVCore_Update_Failed);
	}
}
#if 0
void RTVCore_Read_Ver2(void)
{
	RTVCore_STEP = 0x82;
	RTVCore_Write(RTVCore_PAGE_CMD,RTVCore_PAGE_82,5);//0xEF, write 0x82
	RTVCore_STEP = 0x83;
	RTVCore_Ver_after_Project = 0xFF;

	//RTVCore_CMD = RTVCore_P82_VERSION_PROJECT;
	//if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore_SMBusAddr, 1, &RTVCore_CMD, 1, &RTVCore_DATA[0]))
	if (RTVCore_Read(RTVCore_P82_VERSION_PROJECT,5))
	{
		RTVCore_Ver_after_Project = RTVCore_DATA[0];
	}

	RTVCore_STEP = 0x84;
	RTVCore_Ver_after_Table = 0xFF;

	//RTVCore_CMD = RTVCore_P82_VERSION_TABLE;
	//if (I2CCompatibleWrite2Read(RTVcore_SMBusCh, RTVcore_SMBusAddr, 1, &RTVCore_CMD, 1, &RTVCore_DATA[0]))
	if (RTVCore_Read(RTVCore_P82_VERSION_TABLE,5))
	{
		RTVCore_Ver_after_Table = RTVCore_DATA[0];
	}

	RTVCore_STEP = 0x85;
	RTVCore_Write(RTVCore_PAGE_CMD,RTVCore_PAGE_80,5);//0xEF, write 0x80
}
#endif
void RTVCore_Lock(void)
{
	// set the page to SVID and Lock
	RTVCore_STEP = 0x93;
	RTVCore_Write(RTVCore_PAGE_CMD,RTVCore_PAGE_80,5);		//0xEF, write 0x80
	RTVCore_STEP = 0x94;
	RTVCore_Write(RTVCore_Unlock_CMD,RTVCore_Lock_SRT1,5);	//0xF1, write 0xFF
	RTVCore_STEP = 0x95;
	RTVCore_Write(RTVCore_Unlock_CMD0,RTVCore_Lock_STR0,5);	//0xFC, write 0x00	for power consumption.
}

BYTE Update_RTVCore(void)
{
	RTVCore_update *Update_Table;
	BYTE Table_Size, Table_Index;
	BYTE bIndex = 0;
	BYTE RTVCore_CRC = 0;
	Table_Index = Get_RTVCore_Table_Index();

	if (Table_Index == NO_SUPPORT_VCore_FW_UPDATE)
	{
		//RT_VCore_RamDebug(0x9A);
		return 1;
	}

	// (3) Wtire data
	//Update_Table = RTVCore_All_Table[Table_Index];
	//Table_Size = RTVCore_All_Table_Size[Table_Index];
#if (PROJECT_PLATFORM==ENVY_ARL_UMA_14)

	if (u8Board_Id == ARL_U_UMA)
	{
		Update_Table = (RTVCore_update*)RTVCore_All_Table[1];
		Table_Size = RTVCore_All_Table_Size[1];
	}
	else
	{
		Update_Table = (RTVCore_update*)RTVCore_All_Table[0];
		Table_Size = RTVCore_All_Table_Size[0];
	}

#else

	if (RTVcore_RevisionID == 0x01)
	{
		Update_Table = (RTVCore_update*)RTVCore_All_Table[1];
		Table_Size = RTVCore_All_Table_Size[1];
	}
	else
	{
		Update_Table = (RTVCore_update*)RTVCore_All_Table[0];
		Table_Size = RTVCore_All_Table_Size[0];
	}

#endif
	RTVCore_STEP = 0x31;

	for (bIndex = 0; bIndex < Table_Size; bIndex++)
	{
		RTVCore_Write(Update_Table[bIndex].cmd,Update_Table[bIndex].Var,5);
	}

	// (4) Write to RTVCore_STORE_to_NVM
	RTVCore_STEP = 0x41;
	RTVCore_Write(RTVCore_STORE_RESTORE_CFG,RTVCore_STORE_to_NVM,5);//0xED, write 0xAA
	DelayXms(250);	//wait 440ms
	DelayXms(200);
	//RTVcore_ProduceID==0x34	//RT3634CE-05
	//RTVcore_ProduceID==0x35	//RT3635BE
	//RTVcore_ProduceID==0x32	//RT3632BE
	RTVCore_STEP = 0x42;

	if (!RTVCore_Read_Compare(RTVCore_NVM_PROGRAM_STATUS,RTVCore_STORE_FLAG,20,1))
	{
		//REVCore_Verify_Request=1;	// get CRC error/ALLOW/RESTORE/STORE fail
		SET_MASK(RTVCode_MISC1,REVCore_Verify_Request);

		// When re-try not finish, bypass check RTVCore_NVM_PROGRAM_STATUS
		if (RTVCore_Retry >= RTVCore_ReTryTimes)
		{
			return 0;
		}
	}

	// (6) Reload data from NVM for check programing results
	RTVCore_STEP = 0x61;
	RTVCore_Write(RTVCore_STORE_RESTORE_CFG,RTVCore_STORE_to_NVM3,5);//0xED, write 0x66
	// (7) Check status
	RTVCore_STEP = 0x71;

	if (!RTVCore_Read_Compare(RTVCore_NVM_PROGRAM_STATUS,RTVCore_STORE_ALLOW+RTVCore_RESTORE_FLAG+RTVCore_STORE_FLAG,5,1))
	{
		//REVCore_Verify_Request=1;	// get CRC error/ALLOW/RESTORE/STORE fail
		SET_MASK(RTVCode_MISC1,REVCore_Verify_Request);

		// When re-try not finish, bypass check RTVCore_NVM_PROGRAM_STATUS
		if (RTVCore_Retry >= RTVCore_ReTryTimes)
		{
			return 0;
		}
	}

	RTVCore_STEP = 0x81;
	RTVCore_CRC = 0;

	// Get CRC error //0x70
	if (RTVCore_Read(RTVCore_P82_VERSION_PROJECT,5))
	{
		RTVCore_Ver_after_Project = RTVCore_DATA[0];
	}

	// Get CRC error //0x71
	if (RTVCore_Read(RTVCore_P82_VERSION_TABLE,5))
	{
		RTVCore_Ver_after_Table = RTVCore_DATA[0];
	}

	// Get CRC error //0x7E
	if (RTVCore_Read(RTVCore_P82_CRC8,5))
	{
		RTVCore_CRC = RTVCore_DATA[0];
	}

	//Check CRC error, the value from table.
	if (RTVCore_CRC!=0x5A)	// Ver 003's CRC value
	{
		//REVCore_Match = Compare_RTVCore();	//test
		//REVCore_Match = 0;
		CLEAR_MASK(RTVCode_MISC1,REVCore_Match);

		if (Compare_RTVCore())
		{
			SET_MASK(RTVCode_MISC1,REVCore_Match);
		}

		CLEAR_MASK(RTVCode_MISC1,REVCore_Match);
		return 0;
	}
	else
	{
		//RTVCore_STEP = 0x82;
		// (8) Read test.
		//REVCore_Match = Compare_RTVCore();
	}

	RTVCore_STEP = 0x83;
	// (8) Read test.
	//REVCore_Match = Compare_RTVCore();
	CLEAR_MASK(RTVCode_MISC1,REVCore_Match);

	if (Compare_RTVCore())
	{
		SET_MASK(RTVCode_MISC1,REVCore_Match);
	}

	//RTVCore_Read_Ver2();
	return 1;
}

void RTVCore_Handler(void)
{
	UINT8 bS5ONBefore = FALSE;
	UINT8 Table_ID1 = 0,Table_ID2 = 0;
	//UINT8 ret = 0;

	if (!(IS_MASK_SET(RTVCode_MISC1, REVCore_Update_Start|REVCore_Update_Force| REVCore_CheckVer))
			|| !(Read_ACIN() || (u8BAT1_RSOC_L > HP_Low_battery_level))
			|| SystemNotS5) //|| BoardID < BoardID_ID4)
	{
		return;
	}

	if (IS_MASK_SET(u8PowerSeq_Flag,PCH_Power_On))
	{
		bS5ONBefore = TRUE;
	}

	//For G3Q
#ifdef SUP_WA_LEARN_MODE

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in)&&(IS_MASK_CLEAR(u8learn_mode_status, pd_chger_set_learn_done)))
	{
		return;
	}

#endif

	if (Read_S5_ON())
	{
		bS5ONBefore = TRUE;
	}

#if 0
	CheckPowerButtonPress();

	if (IS_MASK_CLEAR(ECInitPWRStatus, PWRBtnPressed))
	{
		SET_MASK(ECInitPWRStatus, PSWBtnChkInPatch);
		Enable_WakeFromPwrBtn();
	}

#endif
	//---------------------
	// VCORC power is +5Vstb, so, it's already on (can't turn off).
	//---------------------
	RTVCore_Retry = 0;

	do
	{
		//make sure S5_ON is ON (aka EC_PRIN_EN), it's relate to +3V (VCORE CLK/DAT pull high power)
		//VCC 5V (5VSTB), EN = 0 (VR_ON is low, S5 state)
		//if (BoardID>=BoardID_ID5)
		//{
		//P_5VSTB_ON();
		//}
		S5_ON();
		RTK_VR_FW_ON();
		//RTVCode_MISC1 = 0;
		//REVCore_Match = 0;
		//REVCore_Update_Done = FALSE;
		//REVCore_Update_Failed = FALSE;
		CLEAR_MASK(RTVCode_MISC1,REVCore_Match);
		CLEAR_MASK(RTVCode_MISC1,REVCore_Update_Done);
		CLEAR_MASK(RTVCode_MISC1,REVCore_Update_Failed);
		//REVCore_I2C_Error = 0;
		//REVCore_Update_Start = 0;
		CLEAR_MASK(RTVCode_MISC1,REVCore_I2C_Error);
		CLEAR_MASK(RTVCode_MISC1,REVCore_Update_Start);
		RTVCore_VER_before_ID1 = 0xFF;
		RTVCore_VER_before_ID2 = 0xFF;
		DelayXms(10); // Wait for RTVCroe ready

		if (!RTVCore_Unlock())
		{
			//REVCore_Update_Done = FALSE;
			//REVCore_Update_Failed = TRUE;
			CLEAR_MASK(RTVCode_MISC1,REVCore_Update_Done);
			SET_MASK(RTVCode_MISC1,REVCore_Update_Failed);
		}

		//if (!REVCore_Update_Failed)
		if (IS_MASK_CLEAR(RTVCode_MISC1,REVCore_Update_Failed))
		{
			RTVCore_Read_Ver1();
		}

		Table_ID1 = Get_RTVCore_Index_DAT(RTVCore_P82_VERSION_PROJECT);
		Table_ID2 = Get_RTVCore_Index_DAT(RTVCore_P82_VERSION_TABLE);
		//RamDebug(0x9B);
		//RamDebug(Table_ID1);
		//RamDebug(Table_ID2);
		//RamDebug(RTVcore_RevisionID);
		//RamDebug(RTVCore_VER_before_ID1);
		//RamDebug(RTVCore_VER_before_ID2);
		//RamDebug(REVCore_Update_Force);
		//RamDebug(REVCore_Update_Failed);
		//RamDebug(REVCore_CheckVer);

		if (IS_MASK_CLEAR(RTVCode_MISC1,REVCore_Update_Failed)	//	!REVCore_Update_Failed	// if fail, exit
				//&& !REVCore_CheckVer		// check version flag not set up
				&& IS_MASK_CLEAR(RTVCode_MISC1,REVCore_CheckVer)		// check version flag not set up
				&& (RTVcore_RevisionID == 0x01)
				&& (((RTVCore_VER_before_ID1 != Table_ID1) && (RTVCore_VER_before_ID1 != 0xFF))
					|| ((RTVCore_VER_before_ID2 != Table_ID2) && (RTVCore_VER_before_ID2 != 0xFF))
					|| IS_MASK_SET(RTVCode_MISC1,REVCore_Update_Force))
		   )
		{
			//REVCore_Match = Compare_RTVCore();
			if (Compare_RTVCore())
			{
				SET_MASK(RTVCode_MISC1,REVCore_Match);
			}
			else
			{
				CLEAR_MASK(RTVCode_MISC1,REVCore_Match);
			}

			if (IS_MASK_CLEAR(RTVCode_MISC1,REVCore_Match) || IS_MASK_SET(RTVCode_MISC1,REVCore_Update_Force))
			{
				if (!Update_RTVCore())
				{
					//REVCore_Match = 0;
					CLEAR_MASK(RTVCode_MISC1,REVCore_Match);
				}
			}

			//REVCore_Update_Force = 0;
			//RT_VCore_RamDebug(0x9C);
			//RT_VCore_RamDebug(REVCore_Match);

			if (IS_MASK_SET(RTVCode_MISC1,REVCore_Match))
			{
				//REVCore_Update_Done = TRUE;
				//REVCore_Update_Failed = FALSE;
				SET_MASK(RTVCode_MISC1,REVCore_Update_Done);
				CLEAR_MASK(RTVCode_MISC1,REVCore_Update_Failed);
			}
			else
			{
				//REVCore_Update_Done = FALSE;
				//REVCore_Update_Failed = TRUE;
				CLEAR_MASK(RTVCode_MISC1,REVCore_Update_Done);
				SET_MASK(RTVCode_MISC1,REVCore_Update_Failed);
			}
		}

		if (IS_MASK_SET(RTVCode_MISC1,REVCore_CheckVer) || IS_MASK_SET(RTVCode_MISC1,REVCore_Update_Force))
		{
			//REVCore_CheckVer = 0;
			//REVCore_Update_Force = 0;
			CLEAR_MASK(RTVCode_MISC1,REVCore_CheckVer);
			CLEAR_MASK(RTVCode_MISC1,REVCore_Update_Force);
			//REVCore_Update_Done = FALSE;
			//REVCore_Update_Failed = FALSE;
			CLEAR_MASK(RTVCode_MISC1,REVCore_Update_Done);
			CLEAR_MASK(RTVCode_MISC1,REVCore_Update_Failed);
		}

		//if (!REVCore_Update_Failed)	// Pass
		if (IS_MASK_CLEAR(RTVCode_MISC1,REVCore_Update_Failed))
		{
			RTVCore_Lock();
		}

		if (IS_MASK_SET(RTVCode_MISC1,REVCore_Verify_Request|REVCore_Update_Failed))
		{
			RTVCore_Retry++;
			//if (BoardID>=BoardID_ID5)
			//{
			//P_5VSTB_OFF();
			//}
			DelayXms(30);	// wait 5VSTB off
			//S5_OFF();
			//DelayXms(10);	// wait PCH pwoer off.
		}

		RTK_VR_FW_OFF();
	}
	while ((IS_MASK_SET(RTVCode_MISC1,REVCore_Update_Failed) || IS_MASK_SET(RTVCode_MISC1,REVCore_Verify_Request)) && RTVCore_Retry < RTVCore_ReTryTimes);

#if (DEVIE_INFO_GATHERING_SUPPORT)

	if (RTVCore_Ver_after_Table)
	{
		//CPU Vcore version (after).
		uDevice_Info->MPS_INFO[1].MPSversion[0] = RTVCore_Ver_after_Project;
		uDevice_Info->MPS_INFO[1].MPSversion[1] = RTVCore_Ver_after_Table;
	}
	else
	{
		//CPU Vcore version (before).
		uDevice_Info->MPS_INFO[1].MPSversion[0] = RTVCore_VER_before_ID1;
		uDevice_Info->MPS_INFO[1].MPSversion[1] = RTVCore_VER_before_ID2;
	}

#endif

	if (!bS5ONBefore)
	{
		S5_OFF();
		DelayXms(5);	// wait PCH pwoer off.
	}
}


#endif


