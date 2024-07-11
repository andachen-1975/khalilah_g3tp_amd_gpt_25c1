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

	KR_CPU_TI_PD_GN21			= 0x20,		// TI PD 66993,    	CPU 54W,    (2 Fan),	GN21,        w/ 200W adapter,   G3TP.
	STX_CPU_TI_PD_GN22			= 0x21,		// TI PD 66993,    	CPU 54W,    (2 Fan),	GN22,        w/ 200W adapter,   G3TR.
	KR_CPU_TI_PD_GN22			= 0x22,		// TI PD 66993,    	CPU 54W,    (2 Fan),	GN22,        w/ 200W adapter,   G3TQ.

	GPU_ID1_NV_GN21_X4          = 0x81,
	GPU_ID2_NV_GN21_X2          = 0x82,
	GPU_ID3_NV_GN20P0_R_K2      = 0x83,
	GPU_ID5_NV_GN20_S7_B_HPT    = 0x85,
	NO_SUPPORT_UPDATE 			= 0xFF,
} eModelID;

/*
 * Ex: _Peak, 20ms*3= 60msec then trigger OCP.
 * normal is 20ms *16=320msec then trigger.
 */
#define DC4550_Peak			52
#define DC4550				48
#define DC4550_R			40

#define DC7170_Peak			65
#define DC7170				53
#define DC7170_R			45

/*
 * Fan Always on RPM
 */
#define Fan1AlwaysOnSpeed		2100	/* Fan 1 Set always on when HPCC exist */
#define Fan2AlwaysOnSpeed	   	0		/* Fan 2 Set always on when HPCC exist */

/*
 * CPU setting
 */
#define CpuTooHotTimer_LID  	300     /* debounce 300sec (time base is 1sec) */
#define CPUTooHotTimer_HOT  	75      /* debounce 75sec (time base is 1sec) */
#define CpuTooHotOffset     	10      /* Tjmax + CpuTooHotOffset = shutdown point (10'c) */
#define SysTooHot           	104     /* Local temperature too hot ( because doesn't enable) */
#define SysTooHotTimer     		40      /* debounce 40sec (time base is 1sec) */
#define SkipCPUTempCnt      	5

/*
 * Local Temperature setting
 */

/*
 * CPU PROCHOT : Local Temperature Trigger Value
 */
#define TLOCAL_PROCHOT_ON				72
#define TLOCAL_PROCHOT_OFF				70

/*
 * EC Shutdown : Local Temperature over limit and timeout
 */
#define TLOCAL_LID_CLOSE_SHUTDOWN       74
#define TIME_LOCAL_SHUTDOWN				10

/*
 * EC Hiberantion : Local Temperature over limit and timeout
 */
#define TLOCAL_HOT_S4             		97
#define TIME_LOCAL_HOT_S4				20

/*
 * HP battery level setting
 */
#define HP_Low_battery_level        	8
#define HP_Reserve_battery_level    	6
#define HP_Critical_battery_level   	3


extern UINT16 SetupHwVcLimit(void);
extern UINT16 SetupHwVcLimitFactory(void);
extern UINT8 GetGpuIdToDxState(void);
extern UINT8 GetStmLimitIndex(void);
extern UINT8 GetIec62368ValidProject(void);
extern void HookSetBatOCPLimit(void);

#endif
