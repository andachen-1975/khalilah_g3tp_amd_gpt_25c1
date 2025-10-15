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


#define DPLX_MAX_PSTATE						0x06

#ifdef SEPARATE_POWER_LIMIT
	#if (PROJECT_PLATFORM == ENVY_ARL_DIS)
		#define DPL_StepSize                	(500/125)		// Power step size (mW, with 125mW step resolution)
		#define DPL1_TChgSamplePeriod_Thm		16           	// Unit: 1 second
	#elif (PROJECT_PLATFORM == ENVY_ARL_UMA)
		#define DPL_StepSize                	(250/125)		// Power step size (mW, with 125mW step resolution)
		#define DPL1_TChgSamplePeriod_Thm		5           	// Unit: 1 second
	#elif (PROJECT_PLATFORM == ENVY_RPL)
		#define DPL_StepSize                	(250/125)		// Power step size (mW, with 125mW step resolution)
		#define DPL1_TChgSamplePeriod_Thm		5           	// Unit: 1 second
	#elif (PROJECT_PLATFORM == ENVY_ARL_UMA_14)
		#define DPL_StepSize                	(500/125)		// Power step size (mW, with 125mW step resolution)
		#define DPL1_TChgSamplePeriod_Thm		5           	// Unit: 1 second
	#else // (PROJECT_PLATFORM == ENVY_RPL_14)
		#define DPL_StepSize                	(500/125)		// Power step size (mW, with 125mW step resolution)
		#define DPL1_TChgSamplePeriod_Thm		5           	// Unit: 1 second
	#endif
#endif

#ifdef SUP_PROT_NVDC
	#define PROT_NVDC_Timer_Limit			5 				// Unit: 1 second
#endif


extern void Set_PLx_OCP_Buff(void);
extern void PECI_Dynamic_Set(void);
extern UINT8 PECI_Dynamic_Temp(void);
#ifdef SUP_PROT_NVDC
	extern void Protect_NVDC_Detect(void);
#endif
#ifdef SUP_Reload_PLx_Delay_AC
	void Reload_PLx_Delay_AC(void);
#endif


#endif