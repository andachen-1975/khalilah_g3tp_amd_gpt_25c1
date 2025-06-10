/**
 * @file
 * @copyright Copyright (c) Quanta Computer Inc. All rights reserved.
 * @brief OEM eSPI header file for eSPI access.
 *
 * This header provides the necessary definitions, macros, and function
 * declarations to facilitate access and communication over the Enhanced
 * Serial Peripheral Interface (eSPI) in OEM-specific implementations.
 * It is intended for use in Quanta OEM firmware and hardware abstraction
 * layers, enabling standardized and efficient eSPI operations.
 *
 * @note This file is proprietary and confidential. Unauthorized copying,
 *       distribution, or disclosure is strictly prohibited.
 */

#ifndef COM_ESPI_H_
#define COM_ESPI_H_


extern void Process_eSPI_OOB_Data(void);
extern void check_erpmc_oob_commands(void);

#endif

