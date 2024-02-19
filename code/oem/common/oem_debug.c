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
