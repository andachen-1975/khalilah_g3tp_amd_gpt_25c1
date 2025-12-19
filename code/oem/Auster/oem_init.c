/*
 * TITLE: OEM_INIT.C - power on init function code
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
#define DEBUG_EC_INIT		FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_INIT)
	#define INIT_RamDebug(x)	RamDebug(x)
#else
	#define INIT_RamDebug(x)   	{}
#endif



/*
 * The function of init. registers
 */
const sREG_INIT_DEF reg_init_table[] =
{
	//{ &DCache,0x03              },      /* Disable 256 bytes cache */

	/* HOST interface */
	{ &SPCTRL1,(0xC8+INIT_I2EC) },      /* Enable I2EC R/W 80 port 81 port enable */
	{ &BADRSEL,INIT_BADR        },      /* Base address select 0b00:2E 2F 0b01:4E 4F 0b10:User define */
	{ &SWCBALR,INIT_SWCBALR     },
	{ &SWCBAHR,INIT_SWCBAHR     },
	{ &SPCTRL2,0x20       		},

	//	{ &RSTS,0x47               	},
	//	{ &SPCTRL4,0x07            },      /* Reset From PWRSW8S */

#ifdef MIRROR_CODE_SUPPORT
	{ &HINSTC2,0x30             },      /* For Host Indirect cycle /LPC memory cycle */
#endif /* (MIRROR_CODE_SUPPORT) */		/* target select to E-Flash */

	/* KBC and PM interface */
	{ &KBIRQR,0x00              },      /* Disable KBC IRQ */
	{ &KBHICR,(IBFCIE+PM1ICIE)  },      /* KBC port control IBFCIE+PMICIE */
	{ &PM1CTL,(IBFIE+SCINP)     },      /* EC port control  IBFCIE+SCI low active */
	{ &PM2CTL,(IBFIE+SCINP)     },      /* EC port2 control IBFCIE+SCI low active */
#ifdef PM3_SUPPORT
	{ &PM3CTL,IBFIE             },      /* EC port2 control input buffer full interrupt enable */
#endif
#ifdef PM4_SUPPORT
	{ &PM4CTL,IBFIE				 }, 	// PMC4 input buffer full interrupt enable
#endif
	/* PS2 */
	{ &PSCTL1,PS2_InhibitMode   },      /* Enable Debounce,Receive mode, Inhibit CLK */
	//{ &PSCTL2,PS2_InhibitMode   },      /* Enable Debounce,Receive mode, Inhibit CLK */
	//{ &PSCTL3,PS2_InhibitMode   },      /* Enable Debounce,Receive mode, Inhibit CLK */
	{ &PSINT1,(TDIE+SIE)        },      /* Transation Done,Start Clock Interrupt */
	//{ &PSINT2,(TDIE+SIE)        },      /* Transation Done,Start Clock Interrupt */
	//{ &PSINT3,(TDIE+SIE)        },      /* Transation Done,Start Clock Interrupt */

	/* Key Scan */
	{ &KSOCTRL,(KSOOD + KSOPU)  },      /* KBOUT open drain and  pull-up */
	{ &KSICTRL,KSIPU            },      /* KBIN pull-up */

	/* ADC */
	//{ &ADCSTS,AINITB            },      /* Enable Analog accuracy initialization */
	//{ &ADCSTS,0               },  	/* Stop adc accuracy initialization */
	//{ &ADCCFG,0                 },
	//{ &KDCTL,AHCE               },      /* Enable Hardware Callibration */
	//{ &ADCSTS,ADCCTS1           },		/* Select ADC conversion time */
	//{ &ADCCFG,ADCCTS0           },      /* {ADCCTS1, ADCCTS0} = 200 * (0x15+1) micro sec */
	//{ &ADCCTL,0x15              },

	/* DAC */
	{ &DACPDREG,0x03            },	/*no use , disable all*/

	/* PWM */
	{ &ZTIER,0x00               },      /* Disable */
	{ &CTR,0xFF               	},      /* Set CTR = 255 Duty Cycle output = (DCRi)/(CTR+1) */
	{ &CTR1,0xC8               	},      /* Set CTR = 200 Duty Cycle output = (DCRi)/(CTR+1) */
	{ &CTR2,0xC8               	},      /* Set CTR = 200 Duty Cycle output = (DCRi)/(CTR+1) */
	{ &CTR3,0xC8               	},      /* Set CTR = 200 Duty Cycle output = (DCRi)/(CTR+1) */

	/* Prescaler PWM clock source / (CTR+1) / (Prescaler+1) */
	{ &C0CPRS,0x02              },      /* FBase = 32.768K / (255+1) = 345Hz */
	/* F[C0] = 345 Hz / (2+1) = 115Hz */
	{ &C4CPRS,0x45              },      /* FBase = 32.768K/200 = 163.84HZ */
	{ &C4MCPRS,0x01             },      /* F[C4] = 163.84Hz/(325+1) = 0.5 HZ */

	{ &C6CPRS,0x01              },      /* FBase = 9200K / 200 = 46 KHz */
	{ &C6MCPRS,0x00             },      /* F[C6] = 46KHz / (1+1) = 23 KHZ */

	{ &C7CPRS,0xC6              },      /* FBase = 9200K / 200 = 46 KHz */
	{ &C7MCPRS,0x01             },      /* F[C7] = 46 KHz / (454+1) = 100 Hz */

	/*
	 * Clock Source Select
	 * G6MSEL0 = 0 (default)
	 * PCFSx = 0 : 32.768KHz ; 1 : EC Clock (9.2MHz)
	 */
	{ &PCFSR,0x8C               },      /* bit7=1: Disable CR256 channel 1 output. */
	/* C0/C4 = 32.768KHz and C6/C7 = 9.2MHz */
	{ &PCSSGL,0xD4              },      /* Select channel 0-3 Group 1101 0100 */
	{ &PCSSGH,0x7A              },      /* Select channel 4-7 Group 0111 1010 */

	{ &ZTIER,0x02               },      /* PWM Enable */
	{ &DCR0,0x00               	},      /* Default */
	{ &DCR1,0x00               	},      /* Default */
	{ &DCR2,0x00               	},      /* Default */
	{ &DCR3,0x00               	},      /* Default */
	{ &DCR4,0x00               	},      /* Default */
	{ &DCR5,0x00               	},      /* Default */
	{ &DCR6,0x00               	},      /* Default */
	{ &DCR7,0x00               	},      /* Default */
	{ &GCR5,0x02				},		/* FAN2 SIGNAL enable */
	{ &TSWCTLR,0x01				},		/* Select to TACH1B*/
};

/*
 * Configuration EC module registers
 */
void InitECRegs(void)
{
	uchar_8 *Tmp_XPntr;
	UINT8 i = 0x00;

	while (i < (sizeof(reg_init_table)/sizeof(sREG_INIT_DEF)))
	{
		Tmp_XPntr = reg_init_table[i].address;
		*Tmp_XPntr = reg_init_table[i].initdata;
		i ++;
	}

	//ADC_Initialization();
	//SPECTRL3 |= 0x10; 		/* For Debuger hot plug */
	SPCTRL2 |= 0x20; 			/* Set bit5 for Debuger hot plug */
}

//----------------------------------------------------------------------------
const sREG_INIT_DEF Init_SMBus_table[] =
{
	{ &SMB4P7USL, 	0x28  		},		/* 40/9.2MHz = 4.35us */
	{ &SMB4P0USH, 	0x25       	},		/* 37/9.2MHz = 4.02us */
	//{ &SMB300NS, 	0x03       	},		/* 3/9.2MHz = 326 ns */
	{ &SMB250NS, 	0x08      	},      /* 8/9.2MHz = 870 ns : fix external I2C monitor can not get correct SMBUS data. */
	//{ &SMB25MS, 	0x19        },		/* 25 * (1/1.024KHz=1ms) */
	{ &SMB45P3USL, 	0xA5      	},		/* 421/9.2MHz = 45.76 us*/
	{ &SMB45P3USH, 	0x01        },
	{ &SMB4P7A4P0H, 0x00        },
#ifdef SMBUS1_SUPPORT
	{ &HOCTL2_A,	HOCTL2_SMHEN},
	{ &HOCTL_A, 	0x03		},		/* INTREN + KILL */
	{ &HOCTL_A, 	0x01		},		/* INTREN */
	{ &HOSTA_A, 	0xFF		},		/* clear status of SMBUS# */
	{ &SCLKTS_A,	(0x02|0x08) },		/* 0x02 = 100KHz ; 0x03 = 400KHz */
#endif

#ifdef SMBUS2_SUPPORT
	{ &HOCTL2_B,	HOCTL2_SMHEN},
	{ &HOCTL_B, 	0x03		},
	{ &HOCTL_B, 	0x01		},
	{ &HOSTA_B, 	0xFF		},
	{ &SCLKTS_B,	(0x02|0x08) },
#endif

#ifdef SMBUS3_SUPPORT
	{ &HOCTL2_C,	HOCTL2_SMHEN},
	{ &HOCTL_C, 	0x03		},
	{ &HOCTL_C, 	0x01		},
	{ &HOSTA_C, 	0xFF		},
	{ &SCLKTS_C,	(0x02|0x08) },
#endif

#ifdef SMBUS4_SUPPORT
	{ &HOCTL2_D,	HOCTL2_SMHEN},
	{ &HOCTL_D, 	0x03		},
	{ &HOCTL_D, 	0x01		},
	{ &HOSTA_D, 	0xFF		},
	{ &SCLKTS_D,	(0x02|0x08) },		/* 0x02 = 100KHz ; 0x03 = 400KHz */
#endif

#ifdef SMBUS5_SUPPORT
	{ &HOCTL2_E,	HOCTL2_SMHEN},
	{ &HOCTL_E, 	0x03		},
	{ &HOCTL_E, 	0x01		},
	{ &HOSTA_E, 	0xFF		},
	{ &SCLKTS_E,	(0x02|0x08) },
	//{ &SCLKTS_E,	(0x03|0x08) },		/* 400khz for test. */
#endif

#ifdef SMBUS6_SUPPORT
	{ &HOCTL2_F,	HOCTL2_SMHEN},
	{ &HOCTL_F, 	0x03		},
	{ &HOCTL_F, 	0x01		},
	{ &HOSTA_F, 	0xFF		},
	{ &SCLKTS_F,	(0x02|0x08) },
#endif
};

/*
 * oem startUp routine
 */
void Oem_StartUp(void)
{
}


/*
 * Initialize SMBUS
 */
void Init_SMBus(void)
{
	BYTE index = 0x00;
	uchar_8 *Tmp_XPntr;

	while (index < (sizeof(Init_SMBus_table) / sizeof(sREG_INIT_DEF)))
	{
		Tmp_XPntr = Init_SMBus_table[index].address;
		*Tmp_XPntr = Init_SMBus_table[index].initdata;
		index ++;
	}

	//smbus master pin selection
	SDSIC = (SMB2_PIN_SEL<<4)+SMB1_PIN_SEL;
	SDSIC2 = (SMB4_PIN_SEL<<4)+SMB3_PIN_SEL;
	SDSIC3 = (SMB6_PIN_SEL<<4)+SMB5_PIN_SEL;
	//smbus master pin selection
#if defined (SUPPORT_SLAVE_SMB_A) || defined(SUPPORT_SLAVE_SMB_B)
	SDSIC4 = (SMBSB_PIN_SEL<<4)+SMBSA_PIN_SEL;
#endif
}

#ifdef UART_DEBUG
/*
 *
 */
void TxMsg_EnterMain(void)
{
	my_print2(1,"EC_Init \n\r ");
}
#endif

/*
 * Initialize the registers, data variables, and oem function
 * after kernel init. function.
 */
void OemHWInitialize(void)
{
	ChangePLLFrequency(ProjectPLLSetting);
	InitECRegs();
	LED_DimmingMode_Disable();
	//PWRLED1_PWM();
#ifdef MIRROR_CODE_SUPPORT
	Mirror_SPITriState();
#ifdef  MIRROR_WRITEONCE_SUPPORT
	Mirror_WriteOnce();
#else
#ifndef BBK_PROTECT_SUPPORT
	/* Default Mirror All */
	//	Oem_SetRomLogMirrorSize();
#endif /*BBK_PROTECT_SUPPORT*/
#endif /*MIRROR_WRITEONCE_SUPPORT*/
#endif /*MIRROR_CODE_SUPPORT*/
#if (EC_ROM_LOG_SUPPORT)
	Oem_ReadECRomLog();
	CheckWakeFromBatStorageMode();
	OEM_Update_PD_Check();

	if (IS_MASK_SET(u8POWER_FLAG3,save_rom_flag))
	{
		Oem_SaveECRomLog();
		CLEAR_MASK(u8POWER_FLAG3,save_rom_flag);
	}

#endif
#ifdef BBK_PROTECT_SUPPORT
	Get_BbkLockStatus();
#endif
#if (HP_BAT_SAFETY_SUPPORT)
	Oem_GetBatterySaftyLock();
#endif
	CheckHoldPowerButtonReset();
	Init_GPIO();
	init_get_board_hwid();
	//init_set_sharerom_cmd(0x01);
#ifdef SUP_TP_DISABLE_ID
	INIT_TP_DISABLE_SET();
#endif
	CLEAR_MASK(FLHCTRL2R,BIT3);			// ??? Check ITE ???
	//#ifndef MIRROR_CODE_SUPPORT
	//	ChangeSPIFlashReadMode(u8SPI_Read_Mode);
	//#endif /* (MIRROR_CODE_SUPPORT) */
#ifdef PECI_SUPPORT
	Init_PECI();
	SetPECIPowerCtrlStep(PECI_Step_Stop);
#endif
	Init_SMBus();
	init_ADC();
	InitPeakShiftData();
#if (EC_H2RAM_SUPPORT)
	InitSysMemory2ECRam();
#endif
#if (EC_THERMISTOR_SUPPORT)
	init_HW_VC();
#endif /* (EC_THERMISTOR_SUPPORT) */
	InitCharger();
#if (ESPI_INTERFACE_SUPPORT)
	//REG_3105 = _eSPI_MAX_FREQ_66MHZ;
	//REG_3105 = _eSPI_MAX_FREQ_50MHZ;
	REG_3105 = _eSPI_MAX_FREQ_20MHZ;
#endif
	/* Initialize EC RAM Default */
	InitOemVariable();
	InitKBLed();
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & IFX_PD))

	if (System_Pd_type == IFX_PD)
	{
		PD_Reset_CMD();
		PDRetryCount = 0;
	}

#endif
	u8SYS_USB_MODE = 0xFF;
#ifdef UART_DEBUG
	UartMsgInit();
	SET_MASK(u8Uart_Status,UartInitDone);
	TxMsg_EnterMain();
#endif
#if (IT8300_SUPPORT)
	Init_IT8300_ID0();  		/* Slave Address 0010000(7Bit) */
	Init_IT8300_ID1();  		/* Slave Address 0010001(7Bit) */
#endif
#if (PMIC_FW_UPDATE)
	pmic_device_check();
#endif
#if (HP_PC_BEEPSOUND_SUPPORT)
	Init_PC_Beep_Freq();
#endif
#ifdef SUP_5VSTB_RST

	// follow up X3D design.
	// As confirm with HP HW Ward, it's do with long press WDT reset condition.
	if (u8SHUTDOWN_CAUSE == SC_ECPWRSWTimeOut)
	{
		// Reset 5V STB power.
		P_5VSTB_OFF();
		DelayXms(30);
		P_5VSTB_ON();
		SET_MASK(asPDDataS[PD_Port1].FlowVar[1],rtSet_reconnector);
		SET_MASK(asPDDataS[PD_Port2].FlowVar[1],rtSet_reconnector);
	}

#endif
}

/*
 * Initialize the registers and data variables after kernel init.
 *
 */
void OemFWInitialize(void)
{
	if (ExtendScanPin==0x02)    /* KSO16 and KSO17 are used. */
	{
#ifdef GPO_EXT_MATRIX

		if (GPO_EXT_MATRIX)
		{
			ExtendScanPin++;
		}

#endif
	}

#if (EC_S5_KEYSCAN_OFF_SUPPORT)
	Disable_Any_Key_Irq();
#endif
	//#if (EC_S5_ADC_OFF_SUPPORT)
	//	DACPWRDN=0x3F;
	//#endif
#if (EC_RTC_TIMER_SUPPORT)
	InitRTCTime();
	u8ET2_Reg_H = 0x80;
	u8ET2_Reg_L = 0x00;
	Sync30SecRTCTimeSetting();
	InitExternalTimer2();
#endif
#if (UCSI_SUPPORT)
	UcsiInit(UCSI_Data);
#endif
	u16SHIP_LED_Behavior = 0x8000;
#if (HP_BAT_SHIP_MODE_23C1)
	u8WMI_SHIP_STORAGE_STATUS = 0x00;		/* 00h = Ship mode */
#else
	u8WMI_SHIP_STORAGE_STATUS = 0x01;		/* 01h = Storage mode */
#endif

	if ((BRAM[57] == 'E') && (BRAM[58] == 'C') && (BRAM[59] == 'P'))
	{
		TEST_TMR_IDX_R = BRAM[63];
		TEST_SERVICE_IDX_R = BRAM[62];
		TEST_VECT_ID_R = BRAM[61] ;
		BRAM[57] = 'Q';
		BRAM[58] = 'C';
		BRAM[59] = 'I';
		BRAM[63] = 0;
		BRAM[62] = 0;
		BRAM[61] = 0;
	}

	if ((BRAM[57] != 'Q') || (BRAM[58] != 'C') || (BRAM[59] != 'I'))
	{
		ClearBRAM();
		BRAM[57] = 'Q'; 		/* 0x51 */
		BRAM[58] = 'C'; 		/* 0x43 */
		BRAM[59] = 'I'; 		/* 0x49 */
	}
	else
	{
		ReloadBramShutdownCode();
#if (HP_PWRBTN_RESET_RTC)

		if (u8SHUTDOWN_CAUSE == SC_ExtWatchDog_by_PWR_BTN)
		{
			BRAM[HP_TWO_STEPS_RESET_TIMER_BRAM_ADDR] = BRAM_SET_SIGNATURE;
#ifdef SUP_26C1_SHUTDOWN_MODE
			GCR11 = SECOND_SEGMENT_RESET_WDT_TIME;			// set WDT 1 reset counter 4s
			SET_MASK(GCR9, BIT2);	// enable PWSW1EN2
#endif
		}
		else if (u8SHUTDOWN_CAUSE == SC_ECPWRSWTimeOut)
		{
			if ((BRAM[HP_TWO_STEPS_RESET_TIMER_BRAM_ADDR] == BRAM_SET_SIGNATURE))
			{
				BRAM[HP_TWO_STEPS_RESET_TIMER_BRAM_ADDR] = BRAM_CLR_SIGNATURE;
				SET_MASK(u8HP_2nd_Reset_Time_Flag, SECOND_RESET_TIMER_SET);
			}
		}

#endif
	}

#if (EC_ELPM_SUPPORT)
	/* ELPMGECR default 0x03 */
	//	SET_MASK(ELPMGECR,BTNDIS);     /* BTN# disable */
	//	SET_MASK(ELPMGECR,LIDSWDIS);   /* LID# disable */
	/* LIDSWDIS : 1, PWRBPWLES always 1 after exit LPM */
	/* LIDSWDIS : 0, PWRBPWLES is 1, if LID open and PWRBTN press */

	if (IS_MASK_SETS(ELPMSCSR,PWRBPES))
	{
		/* check LPM wake up by power button */
		SET_MASK(u8PowerSeq_Flag,eLPM_PWRBTN);	/* set up auto power on */
		ELPMSCSR = 0xE9;		/* write clear event status */
	}

#endif /* (EC_ELPM_SUPPORT) */
#if (PD_MUX_ERROR_HANDLING)
	/* Do MUX error handle each time of S4/S5. */
	Reset_Mux_Error_Handle_Flags();
#endif /* PD_MUX_ERROR_HANDLING */
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & RTK_PD))
	realtek_Oem_Pd_Init();
#endif
#ifdef MIRROR_CODE_SUPPORT
#if (PLATFORM_ID == INTEL_PLATFORM)
	/*
	 * The function will to access external SPI Flash (BIOS Flash)
	 * and check symbol "$_TS".
	 * When BIOS update not complete, the symbol not clear and EC need
	 * set BIOS TopSwap flag, and BIOS will go to next block
	 */
#if (SUPPORT_BIOS_ROM_32MB)

	if (Oem_ReadTopSwapSpi(0x01FE0000, 256))
#else
	if (Oem_ReadTopSwapSpi(0x00FE0000, 256))
#endif
	{
		SET_MASK(u8POWER_FLAG3,bios_topswap_en);
	}
	else
	{
		CLEAR_MASK(u8POWER_FLAG3,bios_topswap_en);
	}

#endif /* (PLATFORM_ID == INTEL_PLATFORM) */
#endif
#if (BAT_CHARGER_SUPPORT)
	u8BAT1_RSOC_L = 0;
	bRWSMBus(SmBat_Ch, SMbusRB, SmBat_Addr, C_RSOC,&u8BAT1_RSOC_L, 0);

	if ((u8BAT1_RSOC_L>10) && ((u8SHUTDOWN_CAUSE == SC_ECPWRSWTimeOut) || (u8SHUTDOWN_CAUSE == SC_ExtWatchDog_by_PWR_BTN)))
	{
		SET_MASK(u8BAT1_MISC,bat1_force_dischg);
		SET_MASK(u8BAT1_MISC,pcu_mode_enter);
		/* handle battery discharging */
		ProcessBatDischarging();
		ReloadLearnSetting();
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & TI_PD))

		if (System_Pd_type == TI_PD)
		{
			u8PD_Init_Timer = 20;
		}

#endif
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & RTK_PD))
		//realtek_Oem_Pd_Reset();
#endif
	}

#endif	/* (BAT_CHARGER_SUPPORT) */
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & RTK_PD))
	realtek_Oem_Pd_Init();
#endif
#if (TYPEC_PD_ROMLESS)
	u8PDMode_status = 0x11;
	CLEAR_MASK(u8PD_RomLess_Proc,PD_HasSPI);
	PD_GetPDFlashStatus(0);
#endif
#if (TYPEC_PD_SUPPORT)
	oem_pd_power_on_init();
#endif
#ifdef SUP_FN_AUTO
	SET_MASK(u8SYS_MISC1, fn_switch_auto + action_key_en);
#endif
#if (PMIC_FW_UPDATE_RICHTEK)

	// 1.Pressing 10 sec power button
	// 2.Flash EC ROM
	// 3.EC cold boot
	if ((u8SHUTDOWN_CAUSE == SC_ECPWRSWTimeOut)
			||(u8SHUTDOWN_CAUSE == SC_ExtWatchDog)
			||(u8SHUTDOWN_CAUSE == SC_ECColdBoot))
	{
#if (SMT_M1EC)	// it's need to check update.
		//REVCore_Update_Start = 1;
#else
		// Just read vcore version
		//REVCore_CheckVer = 1;
		SET_MASK(RTVCode_MISC1, REVCore_Update_Start);
#endif
	}

#endif	// RTVcore_FW_update
#ifdef SUP_PROT_NVDC
	PROT_NVDC_Timer = PROT_NVDC_Timer_Limit;
#endif
}

/*
 * Initialize EC exit follow mode (EC flash update)
 */
void InitECExitFollowMode(void)
{
	LoadECVerToRam();
}

/*
 * EC leaves follow mode or EC scatch ROM and jump to main function
 *  Note:
 *      1. Before jump to main function if want to keep EC setting [return(0x33);] is necessary.
 *      2. If you don't understand the use of Hook_ECRetunrMainFuncKeepCondition function,
 *          don't change anything.
 *      3. Always at bank0 (0x9000)
 */
BYTE Hook_ECRetunrMainFuncKeepCondition(void)
{
	if ((WinFlashMark == 0x33)|| (WinFlashMark==0xDD))
	{
		return (0x01);
	}
	else
	{
		return (0x00);
	}
}

/*
 * setting spi flash command paremater by spi rom id
 */
//void init_set_sharerom_cmd(UINT8 updatePLL)
//{
//    if(updatePLL == 0x01)
//    {
//		/*
//         * Flash memory size
//         * 0x3F 4M Bytes Share Rom
//         * 0x1F 2M Bytes Share Rom
//         * 0x0F 1M Bytes Share Rom
//         * 0x07 512K Bytes Share Rom
//         * 0x00 128KB Bytes Share Rom
//         */
//
//		/* 4MB Flash*/
//		u8FMSSR_Init = 0x3F;
//		u8SFDP_Init = 0x20;
//		u8FMSSR_Init = 0x00;
//
//		/* 32.3 MHZ PLL frequency */
//		u8PLL_Frequency=PLL_32M;
//
//		/* Fast read cycle */
//		u8SPI_Read_Mode=SPIReadMode_1;
//		//FMSSR = u8FMSSR_Init;
//    }
//}

/*
 * 1: Clear pcu_mode_enter and bat1_force_dischg flag
 * 0: Doesn't clear flag
 */
void ClearPCUVariables(BYTE state)
{
	UINT8 i;
	uACPI_EC_SMBus.SMB_PRTC = 0;    		/* EC SMB1 Protocol register */
	uACPI_EC_SMBus.SMB_STS = 0;     		/* EC SMB1 Status register */
	uACPI_EC_SMBus.SMB_ADDR = 0;    		/* EC SMB1 Address register */
	uACPI_EC_SMBus.SMB_CMD = 0;     		/* EC SMB1 Command register */

	for (i=0; i<32; i++)
	{
		uACPI_EC_SMBus.SMB_DATA[i] = 0;    /* EC SMB1 Data register array (32 bytes) */
	}

	uACPI_EC_SMBus.SMB_BCNT = 0;    		/* EC SMB1 Block Count register */
	uACPI_EC_SMBus.SMB_ALRA = 0x00;    	/* EC SMB1 Alarm Address register */
	uACPI_EC_SMBus.SMB_ALRD[0] = 0;   	/* EC SMB1 Alarm Data register 0 */
	uACPI_EC_SMBus.SMB_ALRD[1] = 0;

	if (state)
	{
		CLEAR_MASK(u8BAT1_MISC,pcu_mode_run);
		CLEAR_MASK(u8BAT1_MISC,bat1_force_dischg);
	}
}

/*
 * Function Name : SetDefaultVariables
 * Purpose : setup default variable when EC reset
 */
void SetDefaultVariables(void)
{
	/* PWR LED control */
	u16PWR_LED_Flash_Time = 0x0001;
	/* BAT LED control */
	u16BAT_LED_Flash_Time = 0x0001;

	if (!Read_LID())
	{
		SET_MASK(u8EVENT_STATUS,evt_lid);
	}

	/* LED Ship Mode control */
	u16BSHP_LED_Time = 0x0001;
}

/*
 * Reset OEM variables.
 */
void InitOemVariable(void)
{
	u8System_Pwr_State=SYSTEM_S5;
	u8SLEEP_TYPE = 5;
	/* set default learn value!! */
	u8Mfg_RSOC = 60;
	/* Delay 2sec for EC H.W. reset */
	SetDelayDoPowerSeqTime(2000);
	/* setting default value of oem variable */
	SetDefaultVariables();
	LoadECVerToRam();
	//CPU_Speed_Info = 0x70;
#if (PLATFORM_ID == AMD_PLATFORM)
	ApuSetPowerState(ps_init);
#else
#if (HP_GAMING_MODEL)
	u8DPLX = DPLX_NO_OGH_HPCC;
	u8DPLX_MIN = DPLX_NO_OGH_HPCC;
#else
	u8DPLX = DPLX_INITIAL;
	u8DPLX_MIN = DPLX_INITIAL;
#endif
	u8DPLX_MAX = DPLX_MAX_PSTATE;
#endif
	CLEAR_MASK(u8NV_DB20_Status,NV_DBDC_Otp);
#if (EC_USB_CHARGER)
	SET_MASK(u8SYS_MODEL, usb_charge_en);
#endif
	/* 8% Blinking Bat LED */
	u8BAT_LOW_CAP = HP_Low_battery_level;
	/* 6% Reserve cap Can NOT power on level */
	u8BAT_BOOT_CAP = HP_Reserve_battery_level;
	/* 3% S3 Bat Low Wake */
	u8BAT_S3WAKE_CAP = HP_Critical_battery_level;
	u8BAT1_OTP_S5_Time = 0;
	u8BAT1_OTP_On_Time = 0;
	u8BAT1_OTP_Off_Time = 0;
	u8MCPP_TimeOut_Time = 7;
#ifdef BBK_PROTECT_SUPPORT
	Get_BbkLockStatus();
#endif
	u8LDO_Off_Delay_Time = 60;
#if (EC_LPM_RTC_TIMER_SUPPORT)
	LPMRTC_TimerSet(LPMRTC_INIT);
#endif
#if ((LIGHTING_CONTROL) || (HP_4ZONE_ANIMATION_26C1))
	KBLedPowerInit();
#endif
#if (PLATFORM_ID == AMD_PLATFORM)
	u8CPU_TjMax = APU_TjMax;
#else
	u8CPU_TjMax = 0x00;
#endif
	u8SET_FAN1_PERCENT = 0xFF;
	u8SET_FAN2_PERCENT = 0xFF;
	u8SET_FAN1_PWM = 0xFF;
	u8SET_FAN2_PWM = 0xFF;
	/* default set Fan 1 Max RPM = 60 * 100 = 6000 */
	u8Fan1_Max_Speed = 60;
	/* default set Fan 2 Max RPM = 60 * 100 = 6000 */
	u8Fan2_Max_Speed = 60;
	ReloadBramSetting();
#ifdef WA_BIOS_WATCHDOG
	u8BIOS_WD_TIMES = 0;
#endif
	/* Default use thermistor trip to load to fan table */
	u8Thermal_Id = Use_Thermistor;
	InitThermalTable1();
	InitThermalTable2();
#ifdef AcDc_AutoMode
	u16AutoMode_OnTimer = 0;
	u16AutoMode_OffTimer = 0;
	//	SET_MASK(u8EVENT_PENDING,acdc_auto_mode_en);
	CLEAR_MASK(u8AutoMode_Status,acdc_auto_state);
#endif
#ifdef Lid_AutoMode
	u16AutoMode_OnTimer = 0;
	u16AutoMode_OffTimer = 0;
	//	SET_MASK(u8EVENT_PENDING,lid_auto_mode_en);
	CLEAR_MASK(u8AutoMode_Status,lid_auto_state);
#endif
#ifdef LOCK_PWRSW_DISCONNECT_MODE

	/* HP Commodity team request lock power button function until
	   battery exit disconnect mode 5sec
	*/
	if (u8SHUTDOWN_CAUSE == SC_ECColdBoot)
	{
		u16LOCK_PSW_TIMER = 300;
	}

#endif
}

/**
 * ****************************************************************************
 * Hook_ECExitFollowMode
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Hook_ECExitFollowMode(void)
{
}


/*
 * The function use detecting EC chip reset source for debug and store
 * EC shutdown code
 */
void CheckResetSource(void)
{
#if (EC_ROM_LOG_SHUTDOWN_CODE)
	DisableAllInterrupt();
	OEM_ShutDownCauseReadBack();
#endif
#ifdef HP_25C1_BATTERY_CHANGED
	GetBatteryChangedData();
#endif

	if (SPCTRL4Status&0x02)
	{
		/*
		 * EC reset source is power button timeout
		 */
#if (HP_PWRBTN_RESET_RTC)
		if (BRAM[HP_TWO_STEPS_RESET_TIMER_BRAM_ADDR] == BRAM_CLR_SIGNATURE)
		{
			ShutdownCauseFIFO(SC_ExtWatchDog_by_PWR_BTN);  /* setup shutdown case */
		}
		else
		{
			ShutdownCauseFIFO(SC_ECPWRSWTimeOut);	/* setup shutdown case */
		}

#else
		ShutdownCauseFIFO(SC_ECPWRSWTimeOut);   	/* setup shutdown case */
#endif
#if (HP_TWO_STEPS_RESET_TIMER)
		u8HP_2nd_Reset_Time_Flag = 0;
		SET_MASK(u8HP_2nd_Reset_Time_Flag,SECOND_RESET_TIMER_SET);
#endif
		return;
	}

	switch (RSTStatus&0x03)
	{
	case 0:
	case 1:	/* VSTBY Power Up Reset or Warm Reset */
		ShutdownCauseFIFO(SC_ECColdBoot);	/* setup shutdown case */
		break;

	case 2: /* Internal Watchdog Reset */
		ShutdownCauseFIFO(SC_IntWatchDog);  /* setup shutdown case */
		break;

	case 3:	/* External Watchdog Reset */
#if (HP_TWO_STEPS_RESET_TIMER)
		if (BRAM[HP_TWO_STEPS_RESET_TIMER_BRAM_ADDR] == BRAM_SET_SIGNATURE)
		{
			ShutdownCauseFIFO(SC_ExtWatchDog_by_PWR_BTN);  /* setup shutdown case */
			u8HP_2nd_Reset_Time_Flag = 0;
			SET_MASK(u8HP_2nd_Reset_Time_Flag,FIRST_RESET_TIMER_SET);
		}
		else
		{
			ShutdownCauseFIFO(SC_ExtWatchDog);	/* setup shutdown case */
		}

#else
		ShutdownCauseFIFO(SC_ExtWatchDog);		/* setup shutdown case */
#endif
		break;
	}

#if (HP_TWO_STEPS_RESET_TIMER)
	BRAM[HP_TWO_STEPS_RESET_TIMER_BRAM_ADDR]=BRAM_CLR_SIGNATURE;
#endif
}

#if (HP_PC_BEEPSOUND_SUPPORT)
/*
 * Initial PC Beep Frequency (PWM6)
 */
void Init_PC_Beep_Freq(void)
{
	C4CPRS = 0x40;				/* FBase = 9200K/200 = 46 KHZ */
	C4MCPRS = 0x00;				/* F[C4] = 46KHz/(64+1) = 718 HZ */
	PCFSR = 0x8E;				/* PCFS1 set to 9200KHZ */
	PCSSGH = 0x5A;				/* Select Channel 6 to F[C4] */
}
#endif

/*
 * Load shutdown code from RTC to SRAM
 */
void ReloadBramShutdownCode(void)
{
	BYTE i;

	for (i=0; i<8; i++)
	{
		RTC_Shutdown_Code[i]= BRAM0[SHUTDOWM_BASE+i];
	}
}

void ReloadBramSetting(void)
{
#if (EC_USB_CHARGER)
	UINT8 usbchg_en = BRAM0[BRAM_USBCHG_EN_IDX];

	switch (usbchg_en)
	{
	case 1:
		SET_MASK(u8SYS_MODEL, usb_charge_en);
		break;

	case 0:
		CLEAR_MASK(u8SYS_MODEL, usb_charge_en);
		break;

	default:
		/* default enable USB charging.	*/
		SET_MASK(u8SYS_MODEL, usb_charge_en);
		BRAM0[BRAM_USBCHG_EN_IDX]=0x01;
		break;
	}

#endif
}

void StoreBramSetting(void)
{
#if (EC_USB_CHARGER)

	if (IS_MASK_SET(u8SYS_MODEL, usb_charge_en))
	{
		BRAM0[BRAM_USBCHG_EN_IDX] = 0x01;
	}
	else
	{
		BRAM0[BRAM_USBCHG_EN_IDX] = 0x00;
	}

#endif
}

/*-----------------------------------------------------------------------------
 * End of OEM_INIT.C */
