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
	/*  Lv,             		lo_limit,            		Hi_limit,
		u8Adapter_Id,       		u8GPU_ID,						PD_ID */
	{
		RPL_CPU_RTK_PD_DIS,		SELECT_BOARD_ID_LEVEL1_L, 	SELECT_BOARD_ID_LEVEL1_H,
		ADP_BARL_65W,				NV_N17S,					RTK_PD
	},  /* Level 1, Range: 3V ~ 2.8096V */
	{
		RPL_CPU_CC_LOGIC_DIS, 	SELECT_BOARD_ID_LEVEL2_L, 	SELECT_BOARD_ID_LEVEL2_H,
		ADP_BARL_65W,				NV_N18S, 					NONE_PD
	},  /* Level 2, Range: 2.8066V ~ 2.4756V */
	{
		RPL_CPU_RTK_PD_UMA,		SELECT_BOARD_ID_LEVEL3_L, 	SELECT_BOARD_ID_LEVEL3_H,
		ADP_BARL_65W,				UMA,						RTK_PD
	},  /* Level 3, Range: 2.4727V ~ 2.1445V */
	{
		RPL_CPU_CC_LOGIC_UMA,		SELECT_BOARD_ID_LEVEL4_L, 	SELECT_BOARD_ID_LEVEL4_H,
		ADP_BARL_65W,				UMA,						NONE_PD
	},  /* Level 4, Range: 2.1416V ~ 1.8164V */
	{
		ADLN_CPU_6W_CC_LOGIC_UMA,	SELECT_BOARD_ID_LEVEL5_L, 	SELECT_BOARD_ID_LEVEL5_H,
		ADP_BARL_45W,				UMA,						NONE_PD
	},  /* Level 5, Range: 1.8135V ~ 1.4854V */
	{
		ADLN_CPU_6W_RTK_PD_UMA,	SELECT_BOARD_ID_LEVEL6_L, 	SELECT_BOARD_ID_LEVEL6_H,
		ADP_BARL_45W,				UMA,						RTK_PD
	},  /* Level 6, Range: 1.4824V ~ 1.1572V */
	{
		ADLN_CPU_15W_CC_LOGIC_UMA,SELECT_BOARD_ID_LEVEL7_L, 	SELECT_BOARD_ID_LEVEL7_H,
		ADP_BARL_45W,				UMA,						NONE_PD
	},  /* Level 7, Range: 1.1543V ~ 0.8262V */
	{
		ADLN_CPU_15W_RTK_PD_UMA,	SELECT_BOARD_ID_LEVEL8_L, 	SELECT_BOARD_ID_LEVEL8_H,
		ADP_BARL_45W,				UMA,						RTK_PD
	},  /* Level 8, Range: 0.8232V ~ 0.4951V */
	{
		ADLN_CPU_15W_RTK_PD_UMA,  SELECT_BOARD_ID_LEVEL9_L, 	SELECT_BOARD_ID_LEVEL9_H,
		ADP_BARL_45W,				UMA,						RTK_PD
	},  /* Level 9, Range: 0.4922V ~ 0V */
};

/*
 * The function of reading board ID in early boot
 */
void init_get_board_hwid(void)
{
	u8Board_Id = NULL_BOARDID;
#ifndef FORCE_BOARD
	UINT8 index,u8_pd_port;
	u8_pd_port = 0;
#endif
#ifdef FORCE_BOARD
	u8Board_Id = GPU_ID1_NV_GN21_X4;
	u8Suitable_Adapter_Id = ADP_BARL_230W;
	u8GPU_TYPE = NV_GN21;
	System_Pd_type = TI_PD;
#else
	/* Init ADC2 and read ADC value */
	get_ADC_value(2, &ECWTemp0);
	GPCRI2 = ALT;
	u16Fix_Avg_ADC2 = ECWTemp0;

	for (index =0; index < (sizeof(Board_ID_TBL)/sizeof(sBoardID)); index++)
	{
		/* To set u8Board_Id if the ADC value has met */
		if (u16Fix_Avg_ADC2 >= Board_ID_TBL[index].u16Low_limit
				&& u16Fix_Avg_ADC2 <= Board_ID_TBL[index].u16High_limit)
		{
			u8Board_Id = Board_ID_TBL[index].u8Level;
			u8Suitable_Adapter_Id = Board_ID_TBL[index].u8Adapter_id;
			//u8Adapter_Id=u8Suitable_Adapter_Id;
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
	case RPL_CPU_RTK_PD_DIS:
	case RPL_CPU_CC_LOGIC_DIS: 	/* RPL-U 15W DIS */
		/* define 86C to assert alarm */
		u16hw_vc_limit = 0x0134;
		break;

	case RPL_CPU_RTK_PD_UMA:
	case RPL_CPU_CC_LOGIC_UMA:

		/* RPL-P 28W/RPL-U 15W UMA/RPL-H 45W */
		switch (u8CPU_ID)
		{
		case RPL_H : /* RPL-H45W UMA*/
			/* define 86C to assert alarm */
			u16hw_vc_limit = 0x0134;
			break;

		case RPL_P : /* RPL-P 28W UMA */
			/* define 83C to assert alarm */
			u16hw_vc_limit = 0x014D;
			break;

		default:	/* RPL-U 15W UMA */
			/* define 83C to assert alarm */
			u16hw_vc_limit = 0x014D;
			break;
		}

		break;

	case ADLN_CPU_6W_RTK_PD_UMA:
	case ADLN_CPU_6W_CC_LOGIC_UMA:	/* ADL-N 6W */
		/* define 68C to assert alarm */
		u16hw_vc_limit = 0x0E1;
		break;

	case ADLN_CPU_15W_RTK_PD_UMA:
	case ADLN_CPU_15W_CC_LOGIC_UMA:	/* ADL-N 15W */
		/* define 92C to assert alarm */
		u16hw_vc_limit = 0x0106;
		break;

	default:
		/* define 83C to assert alarm */
		u16hw_vc_limit = 0x014D;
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

	/* if Factroy simulate shutdown point is 0, load default setting !! */
	switch (u8Board_Id)
	{
	case RPL_CPU_RTK_PD_DIS:
	case RPL_CPU_CC_LOGIC_DIS:	/* RPL-U 15W DIS */
		/* define 86C to assert alarm */
		u16hw_vc_limit = 0x0134;
		break;

	case RPL_CPU_RTK_PD_UMA:
	case RPL_CPU_CC_LOGIC_UMA:
		switch (u8CPU_ID)
		{
		case RPL_H : /* RPL-H45W UMA*/
			/* define 86C to assert alarm */
			u16hw_vc_limit = 0x0134;
			break;

		case RPL_P : /* RPL-P 28W UMA */
			/* define 83C to assert alarm */
			u16hw_vc_limit = 0x014D;
			break;

		default:	/* RPL-U 15W UMA */
			/* define 83C to assert alarm */
			u16hw_vc_limit = 0x014D;
			break;
		}

		break;

	case ADLN_CPU_6W_RTK_PD_UMA:
	case ADLN_CPU_6W_CC_LOGIC_UMA:	/* ADL-N 6W */
		/* define 68C to assert alarm */
		u16hw_vc_limit = 0x01E1;
		break;

	case ADLN_CPU_15W_RTK_PD_UMA:
	case ADLN_CPU_15W_CC_LOGIC_UMA:	/* ADL-N 15W */
		/* define 92C to assert alarm */
		u16hw_vc_limit = 0x0106;
		break;

	default:
		/* define 83C to assert alarm */
		u16hw_vc_limit = 0x014D;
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
	/*
	 * Added W/A to correct suitable smart adapter ID for RPL-U 15W as RPL-P/U use the same board ID.
	 */
	if (((u8Board_Id == RPL_CPU_RTK_PD_UMA) || (u8Board_Id == RPL_CPU_CC_LOGIC_UMA)) && (u8CPU_ID == 0x01))
	{
		if (u8Suitable_Adapter_Id != ADP_BARL_45W)
		{
			u8Suitable_Adapter_Id = ADP_BARL_45W;

			if (IS_MASK_SET(u8Power_Flag1,adapter_in))
			{
				u8Smart_Adapter_Id = u8Adapter_Id + (u8Suitable_Adapter_Id << 4);
				SetBarrelAdpOCP();
			}
		}
	}
}

/*
 * Check GPU id is descrete to control GPU Dx-state
 */
UINT8 GetGpuIdToDxState(void)
{
	UINT8 u8Non_gpu_exist = 0;

	if ((u8Board_Id == RPL_CPU_RTK_PD_DIS) || (u8Board_Id == RPL_CPU_CC_LOGIC_DIS))
	{
		u8Non_gpu_exist = 1;
	}

	return u8Non_gpu_exist;
}

/*
 *
 */
UINT8 GetIec62368ValidProject(void)
{
	if ((u8Board_Id != RPL_CPU_RTK_PD_UMA) && (u8Board_Id != RPL_CPU_CC_LOGIC_UMA))
	{
		return 1;
	}

	return 0;
}

void HookSetBatOCPLimit(void)
{
	u8Bat_Ocp_Peak = DC3648_Peak;
	u16Bat_Ocp_HiLimit = DC3648;
	u16Bat_Ocp_LoLimit = DC3648_R;

	if (u16BAT1_DCap >= 3648)
	{
		if ((u8Board_Id == RPL_CPU_RTK_PD_DIS) || (u8Board_Id == RPL_CPU_CC_LOGIC_DIS))
		{
			u8Bat_Ocp_Peak = DC3648_DIS_Peak;
			u16Bat_Ocp_HiLimit = DC3648_DIS;
			u16Bat_Ocp_LoLimit = DC3648_DIS_R;
		}
	}
}