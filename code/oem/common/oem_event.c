/*
 * TITLE: OEM_EVENT.C - event function code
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
#define DEBUG_EVENT            FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EVENT)
	#define EVT_RamDebug(x)      RamDebug(x)
#else
	#define EVT_RamDebug(x)      {}
#endif


#ifdef UART_DEBUG
/*
 * UART Message : power button
 */
void TxMsg_Powerbutton(UINT8 press)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_ECInputEvent))
	{
		if (press)
		{
			static const char msgPSW_Press[] = "-PWR_BTN is press \n\r ";
			my_print2(0, msgPSW_Press);
		}
		else
		{
			static const char msgPSW_Release[] = "-PWR_BTN is release \n\r ";
			my_print2(0, msgPSW_Release);
		}
	}
}

/*
 * UART Message : battery plug-in/plug-out event
 */
void TxMsg_Battery(UINT8 in)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_ECInputEvent))
	{
		if (in)
		{
			static const char msgBAT_in[] = "-BAT1 plug-in \n\r ";
			my_print2(0, msgBAT_in);
		}
		else
		{
			static const char msgBAT_out[] = "-BAT1 plug-out \n\r ";
			my_print2(0, msgBAT_out);
		}
	}
}

/*
 * UART Message : Lid event
 */
void TxMsg_Lid(UINT8 onoff)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_ECInputEvent))
	{
		if (onoff)
		{
			static const char msgLid_close[] = "-Lid close \n\r ";
			my_print2(0, msgLid_close);
		}
		else
		{
			static const char msgLid_open[] = "-Lid open \n\r ";
			my_print2(0, msgLid_open);
		}
	}
}

/*
 * UART Message : barrel charger event
 */
void TxMsg_Barrel(UINT8 ac_in)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_ECInputEvent))
	{
		if (ac_in)
		{
			static const char msgAC_in[] = "-Barrel Plug-in \n\r ";
			my_print2(0, msgAC_in);
		}
		else
		{
			static const char msgAC_out[] = "-Barrel Plug-out \n\r ";
			my_print2(0, msgAC_out);
		}
	}
}

/*
 * UART Message : wlan event
 */
void TxMsg_WWAN(UINT8 wwan_in)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_ECInputEvent))
	{
		if (wwan_in)
		{
			static const char msgWwan_in[] = "-WWAN Plug-in \n\r ";
			my_print2(0, msgWwan_in);
		}
		else
		{
			static const char msgWwan_out[] = "-WWAN Plug-out \n\r ";
			my_print2(0, msgWwan_out);
		}
	}
}

/*
 * UART Message : hdmi / dp plug event
 */
void TxMsg_Dp(UINT8 dp_in)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_ECInputEvent))
	{
		if (dp_in)
		{
			static const char msgHDMI_in[] = "-HDMI Plug-in \n\r ";
			my_print2(0, msgHDMI_in);
		}
		else
		{
			static const char msgHDMI_out[] = "-HDMI Plug-out \n\r ";
			my_print2(0, msgHDMI_out);
		}
	}
}

/*
 * UART Message : pd power enable
 */
void TxMsg_SetPDPowerEnable(WORD Value)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_PD))
	{
		static const char msgPD_en[] = "PD Power Enable:0x%x \n\r ";
		my_print2(0, msgPD_en, Value);
	}
}

#endif /* UART_DEBUG */

/*
 * no change function
 */
void NullEvent(void)
{
}

/*
 * no read function event
 */
UINT8 NullReadEvent(void)
{
	return 0;
}

#if (HP_X360_MODEL)
/*
 * Keyboard/TP disable function
 */
void KeyboardDisable(void)
{
	/* 1: KB disable by Sensor fusion. flag = 1 */
	SET_MASK(u8KBTP_MISC2,kb_disable_by_sensor);
	CAPLED_OFF();
	SET_MASK(u8KBLed_Event,Tablet_Leave_LED);

	if (SystemIsS0)
	{
		/* Disable T/P */
		TP_DISABLE_ON();
		/* 1: already send disable scan code. */
		SET_MASK(u8KBTP_MISC1,tpd_send_ok);
	}

	ECQEvent(Q_CONVERTIBLE_MODE, SCIMODE_NORMAL);
	EVT_RamDebug(0xA2);
}

/*
 * Get KB status
 */
UINT8 GetKB_Status(void)
{
	UINT8 new_state = 0;
#if (HP_X360_MODEL)

	if (IS_MASK_SET(u8PLATFORM_MISC,button_driver_en))
	{
		if (u8KBDisable_InitCount!=0)
		{
			new_state = 0;
		}
		else
		{
			if (IS_MASK_CLEAR(u8EVENT_STATUS,evt_lid))
			{
				if (Read_DISABLEKB())
				{
					new_state = 1;
				}
				else
				{
					new_state = 0;
				}
			}
			else
			{
				new_state = 0;
			}
		}
	}
	else
	{
		new_state = 0;
	}

#endif
	return new_state;
}

/*
 * Keyboard enable function
 */
void KeyboardEnable(void)
{
	/* 0: KB enable by Sensor fusion. flag = 0 */
	CLEAR_MASK(u8KBTP_MISC2,kb_disable_by_sensor);

	if (IS_MASK_SET(u8KBLed_Event,Tablet_Leave_LED))
	{
		CLEAR_MASK(u8KBLed_Event,Tablet_Leave_LED);
	}

	/* Restore the Caps LED status */
	/* Sync. caps lock led from keyboard command */
	if (Led_Data_CAPS)
	{
		CAPLED_ON();
	}
	else
	{
		CAPLED_OFF();
	}

	if (SystemIsS0)
	{
		if (IS_MASK_CLEAR(u8EVENT_STATUS,evt_lid))
		{
			/* Enable T/P by EC scan code. */
			TP_DISABLE_OFF();
			/* 0: already send */
			CLEAR_MASK(u8KBTP_MISC1,tpd_send_ok);
		}
	}
	else
	{
		/* disable T/P by EC scan code */
		TP_DISABLE_ON();
		/* 0: already send */
		SET_MASK(u8KBTP_MISC1,tpd_send_ok);
	}

	ECQEvent(Q_CONVERTIBLE_MODE, SCIMODE_NORMAL);
	EVT_RamDebug(0xB2);
}
#endif


/*
 */
/**
 * @brief Retrieves the current AC adapter status.
 *
 * This function checks the status of the AC adapter or USB Type-C PD charger,
 * depending on the configuration macros. It may also re-detect the adapter ID
 * if enabled. The returned value indicates whether an AC or PD power source is
 * currently detected.
 *
 * Get AC Adapter Status
 * - Status of Barrel Power Adapter - Adp_PowerSource@u8Barrel_Status3 = 1
 * - Status of PD Power Adapter - PDData.Status3.Pd_PowerSource = 1
 *
 * @return UINT8 Returns 1 if an AC or PD power source is detected, 0 otherwise.
 *
 * @note The behavior of this function is influenced by the following macros:
 *       - TYPEC_PD_CHARGER: Enables Type-C PD charger detection logic.
 *       - EC_ADAPTER_RECHECK: Enables adapter ID re-detection.
 *       - SUP_PD_PWR_SWITCH_DELAY: Adds debounce logic for power source switching.
 *       - HP_NEW_ACIN_FLOW: Uses a new AC-in detection flow if enabled.
 */
UINT8 GetAC_Status(void)
{
#if (TYPEC_PD_CHARGER)
	UINT8 u8_pd_port;
#endif
	UINT8 new_state;
#if (EC_ADAPTER_RECHECK)
	ReDetectAdapterID();
#endif
#if (TYPEC_PD_CHARGER)
	new_state = 0;
	new_state |= (IS_MASK_SET(u8Barrel_Status3, Adp_PowerSource));

	for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
	{
		/*
		 * Status3.Pd_PowerSource = 1, when detection the PD power adapter
		 */
		new_state |= (IS_MASK_SET(asPDDataS[u8_pd_port].Status3, Pd_PowerSource));
	}

#ifdef SUP_PD_PWR_SWITCH_DELAY

	if (u8PwrSourceDebounce)
	{
		new_state = IS_MASK_SET(u8POWER_FLAG1,adapter_pin);
	}

#endif //(SUP_PD_PWR_SWITCH_DELAY)
#else /* (TYPEC_PD_CHARGER) */
#if (HP_NEW_ACIN_FLOW)

	if (IS_MASK_SET(u8EVT_Status1, GetBarrel_ID))
	{
		new_state = 1;
	}
	else
	{
		new_state = 0;
	}

#else /* (HP_NEW_ACIN_FLOW) */

	if (Read_ACIN())
	{
		new_state = 1;
	}
	else
	{
		new_state = 0;
	}

#endif /* (HP_NEW_ACIN_FLOW) */
#endif /* (TYPEC_PD_CHARGER) */
	return new_state;
}

/**
 * @brief Handles the event when an AC adapter is plugged in.
 *
 * This function manages the system's response to the AC adapter being connected.
 * It performs the following actions:
 * - Reports AC adapter plug-in to exit deep sleep if the PCH power is on.
 * - Enables AC present signal.
 * - If the barrel port is disabled and PD port is enabled, triggers PD adapter protection.
 * - Handles lid auto mode timers and pending events if enabled.
 * - Checks battery RSOC for swelling issues if battery care support is enabled.
 * - Configures AC-in related settings.
 * - Supports auto power-on when the adapter is plugged in, with optional delay.
 *   - In S5 state, checks conditions to trigger system power-on or S5 to S0 transition.
 *
 * Conditional compilation is used to include or exclude features such as lid auto mode,
 * battery charger support, adapter-in auto power-on, and delayed auto power-on.
 */
void AdapterIn(void)
{
	if (IS_MASK_SET(u8PowerSeq_Flag, PCH_Power_On))
	{
		/*
		 * report PCH AC Adapter plug in to exit deep sleep
		 */
		ACPRESENT_ON();

		if (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PowerSource))
		{
			HookPdAdapterInProtection();
		}
	}

#ifdef Lid_AutoMode
	CLEAR_MASK(u8EVENT_PENDING,lid_auto_mode_en);
	u16AutoMode_OffTimer = 0;
	u16AutoMode_OnTimer = 0;
#endif
#if (BAT_CHARGER_SUPPORT)
#if (HP_BAT_CARE_SUPPORT)
	/* swelling issue */
	CheckBatteryRSOC();
#endif
#endif
	ConfigACIn();
#if (SUPPORT_ADAPTER_IN_AUTO_POWER_ON)	// 20240207 added for M1 EC(M1EC) function.
#ifdef SUP_DELAY_ADP_AUTO_ON
	u8DelayAutoPowerCnt = SUP_DELAY_ADP_LIMIT;
#else

	if (SystemIsS5 && (BRAM[63] != 0x55))
	{
		if (Read_S5_ON())
		{
			PF_DNBSWON_ON();
		}
		else
		{
			if (CheckSystemAdpTooSmall() && IS_MASK_SET(u8POWER_FLAG1, adapter_pin) && IS_MASK_CLEAR(u8POWER_FLAG1, power_on))
			{
				if ((u8BAT1_RSOC_L > u8BAT_BOOT_CAP) && IS_MASK_SET(u8BAT1_MISC3,bat1_valid))
				{
					Oem_TriggerS5S0();
				}
			}
			else
			{
				Oem_TriggerS5S0();
			}
		}
	}

#endif // (SUP_DELAY_ADP_AUTO_ON)
#endif	// SUPPORT_ADAPTER_IN_AUTO_POWER_ON		// 20240207 added for M1 EC(M1EC) function.
}

#if (SUPPORT_ADAPTER_IN_AUTO_POWER_ON)	// 20240207 added for M1 EC(M1EC) function.
#ifdef SUP_DELAY_ADP_AUTO_ON
/**
 * @brief Handles the delayed automatic power-on sequence.
 *
 * This function decrements the delay counter `u8DelayAutoPowerCnt` if it is non-zero.
 * When the counter reaches zero, and if the system is in S5 state and a specific BRAM
 * value is not set, it checks the power-on conditions:
 *   - If the S5_ON signal is active, it triggers the PF_DNBSWON_ON() function.
 *   - Otherwise, it checks if the adapter is too small and certain power flags are set/cleared.
 *     - If the battery's relative state of charge is above the boot capacity and the battery is valid,
 *       it triggers a transition from S5 to S0 state via Oem_TriggerS5S0().
 *     - If not, it still triggers the S5 to S0 transition.
 *
 * This function is typically called periodically to manage delayed power-on behavior.
 */
void DelayAutoPowerOn(void)
{
	if (u8DelayAutoPowerCnt != 0)
	{
		u8DelayAutoPowerCnt--;

		if (u8DelayAutoPowerCnt == 0)
		{
			if (SystemIsS5 && (BRAM[63] != 0x55))
			{
				if (Read_S5_ON())
				{
					PF_DNBSWON_ON();
				}
				else
				{
					if (CheckSystemAdpTooSmall() && IS_MASK_SET(u8POWER_FLAG1, adapter_pin) && IS_MASK_CLEAR(u8POWER_FLAG1, power_on))
					{
						if ((u8BAT1_RSOC_L > u8BAT_BOOT_CAP) && IS_MASK_SET(u8BAT1_MISC3,bat1_valid))
						{
							Oem_TriggerS5S0();
						}
					}
					else
					{
						Oem_TriggerS5S0();
					}
				}
			}
		}
	}
}
#endif // (SUP_DELAY_ADP_AUTO_ON)
#endif	// SUPPORT_ADAPTER_IN_AUTO_POWER_ON		// 20240207 added for M1 EC(M1EC) function.

/**
 * @brief Handles the event when the AC adapter is unplugged.
 *
 * This function performs several actions when the AC adapter is removed:
 * - If power switch debounce is enabled (SUP_PD_PWR_SWITCH_DELAY), it resets the debounce timer.
 * - If lid auto mode is enabled (Lid_AutoMode), it clears the lid auto mode enable flag and resets the auto mode timers.
 * - Checks if the system is in the S5 state (via Read_S5_ON()). If so:
 *   - Turns off the AC present indicator (ACPRESENT_OFF).
 *   - If the system is in the S0 state, calls HookAdapterOutProtection() to handle adapter removal protection logic.
 * - Calls ConfigACOut() to configure the system for AC adapter removal.
 */
void AdapterOut(void)
{
#ifdef SUP_PD_PWR_SWITCH_DELAY
	u8PwrSourceDebounce = T_MultPowerSwap_DEBOUNCE;
#endif
#ifdef Lid_AutoMode
	CLEAR_MASK(u8EVENT_PENDING,lid_auto_mode_en);
	u16AutoMode_OffTimer = 0;
	u16AutoMode_OnTimer = 0;
#endif

	if (Read_S5_ON())
	{
		/*
		 * report PCH AC Adapter plug out to enter deep sleep
		 */
		ACPRESENT_OFF();

		if (SystemIsS0)
		{
			HookAdapterOutProtection();
		}
	}

	/*
	 * Configuration AC Adapter remove
	 */
	ConfigACOut();
}

#if (TYPEC_PD_CHARGER)
/**
 * @brief Checks and manages the current power source (Barrel or PD Adapter) and handles power source switching logic.
 *
 * This function determines the active power source among available options (Barrel AC Adapter or PD Ports),
 * applies debounce logic if enabled, and manages enabling/disabling of power sources based on priority and system status.
 * It ensures safe switching between power sources, handles error conditions, and updates relevant status flags.
 *
 * Power source detection is performed by checking the status of the Barrel adapter and all PD ports.
 * If the Barrel adapter has priority or sufficient wattage, it is enabled and PD ports are disabled.
 * Otherwise, PD ports are enabled and the Barrel adapter is disabled.
 * The function also handles special cases such as battery force discharge, PD firmware update, and debounce timing.
 *
 * Status and error flags are updated accordingly, and the function interacts with hardware control routines
 * such as PD_SetPowerEnable, PD_SetPowerDisable, Barrel_enable, and Barrel_disable.
 *
 * Conditional compilation is used to support different PD controller types and features.
 *
 * @note This function relies on several global variables and macros for status tracking and hardware control.
 * @note The function is empty if TYPEC_PD_CHARGER is not defined.
 */
void AdpSourceCheck(void)
{
	UINT8 u8_pd_port = 0;
	UINT8 ret = 0;
	UINT8 trig = 0;
	ECWTemp1 = 0;
#ifdef SUP_PD_PWR_SWITCH_DELAY

	// Add debounce for power switch, as EE measure, they found MOS brun after power source switch.
	if (u8PwrSourceDebounce)
	{
		u8PwrSourceDebounce--;
		return;
	}

#endif
	/*
	 * Power Source detection (ECWTemp1)
	 * b[0] : PD.PORT0
	 * b[1] : PD.PORT1
	 * b[2] : Barrel AC Adapter
	 */
	ECWTemp1 |= (IS_MASK_SET(u8Barrel_Status3, Adp_PowerSource) << 2);

	for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
	{
		ECWTemp1 |= (IS_MASK_SET(asPDDataS[u8_pd_port].Status3, Pd_PowerSource) << u8_pd_port);
	}

	u8AdpSource_Status_Last = ECWTemp1;

	if ((BARREL_PRIORITY_SUPPORT && (u16Barrel_Watt != 0)) || ((u16Barrel_Watt >= u16PD_SysWatt) && (u16Barrel_Watt != 0)))
	{
		/*
		 * barrel adapter is power source and disable PD Adapter
		 */
		for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
		{
			/* barrel adapter is power source */
			trig = 0;
#if (TYPEC_PD_TYPE & RTK_PD)

			if (System_Pd_type == RTK_PD)
			{
				if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3, Pd_PortEnable)
						|| (IS_MASK_CLEAR(asPDDataS[u8_pd_port].PwrSwitch, PD_PwrConfirm)))
				{
					trig = 1;
				}
			}
			else
#endif
			{
				if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3, Pd_PortEnable))
				{
					trig = 1;
				}
			}

			if (trig)
			{
				if (PD_SetPowerDisable(u8_pd_port))
				{
					CLEAR_MASK(asPDDataS[u8_pd_port].Status3, Pd_PortEnable);
					SET_MASK(u8POWER_FLAG2, smart_adp_error);
				}
				else
				{
					/*
					 * One of PD port disable power procedure is failed
					 * then keep PD power as supplier
					 */
					return;
				}
			}
		}

		if (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PortEnable))
		{
			SET_MASK(u8POWER_FLAG2, smart_adp_error);
		}

		SET_MASK(u8Barrel_Status3, Adp_PortEnable);

		if (IS_MASK_CLEAR(u8BAT1_MISC, bat1_force_dischg))
		{
			Barrel_enable();
			SET_MASK(u8PD_Source_Port, source_barrel);
		}
		else
		{
			Barrel_disable();
			CLEAR_MASK(u8PD_Source_Port, source_barrel);
		}
	}
	else
	{
		/*
		 * PD Adapter is power source and disabel barrel Adapter
		 */
		for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
		{
#if ((TYPEC_PD_TYPE & TI_PD) || (TYPEC_PD_TYPE & RTK_PD))

			if ((System_Pd_type == RTK_PD) || (System_Pd_type == TI_PD))
			{
				if (IS_MASK_SET(asPDDataS[u8_pd_port].Status0, PdStopService))
				{
					break;
				}
			}

#endif
#if (TYPEC_PD_TYPE & IFX_PD)

			if (System_Pd_type == IFX_PD)
			{
				if (IS_MASK_SET(u8PD_Select_Flag1, PD_Flash)
						|| IS_MASK_SET(u8PD_Select_Flag1, PD_Flash_done)
						|| u8PD_Init_Timer)
				{
					break;
				}
			}

#endif
#ifdef SUP_PD_PWR_SWITCH_DELAY

			// set port disable first.
			if ((IS_MASK_SET(asPDDataS[u8_pd_port].Status3,Pd_PortEnable) != IS_MASK_SET(asPDDataS[u8_pd_port].Status3,Pd_PowerEnable))
					&&(IS_MASK_CLEAR(asPDDataS[u8_pd_port].Status3,Pd_PowerEnable)))
			{
				if (PD_SetPowerDisable(u8_pd_port))
				{
					//ret = PD_GetPowerPath(u8_pd_port);
					CLEAR_MASK(asPDDataS[u8_pd_port].Status3,Pd_PortEnable);
					SET_MASK(u8POWER_FLAG2, smart_adp_error);
					u8PwrSourceDebounce = T_MultPowerSwap_DEBOUNCE; // times base 10ms
					return;
				}
				else
				{
					return;
				}
			}
		}

		for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
		{
#if ((TYPEC_PD_TYPE & TI_PD) || (TYPEC_PD_TYPE & RTK_PD))

			if ((System_Pd_type == RTK_PD) || (System_Pd_type == TI_PD))
			{
				if (IS_MASK_SET(asPDDataS[u8_pd_port].Status0, PdStopService))
				{
					break;
				}
			}

#endif
#if (TYPEC_PD_TYPE & IFX_PD)

			if (System_Pd_type == IFX_PD)
			{
				if (IS_MASK_SET(u8PD_Select_Flag1, PD_Flash)
						|| IS_MASK_SET(u8PD_Select_Flag1, PD_Flash_done)
						|| u8PD_Init_Timer)
				{
					break;
				}
			}

#endif

			if ((IS_MASK_SET(asPDDataS[u8_pd_port].Status3,Pd_PortEnable) != IS_MASK_SET(asPDDataS[u8_pd_port].Status3,Pd_PowerEnable))
					&&(IS_MASK_SET(asPDDataS[u8_pd_port].Status3,Pd_PowerEnable)))
			{
				if (PD_SetPowerEnable(u8_pd_port))
				{
#if (BatteryChargeFunc)

					if (IS_MASK_CLEAR(u8BAT1_CHARGE_STATUS, bat_InCharge))
					{
						TurnOffChgMBAT();
						ProcessCharging();        // Jerry +20140610> for 3C14 battery charge LED behavior
					}

#endif
					ret = PD_GetPowerPath(u8_pd_port);
					SET_MASK(asPDDataS[u8_pd_port].Status3,Pd_PortEnable);
					//SET_MASK(bAdpSourcePort, (Source_PD_Port1 << u8_pd_port));
					SET_MASK(u8POWER_FLAG2, smart_adp_error);
					u8PwrSourceDebounce = T_MultPowerSwap_DEBOUNCE; // times base 10ms
					return;
				}
				else
				{
					return;
				}
			}
		}

#else //(SUP_PD_PWR_SWITCH_DELAY)
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_CHARGER))

			/*
			 * battery force discharging
			 */
			if (IS_MASK_SET(u8BAT1_MISC, bat1_force_dischg))
			{
				if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3, Pd_PowerEnable)
						&& IS_MASK_CLEAR(asPDDataS[u8_pd_port].Status3, PdPortLearn))
				{
					PD_SetPowerDisable(u8_pd_port);
					SET_MASK(asPDDataS[u8_pd_port].Status3, PdPortLearn);
					return;
				}
			}
			else if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3, Pd_PowerEnable)
					 && IS_MASK_SET(asPDDataS[u8_pd_port].Status3, PdPortLearn))
			{
				PD_SetPowerEnable(u8_pd_port);
				CLEAR_MASK(asPDDataS[u8_pd_port].Status3, PdPortLearn);
				return;
			}

#endif
#endif //(SUP_PD_PWR_SWITCH_DELAY)
#ifdef SUP_PD_PWR_SWITCH_DELAY

		for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
		{
#endif //(SUP_PD_PWR_SWITCH_DELAY)

			/* PD adapter is power source!! */
			if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3, Pd_PortEnable)
					!= IS_MASK_SET(asPDDataS[u8_pd_port].Status3, Pd_PowerEnable))
			{
				/*
				 * Setup PD to power source
				 */
				if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3, Pd_PowerEnable))
				{
					ret = PD_SetPowerEnable(u8_pd_port);
#ifdef UART_DEBUG
					TxMsg_SetPDPowerEnable(ret);
#endif
				}
				else
				{
					ret = PD_SetPowerDisable(u8_pd_port);
				}

				if (ret)
				{
					ret = PD_GetPowerPath(u8_pd_port);
				}

				if (ret)
				{
					if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3, PdPortEnableDone))
					{
						if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3, Pd_PowerEnable))
						{
							SET_MASK(asPDDataS[u8_pd_port].Status3, Pd_PortEnable);
							SET_MASK(u8POWER_FLAG2, smart_adp_error);
							Barrel_disable();
							CLEAR_MASK(u8PD_Source_Port, source_barrel);
						}
					}
					else
					{
						if (IS_MASK_CLEAR(asPDDataS[u8_pd_port].Status3, Pd_PowerEnable))
						{
							CLEAR_MASK(asPDDataS[u8_pd_port].Status3, Pd_PortEnable);
							SET_MASK(u8POWER_FLAG2, smart_adp_error);
						}
					}

					SET_MASK(u8POWER_FLAG2, smart_adp_error);
				}
			}
		}
	}
}
#else	//#if (TYPEC_PD_CHARGER)

void AdpSourceCheck(void)
{
}

#endif	//#if (TYPEC_PD_CHARGER)

/**
 * @brief Retrieves the current AC input status.
 *
 * This function calls the Read_ACIN() function to obtain the status of the AC input.
 * Get AC power source from ACOK of smart battery charger.
 *
 * @return UINT8 The status of the AC input as returned by Read_ACIN().
 */
UINT8 GetACInStatus(void)
{
	return	Read_ACIN();
}

/**
 * @brief Handles the Adapter-In event for the QK platform.
 *
 * This function clears the NVDC_Disable_Charger mask from the u8Charger_Status variable,
 * effectively enabling the charger. It also resets the NVDC discharge timer
 * (u8NVDC_DisCharge_Time) to zero.
 *
 * Typically called when an adapter is plugged in, to ensure charging is enabled
 * and discharge timing is reset.
 */
void AdapterIn_QK(void)
{
	CLEAR_MASK(u8Charger_Status, NVDC_Disable_Charger);
	u8NVDC_DisCharge_Time = 0;
#ifdef SUPPORT_ACOK_INT
	EnableACINWakeEvent();
#endif
}

/**
 * @brief Clears the NVDC_Disable_Charger mask from the u8Charger_Status variable and resets the discharge timer.
 *
 * This function performs two main actions:
 * 1. Calls the CLEAR_MASK macro to remove the NVDC_Disable_Charger flag from the u8Charger_Status variable,
 *    effectively enabling the charger if it was previously disabled.
 * 2. Resets the u8NVDC_DisCharge_Time variable to 0, which likely restarts or clears the discharge timer.
 *
 * This function is typically used to re-enable charging and reset any discharge timing logic.
 */
void AdapterOut_QK(void)
{
	CLEAR_MASK(u8Charger_Status, NVDC_Disable_Charger);
	u8NVDC_DisCharge_Time = 0;
#ifdef SUPPORT_ACOK_INT
	EnableACINWakeEvent();
#endif
}

/**
 * @brief Retrieves the current Power Switch (PSW) status.
 *
 * This function determines the status of the power switch by checking various hardware and software conditions.
 * It handles debounce logic, lock timer, and checks for power button press events. Additionally, it supports
 * conditional handling for Type-C Power Delivery (PD) alternate modes, depending on compile-time configuration.
 *
 * @note The function uses several compile-time flags:
 *       - LOCK_PWRSW_DISCONNECT_MODE: Enables lock timer logic for the power switch.
 *       - TYPEC_PD_SUPPORT, TYPEC_PD_TYPE, IFX_PD, RTK_PD, HP_ALT_MODE_SUPPORT: Enable Type-C PD alternate mode checks.
 *
 * @return UINT8
 *         - 1 if the power switch is considered active/on.
 *         - 0 if the power switch is considered inactive/off.
 */
UINT8 GetPSWStatus(void)
{
#if ((TYPEC_PD_TYPE & (IFX_PD | RTK_PD)) && HP_ALT_MODE_SUPPORT)
	UINT8 u8_pd_port = 0;
#endif
	UINT8 new_state = 0;
#ifdef LOCK_PWRSW_DISCONNECT_MODE

	if (u16LOCK_PSW_TIMER)
	{
		new_state = 0;
		u16LOCK_PSW_TIMER --;
		return new_state;
	}

#endif

	if (IS_MASK_SET(u8EC_PwrBtn_Init_Status, PWRbuttonPressed))
	{
		EVT_RamDebug(0x84);
		new_state = 1;
		PSW_DEBOUNCE = T_PSW_DEBOUNCE;
		CLEAR_MASK(u8EC_PwrBtn_Init_Status, PWRbuttonPressed);
	}
	else
	{
		new_state = Read_NBSW();
#if (TYPEC_PD_SUPPORT)
#if ((TYPEC_PD_TYPE & (IFX_PD | RTK_PD)) && HP_ALT_MODE_SUPPORT)

		if ((System_Pd_type == IFX_PD) || (System_Pd_type == RTK_PD))
		{
			if (!new_state)
			{
				for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
				{
					if (IS_MASK_SETS(PD_User_AltMode_Info[u8_pd_port],0x9F))
					{
						new_state = 1;
						u8_pd_port = PD_PortAll+1;
					}
				}
			}
		}

#endif
#endif	/* (TYPEC_PD_SUPPORT) */
	}

	return new_state;
}

/**
 * @brief Checks if HDMI input is detected or active.
 *
 * This function determines whether an HDMI input is present or active based on several
 * conditions, including the system's power delivery (PD) type, PD port status, alternate
 * mode status, and device flags. It supports multiple PD controller types (TI_PD, CYPRESS_PD, RTK_PD)
 * and checks for HDMI plug-in status and alternate mode (such as DisplayPort over USB-C).
 *
 * @return UINT8 Returns 1 if HDMI input is detected or active, otherwise returns 0.
 */
UINT8 Check_HDMI_IN(void)
{
	UINT8 i;

	if (IS_MASK_SET(u8EVENT_STATUS, evt_lid))
	{
		/* Lid Close */
#if (TYPEC_PD_TYPE & TI_PD)
		if (System_Pd_type == TI_PD)
		{
			for (i = 0 ; i < PD_PortAll ; i++)
			{
				if (IS_MASK_SET(asPDDataS[i].DataStat,PdData_HPD)
						|| IS_MASK_SET(asPDDataS[i].DataStat,PdData_DP)
#if (HP_ALT_MODE_SUPPORT)
						|| asHPALTDataS[i].PD_HP_ALT_STATUS.field.HPALTMode
#endif
				   )
				{
					return 1;
				}
			}
		}

#endif
#if (TYPEC_PD_TYPE & (CYPRESS_PD|RTK_PD))

		if ((System_Pd_type == CYPRESS_PD) || (System_Pd_type == RTK_PD))
		{
			for (i = 0 ; i < PD_PortAll ; i++)
			{
				if (IS_MASK_SET(asPDDataS[i].PD_DP_Status,Port_DP_HPD)
#if (HP_ALT_MODE_SUPPORT)
						|| IS_MASK_SET(PD_User_AltMode_Info[i],PD_Type_Of_AltMode)
#endif
				   )
				{
					return 1;
				}
			}
		}

#endif

		if (IS_MASK_SET(u8DEVICE_FLAG1, hdmi_plug_in))
		{
			return 1;
		}

		if (Read_HDMI_In())
		{
			return 1;
		}
	}

	return 0;
}

/**
 * @brief Handles the event when the Power Switch (PSW) button is pressed.
 *
 * This function manages the system's response to a power button press event,
 * including keyboard emulation, system wake-up, and power state transitions.
 * It considers various system states (S0, S3, S5, DS5), battery and adapter
 * conditions, and platform-specific features such as Type-C PD, HDMI, and
 * battery safety mechanisms.
 *
 * Main operations:
 * - Emulates keyboard power button press if in factory mode.
 * - Handles CATERR detection if enabled.
 * - Checks lid status, HDMI input, and Type-C PD power button status to determine
 *   if the power button event should be processed.
 * - Depending on the current system power state, initiates appropriate power-on
 *   or wake-up sequences, including battery and adapter safety checks.
 * - Manages quick web mode and platform-specific wake-up sources.
 * - Handles special cases for battery ship mode and modern standby.
 * - Sends debug messages if UART debug is enabled.
 *
 * Platform-specific features and macros are conditionally compiled based on
 * configuration flags.
 */
void PSWPressed(void)
{
	if (IS_MASK_SET(u8FACTORY_MODE, FnKeyScanCode))
	{
		/* keyboard power button */
		e0_prefix_code(0x66, MAKE_EVENT);
		e0_prefix_code(0x66, BREAK_EVENT);
		return;
	}

#if (CATERR_DETECTION)

	if (SystemIsS0 || SystemIsS3)
	{
		if (Read_Caterr())
		{
			u8CatErr_Assert = 0x01;
		}
	}

#endif
#if (TYPEC_PD_TYPE & TI_PD)
	TiPDSetPortRole();
#endif /*TYPEC_PD_SUPPORT */

	if (IS_MASK_CLEAR(u8EVENT_STATUS, evt_lid)		/* Lid open */
#if (TYPEC_PD_TYPE & RTK_PD)	// 20240313 NEED TO CHECK
			|| RtkPDGetPowerButtonPressed()
#endif
#if (LID_OFF_PWRON_HDMI_SUPPORT)
			/* Lid Close HDMI Plug IN or Display Dongle Plug IN */
			|| Check_HDMI_IN()
#endif
#if ((TYPEC_PD_TYPE & TI_PD) && HP_ALT_MODE_SUPPORT)
			/* Hook's power button has been pressed */
			|| TiPDGetPowerButtonPressed()
#endif
	   )
	{
		u16PSW_Timer = T_PSWOFF;	/* initialize counter */
#ifdef SUP_26C1_SHUTDOWN_MODE

		if (u8SHUTDOWN_CAUSE == SC_ExtWatchDog_by_PWR_BTN)
		{
			GCR11 = DEFAULT_RESET_WDT_TIME; 			// set WDT 1 reset counter 11s
			SET_MASK(GCR9, BIT2);	// enable PWSW1EN2
		}

#endif

		switch (u8System_Pwr_State)
		{
		case SYSTEM_DS5 :
		case SYSTEM_S5 :
			/*
			 * system in power off (S5/DS5)
			 */
#if (!BAT_CHARGER_SUPPORT)
			if (IS_MASK_SET(u8PowerSeq_Flag, PCH_Power_On))
			{
				PF_DNBSWON_ON();
			}
			else
			{
				/*
				 * wakeup system from turn on S5_ON power
				 */
				Oem_TriggerS5S0();
			}

			SET_MASK(u8SYS_WAKE_SOURCE, pwrbtn_wake);
			CLEAR_MASK(u8POWER_FLAG3, quick_web_en);
#else
#if (HP_BAT_SAFETY_SUPPORT)

			if (IS_MASK_SET(u8BAT1_Safty_Status, SafyChgLock)
					&& (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin) && ((u8BAT1_RSOC <= 10) || (u16BAT1_Temp > T_SMB_58))))
			{
				if (u8BAT_LOW_LED_Time == 0x00)
				{
					u8BAT_LOW_LED_Time = 0x0F;
				}
			}
			else if (IS_MASK_CLEAR(u8BAT1_Safty_Status, SafyChgLock)
					 && (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in) && ((u8BAT1_RSOC <= u8BAT_BOOT_CAP) || (u16BAT1_Temp > T_SMB_58))))
#else
			if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in)
					&& (IS_MASK_CLEAR(u8BAT1_MISC3, bat1_valid) || (u8BAT1_RSOC <= u8BAT_BOOT_CAP) || (u16BAT1_Temp > T_SMB_58)))
#endif
			{
				if (u8BAT_LOW_LED_Time == 0x00)
				{
					u8BAT_LOW_LED_Time = 0x0F;
				}
			}
			else
			{
				if (BRAM[55] == 0x55)
				{
					BRAM[55] = 0x00;
					/* To trigger system auto power on */
					BRAM[63] = 0x55;
					/* To trigger system auto power on */
					ExternalWDTNow();
				}

				if (IS_MASK_SET(u8PowerSeq_Flag, PCH_Power_On))
				{
					/*
					 * Assert Power button low to wakeup system if S5_ON power
					 */
					PF_DNBSWON_ON();
				}
				else
				{
					if (CheckSystemAdpTooSmall_PWR_ON()
							&& IS_MASK_SET(u8POWER_FLAG1, adapter_pin)
							&& IS_MASK_CLEAR(u8POWER_FLAG1,power_on))
					{
						if ((u8BAT1_RSOC > u8BAT_BOOT_CAP) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
						{
							Oem_TriggerS5S0();
						}
					}
					else
					{
						Oem_TriggerS5S0();
					}
				}

				SET_MASK(u8SYS_WAKE_SOURCE, pwrbtn_wake);
#if (EC_S5_KEYSCAN_OFF_SUPPORT)
				SetDelayDoPowerSeqTime(100);
				Enable_Any_Key_Irq();
#endif
				CLEAR_MASK(u8POWER_FLAG3, quick_web_en);
#if (HP_BAT_SHIP_MODE_23C1)

				if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
				{
					if (u8BAT1_SHIP_MODE_STEP != Bat_Ship_mode_Stop)
					{
						ClearShipStorageModeFailStatus();
						u8BAT1_SHIP_MODE_STEP = Bat_Ship_mode_Stop;
					}
				}

#endif
			}

#endif
			break;

		case SYSTEM_S3 :
			/*
			 * System in S3
			 */
#ifdef AMD_MODERN_STANDBY_S3
			SET_MASK(u8SYS_WAKE_SOURCE, pwrbtn_wake);
			WakeUpReasonFIFO(u8SYS_WAKE_SOURCE);
#endif
			PF_DNBSWON_ON();
			break;

		case SYSTEM_S0 :
			/*
			 * System in S0
			 */
#if HP_PLN_SUPPORT
			NVMe_SSD_PLN_Mode(pln_Mode_pwrsw_press);
#endif

			if (IS_MASK_SET(u8POWER_FLAG2, quickweb_mode))
			{
				/*
				 * in Quick Web mode, send Q-Event to turn on Web
				 */
				ECQEvent(Q_SMART_ON, SCIMODE_NORMAL);
			}

			if (u8BIOS_CMD != 0x5E)
			{
#ifdef AMD_MS_WAKE_DEBUG

				if (IS_MASK_SET(u8KBLed_Event,CS_Leave_LED)
						&& IS_MASK_CLEAR(u8SYS_WAKE_SOURCE, pwrbtn_wake))
				{
					WakeUpReasonFIFO(0x03);
				}

#endif
#ifdef SUP_26C1_SHUTDOWN_MODE
				// For 26C1 Microsoft Long Power Button function
				ECQEvent(Q_PWR_BTN_PRESS, SCIMODE_NORMAL);
#endif
				PF_DNBSWON_ON();
			}

			break;

		default :
			break;
		}

#if ((TYPEC_PD_TYPE & TI_PD) && HP_ALT_MODE_SUPPORT)
		TiPDSetPowerButtonRelease();
#endif
	}

#ifdef UART_DEBUG
	TxMsg_Powerbutton(1);
#endif /* UART_DEBUG */
}

/**
 * @brief Handles the release event of the Power Switch (PSW).
 *
 * This function is called when the power switch is released. It performs the following actions:
 * - Resets the PSW timer counter if the BIOS command is not 0x5E.
 * - If the system power state is not S5 to S0 transition, it triggers the power switch off function.
 * - If HP_TWO_STEPS_RESET_TIMER is enabled:
 *   - Clears the first reset timer flag.
 *   - Resets the watchdog timer to its default value if it has changed, and logs the event for debugging.
 * - If HP_PLN_SUPPORT is enabled:
 *   - Sets the NVMe SSD to the appropriate power loss notification (PLN) mode for PSW release.
 * - If UART_DEBUG is enabled:
 *   - Sends a debug message indicating power button release.
 * - If HP_PWRBTN_RESET_RTC is enabled:
 *   - Checks and clears the two-step reset timer signature in BRAM.
 *
 * This function is typically used in embedded systems for power management and event handling.
 */
void PSWReleased(void)
{
	if (u8BIOS_CMD != 0x5E)
	{
		u16PSW_Timer = 0;       	/* reset counter */

		if (u8System_Pwr_State != SYSTEM_S5_S0)
		{
			/*
			 * release when system SLP_S3#/SLP_S4#/SLP_S5# ready
			 */
			PF_DNBSWON_OFF();
#ifdef SUP_26C1_SHUTDOWN_MODE
			// For 26C1 Microsoft Long Power Button function
			ECQEvent(Q_PWR_BTN_RELEASE, SCIMODE_NORMAL);
#endif
		}

#if (HP_TWO_STEPS_RESET_TIMER)
		CLEAR_MASK(u8HP_2nd_Reset_Time_Flag, FIRST_RESET_TIMER_SET_DONE);

		if (GCR11 != DEFAULT_RESET_WDT_TIME)
		{
			/* reset PWSW1EN2 */
			SET_MASK(GCR9, BIT2);
			GCR11 = DEFAULT_RESET_WDT_TIME;
			/* Indicator whether it has run time changed */
			EVT_RamDebug(0x5A);
		}

#endif
#if HP_PLN_SUPPORT
		NVMe_SSD_PLN_Mode(pln_Mode_pwrsw_release);
#endif
#ifdef UART_DEBUG
		TxMsg_Powerbutton(0);
#endif /* (UART_DEBUG) */
	}

#if (HP_PWRBTN_RESET_RTC)

	if (BRAM[HP_TWO_STEPS_RESET_TIMER_BRAM_ADDR] == BRAM_SET_SIGNATURE)
	{
		BRAM[HP_TWO_STEPS_RESET_TIMER_BRAM_ADDR] = BRAM_CLR_SIGNATURE;
	}

#endif
}

/**
 * @brief Handles the power switch (PSW) override logic and related power button events.
 *
 * This function manages the system's response when the power switch (PSW) is overridden,
 * particularly handling cases where the lid is open, the power button has been pressed,
 * and specific timer-based events occur. It supports various configurations such as
 * Type-C Power Delivery (PD), HP alternate mode, and two-step reset timers.
 *
 * Main responsibilities:
 * - Determines if the PSW override logic should execute based on event and BIOS command status.
 * - Checks for power button assertions via hardware or PD alternate mode.
 * - Handles timer countdown for power button hold duration and triggers system shutdown
 *   or reset sequences when the timer expires.
 * - Manages power button assertion/deassertion for PD ports when applicable.
 * - Supports two-step reset mode, including timer-based state transitions and watchdog resets.
 * - Integrates with platform-specific features like NVMe SSD PLN mode and hardware reset support.
 *
 * Conditional compilation is used extensively to support different hardware configurations
 * and feature sets.
 */
void PSWOverrided(void)
{
#if ((TYPEC_PD_TYPE & TI_PD) && HP_ALT_MODE_SUPPORT)
	UINT8 u8_pd_port;
#endif

	if (IS_MASK_CLEAR(u8EVENT_STATUS, evt_lid) && (u8BIOS_CMD != 0x5E))
	{
		/* LID open */
		if ((IS_MASK_SET(u8EVT_Status1, Wait_PSW_Off))
				/* power button was pressed */
#if ((TYPEC_PD_TYPE & TI_PD) && HP_ALT_MODE_SUPPORT)
				|| asHPALTDataS[PD_Port1].PD_HP_HOOK_STATUS.field.PWRBTN_ASSERT
#if (PD_PortAll >= 2)
				|| asHPALTDataS[PD_Port2].PD_HP_HOOK_STATUS.field.PWRBTN_ASSERT
#endif
#endif
		   )
		{
#if HP_PLN_SUPPORT
			NVMe_SSD_PLN_Mode(pln_Mode_pwrsw_hold);
#endif

			if (u16PSW_Timer != 0)
			{
#ifdef PWRSW_8S_HWRST_SUPPORT

				if (((IS_MASK_SET(u8EVT_Status1, Wait_PSW_Off)))
#if ((TYPEC_PD_TYPE & TI_PD) && HP_ALT_MODE_SUPPORT)
						|| (asHPALTDataS[PD_Port1].PD_HP_HOOK_STATUS.field.PWRBTN_ASSERT)
#if (PD_PortAll >= 2)
						|| (asHPALTDataS[PD_Port2].PD_HP_HOOK_STATUS.field.PWRBTN_ASSERT)
#endif
#endif /* (PWRSW_8S_HWRST_SUPPORT) */
				   )
				{
				}

#endif

				/*
				    ACPI MODE : passed 11 second
				           DOS: passed  5 second
				*/
				if (--u16PSW_Timer == 0)
				{
					/* time out */
#if ((TYPEC_PD_TYPE & TI_PD) && HP_ALT_MODE_SUPPORT)
					if (System_Pd_type == TI_PD)
					{
						for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
						{
							if (asHPALTDataS[u8_pd_port].PD_HP_HOOK_STATUS.field.PWRBTN_ASSERT)
							{
								asHPALTDataS[u8_pd_port].PD_HP_HOOK_STATUS.field.PWRBTN_DEASSERT = 1;
								asHPALTDataS[u8_pd_port].PD_HP_HOOK_STATUS.field.PWRBTN_ASSERT = 0;
								asHPALTDataS[u8_pd_port].PD_HP_HOOK_PWRBTN_ASSERT_DURATION.field.Enable = 0;
							}
						}
					}

#endif
					Oem_TriggerS0S5(SC_4SEC, TurnOffRVCC);
#if (HP_TWO_STEPS_RESET_TIMER)

					if (IS_MASK_CLEAR(u8HP_2nd_Reset_Time_Flag, FIRST_RESET_TIMER_SET_DONE))
					{
						BRAM[HP_TWO_STEPS_RESET_TIMER_BRAM_ADDR] = BRAM_SET_SIGNATURE;
						u8EC_WDT_Reset = 1;
					}

#endif
				}
			}
		}
	}

#if (HP_TWO_STEPS_RESET_TIMER)

	if (IS_MASK_SET(u8HP_2nd_Reset_Time_Flag, FIRST_RESET_TIMER_SET_DONE))
	{
		if (!Read_NBSW())
		{
			if (u8PwrBtn_ReleaseTimer < PWR_BTN_RELEASE_TIME)
			{
				u8PwrBtn_ReleaseTimer++;
			}
			else
			{
				CLEAR_MASK(u8HP_2nd_Reset_Time_Flag, FIRST_RESET_TIMER_SET_DONE);

				if (GCR11 != DEFAULT_RESET_WDT_TIME)
				{
					SET_MASK(GCR9, BIT2);
					GCR11 = DEFAULT_RESET_WDT_TIME;
					EVT_RamDebug(0x5B);
				}
			}
		}
		else
		{
			u8PwrBtn_ReleaseTimer = 0;
		}
	}

#endif
}

/**
 * @brief Retrieves the status of Battery 1.
 *
 * This function checks if the battery handshake process has finished.
 * If the handshake is not finished (u8BSHP_WaitFinish != 0), it returns 0.
 * If the handshake is finished, it reads the BAT1 input status using Read_BAT1_In().
 * If Read_BAT1_In() returns true (non-zero), it returns 0; otherwise, it returns 1.
 *
 * @return UINT8 Returns 1 if BAT1 is present and handshake is finished, otherwise returns 0.
 */
UINT8 GetBat1Status(void)
{
	UINT8 new_state = 0;

	if (u8BSHP_WaitFinish != 0)
	{
		new_state = 0;
	}
	else
	{
		if (Read_BAT1_In())
		{
			new_state = 0;
		}
		else
		{
			new_state = 1;
		}
	}

	return new_state;
}


/**
 * @brief Handles the event when Battery 1 is inserted.
 *
 * This function performs necessary configuration and actions when Battery 1 is detected as inserted.
 * If battery charger support is enabled (BAT_CHARGER_SUPPORT), it calls ConfigBATIn() to configure the battery input.
 * If UART debugging is enabled (UART_DEBUG), it sends a debug message using TxMsg_Battery(1).
 */
void Battery1In(void)
{
#if (BAT_CHARGER_SUPPORT)
	ConfigBATIn();
#endif
#ifdef UART_DEBUG
	TxMsg_Battery(1);
#endif /* UART_DEBUG */
}

/**
 * @brief Handles the event when Battery 1 is removed or powered off.
 *
 * This function performs the following actions:
 * - Optionally calls ConfigBATOut() if battery charger support is enabled.
 * - Triggers a power management event in normal SCI mode.
 * - Optionally sends a debug message about the battery status if UART debugging is enabled.
 *
 * Note: The macro WWAN_PWON_OFF() is commented out and not executed.
 */
void Battery1Out(void)
{
	//       WWAN_PWON_OFF();
#if (BAT_CHARGER_SUPPORT)
	ConfigBATOut();
#endif
	ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
#ifdef UART_DEBUG
	TxMsg_Battery(0);
#endif /* UART_DEBUG */
}

/**
 * @brief Retrieves the current status of the LID (cover) switch.
 *
 * This function checks if the system is in LID factory mode by evaluating the
 * 'lid_factory_mode' bit in the 'u8SYS_MISC3' variable. If factory mode is set,
 * it always reports the LID as open (returns 0x00). Otherwise, it reads and returns
 * the actual LID status using the Read_LID() function.
 *
 * @return UINT8 The current LID status:
 *         - 0x00: LID is open (or forced open in factory mode)
 *         - Other values: Actual LID status as returned by Read_LID()
 */
UINT8 GetLID_Status(void)
{
	UINT8 new_state = 0;

	if (IS_MASK_SET(u8SYS_MISC3,lid_factory_mode))
	{
		/* always report LID open */
		new_state = 0x00;
	}
	else
	{
		new_state = Read_LID();
	}

	return new_state;
}

/**
 * @brief Handles the quick lid close event.
 *
 * This function performs the necessary operations when the lid is closed quickly:
 * - Resets the lid delay control timer for TS (Touch Screen).
 * - Turns off the touch screen power.
 * - Disables the touch screen enable flag.
 * - Resets the lid delay control timer for TP (Touch Pad).
 * - Disables the touch pad.
 * - Marks that the disable scan code has already been sent.
 * - Sets the flag indicating the keyboard is disabled due to lid close.
 * - Logs the event for debugging purposes.
 *
 * Note: The call to generate a quick lid close event (ECQEvent) is commented out.
 */
void LID_Close_Qk(void)
{
	u8LidDly_Ctrl_TS = T_TS_LID_CLOSE;

	/* turn off TS power. */
	if (u8LidDly_Ctrl_TS == 0)
	{
		TS_EN_OFF();
		CLEAR_MASK(u8PLATFORM_MISC, touch_screen_en);
	}

	u8LidDly_Ctrl_TP = 0;
	/* disable TP */
	TP_DISABLE_ON();
	/* 1: already send disable scan code. */
	SET_MASK(u8KBTP_MISC1,tpd_send_ok);
	/* 0x03C8 bit0 : KB disable by Lid close. */
	SET_MASK(u8KBTP_MISC2,kb_disable_by_lid);
	EVT_RamDebug(0x50);
	//	ECQEvent(Q_QUICK_LID_CLOSE_EVENT, SCIMODE_NORMAL);
}

/**
 * @brief Handles the actions required to close the LID (laptop lid).
 *
 * This function performs all necessary operations when the LID is closed, including:
 * - Calling hardware-specific close routines.
 * - Turning off various LEDs (Num Lock, Caps Lock, Touchpad, Function Lock, and optionally Keyboard Power LED).
 * - If the system is in S0 (working) state:
 *   - Sets event pending flags if ACPI OS is present.
 *   - Queues a LID switch event for the EC (Embedded Controller).
 *   - Sets the keyboard backlight off event due to LID closure.
 *   - If AMD MS Wake Debug is enabled, checks for specific wake conditions and logs the wake-up reason.
 *
 * Conditional compilation is used to include or exclude features based on defined macros.
 */
void LID_Close(void)
{
	LID_Close_Qk();
#ifndef SUP_LID_DISABLE
	LID_CONTROL_Close();
#endif
	NUMLED_OFF();
	CAPLED_OFF();
	TP_LED_OFF();
	FNLK_LED_OFF();
#ifdef SUP_KB_LED_PWR
	KB_LED_PWR_OFF();
#ifdef SUP_KB_LED_PWR_DEBUG
	RamDebug(0xCB);
	RamDebug(0x08);
#endif
#endif

	if (SystemIsS0)
	{
		if (IS_MASK_SET(u8SYS_MISC1,acpi_os))
		{
			SET_MASK(u8EVENT_PENDING,evt_lid_change);
		}

		ECQEvent(Q_LID_SWITCH_EVENT, SCIMODE_NORMAL);
		SET_MASK(u8KBLed_Event,KB_BL_OFF_BY_Lid);
#ifdef AMD_MS_WAKE_DEBUG

		if (IS_MASK_SET(u8KBLed_Event,CS_Leave_LED)
				&& IS_MASK_CLEAR(u8SYS_WAKE_SOURCE,lid_wake))
		{
			WakeUpReasonFIFO(0x15);
		}

#endif
	}

#ifdef WIN11_24H2_WAKE_EVENT

	if (SystemIsS3)
	{
		/*
		 * AMD suggestion use Q-Event to notify system when lid status
		 * change in M.S
		 */
		ACPI_Gen_Int(QEVENT_SCI);
		SET_MASK(u8SYS_WAKE_SOURCE,lid_wake);
#ifdef AMD_MS_WAKE_DEBUG
		WakeUpReasonFIFO(0x11);
#else
		WakeUpReasonFIFO(u8SYS_WAKE_SOURCE);
#endif
	}

#endif
	EVT_RamDebug(0xA1);
#ifdef HP_BAT_STORAGE_MODE
#if (EC_ROM_LOG_SUPPORT)

	if (SystemIsS4 || SystemIsS5 || SystemIsDS5)
	{
		u8Check_Resume_Ren1 = EC_BatRomLog[1];
		ECBTemp2 = EC_BatRomLog[u8Check_Resume_Ren1+1];
		ECBTemp3 = (ECBTemp2&0xF0) >> 4;
		ECBTemp4 = (ECBTemp2&0x0F);

		if (((ECBTemp3==StorgeEnterFromFACmd)
				|| (ECBTemp3==StorgeEnterFromReEnter)
				|| (ECBTemp3==StorgeEnterFromHotkey))
				&& (ECBTemp4 ==StorgeExitFromLid))
		{
			if (u8BAT1_STORAGE_MODE_STEP == Bat_Storage_mode_Stop)
			{
				u8Check_Resume_Ren3 = 100;
			}
		}
	}

#endif
#endif

	if (u8HOST_CS_FLAG)
	{
		LED_DimmingMode_Disable();
	}

#ifdef UART_DEBUG
	TxMsg_Lid(1);
#endif /* UART_DEBUG */
}

/**
 * @brief Handles the system actions required when the laptop lid is opened.
 *
 * This function performs a series of hardware and software actions when the lid is opened,
 * including enabling/disabling LEDs (power, caps lock, num lock, FN lock, touchpad),
 * synchronizing LED states with keyboard commands, enabling touchpad and touchscreen,
 * managing wake events, and handling special cases for different power states (S0, S3, S4, S5).
 *
 * Key operations:
 * - Opens LID control if not disabled.
 * - Resets resume check flag.
 * - If system is in S0 and not in factory LED test mode, updates LED states based on current data.
 * - Handles FN lock LED state depending on action key mode and model.
 * - Manages touchpad LED and enables touchpad wake if required.
 * - For AMD Modern Standby, ensures touchpad is enabled after lid open.
 * - If system is in S0, enables touchscreen and sets related flags/events.
 * - If system is in S3 and not in quickweb mode, triggers wake events and enables LED dimming.
 * - If system is not in S3, disables LED dimming and sets power LED GPIO.
 * - Clears keyboard backlight off-by-lid event.
 * - For HP models with auto wake, manages auto-resume from S4/S5 based on system flags and driver status.
 * - Optionally sends debug messages over UART if enabled.
 *
 * @note This function is highly platform and configuration dependent, with many conditional
 *       compilation options for different hardware models and features.
 */
void LID_Open(void)
{
#ifndef SUP_LID_DISABLE
	LID_CONTROL_Open();
#endif
	u8Check_Resume_Ren3 = 0;
#ifdef SUP_KB_LED_PWR

	if (u8HOST_CS_FLAG)
	{
		SET_MASK(u8KBLed_Event, CS_Leave_LED);
	}

#endif

	if ((SystemIsS0)&&(!u8HOST_CS_FLAG))
	{
#ifdef SUP_KB_LED_PWR
		KB_LED_PWR_ON();
#ifdef SUP_KB_LED_PWR_DEBUG
		RamDebug(0xCC);
		RamDebug(0x08);
#endif
#endif

		if (IS_MASK_CLEAR(u8FACTORY_LED_TEST1,factory_led_mode))
		{
			/*
			 * Fix caps lock LED would flash once when open lid with caps
			 * lock LED turn on
			 */

			/* Sync. caps lock led from keyboard command */
			if (Led_Data_CAPS)
			{
				CAPLED_ON();
			}
			else
			{
				CAPLED_OFF();
			}

			if (Led_Data & BIT1)
			{
				NUMLED_ON();
			}
			else
			{
				NUMLED_OFF();
			}

			FnLock_LED_Control();

			if (IS_MASK_CLEAR(u8POWER_FLAG3, touchpad_disable))
			{
				TP_LED_OFF();
			}
			else
			{
				TP_LED_ON();
			}
		}
	}

#ifdef HP_CONNECTEDSTANDBY
	u16PanelOff_LEDOff_Time = 0;
#endif
#ifdef AMD_MODERN_STANDBY_S3

	/*
	 * AMD KR platfrom find touchpad disable after lid open and the system
	 * resume fail from MS with bugcheck 0x10080804
	 * - BIOS add WA to clear EC MS flag
	 * - EC enable touchpad after lid open
	 */
	if (IS_MASK_CLEAR(u8POWER_FLAG3, touchpad_disable))
	{
		u8LidDly_Ctrl_TP = 0;
		/* enable TP wake */
		TP_DISABLE_OFF();
		/* 0: already send */
		CLEAR_MASK(u8KBTP_MISC1,tpd_send_ok);
	}

#endif

	if (SystemIsS0)
	{
#if (HP_X360_MODEL)

		if (IS_MASK_CLEAR(u8EVENT_STATUS,evt_kbc_disable))
#elif (HP_GAMING_MODEL)
		if (IS_MASK_CLEAR(u8POWER_FLAG3, touchpad_disable))
#endif
		{
			u8LidDly_Ctrl_TP = 0;
			/* enable TP wake */
			TP_DISABLE_OFF();
			/* 0: already send */
			CLEAR_MASK(u8KBTP_MISC1,tpd_send_ok);
		}

		u8LidDly_Ctrl_TS = T_TS_LID_OPEN;

		if (u8LidDly_Ctrl_TS == 0)
		{
			TS_EN_ON();
			SET_MASK(u8PLATFORM_MISC, touch_screen_en);
		}

		if (IS_MASK_SET(u8SYS_MISC1,acpi_os))
		{
			SET_MASK(u8EVENT_PENDING,evt_lid_change);
		}

		ECQEvent(Q_LID_SWITCH_EVENT, SCIMODE_NORMAL);
#ifdef AMD_MS_WAKE_DEBUG

		if (IS_MASK_SET(u8KBLed_Event,CS_Leave_LED)
				&& IS_MASK_CLEAR(u8SYS_WAKE_SOURCE,lid_wake))
		{
			WakeUpReasonFIFO(0x05);
		}

#endif
	}

	EVT_RamDebug(0xB1);
	/* 1: KB disable by Lid close. */
	CLEAR_MASK(u8KBTP_MISC2,kb_disable_by_lid);

	if (SystemIsS3)
	{
		if (IS_MASK_CLEAR(u8POWER_FLAG2,quickweb_mode))
		{
			SET_MASK(u8SYS_WAKE_SOURCE,lid_wake);
			WakeUpReasonFIFO(u8SYS_WAKE_SOURCE);
#ifdef WIN11_24H2_WAKE_EVENT
			/*
			 * AMD suggestion use Q-Event to notify system when lid status
			 * change in M.S
			 */
			ACPI_Gen_Int(QEVENT_SCI);
#else
			/* If support wake from S3 via LID */
			PulseSBPowerButton(T_MS_WAKE);
#endif
		}

		LED_DimmingMode_Enable();
	}
	else
	{
		LED_DimmingMode_Disable();
		PWRLED1_GPIO();
	}

	CLEAR_MASK(u8KBLed_Event,KB_BL_OFF_BY_Lid);
#ifdef HP_LID_AUTO_WAKE_24C2

	if ((SystemIsS5 || SystemIsS4)
			&& IS_MASK_SET(u8SYSTEM_STATUS,LID_auto_Resume_Enable)
			//&& IS_MASK_SET(SYS_FLAG,MPMState)
			&& IS_MASK_CLEAR(u8BIOS_OPTION_MODE, thermal_factory_mode)		// MPM unlock
			&& IS_MASK_CLEAR(u8SYSTEM_FLAG3,HP_BCU_ignoreResume))	// BCU ignore
	{
		SET_MASK(u8LID_WAKE_Debug,lid_wake_enable);

		// When ��HP system power state notification�� driver is not presented in DM or working improperly.
		// BIOS cannot receive power state notification from driver,
		// then the system would resume from both of S4 and S5 automatically when lid is opened.
		if (IS_MASK_SET(u8SYSTEM_STATUS,LID_auto_Resume_driver)
				&& IS_MASK_CLEAR(u8SYSTEM_STATUS,LID_auto_Resume_Notify))
		{
			// do nothing.
			SET_MASK(u8LID_WAKE_Debug,lid_wake_driver);
		}
		else
		{
			CLEAR_MASK(u8SYSTEM_STATUS,LID_auto_Resume_Notify);
			SET_MASK(u8EC_PSW, ec_automation);
			SET_MASK(u8LID_WAKE_Debug,lid_wake_on);
			u8AUTOMATION_RESUME = 1;
		}
	}

#endif
#ifdef UART_DEBUG
	TxMsg_Lid(0);
#endif /* UART_DEBUG */
}

/**
 * @brief Handles the LID_NC (Lid No Changed) event.
 *
 * This function is intended to be called when the lid is detected as no changed.
 * Currently, the function is empty and serves as a placeholder for future implementation.
 */
void LID_NC(void)
{
}

/**
 * @brief Retrieves the current status of the BARREL input.
 *
 * This function determines the BARREL input status based on compile-time configuration macros.
 * Depending on the values of HP_NEW_ACIN_FLOW and TYPEC_PD_CHARGER, it calls either Read_Barrel_In()
 * or Read_ACIN() to obtain the status.
 *
 * @return UINT8 The current status of the BARREL input.
 */
UINT8 GetBARREL_Status(void)
{
	UINT8 new_state;
#if (HP_NEW_ACIN_FLOW)
#if (TYPEC_PD_CHARGER)
	new_state = Read_Barrel_In();
#else
	new_state = Read_ACIN();
#endif
#else
	new_state = Read_Barrel_In();
#endif	/* end of (HP_NEW_ACIN_FLOW) */
	return new_state;
}

/**
 * @brief Handles the detection of a new AC input via the barrel connector.
 *
 * This function is called when a new AC input is detected. It sets the
 * redetection flag for the adapter ID, resets the barrel detection timer,
 * and clears the 'adapter ID unknown' flag in the power status register.
 * If UART debugging is enabled, it also sends a debug message indicating
 * the barrel event.
 *
 * @note This function is only compiled if HP_NEW_ACIN_FLOW is enabled.
 */
#if (HP_NEW_ACIN_FLOW)
void BarrelACIn(void)
{
	u8Redetect_Adp_Id = 1;
	u16Barrel_detect_Time = 0;
	CLEAR_MASK(u8POWER_FLAG1, adpid_unknown);
#ifdef UART_DEBUG
	TxMsg_Barrel(1);
#endif /* end of (UART_DEBUG) */
}

/**
 * @brief Checks the Barrel adapter ID and updates related status and events.
 *
 * This function periodically checks the Barrel adapter's identification by reading
 * the ADC value and processing the detection logic. If the adapter ID needs to be
 * redetected (`u8Redetect_Adp_Id` is set), it increments a detection timer. If the
 * timer exceeds 300 cycles, the adapter is marked as unknown, relevant status flags
 * are set, and an event is triggered. Otherwise, every 50 cycles, the function attempts
 * to detect the Barrel Smart ID. If a valid voltage is detected, it updates status flags,
 * disables further redetection, and, if the detected wattage is sufficient, calls
 * the `Adp150_IN()` function.
 *
 * Macros and flags are used to handle different adapter types and power sources,
 * including conditional handling for Type-C PD chargers.
 *
 * Barrel Adapter Unit Definitions
 *  - Barrel Adapter u32Adp_Watt unit is 0.5W (W*2)
 *  - Barrel Adapter Voltage unit is 50mV (V*1000 /50)
 *  - Barrel Adapter Current unit is 10mA (W*1000 /19.0(V) /10)
 *
 * Barrel Adapter Control Flow
 *  - (AdP_PowerSource@u8Barrel_Status3 = 1)
 * 		=> (Adp_PowerEnable@u8Barrel_Status3 = 1)
 *    	=> (Adp_PortEnable@u8Barrel_Status3 = 1)
 */
void Barrel_ID_Check(void)
{
	UINT8 Temp_AD_TYPE_ADC;
	Temp_AD_TYPE_ADC = (UINT8)(Read_AD_TYPE()/4);

	if (u8Redetect_Adp_Id)
	{
		if (++u16Barrel_detect_Time > 300)
		{
			u8Redetect_Adp_Id = 0;
			u8SMART_ADAPTER_STATUS = ADP_WMI_Unknow;
			SET_MASK(u8POWER_FLAG1, adpid_unknown);
			ECQEvent(Q_SMART_ADP_UNKNOWN_MSG, SCIMODE_NORMAL);
		}
		else
		{
			if ((u16Barrel_detect_Time%50) == 0)
			{
				GetBarrelSmartId(Temp_AD_TYPE_ADC, TRUE);

				if (u16Barrel_Volt != 0)
				{
					u8Redetect_Adp_Id = 0;
#if (TYPEC_PD_CHARGER)
					SET_MASK(u8Barrel_Status3, Adp_PowerSource);
					SET_MASK(u8Barrel_Status3, Adp_PowerEnable);
#else
					SET_MASK(u8EVT_Status1, GetBarrel_ID);
#endif

					if ((u16Barrel_Watt/2) >= 130) // 150 -> 130
					{
						Adp150_IN();
					}
				}
			}
		}
	}
}

/**
 * @brief Handles the event when the barrel adapter is disconnected.
 *
 * This function resets the barrel adapter type and clears various status flags
 * related to the barrel adapter, power source, and detection. It also resets
 * detection timers and flags, and invokes protection mechanisms if the S5 state
 * is detected. Optionally, it sends a debug message if UART debugging is enabled.
 *
 * Actions performed:
 * - Resets barrel adapter type to default.
 * - Clears status flags for power source, power enable, and port enable.
 * - Resets redetection and detection time variables.
 * - Clears event and power flags related to barrel adapter identification.
 * - Invokes barrel out protection if S5 state is active.
 * - Sends debug message if UART_DEBUG is defined.
 */
void BarrelACOut(void)
{
	SetBarrelAdapterType(0,0,0);
	CLEAR_MASK(u8Barrel_Status3, (Adp_PowerSource + Adp_PowerEnable + Adp_PortEnable));
	//u8ByPass_Step = 0x00;
	u8Redetect_Adp_Id = 0;
	u16Barrel_detect_Time = 0;
	CLEAR_MASK(u8EVT_Status1, GetBarrel_ID);
	CLEAR_MASK(u8POWER_FLAG1, adpid_unknown);
	CLEAR_MASK(u8PD_Source_Port, source_barrel);

	if (Read_S5_ON())
	{
		HookBarrelOutProtection();
	}

#ifdef UART_DEBUG
	TxMsg_Barrel(0);
#endif
}
#else
/**
 * @brief Handles the detection and processing of the Barrel AC input.
 *
 * This function reads the ADC value for the barrel adapter, determines the smart ID,
 * and sets the adapter type if the detected type exceeds a certain threshold.
 * It also manages status flags related to the barrel adapter's voltage and power source,
 * and triggers additional processing if the detected wattage is above a specified value.
 * Optionally, it can transmit debug information over UART if enabled.
 *
 * Steps performed:
 * 1. Reads and scales the ADC value for the barrel adapter.
 * 2. Determines the smart ID of the barrel adapter.
 * 3. Sets the adapter type if the detected type is greater than ADP_330W_H.
 * 4. If the barrel voltage is zero, clears the barrel-in event status to trigger redetection.
 * 5. Otherwise, sets power source and enable status flags, and calls Adp150_IN() if wattage is high.
 * 6. Optionally sends debug information via UART.
 */
void BarrelACIn(void)
{
	UINT8 Temp_AD_TYPE_ADC;
	Temp_AD_TYPE_ADC = (UINT8)(Read_AD_TYPE()/4);
	GetBarrelSmartId(Temp_AD_TYPE_ADC, TRUE);

	if (Temp_AD_TYPE_ADC > ADP_330W_H)
	{
		/* 390= 19.5v * 1000 / 50 */
		SetBarrelAdapterType(45,390,2360);
	}

	if (u16Barrel_Volt == 0)
	{
		/* Redetect Barrel */
		CLEAR_MASK(u8EVT_Status1, Barrel_In);
	}
	else
	{
		SET_MASK(u8Barrel_Status3, Adp_PowerSource);
		SET_MASK(u8Barrel_Status3, Adp_PowerEnable);

		if ((u16Barrel_Watt/2) >= 130)
		{
			Adp150_IN();
		}
	}

#ifdef UART_DEBUG
	TxMsg_Barrel(1);
#endif /* UART_DEBUG */
}

/**
 * @brief Handles the AC output event for the barrel adapter.
 *
 * This function resets the barrel adapter type, clears relevant status flags
 * (power source, power enable, and port enable), and optionally sends a debug
 * message over UART if debugging is enabled.
 *
 * Note:
 * - The function may interact with hardware registers or status variables.
 * - Some bypass mode handling code is present but commented out.
 */
void BarrelACOut(void)
{
	SetBarrelAdapterType(0,0,0);
	CLEAR_MASK(u8Barrel_Status3, (Adp_PowerSource + Adp_PowerEnable + Adp_PortEnable));
	//BarrelRemoveInBypassMode();
	//u8ByPass_Step = 0x00;
#ifdef UART_DEBUG
	TxMsg_Barrel(0);
#endif /* UART_DEBUG */
}

/**
 * @brief Checks the Barrel ID.
 *
 * This function is intended to perform validation or verification
 * of the Barrel ID. The specific implementation details should
 * be provided according to the system requirements.
 *
 * @note Currently, this function is not implemented.
 */
void Barrel_ID_Check(void)
{
}

#endif /* (HP_NEW_ACIN_FLOW) */

/**
 * @brief Retrieves the current WLAN status.
 *
 * This function calls Read_WWAN_DET() to obtain the current status of the WLAN
 * and returns the result as an unsigned 8-bit integer.
 *
 * @return UINT8 The current WLAN status.
 */
UINT8 GetWLAN_Status(void)
{
	UINT8 new_state = 0;
	new_state = Read_WWAN_DET();
	return	new_state;
}

/**
 * @brief Handles the WWAN (Wireless Wide Area Network) plug-in event.
 *
 * This function checks the current state of the WWAN plug-out flag in the device flags.
 * - If the WWAN is not currently plugged out, it sets the WWAN plug-in flag and clears the plug-out flag.
 * - If the WWAN is currently plugged out, it sets the WWAN re-plug-in flag and clears the plug-out flag.
 *
 * If UART debugging is enabled, it sends a debug message indicating a WWAN event.
 */
void WWAN_IN_Func(void)
{
	if (IS_MASK_CLEAR(u8DEVICE_FLAG2,wwan_plugout))
	{
		SET_MASK(u8DEVICE_FLAG2,wwan_plugin);
		CLEAR_MASK(u8DEVICE_FLAG2,wwan_plugout);
	}
	else
	{
		SET_MASK(u8DEVICE_FLAG2,wwan_Re_plugin);
		CLEAR_MASK(u8DEVICE_FLAG2,wwan_plugout);
	}

#ifdef UART_DEBUG
	TxMsg_WWAN(1);
#endif /* UART_DEBUG */
}

/**
 * @brief Handles the WWAN (Wireless Wide Area Network) plug-out event.
 *
 * This function sets and clears the relevant device flags to indicate
 * that the WWAN module has been unplugged. It also optionally sends
 * a debug message over UART if UART_DEBUG is enabled.
 *
 * Actions performed:
 * - Sets the 'wwan_plugout' flag in u8DEVICE_FLAG2.
 * - Clears the 'wwan_plugin' and 'wwan_Re_plugin' flags in u8DEVICE_FLAG2.
 * - Sends a WWAN debug message if UART debugging is enabled.
 */
void WWAN_OUT_Func(void)
{
	SET_MASK(u8DEVICE_FLAG2,wwan_plugout);
	CLEAR_MASK(u8DEVICE_FLAG2,wwan_plugin);
	CLEAR_MASK(u8DEVICE_FLAG2,wwan_Re_plugin);
#ifdef UART_DEBUG
	TxMsg_WWAN(0);
#endif /* end of (UART_DEBUG) */
}

/**
 * @brief Retrieves the current HDMI status.
 *
 * This function calls Read_HDMI_In() to obtain the current state of the HDMI input
 * and returns the result as an unsigned 8-bit integer.
 *
 * @return UINT8 The current HDMI status.
 */
UINT8 GetHDMI_Status(void)
{
	UINT8 new_state = 0;
	new_state = Read_HDMI_In();
	return new_state;
}

/**
 * @brief Handles the DisplayPort (DP) input event.
 *
 * This function sets the HDMI plug-in flag in the device status and,
 * if UART debugging is enabled, sends a debug message indicating a DP event.
 *
 * Actions performed:
 * - Sets the `hdmi_plug_in` bit in the `u8DEVICE_FLAG1` variable.
 * - If `UART_DEBUG` is defined, calls `TxMsg_Dp(1)` to transmit a debug message.
 */
void DP_IN_Func(void)
{
	SET_MASK(u8DEVICE_FLAG1, hdmi_plug_in);
#ifdef SUP_DPTF_DP_INBAG
	ECQEvent(Q_DPTF_InBag_DP_event, SCIMODE_NORMAL);
#endif 
#ifdef UART_DEBUG
	TxMsg_Dp(1);
#endif /* UART_DEBUG */
}

/**
 * @brief Handles DisplayPort (DP) output events.
 *
 * This function clears the HDMI plug-in flag from the device status,
 * indicating that the HDMI connection status has changed or been reset.
 * If UART debugging is enabled, it also sends a debug message related to DP output.
 *
 * Actions performed:
 * - Clears the 'hdmi_plug_in' flag in 'u8DEVICE_FLAG1'.
 * - If UART_DEBUG is defined, transmits a DP debug message with parameter 0.
 */
void DP_OUT_Func(void)
{
	CLEAR_MASK(u8DEVICE_FLAG1, hdmi_plug_in);
#ifdef SUP_DPTF_DP_INBAG
	ECQEvent(Q_DPTF_InBag_DP_event, SCIMODE_NORMAL);
#endif 
#ifdef UART_DEBUG
	TxMsg_Dp(0);
#endif /* UART_DEBUG */
}

#ifdef AcDc_AutoMode

/**
 * @brief Manages the ACDC auto mode state machine.
 *
 * This function handles the automatic switching between ON and OFF states
 * for ACDC auto mode based on a set of conditions and timers.
 *
 * The function performs the following logic:
 * - Checks if the ACDC auto mode is enabled and if the system is in the correct OS state (S0).
 * - If in auto mode state (`acdc_auto_state` set), it increments the off timer.
 *   When the off timer reaches the threshold (`T_ACDC_AUTO_OFF`), it resets timers and exits auto mode.
 * - If not in auto mode state, it increments the on timer.
 *   When the on timer reaches the threshold (`T_ACDC_AUTO_ON`), it resets timers, enters auto mode, and increments a run counter.
 *
 * Run AC/DC auto test mode routine
 * In ACPI and S0 with 10 min, send Q20 with AC status to notify system
 * enter sleep mode.
 * In ACPI and MS mode, send power button to notify system turn on from M.S
 * The EC will enter sleep mode in Lid auto test mode
 */
void AcDcAutoModeManager(void)
{
	if (IS_MASK_CLEAR(u8EVENT_PENDING,acdc_auto_mode_en))
	{
		return;
	}

	if (IS_MASK_CLEAR(u8SYS_MISC1,acpi_os) || (!SystemIsS0))
	{
		return;
	}

	if (IS_MASK_SET(u8AutoMode_Status,acdc_auto_state))
	{
		if (u16AutoMode_OffTimer < T_ACDC_AUTO_OFF)
		{
			u16AutoMode_OffTimer++;
		}
		else
		{
			u16AutoMode_OffTimer = 0;
			u16AutoMode_OnTimer = 0;
			CLEAR_MASK(u8AutoMode_Status,acdc_auto_state);
		}
	}
	else if (IS_MASK_CLEAR(u8AutoMode_Status,acdc_auto_state))
	{
		if (u16AutoMode_OnTimer < T_ACDC_AUTO_ON)
		{
			u16AutoMode_OnTimer++;
		}
		else
		{
			u16AutoMode_OnTimer = 0;
			u16AutoMode_OffTimer = 0;
			SET_MASK(u8AutoMode_Status,acdc_auto_state);
			u8AutoMode_Run ++;
		}
	}
}
#endif	/* end of AcDc_AutoMode */

#ifdef Lid_AutoMode
/**
 * @brief Manages the automatic mode for the lid based on system and event status.
 *
 * This function checks the status of lid auto mode enable flag and manages the
 * lid auto mode state transitions. It uses timers to debounce or delay the
 * state changes for turning the lid auto mode on or off.
 *
 * Operation:
 * - If lid auto mode is not enabled (`lid_auto_mode_en` not set in `u8EVENT_PENDING`), the function returns immediately.
 * - If the keyboard LED event (`CS_Leave_LED` in `u8KBLed_Event`) is set and lid auto state is active (`lid_auto_state` in `u8AutoMode_Status`):
 *   - Increments the off timer (`u16AutoMode_OffTimer`) until it reaches the threshold (`T_LID_AUTO_OFF`).
 *   - Once the threshold is reached, resets both on and off timers, and clears the lid auto state.
 * - Else, if the system is in S0 state (`SystemIsS0`), ACPI OS is present (`acpi_os` in `u8SYS_MISC1`), and lid auto state is inactive:
 *   - Increments the on timer (`u16AutoMode_OnTimer`) until it reaches the threshold (`T_LID_AUTO_ON`).
 *   - Once the threshold is reached, resets both timers, sets the lid auto state, and increments the auto mode run counter (`u8AutoMode_Run`).
 *
 * Run Lid auto test mode routine
 * In ACPI and S0 with 10 min, send Q8A with Lid status to notify system
 * enter sleep mode.
 * In ACPI and MS mode, send power button to notify system turn on from M.S
 * The EC will enter sleep mode in Lid auto test mode
 *
 * Note:
 * - The function relies on several global variables and macros for state management and bit manipulation.
 */
void LidAutoModeManager(void)
{
	if (IS_MASK_CLEAR(u8EVENT_PENDING,lid_auto_mode_en))
	{
		return;
	}

	if (IS_MASK_SET(u8KBLed_Event,CS_Leave_LED)
			&& IS_MASK_SET(u8AutoMode_Status,lid_auto_state))
	{
		if (u16AutoMode_OffTimer < T_LID_AUTO_OFF)
		{
			u16AutoMode_OffTimer++;
		}
		else
		{
			u16AutoMode_OffTimer = 0;
			u16AutoMode_OnTimer = 0;
			CLEAR_MASK(u8AutoMode_Status,lid_auto_state);
		}
	}
	else if (IS_MASK_SET(u8SYS_MISC1,acpi_os) && SystemIsS0
			 && IS_MASK_CLEAR(u8AutoMode_Status,lid_auto_state))
	{
		if (u16AutoMode_OnTimer < T_LID_AUTO_ON)
		{
			u16AutoMode_OnTimer++;
		}
		else
		{
			u16AutoMode_OnTimer = 0;
			u16AutoMode_OffTimer = 0;
			SET_MASK(u8AutoMode_Status,lid_auto_state);
			u8AutoMode_Run ++;
		}
	}
}
#endif

/*
 * Device insert/remove debounce routine.
 * input:   device_id
 */
const struct _EvtTask EvtTaskTBL[] =
{
	//[*REG]            ,[Flag]         ,[Cunter]                   ,[Press Time]       ,[Release_Time]     ,[read_status]      ,[press]        ,[release]      ,[nochange]
	{&u8EVT_Status1	,	Wait_PSW_Off	,(UINT8 *) &PSW_DEBOUNCE	,T_PSW_DEBOUNCE		,T_PSW_DEBOUNCE		,GetPSWStatus		,PSWPressed		,PSWReleased	,PSWOverrided   },
#ifndef SUPPORT_ACOK_INT
	{&u8POWER_FLAG1,	adapter_pin 	,(UINT8 *) &ADP_DEBOUNCE	,T_AC_DEBOUNCE		,T_AC_DEBOUNCE		,GetAC_Status		,AdapterIn		,AdapterOut 	,AdpSourceCheck },
#else
	{&u8POWER_FLAG1	,	adapter_pin		,(UINT8 *) &ADP_DEBOUNCE	,T_AC_DEBOUNCE		,T_AC_DEBOUNCE_QK	,GetAC_Status		,AdapterIn		,AdapterOut		,AdpSourceCheck },
#endif
	{&u8BAT1_STATUS	,	bat_in			,(UINT8 *) &BAT1_DEBOUNCE	,T_BAT_DEBOUNCE		,T_BAT_DEBOUNCE		,GetBat1Status		,Battery1In		,Battery1Out	,NullEvent      },

#if (HP_X360_MODEL)
	{&u8EVENT_STATUS,	evt_kbc_disable	,(UINT8 *) &GS_DEBOUNCE		,T_DISABLEKB_DEBOUNCE,T_ENABLEKB_DEBOUNCE,GetKB_Status		,KeyboardDisable,KeyboardEnable	,NullEvent      },
#else
	{&u8EVT_Status1	,	DummyFlag		,(UINT8 *) &EVT3_DEBOUNCE	,T_EXTEVT_DEBOUNCE	,T_EXTEVT_DEBOUNCE	,NullReadEvent		,NullEvent		,NullEvent		,NullEvent      },
#endif

	{&u8EVENT_STATUS,	evt_lid			,(UINT8 *) &LID_DEBOUNCE	,T_LID				,T_LID_Release		,GetLID_Status		,LID_Close		,LID_Open		,LID_NC		    },
	{&u8EVT_Status1	,	Barrel_In		,(UINT8 *) &BAR_DEBOUNCE	,T_Barrel_AC		,T_Barrel_AC_OUT	,GetBARREL_Status	,BarrelACIn		,BarrelACOut	,Barrel_ID_Check},
	{&u8EVT_Status1	,	DummyFlag		,(UINT8 *) &EVT6_DEBOUNCE	,T_EXTEVT_DEBOUNCE	,T_EXTEVT_DEBOUNCE	,NullReadEvent		,NullEvent		,NullEvent		,NullEvent      },
#ifndef SUPPORT_ACOK_INT
	{&u8EVENT_STATUS,	adapter_pin_quick,(UINT8 *) &ADPOK_DEBOUNCE,T_AC_DEBOUNCE_QK	,T_AC_DEBOUNCE_QK	,GetACInStatus		,AdapterIn_QK	,AdapterOut_QK	,NullEvent		},
#else
	{&u8EVENT_STATUS,	adapter_pin_quick,(UINT8 *) &ADPOK_DEBOUNCE	,T_AC_DEBOUNCE_QK_OUT,T_AC_DEBOUNCE_QK_OUT,GetACInStatus	,AdapterIn_QK  	,AdapterOut_QK	,NullEvent      },
#endif
	{&u8EVENT_STATUS,	evt_wwan		,(UINT8 *) &RFD_DEBOUNE		,T_WWAN_DEBOUNCE	,T_WWAN_DEBOUNCE	,GetWLAN_Status		,WWAN_IN_Func	,WWAN_OUT_Func	,NullEvent	    },
	{&u8EVT_Status1	,	HDMI_In			,(UINT8 *) &HDMI_DEBOUNCE	,T_HDMI_DEBOUNCE	,T_HDMI_DEBOUNCE	,GetHDMI_Status		,DP_IN_Func		,DP_OUT_Func	,NullEvent      },
	//[*REG]			,[Flag] 		,[Cunter]					,[Press Time]		,[Release_Time] 	,[read_status]		,[press]		,[release]		,[nochange]
};

/**
 * @brief Handles the event state changes for a specified device, including debouncing logic.
 *
 * This function manages the state transitions (press, release, no change) of a peripheral device,
 * applying debounce timing to filter out spurious changes. It reads the current status of the device,
 * compares it with the previous state, and updates the state accordingly. Special handling is included
 * for certain devices (e.g., power button with SUPER_KB_SUPPORT), and debug hooks are present for event tracing.
 *
 * @param device_id The index of the device in the event task table to process.
 *
 * Operation details:
 * - Reads the current device status and compares it to the previous state.
 * - If a change is detected, initializes or decrements the debounce counter.
 * - On debounce completion, updates the device state and invokes the appropriate event handler (press/release).
 * - If no change is detected, resets the debounce counter and calls the no-change handler.
 * - Contains conditional compilation for special device handling and debugging.
 */
void EventManager(UINT8 device_id)
{
	UINT8 new_state = 0;
	UINT8 old_state = 0;
	UINT8 device_flag = 0;
	/* Read the last status from peripheral*/
	new_state = EvtTaskTBL[device_id].EvtReadStatus();
	/* Get previous status from EC memory */
	Tmp_XPntr = EvtTaskTBL[device_id].EvtREG;
	device_flag = EvtTaskTBL[device_id].EVtFlag;
	old_state = ((*Tmp_XPntr & device_flag) != 0x00);
	/* Get event state change debounde time from EC memory */
	Tmp_XPntr1 = EvtTaskTBL[device_id].EVtCounter;

	if (new_state != old_state)
	{
		/* The peripherial status change */
		if ((*Tmp_XPntr1) == 0x00)
		{
			/* The peripherial state 1st change and will
			   store debounce time in EC memory to count down
			 */
			if (new_state)
			{
				/* The peripherial state from 0 -> 1 */
#if (SUPER_KB_SUPPORT)
				if (device_id == 0)
				{
					/* special deboune time setting of power button  */
					if (IS_MASK_SET(u8FACTORY_MODE,FnKeyScanCode))
					{
						/* For Factory Auto Test Process */
						(*Tmp_XPntr1) = 1;
					}
					else if ((SystemIsS0) && (u8HOST_CS_FLAG==0) && (u8CS_INTERNAL_FLAG==0))
					{
						/* for super KBD spec!!
						 * Check system is in S0
						 * it's need debounce to 300ms
						 */
						(*Tmp_XPntr1) = 30;
					}
					else
					{
						(*Tmp_XPntr1) = EvtTaskTBL[device_id].EvtTimePress;
					}
				}
				else
#endif
				{
					(*Tmp_XPntr1) = EvtTaskTBL[device_id].EvtTimePress;
				}
			}
			else
			{
				/* The peripherial state from 1 -> 0 */
				(*Tmp_XPntr1) = EvtTaskTBL[device_id].EvtTimeRelease;
			}
		}
		else
		{
			/* The peripherial state changed > 2nd to count down */
			(*Tmp_XPntr1)--;
#if (DEBUG_EVENT)

			if (device_id == 0)
			{
				if (new_state)
				{
					EVT_RamDebug(++Test_RAM2);
				}
			}

#endif

			if ((*Tmp_XPntr1) == 0)
			{
				/* The peripherial stae change debounce done */
				if (new_state)
				{
					/* update perpherial status and state 0->1 */
					*Tmp_XPntr |= device_flag;
					(EvtTaskTBL[device_id].EvtPress)();
				}
				else
				{
					/* update perpherial status and state 1->0 */
					*Tmp_XPntr &= (~device_flag);
					(EvtTaskTBL[device_id].EvtRelease)();
				}
			}
		}
	}
	else
	{
		/* The peripherial status no change */
#if (DEBUG_EVENT)
		if (device_id == 0)
		{
			if (Test_RAM2)
			{
				EVT_RamDebug(0xD1);
				EVT_RamDebug(Test_RAM2);
				Test_RAM2 = 0;
			}
		}

#endif
		*Tmp_XPntr1 = 0x00;
		(EvtTaskTBL[device_id].EvtNochange)();
	}
}

/*-----------------------------------------------------------------------------
 * End of OEM_EVENT.C */
