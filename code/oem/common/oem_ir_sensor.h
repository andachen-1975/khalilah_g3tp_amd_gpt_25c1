/*
 * TITLE: OEM_MMB.H - OEM_MMB.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_MMB_H
#define OEM_MMB_H
/*
 * Thermal Sensor
 */
#define ThmSensorSMBUSChannel		SMbusCh3
#define G753_Addr					0x90
#define G751_Addr					0x92
#define G788_Addr					0x98
#define NCT7719_Addr				0x9A

/*
 * G753 Thermal Sensor Data
 */
#define G753_ID_Cmd					0xFE
#define G753_ID						0x47

#define G753_Local_Cmd				0x00
#define G753_ConversionRate_Cmd		0x04
#define G753_Local_Trip_Cmd			0x0B
#define G753_Remotel_Trip_Cmd		0x0D

/*
 * G788 Thermal Sensor Data
 */
#define G788_Remote1_Cmd			0x01
#define G788_Remote1_L_Cmd			0x10
#define G788_ConversionRate_Cmd		0x04

/*
 * NCT7719 Thermal Sensor Data
 */
#define NCT7719_ID_Cmd				0xFE
#define NCT7719_ID					0x5C

#define NCT7719_Local_Cmd			0x00
#define NCT7719_ConversionRate_Cmd	0x04
#define NCT7719_Remote1_Cmd			0x01
#define NCT7719_Remote1_L_Cmd		0x10
#define NCT7719_Remote2_Cmd			0x23
#define NCT7719_Remote2_L_Cmd		0x24

#define NCT7719_Local_Trip_Cmd		0x20
#define NCT7719_Remote1_Trip_Cmd	0x19
#define NCT7719_Remote2_Trip_Cmd	0x1A
#define Disable_Trip_Point			127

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

#define OST_IR_K_MSB        		0x00	// Modify this value by project
#define OST_IR_K_LSB        		0x80	// Modify this value by project
#define OST_IR_D_MSB        		0x81	// Modify this value by project
#define OST_IR_D_LSB        		0x2C	// Modify this value by project

#define OST_IR_O_MSB				0x01	// Modify this value by project
#define OST_IR_O_LSB				0x00	// Modify this value by project
#define OST_IR_KL_MSB				0x00	// Modify this value by project
#define OST_IR_KL_LSB				0x60	// Modify this value by project

typedef struct ThermalInitTablt
{
	UINT8		addr;		/* Thermal IC address */
	UINT8    	cmd;       	/* Thermal IC command */
	UINT8   	value;      /* Value of command */
	UINT8    	R_Or_W;     /* 0: read byte, 1: write byte */
} sThermalInitTablt;

extern UINT8 ReadThmSensorID(void);
extern UINT8 InitThmSensor1(void);
extern UINT8 InitThmSensor2(void);
extern UINT8 InitThmSensorReg1(void);
extern UINT8 InitThmSensorReg2(void);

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

