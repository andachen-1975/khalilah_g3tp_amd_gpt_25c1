/*
 * TITLE: OEM_ASM.C - Assembly function code
 *
 * Copyright (c) 2023- , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */


/* Include all header file */
#include "..\include.h"
#include "oem_include.h"


const sBoardID Board_ID_TBL[]=
{
	/*  Lv,                 lo_limit,            		Hi_limit,                   u8Adapter_Id,   u8GPU_ID,	PD_ID */
	{	AMD_HPT_1_2,		SELECT_BOARD_ID_LEVEL1_L,	SELECT_BOARD_ID_LEVEL1_H,	System_100W,	UMA,		TI_PD	},  /* Level 1, Range: 3V ~ 2.8096V */
	{	AMD_GPT_1_2,		SELECT_BOARD_ID_LEVEL2_L,	SELECT_BOARD_ID_LEVEL2_H,	System_100W,	UMA,		TI_PD	},  /* Level 2, Range: 2.8066V ~ 2.4756V */
	{	AMD_GPT_3,			SELECT_BOARD_ID_LEVEL3_L,	SELECT_BOARD_ID_LEVEL3_H,	System_100W,	UMA,		TI_PD	},  /* Level 3, Range: 2.4727V ~ 2.1445V */
	{	NULL_BOARDID,		SELECT_BOARD_ID_LEVEL4_L,	SELECT_BOARD_ID_LEVEL4_H,	System_100W,	UMA,		TI_PD	},  /* Level 4, Range: 2.1416V ~ 1.8164V */
	{	NULL_BOARDID,		SELECT_BOARD_ID_LEVEL5_L,	SELECT_BOARD_ID_LEVEL5_H,	System_100W,	UMA,		TI_PD	},  /* Level 5, Range: 1.8135V ~ 1.4854V */
	{	NULL_BOARDID,		SELECT_BOARD_ID_LEVEL6_L,	SELECT_BOARD_ID_LEVEL6_H,	System_100W,	UMA,		TI_PD	},  /* Level 6, Range: 1.4824V ~ 1.1572V */
	{	NULL_BOARDID,		SELECT_BOARD_ID_LEVEL7_L,	SELECT_BOARD_ID_LEVEL7_H,	System_100W,	UMA,		TI_PD	},  /* Level 7, Range: 1.1543V ~ 0.8262V */
	{	NULL_BOARDID,		SELECT_BOARD_ID_LEVEL8_L,	SELECT_BOARD_ID_LEVEL8_H,	System_100W,	UMA,		TI_PD	},  /* Level 8, Range: 0.8232V ~ 0.4951V */
	{	NULL_BOARDID,		SELECT_BOARD_ID_LEVEL9_L,	SELECT_BOARD_ID_LEVEL9_H,	System_100W,	UMA,		TI_PD	},  /* Level 9, Range: 0.4922V ~ 0V */
};

const sPhaseID PHASE_ID_TBL[]=
{
	/*   lo_limit,            		Hi_limit,                   Phase_ID */
	{	SELECT_BOARD_ID_LEVEL1_L,	SELECT_BOARD_ID_LEVEL1_H,	DB_Phase	},  /* Level 1, Range: 3V ~ 2.8096V */
	{	SELECT_BOARD_ID_LEVEL2_L,	SELECT_BOARD_ID_LEVEL2_H,	SI_Phase	},  /* Level 2, Range: 2.8066V ~ 2.4756V */
	{	SELECT_BOARD_ID_LEVEL3_L,	SELECT_BOARD_ID_LEVEL3_H,	PV_Phase	},  /* Level 3, Range: 2.4727V ~ 2.1445V */
	{	SELECT_BOARD_ID_LEVEL4_L,	SELECT_BOARD_ID_LEVEL4_H,	MV_Phase	},  /* Level 4, Range: 2.1416V ~ 1.8164V */
	{	SELECT_BOARD_ID_LEVEL5_L,	SELECT_BOARD_ID_LEVEL5_H,	ID_Reserved	},  /* Level 5, Range: 1.8135V ~ 1.4854V */
	{	SELECT_BOARD_ID_LEVEL6_L,	SELECT_BOARD_ID_LEVEL6_H,	ID_Reserved	},  /* Level 6, Range: 1.4824V ~ 1.1572V */
	{	SELECT_BOARD_ID_LEVEL7_L,	SELECT_BOARD_ID_LEVEL7_H,	ID_Reserved	},  /* Level 7, Range: 1.1543V ~ 0.8262V */
	{	SELECT_BOARD_ID_LEVEL8_L,	SELECT_BOARD_ID_LEVEL8_H,	ID_Reserved	},  /* Level 8, Range: 0.8232V ~ 0.4951V */
	{	SELECT_BOARD_ID_LEVEL9_L,	SELECT_BOARD_ID_LEVEL9_H,	ID_Reserved	},  /* Level 9, Range: 0.4922V ~ 0V */
};

/*
 * The function of reading board ID in early boot
 */
void init_get_board_hwid(void)
{
	u8Board_Id = NULL_BOARDID;
	UINT8 u8_pd_port;
#ifndef FORCE_BOARD
	UINT8 index;
#endif
#ifdef FORCE_BOARD
	u8Board_Id = AMD_HPT_1_2;
	u8SUITABLE_ADAPTER_ID = System_100W;
	u8GPU_TYPE = NV_GN21;
	System_Pd_type = TI_PD;
#if (TYPEC_PD_SUPPORT)
#if (DEVIE_INFO_GATHERING_SUPPORT)

	for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
	{
		uDevice_Info[0].PD_INFO[u8_pd_port].PDvendor = System_Pd_type;
	}

#endif // (TYPEC_PD_SUPPORT)
#endif // (DEVIE_INFO_GATHERING_SUPPORT)
#else 	// (FORCE_BOARD)
	/* Init ADC2 and read ADC value */
	get_ADC_value(1, &ECWTemp0);
	GPCRI1 = ALT;
	u16Fix_Avg_ADC1 = ECWTemp0;

	for (index = 0; index < (sizeof(Board_ID_TBL)/sizeof(sBoardID)); index++)
	{
		/* To set u8Board_Id if the ADC value has met */
		if (u16Fix_Avg_ADC1 >= Board_ID_TBL[index].u16Low_limit
				&& u16Fix_Avg_ADC1 <= Board_ID_TBL[index].u16High_limit)
		{
			u8Board_Id = Board_ID_TBL[index].u8Level;
			u8SUITABLE_ADAPTER_ID = Board_ID_TBL[index].u8SysPower_id;
			//u8Adapter_Id=u8SUITABLE_ADAPTER_ID;
			u8GPU_TYPE = Board_ID_TBL[index].u8Gpu_id;
			//u8GPU_ID = Board_ID_TBL[index].u8Gpu_id;
			System_Pd_type = Board_ID_TBL[index].u8Pd_id;
#if (TYPEC_PD_SUPPORT)
#if (DEVIE_INFO_GATHERING_SUPPORT)

			for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
			{
				uDevice_Info[0].PD_INFO[u8_pd_port].PDvendor = System_Pd_type;
			}

#endif // (DEVIE_INFO_GATHERING_SUPPORT)
#endif // (TYPEC_PD_SUPPORT)
			break;
		}
	}

#endif // (!FORCE_BOARD)
	get_ADC_value(2, &ECWTemp0);
	GPCRI2 = ALT;
	u16Fix_Avg_ADC2 = ECWTemp0;

	for (index = 0; index < (sizeof(PHASE_ID_TBL)/sizeof(sPhaseID)); index++)
	{
		/* To set u8Board_Id if the ADC value has met */
		if (u16Fix_Avg_ADC2 >= PHASE_ID_TBL[index].u16Low_limit
				&& u16Fix_Avg_ADC2 <= PHASE_ID_TBL[index].u16High_limit)
		{
			u8Phase_Id = PHASE_ID_TBL[index].u8Phase_id;
			break;
		}
	}

#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & RTK_PD))

	if (System_Pd_type == RTK_PD)
	{
		TYPE_C_AOU_ON();
		S55V_ON();
	}

#endif
}

/*
 * Setup EC internal hardware voltage compare function by project and board
 */
UINT16 SetupHwVcLimit(void)
{
	if (u8Board_Id == AMD_HPT_1_2)
	{
		return 0x0115;	// 90
	}
	else // (u8Board_Id == AMD_GPT_1_2)|| (u8Board_Id == AMD_GPT_3)
	{
		return 0x0115;	// 90
	}
}

/*
 * Setup EC internal hardware voltage compare function by factory
 */
UINT16 SetupHwVcLimitFactory(void)
{
	if (u8Board_Id == AMD_HPT_1_2)
	{
		return 0x00B8;	// 105
	}
	else // (u8Board_Id == AMD_GPT_1_2)|| (u8Board_Id == AMD_GPT_3)
	{
		return 0x00B8;	// 105
	}
}

/*
 * Woarkaround for board id can't get correct CPU type and overwrite when BIOS
 * write correct cpu type to EC.
 */
void WABoardIdOverWrite(void)
{
#if 0

	/*
	 * Added W/A to correct suitable smart adapter ID for RPL-U 15W as RPL-P/U use the same board ID.
	 */
	if (((u8Board_Id == RPL_CPU_RTK_PD_UMA) || (u8Board_Id == RPL_CPU_CC_LOGIC_UMA)) && (u8CPU_ID == 0x01))
	{
		if (u8SUITABLE_ADAPTER_ID != System_45W)
		{
			u8SUITABLE_ADAPTER_ID = System_45W;

			if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
			{
				u8SMART_ADAPTER_ID = u8Adapter_Id + (u8SUITABLE_ADAPTER_ID << 4);
				SetBarrelAdpOCP();
			}
		}
	}

#endif
}

/*
 * Check GPU id is descrete to control GPU Dx-state
 */
UINT8 GetGpuIdToDxState(void)
{
	return FALSE;
}

/*
 * Get AMD STT Power Limit table index of board id
 */
UINT8 GetStmLimitIndex(void)
{
	UINT8 u8apu_stm_limit_index = 0;
	return u8apu_stm_limit_index;
}
/*
 *
 */
UINT8 GetIec62368ValidProject(void)
{
#if 1
	return TRUE;
#else

	if ((u8Board_Id != RPL_CPU_RTK_PD_UMA) && (u8Board_Id != RPL_CPU_CC_LOGIC_UMA))
	{
		return 1;
	}

	return 0;
#endif
}

void HookSetBatOCPLimit(void)
{
	u8BAT1_OCP_PEAK = DC4550_Peak;
	u16BAT1_OCP_HiLimit = DC4550;
	u16BAT1_OCP_LoLimit = DC4550_R;

	if (u16BAT1_DCAP > 4550)
	{
		u8BAT1_OCP_PEAK = DC7170_Peak;
		u16BAT1_OCP_HiLimit = DC7170;
		u16BAT1_OCP_LoLimit = DC7170_R;
	}

	if (u16BAT1_DCAP >= 8810)
	{
		u8BAT1_OCP_PEAK = DC8810_Peak;
		u16BAT1_OCP_HiLimit = DC8810;
		u16BAT1_OCP_LoLimit = DC8810_R;
	}
}

#ifdef SUP_TP_DISABLE_ID
void TP_DISABLE_ON(void)
{
	if (u8Phase_Id >= PV_Phase)
	{
		CLEAR_MASK(GPDRJ,BIT(4));
	}
	else
	{
		GPCRJ4=OUTPUT;
		CLEAR_MASK(GPDRJ,BIT(4));
	}
}

void TP_DISABLE_OFF(void)
{
	if (u8Phase_Id >= PV_Phase)
	{
		SET_MASK(GPDRJ,BIT(4));
	}
	else
	{
		GPCRJ4=INPUT;
		SET_MASK(GPDRJ,BIT(4));
	}
}

void INIT_TP_DISABLE_SET(void)
{
	if (u8Phase_Id >= PV_Phase)
	{
		CLEAR_MASK(GPOTJ, BIT4);
		CLEAR_MASK(GPJVSR, GPJ4VS);
	}
}
#endif
