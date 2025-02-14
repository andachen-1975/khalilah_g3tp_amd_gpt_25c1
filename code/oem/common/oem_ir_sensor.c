/*
 * TITLE: OEM_MMB.C - ??? function code
 *
 * Copyright (c) 2023- , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

/* Include all header file */
#include "..\include.h"
#include "oem_include.h"

/*
 * Local Parameter Process Definition
 */
#define DEBUG_EC_IR		FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_IR)
	#define ECIR_RamDebug(x)	RamDebug(x)
#else
	#define ECIR_RamDebug(x)   	{}
#endif

/*
 * Reading thermal sensor ID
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

/*
 * Initial thermal sensor for H/W function action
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
#endif

#if (TEMP_SENSOR_2_SUPPORT)
const sThermalInitTablt ThmSensorInitReg_2[]=
{
	{G788_Addr,		G788_ConversionRate_Cmd,	0x04,				1	},
	{G788_Addr,		G753_Remotel_Trip_Cmd,		Disable_Trip_Point,	1	},
};
#endif

#if (TEMP_SENSOR_1_SUPPORT)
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

#if (TEMP_SENSOR_2_SUPPORT)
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

#if (IR_SENSOR_SUPPORT)

void OST_IR_Sensor_Service(void)		// [CHECKED]
{
	UINT8 bSuccess = FALSE;
#if (IR_SENSOR_SLEEP_SUPPORT)

	if (u8IR_Debounce2)
	{
		u8IR_Debounce2--;
	}

#endif

	if (u8IR_Debounce > 0)
	{
		if (--u8IR_Debounce != 0)
		{
			return;
		}
	}

	switch (u8IR_Service_Status)
	{
	case SET_PWR_ON_RESET:
		if (Set_OST_IR_Reset())
		{
			bSuccess = TRUE;
			u8IR_Debounce = 20;	//OTI-602 request.
			u8IR_Service_Status = READ_FW_VER_STEP1;
		}

		break;

	case READ_FW_VER_STEP1:
		if (Read_OST_IR_FW_Ver_Step1())
		{
			bSuccess = TRUE;
			u8IR_Service_Status = READ_FW_VER_STEP2;
		}

		break;

	case READ_FW_VER_STEP2:
		if (Read_OST_IR_FW_Ver_Step2())
		{
			if ((IR_Version[0] == OST_IR_FW_VER_D1) && (IR_Version[1] == OST_IR_FW_VER_D2))
			{
				bSuccess = TRUE;
				CLEAR_MASK(u8IR_Error_Status, IR_FW_VER_ERROR);
				u8IR_Service_Status = READ_K_VALUE_STEP1;
			}
			else
			{
				SET_MASK(u8IR_Error_Status, IR_FW_VER_ERROR);
			}
		}

		break;

	case READ_K_VALUE_STEP1:
		if (Read_OST_IR_KValue_Step1())
		{
			bSuccess = TRUE;
			u8IR_Service_Status = READ_K_VALUE_STEP2;
		}

		break;

	case READ_K_VALUE_STEP2:
		if (Read_OST_IR_KValue_Step2())
		{
			bSuccess = TRUE;

			if ((IR_Kvalue[0] == OST_IR_K_MSB) && (IR_Kvalue[1] == OST_IR_K_LSB))
			{
				CLEAR_MASK(u8IR_Error_Status, WRITE_K_VALUE_FAIL);
				u8IR_Service_Status = READ_D_VALUE_STEP1;
			}
			else
			{
				// Oti sensor have write down life times (1000 times)
				// Each init should finish at 6 times.
				if ((u8IR_WR_K_Cnt < 6) && (u16Total_IR_WR_Cnt < 600))
				{
					// need to update K value
					u8IR_Service_Status = WRITE_K_LSB_STEP1;
					Set_OST_IR_Reset();
					u8IR_Debounce = 10;
				}
				else
				{
					SET_MASK(u8IR_Error_Status, WRITE_K_VALUE_FAIL);
					Set_To_Thermistor_Table();
					ECIR_RamDebug(0x55);
					ECIR_RamDebug(0x57);
					u16IR_K_Value_Fail_Cnt++;
				}
			}
		}

		break;

	case WRITE_K_LSB_STEP1:
		if (Write_OST_IR_K_LSB_Step1())
		{
			bSuccess = TRUE;
			u8IR_Service_Status = WRITE_K_LSB_STEP2;
		}

		break;

	case WRITE_K_LSB_STEP2:
		if (Write_OST_IR_K_LSB_Step2())
		{
			bSuccess = TRUE;
			u8IR_WR_K_Cnt++;
			u16Total_IR_WR_Cnt++;
			u8IR_Service_Status = WRITE_K_MSB_STEP1;
		}

		break;

	case WRITE_K_MSB_STEP1:
		if (Write_OST_IR_K_MSB_Step1())
		{
			bSuccess = TRUE;
			u8IR_Service_Status = WRITE_K_MSB_STEP2;
		}

		break;

	case WRITE_K_MSB_STEP2:
		if (Write_OST_IR_K_MSB_Step2())
		{
			bSuccess = TRUE;
			u8IR_WR_K_Cnt++;
			u16Total_IR_WR_Cnt++;
			u8IR_Service_Status = READ_D_VALUE_STEP1;
		}

		break;

	case READ_D_VALUE_STEP1:
		if (Read_OST_IR_DValue_Step1())
		{
			bSuccess = TRUE;
			u8IR_Service_Status = READ_D_VALUE_STEP2;
		}

		break;

	case READ_D_VALUE_STEP2:
		if (Read_OST_IR_DValue_Step2())
		{
			bSuccess = TRUE;

			if ((IR_Dvalue[0] == OST_IR_D_MSB) && (IR_Dvalue[1] == OST_IR_D_LSB))
			{
				CLEAR_MASK(u8IR_Error_Status, WRITE_D_VALUE_FAIL);
				//u8IR_Service_Status = READ_O_VALUE_STEP1;
				u8IR_Service_Status = CHECK_IR_VALUE_DONE;
			}
			else
			{
				// Oti sensor have write down life times (1000 times)
				// Each init should finish at 6 times.
				if ((u8IR_WR_D_Cnt < 6) && (u16Total_IR_WR_Cnt < 600))
				{
					// need to update K value
					u8IR_Service_Status = WRITE_D_LSB_STEP1;
					Set_OST_IR_Reset();
					u8IR_Debounce = 10;
				}
				else
				{
					SET_MASK(u8IR_Error_Status, WRITE_D_VALUE_FAIL);
					Set_To_Thermistor_Table();
					ECIR_RamDebug(0x55);
					ECIR_RamDebug(0x58);
					u16IR_D_Value_Fail_Cnt++;
				}
			}
		}

		break;

	case WRITE_D_LSB_STEP1:
		if (Write_OST_IR_D_LSB_Step1())
		{
			bSuccess = TRUE;
			u8IR_Service_Status = WRITE_D_LSB_STEP2;
		}

		break;

	case WRITE_D_LSB_STEP2:
		if (Write_OST_IR_D_LSB_Step2())
		{
			bSuccess = TRUE;
			u8IR_WR_D_Cnt++;
			u16Total_IR_WR_Cnt++;
			u8IR_Service_Status = WRITE_D_MSB_STEP1;
		}

		break;

	case WRITE_D_MSB_STEP1:
		if (Write_OST_IR_D_MSB_Step1())
		{
			bSuccess = TRUE;
			u8IR_Service_Status = WRITE_D_MSB_STEP2;
		}

		break;

	case WRITE_D_MSB_STEP2:
		if (Write_OST_IR_D_MSB_Step2())
		{
			bSuccess = TRUE;
			u8IR_WR_D_Cnt++;
			u16Total_IR_WR_Cnt++;
			//u8IR_Service_Status = READ_O_VALUE_STEP1;
			u8IR_Service_Status = CHECK_IR_VALUE_DONE;
		}

		break;
#if 0	// OTI-602 not support

	case READ_O_VALUE_STEP1:
		if (Read_OST_IR_OValue_Step1())
		{
			bSuccess = TRUE;
			u8IR_Service_Status = READ_O_VALUE_STEP2;
		}

		break;

	case READ_O_VALUE_STEP2:
		if (Read_OST_IR_OValue_Step2())
		{
			bSuccess = TRUE;

			if ((IR_Ovalue[0] == OST_IR_O_MSB) && (IR_Ovalue[1] == OST_IR_O_LSB))
			{
				CLEAR_MASK(u8IR_Error_Status, WRITE_O_VALUE_FAIL);
				u8IR_Service_Status = READ_KL_VALUE_STEP1;
			}
			else
			{
				// Oti sensor have write down life times (1000 times)
				// Each init should finish at 6 times.
				if ((u8IR_WR_O_Cnt < 6) && (u16Total_IR_WR_Cnt < 600))
				{
					// need to update K value
					u8IR_Service_Status = WRITE_O_LSB_STEP1;
					Set_OST_IR_Reset();
					u8IR_Debounce = 10;
				}
				else
				{
					SET_MASK(u8IR_Error_Status, WRITE_O_VALUE_FAIL);
					Set_To_Thermistor_Table();
					ECIR_RamDebug(0x55);
					ECIR_RamDebug(0x59);
					u16IR_O_Value_Fail_Cnt++;
				}
			}
		}

		break;

	case WRITE_O_LSB_STEP1:
		if (Write_OST_IR_O_LSB_Step1())
		{
			bSuccess = TRUE;
			u8IR_Service_Status = WRITE_O_LSB_STEP2;
		}

		break;

	case WRITE_O_LSB_STEP2:
		if (Write_OST_IR_O_LSB_Step2())
		{
			bSuccess = TRUE;
			u8IR_WR_O_Cnt++;
			u16Total_IR_WR_Cnt++;
			u8IR_Service_Status = WRITE_O_MSB_STEP1;
		}

		break;

	case WRITE_O_MSB_STEP1:
		if (Write_OST_IR_O_MSB_Step1())
		{
			bSuccess = TRUE;
			u8IR_Service_Status = WRITE_O_MSB_STEP2;
		}

		break;

	case WRITE_O_MSB_STEP2:
		if (Write_OST_IR_O_MSB_Step2())
		{
			bSuccess = TRUE;
			u8IR_WR_O_Cnt++;
			u16Total_IR_WR_Cnt++;
			u8IR_Service_Status = READ_KL_VALUE_STEP1;
		}

		break;

	case READ_KL_VALUE_STEP1:
		if (Read_OST_IR_KLValue_Step1())
		{
			bSuccess = TRUE;
			u8IR_Service_Status = READ_KL_VALUE_STEP2;
		}

		break;

	case READ_KL_VALUE_STEP2:
		if (Read_OST_IR_KLValue_Step2())
		{
			bSuccess = TRUE;

			if ((IR_KLvalue[0] == OST_IR_KL_MSB) && (IR_KLvalue[1] == OST_IR_KL_LSB))
			{
				CLEAR_MASK(u8IR_Error_Status, WRITE_KL_VALUE_FAIL);
				u8IR_Service_Status = CHECK_IR_VALUE_DONE;
			}
			else
			{
				// Oti sensor have write down life times (1000 times)
				// Each init should finish at 6 times.
				if ((u8IR_WR_KL_Cnt < 6) && (u16Total_IR_WR_Cnt < 600))
				{
					// need to update K value
					u8IR_Service_Status = WRITE_KL_LSB_STEP1;
					Set_OST_IR_Reset();
					u8IR_Debounce = 10;
				}
				else
				{
					SET_MASK(u8IR_Error_Status, WRITE_KL_VALUE_FAIL);
					Set_To_Thermistor_Table();
					ECIR_RamDebug(0x55);
					ECIR_RamDebug(0x5A);
					u16IR_KL_Value_Fail_Cnt++;
				}
			}
		}

		break;

	case WRITE_KL_LSB_STEP1:
		if (Write_OST_IR_KL_LSB_Step1())
		{
			bSuccess = TRUE;
			u8IR_Service_Status = WRITE_KL_LSB_STEP2;
		}

		break;

	case WRITE_KL_LSB_STEP2:
		if (Write_OST_IR_KL_LSB_Step2())
		{
			bSuccess = TRUE;
			u8IR_WR_KL_Cnt++;
			u16Total_IR_WR_Cnt++;
			u8IR_Service_Status = WRITE_KL_MSB_STEP1;
		}

		break;

	case WRITE_KL_MSB_STEP1:
		if (Write_OST_IR_KL_MSB_Step1())
		{
			bSuccess = TRUE;
			u8IR_Service_Status = WRITE_KL_MSB_STEP2;
		}

		break;

	case WRITE_KL_MSB_STEP2:
		if (Write_OST_IR_KL_MSB_Step2())
		{
			bSuccess = TRUE;
			u8IR_WR_KL_Cnt++;
			u16Total_IR_WR_Cnt++;
			u8IR_Service_Status = READ_K_VALUE_STEP1;		// read again
		}

		break;
#endif	//OTI-602 not support.

	case CHECK_IR_VALUE_DONE:
		if (Set_OST_IR_Reset())
		{
			bSuccess = TRUE;
			u8IR_Debounce = 20;
			u8IR_Service_Status = READ_IR_SENSOR_TEMP;
			u8IR_Init_Proc = Init_Done;
#if (HP_AMD_FAN_POLICY_25C1)
			/*
			 * The Fan control by IR temperature when IR sensor initialize
			 * complete.
			 */
			InitThermalTable1();
			InitThermalTable2();
#endif
		}

		break;

	case READ_IR_SENSOR_TEMP:
		if (Read_OST_IR_Temp())
		{
			bSuccess = TRUE;
			u8IR_Debounce = 20;
#if (IR_SENSOR_SLEEP_SUPPORT)
			u8IR_Debounce2 = 11;
#endif
		}

		break;
#if (IR_SENSOR_SLEEP_SUPPORT)

	case READ_IR_SENSOR_Sleep:
		u8IR_Service_Status = READ_IR_SENSOR_WakeUp;
		break;

	case READ_IR_SENSOR_WakeUp:
		if (IS_MASK_SET(u8IR_Sensor_Ctrl, IRSleep) && (!u8IR_Debounce2))
		{
			if (Oem_SetOtiIRWakeUp())
			{
				bSuccess = TRUE;
				u8IR_Debounce = 20;
				u8IR_Service_Status = READ_IR_SENSOR_TEMP;
			}
		}

		break;
#endif

	default:
		break;
	}

	if (bSuccess)
	{
		u8IR_Fail_Cnt = 0;
		CLEAR_MASK(u8IR_Error_Status, ACCESS_IR_FAIL);
	}
	else
	{
		if (++u8IR_Fail_Cnt >= 10)
		{
			SET_MASK(u8IR_Error_Status, ACCESS_IR_FAIL);
			Set_To_Thermistor_Table();
			ECIR_RamDebug(0x55);
			ECIR_RamDebug(0x56);
			ECIR_RamDebug(u8IR_Service_Status);
			u16IR_Access_Fail_Cnt++;
		}
	}
}

UINT8 Init_OST_IR_Sensor(void)
{
#if (HP_AMD_FAN_POLICY_25C1)

	/*
	 * The Fan control by default theraml table with board sensor
	 * and not to initialize when system wake to M.S fn-#6
	 */
	if (!u8HOST_CS_FLAG)
#endif
	{
		u8Thermal_Id = Use_IR_Sensor;
		u8IR_Debounce = 20;
		u8IR_Debounce2 = 0;
		u16IR_Rst_Cnt = 0;
		u8IR_WR_K_Cnt = 0;
		u8IR_WR_D_Cnt = 0;
		u8IR_WR_O_Cnt = 0;
		u8IR_WR_KL_Cnt = 0;
		u8IR_Fail_Cnt = 0;
		SET_MASK(u8Thermal_Flag, IRSensorInitOK);
		u8IR_Service_Status = SET_PWR_ON_RESET;
		u8IR_Init_Proc = Init_Start;
	}

	return 1;
}

UINT8 Set_OST_IR_Reset(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x00;
	I2C_WR_BUFFER[1] = 0x06;

	// 0x00 0x06
	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, I2C_WR_BUFFER[0], 1, &I2C_WR_BUFFER[1], 0, 0))
	{
		result = TRUE;
	}

#if 1	// Workaround: Force return TRUE since IR sensor will not respond ACK after send the reset command
	result = TRUE;
#endif
	return result;
}

UINT8 Read_OST_IR_FW_Ver_Step1(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0E;
	I2C_WR_BUFFER[1] = 0x74;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Read_OST_IR_FW_Ver_Step2(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x86;
	I2C_WR_BUFFER[1] = 0x21;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 2, &IR_Version[0]))
	{
		result = TRUE;
	}

	return result;
}

// K-Value
UINT8 Read_OST_IR_KValue_Step1(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0E;
	I2C_WR_BUFFER[1] = 0x30;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Read_OST_IR_KValue_Step2(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x86;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 1, &I2C_WR_BUFFER[0], 2, &IR_Kvalue[0]))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Write_OST_IR_K_LSB_Step1(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0E;
	I2C_WR_BUFFER[1] = 0x31;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Write_OST_IR_K_LSB_Step2(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0F;
	I2C_WR_BUFFER[1] = OST_IR_K_LSB;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Write_OST_IR_K_MSB_Step1(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0E;
	I2C_WR_BUFFER[1] = 0x30;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Write_OST_IR_K_MSB_Step2(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0F;
	I2C_WR_BUFFER[1] = OST_IR_K_MSB;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}

// D-Value
UINT8 Read_OST_IR_DValue_Step1(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0E;
	I2C_WR_BUFFER[1] = 0x32;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Read_OST_IR_DValue_Step2(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x86;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 1, &I2C_WR_BUFFER[0], 2, &IR_Dvalue[0]))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Write_OST_IR_D_LSB_Step1(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0E;
	I2C_WR_BUFFER[1] = 0x33;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Write_OST_IR_D_LSB_Step2(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0F;
	I2C_WR_BUFFER[1] = OST_IR_D_LSB;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Write_OST_IR_D_MSB_Step1(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0E;
	I2C_WR_BUFFER[1] = 0x32;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Write_OST_IR_D_MSB_Step2(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0F;
	I2C_WR_BUFFER[1] = OST_IR_D_MSB;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}

#if 0		// OTI-602 not support
// O-Value
UINT8 Read_OST_IR_OValue_Step1(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0E;
	I2C_WR_BUFFER[1] = 0x34;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Read_OST_IR_OValue_Step2(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x86;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 1, &I2C_WR_BUFFER[0], 2, &IR_Ovalue[0]))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Write_OST_IR_O_LSB_Step1(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0E;
	I2C_WR_BUFFER[1] = 0x35;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Write_OST_IR_O_LSB_Step2(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0F;
	I2C_WR_BUFFER[1] = OST_IR_O_LSB;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Write_OST_IR_O_MSB_Step1(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0E;
	I2C_WR_BUFFER[1] = 0x34;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Write_OST_IR_O_MSB_Step2(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0F;
	I2C_WR_BUFFER[1] = OST_IR_O_MSB;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}

// KL-Value
UINT8 Read_OST_IR_KLValue_Step1(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0E;
	I2C_WR_BUFFER[1] = 0x36;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Read_OST_IR_KLValue_Step2(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x86;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 1, &I2C_WR_BUFFER[0], 2, &IR_KLvalue[0]))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Write_OST_IR_KL_LSB_Step1(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0E;
	I2C_WR_BUFFER[1] = 0x37;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Write_OST_IR_KL_LSB_Step2(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0F;
	I2C_WR_BUFFER[1] = OST_IR_KL_LSB;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Write_OST_IR_KL_MSB_Step1(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0E;
	I2C_WR_BUFFER[1] = 0x36;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}

UINT8 Write_OST_IR_KL_MSB_Step2(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0F;
	I2C_WR_BUFFER[1] = OST_IR_KL_MSB;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		result = TRUE;
	}

	return result;
}
#endif

#if (IR_SENSOR_SLEEP_SUPPORT)
void Oem_SetOtiIRSleep(void)
{
	I2C_WR_BUFFER[0] = 0x0E;
	I2C_WR_BUFFER[1] = 0xC9;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		I2C_WR_BUFFER[0] = 0x0F;
		I2C_WR_BUFFER[1] = 0x99;

		if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
		{
			SET_MASK(u8IR_Sensor_Ctrl, IRSleep);
			u8IR_Debounce = 20;
			u8IR_Debounce2 = 11;
			u8IR_Service_Status = READ_IR_SENSOR_Sleep;
		}
	}
}

UINT8 Oem_SetOtiIRWakeUp(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x0E;
	I2C_WR_BUFFER[1] = 0x00;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 2, &I2C_WR_BUFFER[0], 0, 0))
	{
		CLEAR_MASK(u8IR_Sensor_Ctrl, IRSleep);
		result = TRUE;
	}

	return result;
}
#endif

UINT8 Read_OST_IR_Temp(void)
{
#if (PLATFORM_ID == AMD_PLATFORM)
#ifdef AMD_STT_V20
	UINT8 Temp_Float,Thermistor4_Float;
#endif
#endif
	UINT8 bSameValueCnt = 0;
	UINT8 i;
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x80;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 1, &I2C_WR_BUFFER[0], 6, &I2C_RD_BUFFER[0]))
	{
		for (i = 0; i < 6; i++)
		{
			if (IR_Temp_Data_BK[i] == I2C_RD_BUFFER[i])
			{
				bSameValueCnt++;
			}

			IR_Temp_Data_BK[i] = I2C_RD_BUFFER[i];

			// For debug purpose
			if (IS_MASK_SET(u8IR_Sensor_Ctrl, DUMP_IR_RAW_DATA))
			{
				ECIR_RamDebug(I2C_RD_BUFFER[i]);
			}
		}

		if ((bSameValueCnt >= 6) && ((!u8HOST_CS_FLAG) || (IS_MASK_SET(u8HP_WMI0, sys_screen_on))))			// 6 data are the same?
		{
			if (++u16IR_Rst_Cnt >= 300)		// Reset IR sensor if the data is the same 300 times (IR sensor maybe locked)
			{
				u16IR_Rst_Cnt = 0;
				SET_MASK(u8IR_Error_Status_1, IR_SENSOR_LOCKED);
				u8IR_Lock_Cnt++;
				u8IR_Service_Status = CHECK_IR_VALUE_DONE;
			}
		}
		else
		{
			u16IR_Rst_Cnt = 0;
			CLEAR_MASK(u8IR_Error_Status_1, IR_SENSOR_LOCKED);
		}

		if (I2C_RD_BUFFER[2])
		{
			if (I2C_RD_BUFFER[2] & 0x80)
			{
				u8Ambient_Temp = 0;
			}
			else
			{
				u8Ambient_Temp = 100;	  // ???
			}

			SET_MASK(u8IR_Error_Status_1, AMBIENT_ABNORMAL);
		}
		else
		{
			CLEAR_MASK(u8IR_Error_Status_1, AMBIENT_ABNORMAL);
			u8Ambient_Temp = (I2C_RD_BUFFER[1] * 256 + I2C_RD_BUFFER[0]) / 200;
		}

		if (I2C_RD_BUFFER[5])
		{
			if (I2C_RD_BUFFER[5] & 0x80)
			{
				u8Object_Temp = 0;
			}
			else
			{
				u8Object_Temp = 100;	 // ???
			}

			SET_MASK(u8IR_Error_Status_1, OBJECT_ABNORMAL);
		}
		else
		{
			CLEAR_MASK(u8IR_Error_Status_1, OBJECT_ABNORMAL);
			u8Object_Temp = (I2C_RD_BUFFER[4]*256 + I2C_RD_BUFFER[3]) / 200;
#if (PLATFORM_ID == AMD_PLATFORM)
#ifdef AMD_STT_V20
			// Vanellope use two thermistor and one IR sensor for AMD STT 2.1
			//			Thermistor4_Int = u8Object_Temp;
			Temp_Float = ((I2C_RD_BUFFER[4]*256 + I2C_RD_BUFFER[3]) / 2) % 100;
			//SysRamDebug(Temp_Float);
			Thermistor4_Float = ChangeTMFloatFormat(Temp_Float);
			u16Thermistor4_Temp = (u8Object_Temp << 8) + Thermistor4_Float;
#endif
#endif

			if (u8HOST_CS_FLAG)
			{
				u8IR_SENSOR_TEMP = u8Object_Temp;
			}
			else
			{
				IRTemperatureAVGStep(u8Object_Temp);
			}
		}

		// for debug use!!
		if (u8IR_DBG_TEMP != 0)
		{
			u8IR_SENSOR_TEMP = u8IR_DBG_TEMP;
		}

		result = TRUE;
	}

	return result;
}

void Set_To_Thermistor_Table(void)
{
	u8Thermal_Id = Use_Thermistor;					// Change to thermistor if IR access fail or write K value fail
	u8IR_SENSOR_TEMP = 0;							// Clear IR sensor temperature
	u8IR_Init_Proc = Init_Fail;
	CLEAR_MASK(u8Thermal_Flag, IRSensorInitOK);		// Clear IR sensor init OK flag
	InitThermalTable1();
	InitThermalTable2();
}

/*
 * Average IR Temperature
 */
void IRTemperatureAVGStep(UINT8 TTemp)
{
	UINT8 i;
	IR_8S_TempBuff[u8IR_8S_Index & 0x07] = TTemp;
	u8IR_8S_Index++;

	if (u8IR_8S_Index >= 0x08)
	{
		u8IR_8S_Index = 0;
		wTemp1 = 0;

		for (i = 0; i <= 0x07; i++)
		{
			wTemp1 += IR_8S_TempBuff[i];
		}

		u8IR_8S_Temp = (UINT8)((wTemp1 >> 0x03));
		u8IR_SENSOR_TEMP = u8IR_8S_Temp;
	}
}

//-----------------------------------------------------------------------------
// Reading thermal Chip ID
//-----------------------------------------------------------------------------
void ReadIRThermalID(void)
{
	// To detect thermal IC ID
#if (SupportThermalSensor1)
	ThermalICInitIndex_1 = 0;
#endif
#if (SupportThermalSensor2)
	ThermalICInitIndex_2 = 0;
#endif
}
#endif  /* (IRSensorSupport) */

