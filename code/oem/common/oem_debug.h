/*
 * TITLE: OEM_DEBUG.H - OEM_DEBUG.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_Debug_H
#define OEM_Debug_H

typedef enum
{
	Write_Port64 = 0,
	Write_Port60 = 1,
	KB_Dev_CMD = 2,
	AUX_Dev_CMD = 3,
	PS2_Rx_KeyBoard = 4,
	PS2_Tx_Timeout = 5,
	PS2_Tx_Completed = 6,
	Host_Read_Port60 = 7,
	Write_OBF = 8,
	PS2_Rx_Mouse = 9,
	Read_ECRAM_I = 10,
	Read_ECRAM_D = 11,
	Write_ECRAM_I = 12,
	Write_ECRAM_D = 13,
	Port80_data = 14,
	Coding_Debug = 15,
	Read_686C_I = 16,
	Read_686C_D = 17,
	Write_686C_I = 18,
	Write_686C_D = 19,
	No_Data = 0xFF
} eMSG_DATA;

#define DebugRamRange 			0xFF
extern void RamDebug(unsigned char dbgcode);
extern void Write_Message_Buffer(BYTE D_Index, BYTE D_Data);
extern void ShutdownCauseFIFO(unsigned char ShutDnID);
extern void WakeUpReasonFIFO(UINT8 WakeID);

#if 0
	extern void ExRamDebugLine();
	extern void ExRamDebug(unsigned char dbgcode);
	extern void ExRamDebugClear();
	extern void ExRamDebug2(unsigned char dbgcode);

#else
	#define ExRamDebug2(x)
	#define ExRamDebugClear()
	#define ExRamDebugLine()
	#define ExRamDebug(x)

#endif

#endif /* OEM_Debug_H */
