/*-----------------------------------------------------------------------------
 * TITLE: oem_pmic_update.h
 *
 * MP2888A v0.0.0.1
 *
 * Copyright (c) 1983-2019, Quanta Computer Corporation. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Insyde Software Corporation.
 *---------------------------------------------------------------------------*/

#ifndef OEM_ANX7494_REG_H
#define OEM_ANX7494_REG_H

#include "oem_anx7494.H"
#include "oem_project.h"

#ifdef HDMI_Retimer_FW_UPDATE
#if (PROJECT_PLATFORM==ENVY_ARL_DIS)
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
#endif
};

#define ANX_DATA_DONE			(BIT0|BIT1|BIT2)

#elif ((PROJECT_PLATFORM==ENVY_ARL_UMA) || (PROJECT_PLATFORM==ENVY_RPL))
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
#endif
};

#define ANX_DATA_DONE			(BIT0|BIT1|BIT2)

#elif (PROJECT_PLATFORM==ENVY_ARL_UMA_14)
const ANX7494_update ANX7974_G7J[] =
{
#if 1
	{0x63,	0xB8,	0x14},		// 0x00
	{0x64,	0xBE,	0x15},		// 0x80
	//{0xAE,	0x67,	0x16},		// 0x66
#else
	{0x00,	0x00,	0x14},		// 0x00
	{0x00,	0x00,	0x15},		// 0x80
#endif
};

#define ANX_DATA_DONE			(BIT0|BIT1)

#elif (PROJECT_PLATFORM==ENVY_RPL_14)
const ANX7494_update ANX7974_G7J[] =
{
	//Reg,	Value,	ef_addr		  default
#if 1
	{0x9B,	0x65,	0x14},		// 0x25
#else
	{0x00,	0x00,	0x14},		// 0x25
#endif
};
#define ANX_DATA_DONE			(BIT0)

#endif // PROJECT_PLATFORM

#endif /* end of HDMI_Retimer_FW_UPDATE */
#endif /* end of OEM_ANX7494_H */
