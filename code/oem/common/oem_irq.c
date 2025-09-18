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
 * SOURCE,	WUI_bit,	WUEMRn,		WUESRn,		WUENRn,		Int_bit, 		IERn, 	ISRn,	SOURCE
 * -----------------------------------------------------------------------------------------------------------
 * WU10,    BIT0,      	WUEMR1, 	WUESR1, 	WUENR1,     Int_WKINTAD, 	IER0, 	ISR0,  	PS2CLK0     (INT5)
 * WU11,    BIT1,      	WUEMR1, 	WUESR1, 	WUENR1,     Int_WKINTAD, 	IER0, 	ISR0,  	PS2DAT0     (INT5)
 * WU12,    BIT2,      	WUEMR1, 	WUESR1, 	WUENR1,     Int_WKINTAD, 	IER0, 	ISR0,  	Reserved    (None)
 * WU13,    BIT3,      	WUEMR1, 	WUESR1, 	WUENR1,     Int_WKINTAD, 	IER0, 	ISR0,  	Reserved    (None)
 * WU14,    BIT4,      	WUEMR1, 	WUESR1, 	WUENR1,     Int_WKINTAD, 	IER0, 	ISR0,  	Reserved    (None)
 * WU15,    BIT5,      	WUEMR1, 	WUESR1, 	WUENR1,     Int_WKINTAD, 	IER0, 	ISR0,  	Reserved    (None)
 * WU16,    BIT6,      	WUEMR1, 	WUESR1, 	WUENR1,     Int_WKINTAD, 	IER0, 	ISR0,  	Reserved    (None)
 * WU17,    BIT7,      	WUEMR1, 	WUESR1, 	WUENR1,     Int_WKINTAD, 	IER0, 	ISR0,  	Reserved    (None)
 * WU20,    BIT0,      	WUEMR2, 	WUESR2, 	Reserved,   Int_WKO20, 		IER0, 	ISR0,  	WUI0_GPD0   (INT1)
 * WU21,    BIT1,      	WUEMR2, 	WUESR2, 	Reserved,   Int_WKO21, 		IER3, 	ISR3,  	WUI1_GPD1   (INT31)
 * WU22,    BIT2,      	WUEMR2, 	WUESR2, 	Reserved,   Int_WKO22, 		IER2, 	ISR2,  	WUI2_GPC4   (INT21)
 * WU23,    BIT3,      	WUEMR2, 	WUESR2, 	Reserved,   Int_WKO23, 		IER0, 	ISR0,  	WUI3_GPC6   (INT6)
 * WU24,    BIT4,      	WUEMR2, 	WUESR2, 	Reserved,   Int_WKO24, 		IER2, 	ISR2,  	WUI4_GPD2   (INT17)
 * WU25,    BIT5,      	WUEMR2, 	WUESR2, 	Reserved,   Int_WKO25, 		IER1, 	ISR1,  	PWRSW_GPB3  (INT14)
 * WU26,    BIT6,      	WUEMR2, 	WUESR2, 	Reserved,   Int_WKO26, 		IER1, 	ISR1,  	SWUC Wake   (INT12)
 * WU27,    BIT7,      	                                                     		  		Reserved    (None)
 * WU30,    BIT0,      	WUEMR3, 	WUESR3, 	WUENR3,		Int_WKINTC, 	IER1, 	ISR1,  	KSI[0]      (INT13)
 * WU31,    BIT1,      	WUEMR3, 	WUESR3, 	WUENR3,		Int_WKINTC, 	IER1, 	ISR1,  	KSI[1]      (INT13)
 * WU32,    BIT2,      	WUEMR3, 	WUESR3, 	WUENR3,		Int_WKINTC, 	IER1, 	ISR1,  	KSI[2]      (INT13)
 * WU33,    BIT3,      	WUEMR3, 	WUESR3, 	WUENR3,		Int_WKINTC, 	IER1, 	ISR1,  	KSI[3]      (INT13)
 * WU34,    BIT4,      	WUEMR3, 	WUESR3, 	WUENR3,		Int_WKINTC, 	IER1, 	ISR1,  	KSI[4]      (INT13)
 * WU35,    BIT5,      	WUEMR3, 	WUESR3, 	WUENR3,		Int_WKINTC, 	IER1, 	ISR1,  	KSI[5]      (INT13)
 * WU36,    BIT6,      	WUEMR3, 	WUESR3, 	WUENR3,		Int_WKINTC, 	IER1, 	ISR1,  	KSI[6]      (INT13)
 * WU37,    BIT7,      	WUEMR3, 	WUESR3, 	WUENR3,		Int_WKINTC, 	IER1, 	ISR1,  	KSI[7]      (INT13)
 * WU40,    BIT0,      	WUEMR4, 	WUESR4, 	WUENR4,		Int_WKINTAD,	IER0, 	ISR0,  	WUI5_GPE5   (INT5 & INT163)
 * WU41,    BIT1,      	WUEMR4, 	WUESR4, 	WUENR4,		Int_WKINTAD,	IER0, 	ISR0,  	CRX0/CRX1   (INT5)
 * WU42,    BIT2,      	WUEMR4, 	WUESR4, 	WUENR4,		Int_WKINTAD,	IER0, 	ISR0,  	LPC Access  (INT5)
 * WU43,    BIT3,      	WUEMR4, 	WUESR4, 	WUENR4,		Int_WKINTAD,	IER0, 	ISR0,  	SMDAT0      (INT5)
 * WU44,    BIT4,      	WUEMR4, 	WUESR4, 	WUENR4,		Int_WKINTAD,	IER0, 	ISR0,  	SMDAT1      (INT5)
 * WU45,    BIT5,      	WUEMR4, 	WUESR4, 	WUENR4,		Int_WKINTAD,	IER0, 	ISR0,  	WUI6_GPE6   (INT5 & INT166)
 * WU46,    BIT6,      	WUEMR4, 	WUESR4, 	WUENR4,		Int_WKINTAD,	IER0, 	ISR0,  	WUI7_GPE7   (INT5 & INT168)
 * WU47,    BIT7,      	WUEMR4, 	WUESR4, 	WUENR4,		Int_WKINTAD,	IER0, 	ISR0,  	SMDAT2      (INT5)
 * WU50,    BIT0,      	                                                       				Reserved    (None)
 * WU51,    BIT1,      	                                                       				Reserved    (None)
 * WU52,    BIT2,      	                                                       				Reserved    (None)
 * WU53,    BIT3,      	                                                       				Reserved    (None)
 * WU54,    BIT4,      	                                                       				Reserved    (None)
 * WU55,    BIT5,      	                                                       				Reserved    (None)
 * WU56,    BIT6,      	                                                       				Reserved    (None)
 * WU57,    BIT7,      	                                                       				Reserved    (None)
 * WU60,    BIT0,      	WUEMR6, 	WUESR6, 	Reserved,	Int_WKO60,		IER6, 	ISR6,  	WUI16_GPH0  (INT48)
 * WU61,    BIT1,      	WUEMR6, 	WUESR6, 	Reserved,	Int_WKO61,		IER6, 	ISR6,  	WUI17_GPH1  (INT49)
 * WU62,    BIT2,      	WUEMR6, 	WUESR6, 	Reserved,	Int_WKO62,		IER6, 	ISR6,  	WUI18_GPH2  (INT50)
 * WU63,    BIT3,      	WUEMR6, 	WUESR6, 	Reserved,	Int_WKO63,		IER6, 	ISR6,  	WUI19_GPH3  (INT51)
 * WU64,    BIT4,      	WUEMR6, 	WUESR6, 	Reserved,	Int_WKO64,		IER6, 	ISR6,  	WUI20_GPF4  (INT52)
 * WU65,    BIT5,      	WUEMR6, 	WUESR6, 	Reserved,	Int_WKO65,		IER6, 	ISR6,  	WUI21_GPF5  (INT53)
 * WU66,    BIT6,      	WUEMR6, 	WUESR6, 	Reserved,	Int_WKO66,		IER6, 	ISR6,  	WUI22_GPF6  (INT54)
 * WU67,    BIT7,      	WUEMR6, 	WUESR6, 	Reserved,	Int_WKO67,		IER6, 	ISR6,  	WUI23_GPF7  (INT55)
 * WU70,    BIT0,      	WUEMR7, 	WUESR7, 	Reserved,	Int_WKO70,		IER9, 	ISR9,  	WUI24_GPE0  (INT72)
 * WU71,    BIT1,      	WUEMR7, 	WUESR7, 	Reserved,	Int_WKO71,		IER9, 	ISR9,  	WUI25_GPE1  (INT73)
 * WU72,    BIT2,      	WUEMR7, 	WUESR7, 	Reserved,	Int_WKO72,		IER9, 	ISR9,  	WUI26_GPE2  (INT74)
 * WU73,    BIT3,      	WUEMR7, 	WUESR7, 	Reserved,	Int_WKO73,		IER9, 	ISR9,  	WUI27_GPE3  (INT75)
 * WU74,    BIT4,      	WUEMR7, 	WUESR7, 	Reserved,	Int_WKO74,		IER9, 	ISR9,  	WUI28_GPI4  (INT76)
 * WU75,    BIT5,      	WUEMR7, 	WUESR7, 	Reserved,	Int_WKO75,		IER9, 	ISR9,  	WUI29_GPI5  (INT77)
 * WU76,    BIT6,      	WUEMR7, 	WUESR7, 	Reserved,	Int_WKO76,		IER9, 	ISR9,  	WUI30_GPI6  (INT78)
 * WU77,    BIT7,      	WUEMR7, 	WUESR7, 	Reserved,	Int_WKO77,		IER9, 	ISR9,  	WUI31_GPI7  (INT79)
 * WU80,    BIT0,      	WUEMR8, 	WUESR8, 	Reserved,	Int_WKO80,		IER11,	ISR11,  WUI32_GPA3  (INT88)
 * WU81,    BIT1,      	WUEMR8, 	WUESR8, 	Reserved,	Int_WKO81,		IER11,	ISR11,  WUI33_GPA4  (INT89)
 * WU82,    BIT2,      	WUEMR8, 	WUESR8, 	Reserved,	Int_WKO82,		IER11,	ISR11,  WUI34_GPA5  (INT90)
 * WU83,    BIT3,      	WUEMR8, 	WUESR8, 	Reserved,	Int_WKO83,		IER11,	ISR11,  WUI35_GPA6  (INT91)
 * WU84,    BIT4,      	WUEMR8, 	WUESR8, 	Reserved,	Int_WKO84,		IER11,	ISR11,  WUI36_GPB2  (INT92)
 * WU85,    BIT5,      	WUEMR8, 	WUESR8, 	Reserved,	Int_WKO85,		IER11,	ISR11,  WUI37_GPC0  (INT93)
 * WU86,    BIT6,      	WUEMR8, 	WUESR8, 	Reserved,	Int_WKO86,		IER11,	ISR11,  WUI38_GPC7  (INT94)
 * WU87,    BIT7,      	WUEMR8, 	WUESR8, 	Reserved,	Int_WKO87,		IER11,	ISR11,  WUI39_GPD7  (INT95)
 * WU88,    BIT0,      	WUEMR9, 	WUESR9, 	Reserved,	Int_WKO88,		IER10,	ISR10,  WUI40_GPH4 	(INT85)
 * WU89,    BIT1,      	WUEMR9, 	WUESR9, 	Reserved,	Int_WKO89,		IER10,	ISR10,  WUI41_GPH5 	(INT86)
 * WU90,    BIT2,      	WUEMR9, 	WUESR9, 	Reserved,	Int_WKO90,		IER10,	ISR10,  WUI42_GPH6 	(INT87)
 * WU91,    BIT3,      	WUEMR9, 	WUESR9, 	Reserved,	Int_WKO91,		IER12,	ISR12,  WUI43_GPA0 	(INT96)
 * WU92,    BIT4,      	WUEMR9, 	WUESR9, 	Reserved,	Int_WKO92,		IER12,	ISR12,  WUI44_GPA1 	(INT97)
 * WU93,    BIT5,      	WUEMR9, 	WUESR9, 	Reserved,	Int_WKO93,		IER12,	ISR12,  WUI45_GPA2 	(INT98)
 * WU94,    BIT6,      	                                                      				Reserved   	(None)
 * WU95,    BIT7,      	WUEMR9, 	WUESR9, 	Reserved,	Int_WKO95,		IER12,	ISR12,  WUI47_GPC2 	(INT100)
 * WU96,   	BIT0,      	WUEMR10,	WUESR10,	Reserved,	Int_WKO96,		IER12,	ISR12,  WUI48_GPF0  (INT101)
 * WU97,   	BIT1,      	WUEMR10,	WUESR10,	Reserved,	Int_WKO97,		IER12,	ISR12,  WUI49_GPF1  (INT102)
 * WU98,   	BIT2,      	WUEMR10,	WUESR10,	Reserved,	Int_WKO98,		IER12,	ISR12,  WUI50_GPF2  (INT103)
 * WU99,   	BIT3,      	WUEMR10,	WUESR10,	Reserved,	Int_WKO99,		IER13,	ISR13,  WUI51_GPF3  (INT104)
 * WU100,   BIT4,      	WUEMR10,	WUESR10,	Reserved,	Int_WKO100,		IER13,	ISR13,  WUI52_GPA7  (INT105)
 * WU101,   BIT5,      	WUEMR10,	WUESR10,	Reserved,	Int_WKO101,		IER13,	ISR13,  WUI53_GPB0  (INT106)
 * WU102,   BIT6,      	WUEMR10,	WUESR10,	Reserved,	Int_WKO102,		IER13,	ISR13,  WUI54_GPB1  (INT107)
 * WU103,   BIT7,      	WUEMR10,	WUESR10,	Reserved,	Int_WKO103,		IER13,	ISR13,  WUI55_GPB3  (INT108)
 * WU104,   BIT0,      	WUEMR11,	WUESR11,	Reserved,	Int_WKO104, 	IER13, 	ISR13,  WUI56_GPB5  (INT109)
 * WU105,   BIT1,      	WUEMR11,	WUESR11,	Reserved,	Int_WKO105, 	IER13, 	ISR13,  WUI57_GPB6  (INT110)
 * WU106,   BIT2,      	                                                     				Reserved    (None)
 * WU107,   BIT3,      	WUEMR11,	WUESR11,	Reserved,	Int_WKO107, 	IER14, 	ISR14,  WUI59_GPC1  (INT112)
 * WU108,   BIT4,      	WUEMR11,	WUESR11,	Reserved,	Int_WKO108, 	IER14, 	ISR14,  WUI60_GPC3  (INT113)
 * WU109,   BIT5,      	WUEMR11,	WUESR11,	Reserved,	Int_WKO109, 	IER14, 	ISR14,  WUI61_GPC5  (INT114)
 * WU110,   BIT6,      	WUEMR11,	WUESR11,	Reserved,	Int_WKO110, 	IER14, 	ISR14,  WUI62_GPD3  (INT115)
 * WU111,   BIT7,      	WUEMR11,	WUESR11,	Reserved,	Int_WKO111, 	IER14, 	ISR14,  WUI63_GPD4  (INT116)
 * WU112,   BIT0,      	WUEMR12,	WUESR12,	Reserved,	Int_WKO112, 	IER14, 	ISR14,  WUI64_GPD5  (INT117)
 * WU113,   BIT1,      	WUEMR12,	WUESR12,	Reserved,	Int_WKO113, 	IER14, 	ISR14,  WUI65_GPD6  (INT118)
 * WU114,   BIT2,      	WUEMR12,	WUESR12,	Reserved,	Int_WKO114, 	IER14, 	ISR14,  WUI66_GPE4  (INT119)
 * WU115,   BIT3,      	WUEMR12,	WUESR12,	Reserved,	Int_WKO115, 	IER15, 	ISR15,  WUI67_GPG0  (INT120)
 * WU116,   BIT4,      	WUEMR12,	WUESR12,	Reserved,	Int_WKO116, 	IER15, 	ISR15,  WUI68_GPG1  (INT121)
 * WU117,   BIT5,      	WUEMR12,	WUESR12,	Reserved,	Int_WKO117, 	IER15, 	ISR15,  WUI69_GPG2  (INT122)
 * WU118,   BIT6,      	WUEMR12,	WUESR12,	Reserved,	Int_WKO118, 	IER15, 	ISR15,  WUI70_GPG6  (INT123)
 * WU119,   BIT7,      	WUEMR12,	WUESR12,	Reserved,	Int_WKO119, 	IER15, 	ISR15,  WUI71_GPI0  (INT124)
 * WU120,   BIT0,      	WUEMR13,	WUESR13,	Reserved,	Int_WKO120, 	IER15, 	ISR15,  WUI72_GPI1  (INT125)
 * WU121,   BIT1,      	WUEMR13,	WUESR13,	Reserved,	Int_WKO121, 	IER15, 	ISR15,  WUI73_GPI2  (INT126)
 * WU122,   BIT2,      	WUEMR13,	WUESR13,	Reserved,	Int_WKO122, 	IER15, 	ISR15,  WUI74_GPI3  (INT127)
 * WU123,   BIT3,      	                                                       				Reserved    (None)
 * WU124,   BIT4,      	                                                       				Reserved    (None)
 * WU125,   BIT5,      	                                                       				Reserved    (None)
 * WU126,   BIT6,      	                                                       				Reserved    (None)
 * WU127,   BIT7,      	WUEMR13,	WUESR13,	Reserved,	Int_WKO127, 	IER18, 	ISR18,  WUI79_GPH7  (INT148)
 * WU128,   BIT0,      	WUEMR14,	WUESR14,	Reserved,	Int_WKO128, 	IER16, 	ISR16,  WUI80_GPJ0  (INT128)
 * WU129,   BIT1,      	WUEMR14,	WUESR14,	Reserved,	Int_WKO129, 	IER16, 	ISR16,  WUI81_GPJ1  (INT129)
 * WU130,   BIT2,      	                                                     				Reserved    (None)
 * WU131,   BIT3,      	WUEMR14,	WUESR14,	Reserved,	Int_WKO131, 	IER16, 	ISR16,  WUI83_GPJ3  (INT131)
 * WU132,   BIT4,      	WUEMR14,	WUESR14,	Reserved,	Int_WKO132, 	IER16, 	ISR16,  WUI84_GPJ4  (INT132)
 * WU133,   BIT5,      	WUEMR14,	WUESR14,	Reserved,	Int_WKO133, 	IER16, 	ISR16,  WUI85_GPJ5  (INT133)
 * WU134,   BIT6,      	WUEMR14,	WUESR14,	Reserved,	Int_WKO134, 	IER16, 	ISR16,  WUI86_GPJ6  (INT134)
 * WU135,   BIT7,      	WUEMR14,	WUESR14,	Reserved,	Int_WKO135, 	IER16, 	ISR16,  WUI87_GPJ7  (INT135)
 */

/*
 * The functions to enable or disable wakeup from battery plug-in/out events.
 * WU22,    BIT2,      	WUEMR2, 	WUESR2, 	Reserved,   Int_WKO22, 		IER2, 	ISR2,  	WUI2_GPC4   (INT21)
 */
/**
 * @brief Enables the battery wake event interrupt based on battery status.
 *
 * This function configures the wake-up event for the battery by setting the trigger
 * edge (rising or falling) depending on the current battery status. It then clears
 * any pending wake-up and interrupt status for WU_22/INT_21 and enables the interrupt.
 *
 * - If the battery is present (`GetBat1Status()` returns true), sets a rising-edge trigger.
 * - If the battery is not present, sets a falling-edge trigger.
 * - Clears the wake-up event and interrupt status for WU_22/INT_21.
 * - Enables the INT_21 interrupt.
 */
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

/**
 * @brief Disables the battery wake event by clearing the relevant interrupt and wakeup event flags.
 *
 * This function performs the following actions:
 * - Disables the INT_21 interrupt by clearing its mask in the IER2 register.
 * - Clears the interrupt status for INT_21 by writing to the ISR2 register.
 * - (Optionally) Disables the WU_22 wakeup event by clearing its mask in the WUENR2 register (currently commented out).
 * - Clears the wakeup event status for WU_22 by writing to the WUESR2 register.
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
 * The functions to enable or disable wakeup from keyboard press.
 */
/**
 * @brief Enables the IKB (keyboard) wake event by configuring the necessary hardware registers.
 *
 * This function sets up the keyboard scan output lines and enables wakeup events
 * on the keyboard scan input lines. It handles both standard and extended matrix configurations,
 * including optional GPIO control for extended matrix lines.
 *
 * Steps performed:
 * - Clears KSO low and high registers to initialize scan outputs.
 * - If the extended matrix is enabled:
 *   - Optionally configures KSO16 and KSO17 as GPIO outputs and sets them low,
 *     or clears additional KSO high register.
 *   - Optionally calls a hook to set external matrix GPIO scan pins low.
 * - Configures wakeup event registers to enable falling edge detection on KSI0~KSI7.
 * - Clears any pending wakeup status and interrupt flags.
 * - Enables the corresponding interrupt for keyboard wake events.
 */
void EnableIKBWakeEvent(void)
{
#ifdef DEF_NO_INTERNAL_KEY_SCAN_FUNC
	return;
#endif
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

/**
 * @brief Disables the IKB (Internal Keyboard) wake event.
 *
 * This function disables the wakeup event triggered by the keyboard matrix.
 * If the extended matrix is enabled, it sets KSO16 and KSO17 control registers to ALT mode
 * (when KSO1617_FORCE_GPIO is defined). It then disables wakeup sources WU20 to WU27 (KSI0 to KSI7),
 * clears their wakeup status, disables the INT13 interrupt, and clears its interrupt status.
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
 * The functions to enable or disable wakeup from internal PS/2 touchpad
 * WU10,    BIT0,      	WUEMR1, 	WUESR1, 	WUENR1,     Int_WKINTAD, 	IER0, 	ISR0,  	PS2CLK0     (INT5)
 * WU11,    BIT1,      	WUEMR1, 	WUESR1, 	WUENR1,     Int_WKINTAD, 	IER0, 	ISR0,  	PS2DAT0     (INT5)
 */
/**
 * @brief Enables the wake event for the ITPD (PS2 Interface) device.
 *
 * This function checks if the PS2-0 device is attached by examining the AuxFlags.
 * If attached, it configures the wakeup event mask, clears the wakeup status,
 * and enables the wakeup event for PS2DAT0 (WU10).
 * Finally, it clears the INT5 interrupt flag and enables the INT5 interrupt.
 */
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

/**
 * @brief Disables the ITPD (PS2) wake event interrupt.
 *
 * This function performs the following actions:
 * - Disables the PS2 wakeup event by clearing the corresponding bit in WUENR1.
 * - Clears the PS2 wakeup status flag in WUESR1.
 * - Disables the INT5 interrupt (associated with wakeup) by clearing its enable bit in IER0.
 * - Clears the INT5 interrupt flag in ISR0.
 *
 * This is typically used to prevent the system from waking up due to PS2 events.
 */
void DisableITPDWakeEvent(void)
{
	CLEAR_MASK(WUENR1, BIT1);
	WUESR1 = BIT1;           		/* Clear PS2 wakeup status */
	CLEAR_MASK(IER0, Int_WKINTAD);  /* Disable INT5 */
	ISR0 = Int_WKINTAD;             /* Clear INT5 interrupt flag */
}


#if (HP_X360_MODEL)
//WU102,   BIT6,      	WUEMR10,	WUESR10,	Reserved,	Int_WKO102,		IER13,	ISR13,  WUI54_GPB1  (INT107)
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
 * The functions to enable or disable wakeup from cpu SLP_S3# rising and falling
 * WU73,    BIT3,      	WUEMR7, 	WUESR7, 	Reserved,	Int_WKO73,		IER9, 	ISR9,  	WUI27_GPE3  (INT75)
 */

/**
 * @brief Enables the SLP_S3 wake event for the platform.
 *
 * This function configures the wake-up event for the SLP_S3# signal, which is used to wake the system from the S3 (suspend to RAM) power state.
 * The configuration depends on the platform and interface support:
 * - If the APU_SLP_S3# signal is routed to GPF0, it sets up the corresponding wake-up event and interrupt for GPF0.
 * - Otherwise, it sets up the wake-up event and interrupt for GPE3.
 * The function also configures the wake-up edge (falling or rising) based on the SUSB signal state.
 *
 * Conditional compilation is used to support different hardware configurations.
 */
void EnableSLP_S3WakeEvent(void)
{
#if ((!ESPI_INTERFACE_SUPPORT) || (PLATFORM_ID == AMD_PLATFORM))
	/* APU SLP_S3# on GPE3 */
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

/**
 * @brief Disables the SLP_S3 wake event for the platform.
 *
 * This function disables the SLP_S3# wake event, which is used to wake the system from S3 (suspend to RAM) state.
 * The implementation depends on the platform configuration:
 * - If ESPI interface is not supported or the platform is AMD, the function proceeds.
 * - If APU_SLP_S3_ON_GPF0 is defined, it disables the wake event on GPF0.
 * - Otherwise, it disables the wake event on GPE3.
 *
 * The function manipulates interrupt enable and status registers to clear the wake event.
 */
void DisableSLP_S3WakeEvent(void)
{
#if ((!ESPI_INTERFACE_SUPPORT) || (PLATFORM_ID == AMD_PLATFORM))
	/* APU SLP_S3# on GPE3 */
	CLEAR_MASK(IER9, Int_WKO73);
	ISR9 = Int_WKO73;
	WUESR7 = BIT3;
#endif
}

/*
 * The functions to enable or disable wakeup from cpu SLP_S4# rising and falling
 * WU20,     BIT0,      WUEMR2, WUESR2, Reserved    ,Int_WKO20  , IER0, ISR0 	WUI0_GPD0   INT1
 */
/**
 * @brief Enables the SLP_S4 wake event for supported platforms.
 *
 * This function configures the wake-up event for SLP_S4 (Sleep State S4) based on the platform and interface support.
 * It sets the appropriate wake-up edge (falling or rising) for WU20 depending on the SUSC signal state.
 * The function is only compiled if ESPI_INTERFACE_SUPPORT is disabled or the platform is AMD.
 *
 * Registers affected:
 * - WUESR2: Sets BIT0 to enable wake-up event.
 * - WUEMR2: Configures edge sensitivity for WU20 based on SUSC.
 * - ISR0:   Sets the interrupt source for WKO20.
 * - IER0:   Enables the interrupt for WKO20.
 */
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

/**
 * @brief Disables the SLP_S4 wake event.
 *
 * This function clears the interrupt enable and status for the SLP_S4 wake event,
 * ensuring that the system will not wake from S4 sleep state due to this event.
 * The operation is performed only if the eSPI interface is not supported or if
 * the platform is identified as AMD.
 *
 * Registers affected:
 * - IER0: Clears the Int_WKO20 mask.
 * - ISR0: Clears the interrupt status for Int_WKO20.
 * - WUESR2: Clears the wake-up event status bit 0.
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
 * The functions to enable or disable wakeup from HWPG rising and falling
 * WU86,    BIT6,      	WUEMR8, 	WUESR8, 	Reserved,	Int_WKO86,		IER11,	ISR11,  WUI38_GPC7  (INT94)
 */
/**
 * @brief Enables the hardware power good (HWPG) wake event.
 *
 * This function configures the wake-up event for the HWPG signal by:
 * - Setting the corresponding bit in the wake-up event status register (WUESR8).
 * - Configuring the wake-up event mask register (WUEMR8) for either falling or rising edge detection,
 *   depending on the current HWPG signal state (as read by Read_HWPG()).
 *   - If HWPG is high, enables falling-edge detection.
 *   - If HWPG is low, enables rising-edge detection.
 * - Sets the interrupt source register (ISR11) and enables the corresponding interrupt in the interrupt enable register (IER11).
 *
 * This allows the system to wake up from low-power states when the HWPG signal changes state.
 */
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

/**
 * @brief Disables the hardware power gating (HWPG) wake event.
 *
 * This function clears the interrupt enable for the HWPG wake event,
 * clears the corresponding interrupt status, and writes to the wake-up
 * event status register to acknowledge or clear the wake event.
 *
 * Registers affected:
 * - IER11: Interrupt Enable Register 11 (clears Int_WKO86 bit)
 * - ISR11: Interrupt Status Register 11 (clears Int_WKO86 bit)
 * - WUESR8: Wake-Up Event Status Register 8 (sets BIT6)
 */
void DisableHWPGWakeEvent(void)
{
	CLEAR_MASK(IER11, Int_WKO86);
	ISR11 = Int_WKO86;
	WUESR8 = BIT6;
}


#if (TYPEC_PD_SUPPORT)
/*
 * The functions to enable or disable wakeup from PD alert
 * WU71,     BIT1,      WUEMR7, WUESR7, Reserved    ,Int_WKO71   ,IER9, ISR9   	WUI25_GPE1  INT73
 */
/**
 * @brief Enables the PD1 alert wake event.
 *
 * This function configures the necessary registers to enable the wake-up event
 * for PD1 (Power Domain 1) alert. It sets the corresponding bit in the wake-up
 * event status and mask registers to allow wake-up on a falling edge event for WU71.
 * Additionally, it sets up the interrupt service routine and enables the interrupt
 * for the wake-up event.
 */
void EnablePD1AlertWakeEvent(void)
{
	WUESR7 = BIT1;
	SET_MASK(WUEMR7, BIT1);    		/* wake-up Falling-edge WU71 */
	ISR9 = Int_WKO71;
	SET_MASK(IER9, Int_WKO71);
}

/**
 * @brief Disables the PD1 Alert Wake Event.
 *
 * This function clears the interrupt enable bit for the PD1 Alert Wake Event,
 * clears the corresponding interrupt status, and clears the wake-up event status.
 *
 * Registers affected:
 * - IER9: Clears the Int_WKO71 mask to disable the interrupt.
 * - ISR9: Writes Int_WKO71 to clear the interrupt status.
 * - WUESR7: Writes BIT1 to clear the wake-up event status.
 */
void DisablePD1AlertWakeEvent(void)
{
	CLEAR_MASK(IER9, Int_WKO71);
	ISR9 = Int_WKO71;
	WUESR7 = BIT1;
}

#endif

/*
 * The functions to enable or disable wakeup from power button press ans release
 * WU25,     BIT5,      WUEMR2, WUESR2, Reserved    ,Int_WKO25  , IER1, ISR1   		PWRSW_GPB3  INT14
 */
/**
 * @brief Enables the wake event for the power button.
 *
 * This function configures the necessary registers to allow the system
 * to wake up from a low-power state when the power button (associated with WU25)
 * is pressed (falling edge trigger). It sets the appropriate bits in the
 * wake-up event status and mask registers, and enables the corresponding interrupt.
 */
void EnablePowerButtonWakeEvent(void)
{
	WUESR2 = BIT5;
	SET_MASK(WUEMR2, BIT5);    		/* wake-up Falling-edge WU25 */
	ISR1 = Int_WKO25;
	SET_MASK(IER1, Int_WKO25);
}

/**
 * @brief Disables the power button wake event.
 *
 * This function clears the interrupt enable for the power button wake event,
 * clears the corresponding interrupt status, and clears the wake-up event status
 * register for the power button (bit 5 of WUESR2).
 *
 * Registers affected:
 * - IER1: Interrupt Enable Register 1 (clears Int_WKO25 bit)
 * - ISR1: Interrupt Status Register 1 (clears Int_WKO25 bit)
 * - WUESR2: Wake-Up Event Status Register 2 (clears BIT5)
 */
void DisablePowerButtonWakeEvent(void)
{
	CLEAR_MASK(IER1, Int_WKO25);
	ISR1 = Int_WKO25;
	WUESR2 = BIT5;
}

/*
 * The functions to enable or disable wakeup from AC adapter plug in / out
 * WU114,    BIT2,      WUEMR12,WUESR12,Reserved   , Int_WKO114, IER14, ISR14  		WUI66_GPE4  INT119
 */

/**
* @brief Enables the ACIN wake event and configures the wake-up edge detection.
*
* This function sets up the wake-up event for the ACIN (AC Input) signal by:
* - Setting the corresponding bit in the wake-up event status register (WUESR12).
* - Configuring the wake-up edge detection (falling edge) in the wake-up event mask register (WUEMR12)
*   based on the current ACIN input state (Read_ACIN()).
* - Assigning the interrupt service routine (ISR14) to handle the wake-up event (Int_WKO114).
* - Enabling the interrupt in the interrupt enable register (IER14).
*/
void EnableACINWakeEvent(void)
{
#ifdef SUPPORT_ACOK_INT
	CLEAR_MASK(IER14, Int_WKO114);
	ISR14 = Int_WKO114;
#endif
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

/**
 * @brief Disables the ACIN (AC Input) wake event.
 *
 * This function clears the interrupt enable mask for the ACIN wake event,
 * clears the corresponding interrupt status, and resets the wake-up event
 * status register bit associated with ACIN.
 *
 * Registers affected:
 * - IER14: Interrupt Enable Register 14 (clears Int_WKO114 bit)
 * - ISR14: Interrupt Status Register 14 (clears Int_WKO114 bit)
 * - WUESR12: Wake-Up Event Status Register 12 (clears BIT2)
 */
void DisableACINWakeEvent(void)
{
	CLEAR_MASK(IER14, Int_WKO114);
	ISR14 = Int_WKO114;
	WUESR12 = BIT2;
}

/*
 * The functions to enable or disable wakeup from barrel adapter plug in / out
 * WU104,   BIT0,      	WUEMR11,	WUESR11,	Reserved,	Int_WKO104, 	IER13, 	ISR13,  WUI56_GPB5  (INT109)
 */

/**
 * @brief Enables the ADPIN wake event by configuring the appropriate wake-up source and interrupt.
 *
 * This function sets up the wake-up event for the ADPIN by:
 * - Setting the WUESR11 register to enable the wake-up source.
 * - Configuring the WUEMR11 register to trigger on a falling edge, depending on the state of the barrel input.
 * - Assigning the interrupt source to ISR13 and enabling the corresponding interrupt in IER13.
 *
 * The function checks the state of the barrel input using Read_Barrel_In():
 * - If the barrel input is active, it sets the mask for a falling-edge wake-up event.
 * - Otherwise, it clears the mask.
 */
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

/**
 * @brief Disables the ADPIN wake event interrupt.
 *
 * This function clears the interrupt enable bit for the ADPIN wake event,
 * clears the corresponding interrupt status, and resets the wake-up event
 * status register for the ADPIN.
 *
 * Registers affected:
 * - IER13: Interrupt Enable Register 13 (clears Int_WKO104 bit)
 * - ISR13: Interrupt Status Register 13 (clears Int_WKO104 bit)
 * - WUESR11: Wake-Up Event Status Register 11 (sets BIT0)
 */
void DisableADPINWakeEvent(void)
{
	CLEAR_MASK(IER13, Int_WKO104);
	ISR13 = Int_WKO104;
	WUESR11 = BIT0;
}

/*
 * The functions to enable or disable wakeup from lid open and close
 * WU102,   BIT6,      	WUEMR10,	WUESR10,	Reserved,	Int_WKO102,		IER13,	ISR13,  WUI54_GPB1  (INT107)
 */

/**
 * @brief Enables the Lid Wake Event interrupt.
 *
 * This function configures the wake-up event for the lid switch.
 * It sets the appropriate edge detection (rising or falling) based on the current lid state,
 * and enables the corresponding interrupt.
 *
 * - If the lid is open (`Read_LID()` returns true), the wake-up event is set to trigger on a rising edge.
 * - If the lid is closed, the wake-up event is set to trigger on a falling edge.
 * - The interrupt status and enable registers are updated accordingly.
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

	ISR13 = Int_WKO102;
	SET_MASK(IER13, Int_WKO102);
}

/**
 * @brief Disables the lid wake event interrupt.
 *
 * This function clears the interrupt enable bit for the lid wake event (WKO102),
 * clears the corresponding interrupt status, and resets the wake-up event status register.
 * It is typically used to prevent the system from waking up due to a lid event.
 */
void DisableLidWakeEvent(void)
{
	CLEAR_MASK(IER13, Int_WKO102);
	ISR13 = Int_WKO102;
	WUESR10 = BIT6;
}


/*
 * The functions to enable or disable wakeup from touchpad interrupt (I2C touchpad)
 * WU88,    BIT0,      	WUEMR9, 	WUESR9, 	Reserved,	Int_WKO88,		IER10,	ISR10,  WUI40_GPH4 	(INT85)
 */

/**
 * @brief Enables the ITP (Interrupt Trigger Pin) wake event.
 *
 * This function clears the TP_WAKE status, configures the wake-up event
 * on a falling edge for WUESR9, and enables the corresponding interrupt.
 * It sets the appropriate bits in the wake-up event mask and interrupt
 * enable registers to ensure that the system can wake up from a low-power
 * state when the specified event occurs.
 */
void EnableITPIntWakeEvent(void)
{
	u8TP_WAKE_STATUS = 0;
	WUESR9 = BIT0;
	SET_MASK(WUEMR9, BIT0);    	/* 1 :  wake-up Falling-edge */
	ISR10 = Int_WKO88;
	SET_MASK(IER10, Int_WKO88);
}

/**
 * @brief Disables the ITP (Interrupt Test Point) interrupt wake event.
 *
 * This function clears the interrupt enable mask for the Int_WKO88 interrupt,
 * clears the corresponding interrupt status, and resets the wake-up event status
 * register for the related bit. It is typically used to prevent the system from
 * waking up due to the ITP interrupt.
 */
void DisableITPIntWakeEvent(void)
{
	CLEAR_MASK(IER10, Int_WKO88);
	ISR10 = Int_WKO88;
	WUESR9 = BIT0;
}

/**
 * @brief Monitors the S3 wake source, specifically for touchpad wake events.
 *
 * This function checks if the system is in S3 state and, if so, determines whether
 * a touchpad event should trigger a wake-up. It verifies the lid status and touchpad
 * wake signals, updates relevant status flags, and initiates the system wake-up
 * sequence if appropriate. The wake-up process may differ depending on whether
 * AMD Modern Standby S3 is supported.
 *
 * @note This function is only compiled if TouchPad_only and EC_S3_ITPD_WAKE_SUPPORT
 *       are defined.
 *
 * Internal logic:
 * - Checks if the system is in S3 state.
 * - If the lid is closed and a touchpad wake event is detected, processes the wake event.
 * - Updates status variables and sets the system wake source.
 * - Triggers the power button pulse to wake the system, with timing depending on platform.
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

#ifdef HP_GAMING_EXT_MCU_KEYBOARD
/*
 * The functions to enable or disable wakeup from KB MCU int
 * WU109,   BIT5,      	WUEMR11,	WUESR11,	Reserved,	Int_WKO109, 	IER14, 	ISR14,  WUI61_GPC5  (INT114)
 */
void EnableKBMCUWakeEvent(void)
{
	WUESR11 = BIT5;
	SET_MASK(WUEMR11, BIT5);    	/* 1 :  wake-up Falling-edge */
	ISR14 = Int_WKO109;
	SET_MASK(IER14, Int_WKO109);
}
void DisableKBMCUWakeEvent(void)
{
	CLEAR_MASK(IER14, Int_WKO109);
	ISR14 = Int_WKO109;
	WUEMR11 = BIT5;
}
#endif
/*
 * The functions to enable or disable wakeup from LPC reset on GPD2
 * WU24,     BIT4,      WUEMR2, WUESR2, Reserved    ,Int_WKO24  , IER2, ISR2   		WUI4_GPD2   INT17
 */
#if (LPCRST_WUI4_Support)
/**
 * @brief Enables Wake-Up Interrupt 4 (WUI4) and configures its trigger and interrupt settings.
 *
 * This function performs the following actions:
 * - Clears the LPC reset event status.
 * - Configures the GPCRD2 register to alternate function mode.
 * - Sets WUEMR2 to enable falling-edge trigger for WUI4.
 * - Sets WUESR2 to enable the wake-up event for WUI4.
 * - Configures IELMR2 for edge-triggered interrupt for WU4.
 * - Clears any pending WU4 interrupt in ISR2.
 * - Enables the WU4 interrupt in IER2.
 *
 * Note: The line to enable WUI4 in WUENR2 is commented out.
 */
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

/**
 * @brief Disables the Wake-Up Interrupt 4 (WUI4).
 *
 * This function performs the following actions to disable WUI4:
 * - Clears the LPC reset event status.
 * - Sets the GPCRD2 register to INPUT mode.
 * - Disables the WU4 interrupt in the IER2 register.
 * - Clears any pending WU4 interrupt in the ISR2 register.
 * - Clears the WUI4 event status in the WUESR2 register.
 *
 * Note: The line to disable WUI4 in the WUENR2 register is commented out.
 */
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

/*
 * The functions to enable or disable wakeup from LPC reset on GPD4
 * WU111,    BIT7,      WUEMR11,WUESR11,Reserved   , Int_WKO111, IER14, ISR14  		WUI63_GPD4  INT116
 */

#if (PLTRST_WUI63_Support)
/**
 * @brief Enables Wake-Up Interrupt 63 (WUI63).
 *
 * This function configures the necessary registers to enable the WUI63 interrupt.
 * It performs the following steps:
 * 1. Clears the LPC reset event status.
 * 2. Sets the pin function for GPCRD4 to alternate mode.
 * 3. Configures WUEMR11 to trigger on a falling edge for WUI4.
 * 4. Sets the WUESR11 register to enable the wake-up event.
 * 5. Configures IELMR14 for edge-triggered interrupts for Int_WKO111.
 * 6. Clears any pending WU4 interrupt in ISR14.
 * 7. Enables the WU4 interrupt in IER14.
 */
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

/**
 * @brief Disables the Wake-Up Interrupt 63 (WUI63).
 *
 * This function performs the following actions to disable WUI63:
 * - Clears the LPC reset event status.
 * - Sets the GPCRD4 register to input mode.
 * - Disables the WU4 interrupt in the IER14 register.
 * - Clears the WU4 interrupt status in the ISR14 register.
 * - Clears the corresponding bit in the WUESR11 register.
 */
void Disable_WUI63(void)
{
	CLEAR_MASK(u8EVT_Status1, LPCReset);
	GPCRD4 = INPUT;
	CLEAR_MASK(IER14, Int_WKO111);	/* Disable WU4 interrupt */
	ISR14 = Int_WKO111;				/* Write to clear WU4 interrupt */
	WUESR11 = BIT7;
}
#endif /* (PLTRST_WUI63_Support) */

/*
 * The functions to enable or disable wakeup from eSPI (host access)
 * WU42, 	BIT2,	   WUEMR4, WUESR4, WUENR4	  , Int_WKINTAD ,IER0, ISR0 		LPC Access	INT5
 */

/**
 * @brief Enables the Host Access Wake functionality.
 *
 * This function configures the system to allow wake-up events from the host.
 * If ESPI interface support is enabled and the ESPIIPG bit in ESGCTRL2 is clear,
 * it performs the following actions:
 *   - Clears the WU42 wakeup status by writing to WUESR4.
 *   - Enables the WU42 wakeup source by setting BIT2 in WUENR4.
 *   - Clears the INT5 interrupt flag by writing to ISR0.
 *   - Enables the INT5 interrupt by setting Int_WKINTAD in IER0.
 *
 * The function ensures that the system is ready to respond to host-initiated
 * wake-up events via the specified interrupt and wake-up sources.
 */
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

/**
 * @brief Disables the Host Access Wake functionality.
 *
 * This function disables the wake-up source WU42 and its associated interrupt (INT5).
 * It first checks if the ESPI interface is supported and, if so, whether the ESPIIPG bit
 * in ESGCTRL2 is clear. If the condition is met (or if ESPI_INTERFACE_SUPPORT is not defined),
 * it performs the following actions:
 *   - Disables WU42 wake-up source by clearing BIT2 in WUENR4.
 *   - Clears the WU42 wake-up status by writing BIT2 to WUESR4.
 *   - Disables the INT5 interrupt by clearing Int_WKINTAD in IER0.
 *   - Clears the INT5 interrupt flag by writing Int_WKINTAD to ISR0.
 */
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

/*
 * The functions to enable or disable wakeup from IO expander interrupt
 * WU101,   BIT5,      	WUEMR10,	WUESR10,	Reserved,	Int_WKO101,		IER13,	ISR13,  WUI53_GPB0  (INT106)
 */
#if ((IO8013_SUPPORT) || (IO830x_SUPPORT))
/**
 * @brief Enables the IO Extender wake event.
 *
 * This function configures the necessary registers to enable a wake-up event
 * on the IO Extender. It sets the appropriate bits to trigger a wake-up on a
 * falling edge and enables the corresponding interrupt.
 *
 * Registers affected:
 * - WUESR10: Sets the wake-up event source.
 * - WUEMR10: Configures the wake-up event to trigger on a falling edge.
 * - ISR13:   Assigns the interrupt source for the wake-up event.
 * - IER13:   Enables the interrupt for the wake-up event.
 */
void EnableIOExtenderWakeEevnt(void)
{
	WUESR10 = BIT5;
	SET_MASK(WUEMR10, BIT5);            /* 1 :  wake-up Falling-edge */
	ISR13 = Int_WKO101;
	SET_MASK(IER13, Int_WKO101);
}

/**
 * @brief Disables the IO Extender wake event.
 *
 * This function clears the interrupt enable mask for the IO Extender wake event,
 * clears the corresponding interrupt status, and resets the wake-up event status register.
 *
 * Registers affected:
 * - IER13: Interrupt Enable Register 13 (clears Int_WKO101 mask)
 * - ISR13: Interrupt Status Register 13 (clears Int_WKO101 status)
 * - WUESR10: Wake-Up Event Status Register 10 (resets BIT5)
 */
void DisableIOExtenderWakeEevnt(void)
{
	CLEAR_MASK(IER13, Int_WKO101);
	ISR13 = Int_WKO101;
	WUESR10 = BIT5;
}
#endif

/**
 * @brief Clears all Wake-Up Interrupt (WUI) status registers.
 *
 * This function writes 0xFF to each of the WUESR (Wake-Up Event Status Register)
 * registers (WUESR1 through WUESR14, excluding WUESR5), effectively clearing any
 * pending wake-up status flags. This is typically used to reset the wake-up
 * event status before entering a low-power state or after handling wake-up events.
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
 * @brief Interrupt Service Routine for INT1_WKO20 wake-up event.
 *
 * WU20,     BIT0,      WUEMR2, WUESR2, Reserved    ,Int_WKO20  , IER0, ISR0   		WUI0_GPD0   INT1
 *
 * This ISR handles the INT1_WKO20 wake-up interrupt. It clears the corresponding interrupt enable and status bits.
 * If HP_CONNECTEDSTANDBY is defined, it clears the internal connected standby flag and sets the abnormal wake source event.
 *
 * Conditional code for eSPI interface and non-virtual wire is present but currently disabled.
 *
 * @note This function is intended to be used as an interrupt handler.
 */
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
 * @brief Interrupt Service Routine (ISR) hook for INT2_KBCOBE interrupt.
 *
 * This function is intended to handle the host read data from I/O 60H interrupt, which is typically
 * associated with the keyboard controller output buffer empty event. The function
 * is currently implemented as an empty handler and should be populated with the
 * appropriate interrupt handling logic as required by the application.
 *
 * @note This function should be registered with the interrupt controller to be
 *       invoked when the INT2_KBCOBE interrupt occurs.
 */
void ISR_CODE_OEM Hook_IRQ_INT2_KBCOBE(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for INT3_PMCPMC1OBE interrupt.
 *
 * This function is intended to handle the host read data from I/O 62H interrupt.
 * The implementation should provide the necessary logic to respond to
 * this specific interrupt event.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT3_PMCPMC1OBE(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for SMBus #4 interrupt (INT4).
 *
 * This function is intended to handle the interrupt triggered by the SMBus #4 (System Management Bus #4)
 * on interrupt line INT4. The implementation should contain the necessary logic to process the SMBus #4 interrupt.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT4_SMBusD(void)
{
}

/**
 * @brief Interrupt Service Routine for INT5 (WKINTAD) wake event.
 *
 * This ISR handles the INT5 wake interrupt, typically triggered by wake events
 * such as PS2 device activity or LPC (Low Pin Count) interface signals. It performs
 * the following actions:
 *   - Disables the INT5 interrupt and clears its flag.
 *   - If the system is in S3 state, sets the wake flag for DS3.
 *   - Handles HP Connected Standby mode by clearing or setting internal flags and
 *     wake sources as appropriate.
 *   - Checks specific wake event status registers (WUESR1, WUESR4) for various sources:
 *       - PS2 device (BIT1 of WUESR1): Clears enable, sets wake source.
 *       - LPC/eSPI command (BIT2 of WUESR4): Clears enable, sets wake source.
 *   - Additional wake sources (PS2-2, PS2-3, GPE5/6/7) are present but currently disabled
 *     via preprocessor directives.
 *
 * Note: This function relies on several macros and global variables for register access,
 * flag manipulation, and system state checks.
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
 * @brief Interrupt Service Routine (ISR) for IRQ_INT6_WKO23.
 *
 * This function is intended to handle the interrupt triggered by IRQ_INT6_WKO23.
 * Currently, the ISR is empty and should be implemented as needed to handle
 * the specific interrupt event.
 *
 * @note The ISR_CODE_OEM macro is used for platform-specific ISR attributes.
 */
void ISR_CODE_OEM Hook_IRQ_INT6_WKO23(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for PWM interrupt (INT7).
 *
 * This function is intended to handle the interrupt triggered by the PWM (Pulse Width Modulation)
 * controller on interrupt line 7 (INT7). The function is currently empty and should be implemented
 * with the required interrupt handling logic for PWM events.
 *
 * @note This function should be registered with the interrupt controller to handle INT7 interrupts.
 */
void ISR_CODE_OEM Hook_IRQ_INT7_PWM(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for ADC interrupt (INT8).
 *
 * This function is called when the INT8 ADC interrupt occurs.
 * Implement custom ADC interrupt handling logic within this function.
 *
 * @note This function is intended to be used as a hook for the OEM IRQ system.
 */
void ISR_CODE_OEM Hook_IRQ_INT8_ADC(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for SMBus #1 interrupt (INT9).
 *
 * This function is intended to handle the SMBus #1 interrupt (INT9).
 * It is defined as a hook and can be implemented to provide custom
 * interrupt handling logic for SMBus #1 events.
 *
 * @note Currently, this function is empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT9_SMBusA(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for SMBus #2 (INT10) interrupt.
 *
 * This function is intended to handle the interrupt request for the SMBus #2 interface,
 * triggered by interrupt number 10 (INT10). The implementation should contain the
 * necessary logic to process SMBus #2-related events or errors.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT10_SMBusB(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for keyboard matrix scan interrupt (INT11).
 *
 * This function is called when the INT11 interrupt is triggered, which is typically
 * associated with scanning the keyboard matrix. Implement custom keyboard scan handling
 * logic within this function as needed.
 *
 * @note This function is intended to be used as an ISR and should execute quickly.
 */
void ISR_CODE_OEM Hook_IRQ_INT11_KBMatrixScan(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT12 (WKO26).
 *
 * This function is intended to handle the interrupt triggered by INT12 (Wakeup Output 26).
 * The implementation should contain the necessary logic to process the interrupt event.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT12_WKO26(void)
{
}

/**
 * @brief Interrupt Service Routine for INT13 (WKINTC) wakeup interrupt.
 *
 * This ISR handles the INT13 wakeup interrupt, typically triggered by wakeup sources
 * such as keyboard scan inputs (KSI0 ~ KSI7). It performs the following actions:
 * - Disables wakeup events WU20 ~ WU27.
 * - Clears the wakeup status for WU20 ~ WU27.
 * - Disables the INT13 interrupt.
 * - Clears the INT13 interrupt flag.
 *
 * If HP_CONNECTEDSTANDBY is defined, and the LID is open, it clears the internal
 * connected standby flag and sets the wake source event for "any key".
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
 * @brief Interrupt Service Routine for INT14 Power Switch (WKO25) event.
 *
 * /WU25,     BIT5,      WUEMR2, WUESR2, Reserved    ,Int_WKO25  , IER1, ISR1   	PWRSW_GPB3  INT14
 *
 * This ISR handles the INT14 interrupt, which is triggered by the power switch (WU25).
 * It performs the following actions:
 * - Disables the INT14 power-switch interrupt by clearing the corresponding mask in IER1.
 * - Clears the INT14 pending status in ISR1.
 * - Acknowledges the power switch interrupt by setting BIT5 in WUESR2.
 * - If HP_CONNECTEDSTANDBY is defined, clears the internal connected standby flag and
 *   sets the power button event as a wake source.
 *
 * This function is typically used to manage power state transitions and wake events
 * related to the system's power button.
 */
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
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT15 (CIR).
 *
 * This function is intended to handle the interrupt request for INT15,
 * which is associated with the Consumer Infrared (CIR) interface.
 * The function is currently empty and should be implemented with the
 * required interrupt handling logic for CIR events.
 *
 * @note This function should be registered appropriately to ensure it
 *       is called when the INT15 interrupt occurs.
 */
void ISR_CODE_OEM Hook_IRQ_INT15_CIR(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for SMBus #3 (INT16).
 *
 * This function is intended to handle the interrupt for SMBus #3 (INT16).
 * Currently, the implementation is empty and should be filled with the
 * appropriate interrupt handling logic as needed.
 *
 * @note This function should be registered with the interrupt controller
 *       to handle SMBus #3 - related interrupts.
 */
void ISR_CODE_OEM Hook_IRQ_INT16_SMBusC(void)
{
}

/**
 * @brief Interrupt Service Routine for WKO24 wake-up event (INT17).
 *
 * WU24,     BIT4,      WUEMR2, WUESR2, Reserved    ,Int_WKO24  , IER2, ISR2   	WUI4_GPD2   INT17
 *
 * This ISR handles the wake-up interrupt from WKO24 (Wake-Up Input 4).
 * When the LPCRST_WUI4_Support macro is enabled, it performs the following actions:
 *   - Disables the WU4 interrupt by clearing the corresponding bit in IER2.
 *   - Clears the WU4 interrupt flag by writing to ISR2.
 *   - Clears the WU4 event status by writing to WUESR2.
 *   - Sets the LPCReset status flag in u8EVT_Status1.
 *
 * The code also contains a disabled block for alternative handling when
 * certain ESPI configurations are not defined.
 */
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
 * @brief Interrupt Service Routine (ISR) hook for IRQ 18.
 *
 * This function serves as a placeholder or null handler for interrupt 18.
 * It is intended to be overridden or used when no specific handler is required.
 *
 * @note The function is marked with ISR_CODE_OEM, which may specify
 *       special attributes or placement for ISRs in this project.
 */
void ISR_CODE_OEM Hook_IRQ_INT18_Null(void)
{
}

/**
 * @brief Default interrupt handler for IRQ 19.
 *
 * This function serves as a placeholder (null handler) for IRQ 19 interrupts.
 * It is intended to be overridden by a user-defined handler if specific
 * processing is required for this interrupt. If not overridden, the interrupt
 * will be ignored.
 */
void ISR_CODE_OEM Hook_IRQ_INT19_Null(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for PS/2 Interrupt 0 (INT20).
 *
 * This function is intended to handle the PS/2 interface interrupt 0.
 * It is triggered when the INT20 interrupt occurs, typically associated
 * with PS/2 device events such as keyboard or mouse input.
 *
 * The function is currently empty and should be implemented to process
 * the specific requirements for PS/2 interrupt handling.
 */
void ISR_CODE_OEM Hook_IRQ_INT20_PS2Interrupt0(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for INT21 (WKO22) interrupt.
 *
 * WU22,     BIT2,      WUEMR2, WUESR2, Reserved    ,Int_WKO22  , IER2, ISR2   	WUI2_GPC4   INT21
 *
 * This ISR handles the INT21 interrupt, which is associated with the WKO22 wakeup event.
 * It performs the following actions:
 *   - Clears the interrupt enable bit for INT21 in the IER2 register to enable further INT21 interrupts.
 *   - Clears the interrupt flag for INT21 by writing to the ISR2 register.
 *
 * This function should be registered as the handler for the INT21 (WKO22) interrupt vector.
 */
void ISR_CODE_OEM Hook_IRQ_INT21_WKO22(void)
{
	CLEAR_MASK(IER2, Int_WKO22);		/* Enable INT_21interrupt */
	ISR2 = Int_WKO22;					/* Write to clear for INT_21 */
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ 22, associated with SMFI Semaphore.
 *
 * This function is intended to handle the interrupt request (IRQ) number 22,
 * which is related to the SMFI (Synchronous Multi-Function Interface) semaphore.
 * The function is currently empty and should be implemented with the required
 * interrupt handling logic as needed.
 *
 * @note This function is marked with ISR_CODE_OEM, which may specify special
 *       attributes or placement for ISR routines in the OEM codebase.
 */
void ISR_CODE_OEM Hook_IRQ_INT22_SMFISemaphore(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT23.
 *
 * This function serves as a placeholder or null handler for the IRQ INT23 interrupt.
 * It is intended to be overridden or used when no specific interrupt handling is required.
 *
 * @note The function is currently empty and does not perform any operations.
 */
void ISR_CODE_OEM Hook_IRQ_INT23_Null(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for Keyboard Controller Input Buffer Full (KBCIBF) interrupt (INT24).
 *
 * This function is intended to handle the host send command/data (I/O 60H/64H) to EC interrupt, which is triggered when the keyboard controller's
 * input buffer becomes full. The function is currently empty and should be implemented with the necessary
 * logic to process the interrupt as required by the application.
 *
 * @note The actual implementation should ensure proper handling of the interrupt to avoid missing keyboard events.
 */
void ISR_CODE_OEM Hook_IRQ_INT24_KBCIBF(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT25 PMCPMC1IBF.
 *
 * This function is intended to handle the interrupt request (IRQ) associated with
 * acpi host send command/data (I/O 66h/62h) to EC . The actual implementation should contain the logic to process
 * the interrupt event as required by the application.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT25_PMCPMC1IBF(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT26 (PMC2OBE).
 *
 * This function is intended to handle the interrupt request for INT26,
 * which is associated with the host read data from I/O 68H.
 * The function is currently empty and should be implemented with the required
 * interrupt handling logic as needed.
 *
 * @note This function should be registered with the interrupt vector table
 *       corresponding to IRQ INT26.
 */
void ISR_CODE_OEM Hook_IRQ_INT26_PMC2OBE(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT27 - PMC2IBF.
 *
 * This function is intended to handle the interrupt triggered by the
 * Host send command/data (I/O 6Ch/68h) to EC event.
 * The function is currently empty and should be implemented with the
 * required interrupt handling logic as needed.
 *
 * @note This ISR is marked with the ISR_CODE_OEM attribute, which may
 *       specify special compiler or linker behavior for ISRs in this project.
 */
void ISR_CODE_OEM Hook_IRQ_INT27_PMC2IBF(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT28, associated with GINTofGPD5.
 *
 * This function is intended to handle the interrupt triggered by INT28 on the GPD5 GPIO pin.
 * The function is currently empty and should be implemented with the required interrupt handling logic.
 *
 * @note This function should be registered with the interrupt controller to ensure it is called
 *       when the corresponding interrupt occurs.
 */
void ISR_CODE_OEM Hook_IRQ_INT28_GINTofGPD5(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ interrupt 29.
 *
 * This function serves as a placeholder or null handler for IRQ interrupt 29.
 * It is intended to be overridden or filled in with specific interrupt handling
 * code as needed. Currently, it performs no operations.
 *
 * @note The function is marked with ISR_CODE_OEM, which may specify special
 *       attributes or placement for ISR routines depending on the platform.
 */
void ISR_CODE_OEM Hook_IRQ_INT29_Null(void)
{
}

/**
 * @brief Interrupt Service Routine for IRQ INT30 (External Timer 1).
 *
 * This ISR handles the decrementing of the `last_new_accept_time` counter.
 * When the counter reaches zero, it resets the indices `last_new_key_kso_index`
 * and `last_new_key_ksi_index` to 0xFF, indicating no new key is accepted.
 *
 * The logic is likely related to debouncing or timing for key acceptance.
 *
 * @note The function is marked with ISR_CODE_OEM, which may specify special
 *       attributes for interrupt routines.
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
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT31_WKO21.
 *
 * This function is intended to handle the interrupt request for GPD1 (INT31/WKO21).
 * Currently, the ISR is empty and should be implemented as needed to handle
 * the specific interrupt event.
 *
 * @note The function is marked with ISR_CODE_OEM, which may specify
 *       special attributes or placement for interrupt routines.
 */
void ISR_CODE_OEM Hook_IRQ_INT31_WKO21(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for General Purpose Interrupt 0 (GPINT0).
 *
 * This function is intended to handle the interrupt triggered by GPINT0.
 * The implementation should contain the necessary logic to process the interrupt event.
 *
 * @note This function is marked with ISR_CODE_OEM, which may specify special attributes
 *       for interrupt routines depending on the platform or project configuration.
 */
void ISR_CODE_OEM Hook_IRQ_INT32_GPINT0(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for General Purpose Interrupt 1 (GPINT1).
 *
 * This function is intended to handle the interrupt triggered by INT33_GPINT1.
 * Currently, the ISR is empty and should be implemented as needed to handle
 * the specific interrupt event.
 *
 * @note The ISR_CODE_OEM macro may define attributes specific to the OEM ISR implementation.
 */
void ISR_CODE_OEM Hook_IRQ_INT33_GPINT1(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ_INT34_GPINT2.
 *
 * This function is intended to handle the interrupt request for the GPINT2 (General Purpose Interrupt 2)
 * associated with interrupt number 34. The function is currently empty and should be implemented with
 * the required interrupt handling logic as needed.
 *
 * @note The function is marked with ISR_CODE_OEM, which may specify special attributes or placement
 *       for interrupt routines depending on the platform or project configuration.
 */
void ISR_CODE_OEM Hook_IRQ_INT34_GPINT2(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for General Purpose Interrupt 3 (GPINT3).
 *
 * This function is intended to handle the interrupt triggered by GPINT3 (INT35).
 * The implementation should contain the necessary logic to process the interrupt event.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT35_GPINT3(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT36 (CIRGPINT).
 *
 * This function is intended to handle the interrupt request for INT36,
 * which is associated with the CIRGPINT (Consumer Infrared General Purpose Interrupt).
 * The function is currently empty and should be implemented with the required
 * interrupt handling logic as needed for the application.
 *
 * @note This function should be registered with the interrupt controller
 *       to ensure it is called when the corresponding interrupt occurs.
 */
void ISR_CODE_OEM Hook_IRQ_INT36_CIRGPINT(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT37 (SSPI).
 *
 * This function is intended to handle the interrupt request for the SSPI (Synchronous Serial Peripheral Interface)
 * associated with interrupt number 37. The implementation should contain the necessary logic to process
 * the SSPI interrupt event.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT37_SSPI(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for UART1 interrupt (INT38).
 *
 * This function is called when the UART1 interrupt (INT38) is triggered.
 * Implement custom UART1 interrupt handling logic within this function.
 *
 * @note This function is intended to be used as an ISR and should execute quickly.
 */
void ISR_CODE_OEM Hook_IRQ_INT38_UART1(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for UART2 interrupt (INT39).
 *
 * This function is called when the UART2 interrupt (INT39) is triggered.
 * Implement custom UART2 interrupt handling logic within this function.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT39_UART2(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT40 WKO50.
 *
 * This function is intended to handle the interrupt triggered by INT40 WKO50.
 * Currently, the ISR is empty and does not perform any operations.
 *
 * @note The function is marked with ISR_CODE_OEM, which may specify
 *       special attributes or placement for interrupt routines.
 */
void ISR_CODE_OEM Hook_IRQ_INT40_WKO50(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT41 (WKO51).
 *
 * This function serves as the interrupt handler for the INT41 interrupt,
 * which is associated with Wakeup Output 51 (WKO51). It is intended to be
 * called automatically when the corresponding interrupt is triggered.
 *
 * Note: The function body is currently empty and should be implemented
 * with the required interrupt handling logic.
 */
void ISR_CODE_OEM Hook_IRQ_INT41_WKO51(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT42 WKO52.
 *
 * This function is intended to handle the interrupt triggered by INT42 WKO52.
 * Currently, the ISR is empty and should be implemented as needed to handle
 * the specific interrupt event.
 *
 * @note The function is marked with ISR_CODE_OEM, which may specify
 *       special attributes or placement for interrupt routines.
 */
void ISR_CODE_OEM Hook_IRQ_INT42_WKO52(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT43 (WKO53).
 *
 * This function is intended to handle the interrupt request for INT43,
 * which is associated with Wakeup Output 53 (WKO53). The function is
 * currently empty and should be implemented with the required interrupt
 * handling logic as needed.
 *
 * @note This ISR should be registered appropriately in the interrupt
 * vector table to ensure correct operation.
 */
void ISR_CODE_OEM Hook_IRQ_INT43_WKO53(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT44 WKO54.
 *
 * This function is intended to handle the interrupt request for INT44 WKO54.
 * Currently, the ISR is empty and should be implemented as needed to handle
 * the specific interrupt event.
 *
 * @note The function is marked with ISR_CODE_OEM, which may specify
 *       special attributes or placement for interrupt routines.
 */
void ISR_CODE_OEM Hook_IRQ_INT44_WKO54(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT45 and WKO55.
 *
 * This function serves as the interrupt handler for the INT45 and WKO55
 * wakeup/interrupt sources. It is intended to be called automatically
 * when the corresponding interrupt is triggered. The function is currently
 * implemented as a placeholder and should be populated with the required
 * interrupt handling logic.
 *
 * @note The ISR_CODE_OEM macro is used to apply any necessary attributes
 *       or qualifiers for OEM-specific ISR functions.
 */
void ISR_CODE_OEM Hook_IRQ_INT45_WKO55(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT46_WKO56.
 *
 * This function is intended to handle the interrupt request for INT46_WKO56.
 * Currently, the ISR is empty and should be implemented as needed to handle
 * the specific interrupt event.
 *
 * @note The ISR_CODE_OEM macro is used for platform-specific ISR attributes.
 */
void ISR_CODE_OEM Hook_IRQ_INT46_WKO56(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ_INT47_WKO57.
 *
 * This function serves as the interrupt handler for the IRQ_INT47_WKO57 interrupt.
 * It is intended to be called automatically when the corresponding interrupt occurs.
 *
 * Note: The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT47_WKO57(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT48 WKO60.
 *
 * This function is intended to handle the interrupt request for GPH0 (INT48/WKO60).
 * Currently, the ISR is empty and should be implemented as needed to handle
 * the specific interrupt event.
 *
 * @note The function is marked with ISR_CODE_OEM, which may specify
 *       special attributes or placement for interrupt routines.
 */
void ISR_CODE_OEM Hook_IRQ_INT48_WKO60(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ_INT49_WKO61.
 *
 * This function serves as the interrupt handler for the GPH1 (INT49/WKO61) interrupt.
 * It is intended to be called automatically when the corresponding interrupt is triggered.
 *
 * @note The function is currently empty and should be implemented as needed to handle
 *       the specific interrupt event.
 */
void ISR_CODE_OEM Hook_IRQ_INT49_WKO61(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT50_WKO62.
 *
 * This function is intended to handle the interrupt request for GPH2 (INT50/WKO62).
 * Currently, the ISR is empty and should be implemented as needed to handle
 * the specific interrupt event.
 *
 * @note The ISR_CODE_OEM macro is used for platform-specific ISR attributes.
 */
void ISR_CODE_OEM Hook_IRQ_INT50_WKO62(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT51 (WKO63).
 *
 * This function is intended to handle the interrupt request for GPH3 (INT51/WKO63),
 * The function is currently implemented as an empty handler and should be populated
 * with the required interrupt handling logic as needed.
 *
 * @note This function is marked with ISR_CODE_OEM, which may specify
 *       special attributes or placement for ISR routines.
 */
void ISR_CODE_OEM Hook_IRQ_INT51_WKO63(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT52 WKO64.
 *
 * This function is intended to handle the interrupt request for GPF4 (INT52/WKO64).
 * The implementation should contain the necessary logic to process the interrupt.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT52_WKO64(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT53 (WKO65).
 *
 * This function serves as the interrupt handler for the GPF5 (INT53/WKO65) interrupt,
 * The function is currently implemented as an empty handler and can be customized to
 * handle specific interrupt-related tasks as required by the application.
 *
 * @note The ISR_CODE_OEM macro is used to apply platform-specific
 *       attributes or qualifiers to the ISR function.
 */
void ISR_CODE_OEM Hook_IRQ_INT53_WKO65(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT54 (WKO66).
 *
 * This function is intended to handle the interrupt request for GPF6 (INT54/WKO66),
 * The function is currently empty and should be implemented with the required interrupt
 * handling logic as needed.
 *
 * @note Ensure that any required interrupt flag clearing or specific
 *       hardware handling is performed within this function.
 */
void ISR_CODE_OEM Hook_IRQ_INT54_WKO66(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT55 WKO67.
 *
 * This function is intended to handle the interrupt triggered by GPF7 (INT55/WKO67).
 * The implementation should contain the necessary logic to process the interrupt event.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT55_WKO67(void)
{
}


/**
 * @brief Interrupt Service Routine (ISR) for RTC Timer Alarm 1 (INT56).
 *
 * This function is intended to handle the interrupt triggered by the RTC Timer Alarm 1.
 * It is currently implemented as an empty handler and should be filled with the required
 * interrupt handling logic as needed.
 *
 * @note The function is marked with ISR_CODE_OEM, which may specify special attributes
 *       or placement for interrupt routines depending on the platform.
 */
void ISR_CODE_OEM Hook_IRQ_INT56_RTCTAlarm1(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for RTC Timer Alarm 2 (INT57).
 *
 * This function is intended to handle the interrupt triggered by the RTC Timer Alarm 2.
 * Currently, the function is empty and should be implemented as needed to handle
 * the specific requirements for the RTC Timer Alarm 2 interrupt.
 *
 * @note This ISR is marked with the ISR_CODE_OEM attribute, which may specify
 *       special handling or placement for OEM-specific interrupt routines.
 */
void ISR_CODE_OEM Hook_IRQ_INT57_RTCTAlarm2(void)
{
}

/**
 * @brief External Timer 2 Interrupt Service Routine (ISR) for OEM RTC timer support.
 *
 * This ISR handles the interrupt generated by external timer 2, which is used for Real-Time Clock (RTC)
 * timekeeping and wakeup functionalities. It manages second and minute counting, RTC calibration,
 * and wakeup events from deep sleep or connected standby modes. The routine also supports RTC wakeup
 * by EC and calibration offset adjustments.
 *
 * Main functionalities:
 * - Disables the ET2 interrupt at entry and re-enables it before exit.
 * - Handles time incrementing (seconds, minutes, minute of day).
 * - Manages RTC calibration (add/subtract offset in S5/DS5 states).
 * - Supports RTC wakeup by EC, including auto power-on and deep sleep wakeup IRQ.
 * - Reloads timer registers for 1-second or 30-second intervals based on system state.
 * - Handles calibration event synchronization and updates calibration counters.
 * - Protects against invalid ET2 register settings.
 * - Updates calibration tracking variables when calibration is active.
 *
 * Conditional compilation is used to support various features such as RTC wakeup by EC,
 * RTC timer calibration, and connected standby modes.
 *
 * @note This function should only be compiled and used when EC_RTC_TIMER_SUPPORT is enabled.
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
 * @brief Deferred SPI instruction interrupt handler for IRQ 59.
 *
 * This interrupt service routine (ISR) is triggered by interrupt number 59,
 * which is associated with deferred SPI (Serial Peripheral Interface) instructions.
 * Implement the required logic to handle deferred SPI operations within this function.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT59_DeferredSPIInstruction(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT60.
 *
 * This function serves as a placeholder or null handler for the IRQ INT60 interrupt.
 * It is intended to be overridden or filled in with specific interrupt handling code
 * as needed. Currently, it performs no operations.
 */
void ISR_CODE_OEM Hook_IRQ_INT60_Null(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT61.
 *
 * This function serves as a placeholder or null handler for the INT61 interrupt.
 * It is intended to be overridden or implemented as needed. By default, it performs no action.
 *
 * @note The function is marked with ISR_CODE_OEM, which may specify attributes
 *       relevant to interrupt routines (such as section placement or calling convention).
 */
void ISR_CODE_OEM Hook_IRQ_INT61_Null(void)
{
}

/**
 * @brief Default interrupt service routine (ISR) for IRQ 62.
 *
 * This function serves as a placeholder or "null" handler for IRQ 62.
 * It is intended to be overridden by a user-defined handler if specific
 * processing is required for this interrupt. By default, it performs no action.
 */
void ISR_CODE_OEM Hook_IRQ_INT62_Null(void)
{
}

/**
 * @brief Null interrupt service routine (ISR) for IRQ 63.
 *
 * This function serves as a placeholder or default handler for interrupt 63.
 * It does not perform any operations and can be used to safely handle
 * unassigned or unused interrupts.
 */
void ISR_CODE_OEM Hook_IRQ_INT63_Null(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for the INT64_PMC2EXOBE interrupt.
 *
 * This function is intended to handle the host access I/O 68h interrupt.
 * Currently, the ISR is empty and should be implemented as needed to
 * handle the specific interrupt event.
 *
 * @note The function is marked with ISR_CODE_OEM, which may specify
 *       special attributes or placement for interrupt routines.
 */
void ISR_CODE_OEM Hook_IRQ_INT64_PMC2EXOBE(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ_INT65_PMC2EXIBF.
 *
 * This function is intended to handle the interrupt request (IRQ) number 65,
 * associated with the host send command/data (I/O 6Ch/68h) to EC event.
 * The function is currently empty and should be implemented to provide the required interrupt handling logic for this specific IRQ.
 *
 * @note The ISR_CODE_OEM macro is used for platform-specific ISR attributes or qualifiers.
 */
void ISR_CODE_OEM Hook_IRQ_INT65_PMC2EXIBF(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT66 PMC3 Output Buffer Enable (OBE).
 *
 * This function is intended to handle the interrupt triggered by the INT66 host read data from I/O 6Ah event.
 * Currently, the ISR is empty and should be implemented as needed to handle the specific
 * interrupt functionality.
 *
 * @note Ensure that any required interrupt handling logic is added to this function.
 */
void ISR_CODE_OEM Hook_IRQ_INT66_PMC3OBE(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for PMC3IBF interrupt (INT67).
 *
 * This function is intended to handle the interrupt triggered by the host send command/data (I/O 6Eh/6Ah) to EC (INT67).
 * The implementation should contain the necessary logic to process the interrupt event.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT67_PMC3IBF(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for PMC4OBE interrupt (INT68).
 *
 * This function serves as the ISR for the host read data from I/O 74h interrupt (INT68).
 * It is intended to handle events or conditions triggered by the PMC4OBE hardware.
 * Currently, the function is empty and should be implemented as needed.
 *
 * @note The function is marked with ISR_CODE_OEM, which may specify
 *       special attributes or placement for interrupt routines.
 */
void ISR_CODE_OEM Hook_IRQ_INT68_PMC4OBE(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT69 - PMC4IBF.
 *
 * This function is intended to handle the interrupt request (IRQ) associated with
 * INT69, which is related to the host send command/data to (I/O 78h/74h) EC
 * (Peripheral Module Controller 4 Input Buffer Full).
 * The function is currently empty and should be implemented with the appropriate
 * interrupt handling logic as required by the application.
 *
 * @note This function is marked with ISR_CODE_OEM, which may specify special
 *       attributes or placement for ISR routines in the project.
 */
void ISR_CODE_OEM Hook_IRQ_INT69_PMC4IBF(void)
{
}

/**
 * @brief Default interrupt handler for IRQ INT70.
 *
 * This function serves as a placeholder or "null" interrupt service routine (ISR)
 * for the IRQ INT70 interrupt vector. It is intended to be overridden by a
 * user-defined handler if specific processing is required for this interrupt.
 *
 * @note This function currently does not perform any operations.
 */
void ISR_CODE_OEM Hook_IRQ_INT70_Null(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT71 (I2BRAM).
 *
 * This function is intended to handle the interrupt request for INT71,
 * which is associated with the I2BRAM peripheral. The function is currently
 * implemented as an empty handler and should be populated with the necessary
 * interrupt handling logic as required by the application.
 */
void ISR_CODE_OEM Hook_IRQ_INT71_I2BRAM(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT72 (WKO70).
 *
 * This function serves as the interrupt handler for the GPE0 (INT72/WKO70), which is
 * associated with Wakeup Output 70 (WKO70). It is intended to be called
 * automatically when the corresponding interrupt is triggered.
 *
 * Note: The function body is currently empty and should be implemented
 *       with the required interrupt handling logic.
 */
void ISR_CODE_OEM Hook_IRQ_INT72_WKO70(void)
{
}

/**
 * @brief Interrupt Service Routine for INT73_WKO71 interrupt.
 *
 * This ISR handles the GPE1(INT73/WKO71) interrupt by clearing the corresponding interrupt enable and status flags.
 * If HP_CONNECTEDSTANDBY is defined, it also manages host connected standby flags and sets the wake source event.
 *
 * WU71, 	BIT1,	   WUEMR7, WUESR7, Reserved    ,Int_WKO71	,IER9, ISR9 	WUI25_GPE1	INT73
 *
 * Actions performed:
 * - Clears the interrupt enable bit for Int_WKO71 in IER9.
 * - Clears the interrupt status for Int_WKO71 in ISR9.
 * - If HP_CONNECTEDSTANDBY is enabled:
 *   - Resets internal connected standby flag.
 *   - Sets absent status to 0x01.
 *   - Sets the evt_pd1_Chg bit in the EC connected standby wake source variable.
 */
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
 * @brief Interrupt Service Routine (ISR) for IRQ INT74 (WKO72).
 *
 * This function is intended to handle the interrupt request for GPE2 (INT74/WKO72).
 * The function is currently empty and should be implemented with the required interrupt
 * handling logic as needed.
 *
 * @note This ISR should be registered with the appropriate interrupt
 * vector to ensure it is called when INT74 is triggered.
 */
void ISR_CODE_OEM Hook_IRQ_INT74_WKO72(void)
{
}

/**
 * @brief Interrupt Service Routine for INT75_WKO73 interrupt.
 *
 * This ISR handles the GPE3(INT75/WKO73) interrupt by clearing the corresponding interrupt enable bit
 * and acknowledging the interrupt. If HP_CONNECTEDSTANDBY is defined, it also clears the internal
 * connected standby flag and sets the abnormal wake source event.
 *
 * WU73,     BIT3,      WUEMR7, WUESR7, Reserved    ,Int_WKO73   ,IER9, ISR9   WUI27_GPE3  INT75
 *
 * Actions performed:
 * - Disables further INT75_WKO73 interrupts by clearing its enable bit in IER9.
 * - Acknowledges the interrupt by writing to ISR9.
 * - If HP_CONNECTEDSTANDBY is enabled:
 *   - Clears the internal connected standby flag.
 *   - Sets the abnormal wake source event flag.
 */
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
 * @brief Interrupt Service Routine (ISR) for IRQ INT76 WKO74.
 *
 * This function serves as the interrupt handler for the GPI4(INT76/WKO74) interrupt.
 * It is intended to be called automatically when the corresponding interrupt occurs.
 * Currently, the function is empty and should be implemented as needed to handle
 * the specific interrupt event.
 */
void ISR_CODE_OEM Hook_IRQ_INT76_WKO74(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT77 WKO75.
 *
 * This function serves as the interrupt handler for the GPI5(INT77/WKO75) interrupt source.
 * It is intended to be called automatically when the corresponding interrupt occurs.
 *
 * Note: The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT77_WKO75(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT78_WKO76.
 *
 * This function is intended to handle the interrupt request for GPI6(INT78/WKO76).
 * Currently, the ISR is empty and should be implemented as needed to handle
 * the specific interrupt event.
 *
 * @note The ISR_CODE_OEM macro is used to specify the appropriate attributes
 *       for the ISR function as required by the OEM platform.
 */
void ISR_CODE_OEM Hook_IRQ_INT78_WKO76(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT79 (WKO77).
 *
 * This function serves as the interrupt handler for the GPI7 (INT79/WKO77),
 * It is intended to be called automatically when the corresponding interrupt is triggered.
 *
 * Note: The function body is currently empty and should be implemented
 * with the required interrupt handling logic.
 */
void ISR_CODE_OEM Hook_IRQ_INT79_WKO77(void)
{
}

/**
 * @brief Enables the OEM interrupt by hooking into the interrupt system.
 *
 * This function is intended to set up or enable the necessary interrupt(s)
 * for the OEM (Original Equipment Manufacturer) layer. The implementation
 * should ensure that the relevant hardware or software interrupts are
 * properly configured and enabled.
 *
 * @note The function body is currently empty and should be implemented
 *       according to the specific requirements of the target platform.
 */
void ISR_CODE_OEM Hook_EnableInterrupt(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT80.
 *
 * This function serves as a placeholder or null handler for the INT80 interrupt.
 * It is intended to be overridden or filled in with specific interrupt handling logic as needed.
 * Currently, it performs no operations.
 */
void ISR_CODE_OEM Hook_IRQ_INT80_Null(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for SMBus Clock Held event (IRQ 81).
 *
 * This function is intended to handle the interrupt generated when the SMBus clock is held low,
 * which may indicate a bus error or a device holding the clock line. The function is currently
 * implemented as a placeholder and should be populated with the appropriate handling logic.
 *
 * @note This ISR is mapped to IRQ 81 and should be registered accordingly in the interrupt vector table.
 */
void ISR_CODE_OEM Hook_IRQ_INT81_SMBusClockHeld(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ_INT82_CEC.
 *
 * This function serves as the interrupt handler for the CEC (Consumer Electronics Control)
 * interrupt associated with IRQ_INT82. It is intended to be called automatically when
 * the corresponding interrupt is triggered.
 *
 * @note The function body is currently empty and should be implemented as needed to handle
 *       the specific interrupt event.
 */
void ISR_CODE_OEM Hook_IRQ_INT82_CEC(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT83 (H2RAMLPC).
 *
 * This function serves as the ISR for the INT83 interrupt, which is associated with
 * the H2RAMLPC (Host-to-RAM LPC) interface. It is intended to handle interrupt events
 * triggered by this specific source. The function is currently empty and should be
 * implemented with the required interrupt handling logic as needed.
 *
 * @note The actual implementation should ensure minimal execution time and proper
 *       interrupt flag handling to avoid missed or repeated interrupts.
 */
void ISR_CODE_OEM Hook_IRQ_INT83_H2RAMLPC(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT84 (Keyboard Valid).
 *
 * This function is intended to handle the interrupt triggered by the INT84
 * keyboard valid signal. It is currently implemented as an empty hook and
 * can be customized to process keyboard-related events or signals as needed.
 *
 * @note This function should be called automatically by the interrupt
 *       controller when the corresponding interrupt occurs.
 */
void ISR_CODE_OEM Hook_IRQ_INT84_KB_Valid(void)
{
}

/**
 * @brief Interrupt Service Routine for IRQ INT85 (Wakeup 88).
 *
 * WU88,    BIT0,      	WUEMR9, 	WUESR9, 	Reserved,	Int_WKO88,		IER10,	ISR10,  WUI40_GPH4 	(INT85)
 *
 * This ISR handles the interrupt triggered by the GPH4(INT85/WKO88) event.
 * It performs the following actions:
 * - Disables further interrupts for INT85 by clearing the corresponding mask in IER10.
 * - Clears the interrupt status for INT85 in ISR10.
 * - Sets the wakeup event status in WUESR9 by setting BIT0.
 * - Updates the TP wake status flag (u8TP_WAKE_STATUS) to indicate a wakeup event has occurred.
 */
void ISR_CODE_OEM Hook_IRQ_INT85_WKO88(void)
{
	CLEAR_MASK(IER10, Int_WKO88);
	ISR10 = Int_WKO88;
	WUESR9 = BIT0;
	u8TP_WAKE_STATUS = 1;
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT86 WKO89.
 *
 * This function is intended to handle the interrupt request (IRQ) associated with GPH5 (INT86/WKO89).
 * The implementation should contain the necessary logic to process the interrupt event.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT86_WKO89(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT87 WKO90.
 *
 * This function serves as the interrupt handler for the GPH6 (INT87/WKO90) interrupt.
 * It is intended to be called automatically when the corresponding interrupt occurs.
 *
 * @note The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT87_WKO90(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT88 WKO80.
 *
 * This function serves as the interrupt handler for the GPA3 (INT88/WKO80) interrupt.
 * It is intended to be called automatically when the corresponding interrupt occurs.
 *
 * Note: The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT88_WKO80(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT89 WKO81.
 *
 * This function serves as the interrupt handler for the GPA4 (INT89/WKO81) interrupt source.
 * It is intended to be called automatically when the corresponding interrupt occurs.
 *
 * Note: The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT89_WKO81(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT90 (WKO82).
 *
 * This function serves as the interrupt handler for the GPA5 (INT90/WKO82) interrupt,
 * The function is currently implemented as an empty handler and can be customized to handle specific interrupt
 * processing as required by the application.
 *
 * @note The ISR_CODE_OEM macro is used to ensure the correct attributes
 *       for the interrupt handler as per OEM requirements.
 */
void ISR_CODE_OEM Hook_IRQ_INT90_WKO82(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT91 (WKO83).
 *
 * This function is intended to handle the interrupt request for GPA6 (INT91/WKO83),
 * The implementation should contain the necessary logic to process the interrupt event.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT91_WKO83(void)
{
}

/**
 * @brief Interrupt Service Routine for IRQ INT92 (WKO84).
 *
 * This ISR handles the interrupt triggered by the GPB2 (INT92/WKO84) wake-up event.
 *
 * WU84,    BIT4,      	WUEMR8, 	WUESR8, 	Reserved,	Int_WKO84,		IER11,	ISR11,  WUI36_GPB2  (INT92)
 *
 * It performs the following actions:
 * - Clears the interrupt enable mask for WKO84 in IER11.
 * - Acknowledges the interrupt by setting the corresponding bit in ISR11.
 * - If HP_CONNECTEDSTANDBY is defined, it clears the internal connected standby flag
 *   and sets the event flag to disable the keyboard as a wake source.
 *
 * @note The connected standby handling is conditional on the HP_CONNECTEDSTANDBY macro.
 */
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
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT93 (WKO85).
 *
 * This function is intended to handle the interrupt request for GPC0 (INT93/WKO85),
 * The implementation should contain the necessary logic to process the interrupt event.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT93_WKO85(void)
{
}

/**
 * @brief Interrupt Service Routine for INT94_WKO86 interrupt.
 *
 * WU86,    BIT6,      	WUEMR8, 	WUESR8, 	Reserved,	Int_WKO86,		IER11,	ISR11,  WUI38_GPC7  (INT94)
 *
 * This ISR handles the GPC7 (INT94/WKO86) wake-up interrupt. It clears the interrupt enable
 * and status flags for the WKO86 interrupt. If HP_CONNECTEDSTANDBY is defined,
 * it resets the internal connected standby flag and sets the abnormal event wake source.
 *
 * @note The connected standby handling is conditional on the HP_CONNECTEDSTANDBY macro.
 */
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
 * @brief Interrupt Service Routine (ISR) for IRQ INT95 (WKO87).
 *
 * This function serves as the interrupt handler for the GPD7 (INT95/WKO87).
 * It is intended to be called automatically when the corresponding interrupt occurs.
 *
 * @note The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT95_WKO87(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT96_WKO91.
 *
 * This function is intended to handle the interrupt request for GPA0 (INT96/WKO91).
 * Currently, the ISR is empty and should be implemented as needed to handle
 * the specific interrupt event.
 *
 * @note The ISR_CODE_OEM macro may define attributes specific to the OEM ISR implementation.
 */
void ISR_CODE_OEM Hook_IRQ_INT96_WKO91(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT97/WKO92.
 *
 * This function serves as the interrupt handler for the GPA1 (INT97/WKO92) interrupt source.
 * It is intended to be called automatically when the corresponding interrupt occurs.
 *
 * @note The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT97_WKO92(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT98 (WKO93).
 *
 * This function serves as the interrupt handler for the GPA2 (INT98/WKO93) interrupt,
 * The function is currently implemented as an empty handler and can be customized to handle specific interrupt
 * processing as required by the application.
 *
 * @note The ISR_CODE_OEM macro is used to ensure correct placement and
 *       attributes for the interrupt service routine as per OEM requirements.
 */
void ISR_CODE_OEM Hook_IRQ_INT98_WKO93(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT99 (WKO94).
 *
 * This function is intended to handle the interrupt request for INT99,
 * The function is currently implemented as an empty handler and should be populated with
 * the required interrupt handling logic as needed.
 *
 * @note The ISR_CODE_OEM macro is used for platform-specific ISR attributes.
 */
void ISR_CODE_OEM Hook_IRQ_INT99_WKO94(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT100 WKO95.
 *
 * This function is intended to handle the interrupt request associated with GPC2(INT100/WKO95).
 * The function is currently empty and should be implemented with the required interrupt handling logic.
 *
 * @note The ISR_CODE_OEM macro is used for platform-specific ISR attributes or qualifiers.
 */
void ISR_CODE_OEM Hook_IRQ_INT100_WKO95(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT101 WKO96.
 *
 * This function serves as the interrupt handler for the GPF0 (INT101/WKO96) interrupt source.
 * It is intended to be called automatically when the corresponding interrupt occurs.
 *
 * @note The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT101_WKO96(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT102 (WKO97).
 *
 * This function is intended to handle the interrupt request for GPF1 (INT102/WKO97),
 * The function is currently empty and should be implemented with the required interrupt
 * handling logic as needed.
 *
 * @note This function should be registered with the interrupt controller
 *       to ensure it is called when the corresponding interrupt occurs.
 */
void ISR_CODE_OEM Hook_IRQ_INT102_WKO97(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT103 (WKO98).
 *
 * This function is intended to handle the interrupt triggered by GPF2 (INT103/WKO98).
 * Currently, the function is empty and should be implemented as needed to handle the specific
 * interrupt event.
 *
 * @note The ISR_CODE_OEM macro is used for platform-specific ISR attributes or qualifiers.
 */
void ISR_CODE_OEM Hook_IRQ_INT103_WKO98(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT104_WKO99.
 *
 * This function is intended to handle the interrupt request (IRQ) for GPF3 (INT104/WKO99).
 * Currently, the function is empty and should be implemented with the required
 * interrupt handling logic as needed.
 *
 * @note The ISR_CODE_OEM macro is used to specify attributes or qualifiers
 *       specific to OEM ISR functions.
 */
void ISR_CODE_OEM Hook_IRQ_INT104_WKO99(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT105 (WKO100).
 *
 * This function serves as the interrupt handler for the GPA7 (INT105/WKO100),
 * The function is currently implemented as an empty handler and can be customized to
 * handle specific interrupt processing as required.
 *
 * @note The ISR_CODE_OEM macro is used to apply platform-specific attributes
 *       or qualifiers to the ISR function.
 */
void ISR_CODE_OEM Hook_IRQ_INT105_WKO100(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for INT106_WKO101 interrupt.
 *
 * This ISR handles the GPB0(INT106/WKO101) wake-up interrupt. It performs the following actions:
 * - Clears the interrupt enable mask for Int_WKO101 in IER13.
 * - Acknowledges the interrupt by writing to ISR13.
 * - If HP_CONNECTEDSTANDBY is defined, it clears the internal host connected standby flag
 *   and sets the wake source event for IO extension interrupt.
 *
 * WU101,   BIT5,      	WUEMR10,	WUESR10,	Reserved,	Int_WKO101,		IER13,	ISR13,  WUI53_GPB0  (INT106)
 *
 * This function is typically used to manage wake-up events and related power management logic.
 */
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
 * @brief Interrupt Service Routine for INT107_WKO102.
 *
 * This ISR handles the interrupt triggered by GPB1 (INT107/WKO102). It performs the following actions:
 * - Clears the interrupt enable mask for Int_WKO102 in IER13.
 * - Acknowledges the interrupt by setting the corresponding bit in ISR13.
 * - If HP_CONNECTEDSTANDBY is defined, it clears the internal connected standby flag
 *   and sets the lid change event as a wake source.
 *
 * WU102,   BIT6,      	WUEMR10,	WUESR10,	Reserved,	Int_WKO102,		IER13,	ISR13,  WUI54_GPB1  (INT107)
 *
 * @note The code within the HP_CONNECTEDSTANDBY block is always executed if the macro is defined,
 *       as the conditional is commented out.
 */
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
 * @brief Interrupt Service Routine (ISR) for IRQ INT108_WKO103.
 *
 * This function is intended to handle the interrupt request for GPB3 (INT108/WKO103).
 * Currently, the ISR is empty and should be implemented as needed to handle
 * the specific interrupt event.
 *
 * @note The ISR_CODE_OEM macro may define attributes or qualifiers specific to the OEM platform.
 */
void ISR_CODE_OEM Hook_IRQ_INT108_WKO103(void)
{
}

/**
 * @brief Interrupt Service Routine for INT109_WKO104 interrupt.
 *
 * This ISR handles the GPB5 (INT109/WKO104) wake-up interrupt. It clears the interrupt enable
 * and status flags for the corresponding interrupt. If HP_CONNECTEDSTANDBY is defined,
 * it also clears the internal connected standby flag and sets the adapter change event
 * as a wake source.
 *
 * WU104,   BIT0,      	WUEMR11,	WUESR11,	Reserved,	Int_WKO104, 	IER13, 	ISR13,  WUI56_GPB5  (INT109)
 *
 * @note The behavior inside the HP_CONNECTEDSTANDBY block is always executed as the
 *       condition is commented out.
 */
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
 * @brief Interrupt Service Routine (ISR) for IRQ INT110_WKO105.
 *
 * This function is intended to handle the interrupt request for GPB6(INT110/WKO105).
 * Currently, the ISR is empty and should be implemented as needed to handle
 * the specific interrupt event.
 *
 * @note The ISR_CODE_OEM macro may define attributes or qualifiers specific to the OEM platform.
 */
void ISR_CODE_OEM Hook_IRQ_INT110_WKO105(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT111/WKO106.
 *
 * This function serves as the interrupt handler for the INT111/WKO106 interrupt source.
 * It is intended to be called automatically when the corresponding interrupt is triggered.
 *
 * Note: The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT111_WKO106(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT112 (WKO107).
 *
 * This function serves as the interrupt handler for the GPC1 (INT112/WKO107) interrupt,
 * The function is currently implemented as an empty handler and can be extended to include
 * custom interrupt processing logic as required by the application.
 *
 * @note The ISR_CODE_OEM macro is used to ensure correct placement and
 *       attributes for the ISR as per OEM requirements.
 */
void ISR_CODE_OEM Hook_IRQ_INT112_WKO107(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT113 (WKO108).
 *
 * This function is intended to handle the interrupt request for GPC3 (INT113/WKO108),
 * The function is currently implemented as an empty handler and should be populated with
 * the required interrupt handling logic as needed.
 *
 * @note The ISR_CODE_OEM macro is used to ensure proper placement and
 * attributes for the ISR as required by the OEM platform.
 */
void ISR_CODE_OEM Hook_IRQ_INT113_WKO108(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT114 (WKO109).
 *
 * This function is intended to handle the interrupt request for GPC5 (INT114/WKO109),
 * The function is currently empty and should be implemented with the required interrupt
 * handling logic as needed.
 *
 * @note The ISR_CODE_OEM macro is used for platform-specific ISR attributes.
 */
void ISR_CODE_OEM Hook_IRQ_INT114_WKO109(void)
{
#ifdef HP_GAMING_EXT_MCU_KEYBOARD
	CLEAR_MASK(IER14, Int_WKO109);
	ISR14 = Int_WKO109;
	WUEMR11 = BIT5;
#ifdef HP_CONNECTEDSTANDBY
	//if(xEC_HostCSFlg)
	{
		u8CS_INTERNAL_FLAG = FALSE;
		SET_MASK(u16EC_CS_WAKE_SOURCE, evt_KBMCU_int);
	}
#endif
#endif
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT115 (WKO110).
 *
 * This function is intended to handle the interrupt request for GPD3 (INT115/WKO110),
 * The implementation should contain the necessary logic to process the interrupt event.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT115_WKO110(void)
{
}

/**
 * @brief Interrupt Service Routine for INT116_WKO111 wake-up event.
 *
 * This ISR handles the wake-up event triggered by INT116_WKO111. It clears the corresponding interrupt enable
 * and status flags. If PLTRST_WUI63_Support is enabled, it sets the wake-up event status and marks a platform reset.
 * If HP_CONNECTEDSTANDBY is defined, it clears the internal connected standby flag and sets the adapter change
 * event as the EC wake source.
 *
 * WU111,   BIT7,      	WUEMR11,	WUESR11,	Reserved,	Int_WKO111, 	IER14, 	ISR14,  WUI63_GPD4  (INT116)
 *
 * @note The behavior of this ISR depends on the compile-time configuration macros:
 *       - PLTRST_WUI63_Support
 *       - HP_CONNECTEDSTANDBY
 */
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
 * @brief Interrupt Service Routine (ISR) for IRQ INT117 (WKO112).
 *
 * This function serves as the interrupt handler for the GPD5 (INT117/WKO112) interrupt,
 * It is intended to be called automatically when the corresponding interrupt is triggered.
 *
 * @note The function body is currently empty and should be implemented
 *       with the required interrupt handling logic.
 */
void ISR_CODE_OEM Hook_IRQ_INT117_WKO112(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT118 (WKO113).
 *
 * This function is called when the interrupt GPD6 (INT118/WKO113) occurs.
 * Implement the required interrupt handling logic within this function.
 *
 * @note This function is currently empty and should be filled with the appropriate ISR code.
 */
void ISR_CODE_OEM Hook_IRQ_INT118_WKO113(void)
{
}

/**
 * @brief Interrupt Service Routine for INT119_WKO114.
 *
 * This ISR handles the interrupt triggered by GPE4 (WKO114/WKO114) on INT119.
 * It performs the following actions:
 * - Clears the interrupt enable mask for Int_WKO114 in IER14.
 * - Acknowledges the interrupt by writing to ISR14.
 * - If HP_CONNECTEDSTANDBY is defined:
 *   - Resets the internal connected standby flag.
 *   - Sets the AC change event in the EC connected standby wake source.
 *
 * WU114,    BIT2,      WUEMR12,WUESR12,Reserved   , Int_WKO114, IER14, ISR14  		WUI66_GPE4  INT119
 *
 * This function is typically used to manage wake events and power state transitions
 * in systems supporting connected standby.
 */
void ISR_CODE_OEM Hook_IRQ_INT119_WKO114(void)
{
	CLEAR_MASK(IER14, Int_WKO114);
	ISR14 = Int_WKO114;
#ifdef SUPPORT_ACOK_INT

	if (SystemIsS0)
	{
		if (!Read_ACIN() && IS_MASK_SET(u8EVENT_STATUS, adapter_pin_quick))
		{
			HookAdapterOutProtection();
			CPU_Prochot_Check();
			GPU_Prochot_Check();
		}
	}

#endif
#ifdef HP_CONNECTEDSTANDBY
	//if(xEC_HostCSFlg)
	{
		u8CS_INTERNAL_FLAG = FALSE;
		SET_MASK(u16EC_CS_WAKE_SOURCE, evt_ac_chg);
	}
#endif
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT120_WKO115.
 *
 * This function is intended to handle the interrupt triggered by GPG0 (INT120/WKO115).
 * Currently, the ISR is empty and should be implemented as needed to handle
 * the specific interrupt event.
 *
 * @note The ISR_CODE_OEM macro is used for platform-specific ISR attributes.
 */
void ISR_CODE_OEM Hook_IRQ_INT120_WKO115(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT121 (WKO116).
 *
 * This function is intended to handle the interrupt request for GPG1 (INT121/WKO116),
 * The function is currently empty and should be implemented with the required interrupt handling logic.
 *
 * @note The ISR_CODE_OEM macro is used for platform-specific ISR attributes.
 */
void ISR_CODE_OEM Hook_IRQ_INT121_WKO116(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT122_WKO117.
 *
 * This function is intended to handle the interrupt triggered by GPG2(INT122/WKO117).
 * Currently, the ISR is empty and should be implemented as needed to handle
 * the specific interrupt event.
 *
 * @note The ISR_CODE_OEM macro is used for platform-specific ISR attributes.
 */
void ISR_CODE_OEM Hook_IRQ_INT122_WKO117(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT123 and WKO118.
 *
 * This function serves as the interrupt handler for the GPG6 (INT123/WKO118) interrupt,
 * The function is intended to be called automatically when the corresponding interrupt
 * occurs. Implement the required interrupt handling logic within this function.
 *
 * @note Ensure that the interrupt is properly configured and enabled in the
 *       system initialization code.
 */
void ISR_CODE_OEM Hook_IRQ_INT123_WKO118(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT124_WKO119.
 *
 * This function serves as the interrupt handler for the GPI0 (INT124/WKO119) interrupt source.
 * It is intended to be called automatically when the corresponding interrupt is triggered.
 *
 * Note: The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT124_WKO119(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT125_WKO120.
 *
 * This function is intended to handle the interrupt request for GPI1 (INT125/WKO120).
 * Currently, the ISR is empty and should be implemented as needed to handle
 * the specific interrupt event.
 *
 * @note The ISR_CODE_OEM macro is used for platform-specific ISR attributes.
 */
void ISR_CODE_OEM Hook_IRQ_INT125_WKO120(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT126 (WKO121).
 *
 * This function is intended to handle the interrupt request for GPI2 (INT126/WKO121),
 * The function is currently implemented as an empty handler and should be filled in with
 * the appropriate interrupt handling logic as required by the application.
 *
 * @note The ISR_CODE_OEM macro is used to apply any necessary attributes
 *       or qualifiers for OEM-specific interrupt routines.
 */
void ISR_CODE_OEM Hook_IRQ_INT126_WKO121(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT127/WKO122.
 *
 * This function serves as the interrupt handler for the GPI3 (INT127/WKO122) interrupt source.
 * It is intended to be called automatically when the corresponding interrupt is triggered.
 *
 * @note The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT127_WKO122(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT128_WKO128.
 *
 * This function is intended to handle the interrupt request for GPJ0 (INT128/WKO128).
 * Currently, the function is empty and should be implemented as needed to
 * process the specific interrupt event.
 *
 * @note The ISR_CODE_OEM macro is used for platform-specific ISR attributes.
 */
void ISR_CODE_OEM Hook_IRQ_INT128_WKO128(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ_INT129_WKO129.
 *
 * This function is intended to handle the interrupt request for GPJ1 (INT129/WKO129).
 * The implementation is currently empty and should be filled with the required
 * interrupt handling logic as needed.
 *
 * @note The ISR_CODE_OEM macro is used for platform-specific ISR attributes.
 */
void ISR_CODE_OEM Hook_IRQ_INT129_WKO129(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT130 (WKO130).
 *
 * This function is intended to handle the interrupt request for INT130 (Wakeup Output 130).
 * Currently, the function is empty and should be implemented as needed to process the interrupt.
 *
 * @note The function should be registered with the interrupt controller to be invoked when
 *       IRQ INT130 occurs.
 */
void ISR_CODE_OEM Hook_IRQ_INT130_WKO130(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ 131 (WKO131).
 *
 * This function is intended to handle the interrupt request for GPJ3 (INT131/WKO131),
 * The function is currently empty and should be implemented with the required interrupt
 * handling logic as needed.
 *
 * @note The ISR_CODE_OEM macro is used to specify the appropriate attributes
 *       for the interrupt service routine as required by the OEM platform.
 */
void ISR_CODE_OEM Hook_IRQ_INT131_WKO131(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ_INT132_WKO132.
 *
 * This function is intended to handle the interrupt request for GPJ4 (INT132/WKO132).
 * Currently, the function is empty and should be implemented as needed to process
 * the specific interrupt event.
 *
 * @note The ISR_CODE_OEM macro is used for ISR-specific attributes or qualifiers.
 */
void ISR_CODE_OEM Hook_IRQ_INT132_WKO132(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT133 (WKO133).
 *
 * This function is intended to handle the interrupt request for GPJ5 (INT133/WKO133).
 * Currently, the ISR is empty and should be implemented as needed to handle the specific
 * interrupt event.
 *
 * @note The actual implementation should be provided based on the application's requirements.
 */
void ISR_CODE_OEM Hook_IRQ_INT133_WKO133(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ_INT134_WKO134.
 *
 * This function is intended to handle the interrupt request for GPJ6 (INT134/WKO134).
 * Currently, the function is empty and should be implemented as needed to process
 * the corresponding interrupt.
 *
 * @note The ISR_CODE_OEM macro is used for platform-specific ISR attributes.
 */
void ISR_CODE_OEM Hook_IRQ_INT134_WKO134(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT135 (WKO135).
 *
 * This function is intended to handle the interrupt request for GPJ7 (INT135/WKO135).
 * The implementation should be provided to manage the specific interrupt event as required.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT135_WKO135(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT136 (WKO136).
 *
 * This function is intended to handle the interrupt request for GPL0 (INT136/WKO136).
 * Currently, the ISR is empty and should be implemented as needed to handle the specific
 * interrupt event.
 *
 * @note The function is marked with ISR_CODE_OEM, which may specify special attributes
 *       or placement for interrupt routines in the OEM codebase.
 */
void ISR_CODE_OEM Hook_IRQ_INT136_WKO136(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT137 (Wakeup Output 137).
 *
 * This function is intended to handle the interrupt triggered by GPL1 (INT137/WKO137),
 * The function is currently implemented as an empty handler and should be populated with
 * the required interrupt handling logic as needed.
 *
 * @note This function is marked with ISR_CODE_OEM, which may specify
 *       special attributes or placement for ISR routines in the OEM codebase.
 */
void ISR_CODE_OEM Hook_IRQ_INT137_WKO137(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ_INT138_WKO138.
 *
 * This function is intended to handle the interrupt request for GPL2 (INT138/WKO138).
 * The implementation should contain the necessary logic to process the interrupt event.
 *
 * @note This function is marked with ISR_CODE_OEM, which may specify attributes
 *       or qualifiers required for ISR functions in this project.
 */
void ISR_CODE_OEM Hook_IRQ_INT138_WKO138(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ_INT139_WKO139.
 *
 * This function is intended to handle the interrupt request for GPL3 (INT139/WKO139).
 * Currently, the function is empty and should be implemented with the required interrupt handling logic.
 *
 * @note The ISR_CODE_OEM macro is used for platform-specific ISR attributes or qualifiers.
 */
void ISR_CODE_OEM Hook_IRQ_INT139_WKO139(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT140 (WKO140).
 *
 * This function is intended to handle the interrupt request for GPL4 (INT140/WKO140).
 * Currently, the ISR is empty and should be implemented as needed to handle the specific
 * interrupt event.
 *
 * @note The function is marked with ISR_CODE_OEM, which may specify special attributes
 *       or placement for interrupt routines in this project.
 */
void ISR_CODE_OEM Hook_IRQ_INT140_WKO140(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT141 (Wakeup Output 141).
 *
 * This function is intended to handle the interrupt triggered by GPL5 (INT141/WKO141).
 * Currently, the ISR is empty and should be implemented as needed to handle
 * the specific interrupt event.
 *
 * @note The function is marked with ISR_CODE_OEM, which may specify
 *       compiler-specific attributes for interrupt routines.
 */
void ISR_CODE_OEM Hook_IRQ_INT141_WKO141(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ_INT142_WKO142.
 *
 * This function is intended to handle the interrupt request for GPL6 (INT142/WKO142).
 * The implementation should contain the necessary logic to service this interrupt.
 *
 * @note This function is marked with ISR_CODE_OEM, which may specify special
 *       attributes or placement for interrupt routines as required by the OEM.
 */
void ISR_CODE_OEM Hook_IRQ_INT142_WKO142(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ 143.
 *
 * This function serves as a placeholder or null handler for IRQ 143.
 * It is intended to be overridden or used when no specific handler is required.
 *
 * @note The function is currently empty and does not perform any operations.
 */
void ISR_CODE_OEM Hook_IRQ_INT143_Null(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT144 WKO123.
 *
 * This function serves as the interrupt handler for the INT144 WKO123 interrupt.
 * It is intended to be called automatically when the corresponding interrupt occurs.
 *
 * Note: The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT144_WKO123(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT145_WKO124.
 *
 * This function serves as the interrupt handler for the INT145_WKO124 interrupt.
 * It is intended to be called automatically when the corresponding interrupt is triggered.
 *
 * Note: The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT145_WKO124(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ_INT146_WKO125.
 *
 * This function is intended to handle the interrupt request for IRQ_INT146_WKO125.
 * Currently, the ISR is empty and should be implemented as needed to handle the
 * specific interrupt event.
 *
 * @note The ISR_CODE_OEM macro may specify attributes or qualifiers required for
 *       the ISR in the target environment.
 */
void ISR_CODE_OEM Hook_IRQ_INT146_WKO125(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT147 (WKO126).
 *
 * This function is intended to handle the interrupt request for INT147,
 * which is associated with Wakeup Output 126 (WKO126). The function is
 * currently implemented as an empty handler and should be populated with
 * the required interrupt handling logic as needed.
 *
 * @note This ISR should be registered appropriately in the interrupt vector table.
 */
void ISR_CODE_OEM Hook_IRQ_INT147_WKO126(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ_INT148_WKO127.
 *
 * This function is intended to handle the interrupt request for GPH7 (INT148/WKO127).
 * The function is currently empty and should be implemented with the required interrupt handling logic.
 *
 * @note This function should be registered with the interrupt controller to
 *       ensure it is called when the corresponding interrupt occurs.
 */
void ISR_CODE_OEM Hook_IRQ_INT148_WKO127(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT149 - PMC5OBE.
 *
 * This function serves as the interrupt handler for the host get data from I/O 7Ah interrupt (IRQ INT149).
 * It is intended to be called automatically when the corresponding interrupt occurs.
 * Currently, the function is empty and should be implemented as needed to handle
 * the specific interrupt event.
 */
void ISR_CODE_OEM Hook_IRQ_INT149_PMC5OBE(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT150 (PMC5IBF).
 *
 * This function is intended to handle the interrupt request for INT150,
 * which is associated with the host send command/data (I/O 7Ch/7Ah) to EC
 * (Power Management Controller 5 Input Buffer Full) event.
 * The function is currently empty and should be implemented with the required
 * interrupt handling logic as needed.
 *
 * @note This function should be registered with the interrupt controller to
 *       ensure it is called when the corresponding interrupt occurs.
 */
void ISR_CODE_OEM Hook_IRQ_INT150_PMC5IBF(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ 151 (VCI).
 *
 * This function is intended to handle the interrupt request (IRQ) number 151,
 * which is associated with the VCI (Voltage Compare Interface) module.
 * The function is currently implemented as an empty hook and should be
 * populated with the appropriate interrupt handling logic as required.
 *
 * @note The ISR_CODE_OEM macro is used to specify attributes or qualifiers
 *       specific to OEM ISR implementations.
 */
void ISR_CODE_OEM Hook_IRQ_INT151_VCI(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ 152: Platform Environment Control Interface (PECI).
 *
 * This function serves as the interrupt handler for the PECI interface.
 * It is triggered when IRQ 152 occurs. The function should contain the
 * necessary logic to handle PECI-related interrupts.
 *
 * @note Currently, the ISR is empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT152_PECI(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for eSPI (Enhanced Serial Peripheral Interface) interrupt INT153.
 *
 * This ISR handles the eSPI interrupt when PECI_OVER_ESPI_INTERRUPT_MODE is enabled. It performs the following actions:
 * - Clears the PUT_PC_STATUS flag in ESPCTRL0 if set.
 * - Clears all channel enable/deassert flags in ESGCTRL0 if any are set.
 * - Clears the Upstream_Channel_Disable and Upstream_Done flags in ESUCTRL0 if set.
 * - (Commented out) Handles OOB (Out-Of-Band) status and data processing for specific command patterns.
 * - Calls check_erpmc_oob_commands() to process eRPMc OOB commands.
 * - Sets the Int_eSPI mask in IER19 to re-enable the interrupt.
 *
 * Note: Some OOB handling code is commented out and may be enabled as needed.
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
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT154 (eSPIVW).
 *
 * This function is intended to handle the interrupt request for INT154,
 * which is associated with the eSPIVW peripheral. The function is currently
 * implemented as an empty hook and should be populated with the necessary
 * interrupt handling logic as required by the application.
 *
 * @note The ISR_CODE_OEM macro is used for platform-specific ISR attributes.
 */
void ISR_CODE_OEM Hook_IRQ_INT154_eSPIVW(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT155 (P80P81).
 *
 * This function is intended to handle the interrupt request for INT155,
 * which is associated with the P80 and P81 pins. The function is currently
 * implemented as an empty hook and should be populated with the required
 * interrupt handling logic as needed.
 *
 * @note This function should be registered with the interrupt controller
 *       to ensure it is called when the corresponding interrupt occurs.
 */
void ISR_CODE_OEM Hook_IRQ_INT155_P80P81(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ 156 with no operation.
 *
 * This function serves as a placeholder or default handler for IRQ 156.
 * It is intended to be overridden or replaced with a specific handler if needed.
 * The function currently performs no actions.
 */
void ISR_CODE_OEM Hook_IRQ_INT156_Null(void)
{
}

/**
 * @brief Interrupt Service Routine for External Timer 3 (INT157_ET3).
 *
 * This ISR handles events related to the external timer interrupt. Its behavior is
 * conditional based on compile-time flags:
 *
 * - If HP_CONNECTEDSTANDBY is defined and the host connected standby flag is set,
 *   it sets the external timer event in the EC wake source mask.
 * - If HP_LID_BAT_STORAGE_MODE is defined and the auto storage wake set flag is set,
 *   it updates the auto storage wake variable based on the wake set value.
 *
 * @note The actual actions performed depend on the system configuration and the
 *       current state of the relevant flags.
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
 * @brief Interrupt Service Routine (ISR) hook for software interrupt INT158.
 *
 * This function serves as the ISR for the software interrupt with vector number 158.
 * It is intended to be called automatically when the corresponding interrupt occurs.
 * Currently, the function is empty and should be implemented as needed to handle
 * the specific interrupt event.
 */
void ISR_CODE_OEM Hook_IRQ_INT158_SW(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ 159, associated with the PLL (Phase-Locked Loop).
 *
 * This function is intended to handle interrupts triggered by the PLL hardware.
 * The implementation should contain the necessary logic to respond to PLL-related events.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT159_PLL(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT175 (ET4).
 *
 * This function is intended to handle the interrupt request for INT175,
 * which is associated with the ET4 peripheral. The function is currently
 * implemented as an empty hook and should be filled with the appropriate
 * interrupt handling code as needed.
 *
 * @note The ISR_CODE_OEM macro is used for platform-specific ISR attributes.
 */
void ISR_CODE_OEM Hook_IRQ_INT175_ET4(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT176_WKO148.
 *
 * This function serves as the interrupt handler for the GPM4 (INT176/WKO148) interrupt source.
 * It is intended to be called automatically when the corresponding interrupt is triggered.
 *
 * Note: The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT176_WKO148(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT177 (WKO149).
 *
 * This function serves as the interrupt handler for the GPM5 (INT177/WKO149) interrupt,
 * The function is currently implemented as an empty handler and should be populated with
 * the required interrupt handling logic as needed.
 *
 * @note Ensure that any required interrupt flag clearing or specific
 *       hardware handling is implemented within this function.
 */
void ISR_CODE_OEM Hook_IRQ_INT177_WKO149(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT178 WKO150.
 *
 * This function serves as the interrupt handler for the GPM6 (INT178/WKO150) interrupt source.
 * It is intended to be called automatically when the corresponding interrupt occurs.
 *
 * Note: The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT178_WKO150(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT179 (WKO151).
 *
 * This function is called when the IRQ INT179 (Wakeup Output 151) interrupt occurs.
 * It is intended to handle the interrupt event for WKO151.
 *
 * @note The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT179_WKO151(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for I3C Master 1 (IRQ INT180).
 *
 * This function is intended to handle the interrupt request (IRQ) for the I3C Master 1 interface,
 * corresponding to interrupt vector INT180. The function is currently empty and should be implemented
 * with the necessary interrupt handling logic as required by the application.
 *
 * @note The ISR_CODE_OEM macro may define attributes specific to the OEM ISR implementation.
 */
void ISR_CODE_OEM Hook_IRQ_INT180_I3C_Master1(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for I3C Master 2 (IRQ 181).
 *
 * This function is called when interrupt 181, associated with the I3C Master 2 interface,
 * is triggered. Implement custom interrupt handling logic for I3C Master 2 in this function.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT181_I3C_Master2(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for I3C Slave 1 (IRQ_INT182).
 *
 * This function is called when the IRQ_INT182 interrupt is triggered,
 * which is associated with the I3C Slave 1 peripheral. Implement the
 * necessary interrupt handling logic within this function to respond
 * to I3C Slave 1 events.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT182_I3C_Slave1(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for I3C Slave 2 (IRQ_INT183).
 *
 * This function is called when the interrupt INT183, associated with the I3C Slave 2 interface,
 * is triggered. It serves as a hook for handling I3C Slave 2 specific interrupt events.
 *
 * @note The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT183_I3C_Slave2(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for USB interrupt (INT184).
 *
 * This function is intended to handle the USB interrupt (INT184).
 * Currently, the function is empty and should be implemented as needed
 * to process USB-related interrupt events.
 *
 * @note This function should be registered with the interrupt controller
 *       to be called when the INT184 (USB) interrupt occurs.
 */
void ISR_CODE_OEM Hook_IRQ_INT184_USB(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for USB Watchdog Timer (WDT) interrupt (INT185).
 *
 * This function is intended to handle the interrupt triggered by the USB Watchdog Timer.
 * It is currently implemented as an empty handler and should be filled with the required
 * interrupt handling logic as needed.
 *
 * @note The function is marked with ISR_CODE_OEM, which may specify special attributes
 *       or placement for ISR routines in this project.
 */
void ISR_CODE_OEM Hook_IRQ_INT185_USB_WDT(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT186_WKO152.
 *
 * This function serves as the interrupt handler for the INT186_WKO152 interrupt.
 * It is intended to be called automatically when the corresponding interrupt occurs.
 *
 * Note: The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT186_WKO152(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT187_WKO153.
 *
 * This function serves as the interrupt handler for the INT187_WKO153 interrupt.
 * It is intended to be called automatically when the corresponding interrupt occurs.
 *
 * Note: The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT187_WKO153(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT188 WKO154.
 *
 * This function serves as the interrupt handler for the INT188 WKO154 interrupt source.
 * It is intended to be called automatically when the corresponding interrupt occurs.
 *
 * Note: The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT188_WKO154(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT189 WKO155.
 *
 * This function serves as the interrupt handler for the INT189 WKO155 interrupt source.
 * It is intended to be called automatically when the corresponding interrupt occurs.
 *
 * @note The function body is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT189_WKO155(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT190 (WKO156).
 *
 * This function serves as the interrupt handler for the INT190 interrupt,
 * which is associated with the WKO156 wakeup source. The function is
 * currently implemented as an empty handler and can be customized to
 * handle specific interrupt processing as required.
 *
 * @note The ISR_CODE_OEM macro is used to specify attributes or qualifiers
 *       for the ISR as per OEM requirements.
 */
void ISR_CODE_OEM Hook_IRQ_INT190_WKO156(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT191 (WKO157).
 *
 * This function is intended to handle the interrupt request for INT191,
 * which is associated with wakeup output 157 (WKO157). The function is
 * currently implemented as an empty handler and should be populated with
 * the required interrupt handling logic as needed.
 *
 * @note This ISR should be registered appropriately in the interrupt vector table.
 */
void ISR_CODE_OEM Hook_IRQ_INT191_WKO157(void)
{
}

/**
 * @brief Interrupt Service Routine for WKO[158] (IRQ_INT192).
 *
 * This function serves as the interrupt handler for the WKO[158] interrupt source,
 * corresponding to IRQ_INT192. It is intended to be called automatically when the
 * associated interrupt is triggered.
 *
 * @note The function body is currently empty and should be implemented as needed.
 *
 * @return void
 */
void ISR_CODE_OEM Hook_IRQ_INT192_WKO158(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT193 (WKO159).
 *
 * This function is intended to handle the interrupt triggered by
 * the INT193 (WKO159) source. The implementation should contain
 * the necessary logic to process the interrupt event.
 *
 * Note: The function is currently empty and should be implemented
 * as required by the application.
 */
void ISR_CODE_OEM Hook_IRQ_INT193_WKO159(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT194 (WKO160).
 *
 * This function is intended to handle the interrupt request for INT194,
 * which is associated with WKO160. The function is currently empty and
 * should be implemented with the required interrupt handling logic.
 *
 * @note The ISR_CODE_OEM macro may specify attributes or qualifiers
 *       specific to the OEM's ISR implementation requirements.
 */
void ISR_CODE_OEM Hook_IRQ_INT194_WKO160(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for IRQ INT195 (WKO161).
 *
 * This function serves as the interrupt handler for the INT195 interrupt,
 * which is associated with the WKO161 wakeup source. The function is
 * currently implemented as an empty handler and can be customized to
 * handle specific interrupt processing as required.
 *
 * @note The ISR_CODE_OEM macro is used for platform-specific ISR attributes.
 */
void ISR_CODE_OEM Hook_IRQ_INT195_WKO161(void)
{
}

/**
 * @brief Default interrupt handler for IRQ 196.
 *
 * This function serves as a placeholder (null handler) for IRQ 196.
 * It is intended to be overridden by a user-defined handler if specific
 * interrupt processing is required. If not overridden, this function
 * will be called when IRQ 196 is triggered, and it will perform no action.
 */
void ISR_CODE_OEM Hook_IRQ_INT196_Null(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ 197.
 *
 * This function serves as a placeholder or null handler for interrupt 197.
 * It is intended to be used when no specific interrupt handling is required.
 * The function is marked with ISR_CODE_OEM to indicate its use as an ISR.
 */
void ISR_CODE_OEM Hook_IRQ_INT197_Null(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ 198 with no operation.
 *
 * This function serves as a placeholder or default handler for interrupt 198.
 * It is intended to be overridden or used when no specific handler is required.
 *
 * @note The function is marked with ISR_CODE_OEM, which may specify special
 *       attributes for ISR functions (such as section placement or calling convention).
 */
void ISR_CODE_OEM Hook_IRQ_INT198_Null(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ 199 with no operation.
 *
 * This function serves as a placeholder or default handler for IRQ 199.
 * It is intended to be overridden or used when no specific handler is required.
 *
 * @note This function currently performs no actions.
 */
void ISR_CODE_OEM Hook_IRQ_INT199_Null(void)
{
}

/**
 * @brief Default interrupt handler for IRQ INT200.
 *
 * This function serves as a placeholder or "null" interrupt service routine (ISR)
 * for the IRQ INT200 interrupt. It is intended to be used when no specific handler
 * is required for this interrupt. The function currently performs no operations.
 *
 * @note This function can be overridden with a custom handler if needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT200_Null(void)
{
}

/**
 * @brief Default interrupt service routine (ISR) handler for IRQ INT201.
 *
 * This function serves as a placeholder or "null" handler for the INT201 interrupt.
 * It is intended to be overridden by a user-defined handler if specific interrupt
 * processing is required. If not overridden, this function will be called when
 * the INT201 interrupt occurs, and it will perform no action.
 */
void ISR_CODE_OEM Hook_IRQ_INT201_Null(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for PMU Calibration interrupt (INT202).
 *
 * This function is intended to handle the PMU (Power Management Unit) calibration interrupt.
 * It is called when the INT202 interrupt is triggered. The function can be customized to
 * implement specific calibration or power management routines as required by the application.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT202_PMU_Calibration(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for SMBus Slave #3 (IRQ 203).
 *
 * This function is intended to handle the interrupt generated by the SMBus Slave #3 interface.
 * It is called when IRQ 203 is triggered. The implementation should contain the necessary
 * logic to process the SMBus event for Slave C.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT203_SMB_SlaveC(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) for SMBus Slave #2 (INT204).
 *
 * This function is intended to handle the interrupt generated by the SMBus Slave #2 interface.
 * It should contain the logic required to process the interrupt event for SMBus Slave B.
 *
 * @note This function is currently empty and should be implemented as needed.
 */
void ISR_CODE_OEM Hook_IRQ_INT204_SMB_SlaveB(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for SMBus Slave #1 on IRQ 205.
 *
 * This function is intended to handle the interrupt generated by the SMBus Slave #1
 * device when IRQ 205 is triggered. The function is currently empty and should be
 * implemented with the required interrupt handling logic.
 *
 * @note The function is marked with ISR_CODE_OEM, which may specify special attributes
 *       or placement for ISR routines in this project.
 */
void ISR_CODE_OEM Hook_IRQ_INT205_SMB_SlaveA(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for IRQ INT206.
 *
 * This function serves as a placeholder or null handler for the IRQ INT206 interrupt.
 * It is intended to be overridden or replaced by a user-defined handler if specific
 * interrupt processing is required. By default, this function performs no operation.
 */
void ISR_CODE_OEM Hook_IRQ_INT206_Null(void)
{
}

/**
 * @brief Null interrupt service routine (ISR) for IRQ INT207.
 *
 * This function serves as a placeholder ISR for the IRQ INT207 interrupt.
 * It is intentionally left empty and does not perform any operations.
 * Use this function to safely handle unassigned or unused interrupts.
 */
void ISR_CODE_OEM Hook_IRQ_INT207_Null(void)
{
}

/**
 * @brief Interrupt Service Routine (ISR) hook for INT1 interrupt.
 *
 * This function is executed when the INT1 interrupt occurs. If RTC timer support is enabled
 * (EC_RTC_TIMER_SUPPORT), and the system is in deep sleep mode, it checks the interrupt vector backup
 * value (IVECT_BackUp). If the interrupt was not caused by the PeakShift Timeout (Timer #2, vector 0x4A),
 * it sets the DeepSleepWakeUpIRQ flag to indicate a wakeup event from deep sleep.
 *
 * @note The check `((IVECT_BackUp-0x10)!=58)` is equivalent to `IVECT_BackUp != 0x4A`.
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

