/*
 * TITLE: OEM_THERMAL_SENSOR.C - Thermal sensor function code
 *
 * Copyright (c) 2023-, Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written
 */

/* Include all header file */
#include "..\include.h"
#include "oem_include.h"

/*
 * Local Parameter Process Definition
 */
#define DEBUG_EC_TMS		FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_TMS)
	#define ECTMS_RamDebug(x)	RamDebug(x)
#else
	#define ECTMS_RamDebug(x)   	{}
#endif

/**
 * @brief Reads and initializes the thermal sensor ID.
 *
 * This function detects and initializes the thermal sensor(s) based on the
 * compile-time configuration. If TEMP_SENSOR_1_SUPPORT is enabled, it resets
 * the initialization index for sensor 1. If TEMP_SENSOR_2_SUPPORT is enabled,
 * it resets the initialization index for sensor 2.
 *
 * @return Always returns 1.
 */
UINT8 ReadThmSensorID(void)
{
	// To Detect Thermal Sensor ID
#if (TEMP_SENSOR_1_SUPPORT)
	u8ThmSensorInitIndex_1 = 0;
#endif
#if (TEMP_SENSOR_2_SUPPORT)
	u8ThmSensorInitIndex_2 = 0;
#endif
	return 1;
}




