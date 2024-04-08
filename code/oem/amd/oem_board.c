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
	return 0x0148;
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
	switch (u8Board_Id)
	{
	case GPU_ID1_NV_GN21_X4:
	case GPU_ID2_NV_GN21_X2:
		switch (u8Thermal_Mode & 0x0F)
		{
		case Performance_Mode:
			u8apu_stm_limit_index= 2*2+2;
			break;

		case Normal_Mode :
			u8apu_stm_limit_index= 2*2+1;
			break;
		}

		break;

	case GPU_ID3_NV_GN20P0_R_K2:
		switch (u8Thermal_Mode & 0x0F)
		{
		case Performance_Mode:
			u8apu_stm_limit_index= 2*1+2;
			break;

		case Normal_Mode :
			u8apu_stm_limit_index= 2*1+1;
			break;
		}

		break;

	case GPU_ID5_NV_GN20_S7_B_HPT:
		switch (u8Thermal_Mode & 0x0F)
		{
		case Normal_Mode :
			u8apu_stm_limit_index=1;
			break;
		}

		break;
	}

	return u8apu_stm_limit_index;
}