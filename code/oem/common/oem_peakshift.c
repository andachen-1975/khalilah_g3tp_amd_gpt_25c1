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

/**
 * @brief Initializes the peak shift data to default values.
 *
 * This function resets the peak shift schedule for each day of the week by setting
 * all start and end times to 0xFFFF, effectively disabling all peak shift periods.
 * It also clears all status bits, marks that any data sent to the EC has been erased
 * by setting the PS_PowerLoss flag, and sets the battery capacity limit to its default
 * state (0xFF), allowing low battery state by default.
 *
 * Global Variables Modified:
 * - u16PeakShift_Data[]: Peak shift time settings for each day and period.
 * - u8PsTime_Status: Status bits for peak shift timing.
 * - u8PsTime_BatCapLimit: Battery capacity limit for peak shift operation.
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

/**
 * @brief Handles reading and writing of Peak Shift data based on the value of u8PEAKSHIFT_DATA_INDEX.
 *
 * This function manages the Peak Shift feature by interpreting the value of u8PEAKSHIFT_DATA_INDEX
 * to determine whether to write new configuration data or read back existing settings.
 *
 * - For indices 0~27: Writes one week of Peak Shift schedule data.
 * - Index 28: Updates hour and minute for Peak Shift time.
 * - Index 29: Updates day of week and second for Peak Shift time, and synchronizes RTC.
 * - Index 30: Updates the global enable flag for Peak Shift; disables and clears data if not enabled.
 * - Index 31: Updates the battery capacity limit for Peak Shift.
 * - Indices 128~(128+27): Reads back one week of Peak Shift schedule data.
 * - Index (128+28): Reads back hour and minute for Peak Shift time.
 * - Index (128+29): Reads back day of week and second for Peak Shift time.
 * - Index (128+30): Reads back the global enable flag.
 * - Index (128+31): Reads back the battery capacity limit.
 * - Index 0xFF: Disables time-of-day updates for Peak Shift.
 *
 * The function also manages status flags and calls synchronization routines as needed.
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

/**
 * @brief Updates the software real-time clock by a given interval in seconds.
 *
 * This function increments the internal timekeeping variables by the specified interval.
 * It handles the rollover of seconds to minutes, minutes to hours, hours to days, and days to weeks.
 * If the time is currently being set via ECRAM commands (as indicated by the PS_DisableTimeOfDay flag),
 * the function exits without updating the clock.
 *
 * @param Interval The number of seconds to add to the current time.
 *
 * @note
 * - The function maintains the following variables: seconds, minutes, hours, minute of day, and day of week.
 * - When seconds reach or exceed 60, they are rolled over and minutes are incremented.
 * - When minutes reach 60, they are rolled over and hours are incremented.
 * - When hours reach 24, they are rolled over, minute of day is reset, and day of week is incremented.
 * - When day of week reaches 7, it is rolled over to 0.
 */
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

/**
 * @brief Checks if the battery is considered "low" for peak shift operations.
 *
 * This function determines whether the battery is in a low state based on two conditions:
 * 1. If the battery validity mask (`bat1_valid`) is clear in `u8BAT1_MISC3`, or if the battery capacity limit (`u8PsTime_BatCapLimit`) is set to 0xFF (invalid).
 *    - In these cases, the function returns TRUE, indicating the battery is low or the state is indeterminate.
 * 2. Otherwise, it compares the current battery state of charge (`u8BAT1_RSOC`) to the capacity limit (`u8PsTime_BatCapLimit`).
 *    - Returns TRUE if the state of charge is less than or equal to the limit, indicating the battery is low.
 *    - Returns FALSE otherwise.
 *
 * @return TRUE if the battery is low or invalid, FALSE otherwise.
 */
UINT8 CheckPeakShiftBatLow(void)
{
	if (IS_MASK_CLEAR(u8BAT1_MISC3,bat1_valid) || (u8PsTime_BatCapLimit == 0xFF))
	{
		return TRUE;
	}

	return (u8BAT1_RSOC <= u8PsTime_BatCapLimit);
}


/**
 * @brief Updates the Peak Shift state based on current time, day, and battery status.
 *
 * This function manages the Peak Shift feature, which controls AC adapter and battery charging
 * behavior based on configured time intervals and battery thresholds. It checks if the Peak Shift
 * feature is enabled, determines if the current time falls within the configured Peak Shift or
 * Battery Charge intervals for the current day, and sets or clears status bits to enable or
 * inhibit the AC adapter and battery charging accordingly.
 *
 * Behavior:
 * - If Peak Shift is globally disabled, both adapter and charging inhibit bits are cleared.
 * - If enabled:
 *   - Ensures the day of week is within valid range.
 *   - Checks if the current time is within the Peak Shift interval for the day.
 *   - Disables the adapter if within Peak Shift interval and battery is not low.
 *   - Inhibits battery charging if within Peak Shift interval, or if outside the Battery Charge interval.
 *
 * Dependencies:
 * - Uses global variables and macros for status bits, time, and configuration data.
 * - Relies on CheckPeakShiftBatLow() to determine if battery is below threshold.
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

/**
 * @brief Synchronizes the peak shift time with the system RTC.
 *
 * This function checks if a peak shift time synchronization event is pending,
 * the ACPI OS is present, and the system is in S0 state. If all conditions are met,
 * it clears the synchronization event flag, sets the RTC update event, and triggers
 * an EC queue event to update the RTC in normal SCI mode.
 *
 * Preconditions:
 * - `u8PsTime_Status`, `u8SYS_MISC1`, and `SystemIsS0` must be properly initialized.
 * - Macros/functions: IS_MASK_SET, CLEAR_MASK, SET_MASK, ECQEvent must be defined.
 *
 * Side Effects:
 * - Modifies `u8PsTime_Status` and `u8RTC_Misc`.
 * - Triggers an EC queue event to update the RTC.
 */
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

