/*
 * TITLE: OEM_GPU.C - gpu control function code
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
#define DEBUG_GPU			FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_GPU)
	#define GPU_RamDebug(x)		RamDebug(x)
#else
	#define GPU_RamDebug(x)   	{}
#endif

/**
 * @brief Manages GPU temperature protection mechanisms.
 *
 * This function monitors the GPU temperature and triggers various protection mechanisms
 * based on predefined temperature thresholds:
 *
 * 1. If the GPU temperature exceeds the throttle-on limit (T_GPU_THROTTLE_ON_LIMIT) but is less than 127,
 *    it sets the PROCHOT (processor hot) cause flag to indicate GPU over-temperature.
 *    If the temperature drops below the throttle-off limit (T_GPU_THROTTLE_OFF_LIMIT), the flag is cleared.
 *
 * 2. If the GPU temperature exceeds the hibernation threshold (VGAHotS4Temp) but is less than 127,
 *    it increments a timer (u8GPU_OTP_S4_Time). If the timer exceeds the S4 limit (T_GPU_HOT_TO_S4_LIMIT),
 *    it triggers a system event to enter hibernation (S4), sets the CPU temperature to its maximum (Tj_max),
 *    and records the shutdown cause.
 *
 * 3. If the GPU temperature exceeds the shutdown threshold (VGAShDnHotTemp) but is less than 127,
 *    it increments another timer (u16GPU_OTP_S5_Time). If the timer exceeds the S5 limit (T_GPU_HOT_TO_S5_LIMIT),
 *    it triggers a system shutdown (S5).
 *
 * The function also supports a debug temperature override (u8GPU_Dbg_Temp).
 *
 * @note This function should be called periodically to ensure timely protection response.
 */
void GPUTempManager(void)		// [CHECKED]
{
	UINT8 vga_temp;
	vga_temp = u8GPU_TEMP;

	if (u8GPU_Dbg_Temp != 0)
	{
		vga_temp = u8GPU_Dbg_Temp;
	}

	/*
	 * GPU temperature over temperature protect level #1 to turn on PROHOT
	 */
	if ((vga_temp >= T_GPU_THROTTLE_ON_LIMIT) && (vga_temp < 127))
	{
		SET_MASK(u8GPU_Prochot_Cause, GPU_Over_Temp);
	}
	else if ((vga_temp <= T_GPU_THROTTLE_OFF_LIMIT) && (vga_temp < 127))
	{
		CLEAR_MASK(u8GPU_Prochot_Cause, GPU_Over_Temp);
	}

	/*
	 * GPU temperature over temperature protect level #2 to enter hibernation
	 */
	if ((vga_temp >= VGAHotS4Temp) && (vga_temp < 127))
	{
		if (++u8GPU_OTP_S4_Time > T_GPU_HOT_TO_S4_LIMIT)
		{
			u8GPU_OTP_S4_Time = 0x00;
			SET_MASK(u8RTM_EVENT, gpu_hot_to_s4);
			/* Set CPU temperature to Tj_max to notify system into S4 */
			u8CPU_TEMP = u8CPU_TjMax;
			ShutdownCauseFIFO(S4_GPU_HOT_TO_S4);
		}
	}
	else
	{
		u8GPU_OTP_S4_Time = 0x00;
	}

	/*
	 * GPU temperature over temperature protect level #3 to shutdown
	 */
	if ((vga_temp >= VGAShDnHotTemp) && (vga_temp < 127))
	{
		if (++u16GPU_OTP_S5_Time > T_GPU_HOT_TO_S5_LIMIT)
		{
			u16GPU_OTP_S5_Time = 0x00;
			Oem_RequestTriggerS0S5(SC_VGAHOT, TurnOffRVCC);
		}
	}
	else
	{
		u16GPU_OTP_S5_Time = 0x00;
	}
}

/**
 * @brief Reads the GPU thermal sensor and updates the GPU temperature value.
 *
 * This function checks several system flags to determine if it is appropriate to poll the GPU temperature
 * via SMBus. If all required conditions are met (SMBus not stopped, no SMBus failure, no NV GC6 request/ack,
 * and dGPU is enabled), it sets a flag to poll the GPU temperature. If the dGPU is not enabled, it sets the
 * GPU temperature to 0. If there is an SMBus failure, it sets the GPU temperature to 80 as a fallback.
 *
 * The function is intended to be called periodically (every 500ms or 1 second).
 */
void ReadGPUThermalSensor(void)		// [CHECKED] USE 500MS OR 1 SEC?
{
	if (IS_MASK_CLEAR(u8RTM_EVENT, stop_smbus))
	{
		if (IS_MASK_CLEAR(u8SYS_MISC3, gpu_smbus_fail))
		{
			if (IS_MASK_CLEAR(u8SYS_MISC3, nv_gc6_request) && IS_MASK_CLEAR(u8SYS_MISC3, nv_gc6_ack))
			{
				if (IS_MASK_SET(u8SYS_MISC1, dgpu_en))
				{
					SET_MASK(u8SMBus3_Flag1, F_Poll_GPU);
				}
				else
				{
					/* set VGA temp to 0 when system turn off GPU */
					u8GPU_TEMP = 0x00;
				}
			}
		}
		else
		{
			u8GPU_TEMP = 80;
		}
	}
}

/**
 * @brief Clears the GPU read failure counter.
 *
 * This function resets the GPU temporary failure count variable to zero,
 * effectively clearing any recorded GPU read failures.
 */
void ClearGPUReadFailCounter(void)
{
	u8GPU_Temp_FailCount = 0x00;
}

/**
 * @brief Increments the GPU temperature read failure counter and resets it if the limit is reached.
 *
 * This function increases the value of the GPU temperature read failure counter (`u8GPU_Temp_FailCount`)
 * by one. If the counter reaches or exceeds the predefined limit (`T_GPU_READ_FAIL_LIMIT`),
 * it calls `ClearGPUReadFailCounter()` to reset the counter.
 */
void SetGPUReadFailCounter(void)
{
	if (++u8GPU_Temp_FailCount >= T_GPU_READ_FAIL_LIMIT)
	{
		ClearGPUReadFailCounter();
	}
}

#if (AMD_THERMAL_SUPPORT)
const UINT8 AMD_R17M130_GPU_W_ADDRESS[] = {0x0F, 0x00, 0x01, 0xC5};
const UINT8 AMD_GPU_W_ADDRESS[] = {0x0F, 0x00, 0x00, 0x8E};
const UINT8 AMD_GPU_W_DATA[] = {0xC0, 0x30, 0x00, 0x14};
const UINT8 AMD_GPU_W_TEMPER_ADDRESS[] = {0x0F, 0x00, 0x00, 0x8F};

/**
 * @brief Initializes the AMD GPU by sending configuration blocks via the SMBus interface.
 *
 * This function iterates through three initialization stages for the AMD GPU,
 * each time preparing a 4-byte block of data to be sent using the SMBus. Depending on
 * the current stage, the respective address or data array is selected. After sending
 * the configuration block in the final stage, several status and debounce flags
 * related to the GPU are set to their default states.
 *
 * External/internal dependencies:
 * - Utilizes macros, hardware registers, and I2C/SMBus communication routines
 *   such as `bWSMBusBlock`, `SET_MASK`, and global/system variables.
 *
 * Stages:
 *   0: Initialize with AMD GPU address block.
 *   1: Initialize with AMD GPU data block.
 *   2: Initialize with AMD GPU temperature address block.
 *
 * After the last stage, sets internal flags and clears power debounce triggers.
 */
void InitAMDGPU(void)
{
	UINT8 AMDGPUData[4],data_index,InitM93_temp;

	for (u8AMD_INIT_INDEX = 0; u8AMD_INIT_INDEX < 3; u8AMD_INIT_INDEX++)
	{
		switch (u8AMD_INIT_INDEX)
		{
		case    0:
			for (data_index=0; data_index<=3; data_index++)
			{
				AMDGPUData[data_index]=AMD_GPU_W_ADDRESS[data_index];
				InitM93_temp = InitM93;
			}

			break;

		case    1:
			for (data_index=0; data_index<=3; data_index++)
			{
				AMDGPUData[data_index]=AMD_GPU_W_DATA[data_index];
				InitM93_temp = InitM93_D;
			}

			break;

		case    2:
			for (data_index=0; data_index<=3; data_index++)
			{
				AMDGPUData[data_index]=AMD_GPU_W_TEMPER_ADDRESS[data_index];
				InitM93_temp = InitM93;
			}

			break;
		}

		if (bWSMBusBlock(AMDVGASensorChannel, SMbusWBK,
						 GpuIthrmAddr, InitM93_temp, &AMDGPUData[0],4, 0))
		{
			if (u8AMD_INIT_INDEX >= 2)
			{
				SET_MASK(u8SYS_MISC1,amd_gpu_ready);
				u8GPU_PwrDebounce_Trigger = 0;
				u8GPU_PwrDebounce_Release = 0;
				u16GPU_Pwr_QEvent_Time = 0;
			}
		}
	}
}

/**
 * @brief Monitors the AMD GPU power good (PG) and initialization process.
 *
 * This function manages the GPU power state machine by reading and updating status flags
 * in the u8SYS_MISC1 register and related variables. It tracks the GPU initialization,
 * readiness, and hardware power good (HWPG) events, and handles corresponding timers and
 * temperature buffer initialization. Depending on the current state (encoded in bTemp1),
 * it performs the following actions:
 *   - Resets process and fail timers, clears initialization and ready flags, and resets temperature buffers.
 *   - Increments fail or process timers and clears flags if timeouts occur.
 *   - Invokes AMD GPU initialization or temperature polling routines after required delays.
 *   - Handles GPU temperature reading via SMBus when appropriate.
 *
 *  bit[2] : Power on flag
 *  bit[1] : GPU Power OK
 *  bit[0] : GPU Power Enable
 *
 * The function uses several macros and helper functions such as IS_MASK_SET, CLEAR_MASK,
 * SET_MASK, InitAMDGPU, Hook_PollVGA, and Error_PollVGA to perform register manipulations
 * and hardware interactions.
 *
 * @note This function is specific to AMD GPU management and assumes the presence of certain
 * hardware registers and helper routines.
 */
void MonitorGPUPG(void)
{
	bTemp1=0;

	if (u8SYS_MISC1,amd_gpu_ready)
	{
		bTemp1 |= (BIT3);
	}
	else
	{
		bTemp1 &= (~BIT3);
	}

	if (u8SYS_MISC1,amd_gpu_init)
	{
		bTemp1 |= (BIT2);
	}
	else
	{
		bTemp1 &= (~BIT2);
	}

	if (IS_MASK_SET(u8SYS_MISC1,dgpu_en)) //wait BIOS set VGA power
	{
		bTemp1 |= (BIT1);
	}
	else
	{
		bTemp1 &= (~BIT1);      //for Muxless
	}

	if (IS_MASK_SET(u8SYS_MISC1,dgpu_en))     // //wait BIOS set VGA power
	{
		bTemp1 |= (BIT0);
	}
	else
	{
		bTemp1 &= (~BIT0);      //for Muxless
	}

	switch (bTemp1)
	{
	case 0x0D:
	case 0x0C:
	case 0x00:
	case 0x02:
	case 0x04:
	case 0x05:
	case 0x06:
		u16GPU_Process_Time = 0;
		u16GPU_HWPG_Fail_Time = 0;
		CLEAR_MASK(u8SYS_MISC1,amd_gpu_init);
		CLEAR_MASK(u8SYS_MISC1,amd_gpu_ready);
		u8GPU_TEMP = 0;
		AMD_GPU_Temp_Buf[0] = 0;
		AMD_GPU_Temp_Buf[1] = 0;
		AMD_GPU_Temp_Buf[2] = 0;
		AMD_GPU_Temp_Buf[3] = 0;
		u8GPU_Avg_Temp = 0;
		break;

	case 0x01:
		u16GPU_HWPG_Fail_Time++;

		if (u16GPU_HWPG_Fail_Time > 2000)         // delay 2.0 sec to wait GPU power good event
		{
			u16GPU_HWPG_Fail_Time = 0;
			CLEAR_MASK(u8SYS_MISC1,amd_gpu_init);
			CLEAR_MASK(u8SYS_MISC1,amd_gpu_ready);
		}

		break;

	case 0x03:
		u16GPU_Process_Time++;

		if (u16GPU_Process_Time > 5000)         // delay 5.0 sec to init AMD GPU chipset
		{
			u16GPU_Process_Time = 0;
			u16GPU_HWPG_Fail_Time = 0;
			SET_MASK(u8SYS_MISC1,amd_gpu_init);
			//                  InitAMDGPU();
		}

		break;

	case 0x07:
		u16GPU_Process_Time++;

		if (u16GPU_Process_Time > 2000)         // delay 5.0 sec to start detect AMD GPU chipset tempterature.
		{
			u16GPU_Process_Time = 0;
			u16GPU_HWPG_Fail_Time = 0;
			InitAMDGPU();
		}

		break;

	case 0x0F:
		u16GPU_Process_Time++;

		if (u16GPU_Process_Time > 500)          // delay 0.5 sec to read AMD GPU chipset
		{
			if (!u8RTM_EVENT,stop_smbus)
			{
				if (bRSMBusBlock(AMDVGASensorChannel, SMbusRBK, GpuIthrmAddr, ReadM93Tx, &AMD_GPU_Temp_Buf[0], 0))
				{
					Hook_PollVGA();
				}
				else
				{
					Error_PollVGA();
				}
			}

			u16GPU_Process_Time = 0;
		}

		break;

	default:
		break;
	}
}

#endif

#if (VGA_TEMP_SENSOR_SUPPORT||AMD_THERMAL_SUPPORT)
/**
 * @brief Updates the GPU temperature buffer and calculates the average GPU temperature.
 *
 * This function reads the current GPU temperature from the appropriate sensor or buffer,
 * applies an offset, and stores it in a circular buffer. If enough samples have been collected,
 * it computes the average temperature over the last four readings and updates the global
 * average and current GPU temperature variables.
 *
 * Sensor source is selected based on compile-time configuration macros:
 * - If VGA_TEMP_SENSOR_SUPPORT is enabled, uses u8GPU_Rtl_Temp.
 * - If AMD_THERMAL_SUPPORT is enabled, uses AMD_GPU_Temp_Buf[3].
 *
 * The function maintains a circular buffer of the last four temperature readings,
 * and updates the average temperature once four readings are available.
 */
void VGATemperatureAVGStep(void)
{
	UINT16 temp;
	UINT8 u8_gpu_temp,i;
#if (VGA_TEMP_SENSOR_SUPPORT)
	u8_gpu_temp = u8GPU_Rtl_Temp;
#endif /* (VGA_TEMP_SENSOR_SUPPORT) */
#if (AMD_THERMAL_SUPPORT)
	u8_gpu_temp = AMD_GPU_Temp_Buf[3];
#endif /* (AMD_THERMAL_SUPPORT) */
	u8CPU_Temp_Index = (u8CPU_Temp_Index >= 0x07)?0x04:(u8CPU_Temp_Index+1);
	GPU_Temp_Buf[u8CPU_Temp_Index & 0x03]= (u8_gpu_temp+u8GPU_Offset_Temp);

	if (u8CPU_Temp_Index < 4)
	{
		u8GPU_TEMP = u8_gpu_temp+u8GPU_Offset_Temp;
	}
	else
	{
		temp=0;

		for (i=0; i<4; i++)	{ temp += GPU_Temp_Buf[i]; }

		u8GPU_Avg_Temp = (UINT8)(temp >> 2);
		u8GPU_TEMP = u8GPU_Avg_Temp;
	}
}
#endif /*(VGA_TEMP_SENSOR_SUPPORT||AMD_THERMAL_SUPPORT)*/


/* 	nVidia GPU TSP (Total System Power) Controller can directly sense and
 *	control the total system power during DB-DC mode.
 *
 * HW : Add an RSR sense resistor and connect it between the battery output
 * 		and Channel 3 of the OVR-M used by GPU
 * FW : The platform needs to support DB-DC
 */
#if 0 // (BARREL_RTL_DX_SUPPORT)
/**
 * @brief Sets the GPU Dx state based on adapter and battery status.
 *
 * This function checks the adapter input and smart adapter status to determine the appropriate
 * value to set in the GPU_Dx_Data_Buf at the F_ACDC_Index. If the adapter is present and the
 * smart adapter status is at least ADP_WMI_Light, it sets the buffer to 0xD4 and updates the GPU
 * buffer. Otherwise, it evaluates the battery RSOC (Relative State of Charge):
 *   - If RSOC is 15 or less, it sets a notification mask and the buffer to 0xD4, then updates.
 *   - If RSOC is 20 or more, or the notification mask is clear, it clears the notification mask,
 *     sets the buffer to 0xD1, and updates.
 *
 * The function uses several macros and global variables for state checks and updates.
 */
void SetBarrelAdpDxState(void)
{
	if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
	{
		if (u8SMART_ADAPTER_STATUS >= ADP_WMI_Light)
		{
			GPU_Dx_Data_Buf[F_ACDC_Index] = 0xD4;
			gpu_set_dx_buffer();
		}
		else
		{
			if (u8BAT1_RSOC <= 15)
			{
				SET_MASK(u8BAT1_MISC,bat_dx_notify_change);
				GPU_Dx_Data_Buf[F_ACDC_Index] = 0xD4;
				gpu_set_dx_buffer();
			}
			else if ((u8BAT1_RSOC >= 20) || IS_MASK_CLEAR(u8BAT1_MISC,bat_dx_notify_change))
			{
				CLEAR_MASK(u8BAT1_MISC,bat_dx_notify_change);
				GPU_Dx_Data_Buf[F_ACDC_Index] = 0xD1;
				gpu_set_dx_buffer();
			}
		}
	}
}
#endif

#if 0
/**
 * @brief Clears the GPU Dx data buffer by setting each element to 0xD1.
 *
 * This function iterates over the first 4 elements of the GPU_Dx_Data_Buf array
 * and assigns the value 0xD1 to each element. It is typically used to reset or
 * initialize the buffer to a known state before use.
 *
 * @note Assumes that GPU_Dx_Data_Buf is an array with at least 4 elements.
 */
void ClearGPUDxBuffer(void)
{
	BYTE Index;

	for (Index=0; Index<4; Index++)
	{
		GPU_Dx_Data_Buf[Index] = 0xD1;
	}
}
#endif

#if (nVidia_DBDC_SUPPORT)
/**
 * @brief Handles dynamic GPU boost event based on system power and battery status.
 *
 * This function monitors the system state and manages GPU dynamic boosting.
 * The GPU boost feature is enabled or disabled based on the following conditions:
 * - The ACPI OS support must be active (`IS_MASK_SET(u8SYS_MISC1, acpi_os)`).
 * - The system must be in S0 state (`SystemIsS0`).
 * - The battery cell count must be 3 (`u8BAT1_Cell == 3`).
 *
 * When an AC adapter is plugged in, the function ensures DBDC is enabled.
 * When running on battery, DBDC is enabled or disabled based on battery relative state of charge (`u8BAT1_RSOC`)
 * compared to a defined threshold (`NVDC_ON_CAP`). Relevant ECQ events are triggered accordingly.
 *
 * No parameters or return value.
 */
void GpuDynamicBoostEvent(void)
{
	if (IS_MASK_SET(u8SYS_MISC1,acpi_os)
			&& SystemIsS0
			&& (u8BAT1_Cell == 3))
	{
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
		{
			/* AC adapter Plug in */
			CLEAR_MASK(u8NV_DB20_Status,NV_DBDC_Disable);
			ECQEvent(Q_DBDC_Enable, SCIMODE_NORMAL);
		}
		else
		{
			if (u8BAT1_RSOC < NVDC_ON_CAP)
			{
				SET_MASK(u8NV_DB20_Status,NV_DBDC_Disable);
				ECQEvent(Q_DBDC_Disable, SCIMODE_NORMAL);
			}
			else
			{
				CLEAR_MASK(u8NV_DB20_Status,NV_DBDC_Disable);
				ECQEvent(Q_DBDC_Enable, SCIMODE_NORMAL);
			}
		}
	}
}

/**
 * @brief Handles dynamic GPU boost control based on system and battery status.
 *
 * This function manages the enabling and disabling of GPU dynamic boost (DBDC)
 * depending on several system conditions:
 * - ACPI OS is present.
 * - The adapter is not connected.
 * - The system is in S0 (working) state.
 * - The battery cell count is 3.
 *
 * If DBDC is currently enabled and the battery relative state of charge (RSOC)
 * drops below the defined threshold (NVDC_ON_CAP), DBDC is disabled, an event
 * is triggered, and GPU duplex settings are cleared.
 *
 * If DBDC is disabled and the battery RSOC rises above or equals the threshold,
 * and the DBDC OTP (one-time programmable) disable flag is not set, DBDC is
 * re-enabled and an event is triggered.
 *
 * This function ensures optimal GPU performance while protecting battery health.
 */
void GpuDynamicBoostHandle(void)		// NEED TO CHECK
{
	if (IS_MASK_SET(u8SYS_MISC1,acpi_os)
			&& IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin)
			&& SystemIsS0
			&& (u8BAT1_Cell == 3))
	{
		if (IS_MASK_CLEAR(u8NV_DB20_Status,NV_DBDC_Disable) && (u8BAT1_RSOC < NVDC_ON_CAP))
		{
			SET_MASK(u8NV_DB20_Status,NV_DBDC_Disable);
			ECQEvent(Q_DBDC_Disable, SCIMODE_NORMAL);
			GpuClearDplxSetting();
		}
		else if ((IS_MASK_SET(u8NV_DB20_Status,NV_DBDC_Disable) && (u8BAT1_RSOC >= NVDC_ON_CAP))
				 && (IS_MASK_CLEAR(u8NV_DB20_Status,NV_DBDC_Otp)))
		{
			CLEAR_MASK(u8NV_DB20_Status,NV_DBDC_Disable);
			ECQEvent(Q_DBDC_Enable, SCIMODE_NORMAL);
		}
	}
}
#endif

/**
 * @brief Polls the VGA status and applies necessary workarounds.
 *
 * This function checks the status of the discrete GPU enable flag (dgpu_en)
 * within the system miscellaneous register (u8SYS_MISC1). If the flag is not set
 * and the GPU status fail workaround (GPU_STATUS_FAIL_WA) is enabled, it increments
 * a timer (u8GPU_Enable_WA_Timer). Once the timer reaches a threshold (20), it sets
 * the dgpu_en flag and resets the timer, serving as a workaround for missing VGA flag.
 *
 * After handling the workaround, the function clears the GPU read fail counter.
 * If either VGA temperature sensor support (VGA_TEMP_SENSOR_SUPPORT) or AMD thermal
 * support (AMD_THERMAL_SUPPORT) is enabled, it updates the average VGA temperature.
 */
void Hook_PollVGA(void)
{
#ifdef GPU_STATUS_FAIL_WA

	if (IS_MASK_CLEAR(u8SYS_MISC1,dgpu_en))
	{
		/*
		 * workaround for VGA flag missing
		 */
		u8GPU_Enable_WA_Timer++;

		if (u8GPU_Enable_WA_Timer >= 20)
		{
			SET_MASK(u8SYS_MISC1,dgpu_en);
			u8GPU_Enable_WA_Timer=0;
		}
	}

#endif
	ClearGPUReadFailCounter();
#if (VGA_TEMP_SENSOR_SUPPORT||AMD_THERMAL_SUPPORT)
	VGATemperatureAVGStep();
#endif
}

/**
 * @brief Polls for VGA-related errors and updates the GPU read fail counter.
 *
 * This function is responsible for handling error polling specific to VGA operations.
 * It calls SetGPUReadFailCounter() to increment or update the counter that tracks
 * GPU read failures, which may be used for error handling or diagnostics.
 */
void Error_PollVGA(void)
{
	SetGPUReadFailCounter();
}

#if (PLATFORM_ID == AMD_PLATFORM)
/**
 * @brief Sets the GPU device state based on current system conditions.
 *
 * This function manages the GPU device state by evaluating several system flags and modes,
 * such as BIOS option mode, ACPI OS status, UMA-only mode, dGPU enablement, and power source.
 * Depending on these conditions, it determines the appropriate GPU Dx state and triggers
 * events to synchronize with the BIOS or disable features as necessary.
 *
 * The function handles both AC and DC power modes:
 * - In AC mode, it checks for HP OGH existence to decide if the GPU Dx state should be
 *   controlled by HP OGH or by the EC (Embedded Controller), and sets the state accordingly.
 * - In DC mode (when NV_TSP_SUPPORT is not defined), it manages NV DBDC (Dynamic Battery
 *   Discharge Control) status and may disable DB 2.0 if necessary.
 *
 * If the calculated EC GPU Dx state differs from the BIOS GPU Dx state, and dGPU is enabled,
 * an event is sent to the BIOS to notify it of the new VGA state.
 *
 * @note This function relies on several global variables and macros to determine the
 *       system's current state and to set or clear status bits.
 */
void GpuSetDeviceState(void)
{
	if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE,thermal_factory_mode)
			&& IS_MASK_SET(u8SYS_MISC1,acpi_os)
			&& IS_MASK_CLEAR(u8SYSTEM_FLAG1,uma_only_mode)
			&& IS_MASK_CLEAR(u8EVENT_PENDING,evt_ac_dc_change))
		//&& IS_MASK_SET(u8SYS_MISC1,dgpu_en))
	{
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			if (u8SMART_ADAPTER_STATUS == ADP_WMI_Light)
			{
				if (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PortEnable))
				{
					if ((IS_MASK_SET(asPDDataS[PD_Port1].Status3, Pd_PortEnable)
							|| IS_MASK_SET(asPDDataS[PD_Port2].Status3, Pd_PortEnable)))
					{
						if ((u8SMART_ADAPTER_ID & 0x0F) == ADP_PD_65W)
						{
							u8EC_GPU_DX_STATE = 0xD5;
							u8GPU_D_Cause = 0x05;
						}
						else
						{
							u8EC_GPU_DX_STATE = 0xD2;
							u8GPU_D_Cause = 0x06;
						}
					}
				}
				else
				{
					if (IS_MASK_SET(u8EVT_Status1, Barrel_In))
					{
						switch (u8PMIC_MPS_Id)
						{
						case K_BOARD_ID_G3TQ :
						case K_BOARD_ID_G3V :
							u8EC_GPU_DX_STATE = 0xD2;
							u8GPU_D_Cause = 0x01;
							break;
						}
					}
				}
			}
			else
			{
				/* system in AC mode */
				if (IS_MASK_SET(u8HP_OGH_FLAG,HP_OGH_is_Existed))
				{
					/* GPU Dx Control by HP OGH */
					u8EC_GPU_DX_STATE = 0xD1;
				}
				else
				{
					/* GPU Dx Control by EC */
					switch (u8DPLX)
					{
					case 0 :
					case 1 :
					case 2 :
					case 3 :
						u8EC_GPU_DX_STATE = 0xD1;
						u8GPU_D_Cause = 0x04;
						break;

					case 4 :
						u8EC_GPU_DX_STATE = 0xD2;
						u8GPU_D_Cause = 0x03;
						break;

					case 5 :
						u8EC_GPU_DX_STATE = 0xD5;
						u8GPU_D_Cause = 0x02;

					default:
						break;
					}
				}
			}

			if ((u8BIOS_GPU_DX_STATE != u8EC_GPU_DX_STATE)
					&& IS_MASK_SET(u8SYS_MISC1,dgpu_en))
			{
				/* send event to BIOS throttling VGA STATE */
				ECQEvent(Q_OCP_VGA_DSTATE, SCIMODE_NORMAL);
				u8GPU_D_Cause |= 0x80;
			}
		}
		else
		{
			/* system in DC mode */
			switch (u8PMIC_MPS_Id)
			{
			case K_BOARD_ID_G3TP : /* G3TP with NV TSP function*/
				break;

			case K_BOARD_ID_G3TQ :
			case K_BOARD_ID_G3V :
			default : /* w/o NV TSP function */

				/* GPU Dx Control by EC */
				switch (u8DPLX)
				{
				case 0 :
					u8EC_GPU_DX_STATE = 0xD1;
					u8GPU_D_Cause = 0x0A;
					break;

				case 1 :
					u8EC_GPU_DX_STATE = 0xD2;
					u8GPU_D_Cause = 0x0A;
					break;

				case 2 :
					u8EC_GPU_DX_STATE = 0xD3;
					u8GPU_D_Cause = 0x09;
					break;

				case 3 :
				case 4 :
					u8EC_GPU_DX_STATE = 0xD4;
					u8GPU_D_Cause = 0x08;
					break;

				case 5 :
					u8EC_GPU_DX_STATE = 0xD5;
					u8GPU_D_Cause = 0x07;
					break;

				default:
					break;
				}

				if ((u8BIOS_GPU_DX_STATE != u8EC_GPU_DX_STATE)
						&& IS_MASK_SET(u8SYS_MISC1,dgpu_en))
				{
					/* send event to BIOS throttling VGA STATE */
					ECQEvent(Q_OCP_VGA_DSTATE, SCIMODE_NORMAL);
				}

				break;
			}
		}
	}
}

#else
/*
 * Setup GPU D-stae
 */
#ifndef SEPARATE_POWER_LIMIT
/**
 * @brief Sets the GPU DX state based on power and adapter status.
 *
 * This function updates the GPU DX state by checking the current DPLX mode and whether
 * the power adapter is connected. It uses the following logic:
 * - For DPLX modes 0, 1, and 2: Sets GPU DX state to 0xD1 regardless of adapter status.
 * - For DPLX mode 3: Sets GPU DX state to 0xD2 if adapter is in; otherwise, 0xD1.
 * - For DPLX mode 4: Sets GPU DX state to 0xD2 if adapter is in; otherwise, 0xD5.
 * - For DPLX mode 5: Sets GPU DX state to 0xD5 regardless of adapter status.
 *
 * After setting the state, if the EC GPU DX state differs from the BIOS GPU DX state
 * and the discrete GPU is enabled, it may either trigger an event to the BIOS for VGA
 * throttling or update the BIOS GPU DX state directly, depending on the comparison
 * between the new and old GPU DX states.
 */
void SetupGPUDxState(void)
{
	switch (u8DPLX)
	{
	case 0:
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			u8EC_GPU_DX_STATE = 0xD1;
		}
		else
		{
			u8EC_GPU_DX_STATE = 0xD1;
		}

		break;

	case 1:
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			u8EC_GPU_DX_STATE = 0xD1;
		}
		else
		{
			u8EC_GPU_DX_STATE = 0xD1;
		}

		break;

	case 2:
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			u8EC_GPU_DX_STATE = 0xD1;
		}
		else
		{
			u8EC_GPU_DX_STATE = 0xD1;
		}

		break;

	case 3:
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			u8EC_GPU_DX_STATE = 0xD2;
		}
		else
		{
			u8EC_GPU_DX_STATE = 0xD1;
		}

		break;

	case 4:
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			u8EC_GPU_DX_STATE = 0xD2;
		}
		else
		{
			u8EC_GPU_DX_STATE = 0xD5;
		}

		break;

	case 5:
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			u8EC_GPU_DX_STATE = 0xD5;
		}
		else
		{
			u8EC_GPU_DX_STATE = 0xD5;
		}

		break;

	default:
		break;
	}

	if ((u8BIOS_GPU_DX_STATE != u8EC_GPU_DX_STATE) && IS_MASK_SET(u8SYS_MISC1, dgpu_en))
	{
		if (u8EC_GPU_DX_STATE >= u8OGH_GPU_DX_STATE)
		{
			/* send event to BIOS throttling VGA STATE */
			ECQEvent(Q_OCP_VGA_DSTATE, SCIMODE_NORMAL);
		}
		else
		{
			u8BIOS_GPU_DX_STATE = u8EC_GPU_DX_STATE;
		}
	}
}
#endif // (SEPARATE_POWER_LIMIT)

/**
 * @brief Handles the GPU DX state synchronization between EC and BIOS.
 *
 * This function checks if the system is in S0 state and if the ACPI OS is present.
 * If the current OGH GPU DX state (`u8OGH_GPU_DX_STATE`) is different from the BIOS
 * OGH GPU DX state (`u8BIOS_OGH_GPU_DX_STATE`), it sets a GPU event flag and, depending
 * on the comparison between `u8OGH_GPU_DX_STATE` and `u8BIOS_GPU_DX_STATE`, either
 * sends an event to BIOS for VGA state throttling or updates the BIOS OGH GPU DX state.
 *
 * If the system is not in S0, both GPU DX state variables are reset to 0xD1.
 */
void OGH_GPUDxState(void)
{
	if (SystemIsS0)
	{
		if (IS_MASK_SET(u8SYS_MISC1, acpi_os))
		{
			if (u8BIOS_OGH_GPU_DX_STATE != u8OGH_GPU_DX_STATE)
			{
				SET_MASK(u8GPU_Event,hp_ogh_gpu_dx);

				if (u8OGH_GPU_DX_STATE >= u8BIOS_GPU_DX_STATE)
				{
					/* send event to BIOS throttling VGA STATE */
					ECQEvent(Q_OGH_VGA_DSTATE, SCIMODE_NORMAL);
				}
				else
				{
					/* assume OMCC had set done */
					u8BIOS_OGH_GPU_DX_STATE = u8OGH_GPU_DX_STATE;
				}
			}
		}
	}
	else
	{
		u8OGH_GPU_DX_STATE = 0xD1;
		u8BIOS_OGH_GPU_DX_STATE = 0xD1;
	}
}
#if 0
/**
 * @brief Sets the GPU DX state buffer to the maximum value found in GPU_Dx_Data_Buf[1..3].
 *
 * This function initializes the u8EC_GPU_DX_STATE variable with the value from GPU_Dx_Data_Buf[F_PECI_OCP_Index].
 * It then iterates through GPU_Dx_Data_Buf indices 1 to 3, updating u8EC_GPU_DX_STATE if a higher value is found.
 *
 * Set GPU PROCGOT control buffer duty
 * Compare PL1,PL2,PL4 which Dx State is Lighest!!
 *
 * @note Assumes that GPU_Dx_Data_Buf and F_PECI_OCP_Index are defined and accessible in the current scope.
 * @note The type BYTE should be defined as an unsigned 8-bit type.
 */
void gpu_set_dx_buffer(void)
{
	BYTE Index;
	u8EC_GPU_DX_STATE = GPU_Dx_Data_Buf[F_PECI_OCP_Index];

	for (Index=1; Index<4; Index++)
	{
		if (u8EC_GPU_DX_STATE < GPU_Dx_Data_Buf[Index])
		{
			u8EC_GPU_DX_STATE = GPU_Dx_Data_Buf[Index];
		}
	}
}

/**
 * @brief Handles the GPU DX state management and notifies BIOS if a state change is detected.
 *
 * This function checks if the discrete GPU (dGPU) is enabled by evaluating the appropriate mask.
 * If enabled, it optionally updates the barrel adapter DX state (if barrel runtime DX notify is supported).
 * It manages a delay timer (`u8GPU_Dx_Delay_Time`) to debounce or delay the notification process.
 * When the delay timer reaches zero and the BIOS GPU DX state differs from the EC GPU DX state,
 * it resets the delay timer and sends an event (`Q_OCP_VGA_DSTATE`) to the BIOS to notify it of the VGA state change.
 *
 * @note The delay timer is decremented on each call, and the notification is sent only after the timer expires.
 */
void gpu_get_dx_state(void)
{
	//if (IS_MASK_SET(u8SYS_MISC1,dgpu_en) && (u8GPU_ID != UMA))
	if (IS_MASK_SET(u8SYS_MISC1,dgpu_en))
	{
#if (SUPPORT_BARREL_RUNTIME_DxNotify)
		SetBarrelAdpDxState();
#endif

		if (u8GPU_Dx_Delay_Time > 0)
		{
			u8GPU_Dx_Delay_Time--;
		}

		if (u8GPU_Dx_Delay_Time == 0)
		{
			if (u8BIOS_GPU_DX_STATE != u8EC_GPU_DX_STATE)
			{
				/*delay 5*20 = 100ms */
				u8GPU_Dx_Delay_Time = 20;
				/* send event to BIOS throttling VGA STATE */
				ECQEvent(Q_OCP_VGA_DSTATE, SCIMODE_NORMAL);
			}
		}
	}
}
#endif // (0)
#endif // (PLATFORM_ID == AMD_PLATFORM)


#ifdef AMD_GPU_Power_Control
/**
 * @brief Controls the power state of the GPU based on system events and debounce logic.
 *
 * This function manages GPU power transitions by monitoring the GPU power step status,
 * debounce counters, and the GPU Prochot (processor hot) signal. It decrements an event
 * timer and, when conditions are met, signals the BIOS to power up or down the GPU using
 * queued events. Debounce logic ensures that transient signals do not cause rapid or
 * unintended power state changes.
 *
 * Operation:
 * - Decrements the GPU power event timer if it is non-zero.
 * - Checks if the AMD GPU is ready, a power step is requested, and the event timer is zero.
 * - Extracts the current and total GPU power levels from the BIOS power step variable.
 * - If the total power level is greater than or equal to the current level:
 *   - If the GPU Prochot signal is low, increments a debounce trigger counter.
 *     - If the counter reaches 20 (approx. 2 seconds), signals BIOS to power down the GPU,
 *       resets the timer and debounce counter.
 *   - If the GPU Prochot signal is high, increments a debounce release counter.
 *     - If the counter reaches 100 (approx. 10 seconds), signals BIOS to power up the GPU,
 *       resets the timer and debounce counter.
 *   - Resets the alternate debounce counter in each case.
 *
 * Note: This function relies on several global variables and external functions
 * (e.g., ECQEvent, Read_DGPU_ProcHot_Low) to perform its operations.
 */
void GPU_Power_Control()		// NEED TO CHECK???
{
	BYTE  GPU_Power_Level_Current, GPU_Power_Level_Total;

	if (u16GPU_Pwr_QEvent_Time != 0)
	{
		u16GPU_Pwr_QEvent_Time--;
	}

	if (u8SYS_MISC1,amd_gpu_ready && (u8GPU_BIOS_PWR_STEP != 0)
			&& (u16GPU_Pwr_QEvent_Time == 0))
	{
		GPU_Power_Level_Total = (u8GPU_BIOS_PWR_STEP & 0xF0) >> 4;
		GPU_Power_Level_Current = u8GPU_BIOS_PWR_STEP & 0x0F;

		if (GPU_Power_Level_Total >= GPU_Power_Level_Current)
		{
			if (Read_DGPU_ProcHot_Low())
			{
				/* Need Power Down GPU */
				if (++u8GPU_PwrDebounce_Trigger >= 20)
				{
					/* GPU Prochot Keep Low 2 sec */
					/* inform BIOS Power down GPU */
					ECQEvent(Q_GPU_POWER_DOWN, SCIMODE_NORMAL);
					u16GPU_Pwr_QEvent_Time = 600;
					u8GPU_PwrStep_BIOS_Last = u8GPU_BIOS_PWR_STEP;
					u8GPU_PwrDebounce_Trigger = 0;
				}

				u8GPU_PwrDebounce_Release = 0;
			}
			else
			{
				if (++u8GPU_PwrDebounce_Release >= 100) // keep high 10 sec
				{
					/* GPU Prochot release (keep high) 10 sec */
					/* inform BIOS Power up GPU */
					ECQEvent(Q_GPU_POWER_UP, SCIMODE_NORMAL);
					u16GPU_Pwr_QEvent_Time = 600;
					u8GPU_PwrStep_BIOS_Last = u8GPU_BIOS_PWR_STEP;
					u8GPU_PwrDebounce_Release = 0;
				}

				u8GPU_PwrDebounce_Trigger = 0;
			}
		}
	}
}
#endif /*AMD_GPU_POWER_CONTROL*/

/**
 * @brief Checks and controls the GPU PROCHOT (Processor Hot) signal based on GPU status and system flags.
 *
 * This function evaluates the cause of the GPU PROCHOT signal and the system's MODS running status.
 * - If the GPU PROCHOT cause is active (u8GPU_Prochot_Cause != 0) and the MODS_Running flag is clear,
 *   it enables the GPU PROCHOT signal by calling GPU_PROCHOT_ON().
 * - If the MODS_Running flag is set or the GPU PROCHOT cause is not active, it disables the GPU PROCHOT signal
 *   by calling GPU_PROCHOT_OFF().
 *
 * This function is only compiled for HP_GAMING_MODEL configurations.
 */
void GPU_Prochot_Check(void)
{
#if (HP_GAMING_MODEL)

	if (u8GPU_Prochot_Cause != 0)
	{
		if (IS_MASK_CLEAR(u8SYSTEM_FLAG3,MODS_Running))
		{
			GPU_PROCHOT_ON();
		}
		else
		{
			GPU_PROCHOT_OFF();
		}
	}
	else
	{
		GPU_PROCHOT_OFF();
	}

#endif
}

/**
 * @brief Clears GPU DPLX (Dynamic Power Limit Extension) related settings.
 *
 * This function resets various GPU power limit and status variables to their default values,
 * depending on the platform. For AMD platforms, it clears SPL, sPPT, and fPPT related variables
 * and status bits, and sets the APML update time to 300ms. For other platforms, it clears PL1, PL2,
 * and PL4 related variables.
 *
 * Platform-specific behavior:
 * - AMD_PLATFORM: Resets WMI NV SPL, sPPT, fPPT, and clears corresponding status bits.
 *                Sets APML update time to 300ms.
 * - Other platforms: Resets WMI NV PL1, PL2, and PL4 variables.
 */
void GpuClearDplxSetting(void)
{
#if (PLATFORM_ID == AMD_PLATFORM)
	u8WMI_NV_SPL = 0;
	u8WMI_NV_sPPT = 0;
	u8WMI_NV_fPPT = 0;
	CLEAR_MASK(u8NV_DB20_Status, NV_DB20_SPL);
	CLEAR_MASK(u8NV_DB20_Status, NV_DB20_sPPT);
	CLEAR_MASK(u8NV_DB20_Status, NV_DB20_fPPT);
	u8APML_Update_Time = 3;	// 100ms * 3 = 300ms
#else
	u8WMI_NV_PL1 = 0;
	u8WMI_NV_PL2 = 0;
	u8WMI_NV_PL4 = 0;
#endif
}

#ifdef NV_DDS_SUPPORT
/**
 * @brief Sets the panel DDS (Display Device Service) mode based on the current BoardID and configuration flags.
 *
 * This function checks the current BoardID and, if it matches one of the supported GPU IDs,
 * further evaluates specific hardware and configuration flags to determine whether to enable
 * or disable the panel DDS mode. If the BoardID does not match any of the supported IDs,
 * it sets the panel DDS mode to "None".
 *
 * The function logic:
 * - For supported GPU BoardIDs:
 *   - If the MPLT_MISC register has the MVboard_ID mask set:
 *     - If the u8DEVICE_FLAG register has the bios_dds_mode mask set, enable panel DDS.
 *     - Otherwise, disable panel DDS.
 * - For all other BoardIDs, set panel DDS to "None".
 *
 * @note The actual enabling/disabling of panel DDS is controlled by the functions
 *       PANEL_DDS_On(), PANEL_DDS_Off(), and PANEL_DDS_None().
 */
void SetPanelDDSMode(void)
{
	switch (BoardID)
	{
	case GPU_ID1_NV_GN22_X6_KRK:
	case GPU_ID2_NV_GN22_X4_KRK:
	case GPU_ID3_NV_GN22_X2_KRK:
	case GPU_ID6_NV_GN22_X6_STX:
	case GPU_ID7_NV_GN22_X4_STX:
	case GPU_ID8_NV_GN22_X2_STX:
		if (IS_MASK_SET(MPLT_MISC,MVboard_ID))
		{
			if (IS_MASK_SET(u8DEVICE_FLAG, bios_dds_mode))
			{
				PANEL_DDS_On();
			}
			else
			{
				PANEL_DDS_Off();
			}
		}

		break;

	default:
		PANEL_DDS_None();
		break;
	}
}

/**
 * @brief Handles the DDS (Display Device Service) state for specific GPU board IDs.
 *
 * This function checks if the current BoardID matches any of the supported GPU board IDs
 * (GPU_ID1_NV_GN21X6, GPU_ID2_NV_GN21X4, GPU_ID3_NV_GN21X2). If not, the function returns immediately.
 * For supported boards, it performs the following actions:
 *   - If the MVboard_ID mask is set in MPLT_MISC, it turns off the panel DDS (EC_PWM).
 *   - Depending on the acpi_os flag in u8SYS_MISC1, it sets or clears the bios_panel_reset flag
 *     and controls the panel reset IO accordingly.
 *   - Controls the BIOS MUX based on the bios_mux_control flag in u8DEVICE_FLAG.
 *
 * This function is typically used to manage panel and MUX control signals during system state changes.
 */
void Hook_F0_DDS_STA(void)
{
	if ((BoardID != GPU_ID1_NV_GN21X6) && (BoardID != GPU_ID2_NV_GN21X4)
			&& (BoardID != GPU_ID3_NV_GN21X2))
	{
		return;
	}

	if (IS_MASK_SET(MPLT_MISC,MVboard_ID))
		//if (GPU_TYPE == AMD_R22M_E65_75_MV)
	{
		PANEL_DDS_Off();	//EC_PWM

		if (IS_MASK_CLEAR(u8SYS_MISC1,acpi_os))
		{
			SET_MASK(u8DEVICE_FLAG, bios_panel_reset);
			IO_PANEL_RST_OFF();
		}
		else
		{
			if (IS_MASK_SET(u8DEVICE_FLAG, bios_panel_reset))
			{
				IO_PANEL_RST_OFF();
			}
			else
			{
				IO_PANEL_RST_ON();
			}
		}

		if (IS_MASK_SET(u8DEVICE_FLAG, bios_mux_control))
		{
			IO_MUX_CTRL_BIOS_ON();
		}
		else
		{
			IO_MUX_CTRL_BIOS_OFF();
		}
	}
}

/**
 * @brief Adjusts the DDS PWM value based on the Cybug_GPU_E7 flag.
 *
 * This function checks if the Cybug_GPU_E7 bit is set in the MPLT_MISC register.
 * If the flag is set, it updates the DDS_EC_PWM value by doubling the value of u8BIOS_DDS_PWM.
 *
 * @note The function assumes that MPLT_MISC, Cybug_GPU_E7, DDS_EC_PWM, and u8BIOS_DDS_PWM
 *       are defined and accessible in the current context.
 */
void Hook_B8_DDS_PWM(void)
{
	if (IS_MASK_SET(MPLT_MISC, Cybug_GPU_E7))
	{
		DDS_EC_PWM = (u8BIOS_DDS_PWM * 2) ;
	}
}
#endif

/**
 * @brief Checks and updates the GC6 status handshake between BIOS and EC.
 *
 * This function manages the GC6 power state transition handshake by monitoring
 * and updating the status flags in u8SYS_MISC3 and u8SMBus3_Flag1. It handles
 * BIOS requests to enter or leave GC6 state and sets or clears the GC6
 * acknowledgment (nv_gc6_ack) accordingly, depending on the readiness of the EC
 * and the polling status of the GPU.
 *
 * - If BIOS requests to enter GC6 and EC is ready, sets the GC6 ack flag.
 * - If BIOS requests to leave GC6 and EC is ready, clears the GC6 ack flag.
 * - If GPU polling is active, the transition is deferred.
 *
 * Flags involved:
 *   - nv_gc6_request: BIOS request for GC6 state.
 *   - nv_gc6_ack: EC acknowledgment of GC6 state.
 *   - F_Poll_GPU: Indicates GPU polling activity.
 */
void Check_GC6_Status(void)
{
	if (IS_MASK_SET(u8SYS_MISC3,nv_gc6_request))
	{
		/* BIOS request into GC6 status!! */
		if (IS_MASK_SET(u8SYS_MISC3,nv_gc6_ack))
		{
			/* EC ready into GC6 status!! */
			;
		}
		else
		{
			if (IS_MASK_SET(u8SMBus3_Flag1, F_Poll_GPU))
			{
				/* EC not ready into GC6 */
				;
			}
			else
			{
				/* EC ready into GC6 */
				SET_MASK(u8SYS_MISC3,nv_gc6_ack);
			}
		}
	}
	else
	{
		/* BIOS request leave GC6 status!! */
		if (IS_MASK_SET(u8SYS_MISC3,nv_gc6_ack))
		{
			/* EC in GC6 status!! */
			if (IS_MASK_SET(u8SMBus3_Flag1, F_Poll_GPU))
			{
				/* EC not ready leave GC6 */
			}
			else
			{
				/* EC ready leave GC6 */
				CLEAR_MASK(u8SYS_MISC3,nv_gc6_ack);
			}
		}
		else
		{
			/* EC ready leave GC6 status!! */
			;
		}
	}
}
/*-----------------------------------------------------------------------------
 * End */