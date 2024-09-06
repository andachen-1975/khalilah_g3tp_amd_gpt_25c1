/*
 * TITLE: OEM_PEAKSHIFT.C - peak shift function (HAL)
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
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
#define DEBUG_PEAK_SHIFT	FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_PEAK_SHIFT)
	#define ECPS_RamDebug(x)	RamDebug(x)
#else
	#define ECPS_RamDebug(x)   	{}
#endif

typedef enum
{
	StartPeak = 0,
	EndPeak = 1,
	StartCharge = 2,
	EndCharge = 3,
} ePeakShiftDataIndex;

/*
 * Initialize PeakShift data
 */
void InitPeakShiftData(void)
{
	/*
	 * For each day of the week, set every start and end time to default value
	 * which effectively disables each shift.
	 */
	for (u8PS_Week = 0; u8PS_Week < 7; u8PS_Week++)
	{
		/* DayOfWeek = 7 */
		for (u8PS_Day = 0; u8PS_Day < 4; u8PS_Day++)
		{
			/* Peakshift time setting = 4 */
			u16PeakShift_Data[4*u8PS_Week+u8PS_Day] = 0xFFFF;    /* undefined any time */
		}
	}

	/* Clear all status bits */
	u8PsTime_Status = 0;
	/* Indicate any data sent to EC has been erased */
	SET_MASK(u8PsTime_Status,PS_PowerLoss);
	/* disable timer update */
	// SET_MASK(u8PsTime_Status,PS_DisableTimeOfDay);
	/* Default low battery state allowed */
	u8PsTime_BatCapLimit = 0xFF;
}

/*
 * Read Write PeakShift data
 * 0..128 : Read PeakShift
 * 129..256 : Write PeakShift
 */
void Hook_DA_PeakShiftData(void)
{
	unsigned char i;

	if (u8PEAKSHIFT_DATA_INDEX < 128)
	{
		/* Index for write */
		if (u8PEAKSHIFT_DATA_INDEX < 28)
		{
			/* 0~27 for one week setting */
			u16PeakShift_Data[u8PEAKSHIFT_DATA_INDEX] = u16PEAKSHIFT_DATA;
			CLEAR_MASK(u8PsTime_Status,PS_PowerLoss);
		}
		else if (u8PEAKSHIFT_DATA_INDEX == 28)
		{
			/* 28 for u8PsTime_Hour and u8PsTime_Minute update */
			u8PsTime_Minute = (UINT8) u16PEAKSHIFT_DATA;
			u8PsTime_Hour = (UINT8) u16PEAKSHIFT_DATA >> 8;
			u16PsTime_MinuteOfDay = u8PsTime_Hour * 60 + u8PsTime_Minute;
		}
		else if (u8PEAKSHIFT_DATA_INDEX == 29)
		{
			/* 29 for u8PsTime_DayOfWeek and u8PsTime_Second update */
			i=(unsigned char)u16PEAKSHIFT_DATA;

			if (i>6)
			{
				i=6;
			}

			u8PsTime_DayOfWeek = i;
			u8PsTime_Second = u16PEAKSHIFT_DATA >> 8;
			CLEAR_MASK(u8PsTime_Status,PS_DisableTimeOfDay);
			Hook_HostSyncRTCTime();
		}
		else if (u8PEAKSHIFT_DATA_INDEX == 30)
		{
			/* 30 for GlobalEnable update */
			/* Bit0 for GlobalEnable */
			if (u16PEAKSHIFT_DATA & 0x0001)
			{
				SET_MASK(u8PsTime_Status,PS_GlobalEnable);
			}
			else
			{
				/* Disable PeakShift Function */
				CLEAR_MASK(u8PsTime_Status,PS_GlobalEnable);
			}

			if (IS_MASK_CLEAR(u8PsTime_Status,PS_GlobalEnable))
			{
				/* clear all data to FF */
				InitPeakShiftData();
			}
		}
		else if (u8PEAKSHIFT_DATA_INDEX == 31)
		{
			/* 31 for bPsTime Battery Capacity Limit update */
			u8PsTime_BatCapLimit = (unsigned char) u16PEAKSHIFT_DATA;
		}
	}
	else
	{
		/* Index+128 for read back */
		if (u8PEAKSHIFT_DATA_INDEX < (128+28))
		{
			/* 128~(128+27) for read one week setting */
			u16PEAKSHIFT_DATA = u16PeakShift_Data[(u8PEAKSHIFT_DATA_INDEX-128)];
		}
		else if (u8PEAKSHIFT_DATA_INDEX == (28+128))
		{
			/* (128+28) for read u8PsTime_Hour and u8PsTime_Minute update */
			u16PEAKSHIFT_DATA = (u8PsTime_Hour << 8) | u8PsTime_Minute;
		}
		else if (u8PEAKSHIFT_DATA_INDEX == (29+128))
		{
			/* (128+29) for read u8PsTime_DayOfWeek and u8PsTime_Second update */
			u16PEAKSHIFT_DATA = u8PsTime_DayOfWeek;
		}
		else if (u8PEAKSHIFT_DATA_INDEX == (30+128))
		{
			/* (128+30) for read GlobalEnable update */
			u16PEAKSHIFT_DATA = u8PsTime_Status;
		}
		else if (u8PEAKSHIFT_DATA_INDEX == (31+128))
		{
			/* (128+31) for read u8PsTime_BatCapLimit update */
			u16PEAKSHIFT_DATA = u8PsTime_BatCapLimit;
		}
		else if (u8PEAKSHIFT_DATA_INDEX == 0xFF)
		{
			/* 0xFF for stop EcTime update */
			SET_MASK(u8PsTime_Status,PS_DisableTimeOfDay);
		}
	}
}


/****************************************************************************
 * UpdateTimeOfDay:
 ****************************************************************************/
/*
void UpdateTimeOfDay(unsigned Interval)
{
   // Exit if time is being set via ECRAM commands
   if (IS_MASK_SET(u8PsTime_Status,PS_DisableTimeOfDay))
       return;

   //
   // Update the EC's software "real-time clock".
   //
   u8PsTime_Second += Interval;                  // Update Seconds with interval since last updated
   if (u8PsTime_Second >= 60)                    // If not crossing minute boundary, exit
   {
       u8PsTime_Second -= 60;                    // Subtract 1-minute from Seconds
       u16PsTime_MinuteOfDay++;                   // Increment minute of the day (0 to 1439)
       if (++u8PsTime_Minute >= 60)              // Increment minute of the hour and test if over
       {
           u8PsTime_Minute = 0;                  // Start new hour at minute 0
           if (++u8PsTime_Hour >= 24)            // Increment hour of day and test if over
           {
               u8PsTime_Hour = 0;                // Start new day at hour 0
               u16PsTime_MinuteOfDay = 0;         // Start minute of day at 0
               if (++u8PsTime_DayOfWeek >= 7)    // Increment day and test if over 1 week
                   u8PsTime_DayOfWeek = 0;       // If over 6 days, start a new week at day 0
           }
       }
   }
}//UpdateTimeOfDay
*/

UINT8 CheckPeakShiftBatLow(void)
{
	if (IS_MASK_CLEAR(u8BAT1_MISC3,bat1_valid) || (u8PsTime_BatCapLimit == 0xFF))
	{
		return TRUE;
	}

	return (u8BAT1_RSOC <= u8PsTime_BatCapLimit);
}


/*
 * GetPeakShiftState:
 */
void GetPeakShiftState(void)
{
	UINT8 u8_pstime_active;

	if (IS_MASK_CLEAR(u8PsTime_Status,PS_GlobalEnable))
	{
		CLEAR_MASK(u8PsTime_Status,PS_DisableAdapter);
		CLEAR_MASK(u8PsTime_Status,PS_DisableCharging);
	}
	else /* Feature is enabled so check if crossed a start/end time and set status */
	{
		/* Correct day of week */
		if (u8PsTime_DayOfWeek>6)
		{
			u8PsTime_DayOfWeek=6;
		}

		/*
		 * If time is within the Peak Shift start and end times,
		 * set AC adapter state bit to indicate adapter should be inhibited.
		 */
		u8_pstime_active = ((u16PeakShift_Data[4*u8PsTime_DayOfWeek+StartPeak] != 0xFFFF)
							&&((u16PsTime_MinuteOfDay >= PeakShift_Day[u8PsTime_DayOfWeek].u16PeakShit_Start)
							   &&(u16PsTime_MinuteOfDay <  PeakShift_Day[u8PsTime_DayOfWeek].u16PeakShit_End)));

		/*
		 * If current time is within Peak Shift bounds and battery level is not
		 * below the threshold, indicate adapter should be disabled.
		 */
		if (u8_pstime_active && !CheckPeakShiftBatLow())
		{
			SET_MASK(u8PsTime_Status,PS_DisableAdapter);
		}
		else
		{
			CLEAR_MASK(u8PsTime_Status,PS_DisableAdapter);
		}

		/*
		 * If time is within the Peak Shift Battery Charge or not between Battery
		 * Shift start and end times, set the Battery Charge inihibit bit.
		 */
		if (u8_pstime_active
				|| ((u16PeakShift_Data[4*u8PsTime_DayOfWeek+StartCharge] != 0xFFFF)
					&& ((u16PsTime_MinuteOfDay <  PeakShift_Day[u8PsTime_DayOfWeek].u16Charge_Start)
						|| (u16PsTime_MinuteOfDay >= PeakShift_Day[u8PsTime_DayOfWeek].u16Charge_End))))
		{
			SET_MASK(u8PsTime_Status,PS_DisableCharging);
		}
		else
		{
			CLEAR_MASK(u8PsTime_Status,PS_DisableCharging);
		}
	}
}

void SynchronizePeakShiftTime(void)
{
	if (IS_MASK_SET(u8PsTime_Status,PS_sync_time_event)
			&& IS_MASK_SET(u8SYS_MISC1,acpi_os)
			&& SystemIsS0)
	{
		CLEAR_MASK(u8PsTime_Status,PS_sync_time_event);
		SET_MASK(u8RTC_Misc, EC_RTC_QEventUpdate);
		ECQEvent(Q_UPDATE_RTC, SCIMODE_NORMAL);
	}
}

