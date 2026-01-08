/*
 * TITLE: OEM_BATTERY.H - OEM_BATTERY.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */
#ifndef BATTERY_H
#define BATTERY_H

#include "oem_project.h"
/*
 * Battery and charger control step
 */
#define NoBatteryToCharging     0x00    /* default initial */
#define MfgStopCharge           0x05
#define MfgDischarge            0x06
#define MfgAutoCharge           0x07   	/* Add for battery auto charge/discharge to expectable percentage. */
#define PrepareCharge           0x0A
#define WakeUpCharge            0x0B
#define PreCharge               0x0C
#define NormalCharge            0x0D
#define WaitingCharge           0x0E
#define WmiChargeFlow           0x11
#define TerminateChrg           0x12
#define PeakShiftStopCharge     0x13
#define PeakShiftDischarge      0x14
#define WmiChargeFlow2          0x15
#define SafyLockCharge			0x16

/*
 * Battery charging definition //3S2P and 3S4P
 */
#define BAT_T_UpBound           186     /* 240*256/330  2.4V = 0'C */
#define BAT_T_LowBound          38      /* 49*256/330   0.49V = 75'C */
#define BAT_T_Present           45      /* 0.5v/3v*256 */
#define WakeupThreshold         7000    /* 7 V */
#define WakeChargeCurrent       16      /* 12 for 185mA */
#define PreChargeThreshold_3S   9000    /* 9 V pre-cell 3V */
#define PreChargeThreshold_4S   12000   /* 12 V pre-cell 3V */
#define WakeChargeTimeout       1800    /* 1800 sec (30 min) */
#define PreChargeTimeout        7200    /* 7200 sec (2hr) 60*60*2 */
#define FastChargeTimeout       36000   /* 10hr*60*60   3C09 Charger */
#define PreChargeCurrent        16      /* 12 for 200mA */
#define SlowChargeCurrent       217     /* 3500mA */
#define FastChargeCurrent       217     /* 3500mA */
#define StopChargeTemperature   64
#define StartChargeTemperature  81      /* 45'C */
#define BattFullTime            30      /* time base 1 sec */

#define T_BAT_RECHG_TIME		4
#define T_BAT_CRT_LOW_TIME		95
#define T_BAT_OTP_LIMIT			10
#define T_BAT_OTP_S5_LIMIT		8
#define T_BAT_FULL_LIMIT		2

/*
 *  WMICHG (WMI Charger)
 *  For WMI 2B command from 3C10 platform
 * ----------------------------------------------------------------------------
 * State of the battery 1 (Primary battery)
 * 00h = Neither Charging or Discharging
 * 01h = Charging
 * 02h = Discharging (Disconnect AC)
 * 03h = Trickle Charging
 * 04h = Reset battery to normal operation
 * 05h = Set battery to Idle/Shutdown state
 * 06h = Set battery to Shipping Mode
 * 07h = Set battery to storage mode
 */
#define WMI_Normal              0x00
#define WMI_Charge              0x01
#define WMI_DisCharge           0x02
#define WMI_TrickleCharge       0x03
#define WMI_ChargeReset         0x04
#define WMI_ChargeIdle          0x05
#define WMI_ShipModeCmd   		0x06
#define WMI_StorageModeCmd		0x07

/*
 * bit [5:4]  status
 *      00  : Cmd OK
 *      01  : Cmd Fail
 *      10  : Unkown
 *      11  : SM-Bus fail
 * bit 6 : BIOS set the command
 * bit 7 : EC execute the command complete
 *
 *  Ex. BIOS set the charge mode
 *      ==> write 0x41  then EC report 0xC1  (if ok)
 *                           EC report 0xF1  (if Sm-bus fail)
 *
 *      ==> write 0x42  then EC report 0xC2  (if ok)
 *
 *      ==> write 0x43  then EC report 0xC3  (if ok)
 *                           EC report 0xE3  (if command fail)
 */

#define Cmd_Ok                  0x40
#define Cmd_Fail                0x50
#define Cmd_Unknow              0x60
#define Cmd_SMBFail             0x70

#define AC_Off_Line             	0
#define AC_On_Line              	1

#if (HP_BAT_CARE_SUPPORT)
	#define Hybrid_boot_on_RSOC 	60
	#define Hybrid_boot_off_RSOC	50
#else
	#define Hybrid_boot_on_RSOC		60
	#define Hybrid_boot_off_RSOC	50
#endif

/*
 *      For battery ship mode control
 */
#define Bat_Ship_mode_Stop              0x00
#define Bat_Ship_mode_Start             0x01
#define Bat_Ship_mode_StopCharge        0x02
#define Bat_Ship_mode_SendCmd			0x03
#define Bat_Ship_mode_Delay             0x04
#define Bat_Ship_mode_Check_NACK        0x05
#define Bat_Ship_mode_Start_SCU			0x06
#define Bat_Ship_mode_Success           0x10
#define Bat_Ship_mode_Fail              0x11

#define BattCmdShipMode                 0x00
#define Bat_Ship_mode_data              0x0010

/*
 * For battery storage mode control
 */
#define Bat_Storage_mode_Stop           0x00
#define Bat_Storage_mode_Start          0x01
#define Bat_Storage_mode_Start_SCU      0x02
#define Bat_Storage_mode_WaitOff        0x03

#if (HP_LID_BAT_STORAGE_MODE)
	#define Bat_Storage_mode_Start_LID      0x04
#endif

#define BattCmdStorageMode              0x00
#define Bat_Storage_mode_data           0x0009

/*
 * For battery stop charge reason/cause
 */
#define Bat_WakeChargeTimeout   0xF1
#define Bat_PreChargeTimeout    0xF2
#define Bat_PreChargeOVP        0xF3
#define Bat_FastChargeOVP       0xF4
#define Bat_FastChargeUVP       0xF5
#define Bat_FastChargeTimeout   0xF6
#define Bat_SMBUSError          0xF8


/*
 * Define SMBus device address
 */

/* smart battery address */
#define SmBat_Addr              0x16
#define SmBat_Ch                SMbusCh1

/*
 * Define smart battery command
 */
#define C_ACCESS                0x00    /* manufacture access */
#define C_RC_ALARM              0x01    /* remaining capacity alarm */
#define C_RT_ALRAM              0x02    /* remaining time alarm */
#define C_MODE                  0x03    /* battery mode */
#define C_ATRATE                0x04    /* AtRate */
#define C_AR_FULL            	0x05    /* AtRate time to full */
#define C_AR_EMPTY           	0x06    /* AtRate time to empty */
#define C_AR_OK              	0x07    /* AtRate OK */
#define C_TEMP                  0x08    /* temperature */
#define C_VOLT                  0x09    /* voltage */
#define C_CURRENT               0x0A    /* current */
#define C_AVG_I             	0x0B    /* average current */
#define C_MAX_ERR              	0x0C    /* maximum error */
#define C_RSOC                  0x0D    /* relative state of charge */
#define C_ASOC                  0x0E    /* absolute state of charge */
#define C_RMCAP                 0x0F    /* remaining capacity */
#define C_FCCAP                 0x10    /* full charge capacity */
#define C_RTL_EMPTY          	0x11    /* run time to empty */
#define C_AVT_EMPTY           	0x12    /* average time to empty */
#define C_AVT_FILL            	0x13    /* average time to full */
#define C_CHG_I       			0x14    /* charging current */
#define C_CHG_VOLT       		0x15    /* charging voltage */
#define C_BATSTS             	0x16    /* battery status */
#define C_CYCLE            		0x17    /* cycle count */
#define C_DCAP                  0x18    /* design capacity */
#define C_DVOLT                 0x19    /* design voltage */
#define C_SPEC                  0x1A    /* spec information */
#define C_DATE                  0x1B    /* manufacture date */
#define C_SNO              		0x1C    /* serial number */
#define C_MNAME                 0x20    /* manufacturer name */
#define C_DNAME                 0x21    /* device name */
#define C_DCHEM                 0x22    /* device chemistry */
#define C_MDATA                 0x23    /* manufacture data */
#define C_CELL4V             	0x3C    /* cell 4 voltage */
#define C_CELL1V             	0x3F    /* cell 1 voltage */
#define C_CELL2V             	0x3E    /* cell 2 voltage */
#define C_CELL3V             	0x3D    /* cell 3 voltage */
#define C_GET_CSP_MODE          0x4C
#define C_SET_CSP_MODE          0x4D
#define C_CT_LABEL              0x70

/* Re-Try times of setting charger */
#define SCStep_FailCounter      3

/* timer base 1sec, after 60*1sec EC will enable charger again. */
#define SCStep_ReEnableCounter  60

/* if smbus polling battery data fail number greater then
 * T_BAT_FAIL_LIMIT --> battery fail
 */
#define T_BAT_FAIL_LIMIT        600

/* battery UVP and OVP protect point for 3S/4S battery */
#define OverVoltProtection_2S_9000      9000    /* 12.9V  pre-cell 4.5V  for 2 cells */
#define OverVoltProtection_3S_12900     12900   /* 12.9V  pre-cell 4.3V  for 3 cells */
#define OverVoltProtection_3S_13350     13350   /* 13.35V pre-cell 4.45V for 3 cells */
#define OverVoltProtection_3S_13200     13200   /* 13.2V  pre-cell 4.4V  for 3 cells */
#define OverVoltProtection_3S_13500     13500   /* 13.5V  pre-cell 4.5V  for 3 cells */
#define OverVoltProtection_4S_17000     17000   /* 17.0V  pre-cell 4.25V for 4 cells */
#define OverVoltProtection_4S_17200     17200   /* 17.2V  pre-cell 4.3V  for 4 cells */
#define OverVoltProtection_4S_17400     17400   /* 17.4V  pre-cell 4.35V for 4 cells */
#define OverVoltProtection_4S_17600     17600   /* 17.6V  pre-cell 4.4V  for 4 cells */
#define OverVoltProtection_4S_17800     17800   /* 17.8V  pre-cell 4.45V for 4 cells */
#define OverVoltProtection_4S_18000     18000   /* 18.0V  pre-cell 4.5V  for 4 cells */
#define UnderVoltProtection_4S          11800   /* 11.8V  pre-cell 2.95V for 4 cells */
#define UnderVoltProtection_3S          8700    /* 8.7V   pre-cell 2.9V  for 3 cells */

#define BAT_4CELL_VOLT			14000
#define BAT_3CELL_VOLT			10000
#define T_AC_SHIP_IN			3		/* unit : 100ms */
#define T_PWR_SW_SHIP_IN		3		/* unit : 100ms */
#define T_AC_STORAGE_IN			20		/* unit : 100ms */
#define T_PWR_SW_STORAGE_IN		20		/* unit : 100ms */
#define T_PD_IN					20		/* unit : 100ms */



#if (HP_LID_BAT_STORAGE_MODE)
	/*
	* Auto Storage Mode for 6U SKU
	*/
	#define AutoStorageMode_Cnt		180  	/* Time base 1 sec */
#endif /* (HP_LID_BAT_STORAGE_MODE) */

/*
 * External Calling Prototype
 */
#if (BAT_CHARGER_SUPPORT)
	extern void ConfigBATIn(void);
	extern void ConfigBATOut(void);

	#if (BAT_CSP_SUPPORT)
		extern void SetBatCSPModeEnable(void);
		extern void SetBatCSPModeDisable(void);
		extern void CheckBatCSPModeState(void);
		extern void GetBatCSPExtInfo(void);
		extern void ClrBatCSPExtInfo(void);
	#endif /*(BAT_CSP_SUPPORT)*/

	#if (HP_BAT_CARE_SUPPORT)
		extern void CheckBatteryRSOC(void);
	#endif/*(HP_BAT_CARE_SUPPORT)*/

	extern void SetWakeupChargerControl(void);
	extern void ReloadLearnSetting(void);
	extern void SetFastChargeControl(void);
	extern void Bat1DataManager(void);
	extern void WMI_Bat_2009(void);
	extern void CheckBatShipComplete(void);
	extern void ProcessMfgAutocharge(void);
	extern void ProcessBatDischarging(void);
	extern void BatLowWakeUp(void);
	extern void CheckSMBusStatus(void);
	extern void Transfer2FastCharge(void);
	extern void Transfer2TerminateChrg(void);
	extern void ReChargeBattery(void);
	extern void TurnOffChgBAT1(void);
	extern void BatIdentifyDoneMethod(void);
	extern void ReadBatteryInformation(void);
	extern void PollBat1IdentifyData(void);
	extern void BatteryDischargeMethod(void);
	extern void BatteryCriticalLowMethod(void);
	extern void SetBatDisChgPin(void);
	extern void SetBatteryFail(UINT8 FailID);
	extern void DischargeBatOTP(void);
	extern void SetBatLowLevel(void);
	extern void ResetWMIChargeControl(void);
	extern void NormalChargeBattery(void);
	extern void PreChargeBattery(void);
	extern void clear_bat1_fail_counter(void);
	extern UINT8 GetBat1AcpiStatus(void);
	extern void OCPSetChargeCurrent(void);
	extern void SetBatFailCounter(void);
	extern void BTP_Function(void);
	extern void ClearSystemIBuffer(void);
	extern void ClearShipStorageModeFailStatus(void);

	#if (BAT_LOW_SHUTDOWN_SUPPORT)
		extern void BatLowShutdown(void);
	#endif /*(BAT_LOW_SHUTDOWN_SUPPORT)*/

	#if (EC_HP_WMI07_SUPPORT)
		extern void ResetBatDataBuff(void);
		extern void ResetSMBInfoBuff(void);
		extern void ProcBatData(UINT8 start, UINT8 size);
		extern void ProcBatInfo(UINT8 cmd);
		extern void Hook_AB_Bat1Information(void);
	#endif /*(EC_HP_WMI07_SUPPORT)*/

	#if (Note_BIOS_Batlow)
		extern void BatteryLowEvent(void);
	#endif /*(Note_BIOS_Batlow)*/
#endif /*(BAT_CHARGER_SUPPORT)*/

#ifdef HP_CONNECTEDSTANDBY
	extern void ReadBatInCs(void);
#endif /*HP_CONNECTEDSTANDBY*/

#if (HP_BLT_SUPPORT)
	extern void BatLowTempBehavior(void);
	extern void BatteryAlertMessage(void);
#endif /*(HP_BLT_SUPPORT)*/

extern void ExitBatStorageModeOnACin(void);
#ifdef HP_BAT_SHIP_MODE
	extern void BatShipModeManager(void);
	extern void BatShipModeMethod(void);
	extern void SetBatShipModeStep(UINT8 cmd, UINT8 * bat_ship_mode_step);   /* for battery ship mode setp setting */
	extern void HotkeyBatShipMode(UINT8 cmd);
#endif

#ifdef HP_BAT_STORAGE_MODE
	extern void BatStorageModeManager(void);
	extern void BatStorageModeMethod(void);
	extern UINT8 CheckBatStorageModeEnterSleep(void);
	extern void EnterBatStorageModeFromLidClose(void);
#endif

#ifdef SUP_Low_Power_OCP
	extern void InitBatOCPLimitChange(void);
	extern void BatOCPLimitChange(void);
#endif

#if (HP_BAT_COUNTERFEIT_SUPPORT)
	extern void CheckBatteryCounterfeit(void);
#endif


/*
 *
 */
typedef struct batFirstData
{
	UINT8 Cmd;
	UINT8 *Var;
} sbatFirstData;

typedef struct batFirstDataRdBlk
{
	UINT8 Cmd;
	UINT8 *Var;
	UINT8 BCount;
} sbatFirstDataRdBlk;

typedef struct MBatState
{
	UINT8    flag;
	UINT8    Conditionflag;
	UINT8   *ConditionVar;
} sMBatState;

typedef struct _POLL_BAT_STEP
{
	UINT8    Conditionflag;
	UINT8   *ConditionVar;
} POLL_BAT_STEP;


#endif /*BATTERY_H*/

/*-----------------------------------------------------------------------------
 * End of OEM_BATTERY.H */

