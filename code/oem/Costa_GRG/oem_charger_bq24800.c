/*
 * TITLE: OEM_CHARGER_DRV.C - charger ic control routine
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

#ifdef BQ24800
#include "SmartAdapterTab.h"

#ifdef UART_DEBUG
/*
 * UART Message : battery charger configuration
 */
void TxMsgEnableConfigSmartCharger(void)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_Charger) && IS_MASK_SET(u8BAT1_STATE,bat_charging))
	{
		static const char msgSBC_En[] = "--- ConfigCharger ---\n\r ";
		my_print2(0,msgSBC_En);
	}
}
#endif


/*
 * The function of setting input current
 */

/**
 * @brief Sets the smart charger input current limits based on detected adapter type and wattage.
 *
 * This function determines the appropriate input current limits for the charger depending on the
 * type and wattage of the connected barrel adapter. It uses the adapter identification and
 * measured wattage to set current limits for different system states (e.g., boost on, boost off, S5).
 *
 * The calculation uses predefined ratios and voltage readings to ensure that the charging current
 * does not exceed safe or supported levels for the detected adapter. Special handling is included
 * for certain platforms and adapter wattages.
 *
 * Global variables used:
 * - u8SUITABLE_ADAPTER_ID: Adapter type identifier.
 * - u16Barrel_Watt: Measured adapter wattage.
 * - u16Barrel_Volt: Measured adapter voltage.
 * - u32AC_Limit_Boost_On: Output, current limit when boost is on.
 * - u32ACLimit_BoostOff: Output, current limit when boost is off.
 * - u32ACLimit_S5: Output, current limit in S5 state.
 * - BOOST_INPUT_CURRENT_RATIO, BOOST_INPUT_CURRENT_RATIO_G3U: Calculation ratios.
 *
 * Adapter types handled:
 * - 45W, 65W, 90W, 120W, 135W, 150W, 180W, 200W, 230W, 280W, 330W (and default)
 *
 * Special platform handling for 150W adapters.
 *
 * @note The function assumes all related macros and global variables are properly defined elsewhere.
 */
void SmartChargerInputCurrentSetting(void)
{
	UINT32  Barrel_Adapter_W;
	UINT32  Barrel_Adapter_V;
	/*
	 * u8SMART_ADAPTER_ID = H-Nibble + L-Nibble
	 *      H-Nibble = Suitable Adapter Type (Platform required)
	 *		L-Nibble = Actual Adapter in Type
	 * WMI_STA refer to "eAdapter_WMI"
	 */
	Barrel_Adapter_V = u16Barrel_Volt;

	switch (u8SUITABLE_ADAPTER_ID)
	{
	case (System_45W):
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

	case (System_65W):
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

	case (System_90W):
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

	case (System_120W):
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

	case (System_135W):
		if (u16Barrel_Watt <= (135*2))
		{
			Barrel_Adapter_W = u16Barrel_Watt;
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(5*2))*10000)/Barrel_Adapter_V);
		}
		else
		{
			Barrel_Adapter_W = (150*2);
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(5*2))*10000)/Barrel_Adapter_V);
		}

		break;

	case (System_150W):
#if ((PROJECT_PLATFORM == G3T_G3TB_G3U_ARL) || (PROJECT_PLATFORM == G3TA_RPL_HR) || (PROJECT_PLATFORM == G3TC_RPL_HXR))
		if (u16Barrel_Watt <= (150*2))
		{
			Barrel_Adapter_W = u16Barrel_Watt;
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO_G3U)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO_G3U)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(5*2))*10000)/Barrel_Adapter_V);
		}
		else
		{
			Barrel_Adapter_W = (180*2);
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO_G3U)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO_G3U)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(5*2))*10000)/Barrel_Adapter_V);
		}

#else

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

#endif
		break;

	case (System_180W):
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

	case (System_200W):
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

	case (System_230W):
		if (u16Barrel_Watt <= (230*2))
		{
			Barrel_Adapter_W = u16Barrel_Watt;
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(5*2))*10000)/Barrel_Adapter_V);
		}
		else
		{
			Barrel_Adapter_W = (280*2);
			u32AC_Limit_Boost_On = (((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_BoostOff = ((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V);
			u32ACLimit_S5 = (((Barrel_Adapter_W-(5*2))*10000)/Barrel_Adapter_V);
		}

		break;

	case (System_280W):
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

	case (System_330W):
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

/**
 * @brief Sets the Over Current Protection (OCP) parameters for the barrel adapter.
 *
 * This function configures the OCP high limit, low limit, and OCP peak values based on the currently
 * detected barrel adapter voltage, current, and wattage. It uses a lookup table `SmartAdapterTab` to
 * match the adapter ID and retrieve corresponding parameters. The OCP values are calculated using
 * the adapter's voltage, current, gain, and sense values. If the barrel adapter parameters are not
 * valid, all OCP-related values are set to zero.
 *
 * Additionally, this function manages the AC icon status based on power flags and adapter status,
 * and clears relevant status flags if the adapter is offline.
 *
 * Calculation formulae:
 *   - V = u32PDAdp_Volt * 50 / 1000
 *   - I = (u32PDAdp_Curr * 3 / 256) * (1000 / u32_current_sense) * (1 / u32_current_gain)
 *   - W = V * I * 100 (unit: 10mW)
 *   - OCP limits: ((u32PDAdp_Volt * temp_Adapter_C * 586) / (10 * u32_current_gain * u32_current_sense))
 *
 * @note This function depends on the global variables and structures such as SmartAdapterTab,
 *       and several hardware-specific macros and functions.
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
			if (((SmartAdapterTab[bTemp1][0]) == u8SMART_ADAPTER_ID)
					|| ((SmartAdapterTab[bTemp1][0]) == 0xFF))
			{
				if ((SmartAdapterTab[bTemp1][1]) != ADP_WMI_Null)
				{
					/* ID for WMI */
					u8SMART_ADAPTER_STATUS = SmartAdapterTab[bTemp1][1];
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
				u16SBC_InCurr = u32AC_Limit_Boost_On;	/* Set default value to avoid u16SBC_InCurr=0 */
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

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin) && IS_MASK_CLEAR(u8BAT1_MISC,bat1_force_dischg))
	{
		/* set AC ICON to enable */
		SetACOnLine();
	}
	else
	{
		SetACOffLine();
		u8Adapter_Id=No_ADP;
		CLEAR_MASK(u8POWER_FLAG2,smart_adp_error);
	}

#if 0

	if (u8SMART_ADAPTER_STATUS >= ADP_WMI_Light)
	{
#if (PLATFORM_ID==INTEL_PLATFORM)
		GPU_Dx_Data_Buf[F_ACDC_Index] = 0xD4;
		gpu_set_dx_buffer();
#endif
	}
	else
	{
#if (PLATFORM_ID==INTEL_PLATFORM)
		GPU_Dx_Data_Buf[F_ACDC_Index] = 0xD1;
		gpu_set_dx_buffer();
#endif
	}

#endif
}


#if (BAT_CHARGER_SUPPORT)

extern void HookChgFail(void);
extern void HookWriteChgIC(void);
extern void Hook_Null(void);


/********************************************************
NOTE !!!
Manual setting SMBUS_CHG_TABLE_SIZE in oem_charger.h
********************************************************/

const SMBUS_COMMAND_SET SMBUS_CHG_TB[] =
{

	// SMBus protocol   Addr            cmd                 Date address                        active flag     	Variable           Hook func        Error func
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_INPUT_CURR,	(UINT8 *) &u16SBC_Input_Current,  	F_Set_Input_Curr,	&u8SMBus1_Flag6,   HookWriteChgIC,	HookChgFail,	0x00	},
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_CHG_V		,	(UINT8 *) &u16SBC_Charge_Voltage,  	F_Set_Chg_Volt,		&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_CHG_I		,	(UINT8 *) &u16SBC_Charge_Current,  	F_Set_Chg_Curr,		&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_OPTION0	,	(UINT8 *) &u16SBC_CHG_OPTION0,		F_Set_Charge_OT0,	&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_OPTION1	,	(UINT8 *) &u16SBC_CHG_OPTION1,		F_Set_Charge_OT1,	&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_OPTION2	,	(UINT8 *) &u16SBC_CHG_OPTION2,		F_Set_Charge_OT2,	&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_OPTION3	,	(UINT8 *) &u16SBC_CHG_OPTION3,		F_Set_Charge_OT3,	&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_PROCHOT0	,	(UINT8 *) &u16SBC_PHOT_OPTION0,		F_Set_Prochot_OP0,	&u8SMBus1_Flag7,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_PROCHOT1	,	(UINT8 *) &u16SBC_PHOT_OPTION1,		F_Set_Prochot_OP1,	&u8SMBus1_Flag7,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_SYS_MIN_V	,	(UINT8 *) &u16SBC_MIN_SYS_VOLT, 	F_Set_Min_Sys_Volt,	&u8SMBus1_Flag7,   Hook_Null,		HookChgFail,	0x00	},

	{ Cmd_ReadWord,		Charger_Addr,   SBC_C_INPUT_CURR,	(UINT8 *) &u16SBC_R_Input_Current,  F_Get_Input_Curr,	&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,   SBC_C_CHG_V		,	(UINT8 *) &u16SBC_R_Charge_Voltage, F_Get_Chg_Volt,		&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,   SBC_C_CHG_I		,	(UINT8 *) &u16SBC_R_Charge_Current, F_Get_Chg_Curr,		&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_OPTION0	,	(UINT8 *) &u16SBC_R_CHG_OPTION0,	F_Get_Charge_OT0,	&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_OPTION1	,	(UINT8 *) &u16SBC_R_CHG_OPTION1,	F_Get_Charge_OT1,	&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_OPTION2	,	(UINT8 *) &u16SBC_R_CHG_OPTION2,	F_Get_Charge_OT2,	&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_OPTION3	,	(UINT8 *) &u16SBC_R_CHG_OPTION3,	F_Get_Charge_OT3,	&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,   SBC_C_PROCHOT0	,	(UINT8 *) &u16SBC_R_PHOT_OPTION0,	F_Get_Prochot_OP0,	&u8SMBus1_Flag9,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,   SBC_C_PROCHOT1	,	(UINT8 *) &u16SBC_R_PHOT_OPTION1,	F_Get_Prochot_OP1,	&u8SMBus1_Flag9,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord, 	Charger_Addr,	SBC_C_SYS_MIN_V	,	(UINT8 *) &u16SBC_R_MIN_SYS_VOLT,	F_Get_Min_Sys_Volt,	&u8SMBus1_Flag9,   Hook_Null,		HookChgFail,	0x00	},

};

/**
 * @brief Writes data to the battery charger via SMBus.
 *
 * This function sends a write command to the battery charger using the SMBus protocol.
 *
 * @param bCmd   The command byte to send to the charger.
 * @param wData  Pointer to the data to be written (as a UINT16 pointer).
 *
 * @return UINT8 Result of the SMBus write operation.
 */
UINT8 write_bat_charger(UINT8 bCmd,UINT16 * wData)
{
	return bRWSMBus(Charger_SMBusCh, SMbusWW, Charger_Addr, bCmd, (UINT8 *) wData, 0);
}

/**
 * @brief Initializes the charger configuration registers for the BQ24800 device.
 *
 * This function sets up various charger options, PROCHOT (processor hot) options,
 * minimum system voltage, and discharge current by writing predefined settings
 * to the corresponding charger registers.
 *
 * The smbus center not workable, use direct smbus access in each step.
 *
 * The configuration steps include:
 * - Setting charge option registers (OPTION0, OPTION1, OPTION2, OPTION3)
 * - Setting PROCHOT option registers (PROCHOT0, PROCHOT1)
 * - Setting the minimum system voltage register
 * - Setting the discharge current register
 *
 * The function uses the write_bat_charger() helper to write each configuration value.
 */
void InitCharger(void)
{
#if (SUPPORT_M1_EC)
	UINT8 i = 0;
#endif
	/*
	 * Configuration Charge Option
	 */
	u16SBC_CHG_OPTION0 = BQ24800_0x12_Setting;
	write_bat_charger(SBC_C_OPTION0, &u16SBC_CHG_OPTION0);
	u16SBC_CHG_OPTION1 = BQ24800_0x3B_Setting;
	write_bat_charger(SBC_C_OPTION1, &u16SBC_CHG_OPTION1);
	u16SBC_CHG_OPTION2 = BQ24800_0x38_Setting;
	write_bat_charger(SBC_C_OPTION2, &u16SBC_CHG_OPTION2);
	u16SBC_CHG_OPTION3 = BQ24800_0x37_Setting;
	write_bat_charger(SBC_C_OPTION3, &u16SBC_CHG_OPTION3);
	/*
	 * Configuration PROCHOT Option
	 */
	u16SBC_PHOT_OPTION0 = BQ24800_0x3C_Setting_Init;
	write_bat_charger(SBC_C_PROCHOT0, &u16SBC_PHOT_OPTION0);
	u16SBC_PHOT_OPTION1 = BQ24800_0x3D_Setting_Init;
	write_bat_charger(SBC_C_PROCHOT1, &u16SBC_PHOT_OPTION1);
	/*
	 * Configuration Min System Voltage
	 */
	u16SBC_MIN_SYS_VOLT = BQ24800_0x3E_Setting_Init;
	write_bat_charger(SBC_C_SYS_MIN_V, &u16SBC_MIN_SYS_VOLT);
	/*
	 * Configuration Discharge Current
	 */
	u16SBC_DISCHG_I = BQ24800_0x39_Setting;
	write_bat_charger(SBC_C_DC_I, &u16SBC_DISCHG_I);
	u16SBC_Input_Current = BQ24800_0x3F_Setting_Init;
	write_bat_charger(SBC_C_INPUT_CURR, &u16SBC_Input_Current);
#if (SUPPORT_M1_EC)
	u16SBC_Charge_Current = 256;
	write_bat_charger(SBC_C_CHG_I, &u16SBC_Charge_Current);
	u16SBC_Charge_Voltage = 8860;
	write_bat_charger(SBC_C_CHG_V, &u16SBC_Charge_Voltage);

	for (i = 0; i < 16; i++)
	{
		DelayXms(250);
	}

#endif
}

/**
 * @brief Attempts to set the charger and manages retry logic.
 *
 * Increments the retry counter for setting the charger. If the retry count
 * exceeds or equals the failure threshold (`SCStep_FailCounter`), sets the
 * charger step to failure (`SCSTEP_FAIL`) and returns a timeout indicator.
 *
 * @return UINT8 Returns 0x01 if the retry count has reached the failure threshold (timeout),
 *               otherwise returns 0x00.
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

/**
 * @brief Sets the charger state to the specified value and resets the retry counter.
 *
 * This function updates the charger state by assigning the provided value to
 * the internal state variable. It also resets the time-out (retry) counter to zero.
 *
 * @param nextChargerState The next state to set for the charger (UINT8).
 */
void SetChargerState(UINT8 nextChargerState)
{
	u8SBC_Set_Step = nextChargerState;
	/* reset time-out counter */
	u8SBC_Retry_Count = 0x00;
}

/**
 * @brief Enables the configuration process for the smart charger.
 *
 * This function initiates the configuration sequence for the smart charger.
 * If UART debugging is enabled, it sends a debug message indicating the start
 * of the configuration. It then sets the charger state to read the charger
 * register and resets the smart battery charger re-write timer.
 */
void EnableConfigSmartCharger(void)
{
#ifdef UART_DEBUG
	TxMsgEnableConfigSmartCharger();
#endif
	SetChargerState(SCSTEP_CHG_RD_REG);
	u8SBC_ReWrTimer = 0x00;
}

/**
 * @brief Disables the charger by resetting current and voltage settings.
 *
 * This function resets the charger current and voltage variables to zero,
 * depending on whether NVDC charger support is enabled. It then calls
 * EnableConfigSmartCharger() to apply the configuration changes.
 *
 * @note For NVDC support, only the current values are reset, as the voltage
 *       cannot be set to zero. For other configurations, both current and
 *       voltage are reset.
 */
void DisableCharger(void)		// [CHECKED]
{
#if CHARGER_NVDC_SUPPORT
	/* the input current and charged voltage of charger
	 * can't set to 0 */
	u16SBC_Chg_Curr_Last = 0;
	u16SBC_Charge_Current = 0;
#else
	/* the input current of charger can't set to 0 */
	u16SBC_Chg_Curr_Last = 0;
	u16SBC_Charge_Current = 0;
	u16SBC_Charge_Voltage = 0;
#endif
	EnableConfigSmartCharger();
}

/*
 * The function of setting charger CC CV IC
 */
/**
 * @brief Handles the smart charger state machine for BQ24800 charger IC.
 *
 * This function manages the charger operation by progressing through a series of states,
 * each responsible for reading, writing, or verifying charger settings and options.
 * The function uses a state machine approach, with each state performing specific tasks
 * such as reading charger registers, configuring input current, charge voltage/current,
 * charge options, PROCHOT options, and minimum system voltage, as well as handling
 * hybrid power boost and battery learn mode.
 *
 * State Descriptions:
 * - SCSTEP_CHG_RD_REG: Reads charger registers if not in ship mode and sets flags for SMBus operations.
 * - SCSTEP_CHG_WR_REG: Writes charger configuration based on battery, adapter, and system status.
 *   - Sets input current and charge options.
 *   - Handles hybrid power boost enable/disable.
 *   - Manages battery learn mode and charge inhibit.
 *   - Configures IDCHG buffer and PROCHOT options based on adapter and battery type.
 *   - Sets minimum system voltage based on battery configuration.
 *   - Sets SMBus flags to trigger write operations.
 * - SCSTEP_CHG_WR_REG_COMPLETE: Waits for write operations to complete, then advances state.
 * - SCSTEP_CHG_RB_REG: Sets SMBus flags to read back and verify charger registers.
 * - SCSTEP_CHG_RB_REG_COMPLETE: Waits for read-back operations to complete, then returns to idle.
 * - SCSTEP_IDLE: Idle state, no operation.
 * - SCSTEP_FAIL: Failure state, no operation.
 *
 * The function relies on various global variables and macros for status checks, flag management,
 * and hardware-specific register settings.
 *
 * @note This function should be called periodically to advance the charger state machine.
 */
void ChargerMethod(void)		// NEED TO CHECK
{
	UINT32 LTemp = 0;

	switch (u8SBC_Set_Step)
	{
	case SCSTEP_CHG_RD_REG :
		if (IS_MASK_CLEAR(u8BAT1_MISC3,bat1_shipmode))
		{
			u8SMBus1_Flag8 |= (F_Get_Input_Curr+F_Get_Chg_Volt+F_Get_Chg_Curr+F_Get_Charge_OT0+F_Get_Charge_OT1+F_Get_Charge_OT2+F_Get_Charge_OT3);
			u8SMBus1_Flag9 |= (F_Get_Prochot_OP0+F_Get_Prochot_OP1+F_Get_Min_Sys_Volt);
			SetChargerState(SCSTEP_CHG_WR_REG);
		}

		break;

	case SCSTEP_CHG_WR_REG:
		if ((!u8SMBus1_Flag8) && (!u8SMBus1_Flag9))
		{
			/*
			 * Setting smart charger input current
			 */
			if (IS_MASK_SET(u8BAT1_MISC3, bat1_valid)
					&& (u8BAT1_RSOC > Hybrid_boot_on_RSOC)
					&& (u16BAT1_Temp <= T_SMB_60)
					&& IS_MASK_SET(u8POWER_FLAG1, adapter_in)
					&& (u8SMART_ADAPTER_STATUS == 0x01)
			   )
			{
				/* Enable hybrid power boost */
				if (SystemIsS0 && IS_MASK_SET(u8SYSTEM_STATUS, HybridBoostOff) && IS_MASK_SET(u8SYS_MISC1, acpi_os))
				{
					u8APML_Update_Time = 2;
				}

				CLEAR_MASK(u8SYSTEM_STATUS, HybridBoostOff);
				u16SBC_InCurr = u32AC_Limit_Boost_On;
			}
			else if (IS_MASK_CLEAR(u8BAT1_MISC3, bat1_valid)
					 || (u8BAT1_RSOC <= Hybrid_boot_off_RSOC)
					 || (u16BAT1_Temp > T_SMB_60)
					 || (u8SMART_ADAPTER_STATUS != ADP_WMI_Regular)
					 || IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in)
					)
			{
				/* Disable hybrid power boost */
				if (SystemIsS0 && IS_MASK_CLEAR(u8SYSTEM_STATUS, HybridBoostOff) && IS_MASK_SET(u8SYS_MISC1, acpi_os))
				{
					u8APML_Update_Time = 2;
				}

				SET_MASK(u8SYSTEM_STATUS, HybridBoostOff);
				u16SBC_InCurr = u32ACLimit_BoostOff;
			}

			if (SystemIsS5 || SystemIsDS5 || SystemIsS3)
			{
				/* if system is in S4/S5 then total power add 5W~~ */
				u16SBC_InCurr = u32ACLimit_S5;
			}

			if (Read_ACIN() && (Read_BAT1_In()))		// AC only
			{
				//u16SBC_InCurr = (UINT16)SBC_InputCurrent(0x1F80);
				u16SBC_InCurr = u32ACLimit_S5;
			}

			if (u16SBC_InCurr == 0)
			{
				u16SBC_Input_Current = BQ24800_0x3F_Setting_Init;
			}
			else
			{
				LTemp = u16SBC_InCurr;
				u16SBC_Input_Current = (UINT16)SBC_InputCurrent(LTemp);
			}

			/*
			 * Setting charge option #0-#3
			 */
			u16SBC_CHG_OPTION0 = u16SBC_R_CHG_OPTION0;
			u16SBC_CHG_OPTION1 = u16SBC_R_CHG_OPTION1;
			u16SBC_CHG_OPTION2 = u16SBC_R_CHG_OPTION2;
			u16SBC_CHG_OPTION3 = u16SBC_R_CHG_OPTION3;

			/*
			 * Battery Learn Mode Check
			 */
			if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin)
					&& (IS_MASK_SET(u8BAT1_MISC, bat1_force_dischg) || IS_MASK_SET(u8PsTime_Status, PS_DisableAdapter))
			   )
			{
				/* setup enter learn mode */
				SET_MASK(u16SBC_CHG_OPTION0, REG12_EN_LEARN);
			}
			else
			{
				/* setup exit learn mode */
				CLEAR_MASK(u16SBC_CHG_OPTION0, REG12_EN_LEARN);
			}

			/*
			 * Battery Charge Inhibit
			 */
			if (IS_MASK_SET(u8BAT1_CHARGE_STATUS, bat_incharge))
			{
				/* Enable charge */
				CLEAR_MASK(u16SBC_CHG_OPTION0, REG12_CHRG_INHIBIT);
			}
			else
			{
				/* Inhibit charge */
				SET_MASK(u16SBC_CHG_OPTION0, REG12_CHRG_INHIBIT);
			}

			/*
			 * IDCHG Buffer Enable
			 */
			if (IS_MASK_SET(u8POWER_FLAG1, adapter_in) && IS_MASK_CLEAR(u8BAT1_STATUS, bat_in))
			{
				/* Disable IDCHG output */
				CLEAR_MASK(u16SBC_CHG_OPTION1, REG3B_EN_IDCHG);
			}
			else
			{
				/* Enable IDCHG output */
				SET_MASK(u16SBC_CHG_OPTION1, REG3B_EN_IDCHG);
			}

			/*
			 * Setting prochot option #2
			 */
			if (Read_ACIN() && (!Read_BAT1_In()))			// AC and BATT in
			{
				u16SBC_CHG_OPTION2 = BQ24800_0x38_Setting_AC_DC;
			}
			else if (Read_ACIN() && (Read_BAT1_In()))		// AC only
			{
				u16SBC_CHG_OPTION2 = BQ24800_0x38_Setting_AC;
			}
			else if ((!Read_ACIN()) && (!Read_BAT1_In()))	// DC only
			{
				u16SBC_CHG_OPTION2 = BQ24800_0x38_Setting_DC;
			}
			else
			{
				u16SBC_CHG_OPTION2 = BQ24800_0x38_Setting_DC;
			}

			/*
			 * Hybrid Power Boost Check
			 */
			if (IS_MASK_SET(u8POWER_FLAG1, adapter_in) && IS_MASK_SET(u8BAT1_STATUS, bat_in))
			{
				if (IS_MASK_CLEAR(u8SYSTEM_STATUS, HybridBoostOff))
				{
					/* Enable hybrid power boost */
					SET_MASK(u16SBC_CHG_OPTION3, REG37_EN_HYBRID_BOOST);
					CLEAR_MASK(u16SBC_CHG_OPTION3, REG37_FDPM_DEG_H);
					SET_MASK(u16SBC_CHG_OPTION3, REG37_FDPM_DEG_L);
				}
				else if (IS_MASK_SET(u8SYSTEM_STATUS, HybridBoostOff) || SystemIsS5)
				{
					/* Disable hybrid power boost */
					CLEAR_MASK(u16SBC_CHG_OPTION3, REG37_FDPM_DEG_H);
					SET_MASK(u16SBC_CHG_OPTION3, REG37_FDPM_DEG_L);
				}
			}
			else
			{
				CLEAR_MASK(u16SBC_CHG_OPTION3, REG37_EN_HYBRID_BOOST);
				SET_MASK(u16SBC_CHG_OPTION3, REG37_FDPM_DEG_H);
				CLEAR_MASK(u16SBC_CHG_OPTION3, REG37_FDPM_DEG_L);
			}

			/*
			 * Setting prochot option #0
			 */
			u16SBC_PHOT_OPTION0 = u16SBC_R_PHOT_OPTION0;

			if (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PortEnable))
			{
				if (u16PD_SysCurrent)
				{
					if ((u16PD_SysWatt >= (45*2)) && (u16PD_SysWatt < (65*2)))			/* 45W~64W	*/
					{
						u16SBC_PHOT_OPTION0 = BQ24800_0x3C_Setting_PD_45W;
					}
					else if ((u16PD_SysWatt >= (65*2)) && (u16PD_SysWatt < (90*2)))		/* 65W~89W	*/
					{
						u16SBC_PHOT_OPTION0 = BQ24800_0x3C_Setting_PD_65W;
					}
					else if ((u16PD_SysWatt >= (90*2)) && (u16PD_SysWatt < (100*2)))	/* 90W~99W	*/
					{
						u16SBC_PHOT_OPTION0 = BQ24800_0x3C_Setting_PD_90W;
					}
					else if (u16PD_SysWatt >= (100*2))									/* 100W~	*/
					{
						u16SBC_PHOT_OPTION0 = BQ24800_0x3C_Setting_PD_100W;
					}
					else
					{
						u16SBC_PHOT_OPTION0 = BQ24800_0x3C_Setting_PD_45W;
					}
				}
				else
				{
					u16SBC_PHOT_OPTION0 = BQ24800_0x3C_Setting_Init;
				}
			}
			else // Barrel adapter
			{
				switch (u8SMART_ADAPTER_ID & 0x0F)
				{
				case ADP_BARL_45W:
					u16SBC_PHOT_OPTION0 = BQ24800_0x3C_Setting_45W;
					break;

				case ADP_BARL_65W:
					u16SBC_PHOT_OPTION0 = BQ24800_0x3C_Setting_65W;
					break;

				case ADP_BARL_90W:
					u16SBC_PHOT_OPTION0 = BQ24800_0x3C_Setting_90W;
					break;

				case ADP_BARL_120W:
					u16SBC_PHOT_OPTION0 = BQ24800_0x3C_Setting_120W;
					break;

				case ADP_BARL_135W:
					u16SBC_PHOT_OPTION0 = BQ24800_0x3C_Setting_135W;
					break;

				case ADP_BARL_150W:
					u16SBC_PHOT_OPTION0 = BQ24800_0x3C_Setting_150W;
					break;

				case ADP_BARL_180W:
					u16SBC_PHOT_OPTION0 = BQ24800_0x3C_Setting_180W;
					break;

				case ADP_BARL_200W:
					u16SBC_PHOT_OPTION0 = BQ24800_0x3C_Setting_200W;
					break;

				case ADP_BARL_230W:
					u16SBC_PHOT_OPTION0 = BQ24800_0x3C_Setting_230W;
					break;

				case ADP_BARL_280W:
					u16SBC_PHOT_OPTION0 = BQ24800_0x3C_Setting_280W;
					break;

				case ADP_BARL_330W:
					u16SBC_PHOT_OPTION0 = BQ24800_0x3C_Setting_330W;
					break;

				default:
					u16SBC_PHOT_OPTION0 = BQ24800_0x3C_Setting_Init;
					break;
				}
			}

			/*
			 * Setting prochot option #1
			 */
			u16SBC_PHOT_OPTION1 = u16SBC_R_PHOT_OPTION1;

			if (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
			{
				if (u8BAT1_Cell == 4)		/* 4Cell */
				{
					u16SBC_PHOT_OPTION1 = BQ24800_0x3D_Setting_4S1P;
				}

#ifndef SUP_2S_Battery
				else /* 3Cell */
				{
					u16SBC_PHOT_OPTION1 = BQ24800_0x3D_Setting_3S2P;
				}

#else
				else if (u8BAT1_Cell == 3)	/* 3Cell */
				{
					u16SBC_PHOT_OPTION1 = BQ24800_0x3D_Setting_3S2P;
				}
				else /* 2 Cell */
				{
					u16SBC_PHOT_OPTION1 = BQ24800_0x3D_Setting_2S1P;
				}

#endif
			}
			else
			{
				u16SBC_PHOT_OPTION1 = BQ24800_0x3D_Setting_Init;
			}

			/*
			 * Setting minimun system voltage
			 */
			u16SBC_MIN_SYS_VOLT = u16SBC_R_MIN_SYS_VOLT;

			if (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
			{
				if (u8BAT1_Cell == 4)		/* 4Cell */
				{
					u16SBC_MIN_SYS_VOLT = BQ24800_0x3E_Setting_4S1P;
				}

#ifndef SUP_2S_Battery
				else /* 3Cell */
				{
					u16SBC_MIN_SYS_VOLT = BQ24800_0x3E_Setting_3S2P;
				}

#else
				else if (u8BAT1_Cell == 3)	/* 3Cell */
				{
					u16SBC_MIN_SYS_VOLT = BQ24800_0x3E_Setting_3S2P;
				}
				else
				{
					u16SBC_MIN_SYS_VOLT = BQ24800_0x3E_Setting_2S1P;
				}

#endif
			}
			else
			{
				u16SBC_MIN_SYS_VOLT = BQ24800_0x3E_Setting_Init;
			}

			/*
			 * Write smart charger settings
			 */
			u8SMBus1_Flag6 |= (F_Set_Input_Curr+F_Set_Chg_Volt+F_Set_Chg_Curr+F_Set_Charge_OT0+F_Set_Charge_OT1+F_Set_Charge_OT2+F_Set_Charge_OT3);
			u8SMBus1_Flag7 |= (F_Set_Prochot_OP0+F_Set_Prochot_OP1+F_Set_Min_Sys_Volt);
			SetChargerState(SCSTEP_CHG_WR_REG_COMPLETE);
		}

		break;

	case SCSTEP_CHG_WR_REG_COMPLETE:
		if ((!u8SMBus1_Flag6) && (!u8SMBus1_Flag7))
		{
			SetChargerState(SCSTEP_CHG_RB_REG);
		}

		break;

	case SCSTEP_CHG_RB_REG:
		u8SMBus1_Flag8 |= (F_Get_Input_Curr+F_Get_Chg_Volt+F_Get_Chg_Curr+F_Get_Charge_OT0+F_Get_Charge_OT1+F_Get_Charge_OT2+F_Get_Charge_OT3);
		u8SMBus1_Flag9 |= (F_Get_Prochot_OP0+F_Get_Prochot_OP1+F_Get_Min_Sys_Volt);
		SetChargerState(SCSTEP_CHG_RB_REG_COMPLETE);
		break;

	case SCSTEP_CHG_RB_REG_COMPLETE:
		if ((!u8SMBus1_Flag8) && (!u8SMBus1_Flag9))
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
void NVDC_Ctrl(void)		// [CHECKED]
{
}

/**
 * @brief Checks and manages the NVDC (Narrow Voltage Direct Charging) disable/enable state for the charger.
 *
 * This function monitors system and battery conditions to determine whether the charger should be disabled
 * (enter NVDC mode) or re-enabled. It evaluates the adapter presence, battery relative state of charge (RSOC),
 * battery discharge rate, and system power consumption to make decisions. The function ensures that the charger
 * is disabled when battery is providing power (RSOC <= 20%, battery discharging with current <= -300mA)
 * for a sustained period, and re-enables the charger when the average system power drops below a threshold.
 *
 * Internal counters are used to debounce enable/disable actions (minimum 5 cycles required).
 * Charger configuration and state flags are updated accordingly.
 *
 * Dependencies:
 * - Uses several global variables and macros for hardware and status management.
 * - May call external functions such as bRWSMBus(), EnableConfigSmartCharger(), and SetChargerFlowState().
 */
void Check_NVDC_Disable_Charger(void)		// [CHECKED]
{
	UINT32  temp_Adapter_C;

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
	{
		if (IS_MASK_CLEAR(u8Charger_Status, NVDC_Disable_Charger))
		{
			/* check battery capacity is less than 20% and system in bybrid power mode!! */
			if ((u8BAT1_RSOC <= 20) && (u16BAT1_Rate & 0x8000) && (u16BAT1_Rate <= 0xFED4))
			{
				/*
				 * Battery provide Power ,
				 * Bat_current <= -300mA, Disable Charger and set 0x3F 0x17C0
				 */
				if (++u8NVDC_DisCharge_Time >= 5)
				{
					//SetChargerFlowState(TerminateChrg);
					SET_MASK(u8Charger_Status, NVDC_Disable_Charger);
					u8NVDC_DisCharge_Time = 0;
					/* need disable charge current first!! */
					u16SBC_Charge_Current = 0;
					bRWSMBus(Charger_SMBusCh, SMbusWW, Charger_Addr, SBC_C_CHG_I, &u16SBC_Charge_Current, 0);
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
			temp_Adapter_C = ((temp_Adapter_C * 8) / 10);

			/* check if average System power < 80% average OCP trig point power!! */
			if ((u16SYSW_Average < temp_Adapter_C) && (u8DPLX == 0))
			{
				if (++u8NVDC_EnCharger_Time >= 5)
				{
#if (BAT_CHARGER_SUPPORT)
					SetChargerFlowState(PrepareCharge);
#endif
					CLEAR_MASK(u8Charger_Status, NVDC_Disable_Charger);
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
#endif
#endif	/* end of ISL95522 */
