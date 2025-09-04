/*
 * TITLE: OEM_PECI.H - OEM_PECI.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */
#ifndef OEM_POWERLIMIT_H
#define OEM_POWERLIMIT_H


#define DPLX_MAX_PSTATE					0x06

#define DPL_StepSize                	(500/125)		// Power step size (mW, with 125mW step resolution)
#define DPL1_TChgSamplePeriod_Thm		16           	// Unit: 1 second

#define PTL_CPU_H404                        0x00
#define PTL_CPU_H204                        0x01

extern void Set_PLx_OCP_Buff(void);
extern void PECI_Dynamic_Set(void);
extern UINT8 PECI_Dynamic_Temp(void);

#endif