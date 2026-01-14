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
	NULL_BOARDID,
	PTL_H_15W_TI_UMA		= 0x01,
	PTL_H_15W_RTK_UMA		= 0x02,
	PTL_H_35W_TI_UMA		= 0x03,
	PTL_H_35W_RTK_UMA		= 0x04,
	PTL_H_45W_TI_UMA		= 0x05,
	PTL_H_45W_RTK_UMA		= 0x06,

	RPL_U_15W_TI_UMA		= 0x11,
	RPL_U_15W_RTK_UMA		= 0x12,
	RPL_H_35W_TI_UMA		= 0x13,
	RPL_H_35W_RTK_UMA		= 0x14,
	RPL_H_45W_TI_UMA		= 0x15,
	RPL_H_45W_RTK_UMA		= 0x16,

	TWL_N_9W_TI_UMA			= 0x21,
	TWL_N_9W_RTK_UMA		= 0x22,
	TWL_N_15W_TI_UMA		= 0x23,
	TWL_N_15W_RTK_UMA		= 0x24,

	ARL_U_15W_TI_UMA		= 0x31,
	ARL_U_15W_RTK_UMA		= 0x32,
	ARL_H_35W_TI_UMA		= 0x33,
	ARL_H_35W_RTK_UMA		= 0x34,
	ARL_H_45W_TI_UMA		= 0x35,
	ARL_H_45W_RTK_UMA		= 0x36,

	WCL_U_15W_TI_UMA		= 0x41,
	WCL_U_15W_RTK_UMA		= 0x42,
	WCL_U_35W_TI_UMA		= 0x43,
	WCL_U_35W_RTK_UMA		= 0x44,
	WCL_U_45W_TI_UMA		= 0x45,
	WCL_U_45W_RTK_UMA		= 0x46,

	//GPU_ID1_NV_GN21_X4          = 0x81,
	//GPU_ID2_NV_GN21_X2          = 0x82,
	//GPU_ID3_NV_GN20P0_R_K2      = 0x83,
	//
	//GPU_ID5_NV_GN20_S7_B_HPT    = 0x85,
	//NO_SUPPORT_UPDATE 			= 0xFF,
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
#define Fan1AlwaysOnSpeed		1800	/* Fan 1 Set always on when HPCC exist */
#define Fan2AlwaysOnSpeed		1600	/* Fan 2 Set always on when HPCC exist */

/*
 * Fan Max RPM
 */
#define K_FAN1_MAX_SPEED				48
#define K_FAN2_MAX_SPEED				51

#define K_FAN1_MAX_SPEED_PTL_15W_16Inch	42
#define K_FAN2_MAX_SPEED_PTL_15W_16Inch	0
#define K_FAN1_MAX_SPEED_PTL_15W_17Inch	43
#define K_FAN2_MAX_SPEED_PTL_15W_17Inch	0

#define K_FAN1_MAX_SPEED_RPL_15W_16Inch	42
#define K_FAN2_MAX_SPEED_RPL_15W_16Inch	0
#define K_FAN1_MAX_SPEED_RPL_15W_17Inch	43
#define K_FAN2_MAX_SPEED_RPL_15W_17Inch	0

#define K_FAN1_MAX_SPEED_RPL_45W		48
#define K_FAN2_MAX_SPEED_RPL_45W		52

#define K_FAN1_MAX_SPEED_TWL_9W_16Inch	42
#define K_FAN2_MAX_SPEED_TWL_9W_16Inch	0
#define K_FAN1_MAX_SPEED_TWL_15W_16Inch	42
#define K_FAN2_MAX_SPEED_TWL_15W_16Inch	0

#define K_FAN1_MAX_SPEED_TWL_9W_17Inch	40
#define K_FAN2_MAX_SPEED_TWL_9W_17Inch	0
#define K_FAN1_MAX_SPEED_TWL_15W_17Inch	43
#define K_FAN2_MAX_SPEED_TWL_15W_17Inch	0

#define K_FAN1_MAX_SPEED_ARL_15W_16Inch	42
#define K_FAN2_MAX_SPEED_ARL_15W_16Inch	0
#define K_FAN1_MAX_SPEED_ARL_15W_17Inch	43
#define K_FAN2_MAX_SPEED_ARL_15W_17Inch	0

#define K_FAN1_MAX_SPEED_ARL_45W		48
#define K_FAN2_MAX_SPEED_ARL_45W		52

#define K_FAN1_MAX_SPEED_WCL_15W_16Inch	42
#define K_FAN2_MAX_SPEED_WCL_15W_16Inch	0
#define K_FAN1_MAX_SPEED_WCL_15W_17Inch	43
#define K_FAN2_MAX_SPEED_WCL_15W_17Inch	0
/*
 * TM6 Fan Override
 */
#define K_FAN1_OVERRIDE_SPEED			48
#define K_FAN2_OVERRIDE_SPEED			51

#define T_FAN_OVERRIDE_ON_TEMP_PTL_15W_16Inch	71
#define T_FAN_OVERRIDE_OFF_TEMP_PTL_15W_16Inch	66
#define T_FAN_OVERRIDE_ON_TEMP_PTL_15W_17Inch	71
#define T_FAN_OVERRIDE_OFF_TEMP_PTL_15W_17Inch	68

#define T_FAN_OVERRIDE_ON_TEMP_RPL_15W_16Inch	71
#define T_FAN_OVERRIDE_OFF_TEMP_RPL_15W_16Inch	66
#define T_FAN_OVERRIDE_ON_TEMP_RPL_15W_17Inch	71
#define T_FAN_OVERRIDE_OFF_TEMP_RPL_15W_17Inch	55

#define T_FAN_OVERRIDE_ON_TEMP_RPL_45W_16Inch	72
#define T_FAN_OVERRIDE_OFF_TEMP_RPL_45W_16Inch	55

#define T_FAN_OVERRIDE_ON_TEMP_TWL_9W_16Inch	71
#define T_FAN_OVERRIDE_OFF_TEMP_TWL_9W_16Inch	66
#define T_FAN_OVERRIDE_ON_TEMP_TWL_15W_16Inch	71
#define T_FAN_OVERRIDE_OFF_TEMP_TWL_15W_16Inch	66

#define T_FAN_OVERRIDE_ON_TEMP_TWL_9W_17Inch	71
#define T_FAN_OVERRIDE_OFF_TEMP_TWL_9W_17Inch	55
#define T_FAN_OVERRIDE_ON_TEMP_TWL_15W_17Inch	71
#define T_FAN_OVERRIDE_OFF_TEMP_TWL_15W_17Inch	55

#define T_FAN_OVERRIDE_ON_TEMP_ARL_15W_16Inch	69
#define T_FAN_OVERRIDE_OFF_TEMP_ARL_15W_16Inch	64
#define T_FAN_OVERRIDE_ON_TEMP_ARL_15W_17Inch	71
#define T_FAN_OVERRIDE_OFF_TEMP_ARL_15W_17Inch	55

#define T_FAN_OVERRIDE_ON_TEMP_ARL_45W_16Inch	72
#define T_FAN_OVERRIDE_OFF_TEMP_ARL_45W_16Inch	55

#define T_FAN_OVERRIDE_ON_TEMP_WCL_15W_16Inch	71
#define T_FAN_OVERRIDE_OFF_TEMP_WCL_15W_16Inch	66
#define T_FAN_OVERRIDE_ON_TEMP_WCL_15W_17Inch	69
#define T_FAN_OVERRIDE_OFF_TEMP_WCL_15W_17Inch	55
/* SVTP test define
 * performance mode : 46 DB
 * balance mode : 40 DB
 */
#define K_FAN1_BIOS_FLASH_SPEED			42
#define K_FAN2_BIOS_FLASH_SPEED			44

/*
 * CPU setting
 */
#define CpuTooHotTimer_LID  			300     /* debounce 300sec (time base is 1sec) */
#define CPUTooHotTimer_HOT  			10      /* debounce 10sec (time base is 1sec) */
#define CpuTooHotOffset     			10      /* Tjmax + CpuTooHotOffset = shutdown point (10'c) */
#define SysTooHot           			104     /* Local temperature too hot ( because doesn't enable) */
#define SysTooHotTimer     				40      /* debounce 40sec (time base is 1sec) */
#define SkipCPUTempCnt      			5

/*
 * Local Temperature setting
 */

/*
 * CPU PROCHOT : Local Temperature Trigger Value
 */
#define TLOCAL_PROCHOT_ON					72
#define TLOCAL_PROCHOT_OFF					68

#define TLOCAL_PROCHOT_ON_PTL_15W_16Inch	74
#define TLOCAL_PROCHOT_OFF_PTL_15W_16Inch	40
#define TLOCAL_PROCHOT_ON_PTL_15W_17Inch	71
#define TLOCAL_PROCHOT_OFF_PTL_15W_17Inch	60

#define TLOCAL_PROCHOT_ON_RPL_15W_16Inch	74
#define TLOCAL_PROCHOT_OFF_RPL_15W_16Inch	40
#define TLOCAL_PROCHOT_ON_RPL_15W_17Inch	71
#define TLOCAL_PROCHOT_OFF_RPL_15W_17Inch	55

#define TLOCAL_PROCHOT_ON_RPL_45W			74
#define TLOCAL_PROCHOT_OFF_RPL_45W			55

#define TLOCAL_PROCHOT_ON_TWL_9W_16Inch		74
#define TLOCAL_PROCHOT_OFF_TWL_9W_16Inch	40
#define TLOCAL_PROCHOT_ON_TWL_15W_16Inch	74
#define TLOCAL_PROCHOT_OFF_TWL_15W_16Inch	40

#define TLOCAL_PROCHOT_ON_TWL_9W_17Inch		71
#define TLOCAL_PROCHOT_OFF_TWL_9W_17Inch	55
#define TLOCAL_PROCHOT_ON_TWL_15W_17Inch	71
#define TLOCAL_PROCHOT_OFF_TWL_15W_17Inch	55

#define TLOCAL_PROCHOT_ON_ARL_15W_16Inch	74
#define TLOCAL_PROCHOT_OFF_ARL_15W_16Inch	40
#define TLOCAL_PROCHOT_ON_ARL_15W_17Inch	71
#define TLOCAL_PROCHOT_OFF_ARL_15W_17Inch	55

#define TLOCAL_PROCHOT_ON_ARL_45W			74
#define TLOCAL_PROCHOT_OFF_ARL_45W			55

#define TLOCAL_PROCHOT_ON_WCL_15W_16Inch	74
#define TLOCAL_PROCHOT_OFF_WCL_15W_16Inch	40
#define TLOCAL_PROCHOT_ON_WCL_15W_17Inch	69
#define TLOCAL_PROCHOT_OFF_WCL_15W_17Inch	55
/*
 * EC Shutdown : Local Temperature over limit and timeout
 */
#define TLOCAL_LID_CLOSE_SHUTDOWN					72
#define TIME_LOCAL_SHUTDOWN							300

#define TLOCAL_LID_CLOSE_SHUTDOWN_PTL_15W_16Inch	77
#define TIME_LOCAL_SHUTDOWN_PTL_15W_16Inch			0
#define TLOCAL_LID_CLOSE_SHUTDOWN_PTL_15W_17Inch	73
#define TIME_LOCAL_SHUTDOWN_PTL_15W_17Inch			0

#define TLOCAL_LID_CLOSE_SHUTDOWN_RPL_15W_16Inch	77
#define TIME_LOCAL_SHUTDOWN_RPL_15W_16Inch			0
#define TLOCAL_LID_CLOSE_SHUTDOWN_RPL_15W_17Inch	73
#define TIME_LOCAL_SHUTDOWN_RPL_15W_17Inch			0

#define TLOCAL_LID_CLOSE_SHUTDOWN_RPL_45W			77
#define TIME_LOCAL_SHUTDOWN_RPL_45W					0

#define TLOCAL_LID_CLOSE_SHUTDOWN_TWL_9W_16Inch		77
#define TIME_LOCAL_SHUTDOWN_TWL_9W_16Inch			0
#define TLOCAL_LID_CLOSE_SHUTDOWN_TWL_15W_16Inch	77
#define TIME_LOCAL_SHUTDOWN_TWL_15W_16Inch			0

#define TLOCAL_LID_CLOSE_SHUTDOWN_TWL_9W_17Inch		73
#define TIME_LOCAL_SHUTDOWN_TWL_9W_17Inch			0
#define TLOCAL_LID_CLOSE_SHUTDOWN_TWL_15W_17Inch	73
#define TIME_LOCAL_SHUTDOWN_TWL_15W_17Inch			0

#define TLOCAL_LID_CLOSE_SHUTDOWN_ARL_15W_16Inch	75
#define TIME_LOCAL_SHUTDOWN_ARL_15W_16Inch			0
#define TLOCAL_LID_CLOSE_SHUTDOWN_ARL_15W_17Inch	73
#define TIME_LOCAL_SHUTDOWN_ARL_15W_17Inch			0

#define TLOCAL_LID_CLOSE_SHUTDOWN_ARL_45W			77
#define TIME_LOCAL_SHUTDOWN_ARL_45W					0

#define TLOCAL_LID_CLOSE_SHUTDOWN_WCL_15W_16Inch	77
#define TIME_LOCAL_SHUTDOWN_WCL_15W_16Inch			0
#define TLOCAL_LID_CLOSE_SHUTDOWN_WCL_15W_17Inch	71
#define TIME_LOCAL_SHUTDOWN_WCL_15W_17Inch			0
/*
 * EC S4 : Local Temperature over limit and timeout
 */
#define TLOCAL_LID_CLOSE_S4_PTL_15W_16Inch			76
#define TIME_LOCAL_S4_PTL_15W_16Inch				10
#define TLOCAL_LID_CLOSE_S4_PTL_15W_17Inch			72
#define TIME_LOCAL_S4_PTL_15W_17Inch				10

#define TLOCAL_LID_CLOSE_S4_RPL_15W_16Inch			76
#define TIME_LOCAL_S4_RPL_15W_16Inch				10
#define TLOCAL_LID_CLOSE_S4_RPL_15W_17Inch			72
#define TIME_LOCAL_S4_RPL_15W_17Inch				10

#define TLOCAL_LID_CLOSE_S4_RPL_45W					75
#define TIME_LOCAL_S4_RPL_45W						10

#define TLOCAL_LID_CLOSE_S4_TWL_9W_16Inch			76
#define TIME_LOCAL_S4_TWL_9W_16Inch					10
#define TLOCAL_LID_CLOSE_S4_TWL_15W_16Inch			76
#define TIME_LOCAL_S4_TWL_15W_16Inch				10

#define TLOCAL_LID_CLOSE_S4_TWL_9W_17Inch			72
#define TIME_LOCAL_S4_TWL_9W_17Inch					10
#define TLOCAL_LID_CLOSE_S4_TWL_15W_17Inch			72
#define TIME_LOCAL_S4_TWL_15W_17Inch				10

#define TLOCAL_LID_CLOSE_S4_ARL_15W					74
#define TIME_LOCAL_S4_ARL_15W						10

#define TLOCAL_LID_CLOSE_S4_ARL_45W					75
#define TIME_LOCAL_S4_ARL_45W						10

#define TLOCAL_LID_CLOSE_S4_WCL_15W_16Inch			76
#define TIME_LOCAL_S4_WCL_15W_16Inch				10
#define TLOCAL_LID_CLOSE_S4_WCL_15W_17Inch			70
#define TIME_LOCAL_S4_WCL_15W_17Inch				10
/*
 * EC Hiberantion : Local Temperature over limit and timeout
 */
#define TLOCAL_HOT_S4						97
#define TIME_LOCAL_HOT_S4					10

#define TLOCAL_HOT_S4_PTL_15W_16Inch		82
#define TIME_LOCAL_HOT_S4_PTL_15W_16Inch	20
#define TLOCAL_HOT_S4_PTL_15W_17Inch		78
#define TIME_LOCAL_HOT_S4_PTL_15W_17Inch	20

#define TLOCAL_HOT_S4_RPL_15W_16Inch		82
#define TIME_LOCAL_HOT_S4_RPL_15W_16Inch	20
#define TLOCAL_HOT_S4_RPL_15W_17Inch		78
#define TIME_LOCAL_HOT_S4_RPL_15W_17Inch	20

#define TLOCAL_HOT_S4_RPL_45W				80
#define TIME_LOCAL_HOT_S4_RPL_45W			10

#define TLOCAL_HOT_S4_TWL_9W_16Inch			82
#define TIME_LOCAL_HOT_S4_TWL_9W_16Inch		20
#define TLOCAL_HOT_S4_TWL_15W_16Inch		82
#define TIME_LOCAL_HOT_S4_TWL_15W_16Inch	20

#define TLOCAL_HOT_S4_TWL_9W_17Inch			78
#define TIME_LOCAL_HOT_S4_TWL_9W_17Inch		20
#define TLOCAL_HOT_S4_TWL_15W_17Inch		78
#define TIME_LOCAL_HOT_S4_TWL_15W_17Inch	20

#define TLOCAL_HOT_S4_ARL_15W_16Inch		82
#define TIME_LOCAL_HOT_S4_ARL_15W_16Inch	20
#define TLOCAL_HOT_S4_ARL_15W_17Inch		78
#define TIME_LOCAL_HOT_S4_ARL_15W_17Inch	20

#define TLOCAL_HOT_S4_ARL_45W				80
#define TIME_LOCAL_HOT_S4_ARL_45W			10

#define TLOCAL_HOT_S4_WCL_15W_16Inch		82
#define TIME_LOCAL_HOT_S4_WCL_15W_16Inch	20
#define TLOCAL_HOT_S4_WCL_15W_17Inch		70
#define TIME_LOCAL_HOT_S4_WCL_15W_17Inch	10
/*
 * EC Fanlock Hiberantion : Fanlock Hiberantion timeout
 */
#define	Fanlock_S4_Temp_PTL_15W_16Inch		43
#define	Fanlock_S4_Time_PTL_15W_16Inch		180
#define	Fanlock_S4_Temp_PTL_15W_17Inch		46
#define	Fanlock_S4_Time_PTL_15W_17Inch		180

#define	Fanlock_S4_Temp_RPL_15W_16Inch		44
#define	Fanlock_S4_Time_RPL_15W_16Inch		180
#define	Fanlock_S4_Temp_RPL_15W_17Inch		46
#define	Fanlock_S4_Time_RPL_15W_17Inch		180

#define	Fanlock_S4_Temp_RPL_45W				47
#define	Fanlock_S4_Time_RPL_45W				180

#define	Fanlock_S4_Temp_TWL_9W_16Inch		47
#define	Fanlock_S4_Time_TWL_9W_16Inch		180
#define	Fanlock_S4_Temp_TWL_15W_16Inch		47
#define	Fanlock_S4_Time_TWL_15W_16Inch		180

#define	Fanlock_S4_Temp_TWL_9W_17Inch		46
#define	Fanlock_S4_Time_TWL_9W_17Inch		180
#define	Fanlock_S4_Temp_TWL_15W_17Inch		54
#define	Fanlock_S4_Time_TWL_15W_17Inch		180

#define	Fanlock_S4_Temp_ARL_15W				44
#define	Fanlock_S4_Time_ARL_15W				180
#define	Fanlock_S4_Temp_ARL_45W				47
#define	Fanlock_S4_Time_ARL_45W				180

#define	Fanlock_S4_Temp_WCL_15W_16Inch		44
#define	Fanlock_S4_Time_WCL_15W_16Inch		180
#define	Fanlock_S4_Temp_WCL_15W_17Inch		47
#define	Fanlock_S4_Time_WCL_15W_17Inch		180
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
#define HP_Reserve_battery_level    7
#define HP_Critical_battery_level   5
#if(PROJECT_PLATFORM == OB3_TWL)
	#define K_AC_DC_PROCHOT_TIME		0		/* unit is 100ms */
#else
	#define K_AC_DC_PROCHOT_TIME		20		/* unit is 100ms */
#endif
/*
 * Over Current Protect time value define
 */
#define T_SYS_AC_OCP_PEAK			6		/* 6 * 5ms = 30 ms */
#define T_SYS_AC_OCP				64		/* 64 * 5ms = 320 ms */
#define T_SYS_AC_OCP_REL			200		/* 200 * 5ms = 1.0 sec */
#define T_SYS_DC_OCP_PEAK			16		/* 16 * 5ms = 80 ms */
#define T_SYS_DC_OCP				64		/* 64 * 5ms = 320 ms */
#define T_SYS_DC_OCP_REL			200		/* 200 * 5ms = 1.0 sec */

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
extern void WABoardIdOverWrite(void);
extern UINT8 GetGpuIdToDxState(void);
extern UINT8 GetIec62368ValidProject(void);
extern void HookSetBatOCPLimit(void);
#ifdef PLATFORM_OCP_SUPPORT
	extern void	HookPlatformOCPLimit(void);
#endif
#endif
