/*
 * TITLE: OEM_ESPI_IF.C - eSPI function routine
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



#if (ESPI_INTERFACE_SUPPORT)
/*
 * @subroutine - EC_ACK_eSPI_Reset
 * @function - EC_ACK_eSPI_Reset
 * @upstream - By call
 * @input    - None
 * @return   - None
 * @note     -
 * Peripheral channel is reset when eSPI Host Bridge is reset by Platform
 * Reset (PLTRST#). Prior to PLTRST# assertion, eSPI master and slave complete
 * the HOST_RST_WARN and HOST_RST_ACK Virtual Wires handshake. After sending
 * the HOST_RST_ACK, eSPI slave must not send any Peripheral channel
 * transaction, nor any host domain Virtual Wires (i.e. Virtual Wires reset
 * by PLTRST#) such as SMI#, SCI#, RCIN# or IRQ. Until PLTRST# is
 * non-assertion, no transaction shall occur on eSPI peripheral channel and
 * no host domain Virtual Wires shall be sent from eSPI master or slave.
 * eSPI peripheral channel is enabled by default after PLTRST# non-assertion.
 */

/*
 * Completed eSPI OOB channel
 */
void EC_Completed_eSPI_Boot(void)
{
	if (VWIDX5!= (F_IDX5_SLAVE_BOOT_LOAD_STATUS_VALID +
				  F_IDX5_SLAVE_BOOT_LOAD_DONE_VALID +
				  F_IDX5_SLAVE_BOOT_LOAD_STATUS +
				  F_IDX5_SLAVE_BOOT_LOAD_DONE))
	{
		if (IS_MASK_SET(EC310F, F_VW_CHN_ENABLE))
		{
			if (IS_MASK_SET(EC310F, F_VW_CHN_READY))
			{
				VWIDX5 = (F_IDX5_SLAVE_BOOT_LOAD_STATUS_VALID +
						  F_IDX5_SLAVE_BOOT_LOAD_DONE_VALID +
						  F_IDX5_SLAVE_BOOT_LOAD_STATUS +
						  F_IDX5_SLAVE_BOOT_LOAD_DONE);
#ifdef AMD_FW18_WA
				/* Disable FW18 Watchdog Timer when eSPI channel enable */
				ClearFW18EcWatchdog();
#endif
			}
		}
	}

	/*
	 * Configure SUS_WARN pin
	 */
	if (IS_MASK_SET(VWIDX41, F_IDX41_SUS_WARN))
	{
		if (IS_MASK_SET(VWIDX41, F_IDX41_VALID))
		{
			VWIDX40 |= F_IDX40_SUSACK + F_IDX40_VALID;
		}
	}
}

/*
 * Configure PCH WARN and return ACK if WARN
 */
void EC_ACK_eSPI_Reset(void)
{
	if (IS_MASK_SET(VWIDX7, F_IDX7_HOST_RST_WARN))
	{
		VWIDX6 |= (F_IDX6_HOST_RST_ACK_VALID+ F_IDX6_HOST_RST_ACK);
	}

	if (IS_MASK_SET(VWIDX3, F_IDX3_OOB_RST_WARN))
	{
		VWIDX4 = (F_IDX4_OOB_RST_ACK_VALID+F_IDX4_OOB_RST_ACK);
	}

	EC_Completed_eSPI_Boot();
}

/*
 *
 */
BYTE PF_INIT_PMIO(void)
{
	VWIDX4 = (F_IDX4_PME_VALID +
			  F_IDX4_WAKE_VALID +
			  F_IDX4_PME +
			  F_IDX4_WAKE);
	//VWIDX2 = 0x70;
	return 0;
}

#if (0)
/*
 *
 */
void EC_ACK_eSPI_SUS_WARN(void)
{
	if (IS_MASK_SET(REG_32A6, BIT3))
	{
		VWIDX40 = (F_IDX40_VALID + F_IDX40_SUSACK);
		REG_32A6 = 0x0F;
	}
}

/*
 *
 */
BYTE EC_Chk_eSPI_BootLoad(void)
{
	BYTE ret = 0;

	if (IS_MASK_SET(VWREG_0F, F_VW_CHN_ENABLE))
	{
		if (IS_MASK_SET(VWREG_0F, F_VW_CHN_READY))
		{
			VWIDX5 = (F_IDX5_SLAVE_BOOT_LOAD_STATUS_VALID +
					  F_IDX5_SLAVE_BOOT_LOAD_DONE_VALID +
					  F_IDX5_SLAVE_BOOT_LOAD_STATUS +
					  F_IDX5_SLAVE_BOOT_LOAD_DONE);
			ret++;
			SET_MASK(u8ESPI_Status,VM_BOOT_DONE);
		}
	}

	if (IS_MASK_SET(VWIDX41, F_IDX41_SUS_WARN))
	{
		if (IS_MASK_SET(VWIDX41, F_IDX41_VALID))
		{
			VWIDX40 |= F_IDX40_SUSACK + F_IDX40_VALID;
			ret++;
		}
	}

	if (ret == 2)
	{
		return 1;
	}

	return 0;
}
#endif

/*
 * Check eSPI Platform Reset
 * ESPI status remain time ~ 10 ms
 */
void EC_Chk_eSPI_Pltrst(void)
{
	if (IS_MASK_CLEAR(VWIDX3, F_IDX3_PLTRST))
	{
		if (IS_MASK_CLEAR(u8ESPI_Status, VM_PLTRST_LOW))
		{
			SET_MASK(u8ESPI_Status, VM_PLTRST_LOW);
		}
	}
	else
	{
		if (IS_MASK_SET(u8ESPI_Status, VM_PLTRST_LOW))
		{
			CLEAR_MASK(u8ESPI_Status, VM_PLTRST_LOW);
			SET_MASK(u8EVT_Status1, LPCReset);
		}
	}
}
#endif

/*
 * The task for read CPU/APU temperature pass to clear fail counter and flag
 */
void CpuReadPassTask(void)		// [CHECKED]
{
	u8CPU_Temp_FailCount = 0x00;
	CLEAR_MASK(u8Thermal_Flag, ReadCPUError);
}

/*
 * The task for read CPU/APU termperature fail to counting. when fail times over
 * limit, EC need pretect system follow thermal design.
 */
void CpuReadFailTask(void)		// [CHECKED]
{
	if (IS_MASK_CLEAR(u8Thermal_Flag, ReadCPUError))
	{
		if (++u8CPU_Temp_FailCount >= T_CPUT_READ_FAIL_COUNTER)
		{
			//moMo [Add] 20160726_1+
			/*
			switch((CPUTjmax))
			{
				case CPU_Tjmax_85W:
					CPU_temp = Read_CPU_Error_Tjmax_85W;

					if (IS_MASK_SET(ThermalFlag, DaulCoreThermalSensor))
					{
						CPU_temp2 = Read_CPU_Error_Tjmax_85W;
					}
					break;

				case CPU_Tjmax_90W:
					CPU_temp = Read_CPU_Error_Tjmax_90W;

					if (IS_MASK_SET(ThermalFlag, DaulCoreThermalSensor))
					{
						CPU_temp2 = Read_CPU_Error_Tjmax_90W;
					}
					break;

				case CPU_Tjmax_100W:
					CPU_temp = Read_CPU_Error_Tjmax_100W;

					if (IS_MASK_SET(ThermalFlag, DaulCoreThermalSensor))
					{
						CPU_temp2 = Read_CPU_Error_Tjmax_100W;
					}
					break;

				case CPU_Tjmax_105W:
					CPU_temp = Read_CPU_Error_Tjmax_105W;

					if (IS_MASK_SET(ThermalFlag, DaulCoreThermalSensor))
					{
						CPU_temp2 = Read_CPU_Error_Tjmax_105W;
					}
					break;

				default:
					CPU_temp = Read_CPU_Error_Tjmax_100W;

					if (IS_MASK_SET(ThermalFlag, DaulCoreThermalSensor))
					{
						CPU_temp2 = Read_CPU_Error_Tjmax_100W;
					}
					break;
			}
			*/
			//moMo [Add] 20160726_1-
			SET_MASK(u8Thermal_Flag, ReadCPUError);
		}
	}
}

