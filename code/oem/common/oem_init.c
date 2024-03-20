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

const sBoardID Board_ID_TBL[]=
{
	/*  Lv,             		lo_limit,            		Hi_limit,
		u8Adapter_Id,       		u8GPU_ID,						PD_ID */
	{
		RPL_CPU_RTK_PD_DIS,		SELECT_BOARD_ID_LEVEL1_L, 	SELECT_BOARD_ID_LEVEL1_H,
		ADP_BARL_65W,				NV_N17S,					RTK_PD
	},  /* Level 1, Range: 3V ~ 2.8096V */
	{
		RPL_CPU_CC_LOGIC_DIS, 	SELECT_BOARD_ID_LEVEL2_L, 	SELECT_BOARD_ID_LEVEL2_H,
		ADP_BARL_65W,				NV_N18S, 					NONE_PD
	},  /* Level 2, Range: 2.8066V ~ 2.4756V */
	{
		RPL_CPU_RTK_PD_UMA,		SELECT_BOARD_ID_LEVEL3_L, 	SELECT_BOARD_ID_LEVEL3_H,
		ADP_BARL_65W,				UMA,						RTK_PD
	},  /* Level 3, Range: 2.4727V ~ 2.1445V */
	{
		RPL_CPU_CC_LOGIC_UMA,		SELECT_BOARD_ID_LEVEL4_L, 	SELECT_BOARD_ID_LEVEL4_H,
		ADP_BARL_65W,				UMA,						NONE_PD
	},  /* Level 4, Range: 2.1416V ~ 1.8164V */
	{
		ADLN_CPU_6W_CC_LOGIC_UMA,	SELECT_BOARD_ID_LEVEL5_L, 	SELECT_BOARD_ID_LEVEL5_H,
		ADP_BARL_45W,				UMA,						NONE_PD
	},  /* Level 5, Range: 1.8135V ~ 1.4854V */
	{
		ADLN_CPU_6W_RTK_PD_UMA,	SELECT_BOARD_ID_LEVEL6_L, 	SELECT_BOARD_ID_LEVEL6_H,
		ADP_BARL_45W,				UMA,						RTK_PD
	},  /* Level 6, Range: 1.4824V ~ 1.1572V */
	{
		ADLN_CPU_15W_CC_LOGIC_UMA,SELECT_BOARD_ID_LEVEL7_L, 	SELECT_BOARD_ID_LEVEL7_H,
		ADP_BARL_45W,				UMA,						NONE_PD
	},  /* Level 7, Range: 1.1543V ~ 0.8262V */
	{
		ADLN_CPU_15W_RTK_PD_UMA,	SELECT_BOARD_ID_LEVEL8_L, 	SELECT_BOARD_ID_LEVEL8_H,
		ADP_BARL_45W,				UMA,						RTK_PD
	},  /* Level 8, Range: 0.8232V ~ 0.4951V */
	{
		ADLN_CPU_15W_RTK_PD_UMA,  SELECT_BOARD_ID_LEVEL9_L, 	SELECT_BOARD_ID_LEVEL9_H,
		ADP_BARL_45W,				UMA,						RTK_PD
	},  /* Level 9, Range: 0.4922V ~ 0V */
};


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
	{ &SCLKTS_A, 	0x02        },      /* 0x02 = 100KHz ; 0x03 = 400KHz */
	{ &SCLKTS_B, 	0x02        },
	{ &SCLKTS_C, 	0x02        },
	{ &SCLKTS_D, 	0x02        },
	{ &HOCTL2_A, 	HOCTL2_SMHEN       },
	{ &HOCTL_A, 	0x03        },		/* INTREN + KILL */
	{ &HOCTL_A, 	0x01        },		/* INTREN */
	{ &HOSTA_A, 	0xFF        },		/* clear status of SMBUS# */

	{ &HOCTL2_B, 	HOCTL2_SMHEN       },
	{ &HOCTL_B, 	0x03        },
	{ &HOCTL_B, 	0x01        },
	{ &HOSTA_B, 	0xFF        },

	{ &HOCTL2_C, 	HOCTL2_SMHEN       },
	{ &HOCTL_C, 	0x03        },
	{ &HOCTL_C, 	0x01        },
	{ &HOSTA_C, 	0xFF        },

	{ &HOCTL2_D, 	HOCTL2_SMHEN       },
	{ &HOCTL_D, 	0x03        },
	{ &HOCTL_D, 	0x01        },
	{ &HOSTA_D, 	0xFF        },

};

/*
 * oem startUp routine
 */
void Oem_StartUp(void)
{
}

/*
 * The function of reading board ID in early boot
 */
void init_get_board_hwid(void)
{
	u8Board_Id = NULL_BOARDID;
#ifndef FORCE_BOARD
	UINT8 index,u8_pd_port;
#endif
	u8_pd_port = 0;
#ifdef FORCE_BOARD
	u8Board_Id = RPL_CPU_RTK_PD_UMA;
	u8Suitable_Adapter_Id = ADP_BARL_65W;
	u8GPU_TYPE = UMA;
	System_Pd_type = RTK_PD;
#else
	/* Init ADC2 and read ADC value */
	get_ADC_value(2, &ECWTemp0);
	GPCRI2 = ALT;
	u16Fix_Avg_ADC2 = ECWTemp0;

	for (index =0; index < (sizeof(Board_ID_TBL)/sizeof(sBoardID)); index++)
	{
		/* To set u8Board_Id if the ADC value has met */
		if (u16Fix_Avg_ADC2 >= Board_ID_TBL[index].u16Low_limit
				&& u16Fix_Avg_ADC2 <= Board_ID_TBL[index].u16High_limit)
		{
			u8Board_Id = Board_ID_TBL[index].u8Level;
			u8Suitable_Adapter_Id = Board_ID_TBL[index].u8Adapter_id;
			//u8Adapter_Id=u8Suitable_Adapter_Id;
			u8GPU_TYPE = Board_ID_TBL[index].u8Gpu_id;
			//u8GPU_ID = Board_ID_TBL[index].u8Gpu_id;
			System_Pd_type = Board_ID_TBL[index].u8Pd_id;
#if (TYPEC_PD_SUPPORT)
#if (DEVIE_INFO_GATHERING_SUPPORT)

			for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
			{
				uDevice_Info[0].PD_INFO[u8_pd_port].PDvendor = System_Pd_type;
			}

#endif
#endif
			break;
		}
	}

#endif
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & RTK_PD))

	if (System_Pd_type == RTK_PD)
	{
		TYPE_C_AOU_ON();
		S55V_ON();
	}

#endif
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
}

#ifdef UART_DEBUG
/*
 *
 */
void UartMsgEnterMain(void)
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
	PWRLED1_PWM();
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

	if (IS_MASK_SET(u8Power_Flag3,save_rom_flag))
	{
		Oem_SaveECRomLog();
		CLEAR_MASK(u8Power_Flag3,save_rom_flag);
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
	u8Sys_Usb_Mode = 0xFF;
#ifdef UART_DEBUG
	UartMsgInit();
	SET_MASK(u8Uart_Status,UartInitDone);
	UartMsgEnterMain();
#endif
#if (IT8300_SUPPORT)
	Init_IT8300_ID0();  		/* Slave Address 0010000(7Bit) */
	Init_IT8300_ID1();  		/* Slave Address 0010001(7Bit) */
#endif
#if (PMIC_FW_UPDATE)
	pmic_device_check();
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
	u16Ship_LED_Behavior = 0x8000;
#if (HP_BAT_SHIP_MODE_23C1)
	u8WMI_Ship_Storage_Status = 0x00;		/* 00h = Ship mode */
#else
	u8WMI_Ship_Storage_Status = 0x01;		/* 01h = Storage mode */
#endif

	if ((BRAM[57] != 'Q') || (BRAM[58] != 'C') || (BRAM[59] != 'I'))
	{
		ClearBRAM();
		BRAM[57] = 'Q'; 		/* 0x51 */
		BRAM[58] = 'C'; 		/* 0x43 */
		BRAM[59] = 'I'; 		/* 0x49 */
	}
	else
	{
#if (HP_PWRBTN_RESET_RTC)

		if (u8ShutDown_Cause == SC_ECPWRSWTimeOut)
		{
			if ((BRAM[HP_TWO_STEPS_RESET_TIMER_BRAM_ADDR]== BRAM_SET_SIGNATURE))
			{
				BRAM[HP_TWO_STEPS_RESET_TIMER_BRAM_ADDR] = BRAM_CLR_SIGNATURE;
				SET_MASK(u8HP_2nd_Reset_Time_Flag,SECOND_RESET_TIMER_SET);
			}
			else
			{
				BRAM[HP_TWO_STEPS_RESET_TIMER_BRAM_ADDR] = BRAM_SET_SIGNATURE;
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

	if (IS_MASK_VAL(ELPMSCSR,PWRBPES))
	{
		/* check LPM wake up by power button */
		SET_MASK(u8PowerSeq_Flag,eLPM_PWRBTN);	/* set up auto power on */
		ELPMSCSR = 0xE9;		/* write clear event status */
	}

#endif /* (EC_ELPM_SUPPORT) */
#if (AMD_MUX_ERROR_SUPPORT)
	/* Do error handle each time of S4/S5. */
	Reset_AMD_Error_Handle_Flags();
#endif /* AMD_MUX_ERROR_SUPPORT */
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
#ifdef BIOS_32M_SUPPORT

	if (Oem_ReadTopSwapSpi(0x01FE0000, 256))
#else
	if (Oem_ReadTopSwapSpi(0xFC0000, 256))
#endif
	{
		SET_MASK(u8Power_Flag3,bios_topswap_en);
	}
	else
	{
		CLEAR_MASK(u8Power_Flag3,bios_topswap_en);
	}

#endif /* (PLATFORM_ID == INTEL_PLATFORM) */
#endif
#if (BAT_CHARGER_SUPPORT)
	u8BAT1_RSOC_L = 0;
	bRWSMBus(SmBat_Ch, SMbusRB, SmBat_Addr, C_RSOC,&u8BAT1_RSOC_L, 0);

	if ((u8BAT1_RSOC_L>10) && (u8ShutDown_Cause == SC_ECPWRSWTimeOut))
	{
		SET_MASK(u8BAT1_Ctrl1,bat1_force_dischg);
		SET_MASK(u8BAT1_Ctrl1,pcu_mode_enter);
		/* handle battery discharging */
		ProcessBatDischarging();
		ReloadLearnSetting();
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & TI_PD))
		TiPDPowerOnInit();
#endif
	}

#endif	/* (BAT_CHARGER_SUPPORT) */
#if (TYPEC_PD_ROMLESS)
	u8PDMode_status = 0x11;
	CLEAR_MASK(u8PD_RomLess_Proc,PD_HasSPI);
	PD_GetPDFlashStatus(0);
#endif
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & IFX_PD))
	IfxPDPowerOnInit();
#endif
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & RTK_PD))
	RtkPDPowerOnInit();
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
		CLEAR_MASK(u8BAT1_Ctrl1,pcu_mode_run);
		CLEAR_MASK(u8BAT1_Ctrl1,bat1_force_dischg);
	}
}

/*
 * Function Name : SetDefaultVariables
 * Purpose : setup default variable when EC reset
 */
void SetDefaultVariables(void)
{
	/* PWR LED control */
	u16PwrLed_Flash_Time = 0x0001;
	/* BAT LED control */
	u16BatLed_Flash_Time = 0x0001;

	if (!Read_LID())
	{
		SET_MASK(u8Event_Status,evt_lid);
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
	u8Sleep_Type = 5;
	/* set default learn value!! */
	u8Mfg_RSOC = 60;
	/* Delay 2sec for EC H.W. reset */
	SetDelayDoPowerSeqTime(2000);
	/* setting default value of oem variable */
	SetDefaultVariables();
	LoadECVerToRam();
	//CPU_Speed_Info = 0x70;
	u8PowerState_Max = 0x06;
	u8PowerState_Now = 0;
	u8PowerState_Min = 0;
#if (PLATFORM_ID == AMD_PLATFORM)
	u8DPLX_BatOtp_Max = 5;
	u8DPLX_BatOtp_Now = 0;
	u8DPLX_BatOtp_Min = 0;
#if (HP_BLTE_BEHAVIOR)
	u8DPLX_BatLtOtp_Max = 0;
	u8DPLX_BatLtOtp_Now = 0;
	u8DPLX_BatLtOtp_Min = 0;
#endif
#endif
	CLEAR_MASK(u8NV_DB20_Status,NV_DBDC_Otp);
#if (EC_USB_CHARGER)
	SEI_MASK(u8Sys_Model,usb_charge_en);
#endif
	/* 8% Blinking Bat LED */
	u8BAT1_Low_Cap = HP_Low_battery_level;
	/* 6% Reserve cap Can NOT power on level */
	u8BAT1_Boot_Cap = HP_Reserve_battery_level;
	/* 3% S3 Bat Low Wake */
	u8BAT_S3Wake_Cap = HP_Critical_battery_level;
	u8BAT1_OTP_S5_Time = 0;
	u8BAT1_OTP_On_Time = 0;
	u8BAT1_OTP_Off_Time = 0;
	u8MCPP_TimeOut_Time = 5;
#ifdef BBK_PROTECT_SUPPORT
	Get_BbkLockStatus();
#endif
	u8LDO_Off_Delay_Time = 60;
#if (EC_LPM_RTC_TIMER_SUPPORT)
	LPMRTC_TimerSet(LPMRTC_INIT);
#endif
#if (PLATFORM_ID == AMD_PLATFORM)
	u8CPU_TjMax = 115;
#else
	u8CPU_TjMax = 100;
#endif
	u8Set_CPU_Fan_Percent = 0xFF;
	u8Set_GPU_Fan_Percent = 0xFF;
	/* default set Fan 1 Max RPM = 60 * 100 = 6000 */
	u8Fan1_Tbl_Max = 60;
	/* default set Fan 2 Max RPM = 60 * 100 = 6000 */
	u8Fan2_Tbl_Max = 60;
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
	//move to before main_service
	//#if (EC_ROM_LOG_SHUTDOWN_CODE)
	//	DisableAllInterrupt();
	//	OEM_ShutDownCauseReadBack();
	//#endif
	if (SPCTRL4Status&0x02)
	{
		/*
		 * EC reset source is power button timeout
		 */
		ShutdownCauseFIFO(SC_ECPWRSWTimeOut);   	/* setup shutdown case */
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



/*-----------------------------------------------------------------------------
 * End of OEM_INIT.C */
