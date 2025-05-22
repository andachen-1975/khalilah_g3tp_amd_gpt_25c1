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

#ifdef ISL9238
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
 * This function determines the appropriate input current settings for the smart charger
 * by evaluating the type and actual wattage of the connected barrel adapter. It uses a
 * switch-case structure to handle different adapter types (e.g., 45W, 65W, 90W, etc.).
 * For each adapter type, it checks if the actual adapter wattage is within the expected
 * range and calculates the input current limits accordingly. The calculated limits include:
 *   - u32AC_Limit_Boost_On: Input current limit when boost is enabled.
 *   - u32ACLimit_BoostOff: Input current limit when boost is disabled.
 *   - u32ACLimit_S5: Input current limit for S5 (shutdown) state.
 *
 * The calculations use the adapter wattage, voltage, and a boost input current ratio.
 * If the actual adapter wattage exceeds the expected range for the detected type,
 * the function uses the next higher adapter wattage for calculations.
 *
 * Special handling is applied for the 120W adapter type, where the calculated current
 * limits are halved when within the expected wattage range.
 *
 * Global variables used:
 *   - u16Barrel_Volt: Actual barrel adapter voltage.
 *   - u16Barrel_Watt: Actual barrel adapter wattage.
 *   - u8SUITABLE_ADAPTER_ID: Detected suitable adapter type.
 *   - BOOST_INPUT_CURRENT_RATIO: Ratio used for current calculation.
 *   - u32AC_Limit_Boost_On, u32ACLimit_BoostOff, u32ACLimit_S5: Output current limits.
 *
 * Adapter type constants:
 *   - ADP_BARL_45W, ADP_BARL_65W, ADP_BARL_90W, ADP_BARL_120W, ADP_BARL_135W,
 *     ADP_BARL_150W, ADP_BARL_180W, ADP_BARL_200W, ADP_BARL_230W, ADP_BARL_280W, ADP_BARL_330W
 *
 * @note If the adapter type is not recognized, the function defaults to 45W or 65W logic.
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
			u32AC_Limit_Boost_On = ((((Barrel_Adapter_W)*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V)/2);
			u32ACLimit_BoostOff = (((Barrel_Adapter_W*BOOST_INPUT_CURRENT_RATIO)/Barrel_Adapter_V)/2);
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
 * @brief Sets the Over Current Protection (OCP) limits for the barrel adapter.
 *
 * This function calculates and sets the high and low OCP limits, as well as the OCP peak value,
 * for the AC adapter based on the detected barrel adapter voltage, current, and power.
 * It uses the SmartAdapterTab to determine the appropriate settings for the current adapter.
 * If the adapter is not present or the measured values are invalid, all OCP-related limits are reset to zero.
 * The function also updates the AC online/offline status and handles the smart adapter status for GPU communication.
 *
 * Preconditions:
 * - The variables u16Barrel_Volt, u16Barrel_Curr, and u16Barrel_Watt must be set with valid measurements.
 * - SmartAdapterTab must be properly initialized.
 *
 * Side Effects:
 * - Updates global variables: u16AC_SYSI_HiLimit, u16AC_SYSI_LoLimit, u16AC_Ocp_Peak,
 *   u32AC_Limit_Boost_On, u32ACLimit_BoostOff, u32ACLimit_S5, u8SMART_ADAPTER_STATUS,
 *   u8Adapter_Id, and GPU_Dx_Data_Buf (on INTEL_PLATFORM).
 * - Calls SmartChargerInputCurrentSetting(), SetACOnLine(), SetACOffLine().
 *
 * Notes:
 * - The calculation formulas are based on hardware-specific gain and sense values.
 * - Handles both AC adapter detection and GPU status signaling (for Intel platforms).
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

	// SMBus protocol   Addr            cmd         		Date address        				active flag     	Variable        	Hook func       Error func
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_INPUT_CURR,	(UINT8 *) &u16SBC_Input_Current,  	F_Set_Input_Curr,	&u8SMBus1_Flag6,   HookWriteChgIC,	HookChgFail,	0x00	},
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_CHG_V,	(UINT8 *) &u16SBC_Charge_Voltage,  	F_Set_Chg_Volt,		&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_CHG_I,	(UINT8 *) &u16SBC_Charge_Current,  	F_Set_Chg_Curr,		&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_CTRL0,	(UINT8 *) &u16SBC_Control0,			F_Set_Opt0,			&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_CTRL2,	(UINT8 *) &u16SBC_Control2,			F_Set_Opt2,			&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_CTRL1,	(UINT8 *) &u16SBC_Control1,			F_Set_Opt1,			&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_AC_PHOT,	(UINT8 *) &u16SBC_AC_Prochot,		F_Set_AC_Prochot,	&u8SMBus1_Flag7,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_DC_PHOT,	(UINT8 *) &u16SBC_DC_Prochot,		F_Set_DC_Prochot,	&u8SMBus1_Flag7,   Hook_Null,		HookChgFail,	0x00	},

	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_MIN_CHG_V,(UINT8 *) &u16SBC_Min_Chg_Volt,		F_Set_Min_Sys_Volt,	&u8SMBus1_Flag7,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_CTRL3,	(UINT8 *) &u16SBC_Control3,			F_Set_Opt3,			&u8SMBus1_Flag7,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_CTRL4,	(UINT8 *) &u16SBC_Control4,			F_Set_Opt4,			&u8SMBus1_Flag7,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_CTRL7,	(UINT8 *) &u16SBC_Control7,			F_Set_Opt7,			&u8SMBus1_Flag7,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_ACOK_Ref,	(UINT8 *) &u16SBC_ACOK,				F_Set_ACok,			&u8SMBus1_Flag7,   Hook_Null,		HookChgFail,	0x00	},

	{ Cmd_ReadWord,		Charger_Addr,   SBC_C_INPUT_CURR,	(UINT8 *) &u16SBC_R_Input_Current,  F_Get_Input_Curr,	&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,   SBC_C_CHG_V,	(UINT8 *) &u16SBC_R_Charge_Voltage, F_Get_Chg_Volt,		&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,   SBC_C_CHG_I,	(UINT8 *) &u16SBC_R_Charge_Current, F_Get_Chg_Curr,		&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_CTRL0,	(UINT8 *) &u16SBC_R_Control0,		F_Get_Opt0,			&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_CTRL2,	(UINT8 *) &u16SBC_R_Control2,		F_Get_Opt2,			&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_CTRL1,	(UINT8 *) &u16SBC_R_Control1,		F_Get_Opt1,			&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,   SBC_C_AC_PHOT,	(UINT8 *) &u16SBC_R_AC_Prochot,		F_Get_AC_Prochot,	&u8SMBus1_Flag9,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,   SBC_C_DC_PHOT,	(UINT8 *) &u16SBC_R_DC_Prochot,		F_Get_DC_Prochot,	&u8SMBus1_Flag9,   Hook_Null,		HookChgFail,	0x00	},

	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_MIN_CHG_V,(UINT8 *) &u16SBC_R_Min_Chg_Volt,	F_Get_Min_Sys_Volt,	&u8SMBus1_Flag9,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_CTRL3,	(UINT8 *) &u16SBC_R_Control3,		F_Get_Opt3,			&u8SMBus1_Flag9,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_CTRL4,	(UINT8 *) &u16SBC_R_Control4,		F_Get_Opt4,			&u8SMBus1_Flag9,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,    	Charger_Addr,   SBC_C_CTRL7,	(UINT8 *) &u16SBC_R_Control7,		F_Get_Opt7,			&u8SMBus1_Flag9,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,    	Charger_Addr,   SBC_C_ACOK_Ref,	(UINT8 *) &u16SBC_R_ACOK,			F_Get_ACok,			&u8SMBus1_Flag9,   Hook_Null,		HookChgFail,	0x00	},

};


/**
 * @brief Writes data to the battery charger via SMBus.
 *
 * This function sends a write command to the battery charger using the SMBus protocol.
 *
 * @param bcmd   The command byte to send to the charger.
 * @param wdata  Pointer to the data to be written (16-bit value).
 *
 * @return Returns the result of the SMBus write operation.
 */
uint8 write_bat_charger(uint8 bcmd,uint16 * wdata)
{
	return brwsmbus(charger_smbusch, smbusww, charger_addr, bcmd, (uint8 *) wdata, 0);
}


/**
 * @brief Initializes the ISL9238 charger IC with predefined configuration settings.
 *
 * This function configures various control and information registers of the ISL9238 charger
 * by writing predefined values to each register. The configuration includes charger control,
 * information, AC/DC Prochot, ACOK reference, minimum charge voltage, and charge voltage settings.
 * Some settings are conditional based on battery voltage or compile-time flags.
 *
 * The smbus center not workable, use direct smbus access in each step.
 *
 * Register configuration steps:
 * - 0x39: Charger Control0
 * - 0x3A: Information Register
 * - 0x3C: Charger Control1
 * - 0x3D: Charger Control2
 * - 0x4C: Charger Control3
 * - 0x4E: Charger Control4
 * - 0x38: Charger Control7
 * - 0x40: ACOK Reference (if SUP_WA_ACOK_Ref is defined)
 * - 0x3E: Minimum Charge Voltage
 * - 0x47: AC Prochot
 * - 0x48: DC Prochot (value depends on battery voltage: 4-cell or 3-cell)
 *
 * After configuration, the charge voltage is initialized.
 *
 * @note The function assumes that all required global variables and macros are defined and
 *       that the write_bat_charger function is available for register writes.
 */
void InitCharger(void)
{
	/*
	 * set 0x39 Charger Control0
	 */
	u16SBC_Control0 = ISL9238_0x39_Setting;
	write_bat_charger(SBC_C_CTRL0, &u16SBC_Control0);
	/*
	 * set 0x3A Information Register
	 */
	u16SBC_Info_Reg = ISL9238_0x3A_Setting;
	write_bat_charger(SBC_C_INFO1, &u16SBC_Info_Reg);
	/*
	 * set 0x3C Charger Control1
	 */
	u16SBC_Control1 = ISL9238_0x3C_Setting_AC;
	write_bat_charger(SBC_C_CTRL1, &u16SBC_Control1);
	/*
	 * set 0x3D Charger Control2
	 */
	u16SBC_Control2 = ISL9238_0x3D_Setting_DC;
	write_bat_charger(SBC_C_CTRL2, &u16SBC_Control2);
	/*
	 * set 0x4C Charger Control3
	 */
	u16SBC_Control3 = ISL9238_0x4C_Setting_DC;
	write_bat_charger(SBC_C_CTRL3, &u16SBC_Control3);
	/*
	 * set 0x4E Charger Control4
	 */
	u16SBC_Control4 = ISL9238_0x4E_Setting_DC;
	write_bat_charger(SBC_C_CTRL4, &u16SBC_Control4);
	/*
	 * set 0x38 Charger Control7
	 */
	u16SBC_Control7 = ISL9238_0x38_Setting_DC;
	write_bat_charger(SBC_C_CTRL7, &u16SBC_Control7);
	/*
	 * set 0x40 ACOK Reference
	 */
#ifdef SUP_WA_ACOK_Ref
	u16SBC_ACOK = ISL9238_0x40_20V;
	write_bat_charger(SBC_C_ACOK_Ref, &u16SBC_ACOK);
#endif
	/*
	 * set 0x3E MinChargeVoltage
	 */
	u16SBC_Min_Chg_Volt = ISL9238_0x3E_Setting_3Cell;
	write_bat_charger(SBC_C_MIN_CHG_V, &u16SBC_Min_Chg_Volt);
	/*
	 * set 0x47 AC Prochot
	 */
	u16SBC_AC_Prochot = ISL9238_0x47_Setting_100W;
	write_bat_charger(SBC_C_AC_PHOT, &u16SBC_AC_Prochot);

	/*
	 * set 0x48 DC Prochot
	 */
	if (u16BAT1_DVOLT >= 15400)		/* 4Cell */
	{
		u16SBC_DC_Prochot = ISL9238_0x48_Setting_4S1P;
	}
	else							/* 3Cell */
	{
		u16SBC_DC_Prochot = ISL9238_0x48_Setting_3S2P;
	}

	write_bat_charger(SBC_C_DC_PHOT, &u16SBC_DC_Prochot);
	// Init CV
	u16SBC_Charge_Voltage = VOLT_WUCHG_4S;
}

/**
 * @brief Attempts to set the charger and manages retry logic.
 *
 * Increments the retry counter for setting the charger. If the retry count
 * reaches or exceeds the failure threshold (`SCStep_FailCounter`), sets the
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
 * This function initiates the configuration of the smart charger by:
 * - Optionally sending a debug message if UART debugging is enabled.
 * - Setting the charger state to read the register.
 * - Resetting the smart battery charger read/write timer.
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
	u16SBC_Charge_Voltage = VOLT_WUCHG;
#endif
	EnableConfigSmartCharger();
}

/**
 * @brief Handles the smart charger control logic for ISL9238.
 *
 * This function manages the charger state machine and configures various charger parameters
 * based on system state, battery status, adapter presence, and other conditions.
 * It performs the following main tasks:
 *   - Reads charger registers and sets flags to request data from the SMBus.
 *   - Determines and sets the appropriate input current limit, hybrid power boost, and learn mode
 *     based on battery validity, temperature, adapter status, and system power state (S3/S5/DS5).
 *   - Configures charger control registers for AC/DC operation, minimum charge voltage, and prochot
 *     (processor hot) thresholds depending on the power source and battery cell count.
 *   - Handles special cases for learn mode and hybrid boost based on various feature flags.
 *   - Sets up SMBus flags to trigger writing of new charger settings.
 *   - Advances the charger state machine through read, write, and idle states.
 *
 * The function uses several feature flags and conditional compilation options to support
 * different hardware configurations and workarounds.
 *
 * @note This function relies on many global variables, macros, and hardware-specific constants.
 *       It is intended for use in embedded firmware for systems using the ISL9238 charger IC.
 */
void ChargerMethod(void)		// NEED TO CHECK
{
	UINT32 LTemp = 0;

	switch (u8SBC_Set_Step)
	{
	case SCSTEP_CHG_RD_REG :
		if (IS_MASK_CLEAR(u8BAT1_MISC3,bat1_shipmode))
		{
			u8SMBus1_Flag8 |= (F_Get_Input_Curr+F_Get_Chg_Volt+F_Get_Chg_Curr+F_Get_Opt0+F_Get_Opt2+F_Get_Opt1);
			u8SMBus1_Flag9 |= (F_Get_AC_Prochot+F_Get_DC_Prochot+F_Get_Opt3+F_Get_Opt4+F_Get_Opt7+F_Get_Min_Sys_Volt+F_Get_ACok);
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
				u16SBC_Input_Current = 0x9C4;//0x0A00;
			}
			else
			{
				LTemp = u16SBC_InCurr;
				u16SBC_Input_Current = (UINT16)SBC_InputCurrent(LTemp);
			}

			/*
			 * Setting smart charger prochot debounce
			 */
			//u16SBC_Prochot_Dbc = ISL9238_0x3A_Setting;
			/*
			 * Setting smart charger prochot duration
			 */
			//u16SBC_Prochot_Dur = ISL9238_0x3B_Setting;
#if 1
#ifdef SUP_WA_ACOK_Ref

			if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
			{
				if (u16PD_SysVoltage > 0x012C) // 0x012C = 300*50mV = 15000mV
				{
					// VBUS = 20V
					u16SBC_ACOK = ISL9238_0x40_20V;	// 17.4V
				}
				else if (u16PD_SysVoltage > 0x00F0) // 0x00F0 = 240*50mV = 12000mV
				{
					// VBUS = 15V
					u16SBC_ACOK = ISL9238_0x40_15V;	// 13V
				}
				else if (u16PD_SysVoltage > 0x00B4) // 0x00B4 = 180*50mV = 9000mV
				{
					// VBUS = 12V
					u16SBC_ACOK = ISL9238_0x40_12V;	// 10.44V
				}
				else if (u16PD_SysVoltage > 0x0064) // 0x0064 = 100*50mV = 5000mV
				{
					// VBUS = 9V
					u16SBC_ACOK = ISL9238_0x40_9V;	// 7.83V
				}
				else
				{
					// VBUS = 5V
					u16SBC_ACOK = ISL9238_0x40_5V;	// 4.35V
				}
			}
			else
			{
				u16SBC_ACOK = ISL9238_0x40_def;	// 17.4V
			}

#endif // (SUP_WA_ACOK_Ref)

			if (Read_ACIN() && (!Read_BAT1_In()))			// AC and BATT in
			{
				// if both AC and Batt plug in !!
				if (SystemIsS5)
				{
					//u16SBC_ACOK = ISL9241_0x40_Setting_AC;
					u16SBC_Control1 = ISL9238_0x3C_Setting_AC_DC_S5;
					u16SBC_Control2 = ISL9238_0x3D_Setting_AC_DC;
					u16SBC_Control3 = ISL9238_0x4C_Setting_AC_DC;
					u16SBC_Control4 = ISL9238_0x4E_Setting_AC_DC;
					u16SBC_Control7 = ISL9238_0x38_Setting_AC_DC;

					if (u16BAT1_DVOLT >= 15400)		/* 4Cell */
					{
						u16SBC_Min_Chg_Volt = ISL9238_0x3E_Setting_4Cell;
					}
					else							/* 3Cell */
					{
						u16SBC_Min_Chg_Volt = ISL9238_0x3E_Setting_3Cell;
					}
				}
				else
				{
					//u16SBC_ACOK = ISL9241_0x40_Setting_AC;
					u16SBC_Control1 = ISL9238_0x3C_Setting_AC_DC;
					u16SBC_Control2 = ISL9238_0x3D_Setting_AC_DC;
					u16SBC_Control3 = ISL9238_0x4C_Setting_AC_DC;
					u16SBC_Control4 = ISL9238_0x4E_Setting_AC_DC;
					u16SBC_Control7 = ISL9238_0x38_Setting_AC_DC;

					if (u16BAT1_DVOLT >= 15400)		/* 4Cell */
					{
						u16SBC_Min_Chg_Volt = ISL9238_0x3E_Setting_4Cell;
					}
					else							/* 3Cell */
					{
						u16SBC_Min_Chg_Volt = ISL9238_0x3E_Setting_3Cell;
					}
				}
			}
			else if (Read_ACIN() && (Read_BAT1_In()))		// AC only
			{
				if (SystemIsS5)
				{
					//u16SBC_ACOK = ISL9238_0x40_Setting_AC;
					u16SBC_Control1 = ISL9238_0x3C_Setting_AC;
					u16SBC_Control2 = ISL9238_0x3D_Setting_AC;
					u16SBC_Control3 = ISL9238_0x4C_Setting_AC;
					u16SBC_Control4 = ISL9238_0x4E_Setting_AC;
					u16SBC_Control7 = ISL9238_0x38_Setting_AC;

					if (u16BAT1_DVOLT >= 15400)		/* 4Cell */
					{
						u16SBC_Min_Chg_Volt = ISL9238_0x3E_Setting_4Cell;
					}
					else							/* 3Cell */
					{
						u16SBC_Min_Chg_Volt = ISL9238_0x3E_Setting_3Cell;
					}
				}
				else
				{
					//u16SBC_ACOK = ISL9238_0x40_Setting_AC;
					u16SBC_Control1 = ISL9238_0x3C_Setting_AC;
					u16SBC_Control2 = ISL9238_0x3D_Setting_AC;
					u16SBC_Control3 = ISL9238_0x4C_Setting_AC;
					u16SBC_Control4 = ISL9238_0x4E_Setting_AC;
					u16SBC_Control7 = ISL9238_0x38_Setting_AC;

					if (u16BAT1_DVOLT >= 15400)		/* 4Cell */
					{
						u16SBC_Min_Chg_Volt = ISL9238_0x3E_Setting_4Cell;
					}
					else							/* 3Cell */
					{
						u16SBC_Min_Chg_Volt = ISL9238_0x3E_Setting_3Cell;
					}
				}
			}
			else if ((!Read_ACIN()) && (!Read_BAT1_In()))	// DC only
			{
				if (SystemIsS5)
				{
					//u16SBC_ACOK = ISL9238_0x40_Setting_AC;
					u16SBC_Control1 = ISL9238_0x3C_Setting_DC_S5;
					u16SBC_Control2 = ISL9238_0x3D_Setting_DC;
					u16SBC_Control3 = ISL9238_0x4C_Setting_DC;
					u16SBC_Control4 = ISL9238_0x4E_Setting_DC;
					u16SBC_Control7 = ISL9238_0x38_Setting_DC;

					if (u16BAT1_DVOLT >= 15400)		/* 4Cell */
					{
						u16SBC_DC_Prochot = ISL9238_0x48_Setting_4S1P;
						u16SBC_Min_Chg_Volt = ISL9238_0x3E_Setting_4Cell;
					}
					else							/* 3Cell */
					{
						u16SBC_DC_Prochot = ISL9238_0x48_Setting_3S2P;
						u16SBC_Min_Chg_Volt = ISL9238_0x3E_Setting_3Cell;
					}
				}
				else
				{
					//u16SBC_ACOK = ISL9238_0x40_Setting_AC;
					u16SBC_Control1 = ISL9238_0x3C_Setting_DC;
					u16SBC_Control2 = ISL9238_0x3D_Setting_DC;
					u16SBC_Control3 = ISL9238_0x4C_Setting_DC;
					u16SBC_Control4 = ISL9238_0x4E_Setting_DC;
					u16SBC_Control7 = ISL9238_0x38_Setting_DC;

					if (u16BAT1_DVOLT >= 15400)		/* 4Cell */
					{
						u16SBC_DC_Prochot = ISL9238_0x48_Setting_4S1P;
						u16SBC_Min_Chg_Volt = ISL9238_0x3E_Setting_4Cell;
					}
					else							/* 3Cell */
					{
						u16SBC_DC_Prochot = ISL9238_0x48_Setting_3S2P;
						u16SBC_Min_Chg_Volt = ISL9238_0x3E_Setting_3Cell;
					}
				}
			}
			else
			{
				if (SystemIsS5)
				{
					//u16SBC_ACOK = ISL9238_0x40_Setting_AC;
					u16SBC_Control1 = ISL9238_0x3C_Setting_DC_S5;
					u16SBC_Control2 = ISL9238_0x3D_Setting_DC;
					u16SBC_Control3 = ISL9238_0x4C_Setting_DC;
					u16SBC_Control4 = ISL9238_0x4E_Setting_DC;
					u16SBC_Control7 = ISL9238_0x38_Setting_DC;

					if (u16BAT1_DVOLT >= 15400)		/* 4Cell */
					{
						u16SBC_DC_Prochot = ISL9238_0x48_Setting_4S1P;
						u16SBC_Min_Chg_Volt = ISL9238_0x3E_Setting_4Cell;
					}
					else							/* 3Cell */
					{
						u16SBC_DC_Prochot = ISL9238_0x48_Setting_3S2P;
						u16SBC_Min_Chg_Volt = ISL9238_0x3E_Setting_3Cell;
					}
				}
				else
				{
					//u16SBC_ACOK = ISL9238_0x40_Setting_AC;
					u16SBC_Control1 = ISL9238_0x3C_Setting_DC;
					u16SBC_Control2 = ISL9238_0x3D_Setting_DC;
					u16SBC_Control3 = ISL9238_0x4C_Setting_DC;
					u16SBC_Control4 = ISL9238_0x4E_Setting_DC;
					u16SBC_Control7 = ISL9238_0x38_Setting_DC;

					if (u16BAT1_DVOLT >= 15400)		/* 4Cell */
					{
						u16SBC_DC_Prochot = ISL9238_0x48_Setting_4S1P;
						u16SBC_Min_Chg_Volt = ISL9238_0x3E_Setting_4Cell;
					}
					else							/* 3Cell */
					{
						u16SBC_DC_Prochot = ISL9238_0x48_Setting_3S2P;
						u16SBC_Min_Chg_Volt = ISL9238_0x3E_Setting_3Cell;
					}
				}
			}

			//if ((IS_MASK_SET(POWER_FLAG1, adapter_pin))&&(IS_MASK_SET(u8BAT1_MISC, bat1_force_dischg)||IS_MASK_SET(PeakShiftState, DisableAdapter)))
			if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin) &&
					(IS_MASK_SET(u8BAT1_MISC,bat1_force_dischg) || IS_MASK_SET(u8PsTime_Status,PS_DisableAdapter)))
			{
				u16SBC_Control1 |= (BIT12);					// Learn Mode (BIT12)
			}
			else
			{
				u16SBC_Control1 &= ~(BIT12);					// Learn Mode (BIT12)
			}

#ifdef SUP_WA_LEARN_MODE_2

			if (!Read_ACIN() && (IS_MASK_SET(u8BAT1_STATUS, bat_in)&& IS_MASK_SET(u8BAT1_MISC3, bat1_valid)))
			{
				u16SBC_Control1 |= (BIT12);					// Learn Mode (BIT12)
				//u8Lrean_delay_status = 10;
			}

			if (u8learn_mode2_cnt)
			{
				u16SBC_Control1 |= (BIT12);
			}

#ifdef SUP_WA_LEARN_DEBUG // For Verify SUP_WA_LEARN_MODE

			if (IS_MASK_SET(u16SBC_Control1, BIT12)) //DC mode.
			{
				LearnLED_Hi();
			}
			else
			{
				LearnLED_Lo();
			}

#endif	// SUP_WA_LEARN_DEBUG
#endif
#ifdef SUP_WA_LEARN_MODE

			if ((IS_MASK_SET(u8learn_mode_status, pd_chger_set_learn))&&IS_MASK_CLEAR(u8learn_mode_status, pd_chger_set_learn_done))
			{
				if (IS_MASK_SET(u8POWER_FLAG1, adapter_in)&&
						(IS_MASK_SET(u8BAT1_STATUS, bat_in)&& IS_MASK_SET(u8BAT1_MISC3, bat1_valid)))
				{
					u16SBC_Control1 |= (BIT12); 	// SET Learn Mode (BIT12)
				}
			}

#ifdef SUP_WA_LEARN_DEBUG // For Verify SUP_WA_LEARN_MODE

			if (IS_MASK_SET(u16SBC_Control1, BIT12)) //DC mode.
			{
				LearnLED_Hi();
			}
			else
			{
				LearnLED_Lo();
			}

#endif	// SUP_WA_LEARN_DEBUG
#endif	// (SUP_WA_LEARN_MODE)
			// check charge bit
			//if (IS_MASK_SET(MCHARGE_STATUS, bat_InCharge))
			//if (IS_MASK_SET(u8BAT1_CHARGE_STATUS,bat_incharge))
			//{
			//	u16SBC_Control1 |= (BIT12); 				// Enable Charging (BIT12)
			//}
			//else
			//{
			//	u16SBC_Control1 &= ~(BIT12);				// Enable Charging (BIT12)
			//}
			// Check hybrid power boost bit
			//if (IS_MASK_CLEAR(u8SYSTEM_STATUS,HybridBoostOff))
			//{
			// Enable hybrid power boost bit
			//	u16SBC_Control0 &= ~(BIT0);				// Turbo/Boost Mode (BIT0)
			//}
			//else
			//{
			// Disable hybrid power boost bit
			//	u16SBC_Control0 |= (BIT0); 				// Turbo/Boost Mode (BIT0)
			//}
#endif
			/*
			 * Setting smart charger AC prochot
			*/
			u16SBC_AC_Prochot = u16SBC_R_AC_Prochot;
#if 1 // Chris check

			if (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PortEnable))
			{
				if (u16PD_SysCurrent)
				{
					if (Read_BAT1_In()) // AC only.
					{
						u16SBC_AC_Prochot = 0x0800;
					}
					else
					{
						// (PD Current*10*1.25)/2
						//u16SBC_AC_Prochot = (u16PD_SysCurrent*1.25*10)/2; // PD Current * 1.25 (with 10m-ohm)
						u16SBC_AC_Prochot = (u16PD_SysCurrent*ISL9238_AC_ProcHot_Ratio*10)/2; // PD Current * 1.25 (with 10m-ohm)
					}
				}
				else
				{
					u16SBC_AC_Prochot = 0x0800;
					//ECLTemp0 = 0x0FDF;		// 0x0D80 = 3456mA * 2 = 6912mA => Around 7.0A (witn 10m-ohm)
				}
			}
			else // Barrel adapter
#endif
			{
				switch (u8SMART_ADAPTER_ID & 0xF)
				{
				case ADP_BARL_45W:
					u16SBC_AC_Prochot = ISL9238_0x47_Setting_45W;
					break;

				case ADP_BARL_65W:
					u16SBC_AC_Prochot = ISL9238_0x47_Setting_65W;
					break;

				case ADP_BARL_90W:
					u16SBC_AC_Prochot = ISL9238_0x47_Setting_90W;
					break;

				case ADP_BARL_120W:
				case ADP_BARL_135W:
				case ADP_BARL_150W:
				case ADP_BARL_180W:
				case ADP_BARL_200W:
				case ADP_BARL_230W:
				case ADP_BARL_280W:
				case ADP_BARL_330W:
					u16SBC_AC_Prochot = ISL9238_0x47_Setting_100W;
					break;

				default:
					u16SBC_AC_Prochot = ISL9238_0x47_Setting_Default;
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
			u8SMBus1_Flag6|=(F_Set_Input_Curr+F_Set_Chg_Volt+F_Set_Chg_Curr+F_Set_Opt0+F_Set_Opt2+F_Set_Opt1);
			u8SMBus1_Flag7|=(F_Set_AC_Prochot+F_Set_DC_Prochot+F_Set_Opt3+F_Set_Opt4+F_Set_Opt7+F_Set_Min_Sys_Volt+F_Set_ACok);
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

#ifdef SUP_WA_LEARN_MODE_2
/**
 * @brief Enables the charger learning mode by setting the appropriate control bit.
 *
 * This function sets the DC mode bit (BIT12) in the charger control register (u16SBC_Control1)
 * and writes the updated value to the charger via the write_bat_charger function.
 * If SUP_WA_LEARN_DEBUG is defined, it verifies if the DC mode bit is set and, if so,
 * activates the Learn LED for debugging purposes.
 *
 * Note: This function is marked as "dead for next owner" and may be deprecated or unused in future revisions.
 */
void SET_CHARGER_LEARNING(void)	// dead for next owner.
{
	u16SBC_Control1 = ISL9238_0x3C_Setting_DC;
	u16SBC_Control1 |= (BIT12);
	write_bat_charger(SBC_C_CTRL1, &u16SBC_Control1);
#ifdef SUP_WA_LEARN_DEBUG // For Verify SUP_WA_LEARN_MODE

	if (IS_MASK_SET(u16SBC_Control1, BIT12)) //DC mode.
	{
		LearnLED_Hi();
	}

#endif	// SUP_WA_LEARN_DEBUG
}
#endif	// SUP_WA_LEARN_MODE_2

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
					bRWSMBus(Charger_SMBusCh, SMbusWW, Charger_Addr, SBC_C_CHG_I, (UINT8 *) &u16SBC_Charge_Current, 0);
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

