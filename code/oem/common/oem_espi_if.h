/**
 * @file
 * @copyright Copyright (c) Quanta Computer Inc. All rights reserved.
 * @brief OEM eSPI HAL header file for EC eSPI access.
 *
 * This header provides the hardware abstraction layer (HAL) interface definitions
 * for accessing the Embedded Controller (EC) via the Enhanced Serial Peripheral Interface (eSPI).
 * It contains function prototypes, macros, and data structures required for OEM-specific
 * eSPI operations, enabling communication between the host and EC in Quanta platforms.
 *
 * The APIs defined in this file are intended for use by firmware and system software
 * to facilitate reliable and efficient eSPI transactions, event handling, and protocol management.
 *
 * @note This file is proprietary and confidential. Unauthorized copying or distribution
 *       of this file, via any medium, is strictly prohibited.
 */
#ifndef OEM_ESPI_IF_H
#define OEM_ESPI_IF_H

#define T_CPUT_READ_FAIL_COUNTER    60      // Re-try 60 times

#if (ESPI_INTERFACE_SUPPORT)
	extern BYTE PF_INIT_PMIO(void);
	extern void EC_ACK_eSPI_Reset(void);
	//extern void EC_ACK_eSPI_SUS_WARN(void);
	//extern BYTE EC_Chk_eSPI_BootLoad(void);
	extern void EC_Chk_eSPI_Pltrst(void);
#endif

extern void CpuReadPassTask(void);
extern void CpuReadFailTask(void);
#endif

