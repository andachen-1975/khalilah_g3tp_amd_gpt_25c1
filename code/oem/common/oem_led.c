/*
 * TITLE: OEM_LED.C - process led function code
 *
 * Copyright (c) 2023- , Quanta Computer Inc. All Rights Reserved.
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
#define DEBUG_EC_LED		FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_LED)
	#define ECLED_RamDebug(x)	RamDebug(x)
#else
	#define ECLED_RamDebug(x)   {}
#endif

/*
 * FUNCTION:   OEM_Write_Leds
 *
 * Write to SCROLL LOCK, NUM LOCK, CAPS LOCK, and any custom LEDs (including
 * an "Fn" key LED).
 *
 * Input: data (LED_ON bit) = Data to write to the LEDs
 *         bit 0 - SCROLL, Scroll Lock
 *         bit 1 - NUM,    Num Lock
 *         bit 2 - CAPS,   Caps Lock
 *         bit 3 - OVL,    Fn LED
 *         bit 4 - LED4,   Undefined
 *         bit 5 - LED5,   Undefined
 *         bit 6 - LED6,   Undefined
 *         bit 7 - LED7,   Undefined
 *
 * Updates Led_Data variable and calls send_leds if appropriate.
 */
/**
 * @brief Writes the LED states based on the provided data byte.
 *
 * This function sets the state of various LEDs according to the bits in the input data_byte.
 * If the factory LED test mode is active (checked via IS_MASK_SET(u8FACTORY_LED_TEST1, factory_led_mode)),
 * the function returns immediately and does not modify any LED states.
 *
 * - Updates the global Led_Data variable with the input data_byte.
 * - Controls the NUM LED: Turns it ON if BIT1 is set in data_byte, otherwise turns it OFF.
 * - If the battery ship mode step is Bat_Ship_mode_Stop:
 *   - Controls the CAP LED: Turns it ON if BIT2 is set in data_byte, otherwise turns it OFF.
 *
 * @param data_byte The byte whose bits determine the state of the LEDs.
 */
void OEM_Write_Leds(UINT8 data_byte)
{
	if (IS_MASK_SET(u8FACTORY_LED_TEST1,factory_led_mode))
	{
		return;
	}

	Led_Data = data_byte;

	if (data_byte & BIT1)
	{
		NUMLED_ON();
	}
	else
	{
		NUMLED_OFF();
	}

	if (u8BAT1_SHIP_MODE_STEP == Bat_Ship_mode_Stop)
	{
		if (data_byte & BIT2)
		{
			CAPLED_ON();
		}
		else
		{
			CAPLED_OFF();
		}
	}
}

/*
 * LED pattern
 */
#define  BATLED_LEN     8
#define  PWRLED_LEN     6

const UINT16 BattLEDPattern[]=
{
	/*
	 *  0:BAT_OUT               1:BAT_CHG		2:BAT_DSG               3:BAT_FUL
	 *  4:BAT_LOW               5:BAT_FAIL  	6:POWER_ON_BAT_LOW      7:S3
	 *----------------------------------------------------------------------------- */
	// 	0 out   1 chg   2dischg 3 full  4 low   5 fail  6 low   7 LTemp	index
	0x0000, 0xFFFF, 0x0000, 0x0000, 0x3333, 0x5555, 0x0000, 0x01C7, /* Amber (Battery LED1) */
	0xFFFF, 0x0000, 0x0000, 0xFFFF, 0x0000, 0x0000, 0x0000, 0x0000, /* White (Battery LED2), Same as AC LED remove blink AC LED in S3 */
	// 	0 out    1 chg  2dischg 3full   4 low   5 fail  6 low    7 s3
	//  0x0000, 0xFFFF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, /* Battery LED1 */
	//  0xFFFF, 0x0000, 0x0000, 0xFFFF, 0x3333, 0x5555, 0x0000, 0x0000, /* Battery LED2, Same as AC LED remove blink AC LED in S3 */
};

const UINT16 PowerLEDPattern[]=
{
	/*
	 * 	S0     	S3     	S4      S5    	index4  index5
	 */
	0xFFFF, 0x3333, 0x0000, 0x0000, 0x0000, 0x0000,     /*  Power LED1 */
	0xFFFF, 0x3333, 0x0000, 0x0000, 0x0000, 0x0000,     /*  Power LED2 */
};

/**
 * @brief Controls the behavior of the power LED based on system power state.
 *
 * This function determines the current system power state (S0, S3, S4, S5, DS5, or EC watchdog reset)
 * and sets the power LED pattern accordingly. It also handles special cases such as when the lid is closed
 * (if SUPER_KB_SUPPORT is enabled). The LED pattern is selected from the PowerLEDPattern array and is
 * controlled by a flashing timer (u16PWR_LED_Flash_Time). The function updates the LED state by turning
 * it on or off based on the selected pattern and timer.
 *
 * Global Variables Used:
 * - u8PWR_LED_Index: Index for selecting the LED pattern.
 * - u8SKIP_LED_GPIO: Flag to skip LED GPIO control.
 * - u16PWR_LED_Flash_Time: Timer used for LED flashing.
 * - u8System_Pwr_State: Current system power state.
 * - PowerLEDPattern[]: Array containing LED patterns for different states.
 * - SystemIsS3, SystemIsS4, SystemIsS5, SystemIsDS5: Flags indicating system power states.
 * - SYSTEM_EC_WDTRST: Constant for EC watchdog reset state.
 * - u8EVENT_STATUS, evt_lid: Used to check if the lid is closed (when SUPER_KB_SUPPORT is enabled).
 *
 * Side Effects:
 * - May turn the power LED on or off depending on the current system state and pattern.
 */
void ProcessPowerLed(void)		// [CHECKED]
{
	/* Power LED control method */
	u8PWR_LED_Index = 0;			/* pre-set S0 */
	u8SKIP_LED_GPIO = 0;
	u16PWR_LED_Flash_Time <<= 1;

	if (u16PWR_LED_Flash_Time == 0)
	{
		u16PWR_LED_Flash_Time = 0x0001;
	}

	if ((SystemIsS5 || SystemIsDS5) || (u8System_Pwr_State == SYSTEM_EC_WDTRST))	/* pre-set S5 */
	{
		u8PWR_LED_Index = 3;
	}

	if (SystemIsS4) 				/* pre-set S4 */
	{
		u8PWR_LED_Index = 2;
	}

	if (SystemIsS3)					/* pre-set S3 */
	{
		u8PWR_LED_Index = 3;
	}

#if (SUPER_KB_SUPPORT)

	if (IS_MASK_SET(u8EVENT_STATUS, evt_lid))
	{
		/* check if LID is close!! */
		u8PWR_LED_Index = 3;
	}

#endif

	if (!u8SKIP_LED_GPIO)
	{
		if (PowerLEDPattern[u8PWR_LED_Index] & u16PWR_LED_Flash_Time)
		{
			/* setup power LED */
			PWRLED1_ON();
		}
		else
		{
			PWRLED1_OFF();
		}

		if (PowerLEDPattern[PWRLED_LEN + u8PWR_LED_Index] & u16PWR_LED_Flash_Time)
		{
			//PWRLED2_ON();
		}
		else
		{
			//PWRLED2_OFF();
		}
	}
}

/**
 * @brief Controls the battery LED behavior based on system and battery status.
 *
 * This function manages the battery LED indication logic, including charging, fully charged,
 * low battery, battery-only mode, and error states. It checks various system and battery flags
 * to determine the appropriate LED pattern and updates the LED state accordingly.
 *
 * The function handles special cases such as HP battery care support, battery alert messages,
 * and Type-C PD support. It also manages LED flashing patterns and ensures correct LED behavior
 * during different power states (e.g., S4, S5, DS5).
 *
 * Key behaviors:
 * - Returns immediately if ship LED mode is active.
 * - Determines LED pattern based on AC adapter presence, battery charge status, and error conditions.
 * - Handles flashing timing and pattern selection for the battery and AC LEDs.
 * - Resets low battery LED timer when not in low battery indication mode.
 * - Supports additional features via conditional compilation (e.g., HP_BAT_CARE_SUPPORT, HP_BLT_SUPPORT, TYPEC_PD_SUPPORT).
 *
 * Note: Relies on several global variables and macros for system state, battery status, and LED control.
 */
void ProcessBatteryLed(void)		// [CHECKED]
{
	/*
	 *	Battery LED control method
	 */
	if (u8SHIP_LED_Mode)
	{
		return;
	}

	u8BAT_LED_Index = 0x00;						/* pre-set battery out */
	u16BAT_LED_Flash_Time <<= 1;

	if (u16BAT_LED_Flash_Time == 0)
	{
		u16BAT_LED_Flash_Time = 0x0001;
	}

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin) && !CheckSystemAdpTooSmall())
	{
		/* AC adapter plug in */
#if (HP_BAT_CARE_SUPPORT)
		if ((IS_MASK_SET(u8BAT1_STA_L, sta_fully_charge) || IS_MASK_SET(u8HP_Sys_Flag, HP_FullyCharged))
				&& IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
#else
		if (IS_MASK_SET(u8BAT1_STA_L, sta_fully_charge) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
#endif /* (HP_BAT_CARE_SUPPORT) */
		{
			u8BAT_LED_Index = 0x03;				/* Battery is Fully charge */
		}
		else if (IS_MASK_SET(u8BAT1_CHARGE_STATUS, bat_incharge))
		{
			u8BAT_LED_Index = 0x01;				/* Battery in charge */
		}
		else if ((u8BSHP_WaitFinish != 0) || (u8BAT1_Data_Ready_Time != 0))
		{
			u8BAT_LED_Index = 0x01;				/* battery wait for data ready from Shipmode. */
		}
	}
	else
	{
		/* Battery only */
		if (u8BAT_LOW_LED_Time != 0x00)
		{
			u8BAT_LED_Index = 0x06;
		}
		else
		{
			if (IS_MASK_SET(u8BAT1_STATUS, bat_low))
			{
				/* Battery capacity low */
				u8BAT_LED_Index = 0x04;

				/* check if battery capacity is low in power on sequence. */
				if (IS_MASK_CLEAR(u8POWER_FLAG1, power_on))
				{
					/* Battery in discharge */
					u8BAT_LED_Index = 0x02;
				}
			}
			else
			{
#if (HP_BLT_SUPPORT)

				if (IS_MASK_SET(u8BAT1_ALERT_MSG, bat_msg_607))
				{
					u8BAT_LED_Index = 0x07;

					/* check if battery capacity is low in power on sequence. */
					if (IS_MASK_CLEAR(u8POWER_FLAG1, power_on))
					{
						/* Battery in discharge */
						u8BAT_LED_Index = 0x02;
					}
				}
				else
#endif
				{
					/* Battery in discharge */
					u8BAT_LED_Index = 0x02;
				}
			}
		}
	}

	if (IS_MASK_SET(u8BAT1_STATUS, bat_destroy))
	{
		/* Battery in destroy */
		u8BAT_LED_Index = 0x05;
	}

#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & TI_PD))

	if (System_Pd_type == TI_PD)
	{
		if (u8PDSwitch_LED_DelayTimer != 0)
		{
			return;
		}
	}

#endif

	if (u8BAT_LED_Index != 0x06)
	{
		u8BAT_LOW_LED_Time = 0x00;

		if (BattLEDPattern[u8BAT_LED_Index] & u16BAT_LED_Flash_Time)
		{
			BATLED1_ON();
			ECLED_RamDebug(0x01);
		}
		else
		{
			BATLED1_OFF();
			ECLED_RamDebug(0x02);
		}

		if (BattLEDPattern[BATLED_LEN + u8BAT_LED_Index] & u16BAT_LED_Flash_Time)
		{
			if ((SystemIsS4 || SystemIsS5 || SystemIsDS5) && (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin)))
			{
				BATLED1_OFF();
				AC_LED_OFF();
			}
			else
			{
				AC_LED_ON();
			}

			ECLED_RamDebug(0x03);
		}
		else
		{
			AC_LED_OFF();
			ECLED_RamDebug(0x04);
		}

#if (HP_BLT_SUPPORT)

		if ((u8BAT_LED_Index == 0x07) && (u16BAT_LED_Flash_Time == 0x0800))
		{
			u16BAT_LED_Flash_Time = 0;
		}

#endif
	}
}

/**
 * @brief Manages the system LED behavior based on various system states.
 *
 * This function controls the system LEDs, including error, ship/storage mode,
 * battery low, power, and battery LEDs. It checks for specific modes and flags
 * to determine which LED processing functions to call. The function also
 * increments a task timer to periodically update the power and battery LEDs.
 *
 * Behavior:
 * - If HP_SYSTEM_ERROR_LED is defined, processes the system error LED.
 * - If ship/storage mode is active, processes the corresponding LED.
 * - Otherwise, handles the battery low wake LED.
 * - If the factory LED test mode is set, exits early.
 * - If HP_CONNECTEDSTANDBY is defined and certain conditions are met, exits early.
 * - Every 5 calls, updates the power and battery LEDs.
 *
 * @note This function should be called periodically to ensure correct LED status.
 */
void SystemLedManager(void)		// [CHECKED] NEED TO CHECK BAT LED WILL TURN ON WHEN BATTERY IS FULLY AND PLUG IN SYSTEM
{
#ifdef HP_SYSTEM_ERROR_LED
	ProcessSystemErrorLED();
#endif

	if (u8SHIP_LED_Mode)
	{
		/* ship/storage mode led */
		ProcessShipStorageModeLED();
	}
	else
	{
		/* battery rsoc < boot_cap blink led function */
		BatteryLowWakeLed();
	}

	if (IS_MASK_SET(u8FACTORY_LED_TEST1, factory_led_mode))
	{
		return;
	}

#ifdef HP_CONNECTEDSTANDBY

	if (SystemIsS0 && u8Cs_Entry_LedOff)
	{
		return;
	}

#endif /* (HP_CONNECTEDSTANDBY) */
	u8LED_Task_Time++;

	if (u8LED_Task_Time >= 5)
	{
		u8LED_Task_Time = 0;
		ProcessPowerLed();
		ProcessBatteryLed();
	}
}

/**
 * @brief Controls the factory LED behavior based on the provided index and current factory LED mode.
 *
 * This function checks if the given Index corresponds to factory test commands (0xC7 or 0xC8).
 * If the factory LED mode is enabled (checked via IS_MASK_SET), it stores the current LED status
 * (if not already stored), saves the LED status, and sets the LED override control.
 * If the factory LED mode is not enabled, it restores the previous LED status and clears the stored value.
 *
 * @param Index The command index to determine the LED control operation.
 */
void Hook_Factory_LED_Control(UINT8 Index)
{
	if ((Index == 0xC7) || (Index == 0xC8))
	{
		if (IS_MASK_SET(u8FACTORY_LED_TEST1, factory_led_mode))
		{
			if (u8FACTORY_LED_Store == 0)
			{
				u8FACTORY_LED_Store = 0x80;
				Hook_Save_LED_status();
			}

			SetLedOverrideCtrl();
		}
		else
		{
			/* restore LED status */
			Hook_Restore_LED_status();
			u8FACTORY_LED_Store = 0;
		}
	}
}

/**
 * @brief Saves the current status of the CAP and keyboard backlight LEDs to u8FACTORY_LED_Store.
 *
 * This function checks the status of the CAP LED and the keyboard backlight LED.
 * If the CAP LED is on, it sets the corresponding bit (0x08) in u8FACTORY_LED_Store.
 * If the keyboard backlight LED is on (as indicated by the kbled_status mask in u8SYSTEM_FLAG1),
 * it sets the corresponding bit (0x10) in u8FACTORY_LED_Store.
 *
 * Dependencies:
 * - GetCAPLedOn(): Function that returns the status of the CAP LED.
 * - u8FACTORY_LED_Store: Variable where the LED status is stored.
 * - u8SYSTEM_FLAG1: Variable containing system flags.
 * - kbled_status: Mask for the keyboard backlight LED status.
 */
void Hook_Save_LED_status(void)
{
	if (GetCAPLedOn())
	{
		/* Cap LED */
		u8FACTORY_LED_Store |= 0x08;
	}

	if (IS_MASK_SET(u8SYSTEM_FLAG1, kbled_status))
	{
		/* Keyboard backlight LED */
		u8FACTORY_LED_Store |= 0x10;
	}
}

/**
 * @brief Restores the status of the CAPS LED based on the current value of Led_Data_CAPS.
 *
 * If Led_Data_CAPS is set, the CAPS LED is turned on by calling CAPLED_ON().
 * Otherwise, the CAPS LED is turned off by calling CAPLED_OFF().
 */
void Hook_Restore_LED_status()
{
	if (Led_Data_CAPS)
	{
		CAPLED_ON();
	}
	else
	{
		CAPLED_OFF();
	}
}

/**
 * @brief Sets the override control for various LEDs based on factory test flags.
 *
 * This function checks the status of specific bits in the factory test variables
 * (u8FACTORY_LED_TEST1 and u8FACTORY_LED_TEST2) to determine which LEDs should be
 * turned on or off. The LEDs controlled include:
 *   - Power LED
 *   - AC LED
 *   - Charger LED
 *   - CAP LED
 *   - Keyboard LED
 *   - Touchpad Disable LED
 *   - Fn-Shift LED
 *   - Number Lock LED
 *
 * The function uses macros (IS_MASK_SET) to check if each LED's corresponding
 * factory test bit is set, and then calls the appropriate macros to turn each
 * LED on or off. Special handling is included for the AC and Charger LEDs to
 * ensure only one is active at a time, and to turn both off if neither is selected.
 *
 * No parameters or return value.
 */
void SetLedOverrideCtrl(void)
{
	/* Power LED */
	if (IS_MASK_SET(u8FACTORY_LED_TEST1, factory_pwrled))
	{
		PWRLED1_ON();
	}
	else
	{
		PWRLED1_OFF();
	}

	/* AC LED */
	if (IS_MASK_SET(u8FACTORY_LED_TEST1, factory_acled))
	{
		AC_LED_ON();
		BATLED1_OFF();
	}

	/* Charger LED */
	if (IS_MASK_SET(u8FACTORY_LED_TEST1, factory_chgled))
	{
		BATLED1_ON();
		AC_LED_OFF();
	}

	/* Charger LED */
	if ((u8FACTORY_LED_TEST1 & 0x06) == 0)
	{
		BATLED1_OFF();
		AC_LED_OFF();
	}

	/* CAP LED */
	if (IS_MASK_SET(u8FACTORY_LED_TEST1, factory_capled))
	{
		CAPLED_ON();
	}
	else
	{
		CAPLED_OFF();
	}

	/* KB LED */
	if (IS_MASK_SET(u8FACTORY_LED_TEST1, factory_kbled))
	{
		KB_LED_ON();
	}
	else
	{
		KB_LED_OFF();
	}

	/* Touchpad Disable LED */
	if (IS_MASK_SET(u8FACTORY_LED_TEST1, factory_tpled))
	{
		TP_LED_ON();
	}
	else
	{
		TP_LED_OFF();
	}

	/* Fn-Shift LED */
	if (IS_MASK_SET(u8FACTORY_LED_TEST1, factory_fnled))
	{
		FNLK_LED_ON();
	}
	else
	{
		FNLK_LED_OFF();
	}

	/* Number Lock LED */
	if (IS_MASK_SET(u8FACTORY_LED_TEST2, factory_numled))
	{
		NUMLED_ON();
	}
	else
	{
		NUMLED_OFF();
	}
}
#if (LIGHTING_CONTROL)
/**
 * @brief Controls the keyboard backlight (KB BL) in factory mode based on the provided index.
 *
 * This function is typically used during factory testing to enable or disable
 * keyboard backlight override control. If the provided index is 0xC9, it checks
 * the status of the factory light LED test flag (u8FACTORY_LIGHT_LED_TEST).
 * If the highest bit (0x80) is set, it enables the keyboard backlight override
 * by calling SetKBBLOverrideCtrl(). Otherwise, it exits the factory four-zone
 * control mode by calling ExitFactoryFourZoneControl().
 *
 * @param Index The index value used to determine the control action. Only 0xC9 is handled.
 */
void Hook_Factory_KB_BL_Control(UINT8 Index)
{
	if (Index == 0xC9)
	{
		if (u8FACTORY_LIGHT_LED_TEST & 0x80)
		{
			SetKBBLOverrideCtrl();
		}
		else
		{
			ExitFactoryFourZoneControl();
		}
	}
}

/*
 * control KB BL (4 zone/Perkey) from factory command
 */
void SetKBBLOverrideCtrl(void)
{
	//if (u8SKU_ID == FourZone_RGB)
	{
		switch (u8FACTORY_LIGHT_LED_TEST)
		{
		case factory_kb_led_red:
			FactoryFourZoneLightingControl(0xFF, 0x00, 0x00);
			break;

		case factory_kb_led_green:
			FactoryFourZoneLightingControl(0x00, 0xFF, 0x00);
			break;

		case factory_kb_led_blue:
			FactoryFourZoneLightingControl(0x00, 0x00, 0xFF);
			break;

		case factory_kb_led_all_off:
			FactoryFourZoneLightingControl(0x00, 0x00, 0x00);
			break;;

		case factory_kb_led_all_on:
			FactoryFourZoneLightingControl(0xFF, 0xFF, 0xFF);
			break;;

		default:
			ExitFactoryFourZoneControl();
			break;
		}
	}
#if (HP_GAMING_EXT_MCU_KEYBOARD)
	//else if (u8SKU_ID == PerKey)
	{
		switch (u8FACTORY_LIGHT_LED_TEST)
		{
		case factory_kb_led_red:
			//MCUKB_backlihgtTestR();
			break;

		case factory_kb_led_green:
			//MCUKB_backlihgtTestG();
			break;

		case factory_kb_led_blue:
			//MCUKB_backlihgtTestB();
			break;

		default:
			//MCUKB_backlihgtTestOFF();
			break;
		}
	}
#endif
}
#endif

const UINT16 StorageModeLEDPattern[]=
{
	/*
	 * 	ON OFF ON   OFF ON OFF     ON OFF ON   OFF   		0FF			OFF
	 */
	0xF83E,     0x0F83,        0xE0F8,     0x0000,  	0x0000,  	0x0000, 	/*  AC LED */
};

/*
 * Process ship / storage mode LED
 */
void ProcessShipStorageModeLED(void)		// [CHECKED]
{
	if (StorageModeLEDPattern[u8SHIP_Index] & u16SHIP_LED_Behavior)
	{
		/* setup AC/CHG LED */
		BATLED1_OFF();
		AC_LED_ON();
		ECLED_RamDebug(0x05);
	}
	else
	{
		BATLED1_OFF();
		AC_LED_OFF();
		ECLED_RamDebug(0x06);
	}

	u16SHIP_LED_Behavior >>= 1;

	if (u16SHIP_LED_Behavior == 0)
	{
		u16SHIP_LED_Behavior = 0x8000;
		u8SHIP_Index++;
	}

	if ((u8SHIP_Index == 4) && (u16SHIP_LED_Behavior == 0x20))
	{
		if (u8SHIP_LED_Mode==1)
		{
			/* Command Fail */
			u8SHIP_Index = 0;
			u16SHIP_LED_Behavior = 0x8000;
		}
		else
		{
			u8SHIP_Index = 1;
			u16SHIP_LED_Behavior = 0x0800;
		}
	}

	u16SHIP_T5min_Time++;

	if (u16SHIP_T5min_Time == 3000)
	{
		/* 300s(5 min) -> 3000*100ms */
		if (u8SHIP_LED_Mode==1)
		{
			/* Fail */
			u8SHIP_T12HR_Time++;

			if (u8SHIP_T12HR_Time == 144)
			{
				ClearShipStorageModeFailStatus();
			}

			u16SHIP_T5min_Time = 0;
		}
		else
		{
			ClearShipStorageModeFailStatus();
		}
	}
}

void FnLock_LED_Control(void)
{
#ifdef SUP_FN_MAJOR_HOTKEY

	if (IS_MASK_CLEAR(u8SYS_MISC1, action_key_en))
	{
		/* Action mode is disable, FN Lock is turn on */
		FNLK_LED_ON();
	}
	else
	{
		FNLK_LED_OFF();
	}

#else

	if (IS_MASK_CLEAR(u8SYS_MISC1, action_key_en))
	{
		/* Action mode is disable, FN Lock is turn off */
		FNLK_LED_OFF();
	}
	else
	{
		FNLK_LED_ON();
	}

#endif
}

/*
 * The function of turning on all LED
 */
void TurnOnAllLED(void)
{
	if (Led_Data & BIT1)
	{
		NUMLED_ON();
	}
	else
	{
		NUMLED_OFF();
	}

	/* Sync. caps lock led from keyboard command */
	if (Led_Data_CAPS)
	{
		CAPLED_ON();
	}
	else
	{
		CAPLED_OFF();
	}

	if (IS_MASK_CLEAR(u8POWER_FLAG3, touchpad_disable))
	{
		TP_LED_OFF();
	}
	else
	{
		TP_LED_ON();
	}

	FnLock_LED_Control();
	LED_DimmingMode_Disable();
	PWRLED1_ON();
#ifdef HP_CONNECTEDSTANDBY

	if (IS_MASK_SET(u8KBLed_Event, CS_Leave_LED))
	{
#ifdef SUP_KB_LED_PWR
		KB_LED_PWR_ON();
#endif
		CLEAR_MASK(u8KBLed_Event, CS_Leave_LED);
	}

#endif
}

/*
 * The function of turning off all LED
 */
void TurnOffAllLED(void)		// [CHECKED]
{
	PWRLED1_OFF();
	NUMLED_OFF();
	CAPLED_OFF();
}

/*
 * Battery low LED pattern
 */
void BatteryLowWakeLed(void)		// [CHECKED]
{
	if (u8BAT_LOW_LED_Time != 0x00)
	{
		if ((u8BAT_LOW_LED_Time % 5) == 0x00)
		{
			AC_LED_ON();
		}
		else
		{
			AC_LED_OFF();
		}

		BATLED1_OFF();
		u8BAT_LOW_LED_Time--;
	}
}

/*
 * System error led behavior in caps lock LED
 */
void ProcessSystemErrorLED(void)		// [CHECKED]
{
#ifdef HP_SYSTEM_ERROR_LED

	if (SystemIsS0)
	{
		if ((u8SYS_ERR_LED != 0x00) && (u8BAT1_SHIP_MODE_STEP == 0) && (u16CPU_Present_Count == 0))
		{
			if (u8SYS_ERR_LED_Time != 0x00)
			{
				RamDebug(0xDD);
				RamDebug(u8SYS_ERR_LED);

				switch (u8SYS_ERR_LED_Step)
				{
				case high_nible_on:
					SystemErrorLED_ON();

					if (u8SYS_ERR_LED_Step_Time == 6)
					{
						u8SYS_ERR_LED_Step_Time = 0;
						u8SYS_ERR_LED_Step = high_nible_off;
					}

					break;

				case high_nible_off:
					SystemErrorLED_OFF();

					if (u8SYS_ERR_LED_Step_Time == 6)
					{
						u8SYS_ERR_LED_Step_Time = 0;
						u8SYS_ERR_LED_Time -= 0x10;

						if (u8SYS_ERR_LED_Time & 0xF0)
						{
							u8SYS_ERR_LED_Step = high_nible_on;
						}
						else
						{
							u8SYS_ERR_LED_Step = interval_time_4;
						}
					}

					break;

				case interval_time_4:
					if (u8SYS_ERR_LED_Step_Time == 4)
					{
						u8SYS_ERR_LED_Step_Time = 0;
						u8SYS_ERR_LED_Step = low_nible_on;
					}

					break;

				case low_nible_on:
					SystemErrorLED_ON();

					if (u8SYS_ERR_LED_Step_Time == 2)
					{
						u8SYS_ERR_LED_Step_Time = 0;
						u8SYS_ERR_LED_Step = low_nible_off;
					}

					break;

				case low_nible_off:
					SystemErrorLED_OFF();

					if (u8SYS_ERR_LED_Step_Time == 2)
					{
						u8SYS_ERR_LED_Step_Time = 0;
						u8SYS_ERR_LED_Time -= 0x01;

						if (u8SYS_ERR_LED_Time & 0x0F)
						{
							u8SYS_ERR_LED_Step = low_nible_on;
						}
						else
						{
							u8SYS_ERR_LED_Step = interval_time_20;
							u8SYS_ERR_LED_Time = u8SYS_ERR_LED;
							u8SYS_ERR_LED_Step_Time = 0;
						}
					}

					break;

				case interval_time_20:
					if (u8SYS_ERR_LED_Step_Time == 20)
					{
						u8SYS_ERR_LED_Step_Time = 0;
						u8SYS_ERR_LED_Step = high_nible_on;
						u8SYS_ERR_LED_Time = u8SYS_ERR_LED;
					}

					break;
				}

				u8SYS_ERR_LED_Step_Time++;
			}
			else
			{
				u8SYS_ERR_LED_Step_Time = 0;
				u8SYS_ERR_LED_Step = high_nible_on;
				u8SYS_ERR_LED_Time = u8SYS_ERR_LED;
			}
		}
	}

#if (PLATFORM_ID == AMD_PLATFORM)

	if ((u16CPU_Present_Count && SystemIsS0) && IS_MASK_CLEAR(u8KBLed_Event,CS_Leave_LED))
#else
	if (u16CPU_Present_Count && SystemIsS0)
#endif
	{
		u16CPU_Present_Count--;

		if (u16CPU_Present_Count == 0)
		{
			u8SYS_ERR_LED_Step = high_nible_on;
			u8SYS_ERR_LED_Step_Time = 0;

			if (u8SYS_ERR_LED == 0)
			{
				u8SYS_ERR_LED = 0x53;
				u8SYS_ERR_LED_Time = u8SYS_ERR_LED;
			}
		}
	}

#endif
}

/*
 * The setting of system error led
 */
void SystemErrorLEDPatternEx(UINT8 pattern)
{
#ifdef HP_SYSTEM_ERROR_LED

	if (pattern<0x80)
	{
		u8SYS_ERR_LED = pattern;    // Set pattern
		u8SYS_ERR_LED_Step = 0x00;  // Reset index

		if (u8SYS_ERR_LED==0x00)
		{
#ifdef HP_SYSTEM_ERROR_CAPSLK_LED

			if (u8BAT1_SHIP_MODE_STEP == 0)
			{
				/* caps lock led from keyboard command */
				if (Led_Data_CAPS)
				{
					CAPLED_ON();
				}
				else
				{
					CAPLED_OFF();
				}
			}

#else
			SystemErrorLED_OFF();
#endif
		}
		else
		{
			SystemErrorLED_OFF();
		}
	}

#endif
}

/*
 * Setup Touchpad status and touchpad disable LED
 */
void SetupTouchpadLed(void)
{
	if (IS_MASK_SET(u8POWER_FLAG3, touchpad_disable))
	{
		TP_DISABLE_ON();
		TP_LED_ON();
	}
	else
	{
		TP_DISABLE_OFF();
		TP_LED_OFF();
	}
}

/*
 * The setting of system error led via 62/66 or 380/381
 * The command is 0x81 and Offset is 0x6A with data
 */
void Hook_6A_SystemErrorLEDPattern(void)
{
#ifdef HP_SYSTEM_ERROR_LED
	//SystemErrorLEDPatternEx(u8SYS_ERR_LED);
#endif
	u16CPU_Present_Count = 0;
	BRAM[61]=0;
	u8BIOS_SerrLED = 1;
}

/*
 * Turn off All LED when system from S0 to Sx
 */
void S0_SXTurnOffLED(void)
{
	TP_LED_OFF();
	CAPLED_OFF();
	NUMLED_OFF();
	FNLK_LED_OFF();
#ifdef HP_SYSTEM_ERROR_LED
	SystemErrorLED_OFF();
#endif

	if (SystemIsS3)
	{
		if (IS_MASK_CLEAR(u8EVENT_STATUS,evt_lid))
		{
			LED_DimmingMode_Enable();
		}
		else
		{
			PWRLED1_GPIO();
		}
	}
	else
	{
		LED_DimmingMode_Disable();
		PWRLED1_GPIO();
	}
}

/*
 * Start power LED dimming
 */
void LED_DimmingMode_Enable(void)
{
	/* Rising 1.5s/Falling 1.5s/OFF 1.5s */
	/* DCR0 = 0x00; */
	GPCRA0 = ALT;
	ZTIER = 0x00;
	/* Max duty cycle select = 0xFF , duty decreasing / increasing step = 4 */
	PWM0LCR1 = 0x3A;
	/* Max / Min delay(remain) time = 1/2 Sec*3 */
	PWM0LCR2 = 0x30;
	/*	PCSSGL = 0xD4; */
	/* Prescaler = 3 */
	/*	C0CPRS = 0x02; */
	/*	CTR = 0xFF;	   */
	PWMPOL = 0x01;
	ZTIER = 0x02;
	/* PWM0 dimming enable!! */
	PWM0LHE = 0x01;
}

/*
 * Stop power LED dimming
 */
void LED_DimmingMode_Disable(void)
{
	if (IS_MASK_CLEAR(PWM0LHE,BIT0))
	{
		return;
	}

	ZTIER = 0x00;
	PWMPOL = 0x00;
	PWM0LHE = 0x00;		// PWM0 dimming disable!!
	PWM0LCR1 = 0x00;
	PWM0LCR2 = 0x00;
	GPCRA0 = OUTPUT;
	/*  PCSSGL = 0xD5; */
	/*	C0CPRS = 0x2D; */
	/*	CTR = 0xC8; */
	ZTIER = 0x02;
}

/*
 * Setup Keyboard LED pwm level
 */
void Set_KBLED_PWM(void)		// [CHECKED]
{
	switch (u8KBLed_Status)
	{
	case KBBL_OFF:
		PWM_KB_LED = PWM_KB_Lv0;
#if (LIGHTING_CONTROL)

		if (u8SKU_ID == FourZone_RGB)
		{
			LedWmiMode4Pattern(0);
		}

#endif
		break;

	case KBBL_FULL:
		PWM_KB_LED = PWM_KB_Lv1;
#if (LIGHTING_CONTROL)

		if (u8SKU_ID == FourZone_RGB)
		{
			LedWmiMode4Pattern(100);
		}

#endif
		break;

	case KBBL_HALF:
		PWM_KB_LED = PWM_KB_Lv2;
#if (LIGHTING_CONTROL)

		if (u8SKU_ID == FourZone_RGB)
		{
			LedWmiMode4Pattern(50);
		}

#endif
		break;
	}
}

/*
 * Initialize keyboard  backlight LED
 */
void InitKBLed(void)
{
	/*
	 * Force Set backlit default off when EC first init!!
	 */
	u8KBLed_Status = KBBL_OFF;
	u8KBLed_Status_Last = KBBL_OFF;
	Set_KBLED_PWM();
#if (HP_GAMING_MODEL)
	u8BIOS_KBLED_TIMEOUT = 0x00;						/* Never */
#else
	u8BIOS_KBLED_TIMEOUT = KeyboardBacklightOffTimer;	/* 30sec */
#endif
}

/*
 * Turn on Keyboard backlight LED
 */
void KB_LED_ON(void)
{
	PWM_KB_LED = PWM_KB_Lv1;
}

/*
 * Turn off Keyboard backlight LED
 */
void KB_LED_OFF(void)
{
	PWM_KB_LED = PWM_KB_Lv0;
}

/*
 * Steup Keyboard backlight LED when status change
 * Specification in 2C18 (2018)
 */
void Restore_2C18_KBLED_Status(void)		// [CHECKED]
{
	if (u8KBLed_Status != u8KBLed_Status_Last)
	{
		/* Restore keyboard backlight status */
		u8KBLed_Status = u8KBLed_Status_Last;
#if (HP_4ZONE_DIAG_WAVE_TEST)

		/* W/A for the animatuoin keep running issue when exit F2 diag KB BL wave test item */
		if ((u8SKU_ID == FourZone_RGB)
				&& (u8KBLed_Status == KBBL_OFF)
				&& IS_MASK_SET(u8BIOS_OPTION_MODE, uefi_F2_HP_diag)
				&& IS_MASK_SET(u8Led4ZoneTestMode, u8Led4ZoneTestMode)
		   )
		{
			/* Clear HP F2 diag wave test lighting effect */
			ClearLEDBuffer();
			ClearHPDiagKBLedTestMode();
		}

#endif
		Set_KBLED_PWM();
	}
}

/*
 * Enter KBLed off mode
 */
void EnterKBLedOffState(void)		// [CHECKED]
{
	if (u8KBLed_Status != KBBL_OFF)
	{
		u8KBLed_Status = KBBL_OFF;
		Set_KBLED_PWM();
	}
}

/*
 * Enter KBLed full on mode
 */
void EnterKBLedFullOnState(void)		// [CHECKED]
{
	if (u8KBLed_Status != KBBL_FULL)
	{
		u8KBLed_Status = KBBL_FULL;
		Set_KBLED_PWM();
	}
}

void Check_2C18_KBLED_Status(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8FACTORY_LED_TEST1, factory_led_mode))
	{
		/* Check if enter Factory test mode!! */
		return;
	}

	if (SystemIsS0)
	{
		if (IS_MASK_CLEAR(u8KBLed_Event, KB_BL_OFF_BY_Lid) && IS_MASK_CLEAR(u8KBLed_Event, CS_Leave_LED))
		{
			/* check if LID is open!! */
			if (IS_MASK_SET(u8SYS_MODEL, oobe_status))
			{
				/* Check if OOBE flag was be set!! */
				EnterKBLedFullOnState();
			}
			else
			{
				if (IS_MASK_CLEAR(u8KBLed_Event, KB_BL_OFF_BY_Timeout)
						&& IS_MASK_CLEAR(u8KBLed_Event, Tablet_Leave_LED)
						&& IS_MASK_CLEAR(u8KBLed_Event, CS_Leave_LED))
				{
					Restore_2C18_KBLED_Status();
				}
				else
				{
					/* check if time out flag/Tablet flag/CS mode flag was be set!! */
					EnterKBLedOffState();
				}
			}
		}
		else
		{
			/* in LID close!! */
			EnterKBLedOffState();
		}
	}
	else
	{
		EnterKBLedOffState();
	}
}

/*
 * chage KB LED status when timeout
 */
void SetKBLedTimeoutState(void)		// [CHECKED]
{
	if (IS_MASK_CLEAR(u8SYS_MODEL, oobe_status))
	{
		if (IS_MASK_CLEAR(u8KBLed_Event, KB_Press)						/* no key assert */
				&& IS_MASK_CLEAR(u8KBLed_Event, TP_work_onoff)			/* no touch pad event */
#ifdef HP_CONNECTEDSTANDBY
				&& IS_MASK_CLEAR(u8KBLed_Event, CS_Leave_LED)			/* no MS turn off keyboard */
#endif
				&& IS_MASK_CLEAR(u8KBLed_Event, Tablet_Leave_LED)		/* no tabletturn off keyboard */
				&& IS_MASK_CLEAR(u8KBLed_Event, KB_BL_OFF_BY_Lid))		/* no lid turn off keyboard */
		{
			if (IS_MASK_CLEAR(u8KBLed_Event, KB_BL_OFF_BY_Timeout))
			{
				/* not meet KBLed timeout */
				u8KBLed_Timer++;

				if (u8KBLed_Timer >= u8BIOS_KBLED_TIMEOUT)
				{
					if (u8BIOS_KBLED_TIMEOUT)
					{
#if (HP_4ZONE_DIAG_WAVE_TEST)

						/* Disable KB BL timeout during F2 diag KB BL wave test item */
						if ((u8SKU_ID == FourZone_RGB)
								&& IS_MASK_SET(u8BIOS_OPTION_MODE, uefi_F2_HP_diag)
								&& IS_MASK_SET(u8Led4ZoneTestMode, u8Led4ZoneTestMode)
						   )
						{
							;
						}
						else
#endif
						{
							SET_MASK(u8KBLed_Event, KB_BL_OFF_BY_Timeout);
						}
					}
					else
					{
						/* if u8BIOS_KBLED_TIMEOUT value is 0.
						 * it's mean backlit need always keep on!!
						 */
						CLEAR_MASK(u8KBLed_Event, KB_BL_OFF_BY_Timeout);
					}
				}
			}
		}
		else
		{
			// clear Timeout flag if other event will be service!!
			CLEAR_MASK(u8KBLed_Event, KB_BL_OFF_BY_Timeout);
			u8KBLed_Timer = 0;
		}
	}
}

/*
 * Get Keyboard Backlight ID
 */
void GetKBBL_SKU_ID(void)
{
	u8SKU_ID = OneZone_White;
#if (LIGHTING_CONTROL)

	if (Read_KBBL_ID() > (1024 - 40))	/* 3V = FourZone RGB */
	{
		u8SKU_ID = FourZone_RGB;
	}
	else if (Read_KBBL_ID() < 40)		/* 0V = OneZone PWM */
	{
		u8SKU_ID = OneZone_White;
	}
	else
	{
		u8SKU_ID = PerKey;				/* (Other) 1.5V = Perkey */
	}

	LED_Init = 0;						/* Start LED Driver IC initial process */
	LED_Driver = 0;
#endif
#if (HP_GAMING_EXT_MCU_KEYBOARD)		// NEED TO CHECK 0430
	Hook_Disable_Hwkey_Scan();
#endif
}

#if (EC_PORT_80H_DEBUG)
#if (EC_PORT_80H_DEBUG_GPIO)
/*
 *
 */
void EC80PortDebugSendByte(UINT8 byte)
{
	UINT8 num, c;
	num = byte;

	for (c = 0; c < 8; c++)
	{
		P80_CLK_LO();

		if (num & 0x01)
		{
			P80_DATA_HI();
		}
		else
		{
			P80_DATA_LO();
		}

		P80_CLK_HI();
		num >>= 1;
	}
}
#endif



//----------------------------------------------------------------------------
// Hook at 5ms loop
//----------------------------------------------------------------------------
void EC80PortDebugShowNumber(void)
{
	if (SystemIsS0)
	{
		if (BRAM[EC_P80_Value] != BRAM[EC_P80_ValueBK])
		{
			BRAM[EC_P80_ValueBK] = BRAM[EC_P80_Value];
#if (EC_PORT_80H_DEBUG_GPIO)
			EC80PortDebugSendByte(BRAM[EC_P80_Value]);
#endif
#if (EC_PORT_80H_DEBUG_MAXIM6958)
			EC80PortDebugSendByte_MAX6958(BRAM[EC_P80_Value]);
#endif
		}
	}
}

//----------------------------------------------------------------------------
//
//----------------------------------------------------------------------------
void EC80PortDebugClearBRAM(void)
{
	BRAM[EC_P80_Value] = 0x00;
	BRAM[EC_P80_Index] = 0x00;
	BRAM[EC_P80_ValueBK] = 0x00;
}
#endif

/*-----------------------------------------------------------------------------
 * End of OEM_LED.C */
