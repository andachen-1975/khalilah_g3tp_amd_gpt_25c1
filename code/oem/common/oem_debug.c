/*
 * TITLE: OEM_DEBUG.C - ram debug function code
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
 * Ram Debug function : debug message in DEBUG_RAM[i]
 */
void RamDebug(unsigned char dbgcode)
{
	UINT8 index;
	UINT8 i;
	index = u8Debug_Ram_Index;
	u8Debug_Ram_Index += 1;

	if (index == (DebugRamRange-1))
	{
		u8Debug_Ram_Index = 0;

		for (i = 0x00; i < DebugRamRange; i++)
		{
			DEBUG_RAM[i] = 0x00;
		}
	}

	DEBUG_RAM[index] = dbgcode;
}

/*
 * Debug Message function
 */
void Write_Message_Buffer(BYTE D_Index,BYTE D_Data)
{
	/* Next Message data loaction */
	u16Message_R_Temp = u16Message_R_Point+1;

	if (u16Message_R_Temp == MSG_RAM_LEN)
	{
		u16Message_R_Temp = 0;
	}

	if (u16Message_R_Temp != u16Message_R_Point)
	{
		MSG_INDEX[u16Message_R_Point]=D_Index;
		MSG_DATA[u16Message_R_Point]=D_Data;
		u16Message_R_Point = u16Message_R_Temp;
	}
}

/**
 * @brief Updates the Shutdown Cause FIFO and stores the shutdown cause in RTC RAM.
 *
 * This function shifts the elements in the Shutdown Cause FIFO array to make room
 * for a new shutdown cause ID. The new shutdown cause ID is then added to the
 * beginning of the FIFO array. Additionally, the shutdown cause is stored in
 * RTC RAM for persistence.
 *
 * @param ShutDnID The shutdown cause ID to be added to the FIFO and stored in RTC RAM.
 *
 * @note The function assumes that the FIFO array has a fixed size of 8 elements.
 *       It also updates the global variables `u8SHUTDOWN_CAUSE` and
 *       `u8ShutDown_Cause1` with the new shutdown cause ID.
 */
void ShutdownCauseFIFO(unsigned char ShutDnID)		// [CHECKED]
{
	UINT8 i;

	/* Shutdown FIFO shift */
	for (i = 7; i > 0; i--)
	{
		ShutDnArray[i] = ShutDnArray[i-1];
		/* update shutdown code to RTC RAM */
		BRAM0[SHUTDOWM_BASE+i] = BRAM0[SHUTDOWM_BASE+i-1];
	}

	ShutDnArray[0] = ShutDnID;
	u8SHUTDOWN_CAUSE = ShutDnID;
	u8ShutDown_Cause1 = ShutDnID;
	/* update shutdown code to RTC RAM */
	BRAM0[SHUTDOWM_BASE] = ShutDnID;
}
