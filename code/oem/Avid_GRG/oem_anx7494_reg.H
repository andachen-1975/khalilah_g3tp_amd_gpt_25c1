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
const ANX7494_update ANX7974_G7J[] =
{
	//Reg,	Value,	ef_addr		  default
	{0x63,	0xA9,	0x17},		// 0x66
	{0xFF,	0x13,	0x18},		// 0x00
	{0xAE,	0x69,	0x19},		// 0x80
};
#endif

#endif /* OEM_ANX7494_H */
