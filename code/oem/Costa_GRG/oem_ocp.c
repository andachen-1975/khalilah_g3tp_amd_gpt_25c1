/*
 *    OEMP_OCP.C - OEM OCP protect control for Traditional/Clamshell NB
 *    Revision : 0.1
 *
 */

/* Include all header file */
#include "..\include.h"
#include "oem_include.h"
#include "PD_SmartAdapterTab.h"

/*
 * Local Parameter Process Definition
 */
#define DEBUG_EC_OCP		FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_OCP)
	#define ECOCP_RamDebug(x)	RamDebug(x)
#else
	#define ECOCP_RamDebug(x)   {}
#endif

/*
 * Clear debug flag after system enter sleep
 */
void ExitOcpDebugMode(void)
{
	u8SYSW_Debug = 0;
	u16SYSI_Debug = 0;
}

/*
 * Save new data into buffer and get a average
 */
void AverageSystemPower(UINT16 sys_w, UINT8 sys_i)
{
	UINT8 i;
	UINT16 u16_sys_i = 0;
	UINT32 u32_sys_i = 0;
	u16SYSW_Avg_Buf[u8SYSW_Index & 0x0F] = sys_w;
	u8SYSI_Avg_Buf[u8SYSW_Index & 0x0F] = sys_i;

	if (u8SYSW_Index < 0x10)
	{
		u32_sys_i = sys_w;
		u16_sys_i = sys_i;
	}
	else
	{
		if (IS_MASK_CLEAR(u8SYSTEM_FLAG1, sys_i_ok))
		{
			SET_MASK(u8SYSTEM_FLAG1, sys_i_ok);
		}

		for (i = 0; i < 0x10; i++)
		{
			u32_sys_i = u32_sys_i + u16SYSW_Avg_Buf[i];
			u16_sys_i = u16_sys_i + u8SYSI_Avg_Buf[i];
		}

		/* SystemI = (SystemI/16) */
		u32_sys_i = u32_sys_i >> 4;
		u16_sys_i = u16_sys_i >> 4;
	}

	u16SYSW_Average = (UINT16)u32_sys_i;

	if (u16SYSI_Debug > 0)
	{
		/* for debug purpose */
		u16SYSI_Average = u16SYSI_Debug;
	}
	else
	{
		u16SYSI_Average = u16_sys_i;
	}

	u8SYSW_Index = (u8SYSW_Index >= 0x1F) ? (0x10) : (u8SYSW_Index + 1);
}

/*
 * Set battery Over Current Protect limit value
 */
void SetBatOCPLimit(void)
{
	/* Limit Value by project in board.c */
	HookSetBatOCPLimit();
}

UINT8 CheckShipPDWatt(UINT16 watt)
{
	if ((watt == (140*2))
			|| (watt == (100*2))
			|| (watt == (90*2))
			|| (watt == (65*2))
			|| (watt == (45*2))
	   )
	{
		return 1;
	}

	return 0;
}

#if (TYPEC_PD_CHARGER)
/*
 * Set over power protect limit value in AC mode
 */
void SetPDAdpOcpMode(void)
{
	UINT32  u32_ac_watt;
	bTemp1=0;

	do
	{
		if ((PD_SmartAdapterTab[bTemp1][0]) == u8SMART_ADAPTER_ID)
		{
			if ((PD_SmartAdapterTab[bTemp1][1]) != ADP_WMI_Null)
			{
				/* ID for WMI */
				u8SMART_ADAPTER_STATUS = PD_SmartAdapterTab[bTemp1][1];
			}

			if ((u16PD_SysVoltage != 0) && (u16PD_SysCurrent != 0) && (u16PD_SysWatt > 10))
			{
				u32PDAdp_Volt = u16PD_SysVoltage;
				u32PDAdp_Curr = u16PD_SysCurrent;
				u32_ac_watt = u16PD_SysWatt;

				switch (u8SMART_ADAPTER_ID & 0xF0)
				{
				case (System_45W << 4):
					if (u16PD_SysWatt >= (45*2))
					{
						u32_ac_watt = (45*2);
						u32AC_Limit_Boost_On = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO)/u32PDAdp_Volt);
						u32ACLimit_BoostOff = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO)/u32PDAdp_Volt);
						u32ACLimit_S5 = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO_S5)/u32PDAdp_Volt);
					}
					else
					{
						u32_ac_watt = u16PD_SysWatt;

						if (CheckShipPDWatt(u16PD_SysWatt))
						{
							u32AC_Limit_Boost_On = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO)/u32PDAdp_Volt);
							u32ACLimit_BoostOff = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO)/u32PDAdp_Volt);
							u32ACLimit_S5 = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO_S5)/u32PDAdp_Volt);
						}
						else
						{
							u32AC_Limit_Boost_On = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO_NON_SHIP)/u32PDAdp_Volt);
							u32ACLimit_BoostOff = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO_NON_SHIP)/u32PDAdp_Volt);
							u32ACLimit_S5 = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO_S5)/u32PDAdp_Volt);
						}
					}

					break;

				case (System_65W << 4):
					if (u16PD_SysWatt >= (65*2))
					{
						u32_ac_watt = (65*2);
						u32AC_Limit_Boost_On = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO)/u32PDAdp_Volt);
						u32ACLimit_BoostOff = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO)/u32PDAdp_Volt);
						u32ACLimit_S5 = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO_S5)/u32PDAdp_Volt);
					}
					else
					{
						u32_ac_watt = u16PD_SysWatt;

						if (CheckShipPDWatt(u16PD_SysWatt))
						{
							u32AC_Limit_Boost_On = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO)/u32PDAdp_Volt);
							u32ACLimit_BoostOff = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO)/u32PDAdp_Volt);
							u32ACLimit_S5 = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO_S5)/u32PDAdp_Volt);
						}
						else
						{
							u32AC_Limit_Boost_On = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO_NON_SHIP)/u32PDAdp_Volt);
							u32ACLimit_BoostOff = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO_NON_SHIP)/u32PDAdp_Volt);
							u32ACLimit_S5 = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO_S5)/u32PDAdp_Volt);
						}
					}

					break;

				case (System_90W << 4):
					if (u16PD_SysWatt >= (90*2))
					{
						u32_ac_watt = (90*2);
						u32AC_Limit_Boost_On = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO)/u32PDAdp_Volt);
						u32ACLimit_BoostOff = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO)/u32PDAdp_Volt);
						u32ACLimit_S5 = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO_S5)/u32PDAdp_Volt);
					}
					else
					{
						u32_ac_watt = u16PD_SysWatt;

						if (CheckShipPDWatt(u16PD_SysWatt))
						{
							u32AC_Limit_Boost_On = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO)/u32PDAdp_Volt);
							u32ACLimit_BoostOff = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO)/u32PDAdp_Volt);
							u32ACLimit_S5 = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO_S5)/u32PDAdp_Volt);
						}
						else
						{
							u32AC_Limit_Boost_On = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO_NON_SHIP)/u32PDAdp_Volt);
							u32ACLimit_BoostOff = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO_NON_SHIP)/u32PDAdp_Volt);
							u32ACLimit_S5 = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO_S5)/u32PDAdp_Volt);
						}
					}

					break;

				case (System_100W << 4):
					if (u16PD_SysWatt >= (100*2))
					{
						u32_ac_watt = (100*2);
						u32AC_Limit_Boost_On = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO)/u32PDAdp_Volt);
						u32ACLimit_BoostOff = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO)/u32PDAdp_Volt);
						u32ACLimit_S5 = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO_S5)/u32PDAdp_Volt);
					}
					else
					{
						u32_ac_watt = u16PD_SysWatt;

						if (CheckShipPDWatt(u16PD_SysWatt))
						{
							u32AC_Limit_Boost_On = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO)/u32PDAdp_Volt);
							u32ACLimit_BoostOff = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO)/u32PDAdp_Volt);
							u32ACLimit_S5 = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO_S5)/u32PDAdp_Volt);
						}
						else
						{
							u32AC_Limit_Boost_On = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO_NON_SHIP)/u32PDAdp_Volt);
							u32ACLimit_BoostOff = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO_NON_SHIP)/u32PDAdp_Volt);
							u32ACLimit_S5 = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO_S5)/u32PDAdp_Volt);
						}
					}

					break;

				case (System_150W << 4):
					if (u16PD_SysWatt >= (100*2))
					{
						u32_ac_watt = (100*2);
						u32AC_Limit_Boost_On = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO)/u32PDAdp_Volt);
						u32ACLimit_BoostOff = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO)/u32PDAdp_Volt);
						u32ACLimit_S5 = (((u32_ac_watt)*10000)/u32PDAdp_Volt);
					}
					else
					{
						u32AC_Limit_Boost_On = (u16PD_SysCurrent*9);
						u32ACLimit_BoostOff = (u16PD_SysCurrent*9);
						u32ACLimit_S5 = (u16PD_SysCurrent*10);
					}

					break;

				case (System_230W << 4):
					if (u16PD_SysWatt >= (100*2))
					{
						u32_ac_watt = (100*2);
						u32AC_Limit_Boost_On = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO)/u32PDAdp_Volt);
						u32ACLimit_BoostOff = (((u32_ac_watt)*BOOST_INPUT_CURRENT_RATIO)/u32PDAdp_Volt);
						u32ACLimit_S5 = (((u32_ac_watt)*10000)/u32PDAdp_Volt);
					}
					else
					{
						u32AC_Limit_Boost_On = (u16PD_SysCurrent*9);
						u32ACLimit_BoostOff = (u16PD_SysCurrent*9);
						u32ACLimit_S5 = (u16PD_SysCurrent*10);
					}

					break;
				}

				/* PD AC mode OCP high limit : SysAdapter x 1, unit is 10mW */
				u16AC_SYSI_HiLimit=((u32_ac_watt)*50);
				/* AC mode OCP Low limit is -6W, unit is 10mW */
				u16AC_SYSI_LoLimit=((u32_ac_watt - (6*2))*50);
#if ((PROJECT_PLATFORM == G3T_G3TB_G3U_ARL) || (PROJECT_PLATFORM == G3TA_RPL_HR) || (PROJECT_PLATFORM == G3TC_RPL_HXR))
				/* AC mode peak OCP is Sys adapter x1.1, unit is 10mW */
				u16AC_Ocp_Peak=(((u32_ac_watt * 110) / 100)*50);
#elif ((PROJECT_PLATFORM == OMEN_G3TP) || (PROJECT_PLATFORM == OMEN_G3V))
				/* AC mode peak OCP is Sys adapter x1.11, unit is 10mW */
				u16AC_Ocp_Peak=(((u32_ac_watt * 111) / 100)*50);
#else
				/* AC mode peak OCP is Sys adapter x1.05, unit is 10mW */
				u16AC_Ocp_Peak=(((u32_ac_watt * 105) / 100)*50);
#endif
				u16SBC_InCurr = u32AC_Limit_Boost_On;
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

			break;
		}

		bTemp1++;

		if ((PD_SmartAdapterTab[bTemp1][0]) == 0xFF)
		{
			u8SMART_ADAPTER_STATUS = ADP_WMI_Unknow;
			u16AC_SYSI_HiLimit = ((5*2)*50);
			u16AC_SYSI_LoLimit = (((5-2)*2)*50);
			u16AC_Ocp_Peak = (((5+5)*2)*50);
			/* smart boost on charger input current is real ((PD current x10) x 0.9) */
			u32AC_Limit_Boost_On = ((((5)*2)* 9000)/u32PDAdp_Volt);
			u32ACLimit_BoostOff = ((((5)*2)*10000)/u32PDAdp_Volt);
			u32ACLimit_S5 = ((((5)*2)*10000)/u32PDAdp_Volt);
			/* smart charger input current is PD current x 0.9 */
			u16SBC_InCurr = u32AC_Limit_Boost_On;
			break;
		}
	}
	while (((PD_SmartAdapterTab[bTemp1][0]) != 0xFF) && (bTemp1 <= 100));
}
#endif	/* (TYPEC_PD_CHARGER) */

/*
 * monitor system power and do over power protection in AC mode
 * monitor system current and do over current protection in battery mode
 */
void SystemPowerManager(void)
{
	UINT16 u16_sys_watt;
	UINT32 u32_current_sense;
	UINT32 u32_current_gain;

	if (IS_MASK_CLEAR(u8POWER_FLAG1,power_on))	{ return; }

	if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
	{
#if (TYPEC_PD_CHARGER)

		if (u16Barrel_Watt >= u16PD_SysWatt)
		{
			u32PDAdp_Volt = u16Barrel_Volt;
		}
		else
		{
			u32PDAdp_Volt = u16PD_SysVoltage; 	/* unit is 50mV */
		}

#else
		u32PDAdp_Volt = u16Barrel_Volt;
#endif

		if (u8SYSW_Debug > 0)
		{
			u32PDAdp_Curr = u8SYSW_Debug;
		}
		else
		{
			u32PDAdp_Curr = (UINT8)(Read_SYS_I()/4);
		}

		u32_current_sense = AC_CURRENT_SENSE;
		u32_current_gain = AC_GAIN;
		/*
		  * u16_sys_watt
		  *	= ((u32PDAdp_Volt *50)/1000)*((((u32PDAdp_Curr*3)/256)/20)/0.01)
		  * = ((u32PDAdp_Volt * u32PDAdp_Curr * 75)/256)
		  *
		  * V = u32PDAdp_Volt *50/1000
		  * I = (u32PDAdp_Curr * 3/256)*(1000/u32_current_sense)*(1/u32_current_gain)
		  * W = V * I*100   unit is 10mW
		  * W = (V * I * 58.6)/(Gain * Current Sense)
		  */
		u16_sys_watt = (UINT16)((u32PDAdp_Volt * u32PDAdp_Curr * 586)/(10 * u32_current_gain * u32_current_sense));
		AverageSystemPower(u16_sys_watt,(UINT8)u32PDAdp_Curr);

		if (u16_sys_watt > u16AC_Ocp_Peak)
		{
			u8OCP_Peak_Time++;

			if (u8OCP_Peak_Time >= T_SYS_AC_OCP_PEAK)
			{
				/* check if peak AC is 16*5ms=80ms */
				u8Throttle_Cause = throttle_ac_ocp_peak_on;
				u16OCP_Peak_Value = u16SYSW_Average;
#if (PLATFORM_ID == AMD_PLATFORM)
				SET_MASK(u8GPU_Prochot_Cause,GPU_OCP_Peak);
				SET_MASK(u8SYS_MISC2,gpu_ocp_protect);
				u8OCP_DPLX = u8DPLX_MAX;
				ApuOcpLevelMethod(DPLX_SET_LOWEST);
#else
				EnableACAPUProcHot();
#endif
				EnableSysProtect();
#ifdef UART_DEBUG
				TxMsg_PS_Change(u8Throttle_Cause);
#endif
			}
		}
		else
		{
			/* reset peak power debounce counter */
			u8OCP_Peak_Time = 0;
			HandleAdapterModePower();
		}
	}
	else if (IS_MASK_SET(u8BAT1_MISC3,bat1_valid))
	{
		u32PDAdp_Volt = u16BAT1_Volt;	/* unit is 1mV */

		if (u8SYSW_Debug > 0)
		{
			u32PDAdp_Curr = u8SYSW_Debug;
		}
		else
		{
			u32PDAdp_Curr = (UINT8)(Read_BAT_I()/4);
		}

		u32_current_sense = DC_CURRENT_SENSE;
		u32_current_gain = DC_GAIN;
		/*
		 * V = u16BAT1_Volt / 1000
		 * I = (u32PDAdp_Curr * 3 / 256) * (1000/u32_current_sense) * (1/u32_current_gain)
		 * W = V *I * 100
		 *   = ((u32PDAdp_Volt )/1000)*((((u32PDAdp_Curr*3)/256)/20)/0.01)
		 */
		u16_sys_watt = ((u32PDAdp_Volt * u32PDAdp_Curr * 300)/(256 * u32_current_sense * u32_current_gain));
		AverageSystemPower(u16_sys_watt,(UINT8)u32PDAdp_Curr);
#ifdef NV_TSP_SUPPORT
		HandleBatteryModePower();
#else

		if ((u32PDAdp_Curr > u8BAT1_OCP_PEAK))
		{
			u8OCP_Peak_Time++;

			if (u8OCP_Peak_Time >= T_SYS_DC_OCP_PEAK)
			{
				/* check if peak AC is 16*5ms=80ms */
				u8Throttle_Cause = throttle_bat_ocp_peak_on;
				u16OCP_Peak_Value = u16_sys_watt;
#if (PLATFORM_ID == AMD_PLATFORM)
				SET_MASK(u8GPU_Prochot_Cause,GPU_OCP_Peak);
				SET_MASK(u8SYS_MISC2,gpu_ocp_protect);
				u8OCP_DPLX = u8DPLX_MAX;
				ApuOcpLevelMethod(DPLX_SET_LOWEST);
#else
				EnableDCAPUProcHot();
#endif
				EnableSysProtect();
#ifdef UART_DEBUG
				TxMsg_PS_Change(u8Throttle_Cause);
#endif
			}
		}
		else
		{
			u8OCP_Peak_Time = 0;
			HandleBatteryModePower();
		}

#endif
	}
}

/*
 * handle system throttling by OPP/UPP in adapter mode
 */
void HandleAdapterModePower(void)
{
	if (u16SYSW_Average > u16AC_SYSI_HiLimit)
	{
		u8Throttle_On_Time++;

		if (u8Throttle_On_Time >= T_SYS_AC_OCP)
		{
			/* set debounce 64*5ms = 320ms */
			u8Throttle_Cause = throttle_ac_ocp_on;
#if (PLATFORM_ID == AMD_PLATFORM)
			EnableAPUPowerStateUp();
#else
			EnableACAPUProcHot();
#endif
			EnableSysProtect();
#ifdef UART_DEBUG
			TxMsg_PS_Change(u8Throttle_Cause);
#endif
		}
	}
	else
	{
		u8Throttle_On_Time=0;

		if ((u16SYSW_Average < u16AC_SYSI_LoLimit) && IS_MASK_SET(u8SYSTEM_FLAG1,sys_i_ok))
		{
			u16Throttle_Off_Time++;

			if (u16Throttle_Off_Time >= T_SYS_AC_OCP_REL)
			{
				/* set debounce 200*5ms = 1s */
				u8Throttle_Cause = throttle_ac_ocp_off;
#if (PLATFORM_ID == AMD_PLATFORM)
				CLEAR_MASK(u8GPU_Prochot_Cause,GPU_OCP_Peak);
				CLEAR_MASK(u8SYS_MISC2,gpu_ocp_protect);
				EnableAPUPowerStateDown();
#else
				DisableACAPUProcHot();
#endif
				DisableSysProtect();
#ifdef UART_DEBUG
				TxMsg_PS_Change(u8Throttle_Cause);
#endif
			}
		}
		else
		{
			u16Throttle_Off_Time = 0;
		}
	}
}

/*
 * handle system throttling by OCP/UCP in battery mode
 */
void HandleBatteryModePower(void)
{
	UINT16  u16_sys_current;
	UINT32  u16_sys_voltage;
	UINT32  u16_sys_watt;
	UINT32  u32_current_sense;
	UINT32  u32_current_gain;
	u16_sys_watt = u16SYSW_Average;
	u16_sys_voltage = u16BAT1_Volt;           	/* unit is 1mV */
	u32_current_sense = DC_CURRENT_SENSE;
	u32_current_gain = DC_GAIN;
	u16_sys_current = ((256 * u32_current_sense * u32_current_gain * u16_sys_watt)/(u16_sys_voltage * 300));

	if ((u16_sys_current > u16BAT1_OCP_HiLimit))
	{
		u8Throttle_On_Time++;

		if (u8Throttle_On_Time >= T_SYS_DC_OCP)
		{
			/* set debounce 64*5ms=320ms */
			u8Throttle_Cause = throttle_bat_ocp_on;
#if (PLATFORM_ID == AMD_PLATFORM)
			EnableAPUPowerStateUp();
#else
			EnableDCAPUProcHot();
#endif
			EnableSysProtect();
#ifdef UART_DEBUG
			TxMsg_PS_Change(u8Throttle_Cause);
#endif
		}
	}
	else
	{
		u8Throttle_On_Time=0;
#if 1

		if ((u16_sys_current < u16BAT1_OCP_LoLimit) && IS_MASK_SET(u8SYSTEM_FLAG1,sys_i_ok))
		{
			if (IS_MASK_CLEAR(u8BAT1_MISC3,bat1_otp))
			{
				u16Throttle_Off_Time++;

				if (u16Throttle_Off_Time >= T_SYS_DC_OCP_REL)
				{
					/* set debounce 200*5ms= 1s */
					u8Throttle_Cause = throttle_bat_ocp_off;
#if (PLATFORM_ID == AMD_PLATFORM)
					CLEAR_MASK(u8GPU_Prochot_Cause,GPU_OCP_Peak);
					CLEAR_MASK(u8SYS_MISC2,gpu_ocp_protect);
					EnableAPUPowerStateDown();
#else
					DisableDCAPUProcHot();
#endif
					DisableSysProtect();
#ifdef UART_DEBUG
					TxMsg_PS_Change(u8Throttle_Cause);
#endif
				}
			}
		}
		else
		{
			u16Throttle_Off_Time = 0;
		}

#else

		if (IS_MASK_SET(u8SYS_MISC1, dgpu_en))
		{
			// if GPU is turn on then set external Loading Trig u32Adp_Watt to 40W!!
			u16ELT_Watt = 4000;		// set 40W!!
		}
		else
		{
			// if GPU is turn off then set external Loading Trig u32Adp_Watt to 20W!!
			u16ELT_Watt = 2000;		// set 20W!!
		}

		if (u16Other_Watt > u16ELT_Watt)
		{
			if (u16_sys_current < u16BAT1_OCP_LoLimit)
			{
				if (IS_MASK_CLEAR(u8BAT1_MISC3,bat1_otp))
				{
					u16Throttle_Off_Time++;

					if (u16Throttle_Off_Time>=250)  //set debounce 250*20ms= 5seconds
					{
						//if(u8DPLX <= (u8DPLX_MAX-1))
						//{
						//  CLEAR_MASK(GPUProHot_State, DC2OCP_G);
						//}
						//DisableDCAPUProcHot();
						u8Throttle_Cause = throttle_bat_ocp_off;
						DisableSysProtect();
					}
				}
			}
			else
			{
				u16Throttle_Off_Time=0;
			}
		}
		else
		{
			//if other power watt is under 20W!!
			u8Throttle_Cause = throttle_bat_ocp_off;
			DisableSysProtect();
		}

#endif
	}
}

/*
 * Enable system protection ( change PL1 )
 */
void EnableSysProtect(void)
{
	//	u8Throttle_On_Time = 0;
	//	u16Throttle_Off_Time = 0;
	//	u8OCP_Peak_Time = 0;
	//	ClearCurrentBuffer();
	ClearSystemIBuffer();

	if (IS_MASK_CLEAR(u8Feature_Flag,DisOCP))
	{
#if (OCP_DPL1_SUPPORT)
		OCP_DPL1(DPLX_STEP_UP);
#endif
	}
}


/*
 * Disable system protection ( change PL1 )
 */
void DisableSysProtect(void)
{
	UINT8 off = 0;
	u8Throttle_On_Time = 0;
	u16Throttle_Off_Time = 0;
	u8OCP_Peak_Time = 0;

	if (((IS_MASK_SET(u8POWER_FLAG1,adapter_in)))
			&& ((u8SMART_ADAPTER_STATUS==ADP_WMI_Small)
				|| (u8SMART_ADAPTER_STATUS==ADP_WMI_Low_Performance)))
	{
		if ((u8SMART_ADAPTER_STATUS==ADP_WMI_Low_Performance) || (u8SMART_ADAPTER_STATUS==ADP_WMI_Small))
		{
			off = 1;
		}
	}
	else
	{
		off = 1;
	}

	if (off)
	{
		if (IS_MASK_CLEAR(u8Feature_Flag,DisOCP))
		{
#if	(OCP_DPL1_SUPPORT)
			OCP_DPL1(DPLX_STEP_DOWN);
#endif
		}
	}
}

/* In AC mode, the system current > peak and keep over adapter peak time
 * Follow KBC setting table, the EC need assert CPU/GPU PROCHOT to protect
 * System.
 */
void EnableACAPUProcHot(void)
{
#ifdef SUP_WA_LEARN_MODE

	if (IS_MASK_SET(u8learn_mode_status,pd_chger_set_learn))
	{
		if (IS_MASK_CLEAR(u8learn_mode_status,pd_chger_set_learn_done))
		{
			return;
		}
	}

#endif

	if (!u8DC_Prochot_Time)
	{
		SET_MASK(u8SYS_MISC2, cpu_prochot);
#if (PLATFORM_ID == AMD_PLATFORM)
		SET_MASK(u8CPU_Prochot_Cause, CPU_OCP_Peak);
#endif
#if (BAT_CHARGER_SUPPORT)
		OCPSetChargeCurrent();
#endif
	}
}

/*
 * Disble APU PROCHOT in AC mode
 */
void DisableACAPUProcHot(void)
{
	if (!u8DC_Prochot_Time)
	{
		if (IS_MASK_SET(u8SYS_MISC2, cpu_prochot))
		{
			CLEAR_MASK(u8SYS_MISC2, cpu_prochot);
#if (PLATFORM_ID == AMD_PLATFORM)
			CLEAR_MASK(u8CPU_Prochot_Cause, CPU_OCP_Peak);
#endif
#if (BAT_CHARGER_SUPPORT)
			SET_MASK(u8BAT1_CHARGE_STATUS, bat_recharge);
#endif
		}
	}
}

/*
 * Enable APU PROCHOT in battery mode
 */
void EnableDCAPUProcHot(void)
{
	if (!u8DC_Prochot_Time)
	{
		SET_MASK(u8SYS_MISC2, cpu_prochot);
#if (PLATFORM_ID == AMD_PLATFORM)
		SET_MASK(u8CPU_Prochot_Cause, CPU_OCP_Peak);
#endif
#if (BAT_CHARGER_SUPPORT)
		OCPSetChargeCurrent();
#endif
	}
}

/*
 * Disable APU PROCHOT in battery mode
 */
void DisableDCAPUProcHot(void)
{
	if (!u8DC_Prochot_Time)
	{
		if (IS_MASK_SET(u8SYS_MISC2, cpu_prochot))
		{
			CLEAR_MASK(u8SYS_MISC2, cpu_prochot);
#if (PLATFORM_ID == AMD_PLATFORM)
			CLEAR_MASK(u8CPU_Prochot_Cause, CPU_OCP_Peak);
#endif
#if (BAT_CHARGER_SUPPORT)
			SET_MASK(u8BAT1_CHARGE_STATUS, bat_recharge);
#endif
		}
	}
}

/*
 *
 */
#if (OCP_DPL1_SUPPORT)
void ConfigDCmodeOCPlevel(void)
{
	/* New u8DPLX shall be u8DPLX - 1 due to invoke OCP_DPL1(DPLX_STEP_UP) */
	/* Set level to 4 */
	u8DPLX = 3;
	OCP_DPL1(DPLX_STEP_UP);
	u8Throttle_Cause = 0x00;
#ifdef UART_DEBUG
	TxMsg_PS_Change(u8Throttle_Cause);
#endif
}
#endif

/*
 * Send OVP disable event (change PL1)
 */
void SendOvpOffEvent(void)
{
	if (IS_MASK_CLEAR(u8Feature_Flag,DisOCP))
	{
#if (OCP_DPL1_SUPPORT)
		OCP_DPL1(DPLX_STEP_DOWN);
#endif
	}
}

/*
 * EC send Q-event to BIOS to throttle system
 */
void ECCheckOCPSendQevent(void)		// [CHECKED]
{
	switch (u8Throttle_Cause)
	{
	case throttle_bat_otp_on :
		if (IS_MASK_CLEAR(u8OCP_OTP_STATUS, otp_throttle_qevent))
		{
			SET_MASK(u8OCP_OTP_STATUS, otp_occur);
			SET_MASK(u8OCP_OTP_STATUS, otp_throttle_qevent);
			ECQEvent(Q_OCPOTP_OCCUR, SCIMODE_NORMAL);
		}

		break;

	case throttle_ac_ocp_on:
	case throttle_bat_ocp_on:
	case throttle_bat_ocp_peak_on:
	case throttle_ac_ocp_peak_on:
		if (IS_MASK_CLEAR(u8OCP_OTP_STATUS, ocp_throttle_qevent))
		{
			SET_MASK(u8OCP_OTP_STATUS, ocp_occur);
			SET_MASK(u8OCP_OTP_STATUS, ocp_throttle_qevent);
			ECQEvent(Q_OCPOTP_OCCUR, SCIMODE_NORMAL);
		}

		break;

	case throttle_bat_otp_off:
		if (IS_MASK_SET(u8OCP_OTP_STATUS, otp_throttle_qevent))
		{
			CLEAR_MASK(u8OCP_OTP_STATUS, otp_occur);
			CLEAR_MASK(u8OCP_OTP_STATUS, otp_throttle_qevent);
			ECQEvent(Q_OCPOTP_OCCUR, SCIMODE_NORMAL);
		}

		break;

	case throttle_ac_ocp_off:
	case throttle_bat_ocp_off:
		if (IS_MASK_SET(u8OCP_OTP_STATUS, ocp_throttle_qevent))
		{
			CLEAR_MASK(u8OCP_OTP_STATUS, ocp_occur);
			CLEAR_MASK(u8OCP_OTP_STATUS, ocp_throttle_qevent);
			ECQEvent(Q_OCPOTP_OCCUR, SCIMODE_NORMAL);
		}

		break;
	}
}

/*
 * DPLx state manager to check DPLx state change in AMD platform
 */
void AmdSystemPowerStateManager(void)		// NEED TO CHECK
{
#if (PLATFORM_ID == AMD_PLATFORM)
	UINT8 temp_power_state =0;

	if (IS_MASK_SET(u8BIOS_OPTION_MODE,thermal_factory_mode))
	{
		return;
	}

	if (u8Power_State_Timer)
	{
		u8Power_State_Timer --;
		return;
	}

	if (u8SYS_DPLX > temp_power_state)
	{
		temp_power_state = u8SYS_DPLX;
	}

	if (u8OCP_DPLX > temp_power_state)
	{
		temp_power_state = u8OCP_DPLX;
	}

	if (u8OTP_DPLX > temp_power_state)
	{
		temp_power_state = u8OTP_DPLX;
	}

	if (u8BATLT_DPLX > temp_power_state)
	{
		temp_power_state = u8BATLT_DPLX;
	}

	if (temp_power_state > u8DPLX)
	{
		ApuOcpLevelMethod(DPLX_STEP_UP);
	}
	else if (temp_power_state < u8DPLX)
	{
		ApuOcpLevelMethod(DPLX_STEP_DOWN);
	}

#endif
}

/*
 * Service DPLx state change to notify system by APML method and handle CPU
 * PROCHOT# when P-state update to max.
 */
void ApuOcpLevelMethod(UINT8 now_state)
{
#if (PLATFORM_ID == AMD_PLATFORM)

	if (IS_MASK_SET(u8BIOS_OPTION_MODE,thermal_factory_mode))
	{
		return;
	}

	switch (now_state)
	{
	case DPLX_STEP_UP :
		if (u8DPLX < u8DPLX_MAX)
		{
			u8DPLX ++;
		}

#ifdef NV_TSP_SUPPORT

		if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))
		{
			u8DPLX = u8DPLX_MAX;
		}

#endif
		u8Power_State_Timer = 10;
		break;

	case DPLX_STEP_DOWN :
		if (u8DPLX > u8DPLX_MIN)
		{
			u8DPLX --;
		}

#ifdef NV_TSP_SUPPORT

		if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))
		{
			u8DPLX = u8DPLX_MIN;
		}

#endif
		u8Power_State_Timer = 10;
		break;

	case DPLX_SET_LOWEST :
		u8DPLX = u8DPLX_MAX;
		break;

	case DPLX_SET_RESET:
		u8DPLX = u8DPLX_MIN;
		break;
	}

	if (u8DPLX == u8DPLX_MAX)
	{
#if ((PROJECT_PLATFORM == OPP_0B3_GRG) || (PROJECT_PLATFORM == OPP_0B3_HPT) || (PROJECT_PLATFORM == OPP_0B3_KRK))
#else
#ifdef NV_TSP_SUPPORT

		if (IS_MASK_CLEAR(u8POWER_FLAG1,adapter_pin)
				|| (IS_MASK_CLEAR(u8HP_OGH_FLAG,HP_OGH_is_Existed)
					&& IS_MASK_SET(u8POWER_FLAG1,adapter_pin)))
#else
		if ((IS_MASK_SET(u8NV_DB20_Status,NV_DBDC_Disable)
				&& IS_MASK_CLEAR(u8POWER_FLAG1,adapter_pin))
				|| (IS_MASK_CLEAR(u8HP_OGH_FLAG,HP_OGH_is_Existed)
					&& IS_MASK_SET(u8POWER_FLAG1,adapter_pin)))
#endif
#endif
		{
			/*
			 * In AC mode, SPL/sPPT/fPPT control by OGH when OGH exist and touch
			 * EC control PROCHOT when OGH not exist or timeout
			 * In DC mode, SPL/sPPT/fPPT cpntrol by NV DBDC when bat cap >= 40%
			 * EC control PROCHOT when bat cap < 40%
			 */
			EnableACAPUProcHot();
#ifdef NV_TSP_SUPPORT
			//			if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))
			//			{
			//				u8DPLX_LAST = u8DPLX;
			//				PdSetPortCurrent(PD_Port1, b0PORT_CURRENT_0A9);
			//			}
#endif
		}
	}
	else
	{
		DisableACAPUProcHot();
#ifdef NV_TSP_SUPPORT
		//		if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))
		//		{
		//			if ((u8DPLX_LAST != u8DPLX) && (u8DPLX != u8DPLX_MAX))
		//			{
		//				u8DPLX_LAST = u8DPLX;
		//				PdSetPortCurrent(PD_Port1, b0PORT_CURRENT_3A);
		//			}
		//		}
#endif
	}

	UpdateAPU_PackagePowerTb(u8DPLX);
	GpuSetDeviceState();
#endif	/* end of (PLATFORM_ID == AMD_PLATFORM) */
}

void EnableAPUPowerStateUp(void)
{
	if (u8OCP_DPLX > u8DPLX)
	{
		return;
	}

	if (u8OCP_DPLX < u8DPLX_MAX)
	{
		u8OCP_DPLX++;
	}
}

void EnableAPUPowerStateDown(void)
{
	int u32_adapter_type = 0;

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in)
			&&((u8SMART_ADAPTER_STATUS == ADP_WMI_Small)
			   || (u8SMART_ADAPTER_STATUS == ADP_WMI_Low_Performance)))
	{
		if ((u8SMART_ADAPTER_STATUS == ADP_WMI_Small)
				|| (u8SMART_ADAPTER_STATUS == ADP_WMI_Low_Performance))
		{
			u32_adapter_type=1;
		}
	}
	else
	{
		u32_adapter_type=1;
	}

	if (u32_adapter_type)
	{
		if (u8OCP_DPLX > u8OCP_DPLX_MIN)
		{
			u8OCP_DPLX--;
		}

		if (u8DPLX < u8DPLX_MAX)
		{
			DisableACAPUProcHot();
		}
	}
}

/*
 * CPU PROCHOT manager -
 * - select max duty to control PROHOT
 */
void CPU_Prochot_Check(void)
{
	if (u8CPU_Prochot_Cause !=0)
	{
		PCH_PROCHOT_ON();
	}
	else
	{
		PCH_PROCHOT_OFF();
	}
}

/*
 * Configuration P-State follow thermal mode and KBC setting
 */
void AmdSetSystemPowerState(UINT8 table_id)
{
#if (PLATFORM_ID == AMD_PLATFORM)
	u8PState_Table_Id = table_id;

	switch (u8PState_Table_Id)
	{
	case PState_Cmd_86H :
		u8THERMAL_MODE = balance_mode;	/* change to balance mode */
		break;
	}

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
	{
		switch (u8SMART_ADAPTER_STATUS)
		{
		case ADP_WMI_Light:
#if (TYPEC_PD_CHARGER)

			/* For Type-C 100W adapter keep P3 */
			if (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PortEnable)
					&& (IS_MASK_SET(asPDDataS[PD_Port1].Status3, Pd_PortEnable)
#if (PD_PortAll >= 2)
						|| IS_MASK_SET(asPDDataS[PD_Port2].Status3, Pd_PortEnable)
#endif
					   ))
			{
				ApuSetPowerState(ps_adp_light);
			}
			else
			{
				ApuSetPowerState(ps_adp_light);
			}

#else
			ApuSetPowerState(ps_adp_light);
#endif	/* end of (TYPEC_PD_CHARGER) */
			break;

		case ADP_WMI_Small :	/* DC Mode */
		case ADP_WMI_Unknow :
			if (IS_MASK_SET(u8BAT1_STATUS, bat_in)
					&& IS_MASK_SET(u8BAT1_MISC3,bat1_valid))
			{
				if (u8BAT1_RSOC >= 85)
				{
					ApuSetPowerState(ps_reload);
				}
				else
				{
					ApuSetPowerState(ps_reload);
				}
			}
			else
			{
				ApuSetPowerState(ps_reload);
			}

			break;

		case ADP_WMI_Regular:
		default:

			//			if (IS_MASK_CLEAR(u8HP_OGH_FLAG,HP_OGH_is_Existed))
			//			{
			//				/* ADP_WMI_Regular Adapter and control by default */
			//				ApuSetPowerState(ps_balance);
			//			}
			//			else
			//			{
			/* ADP_WMI_Regular Adapter and control by OGH */
			switch (u8THERMAL_MODE & 0x0F)
			{
			case balance_mode :
				ApuSetPowerState(ps_balance);
				break;

			case extreme_mode :
			case performance_mode :
				ApuSetPowerState(ps_reload);
				break;

			default:
				break;
			}

			//			}
			break;
		}
	}
	else	 // DC mode.
	{
		if (IS_MASK_SET(u8BAT1_STATUS, bat_in)
				&& IS_MASK_SET(u8BAT1_MISC3,bat1_valid))
		{
			if (u8BAT1_RSOC >= 85)
			{
				ApuSetPowerState(ps_reload);
			}
			else
			{
				ApuSetPowerState(ps_reload);
			}
		}
		else
		{
			ApuSetPowerState(ps_reload);
		}
	}

#endif
}

void ApuSetPowerState(UINT8 pwr_state)
{
	switch (pwr_state)
	{
	case ps_init:
		u8DPLX = 0;
		u8DPLX_MIN = 0;
		u8DPLX_MAX = DPLX_MAX_PSTATE;
		u8SYS_DPLX = 0;
		u8SYS_DPLX_MIN = 0;
		//		u8SYS_DPLX_MAX = DPLX_MAX_PSTATE;
		u8OTP_DPLX = 0;
		u8OTP_DPLX_MIN = 0;
		//		u8OTP_DPLX_MAX = DPLX_MAX_PSTATE;
		u8OCP_DPLX_MIN = 0;
		u8OCP_DPLX = 0;
		//		u8OCP_DPLX_MAX = DPLX_MAX_PSTATE;
#if (HP_BLTE_BEHAVIOR)
		u8BATLT_DPLX = 0;
		u8BATLT_DPLX_MIN = 0;
		//		u8BATLT_DPLX_MAX = DPLX_MAX_PSTATE;
#endif
		break;

	case ps_reload:
		u8SYS_DPLX = 0;
		u8SYS_DPLX_MIN = 0;
		//		u8SYS_DPLX_MAX = DPLX_MAX_PSTATE;
		u8DPLX = 0;
		break;

	case ps_clear:
		u8OTP_DPLX = 0;
		u8OTP_DPLX_MIN = 0;
		//		u8OTP_DPLX_MAX = DPLX_MAX_PSTATE;
#if (HP_BLTE_BEHAVIOR)
		u8BATLT_DPLX = 0;
		u8BATLT_DPLX_MIN = 0;
		//		u8BATLT_DPLX_MAX = 0;
#endif
		u8DPLX = 0;
		break;

	case ps_adp_light:
#if ((PROJECT_PLATFORM == OPP_0B3_GRG) || (PROJECT_PLATFORM == OPP_0B3_HPT) || (PROJECT_PLATFORM == OPP_0B3_MDC) || (PROJECT_PLATFORM == OPP_0B3_RMB)|| (PROJECT_PLATFORM == OPP_0B3_KRK))
		u8SYS_DPLX = 0;
		u8SYS_DPLX_MIN = 0;
#else
		u8SYS_DPLX = 4;
		u8SYS_DPLX_MIN = 4;
#endif
		//		u8SYS_DPLX_MAX = DPLX_MAX_PSTATE;
		u8DPLX = 0;
		break;

	case ps_balance :
		u8SYS_DPLX = 0;
		u8SYS_DPLX_MIN = 0;
		//		u8SYS_DPLX_MAX = DPLX_MAX_PSTATE;
		u8DPLX = 0;
		break;
	}
}
#ifndef SEPARATE_POWER_LIMIT
void IntelSetSystemPowerState(UINT8 table_id)
{
#if (PLATFORM_ID == INTEL_PLATFORM)
	u8PState_Table_Id = table_id;

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
	{
		switch (u8SMART_ADAPTER_STATUS)
		{
		case ADP_WMI_Light:
			u8DPLX_MIN = DPLX_AC_LIGHT;
			break;

		case ADP_WMI_Small :	/* DC Mode */
		case ADP_WMI_Unknow :
			u8DPLX_MIN = DPLX_DC_MODE;
			break;

		case ADP_WMI_Regular:
		default:
#if (HP_GAMING_MODEL)
			if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE, thermal_factory_mode))
			{
				if (IS_MASK_CLEAR(u8HP_OGH_FLAG, HP_OGH_is_Existed))
				{
					/* ADP_WMI_Regular Adapter and control by default */
					u8DPLX_MIN = DPLX_NO_OGH_HPCC;
				}
				else
				{
					/* ADP_WMI_Regular Adapter and control by OGH */
					switch (u8THERMAL_MODE & 0x0F)
					{
					case balance_mode :
						u8DPLX_MIN = DPLX_BALANCE;
						break;

					case performance_mode :
					case extreme_mode :
						u8DPLX_MIN = DPLX_PERFORMANCE;
						break;

					default:
						u8DPLX_MIN = DPLX_NO_OGH_HPCC;
						break;
					}
				}
			}
			else
			{
				u8DPLX_MIN = DPLX_PERFORMANCE;
			}

#else
			u8DPLX_MIN = DPLX_INITIAL;
#endif
			break;
		}
	}
	else
	{
		/* DC mode. */
		u8DPLX_MIN = DPLX_DC_MODE;
	}

	//RamDebug(0xFA);
	//RamDebug(u8PState_Table_Id);
	//RamDebug(u8DPLX_MIN);
	SetCPUPLxSetting();
#endif
}
#endif // (SEPARATE_POWER_LIMIT)