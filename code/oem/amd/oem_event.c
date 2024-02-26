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
void UartMsgPwrbtn(UINT8 press)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_ECInputEvent))
	{
		my_print2(0,"PWR_BTN_");

		if (press)
		{
			my_print2(0,"P");
		}
		else
		{
			my_print2(0,"R");
		}

		my_print2(0," \n\r ");
	}
}

/*
 * UART Message : battery plug-in/plug-out event
 */
void UartMsgBatInOut(UINT8 in)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_ECInputEvent))
	{
		my_print2(0,"BAT_");

		if (in)
		{
			my_print2(0,"IN");
		}
		else
		{
			my_print2(0,"OUT");
		}

		my_print2(0," \n\r ");
	}
}

/*
 * UART Message : Lid event
 */
void UartMsgLidStatus(UINT8 onoff)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_ECInputEvent))
	{
		my_print2(0,"LID_");

		if (onoff)
		{
			my_print2(0,"C");
		}
		else
		{
			my_print2(0,"O");
		}

		my_print2(0," \n\r ");
	}
}

/*
 * UART Message : barrel charger event
 */
void UartMsgBarrelChg(UINT8 ac_in)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_ECInputEvent))
	{
		my_print2(0,"BAR_");

		if (ac_in)
		{
			my_print2(0,"IN");
		}
		else
		{
			my_print2(0,"OUT");
		}

		my_print2(0," \n\r ");
	}
}

/*
 * UART Message : wlan event
 */
void UartMsgWWAN(UINT8 wwan_in)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_ECInputEvent))
	{
		my_print2(0,"WWAN_");

		if (wwan_in)
		{
			my_print2(0,"I");
		}
		else
		{
			my_print2(0,"O");
		}

		my_print2(0," \n\r ");
	}
}

/*
 * UART Message : hdmi / dp plug event
 */
void UartMsgDp(UINT8 dp_in)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_ECInputEvent))
	{
		my_print2(0,"HDMI_");

		if (dp_in)
		{
			my_print2(0,"I");
		}
		else
		{
			my_print2(0,"O");
		}

		my_print2(0," \n\r ");
	}
}

/*
 * UART Message : pd power enable
 */
void UartMsg_SetPDPowerEnable(WORD Value)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_PD))
	{
		my_print2(0,"PD_SetPowEn: 0x%x \n\r ", Value);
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
	SET_MASK(u8KBTPD_Ctrl12,kb_disable_by_sensor);
	CAPLED_OFF();
	SET_MASK(u8KBLed_Event,Tablet_Leave_LED);

	if (SystemIsS0)
	{
		/* Disable T/P */
		TP_EN_OFF_Low();
		/* 1: already send disable scan code. */
		SET_MASK(u8KBTPD_Ctrl1,tpd_send_ok);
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

	if (IS_MASK_SET(u8Platform_Ctrl,button_driver_en))
	{
		if (u8KBDisable_InitCount!=0)
		{
			new_state = 0;
		}
		else
		{
			if (IS_MASK_CLEAR(u8Event_Status,evt_lid))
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
	CLEAR_MASK(u8KBTPD_Ctrl12,kb_disable_by_sensor);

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
		if (IS_MASK_CLEAR(u8Event_Status,evt_lid))
		{
			/* Enable T/P by EC scan code. */
			TP_EN_OFF_High();
			/* 0: already send */
			CLEAR_MASK(u8KBTPD_Ctrl1,tpd_send_ok);
		}
	}
	else
	{
		/* disable T/P by EC scan code */
		TP_EN_OFF_Low();
		/* 0: already send */
		SET_MASK(u8KBTPD_Ctrl1,tpd_send_ok);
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
	new_state |= (IS_MASK_SET(u8Barrel_Status3,Adp_PowerSource));
#if (PD_MULTI_PORT_SUPPORT)
	new_state |= PD_get_PowerSource(FALSE,FALSE);
#else

	for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
	{
		/*
		 * Status3.Pd_PowerSource = 1, when detection the PD power adapter
		 */
		new_state |=(IS_MASK_SET(asPDDataS[u8_pd_port].Status3,Pd_PowerSource));
	}

#endif
#else /* (TYPEC_PD_CHARGER) */
#if (HP_NEW_ACIN_FLOW)

	if (IS_MASK_SET(u8EVT_Status1,GetBarrel_ID))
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
	if (IS_MASK_SET(u8PowerSeq_Flag,PCH_Power_On))
	{
		/*
		 * report PCH AC Adapter plug in to exit deep sleep
		 */
		ACPRESENT_ON();
	}

#if (BAT_CHARGER_SUPPORT)
#if (HP_BAT_CARE_SUPPORT)
	/* swelling issue */
	CheckBatteryRSOC();
#endif
#endif
	ConfigACIn();
}

/*
 * AC Adapter remove event
 */

void AdapterOut(void)
{
	if (IS_MASK_SET(u8PowerSeq_Flag,PCH_Power_On))
	{
		/*
		 * report PCH AC Adapter plug out to enter deep sleep
		 */
		ACPRESENT_OFF();
		u8DC_Prochot_Time = 10;
		/*
		 * if use Prochot GPIO to reduce performance!!
		 */
		SET_MASK(u8CPU_Prochot_Cause,AC_DC_Event);
		/*
		 * if use Prochot Duty to reduce performance!!
		 */
		//CPU_PROCHOT_Duty_Buf[AC_DC_Buffer_Index] = 200;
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
	UINT8 u8_pd_port=0;
	UINT8 ret = 0;
	UINT8 trig = 0;
	ECWTemp1 = 0;
	/*
	 * Power Source detection (ECWTemp1)
	 * b[0] : PD.PORT0
	 * b[1] : PD.PORT1
	 * b[2] : Barrel AC Adapter
	 */
	ECWTemp1 |= (IS_MASK_SET(u8Barrel_Status3,Adp_PowerSource) <<2);

	for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
	{
		ECWTemp1 |= (IS_MASK_SET(asPDDataS[u8_pd_port].Status3,Pd_PowerSource) << u8_pd_port);
	}

	u8AdpSource_Status_Last = ECWTemp1;

	if ((BARREL_PRIORITY_SUPPORT&&(u16Barrel_Watt != 0))||((u16Barrel_Watt >= u16PDAdp_SysWatt)&&(u16Barrel_Watt != 0)))
	{
		/*
		 * barrel adapter is power source and disable PD Adapter
		 */
		for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
		{
			/* barrel adapter is power source */
			trig = 0;
#if (TYPEC_PD_TYPE & RTK_PD)

			if (System_Pd_type==RTK_PD)
			{
				if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3,Pd_PortEnable)
						||(IS_MASK_CLEAR(asPDDataS[u8_pd_port].PwrSwitch,PD_PwrConfirm)))
				{
					trig = 1;
				}
			}
			else
#endif
			{
				if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3,Pd_PortEnable))
				{
					trig = 1;
				}
			}

			if (trig)
			{
				if (PD_SetPowerDisable(u8_pd_port))
				{
					CLEAR_MASK(asPDDataS[u8_pd_port].Status3,Pd_PortEnable);
					SET_MASK(u8Power_Flag2,smart_adp_error);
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

		if (IS_MASK_CLEAR(u8Barrel_Status3,Adp_PortEnable))
		{
			SET_MASK(u8Power_Flag2,smart_adp_error);
		}

		SET_MASK(u8Barrel_Status3,Adp_PortEnable);

		if (IS_MASK_CLEAR(u8BAT1_Ctrl1,bat1_force_dischg))
		{
			Barrel_enable();
		}
		else
		{
			Barrel_disable();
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
				if (IS_MASK_SET(u8PD_Select_Flag1,PD_Flash)
						|| IS_MASK_SET(u8PD_Select_Flag1,PD_Flash_done)
						|| u8PD_Init_Timer)
				{
					break;
				}
			}

#endif
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & (IFX_PD | RTK_PD)) && (TYPEC_PD_CHARGER))

			if ((System_Pd_type == IFX_PD) || (System_Pd_type == RTK_PD))
			{
				/*
				 * battery force discharging
				 */
				if (IS_MASK_CLEAR(u8BAT1_Ctrl1,bat1_force_dischg))
				{
					if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3,Pd_PowerEnable)
							&& IS_MASK_CLEAR(asPDDataS[u8_pd_port].Status3,PdPortLearn))
					{
						PD_SetPowerDisable(u8_pd_port);
						SET_MASK(asPDDataS[u8_pd_port].Status3,PdPortLearn);
					}

					return;
				}
				else if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3,Pd_PowerEnable)
						 && IS_MASK_SET(asPDDataS[u8_pd_port].Status3,PdPortLearn))
				{
					PD_SetPowerEnable(u8_pd_port);
					CLEAR_MASK(asPDDataS[u8_pd_port].Status3,PdPortLearn);
					return;
				}
			}

#endif

			/* PD adapter is power source!! */
			if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3,Pd_PortEnable)
					!= IS_MASK_SET(asPDDataS[u8_pd_port].Status3,Pd_PowerEnable))
			{
				/*
				 * Setup PD to power source
				 */
				if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3,Pd_PowerEnable))
				{
					ret = PD_SetPowerEnable(u8_pd_port);
#ifdef UART_DEBUG
					UartMsg_SetPDPowerEnable(ret);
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
					if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3,PdPortEnableDone))
					{
						if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3,Pd_PowerEnable))
						{
							SET_MASK(asPDDataS[u8_pd_port].Status3,Pd_PortEnable);
							SET_MASK(u8Power_Flag2,smart_adp_error);
							Barrel_disable();
						}
					}
					else
					{
						if (IS_MASK_CLEAR(asPDDataS[u8_pd_port].Status3,Pd_PowerEnable))
						{
							CLEAR_MASK(asPDDataS[u8_pd_port].Status3,Pd_PortEnable);
							SET_MASK(u8Power_Flag2,smart_adp_error);
						}
					}

					SET_MASK(u8Power_Flag2,smart_adp_error);
				}
			}
		}
	}
}
#endif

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
	CLEAR_MASK(u8Charger_Status,NVDC_Disable_Charger);
	u8NVDC_DisCharge_Time = 0;
}

/*
 * Adapter out Quickly event
 */
void AdapterOut_QK(void)
{
	CLEAR_MASK(u8Charger_Status,NVDC_Disable_Charger);
	u8NVDC_DisCharge_Time = 0;
}

/*
 * Get Status of Power Button
 */
UINT8 GetPSWStatus(void)
{
#if 1
	UINT8 new_state=0;
#else
#if ((TYPEC_PD_TYPE & (IFX_PD | RTK_PD)) && HP_ALT_MODE_SUPPORT)
	UINT8 u8_pd_port = 0;
#endif
	UINT8 new_state=0;

	if (IS_MASK_SET(u8EC_PwrBtn_Init_Status,PWRbuttonPressed))
	{
		EVT_RamDebug(0x84);
		new_state = 1;
		PSW_DEBOUNCE = T_PSW_DEBOUNCE;
		CLEAR_MASK(u8EC_PwrBtn_Init_Status,PWRbuttonPressed);
	}
	else
	{
#ifdef HP_SMARTAMP

		if (u8Amp_delay_Init_Time)
		{
			/*
			 * delay time for Amp device initialize
			 */
			new_state = 0;
		}
		else
		{
			new_state = Read_NBSW();
#if (TYPEC_PD_SUPPORT)
#if (PD_MULTI_PORT_SUPPORT)
			new_state |= PD_get_HPAltMode_SendPSW(new_state);
#else
#if ((TYPEC_PD_TYPE & (IFX_PD | RTK_PD)) && HP_ALT_MODE_SUPPORT)

			if ((System_Pd_type == IFX_PD) || (System_Pd_type == RTK_PD))
			{
				if (!new_state)
				{
					for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port ++)
					{
						if (IS_MASK_VAL(PD_User_AltMode_Info[u8_pd_port],0x9F))
						{
							new_state = 1;
							u8_pd_port = PD_PortAll+1;
						}
					}
				}
			}

#endif
#endif	/* (PD_MULTI_PORT_SUPPORT) */
#endif	/* (TYPEC_PD_SUPPORT) */
		}

#else
		new_state = Read_NBSW();
#if (TYPEC_PD_SUPPORT)
#if (PD_MULTI_PORT_SUPPORT)
		new_state |= PD_get_HPAltMode_SendPSW(new_state);
#else
#if ((TYPEC_PD_TYPE & (IFX_PD | RTK_PD)) && HP_ALT_MODE_SUPPORT)

		if ((System_Pd_type == IFX_PD) || (System_Pd_type == RTK_PD))
		{
			if (!new_state)
			{
				for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port ++)
				{
					if (IS_MASK_VAL(PD_User_AltMode_Info[u8_pd_port],0x9F))
					{
						new_state = 1;
						u8_pd_port = PD_PortAll+1;
					}
				}
			}
		}

#endif
#endif	/* (PD_MULTI_PORT_SUPPORT) */
#endif	/* (TYPEC_PD_SUPPORT) */
#endif	/* (HP_SMARTAMP) */
	}

#endif
	return new_state;
}


/*
 * power button was pressed
 */
void PSWPressed(void)
{
	if (IS_MASK_SET(u8MPM_Mode,FnKeyScanCode))
	{
		/* keyboard power button */
		e0_prefix_code(0x66, MAKE_EVENT);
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

	if (IS_MASK_CLEAR(u8Event_Status,evt_lid)  	/* Lid open */
#if (TYPEC_PD_TYPE & RTK_PD)
			|| RtkPDGetPowerButtonPressed()
#endif
#if (HDMI_ON_LID_CLOSE_SUPPORT)
			/* Lid Close HDMI Plug IN or Display Dongle Plug IN */
			|| Read_HDMI_In()
#endif
#if ((TYPEC_PD_TYPE & TI_PD) && HP_ALT_MODE_SUPPORT)
			/* Hook's power button has been pressed */
			|| TiPDGetPowerButtonPressed()
#endif
	   )
	{
		u16PSW_Timer = T_PSWOFF;	/* initialize counter */

		switch (u8System_Pwr_State)
		{
		case SYSTEM_DS5 :
		case SYSTEM_S5 :
			/*
			 * system in power off (S5/DS5)
			 */
#if (!BAT_CHARGER_SUPPORT)
			if (IS_MASK_SET(u8PowerSeq_Flag,PCH_Power_On))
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

			SET_MASK(u8Sys_Wake_Source,pwrbtn_wake);
			CLEAR_MASK(u8Power_Flag3,quick_web_en);
#else
#if (HP_BAT_SAFETY_SUPPORT)

			if ((IS_MASK_SET(u8BAT1_Safty_Status,SafyChgLock)) &&
					((IS_MASK_CLEAR(u8Power_Flag1, adapter_pin)) &&
					 ((u8bBAT1_Rsoc <= 10)||(u16BAT1_Temp >T_SMB_58))))
			{
				if (u8BatLow_LED_Time==0x00)
				{
					u8BatLow_LED_Time = 0x0F;
				}
			}
			else if ((IS_MASK_CLEAR(u8BAT1_Safty_Status,SafyChgLock)) &&
					 ((IS_MASK_CLEAR(u8Power_Flag1,adapter_in))) &&
					 ((u8bBAT1_Rsoc <= u8BAT1_Boot_Cap)||(u16BAT1_Temp >T_SMB_58))))
#else
			if ((IS_MASK_CLEAR(u8Power_Flag1,adapter_in)
					&& IS_MASK_CLEAR(u8BAT1_Ctrl3,bat_valid))
					|| (u8bBAT1_Rsoc <= u8BAT1_Boot_Cap)
					|| (u16BAT1_Temp > T_SMB_58))
#endif
			{
				if (u8BatLow_LED_Time == 0x00)
				{
					u8BatLow_LED_Time = 0x0F;
				}
			}
			else
			{
				/*
				 * odify HW design in PV
				 * QP_Button = 0x01;
				 */
				if (BRAM[55]==0x55)
				{
					BRAM[55]=0x00;
					/* To trigger system auto power on */
					BRAM[63]=0x55;
					/* To trigger system auto power on */
					ExternalWDTNow();
				}

				if (IS_MASK_SET(u8PowerSeq_Flag,PCH_Power_On))
				{
					/*
					 * Assert Power button low to wakeup system if S5_ON power
					 */
					PF_DNBSWON_ON();
				}
				else
				{
					if (CheckSystemAdpTooSmall_PWR_ON() && (IS_MASK_SET(u8Power_Flag1, adapter_pin))
							&& (IS_MASK_CLEAR(u8Power_Flag1,power_on)))
					{
						if ((u8bBAT1_Rsoc > u8BAT1_Boot_Cap) && IS_MASK_SET(u8BAT1_Ctrl3,bat_valid))
						{
							Oem_TriggerS5S0();
						}
					}
					else
					{
						Oem_TriggerS5S0();
					}
				}

				SET_MASK(u8Sys_Wake_Source,pwrbtn_wake);
#if (EC_S5_KEYSCAN_OFF_SUPPORT)
				SetDelayDoPowerSeqTime(100);
				Enable_Any_Key_Irq();
#endif
				CLEAR_MASK(u8Power_Flag3,quick_web_en);
#if (HP_BAT_SHIP_MODE_23C1)

				if (IS_MASK_SET(u8Power_Flag1,adapter_in))
				{
					if (u8Bat_Ship_Step != Bat_Ship_mode_Stop)
					{
						ClearShipStorageModeFailStatus();
						u8Bat_Ship_Step = Bat_Ship_mode_Stop;
					}
				}

#endif
			}

#endif
			break;

		case SYSTEM_DS3 :
		case SYSTEM_S3 :
			/*
			 * System in S3
			 */
			PF_DNBSWON_ON();
			break;

		case SYSTEM_S0 :
			/*
			 * System in S0
			 */
#if HP_PLN_SUPPORT
			NVMe_SSD_PLN_Mode(pln_Mode_pwrsw_press);
#endif

			if (IS_MASK_SET(u8Power_Flag2,quickweb_mode))
			{
				/*
				 * in Quick Web mode, send Q-Event to turn on Web
				 */
				ECQEvent(Q_SMART_ON, SCIMODE_NORMAL);
			}

			if (u8BIOS_Cmd != 0x5E)
			{
#ifdef HP_NEW_PWRBTN_SUPPORT

				if (IS_MASK_SET(u8Platform_Ctrl,button_driver_en) && IS_MASK_SET(u8Sys_Ctrl1,acpi_os))
				{
					/* add for acpi_os only */
					ECQEvent(Q_HID_PWRBTN_L, SCIMODE_NORMAL);
				}
				else
				{
					PF_DNBSWON_ON();        /* EC assert DNBSWON# LO */
				}

#else
				PF_DNBSWON_ON();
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
	UartMsgPwrbtn(1);
#endif /* UART_DEBUG */
}

/*
 * power button was released
 */
void PSWReleased(void)
{
	if (u8BIOS_Cmd != 0x5E)
	{
#ifdef HP_NEW_PWRBTN_SUPPORT

		if (IS_MASK_SET(u8Platform_Ctrl,button_driver_en) && IS_MASK_SET(u8Sys_Ctrl1,acpi_os))
		{
			u16PSW_Timer = 0;
			ECQEvent(Q_HID_PWRBTN_H, SCIMODE_NORMAL);
		}
		else
		{
			u16PSW_Timer = 0;

			if (u8System_Pwr_State!=SYSTEM_S5_S0)
			{
				PF_DNBSWON_OFF();
			}
		}

#else
		u16PSW_Timer = 0;       	/* reset counter */

		if (u8System_Pwr_State!=SYSTEM_S5_S0)
		{
			/*
			 * release when system SLP_S3#/SLP_S4#/SLP_S5# ready
			 */
			PF_DNBSWON_OFF();
		}

#if (HP_TWO_STEPS_RESET_TIMER)
		CLEAR_MASK(u8HP_2nd_Reset_Time_Flag,FIRST_RESET_TIMER_SET_DONE);

		if (GCR11 != DEFAULT_RESET_WDT_TIME)
		{
			/* reset PWSW1EN2 */
			SET_MASK(GCR9, BIT2);
			GCR11 = DEFAULT_RESET_WDT_TIME;
			/* Indicator whether it has run time changed */
			EVT_RamDebug(0x5A);
		}

#endif
#endif	/*(HP_NEW_PWRBTN_SUPPORT)*/
#if HP_PLN_SUPPORT
		NVMe_SSD_PLN_Mode(pln_Mode_pwrsw_release);
#endif
#ifdef UART_DEBUG
		UartMsgPwrbtn(0);
#endif /* (UART_DEBUG) */
	}
}

/*
 * power button is overrid (Hold)
 */
void PSWOverrided(void)
{
#if ((TYPEC_PD_TYPE & TI_PD) && HP_ALT_MODE_SUPPORT)
	UINT8 u8_pd_port;
#endif

	if (IS_MASK_CLEAR(u8Event_Status,evt_lid) && (u8BIOS_Cmd != 0x5E))
	{
		/* LID open */
		if ((IS_MASK_SET(u8EVT_Status1,Wait_PSW_Off))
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

				if (((IS_MASK_SET(u8EVT_Status1,Wait_PSW_Off)))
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
#ifdef HP_NEW_PWRBTN_SUPPORT

				if (IS_MASK_SET(u8Sys_Ctrl1,acpi_os))
				{
					if (IS_MASK_SET(u8Platform_Ctrl,button_driver_en))
					{
						/* New power button behaviour for virtual button driver */
						if (u16PSW_Timer == (T_PSWOFF-600))
						{
#if (HP_TWO_RTC_TIMER)
							/* passed 6 second */
							u8EC_PState_Wake,=0;
							CLEAR_MASK(u8EC_PState_Wake,(ec_rtc_wake+ec_rtc_wake_in_ac));
#else
							CLEAR_MASK(u8EC_PState_Wake,ec_rtc_wake);
#endif
							/* EC assert DNBSWON# LO */
							PF_DNBSWON_ON();
						}
					}
					else
					{
						if (u16PSW_Timer == (T_PSWOFF-600))
						{
							/*
							 * power button hold over 6 second
							 */
#if (HP_TWO_RTC_TIMER)
							CLEAR_MASK(u8EC_PState_Wake,(ec_rtc_wake+ec_rtc_wake_in_ac));
#else
							CLEAR_MASK(u8EC_PState_Wake,ec_rtc_wake);
#endif
							/* EC assert DNBSWON# LO */
							PF_DNBSWON_ON();
						}
					}
				}
				else
				{
					if (u16PSW_Timer == (T_PSWOFF-600))
					{
						/*
						 * power button hold over 6 second
						 */
#if (HP_TWO_RTC_TIMER)
						CLEAR_MASK(u8EC_PState_Wake,(ec_rtc_wake+ec_rtc_wake_in_ac));
#else
						CLEAR_MASK(u8EC_PState_Wake,ec_rtc_wake);
#endif
						/* EC assert DNBSWON# LO */
						PF_DNBSWON_ON();
					}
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
					if (System_Pd_type==TI_PD)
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

					if (IS_MASK_CLEAR(u8HP_2nd_Reset_Time_Flag,FIRST_RESET_TIMER_SET_DONE))
					{
						BRAM[HP_TWO_STEPS_RESET_TIMER_BRAM_ADDR]=BRAM_SET_SIGNATURE;
						u8EC_WDT_Reset = 1;
					}

#endif
				}
			}
		}
	}

#if (HP_TWO_STEPS_RESET_TIMER)

	if (IS_MASK_SET(u8HP_2nd_Reset_Time_Flag,FIRST_RESET_TIMER_SET_DONE))
	{
		if (!Read_NBSW())
		{
			if (u8PwrBtn_ReleaseTimer < PWR_BTN_RELEASE_TIME)
			{
				u8PwrBtn_ReleaseTimer++;
			}
			else
			{
				CLEAR_MASK(u8HP_2nd_Reset_Time_Flag,FIRST_RESET_TIMER_SET_DONE);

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
	return (!Read_BAT1_In());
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
	UartMsgBatInOut(1);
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
	UartMsgBatInOut(0);
#endif /* UART_DEBUG */
}

/*
 * Get status of Lid
 */
UINT8 GetLID_Status(void)
{
	UINT8 new_state = 0;

	if (IS_MASK_SET(u8Uni_Status,lid_mpm_mode))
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
	TS_ON_OFF();
	CLEAR_MASK(u8Platform_Ctrl,touch_screem_en);
	u8LidDly_Ctrl_TP = 0;
	/* disable TP */
	TP_EN_OFF_Low();
	/* 1: already send disable scan code. */
	SET_MASK(u8KBTPD_Ctrl1,tpd_send_ok);
	/* 0x03C8 bit0 : KB disable by Lid close. */
	SET_MASK(u8KBTPD_Ctrl12,kb_disable_by_lid);
	EVT_RamDebug(0x50);
	ECQEvent(Q_QUICK_LID_OPEN_EVENT, SCIMODE_NORMAL);
}

/*
 * Lid Close Event
 */
void LID_Close(void)
{
	LID_Close_Qk();
	//LID_Close_Qk();
	LID_CONTROL_Close();
	TP_LED_OFF();
	CAPLED_OFF();

	if (SystemIsS0)
	{
		if (IS_MASK_SET(u8Sys_Ctrl1,acpi_os))
		{
			SET_MASK(u8Event_Pending,evt_lid_change);
		}

		ECQEvent(Q_LID_SWITCH_EVENT, SCIMODE_NORMAL);
		SET_MASK(u8KBLed_Event,KB_BL_OFF_BY_Lid);
	}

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
			if (u8Bat_Storage_Ctrl == Bat_Storage_mode_Stop)
			{
				u8Check_Resume_Ren3 = 100;
			}
		}
	}

#endif
#endif

	if (u8Host_CS_Flag)
	{
		LED_DimmingMode_Disable();
	}

#ifdef UART_DEBUG
	UartMsgLidStatus(1);
#endif /* UART_DEBUG */
}

/*
 * LID off, LID Open event
 */
void LID_Open(void)
{
	LID_CONTROL_Open();
	u8Check_Resume_Ren3 = 0;

	if (IS_MASK_CLEAR(u8Mpm_LED_flag1,mpm_led_en)&&(SystemIsS0)&&(!u8Host_CS_Flag))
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
	}

	if (SystemIsS0)
	{
#if (HP_X360_MODEL)

		if (IS_MASK_CLEAR(u8Event_Status,evt_kbc_disable))
#endif
		{
			u8LidDly_Ctrl_TP = 0;
			/* enable TP wake */
			TP_EN_OFF_High();
			/* 0: already send */
			CLEAR_MASK(u8KBTPD_Ctrl1,tpd_send_ok);
		}

		u8LidDly_Ctrl_TS = 0;
		TS_ON_ON();
		SET_MASK(u8Platform_Ctrl,touch_screem_en);

		if (IS_MASK_SET(u8Sys_Ctrl1,acpi_os))
		{
			SET_MASK(u8Event_Pending,evt_lid_change);
		}

		ECQEvent(Q_LID_SWITCH_EVENT, SCIMODE_NORMAL);
	}

	EVT_RamDebug(0xB1);
	/* 1: KB disable by Lid close. */
	CLEAR_MASK(u8KBTPD_Ctrl12,kb_disable_by_lid);

	if (SystemIsS3||SystemIsDS3)
	{
		if (IS_MASK_CLEAR(u8Power_Flag2,quickweb_mode))
		{
			/* If support wake from S3 via LID */
			PulseSBPowerButton();
			SET_MASK(u8Sys_Wake_Source,lid_wake);
		}
	}

	CLEAR_MASK(u8KBLed_Event,KB_BL_OFF_BY_Lid);
#ifdef UART_DEBUG
	UartMsgLidStatus(0);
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
#if(TYPEC_PD_CHARGER)
	new_state = Read_BarrelACIN();
#else
	new_state = Read_ACIN();
#endif
#else
	new_state = Read_BarrelACIN();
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
	CLEAR_MASK(u8Power_Flag1,adpid_unknown);
#ifdef UART_DEBUG
	UartMsgBarrelChg(1);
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
	//Temp_AD_TYPE_ADC = 40;    //default set 90W

	if (u8Redetect_Adp_Id)
	{
		if (++u16Barrel_detect_Time > 300)
		{
			u8Redetect_Adp_Id = 0;
			u8Smart_Adpater_Status = ADP_WMI_Unknow;
			SET_MASK(u8Power_Flag1,adpid_unknown);
			ECQEvent(Q_SMART_ADP_UNKNOWN_MSG, SCIMODE_NORMAL);
		}
		else
		{
			if ((u16Barrel_detect_Time%50) == 0)
			{
				GetBarrelSmartId(Temp_AD_TYPE_ADC,TRUE);

				if (u16Barrel_Volt != 0)
				{
					u8Redetect_Adp_Id = 0;
#if (TYPEC_PD_CHARGER)
					SET_MASK(u8Barrel_Status3,Adp_PowerSource);
					SET_MASK(u8Barrel_Status3,Adp_PowerEnable);
#else
					SET_MASK(u8EVT_Status1,GetBarrel_ID);
#endif

					if ((u16Barrel_Watt/2)>=130) // 150 -> 130
					{
						Adp150_IN();
#if (ISL9241)
						/* add charger ISL9241 control flow for 150W adapter */
						CLEAR_MASK(u8Charger_Status,ChargerIsBypassMode);
						u8ByPass_Step = 0x00;
#endif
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
	CLEAR_MASK(u8Barrel_Status3,Adp_PowerSource+Adp_PowerEnable+Adp_PortEnable);
	u16Barrel_Watt = 0;
	u16Barrel_Volt = 0;
	u16Barrel_Curr = 0;
#if (ISL9241)
	BarrelRemoveInBypassMode();
#endif
	u8ByPass_Step = 0x00;
	u8Redetect_Adp_Id = 0;
	u16Barrel_detect_Time = 0;
	CLEAR_MASK(u8EVT_Status1,GetBarrel_ID);
	CLEAR_MASK(u8Power_Flag1,adpid_unknown);
#ifdef UART_DEBUG
	UartMsgBarrelChg(0);
#endif /* UART_DEBUG */
}
#else
void BarrelACIn(void)
{
	UINT8 Temp_AD_TYPE_ADC;
	Temp_AD_TYPE_ADC = (UINT8)(Read_AD_TYPE()/4);
	GetBarrelSmartId(Temp_AD_TYPE_ADC,TRUE);

	if (Temp_AD_TYPE_ADC > ADP_330W_H)
	{
		/* 390= 19.5v * 1000 / 50 */
		SetBarrelAdapterType(45,390,2360);
	}

	if (u16Barrel_Volt == 0)
	{
		/* Redetect Barrel */
		CLEAR_MASK(u8EVT_Status1,Barrel_In);
	}
	else
	{
		SET_MASK(u8Barrel_Status3,Adp_PowerSource);
		SET_MASK(u8Barrel_Status3,Adp_PowerEnable);

		if ((u16Barrel_Watt/2)>=130)
		{
			Adp150_IN();
			/* For ISL9241 need set bypass mode!! */
			SetChargerByPassMode();
		}
	}

#ifdef UART_DEBUG
	UartMsgBarrelChg(1);
#endif /* UART_DEBUG */
}

/*
 * Barrel Adapter plug-out event : clear barrel adapter flag
 */
void BarrelACOut(void)
{
	SetBarrelAdapterType(0,0,0);
	CLEAR_MASK(u8Barrel_Status3,Adp_PowerSource+Adp_PowerEnable+Adp_PortEnable);
	u16Barrel_Watt = 0;
	u16Barrel_Volt = 0;
	u16Barrel_Curr = 0;
	BarrelRemoveInBypassMode();
	u8ByPass_Step = 0x00;
#ifdef UART_DEBUG
	UartMsgBarrelChg(0);
#endif /* UART_DEBUG */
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
	if (IS_MASK_CLEAR(u8Wlan_Status,wwan_plugout))
	{
		SET_MASK(u8Wlan_Status,wwan_plugin);
		CLEAR_MASK(u8Wlan_Status,wwan_plugout);
	}
	else
	{
		SET_MASK(u8Wlan_Status,wwan_Re_plugin);
		CLEAR_MASK(u8Wlan_Status,wwan_plugout);
	}

#ifdef UART_DEBUG
	UartMsgWWAN(1);
#endif /* UART_DEBUG */
}

/*
 * The WLAN plug-out function
 */
void WWAN_OUT_Func(void)
{
	SET_MASK(u8Wlan_Status,wwan_plugout);
	CLEAR_MASK(u8Wlan_Status,wwan_plugin);
	CLEAR_MASK(u8Wlan_Status,wwan_Re_plugin);
#ifdef UART_DEBUG
	UartMsgWWAN(0);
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
	SET_MASK(u8Device_Flag1,hdmi_plug_in);
#ifdef UART_DEBUG
	UartMsgDp(1);
#endif /* UART_DEBUG */
}

/*
 * HDMI/DP plug-out event
 */
void DP_OUT_Func(void)
{
	CLEAR_MASK(u8Device_Flag1,hdmi_plug_in);
#ifdef UART_DEBUG
	UartMsgDp(0);
#endif /* UART_DEBUG */
}

/*
 * Device insert/remove debounce routine.
 * input:   device_id
 */
const struct _EvtTask EvtTaskTBL[] =
{
	// [*REG]		, [Flag]		, [Cunter]			, [Press Time]	    , [Release_Time]    ,[read_status]		, [press]			, [release]			, [nochange]
	{&u8EVT_Status1	,Wait_PSW_Off	,(UINT8 *) &PSW_DEBOUNCE	,T_PSW_DEBOUNCE	    ,T_PSW_DEBOUNCE     ,GetPSWStatus		,PSWPressed	        ,PSWReleased	    ,PSWOverrided   },

#if (TYPEC_PD_CHARGER)
	{&u8Power_Flag1	,adapter_pin 	,(UINT8 *) &ADP_DEBOUNCE 	,T_AC_DEBOUNCE	    ,T_AC_DEBOUNCE      ,GetAC_Status		,AdapterIn	        ,AdapterOut		    ,AdpSourceCheck	},
#else
	{&u8Power_Flag1	,adapter_pin 	,(UINT8 *) &ADP_DEBOUNCE 	,T_AC_DEBOUNCE	    ,T_AC_DEBOUNCE      ,GetAC_Status		,AdapterIn	        ,AdapterOut		    ,NullEvent		},
#endif

	{&u8BAT1_Status 	,bat_in		,(UINT8 *) &BAT1_DEBOUNCE ,T_BAT_DEBOUNCE	    ,T_BAT_DEBOUNCE     ,GetBat1Status		,Battery1In	        ,Battery1Out	    ,NullEvent	    },

#if (HP_X360_MODEL)
	{&u8Event_Status	,evt_kbc_disable  ,(UINT8 *) &GS_DEBOUNCE 	,T_DISABLEKB_DEBOUNCE,T_ENABLEKB_DEBOUNCE,GetKB_Status		,KeyboardDisable  ,KeyboardEnable     	,NullEvent      },
#else
	{&u8EVT_Status1	,DummyFlag		,(UINT8 *) &EVT3_DEBOUNCE ,T_EXTEVT_DEBOUNCE	,T_EXTEVT_DEBOUNCE  ,NullReadEvent	    ,NullEvent	        ,NullEvent		    ,NullEvent	    },
#endif

	{&u8Event_Status	,evt_lid	    ,(UINT8 *) &LID_DEBOUNCE 	,T_LID           	,T_LID_Release      ,GetLID_Status		,LID_Close          ,LID_Open           ,LID_NC		    },

#if (HP_NEW_ACIN_FLOW)
	{&u8EVT_Status1	,Barrel_In 	,(UINT8 *) &BAR_DEBOUNCE 	,T_Barrel_AC	    ,T_Barrel_AC        ,GetBARREL_Status	,BarrelACIn	    	,BarrelACOut   		,Barrel_ID_Check},
#else
	{&u8EVT_Status1	,Barrel_In 	,(UINT8 *) &BAR_DEBOUNCE 	,T_Barrel_AC	    ,T_Barrel_AC        ,GetBARREL_Status	,BarrelACIn	    	,BarrelACOut   		,NullEvent	 	},
#endif

	{&u8EVT_Status1	,DummyFlag		,(UINT8 *) &EVT6_DEBOUNCE ,T_EXTEVT_DEBOUNCE	,T_EXTEVT_DEBOUNCE  ,NullReadEvent	    ,NullEvent	        ,NullEvent		    ,NullEvent	    },
	{&u8Event_Status	,adapter_pin_quick ,(UINT8 *) &ADPOK_DEBOUNCE 	,T_AC_DEBOUNCE_QK   ,T_AC_DEBOUNCE_QK   ,GetACInStatus		,AdapterIn_QK	    ,AdapterOut_QK		,NullEvent	    },
	{&u8Event_Status	,evt_wwan    ,(UINT8 *) &RFD_DEBOUNE 	,T_WWAN_DEBOUNCE    ,T_WWAN_DEBOUNCE    ,GetWLAN_Status		,WWAN_IN_Func	    ,WWAN_OUT_Func      ,NullEvent	    }, //20180423 add
	{&u8EVT_Status1	,HDMI_In		,(UINT8 *) &HDMI_DEBOUNCE ,T_HDMI_DEBOUNCE	,T_HDMI_DEBOUNCE    ,GetHDMI_Status		,DP_IN_Func	        ,DP_OUT_Func		    ,NullEvent	    },

	// [*REG]		, [Flag]		, [Cunter]			, [Time]			, [press]			, [release]			, [nochange]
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
					if ((SystemIsS0) && (u8Host_CS_Flag==0) && (u8Internal_CS_Flag==0))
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
			(*Tmp_XPntr1) --;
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
					*Tmp_XPntr  &= (~device_flag);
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
