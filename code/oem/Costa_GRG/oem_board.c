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

#if (CONFIG_RICHTEK_RT3676)
const struct board_pmic_fw_info_struct board_pmic_info[3]=
{
	{0,"OPEL_HPT"},
	{1,"OPEN_GPT"},
	{2,"OPEM_HPT"},
};
#endif

const sBoardID Board_ID_TBL[]=
{
	/*  Lv,             		lo_limit,            		Hi_limit, 					Barrel Id,     	GPU Id,		PD Id 		*/
	{	APU_GRG_TI_PD_UMA_45W,	SELECT_BOARD_ID_LEVEL1_L, 	SELECT_BOARD_ID_LEVEL1_H,	System_45W,		UMA,		TI_PD	},  /* Level 1, Range: 3V ~ 2.8096V */
	{	APU_GRG_TI_PD_UMA_65W, 	SELECT_BOARD_ID_LEVEL2_L, 	SELECT_BOARD_ID_LEVEL2_H,	System_65W,		UMA, 		TI_PD	},  /* Level 2, Range: 2.8066V ~ 2.4756V */
	{	APU_GRG_TI_PD_UMA_100W,	SELECT_BOARD_ID_LEVEL3_L, 	SELECT_BOARD_ID_LEVEL3_H,	System_100W,	UMA,		TI_PD	},  /* Level 3, Range: 2.4727V ~ 2.1445V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL4_L, 	SELECT_BOARD_ID_LEVEL4_H,	System_65W,		UMA,		RTK_PD	},  /* Level 4, Range: 2.1416V ~ 1.8164V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL5_L, 	SELECT_BOARD_ID_LEVEL5_H,	System_45W,		UMA,		RTK_PD	},  /* Level 5, Range: 1.8135V ~ 1.4854V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL6_L, 	SELECT_BOARD_ID_LEVEL6_H,	System_200W,	UMA,		RTK_PD	},  /* Level 6, Range: 1.4824V ~ 1.1572V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL7_L, 	SELECT_BOARD_ID_LEVEL7_H,	System_65W,		UMA,		NONE_PD	},  /* Level 7, Range: 1.1543V ~ 0.8262V */
	{	NULL_BOARDID,			SELECT_BOARD_ID_LEVEL8_L, 	SELECT_BOARD_ID_LEVEL8_H,	System_65W,		UMA,		NONE_PD	},  /* Level 8, Range: 0.8232V ~ 0.4951V */
	{	NULL_BOARDID,  			SELECT_BOARD_ID_LEVEL9_L, 	SELECT_BOARD_ID_LEVEL9_H,	System_65W,		UMA,		NONE_PD	},  /* Level 9, Range: 0.4922V ~ 0V */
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
			u8PD_IC_TYPE = Board_ID_TBL[index].u8Pd_id;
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
	UINT16 hw_shutdown_temp = 0x019B;	/* Thermal Table 1 percent of 82'c */

	if (IS_MASK_SET(u8SYS_MISC4, ace_17))
	{
		hw_shutdown_temp = 0x019B;	/* Thermal Table 1 percent of 82'c */
	}

	return hw_shutdown_temp;
}

/*
 * Setup EC internal hardware voltage compare function by factory
 */
UINT16 SetupHwVcLimitFactory(void)
{
	return 0x0148;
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
		case performance_mode:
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
		case performance_mode:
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
	switch (u8BAT1_Cell)
	{
	case 2 : /* 68 WHR battery*/
		if (u8SUITABLE_ADAPTER_ID == System_45W)
		{
			u8SUITABLE_ADAPTER_ID = System_65W;
			u8SMART_ADAPTER_ID = u8Adapter_Id + (u8SUITABLE_ADAPTER_ID << 4);
			SetPDAdpOcpMode();
		}

		if (SystemIsS0 && IS_MASK_SET(u8SYS_MISC1, acpi_os))
		{
			u8APML_Update_Time = 2;
		}

		break;

	case 3 : /* 41 WHR battery*/
	default :
		if (SystemIsS0 && IS_MASK_SET(u8SYS_MISC1, acpi_os))
		{
			u8APML_Update_Time = 2;
		}

		break;
	}
}
#endif

#if (CONFIG_RICHTEK_RT3676)
UINT8 get_board_select_index(void)
{
#if ((PROJECT_PLATFORM == OPP_0B3_GRG) || (PROJECT_PLATFORM == OPP_0B3_KRK))
	u16RT_CRC_Value = 0x0253;
	return 1;
#elif (PROJECT_PLATFORM == OPP_0B3_HPT)

	if (u8Board_Id == APU_GRG_TI_PD_UMA_100W)
	{
		u16RT_CRC_Value = 0x0190;
		return 2;
	}

	u16RT_CRC_Value = 0x01B4;
	return 0;
#endif
}

void HookRT_FW_Offset(void)
{
#if ((PROJECT_PLATFORM == OPP_0B3_GRG) || (PROJECT_PLATFORM == OPP_0B3_KRK))
	/* APU GPT */
	RT_Set_Page(RT3676_PAGE0);
	RT_Write_Reg(RT3676_NVM_Offset_REG, RT_WORD, 0x05, 0x00);
	RT_Set_Page(RT3676_PAGE1);
	RT_Write_Reg(RT3676_NVM_Offset_REG, RT_WORD, 0x05, 0x00);
	RT_Set_Page(RT3676_PAGE2);
	RT_Write_Reg(RT3676_NVM_Offset_REG, RT_WORD, 0x06, 0x00);
#elif (PROJECT_PLATFORM == OPP_0B3_HPT)

	if (u8Board_Id == APU_GRG_TI_PD_UMA_45W)
	{
		/* APU HPT 15W*/
		RT_Set_Page(RT3676_PAGE0);
		RT_Write_Reg(RT3676_NVM_Offset_REG, RT_WORD, 0x05, 0x00);
		RT_Set_Page(RT3676_PAGE1);
		RT_Write_Reg(RT3676_NVM_Offset_REG, RT_WORD, 0x03, 0x00);
		RT_Set_Page(RT3676_PAGE2);
		RT_Write_Reg(RT3676_NVM_Offset_REG, RT_WORD, 0x06, 0x00);
	}
	else
	{
		/* APU HPT 45W*/
		RT_Set_Page(RT3676_PAGE0);
		RT_Write_Reg(RT3676_NVM_Offset_REG, RT_WORD, 0x04, 0x00);
		RT_Set_Page(RT3676_PAGE2);
		RT_Write_Reg(RT3676_NVM_Offset_REG, RT_WORD, 0x06, 0x00);
	}

	// RT_Set_Page(RT3676_PAGE2);
	// RT_Write_Reg(RT3676_VOUT_CMD, RT_WORD, 0x97, 0x00);
	// RT_Write_Reg(RT3676_EN_VFIX_CMD, RT_WORD, 0x00, 0x08);
#endif
}
#endif