/**
 * @file
 * @copyright Copyright (c) Quanta Computer Inc. All rights reserved.
 * @brief OEM keyboard C code files for accessing I/O expander.
 *
 * This file provides the implementation for interfacing with the OEM keyboard
 * via an I/O expander. It includes functions and definitions required to
 * initialize, configure, and communicate with the I/O expander hardware,
 * enabling keyboard matrix scanning and key event processing.
 *
 * The code is designed specifically for Quanta OEM keyboards and may include
 * proprietary protocols or hardware-specific operations. Ensure that usage
 * complies with Quanta's licensing and distribution policies.
 */

/* Include all header file */
#include "..\include.h"
#include "oem_include.h"

/**
 * @brief Handles key release events for modifier and function keys
 *
 * This function processes break events (key release) for various modifier keys
 * including Control, Shift, Alt, and Function keys. It updates the scanner state
 * and system control key flags accordingly.
 *
 * This function is use to fix not release key before enter AMD Modern Standby to
 * clear control key to fix hotkey fail when system resume from S3/Modern Standby.
 *
 * @param table_entry The key identifier from the keyboard scan table
 * @param event The key event type (checked for BREAK_EVENT)
 *
 * @note The function only processes BREAK_EVENT (key release) events
 * @note Left/Right Control keys clear both their respective CTRL and ALT flags
 * @note Scanner state and system control key flags are updated atomically
 *
 * @warning There is duplicate code for LCtl_Key and RCtl_Key handling
 */
void SkipKeyCheck(UINT8 table_entry, UINT8 event)
{
#ifdef AMD_MODERN_STANDBY_S3

	if (event == BREAK_EVENT)
	{
		switch (table_entry)
		{
		case LAlt_Key:
			temp_scanner_state.byte &= ~LAlt;
			CLEAR_MASK(u8Sys_Ctrl_Key,LALT_MAKE);
			break;

		case RAlt_Key:
			temp_scanner_state.byte &= ~RAlt;
			CLEAR_MASK(u8Sys_Ctrl_Key,RALT_MAKE);
			break;

		case Left_Shift_key:
			temp_scanner_state.byte &= ~LShift;
			CLEAR_MASK(u8Sys_Ctrl_Key,LSHIFT_MAKE);
			break;

		case Right_Shift_key:
			temp_scanner_state.byte &= ~RShift;
			CLEAR_MASK(u8Sys_Ctrl_Key,RSHIFT_MAKE);
			break;

		case LCtl_Key:
			temp_scanner_state.byte &= ~LCtrl;
			CLEAR_MASK(u8Sys_Ctrl_Key,LCTL_MAKE);
			break;

		case RCtl_Key:
			temp_scanner_state.byte &= ~RCtrl;
			CLEAR_MASK(u8Sys_Ctrl_Key,RCTL_MAKE);
			break;

		case Fn_Key:
			temp_scanner_state.byte &= ~FN;
			break;

		default:
			break;
		}

		Scanner_State = temp_scanner_state.byte;
	}

#endif
}

/**
 * @brief Determines whether to skip sending a key event to the host based on various system and keyboard states.
 *
 * This function checks multiple conditions such as system power state, sensor status, BIOS command, lid status,
 * and special key combinations to decide if a key event (make or break) should be suppressed (returns 0xFF)
 * or allowed (returns 0).
 *
 * Special handling is included for:
 *   - Disabling keyboard input based on sensor or system state.
 *   - Managing Fn+Right Shift and Windows key lock scenarios.
 *   - Handling Narrator and Action Key modes for accessibility.
 *   - Updating Windows key status (if HP_ACTION_KEY is defined).
 *
 * @param table_entry The key code or table entry representing the key event.
 * @param event The type of key event (MAKE_EVENT or BREAK_EVENT).
 * @return BYTE Returns 0xFF to skip sending the key event, or 0 to allow it.
 */
BYTE OEM_Hook_Skip_Send_Key(BYTE table_entry, BYTE event)
{
	if (IS_MASK_SET(u8KBTP_MISC2, kb_disable_by_sensor) && (event != BREAK_EVENT))
	{
		SkipKeyCheck(table_entry, event);
		return 0xFF;
	}

	if (SystemNotS0)
	{
#ifdef AMD_MODERN_STANDBY_S3

		if (IS_MASK_SET(u8SYS_WAKE_SOURCE,kbd_wake))
		{
			if (event == MAKE_EVENT)
			{
				if (!u8KB_Wake_entry)
				{
					u8KB_Wake_entry = table_entry;
				}
				else if ((u8KB_Wake_entry == K_KEY_MUTE)||(u8KB_Wake_entry == K_KEY_VOLUME_DOWN)||(u8KB_Wake_entry == K_KEY_VOLUME_UP))
				{
					u8KB_Wake_entry = table_entry;
				}
			}
		}

#endif
		SkipKeyCheck(table_entry, event);
		return 0xFF;
	}

	if (u8KB_S3_On_Time != 0)
	{
		/* wait 3 sec for OS ready to recieve key code */
#ifdef AMD_MODERN_STANDBY_S3
		if ((u8KB_Wake_entry == K_KEY_MUTE)||(u8KB_Wake_entry == K_KEY_VOLUME_DOWN)||(u8KB_Wake_entry == K_KEY_VOLUME_UP))
		{
			u8KB_Wake_entry = table_entry;
		}

#endif
		SkipKeyCheck(table_entry, event);
		return 0xFF;
	}

	if (u8BIOS_CMD == 0x5E)
	{
		SkipKeyCheck(table_entry, event);
		return 0xFF;
	}

	/*
	 * Pressed key -> LID close already -> key released -> Lid open  ==> EC action is
	 * just let break key send out. when no any key is pressed, then seal keyboard(do not send make/break both)
	 */
	if (IS_MASK_SET(u8EVENT_STATUS, evt_lid) && (event != BREAK_EVENT))
	{
		SkipKeyCheck(table_entry, event);
		return 0xFF;
	}

	/* For shift stick issue */
	if (table_entry == Right_Shift_key)
	{
		if (event == MAKE_EVENT)
		{
			if ((FnStickKey || temp_scanner_state.field.tFN))
			{
				FnRShiftFlg = 1;
			}
			else
			{
				FnRShiftFlg = 0;
			}
		}
	}

	/* For Fn+F12 win key disable */
	if (IS_MASK_SET(u8POWER_FLAG3, win_key_lock)
			&& !(IS_MASK_CLEAR(u8SYS_MISC1, acpi_os) && IS_MASK_SET(u8BIOS_OPTION_MODE, uefi_F2_HP_diag)))
	{
		/*
		 * From HP customer issue, the win key no function in windows and HP F2
		 * Diag. The HP new require , disable winkey lock in HP F2 Diag.
		 */
		if (table_entry == LWin_Key)
		{
			SkipKeyCheck(table_entry, event);
			return 0xFF;
		}
	}

	/* For Narrator */
	if (ActionMode_AnyHotkeyMake == 0x01)					/* Make */
	{
		if ((table_entry < 0xAD) || (table_entry > 0xB8))	/* Not F1 ~ F12 */
		{
			if (Action_Key_Delay_BreakWin != 0x00)
			{
				Action_Key_Delay_BreakWin = 0x00;
				e0_prefix_code(0x1F, BREAK_EVENT);			/* win key */
			}
		}
	}
	else													/* Break */
	{
		if (Action_Key_Delay_BreakWin != 0x00)
		{
			if (event == MAKE_EVENT)
			{
				if (table_entry != Display_Switch_Key)
				{
					Action_Key_Delay_BreakWin = 0x00;
					e0_prefix_code(0x1F, BREAK_EVENT);		/* win key */
				}
			}
		}
	}

#ifdef HP_ACTION_KEY

	if (table_entry == LWin_Key || table_entry == RWin_Key)	/* Left/Right win key */
	{
		if (event == MAKE_EVENT)
		{
			WindowsKey = 1;
		}
		else if (event == BREAK_EVENT)
		{
			WindowsKey = 0;
		}
	}

#endif
	return 0;
}

/**
 * @brief Determines whether to skip processing a keyboard scan event based on system state.
 *
 * This function checks specific system conditions (such as keyboard disablement by sensor or lid/tablet mode)
 * and returns a flag indicating whether the keyboard scan event should be skipped.
 *
 * @param event The keyboard event code to evaluate.
 * @return BYTE Returns 0xFF if the scan should be skipped, 0x00 otherwise.
 */
BYTE OEM_Hook_Skip_Scan(BYTE event)
{
	//OEM_IN_KERNAL
	if (IS_MASK_SET(u8KBTP_MISC2, kb_disable_by_sensor)&&(event!=BREAK_EVENT))
	{
		return (0xFF);
	}
	else if (Read_LID_TABLET())
	{
		return (0xFF);
	}
	else
	{
		return (0x00);
	}

	//OEM_IN_KERNAL
	return 0xff;
}

/**
 * @brief Checks if the keyscan buffer has enough space for new entries.
 *
 * This function calculates the number of pending (used) entries in the keyscan buffer
 * by comparing the buffer's head and tail indices. It then determines if there is
 * enough free space (more than 11 entries) available in the buffer.
 *
 * @return UINT8 Returns 0x01 if there is enough space (more than 11 entries free),
 *               otherwise returns 0x00.
 */
UINT8 check_keyscan_buffer_enough(void)
{
	UINT8 pending_size = 0;
	UINT8 result;
	result = 0x00;

	if (scan.kbf_head > scan.kbf_tail)
	{
		pending_size = (scan.kbf_tail + KBF_SIZE) - scan.kbf_head;
	}
	else
	{
		pending_size = scan.kbf_tail - scan.kbf_head;
	}

	if ((KBF_SIZE-pending_size) > 11)
	{
		result = 0x01;
	}

	return (result);
}

/**
 * @brief Enables the keyboard by decrementing the S3-on timer if the system is in S0 state.
 *
 * This function checks if the system is currently in the S0 power state. If so, and if the
 * keyboard S3-on timer (`u8KB_S3_On_Time`) is not zero, it decrements the timer by one.
 * This may be used to control how long the keyboard remains enabled after a specific event.
 *
 * @note The function references `SystemIsS0` to determine the power state and modifies
 *       the global variable `u8KB_S3_On_Time`.
 *
 * @todo Check the interaction with `service_scan()` as indicated by the comment.
 */
void EnableKeyboard(void)		// [CHECKED] NEED TO CHECK service_scan()
{
	if (SystemIsS0)
	{
		if (u8KB_S3_On_Time != 0x00)
		{
			u8KB_S3_On_Time--;
#ifdef AMD_MODERN_STANDBY_S3

			if ((!u8KB_S3_On_Time)&&u8KB_Wake_entry)
			{
				if (K_KEY_FN == u8KB_Wake_entry)
				{
					// simple_code(0x65, MAKE_EVENT);            // undefine key make code
					// simple_code(0x65, BREAK_EVENT);           // undefine key break code
				}
				else
				{
					Send_Key(u8KB_Wake_entry, MAKE_EVENT);
					Send_Key(u8KB_Wake_entry, BREAK_EVENT);
				}

				u8KB_Wake_entry = 0x00;
			}

#endif
		}
	}
}

#if (EXTEND_KEYBOARD_FROM_GPIO)

#define Read_IOKey0()		0		// if use move to gpio.h


//KB_DEBUOUNCE_TEST
//timer base 1ms
#define IOdebounce	9	//ms
/**
 * @brief Performs software debounce filtering for IO keys.
 *
 * This function checks the status of each key (up to 8 keys) and applies a debounce
 * algorithm to filter out spurious transitions due to mechanical switch bounce.
 * It compares the current key reading (`u8IO_KeyRdTemp`) with the stable value (`u8IO_KeyRd`).
 * If a difference is detected, a counter (`IO_DebounceCnt[i]`) is incremented.
 * When the counter exceeds the debounce threshold (`IOdebounce`), the key state is updated,
 * the counter is reset, and a service flag (`F_Service_KEY`) is set to indicate a valid key event.
 * If the key state matches the stable value, the counter is reset.
 *
 * Global variables used:
 * - u8IO_KeyRdTemp: Temporary key input states.
 * - u8IO_KeyRd: Debounced (stable) key input states.
 * - IO_DebounceCnt[]: Array of debounce counters for each key.
 * - IOdebounce: Debounce threshold value.
 * - F_Service_KEY: Flag set when a valid key event is detected.
 *
 */
void IOKey_SwDebounce(void)
{
	UINT8 i;

	for (i = 0 ; i < 8 ; i++)
	{
		if (IS_MASK_SET(u8IO_KeyRdTemp,BIT(i)) != IS_MASK_SET(u8IO_KeyRd,BIT(i)))
		{
			IO_DebounceCnt[i]++;

			if (IO_DebounceCnt[i] >= IOdebounce)
			{
				F_Service_KEY = 1;
				IO_DebounceCnt[i] = 0;
				CLEAR_MASK(u8IO_KeyRd, BIT(i));

				if (IS_MASK_SET(u8IO_KeyRdTemp, BIT(i)))
				{
					SET_MASK(u8IO_KeyRd, BIT(i));
				}
			}
		}
		else
		{
			IO_DebounceCnt[i] = 0;
		}
	}
}


/**
 * @brief Handles the service routine for IO key events.
 *
 * This function checks the power sequence flag to determine if the system is powered on.
 * If the system is not powered on, it sets the IO key read variables to default values and returns.
 * Otherwise, it performs software debounce on the IO key, resets the temporary key read variable,
 * and checks the state of IOKey0. If IOKey0 is active, it clears the corresponding bit in the temporary variable.
 *
 * Note: Some code related to shutter camera support is commented out.
 */
void IOKey_Service(void)
{
	if (IS_MASK_CLEAR(u8PowerSeq_Flag, PCH_Power_On))
	{
		u8IO_KeyRd = 0xFF;
		u8IO_KeyRdTemp = u8IO_KeyRd;
		return;
	}

	IOKey_SwDebounce();
	u8IO_KeyRdTemp = 0xff;

	if (Read_IOKey0())
	{
		CLEAR_MASK(u8IO_KeyRdTemp, BIT0);
		//#if (SUPPORT_ENE_SHUTTERCAM)
		//
		//		if (xEC_HostCSFlg)
		//		{
		//			SET_MASK(ShutterCtrl,CamKeep);
		//		}
		//#endif
	}
}

#endif





