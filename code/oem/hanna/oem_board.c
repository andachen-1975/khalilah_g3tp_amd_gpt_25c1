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

#if (PROJECT_PLATFORM == G3T_G3TB_G3U_ARL)
const sBoardID Board_ID_TBL[]=
{
	/*  Lv,                 	lo_limit,            		Hi_limit,                   u8Adapter_Id,   u8GPU_ID,	PD_ID */
	{	ARL_H_GN21_145W_4PHASE,	SELECT_BOARD_ID_LEVEL1_L,	SELECT_BOARD_ID_LEVEL1_H,	ADP_BARL_230W,	NV_GN21,	TI_PD	},  /* Level 1, Range: 3V ~ 2.8096V */
	{	ARL_H_GN22_80W,			SELECT_BOARD_ID_LEVEL2_L,	SELECT_BOARD_ID_LEVEL2_H,	ADP_BARL_150W,	NV_GN22,	TI_PD	},  /* Level 2, Range: 2.8066V ~ 2.4756V */
	{	ARL_H_GN21_145W_5PHASE,	SELECT_BOARD_ID_LEVEL3_L,	SELECT_BOARD_ID_LEVEL3_H,	ADP_BARL_230W,	NV_GN21,	TI_PD	},  /* Level 3, Range: 2.4727V ~ 2.1445V */
	{	ARL_H_GN22_145W_5PHASE,	SELECT_BOARD_ID_LEVEL4_L,	SELECT_BOARD_ID_LEVEL4_H,	ADP_BARL_230W,	NV_GN22,	TI_PD	},  /* Level 4, Range: 2.1416V ~ 1.8164V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL5_L,	SELECT_BOARD_ID_LEVEL5_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 5, Range: 1.8135V ~ 1.4854V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL6_L,	SELECT_BOARD_ID_LEVEL6_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 6, Range: 1.4824V ~ 1.1572V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL7_L,	SELECT_BOARD_ID_LEVEL7_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 7, Range: 1.1543V ~ 0.8262V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL8_L,	SELECT_BOARD_ID_LEVEL8_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 8, Range: 0.8232V ~ 0.4951V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL9_L,	SELECT_BOARD_ID_LEVEL9_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 9, Range: 0.4922V ~ 0V */
};
#elif (PROJECT_PLATFORM == G3TA_RPL_HR)
const sBoardID Board_ID_TBL[]=
{
	/*  Lv,                 	lo_limit,            		Hi_limit,                   u8Adapter_Id,   u8GPU_ID,	PD_ID */
	{	RPL_HR_GN22_145W,		SELECT_BOARD_ID_LEVEL1_L,	SELECT_BOARD_ID_LEVEL1_H,	ADP_BARL_230W,	NV_GN22,	TI_PD	},  /* Level 1, Range: 3V ~ 2.8096V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL2_L,	SELECT_BOARD_ID_LEVEL2_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 2, Range: 2.8066V ~ 2.4756V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL3_L,	SELECT_BOARD_ID_LEVEL3_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 3, Range: 2.4727V ~ 2.1445V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL4_L,	SELECT_BOARD_ID_LEVEL4_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 4, Range: 2.1416V ~ 1.8164V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL5_L,	SELECT_BOARD_ID_LEVEL5_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 5, Range: 1.8135V ~ 1.4854V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL6_L,	SELECT_BOARD_ID_LEVEL6_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 6, Range: 1.4824V ~ 1.1572V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL7_L,	SELECT_BOARD_ID_LEVEL7_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 7, Range: 1.1543V ~ 0.8262V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL8_L,	SELECT_BOARD_ID_LEVEL8_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 8, Range: 0.8232V ~ 0.4951V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL9_L,	SELECT_BOARD_ID_LEVEL9_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 9, Range: 0.4922V ~ 0V */
};
#else /* (PROJECT_PLATFORM == G3TC_RPL_HXR) */
const sBoardID Board_ID_TBL[]=
{
	/*  Lv,                 	lo_limit,            		Hi_limit,                   u8Adapter_Id,   u8GPU_ID,	PD_ID */
	{	RPL_HXR_GN22_145W,		SELECT_BOARD_ID_LEVEL1_L,	SELECT_BOARD_ID_LEVEL1_H,	ADP_BARL_230W,	NV_GN22,	TI_PD	},  /* Level 1, Range: 3V ~ 2.8096V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL2_L,	SELECT_BOARD_ID_LEVEL2_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 2, Range: 2.8066V ~ 2.4756V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL3_L,	SELECT_BOARD_ID_LEVEL3_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 3, Range: 2.4727V ~ 2.1445V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL4_L,	SELECT_BOARD_ID_LEVEL4_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 4, Range: 2.1416V ~ 1.8164V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL5_L,	SELECT_BOARD_ID_LEVEL5_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 5, Range: 1.8135V ~ 1.4854V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL6_L,	SELECT_BOARD_ID_LEVEL6_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 6, Range: 1.4824V ~ 1.1572V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL7_L,	SELECT_BOARD_ID_LEVEL7_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 7, Range: 1.1543V ~ 0.8262V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL8_L,	SELECT_BOARD_ID_LEVEL8_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 8, Range: 0.8232V ~ 0.4951V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL9_L,	SELECT_BOARD_ID_LEVEL9_H,	ADP_BARL_45W,	UMA,		NONE_PD	},  /* Level 9, Range: 0.4922V ~ 0V */
};
#endif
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
	u8Board_Id = ARL_H_GN21_145W_4PHASE;
	u8SUITABLE_ADAPTER_ID = ADP_BARL_230W;
	u8GPU_TYPE = NV_GN21;
	System_Pd_type = TI_PD;
#if (TYPEC_PD_SUPPORT)
#if (DEVIE_INFO_GATHERING_SUPPORT)

	for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
	{
		uDevice_Info[0].PD_INFO[u8_pd_port].PDvendor = System_Pd_type;
	}

#endif
#endif
#else
	/* Init ADC2 and read ADC value */
	get_ADC_value(2, &ECWTemp0);
	GPCRI2 = ALT;
	u16Fix_Avg_ADC2 = ECWTemp0;

	for (index = 0; index < (sizeof(Board_ID_TBL)/sizeof(sBoardID)); index++)
	{
		/* To set u8Board_Id if the ADC value has met */
		if (u16Fix_Avg_ADC2 >= Board_ID_TBL[index].u16Low_limit
				&& u16Fix_Avg_ADC2 <= Board_ID_TBL[index].u16High_limit)
		{
			u8Board_Id = Board_ID_TBL[index].u8Level;
			u8SUITABLE_ADAPTER_ID = Board_ID_TBL[index].u8Adapter_id;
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

#endif
#endif
			break;
		}
	}

#endif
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
	UINT16 u16hw_vc_limit=0;
#if (PROJECT_PLATFORM == G3T_G3TB_G3U_ARL)

	/* Non Factory mode (MPM lock) */
	switch (u8Board_Id)
	{
	case ARL_H_GN21_145W_4PHASE:
		/* define 105C to assert alarm */
		u16hw_vc_limit = 0x00B8;
		break;

	case ARL_H_GN22_80W:
		/* define 105C to assert alarm */
		u16hw_vc_limit = 0x00B8;
		break;

	case ARL_H_GN21_145W_5PHASE:
		/* define 105C to assert alarm */
		u16hw_vc_limit = 0x00B8;
		break;

	case ARL_H_GN22_145W_5PHASE:
		/* define 105C to assert alarm */
		u16hw_vc_limit = 0x00B8;
		break;

	default:
		/* define 105C to assert alarm */
		u16hw_vc_limit = 0x00B8;
		break;
	}

#elif (PROJECT_PLATFORM == G3TA_RPL_HR)

	/* Non Factory mode (MPM lock) */
	switch (u8Board_Id)
	{
	case RPL_HR_GN22_145W:
		/* define 105C to assert alarm */
		u16hw_vc_limit = 0x00B8;
		break;

	default:
		/* define 105C to assert alarm */
		u16hw_vc_limit = 0x00B8;
		break;
	}

#else /* (PROJECT_PLATFORM == G3TC_RPL_HXR) */

	/* Non Factory mode (MPM lock) */
	switch (u8Board_Id)
	{
	case RPL_HXR_GN22_145W:
		/* define 105C to assert alarm */
		u16hw_vc_limit = 0x00B8;
		break;

	default:
		/* define 105C to assert alarm */
		u16hw_vc_limit = 0x00B8;
		break;
	}

#endif
	return u16hw_vc_limit;
}

/*
 * Setup EC internal hardware voltage compare function by factory
 */
UINT16 SetupHwVcLimitFactory(void)
{
	UINT16 u16hw_vc_limit=0;
	/* if Factroy simulate shutdown point is 0, load default setting !! */
#if (PROJECT_PLATFORM == G3T_G3TB_G3U_ARL)

	/* Non Factory mode (MPM lock) */
	switch (u8Board_Id)
	{
	case ARL_H_GN21_145W_4PHASE:
		/* define 105C to assert alarm */
		u16hw_vc_limit = 0x00B8;
		break;

	case ARL_H_GN22_80W:
		/* define 105C to assert alarm */
		u16hw_vc_limit = 0x00B8;
		break;

	case ARL_H_GN21_145W_5PHASE:
		/* define 105C to assert alarm */
		u16hw_vc_limit = 0x00B8;
		break;

	case ARL_H_GN22_145W_5PHASE:
		/* define 105C to assert alarm */
		u16hw_vc_limit = 0x00B8;
		break;

	default:
		/* define 105C to assert alarm */
		u16hw_vc_limit = 0x00B8;
		break;
	}

#elif (PROJECT_PLATFORM == G3TA_RPL_HR)

	/* Non Factory mode (MPM lock) */
	switch (u8Board_Id)
	{
	case RPL_HR_GN22_145W:
		/* define 105C to assert alarm */
		u16hw_vc_limit = 0x00B8;
		break;

	default:
		/* define 105C to assert alarm */
		u16hw_vc_limit = 0x00B8;
		break;
	}

#else /* (PROJECT_PLATFORM == G3TC_RPL_HXR) */

	/* Non Factory mode (MPM lock) */
	switch (u8Board_Id)
	{
	case RPL_HXR_GN22_145W:
		/* define 105C to assert alarm */
		u16hw_vc_limit = 0x00B8;
		break;

	default:
		/* define 105C to assert alarm */
		u16hw_vc_limit = 0x00B8;
		break;
	}

#endif
	return u16hw_vc_limit;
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
		if (u8SUITABLE_ADAPTER_ID != ADP_BARL_45W)
		{
			u8SUITABLE_ADAPTER_ID = ADP_BARL_45W;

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
#if 1
	return TRUE;
#else
	UINT8 u8Non_gpu_exist = 0;

	if ((u8Board_Id == RPL_CPU_RTK_PD_DIS) || (u8Board_Id == RPL_CPU_CC_LOGIC_DIS))
	{
		u8Non_gpu_exist = 1;
	}

	return u8Non_gpu_exist;
#endif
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
}