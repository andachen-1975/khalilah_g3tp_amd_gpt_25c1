/*
 * TITLE: OEM_GPU.H - OEM_GPU.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_GPU_H
#define OEM_GPU_H

/*
 *VGA thermal sensor define
 */
#define VGASensorChannel        SMbusCh3
#define VGASensorAddr           0x9E    	/* VGA thermal sensor address */
#define VGASensorCmd            0x00    	/* Read VGA temperature */
/*
 *Fan control define
 */
#define InitVGATemp             58      /* Set default VGA temperature is 58 'C */
#define FailVGATemp             90      /* Set VGA temperature is 85 0C, if thermail sensor or PECI interface can't read temperature. */
#define T_GPU_READ_FAIL_LIMIT         60      /* Re-try 60 times */
/*
 * GPU setting
 */
#define T_GPU_THROTTLE_ON_LIMIT     98      /* GPU temperature to hot throttling */
#define T_GPU_THROTTLE_OFF_LIMIT    93      /* GPU temperature to hot release */
//#define VGAHotS4Temp                102     /* GPU temperature too hot hebernation */
#define VGAHotS4Temp                98     /* GPU temperature too hot hebernation */
//#define VGAShDnHotTemp              103     /* GPU temperature too hot shutdown */
#define VGAShDnHotTemp              100     /* GPU temperature too hot shutdown */
#define GPUGPSLimit                 60      /* GPU GPS target limit temp */
#define T_GPU_HOT_TO_S5_LIMIT       360     /* GPU too hot shutdown delaytime */
#define T_GPU_HOT_TO_S4_LIMIT       75      /* GPU too hot S4 delaytime */

/*
 * M9x internal thermal sensor (AMD)
 */
#define AMDVGASensorChannel		SMbusCh2 	/* CH4 -> CH2 */
#define GpuIthrmAddr            0x82
#define InitM93                 0x01
#define InitM93_D               0x02
#define ReadM93Tx               0x03
#define GPUTempOffset           0

extern void GPUTempManager(void);
#if 0
	extern void NVidiaTc75Manager(void);
#endif
extern void ReadGPUThermalSensor(void);
extern void ClearGPUReadFailCounter(void);
extern void SetGPUReadFailCounter(void);

#if (AMD_THERMAL_SUPPORT)
	extern void InitAMDGPU(void);
	extern void MonitorGPUPG(void);
#endif

extern void VGATemperatureAVGStep(void);
extern void ClearGPUDxBuffer(void);
extern void Hook_PollVGA(void);
extern void Error_PollVGA(void);

#if (PLATFORM_ID == AMD_PLATFORM)
	extern void GpuSetDeviceState(void);
#else
	extern void SetupGPUDxState(void);
	extern void OGH_GPUDxState(void);
	extern void gpu_set_dx_buffer(void);
	extern void gpu_get_dx_state(void);
#endif

#ifdef AMD_GPU_POWER_CONTROL
	extern void GPU_Power_Control(void);
#endif /* AMD_GPU_POWER_CONTROL */

extern void GPU_Prochot_Check(void);
extern void GpuDynamicBoostEvent(void);
extern void GpuDynamicBoostHandle(void);
extern void GpuClearDplxSetting(void);


extern void Check_GC6_Status(void);

#endif
