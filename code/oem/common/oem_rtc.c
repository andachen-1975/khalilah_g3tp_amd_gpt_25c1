/*-----------------------------------------------------------------------------
 * TITLE: OEM_RTC.C
 *
 * Author : Dino
 *
 * Note : These functions are for reference only.
 *---------------------------------------------------------------------------*/


/* Include all header file */
#include "..\include.h"
#include "oem_include.h"

/*
 * Local Parameter Process Definition
 */
#define DEBUG_EC_RTC			FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_RTC)
	#define ECRTC_RamDebug(x)		RamDebug(x)
#else
	#define ECRTC_RamDebug(x)   	{}
#endif

//----------------------------------------------------------------------------
// INIT external timer 2 for RTC function ( Time base 125ms)
//----------------------------------------------------------------------------
void InitExternalTimer2(void)
{
#if (EC_RTC_TIMER_CAL_SUPPORT)
	CLEAR_MASK(u8RTC_Misc,EC_RTC_Add);
	CLEAR_MASK(u8RTC_Misc,EC_RTC_Sub);
	u8RTC_Cal_Delay_Offset=0x00;
#endif
	//RTC_125ms = 0;
	ET2PSR = 0x00;                // Prescaler 32.768 KHZ
	ET2CNTLH2R = 0x00;
	ET2CNTLHR = u8ET2_Reg_H;
	ET2CNTLLR = u8ET2_Reg_L;         // Re-load 1sec timer
	ISR7 = Int_ET2Intr;                    // Write to clear external timer 2 interrupt
	SET_MASK(IER7, Int_ET2Intr);           // Enable external timer 2 interrupt
}

//----------------------------------------------------------------------------
// EC RTC Time (50ms time base)
//----------------------------------------------------------------------------
void RtcTimeCounter(void)		// [CHECKED]
{
#if (EC_RTC_TIMER_CAL_SUPPORT)
	UINT16 timersetting;
#endif

	if (u8PsTime_Minute >= 60)            // 1 Hour
	{
		u8PsTime_Minute %= 60;
		u8PsTime_Hour++;
#if (EC_RTC_TIMER_CAL_SUPPORT)

		if (IS_MASK_SET(u8RTC_Misc, EC_RTC_Calibrated))
		{
			// if(SystemNotS0)								// S3, S4, or S5
			if (SystemIsS5 || SystemIsDS5)					// S5
			{
				if (u8RTC_Cal_Delay_Offset == 0x00)			// To start add/sub RTC offset time.
				{
					timersetting = (u8ET2_Reg_H * 256) + u8ET2_Reg_L;

					//****************************************
					// To adjuset offset here
					//****************************************
					if (timersetting > 0x8000)				// EC timer too fast in S0 Calibration
					{
						if (IS_MASK_SET(u8SYS_MISC4, ace_15))
						{
							SET_MASK(u8RTC_Misc, EC_RTC_Sub);
							u8RTC_Cal_Offset = 12;
						}
						else
						{
							if (IS_MASK_SET(u8SYS_MISC5, full_keys_mode))
							{
								SET_MASK(u8RTC_Misc, EC_RTC_Add);
								u8RTC_Cal_Offset = 10;
							}
							else
							{
								SET_MASK(u8RTC_Misc, EC_RTC_Add);
								u8RTC_Cal_Offset = bRTC_Cal_Offset_Default;
							}
						}
					}
					else									// EC timer too slow in S0 Calibration
					{
						if (IS_MASK_SET(u8SYS_MISC4, ace_15))
						{
							SET_MASK(u8RTC_Misc, EC_RTC_Sub);
							u8RTC_Cal_Offset = 16;
						}
						else
						{
							if (IS_MASK_SET(u8SYS_MISC5, full_keys_mode))
							{
								SET_MASK(u8RTC_Misc, EC_RTC_Sub);
								u8RTC_Cal_Offset = 10;
							}
							else
							{
								SET_MASK(u8RTC_Misc, EC_RTC_Sub);
								u8RTC_Cal_Offset = bRTC_Cal_Offset_Default;
							}
						}
					}

					//****************************************
				}
				else
				{
					u8RTC_Cal_Delay_Offset--;
				}
			}
		}

#endif

		if (u8PsTime_Hour >= 24)			// 1 Day
		{
			u8PsTime_Hour = 0;
			u16PsTime_MinuteOfDay = 0;		// Start minute of day at 0
			//u8RTC_Day += 1;
			u8PsTime_DayOfWeek += 1;

			if (u8PsTime_DayOfWeek == 7)
			{
				u8PsTime_DayOfWeek = 0;
			}

			/*
			if(u8RTC_Day > u8Month_day)  // 1 Month
			{
			    u8RTC_Day=1;
			    u8RTC_Month ++;
			    if(u8RTC_Month > 12)
			    {
			// 1 Year
			        u8RTC_Month = 1;
			        u8RTC_Year ++;
			        if(u8RTC_Year > 99)
			        {
			// 1 Century
			            u8RTC_Year = 0;
			            u8RTC_Cent ++;
			        }
			    }
			    //ChkMonthDay();
			}
			*/
		}

		if (IS_MASK_SET(u8RTC_Misc, EC_RTC_Calibrating))
		{
			u8RTC_Min_Calibration = u8PsTime_Minute;
			u8RTC_Hours_Calibration = u8PsTime_Hour;
		}
	}
}

//----------------------------------------------------------------------------
// Setting Default RTC Time
//----------------------------------------------------------------------------
void InitRTCTime(void)
{
	//u8RTC_Cent = 20;
	//u8RTC_Year = 00;
	//u8RTC_Month = 1;
	//u8RTC_Day    = 1;
	u8PsTime_Hour = 0;
	u8PsTime_Minute = 0;
	u8PsTime_Second = 0;
	//ChkMonthDay();
	// DayofWeek();
}

//----------------------------------------------------------------------------
// EC Check the month's day
//----------------------------------------------------------------------------

//UINT8 code DayOfMonth[]=
//{
//  Jan. Feb. Mar. Apr. May. Jun. Jul. Aug. Sep. Oct. Nov. Dec.
//---------------------------------------------------------------
//   31,  28,  31,  30,  31,  30,  31,  31,  30,  31,  30,  31
//};

//----------------------------------------------------------------------------
// EC Check the
//----------------------------------------------------------------------------
//UINT8 ChkLoopYear(void)
//{
//  UINT16 iYear;
//
//  iYear = (u8RTC_Cent*100) + u8RTC_Year;
//
//  if(((iYear % 4 == 0) && (iYear % 100 != 0)) || (iYear %400 == 0))
//  {
//      return 1;
//  }
//    else
//    {
//      return 0;
//    }
//}

//----------------------------------------------------------------------------
// EC Check the month's day
//----------------------------------------------------------------------------
//void ChkMonthDay(void)
//{
//  u8Month_day = DayOfMonth[u8RTC_Month-1];
//  if(u8RTC_Month == 0x02 && (ChkLoopYear()==0x01))
//  {
//      u8Month_day += 1;
//  }
//}

//----------------------------------------------------------------------------
// EC Check the Day of Week
//----------------------------------------------------------------------------
//void DayofWeek(void)
//{
//    // 1900/01/01 is Monday
//    // day of week : Monday Value is 0, Sunday Value is 6
//
//  UINT8 W,iTemp;
//  UINT16 iYear;
//
//  iYear = (u8RTC_Cent-19)*100 + u8RTC_Year;
//
//  W = (iYear + iYear/4 - iYear/100 + iYear/400)%7;
//  for(iTemp=0;iTemp<(u8RTC_Month-1);iTemp++)
//    {
//      W =  (W + DayOfMonth[iTemp])%7;
//  }
//  if((u8RTC_Month >2) && (ChkLoopYear()==0x01))
//    {
//      W += 1;
//  }
//  W = (W +(u8RTC_Day-1))%7;
//
//  u8Week_day = W;
//}

//----------------------------------------------------------------------------
//
//----------------------------------------------------------------------------
void Hook_HostSyncRTCTime(void)
{
	CLEAR_MASK(IER7, Int_ET2Intr);         // Disable external timer 2 interrupt
	//u8PsTime_Second = MBox_RTC_Sec;
	//u8PsTime_Minute = MBox_RTC_Min;
	//u8PsTime_Hour = MBox_RTC_Hour;
	//u8RTC_Day = MBox_RTC_Day;
	//u8RTC_Month = MBox_RTC_Month;
	//u8RTC_Year = MBox_RTC_Year;
	//u8RTC_Cent = MBox_RTC_Cent;
	//DayofWeek();
	InitExternalTimer2();

	//----------------------------------------------------------------------------
	//
	//----------------------------------------------------------------------------
	if (IS_MASK_CLEAR(u8RTC_Misc,EC_RTC_Calibrated))     // EC RTC timer need calibration.
	{
		if (IS_MASK_CLEAR(u8RTC_Misc,EC_RTC_Calibrating))
		{
			ResetCalibrationtime();
		}
		else
		{
			if (u8Hours_Calibration<RTC_Max_bHours_Calibration)
			{
				if (IS_MASK_SET(u8RTC_Misc,EC_RTC_QEventUpdate))
				{
					GetdwReference_Time();
					ECStartCalibrationtime();
					CLEAR_MASK(u8RTC_Misc,EC_RTC_Calibrating);
					SET_MASK(u8RTC_Misc,EC_RTC_Calibrated);
					CLEAR_MASK(u8RTC_Misc,EC_RTC_QEventUpdate);
				}
			}

			ResetCalibrationtime();
		}
	}
}

//----------------------------------------------------------------------------
//
//----------------------------------------------------------------------------
void ECStartCalibrationtime(void)
{
	UINT8 ECtoofast;
	UINT16 oldtimerseting;

	if (u8PsTime_Hour==u8RTC_Hours_Calibration)     //
	{
		if (u8PsTime_Minute==u8RTC_Min_Calibration)
		{
			if (u8PsTime_Second>u8RTC_Sec_Calibration)
			{
				ECtoofast=0x00;
				u32Calibration_Time = u8PsTime_Second-u8RTC_Sec_Calibration;
			}
			else
			{
				ECtoofast=0x01;
				u32Calibration_Time = u8RTC_Sec_Calibration-u8PsTime_Second;
			}
		}
		else
		{
			if (u8PsTime_Minute>u8RTC_Min_Calibration)
			{
				ECtoofast=0x00;
				u32Calibration_Time = (UINT32)((((UINT32)u8PsTime_Minute-(UINT32)u8RTC_Min_Calibration)*60)+u8PsTime_Second);
				u32Calibration_Time -= u8RTC_Sec_Calibration;
			}
			else
			{
				ECtoofast=0x01;
				u32Calibration_Time = (UINT32)((((UINT32)u8RTC_Min_Calibration-(UINT32)u8PsTime_Minute)*60)+u8RTC_Sec_Calibration);
				u32Calibration_Time -= u8PsTime_Second;
			}
		}
	}
	else
	{
		if (u8PsTime_Hour>u8RTC_Hours_Calibration)
		{
			ECtoofast=0x00;
			u8PsTime_Minute += (u8PsTime_Hour-u8RTC_Hours_Calibration)*60;
			u32Calibration_Time = (UINT32)((((UINT32)u8PsTime_Minute-(UINT32)u8RTC_Min_Calibration)*60)+u8PsTime_Second);
			u32Calibration_Time -= u8RTC_Sec_Calibration;
		}
		else
		{
			ECtoofast=0x01;
			u8RTC_Min_Calibration += (u8RTC_Hours_Calibration-u8PsTime_Hour)*60;
			u32Calibration_Time = (UINT32)((((UINT32)u8RTC_Min_Calibration-(UINT32)u8PsTime_Minute)*60)+u8RTC_Sec_Calibration);
			u32Calibration_Time -= u8PsTime_Second;
		}
	}

	oldtimerseting = (UINT16)(u8ET2_Reg_H*256 + u8ET2_Reg_L);

	//--------------------------------------------------------------
	// To calculate EC new external timer 2 setting.
	//--------------------------------------------------------------
	if (ECtoofast==0x01)            // EC timer too fast
	{
		u32ExtTimer_Setting=(UINT32)(((UINT32)oldtimerseting*(UINT32)(u32Reference_Time+u32Calibration_Time))/u32Reference_Time);
	}
	else
	{
		u32ExtTimer_Setting=(UINT32)(((UINT32)oldtimerseting*(UINT32)(u32Reference_Time-u32Calibration_Time))/u32Reference_Time);
	}

	//ET2CNTLH2R = 0x00;
	u8ET2_Reg_H = (uchar_8)(u32ExtTimer_Setting>>8)%0x100;
	u8ET2_Reg_L = (uchar_8)u32ExtTimer_Setting%0x100;
	Sync30SecRTCTimeSetting();
}

//----------------------------------------------------------------------------
//
//----------------------------------------------------------------------------
void GetdwReference_Time(void)
{
	UINT8 temphours;

	if (u8PsTime_Hour<u8RTC_Start_Hours_Calibration)
	{
		temphours = (u8PsTime_Hour+24)-u8RTC_Start_Hours_Calibration;
	}
	else
	{
		temphours = u8PsTime_Hour-u8RTC_Start_Hours_Calibration;
	}

	u32Reference_Time = (UINT32)(((UINT32)temphours*3600)+((UINT32)u8PsTime_Minute*60)+((UINT32)u8PsTime_Second) -((UINT32)u8RTC_Start_Min_Calibration*60)-((UINT32)u8RTC_Start_Sec_Calibration));
}

//----------------------------------------------------------------------------
//
//----------------------------------------------------------------------------
void ResetCalibrationtime(void)
{
	u8RTC_Sec_Calibration = u8PsTime_Second;
	u8RTC_Start_Sec_Calibration = u8PsTime_Second;
	u8RTC_Min_Calibration = u8PsTime_Minute;
	u8RTC_Start_Min_Calibration= u8PsTime_Minute;
	u8RTC_Hours_Calibration = u8PsTime_Hour;
	u8RTC_Start_Hours_Calibration= u8PsTime_Hour;  // To sync start time of calibration.
	u8Hours_Calibration = 0x00;
	u8Mins_Calibration = 0x00;
	SET_MASK(u8RTC_Misc,EC_RTC_Calibrating);
	CLEAR_MASK(u8RTC_Misc,EC_RTC_QEventUpdate);
}

//----------------------------------------------------------------------------
//
//----------------------------------------------------------------------------
void Sync30SecRTCTimeSetting(void)
{
	UINT32 ltemp;
	ltemp = (UINT32)((u8ET2_Reg_H*256)+u8ET2_Reg_L)*30;
	u8RTC_30Sec_H2R = (uchar_8)(ltemp/0x10000);
	u8RTC_30Sec_HR = (uchar_8)((ltemp>>8)%0x100);
	u8RTC_30Sec_LR = (uchar_8)(ltemp%0x100);
}

#if (EC_LPM_RTC_TIMER_SUPPORT)

const unsigned char code LPMRTC_Initial[] =
{
	/*
	Reg, dat,
	*/
	0x00,0x00,   // control/status 1, no test modes or POR override
	0x01,0x00,   // control/status 2, no alarm/timer flags or interrupts
	0x02,0x00,   // SECONDS (0 to 59)
	0x03,0x00,   // MINUTES (0 to 59)
	0x04,0x00,   // HOURS (0 to 23)
	0x05,0x01,   // DAYS (1 to 31)
	0x06,0x00,   // WEEKDAYS (0 to 6),  Monday is day 1
	0x07,0x03,   // MONTHS (1 to 12)
	0x08,0x13,   // YEARS (0 to 99)
	0x09,0x80,   // disable minute alarm and reset to 00
	0x0A,0x80,   // disable hour alarm and reset to 00
	0x0B,0x80,   // disable day alarm and reset to 00
	0x0C,0x80,   // disable weekday alarm and reset to 00
	0x0D,0x00,   // CLKOUT output is inhibited and set high-impedance, avoid leakage
	0x0E,0x03,   // Select clock frequency 1/60 Hz for power saving
};

const unsigned char code LPMRTC_SetCountDown[] =
{
	/*
	Reg, dat,
	*/
	0x01,0x11, // clear all flags, enable TI_TP, enable timer interrupt
	0x0F,0x78, // Timer value set to 120 SEC  (indeed 119 sec)
	0x0E,0x82, // Select clock frequency 1 Hz and start timer
	//0x0F,0x02, // Timer value set to 2 (indeed 111 sec)
	//0x0E,0x83, // Select clock frequency 1/60 Hz and start timer
};

void LPMRTC_TimerSet(UINT8 Command)
{
	UINT8 i,k;
	UINT8 len;
	//UINT8 ret;
	XWORD ParamSize;
	UINT8 code *data ParamPoint;
	Set_EC_SMB_MODE(CMOS_TIMER_SMB_CHN,ALT);

	switch (Command)
	{
	case LPMRTC_INIT:
		ParamSize = sizeof(LPMRTC_Initial)/sizeof(UINT8);
		ParamPoint = &LPMRTC_Initial[0];
		len = 2;
		break;

	case LPMRTC_CNTDOWN:
		ParamSize = sizeof(LPMRTC_SetCountDown)/sizeof(UINT8);
		ParamPoint = &LPMRTC_SetCountDown[0];
		len = 2; //data length
		break;
	}

	i=0;

	do
	{
		for (k = 0 ; k < len ; k++)
		{
			I2C_WR_BUFFER[k] = ParamPoint[i+k];
		}

		if (!I2CCompatibleWrite2Read(CMOS_TIMER_SMB_CHN,CMOS_TIMER_SMB_ADDR,len,&I2C_WR_BUFFER[0],0,&I2C_RD_BUFFER[0]))
		{
			//ret = 0;
			//return ret;
		}

		i = i + len;
		//continue;
	}
	while (i<ParamSize);

	//ret = 1;
	//return ret;
}

#endif /* EC_LPM_RTC_TIMER_SUPPORT */

/*
 * Clear BRAM
 */
void ClearBRAM(void)
{
	BYTE i;

	for (i=0; i<64; i++)
	{
		BRAM[i]=0;
	}
}
#ifdef SUPPORT_RTC_WAKEUP_BY_EC
void BiosRtcWakeInit(void)
{
	u8BIOS_Rtc_Counter = 0;
	u8BIOS_Rtc_Ctrl = 0;
	u8BIOS_Rtc_Write = 0;
}


void BiosRtcRuntimeCheck(void)
{
	if (SystemIsS5
			&& IS_MASK_SET(u8EC_PSW,ec_rtc_wake)
			&& (u8BIOS_Rtc_Write==0xA5))
	{
		SET_MASK(u8BIOS_Rtc_Ctrl,RTC_Start);
		CLEAR_MASK(u8BIOS_Rtc_Ctrl,RTC_Auto_Power_On);
		u8BIOS_Rtc_Write = 0;
		RTCRamDebug(0x92);
		RTCRamDebug(u8BIOS_Rtc_Counter>>24);	//BIOS_Rtc_Counter
		RTCRamDebug(u8BIOS_Rtc_Counter>>16);
		RTCRamDebug(u8BIOS_Rtc_Counter>>8);
		RTCRamDebug(u8BIOS_Rtc_Counter);
		RTCRamDebug(u8PsTime_Hour);
		RTCRamDebug(u8PsTime_Minute);
		RTCRamDebug(u8PsTime_Second);
	}

	if (SystemIsS5)
	{
		if (IS_MASK_SET(u8BIOS_Rtc_Ctrl,RTC_Start))
		{
			if (IS_MASK_SET(u8BIOS_Rtc_Ctrl,RTC_Auto_Power_On))
			{
				RTCRamDebug(0x93);
				RTCRamDebug(u8PsTime_Hour);
				RTCRamDebug(u8PsTime_Minute);
				RTCRamDebug(u8PsTime_Second);
				//Oem_TriggerS5S0();
				SET_MASK(u8EC_PSW, ec_automation);
				u8AUTOMATION_RESUME = 1;
				// The battery information should be ok, it can check power on condition immediately.
				ECAutoMation();
				SET_MASK(u8SYS_WAKE_SOURCE,rtc_wake);
			}
		}
	}
}
#endif

