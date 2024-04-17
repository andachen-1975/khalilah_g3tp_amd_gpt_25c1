/*
 * TITLE: OEM_ASM.H - OEM_BOARD.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_BOARD_H
#define OEM_BOARD_H

//*******************************************************************************
// Individual project defintion for EC RAM public portion
//*******************************************************************************
// extern UINT8   Platform_MISC1      ; // (SHQRAM + 0x027); refer to eBoardID
typedef enum
{
	NULL_BOARDID	 			= 0,
	RPL_CPU_RTK_PD_DIS 			= 0x01,		// RTK PD 5456H,    CPU 15W,    (2 Fan),	DIS,        w/ 65W adapter,     0PDJ.
	RPL_CPU_CC_LOGIC_DIS 		= 0x02, 	// CC logic 25810,  CPU 15W,    (2 Fan),	DIS,        w/ 65W adapter,     0PDJ.
	RPL_CPU_RTK_PD_UMA 			= 0x03,		// RTK PD 5456H,    CPU 28W/15W,(1 Fan),	UMA,        w/ 65W/45W adapter, 0PDI.
	RPL_CPU_CC_LOGIC_UMA 		= 0x04,		// CC logic 25810,  CPU 28W/15W,(1 Fan),	UMA,        w/ 65W/45W adapter, 0PDI.
	MTL_CPU_RTK_PD_DIS 			= 0x05,		// RTK PD 5456H,	CPU 15W,	(2 Fan),	DIS,		w/ 65W adapter, 	0PDJX.
	MTL_CPU_CC_LOGIC_DIS 		= 0x06,		// CC logic 25810,	CPU 15W,	(2 Fan),	DIS,		w/ 65W adapter, 	0PDJX.
	MTL_CPU_RTK_PD_UMA 			= 0x07,		// RTK PD 5456H,	CPU 28W/15W,(1 Fan),	UMA,		w/ 65W/45W adapter, 0PDIX.
	MTL_CPU_CC_LOGIC_UMA 		= 0x08,		// CC logic 25810,	CPU 28W/15W,(1 Fan),	UMA,		w/ 65W/45W adapter, 0PDIX.
	ADLN_CPU_6W_RTK_PD_UMA 		= 0x11,		// RTK PD 5456H,    CPU 6W,     (1 Fan),	UMA,        w/ 45W adapter,     0PDL.
	ADLN_CPU_6W_CC_LOGIC_UMA 	= 0x12,		// CC logic 25810,  CPU 6W,     (1 Fan),	UMA,        w/ 45W adapter,     0PDL.
	ADLN_CPU_15W_RTK_PD_UMA 	= 0x13, 	// RTK PD 5456H,    CPU 15W,    (1 Fan),	UMA,        w/ 45W adapter,     0PDL.
	ADLN_CPU_15W_CC_LOGIC_UMA	= 0x14,		// CC logic 25810,  CPU 15W,    (1 Fan),	UMA,        w/ 45W adapter,     0PDL.
	JSL_CPU_6W_RTK_PD_UMA 		= 0x15,		// RTK PD 5456H,    CPU 6W,     (Fanless),	UMA,        W/ 45W adapter,     0PDK. (Project drop)

	GPU_ID1_NV_GN21_X4          = 0x81,
	GPU_ID2_NV_GN21_X2          = 0x82,
	GPU_ID3_NV_GN20P0_R_K2      = 0x83,
	GPU_ID5_NV_GN20_S7_B_HPT    = 0x85,
	NO_SUPPORT_UPDATE 			= 0xFF,
} eModelID;

extern UINT16 SetupHwVcLimit(void);
extern UINT16 SetupHwVcLimitFactory(void);
extern UINT8 GetGpuIdToDxState(void);
extern UINT8 GetIec62368ValidProject(void);
extern UINT8 GetValidBatOcpMode(void);
#if (PLATFORM_ID == AMD_PLATFORM)
	extern UINT8 GetStmLimitIndex(void);
#else
	extern void WABoardIdOverWrite(void);
#endif
#endif
