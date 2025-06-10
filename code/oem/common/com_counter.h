

/******************************************************************************
 * @file    com_counter.h
 * @brief   OEM Counter Header File for eRPMC
 *
 * This header file provides the interface for the OEM counter management
 * functions used in the eRPMC (Embedded Remote Power Management Controller)
 * system. It defines the initialization, increment, read, reset, and logging
 * operations for secure counters, which are essential for tracking and
 * managing critical operations such as authentication attempts, usage counts,
 * and event logging in embedded systems.
 *
 * The counter functions are designed to interact with non-volatile memory
 * (such as flash) to ensure persistence across power cycles. The interface
 * also includes mechanisms for secure logging and flash memory operations.
 *
 * Copyright (c) Quanta Computer Inc. All rights reserved.
 * Unauthorized copying or distribution of this file, via any medium, is
 * strictly prohibited. Proprietary and confidential.
 *
 * @note    This file is intended for use with Quanta OEM eRPMC firmware only.
 ******************************************************************************/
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
