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

	NO_SUPPORT_UPDATE 			= 0xFF,
} eModelID;

/*
 * Ex: _Peak, 20ms*3= 60msec then trigger OCP.
 * normal is 20ms *16=320msec then trigger.
 */
#define DC3648_Peak         	169
#define DC3648              	117
#define DC3648_R            	111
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
#define TLOCAL_PROCHOT_ON			72
#define TLOCAL_PROCHOT_OFF			70

/*
 * EC Shutdown : Local Temperature over limit and timeout
 */
#define TLOCAL_LID_CLOSE_SHUTDOWN	74
#define TIME_LOCAL_SHUTDOWN			10

/*
 * EC Hiberantion : Local Temperature over limit and timeout
 */
#define TLOCAL_HOT_S4             	97
#define TIME_LOCAL_HOT_S4			20

/*
 * OST IR Sensor K/D/O/KL values
 */
#define OST_IR_K_MSB        		0x00	// Modify this value by project
#define OST_IR_K_LSB        		0x80	// Modify this value by project
#define OST_IR_D_MSB        		0x81	// Modify this value by project
#define OST_IR_D_LSB        		0x2C	// Modify this value by project

#define OST_IR_O_MSB				0x01	// Modify this value by project
#define OST_IR_O_LSB				0x00	// Modify this value by project
#define OST_IR_KL_MSB				0x00	// Modify this value by project
#define OST_IR_KL_LSB				0x60	// Modify this value by project

#define K_AC_DC_PROCHOT_TIME		20		/* unit is 100ms */

/*
 * HP battery level setting
 */
#define HP_Low_battery_level        8
#define HP_Reserve_battery_level    6
#define HP_Critical_battery_level   3

/*
 * Over Current Protect time value define
 */
#define T_SYS_AC_OCP_PEAK			16		/* 16 * 5ms = 80 ms */
#define T_SYS_AC_OCP				64		/* 64 * 5ms = 320 ms */
#define T_SYS_AC_OCP_REL			200		/* 200 * 5ms = 1.0 sec */
#define T_SYS_DC_OCP_PEAK			16		/* 16 * 5ms = 80 ms */
#define T_SYS_DC_OCP				64		/* 64 * 5ms = 320 ms */
#define T_SYS_DC_OCP_REL			200		/* 200 * 5ms = 1.0 sec */

/*
 * setup minimun type-c adapter for charging
 */
#define K_TYPEC_ADAPTER_MIN			(65*2)	/* 65W Type-Adapter*/

/*
 * Display Switch Hotkey
 */
#define Display_Switch_Key			0xAD	/* F1 (Display switch, need to modify by project) */

extern UINT16 SetupHwVcLimit(void);
extern UINT16 SetupHwVcLimitFactory(void);
extern UINT8 GetGpuIdToDxState(void);
extern UINT8 GetIec62368ValidProject(void);
extern void HookSetBatOCPLimit(void);
#if (PLATFORM_ID == AMD_PLATFORM)
	extern UINT8 GetStmLimitIndex(void);
#else
	extern void WABoardIdOverWrite(void);
#endif
#endif
