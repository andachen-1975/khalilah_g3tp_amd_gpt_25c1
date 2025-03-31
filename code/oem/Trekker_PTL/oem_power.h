/*
 * TITLE: OEM_POWER.H - OEM_POWER.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */
#ifndef OEM_POWER_H
#define OEM_POWER_H

/*
 * System status define
 */
#define SYSTEM_S0               0x10
#define SYSTEM_S3               0x33
#define SYSTEM_S4               0x44
#define SYSTEM_S5               0x55
#define SYSTEM_DS5              0x77	/* Deep Sleep S5 */
#define SYSTEM_pG3              0x88	/* Pseudo-G3 */

#define SYSTEM_S5_S0            0x50
#define SYSTEM_S4_S0            0x40
#define SYSTEM_S3_S0            0x30
#define SYSTEM_S0_S3            0x03
#define SYSTEM_S0_S4            0x04
#define SYSTEM_S0_S5            0x05
#define SYSTEM_S3_DS3           0x36
#define SYSTEM_DS3_S3           0x63
#define SYSTEM_S5_DS5           0x57
#define SYSTEM_DS5_S5           0x75
#define SYSTEM_S5_pG3			0x58
#define SYSTEM_pG3_S5			0x85

#define SYSTEM_EC_WDTRST        0xFF

#define TurnOffRVCC                 1
#define KeepingRVCC                 0

/*
 * Shutdown cause, Shutdown ID, SDID
*/
/* 0x00 - 0x0F */
#define SC_NULL					0x00	/* Null shutdown code */
#define SC_4SEC                 0x01    /* System shutdown by power button 4 sec overwrite */
#define SC_S3S4SLPOff           0x02    /* System shutdown by S3/S4/S5 fail Off */
#define SC_HWPS0Off             0x04    /* System shutdown by HWPG Fail in S0 */
#define SC_HWPGSx_S0Off         0x05    /* System shutdown by HWPG Fail in Sx_S0 power sequence */
#define SC_WDTReset             0x06    /* System shutdown by WDT which set by BIOS */
#define SC_PowerOnWatchDog      0x07    /* System shutdown by Power seauence on time-out WDT */
#define SC_SystemHot            0x08    /* System shutdown by system too hot to shutdown [local_temp over 104, and kept 40sec.] */
#define SC_SelectorRSTCmd       0x09    /* System shutdown by selector reset command */
#define SC_WaitHostTODOS        0x0A    /* System shutdown by EC wait host s0 s5 time out in DOS mode */
#define SC_WaitHostTOACPI       0x0B    /* System shutdown by EC wait host s0 s5 time out in ACPI mode */
#define SC_IMVP_Sx_S0Off        0x0C    /* System shutdown by Reading IMVP_PWRGD Fail in Sx_S0 power sequence */
#define SC_IMVP_S0Off           0x0D    /* System shutdown by Reading IMVP_PWRGD Fail in S0 */
#define SC_ThromistorShutdown   0x0E    /* System shutdown by Monitor SC_Thromistor over temp(75C) */

/* 0x10 - 0x1F */
#define SC_LCDClose             0x11    /* System shutdown by LCD close befor EC POWER OK */
#define SC_S0SLPOff             0x15    /* System shutdown by S3/S4/S5 Off */
//#define SC_PLTRST_FAIL        0x16    /* System shutdown by platform reset workaround */
//#define SC_RST_RTC            0x17    /* System shutdown by workaround to reset RTC */
#define SC_Napa_Black_Screen_RST    0x18    // for NAPA black screen workaround, let EC shutdown system then power on. */
#define SC_CS_BatFail           0x19    /* System shutdown by CS mode battery fail */
#define SC_WA_ShutDown          0x1A

/* 0x20 - 0x2F */
#define SC_MBoxCtrl_21          0x21    /* System shutdown by Mailbox command 0x20 with index 1 */
#define SC_MBoxCtrl_22          0x22    /* System shutdown by Mailbox command 0x20 with index 2 */

/* 0x30 - 0x3F */
#define SC_SystemS3             0x33    /* System into S3 */
#define SC_SystemDS3            0x34    /* System into Deep S3 */
#define SC_SystemDS3Star        0x35    /* System into Deep S3* */

/* 0x40 - 0x4F */
#define SC_SystemS4             0x44    /* System into S4 */
#define S4_CPU_HOT_TO_S4		0x45	/* CPU hot to S4 */
#define S4_GPU_HOT_TO_S4		0x46
#define S4_BOARD_HOT_TO_S4		0x47	/* TM hot to S4 lid open*/
#define S4_IEC_62368_HOT_TO_S4	0x48
#define S4_BOARD_HOT_TO_S4_LID	0x49	/* TM hot to S4 lid close*/
#define S4_BOARD_HOT_TO_S4_FA	0x4A	/* TM hot+20 to S4 in FA*/

/* 0x50 - 0x5F */
#define SC_SystemS5             0x55    /* System into S5 */
#define SC_SystemDS5            0x54    /* System into Deep S5 */
#define SC_SystemDS5Star        0x53    /* System into Deep S5* */

/* 0x60 - 0x6F */
#define SC_3_3VPRIMESXOff       0x60
#define SC_ALLSYSPWRGDSXOff     0x61

/* 0x80 - 0x8F */
#define SC_CPUHOT               0x81    /* System shutdown by CPU too hot, [Monitor CPU_temp or CPU_temp2(if dual code flag set) ] */
#define SC_VGAHOT               0x84    /* System shutdown by GPU too hot */
#define SC_ThermistorHOT        0x85    /* System shutdown by Thermistor too hot */

/* 0x90 - 0x9F */
#define SC_RT_VCore_WA          0x9E    /* System shutdown by Richtek_3700 WA */

#define SC_CYP_PD_WA            0x9F    /* System shutdown by CYPD WA */

/* 0xA0 - 0xAF */
#define SC_ACPICmd85            0xA5    /* System shutdown by 66 port command 0x85 */
#define SC_ACPICmd8A            0xAA    /* System shutdown by 66 port command 0x8A */
#define SC_ACPICmd8B            0xAB    /* System shutdown by 66 port command 0x8B */
#define SC_ACPICmd8C            0xAC    /* System shutdown by 66 port command 0x8C */
#define SC_ACPICmd8D            0xAD    /* System shutdown by 66 port command 0x8D */
#define SC_SUSB_0xAE            0xAE    /* for Y0A/Y0B workaround shutdown ID. */
#define SC_MCPP_0xAF            0xAF    /* for MCPP workaround shutdown ID. */

/* 0xB0 - 0xBF */
#define SC_BatLow               0xB1
#define SC_BatteryOTP           0xB3    /* System shutdown by battery OTP */
#define SC_ACPICmdB4        	0xB4    /* System shutdown by 66 port command 0xB4 */

/* 0xE0 - 0xEF */
#define SC_EC_0x0000            0xEC    /* EC code reset */

/* 0xF0 - 0xFF */
#define SC_ExtWatchDog_by_PWR_BTN   0xFA    /* external watch-dog by power button */
#define SC_ExtWatchDog          0xFB    /* external watch-dog */
#define SC_ECColdBoot           0xFC    /* EC VSTBY or WRST reset ( 1st time boot up, battery storage or over discharge, etc ) */
#define SC_IntWatchDog          0xFE    /* internal watch-dog */
#define SC_ECPWRSWTimeOut       0xFD    /* EC Pwr btn reset time out (Reset From PWRSW8S) */

/*
 * System status define
 */
#define SystemIsDS5             u8System_Pwr_State==SYSTEM_DS5
#define SystemNotDS5            u8System_Pwr_State!=SYSTEM_DS5

#define SystemIsS0          	u8System_Pwr_State==SYSTEM_S0
#define SystemIsS3          	u8System_Pwr_State==SYSTEM_S3
#define SystemIsS4          	u8System_Pwr_State==SYSTEM_S4
#define SystemIsS5          	u8System_Pwr_State==SYSTEM_S5
#define SystemIsS5S0        	u8System_Pwr_State==SYSTEM_S5_S0

#define SystemNotS0         	u8System_Pwr_State!=SYSTEM_S0
#define SystemNotS3         	u8System_Pwr_State!=SYSTEM_S3
#define SystemNotS4         	u8System_Pwr_State!=SYSTEM_S4
#define SystemNotS5         	u8System_Pwr_State!=SYSTEM_S5

//-----------------------------------------------------------------------------
// USB Charge Mode define
//-----------------------------------------------------------------------------
#define USBMode_CDP             0x00   		//S0
#define USBMode_DCPWAKE         0x01     	//S3
#define USBMode_DCPAUTO         0x02   		//S4/S5
#define USBMode_OFF             0x05
#define USBMode_SDP2			0x06
#define USBMode_OFF_RSOC        15			// uint: %, default as 15%
//-----------------------------------------------------------------------------
// S0 to S5 control setting
//-----------------------------------------------------------------------------
#define WaitPCHRespTimeOutDos       1000    // Time base : 1ms (1 sec)
#define WaitPCHRespTimeOutACPI      1000    // Time base : 1ms (1 sec)
#define WaitPCHRespReTry            5       // Re-Try x times
#define DelayToTurnOffS5On          8000    // Time base : 1ms


//-----------------------------------------------------------------------------
// Power On Sequence Time-Out Condition
//-----------------------------------------------------------------------------
#define T_HWPG                      500     // 500ms (timebase: 1ms)
#define T_IMVP_PWRGD                500     // 500ms (timebase: 1ms)
#define T_MS_WAKE					30
#define T_MS_WAKE_AMD				20

#if (HP_LID_BAT_STORAGE_MODE)
	//-----------------------------------------------------------------------------
	// Auto Storage Mode for 6U SKU
	//-----------------------------------------------------------------------------
	#define AutoStorageMode_Cnt		180  	//Time base 1 sec


#endif
/*------------------------------------------------------------------------------
 * Structure prototype
 *----------------------------------------------------------------------------*/
typedef struct PowerSEQ
{
	FUNCT_PTR_B_V   func;   // Do step function
	WORD    delay;          // delay time (ms)
	UINT8    checkstatus;    // step function is check pin status (EX: slp_s3 HWPG ...)
} sPowerSEQ;

typedef struct InitSleepWakeReg
{
	uchar_8 *reg;
	UINT8   entrysleep;
	UINT8   exitsleep;
} sInitSleepWakeReg;

//-----------------------------------------------------------------------------
// Function prototype
//-----------------------------------------------------------------------------
extern void CheckPowerState(void);
extern void Oem_PwrSequence(const sPowerSEQ* pwr_seq, UINT8 pwr_seq_len);
extern void SetPowerSeqStep(UINT8 u8pwr_step);
extern void Oem_TriggerS3S0(void);
extern void Oem_TriggerS5S0(void);
extern void MonitorHWPG(void);
extern void Monitor_IMVP_PWRGD(void);
#ifdef HP_FPS_SUPPORT
	extern void Monitor_FPR_OS_State(void);
#endif
extern void CheckACINPowerOn(void);
extern void Hook_LPCRST(void);
extern void SystemStateManager(void);
extern void Oem_TriggerS0S3(UINT8 causecode);
extern void Oem_TriggerS0S5(UINT8 causecode, UINT8 turnoffS5On);
extern void Oem_DoTriggerS0S5(UINT8 causecode, UINT8 turnoffS5On);
extern void Oem_RequestTriggerS0S5(UINT8 causecode, UINT8 turnoffS5On);
extern void Oem_TriggerS5DS5(void);
extern void Oem_TriggerDS5S5(void);
extern void CheckResetSource(void);
extern UINT8 S5_S0Variable(void);
extern UINT8 S3_S0Variable(void);
extern UINT8 S0_S5Variable(void);
extern UINT8 S0_S3Variable(void);
extern void CheckSLP_S3(void);
extern void CheckSLP_S5(void);
extern void PulseSBPowerButton(UINT8 reboot_time);
extern void CheckSBPowerButton(void);
extern UINT8 PF_DNBSWON_ON(void);
extern UINT8 PF_DNBSWON_OFF(void);
extern UINT8 PF_MainOnGPIO(void);
extern UINT8 PF_VOLMUTE_ON(void);
extern void DeepSleepGPIOCtrl(void);
extern void SetDelayDoPowerSeqTime(WORD time);
extern void Check_S3WakeDlyEvt(void);
extern void CheckTurnOffS5_ON(void);
extern void PulsePCI_SERR(void);
extern void EnableKeyboard(void);
extern void Thermistor62368Protection(void);
extern void ThermalICShutdown(void);
extern void UnexpectedShutdown_wD(void);
extern UINT8 PF_MEStrapPin(void);
extern void WA_Monitor_SLP_S4(void);
extern void INIT_TM1650(void);
extern UINT8 PF_RVCC_ON(void);
extern void DisableS5_ON(void);

#if (EC_SLEEP_SUPPORT)
	extern void EnterDeepSleep(void);
	extern UINT8 CheckEnterDeepSleep(void);
#endif

#if (EC_S3_FASTBOOT_SUPPORT)
	extern void S3FastTestFunc(void);
#endif

#if (EC_S4S5_FASTBOOT_SUPPORT)
	extern void S4S5FastTestFunc(void);
#endif

#if (QEventDebugOn)
	extern void QEventDebugFunc(void);
#endif

#if (THERMISTER_S4_SUPPORT)
	extern void ThermistorHibernation(void);
#endif

#if (EC_USB_CHARGER)
	extern void OEM_USBPS_CONTROL(UINT8 mode);
	extern void OEM_MonitorUSBPS(void);
#endif

#if (CC_LOGIC_SUPPORT)
	extern void Check_F_CC_POLARITY(void);
#endif

#if (SUPPORT_SHUTTERCAM)
	extern void Oem_CamCtrl(void);
#endif

/*-----------------------------------------------------------------------------
 * ModernStandby Calling Prototype
 *---------------------------------------------------------------------------*/
extern void InitEntry_DeepSleep(void);
extern void InitExit_DeepSleep(void);
extern void CheckCanGo_AthenaIdle(void);
extern void CheckCanGo_ModernStandby(void);
extern void InitEntry_AthenaIdle(void);
extern void InitExit_AthenaIdle(void);
extern void InitEntry_ModernStandby(void);
extern void InitExit_ModernStandby(void);
extern void InitWake_ModernStandby(void);
extern void InitSleep_ModernStandby(void);
extern void Hook_ModernStandbyService(void);
extern void Hook_ModernStandbyService1ms(void);
extern void SET_ExitMS(UINT8 ExitCode, UINT8 ExitTsec);
extern void Hook_E5_DisablePowerButton(void);
extern void Set_EC_SMBUS0(BYTE Cmd);
extern void WakeUpReasonFIFO(UINT8 WakeID);
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
#endif  //OEM_POWER_H
/*-----------------------------------------------------------------------------
 * End of OEM_POWER.H */
