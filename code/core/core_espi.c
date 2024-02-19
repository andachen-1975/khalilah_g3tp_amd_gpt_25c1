/*
 * ****************************************************************************
 * core_eSPI.c
 * ****************************************************************************
 */

/*
 * ****************************************************************************
 * Include all header file
 * ****************************************************************************
 */
#include "..\include.h"

#define ESPISSTMVWI ECReg(EC_Register_Base_Address + 0x3298)
#define ESPISSTMVWD ECReg(EC_Register_Base_Address + 0x3299)
#define VWCTRL8 ECReg(EC_Register_Base_Address + 0x329A)
#define STM_RESENT BIT0

// BYTE  VW_50_Status = 0x0F;                 //set default ¬°1  , not Valid
//
// example ,  1
// VW_50_Status |= 0x10;
// SetExtendVWire(0x50, VW_50_Status);
//
// example ,  2
// VW_50_Status &= 0xEF;
// SetExtendVWire(0x50, VW_50_Status);

void SetExtendVWire(BYTE index, BYTE Data)
{
	while (IS_MASK_SET(VWCTRL8, STM_RESENT))
		;

	// set index
	ESPISSTMVWI = index;

	// set Data
	ESPISSTMVWD = Data;

	// resent data
	VWCTRL8 = STM_RESENT;
}
