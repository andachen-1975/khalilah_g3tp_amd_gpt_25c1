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
#define DEBUG_EC_TMS_NCT		FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_TMS_NCT)
	#define ECNCT_RamDebug(x)	RamDebug(x)
#else
	#define ECNCT_RamDebug(x)   	{}
#endif

/**
 * @brief Initializes thermal sensor 1 if supported.
 *
 * This function attempts to initialize the first thermal sensor by calling
 * InitThmSensorReg1() if TEMP_SENSOR_1_SUPPORT is enabled. If the sensor is
 * not supported, the function returns 1.
 *
 * @return UINT8 Returns the result of InitThmSensorReg1() if supported,
 *               otherwise returns 1.
 */
UINT8 InitThmSensor1(void)
{
#if (TEMP_SENSOR_1_SUPPORT)
	UINT8 InitOK = 0x00;
	InitOK = InitThmSensorReg1();
	return (InitOK);
#else
	return (1);
#endif
}

/*
 * Thermal sensor register initial value
 */
#if (TEMP_SENSOR_1_SUPPORT)
const sThermalInitTablt ThmSensorInitReg_1[]=
{
	{NCT7719_Addr,	NCT7719_ConversionRate_Cmd,	0x04,				1	},
	{NCT7719_Addr,	NCT7719_Local_Trip_Cmd,		Disable_Trip_Point,	1	},
	{NCT7719_Addr,	NCT7719_Remote1_Trip_Cmd,	Disable_Trip_Point,	1	},
	{NCT7719_Addr,	NCT7719_Remote2_Trip_Cmd,	Disable_Trip_Point,	1	},
};

/**
 * @brief Initializes the thermal sensor registers for sensor 1.
 *
 * This function iterates through the initialization table for thermal sensor 1,
 * performing write operations to the sensor registers via SMBus as specified.
 * If the current entry in the table is a write operation (R_Or_W == 0x01),
 * it writes the specified value to the sensor register. If the write operation
 * fails, the function clears the ThmSensor1InitOK flag, sets the return value
 * to indicate failure, and returns immediately.
 * If the entry is not a write operation, it simply advances to the next entry.
 * Once all entries have been processed, the function sets the ThmSensor1InitOK
 * flag and returns a value indicating completion.
 *
 * @return UINT8 Returns 0x01 if initialization is complete or failed during a write operation,
 *               otherwise returns 0x00 if initialization is still in progress.
 */
UINT8 InitThmSensorReg1(void)
{
	UINT8 InitOK = 0x00;

	if (u8ThmSensorInitIndex_1 < (sizeof(ThmSensorInitReg_1)/sizeof(sThermalInitTablt)))
	{
		if (ThmSensorInitReg_1[u8ThmSensorInitIndex_1].R_Or_W == 0x01)
		{
			ECBTemp1 = ThmSensorInitReg_1[u8ThmSensorInitIndex_1].value;

			if (bRWSMBus(ThmSensorSMBUSChannel, SMbusWB,
						 ThmSensorInitReg_1[u8ThmSensorInitIndex_1].addr, ThmSensorInitReg_1[u8ThmSensorInitIndex_1].cmd, &ECBTemp1, 0))
			{
				u8ThmSensorInitIndex_1++;
			}
			else
			{
				InitOK = 0x01;
				CLEAR_MASK(u8Thermal_Flag, ThmSensor1InitOK);
				return (InitOK);
			}
		}
		else
		{
			u8ThmSensorInitIndex_1++;
		}
	}
	else
	{
		InitOK = 0x01;
		SET_MASK(u8Thermal_Flag, ThmSensor1InitOK);
	}

	return (InitOK);
}
#endif



