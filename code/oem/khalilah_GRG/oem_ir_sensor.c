/*
 * TITLE: OEM_IR_SENSOR.C - IR Sensor function code
 *
 * Copyright (c) 2023-2024, Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission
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

#if (IR_SENSOR_SUPPORT)

/**
 * @brief Services the IR sensor state machine, handling initialization, configuration, and regular temperature readings.
 *
 * This function manages the IR sensor's operation via a state machine implemented in the `u8IR_Service_Status` variable.
 * It performs sensor reset, firmware version check, parameter read/write (K/D values), error handling, and temperature acquisition.
 * The function includes mechanisms for retrying failed operations, debouncing, and error status reporting.
 *
 * Key features:
 * - Debounce logic for sensor operations and sleep support.
 * - Stepwise sensor initialization and configuration, including firmware and calibration parameter verification.
 * - Retry handling for write operations with limited attempts, fallback to thermistor table on failure.
 * - Status and error reporting through mask manipulation and debug functions.
 * - Support for sensor sleep/wake-up operations if enabled.
 * - Integration with thermal table initialization for specific fan control policies.
 *
 * Error and status are tracked via global/state variables, and debugging output is provided on critical failures.
 *
 * Note: Some sensor operations (e.g., O value, KL value) are conditionally compiled and may not be supported depending on configuration.
 */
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
				u8IR_Service_Status = READ_FW_VER_STEP1;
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
			HookPlatformOCPLimit();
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

/**
 * @brief Initializes the IR (Infrared) sensor for the system.
 *
 * This function sets up the IR sensor by initializing various debounce counters,
 * reset counters, and status flags. It is conditionally compiled based on the
 * HP_AMD_FAN_POLICY_25C1 macro, and may skip initialization depending on the
 * system wake state (checked via u8HOST_CS_FLAG).
 *
 * The function configures the following:
 * - Selects the IR sensor as the thermal sensor.
 * - Sets debounce and reset counters to their initial values.
 * - Clears various IR sensor-related counters and failure counts.
 * - Sets the IRSensorInitOK flag in the thermal flag variable.
 * - Updates the IR service status and initialization process state.
 *
 * @note The actual initialization may be skipped if the system is waking from a
 *       specific state, depending on the board's fan policy.
 *
 * @return Always returns 1 to indicate the function was executed.
 */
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

/**
 * @brief Sends a reset command to the IR sensor via SMBus/I2C.
 *
 * This function writes the reset command (0x00 0x06) to the IR sensor using the
 * I2CCompatibleWrite2Read function. Due to a known issue where the IR sensor does not
 * acknowledge (ACK) the reset command, the function forcibly returns TRUE as a workaround.
 *
 * @return UINT8 Returns TRUE to indicate the reset command was sent (workaround).
 */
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

/**
 * @brief Initiates the first step to read the firmware version from the OST IR sensor.
 *
 * This function prepares a 2-byte command and sends it to the IR sensor via SMBus/I2C.
 * It writes the command bytes (0x0E, 0x74) to the sensor and checks if the write operation
 * was successful using the I2CCompatibleWrite2Read function.
 *
 * @return UINT8 Returns TRUE if the write operation was successful, otherwise FALSE.
 */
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

/**
 * @brief Reads the firmware version of the OST IR sensor (Step 2).
 *
 * This function sends a specific command (0x86, 0x21) to the IR sensor via SMBus/I2C
 * and attempts to read back the firmware version into the IR_Version buffer.
 *
 * @return UINT8 Returns TRUE if the read operation was successful, otherwise FALSE.
 */
UINT8 Read_OST_IR_FW_Ver_Step2(void)
{
	UINT8 result = FALSE;
	I2C_WR_BUFFER[0] = 0x86;

	if (I2CCompatibleWrite2Read(IRSensorSMBusChannel, OSTIRSensorAddr, 1, &I2C_WR_BUFFER[0], 2, &IR_Version[0]))
	{
		result = TRUE;
	}

	return result;
}

/**
 * @brief Reads the K value from the OST IR sensor (Step 1).
 *
 * This function prepares a write buffer with specific command bytes (0x0E, 0x30)
 * and performs an I2C-compatible write-then-read operation to the IR sensor.
 * If the operation is successful, it returns TRUE; otherwise, it returns FALSE.
 *
 * @return UINT8 Returns TRUE if the I2C write-then-read operation is successful, FALSE otherwise.
 */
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

/**
 * @brief Reads the K value from the OST IR sensor (step 2).
 *
 * This function sends a command (0x86) to the IR sensor via SMBus/I2C and attempts to read
 * 2 bytes of K value data into the IR_Kvalue buffer. The function returns TRUE if the
 * read operation is successful, otherwise returns FALSE.
 *
 * @return UINT8 Returns TRUE if the K value was successfully read, FALSE otherwise.
 */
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

/**
 * @brief Writes specific values to the IR sensor register using I2C communication.
 *
 * This function prepares a 2-byte write buffer with predefined values (0x0E and 0x31)
 * and sends it to the IR sensor via the SMBus channel. It uses the I2CCompatibleWrite2Read
 * function to perform the write operation. The function returns TRUE if the write
 * operation is successful, otherwise returns FALSE.
 *
 * @return UINT8 Returns TRUE (1) if the write operation is successful, FALSE (0) otherwise.
 */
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

/**
 * @brief Writes the OST IR K LSB value to the IR sensor via SMBus.
 *
 * This function prepares a 2-byte write buffer with a command (0x0F) and the value of OST_IR_K_LSB,
 * then sends it to the IR sensor using the I2CCompatibleWrite2Read function. The function returns
 * TRUE if the write operation is successful, otherwise returns FALSE.
 *
 * @return UINT8 Returns TRUE if the write operation succeeds, FALSE otherwise.
 */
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

/**
 * @brief Writes the MSB value for OST IR sensor (Step 1) via I2C.
 *
 * This function prepares a 2-byte write buffer with specific values (0x0E, 0x30)
 * and sends it to the IR sensor using the I2CCompatibleWrite2Read function.
 * It returns TRUE if the write operation is successful, otherwise FALSE.
 *
 * @return UINT8 Returns TRUE if the write operation succeeds, FALSE otherwise.
 */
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

/**
 * @brief Writes the OST IR K MSB value to the IR sensor via SMBus.
 *
 * This function prepares a 2-byte write buffer with the register address (0x0F)
 * and the value of OST_IR_K_MSB, then performs a compatible write operation to
 * the IR sensor using the I2CCompatibleWrite2Read function. The function returns
 * TRUE if the write operation is successful, otherwise returns FALSE.
 *
 * @return UINT8 Returns TRUE if the write operation is successful, FALSE otherwise.
 */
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
/**
 * @brief Reads the OST IR sensor data (Step 1) via I2C communication.
 *
 * This function prepares a write buffer with specific command bytes and initiates
 * an I2C-compatible write-then-read operation to the IR sensor. It returns TRUE if
 * the operation is successful, otherwise FALSE.
 *
 * @return UINT8 Returns TRUE (1) if the I2C operation succeeds, otherwise FALSE (0).
 */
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

/**
 * @brief Reads the IR sensor D value (step 2) via SMBus/I2C communication.
 *
 * This function prepares a write buffer with the command 0x86 and performs an I2C-compatible
 * write-then-read operation to the IR sensor. If the operation is successful, it returns TRUE.
 *
 * @return UINT8 Returns TRUE if the I2C write-read operation succeeds, otherwise FALSE.
 */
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

/**
 * @brief Writes specific data to the IR sensor using SMBus/I2C protocol.
 *
 * This function writes two bytes (0x0E and 0x33) to the IR sensor at the address specified by
 * OSTIRSensorAddr on the channel IRSensorSMBusChannel. It uses the I2CCompatibleWrite2Read
 * function to perform the write operation. The function returns TRUE if the write operation
 * is successful, otherwise returns FALSE.
 *
 * @return UINT8 Returns TRUE (1) if the write operation succeeds, FALSE (0) otherwise.
 */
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

/**
 * @brief Writes the OST IR D LSB value to the IR sensor via SMBus.
 *
 * This function prepares a 2-byte buffer with the command and data to be sent to the IR sensor.
 * It then performs a write operation using the I2CCompatibleWrite2Read function.
 *
 * @return UINT8 Returns TRUE if the write operation is successful, otherwise FALSE.
 */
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

/**
 * @brief Writes the MSB step 1 command to the OST IR sensor via SMBus/I2C.
 *
 * This function prepares a 2-byte command (0x0E, 0x32) and sends it to the
 * IR sensor using the I2CCompatibleWrite2Read function. It returns TRUE if
 * the write operation is successful, otherwise returns FALSE.
 *
 * @return UINT8 Returns TRUE (1) if the write operation succeeds, FALSE (0) otherwise.
 */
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

/**
 * @brief Writes the OST IR D MSB value to the IR sensor via I2C.
 *
 * This function prepares a 2-byte write buffer with a command (0x0F) and the value of OST_IR_D_MSB,
 * then sends it to the IR sensor using the I2CCompatibleWrite2Read function. The function returns
 * TRUE if the write operation is successful, otherwise returns FALSE.
 *
 * @return UINT8 Returns TRUE (1) if the write operation succeeds, FALSE (0) otherwise.
 */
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
/**
 * @brief Performs the first step of reading the OST IR sensor output value.
 *
 * This function prepares a 2-byte write buffer with specific command values (0x0E and 0x34)
 * and initiates an I2C-compatible write-then-read operation to the IR sensor.
 * If the I2C operation is successful, the function returns TRUE; otherwise, it returns FALSE.
 *
 * @return UINT8 Returns TRUE if the I2C write-then-read operation succeeds, otherwise FALSE.
 */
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

/**
 * @brief Reads the OST IR sensor O value (step 2) via SMBus/I2C.
 *
 * This function sends a command (0x86) to the IR sensor over the specified SMBus/I2C channel,
 * then attempts to read 2 bytes of data into the IR_Ovalue buffer. The function returns TRUE
 * if the write-read operation is successful, otherwise returns FALSE.
 *
 * @return UINT8 Returns TRUE if the I2C write-read operation succeeds, FALSE otherwise.
 */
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

/**
 * @brief Writes specific data to the OST IR sensor's register using SMBus/I2C.
 *
 * This function prepares a 2-byte write buffer with predefined values (0x0E and 0x35)
 * and sends it to the IR sensor via the SMBus/I2C interface. The function uses
 * I2CCompatibleWrite2Read to perform the write operation.
 *
 * @return UINT8 Returns TRUE if the write operation succeeds, otherwise FALSE.
 */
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

/**
 * @brief Writes the OST IR O LSB value to the IR sensor via SMBus/I2C.
 *
 * This function prepares a 2-byte write buffer with a command (0x0F) and the value of OST_IR_O_LSB,
 * then sends it to the IR sensor using the I2CCompatibleWrite2Read function.
 *
 * @return UINT8 Returns TRUE if the write operation was successful, otherwise FALSE.
 */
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

/**
 * @brief Writes the OST IR O MSB Step 1 command to the IR sensor via SMBus.
 *
 * This function prepares a 2-byte command (0x0E, 0x34) and sends it to the IR sensor
 * using the I2CCompatibleWrite2Read function. The function returns TRUE if the write
 * operation is successful, otherwise returns FALSE.
 *
 * @return UINT8 Returns TRUE (1) if the write operation is successful, FALSE (0) otherwise.
 */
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

/**
 * @brief Writes the OST IR O MSB value to the IR sensor via I2C.
 *
 * This function prepares a 2-byte buffer with the register address (0x0F) and the value of
 * OST_IR_O_MSB, then performs an I2C write operation to the IR sensor using the
 * I2CCompatibleWrite2Read function. If the write operation is successful, the function returns TRUE.
 *
 * @return UINT8 Returns TRUE if the write operation is successful, otherwise FALSE.
 */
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
/**
 * @brief Reads the OST IR KL value (Step 1) from the IR sensor via SMBus/I2C.
 *
 * This function prepares a 2-byte write buffer with specific command values (0x0E, 0x36)
 * and initiates a compatible I2C write-then-read operation to the IR sensor.
 * If the I2C operation is successful, the function returns TRUE; otherwise, FALSE.
 *
 * @return UINT8 Returns TRUE if the I2C write-then-read operation succeeds, otherwise FALSE.
 */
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

/**
 * @brief Reads the KL value from the OST IR sensor (Step 2).
 *
 * This function prepares a write buffer with the command 0x86 and performs an I2C-compatible
 * write-then-read operation to the IR sensor. If the operation is successful, it returns TRUE.
 *
 * @return UINT8 Returns TRUE if the I2C read operation is successful, otherwise FALSE.
 */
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

/**
 * @brief Writes specific values to the IR sensor via I2C as part of step 1 for OST IR KL LSB configuration.
 *
 * This function prepares a 2-byte buffer with predefined values (0x0E and 0x37) and sends it to the IR sensor
 * using the I2CCompatibleWrite2Read function. The function returns TRUE if the write operation is successful,
 * otherwise returns FALSE.
 *
 * @return UINT8 Returns TRUE (non-zero) if the write operation succeeds, FALSE (zero) otherwise.
 */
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

/**
 * @brief Writes the OST IR KL LSB value to the IR sensor via SMBus.
 *
 * This function prepares a 2-byte write buffer with a command (0x0F) and the value of
 * OST_IR_KL_LSB, then sends it to the IR sensor using the I2CCompatibleWrite2Read function.
 *
 * @return UINT8 Returns TRUE if the write operation was successful, otherwise FALSE.
 */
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

/**
 * @brief Writes specific values to the IR sensor via I2C and checks for successful communication.
 *
 * This function sets up a two-byte write buffer with predefined values (0x0E and 0x36)
 * and sends it to the IR sensor using the I2CCompatibleWrite2Read function.
 * It returns TRUE if the write operation is successful, otherwise FALSE.
 *
 * @return UINT8 Returns TRUE if the write operation succeeds, otherwise FALSE.
 */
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

/**
 * @brief Writes the OST IR KL MSB value to the IR sensor via SMBus.
 *
 * This function prepares a 2-byte write buffer with a command (0x0F) and the value of OST_IR_KL_MSB,
 * then sends it to the IR sensor using the I2CCompatibleWrite2Read function. The function returns TRUE
 * if the write operation is successful, otherwise returns FALSE.
 *
 * @return UINT8 Returns TRUE if the write operation succeeds, FALSE otherwise.
 */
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
/**
 * @brief Puts the IR sensor into sleep mode.
 *
 * This function sends a sequence of I2C commands to the IR sensor to transition it into sleep mode.
 * It first writes a command (0x0E, 0xC9) to the sensor, and if successful, sends a second command (0x0F, 0x99).
 * Upon successful completion of both commands, it updates control flags and debounce counters to reflect
 * the new sleep state of the IR sensor.
 *
 * Global Variables Modified:
 * - I2C_WR_BUFFER: Used to store the I2C command bytes.
 * - u8IR_Sensor_Ctrl: The control register for the IR sensor, updated to set the sleep mask.
 * - u8IR_Debounce: Debounce counter for IR sensor events, set to 20.
 * - u8IR_Debounce2: Secondary debounce counter, set to 11.
 * - u8IR_Service_Status: Status variable updated to indicate the IR sensor is in sleep mode.
 *
 * Preconditions:
 * - IRSensorSMBusChannel and OSTIRSensorAddr must be properly initialized.
 *
 * @note This function assumes that the I2CCompatibleWrite2Read function handles the I2C communication and returns a non-zero value on success.
 */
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

/**
 * @brief Sets the OTI IR sensor to wake-up mode.
 *
 * This function sends a command to the IR sensor via I2C to wake it up from sleep mode.
 * It writes specific values to the I2C write buffer and performs a compatible write-read operation.
 * If the operation is successful, it clears the IRSleep mask in the IR sensor control variable.
 *
 * @return UINT8 Returns TRUE if the wake-up command was successfully sent and acknowledged, FALSE otherwise.
 */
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

/**
 * @brief Reads the object and ambient temperature from the IR sensor via I2C.
 *
 * This function communicates with the IR sensor over the specified I2C channel to read
 * temperature data. It verifies data consistency, handles error conditions such as sensor lock
 * or abnormal readings, and updates global variables with the latest temperature values.
 * If repeated identical readings are detected, it may trigger a sensor reset and set error flags.
 * The function also supports debug output and special handling for AMD platforms.
 *
 * @return UINT8 Returns TRUE if the temperature was successfully read and processed, FALSE otherwise.
 */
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

/**
 * @brief Switches the system to use the thermistor temperature table.
 *
 * This function is called when IR sensor access fails or writing the K value fails.
 * It performs the following actions:
 * - Sets the thermal sensor ID to use the thermistor.
 * - Clears the IR sensor temperature variable.
 * - Sets the IR initialization process status to failure.
 * - Clears the IR sensor initialization OK flag.
 * - Initializes the first and second thermal tables for thermistor operation.
 */
void Set_To_Thermistor_Table(void)
{
	u8Thermal_Id = Use_Thermistor;					// Change to thermistor if IR access fail or write K value fail
	u8IR_SENSOR_TEMP = 0;							// Clear IR sensor temperature
	u8IR_Init_Proc = Init_Fail;
	HookPlatformOCPLimit();
	CLEAR_MASK(u8Thermal_Flag, IRSensorInitOK);		// Clear IR sensor init OK flag
	InitThermalTable1();
	InitThermalTable2();
}

/**
 * @brief Updates the IR temperature buffer with a new temperature reading and computes the average.
 *
 * This function stores the provided temperature value (TTemp) into a circular buffer of the last 8 readings.
 * When the buffer is full (after 8 readings), it calculates the average of the 8 values and updates the
 * global temperature variables accordingly.
 *
 * @param TTemp The new temperature reading to be added to the buffer.
 *
 * Globals used:
 * - IR_8S_TempBuff[]: Buffer holding the last 8 temperature readings.
 * - u8IR_8S_Index: Index for the circular buffer.
 * - wTemp1: Temporary variable for summing buffer values.
 * - u8IR_8S_Temp: Stores the computed average temperature.
 * - u8IR_SENSOR_TEMP: Stores the final average temperature for external use.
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

/**
 * @brief Reads and initializes the thermal IC ID(s).
 *
 * This function detects and initializes the thermal IC ID(s) by resetting
 * the initialization index variables for supported thermal sensors.
 * The function checks for the presence of SupportThermalSensor1 and
 * SupportThermalSensor2 macros to determine which sensors are supported,
 * and resets their respective initialization indices to zero.
 *
 * @note The actual detection and further initialization logic may be
 * implemented elsewhere. This function only resets the indices.
 */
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

