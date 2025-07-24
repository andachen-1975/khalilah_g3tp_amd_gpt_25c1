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
 * Get AC Adapter Status
 * - Barrel Power Adapter - Adp_PowerSource@u8Barrel_Status3 = 1
 * - PD Power Adapter - PDData.Status3.Pd_PowerSource = 1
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

/*
 * AC Adapter insert event
 */
void AdapterIn(void)
{
	if (IS_MASK_SET(u8PowerSeq_Flag, PCH_Power_On))
	{
		/*
		 * report PCH AC Adapter plug in to exit deep sleep
		 */
		ACPRESENT_ON();

		if (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PortEnable)
				&& (IS_MASK_SET(asPDDataS[PD_Port1].Status3, Pd_PowerSource)
					|| IS_MASK_SET(asPDDataS[PD_Port2].Status3, Pd_PowerSource)))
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
/*
 * AC Adapter remove event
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
			//			u8DC_Prochot_Time = K_AC_DC_PROCHOT_TIME;
			//			SET_MASK(u8CPU_Prochot_Cause, AC_DC_Event);
			//			if (IS_MASK_SET(u8SYS_MISC1, dgpu_en))
			//			{
			//				SET_MASK(u8GPU_Prochot_Cause,GPU_AC_TO_DC);
			//			}
			HookAdapterOutProtection();
		}
	}

	/*
	 * Configuration AC Adapter remove
	 */
	ConfigACOut();
}


/*
 * AC Adapter power source type detection every 10ms
 */
#if (TYPEC_PD_CHARGER)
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

/*
 * Get AC Power Adapter Status from ACIN GPIO
 */
UINT8 GetACInStatus(void)
{
	return	Read_ACIN();
}

/*
 * Adapter in Quickly function
 */
void AdapterIn_QK(void)
{
	CLEAR_MASK(u8Charger_Status, NVDC_Disable_Charger);
	u8NVDC_DisCharge_Time = 0;
}

/*
 * Adapter out Quickly event
 */
void AdapterOut_QK(void)
{
	CLEAR_MASK(u8Charger_Status, NVDC_Disable_Charger);
	u8NVDC_DisCharge_Time = 0;
}

/*
 * Get Status of Power Button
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

/*
 * power button was pressed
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
			GCR11 = 0x08; 			// set WDT 1 reset counter 12s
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
				PF_DNBSWON_ON();
#ifdef SUP_26C1_SHUTDOWN_MODE
				ECQEvent(Q_PWR_BTN_PRESS, SCIMODE_NORMAL);
#endif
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

/*
 * power button was released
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

/*
 * power button is overrid (Hold)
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

/*
 * Get status of battery #1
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

/*
 * battery 1 in function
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

/*
 * battery 1 out function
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

/*
 * Get status of Lid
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

/*
 * LID on, LID Close
 */
void LID_Close_Qk(void)
{
	u8LidDly_Ctrl_TS = 0;
	/* turn off TS power. */
	TS_PWR_OFF();
	CLEAR_MASK(u8PLATFORM_MISC, touch_screen_en);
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

/*
 * Lid Close Event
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

/*
 * LID off, LID Open event
 */
void LID_Open(void)
{
#ifndef SUP_LID_DISABLE
	LID_CONTROL_Open();
#endif
	u8Check_Resume_Ren3 = 0;

	if (IS_MASK_CLEAR(u8FACTORY_LED_TEST1,factory_led_mode)&&(SystemIsS0)&&(!u8HOST_CS_FLAG))
	{
#ifdef SUP_KB_LED_PWR
		KB_LED_PWR_ON();
#endif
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

#ifdef SUP_FN_MAJOR_HOTKEY

		if (IS_MASK_CLEAR(u8SYS_MISC1,action_key_en))
		{
			/* Action mode is disable, FN Lock is turn on */
			FNLK_LED_ON();
		}
		else
		{
			FNLK_LED_OFF();
		}

#else

		if (IS_MASK_CLEAR(u8SYS_MISC1,action_key_en))
		{
			/* Action mode is disable, FN Lock is turn on */
			FNLK_LED_OFF();
		}
		else
		{
			FNLK_LED_ON();
		}

#endif

		if (IS_MASK_CLEAR(u8POWER_FLAG3, touchpad_disable))
		{
			TP_LED_OFF();
		}
		else
		{
			TP_LED_ON();
		}
	}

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

		u8LidDly_Ctrl_TS = 0;
		TS_PWR_ON();
		SET_MASK(u8PLATFORM_MISC, touch_screen_en);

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

/*
 * LID no change
 */
void LID_NC(void)
{
}

/*
 * Get status of barrel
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
#endif	/* (HP_NEW_ACIN_FLOW) */
	return new_state;
}

/*
 * The barrel adapter plug-in event
 */
#if (HP_NEW_ACIN_FLOW)
void BarrelACIn(void)
{
	u8Redetect_Adp_Id = 1;
	u16Barrel_detect_Time = 0;
	CLEAR_MASK(u8POWER_FLAG1, adpid_unknown);
	/* Khalilah project detect barrel in/out */
	CLEAR_MASK(u8EVENT_PENDING,evt_ac_dc_change);
#ifdef UART_DEBUG
	TxMsg_Barrel(1);
#endif /* UART_DEBUG */
}

/*
 * Detect Barrel Adapter Type from Barrel Adapter ID and set power budget.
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

/*
 * Barrel Adapter Out Event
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

/*
 * Barrel Adapter plug-out event : clear barrel adapter flag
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

void Barrel_ID_Check(void)
{
}

#endif /* (HP_NEW_ACIN_FLOW) */


/*
 * Get plug status of Wireless LAN
 */
UINT8 GetWLAN_Status(void)
{
	UINT8 new_state = 0;
	new_state = Read_WWAN_DET();
	return	new_state;
}

/*
 * The WLAN plug-in function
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

/*
 * The WLAN plug-out function
 */
void WWAN_OUT_Func(void)
{
	SET_MASK(u8DEVICE_FLAG2,wwan_plugout);
	CLEAR_MASK(u8DEVICE_FLAG2,wwan_plugin);
	CLEAR_MASK(u8DEVICE_FLAG2,wwan_Re_plugin);
#ifdef UART_DEBUG
	TxMsg_WWAN(0);
#endif /* UART_DEBUG */
}

/*
 * Get connect status of HDMI/DP Monitor
 */
UINT8 GetHDMI_Status(void)
{
	UINT8 new_state = 0;
	new_state = Read_HDMI_In();
	return new_state;
}

/*
 * HDMI/DP plug-in event
 */
void DP_IN_Func(void)
{
	SET_MASK(u8DEVICE_FLAG1, hdmi_plug_in);
#ifdef UART_DEBUG
	TxMsg_Dp(1);
#endif /* UART_DEBUG */
}

/*
 * HDMI/DP plug-out event
 */
void DP_OUT_Func(void)
{
	CLEAR_MASK(u8DEVICE_FLAG1, hdmi_plug_in);
#ifdef UART_DEBUG
	TxMsg_Dp(0);
#endif /* UART_DEBUG */
}

#ifdef AcDc_AutoMode

/*
 * Run Lid auto test mode routine
 * In ACPI and S0 with 10 min, send Q8A with lid status to notify system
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
	{&u8POWER_FLAG1	,	adapter_pin		,(UINT8 *) &ADP_DEBOUNCE	,T_AC_DEBOUNCE		,T_AC_DEBOUNCE		,GetAC_Status		,AdapterIn		,AdapterOut		,AdpSourceCheck },
	{&u8BAT1_STATUS	,	bat_in			,(UINT8 *) &BAT1_DEBOUNCE	,T_BAT_DEBOUNCE		,T_BAT_DEBOUNCE		,GetBat1Status		,Battery1In		,Battery1Out	,NullEvent      },

#if (HP_X360_MODEL)
	{&u8EVENT_STATUS,	evt_kbc_disable	,(UINT8 *) &GS_DEBOUNCE		,T_DISABLEKB_DEBOUNCE,T_ENABLEKB_DEBOUNCE,GetKB_Status		,KeyboardDisable,KeyboardEnable	,NullEvent      },
#else
	{&u8EVT_Status1	,	DummyFlag		,(UINT8 *) &EVT3_DEBOUNCE	,T_EXTEVT_DEBOUNCE	,T_EXTEVT_DEBOUNCE	,NullReadEvent		,NullEvent		,NullEvent		,NullEvent      },
#endif

	{&u8EVENT_STATUS,	evt_lid			,(UINT8 *) &LID_DEBOUNCE	,T_LID				,T_LID_Release		,GetLID_Status		,LID_Close		,LID_Open		,LID_NC		    },
	{&u8EVT_Status1	,	Barrel_In		,(UINT8 *) &BAR_DEBOUNCE	,T_Barrel_AC		,T_Barrel_AC_OUT	,GetBARREL_Status	,BarrelACIn		,BarrelACOut	,Barrel_ID_Check},
	{&u8EVT_Status1	,	DummyFlag		,(UINT8 *) &EVT6_DEBOUNCE	,T_EXTEVT_DEBOUNCE	,T_EXTEVT_DEBOUNCE	,NullReadEvent		,NullEvent		,NullEvent		,NullEvent      },
	{&u8EVENT_STATUS,	adapter_pin_quick,(UINT8 *) &ADPOK_DEBOUNCE	,T_AC_DEBOUNCE_QK	,T_AC_DEBOUNCE_QK	,GetACInStatus		,AdapterIn_QK	,AdapterOut_QK	,NullEvent      },
	{&u8EVENT_STATUS,	evt_wwan		,(UINT8 *) &RFD_DEBOUNE		,T_WWAN_DEBOUNCE	,T_WWAN_DEBOUNCE	,GetWLAN_Status		,WWAN_IN_Func	,WWAN_OUT_Func	,NullEvent	    },
	{&u8EVT_Status1	,	HDMI_In			,(UINT8 *) &HDMI_DEBOUNCE	,T_HDMI_DEBOUNCE	,T_HDMI_DEBOUNCE	,GetHDMI_Status		,DP_IN_Func		,DP_OUT_Func	,NullEvent      },
	//[*REG]			,[Flag] 		,[Cunter]					,[Press Time]		,[Release_Time] 	,[read_status]		,[press]		,[release]		,[nochange]
};

/*
 * EventManager function
 *
 * Note :
 *  If want to call the function of status not change, please set nochange_func = 1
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
