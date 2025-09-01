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
#if (PROJECT_PLATFORM == G3T_G3TB_G3U_ARL)
const ANX7494_update ANX7974_G3T[] =
{
	//Reg,	Value,	ef_addr		  default
	{0xAE,	0x61,	0x14},		// 0x66
};
const ANX7494_update ANX7974_G3U[] =
{
	//Reg,	Value,	ef_addr		  default
	//{0xAE,	0x61,	0x14},		// 0x66
	{0xAE,	0x64,	0x15},		// 0x66
};
#elif (PROJECT_PLATFORM == G3TA_RPL_HR)
const ANX7494_update ANX7974_G3T[] =
{
	//Reg,	Value,	ef_addr		  default
	//{0xAE,	0x61,	0x14},		// 0x66
	{0xAE,	0x62,	0x15},		// 0x66
};
#elif (PROJECT_PLATFORM == G3TC_RPL_HXR)
const ANX7494_update ANX7974_G3T[] =
{
	//Reg,	Value,	ef_addr		  default
	{0xAE,	0x61,	0x14},		// 0x66
};
#else // (PROJECT_PLATFORM == G3TE_RPL_HXR_GN22_BD1)
const ANX7494_update ANX7974_G3T[] =
{
	//Reg,	Value,	ef_addr		  default
	//{0xAE,	0x61,	0x14},		// 0x66
	{0xAE,	0x63,	0x15},		// 0x66
};
#endif // PROJECT_PLATFORM
#endif
#endif /* OEM_ANX7494_H */
