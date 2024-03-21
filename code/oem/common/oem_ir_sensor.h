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

#define ThmSensorSMBUSChannel		SMbusCh3
#define G753_Addr					0x90
#define G751_Addr					0x92
#define G788_Addr					0x98
#define NCT7719_Addr				0x9A

#define IRSensorSMBusChannel		SMbusCh3
#define OSTIRSensorAddr				0x20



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
#endif

