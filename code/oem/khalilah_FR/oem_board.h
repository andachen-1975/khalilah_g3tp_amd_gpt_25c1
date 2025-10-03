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
	NULL_BOARDID                        = 0,
	APU_KRK_TI_PD_GN21                  = 0x80,     // TI PD 66993,     CPU 54W,    (2 Fan),    GN21,        w/ 230W adapter,   G3TP.
	APU_KRK_STX_TI_PD_GN22              = 0x81,     // TI PD 66993,     CPU 54W,    (2 Fan),    GN22,        w/ 230W adapter,   G3TP.
	APU_GRG_TI_PD_GN22                  = 0x82,     // TI PD 66993,     CPU 54W,    (2 Fan),    GN22,        w/ 230W adapter,   G3WP.
	APU_GRG_TI_PD_GN22_200W             = 0x83,     // TI PD 66993,     CPU 54W,    (2 Fan),    GN22,        w/ 200W adapter,   G3WP.
	APU_DR_TI_PD_GN22                   = 0x84,     // TI PD 66993,     CPU 54W,    (2 Fan),    GN22,        w/ 280W adapter,   G3WR.
	APU_FR_TI_PD_GN22                   = 0x85,     // TI PD 66993,     CPU 54W,    (2 Fan),    GN22,        w/ 280W adapter,   G3WQ.
	APU_GRG_TI_PD_UMA_45W               = 0x88,     // TI PD 66994,     CPU 15W,    (1 Fan),    UMA,         w/ 45W adapter,    0PEL.
	APU_GRG_TI_PD_UMA_65W               = 0x89,     // TI PD 66994,     CPU 15W,    (1 Fan),    UMA,         w/ 65W adapter,    0PE.
	APU_GRG_TI_PD_UMA_100W              = 0x8A,     // TI PD 66994,     CPU 45W,    (2 Fan),    UMA,         w/ 100W adapter,   0PEM.
	APU_RMB_RTK_PD_UMA_45W              = 0x8B,     // RTS54566H,       CPU 15W,    (1 Fan),    UMA,         w/ 45W adapter,    0PE.
	APU_RMB_RTK_PD_UMA_65W              = 0x8C,     // RTS54566H,       CPU 15W,    (1 Fan),    UMA,         w/ 65W adapter,    0PE.
	APU_RMB_RTK_PD_UMA_100W             = 0x8D,     // RTS54566H,       CPU 45W,    (2 Fan),    UMA,         w/ 100W adapter,   0PE.
	APU_KRK_RTK_PD_OPP                  = 0x90,     // RTS54566H,       CPU 54W,    (2 Fan),    UMA,         w/ 45W adapter,    0PDF.
	APU_KRK2_RTK_PD_OPP                 = 0x91,     // RTS54566H,       CPU 54W,    (2 Fan),    UMA,         w/ 45W adapter,    0PDF.
} eModelID;

/*
 * Ex: _Peak, 20ms*3= 60msec then trigger OCP.
 * normal is 20ms *16=320msec then trigger.
 */
#define DC4550_Peak				52
#define DC4550					48
#define DC4550_R				40

#define DC7170_Peak				65
#define DC7170					52
#define DC7170_R				44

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
#define CPUTooHotTimer_HOT  	75      /* debounce 75sec (time base is 1sec) */
#define CpuTooHotOffset     	10      /* Tjmax + CpuTooHotOffset = shutdown point (10'c) */
#define SysTooHot           	104     /* Local temperature too hot ( because doesn't enable) */
#define SysTooHotTimer     		40      /* debounce 40sec (time base is 1sec) */
#define SkipCPUTempCnt      	5

/*
 * Local Temperature setting
 */

/*
 * CPU PROCHOT : Local Temperature Trigger Value in Lid Close
 */
#define TLOCAL_PROCHOT_ON			72
#define TLOCAL_PROCHOT_OFF			68

/*
 * EC Shutdown : Local Temperature over limit and timeout in Lid Close
 */
#define TLOCAL_LID_CLOSE_SHUTDOWN	72
#define TIME_LOCAL_SHUTDOWN			300

/*
 * EC Hiberantion : Local Temperature over limit and timeout
 */
#define TLOCAL_HOT_S4        		82
#define TIME_LOCAL_HOT_S4			20

/*
 *
 */
#define T_FAN_OVERRIDE_ON_TEMP		82
#define T_FAN_OVERRIDE_OFF_TEMP		78

/*
 * OST IR Sensor K/D/O/KL values
 */
#define OST_IR_K_MSB        		0x00	// Modify this value by project
#define OST_IR_K_LSB        		0x60	// Modify this value by project
#define OST_IR_D_MSB        		0x86	// Modify this value by project
#define OST_IR_D_LSB        		0xD6	// Modify this value by project

#define OST_IR_O_MSB				0x01	// Modify this value by project
#define OST_IR_O_LSB				0x00	// Modify this value by project
#define OST_IR_KL_MSB				0x00	// Modify this value by project
#define OST_IR_KL_LSB				0x60	// Modify this value by project

/*
 * HP battery level setting
 */
#define HP_Low_battery_level        10
#define HP_Reserve_battery_level    8
#define HP_Critical_battery_level   5

#define K_AC_DC_PROCHOT_TIME		10		/* unit is 100ms */
#define K_AC_DC_PROCHOT_TIME_G3V	20		/* unit is 100ms */

/*
 * Over Current Protect time value define
 */
#define T_SYS_AC_OCP_PEAK			16		/* 16 * 5ms = 80 ms */
#define T_SYS_AC_OCP				64		/* 64 * 5ms = 320 ms */
#define T_SYS_AC_OCP_REL			200		/* 200 * 5ms = 1.0 sec */
#define T_SYS_DC_OCP_PEAK			16		/* 16 * 5ms = 80 ms */
#define T_SYS_DC_OCP_TSP			250		/* 250 * 5ms = 1.25 sec */
#define T_SYS_DC_OCP_REL_TSP		1000	/* 1000 * 5ms = 5.0 sec */
#define T_SYS_DC_OCP				64		/* 64 * 5ms = 320 ms */
#define T_SYS_DC_OCP_REL			400		/* 200 * 5ms = 1.0 sec */

/*
 * The project define of u8PMIC_MPS_Id
 */
#define K_BOARD_ID_G3V				0
#define K_BOARD_ID_G3TP				1
#define K_BOARD_ID_G3TQ				2

/*
 * UCSI battery charging message
 */
#define K_SHIP_ADP_POWER_280            (140*2)
#define K_SLOW_ADP_POWER_280            (90*2)  
#define K_SHIP_ADP_POWER_230            (140*2)
#define K_SLOW_ADP_POWER_230            (65*2)  


/*
 * setup minimun type-c adapter for charging
 */
#define K_TYPEC_ADAPTER_MIN			(90*2)	/* 65W Type-Adapter*/

/*
 * Display Switch Hotkey
 */
#define Display_Switch_Key			0xB4	/* F8 (Display switch, need to modify by project) */

extern UINT16 SetupHwVcLimit(void);
extern UINT16 SetupHwVcLimitFactory(void);
extern UINT8 GetGpuIdToDxState(void);
extern UINT8 GetStmLimitIndex(void);
extern UINT8 GetIec62368ValidProject(void);
extern void HookSetBatOCPLimit(void);

#endif
