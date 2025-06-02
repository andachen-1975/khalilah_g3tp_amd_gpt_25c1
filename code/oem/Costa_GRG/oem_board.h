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

#include "oem_project.h"

//*******************************************************************************
// Individual project defintion for EC RAM public portion
//*******************************************************************************
// extern UINT8   Platform_MISC1      ; // (SHQRAM + 0x027); refer to eBoardID
typedef enum
{
	NULL_BOARDID	 					= 0,
	APU_KRK_TI_PD_GN21					= 0x80,		// TI PD 66993,    	CPU 54W,    (2 Fan),	GN21,        w/ 200W adapter,   G3TP.
	APU_KRK_STX_TI_PD_GN22				= 0x81,		// TI PD 66993,    	CPU 54W,    (2 Fan),	GN21,        w/ 200W adapter,   G3TP.
	APU_GRG_STX_TI_PD_GN22				= 0x82,		// TI PD 66993,    	CPU 54W,    (2 Fan),	GN21,        w/ 200W adapter,   G3TP.
	APU_GRG_TI_PD_UMA_45W				= 0x88,		// TI PD 66994,    	CPU 54W,    (1 Fan),	GN21,        w/ 200W adapter,   G3TP.
	APU_GRG_TI_PD_UMA_65W				= 0x89,		// TI PD 66994,    	CPU 54W,    (1 Fan),	GN21,        w/ 200W adapter,   G3TP.
	APU_GRG_TI_PD_UMA_100W				= 0x8A,		// TI PD 66994,    	CPU 54W,    (2 Fan),	GN21,        w/ 200W adapter,   G3TP.
	APU_RMB_RTK_PD_UMA_45W				= 0x8B,		// RTS54566H,    	CPU 54W,    (1 Fan),	GN21,        w/ 200W adapter,   G3TP.
	APU_RMB_RTK_PD_UMA_65W				= 0x8C,		// RTS54566H,    	CPU 54W,    (1 Fan),	GN21,        w/ 200W adapter,   G3TP.
	APU_RMB_RTK_PD_UMA_100W				= 0x8D,		// RTS54566H,    	CPU 54W,    (2 Fan),	GN21,        w/ 200W adapter,   G3TP.
	APU_KRK_RTK_PD_OPP					= 0x90,		// RTS54566H,    	CPU 54W,    (2 Fan),	GN21,        w/ 45W adapter,   	0PDF.
	APU_KRK2_RTK_PD_OPP					= 0x91,		// RTS54566H,    	CPU 54W,    (2 Fan),	GN21,        w/ 45W adapter,   	0PDF.

	NO_SUPPORT_UPDATE 					= 0xFF,
} eModelID;

/*
 * Ex: _Peak, 20ms*3= 60msec then trigger OCP.
 * normal is 20ms *16=320msec then trigger.
 */
#define DC3648_Peak         	67
#define DC3648              	58
#define DC3648_R            	52
#define DC8810_Peak         	134
#define DC8810              	126
#define DC8810_R            	120
#define DC3648_DIS_Peak     	169
#define DC3648_DIS          	137
#define DC3648_DIS_R        	131
#define DC5100_NM1_Peak     	116
#define DC5100_NM1          	110
#define DC5100_NM1_R        	106
#define DC2550_NM1_Peak     	62
#define DC2550_NM1          	60
#define DC2550_NM1_R        	(DC2550_NM1-BatOCP_ReleaseConstant)
#define DC2800_Peak         	62
#define DC2800              	64
#define DC2800_R            	(DC2800-BatOCP_ReleaseConstant)
#define DC2900_Peak         	74
#define DC2900              	67
#define DC2900_R            	(DC2900-BatOCP_ReleaseConstant)
#define DC3635_Peak         	38
#define DC3635              	31
#define DC3635_R            	(DC3635-6)
#define DC3620_Peak         	38
#define DC3620              	31
#define DC3620_R            	(DC3620-6)
#define DC3615_Peak         	38
#define DC3615              	31
#define DC3615_R            	(DC3615-6)
#define DC4400_Peak         	85      //
#define DC4400              	77      //
#define DC4400_R            	(DC4400-BatOCP_ReleaseConstant)
#define DC5100_Peak         	119
#define DC5100              	109
#define DC5100_R            	(DC5100-BatOCP_ReleaseConstant)
#define DC5600_Peak         	131
#define DC5600              	119
#define DC5600_R            	(DC5600-BatOCP_ReleaseConstant)
#define DC8400_Peak        		103
#define DC8400              	131
#define DC8400_R            	119
#define Y0MDC5680_Peak      	85
#define Y0MDC5680           	79
#define Y0MDC5680_R         	(Y0MDC5680-BatOCP_ReleaseConstant)
#define DC6860_Peak         	55
#define DC6860              	47
#define DC6860_R            	(DC6860-BatOCP_ReleaseConstant)
#define DC7280_Peak         	68
#define DC7280              	56
#define DC7280_R            	(DC7280-BatOCP_ReleaseConstant)
#define DC3750_Peak         	46
#define DC3750              	32
#define DC3750_R            	(DC3750-BatOCP_ReleaseConstant)
#define DC3454_Peak         	56
#define DC3454              	41
#define DC3454_R            	(DC3454-BatOCP_ReleaseConstant)
#define DC3990_Peak         	74
#define DC3990              	48
#define DC3990_R            	(DC3990-BatOCP_ReleaseConstant)
#define DC5040_Peak         	164
#define DC5040              	103
#define DC5040_R            	(DC5040-BatOCP_ReleaseConstant)
#define DC4960_Peak         	68
#define DC4960              	61
#define DC4960_R            	(DC4960-BatOCP_ReleaseConstant)

/*
 * Fan Always on RPM
 */
#define Fan1AlwaysOnSpeed		1900	/* Fan 1 Set always on when HPCC exist */
#define Fan2AlwaysOnSpeed	   	1600	/* Fan 2 Set always on when HPCC exist */

/*
 * CPU setting
 */
#define APU_TjMax				105		/* the tjmax of APU */
#define CpuTooHotTimer_LID  	300     /* debounce 300sec (time base is 1sec) */
#define CPUTooHotTimer_HOT  	10      /* debounce 10sec (time base is 1sec) */
#define CpuTooHotOffset     	10      /* Tjmax + CpuTooHotOffset = shutdown point (10'c) */
#define SysTooHot           	104     /* Local temperature too hot ( because doesn't enable) */
#define SysTooHotTimer     		40      /* debounce 40sec (time base is 1sec) */
#define SkipCPUTempCnt      	5
#if (FanStallToS4)
	#define FanStallTemp           60
#endif
/*
 * Local Temperature setting
 */

/*
 * CPU PROCHOT : Local Temperature Trigger Value in Lid Close
 */
#define TLOCAL_PROCHOT_ON				73
#define TLOCAL_PROCHOT_OFF				69

/*
 * EC Shutdown : Local Temperature over limit and timeout in Lid Close
 */
#define TLOCAL_LID_CLOSE_SHUTDOWN       82
#define TIME_LOCAL_SHUTDOWN				300

/*
 * EC Hiberantion : Local Temperature over limit and timeout
 */
#define TLOCAL_HOT_S4             		80
#define TIME_LOCAL_HOT_S4				10

#define K_AC_DC_PROCHOT_TIME		20		/* unit is 100ms */

/*
 * Over Current Protect time value define
 */

#define T_SYS_AC_OCP_PEAK			8		/* 8 * 5ms = 40 ms */
#define T_SYS_AC_OCP				32		/* 32 * 5ms = 160 ms */
#define T_SYS_AC_OCP_REL			200		/* 200 * 5ms = 1.0 sec */
#define T_SYS_DC_OCP_PEAK			8		/* 8 * 5ms = 40 ms */
#define T_SYS_DC_OCP				32		/* 32 * 5ms = 160 ms */
#define T_SYS_DC_OCP_REL			200		/* 200 * 5ms = 1.0 sec */


/*
 * HP battery level setting
 */
#define HP_Low_battery_level        12
#define HP_Reserve_battery_level    10
#define HP_Critical_battery_level   7

/*
 * setup minimun type-c adapter for charging
 */
#define K_TYPEC_ADAPTER_MIN			(65*2)	/* 65W Type-Adapter*/

extern UINT16 SetupHwVcLimit(void);
extern UINT16 SetupHwVcLimitFactory(void);
extern UINT8 GetGpuIdToDxState(void);
extern UINT8 GetStmLimitIndex(void);
extern UINT8 GetIec62368ValidProject(void);
extern void HookSetBatOCPLimit(void);

#endif
