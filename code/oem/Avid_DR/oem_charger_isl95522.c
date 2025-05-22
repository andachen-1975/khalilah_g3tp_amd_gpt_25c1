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

#ifdef ISL95522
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

/**
 * @brief Sets the smart charger input current limits based on the detected adapter type and wattage.
 *
 * This function determines the appropriate input current limits for the charger by evaluating
 * the suitable adapter ID and the actual measured adapter wattage. It uses a switch-case structure
 * to handle different adapter types (e.g., 45W, 65W, 90W, etc.), and for each type, it checks if the
 * measured wattage is within the expected range. If not, it uses the next higher adapter wattage.
 * The function then calculates and sets the following global variables:
 *   - u32AC_Limit_Boost_On: Input current limit when boost is enabled.
 *   - u32ACLimit_BoostOff: Input current limit when boost is disabled.
 *   - u32ACLimit_S5: Input current limit in S5 (shutdown) state.
 *
 * The calculations use the measured or selected adapter wattage, a boost input current ratio,
 * and the measured barrel voltage.
 *
 * Global Variables Used:
 *   - u8SUITABLE_ADAPTER_ID: Adapter type identifier.
 *   - u16Barrel_Watt: Measured adapter wattage.
 *   - u16Barrel_Volt: Measured barrel voltage.
 *   - BOOST_INPUT_CURRENT_RATIO: Ratio used for current calculation.
 *   - u32AC_Limit_Boost_On, u32ACLimit_BoostOff, u32ACLimit_S5: Output current limits.
 *
 * Adapter type constants (e.g., ADP_BARL_45W, ADP_BARL_65W, etc.) are used to identify supported adapters.
 *
 * @note If the adapter type is not recognized, the function defaults to using 45W or 65W logic.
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

/**
 * @brief Sets the Over-Current Protection (OCP) limits for the barrel adapter.
 *
 * This function calculates and sets the high limit, low limit, and peak OCP values for the AC mode
 * based on the current barrel adapter voltage, current, and wattage. It uses a lookup table
 * (SmartAdapterTab) to determine the appropriate settings for the detected adapter type.
 * If the barrel adapter parameters are valid (non-zero voltage and current, wattage > 10),
 * the function updates the OCP limits and input current settings accordingly.
 * Otherwise, it resets all OCP and AC limit values to zero.
 *
 * The function also updates the smart adapter status and may set the AC icon state
 * (commented out in the current implementation).
 *
 * @note The calculations for OCP limits are based on adapter voltage, current, gain, and sense values,
 *       and are scaled to match hardware requirements.
 *
 * @global u16Barrel_Volt      Barrel adapter voltage (input).
 * @global u16Barrel_Curr      Barrel adapter current (input).
 * @global u16Barrel_Watt      Barrel adapter wattage (input).
 * @global u8SMART_ADAPTER_ID  Detected smart adapter ID.
 * @global SmartAdapterTab     Lookup table for adapter parameters.
 * @global u16AC_SYSI_HiLimit  Output: AC mode OCP high limit.
 * @global u16AC_SYSI_LoLimit  Output: AC mode OCP low limit.
 * @global u16AC_Ocp_Peak      Output: AC mode OCP peak value.
 * @global u16SBC_InCurr       Output: AC input current setting.
 * @global u32AC_Limit_Boost_On Output: AC limit with boost enabled.
 * @global u32ACLimit_BoostOff  Output: AC limit with boost disabled.
 * @global u32ACLimit_S5        Output: AC limit in S5 state.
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

	//if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin) && IS_MASK_CLEAR(u8BAT1_MISC,bat1_force_dischg))
	//{
	/* set AC ICON to enable */
	//	SetACOnLine();
	//}
	//else
	//{
	//	SetACOffLine();
	//	u8Adapter_Id=No_ADP;
	//	CLEAR_MASK(u8POWER_FLAG2,smart_adp_error);
	//}
#if 0

	if (u8SMART_ADAPTER_STATUS >= ADP_WMI_Light)
	{
#if (PLATFORM_ID==INTEL_PLATFORM)
		GPU_Dx_Data_Buf[F_ACDC_Index] = 0xD4;
		//gpu_set_dx_buffer();
#endif
	}
	else
	{
#if (PLATFORM_ID==INTEL_PLATFORM)
		GPU_Dx_Data_Buf[F_ACDC_Index] = 0xD1;
		//gpu_set_dx_buffer();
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

	// SMBus protocol   Addr            cmd         				Date address        	active flag     		Variable        	Hook func     	Error func
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_INPUT_CURR,	(UINT8 *) &u16SBC_Input_Current,F_Set_Input_Curr,		&u8SMBus1_Flag6,   HookWriteChgIC,	HookChgFail,	0x00	},
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_CHG_V,	(UINT8 *) &u16SBC_Charge_Voltage,  	F_Set_Chg_Volt,			&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_CHG_I,	(UINT8 *) &u16SBC_Charge_Current,  	F_Set_Chg_Curr,			&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_PHOT_DBC,	(UINT8 *) &u16SBC_Prochot_Dbc,		F_Set_Prochot_Dbc,		&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_PHOT_DUR,	(UINT8 *) &u16SBC_Prochot_Dur,		F_Set_Prochot_Dur,		&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},

	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_CTRL2,	(UINT8 *) &u16SBC_Control2,			F_Set_Opt2,				&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_CTRL1,	(UINT8 *) &u16SBC_Control1,			F_Set_Opt1,				&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_AC_LIM2,	(UINT8 *) &u16SBC_Input_Current,	F_Set_AC_LIM2,			&u8SMBus1_Flag6,   HookWriteChgIC,	HookChgFail,	0x00	},
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_AC_PHOT,	(UINT8 *) &u16SBC_AC_Prochot,		F_Set_AC_Prochot,		&u8SMBus1_Flag7,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_DC_PHOT,	(UINT8 *) &u16SBC_DC_Prochot,		F_Set_DC_Prochot,		&u8SMBus1_Flag7,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,   SBC_C_INPUT_CURR,	(UINT8 *) &u16SBC_R_Input_Current,  F_Get_Input_Curr,	&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},

	{ Cmd_ReadWord,		Charger_Addr,   SBC_C_CHG_V,	(UINT8 *) &u16SBC_R_Charge_Voltage, F_Get_Chg_Volt,			&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,   SBC_C_CHG_I,	(UINT8 *) &u16SBC_R_Charge_Current, F_Get_Chg_Curr,			&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_PHOT_DBC,	(UINT8 *) &u16SBC_R_Prochot_Dbc,	F_Get_Prochot_Dbc,		&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_PHOT_DUR,	(UINT8 *) &u16SBC_R_Prochot_Dur,	F_Get_Prochot_Dur,		&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_CTRL2,	(UINT8 *) &u16SBC_R_Control2,		F_Get_Opt2,				&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},

	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_CTRL1,	(UINT8 *) &u16SBC_R_Control1,		F_Get_Opt1,				&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,   SBC_C_AC_PHOT,	(UINT8 *) &u16SBC_R_AC_Prochot,		F_Get_AC_Prochot,		&u8SMBus1_Flag9,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,   SBC_C_DC_PHOT,	(UINT8 *) &u16SBC_R_DC_Prochot,		F_Get_DC_Prochot,		&u8SMBus1_Flag9,   Hook_Null,		HookChgFail,	0x00	},

};

/**
 * @brief Writes data to the battery charger via SMBus.
 *
 * This function sends a command and associated data to the battery charger
 * using the SMBus protocol. The data to be written is provided as a pointer
 * to a 16-bit value.
 *
 * @param bCmd The command byte to send to the charger.
 * @param wData Pointer to the 16-bit data to be written.
 * @return UINT8 Result of the SMBus write operation.
 */
UINT8 write_bat_charger(UINT8 bCmd,UINT16 * wData)
{
	return bRWSMBus(Charger_SMBusCh, SMbusWW, Charger_Addr, bCmd, (UINT8 *) wData, 0);
}

/**
 * @brief Initializes the ISL95522 charger with predefined settings.
 *
 * This function configures the charger by writing specific values to various
 * charger registers. The settings include T1 and T2 durations, Prochot debounce
 * and duration, charger control registers, minimum charge voltage, and AC/DC
 * Prochot thresholds. The values written are defined by macros or variables
 * corresponding to each register's configuration.
 *
 * The smbus center not workable, use direct smbus access in each step.
 *
 * Registers configured:
 * - 0x37: T1 Duration
 * - 0x38: T2 Duration
 * - 0x39: Prochot Debounce
 * - 0x3A: Prochot Duration
 * - 0x3C: Charger Control 2
 * - 0x3D: Charger Control 1
 * - 0x3E: Minimum Charge Voltage
 * - 0x47: AC Prochot
 * - 0x48: DC Prochot
 *
 * The function uses the write_bat_charger() helper to write each setting.
 */
void InitCharger(void)
{
	/*
	 * set 0x37 T1 Duration
	 */
	u16SBC_T1 = ISL95522_0x37_Setting;
	write_bat_charger(SBC_C_T1, &u16SBC_T1);
	/*
	 * set 0x38 T2 Duration
	 */
	u16SBC_T2 = ISL95522_0x38_Setting;
	write_bat_charger(SBC_C_T2, &u16SBC_T2);
	/*
	 * set 0x39 Prochot Debounce
	 */
	u16SBC_Prochot_Dbc = ISL95522_0x39_Setting_AC;
	write_bat_charger(SBC_C_PHOT_DBC, &u16SBC_Prochot_Dbc);
	/*
	 * set 0x39 Prochot Duration
	 */
	u16SBC_Prochot_Dur = ISL95522_0x3A_Setting;
	write_bat_charger(SBC_C_PHOT_DUR, &u16SBC_Prochot_Dur);
	/*
	 * set 0x3C Charger Control2
	 */
	u16SBC_Control2 = ISL95522_0x3C_Setting;
	write_bat_charger(SBC_C_CTRL2, &u16SBC_Control2);
	/*
	 * set 0x3D Charger Control1
	 */
	u16SBC_Control1 = ISL95522_0x3D_Setting_ACS5;
	write_bat_charger(SBC_C_CTRL1, &u16SBC_Control1);
	/*
	 * set 0x3E MinChargeVoltage
	 */
	u16SBC_Min_Chg_Voltage = ISL95522_0x3E_Setting;
	write_bat_charger(SBC_C_MIN_CHG_V, &u16SBC_Min_Chg_Voltage);
	/*
	 * set 0x47 AC Prochot
	 */
	u16SBC_AC_Prochot = ISL95522_0x47_Setting_230W;
	write_bat_charger(SBC_C_AC_PHOT, &u16SBC_AC_Prochot);
	/*
	 * set 0x48 DC Prochot
	 */
	u16SBC_DC_Prochot = ISL95522_0x48_Setting;
	write_bat_charger(SBC_C_DC_PHOT, &u16SBC_DC_Prochot);
}

/**
 * @brief Attempts to set the charger and manages retry logic.
 *
 * Increments the retry counter for setting the charger. If the retry count
 * reaches or exceeds the predefined failure threshold (`SCStep_FailCounter`),
 * sets the charger step to failure state (`SCSTEP_FAIL`) and returns a timeout indicator.
 *
 * @return UINT8 Returns 0x01 if the retry limit is reached (timeout), otherwise 0x00.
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
 * This function initiates the configuration of the smart charger by:
 * - Optionally sending a debug message if UART debugging is enabled.
 * - Setting the charger state to read the register.
 * - Resetting the SBC read/write timer.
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
 * @brief Controls the smart charger operation and state transitions.
 *
 * This function manages the charger state machine, handling the reading and writing of charger registers,
 * setting input current, prochot debounce/duration, control registers, and prochot thresholds based on
 * system and adapter status. It also manages hybrid power boost, learn mode, and charging enable/disable
 * according to battery and power conditions.
 *
 * State machine steps:
 * - SCSTEP_CHG_RD_REG: Reads charger registers and sets flags to initiate register write if conditions are met.
 * - SCSTEP_CHG_WR_REG: Writes charger settings based on system state, battery status, adapter type, and power source.
 *   - Sets input current, prochot debounce/duration, control registers, and AC/DC prochot thresholds.
 *   - Handles hybrid power boost, learn mode, and charging enable/disable.
 *   - Sets appropriate flags to trigger SMBus write operations.
 * - SCSTEP_CHG_WR_REG_COMPLETE: Waits for SMBus write operations to complete, then transitions to idle.
 * - SCSTEP_IDLE: Idle state, no operation.
 * - SCSTEP_FAIL: Error state, no operation.
 *
 * The function uses various macros and global variables to determine the current system, battery, and adapter status.
 * It ensures that the charger operates safely and efficiently under different power scenarios (AC, DC, battery, hybrid).
 *
 * @note This function should be called periodically to ensure proper charger management.
 */
void ChargerMethod(void)		// NEED TO CHECK
{
	UINT32 LTemp = 0;

	switch (u8SBC_Set_Step)
	{
	case SCSTEP_CHG_RD_REG :
		if (IS_MASK_CLEAR(u8BAT1_MISC3,bat1_shipmode))
		{
			u8SMBus1_Flag8 |= (F_Get_Input_Curr+F_Get_Chg_Volt+F_Get_Chg_Curr+F_Get_Prochot_Dbc+F_Get_Prochot_Dur+F_Get_Opt2+F_Get_Opt1);
			u8SMBus1_Flag9 |= (F_Get_AC_Prochot+F_Get_DC_Prochot);
			SetChargerState(SCSTEP_CHG_WR_REG);
		}

		break;

	case SCSTEP_CHG_WR_REG:
		if ((!u8SMBus1_Flag8) && (!u8SMBus1_Flag9))
		{
			/*
			 * Setting smart charger input current
			 */
			if ((IS_MASK_SET(u8BAT1_MISC3,bat1_valid)) &&
					(u8BAT1_RSOC > Hybrid_boot_on_RSOC) &&
					(u16BAT1_Temp <= T_SMB_60) &&
					(IS_MASK_SET(u8POWER_FLAG1,adapter_in)) &&
					(u8SMART_ADAPTER_STATUS == 0x01))
			{
				/* Enable hybrid power boost */
				CLEAR_MASK(u8SYSTEM_STATUS,HybridBoostOff);
				u16SBC_InCurr = u32AC_Limit_Boost_On;
			}
			else if ((IS_MASK_CLEAR(u8BAT1_MISC3,bat1_valid)) ||
					 (u8BAT1_RSOC <= Hybrid_boot_off_RSOC) ||
					 (u16BAT1_Temp > T_SMB_60) ||
					 (u8SMART_ADAPTER_STATUS != 0x01) ||
					 (IS_MASK_CLEAR(u8POWER_FLAG1,adapter_in)))
			{
				/* Disable hybrid power boost */
				SET_MASK(u8SYSTEM_STATUS,HybridBoostOff);
				u16SBC_InCurr = u32ACLimit_BoostOff;
			}

			if (SystemIsS5 || SystemIsDS5 || SystemIsS3)
			{
				/* if system is in S4/S5 then total power add 5W~~ */
				u16SBC_InCurr = u32ACLimit_S5;
			}

			if (u16SBC_InCurr == 0)
			{
				u16SBC_Input_Current = 0x0A00;
			}
			else
			{
				LTemp = u16SBC_InCurr;
				u16SBC_Input_Current = (UINT16)SBC_InputCurrent(LTemp);
			}

			if (Read_ACIN() && (Read_BAT1_In()))		// AC only
			{
				if (IS_MASK_CLEAR(u8PD_Source_Port, source_barrel))		// source is PD
				{
					u16SBC_Input_Current = ISL95522_TYPEC_Only0x3F_Setting;
				}
				else 													// Barrel adapter
				{
					switch (u8SMART_ADAPTER_ID & 0xF)
					{
					case ADP_BARL_45W:
						u16SBC_Input_Current = ISL95522_Barrel45w_Only0x3F_Setting;
						break;

					case ADP_BARL_65W:
						u16SBC_Input_Current = ISL95522_Barrel65w_Only0x3F_Setting;
						break;

					case ADP_BARL_90W:
					case ADP_BARL_120W:
					case ADP_BARL_135W:
					case ADP_BARL_150W:
					case ADP_BARL_180W:
					case ADP_BARL_200W:
					case ADP_BARL_230W:
					case ADP_BARL_280W:
					case ADP_BARL_330W:
						u16SBC_Input_Current = ISL95522_Barrel90w_Only0x3F_Setting;
						break;

					default:
						u16SBC_Input_Current = ISL95522_Barrel65w_Only0x3F_Setting;
						break;
					}
				}
			}

			/*
			 * Setting smart charger prochot debounce
			 */
			u16SBC_Prochot_Dbc = u16SBC_R_Prochot_Dbc;
			/*
			 * Setting smart charger prochot duration
			 */
			u16SBC_Prochot_Dur = u16SBC_R_Prochot_Dur;
			/*
			 * Setting smart charger control 2
			*/
			u16SBC_Control2 = u16SBC_R_Control2;
			/*
			 * Setting smart charger control 1
			 */
			//u16SBC_Control1 = u16SBC_R_Control1;
#if 1
			u16SBC_Control1 = ISL95522_0x3D_Setting_AC_DCS0;

			if (Read_ACIN() && (!Read_BAT1_In()))			// AC and BATT in
			{
				// if both AC and Batt plug in !!
				if (SystemIsS5)
				{
					u16SBC_Control1 = ISL95522_0x3D_Setting_AC_DCS5;
				}
				else
				{
					u16SBC_Control1 = ISL95522_0x3D_Setting_AC_DCS0;
				}
			}
			else if (Read_ACIN() && (Read_BAT1_In()))		// AC only
			{
				if (SystemIsS5)
				{
					u16SBC_Control1 = ISL95522_0x3D_Setting_ACS5;
				}
				else
				{
					u16SBC_Control1 = ISL95522_0x3D_Setting_ACS0;
				}
			}
			else if ((!Read_ACIN()) && (!Read_BAT1_In()))	// DC only
			{
				if (SystemIsS5)
				{
					u16SBC_Control1 = ISL95522_0x3D_Setting_DCS5;
				}
				else
				{
					u16SBC_Control1 = ISL95522_0x3D_Setting_DCS0;
				}
			}
			else
			{
				if (SystemIsS5)
				{
					u16SBC_Control1 = ISL95522_0x3D_Setting_DCS5;
				}
				else
				{
					u16SBC_Control1 = ISL95522_0x3D_Setting_DCS0;
				}
			}

			//if ((IS_MASK_SET(POWER_FLAG1, adapter_pin))&&(IS_MASK_SET(u8BAT1_MISC, bat1_force_dischg)||IS_MASK_SET(PeakShiftState, DisableAdapter)))
			if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin) &&
					(IS_MASK_SET(u8BAT1_MISC,bat1_force_dischg) || IS_MASK_SET(u8PsTime_Status,PS_DisableAdapter)))
			{
				u16SBC_Control1 |= (BIT1);					// Learn Mode (BIT1)
			}
			else
			{
				u16SBC_Control1 &= ~(BIT1);					// Learn Mode (BIT1)
			}

			// check charge bit
			//if (IS_MASK_SET(MCHARGE_STATUS, bat_InCharge))
			if (IS_MASK_SET(u8BAT1_CHARGE_STATUS,bat_incharge))
			{
				u16SBC_Control1 |= (BIT12); 				// Enable Charging (BIT12)
			}
			else
			{
				u16SBC_Control1 &= ~(BIT12);				// Enable Charging (BIT12)
			}

			// Check hybrid power boost bit
			//if (IS_MASK_CLEAR(SystemStatus, HybridBoostOff))
			if (IS_MASK_CLEAR(u8SYSTEM_STATUS,HybridBoostOff))
			{
				// Enable hybrid power boost bit
				u16SBC_Control1 &= ~(BIT10);				// Turbo/Boost Mode (BIT10)
			}
			else
			{
				// Disable hybrid power boost bit
				u16SBC_Control1 |= (BIT10); 				// Turbo/Boost Mode (BIT10)
			}

#endif
			/*
			 * Setting smart charger AC prochot
			*/
			u16SBC_AC_Prochot = u16SBC_R_AC_Prochot;
#if 1 // Chris check

			if (IS_MASK_CLEAR(u8PD_Source_Port, source_barrel))		// source is PD
			{
				if (u16PD_SysWatt >= (90*2))			// pd adapter over 90w
				{
					u16SBC_AC_Prochot = ISL95522_0x47_TypeCSetting_90W;
				}
				else if (u16PD_SysWatt >= (70*2))
				{
					u16SBC_AC_Prochot = ISL95522_0x47_TypeCSetting_Dock_65W;
				}
				else if (u16PD_SysWatt >= (65*2))	// pd adapter over 65w
				{
					u16SBC_AC_Prochot = ISL95522_0x47_TypeCSetting_65W;
				}
				else if (u16PD_SysWatt >= (45*2))									// pd adapter small than 65w
				{
					if (u16PD_SysCurrent > 225) //for 2.25A aboved
					{
						u16SBC_AC_Prochot = ISL95522_0x47_TypeCSetting_45W;
					}
					else
					{
						u16SBC_AC_Prochot = ISL95522_0x47_TypeCSetting_Dock_45W;
					}
				}
			}
			else 													// Barrel adapter
#endif
			{
				switch (u8SMART_ADAPTER_ID & 0xF)
				{
				case ADP_BARL_45W:
					u16SBC_AC_Prochot = ISL95522_0x47_Setting_45W;
					break;

				case ADP_BARL_65W:
					u16SBC_AC_Prochot = ISL95522_0x47_Setting_65W;
					break;

				case ADP_BARL_90W:
					u16SBC_AC_Prochot = ISL95522_0x47_Setting_90W;
					break;

				case ADP_BARL_120W:
				case ADP_BARL_135W:
				case ADP_BARL_150W:
				case ADP_BARL_180W:
				case ADP_BARL_200W:
				case ADP_BARL_230W:
				case ADP_BARL_280W:
				case ADP_BARL_330W:
					u16SBC_AC_Prochot = ISL95522_0x47_Setting_90W;
					break;

				default:
					u16SBC_AC_Prochot = ISL95522_0x47_Setting_Default;
					break;
				}
			}

			/*
			 * Setting smart charger DC prochot
			 */
			u16SBC_DC_Prochot = u16SBC_R_DC_Prochot;
			/*
			 * Write smart charger settings
			 */
			u8SMBus1_Flag6|=(F_Set_Input_Curr+F_Set_Chg_Volt+F_Set_Chg_Curr+F_Set_Prochot_Dbc+F_Set_Prochot_Dur+F_Set_Opt2+F_Set_Opt1+F_Set_AC_LIM2);
			u8SMBus1_Flag7|=(F_Set_AC_Prochot+F_Set_DC_Prochot);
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
