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
#if (PROJECT_PLATFORM == Agusta_PTL_UMA)
	NULL_BOARDID,
	PTL_H_UMA_H444_4Xe	= 0x01,		// No use
	PTL_H_UMA_H204_2Xe	= 0x02,		// No use
	PTL_H_UMA_H444_10Xe	= 0x03,
	PTL_H_UMA_H12Xe		= 0x04,
	PTL_H_DIS			= 0x05,
	PTL_H_UMA_H484_4Xe	= 0x06,
	PTL_H_UMA_H404_4Xe	= 0x07,
#else
	NULL_BOARDID,
	PTL_H_UMA_H444_4Xe	= 0x01,
	PTL_H_UMA_H204_2Xe	= 0x02,
	PTL_H_UMA_H444_10Xe	= 0x03,
	PTL_H_UMA_H12Xe		= 0x04,
	PTL_H_DIS			= 0x05,
	PTL_H_UMA_H484_4Xe	= 0x06,
	PTL_H_UMA_H404_4Xe	= 0x07,
	//ARL_H_GN21_X4_145W	= 0x01,
	//ARL_H_GN21_X4_80W	= 0x02,

	//GPU_ID1_NV_GN21_X4          = 0x81,
	//GPU_ID2_NV_GN21_X2          = 0x82,
	//GPU_ID3_NV_GN20P0_R_K2      = 0x83,
	//
	//GPU_ID5_NV_GN20_S7_B_HPT    = 0x85,
	//NO_SUPPORT_UPDATE 			= 0xFF,
#endif
} eModelID;

/*
 * Ex: _Peak, 20ms*3= 60msec then trigger OCP.
 * normal is 20ms *16=320msec then trigger.
 */
#define DC8810_Peak				78
#define DC8810					63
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
#define Fan1AlwaysOnSpeed		1900	/* Fan 1 Set always on when HPCC exist */
#define Fan2AlwaysOnSpeed	   	0		/* Fan 2 Set always on when HPCC exist */

/*
 * CPU setting
 */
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
#define TIME_LOCAL_SHUTDOWN			30

#if (PROJECT_PLATFORM == ENVY_PTL_DIS)
	#define Local_Hot_wLID					77		// 80C, LID close mode.
	#define Local_HOT_C						77		// 85C, LID open to clamshell mode
	#define Local_Hot_wLID_DC				76		// 76C, LID close mode on DC mode.
	#define Local_HOT_Shutdown				80		// 80C, Count 100's to shutdown
#elif (PROJECT_PLATFORM == ENVY_PTL_UMA)
	#define Local_Hot_wLID					85		// 97C, LID close mode.
	#define Local_Hot_wLID_wHDMI			76		// 76C, LID close mode on DC mode.
	#define Local_HOT_C						85		// 97C, LID open to clamshell mode
	#define Local_HOT_Shutdown_wLID			81		// 81C, Lid close without HDMI Count 30's to shutdown
	#define Local_HOT_Shutdown				87		// 99C, LID open or Lid close with HDMI Count 30's to shutdown
#else // Agusta_PTL_UMA
	//========== H484/H12Xe ======================
	#define Local_Hot_wLID_other			74		// 82C, LID close mode.
	#define Local_HOT_C_other				75		// 83C, LID open to clamshell mode
	//================ H444 ======================
	#define Local_Hot_wLID_H444				73		// 82C, LID close mode.
	#define Local_HOT_C_H444				72		// 83C, LID open to clamshell mode
	//================ H404 ======================
	#define Local_Hot_wLID_H404				68		// 82C, LID close mode.
	#define Local_HOT_C_H404				67		// 83C, LID open to clamshell mode
#endif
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
 * Over Current Protect time value define
 */
#define T_SYS_AC_OCP_PEAK			AC_OCP_Peak_times
#define T_SYS_AC_OCP				AC_OCP_times
#define T_SYS_AC_OCP_REL			AC_OCP_R_times
#define T_SYS_DC_OCP_PEAK			BAT_OCP_Peak_times
#define T_SYS_DC_OCP				BAT_OCP_times
#define T_SYS_DC_OCP_REL			BAT_OCP_R_times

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

#if (CONFIG_RICHTEK_RT3645)
	extern UINT8 get_board_select_index(void);
	#if ((PROJECT_PLATFORM == ENVY_PTL_DIS) || (PROJECT_PLATFORM == ENVY_PTL_UMA))
		extern const struct board_pmic_fw_info_struct board_pmic_info[4];
	#else
		extern const struct board_pmic_fw_info_struct board_pmic_info[3];
	#endif
	extern void RT_GET_CRC_FW_VER(void);
#endif
#endif
