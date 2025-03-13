/*
 * ****************************************************************************
 *
 * oem_counter.h
 *
 * ****************************************************************************
 */

#ifndef CEM_COUNTER_H
#define CEM_COUNTER_H
#include <COM_COUNTER_TYPE.H>



void Init_Counter(void);
void Check_n_Clear_Counter(void);

BOOL Increment_Counter(BYTE index);
void Read_Counter(BYTE index, BYTE *counter);

//BOOL Write_RootKey(BYTE index, BYTE *RootKey);
void Reset_Counter(BYTE index);
void Write_Log(BYTE *data_buffer, BYTE length);
void flash_write(UINT32 flash_address, UINT8 *data_buffer, UINT32 length);

//*****************************************************************************
#endif
