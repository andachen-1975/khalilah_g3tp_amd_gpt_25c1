/*
 * TITLE: OEM_ADC.C - Analog-to-Digital Converter function code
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
#define DEBUG_ECADC            FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_ECADC)
	#define ECADC_RamDebug(x)      RamDebug(x)
#else
	#define ECADC_RamDebug(x)      {}
#endif

/*
 * Local Parameter Process Definition
 */
const UINT8 Thermistor_Temperature_Table[256]=
{
	//  0       1       2       3       4       5       6       7
	125,    125,    125,    125,    125,    125,    125,    125,    // 0 ~ 7
	125,    125,    125,    125,    125,    125,    125,    125,    // 8 ~ 15
	125,    125,    125,    125,    125,    125,    125,    125,    // 16 ~ 23
	125,    125,    125,    124,    123,    121,    120,    119,    // 24 ~ 31
	118,    117,    116,    115,    114,    113,    123,    111,    // 32 ~ 39
	110,    109,    108,    107,    106,    105,    105,    104,    // 40 ~ 47
	103,    103,    102,    101,    100,    100,    99,     98,     // 48 ~ 55
	98,     97,     97,     96,     95,     95,     94,     94,     // 56 ~ 63
	93,     92,     92,     91,     91,     90,     90,     89,     // 64 ~ 71
	89,     88,     88,     87,     87,     86,     86,     85,     // 72 - 79
	85,     84,     84,     83,     83,     82,     82,     81,     // 80 ~ 87
	81,     81,     80,     80,     79,     79,     78,     78,     // 88 ~ 95
	78,     77,     77,     76,     76,     76,     75,     75,     // 96 ~ 103
	74,     74,     74,     73,     73,     72,     72,     72,     // 104 ~ 111
	71,     71,     71,     70,     70,     69,     69,     69,     // 112 ~ 119
	68,     68,     68,     67,     67,     66,     66,     66,     // 120 ~ 127
	65,     65,     65,     64,     64,     64,     63,     63,     // 128 ~ 135
	63,     62,     62,     62,     61,     61,     61,     60,     // 136 ~ 143
	60,     59,     59,     59,     59,     58,     58,     57,     // 144 ~ 151
	57,     57,     56,     56,     56,     55,     55,     55,     // 152 ~ 159
	54,     54,     54,     53,     53,     53,     52,     52,     // 160 ~ 167
	52,     51,     51,     51,     50,     50,     50,     49,     // 168 ~ 175
	49,     49,     48,     48,     48,     47,     47,     46,     // 176 ~ 183
	46,     46,     45,     45,     45,     44,     44,     44,     // 184 ~ 191
	43,     43,     42,     42,     42,     41,     41,     41,     // 192 ~ 199
	40,     40,     39,     39,     39,     38,     38,     38,     // 200 ~ 207
	37,     37,     36,     36,     36,     35,     35,     34,     // 208 ~ 215
	34,     33,     33,     33,     32,     32,     31,     31,     // 216 ~ 223
	30,     30,     29,     29,     29,     28,     28,     27,     // 224 ~ 231
	27,     26,     26,     25,     24,     24,     23,     23,     // 232 ~ 239
	22,     22,     21,     21,     20,     19,     19,     18,     // 240 ~ 247
	17,     17,     16,     15,     15,     14,     13,     12,     // 248 ~ 255
};
/*
 * Disable ADC module
 */
void disable_ADC_module(void)
{
	CLEAR_MASK(ADCCFG, ADCEN);
}

/*
 * Enable ADC module
 */
void enable_ADC_module(void)
{
	SET_MASK(ADCCFG, ADCEN);
}

/*
 * The function of disabling ADC channel
 */
void DisableAdcChannel(void)
{
	VCH0CTL=0x1F;
	VCH1CTL=0x1F;
	VCH2CTL=0x1F;
	VCH3CTL=0x1F;
	VCH4CTL=0x1F;
	VCH5CTL=0x1F;
	VCH6CTL=0x1F;
	VCH7CTL=0x1F;
	disable_ADC_module();
}

/*
 * The function of Enabling ADC channel
 */
void EnableAdcChannel(void)
{
	enable_ADC_fix_channel();
	enable_ADC_module();
}

/*
 * The function of select ADC channel to ADC convert
 */
void enable_ADC_fix_channel(void)
{
#ifdef FixCh0
	VCH0CTL=FixCh0;
#endif
#ifdef FixCh1
	VCH1CTL=FixCh1;
#endif
#ifdef FixCh2
	VCH2CTL=FixCh2;
#endif
#ifdef FixCh3
	VCH3CTL=FixCh3;
#endif
#ifdef FixCh4
	VCH4CTL=0x90;
#endif
#ifdef FixCh5
	VCH5CTL=0x90;
#endif
#ifdef FixCh6
	VCH6CTL=0x90;
#endif
#ifdef FixCh7
	VCH7CTL=0x90;
#endif
}

/*
 * The function of scaning ADC channel group #1
 */
void ScanAdcFixChannel1(void)
{
#ifdef FixCh0

	if (IS_MASK_SET(VCH0CTL, BIT7))
	{
		u16Fix_Avg_ADC0 = (VCH0DATM*0xFF)+VCH0DATL;
		/* write clear data vaild flag and rescan */
		VCH0CTL |= 0x80;
	}

#endif
#ifdef FixCh1

	if (IS_MASK_SET(VCH1CTL, BIT7))
	{
		u16Fix_Avg_ADC1 = (VCH1DATM << 8)+VCH1DATL;
		/* write clear data vaild flag and rescan */
		VCH1CTL |= 0x80;
	}

#endif
#ifdef FixCh2

	if (IS_MASK_SET(VCH2CTL, BIT7))
	{
		u16Fix_Avg_ADC2 = (VCH2DATM << 8)+VCH2DATL;
		/* write clear data vaild flag and rescan */
		VCH2CTL |= 0x80;
	}

#endif
#ifdef FixCh3

	if (IS_MASK_SET(VCH3CTL, BIT7))
	{
		u16Fix_Avg_ADC3 = (VCH3DATM*0xFF)+VCH3DATL;
		/* write clear data vaild flag and rescan */
		VCH3CTL |= 0x80;
	}

#endif
}

/*
 * The function of scaning ADC channel group #2
 */
void ScanAdcFixChannel2(void)
{
#ifdef FixCh4

	if (IS_MASK_SET(VCH4CTL, BIT7))
	{
		u16Fix_Avg_ADC4 = (VCH4DATM << 8)+VCH4DATL;
		/* write clear data vaild flag and rescan */
		VCH4CTL |= 0x80;
	}

#endif
#ifdef FixCh5

	if (IS_MASK_SET(VCH5CTL, BIT7))
	{
		u16Fix_Avg_ADC5 = (VCH5DATM << 8)+VCH5DATL;
		/* write clear data vaild flag and rescan */
		VCH5CTL |= 0x80;
	}

#endif
#ifdef FixCh6

	if (IS_MASK_SET(VCH6CTL, BIT7))
	{
		u16Fix_Avg_ADC6 = (VCH6DATM << 8)+VCH6DATL;
		/* write clear data vaild flag and rescan */
		VCH6CTL |= 0x80;
	}

#endif
#ifdef FixCh7

	if (IS_MASK_SET(VCH7CTL, BIT7))
	{
		u16Fix_Avg_ADC7 = (VCH7DATM << 8)+VCH7DATL;
		/* write clear data vaild flag and rescan */
		VCH7CTL |= 0x80;
	}

#endif
}



/*
 * Init ADC analog accuracy initialization
 */
void init_ADC(void)
{
	/* bit3 : start adc accuracy initialization */
	SET_MASK(ADCSTS, BIT3);
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	/* Automatic hardware calibration enable */
	SET_MASK(KDCTL, AHCE);
	/* Change ADC conversion time (~6xus) */
	//ADCCTL = 0x80; // Ex FW workaround +
	/* bit3 : stop adc accuracy initialization */
	CLEAR_MASK(ADCSTS, BIT3);
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	enable_ADC_fix_channel();
	enable_ADC_module();
}

/*
 * Get ADC convert data via CH0 register (VCH0CTL) at real time
 * ADCCTS[1:0] = 11b = 200*(21+1) = 4.4ms for ADC convert once
 */
void get_ADC_value(UINT8 adcCh, UINT16 *adcVal)
{
	UINT8 i;

	/*
	 * setup ADC module register group 1650H to ADC function
	 */
	switch (adcCh)
	{
	case 0 :
		GPCRI0 = ALT;
		break;

	case 1 :
		GPCRI1 = ALT;
		break;

	case 2 :
		GPCRI2 = ALT;
		break;

	case 3 :
		GPCRI3 = ALT;
		break;

	case 4 :
		GPCRI4 = ALT;
		break;

	case 5 :
		GPCRI5 = ALT;
		break;

	case 6 :
		GPCRI6 = ALT;
		break;

	case 7 :
		GPCRI7 = ALT;
		break;
	}

	/*
	 * setup convert channel and clear valid bit. disable data buffer keep
	 * unit DATVAL clear
	 */
	VCH0CTL = adcCh;
	/* Keep data buffer disable */
	CLEAR_BIT(ADCGCR,ADCDBKEN);
	/* Enable ADC module */
	SET_MASK(ADCCFG,ADCEN);

	/* setup 80ms timeout */
	Enable_ETimer_T(80);

	for (i=0; i<8; i++)
	{
		/* Reset data valid flag */
		SET_MASK(VCH0CTL,DATVAL);

		/* Wait ADC data valid */
		while (IS_MASK_CLEAR(VCH0CTL,DATVAL) && (Check_ETimer_T_Overflow()==ExTimerNoOverflow));

	}

	/* setup 80ms timeout */
	Enable_ETimer_T(80);

	/* Keep data buffer enable */
	ADCGCR = 0x82;
	VCH0CTL |= 0x80;

	/* Wait ADC data valid */
	while (IS_MASK_CLEAR(VCH0CTL,DATVAL) && (Check_ETimer_T_Overflow()==ExTimerNoOverflow));

	Stop_ETimer_T();
	*adcVal = (VCH0DATM << 8)+VCH0DATL;
	VCH0CTL=0x1F;
	ADCGCR &= 0x7F;					/* Keep data buffer disable */

	switch (adcCh)
	{
	case 0 :
		GPCRI0 = INPUT;
		break;

	case 1 :
		GPCRI1 = INPUT;
		break;

	case 2 :
		GPCRI2 = INPUT;
		break;

	case 3 :
		GPCRI3 = INPUT;
		break;

	case 4 :
		GPCRI4 = INPUT;
		break;

	case 5 :
		GPCRI5 = INPUT;
		break;

	case 6 :
		GPCRI6 = INPUT;
		break;

	case 7 :
		GPCRI7 = INPUT;
		break;
	}

	ADCGCR = 0x02;
	/* Disable ADC module */
	CLEAR_MASK(ADCCFG,ADCEN);
}

/*
 * Configure Voltage Compare function for critical thermal shutdown
 */
void init_HW_VC(void)
{
#if (!DEBUG_DISABLE_ALL_PROTECT)
	/*
	 * Refer .\DOC\Thermistor_Table.xlsx file
	 * to get the correct ADC setting vlaue of thermistor trigger point
	 * Actual VCMP1DAT = Desired - 2degC for experience design by Joms
	 */

	if (IS_MASK_SET(u8Bios_Option_Mode,bios_thm_mpm_mode))
	{
		/* Factory mode (MPM unlock) */
		if ((u8Fake_VCMP1DAT_M == 0) && (u8Fake_VCMP1DAT_L == 0))
		{
			/* if Factroy simulate shutdown point is 0, load default setting !! */
			switch (u8Board_Id)
			{
			case RPL_CPU_RTK_PD_DIS:
			case RPL_CPU_CC_LOGIC_DIS:	/* RPL-U 15W DIS */
				/* define 86C to assert alarm */
				CMP0THRDATM = 0x01;
				CMP0THRDATL = 0x34;
				break;

			case RPL_CPU_RTK_PD_UMA:
			case RPL_CPU_CC_LOGIC_UMA:
				switch (u8CPU_ID)
				{
				case RPL_H : /* RPL-H45W UMA*/
					/* define 86C to assert alarm */
					CMP0THRDATM = 0x01;
					CMP0THRDATL = 0x34;
					break;

				case RPL_P : /* RPL-P 28W UMA */
					/* define 83C to assert alarm */
					CMP0THRDATM = 0x01;
					CMP0THRDATL = 0x4D;
					break;

				default:	/* RPL-U 15W UMA */
					/* define 83C to assert alarm */
					CMP0THRDATM = 0x01;
					CMP0THRDATL = 0x4D;
					break;
				}

				break;

			case ADLN_CPU_6W_RTK_PD_UMA:
			case ADLN_CPU_6W_CC_LOGIC_UMA:	/* ADL-N 6W */
				/* define 68C to assert alarm */
				CMP0THRDATM = 0x01;
				CMP0THRDATL = 0xE1;
				break;

			case ADLN_CPU_15W_RTK_PD_UMA:
			case ADLN_CPU_15W_CC_LOGIC_UMA:	/* ADL-N 15W */
				/* define 92C to assert alarm */
				CMP0THRDATM = 0x01;
				CMP0THRDATL = 0x06;
				break;

			default:
				/* define 83C to assert alarm */
				CMP0THRDATM = 0x01;
				CMP0THRDATL = 0x4D;
				break;
			}
		}
		else
		{
			/* override thermistor shutdown point by factory command!! */
			CMP0THRDATM = u8Fake_VCMP1DAT_M;
			CMP0THRDATL = u8Fake_VCMP1DAT_L;
		}
	}
	else
	{
		/* Factory mode (MPM lock) */
		switch (u8Board_Id)
		{
		case RPL_CPU_RTK_PD_DIS:
		case RPL_CPU_CC_LOGIC_DIS: 	/* RPL-U 15W DIS */
			/* define 86C to assert alarm */
			CMP0THRDATM = 0x01;
			CMP0THRDATL = 0x34;
			break;

		case RPL_CPU_RTK_PD_UMA:
		case RPL_CPU_CC_LOGIC_UMA:

			/* RPL-P 28W/RPL-U 15W UMA/RPL-H 45W */
			switch (u8CPU_ID)
			{
			case RPL_H : /* RPL-H45W UMA*/
				/* define 86C to assert alarm */
				CMP0THRDATM = 0x01;
				CMP0THRDATL = 0x34;
				break;

			case RPL_P : /* RPL-P 28W UMA */
				/* define 83C to assert alarm */
				CMP0THRDATM = 0x01;
				CMP0THRDATL = 0x4D;
				break;

			default:	/* RPL-U 15W UMA */
				/* define 83C to assert alarm */
				CMP0THRDATM = 0x01;
				CMP0THRDATL = 0x4D;
				break;
			}

			break;

		case ADLN_CPU_6W_RTK_PD_UMA:
		case ADLN_CPU_6W_CC_LOGIC_UMA:	/* ADL-N 6W */
			/* define 68C to assert alarm */
			CMP0THRDATM = 0x01;
			CMP0THRDATL = 0xE1;
			break;

		case ADLN_CPU_15W_RTK_PD_UMA:
		case ADLN_CPU_15W_CC_LOGIC_UMA:	/* ADL-N 15W */
			/* define 92C to assert alarm */
			CMP0THRDATM = 0x01;
			CMP0THRDATL = 0x06;
			break;

		default:
			/* define 83C to assert alarm */
			CMP0THRDATM = 0x01;
			CMP0THRDATL = 0x4D;
			break;
		}
	}

	/* Set ADC6 */
	VCMP1CTL |= 0x06;
	/* event produced while the volatge less than threshold level. */
	CLEAR_MASK(VCMP1CTL, CMP1TMOD);
	/* Set Scan Period to 5ms */
	VCMPSCP = 0x0C;
	/* Enable Comparator1 outpur to THRM_ALERT_HW#1 (GPJ4) */
	SET_MASK(GCR15, CMP1GPEN);
	/* Determines the GPIO(GPJ4) active low of the comparator1 */
	SET_MASK(VCMP1CTL, CMP1GPOL);
	/* Comparator1 enable */
	SET_MASK(VCMP1CTL, CMP1EN);
	GPCRJ4 = ALT;
#endif
}

void init_HW_VC_tablet_mode(void)
{
	/* 3V x Data/1023 = 1.57V, Data = 537 =0x219h */
	CMP0THRDATM = 0x02;
	/* define 63C to assert alarm */
	CMP0THRDATL = 0x19;
	/* Set ADC6 */
	VCMP1CTL |= 0x06;
	/* event produced while the volatge less than threshold level. */
	CLEAR_MASK(VCMP1CTL, CMP1TMOD);
	/* Set Scan Period to 5ms */
	VCMPSCP = 0x0C;
	/* Enable Comparator1 outpur to THRM_ALERT_HW#1 (GPJ4) */
	SET_MASK(GCR15, CMP1GPEN);
	/* Comparator1 enable */
	SET_MASK(VCMP1CTL, CMP1EN);
	/* Determines the GPIO(GPJ4) active low of the comparator1 */
	SET_MASK(VCMP1CTL, CMP1GPOL);
	GPCRJ4 = ALT;
}


void init_HW_VC_factory_mode(void)
{
	/* 3V x Data/1023 = 1.11V, Data = 379 =0x17Bh */
	CMP0THRDATM = 0x00;
	/* define 102C to assert alarm */
	CMP0THRDATL = 0xC8;
	/* Set ADC6 */
	VCMP1CTL |= 0x06;
	/* event produced while the volatge less than threshold level. */
	CLEAR_MASK(VCMP1CTL, CMP1TMOD);
	/* Set Scan Period to 5ms */
	VCMPSCP = 0x0C;
	/* Enable Comparator1 outpur to THRM_ALERT_HW#1 (GPJ4) */
	SET_MASK(GCR15, CMP1GPEN);
	/* Comparator1 enable */
	SET_MASK(VCMP1CTL, CMP1EN);
	/* Determines the GPIO(GPJ4) active low of the comparator1 */
	SET_MASK(VCMP1CTL, CMP1GPOL);
	GPCRJ4 = ALT;
}

/*
 * Read Temperature from thermistor #1
 */
void Thermistor1_ADC(void)
{
	UINT8 Temp_Thermistor_ADC;
	Temp_Thermistor_ADC = (UINT8)(Read_Thermistor1_Temp()>>2);
	u8Thermistor1_Temp = Thermistor_Temperature_Table[Temp_Thermistor_ADC];

	if (u8Thermistor1_Dbg_Temp!=0)
	{
		u8Thermistor1_Temp = u8Thermistor1_Dbg_Temp;
	}

	BRAM[60] = u8Thermistor1_Temp;
}

/*
 * Read Temperature from thermistor #2
 */
void Thermistor2_ADC(void)
{
	UINT8 Temp_Thermistor_ADC;
	Temp_Thermistor_ADC = (UINT8)(Read_Thermistor2_Temp()>>2);
	u8Thermistor2_temp = Thermistor_Temperature_Table[Temp_Thermistor_ADC];

	if (u8Thermistor2_Dbg_Temp!=0)
	{
		u8Thermistor2_temp = u8Thermistor2_Dbg_Temp;
	}
}

/*
 * Read Temperature from thermistor #3
 */
void Thermistor3_ADC(void)
{
	UINT8 Temp_Thermistor_ADC;
	Temp_Thermistor_ADC = (UINT8)(Read_Thermistor3_Temp()>>2);
	u8Thermistor3_temp = Thermistor_Temperature_Table[Temp_Thermistor_ADC];
}

/*-----------------------------------------------------------------------------
 * End of OEM_ADC.C */
