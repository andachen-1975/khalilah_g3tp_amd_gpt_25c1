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

/**
 * @brief Signals the completion of the eSPI boot process and configures the SUS_WARN pin.
 *
 * This function checks if the eSPI boot status indicators are set correctly.
 * If not, and if the eSPI channel is enabled and ready, it sets the appropriate
 * status flags to indicate that the boot process is complete. Optionally, if
 * the AMD_FW18_WA macro is defined, it disables the FW18 Watchdog Timer.
 *
 * Additionally, the function configures the SUS_WARN pin by checking its status
 * and validity, and sets the corresponding acknowledgment and valid flags.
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

/**
 * @brief Acknowledges eSPI reset events and signals completion of eSPI boot.
 *
 * This function checks for host and OOB (Out-Of-Band) reset warnings by examining
 * specific status flags. If a host reset warning is detected, it sets the corresponding
 * acknowledgment and valid bits. Similarly, if an OOB reset warning is detected, it sets
 * the appropriate acknowledgment and valid bits for OOB reset. After handling the reset
 * acknowledgments, it calls a function to indicate that the eSPI boot process is complete.
 *
 * Registers/Flags used:
 * - VWIDX7, F_IDX7_HOST_RST_WARN: Host reset warning flag.
 * - VWIDX6, F_IDX6_HOST_RST_ACK_VALID, F_IDX6_HOST_RST_ACK: Host reset acknowledgment.
 * - VWIDX3, F_IDX3_OOB_RST_WARN: OOB reset warning flag.
 * - VWIDX4, F_IDX4_OOB_RST_ACK_VALID, F_IDX4_OOB_RST_ACK: OOB reset acknowledgment.
 *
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

/**
 * @brief Initializes the PMIO (Power Management I/O) related registers.
 *
 * This function sets the VWIDX4 register with a combination of flags:
 * F_IDX4_PME_VALID, F_IDX4_WAKE_VALID, F_IDX4_PME, and F_IDX4_WAKE.
 * These flags are typically used to configure power management events
 * such as Power Management Event (PME) and Wake signals.
 *
 * @return Always returns 0.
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
/**
 * @brief Acknowledge eSPI Suspend Warning.
 *
 * This function checks if the suspend warning bit (BIT3) is set in the REG_32A6 register.
 * If set, it sets the VWIDX40 register with a combination of F_IDX40_VALID and F_IDX40_SUSACK flags,
 * and then clears the lower 4 bits of REG_32A6 by writing 0x0F.
 *
 * This is typically used to acknowledge and handle eSPI suspend warning events.
 */
void EC_ACK_eSPI_SUS_WARN(void)
{
	if (IS_MASK_SET(REG_32A6, BIT3))
	{
		VWIDX40 = (F_IDX40_VALID + F_IDX40_SUSACK);
		REG_32A6 = 0x0F;
	}
}

/**
 * @brief Checks the eSPI Boot Load status and handles related status flags.
 *
 * This function verifies the status of the eSPI boot load process by checking
 * specific hardware registers and flags. It performs the following actions:
 * - Checks if the eSPI channel is enabled and ready. If so, updates status registers
 *   and sets the VM_BOOT_DONE flag in the eSPI status variable.
 * - Checks for a suspend warning and its validity. If both are set, acknowledges
 *   the suspend warning by updating the appropriate register.
 * - Returns 1 if both the boot load and suspend warning conditions are met,
 *   otherwise returns 0.
 *
 * @return BYTE Returns 1 if both boot load and suspend warning conditions are met, 0 otherwise.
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

/**
 * @brief Checks the eSPI Platform Reset (PLTRST) signal and updates status flags.
 *
 * This function monitors the PLTRST signal by evaluating the VWIDX3 register and the F_IDX3_PLTRST mask.
 * - If PLTRST is low and the VM_PLTRST_LOW status is not set, it sets the VM_PLTRST_LOW flag in u8ESPI_Status.
 * - If PLTRST is high and the VM_PLTRST_LOW status is set, it clears the VM_PLTRST_LOW flag in u8ESPI_Status
 *   and sets the LPCReset event flag in u8EVT_Status1.
 *
 * This function is typically used to synchronize internal status and event flags with the hardware PLTRST signal.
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

/**
 * @brief Performs the CPU read pass task.
 *
 * This function resets the CPU temperature failure count and clears the
 * ReadCPUError flag in the thermal flag variable. It is typically used to
 * initialize or reset the CPU thermal monitoring state.
 *
 * Globals Modified:
 * - u8CPU_Temp_FailCount: Reset to 0.
 * - u8Thermal_Flag: ReadCPUError bit is cleared.
 */
void CpuReadPassTask(void)		// [CHECKED]
{
	u8CPU_Temp_FailCount = 0x00;
	CLEAR_MASK(u8Thermal_Flag, ReadCPUError);
}

/**
 * @brief Handles CPU temperature read failure logic.
 *
 * This function monitors the CPU temperature read process. If the CPU temperature
 * read fails consecutively for a number of times defined by T_CPUT_READ_FAIL_COUNTER,
 * it sets the ReadCPUError flag in u8Thermal_Flag to indicate a persistent read error.
 *
 * The function increments the u8CPU_Temp_FailCount counter on each failure and checks
 * if it exceeds the threshold. If so, it sets the error flag. There is commented-out
 * code for handling different CPU Tjmax values and dual-core thermal sensors, which
 * is currently not active.
 *
 * Preconditions:
 * - u8Thermal_Flag, u8CPU_Temp_FailCount, and T_CPUT_READ_FAIL_COUNTER must be defined.
 * - IS_MASK_CLEAR and SET_MASK macros must be available.
 *
 * Side Effects:
 * - May modify u8CPU_Temp_FailCount and u8Thermal_Flag.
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

