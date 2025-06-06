/*
 * TITLE: OEM_IR_SENSOR.H - IR Sensor Function Prototype and Definitions
 *
 * Copyright (c) 2023, Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_IR_H
#define OEM_IR_H

#include "oem_project.h"

/*
 * IR Sensor
 */
#define IRSensorSMBusChannel		SMbusCh3
#define OSTIRSensorAddr				0x20

/*
 * OTI IR sensor data
 */
#define OST_IR_FW_VER_D1			0x2F
#define OST_IR_FW_VER_D2			0x02	// 01: T62 02: T63

/* Move OST IR sensor K/D/O/KL values to oem_board.h of each project */

#if (IR_SENSOR_SUPPORT)
	extern void OST_IR_Sensor_Service(void);
	extern UINT8 Init_OST_IR_Sensor(void);
	extern UINT8 Set_OST_IR_Reset(void);
	extern UINT8 Read_OST_IR_FW_Ver_Step1(void);
	extern UINT8 Read_OST_IR_FW_Ver_Step2(void);
	extern UINT8 Read_OST_IR_KValue_Step1(void);
	extern UINT8 Read_OST_IR_KValue_Step2(void);
	extern UINT8 Write_OST_IR_K_LSB_Step1(void);
	extern UINT8 Write_OST_IR_K_LSB_Step2(void);
	extern UINT8 Write_OST_IR_K_MSB_Step1(void);
	extern UINT8 Write_OST_IR_K_MSB_Step2(void);
	extern UINT8 Read_OST_IR_DValue_Step1(void);
	extern UINT8 Read_OST_IR_DValue_Step2(void);
	extern UINT8 Write_OST_IR_D_LSB_Step1(void);
	extern UINT8 Write_OST_IR_D_LSB_Step2(void);
	extern UINT8 Write_OST_IR_D_MSB_Step1(void);
	extern UINT8 Write_OST_IR_D_MSB_Step2(void);
	extern UINT8 Read_OST_IR_OValue_Step1(void);
	extern UINT8 Read_OST_IR_OValue_Step2(void);
	extern UINT8 Write_OST_IR_O_LSB_Step1(void);
	extern UINT8 Write_OST_IR_O_LSB_Step2(void);
	extern UINT8 Write_OST_IR_O_MSB_Step1(void);
	extern UINT8 Write_OST_IR_O_MSB_Step2(void);
	extern UINT8 Read_OST_IR_KLValue_Step1(void);
	extern UINT8 Read_OST_IR_KLValue_Step2(void);
	extern UINT8 Write_OST_IR_KL_LSB_Step1(void);
	extern UINT8 Write_OST_IR_KL_LSB_Step2(void);
	extern UINT8 Write_OST_IR_KL_MSB_Step1(void);
	extern UINT8 Write_OST_IR_KL_MSB_Step2(void);
	extern void Oem_SetOtiIRSleep(void);
	extern UINT8 Oem_SetOtiIRWakeUp(void);
	extern UINT8 Read_OST_IR_Temp(void);
	extern void Set_To_Thermistor_Table(void);
	extern void IRTemperatureAVGStep(UINT8 TTemp);
	extern void ReadIRThermalID(void);
#endif
#endif

