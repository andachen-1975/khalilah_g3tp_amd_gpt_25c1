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

#ifndef OEM_TMS_H
#define OEM_TMS_H

typedef struct ThermalInitTablt
{
	UINT8		addr;		/* Thermal IC address */
	UINT8    	cmd;       	/* Thermal IC command */
	UINT8   	value;      /* Value of command */
	UINT8    	R_Or_W;     /* 0: read byte, 1: write byte */
} sThermalInitTablt;

extern UINT8 ReadThmSensorID(void);

#endif

