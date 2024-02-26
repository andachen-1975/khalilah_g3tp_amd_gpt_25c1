/*
 * ****************************************************************************
 * api_wuc.c
 * Version, 1.10
 * Note, To link [api_xxx.o] if related api function be used.
 * ****************************************************************************
 */

/*
 * ****************************************************************************
 * Include all header file
 * ****************************************************************************
 */
#include "..\include.h"

/*
 * ****************************************************************************
 * WUI Input Controlling Table
 * ****************************************************************************
 */
const sWUCControlReg asWUCControlReg[] =
{
	/*
	 * Index, WUEMR[x], WUESR[[x], WUENR[x], BIT[x],
	 * IER[x], ISR[x], BIT[x] of IER[x] and ISR[x]
	 */
	/* Group 1 */
	{ WU10, BIT0, Int_WKINTAD, &WUEMR1, &WUESR1, &WUENR1, &IER0, &ISR0 },
	{ WU11, BIT1, Int_WKINTAD, &WUEMR1, &WUESR1, &WUENR1, &IER0, &ISR0 },
	{ WU12, BIT2, Int_WKINTAD, &WUEMR1, &WUESR1, &WUENR1, &IER0, &ISR0 },
	{ WU13, BIT3, Int_WKINTAD, &WUEMR1, &WUESR1, &WUENR1, &IER0, &ISR0 },
	{ WU14, BIT4, Int_WKINTAD, &WUEMR1, &WUESR1, &WUENR1, &IER0, &ISR0 },
	{ WU15, BIT5, Int_WKINTAD, &WUEMR1, &WUESR1, &WUENR1, &IER0, &ISR0 },
	{ WU16, BIT6, Int_WKINTAD, &WUEMR1, &WUESR1, &WUENR1, &IER0, &ISR0 },
	{ WU17, BIT7, Int_WKINTAD, &WUEMR1, &WUESR1, &WUENR1, &IER0, &ISR0 },

	/* Group 2 */
	{ WU20, BIT0, Int_WKO20, &WUEMR2, &WUESR2, WUC_Reserved, &IER0, &ISR0 },
	{ WU21, BIT1, Int_WKO21, &WUEMR2, &WUESR2, WUC_Reserved, &IER3, &ISR3 },
	{ WU22, BIT2, Int_WKO22, &WUEMR2, &WUESR2, WUC_Reserved, &IER2, &ISR2 },
	{ WU23, BIT3, Int_WKO23, &WUEMR2, &WUESR2, WUC_Reserved, &IER0, &ISR0 },
	{ WU24, BIT4, Int_WKO24, &WUEMR2, &WUESR2, WUC_Reserved, &IER2, &ISR2 },
	{ WU25, BIT5, Int_WKO25, &WUEMR2, &WUESR2, WUC_Reserved, &IER1, &ISR1 },
	{ WU26, BIT6, Int_WKO26, &WUEMR2, &WUESR2, WUC_Reserved, &IER1, &ISR1 },
	{
		WU27, BIT7, WUC_INTC_Ctrl, &WUEMR2, &WUESR2, WUC_Reserved, WUC_INTC_None,
		WUC_INTC_None
	},

	/* Group 3 */
	{ WU30, BIT0, Int_WKINTC, &WUEMR3, &WUESR3, &WUENR3, &IER1, &ISR1 },
	{ WU31, BIT1, Int_WKINTC, &WUEMR3, &WUESR3, &WUENR3, &IER1, &ISR1 },
	{ WU32, BIT2, Int_WKINTC, &WUEMR3, &WUESR3, &WUENR3, &IER1, &ISR1 },
	{ WU33, BIT3, Int_WKINTC, &WUEMR3, &WUESR3, &WUENR3, &IER1, &ISR1 },
	{ WU34, BIT4, Int_WKINTC, &WUEMR3, &WUESR3, &WUENR3, &IER1, &ISR1 },
	{ WU35, BIT5, Int_WKINTC, &WUEMR3, &WUESR3, &WUENR3, &IER1, &ISR1 },
	{ WU36, BIT6, Int_WKINTC, &WUEMR3, &WUESR3, &WUENR3, &IER1, &ISR1 },
	{ WU37, BIT7, Int_WKINTC, &WUEMR3, &WUESR3, &WUENR3, &IER1, &ISR1 },

	/* Group 4 */
	{ WU40, BIT0, Int_WKINTAD, &WUEMR4, &WUESR4, &WUENR4, &IER0, &ISR0 },
	{ WU41, BIT1, Int_WKINTAD, &WUEMR4, &WUESR4, &WUENR4, &IER0, &ISR0 },
	{ WU42, BIT2, Int_WKINTAD, &WUEMR4, &WUESR4, &WUENR4, &IER0, &ISR0 },
	{ WU43, BIT3, Int_WKINTAD, &WUEMR4, &WUESR4, &WUENR4, &IER0, &ISR0 },
	{ WU44, BIT4, Int_WKINTAD, &WUEMR4, &WUESR4, &WUENR4, &IER0, &ISR0 },
	{ WU45, BIT5, Int_WKINTAD, &WUEMR4, &WUESR4, &WUENR4, &IER0, &ISR0 },
	{ WU46, BIT6, Int_WKINTAD, &WUEMR4, &WUESR4, &WUENR4, &IER0, &ISR0 },
	{ WU47, BIT7, Int_WKINTAD, &WUEMR4, &WUESR4, &WUENR4, &IER0, &ISR0 },

	/* Group 5 */
	{
		WU50, BIT0, WUC_INTC_Ctrl, WUC_Reserved, WUC_Reserved, WUC_Reserved,
		WUC_INTC_None, WUC_INTC_None
	},
	{
		WU51, BIT1, WUC_INTC_Ctrl, WUC_Reserved, WUC_Reserved, WUC_Reserved,
		WUC_INTC_None, WUC_INTC_None
	},
	{
		WU52, BIT2, WUC_INTC_Ctrl, WUC_Reserved, WUC_Reserved, WUC_Reserved,
		WUC_INTC_None, WUC_INTC_None
	},
	{
		WU53, BIT3, WUC_INTC_Ctrl, WUC_Reserved, WUC_Reserved, WUC_Reserved,
		WUC_INTC_None, WUC_INTC_None
	},
	{
		WU54, BIT4, WUC_INTC_Ctrl, WUC_Reserved, WUC_Reserved, WUC_Reserved,
		WUC_INTC_None, WUC_INTC_None
	},
	{
		WU55, BIT5, WUC_INTC_Ctrl, WUC_Reserved, WUC_Reserved, WUC_Reserved,
		WUC_INTC_None, WUC_INTC_None
	},
	{
		WU56, BIT6, WUC_INTC_Ctrl, WUC_Reserved, WUC_Reserved, WUC_Reserved,
		WUC_INTC_None, WUC_INTC_None
	},
	{
		WU57, BIT7, WUC_INTC_Ctrl, WUC_Reserved, WUC_Reserved, WUC_Reserved,
		WUC_INTC_None, WUC_INTC_None
	},

	/* Group 6 */
	{ WU60, BIT0, Int_WKO60, &WUEMR6, &WUESR6, WUC_Reserved, &IER6, &ISR6 },
	{ WU61, BIT1, Int_WKO61, &WUEMR6, &WUESR6, WUC_Reserved, &IER6, &ISR6 },
	{ WU62, BIT2, Int_WKO62, &WUEMR6, &WUESR6, WUC_Reserved, &IER6, &ISR6 },
	{ WU63, BIT3, Int_WKO63, &WUEMR6, &WUESR6, WUC_Reserved, &IER6, &ISR6 },
	{ WU64, BIT4, Int_WKO64, &WUEMR6, &WUESR6, WUC_Reserved, &IER6, &ISR6 },
	{ WU65, BIT5, Int_WKO65, &WUEMR6, &WUESR6, WUC_Reserved, &IER6, &ISR6 },
	{ WU66, BIT6, Int_WKO66, &WUEMR6, &WUESR6, WUC_Reserved, &IER6, &ISR6 },
	{ WU67, BIT7, Int_WKO67, &WUEMR6, &WUESR6, WUC_Reserved, &IER6, &ISR6 },

	/* Group 7 */
	{ WU70, BIT0, Int_WKO70, &WUEMR7, &WUESR7, WUC_Reserved, &IER9, &ISR9 },
	{ WU71, BIT1, Int_WKO71, &WUEMR7, &WUESR7, WUC_Reserved, &IER9, &ISR9 },
	{ WU72, BIT2, Int_WKO72, &WUEMR7, &WUESR7, WUC_Reserved, &IER9, &ISR9 },
	{ WU73, BIT3, Int_WKO73, &WUEMR7, &WUESR7, WUC_Reserved, &IER9, &ISR9 },
	{ WU74, BIT4, Int_WKO74, &WUEMR7, &WUESR7, WUC_Reserved, &IER9, &ISR9 },
	{ WU75, BIT5, Int_WKO75, &WUEMR7, &WUESR7, WUC_Reserved, &IER9, &ISR9 },
	{ WU76, BIT6, Int_WKO76, &WUEMR7, &WUESR7, WUC_Reserved, &IER9, &ISR9 },
	{ WU77, BIT7, Int_WKO77, &WUEMR7, &WUESR7, WUC_Reserved, &IER9, &ISR9 },

	/* Group 8 */
	{ WU80, BIT0, Int_WKO80, &WUEMR8, &WUESR8, WUC_Reserved, &IER11, &ISR11 },
	{ WU81, BIT1, Int_WKO81, &WUEMR8, &WUESR8, WUC_Reserved, &IER11, &ISR11 },
	{ WU82, BIT2, Int_WKO82, &WUEMR8, &WUESR8, WUC_Reserved, &IER11, &ISR11 },
	{ WU83, BIT3, Int_WKO83, &WUEMR8, &WUESR8, WUC_Reserved, &IER11, &ISR11 },
	{ WU84, BIT4, Int_WKO84, &WUEMR8, &WUESR8, WUC_Reserved, &IER11, &ISR11 },
	{ WU85, BIT5, Int_WKO85, &WUEMR8, &WUESR8, WUC_Reserved, &IER11, &ISR11 },
	{ WU86, BIT6, Int_WKO86, &WUEMR8, &WUESR8, WUC_Reserved, &IER11, &ISR11 },
	{ WU87, BIT7, Int_WKO87, &WUEMR8, &WUESR8, WUC_Reserved, &IER11, &ISR11 },

	/* Group 9 */
	{ WU88, BIT0, Int_WKO88, &WUEMR9, &WUESR9, WUC_Reserved, &IER10, &ISR10 },
	{ WU89, BIT1, Int_WKO89, &WUEMR9, &WUESR9, WUC_Reserved, &IER10, &ISR10 },
	{ WU90, BIT2, Int_WKO90, &WUEMR9, &WUESR9, WUC_Reserved, &IER10, &ISR10 },
	{ WU91, BIT3, Int_WKO91, &WUEMR9, &WUESR9, WUC_Reserved, &IER12, &ISR12 },
	{ WU92, BIT4, Int_WKO92, &WUEMR9, &WUESR9, WUC_Reserved, &IER12, &ISR12 },
	{ WU93, BIT5, Int_WKO93, &WUEMR9, &WUESR9, WUC_Reserved, &IER12, &ISR12 },
	{ WU94, BIT6, Int_WKO94, &WUEMR9, &WUESR9, WUC_Reserved, &IER12, &ISR12 },
	{ WU95, BIT7, Int_WKO95, &WUEMR9, &WUESR9, WUC_Reserved, &IER12, &ISR12 },

	/* Group 10 */
	{ WU96, BIT0, Int_WKO96, &WUEMR10, &WUESR10, WUC_Reserved, &IER12, &ISR12 },
	{ WU97, BIT1, Int_WKO97, &WUEMR10, &WUESR10, WUC_Reserved, &IER12, &ISR12 },
	{ WU98, BIT2, Int_WKO98, &WUEMR10, &WUESR10, WUC_Reserved, &IER12, &ISR12 },
	{ WU99, BIT3, Int_WKO99, &WUEMR10, &WUESR10, WUC_Reserved, &IER13, &ISR13 },
	{ WU100, BIT4, Int_WKO100, &WUEMR10, &WUESR10, WUC_Reserved, &IER13, &ISR13 },
	{ WU101, BIT5, Int_WKO101, &WUEMR10, &WUESR10, WUC_Reserved, &IER13, &ISR13 },
	{ WU102, BIT6, Int_WKO102, &WUEMR10, &WUESR10, WUC_Reserved, &IER13, &ISR13 },
	{ WU103, BIT7, Int_WKO103, &WUEMR10, &WUESR10, WUC_Reserved, &IER13, &ISR13 },

	/* Group 11 */
	{ WU104, BIT0, Int_WKO104, &WUEMR11, &WUESR11, WUC_Reserved, &IER13, &ISR13 },
	{ WU105, BIT1, Int_WKO105, &WUEMR11, &WUESR11, WUC_Reserved, &IER13, &ISR13 },
	{ WU106, BIT2, Int_WKO106, &WUEMR11, &WUESR11, WUC_Reserved, &IER13, &ISR13 },
	{ WU107, BIT3, Int_WKO107, &WUEMR11, &WUESR11, WUC_Reserved, &IER14, &ISR14 },
	{ WU108, BIT4, Int_WKO108, &WUEMR11, &WUESR11, WUC_Reserved, &IER14, &ISR14 },
	{ WU109, BIT5, Int_WKO109, &WUEMR11, &WUESR11, WUC_Reserved, &IER14, &ISR14 },
	{ WU110, BIT6, Int_WKO110, &WUEMR11, &WUESR11, WUC_Reserved, &IER14, &ISR14 },
	{ WU111, BIT7, Int_WKO111, &WUEMR11, &WUESR11, WUC_Reserved, &IER14, &ISR14 },

	/* Group 12 */
	{ WU112, BIT0, Int_WKO112, &WUEMR12, &WUESR12, WUC_Reserved, &IER14, &ISR14 },
	{ WU113, BIT1, Int_WKO113, &WUEMR12, &WUESR12, WUC_Reserved, &IER14, &ISR14 },
	{ WU114, BIT2, Int_WKO114, &WUEMR12, &WUESR12, WUC_Reserved, &IER14, &ISR14 },
	{ WU115, BIT3, Int_WKO115, &WUEMR12, &WUESR12, WUC_Reserved, &IER15, &ISR15 },
	{ WU116, BIT4, Int_WKO116, &WUEMR12, &WUESR12, WUC_Reserved, &IER15, &ISR15 },
	{ WU117, BIT5, Int_WKO117, &WUEMR12, &WUESR12, WUC_Reserved, &IER15, &ISR15 },
	{ WU118, BIT6, Int_WKO118, &WUEMR12, &WUESR12, WUC_Reserved, &IER15, &ISR15 },
	{ WU119, BIT7, Int_WKO119, &WUEMR12, &WUESR12, WUC_Reserved, &IER15, &ISR15 },

	/* Group 13 */
	{ WU120, BIT0, Int_WKO120, &WUEMR13, &WUESR13, WUC_Reserved, &IER15, &ISR15 },
	{ WU121, BIT1, Int_WKO121, &WUEMR13, &WUESR13, WUC_Reserved, &IER15, &ISR15 },
	{ WU122, BIT2, Int_WKO122, &WUEMR13, &WUESR13, WUC_Reserved, &IER15, &ISR15 },
	{
		WU123, BIT3, WUC_INTC_Ctrl, WUC_Reserved, WUC_Reserved, WUC_Reserved,
		WUC_INTC_None, WUC_INTC_None
	},
	{
		WU124, BIT4, WUC_INTC_Ctrl, WUC_Reserved, WUC_Reserved, WUC_Reserved,
		WUC_INTC_None, WUC_INTC_None
	},
	{
		WU125, BIT5, WUC_INTC_Ctrl, WUC_Reserved, WUC_Reserved, WUC_Reserved,
		WUC_INTC_None, WUC_INTC_None
	},
	{
		WU126, BIT6, WUC_INTC_Ctrl, WUC_Reserved, WUC_Reserved, WUC_Reserved,
		WUC_INTC_None, WUC_INTC_None
	},
	{
		WU127, BIT7, WUC_INTC_Ctrl, WUC_Reserved, WUC_Reserved, WUC_Reserved,
		WUC_INTC_None, WUC_INTC_None
	},

	/* Group 14 */
	{ WU128, BIT0, Int_WKO128, &WUEMR14, &WUESR14, WUC_Reserved, &IER16, &ISR16 },
	{ WU129, BIT1, Int_WKO129, &WUEMR14, &WUESR14, WUC_Reserved, &IER16, &ISR16 },
	{ WU130, BIT2, Int_WKO130, &WUEMR14, &WUESR14, WUC_Reserved, &IER16, &ISR16 },
	{ WU131, BIT3, Int_WKO131, &WUEMR14, &WUESR14, WUC_Reserved, &IER16, &ISR16 },
	{ WU132, BIT4, Int_WKO132, &WUEMR14, &WUESR14, WUC_Reserved, &IER16, &ISR16 },
	{ WU133, BIT5, Int_WKO133, &WUEMR14, &WUESR14, WUC_Reserved, &IER16, &ISR16 },
	{ WU134, BIT6, Int_WKO134, &WUEMR14, &WUESR14, WUC_Reserved, &IER16, &ISR16 },
	{
		WU135, BIT7, WUC_INTC_Ctrl, WUC_Reserved, WUC_Reserved, WUC_Reserved,
		WUC_INTC_None, WUC_INTC_None
	},
};

/**
 * ****************************************************************************
 * The function for enabling interrupt of WUC input.
 *
 * @return
 *
 * @parameter
 * wuc_input,
 * WU10  || WU11  || WU12  || WU13  || WU14  || WU15  || WU16  || WU17 ||
 * WU20  || WU21  || WU22  || WU23  || WU24  || WU25  || WU26  || WU27 ||
 * WU30  || WU31  || WU32  || WU33  || WU34  || WU35  || WU36  || WU37 ||
 * WU40  || WU41  || WU42  || WU43  || WU44  || WU45  || WU46  || WU47 ||
 * WU50  || WU51  || WU52  || WU53  || WU54  || WU55  || WU56  || WU57 ||
 * WU60  || WU61  || WU62  || WU63  || WU64  || WU65  || WU66  || WU67 ||
 * WU70  || WU71  || WU72  || WU73  || WU74  || WU75  || WU76  || WU77 ||
 * WU80  || WU81  || WU82  || WU83  || WU84  || WU85  || WU86  || WU87 ||
 * WU88  || WU89  || WU90  || WU91  || WU92  || WU93  || WU94  || WU95 ||
 * WU96  || WU97  || WU98  || WU99  || WU100 || WU101 || WU102 || WU103 ||
 * WU104 || WU105 || WU106 || WU107 || WU108 || WU109 || WU110 || WU111 ||
 * WU112 || WU113 || WU114 || WU115 || WU116 || WU117 || WU118 || WU119 ||
 * WU120 || WU121 || WU122 || WU123 || WU124 || WU125 || WU126 || WU127 ||
 * WU128 || WU129 || WU130 || WU131 || WU132 || WU133 || WU134 || WU135 ||
 * interrupt_mode,
 * WUC_Rising || WUC_Falling
 *
 * ****************************************************************************
 */
void WUC_Enable_WUx_Interrupt(BYTE wuc_input, BYTE interrupt_mode)
{
	BYTE l_wuc_ctrl;
	BYTE l_intc_ctrl;
	l_wuc_ctrl = asWUCControlReg[wuc_input].WUC_Ctrl_BIT;
	l_intc_ctrl = asWUCControlReg[wuc_input].INTC_Ctrl_BIT;

	/* WUC input trigger mode setting */
	if (interrupt_mode == WUC_Falling)
	{
		/*
		 * WUC falling edge or either edge trigger
		 * either edge only for group 7, 10, 12
		 */
		(*asWUCControlReg[wuc_input].WUC_WUEMRx) |= l_wuc_ctrl;
	}
	else
	{
		/* WUC rising trigger */
		(*asWUCControlReg[wuc_input].WUC_WUEMRx) &= ~l_wuc_ctrl;
	}

	/* W/C WUESRx corresponding bit */
	(*asWUCControlReg[wuc_input].WUC_WUESRx) = l_wuc_ctrl;

	/* Need enabling WUENRx */
	if (asWUCControlReg[wuc_input].WUC_WUENRx != WUC_Reserved)
	{
		// Enable wake-up interrupt
		(*asWUCControlReg[wuc_input].WUC_WUENRx) |= l_wuc_ctrl;
	}

	/* IERx : keep high level trigger */
	/* W/C ISRx corresponding bit */
	(*asWUCControlReg[wuc_input].INTC_ISRx) = l_intc_ctrl;
	/* Enable INTC */
	(*asWUCControlReg[wuc_input].INTC_IERx) |= l_intc_ctrl;
}

/**
 * ****************************************************************************
 * The function for disabling interrupt of WUC input.
 *
 * @return
 *
 * @parameter
 * wuc_input,
 * WU10  || WU11  || WU12  || WU13  || WU14  || WU15  || WU16  || WU17 ||
 * WU20  || WU21  || WU22  || WU23  || WU24  || WU25  || WU26  || WU27 ||
 * WU30  || WU31  || WU32  || WU33  || WU34  || WU35  || WU36  || WU37 ||
 * WU40  || WU41  || WU42  || WU43  || WU44  || WU45  || WU46  || WU47 ||
 * WU50  || WU51  || WU52  || WU53  || WU54  || WU55  || WU56  || WU57 ||
 * WU60  || WU61  || WU62  || WU63  || WU64  || WU65  || WU66  || WU67 ||
 * WU70  || WU71  || WU72  || WU73  || WU74  || WU75  || WU76  || WU77 ||
 * WU80  || WU81  || WU82  || WU83  || WU84  || WU85  || WU86  || WU87 ||
 * WU88  || WU89  || WU90  || WU91  || WU92  || WU93  || WU94  || WU95 ||
 * WU96  || WU97  || WU98  || WU99  || WU100 || WU101 || WU102 || WU103 ||
 * WU104 || WU105 || WU106 || WU107 || WU108 || WU109 || WU110 || WU111 ||
 * WU112 || WU113 || WU114 || WU115 || WU116 || WU117 || WU118 || WU119 ||
 * WU120 || WU121 || WU122 || WU123 || WU124 || WU125 || WU126 || WU127 ||
 * WU128 || WU129 || WU130 || WU131 || WU132 || WU133 || WU134 || WU135 ||
 *
 * ****************************************************************************
 */
void WUC_Disable_WUx_Interrupt(BYTE wuc_input)
{
	BYTE l_wuc_ctrl;
	BYTE l_intc_ctrl;
	l_wuc_ctrl = asWUCControlReg[wuc_input].WUC_Ctrl_BIT;
	l_intc_ctrl = asWUCControlReg[wuc_input].INTC_Ctrl_BIT;
	/* Disable INTC */
	(*asWUCControlReg[wuc_input].INTC_IERx) &= ~l_intc_ctrl;

	/* Need disabling WUENRx */
	if (asWUCControlReg[wuc_input].WUC_WUENRx != WUC_Reserved)
	{
		// Disable wake-up interrupt
		(*asWUCControlReg[wuc_input].WUC_WUENRx) &= ~l_wuc_ctrl;
	}

	/* W/C WUESRx corresponding bit */
	(*asWUCControlReg[wuc_input].WUC_WUESRx) = l_wuc_ctrl;
	/* W/C ISRx corresponding bit */
	(*asWUCControlReg[wuc_input].INTC_ISRx) = l_intc_ctrl;
}

/**
 * ****************************************************************************
 * ISR of WUC input.
 *
 * @return
 *
 * @parameter
 * wuc_input,
 * WU10  || WU11  || WU12  || WU13  || WU14  || WU15  || WU16  || WU17 ||
 * WU20  || WU21  || WU22  || WU23  || WU24  || WU25  || WU26  || WU27 ||
 * WU30  || WU31  || WU32  || WU33  || WU34  || WU35  || WU36  || WU37 ||
 * WU40  || WU41  || WU42  || WU43  || WU44  || WU45  || WU46  || WU47 ||
 * WU50  || WU51  || WU52  || WU53  || WU54  || WU55  || WU56  || WU57 ||
 * WU60  || WU61  || WU62  || WU63  || WU64  || WU65  || WU66  || WU67 ||
 * WU70  || WU71  || WU72  || WU73  || WU74  || WU75  || WU76  || WU77 ||
 * WU80  || WU81  || WU82  || WU83  || WU84  || WU85  || WU86  || WU87 ||
 * WU88  || WU89  || WU90  || WU91  || WU92  || WU93  || WU94  || WU95 ||
 * WU96  || WU97  || WU98  || WU99  || WU100 || WU101 || WU102 || WU103 ||
 * WU104 || WU105 || WU106 || WU107 || WU108 || WU109 || WU110 || WU111 ||
 * WU112 || WU113 || WU114 || WU115 || WU116 || WU117 || WU118 || WU119 ||
 * WU120 || WU121 || WU122 || WU123 || WU124 || WU125 || WU126 || WU127 ||
 * WU128 || WU129 || WU130 || WU131 || WU132 || WU133 || WU134 || WU135 ||
 *
 * ****************************************************************************
 */
void WUC_WUx_ISR(BYTE wuc_input)
{
	BYTE l_wuc_ctrl;
	BYTE l_intc_ctrl;
	l_wuc_ctrl = asWUCControlReg[wuc_input].WUC_Ctrl_BIT;
	l_intc_ctrl = asWUCControlReg[wuc_input].INTC_Ctrl_BIT;
	/* Disable INTC */
	(*asWUCControlReg[wuc_input].INTC_IERx) &= ~l_intc_ctrl;
	/* W/C WUESRx corresponding bit */
	(*asWUCControlReg[wuc_input].WUC_WUESRx) = l_wuc_ctrl;
	/* W/C ISRx corresponding bit */
	(*asWUCControlReg[wuc_input].INTC_ISRx) = l_intc_ctrl;
	/* Enable INTC again */
	(*asWUCControlReg[wuc_input].INTC_IERx) |= l_intc_ctrl;
}

/**
 * ****************************************************************************
 * The function for enabling IERx of WUC only
 *
 * @return
 *
 * @parameter
 * wuc_input,
 * WU10  || WU11  || WU12  || WU13  || WU14  || WU15  || WU16  || WU17 ||
 * WU20  || WU21  || WU22  || WU23  || WU24  || WU25  || WU26  || WU27 ||
 * WU30  || WU31  || WU32  || WU33  || WU34  || WU35  || WU36  || WU37 ||
 * WU40  || WU41  || WU42  || WU43  || WU44  || WU45  || WU46  || WU47 ||
 * WU50  || WU51  || WU52  || WU53  || WU54  || WU55  || WU56  || WU57 ||
 * WU60  || WU61  || WU62  || WU63  || WU64  || WU65  || WU66  || WU67 ||
 * WU70  || WU71  || WU72  || WU73  || WU74  || WU75  || WU76  || WU77 ||
 * WU80  || WU81  || WU82  || WU83  || WU84  || WU85  || WU86  || WU87 ||
 * WU88  || WU89  || WU90  || WU91  || WU92  || WU93  || WU94  || WU95 ||
 * WU96  || WU97  || WU98  || WU99  || WU100 || WU101 || WU102 || WU103 ||
 * WU104 || WU105 || WU106 || WU107 || WU108 || WU109 || WU110 || WU111 ||
 * WU112 || WU113 || WU114 || WU115 || WU116 || WU117 || WU118 || WU119 ||
 * WU120 || WU121 || WU122 || WU123 || WU124 || WU125 || WU126 || WU127 ||
 * WU128 || WU129 || WU130 || WU131 || WU132 || WU133 || WU134 || WU135 ||
 *
 * @note, To enable IERx only, no w/c ISRx
 *
 * ****************************************************************************
 */
void WUC_Enable_WUx_Interrupt_IERx_Only(BYTE wuc_input)
{
	BYTE l_intc_ctrl;
	l_intc_ctrl = asWUCControlReg[wuc_input].INTC_Ctrl_BIT;
	/* Enable INTC */
	(*asWUCControlReg[wuc_input].INTC_IERx) |= l_intc_ctrl;
}
