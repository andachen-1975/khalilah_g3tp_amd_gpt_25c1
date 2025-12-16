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
	ARL_H_GN21_145W_4PHASE	= 0x01,
	ARL_H_GN22_100W			= 0x02,
	ARL_H_GN21_145W_5PHASE	= 0x03,
	ARL_H_GN22_145W_5PHASE	= 0x04,

	RPL_HR_GN22_145W		= 0x11,

	RPL_HXR_GN22_145W		= 0x21,


	RPL_HXR_GN22_26C1		= 0x31,
	ARL_HXR_GN22_26C1		= 0x41,
	PTL_H_GN22_26C1			= 0x51,
	//GPU_ID1_NV_GN21_X4          = 0x81,
	//GPU_ID2_NV_GN21_X2          = 0x82,
	//GPU_ID3_NV_GN20P0_R_K2      = 0x83,
	//
	//GPU_ID5_NV_GN20_S7_B_HPT    = 0x85,
	//NO_SUPPORT_UPDATE 			= 0xFF,
} eModelID;

#define LED_PWM_NCT				0x00
#define LED_PWM_TI				0x01
#define LED_PWM_NXP				0x02
/*
 * Ex: _Peak, 20ms*3= 60msec then trigger OCP.
 * normal is 20ms *16=320msec then trigger.
 */
#define DC4550_Peak				52
#define DC4550					48
#define DC4550_R				40

#define DC7170_Peak				65
#define DC7170					55
#define DC7170_R				47

#define DC7170_40P_Peak			65
#define DC7170_40P				48
#define DC7170_40P_R			40

/*
 * Fan Always on RPM
 */
#define Fan1AlwaysOnSpeed			18		/* Fan 1 Set always on when HPCC exist */
#define Fan2AlwaysOnSpeed			16		/* Fan 2 Set always on when HPCC exist */

/*
 * Fan Max RPM
 */
#define K_FAN1_MAX_SPEED			55
#define K_FAN2_MAX_SPEED			58

/*
 * TM6 Fan Override
 */
#define T_FAN_OVERRIDE_ON_TEMP		82
#define T_FAN_OVERRIDE_OFF_TEMP		77

/* SVTP test define
 * performance mode : 46 DB
 * balance mode : 40 DB
 */
#define K_FAN1_BIOS_FLASH_SPEED		40		/* 46 DB */
#define K_FAN2_BIOS_FLASH_SPEED		43

/*
 * CPU setting
 */
#define CpuTooHotTimer_LID  		300     /* debounce 300sec (time base is 1sec) */
#define CPUTooHotTimer_HOT  		75      /* debounce 75sec (time base is 1sec) */
#define CpuTooHotOffset     		10      /* Tjmax + CpuTooHotOffset = shutdown point (10'c) */
#define SysTooHot           		104     /* Local temperature too hot ( because doesn't enable) */
#define SysTooHotTimer     			40      /* debounce 40sec (time base is 1sec) */
#define SkipCPUTempCnt      		5

/*
 * Local Temperature setting
 */

/*
 * CPU PROCHOT : Local Temperature Trigger Value
 */
#define TLOCAL_PROCHOT_ON			72
#define TLOCAL_PROCHOT_OFF			68

/*
 * EC Shutdown : Local Temperature over limit and timeout
 */
#define TLOCAL_LID_CLOSE_SHUTDOWN	72
#define TIME_LOCAL_SHUTDOWN			300

/*
 * EC Hiberantion : Local Temperature over limit and timeout
 */
#define TLOCAL_HOT_S4             	97
#define TIME_LOCAL_HOT_S4			20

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
#define HP_Low_battery_level        8
#define HP_Reserve_battery_level    6
#define HP_Critical_battery_level   3

#define K_AC_DC_PROCHOT_TIME		20		/* unit is 100ms */

/*
 * Over Current Protect time value define
 */
#define T_SYS_AC_OCP_PEAK			8		/* 8 * 10ms = 80 ms */
#define T_SYS_AC_OCP				32		/* 32 * 10ms = 320 ms */
#define T_SYS_AC_OCP_REL			100		/* 100 * 10ms = 1.0 sec */
#define T_SYS_DC_OCP_PEAK			8		/* 8 * 10ms = 80 ms */
#define T_SYS_DC_OCP				32		/* 32 * 10ms = 320 ms */
#define T_SYS_DC_OCP_REL			100		/* 100 * 10ms = 1.0 sec */

/*
 * UCSI battery charging message
 */
#define K_SHIP_ADP_POWER_280		(140*2)
#define K_SLOW_ADP_POWER_280		(65*2)
#define K_SHIP_ADP_POWER_230		(140*2)
#define K_SLOW_ADP_POWER_230		(65*2)

/*
 * setup minimun type-c adapter for charging
 */
#define K_TYPEC_ADAPTER_MIN			(65*2)	/* 65W Type-Adapter*/

/*
 * Display Switch Hotkey
 */
#define Display_Switch_Key			0xB4	/* F8 (Display switch, need to modify by project) */

extern UINT16 SetupHwVcLimit(void);
extern UINT16 SetupHwVcLimitFactory(void);
extern void WABoardIdOverWrite(void);
extern UINT8 GetGpuIdToDxState(void);
extern UINT8 GetIec62368ValidProject(void);
extern void HookSetBatOCPLimit(void);

#if (CONFIG_RICHTEK_RT3638) || (CONFIG_RICHTEK_RT3645)
	extern UINT8 get_board_select_index(void);
	extern const struct board_pmic_fw_info_struct board_pmic_info[2];
	extern void RT_GET_CRC_FW_VER(void);
#endif
#endif
