/**
 * @file oem_anx7494_reg.h
 * @brief Header file for ANX7494 OEM register definitions.
 *
 * This file contains the register definitions and associated macros
 * for configuring and interacting with the ANX7494 hardware component.
 * It is intended for use in OEM-specific implementations.
 *
 * @copyright
 * Copyright (c) 2025 Quanta Computer Corp. All rights reserved.
 * This file is proprietary and confidential. Unauthorized copying,
 * modification, or distribution of this file, via any medium, is strictly
 * prohibited without prior written permission from Quanta Computer Corp.
 */

#ifndef OEM_ANX7494_REG_H
#define OEM_ANX7494_REG_H

#include "oem_anx7494.H"
#include "oem_project.h"

#ifdef HDMI_Retimer_FW_UPDATE
const ANX7494_update ANX7974_G7J[] =
{
	//Reg,	Value,	ef_addr		  default
#if 1
	{0xAE,	0x63,	0x14},		// 0x66
	{0x63,	0xB8,	0x15},		// 0x00
	{0x64,	0xBF,	0x16},		// 0x80
#else
	{0x00,	0x00,	0x14},		// 0x66
	{0x00,	0x00,	0x15},		// 0x00
	{0x00,	0x00,	0x16},		// 0x80
	//{0xAE,	0x66,	0x14},		// 0x66
	//{0x63,	0x00,	0x15},		// 0x00
	//{0x64,	0x80,	0x16},		// 0x80
#endif
};

// check data
#define ANX_DATA_DONE			(BIT0|BIT1|BIT2)
#endif /* end of HDMI_Retimer_FW_UPDATE */
#endif /* end of OEM_ANX7494_H */
