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

/*
 * SOURCE,		    IERx,			WUENRx,		    INTERRUPT SOURCE
 * -------------------------------------------------
 * GPA0(WUI43),		[IER12.BIT0],	WUENR9,BIT3,	[(INT96)]
 * GPA1(WUI44),		[IER12.BIT1],	WUENR9,BIT4,	[(INT97)]
 * GPA2(WUI45),		[IER12.BIT2],	WUENR9,BIT5,	[(INT98)]
 * GPA3(WUI32),		[IER11.BIT0],	WUENR8,BIT0,	[(INT88)]
 * GPA4(WUI33),		[IER11.BIT1],	WUENR8,BIT1,	[(INT89)]
 * GPA5(WUI34),		[IER11.BIT2],	WUENR8,BIT2,	[(INT90)]
 * GPA6(WUI35),		[IER11.BIT3],	WUENR8,BIT3,	[(INT91)]
 * GPA7(WUI52),		[IER13.BIT1],	WUENR10,BIT4,	[(INT105)]
 * -------------------------------------------------
 * GPB0(WUI53),		[IER13.BIT2],	WUENR10,BIT5,	[(INT106)]
 * GPB1(WUI54),		[IER13.BIT3],	WUENR10,BIT6,	[(INT107)]
 * GPB2(WUI36),		[IER11.BIT4],	WUENR8,BIT4,	[(INT92)]
 * PWRSW(GPB3),	    [IER1.BIT6],	WUENR2,BIT5,	[(INT14)]
 * GPB3(WUI55),		[IER13.BIT4],	WUENR10,BIT7,	[(INT108)]
 * GPB4(WUI46),		[IER12.BIT3],	WUENR9,BIT6,	[(INT99)]
 * GPB5(WUI56),		[IER13.BIT5],	WUENR11,BIT0,	[(INT109)]
 * GPB6(WUI57),		[IER13.BIT6],	WUENR11,BIT1,	[(INT110)]
 * -------------------------------------------------
 * GPC0(CRx0)/	    [IER0.BIT5],	WUENR4,BIT1,	[(INT5)]
 * GPH1(CRx1),
 * GPC0(WUI37),		[IER11.BIT5],	WUENR8,BIT5,	[(INT93)]
 * GPC1(WUI59),		[IER14.BIT0],	WUENR11,BIT3,	[(INT112)]
 * SMDAT1(GPC2),	[IER0.BIT5],	WUENR4,BIT4,	[(INT5)]
 * GPC2(WUI47),		[IER12.BIT4],	WUENR9,BIT7,	[(INT100)]
 * GPC3(WUI60),		[IER14.BIT1],	WUENR11,BIT4,	[(INT113)]
 * GPC4(WUI2),	    [IER2.BIT5],	WUENR2,BIT2,	[(INT21)]
 * GPC5(WUI61),		[IER14.BIT2],	WUENR11,BIT5,	[(INT114)]
 * GPC6(WUI3),	    [IER0.BIT6],	WUENR2,BIT3,	[(INT6)]
 * GPC7(WUI38),		[IER11.BIT6],	WUENR8,BIT6,	[(INT94)]
 * -------------------------------------------------
 * GPD0(WUI0),	    [IER0.BIT1],	WUENR2,BIT0,	[(INT1)]
 * GPD1(WUI1),	    [IER3.BIT7],	WUENR2,BIT1,	[(INT31)]
 * GPD2(WUI4),	    [IER2.BIT1],	WUENR2,BIT4,	[(INT17)]
 * GPD3(WUI62),		[IER14.BIT3],	WUENR11,BIT6,	[(INT115)]
 * GPD4(WUI63),		[IER14.BIT4],	WUENR11,BIT7,	[(INT116)]
 * GPD5(WUI64),		[IER14.BIT5],	WUENR12,BIT0,	[(INT117)]
 * GPD6(WUI65),		[IER14.BIT6],	WUENR12,BIT1,	[(INT118)]
 * GPD7(WUI39),		[IER11.BIT7],	WUENR8,BIT7,	[(INT95)]
 * -------------------------------------------------
 * GPE0(WUI24),		[IER9.BIT0],	WUENR7,BIT0,	[(INT72)]
 * GPE1(WUI25),		[IER9.BIT1],	WUENR7,BIT1,	[(INT73)]
 * GPE2(WUI26),		[IER9.BIT2],	WUENR7,BIT2,	[(INT74)]
 * GPE3(WUI27),		[IER9.BIT3],	WUENR7,BIT3,	[(INT75)]
 * GPE4(WUI66),		[IER14.BIT7],	WUENR12,BIT2,	[(INT119)]
 * GPE5(WUI5),	    [IER0.BIT5],	WUENR4,BIT0,	[(INT5)]
 * GPE6(WUI6),		[IER0.BIT5],	WUENR4,BIT5,	[(INT5)]
 * GPE7(WUI7),		[IER0.BIT5],	WUENR4,BIT6,	[(INT5)]
 * -------------------------------------------------
 * PS2CLK0(GPF0),	[IER0.BIT5],	WUENR1,BIT0,	[(INT5)]
 * GPF0(WUI48),		[IER12.BIT5],	WUENR10,BIT0,	[(INT101)]
 * PS2DAT0(GPF1),   [IER0.BIT5],	WUENR1,BIT1,	[(INT5)]
 * GPF1(WUI49),		[IER12.BIT6],	WUENR10,BIT1,	[(INT102)]
 * GPF2(WUI50),		[IER12.BIT7],	WUENR10,BIT2,	[(INT103)]
 * SMDAT0(GPF3),	[IER0.BIT5],	WUENR4,BIT3,	[(INT5)]
 * GPF3(WUI51),		[IER13.BIT0],	WUENR10,BIT3,	[(INT104)]
 * PS2CLK2(GPF4),   [IER0.BIT5],	WUENR1,BIT4,	[(INT5)]
 * GPF4(WUI20),		[IER6.BIT4],	WUENR6,BIT4,	[(INT52)]
 * PS2DAT2(GPF5),	[IER0.BIT5],	WUENR1,BIT5,	[(INT5)]
 * GPF5(WUI21),		[IER6.BIT5],	WUENR6,BIT5,	[(INT53)]
 * GPF6(WUI22),		[IER6.BIT6],	WUENR6,BIT6,	[(INT54)]
 * SMDAT2(GPF7),    [IER0.BIT5],	WUENR4,BIT7,	[(INT5)]
 * GPF7(WUI23),		[IER6.BIT7],	WUENR6,BIT7,	[(INT55)]
 * -------------------------------------------------
 * GPG0(WUI67),		[IER15.BIT0],	WUENR12,BIT3,	[(INT120)]
 * GPG1(WUI68),		[IER15.BIT1],	WUENR12,BIT4,	[(INT121)]
 * GPG2(WUI69),		[IER15.BIT2],	WUENR12,BIT5,	[(INT122)]
 * GPG6(WUI70),		[IER15.BIT3],	WUENR12,BIT6,	[(INT123)]
 * -------------------------------------------------
 * GPH0(WUI16),		[IER6.BIT0],	WUENR6,BIT0,	[(INT48)]
 * GPH1(WUI17),		[IER6.BIT1],	WUENR6,BIT1,	[(INT49)]
 * GPH2(WUI18),		[IER6.BIT2],	WUENR6,BIT2,	[(INT50)]
 * GPH3(WUI19),		[IER6.BIT3],	WUENR6,BIT3,	[(INT51)]
 * GPH4(WUI40),		[IER10.BIT5],	WUENR9,BIT0,	[(INT85)]
 * GPH5(WUI41),		[IER10.BIT6],	WUENR9,BIT1,	[(INT86)]
 * GPH6(WUI42),		[IER10.BIT7],	WUENR9,BIT2,	[(INT87)]
 * GPH7(WUI79),		[IER18.BIT4],	WUENR13,BIT7,	[(INT148)]
 * -------------------------------------------------
 * GPI0(WUI71),		[IER15.BIT4],	WUENR12,BIT7,	[(INT124)]
 * GPI1(WUI72),		[IER15.BIT5],	WUENR13,BIT0,	[(INT125)]
 * GPI2(WUI73),		[IER15.BIT6],	WUENR13,BIT1,	[(INT126)]
 * GPI3(WUI74),		[IER15.BIT7],	WUENR13,BIT2,	[(INT127)]
 * GPI4(WUI28),		[IER9.BIT4],	WUENR7,BIT4,	[(INT76)]
 * GPI5(WUI29),		[IER9.BIT5],	WUENR7,BIT5,	[(INT77)]
 * GPI6(WUI30),		[IER9.BIT6],	WUENR7,BIT6,	[(INT78)]
 * GPI7(WUI31),		[IER9.BIT7],	WUENR7,BIT7,	[(INT79)]
 * -------------------------------------------------
 * GPJ0(WUI80),		[IER16.BIT0],	WUENR14,BIT0,	[(INT128)]
 * GPJ1(WUI81),		[IER16.BIT1],	WUENR14,BIT1,	[(INT129)]
 * GPJ2(WUI82),		[IER16.BIT2],	WUENR14,BIT2,	[(INT130)]
 * GPJ3(WUI83),		[IER16.BIT3],	WUENR14,BIT3,	[(INT131)]
 * GPJ4(WUI84),		[IER16.BIT4],	WUENR14,BIT4,	[(INT132)]
 * GPJ5(WUI85),		[IER16.BIT5],	WUENR14,BIT5,	[(INT133)]
 * GPJ6(WUI86),		[IER16.BIT6],	WUENR14,BIT6,	[(INT134)]
 * GPJ7(WUI87),		[IER16.BIT7],	WUENR14,BIT7,	[(INT135)]
 * -------------------------------------------------
 * SWUC,		    [IER1.BIT4],	WUENR2,BIT6,	[(INT12)]
 * LPC Access,	    [IER0.BIT5],	WUENR4,BIT2,	[(INT5)]
 * -------------------------------------------------
 * KSI0,		    [IER1.BIT5],	WUENR3,BIT0,	[(INT13)]
 * KSI1,		    [IER1.BIT5],	WUENR3,BIT1,	[(INT13)]
 * KSI2,		    [IER1.BIT5],	WUENR3,BIT2,	[(INT13)]
 * KSI3,		    [IER1.BIT5],	WUENR3,BIT3,	[(INT13)]
 * KSI4,		    [IER1.BIT5],	WUENR3,BIT4,	[(INT13)]
 * KSI5,		    [IER1.BIT5],	WUENR3,BIT5,	[(INT13)]
 * KSI6,		    [IER1.BIT5],	WUENR3,BIT6,	[(INT13)]
 * KSI7,		    [IER1.BIT5],	WUENR3,BIT7,	[(INT13)]
 * -------------------------------------------------
 * KBC_OBE,         [IER0.BIT2],    ,               [(INT2)]
 * PMC/PMC1_OBE,    [IER0.BIT3],    ,               [(INT3)]
 * SMBUS #4,        [IER0.BIT4],    ,               [(INT4)]
 * PWM,             [IER0.BIT7],    ,               [(INT7)]
 * ADC,             [IER1.BIT0],    ,               [(INT8)]
 * SMBUS #1,        [IER1.BIT1],    ,               [(INT9)]
 * SMBUS #2,        [IER1.BIT2],    ,               [(INT10)]
 * KB_SCAN,         [IER1.BIT3],    ,               [(INT11)]
 * CIR,             [IER1.BIT7],    ,               [(INT15)]
 * SMBUS #3,        [IER2.BIT0],    ,               [(INT16)]
 * PS/2 CH2,        [IER2.BIT2],    ,               [(INT18)]
 * PS/2 CH0,        [IER2.BIT4],    ,               [(INT20)]
 * SMFI,            [IER2.BIT6],    ,               [(INT22)]
 * KBC_IBF,         [IER3.BIT0],    ,               [(INT24)]
 * PMC/PMC1_IBF,    [IER3.BIT1],    ,               [(INT25)]
 * PMC2_OBE,        [IER3.BIT2],    ,               [(INT26)]
 * PMC2_IBF,        [IER3.BIT3],    ,               [(INT27)]
 * EGPC,            [IER3,BIT5],    ,               [(INT29)]
 * ET1,             [IER3,BIT6],    ,               [(INT30)]
 * GPINT0,          [IER4,BIT0],    ,               [(INT32)]
 * GPINT1,          [IER4,BIT1],    ,               [(INT33)]
 * GPINT2,          [IER4,BIT2],    ,               [(INT34)]
 * GPINT3,          [IER4,BIT3],    ,               [(INT35)]
 * CIR GPINT,       [IER4,BIT4],    ,               [(INT36)]
 * SSPI,            [IER4,BIT5],    ,               [(INT37)]
 * UART1,           [IER4,BIT6],    ,               [(INT38)]
 * UART2,           [IER4,BIT7],    ,               [(INT39)]
 * RTCT ALARM1,     [IER7,BIT0],    ,               [(INT56)]
 * RTCT ALARM2,     [IER7,BIT1],    ,               [(INT57)]
 * ET2,             [IER7,BIT2],    ,               [(INT58)]
 * PMC2X_OBE,       [IER8,BIT0],    ,               [(INT64)]
 * PMC2X_IBF,       [IER8,BIT1],    ,               [(INT65)]
 * PMC3_OBE,        [IER8,BIT2],    ,               [(INT66)]
 * PMC3_IBF,        [IER8,BIT3],    ,               [(INT67)]
 * PMC4_OBE,        [IER8,BIT4],    ,               [(INT68)]
 * PMC4_IBF,        [IER8,BIT5],    ,               [(INT69)]
 * BRAM,            [IER8,BIT7],    ,               [(INT71)]
 * SMCLK_HOLD,      [IER10,BIT1],   ,               [(INT81)]
 * CEC,             [IER10,BIT2],   ,               [(INT82)]
 * H2RAM,           [IER10,BIT3],   ,               [(INT83)]
 * KB SCAN Valid,   [IER10,BIT4],   ,               [(INT84)]
 * PMC5_OBE,        [IER18,BIT5],   ,               [(INT149)]
 * PMC5_IBF,        [IER18,BIT6],   ,               [(INT150)]
 * VC,              [IER18,BIT7],   ,               [(INT151)]
 * PECI,            [IER19,BIT0],   ,               [(INT152)]
 * eSPI,            [IER19,BIT1],   ,               [(INT153)]
 * eSPIVW,          [IER19,BIT2],   ,               [(INT154)]
 * P80/81,          [IER19,BIT3],   ,               [(INT155)]
 * ET3,             [IER19,BIT5],   ,               [(INT157)]
 * PLL,             [IER19,BIT7],   ,               [(INT159)]
 * UART,            [IER21,BIT6],   ,               [(INT174)]
 * ET4,             [IER21,BIT7],   ,               [(INT175)]
 */

/*
 * The function of enable wakeup from battery plug-in/out
 */
void EnableBatteryWakeEvent(void)
{
	if (GetBat1Status())
	{
		CLEAR_MASK(WUEMR2, BIT2); 	/* Rising-edge trigger for WU_22 */
	}
	else
	{
		SET_MASK(WUEMR2, BIT2);    	/* Falling-edge trigger for WU_22 */
	}

	WUESR2 = BIT2;					/* Write clear for WU_22 */
	//SET_MASK(WUENR2, BIT2);         /* Enable WU_22 wakeup event */
	ISR2 = BIT5;                    /* Write to clear for INT_21 */
	SET_MASK(IER2,BIT5);            /* Enable INT_21interrupt */
}

/*
 * The function of disable wakeup from battery plug-in/out
 */
void DisableBatteryWakeEvent(void)
{
	CLEAR_MASK(IER2,BIT5);          /* Disable INT_21 interrupt */
	ISR2 = BIT5;                    /* Write to clear for INT_21 */
	//CLEAR_MASK(WUENR2, BIT2);       /* Disable WU_22 wakeup event */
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
	KSOL=0x00;
	KSOH1=0x00;

	if (ExtendMatrix)
	{
#if (KSO1617_FORCE_GPIO)
		KSO16CtrlReg = OUTPUT;
		GPOKSO16L;
		KSO17CtrlReg = OUTPUT;
		GPOKSO17L;
#else
		KSOH2=0x00;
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
void EnableITPDWakeEvent(void)
{
	/* PS2 Interface */
	if (IS_MASK_SET(AuxFlags[0], DEVICE_IS_ATTACHED))   /* PS2-0 */
	{
		WUEMR1 |= BIT1;             /* PS2DAT0 */
		WUESR1 = BIT1;              /* Clear WU10 wakeup status */
		WUENR1 |= BIT1;             /* Enable WU10 */
	}

	/* 5120 has no PS2 Channel 1 */
#if 0

	if (IS_MASK_SET(AuxFlags[1], DEVICE_IS_ATTACHED))   /* PS2-1 */
	{
		WUEMR1 |= BIT3;             /* PS2DAT1 */
		WUESR1 = BIT3;              /* Clear WU12 wakeup status */
		WUENR1 |= BIT3;             /* Enable WU12 */
	}

#endif

	if (IS_MASK_SET(AuxFlags[2], DEVICE_IS_ATTACHED))   /* PS2-2 */
	{
		WUEMR1 |= BIT5;             /* PS2DAT2 */
		WUESR1 = BIT5;              /* Clear WU14 wakeup status */
		WUENR1 |= BIT5;             /* Enable WU14 */
	}

	ISR0 = Int_WKINTAD;             /* Clear INT5 interrupt flag */
	SET_MASK(IER0, Int_WKINTAD);    /* Enable INT5 */
}

/*
 * The function of disable wake from internal touchpad
 */
void DisableITPDWakeEvent(void)
{
	CLEAR_MASK(WUENR1, (BIT1 + BIT5));
	WUESR1 = BIT1 + BIT5;           /* Clear PS2 wakeup status */
	CLEAR_MASK(IER0, Int_WKINTAD);  /* Disable INT5 */
	ISR0 = Int_WKINTAD;             /* Clear INT5 interrupt flag */
}

/*
 *
 */
#if (HP_X360_MODEL)
void Enable_WakeFromDisableKB(void)
{
	WUESR10 = BIT6;            		/* Write clear for WU102 */

	if (Read_DISABLEKB())
	{
		CLEAR_MASK(WUEMR10, BIT6);  /* wake-up Rising-edge WU102 for SUSB */
	}
	else
	{
		SET_MASK(WUEMR10, BIT6);    /* wake-up Falling-edge WU102 for SUSB */
	}

	ISR13 = BIT3;       			/* clear int 107 for SUSB */
	IER13|= BIT3;       			/* enable int 107 for SUSB */
}

/*
 *
 */
void Disable_WakeFromDisableKB(void)
{
	CLEAR_MASK(IER13,BIT3);
	ISR13=BIT3;
	WUESR10 = BIT6;
}
#endif

/*
 * The function of enable wake from SLP_S3#
 */
void EnableSLP_S3WakeEvent(void)
{
#if (!ESPI_INTERFACE_SUPPORT)
	WUESR7 = BIT3;
	//WUENR7 |= BIT3;

	if (Read_SUSB())
	{
		SET_MASK(WUEMR7, BIT3);    /* wake-up Falling-edge WU99 for SUSB */
	}
	else
	{
		CLEAR_MASK(WUEMR7, BIT3);  /* wake-up Rising-edge WU99 for SUSB */
	}

	ISR9 = BIT3;
	IER9|= BIT3;
#endif
}

/*
 * The function of disable wake from SLP_S3#
 */
void DisableSLP_S3WakeEvent(void)
{
#if (!ESPI_INTERFACE_SUPPORT)
	CLEAR_MASK(IER9,BIT3);
	ISR9=BIT3;
	WUESR7= BIT3;
#endif
}

/*
 * The function of enable wake from SLP_S4#
 */
void EnableSLP_S4WakeEvent(void)
{
#if (!ESPI_INTERFACE_SUPPORT)
	WUESR2 = BIT0;
	//WUENR2 |= BIT0;

	if (Read_SUSC())
	{
		SET_MASK(WUEMR2, BIT0);     /* wake-up Falling-edge WU20 for SUSC */
	}
	else
	{
		CLEAR_MASK(WUEMR2, BIT0);   /* wake-up Rising-edge WU20 for SUSC */
	}

	ISR0 = BIT1;
	IER0|= BIT1;
#endif
}

/*
 * The function of disable wake from SLP_S4#
 */
void DisableSLP_S4WakeEvent(void)
{
#if (!ESPI_INTERFACE_SUPPORT)
	CLEAR_MASK(IER0,BIT1);
	ISR0=BIT1;
	//CLEAR_MASK(WUENR2, BIT0);
	WUESR2 = BIT0;
#endif
}

/*
 * The function of enable wake from HWPG
 */
void EnableHWPGWakeEvent(void)
{
	WUESR9 = BIT1;
	//WUENR9 |= BIT1;

	if (Read_HWPG())
	{
		SET_MASK(WUEMR9, BIT1);     /* wake-up Falling-edge WU89 for HWPG */
	}
	else
	{
		CLEAR_MASK(WUEMR9, BIT1);   /* wake-up Rising-edge WU89 for HWPG */
	}

	ISR10 = BIT6;
	IER10|= BIT6;
}

/*
 * The function of disable wake from HWPG
 */
void DisableHWPGWakeEvent(void)
{
	CLEAR_MASK(IER10,BIT6);
	ISR10=BIT6;
	//CLEAR_MASK(WUENR9, BIT1);
	WUESR9 = BIT1;
}


#if (TYPEC_PD_SUPPORT)
/*
 * The function of enable wake from PD1 Alert
 */
void EnablePD1AlertWakeEvent(void)
{
	WUESR8 = BIT5;;
	SET_MASK(WUEMR8, BIT5);    		/* wake-up Falling-edge WU85 */
	ISR11 = BIT5;
	IER11|= BIT5;
}

/*
 * The function of disable wake from PD1 Alert
 */
void DisablePD1AlertWakeEvent(void)
{
	CLEAR_MASK(IER11,BIT5);
	ISR11 = BIT5;
	WUESR8 = BIT5;
}

#endif

/*
 * The function of enable wake from Power Button
 */
void EnablePowerButtonWakeEvent(void)
{
	WUESR2 = BIT5;
	//WUENR2 |= BIT5;
	SET_MASK(WUEMR2, BIT5);    		/* wake-up Falling-edge WU115 */
	ISR1 = BIT6;
	IER1|= BIT6;
}

/*
 * The function of disable wake from Power Button
 */
void DisablePowerButtonWakeEvent(void)
{
	GPCRB3 = INPUT;
	CLEAR_MASK(IER1,BIT6); //
	ISR1=BIT6;
	WUESR2 = BIT5;
}

/*
 * The function of enable wake from AC Adapter plug-in/out
 */
void EnableAdapterWakeEvent(void)
{
	WUESR12 = BIT2;

	if (Read_ACIN())
	{
		SET_MASK(WUEMR12, BIT2);    /* wake-up Falling-edge WU115 */
	}
	else
	{
		CLEAR_MASK(WUEMR12, BIT2);  /* wake-up Falling-edge WU115 */
	}

	ISR14 = BIT7;
	IER14|= BIT7;
}

/*
 * The function of disable wake from AC Adapter plug-in/out
 */
void DisableAdapterWakeEvent(void)
{
	CLEAR_MASK(IER14,BIT7);
	ISR14=BIT7;
	WUESR12 = BIT2;
}

/*
 * The function of enable wake from Lid open/close
 */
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

	ISR13 = BIT3;
	IER13|= BIT3;
}

/*
 * The function of disable wake from Lid open/close
 */
void DisableLidWakeEvent(void)
{
	CLEAR_MASK(IER13,BIT3);
	ISR13=BIT3;
	WUESR10 = BIT6;
}

#if (EC_ELPM_SUPPORT)
/*
 * The function of enable wake from ELPM
 */
void Enable_WakeFromLPM_WAKE_EC(void)
{
	WUESR10 = BIT5;

	if (IS_LPM_WAKE_EC_ON()) 		/* is LPM_WAKE_EC low */
	{
		CLEAR_MASK(WUEMR10, BIT5);  /* 0 :  wake-up Rising-edge */
	}
	else
	{
		SET_MASK(WUEMR10, BIT5);    /* 1 :  wake-up Falling-edge */
	}

	ISR13 = BIT2;
	IER13|= BIT2;
}

/*
 * The function of disable wake from ELPM
 */
void Disable_WakeFromLPM_WAKE_EC(void)
{
	CLEAR_MASK(IER13,BIT2);
	ISR13=BIT2;
	WUESR10 = BIT5;
}
#endif /* (EC_ELPM_SUPPORT) */

/*
 * The function of enable wake from Touchpad Interrupt
 */
void EnableITPIntWakeEvent(void)
{
	u8TP_WAKE_STATUS = 0;
	WUESR9 = BIT0;
	SET_MASK(WUEMR9, BIT0);    	/* 1 :  wake-up Falling-edge */
	ISR10 = BIT5;
	IER10|= BIT5;
}

/*
 * The function of disable wake from Touchpad Interrupt
 */
void DisableITPIntWakeEvent(void)
{
	CLEAR_MASK(IER10,BIT5); //
	ISR10=BIT5;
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
		if (IS_MASK_CLEAR(u8Event_Status,evt_lid) && IS_MASK_SET(u8EC_PState_Wake,ec_tpd_wake))
		{
			/* LID open */
			if (!u8TP_WAKE_STATUS2)
			{
				if (u8TP_WAKE_STATUS)
				{
					u8TP_WAKE_STATUS2 = 1;
					u8TP_WAKE_STATUS = 0;
					SET_MASK(u8Sys_Wake_Source,tpd_wake);
					#ifdef AMD_MODERNSTANDBY_S3
					WakeUpReasonFIFO(u8Sys_Wake_Source);
					PulseSBPowerButton(T_MS_WAKE_AMD);
					#else
					PulseSBPowerButton(T_MS_WAKE);
					#endif
				}
				else if (READ_TP_INT())
				{
					u8TP_WAKE_STATUS2 = 2;
					u8TP_WAKE_STATUS = 0;
					SET_MASK(u8Sys_Wake_Source,tpd_wake);
					#ifdef AMD_MODERNSTANDBY_S3
					WakeUpReasonFIFO(u8Sys_Wake_Source);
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
//------------------------------------------------------------------------------
// The function of enabling WU4
//------------------------------------------------------------------------------
void Enable_WUI4(void)
{
	CLEAR_MASK(u8EVT_Status1,LPCReset);
	GPCRD2 = ALT;
	SET_MASK(WUEMR2, BIT4);     // Falling-edge trigger WUI4
	WUESR2 = BIT4;
	//SET_MASK(WUENR2, BIT4);     // Enable WUI4
	SET_MASK(IELMR2, BIT1);     // Edge triggered
	//SET_MASK(ISR2,BIT1);      // Write to clear WU4 interrupt
	ISR2 = BIT1;                // Write to clear WU4 interrupt
	SET_MASK(IER2,BIT1);        // Enable WU4 interrupt
}

//------------------------------------------------------------------------------
// The function of disable WU4
//------------------------------------------------------------------------------
void Disable_WUI4(void)
{
	CLEAR_MASK(u8EVT_Status1,LPCReset);
	GPCRD2 = INPUT;
	CLEAR_MASK(IER2,BIT1);      // Disable WU4 interrupt
	//SET_MASK(ISR2,BIT1);      // Write to clear WU4 interrupt
	ISR2 = BIT1;                // Write to clear WU4 interrupt
	//CLEAR_MASK(WUENR2, BIT4);   // Disable WUI4
	WUESR2 = BIT4;
}
#endif

#if (PLTRST_WUI63_Support)
//------------------------------------------------------------------------------
// The function of enabling
//------------------------------------------------------------------------------
void Enable_WUI63(void)
{
	CLEAR_MASK(u8EVT_Status1,LPCReset);
	GPCRD4 = ALT;
	SET_MASK(WUEMR11, BIT7);     // Falling-edge trigger WUI4
	WUESR11 = BIT7;
	SET_MASK(IELMR14, BIT4);     // Edge triggered
	ISR14 = BIT4;                // Write to clear WU4 interrupt
	SET_MASK(IER14,BIT4);        // Enable WU4 interrupt
}

//------------------------------------------------------------------------------
// The function of disable WU4
//------------------------------------------------------------------------------
void Disable_WUI63(void)
{
	CLEAR_MASK(u8EVT_Status1,LPCReset);
	GPCRD4 = INPUT;
	CLEAR_MASK(IER14,BIT4);      // Disable WU4 interrupt
	ISR14 = BIT4;                // Write to clear WU4 interrupt
	WUESR11 = BIT7;
}
#endif /* (PLTRST_WUI63_Support) */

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
 * Hook WKO[20]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT1_WKO20(void)
{
#if defined(CONFIG_ESPI_INTERFACE) && defined(CONFIG_ESPI_NON_VIRTUAL_WIRE)
	CLEAR_MASK(IER0, Int_WKO20);
	ISR0 = Int_WKO20;
	WUESR2 = 0x01;
	plt_rst_interrupt_trigger();
	SET_MASK(IER0, Int_WKO20);
#endif /* CONFIG_ESPI_INTERFACE && CONFIG_ESPI_NON_VIRTUAL_WIRE*/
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
	CLEAR_MASK(IER0,Int_SMBUS3);
	ISR0 = Int_SMBUS3;
	u8Service_SMBus4=SMBus_NeedService;
	F_Service_SMBUS=1;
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
	CLEAR_MASK(IER1,Int_SMBUS0);
	//SET_MASK(ISR1,Int_SMBUS0);
	ISR1 = Int_SMBUS0;
	u8Service_SMBus1=SMBus_NeedService;
	F_Service_SMBUS=1;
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
	CLEAR_MASK(IER1,Int_SMBUS1);
	//SET_MASK(ISR1,Int_SMBUS1);
	ISR1 = Int_SMBUS1;
	u8Service_SMBus2=SMBus_NeedService;
	F_Service_SMBUS=1;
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
}

/**
 * ****************************************************************************
 * Hook WKO[25]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT14_WKO25(void)
{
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
	CLEAR_MASK(IER2,Int_SMBUS2);
	//SET_MASK(ISR2,Int_SMBUS2);
	ISR2 = Int_SMBUS2;
	u8Service_SMBus3=SMBus_NeedService;
	F_Service_SMBUS=1;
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
void ISR_CODE_OEM Hook_IRQ_INT17_WKO24(void)
{
#if !defined(CONFIG_ESPI_INTERFACE) && !defined(CONFIG_ESPI_NON_VIRTUAL_WIRE)
	CLEAR_MASK(IER2, Int_WKO24);
	ISR2 = Int_WKO24;
	WUESR2 = 0x10;
	SET_MASK(IER2, Int_WKO24);
#endif /* !CONFIG_ESPI_INTERFACE && !CONFIG_ESPI_NON_VIRTUAL_WIRE*/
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
void ISR_CODE_OEM Hook_IRQ_INT21_WKO22(void)
{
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
	BYTE i = 0;
#if (EC_RTC_TIMER_SUPPORT)
	CLEAR_MASK(IER7, Int_ET2Intr); 	/* Disable external timer 2 interrupt */
	ISR7 = Int_ET2Intr;				/* Write to clear external timer 2 interrupt */

	/* Exit if time is being set via ECRAM commands */
	if (IS_MASK_SET(u8PsTime_Status,PS_DisableTimeOfDay))
	{
		SET_MASK(IER7, Int_ET2Intr);	/* Enable external timer 2 interrupt */
		return;
	}

	if (ET2CNTLH2R==0x00)
	{
		u8PsTime_Second ++; 		/* 1 sec time */
		GetPeakShiftState();
	}
	else
	{
		if (u8RTC_TimeBase_Changed==0x00)
		{
			u8PsTime_Second +=30;	  /* 30 sec time */
		}
		else
		{
			u8RTC_TimeBase_Changed=0x00;
			u8PsTime_Second ++; 	  /* 1 sec time */
		}
	}

#if (EC_RTC_TIMER_CAL_SUPPORT)

	if (SystemIsS5 || SystemIsDS5)	/* S5 */
	{
		if (IS_MASK_SET(u8RTC_Misc,EC_RTC_Add))
		{
			u8PsTime_Second+=u8RTC_Cal_Offset;
			CLEAR_MASK(u8RTC_Misc,EC_RTC_Add);
		}

		if (IS_MASK_SET(u8RTC_Misc,EC_RTC_Sub))
		{
			if (u8PsTime_Second>u8RTC_Cal_Offset)
			{
				u8PsTime_Second-=u8RTC_Cal_Offset;
				CLEAR_MASK(u8RTC_Misc,EC_RTC_Sub);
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

	if (i)
	{
		ET2CNTLH2R = u8RTC_30Sec_H2R;
		ET2CNTLHR = u8RTC_30Sec_HR;
		ET2CNTLLR = u8RTC_30Sec_LR; /* Re-load 30sec timer */
		u8RTC_TimeBase_Changed = 0; 	/* IOIC */
		//u8RTC_Sec +=30;
	}
	else
	{
		/* protect ET2 setting less then 500 msec modify to default. */
#if (EC_EXT2_WA)
		if ((u8ET2_Reg_H < 0x70)||(u8ET2_Reg_H > 0x90))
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
		ET2CNTLLR = u8ET2_Reg_L;	/* Re-load 1sec timer */
	}

	if (u8PsTime_Second >= 60)		  /* 1 min time */
	{
		u8PsTime_Second %= 60;
		u8PsTime_Minute ++;
		u16PsTime_MinuteOfDay++;	   /* Increment minute of the day (0 to 1439) */

		if (IS_MASK_SET(u8RTC_Misc,EC_RTC_Calibrating))
		{
			u8Mins_Calibration++;

			if (u8Mins_Calibration==60)
			{
				u8Mins_Calibration=0x00;

				if (u8Hours_Calibration!=0xFF)
				{
					u8Hours_Calibration++;
				}

				ECQEvent(Q_UPDATE_RTC, SCIMODE_NORMAL);
				SET_MASK(u8RTC_Misc,EC_RTC_QEventUpdate);
				//SysRamDebug(0x31);
			}
			else if (u8Mins_Calibration==30)
			{
				if (IS_MASK_CLEAR(u8RTC_Misc,EC_RTC_Calibrated))
				{
					ECQEvent(Q_UPDATE_RTC, SCIMODE_NORMAL);
					SET_MASK(u8RTC_Misc,EC_RTC_QEventUpdate);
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
	if (IS_MASK_SET(u8RTC_Misc,EC_RTC_Calibrating))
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
 * Hook WKO[71]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT73_WKO71(void)
{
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
 * Hook WKO[73]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT75_WKO73(void)
{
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
void ISR_CODE_OEM Hook_IRQ_INT84_Null(void)
{
}

/**
 * ****************************************************************************
 * Hook WKO[88]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT85_WKO88(void)
{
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
 * Hook WKO[84]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT92_WKO84(void)
{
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
 * Hook WKO[86]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT94_WKO86(void)
{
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
 * Hook WKO[101]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT106_WKO101(void)
{
	CLEAR_MASK(IER13, BIT2);
	ISR13 = BIT2;
	WUESR10 = BIT5;
#ifdef HP_CONNECTEDSTANDBY
	//if(xEC_HostCSFlg)
	{
		u8Internal_CS_Flag = FALSE;
		u16EC_CS_Wake_Source |= evt_anykey;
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
void ISR_CODE_OEM Hook_IRQ_INT107_WKO102(void)
{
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
 * Hook WKO[104]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT109_WKO104(void)
{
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
void ISR_CODE_OEM Hook_IRQ_INT116_WKO111(void)
{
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
 * Hook WKO[114]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE_OEM Hook_IRQ_INT119_WKO114(void)
{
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

	if (u8Host_CS_Flag)
	{
		SET_MASK(u16EC_CS_Wake_Source,evt_ext_Timer);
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

