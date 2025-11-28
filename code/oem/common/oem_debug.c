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

/**
 * @brief Stores a debug code into a circular RAM buffer and resets the buffer when full.
 *
 * This function saves the provided debug code (`dbgcode`) into the `DEBUG_RAM` buffer at the current index.
 * The index is managed by `u8Debug_Ram_Index`, which is incremented after each write.
 * When the index reaches `DebugRamRange - 1`, the buffer is cleared (all elements set to 0),
 * and the index is reset to 0, effectively making the buffer circular.
 *
 * @param dbgcode The debug code to store in the RAM buffer.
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

/**
 * @brief Writes a message index and data to the message buffer.
 *
 * This function stores the provided message index and data into the message buffer arrays
 * (MSG_INDEX and MSG_DATA) at the current write pointer position (u16Message_R_Point).
 * It then advances the write pointer, wrapping around to zero if the end of the buffer
 * (MSG_RAM_LEN) is reached. The function ensures that the write pointer does not overwrite
 * unread data by checking if the next position is not equal to the current read pointer.
 *
 * @param D_Index The message index to write into the buffer.
 * @param D_Data  The message data to write into the buffer.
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

/**
 * @brief Inserts a new wake-up reason into the WakeUpReason_Array FIFO buffer.
 *
 * This function shifts all elements in the WakeUpReason_Array one position up,
 * discarding the oldest entry, and inserts the new WakeID at the beginning of the array.
 *
 * @param WakeID The wake-up reason identifier to be added to the FIFO buffer.
 *
 * @note The function assumes that WakeUpReason_Array has at least 16 elements (indices 0 to 15).
 */
void WakeUpReasonFIFO(UINT8 WakeID)
{
	int i;

	for (i=15; i>0; i--)
	{
		WakeUpReason_Array[i] = WakeUpReason_Array[i-1];	// OEMRAM17+0xC0
	}

	WakeUpReason_Array[0] = WakeID;
}


#if 0
void ExRamDebug(unsigned char dbgcode)
{
	UINT16 i;
	exDEBUG_RAM[u16Debug_Ram_Index] = dbgcode;
	u16Debug_Ram_Index += 1;

	if ((u16Debug_Ram_Index%64)==0)
	{
		if (u16Debug_Ram_Index >= (exDebugRange-1))
		{
			u16Debug_Ram_Index = 0;
		}

		for (i = u16Debug_Ram_Index; i < u16Debug_Ram_Index+64; i++)
		{
			exDEBUG_RAM[i] = 0x00;
		}
	}
}

void ExRamDebugLine()
{
	UINT16 i;
	u16Debug_Ram_Index = (u16Debug_Ram_Index+7)&0xFFF8;

	if ((u16Debug_Ram_Index%64)==0)
	{
		if (u16Debug_Ram_Index >= (exDebugRange-1))
		{
			u16Debug_Ram_Index = 0;
		}

		for (i = u16Debug_Ram_Index; i < u16Debug_Ram_Index+64; i++)
		{
			exDEBUG_RAM[i] = 0x00;
		}
	}
}
void ExRamDebugClear()
{
	UINT16 i;
	//if (u16Debug_Ram_Index >= (exDebugRange-1))
	//{
	u16Debug_Ram_Index = 0;

	for (i = 0x00; i < exDebugRange; i++)
	{
		exDEBUG_RAM[i] = 0x00;
	}

	//}
}


void ExRamDebug2(unsigned char dbgcode)
{
	UINT16 i;
	exDEBUG_RAM2[u16Debug_Ram_Index2] = dbgcode;
	u16Debug_Ram_Index2 += 1;

	if ((u16Debug_Ram_Index2%64)==0)
	{
		if (u16Debug_Ram_Index2 >= (exDebugRange2-1))
		{
			u16Debug_Ram_Index2 = 0;
		}

		for (i = u16Debug_Ram_Index2; i < u16Debug_Ram_Index2+64; i++)
		{
			exDEBUG_RAM2[i] = 0x00;
		}
	}
}
#endif
