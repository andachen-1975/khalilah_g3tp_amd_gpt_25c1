/**
 * @file
 * @copyright Copyright (c) Quanta Computer Inc. All rights reserved.
 * 
 * @brief
 * This header file defines the OEM eRPMC (Embedded Remote Power Management Controller) types
 * and related structures for use in Quanta's hardware platforms. The types declared herein
 * are intended for integration with eRPMC firmware and software components, enabling
 * standardized communication and control interfaces between system firmware and the eRPMC
 * hardware. All definitions are proprietary to Quanta and must not be redistributed or
 * modified without explicit permission.
 *
 * @note
 * This file is part of the Quanta OEM eRPMC SDK and is subject to the terms and conditions
 * outlined in the accompanying license agreement.
 */

#ifndef OEM_ERPMC_TYPE_H
#define OEM_ERPMC_TYPE_H
#include <com_counter_type.h>

//*****************************************************************************
typedef volatile struct _eRPMC_INFO
{
	BYTE Root_Key_Reg_Init_State; // 1, Root key init. state
	BYTE HMAC_Key_Reg_Init_State; // 1, HMAC key init. state
	BYTE MC_Init_State; // 1, Monotonic Counter init. state
	BYTE reserved; // 1

	DWORD CountData; // 4, counter value

	tsPAGE_INFO Counter_L; // 8 bytes, address, pattern, value
	tsPAGE_INFO Counter_M; // 8 bytes, address, pattern, value
	tsPAGE_INFO Counter_H; // 8 bytes, address, pattern, value

	BYTE HMAC_Key[0x20]; // 32
	// BYTE RootKey[0x20]; // 32

} ERPMC_INFO;

#endif
