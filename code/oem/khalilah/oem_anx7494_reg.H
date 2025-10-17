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
#if (PROJECT_PLATFORM == OMEN_G3V)
	// G3V Table - 0327
	{0xAE,	0x68,	0x15},
#elif (PROJECT_PLATFORM == OMEN_G3TP)
	{0xAE,	0x62,	0x14},		// 0x66
#endif
};

// check data
#define ANX_DATA_DONE		(BIT0)

#endif	/* end of HDMI_Retimer_FW_UPDATE */
#endif 	/* end of OEM_ANX7494_H */
