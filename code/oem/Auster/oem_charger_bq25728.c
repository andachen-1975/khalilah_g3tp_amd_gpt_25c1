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

#ifdef BQ25728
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
 * the type and wattage of the connected barrel adapter. It uses the adapter ID to select the
 * suitable adapter profile, compares the actual adapter wattage to predefined thresholds, and
 * calculates the current limits for different charging states (Boost On, Boost Off, S5).
 *
 * The calculation uses the following parameters:
 *   - u16Barrel_Watt: Actual detected adapter wattage (in deciwatts).
 *   - u16Barrel_Volt: Actual detected adapter voltage.
 *   - u8SUITABLE_ADAPTER_ID: Adapter type identifier.
 *   - BOOST_INPUT_CURRENT_RATIO: Ratio used for current calculation.
 *
 * The function updates the following global variables:
 *   - u32AC_Limit_Boost_On: Input current limit when boost is enabled.
 *   - u32ACLimit_BoostOff: Input current limit when boost is disabled.
 *   - u32ACLimit_S5: Input current limit in S5 (shutdown) state.
 *
 * Adapter types handled include 45W, 65W, 90W, 120W, 135W, 150W, 180W, 200W, 230W, 280W, and 330W,
 * with fallback to default limits if the adapter type is unrecognized.
 *
 * @note The function assumes all required global variables and macros are defined elsewhere.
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
 * @brief Sets the Over-Current Protection (OCP) thresholds for the barrel adapter.
 *
 * This function calculates and sets the high limit, low limit, and peak OCP values for the AC adapter
 * based on the detected barrel adapter voltage, current, and power. It uses the SmartAdapterTab to
 * determine the appropriate configuration for the current adapter ID. The function also updates the
 * system's AC input current limit and manages AC online/offline status and adapter error flags.
 *
 * The calculation for OCP thresholds is based on adapter parameters and hardware gain/sense values.
 * If the barrel adapter is not detected or its parameters are invalid, all OCP and AC limit values
 * are reset to zero.
 *
 * Additionally, this function updates the AC icon status and, for Intel platforms, sets the GPU
 * AC/DC buffer to indicate the current AC status.
 *
 * Global variables affected:
 * - u16AC_SYSI_HiLimit: AC mode OCP high limit
 * - u16AC_SYSI_LoLimit: AC mode OCP low limit
 * - u16AC_Ocp_Peak: AC mode OCP peak value
 * - u32AC_Limit_Boost_On, u32ACLimit_BoostOff, u32ACLimit_S5: AC input current limits
 * - u8SMART_ADAPTER_STATUS: Adapter status for WMI
 * - u8Adapter_Id: Adapter ID
 * - u8POWER_FLAG1, u8POWER_FLAG2: Power flags
 *
 * Preconditions:
 * - SmartAdapterTab must be properly initialized.
 * - Barrel adapter voltage, current, and wattage must be valid.
 *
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
#ifdef SUP_MV_R_SENSE

		if (u8Phase_Id > PV_Phase)
		{
			u32_current_sense = AC_CURRENT_SENSE_PVR;
		}
		else
		{
			u32_current_sense = AC_CURRENT_SENSE_PV;
		}

#else
		u32_current_sense = AC_CURRENT_SENSE;
#endif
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

	// SMBus protocol   Addr            cmd                 Date address                        active flag     	Variable           Hook func        Error func
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_IIN_DPM	,	(UINT8 *) &u16SBC_Input_Current,  	F_Set_Input_Curr,	&u8SMBus1_Flag6,   HookWriteChgIC,	HookChgFail,	0x00	},
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_CHG_V		,	(UINT8 *) &u16SBC_Charge_Voltage,  	F_Set_Chg_Volt,		&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_CHG_I		,	(UINT8 *) &u16SBC_Charge_Current,  	F_Set_Chg_Curr,		&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_OPTION0	,	(UINT8 *) &u16SBC_CHG_OPTION0,		F_Set_Charge_OP0,	&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_OPTION1	,	(UINT8 *) &u16SBC_CHG_OPTION1,		F_Set_Charge_OP1,	&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_OPTION2	,	(UINT8 *) &u16SBC_CHG_OPTION2,		F_Set_Charge_OP2,	&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_OPTION3	,	(UINT8 *) &u16SBC_CHG_OPTION3,		F_Set_Charge_OP3,	&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_OPTION4	,	(UINT8 *) &u16SBC_CHG_OPTION4,		F_Set_Charge_OP4,	&u8SMBus1_Flag6,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_PHOT_STA	,	(UINT8 *) &u16SBC_PHOT_STATUS,		F_Set_Prochot_STA,	&u8SMBus1_Flag7,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_PROC_OP1	,	(UINT8 *) &u16SBC_PHOT_OPTION0,		F_Set_Prochot_OP0,	&u8SMBus1_Flag7,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_PROC_OP2	,	(UINT8 *) &u16SBC_PHOT_OPTION1,		F_Set_Prochot_OP1,	&u8SMBus1_Flag7,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_VSYS_MIN	,	(UINT8 *) &u16SBC_MIN_SYS_VOLT, 	F_Set_Min_Sys_Volt,	&u8SMBus1_Flag7,   Hook_Null,		HookChgFail,	0x00	},

	{ Cmd_WriteWord,    Charger_Addr,   SBC_C_CHG_STA	,	(UINT8 *) &u16SBC_CHG_STA,			F_Set_Charger_STA,	&u8SMBus1_Flag7,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_INN_HOST	,	(UINT8 *) &u16SBC_Input_Current, 	F_Set_Input_Curr_H,	&u8SMBus1_Flag7,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_WriteWord,	Charger_Addr,	SBC_C_AUX_FUNC	,	(UINT8 *) &u16SBC_AUX_FUNC, 		F_Get_Aux_Func,		&u8SMBus1_Flag7,   Hook_Null,		HookChgFail,	0x00	},

	{ Cmd_ReadWord,		Charger_Addr,   SBC_C_IIN_DPM	,	(UINT8 *) &u16SBC_R_Input_Current,  F_Get_Input_Curr,	&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,   SBC_C_CHG_V		,	(UINT8 *) &u16SBC_R_Charge_Voltage, F_Get_Chg_Volt,		&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,   SBC_C_CHG_I		,	(UINT8 *) &u16SBC_R_Charge_Current, F_Get_Chg_Curr,		&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_OPTION0	,	(UINT8 *) &u16SBC_R_CHG_OPTION0,	F_Get_Charge_OP0,	&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_OPTION1	,	(UINT8 *) &u16SBC_R_CHG_OPTION1,	F_Get_Charge_OP1,	&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_OPTION2	,	(UINT8 *) &u16SBC_R_CHG_OPTION2,	F_Get_Charge_OP2,	&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_OPTION3	,	(UINT8 *) &u16SBC_R_CHG_OPTION3,	F_Get_Charge_OP3,	&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_OPTION4	,	(UINT8 *) &u16SBC_R_CHG_OPTION4,	F_Get_Charge_OP4,	&u8SMBus1_Flag8,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_PHOT_STA	,	(UINT8 *) &u16SBC_R_PHOT_STATUS,	F_Get_Prochot_STA,	&u8SMBus1_Flag9,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,   SBC_C_PROC_OP1	,	(UINT8 *) &u16SBC_R_PHOT_OPTION0,	F_Get_Prochot_OP0,	&u8SMBus1_Flag9,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,   SBC_C_PROC_OP2	,	(UINT8 *) &u16SBC_R_PHOT_OPTION1,	F_Get_Prochot_OP1,	&u8SMBus1_Flag9,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord, 	Charger_Addr,	SBC_C_VSYS_MIN	,	(UINT8 *) &u16SBC_R_MIN_SYS_VOLT,	F_Get_Min_Sys_Volt,	&u8SMBus1_Flag9,   Hook_Null,		HookChgFail,	0x00	},

	{ Cmd_ReadWord,    	Charger_Addr,   SBC_C_CHG_STA	,	(UINT8 *) &u16SBC_R_CHG_STA,		F_Get_Charger_STA,	&u8SMBus1_Flag9,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_INN_HOST	,	(UINT8 *) &u16SBC_R_Input_Current, 	F_Get_Input_Curr_H,	&u8SMBus1_Flag9,   Hook_Null,		HookChgFail,	0x00	},
	{ Cmd_ReadWord,		Charger_Addr,	SBC_C_AUX_FUNC	,	(UINT8 *) &u16SBC_R_AUX_FUNC, 		F_Get_Aux_Func,		&u8SMBus1_Flag9,   Hook_Null,		HookChgFail,	0x00	},
};

/**
 * @brief Writes data to the battery charger via SMBus.
 *
 * This function sends a command to the battery charger using the SMBus protocol.
 *
 * @param bCmd   The command byte to send to the charger.
 * @param wData  Pointer to the data to be written (as UINT16).
 *
 * @return UINT8 Result of the SMBus write operation.
 */
UINT8 write_bat_charger(UINT8 bCmd,UINT16 * wData)
{
	return bRWSMBus(Charger_SMBusCh, SMbusWW, Charger_Addr, bCmd, (UINT8 *) wData, 0);
}

/**
 * @brief Writes data to the battery charger via SMBus.
 */
UINT8 read_bat_charger(UINT8 bCmd,UINT16 * rData)
{
	return bRWSMBus(Charger_SMBusCh, SMbusRW, Charger_Addr, bCmd, (UINT8 *) rData, 0);
}

/**
 * @brief Initializes the charger IC (BQ25728) with predefined configuration settings.
 *
 * This function configures various charger options, input current limits, PROCHOT options,
 * and the minimum system voltage by writing specific values to the charger registers.
 * The configuration values are defined by macros such as BQ25728_0x12_Setting_DC, etc.
 *
 * The smbus center not workable, use direct smbus access in each step.
 *
 * Steps performed:
 * - Sets charge option registers (OPTION0 to OPTION4, CHG_STA)
 * - Configures input current limits (IIN_DPM, INN_HOST)
 * - Sets PROCHOT status and options (PHOT_STA, PROC_OP1, PROC_OP2)
 * - Configures minimum system voltage (VSYS_MIN)
 *
 * The function uses the write_bat_charger() function to write each configuration value
 * to the corresponding charger register.
 */
void InitCharger(void)
{
	/*
	 * Configuration Charge Option
	 */
	u16SBC_CHG_OPTION0 = BQ25728_0x12_Setting_DC;
	write_bat_charger(SBC_C_OPTION0, &u16SBC_CHG_OPTION0);
#ifdef SUP_MV_R_SENSE

	if (u8Phase_Id > PV_Phase)
	{
		u16SBC_CHG_OPTION1 = BQ25728_0x30_Setting_5_DC;
	}
	else
	{
		u16SBC_CHG_OPTION1 = BQ25728_0x30_Setting_DC;
	}

#else
	u16SBC_CHG_OPTION1 = BQ25728_0x30_Setting_DC;
#endif
	write_bat_charger(SBC_C_OPTION1, &u16SBC_CHG_OPTION1);
	u16SBC_CHG_OPTION2 = BQ25728_0x31_Setting_DC;
	write_bat_charger(SBC_C_OPTION2, &u16SBC_CHG_OPTION2);
	u16SBC_CHG_OPTION3 = BQ25728_0x32_Setting_DC;
	write_bat_charger(SBC_C_OPTION3, &u16SBC_CHG_OPTION3);
	u16SBC_CHG_OPTION4 = BQ25728_0x36_Setting_DC;
	write_bat_charger(SBC_C_OPTION4, &u16SBC_CHG_OPTION4);
	u16SBC_CHG_STA = BQ25728_0x20_Setting_DC;
	write_bat_charger(SBC_C_CHG_STA, &u16SBC_CHG_STA);
	u16SBC_Input_Current = 0x3600;
	write_bat_charger(SBC_C_IIN_DPM, &u16SBC_Input_Current);
	u16SBC_Input_Current = 0x3600;
	write_bat_charger(SBC_C_INN_HOST, &u16SBC_Input_Current);
	/*
	 * Configuration PROCHOT Option
	 */
	u16SBC_PHOT_STATUS = BQ25728_0x21_Setting_DC;
	write_bat_charger(SBC_C_PHOT_STA, &u16SBC_PHOT_STATUS);
	u16SBC_PHOT_OPTION0 = BQ25728_0x33_Setting_DC;
	write_bat_charger(SBC_C_PROC_OP1, &u16SBC_PHOT_OPTION0);
	u16SBC_PHOT_OPTION1 = BQ25728_0x34_Setting_DC;
	write_bat_charger(SBC_C_PROC_OP2, &u16SBC_PHOT_OPTION1);
	/*
	 * Configuration Min System Voltage
	 */
	u16SBC_MIN_SYS_VOLT = BQ25728_0x3E_Setting_Init;
	write_bat_charger(SBC_C_VSYS_MIN, &u16SBC_MIN_SYS_VOLT);
	/*
	 * Read MFG ID
	 */
	read_bat_charger(SBC_C_MFID, &u16SBC_MFG_ID);
}

/**
 * @brief Attempts to set the charger and manages retry logic.
 *
 * Increments the retry counter for setting the charger. If the retry count
 * exceeds or equals the failure threshold (SCStep_FailCounter), sets the
 * charger step to failure (SCSTEP_FAIL) and returns a timeout indicator.
 *
 * @return UINT8 Returns 0x01 if the retry count has reached the failure threshold,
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
 * register and resets the SBC re-write timer.
 *
 * @note This function is conditionally compiled to include UART debug messaging
 *       if UART_DEBUG is defined.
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

/*
 * The function of setting charger CC CV IC
 */
/**
 * @brief Handles the charger control state machine for the BQ25728 smart charger.
 *
 * This function manages the various steps required to configure and monitor the BQ25728 charger IC,
 * including reading/writing charger registers, setting input/charge currents, charge options, PROCHOT options,
 * minimum system voltage, and handling special modes such as battery learn mode and charge inhibit.
 *
 * The function operates as a state machine, progressing through the following steps:
 *   - SCSTEP_CHG_RD_REG: Reads charger registers and sets flags to request data from the charger.
 *   - SCSTEP_CHG_WR_REG: Based on system and battery status, calculates and sets input current, charge options,
 *     PROCHOT options, and minimum system voltage. Handles battery learn mode and charge inhibit logic.
 *     Sets flags to write updated settings to the charger.
 *   - SCSTEP_CHG_WR_REG_COMPLETE: Waits for all write operations to complete, then advances state.
 *   - SCSTEP_CHG_RB_REG: Sets flags to re-read charger registers for verification.
 *   - SCSTEP_CHG_RB_REG_COMPLETE: Waits for all read-back operations to complete, then returns to idle.
 *   - SCSTEP_IDLE: Idle state, no operation.
 *   - SCSTEP_FAIL: Error state, no operation.
 *
 * The function uses a combination of hardware flags, system/battery status, and compile-time configuration
 * macros to determine the appropriate charger settings for different operating conditions (AC only, DC only,
 * AC+DC, system power states, battery cell count, etc.).
 *
 * Note: Many hardware-specific macros and functions are used (e.g., IS_MASK_SET, Read_ACIN, SystemIsS0, etc.),
 * and several configuration options are controlled via #ifdef blocks for platform-specific features.
 */
void ChargerMethod(void)		// NEED TO CHECK
{
#ifdef SUP_CHG_PTM_DIS

	if (u8CHG_PTM_DIS_CNT != 0)
	{
		if (u8Phase_Id > PV_Phase)
		{
			if (u8CHG_PTM_DIS_CNT == CHG_PTM_DIS_CNT_LIMIT)				// 5
			{
				u8SMBus1_Flag6 = 0;
				u8SMBus1_Flag7 = 0;
				u16SBC_Charge_Current = 0;
				write_bat_charger(SBC_C_CHG_I, &u16SBC_Charge_Current);
#ifdef SUP_CHG_PTM_DIS_DEBUG
				RamDebug(0xCA);
				RamDebug(0x01);
#endif
			}
			else if (u8CHG_PTM_DIS_CNT == (CHG_PTM_DIS_CNT_LIMIT-1))		// 4
			{
				u16SBC_CHG_OPTION1 = BQ25728_0x30_Setting_5_AC_DC;
				write_bat_charger(SBC_C_OPTION1, &u16SBC_CHG_OPTION1);
#ifdef SUP_CHG_PTM_DIS_DEBUG
				RamDebug(0xCA);
				RamDebug(0x02);
#endif
			}
		}

		u8CHG_PTM_DIS_CNT--;
#ifdef SUP_CHG_PTM_DIS_DEBUG

		if (u8CHG_PTM_DIS_CNT==0)
		{
			RamDebug(0xCA);
			RamDebug(0x03);
		}

#endif
		return;
	}

#endif	//SUP_CHG_PTM_DIS	

	switch (u8SBC_Set_Step)
	{
	case SCSTEP_CHG_RD_REG :
		if (IS_MASK_CLEAR(u8BAT1_MISC3,bat1_shipmode))
		{
			u8SMBus1_Flag8 |= (F_Get_Input_Curr+F_Get_Chg_Volt+F_Get_Chg_Curr+F_Get_Charge_OP0+F_Get_Charge_OP1+F_Get_Charge_OP2+F_Get_Charge_OP3+F_Get_Charge_OP4);

			if (u16SBC_MFG_ID==CHG_ID_RICHTEK)
			{
				u8SMBus1_Flag9 |= (F_Get_Prochot_OP0+F_Get_Prochot_OP1+F_Get_Min_Sys_Volt+F_Set_Prochot_STA+F_Get_Charger_STA+F_Get_Input_Curr_H+F_Get_Aux_Func);
			}
			else //TI
			{
				u8SMBus1_Flag9 |= (F_Get_Prochot_OP0+F_Get_Prochot_OP1+F_Get_Min_Sys_Volt+F_Set_Prochot_STA+F_Get_Charger_STA+F_Get_Input_Curr_H);
			}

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
				if (IS_MASK_SET(u8SYSTEM_STATUS, HybridBoostOff))
				{
					CLEAR_MASK(u8SYSTEM_STATUS, HybridBoostOff);
#if (PLATFORM_ID == AMD_PLATFORM)
					AmdSetSystemPowerState(PState_Hybrid_On);
					ApuOcpLevelMethod(DPLX_SET_POWER_STATE);
#endif
				}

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
				if (IS_MASK_CLEAR(u8SYSTEM_STATUS, HybridBoostOff))
				{
					SET_MASK(u8SYSTEM_STATUS, HybridBoostOff);
#if (PLATFORM_ID == AMD_PLATFORM)
					AmdSetSystemPowerState(PState_Hybrid_Off);
					ApuOcpLevelMethod(DPLX_SET_POWER_STATE);
#endif
				}

				u16SBC_InCurr = u32ACLimit_BoostOff;
			}

			//if (SystemIsS5 || SystemIsDS5 || SystemIsS3)
			//{
			//	/* if system is in S4/S5 then total power add 5W~~ */
			//	u16SBC_InCurr = u32ACLimit_S5;
			//}
#ifdef BQ25728_Current_Calc

			if ((!Read_ACIN()) && (!Read_BAT1_In()))	// DC only
			{
				u16SBC_Input_Current = BQ25728_Input_Current_Calc(2900);	//0X3A00;
			}
			else // AC only & AC+DC
			{
#ifdef SUP_LIMIT_ADP_MAX

				if (u8SUITABLE_ADAPTER_ID == System_65W)
				{
					if (u16PD_SysWatt > (65*2))
					{
						if (Read_ACIN() && (Read_BAT1_In()))		// AC only
						{
							u16SBC_Input_Current = BQ25728_Input_Current_Calc(((65*2)*BQ25728_WATT_RATIO_AC)/u16PD_SysVoltage*10);	// = u16PD_SysWatt
						}
						else	// AC+DC
						{
							if (SystemIsS0)
							{
								u16SBC_Input_Current = BQ25728_Input_Current_Calc(((65*2)*BQ25728_WATT_RATIO)/u16PD_SysVoltage);	// = u16PD_SysWatt
							}
							else
							{
								u16SBC_Input_Current = BQ25728_Input_Current_Calc((64*2)*10000/u16PD_SysVoltage);	// = u16PD_SysWatt-1
							}
						}
					}
					else
					{
						if (Read_ACIN() && (Read_BAT1_In()))		// AC only
						{
							u16SBC_Input_Current = BQ25728_Input_Current_Calc(u16PD_SysCurrent*BQ25728_WATT_RATIO_AC/100);	// = u16PD_SysWatt
						}
						else	// AC+DC
						{
							if (SystemIsS0)
							{
								u16SBC_Input_Current = BQ25728_Input_Current_Calc(((u16PD_SysWatt)*BQ25728_WATT_RATIO)/u16PD_SysVoltage);	// = u16PD_SysWatt * 0.89
							}
							else
							{
								u16SBC_Input_Current = BQ25728_Input_Current_Calc(((u16PD_SysWatt)-(1*2))*10000/u16PD_SysVoltage);	// = u16PD_SysWatt-1
							}
						}
					}
				}
				else
#endif //SUP_LIMIT_ADP_MAX
				{
					if (Read_ACIN() && (Read_BAT1_In()))		// AC only
					{
#ifdef SUP_MV_R_SENSE

						if (u8Phase_Id > PV_Phase)
						{
							u16SBC_Input_Current = BQ25728_Input_Current_Calc(u16PD_SysCurrent*BQ25728_WATT_RATIO_5m_AC/100);	// = u16PD_SysWatt
						}
						else
						{
							u16SBC_Input_Current = BQ25728_Input_Current_Calc(u16PD_SysCurrent*BQ25728_WATT_RATIO_AC/100);	// = u16PD_SysWatt
						}

#else
						u16SBC_Input_Current = BQ25728_Input_Current_Calc(u16PD_SysCurrent*BQ25728_WATT_RATIO_AC/100);	// = u16PD_SysWatt
#endif
					}
					else	// AC+DC
					{
						if (SystemIsS0)
						{
							u16SBC_Input_Current = BQ25728_Input_Current_Calc(((u16PD_SysWatt)*BQ25728_WATT_RATIO)/u16PD_SysVoltage);	// = u16PD_SysWatt * 0.89
						}
						else
						{
#if 1 // Power Modify S5 same as S0 89% 	
							u16SBC_Input_Current = BQ25728_Input_Current_Calc(((u16PD_SysWatt)*BQ25728_WATT_RATIO)/u16PD_SysVoltage);	// = u16PD_SysWatt * 0.89
#else
							u16SBC_Input_Current = BQ25728_Input_Current_Calc(((u16PD_SysWatt)-(1*2))*10000/u16PD_SysVoltage);	// = u16PD_SysWatt-1
#endif
						}
					}
				}
			}

			if (u16SBC_Input_Current == 0)
			{
				u16SBC_Input_Current = BQ25728_Input_Current_Calc(2900);	//0X3A00;
			}

#else	//BQ25728_Current_Calc

			if (u16SBC_InCurr == 0)
			{
				u16SBC_Input_Current = Bq25728_InputCurr_def;
			}
			else
			{
				if ((!Read_ACIN()) && (!Read_BAT1_In()))	// DC only
				{
					u16SBC_Input_Current = Bq25728_InputCurr_def;
				}
				else // AC only & AC+DC
				{
					//u16SBC_Input_Current = (UINT16)((u16SBC_InCurr * AC_CURRENT_SENSE)/AC_SENSE_BASE);
					switch (u8SMART_ADAPTER_ID & 0x0F)
					{
					case ADP_PD_140W:
					case ADP_PD_100W:
						if (Read_ACIN() && (Read_BAT1_In()))		// AC only
						{
							u16SBC_Input_Current = Bq25728_InputCurr_100W_AC;	// 5400mA
						}
						else	// AC+DC
						{
							if (SystemIsS0)
							{
								u16SBC_Input_Current = Bq25728_InputCurr_100W_S0;	// 4450mA
							}
							else
							{
								u16SBC_Input_Current = Bq25728_InputCurr_100W_S5;
							}
						}

						break;

					case ADP_PD_90W:
						if (Read_ACIN() && (Read_BAT1_In()))		// AC only
						{
							u16SBC_Input_Current = Bq25728_InputCurr_90W_AC;		// 5000mA
						}
						else	// AC+DC
						{
							if (SystemIsS0)
							{
								u16SBC_Input_Current = Bq25728_InputCurr_90W_S0;	// 4000mA
							}
							else
							{
								u16SBC_Input_Current = Bq25728_InputCurr_90W_S5;	// 4450mA
							}
						}

						break;

					case ADP_PD_65W:
						if (Read_ACIN() && (Read_BAT1_In()))		// AC only
						{
							if (u16PD_SysVoltage > 0x012C) // 0x12C = 300*50mV = 15000mV
							{
								if (u16PD_SysCurrent > 0x0140) // 0x140 = 320*10mV = 3200mA
								{
									// 20V
									u16SBC_Input_Current = Bq25728_InputCurr_65W_20V_AC;		// 3500mA
								}
								else
								{
									u16SBC_Input_Current = Bq25728_InputCurr_60W_20V_AC;		// 3000mA
								}
							}
							else // 15V
							{
								if (u16PD_SysCurrent > 0x0140) // 0x140 = 320*10mV = 3200mA
								{
									u16SBC_Input_Current = Bq25728_InputCurr_65W_15V_AC;		// 4250mA
								}
								else
								{
									u16SBC_Input_Current = Bq25728_InputCurr_60W_15V_AC;		// 4000mA
								}
							}
						}
						else	// AC+DC
						{
							if (u16PD_SysVoltage > 0x012C) // 0x12C = 300*50mV = 15000mV
							{
								// 20V
								if (SystemIsS0)
								{
									if (u16PD_SysCurrent > 0x0140) // 0x140 = 320*10mV = 3200mA
									{
										u16SBC_Input_Current = Bq25728_InputCurr_65W_20V_S0;	// 2900mA
									}
									else
									{
										u16SBC_Input_Current = Bq25728_InputCurr_60W_20V_S0;	// 2700mA
									}
								}
								else
								{
									if (u16PD_SysCurrent > 0x0140) // 0x140 = 320*10mV = 3200mA
									{
										u16SBC_Input_Current = Bq25728_InputCurr_65W_20V_S5;	// 3200mA
									}
									else
									{
										u16SBC_Input_Current = Bq25728_InputCurr_60W_20V_S5;	// 2900mA
									}
								}
							}
							else	// 15V
							{
								if (SystemIsS0)
								{
									if (u16PD_SysCurrent > 0x0140) // 0x140 = 320*10mV = 3200mA
									{
										u16SBC_Input_Current = Bq25728_InputCurr_65W_15V_S0;	// 3850mA
									}
									else
									{
										u16SBC_Input_Current = Bq25728_InputCurr_60W_15V_S0;	// 3500mA
									}
								}
								else
								{
									if (u16PD_SysCurrent > 0x0140) // 0x140 = 320*10mV = 3200mA
									{
										u16SBC_Input_Current = Bq25728_InputCurr_65W_15V_S5;	// 4300mA
									}
									else
									{
										u16SBC_Input_Current = Bq25728_InputCurr_60W_15V_S5;	// 3900mA
									}
								}
							}
						}

						break;

					case ADP_PD_45W:
						if (Read_ACIN() && (Read_BAT1_In()))		// AC only
						{
							if (u16PD_SysVoltage > 0x012C) // 0x012C = 300*50mV = 15000mV
							{
								// VBUS = 20V
								u16SBC_Input_Current = Bq25728_InputCurr_45W_20V_AC;	// 2450mA
							}
							else if (u16PD_SysVoltage > 0x00F0) // 0x00F0 = 300*50mV = 12000mV
							{
								// VBUS = 15V
								u16SBC_Input_Current = Bq25728_InputCurr_45W_15V_AC;	// 3250mA
							}
							else
							{
								// VBUS = 12V
								u16SBC_Input_Current = Bq25728_InputCurr_45W_12V_AC;	// 3750mA
							}
						}
						else	// AC+DC
						{
							if (SystemIsS0)
							{
								if (u16PD_SysVoltage > 0x012C) // 0x12C = 300*50mV = 15000mV
								{
									// VBUS = 20V
									u16SBC_Input_Current = Bq25728_InputCurr_45W_20V_S0;	// 2000mA
								}
								else if (u16PD_SysVoltage > 0x00F0) // 0x00F0 = 300*50mV = 12000mV
								{
									// VBUS = 15V
									u16SBC_Input_Current = Bq25728_InputCurr_45W_15V_S0;	// 2700mA
								}
								else
								{
									// VBUS = 12V
									u16SBC_Input_Current = Bq25728_InputCurr_45W_12V_S0;	// 3250mA
								}
							}
							else
							{
								if (u16PD_SysVoltage > 0x012C) // 0x12C = 300*50mV = 15000mV
								{
									// VBUS = 20V
									u16SBC_Input_Current = Bq25728_InputCurr_45W_20V_S5;	// 2600mA
								}
								else if (u16PD_SysVoltage > 0x00F0) // 0x00F0 = 300*50mV = 12000mV
								{
									// VBUS = 15V
									u16SBC_Input_Current = Bq25728_InputCurr_45W_15V_S5;	// 2900mA
								}
								else
								{
									// VBUS = 12V
									u16SBC_Input_Current = Bq25728_InputCurr_45W_12V_S5;	// 3750mA
								}
							}
						}

						break;
#ifdef SUP_25C1_PD_MSG_25W

					case ADP_PD_25W:
#else
					case ADP_PD_30W:
#endif
						if (u16PD_SysVoltage > 0x012C) // 0x12C = 300*50mV = 15000mV
						{
							// VBUS = 20V
							u16SBC_Input_Current = Bq25728_InputCurr_30W_20V_S5;	// 1350mA
						}
						else if (u16PD_SysVoltage > 0x00F0) // 0x00F0 = 300*50mV = 12000mV
						{
							// VBUS = 15V
							u16SBC_Input_Current = Bq25728_InputCurr_30W_15V_S5;	// 1800mA
						}
						else
						{
							// VBUS = 12V
							u16SBC_Input_Current = Bq25728_InputCurr_30W_12V_S5;	// 2250mA
						}

						break;

					case ADP_PD_Under15W:
						u16SBC_Input_Current = Bq25728_InputCurr_15W_S5;	// 2800mA
						break;

					case ADP_PD_Under5W:
						u16SBC_Input_Current = Bq25728_InputCurr_5W_S5;		// 900mA
						break;

					default :
						u16SBC_Input_Current = Bq25728_InputCurr_def;
						break;
					}
				}
			}

#endif // BQ25728_Current_Calc

			/*
			 * Setting charge option #0-#4 STA
			 */
			if (Read_ACIN() && (!Read_BAT1_In()))			// AC and BATT in
			{
				u16SBC_CHG_OPTION0 = BQ25728_0x12_Setting_AC_DC;
#ifdef SUP_MV_R_SENSE

				if (u8Phase_Id > PV_Phase)
				{
					u16SBC_CHG_OPTION1 = BQ25728_0x30_Setting_5_AC_DC;
				}
				else
				{
					u16SBC_CHG_OPTION1 = BQ25728_0x30_Setting_AC_DC;
				}

				if (u16SBC_MFG_ID==CHG_ID_RICHTEK)
				{
					u16SBC_AUX_FUNC = BQ25728_0x40_Setting_AC_DC;
				}

#else
				u16SBC_CHG_OPTION1 = BQ25728_0x30_Setting_AC_DC;

				if (u16SBC_MFG_ID==CHG_ID_RICHTEK)
				{
					u16SBC_AUX_FUNC = BQ25728_0x40_Setting_Def;
				}

#endif
				u16SBC_CHG_OPTION2 = BQ25728_0x31_Setting_AC_DC;
				u16SBC_CHG_OPTION3 = BQ25728_0x32_Setting_AC_DC;
				u16SBC_CHG_OPTION4 = BQ25728_0x36_Setting_AC_DC;
				u16SBC_CHG_STA = BQ25728_0x20_Setting_AC_DC;

				// PROCHOT Option 0&1 0x33 & 0x34
				if (u8BAT1_Cell == 4)		/* 4Cell */
				{
					u16SBC_PHOT_OPTION0 = BQ25728_0x33_Setting_DC;
					u16SBC_PHOT_OPTION1 = BQ25728_0x34_Setting_DC_4S;
				}

#ifndef SUP_2S_Battery
				else //if (u8BAT1_Cell == 3)		/* 3Cell */
				{
					u16SBC_PHOT_OPTION0 = BQ25728_0x33_Setting_DC;
					u16SBC_PHOT_OPTION1 = BQ25728_0x34_Setting_DC_3S;
				}

#else
				else if (u8BAT1_Cell == 3)		/* 3Cell */
				{
					u16SBC_PHOT_OPTION0 = BQ25728_0x33_Setting_DC;
					u16SBC_PHOT_OPTION1 = BQ25728_0x34_Setting_DC_3S;
				}
				else //if (u8BAT1_Cell == 2)		/* 2Cell */
				{
					u16SBC_PHOT_OPTION0 = BQ25728_0x33_Setting_DC;
					u16SBC_PHOT_OPTION1 = BQ25728_0x34_Setting_DC_2S;
				}

#endif // (SUP_2S_Battery)
			}
			else if (Read_ACIN() && (Read_BAT1_In()))		// AC only
			{
				u16SBC_CHG_OPTION0 = BQ25728_0x12_Setting_AC;
#ifdef SUP_MV_R_SENSE

				if (u8Phase_Id > PV_Phase)
				{
					u16SBC_CHG_OPTION1 = BQ25728_0x30_Setting_5_AC;
				}
				else
				{
					u16SBC_CHG_OPTION1 = BQ25728_0x30_Setting_AC;
				}

				if (u16SBC_MFG_ID==CHG_ID_RICHTEK)
				{
					u16SBC_AUX_FUNC = BQ25728_0x40_Setting_AC;
				}

#else
				u16SBC_CHG_OPTION1 = BQ25728_0x30_Setting_AC;

				if (u16SBC_MFG_ID==CHG_ID_RICHTEK)
				{
					u16SBC_AUX_FUNC = BQ25728_0x40_Setting_Def;
				}

#endif
				u16SBC_CHG_OPTION2 = BQ25728_0x31_Setting_AC;
				u16SBC_CHG_OPTION3 = BQ25728_0x32_Setting_AC;
				u16SBC_CHG_OPTION4 = BQ25728_0x36_Setting_AC;
				u16SBC_CHG_STA = BQ25728_0x20_Setting_AC;

				// PROCHOT Option 0&1 0x33 & 0x34
				if (u8Board_Id == AMD_HPT_1_2)
				{
					u16SBC_PHOT_OPTION0 = BQ25728_0x33_Setting_HPT_AC;
				}
				else // (u8Board_Id == AMD_GPT_1_2) (u8Board_Id == AMD_GPT_1_3)
				{
					u16SBC_PHOT_OPTION0 = BQ25728_0x33_Setting_GPT_AC;
				}

				u16SBC_PHOT_OPTION1 = BQ25728_0x34_Setting_AC;
			}
			else if ((!Read_ACIN()) && (!Read_BAT1_In()))	// DC only
			{
#ifdef SUP_ChargeOption0_S5

				if (SystemIsS5)
				{
					u16SBC_CHG_OPTION0 = BQ25728_0x12_Setting_DC_S5;
				}
				else
#endif
				{
					u16SBC_CHG_OPTION0 = BQ25728_0x12_Setting_DC;
				}

#ifdef SUP_MV_R_SENSE

				if (u8Phase_Id > PV_Phase)
				{
					u16SBC_CHG_OPTION1 = BQ25728_0x30_Setting_5_DC;
				}
				else
				{
					u16SBC_CHG_OPTION1 = BQ25728_0x30_Setting_DC;
				}

				if (u16SBC_MFG_ID==CHG_ID_RICHTEK)
				{
					u16SBC_AUX_FUNC = BQ25728_0x40_Setting_DC;
				}

#else
				u16SBC_CHG_OPTION1 = BQ25728_0x30_Setting_DC;

				if (u16SBC_MFG_ID==CHG_ID_RICHTEK)
				{
					u16SBC_AUX_FUNC = BQ25728_0x40_Setting_Def;
				}

#endif
				u16SBC_CHG_OPTION2 = BQ25728_0x31_Setting_DC;
				u16SBC_CHG_OPTION3 = BQ25728_0x32_Setting_DC;
				u16SBC_CHG_OPTION4 = BQ25728_0x36_Setting_DC;
				u16SBC_CHG_STA = BQ25728_0x20_Setting_DC;

				// PROCHOT Option 0&1 0x33 & 0x34
				if (u8BAT1_Cell == 4)	/* 4Cell */
				{
					u16SBC_PHOT_OPTION0 = BQ25728_0x33_Setting_DC;
					u16SBC_PHOT_OPTION1 = BQ25728_0x34_Setting_DC_4S;
				}

#ifndef SUP_2S_Battery
				else //if (u8BAT1_Cell == 3)		/* 3Cell */
				{
					u16SBC_PHOT_OPTION0 = BQ25728_0x33_Setting_DC;
					u16SBC_PHOT_OPTION1 = BQ25728_0x34_Setting_DC_3S;
				}

#else
				else if (u8BAT1_Cell == 3)		/* 3Cell */
				{
					u16SBC_PHOT_OPTION0 = BQ25728_0x33_Setting_DC;
					u16SBC_PHOT_OPTION1 = BQ25728_0x34_Setting_DC_3S;
				}
				else //.if (u8BAT1_Cell == 2)	/* 2Cell */
				{
					u16SBC_PHOT_OPTION0 = BQ25728_0x33_Setting_DC;
					u16SBC_PHOT_OPTION1 = BQ25728_0x34_Setting_DC_2S;
				}

#endif 		// (SUP_2S_Battery)
			}
			else
			{
				u16SBC_CHG_OPTION0 = BQ25728_0x12_Setting_AC;
#ifdef SUP_MV_R_SENSE

				if (u8Phase_Id > PV_Phase)
				{
					u16SBC_CHG_OPTION1 = BQ25728_0x30_Setting_5_AC;
				}
				else
				{
					u16SBC_CHG_OPTION1 = BQ25728_0x30_Setting_AC;
				}

				if (u16SBC_MFG_ID==CHG_ID_RICHTEK)
				{
					u16SBC_AUX_FUNC = BQ25728_0x40_Setting_DC;
				}

#else
				u16SBC_CHG_OPTION1 = BQ25728_0x30_Setting_AC;

				if (u16SBC_MFG_ID==CHG_ID_RICHTEK)
				{
					u16SBC_AUX_FUNC = BQ25728_0x40_Setting_Def;
				}

#endif
				u16SBC_CHG_OPTION2 = BQ25728_0x31_Setting_AC;
				u16SBC_CHG_OPTION3 = BQ25728_0x32_Setting_AC;
				u16SBC_CHG_OPTION4 = BQ25728_0x36_Setting_AC;
				u16SBC_CHG_STA = BQ25728_0x20_Setting_AC;

				// PROCHOT Option 0&1
				if (u8Board_Id == AMD_HPT_1_2)
				{
					u16SBC_PHOT_OPTION0 = BQ25728_0x33_Setting_HPT_AC;
				}
				else
				{
					u16SBC_PHOT_OPTION0 = BQ25728_0x33_Setting_GPT_AC;
				}

				u16SBC_PHOT_OPTION1 = BQ25728_0x34_Setting_AC;
			}

			/*
			 * Battery Learn Mode Check
			 */
			if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin)
					&& (IS_MASK_SET(u8BAT1_MISC, bat1_force_dischg) || IS_MASK_SET(u8PsTime_Status, PS_DisableAdapter))
			   )
			{
				if (IS_MASK_SET(u8BAT1_STATUS,bat_in))
				{
					/* setup enter learn mode */
					SET_MASK(u16SBC_CHG_OPTION0, BIT5);	//REG5_EN_LEARN);
				}
			}
			else
			{
				/* setup exit learn mode */
				CLEAR_MASK(u16SBC_CHG_OPTION0, BIT5);	//REG5_EN_LEARN);
			}

#ifdef SUP_WA_LEARN_MODE

			if ((IS_MASK_SET(u8learn_mode_status, pd_chger_set_learn))&&IS_MASK_CLEAR(u8learn_mode_status, pd_chger_set_learn_done))
			{
				if (IS_MASK_SET(u8POWER_FLAG1, adapter_in)&&
						(IS_MASK_SET(u8BAT1_STATUS, bat_in)&& IS_MASK_SET(u8BAT1_MISC3, bat1_valid)))
				{
					u16SBC_CHG_OPTION0 |= (BIT5); 	// SET Learn Mode (BIT5)
				}
			}

#ifdef SUP_WA_LEARN_DEBUG // For Verify SUP_WA_LEARN_MODE

			if (IS_MASK_SET(u16SBC_CHG_OPTION0, BIT5)) //DC mode.
			{
				LearnLED_Hi();
			}
			else
			{
				LearnLED_Lo();
			}

#endif
#endif	// (SUP_WA_LEARN_MODE)

			/*
			 * Battery Charge Inhibit
			 */
			if (IS_MASK_SET(u8BAT1_CHARGE_STATUS, bat_incharge))
			{
				/* Enable charge */
				CLEAR_MASK(u16SBC_CHG_OPTION0, BIT0);	//REG12_CHRG_INHIBIT);
			}
			else
			{
				/* Inhibit charge */
				SET_MASK(u16SBC_CHG_OPTION0, BIT0);	//REG12_CHRG_INHIBIT);
			}

			/*
			 * IDCHG Buffer Enable
			 */
			//if (IS_MASK_SET(u8POWER_FLAG1, adapter_in) && IS_MASK_CLEAR(u8BAT1_STATUS, bat_in))
			//{
			//	/* Disable IDCHG output */
			//	CLEAR_MASK(u16SBC_CHG_OPTION1, REG3B_EN_IDCHG);
			//}
			//else
			//{
			//	/* Enable IDCHG output */
			//	SET_MASK(u16SBC_CHG_OPTION1, REG3B_EN_IDCHG);
			//}
			/*
			 * Setting prochot Status
			 * Setting prochot option #0
			 */
			u16SBC_PHOT_STATUS = BQ25728_0x21_Setting_DC;

			/*
			 * 1. Setting minimun system voltage
			 * 2. Setting Prochot Option 1
			 */
			//u16SBC_MIN_SYS_VOLT = u16SBC_R_MIN_SYS_VOLT;

			if (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
			{
				if (Read_ACIN())	// AC+DC
				{
					if (u8BAT1_Cell == 4)	/* 4Cell */
					{
						u16SBC_MIN_SYS_VOLT = BQ25728_0x3E_Setting_4S1P_AC_DC;
					}

#ifndef SUP_2S_Battery
					else //if (u8BAT1_Cell == 3)	/* 3Cell */
					{
						u16SBC_MIN_SYS_VOLT = BQ25728_0x3E_Setting_3S2P_AC_DC;
					}

#else
					else if (u8BAT1_Cell == 3)	/* 3Cell */
					{
						u16SBC_MIN_SYS_VOLT = BQ25728_0x3E_Setting_3S2P_AC_DC;
					}
					else //if (u8BAT1_Cell == 2)	/* 2Cell */
					{
						u16SBC_MIN_SYS_VOLT = BQ25728_0x3E_Setting_2S2P_AC_DC;
					}

#endif // (SUP_2S_Battery)
				}
				else	//DC
				{
					if (u8BAT1_Cell == 4)	/* 4Cell */
					{
						u16SBC_MIN_SYS_VOLT = BQ25728_0x3E_Setting_4S1P_DC;
					}

#ifndef SUP_2S_Battery
					else //if (u8BAT1_Cell == 3)	/* 3Cell */
					{
						u16SBC_MIN_SYS_VOLT = BQ25728_0x3E_Setting_3S2P_DC;
					}

#else
					else if (u8BAT1_Cell == 3)	/* 3Cell */
					{
						u16SBC_MIN_SYS_VOLT = BQ25728_0x3E_Setting_3S2P_DC;
					}
					else //if (u8BAT1_Cell == 2)	/* 2Cell */
					{
						u16SBC_MIN_SYS_VOLT = BQ25728_0x3E_Setting_2S2P_DC;
					}

#endif // (SUP_2S_Battery)
				}
			}
			else // AC only,
			{
				if (u8Board_Id == AMD_HPT_1_2)
				{
					u16SBC_MIN_SYS_VOLT = BQ25728_0x3E_Setting_2S2P_HPT_AC;;
				}
				else // (u8Board_Id == AMD_GPT_1_2) (u8Board_Id == AMD_GPT_1_3)
				{
					u16SBC_MIN_SYS_VOLT = BQ25728_0x3E_Setting_2S2P_GPT_AC;;
				}
			}

			/*
			 * Write smart charger settings
			 */
			u8SMBus1_Flag6 |= (F_Set_Input_Curr+F_Set_Chg_Volt+F_Set_Chg_Curr+F_Set_Charge_OP0+F_Set_Charge_OP1+F_Set_Charge_OP2+F_Set_Charge_OP3+F_Set_Charge_OP4);

			if (u16SBC_MFG_ID==CHG_ID_RICHTEK)
			{
				u8SMBus1_Flag7 |= (F_Set_Prochot_OP0+F_Set_Prochot_OP1+F_Set_Min_Sys_Volt+F_Set_Prochot_STA+F_Set_Charger_STA+F_Set_Input_Curr_H+F_Set_Aux_Func);
			}
			else // TI
			{
				u8SMBus1_Flag7 |= (F_Set_Prochot_OP0+F_Set_Prochot_OP1+F_Set_Min_Sys_Volt+F_Set_Prochot_STA+F_Set_Charger_STA+F_Set_Input_Curr_H);
			}

			SetChargerState(SCSTEP_CHG_WR_REG_COMPLETE);
		}

		break;

	case SCSTEP_CHG_WR_REG_COMPLETE:
		if ((!u8SMBus1_Flag6) && (!u8SMBus1_Flag7))
		{
			SetChargerState(SCSTEP_CHG_RB_REG);
#ifdef SUP_CHG_PTM_DIS_DEBUG
			RamDebug(0xCA);
			RamDebug(0x0C);
#endif
		}

		break;

	case SCSTEP_CHG_RB_REG:
		u8SMBus1_Flag8 |= (F_Get_Input_Curr+F_Get_Chg_Volt+F_Get_Chg_Curr+F_Get_Charge_OP0+F_Get_Charge_OP1+F_Get_Charge_OP2+F_Get_Charge_OP3+F_Get_Charge_OP4);

		if (u16SBC_MFG_ID==CHG_ID_RICHTEK)
		{
			u8SMBus1_Flag9 |= (F_Get_Prochot_OP0+F_Get_Prochot_OP1+F_Get_Min_Sys_Volt+F_Get_Prochot_STA+F_Get_Charger_STA+F_Get_Input_Curr_H+F_Get_Aux_Func);
		}
		else // TI
		{
			u8SMBus1_Flag9 |= (F_Get_Prochot_OP0+F_Get_Prochot_OP1+F_Get_Min_Sys_Volt+F_Get_Prochot_STA+F_Get_Charger_STA+F_Get_Input_Curr_H);
		}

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
const BQ25728_InCurr_s  BQ25728_InCurr_Calc_Table[] =
{
	{BIT(14),	3200	},
	{BIT(13),	1600	},
	{BIT(12),	800		},
	{BIT(11),	400		},
	{BIT(10),	200		},
	{BIT(9),	100		},
	{BIT(8),	50		},
};
/*
 *	Bq25728 Input Current Calculation
 */
UINT16 BQ25728_Input_Current_Calc(UINT16 SysInputCurr)
{
#ifdef SUP_MV_R_SENSE
	UINT16 InputCurrReg=0;

	if (u8Phase_Id > PV_Phase)
	{
		InputCurrReg = SysInputCurr / BQ25728_InputRsense_5;// Input Rsense is 5m
		InputCurrReg = InputCurrReg << 8;
	}
	else
	{
		InputCurrReg = SysInputCurr / BQ25728_InputRsense_10;// Input Rsense is 10m
		InputCurrReg = InputCurrReg << 8;
	}

#else
	UINT8 Table_Size;
	UINT8 i;
	UINT16 InputCurrReg=0;
	Table_Size = (sizeof(BQ25728_InCurr_Calc_Table) / sizeof(BQ25728_InCurr_s));

	for (i=0; i<Table_Size; i++)
	{
		if (SysInputCurr >= BQ25728_InCurr_Calc_Table[i].CurrBase)
		{
			SET_MASK(InputCurrReg, BQ25728_InCurr_Calc_Table[i].BitNum);
			SysInputCurr = SysInputCurr - BQ25728_InCurr_Calc_Table[i].CurrBase;

			if (SysInputCurr == 0)
			{
				return InputCurrReg;
			}
		}
	}

#endif
	return InputCurrReg;
}

#ifdef SUP_CHG_PTM_DIS
void CHG_PTM_BAT_IN(void)
{
	if (u8Phase_Id > PV_Phase)
	{
		u8CHG_PTM_DIS_CNT = CHG_PTM_DIS_CNT_LIMIT;
#ifdef SUP_CHG_PTM_DIS_DEBUG
		RamDebug(0xCA);
		RamDebug(0x0F);
#endif
	}
}
#endif	//SUP_CHG_PTM_DIS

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
#endif	/* end of BQ25728 */