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

/*
 * Monitor GPU temperature from thermal sensor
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

/*
 * Polling GPU thermal sensor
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

/*
 * Clear GPU thermal IC read fail
 */
void ClearGPUReadFailCounter(void)
{
	u8GPU_Temp_FailCount = 0x00;
}

/*
 * GPU thermal IC read fail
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

/*
 *  bit[2] : Power on flag
 *  bit[1] : GPU Power OK
 *  bit[0] : GPU Power Enable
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
/*
 * Average GPU Temperature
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
/*
 * Clear GPU D-state Buffer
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
/*
 * Setting Nvidia Dynamic Boost DC state when AC/DC plug-in/out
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

/*
 * Setting Nvidia Dynamic Boost DC state in battery discharging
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

/*
 * Read VGA Fail
 */
void Error_PollVGA(void)
{
	SetGPUReadFailCounter();
}

#if (PLATFORM_ID == AMD_PLATFORM)
void GpuSetDeviceState(void)
{
	if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE,thermal_factory_mode)
			&& IS_MASK_SET(u8SYS_MISC1,acpi_os)
			&& IS_MASK_CLEAR(u8SYSTEM_FLAG1,uma_only_mode)
			&& IS_MASK_SET(u8SYS_MISC1,dgpu_en))
	{
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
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
					break;

				case 4 :
				case 5 :
				case 6 :
					u8EC_GPU_DX_STATE = 0xD2;
					break;

				default:
					break;
				}
			}

			if ((u8BIOS_GPU_DX_STATE != u8EC_GPU_DX_STATE)
					&& IS_MASK_SET(u8SYS_MISC1,dgpu_en))
			{
				/* send event to BIOS throttling VGA STATE */
				ECQEvent(Q_OCP_VGA_DSTATE, SCIMODE_NORMAL);
			}
		}

#ifndef NV_TSP_SUPPORT
		else
		{
			/* system in DC mode */
			if (IS_MASK_CLEAR(u8NV_DB20_Status,NV_DBDC_Disable))
			{
				/* NV DBDC is enable */
				u8EC_GPU_DX_STATE = 0xD1;
			}
			else
			{
				/* GPU Dx Control by EC */
				switch (u8DPLX)
				{
				case 0 :
					u8EC_GPU_DX_STATE = 0xD1;
					break;

				default:

					/* Disable DB 2.0 */
					if (IS_MASK_CLEAR(u8NV_DB20_Status,NV_DBDC_Disable))
					{
						SET_MASK(u8NV_DB20_Status,NV_DBDC_Disable);
						ECQEvent(Q_DBDC_Disable, SCIMODE_NORMAL);
					}

					break;
				}
			}

			if ((u8BIOS_GPU_DX_STATE != u8EC_GPU_DX_STATE)
					&& IS_MASK_SET(u8SYS_MISC1,dgpu_en))
			{
				/* send event to BIOS throttling VGA STATE */
				ECQEvent(Q_OCP_VGA_DSTATE, SCIMODE_NORMAL);
			}
		}

#endif
	}
}

#else
/*
 * Setup GPU D-stae
 */
#ifndef SEPARATE_POWER_LIMIT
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
/*
 * Set GPU PROCGOT control buffer duty
 * Compare PL1,PL2,PL4 which Dx State is Lighest!!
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

/*
 * Get GPU Dx state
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
/*
TimeBase: 100ms
GPU Power control
lower number means higher performance

High performance <- 0 1 2 3 4 5 6 -> Lower performance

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

/*
 * Hook at Hook_Timer100msEventB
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

/* Nvidia Dynamic Boost in battery method -
 * When Nvidia DB disable or power source change , the function will clear
 * SPL/sPPT/fPPT of Nvidia DB setting.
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
/*
 * Setup Panel DDS (Display Device Service) mode - enable pnael brightness control pin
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