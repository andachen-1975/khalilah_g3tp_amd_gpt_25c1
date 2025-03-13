/*
 * ****************************************************************************
 *
 * com_counter_type.h
 *
 * ****************************************************************************
 */

#ifndef OEM_COUNTER_TYPE_H
#define OEM_COUNTER_TYPE_H


//*****************************************************************************
typedef volatile struct sPAGE_INFO
{
	BYTE Select; // 1, counter page select
	BYTE Control; // 1, counter page need erase flag
	// WORD Pattern; // 2, data
	BYTE Pattern; // 1, data
	DWORD Address; // 4
} tsPAGE_INFO;

//*****************************************************************************
#endif
