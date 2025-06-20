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

/**
 * @brief Initializes External Timer 2 for RTC operations.
 *
 * This function configures and starts External Timer 2, which is typically used for
 * Real-Time Clock (RTC) timing purposes. It sets up the prescaler, reloads the timer
 * registers, and enables the corresponding interrupt. If RTC timer calibration support
 * is enabled (EC_RTC_TIMER_CAL_SUPPORT), it also clears calibration-related flags and
 * resets the calibration delay offset.
 *
 * Registers and flags affected:
 * - ET2PSR: Sets the prescaler for 32.768 kHz clock.
 * - ET2CNTLH2R, ET2CNTLHR, ET2CNTLLR: Timer reload registers.
 * - ISR7: Clears the external timer 2 interrupt.
 * - IER7: Enables the external timer 2 interrupt.
 * - u8RTC_Misc, u8RTC_Cal_Delay_Offset: Calibration-related variables (if supported).
 */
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

/**
 * @brief Handles the RTC (Real-Time Clock) time counter, updating minutes, hours, and day of week.
 *
 * This function is responsible for incrementing and rolling over the minute, hour, and day-of-week counters
 * for the RTC. When the minute counter reaches 60, it is reset and the hour counter is incremented. When the
 * hour counter reaches 24, it is reset and the day-of-week counter is incremented (rolling over after 7 days).
 *
 * If RTC timer calibration support is enabled (EC_RTC_TIMER_CAL_SUPPORT), the function also performs
 * calibration offset adjustments when the system is in S5 or DS5 state and the RTC has been calibrated.
 * The calibration logic adjusts the RTC offset based on the timer setting and various system flags.
 *
 * Additionally, if the RTC is currently being calibrated (EC_RTC_Calibrating), the current minute and hour
 * are stored for calibration purposes.
 *
 * Note: Some code for month, year, and century rollover is present but commented out.
 */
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

/**
 * @brief Initializes the RTC (Real-Time Clock) time variables.
 *
 * This function sets the hour, minute, and second variables used for RTC timekeeping to zero.
 * The initialization of century, year, month, and day is currently commented out.
 * Additional functions for checking month/day validity and calculating the day of the week
 * are also present but commented out.
 *
 * Note: Ensure to uncomment and set the date-related variables if full RTC initialization is required.
 */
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

/**
 * @brief Synchronizes the EC (Embedded Controller) RTC time with the host and handles RTC calibration.
 *
 * This function disables the external timer 2 interrupt, initializes the external timer,
 * and manages the calibration process for the EC RTC timer. If the RTC timer requires calibration,
 * it checks the calibration status and either resets the calibration time or performs the calibration
 * sequence, updating relevant status flags as needed.
 *
 * The function ensures that the RTC timer is properly calibrated by:
 * - Resetting calibration time if calibration is not in progress.
 * - If calibration is in progress and the calibration hours are within the allowed maximum,
 *   it checks for a quick event update, retrieves the reference time, starts calibration,
 *   and updates the calibration status flags.
 * - Resets calibration time if conditions are not met.
 *
 * Note: Some code related to updating RTC time from mailbox values is commented out.
 */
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

/**
 * @brief Calibrates the external timer based on the difference between the current time and a reference calibration time.
 *
 * This function calculates the time difference between the present RTC time and a stored calibration time.
 * Depending on whether the current time is ahead or behind the calibration time, it determines if the EC timer is too fast or too slow.
 * It then computes a new setting for the external timer (ET2) to compensate for the drift.
 * The function updates the timer register values and synchronizes the RTC time settings.
 *
 * Global variables used:
 * - u8PsTime_Hour, u8PsTime_Minute, u8PsTime_Second: Current RTC time.
 * - u8RTC_Hours_Calibration, u8RTC_Min_Calibration, u8RTC_Sec_Calibration: Stored calibration time.
 * - u8ET2_Reg_H, u8ET2_Reg_L: Current external timer register values (high/low bytes).
 * - u32Reference_Time: Reference time duration for calibration.
 * - u32Calibration_Time: Calculated time difference for calibration.
 * - u32ExtTimer_Setting: New external timer setting to be written.
 *
 * Calls:
 * - Sync30SecRTCTimeSetting(): Synchronizes the RTC time after updating the timer setting.
 */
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

/**
 * @brief Calculates the reference time in seconds based on the current time and calibration start time.
 *
 * This function computes the elapsed time in seconds since a calibration start time.
 * It handles the case where the current hour is less than the calibration start hour by wrapping around 24 hours.
 * The result is stored in the global variable `u32Reference_Time`.
 *
 * Variables used:
 * - u8PsTime_Hour: Current hour value.
 * - u8PsTime_Minute: Current minute value.
 * - u8PsTime_Second: Current second value.
 * - u8RTC_Start_Hours_Calibration: Calibration start hour.
 * - u8RTC_Start_Min_Calibration: Calibration start minute.
 * - u8RTC_Start_Sec_Calibration: Calibration start second.
 * - u32Reference_Time: Output variable to store the calculated reference time in seconds.
 */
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

/**
 * @brief Resets the RTC calibration time and related variables.
 *
 * This function synchronizes the RTC calibration start time with the current time values
 * (seconds, minutes, hours) and resets the calibration counters. It also sets the calibration
 * flag and clears the quick event update flag in the RTC miscellaneous status.
 *
 * Variables affected:
 * - u8RTC_Sec_Calibration, u8RTC_Start_Sec_Calibration: Calibration seconds.
 * - u8RTC_Min_Calibration, u8RTC_Start_Min_Calibration: Calibration minutes.
 * - u8RTC_Hours_Calibration, u8RTC_Start_Hours_Calibration: Calibration hours.
 * - u8Hours_Calibration, u8Mins_Calibration: Calibration counters (reset to 0).
 * - u8RTC_Misc: Status flags (calibrating set, quick event update cleared).
 */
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

/**
 * @brief Synchronizes the 30-second RTC time setting.
 *
 * This function calculates a 30-second based time value using the high and low
 * register values (`u8ET2_Reg_H` and `u8ET2_Reg_L`). The result is split into three
 * bytes and stored in `u8RTC_30Sec_H2R`, `u8RTC_30Sec_HR`, and `u8RTC_30Sec_LR`.
 *
 * The calculation is performed as follows:
 *   1. Combine the high and low register values into a 16-bit value.
 *   2. Multiply the result by 30.
 *   3. Split the 24-bit result into three 8-bit registers.
 *
 * Global Variables Used:
 *   - u8ET2_Reg_H: High byte of the ET2 register.
 *   - u8ET2_Reg_L: Low byte of the ET2 register.
 *   - u8RTC_30Sec_H2R: Output high byte (bits 16-23) of the 30-second value.
 *   - u8RTC_30Sec_HR: Output middle byte (bits 8-15) of the 30-second value.
 *   - u8RTC_30Sec_LR: Output low byte (bits 0-7) of the 30-second value.
 */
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

/**
 * @brief Sets the RTC timer parameters based on the specified command.
 *
 * This function configures the RTC timer by sending the appropriate parameter set
 * over I2C to the RTC device. The parameters and their sizes are determined by the
 * command provided. The function supports initialization and countdown commands.
 *
 * @param Command The command specifying the RTC operation (e.g., LPMRTC_INIT, LPMRTC_CNTDOWN).
 *
 * @note
 * - The function uses I2C communication to write parameters to the RTC.
 * - The function assumes that the I2C_WR_BUFFER and I2C_RD_BUFFER are properly defined and accessible.
 * - The function does not return a value; error handling is currently commented out.
 */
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

/**
 * @brief Clears the contents of the BRAM array.
 *
 * This function sets all 64 elements of the BRAM array to zero.
 * It is typically used to reset or initialize the BRAM to a known state.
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
/**
 * @brief Initializes the BIOS RTC wake-related variables.
 *
 * This function resets the RTC counter, control, and write variables
 * used by the BIOS for RTC wake functionality to their default values (0).
 * It should be called during system initialization to ensure the RTC
 * wake mechanism starts from a known state.
 */
void BiosRtcWakeInit(void)
{
	u8BIOS_Rtc_Counter = 0;
	u8BIOS_Rtc_Ctrl = 0;
	u8BIOS_Rtc_Write = 0;
}

/**
 * @brief Performs runtime checks and actions related to the BIOS RTC (Real-Time Clock) functionality.
 *
 * This function checks the system's power state and various RTC-related flags to determine if RTC operations
 * such as starting the RTC, clearing auto power-on, and handling RTC wake events should be performed.
 *
 * - If the system is in S5 state, the EC RTC wake flag is set, and the BIOS RTC write value is 0xA5,
 *   it starts the RTC, clears the auto power-on flag, resets the write value, and logs debug information
 *   including the RTC counter and power state time.
 * - If the system is in S5 state and the RTC start and auto power-on flags are set, it logs debug information,
 *   triggers automation resume, calls the automation handler, and sets the RTC wake source.
 *
 * @note This function relies on several global variables and macros:
 *   - SystemIsS5: Indicates if the system is in S5 (soft-off) state.
 *   - IS_MASK_SET, SET_MASK, CLEAR_MASK: Macros for bitwise flag manipulation.
 *   - u8EC_PSW, ec_rtc_wake, ec_automation: Power state and automation flags.
 *   - u8BIOS_Rtc_Write, u8BIOS_Rtc_Ctrl, RTC_Start, RTC_Auto_Power_On: RTC control variables and flags.
 *   - u8BIOS_Rtc_Counter: RTC counter value.
 *   - u8PsTime_Hour, u8PsTime_Minute, u8PsTime_Second: Power state time values.
 *   - RTCRamDebug: Function for logging/debugging RTC-related values.
 *   - ECAutoMation: Function to handle automation resume.
 *   - u8SYS_WAKE_SOURCE, rtc_wake: Wake source flags.
 *   - u8AUTOMATION_RESUME: Automation resume flag.
 */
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

