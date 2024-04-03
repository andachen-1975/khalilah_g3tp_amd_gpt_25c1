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