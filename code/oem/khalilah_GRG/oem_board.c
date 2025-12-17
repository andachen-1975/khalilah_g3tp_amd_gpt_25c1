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
	/*  Lv,             		lo_limit,            		Hi_limit, 					Barrel Id,     	GPU Id,		PD Id 		*/
	{	APU_GRG_TI_PD_GN22,		SELECT_BOARD_ID_LEVEL1_L, 	SELECT_BOARD_ID_LEVEL1_H,	System_200W,	NV_GN22,	TI_PD	},  /* Level 1, Range: 3V ~ 2.8096V */
	{	NULL_BOARDID, 			SELECT_BOARD_ID_LEVEL2_L, 	SELECT_BOARD_ID_LEVEL2_H,	System_200W,	NV_GN21, 	TI_PD	},  /* Level 2, Range: 2.8066V ~ 2.4756V */
	{	APU_GRG_TI_PD_GN22,		SELECT_BOARD_ID_LEVEL3_L, 	SELECT_BOARD_ID_LEVEL3_H,	System_200W,	NV_GN22,    TI_PD	},  /* Level 3, Range: 2.4727V ~ 2.1445V */
	{	APU_GRG_TI_PD_GN22_200W,SELECT_BOARD_ID_LEVEL4_L, 	SELECT_BOARD_ID_LEVEL4_H,	System_200W,	NV_GN22,	TI_PD	},  /* Level 4, Range: 2.1416V ~ 1.8164V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL5_L, 	SELECT_BOARD_ID_LEVEL5_H,	System_45W,		UMA,		NONE_PD	},  /* Level 5, Range: 1.8135V ~ 1.4854V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL6_L, 	SELECT_BOARD_ID_LEVEL6_H,	System_200W,	NV_GN21,	TI_PD	},  /* Level 6, Range: 1.4824V ~ 1.1572V */
	{	APU_GRG_TI_PD_GN22,		SELECT_BOARD_ID_LEVEL7_L, 	SELECT_BOARD_ID_LEVEL7_H,	System_200W,	NV_GN22,	TI_PD   },  /* Level 7, Range: 1.1543V ~ 0.8262V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL8_L, 	SELECT_BOARD_ID_LEVEL8_H,	System_45W,		UMA,		RTK_PD	},  /* Level 8, Range: 0.8232V ~ 0.4951V */
	{	NULL_BOARDID,  			SELECT_BOARD_ID_LEVEL9_L, 	SELECT_BOARD_ID_LEVEL9_H,	System_45W,		UMA,		RTK_PD	},  /* Level 9, Range: 0.4922V ~ 0V */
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
	u8Board_Id = GPU_ID1_NV_GN21_X4;
	u8SUITABLE_ADAPTER_ID = System_230W;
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
	u8PMIC_MPS_Id = K_BOARD_ID_G3WP;
	//	switch (u8Board_Id)
	//	{
	//	case APU_KRK_STX_TI_PD_GN22 :
	//		u8PMIC_MPS_Id = K_BOARD_ID_G3TQ;
	//		break;
	//	}
}

/*
 * Setup EC internal hardware voltage compare function by project and board
 */
UINT16 SetupHwVcLimit(void)
{
#ifdef THERMISTOR_2ND_SOURCE
	UINT16 hw_shutdown_temp = 0x12F;	/* Thermal Table 80'C */
	//hw_shutdown_temp = 0x10B;			/* Thermal Table 85'C */
#else
	UINT16 hw_shutdown_temp = 0x1AC;	/* Thermal Table 80'C */
	//	hw_shutdown_temp = 0x181;		/* Thermal Table 85'C */
#endif
	return hw_shutdown_temp;
}

/*
 * Setup EC internal hardware voltage compare function by factory
 */
UINT16 SetupHwVcLimitFactory(void)
{
#ifdef THERMISTOR_2ND_SOURCE
	return 0x0DD;						/* Thermal Table 92.5'C */
#else
	return 0x0148;						/* Thermal Table 92.5'C */
#endif
}

/*
 * Check GPU id is descrete to control GPU Dx-state
 */
UINT8 GetGpuIdToDxState(void)
{
	return 0x01;
}

/*
 * Get AMD STT Power Limit table index of board id
 */
UINT8 GetStmLimitIndex(void)
{
	UINT8 u8apu_stm_limit_index = 0;

	/* GPU turn on */
	switch (u8GPU_ID)
	{
	case NV_GN21_X4:
	case NV_GN21_X2:
		switch (u8THERMAL_MODE & 0x0F)
		{
		case extreme_mode :
		case performance_mode :
			u8apu_stm_limit_index= 2*2+2;
			break;

		case balance_mode :
			u8apu_stm_limit_index= 2*2+1;
			break;
		}

		break;

	case NV_GN20_P0_R_K2:
		switch (u8THERMAL_MODE & 0x0F)
		{
		case extreme_mode :
		case performance_mode :
			u8apu_stm_limit_index= 2*1+2;
			break;

		case balance_mode :
			u8apu_stm_limit_index= 2*1+1;
			break;
		}

		break;

	case NV_GN20_S7_B:
		switch (u8THERMAL_MODE & 0x0F)
		{
		case balance_mode :
			u8apu_stm_limit_index=1;
			break;
		}

		break;
	}

	return u8apu_stm_limit_index;
}

/*
 *
 */
UINT8 GetIec62368ValidProject(void)
{
	return 0x00;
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

/**
 * @brief Hook function to configure platform OCP (Over Current Protection) limit based on thermal sensor type
 *
 * This function determines the appropriate system power configuration (230W or 200W) based on
 * the thermal sensor type (IR sensor or thermistor), updates the smart adapter ID, and sets
 * the PD adapter OCP mode. If the system is in S0 state and ACPI OS is active, it also
 * triggers an APML update.
 *
 * @note When IR_Sensor is used, the system is configured for 230W power limit
 * @note When Thermistor is used (or default case), the system is configured for 200W power limit
 * @note The smart adapter ID is composed of the adapter ID and suitable adapter ID
 *
 * @param None
 * @return None
 *
 * @see SetPDAdpOcpMode()
 */
void HookPlatformOCPLimit(void)
{
	switch (u8Thermal_Id)
	{
	case Use_IR_Sensor : /* 230 W system */
		u8SUITABLE_ADAPTER_ID = System_230W;
		break;

	case Use_Thermistor : /* 200 W system */
	default :
		u8SUITABLE_ADAPTER_ID = System_200W;
		break;
	}

	u8SMART_ADAPTER_ID = u8Adapter_Id + (u8SUITABLE_ADAPTER_ID << 4);

	if (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PortEnable)
			&& Is_Pd_Port_Enable())
	{
		SetPDAdpOcpMode();
	}
	else
	{
		SetBarrelAdpOCP();
	}

	if (SystemIsS0 && IS_MASK_SET(u8SYS_MISC1, acpi_os))
	{
		u8APML_Update_Time = 2;
	}
}