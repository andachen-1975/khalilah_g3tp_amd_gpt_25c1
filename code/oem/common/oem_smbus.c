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
#endif /*(SMBUS_TOOL_SUPPORT)*/

#if (BAT_CHARGER_SUPPORT)

void Error_BAT1(void)
{
	SetBatFailCounter();
}

void Error_Null(void)
{
}

void Hook_Current(void)
{
	u8BAT1_Rate_L = (UINT8)u16BAT1_Current;
	u8BAT1_Rate_H = (UINT8)(u16BAT1_Current >> 8);
}

void Hook_Voltage(void)
{
	u8BAT1_Volt_L=(UINT8)u16BAT1_Voltage;
	u8BAT1_Volt_H=(UINT8)(u16BAT1_Voltage >> 8);;
}

void Hook_Temperature(void)
{
#if (HP_BLTE_BEHAVIOR)
	UINT16 Caltmp;
#endif /*(HP_BLTE_BEHAVIOR)*/
	u8BAT1_Temp_L = (UINT8)u16BAT1_Temp;
	u8BAT1_Temp_H = (UINT8)(u16BAT1_Temp >> 8);
#if (HP_BLTE_BEHAVIOR)

	if (IS_MASK_SET(u8BAT1_Misc5,BAT_LowTempEnv))
	{
		if (u16BAT1_Temp > T_SMB_10)
		{
			SetBatOcpMode();
			CLEAR_MASK(u8BAT1_Misc5,BAT_LowTempEnv);
		}
	}
	else
	{
		if (u16BAT1_Temp <= T_SMB_10)
		{
			SetBatOcpMode();
			Caltmp = u8Bat_Ocp_Peak;
			Caltmp = (Caltmp * 7) /10;
			u8Bat_Ocp_Peak = Caltmp;
			Caltmp = (u16Bat_Ocp_HiLimit * 7) /10;
			u16Bat_Ocp_HiLimit = Caltmp;
			Caltmp = (u16Bat_Ocp_LoLimit * 7) /10;
			u16Bat_Ocp_LoLimit = Caltmp;
			SET_MASK(u8BAT1_Misc5,BAT_LowTempEnv);
		}
	}

#endif /*(HP_BLTE_BEHAVIOR)*/
}

void Hook_Status(void)
{
	u8BAT1_Sta_L = (UINT8)u16BAT1_Status;
	u8BAT1_Sta_H = (UINT8)(u16BAT1_Status>>8);
#if (HP_BAT_CARE_SUPPORT)

	/* swelling issue */
	if (IS_MASK_SET(u8BAT1_Sta_L,sta_fully_charge))
	{
		if (u8RSOC_Chg_High_Limit)
		{
			SET_MASK(u8HP_Sys_Flag,HP_FullyCharged);
		}
	}

#endif
#if (HP_BLT_SUPPORT)

	if (IS_MASK_SET(u8BAT1_Sta_L,sta_fully_charge))
	{
		if (IS_MASK_SET(u8BAT1_Ctrl3,bat_low_temp))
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
	u8BAT1_Chg_Curr_L = (UINT8)u16BAT1_Chg_Curr;
	u8BAT1_Chg_Curr_H = (UINT8)(u16BAT1_Chg_Curr>>8);
#if (IR_SENSOR_SUPPORT && TYPEC_PD_CHARGER)

	if (u8Thermistor_Temp_Step <((sizeof(THERMISTOR_TEMP_TBL)/sizeof(Thermistor))-1))
	{
		if (u8IR_Sensor_Temp> THERMISTOR_TEMP_TBL[u8Thermistor_Temp_Step].TFanOn)
		{
			u8Thermistor_Temp_Step += 1;
		}
	}

	if (u8Thermistor_Temp_Step>0)
	{
		if (u8IR_Sensor_Temp< THERMISTOR_TEMP_TBL[u8Thermistor_Temp_Step].TFanOff)
		{
			u8Thermistor_Temp_Step-=1;
		}
	}

	if (SystemIsS0)
	{
		switch (u8Thermistor_Temp_Step)
		{
		case 0x00:
			if (u16BAT1_Chg_Curr!=0)
			{
				u16BAT1_Chg_Curr = ((u16BAT1_DCap * 7)/ 10);
			}

			break;

		case 0x01:
			if (u16BAT1_Chg_Curr!=0)
			{
				u16BAT1_Chg_Curr = ((u16BAT1_DCap * 5)/ 10);
			}

			break;

		default:
			if (u16BAT1_Chg_Curr!=0)
			{
				u16BAT1_Chg_Curr = ((u16BAT1_DCap * 7)/ 10);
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
			if ((u16BAT1_Chg_Curr == u16BAT1_DCap) || (u16BAT1_Chg_Curr == u16BAT1_DCap/2))
			{
				//adapter smaller than 90W use 0.7C
				u16BAT1_Chg_Curr = ((u16BAT1_DCap * 7)/ 10);
			}
		}
	}

#endif
}

void Hook_ChgVoltage(void)
{
	u8BAT1_Chg_Volt_L =(UINT8)u16BAT1_Chg_Volt;
	u8BAT1_Chg_Volt_H =(UINT8)(u16BAT1_Chg_Volt>>8);
}

void Hook_DesignCap(void)
{
}

void Hook_DesignVolt(void)
{
}

void Hook_FullCap(void)
{
	/*
	 * FCC change update FCC to OS
	 */
	if (u16BAT1_FCC_Last != u16BAT1_FCC)
	{
		u8BAT1_FCC_Chg_Time++;

		if (u8BAT1_FCC_Chg_Time > T_BAT_FULL_LIMIT)
		{
			/* don't update FCC when RSOC < 20% */
			if (IS_MASK_CLEAR(u8BAT1_Status,bat_low) && IS_MASK_SET(u8Sys_Ctrl1,acpi_os))
			{
				u16BAT1_FCC_Last = u16BAT1_FCC;
				ECQEvent(Q_UPDATE_FCC, SCIMODE_NORMAL);
			}

			u8BAT1_FCC_Chg_Time = 0;
		}
	}
}

void Hook_RSOC(void)
{
	u8bBAT1_Rsoc=u8BAT1_RSOC_L;
	u8BAT1_HP_RSOC_L=u8BAT1_RSOC_L;
#if (Note_BIOS_Batlow)
	BatteryLowEvent();
#endif
}

void Hook_RMCap(void)
{
	UINT16 wBAT_RMC_temp;
	UINT16 wBAT_FullCap_temp;

	if (IS_MASK_SET(u8BAT1_Sta_L,sta_fully_charge))
	{
		u8BAT1_RmCap_L = (UINT8)u16BAT1_FCC;
		u8BAT1_RmCap_H = (UINT8)(u16BAT1_FCC >> 8);
	}
	else
	{
		u8BAT1_RmCap_L = (UINT8)u16BAT1_RmCap;
		u8BAT1_RmCap_H = (UINT8)(u16BAT1_RmCap >> 8);
	}

	if (u8BAT_Critical_Time <= T_BAT_CRT_LOW_TIME)
	{
		wBAT_RMC_temp       = u16BAT1_RmCap;
		wBAT_FullCap_temp   = u16BAT1_FCC;

		if (u8BAT_Critical_Time >= 90)
		{
			;
		}
		else if (u8BAT_Critical_Time >= 60)
		{
			wBAT_RMC_temp = wBAT_RMC_temp + ((wBAT_FullCap_temp * 3) / 100);    // simulate add Soc 2%
			u8BAT1_RmCap_L = (wBAT_RMC_temp & 0x00FF);
			u8BAT1_RmCap_H = (wBAT_RMC_temp & 0xFF00) >>8;
		}

		if ((u8BAT_Critical_Time == 65) || (u8BAT_Critical_Time == 95))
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
	BAT1_Cycle_Count[0]=(UINT8)u16BAT1_Cycle_Count;
	BAT1_Cycle_Count[1]=(UINT8)(u16BAT1_Cycle_Count>>8);
}

void Hook_ManuName(void)
{
	UINT8 index;

	for (index=0; index<11; index++)
	{
		BAT1_Type_Buf[index]=BAT1_MName[index];
	}
}

void Hook_CellVolt(void)
{
	u8Cell_Count++;

	if (u16BAT1_DVolt > BAT_4CELL_VOLT)         /* design voltage over 14000mV for 4S */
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

void Error_PollThermalCPU(void)
{
	AddReadCPUErrorCUNT();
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
	i2C_Ch2WrBuf[0] = 0x11;
}


#if (IR_SENSOR_SUPPORT && (IR_SENSOR_TYPE == TI_IR_SENSOR))
void Read_IR_Sensor_OK(void)
{
	if (u8IR_Fail_Time != 0)
	{
		u8IR_Fail_Time = 0;
	}

	u8IR_Temp = (UINT8)(u16IR_Temp >> 7);
	IRTemperatureAVGStep(u8IR_Temp);

	/* for debug use!! */
	if (u8IR_Dbg_Temp!=0)
	{
		u8IR_Sensor_Temp = u8IR_Dbg_Temp;
	}
}

void Read_IR_Sensor_Fail(void)
{
	/*
	 * dynamic change to board sensor
	 * change to board sensor(thermistor)
	 */
	if (IS_MASK_SET(u8Thermal_Flag,ThermalInitOK))
	{
		if (++u8IR_Fail_Time >= 5)
		{
			CLEAR_MASK(u8Thermal_Flag,ThermalInitOK);
			u8IR_Fail_Time = 0; //mark for debug
			u8IR_Sensor_Temp = 0;
			InitThermalTable2();    // re load fan table for board sensor use!!
		}
	}
	else
	{
		u8IR_Sensor_Temp = 0;
	}
}
#endif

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
}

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

void Hook_Debug(UINT8 result)
{
}

enum smb1_tb_cmd
{
	smbtb1_cmd_idx0 = 0,
	smbtb1_cmd_idx1,


	smbtb1_cmd_idx_total,
};
enum i2c1_tb_cmd
{
	i2ctb1_cmd_idx0 = 0,
	i2ctb1_cmd_idx1 = 0,

	i2ctb1_cmd_idx_total,
};


const smb_command_set smb1_tbl[] =
{
	{ smbtb1_cmd_idx0, Cmd_ReadWord,     SmBat_Addr,   C_CELL1V, (UINT8 *) &U16Cell1_Volt,  Hook_Debug},
	{ smbtb1_cmd_idx1, Cmd_ReadWord,     SmBat_Addr,   C_CELL2V, (UINT8 *) &U16Cell1_Volt,  Hook_Debug},
};

const i2c_command_set i2c1_tbl[] =
{
	{ i2ctb1_cmd_idx0,SmBat_Addr,  1,   2, (UINT8 *) &U16Cell1_Volt, (UINT8 *) &U16Cell1_Volt, Hook_Debug},
};


//----------------------------------------------------------------------------
// SMBus channel table
//----------------------------------------------------------------------------
const SMBUS_COMMAND_SET SMBUS_CH1_TBL[] =
{
#ifdef SMBUS_TOOL_SUPPORT
	// SMBus protocol   Addr    Cmd     Data address    active flag and variable                                        byte cunt
	{ Cmd_RecvByte,     0x01,   0xFF,   &DB_SMBusData[0],  DB_R,   &u8EC_SMBusFlag1, Hook_SMB1Debug, Error_SMB1Debug,    0x00},
	{ Cmd_SendByte,     0x01,   0xFF,   &DB_SMBusData[0],  DB_S,   &u8EC_SMBusFlag1, Hook_SMB1Debug, Error_SMB1Debug,    0x00},
	{ Cmd_ReadByte,     0x01,   0xFF,   &DB_SMBusData[0],  DB_RB,  &u8EC_SMBusFlag1, Hook_SMB1Debug, Error_SMB1Debug,    0x00},
	{ Cmd_WriteByte,    0x01,   0xFF,   &DB_SMBusData[0],  DB_WB,  &u8EC_SMBusFlag1, Hook_SMB1Debug, Error_SMB1Debug,    0x00},
	{ Cmd_ReadWord,     0x01,   0xFF,   &DB_SMBusData[0],  DB_RW,  &u8EC_SMBusFlag1, Hook_SMB1Debug, Error_SMB1Debug,    0x00},
	{ Cmd_WriteWord,    0x01,   0xFF,   &DB_SMBusData[0],  DB_WW,  &u8EC_SMBusFlag1, Hook_SMB1Debug, Error_SMB1Debug,    0x00},
	{ Cmd_ReadBlock,    0x01,   0xFF,   &DB_SMBusData[0],  DB_RBB, &u8EC_SMBusFlag1, Hook_SMB1Debug, Error_SMB1Debug,    0x00},
	{ Cmd_WriteBlock,   0x01,   0xFF,   &DB_SMBusData[0],  DB_WBB, &u8EC_SMBusFlag1, Hook_SMB1Debug, Error_SMB1Debug,    0x00},
#endif /*SMBUS_TOOL_SUPPORT*/

#if (BAT_CHARGER_SUPPORT)
	// SMBus protocol   Addr            cmd         Date address        		active flag     	Variable        Hook func           Error func
	{ Cmd_ReadWord,     SmBat_Addr,     C_CELL1V,	(UINT8 *) &U16Cell1_Volt,		F_Bat_Cell1_Volt,  &u8SMBus1_Flag4,   Hook_CellVolt,      Error_Null,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_CELL2V, (UINT8 *) &u16Cell2_Volt,   	F_Bat_Cell2_Volt,  &u8SMBus1_Flag4,   Hook_CellVolt,      Error_Null,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_CELL3V, (UINT8 *) &u16Cell3_Volt,   	F_Bat_Cell3_Volt,  &u8SMBus1_Flag4,   Hook_CellVolt,      Error_Null,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_CELL4V, (UINT8 *) &u16Cell4_Volt,   	F_Bat_Cell4_Volt,  &u8SMBus1_Flag4,   Hook_CellVolt,      Error_Null,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_CURRENT, (UINT8 *) &u16BAT1_Current, 	F_Bat_Curr,     &u8SMBus1_Flag3,   Hook_Current,       Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_VOLT, (UINT8 *) &u16BAT1_Voltage,    F_Bat_Volt,      &u8SMBus1_Flag3,   Hook_Voltage,       Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_TEMP, (UINT8 *) &u16BAT1_Temp,    	F_Bat_Temp,      &u8SMBus1_Flag3,   Hook_Temperature,   Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_BATSTS, (UINT8 *) &u16BAT1_Status, 	F_Bat_Status,     &u8SMBus1_Flag3,   Hook_Status,        Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_CHG_I,	(UINT8 *) &u16BAT1_Chg_Curr,		F_Bat_Chg_Curr,        &u8SMBus1_Flag3,   Hook_ChgCurrent,    Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_CHG_VOLT, (UINT8 *) &u16BAT1_Chg_Volt,   	F_Bat_Chg_Volt,        &u8SMBus1_Flag3,   Hook_ChgVoltage,    Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_DCAP, (UINT8 *) &u16BAT1_DCap,		F_Bat_Dsg_Curr,        &u8SMBus1_Flag3,   Hook_DesignCap,     Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_DVOLT, (UINT8 *) &u16BAT1_DVolt,   	F_Bat_Dsg_Volt,        &u8SMBus1_Flag3,   Hook_DesignVolt,    Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_FCCAP, (UINT8 *) &u16BAT1_FCC,   		F_Bat_Full_Cap,   &u8SMBus1_Flag4,   Hook_FullCap,       Error_BAT1,  0x00    },
	{ Cmd_ReadByte,     SmBat_Addr,     C_RSOC,     &u8BAT1_RSOC_L,      		F_Bat_RSOC,      &u8SMBus1_Flag4,   Hook_RSOC,          Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_RMCAP, (UINT8 *) &u16BAT1_RmCap,   	F_Bat_Rem_Cap,       &u8SMBus1_Flag4,   Hook_RMCap,         Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_CYCLE, (UINT8 *) &u16BAT1_Cycle_Count, F_Bat_Cycle_Count,&u8SMBus1_Flag4,   Hook_CycleCount,    Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_MAX_ERR, (UINT8 *) &BAT1_MaxErr,  	F_Bat_Max_Error,  &u8SMBus1_Flag2,   Hook_Null,      	 Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_DATE,	(UINT8 *) &BAT1_Date,  		F_Bat_Date,  	   &u8SMBus1_Flag2,   Hook_Null,          Error_BAT1,  0x00    },
	{ Cmd_ReadWord,     SmBat_Addr,     C_SPEC,	(UINT8 *) &BAT1_Spec,  		F_Bat_Spec,  	   &u8SMBus1_Flag2,   Hook_Null,          Error_BAT1,  0x00    },
	{ Cmd_ReadBlock,    SmBat_Addr,     C_DCHEM,	(UINT8 *) &BAT1_Chem,  		F_Bat_Chem,     &u8SMBus1_Flag2,   Hook_Null,          Error_BAT1,  0x00    },
	{ Cmd_ReadBlock,    SmBat_Addr,     C_DNAME,	(UINT8 *) &BAT1_DName,  		F_Bat_Dev_Name,     &u8SMBus1_Flag2,   Hook_Null,          Error_BAT1,  0x00    },
	{ Cmd_ReadBlock,    SmBat_Addr,     CT_LABEL,	(UINT8 *) &BAT1_CTLabel, 	Cmd_Bat_CT_Label,   &u8SMBus1_Flag2,   Hook_Null,          Error_BAT1,  0x00    },
	{ Cmd_ReadBlock,    SmBat_Addr,     C_MNAME,	(UINT8 *) &BAT1_MName,  		F_Bat_Mfg_Name,     &u8SMBus1_Flag2,   Hook_ManuName,      Error_BAT1,  0x00    },
	{ Cmd_WriteWord,    Charger_Addr,   C_INPUT_C, (UINT8 *) &u16SBC_Input_Current,  	F_SBC_IC_Watt,  &u8SMBus1_Flag6,   HookWriteChgIC,     HookChgFail, 0x00    },
	{ Cmd_WriteWord,    Charger_Addr,   C_SYS_VOLT, (UINT8 *) &u16SBC_SYS_Voltage,  F_SBC_Sys_Volt,     &u8SMBus1_Flag6,   Hook_Null,      	 HookChgFail, 0x00    },
	{ Cmd_WriteWord,    Charger_Addr,   C_CHG_VOLT, (UINT8 *) &u16SBC_Charge_Voltage,  	F_SBC_Chg_Volt,    &u8SMBus1_Flag6,   Hook_Null,      	 HookChgFail, 0x00    },
	{ Cmd_WriteWord,    Charger_Addr,   C_CHG_I,	(UINT8 *) &u16SBC_Charge_Current,  	F_SBC_Chhg_Curr,    &u8SMBus1_Flag6,   Hook_Null,      	 HookChgFail, 0x00    },
	{ Cmd_WriteWord,    Charger_Addr,   C_AC_PHOT, (UINT8 *) &u16SBC_AC_Prochot, 	F_SBC_AC_Prochot,     &u8SMBus1_Flag6,   Hook_Null,     	 HookChgFail, 0x00    },
	{ Cmd_WriteWord,    Charger_Addr,   C_DC_PHOT,	(UINT8 *) &u16SBC_DC_Prochot, 	F_SBC_DC_Prochot,     &u8SMBus1_Flag6,   Hook_Null,      	 HookChgFail, 0x00    },
	{ Cmd_WriteWord,    Charger_Addr,   C_AC_LIM2,	(UINT8 *) &u16SBC_AC_Limit2, 	F_SBC_AC_Lim2,     &u8SMBus1_Flag6,   Hook_Null,      	 HookChgFail, 0x00    },
	{ Cmd_WriteWord,    Charger_Addr,   C_CHG_OPT1, (UINT8 *) &u16SBC_Control1, 	F_SBC_Set_Opt1,   &u8SMBus1_Flag7,   Hook_Null,          HookChgFail, 0x00    },
	{ Cmd_WriteWord,    Charger_Addr,   C_CHG_OPT2, (UINT8 *) &u16SBC_Control2, 	F_SBC_Set_Opt2,   &u8SMBus1_Flag7,   Hook_Null,          HookChgFail, 0x00    },
	{ Cmd_WriteWord,    Charger_Addr,   C_CHG_OPT3, (UINT8 *) &u16SBC_Control3, 	F_SBC_Set_Opt3,   &u8SMBus1_Flag7,   Hook_Null,          HookChgFail, 0x00    },
	{ Cmd_ReadWord,     Charger_Addr,   C_INPUT_C, (UINT8 *) &u16SBC_R_IN_Current,  F_SBC_Get_Inp_Curr,  &u8SMBus1_Flag9,   Hook_Null,     	 HookChgFail, 0x00    },
	{ Cmd_ReadWord,     Charger_Addr,   C_SYS_VOLT, (UINT8 *) &u16SBC_R_SYS_Voltage,  F_SBC_Get_SYS_V, &u8SMBus1_Flag8,   Hook_Null,      	 HookChgFail, 0x00    },
	{ Cmd_ReadWord,     Charger_Addr,   C_CHG_VOLT, (UINT8 *) &u16SBC_R_Chg_Voltage, F_SBC_Get_Chg_Volt,  &u8SMBus1_Flag9,   Hook_Null,      	 HookChgFail, 0x00    },
	{ Cmd_ReadWord,     Charger_Addr,   C_CHG_I,	(UINT8 *) &u16SBC_R_Chg_Current, F_SBC_Get_Chg_Curr,  &u8SMBus1_Flag9,   Hook_Null,      	 HookChgFail, 0x00    },
	{ Cmd_ReadWord,     Charger_Addr,   C_AC_PHOT, (UINT8 *) &u16SBC_R_AC_Prochot, F_SBC_Get_AC_PH,  &u8SMBus1_Flag8,   Hook_Null,     	 HookChgFail, 0x00    },
	{ Cmd_ReadWord,     Charger_Addr,   C_DC_PHOT,	(UINT8 *) &u16SBC_R_DC_Prochot, F_SBC_Get_DC_PH,  &u8SMBus1_Flag8,   Hook_Null,      	 HookChgFail, 0x00    },
	{ Cmd_ReadWord,     Charger_Addr,   C_AC_LIM2,	(UINT8 *) &u16SBC_R_AC_Limit2, F_SBC_Get_AC_Lim2,   &u8SMBus1_Flag8,   Hook_Null,      	 HookChgFail, 0x00    },
	{ Cmd_ReadWord,     Charger_Addr,   C_CHG_OPT1, (UINT8 *) &u16SBC_R_Control1, F_SBC_Get_Opt1,    &u8SMBus1_Flag8,   Hook_Null,          HookChgFail, 0x00    },
	{ Cmd_ReadWord,     Charger_Addr,   C_CHG_OPT2, (UINT8 *) &u16SBC_R_Control2, F_SBC_Get_Opt2,    &u8SMBus1_Flag8,   Hook_Null,          HookChgFail, 0x00    },
	{ Cmd_ReadWord,     Charger_Addr,   C_CHG_OPT3, (UINT8 *) &u16SBC_R_Control3, F_SBC_Get_Opt3,    &u8SMBus1_Flag8,   Hook_Null,          HookChgFail, 0x00    },
#endif
	//For I2C used
	/*  SMBus protocol  Addr        ID Index	Useless             Useless         Useless         Hook ok             Hook Fail       Useless  */
	{ Cmd_I2cCompatible,0xff,       0,          &DB_SMBusData[0],      F_I2C_Test0,       &u8SMBus1_Flag5,   Hook_I2C1_OK,       Hook_I2C1_FAIL,	0x00},
	{ Cmd_I2cCompatible,0xff,       1,          &DB_SMBusData[0],      F_I2C_Test1,       &u8SMBus1_Flag5,   Hook_I2C1_OK,       Hook_I2C1_FAIL,	0x00},

};



//----------------------------------------------------------------------------
// SMBus channe2 table
//----------------------------------------------------------------------------
const SMBUS_COMMAND_SET SMBUS_CH2_TBL[] =
{
#ifdef SMBUS_TOOL_SUPPORT
	// SMBus protocol   Addr    Cmd     Data address    active flag and variable                                        byte cunt
	{ Cmd_RecvByte,     0x01,   0xFF,   &DB_SMBusData[0],  DB_R,   &u8EC_SMBusFlag2, Hook_SMB2Debug, Error_SMB2Debug,    0x00},
	{ Cmd_SendByte,     0x01,   0xFF,   &DB_SMBusData[0],  DB_S,   &u8EC_SMBusFlag2, Hook_SMB2Debug, Error_SMB2Debug,    0x00},
	{ Cmd_ReadByte,     0x01,   0xFF,   &DB_SMBusData[0],  DB_RB,  &u8EC_SMBusFlag2, Hook_SMB2Debug, Error_SMB2Debug,    0x00},
	{ Cmd_WriteByte,    0x01,   0xFF,   &DB_SMBusData[0],  DB_WB,  &u8EC_SMBusFlag2, Hook_SMB2Debug, Error_SMB2Debug,    0x00},
	{ Cmd_ReadWord,     0x01,   0xFF,   &DB_SMBusData[0],  DB_RW,  &u8EC_SMBusFlag2, Hook_SMB2Debug, Error_SMB2Debug,    0x00},
	{ Cmd_WriteWord,    0x01,   0xFF,   &DB_SMBusData[0],  DB_WW,  &u8EC_SMBusFlag2, Hook_SMB2Debug, Error_SMB2Debug,    0x00},
	{ Cmd_ReadBlock,    0x01,   0xFF,   &DB_SMBusData[0],  DB_RBB, &u8EC_SMBusFlag2, Hook_SMB2Debug, Error_SMB2Debug,    0x00},
	{ Cmd_WriteBlock,   0x01,   0xFF,   &DB_SMBusData[0],  DB_WBB, &u8EC_SMBusFlag2, Hook_SMB2Debug, Error_SMB2Debug,    0x00},
#endif /*SMBUS_TOOL_SUPPORT*/
	/*  SMBus protocol  Addr        ID Index    Useless             Useless         Useless         Hook ok             Hook Fail       Useless  */
	{ Cmd_I2cCompatible,0xff,       0, 			&DB_SMBusData[0],      F_I2C_Test2,     &u8SMBus1_Flag5,   Hook_I2C2_OK,       Hook_I2C2_FAIL,	0x00},
	{ Cmd_I2cCompatible,0xff,       1, 			&DB_SMBusData[0],      F_I2C_Test3,     &u8SMBus1_Flag5,   Hook_I2C2_OK,       Hook_I2C2_FAIL,	0x00},

#if (IR_SENSOR_SUPPORT && (IR_SENSOR_TYPE == TI_IR_SENSOR))
	{ Cmd_ReadWord, IRThermalAddr,   Ti_Object_Temp, &u16IR_Temp,  F_Poll_IR_Sensor,   &u8SMBus2_Flag1,   Read_IR_Sensor_OK,  Read_IR_Sensor_Fail,    0x00},
#endif

#if (VGA_TEMP_SENSOR_SUPPORT)
	{ Cmd_ReadByte, VGASensorAddr,  VGASensorCmd,   &u8Temp_GPU_Temp, F_Poll_GPU,  &u8SMBus2_Flag1,   Hook_PollVGA,   Error_PollVGA,  0x00    },
#endif
	{ Cmd_ReadByte, CPUThermalAddr, CPURemoteCmd,	&u8Temp_CPU_Temp, F_Poll_CPU,	&u8SMBus2_Flag1,	Hook_PollCPU,	Error_PollThermalCPU,	0x00	},
	//For I2C used

#if (TEMP_SENSOR_SUPPORT)
	//{ Cmd_ReadByte, DDRThermalAddr, CPURemoteCmd,   &Temp_DDR_Temp,   PollDDR,  &u8SMBus2_Flag1,   Hook_PollDDR,   Error_PollDDR,  0x00    },
	{ Cmd_ReadByte, G753_Addr, Read_Local,   &u8G753_THM_Temp, F_Poll_Thermal_IC2,  &u8SMBus2_Flag2, Hook_PollThermal, Error_PollThermal,  0x00},
	{ Cmd_ReadByte, G781_1_Addr, Read_Local, &u8G781_THM_Temp,  F_Poll_Thermal_IC1, &u8SMBus2_Flag1, Hook_PollThermal, Error_PollThermal,  0x00},
#endif

};

//----------------------------------------------------------------------------
// SMBus channe3 table
//----------------------------------------------------------------------------
const SMBUS_COMMAND_SET SMBUS_CH3_TBL[] =
{
#ifdef SMBUS_TOOL_SUPPORT
	// SMBus protocol   Addr    Cmd     Data address    active flag and variable                                    byte cunt
	{ Cmd_RecvByte, 0x01,   0xFF,   &DB_SMBusData[0],  DB_R,   &u8EC_SMBusFlag3, Hook_SMB3Debug, Error_SMB3Debug,    0x00},
	{ Cmd_SendByte, 0x01,   0xFF,   &DB_SMBusData[0],  DB_S,   &u8EC_SMBusFlag3, Hook_SMB3Debug, Error_SMB3Debug,    0x00},
	{ Cmd_ReadByte, 0x01,   0xFF,   &DB_SMBusData[0],  DB_RB,  &u8EC_SMBusFlag3, Hook_SMB3Debug, Error_SMB3Debug,    0x00},
	{ Cmd_WriteByte,0x01,   0xFF,   &DB_SMBusData[0],  DB_WB,  &u8EC_SMBusFlag3, Hook_SMB3Debug, Error_SMB3Debug,    0x00},
	{ Cmd_ReadWord, 0x01,   0xFF,   &DB_SMBusData[0],  DB_RW,  &u8EC_SMBusFlag3, Hook_SMB3Debug, Error_SMB3Debug,    0x00},
	{ Cmd_WriteWord,0x01,   0xFF,   &DB_SMBusData[0],  DB_WW,  &u8EC_SMBusFlag3, Hook_SMB3Debug, Error_SMB3Debug,    0x00},
	{ Cmd_ReadBlock,0x01,   0xFF,   &DB_SMBusData[0],  DB_RBB, &u8EC_SMBusFlag3, Hook_SMB3Debug, Error_SMB3Debug,    0x00},
	{ Cmd_WriteBlock,0x01,  0xFF,   &DB_SMBusData[0],  DB_WBB, &u8EC_SMBusFlag3, Hook_SMB3Debug, Error_SMB3Debug,    0x00},
#endif /*SMBUS_TOOL_SUPPORT*/
	/*  SMBus protocol  Addr    ID Index		Useless             Useless        Useless          Hook ok            Hook Fail        Useless  */
	{ Cmd_I2cCompatible,0xFF,   0,              &DB_SMBusData[0],      F_I2C_Test4,    &u8SMBus1_Flag5,   Hook_I2C3_OK,       Hook_I2C3_FAIL,	0x00},
	{ Cmd_I2cCompatible,0xFF,   1,              &DB_SMBusData[0],      F_I2C_Test5,    &u8SMBus1_Flag5,   Hook_I2C3_OK,       Hook_I2C3_FAIL,	0x00},
};

//----------------------------------------------------------------------------
// SMBus channe4 table
//----------------------------------------------------------------------------
const SMBUS_COMMAND_SET SMBUS_CH4_TBL[] =
{
#ifdef SMBUS_TOOL_SUPPORT
	// SMBus protocol   Addr    Cmd     Data address    active flag and variable                                    byte cunt
	{ Cmd_RecvByte, 0x01,   0xFF,   &DB_SMBusData[0],  DB_R,   &u8EC_SMBusFlag4, Hook_SMB4Debug, Error_SMB4Debug,    0x00},
	{ Cmd_SendByte, 0x01,   0xFF,   &DB_SMBusData[0],  DB_S,   &u8EC_SMBusFlag4, Hook_SMB4Debug, Error_SMB4Debug,    0x00},
	{ Cmd_ReadByte, 0x01,   0xFF,   &DB_SMBusData[0],  DB_RB,  &u8EC_SMBusFlag4, Hook_SMB4Debug, Error_SMB4Debug,    0x00},
	{ Cmd_WriteByte,0x01,   0xFF,   &DB_SMBusData[0],  DB_WB,  &u8EC_SMBusFlag4, Hook_SMB4Debug, Error_SMB4Debug,    0x00},
	{ Cmd_ReadWord, 0x01,   0xFF,   &DB_SMBusData[0],  DB_RW,  &u8EC_SMBusFlag4, Hook_SMB4Debug, Error_SMB4Debug,    0x00},
	{ Cmd_WriteWord,0x01,   0xFF,   &DB_SMBusData[0],  DB_WW,  &u8EC_SMBusFlag4, Hook_SMB4Debug, Error_SMB4Debug,    0x00},
	{ Cmd_ReadBlock,0x01,   0xFF,   &DB_SMBusData[0],  DB_RBB, &u8EC_SMBusFlag4, Hook_SMB4Debug, Error_SMB4Debug,    0x00},
	{ Cmd_WriteBlock,0x01,  0xFF,   &DB_SMBusData[0],  DB_WBB, &u8EC_SMBusFlag4, Hook_SMB4Debug, Error_SMB4Debug,    0x00},
#endif /* SMBUS_TOOL_SUPPORT*/
#ifdef HP_GSENSOR
	{ Cmd_ReadByte, AccelAddr,  OutX,       &u8GS_OutX,       F_Poll_GSensor_X,   &u8SMBus2_Flag1,   Hook_GSX,   Error_GS,   0x00    },
	{ Cmd_ReadByte, AccelAddr,  OutY,       &u8GS_OutY,       F_Poll_GSensor_Y,   &u8SMBus2_Flag1,   Hook_GSY,   Error_GS,   0x00    },
	{ Cmd_ReadByte, AccelAddr,  OutZ,       &u8GS_OutZ,       F_Poll_GSensor_Z,   &u8SMBus2_Flag1,   Hook_GSZ,   Error_GS,   0x00    },
	{ Cmd_ReadByte, AccelAddr,  INT2_SRC,   &u8GS_INT2_SRC,   F_Poll_GSensor_Int,&u8SMBus2_Flag1,   Hook_GSINT, Error_GS,   0x00    },
#endif
	//For I2C used
	{ Cmd_I2cCompatible,0xFF,   0,       	&DB_SMBusData[0],  F_I2C_Test6,       &u8SMBus1_Flag5,   Hook_I2C4_OK,       Hook_I2C4_FAIL,0x00},
	{ Cmd_I2cCompatible,0xFF,   1,          &DB_SMBusData[0],  F_I2C_Test7,       &u8SMBus1_Flag5,   Hook_I2C4_OK,       Hook_I2C4_FAIL,0x00},

};

//----------------------------------------------------------------------------
// SMBus channel table
//----------------------------------------------------------------------------
const I2C_COMMAND_SET I2C_CH1_TBL[] =
{
	/*  hook Parameter setting function */
	{ 0,0,Hook_I2C_Ch1_DummySet },     // id 0
	{ 0,0,Hook_I2C_Ch1_DummySet },     // id 1
};


const I2C_COMMAND_SET I2C_CH2_TBL[] =
{
	/*  hook Parameter setting function */
	{ 0,0,Hook_I2C_Ch2_DummySet },      // id 0
	{ 0,0,Hook_I2C_Ch2_DummySet },      // id 1
	{ 1,2,Hook_I2C_Ch2_IR_Calipile},    //id 4
};

const I2C_COMMAND_SET I2C_CH3_TBL[] =
{
	/*  hook Parameter setting function */
	{ 0,0,Hook_I2C_Ch3_DummySet     },     // id 0
	{ 0,0,Hook_I2C_Ch3_DummySet     },     // id 1
};

const I2C_COMMAND_SET I2C_CH4_TBL[] =
{
	/*  hook Parameter setting function */
	{ 0,0,Hook_I2C_Ch4_DummySet },     // id 0
	{ 0,0,Hook_I2C_Ch4_DummySet },     // id 1
};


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
	/* SM BUS #1 */
	u8SMBus2_Flag1 = 0x00;
	u8SMBus2_Flag2 = 0x00;
	CLEAR_MASK(IER1,Int_SMBUS1);
	ISR1 = Int_SMBUS1;
	u8Service_SMBus2=0;
	u8SMBus2_InUsing=0;
	u8I2C2_Wr_Len=0x00;
	u8SMBus2_Counter=0x00;
	u8SMBus2_Index=0x00;
	/* SM BUS #3 */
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
	{   &u8SMBus1_Index,  &u8SMBus1_Counter,  &u8I2C1_Wr_Len, &u8SMBus1_InUsing,  &u8SMBus1_TableSize, &u8Service_SMBus1,   service_smbus1  },
	{   &u8SMBus2_Index,  &u8SMBus2_Counter,  &u8I2C2_Wr_Len, &u8SMBus2_InUsing,  &u8SMBus2_TableSize, &u8Service_SMBus2,   service_smbus2  },
	{   &u8SMBus3_Index,  &u8SMBus3_Counter,  &u8I2C3_Wr_Len, &u8SMBus3_InUsing,  &u8SMBus3_TableSize, &u8Service_SMBus3,   service_smbus3  },
	{   &u8SMBus4_Index,  &u8SMBus4_Counter,  &u8I2C4_Wr_Len, &u8SMBus4_InUsing,  &u8SMBus4_TableSize, &u8Service_SMBus4,   service_smbus4  },
};

//----------------------------------------------------------------------------
// To calculate smbus table size.
//----------------------------------------------------------------------------
void CheckSMBusTableSize(void)
{
	u8SMBus1_TableSize = (sizeof(SMBUS_CH1_TBL)/sizeof(SMBUS_COMMAND_SET));
	u8SMBus2_TableSize = (sizeof(SMBUS_CH2_TBL)/sizeof(SMBUS_COMMAND_SET));
	u8SMBus3_TableSize = (sizeof(SMBUS_CH3_TBL)/sizeof(SMBUS_COMMAND_SET));
	u8SMBus4_TableSize = (sizeof(SMBUS_CH4_TBL)/sizeof(SMBUS_COMMAND_SET));
}

//----------------------------------------------------------------------------
// To service SMBus
//----------------------------------------------------------------------------
void service_smbus(void)
{
	if (u8Service_SMBus1==SMBus_NeedService)
	{
		u8Service_SMBus1=SMBus_ClearService;
		service_smbus1();
	}

	if (u8Service_SMBus2==SMBus_NeedService)
	{
		u8Service_SMBus2=SMBus_ClearService;
		service_smbus2();
	}

	if (u8Service_SMBus3==SMBus_NeedService)
	{
		u8Service_SMBus3=SMBus_ClearService;
		service_smbus3();
	}

	if (u8Service_SMBus4==SMBus_NeedService)
	{
		u8Service_SMBus4=SMBus_ClearService;
		service_smbus4();
	}
}

//----------------------------------------------------------------------------
// SMBus channelx service function
//----------------------------------------------------------------------------
void SMBusCenterSelection(UINT8 channel)
{
	UINT8 tempSMBusindex;
	UINT8 smbus_cmd;
	UINT8 smbus_address;
	UINT8 *smbus_data=0;
	UINT8 smbus_Bcunt;
	UINT8 smbus_flag;
	UINT8 smbus_protocol;
	UINT8 i2ctbid;
	tempSMBusindex = *SMBUS_CTRL_TBL[channel].index;

	if (*SMBUS_CTRL_TBL[channel].inusing !=0x00)
	{
		(*SMBUS_CTRL_TBL[channel].timeout)++;

		if ((*SMBUS_CTRL_TBL[channel].timeout) > 50)
		{
			/* TotalSMBusChannel x 50 ms */
			ResetSMBus(channel);

			/*
			 * SMBus timeout routine.
			 */
			switch (channel)            /* Channel selection */
			{
			case SMbusCh1:              /* Channel 1 */
				CLEAR_MASK(*SMBUS_CH1_TBL[tempSMBusindex].ConditionVar, SMBUS_CH1_TBL[tempSMBusindex].Conditionflag);
				(SMBUS_CH1_TBL[tempSMBusindex].errorfunc)();
				break;

			case SMbusCh2:              /* Channel 2 */
				CLEAR_MASK(*SMBUS_CH2_TBL[tempSMBusindex].ConditionVar, SMBUS_CH2_TBL[tempSMBusindex].Conditionflag);
				(SMBUS_CH2_TBL[tempSMBusindex].errorfunc)();
				break;

			case SMbusCh3:              /* Channel 3 */
				CLEAR_MASK(*SMBUS_CH3_TBL[tempSMBusindex].ConditionVar, SMBUS_CH3_TBL[tempSMBusindex].Conditionflag);
				(SMBUS_CH3_TBL[tempSMBusindex].errorfunc)();
				break;

			case SMbusCh4:              /* Channel 4 */
				CLEAR_MASK(*SMBUS_CH4_TBL[tempSMBusindex].ConditionVar, SMBUS_CH4_TBL[tempSMBusindex].Conditionflag);
				(SMBUS_CH4_TBL[tempSMBusindex].errorfunc)();
				break;
			}

			/*
			 *
			 */
			*SMBUS_CTRL_TBL[channel].inusing = 0x00;
			tempSMBusindex++;

			if (tempSMBusindex >= *SMBUS_CTRL_TBL[channel].tablesize)
			{
				tempSMBusindex=0x00;
			}
		}

		*SMBUS_CTRL_TBL[channel].index = tempSMBusindex;
	}
	else
	{
		*SMBUS_CTRL_TBL[channel].timeout = 0x00; /* Clear time-out flag. */
		smbus_flag = 0x00;              /* Pre-clear need service flag. */

		/*
		 *
		 */
		switch (channel)            /* Channel selection. */
		{
		case SMbusCh1:              /* Channel 1 */
			if (IS_MASK_SET(*SMBUS_CH1_TBL[tempSMBusindex].ConditionVar, SMBUS_CH1_TBL[tempSMBusindex].Conditionflag))
			{
				smbus_flag=0x01;    /* Need service. */
			}

			break;

		case SMbusCh2:              /* Channel 2 */
			if (IS_MASK_SET(*SMBUS_CH2_TBL[tempSMBusindex].ConditionVar, SMBUS_CH2_TBL[tempSMBusindex].Conditionflag))
			{
				smbus_flag=0x01;    /* Need service. */
			}

			break;

		case SMbusCh3:              /* Channel 3 */
			if (IS_MASK_SET(*SMBUS_CH3_TBL[tempSMBusindex].ConditionVar, SMBUS_CH3_TBL[tempSMBusindex].Conditionflag))
			{
				smbus_flag=0x01;    /* Need service. */
			}

			break;

		case SMbusCh4:              /* Channel 4 */
			if (IS_MASK_SET(*SMBUS_CH4_TBL[tempSMBusindex].ConditionVar, SMBUS_CH4_TBL[tempSMBusindex].Conditionflag))
			{
				smbus_flag=0x01;    /* Need service. */
			}

			break;

		default:
			break;
		}

		/*
		 *
		 */

		if (smbus_flag==0x00)           /* Don't need service. */
		{
			tempSMBusindex++;           /* next step. */

			if (tempSMBusindex >= *SMBUS_CTRL_TBL[channel].tablesize)
			{
				tempSMBusindex=0x00;
			}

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
			switch (channel)            /* Channel selection. */
			{
			case SMbusCh1:
				smbus_protocol = SMBUS_CH1_TBL[tempSMBusindex].protocol;
				smbus_cmd = SMBUS_CH1_TBL[tempSMBusindex].cmd;
				smbus_address = SMBUS_CH1_TBL[tempSMBusindex].address;
				smbus_data = SMBUS_CH1_TBL[tempSMBusindex].smbdata;
				smbus_Bcunt = SMBUS_CH1_TBL[tempSMBusindex].Bcunt;

				if (smbus_protocol==Cmd_WriteBlock)
				{
					if (smbus_address==0x01)
					{
						SMBus1_BlockPtr[0] = (volatile unsigned long)(&DB_SMBusData[0]);
						*asSMBus[channel].SMBusBData = ECMEM_U8(SMBus1_BlockPtr[0]);
					}
					else
					{
						SMBus1_BlockPtr[0] = (volatile unsigned long)SMBUS_CH1_TBL[tempSMBusindex].smbdata;
						*asSMBus[channel].SMBusBData = ECMEM_U8(SMBus1_BlockPtr[0]);
					}
				}
				else if (smbus_protocol==Cmd_I2cCompatible)
				{
					i2ctbid = SMBUS_CH1_TBL[tempSMBusindex].cmd;
					u8I2C1_Wr_Len  = I2C_CH1_TBL[i2ctbid].WrLen;
					u8I2C1_Rd_Len = I2C_CH1_TBL[i2ctbid].RdLen;
					smbus_address = SMBUS_CH1_TBL[tempSMBusindex].address;
					I2C_CH1_TBL[i2ctbid].hookfunc();
					SMBus1_BlockPtr[0]  = (volatile unsigned long)(&i2C_Ch1WrBuf[0]);
					SMBus1_BlockPtr2[0] = (volatile unsigned long)SMBUS_CH1_TBL[tempSMBusindex].smbdata;

					if (u8I2C1_Wr_Len ==0 && u8I2C1_Rd_Len == 0)
					{
						*SMBUS_CTRL_TBL[channel].inusing=0x00;
					}
				}

				break;

			case SMbusCh2:
				smbus_protocol = SMBUS_CH2_TBL[tempSMBusindex].protocol;
				smbus_cmd = SMBUS_CH2_TBL[tempSMBusindex].cmd;
				smbus_address = SMBUS_CH2_TBL[tempSMBusindex].address;
				smbus_data = SMBUS_CH2_TBL[tempSMBusindex].smbdata;
				smbus_Bcunt = SMBUS_CH2_TBL[tempSMBusindex].Bcunt;

				if (smbus_protocol==Cmd_WriteBlock)
				{
					if (smbus_address==0x01)
					{
						SMBus2_BlockPtr[0] = (volatile unsigned long)(&DB_SMBusData[0]);
						*asSMBus[channel].SMBusBData = ECMEM_U8(SMBus2_BlockPtr[0]);
					}
					else
					{
						SMBus2_BlockPtr[0] = (volatile unsigned long)SMBUS_CH2_TBL[tempSMBusindex].smbdata;
						*asSMBus[channel].SMBusBData = ECMEM_U8(SMBus2_BlockPtr[0]);
					}
				}
				else if (smbus_protocol==Cmd_I2cCompatible)
				{
					i2ctbid = SMBUS_CH2_TBL[tempSMBusindex].cmd;
					u8I2C2_Wr_Len  = I2C_CH2_TBL[i2ctbid].WrLen;
					u8I2C2_Rd_Len = I2C_CH2_TBL[i2ctbid].RdLen;
					smbus_address = SMBUS_CH2_TBL[tempSMBusindex].address;
					I2C_CH2_TBL[i2ctbid].hookfunc();
					SMBus2_BlockPtr[0]  = (volatile unsigned long)(&i2C_Ch2WrBuf[0]);
					SMBus2_BlockPtr2[0] = (volatile unsigned long)SMBUS_CH2_TBL[tempSMBusindex].smbdata;

					if (u8I2C2_Wr_Len ==0 && u8I2C2_Rd_Len == 0)
					{
						*SMBUS_CTRL_TBL[channel].inusing=0x00;
						return;
					}
				}

				break;

			case SMbusCh3:
				smbus_protocol = SMBUS_CH3_TBL[tempSMBusindex].protocol;
				smbus_cmd = SMBUS_CH3_TBL[tempSMBusindex].cmd;
				smbus_address = SMBUS_CH3_TBL[tempSMBusindex].address;
				smbus_data = SMBUS_CH3_TBL[tempSMBusindex].smbdata;
				smbus_Bcunt = SMBUS_CH3_TBL[tempSMBusindex].Bcunt;

				if (smbus_protocol==Cmd_WriteBlock)
				{
					if (smbus_address==0x01)
					{
						SMBus3_BlockPtr[0] = (volatile unsigned long)(&DB_SMBusData[0]);
						*asSMBus[channel].SMBusBData = ECMEM_U8(SMBus3_BlockPtr[0]);
					}
					else
					{
						SMBus3_BlockPtr[0] = (volatile unsigned long)SMBUS_CH3_TBL[tempSMBusindex].smbdata;
						*asSMBus[channel].SMBusBData = ECMEM_U8(SMBus3_BlockPtr[0]);
					}
				}
				else if (smbus_protocol==Cmd_I2cCompatible)
				{
					i2ctbid = SMBUS_CH3_TBL[tempSMBusindex].cmd;
					u8I2C3_Wr_Len  = I2C_CH3_TBL[i2ctbid].WrLen;
					u8I2C3_Rd_Len = I2C_CH3_TBL[i2ctbid].RdLen;
					smbus_address = SMBUS_CH3_TBL[tempSMBusindex].address;
					I2C_CH3_TBL[i2ctbid].hookfunc();
					SMBus3_BlockPtr[0]  = (volatile unsigned long)(&i2C_Ch3WrBuf[0]);
					SMBus3_BlockPtr2[0] = (volatile unsigned long)SMBUS_CH3_TBL[tempSMBusindex].smbdata;

					if (u8I2C3_Wr_Len ==0 && u8I2C3_Rd_Len == 0)
					{
						*SMBUS_CTRL_TBL[channel].inusing=0x00;
					}
				}

				break;

			case SMbusCh4:
				smbus_protocol = SMBUS_CH4_TBL[tempSMBusindex].protocol;
				smbus_cmd = SMBUS_CH4_TBL[tempSMBusindex].cmd;
				smbus_address = SMBUS_CH4_TBL[tempSMBusindex].address;
				smbus_data = SMBUS_CH4_TBL[tempSMBusindex].smbdata;
				smbus_Bcunt = SMBUS_CH4_TBL[tempSMBusindex].Bcunt;

				if (smbus_protocol==Cmd_WriteBlock)
				{
					if (smbus_address==0x01)
					{
						SMBus4_BlockPtr[0] = (volatile unsigned long)(&DB_SMBusData[0]);
						*asSMBus[channel].SMBusBData = ECMEM_U8(SMBus4_BlockPtr[0]);
					}
					else
					{
						SMBus4_BlockPtr[0] = (volatile unsigned long)SMBUS_CH4_TBL[tempSMBusindex].smbdata;
						*asSMBus[channel].SMBusBData = ECMEM_U8(SMBus4_BlockPtr[0]);
					}
				}
				else if (smbus_protocol==Cmd_I2cCompatible)
				{
					i2ctbid = SMBUS_CH4_TBL[tempSMBusindex].cmd;
					u8I2C4_Wr_Len  = I2C_CH4_TBL[i2ctbid].WrLen;
					u8I2C4_Rd_Len = I2C_CH4_TBL[i2ctbid].RdLen;
					smbus_address = SMBUS_CH4_TBL[tempSMBusindex].address;
					I2C_CH4_TBL[i2ctbid].hookfunc();
					SMBus4_BlockPtr[0]  = (volatile unsigned long)(&i2C_Ch4WrBuf[0]);
					SMBus4_BlockPtr2[0] = (volatile unsigned long)SMBUS_CH4_TBL[tempSMBusindex].smbdata;

					if (u8I2C4_Wr_Len ==0 && u8I2C4_Rd_Len == 0)
					{
						*SMBUS_CTRL_TBL[channel].inusing=0x00;
					}
				}

				break;

			default:
				break;
			}

			/*
			 *
			 */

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
				if ((smbus_address==0xff) || (smbus_address==0x01))
				{
					switch (channel)
					{
					case SMbusCh1 :
						PollRwI2cCompatible(channel,u8EC_SMBusAddr,u8I2C1_Wr_Len,u8I2C1_Rd_Len,&i2C_Ch1WrBuf[0],&i2C_Ch1RdBuf[0]);
						break;

					case SMbusCh2 :
						PollRwI2cCompatible(channel,u8EC_SMBusAddr,u8I2C2_Wr_Len,u8I2C2_Rd_Len,&i2C_Ch2WrBuf[0],&i2C_Ch2RdBuf[0]);
						break;

					case SMbusCh3 :
						PollRwI2cCompatible(channel,u8EC_SMBusAddr,u8I2C3_Wr_Len,u8I2C3_Rd_Len,&i2C_Ch3WrBuf[0],&i2C_Ch3RdBuf[0]);
						break;

					case SMbusCh4 :
						PollRwI2cCompatible(channel,u8EC_SMBusAddr,u8I2C4_Wr_Len,u8I2C4_Rd_Len,&i2C_Ch4WrBuf[0],&i2C_Ch4RdBuf[0]);
						break;
					}
				}
				else
				{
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
				}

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
	if (++u8SMBus_Select >= TotalSMBusChannel)
	{
		u8SMBus_Select=0x00;
	}

	SMBusCenterSelection(u8SMBus_Select);
}

//----------------------------------------------------------------------------
// Wait SMBus channel x free.
//----------------------------------------------------------------------------
void WaitSMBusCHxFree(BYTE channel)
{
	UINT8 tempSMBusindex;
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
			(SMBUS_CTRL_TBL[channel].servicefunc)();
		}
		else
		{
			if (Check_ETimer_T_Overflow()==ExTimerOverflow)
			{
				ResetSMBus(channel);

				/*
				 *
				 */
				switch (channel)           	/* Channel selection. */
				{
				case SMbusCh1:              /* Channel 1 */
					CLEAR_MASK(*SMBUS_CH1_TBL[tempSMBusindex].ConditionVar, SMBUS_CH1_TBL[tempSMBusindex].Conditionflag);
					(SMBUS_CH1_TBL[tempSMBusindex].errorfunc)();
					break;

				case SMbusCh2:              /* Channel 2 */
					CLEAR_MASK(*SMBUS_CH2_TBL[tempSMBusindex].ConditionVar, SMBUS_CH2_TBL[tempSMBusindex].Conditionflag);
					(SMBUS_CH2_TBL[tempSMBusindex].errorfunc)();
					break;

				case SMbusCh3:              /* Channel 3 */
					CLEAR_MASK(*SMBUS_CH3_TBL[tempSMBusindex].ConditionVar, SMBUS_CH3_TBL[tempSMBusindex].Conditionflag);
					(SMBUS_CH3_TBL[tempSMBusindex].errorfunc)();
					break;

				case SMbusCh4:              /* Channel 4 */
					CLEAR_MASK(*SMBUS_CH4_TBL[tempSMBusindex].ConditionVar, SMBUS_CH4_TBL[tempSMBusindex].Conditionflag);
					(SMBUS_CH4_TBL[tempSMBusindex].errorfunc)();
					break;
				}

				/*
				 *
				 */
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

//----------------------------------------------------------------------------
// SMBus channel 1 service function
//----------------------------------------------------------------------------
void service_smbus1(void)
{
	if (u8SMBus1_InUsing)
	{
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
			if (SMBUS_CH1_TBL[u8SMBus1_Index].protocol==Cmd_ReadBlock)
			{
				/*
				 * ReadBlock Command Protocol
				 */
				if (IS_MASK_SET(HOSTA_A, (HOSTA_FINTR+HOSTA_BDS)))
				{
					/* Only Byte Done Status or Finish Interrupt bit is set. */
					if (u8I2C1_Wr_Len==0x00)
					{
						SMBus1_BlockPtr[0] = (volatile unsigned long)SMBUS_CH1_TBL[u8SMBus1_Index].smbdata;
						u8I2C1_Wr_Len = D0REG_A;

						if (SMBUS_CH1_TBL[u8SMBus1_Index].Bcunt)
						{
							u8I2C1_Wr_Len = SMBUS_CH1_TBL[u8SMBus1_Index].Bcunt;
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
			else if (SMBUS_CH1_TBL[u8SMBus1_Index].protocol==Cmd_WriteBlock)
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
			else if (SMBUS_CH1_TBL[u8SMBus1_Index].protocol==Cmd_I2cCompatible)
			{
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
					*SMBUS_CH1_TBL[u8SMBus1_Index].smbdata = D0REG_A; 	/* read data byte 1 */

					if (SMBUS_CH1_TBL[u8SMBus1_Index].protocol==Cmd_ReadWord)
					{
						/* read word protocol */
						Tmp_XPntr = SMBUS_CH1_TBL[u8SMBus1_Index].smbdata;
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
		CLEAR_MASK(*SMBUS_CH1_TBL[u8SMBus1_Index].ConditionVar, SMBUS_CH1_TBL[u8SMBus1_Index].Conditionflag);
		/* clear OEM smbus service flag. */

		if (IS_MASK_SET(uSmbusX_Status,SMBus1_Fail)) 		/* if protocol fail */
		{
			(SMBUS_CH1_TBL[u8SMBus1_Index].errorfunc)();	/* OEM error hook function */
		}
		else
		{
			/* protocol OK */
			if (SMBUS_CH1_TBL[u8SMBus1_Index].address==SmBat_Addr)
			{
				clear_bat1_fail_counter();
			}

			(SMBUS_CH1_TBL[u8SMBus1_Index].hookfunc)();	/* OEM OK hook function */
		}

		CLEAR_MASK(uSmbusX_Status,SMBus1_OK);
		CLEAR_MASK(uSmbusX_Status,SMBus1_Fail); /* To clear flag */
	}
}

//----------------------------------------------------------------------------
// SMBus channel 2 service function
//----------------------------------------------------------------------------
void service_smbus2(void)
{
	if (u8SMBus2_InUsing)
	{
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
			if (SMBUS_CH2_TBL[u8SMBus2_Index].protocol==Cmd_ReadBlock)
			{
				/*
				 * ReadBlock Command Protocol
				 */
				if (IS_MASK_SET(HOSTA_B, (HOSTA_FINTR+HOSTA_BDS)))
				{
					/* Only Byte Done Status or Finish Interrupt bit is set. */
					if (u8I2C2_Wr_Len==0x00)
					{
						SMBus2_BlockPtr[0] = (volatile unsigned long)(SMBUS_CH2_TBL[u8SMBus2_Index].smbdata);
						u8I2C2_Wr_Len = D0REG_B;

						if (SMBUS_CH2_TBL[u8SMBus2_Index].Bcunt)
						{
							u8I2C2_Wr_Len = SMBUS_CH2_TBL[u8SMBus2_Index].Bcunt;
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
			else if (SMBUS_CH2_TBL[u8SMBus2_Index].protocol==Cmd_WriteBlock)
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
			else if (SMBUS_CH2_TBL[u8SMBus2_Index].protocol==Cmd_I2cCompatible)
			{
				/*
				 * I2cCompatible Protocol
				 */
				if (IS_MASK_SET(HOSTA_B, (HOSTA_FINTR+HOSTA_BDS)))
				{
					/* Only Byte Done Status or Finish Interrupt bit is set. */
					if (u8I2C2_Wr_Len)
					{
						//Write flow control
						u8I2C2_Wr_Len--;

						if (u8I2C2_Wr_Len != 0x00)
						{
							// process write
							(volatile unsigned long)SMBus2_BlockPtr[0]++;
							*asSMBus[1].SMBusBData = ECMEM_U8(SMBus2_BlockPtr[0]);
							*asSMBus[1].SMBusSTA = 0xFE; // clear bits
							SET_MASK(IER1,Int_SMBUS1);
						}
						else
						{
							if (u8I2C2_Rd_Len) //
							{
								//Change direction
								*asResetSMBusS[1].SMBusCTL2 |= 0x0C;        // Set I2C_SW_EN = 1, Set I2C_SW_WAIT = 1;
								*asResetSMBusS[1].SMBusCTL2 &= 0xFB;        // CLEAR I2C_SW_WAIT

								if (u8I2C2_Rd_Len == 1)
								{
									SET_MASK(*asSMBus[1].SMBusCTL, HOCTL_LABY);
								}

								*asSMBus[1].SMBusSTA = 0xFE; // clear bits
								SET_MASK(IER1,Int_SMBUS1);
							}
							else
							{
								// Stop and set ok
								*asResetSMBusS[1].SMBusCTL2 &= 0xFD;    // Disable I2C_EN
								*asSMBus[1].SMBusSTA = 0xFE;    // clear bits
								SET_MASK(uSmbusX_Status,SMBus2_OK);   // SMBus protocol OK
							}
						}
					}
					else if (u8I2C2_Rd_Len)
					{
						// read flow control
						ECMEM_U8(SMBus2_BlockPtr2[0]) = *asSMBus[1].SMBusBData;
						u8I2C2_Rd_Len--;
						(volatile unsigned long)SMBus2_BlockPtr2[0]++;                      // point to next address of variable

						if (u8I2C2_Rd_Len == 1)
						{
							*asSMBus[1].SMBusSTA = 0xFE; // clear bits
							SET_MASK(*asSMBus[1].SMBusCTL, HOCTL_LABY);
							SET_MASK(IER1,Int_SMBUS1);
						}
						else if (u8I2C2_Rd_Len == 0)
						{
							*asSMBus[1].SMBusSTA = 0xFE; // clear bits
							SET_MASK(uSmbusX_Status,SMBus2_OK);   // SMBus protocol OK
						}
						else
						{
							*asSMBus[1].SMBusSTA = 0xFE; // clear bits
							SET_MASK(IER1,Int_SMBUS1);
						}
					}
				}
				else                                        // No any bit is set of host status register.
				{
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
					*SMBUS_CH2_TBL[u8SMBus2_Index].smbdata = D0REG_B; // read data byte 1

					if (SMBUS_CH2_TBL[u8SMBus2_Index].protocol==Cmd_ReadWord) // read word protocol
					{
						Tmp_XPntr = SMBUS_CH2_TBL[u8SMBus2_Index].smbdata;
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
		CLEAR_MASK(*SMBUS_CH2_TBL[u8SMBus2_Index].ConditionVar, SMBUS_CH2_TBL[u8SMBus2_Index].Conditionflag);   // clear OEM smbus service flag.

		if (IS_MASK_SET(uSmbusX_Status,SMBus2_Fail)) // if protocol fail
		{
			(SMBUS_CH2_TBL[u8SMBus2_Index].errorfunc)();      // OEM error hook function
		}
		else                                        // protocol OK
		{
			(SMBUS_CH2_TBL[u8SMBus2_Index].hookfunc)();       // OEM OK hook function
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
	if (u8SMBus3_InUsing)
	{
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
			if (SMBUS_CH3_TBL[u8SMBus3_Index].protocol==Cmd_ReadBlock)
			{
				/*
				 * ReadBlock Command Protocol
				 */
				if (IS_MASK_SET(HOSTA_C, (HOSTA_FINTR+HOSTA_BDS)))
				{
					/* Only Byte Done Status or Finish Interrupt bit is set. */
					if (u8I2C3_Wr_Len==0x00)
					{
						SMBus3_BlockPtr[0] = (volatile unsigned long)SMBUS_CH3_TBL[u8SMBus3_Index].smbdata;
						u8I2C3_Wr_Len = D0REG_C;

						if (SMBUS_CH3_TBL[u8SMBus3_Index].Bcunt)
						{
							u8I2C3_Wr_Len = SMBUS_CH3_TBL[u8SMBus3_Index].Bcunt;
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
			else if (SMBUS_CH3_TBL[u8SMBus3_Index].protocol==Cmd_WriteBlock)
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
			else if (SMBUS_CH3_TBL[u8SMBus3_Index].protocol==Cmd_I2cCompatible)
			{
				/*
				 * I2cCompatible Protocol
				 */
				if (IS_MASK_SET(HOSTA_C, (HOSTA_FINTR+HOSTA_BDS)))
				{
					/* Only Byte Done Status or Finish Interrupt bit is set. */
					if (u8I2C3_Wr_Len)
					{
						//Write flow control
						u8I2C3_Wr_Len--;

						if (u8I2C3_Wr_Len != 0x00)
						{
							// process write
							(volatile unsigned long)SMBus3_BlockPtr[0]++;
							*asSMBus[2].SMBusBData = ECMEM_U8(SMBus3_BlockPtr[0]);
							*asSMBus[2].SMBusSTA = 0xFE; // clear bits
							SET_MASK(IER2,Int_SMBUS2);
						}
						else
						{
							if (u8I2C3_Rd_Len) //
							{
								//Change direction
								*asResetSMBusS[2].SMBusCTL2 |= 0x0C;        // Set I2C_SW_EN = 1, Set I2C_SW_WAIT = 1;
								*asResetSMBusS[2].SMBusCTL2 &= 0xFB;        // CLEAR I2C_SW_WAIT

								if (u8I2C3_Rd_Len == 1)
								{
									SET_MASK(*asSMBus[2].SMBusCTL, HOCTL_LABY);
								}

								*asSMBus[2].SMBusSTA = 0xFE; // clear bits
								SET_MASK(IER2,Int_SMBUS2);
							}
							else
							{
								// Stop and set ok
								*asResetSMBusS[2].SMBusCTL2 &= 0xFD;    // Disable I2C_EN
								*asSMBus[2].SMBusSTA = 0xFE;    // clear bits
								SET_MASK(uSmbusX_Status,SMBus3_OK); // SMBus protocol OK
							}
						}
					}
					else if (u8I2C3_Rd_Len)
					{
						// read flow control
						ECMEM_U8(SMBus3_BlockPtr2[0]) = *asSMBus[2].SMBusBData;
						u8I2C3_Rd_Len--;
						(volatile unsigned long)SMBus3_BlockPtr2[0]++;                      // point to next address of variable

						if (u8I2C3_Rd_Len == 1)
						{
							*asSMBus[2].SMBusSTA = 0xFE; // clear bits
							SET_MASK(*asSMBus[2].SMBusCTL, HOCTL_LABY);
							SET_MASK(IER2,Int_SMBUS2);
						}
						else if (u8I2C3_Rd_Len == 0)
						{
							*asSMBus[2].SMBusSTA = 0xFE; // clear bits
							SET_MASK(uSmbusX_Status,SMBus3_OK);  // SMBus protocol OK
						}
						else
						{
							*asSMBus[2].SMBusSTA = 0xFE; // clear bits
							SET_MASK(IER2,Int_SMBUS2);
						}
					}
				}
				else
				{
					/* No any bit is set of host status register. */
					SET_MASK(uSmbusX_Status,SMBus3_Fail);   // SMBus fail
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
					*SMBUS_CH3_TBL[u8SMBus3_Index].smbdata = D0REG_C; // read data byte 1

					if (SMBUS_CH3_TBL[u8SMBus3_Index].protocol==Cmd_ReadWord) // read word protocol
					{
						Tmp_XPntr = SMBUS_CH3_TBL[u8SMBus3_Index].smbdata;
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
		CLEAR_MASK(*SMBUS_CH3_TBL[u8SMBus3_Index].ConditionVar, SMBUS_CH3_TBL[u8SMBus3_Index].Conditionflag);   // clear OEM smbus service flag.

		if (IS_MASK_SET(uSmbusX_Status,SMBus3_Fail)) 	// if protocol fail
		{
			(SMBUS_CH3_TBL[u8SMBus3_Index].errorfunc)();      // OEM error hook function
		}
		else                                        // protocol OK
		{
			(SMBUS_CH3_TBL[u8SMBus3_Index].hookfunc)();       // OEM OK hook function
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
	if (u8SMBus4_InUsing)
	{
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
			if (SMBUS_CH4_TBL[u8SMBus4_Index].protocol==Cmd_ReadBlock)
			{
				/*
				 * ReadBlock Command Protocol
				 */
				if (IS_MASK_SET(HOSTA_D, (HOSTA_FINTR+HOSTA_BDS)))
				{
					/* Only Byte Done Status or Finish Interrupt bit is set. */
					if (u8I2C4_Wr_Len==0x00)
					{
						SMBus4_BlockPtr[0] = (volatile unsigned long)SMBUS_CH4_TBL[u8SMBus4_Index].smbdata;
						u8I2C4_Wr_Len = D0REG_D;

						if (SMBUS_CH4_TBL[u8SMBus4_Index].Bcunt)
						{
							u8I2C4_Wr_Len = SMBUS_CH4_TBL[u8SMBus4_Index].Bcunt;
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
			else if (SMBUS_CH4_TBL[u8SMBus4_Index].protocol==Cmd_WriteBlock)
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
			else if (SMBUS_CH4_TBL[u8SMBus4_Index].protocol==Cmd_I2cCompatible)
			{
				/*
				 * I2cCompatible Protocol
				 */
				if (IS_MASK_SET(HOSTA_D, (HOSTA_FINTR+HOSTA_BDS)))
				{
					/* Only Byte Done Status or Finish Interrupt bit is set. */
					if (u8I2C4_Wr_Len)
					{
						//Write flow control
						u8I2C4_Wr_Len--;

						if (u8I2C4_Wr_Len != 0x00)
						{
							// process write
							(volatile unsigned long)SMBus4_BlockPtr[0]++;
							*asSMBus[3].SMBusBData = ECMEM_U8(SMBus4_BlockPtr[0]);
							*asSMBus[3].SMBusSTA = 0xFE; 	/* clear bits */
							SET_MASK(IER0,Int_SMBUS3);
						}
						else
						{
							if (u8I2C4_Rd_Len)
							{
								/* Change direction */
								*asResetSMBusS[3].SMBusCTL2 |= 0x0C;
								/* Set I2C_SW_EN = 1, Set I2C_SW_WAIT = 1; */
								*asResetSMBusS[3].SMBusCTL2 &= 0xFB;
								/* CLEAR I2C_SW_WAIT */

								if (u8I2C4_Rd_Len == 1)
								{
									SET_MASK(*asSMBus[3].SMBusCTL, HOCTL_LABY);
								}

								*asSMBus[3].SMBusSTA = 0xFE;		/* clear bits */
								SET_MASK(IER0,Int_SMBUS3);
							}
							else
							{
								/* Stop and set ok */
								*asResetSMBusS[3].SMBusCTL2 &= 0xFD;    /* Disable I2C_EN */
								*asSMBus[3].SMBusSTA = 0xFE;    	/* clear bits */
								SET_MASK(uSmbusX_Status,SMBus4_OK);	/* SMBus protocol OK */
							}
						}
					}
					else if (u8I2C4_Rd_Len)
					{
						/* read flow control */
						ECMEM_U8(SMBus4_BlockPtr2[0]) = *asSMBus[3].SMBusBData;
						u8I2C4_Rd_Len--;
						/* point to next address of variable */
						(volatile unsigned long)SMBus4_BlockPtr2[0]++;

						if (u8I2C4_Rd_Len == 1)
						{
							*asSMBus[3].SMBusSTA = 0xFE; 	/* clear bits */
							SET_MASK(*asSMBus[3].SMBusCTL, HOCTL_LABY);
							SET_MASK(IER0,Int_SMBUS3);
						}
						else if (u8I2C4_Rd_Len == 0)
						{
							*asSMBus[3].SMBusSTA = 0xFE; 		/* clear bits */
							SET_MASK(uSmbusX_Status,SMBus4_OK);	/* SMBus protocol OK */
						}
						else
						{
							*asSMBus[3].SMBusSTA = 0xFE; 	/* clear bits */
							SET_MASK(IER0,Int_SMBUS3);
						}
					}
				}
				else
				{
					/* No any bit is set of host status register. */
					SET_MASK(uSmbusX_Status,SMBus4_Fail);  /* SMBus fail */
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
					*SMBUS_CH4_TBL[u8SMBus4_Index].smbdata = D0REG_D; // read data byte 1

					if (SMBUS_CH4_TBL[u8SMBus4_Index].protocol==Cmd_ReadWord)
					{
						/* read word protocol */
						Tmp_XPntr = SMBUS_CH4_TBL[u8SMBus4_Index].smbdata;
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
		CLEAR_MASK(*SMBUS_CH4_TBL[u8SMBus4_Index].ConditionVar, SMBUS_CH4_TBL[u8SMBus4_Index].Conditionflag);
		/* clear OEM smbus service flag. */

		if (IS_MASK_SET(uSmbusX_Status,SMBus4_Fail))
		{
			/* if protocol fail */
			(SMBUS_CH4_TBL[u8SMBus4_Index].errorfunc)();	/* OEM error hook function */
		}
		else
		{
			/* protocol OK */
			(SMBUS_CH4_TBL[u8SMBus4_Index].hookfunc)();    /* OEM OK hook function */
		}

		CLEAR_MASK(uSmbusX_Status,SMBus4_OK);
		CLEAR_MASK(uSmbusX_Status,SMBus4_Fail);  	/* To clear flag */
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
			||(u8Service_SMBus4==SMBus_NeedService))
	{
		return (SMBus_NeedService);
	}

	/* Always return SMBus_ClearService, if SMBusCenter is no use function. */
	return (SMBus_ClearService);
}




#ifdef HP_SMARTAMP
//----------------------------------------------------------------------------
// Check MCLK set AMP setting
//----------------------------------------------------------------------------
void CheckMCLKSetAMP(void)
{
	if (SystemIsS0)
	{
		if (IS_MASK_SET(u8Sys_Ctrl3,amp_verb_table_ready) && IS_MASK_CLEAR(u8Sys_Ctrl3,amp1_done))
		{
			Set_Amp_Command(0,StartOnly_Cmd);
			Set_Amp_Command(1,StartOnly_Cmd);
			Set_Amp_Command(0,CLK_Missing_Cmd); //Enable
			Set_Amp_Command(1,CLK_Missing_Cmd); //Enable
			Set_Amp_Command(0,Unmute_Cmd);
			Set_Amp_Command(1,Unmute_Cmd);
			DelayXms(10);
			Set_Amp_Command(0,ShutDown_Cmd);
			Set_Amp_Command(1,ShutDown_Cmd);
			SET_MASK(u8Sys_Ctrl3,amp1_done);
			SET_MASK(u8AMP_State,AMP1_KAlreadyInit);
			CLEAR_MASK(u8AMP_State,AMP_StartupMono);
		}

		if (Read_EAPD()	&& IS_MASK_SET(u8Sys_Ctrl3,amp_verb_table_ready)
				&& IS_MASK_SET(u8AMP_State,AMP1_KAlreadyInit)
				&& IS_MASK_CLEAR(u8AMP_State,AMP_StartupMono))
		{
			Set_Amp_Command(0,StartUp_Cmd);
			Set_Amp_Command(1,StartUp_Cmd);
			SET_MASK(u8AMP_State,AMP_StartupMono);
		}
		else if (!Read_EAPD() && IS_MASK_SET(u8Sys_Ctrl3,amp_verb_table_ready)
				 && IS_MASK_SET(u8AMP_State,AMP1_KAlreadyInit)
				 && IS_MASK_SET(u8AMP_State,AMP_StartupMono))
		{
			Set_Amp_Command(0,ShutDown_Cmd);
			Set_Amp_Command(1,ShutDown_Cmd);
			CLEAR_MASK(u8AMP_State,AMP_StartupMono);
		}
	}
}
#endif
