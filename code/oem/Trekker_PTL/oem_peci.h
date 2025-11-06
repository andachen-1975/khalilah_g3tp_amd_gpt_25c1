/*
 * TITLE: OEM_PECI.H - OEM_PECI.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */
#ifndef OEM_PECI_H
#define OEM_PECI_H

#define PECI_Softwave_AWFCS 0       // 1 : softwave calculate AW_FCS
// 0 : H.W. calculate AW_FCS
#define PECI_HostID         0x01    // Host ID = PECI_HostID << 1 (bit7 ~ bit0)

//-----------------------------------------------------------------------------
// Define CPU address
//-----------------------------------------------------------------------------
#define PECI_CPU_ADDR       0x30

//-----------------------------------------------------------------------------
// Define processor Tjmax
//-----------------------------------------------------------------------------
#define PECI_CPU_Tjmax      100
#define PECI_Read_TjmaxTO   10      // Re-try to read CPU Tjmax via PECI

//-----------------------------------------------------------------------------
// Define PECI command
//-----------------------------------------------------------------------------
#define PECI_CMD_GetDIB             0xF7
#define PECI_CMD_Pin                0x00
#define PECI_CMD_GetTemp            0x01
#define PECI_CMD_RdPkgConfig        0xA1
#define PECI_CMD_WrPkgConfig        0xA5
#define PECI_CMD_RdIAMSR            0xB1
#define PECI_CMD_WrIAMSR            0xB5
#define PECI_CMD_RdPCIConfig        0x61
#define PECI_CMD_WrPCIConfig        0x65
#define PECI_CMD_RdPCIConfigLocal   0xE1
#define PECI_CMD_WrPCIConfigLocal   0xE5

//-----------------------------------------------------------------------------
// Define completion code
//-----------------------------------------------------------------------------
#define PECI_CC_Valid           0x40
#define PECI_CC_TimeOut         0x80
#define PECI_CC_Ignored         0x90

//-----------------------------------------------------------------------------
// Define DYNAMIC_PL1_SUPPORT setting
//-----------------------------------------------------------------------------
#define DPL1_ADL_6W_Max             (10*8)  // Maximum of DPL1 (W)
#define DPL1_ADL_6W_Min             (5*8)   // Minimum of DPL1 (W)
#define DPL1_ADL_15W_Max            (25*8)  // Maximum of DPL1 (W)
#define DPL1_ADL_15W_Min            (5*8)   // Minimum of DPL1 (W)

#define DPL1_RPL_15W_Max            (25*8)  // Maximum of DPL1 (W)
#define DPL1_RPL_15W_Min            (5*8)   // Minimum of DPL1 (W)
#define DPL1_RPL_28W_Max            (35*8)  // Maximum of DPL1 (W)
#define DPL1_RPL_28W_Min            (5*8)   // Minimum of DPL1 (W)

#define DPL1_PTL_UMA_Max            (60*8)  // Maximum of DPL1 (W)
#define DPL1_PTL_UMA_Min            (45*8)   // Minimum of DPL1 (W)

#define ThermistorTriggerPoint_ADL_6W		60          // Thermistor trigger point (degree C)
#define ThermistorReleasePoint_ADL_6W       53          // Thermistor release point (degree C)
#define ThermistorTriggerPoint_ADL_15W      60          // Thermistor trigger point (degree C)
#define ThermistorReleasePoint_ADL_15W      53          // Thermistor release point (degree C)
#define ThermistorTriggerPoint_RPL_15W      70          // Thermistor trigger point (degree C)
#define ThermistorReleasePoint_RPL_15W      53          // Thermistor release point (degree C)
#define ThermistorTriggerPoint_RPL_28W      70          // Thermistor trigger point (degree C)
#define ThermistorReleasePoint_RPL_28W      53          // Thermistor release point (degree C)
#define ThermistorTriggerPoint_PTL_UMA      57          // Thermistor trigger point (degree C)
#define ThermistorReleasePoint_PTL_UMA      53          // Thermistor release point (degree C)

#ifdef SEPARATE_POWER_LIMIT

	#define DPL_StepSize                (250/125)          // Power step size (mW, with 125mW step resolution)

	#define DPL1_TChgSamplePeriod_Thm           5           // Unit: 1 second
#endif
//-----------------------------------------------------------------------------
// OCP Dynamic PL1 fucntion
//-----------------------------------------------------------------------------
#define DPLX_STEP_UP             0x01
#define DPLX_STEP_DOWN             0x02
#define DPLX_SET_RESET            0x03
#define DPLX_SET_ERROR            0x04
#define DPLX_SET_DONE            0x05
#define DPLX_SET_LOWEST             0x06
#define DPLX_SET_FIXED              0x07

//-------------------------------------------------------
//          clamshell mode
//-------------------------------------------------------
//Clamshell normal mode up/down limit
#define Thermistor_Temp_Normal_UpLimit      50      //  no action now
#define Thermistor_Temp_Normal_DnLimit      45      //
//Clamshell cooler mode up/down limit
#define Thermistor_Temp_Cooler_UpLimit      50      //
#define Thermistor_Temp_Cooler_DnLimit      45      //
//Clamshell Performance mode up/down limit
#define Thermistor_Temp_Perf_UpLimit        99      //  no action now
#define Thermistor_Temp_Perf_DnLimit        10      //
//Clamshell Quiet mode up/down limit
#define Thermistor_Temp_Quiet_UpLimit       99      //
#define Thermistor_Temp_Quiet_DnLimit       10      //

//Clamshell normal mode PL1 up/down limit
#define PL1_Normal_UpLimit_W        0xF0	// 0xF0 = 240 240/8=30W
#define PL1_Normal_DnLimit_W        0x78	// 0x78 = 120 120/8=15W
//Clamshell cooler mode PL1 up/down limit
#define PL1_Cooler_UpLimit_W        0xF0	// 0xF0 = 240 240/8=30W
#define PL1_Cooler_DnLimit_W        0x50	// 0x50 = 80 80/8=10W
//Clamshell Performance mode PL1 up/down limit
#define PL1_Perf_UpLimit_W          0x78	// 0x78 = 120 120/8=15W
#define PL1_Perf_DnLimit_W          0x50	// 0x50 = 80 80/8=10W
//Clamshell Quiet mode PL1 up/down limit
#define PL1_Quiet_UpLimit_W         0x78	// 0x78 = 120 120/8=15W
#define PL1_Quiet_DnLimit_W         0x50	// 0x50 = 80 80/8=10W
//-------------------------------------------------------
//          Tablet mode
//-------------------------------------------------------
//Tablet normal mode up/down limit
#define T_Thermistor_Temp_Normal_UpLimit      50      //
#define T_Thermistor_Temp_Normal_DnLimit      45      //
//Tablet cooler mode up/down limit
#define T_Thermistor_Temp_Cooler_UpLimit      50      //
#define T_Thermistor_Temp_Cooler_DnLimit      45      //
//Tablet Performance mode up/down limit
#define T_Thermistor_Temp_Perf_UpLimit        50      //
#define T_Thermistor_Temp_Perf_DnLimit        45      //
//Tablet Quiet mode up/down limit
#define T_Thermistor_Temp_Quiet_UpLimit       50      //
#define T_Thermistor_Temp_Quiet_DnLimit       45      //

//Tablet normal mode PL1 up/down limit
#define T_PL1_Normal_UpLimit_W        0xF0	// 0xF0 = 240 240/8=30W
#define T_PL1_Normal_DnLimit_W        0x50	// 0x50 = 80 80/8=10W
//Tablet cooler mode PL1 up/down limit
#define T_PL1_Cooler_UpLimit_W        0xF0	// 0xF0 = 240 240/8=30W
#define T_PL1_Cooler_DnLimit_W        0x50	// 0x50 = 80 80/8=10W
//Tablet Performance mode PL1 up/down limit
#define T_PL1_Perf_UpLimit_W          0xF0	// 0xF0 = 240 240/8=30W
#define T_PL1_Perf_DnLimit_W          0x50	// 0x50 = 80 80/8=10W
//Tablet Quiet mode PL1 up/down limit
#define T_PL1_Quiet_UpLimit_W         0xF0	// 0xF0 = 240 240/8=30W
#define T_PL1_Quiet_DnLimit_W         0x50	// 0x50 = 80 80/8=10W

#define NonACPI_RPL_28W_AC_PL1Setting	(20*8)
#define NonACPI_RPL_28W_AC_PL2Setting	(80*8)
#define NonACPI_RPL_28W_AC_PL4Setting	(127*8)
#define NonACPI_RPL_28W_DC_PL1Setting	(20*8)
#define NonACPI_RPL_28W_DC_PL2Setting	(30*8)
#define NonACPI_RPL_28W_DC_PL4Setting	(55*8)

#define NonACPI_RPL_15W_AC_PL1Setting	(15*8)
#define NonACPI_RPL_15W_AC_PL2Setting	(41*8)
#define NonACPI_RPL_15W_AC_PL4Setting	(87*8)
#define NonACPI_RPL_15W_DC_PL1Setting	(15*8)
#define NonACPI_RPL_15W_DC_PL2Setting	(30*8)
#define NonACPI_RPL_15W_DC_PL4Setting	(55*8)

#define NonACPI_ADL_15W_AC_PL1Setting	(15*8)
#define NonACPI_ADL_15W_AC_PL2Setting	(35*8)
#define NonACPI_ADL_15W_AC_PL4Setting	(58*8)
#define NonACPI_ADL_15W_DC_PL1Setting	(15*8)
#define NonACPI_ADL_15W_DC_PL2Setting	(30*8)
#define NonACPI_ADL_15W_DC_PL4Setting	(55*8)

#define NonACPI_ADL_6W_AC_PL1Setting	(6*8)
#define NonACPI_ADL_6W_AC_PL2Setting	(25*8)
#define NonACPI_ADL_6W_AC_PL4Setting	(58*8)
#define NonACPI_ADL_6W_DC_PL1Setting	(6*8)
#define NonACPI_ADL_6W_DC_PL2Setting	(25*8)
#define NonACPI_ADL_6W_DC_PL4Setting	(55*8)

#define DPL1_6W_Max                 (6*8)   // Maximum of DPL1 (W)
#define DPL1_6W_Min                 (4*8)   // Minimum of DPL1 (W)
#define DPL1_15W_Max                (19*8)  // Maximum of DPL1 (W)
#define DPL1_15W_Min                (5*8)   // Minimum of DPL1 (W)
#define DPL1_28W_Max                (45*8)  // Maximum of DPL1 (W)
#define DPL1_28W_Min                (15*8)  // Minimum of DPL1 (W)


#define ThermistorTriggerPoint       70                         // Thermistor trigger point (degree C)
#define ThermistorReleasePoint       53                         // Thermistor release point (degree C)
//#define DPL1_TChgSamplePeriod_Thm	 5							// Unit: 1 second
//#define DPL1_TChgSamplePeriod   	16
//#define DPL1_1StepValud             8       // 8/8 = 1 /w one step is 1 W

#ifdef PECI_SUPPORT

	extern void Init_PECI(void);
	extern void PECI_Enable(void);
	extern void PECI_Disable(void);
	extern void PECI_HostEnable(void);
	extern void PECI_HostDisable(void);
	extern UINT8 PECI_CheckHostBusy(void);
	extern UINT8 PECI_CheckHostFinish(void);
	extern void ResetPECIStatus(void);
	extern void PECI_HostControl(UINT8 control);
	extern UINT8 PECI_Ping(UINT8 addr, UINT8 ReadLen, UINT8 WriteLen);
	extern UINT8 PECI_GetDIB(UINT8 addr, UINT8 *ReadData, UINT8 ReadLen, UINT8 WriteLen);
	extern UINT8 PECI_GetTemp(UINT8 addr, UINT8 *ReadData, UINT8 Domain, UINT8 ReadLen, UINT8 WriteLen);
	extern UINT8 PECI_RdPkgConfig(UINT8 addr, UINT8 *ReadData, UINT8 Domain, UINT8 Retry, UINT8 Index, UINT8 LSB, UINT8 MSB, UINT8 ReadLen, UINT8 WriteLen);
	extern UINT8 PECI_WrPkgConfig(UINT8 addr, UINT8 *WriteData, UINT8 Domain, UINT8 Retry, UINT8 Index, UINT8 LSB, UINT8 MSB, UINT8 ReadLen, UINT8 WriteLen);
	extern UINT8 PECI_RdIAMSR(UINT8 addr, UINT8 *ReadData, UINT8 Domain, UINT8 Retry, UINT8 ProcessorID, UINT8 LSB, UINT8 MSB, UINT8 ReadLen, UINT8 WriteLen);
	extern void OCP_DPL1(UINT8 event);
	extern UINT8 PECI_ReadAccumulatedEnergyStatus(void);

#endif


typedef struct _PECI_CMD_TABLE_SET
{
	UINT8           Conditionflag;
	UINT8           *ConditionVar;
	FUNCT_PTR_V_V   Preparefunc;
	FUNCT_PTR_V_V   hookfunc;
	FUNCT_PTR_V_V   errorfunc;
} PECI_CMD_TABLE;


enum peci_protocol_type
{
	peci_protocol_none = 0,
	peci_protocol_get_temp,
	peci_protocol_write_pkg,
	peci_protocol_read_pkg,

};





// ----------------------------------------------------------------------------
// PECI3.0 power control parameter
// ----------------------------------------------------------------------------
#define PowerLimit4Max			u16PECI_Max_PL4
#define PowerLimit2Max          u16PECI_PL2Max
#define PowerLimit1TDP          u16PECI_PL1TDP
#define PowerLimit1Tau          u8PECI_PL1Time
//#define PowerLimit3_TDP         252     // PECI PL3 setting.(1/4 watt) 252 * 0.25 watt = 63 watt
//#define ACPowerWatts            65      // Set 65w adaptor
//#define PowerLimit2Max_Value    55      // Set power limit 2 max xx watts
#define AlgorithmDelayTime      100     // (500ms) timer base 5ms
//#define Limit1TDPInit           45

// ----------------------------------------------------------------------------
// PECI3.0 domain parameter definition
// ----------------------------------------------------------------------------
#define PECI_Domain_0           0x00
#define PECI_Domain_1           0x01

// ----------------------------------------------------------------------------
// The index definition of PECI3.0 read/write Pkg command
// ----------------------------------------------------------------------------
#define PECI_Index_PTR          2       // Package temperature read
#define PECI_Index_AESR         3      	// Read Accumulated Energy
#define PECI_Index_TTR          16      // Read the Maximum Allowed Processor Temperature
#define PECI_Index_DRCTR        22      // DRAM rank channel temperature read
#define PECI_Index_PPL1         26      // Pkg Power limit 1
#define PECI_Index_PPL2         27      // Pkg Power limit 2
#define PECI_Index_PPSU         28      // Power SKU unit
#define PECI_Index_PPSL         29      // Package power and time limit information
#define PECI_Index_PPSH         30      // Package power and time limit information
#define PECI_Index_PPL3         57		//0x39 	// Power limit 3
#define PECI_Index_PPL4         60      // Power limit 4

// ----------------------------------------------------------------------------
// The address definition of PECI3.0 read MSR
// ----------------------------------------------------------------------------
#define MC0_CTL                 0x400

// ----------------------------------------------------------------------------
// CPU Power control step via PECI
// ----------------------------------------------------------------------------
#define PECI_Step_Start         0x01
#define PECI_Step_ReadPSKUUnit  0x02    // Read power SKU unit
#define PECI_Step_ReadPL1       0x03    // Read power limit 1
#define PECI_Step_WritePL1      0x04    // Write power limit 1
#define PECI_Step_Algorithm     0x05
#define PECI_Step_ReadPL2       0x06    // Read power limit 2
#define PECI_Step_WritePL2      0x07    // Write power limit 2
#define PECI_Step_DefaultPL1    0x08
#define PECI_Step_ReadPL4       0x09    // Read power limit 4
#define PECI_Step_WritePL4      0x0A    // Write power limit 4
#define PECI_Step_ReadPL3       0x12    // Read power limit 3
#define PECI_Step_WritePL3      0x13    // Write power limit 3
#define PECI_Step_Stop          0x10    //
#define PECI_Step_StopRequest   0x11

// ----------------------------------------------------------------------------
// PECI Stress Tool
// ----------------------------------------------------------------------------
#define BufferLength            24      // buffer is 24 UINT8s

// ----------------------------------------------------------------------------
// PECI Function delay time
// ----------------------------------------------------------------------------
#define PECI_DelayTime          5000    // Time base is 1ms

#define PECI_functionDelayTime  100

#ifdef PECI_SUPPORT
	extern const UINT8 DPL1_45WCPU_AC_TABLE[];
	extern const UINT8 DPL2_45WCPU_AC_TABLE[];
	extern const UINT8 DPL4_45WCPU_AC_TABLE[];
	extern const UINT8 DPL1_45WCPU_DC_TABLE[];
	extern const UINT8 DPL2_45WCPU_DC_TABLE[];
	extern const UINT8 DPL4_45WCPU_DC_TABLE[];
	extern const UINT8 NV_DPL1_45WCPU_DC_TABLE[];
	extern const UINT8 NV_DPL2_45WCPU_DC_TABLE[];
	extern const UINT8 NV_DPL4_45WCPU_DC_TABLE[];

	extern void PECI_ClearTCVariables(void);
	extern UINT8 PECI_ReadPowerUnit(void);
	extern UINT8 PECI_WritePowerLimit1(UINT16 watts);
	extern UINT8 PECI_ReadPowerLimit1(void);
	extern void PECI_ACToDCModeTurboCtrl(void);
	extern void PECI_SETPL2Watts(UINT16 watts);
	extern UINT8 PECI_WritePowerLimit2(UINT16 watts);
	extern UINT8 PECI_ReadPowerLimit2(void);
	extern void PECI_ReadCPUTemp(void);
	extern void PECI_ReadCPUTJMAX(void);
	extern void PECI_ReadDRAMTemperature(void);
	extern void PECI_ReadPkgTemperature(void);
	extern void PECI_ReadMSRExample(void);
	extern void PECI_CheckCurrentPlatformPower(void);
	extern void PECI_ACTurboControlAlgorithm(void);
	//extern void ChecknSetAdaptorWatts(void);
	extern void PECI_PowerCtrlCenter(void);
	extern void SetPECIPowerCtrlStep(UINT8 step);
	extern void TDP_DefaultSetting(void);
	//extern void PL1_PL2_Setting(void);

	extern void ProcessPSTCmd(void);
	extern void PECI_PSTIssueCmd(void);
	extern void PECI_PSTEndCmd(void);
	extern void PECI_PSTWriteBuffer(void);
	extern void PECI_PSTReadBuffer(void);
	extern void PECI_SendBufferData(void);
	extern void PECI_PSTReadErrorCount(void);
	extern void PECI_PSTReadStatus(void);
	extern void PECI_ClearPSTVariables(void);
	extern void PECI_SetFunctionDelay(UINT16 time);

	extern void ResetPECIModule();
	#if (DYNAMIC_PL1_SUPPORT)
		extern void PeciDynamicPL1Function(void);
	#endif

	extern UINT8 PECI_WritePowerLimit4(UINT16 watts);
	extern UINT8 PECI_ReadPowerLimit4(void);
	//	extern UINT8 PECI_WritePowerLimit3(UINT16 watts);
	extern  void PECI_SETPL4Watts(UINT16 watts);
	//extern void VGA_DPL1_Setting(void);

	extern void SetPL1PL2PL4_Buffer(void);
	extern void ComparePL1PL2PL4SetLowest(void);
	extern void SetCPUPLxSetting(void);
	extern void GPUTemp_DPL1_Setting(void);

	extern void service_peci(void);
	extern void peci_center(void);
	extern void peci_center_init(void);
	#ifdef PECI_OVER_ESPI_SUPPORT
		#ifdef PECI_OVER_ESPI_INTERRUPT_MODE
			extern void peci_service_clear(void);
		#endif
	#endif

#endif
#endif


