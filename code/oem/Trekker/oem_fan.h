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

#define TemperatureHP       	75      /* Temperature to high point 75'C */
#define TemperatureTP       	85      /* Temperature to trip point 85'C */

#if (PROJECT_PLATFORM==ENVY_ARL_DIS)
	#define Fan_FlashBIOS_RPM1_DIS		30
	#define Fan_FlashBIOS_RPM2_DIS		26
#elif ((PROJECT_PLATFORM == ENVY_ARL_UMA) || (PROJECT_PLATFORM == ENVY_RPL))
	#define Fan_FlashBIOS_RPM1_UMA		30
	#define Fan_FlashBIOS_RPM2_UMA		26
#elif (PROJECT_PLATFORM == ENVY_ARL_UMA_14)
	#define Fan_FlashBIOS_RPM1_UMA		41
	#define Fan_FlashBIOS_RPM2_UMA		33
	#define Fan_FlashBIOS_RPM1_UMA_U	39
	#define Fan_FlashBIOS_RPM2_UMA_U	0
#else // (PROJECT_PLATFORM == ENVY_RPL_14))
	#define Fan_FlashBIOS_RPM1_UMA		41
	#define Fan_FlashBIOS_RPM2_UMA		33
#endif

/*
 * Fan control define
 */
#define PWM_Fan1Value        	Fan1_PWM
#define PWM_Fan2Value       	Fan2_PWM
#define PWM_FanInitValue    	(CTR2>>2)		//(CTR2-150)    /* 25% */
#define PWM_FanInitValue_QS 	(CTR2>>1)		//(CTR2-100)    /* 50% for fan quick start use */

#define PWM_MaxOutValue     	CTR2
#define PWM_MinOutValue     	40            /* 20% */

#define FullOnCounter       	20      	  /* time base 100ms */

#if (FAN_NOISE_SIGNAL_SUPPORT)
	#define RPMACC              	40       	  /* + 0 rpm ACC */
#else
	#define RPMACC              	0       	  /* + 0 rpm ACC */
#endif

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
 * CPU Tjmax setting
 */
#define CPU_Tjmax_ID_85W    	0x01    /* u8SYS_MISC5 [2:1] */
#define CPU_Tjmax_ID_90W    	0x03    /* u8SYS_MISC5 [2:1] */
#define CPU_Tjmax_ID_100W   	0x00    /* u8SYS_MISC5 [2:1] */
#define CPU_Tjmax_ID_105W   	0x02    /* u8SYS_MISC5 [2:1] */

#define CPU_Tjmax_85W       	85
#define CPU_Tjmax_90W       	90
#define CPU_Tjmax_100W      	100
#define CPU_Tjmax_105W      	105

#define Read_CPU_Error_Tjmax_85W    78  // If EC read cpu temperature error greater than (MAX_CPU_FAIL_TIMES).
#define Read_CPU_Error_Tjmax_90W    80
#define Read_CPU_Error_Tjmax_100W   90
#define Read_CPU_Error_Tjmax_105W   90

#if (PROJECT_PLATFORM == OMEN_G3TR)
	#define FAN1_ALWAYS_ON_SPEED		16
	#define FAN2_ALWAYS_ON_SPEED		14
#endif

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

#if (INTEL_DPTF_SUPPORT)
	extern void CheckDPTFdriver(void);
	extern void DoDptfIntEvent(void);
	extern void ECNotifyDTT(void);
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
	UINT8	CFan_On;
	UINT8	CFan_Off;
	UINT8	CFan_IR_On;
	UINT8	CFan_IR_Off;
	UINT8	CFan_NTC_On;
	UINT8	CFan_NTC_Off;
	UINT8	CFan1_Tar_RPM;
	UINT8	CFan2_Tar_RPM;
} thermal;

typedef struct thermalVars
{
	UINT8   *Fan_On;
	UINT8   *Fan_Off;
	UINT8   *Fan_Snsr_On;
	UINT8   *Fan_Snsr_Off;
	UINT8   *Fan1_Tar_RPM;
	UINT8   *Fan2_Tar_RPM;
} sthermalVars;

#endif

/* End of OEM_FAN.H */


