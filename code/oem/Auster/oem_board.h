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
	AMD_HPT_1_2		= 0x01,
	AMD_GPT_1_2		= 0x02,
	AMD_GPT_3		= 0x03,
	//AMD_HPT_UMA		= 0x03,
	//AMD_HPT_UMA		= 0x04,

	//NO_SUPPORT_UPDATE 			= 0xFF,
} eModelID;

#define BIOS_AMD_GPT_1		0x01
#define BIOS_AMD_GPT_2		0x02

#define BIOS_AMD_HPT_1_R5	0x01
#define BIOS_AMD_HPT_1_R7	0x02

/*
 * Ex: _Peak, 20ms*3= 60msec then trigger OCP.
 * normal is 20ms *16=320msec then trigger.
 */
#define DC8810_Peak				78	// G7KA:78=11.4A G7KP:71=10.45A
#define DC8810					63	// 63=9.23A
#define DC8810_R				57

#define DC4550_Peak				66
#define DC4550					51
#define DC4550_R				45

#define DC7170_Peak				88
#define DC7170					56
#define DC7170_R				50

/*
 * Fan Always on RPM
 */
#define Fan1AlwaysOnSpeed		2200	/* Fan 1 Set always on when HPCC exist */
#define Fan2AlwaysOnSpeed	   	0		/* Fan 2 Set always on when HPCC exist */

/*
 * CPU setting
 */
#define APU_TjMax				100		/* the tjmax of APU */
#define CpuTooHotTimer_LID  	300     /* debounce 300sec (time base is 1sec) */
#define CPUTooHotTimer_HOT  	40      /* debounce 75sec (time base is 1sec) */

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
#define TLOCAL_LID_CLOSE_SHUTDOWN	85
#define TIME_LOCAL_SHUTDOWN			100



#define Local_Hot_wLID_HPT					85		// 82C, LID close mode.
#define Local_HOT_C_HPT						86		// 83C, LID open to clamshell mode
#define Local_HOT_Shutdown_HPT				90		// 90C, Count 100's to shutdown

#define Local_Hot_wLID_GPT					85		// 82C, LID close mode.
#define Local_HOT_C_GPT						86		// 83C, LID open to clamshell mode
#define Local_HOT_Shutdown_GPT				90		// 90C, Count 100's to shutdown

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

/*
 * HP battery level setting
 */
#define HP_Low_battery_level        8
#define HP_Reserve_battery_level    6
#define HP_Critical_battery_level   3

#define K_AC_DC_PROCHOT_TIME		20		/* unit is 100ms */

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
#define K_TYPEC_ADAPTER_MIN			(45*2)	/* 65W Type-Adapter*/

/*
 * Display Switch Hotkey
 */
#define Display_Switch_Key			0xAD	/* F1 (Display switch, need to modify by project) */

/*
 * Over Current Protect time value define
 */
#define T_SYS_AC_OCP_PEAK			AC_OCP_Peak_times
#define T_SYS_AC_OCP				AC_OCP_times
#define T_SYS_AC_OCP_REL			AC_OCP_R_times
#define T_SYS_DC_OCP_PEAK			BAT_OCP_Peak_times
#define T_SYS_DC_OCP				BAT_OCP_times
#define T_SYS_DC_OCP_REL			BAT_OCP_R_times


extern UINT16 SetupHwVcLimit(void);
extern UINT16 SetupHwVcLimitFactory(void);
extern void WABoardIdOverWrite(void);
extern UINT8 GetGpuIdToDxState(void);
extern UINT8 GetIec62368ValidProject(void);
extern void HookSetBatOCPLimit(void);

#if (PLATFORM_ID == AMD_PLATFORM)
	extern UINT8 GetStmLimitIndex(void);
#else
	extern void WABoardIdOverWrite(void);
#endif

#ifdef SUP_TP_DISABLE_ID
	extern void TP_DISABLE_ON(void);
	extern void TP_DISABLE_OFF(void);
	extern void INIT_TP_DISABLE_SET(void);
#endif

#endif
