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
#define DEBUG_EC_TMS_GMT		FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_TMS_GMT)
	#define ECGMT_RamDebug(x)	RamDebug(x)
#else
	#define ECGMT_RamDebug(x)   	{}
#endif


/**
 * @brief Initializes the second thermal sensor if supported.
 *
 * This function attempts to initialize the second thermal sensor by calling
 * InitThmSensorReg2() if TEMP_SENSOR_2_SUPPORT is enabled. If the sensor is
 * not supported, the function returns 1.
 *
 * @return UINT8 Returns the result of InitThmSensorReg2() if supported,
 *               otherwise returns 1.
 */
UINT8 InitThmSensor2(void)
{
#if (TEMP_SENSOR_2_SUPPORT)
	UINT8 InitOK = 0x00;
	InitOK = InitThmSensorReg2();
	return (InitOK);
#else
	return (1);
#endif
}

#if (TEMP_SENSOR_2_SUPPORT)
const sThermalInitTablt ThmSensorInitReg_2[]=
{
	{G788_Addr,		G788_ConversionRate_Cmd,	0x04,				1	},
	{G788_Addr,		G753_Remotel_Trip_Cmd,		Disable_Trip_Point,	1	},
};

/**
 * @brief Initializes the thermal sensor registers for the second sensor.
 *
 * This function iterates through the ThmSensorInitReg_2 table and performs initialization
 * for each register entry. For entries marked as write operations (R_Or_W == 0x01),
 * it writes the specified value to the sensor via SMBus. If the write operation fails,
 * the function clears the ThmSensor2InitOK flag and returns an error code.
 * If all entries are processed successfully, it sets the ThmSensor2InitOK flag.
 *
 * @return UINT8 Returns 0x01 if initialization is complete or failed during a write operation,
 *               otherwise returns 0x00 if initialization is still in progress.
 */
UINT8 InitThmSensorReg2(void)
{
	UINT8 InitOK = 0x00;

	if (u8ThmSensorInitIndex_2 < (sizeof(ThmSensorInitReg_2)/sizeof(sThermalInitTablt)))
	{
		if (ThmSensorInitReg_2[u8ThmSensorInitIndex_2].R_Or_W == 0x01)
		{
			ECBTemp1 = ThmSensorInitReg_2[u8ThmSensorInitIndex_2].value;

			if (bRWSMBus(ThmSensorSMBUSChannel, SMbusWB,
						 ThmSensorInitReg_2[u8ThmSensorInitIndex_2].addr, ThmSensorInitReg_2[u8ThmSensorInitIndex_2].cmd, &ECBTemp1, 0))
			{
				u8ThmSensorInitIndex_2++;
			}
			else
			{
				InitOK = 0x01;
				CLEAR_MASK(u8Thermal_Flag, ThmSensor2InitOK);
				return (InitOK);
			}
		}
		else
		{
			u8ThmSensorInitIndex_2++;
		}
	}
	else
	{
		InitOK = 0x01;
		SET_MASK(u8Thermal_Flag, ThmSensor2InitOK);
	}

	return (InitOK);
}
#endif


