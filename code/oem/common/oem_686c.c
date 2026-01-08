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
 * Do Hook function when write EC ram Space by ACPI
 * command  81H
 */
const sECRamSS asPm2ECRamSS[] =
{
	{&u8SYS_ERR_LED,          	Hook_6A_SystemErrorLEDPattern   },
	{&u8PEAKSHIFT_DATA_INDEX,  	Hook_DA_PeakShiftData           },
	{&u8BIOS_CMD,             	Hook_E5_DisablePowerButton      },
	{&u8BIOS_OPTION_MODE,      	Hook_F9_BIOSMode               	},
#if (EC_HP_WMI07_SUPPORT && BAT_CHARGER_SUPPORT)
	{&u8BAT1_INFO_CMD,         	Hook_AB_Bat1Information         },
#endif
	{&u8SYS_MISC5,          	Hook_A1_CpuType                 },
	{&u8THERMAL_MODE,       	Hook_95_ThermalMode             },
	{&u8SYS_MISC2,         		Hook_68_PDHiResMode             },
#if (NVIDIA_DB20_SUPPORT)
#if (PLATFORM_ID == AMD_PLATFORM)
	{&u8WMI_NV_SPL,          	Hook_29_PL1_SPL                 },
	{&u8WMI_NV_sPPT,       		Hook_2A_PL2_sPPT                },
	{&u8WMI_NV_fPPT,         	Hook_2B_PL4_fPPT                },
#else
	{&u8WMI_NV_PL1, 			Hook_29_PL1_SPL 				},
	{&u8WMI_NV_PL2,				Hook_2A_PL2_sPPT				},
	{&u8WMI_NV_PL4,				Hook_2B_PL4_fPPT				},
	{&u8NV_Status,				Hook_56_NV_Status				},
#endif
#endif
#if (HP_GAMING_MODEL)
#if (PLATFORM_ID == AMD_PLATFORM)
	{&u8WMI_OGH_SPL,           	Hook_37_PL1_SPL                 },
	{&u8WMI_OGH_sPPT,           Hook_38_PL2_sPPT                },
	{&u8WMI_OGH_fPPT,           Hook_39_PL4_fPPT                },
#else
	{&u8WMI_OGH_PL1,           	Hook_37_PL1_SPL                 },
	{&u8WMI_OGH_PL2,           	Hook_38_PL2_sPPT                },
	{&u8WMI_OGH_PL4,           	Hook_39_PL4_fPPT                },
#endif
#endif
	{&u8HOST_CS_FLAG,        	Hook_CA_MsUuidF56               },
	//	{&u8BIOS_DDS_PWM, 			Hook_B8_DDS_PWM			},
#ifdef HP_LID_AUTO_WAKE_24C2
	{&u8SYSTEM_STATUS,          Hook_5D_LidAutoResume           },
#endif
#ifdef SUP_FA_LED_TEST_WA
	{&u8FACTORY_LED_TEST1,		Hook_C7_LED_TEST				},
#endif
};

/*
 * Command  81H : Hook EC Write ECRAM function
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
 * Command 92H : Read EC memory (SRAM)
 * B[1:0] = EC memory address
 */
void PM2ReadEcMemory()
{
	UINT16 u16_addr = 0;
	u16_addr = ((PM2Data[1] << 8) + PM2Data[0]);
	PM2DO = *((UINT8 *)(EC_RAMBase + u16_addr));
}

/*
 * Command 93H : Write EC memory (SRAM)
 * B[2:1] = EC memory address
 * B[0] = EC memory data
 */
void PM2WriteEcMemory()
{
	UINT16 u16_addr = 0;
	u16_addr = ((PM2Data[2]<<8) + PM2Data[1]);
	*((UINT8 *)(EC_RAMBase + u16_addr))=PM2Data[0];
}

/*
 * SIT automation test application report value
 */
void AutomationReport(void)
{
	PM2DO = u8REPORT_VALUE;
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
 * SIT automation test application protocol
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
		u8REPORT_VALUE = u8SIT_Value | 0xc0;
		break;

	case 0x20:      /* Repeat	*/
		Send_Key(u8_keyID, REPEAT_EVENT);
		u8REPORT_VALUE = u8SIT_Value | 0xc0;
		break;

	case 0x40:      /* Break	*/
		Send_Key(u8_keyID, BREAK_EVENT);
		u8REPORT_VALUE = u8SIT_Value | 0xc0;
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
 * Handle 68/6C command 3x for SIT automation test tools
 */

/*
 * Command 30H : SIT test protocol
 * B[0] - SIT Value (cmd) of SIT test protocol
 */
void PM2_Cmd_30(void)
{
	PM2DataCount = 0x01;
}

void PM2_Cmd_30Data(void)
{
	if (PM2DataCount == 0)
	{
		u8SIT_Value = PM2Data[0];
		AutoMationProtocol();
	}
}

/*
 * Command 31H : auto mation application
 * B[0] -
 */
void PM2_Cmd_31(void)
{
	PM2DataCount = 0x01;
}

void PM2_Cmd_31Data(void)
{
	if (PM2DataCount == 0)
	{
		u8AUTOMATION_RESUME = PM2Data[0];
		SET_MASK(u8EC_PSW,ec_automation);
	}
}

/*
 * Command 32H : Switch AC/DC mode
 */
void PM2_Cmd_32(void)
{
	if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
	{
		if (IS_MASK_SET(u8BAT1_STATUS,bat_in) && IS_MASK_SET(u8BAT1_MISC3,bat1_valid))
		{
			CLEAR_MASK(u8BAT1_CHARGE_STATUS,bat_incharge);
			CLEAR_MASK(u8BAT1_STATE,bat_charging);
			SET_MASK(u8BAT1_STATE,bat_discharging);
			SET_MASK(u8BAT1_MISC,bat1_force_dischg);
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
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
		{
			SET_MASK(u8POWER_FLAG1,adapter_in);
			CLEAR_MASK(u8BAT1_STATE,bat_discharging);
			CLEAR_MASK(u8BAT1_MISC,bat1_force_dischg);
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
 * Command 33H : Check Pad button
 * (no support)
 */
void PM2_Cmd_33(void)
{
	PM2DataCount = 0x01;
}

void PM2_Cmd_33Data(void)
{
	if (PM2DataCount == 0)
	{
		bTemp1 = PM2Data[0];
		PM2DO = 0x00;
	}
}

/*
 * Command 0x3F : Setup factory test mode
 */
void PM2_Cmd_3F(void)
{
	PM2DataCount = 0x01;
}

void PM2_Cmd_3FData(void)
{
	UINT8 u8_MFG_status_temp;

	if (PM2DataCount == 0)
	{
		switch (PM2Data[0])
		{
		case 1:	/* Enable Fn scan code */
			SET_MASK(u8FACTORY_MODE, FnKeyScanCode);
			CLEAR_MASK(u8SYS_MISC1, action_key_en);
			CLEAR_MASK(u8POWER_FLAG3, win_key_lock);   /* Clear WINLock flag to avoid unable to send Winkey scancode */
#ifdef HP_GAMING_EXT_MCU_KEYBOARD
			SET_MASK(u8MCUKB_MISC1, MCUKB_UpdateControl);
#endif
			PM2DO = 0xFA;
			break;

		case 0:	/* Disable Fn scan code */
			CLEAR_MASK(u8FACTORY_MODE, FnKeyScanCode);
#if HP_GAMING_MODEL
			CLEAR_MASK(u8SYS_MISC1, action_key_en);
#else
			SET_MASK(u8SYS_MISC1, action_key_en);
#endif
			CLEAR_MASK(u8POWER_FLAG3, win_key_lock);   /* Clear WINLock flag to avoid unable to send Winkey scancode */
#ifdef HP_GAMING_EXT_MCU_KEYBOARD
			SET_MASK(u8MCUKB_MISC1, MCUKB_UpdateControl);
#endif
			PM2DO = 0xFA;
			break;

		case 0x0F:
			u8_MFG_status_temp = 0;

			if (IS_MASK_SET(u8FACTORY_MODE, FnKeyScanCode))
			{
				u8_MFG_status_temp |= BIT0;
			}
			else
			{
				u8_MFG_status_temp &= ~(BIT0);
			}

			if (IS_MASK_SET(u8SYS_MISC1, action_key_en))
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
 * Handle 68/6C command 5x for
 */

/*
 * Command 55H : EC xxoo
 */
void PM2_Cmd_55(void)
{
	PM2DO = 0xFA;
}

void PM2_Cmd_5A(void)
{
	PM2DataCount = 0x01;
}


void PM2_Cmd_5A_Data(void)
{
#ifdef HP_25C1_BATTERY_CHANGED
	UINT8 erase_cmd = SPICmd_Erase1KByte;
#endif

	if (PM2DataCount == 0)
	{
		switch (PM2Data[0])
		{
		case 0xA5:
#ifdef HP_25C1_BATTERY_CHANGED
			if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)>CnstFLHCTRL5R_EFlash_Size_256K)
			{
				erase_cmd = SPICmd_Erase4KByte;
			}

			ec_select_internal_spi();
			Do_SPI_Read_ID();
			Do_SPI_Write_Status(SPIStatus_UnlockAll);
			Do_SPI_Write_Enable();
			Do_SPI_Erase(erase_cmd,ECBAT1DATA_LOG_ADDR);
			Do_SPI_Write_Disable();
#endif
			break;

		default:
			break;
		}
	}
}

/*
 * Handle 68/6C command 6x for HP battery care
 */

#if (HP_BAT_CARE_SUPPORT)
/*
 * Command 60H : battery swelling issue and set full capacity
 * B[0] - set full capacity level for HP battery care feature
 */
void PM2_Cmd_60(void)
{
	PM2DataCount = 0x01;
}

void PM2_Cmd_60Data(void)
{
	if (PM2DataCount == 0)
	{
		switch (PM2Data[0])
		{
		case 0:
			u8BAT1_RSOC_Chg_HiLimit = 100;
			u8BAT1_RSOC_Chg_LoLimit = 91;
			break;

		case 1:
			u8BAT1_RSOC_Chg_HiLimit = 80;
			u8BAT1_RSOC_Chg_LoLimit = 76;
			break;

		case 2:
			u8BAT1_RSOC_Chg_HiLimit = 50;
			u8BAT1_RSOC_Chg_LoLimit = 46;
			break;

		default:
			u8BAT1_RSOC_Chg_HiLimit = 80;
			u8BAT1_RSOC_Chg_LoLimit = 76;
			break;
		}

		if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin))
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


#if (BAT_CSP_SUPPORT)
/*
 * Command 61H : battery CSP (Cell Swelling Protection) command
 * B[0] - CSP feature enable/disable
 */
void PM2_Cmd_61(void)
{
	PM2DataCount = 0x01;
}

void PM2_Cmd_61Data(void)		// [CHECKED]
{
	if (PM2DataCount == 0)
	{
		switch (PM2Data[0])
		{
		case 0x02:	/* Enable CSP by F10 SCU */
			SET_MASK(u8BAT1_MISC3, bat1_csp_en);
			break;

		case 0x03:	/* Disable CSP by F10 SCU */
			CLEAR_MASK(u8BAT1_MISC3, bat1_csp_en);
			break;

		case 0x04:
			SET_MASK(u8BAT1_CSP_Flag, GET_CSP_EXT_INFO_EN);
			CLEAR_MASK(u8BAT1_CSP_Flag, GET_CSP_EXT_INFO_DONE);
			u8BAT1_CSP_Data_Status = READ_CSP_DATA_RUNNING;
			break;

		default:
			break;
		}
	}
}
#endif

#if (TYPEC_PD_TYPE & RTK_PD) && (SUPPORT_REIMER_UPDATE)
void PM2_Cmd_62(void)     // Enable TBT FW update
{
#if (RTK_PD_Port1_TBT==TRUE)
	SET_MASK(asPDDataS[PD_Port1].FlowVar[2],rtSet_Retimer_FW_mode);
#endif
#if (PD_PortAll >= 2)
#if (RTK_PD_Port2_TBT==TRUE)
	SET_MASK(asPDDataS[PD_Port2].FlowVar[2],rtSet_Retimer_FW_mode);
#endif
#endif
	SET_MASK(RetimerFWUpdateStatus, TBT_UpdateStart);
#ifdef SUP_BBR_DEBUG_FLAG
	SET_MASK(RetimerFWUpdateStatus, TBT_StartCmdSet);
#endif
	CLEAR_MASK(RetimerFWUpdateStatus, TBT_updateCmdFail);
	CLEAR_MASK(RetimerFWUpdateStatus, TBT_updateCmdDone);
}
void PM2_Cmd_63(void)     // disable TBT FW update
{
#if (RTK_PD_Port1_TBT==TRUE)
	SET_MASK(asPDDataS[PD_Port1].FlowVar[2],rtSet_Retimer_FW_mode);
#endif
#if (PD_PortAll >= 2)
#if (RTK_PD_Port2_TBT==TRUE)
	SET_MASK(asPDDataS[PD_Port2].FlowVar[2],rtSet_Retimer_FW_mode);
#endif
#endif
	CLEAR_MASK(RetimerFWUpdateStatus, TBT_UpdateStart);
#ifdef SUP_BBR_DEBUG_FLAG
	CLEAR_MASK(RetimerFWUpdateStatus, TBT_StartCmdSet);
#endif
	CLEAR_MASK(RetimerFWUpdateStatus, TBT_updateCmdFail);
	CLEAR_MASK(RetimerFWUpdateStatus, TBT_updateCmdDone);
}

void PM2_Cmd_64(void)     // check cmd TBT FW update
{
	UINT8 PD_state = 0;

	if (IS_MASK_SET(RetimerFWUpdateStatus, TBT_UpdateStart))
	{
		PD_state = 0x00;
	}
	else
	{
		PD_state = 0x10;
	}

	if (IS_MASK_SET(RetimerFWUpdateStatus, TBT_updateCmdDone))
	{
		PD_state = (PD_state|0x0C);	// completed
	}
	else
	{
		if (IS_MASK_SET(RetimerFWUpdateStatus, TBT_updateCmdFail))
		{
			PD_state = (PD_state|0x0F);	//Fail
		}
		else
		{
			PD_state = (PD_state|0x0B);	//Busy
		}
	}

	if (IS_MASK_SET(RetimerFWUpdateStatus, TBT_updateBBR_Sta))
	{
		PM2DO = SET_MASK(PD_state, 0x20);	// send BBR start cmd success. mean enter BBR mode
	}
	else
	{
		PM2DO = CLEAR_MASK(PD_state, 0x20);	// send BBR ends cmd success. mean exit BBR mode
	}
}
#endif

/*
 * Handle 68/6C command 7x for factoery test application
 */

/*
 * Command 70H : Emulation Lid Open in factory test
 */
void PM2_Cmd_70(void)
{
	SET_MASK(u8SYS_MISC3, lid_factory_mode);
	/* Set LID_Conrol to input pin */
	LID_CONTROL_Open();
#ifdef SUP_LID_DISABLE
	LID_DISABLE_ON();
#endif

	if ((SystemIsS0) && (Read_LID()))
	{
		/* system in S0 and LID is close */
		/* Set the LID status is open. */
		CLEAR_MASK(u8EVENT_STATUS, evt_lid);
		CLEAR_MASK(u8EVENT_STATUS, evt_lid_quick);
		ECQEvent(Q_LID_SWITCH_EVENT, SCIMODE_NORMAL);
		TS_EN_ON();
		SET_MASK(u8PLATFORM_MISC, touch_screen_en);
		/* Enable TP wake */
		TP_DISABLE_OFF();
		/* 0: already send */
		CLEAR_MASK(u8KBTP_MISC1, tpd_send_ok);
#ifdef SUP_KB_LED_PWR
		KB_LED_PWR_ON();
#ifdef SUP_KB_LED_PWR_DEBUG
		RamDebug(0xCC);
		RamDebug(0x02);
#endif
#endif
	}
}

/*
 * Command 71H : Emulation Lid Close in factory test
 */
void PM2_Cmd_71(void)
{
	CLEAR_MASK(u8SYS_MISC3, lid_factory_mode);
#ifdef SUP_LID_DISABLE
	LID_DISABLE_OFF();
#endif

	if ((SystemIsS0) && (Read_LID()))
	{
		/* system in S0 and LID is close */
		LID_CONTROL_Close();
		/*Set the LID status is close. */
		SET_MASK(u8EVENT_STATUS, evt_lid);
		TS_EN_OFF();
		CLEAR_MASK(u8PLATFORM_MISC, touch_screen_en);
		/* disable TP */
		TP_DISABLE_ON();
		/* 1: already send disable scan code. */
		SET_MASK(u8KBTP_MISC1, tpd_send_ok);
#ifdef SUP_KB_LED_PWR
		KB_LED_PWR_OFF();
		RamDebug(0xCB);
		RamDebug(0x04);
#endif
	}
	else
	{
		/* LID is open */
		LID_CONTROL_Open();
		CLEAR_MASK(u8EVENT_STATUS, evt_lid);
		/* Set the LID status is open. */
		CLEAR_MASK(u8EVENT_STATUS, evt_lid_quick);
		TS_EN_ON();
		SET_MASK(u8PLATFORM_MISC, touch_screen_en);
		/* enable TP wake */
		TP_DISABLE_OFF();
		/* 0: already send */
		CLEAR_MASK(u8KBTP_MISC1, tpd_send_ok);
#ifdef SUP_KB_LED_PWR
		KB_LED_PWR_ON();
#ifdef SUP_KB_LED_PWR_DEBUG
		RamDebug(0xCC);
		RamDebug(0x03);
#endif
#endif
	}

	/*
	 * This purpose instead of gathering physical LID_EMU status.
	 * For factory lid test
	 */
	ECQEvent(Q_LID_SWITCH_EVENT, SCIMODE_NORMAL);
}

/*
 * Command 72H : set factory default percentage of battery
 * B[0] - enable factory default (66%) for target percentage
 */
void PM2_Cmd_72(void)
{
	u8Mfg_RSOC = 60;
	u8Mfg_RSOC |= 0x80;
}

/*
 * Command 73H : enable factory setting for target percentage
 * B[0] - target percentage to stop charging
 */
void PM2_Cmd_73(void)
{
	PM2DataCount = 0x01;
}

void PM2_Cmd_73Data(void)
{
	if (PM2DataCount == 0)
	{
		u8Mfg_RSOC = (PM2Data[0] & 0x7F);
		u8Mfg_RSOC |= 0x80;
	}
}


/*
 * Command 74H : disable factory setting for target percentage (default value)
 */
void PM2_Cmd_74(void)
{
#if (BAT_CHARGER_SUPPORT)
	u8Mfg_RSOC = 60;
	u8Mfg_Charge_Flow = 0;
	CLEAR_MASK(u8BAT1_MISC,bat1_force_dischg);
	SetChargerFlowState(PrepareCharge);
#endif
}

#if (RTL_UPDATE_SUPPORT)
/*
 * Command 75H : xxoo
 */
void PM2_Cmd_75(void)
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
 * Command 76H : xxoo
 */
void PM2_Cmd_76(void)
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
 * Command 77H : xxoo
 */
void PM2_Cmd_77(void)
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
 * Command 0x78  : xxoo
 */
void PM2_Cmd_78(void)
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

#ifdef HP_4ZONE_COLOR_TUNING

void PM2_Cmd_7F(void)
{
	PM2DataCount = 0x02;
}


void PM2_Cmd_7FData(void)
{
	switch (PM2DataCount)
	{
	case 0x01 :
		if ((PM2Data[1] & 0x0F) == 1)
		{
			u8IdTune4zStatus = 0;	// Clear
			SET_MASK(u8IdTune4zStatus, ID_TUNE_4Z_EN);

			switch (PM2Data[1] & 0xF0)
			{
			case ID_TUNE_4Z_TUNE_R:
				SET_MASK(u8IdTune4zStatus, ID_TUNE_4Z_TUNE_R);
				break;

			case ID_TUNE_4Z_TUNE_G:
				SET_MASK(u8IdTune4zStatus, ID_TUNE_4Z_TUNE_G);
				break;

			case ID_TUNE_4Z_TUNE_B:
				SET_MASK(u8IdTune4zStatus, ID_TUNE_4Z_TUNE_B);
				break;

			case ID_TUNE_4Z_TUNE_BRIGHTNESS:
				SET_MASK(u8IdTune4zStatus, ID_TUNE_4Z_TUNE_BRIGHTNESS);
				break;

			default:
				break;
			}
		}
		else
		{
			u8IdTune4zStatus = ID_TUNE_4Z_DIS;
			u8IdTune4zR = 0;
			u8IdTune4zG = 0;
			u8IdTune4zB = 0;
		}

		break;

	case 0x00 :
		if (IS_MASK_SET(u8IdTune4zStatus, ID_TUNE_4Z_EN))
		{
			switch (u8IdTune4zStatus & 0xF0)
			{
			case ID_TUNE_4Z_TUNE_R:
				u8IdTune4zR = PM2Data[0];
				break;

			case ID_TUNE_4Z_TUNE_G:
				u8IdTune4zG = PM2Data[0];
				break;

			case ID_TUNE_4Z_TUNE_B:
				u8IdTune4zB = PM2Data[0];
				break;

			case ID_TUNE_4Z_TUNE_BRIGHTNESS:
				u8IdTune4zBrightness = PM2Data[0];
				break;

			default:
				break;
			}
		}

		break;
	}
}
#endif

/*
 * Handle 68/6C command 8x for ACPI read/write EC RAM
 */

/*
 * Command 80H : Read EC RAM
 * B[0] - address of Read EC Ram
 */
void PM2_Cmd_80(void)
{
	PM2DataCount = 0x01;
}

void PM2_Cmd_80Data(void)
{
	if (PM2DataCount == 0)
	{
		PM2DO = (*(UINT8 *)((ECRAM)|(PM2Data[0])));
	}
}

/*
 * Command 81H : Write EC RAM
 * B[0] - address of Write EC Ram
 * B[1] - data of Write ECRAM
 */
void PM2_Cmd_81(void)
{
	PM2DataCount = 0x02;
}

void PM2_Cmd_81Data(void)
{
	if (PM2DataCount == 0)
	{
		Tmp_XPntr = (UINT8 *)((ECRAM)|(PM2Data[1]));
		*Tmp_XPntr = PM2Data[0];
#if (EC_ACPI_WR_HOOK_SUPPORT)
		PM2WriteECRamSpecialFunc(Tmp_XPntr);
#endif
		Hook_Factory_LED_Control(PM2Data[1]);
#if ((LIGHTING_CONTROL) || (HP_4ZONE_ANIMATION_26C1))
		Hook_Factory_KB_BL_Control(PM2Data[1]);
#endif
	}
}

/*
 * Command 86H : Enter ACPI-OS
 */
void PM2_Cmd_86(void)
{
	ResetSCIEvent();
	SET_MASK(u8SYS_MISC1,acpi_os);
	u8BIOS_CMD = 0x00;
#if (HP_GAMING_MODEL)
	HpOghInit();
#endif
	CLEAR_MASK(u8BIOS_OPTION_MODE, uefi_F2_HP_diag);
	u8HP_OGH_TIMER = T_OGH_1ST_RUN_TIME;
#ifdef AMD_STT_V20
	u8APML_Counter = 3;
#endif
	FnLock_LED_Control();
}

/*
 * Command 87H : Exit ACPI-OS
 */
void PM2_Cmd_87(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0x87);
	CLEAR_MASK(u8SYS_MISC1,acpi_os);
}

/*
 * Command 89H : Enable EC code mirror
 */
void PM2_Cmd_89(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0x89);
	SET_MASK(u8EVT_Status1,EC_SW_Mirror);
}

/*
 * Command 8AH : Cold-boot
 */
void PM2_Cmd_8A(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0x8A);
	Oem_TriggerS0S5(SC_ACPICmd8A, TurnOffRVCC);
	u8EC_Auto_Power_On = 1;
}

/*
 * Command 8BH : Shutdown
 */
void PM2_Cmd_8B(void)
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
 * Command 8CH : EC watchdog Cold-boot
 */
void PM2_Cmd_8C(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0x8C);
	BRAM[63]=0x55;
	Oem_TriggerS0S5(SC_ACPICmd8C, TurnOffRVCC);
	u8EC_WDT_Reset = 1;
}

/*
 * Command 8DH : EC watchdog shutdown
 */
void PM2_Cmd_8D(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0x8D);
	Oem_TriggerS0S5(SC_ACPICmd8D, TurnOffRVCC);
	BRAM[63]=0x00;
	u8EC_WDT_Reset = 1;
}

/*
 * Command 8EH : Enable Smbus Utility
 */
void PM2_Cmd_8E(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0x8E);
	SET_MASK(UtilityFlag, SMBusDebug);
}

/*
 * Command 8FH : Disable Smbus Utility
 */
void PM2_Cmd_8F(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0x8F);
	CLEAR_MASK(UtilityFlag, SMBusDebug);
}

/*
 * Handle 68/6C command 9x for oem function
 */

/*
 * Command 92H : Oem function of reading EC memory
 */
void PM2_Cmd_92(void)
{
	PM2DataCount = 0x02;
}

void PM2_Cmd_92Data(void)
{
	if (PM2DataCount == 0)
	{
		PM2ReadEcMemory();
	}
}


/*
 * Command 93H : Oem function of writing EC memory
 */
void PM2_Cmd_93(void)
{
	PM2DataCount = 0x03;
}

void PM2_Cmd_93Data(void)
{
	if (PM2DataCount == 0)
	{
#ifndef EC_FORMAL_RELEASE
		PM2WriteEcMemory();
#endif
	}
}


/*
 * Command 94H : Turn on fan and enter EC flash
 */
void PM2_Cmd_94(void)
{
	Fan1FullOn();
	Fan2FullOn();
}

/*
 * Command 95H : Enable TOP_SWAP function command!!
 */
void PM2_Cmd_95(void)
{
#if (EC_ROM_LOG_SUPPORT)
	Oem_ReadECRomLog();
	SPIBuffer[ECLOG_TOPSWAP_FLG] = 1;
	Oem_SaveECRomLog();
#endif
}

/*
 * Command 96H : Disable TOP_SWAP function command!!
 */
void PM2_Cmd_96(void)
{
#if (EC_ROM_LOG_SUPPORT)
	Oem_ReadECRomLog();
	SPIBuffer[ECLOG_TOPSWAP_FLG] = 0;
	Oem_SaveECRomLog();
#endif
}

/*
 * Command 97H : Aux multiplex mode
 */
void PM2_Cmd_97(void)
{
	PM2DataCount = 0x01;
}

void PM2_Cmd_97Data(void)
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
 * Command 98H : HLPC protection EC code in internal flash
 */
void PM2_Cmd_98(void)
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
 * Command 99H : hotkey ship mode command
 */
void PM2_Cmd_99(void)
{
#if (HP_BAT_SHIP_MODE_23C1)
	/*
	 * EC put the battery pack into ship mode immediately after confirm the action
	 * (don't need to check AC status & battery capacity)
	 */
#else

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
#endif
	{
		/* CTRL + SHIFT + ALT + S in SCU to invoke enter ship mode menu */
		SET_MASK(u8BAT1_STATUS,bat_hotkey_shipmode);
		u8SHP_Control_Hotkey = Bat_Ship_mode_Start;
	}
}

/*
 * Command 9AH : battery enter ship mode command
 */
void PM2_Cmd_9A(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0x9A);
#ifdef HP_BAT_SHIP_MODE
	ShipMode_On();
	/* SMBus error after exit ship mode */
	SET_MASK(u8BAT1_STATUS,bat_shipmode_error);
#endif
}

/*
 * Command 9BH : battery exit ship mode command
 */
void PM2_Cmd_9B(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0x9B);
#ifdef HP_BAT_SHIP_MODE
	ShipMode_Off();
#endif
}

/*
 * Command 9CH - start battery enter ship mode command
 */
void PM2_Cmd_9C(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0x9C);
#ifdef HP_BAT_SHIP_MODE
	u8BAT1_SHIP_MODE_STEP = Bat_Ship_mode_Start;
#endif
}

/*
 * Command 9DH - start battery enter storage mode command
 */
void PM2_Cmd_9D(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0x9D);
	EC686C_RamDebug(u8BAT1_RSOC);
#ifdef HP_BAT_STORAGE_MODE
#if (EC_ROM_LOG_SUPPORT)
	OEM_BatteryStorgeModeLogUpdate(0, StorgeStartFromCmd);
#endif
	u8BAT1_STORAGE_MODE_STEP = Bat_Storage_mode_Start;
#endif  /* HP_BAT_STORAGE_MODE */
}

/*
 * Command 9EH : stop battery enter storage mode command
 */
void PM2_Cmd_9E(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0x9E);
#ifdef HP_BAT_STORAGE_MODE
	u8BAT1_STORAGE_MODE_STEP = Bat_Storage_mode_Stop;
	SET_MASK(u8STORAGE_MISC,Po68Cmd9E);
#endif  /* HP_BAT_STORAGE_MODE */
}

/*
 * Command 9FH : Store PD update in EC ROM log
 */
void PM2_Cmd_9F(void)		// NEED TO CHECK 0613
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0x9F);
#if 0 //(TYPEC_PD_SUPPORT && I2C_TRANSFER_TUNNEL_SUPPORT && EC_ROM_LOG_SUPPORT)
	Oem_ReadECRomLog();
	SPIBuffer[ECLOG_PD_IC_UPDATE] = 0x01;
	Oem_SaveECRomLog();
	/* BRAM[53] == 1 to control PD reset time , EC power down before */
	BRAM[53] = 0x01;
#endif
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & TI_PD) && (TYPEC_PD_ROMLESS))
#if (EC_ROM_LOG_SUPPORT)
	Oem_ReadECRomLog();
	SPIBuffer[ECLOG_PD_IC_UPDATE] = 0x01;
	Oem_SaveECRomLog();
#endif
	BRAM[46] = 0x01;
#endif
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & RTK_PD))
	//realtek_Oem_Pd_Reset();
#endif
}

/*
 * Handle 68/6C command Ax for PD function
 */

/*
 * Command A0H : Read PD firmware version
 * Data byte 0 -
 * Data byte 1 -
  */
void PM2_Cmd_A0(void)
{
	PM2DataCount = 0x02;
}

void PM2_Cmd_A0Data(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0xA0);
	EC686C_RamDebug(PM2Data[PM2DataCount]);
#if (DEVIE_INFO_GATHERING_SUPPORT)

	if (PM2DataCount == 0)
	{
		if (PM2Data[0] == 0)
		{
			PM2DO = uDevice_Info[0].PD_INFO[0].PDversion[0];
		}
		else
		{
			PM2DO = uDevice_Info[0].PD_INFO[0].PDversion[1];
		}
	}

#else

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

#endif
}

/*
 * Command A1H - Get Fan1 speed
 * transfer ITE fan speed value to CMIT fan speed value
 * For WMI 0x28 command
 * - (30h - Set Fan Target Tach Speed/Aah - Reset Test Values)
 */
void PM2_Cmd_A1(void)
{
	PM2DataCount = 0x01;
}

void PM2_Cmd_A1Data(void)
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
 * Command A2H : Get Fan2 speed
 * transfer ITE fan speed value to CMIT fan speed value
 * For WMI 0x28 command
 * - (30h - Set Fan Target Tach Speed/Aah - Reset Test Values)
 */
void PM2_Cmd_A2(void)
{
	PM2DataCount = 0x01;
}

void PM2_Cmd_A2Data(void)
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
 * Command A3H : Set CPU debug temperature
 * For WMI 0x28 command
 * - (20h - Set CPU Test Values/Aah - Reset Test Values)
 */
void PM2_Cmd_A3(void)
{
	PM2DataCount = 0x01;
}

void PM2_Cmd_A3Data(void)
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
 * Command A4H : Get Fan1 Tachometer value
 * Transfer ITE Fan Tachometer value to CMIT value
 * For WMI 0x28 command (07h - Get Fan Tach Speeds)
 */
void PM2_Cmd_A4(void)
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
void PM2_Cmd_A5(void)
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
 * PM2 Command 0xA6 : Controls fan direction
 * Used for factory test fan clean function.
 */
void PM2_Cmd_A6(void)
{
	PM2DataCount = 0x01;
}

void PM2_Cmd_A6Data(void)
{
	if (PM2DataCount == 0)
	{
		if (PM2Data[0] != 0)
		{
			SET_MASK(u8FACTORY_MODE, FACTORY_FAN_CLEAN);
		}
		else
		{
			CLEAR_MASK(u8FACTORY_MODE, FACTORY_FAN_CLEAN);
		}
	}
}

/*
 * Command A8H : TS_RST on/off
 */
void PM2_Cmd_A8(void)
{
	TS_RST_ON();
	DelayXms(5);
	TS_RST_OFF();
}

/*
 * Command AEH : LTE module power on
 */
void PM2_Cmd_AE(void)
{
	LTE_POWER_ON();
}

/*
 * Command AFH : LTE module power off
 */
void PM2_Cmd_AF(void)
{
	LTE_POWER_OFF();
}

/*
 * Handle 68/6C command Bx for factory test application
 */
/*
 * Command B0H : Enable MCPP WA
 */
void PM2_Cmd_B0(void)		// [CHECKED]
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0xB0);
	SET_MASK(u8MCPP_WA, mcpp_en);
	u8MCPP_WA_Time1 = 0;
	u8MCPP_WA_Time2 = 0;
}

/*
 * Command B1H : Disable MCPP WA
 */
void PM2_Cmd_B1(void)		// [CHECKED]
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0xB1);
	CLEAR_MASK(u8MCPP_WA, mcpp_en);
	u8MCPP_WA_Time1 = 0;
	u8MCPP_WA_Time2 = 0;
}

/*
 * Command B2H : Enable MCPP WA and set MCPP counter.
 */
void PM2_Cmd_B2(void)		// [CHECKED]
{
	PM2DataCount = 0x01;
}

void PM2_Cmd_B2Data(void)		// [CHECKED]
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
		SET_MASK(u8MCPP_WA, mcpp_en);       // EC RAM 0xA8 bit0 set = 1;
		u8MCPP_WA_Time1 = 0;
		u8MCPP_WA_Time2 = 0;
	}
}

/*
 * Command B3H : MCPP reboot enable and set reboot time
 */
void PM2_Cmd_B3(void)		// [CHECKED]
{
	PM2DataCount = 0x01;
}

void PM2_Cmd_B3Data(void)		// [CHECKED]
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

		SET_MASK(u8MCPP_WA, autopoweron_in_s5);
		EC686C_RamDebug(0x6C);
		EC686C_RamDebug(0xB3);
	}
}

/*
 * Command B4H : MCPP reboot disable
 */
void PM2_Cmd_B4(void)		// [CHECKED]
{
	CLEAR_MASK(u8MCPP_WA, autopoweron_in_s5);
}

/*
 * Command B5H : Read WLAN device status
 */
void PM2_Cmd_B5(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0x9F);

	if (IS_MASK_SET(u8DEVICE_FLAG,wwan_status))
	{
		PM2DO = 0x01;           /* if wwan power on report 1 */
	}
	else
	{
		PM2DO = 0x00;           /* if wwan power off report 0 */
	}
}

/*
 * Command B6H :  For HP PC Beep Sound
 */
void PM2_Cmd_B6(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0xB6);
#if (HP_PC_BEEPSOUND_SUPPORT)
	PC_Beep_PWM_ON(50);
#endif //HP_PC_BEEPSOUND_SUPPORT
}

/*
 * Command B7H :  For control GPU GC6 power (AMD Only)
 * Data : 	0x00 : Turn Off GPU Power
 * 			0x01 : Turn On GPU Power
 */
void PM2_Cmd_B7(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0xB6);
	PM2DataCount = 0x01;
}

void PM2_Cmd_B7Data(void)
{
#if (PLATFORM_ID == AMD_PLATFORM)

	if (PM2DataCount == 0)
	{
		if (PM2Data[0])
		{
			GC6_MS_EN_ON();
			CLEAR_MASK(u8SYSTEM_FLAG1,uma_only_mode);
		}
		else
		{
			GC6_MS_EN_OFF();
			SET_MASK(u8SYSTEM_FLAG1,uma_only_mode);
		}
	}

#endif
}

/*
 * Command B9H :  For Factory to set thermistor shutdown point!
 */
void PM2_Cmd_B9(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0xB9);
	PM2DataCount = 0x02;
}

void PM2_Cmd_B9Data(void)
{
	if (PM2DataCount == 0)
	{
		if (IS_MASK_SET(u8BIOS_OPTION_MODE,thermal_factory_mode))
		{
			/*
			 * make sure is MPM unlock mode then can write it
			 */
			u16Fake_VCMP1DAT = (UINT16)(PM2Data[1] << 8) + PM2Data[0];
			/*
			 * re-load foctory setting shutdown point immediately!!
			 */
			init_HW_VC();
		}
	}
}

void PM2_Cmd_C1Data(void)
{
	//RamDebug(0x68);
	//RamDebug(0xC1);
	//RamDebug(PM2Data[0]);
	if (PM2Data[0] == 0X5A)
	{
		SET_MASK(asPDDataS[PD_Port1].FlowVar[1], rtSet_BBR_en);
		SET_MASK(asPDDataS[PD_Port2].FlowVar[1], rtSet_BBR_en);
		u8PD_BBR_Ctrl = 1;
	}
	else
	{
		SET_MASK(asPDDataS[PD_Port1].FlowVar[1], rtSet_BBR_en);
		SET_MASK(asPDDataS[PD_Port2].FlowVar[1], rtSet_BBR_en);
		u8PD_BBR_Ctrl = 0;
	}
}


/*
 * Handle 68/6C command Cx for MCU firmware update
 */

/*
 * PM2 Command 0xC0 : Turn on Panel Backlight
 * Add workaround : Turn Off Panel backLight before warnreset and turn on at
 * eSPI_Reset (from eSPI VW) and enable panel backlight control by EC.
 */
#ifdef BOE_PANEL_NOISE_WA
void PM2_Cmd_C0(void)
{
	if (IS_MASK_CLEAR(u8EVENT_STATUS, evt_lid))
	{
		/* workaround only in Lid is Open */
		LID_CONTROL_Close();
	}

	//	IO_EC_BKOFF_OFF();
}
#endif

void PM2_Cmd_C1(void)
{
	PM2DataCount = 0x01;
}

#if (SUPPORT_CAMERA_WP)
void PM2_Cmd_C8(void)
{
	/* Camera Write Protect Enable */
	CAMERA_WP_ON();
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0xC8);
}

void PM2_Cmd_C9(void)
{
	/* Camera Write Protect Disable */
	CAMERA_WP_OFF();
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0xC9);
}
#endif

/*
 * Handle 68/6C command Dx for BIOS update
 */
/*
 * Command D0H : Clear shutdown array for factory Request
 */
void PM2_Cmd_D0(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0xD0);

	for (int i = 0; i < 8; i++)
	{
		ShutDnArray[i] = 0x00;
	}
}

/*
 * Command D8H : BIOS update and turn on Fan for thermal issue
 */
void PM2_Cmd_D8(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0xD8);
	Fan1FullOn();
	Fan2FullOn();
	RamProgram(0X6C, FlashBIOS);
}

/*
 * Command DDH : ESCD update and turn on Fan for thermal issue
 * [xxoo] BIOS write ESCD no need interface of EC
 */
void PM2_Cmd_DD(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0xDD);
	DNBSWON_OFF();
	u16PSW_Timer = T_PSWOFF;
	RamProgram(0X6C, UpdateESCD);
}

/*
 * Command DEH : disable touch screen device
 */
void PM2_Cmd_DE(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0xDE);
	TS_EN_OFF();
	CLEAR_MASK(u8PLATFORM_MISC, touch_screen_en);
}

/*
 * Command DFH : enable touch screen device
 */
void PM2_Cmd_DF(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(0xDF);
	TS_EN_ON();
	SET_MASK(u8PLATFORM_MISC, touch_screen_en);
}

/*
 * Handle 68/6C command Ex for UCSI
 */

/*
 * Command E0H : Get UCSI Message from OPM (OS/BIOS)
 */
#if (UCSI_SUPPORT && (TYPEC_PD_TYPE & IFX_PD))
void PM2_Cmd_E0(void)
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
 * Command E1H :
 */
void PM2_Cmd_E1(void)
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
 * Command E8H : shutdown audio codec
 */
void PM2_Cmd_E8(void)
{
	EC686C_RamDebug(0x6C);
	EC686C_RamDebug(0xE8);
	VOLMUTE_OFF();
}

/*
 * Command E9H : enable audio codec
 */
void PM2_Cmd_E9(void)
{
	PF_VOLMUTE_ON();
}

/*
 * Handle 68/6C command Fx for PD Firmware update
 */

/*
 * PM2 Command 0xF0 : PD FW update enable / disable command
 */
#if (I2C_TRANSFER_TUNNEL_SUPPORT)
void PM2_Cmd_F0(void)
{
	PM2DataCount = 0x01;
}

void PM2_Cmd_F0Data(void)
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

		case PD_DUMP_TOOL_START:
			pd_dump_tool_start_stop(TRUE);
			break;

		case PD_DUMP_TOOL_STOP:
			pd_dump_tool_start_stop(FALSE);
			break;
#endif
		}
	}
}
#endif

#if (LIGHTING_CONTROL)
void PM2_Cmd_F1(void)
{
	PM2DataCount = 0x01;
}

void PM2_Cmd_F1Data(void)
{
	if (PM2DataCount == 0)
	{
		u8FourZoneKBBLMode1 = PM2Data[0];		/* Color setting for Zone1 and Zone2 */
	}
}

void PM2_Cmd_F2(void)
{
	PM2DataCount = 0x01;
}

void PM2_Cmd_F2Data(void)
{
	if (PM2DataCount == 0)
	{
		u8FourZoneKBBLMode2 = PM2Data[0];		/* Color setting for Zone3 and Zone4 */
	}
}

void PM2_Cmd_F3(void)
{
	PM2DataCount = 0x01;
}

void PM2_Cmd_F3Data(void)
{
	if (PM2DataCount == 0)
	{
		u8FourZoneKBBLTestMode = PM2Data[0];

		if (u8FourZoneKBBLTestMode)
		{
			NewFactoryFourZoneControl();
		}
		else
		{
			ExitFactoryFourZoneControl();
		}
	}
}
#endif

/*
 * The function of debuging 68 port
 */
void Hook_68PortDebug(void)
{
	EC686C_RamDebug(0x68);
	EC686C_RamDebug(PM2Data[PM2DataCount]);
#ifdef UART_DEBUG
	TxMsg_IO(0x68,PM2Data[PM2DataCount]);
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
	TxMsg_IO(0x6C,PM2Cmd);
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
		PM2_Cmd_30Data();
		break;

	case 0x31:
		PM2_Cmd_31Data();
		break;

	case 0x33:
		PM2_Cmd_33Data();
		break;

	case 0x3F:
		PM2_Cmd_3FData();
		break;

	case 0x5A:
		PM2_Cmd_5A_Data();
		break;
#if (HP_BAT_CARE_SUPPORT)

	case 0x60:
		PM2_Cmd_60Data();
		break;
#endif
#if (BAT_CSP_SUPPORT)

	case 0x61:
		PM2_Cmd_61Data();
		break;
#endif

	case 0x73:
		PM2_Cmd_73Data();
#ifdef HP_4ZONE_COLOR_TUNING

	case 0x7F:
		PM2_Cmd_7FData();
		break;
#endif

	case 0x80:
		PM2_Cmd_80Data();
		break;

	case 0x81:
		PM2_Cmd_81Data();
		break;

	case 0x92:
		PM2_Cmd_92Data();
		break;

	case 0x93:
		PM2_Cmd_93Data();
		break;

	case 0x97:
		PM2_Cmd_97Data();
		break;

	case 0xA0:
		PM2_Cmd_A0Data();
		break;

	case 0xA1:
		PM2_Cmd_A1Data();
		break;

	case 0xA2:
		PM2_Cmd_A2Data();
		break;

	case 0xA3:
		PM2_Cmd_A3Data();
		break;

	case 0xA6:
		PM2_Cmd_A6Data();
		break;

	case 0xB2:
		PM2_Cmd_B2Data();
		break;

	case 0xB3:
		PM2_Cmd_B3Data();
		break;

	case 0xB7:
		PM2_Cmd_B7Data();
		break;

	case 0xB9:
		PM2_Cmd_B9Data();
		break;

	case 0xC1:
		PM2_Cmd_C1Data();
		break;
#if (I2C_TRANSFER_TUNNEL_SUPPORT)

	case 0xF0:
		PM2_Cmd_F0Data();
		break;
#endif
#if (LIGHTING_CONTROL)

	case 0xF1:
		PM2_Cmd_F1Data();
		break;

	case 0xF2:
		PM2_Cmd_F2Data();
		break;

	case 0xF3:
		PM2_Cmd_F3Data();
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
		PM2_Cmd_30();
		break;

	case 0x31:
		PM2_Cmd_31();
		break;

	case 0x32:
		PM2_Cmd_32();
		break;

	case 0x33:
		PM2_Cmd_33();
		break;

	case 0x3F:
		PM2_Cmd_3F();
		break;

	case 0x55:
		PM2_Cmd_55();
		break;

	case 0x5A:
		PM2_Cmd_5A();
		break;
#if (HP_BAT_CARE_SUPPORT)

	case 0x60:
		PM2_Cmd_60();
		break;
#endif
#if (BAT_CSP_SUPPORT)

	case 0x61:
		PM2_Cmd_61();
		break;
#endif
#if (TYPEC_PD_TYPE & RTK_PD) && (SUPPORT_REIMER_UPDATE)

	case 0x62:
		PM2_Cmd_62();
		break;

	case 0x63:
		PM2_Cmd_63();
		break;

	case 0x64:
		PM2_Cmd_64();
		break;
#endif

	case 0x70:
		PM2_Cmd_70();
		break;

	case 0x71:
		PM2_Cmd_71();
		break;

	case 0x72:
		PM2_Cmd_72();
		break;

	case 0x73:
		PM2_Cmd_73();
		break;

	case 0x74:
		PM2_Cmd_74();
		break;
#if (RTL_UPDATE_SUPPORT)

	case 0x75:
		PM2_Cmd_75();
		break;

	case 0x76:
		PM2_Cmd_76();
		break;

	case 0x77:
		PM2_Cmd_77();
		break;

	case 0x78:
		PM2_Cmd_78();
		break;
#endif
		/*
		case 0x75:
		PM2_Cmd_75();
		break;
		case 0x76:
		PM2_Cmd_76();
		break;
		*/
#ifdef HP_4ZONE_COLOR_TUNING

	case 0x7F:
		PM2_Cmd_7F();
		break;
#endif

	case 0x80:
		PM2_Cmd_80();
		break;

	case 0x81:
		PM2_Cmd_81();
		break;

	case 0x86:
		PM2_Cmd_86();
		break;

	case 0x87:
		PM2_Cmd_87();
		break;

	case 0x89:
		PM2_Cmd_89();
		break;

	case 0x8A:
		PM2_Cmd_8A();
		break;

	case 0x8B:
		PM2_Cmd_8B();
		break;

	case 0x8C:
		PM2_Cmd_8C();
		break;

	case 0x8D:
		PM2_Cmd_8D();
		break;

	case 0x8E:
		PM2_Cmd_8E();
		break;

	case 0x8F:
		PM2_Cmd_8F();
		break;

	case 0x92:
		PM2_Cmd_92();
		break;

	case 0x93:
		PM2_Cmd_93();
		break;

	case 0x94:
		PM2_Cmd_94();
		break;

	case 0x95:
		PM2_Cmd_95();
		break;

	case 0x96:
		PM2_Cmd_96();
		break;

	case 0x97:
		PM2_Cmd_97();
		break;

	case 0x98:
		PM2_Cmd_98();
		break;

	case 0x99:
		PM2_Cmd_99();
		break;

	case 0x9A:
		PM2_Cmd_9A();
		break;

	case 0x9B:
		PM2_Cmd_9B();
		break;

	case 0x9C:
		PM2_Cmd_9C();
		break;

	case 0x9D:
		PM2_Cmd_9D();
		break;

	case 0x9E:
		PM2_Cmd_9E();
		break;

	case 0x9F:
		PM2_Cmd_9F();
		break;

	case 0xA0:
		PM2_Cmd_A0();
		break;

	case 0xA1:
		PM2_Cmd_A1();
		break;

	case 0xA2:
		PM2_Cmd_A2();
		break;

	case 0xA3:
		PM2_Cmd_A3();
		break;

	case 0xA4:
		PM2_Cmd_A4();
		break;

	case 0xA5:
		PM2_Cmd_A5();
		break;

	case 0xA6:
		PM2_Cmd_A6();
		break;

	case 0xA8:
		PM2_Cmd_A8();
		break;

	case 0xAE:
		PM2_Cmd_AE();
		break;

	case 0xAF:
		PM2_Cmd_AF();
		break;

	case 0xB0:
		PM2_Cmd_B0();
		break;

	case 0xB1:
		PM2_Cmd_B1();
		break;

	case 0xB2:
		PM2_Cmd_B2();
		break;

	case 0xB3:
		PM2_Cmd_B3();
		break;

	case 0xB4:
		PM2_Cmd_B4();
		break;

	case 0xB5:
		PM2_Cmd_B5();
		break;

	case 0xB6:
		PM2_Cmd_B6();
		break;

	case 0xB7:
		PM2_Cmd_B7();
		break;

	case 0xB9:
		PM2_Cmd_B9();
		break;
#ifdef BOE_PANEL_NOISE_WA

	case 0xC0:
		PM2_Cmd_C0();
		break;
#endif

	case 0xC1:
		PM2_Cmd_C1();
		break;
#if (SUPPORT_CAMERA_WP)

	case 0xC8:
		PM2_Cmd_C8();
		break;

	case 0xC9:
		PM2_Cmd_C9();
		break;
#endif

	case 0xD0:
		PM2_Cmd_D0();
		break;

	case 0xD8:
		PM2_Cmd_D8();
		break;

	case 0xDD:
		PM2_Cmd_DD();
		break;

	case 0xDE:
		PM2_Cmd_DE();
		break;

	case 0xDF:
		PM2_Cmd_DF();
		break;
#if (UCSI_SUPPORT && (TYPEC_PD_TYPE & IFX_PD))

	case 0xE0:
		PM2_Cmd_E0();
		break;

	case 0xE1:
		PM2_Cmd_E1();
		break;
#endif

	case 0xE8:
		PM2_Cmd_E8();
		break;

	case 0xE9:
		PM2_Cmd_E9();
		break;
#if (I2C_TRANSFER_TUNNEL_SUPPORT)

	case 0xF0:
		PM2_Cmd_F0();
		break;
#endif
#if (LIGHTING_CONTROL)

	case 0xF1:
		PM2_Cmd_F1();
		break;

	case 0xF2:
		PM2_Cmd_F2();
		break;

	case 0xF3:
		PM2_Cmd_F3();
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
#ifdef AMD_FW18_WA
	/* Disable FW18 Watchdog Timer when IO 68/6C access */
	ClearFW18EcWatchdog();
#endif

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


