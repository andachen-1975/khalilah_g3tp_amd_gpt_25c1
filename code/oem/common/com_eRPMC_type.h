/*
 * ****************************************************************************
 *
 * com_eRPMC_type.h
 *
 * ****************************************************************************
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
