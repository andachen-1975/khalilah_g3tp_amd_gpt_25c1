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

#if (PROJECT_PLATFORM == OB3_PTL)
const sBoardID Board_ID_TBL[]=
{
	/*  Lv,                 lo_limit,            		Hi_limit,                   u8Adapter_Id,   u8GPU_ID,	PD_ID */
	{	PTL_H_15W_TI_UMA,	SELECT_BOARD_ID_LEVEL1_L,	SELECT_BOARD_ID_LEVEL1_H,	System_65W,		UMA,		TI_PD	},  /* Level 1, Range: 3V ~ 2.8096V */
	{	PTL_H_15W_RTK_UMA,	SELECT_BOARD_ID_LEVEL2_L,	SELECT_BOARD_ID_LEVEL2_H,	System_65W,		UMA,		RTK_PD	},  /* Level 2, Range: 2.8066V ~ 2.4756V */
	{	PTL_H_35W_TI_UMA,	SELECT_BOARD_ID_LEVEL3_L,	SELECT_BOARD_ID_LEVEL3_H,	System_100W,	UMA,		TI_PD	},  /* Level 3, Range: 2.4727V ~ 2.1445V */
	{	PTL_H_35W_RTK_UMA,	SELECT_BOARD_ID_LEVEL4_L,	SELECT_BOARD_ID_LEVEL4_H,	System_100W,	UMA,		RTK_PD	},  /* Level 4, Range: 2.1416V ~ 1.8164V */
	{	PTL_H_45W_TI_UMA,	SELECT_BOARD_ID_LEVEL5_L,	SELECT_BOARD_ID_LEVEL5_H,	System_100W,	UMA,		TI_PD	},	/* Level 5, Range: 1.8135V ~ 1.4854V */
	{	PTL_H_45W_RTK_UMA,	SELECT_BOARD_ID_LEVEL6_L,	SELECT_BOARD_ID_LEVEL6_H,	System_100W,	UMA,		RTK_PD	},	/* Level 6, Range: 1.4824V ~ 1.1572V */
	/**/{	PTL_H_15W_TI_UMA,	SELECT_BOARD_ID_LEVEL7_L,	SELECT_BOARD_ID_LEVEL7_H,	System_65W,		UMA,		TI_PD	},	/* Level 7, Range: 1.1543V ~ 0.8262V */
	/**/{	PTL_H_15W_TI_UMA,	SELECT_BOARD_ID_LEVEL8_L,	SELECT_BOARD_ID_LEVEL8_H,	System_65W,		UMA,		TI_PD	},	/* Level 8, Range: 0.8232V ~ 0.4951V */
	/**/{	PTL_H_15W_TI_UMA,	SELECT_BOARD_ID_LEVEL9_L,	SELECT_BOARD_ID_LEVEL9_H,	System_65W,		UMA,		TI_PD	},	/* Level 9, Range: 0.4922V ~ 0V */
};

#elif (PROJECT_PLATFORM == OB3_RPL)
const sBoardID Board_ID_TBL[]=
{
	/*  Lv,                 lo_limit,            		Hi_limit,                   u8Adapter_Id,   u8GPU_ID,	PD_ID */
	{	RPL_U_15W_TI_UMA,	SELECT_BOARD_ID_LEVEL1_L,	SELECT_BOARD_ID_LEVEL1_H,	System_45W,		UMA,		TI_PD	},  /* Level 1, Range: 3V ~ 2.8096V */
	{	RPL_U_15W_RTK_UMA,	SELECT_BOARD_ID_LEVEL2_L,	SELECT_BOARD_ID_LEVEL2_H,	System_45W,		UMA,		RTK_PD	},  /* Level 2, Range: 2.8066V ~ 2.4756V */
	{	RPL_H_35W_TI_UMA,	SELECT_BOARD_ID_LEVEL3_L,	SELECT_BOARD_ID_LEVEL3_H,	System_100W,	UMA,		TI_PD	},  /* Level 3, Range: 2.4727V ~ 2.1445V */
	{	RPL_H_35W_RTK_UMA,	SELECT_BOARD_ID_LEVEL4_L,	SELECT_BOARD_ID_LEVEL4_H,	System_100W,	UMA,		RTK_PD	},  /* Level 4, Range: 2.1416V ~ 1.8164V */
	{	RPL_H_45W_TI_UMA,	SELECT_BOARD_ID_LEVEL5_L,	SELECT_BOARD_ID_LEVEL5_H,	System_100W,	UMA,		TI_PD	},	/* Level 5, Range: 1.8135V ~ 1.4854V */
	{	RPL_H_45W_RTK_UMA,	SELECT_BOARD_ID_LEVEL6_L,	SELECT_BOARD_ID_LEVEL6_H,	System_100W,	UMA,		RTK_PD	},	/* Level 6, Range: 1.4824V ~ 1.1572V */
	/**/{	RPL_U_15W_TI_UMA,	SELECT_BOARD_ID_LEVEL7_L,	SELECT_BOARD_ID_LEVEL7_H,	System_45W,		UMA,		TI_PD	},	/* Level 7, Range: 1.1543V ~ 0.8262V */
	/**/{	RPL_U_15W_TI_UMA,	SELECT_BOARD_ID_LEVEL8_L,	SELECT_BOARD_ID_LEVEL8_H,	System_45W,		UMA,		TI_PD	},	/* Level 8, Range: 0.8232V ~ 0.4951V */
	/**/{	RPL_U_15W_TI_UMA,	SELECT_BOARD_ID_LEVEL9_L,	SELECT_BOARD_ID_LEVEL9_H,	System_45W,		UMA,		TI_PD	},	/* Level 9, Range: 0.4922V ~ 0V */
};
#elif (PROJECT_PLATFORM == OB3_TWL)
const sBoardID Board_ID_TBL[]=
{
	/*  Lv,                 lo_limit,            		Hi_limit,                   u8Adapter_Id,   u8GPU_ID,	PD_ID */
	{	TWL_N_9W_TI_UMA,	SELECT_BOARD_ID_LEVEL1_L,	SELECT_BOARD_ID_LEVEL1_H,	System_45W,		UMA,		TI_PD	},  /* Level 1, Range: 3V ~ 2.8096V */
	{	TWL_N_9W_RTK_UMA,	SELECT_BOARD_ID_LEVEL2_L,	SELECT_BOARD_ID_LEVEL2_H,	System_45W,		UMA,		RTK_PD	},  /* Level 2, Range: 2.8066V ~ 2.4756V */
	{	TWL_N_15W_TI_UMA,	SELECT_BOARD_ID_LEVEL3_L,	SELECT_BOARD_ID_LEVEL3_H,	System_45W,		UMA,		TI_PD	},  /* Level 3, Range: 2.4727V ~ 2.1445V */
	{	TWL_N_15W_RTK_UMA,	SELECT_BOARD_ID_LEVEL4_L,	SELECT_BOARD_ID_LEVEL4_H,	System_45W,		UMA,		RTK_PD	},  /* Level 4, Range: 2.1416V ~ 1.8164V */
	/**/{	TWL_N_9W_TI_UMA,	SELECT_BOARD_ID_LEVEL5_L,	SELECT_BOARD_ID_LEVEL5_H,	System_45W,		UMA,		TI_PD	},	/* Level 5, Range: 1.8135V ~ 1.4854V */
	/**/{	TWL_N_9W_TI_UMA,	SELECT_BOARD_ID_LEVEL6_L,	SELECT_BOARD_ID_LEVEL6_H,	System_45W,		UMA,		TI_PD	},	/* Level 6, Range: 1.4824V ~ 1.1572V */
	/**/{	TWL_N_9W_TI_UMA,	SELECT_BOARD_ID_LEVEL7_L,	SELECT_BOARD_ID_LEVEL7_H,	System_45W,		UMA,		TI_PD	},	/* Level 7, Range: 1.1543V ~ 0.8262V */
	/**/{	TWL_N_9W_TI_UMA,	SELECT_BOARD_ID_LEVEL8_L,	SELECT_BOARD_ID_LEVEL8_H,	System_45W,		UMA,		TI_PD	},	/* Level 8, Range: 0.8232V ~ 0.4951V */
	/**/{	TWL_N_9W_TI_UMA,	SELECT_BOARD_ID_LEVEL9_L,	SELECT_BOARD_ID_LEVEL9_H,	System_45W,		UMA,		TI_PD	},	/* Level 9, Range: 0.4922V ~ 0V */
};
#elif (PROJECT_PLATFORM == OB3_ARL)
const sBoardID Board_ID_TBL[]=
{
	/*  Lv,                 lo_limit,            		Hi_limit,                   u8Adapter_Id,   u8GPU_ID,	PD_ID */
	{	ARL_U_15W_TI_UMA,	SELECT_BOARD_ID_LEVEL1_L,	SELECT_BOARD_ID_LEVEL1_H,	System_65W,		UMA,		TI_PD	},  /* Level 1, Range: 3V ~ 2.8096V */
	{	ARL_U_15W_RTK_UMA,	SELECT_BOARD_ID_LEVEL2_L,	SELECT_BOARD_ID_LEVEL2_H,	System_65W,		UMA,		RTK_PD	},  /* Level 2, Range: 2.8066V ~ 2.4756V */
	{	ARL_H_35W_TI_UMA,	SELECT_BOARD_ID_LEVEL3_L,	SELECT_BOARD_ID_LEVEL3_H,	System_100W,	UMA,		TI_PD	},  /* Level 3, Range: 2.4727V ~ 2.1445V */
	{	ARL_H_35W_RTK_UMA,	SELECT_BOARD_ID_LEVEL4_L,	SELECT_BOARD_ID_LEVEL4_H,	System_100W,	UMA,		RTK_PD	},  /* Level 4, Range: 2.1416V ~ 1.8164V */
	{	ARL_H_45W_TI_UMA,	SELECT_BOARD_ID_LEVEL5_L,	SELECT_BOARD_ID_LEVEL5_H,	System_100W,	UMA,		TI_PD	},	/* Level 5, Range: 1.8135V ~ 1.4854V */
	{	ARL_H_45W_RTK_UMA,	SELECT_BOARD_ID_LEVEL6_L,	SELECT_BOARD_ID_LEVEL6_H,	System_100W,	UMA,		RTK_PD	},	/* Level 6, Range: 1.4824V ~ 1.1572V */
	/**/{	ARL_U_15W_TI_UMA,	SELECT_BOARD_ID_LEVEL7_L,	SELECT_BOARD_ID_LEVEL7_H,	System_65W,		UMA,		TI_PD	},	/* Level 7, Range: 1.1543V ~ 0.8262V */
	/**/{	ARL_U_15W_TI_UMA,	SELECT_BOARD_ID_LEVEL8_L,	SELECT_BOARD_ID_LEVEL8_H,	System_65W,		UMA,		TI_PD	},	/* Level 8, Range: 0.8232V ~ 0.4951V */
	/**/{	ARL_U_15W_TI_UMA,	SELECT_BOARD_ID_LEVEL9_L,	SELECT_BOARD_ID_LEVEL9_H,	System_65W,		UMA,		TI_PD	},	/* Level 9, Range: 0.4922V ~ 0V */
};
#else //(PROJECT_PLATFORM == OB3_WCL)
const sBoardID Board_ID_TBL[]=
{
	/*  Lv,                 lo_limit,            		Hi_limit,                   u8Adapter_Id,   u8GPU_ID,	PD_ID */
	{	WCL_U_15W_TI_UMA,	SELECT_BOARD_ID_LEVEL1_L,	SELECT_BOARD_ID_LEVEL1_H,	System_65W,		UMA,		TI_PD	},  /* Level 1, Range: 3V ~ 2.8096V */
	{	WCL_U_15W_RTK_UMA,	SELECT_BOARD_ID_LEVEL2_L,	SELECT_BOARD_ID_LEVEL2_H,	System_65W,		UMA,		RTK_PD	},  /* Level 2, Range: 2.8066V ~ 2.4756V */
	{	WCL_U_35W_TI_UMA,	SELECT_BOARD_ID_LEVEL3_L,	SELECT_BOARD_ID_LEVEL3_H,	System_100W,	UMA,		TI_PD	},  /* Level 3, Range: 2.4727V ~ 2.1445V */
	{	WCL_U_35W_RTK_UMA,	SELECT_BOARD_ID_LEVEL4_L,	SELECT_BOARD_ID_LEVEL4_H,	System_100W,	UMA,		RTK_PD	},  /* Level 4, Range: 2.1416V ~ 1.8164V */
	{	WCL_U_45W_TI_UMA,	SELECT_BOARD_ID_LEVEL5_L,	SELECT_BOARD_ID_LEVEL5_H,	System_100W,	UMA,		TI_PD	},	/* Level 5, Range: 1.8135V ~ 1.4854V */
	{	WCL_U_45W_RTK_UMA,	SELECT_BOARD_ID_LEVEL6_L,	SELECT_BOARD_ID_LEVEL6_H,	System_100W,	UMA,		RTK_PD	},	/* Level 6, Range: 1.4824V ~ 1.1572V */
	/**/{	WCL_U_15W_TI_UMA,	SELECT_BOARD_ID_LEVEL7_L,	SELECT_BOARD_ID_LEVEL7_H,	System_65W,		UMA,		TI_PD	},	/* Level 7, Range: 1.1543V ~ 0.8262V */
	/**/{	WCL_U_15W_TI_UMA,	SELECT_BOARD_ID_LEVEL8_L,	SELECT_BOARD_ID_LEVEL8_H,	System_65W,		UMA,		TI_PD	},	/* Level 8, Range: 0.8232V ~ 0.4951V */
	/**/{	WCL_U_15W_TI_UMA,	SELECT_BOARD_ID_LEVEL9_L,	SELECT_BOARD_ID_LEVEL9_H,	System_65W,		UMA,		TI_PD	},	/* Level 9, Range: 0.4922V ~ 0V */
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
	u8Board_Id = RPL_U_15W_TI_UMA;
	u8SUITABLE_ADAPTER_ID = System_45W;
	u8GPU_TYPE = UMA;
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

	/* Non Factory mode (MPM lock) */
	switch (u8Board_Id)
	{
#if (PROJECT_PLATFORM == OB3_PTL)

	case PTL_H_15W_TI_UMA:
	case PTL_H_15W_RTK_UMA:
		if (IS_MASK_SET(u8SYS_MISC4, ace_17))
		{
			/* define 81C to assert alarm (3% thermistor) */
			u16hw_vc_limit = 0x015F;
		}
		else
		{
			/* define 85C to assert alarm (3% thermistor) */
			u16hw_vc_limit = 0x013C;
		}

		break;
#endif
#if (PROJECT_PLATFORM == OB3_RPL)

	case RPL_U_15W_TI_UMA:
	case RPL_U_15W_RTK_UMA:
		if (IS_MASK_SET(u8SYS_MISC4, ace_17))
		{
			/* 17" LCD */
			/* define 81C to assert alarm (3% thermistor) */
			u16hw_vc_limit = 0x015F;
		}
		else
		{
			/* 16" LCD */
			/* define 85C to assert alarm (3% thermistor) */
			u16hw_vc_limit = 0x013C;
		}

		break;

	case RPL_H_45W_TI_UMA:
	case RPL_H_45W_RTK_UMA:
		/* define 88C to assert alarm (3% thermistor) */
		u16hw_vc_limit = 0x0124;
		break;
#endif
#if (PROJECT_PLATFORM == OB3_TWL)

	case TWL_N_9W_TI_UMA:
	case TWL_N_9W_RTK_UMA:
		if (IS_MASK_SET(u8SYS_MISC4, ace_17))
		{
			/* 17" LCD */
			/* define 81C to assert alarm (3% thermistor) */
			u16hw_vc_limit = 0x015F;
		}
		else
		{
			/* 16" LCD */
			/* define 85C to assert alarm (3% thermistor) */
			u16hw_vc_limit = 0x013C;
		}

		break;

	case TWL_N_15W_TI_UMA:
	case TWL_N_15W_RTK_UMA:
		if (IS_MASK_SET(u8SYS_MISC4, ace_17))
		{
			/* 17" LCD */
			/* define 81C to assert alarm (3% thermistor) */
			u16hw_vc_limit = 0x015F;
		}
		else
		{
			/* 16" LCD */
			/* define 85C to assert alarm (3% thermistor) */
			u16hw_vc_limit = 0x013C;
		}

		break;
#endif
#if (PROJECT_PLATFORM == OB3_ARL)

	case ARL_U_15W_TI_UMA:
	case ARL_U_15W_RTK_UMA:
		if (IS_MASK_SET(u8SYS_MISC4, ace_17))
		{
			/* define 81C to assert alarm (3% thermistor) */
			u16hw_vc_limit = 0x015F;
		}
		else
		{
			/* define 85C to assert alarm (3% thermistor) */
			u16hw_vc_limit = 0x013C;
		}

		break;

	case ARL_H_45W_TI_UMA:
	case ARL_H_45W_RTK_UMA:
		/* define 88C to assert alarm (3% thermistor) */
		u16hw_vc_limit = 0x0124;
		break;
#endif
#if (PROJECT_PLATFORM == OB3_WCL)

	case WCL_U_15W_TI_UMA:
	case WCL_U_15W_RTK_UMA:
	case WCL_U_45W_TI_UMA:
	case WCL_U_45W_RTK_UMA:
		if (IS_MASK_SET(u8SYS_MISC4, ace_17))
		{
			/* define 85C to assert alarm (3% thermistor) */
			u16hw_vc_limit = 0x013C;
		}
		else
		{
			/* define 85C to assert alarm (3% thermistor) */
			u16hw_vc_limit = 0x013C;
		}

		break;
#endif

	default:
		/* define 105C to assert alarm (3% thermistor) */
		u16hw_vc_limit = 0x00B8;
		break;
	}

	return u16hw_vc_limit;
}

/*
 * Setup EC internal hardware voltage compare function by factory
 */
UINT16 SetupHwVcLimitFactory(void)
{
	UINT16 u16hw_vc_limit=0;

	/* Factory mode (MPM unlock) */
	switch (u8Board_Id)
	{
	default:
		/* define 105C to assert alarm (3% thermistor) */
		u16hw_vc_limit = 0x00B8;
		break;
	}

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
#if 1
	/* OPP 26C1 only UMA */
	return FALSE;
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
	/* Default Value */
	u8BAT1_OCP_PEAK = DC3648_Peak;
	u16BAT1_OCP_HiLimit = DC3648;
	u16BAT1_OCP_LoLimit = DC3648_R;

	if (u8BAT1_Cell == 2)
	{
		u8BAT1_OCP_PEAK = DC8810_Peak;
		u16BAT1_OCP_HiLimit = DC8810;
		u16BAT1_OCP_LoLimit = DC8810_R;
	}
}

#ifdef PLATFORM_OCP_SUPPORT
void HookPlatformOCPLimit(void)
{
	UINT8 u8Changed = FALSE;

	switch (u8Board_Id)
	{
	case RPL_U_15W_TI_UMA:
	case RPL_U_15W_RTK_UMA:
	case TWL_N_9W_TI_UMA:
	case TWL_N_9W_RTK_UMA:
	case TWL_N_15W_TI_UMA:
	case TWL_N_15W_RTK_UMA:
	case PTL_H_15W_TI_UMA:
	case PTL_H_15W_RTK_UMA:
	case ARL_U_15W_TI_UMA:
	case ARL_U_15W_RTK_UMA:
	case WCL_U_15W_TI_UMA:
	case WCL_U_15W_RTK_UMA:
		if (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
		{
			if (u8BAT1_Cell == 3)
			{
				/* 3 cell 41W battery = 45W PD adapter setting */
				if (u8SUITABLE_ADAPTER_ID != System_45W)
				{
					u8SUITABLE_ADAPTER_ID = System_45W;
					u8Changed = TRUE;
				}
			}
			else if (u8BAT1_Cell == 2)
			{
				/* 2 cell 68W battery = 65W PD adapter setting */
				if (u8SUITABLE_ADAPTER_ID != System_65W)
				{
					u8SUITABLE_ADAPTER_ID = System_65W;
					u8Changed = TRUE;
				}
			}
			else
			{
				;
			}
		}
		else
		{
			/* No battery = 45W PD adapter setting */
			if (u8SUITABLE_ADAPTER_ID != System_45W)
			{
				u8SUITABLE_ADAPTER_ID = System_45W;
				u8Changed = TRUE;
			}
		}

		if (u8Changed == TRUE)
		{
			if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
			{
				u8SMART_ADAPTER_ID = u8Adapter_Id + (u8SUITABLE_ADAPTER_ID << 4);
				SetPDAdpOcpMode();
#if (PLATFORM_ID == INTEL_PLATFORM)
				IntelSetSystemPowerState(PState_BatChange);
#endif
			}
		}

		break;

	default:
		break;
	}
}
#endif

