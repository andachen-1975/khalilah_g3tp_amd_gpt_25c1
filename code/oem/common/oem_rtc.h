/*-----------------------------------------------------------------------------
 * TITLE: OEM_RTC.H
 *
 * Author : Dino
 *
 * Note : These functions are for reference only.
 *---------------------------------------------------------------------------*/

#ifndef OEM_RTC_H
#define OEM_RTC_H

#define RTC_Min_bHours_Calibration		1
#define RTC_Max_bHours_Calibration		22
#define bRTC_Cal_Delay_Offset_Default	3   // delay 2 ~ 3 hours
#define bRTC_Cal_Offset_Default			8   // 8 seconds

extern void InitExternalTimer2(void);
extern void RtcTimeCounter(void);
extern void InitRTCTime(void);
//extern UINT8 ChkLoopYear(void);
//extern void ChkMonthDay(void);
//extern void DayofWeek(void);
extern void Hook_HostSyncRTCTime(void);
extern void ECStartCalibrationtime(void);
extern void GetdwReference_Time(void);
extern void ResetCalibrationtime(void);
extern void Sync30SecRTCTimeSetting(void);
extern void ClearBRAM(void);

#if (EC_LPM_RTC_TIMER_SUPPORT)
	//==================================================================================================
	// LPM: CMOS RTC timer define
	//==================================================================================================
	#define CMOS_TIMER_SMB_CHN      SMbusCh2
	#define CMOS_TIMER_SMB_ADDR     0xA2

	//==================================================================================================
	// Command table
	//==================================================================================================
	#define LPMRTC_INIT         0x01
	#define LPMRTC_CNTDOWN      0x02

	extern void LPMRTC_TimerSet(UINT8 Command);
#endif //EC_LPM_RTC_TIMER_SUPPORT

#ifdef SUPPORT_RTC_WAKEUP_BY_EC
	void BiosRtcWakeInit(void);
	void BiosRtcRuntimeCheck(void);
	#define RTCRamDebug(x)   RamDebug(x)
#endif
#endif
