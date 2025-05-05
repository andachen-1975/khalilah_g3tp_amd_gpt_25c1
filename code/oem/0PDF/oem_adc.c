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
#ifdef AMD_STT_V20
const UINT16 Thermistor_Temperature_Table_1Percent[1024]=
{
	//	0		1		2		3		4		5		6		7		8		9		10		11		12		13		14		15
	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	// 0  ~ 15
	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	// 16 ~ 31
	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	// 32 ~ 47
	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	// 48 ~ 63
	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	// 64 ~ 79
	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	// 80 ~ 95
	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	// 96 ~ 111
	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	// 112 ~ 127
	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	// 128 ~ 143
	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	// 144 ~ 159
	12500,	12475,	12450,	12425,	12375,	12350,	12325,	12300,	12275,	12250,	12225,	12200,	12175,	12150,	12125,	12100,	// 160 ~ 175
	12075,	12050,	12025,	12000,	11975,	11950,	11925,	11900,	11875,	11850,	11825,	11800,	11775,	11750,	11725,	11700,	// 176 ~ 191
	11675,	11650,	11625,	11600,	11575,	11575,	11550,	11525,	11500,	11475,	11450,	11425,	11400,	11375,	11375,	11350,	// 192 ~ 207
	11325,	11300,	11275,	11250,	11225,	11225,	11200,	11175,	11150,	11125,	11100,	11100,	11075,	11050,	11025,	11000,	// 208 ~ 223
	11000,	10975,	10950,	10925,	10900,	10900,	10875,	10850,	10825,	10825,	10800,	10775,	10750,	10725,	10725,	10700,	// 224 ~ 239
	10675,	10650,	10650,	10625,	10600,	10600,	10575,	10550,	10525,	10525,	10500,	10475,	10450,	10450,	10425,	10400,	// 240 ~ 255
	10400,	10375,	10350,	10350,	10325,	10300,	10275,	10275,	10250,	10225,	10225,	10200,	10175,	10175,	10150,	10125,	// 256 ~ 271
	10125,	10100,	10075,	10075,	10050,	10025,	10025,	10000,	9975,	9975,	9950,	9950,	9925,	9900,	9900,	9875,	// 272 ~ 287
	9850,	9850,	9825,	9800,	9800,	9775,	9775,	9750,	9725,	9725,	9700,	9700,	9675,	9650,	9650,	9625,	// 288 ~ 303
	9600,	9600,	9575,	9575,	9550,	9525,	9525,	9500,	9500,	9475,	9475,	9450,	9425,	9425,	9400,	9400,	// 304 ~ 319
	9375,	9350,	9350,	9325,	9325,	9300,	9300,	9275,	9250,	9250,	9225,	9225,	9200,	9200,	9175,	9175,	// 320 ~ 335
	9150,	9125,	9125,	9100,	9100,	9075,	9075,	9050,	9050,	9025,	9025,	9000,	8975,	8975,	8950,	8950,	// 336 ~ 351
	8925,	8925,	8900,	8900,	8875,	8875,	8850,	8850,	8825,	8825,	8800,	8775,	8775,	8750,	8750,	8725,	// 352 ~ 367
	8725,	8700,	8700,	8675,	8675,	8650,	8650,	8625,	8625,	8600,	8600,	8575,	8575,	8550,	8550,	8525,	// 368 ~ 383
	8525,	8500,	8500,	8475,	8475,	8450,	8450,	8425,	8425,	8400,	8400,	8375,	8375,	8350,	8350,	8325,	// 384 ~ 399
	8325,	8300,	8300,	8275,	8275,	8250,	8250,	8225,	8225,	8225,	8200,	8200,	8175,	8175,	8150,	8150,	// 400 ~ 415
	8125,	8125,	8100,	8100,	8075,	8075,	8050,	8050,	8025,	8025,	8025,	8000,	8000,	7975,	7975,	7950,	// 416 ~ 431
	7950,	7925,	7925,	7900,	7900,	7875,	7875,	7850,	7850,	7850,	7825,	7825,	7800,	7800,	7775,	7775,	// 432 ~ 447
	7750,	7750,	7750,	7725,	7725,	7700,	7700,	7675,	7675,	7650,	7650,	7650,	7625,	7625,	7600,	7600,	// 448 ~ 463
	7575,	7575,	7550,	7550,	7550,	7525,	7525,	7500,	7500,	7475,	7475,	7450,	7450,	7450,	7425,	7425,	// 464 ~ 479
	7400,	7400,	7375,	7375,	7375,	7350,	7350,	7325,	7325,	7300,	7300,	7300,	7275,	7275,	7250,	7250,	// 480 ~ 495
	7225,	7225,	7225,	7200,	7200,	7175,	7175,	7150,	7150,	7150,	7125,	7125,	7100,	7100,	7075,	7075,	// 496 ~ 511
	7075,	7050,	7050,	7025,	7025,	7025,	7000,	7000,	6975,	6975,	6950,	6950,	6950,	6925,	6925,	6900,	// 512 ~ 527
	6900,	6900,	6875,	6875,	6850,	6850,	6850,	6825,	6825,	6800,	6800,	6775,	6775,	6775,	6750,	6750,	// 528 ~ 543
	6725,	6725,	6725,	6700,	6700,	6675,	6675,	6675,	6650,	6650,	6625,	6625,	6625,	6600,	6600,	6575,	// 544 ~ 559
	6575,	6550,	6550,	6550,	6525,	6525,	6500,	6500,	6500,	6475,	6475,	6450,	6450,	6450,	6425,	6425,	// 560 ~ 575
	6400,	6400,	6400,	6375,	6375,	6350,	6350,	6350,	6325,	6325,	6300,	6300,	6300,	6275,	6275,	6250,	// 576 ~ 591
	6250,	6250,	6225,	6225,	6200,	6200,	6200,	6175,	6175,	6150,	6150,	6150,	6125,	6125,	6125,	6100,	// 592 ~ 607
	6100,	6075,	6075,	6075,	6050,	6050,	6025,	6025,	6025,	6000,	6000,	5975,	5975,	5975,	5950,	5950,	// 608 ~ 623
	5925,	5925,	5925,	5900,	5900,	5875,	5875,	5875,	5850,	5850,	5825,	5825,	5825,	5800,	5800,	5775,	// 624 ~ 639
	5775,	5775,	5750,	5750,	5750,	5725,	5725,	5700,	5700,	5700,	5675,	5675,	5650,	5650,	5650,	5625,	// 640 ~ 655
	5625,	5600,	5600,	5600,	5575,	5575,	5550,	5550,	5550,	5525,	5525,	5500,	5500,	5500,	5475,	5475,	// 656 ~ 671
	5450,	5450,	5450,	5425,	5425,	5425,	5400,	5400,	5375,	5375,	5375,	5350,	5350,	5325,	5325,	5325,	// 672 ~ 687
	5300,	5300,	5275,	5275,	5275,	5250,	5250,	5225,	5225,	5225,	5200,	5200,	5175,	5175,	5175,	5150,	// 688 ~ 703
	5150,	5125,	5125,	5125,	5100,	5100,	5075,	5075,	5075,	5050,	5050,	5025,	5025,	5025,	5000,	5000,	// 704 ~ 719
	4975,	4975,	4975,	4950,	4950,	4925,	4925,	4925,	4900,	4900,	4875,	4875,	4875,	4850,	4850,	4825,	// 720 ~ 735
	4825,	4825,	4800,	4800,	4775,	4775,	4775,	4750,	4750,	4725,	4725,	4725,	4700,	4700,	4675,	4675,	// 736 ~ 751
	4675,	4650,	4650,	4625,	4625,	4625,	4600,	4600,	4575,	4575,	4550,	4550,	4550,	4525,	4525,	4500,	// 752 ~ 767
	4500,	4500,	4475,	4475,	4450,	4450,	4450,	4425,	4425,	4400,	4400,	4375,	4375,	4375,	4350,	4350,	// 768 ~ 783
	4325,	4325,	4325,	4300,	4300,	4275,	4275,	4250,	4250,	4250,	4225,	4225,	4200,	4200,	4175,	4175,	// 784 ~ 799
	4175,	4150,	4150,	4125,	4125,	4100,	4100,	4100,	4075,	4075,	4050,	4050,	4025,	4025,	4025,	4000,	// 800 ~ 815
	4000,	3975,	3975,	3950,	3950,	3925,	3925,	3925,	3900,	3900,	3875,	3875,	3850,	3850,	3850,	3825,	// 816 ~ 831
	3825,	3800,	3800,	3775,	3775,	3750,	3750,	3750,	3725,	3725,	3700,	3700,	3675,	3675,	3650,	3650,	// 832 ~ 847
	3625,	3625,	3625,	3600,	3600,	3575,	3575,	3550,	3550,	3525,	3525,	3500,	3500,	3475,	3475,	3450,	// 848 ~ 863
	3450,	3450,	3425,	3425,	3400,	3400,	3375,	3375,	3350,	3350,	3325,	3325,	3300,	3300,	3275,	3275,	// 864 ~ 879
	3250,	3250,	3225,	3225,	3200,	3200,	3175,	3175,	3150,	3150,	3125,	3125,	3100,	3100,	3075,	3075,	// 880 ~ 895
	3050,	3050,	3025,	3025,	3000,	3000,	2975,	2975,	2950,	2950,	2925,	2925,	2900,	2900,	2875,	2875,	// 896 ~ 911
	2850,	2850,	2825,	2825,	2800,	2775,	2775,	2750,	2750,	2725,	2725,	2700,	2700,	2675,	2675,	2650,	// 912 ~ 927
	2650,	2625,	2600,	2600,	2575,	2575,	2550,	2550,	2525,	2500,	2500,	2475,	2475,	2450,	2450,	2425,	// 928 ~ 943
	2400,	2400,	2375,	2375,	2350,	2325,	2325,	2300,	2300,	2275,	2250,	2250,	2225,	2225,	2200,	2175,	// 944 ~ 959
	2175,	2150,	2150,	2125,	2100,	2100,	2075,	2050,	2050,	2025,	2000,	2000,	1975,	1950,	1950,	1925,	// 960 ~ 975
	1925,	1900,	1875,	1850,	1850,	1825,	1800,	1800,	1775,	1750,	1750,	1725,	1700,	1700,	1675,	1650,	// 976 ~ 991
	1625,	1625,	1600,	1575,	1575,	1550,	1525,	1500,	1500,	1475,	1450,	1425,	1400,	1400,	1375,	1350,	// 992 ~ 1007
	1325,	1325,	1300,	1275,	1250,	1225,	1225,	1200,	1175,	1150,	1125,	1100,	1075,	1075,	1050,	1025,	// 1008 ~ 1023
};

const UINT8 Thermistor_Temperature_Table_3Percent[256]=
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
#else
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
#endif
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
void ScanAdcFixChannel1(void)		// [CHECKED]
{
#ifdef FixCh0

	if (IS_MASK_SET(VCH0CTL, BIT7))
	{
		u16Fix_Avg_ADC0 = (VCH0DATM << 8) + VCH0DATL;
		/* write clear data vaild flag and rescan */
		VCH0CTL |= 0x80;
	}

#endif
#ifdef FixCh1

	if (IS_MASK_SET(VCH1CTL, BIT7))
	{
		u16Fix_Avg_ADC1 = (VCH1DATM << 8) + VCH1DATL;
		/* write clear data vaild flag and rescan */
		VCH1CTL |= 0x80;
	}

#endif
#ifdef FixCh2

	if (IS_MASK_SET(VCH2CTL, BIT7))
	{
		u16Fix_Avg_ADC2 = (VCH2DATM << 8) + VCH2DATL;
		/* write clear data vaild flag and rescan */
		VCH2CTL |= 0x80;
	}

#endif
#ifdef FixCh3

	if (IS_MASK_SET(VCH3CTL, BIT7))
	{
		u16Fix_Avg_ADC3 = (VCH3DATM << 8) + VCH3DATL;
		/* write clear data vaild flag and rescan */
		VCH3CTL |= 0x80;
	}

#endif
}

/*
 * The function of scaning ADC channel group #2
 */
void ScanAdcFixChannel2(void)		 // [CHECKED]
{
#ifdef FixCh4

	if (IS_MASK_SET(VCH4CTL, BIT7))
	{
		u16Fix_Avg_ADC4 = (VCH4DATM << 8) + VCH4DATL;
		/* write clear data vaild flag and rescan */
		VCH4CTL |= 0x80;
	}

#endif
#ifdef FixCh5

	if (IS_MASK_SET(VCH5CTL, BIT7))
	{
		u16Fix_Avg_ADC5 = (VCH5DATM << 8) + VCH5DATL;
		/* write clear data vaild flag and rescan */
		VCH5CTL |= 0x80;
	}

#endif
#ifdef FixCh6

	if (IS_MASK_SET(VCH6CTL, BIT7))
	{
		u16Fix_Avg_ADC6 = (VCH6DATM << 8) + VCH6DATL;
		/* write clear data vaild flag and rescan */
		VCH6CTL |= 0x80;
	}

#endif
#ifdef FixCh7

	if (IS_MASK_SET(VCH7CTL, BIT7))
	{
		u16Fix_Avg_ADC7 = (VCH7DATM << 8) + VCH7DATL;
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
	CLEAR_MASK(ADCGCR,ADCDBKEN);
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
	//ADCGCR = 0x82;
	//VCH0CTL |= 0x80;
	SET_MASK(ADCGCR,ADCDBKEN);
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

	//ADCGCR = 0x02;
	CLEAR_MASK(ADCGCR,ADCDBKEN);
	/* Disable ADC module */
	CLEAR_MASK(ADCCFG,ADCEN);
}

/*
 * Configure Voltage Compare function for critical thermal shutdown service
 * routine
 */
void ConfigHwVc(UINT16 u16hw_protect)
{
	CMP2THRDATL = (UINT8) u16hw_protect;
	CMP2THRDATM = (UINT8)(u16hw_protect >> 8);
#ifdef SUP_HW_VC_CH
	/* Set ADCx For project */
	VCMP2CTL |= Prj_HW_VC_Chx;
#else
	/* Set ADC6 */
	VCMP2CTL |= 0x06;
#endif
	/* event produced while the volatge less than threshold level. */
	CLEAR_MASK(VCMP2CTL, CMP2TMOD);
	/* Set Scan Period to 5ms */
	VCMPSCP &= 0x0F;
	VCMPSCP |= 0xC0;
	/* Enable Comparator2 outpur to THRM_ALERT_HW#1 (GPD7) */
	SET_MASK(GCR15, CMP2GPEN);
	/* Determines the GPIO(GPD7) active low of the comparator2 */
	SET_MASK(VCMP2CTL, CMP2GPOL);
	/* Comparator2 enable */
	SET_MASK(VCMP2CTL, CMP2EN);
	GPCRD7 = ALT;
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

	if (IS_MASK_SET(u8BIOS_OPTION_MODE,thermal_factory_mode))
	{
		/* Factory mode (MPM unlock) */
		if (u16Fake_VCMP1DAT == 0)
		{
			ConfigHwVc(SetupHwVcLimitFactory());
		}
		else
		{
			/* override thermistor shutdown point by factory command!! */
			ConfigHwVc(u16Fake_VCMP1DAT);
		}
	}
	else
	{
		ConfigHwVc(SetupHwVcLimit());
	}

#endif
}

void init_HW_VC_tablet_mode(void)
{
	/* define 63C to assert alarm */
	/* 3V x Data/1023 = 1.57V, Data = 537 =0x219h */
	ConfigHwVc(0x0219);
}


void init_HW_VC_factory_mode(void)
{
	/* define 102C to assert alarm */
	/* 3V x Data/1023 = 1.11V, Data = 379 =0x17Bh */
	ConfigHwVc(0x00C8);
}

/*
 * The function convert decimal float point to hexadecimal.
 * ex: 0.25 = 1/4 = 0x40(64) / 256
 */
UINT8 ChangeTMFloatFormat(UINT8 temp)
{
	if (temp >= 75)
	{
		return 0xC0;
	}
	else if (temp >= 50)
	{
		return 0x80;
	}
	else if (temp >= 25)
	{
		return 0x40;
	}
	else
	{
		return 0x00;
	}
}

/*
 * Read Temperature from thermistor #1 (ADC #6)
 */
void Thermistor1_ADC(void)		// [CHECKED]
{
#if (THERMISTOR1_SUPPORT) // TM6, 1%
#ifdef AMD_STT_V20
	UINT16 temp_thermistor_adc;
	UINT8 temp_thermistor_float,Thermistor1_Float;
	temp_thermistor_adc = Read_Thermistor1_Temp();
	u8THERMISTOR1_TEMP = Thermistor_Temperature_Table_1Percent[temp_thermistor_adc] / 100;
	temp_thermistor_float = Thermistor_Temperature_Table_1Percent[temp_thermistor_adc] % 100;
	Thermistor1_Float = ChangeTMFloatFormat(temp_thermistor_float);
	u16Thermistor1_Temp = (u8THERMISTOR1_TEMP << 8) + Thermistor1_Float;
#else
	UINT8 temp_thermistor_adc;
	temp_thermistor_adc = (UINT8)(Read_Thermistor1_Temp() >> 2);
	u8THERMISTOR1_TEMP = Thermistor_Temperature_Table[temp_thermistor_adc];
#endif
#else
	u8THERMISTOR1_TEMP = 0;
#endif

	if (u8THERMISTOR1_DBG_TEMP != 0)
	{
		u8THERMISTOR1_TEMP = u8THERMISTOR1_DBG_TEMP;
	}

	BRAM[60] = u8THERMISTOR1_TEMP;
}

/*
 * Read Temperature from thermistor #2 (ADC #5)
 */
void Thermistor2_ADC(void)		// [CHECKED] //TM5, 1%
{
#if (THERMISTOR2_SUPPORT)
#ifdef AMD_STT_V20
	UINT16 temp_thermistor_adc;
	UINT8 temp_thermistor_float,Thermistor2_Float;
	temp_thermistor_adc = Read_Thermistor2_Temp();
	u8THERMISTOR2_TEMP = Thermistor_Temperature_Table_1Percent[temp_thermistor_adc]/100;
	temp_thermistor_float = Thermistor_Temperature_Table_1Percent[temp_thermistor_adc] % 100;
	Thermistor2_Float = ChangeTMFloatFormat(temp_thermistor_float);
	u16Thermistor2_Temp = (u8THERMISTOR2_TEMP << 8) + Thermistor2_Float;
#else
	UINT8 temp_thermistor_adc;
	temp_thermistor_adc = (UINT8)(Read_Thermistor2_Temp() >> 2);
	u8THERMISTOR2_TEMP = Thermistor_Temperature_Table[temp_thermistor_adc];
#endif
#else
	u8THERMISTOR2_TEMP = 0;
#endif

	if (u8Thermistor2_Dbg_Temp != 0)
	{
		u8THERMISTOR2_TEMP = u8Thermistor2_Dbg_Temp;
	}
}

/*
 * Read Temperature from thermistor #3 (ADC #4)
 */
void Thermistor3_ADC(void)		// [CHECKED] TM4, 3%
{
#if (THERMISTOR3_SUPPORT)
#ifdef AMD_STT_V20
	UINT16 temp_thermistor_adc;
	UINT8 temp_thermistor_float,Thermistor3_Float;
	temp_thermistor_adc = (UINT8)(Read_Thermistor3_Temp() >> 2);
	u8THERMISTOR3_TEMP = Thermistor_Temperature_Table_3Percent[temp_thermistor_adc];
	temp_thermistor_float = Thermistor_Temperature_Table_3Percent[temp_thermistor_adc] % 100;
	Thermistor3_Float = ChangeTMFloatFormat(temp_thermistor_float);
	u16Thermistor3_Temp = (u8THERMISTOR3_TEMP << 8) + Thermistor3_Float;
#else
	UINT8 temp_thermistor_adc;
	temp_thermistor_adc = (UINT8)(Read_Thermistor3_Temp() >> 2);
	u8THERMISTOR3_TEMP = Thermistor_Temperature_Table[temp_thermistor_adc];
#endif
#else
	u8THERMISTOR3_TEMP = 0;
#endif

	if (u8Thermistor3_Dbg_Temp != 0)
	{
		u8THERMISTOR3_TEMP = u8Thermistor3_Dbg_Temp;
	}
}

/*-----------------------------------------------------------------------------
 * End of OEM_ADC.C */
