/*
 * TITLE: OEM_FAN.H - OEM_FAN.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */
#ifndef OEM_FAN_H
#define OEM_FAN_H

/*
 * Thermal sensor address and channel
 */
#define ThermalSMBusChannel 	SMbusCh2
#define CPUThermalAddr      	0x98	/* thermal address */
#define ThermalAlertAddr    	0x18    /* Clear INT address */
#define IRThermalAddr       	0x80    /* IR thermal address */

/*
 * Polling thermal sensor data
 */
#define CPULocalCmd         	0x00    /* Read Local temprature */
#define CPURemoteCmd        	0x01    /* Read remote1 temprature */
#define ThermalStatus       	0x02
#define Configuration       	0x09
#define ConversionRate      	0x0A
#define LocalAlert          	0x0B
#define LocalAlertLow       	0x0C
#define RemoteAlert         	0x0D
#define RemoteAlertLow      	0x0E

#define RemoteOVT           	0x19
#define Remote2OVT          	0x1A
#define Remote2Alert        	0x15
#define Remote2AlertLow     	0x16

#define LocalOVT            	0x20
#define ThermHysteresis     	0x21
#define Remote2Temp         	0x23
#define BetaCompReg         	0x25
#define BetaCompReg2        	0x26
#define DiodeFactor         	0x27
#define DiodeFactor2        	0x28

#define ConfigurationNS     	0xBF
#define ProductID           	0xFD
#define ManifactorID        	0xFE

#define Ti_Local_Temp       	0x01
#define Ti_Config           	0x02
#define Ti_Object_Temp      	0x03
#define Ti_Reg_S0           	0x0a
#define Ti_Reg_A1           	0x0b
#define Ti_Reg_A2           	0x0c
#define Ti_Reg_B0           	0x0d
#define Ti_Reg_B1           	0x0e
#define Ti_Reg_B2           	0x0f
#define Ti_Reg_C2           	0x10
#define Ti_Reg_TC0          	0x11
#define Ti_Reg_TC1          	0x12

#define TiDeviceID           	0x1f
#define TiManifactorID       	0x1e

#define TemperatureHP       	75      /* Temperature to high point 75'C */
#define TemperatureTP       	85      /* Temperature to trip point 85'C */

#define WaitThermalInitOK_TO 	100    /* timer base 1ms => waitting thermal init ok flag */

/*
 * Thermal IC sensor define
 */
#define G781_1_Addr 			0x9A
#define G753_Addr   			0x90
#define Read_Local  			0x00
#define IR_Calipile_Addr 		0x0C
/*
 * Fan control define
 */
#define PWM_Fan1Value        	Fan1_PWM
#define PWM_Fan2Value       	Fan2_PWM
#define PWM_FanInitValue    	(CTR2-150)    /* 25% */
#define PWM_FanInitValue_QS 	(CTR2-100)    /* 50% for fan quick start use */

#define PWM_MaxOutValue     	CTR2
#define PWM_MinOutValue     	40            /* 20% */

#define FullOnCounter       	20      	  /* time base 100ms */
#define RPMACC              	0       	  /* + 0 rpm ACC */
#define RPM1Max             	10000         /* rpm max value for softwave filter */

/*
 * Set default CPU temperature is 35 'C
 */
#define INIT_CPU_TEMP       	35

/*
 * Set CPU temperature is 85 0C,
 * if thermail sensor or PECI interface can't read temperature.
 */
#define FAIL_CPU_TEMP         	85

#define MAX_CPU_FAIL_TIMES     	60	/* Re-try 60 times */

#define ThermalPolicyOffset 	4

/*
 * Compute R.P.M from TACH value
 */

/*
 *  Fan Speed(R.P.M) = 60 /((1/Fs) * Tach * P )
 *  Fs = FreqEC(9.2MHz) / 128
 *  P denotes the numbers of square pulses per revolution.
 *  (60 * 9.2M/128)  = 4312500
 */

#define TACH1P              	2  /* the numbers of square pulses per revolution. */
#define TACH2P              	2  /* the numbers of square pulses per revolution. */

/*
 * Monitor temperature
 */

/*
 * CPU setting
 */
#define CpuTooHotTimer_LID  	300     /* debounce 300sec (time base is 1sec) */
#define CPUTooHotTimer_HOT  	10      /* debounce 10sec (time base is 1sec) */
#define CpuTooHotOffset     	10      /* Tjmax + CpuTooHotOffset = shutdown point (10'c) */
#define SysTooHot           	104     /* Local temperature too hot ( because doesn't enable) */
#define SysTooHotTimer     		40      /* debounce 40sec (time base is 1sec) */
#define SkipCPUTempCnt      	5

/*
 * CPU Tjmax setting
 */
#define CPU_Tjmax_ID_85W    	0x01    /* u8Sys_Ctrl5 [2:1] */
#define CPU_Tjmax_ID_90W    	0x03    /* u8Sys_Ctrl5 [2:1] */
#define CPU_Tjmax_ID_100W   	0x00    /* u8Sys_Ctrl5 [2:1] */
#define CPU_Tjmax_ID_105W   	0x02    /* u8Sys_Ctrl5 [2:1] */

#define CPU_Tjmax_85W       	85
#define CPU_Tjmax_90W       	90
#define CPU_Tjmax_100W      	100
#define CPU_Tjmax_105W      	105

#define Read_CPU_Error_Tjmax_85W    78  // If EC read cpu temperature error greater than (MAX_CPU_FAIL_TIMES).
#define Read_CPU_Error_Tjmax_90W    80
#define Read_CPU_Error_Tjmax_100W   90
#define Read_CPU_Error_Tjmax_105W   90


/*
 * TPC/TPT
 */
#define HotLevel1Time       	1200        /* 1200*0.5= 600 seconds */
#define HotLevel2Time       	2400        /* 2400*0.5= 1200 seconds */

#define TPT_A1              	115 		/* 90W/65W TPT active point */
#define TPT_R               	110 		/* 90W/65W TPT release point */

#define TPT_120W_A1         	120 	 	/* 120W TPT active point */
#define TPT_120W_R          	115 	  	/* 120W TPT release point */

#define TPC_AC_120W         	56          /* 120W platform AC mode system I 3.60A */
#define TPC_AC_90W          	37          /*  90W platform AC mode system I 2.34A */
#define TPC_AC_65W          	32          /*  65W platform AC mode system I 2.00A */
#define TPC_AC_45W          	32          /*  45W platform AC mode system I 2.00A */

#define TPC_DC_120W         	63          /* 120W platform DC mode system I 4.10A */
#define TPC_DC_90W          	63          /*  90W platform DC mode system I 4.10A */
#define TPC_DC_65W          	57          /*  65W platform DC mode system I 3.70A */
#define TPC_DC_45W          	57          /*  45W platform DC mode system I 3.70A */


#define Default_Set         	1
#define Normal_Set          	0

/*
 * Function prototype
 */

extern void MonitorLocalTemprature(void);
extern void MonitorCPUTemprature(void);
extern void Fan1FullOn(void);
extern void Fan2FullOn(void);
extern void Fan1FullOff(void);
extern void Fan2FullOff(void);
extern void FanInitOn(void);
extern void FanInitOff(void);
extern void GetFan1Speed(void);
extern void GetFan2Speed(void);
extern void FanManager(void);
extern void InitThermalTable1(void);
extern void InitThermalTable2(void);
extern void Fan1ThermalManager(void);
extern void Fan2ThermalManager(void);
extern void TemperaturChangeQevent(void);
extern void CPUTemperatureAverage(UINT8 u8cpu_temp);
extern void CheckCPUTjmaxID(void);
extern void SetDebugModeCPUTemperature(void);
extern void ResetDebugTemperatureVariable(void);
extern void Check_GC6_Status(void);
extern void ReadThermalIC(void);
extern void IRSensorWorkaround(void);

#if (HP_FAN_RUN_TIME_CHECK)
	extern void CheckFanError(void);
	extern void FanQuickStart(void);

	#if (SUPPORT_FAN_ERROR_LOG)
		extern void ResetFanErrorLog(void);
	#endif
#endif


#if (IR_SENSOR_SUPPORT)
	extern void IRTemperatureAVGStep(UINT8 TTemp);
#endif

#ifdef INTEL_DPTF_SUPPORT
	extern void CheckDPTFdriver(void);
	extern void DoDptfIntEvent(void);
#endif


#if (IR_SENSOR_SUPPORT && (IR_SENSOR_TYPE == OST_IR_SENSOR))
	extern BYTE Oem_OtiIRInit(void);
	extern void Oem_ReadOtiIRTemperature(void);
	extern void Oem_SetOtiIRSleep(void);
	extern void Oem_SetOtiIRWakeUp(void);
#endif

#if (FAN_NOISE_SIGNAL_SUPPORT)
	extern void FanNoiseSignal_Init(void);
	extern void FanNoiseSignal_Handler(void);
#endif

/*
 * Structure define
 */
typedef struct thermalstruct
{
	UINT8    CFan_On;
	UINT8    CFan_Off;
	UINT8    CFan_NTC_On;
	UINT8    CFan_NTC_Off;
	UINT8    CFan1_Tar_RPM;
	UINT8    CFan2_Tar_RPM;
} thermal;

typedef struct thermalVars
{
	UINT8   *Fan_On;
	UINT8   *Fan_Off;
	UINT8   *Fan_NTC_On;
	UINT8   *Fan_NTC_Off;
	UINT8   *Fan1_Tar_RPM;
	UINT8   *Fan2_Tar_RPM;
} sthermalVars;

extern void ResetReadCPUErrorCUNT(void);
extern void AddReadCPUErrorCUNT(void);

#endif

/* End of OEM_FAN.H */


