/*
 ******************************************************************************
 * Copyright (c) Quanta Computer Inc. All Rights Reserved.
 *
 * This file is part of the Quanta RDC Embedded Controller firmware.
 *
 * File: OEM_MCU_KEYBOARD.c
 * Description: MCU Keyboard control and communication routines for Quanta RDC platforms.
 *
 * Unauthorized copying, distribution, or modification of this file,
 * via any medium is strictly prohibited unless otherwise permitted by
 * Quanta Computer Inc. in writing.
 *
 * For license information, please contact Quanta Computer Inc.
 ******************************************************************************
 */
#include "..\include.h"
#include "oem_include.h"

/*
 * Local Parameter Process Definition
 */
#define DEBUG_KBC_MCU		FALSE

/*
 * Depends on parameter definition
 * Goup 0x70-0x7F : MCU Keyboard
 */
#if (DEBUG_KBC_MCU)
	#define KBCMCU_RamDebug(x)	RamDebug(x)
#else
	#define KBCMCU_RamDebug(x)   {}
#endif

#ifdef HP_GAMING_EXT_MCU_KEYBOARD
void MCUKeyboard_FSM_handler(void)
{
	switch (u8MCUKB_FSM)
	{
	case MCUKB_FSM_Idle:
		break;

	case MCUKB_FSM_rd_Status:
		KBWR_DATA[0] = MCUKBCMD_Status_Reg;

		if (I2CCompatibleWrite2Read(MCUKB_SMBusCH, MCUKB_ADDR, 1, KBWR_DATA, 1, KBRD_DATA))
		{
			u8MCUKB_Status = KBRD_DATA[0];

			switch (KBRD_DATA[0])
			{
			case KB_TP_DISABLE :		/* 0x01, Fn + F11 */
				if (SystemIsS0)
				{
					Touchpad_OnOff(MAKE_EVENT);
				}

				break;

			case KB_OMEN_KEY_ENABLE :	/* 0x02, Fn + F2 */
				if (SystemIsS0)
				{
					HotKey_Fn_OMEN(MAKE_EVENT);
				}

				break;

			case KB_WIN_KEY_ENABLE :	/* 0x03, Fn + F10 */
				if (SystemIsS0)
				{
					CLEAR_MASK(u8POWER_FLAG3, win_key_lock);
					WinKeyLock(MAKE_EVENT);
				}

				break;

			case KB_WIN_KEY_DISABLE :	/* 0x13, Fn + F10 */
				if (SystemIsS0)
				{
					SET_MASK(u8POWER_FLAG3, win_key_lock);
					WinKeyLock(MAKE_EVENT);
				}

				break;

			case KB_BIOS_RECOVERY:		/* 0x04, Ctrl + Alt + B */
				/* Move to Hook_Boot_Key() */
				break;

			case KB_STORAGE_MODE :		/* 0x05, hotkey for storage mode */
				if (SystemIsS0)
				{
					u8SHIP_HotKey = 0x03;
				}

				break;

			case KB_BSOD_ENABLE :		/* 0x06, hotkey for BSOD enable */
				if (SystemIsS0)
				{
					PulsePCI_SERR();
				}

				break;

			case KB_BIOS_RECOVERY1 :	/* 0x07, Win + B */
				/* Move to Hook_Boot_Key() */
				break;

			case KB_CMOS_RESET : 		/* 0x08, Win + V */
				/* Move to Hook_Boot_Key() */
				break;

			case KB_IME_UNLOCK :		/* 0x09, Win + L-Arrow + R-Arrow	*/
				/* Move to Hook_Boot_Key() */
				break;

			case KB_PMODE_CHANGE :		/* 0x0B, Fn + F1	*/
				if (SystemIsS0)
				{
					HotKey_Fn_P(MAKE_EVENT);
				}

				break;

			case KB_SHIP_MODE :			/* 0x0C, Ctrl + Alt + Shift + S	*/
				/* BIOS Control */
				break;

			case KB_ESC_PWRSW :			/* 0x0D, ESC + Power Button	*/
			case KB_SYS_INFO :			/* 0x0E, Fn + ESC	*/
			case KB_VOL_MUTE :			/* 0x0F, Fn + F5	*/
				/* Do nothing */
				break;

			case KB_KEY_LIGHT :			/* 0x10, Fn + F9 	*/
				if (SystemIsS0)
				{
					Keyboard_Backlit(MAKE_EVENT);
				}

				break;

			case KB_FN_SPACE :			/* 0x20, Fn + Space	*/
				if (SystemIsS0)
				{
#if (HP_4ZONE_ANIMATION_26C1)
					Keyboard_Effects_Change();
#endif
				}

				break;

			case KB_FN_SHIFT :			/* 0x21, Fn + Shift	*/
				if (SystemIsS0)
				{
					HotKey_Fn_LSHIFT(MAKE_EVENT);
				}

				break;

			case KB_HOTKEY_RELEASE :

				//				if (u8CRISIS_KEY_STATUS != 0)
				//				{
				//					u8CRISIS_KEY_STATUS = 0;
				//				}
				//
				//				if (u8Disable_ME_Hotkey != 0)
				//				{
				//					u8Disable_ME_Hotkey = 0;
				//				}
				if (u8SHIP_HotKey != 0)
				{
					u8SHIP_HotKey = 0;
				}

				break;
			}

			KBCMCU_RamDebug(0x70);
			KBCMCU_RamDebug(KBRD_DATA[0]);
			KBCMCU_RamDebug(u8MCUKB_Status);
			u8MCUKB_FSM = MCUKB_FSM_Idle;
			/* Clear Keyboard Backlight Timeout */
			u8KBLed_Timer = 0;						/* Recovery status after timeout */
			CLEAR_MASK(u8KBLed_Event, KB_BL_OFF_BY_Timeout);
		}

		break;

	case MCUKB_FSM_wr_KeyboardType:

		/* Hanna/Khalilah 26C1 only support US/JP/US2/US3 */
		switch (u8KB_ID)
		{
		case KB_Non_Jap_Keyboard :	/* 0 */
			KBWR_DATA[0] = 0x00;	/* Default US keyboard */
			break;

		case KB_Jap_Keyboard :		/* 2 */
			KBWR_DATA[0] = 0x01;
			break;

		case KB_US2_EMEA_UK :		/* 3 */
			KBWR_DATA[0] = 0x02;
			break;

		case KB_UK2_BRZL :			/* 4 */
			KBWR_DATA[0] = 0x03;
			break;

		case KB_US3_BRZL :			/* 5 */
			KBWR_DATA[0] = 0x04;
			break;

		case KB_US4_LA :			/* 6 */
			KBWR_DATA[0] = 0x05;
			break;

		case KB_US5_Europe :		/* 7 */
			KBWR_DATA[0] = 0x06;
			break;

		case KB_US6_Korea :			/* 8 */
			KBWR_DATA[0] = 0x07;
			break;

		case KB_US7_Brazil :		/* 9 */
			KBWR_DATA[0] = 0x08;
			break;

		default:
			KBWR_DATA[0] = 0x00;	/* Default US keyboard */
			break;
		}

		if (bRWSMBus(MCUKB_SMBusCH, SMbusWB, MCUKB_ADDR, MCUKBCMD_KBID_Reg, KBWR_DATA, 0))
		{
			u8MCUKB_FSM = MCUKB_FSM_rd_KeyboardType;
		}

		break;

	case MCUKB_FSM_rd_KeyboardType:
		if (bRWSMBus(MCUKB_SMBusCH, SMbusRB, MCUKB_ADDR, MCUKBCMD_KBID_Reg, KBRD_DATA, 0))
		{
			if (KBRD_DATA[0] != KBWR_DATA[0])
			{
				u8MCUKB_FSM = MCUKB_FSM_wr_KeyboardType;
			}
			else
			{
				u8MCUKB_FSM = MCUKB_FSM_Idle;
			}
		}

		break;

	case MCUKB_FSM_wr_Control:
		KBWR_DATA[0] = 0x00;

		/* bit 0 - Fn action mode */
		if (IS_MASK_SET(u8SYS_MISC1, action_key_en))
		{
			KBWR_DATA[0] |= Set_Action_key_mode;
		}

		/* bit 1 - Keyboard enable mode */
		if (u8BIOS_CMD != 0x5E)
		{
			KBWR_DATA[0] |= Set_KB_Enable_mode;
		}

		/* bit 4 - ACPI mode */
		if (IS_MASK_SET(u8SYS_MISC1, acpi_os))
		{
			KBWR_DATA[0] |= Set_ACPI_mode;
		}

		/* bit 5 - HP F2 diag mode */
		if (IS_MASK_SET(u8BIOS_OPTION_MODE, uefi_F2_HP_diag))
		{
			KBWR_DATA[0] |= Set_F2_DIAG_mode;
		}

		/* bit 6 - Win Lock Key state */
		if (IS_MASK_SET(u8POWER_FLAG3, win_key_lock))
		{
			KBWR_DATA[0] |= Set_WinKey_Lock_mode;
		}

		/* bit 7 - factory test mode */
		if (IS_MASK_SET(u8FACTORY_MODE, FnKeyScanCode))
		{
			KBWR_DATA[0] |= Set_FactoryTest_mode;
		}

		u8MCUControl_Status = KBWR_DATA[0];

		if (bRWSMBus(MCUKB_SMBusCH, SMbusWB, MCUKB_ADDR, MCUKBCMD_CONTROL_Reg, KBWR_DATA, 0))
		{
			u8MCUKB_FSM = MCUKB_FSM_rd_Control;
			KBCMCU_RamDebug(0x71);
		}

		break;

	case MCUKB_FSM_rd_Control:
		if (bRWSMBus(MCUKB_SMBusCH, SMbusRB, MCUKB_ADDR, MCUKBCMD_CONTROL_Reg, KBRD_DATA, 0))
		{
			u8RdMCUControl_Status = KBRD_DATA[0];

			if (u8RdMCUControl_Status != u8MCUControl_Status)
			{
				u8MCUKB_FSM = MCUKB_FSM_wr_Control;
			}
			else
			{
				u8MCUKB_FSM = MCUKB_FSM_Idle;
			}
		}

		break;

	case MCUKB_FSM_wr_SystemStatus:
		KBWR_DATA[0] = 0;

		if (SystemIsS4 || SystemIsS5)
		{
			KBWR_DATA[0] |= Set_S4_S5_mode;
		}
		else if (u8HOST_CS_FLAG)
		{
			KBWR_DATA[0] |= Set_Host_CS_mode;
		}

		u8MCUSys_Status = KBWR_DATA[0];

		if (bRWSMBus(MCUKB_SMBusCH, SMbusWB, MCUKB_ADDR, MCUKBCMD_SYSTEM_Reg, KBWR_DATA, 0))
		{
			u8MCUKB_FSM = MCUKB_FSM_rd_SystemStatus;
			KBCMCU_RamDebug(0x72);
		}

		break;

	case MCUKB_FSM_rd_SystemStatus:
		if (bRWSMBus(MCUKB_SMBusCH, SMbusRB, MCUKB_ADDR, MCUKBCMD_SYSTEM_Reg, KBRD_DATA, 0))
		{
			u8RdMCUSys_Status = KBRD_DATA[0];

			if (u8RdMCUSys_Status != u8MCUSys_Status)
			{
				u8MCUKB_FSM = MCUKB_FSM_wr_SystemStatus;
			}
			else
			{
				u8MCUKB_FSM = MCUKB_FSM_Idle;
			}
		}

		break;

	default:
		u8MCUKB_FSM = MCUKB_FSM_Idle;
		break;
	}
}

void MCUKBRepeat_event(void)
{
	if (u8BKMCUKB_Status == u8MCUKB_Status)
	{
		if (u8MCUKB_Status != 0)
		{
			if (u8MCUKB_RepeatCnt != 0)
			{
				u8MCUKB_RepeatCnt--;
			}

			if (u8MCUKB_RepeatCnt == 0)
			{
				if (u8MCUKB_Status == KB_PMODE_CHANGE)
				{
					if (SystemIsS0)
					{
						HotKey_Fn_P(REPEAT_EVENT);
					}
				}
			}
		}
	}
	else
	{
		u8MCUKB_RepeatCnt = 3;		/* 10ms*3 */
	}

	u8BKMCUKB_Status = u8MCUKB_Status;
}

UINT8 Hook_KBMCU_Boot_Key(void)
{
	KBMCU_RST_ON();
	DelayXms(10);
	KBMCU_RST_OFF();
	/* Wait KB MCU initial and scan keyboard */
	DelayXms(30);

	if (Read_KBLIT_INT())
	{
		KBWR_DATA[0] = MCUKBCMD_Status_Reg;

		if (I2CCompatibleWrite2Read(MCUKB_SMBusCH, MCUKB_ADDR, 1, KBWR_DATA, 1, KBRD_DATA))
		{
			switch (KBRD_DATA[0])
			{
			case KB_BIOS_RECOVERY:		/* 0x04, Ctrl + Alt + B */
				u8CRISIS_KEY_STATUS = 0x31;
				break;

			case KB_BIOS_RECOVERY1 :	/* 0x07, Win + B */
				u8CRISIS_KEY_STATUS = 0x05;
				break;

			case KB_CMOS_RESET : 		/* 0x08, Win + V */
				u8CRISIS_KEY_STATUS = 0x84;
				break;

			case KB_IME_UNLOCK :		/* 0x09, Win + L-Arrow + R-Arrow	*/
				u8Disable_ME_Hotkey = (DME_Hotkey1+DME_Hotkey2+DME_Hotkey3);
				break;

			default:
				break;
			}
		}
	}

	return 1;
}

void MCUKeyboard_main(void)
{
	if (IS_MASK_SET(u8MCUKB_MISC1, MCUKB_Reset))
	{
		u8MCUKB_ResetCnt++;

		switch (u8MCUKB_ResetCnt)
		{
		case 1:
			KBMCU_RST_ON();
			break;

		case 2:
			KBMCU_RST_OFF();
			break;

		case 3:
			SET_MASK(u8MCUKB_MISC1, MCUKB_UpdateSysSts+MCUKB_UpdateControl+MCUKB_UpdateKBType);
			CLEAR_MASK(u8MCUKB_MISC1, MCUKB_Reset);
			u8MCUKB_ResetCnt = 0;
			break;

		default:
			break;
		}

		return;
	}
	else
	{
		u8MCUKB_ResetCnt = 0;
	}

	if (Read_MCUFW_status())
	{
		switch (u8MCUKB_RunMode)
		{
		default:
			if (bRWSMBus(MCUKB_SMBusCH, SMbusRB, MCUKB_ADDR, MCUKBCMD_FW_ver, KBRD_DATA, 0))
			{
				KBMFW_Ver[0] = KBRD_DATA[0];

				if (bRWSMBus(MCUKB_SMBusCH, SMbusRB, MCUKB_ADDR, MCUKBCMD_FW_ver+1, KBRD_DATA, 0))
				{
					KBMFW_Ver[1] = KBRD_DATA[0];
					/* Update system status to KB MCU after get RumMode */
					SET_MASK(u8MCUKB_MISC1, MCUKB_UpdateSysSts+MCUKB_UpdateControl+MCUKB_UpdateKBType);
					u8MCUKB_RunMode = MCUKB_at_NormalMode;
				}
			}

			break;

		case MCUKB_at_NormalMode:
			if (Read_KBLIT_INT())
			{
				/* The MCU code need to modify for any command resume INT# */
				u8MCUKB_FSM = MCUKB_FSM_rd_Status;
			}
			else
			{
				if (u8MCUKB_FSM == MCUKB_FSM_Idle)
				{
					if (IS_MASK_SET(u8MCUKB_MISC1, MCUKB_UpdateSysSts))
					{
						CLEAR_MASK(u8MCUKB_MISC1, MCUKB_UpdateSysSts);
						u8MCUKB_FSM = MCUKB_FSM_wr_SystemStatus;
						KBCMCU_RamDebug(0x73);
					}
					else if (IS_MASK_SET(u8MCUKB_MISC1, MCUKB_UpdateControl))
					{
						CLEAR_MASK(u8MCUKB_MISC1, MCUKB_UpdateControl);
						u8MCUKB_FSM = MCUKB_FSM_wr_Control;
					}
					else if (IS_MASK_SET(u8MCUKB_MISC1, MCUKB_UpdateKBType))
					{
						CLEAR_MASK(u8MCUKB_MISC1, MCUKB_UpdateKBType);
						u8MCUKB_FSM = MCUKB_FSM_wr_KeyboardType;
					}
				}
			}

			MCUKeyboard_FSM_handler();
			break;
		}
	}
}

/**
 * @brief Handles the firmware update status for the MCU keyboard.
 *
 * This function checks if the firmware update status bit (KBFWupdate) has changed
 * between two status variables (`u8BKMCUKB_Status` and `u8MCUKB_Status`). If a change is detected:
 * - If the firmware update bit is set in `u8MCUKB_Status`, it indicates the start of a firmware update ("Make").
 *   (Currently, the corresponding action is commented out.)
 * - If the firmware update bit is cleared, and certain conditions are met (ACPI OS is present,
 *   MCU keyboard is in normal mode, and keyboard is disabled with code 0x5A), it performs
 *   debug logging and transitions the MCU keyboard FSM to read the keyboard firmware version.
 *   It then calls the FSM handler to process the new state.
 *
 * Note: Several hardware scan and delay functions are present but commented out.
 */
void FWupdate_status(void)
{
#if 0

	if (IS_MASK_SET(u8BKMCUKB_Status, KBFWupdate)!=IS_MASK_SET(u8MCUKB_Status, KBFWupdate))
	{
		if (IS_MASK_SET(u8MCUKB_Status, KBFWupdate)) //Make
		{
			//Hook_Enable_Hwkey_Scan();
		}
		else
		{
			if ((IS_MASK_SET(u8SYS_MISC1,acpi_os))&&(u8MCUKB_RunMode == MCUKB_at_NormalMode)&&(u8EC_DisableKB == 0x5A))
			{
				KBCMCU_RamDebug(0x74);
				KBCMCU_RamDebug(0xAB);
				//Hook_Disable_Hwkey_Scan();
				//MCUKBSCAN_enable();
				//Delay1MS(1);
				//MCUKB_ActionMode_Status();
				//u8MCUKB_FSM = MCUKB_FSM_rd_KBMFW_Ver;
				//MCUKeyboard_FSM_handler();
			}
		}
	}

#endif
}

/**
 * @brief Monitors the firmware status of the MCU and manages reset counters.
 *
 * This function checks the status of the MCU firmware update process. It uses counters to track
 * the number of successful or failed status reads. If the firmware status read is successful,
 * it increments a success counter; otherwise, it increments a failure counter. When either
 * counter reaches 50, it sets a flag to trigger a reset sequence by updating the reset counter.
 * The function only operates if the firmware monitoring counter (`u8MCU_FW_counter2`) is non-zero,
 * the SKU ID matches `PerKey`, and the keyboard firmware update flag (`KBFWupdate`) is not set.
 *
 * Globals used:
 * - u8MCU_FW_counter2: Countdown for monitoring attempts.
 * - u8SKU_ID: Identifies the SKU type.
 * - u8MCUKB_Status: Status flags for the MCU keyboard.
 * - u8MCU_FW_counter, u8MCU_FW_counter1: Success and failure counters.
 * - u8MCU_FW_RST_counter: Counter to trigger MCU reset.
 *
 * External dependencies:
 * - Read_MCUFW_status(): Reads the current MCU firmware status.
 *
 * No return value.
 */
void Monitor_MCU_FW_Status(void)
{
#if 0
	BYTE MCU_Status = 0;

	if (u8MCU_FW_counter2 != 0)
	{
		if ((u8SKU_ID == PerKey) && ((u8MCUKB_Status&KBFWupdate)==0))
		{
			if (Read_MCUFW_status())
			{
				u8MCU_FW_counter1 = 0;
				u8MCU_FW_counter ++;

				if (u8MCU_FW_counter == 50)
				{
					MCU_Status = 1;
				}
			}
			else
			{
				u8MCU_FW_counter = 0;
				u8MCU_FW_counter1 ++;

				if (u8MCU_FW_counter1 == 50)
				{
					MCU_Status = 1;
				}
			}

			if (MCU_Status)
			{
				//MCUKB_RESET_ON();
				u8MCU_FW_RST_counter = 2;
			}
		}

		u8MCU_FW_counter2 --;
	}

#endif
}

#if WIN_KEY_LOCK_OSD_TRIGGER
/**
 * @brief Triggers a Windows OSD (On-Screen Display) event for a specific key event.
 *
 * This function is called when a key event occurs. If the event is a MAKE_EVENT,
 * it sets the WMI_Hotkey to disable the Windows key event and sends a normal SCIMode
 * event to the ECQEvent queue for the bezel.
 *
 * @param event The key event type (e.g., MAKE_EVENT).
 */
void PerKeyTriggerWinOsd(BYTE event)
{
	if (event == MAKE_EVENT)
	{
		WMI_Hotkey = WMI_WinKey_Dis_event;
		ECQEvent(Q_Bezel, SCIMode_Normal);
	}
}
#endif
#endif
