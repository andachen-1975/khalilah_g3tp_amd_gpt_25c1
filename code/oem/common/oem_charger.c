/*
 * TITLE: OEM_CHARGER.C - Battery charger control routine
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
#include "SmartAdapterTab.h"

/*
 * Local Parameter Process Definition
 */
#define DEBUG_CHARGER           FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_CHARGER)
	#define BATCHG_RamDebug(x)     	RamDebug(x)
#else
	#define BATCHG_RamDebug(x)     	{}
#endif

#ifdef UART_DEBUG
/*
 * UART Message : battery charger configuration
 */
void UartMsgEnableConfigSmartCharger()
{
	if ((u8Uart_Msg_Device,F_Msg_Charger) && IS_MASK_SET(u8BAT1_State,bat_charging))
	{
		my_print2(0,"ConfigCharger \n\r ");
	}
}
#endif

/*
 * Write wData to battery charger
 */
UINT8 write_bat_charger(UINT8 bCmd,UINT16 * wData)
{
	return bRWSMBus(Charger_SMBusCh, SMbusWW, Charger_Addr, bCmd, (UINT8 *) wData, 0);
}

/*
 * Initialize battery charger in power-on-reset state
 * The smbus center not workable, use direct smbus access in each step.
 */
void InitCharger(void)
{
	/*
	 * set T1 and T2 duration!!
	 */
	u16SBC_T1_T2 = DEFAULT_T1_T2;
	write_bat_charger(C_T1T2Duration, &u16SBC_T1_T2);
	/*
	 * set CTRL0 register!!
	 */
	u16SBC_Control0 = DEFAULT_CHARGE_CTRL0;
	write_bat_charger(C_ChargeControl0, &u16SBC_Control0);
	/*
	 * set CTRL1 register!!
	 */
	u16SBC_Control1 = DEFAULT_CHARGE_CTRL1;

	if ((IS_MASK_SET(u8Power_Flag1,adapter_in)) || Read_ACIN())
	{
		/* Adapter plug in!! detect AC current
		 * eventmanager not work in power on init
		 * need read ACOK pin from smart charger */
		u16SBC_Control1 &= ~((0x01)<<BIT_AMON_BMON);
	}
	else
	{
		/* Adapter plug out!! detect DC current */
		u16SBC_Control1 |= ((0x01)<<BIT_AMON_BMON);
	}

	write_bat_charger(C_CHG_OPT1, &u16SBC_Control1);
	/*
	 * set CTRL2 register!!
	 */
	u16SBC_Control2 = DEFAULT_CHARGE_CTRL2;
	write_bat_charger(C_CHG_OPT2, &u16SBC_Control2);
	/*
	 * set CTRL3 register!!
	 */
	u16SBC_Control3= DEFAULT_CHARGE_CTRL3;

	if ((IS_MASK_SET(u8Power_Flag1,adapter_in)) || GetACInStatus())
	{
		/* Adapter plug in!! detect AC current */
		u16SBC_Control3&= ~((0x01)<<BIT_AMONBOM_Direction);
	}
	else
	{
		/* Adapter plug out!! detect DC current */
		u16SBC_Control3|= ((0x01)<<BIT_AMONBOM_Direction);
	}

	write_bat_charger(C_CHG_OPT3, &u16SBC_Control3);

	/*
	 * Set charging voltage - 1/2
	 * set MinSystemVoltage!!
	 * Valided bit[13:8] with LSB 256mV
	 */
	if ((IS_MASK_SET(u8Power_Flag1,adapter_in) || GetACInStatus())
			&& IS_MASK_CLEAR(u8BAT1_Status,bat_in))
	{
		/* AC adapter only */
		u16SBC_SYS_Voltage=DEFAULT_CHARGE_AC_SYS_VOLTAGE;
	}
	else
	{
		u16SBC_SYS_Voltage=DEFAULT_CHARGE_DC_SYS_VOLTAGE;
	}

	write_bat_charger(C_SYS_VOLT, &u16SBC_SYS_Voltage);

	/*
	 * Set charging voltage and charger current to wake up battery gasage
	 */
	if (GetACInStatus() && GetBat1Status())
	{
		/* setup charging voltage */
		u16SBC_Charge_Voltage = VOLT_WUCHG_Intersil;
		write_bat_charger(C_ChargeCurrent, &u16SBC_Charge_Voltage);
		/* setup charging current */
		u16SBC_Charge_Current = CURR_WUCHG;
		write_bat_charger(C_ChargeVoltage, &u16SBC_Charge_Current);
		/* setup input current */
		u16SBC_Input_Current=2000 * (AC_CURRENT_SENSE/AC_SENSE_BASE);
		write_bat_charger(C_INPUT_C, &u16SBC_Input_Current);
	}

	/*
	 * set ACProchot!!
	 * Valided bit[12:7] 256mV resolution for 10m-ohm RS1
	 */
	u16SBC_AC_Prochot=DEFAULT_CHARGE_AC_PROCHOT;
	write_bat_charger(C_AC_PHOT, &u16SBC_AC_Prochot);
	/*
	 * set DCProchot!!
	 * Valided bit[18:8] 512mV resolution for 5m-ohm RS2
	 */
	u16SBC_DC_Prochot=DEFAULT_CHARGE_DC_PROCHOT;
	write_bat_charger(C_DC_PHOT, &u16SBC_DC_Prochot);
}

/*
 * The function of checking config smart charger time-out
 */
UINT8 RetryToSetCharger(void)
{
	UINT8 timeout;
	timeout = 0x00;

	if (++u8SBC_Retry_Count>=SCStep_FailCounter)
	{
		u8SBC_Set_Step = SCSTEP_FAIL;
		timeout = 0x01;
	}

	return (timeout);
}

/*
 * Setup charger state and clear access fail count
 */
void SetChargerState(UINT8 nextChargerState)
{
	u8SBC_Set_Step = nextChargerState;
	/* reset time-out counter */
	u8SBC_Retry_Count = 0x00;
}

/*
 * The function of start config smart charger
 */
void EnableConfigSmartCharger(void)
{
#ifdef UART_DEBUG
	UartMsgEnableConfigSmartCharger();
#endif
	SetChargerState(SCSTEP_CHG_RD_REG);
	u8SBC_ReWrTimer = 0x00;
}

/*
 * The function of disable charger
 */
void DisableCharger(void)
{
	u16SBC_Chg_Curr_Last = 0;
	u16SBC_Charge_Current = 0;
	u16SBC_Charge_Voltage = 0;
	u16SBC_Input_Current = u16SBC_InCurr;
	EnableConfigSmartCharger();
}

/*
 * The function of setting charger CC CV IC
 */
void ChargerMethod(void)
{
	switch (u8SBC_Set_Step)
	{
	case SCSTEP_CHG_RD_REG :
		if (IS_MASK_CLEAR(u8BAT1_Ctrl3,bat_shipmode))
		{
			u8SMBus1_Flag8 |= (F_SBC_Get_AC_PH+F_SBC_Get_DC_PH+F_SBC_Get_SYS_V+F_SBC_Get_AC_Lim2+F_SBC_Get_Opt1+F_SBC_Get_Opt2+F_SBC_Get_Opt3);
			u8SMBus1_Flag9 |= (F_SBC_Get_Inp_Curr+F_SBC_Get_Chg_Volt+F_SBC_Get_Chg_Curr);
			SetChargerState(SCSTEP_CHG_WR_REG);
		}

		break;

	case SCSTEP_CHG_WR_REG:
		if ((!u8SMBus1_Flag8) && (!u8SMBus1_Flag9))
		{
			/*
			 * Setting smart charger input current
			 */
			if (IS_MASK_SET(u8BAT1_Ctrl3,bat_valid) &&
					(u8bBAT1_Rsoc > Hybrid_boot_on_RSOC) &&
					(u16BAT1_Temp <= T_SMB_60) &&
					(IS_MASK_SET(u8Power_Flag1,adapter_in)) &&
					(u8Smart_Adpater_Status == 0x01))
			{
				/* Enable hybrid power boost */
				CLEAR_MASK(u8System_Status,HybridBoostOff);
				u16SBC_InCurr = u32AC_Limit_Boost_On;
			}
			else if (IS_MASK_CLEAR(u8BAT1_Ctrl3,bat_valid) ||
					 (u8bBAT1_Rsoc <= Hybrid_boot_off_RSOC) ||
					 (u16BAT1_Temp > T_SMB_60) ||
					 (u8Smart_Adpater_Status != 0x01) ||
					 IS_MASK_CLEAR(u8Power_Flag1,adapter_in))
			{
				/* Disable hybrid power boost */
				SET_MASK(u8System_Status,HybridBoostOff);
				u16SBC_InCurr = u32ACLimit_BoostOff;
			}

			if (SystemIsS5 || SystemIsDS5 || SystemIsS3 || SystemIsDS3)
			{
				/* if system is in S4/S5 then total power add 5W~~ */
				u16SBC_InCurr = u32ACLimit_S5;
			}

			if (u16SBC_InCurr == 0)
			{
				u16SBC_Input_Current= 0x00;
			}
			else
			{
				u16SBC_Input_Current = (UINT16)((u16SBC_InCurr * AC_CURRENT_SENSE)/AC_SENSE_BASE);
			}

			/*
			 * Setting smart charger system voltage
			*/
			if ((IS_MASK_SET(u8Power_Flag1,adapter_in)) && IS_MASK_CLEAR(u8BAT1_Status,bat_in))
			{
				/* battery is 3-cell 0x3390 = 13200mV */
				u16SBC_SYS_Voltage=0x3390;
				/* battery is 4-cell 0x44C0 = 17600mV */
				//u16SBC_SYS_Voltage=0x44C0;
			}
			else
			{
				/* battery is 3-cell 0x2300 = 8960mV */
				u16SBC_SYS_Voltage=0x2300;
				/* battery is 4-cell 0x2EE0 = 12000mV */
				//u16SBC_SYS_Voltage=0x2EE0;
			}

			/*
			 * Setting smart charger AC Limit 2
			*/
#if (TYPEC_PD_CHARGER)

			if (IS_MASK_SET(u8Barrel_Status3,Adp_PortEnable))
			{
				/* AC limit2 is AClimit x 1.3 */
				u16SBC_AC_Limit2 = (UINT16)((u16SBC_InCurr *13) / 10);
			}
			else
#endif
			{
				/* AC limit2 is AClimit x 1.1 */
				u16SBC_AC_Limit2 = (UINT16)((u16SBC_InCurr *11) / 10);
			}

			/*
			 * Setting smart charger control 1
			*/
			u16SBC_Control1 = u16SBC_R_Control1;

			/*
			 * BIT[4] : AMON / BMON
			 * 0 : (AMON) adapter plug in
			 * 1 : (BMON) adapter plug out
			 */
			if (IS_MASK_SET(u8Power_Flag1,adapter_in))
			{
				/* Adapter plug in!! */
				u16SBC_Control1 &= ~((0x01)<<BIT_AMON_BMON);
			}
			else
			{
				/* Adapter plug out!! */
				u16SBC_Control1 |= ((0x01)<<BIT_AMON_BMON);
			}

			/*
			 * BIT[12] : Learn Mode
			 * 1 : Enable battery learn mode
			 */
			if (IS_MASK_SET(u8Power_Flag1, adapter_pin) &&
					(IS_MASK_SET(u8BAT1_Ctrl1,bat1_force_dischg) || IS_MASK_SET(u8PsTime_Status,PS_DisableAdapter)))
			{
				u16SBC_Control1 |= ((0x01)<<(BIT_Learn_Mode));
			}
			else
			{
				u16SBC_Control1 &= ~((0x01)<<(BIT_Learn_Mode));
			}

			/*
			 * BIT[6] : hybrid power boost (turbo mode)
			 */
			if (IS_MASK_CLEAR(u8System_Status,HybridBoostOff))
			{
				/* Enable hybrid power boost bit */
				u16SBC_Control1 &= ~((0x01)<<BIT_Turbo);
			}
			else
			{
				/* Disable hybrid power boost bit */
				u16SBC_Control1 |= ((0x01)<<BIT_Turbo);
			}

			/*
			 * Setting smart charger control 2
			*/
			u16SBC_Control2 = u16SBC_R_Control2;
			/* BIT[12] : disable two-level adapter current limit */
			u16SBC_Control2 &= ~((0x01)<<BIT_TLACLF);

			if (SystemIsS0)
			{
				/* BIT[12] : enable two-level adapter current limit */
				u16SBC_Control2 |= ((0x01)<<BIT_TLACLF);
			}
			else
			{
				/* BIT[12] : disable two-level adapter current limit */
				u16SBC_Control2 &= ~((0x01)<<BIT_TLACLF);
			}

			/*
			 * Setting smart charger control 3
			*/
			u16SBC_Control3= u16SBC_R_Control3;

			if (IS_MASK_SET(u8Power_Flag1,adapter_in))
			{
				/* BIT[3] : Adapter plug in!! */
				u16SBC_Control3&= ~((0x01)<<BIT_AMONBOM_Direction);
			}
			else
			{
				/* BIT[3] : Adapter plug out!! */
				u16SBC_Control3|= ((0x01)<<BIT_AMONBOM_Direction);
			}

			u8SMBus1_Flag6|=(F_SBC_IC_Watt+F_SBC_Sys_Volt+F_SBC_Chg_Volt+F_SBC_Chhg_Curr+F_SBC_AC_Lim2);
			u8SMBus1_Flag7|=(F_SBC_Set_Opt1+F_SBC_Set_Opt2+F_SBC_Set_Opt3);
			SetChargerState(SCSTEP_CHG_WR_REG_COMPLETE);
		}

		break;

	case SCSTEP_CHG_WR_REG_COMPLETE:
		if ((!u8SMBus1_Flag6) && (!u8SMBus1_Flag7))
		{
			SetChargerState(SCSTEP_IDLE);
		}

		break;

	case SCSTEP_IDLE:
		break;

	case SCSTEP_FAIL:
		break;

	default:
		break;
	}
}

#if (CHARGER_NVDC_SUPPORT)
void NVDC_Ctrl(void)
{
}

void Check_NVDC_Disable_Charger(void)
{
	UINT32  temp_Adapter_C;

	if (IS_MASK_SET(u8Power_Flag1,adapter_in))
	{
		if (IS_MASK_CLEAR(u8Charger_Status,NVDC_Disable_Charger))
		{
			/* check battery capacity is less than 20% and system in bybrid power mode!! */
			if ((u8bBAT1_Rsoc <= 20)&&(u16BAT1_Current & 0x8000)&&(u16BAT1_Current <= 0xFED4))
			{
				/*
				 * Battery provide Power ,
				 * Bat_current <= -300mA, Disable Charger and set 0x3F 0x17C0
				 */
				if (++u8NVDC_DisCharge_Time >=5)
				{
					//SetChargerFlowState(TerminateChrg);
					SET_MASK(u8Charger_Status,NVDC_Disable_Charger);
					u8NVDC_DisCharge_Time = 0;
					/* need disable charge current first!! */
					u16SBC_Charge_Current=0;
					bRWSMBus(Charger_SMBusCh, SMbusWW, Charger_Addr, C_ChargeCurrent, &u16SBC_Charge_Current, 0);
					EnableConfigSmartCharger();
				}
			}
			else
			{
				u8NVDC_DisCharge_Time = 0;
			}
		}
		else
		{
			temp_Adapter_C = u16AC_SYSI_HiLimit;
			temp_Adapter_C = ((temp_Adapter_C *8)/10);

			/* check if average System power < 80% average OCP trig point power!! */
			if ((u16SYSI_Average < temp_Adapter_C)&&(u8PState_Currect ==0))
			{
				if (++u8NVDC_EnCharger_Time >=5)
				{
#if (BAT_CHARGER_SUPPORT)
					SetChargerFlowState(PrepareCharge);
#endif
					CLEAR_MASK(u8Charger_Status,NVDC_Disable_Charger);
					u8NVDC_EnCharger_Time = 0;
				}
			}
			else
			{
				u8NVDC_EnCharger_Time = 0;
			}
		}
	}
	else
	{
		u8NVDC_EnCharger_Time = 0;
		u8NVDC_DisCharge_Time = 0;
	}
}
#endif

/*
 *
 */
void SetChargerByPassMode(void)
{
}

/*
 *
 */
void BarrelRemoveInBypassMode(void)
{
}

/*
 * The function of setting input current
 */

void SmartChargerInputCurrentSetting(void)
{
	UINT32  Barrel_Adapter_W;
	UINT32  Barrel_Adapter_V;
	/*
	 * u8Smart_Adapter_Id = H-Nibble + L-Nibble
	 *      H-Nibble = Suitable Adapter Type (Platform required)
	 *		L-Nibble = Actual Adapter in Type
	 * WMI_STA refer to "eAdapter_WMI"
	 */
	Barrel_Adapter_V = u16Barrel_Volt;

	switch (u8Suitable_Adapter_Id)
	{
	case (ADP_BARL_45W):
		if (u16Barrel_Watt <= (45*2))
		{
			Barrel_Adapter_W = u16Barrel_Watt;
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}
		else
		{
			Barrel_Adapter_W = (65*2);
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}

		break;

	case (ADP_BARL_65W):
		if (u16Barrel_Watt <= (65*2))
		{
			Barrel_Adapter_W = u16Barrel_Watt;
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}
		else
		{
			Barrel_Adapter_W = (90*2);
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}

		break;

	case (ADP_BARL_90W):
		if (u16Barrel_Watt <= (90*2))
		{
			Barrel_Adapter_W = u16Barrel_Watt;
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}
		else
		{
			Barrel_Adapter_W = (120*2);
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}

		break;

	case (ADP_BARL_120W):
		if (u16Barrel_Watt <= (120*2))
		{
			Barrel_Adapter_W = u16Barrel_Watt;
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}
		else
		{
			Barrel_Adapter_W = (135*2);
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}

		break;

	case (ADP_BARL_135W):
		if (u16Barrel_Watt <= (135*2))
		{
			Barrel_Adapter_W = u16Barrel_Watt;
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}
		else
		{
			Barrel_Adapter_W = (150*2);
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}

		break;

	case (ADP_BARL_150W):
		if (u16Barrel_Watt <= (150*2))
		{
			Barrel_Adapter_W = u16Barrel_Watt;
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}
		else
		{
			Barrel_Adapter_W = (180*2);
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}

		break;

	case (ADP_BARL_180W):
		if (u16Barrel_Watt <= (180*2))
		{
			Barrel_Adapter_W = u16Barrel_Watt;
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}
		else
		{
			Barrel_Adapter_W = (200*2);
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}

		break;

	case (ADP_BARL_200W):
		if (u16Barrel_Watt <= (200*2))
		{
			Barrel_Adapter_W = u16Barrel_Watt;
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}
		else
		{
			Barrel_Adapter_W = (230*2);
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}

		break;

	case (ADP_BARL_230W):
		if (u16Barrel_Watt <= (230*2))
		{
			Barrel_Adapter_W = u16Barrel_Watt;
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}
		else
		{
			Barrel_Adapter_W = (280*2);
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}

		break;

	case (ADP_BARL_280W):
		if (u16Barrel_Watt <= (280*2))
		{
			Barrel_Adapter_W = u16Barrel_Watt;
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}
		else
		{
			Barrel_Adapter_W = (330*2);
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}

		break;

	case (ADP_BARL_330W):
		if (u16Barrel_Watt <= (330*2))
		{
			Barrel_Adapter_W = u16Barrel_Watt;
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}
		else
		{
			Barrel_Adapter_W = (330*2);
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}

		break;

	default:
		if (u16Barrel_Watt <= (45*2))
		{
			Barrel_Adapter_W = u16Barrel_Watt;
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}
		else
		{
			Barrel_Adapter_W = (65*2);
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(1*2))*10000)/Barrel_Adapter_V);
		}

		break;
	}
}

/*
 * Set Barrel Adapter Over Current Protection
 */
void SetBarrelAdpOCP(void)
{
	UINT32  temp_Adapter_C;
	UINT32  u32_current_sense;
	UINT32  u32_current_gain;
	bTemp1=0;

	if ((u16Barrel_Volt != 0) && (u16Barrel_Curr != 0) && (u16Barrel_Watt > 10))
	{
		u32PDAdp_Volt = u16Barrel_Volt;
		u32PDAdp_Curr = u16Barrel_Curr;
		u32_current_sense = AC_CURRENT_SENSE;
		u32_current_gain = AC_GAIN;

		do
		{
			if (((SmartAdapterTab[bTemp1][0]) == u8Smart_Adapter_Id)
					|| ((SmartAdapterTab[bTemp1][0]) == 0xFF))
			{
				if ((SmartAdapterTab[bTemp1][1]) != ADP_WMI_Null)
				{
					/* ID for WMI */
					u8Smart_Adpater_Status = SmartAdapterTab[bTemp1][1];
				}

				/*
				 * V = u32PDAdp_Volt *50/1000
				 * I = (u32PDAdp_Curr * 3/256)*(1000/u32_current_sense)*(1/u32_current_gain)
				 * W = V* I*100   (unit is 10mW)
				 *   = ((u32PDAdp_Volt *50)/1000)*((((u32PDAdp_Curr*3)/256)/20)/0.01)
				 *   = ((u32PDAdp_Volt * u32PDAdp_Curr * 75)/256)
				 *   = (V * I * 58.6)/(Gain * Current Sense)
				 */
				/* AC mode OCP high limit (HiLim) */
				temp_Adapter_C = SmartAdapterTab[bTemp1][2];
				u16AC_SYSI_HiLimit = (UINT16)((u32PDAdp_Volt * temp_Adapter_C * 586)/(10 * u32_current_gain * u32_current_sense));
				/* AC mode OCP Low limit (LoLim) */
				temp_Adapter_C = SmartAdapterTab[bTemp1][3];
				u16AC_SYSI_LoLimit = (UINT16)((u32PDAdp_Volt * temp_Adapter_C * 586)/(10 * u32_current_gain * u32_current_sense));
				/* OCP_Peak */
				temp_Adapter_C = SmartAdapterTab[bTemp1][4];
				u16AC_Ocp_Peak = (UINT16)((u32PDAdp_Volt * temp_Adapter_C * 586)/(10 * u32_current_gain * u32_current_sense));
				/* Get AC mode Input Current (AC limit) */
				SmartChargerInputCurrentSetting();
#if 0
				/* set ISL9538 0x47 register value!! */
				INPUT_OPTION1_LO = SmartAdapterTab[bTemp1][5];
				INPUT_OPTION1_HI = SmartAdapterTab[bTemp1][6];
				/* set ISL9538 0x3B register value!! */
				INPUT_OPTION2_LO = SmartAdapterTab[bTemp1][7];
				INPUT_OPTION2_HI = SmartAdapterTab[bTemp1][8];
#endif
				break;
			}

			bTemp1++;
		}
		while (((SmartAdapterTab[bTemp1][0]) != 0xFF) && (bTemp1 < (sizeof(SmartAdapterTab)/SATColNum)));
	}
	else
	{
		u16AC_SYSI_HiLimit = 0;
		u16AC_SYSI_LoLimit = 0;
		u16AC_Ocp_Peak = 0;
		u32AC_Limit_Boost_On = 0;
		u32ACLimit_BoostOff = 0;
		u32ACLimit_S5 = 0;
	}

	if (IS_MASK_SET(u8Power_Flag1, adapter_pin) && IS_MASK_CLEAR(u8BAT1_Ctrl1,bat1_force_dischg))
	{
		/* set AC ICON to enable */
		SetACOnLine();
	}
	else
	{
		SetACOffLine();
		u8Adapter_Id=No_ADP;
		CLEAR_MASK(u8Power_Flag2,smart_adp_error);
	}

	if (u8Smart_Adpater_Status >= ADP_WMI_Light)
	{
		GPU_Dx_Data_Buf[F_ACDC_Index] = 0xD4;
		gpu_set_dx_buffer();
	}
	else
	{
		GPU_Dx_Data_Buf[F_ACDC_Index] = 0xD1;
		gpu_set_dx_buffer();
	}
}

/*
 * Set charger ic parameter for battery wakeup charging
 * The re-configure time < charger re-configure timeout
 * The timebase is 1 sec
 */
void SetWakeupChargerControl(void)
{
	u8SBC_ReWrTimer++;

	if (u8SBC_ReWrTimer>=SCStep_ReEnableCounter)
	{
		WakeUpChargeBattery();
	}
}

/*
 * The wakeup charger timeout
 * normally, battery gasage wakeup when power source enter
 */
void CheckWakeupChargeTimeout(void)
{
	if (u16Charge_Time > WakeChargeTimeout)
	{
		SetBatteryFail(Bat_WakeChargeTimeout);
	}
	else
	{
		u16Charge_Time++;
	}
}

/*
 * The function of waking up charge
 */
void WakeUpChargeBattery(void)
{
	if ((u8Board_Id > NULL_BOARDID) && (u8Board_Id < NO_SUPPORT_UPDATE))
	{
		u16SBC_Charge_Voltage=VOLT_WUCHG;
	}

	u16SBC_Charge_Current=CURR_WUCHG;
	u16SBC_Input_Current=u16SBC_InCurr;
	EnableConfigSmartCharger();
}

/*
 * read battery chargeing current
 */
void ReadChargeCurrent(void)
{
	u16BAT1_Chg_Current = u16BAT1_Chg_Curr;
}

/*
 * setup battery over voltage protection value
 */
void SetChargeOVP(void)
{
	/*
	 * Update OVP to support battery CSP function
	 */
	if (u16BAT1_DVolt > BAT_4CELL_VOLT)
	{
		/*
		 * design voltage > 14000mV for 4S battery
		 * 18V pre-cell 4.5V for 4 cells
		 */
		u16BAT1_OVP=OverVoltProtection_4S_18000;
	}
	else if (u16BAT1_DVolt > 10000)
	{
		/*
		 * design voltage 10000mV ~ 14000mV for 3S battery
		 * 13.5V pre-cell 4.5V for 3 cells
		 */
		u16BAT1_OVP=OverVoltProtection_3S_13500;
	}
	else
	{
		/*
		 * design voltage < 10000mV  for 2S battery
		 * 9V pre-cell 4.5V for 2 cells
		 */
		u16BAT1_OVP=OverVoltProtection_2S_9000;
	}
}

/*
 * check batery is valid to enter pre-charge state
 */
void CheckEnterPreCharge(void)
{
	if (IS_MASK_SET(u8BAT1_Status,bat_destroy))
	{
		SetChargerFlowState(PrepareCharge);
	}
	else if (u16BAT1_Chg_Curr == 0)
	{
		CLEAR_MASK(u8BAT1_State,bat_charging);
		Transfer2TerminateChrg();
	}
	else if ((u16BAT1_Temp < T_SMB_45)&&(u16BAT1_Temp > T_SMB_0))
	{
		u8BAT1_OVP_Time=0;
		u8BAT1_UVP_Time=0;
		u8BAT1_Full_Time=0;
		/* Enter pre-charging state */
		SetChargerFlowState(PreCharge);
		PreChargeBattery();
	}
	else
	{
		DisableCharger();
	}
}

/*
 * Check battery had fullyed charging.
 */
void CheckBatteryFull(void)
{
	if (IS_MASK_SET(u8BAT1_Ctrl3,bat_valid) && IS_MASK_SET(u8BAT1_Sta_L,sta_fully_charge))
	{
		/* increase counter */
		u8BAT1_Full_Time++;

		if (u8BAT1_Full_Time >= BattFullTime)
		{
			/* battery real fully */
			Transfer2TerminateChrg();
		}
	}
	else
	{
		u8BAT1_Full_Time=0;
	}
}

/*
 *
 */
void ReloadLearnSetting(void)
{
	u8SBC_ReWrTimer++;

	if (u8SBC_ReWrTimer>=SCStep_ReEnableCounter)
	{
		EnableConfigSmartCharger();
	}
}

/*
 * Set charger ic parameter for battery pre charging
 * The re-configure time < charger re-configure timeout
 * The timebase is 1 sec
 */
void SetPreChargeControl(void)
{
	u8SBC_ReWrTimer++;

	if (u8SBC_ReWrTimer>=SCStep_ReEnableCounter)
	{
		PreChargeBattery();
	}
}

/*
 * Check Pre-charge timeout
 */
void CheckPreChargeTimeout(void)
{
	if (u16Charge_Time > PreChargeTimeout)
	{
		SetBatteryFail(Bat_PreChargeTimeout);
	}
	else
	{
		u16Charge_Time++;
	}
}

/*
 * Check Pre-charge voltage
 */
void CheckPreChgVolt(void)
{
	/* */
	if (u16BAT1_Voltage>= u16BAT1_OVP)
	{
		u8BAT1_OVP_Time++;

		if (u8BAT1_OVP_Time >= T_PRECHG_OVP_LIMIT)
		{
			u8BAT1_OVP_Time=0;
			SetBatteryFail(Bat_PreChargeOVP);
		}
	}
	else
	{
		u8BAT1_OVP_Time=0;

		if ((u16BAT1_Voltage > u16PreCharge_Threshold)&&(u8BAT1_Chg_Curr_H > 2)&&(u16Charge_Time >= 3))
		{
			/*
			 * 1. PreChargeThreshold <  bat voltage  <OverVoltProtection_4S
			 * 2. charge current > 512
			 */
			Transfer2FastCharge();
		}
		else if ((u16BAT1_Current == 0)  && (u16Charge_Time == 30))
		{
			/*
			 * To make sure charge currnet return to 256 mA after 30 sec
			 */
			u8SBC_ReWrTimer=SCStep_ReEnableCounter-30;
		}
	}
}

/*
 * Set charger ic parameter for battery fast charging
 * The re-configure time < charger re-configure timeout
 * The timebase is 1 sec
 */
void SetFastChargeControl(void)
{
	if (u16CellOVP_Curr == 0)
	{
		if (u16BAT1_Chg_Curr!=0)
		{
			if ((u16SBC_Chg_Curr_Last != u16BAT1_Chg_Curr)
					&& IS_MASK_CLEAR(u8Sys_Ctrl2,cpu_prochot)
					&& IS_MASK_CLEAR(u8BAT1_Chg_Status,bat_recharge))
			{
				NormalChargeBattery();
			}
			else
			{
				u8SBC_ReWrTimer++;

				if (u8SBC_ReWrTimer>=SCStep_ReEnableCounter)
				{
					NormalChargeBattery();
				}
			}
		}
	}
	else
	{
		if (u16SBC_Chg_Curr_Last != u16CellOVP_Curr)
		{
			NormalChargeBattery();
		}
		else
		{
			u8SBC_ReWrTimer++;

			if (u8SBC_ReWrTimer>=SCStep_ReEnableCounter)
			{
				NormalChargeBattery();
			}
		}
	}
}

/*
 *
 */
void SetFastChargeCurrent(void)
{
	if (u16CellOVP_Curr==0)
	{
		if (u16BAT1_Chg_Curr!=0)
		{
		}
		else
		{
			Transfer2TerminateChrg();
		}
	}
	else
	{
		Transfer2TerminateChrg();
	}
}

/*
 * Check fast charging timeout
 */
void CheckTimerProtect(void)
{
	if (u16Charge_Time >= FastChargeTimeout)
	{
		Transfer2TerminateChrg();
		SetBatteryFail(Bat_FastChargeTimeout);
	}
	else
	{
		if (u16BAT1_Current >= 0x8000)
		{
			/* Battery is discharged then reset u16Charge_Time from power request */
			u16Charge_Time = 0;
		}
		else
		{
			u16Charge_Time++;
		}
	}
}

/*
 * Check battery voltage in fast charging
 */
void CheckFastChrgVoltage(void)
{
	/*
	 * Check Over voltage
	 */
	if (u16BAT1_Voltage >= u16BAT1_OVP)
	{
		/*
		 * Battery OVP
		 */
		u8BAT1_OVP_Time++;

		if (u8BAT1_OVP_Time > T_FASTCHG_OVP_LIMIT)
		{
			u8BAT1_OVP_Time=0;
			SetBatteryFail(Bat_FastChargeOVP);
		}
	}
	else
	{
		u8BAT1_OVP_Time=0;
	}

	/*
	 * Check under voltage
	 */
	if (u16BAT1_Voltage <= u16BAT1_UVP)
	{
		/*
		 * Battery UVP
		 */
		u8BAT1_UVP_Time++;

		if (u8BAT1_UVP_Time > T_FASTCHG_UVP_LIMIT)
		{
			u8BAT1_UVP_Time=0;
			SetBatteryFail(Bat_FastChargeUVP);
		}
	}
	else
	{
		u8BAT1_UVP_Time=0;
	}
}

/*
 * Turn off baatery charger
 */
void TerminateCharging(void)
{
	TurnOffChgBAT1();
}

/*
 * Terminate battery fast charger
 */
void CheckBatTemp4Fast(void)
{
#if (HP_BAT_CARE_SUPPORT)

	if ((u16BAT1_Temp < T_SMB_45) && (u16BAT1_Temp > T_SMB_0)
			&& IS_MASK_CLEAR(u8BAT1_Status,bat_destroy)
			&& (u16BAT1_Chg_Curr!=0)
			&& (IS_MASK_CLEAR(u8HP_Sys_Flag,HP_FullyCharged)))
#else
	if ((u16BAT1_Temp < T_SMB_45) && (u16BAT1_Temp > T_SMB_0)
			&& (IS_MASK_CLEAR(u8HP_Sys_Flag,HP_FullyCharged))
			&& (u16BAT1_Chg_Curr != 0))
#endif
	{
		Transfer2FastCharge();
	}
}

/*
 * detect battery fully charged
 */
void CheckBatFull_Wmi(void)
{
	if (IS_MASK_SET(u8BAT1_Sta_L,sta_fully_charge))
	{
		if (IS_MASK_SET(u8BAT1_State,bat_charging))
		{
			CLEAR_MASK(u8BAT1_Chg_Status,bat_incharge);
			/* not show charging flag in OS */
			CLEAR_MASK(u8BAT1_State,bat_charging);
			DisableCharger();
		}
	}
}

/*
 * WMI battery charging commnad
 */
void DoWmiCharge(void)
{
	CLEAR_MASK(u8BAT1_State,bat_discharging);

	if ((u8WMI_Charge_Mode & 0x80)==0x00)
	{
		if (IS_MASK_CLEAR(u8Power_Flag1, adapter_pin))
		{
			u8WMI_Charge_Mode=Cmd_Fail+WMI_Charge;
			CLEAR_MASK(u8BAT1_Chg_Status,bat_incharge);
			CLEAR_MASK(u8BAT1_State,bat_charging);
		}
		else if (IS_MASK_SET(u8BAT1_Status,bat_in) && IS_MASK_SET(u8BAT1_Ctrl3,bat_valid))
		{
			if (IS_MASK_SET(u8BAT1_Sta_L,sta_fully_charge))
			{
				/* check battery full */
				u8WMI_Charge_Mode=Cmd_Fail+WMI_Charge;
				CLEAR_MASK(u8BAT1_Chg_Status,bat_incharge);
				CLEAR_MASK(u8BAT1_State,bat_charging);
				DisableCharger();
			}
			else
			{
				u8WMI_Charge_Mode=Cmd_Ok+WMI_Charge;
				SET_MASK(u8BAT1_Chg_Status,bat_incharge);
				SET_MASK(u8BAT1_State,bat_charging);
				NormalChargeBattery();
			}
		}
		else
		{
			u8WMI_Charge_Mode=Cmd_SMBFail+WMI_Charge;
			CLEAR_MASK(u8BAT1_Chg_Status,bat_incharge);
			CLEAR_MASK(u8BAT1_State,bat_charging);
			WakeUpChargeBattery();
		}
	}
	else
	{
		CheckBatFull_Wmi();
		CheckFastChrgVoltage();
	}
}

/*
 * WMI battery discharging command
 */
void DoWmiDisCharge(void)
{
	if (IS_MASK_SET(u8BAT1_Status,bat_in) && IS_MASK_SET(u8BAT1_Ctrl3,bat_valid))
	{
		u8WMI_Charge_Mode=Cmd_Ok+WMI_DisCharge;
	}
	else
	{
		u8WMI_Charge_Mode=Cmd_SMBFail+WMI_DisCharge;
	}

	DisableCharger();
	CLEAR_MASK(u8BAT1_Chg_Status,bat_incharge);
	CLEAR_MASK(u8BAT1_State,bat_charging);
	SET_MASK(u8BAT1_State,bat_discharging);
}

/*
 * battery smart current charging
 */
void DoWmiTrickleCharge(void)
{
	if ((u8WMI_Charge_Mode & 0x80)==0x00)
	{
		if (IS_MASK_CLEAR(u8Power_Flag1, adapter_pin))
		{
			u8WMI_Charge_Mode=Cmd_Fail+WMI_TrickleCharge;
			CLEAR_MASK(u8BAT1_Chg_Status,bat_incharge);
			CLEAR_MASK(u8BAT1_State,bat_charging);
		}
		else if (IS_MASK_SET(u8BAT1_Sta_L,sta_fully_charge))
		{
			/* check battery full */
			u8WMI_Charge_Mode=Cmd_Fail+WMI_TrickleCharge;
			CLEAR_MASK(u8BAT1_Chg_Status,bat_incharge);
			CLEAR_MASK(u8BAT1_State,bat_charging);
			DisableCharger();
		}
		else if (IS_MASK_SET(u8BAT1_Status,bat_in) && IS_MASK_SET(u8BAT1_Ctrl3,bat_valid))
		{
			u8WMI_Charge_Mode=Cmd_Ok+WMI_TrickleCharge;
			SET_MASK(u8BAT1_Chg_Status,bat_incharge);
			SET_MASK(u8BAT1_State,bat_charging);
			WakeUpChargeBattery();
		}
		else
		{
			u8WMI_Charge_Mode=Cmd_SMBFail+WMI_TrickleCharge;
			CLEAR_MASK(u8BAT1_Chg_Status,bat_incharge);
			CLEAR_MASK(u8BAT1_State,bat_charging);
		}
	}
	else
	{
		CheckBatFull_Wmi();
		CheckFastChrgVoltage();
	}
}

/*
 * WMI Stop battery charging function
 */
void DoWmiChargeIdle(void)
{
	if (IS_MASK_SET(u8BAT1_Chg_Status,bat_incharge))
	{
		DisableCharger();
	}

	TurnOffChgBAT1();

	if (IS_MASK_SET(u8BAT1_Status,bat_in) && IS_MASK_SET(u8BAT1_Ctrl3,bat_valid))
	{
		u8WMI_Charge_Mode=Cmd_Ok+WMI_ChargeIdle;
	}
	else
	{
		u8WMI_Charge_Mode=Cmd_SMBFail+WMI_ChargeIdle;
	}
}

/*
 * WMI battery charging / discharging function
 */
void WmiChargeMode(void)
{
	UINT8 bTemp3;
	bTemp3=u8WMI_Charge_Mode & 0x0F;

	switch (u8WMI_Charge_Mode & 0x0F)
	{
	case WMI_Normal:
	case WMI_ChargeReset:
		u8WMI_Charge_Mode=0x00;
		SetChargerFlowState(NoBatteryToCharging);
		TurnOffChgBAT1();
		break;

	case WMI_Charge:
		DoWmiCharge();

		if (IS_MASK_SET(u8BAT1_Chg_Status,bat_incharge))
		{
			SetFastChargeControl();
		}

		break;

	case WMI_DisCharge:
		DoWmiDisCharge();
		break;

	case WMI_TrickleCharge:
		DoWmiTrickleCharge();

		if (IS_MASK_SET(u8BAT1_Chg_Status,bat_incharge))
		{
			SetWakeupChargerControl();
		}

		break;

	case WMI_ChargeIdle:
		DoWmiChargeIdle();
		break;
	}

	if ((bTemp3==WMI_DisCharge)
			&& (IS_MASK_SET(u8BAT1_Status,bat_in)
				&& IS_MASK_SET(u8BAT1_Ctrl3,bat_valid)))
	{
		SET_MASK(u8BAT1_Ctrl1,bat1_force_dischg);
		Adp150_OUT();
	}
	else
	{
		CLEAR_MASK(u8BAT1_Ctrl1,bat1_force_dischg);
		Adp150_IN();
	}

	/* set EC had done the command */
	u8WMI_Charge_Mode|= 0x80;
}

/*
 * Step charger state
 */
void SetChargerFlowState(UINT8 charge_step)
{
	u8Charge_Proc_Step = charge_step;

	if (u8Charge_Proc_Step == PrepareCharge)
	{
		SET_MASK(u8BAT1_Chg_Status,bat_incharge);
		CLEAR_MASK(u8BAT1_State,bat_discharging);
	}

	u16Charge_Time = 0;
}


/*
 * ChargerManager(),  time base 1 sec
 * - Forcedischarge = 1, discharging battery with AC.
 * - process battery charging and battery information update
 */
void ChargerManager(void)
{
	WMI_Bat_2009();

	/*
	 * Check u8Charge_Proc_Step status!!
	 */

	if ((u8WMI_Charge_Mode&0x40)==0x40)
	{
		/*
		 * WMI Charge Mode command
		 */
		if (u8Charge_Proc_Step != WmiChargeFlow)
		{
			SetChargerFlowState(WmiChargeFlow);
			ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
#if (HP_BAT_SAFETY_SUPPORT)

			if (IS_MASK_SET(u8BAT1_Safty_Status,SafyChgLock))
			{
				if ((u8WMI_Charge_Mode&0xC0)==0x40)
				{
					u8WMI_Charge_Mode|= 0x90;     			// cmd fail
				}

				SetChargerFlowState(SafyLockCharge);
			}

#endif
		}
	}
	else if (IS_MASK_SET(u8BAT1_Ctrl1,mpm_stop_chg)
			 || IS_MASK_SET(u8BAT1_Chg_Status,bat_block_charge)
			 || IS_MASK_SET(u8BAT1_Status,bat_hotkey_shipmode)
			 || IS_MASK_SET(u8BAT1_Ctrl3,bat_shipmode))
	{
		/*
		 * Stop factorty charging function
		 */
		if (u8Charge_Proc_Step != MfgStopCharge)
		{
			SetChargerFlowState(MfgStopCharge);
			ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
		}
	}
	else if ((u8Mfg_RSOC & 0x80) == 0x80)
	{
		/*
		 * Battery Learning command
		 */
#if (HP_BAT_SAFETY_SUPPORT)
		if (IS_MASK_SET(u8BAT1_Safty_Status,SafyChgLock))
		{
			u8Mfg_Charge_Flow = 0;
			SetChargerFlowState(SafyLockCharge);
		}
		else
#endif
		{
			if ((u8Mfg_RSOC & 0x7F) <= 0x5A && ((u8Mfg_RSOC & 0x7F) >= 0x14))
			{
				/*
				 * battery capacity in range of learning mode
				 */
				if (u8Charge_Proc_Step != MfgAutoCharge)
				{
					SetChargerFlowState(MfgAutoCharge);
					CLEAR_MASK(u8BAT1_State,bat_discharging);
					ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
				}
			}
			else
			{
				/*
				 * Reset MfgAutoCharge mode if have wrong command
				 */
				u8Mfg_RSOC = 60;
				u8Mfg_Charge_Flow = 0;
				CLEAR_MASK(u8BAT1_Ctrl1,bat1_force_dischg);
				Adp150_IN();
				SetChargerFlowState(PrepareCharge);
			}
		}
	}
	else if ((IS_MASK_SET(u8Power_Flag1, adapter_pin))
			 && (!CheckSystemAdpTooSmall())
			 && IS_MASK_SET(u8BAT1_Status,bat_in)
			 && IS_MASK_CLEAR(u8BAT1_Ctrl1,bat1_force_dischg))
	{
		/*
		 * without WMI/Factory requirment
		 * EC standard charge process !!
		 */
		if (IS_MASK_SET(u8PsTime_Status,PS_DisableAdapter))
		{
			/*
			 * Peak Shift disable adapter
			 * Power source from battery discharge
			 */
			if (u8Charge_Proc_Step != PeakShiftDischarge)
			{
				SetChargerFlowState(PeakShiftDischarge);
				ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
			}
		}
		else if (IS_MASK_SET(u8PsTime_Status,PS_DisableCharging))
		{
			/*
			 * Peak Shift diable charging
			 * Power source from adapter
			 */
			if (u8Charge_Proc_Step!=PeakShiftStopCharge)
			{
				SetChargerFlowState(PeakShiftStopCharge);
				ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
			}
		}

#if (HP_BAT_CARE_SUPPORT)
		else if (IS_MASK_CLEAR(u8BAT1_Chg_Status,bat_incharge)
				 && IS_MASK_CLEAR(u8BAT1_Sta_L,sta_fully_charge)
				 && (u16BAT1_Chg_Curr!=0)
				 && IS_MASK_CLEAR(u8HP_Sys_Flag,HP_FullyCharged))
			/* Add for swelling issue */
#else
		else if (IS_MASK_CLEAR(u8BAT1_Chg_Status,bat_incharge)
				 && IS_MASK_CLEAR(!u8BAT1_Sta_L,sta_fully_charge)
				 && (u16BAT1_Chg_Curr != 0))
#endif
		{
			SetChargerFlowState(PrepareCharge);
		}

#if 0
		else if (u8Charge_Proc_Step == MfgStopCharge && IS_MASK_CLEAR(u8BAT1_Chg_Status,bat_block_charge))
		{
			SetChargerFlowState(PrepareCharge);
		}
		else
		{
			if ((u8Charge_Proc_Step == NoBatteryToCharging)
					||(u8Charge_Proc_Step == PeakShiftDischarge)
					||(u8Charge_Proc_Step == PeakShiftStopCharge))
			{
				SetChargerFlowState(PrepareCharge);
			}
		}

#endif
	}
	else
	{
		/*
		 * if AC adapter or Force discharge
		 */
		SetChargerFlowState(NoBatteryToCharging);
		CLEAR_MASK(u8BAT1_Chg_Status,bat_incharge);
	}

#if (HP_BAT_SAFETY_SUPPORT)

	if (IS_MASK_SET(u8BAT1_Safty_Status,SafyChgLock))
	{
		SetChargerFlowState(SafyLockCharge);
	}

#endif /* HP_BAT_SAFETY_SUPPORT */
#if UART_SMBUS_SUPPORT
	UartMsg_ChgStepFlow();
#endif /* UART_SMBUS_SUPPORT */

	/*
	 * Charger Flow control
	 */
	switch (u8Charge_Proc_Step)
	{
	case NoBatteryToCharging:
		/* handle battery discharging */
		ProcessBatDischarging();
		break;
#if (HP_BAT_SAFETY_SUPPORT)

	case SafyLockCharge:
		if (SystemIsS0)
		{
			if (IS_MASK_SET(u8BAT1_Safty_Status,SaftChgLockatFirst))
			{
				SF_force_discA=1;
				/* handle battery discharging */
				ProcessBatDischarging();
				ReloadLearnSetting();
			}
			else
			{
				SF_force_discA=0;
				TurnOffChgBAT1();
			}
		}
		else
		{
			/* S3/S4/S5 */
			if (u8bBAT1_Rsoc > 10)
			{
				SF_force_discA=1;
				ReloadLearnSetting();
			}
			else
			{
				SF_force_discA=0;
				TurnOffChgBAT1();
			}
		}

		break;
#endif

	case MfgStopCharge:

		/* Charger Stop By Mfg Utility */
		if (IS_MASK_CLEAR(u8BAT1_Chg_Status,bat_block_charge))
		{
			SetChargerFlowState(PrepareCharge);
		}
		else
		{
			TurnOffChgBAT1();
		}

		break;

	case MfgAutoCharge:
		ProcessMfgAutocharge();
		break;

	case PrepareCharge:

		/* prepare to charging when AC is in */
		if (IS_MASK_CLEAR(u8BAT1_Status,bat_destroy))
		{
			/* start charging from wakeup charging */
			SetChargerFlowState(WakeUpCharge);
			WakeUpChargeBattery();
		}

		break;

	case WakeUpCharge:
		/* wakeup charging : wake battery gasage*/
		SetWakeupChargerControl();
		CheckWakeupChargeTimeout();
		CheckSMBusStatus();
		break;

	case WaitingCharge:
		/* Waiting for system charging */
		//CheckCellOVP();
		ReadChargeCurrent();
		SetChargeOVP();
		CheckEnterPreCharge();
		CheckBatteryFull();
#if (HP_BAT_CARE_SUPPORT)
		/* swelling issue */
		CheckBatteryRSOC();
#endif
		break;

	case PreCharge:
		/* precharging : charge to 3V/Cell */
		SetPreChargeControl();
		SetChargeOVP();
		CheckPreChargeTimeout();
		CheckPreChgVolt();
		CheckBatteryFull();
#if (HP_BAT_CARE_SUPPORT)
		/* swelling issue */
		CheckBatteryRSOC();
#endif
		break;

	case NormalCharge:
		/* normal charging, slow and fast charging */
		//CheckCellOVP();
		SetFastChargeControl();
		SetChargeOVP();
		SetFastChargeCurrent();
		CheckTimerProtect();
		CheckFastChrgVoltage();
		CheckBatteryFull();
#if (HP_BAT_CARE_SUPPORT)
		/* swelling issue */
		CheckBatteryRSOC();
#endif
		break;

	case TerminateChrg:
		/* stop charging : battery fully or error */
		TerminateCharging();
		CheckBatTemp4Fast();
#if (HP_BAT_CARE_SUPPORT)
		/* swelling issue */
		CheckBatteryRSOC();
#endif
		break;

	case WmiChargeFlow:
		WmiChargeMode();
		break;

	case PeakShiftStopCharge:
		TurnOffChgBAT1();
		break;

	case PeakShiftDischarge:
		ProcessBatDischarging();
		break;

	default:
		break;
	}
}


