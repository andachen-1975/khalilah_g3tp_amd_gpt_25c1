/*
 * TITLE: OEM_686C.C - power channel #2 (PORT68/6C) control function code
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
#define DEBUG_EC686C            FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC686C)
	#define EC686C_RamDebug(x)      RamDebug(x)
#else
	#define EC686C_RamDebug(x)      {}
#endif

/*
 * Do hook function when write EC ram Space
 */
const sECRamSS asPm2ECRamSS[] =
{
	{&u8Sys_Err_Led,          	Cmd81_6A_SetSystemErrorLEDPattern   },
	{&u8PsTime_DataIndex,  		SetPeakShiftData                    },
	{&u8BIOS_Cmd,             	DisablePowerButton                  },
#if (EC_HP_WMI07_SUPPORT && BAT_CHARGER_SUPPORT)
	{&u8BAT1_Info_Cmd,         	Bat1Information                     },
#endif
	{&u8Sys_Ctrl5,          	Hook_Setup_A1_reg                   },
	{&u8Thermal_Mode,       	Hook_Setup_95_reg                   },
	{&u8Sys_Ctrl1,         		Hook_Setup_68_reg                   },
#if (NVIDIA_DB20_SUPPORT)
#if (PLATFORM_ID == AMD_PLATFORM)
	{&u8WMI_NV_SPL,          	Hook_Setup_29_reg                   },
	{&u8WMI_NV_sPPT,       		Hook_Setup_2A_reg                   },
	{&u8WMI_NV_fPPT,         	Hook_Setup_2B_reg                   },
#endif
#endif
#if (HP_OGH_SUPPORT)
#if (PLATFORM_ID == AMD_PLATFORM)
	{&u8WMI_OGH_SPL,           	Hook_Setup_29_reg                  	},
	{&u8WMI_OGH_sPPT,           Hook_Setup_2A_reg                  	},
	{&u8WMI_OGH_fPPT,           Hook_Setup_2B_reg                  	},
#else
	{&u8WMI_OGH_PL1,           	Hook_Setup_29_reg                  	},
	{&u8WMI_OGH_PL2,           	Hook_Setup_2A_reg                  	},
	{&u8WMI_OGH_PL4,           	Hook_Setup_2B_reg                  	},
#endif
#endif

};

/*
 * Command 0x81 - Hook EC Write ECRAM function
 * Execute Hook_function when table address equal ECRAM address
 */
void PM2WriteECRamSpecialFunc(UINT8 *xdptr)
{
	UINT8 u8_index = 0x00;

	while (u8_index < (sizeof(asPm2ECRamSS) / sizeof(sECRamSS)))
	{
		if (xdptr == asPm2ECRamSS[u8_index].addr)
		{
			(asPm2ECRamSS[u8_index].hookfunc)();
			break;
		}

		u8_index++;
	}
}

/*
 * Read external ram Space
 */
void PM2ReadExternalRam()
{
	UINT16 u16_addr = 0;
	u16_addr = ((PM2Data[1] << 8) + PM2Data[0]);
	Tmp_XPntr = (UINT8 *)(EC_RAMBase + u16_addr);
	PM2DO = *Tmp_XPntr;
}

/*
 * Write external ram Space
 */
void PM2Write_External_Ram()
{
	UINT16 u16_addr = 0;
	u16_addr = ((PM2Data[2]<<8) + PM2Data[1]);
	Tmp_XPntr=(UINT8 *)(EC_RAMBase + u16_addr);
	*Tmp_XPntr=PM2Data[0];
}

/*
 * Automation Protocol
 */
void AutomationReport(void)
{
	PM2DO = u8Report_Value;
}

/*
 * SIT test protocol
 * input : 	u8SIT_Value...
 * 			0x0? make                (?: hotkey ID)
 *          0x4? break
 *          0x2? repeat
 *          0x8? report 0xC? to driver
 * Execute : Send_Key(eventID, status)
 */
const UINT8 HotkeyIDTbl[]=
{
	0x00,	/* 0			*/
	0xAD,   /* 01 	F1 		*/
	0xAE,   /* 02 	F2		*/
	0xAF,   /* 03 	F3		*/
	0xB0,   /* 04 	F4		*/
	0xB1,   /* 05 	F5		*/
	0xB2,   /* 06 	F6		*/
	0xB3,   /* 07 	F7		*/
	0xB4,   /* 08 	F8		*/
	0xB5,   /* 09 	F9		*/
	0xB6,   /* 0A 	F10		*/
	0xB7,   /* 0B 	F11		*/
	0xB8,   /* 0C 	F12		*/
	0x00,   /* 0D			*/
	0x00,   /* 0E			*/
	0x00,   /* 0F			*/
	0x9A,   /* 10 	Left	*/
	0x9B,   /* 11 	Right	*/
	0x98,   /* 12 	Up		*/
	0x99,   /* 13 	Down	*/
	0xEC,   /* 14 	ESC		*/
	0xE2,   /* 15 	Ins		*/
	0xE3    /* 16 	Del		*/
};

/*
 *
 */
void AutoMationProtocol(void)
{
	UINT8 u8_value, u8_keyID;
	u8_value = u8SIT_Value & 0xE0;
	u8SIT_Value &= 0x1F;
	u8_keyID = HotkeyIDTbl[u8SIT_Value];

	switch (u8_value)
	{
	case 0x00:      /* Make 	*/
		Send_Key(u8_keyID, MAKE_EVENT);
		u8Report_Value = u8SIT_Value | 0xc0;
		break;

	case 0x20:      /* Repeat	*/
		Send_Key(u8_keyID, REPEAT_EVENT);
		u8Report_Value = u8SIT_Value | 0xc0;
		break;

	case 0x40:      /* Break	*/
		Send_Key(u8_keyID, BREAK_EVENT);
		u8Report_Value = u8SIT_Value | 0xc0;
		break;

	case 0x80:      /* Return value report	*/
		AutomationReport();
		break;

	case 0xc0:
		PM2DO = 0xAA;
		break;

	default:
		break;
	}
}

/*
 * Handle 68/6C command 3x.
 */

/*
 * PM2 Command 0x30 : SIT test protocol
 */
void Hook_686C_Cmd_30(void)
{
	PM2DataCount = 0x01;
}

/*
 * PM2 Command 0x31 : auto mation
 */
void Hook_686C_Cmd_31(void)
{
	PM2DataCount = 0x01;
}

/*
 * PM2 Command 0x32 : Switch AC/DC mode
 */
void Hook_686C_Cmd_32(void)
{
	if (IS_MASK_SET(u8Power_Flag1,adapter_in))
	{
		if (IS_MASK_SET(u8BAT1_Status,bat_in) && IS_MASK_SET(u8BAT1_Ctrl3,bat_valid))
		{
			CLEAR_MASK(u8BAT1_Chg_Status,bat_incharge);
			CLEAR_MASK(u8BAT1_State,bat_charging);
			SET_MASK(u8BAT1_State,bat_discharging);
			SET_MASK(u8BAT1_Ctrl1,bat1_force_dischg);
			Adp150_OUT();
			PM2DO = 0xCD;		/* switch to DC mode */
		}
		else
		{
			PM2DO = 0xCA;		/* switch to AC mode */
		}
	}
	else
	{
		if (IS_MASK_SET(u8Power_Flag1, adapter_pin))
		{
			SET_MASK(u8Power_Flag1,adapter_in);
			CLEAR_MASK(u8BAT1_State,bat_discharging);
			CLEAR_MASK(u8BAT1_Ctrl1,bat1_force_dischg);
			Adp150_IN();
			PM2DO = 0xCA;       /* switch to AC mode */
#ifdef HP_Maruko
			SetReadIout_O2();   /* for O2 charge iC */
#endif
		}
		else
		{
			PM2DO = 0xCD;     	/* repor in DC mode still */
		}
	}
}

/*
 * PM2 Command 0x33 : Check Pad button
 */
void Hook_686C_Cmd_33(void)
{
	PM2DataCount = 0x01;
}


/*
 * Handle 68/6C command 5x.
 */

/*
 * PM2 Command 0x55 :
 */
void Hook_686C_Cmd_55(void)
{
	PM2DO = 0xFA;
}

/*
 * Handle 68/6C command 6x.
 */

#if (HP_BAT_CARE_SUPPORT)
/*
 * PM2 Command 0x60 : battery swelling issue and set full capacity
 */
void Hook_686C_Cmd_60(void)
{
	PM2DataCount = 0x01;
}
#endif

#if (BAT_CSP_SUPPORT)
/*
 * PM2 Command 0x61 : battery CSP (Cell Swelling Protection) command
 */
void Hook_686C_Cmd_61(void)
{
	PM2DataCount = 0x01;
}
#endif

/*
 * Handle 68/6C command 7x.
 */

/*
 * PM2 Command 0x70 : Emulation Lid Open
 */
void Hook_686C_Cmd_70(void)
{
	SET_MASK(u8Uni_Status,lid_mpm_mode);
	/* Set LID_Conrol to input pin */
	LID_CONTROL_Open();

	if ((SystemIsS0) && (Read_LID()))
	{
		/* system in S0 and LID is close */
		CLEAR_MASK(u8Event_Status,evt_lid);
		/* Set the LID status is open. */
		CLEAR_MASK(u8Event_Status,evt_lid_quick);
		ECQEvent(Q_LID_SWITCH_EVENT, SCIMODE_NORMAL);
		TS_ON_ON();
		SET_MASK(u8Platform_Ctrl,touch_screem_en);
		/* Enable TP wake */
		TP_EN_OFF_High();
		/* 0: already send */
		CLEAR_MASK(u8KBTPD_Ctrl1,tpd_send_ok);
	}
}

/*
 * PM2 Command 0x71 : Emulation Lid Close
 */
void Hook_686C_Cmd_71(void)
{
	CLEAR_MASK(u8Uni_Status,lid_mpm_mode);

	if ((SystemIsS0)&&(Read_LID()))
	{
		/* system in S0 and LID is close */
		LID_CONTROL_Close();
		/*Set the LID status is close. */
		SET_MASK(u8Event_Status,evt_lid);
		TS_ON_OFF();
		CLEAR_MASK(u8Platform_Ctrl,touch_screem_en);
		/* disable TP */
		TP_EN_OFF_Low();
		/* 1: already send disable scan code. */
		SET_MASK(u8KBTPD_Ctrl1,tpd_send_ok);
	}
	else
	{
		/* LID is open */
		LID_CONTROL_Open();
		CLEAR_MASK(u8Event_Status,evt_lid);
		/* Set the LID status is open. */
		CLEAR_MASK(u8Event_Status,evt_lid_quick);
		TS_ON_ON();
		SET_MASK(u8Platform_Ctrl,touch_screem_en);
		/* enable TP wake */
		TP_EN_OFF_High();
		/* 0: already send */
		CLEAR_MASK(u8KBTPD_Ctrl1,tpd_send_ok);
	}

	ECQEvent(Q_LID_SWITCH_EVENT, SCIMODE_NORMAL);
}

/*
 * PM2 Command 0x72 : enable factory default (66%) for target percentage
 */
void Hook_686C_Cmd_72(void)
{
	u8Mfg_RSOC = 60;
	u8Mfg_RSOC |= 0x80;
}

/*
 * PM2 Command 0x73 : enable factory setting for target percentage
 */
void Hook_686C_Cmd_73(void)
{
	PM2DataCount = 0x01;
}

/*
 * PM2 Command 0x74 : disable factory setting for target percentage
 */
void Hook_686C_Cmd_74(void)
{
#if (BAT_CHARGER_SUPPORT)
	u8Mfg_RSOC = 60;
	u8Mfg_Charge_Flow = 0;
	CLEAR_MASK(u8BAT1_Ctrl1,bat1_force_dischg);
	SetChargerFlowState(PrepareCharge);
#endif
}

#if (RTL_UPDATE_SUPPORT)
/*
 * PM2 Command 0x75 :
 */
void Hook_686C_Cmd_75(void)
{
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(ICL_B_RETIMER_CMD_REG);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(ICL_B_RETIMER_CMD_REG);
	PD_I2C_Write_Buffer[2] = 0x00;
	PD_I2C_Write_Buffer[3] = 0x01;

	if (I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,4,PD_I2C_Write_Buffer,0,0))
	{
		PM2DO = 0x99;
	}
	else
	{
		PM2DO = 0x66;
	}
}

/*
 * PM2 Command 0x76 :
 */
void Hook_686C_Cmd_76(void)
{
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(ICL_CTRL_REG);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(ICL_CTRL_REG);
	PD_I2C_Write_Buffer[2] = 0x01;

	if (I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,3,PD_I2C_Write_Buffer,0,0))
	{
		PM2DO = 0x99;
	}
	else
	{
		PM2DO = 0x66;
	}
}

/*
 * PM2 Command 0x77 :
 */
void Hook_686C_Cmd_77(void)
{
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(ICL_STS_REG);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(ICL_STS_REG);

	if (I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,2,PD_I2C_Write_Buffer,2,PD_I2C_Read_Buffer))
	{
		if (PD_I2C_Read_Buffer[0]&0x01)
		{
			PM2DO = 0x99;
		}
		else
		{
			PM2DO = 0x66;
		}
	}
	else
	{
		PM2DO = 0x66;
	}
}

/*
 * PM2 Command 0x78 :
 */
void Hook_686C_Cmd_78(void)
{
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(ICL_B_RETIMER_CMD_REG);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(ICL_B_RETIMER_CMD_REG);
	PD_I2C_Write_Buffer[2] = 0x00;
	PD_I2C_Write_Buffer[3] = 0x00;

	if (I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,4,PD_I2C_Write_Buffer,0,0))
	{
		PM2DO = 0x99;
	}
	else
	{
		PM2DO = 0x66;
	}

	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(ICL_CTRL_REG);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(ICL_CTRL_REG);
	PD_I2C_Write_Buffer[2] = 0x00;

	if (I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,3,PD_I2C_Write_Buffer,0,0))
	{
		PM2DO = 0x99;
	}
	else
	{
		PM2DO = 0x66;
	}
}
#endif

/*
 * Handle 68/6C command 8x.
 */

/*
 * PM2 Command 0x80 : Read EC RAM
 */
void Hook_686C_Cmd_80(void)
{
	PM2DataCount = 0x01;
}

/*
 * PM2 Command 0x81 : Write EC RAM
 */
void Hook_686C_Cmd_81(void)
{
	PM2DataCount = 0x02;
}

/*
 * PM2 Command 0x86 : Enter ACPI-OS
 */
void Hook_686C_Cmd_86(void)
{
	ResetSCIEvent();
	SET_MASK(u8Sys_Ctrl1,acpi_os);
#if ((PROJECT_PLATFORM == OPP_ADLN) || (PROJECT_PLATFORM == OPP_JSL))
	/* Add "MUTE_LED_CNTL_EC" control as HW requested (Reserved) */
	MUTE_LED_CNTL_EC_ON();
#endif
}

/*
 * PM2 Command 0x87 : Exit ACPI-OS
 */
void Hook_686C_Cmd_87(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0x87);
	CLEAR_MASK(u8Sys_Ctrl1,acpi_os);
#if ((PROJECT_PLATFORM == OPP_ADLN) || (PROJECT_PLATFORM == OPP_JSL))
	/* Add "MUTE_LED_CNTL_EC" control as HW requested (Reserved) */
	MUTE_LED_CNTL_EC_OFF();
#endif
}

/*
 * PM2 Command 0x89 : Enable EC code mirror
 */
void Hook_686C_Cmd_89(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0x89);
	SET_MASK(u8EVT_Status1,EC_SW_Mirror);
}

/*
 * PM2 Command 0x8A : Cold-boot
 */
void Hook_686C_Cmd_8A(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0x8A);
	Oem_TriggerS0S5(SC_ACPICmd8A, TurnOffRVCC);
	u8EC_Auto_Power_On = 1;
}

/*
 * PM2 Command 0x8B : Shutdown
 */
void Hook_686C_Cmd_8B(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0x8B);
	/*
	 * when System run 8Bh command,
	 * which can't support Lan/Rtc wake up, need turn S5_On.
	 */
	Oem_TriggerS0S5(SC_ACPICmd8B, TurnOffRVCC);
}

/*
 * PM2 Command 0x8C : Cold-boot with RTC reset
 */
void Hook_686C_Cmd_8C(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0x8C);
	BRAM[63]=0x55;
	Oem_TriggerS0S5(SC_ACPICmd8C, TurnOffRVCC);
	u8EC_WDT_Reset = 1;
}

/*
 * PM2 Command 0x8D : Cold-Reboot
 */
void Hook_686C_Cmd_8D(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0x8D);
	Oem_TriggerS0S5(SC_ACPICmd8D, TurnOffRVCC);
	BRAM[63]=0x00;
	u8EC_WDT_Reset = 1;
}

/*
 * PM2 Command 0x8E : Enable Smbus Utility
 */
void Hook_686C_Cmd_8E(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0x8E);
	SET_MASK(UtilityFlag, SMBusDebug);
}

/*
 * PM2 Command 0x8F : Disable Smbus Utility
 */
void Hook_686C_Cmd_8F(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0x8F);
	CLEAR_MASK(UtilityFlag, SMBusDebug);
}

/*
 * Handle 68/6C command 9x.
 */

/*
 * PM2 Command 0x92 : Oem function of reading EC external ram
 */
void Hook_686C_Cmd_92(void)
{
	PM2DataCount = 0x02;
}

/*
 * PM2 Command 0x93 : Oem function of writing EC external ram
 */
void Hook_686C_Cmd_93(void)
{
	PM2DataCount = 0x03;
}

/*
 * PM2 Command 0x94 : Turn on fan and enter EC flash
 */
void Hook_686C_Cmd_94(void)
{
	Fan1FullOn();
	Fan2FullOn();
}

/*
 * PM2 Command 0x95 : Enable TOP_SWAP function command!!
 */
void Hook_686C_Cmd_95(void)
{
#if (EC_ROM_LOG_SUPPORT)
	Oem_ReadECRomLog();
	SPIBuffer[ECLOG_TOPSWAP_FLG] = 1;
	Oem_SaveECRomLog();
#endif
}

/*
 * PM2 Command 0x96 : Disable TOP_SWAP function command!!
 */
void Hook_686C_Cmd_96(void)
{
#if (EC_ROM_LOG_SUPPORT)
	Oem_ReadECRomLog();
	SPIBuffer[ECLOG_TOPSWAP_FLG] = 0;
	Oem_SaveECRomLog();
#endif
}

/*
 * PM2 Command 0x97 : Aux multiplex mode
 */
void Hook_686C_Cmd_97(void)
{
	PM2DataCount = 0x01;
}

/*
 * PM2 Command 0x98 : HLPC protection function
 */
void Hook_686C_Cmd_98(void)
{
#ifdef HP_WRITE_PROTECT
	HLPC_WriteProtect3();
	HLPC_WriteProtect2();
	HLPC_WriteProtect1();
	HLPC_WriteProtect0();
	HLPC_LockProtectRelatedRegisters();
#endif
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0x98);
}

/*
 * PM2 Command 0x99 : hotkey ship mode command
 */
void Hook_686C_Cmd_99(void)
{
#if (HP_BAT_SHIP_MODE_23C1)
	/*
	 * EC put the battery pack into ship mode immediately after confirm the action
	 * (don't need to check AC status & battery capacity)
	 */
#else

	if (IS_MASK_SET(u8Power_Flag1, adapter_pin))
#endif
	{
		/* CTRL + SHIFT + ALT + S in SCU to invoke enter ship mode menu */
		SET_MASK(u8BAT1_Status,bat_hotkey_shipmode);
		u8BSHP_Control_Hotkey = Bat_Ship_mode_Start;
	}
}

/*
 * PM2 Command 0x9A : battery enter ship mode command
 */
void Hook_686C_Cmd_9A(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0x9A);
#ifdef HP_BAT_SHIP_MODE
	ShipMode_On();
	/* SMBus error after exit ship mode */
	SET_MASK(u8BAT1_Status,bat_shipmode_error);
#endif
}

/*
 * PM2 Command 0x9B : battery exit ship mode command
 */
void Hook_686C_Cmd_9B(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0x9B);
#ifdef HP_BAT_SHIP_MODE
	ShipMode_Off();
#endif
}

/*
 * PM2 Command 0x9C : start battery enter ship mode command
 */
void Hook_686C_Cmd_9C(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0x9C);
#ifdef HP_BAT_SHIP_MODE
	u8Bat_Ship_Step = Bat_Ship_mode_Start;
#endif
}

/*
 * PM2 Command 0x9D : start battery enter storage mode command
 */
void Hook_686C_Cmd_9D(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0x9D);
	EC686C_RamDebug(u8BAT1_Rsoc);
#if (EC_ROM_LOG_SUPPORT)
	OEM_BatteryStorgeModeLogUpdate(0, StorgeStartFromCmd);
#endif
#ifdef HP_BAT_STORAGE_MODE
	u8Bat_Storage_Ctrl = Bat_Storage_mode_Start;
#endif  /* HP_BAT_STORAGE_MODE */
}

/*
 * PM2 Command 0x9E : stop battery enter storage mode command
 */
void Hook_686C_Cmd_9E(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0x9E);
#ifdef HP_BAT_STORAGE_MODE
	u8Bat_Storage_Ctrl = Bat_Storage_mode_Stop;
	SET_MASK(u8BSTG_Misc,Po68Cmd9E);
#endif  /* HP_BAT_STORAGE_MODE */
}

/*
 * PM2 Command 0x9F : Store PD update in EC ROM log
 */
void Hook_686C_Cmd_9F(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0x9F);
#if (TYPEC_PD_SUPPORT && I2C_TRANSFER_TUNNEL_SUPPORT && EC_ROM_LOG_SUPPORT)
	Oem_ReadECRomLog();
	SPIBuffer[ECLOG_PD_IC_UPDATE] = 0x01;
	Oem_SaveECRomLog();
	/* BRAM[53] == 1 to control PD reset time , EC power down before */
	BRAM[53] = 0x01;
#endif
}

/*
 * Handle 68/6C command Ax.
 */

/*
 * PM2 Command 0xA0 : Read PD firmware version
 */
void Hook_686C_Cmd_A0(void)
{
	PM2DataCount = 0x02;
}

/*
 * PM2 Command 0xA1 : Get Fan1 speed
 * transfer ITE fan speed value to CMIT fan speed value
 * For WMI 0x28 command
 * - (30h - Set Fan Target Tach Speed/Aah - Reset Test Values)
 */
void Hook_686C_Cmd_A1(void)
{
	PM2DataCount = 0x01;
}

/*
 * PM2 Command 0xA2 : Get Fan2 speed
 * transfer ITE fan speed value to CMIT fan speed value
 * For WMI 0x28 command
 * - (30h - Set Fan Target Tach Speed/Aah - Reset Test Values)
 */
void Hook_686C_Cmd_A2(void)
{
	PM2DataCount = 0x01;
}

/*
 * PM2 Command 0xA3 : Set CPU debug temperature
 * For WMI 0x28 command
 * - (20h - Set CPU Test Values/Aah - Reset Test Values)
 */
void Hook_686C_Cmd_A3(void)
{
	PM2DataCount = 0x01;
}

/*
 * PM2 Command 0xA4 : Get Fan1 Tachometer value
 * Transfer ITE Fan Tachometer value to CMIT value
 * For WMI 0x28 command (07h - Get Fan Tach Speeds)
 */
void Hook_686C_Cmd_A4(void)
{
	UINT32 u32_temp;
	UINT8 u8_tach_count;

	if (u16Fan1_Speed == 0)
	{
		u8_tach_count = 0xFF;
	}
	else if (u16Fan1_Speed < 967)
	{
		/*
		 * Lower than 967 will cause ctemp over 1 byte ( > 0xFF )
		 * So force tach count = 0xFE which is lowest speed.
		 */
		u8_tach_count = 0xFE;
	}
	else
	{
		/*
		 * tach count = 7864320 / 32 / rpm
		 */
		u32_temp = 7864320;
		u8_tach_count = (UINT8)((u32_temp / 32) / u16Fan1_Speed);
	}

	PM2DO = u8_tach_count;
}

/*
 * PM2 Command 0xA5 : Get Fan2 Tachometer value
 * Transfer ITE Fan Tachometer value to CMIT value
 * For WMI 0x28 command (07h - Get Fan Tach Speeds)
 */
void Hook_686C_Cmd_A5(void)
{
	UINT32 u32_temp;
	UINT8 u8_tach_count;

	if (u16Fan2_Speed == 0)
	{
		u8_tach_count = 0xFF;
	}
	else if (u16Fan2_Speed < 967)
	{
		/*
		 * Lower than 967 will cause ctemp over 1 byte ( > 0xFF )
		 * So force tach count = 0xFE which is lowest speed.
		 */
		u8_tach_count = 0xFE;
	}
	else
	{
		/*
		 * tach count = 7864320 / 32 / rpm
		 */
		u32_temp = 7864320;
		u8_tach_count = (UINT8)((u32_temp / 32) / u16Fan2_Speed);
	}

	PM2DO = u8_tach_count;
}

/*
 * PM2 Command 0xAE : LTE module power on
 */
void Hook_686C_Cmd_AE(void)
{
	LTE_POWER_ON();
}

/*
 * PM2 Command 0xAF : LTE module power off
 */
void Hook_686C_Cmd_AF(void)
{
	LTE_POWER_OFF();
}

/*
 * Handle 68/6C command Bx.
 */
/*
 * PM2 Command 0xB0 : Enable MCPP WA
 */
void Hook_686C_Cmd_B0(void)		// [CHECKED]
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0xB0);
	SET_MASK(u8Mcpp_Wa, mcpp_en);
	u8MCPP_WA_Time1 = 0;
	u8MCPP_WA_Time2 = 0;
}

/*
 * PM2 Command 0xB1 : Disable MCPP WA
 */
void Hook_686C_Cmd_B1(void)		// [CHECKED]
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0xB1);
	CLEAR_MASK(u8Mcpp_Wa, mcpp_en);
	u8MCPP_WA_Time1 = 0;
	u8MCPP_WA_Time2 = 0;
}

/*
 * PM2 Command 0xB2 : Enable MCPP WA and set MCPP counter.
 */
void Hook_686C_Cmd_B2(void)		// [CHECKED]
{
	PM2DataCount = 0x01;
}

/*
 * PM2 Command 0xB3 : MCPP reboot enable and set reboot time
 */
void Hook_686C_Cmd_B3(void)		// [CHECKED]
{
	PM2DataCount = 0x01;
}

/*
 * PM2 Command 0xB4 : MCPP reboot disable
 */
void Hook_686C_Cmd_B4(void)		// [CHECKED]
{
	CLEAR_MASK(u8Mcpp_Wa, autopoweron_in_s5);
}

/*
 * PM2 Command 0xB5 : Read WLAN device status
 */
void Hook_686C_Cmd_B5(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0x9F);

	if (IS_MASK_SET(u8Device_Flag,wwan_status))
	{
		PM2DO = 0x01;           /* if wwan power on report 1 */
	}
	else
	{
		PM2DO = 0x00;           /* if wwan power off report 0 */
	}
}

/*
 * PM2 Command 0xB6 :  For Factory to set thermistor shutdown point!
 */
void Hook_686C_Cmd_B6(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0xB6);
	PM2DataCount = 0x02;
}

/*
 * Handle 68/6C command Cx.
 */

/*
 * PM2 Command 0xC0 : MCU update command
 */
void Hook_686C_Cmd_C0(void)
{
}

/*
 * Handle 68/6C command Dx.
 */
/*
 * PM2 Command 0xD8 : BIOS update and turn on Fan for thermal issue
 */
void Hook_686C_Cmd_D8(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0xD8);
	Fan1FullOn();
	Fan2FullOn();
	RamProgram(0X6C, FlashBIOS);
}

/*
 * PM2 Command 0xD8 : ESCD update and turn on Fan for thermal issue
 */
void Hook_686C_Cmd_DD(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0xDD);
	DNBSWON_OFF();
	u16PSW_Timer = T_PSWOFF;
	RamProgram(0X6C, UpdateESCD);
}

/*
 * PM2 Command 0xDE : turn on power of touch screen
 */
void Hook_686C_Cmd_DE(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0xDE);
	TS_ON_OFF();
	CLEAR_MASK(u8Platform_Ctrl,touch_screem_en);
}

/*
 * PM2 Command 0xDF : turn off power of touch screen
 */
void Hook_686C_Cmd_DF(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0xDF);
	TS_ON_ON();
	SET_MASK(u8Platform_Ctrl,touch_screem_en);
}

/*
 * Handle 68/6C command Ex.
 */

/*
 * PM2 Command 0xE0 : Get UCSI Message from OPM (OS/BIOS)
 */
#if (UCSI_SUPPORT && (TYPEC_PD_TYPE & IFX_PD))
void Hook_686C_Cmd_E0(void)
{
	if (System_Pd_type !=IFX_PD)
	{
		return;
	}

	UCSI_TUNNEL_DEBUG(0x6C);
	UCSI_TUNNEL_DEBUG(0xE0);
	pPPM.E0cmd = 1;

	if (IS_MASK_SET(u8UCSI_OPM_Read_Done,OPM_Read_Done_Flag))
	{
		if ((uEC_QEvent.SCI_Event_In_Index == SCI_Event_Out_Index))
		{
			CLEAR_MASK(u8UCSI_OPM_Read_Done,OPM_Read_Done_Flag);
		}
	}
}

/*
 * PM2 Command 0xE1 :
 */
void Hook_686C_Cmd_E1(void)
{
	if (System_Pd_type != IFX_PD)
	{
		return;
	}

	UCSI_TUNNEL_DEBUG(0x6C);
	UCSI_TUNNEL_DEBUG(0xE1);
	CLEAR_MASK(u8UCSI_OPM_Read_Done,OPM_Read_Done_Flag);
}
#endif

/*
 * PM2 Command 0xE8 : shutdown audio
 */
void Hook_686C_Cmd_E8(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0xE8);
	VOLMUTE_OFF();
}

/*
 * PM2 Command 0xE9 : shutdown audio
 */
void Hook_686C_Cmd_E9(void)
{
	PF_VOLMUTE_ON();
}

/*
 * Handle 68/6C command Fx.
 */

/*
 * PM2 Command 0xF0 :
 */
#if (I2C_TRANSFER_TUNNEL_SUPPORT)
void Hook_686C_Cmd_F0(void)
{
	PM2DataCount = 0x01;
}

/*
 * PM2 Data 0xF0 : PD FW update enable / disable command
 */
void Hook_686C_Cmd_F0Data(void)
{
	if (PM2DataCount == 0)
	{
		switch (PM2Data[0])
		{
#if (TYPEC_PD_SUPPORT && I2C_TRANSFER_TUNNEL_SUPPORT)

		case PD_FW_UPDATE_START:
			pd_fw_update_start_stop(TRUE);
			break;

		case PD_FW_UPDATE_STOP:
			pd_fw_update_start_stop(FALSE);
			break;

		case READ_PD_DUAL_FW:
			break;

		case READ_PD_NEED_ENTER_STORAGE_MODE:
			break;
#endif
		}
	}
}
#endif

/*
 * Handle 68/6C Data.
 */

/*
 * PM2 Data of command 0x30 : for SIT test protocol
 */
void Hook_686C_Cmd_30Data(void)
{
	if (PM2DataCount == 0)
	{
		u8SIT_Value = PM2Data[0];
		AutoMationProtocol();
	}
}

/*
 * PM2 Data of command 0x31 : auto mation application
 */
void Hook_686C_Cmd_31Data(void)
{
	if (PM2DataCount == 0)
	{
		u8Auto_Mation_Resume = PM2Data[0];
		SET_MASK(u8EC_PState_Wake,ec_auto_mation);
	}
}

/*
 * PM2 Data of command 0x33 : check pad function
 * non support
 */
void Hook_686C_Cmd_33Data(void)
{
	if (PM2DataCount == 0)
	{
		bTemp1 = PM2Data[0];
		PM2DO = 0x00;
	}
}

/*
 * PM2 Data of command 0x60 : battery care fully capability
 * swelling issue
 */
#if (HP_BAT_CARE_SUPPORT)
void Hook_686C_Cmd_60Data(void)
{
	if (PM2DataCount == 0)
	{
		switch (PM2Data[0])
		{
		case 0:
			u8RSOC_Chg_High_Limit = 100;
			u8RSOC_Chg_Low_Limit = 91;
			break;

		case 1:
			u8RSOC_Chg_High_Limit = 80;
			u8RSOC_Chg_Low_Limit = 76;
			break;

		case 2:
			u8RSOC_Chg_High_Limit = 50;
			u8RSOC_Chg_Low_Limit = 46;
			break;

		default:
			u8RSOC_Chg_High_Limit = 80;
			u8RSOC_Chg_Low_Limit = 76;
			break;
		}

		if (IS_MASK_CLEAR(u8Power_Flag1, adapter_pin))
		{
#if (BAT_CHARGER_SUPPORT)
			CheckBatteryRSOC();
#endif
		}
		else
		{
			//	CLEAR_MASK(u8HP_Sys_Flag,HP_FullyCharged);
		}
	}
}
#endif

/*
 * PM2 Data of command 0x61 : battery CSP mode
 */
#if (BAT_CSP_SUPPORT)
void Hook_686C_Cmd_61Data(void)		// [CHECKED]
{
	if (PM2DataCount == 0)
	{
		switch (PM2Data[0])
		{
		case 0x02:	/* Enable CSP by F10 SCU */
			SET_MASK(u8BAT1_Ctrl3, bat_csp_en);
			break;

		case 0x03:	/* Disable CSP by F10 SCU */
			CLEAR_MASK(u8BAT1_Ctrl3, bat_csp_en);
			break;

		case 0x04:
			SET_MASK(u8BAT1_CSP_Flag, GET_CSP_EXT_INFO_EN);
			CLEAR_MASK(u8BAT1_CSP_Flag, GET_CSP_EXT_INFO_DONE);
			u8BAT1_CSP_DataStatus = READ_CSP_DATA_RUNNING;
			break;

		default:
			break;
		}
	}
}
#endif

/*
 * PM2 Data of command 0x73 : enable factory setting for target percentage
 */
void Hook_686C_Cmd_73Data(void)
{
	if (PM2DataCount == 0)
	{
		u8Mfg_RSOC = (PM2Data[0] & 0x7F);
		u8Mfg_RSOC |= 0x80;
	}
}

/*
 * PM2 Data of command 0x7F :
 */
void Hook_686C_Cmd_7FData(void)
{
	if (PM2DataCount == 0)
	{
		if (PM2Data[0] == 0x5A)
		{
			WA_Monitor_SLP_S4();
		}
	}
}

/*
 * PM2 Data of command 0x80 : Read EC RAM
 */
void Hook_686C_Cmd_80Data(void)
{
	if (PM2DataCount == 0)
	{
		Tmp_XPntr = (UINT8 *)((ECRAM)|(PM2Data[0]));
		PM2DO = (*Tmp_XPntr);
	}
}

/*
 * PM2 Data of command 0x81 : Write EC RAM
 */
void Hook_686C_Cmd_81Data(void)
{
	if (PM2DataCount == 0)
	{
		Tmp_XPntr = (UINT8 *)((ECRAM)|(PM2Data[1]));
		*Tmp_XPntr = PM2Data[0];
#if (EC_ACPI_WR_HOOK_SUPPORT)
		PM2WriteECRamSpecialFunc(Tmp_XPntr);
#endif
		Hook_Factory_LED_control(PM2Data[1]);
	}
}

/*
 * PM2 Data of command 0x92 : Oem function of reading EC external ram
 */
void Hook_686C_Cmd_92Data(void)
{
	if (PM2DataCount == 0)
	{
		PM2ReadExternalRam();
	}
}

/*
 * PM2 Data of command 0x93 : Oem function of writing EC external ram
 */
void Hook_686C_Cmd_93Data(void)
{
	if (PM2DataCount == 0)
	{
#ifndef EC_FORMAL_RELEASE
		PM2Write_External_Ram();
#endif
	}
}

/*
 * PM2 Data of command 0x97 : Aux multiplex mode
 */
void Hook_686C_Cmd_97Data(void)
{
	if (PM2DataCount == 0)
	{
		switch (PM2Data[0])
		{
		case 0x01:
			break;

		case 0x02:
			break;

		case 0x03:
			break;

		case 0x04:
			SET_MASK(u8KBLed_Event,TP_work_onoff);
			CLEAR_MASK(u8KBLed_Event,KB_BL_OFF_BY_Timeout);
			u8KBLed_Timer = 0;
			break;

		case 0x05:
			CLEAR_MASK(u8KBLed_Event,TP_work_onoff);
			break;

		default:
			break;
		}
	}
}

/*
 * PM2 Data of command 0xA0 : Read PD firmware version
 */
void Hook_686C_Cmd_A0Data(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0xA0);
	EC686C_RamDebug(PM2Data[PM2DataCount]);

	if (PM2DataCount == 0)
	{
		if (PM2Data[0] == 0)
		{
			switch (System_Pd_type)
			{
#if (TYPEC_PD_TYPE & IFX_PD)

			case IFX_PD :
				PM2DO = u8IfxPD_FW1_Ver0;
				break;
#endif
#if (TYPEC_PD_TYPE & RTK_PD)

			case RTK_PD :
				PM2DO = u8RtkPD_FW_MainVersion;
				break;
#endif
#if (TYPEC_PD_TYPE & TI_PD)

			case TI_PD :
				PM2DO = PDVerRam[6];
				break;
#endif
			}
		}
		else
		{
			switch (System_Pd_type)
			{
#if (TYPEC_PD_TYPE & IFX_PD)

			case IFX_PD:
				PM2DO = u8IfxPD_FW1_Ver1;
				break;
#endif
#if (TYPEC_PD_TYPE & RTK_PD)

			case RTK_PD:
				PM2DO = u8RtkPD_FW_SubVersion0;
				break;
#endif
#if (TYPEC_PD_TYPE & TI_PD)

			case TI_PD:
				PM2DO = PDVerRam[5];
				break;
#endif
			}
		}
	}
}

/*
 * PM2 Data of command 0xA1 : Read PD firmware version
 * For WMI 0x28 command
 * - (30h - Set Fan Target Tach Speed/Aah - Reset Test Values)
 */
void Hook_686C_Cmd_A1Data(void)
{
	UINT32 u32_temp;
	UINT16 u16_fan_override_rpm;
	UINT8 u8_tach_count;

	if (PM2DataCount == 0)
	{
		u8_tach_count = PM2Data[0];

		if (u8_tach_count == 0xFF)
		{
			u8Fan1_Dbg_RPM = 0;
		}
		else
		{
			u32_temp = 7864320;
			u16_fan_override_rpm = (UINT16)((u32_temp / 32) / u8_tach_count);

			if (u16_fan_override_rpm > RPM1Max)
			{
				u16_fan_override_rpm = RPM1Max; // Max fan speed
			}

			u8Fan1_Dbg_RPM = (UINT8)(u16_fan_override_rpm / 100);
		}
	}
}

/*
 * PM2 Data of command 0xA2 : Get Fan2 speed
 * For WMI 0x28 command
 * - (30h - Set Fan Target Tach Speed/Aah - Reset Test Values)
 */
void Hook_686C_Cmd_A2Data(void)
{
	UINT32 u32_temp;
	UINT16 u16_fan_override_rpm;
	UINT8 u8_tach_count;

	if (PM2DataCount == 0)
	{
		u8_tach_count = PM2Data[0];

		if (u8_tach_count == 0xFF)
		{
			u8Fan2_Dbg_RPM = 0;
		}
		else
		{
			u32_temp = 7864320;
			u16_fan_override_rpm = (UINT16)((u32_temp / 32) / u8_tach_count);

			if (u16_fan_override_rpm > RPM1Max)
			{
				u16_fan_override_rpm = RPM1Max; // Max fan speed
			}

			u8Fan2_Dbg_RPM = (UINT8)(u16_fan_override_rpm / 100);
		}
	}
}

/*
 * PM2 Data of command 0xA3 : Set CPU debug temperature
 * For WMI 0x28 command
 * - (20h - Set CPU Test Values/Aah - Reset Test Values)
 */
void Hook_686C_Cmd_A3Data(void)
{
	if (PM2DataCount == 0)
	{
		if (PM2Data[0] == 0xFF)
		{
			u8CPU_Dbg_Temp = 0;
		}
		else
		{
			u8CPU_Dbg_Temp = PM2Data[0];
		}
	}
}

/*
 * PM2 Data of command 0xB2 : Enable MCPP work around and set MCPP counter.
 */
void Hook_686C_Cmd_B2Data(void)		// [CHECKED]
{
	if (PM2DataCount == 0)
	{
		if (PM2Data[0] >= 1)
		{
			u8MCPP_TimeOut_Time = PM2Data[0];
		}
		else
		{
			u8MCPP_TimeOut_Time = 1;
		}

		EC686C_RamDebug(0x6C);
		EC686C_RamDebug(0xB2);
		SET_MASK(u8Mcpp_Wa, mcpp_en);       // EC RAM 0xA8 bit0 set = 1;
		u8MCPP_WA_Time1 = 0;
		u8MCPP_WA_Time2 = 0;
	}
}

/*
 * PM2 Data of command 0xB3 : MCPP reboot enable and set reboot time
 */
void Hook_686C_Cmd_B3Data(void)		// [CHECKED]
{
	if (PM2DataCount == 0)
	{
		if (PM2Data[0] >= 30)
		{
			u8Reboot_WDT_Timeout_Time = PM2Data[0];
		}
		else
		{
			u8Reboot_WDT_Timeout_Time = 30;
		}

		SET_MASK(u8Mcpp_Wa, autopoweron_in_s5);
		EC686C_RamDebug(0x6C);
		EC686C_RamDebug(0xB3);
	}
}

/*
 * PM2 Data of command 0xB6 : For Factory to set thermistor shutdown point!
 */
void Hook_686C_Cmd_B6Data(void)
{
	if (PM2DataCount == 0)
	{
		if (IS_MASK_SET(u8Bios_Option_Mode,bios_thm_mpm_mode))
		{
			/*
			 * make sure is MPM unlock mode then can write it
			 */
			u8Fake_VCMP1DAT = (UINT16)(PM2Data[1] << 8) + PM2Data[0];
			/*
			 * re-load foctory setting shutdown point immediately!!
			 */
			init_HW_VC();
		}
	}
}

/*
 * PM2 command 0x3F :
 */
void Hook_686C_Cmd_3F(void)
{
	PM2DataCount = 0x01;
}

/*
 * PM2 Data of command 0x3F :
 */
void Hook_686C_Cmd_3FData(void)
{
	UINT8 u8_MFG_status_temp;

	if (PM2DataCount == 0)
	{
		switch (PM2Data[0])
		{
		case 1:	/* Enable Fn scan code */
			SET_MASK(u8MPM_Mode,FnKeyScanCode);
			CLEAR_MASK(u8Sys_Ctrl1,action_key_en);
			PM2DO = 0xFA;
			break;

		case 0:	/* Disable Fn scan code */
			CLEAR_MASK(u8MPM_Mode,FnKeyScanCode);
			SET_MASK(u8Sys_Ctrl1,action_key_en);
			PM2DO = 0xFA;
			break;

		case 0x0F:
			u8_MFG_status_temp = 0;

			if (IS_MASK_SET(u8MPM_Mode,FnKeyScanCode))
			{
				u8_MFG_status_temp |= BIT0;
			}
			else
			{
				u8_MFG_status_temp &= ~(BIT0);
			}

			if (IS_MASK_SET(u8Sys_Ctrl1,action_key_en))
			{
				u8_MFG_status_temp |= BIT1;
			}
			else
			{
				u8_MFG_status_temp &= ~(BIT1);
			}

			PM2DO = u8_MFG_status_temp;

		default:
			break;
		}
	}
}

/*
 * The function of debuging 68 port
 */
void Hook_68PortDebug(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(PM2Data[PM2DataCount]);
#ifdef UART_DEBUG
	UartMsg_IO(0x68,PM2Data[PM2DataCount]);
#endif
}

/*
 * The function of debuging 6C port
 */
void Hook_6CPortDebug(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(PM2Cmd);
#ifdef UART_DEBUG
	UartMsg_IO(0x6C,PM2Cmd);
#endif
}

/*
 * The function of debuging 68 port
 * PM2DataCount !=0x00 is necessary
 */
void Hook_68Port(UINT8 pPM2Cmd)
{
	switch (pPM2Cmd)
	{
	case 0x30:
		Hook_686C_Cmd_30Data();
		break;

	case 0x31:
		Hook_686C_Cmd_31Data();
		break;

	case 0x33:
		Hook_686C_Cmd_33Data();
		break;

	case 0x3F:
		Hook_686C_Cmd_3FData();
		break;
#if (HP_BAT_CARE_SUPPORT)

	case 0x60:
		Hook_686C_Cmd_60Data();
		break;
#endif
#if (BAT_CSP_SUPPORT)

	case 0x61:
		Hook_686C_Cmd_61Data();
		break;
#endif

	case 0x73:
		Hook_686C_Cmd_73Data();

	case 0x7F:
		Hook_686C_Cmd_7FData();
		break;

	case 0x80:
		Hook_686C_Cmd_80Data();
		break;

	case 0x81:
		Hook_686C_Cmd_81Data();
		break;

	case 0x92:
		Hook_686C_Cmd_92Data();
		break;

	case 0x93:
		Hook_686C_Cmd_93Data();
		break;

	case 0x97:
		Hook_686C_Cmd_97Data();
		break;

	case 0xA0:
		Hook_686C_Cmd_A0Data();
		break;

	case 0xA1:
		Hook_686C_Cmd_A1Data();
		break;

	case 0xA2:
		Hook_686C_Cmd_A2Data();
		break;

	case 0xA3:
		Hook_686C_Cmd_A3Data();
		break;

	case 0xB2:
		Hook_686C_Cmd_B2Data();
		break;

	case 0xB3:
		Hook_686C_Cmd_B3Data();
		break;

	case 0xB6:
		Hook_686C_Cmd_B6Data();
		break;
#if (I2C_TRANSFER_TUNNEL_SUPPORT)

	case 0xF0:
		Hook_686C_Cmd_F0Data();
		break;
#endif

	default:
		break;
	}
}

/*
 * The function of debuging 6C port
 */
void Hook_6CPort(UINT8 pPM2Cmd)
{
	switch (PM2Cmd)
	{
	case 0x30:
		Hook_686C_Cmd_30();
		break;

	case 0x31:
		Hook_686C_Cmd_31();
		break;

	case 0x32:
		Hook_686C_Cmd_32();
		break;

	case 0x33:
		Hook_686C_Cmd_33();
		break;

	case 0x3F:
		Hook_686C_Cmd_3F();
		break;

	case 0x55:
		Hook_686C_Cmd_55();
		break;
#if (HP_BAT_CARE_SUPPORT)

	case 0x60:
		Hook_686C_Cmd_60();
		break;
#endif
#if (BAT_CSP_SUPPORT)

	case 0x61:
		Hook_686C_Cmd_61();
		break;
#endif

	case 0x70:
		Hook_686C_Cmd_70();
		break;

	case 0x71:
		Hook_686C_Cmd_71();
		break;

	case 0x72:
		Hook_686C_Cmd_72();
		break;

	case 0x73:
		Hook_686C_Cmd_73();
		break;

	case 0x74:
		Hook_686C_Cmd_74();
		break;
#if (RTL_UPDATE_SUPPORT)

	case 0x75:
		Hook_686C_Cmd_75();
		break;

	case 0x76:
		Hook_686C_Cmd_76();
		break;

	case 0x77:
		Hook_686C_Cmd_77();
		break;

	case 0x78:
		Hook_686C_Cmd_78();
		break;
#endif

	/*
	case 0x75:
	Hook_686C_Cmd_75();
	break;
	case 0x76:
	Hook_686C_Cmd_76();
	break;
	*/
	case 0x7F:
		//Hook_686C_Cmd_7F();
		break;

	case 0x80:
		Hook_686C_Cmd_80();
		break;

	case 0x81:
		Hook_686C_Cmd_81();
		break;

	case 0x86:
		Hook_686C_Cmd_86();
		break;

	case 0x87:
		Hook_686C_Cmd_87();
		break;

	case 0x89:
		Hook_686C_Cmd_89();
		break;

	case 0x8A:
		Hook_686C_Cmd_8A();
		break;

	case 0x8B:
		Hook_686C_Cmd_8B();
		break;

	case 0x8C:
		Hook_686C_Cmd_8C();
		break;

	case 0x8D:
		Hook_686C_Cmd_8D();
		break;

	case 0x8E:
		Hook_686C_Cmd_8E();
		break;

	case 0x8F:
		Hook_686C_Cmd_8F();
		break;

	case 0x92:
		Hook_686C_Cmd_92();
		break;

	case 0x93:
		Hook_686C_Cmd_93();
		break;

	case 0x94:
		Hook_686C_Cmd_94();
		break;

	case 0x95:
		Hook_686C_Cmd_95();
		break;

	case 0x96:
		Hook_686C_Cmd_96();
		break;

	case 0x97:
		Hook_686C_Cmd_97();
		break;

	case 0x98:
		Hook_686C_Cmd_98();
		break;

	case 0x99:
		Hook_686C_Cmd_99();
		break;

	case 0x9A:
		Hook_686C_Cmd_9A();
		break;

	case 0x9B:
		Hook_686C_Cmd_9B();
		break;

	case 0x9C:
		Hook_686C_Cmd_9C();
		break;

	case 0x9D:
		Hook_686C_Cmd_9D();
		break;

	case 0x9E:
		Hook_686C_Cmd_9E();
		break;

	case 0x9F:
		Hook_686C_Cmd_9F();
		break;

	case 0xA0:
		Hook_686C_Cmd_A0();
		break;

	case 0xA1:
		Hook_686C_Cmd_A1();
		break;

	case 0xA2:
		Hook_686C_Cmd_A2();
		break;

	case 0xA3:
		Hook_686C_Cmd_A3();
		break;

	case 0xA4:
		Hook_686C_Cmd_A4();
		break;

	case 0xA5:
		Hook_686C_Cmd_A5();
		break;

	case 0xAE:
		Hook_686C_Cmd_AE();
		break;

	case 0xAF:
		Hook_686C_Cmd_AF();
		break;

	case 0xB0:
		Hook_686C_Cmd_B0();
		break;

	case 0xB1:
		Hook_686C_Cmd_B1();
		break;

	case 0xB2:
		Hook_686C_Cmd_B2();
		break;

	case 0xB3:
		Hook_686C_Cmd_B3();
		break;

	case 0xB4:
		Hook_686C_Cmd_B4();
		break;

	case 0xB5:
		Hook_686C_Cmd_B5();
		break;

	case 0xB6:
		Hook_686C_Cmd_B6();
		break;

	case 0xC0:
		Hook_686C_Cmd_C0();
		break;

	case 0xD8:
		Hook_686C_Cmd_D8();
		break;

	case 0xDD:
		Hook_686C_Cmd_DD();
		break;

	case 0xDE:
		Hook_686C_Cmd_DE();
		break;

	case 0xDF:
		Hook_686C_Cmd_DF();
		break;
#if (UCSI_SUPPORT && (TYPEC_PD_TYPE & IFX_PD))

	case 0xE0:
		Hook_686C_Cmd_E0();
		break;

	case 0xE1:
		Hook_686C_Cmd_E1();
		break;
#endif

	case 0xE8:
		Hook_686C_Cmd_E8();
		break;

	case 0xE9:
		Hook_686C_Cmd_E9();
		break;
#if (I2C_TRANSFER_TUNNEL_SUPPORT)

	case 0xF0:
		Hook_686C_Cmd_F0();
		break;
#endif

	default:
		break;
	}
}


/*
 * Process Command/Data received from System via 68/6C interface
 */
void service_pm2(void)
{
	if (IS_MASK_CLEAR(PM2STS,P_IBF))
	{
		return;
	}

	/* check bit3 of PM2 status regiser to decide to deal with command or data */
	if (PM2STS & P_C_D)
	{
		/*
		 * Command port
		 */
		PM2DataCount = 0;
		/*
		 * Load command
		 */
		PM2Cmd  = PM2DI;
		EnablePMCIBFInt();
		Hook_6CPortDebug();
		Hook_6CPort(PM2Cmd);
	}
	else
	{
		/*
		 *  Data port
		 */
		PM2Data[PM2DataCount-1] = PM2DI;
		EnablePMCIBFInt();

		if (PM2DataCount!=0x00)
		{
			PM2DataCount--;
			Hook_68PortDebug();
			Hook_68Port(PM2Cmd);
		}
	}

	Hook_ACPICommand();
}


