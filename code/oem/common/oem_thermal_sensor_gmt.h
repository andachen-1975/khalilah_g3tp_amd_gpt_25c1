/*
 * TITLE: OEM_THERMAL_SENSOR.H - Thermal Sensor Function Prototypes and Definitions
 *
 * Copyright (c) 2023, Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc
 */

#ifndef OEM_TMS_GMT_H
#define OEM_TMS_GMT_H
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

extern UINT8 InitThmSensor2(void);
extern UINT8 InitThmSensorReg2(void);

#endif

