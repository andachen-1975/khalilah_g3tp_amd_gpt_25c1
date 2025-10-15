/*
 * TITLE: OEM_BATTERY.C - battery charging / discharging function code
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
#define DEBUG_BAT            FALSE

/*
 * Depends on parameter definition
 */

#if (DEBUG_BAT)
	#define BAT_RamDebug(x)      RamDebug(x)
#else
	#define BAT_RamDebug(x)      {}
#endif

#ifdef UART_DEBUG
/*
 * UART Message : Battery Charger Process Control Step
 */
void TxMsg_ChgStepFlow(void)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_Battery))
	{
		if (u8SBC_Step_Last != u8Charge_Proc_Step)
		{
			u8SBC_Step_Last = u8Charge_Proc_Step;
			static const char msgSBC_Step[] = "SBC Charger Step:0x%x \n\r ";
			my_print2(0,msgSBC_Step,(UINT16)u8Charge_Proc_Step);
		}
	}
}
#endif

/*
 * Local Parameter Definition
 */
#if (BAT_CHARGER_SUPPORT)

/*
 * Configuration system after battery #1 plug-in
 */
void ConfigBATIn(void)
{
	/* Set battery in flag */
	SET_MASK(u8BAT1_STATUS,bat_in);
	/* Clear battery valid flag and set after get battery information */
	CLEAR_MASK(u8BAT1_MISC3,bat1_valid);
	/* Clear factory flag */
	CLEAR_MASK(u8BAT1_MISC,bat1_factory_stop_charge);
	/* Clear battery in charged flag */
	CLEAR_MASK(u8BAT1_CHARGE_STATUS,bat_incharge);
	/* Exit debug mode */
	u8BAT1_MISC &= 0xE1;
	/* WMI Charger Mode Value */
	u8WMI_CHARGE_MODE=0x80;
	// if (u8BAT1_Data_Ready_Time==0)
	{
		/* read battery information from SMBus, per 100ms */
		ReadBatteryInformation();
	}
}

/*
 * Configuration system when battery #1 plug-out
 */
void ConfigBATOut(void)
{
	TurnOffChgBAT1();
	DisableCharger();
	u8Mfg_Charge_Flow = 0;
	/* Reset Factory Battery learning command and set default 66% */
	u8Mfg_RSOC = 60;
	CLEAR_MASK(u8BAT1_MISC3,bat1_valid);
	/* set no battery flag */
	CLEAR_MASK(u8BAT1_STATUS,bat_in);
	/* clear battery destroy flag */
	CLEAR_MASK(u8BAT1_STATUS,bat_destroy);
	/* S3 Bat Low Wake */
	CLEAR_MASK(u8BAT1_STATUS,bat_critical_in_s3);
	CLEAR_MASK(u8BAT1_STATE,bat_critical);
	CLEAR_MASK(u8BAT1_MISC,bat1_low_wake_on_s3);
	/* clear battery full flag */
	CLEAR_MASK(u8BAT1_STA_L,sta_fully_charge);
	/* Clear battery low temperature flag */
	CLEAR_MASK(u8BAT1_MISC3,bat1_low_temp);
#if (HP_BLTE_BEHAVIOR)
	CLEAR_MASK(u8BAT1_MISC5,BAT_LowTempEnv);
#endif
	/* reset battery status */
	u16BAT1_Status = 0;
	u8BAT1_STA_L = 0;
	u8BAT1_STA_H = 0;
	/* reset battery temperature */
	u16BAT1_Temp = 0;
	u8BAT1_TEMP_L = 0;
	u8BAT1_TEMP_H = 0;
	/* reset battery chargning current */
	u16BAT1_CC = 0;
	u8BAT1_CC_L = 0;
	u8BAT1_CC_H = 0;
	/* reset battery chargning voltage */
	u16BAT1_CV = 0;
	u8BAT1_CV_L = 0;
	u8BAT1_CV_H = 0;
	/* reset battery FCC */
	u16BAT1_FCC = 0;
	/* reset battery design voltage */
	u16BAT1_DVOLT = 0;
	/* reset battery design capacity */
	u16BAT1_DCAP = 0;
	/* reset battery remaining cap */
	u16BAT1_RmCap = 0;
	u8BAT1_RMCAP_L = 0;
	u8BAT1_RMCAP_H = 0;
	/* reset battery current */
	u16BAT1_Rate = 0;
	u8BAT1_RATE_L = 0;
	u8BAT1_RATE_H = 0;
	/* reset battery voltage */
	u16BAT1_Volt = 0;
	u8BAT1_VOLT_L = 0;
	u8BAT1_VOLT_H = 0;
	/* clear battery RSOC */
	u8BAT1_RSOC = 0;
	u8BAT1_FAIL_ID=0;
	U16Cell1_Volt = 0;
	u16Cell2_Volt = 0;
	u16Cell3_Volt = 0;
	u16Cell4_Volt = 0;
	/* exit debug mode */
	u8BAT1_MISC &= 0xE1;
	/* WMICHG */
	u8WMI_CHARGE_MODE = 0x80;
	/* clear battery cell */
	u8BAT1_Cell = 0;
	ResetSMBInfoBuff();
}

#if (BAT_CSP_SUPPORT)
/*
 * battery cell sweeling protection enable function
 * Enable CSP function with command code:  0x4D with 1 word data: 0x4251
 */
void SetBatCSPModeEnable(void)
{
	UINT8 wTemp[2];
	wTemp[0] = 0x51;
	wTemp[1] = 0x42;

	if (!bRWSMBus(SmBat_Ch, SMbusWW, SmBat_Addr, C_SET_CSP_MODE, &wTemp[0], SMBus_NoPEC))
	{
		SET_MASK(u8BAT1_CSP_Debug, SET_CSP_ENABLE_FAIL);
	}
}

/*
 * battery cell sweeling protection disable function
 * Disable CSP function with command code: 0x4D with 1 word data: 0x9115
 */
void SetBatCSPModeDisable(void)
{
	UINT8 wTemp[2];
	wTemp[0] = 0x15;
	wTemp[1] = 0x91;

	if (!bRWSMBus(SmBat_Ch, SMbusWW, SmBat_Addr, C_SET_CSP_MODE, &wTemp[0], SMBus_NoPEC))
	{
		SET_MASK(u8BAT1_CSP_Debug,SET_CSP_DISABLE_FAIL);
	}
}

/*
 * Reading CSP enable BIT by followed Read Word sequence
 * Read command : 0x4C
 * b[0] = CSP function enable
 * b[1] = CSP function meet the cycle count threshold
 * b[6] = CSP function active (Voltage Step down)
 */
void CheckBatCSPModeState(void)		// [CHECKED] NEED TO CHECK WMI Command Type 0x56 of Command 1 (Read BIOS Config)
{
	if (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
	{
		if (!bRWSMBus(SmBat_Ch, SMbusRW, SmBat_Addr, C_GET_CSP_MODE, &u8BAT1_CSP_Status_L, SMBus_NoPEC))
		{
			SET_MASK(u8BAT1_CSP_Debug, GET_CSP_STATUS_FAIL);
			return;
		}

		if (IS_MASK_SET(u8BAT1_CSP_Status_L, bat_csp_actived))
		{
			SET_MASK(u8BAT1_CSP_STA, BCU_BAT_CSP_ACTIVED);
		}
		else
		{
			CLEAR_MASK(u8BAT1_CSP_STA, BCU_BAT_CSP_ACTIVED);
		}

		if (IS_MASK_SET(u8BAT1_CSP_Status_L, bat_csp_enable) != IS_MASK_SET(u8BAT1_MISC3, bat1_csp_en))
		{
			if (IS_MASK_SET(u8BAT1_MISC3, bat1_csp_en))
			{
				SetBatCSPModeEnable();
			}
			else
			{
				SetBatCSPModeDisable();
			}
		}
	}
	else
	{
		u8BAT1_CSP_Status_L = 0;
		u8BAT1_CSP_Status_H = 0;
		u8BAT1_CSP_STA = 0;
		u8BAT1_CSP_Debug = 0;
		u8BAT1_CSP_Data_Status = 0;
	}
}

/*
 * Get Battery CSP external information enable
 */
void GetBatCSPExtInfo(void)		// [CHECKED] NEED TO CHECK ECRAM ADDRESS FOR BIOS READ
{
	UINT8 bTemp[2];

	if (IS_MASK_SET(u8BAT1_CSP_Flag, GET_CSP_EXT_INFO_EN))
	{
		CLEAR_MASK(u8BAT1_CSP_Flag, GET_CSP_EXT_INFO_EN);

		if (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
		{
			/*
			 * Step 1: Write Word Command 0x00 with 1 word data 0x0066
			 */
			bTemp[0] = 0x66;
			bTemp[1] = 0x00;

			if (bRWSMBus(SmBat_Ch, SMbusWW, SmBat_Addr, 0x00, &bTemp[0], SMBus_NoPEC))
			{
				/*
				 * Step 2: Read Block Data by Command 0x23
				 */
				CLEAR_MASK(u8BAT1_CSP_Debug, SET_CSP_EXT_INFO_FAIL);

				if (bRSMBusBlock(SmBat_Ch, SMbusRBK, SmBat_Addr, 0x23, &BAT1_CSP_ExtInfo[0], 28))
				{
					SET_MASK(u8BAT1_CSP_Flag, GET_CSP_EXT_INFO_DONE);
					CLEAR_MASK(u8BAT1_CSP_Debug, GET_CSP_EXT_INFO_FAIL);
					u8BAT1_CSP_Data_Status = READ_CSP_DATA_DONE;
				}
				else
				{
					SET_MASK(u8BAT1_CSP_Debug, GET_CSP_EXT_INFO_FAIL);
					u8BAT1_CSP_Data_Status = READ_CSP_DATA_FAIL;
				}
			}
			else
			{
				SET_MASK(u8BAT1_CSP_Debug, SET_CSP_EXT_INFO_FAIL);
				u8BAT1_CSP_Data_Status = READ_CSP_DATA_FAIL;
			}
		}
		else
		{
			u8BAT1_CSP_Data_Status = READ_CSP_DATA_FAIL;
		}
	}
}

/*
 * Clear battery CSP external enable information
 */
void ClrBatCSPExtInfo(void)
{
	UINT8 i;

	for (i = 0; i < 28; i++)
	{
		BAT1_CSP_ExtInfo[i] = 0;
	}

	CLEAR_MASK(u8BAT1_CSP_Flag, GET_CSP_EXT_INFO_EN);
	CLEAR_MASK(u8BAT1_CSP_Flag, GET_CSP_EXT_INFO_DONE);
}
#endif

/*
 * Battery #1 information manager
 * read battery information
 */
void Bat1DataManager(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8BAT1_MISC3, bat1_valid)
			&& IS_MASK_CLEAR(u8RTM_EVENT, stop_smbus)
			&& IS_MASK_CLEAR(u8BAT1_MISC3, bat1_shipmode))
	{
		/* Polling battery data */
		u8SMBus1_Flag3 |= (F_BAT1_Temp+F_BAT1_Status+F_BAT1_Chg_Curr+F_BAT1_Volt+F_BAT1_Chg_Volt+F_BAT1_Dsg_Volt+F_BAT1_Dsg_Cap+F_BAT1_Curr);
		u8SMBus1_Flag4 |= (F_BAT1_Full_Cap+F_BAT1_RSOC+F_BAT1_Rem_Cap+F_BAT1_Cell1_Volt+F_BAT1_Cell2_Volt+F_BAT1_Cell3_Volt+F_BAT1_Cycle_Count);
		u8SMBus1_Flag2 |= (F_BAT1_Max_Error);

		if (u16BAT1_DVOLT > BAT_4CELL_VOLT)
		{
			/* design voltage over 14000mV for 4S */
			u8SMBus1_Flag4 |= F_BAT1_Cell4_Volt;
		}
	}
}

/*
 * The routine handle battery disharge command of PCU mode. The PCU mode is the
 * oem command of smart selector.
 */
void WMI_Bat_2009(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8BAT1_MISC, pcu_mode_enter))
	{
		/* Enter PCU Mode */
		if (IS_MASK_CLEAR(u8BAT1_MISC, pcu_mode_run))
		{
			/* Run PCU Command */
			if (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
			{
				if (IS_MASK_SET(u8BAT1_MISC, bat1_force_dischg))
				{
					/* PCU Force Discharge command */
					Adp150_OUT();
					SetBatDisChgPin();
					ProcessBatDischarging();
				}
				else
				{
					/* PCU Force Charge command */
					Adp150_IN();
					SetBatDisChgPin();
				}

				SET_MASK(u8BAT1_MISC, pcu_mode_run);
			}
			else
			{
				/* Clear PCU Flag */
				CLEAR_MASK(u8BAT1_MISC, pcu_mode_enter);
				CLEAR_MASK(u8BAT1_MISC, pcu_mode_run);
				CLEAR_MASK(u8BAT1_MISC, bat1_force_dischg);
			}
		}
	}
}

/*
 * Check battery ship mode complete
 */
void CheckBatShipComplete(void)		// [CHECKED]
{
	if (u8BSHP_WaitFinish != 0)
	{
		u8BSHP_WaitFinish--;
#if 0

		if ((u8BSHP_WaitFinish == 0) && (SystemIsS5))
		{
			CLEAR_MASK(u8BAT1_STATUS,bat_in);
			(bRWSMBus(SmBat_Ch, SMbusRW, SmBat_Addr,C_RC_ALARM, &Test_RAM1, 0)) ;
		}

#endif
	}
}

/*
 * Process Manufactory automation charge function
 */
void ProcessMfgAutocharge(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
	{
		if (u8BAT1_RSOC < (u8Mfg_RSOC & 0x7F))
		{
			CLEAR_MASK(u8BAT1_MISC, bat1_force_dischg);
			Adp150_IN();
			/* Set charging flag for OS */
			SET_MASK(u8BAT1_STATE, bat_charging);
			SET_MASK(u8BAT1_CHARGE_STATUS, bat_incharge);
			SetFastChargeControl();
			CheckTimerProtect();
			CheckFastChrgVoltage();
			/* Reset Mfg charge mode */
			u8Mfg_Charge_Flow &= 0x0F;
			/* Set bit4 = charge */
			u8Mfg_Charge_Flow |= 0x10;
		}
		else if (u8BAT1_RSOC > (u8Mfg_RSOC & 0x7F))
		{
			SET_MASK(u8BAT1_MISC, bat1_force_dischg);
			Adp150_OUT();
			/* handle battery discharging */
			ProcessBatDischarging();
			/* Reset Mfg charge mode */
			u8Mfg_Charge_Flow &= 0x0F;
			/* Set bit5 = discharge */
			u8Mfg_Charge_Flow |= 0x20;
		}
		else if (u8BAT1_RSOC == (u8Mfg_RSOC & 0x7F))
		{
			CLEAR_MASK(u8BAT1_MISC, bat1_force_dischg);
			Adp150_IN();
			TurnOffChgBAT1();
			/* Reset Mfg charge mode */
			u8Mfg_Charge_Flow &= 0x0F;
			/* Set bit6 = stop charge */
			u8Mfg_Charge_Flow |= 0x40;
		}
	}
	else
	{
		/* Reset Mfg charge mode */
		u8Mfg_Charge_Flow &= 0x0F;
		/* Set bit7 = error */
		u8Mfg_Charge_Flow |= 0x80;
	}
}

/*
 * Process battery discharge
 */
void ProcessBatDischarging(void)		// [CHECKED]
{
	/*
	 * Process battery discharging
	 */
	if (IS_MASK_CLEAR(u8BAT1_STATE, bat_discharging) && IS_MASK_SET(u8BAT1_STATUS, bat_in))
	{
		/* if not in discharging */
		TurnOffChgBAT1();
		/* set battery discharging flag */
		SET_MASK(u8BAT1_STATE, bat_discharging);
	}
	else
	{
		/* Bat Low Level of Small Memory */
		SetBatLowLevel();
		BatteryDischargeMethod();
		BatteryCriticalLowMethod();
		DischargeBatOTP();
#if (nVidia_DBDC_SUPPORT)
		GpuDynamicBoostHandle();
#endif

		if (IS_MASK_CLEAR(u8BAT1_MISC, bat1_low_wake_on_s3))
		{
			/* S3 Bat Low Wake */
			BatLowWakeUp();
		}

#if (BAT_LOW_SHUTDOWN_SUPPORT)
		/* don't support battery very low shutdown */
		BatLowShutdown();
#endif
	}
}

/*
 * battery low and wakeup from sleep (S3) and battery critical low to
 * hibernation (S4).
 */
void BatLowWakeUp(void)		// [CHCECKED]
{
	if ((u8BAT1_RSOC <= u8BAT_S3WAKE_CAP)
			&& (SystemIsS3)
			&& IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
	{
		if ((--u8BAT1_S3WAKE_Time) == 0)
		{
			if (SystemIsS3)
			{
#ifdef WIN11_24H2_WAKE_EVENT
				/*
				 * AMD suggestion Q-event to notify system when battery low
				 * event in M.S
				 */
				ACPI_Gen_Int(QEVENT_SCI);
				SET_MASK(u8SYS_WAKE_SOURCE, bat_wake);
				WakeUpReasonFIFO(u8SYS_WAKE_SOURCE);
#else
				/* send a power button to wake up system */
				PulseSBPowerButton(T_MS_WAKE);
				SET_MASK(u8SYS_WAKE_SOURCE, bat_wake);
#endif /* end of (AMD_MODERN_STANDBY_S3) */
			}

			u8BAT1_S3Wake_Delay_Time = 15;
			SET_MASK(u8BAT1_MISC, bat1_low_wake_on_s3);
			/* Report battery Critical to OS */
			SET_MASK(u8BAT1_STATE, bat_critical);
			/* For BIOS recognize S3 Critical Low */
			SET_MASK(u8BAT1_STATUS, bat_critical_in_s3);
			/* reload debounce timer */
			u8BAT1_S3WAKE_Time = 10;
		}
	}
	else
	{
		u8BAT1_S3WAKE_Time = 10;
		CLEAR_MASK(u8BAT1_MISC, bat1_low_wake_on_s3);
	}
}

/*
 * Check battery gausage workable, when battery gausage workable
 * The valid bit will set after battery inforamtion read complete
 */
void CheckSMBusStatus(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
	{
		/* battery gauge is working, enter precharge and type ready */
		if (u16Charge_Time >= 5)		/* Change to 5 sec for meet HP spec. */
		{
			if (IS_MASK_SET(u8BAT1_STA_L, sta_fully_charge))
			{
				Transfer2TerminateChrg();
			}
			else
			{
				SetChargerFlowState(WaitingCharge);
				u8BAT1_Full_Time = 0;
				/* set charging flag for OS */
				SET_MASK(u8BAT1_STATE, bat_charging);
				SET_MASK(u8BAT1_CHARGE_STATUS, bat_incharge);
				ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
				WakeUpChargeBattery();
			}
		}
	}
	else
	{
#if 0

		if (bRWSMBus(SmBat_Ch, SMbusRW, SmBat_Addr,C_RSOC, &u8BAT1_RSOC_L, 0))    // Re-try reading smbus
		{
			if (u8BAT1_Id_Task_Flag!=0xFF)
			{
				//if(u8BAT1_Id_Task_Flag!=0xDD)    // Battery isn't OK
				{
					ReadBatteryInformation();
				}
			}
		}
		else
#endif
		{
			if (IS_MASK_CLEAR(u8BAT1_MISC3, bat1_valid) && (u16Charge_Time == 30))
			{
				/* Count 30 Sec */
				/* To make sure charge currnet return to 256 mA after 30 sec */
				u8SBC_ReWrTimer = (SCStep_ReEnableCounter - 30);
			}
		}
	}
}

/*
 * Battery charger state : enter battery fast/normal charging
 */
void Transfer2FastCharge(void)		// [CHECKED]
{
	SetChargerFlowState(NormalCharge);
	u8BAT1_Full_Time = 0;
	u8BAT1_OVP_Time = 0;
	u8BAT1_UVP_Time = 0;
	NormalChargeBattery();
}

/*
 * Battery charger state : enter battery terminate/fully charging
 */
void Transfer2TerminateChrg(void)		// [CHECKED]
{
	/* no charging flag for OS */
	CLEAR_MASK(u8BAT1_STATE, bat_charging);
	/* switch to terminate charge step */
	SetChargerFlowState(TerminateChrg);
	DisableCharger();
	ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
}

#if (HP_BAT_CARE_SUPPORT)
/*
 * battery swelling issue to not charge to fully
 */
void CheckBatteryRSOC(void)		// [CHECKED]
{
	if (u8BAT1_RSOC_Chg_HiLimit)
	{
		if (IS_MASK_CLEAR(u8HP_Sys_Flag, HP_FullyCharged))
		{
			if (u8BAT1_RSOC >= u8BAT1_RSOC_Chg_HiLimit)
			{
				if (u8BAT1_RSOC_Chg_HiLimit != 100)
				{
					SET_MASK(u8HP_Sys_Flag, HP_FullyCharged);
					Transfer2TerminateChrg();
				}
			}
		}
		else if (u8BAT1_RSOC < u8BAT1_RSOC_Chg_LoLimit)
		{
			CLEAR_MASK(u8HP_Sys_Flag, HP_FullyCharged);
		}
		else
		{
			if (u8Charge_Proc_Step != TerminateChrg)
			{
				Transfer2TerminateChrg();
			}
		}
	}
}
#endif

/*
 * Battery charger state : enter battery re-charging
 */
void ReChargeBattery(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8BAT1_CHARGE_STATUS, bat_recharge))
	{
		u8RECHARGE_TIMER++;

		if (u8RECHARGE_TIMER > T_BAT_RECHG_TIME)
		{
			u8RECHARGE_TIMER = 0;
			CLEAR_MASK(u8BAT1_CHARGE_STATUS, bat_recharge);
			BAT_RamDebug(0xCC);
			BAT_RamDebug(0xCC);
		}
	}
}

/*
 * Turn off battery #1 charging
 */
void TurnOffChgBAT1(void)		// [CHECKED]
{
	/* Clr all charging flags, and setting pins */
	CLEAR_MASK(u8BAT1_STATE, bat_charging);
	/* clear battery discharging flag */
	CLEAR_MASK(u8BAT1_STATE, bat_discharging);
	CLEAR_MASK(u8BAT1_CHARGE_STATUS, bat_incharge);
	DisableCharger();
}

/*
 * Read battery information complete
 */
void BatIdentifyDoneMethod(void)		// [CHECKED]
{
	SET_MASK(u8BAT1_MISC3, bat1_valid);
	/* ship mode for SMBus error */
	CLEAR_MASK(u8BAT1_STATUS, bat_shipmode_error);
	/* set OTP default to 55'C (2732+550) New battery OTP */
	u16BAT1_OTP = T_SMB_55;
	SetBatOCPLimit();

	if (u16BAT1_DVOLT > BAT_4CELL_VOLT)
	{
		/* design voltage > 14000mV for 4SxP */
		u8BAT1_Cell = 4;
		/* 17.8V pre-cell 4.45V */
		u16BAT1_OVP = 17800;
		/* 11.8V pre-cell 2.95V */
		u16BAT1_UVP = 11800;
		/* 12V pre-cell 3.0V */
		u16PreCharge_Threshold = 12000;
	}

#ifndef SUP_2S_Battery
	else
	{
		u8BAT1_Cell = 3;
		/* 13.35V pre-cell 4.45V */
		u16BAT1_OVP = 13350;
		/* 11.8V pre-cell 2.95V */
		u16BAT1_UVP = 8850;
		/* 9V pre-cell 3.0V */
		u16PreCharge_Threshold = 9000;
	}

#else
	else if (u16BAT1_DVOLT > BAT_3CELL_VOLT)
	{
		u8BAT1_Cell = 3;
		/* 13.35V pre-cell 4.45V */
		u16BAT1_OVP = 13350;
		/* 11.8V pre-cell 2.95V */
		u16BAT1_UVP = 8850;
		/* 9V pre-cell 3.0V */
		u16PreCharge_Threshold = 9000;
	}
	else
	{
		u8BAT1_Cell = 2;
		/* 13.35V pre-cell 4.45V */
		u16BAT1_OVP = 9000;
		/* 11.8V pre-cell 2.95V */
		u16BAT1_UVP = 5900;
		/* 9V pre-cell 3.0V */
		u16PreCharge_Threshold = 6000;
	}

#endif
#ifdef SUP_Low_Power_OCP
	InitBatOCPLimitChange();
#endif
}

#ifdef SUP_Low_Power_OCP
void InitBatOCPLimitChange(void)
{
	if (u8BAT1_RSOC_L > AC_BAT_OCP_LOW_STEP)
	{
		CLEAR_MASK(BatOCPStep, AcBatOCPStep);	// 40%
	}
	else
	{
		SET_MASK(BatOCPStep, AcBatOCPStep);		// 30%
	}
}

void BatOCPLimitChange(void)
{
	//BYTE fChange = 0;
	if (IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
	{
		if (u8BAT1_RSOC_L > AC_BAT_OCP_LOW_R_STEP)	// 40%
		{
			if (IS_MASK_SET(BatOCPStep, AcBatOCPStep))
			{
				CLEAR_MASK(BatOCPStep, AcBatOCPStep);
				IntelSetSystemPowerState(PState_ACDC_30);
			}
		}
		else if (u8BAT1_RSOC_L < AC_BAT_OCP_LOW_STEP)	// 30%
		{
			if (IS_MASK_CLEAR(BatOCPStep, AcBatOCPStep))
			{
				SET_MASK(BatOCPStep, AcBatOCPStep);
				IntelSetSystemPowerState(PState_ACDC_40);
			}
		}
	}
}
#endif

#if (HP_BAT_COUNTERFEIT_SUPPORT)
/*
 * Check battery information meet HP label
 */
void CheckBatteryCounterfeit(void)		// [CHECKED]
{
	if ((BAT1_MNAME[9] == '-')
			&& (BAT1_MNAME[10] == 'A')
			&& (BAT1_MNAME[11] == 0x00)
			&& (BAT1_MNAME[12] == 0x00)
			&& (BAT1_MNAME[13] == 0x00)
			&& (BAT1_MNAME[14] == 0x00)
			&& (BAT1_MNAME[15] == 0x00))
	{
		SET_MASK(u8BAT1_MISC3, bat1_manufactor_name);
	}
	else
	{
		CLEAR_MASK(u8BAT1_MISC3, bat1_manufactor_name);
	}

	if ((BAT1_CT_LABEL[00] == '6')
			&& (BAT1_CT_LABEL[14] == 0x00)
			&& (BAT1_CT_LABEL[15] == 0x01))
	{
		SET_MASK(u8BAT1_MISC3, bat1_hp_ct_label);
	}
	else
	{
		CLEAR_MASK(u8BAT1_MISC3, bat1_hp_ct_label);
	}
}
#endif

/*
 * Read battery information and store at EC space for ACPI OS
 * This routine will setup a 100ms polling job in SMBus access.
 * And follow the table define to read battery data.
 */
void ReadBatteryInformation(void)		// [CHECKED]
{
	/*
	 * Initial a 100ms SMBus polling while battery insert and gauge working
	 */
	/* Start battery id polling */
	u8BAT1_Id_Task_Flag = 0xFF;
	/* battery 1 identify re-try counter */
	u8BAT1_Id_Time = 100;
	/* table index=0x00 */
	u8BAT1_Id_Data_Index = 0x00;
	u8BAT1_STA_L = 0;
	u8BAT1_Id_Read_Step = BAT_ID_GET_VALID;
	SET_MASK(u8SMBus1_Flag3,F_BAT1_Status);
}

const POLL_BAT_STEP BAT1_ID_RDWD_TBL[] =
{
	{F_BAT1_Status,				&u8SMBus1_Flag3},
	{F_BAT1_Temp,				&u8SMBus1_Flag3},
	{F_BAT1_RSOC,				&u8SMBus1_Flag4},
	{F_BAT1_Dsg_Volt,			&u8SMBus1_Flag3},
	{F_BAT1_Dsg_Cap,			&u8SMBus1_Flag3},
	{F_BAT1_Rem_Cap,			&u8SMBus1_Flag4},
	{F_BAT1_Full_Cap,			&u8SMBus1_Flag4},
	{F_BAT1_Chg_Curr,			&u8SMBus1_Flag3},
	{F_BAT1_Chg_Volt,			&u8SMBus1_Flag3},
	{F_BAT1_Max_Error,			&u8SMBus1_Flag2},
	{F_BAT1_Cycle_Count,		&u8SMBus1_Flag4},
	{F_BAT1_Date,				&u8SMBus1_Flag2},
	{F_BAT1_Spec,				&u8SMBus1_Flag2},
	{F_BAT1_Chem,				&u8SMBus1_Flag2},
	{F_BAT1_Dev_Name,			&u8SMBus1_Flag2},
	{F_BAT1_CT_Label,			&u8SMBus1_Flag2},
	{F_BAT1_Mfg_Name,			&u8SMBus1_Flag2},
	{F_BAT1_SN,					&u8SMBus1_Flag2}
};

/*
 * Read battery identify id after battery plug-in
 */
void PollBat1IdentifyData(void)		// [CHECKED]
{
	UINT8 tbl_len = 0;
	UINT8 idx = 0;

	if (u8BSHP_WaitFinish != 0)
	{
		return;
	}

	if (u8BAT1_Id_Task_Flag != 0xFF)
	{
		return;
	}
	else
	{
		if (u8BAT1_Data_Ready_Time != 0)
		{
			u8BAT1_Data_Ready_Time--;
			return;
		}
	}

	tbl_len = (sizeof(BAT1_ID_RDWD_TBL) / sizeof(POLL_BAT_STEP));

	switch (u8BAT1_Id_Read_Step)
	{
	case BAT_ID_GET_VALID :
		if (IS_MASK_CLEAR(u8SMBus1_Flag3, F_BAT1_Status))
		{
			if (IS_MASK_SET(u8BAT1_STA_L, sta_initialized))
			{
				u8BAT1_Id_Read_Step = BAT_ID_SET_READ;
			}
			else
			{
				SET_MASK(u8SMBus1_Flag3, F_BAT1_Status);
			}
		}

		break;

	case BAT_ID_SET_READ:
		for (idx = 0; idx < tbl_len; idx++)
		{
			SET_MASK(*BAT1_ID_RDWD_TBL[idx].ConditionVar, BAT1_ID_RDWD_TBL[idx].Conditionflag);
		}

		u8SMBus1_Index = 0;
		u8BAT1_Id_Read_Step = BAT_ID_READ_COMPLETE;
		break;

	case BAT_ID_READ_COMPLETE:
		for (idx = 0; idx < tbl_len; idx++)
		{
			if (IS_MASK_SET(*BAT1_ID_RDWD_TBL[idx].ConditionVar, BAT1_ID_RDWD_TBL[idx].Conditionflag))
			{
				break;
			}
		}

		if (idx == tbl_len)
		{
			u8BAT1_Id_Read_Step = BAT_ID_READ_VALID;
		}

		break;

	case BAT_ID_READ_VALID:
		if (IS_MASK_SET(u8BAT1_STA_L, sta_initialized))
		{
			BatIdentifyDoneMethod();
#if (HP_BAT_COUNTERFEIT_SUPPORT)
			CheckBatteryCounterfeit();
#endif
#if (HP_BLT_SUPPORT)
			/* check LTemp status if battery data is vaild!! */
			BatLowTempBehavior();
#endif
			u8BAT1_Id_Read_Step = BAT_ID_READ_DONE;
		}
		else
		{
			u8BAT1_Id_Read_Step = BAT_ID_SET_READ;
		}

		break;

	case BAT_ID_READ_DONE:
		u8BAT1_Id_Task_Flag = 0xDD;
		u8BAT1_Id_Read_Step = BAT_ID_SET_READ;
		break;

	default:
		break;
	}

#if (EC_ELPM_SUPPORT)

	if (IS_MASK_SET(u8PowerSeq_Flag, eLPM_PWRBTN)
			/*
			 * ok or fail, it should be go to next step for power on check.
			 */
			&& ((u8BAT1_Id_Task_Flag == 0xDD) || (u8BAT1_Id_Task_Flag == 0xEE)))
	{
		SET_MASK(u8EC_PSW, ec_automation);
		u8AUTOMATION_RESUME = 1;
		/*
		 * The battery information should be ok,
		 * it can check power on condition immediately.
		 */
		ECAutoMation();
	}

#endif /* EC_ELPM_SUPPORT */
}

/*
 * battery discharging function
 */
void BatteryDischargeMethod(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8POWER_FLAG1, power_on) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
	{
		/* assume not in low state */
		CLEAR_MASK(u8BAT1_STATUS, bat_low);

		if ((u8BAT1_RSOC <= u8BAT_LOW_CAP) && ((++u8BAT1_LOW_TIMER) > 10) && IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))
		{
			/* set battery low flag */
			SET_MASK(u8BAT1_STATUS, bat_low);

			if (u8BAT_WARN_CAP != u8BAT1_RSOC)
			{
				u8BAT_WARN_CAP = u8BAT1_RSOC;
				ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);

				if (u8BAT1_RSOC <= u8BAT_S3WAKE_CAP)
				{
					/* Bat Low Level of Small Memory */
					SET_MASK(u8BAT1_STATE, bat_critical);
				}
			}
		}
	}
	else
	{
		u8BAT1_LOW_TIMER = 0;
		u8BAT_WARN_CAP = u8BAT_LOW_CAP;
	}

#if (PLATFORM_ID == AMD_PLATFORM)
#ifndef NV_TSP_SUPPORT

	/* setup P-state follow battery capacity */
	if (IS_MASK_SET(u8BAT1_STATUS,bat_in) && IS_MASK_SET(u8BAT1_MISC3,bat1_valid))
	{
		switch (u8THERMAL_MODE & 0x0F)
		{
		case quiet_mode :
			if (u8BAT1_RSOC > 10)
			{
				u8SYS_DPLX = 4;
			}
			else
			{
				u8SYS_DPLX = 5;
			}

			break;

		default:
			if (u8BAT1_RSOC > 85)
			{
				u8SYS_DPLX = 0;
			}
			else
			{
				if (u8BAT1_RSOC < 10)
				{
					u8SYS_DPLX = 4;
				}
				else
				{
					u8SYS_DPLX = 0;
				}
			}

			break;
		}
	}

#endif
#endif
}

/*
 * battery critical low function
 */
void BatteryCriticalLowMethod(void)		// [CHECKED]
{
	if ((u8BAT1_RSOC <= u8BAT_S3WAKE_CAP) && IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))
	{
		if (u8BAT1_RSOC == u8BAT_S3WAKE_CAP)
		{
			SET_MASK(u8BAT1_Critical_Action, Reach_low_0);
		}

		if (u8BAT1_RSOC == (u8BAT_S3WAKE_CAP-1))
		{
			SET_MASK(u8BAT1_Critical_Action, Reach_low_1);
		}

		if (u8BAT1_RSOC == (u8BAT_S3WAKE_CAP-2))
		{
			SET_MASK(u8BAT1_Critical_Action, Reach_low_2);
		}

		if ((u8BAT1_RSOC <= (u8BAT_S3WAKE_CAP-1))
				&& (IS_MASK_SET(u8BAT1_Critical_Action, Reach_low_0)
					|| IS_MASK_SET(u8BAT1_Critical_Action, Reach_low_1)
					|| IS_MASK_SET(u8BAT1_Critical_Action, Reach_low_2)))
		{
			if (u8BAT1_Critical_Time <= T_BAT_CRT_LOW_TIME)
			{
				u8BAT1_Critical_Time++;
			}
		}
	}
}

/*
 * Setup battery charging pin. Report AC status to O.S
 */
void SetDischargePin(UINT8 state)		// [CHECKED]
{
	if (state)
	{
		/* Report AC Off-line */
		SetACOffLine();
	}
	else
	{
		if ((!CheckSystemAdpTooSmall()) && IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
		{
			/* Report AC On-line */
			SetACOnLine();
		}
		else
		{
			/* Report AC Off-line */
			SetACOffLine();
		}
	}
}

/*
 * setup battery discharging pin.
 */
void SetBatDisChgPin(void)		// [CHECKED]
{
	if (CheckSystemAdpTooSmall() && IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
	{
		/* 45W adapter switch to battery mode */
		if (IS_MASK_SET(u8POWER_FLAG1, power_on))
		{
			SET_MASK(u8BAT1_MISC, bat1_force_dischg);
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & (IFX_PD | RTK_PD)) && (TYPEC_PD_CHARGER))

			switch (System_Pd_type)
			{
			case IFX_PD:
			case RTK_PD:
				/* Disable port0(portA) */
				PD_SetPowerDisable(0);
				/* Disable port1(portB) */
#if (PD_PortAll >= 2)
				PD_SetPowerDisable(1);
#endif
				break;
			}

#endif
			Adp150_OUT();
			ReloadLearnSetting();
		}
		else
		{
			SetDischargePin(FALSE);
		}
	}
	else
	{
		if (IS_MASK_SET(u8POWER_FLAG1, power_on)
				&& IS_MASK_SET(u8BAT1_MISC, bat1_force_dischg)
				&& IS_MASK_SET(u8POWER_FLAG1, adapter_pin)
				&& IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
		{
			ReloadLearnSetting();
			SetDischargePin(TRUE);
		}
		else if (IS_MASK_SET(u8BAT1_MISC3, bat1_valid)
				 && IS_MASK_SET(u8PsTime_Status, PS_DisableAdapter))
		{
			ReloadLearnSetting();
			SetDischargePin(TRUE);
		}
		else if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin)
				 && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
		{
			ReloadLearnSetting();
			SetDischargePin(TRUE);
		}
		else
		{
			SetDischargePin(FALSE);
		}

		/*
		 * when battery below 1% EC will reset force discharge mode
		 */
		if ((u8BAT1_RSOC < 0x01)
				&& (u16BAT1_RmCap < 0x0100)
				&& IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
		{
			CLEAR_MASK(u8BAT1_MISC, bat1_force_dischg);
			Adp150_IN();
			CLEAR_MASK(u8BAT1_STATE,bat_critical);
			CLEAR_MASK(u8BAT1_MISC, pcu_mode_enter);
			CLEAR_MASK(u8BAT1_MISC, pcu_mode_run);
		}
	}
}

/*
 * Fail ID
 * F1: Wake Charge TMO
 * F2: Pre-Cahrge TMO
 * F3: Pre-Charge OV
 * F4: Fast Charge OV
 * F5: Fast Charge UV
 * F6: Fast Charge TMO
 * F8: battery SMBUS polling data error over 100 times
 * FE: SM-Bus Fail
 */

/*
 * Battery fail : save fail cause and stop charging
 */
void SetBatteryFail(UINT8 FailID)		// NEED TO CHECK
{
	SetChargerFlowState(TerminateChrg);
	SET_MASK(u8BAT1_STATUS, bat_destroy);
	u8BAT1_FAIL_ID = FailID;

	if (u8BAT1_Id_Task_Flag != 0xDD)
	{
		u8BAT1_Id_Task_Flag = 0xEE;
	}
}

/*
 * Battery OVP protect : check battery temperature over protect
 */
void CheckBatOTPOn(UINT8 Now_Step,UINT8 Max_Step)
{
	if (u16BAT1_Temp >= u16BAT1_OTP)
	{
		if ((++u8BAT1_OTP_On_Time) >= T_BAT_OTP_LIMIT)
		{
			SET_MASK(u8BAT1_MISC3,bat1_otp);
			u8BAT1_OTP_On_Time = 0;
#if (BAT_OTP_PSTATE_SUPPORT)
			/* G3S power team requirement : When battery otp occur
			 * 1. disable NV DBDC
			  *2. down P-State
			 */
#if (nVidia_DBDC_SUPPORT)

			if (IS_MASK_CLEAR(u8NV_DB20_Status,NV_DBDC_Disable))
			{
				SET_MASK(u8NV_DB20_Status,NV_DBDC_Otp);
				SET_MASK(u8NV_DB20_Status,NV_DBDC_Disable);
				ECQEvent(Q_DBDC_Disable, SCIMODE_NORMAL);
			}
			else
#endif
			{
				if (Now_Step < Max_Step)
				{
					u8OTP_DPLX++;
				}
			}

#else
			/* change 0.5'C to 0.3'C */
			u16BAT1_OTP = u16BAT1_OTP + 3;
			u8Throttle_Cause = throttle_bat_otp_on;
			EnableDCAPUProcHot();
			EnableSysProtect();
#endif
#ifdef UART_DEBUG
			TxMsg_PS_Change(u8Throttle_Cause);
#endif
		}
	}
	else
	{
		u8BAT1_OTP_On_Time = 0;
	}
}

/*
 * Battery OVP protect : check battery temperature back to mormal
 */
void CheckBatOTPOff(void)
{
	if (IS_MASK_SET(u8BAT1_MISC3,bat1_otp))
	{
		wTemp1 = T_SMB_54;

		if (u16BAT1_Temp <= wTemp1)
		{
			if ((++u8BAT1_OTP_Off_Time) >= T_BAT_OTP_LIMIT)
			{
#if (BAT_OTP_PSTATE_SUPPORT)

				/* G3S power team requirement : When battery otp release
				 * 1. up P-State
				  *2. enable NV DBDC
				 */
				if (u8OTP_DPLX == 0)
				{
#if (nVidia_DBDC_SUPPORT)

					if (IS_MASK_SET(u8NV_DB20_Status,NV_DBDC_Otp))
					{
						CLEAR_MASK(u8NV_DB20_Status,NV_DBDC_Otp);
					}

#endif
					CLEAR_MASK(u8BAT1_MISC3, bat1_otp);
				}
				else
				{
					u8OTP_DPLX--;
				}

				u8BAT1_OTP_Off_Time=0;
#else
				CLEAR_MASK(u8BAT1_MISC3,bat1_otp);
				u16BAT1_OTP = T_SMB_55;
				u8Throttle_Cause = throttle_bat_otp_off;
				DisableDCAPUProcHot();
				DisableSysProtect();
#endif
#ifdef UART_DEBUG
				TxMsg_PS_Change(u8Throttle_Cause);
#endif
			}
		}
		else
		{
			u8BAT1_OTP_Off_Time = 0;
		}
	}
}

/*
 * Battery OTP protect : battery over temperature protection in discharged
 */
void DischargeBatOTP(void)		// NEED TO CHECK
{
	if (IS_MASK_SET(u8BAT1_MISC3,bat1_valid) && IS_MASK_SET(u8POWER_FLAG1,power_on))
	{
#if (PLATFORM_ID == AMD_PLATFORM)
		CheckBatOTPOn(u8OTP_DPLX,u8DPLX_MAX);
#else
		CheckBatOTPOn(u8DPLX,u8DPLX_MAX);
#endif
		CheckBatOTPOff();

		if (u16BAT1_Temp >= T_SMB_594)
		{
			if ((++u8BAT1_OTP_S5_Time) >= T_BAT_OTP_S5_LIMIT)
			{
				u8BAT1_OTP_S5_Time=0;
				SET_MASK(u8RTM_EVENT,bat_hot_to_s4);
				Oem_RequestTriggerS0S5(SC_BatteryOTP, TurnOffRVCC);
			}
		}
		else
		{
			u8BAT1_OTP_S5_Time=0;
			CLEAR_MASK(u8RTM_EVENT,bat_hot_to_s4);
		}
	}
	else
	{
		/* power off and battery not ready */
		CLEAR_MASK(u8BAT1_MISC3,bat1_otp);
		u16BAT1_OTP = T_SMB_55;
	}
}

/*
 * Bat Low Level of Small Memory
 *
 * 4GB or less memory system:
 * Low Battery Level= AC & DC: 10%
 * Critical Battery Level = AC & DC: 5%
 *
 * More than 4GB memory system:
 * Low Battery Level= AC & DC: 12%
 * Critical Battery Level = AC & DC: 7%
 */
void SetBatLowLevel(void)		// [CHECKED]
{
	/* 8% Blinking Bat LED */
	u8BAT_LOW_CAP = HP_Low_battery_level;
	/* 6% Reserve cap Can NOT power on level */
	u8BAT_BOOT_CAP = HP_Reserve_battery_level;
	/* 3% S3 Bat Low Wake */
	u8BAT_S3WAKE_CAP = HP_Critical_battery_level;
}

/*
 * Clear WMI Charger control value
 */
void ResetWMIChargeControl(void)
{
	if (u8WMI_CHARGE_MODE!=0x80)
	{
		u8WMI_CHARGE_MODE = 0x40;
	}
}

/*
 * The function of battery Normal / Fast charger
 */
void NormalChargeBattery(void)
{
	UINT16 wTemp = 0;
#if (SUPPORT_S0_0p7C_LIMIT)
	UINT16 wTemp_0p7C = 0;
#endif
	wTemp = CURR_CHG_128;

	if (IS_MASK_SET(u8Charger_Status, NVDC_Disable_Charger))
	{
		/* set charge currnt to 0 when NVDC mode need disable hybrid power!! */
		wTemp = 0;
	}
	else if (SystemIsS0 && (IS_MASK_SET(u8SYS_MISC2, cpu_prochot) || IS_MASK_SET(u8BAT1_CHARGE_STATUS, bat_recharge)))
	{
		/* set charge current to 128mA when OCP occurred. */
		wTemp = CURR_CHG_128;
	}
	else
	{
#if (SUPPORT_S0_0p7C_LIMIT)
		wTemp_0p7C = ((u16BAT1_DCAP * 7) / 10);

		if (SystemIsS0 && (u8BAT1_RSOC <= 50))
		{
			if (u16BAT1_CC < wTemp_0p7C)
			{
				wTemp = SBC_ChargeCurrent(u16BAT1_CC);
			}
			else
			{
				wTemp = SBC_ChargeCurrent(wTemp_0p7C);
			}
		}
		else
		{
			wTemp = SBC_ChargeCurrent(u16BAT1_CC);
		}

#else
		wTemp = SBC_ChargeCurrent(u16BAT1_CC);
#endif

		if (wTemp > CURR_MAXCHG)
		{
			/* Modify from 3600 mA to 3920 mA */
			wTemp = CURR_MAXCHG;
		}
	}

#ifdef BQ24800

	if ((wTemp < CURR_CHG_256) && (wTemp != 0))
	{
		wTemp = CURR_CHG_256;
	}

#endif
	u16SBC_Chg_Curr_Last = wTemp;
	u16SBC_Charge_Current = wTemp;
#ifdef SUP_CV_NOT_ZERO

	if (u16BAT1_CV != 0)
	{
		u16SBC_Charge_Voltage = u16BAT1_CV;
	}
	else
	{
		u16SBC_Charge_Voltage = VOLT_WUCHG;
	}

#else
	u16SBC_Charge_Voltage = u16BAT1_CV;
#endif
	//	u16SBC_Input_Current = u16SBC_InCurr;
	EnableConfigSmartCharger();
}


/*
 * The function of battery Pre-charger
 */
void PreChargeBattery(void)
{
	UINT16 wTemp = 0;
#if (SUPPORT_S0_0p7C_LIMIT)
	UINT16 wTemp_0p7C = 0;
#endif
	wTemp = CURR_PRECHG_128;

	if (u16BAT1_CC <= 150)
	{
		wTemp = CURR_PRECHG_128;
	}
	else if (u16BAT1_CC < 256)
	{
		/* 129~255 mA */
		wTemp = CURR_PRECHG_192;
	}
	else if (u16BAT1_CC < 300)
	{
		wTemp = CURR_PRECHG;
	}
	else
	{
#if (SUPPORT_S0_0p7C_LIMIT)
		wTemp_0p7C = ((u16BAT1_DCAP * 7) / 10);

		if (SystemIsS0 && (u8BAT1_RSOC <= 50))
		{
			if (u16BAT1_CC < wTemp_0p7C)
			{
				wTemp = SBC_ChargeCurrent(u16BAT1_CC);
			}
			else
			{
				wTemp = SBC_ChargeCurrent(wTemp_0p7C);
			}
		}
		else
		{
			wTemp = SBC_ChargeCurrent(u16BAT1_CC);
		}

#else
		wTemp = SBC_ChargeCurrent(u16BAT1_CC);
#endif

		if (wTemp > CURR_MAXCHG)
		{
			/* Modify from 3600 mA to 3920 mA */
			wTemp = CURR_MAXCHG;
		}
	}

#ifdef BQ24800

	if ((wTemp < CURR_CHG_256) && (wTemp != 0))
	{
		wTemp = CURR_CHG_256;
	}

#endif
	u16SBC_Charge_Current = wTemp;
	u16SBC_Charge_Voltage = u16BAT1_CV;
	//	u16SBC_Input_Current = u16SBC_InCurr;
	EnableConfigSmartCharger();
}

/*
 * Clear battery fail counter
 */
void clear_bat1_fail_counter(void)
{
	u16BAT1_Fail_Count = 0x00;
}

/*
 * Report selector state.
 * SELECTOR_STATE:
 *  B[0] : First battery exist                    B[8] : First battery in discharging
 *  B[1] : Second battery exist                   B[9] : Second battery in discharging
 *  B[2] :                                        B[A] : (11XX) Charging battery
 *  B[3] :                                        B[B] : (00XX) stop charging battery
 *  B[4] : Charge first battery by host request   B[C] : First battery connected to SMBus
 *  B[5] : charge second battery by host request  B[D] : Second battery connected to SMBus
 *  B[6] : (11XX) AC adapter plugged in           B[E] :
 *  B[7] : (00XX) AC adapter remove               B[F] :
 */
#if 0
const sGetSelState code asGetSelState[]=
{
	//{BIT4,  &SELECTOR_STATE2,   abat_inUSE,         &ABAT_MISC      },
	//{BIT5,  &SELECTOR_STATE2,   bbat_inUSE,         &BBAT_MISC      },
	{BIT5,  &SELECTOR_STATE2,   bat_in,        	&u8BAT1_STATUS },
	{BIT0,  &SELECTOR_STATE2,   bat_discharging,    &u8BAT1_STATE     },
	{BIT1,  &SELECTOR_STATE2,   bbat_dischg,        &BBAT_STATUS    },

	{BIT4,  &SELECTOR_STATE1,   bat1_force_dischg,        &u8BAT1_MISC      },
	//{BIT5,  &SELECTOR_STATE1,   force_chgB,         &BBAT_MISC      },
	{BIT0,  &SELECTOR_STATE1,   bat_in,        	&u8BAT1_STATUS },
	{BIT1,  &SELECTOR_STATE1,   bbat_in,            &BBAT_STATUS    }
};

/*
 * read battery selector status
 */
void GetSelectorState(void)
{
	SELECTOR_STATE1=0x00;
	SELECTOR_STATE2=0x00;
	ITempB01 = 0x00;

	while (ITempB01<(sizeof(asGetSelState)/sizeof(sGetSelState)))
	{
		if (IS_MASK_SET(*asGetSelState[ITempB01].ConditionVar,asGetSelState[ITempB01].Conditionflag))
		{
			SET_MASK(*asGetSelState[ITempB01].Var,asGetSelState[ITempB01].flag);
		}
		else
		{
			CLEAR_MASK(*asGetSelState[ITempB01].Var,asGetSelState[ITempB01].flag);
		}

		ITempB01++;
	}

	if (IS_MASK_SET(u8BAT1_CHARGE_STATUS,bat_incharge))
	{
		SELECTOR_STATE2^=0x0F;
	}

	if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
	{
		SELECTOR_STATE1^=0xF0;
	}
}
#endif

/*
 * bit0 	: AC flag,
 * bit1 	: Bat flag,
 * bit2 	: charging,
 * bit3 	: Discharging
 * bit4 	: Bat warn,
 * bit5 	: Bat low,
 * bit6/7 	: reserved
 */
const sMBatState  asMBatState[]=
{
	{BIT0,  adapter_in,        		&u8POWER_FLAG1        	},
	{BIT1,  bat_in,          		&u8BAT1_STATUS     	},
	{BIT2,  bat_incharge,      		&u8BAT1_CHARGE_STATUS 	},
	{BIT3,  bat_discharging, 		&u8BAT1_STATE      	},
	{BIT5,  bat_low,         		&u8BAT1_STATUS     	},
};

/*
 * Read Battery #1 status
 */
UINT8 GetBat1AcpiStatus(void)
{
	UINT8 index;
	UINT8 counter;
	index = 0x00;
	counter = 0x00;

	while (counter<(sizeof(asMBatState)/sizeof(sMBatState)))
	{
		if (IS_MASK_SET(*asMBatState[counter].ConditionVar,asMBatState[counter].Conditionflag))
		{
			SET_MASK(index,asMBatState[counter].flag);
		}

		counter++;
	}

	return (index);
}

#if (BAT_LOW_SHUTDOWN_SUPPORT)
/*
 * if battery RSOC = 0, and RM < 20 mAh, de-bounce 5 times then shutdown system
 */
void BatLowShutdown(void)		// [CHECKED]
{
	UINT8 checkshutdown;

	if (SystemIsS0)
	{
		/* S0 only */
		/* Pre-clear shutdown flag. */
		checkshutdown = 0x00;

		if ((u8BAT1_RSOC == 0x00) && IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin))
		{
			/* DC mode and RSOC ==0 */
			if ((u16BAT1_RmCap < 20) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
			{
				/* battery remaining capacity < 50mAh */
				checkshutdown = 0x01;
			}
		}

		if (checkshutdown == 0x01)
		{
			if (++u8BAT1_Dead_Time > 5)
			{
				Oem_RequestTriggerS0S5(SC_BatLow, TurnOffRVCC);
				u8BAT1_Dead_Time = 0x00;
			}
		}
		else
		{
			u8BAT1_Dead_Time = 0x00;
		}
	}
}
#endif /* (BAT_LOW_SHUTDOWN_SUPPORT) */

#if (EC_HP_WMI07_SUPPORT)
/*
 * Clear SMBus Information Buffer
 */
void ResetSMBInfoBuff(void)
{
	UINT8 i;

	for (i=0; i<96; i++)
	{
		SMBInfoBuff[i] = 0;
	}
}

/*
 * Clear ACPI SMBus Buffer
 */
void ResetBatDataBuff(void)
{
	UINT8 i;

	for (i=0; i<32; i++)
	{
		uACPI_EC_SMBus.SMB_DATA[i] = 0;
	}
}

/*
 * read ACPI SMBus Buffer
 */
void ProcBatData(UINT8 start,UINT8 size)
{
	UINT8 i;

	for (i=0; i<size; i++)
	{
		uACPI_EC_SMBus.SMB_DATA[i] = SMBInfoBuff[start+i];
	}
}

/*
 * Input:	cmd = WMI 0x07 get command
 * Output:	battery information
 */
void ProcBatInfo(UINT8 cmd)
{
	switch (cmd)
	{
	case C_TEMP:		/* 0x08 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_Temp;
		break;

	case C_VOLT:    	/* 0x09 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_Volt;
		break;

	case C_CURRENT: 	/* 0x0A 2bytes */
	case C_AVG_I:   	/* 0x0B 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_Rate;
		break;

	case C_MAX_ERR: 	/* 0x0C 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = *(UINT16 *)&BAT1_MAXERR;
		break;

	case C_RMCAP:   	/* 0x0F 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_RmCap;
		break;

	case C_FCCAP:   	/* 0x10 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_FCC;
		break;

	case C_CHG_I:   	/* 0x14 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_CC;
		break;

	case C_CHG_VOLT:	/* 0x15 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_CV;
		break;

	case C_BATSTS:      /* 0x16 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_Status;
		break;

	case C_CYCLE:       /* 0x17 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_CYCLE;
		break;

	case C_DCAP:        /* 0x18 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_DCAP;
		break;

	case C_DVOLT:       /* 0x19 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_DVOLT;
		break;

	case C_SPEC: 		/* 0x1A 2bytes */
		ProcBatData(8,2);
		break;

	case C_DATE:        /* 0x1B 2bytes */
		ProcBatData(6,2);
		break;

	case C_SNO:         /* 0x1C 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16BAT1_SN;
		break;

	case C_MNAME:       /* 0x20 18bytes */
		ProcBatData(64,18);
		uACPI_EC_SMBus.SMB_BCNT = 18;
		break;

	case C_DNAME:       /* 0x21 9bytes */
		ProcBatData(32,9);
		uACPI_EC_SMBus.SMB_BCNT = 9;
		break;

	case C_DCHEM:       /* 0x22 4bytes */
		ProcBatData(10,4);
		uACPI_EC_SMBus.SMB_BCNT = 4;
		break;

	case C_CELL4V:      /* 0x3C 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16Cell4_Volt;
		break;

	case C_CELL3V:      /* 0x3D 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16Cell3_Volt;
		break;

	case C_CELL2V:      /* 0x3E 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = u16Cell2_Volt;
		break;

	case C_CELL1V:      /* 0x3F 2bytes */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = U16Cell1_Volt;
		break;

	case C_CT_LABEL:    /* 0x70 16bytes */
		ProcBatData(48,16);
		uACPI_EC_SMBus.SMB_BCNT = 16;
		break;

	default:			/* Not support */
		(*(UINT16 *)uACPI_EC_SMBus.SMB_DATA) = 0xFFFF;
		break;
	}

	/* Data ready to use, and clear to inform bios to get information. */
	u8BAT1_INFO_CMD = 0;
}

/*
 * ACPI Battery information
 */
void Hook_AB_Bat1Information(void)
{
	/* reset buffer */
	ResetBatDataBuff();
	/* read bat data by u8BAT1_INFO_CMD */
	ProcBatInfo(u8BAT1_INFO_CMD);
}
#endif /* (EC_HP_WMI07_SUPPORT) */

/*
 * Change battery charge current in OCP
 */
void OCPSetChargeCurrent(void)
{
	if (IS_MASK_SET(u8BAT1_STATUS,bat_in) && IS_MASK_SET(u8BAT1_MISC3,bat1_valid))
	{
		if (IS_MASK_CLEAR(u8BAT1_STA_L,sta_fully_charge))
		{
			/* set charge current to 128mA immediatly. */
			NormalChargeBattery();
		}
	}
}

/*
 * Clear battery fail counter
 */
void SetBatFailCounter(void)
{
	if (IS_MASK_CLEAR(u8BAT1_STATUS,bat_shipmode_error) && (u8BAT1_Data_Ready_Time==0) && (u8BSHP_WaitFinish==0))
	{
		if (++u16BAT1_Fail_Count >= T_BAT_FAIL_LIMIT)
		{
			/* >= 600 times */
			SetBatteryFail(Bat_SMBUSError);
		}
	}
}

#if (Note_BIOS_Batlow)
/*
 * Notify O.S when battery low capacity
 */
void BatteryLowEvent(void)
{
	if (IS_MASK_CLEAR(u8POWER_FLAG1,adapter_in)))
	{
		if (u8BAT1_ROSC_Low==0)
		{
			u8BAT1_ROSC_Low = u8BAT_LOW_CAP;
		}

		if (u8BAT1_RSOC < u8BAT1_ROSC_Low)
		{
			ECQEvent(Q_BATTERY_LOW, SCIMODE_NORMAL);
			u8BAT1_ROSC_Low = u8BAT1_RSOC;
		}
	}
}
#endif /*(Note_BIOS_Batlow)*/
#endif /*(BAT_CHARGER_SUPPORT)*/

/*
 * ACPI Battery Trip Point function
* Windows Set Trip Point reference battery fully charge capacity and remaining
 * capacity. The Trip Point method need use remaining capacity in ACPI OS not
 * real remaining capacity of battery.
 */
void BTP_Function(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in) && IS_MASK_SET(u8BAT1_STATE, bat_charging))
	{
		/* battery in charged */
		if (u8BAT1_RMCAP_H == u16BAT_TRIP_POINT_Hi)             //rm>btp
		{
			if (u8BAT1_RMCAP_L > u16BAT_TRIP_POINT_Lo)
			{
				ECQEvent(Q_BTP_EVENT, SCIMODE_ACPI_SMBUS);
			}
		}
		else if (u8BAT1_RMCAP_H > u16BAT_TRIP_POINT_Hi)
		{
			ECQEvent(Q_BTP_EVENT, SCIMODE_ACPI_SMBUS);
		}
		else
		{
		}
	}
	else
	{
		/* battery in discharged */
		if (u8BAT1_RMCAP_H == u16BAT_TRIP_POINT_Hi)             //rm>btp
		{
			if (u8BAT1_RMCAP_L < u16BAT_TRIP_POINT_Lo)
			{
				ECQEvent(Q_BTP_EVENT, SCIMODE_ACPI_SMBUS);
			}
		}
		else if (u8BAT1_RMCAP_H < u16BAT_TRIP_POINT_Hi)
		{
			ECQEvent(Q_BTP_EVENT, SCIMODE_ACPI_SMBUS);
		}
		else
		{
		}
	}
}

#ifdef HP_CONNECTEDSTANDBY
#if (BAT_CHARGER_SUPPORT)
const sbatFirstData  BAT1_InCsInfo[ ] =
{
	{C_RSOC,        &u8BAT1_RSOC_L    		},
	{C_CURRENT, 	&u8BAT1_RATE_L    		},
	{C_VOLT, 		&u8BAT1_VOLT_L    		},
	{C_BATSTS,   	&u8BAT1_STA_L     		},
	{C_RMCAP, 		&u8BAT1_RMCAP_L      	},
	{C_TEMP, 		&u8BAT1_TEMP_L    		},

};

/*
 * Read battery information in M.S mode
 */
void ReadBatInCs(void)
{
	if (IS_MASK_CLEAR(u8BAT1_STATUS,bat_in))
	{
		return;
	}

	if (u8CS_BAT1_Info_Step < (sizeof(BAT1_InCsInfo)/sizeof(sbatFirstData)))
	{
		if (!bRWSMBus(SmBat_Ch, SMbusRW, SmBat_Addr, BAT1_InCsInfo[u8CS_BAT1_Info_Step].Cmd, BAT1_InCsInfo[u8CS_BAT1_Info_Step].Var, SMBus_NoPEC))
		{
			if (++u16BAT1_Fail_Count>=T_BAT_FAIL_LIMIT)
			{
				/* Shutdown */
				u8HOST_CS_FLAG = 0;
				ExternalTimerIRQ = 0;
				Oem_DoTriggerS0S5(SC_CS_BatFail, TurnOffRVCC);
			}
		}

		u8CS_BAT1_Info_Step++;
	}
	else
	{
		u8CS_BAT1_Info_Step = 0;
	}
}
#endif /*BAT_CHARGER_SUPPORT*/
#endif /*HP_CONNECTEDSTANDBY*/

#if (HP_BLT_SUPPORT)
/*
 * HP Battery Low Temperature behavior
 */
void CheckBatBusFree(void)
{
	UINT8 delay;

	/* Delay 300us */
	do
	{
		for (delay=0x00; delay<5; delay++)
		{
			/* Delay 15.26 us */
			WNCKR = 0x00;
			/* Delay 15.26 us */
			WNCKR = 0x00;
			/* Delay 15.26 us */
			WNCKR = 0x00;
			/* Delay 15.26 us */
			WNCKR = 0x00;
		}
	}
	while (CheckSMBusFree(SmBat_Ch)==SMBus_Busy);
}

/*
 * Battery Low Temperature Behavior
 */
void BatLowTempBehavior(void)		// NEED TO CHECK
{
	UINT8 u8_i2c_rd_byte_count;
	UINT8 u8_i2c_wr_byte_count;

	if (IS_MASK_CLEAR(u8BAT1_STATUS,bat_in)
			|| IS_MASK_CLEAR(u8BAT1_MISC3, bat1_valid)
			|| IS_MASK_SET(u8BAT1_MISC3,bat1_shipmode))
	{
		CLEAR_MASK(u8BAT1_MISC3,bat1_low_temp);
		return;
	}

	PD_I2C_Write_Buffer[0] = 0x00;
	PD_I2C_Write_Buffer[1] = 0x56;
	PD_I2C_Write_Buffer[2] = 0x00;
	PD_I2C_Write_Buffer[7] = 0x00;
	u8_i2c_wr_byte_count = 3;
	u8_i2c_rd_byte_count = 0;

	if (!I2CCompatibleWrite2Read(SmBat_Ch, SmBat_Addr,
								 u8_i2c_wr_byte_count, &PD_I2C_Write_Buffer[0],
								 u8_i2c_rd_byte_count, &PD_I2C_Write_Buffer[8]))
	{
		PD_I2C_Write_Buffer[7] |= 0x0F;
	}

	/* make sure bus is free. */
	CheckBatBusFree();
	u8_i2c_wr_byte_count = 1;
	u8_i2c_rd_byte_count = 8;
	PD_I2C_Write_Buffer[0] = 0x44;

	if (!I2CCompatibleWrite2Read(SmBat_Ch, SmBat_Addr,
								 u8_i2c_wr_byte_count, &PD_I2C_Write_Buffer[0],
								 u8_i2c_rd_byte_count, &PD_I2C_Write_Buffer[8]))
	{
		PD_I2C_Write_Buffer[7] |= 0xF0;
	}

	if (PD_I2C_Write_Buffer[7] == 0)
	{
		if (PD_I2C_Write_Buffer[0x0D]&0x40)
		{
			SET_MASK(u8BAT1_MISC3,bat1_low_temp);
			u16LTB_Point = u16BAT1_Temp;
		}
		else
		{
			CLEAR_MASK(u8BAT1_MISC3,bat1_low_temp);
		}
	}
}

/*
 * Battery Alert Message
 */
void BatteryAlertMessage(void)
{
	UINT8 bBatCapLow, bBatLowTemp;
	/* Keep battery changed notice flag for BIOS read.
	 * Request BIOS to clear this flag after BIOS read */
	u8BAT1_ALERT_MSG &= bat1_msg_changed;

	if (IS_MASK_SET(u8BAT1_STATUS,bat_in) && IS_MASK_SET(u8BAT1_MISC3,bat1_valid))
	{
		if ((u16BAT1_DCAP >> 2) >= u16BAT1_FCC)
		{
			/* (Battery DC/4) >= Battery FCC */
			bBatCapLow = TRUE;
		}
		else
		{
			bBatCapLow = FALSE;
		}

		if (IS_MASK_SET(u8BAT1_MISC3,bat1_low_temp))
		{
			bBatLowTemp = TRUE;
		}
		else
		{
			bBatLowTemp = FALSE;
		}

		if (bBatCapLow == TRUE)
		{
			if (bBatLowTemp == TRUE)
			{
				if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin))
				{
					CLEAR_MASK(u8BAT1_ALERT_MSG,bat_msg_601);
					SET_MASK(u8BAT1_ALERT_MSG,bat_msg_607);
				}
				else
				{
					CLEAR_MASK(u8BAT1_ALERT_MSG,bat_msg_601);
					CLEAR_MASK(u8BAT1_ALERT_MSG,bat_msg_607);
				}
			}
			else
			{
				SET_MASK(u8BAT1_ALERT_MSG,bat_msg_601);
				CLEAR_MASK(u8BAT1_ALERT_MSG,bat_msg_607);
			}
		}
		else
		{
			CLEAR_MASK(u8BAT1_ALERT_MSG,bat_msg_601);
			CLEAR_MASK(u8BAT1_ALERT_MSG,bat_msg_607);
		}

#ifdef HP_25C1_BATTERY_CHANGED

		if (CheckBatteryChanged()
				&& ((u8BAT1_CHD_ID0 == 'Q')
					&& (u8BAT1_CHD_ID1 == 'C')
					&& (u8BAT1_CHD_ID2 == 'I')))
		{
			SET_MASK(u8BAT1_ALERT_MSG,bat1_msg_changed);
		}

#endif
	}
	else
	{
		CLEAR_MASK(u8BAT1_ALERT_MSG,bat_msg_601);
		CLEAR_MASK(u8BAT1_ALERT_MSG,bat_msg_607);
	}

	BAT_RamDebug(0x7B);
	BAT_RamDebug(u8BAT1_ALERT_MSG);
}
#endif

/*
 * Clear all buffer for system I
 */
void ClearSystemIBuffer(void)
{
	int i;

	for (i = 0; i < 16; i++)
	{
		u16SYSW_Avg_Buf[i] = 0x00;
		u8SYSI_Avg_Buf[i] = 0x00;
	}

	u8SYSW_Index = 0;
	u16SYSI_Average = 0;
	u16SYSW_Average = 0;
	u8Throttle_On_Time = 0;
	u16Throttle_Off_Time = 0;
	u8OCP_Peak_Time = 0;
	//	CLEAR_MASK(u8SYSTEM_STATUS, SysTurboOff);
	CLEAR_MASK(u8SYSTEM_FLAG1,sys_i_ok);
}

/*
 * Clear fail status of ship/storage mode
 */
void ClearShipStorageModeFailStatus(void)		// [CHECKED]
{
	u8SHIP_LED_Mode = 0;
	u8BAT1_SHIP_MODE_STEP = 0;
	u8BAT1_STORAGE_MODE_STEP = 0;
	u16SHIP_T5min_Time = 0;
	u8SHIP_T12HR_Time = 0;
	u16SHIP_LED_Behavior = 0;
}

#ifdef HP_BAT_SHIP_MODE
/*
 * Battery Ship Mode Manager, process battery enter ship mode condition
 * 1. MFG get command then enter ship mode.
 * 2. When battery RSOC lower than critical level, then need enter
 * 	  ship mode.
 * 3.
 */
void BatShipModeManager(void)
{
	/*
	 * Condition-1: MFG get command then enter ship mode.
	 */
	if (u8BAT1_SHIP_MODE_STEP != Bat_Ship_mode_Stop)  // 0x361
	{
		//if (bRWSMBus(SmBat_Ch, SMbusRW, SmBat_Addr, C_BATSTS, &u8BAT1_STA_L, 0))
		//{
		//	//            display_char(u8BAT1_STA_L);
		//}
		if (bRWSMBus(SmBat_Ch, SMbusRW, SmBat_Addr, C_CURRENT, (UINT8 *)&u16BAT1_Rate, 0))
		{
			;
		}

		if (IS_MASK_SET(u8BAT1_MISC3,bat1_valid))
		{
			if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin))
					&& (!Read_ACIN())
					&& (SystemIsS4 || SystemIsS5 || SystemIsDS5)
					//&& IS_MASK_SET(u8BAT1_STA_L,sta_discharging)
					&& ((u16BAT1_Rate == 0) || (u16BAT1_Rate & 0x8000))
					&& (u8PD_SrvDone_Time == 0))
			{
#if (HP_BAT_SHIP_MODE_23C1)

				if ((u8BAT1_SHIP_MODE_STEP == Bat_Ship_mode_Start_SCU)
						|| (u8BAT1_SHIP_MODE_STEP == Bat_Ship_mode_Start))
				{
#if (HP_BAT_SHIP_MODE_25C2)

					if (1)
#else
					if (((u8BAT1_RSOC >= 40) && (u8BAT1_RSOC <= 86))
							|| (IS_MASK_SET(u8STORAGE_MISC, ModeByBatLow)))
#endif
					{
						if (u8BAT1_SHIP_MODE_STEP == Bat_Ship_mode_Start_SCU)
						{
							u8BAT1_SHIP_MODE_STEP = Bat_Ship_mode_Start;
						}

						u8SHIP_LED_Mode = 0;
						BatShipModeMethod();
					}
					else
					{
						if (u8SHIP_LED_Mode == 0)
						{
							u8SHIP_LED_Mode = 1;
							u16SHIP_LED_Behavior = 0x8000;
							u8SHIP_Index = 0;
						}

						SET_MASK(u8SMBus1_Flag4, u8BAT1_RSOC);
					}
				}

#else
				BatShipModeMethod();
#endif	/* (HP_BAT_SHIP_MODE_23C1) */
			}
		}
	}

#if (HP_BAT_CRITICAL_MODE == ENTER_BAT_SHIP_MODE)

	/*
	 * Condition-2: When battery RSOC lower than critical level, then need
	 * enter ship mode.
	 */
	if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin)
			&& IS_MASK_SET(u8BAT1_MISC3,bat1_valid)
			&& (u8BAT1_SHIP_MODE_STEP == Bat_Ship_mode_Stop)
			&& (SystemIsS4 || SystemIsS5 || SystemIsDS5)
			&& (u8BAT1_RSOC <= (u8BAT_S3WAKE_CAP-1)))
	{
		if (u8BSHP_Start_Time < 0x10)
		{
			u8BSHP_Start_Time ++;
		}

		if (u8BSHP_Start_Time > 2)
		{
			/*
			 * just check 2 second, becasue EC enter deep sleep within 3 seconds.
			 */
			u8BAT1_SHIP_MODE_STEP = Bat_Ship_mode_Start;
			/* set flag, did not need blink LED. */
			SET_MASK(u8STORAGE_MISC,ModeByBatLow);
		}
	}
	else
	{
		u8BSHP_Start_Time = 0;
	}

	/*
	 * Condition-3: When battery RSOC lower than critical level, but system had
	 * enter S3 mode, EC need trigger _HOT event.
	 */
	if ((u8BAT1_SHIP_MODE_STEP == Bat_Ship_mode_Stop)
			&& (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin))
			&& IS_MASK_SET(u8BAT1_MISC3,bat1_valid)
			&& (u8BAT1_RSOC <= u8BAT_S3WAKE_CAP))
	{
		if (SystemIsS0)
		{
			u8BSHP_WakeS3_Time=0;
			u8SHIP_EnterS3_Time++;
			CLEAR_MASK(u8STORAGE_MISC,ModeByBatS3Enter);

			if (u8SHIP_EnterS3_Time >= 30) 		/* 1s*30 = 30sec. */
			{
				SET_MASK(u8STORAGE_MISC,ModeByBatS0);
				SET_MASK(u8PLATFORM_MISC,critical_action_in_s3);
			}
		}
		else if (SystemIsS3)
		{
			u8SHIP_EnterS3_Time=0;
			u8BSHP_WakeS3_Time++;
			SET_MASK(u8STORAGE_MISC,ModeByBatS3Enter);

			if (u8BSHP_WakeS3_Time >= 30) 		/* 1s*30 = 30sec */
			{
				SET_MASK(u8STORAGE_MISC,ModeByBatS3);
				/* send a power button to wake up system */
#ifdef WIN11_24H2_WAKE_EVENT
				/*
				 * AMD suggestion Q-event to notify system when battery low
				 * event in M.S
				 */
				ACPI_Gen_Int(QEVENT_SCI);
				SET_MASK(u8SYS_WAKE_SOURCE, bat_wake);
				WakeUpReasonFIFO(u8SYS_WAKE_SOURCE);
				//PulseSBPowerButton(T_MS_WAKE);
#endif
			}
		}
		else if (SystemIsS4 || SystemIsS5 || SystemIsDS5)
		{
			u8SHIP_EnterS3_Time = 0;
			u8BSHP_WakeS3_Time = 0;
		}
	}

#endif	/* (HP_BAT_CRITICAL_MODE == ENTER_BAT_SHIP_MODE) */
}

/*
 * Battery Ship mode service - process enter ship mode
 */
void BatShipModeMethod(void)
{
	UINT8 ada_in = 0;
	UINT8 pwr_btn_press = 0;
	u8SHIP_AC_DEBOUNCE = 0;
	u8SHIP_PSW_DEBOUNCE = 0;

	if (u8SHIP_LED_Mode == 1)
	{
		return;
	}

	TurnOffAllLED();
	DisableAllInterrupt();
#if (EC_EXTWD_SUPPORT)
	DisableExternalWDT();
#endif
	DisableS5_ON();
#ifdef PWRSW_8S_HWRST_SUPPORT
	/* reset PWSW1EN2 */
	SET_MASK(GCR9, BIT2);
#endif
#if (EC_ROM_LOG_SUPPORT)
	/* Show AC LED indicate */
	u8SHIP_LED_Mode=0;
	u8SHIP_Index = 1;
	u16SHIP_LED_Behavior=0x0800;

	if (u8STORAGE_ReEnter)
	{
		/* Save enter ship mode event!! */
		OEM_BatteryStorgeModeLogUpdate(0, ShipModeEnterFromReEnter);
	}
	else if (u8BAT1_RSOC >= u8BAT_S3WAKE_CAP)
	{
		/* Save enter ship mode event!! */
		OEM_BatteryStorgeModeLogUpdate(0, ShipModeEnterFromFACmd);
	}
	else
	{
		/* Save enter ship mode event!! */
		OEM_BatteryStorgeModeLogUpdate(0, ShipModeEnterFromBatLow);
	}

#endif

	while (1)
	{
		if ((u8STORAGE_ReEnter == 0)
				&& (IS_MASK_CLEAR(u8STORAGE_MISC,ModeByBatLow)))
		{
			/* Check if enter ship mode event is NOT re-entery!! */
			ProcessShipStorageModeLED();
		}

		if ((u16SHIP_T5min_Time >=30) /* 3 Sec */
				|| (u8STORAGE_ReEnter == 1)
				|| (IS_MASK_SET(u8STORAGE_MISC,ModeByBatLow))
		   )
		{
			SetBatShipModeStep(u8BAT1_SHIP_MODE_STEP,&u8BAT1_SHIP_MODE_STEP);
		}

		if (Read_ACIN())
		{
			/* Check Ac Adapter in */
			u8SHIP_AC_DEBOUNCE++;

			if (u8SHIP_AC_DEBOUNCE > T_AC_SHIP_IN)
			{
				ada_in = 1;
			}
		}
		else
		{
			u8SHIP_AC_DEBOUNCE = 0;
		}

		if (Read_NBSW())
		{
			/* Check power button pressed */
			u8SHIP_PSW_DEBOUNCE++;

			if (u8SHIP_PSW_DEBOUNCE > T_PWR_SW_SHIP_IN)
			{
				pwr_btn_press = 1;
			}
		}
		else
		{
			u8SHIP_PSW_DEBOUNCE = 0;
		}

		if (ada_in&&pwr_btn_press)
		{
			BRAM[63]=0x55;
#if (EC_ROM_LOG_SUPPORT)
			OEM_BatteryStorgeModeLogUpdate(0, StorgeStopFromPwrBtn);
#endif
			ExternalWDTNow();
		}

		DelayXms(100);
	}
}

/*
 * Battery enter ship mode state machine
 */
void SetBatShipModeStep(UINT8 cmd, UINT8 * bat_ship_mode_step)
{
	UINT16 temp_w;

	switch (cmd)
	{
	case  Bat_Ship_mode_Start:

		/*
		 * battery ship mode : start command (0x01)
		 */
		if (IS_MASK_SET(u8BAT1_STATUS,bat_in))
		{
			SET_MASK(u8BAT1_MISC3,bat1_shipmode);

			/* disable EC deep sleep */
			if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
			{
				TurnOffChgBAT1();
				u8BSHP_WaitStopChg_Time = 50; 	/* 5 sec */
				u8BSHP_StopChg_Time = 3;  		/* 3 times */
				*bat_ship_mode_step = Bat_Ship_mode_StopCharge;
			}
			else
			{
				u8BSHP_WaitStopChg_Time = 50; 	/* 5 sec */
				*bat_ship_mode_step = Bat_Ship_mode_StopCharge;
			}
		}
		else
		{
			*bat_ship_mode_step = Bat_Ship_mode_Fail;
		}

		break;

	case  Bat_Ship_mode_StopCharge:

		/*
		 * battery ship mode : stop charge (0x02)
		 * stop charging in AC adapter / stop bat polling in bat mode
		 */
		if (u8BSHP_WaitStopChg_Time)
		{
			u8BSHP_WaitStopChg_Time--;

			if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
			{
				if (bRWSMBus(SmBat_Ch, SMbusRW, SmBat_Addr, C_CURRENT, (UINT8 *)&u16BAT1_Rate, 0))
				{
					if (u16BAT1_Rate == 0 || (u16BAT1_Rate & 0x8000))
					{
						if (u8BSHP_StopChg_Time)
						{
							u8BSHP_StopChg_Time--;
						}
						else
						{
							*bat_ship_mode_step = Bat_Ship_mode_SendCmd;
						}
					}
				}
			}
			else
			{
				if ((u8SMBus1_Flag2==0) && (u8SMBus1_Flag3==0) && (u8SMBus1_Flag4==0))
				{
					*bat_ship_mode_step = Bat_Ship_mode_SendCmd;
				}
			}
		}
		else
		{
			*bat_ship_mode_step = Bat_Ship_mode_Fail;
		}

		break;

	case Bat_Ship_mode_SendCmd :
#if (EC_ROM_LOG_SUPPORT)
		/* Save enter ship mode event!! */
		OEM_BatteryStorgeModeLogUpdate(0, ShipModeEnterFromHotkey);
#endif
		/*
		 * battery ship mode : ship command (0x03)
		 * send ship command to battery enter ship mode
		 */
		temp_w = Bat_Ship_mode_data;

		if (bRWSMBus(SmBat_Ch, SMbusWW, SmBat_Addr, BattCmdShipMode, (UINT8 *)&temp_w, 0))
		{
			if (bRWSMBus(SmBat_Ch, SMbusWW, SmBat_Addr, BattCmdShipMode, (UINT8 *)&temp_w, 0))
			{
				u8BSHP_Wait_Time = 20;	/* 2 sec */
				ShipMode_On();
				*bat_ship_mode_step = Bat_Ship_mode_Delay;
			}
		}

		break;

	case  Bat_Ship_mode_Delay:

		/*
		 * battery ship mode : ship mode (0x04)
		 * wait battery enter ship mode
		 */
		if (u8BSHP_Wait_Time)
		{
			u8BSHP_Wait_Time--;
		}
		else
		{
			u16BSHP_Complete_Time = 300; // 30sec
			u8SHIP_Nack_Time = 0;
			*bat_ship_mode_step = Bat_Ship_mode_Check_NACK;
		}

		break;

	case  Bat_Ship_mode_Check_NACK:

		/*
		 * battery ship mode : ship mode (0x05)
		 * check battery nack
		 */
		if (u16BSHP_Complete_Time)
		{
			u16BSHP_Complete_Time--;

			if (!bRWSMBus(SmBat_Ch, SMbusRW, SmBat_Addr, C_CURRENT, (UINT8 *)&u16BAT1_Rate, 0))
			{
				/* check smbus NACK */
				u8SHIP_Nack_Time++;

				if (u8SHIP_Nack_Time>3)
				{
					*bat_ship_mode_step = Bat_Ship_mode_Success;
				}
			}
		}
		else
		{
			ReadBatteryInformation();
			*bat_ship_mode_step = Bat_Ship_mode_Fail;
		}

		break;

	case  Bat_Ship_mode_Success:
		/*
		 * battery ship mode : ship mode success (0x10)
		 * battery enter ship mode success
		 */
		CLEAR_MASK(u8BAT1_MISC3,bat1_shipmode);
		ShipMode_Off();
		break;

	case  Bat_Ship_mode_Fail:       /* 0x11 */
		/*
		 * battery ship mode : ship mode fail (0x11)
		 * battery enter ship mode fail
		 */
		CLEAR_MASK(u8BAT1_MISC3,bat1_shipmode);
		ShipMode_Off();
		*bat_ship_mode_step = Bat_Ship_mode_Stop;
		/* show error AC LED indicate!! */
		u8SHIP_LED_Mode = 1;
		u8SHIP_Index = 0;
		u16SHIP_LED_Behavior = 0x8000;
		BRAM[55] = 0x55;
		break;

	case  Bat_Ship_mode_Stop:
		break;

	default:
		ShipMode_Off();
		break;
	}
}

/*
 * battery enter ship mode by hotkey
 */
void HotkeyBatShipMode(UINT8 cmd)		// NEED TO CHECK
{
	if (IS_MASK_CLEAR(u8BAT1_STATUS,bat_hotkey_shipmode))
	{
		/* no hotkey pressed */
		return;
	}

	SetBatShipModeStep(cmd, &u8SHP_Control_Hotkey);
}
#endif	/* HP_BAT_SHIP_MODE */


// Hook at 1 sec
#ifdef HP_BAT_STORAGE_MODE
/*
 * Battery Storage Mode Manager - enter storage mode condition
 * 1. command enter storage mode
 */
void BatStorageModeManager(void)		// NEED TO CHECK
{
	/*
	 * Condition-1: MFG get command then enter storage mode.
	 */
	if (u8BAT1_STORAGE_MODE_STEP != Bat_Storage_mode_Stop)  // 0x34C
	{
		//if (bRWSMBus(SmBat_Ch, SMbusRW, SmBat_Addr, C_BATSTS, &u8BAT1_STA_L, 0))
		//{
		//	//            display_char(u8BAT1_STA_L);
		//}
		if (bRWSMBus(SmBat_Ch, SMbusRW, SmBat_Addr, C_CURRENT, (UINT8 *)&u16BAT1_Rate, 0))
		{
			;
		}

		if (IS_MASK_SET(u8BAT1_MISC3,bat1_valid))
		{
			if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin)) && (!Read_ACIN())
					&& (SystemIsS4 || SystemIsS5 || SystemIsDS5)
					//&& IS_MASK_SET(u8BAT1_STA_L,sta_discharging)
					&& ((u16BAT1_Rate == 0) || (u16BAT1_Rate & 0x8000))
					&& (u8PD_SrvDone_Time == 0))
			{
				BatStorageModeMethod();
			}
		}
	}

#if (HP_BAT_CRITICAL_MODE == ENTER_BAT_STORAGE_MODE)

	/*
	 * Condition-2: When battery RSOC lower than critical level, then need enter
	 * storage mode.
	 */
	if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin)
			&& IS_MASK_SET(u8BAT1_MISC3,bat1_valid)
			&& (u8BAT1_STORAGE_MODE_STEP == Bat_Storage_mode_Stop)
			&& (SystemIsS4 || SystemIsS5 || SystemIsDS5)
			&& (u8BAT1_RSOC <= (u8BAT_S3WAKE_CAP-1)))
	{
		if (u8STORAGE_Start_Time < 0x10)
		{
			u8STORAGE_Start_Time ++;
		}

		if (u8STORAGE_Start_Time > 2)
		{
			/* just check 2 second, becasue EC enter deep sleep within 3 seconds. */
			u8BAT1_STORAGE_MODE_STEP = Bat_Storage_mode_Start;
			/* set flag, did not need blink LED. */
			SET_MASK(u8STORAGE_MISC,ModeByBatLow);
		}
	}
	else
	{
		u8STORAGE_Start_Time = 0;
	}

	/*
	 * Condition-3: When battery RSOC lower than critical level, but system had
	 * enter S3 mode, EC need trigger _HOT event.
	 */
	if ((u8BAT1_STORAGE_MODE_STEP == Bat_Storage_mode_Stop)
			&& (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin))
			&& IS_MASK_SET(u8BAT1_MISC3,bat1_valid)
			&& (u8BAT1_RSOC <= u8BAT_S3WAKE_CAP))
	{
		if (SystemIsS0)
		{
			u8STORAGE_WakeS3_Time = 0;
			u8STORAGE_EnterS3_Time++;
			CLEAR_MASK(u8STORAGE_MISC,ModeByBatS3Enter);

			if (u8STORAGE_EnterS3_Time >= 30) 	/* 1s*30 = 30sec. */
			{
				SET_MASK(u8STORAGE_MISC,ModeByBatS0);
				SET_MASK(u8PLATFORM_MISC,critical_action_in_s3);
			}
		}
		else if (SystemIsS3)
		{
			u8STORAGE_EnterS3_Time = 0;
			u8STORAGE_WakeS3_Time++;
			SET_MASK(u8STORAGE_MISC,ModeByBatS3Enter);

			if (u8STORAGE_WakeS3_Time >= 30) 	/* 1s*30 = 30sec */
			{
				SET_MASK(u8STORAGE_MISC,ModeByBatS3);
#ifdef WIN11_24H2_WAKE_EVENT
				/*
				 * AMD suggestion Q-event to notify system when battery low
				 * event in M.S
				 */
				ACPI_Gen_Int(QEVENT_SCI);
				SET_MASK(u8SYS_WAKE_SOURCE, bat_wake);
				WakeUpReasonFIFO(u8SYS_WAKE_SOURCE);
				/* send a power button to wake up system */
				//PulseSBPowerButton(T_MS_WAKE);
#endif
			}
		}
		else if (SystemIsS4 || SystemIsS5 || SystemIsDS5)
		{
			u8STORAGE_EnterS3_Time = 0;
			u8STORAGE_WakeS3_Time = 0;
		}
	}

#endif
#if (HP_LID_BAT_STORAGE_MODE)

	/*
	 * Condition-3: "Auto_storage_mode" When system is in S4/S5 and lid is close after 10's, then enter storage mode
	 */
	if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin))				/* System is DC mode */
			&& IS_MASK_SET(u8BAT1_MISC3,bat1_valid)					/* Battery is valid */
			&& IS_MASK_CLEAR(u8EC_PSW,ec_lan_wake)
			&& IS_MASK_CLEAR(u8EC_PSW,ec_rtc_wake)
			&& IS_MASK_CLEAR(u8EC_PSW,ec_bt_wake)
			&& IS_MASK_CLEAR(u8EC_PSW,ec_intel_debug)	/* RTC or others wake up event are disable */
			&& IS_MASK_CLEAR(u8SYS_MISC5,acin_auto_poweron)			/* Auto power on when adapter detected function is disable */
			&& IS_MASK_SET(u8SYS_MISC4,sku_6u)					/* Only for 6U SKU */
			&& (u8BAT1_SHIP_MODE_STEP == Bat_Ship_mode_Stop)
			&& (u8BAT1_STORAGE_MODE_STEP == Bat_Storage_mode_Stop)
			&& (SystemIsS4 || SystemIsS5 || SystemIsDS5)		/* System is S5 */
			&& (u8BAT1_RSOC >= u8BAT_S3WAKE_CAP)		/* Battery RSOC >= Battery critical level */
			&& IS_MASK_SET(u8EVENT_STATUS,evt_lid))					/* Lid is close */
	{
		if (u8STORAGE_Start_Time < AutoStorageMode_Cnt)
		{
			u8STORAGE_Start_Time++;
		}

		u8STORAGE_Start_Time += u8AutoStorage_Wake;

		if (u8STORAGE_Start_Time >= AutoStorageMode_Cnt)
		{
			if (!Read_LID())
			{
				return;
			}
			else
			{
				u8BAT1_STORAGE_MODE_STEP = Bat_Storage_mode_Start_LID;
			}
		}
	}
	else
	{
		u8STORAGE_Start_Time = 0;
		u8AutoStorage_Wake = 0;
	}

#endif	/* (HP_LID_BAT_STORAGE_MODE) */
}

/*
 * Battery Storage Service - process battery enter storage mode
 *
 */
void BatStorageModeMethod(void)
{
	UINT8 ada_in = 0;
	UINT8 pwr_btn_press = 0;
	UINT8 PD_in = 0;

	if (u8BAT1_STORAGE_MODE_STEP == Bat_Storage_mode_Start_SCU)
	{
#if (HP_BAT_SHIP_MODE_25C2)

		if (1)
#else
		if ((u8BAT1_RSOC >= 40) && (u8BAT1_RSOC <= 86))
#endif
		{
			u8SHIP_LED_Mode =0;
			u8SHIP_Index = 1;
			u16SHIP_LED_Behavior = 0x0800;
#if (EC_ROM_LOG_SUPPORT)

			if (u8STORAGE_ReEnter)
			{
				OEM_BatteryStorgeModeLogUpdate(0, StorgeEnterFromReEnter);
			}
			else
			{
				OEM_BatteryStorgeModeLogUpdate(0, StorgeEnterFromHotkey);
			}

#endif
		}
		else
		{
			if (u8SHIP_LED_Mode==0)
			{
				u16SHIP_LED_Behavior = 0x8000;
			}

			if (u8SHIP_LED_Mode != 1)
			{
				u8SHIP_LED_Mode = 1;
				BRAM[55] = 0x55;
#if (EC_ROM_LOG_SUPPORT)
				OEM_BatteryStorgeModeLogUpdate(0, StorgeExitFromRSOC);
#endif
			}

			return;
		}
	}
	else if (u8BAT1_STORAGE_MODE_STEP == Bat_Storage_mode_Start)
	{
#if (HP_BAT_SHIP_MODE_25C2)

		if (1)
#else
#if (HP_BAT_CRITICAL_MODE == ENTER_BAT_SHIP_MODE)
		if ((u8BAT1_RSOC >= 40) && (u8BAT1_RSOC <= 86))
#elif (HP_BAT_CRITICAL_MODE == ENTER_BAT_STORAGE_MODE)
		if (((u8BAT1_RSOC >= 40) && (u8BAT1_RSOC <= 86))
				|| IS_MASK_SET(u8STORAGE_MISC, ModeByBatLow))
#endif
#endif
		{
			u8SHIP_LED_Mode =0;
			u8SHIP_Index = 1;
			u16SHIP_LED_Behavior = 0x0800;
#if (EC_ROM_LOG_SUPPORT)

			if (u8STORAGE_ReEnter)
			{
				OEM_BatteryStorgeModeLogUpdate(0, StorgeEnterFromReEnter);
			}
			else if (u8BAT1_RSOC >= u8BAT_S3WAKE_CAP)
			{
				OEM_BatteryStorgeModeLogUpdate(0, StorgeEnterFromFACmd);
			}
			else
			{
				OEM_BatteryStorgeModeLogUpdate(0, StorgeEnterFromBatLow);
			}

#endif
		}
		else
		{
			if (u8SHIP_LED_Mode==0)
			{
				u16SHIP_LED_Behavior = 0x8000;
			}

			if (u8SHIP_LED_Mode != 1)
			{
				u8SHIP_LED_Mode = 1;
				BRAM[55] = 0x55;
#if (EC_ROM_LOG_SUPPORT)
				OEM_BatteryStorgeModeLogUpdate(0, StorgeExitFromRSOC);
#endif
			}

			return;
		}
	}

#if (HP_LID_BAT_STORAGE_MODE)
	else if (u8BAT1_STORAGE_MODE_STEP == Bat_Storage_mode_Start_LID)
	{
		u8SHIP_LED_Mode =0;
		u8SHIP_Index = 1;
		u16SHIP_LED_Behavior = 0x0800;
#if (EC_ROM_LOG_SUPPORT)
		OEM_BatteryStorgeModeLogUpdate(0, StorgeEnterFromLid);
#endif
	}

#endif
	u8SHIP_AC_DEBOUNCE = 0;
	u8SHIP_PSW_DEBOUNCE = 0;
	PD_IRQ_DEBOUNCE = 0;
	TurnOffAllLED();
	DisableAllInterrupt();
#if (EC_EXTWD_SUPPORT)
	DisableExternalWDT();
#endif

	while (1)
	{
		switch (u8BAT1_STORAGE_MODE_STEP)
		{
		case  Bat_Storage_mode_Start:         /* 0x01 */
		case  Bat_Storage_mode_Start_SCU:     /* 0x02 */
#if (HP_LID_BAT_STORAGE_MODE)
		case  Bat_Storage_mode_Start_LID:     /* 0x04 */
#endif
			/*
			 * Check if factory / SCU command then need wait 30 counter
			 * - if battery low
			 * - if EC need re-enter again
			 */
#if (HP_BAT_CRITICAL_MODE == ENTER_BAT_SHIP_MODE)
			if ((u16SHIP_T5min_Time >= 30) || (u8STORAGE_ReEnter == 1))
#elif (HP_BAT_CRITICAL_MODE == ENTER_BAT_STORAGE_MODE)
			if ((u16SHIP_T5min_Time >= 30) || (IS_MASK_SET(u8STORAGE_MISC,ModeByBatLow))
					|| (u8STORAGE_ReEnter == 1))
#endif
			{
				ECWTemp0 = Bat_Storage_mode_data;

				if (bRWSMBus(SmBat_Ch, SMbusWW, SmBat_Addr, BattCmdStorageMode, (UINT8 *)&ECWTemp0, 0))
				{
					u8BAT1_STORAGE_MODE_STEP = Bat_Storage_mode_WaitOff;
				}
				else
				{
					u8SHIP_LED_Mode =1;
					BRAM[55]=0x55;
				}
			}

			break;

		case  Bat_Storage_mode_WaitOff:       /* 0x03 */
			Set_EC_SMBUS0(Set_SMBUS2OUTPUT_LOW);
			break;

		default:
			break;
		}

#if (HP_BAT_CRITICAL_MODE == ENTER_BAT_SHIP_MODE)

		if (u8STORAGE_ReEnter == 0)
#elif (HP_BAT_CRITICAL_MODE == ENTER_BAT_STORAGE_MODE)
		if ((u8STORAGE_ReEnter == 0) && (IS_MASK_CLEAR(u8STORAGE_MISC,ModeByBatLow)))
#endif
		{
			/* Check if enter ship mode event is NOT re-entery!! */
			ProcessShipStorageModeLED();
		}

		/* Check power button pressed */
		if (Read_NBSW())
		{
			u8SHIP_PSW_DEBOUNCE++;

			if (u8SHIP_PSW_DEBOUNCE > T_PD_IN)
			{
				pwr_btn_press = 1;
			}
		}
		else
		{
			u8SHIP_PSW_DEBOUNCE = 0;
		}

		if (Read_ACIN())
		{
			/* Check Ac in */
			u8SHIP_AC_DEBOUNCE++;

			if (u8SHIP_AC_DEBOUNCE > T_AC_STORAGE_IN)
			{
				ada_in = 1;
			}
		}
		else
		{
			u8SHIP_AC_DEBOUNCE = 0;
		}

#if (TYPEC_PD_SUPPORT)

		if (IS_PD1_IRQ_ASSERT())
		{
			/* Check PD in */
			PD_IRQ_DEBOUNCE++;

			if (PD_IRQ_DEBOUNCE > T_PWR_SW_STORAGE_IN)
			{
				PD_in = 1;
			}
		}
		else
		{
			PD_IRQ_DEBOUNCE = 0;
		}

#endif

		if (ada_in|pwr_btn_press|PD_in)
		{
			ExternalWDTNow();
		}

		DelayXms(100);
	}
}
#endif	/* (HP_BAT_STORAGE_MODE) */

/*-----------------------------------------------------------------------------
 * End of OEM_BATTERY.C */
