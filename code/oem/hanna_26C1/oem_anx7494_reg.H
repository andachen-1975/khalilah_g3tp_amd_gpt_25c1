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
#if (PROJECT_PLATFORM == G3W_RPL_HXR)
const ANX7494_update ANX7974_G3W[] =
{
	//Reg,	Value,	ef_addr		  default
	//{0xAE,	0x61,	0x14},		// 0x66
	{0xFF,	0x24,	0x15},		// 0x2E
};

// check data
#define ANX_DATA_DONE		(BIT0)

#elif (PROJECT_PLATFORM == G3WA_ARL_HXR)
const ANX7494_update ANX7974_G3W[] =
{
	//Reg,	Value,	ef_addr		  default
	//{0xAE,	0x61,	0x14},		// 0x66
	{0xFF,	0x24,	0x15},		// 0x2E
};

// check data
#define ANX_DATA_DONE		(BIT0)

#else // (PROJECT_PLATFORM == G3WB_PTL_H)
const ANX7494_update ANX7974_G3W[] =
{
	//Reg,	Value,	ef_addr		  default
	//{0xAE,	0x61,	0x14},		// 0x66
	{0xFF,	0x24,	0x15},		// 0x2E
};

// check data
#define ANX_DATA_DONE		(BIT0)

#endif // PROJECT_PLATFORM
#endif /* end of HDMI_Retimer_FW_UPDATE */

#endif /* end of OEM_ANX7494_H */
