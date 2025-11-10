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
	APU_KRK_TI_PD_GN21					= 0x80,		// TI PD 66993,    	CPU 54W,    (2 Fan),	GN21,        w/ 230W adapter,   G3TP.
	APU_KRK_STX_TI_PD_GN22				= 0x81,		// TI PD 66993,    	CPU 54W,    (2 Fan),	GN22,        w/ 230W adapter,   G3TP.
	APU_GRG_TI_PD_GN22					= 0x82,		// TI PD 66993,    	CPU 54W,    (2 Fan),	GN22,        w/ 230W adapter,   G3WP.
	APU_GRG_TI_PD_GN22_200W				= 0x83,		// TI PD 66993,    	CPU 54W,    (2 Fan),	GN22,        w/ 200W adapter,   G3WP.
	APU_DR_TI_PD_GN22					= 0x84,		// TI PD 66993,    	CPU 54W,    (2 Fan),	GN22,        w/ 280W adapter,   G3WR.
	APU_FR_TI_PD_GN22					= 0x85,		// TI PD 66993,    	CPU 54W,    (2 Fan),	GN22,        w/ 280W adapter,   G3WQ.
	APU_GRG_TI_PD_UMA_45W				= 0x88,		// TI PD 66994,    	CPU 15W,    (1 Fan),	UMA,         w/ 45W adapter,   	0PEL.
	APU_GRG_TI_PD_UMA_65W				= 0x89,		// TI PD 66994,    	CPU 15W,    (1 Fan),	UMA,         w/ 65W adapter,   	0PE.
	APU_GRG_TI_PD_UMA_100W				= 0x8A,		// TI PD 66994,    	CPU 45W,    (2 Fan),	UMA,         w/ 100W adapter,   0PEM.
	APU_RMB_RTK_PD_UMA_45W				= 0x8B,		// RTS54566H,    	CPU 15W,    (1 Fan),	UMA,         w/ 45W adapter,   	0PE.
	APU_RMB_RTK_PD_UMA_65W				= 0x8C,		// RTS54566H,    	CPU 15W,    (1 Fan),	UMA,         w/ 65W adapter,   	0PE.
	APU_RMB_RTK_PD_UMA_100W				= 0x8D,		// RTS54566H,    	CPU 45W,    (2 Fan),	UMA,         w/ 100W adapter,   0PE.
	APU_KRK_RTK_PD_OPP					= 0x90,		// RTS54566H,    	CPU 54W,    (2 Fan),	UMA,         w/ 45W adapter,   	0PDF.
	APU_KRK2_RTK_PD_OPP					= 0x91,		// RTS54566H,    	CPU 54W,    (2 Fan),	UMA,         w/ 45W adapter,   	0PDF.

	NO_SUPPORT_UPDATE 					= 0xFF,
} eModelID;

/*
 * Ex: _Peak, 20ms*3= 60msec then trigger OCP.
 * normal is 20ms *16=320msec then trigger.
 */
#define DC3648_Peak         	84
#define DC3648              	58
#define DC3648_R            	52
#define DC8810_Peak         	156
#define DC8810              	126
#define DC8810_R            	120

/*
 * Fan Always on RPM
 */
#define Fan1AlwaysOnSpeed		1900	/* Fan 1 Set always on when HPCC exist */
#define Fan2AlwaysOnSpeed	   	1600	/* Fan 2 Set always on when HPCC exist */

/*
 * CPU setting
 */
#define APU_TjMax				100		/* the tjmax of APU */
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
 * TM6 Fan Override
 */
#define T_FAN_OVERRIDE_ON_TEMP_15W_17Inch		68
#define T_FAN_OVERRIDE_OFF_TEMP_15W_17Inch		58
#define T_FAN_OVERRIDE_ON_TEMP_15W_16Inch		70
#define T_FAN_OVERRIDE_OFF_TEMP_15W_16Inch		50
#define T_FAN_OVERRIDE_ON_TEMP_45W				68
#define T_FAN_OVERRIDE_OFF_TEMP_45W				55

/*
 * TM6 CPU PROCHOT : Local Temperature Trigger Value in Lid Close
 */
#define TLOCAL_PROCHOT_ON_15W_17Inch		70
#define TLOCAL_PROCHOT_OFF_15W_17Inch		60
#define TLOCAL_PROCHOT_ON_15W_16Inch		73
#define TLOCAL_PROCHOT_OFF_15W_16Inch		50
#define TLOCAL_PROCHOT_ON_45W				73
#define TLOCAL_PROCHOT_OFF_45W				55

/*
 * TM6 Hiberantion : Local Temperature over limit and timeout
 */
#define TLOCAL_HOT_S4_15W_17Inch_InBag		73
#define TLOCAL_HOT_S4_15W_17Inch			78
#define TLOCAL_HOT_S4_15W_16Inch_InBag		75
#define TLOCAL_HOT_S4_15W_16Inch			80
#define TLOCAL_HOT_S4_45W_InBag				75
#define TLOCAL_HOT_S4_45W					80
#define TIME_LOCAL_HOT_S4_15W_17Inch_InBag	10
#define TIME_LOCAL_HOT_S4_15W_16Inch_InBag	10
#define TIME_LOCAL_HOT_S4_45W				10

#define K_AC_DC_PROCHOT_TIME		10		/* unit is 100ms */

/*
 * TM6 EC Shutdown : Local Temperature over limit
 */
#define TLOCAL_LID_CLOSE_SHUTDOWN_17Inch 		75
#define TLOCAL_LID_CLOSE_SHUTDOWN_16Inch 		76
#define TLOCAL_LID_CLOSE_SHUTDOWN_45W			76
#define TIME_LOCAL_SHUTDOWN						0

/*
 * EC Fanlock Hiberantion : Fanlock Hiberantion timeout
 */
#if (PROJECT_PLATFORM == OPP_0B3_HPT)
	#define	Fanlock_S4_Temp_15W_17Inch		44
	#define	Fanlock_S4_Time_15W_17Inch		180
	#define	Fanlock_S4_Temp_15W_16Inch		43
	#define	Fanlock_S4_Time_15W_16Inch		180
	#define	Fanlock_S4_Temp_45W				47
	#define	Fanlock_S4_Time_45W				180
#else
	#define	Fanlock_S4_Temp_15W_17Inch		44
	#define	Fanlock_S4_Time_15W_17Inch		180
	#define	Fanlock_S4_Temp_15W_16Inch		43
	#define	Fanlock_S4_Time_15W_16Inch		180
	#define	Fanlock_S4_Temp_45W				42
	#define	Fanlock_S4_Time_45W				180
#endif


/*
 * TM5 (62368) : CPU power limit 10W
 */
#define TM5_POWER_LIMIT_ON_15W_17Inch		58
#define TM5_POWER_LIMIT_OFF_15W_17Inch		45
#define TM5_POWER_LIMIT_ON_15W_16Inch		58
#define TM5_POWER_LIMIT_OFF_15W_16Inch		50
#define TM5_POWER_LIMIT_ON_45W				65
#define TM5_POWER_LIMIT_OFF_45W				50

/*
 * TM5 (62368) : CPU Prochot
 */
#define TM5_PROCHOT_ON_15W_17Inch		62
#define TM5_PROCHOT_OFF_15W_17Inch		51
#define TM5_PROCHOT_ON_15W_16Inch		62
#define TM5_PROCHOT_OFF_15W_16Inch		52
#define TM5_PROCHOT_ON_45W				67
#define TM5_PROCHOT_OFF_45W				51

/*
 * Over Current Protect time value define
 */

#define T_SYS_AC_OCP_PEAK			6		/* 6 * 5ms = 30 ms */
#define T_SYS_AC_OCP				32		/* 32 * 5ms = 160 ms */
#define T_SYS_AC_OCP_REL			200		/* 200 * 5ms = 1.0 sec */
#define T_SYS_DC_OCP_PEAK			8		/* 8 * 5ms = 40 ms */
#define T_SYS_DC_OCP				32		/* 32 * 5ms = 160 ms */
#define T_SYS_DC_OCP_REL			200		/* 200 * 5ms = 1.0 sec */


/*
 * HP battery level setting
 */
#define HP_Low_battery_level        13
#define HP_Reserve_battery_level    9
#define GET_CRITICAL_BATTERY_LEVEL() \
    ((u8SUITABLE_ADAPTER_ID == System_45W) ? 5 : \
     (u8SUITABLE_ADAPTER_ID == System_65W) ? 3 : \
     (u8SUITABLE_ADAPTER_ID == System_100W) ? 5 : 5)

#define HP_Critical_battery_level   GET_CRITICAL_BATTERY_LEVEL()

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
#define K_TYPEC_ADAPTER_MIN			(65*2)	/* 65W Type-Adapter*/

/*
 * Display Switch Hotkey
 */
#define Display_Switch_Key			0xAD	/* F1 (Display switch, need to modify by project) */

extern UINT16 SetupHwVcLimit(void);
extern UINT16 SetupHwVcLimitFactory(void);
extern UINT8 GetGpuIdToDxState(void);
extern UINT8 GetStmLimitIndex(void);
extern UINT8 GetIec62368ValidProject(void);
extern void HookSetBatOCPLimit(void);
#ifdef PLATFORM_OCP_SUPPORT
	extern void	HookPlatformOCPLimit(void);
#endif
#if (CONFIG_RICHTEK_RT3676)
	#define RT3676_FW_VERSION				0x0000


	extern UINT8 get_board_select_index(void);
	extern const struct board_pmic_fw_info_struct board_pmic_info[3];
	extern void HookRT_FW_Offset(void);
#endif
#endif
