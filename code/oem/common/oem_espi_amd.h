/**
 * @file
 * @copyright Copyright (c) Quanta Computer Inc. All rights reserved.
 * 
 * @brief OEM eSPI AMD EC access header file.
 *
 * This header provides definitions and function prototypes for accessing the Embedded Controller (EC)
 * via the Enhanced Serial Peripheral Interface (eSPI) on AMD platforms. It is intended for use in OEM
 * firmware and software development, enabling communication and control of EC features through eSPI.
 * The APIs defined herein facilitate low-level hardware interactions, register access, and protocol
 * management specific to Quanta's AMD-based platforms.
 *
 * @note This file is proprietary and confidential. Unauthorized copying, distribution, or disclosure
 * of this file or its contents is strictly prohibited.
 */
#ifndef OEM_ESPI_AMD_H
#define OEM_ESPI_AMD_H

#if (PLATFORM_ID == AMD_PLATFORM)


	#if (ESPI_INTERFACE_SUPPORT)

		extern UINT8 ApuEspiSocInZx(void);

	#endif
#endif


#endif

