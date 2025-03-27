/*
 * TITLE: OEM_IRQ.C - interrupt service function code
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
#define DEBUG_EC_IRQ		FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_IRQ)
	#define ECIRQ_RamDebug(x)	RamDebug(x)
#else
	#define ECIRQ_RamDebug(x)   {}
#endif


//SOURCE  ,WUI_bit,    WUEMRn, WUESRn, WUENRn,     Int_bit    , IERn, ISRn	 //  SOURCE

//WU10,     BIT0,      WUEMR1, WUESR1, WUENR1      ,Int_WKINTAD, IER0, ISR0 //  PS2CLK0     INT5
//WU11,     BIT1,      WUEMR1, WUESR1, WUENR1      ,Int_WKINTAD, IER0, ISR0 //  PS2DAT0     INT5
//WU12,     BIT2,      WUEMR1, WUESR1, WUENR1      ,Int_WKINTAD, IER0, ISR0 //  Reserved    None
//WU13,     BIT3,      WUEMR1, WUESR1, WUENR1      ,Int_WKINTAD, IER0, ISR0 //  Reserved    None
//WU14,     BIT4,      WUEMR1, WUESR1, WUENR1      ,Int_WKINTAD, IER0, ISR0 //  Reserved    None
//WU15,     BIT5,      WUEMR1, WUESR1, WUENR1      ,Int_WKINTAD, IER0, ISR0 //  Reserved    None
//WU16,     BIT6,      WUEMR1, WUESR1, WUENR1      ,Int_WKINTAD, IER0, ISR0 //  Reserved    None
//WU17,     BIT7,      WUEMR1, WUESR1, WUENR1      ,Int_WKINTAD, IER0, ISR0 //  Reserved    None

//WU20,     BIT0,      WUEMR2, WUESR2, Reserved    ,Int_WKO20  , IER0, ISR0 //  WUI0_GPD0   INT1
//WU21,     BIT1,      WUEMR2, WUESR2, Reserved    ,Int_WKO21  , IER3, ISR3 //  WUI1_GPD1   INT31
//WU22,     BIT2,      WUEMR2, WUESR2, Reserved    ,Int_WKO22  , IER2, ISR2 //  WUI2_GPC4   INT21
//WU23,     BIT3,      WUEMR2, WUESR2, Reserved    ,Int_WKO23  , IER0, ISR0 //  WUI3_GPC6   INT6
//WU24,     BIT4,      WUEMR2, WUESR2, Reserved    ,Int_WKO24  , IER2, ISR2 //  WUI4_GPD2   INT17
//WU25,     BIT5,      WUEMR2, WUESR2, Reserved    ,Int_WKO25  , IER1, ISR1 //  PWRSW_GPB3  INT14
//WU26,     BIT6,      WUEMR2, WUESR2, Reserved    ,Int_WKO26  , IER1, ISR1 //  SWUC Wake   INT12
//WU27,     BIT7,                                                           //  Reserved    None

//WU30,     BIT0,      WUEMR3, WUESR3, WUENR3      ,Int_WKINTC , IER1, ISR1 //  KSI[0]      INT13
//WU31,     BIT1,      WUEMR3, WUESR3, WUENR3      ,Int_WKINTC , IER1, ISR1 //  KSI[1]      INT13
//WU32,     BIT2,      WUEMR3, WUESR3, WUENR3      ,Int_WKINTC , IER1, ISR1 //  KSI[2]      INT13
//WU33,     BIT3,      WUEMR3, WUESR3, WUENR3      ,Int_WKINTC , IER1, ISR1 //  KSI[3]      INT13
//WU34,     BIT4,      WUEMR3, WUESR3, WUENR3      ,Int_WKINTC , IER1, ISR1 //  KSI[4]      INT13
//WU35,     BIT5,      WUEMR3, WUESR3, WUENR3      ,Int_WKINTC , IER1, ISR1 //  KSI[5]      INT13
//WU36,     BIT6,      WUEMR3, WUESR3, WUENR3      ,Int_WKINTC , IER1, ISR1 //  KSI[6]      INT13
//WU37,     BIT7,      WUEMR3, WUESR3, WUENR3      ,Int_WKINTC , IER1, ISR1 //  KSI[7]      INT13

//WU40,     BIT0,      WUEMR4, WUESR4, WUENR4      ,Int_WKINTAD ,IER0, ISR0 //  WUI5_GPE5   INT5 & INT163
//WU41,     BIT1,      WUEMR4, WUESR4, WUENR4      ,Int_WKINTAD ,IER0, ISR0 //  CRX0/CRX1   INT5
//WU42,     BIT2,      WUEMR4, WUESR4, WUENR4      ,Int_WKINTAD ,IER0, ISR0 //  LPC Access  INT5
//WU43,     BIT3,      WUEMR4, WUESR4, WUENR4      ,Int_WKINTAD ,IER0, ISR0 //  SMDAT0      INT5
//WU44,     BIT4,      WUEMR4, WUESR4, WUENR4      ,Int_WKINTAD ,IER0, ISR0 //  SMDAT1      INT5
//WU45,     BIT5,      WUEMR4, WUESR4, WUENR4      ,Int_WKINTAD ,IER0, ISR0 //  WUI6_GPE6   INT5 & INT166
//WU46,     BIT6,      WUEMR4, WUESR4, WUENR4      ,Int_WKINTAD ,IER0, ISR0 //  WUI7_GPE7   INT5 & INT168
//WU47,     BIT7,      WUEMR4, WUESR4, WUENR4      ,Int_WKINTAD ,IER0, ISR0 //  SMDAT2      INT5

//WU50,     BIT0,                                                           //  Reserved    None
//WU51,     BIT1,                                                           //  Reserved    None
//WU52,     BIT2,                                                           //  Reserved    None
//WU53,     BIT3,                                                           //  Reserved    None
//WU54,     BIT4,                                                           //  Reserved    None
//WU55,     BIT5,                                                           //  Reserved    None
//WU56,     BIT6,                                                           //  Reserved    None
//WU57,     BIT7,                                                           //  Reserved    None

//WU60,     BIT0,      WUEMR6, WUESR6, Reserved    ,Int_WKO60   ,IER6, ISR6 //  WUI16_GPH0  INT48
//WU61,     BIT1,      WUEMR6, WUESR6, Reserved    ,Int_WKO61   ,IER6, ISR6 //  WUI17_GPH1  INT49
//WU62,     BIT2,      WUEMR6, WUESR6, Reserved    ,Int_WKO62   ,IER6, ISR6 //  WUI18_GPH2  INT50
//WU63,     BIT3,      WUEMR6, WUESR6, Reserved    ,Int_WKO63   ,IER6, ISR6 //  WUI19_GPH3  INT51
//WU64,     BIT4,      WUEMR6, WUESR6, Reserved    ,Int_WKO64   ,IER6, ISR6 //  WUI20_GPF4  INT52
//WU65,     BIT5,      WUEMR6, WUESR6, Reserved    ,Int_WKO65   ,IER6, ISR6 //  WUI21_GPF5  INT53
//WU66,     BIT6,      WUEMR6, WUESR6, Reserved    ,Int_WKO66   ,IER6, ISR6 //  WUI22_GPF6  INT54
//WU67,     BIT7,      WUEMR6, WUESR6, Reserved    ,Int_WKO67   ,IER6, ISR6 //  WUI23_GPF7  INT55

//WU70,     BIT0,      WUEMR7, WUESR7, Reserved    ,Int_WKO70   ,IER9, ISR9 //  WUI24_GPE0  INT72
//WU71,     BIT1,      WUEMR7, WUESR7, Reserved    ,Int_WKO71   ,IER9, ISR9 //  WUI25_GPE1  INT73
//WU72,     BIT2,      WUEMR7, WUESR7, Reserved    ,Int_WKO72   ,IER9, ISR9 //  WUI26_GPE2  INT74
//WU73,     BIT3,      WUEMR7, WUESR7, Reserved    ,Int_WKO73   ,IER9, ISR9 //  WUI27_GPE3  INT75
//WU74,     BIT4,      WUEMR7, WUESR7, Reserved    ,Int_WKO74   ,IER9, ISR9 //  WUI28_GPI4  INT76
//WU75,     BIT5,      WUEMR7, WUESR7, Reserved    ,Int_WKO75   ,IER9, ISR9 //  WUI29_GPI5  INT77
//WU76,     BIT6,      WUEMR7, WUESR7, Reserved    ,Int_WKO76   ,IER9, ISR9 //  WUI30_GPI6  INT78
//WU77,     BIT7,      WUEMR7, WUESR7, Reserved    ,Int_WKO77   ,IER9, ISR9 //  WUI31_GPI7  INT79

//WU80,     BIT0,      WUEMR8, WUESR8, Reserved    ,Int_WKO80   ,IER11,ISR11//  WUI32_GPA3  INT88
//WU81,     BIT1,      WUEMR8, WUESR8, Reserved    ,Int_WKO81   ,IER11,ISR11//  WUI33_GPA4  INT89
//WU82,     BIT2,      WUEMR8, WUESR8, Reserved    ,Int_WKO82   ,IER11,ISR11//  WUI34_GPA5  INT90
//WU83,     BIT3,      WUEMR8, WUESR8, Reserved    ,Int_WKO83   ,IER11,ISR11//  WUI35_GPA6  INT91
//WU84,     BIT4,      WUEMR8, WUESR8, Reserved    ,Int_WKO84   ,IER11,ISR11//  WUI36_GPB2  INT92
//WU85,     BIT5,      WUEMR8, WUESR8, Reserved    ,Int_WKO85   ,IER11,ISR11//  WUI37_GPC0  INT93
//WU86,     BIT6,      WUEMR8, WUESR8, Reserved    ,Int_WKO86   ,IER11,ISR11//  WUI38_GPC7  INT94
//WU87,     BIT7,      WUEMR8, WUESR8, Reserved    ,Int_WKO87   ,IER11,ISR11//  WUI39_GPD7  INT95

//WU88,     BIT0,      WUEMR9, WUESR9, Reserved    ,Int_WKO88   ,IER10,ISR10//  WUI40_GPH4 INT85
//WU89,     BIT1,      WUEMR9, WUESR9, Reserved    ,Int_WKO89   ,IER10,ISR10//  WUI41_GPH5 INT86
//WU90,     BIT2,      WUEMR9, WUESR9, Reserved    ,Int_WKO90   ,IER10,ISR10//  WUI42_GPH6 INT87
//WU91,     BIT3,      WUEMR9, WUESR9, Reserved    ,Int_WKO91   ,IER12,ISR12//  WUI43_GPA0 INT96
//WU92,     BIT4,      WUEMR9, WUESR9, Reserved    ,Int_WKO92   ,IER12,ISR12//  WUI44_GPA1 INT97
//WU93,     BIT5,      WUEMR9, WUESR9, Reserved    ,Int_WKO93   ,IER12,ISR12//  WUI45_GPA2 INT98
//WU94,     BIT6,                                                           //  Reserved   None
//WU95,     BIT7,      WUEMR9, WUESR9, Reserved    ,Int_WKO95   ,IER12,ISR12//  WUI47_GPC2 INT100

//WU96 ,    BIT0,      WUEMR10,WUESR10,Reserved    ,Int_WKO96   ,IER12,ISR12//  WUI48_GPF0  INT101
//WU97 ,    BIT1,      WUEMR10,WUESR10,Reserved    ,Int_WKO97   ,IER12,ISR12//  WUI49_GPF1  INT102
//WU98 ,    BIT2,      WUEMR10,WUESR10,Reserved    ,Int_WKO98   ,IER12,ISR12//  WUI50_GPF2  INT103
//WU99 ,    BIT3,      WUEMR10,WUESR10,Reserved    ,Int_WKO99   ,IER13,ISR13//  WUI51_GPF3  INT104
//WU100,    BIT4,      WUEMR10,WUESR10,Reserved    ,Int_WKO100  ,IER13,ISR13//  WUI52_GPA7  INT105
//WU101,    BIT5,      WUEMR10,WUESR10,Reserved    ,Int_WKO101  ,IER13,ISR13//  WUI53_GPB0  INT106
//WU102,    BIT6,      WUEMR10,WUESR10,Reserved    ,Int_WKO102  ,IER13,ISR13//  WUI54_GPB1  INT107
//WU103,    BIT7,      WUEMR10,WUESR10,Reserved    ,Int_WKO103  ,IER13,ISR13//  WUI55_GPB3  INT108


//WU104,    BIT0,      WUEMR11,WUESR11,Reserved    ,Int_WKO104, IER13, ISR13//  WUI56_GPB5  INT109
//WU105,    BIT1,      WUEMR11,WUESR11,Reserved    ,Int_WKO105, IER13, ISR13//  WUI57_GPB6  INT110
//WU106,    BIT2,                                                           //  Reserved    None
//WU107,    BIT3,      WUEMR11,WUESR11,Reserved    ,Int_WKO107, IER14, ISR14//  WUI59_GPC1  INT112
//WU108,    BIT4,      WUEMR11,WUESR11,Reserved    ,Int_WKO108, IER14, ISR14//  WUI60_GPC3  INT113
//WU109,    BIT5,      WUEMR11,WUESR11,Reserved    ,Int_WKO109, IER14, ISR14//  WUI61_GPC5  INT114
//WU110,    BIT6,      WUEMR11,WUESR11,Reserved    ,Int_WKO110, IER14, ISR14//  WUI62_GPD3  INT115
//WU111,    BIT7,      WUEMR11,WUESR11,Reserved    ,Int_WKO111, IER14, ISR14//  WUI63_GPD4  INT116

//WU112,    BIT0,      WUEMR12,WUESR12,Reserved    ,Int_WKO112, IER14, ISR14//  WUI64_GPD5  INT117
//WU113,    BIT1,      WUEMR12,WUESR12,Reserved    ,Int_WKO113, IER14, ISR14//  WUI65_GPD6  INT118
//WU114,    BIT2,      WUEMR12,WUESR12,Reserved    ,Int_WKO114, IER14, ISR14//  WUI66_GPE4  INT119
//WU115,    BIT3,      WUEMR12,WUESR12,Reserved    ,Int_WKO115, IER15, ISR15//  WUI67_GPG0  INT120
//WU116,    BIT4,      WUEMR12,WUESR12,Reserved    ,Int_WKO116, IER15, ISR15//  WUI68_GPG1  INT121
//WU117,    BIT5,      WUEMR12,WUESR12,Reserved    ,Int_WKO117, IER15, ISR15//  WUI69_GPG2  INT122
//WU118,    BIT6,      WUEMR12,WUESR12,Reserved    ,Int_WKO118, IER15, ISR15//  WUI70_GPG6  INT123
//WU119,    BIT7,      WUEMR12,WUESR12,Reserved    ,Int_WKO119, IER15, ISR15//  WUI71_GPI0  INT124

//WU120,    BIT0,      WUEMR13,WUESR13,Reserved    ,Int_WKO120, IER15, ISR15//  WUI72_GPI1  INT125
//WU121,    BIT1,      WUEMR13,WUESR13,Reserved    ,Int_WKO121, IER15, ISR15//  WUI73_GPI2  INT126
//WU122,    BIT2,      WUEMR13,WUESR13,Reserved    ,Int_WKO122, IER15, ISR15//  WUI74_GPI3  INT127
//WU123,    BIT3,                                                           //  Reserved    None
//WU124,    BIT4,                                                           //  Reserved    None
//WU125,    BIT5,                                                           //  Reserved    None
//WU126,    BIT6,                                                           //  Reserved    None
//WU127,    BIT7,      WUEMR13,WUESR13,Reserved    ,Int_WKO127, IER18, ISR18//  WUI79_GPH7  INT148

//WU128,    BIT0,      WUEMR14,WUESR14,Reserved    ,Int_WKO128, IER16, ISR16//  WUI80_GPJ0  INT128
//WU129,    BIT1,      WUEMR14,WUESR14,Reserved    ,Int_WKO129, IER16, ISR16//  WUI81_GPJ1  INT129
//WU130,    BIT2,                                                           //  Reserved    None
//WU131,    BIT3,      WUEMR14,WUESR14,Reserved    ,Int_WKO131, IER16, ISR16//  WUI83_GPJ3  INT131
//WU132,    BIT4,      WUEMR14,WUESR14,Reserved    ,Int_WKO132, IER16, ISR16//  WUI84_GPJ4  INT132
//WU133,    BIT5,      WUEMR14,WUESR14,Reserved    ,Int_WKO133, IER16, ISR16//  WUI85_GPJ5  INT133
//WU134,    BIT6,      WUEMR14,WUESR14,Reserved    ,Int_WKO134, IER16, ISR16//  WUI86_GPJ6  INT134
//WU135,    BIT7,      WUEMR14,WUESR14,Reserved    ,Int_WKO135, IER16, ISR16//  WUI87_GPJ7  INT135




/*
 * The function of enable wakeup from battery plug-in/out
 */
//WU22,     BIT2,      WUEMR2, WUESR2, Reserved    ,Int_WKO22  , IER2, ISR2 //  WUI2_GPC4   INT21
void EnableBatteryWakeEvent(void)
{
	if (GetBat1Status())
	{
		CLEAR_MASK(WUEMR2, BIT2);	/* Rising-edge trigger for WU_22 */
	}
	else
	{
		SET_MASK(WUEMR2, BIT2);		/* Falling-edge trigger for WU_22 */
	}

	WUESR2 = BIT2;					/* Write clear for WU_22 */
	ISR2 = Int_WKO22;				/* Write to clear for INT_21 */
	SET_MASK(IER2, Int_WKO22);		/* Enable INT_21interrupt */
}

/*
 * The function of disable wakeup from battery plug-in/out
 */
void DisableBatteryWakeEvent(void)
{
	CLEAR_MASK(IER2, Int_WKO22);	/* Disable INT_21 interrupt */
	ISR2 = Int_WKO22;				/* Write to clear for INT_21 */
	//CLEAR_MASK(WUENR2, BIT2);		/* Disable WU_22 wakeup event */
	WUESR2 = BIT2;					/* Write clear for WU_22 */
}

/*
 * The function of eanble wakeup from SLP_SUS
 */

/*
 * The function of enable wake from internal keyboard
 */
void EnableIKBWakeEvent(void)
{
	KSOL = 0x00;
	KSOH1 = 0x00;

	if (ExtendMatrix)
	{
#if (KSO1617_FORCE_GPIO)
		KSO16CtrlReg = OUTPUT;
		GPOKSO16L;
		KSO17CtrlReg = OUTPUT;
		GPOKSO17L;
#else
		KSOH2 = 0x00;
#if (GPO_EXT_MATRIX)
		Hook_SetGPIOScanPinL();
#endif
#endif
	}

	WUEMR3 = 0xFF;                  /* KSI0 ~ KSI7 falling edge */
	WUESR3 = 0xFF;                  /* Clear WU20 ~ WU27 wakeup status */
	WUENR3 = 0xFF;                  /* Enable WU20 ~ WU27 */
	ISR1 = Int_WKINTC;              /* Clear INT13 interrupt flag */
	SET_MASK(IER1, Int_WKINTC);     /* Enable INT13 */
}

/*
 * The function of disable wake from internal keyboard
 */
void DisableIKBWakeEvent(void)
{
	if (ExtendMatrix)
	{
#if (KSO1617_FORCE_GPIO)
		KSO16CtrlReg = ALT;
		KSO17CtrlReg = ALT;
#endif
	}

	WUENR3 = 0x00;              	/* Disable WU20 ~ WU27 (KSI0 ~ KSI7) */
	WUESR3 = 0xFF;                  /* Clear WU20 ~ WU27 wakeup status */
	CLEAR_MASK(IER1, Int_WKINTC);   /* Disable INT13 */
	ISR1 = Int_WKINTC;              /* Write to clear INT13 */
}

/*
 * The function of enable wake from internal touchpad
 */
//WU10,     BIT0,      WUEMR1, WUESR1, WUENR1      ,Int_WKINTAD, IER0, ISR0 //  PS2CLK0     INT5
//WU11,     BIT1,      WUEMR1, WUESR1, WUENR1      ,Int_WKINTAD, IER0, ISR0 //  PS2DAT0     INT5
void EnableITPDWakeEvent(void)
{
	/* PS2 Interface */
	if (IS_MASK_SET(AuxFlags[0], DEVICE_IS_ATTACHED))   /* PS2-0 */
	{
		SET_MASK(WUEMR1, BIT1);     /* PS2DAT0 */
		WUESR1 = BIT1;              /* Clear WU10 wakeup status */
		SET_MASK(WUENR1, BIT1);     /* Enable WU10 */
	}

	ISR0 = Int_WKINTAD;             /* Clear INT5 interrupt flag */
	SET_MASK(IER0, Int_WKINTAD);    /* Enable INT5 */
}

/*
 * The function of disable wake from internal touchpad
 */
void DisableITPDWakeEvent(void)
{
	CLEAR_MASK(WUENR1, BIT1);
	WUESR1 = BIT1;           		/* Clear PS2 wakeup status */
	CLEAR_MASK(IER0, Int_WKINTAD);  /* Disable INT5 */
	ISR0 = Int_WKINTAD;             /* Clear INT5 interrupt flag */
}


#if (HP_X360_MODEL)
//WU102,    BIT6,      WUEMR10,WUESR10,Reserved   , Int_WKO102,  IER13,ISR13//  WUI54_GPB1  INT107
void Enable_WakeFromDisableKB(void)
{
	WUESR10 = BIT6;            		/* Write clear for WU102 */

	if (Read_DISABLEKB())
	{
		CLEAR_MASK(WUEMR10, BIT6);  /* wake-up Rising-edge WU102   */
	}
	else
	{
		SET_MASK(WUEMR10, BIT6);    /* wake-up Falling-edge WU102   */
	}

	ISR13 = Int_WKO102;
	SET_MASK(IER13, Int_WKO102);
}

/*
 *
 */
void Disable_WakeFromDisableKB(void)
{
	CLEAR_MASK(IER13, Int_WKO102);
	ISR13 = Int_WKO102;
	WUESR10 = BIT6;
}
#endif

/*
 * The function of enable wake from SLP_S3#
 */
//WU73,     BIT3,      WUEMR7, WUESR7, Reserved   , Int_WKO73   ,IER9, ISR9 //  WUI27_GPE3  INT75
void EnableSLP_S3WakeEvent(void)
{
#if ((!ESPI_INTERFACE_SUPPORT) || (PLATFORM_ID == AMD_PLATFORM))
	WUESR7 = BIT3;

	if (Read_SUSB())
	{
		SET_MASK(WUEMR7, BIT3);    /* wake-up Falling-edge WU73 for SUSB */
	}
	else
	{
		CLEAR_MASK(WUEMR7, BIT3);  /* wake-up Rising-edge WU73 for SUSB */
	}

	ISR9 = Int_WKO73;
	SET_MASK(IER9, Int_WKO73);
#endif
}

/*
 * The function of disable wake from SLP_S3#
 */
void DisableSLP_S3WakeEvent(void)
{
#if ((!ESPI_INTERFACE_SUPPORT) || (PLATFORM_ID == AMD_PLATFORM))
	CLEAR_MASK(IER9, Int_WKO73);
	ISR9 = Int_WKO73;
	WUESR7 = BIT3;
#endif
}

/*
 * The function of enable wake from SLP_S4#
 */
//WU20,     BIT0,      WUEMR2, WUESR2, Reserved    ,Int_WKO20  , IER0, ISR0 //  WUI0_GPD0   INT1
void EnableSLP_S4WakeEvent(void)
{
#if ((!ESPI_INTERFACE_SUPPORT) || (PLATFORM_ID == AMD_PLATFORM))
	WUESR2 = BIT0;

	if (Read_SUSC())
	{
		SET_MASK(WUEMR2, BIT0);     /* wake-up Falling-edge WU20 for SUSC */
	}
	else
	{
		CLEAR_MASK(WUEMR2, BIT0);   /* wake-up Rising-edge WU20 for SUSC */
	}

	ISR0 = Int_WKO20;
	SET_MASK(IER0, Int_WKO20);
#endif
}

/*
 * The function of disable wake from SLP_S4#
 */
void DisableSLP_S4WakeEvent(void)
{
#if ((!ESPI_INTERFACE_SUPPORT) || (PLATFORM_ID == AMD_PLATFORM))
	CLEAR_MASK(IER0, Int_WKO20);
	ISR0 = Int_WKO20;
	WUESR2 = BIT0;
#endif
}

/*
 * The function of enable wake from HWPG
 */
//WU86,     BIT6,      WUEMR8, WUESR8, Reserved    ,Int_WKO86   ,IER11,ISR11//  WUI38_GPC7  INT94
void EnableHWPGWakeEvent(void)
{
	WUESR8 = BIT6;

	if (Read_HWPG())
	{
		SET_MASK(WUEMR8, BIT6);     /* wake-up Falling-edge WU86 for HWPG */
	}
	else
	{
		CLEAR_MASK(WUEMR8, BIT6);   /* wake-up Rising-edge WU86 for HWPG */
	}

	ISR11 = Int_WKO86;
	SET_MASK(IER11, Int_WKO86);
}

/*
 * The function of disable wake from HWPG
 */
void DisableHWPGWakeEvent(void)
{
	CLEAR_MASK(IER11, Int_WKO86);
	ISR11 = Int_WKO86;
	WUESR8 = BIT6;
}


#if (TYPEC_PD_SUPPORT)
/*
 * The function of enable wake from PD1 Alert
 */
//WU71,     BIT1,      WUEMR7, WUESR7, Reserved    ,Int_WKO71   ,IER9, ISR9 //  WUI25_GPE1  INT73
void EnablePD1AlertWakeEvent(void)
{
	WUESR7 = BIT1;
	SET_MASK(WUEMR7, BIT1);    		/* wake-up Falling-edge WU71 */
	ISR9 = Int_WKO71;
	SET_MASK(IER9, Int_WKO71);
}

/*
 * The function of disable wake from PD1 Alert
 */
void DisablePD1AlertWakeEvent(void)
{
	CLEAR_MASK(IER9, Int_WKO71);
	ISR9 = Int_WKO71;
	WUESR7 = BIT1;
}

#endif

/*
 * The function of enable wake from Power Button
 */
//WU25,     BIT5,      WUEMR2, WUESR2, Reserved    ,Int_WKO25  , IER1, ISR1 //  PWRSW_GPB3  INT14
void EnablePowerButtonWakeEvent(void)
{
	WUESR2 = BIT5;
	SET_MASK(WUEMR2, BIT5);    		/* wake-up Falling-edge WU25 */
	ISR1 = Int_WKO25;
	SET_MASK(IER1, Int_WKO25);
}

/*
 * The function of disable wake from Power Button
 */
void DisablePowerButtonWakeEvent(void)
{
	CLEAR_MASK(IER1, Int_WKO25);
	ISR1 = Int_WKO25;
	WUESR2 = BIT5;
}

/*
 * The function of enable wake from ACIN
 */
//WU114,    BIT2,      WUEMR12,WUESR12,Reserved   , Int_WKO114, IER14, ISR14//  WUI66_GPE4  INT119
void EnableACINWakeEvent(void)
{
	WUESR12 = BIT2;

	if (Read_ACIN())
	{
		SET_MASK(WUEMR12, BIT2);    /* wake-up Falling-edge WU114 */
	}
	else
	{
		CLEAR_MASK(WUEMR12, BIT2);  /* wake-up Falling-edge WU114 */
	}

	ISR14 = Int_WKO114;
	SET_MASK(IER14, Int_WKO114);
}

/*
 * The function of disable wake from ACIN
 */
void DisableACINWakeEvent(void)
{
	CLEAR_MASK(IER14, Int_WKO114);
	ISR14 = Int_WKO114;
	WUESR12 = BIT2;
}

/*
 * The function of enable wake from ADP_IN
 */
//WU104,	BIT0,	   WUEMR11,WUESR11,Reserved    ,Int_WKO104, IER13, ISR13//	WUI56_GPB5	INT109
void EnableADPINWakeEvent(void)		// OK
{
	WUESR11 = BIT0;

	if (Read_Barrel_In())
	{
		SET_MASK(WUEMR11, BIT0);    /* wake-up Falling-edge WU104 */
	}
	else
	{
		CLEAR_MASK(WUEMR11, BIT0);  /* wake-up Falling-edge WU104 */
	}

	ISR13 = Int_WKO104;
	SET_MASK(IER13, Int_WKO104);
}

/*
 * The function of disable wake from ADP_IN
 */
void DisableADPINWakeEvent(void)
{
	CLEAR_MASK(IER13, Int_WKO104);
	ISR13 = Int_WKO104;
	WUESR11 = BIT0;
}

/*
 * The function of enable wake from Lid open/close
 */
//WU102,    BIT6,      WUEMR10,WUESR10,Reserved   , Int_WKO102,  IER13,ISR13//  WUI54_GPB1  INT107
void EnableLidWakeEvent(void)
{
	WUESR10 = BIT6;

	if (Read_LID())
	{
		CLEAR_MASK(WUEMR10, BIT6); 	/* 0 :  wake-up Rising-edge */
	}
	else
	{
		SET_MASK(WUEMR10, BIT6);    /* 1 :  wake-up Falling-edge */
	}

	ISR13 = Int_WKO102;
	SET_MASK(IER13, Int_WKO102);
}

/*
 * The function of disable wake from Lid open/close
 */
void DisableLidWakeEvent(void)
{
	CLEAR_MASK(IER13, Int_WKO102);
	ISR13 = Int_WKO102;
	WUESR10 = BIT6;
}


/*
 * The function of enable wake from Touchpad Interrupt
 */
//WU88,     BIT0,      WUEMR9, WUESR9, Reserved   , Int_WKO88   ,IER10,ISR10//  WUI40_GPH4 INT85
void EnableITPIntWakeEvent(void)
{
	u8TP_WAKE_STATUS = 0;
	WUESR9 = BIT0;
	SET_MASK(WUEMR9, BIT0);    	/* 1 :  wake-up Falling-edge */
	ISR10 = Int_WKO88;
	SET_MASK(IER10, Int_WKO88);
}

/*
 * The function of disable wake from Touchpad Interrupt
 */
void DisableITPIntWakeEvent(void)
{
	CLEAR_MASK(IER10, Int_WKO88);
	ISR10 = Int_WKO88;
	WUESR9 = BIT0;
}

/*
 *
 */
void Monitor_S3_WakeSource(void)
{
#if (TouchPad_only)
#if (EC_S3_ITPD_WAKE_SUPPORT)

	if (SystemIsS3)
	{
		if (IS_MASK_CLEAR(u8EVENT_STATUS, evt_lid) && IS_MASK_SET(u8EC_PSW, ec_tpd_wake))
		{
			/* LID open */
			if (!u8TP_WAKE_STATUS2)
			{
				if (u8TP_WAKE_STATUS)
				{
					u8TP_WAKE_STATUS2 = 1;
					u8TP_WAKE_STATUS = 0;
					SET_MASK(u8SYS_WAKE_SOURCE, tpd_wake);
#ifdef AMD_MODERN_STANDBY_S3
					WakeUpReasonFIFO(u8SYS_WAKE_SOURCE);
					PulseSBPowerButton(T_MS_WAKE_AMD);
#else
					PulseSBPowerButton(T_MS_WAKE);
#endif
				}
				else if (READ_TP_INT())
				{
					u8TP_WAKE_STATUS2 = 2;
					u8TP_WAKE_STATUS = 0;
					SET_MASK(u8SYS_WAKE_SOURCE, tpd_wake);
#ifdef AMD_MODERN_STANDBY_S3
					WakeUpReasonFIFO(u8SYS_WAKE_SOURCE);
					PulseSBPowerButton(T_MS_WAKE_AMD);
#else
					PulseSBPowerButton(T_MS_WAKE);
#endif
				}
			}
		}
	}

#endif
#endif
}


#if (LPCRST_WUI4_Support)
//WU24,     BIT4,      WUEMR2, WUESR2, Reserved    ,Int_WKO24  , IER2, ISR2 //  WUI4_GPD2   INT17
//------------------------------------------------------------------------------
// The function of enabling WU4
//------------------------------------------------------------------------------
void Enable_WUI4(void)
{
	CLEAR_MASK(u8EVT_Status1, LPCReset);
	GPCRD2 = ALT;
	SET_MASK(WUEMR2, BIT4);			/* Falling-edge trigger WUI4 */
	WUESR2 = BIT4;
	//SET_MASK(WUENR2, BIT4);			/* Enable WUI4 */
	SET_MASK(IELMR2, Int_WKO24);	/* Edge triggered */
	ISR2 = Int_WKO24;				/* Write to clear WU4 interrupt */
	SET_MASK(IER2, Int_WKO24);		/* Enable WU4 interrupt */
}

//------------------------------------------------------------------------------
// The function of disable WU4
//------------------------------------------------------------------------------
void Disable_WUI4(void)
{
	CLEAR_MASK(u8EVT_Status1, LPCReset);
	GPCRD2 = INPUT;
	CLEAR_MASK(IER2, Int_WKO24);	/* Disable WU4 interrupt */
	ISR2 = Int_WKO24;				/* Write to clear WU4 interrupt */
	//CLEAR_MASK(WUENR2, BIT4);		/* Disable WUI4 */
	WUESR2 = BIT4;
}
#endif

#if (PLTRST_WUI63_Support)
//WU111,    BIT7,      WUEMR11,WUESR11,Reserved   , Int_WKO111, IER14, ISR14//  WUI63_GPD4  INT116
//------------------------------------------------------------------------------
// The function of enabling
//------------------------------------------------------------------------------
void Enable_WUI63(void)
{
	CLEAR_MASK(u8EVT_Status1, LPCReset);
	GPCRD4 = ALT;
	SET_MASK(WUEMR11, BIT7);		/* Falling-edge trigger WUI4 */
	WUESR11 = BIT7;
	SET_MASK(IELMR14, Int_WKO111);	/* Edge triggered */
	ISR14 = Int_WKO111;				/* Write to clear WU4 interrupt */
	SET_MASK(IER14, Int_WKO111);	/* Enable WU4 interrupt */
}

//------------------------------------------------------------------------------
// The function of disable WU4
//------------------------------------------------------------------------------
void Disable_WUI63(void)
{
	CLEAR_MASK(u8EVT_Status1, LPCReset);
	GPCRD4 = INPUT;
	CLEAR_MASK(IER14, Int_WKO111);	/* Disable WU4 interrupt */
	ISR14 = Int_WKO111;				/* Write to clear WU4 interrupt */
	WUESR11 = BIT7;
}
#endif /* (PLTRST_WUI63_Support) */

//WU42, 	BIT2,	   WUEMR4, WUESR4, WUENR4	  , Int_WKINTAD ,IER0, ISR0 //	LPC Access	INT5
void Enable_HostAccess_Wake(void)
{
#if (ESPI_INTERFACE_SUPPORT)

	if (IS_MASK_CLEAR(ESGCTRL2, ESPIIPG))
#endif
	{
		WUESR4 = BIT2;					/* Clear WU42 wakeup status */
		SET_MASK(WUENR4, BIT2);			/* Enable WU42 */
		ISR0 = Int_WKINTAD;				/* Clear INT5 interrupt flag */
		SET_MASK(IER0, Int_WKINTAD);	/* Enable INT5 */
	}
}


void Disable_HostAccess_Wake(void)
{
#if (ESPI_INTERFACE_SUPPORT)

	if (IS_MASK_CLEAR(ESGCTRL2, ESPIIPG))
#endif
	{
		CLEAR_MASK(WUENR4, BIT2);		/* Disable WU42 */
		WUESR4 = BIT2;					/* Clear WU42 wakeup status */
		CLEAR_MASK(IER0, Int_WKINTAD);	/* Disable INT5 */
		ISR0 = Int_WKINTAD;				/* Clear INT5 interrupt flag */
	}
}

#if ((IO8013_SUPPORT) || (IO830x_SUPPORT))
//WU101,    BIT5,      WUEMR10,WUESR10,Reserved   , Int_WKO101,  IER13,ISR13//  WUI53_GPB0  INT106
void EnableIOExtenderWakeEevnt(void)
{
	WUESR10 = BIT5;
	SET_MASK(WUEMR10, BIT5);            /* 1 :  wake-up Falling-edge */
	ISR13 = Int_WKO101;
	SET_MASK(IER13, Int_WKO101);
}

void DisableIOExtenderWakeEevnt(void)
{
	CLEAR_MASK(IER13, Int_WKO101);
	ISR13 = Int_WKO101;
	WUESR10 = BIT5;
}
#endif

/*
 *
 */
void ClearAllWUIStatus(void)
{
	/* clear wakeup status */
	WUESR1 = 0xFF;
	WUESR2 = 0xFF;
	WUESR3 = 0xFF;
	WUESR4 = 0xFF;
	WUESR6 = 0xFF;
	WUESR7 = 0xFF;
	WUESR8 = 0xFF;
	WUESR9 = 0xFF;
	WUESR10 = 0xFF;
	WUESR11 = 0xFF;
	WUESR12 = 0xFF;
	WUESR13 = 0xFF;
	WUESR14 = 0xFF;
}


/**
 * ****************************************************************************
 * Hook WKO[20] - For SUSC Status Change
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
//WU20,     BIT0,      WUEMR2, WUESR2, Reserved    ,Int_WKO20  , IER0, ISR0 //  WUI0_GPD0   INT1
void ISR_CODE_OEM Hook_IRQ_INT1_WKO20(void)
{
	CLEAR_MASK(IER0, Int_WKO20);
	ISR0 = Int_WKO20;
#ifdef HP_CONNECTEDSTANDBY
	//if(u8HOST_CS_FLAG)
	{
		u8CS_INTERNAL_FLAG = FALSE;
		SET_MASK(u16EC_CS_WAKE_SOURCE, evt_abnormal);
	}
#endif /*HP_CONNECTEDSTANDBY*/
#if 0
#if defined(CONFIG_ESPI_INTERFACE) && defined(CONFIG_ESPI_NON_VIRTUAL_WIRE)
	CLEAR_MASK(IER0, Int_WKO20);
	ISR0 = Int_WKO20;
	WUESR2 = 0x01;
	plt_rst_interrupt_trigger();
	SET_MASK(IER0, Int_WKO20);
#endif /* CONFIG_ESPI_INTERFACE && CONFIG_ESPI_NON_VIRTUAL_WIRE*/
#endif
}

/**
 * ****************************************************************************
 * Hook KBC Output Buffer Empty Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT2_KBCOBE(void)
{
}

/**
 * ****************************************************************************
 * Hook PMC Output Buffer Empty Intr. PMC1 Output Buffer Empty Intr.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT3_PMCPMC1OBE(void)
{
}

/**
 * ****************************************************************************
 * Hook SMBus D Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT4_SMBusD(void)
{
}

/**
 * ****************************************************************************
 * Hook WKINTAD (WKINTA or WKINTD)
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT5_WKINTAD(void)
{
	CLEAR_MASK(IER0, Int_WKINTAD);	/* Disable INT5 */
	ISR0 = Int_WKINTAD;             /* Clear INT5 interrupt flag */

	if (SystemIsS3)
	{
		u8EC_Wake_DS3_Flag = TRUE;
	}

#ifdef HP_CONNECTEDSTANDBY
	//if(u8HOST_CS_FLAG)
	{
		u8CS_INTERNAL_FLAG = FALSE;
	}
#endif /*HP_CONNECTEDSTANDBY*/

	if (IS_MASK_SET(WUESR1, BIT1))	/* PS2---1 */
	{
#ifdef HP_CONNECTEDSTANDBY
		//if(u8HOST_CS_FLAG)
		{
			SET_MASK(u16EC_CS_WAKE_SOURCE, evt_touchpad);
		}
#endif /*HP_CONNECTEDSTANDBY*/
		CLEAR_MASK(WUENR1, BIT1);
		//SET_MASK(WUESR1, BIT1);
		WUESR1 = BIT1;
	}

#if 0

	if (IS_MASK_SET(WUESR1,BIT3))   /* PS2---2 */
	{
#ifdef HP_CONNECTEDSTANDBY
		//if(u8HOST_CS_FLAG)
		{
			SET_MASK(u16EC_CS_WAKE_SOURCE, evt_touchpad);
		}
#endif /*HP_CONNECTEDSTANDBY*/
		CLEAR_MASK(WUENR1, BIT3);
		//SET_MASK(WUESR1, BIT3);
		WUESR1 = BIT3;
	}

	if (IS_MASK_SET(WUESR1,BIT5))   /* PS2---3 */
	{
#ifdef HP_CONNECTEDSTANDBY
		//if(u8HOST_CS_FLAG)
		{
			SET_MASK(u16EC_CS_WAKE_SOURCE, evt_touchpad);
		}
#endif /*HP_CONNECTEDSTANDBY*/
		CLEAR_MASK(WUENR1, BIT5);
		//SET_MASK(WUESR1, BIT5);
		WUESR1 = BIT5;
	}

#endif

	if (IS_MASK_SET(WUESR4, BIT2))	/* LPC */
	{
#ifdef HP_CONNECTEDSTANDBY
		//if(u8HOST_CS_FLAG)
		{
			SET_MASK(u16EC_CS_WAKE_SOURCE, evt_espi_cmd);
		}
#endif /*HP_CONNECTEDSTANDBY*/
		CLEAR_MASK(WUENR4, BIT2);
		//SET_MASK(WUESR4, BIT2);
		WUESR4 = BIT2;
	}

#if 0

	if (IS_MASK_SET(WUESR4,BIT0))   //GPE5
	{
		CLEAR_MASK(WUENR4, BIT0);
		//SET_MASK(WUESR4, BIT0);
		WUESR4 = BIT0
	}

	if (IS_MASK_SET(WUESR4,BIT5))   //GPE6
	{
		CLEAR_MASK(WUENR4, BIT5);
		//SET_MASK(WUESR4, BIT5);
		WUESR4 = BIT5;
	}

	if (IS_MASK_SET(WUESR4,BIT6))   //GPE7
	{
		CLEAR_MASK(WUENR4, BIT6);
		//SET_MASK(WUESR4, BIT6);
		WUESR4 = BIT6;
	}

#endif
}

/**
 * ****************************************************************************
 * Hook WKO[23]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT6_WKO23(void)
{
}

/**
 * ****************************************************************************
 * Hook PWM Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT7_PWM(void)
{
}

/**
 * ****************************************************************************
 * Hook ADC Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT8_ADC(void)
{
}

/**
 * ****************************************************************************
 * Hook SMBus A Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT9_SMBusA(void)
{
}

/**
 * ****************************************************************************
 * Hook SMBus B Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT10_SMBusB(void)
{
}

/**
 * ****************************************************************************
 * Hook KB Matrix Scan Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT11_KBMatrixScan(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[26]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT12_WKO26(void)
{
}

/**
 * ****************************************************************************
 * Hook WKINTC
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT13_WKINTC(void)
{
	WUENR3 = 0x00;              	/* Disable WU20 ~ WU27 (KSI0 ~ KSI7) */
	WUESR3 = 0xFF;                  /* Clear WU20 ~ WU27 wakeup status */
	CLEAR_MASK(IER1, Int_WKINTC);   /* Disable INT13 */
	ISR1 = Int_WKINTC;              /* Write to clear INT13 */
#ifdef HP_CONNECTEDSTANDBY
	//if(xEC_HostCSFlg)
	{
		if (!Read_LID())			/* if LID is open then set wake source event!! */
		{
			u8CS_INTERNAL_FLAG = FALSE;
			SET_MASK(u16EC_CS_WAKE_SOURCE, evt_anykey);
		}
	}
#endif
}

/**
 * ****************************************************************************
 * Hook WKO[25] - For Power Switch
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
//WU25,     BIT5,      WUEMR2, WUESR2, Reserved    ,Int_WKO25  , IER1, ISR1 //  PWRSW_GPB3  INT14
void ISR_CODE_OEM Hook_IRQ_INT14_WKO25(void)
{
	CLEAR_MASK(IER1, Int_WKO25);	/* Disable INT14 Pwr-switch Interrupt */
	ISR1 = Int_WKO25;				/* Clear INT14 pending Status */
	WUESR2 = BIT5;                  /* Power switch Interrupt (WU25) */
#ifdef HP_CONNECTEDSTANDBY
	//if(xEC_HostCSFlg)
	{
		u8CS_INTERNAL_FLAG = FALSE;
		SET_MASK(u16EC_CS_WAKE_SOURCE, evt_pwr_button);
	}
#endif
}

/**
 * ****************************************************************************
 * Hook CIR Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT15_CIR(void)
{
}

/**
 * ****************************************************************************
 * Hook SMBus C Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT16_SMBusC(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[24]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
//WU24,     BIT4,      WUEMR2, WUESR2, Reserved    ,Int_WKO24  , IER2, ISR2 //  WUI4_GPD2   INT17
void ISR_CODE_OEM Hook_IRQ_INT17_WKO24(void)
{
#if (LPCRST_WUI4_Support)
	CLEAR_MASK(IER2, Int_WKO24);	/* Disable WU4 interrupt */
	ISR2 = Int_WKO24;				/* Write to clear WU4 interrupt */
	WUESR2 = BIT4;
	SET_MASK(u8EVT_Status1, LPCReset);
#endif
#if 0
#if !defined(CONFIG_ESPI_INTERFACE) && !defined(CONFIG_ESPI_NON_VIRTUAL_WIRE)
	CLEAR_MASK(IER2, Int_WKO24);
	ISR2 = Int_WKO24;
	WUESR2 = 0x10;
	SET_MASK(IER2, Int_WKO24);
#endif /* !CONFIG_ESPI_INTERFACE && !CONFIG_ESPI_NON_VIRTUAL_WIRE*/
#endif
}

/**
 * ****************************************************************************
 * Hook PS/2 Interrupt 2
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT18_Null(void)
{
}

/**
 * ****************************************************************************
 * Hook PS/2 Interrupt 1
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT19_Null(void)
{
}

/**
 * ****************************************************************************
 * Hook PS/2 Interrupt 0
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT20_PS2Interrupt0(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[22]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
//WU22,     BIT2,      WUEMR2, WUESR2, Reserved    ,Int_WKO22  , IER2, ISR2 //  WUI2_GPC4   INT21
void ISR_CODE_OEM Hook_IRQ_INT21_WKO22(void)
{
	CLEAR_MASK(IER2, Int_WKO22);		/* Enable INT_21interrupt */
	ISR2 = Int_WKO22;					/* Write to clear for INT_21 */
}

/**
 * ****************************************************************************
 * Hook SMFI Semaphore Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT22_SMFISemaphore(void)
{
}

/**
 * ****************************************************************************
 * null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT23_Null(void)
{
}

/**
 * ****************************************************************************
 * Hook KBC Input Buffer Full Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT24_KBCIBF(void)
{
}

/**
 * ****************************************************************************
 * Hook PMC Input Buffer Full Interrupt PMC1 Input Buffer Full Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT25_PMCPMC1IBF(void)
{
}

/**
 * ****************************************************************************
 * Hook PMC2 Output Buffer Empty Intr.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT26_PMC2OBE(void)
{
}

/**
 * ****************************************************************************
 * Hook PMC2 Input Buffer Full Intr.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT27_PMC2IBF(void)
{
}

/**
 * ****************************************************************************
 * Hook GINT from function 1 of GPD5
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT28_GINTofGPD5(void)
{
}

/**
 * ****************************************************************************
 * Hook EGPC Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT29_Null(void)
{
}

/**
 * ****************************************************************************
 * Hook External Timer 1 Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT30_ET1(void)
{
	// Hank 20180910 +
	if (last_new_accept_time > 0)
	{
		if (--last_new_accept_time == 0x00)
		{
			last_new_key_kso_index = 0xFF;
			last_new_key_ksi_index = 0xFF;
		}
	}

	// Hank 20180910 -
}

/**
 * ****************************************************************************
 * Hook WKO[21]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT31_WKO21(void)
{
}

/**
 * ****************************************************************************
 * Hook GPINT0
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT32_GPINT0(void)
{
}

/**
 * ****************************************************************************
 * Hook GPINT1
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT33_GPINT1(void)
{
}

/**
 * ****************************************************************************
 * Hook GPINT2
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT34_GPINT2(void)
{
}

/**
 * ****************************************************************************
 * Hook GPINT3
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT35_GPINT3(void)
{
}

/**
 * ****************************************************************************
 * Hook CIR GPINT
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT36_CIRGPINT(void)
{
}

/**
 * ****************************************************************************
 * Hook SSPI Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT37_SSPI(void)
{
}

/**
 * ****************************************************************************
 * Hook UART1 Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT38_UART1(void)
{
}

/**
 * ****************************************************************************
 * Hook UART2 Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT39_UART2(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[50]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT40_WKO50(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[51]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT41_WKO51(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[52]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT42_WKO52(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[53]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT43_WKO53(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[54]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT44_WKO54(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[55]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT45_WKO55(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[56]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT46_WKO56(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[57]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT47_WKO57(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[60]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT48_WKO60(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[61]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT49_WKO61(void)
{
}

/**
 * ****************************************************************************
 * WKO[62]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT50_WKO62(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[63]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT51_WKO63(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[64]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT52_WKO64(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[65]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT53_WKO65(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[66]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT54_WKO66(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[67]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT55_WKO67(void)
{
}

/**
 * ****************************************************************************
 * RTCT Alarm1
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT56_RTCTAlarm1(void)
{
}

/**
 * ****************************************************************************
 * RTCT Alarm2
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT57_RTCTAlarm2(void)
{
}

/**
 * ****************************************************************************
 * Hook External Timer 2 Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT58_ET2(void)
{
#if (EC_RTC_TIMER_SUPPORT)
	BYTE i = 0;
	CLEAR_MASK(IER7, Int_ET2Intr);		/* Disable external timer 2 interrupt */
	ISR7 = Int_ET2Intr;					/* Write to clear external timer 2 interrupt */

	/* Exit if time is being set via ECRAM commands */
	if (IS_MASK_SET(u8PsTime_Status, PS_DisableTimeOfDay)
#ifdef SUPPORT_RTC_WAKEUP_BY_EC
			&& IS_MASK_CLEAR(u8BIOS_Rtc_Ctrl,RTC_Start)
#endif
	   )
	{
		SET_MASK(IER7, Int_ET2Intr);	/* Enable external timer 2 interrupt */
		return;
	}

	if (ET2CNTLH2R == 0x00)
	{
		u8PsTime_Second++;				/* 1 sec time */
		GetPeakShiftState();
#ifdef SUPPORT_RTC_WAKEUP_BY_EC

		if (u8BIOS_Rtc_Counter && IS_MASK_SET(u8BIOS_Rtc_Ctrl,RTC_Start))
		{
			u8BIOS_Rtc_Counter--;

			if (!u8BIOS_Rtc_Counter)
			{
				SET_MASK(u8BIOS_Rtc_Ctrl,RTC_Auto_Power_On);
				DeepSleepWakeUpIRQ = 1;
			}
		}

#endif
	}
	else
	{
		if (u8RTC_TimeBase_Changed == 0x00)
		{
			u8PsTime_Second += 30;		/* 30 sec time */
#ifdef SUPPORT_RTC_WAKEUP_BY_EC

			if (u8BIOS_Rtc_Counter && IS_MASK_SET(u8BIOS_Rtc_Ctrl,RTC_Start))
			{
				if (u8BIOS_Rtc_Counter>=30)
				{
					u8BIOS_Rtc_Counter-=30;
				}
				else
				{
					u8BIOS_Rtc_Counter--;
					u8BIOS_Rtc_Counter = 0;
				}

				if (!u8BIOS_Rtc_Counter)
				{
					SET_MASK(u8BIOS_Rtc_Ctrl,RTC_Auto_Power_On);
					DeepSleepWakeUpIRQ = 1;
				}
			}

#endif
		}
		else
		{
			u8RTC_TimeBase_Changed = 0x00;
			u8PsTime_Second++;			/* 1 sec time */
#ifdef SUPPORT_RTC_WAKEUP_BY_EC

			if (u8BIOS_Rtc_Counter && IS_MASK_SET(u8BIOS_Rtc_Ctrl,RTC_Start))
			{
				u8BIOS_Rtc_Counter--;

				if (!u8BIOS_Rtc_Counter)
				{
					SET_MASK(u8BIOS_Rtc_Ctrl,RTC_Auto_Power_On);
					DeepSleepWakeUpIRQ = 1;
				}
			}

#endif
		}
	}

#if (EC_RTC_TIMER_CAL_SUPPORT)

	if (SystemIsS5 || SystemIsDS5)		/* S5 */
	{
		if (IS_MASK_SET(u8RTC_Misc, EC_RTC_Add))
		{
			u8PsTime_Second += u8RTC_Cal_Offset;
			CLEAR_MASK(u8RTC_Misc, EC_RTC_Add);
		}

		if (IS_MASK_SET(u8RTC_Misc, EC_RTC_Sub))
		{
			if (u8PsTime_Second > u8RTC_Cal_Offset)
			{
				u8PsTime_Second -= u8RTC_Cal_Offset;
				CLEAR_MASK(u8RTC_Misc, EC_RTC_Sub);
			}
		}
	}

#endif

	if (DeepSleepMode)
	{
		i = 1;
	}

#ifdef HP_CONNECTEDSTANDBY

	if ((u8ECPowerDown_CurrentMode == EC_PD_DeepDoze))
	{
		i = 1;
	}

#endif /* (HP_CONNECTEDSTANDBY) */
#ifdef SUPPORT_RTC_WAKEUP_BY_EC

	if (u8BIOS_Rtc_Counter&&(u8BIOS_Rtc_Counter<30) && IS_MASK_SET(u8BIOS_Rtc_Ctrl,RTC_Start))
	{
		i = 1;
	}

#endif

	if (i)
	{
		ET2CNTLH2R = u8RTC_30Sec_H2R;
		ET2CNTLHR = u8RTC_30Sec_HR;
		ET2CNTLLR = u8RTC_30Sec_LR;		/* Re-load 30sec timer */
		u8RTC_TimeBase_Changed = 0;		/* IOIC */
		//u8RTC_Sec +=30;
	}
	else
	{
		/* protect ET2 setting less then 500 msec modify to default. */
#if (EC_EXT2_WA)
		if ((u8ET2_Reg_H < 0x70) || (u8ET2_Reg_H > 0x90))
		{
			u8ET2_Reg_H = 0x80;
			u8ET2_Reg_L = 0x00;
			u8RTC_30Sec_H2R = 0x0F;
			u8RTC_30Sec_HR = 0x00;
			u8RTC_30Sec_LR = 0x00;
			u8RTC_Misc = 0x00;
		}

#endif
		ET2CNTLH2R = 0x00;
		ET2CNTLHR = u8ET2_Reg_H;
		ET2CNTLLR = u8ET2_Reg_L;		/* Re-load 1sec timer */
	}

	if (u8PsTime_Second >= 60)			/* 1 min time */
	{
		u8PsTime_Second %= 60;
		u8PsTime_Minute++;
		u16PsTime_MinuteOfDay++;		/* Increment minute of the day (0 to 1439) */

		if (IS_MASK_SET(u8RTC_Misc, EC_RTC_Calibrating))
		{
			u8Mins_Calibration++;

			if (u8Mins_Calibration == 60)
			{
				u8Mins_Calibration = 0x00;

				if (u8Hours_Calibration != 0xFF)
				{
					u8Hours_Calibration++;
				}

				SET_MASK(u8PsTime_Status,PS_sync_time_event);
				//ECQEvent(Q_UPDATE_RTC, SCIMODE_NORMAL);
				//SET_MASK(u8RTC_Misc, EC_RTC_QEventUpdate);
				//SysRamDebug(0x31);
			}
			else if (u8Mins_Calibration == 30)
			{
				if (IS_MASK_CLEAR(u8RTC_Misc, EC_RTC_Calibrated))
				{
					SET_MASK(u8PsTime_Status,PS_sync_time_event);
					//ECQEvent(Q_UPDATE_RTC, SCIMODE_NORMAL);
					//SET_MASK(u8RTC_Misc, EC_RTC_QEventUpdate);
					//SysRamDebug(0x32);
				}
			}
		}
	}

#if 0
#if (EC_RTC_TIMER_SUPPORT)

	if (DeepSleepMode)
	{
		DeepSleepWakeUpIRQ = 0;
	}

#endif
#endif

	/* IOIC */
	if (IS_MASK_SET(u8RTC_Misc, EC_RTC_Calibrating))
	{
		u8RTC_Sec_Calibration = u8PsTime_Second;
		u8RTC_Min_Calibration = u8PsTime_Minute;
	}

	/* Enable external timer 2 interrupt */
	SET_MASK(IER7, Int_ET2Intr);
#endif
}


/**
 * ****************************************************************************
 * ook Deferred SPI Instruction Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT59_DeferredSPIInstruction(void)
{
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT60_Null(void)
{
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT61_Null(void)
{
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT62_Null(void)
{
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT63_Null(void)
{
}

/**
 * ****************************************************************************
 * Hook PMC2EX Output Buffer Empty Intr.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT64_PMC2EXOBE(void)
{
}

/**
 * ****************************************************************************
 * Hook PMC2EX Input Buffer Full Intr.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT65_PMC2EXIBF(void)
{
}

/**
 * ****************************************************************************
 * Hook PMC3 Output Buffer Empty Intr.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT66_PMC3OBE(void)
{
}

/**
 * ****************************************************************************
 * Hook PMC3 Input Buffer Full Intr.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT67_PMC3IBF(void)
{
}

/**
 * ****************************************************************************
 * Hook PMC4 Output Buffer Empty Intr.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT68_PMC4OBE(void)
{
}

/**
 * ****************************************************************************
 * Hook PMC4 Input Buffer Full Intr.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT69_PMC4IBF(void)
{
}

/**
 * ****************************************************************************
 * null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT70_Null(void)
{
}

/**
 * ****************************************************************************
 * Hook I2BRAM Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT71_I2BRAM(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[70]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT72_WKO70(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[71] - For PD Int 1
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
//WU71, 	BIT1,	   WUEMR7, WUESR7, Reserved    ,Int_WKO71	,IER9, ISR9 //	WUI25_GPE1	INT73
void ISR_CODE_OEM Hook_IRQ_INT73_WKO71(void)
{
	CLEAR_MASK(IER9, Int_WKO71);
	ISR9 = Int_WKO71;
#ifdef HP_CONNECTEDSTANDBY
	//if(xEC_HostCSFlg)
	{
		u8CS_INTERNAL_FLAG = FALSE;
		u8CS_ABSENT_STATUS = 0x01;
		SET_MASK(u16EC_CS_WAKE_SOURCE, evt_pd1_Chg);
	}
#endif
}

/**
 * ****************************************************************************
 * Hook WKO[72]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT74_WKO72(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[73] - For SUSB Status Change
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
//WU73,     BIT3,      WUEMR7, WUESR7, Reserved    ,Int_WKO73   ,IER9, ISR9 //  WUI27_GPE3  INT75
void ISR_CODE_OEM Hook_IRQ_INT75_WKO73(void)
{
	CLEAR_MASK(IER9, Int_WKO73);
	ISR9 = Int_WKO73;
#ifdef HP_CONNECTEDSTANDBY
	//if(xEC_HostCSFlg)
	{
		u8CS_INTERNAL_FLAG = FALSE;
		SET_MASK(u16EC_CS_WAKE_SOURCE, evt_abnormal);
	}
#endif
}

/**
 * ****************************************************************************
 * Hook WKO[74]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT76_WKO74(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[75]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT77_WKO75(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[76]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT78_WKO76(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[77]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT79_WKO77(void)
{
}

/**
 * ****************************************************************************
 * OEM enable interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_EnableInterrupt(void)
{
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT80_Null(void)
{
}

/**
 * ****************************************************************************
 * Hook SMBus clock held interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT81_SMBusClockHeld(void)
{
}

/**
 * ****************************************************************************
 * Hook CEC interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT82_CEC(void)
{
}

/**
 * ****************************************************************************
 * Hook H2RAM LPC trigger
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT83_H2RAMLPC(void)
{
}

/**
 * ****************************************************************************
 * null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT84_KB_Valid(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[88] - For TP Wake
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
//WU88,     BIT0,      WUEMR9, WUESR9, Reserved    ,Int_WKO88   ,IER10,ISR10//  WUI40_GPH4 INT85
void ISR_CODE_OEM Hook_IRQ_INT85_WKO88(void)
{
	CLEAR_MASK(IER10, Int_WKO88);
	ISR10 = Int_WKO88;
	WUESR9 = BIT0;
	u8TP_WAKE_STATUS = 1;
}

/**
 * ****************************************************************************
 * Hook WKO[89]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT86_WKO89(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[90]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT87_WKO90(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[80]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT88_WKO80(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[81]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT89_WKO81(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[82]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT90_WKO82(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[83]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT91_WKO83(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[84] - For Disable KB GPIO of 360 project
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
//WU84,     BIT4,      WUEMR8, WUESR8, Reserved    ,Int_WKO84   ,IER11,ISR11//  WUI36_GPB2  INT92
void ISR_CODE_OEM Hook_IRQ_INT92_WKO84(void)
{
	CLEAR_MASK(IER11, Int_WKO84);
	ISR11 = Int_WKO84;
#ifdef HP_CONNECTEDSTANDBY
	//if(xEC_HostCSFlg)
	{
		u8CS_INTERNAL_FLAG = FALSE;
		SET_MASK(u16EC_CS_WAKE_SOURCE, evt_kb_disable);
	}
#endif
}

/**
 * ****************************************************************************
 * Hook WKO[85]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT93_WKO85(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[86] - For HWPG Status Change
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
//WU86,     BIT6,      WUEMR8, WUESR8, Reserved    ,Int_WKO86   ,IER11,ISR11//  WUI38_GPC7  INT94
void ISR_CODE_OEM Hook_IRQ_INT94_WKO86(void)
{
	CLEAR_MASK(IER11, Int_WKO86);
	ISR11 = Int_WKO86;
#ifdef HP_CONNECTEDSTANDBY
	//if(xEC_HostCSFlg)
	{
		u8CS_INTERNAL_FLAG = FALSE;
		SET_MASK(u16EC_CS_WAKE_SOURCE, evt_abnormal);
	}
#endif
}

/**
 * ****************************************************************************
 * Hook WKO[87]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT95_WKO87(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[91]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT96_WKO91(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[92]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT97_WKO92(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[93]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT98_WKO93(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[94]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT99_WKO94(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[95]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT100_WKO95(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[96]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT101_WKO96(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[97]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT102_WKO97(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[98]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT103_WKO98(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[99]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT104_WKO99(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[100]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT105_WKO100(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[101] - For IO_INT# Status Change
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
//WU101,	BIT5,	   WUEMR10,WUESR10,Reserved   , Int_WKO101,  IER13,ISR13//	WUI53_GPB0	INT106
void ISR_CODE_OEM Hook_IRQ_INT106_WKO101(void)
{
	CLEAR_MASK(IER13, Int_WKO101);
	ISR13 = Int_WKO101;
#ifdef HP_CONNECTEDSTANDBY
	//if(xEC_HostCSFlg)
	{
		u8CS_INTERNAL_FLAG = FALSE;
		SET_MASK(u16EC_CS_WAKE_SOURCE, evt_IOExt_int);
	}
#endif
}

/**
 * ****************************************************************************
 * Hook WKO[102]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
//WU102,    BIT6,      WUEMR10,WUESR10,Reserved    ,Int_WKO102  ,IER13,ISR13//  WUI54_GPB1  INT107
void ISR_CODE_OEM Hook_IRQ_INT107_WKO102(void)
{
	CLEAR_MASK(IER13, Int_WKO102);
	ISR13 = Int_WKO102;
#ifdef HP_CONNECTEDSTANDBY
	//if(xEC_HostCSFlg)
	{
		u8CS_INTERNAL_FLAG = FALSE;
		SET_MASK(u16EC_CS_WAKE_SOURCE, evt_Lid_Chg);
	}
#endif
}

/**
 * ****************************************************************************
 * Hook WKO[103]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT108_WKO103(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[104] - For ADP_IN Status Change
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
//WU104,	BIT0,	   WUEMR11,WUESR11,Reserved    ,Int_WKO104, IER13, ISR13//	WUI56_GPB5	INT109
void ISR_CODE_OEM Hook_IRQ_INT109_WKO104(void)
{
	CLEAR_MASK(IER13, Int_WKO104);
	ISR13 = Int_WKO104;
#ifdef HP_CONNECTEDSTANDBY
	//if(xEC_HostCSFlg)
	{
		u8CS_INTERNAL_FLAG = FALSE;
		SET_MASK(u16EC_CS_WAKE_SOURCE, evt_adp_chg);
	}
#endif
}

/**
 * ****************************************************************************
 * Hook WKO[105]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT110_WKO105(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[106]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT111_WKO106(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[107]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT112_WKO107(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[108]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT113_WKO108(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[109]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT114_WKO109(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[110]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT115_WKO110(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[111]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
//WU111,    BIT7,      WUEMR11,WUESR11,Reserved    ,Int_WKO111, IER14, ISR14//  WUI63_GPD4  INT116
void ISR_CODE_OEM Hook_IRQ_INT116_WKO111(void)
{
	CLEAR_MASK(IER14, Int_WKO111);
	ISR14 = Int_WKO111;
#if (PLTRST_WUI63_Support)
	WUESR11 = BIT7;
	SET_MASK(u8EVT_Status1, LPCReset);
#else
#ifdef HP_CONNECTEDSTANDBY
	//if(xEC_HostCSFlg)
	{
		u8CS_INTERNAL_FLAG = FALSE;
		SET_MASK(u16EC_CS_WAKE_SOURCE, evt_adp_chg);
	}
#endif
#endif
}

/**
 * ****************************************************************************
 * Hook WKO[112]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT117_WKO112(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[113]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT118_WKO113(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[114] - For ACIN Status Change
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
//WU114,    BIT2,      WUEMR12,WUESR12,Reserved    ,Int_WKO114, IER14, ISR14//  WUI66_GPE4  INT119
void ISR_CODE_OEM Hook_IRQ_INT119_WKO114(void)
{
	CLEAR_MASK(IER14, Int_WKO114);
	ISR14 = Int_WKO114;
#ifdef HP_CONNECTEDSTANDBY
	//if(xEC_HostCSFlg)
	{
		u8CS_INTERNAL_FLAG = FALSE;
		SET_MASK(u16EC_CS_WAKE_SOURCE, evt_ac_chg);
	}
#endif
}

/**
 * ****************************************************************************
 * Hook WKO[115]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT120_WKO115(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[116]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT121_WKO116(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[117]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT122_WKO117(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[118]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT123_WKO118(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[119]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT124_WKO119(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[120]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT125_WKO120(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[121]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT126_WKO121(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[122]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT127_WKO122(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[128]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT128_WKO128(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[129]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT129_WKO129(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[130]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT130_WKO130(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[131]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT131_WKO131(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[132]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT132_WKO132(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[133]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT133_WKO133(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[134]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT134_WKO134(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[135]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT135_WKO135(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[136]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT136_WKO136(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[137]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT137_WKO137(void)
{
}

/**
 * ****************************************************************************
  * Hook WKO[138]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT138_WKO138(void)
{
}

/**
 * ****************************************************************************
  * Hook WKO[139]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT139_WKO139(void)
{
}

/**
 * ****************************************************************************
  * Hook WKO[140]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT140_WKO140(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[141]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT141_WKO141(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[142]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT142_WKO142(void)
{
}

/**
 * ****************************************************************************
 *
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT143_Null(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[123]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT144_WKO123(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[124]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT145_WKO124(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[125]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT146_WKO125(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[126]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT147_WKO126(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[127]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT148_WKO127(void)
{
}

/**
 * ****************************************************************************
 * Hook PMC5 output buffer empty interrupt.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT149_PMC5OBE(void)
{
}

/**
 * ****************************************************************************
 * Hook PMC5 input buffer full interrupt.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT150_PMC5IBF(void)
{
}

/**
 * ****************************************************************************
 * Hook Voltage comparator interrupt.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT151_VCI(void)
{
}

/**
 * ****************************************************************************
 * Hook PECI Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT152_PECI(void)
{
}

/**
 * ****************************************************************************
 * Hook eSPI Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT153_eSPI(void)
{
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE

	//Jay - IT513XX_20240823_pw123 <<++
	if (ESPCTRL0 & PUT_PC_STATUS)								// put pc status
	{
		ESPCTRL0 = PUT_PC_STATUS;
	}

	// #define flash_access_channel_enable_deassert    BIT7
	// #define oob_message_channel_enable_deassert	   BIT6
	// #define vw_channel_enable_deassert			   BIT5
	// #define peripheral_channel_enable_deassert	   BIT4
	// #define flash_access_channel_enable_assert	   BIT3
	// #define oob_emssage_channel_enable_assert	   BIT2
	// #define vw_channel_enable_assert 			   BIT1
	// #define peripheral_channel_enable_assert 	   BIT0
	if (ESGCTRL0 & 0xFF)
	{
		ESGCTRL0 = 0xFF;
	}

	if (ESUCTRL0 & (Upstream_Channe_Disable|Upstream_Done))
	{
		ESUCTRL0 = (Upstream_Channe_Disable|Upstream_Done);
	}

	// if (ESOCTRL0 & PUT_OOB_STATUS)				// put oob status
	// {
	//	F_Service_OOB = 1;
	//	if ((PUT_OOB_DATA[0] == eRPMC_Dest_EC)
	//		&&(PUT_OOB_DATA[1] == eRPMC_MCTP_SMB_CMD)
	//		&&(PUT_OOB_DATA[3] == eRPMC_Src_PCH))
	//	{
	//		eSPI_PUT_OOB_Length = 0;
	//		do{
	//			eSPI_OOB_Data[eSPI_PUT_OOB_Length] = PUT_OOB_DATA[eSPI_PUT_OOB_Length];
	//			eSPI_PUT_OOB_Length++;
	//		}while((eSPI_PUT_OOB_Length<=ESOCTRL4) && (eSPI_PUT_OOB_Length<=sizeof(eSPI_OOB_Data)));
	//	}
	//	else if((PUT_OOB_DATA[0] == PECI_Dest_EC)
	//		&&(PUT_OOB_DATA[1] == PECI_MCTP_SMB_CMD)
	//		&&(PUT_OOB_DATA[3] == PECI_Src_PCH))
	//	{
	//		eSPI_PUT_OOB_Length_1 = 0;
	//		do
	//		{
	//			PECIReadBuffer[eSPI_PUT_OOB_Length_1] = PUT_OOB_DATA[5+eSPI_PUT_OOB_Length_1];
	//			eSPI_PUT_OOB_Length_1++;
	//		} while (((eSPI_PUT_OOB_Length_1+5)<=ESOCTRL4) && ((eSPI_PUT_OOB_Length_1+5)<=sizeof(PECIReadBuffer)) );
	//	}
	//	ESOCTRL0 = PUT_OOB_STATUS;
	// }
	check_erpmc_oob_commands();
#endif
	SET_MASK(IER19, Int_eSPI);
	//Jay - IT513XX_20240823_pw123 ++>>
}

/**
 * ****************************************************************************
 * Hook eSPI VW Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT154_eSPIVW(void)
{
}

/**
 * ****************************************************************************
 * Hook Port 80 Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT155_P80P81(void)
{
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT156_Null(void)
{
}

/**
 * ****************************************************************************
 * Hook External Timer 3 Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT157_ET3(void)
{
#ifdef HP_CONNECTEDSTANDBY

	if (u8HOST_CS_FLAG)
	{
		SET_MASK(u16EC_CS_WAKE_SOURCE, evt_ext_Timer);
	}

#endif /* (HP_CONNECTEDSTANDBY) */
#if (HP_LID_BAT_STORAGE_MODE)

	if (u16WakeSet_AutoStorage)
	{
		u8AutoStorage_Wake = u16WakeSet_AutoStorage/32;
	}

#endif
}

/**
 * ****************************************************************************
 * Hook Software Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT158_SW(void)
{
}

/**
 * ****************************************************************************
 * Hook PLL Change Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT159_PLL(void)
{
}

/**
 * ****************************************************************************
 * Hook External Timer 4 Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT175_ET4(void)
{
}

/**
 * ****************************************************************************
 * WKO[148]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT176_WKO148(void)
{
}

/**
 * ****************************************************************************
 * WKO[149]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT177_WKO149(void)
{
}

/**
 * ****************************************************************************
 * WKO[150]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT178_WKO150(void)
{
}

/**
 * ****************************************************************************
 * WKO[151]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT179_WKO151(void)
{
}

/**
 * ****************************************************************************
 * I3C_Master1
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT180_I3C_Master1(void)
{
}

/**
 * ****************************************************************************
 * I3C_Master2
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT181_I3C_Master2(void)
{
}

/**
 * ****************************************************************************
 * I3C_Slave1
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT182_I3C_Slave1(void)
{
}

/**
 * ****************************************************************************
 * I3C_Slave2
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT183_I3C_Slave2(void)
{
}

/**
 * ****************************************************************************
 * USB
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT184_USB(void)
{
}

/**
 * ****************************************************************************
 * USB_WDT
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT185_USB_WDT(void)
{
}

/**
 * ****************************************************************************
 * WKO[152]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT186_WKO152(void)
{
}

/**
 * ****************************************************************************
 * WKO[153]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT187_WKO153(void)
{
}

/**
 * ****************************************************************************
 * WKO[15a4]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT188_WKO154(void)
{
}

/**
 * ****************************************************************************
 * WKO[155]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT189_WKO155(void)
{
}

/**
 * ****************************************************************************
 * WKO[156]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT190_WKO156(void)
{
}

/**
 * ****************************************************************************
 * WKO[157]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT191_WKO157(void)
{
}

/**
 * ****************************************************************************
 * WKO[158]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT192_WKO158(void)
{
}

/**
 * ****************************************************************************
 * WKO[159]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT193_WKO159(void)
{
}

/**
 * ****************************************************************************
 * WKO[160]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT194_WKO160(void)
{
}

/**
 * ****************************************************************************
 * WKO[161]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT195_WKO161(void)
{
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT196_Null(void)
{
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT197_Null(void)
{
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT198_Null(void)
{
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT199_Null(void)
{
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT200_Null(void)
{
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT201_Null(void)
{
}

/**
 * ****************************************************************************
 * PMU_Calibration
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT202_PMU_Calibration(void)
{
}

/**
 * ****************************************************************************
 * SMB_SlaveC
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT203_SMB_SlaveC(void)
{
}

/**
 * ****************************************************************************
 * SMB_SlaveB
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT204_SMB_SlaveB(void)
{
}

/**
 * ****************************************************************************
 * SMB_SlaveA
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT205_SMB_SlaveA(void)
{
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT206_Null(void)
{
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT207_Null(void)
{
}


/**
 * ****************************************************************************
 * Hook function for INT1
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_Isr_Int1(void)
{
#if (EC_RTC_TIMER_SUPPORT)

	if (DeepSleepMode)
	{
		/*((IVECT_BackUp-0x10)!=58)  => 58 + 0x10 = 74 = 0x4A*/
		/* Skip the PeakShift Timeout (Timer #2 ) wakeup function */
		if (IVECT_BackUp != 0x4A)
		{
			DeepSleepWakeUpIRQ = 1;
		}
	}

#endif
}

