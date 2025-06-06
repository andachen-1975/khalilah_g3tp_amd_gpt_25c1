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

#ifndef OEM_TMS_NCT_H
#define OEM_TMS_NCT_H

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


extern UINT8 InitThmSensor1(void);
extern UINT8 InitThmSensorReg1(void);

#endif

