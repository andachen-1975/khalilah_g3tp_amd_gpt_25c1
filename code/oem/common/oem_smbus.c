/*
 * TITLE: OEM_SMBUS.C - SMBUS access function code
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

/*-----------------------------------------------------------------------------
 * Local Parameter Process Definition
 *---------------------------------------------------------------------------*/
#define DEBUG_SMBUS            FALSE

/*-----------------------------------------------------------------------------
 * Depends on parameter definition
 *---------------------------------------------------------------------------*/
#if (DEBUG_SMBUS)
	#define SMBUS_RamDebug(x)      RamDebug(x)
#else
	#define SMBUS_RamDebug(x)      {}
#endif

#ifdef DEF_CUSTOM_SMBUS_RESET_TABLE
const sResetSMBusS asResetSMBusS[] =
{
	{
		&HOSTA_A, &HOCTL2_A, &SMBPCTL_A, &GPCRF2, &GPCRF3, &GPDRF,  &GPDRF,BIT2,BIT3,
		&SMBus1RecoverCunt
	},
	{
		&HOSTA_B, &HOCTL2_B, &SMBPCTL_B, &GPCRB2, &GPCRH0, &GPDRB,&GPDRH, BIT2, BIT0,
		&SMBus2RecoverCunt
	},
	{
		&HOSTA_C, &HOCTL2_C, &SMBPCTL_C, &GPCRF6, &GPCRF7, &GPDRF,&GPDRF, BIT6, BIT7,
		&SMBus3RecoverCunt
	},
	{
		&HOSTA_D, &HOCTL2_D, &SMBPCTL_D, &GPCRH1, &GPCRH2, &GPDRH,&GPDRH, BIT1, BIT2,
		&SMBus4RecoverCunt
	},
	{
		&HOSTA_E, &HOCTL2_E, &SMBPCTL_E, &GPCRE0, &GPCRE7, &GPDRE,&GPDRE, BIT0, BIT7,
		&SMBus5RecoverCunt
	},
	{
		&HOSTA_F, &HOCTL2_F, &SMBPCTL_F,&GPCRD0, &GPCRD1, &GPDRD,&GPDRD, BIT0, BIT1,
		&SMBus6RecoverCunt
	},
};
#endif

#ifdef SMBUS_TOOL_SUPPORT
/*
 * For SMBus utility only
 */
void Hook_SMB1Debug(void)
{
	u8EC_SMBusAck1=ACK_Done;          // Transmission done ACK
}

void Error_SMB1Debug(void)
{
	u8EC_SMBusAck1=ACK_Error;         // Transmission error ACK
}

void Hook_SMB2Debug(void)
{
	u8EC_SMBusAck1=ACK_Done;          // Transmission done ACK
}

void Error_SMB2Debug(void)
{
	u8EC_SMBusAck1=ACK_Error;         // Transmission error ACK
}

void Hook_SMB3Debug(void)
{
	u8EC_SMBusAck1=ACK_Done;          // Transmission done ACK
}

void Error_SMB3Debug(void)
{
	u8EC_SMBusAck1=ACK_Error;         // Transmission error ACK
}

void Hook_SMB4Debug(void)
{
	u8EC_SMBusAck1=ACK_Done;          // Transmission done ACK
}

void Error_SMB4Debug(void)
{
	u8EC_SMBusAck1=ACK_Error;         // Transmission error ACK
}

#ifdef SMBUS5_SUPPORT
void Hook_SMB5Debug(void)
{
	u8EC_SMBusAck1=ACK_Done;          // Transmission done ACK
}

void Error_SMB5Debug(void)
{
	u8EC_SMBusAck1=ACK_Error;         // Transmission error ACK
}
#endif

#ifdef SMBUS6_SUPPORT
void Hook_SMB6Debug(void)
{
	u8EC_SMBusAck1=ACK_Done;          // Transmission done ACK
}

void Error_SMB6Debug(void)
{
	u8EC_SMBusAck1=ACK_Error;         // Transmission error ACK
}
#endif

#endif /*(SMBUS_TOOL_SUPPORT)*/

#if (BAT_CHARGER_SUPPORT)

void Error_BAT1(void)
{
	SET_MASK(u8EVENT_PENDING,evt_bat_read_fail);
	//SetBatFailCounter();
}

void Error_Null(void)
{
}

void Hook_Current(void)
{
	u8BAT1_RATE_L = (UINT8)u16BAT1_Rate;
	u8BAT1_RATE_H = (UINT8)(u16BAT1_Rate >> 8);
}

void Hook_Voltage(void)
{
	u8BAT1_VOLT_L = (UINT8)u16BAT1_Volt;
	u8BAT1_VOLT_H = (UINT8)(u16BAT1_Volt >> 8);;
}

void Hook_Temperature(void)
{
#if (HP_BLTE_BEHAVIOR)
	UINT16 Caltmp;
#endif /*(HP_BLTE_BEHAVIOR)*/

	if (u16BAT1_DbgTemp)
	{
		u16BAT1_Temp += u16BAT1_DbgTemp;
	}

	u8BAT1_TEMP_L = (UINT8)u16BAT1_Temp;
	u8BAT1_TEMP_H = (UINT8)(u16BAT1_Temp >> 8);
#if (HP_BLTE_BEHAVIOR)

	if (IS_MASK_SET(u8BAT1_MISC5,BAT_LowTempEnv))
	{
		if (u16BAT1_Temp > T_SMB_10)
		{
			SetBatOCPLimit();
			CLEAR_MASK(u8BAT1_MISC5,BAT_LowTempEnv);
		}
	}
	else
	{
		if (u16BAT1_Temp <= T_SMB_10)
		{
			SetBatOCPLimit();
			Caltmp = u8BAT1_OCP_PEAK;
			Caltmp = (Caltmp * 7) /10;
			u8BAT1_OCP_PEAK = Caltmp;
			Caltmp = (u16BAT1_OCP_HiLimit * 7) /10;
			u16BAT1_OCP_HiLimit = Caltmp;
			Caltmp = (u16BAT1_OCP_LoLimit * 7) /10;
			u16BAT1_OCP_LoLimit = Caltmp;
			SET_MASK(u8BAT1_MISC5,BAT_LowTempEnv);
		}
	}

#endif /*(HP_BLTE_BEHAVIOR)*/
}

void Hook_Status(void)
{
	u8BAT1_STA_L = (UINT8)u16BAT1_Status;
	u8BAT1_STA_H = (UINT8)(u16BAT1_Status>>8);
#if (HP_BAT_CARE_SUPPORT)

	/* swelling issue */
	if (IS_MASK_SET(u8BAT1_STA_L,sta_fully_charge))
	{
		if (u8BAT1_RSOC_Chg_HiLimit)
		{
			SET_MASK(u8HP_Sys_Flag,HP_FullyCharged);
		}
	}

#endif
#if (HP_BLT_SUPPORT)

	if (IS_MASK_SET(u8BAT1_STA_L,sta_fully_charge))
	{
		if (IS_MASK_SET(u8BAT1_MISC3,bat1_low_temp))
		{
			/*
			 * check LTemp status if LTemp flag is be set and battery was fully charge!!
			 */
			BatLowTempBehavior();
		}
	}

#endif
}

const THERMISTORTBL THERMISTOR_TEMP_TBL[]=
{
	{0, 39,  0,   },  // Level 0    0.7C
	{1,100, 36,   },  // Level 1    0.5C
};

void Hook_ChgCurrent(void)
{
	u8BAT1_CC_L = (UINT8)u16BAT1_CC;
	u8BAT1_CC_H = (UINT8)(u16BAT1_CC>>8);
#if 0 // (IR_SENSOR_SUPPORT && TYPEC_PD_CHARGER)	// NEED TO CHECK

	if (u8Thermistor_Temp_Step <((sizeof(THERMISTOR_TEMP_TBL)/sizeof(Thermistor))-1))
	{
		if (u8IR_SENSOR_TEMP> THERMISTOR_TEMP_TBL[u8Thermistor_Temp_Step].TFanOn)
		{
			u8Thermistor_Temp_Step += 1;
		}
	}

	if (u8Thermistor_Temp_Step>0)
	{
		if (u8IR_SENSOR_TEMP< THERMISTOR_TEMP_TBL[u8Thermistor_Temp_Step].TFanOff)
		{
			u8Thermistor_Temp_Step-=1;
		}
	}

	if (SystemIsS0)
	{
		switch (u8Thermistor_Temp_Step)
		{
		case 0x00:
			if (u16BAT1_CC != 0)
			{
				u16BAT1_CC = ((u16BAT1_DCAP * 7)/ 10);
			}

			break;

		case 0x01:
			if (u16BAT1_CC != 0)
			{
				u16BAT1_CC = ((u16BAT1_DCAP * 5)/ 10);
			}

			break;

		default:
			if (u16BAT1_CC != 0)
			{
				u16BAT1_CC = ((u16BAT1_DCAP * 7)/ 10);
			}

			break;
		}
	}
	else
	{
		ada = 0;

		if ((IS_MASK_SET(u8Barrel_Status3, Adp_PowerSource) && (u8Adapter_Id <= ADP_BARL_90W)))
		{
			ada = 1;
		}
		else
		{
			for (i = 0 ; i < PD_PortAll ; i++)
			{
				if (IS_MASK_SET(asPDDataS[i].Status3,Pd_PowerSource))
				{
					ada = 1;
				}
			}
		}

		if (ada)
		{
			if ((u16BAT1_CC == u16BAT1_DCAP) || (u16BAT1_CC == u16BAT1_DCAP/2))
			{
				//adapter smaller than 90W use 0.7C
				u16BAT1_CC = ((u16BAT1_DCAP * 7)/ 10);
			}
		}
	}

#endif
}

void Hook_ChgVoltage(void)
{
	u8BAT1_CV_L = (UINT8)u16BAT1_CV;
	u8BAT1_CV_H = (UINT8)(u16BAT1_CV >> 8);
}

void Hook_DesignCap(void)
{
}

void Hook_DesignVolt(void)
{
}

void Hook_FullCap(void)		// [CHECKED]
{
	/*
	 * FCC change update FCC to OS
	 */
#ifdef HP_BLT_LCAP_DEBUG
	if (u16BAT1_FCC_DEBUG != 0)
	{
		u16BAT1_FCC = u16BAT1_FCC_DEBUG;
	}

#endif

	if (u16BAT1_FCC_LAST != u16BAT1_FCC)
	{
		u8BAT1_FCC_DELAY_TIME++;

		if (u8BAT1_FCC_DELAY_TIME > T_BAT_FULL_LIMIT)
		{
			/* don't update FCC when RSOC < 20% */
			if (IS_MASK_CLEAR(u8BAT1_STATUS, bat_low) && IS_MASK_SET(u8SYS_MISC1, acpi_os))
			{
				u16BAT1_FCC_LAST = u16BAT1_FCC;
				ECQEvent(Q_UPDATE_FCC, SCIMODE_NORMAL);
			}

			u8BAT1_FCC_DELAY_TIME = 0;
		}
	}
}

void Hook_RSOC(void)
{
	u8BAT1_RSOC=u8BAT1_RSOC_L;
	u8BAT1_HP_RSOC_L=u8BAT1_RSOC_L;
#if (Note_BIOS_Batlow)
	BatteryLowEvent();
#endif
}

void Hook_RMCap(void)
{
	UINT16 wBAT_RMC_temp;
	UINT16 wBAT_FullCap_temp;

	if (IS_MASK_SET(u8BAT1_STA_L,sta_fully_charge))
	{
		u8BAT1_RMCAP_L = (UINT8)u16BAT1_FCC;
		u8BAT1_RMCAP_H = (UINT8)(u16BAT1_FCC >> 8);
	}
	else
	{
		u8BAT1_RMCAP_L = (UINT8)u16BAT1_RmCap;
		u8BAT1_RMCAP_H = (UINT8)(u16BAT1_RmCap >> 8);
	}

	if (u8BAT1_Critical_Time <= T_BAT_CRT_LOW_TIME)
	{
		wBAT_RMC_temp       = u16BAT1_RmCap;
		wBAT_FullCap_temp   = u16BAT1_FCC;

		if (u8BAT1_Critical_Time >= 90)
		{
			;
		}
		else if (u8BAT1_Critical_Time >= 60)
		{
			wBAT_RMC_temp = wBAT_RMC_temp + ((wBAT_FullCap_temp * 3) / 100);    // simulate add Soc 2%
			u8BAT1_RMCAP_L = (wBAT_RMC_temp & 0x00FF);
			u8BAT1_RMCAP_H = (wBAT_RMC_temp & 0xFF00) >>8;
		}

		if ((u8BAT1_Critical_Time == 65) || (u8BAT1_Critical_Time == 95))
		{
			ECQEvent(Q_UPDATE_FCC, SCIMODE_NORMAL);
		}
	}
}

void Hook_Null(void)
{
}

void Hook_CycleCount(void)
{
	BAT1_CYCLE_COUNT[0] = (UINT8)u16BAT1_CYCLE;
	BAT1_CYCLE_COUNT[1] = (UINT8)(u16BAT1_CYCLE >> 8);
}

void Hook_SerialNumber(void)
{
	u8BAT1_SN_L = (UINT8)u16BAT1_SN;
	u8BAT1_SN_H = (UINT8)(u16BAT1_SN >> 8);
}

void Hook_CTLabel(void)
{
#if (HP_BAT_COUNTERFEIT_SUPPORT)
	CheckBatteryCounterfeit();
#endif
}

void Hook_ManuName(void)
{
	UINT8 index;

	for (index=0; index<11; index++)
	{
		BAT1_TYPE[index]=BAT1_MNAME[index];
	}

#if (HP_BAT_COUNTERFEIT_SUPPORT)
	CheckBatteryCounterfeit();
#endif
}

void Hook_CellVolt(void)
{
	u8Cell_Count++;

	if (u16BAT1_DVOLT > BAT_4CELL_VOLT)         /* design voltage over 14000mV for 4S */
	{
		if (u8Cell_Count>=4)
		{
			u8Cell_Count=0;
			/* Found the max cell voltage in u16Cell_Max_Volt */
			(u16Cell3_Volt>=u16Cell2_Volt)?(u16Cell_Max_Volt=u16Cell3_Volt):(u16Cell_Max_Volt=u16Cell2_Volt);

			if (U16Cell1_Volt>=u16Cell_Max_Volt)
			{
				u16Cell_Max_Volt=U16Cell1_Volt;
			}

			if (u16Cell4_Volt>=u16Cell_Max_Volt)
			{
				u16Cell_Max_Volt=u16Cell4_Volt;
			}
		}
	}
	else    					/* design voltage under 14000mV for 3S */
	{
		if (u8Cell_Count>=3)
		{
			u8Cell_Count=0;
			/* Found the max cell voltage in u16Cell_Max_Volt */
			(u16Cell3_Volt>=u16Cell2_Volt)?(u16Cell_Max_Volt=u16Cell3_Volt):(u16Cell_Max_Volt=u16Cell2_Volt);

			if (U16Cell1_Volt>=u16Cell_Max_Volt)
			{
				u16Cell_Max_Volt=U16Cell1_Volt;
			}
		}
	}
}

#endif

//----------------------------------------------------------------------------
//
//----------------------------------------------------------------------------
void Hook_PollSys(void)
{
}

void Error_PollThermalSys(void)
{
}


void Hook_PollThermal(void)
{
}

void Error_PollThermal(void)
{
}

#ifdef HP_GSENSOR
void Hook_GSX(void)
{
	GS_Average();                               // F_Poll_GSensor_X read counter
}

void Hook_GSY(void)
{
}

void Hook_GSZ(void)
{
}

void Error_GS(void)
{
	//SMBUS_RamDebug(0xE2);
	CLEAR_MASK(GS_Status, gs_support);          //[GS] Non-support GS thermal control
}

void Hook_GSINT(void)
{
	/*
	if((GS_UI_Info&0x01) == 0x01)
	    DetectMobileMode();
	else if(IS_MASK_SET(GS_Status, gs_motion_state))
	{
	    CLEAR_MASK(GS_Status, gs_motion_state);
	    ECQEvent(Q_HD_SPIN_DN, SCIMODE_NORMAL);
	    SMBUS_RamDebug(0x96);
	}
	*/
	// for GS INT trigger ++>
	if ((u8GS_INT2_SRC&0x40))
	{
		u8GS_INT2_SRC=u8GS_INT2_SRC & 0x0F;       // ignor Z status
	}
	else
	{
		u8GS_INT2_SRC=0x00;
	}

	DetectMobileMode();
}

#endif  // End of HP_GSENSOR


void Hook_I2C_Ch2_IR_Calipile(void)
{
	//	I2C_CENTER_WR_BUFFER[0] = 0x11;
}

void Hook_I2C1_OK(void)
{
}

void Hook_I2C1_FAIL(void)
{
}

void Hook_I2C2_OK(void)
{
}

void Hook_I2C2_FAIL(void)
{
}

void Hook_I2C3_OK(void)
{
}

void Hook_I2C3_FAIL(void)
{
}

void Hook_I2C4_OK(void)
{
}

void Hook_I2C4_FAIL(void)
{
}


void Hook_I2C_Ch1_DummySet(void)
{
	I2C_CENTER_WR_BUFFER[0] = C_DCHEM;
}


void Hook_I2C_Ch1_DummySet2(void)
{
	I2C_CENTER_WR_BUFFER[0] = SBC_C_INPUT_CURR;
	I2C_CENTER_WR_BUFFER[1] = u16SBC_Input_Current&0xff;
	I2C_CENTER_WR_BUFFER[2] = u16SBC_Input_Current>>8;
}
void Hook_I2C_Ch2_DummySet(void)
{
}
void Hook_I2C_Ch3_DummySet(void)
{
}
void Hook_I2C_Ch4_DummySet(void)
{
}



void Hook_PollCPU(void)
{
#ifdef WA_CPU_TEMP_ABNORMAL

	if ((u8CPU_RTL_TEMP> u8CPU_TjMax) && (u8CPU_TjMax!=0))
	{
		u8CPU_RTL_TEMP = u8CPU_TEMP_Backup;
	}

#endif
	CpuReadPassTask();
}

void Error_PollCPU(void)
{
	CpuReadFailTask();
}

#if (TEMP_SENSOR_1_SUPPORT)
void NCT7719_ReadLocal_OK(void)
{
}
void NCT7719_ReadLocal_Fail(void)
{
}
void NCT7719_ReadRemot1_OK(void)
{
}
void NCT7719_ReadRemote1_Fail(void)
{
}
void NCT7719_ReadRemot1_L_OK(void)
{
	if ((ThermalIC1_Float == 0x20) || (ThermalIC1_Float == 0x60) || (ThermalIC1_Float == 0xA0) || (ThermalIC1_Float == 0xE0))
	{
		ThermalIC1_Float -= 0x20;
	}
}
void NCT7719_ReadRemote1_L_Fail(void)
{
}
void NCT7719_ReadRemot2_OK(void)
{
}
void NCT7719_ReadRemoe2_Fail(void)
{
}
void NCT7719_ReadRemot2_L_OK(void)
{
	if ((ThermalIC2_Float == 0x20) || (ThermalIC2_Float == 0x60) || (ThermalIC2_Float == 0xA0) || (ThermalIC2_Float == 0xE0))
	{
		ThermalIC2_Float -= 0x20;
	}
}
void NCT7719_ReadRemote2_L_Fail(void)
{
}
#endif

#if (TEMP_SENSOR_2_SUPPORT)
void G788_ReadRemotel_OK(void)
{
}
void G788_ReadRemotel_Fail(void)
{
}

void G788_ReadRemotel_L_OK(void)
{
	if ((ThermalIC3_Float == 0x20) || (ThermalIC3_Float == 0x60) || (ThermalIC3_Float == 0xA0) || (ThermalIC3_Float == 0xE0))
	{
		ThermalIC3_Float -= 0x20;
	}
}
void G788_ReadRemotel_L_Fail(void)
{
}
#endif

void HookWriteChgIC(void)
{
}

void HookChgFail(void)
{
	if (RetryToSetCharger())
	{
		// Hook function of SMBUS fail to set input current
	}
}



#ifdef SMBUS_TOOL_SUPPORT
//----------------------------------------------------------------------------
// SMBus channel table
//----------------------------------------------------------------------------
const SMBUS_COMMAND_SET SMBUS_CH1_DBG_TB[] =
{
	// SMBus protocol   Addr    Cmd     Data address    active flag and variable                                        byte cunt
	{ Cmd_RecvByte,     0x01,   0xFF,   &DB_SMBusData[0],  DB_R,   &u8EC_SMBusFlag1, Hook_SMB1Debug, Error_SMB1Debug,    0x00},
	{ Cmd_SendByte,     0x01,   0xFF,   &DB_SMBusData[0],  DB_S,   &u8EC_SMBusFlag1, Hook_SMB1Debug, Error_SMB1Debug,    0x00},
	{ Cmd_ReadByte,     0x01,   0xFF,   &DB_SMBusData[0],  DB_RB,  &u8EC_SMBusFlag1, Hook_SMB1Debug, Error_SMB1Debug,    0x00},
	{ Cmd_WriteByte,    0x01,   0xFF,   &DB_SMBusData[0],  DB_WB,  &u8EC_SMBusFlag1, Hook_SMB1Debug, Error_SMB1Debug,    0x00},
	{ Cmd_ReadWord,     0x01,   0xFF,   &DB_SMBusData[0],  DB_RW,  &u8EC_SMBusFlag1, Hook_SMB1Debug, Error_SMB1Debug,    0x00},
	{ Cmd_WriteWord,    0x01,   0xFF,   &DB_SMBusData[0],  DB_WW,  &u8EC_SMBusFlag1, Hook_SMB1Debug, Error_SMB1Debug,    0x00},
	{ Cmd_ReadBlock,    0x01,   0xFF,   &DB_SMBusData[0],  DB_RBB, &u8EC_SMBusFlag1, Hook_SMB1Debug, Error_SMB1Debug,    0x00},
	{ Cmd_WriteBlock,   0x01,   0xFF,   &DB_SMBusData[0],  DB_WBB, &u8EC_SMBusFlag1, Hook_SMB1Debug, Error_SMB1Debug,    0x00},
};


const SMBUS_COMMAND_SET SMBUS_CH2_DBG_TB[] =
{
	// SMBus protocol   Addr    Cmd     Data address    active flag and variable                                        byte cunt
	{ Cmd_RecvByte,     0x01,   0xFF,   &DB_SMBusData[0],  DB_R,   &u8EC_SMBusFlag2, Hook_SMB2Debug, Error_SMB2Debug,    0x00},
	{ Cmd_SendByte,     0x01,   0xFF,   &DB_SMBusData[0],  DB_S,   &u8EC_SMBusFlag2, Hook_SMB2Debug, Error_SMB2Debug,    0x00},
	{ Cmd_ReadByte,     0x01,   0xFF,   &DB_SMBusData[0],  DB_RB,  &u8EC_SMBusFlag2, Hook_SMB2Debug, Error_SMB2Debug,    0x00},
	{ Cmd_WriteByte,    0x01,   0xFF,   &DB_SMBusData[0],  DB_WB,  &u8EC_SMBusFlag2, Hook_SMB2Debug, Error_SMB2Debug,    0x00},
	{ Cmd_ReadWord,     0x01,   0xFF,   &DB_SMBusData[0],  DB_RW,  &u8EC_SMBusFlag2, Hook_SMB2Debug, Error_SMB2Debug,    0x00},
	{ Cmd_WriteWord,    0x01,   0xFF,   &DB_SMBusData[0],  DB_WW,  &u8EC_SMBusFlag2, Hook_SMB2Debug, Error_SMB2Debug,    0x00},
	{ Cmd_ReadBlock,    0x01,   0xFF,   &DB_SMBusData[0],  DB_RBB, &u8EC_SMBusFlag2, Hook_SMB2Debug, Error_SMB2Debug,    0x00},
	{ Cmd_WriteBlock,   0x01,   0xFF,   &DB_SMBusData[0],  DB_WBB, &u8EC_SMBusFlag2, Hook_SMB2Debug, Error_SMB2Debug,    0x00},

};

const SMBUS_COMMAND_SET SMBUS_CH3_DBG_TB[] =
{
	// SMBus protocol	Addr	Cmd 	Data address	active flag and variable									byte cunt
	{ Cmd_RecvByte,		0x01,	0xFF,	&DB_SMBusData[0],  DB_R,   &u8EC_SMBusFlag3, Hook_SMB3Debug, Error_SMB3Debug,	 0x00},
	{ Cmd_SendByte,		0x01,	0xFF,	&DB_SMBusData[0],  DB_S,   &u8EC_SMBusFlag3, Hook_SMB3Debug, Error_SMB3Debug,	 0x00},
	{ Cmd_ReadByte,		0x01,	0xFF,	&DB_SMBusData[0],  DB_RB,  &u8EC_SMBusFlag3, Hook_SMB3Debug, Error_SMB3Debug,	 0x00},
	{ Cmd_WriteByte,	0x01,	0xFF,	&DB_SMBusData[0],  DB_WB,  &u8EC_SMBusFlag3, Hook_SMB3Debug, Error_SMB3Debug,	 0x00},
	{ Cmd_ReadWord,		0x01,	0xFF,	&DB_SMBusData[0],  DB_RW,  &u8EC_SMBusFlag3, Hook_SMB3Debug, Error_SMB3Debug,	 0x00},
	{ Cmd_WriteWord,	0x01,	0xFF,	&DB_SMBusData[0],  DB_WW,  &u8EC_SMBusFlag3, Hook_SMB3Debug, Error_SMB3Debug,	 0x00},
	{ Cmd_ReadBlock,	0x01,	0xFF,	&DB_SMBusData[0],  DB_RBB, &u8EC_SMBusFlag3, Hook_SMB3Debug, Error_SMB3Debug,	 0x00},
	{ Cmd_WriteBlock	,0x01,	0xFF,	&DB_SMBusData[0],  DB_WBB, &u8EC_SMBusFlag3, Hook_SMB3Debug, Error_SMB3Debug,	 0x00},

};

#ifdef SMBUS4_SUPPORT

const SMBUS_COMMAND_SET SMBUS_CH4_DBG_TB[] =
{
	// SMBus protocol	Addr	Cmd 	Data address	active flag and variable									byte cunt
	{ Cmd_RecvByte,		0x01,	0xFF,	&DB_SMBusData[0],  DB_R,   &u8EC_SMBusFlag4, Hook_SMB4Debug, Error_SMB4Debug,	 0x00},
	{ Cmd_SendByte,		0x01,	0xFF,	&DB_SMBusData[0],  DB_S,   &u8EC_SMBusFlag4, Hook_SMB4Debug, Error_SMB4Debug,	 0x00},
	{ Cmd_ReadByte,		0x01,	0xFF,	&DB_SMBusData[0],  DB_RB,  &u8EC_SMBusFlag4, Hook_SMB4Debug, Error_SMB4Debug,	 0x00},
	{ Cmd_WriteByte,	0x01,	0xFF,	&DB_SMBusData[0],  DB_WB,  &u8EC_SMBusFlag4, Hook_SMB4Debug, Error_SMB4Debug,	 0x00},
	{ Cmd_ReadWord,		0x01,	0xFF,	&DB_SMBusData[0],  DB_RW,  &u8EC_SMBusFlag4, Hook_SMB4Debug, Error_SMB4Debug,	 0x00},
	{ Cmd_WriteWord,	0x01,	0xFF,	&DB_SMBusData[0],  DB_WW,  &u8EC_SMBusFlag4, Hook_SMB4Debug, Error_SMB4Debug,	 0x00},
	{ Cmd_ReadBlock,	0x01,	0xFF,	&DB_SMBusData[0],  DB_RBB, &u8EC_SMBusFlag4, Hook_SMB4Debug, Error_SMB4Debug,	 0x00},
	{ Cmd_WriteBlock,	0x01,	0xFF,	&DB_SMBusData[0],  DB_WBB, &u8EC_SMBusFlag4, Hook_SMB4Debug, Error_SMB4Debug,	 0x00},

};
#endif
#ifdef SMBUS5_SUPPORT
const SMBUS_COMMAND_SET SMBUS_CH5_DBG_TB[] =
{
	// SMBus protocol	Addr	Cmd 	Data address	active flag and variable									byte cunt
	{ Cmd_RecvByte,		0x01,	0xFF,	&DB_SMBusData[0],  DB_R,   &u8EC_SMBusFlag5, Hook_SMB5Debug, Error_SMB5Debug,	 0x00},
	{ Cmd_SendByte,		0x01,	0xFF,	&DB_SMBusData[0],  DB_S,   &u8EC_SMBusFlag5, Hook_SMB5Debug, Error_SMB5Debug,	 0x00},
	{ Cmd_ReadByte, 	0x01,	0xFF,	&DB_SMBusData[0],  DB_RB,  &u8EC_SMBusFlag5, Hook_SMB5Debug, Error_SMB5Debug,	 0x00},
	{ Cmd_WriteByte,	0x01,	0xFF,	&DB_SMBusData[0],  DB_WB,  &u8EC_SMBusFlag5, Hook_SMB5Debug, Error_SMB5Debug,	 0x00},
	{ Cmd_ReadWord,		0x01,	0xFF,	&DB_SMBusData[0],  DB_RW,  &u8EC_SMBusFlag5, Hook_SMB5Debug, Error_SMB5Debug,	 0x00},
	{ Cmd_WriteWord,	0x01,	0xFF,	&DB_SMBusData[0],  DB_WW,  &u8EC_SMBusFlag5, Hook_SMB5Debug, Error_SMB5Debug,	 0x00},
	{ Cmd_ReadBlock,	0x01,	0xFF,	&DB_SMBusData[0],  DB_RBB, &u8EC_SMBusFlag5, Hook_SMB5Debug, Error_SMB5Debug,	 0x00},
	{ Cmd_WriteBlock,	0x01,	0xFF,	&DB_SMBusData[0],  DB_WBB, &u8EC_SMBusFlag5, Hook_SMB5Debug, Error_SMB5Debug,	 0x00},

};
#endif


#ifdef SMBUS6_SUPPORT
const SMBUS_COMMAND_SET SMBUS_CH6_DBG_TB[] =
{
	// SMBus protocol	Addr	Cmd 	Data address	active flag and variable									byte cunt
	{ Cmd_RecvByte,		0x01,	0xFF,	&DB_SMBusData[0],  DB_R,   &u8EC_SMBusFlag6, Hook_SMB6Debug, Error_SMB6Debug,	 0x00},
	{ Cmd_SendByte,		0x01,	0xFF,	&DB_SMBusData[0],  DB_S,   &u8EC_SMBusFlag6, Hook_SMB6Debug, Error_SMB6Debug,	 0x00},
	{ Cmd_ReadByte, 	0x01,	0xFF,	&DB_SMBusData[0],  DB_RB,  &u8EC_SMBusFlag6, Hook_SMB6Debug, Error_SMB6Debug,	 0x00},
	{ Cmd_WriteByte,	0x01,	0xFF,	&DB_SMBusData[0],  DB_WB,  &u8EC_SMBusFlag6, Hook_SMB6Debug, Error_SMB6Debug,	 0x00},
	{ Cmd_ReadWord,		0x01,	0xFF,	&DB_SMBusData[0],  DB_RW,  &u8EC_SMBusFlag6, Hook_SMB6Debug, Error_SMB6Debug,	 0x00},
	{ Cmd_WriteWord,	0x01,	0xFF,	&DB_SMBusData[0],  DB_WW,  &u8EC_SMBusFlag6, Hook_SMB6Debug, Error_SMB6Debug,	 0x00},
	{ Cmd_ReadBlock,	0x01,	0xFF,	&DB_SMBusData[0],  DB_RBB, &u8EC_SMBusFlag6, Hook_SMB6Debug, Error_SMB6Debug,	 0x00},
	{ Cmd_WriteBlock,	0x01,	0xFF,	&DB_SMBusData[0],  DB_WBB, &u8EC_SMBusFlag6, Hook_SMB6Debug, Error_SMB6Debug,	 0x00},

};
#endif
#endif /*SMBUS_TOOL_SUPPORT*/


//----------------------------------------------------------------------------
// SMBus channe1 table
//----------------------------------------------------------------------------
#if (BAT_CHARGER_SUPPORT)
const SMBUS_COMMAND_SET SMBUS_BAT_TB[] =
{
	// SMBus protocol   Addr            cmd         Date address        		active flag     	Variable           Hook func           Error func
	{ Cmd_ReadWord,     SmBat_Addr,     C_BATSTS,	(UINT8 *) &u16BAT1_Status, 	F_BAT1_Status,      &u8SMBus1_Flag3,   Hook_Status,        Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_TEMP	,	(UINT8 *) &u16BAT1_Temp,    F_BAT1_Temp,      	&u8SMBus1_Flag3,   Hook_Temperature,   Error_BAT1,  0x00    },
	{ Cmd_ReadByte,     SmBat_Addr,     C_RSOC	,	&u8BAT1_RSOC_L,      		F_BAT1_RSOC,      	&u8SMBus1_Flag4,   Hook_RSOC,          Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_DVOLT	,	(UINT8 *) &u16BAT1_DVOLT,   F_BAT1_Dsg_Volt,    &u8SMBus1_Flag3,   Hook_DesignVolt,    Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_DCAP	,	(UINT8 *) &u16BAT1_DCAP,	F_BAT1_Dsg_Cap,     &u8SMBus1_Flag3,   Hook_DesignCap,     Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_RMCAP	,	(UINT8 *) &u16BAT1_RmCap,   F_BAT1_Rem_Cap,     &u8SMBus1_Flag4,   Hook_RMCap,         Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_FCCAP	,	(UINT8 *) &u16BAT1_FCC,   	F_BAT1_Full_Cap,  	&u8SMBus1_Flag4,   Hook_FullCap,       Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_CHG_I	,	(UINT8 *) &u16BAT1_CC,		F_BAT1_Chg_Curr,    &u8SMBus1_Flag3,   Hook_ChgCurrent,    Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_CHG_VOLT,	(UINT8 *) &u16BAT1_CV,   	F_BAT1_Chg_Volt,    &u8SMBus1_Flag3,   Hook_ChgVoltage,    Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_MAX_ERR,	(UINT8 *) &BAT1_MAXERR,  	F_BAT1_Max_Error,  	&u8SMBus1_Flag2,   Hook_Null,      	   Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_CYCLE	,	(UINT8 *) &u16BAT1_CYCLE, 	F_BAT1_Cycle_Count,	&u8SMBus1_Flag4,   Hook_CycleCount,    Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_DATE	,	(UINT8 *) &BAT1_DATE,  		F_BAT1_Date,  	   	&u8SMBus1_Flag2,   Hook_Null,          Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_SPEC	,	(UINT8 *) &BAT1_SPEC,  		F_BAT1_Spec,  	   	&u8SMBus1_Flag2,   Hook_Null,          Error_BAT1,  0x00    },
	{ Cmd_ReadBlock,    SmBat_Addr,     C_DCHEM	,	(UINT8 *) &BAT1_CHEM,  		F_BAT1_Chem,     	&u8SMBus1_Flag2,   Hook_Null,          Error_BAT1,  0x00    },
	{ Cmd_ReadBlock,    SmBat_Addr,     C_DNAME	,	(UINT8 *) &BAT1_DNAME,  	F_BAT1_Dev_Name,    &u8SMBus1_Flag2,   Hook_Null,          Error_BAT1,  0x00    },
	{ Cmd_ReadBlock,    SmBat_Addr,     C_CT_LABEL,	(UINT8 *) &BAT1_CT_LABEL, 	F_BAT1_CT_Label,    &u8SMBus1_Flag2,   Hook_CTLabel,       Error_BAT1,  0x00    },
	{ Cmd_ReadBlock,    SmBat_Addr,     C_MNAME	,	(UINT8 *) &BAT1_MNAME,  	F_BAT1_Mfg_Name,    &u8SMBus1_Flag2,   Hook_ManuName,      Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_SNO	,	(UINT8 *) &u16BAT1_SN,  	F_BAT1_SN,          &u8SMBus1_Flag2,   Hook_SerialNumber,  Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_CURRENT,	(UINT8 *) &u16BAT1_Rate,	F_BAT1_Curr,        &u8SMBus1_Flag3,   Hook_Current,       Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_VOLT	,	(UINT8 *) &u16BAT1_Volt,    F_BAT1_Volt,        &u8SMBus1_Flag3,   Hook_Voltage,       Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_CELL1V,	(UINT8 *) &U16Cell1_Volt,	F_BAT1_Cell1_Volt,  &u8SMBus1_Flag4,   Hook_CellVolt,      Error_Null,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_CELL2V,	(UINT8 *) &u16Cell2_Volt,   F_BAT1_Cell2_Volt,  &u8SMBus1_Flag4,   Hook_CellVolt,      Error_Null,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_CELL3V,	(UINT8 *) &u16Cell3_Volt,   F_BAT1_Cell3_Volt,  &u8SMBus1_Flag4,   Hook_CellVolt,      Error_Null,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_CELL4V,	(UINT8 *) &u16Cell4_Volt,   F_BAT1_Cell4_Volt,  &u8SMBus1_Flag4,   Hook_CellVolt,      Error_Null,  0x00    },
};
#endif

const I2C_COMMAND_SET SMBUS_CH1_I2C_TB[] =
{
	// for reference ,
	// address          Conditionflag   ConditionVar        wr_len  rd_len  prepare_func                hookfunc		    errorfunc
	{ SmBat_Addr,		F_I2C_Test0,	&u8SMBus1_Flag5,	1,		4,		Hook_I2C_Ch1_DummySet,		Hook_I2C1_OK,		Hook_I2C1_FAIL	},
	{ SmBat_Addr,		F_I2C_Test1,	&u8SMBus1_Flag5,	0,		2,		Hook_I2C_Ch1_DummySet,		Hook_I2C1_OK,		Hook_I2C1_FAIL	},
	{ Charger_Addr,		F_I2C_Test2,	&u8SMBus1_Flag5,	3,		0,		Hook_I2C_Ch1_DummySet2,		Hook_I2C1_OK,		Hook_I2C1_FAIL	},
};

extern const SMBUS_COMMAND_SET SMBUS_CHG_TB[];

const SMBUS_CHANNEL_TB_LIST SMBUS_CH1_TBL[] =
{
#ifdef SMBUS_TOOL_SUPPORT
	{smb_tb,	(void*) &SMBUS_CH1_DBG_TB	,sizeof(SMBUS_CH1_DBG_TB)/sizeof(SMBUS_COMMAND_SET)	},
#endif
#if (BAT_CHARGER_SUPPORT)
	{smb_tb,	(void*) &SMBUS_BAT_TB		,sizeof(SMBUS_BAT_TB)/sizeof(SMBUS_COMMAND_SET)		},
	//{smb_tb,	(void*) &SMBUS_CHG_TB		,sizeof(SMBUS_CHG_TB)/sizeof(SMBUS_COMMAND_SET)		},
	{smb_tb,	(void*) &SMBUS_CHG_TB		,SMBUS_CHG_TABLE_SIZE								},
#endif
	{i2c_tb,	(void*) &SMBUS_CH1_I2C_TB	,sizeof(SMBUS_CH1_I2C_TB)/sizeof(I2C_COMMAND_SET)	},
};



//----------------------------------------------------------------------------
// SMBus channe2 table
//----------------------------------------------------------------------------
const SMBUS_COMMAND_SET SMBUS_CPU_SENSOR_TB[] =
{
	{ Cmd_ReadByte,		CPUThermalAddr,	CPURemoteCmd,			&u8CPU_RTL_TEMP,	F_Poll_CPU,					&u8SMBus2_Flag1,	Hook_PollCPU,				Error_PollCPU,				0x00	},
};

const SMBUS_CHANNEL_TB_LIST SMBUS_CH2_TBL[] =
{
	/*  SMBus protocol  Addr        ID Index    Useless             Useless         Useless         Hook ok             Hook Fail       Useless  */
#ifdef SMBUS_TOOL_SUPPORT
	{smb_tb,	(void*) &SMBUS_CH2_DBG_TB	,sizeof(SMBUS_CH2_DBG_TB)/sizeof(SMBUS_COMMAND_SET)		},
#endif
	{smb_tb,	(void*) &SMBUS_CPU_SENSOR_TB,sizeof(SMBUS_CPU_SENSOR_TB)/sizeof(SMBUS_COMMAND_SET)	},
};

//----------------------------------------------------------------------------
// SMBus channe3 table
//----------------------------------------------------------------------------
#if (VGA_TEMP_SENSOR_SUPPORT)
const SMBUS_COMMAND_SET SMBUS_VGA_TEMP_TB[] =
{
	{ Cmd_ReadByte,		VGASensorAddr,	VGASensorCmd,			&u8GPU_Rtl_Temp,	F_Poll_GPU,					&u8SMBus3_Flag1,	Hook_PollVGA,				Error_PollVGA,				0x00    },
};
#endif
#if (TEMP_SENSOR_1_SUPPORT)
const SMBUS_COMMAND_SET SMBUS_TEMP_SENSOR_1_TB[] =
{
	{ Cmd_ReadByte,		NCT7719_Addr,	NCT7719_Remote1_Cmd,	&ThermalIC1_Int,	F_Poll_NCT7719_Remote1,		&u8SMBus3_Flag1,	NCT7719_ReadRemot1_OK,		NCT7719_ReadRemote1_Fail,	0x00	},
	{ Cmd_ReadByte,		NCT7719_Addr,	NCT7719_Remote1_L_Cmd,	&ThermalIC1_Float,	F_Poll_NCT7719_Remote1_L,	&u8SMBus3_Flag1,	NCT7719_ReadRemot1_L_OK,	NCT7719_ReadRemote1_L_Fail, 0x00	},
	{ Cmd_ReadByte,		NCT7719_Addr,	NCT7719_Remote2_Cmd,	&ThermalIC2_Int,	F_Poll_NCT7719_Remote2,		&u8SMBus3_Flag1,	NCT7719_ReadRemot2_OK,		NCT7719_ReadRemoe2_Fail,	0x00	},
	{ Cmd_ReadByte,		NCT7719_Addr,	NCT7719_Remote2_L_Cmd,	&ThermalIC2_Float,	F_Poll_NCT7719_Remote1_L,	&u8SMBus3_Flag1,	NCT7719_ReadRemot2_L_OK,	NCT7719_ReadRemote2_L_Fail, 0x00	},
};
#endif
#if (TEMP_SENSOR_2_SUPPORT)
const SMBUS_COMMAND_SET SMBUS_TEMP_SENSOR_2_TB[] =
{
	{ Cmd_ReadByte, 	G788_Addr,		G788_Remote1_Cmd,		&ThermalIC3_Int,	F_Poll_G788_Remote,			&u8SMBus3_Flag1,	G788_ReadRemotel_OK,		G788_ReadRemotel_Fail,		0x00	},
	{ Cmd_ReadByte, 	G788_Addr,		G788_Remote1_L_Cmd, 	&ThermalIC3_Float,	F_Poll_G788_Remote_L,		&u8SMBus3_Flag1,	G788_ReadRemotel_L_OK,		G788_ReadRemotel_L_Fail,	0x00	},
};
#endif

const SMBUS_COMMAND_SET SMBUS_HDMI_REDRIVER_TB[] =
{
	{ Cmd_WriteByte,	ANX74XX_ADDR,	ANX74XX_OP_CMD1,	&ANX74XX_DATA[1],	F_ANX74XX_OP1,	&u8SMBus3_Flag2,	Anx74xxOpMode1_OK,		Anx74xxOpMode_Fail,		0x00	},
	{ Cmd_WriteByte,	ANX74XX_ADDR,	ANX74XX_OP_CMD2,	&ANX74XX_DATA[2],	F_ANX74XX_OP2,	&u8SMBus3_Flag2,	Anx74xxOpMode2_OK,		Anx74xxOpMode_Fail, 	0x00	},
	{ Cmd_WriteByte,	ANX74XX_ADDR,	ANX74XX_OP_CMD3,	&ANX74XX_DATA[3],	F_ANX74XX_OP3,	&u8SMBus3_Flag2,	Anx74xxOpMode3_OK,		Anx74xxOpMode_Fail,		0x00	},
	{ Cmd_WriteByte,	ANX74XX_ADDR,	ANX74XX_WR_DATA,	&ANX74XX_DATA[1],	F_ANX74XX_WR1,	&u8SMBus3_Flag2,	Anx74xxWriteMode1_OK,	Anx74xxWriteMode_Fail,	0x00	},
	{ Cmd_WriteByte,	ANX74XX_ADDR,	ANX74XX_REG_ADDR,	&ANX74XX_DATA[2],	F_ANX74XX_WR2,	&u8SMBus3_Flag2,	Anx74xxWriteMode2_OK,	Anx74xxWriteMode_Fail, 	0x00	},
	{ Cmd_WriteByte,	ANX74XX_ADDR,	ANX74XX_OP_RD_WR,	&ANX74XX_DATA[3],	F_ANX74XX_WR3,	&u8SMBus3_Flag2,	Anx74xxWriteMode3_OK,	Anx74xxWriteMode_Fail,	0x00	},
	{ Cmd_WriteByte,	ANX74XX_ADDR,	ANX74XX_REG_ADDR,	&ANX74XX_DATA[1],	F_ANX74XX_RD1,	&u8SMBus3_Flag3,	Anx74xxReadMode1_OK,	Anx74xxReadMode_Fail,	0x00	},
	{ Cmd_WriteByte,	ANX74XX_ADDR,	ANX74XX_OP_RD_WR,	&ANX74XX_DATA[2],	F_ANX74XX_RD2,	&u8SMBus3_Flag3,	Anx74xxReadMode2_OK,	Anx74xxReadMode_Fail, 	0x00	},
	{ Cmd_ReadByte,		ANX74XX_ADDR,	AMX74XX_RD_DATA,	&ANX74XX_DATA[3],	F_ANX74XX_RD3,	&u8SMBus3_Flag3,	Anx74xxReadMode3_OK,	Anx74xxReadMode_Fail,	0x00	},
};


const SMBUS_CHANNEL_TB_LIST SMBUS_CH3_TBL[] =
{
#ifdef SMBUS_TOOL_SUPPORT
	{smb_tb,	(void*) &SMBUS_CH3_DBG_TB		,sizeof(SMBUS_CH3_DBG_TB)/sizeof(SMBUS_COMMAND_SET)			},
#endif
#if (VGA_TEMP_SENSOR_SUPPORT)
	{smb_tb,	(void*) &SMBUS_VGA_TEMP_TB		,sizeof(SMBUS_VGA_TEMP_TB)/sizeof(SMBUS_COMMAND_SET)		},
#endif
#if (TEMP_SENSOR_1_SUPPORT)
	{smb_tb,	(void*) &SMBUS_TEMP_SENSOR_1_TB	,sizeof(SMBUS_TEMP_SENSOR_1_TB)/sizeof(SMBUS_COMMAND_SET)	},
#endif
#if (TEMP_SENSOR_2_SUPPORT)
	{smb_tb,	(void*) &SMBUS_TEMP_SENSOR_2_TB	,sizeof(SMBUS_TEMP_SENSOR_2_TB)/sizeof(SMBUS_COMMAND_SET)	},
#endif
	{smb_tb,	(void*) &SMBUS_HDMI_REDRIVER_TB	,sizeof(SMBUS_HDMI_REDRIVER_TB)/sizeof(SMBUS_COMMAND_SET)	},

};

//----------------------------------------------------------------------------
// SMBus channe4 table
//----------------------------------------------------------------------------
#ifdef HP_GSENSOR
const SMBUS_COMMAND_SET SMBUS_GGSENSR_TBL[] =
{
	{ Cmd_ReadByte,	AccelAddr,	OutX,		&u8GS_OutX,		F_Poll_GSensor_X,	&u8SMBus2_Flag1,	Hook_GSX,	Error_GS,	0x00	},
	{ Cmd_ReadByte,	AccelAddr,	OutY,		&u8GS_OutY,		F_Poll_GSensor_Y,	&u8SMBus2_Flag1,	Hook_GSY,	Error_GS,	0x00	},
	{ Cmd_ReadByte,	AccelAddr,	OutZ,		&u8GS_OutZ,		F_Poll_GSensor_Z,	&u8SMBus2_Flag1,	Hook_GSZ,	Error_GS,	0x00	},
	{ Cmd_ReadByte,	AccelAddr,	INT2_SRC,	&u8GS_INT2_SRC,	F_Poll_GSensor_Int,	&u8SMBus2_Flag1,	Hook_GSINT,	Error_GS,	0x00	},
};
#endif

#ifdef SMBUS4_SUPPORT
//----------------------------------------------------------------------------
// SMBus channe4 table
//----------------------------------------------------------------------------
const SMBUS_CHANNEL_TB_LIST SMBUS_CH4_TBL[] =
{
#ifdef SMBUS_TOOL_SUPPORT
	{smb_tb,	(void*) &SMBUS_CH4_DBG_TB	,sizeof(SMBUS_CH4_DBG_TB)/sizeof(SMBUS_COMMAND_SET)		},
#endif
#ifdef HP_GSENSOR
	{smb_tb,	(void*) &SMBUS_GGSENSR_TBL	,sizeof(SMBUS_GGSENSR_TBL)/sizeof(SMBUS_COMMAND_SET)	},
#endif
};
#endif


//----------------------------------------------------------------------------
// SMBus channe5 table
//----------------------------------------------------------------------------
#ifdef SMBUS5_SUPPORT
const SMBUS_CHANNEL_TB_LIST SMBUS_CH5_TBL[] =
{
#ifdef SMBUS_TOOL_SUPPORT
	{smb_tb,	(void*) &SMBUS_CH5_DBG_TB	,sizeof(SMBUS_CH5_DBG_TB)/sizeof(SMBUS_COMMAND_SET)		},
#endif
};
#endif



#ifdef SMBUS6_SUPPORT
const SMBUS_CHANNEL_TB_LIST SMBUS_CH6_TBL[] =
{
#ifdef SMBUS_TOOL_SUPPORT
	{smb_tb,	(void*) &SMBUS_CH6_DBG_TB	,sizeof(SMBUS_CH6_DBG_TB)/sizeof(SMBUS_COMMAND_SET)		},
#endif
};
#endif

const void* get_smb_service_cmd(UINT8 channel,UINT8 index,UINT8 *type)
{
	UINT8 i,j,k;
	UINT8 smb_table_size;
	UINT8 list_size;
	const SMBUS_CHANNEL_TB_LIST *smb_ch_tb;
	*type = unknow_tb;
	smb_table_size = 0;
	smb_ch_tb = NULL;
	list_size = 0;

	if (channel == SMbusCh1)
	{
		smb_ch_tb = (SMBUS_CHANNEL_TB_LIST*)&SMBUS_CH1_TBL;
		smb_table_size = u8SMBus1_TableSize;
		list_size = (sizeof(SMBUS_CH1_TBL)/sizeof(SMBUS_CHANNEL_TB_LIST));
	}

	if (channel == SMbusCh2)
	{
		smb_ch_tb = (SMBUS_CHANNEL_TB_LIST*)&SMBUS_CH2_TBL;
		smb_table_size = u8SMBus2_TableSize;
		list_size = (sizeof(SMBUS_CH2_TBL)/sizeof(SMBUS_CHANNEL_TB_LIST));
	}

	if (channel == SMbusCh3)
	{
		smb_ch_tb = (SMBUS_CHANNEL_TB_LIST*)&SMBUS_CH3_TBL;
		smb_table_size = u8SMBus3_TableSize;
		list_size = (sizeof(SMBUS_CH3_TBL)/sizeof(SMBUS_CHANNEL_TB_LIST));
	}

	if (channel == SMbusCh4)
	{
#ifdef SMBUS4_SUPPORT
		smb_ch_tb = (SMBUS_CHANNEL_TB_LIST*)&SMBUS_CH4_TBL;
		smb_table_size = u8SMBus4_TableSize;
		list_size = (sizeof(SMBUS_CH4_TBL)/sizeof(SMBUS_CHANNEL_TB_LIST));
#endif
	}

	if (channel == SMbusCh5)
	{
#ifdef SMBUS5_SUPPORT
		smb_ch_tb = (SMBUS_CHANNEL_TB_LIST*)&SMBUS_CH5_TBL;
		smb_table_size = u8SMBus5_TableSize;
		list_size = (sizeof(SMBUS_CH5_TBL)/sizeof(SMBUS_CHANNEL_TB_LIST));
#endif
	}

	if (channel == SMbusCh6)
	{
#ifdef SMBUS6_SUPPORT
		smb_ch_tb = (SMBUS_CHANNEL_TB_LIST*)&SMBUS_CH6_TBL;
		smb_table_size = u8SMBus6_TableSize;
		list_size = (sizeof(SMBUS_CH6_TBL)/sizeof(SMBUS_CHANNEL_TB_LIST));
#endif
	}

	if ((smb_table_size==0)||(list_size==0)||(smb_ch_tb==NULL)||(index>=smb_table_size))
	{
		return NULL;
	}

	j = smb_ch_tb[0].tbsize ;
	k = index;

	for (i = 0 ; i < list_size ; i++)
	{
		if (index>=j)
		{
			j+=smb_ch_tb[i+1].tbsize;
			k-=smb_ch_tb[i].tbsize;
		}
		else
		{
			if (smb_ch_tb[i].type == smb_tb)
			{
				*type = smb_tb;
				return (void*)&(((SMBUS_COMMAND_SET*)smb_ch_tb[i].ptr)[k]);
			}
			else if (smb_ch_tb[i].type == i2c_tb)
			{
				*type = i2c_tb;
				return (void*)&(((I2C_COMMAND_SET*)smb_ch_tb[i].ptr)[k]);
			}
		}
	}

	return NULL;
}


/************************************************************************************

force_index BIT7 = 0
  => search channel addr match  as index start.

force_index BIT7 = 1
  => fource use this value as index start




*************************************************************************************/
void set_smbus_center_dev_quick_service(UINT8 channel, UINT8 addr,UINT8 force_index)
{
	UINT8 i,j;
	UINT8 smb_table_size;
	UINT8 list_size;
	const SMBUS_CHANNEL_TB_LIST *smb_ch_tb;
	smb_table_size = 0;

	if (channel == SMbusCh1)
	{
		smb_ch_tb = (SMBUS_CHANNEL_TB_LIST*)&SMBUS_CH1_TBL;
		smb_table_size = u8SMBus1_TableSize;
		list_size = (sizeof(SMBUS_CH1_TBL)/sizeof(SMBUS_CHANNEL_TB_LIST));
		Tmp_XPntr2 = (unsigned char *)&SMBus1_Center_Quick_idx;
	}

	if (channel == SMbusCh2)
	{
		smb_ch_tb = (SMBUS_CHANNEL_TB_LIST*)&SMBUS_CH2_TBL;
		smb_table_size = u8SMBus2_TableSize;
		list_size = (sizeof(SMBUS_CH2_TBL)/sizeof(SMBUS_CHANNEL_TB_LIST));
		Tmp_XPntr2 = (unsigned char *)&SMBus2_Center_Quick_idx;
	}

	if (channel == SMbusCh3)
	{
		smb_ch_tb = (SMBUS_CHANNEL_TB_LIST*)&SMBUS_CH3_TBL;
		smb_table_size = u8SMBus3_TableSize;
		list_size = (sizeof(SMBUS_CH3_TBL)/sizeof(SMBUS_CHANNEL_TB_LIST));
		Tmp_XPntr2 = (unsigned char *)&SMBus3_Center_Quick_idx;
	}

	if (channel == SMbusCh4)
	{
#ifdef SMBUS4_SUPPORT
		smb_ch_tb = (SMBUS_CHANNEL_TB_LIST*)&SMBUS_CH4_TBL;
		smb_table_size = u8SMBus4_TableSize;
		list_size = (sizeof(SMBUS_CH4_TBL)/sizeof(SMBUS_CHANNEL_TB_LIST));
		Tmp_XPntr2 = (unsigned char *)&SMBus4_Center_Quick_idx;
#else
		return ;
#endif
	}

	if (channel == SMbusCh5)
	{
#ifdef SMBUS5_SUPPORT
		smb_ch_tb = (SMBUS_CHANNEL_TB_LIST*)&SMBUS_CH5_TBL;
		smb_table_size = u8SMBus5_TableSize;
		list_size = (sizeof(SMBUS_CH5_TBL)/sizeof(SMBUS_CHANNEL_TB_LIST));
		Tmp_XPntr2 = (unsigned char *)&SMBus5_Center_Quick_idx;
#else
		return ;
#endif
	}

	if (channel == SMbusCh6)
	{
#ifdef SMBUS6_SUPPORT
		smb_ch_tb = (SMBUS_CHANNEL_TB_LIST*)&SMBUS_CH6_TBL;
		smb_table_size = u8SMBus6_TableSize;
		list_size = (sizeof(SMBUS_CH6_TBL)/sizeof(SMBUS_CHANNEL_TB_LIST));
		Tmp_XPntr2 = (unsigned char *)&SMBus6_Center_Quick_idx;
#else
		return ;
#endif
	}

	if ((force_index&CenterQuick))
	{
		if ((force_index&0x7f)>=smb_table_size)
		{
			return;
		}

		*Tmp_XPntr2 = force_index;
		return;
	}

	j = 0;

	for (i = 0 ; i < list_size ; i++)
	{
		if (smb_ch_tb[i].type == smb_tb)
		{
			if (((SMBUS_COMMAND_SET*)smb_ch_tb[i].ptr)[0].address == addr)
			{
				*Tmp_XPntr2 = (CenterQuick)+j;
				return ;
			}
		}
		else if (smb_ch_tb[i].type == i2c_tb)
		{
			if (((I2C_COMMAND_SET*)smb_ch_tb[i].ptr)[0].address == addr)
			{
				*Tmp_XPntr2 = (CenterQuick)+j;
				return ;
			}
		}

		j += smb_ch_tb[i].tbsize;
	}
}

void chk_smbus_center_dev_quick_service(UINT8 channel)
{
	if (channel == SMbusCh1)
	{
		Tmp_XPntr2 = (unsigned char *)&SMBus1_Center_Quick_idx;
	}

	if (channel == SMbusCh2)
	{
		Tmp_XPntr2 = (unsigned char *)&SMBus2_Center_Quick_idx;
	}

	if (channel == SMbusCh3)
	{
		Tmp_XPntr2 = (unsigned char *)&SMBus3_Center_Quick_idx;
	}

	if (channel == SMbusCh4)
	{
		Tmp_XPntr2 = (unsigned char *)&SMBus4_Center_Quick_idx;
	}

	if (channel == SMbusCh5)
	{
		Tmp_XPntr2 = (unsigned char *)&SMBus5_Center_Quick_idx;
	}

	if (channel == SMbusCh6)
	{
		Tmp_XPntr2 = (unsigned char *)&SMBus6_Center_Quick_idx;
	}

	if (*Tmp_XPntr2&CenterQuick)
	{
		*SMBUS_CTRL_TBL[channel].index = (*Tmp_XPntr2&0x7F);
		*Tmp_XPntr2 = 0;
	}
}


//----------------------------------------------------------------------------
// [rblk_bcis] the byte count of read smbus read block protocol
//----------------------------------------------------------------------------
void Hook_GetSMBusReadBlockByteCount(UINT8 rblk_bc)
{
	/* For ACPI SMBus EC SMB1 Block Count register */
	u8SMbus_Byte_Count = rblk_bc;
	/* 3C17 Battery Counterfeit */
}

//----------------------------------------------------------------------------
// To clear SMBus channel 2 variables
//----------------------------------------------------------------------------
void ClearSMBus2Variables(void)
{
	/* SM BUS #0 */
	/* no need to clear */
	/* SM BUS #1 */
	if (u8SMBus2_InUsing)
	{
		if (IS_MASK_SET(SMBus_CenterI2cBufLock,CenterBufLock) && ((SMBus_CenterI2cBufLock&0x7F)==SMbusCh2))
		{
			SMBus_CenterI2cBufLock = 0;
		}
	}

	u8SMBus2_Flag1 = 0x00;
	u8SMBus2_Flag2 = 0x00;
	CLEAR_MASK(IER1,Int_SMBUS1);
	ISR1 = Int_SMBUS1;
	u8Service_SMBus2=0;
	u8SMBus2_InUsing=0;
	u8I2C2_Wr_Len=0x00;
	u8SMBus2_Counter=0x00;
	u8SMBus2_Index=0x00;
	/* SM BUS #2 */

	/* SM BUS #3 */
	if (u8SMBus4_InUsing)
	{
		if (IS_MASK_SET(SMBus_CenterI2cBufLock,CenterBufLock) && ((SMBus_CenterI2cBufLock&0x7F)==SMbusCh4))
		{
			SMBus_CenterI2cBufLock = 0;
		}
	}

	CLEAR_MASK(IER0,Int_SMBUS3);
	IER0 = Int_SMBUS3;
	u8Service_SMBus4=0;
	u8SMBus4_InUsing=0;
	u8I2C4_Wr_Len=0x00;
	u8SMBus4_Counter=0x00;
	u8SMBus4_Index=0x00;
}

//----------------------------------------------------------------------------
// SMBus Center Variables
//----------------------------------------------------------------------------
const SMBUS_CENTER_CONTROL SMBUS_CTRL_TBL[] =
{
	{   &u8SMBus1_Index,  &u8SMBus1_Counter,  &u8I2C1_Wr_Len, &u8SMBus1_InUsing,  &u8SMBus1_TableSize, &u8Service_SMBus1,   service_smbusX  },
	{   &u8SMBus2_Index,  &u8SMBus2_Counter,  &u8I2C2_Wr_Len, &u8SMBus2_InUsing,  &u8SMBus2_TableSize, &u8Service_SMBus2,   service_smbusX  },
	{   &u8SMBus3_Index,  &u8SMBus3_Counter,  &u8I2C3_Wr_Len, &u8SMBus3_InUsing,  &u8SMBus3_TableSize, &u8Service_SMBus3,   service_smbusX  },
	{   &u8SMBus4_Index,  &u8SMBus4_Counter,  &u8I2C4_Wr_Len, &u8SMBus4_InUsing,  &u8SMBus4_TableSize, &u8Service_SMBus4,   service_smbusX  },
	{	&u8SMBus5_Index,  &u8SMBus5_Counter,  &u8I2C5_Wr_Len, &u8SMBus5_InUsing,  &u8SMBus5_TableSize, &u8Service_SMBus5,	service_smbusX	},
	{	&u8SMBus6_Index,  &u8SMBus6_Counter,  &u8I2C6_Wr_Len, &u8SMBus6_InUsing,  &u8SMBus6_TableSize, &u8Service_SMBus6,	service_smbusX	},

};

const SMBUS_CENTER_RESULT_STRC SMBUS_CENTER_RESULT_TB[] =
{
	{&uSmbusX_Status,SMBus1_OK	,  SMBus1_Fail },
	{&uSmbusX_Status,SMBus2_OK,  SMBus2_Fail },
	{&uSmbusX_Status,SMBus3_OK,  SMBus3_Fail },
	{&uSmbusX_Status,SMBus4_OK,  SMBus4_Fail },
	{&uSmbusX2_Status,SMBus5_OK,  SMBus5_Fail },
	{&uSmbusX2_Status,SMBus6_OK,  SMBus6_Fail },

};

const SMBUS_CENTER_I2C_BUF_TBL SMB_CENTER_I2C_INFO_TB[] =
{
	{SMBus1_BlockPtr,SMBus1_BlockPtr2,&u8I2C1_Wr_Len,&u8I2C1_Rd_Len,I2C_CENTER_WR_BUFFER,I2C_CENTER_RD_BUFFER },
	{SMBus2_BlockPtr,SMBus2_BlockPtr2,&u8I2C2_Wr_Len,&u8I2C2_Rd_Len,I2C_CENTER_WR_BUFFER,I2C_CENTER_RD_BUFFER },
	{SMBus3_BlockPtr,SMBus3_BlockPtr2,&u8I2C3_Wr_Len,&u8I2C3_Rd_Len,I2C_CENTER_WR_BUFFER,I2C_CENTER_RD_BUFFER },
	{SMBus4_BlockPtr,SMBus4_BlockPtr2,&u8I2C4_Wr_Len,&u8I2C4_Rd_Len,I2C_CENTER_WR_BUFFER,I2C_CENTER_RD_BUFFER },
	{SMBus5_BlockPtr,SMBus5_BlockPtr2,&u8I2C5_Wr_Len,&u8I2C5_Rd_Len,I2C_CENTER_WR_BUFFER,I2C_CENTER_RD_BUFFER },
	{SMBus6_BlockPtr,SMBus6_BlockPtr2,&u8I2C6_Wr_Len,&u8I2C6_Rd_Len,I2C_CENTER_WR_BUFFER,I2C_CENTER_RD_BUFFER },
};

//----------------------------------------------------------------------------
// To calculate smbus table size.
//----------------------------------------------------------------------------
void CheckSMBusTableSize(void)
{
	int i ;
	u8SMBus1_TableSize = 0;
	u8SMBus2_TableSize = 0;
	u8SMBus3_TableSize = 0;
	u8SMBus4_TableSize = 0;
	u8SMBus5_TableSize = 0;
	u8SMBus6_TableSize = 0;
	u8SMBus_SelectChnALL = 0;
#ifdef SMBUS1_SUPPORT

	for (i = 0 ; i < (sizeof(SMBUS_CH1_TBL)/sizeof(SMBUS_CHANNEL_TB_LIST)) ; i++)
	{
		u8SMBus1_TableSize +=SMBUS_CH1_TBL[i].tbsize;
	}

	u8SMBus_SelectChnALL|= (1 << 0);
#endif
#ifdef SMBUS2_SUPPORT

	for (i = 0 ; i < (sizeof(SMBUS_CH2_TBL)/sizeof(SMBUS_CHANNEL_TB_LIST)) ; i++)
	{
		u8SMBus2_TableSize +=SMBUS_CH2_TBL[i].tbsize;
	}

	u8SMBus_SelectChnALL|= (1 << 1);
#endif
#ifdef SMBUS3_SUPPORT

	for (i = 0 ; i < (sizeof(SMBUS_CH3_TBL)/sizeof(SMBUS_CHANNEL_TB_LIST)) ; i++)
	{
		u8SMBus3_TableSize +=SMBUS_CH3_TBL[i].tbsize;
	}

	u8SMBus_SelectChnALL|= (1 << 2);
#endif
#ifdef SMBUS4_SUPPORT

	for (i = 0 ; i < (sizeof(SMBUS_CH4_TBL)/sizeof(SMBUS_CHANNEL_TB_LIST)) ; i++)
	{
		u8SMBus4_TableSize +=SMBUS_CH4_TBL[i].tbsize;
	}

	u8SMBus_SelectChnALL|= (1 << 3);
#endif
#ifdef SMBUS5_SUPPORT

	for (i = 0 ; i < (sizeof(SMBUS_CH5_TBL)/sizeof(SMBUS_CHANNEL_TB_LIST)) ; i++)
	{
		u8SMBus5_TableSize +=SMBUS_CH5_TBL[i].tbsize;
	}

	u8SMBus_SelectChnALL|= (1 << 4);
#endif
	//#ifndef SUPPORT_DYNAMIC_SWITCH_SMB_CONTROLLER
#ifdef SMBUS6_SUPPORT

	for (i = 0 ; i < (sizeof(SMBUS_CH6_TBL)/sizeof(SMBUS_CHANNEL_TB_LIST)) ; i++)
	{
		u8SMBus6_TableSize +=SMBUS_CH6_TBL[i].tbsize;
	}

	u8SMBus_SelectChnALL|= (1 << 5);
#endif
}


//----------------------------------------------------------------------------
// To service SMBus
//----------------------------------------------------------------------------
void service_smbus(void)
{
	if (u8Service_SMBus1==SMBus_NeedService)
	{
		u8Service_SMBus1=SMBus_ClearService;
#ifdef SMBUS1_SUPPORT
		service_smbusX(SMbusCh1);
#endif
	}

	if (u8Service_SMBus2==SMBus_NeedService)
	{
		u8Service_SMBus2=SMBus_ClearService;
#ifdef SMBUS2_SUPPORT
		service_smbusX(SMbusCh2);
#endif
	}

	if (u8Service_SMBus3==SMBus_NeedService)
	{
		u8Service_SMBus3=SMBus_ClearService;
#ifdef SMBUS3_SUPPORT
		service_smbusX(SMbusCh3);
#endif
	}

	if (u8Service_SMBus4==SMBus_NeedService)
	{
		u8Service_SMBus4=SMBus_ClearService;
#ifdef SMBUS4_SUPPORT
		service_smbusX(SMbusCh4);
#endif
	}

	if (u8Service_SMBus5==SMBus_NeedService)
	{
		u8Service_SMBus5=SMBus_ClearService;
#ifdef SMBUS5_SUPPORT
		service_smbusX(SMbusCh5);
#endif
	}

	if (u8Service_SMBus6==SMBus_NeedService)
	{
		u8Service_SMBus6=SMBus_ClearService;
#ifdef SMBUS6_SUPPORT
		service_smbusX(SMbusCh6);
#endif
	}
}




//----------------------------------------------------------------------------
// SMBus channelx service function
//----------------------------------------------------------------------------
void SMBusCenterSelection(UINT8 channel)
{
	UINT8 cnt;
	UINT8 tempSMBusindex;
	UINT8 smbus_cmd;
	UINT8 smbus_address;
	UINT8 *smbus_data;
	UINT8 smbus_Bcunt;
	UINT8 smbus_flag;
	UINT8 smbus_protocol;
	UINT8 table_type;
	const void *ptr;
	const SMBUS_COMMAND_SET *smb_cmd_tb_ptr;
	const I2C_COMMAND_SET *i2c_cmd_tb_ptr;
	tempSMBusindex = *SMBUS_CTRL_TBL[channel].index;

	if (*SMBUS_CTRL_TBL[channel].inusing !=0x00)
	{
		(*SMBUS_CTRL_TBL[channel].timeout)++;

		if ((*SMBUS_CTRL_TBL[channel].timeout) > 50)
		{
			/* TotalSMBusChannel x 50 ms */
			ResetSMBus(channel);
			ptr = get_smb_service_cmd(channel,tempSMBusindex,&table_type);

			if (table_type == smb_tb)
			{
				smb_cmd_tb_ptr = (SMBUS_COMMAND_SET*)ptr;
				/* Keep OEM service flag when smbus access fail */
				//CLEAR_MASK(*smb_cmd_tb_ptr->ConditionVar, smb_cmd_tb_ptr->Conditionflag);
				smb_cmd_tb_ptr->errorfunc();
			}
			else if (table_type == i2c_tb)
			{
				i2c_cmd_tb_ptr = (I2C_COMMAND_SET*)ptr;
				/* Keep OEM service flag when smbus access fail */
				//CLEAR_MASK(*i2c_cmd_tb_ptr->ConditionVar, i2c_cmd_tb_ptr->Conditionflag);
				i2c_cmd_tb_ptr->errorfunc();
			}
			else
			{
			}

			*SMBUS_CTRL_TBL[channel].inusing = 0x00;
			tempSMBusindex++;

			if (tempSMBusindex >= *SMBUS_CTRL_TBL[channel].tablesize)
			{
				tempSMBusindex=0x00;
			}

			if (table_type == i2c_tb)
			{
				SMBus_CenterI2cBufLock = 0;
			}
		}

		*SMBUS_CTRL_TBL[channel].index = tempSMBusindex;
	}
	else
	{
		//chk_smbus_center_dev_quick_service(channel);
		//tempSMBusindex = *SMBUS_CTRL_TBL[channel].index;
		*SMBUS_CTRL_TBL[channel].timeout = 0x00; /* Clear time-out flag. */
		smbus_flag = 0x00;              /* Pre-clear need service flag. */
		cnt = 0;
#ifndef FORCE_SEARCH_NEXT
		ptr = get_smb_service_cmd(channel,tempSMBusindex,&table_type);

		if (table_type == smb_tb)
		{
			smb_cmd_tb_ptr = (SMBUS_COMMAND_SET*)ptr;

			if (IS_MASK_SET(*smb_cmd_tb_ptr->ConditionVar, smb_cmd_tb_ptr->Conditionflag))
			{
				smbus_flag=0x01;    /* Need service. */
			}
		}
		else if (table_type == i2c_tb)
		{
			i2c_cmd_tb_ptr = (I2C_COMMAND_SET*)ptr;

			if (IS_MASK_SET(*i2c_cmd_tb_ptr->ConditionVar, i2c_cmd_tb_ptr->Conditionflag))
			{
				smbus_flag=0x01;    /* Need service. */
			}
		}

#else

		do
		{
			ptr = get_smb_service_cmd(channel,tempSMBusindex,&table_type);

			if (table_type == smb_tb)
			{
				smb_cmd_tb_ptr = (SMBUS_COMMAND_SET*)ptr;

				if (IS_MASK_SET(*smb_cmd_tb_ptr->ConditionVar, smb_cmd_tb_ptr->Conditionflag))
				{
					smbus_flag=0x01;	/* Need service. */
				}
			}
			else if (table_type == i2c_tb)
			{
				i2c_cmd_tb_ptr = (I2C_COMMAND_SET*)ptr;

				if (IS_MASK_SET(*i2c_cmd_tb_ptr->ConditionVar, i2c_cmd_tb_ptr->Conditionflag))
				{
					smbus_flag=0x01;	/* Need service. */
				}
			}

			if (smbus_flag==0x00)			/* Don't need service. */
			{
				cnt++;
				tempSMBusindex++;			/* next step. */

				if (tempSMBusindex >= *SMBUS_CTRL_TBL[channel].tablesize)
				{
					tempSMBusindex=0x00;
				}
			}
			else
			{
				*SMBUS_CTRL_TBL[channel].index = tempSMBusindex;
			}
		}
		while ((cnt<*SMBUS_CTRL_TBL[channel].tablesize)&&(!smbus_flag));

#endif

		if (smbus_flag==0x00)           /* Don't need service. */
		{
#ifndef FORCE_SEARCH_NEXT
			tempSMBusindex++;           /* next step. */

			if (tempSMBusindex >= *SMBUS_CTRL_TBL[channel].tablesize)
			{
				tempSMBusindex=0x00;
			}

#else
			tempSMBusindex=0x00;
#endif
			*SMBUS_CTRL_TBL[channel].index = tempSMBusindex;
		}
		else
		{
			*SMBUS_CTRL_TBL[channel].inusing = 0x01;
			*asSMBus[channel].SMBusCTL=0x00;    /* stop transaction */
			*asSMBus[channel].SMBusSTA=0xFE;    /* clear bits */

			/*
			 * setup smbus protocol
			 */

			if (table_type == smb_tb)
			{
				smbus_protocol = smb_cmd_tb_ptr->protocol;
				smbus_cmd = smb_cmd_tb_ptr->cmd;
				smbus_address = smb_cmd_tb_ptr->address;
				smbus_data = smb_cmd_tb_ptr->smbdata;
				smbus_Bcunt = smb_cmd_tb_ptr->Bcunt;
			}
			else if (table_type == i2c_tb)
			{
				smbus_protocol = Cmd_I2cCompatible;
				smbus_address = i2c_cmd_tb_ptr->address;
				//u8I2C1_Wr_Len  = i2c_cmd_tb_ptr->wr_len;
				//u8I2C1_Rd_Len = i2c_cmd_tb_ptr->rd_len;
				//if (u8I2C1_Wr_Len ==0 && u8I2C1_Rd_Len == 0)

				if ((SMBus_CenterI2cBufLock!=0)||(i2c_cmd_tb_ptr->wr_len ==0 && i2c_cmd_tb_ptr->rd_len == 0))
				{
					*SMBUS_CTRL_TBL[channel].inusing = 0x00;
					tempSMBusindex++;           /* next step. */

					if (tempSMBusindex >= *SMBUS_CTRL_TBL[channel].tablesize)
					{
						tempSMBusindex=0x00;
					}

					*SMBUS_CTRL_TBL[channel].index = tempSMBusindex;
					return;
				}
				else
				{
					*SMB_CENTER_I2C_INFO_TB[channel].i2c_wr_len = i2c_cmd_tb_ptr->wr_len;
					*SMB_CENTER_I2C_INFO_TB[channel].i2c_rd_len = i2c_cmd_tb_ptr->rd_len;
					i2c_cmd_tb_ptr->prepare_func();
					//SMBus1_BlockPtr[0]  = (volatile unsigned long)(&i2C_Ch1WrBuf[0]);
					//SMBus1_BlockPtr2[0] = (volatile unsigned long)(&i2C_Ch1RdBuf[0]);
					*SMB_CENTER_I2C_INFO_TB[channel].i2c_wr_blk_ptr = SMB_CENTER_I2C_INFO_TB[channel].i2c_wr_buf;
					*SMB_CENTER_I2C_INFO_TB[channel].i2c_rd_blk_ptr = SMB_CENTER_I2C_INFO_TB[channel].i2c_rd_buf;

					if (table_type == i2c_tb)
					{
						SMBus_CenterI2cBufLock = (channel)|CenterBufLock;
					}
				}
			}

			if (smbus_protocol==Cmd_WriteBlock)
			{
				if (smbus_address==0x01)
				{
					*SMB_CENTER_I2C_INFO_TB[channel].i2c_wr_blk_ptr = DB_SMBusData;
				}
				else
				{
					*SMB_CENTER_I2C_INFO_TB[channel].i2c_wr_blk_ptr = smbus_data;
				}

				*asSMBus[channel].SMBusBData = **SMB_CENTER_I2C_INFO_TB[channel].i2c_wr_blk_ptr;
#if 0

				if (channel== SMbusCh1)
				{
					if (smbus_address==0x01)
					{
						SMBus1_BlockPtr[0] = (volatile unsigned long)(&DB_SMBusData[0]);
						//*asSMBus[channel].SMBusBData = ECMEM_U8(SMBus1_BlockPtr[0]);
					}
					else
					{
						SMBus1_BlockPtr[0] = (volatile unsigned long)smbus_data;
						//*asSMBus[channel].SMBusBData = ECMEM_U8(SMBus1_BlockPtr[0]);
					}

					*asSMBus[channel].SMBusBData = ECMEM_U8(SMBus1_BlockPtr[0]);
				}

#endif
			}

			switch (smbus_protocol)
			{
			case Cmd_Quick:
				break;

			case Cmd_SendByte:
				if (smbus_address==0x01)
				{
					/* Debug mode, for SMBus utility */
					PollSMBusSendByte(channel,u8EC_SMBusAddr,u8EC_SMBusCmd);
				}
				else
				{
					PollSMBusSendByte(channel,smbus_address,smbus_cmd);
				}

				break;

			case Cmd_RecvByte:
				if (smbus_address==0x01)
				{
					/* Debug mode, for SMBus utility */
					PollSMBusReceiveByte(channel,u8EC_SMBusAddr);
				}
				else
				{
					PollSMBusReceiveByte(channel,smbus_address);
				}

				break;

			case Cmd_ReadByte:
				if (smbus_address==0x01)
				{
					/* Debug mode, for SMBus utility */
					PollReadSMBusByte(channel,u8EC_SMBusAddr,u8EC_SMBusCmd);
				}
				else
				{
					PollReadSMBusByte(channel,smbus_address,smbus_cmd);
				}

				break;

			case Cmd_WriteByte:
				if (smbus_address==0x01)
				{
					/* Debug mode, for SMBus utility */
					PollWriteSMBusByte(channel,u8EC_SMBusAddr,u8EC_SMBusCmd,DB_SMBusData[0]);
				}
				else
				{
					PollWriteSMBusByte(channel,smbus_address,smbus_cmd,*smbus_data);
				}

				break;

			case Cmd_ReadWord:
				if (smbus_address==0x01)
				{
					/* Debug mode, for SMBus utility */
					PollReadSMBusWord(channel,u8EC_SMBusAddr,u8EC_SMBusCmd);
				}
				else
				{
					PollReadSMBusWord(channel,smbus_address,smbus_cmd);
				}

				break;

			case Cmd_WriteWord:
				if (smbus_address==0x01)
				{
					/* Debug mode, for SMBus utility */
					PollWriteSMBusWord(channel,u8EC_SMBusAddr,u8EC_SMBusCmd,DB_SMBusData[0],DB_SMBusData[1]);
				}
				else
				{
					PollWriteSMBusWord(channel,smbus_address,smbus_cmd,*(UINT8*)smbus_data,*(UINT8*)(smbus_data+1));
				}

				break;

			case Cmd_ReadBlock:
				*SMBUS_CTRL_TBL[channel].bytecount = 0x00;

				if (smbus_address==0x01)
				{
					/* Debug mode, for SMBus utility */
					u8EC_SMBusBCount = 0x00;
					PollReadSMBusBlock(channel,u8EC_SMBusAddr,u8EC_SMBusCmd);
				}
				else
				{
					PollReadSMBusBlock(channel,smbus_address,smbus_cmd);
				}

				break;

			case Cmd_WriteBlock:
				if (smbus_address==0x01)
				{
					/* Debug mode, for SMBus utility */
					*SMBUS_CTRL_TBL[channel].bytecount = u8EC_SMBusBCount;
					PollWriteSMBusBlock(channel,u8EC_SMBusAddr,u8EC_SMBusCmd,u8EC_SMBusBCount);
				}
				else
				{
					*SMBUS_CTRL_TBL[channel].bytecount = smbus_Bcunt;
					PollWriteSMBusBlock(channel,smbus_address,smbus_cmd,smbus_Bcunt);
				}

				break;

			case Cmd_I2cCompatible:
				PollRwI2cCompatible(channel,smbus_address,i2c_cmd_tb_ptr->wr_len,i2c_cmd_tb_ptr->rd_len,SMB_CENTER_I2C_INFO_TB[channel].i2c_wr_buf,SMB_CENTER_I2C_INFO_TB[channel].i2c_rd_buf);
#if 0

				switch (channel)
				{
				case SMbusCh1 :
					PollRwI2cCompatible(channel,smbus_address,u8I2C1_Wr_Len,u8I2C1_Rd_Len,(UINT8 *)SMBus1_BlockPtr[0],(UINT8 *)SMBus1_BlockPtr2[0]);
					break;

				case SMbusCh2 :
					PollRwI2cCompatible(channel,smbus_address,u8I2C2_Wr_Len,u8I2C2_Rd_Len,(UINT8 *)SMBus2_BlockPtr[0],(UINT8 *)SMBus2_BlockPtr2[0]);
					break;

				case SMbusCh3 :
					PollRwI2cCompatible(channel,smbus_address,u8I2C3_Wr_Len,u8I2C3_Rd_Len,(UINT8 *)SMBus3_BlockPtr[0],(UINT8 *)SMBus3_BlockPtr2[0]);
					break;

				case SMbusCh4 :
					PollRwI2cCompatible(channel,smbus_address,u8I2C4_Wr_Len,u8I2C4_Rd_Len,(UINT8 *)SMBus4_BlockPtr[0],(UINT8 *)SMBus4_BlockPtr2[0]);
					break;
				}

#endif
				break;

			default:
				*SMBUS_CTRL_TBL[channel].inusing=0x00;
				break;
			}
		}
	}
}

//----------------------------------------------------------------------------
// SMBus service center
//----------------------------------------------------------------------------
void SMBusCenter(void)
{
	SMBusCenterSelection(SMbusCh1);
#if (PLATFORM_ID == AMD_PLATFORM)

	/* APU SMU power off when APU enter Z8 state, EC check Z8 state before read
	   APU temperature and APML protocol. */
	if (!ApuEspiSocInZx())
	{
		SMBusCenterSelection(SMbusCh2);
	}

#else
	SMBusCenterSelection(SMbusCh2);
#endif
	SMBusCenterSelection(SMbusCh3);
#ifdef SMBUS4_SUPPORT
	SMBusCenterSelection(SMbusCh4);
#endif
#ifdef SMBUS5_SUPPORT
	SMBusCenterSelection(SMbusCh5);
#endif
#ifdef SMBUS6_SUPPORT
	SMBusCenterSelection(SMbusCh6);
#endif
}

//----------------------------------------------------------------------------
// Wait SMBus channel x free.
//----------------------------------------------------------------------------
void WaitSMBusCHxFree(BYTE channel)
{
	UINT8 tempSMBusindex;
	UINT8 table_type;
	const void *ptr;
	const SMBUS_COMMAND_SET *smb_cmd_tb_ptr;
	const I2C_COMMAND_SET *i2c_cmd_tb_ptr;
	Enable_ETimer_T(30);
	tempSMBusindex = *SMBUS_CTRL_TBL[channel].index;

	while (*SMBUS_CTRL_TBL[channel].inusing !=0x00)
	{
		if ((*SMBUS_CTRL_TBL[channel].serviceflag == SMBus_NeedService)||
				(IS_MASK_SET(*asSMBus[channel].SMBusIER, asSMBus[channel].IERFlag)&&IS_MASK_SET(*asSMBus[channel].SMBusISR, asSMBus[channel].IERFlag)))
		{
			CLEAR_MASK(*asSMBus[channel].SMBusIER, asSMBus[channel].IERFlag);
			*asSMBus[channel].SMBusISR = asSMBus[channel].IERFlag;
			*SMBUS_CTRL_TBL[channel].serviceflag = SMBus_ClearService;
			(SMBUS_CTRL_TBL[channel].servicefunc)(channel);
		}
		else
		{
			if (Check_ETimer_T_Overflow()==ExTimerOverflow)
			{
				ResetSMBus(channel);
				//CLEAR_MASK(*SMBUS_CH1_TBL[tempSMBusindex].ConditionVar, SMBUS_CH1_TBL[tempSMBusindex].Conditionflag);
				//(SMBUS_CH1_TBL[tempSMBusindex].errorfunc)();
				ptr = get_smb_service_cmd(channel,tempSMBusindex,&table_type);

				if (table_type == smb_tb)
				{
					smb_cmd_tb_ptr = (SMBUS_COMMAND_SET*)ptr;
					/* Keep OEM service flag when smbus access fail */
					//CLEAR_MASK(*smb_cmd_tb_ptr->ConditionVar, smb_cmd_tb_ptr->Conditionflag);
					smb_cmd_tb_ptr->errorfunc();
				}
				else if (table_type == i2c_tb)
				{
					i2c_cmd_tb_ptr = (I2C_COMMAND_SET*)ptr;
					/* Keep OEM service flag when smbus access fail */
					//CLEAR_MASK(*i2c_cmd_tb_ptr->ConditionVar, i2c_cmd_tb_ptr->Conditionflag);
					i2c_cmd_tb_ptr->errorfunc();
				}

				*SMBUS_CTRL_TBL[channel].inusing = 0x00;
				tempSMBusindex++;

				if (tempSMBusindex >= *SMBUS_CTRL_TBL[channel].tablesize)
				{
					tempSMBusindex=0x00;
				}

				*SMBUS_CTRL_TBL[channel].index = tempSMBusindex;
				break;
			}
		}
	}

	Stop_ETimer_T();
}


//----------------------------------------------------------------------------
//
//----------------------------------------------------------------------------
void InitSMBus(void)
{
	u8EC_SMBusAddr=0x00;
	u8EC_SMBusFlag1=0x00;
	u8EC_SMBusFlag2=0x00;
	u8EC_SMBusFlag3=0x00;
	u8EC_SMBusAck1=0x00;
	u8EC_SMBusACDID=0x00;
	CheckSMBusTableSize();
}

//----------------------------------------------------------------------------
//
//----------------------------------------------------------------------------
void PollSMBusReceiveByte(UINT8 Channel,UINT8 Addr)
{
	if (CheckSMBusInterfaceCanbeUse(Channel, SMBus_AccessType_Table)==SMBus_CanNotUse)
	{
		*SMBUS_CTRL_TBL[Channel].inusing=0x00;       /* SMBus interface can't be used. */
	}
	else
	{
		*asSMBus[Channel].SMBusIER|=asSMBus[Channel].IERFlag; /* Enable interrupt */
		*asSMBus[Channel].SMBusADR=Addr|0x01;   	/* set address with reading bit */
		*asSMBus[Channel].SMBusCTL=(SMbusSRB|HOCTL_SRT|HOCTL_INTREN);   /* Start transaction */
	}
}

//----------------------------------------------------------------------------
//
//----------------------------------------------------------------------------
void PollSMBusSendByte(UINT8 Channel,UINT8 Addr,UINT8 cmd)
{
	if (CheckSMBusInterfaceCanbeUse(Channel, SMBus_AccessType_Table)==SMBus_CanNotUse)
	{
		*SMBUS_CTRL_TBL[Channel].inusing=0x00;       /* SMBus interface can't be used. */
	}
	else
	{
		*asSMBus[Channel].SMBusIER|=asSMBus[Channel].IERFlag; /* Enable interrupt */
		*asSMBus[Channel].SMBusADR=Addr&0xFE;  	/* set address with reading bit */
		*asSMBus[Channel].SMBusCMD=cmd;     	/* Set data */
		*asSMBus[Channel].SMBusCTL=(SMbusSRB|HOCTL_SRT|HOCTL_INTREN);   /* Start transaction */
	}
}

//----------------------------------------------------------------------------
//
//----------------------------------------------------------------------------
void PollReadSMBusByte(UINT8 Channel,UINT8 Addr,UINT8 Comd)
{
	if (CheckSMBusInterfaceCanbeUse(Channel, SMBus_AccessType_Table)==SMBus_CanNotUse)
	{
		*SMBUS_CTRL_TBL[Channel].inusing=0x00;       // SMBus interface can't be used.
	}
	else
	{
		*asSMBus[Channel].SMBusIER|=asSMBus[Channel].IERFlag; // Enable interrupt
		*asSMBus[Channel].SMBusADR=Addr|0x01;   // set address with reading bit
		*asSMBus[Channel].SMBusCMD=Comd;        // Set command
		*asSMBus[Channel].SMBusCTL=(SMbusRWB|HOCTL_SRT|HOCTL_INTREN);   // Start transaction
	}
}

//----------------------------------------------------------------------------
//
//----------------------------------------------------------------------------
void PollWriteSMBusByte(UINT8 Channel,UINT8 Addr,UINT8 Comd,UINT8 data1)
{
	if (CheckSMBusInterfaceCanbeUse(Channel, SMBus_AccessType_Table)==SMBus_CanNotUse)
	{
		*SMBUS_CTRL_TBL[Channel].inusing=0x00;       // SMBus interface can't be used.
	}
	else
	{
		*asSMBus[Channel].SMBusIER|=asSMBus[Channel].IERFlag; // Enable interrupt
		*asSMBus[Channel].SMBusData0=data1;
		*asSMBus[Channel].SMBusADR=Addr&0xFE;   // set address with reading bit
		*asSMBus[Channel].SMBusCMD=Comd;        // Set command
		*asSMBus[Channel].SMBusCTL=(SMbusRWB|HOCTL_SRT|HOCTL_INTREN);   // Start transaction
	}
}

//----------------------------------------------------------------------------
//
//----------------------------------------------------------------------------
void PollReadSMBusWord(UINT8 Channel,UINT8 Addr,UINT8 Comd)
{
	if (CheckSMBusInterfaceCanbeUse(Channel, SMBus_AccessType_Table)==SMBus_CanNotUse)
	{
		*SMBUS_CTRL_TBL[Channel].inusing=0x00;       // SMBus interface can't be used.
	}
	else
	{
		*asSMBus[Channel].SMBusIER|=asSMBus[Channel].IERFlag; // Enable interrupt
		*asSMBus[Channel].SMBusADR=Addr|0x01;   // set address with reading bit
		*asSMBus[Channel].SMBusCMD=Comd;        // Set command
		*asSMBus[Channel].SMBusCTL=(SMbusRWW|HOCTL_SRT|HOCTL_INTREN);   // Start transaction
	}
}

//----------------------------------------------------------------------------
//
//----------------------------------------------------------------------------
void PollWriteSMBusWord(UINT8 Channel,UINT8 Addr,UINT8 Comd,UINT8 data1,UINT8 data2)
{
	if (CheckSMBusInterfaceCanbeUse(Channel, SMBus_AccessType_Table)==SMBus_CanNotUse)
	{
		*SMBUS_CTRL_TBL[Channel].inusing=0x00;       // SMBus interface can't be used.
	}
	else
	{
		*asSMBus[Channel].SMBusIER|=asSMBus[Channel].IERFlag; // Enable interrupt
		*asSMBus[Channel].SMBusData0=data1;
		*asSMBus[Channel].SMBusData1=data2;
		*asSMBus[Channel].SMBusADR=Addr&0xFE;   // set address with reading bit
		*asSMBus[Channel].SMBusCMD=Comd;        // Set command
		*asSMBus[Channel].SMBusCTL=(SMbusRWW|HOCTL_SRT|HOCTL_INTREN);   // Start transaction
	}
}

//----------------------------------------------------------------------------
//
//----------------------------------------------------------------------------
void PollReadSMBusBlock(UINT8 Channel,UINT8 Addr,UINT8 Comd)
{
	if (CheckSMBusInterfaceCanbeUse(Channel, SMBus_AccessType_Table)==SMBus_CanNotUse)
	{
		*SMBUS_CTRL_TBL[Channel].inusing=0x00;       // SMBus interface can't be used.
	}
	else
	{
		*asSMBus[Channel].SMBusIER|=asSMBus[Channel].IERFlag; // Enable interrupt
		*asSMBus[Channel].SMBusADR=Addr|0x01;   // set address with reading bit
		*asSMBus[Channel].SMBusCMD=Comd;        // Set command
		*asSMBus[Channel].SMBusCTL=(SMbusRWBB|HOCTL_SRT|HOCTL_INTREN);  // Start transaction
	}
}

//----------------------------------------------------------------------------
//
//----------------------------------------------------------------------------
void PollWriteSMBusBlock(UINT8 Channel,UINT8 Addr,UINT8 Comd,UINT8 ByteCunt)
{
	if (CheckSMBusInterfaceCanbeUse(Channel, SMBus_AccessType_Table)==SMBus_CanNotUse)
	{
		*SMBUS_CTRL_TBL[Channel].inusing=0x00;       // SMBus interface can't be used.
	}
	else
	{
		*asSMBus[Channel].SMBusIER|=asSMBus[Channel].IERFlag; // Enable interrupt
		*asSMBus[Channel].SMBusData0=ByteCunt;  // set byte count
		*asSMBus[Channel].SMBusADR=Addr&0xFE;   // set address with reading bit
		*asSMBus[Channel].SMBusCMD=Comd;        // Set command
		*asSMBus[Channel].SMBusCTL=(SMbusRWBB|HOCTL_SRT|HOCTL_INTREN);  // Start transaction
	}
}

/*
 * id mapping to I2C_COMMAND_SET table number
 */
void PollRwI2cCompatible(UINT8 Channel,UINT8 Addr,UINT8 wrlen,UINT8 rdlen, UINT8* u8_wr_buf, UINT8* rdbuf)
{
	if (CheckSMBusInterfaceCanbeUse(Channel, SMBus_AccessType_Table)==SMBus_CanNotUse)
	{
		*SMBUS_CTRL_TBL[Channel].inusing=0x00;       // SMBus interface can't be used.
	}
	else
	{
		if (wrlen == 0)
		{
			/* Read protocol */
			*asSMBus[Channel].SMBusIER|=asSMBus[Channel].IERFlag; // Enable interrupt
			*asResetSMBusS[Channel].SMBusCTL2 |= 0x03;
			*asSMBus[Channel].SMBusSTA = 0xFE;
			*asSMBus[Channel].SMBusADR = (Addr | 0x01);
			*asSMBus[Channel].SMBusCTL = 0x5D;          // Start send (with interrupt)

			if (rdlen == 1)
			{
				SET_MASK(*asSMBus[Channel].SMBusCTL, HOCTL_LABY);
			}
		}
		else
		{
			*asSMBus[Channel].SMBusIER|=asSMBus[Channel].IERFlag; // Enable interrupt
			*asResetSMBusS[Channel].SMBusCTL2 |= 0x03;  // Enable SMBus and compatible I2C
			*asSMBus[Channel].SMBusADR = Addr;  		// Set device address
			*asSMBus[Channel].SMBusSTA |= 0xFE;         // Clear error flag
			/* Write protocol */
			*asSMBus[Channel].SMBusBData = *u8_wr_buf;  	// Set data to host block data byte reg
			*asSMBus[Channel].SMBusCTL = 0x5D;          // Start send (None interrupt)
		}
	}
}


#if 0
//----------------------------------------------------------------------------
// SMBus channel 1 service function
//----------------------------------------------------------------------------
void service_smbus1(void)
{
	UINT8 smbus_cmd;
	UINT8 smbus_address;
	UINT8 smbus_Bcunt;
	UINT8 smbus_protocol;
	UINT8 *smbus_data;
	UINT8 table_type;
	const void *ptr;
	const SMBUS_COMMAND_SET *smb_cmd_tb_ptr;
	const I2C_COMMAND_SET *i2c_cmd_tb_ptr;

	if (u8SMBus1_InUsing)
	{
		ptr = get_smb_service_cmd(SMbusCh1,*SMBUS_CTRL_TBL[SMbusCh1].index,&table_type);

		if (table_type == smb_tb)
		{
			smb_cmd_tb_ptr = (SMBUS_COMMAND_SET*)ptr;
			smbus_protocol = smb_cmd_tb_ptr->protocol;
			smbus_cmd = smb_cmd_tb_ptr->cmd;
			smbus_address = smb_cmd_tb_ptr->address;
			smbus_Bcunt = smb_cmd_tb_ptr->Bcunt;
			smbus_data = smb_cmd_tb_ptr->smbdata;
			//CLEAR_MASK(*smb_cmd_tb_ptr->ConditionVar, smb_cmd_tb_ptr->Conditionflag);
		}
		else if (table_type == i2c_tb)
		{
			i2c_cmd_tb_ptr = (I2C_COMMAND_SET*)ptr;
			//CLEAR_MASK(*i2c_cmd_tb_ptr->ConditionVar, i2c_cmd_tb_ptr->Conditionflag);
		}

		CLEAR_MASK(uSmbusX_Status,SMBus1_OK);
		CLEAR_MASK(uSmbusX_Status,SMBus1_Fail);

		if (IS_MASK_SET(HOSTA_A, (HOSTA_DVER+HOSTA_BSER+HOSTA_FAIL+HOSTA_NACK+HOSTA_TMOE)))
		{
			/* any error */
			if (IS_MASK_SET(HOSTA_A, (HOSTA_BSER+HOSTA_FAIL)))
			{
				/* Reset SMBus */
				ResetSMBus(SMbusCh1);
			}

			/* SMBus fail */
			SET_MASK(uSmbusX_Status,SMBus1_Fail);
		}
		else
		{
			/* Byte Done Status or Finish Interrupt or no any statys bit */
			if (smbus_protocol==Cmd_ReadBlock)
			{
				/*
				 * ReadBlock Command Protocol
				 */
				if (IS_MASK_SET(HOSTA_A, (HOSTA_FINTR+HOSTA_BDS)))
				{
					/* Only Byte Done Status or Finish Interrupt bit is set. */
					if (u8I2C1_Wr_Len==0x00)
					{
						SMBus1_BlockPtr[0] = (volatile unsigned long)smbus_data;
						u8I2C1_Wr_Len = D0REG_A;

						if (smbus_Bcunt)
						{
							u8I2C1_Wr_Len = smbus_Bcunt;
						}
						else if (u8I2C1_Wr_Len>32)
						{
							/* DB_SMBusData[] max 32 bytes */
							u8I2C1_Wr_Len=32;
						}

						if (!u8I2C1_Wr_Len)
						{
							/* SMBus fail */
							SET_MASK(uSmbusX_Status,SMBus1_Fail);
						}
						else
						{
							uACPI_EC_SMBus.SMB_BCNT = u8I2C1_Wr_Len;
							u8EC_SMBusBCount = u8I2C1_Wr_Len;
							/* read data1 */
							ECMEM_U8(SMBus1_BlockPtr[0]) = HOBDB_A;
							u8I2C1_Wr_Len--;
						}
					}
					else
					{
						(volatile unsigned long)SMBus1_BlockPtr[0]++;
						ECMEM_U8(SMBus1_BlockPtr[0])=HOBDB_A;
						u8I2C1_Wr_Len--;

						if (u8I2C1_Wr_Len==0x01)
						{
							SET_MASK(HOCTL_A,HOCTL_LABY);
						}
					}

					if (u8I2C1_Wr_Len!=0x00)
					{
						/* Byte count isn't 0. */
						HOSTA_A=0xFE;
						SET_MASK(IER1,Int_SMBUS0);
					}
					else
					{
						/* Byte count is 0. */
						CLEAR_MASK(HOCTL_A,HOCTL_LABY);

						if (IS_MASK_CLEAR(uSmbusX_Status,SMBus1_Fail))
						{
							/* SMBus protocol OK */
							SET_MASK(uSmbusX_Status,SMBus1_OK);
						}
					}
				}
				else
				{
					/* No any bit is set of host status register. */
					SET_MASK(uSmbusX_Status,SMBus1_Fail);    /* SMBus fail */
				}
			}
			else if (smbus_protocol==Cmd_WriteBlock)
			{
				/*
				 * WriteBlock Command Protocol
				 */
				if (IS_MASK_SET(HOSTA_A, (HOSTA_FINTR+HOSTA_BDS)))
				{
					/* Only Byte Done Status or Finish Interrupt bit is set. */
					u8I2C1_Wr_Len--;

					if (u8I2C1_Wr_Len==0x00)
					{
						/* SMBus protocol OK */
						SET_MASK(uSmbusX_Status,SMBus1_OK);
					}
					else
					{
						(volatile unsigned long)SMBus1_BlockPtr[0]++;
						HOBDB_A=ECMEM_U8(SMBus1_BlockPtr[0]);
						HOSTA_A=0xFE;
						SET_MASK(IER1,Int_SMBUS0);
					}
				}
				else
				{
					/* No any bit is set of host status register. */
					SET_MASK(uSmbusX_Status,SMBus1_Fail);   /* SMBus fail */
				}
			}
			else if (smbus_protocol==Cmd_I2cCompatible)
			{
#if 1

				/*
				 * I2cCompatible Protocol
				 */
				if (IS_MASK_SET(HOSTA_A, (HOSTA_FINTR+HOSTA_BDS)))
				{
					/* Only Byte Done Status or Finish Interrupt bit is set. */
					if (u8I2C1_Wr_Len)
					{
						/* Write flow control */
						u8I2C1_Wr_Len--;

						if (u8I2C1_Wr_Len != 0x00)
						{
							/* process write */
							(volatile unsigned long)SMBus1_BlockPtr[0]++;
							*asSMBus[0].SMBusBData = ECMEM_U8(SMBus1_BlockPtr[0]);
							*asSMBus[0].SMBusSTA = 0xFE; /* clear bits */
							SET_MASK(IER1,Int_SMBUS0);
						}
						else
						{
							if (u8I2C1_Rd_Len)
							{
								/* Change direction */
								*asResetSMBusS[0].SMBusCTL2 |= 0x0C;	/* Set I2C_SW_EN = 1, Set I2C_SW_WAIT = 1; */
								*asResetSMBusS[0].SMBusCTL2 &= 0xFB;    /* CLEAR I2C_SW_WAIT */

								if (u8I2C1_Rd_Len == 1)
								{
									SET_MASK(*asSMBus[0].SMBusCTL, HOCTL_LABY);
								}

								*asSMBus[0].SMBusSTA = 0xFE; 	/* clear bits */
								SET_MASK(IER1,Int_SMBUS0);
							}
							else
							{
								/* Stop and set ok */
								*asResetSMBusS[0].SMBusCTL2 &= 0xFD;	/* Disable I2C_EN */
								*asSMBus[0].SMBusSTA = 0xFE;    		/* clear bits */
								SET_MASK(uSmbusX_Status,SMBus1_OK);  	/* SMBus protocol OK */
							}
						}
					}
					else if (u8I2C1_Rd_Len)
					{
						/* read flow control */
						ECMEM_U8(SMBus1_BlockPtr2[0]) = *asSMBus[0].SMBusBData;
						u8I2C1_Rd_Len--;
						(volatile unsigned long)SMBus1_BlockPtr2[0]++;   /* point to next address of variable */

						if (u8I2C1_Rd_Len == 1)
						{
							*asSMBus[0].SMBusSTA = 0xFE;	/* clear bits */
							SET_MASK(*asSMBus[0].SMBusCTL, HOCTL_LABY);
							SET_MASK(IER1,Int_SMBUS0);
						}
						else if (u8I2C1_Rd_Len == 0)
						{
							*asSMBus[0].SMBusSTA = 0xFE; 		/* clear bits */
							SET_MASK(uSmbusX_Status,SMBus1_OK);	/* SMBus protocol OK */
						}
						else
						{
							*asSMBus[0].SMBusSTA = 0xFE; 		/* clear bits */
							SET_MASK(IER1,Int_SMBUS0);
						}
					}
				}
				else
				{
					/* No any bit is set of host status register. */
					SET_MASK(uSmbusX_Status,SMBus1_Fail);  /* SMBus fail */
				}

#endif
			}
			else
			{
				/*
				 * SendByte / RecvByte Command Protocol
				 * ReadByte / WriteByte Command Protocol
				 * ReadWord / WriteWord Command Protocol
				 */
				if (IS_MASK_SET(HOSTA_A, HOSTA_FINTR))
				{
					/* Only Finish Interrupt bit is set. */
					*smbus_data = D0REG_A; 	/* read data byte 1 */

					if (smbus_protocol==Cmd_ReadWord)
					{
						/* read word protocol */
						Tmp_XPntr = smbus_data;
						Tmp_XPntr++;
						*Tmp_XPntr=D1REG_A;           	/* read data byte 2 */
					}

					SET_MASK(uSmbusX_Status,SMBus1_OK); /* SMBus protocol OK */
				}
				else
				{
					/* No any bit is set of host status register. */
					SET_MASK(uSmbusX_Status,SMBus1_Fail);  /* SMBus protocol Fail */
				}
			}
		}
	}

	if (IS_MASK_SET(uSmbusX_Status,SMBus1_Fail) || IS_MASK_SET(uSmbusX_Status,SMBus1_OK))
	{
		/*
		 * SMBus protocol Fail or OK
		 */
		HOCTL2_A &= 0xF5;        		/* Disable I2C_EN & I2C_SW_EN */
		HOSTA_A=0xFE;                   /* Clear Host Status register. */
		u8SMBus1_InUsing = 0;              /* Clear smbus in used flag. */
		CLEAR_MASK(*smb_cmd_tb_ptr->ConditionVar, smb_cmd_tb_ptr->Conditionflag);
		/* clear OEM smbus service flag. */

		if (IS_MASK_SET(uSmbusX_Status,SMBus1_Fail)) 		/* if protocol fail */
		{
			smb_cmd_tb_ptr->errorfunc();
			SMBUS_RamDebug(0x88);
		}
		else
		{
			/* protocol OK */
			if (smbus_address==SmBat_Addr)
			{
				clear_bat1_fail_counter();
			}

			SMBUS_RamDebug(0x77);
			smb_cmd_tb_ptr->hookfunc();				/* OEM OK hook function */
		}

		SMBUS_RamDebug(*SMBUS_CTRL_TBL[SMbusCh1].index);
		CLEAR_MASK(uSmbusX_Status,SMBus1_OK);
		CLEAR_MASK(uSmbusX_Status,SMBus1_Fail); /* To clear flag */
	}
}

//----------------------------------------------------------------------------
// SMBus channel 2 service function
//----------------------------------------------------------------------------
void service_smbus2(void)
{
	UINT8 smbus_cmd;
	UINT8 smbus_address;
	UINT8 smbus_Bcunt;
	UINT8 smbus_protocol;
	UINT8 *smbus_data;
	UINT8 table_type;
	const void *ptr;
	const SMBUS_COMMAND_SET *smb_cmd_tb_ptr;
	const I2C_COMMAND_SET *i2c_cmd_tb_ptr;

	if (u8SMBus2_InUsing)
	{
		ptr = get_smb_service_cmd(SMbusCh2,*SMBUS_CTRL_TBL[SMbusCh2].index,&table_type);

		if (table_type == smb_tb)
		{
			smb_cmd_tb_ptr = (SMBUS_COMMAND_SET*)ptr;
			smbus_protocol = smb_cmd_tb_ptr->protocol;
			smbus_cmd = smb_cmd_tb_ptr->cmd;
			smbus_address = smb_cmd_tb_ptr->address;
			smbus_Bcunt = smb_cmd_tb_ptr->Bcunt;
			smbus_data = smb_cmd_tb_ptr->smbdata;
			//CLEAR_MASK(*smb_cmd_tb_ptr->ConditionVar, smb_cmd_tb_ptr->Conditionflag);
		}
		else if (table_type == i2c_tb)
		{
			i2c_cmd_tb_ptr = (I2C_COMMAND_SET*)ptr;
			//CLEAR_MASK(*i2c_cmd_tb_ptr->ConditionVar, i2c_cmd_tb_ptr->Conditionflag);
		}

		CLEAR_MASK(uSmbusX_Status,SMBus2_OK);
		CLEAR_MASK(uSmbusX_Status,SMBus2_Fail);

		if (IS_MASK_SET(HOSTA_B, (HOSTA_DVER+HOSTA_BSER+HOSTA_FAIL+HOSTA_NACK+HOSTA_TMOE)))
		{
			/* any error */
			if (IS_MASK_SET(HOSTA_B, (HOSTA_BSER+HOSTA_FAIL)))
			{
				ResetSMBus(SMbusCh2);      		/* Reset SMBus */
			}

			SET_MASK(uSmbusX_Status,SMBus2_Fail);  	/* SMBus fail */
		}
		else
		{
			/* Byte Done Status or Finish Interrupt or no any statys bit */
			if (smbus_protocol==Cmd_ReadBlock)
			{
				/*
				 * ReadBlock Command Protocol
				 */
				if (IS_MASK_SET(HOSTA_B, (HOSTA_FINTR+HOSTA_BDS)))
				{
					/* Only Byte Done Status or Finish Interrupt bit is set. */
					if (u8I2C2_Wr_Len==0x00)
					{
						SMBus2_BlockPtr[0] = (volatile unsigned long)smbus_data;
						u8I2C2_Wr_Len = D0REG_B;

						if (smbus_Bcunt)
						{
							u8I2C2_Wr_Len = smbus_Bcunt;
						}
						else if (u8I2C2_Wr_Len>32)
						{
							u8I2C2_Wr_Len=32;	/* DB_SMBusData[] max 32 bytes */
						}

						if (!u8I2C2_Wr_Len)
						{
							SET_MASK(uSmbusX_Status,SMBus2_Fail);	/* SMBus fail */
						}
						else
						{
							uACPI_EC_SMBus.SMB_BCNT = u8I2C2_Wr_Len;
							u8EC_SMBusBCount = u8I2C2_Wr_Len;
							ECMEM_U8(SMBus2_BlockPtr[0]) = HOBDB_B;  /* read data1 */
							u8I2C2_Wr_Len--;
						}
					}
					else
					{
						(volatile unsigned long)SMBus2_BlockPtr[0]++;
						ECMEM_U8(SMBus2_BlockPtr[0])=HOBDB_B;
						u8I2C2_Wr_Len--;

						if (u8I2C2_Wr_Len==0x01)
						{
							SET_MASK(HOCTL_B,HOCTL_LABY);
						}
					}

					if (u8I2C2_Wr_Len!=0x00)               // Byte count isn't 0.
					{
						HOSTA_B=0xFE;
						SET_MASK(IER1,Int_SMBUS1);
					}
					else                                    // Byte count is 0.
					{
						CLEAR_MASK(HOCTL_B,HOCTL_LABY);

						if (IS_MASK_CLEAR(uSmbusX_Status,SMBus2_Fail))
						{
							SET_MASK(uSmbusX_Status,SMBus2_OK);    // SMBus protocol OK
						}
					}
				}
				else
				{
					/* No any bit is set of host status register. */
					SET_MASK(uSmbusX_Status,SMBus2_Fail);    // SMBus fail
				}
			}
			else if (smbus_protocol==Cmd_WriteBlock)
			{
				/*
				 * WriteBlock Command Protocol
				 */
				if (IS_MASK_SET(HOSTA_B, (HOSTA_FINTR+HOSTA_BDS)))
				{
					/* Only Byte Done Status or Finish Interrupt bit is set. */
					u8I2C2_Wr_Len--;

					if (u8I2C2_Wr_Len==0x00)
					{
						SET_MASK(uSmbusX_Status,SMBus2_OK);   // SMBus protocol OK
					}
					else
					{
						(volatile unsigned long)SMBus2_BlockPtr[0]++;
						HOBDB_B=ECMEM_U8(SMBus2_BlockPtr[0]);
						HOSTA_B=0xFE;
						SET_MASK(IER1,Int_SMBUS1);
					}
				}
				else
				{
					/* No any bit is set of host status register. */
					SET_MASK(uSmbusX_Status,SMBus2_Fail);    // SMBus fail
				}
			}
			else
			{
				/*
				 * SendByte / RecvByte Command Protocol
				 * ReadByte / WriteByte Command Protocol
				 * ReadWord / WriteWord Command Protocol
				 */
				if (IS_MASK_SET(HOSTA_B, HOSTA_FINTR))      // Only Finish Interrupt bit is set.
				{
					*smbus_data = D0REG_B; // read data byte 1

					if (smbus_protocol==Cmd_ReadWord) // read word protocol
					{
						Tmp_XPntr = smbus_data;
						Tmp_XPntr++;
						*Tmp_XPntr=D1REG_B;                 // read data byte 2
					}

					SET_MASK(uSmbusX_Status,SMBus2_OK);      // SMBus protocol OK
				}
				else                                        // No any bit is set of host status register.
				{
					SET_MASK(uSmbusX_Status,SMBus2_Fail);    // SMBus protocol Fail
				}
			}
		}
	}

	if (IS_MASK_SET(uSmbusX_Status,SMBus2_Fail) || IS_MASK_SET(uSmbusX_Status,SMBus2_OK))
	{
		/*
		 * SMBus protocol Fail or OK
		 */
		HOCTL2_B &= 0xF5;                       // Disable I2C_EN & I2C_SW_EN
		//HOCTL2_B |= 0x10;                         // Enable SMBus Data Time out Enable
		HOSTA_B=0xFE;                               // Clear Host Status register.
		u8SMBus2_InUsing = 0;                          // Clear smbus in used flag.
		CLEAR_MASK(*smb_cmd_tb_ptr->ConditionVar, smb_cmd_tb_ptr->Conditionflag);   // clear OEM smbus service flag.

		if (IS_MASK_SET(uSmbusX_Status,SMBus2_Fail)) // if protocol fail
		{
			smb_cmd_tb_ptr->errorfunc();
		}
		else                                        // protocol OK
		{
			smb_cmd_tb_ptr->hookfunc();       // OEM OK hook function
		}

		CLEAR_MASK(uSmbusX_Status,SMBus2_OK);
		CLEAR_MASK(uSmbusX_Status,SMBus2_Fail);  	// To clear flag
	}
}

//----------------------------------------------------------------------------
// SMBus channel 3 service function
//----------------------------------------------------------------------------
void service_smbus3(void)
{
	UINT8 smbus_cmd;
	UINT8 smbus_address;
	UINT8 smbus_Bcunt;
	UINT8 smbus_protocol;
	UINT8 *smbus_data;
	UINT8 table_type;
	const void *ptr;
	const SMBUS_COMMAND_SET *smb_cmd_tb_ptr;
	const I2C_COMMAND_SET *i2c_cmd_tb_ptr;

	if (u8SMBus3_InUsing)
	{
		ptr = get_smb_service_cmd(SMbusCh3,*SMBUS_CTRL_TBL[SMbusCh3].index,&table_type);

		if (table_type == smb_tb)
		{
			smb_cmd_tb_ptr = (SMBUS_COMMAND_SET*)ptr;
			smbus_protocol = smb_cmd_tb_ptr->protocol;
			smbus_cmd = smb_cmd_tb_ptr->cmd;
			smbus_address = smb_cmd_tb_ptr->address;
			smbus_Bcunt = smb_cmd_tb_ptr->Bcunt;
			smbus_data = smb_cmd_tb_ptr->smbdata;
			//CLEAR_MASK(*smb_cmd_tb_ptr->ConditionVar, smb_cmd_tb_ptr->Conditionflag);
		}
		else if (table_type == i2c_tb)
		{
			i2c_cmd_tb_ptr = (I2C_COMMAND_SET*)ptr;
			//CLEAR_MASK(*i2c_cmd_tb_ptr->ConditionVar, i2c_cmd_tb_ptr->Conditionflag);
		}

		CLEAR_MASK(uSmbusX_Status,SMBus3_OK);
		CLEAR_MASK(uSmbusX_Status,SMBus3_Fail);

		if (IS_MASK_SET(HOSTA_C, (HOSTA_DVER+HOSTA_BSER+HOSTA_FAIL+HOSTA_NACK+HOSTA_TMOE))) // any error
		{
			if (IS_MASK_SET(HOSTA_C, (HOSTA_BSER+HOSTA_FAIL)))
			{
				ResetSMBus(SMbusCh3);               // Reset SMBus
			}

			SET_MASK(uSmbusX_Status,SMBus3_Fail);    // SMBus fail
		}
		else
		{
			/* Byte Done Status or Finish Interrupt or no any statys bit */
			if (smbus_protocol==Cmd_ReadBlock)
			{
				/*
				 * ReadBlock Command Protocol
				 */
				if (IS_MASK_SET(HOSTA_C, (HOSTA_FINTR+HOSTA_BDS)))
				{
					/* Only Byte Done Status or Finish Interrupt bit is set. */
					if (u8I2C3_Wr_Len==0x00)
					{
						SMBus3_BlockPtr[0] = (volatile unsigned long)smbus_data;
						u8I2C3_Wr_Len = D0REG_C;

						if (smbus_Bcunt)
						{
							u8I2C3_Wr_Len = smbus_Bcunt;
						}
						else if (u8I2C3_Wr_Len>32)
						{
							u8I2C3_Wr_Len=32;      // DB_SMBusData[] max 32 bytes
						}

						if (!u8I2C3_Wr_Len)
						{
							SET_MASK(uSmbusX_Status,SMBus3_Fail);  // SMBus protocol OK
						}
						else
						{
							uACPI_EC_SMBus.SMB_BCNT = u8I2C3_Wr_Len;
							u8EC_SMBusBCount = u8I2C3_Wr_Len;
							ECMEM_U8(SMBus3_BlockPtr[0]) = HOBDB_C;  // read data1
							u8I2C3_Wr_Len--;

							if (u8I2C3_Wr_Len==0x01)
							{
								SET_MASK(HOCTL_C,HOCTL_LABY);
							}
						}
					}
					else
					{
						(volatile unsigned long)SMBus3_BlockPtr[0]++;
						ECMEM_U8(SMBus3_BlockPtr[0])=HOBDB_C;
						u8I2C3_Wr_Len--;

						if (u8I2C3_Wr_Len==0x01)
						{
							SET_MASK(HOCTL_C,HOCTL_LABY);
						}
					}

					if (u8I2C3_Wr_Len!=0x00)               // Byte count isn't 0.
					{
						HOSTA_C=0xFE;
						SET_MASK(IER2,Int_SMBUS2);
					}
					else                                    // Byte count is 0.
					{
						CLEAR_MASK(HOCTL_C,HOCTL_LABY);

						if (IS_MASK_CLEAR(uSmbusX_Status,SMBus3_Fail))
						{
							SET_MASK(uSmbusX_Status,SMBus3_OK);    // SMBus protocol OK
						}
					}
				}
				else
				{
					/* No any bit is set of host status register. */
					SET_MASK(uSmbusX_Status,SMBus3_Fail);    // SMBus fail
				}
			}
			else if (smbus_protocol==Cmd_WriteBlock)
			{
				/*
				 * WriteBlock Command Protocol
				 */
				if (IS_MASK_SET(HOSTA_C, (HOSTA_FINTR+HOSTA_BDS)))
				{
					/* Only Byte Done Status or Finish Interrupt bit is set. */
					u8I2C3_Wr_Len--;

					if (u8I2C3_Wr_Len==0x00)
					{
						SET_MASK(uSmbusX_Status,SMBus3_OK);  // SMBus protocol OK
					}
					else
					{
						(volatile unsigned long)SMBus3_BlockPtr[0]++;
						HOBDB_C=ECMEM_U8(SMBus3_BlockPtr[0]);
						HOSTA_C=0xFE;
						SET_MASK(IER2,Int_SMBUS2);
					}
				}
				else
				{
					/* No any bit is set of host status register. */
					SET_MASK(uSmbusX_Status,SMBus3_Fail);    // SMBus fail
				}
			}
			else
			{
				/*
				 * SendByte / RecvByte Command Protocol
				 * ReadByte / WriteByte Command Protocol
				 * ReadWord / WriteWord Command Protocol
				 */
				if (IS_MASK_SET(HOSTA_C, HOSTA_FINTR))      // Only Finish Interrupt bit is set.
				{
					*smbus_data = D0REG_C; // read data byte 1

					if (smbus_protocol==Cmd_ReadWord) // read word protocol
					{
						Tmp_XPntr = smbus_data;
						Tmp_XPntr++;
						*Tmp_XPntr=D1REG_C;                 // read data byte 2
					}

					SET_MASK(uSmbusX_Status,SMBus3_OK);      // SMBus protocol OK
				}
				else
				{
					/* No any bit is set of host status register. */
					SET_MASK(uSmbusX_Status,SMBus3_Fail);    // SMBus protocol Fail
				}
			}
		}
	}

	if (IS_MASK_SET(uSmbusX_Status,SMBus3_Fail) || IS_MASK_SET(uSmbusX_Status,SMBus3_OK))
	{
		/*
		 * SMBus protocol Fail or OK
		 */
		HOCTL2_C &= 0xF5;                       // Disable I2C_EN & I2C_SW_EN
		HOSTA_C=0xFE;                               // Clear Host Status register.
		u8SMBus3_InUsing = 0;                          // Clear smbus in used flag.
		CLEAR_MASK(*smb_cmd_tb_ptr->ConditionVar, smb_cmd_tb_ptr->Conditionflag);   // clear OEM smbus service flag.

		if (IS_MASK_SET(uSmbusX_Status,SMBus3_Fail)) 	// if protocol fail
		{
			smb_cmd_tb_ptr->errorfunc();
		}
		else                                        // protocol OK
		{
			smb_cmd_tb_ptr->hookfunc();       // OEM OK hook function
		}

		CLEAR_MASK(uSmbusX_Status,SMBus3_OK);
		CLEAR_MASK(uSmbusX_Status,SMBus3_Fail);  // To clear flag
	}
}

//----------------------------------------------------------------------------
// SMBus channel 3 service function
//----------------------------------------------------------------------------
void service_smbus4(void)
{
	UINT8 smbus_cmd;
	UINT8 smbus_address;
	UINT8 smbus_Bcunt;
	UINT8 smbus_protocol;
	UINT8 *smbus_data;
	UINT8 table_type;
	const void *ptr;
	const SMBUS_COMMAND_SET *smb_cmd_tb_ptr;
	const I2C_COMMAND_SET *i2c_cmd_tb_ptr;

	if (u8SMBus4_InUsing)
	{
		ptr = get_smb_service_cmd(SMbusCh4,*SMBUS_CTRL_TBL[SMbusCh4].index,&table_type);

		if (table_type == smb_tb)
		{
			smb_cmd_tb_ptr = (SMBUS_COMMAND_SET*)ptr;
			smbus_protocol = smb_cmd_tb_ptr->protocol;
			smbus_cmd = smb_cmd_tb_ptr->cmd;
			smbus_address = smb_cmd_tb_ptr->address;
			smbus_Bcunt = smb_cmd_tb_ptr->Bcunt;
			smbus_data = smb_cmd_tb_ptr->smbdata;
			//CLEAR_MASK(*smb_cmd_tb_ptr->ConditionVar, smb_cmd_tb_ptr->Conditionflag);
		}
		else if (table_type == i2c_tb)
		{
			i2c_cmd_tb_ptr = (I2C_COMMAND_SET*)ptr;
			//CLEAR_MASK(*i2c_cmd_tb_ptr->ConditionVar, i2c_cmd_tb_ptr->Conditionflag);
		}

		CLEAR_MASK(uSmbusX_Status,SMBus4_OK);
		CLEAR_MASK(uSmbusX_Status,SMBus4_Fail);

		if (IS_MASK_SET(HOSTA_D, (HOSTA_DVER+HOSTA_BSER+HOSTA_FAIL+HOSTA_NACK+HOSTA_TMOE)))
		{
			/* any error */
			if (IS_MASK_SET(HOSTA_D, (HOSTA_BSER+HOSTA_FAIL)))
			{
				/* Reset SMBus */
				ResetSMBus(SMbusCh4);
			}

			SET_MASK(uSmbusX_Status,SMBus4_Fail);		/* SMBus fail */
		}
		else
		{
			/* Byte Done Status or Finish Interrupt or no any statys bit */
			if (smbus_protocol==Cmd_ReadBlock)
			{
				/*
				 * ReadBlock Command Protocol
				 */
				if (IS_MASK_SET(HOSTA_D, (HOSTA_FINTR+HOSTA_BDS)))
				{
					/* Only Byte Done Status or Finish Interrupt bit is set. */
					if (u8I2C4_Wr_Len==0x00)
					{
						SMBus4_BlockPtr[0] = (volatile unsigned long)smbus_data;
						u8I2C4_Wr_Len = D0REG_D;

						if (smbus_Bcunt)
						{
							u8I2C4_Wr_Len = smbus_Bcunt;
						}
						else if (u8I2C4_Wr_Len>32)
						{
							/* DB_SMBusData[] max 32 bytes */
							u8I2C4_Wr_Len=32;
						}

						if (!u8I2C4_Wr_Len)
						{
							/* SMBus protocol OK */
							SET_MASK(uSmbusX_Status,SMBus4_Fail);
						}
						else
						{
							uACPI_EC_SMBus.SMB_BCNT = u8I2C4_Wr_Len;
							u8EC_SMBusBCount = u8I2C4_Wr_Len;
							/* read data1 */
							ECMEM_U8(SMBus4_BlockPtr[0]) = HOBDB_D;
							u8I2C4_Wr_Len--;
						}
					}
					else
					{
						(volatile unsigned long)SMBus4_BlockPtr[0]++;
						ECMEM_U8(SMBus4_BlockPtr[0])=HOBDB_D;
						u8I2C4_Wr_Len--;

						if (u8I2C4_Wr_Len==0x01)
						{
							SET_MASK(HOCTL_D,HOCTL_LABY);
						}
					}

					if (u8I2C4_Wr_Len!=0x00)
					{
						/* Byte count isn't 0. */
						HOSTA_D=0xFE;
						SET_MASK(IER0,Int_SMBUS3);
					}
					else
					{
						/* Byte count is 0. */
						CLEAR_MASK(HOCTL_D,HOCTL_LABY);

						if (IS_MASK_CLEAR(uSmbusX_Status,SMBus4_Fail))
						{
							/* SMBus protocol OK */
							SET_MASK(uSmbusX_Status,SMBus4_OK);
						}
					}
				}
				else
				{
					/* No any bit is set of host status register. */
					SET_MASK(uSmbusX_Status,SMBus4_Fail);    /* SMBus fail */
				}
			}
			else if (smbus_protocol==Cmd_WriteBlock)
			{
				/*
				 * WriteBlock Command Protocol
				 */
				if (IS_MASK_SET(HOSTA_D, (HOSTA_FINTR+HOSTA_BDS)))
				{
					/* Only Byte Done Status or Finish Interrupt bit is set. */
					u8I2C4_Wr_Len--;

					if (u8I2C4_Wr_Len==0x00)
					{
						/* SMBus protocol OK */
						SET_MASK(uSmbusX_Status,SMBus4_OK);
					}
					else
					{
						(volatile unsigned long)SMBus4_BlockPtr[0]++;
						HOBDB_D=ECMEM_U8(SMBus4_BlockPtr[0]);
						HOSTA_D=0xFE;
						SET_MASK(IER0,Int_SMBUS3);
					}
				}
				else
				{
					/* No any bit is set of host status register. */
					SET_MASK(uSmbusX_Status,SMBus4_Fail);    /* SMBus fail */
				}
			}
			else
			{
				/*
				 * SendByte / RecvByte Command Protocol
				 * ReadByte / WriteByte Command Protocol
				 * ReadWord / WriteWord Command Protocol
				 */
				if (IS_MASK_SET(HOSTA_D, HOSTA_FINTR))
				{
					/* Only Finish Interrupt bit is set. */
					*smbus_data = D0REG_D; // read data byte 1

					if (smbus_protocol==Cmd_ReadWord)
					{
						/* read word protocol */
						Tmp_XPntr = smbus_data;
						Tmp_XPntr++;
						*Tmp_XPntr=D1REG_D;            	/* read data byte 2 */
					}

					SET_MASK(uSmbusX_Status,SMBus4_OK); 	/* SMBus protocol OK */
				}
				else
				{
					/* No any bit is set of host status register. */
					SET_MASK(uSmbusX_Status,SMBus4_Fail);  /* SMBus protocol Fail */
				}
			}
		}
	}

	if (IS_MASK_SET(uSmbusX_Status,SMBus4_Fail) || IS_MASK_SET(uSmbusX_Status,SMBus4_OK))
	{
		/*
		* SMBus protocol Fail or OK
		*/
		HOCTL2_D &= 0xF5;               /* Disable I2C_EN & I2C_SW_EN 	*/
		HOSTA_D=0xFE;                   /* Clear Host Status register. 	*/
		u8SMBus4_InUsing = 0;              /* Clear smbus in used flag.	*/
		CLEAR_MASK(*smb_cmd_tb_ptr->ConditionVar, smb_cmd_tb_ptr->Conditionflag);
		/* clear OEM smbus service flag. */

		if (IS_MASK_SET(uSmbusX_Status,SMBus4_Fail))
		{
			smb_cmd_tb_ptr->errorfunc();
		}
		else										// protocol OK
		{
			smb_cmd_tb_ptr->hookfunc(); 	  // OEM OK hook function
		}

		CLEAR_MASK(uSmbusX_Status,SMBus4_OK);
		CLEAR_MASK(uSmbusX_Status,SMBus4_Fail);  	/* To clear flag */
	}
}

#endif
//----------------------------------------------------------------------------
// SMBus channel 1 service function
//----------------------------------------------------------------------------
void service_smbusX(UINT8 channel)
{
	UINT8 smbus_cmd;
	UINT8 smbus_address;
	UINT8 smbus_Bcunt;
	UINT8 smbus_protocol;
	UINT8 *smbus_data;
	UINT8 table_type;
	UINT8 tempSMBusindex;
	const void *ptr;
	const SMBUS_COMMAND_SET *smb_cmd_tb_ptr;
	const I2C_COMMAND_SET *i2c_cmd_tb_ptr;

	if (*SMBUS_CTRL_TBL[channel].inusing)
	{
		ptr = get_smb_service_cmd(channel,*SMBUS_CTRL_TBL[channel].index,&table_type);

		if (table_type == smb_tb)
		{
			smb_cmd_tb_ptr = (SMBUS_COMMAND_SET*)ptr;
			smbus_protocol = smb_cmd_tb_ptr->protocol;
			smbus_cmd = smb_cmd_tb_ptr->cmd;
			smbus_address = smb_cmd_tb_ptr->address;
			smbus_Bcunt = smb_cmd_tb_ptr->Bcunt;
			smbus_data = smb_cmd_tb_ptr->smbdata;
			//CLEAR_MASK(*smb_cmd_tb_ptr->ConditionVar, smb_cmd_tb_ptr->Conditionflag);
		}
		else if (table_type == i2c_tb)
		{
			smbus_protocol = Cmd_I2cCompatible;
			i2c_cmd_tb_ptr = (I2C_COMMAND_SET*)ptr;
			smbus_address = i2c_cmd_tb_ptr->address;
			//CLEAR_MASK(*i2c_cmd_tb_ptr->ConditionVar, i2c_cmd_tb_ptr->Conditionflag);
		}

		CLEAR_MASK(*SMBUS_CENTER_RESULT_TB[channel].status,(SMBUS_CENTER_RESULT_TB[channel].ok_bit));
		CLEAR_MASK(*SMBUS_CENTER_RESULT_TB[channel].status,(SMBUS_CENTER_RESULT_TB[channel].fail_bit));

		if (IS_MASK_SET(*asSMBus[channel].SMBusSTA, (HOSTA_DVER+HOSTA_BSER+HOSTA_FAIL+HOSTA_NACK+HOSTA_TMOE)))
		{
			/* any error */
			if (IS_MASK_SET(*asSMBus[channel].SMBusSTA, (HOSTA_BSER+HOSTA_FAIL)))
			{
				/* Reset SMBus */
				ResetSMBus(channel);
			}

			/* SMBus fail */
			SET_MASK(*SMBUS_CENTER_RESULT_TB[channel].status,(SMBUS_CENTER_RESULT_TB[channel].fail_bit));
		}
		else
		{
			/* Byte Done Status or Finish Interrupt or no any statys bit */
			if (smbus_protocol==Cmd_ReadBlock)
			{
				/*
				 * ReadBlock Command Protocol
				 */
				if (IS_MASK_SET(*asSMBus[channel].SMBusSTA, (HOSTA_FINTR+HOSTA_BDS)))
				{
					/* Only Byte Done Status or Finish Interrupt bit is set. */
					if (*SMBUS_CTRL_TBL[channel].bytecount==0x00)
					{
						*SMB_CENTER_I2C_INFO_TB[channel].i2c_rd_blk_ptr = smbus_data;
						*SMBUS_CTRL_TBL[channel].bytecount = *asSMBus[channel].SMBusData0;

						if (smbus_Bcunt)
						{
							*SMBUS_CTRL_TBL[channel].bytecount = smbus_Bcunt;
						}

						if (*SMBUS_CTRL_TBL[channel].bytecount>32)
						{
							/* DB_SMBusData[] max 32 bytes */
							*SMBUS_CTRL_TBL[channel].bytecount=32;
						}

						if (!*SMBUS_CTRL_TBL[channel].bytecount)
						{
							/* SMBus fail */
							SET_MASK(*SMBUS_CENTER_RESULT_TB[channel].status,(SMBUS_CENTER_RESULT_TB[channel].fail_bit));
						}
						else
						{
							uACPI_EC_SMBus.SMB_BCNT = *SMBUS_CTRL_TBL[channel].bytecount;
							u8EC_SMBusBCount = *SMBUS_CTRL_TBL[channel].bytecount;
							/* read data1 */
							**SMB_CENTER_I2C_INFO_TB[channel].i2c_rd_blk_ptr = *asSMBus[channel].SMBusBData;
							ECBTemp1 = *SMBUS_CTRL_TBL[channel].bytecount;
							ECBTemp1--;
							*SMBUS_CTRL_TBL[channel].bytecount=ECBTemp1;
							//*SMBUS_CTRL_TBL[channel].bytecount--;
						}
					}
					else
					{
						(*SMB_CENTER_I2C_INFO_TB[channel].i2c_rd_blk_ptr)++;
						**SMB_CENTER_I2C_INFO_TB[channel].i2c_rd_blk_ptr=*asSMBus[channel].SMBusBData;
						//*SMBUS_CTRL_TBL[channel].bytecount--;
						ECBTemp1 = *SMBUS_CTRL_TBL[channel].bytecount;
						ECBTemp1--;
						*SMBUS_CTRL_TBL[channel].bytecount=ECBTemp1;

						if (*SMBUS_CTRL_TBL[channel].bytecount==0x01)
						{
							SET_MASK(*asSMBus[channel].SMBusCTL,HOCTL_LABY);
						}
					}

					if (*SMBUS_CTRL_TBL[channel].bytecount!=0x00)
					{
						/* Byte count isn't 0. */
						*asSMBus[channel].SMBusSTA=0xFE;
						SET_MASK(*asSMBus[channel].SMBusIER, asSMBus[channel].IERFlag);
					}
					else
					{
						/* Byte count is 0. */
						CLEAR_MASK(*asSMBus[channel].SMBusCTL,HOCTL_LABY);

						if (IS_MASK_CLEAR(*SMBUS_CENTER_RESULT_TB[channel].status,(SMBUS_CENTER_RESULT_TB[channel].fail_bit)))
						{
							/* SMBus protocol OK */
							SET_MASK(*SMBUS_CENTER_RESULT_TB[channel].status,(SMBUS_CENTER_RESULT_TB[channel].ok_bit));
						}
					}
				}
				else
				{
					/* No any bit is set of host status register. */
					SET_MASK(*SMBUS_CENTER_RESULT_TB[channel].status,(SMBUS_CENTER_RESULT_TB[channel].fail_bit));    /* SMBus fail */
				}
			}
			else if (smbus_protocol==Cmd_WriteBlock)
			{
				/*
				 * WriteBlock Command Protocol
				 */
				if (IS_MASK_SET(*asSMBus[channel].SMBusSTA, (HOSTA_FINTR+HOSTA_BDS)))
				{
					/* Only Byte Done Status or Finish Interrupt bit is set. */
					//*SMBUS_CTRL_TBL[channel].bytecount--;
					ECBTemp1 = *SMBUS_CTRL_TBL[channel].bytecount;
					ECBTemp1--;
					*SMBUS_CTRL_TBL[channel].bytecount=ECBTemp1;

					if (*SMBUS_CTRL_TBL[channel].bytecount==0x00)
					{
						/* SMBus protocol OK */
						SET_MASK(*SMBUS_CENTER_RESULT_TB[channel].status,(SMBUS_CENTER_RESULT_TB[channel].ok_bit));
					}
					else
					{
						(*SMB_CENTER_I2C_INFO_TB[channel].i2c_wr_blk_ptr)++;
						*asSMBus[channel].SMBusBData=**SMB_CENTER_I2C_INFO_TB[channel].i2c_wr_blk_ptr;
						*asSMBus[channel].SMBusSTA=0xFE;
						SET_MASK(*asSMBus[channel].SMBusIER, asSMBus[channel].IERFlag);
					}
				}
				else
				{
					/* No any bit is set of host status register. */
					SET_MASK(*SMBUS_CENTER_RESULT_TB[channel].status,(SMBUS_CENTER_RESULT_TB[channel].fail_bit));   /* SMBus fail */
				}
			}
			else if (smbus_protocol==Cmd_I2cCompatible)
			{
				/*
				 * I2cCompatible Protocol
				 */
				if (IS_MASK_SET(*asSMBus[channel].SMBusSTA, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL + HOSTA_NACK + HOSTA_TMOE)))
				{
					/* No any bit is set of host status register. */
					SET_MASK(*SMBUS_CENTER_RESULT_TB[channel].status,(SMBUS_CENTER_RESULT_TB[channel].fail_bit));  /* SMBus fail */
				}
				else //if (IS_MASK_SET(*asSMBus[channel].SMBusSTA, (HOSTA_FINTR+HOSTA_BDS)))
				{
					if (*asSMBus[channel].SMBusSTA, HOSTA_BDS)
					{
						/* Only Byte Done Status or Finish Interrupt bit is set. */
						if (*SMB_CENTER_I2C_INFO_TB[channel].i2c_wr_len)
						{
							/* Write flow control */
							ECBTemp1 = *SMB_CENTER_I2C_INFO_TB[channel].i2c_wr_len;
							ECBTemp1--;
							*SMB_CENTER_I2C_INFO_TB[channel].i2c_wr_len = ECBTemp1;
							//*SMB_CENTER_I2C_INFO_TB[channel].i2c_wr_len--;

							if (*SMB_CENTER_I2C_INFO_TB[channel].i2c_wr_len != 0x00)
							{
								/* process write */
								(*SMB_CENTER_I2C_INFO_TB[channel].i2c_wr_blk_ptr)++;
								*asSMBus[channel].SMBusBData = **SMB_CENTER_I2C_INFO_TB[channel].i2c_wr_blk_ptr;
								*asSMBus[channel].SMBusSTA = HOSTA_BDS; /* clear bits */
							}
							else
							{
								if (*SMB_CENTER_I2C_INFO_TB[channel].i2c_rd_len)
								{
									/* Change direction */
									*asResetSMBusS[channel].SMBusCTL2 |= 0x0C;	/* Set I2C_SW_EN = 1, Set I2C_SW_WAIT = 1; */

									if (*SMB_CENTER_I2C_INFO_TB[channel].i2c_rd_len == 1)
									{
										SET_MASK(*asSMBus[channel].SMBusCTL, HOCTL_LABY);
									}

									*asResetSMBusS[channel].SMBusCTL2 &= 0xFB;    /* CLEAR I2C_SW_WAIT */
									*asSMBus[channel].SMBusSTA = HOSTA_BDS; /* clear bits */
								}
								else
								{
									*asResetSMBusS[channel].SMBusCTL2 &= 0xFD; 	// Disable I2C_EN
									*asSMBus[channel].SMBusSTA = 0xFE;		/* clear bits */
									SET_MASK(*SMBUS_CENTER_RESULT_TB[channel].status,(SMBUS_CENTER_RESULT_TB[channel].ok_bit)); /* SMBus protocol OK */
								}
							}
						}
						else if (*SMB_CENTER_I2C_INFO_TB[channel].i2c_rd_len)
						{
							/* read flow control */
							**SMB_CENTER_I2C_INFO_TB[channel].i2c_rd_blk_ptr = *asSMBus[channel].SMBusBData;
							//*SMB_CENTER_I2C_INFO_TB[channel].i2c_rd_len--;
							ECBTemp1 = *SMB_CENTER_I2C_INFO_TB[channel].i2c_rd_len;
							ECBTemp1--;
							*SMB_CENTER_I2C_INFO_TB[channel].i2c_rd_len = ECBTemp1;
							(*SMB_CENTER_I2C_INFO_TB[channel].i2c_rd_blk_ptr)++;   /* point to next address of variable */

							if (*SMB_CENTER_I2C_INFO_TB[channel].i2c_rd_len == 1)
							{
								SET_MASK(*asSMBus[channel].SMBusCTL, HOCTL_LABY);
							}

							*asSMBus[channel].SMBusSTA = HOSTA_BDS;    /* clear bits */
						}
					}

					if (*asSMBus[channel].SMBusSTA, HOSTA_FINTR)
					{
						if ((*SMB_CENTER_I2C_INFO_TB[channel].i2c_wr_len==0)&&(*SMB_CENTER_I2C_INFO_TB[channel].i2c_rd_len == 0))
						{
							*asResetSMBusS[channel].SMBusCTL2 &= 0xFD;	/* Disable I2C_EN */
							*asSMBus[channel].SMBusSTA = 0xFE;		/* clear bits */
							SET_MASK(*SMBUS_CENTER_RESULT_TB[channel].status,(SMBUS_CENTER_RESULT_TB[channel].ok_bit)); /* SMBus protocol OK */
							//}else if(*SMB_CENTER_I2C_INFO_TB[channel].i2c_wr_len!=0)
							//{
							//	SET_MASK(*SMBUS_CENTER_RESULT_TB[channel].status,(SMBUS_CENTER_RESULT_TB[channel].fail_bit));  /* SMBus fail */
						}
						else
						{
							//*asSMBus[channel].SMBusSTA = HOSTA_FINTR;		/* clear bits */
							SET_MASK(*asSMBus[channel].SMBusIER,asSMBus[channel].IERFlag);
						}
					}
					else
					{
						SET_MASK(*asSMBus[channel].SMBusIER,asSMBus[channel].IERFlag);
					}
				}
			}
			else
			{
				/*
				 * SendByte / RecvByte Command Protocol
				 * ReadByte / WriteByte Command Protocol
				 * ReadWord / WriteWord Command Protocol
				 */
				if (IS_MASK_SET(*asSMBus[channel].SMBusSTA, HOSTA_FINTR))
				{
					/* Only Finish Interrupt bit is set. */
					*smbus_data = *asSMBus[channel].SMBusData0; 	/* read data byte 1 */

					if (smbus_protocol==Cmd_ReadWord)
					{
						/* read word protocol */
						Tmp_XPntr = smbus_data;
						Tmp_XPntr++;
						*Tmp_XPntr=*asSMBus[channel].SMBusData1;           	/* read data byte 2 */
					}

					SET_MASK(*SMBUS_CENTER_RESULT_TB[channel].status,(SMBUS_CENTER_RESULT_TB[channel].ok_bit)); /* SMBus protocol OK */
				}
				else
				{
					/* No any bit is set of host status register. */
					SET_MASK(*SMBUS_CENTER_RESULT_TB[channel].status,(SMBUS_CENTER_RESULT_TB[channel].fail_bit));  /* SMBus protocol Fail */
				}
			}
		}
	}

	if (IS_MASK_SET(*SMBUS_CENTER_RESULT_TB[channel].status,(SMBUS_CENTER_RESULT_TB[channel].fail_bit)) || IS_MASK_SET(*SMBUS_CENTER_RESULT_TB[channel].status,(SMBUS_CENTER_RESULT_TB[channel].ok_bit)))
	{
		/*
		 * SMBus protocol Fail or OK
		 */
		*asResetSMBusS[channel].SMBusCTL2 &= 0xF5;        		/* Disable I2C_EN & I2C_SW_EN */
		*asSMBus[channel].SMBusSTA=0xFE;                   /* Clear Host Status register. */
		*SMBUS_CTRL_TBL[channel].inusing = 0;              /* Clear smbus in used flag. */
		/* Keep OEM service flag when smbus access fail */
		//if (table_type == smb_tb)
		//{
		//	CLEAR_MASK(*smb_cmd_tb_ptr->ConditionVar, smb_cmd_tb_ptr->Conditionflag);
		//}
		//else
		//{
		//	CLEAR_MASK(*i2c_cmd_tb_ptr->ConditionVar, i2c_cmd_tb_ptr->Conditionflag);
		//}

		if (IS_MASK_SET(*SMBUS_CENTER_RESULT_TB[channel].status,(SMBUS_CENTER_RESULT_TB[channel].fail_bit))) 		/* if protocol fail */
		{
			if (table_type == smb_tb)
			{
				smb_cmd_tb_ptr->errorfunc();
			}
			else
			{
				i2c_cmd_tb_ptr->errorfunc();
			}

			/*
			 * The Smbus index will point to next if service flag is clear.
			 * When access fail to keep service flag, need to increase index to next.
			 */
			tempSMBusindex = *SMBUS_CTRL_TBL[channel].index;
			tempSMBusindex ++;

			if (tempSMBusindex >= *SMBUS_CTRL_TBL[channel].tablesize)
			{
				tempSMBusindex=0x00;
			}

			*SMBUS_CTRL_TBL[channel].index = tempSMBusindex;
		}
		else
		{
			/* protocol OK */
			if ((channel==SmBat_Ch)&&(smbus_address==SmBat_Addr))
			{
				clear_bat1_fail_counter();
			}

			if (table_type == smb_tb)
			{
				/* clear OEM smbus service flag. */
				CLEAR_MASK(*smb_cmd_tb_ptr->ConditionVar, smb_cmd_tb_ptr->Conditionflag);
				smb_cmd_tb_ptr->hookfunc();
			}
			else
			{
				CLEAR_MASK(*i2c_cmd_tb_ptr->ConditionVar, i2c_cmd_tb_ptr->Conditionflag);
				i2c_cmd_tb_ptr->hookfunc();    /* OEM OK hook function */
			}
		}

		if (table_type == i2c_tb)
		{
			SMBus_CenterI2cBufLock = 0;
		}

		CLEAR_MASK(*SMBUS_CENTER_RESULT_TB[channel].status,SMBUS_CENTER_RESULT_TB[channel].ok_bit);
		CLEAR_MASK(*SMBUS_CENTER_RESULT_TB[channel].status,(SMBUS_CENTER_RESULT_TB[channel].fail_bit));/* To clear flag */
	}
}

//----------------------------------------------------------------------------
// The function of checking smbus need service
// Note :
//      Always return SMBus_ClearService, if SMBusCenter is no use function.
//----------------------------------------------------------------------------
UINT8 CheckSMBusNeedService(void)
{
	if ((u8Service_SMBus1==SMBus_NeedService)
			||(u8Service_SMBus2==SMBus_NeedService)
			||(u8Service_SMBus3==SMBus_NeedService)
#ifdef SMBUS4_SUPPORT
			||(u8Service_SMBus4==SMBus_NeedService)
#endif
#ifdef SMBUS5_SUPPORT
			||(u8Service_SMBus5==SMBus_NeedService)
#endif
#ifdef SMBUS6_SUPPORT
			||(u8Service_SMBus6==SMBus_NeedService)
#endif
	   )
	{
		return (SMBus_NeedService);
	}

	/* Always return SMBus_ClearService, if SMBusCenter is no use function. */
	return (SMBus_ClearService);
}




