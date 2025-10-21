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
#ifdef THERMISTOR_2ND_SOURCE
const UINT16 Thermistor_10b_Temperature_Table[1024]=
{
	/* 29.4K + TSM0B104F4251RZ/NCU15WF104F60RC(1%) */
	//	0		1		2		3		4		5		6		7		8		9		10		11		12		13		14		15
	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	// 0  ~ 15
	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	// 16 ~ 31
	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	// 32 ~ 47
	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	// 48 ~ 63
	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	// 64 ~ 79
	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	12500,	// 80 ~ 95
	12475,	12450,	12400,	12375,	12325,	12275,	12250,	12200,	12175,	12125,	12100,	12050,	12025,	11975,	11950,	11925,	// 96 ~ 111
	11875,	11850,	11800,	11775,	11750,	11700,	11675,	11650,	11600,	11575,	11550,	11525,	11475,	11450,	11425,	11400,	// 112 ~ 127
	11350,	11325,	11300,	11275,	11250,	11200,	11175,	11150,	11125,	11100,	11075,	11050,	11000,	10975,	10950,	10925,	// 128 ~ 143
	10900,	10875,	10850,	10825,	10800,	10775,	10750,	10725,	10700,	10675,	10650,	10625,	10600,	10575,	10550,	10525,	// 144 ~ 159
	10500,	10475,	10450,	10425,	10400,	10375,	10350,	10325,	10300,	10275,	10250,	10250,	10225,	10200,	10175,	10150,	// 160 ~ 175
	10125,	10100,	10075,	10050,	10050,	10025,	10000,	9975,	9950,	9925,	9925,	9900,	9875,	9850,	9825,	9800,	// 176 ~ 191
	9800,	9775,	9750,	9725,	9700,	9700,	9675,	9650,	9625,	9625,	9600,	9575,	9550,	9525,	9525,	9500,	// 192 ~ 207
	9475,	9450,	9450,	9425,	9400,	9400,	9375,	9350,	9325,	9325,	9300,	9275,	9275,	9250,	9225,	9200,	// 208 ~ 223
	9200,	9175,	9150,	9150,	9125,	9100,	9100,	9075,	9050,	9050,	9025,	9000,	9000,	8975,	8950,	8950,	// 224 ~ 239
	8925,	8900,	8900,	8875,	8850,	8850,	8825,	8800,	8800,	8775,	8775,	8750,	8725,	8725,	8700,	8675,	// 240 ~ 255
	8675,	8650,	8650,	8625,	8600,	8600,	8575,	8575,	8550,	8525,	8525,	8500,	8500,	8475,	8450,	8450,	// 256 ~ 271
	8425,	8425,	8400,	8375,	8375,	8350,	8350,	8325,	8325,	8300,	8275,	8275,	8250,	8250,	8225,	8225,	// 272 ~ 287
	8200,	8200,	8175,	8150,	8150,	8125,	8125,	8100,	8100,	8075,	8075,	8050,	8050,	8025,	8025,	8000,	// 288 ~ 303
	7975,	7975,	7950,	7950,	7925,	7925,	7900,	7900,	7875,	7875,	7850,	7850,	7825,	7825,	7800,	7800,	// 304 ~ 319
	7775,	7775,	7750,	7750,	7725,	7725,	7700,	7700,	7675,	7675,	7650,	7650,	7625,	7625,	7600,	7600,	// 320 ~ 335
	7575,	7575,	7550,	7550,	7525,	7525,	7500,	7500,	7475,	7475,	7450,	7450,	7425,	7425,	7425,	7400,	// 336 ~ 351
	7400,	7375,	7375,	7350,	7350,	7325,	7325,	7300,	7300,	7275,	7275,	7250,	7250,	7250,	7225,	7225,	// 352 ~ 367
	7200,	7200,	7175,	7175,	7150,	7150,	7125,	7125,	7125,	7100,	7100,	7075,	7075,	7050,	7050,	7050,	// 368 ~ 383
	7025,	7025,	7000,	7000,	6975,	6975,	6950,	6950,	6950,	6925,	6925,	6900,	6900,	6875,	6875,	6875,	// 384 ~ 399
	6850,	6850,	6825,	6825,	6800,	6800,	6800,	6775,	6775,	6750,	6750,	6725,	6725,	6725,	6700,	6700,	// 400 ~ 415
	6675,	6675,	6675,	6650,	6650,	6625,	6625,	6625,	6600,	6600,	6575,	6575,	6550,	6550,	6550,	6525,	// 416 ~ 431
	6525,	6500,	6500,	6500,	6475,	6475,	6450,	6450,	6450,	6425,	6425,	6400,	6400,	6400,	6375,	6375,	// 432 ~ 447
	6350,	6350,	6350,	6325,	6325,	6300,	6300,	6300,	6275,	6275,	6250,	6250,	6250,	6225,	6225,	6225,	// 448 ~ 463
	6200,	6200,	6175,	6175,	6175,	6150,	6150,	6125,	6125,	6125,	6100,	6100,	6100,	6075,	6075,	6050,	// 464 ~ 479
	6050,	6050,	6025,	6025,	6000,	6000,	6000,	5975,	5975,	5975,	5950,	5950,	5925,	5925,	5925,	5900,	// 480 ~ 495
	5900,	5900,	5875,	5875,	5850,	5850,	5850,	5825,	5825,	5825,	5800,	5800,	5775,	5775,	5775,	5750,	// 496 ~ 511
	5750,	5750,	5725,	5725,	5725,	5700,	5700,	5675,	5675,	5675,	5650,	5650,	5650,	5625,	5625,	5625,	// 512 ~ 527
	5600,	5600,	5575,	5575,	5575,	5550,	5550,	5550,	5525,	5525,	5525,	5500,	5500,	5475,	5475,	5475,	// 528 ~ 543
	5450,	5450,	5450,	5425,	5425,	5425,	5400,	5400,	5400,	5375,	5375,	5350,	5350,	5350,	5325,	5325,	// 544 ~ 559
	5325,	5300,	5300,	5300,	5275,	5275,	5275,	5250,	5250,	5225,	5225,	5225,	5200,	5200,	5200,	5175,	// 560 ~ 575
	5175,	5175,	5150,	5150,	5150,	5125,	5125,	5125,	5100,	5100,	5075,	5075,	5075,	5050,	5050,	5050,	// 576 ~ 591
	5025,	5025,	5025,	5000,	5000,	5000,	4975,	4975,	4975,	4950,	4950,	4950,	4925,	4925,	4900,	4900,	// 592 ~ 607
	4900,	4875,	4875,	4875,	4850,	4850,	4850,	4825,	4825,	4825,	4800,	4800,	4800,	4775,	4775,	4775,	// 608 ~ 623
	4750,	4750,	4750,	4725,	4725,	4700,	4700,	4700,	4675,	4675,	4675,	4650,	4650,	4650,	4625,	4625,	// 624 ~ 639
	4625,	4600,	4600,	4600,	4575,	4575,	4575,	4550,	4550,	4550,	4525,	4525,	4525,	4500,	4500,	4475,	// 640 ~ 655
	4475,	4475,	4450,	4450,	4450,	4425,	4425,	4425,	4400,	4400,	4400,	4375,	4375,	4375,	4350,	4350,	// 656 ~ 671
	4350,	4325,	4325,	4325,	4300,	4300,	4275,	4275,	4275,	4250,	4250,	4250,	4225,	4225,	4225,	4200,	// 672 ~ 687
	4200,	4200,	4175,	4175,	4175,	4150,	4150,	4150,	4125,	4125,	4125,	4100,	4100,	4075,	4075,	4075,	// 688 ~ 703
	4050,	4050,	4050,	4025,	4025,	4025,	4000,	4000,	4000,	3975,	3975,	3975,	3950,	3950,	3925,	3925,	// 704 ~ 719
	3925,	3900,	3900,	3900,	3875,	3875,	3875,	3850,	3850,	3850,	3825,	3825,	3825,	3800,	3800,	3775,	// 720 ~ 735
	3775,	3775,	3750,	3750,	3750,	3725,	3725,	3725,	3700,	3700,	3700,	3675,	3675,	3650,	3650,	3650,	// 736 ~ 751
	3625,	3625,	3625,	3600,	3600,	3600,	3575,	3575,	3550,	3550,	3550,	3525,	3525,	3525,	3500,	3500,	// 752 ~ 767
	3500,	3475,	3475,	3450,	3450,	3450,	3425,	3425,	3425,	3400,	3400,	3400,	3375,	3375,	3350,	3350,	// 768 ~ 783
	3350,	3325,	3325,	3325,	3300,	3300,	3275,	3275,	3275,	3250,	3250,	3250,	3225,	3225,	3200,	3200,	// 784 ~ 799
	3200,	3175,	3175,	3175,	3150,	3150,	3125,	3125,	3125,	3100,	3100,	3075,	3075,	3075,	3050,	3050,	// 800 ~ 815
	3050,	3025,	3025,	3000,	3000,	3000,	2975,	2975,	2950,	2950,	2950,	2925,	2925,	2900,	2900,	2900,	// 816 ~ 831
	2875,	2875,	2850,	2850,	2850,	2825,	2825,	2800,	2800,	2800,	2775,	2775,	2750,	2750,	2750,	2725,	// 832 ~ 847
	2725,	2700,	2700,	2700,	2675,	2675,	2650,	2650,	2650,	2625,	2625,	2600,	2600,	2575,	2575,	2575,	// 848 ~ 863
	2550,	2550,	2525,	2525,	2525,	2500,	2500,	2475,	2475,	2450,	2450,	2450,	2425,	2425,	2400,	2400,	// 864 ~ 879
	2375,	2375,	2375,	2350,	2350,	2325,	2325,	2300,	2300,	2275,	2275,	2275,	2250,	2250,	2225,	2225,	// 880 ~ 895
	2200,	2200,	2175,	2175,	2175,	2150,	2150,	2125,	2125,	2100,	2100,	2075,	2075,	2050,	2050,	2025,	// 896 ~ 911
	2025,	2000,	2000,	2000,	1975,	1975,	1950,	1950,	1925,	1925,	1900,	1900,	1875,	1875,	1850,	1850,	// 912 ~ 927
	1825,	1825,	1800,	1800,	1775,	1775,	1750,	1750,	1725,	1725,	1700,	1700,	1675,	1675,	1650,	1650,	// 928 ~ 943
	1625,	1625,	1600,	1575,	1575,	1550,	1550,	1525,	1525,	1500,	1500,	1475,	1475,	1450,	1450,	1425,	// 944 ~ 959
	1400,	1400,	1375,	1375,	1350,	1350,	1325,	1300,	1300,	1275,	1275,	1250,	1250,	1225,	1200,	1200,	// 960 ~ 975
	1175,	1175,	1150,	1125,	1125,	1100,	1100,	1075,	1050,	1050,	1025,	1000,	1000,	975,	975,	950,	// 976 ~ 991
	925,	925,	900,	875,	875,	850,	825,	825,	800,	775,	775,	750,	725,	725,	700,	675,	// 992 ~ 1007
	650,	650,	625,	600,	600,	575,	550,	525,	525,	500,	475,	450,	450,	425,	400,	375,	// 1008 ~ 1023
};
#else
const UINT16 Thermistor_10b_Temperature_Table[1024]=
{
	/* 20K + TSM0A104F4021RZ(1%) */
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
#endif

const UINT8 Thermistor_8b_Temperature_Table[256]=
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

/**
 * @brief Disables the ADC (Analog-to-Digital Converter) module.
 *
 * This function clears the ADCEN bit in the ADCCFG register to disable
 * the ADC module. Ensure that any ongoing ADC operations are completed
 * or safely stopped before calling this function.
 */
void disable_ADC_module(void)
{
	CLEAR_MASK(ADCCFG, ADCEN);
}

/**
 * @brief Enables the ADC (Analog-to-Digital Converter) module.
 *
 * This function sets the ADCEN bit in the ADCCFG register to enable
 * the ADC module. Ensure that the ADC module is properly configured
 * before calling this function.
 */
void enable_ADC_module(void)
{
	SET_MASK(ADCCFG, ADCEN);
}

/**
 * @brief Disables all ADC channels and the ADC module.
 *
 * This function sets the control registers for all ADC channels (VCH0CTL to VCH7CTL)
 * to 0x1F, effectively disabling them. It also calls the `disable_ADC_module` function
 * to disable the ADC module entirely.
 *
 * Usage:
 * Call this function to ensure that all ADC channels and the ADC module are turned off.
 *
 * Note:
 * Ensure that no ADC operations are in progress before calling this function to avoid
 * unexpected behavior.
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

/**
 * @brief Enables the ADC channel by configuring the necessary settings.
 *
 * This function performs the following actions:
 * - Enables the fixed ADC channel.
 * - Activates the ADC module.
 *
 * Ensure that the ADC hardware is properly initialized before calling this function.
 */
void EnableAdcChannel(void)
{
	enable_ADC_fix_channel();
	enable_ADC_module();
}

/**
 * @brief Enables ADC fixed channels by configuring the control registers.
 *
 * This function sets the control registers (VCHxCTL) for ADC channels (0 to 7)
 * based on the predefined macros (FixCh0 to FixCh7). If a macro is defined,
 * the corresponding channel control register is set to the value of the macro.
 * For channels 4, 5, 6, and 7, if their respective macros are defined, the
 * control registers are set to a fixed value of 0x90.
 *
 * @note Ensure that the macros FixCh0 to FixCh7 are defined appropriately
 *       before calling this function to enable the desired ADC channels.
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

/**
 * @brief Scans fixed ADC channels and processes their data if valid.
 *
 * This function checks the validity of ADC data for fixed channels (FixCh0, FixCh1, FixCh2, FixCh3)
 * and processes the data if the corresponding channel's data valid flag is set. The processed data
 * is stored in the respective global variables (u16Fix_Avg_ADC0, u16Fix_Avg_ADC1, u16Fix_Avg_ADC2,
 * u16Fix_Avg_ADC3). After processing, the data valid flag is cleared, and the channel is prepared
 * for rescanning.
 *
 * @note The function behavior depends on the preprocessor definitions FixCh0, FixCh1, FixCh2, and FixCh3.
 *       Only the channels enabled by these definitions will be scanned and processed.
 *
 * @pre The macro IS_MASK_SET must be defined and functional to check the data valid flag.
 * @pre The macros VCHxCTL, VCHxDATM, and VCHxDATL (where x is the channel number) must be defined
 *      and correspond to the respective ADC control and data registers.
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

/**
 * @brief Scans and processes fixed ADC channels based on defined macros.
 *
 * This function checks the validity of ADC data for specific channels (4, 5, 6, 7)
 * if their corresponding macros (FixCh4, FixCh5, FixCh6, FixCh7) are defined.
 * For each enabled channel:
 * - It verifies if the data valid flag (BIT7) is set in the control register.
 * - If valid, it reads the ADC data from the high and low data registers,
 *   combines them into a 16-bit value, and stores it in the corresponding variable.
 * - Finally, it clears the data valid flag and triggers a rescan.
 *
 * @note The function behavior depends on the macros defined at compile time.
 *       Ensure the appropriate macros are defined to enable specific channel processing.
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

/**
 * @brief Initializes the ADC (Analog-to-Digital Converter) module.
 *
 * This function performs the following steps:
 * 1. Starts ADC accuracy initialization by setting bit 3 of the ADCSTS register.
 * 2. Introduces a small delay using `_nop_()` instructions.
 * 3. Enables automatic hardware calibration by setting the AHCE bit in the KDCTL register.
 * 4. Optionally adjusts the ADC conversion time (commented out in the code).
 * 5. Stops ADC accuracy initialization by clearing bit 3 of the ADCSTS register.
 * 6. Introduces another small delay using `_nop_()` instructions.
 * 7. Enables the ADC fixed channel and the ADC module by calling `enable_ADC_fix_channel()` and `enable_ADC_module()`.
 *
 * This function ensures that the ADC is properly initialized and ready for use.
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
 */
/**
 * @brief Retrieves the ADC (Analog-to-Digital Converter) value for a specified channel.
 *
 * This function configures the ADC module register for the specified channel
 * and prepares it for ADC functionality. The ADC value is then stored in the
 * provided pointer.
 *
 * Get ADC convert data via CH0 register (VCH0CTL) at real time
 * ADCCTS[1:0] = 11b = 200*(21+1) = 4.4ms for ADC convert once
 *
 * @param adcCh The ADC channel to read from (valid values: 0 to 7).
 * @param adcVal Pointer to a UINT16 variable where the ADC value will be stored.
 *
 * @note The function configures the GPIO control registers (GPCRI0 to GPCRI7)
 *       to alternate function mode (ALT) for the specified ADC channel.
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

/**
 * @brief Configures the hardware voltage comparator (VC) with the specified protection threshold.
 *
 * This function sets up the hardware voltage comparator (Comparator2) with the given threshold value.
 * It configures the comparator's threshold, scan period, output behavior, and enables the comparator.
 * The function use for critical thermal shutdown protection.
 *
 * @param u16hw_protect The threshold value for the hardware voltage comparator. This is a 16-bit value
 *                      where the lower 8 bits are used for CMP2THRDATL and the upper 8 bits are used
 *                      for CMP2THRDATM.
 *
 * @note The function includes conditional compilation to support project-specific ADC channel selection.
 *       If `SUP_HW_VC_CH` is defined, the project-specific ADC channel is used; otherwise, ADC6 is set
 *       as the default.
 *
 * Function Details:
 * - Sets the threshold value for Comparator2 using `CMP2THRDATL` and `CMP2THRDATM`.
 * - Configures the ADC channel for the comparator based on project-specific settings or defaults to ADC6.
 * - Configures the comparator to produce an event when the voltage is less than the threshold level.
 * - Sets the scan period to 5ms using `VCMPSCP`.
 * - Enables Comparator2 output to THRM_ALERT_HW#1 (GPD7) and configures it as active low.
 * - Enables Comparator2 by setting the appropriate control bits.
 * - Configures GPIO pin GPD7 for alternate function mode.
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

/**
 * @brief Initializes the hardware voltage comparator (VC) settings.
 *
 * This function configures the hardware voltage comparator based on the
 * current operating mode and predefined settings. It uses different
 * configurations for factory mode and normal mode. The ADC setting values
 * for thermistor trigger points are referenced from the
 * "Thermistor_Table.xlsx" file.
 *
 * @note In factory mode (MPM unlock), the thermistor shutdown point can be
 *       overridden by a factory command.
 *
 * @details
 * - If the system is in factory mode (`thermal_factory_mode` is set):
 *   - If `u16Fake_VCMP1DAT` is 0, the hardware VC is configured using
 *     `SetupHwVcLimitFactory()`.
 *   - Otherwise, the thermistor shutdown point is overridden using
 *     `u16Fake_VCMP1DAT`.
 * - If the system is not in factory mode, the hardware VC is configured
 *   using `SetupHwVcLimit()`.
 *
 * @warning This function does nothing if `DEBUG_DISABLE_ALL_PROTECT` is
 *          defined as true.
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

/**
 * @brief Initializes the hardware voltage comparator (HW VC) for tablet mode.
 *
 * This function configures the hardware voltage comparator with a predefined
 * threshold value. The threshold is set to assert an alarm at approximately
 * 1.57V, which corresponds to a data value of 537 (0x219) based on the formula:
 *
 *     Voltage = (3V * Data) / 1023
 *
 * @note Ensure that the ConfigHwVc function is properly implemented and
 *       accessible for this configuration to take effect.
 */
void init_HW_VC_tablet_mode(void)
{
	/* define 63C to assert alarm */
	/* 3V x Data/1023 = 1.57V, Data = 537 =0x219h */
	ConfigHwVc(0x0219);
}

/**
 * @brief Initializes the hardware voltage control (HW VC) for factory mode.
 *
 * This function configures the hardware voltage control to assert an alarm
 * based on predefined thresholds. The configuration differs depending on the
 * platform being used.
 *
 * - For AMD_PLATFORM, the threshold is set to 0x00C8.
 * - For other platforms, the threshold is set to 0x0092.
 *
 * The voltage control is set up to trigger at approximately 115°C.
 *
 * @note The calculation for the voltage threshold is based on the formula:
 *       3V x Data / 1023 = 1.11V, where Data = 379 (0x17B).
 */
void init_HW_VC_factory_mode(void)
{
	/* define 102C to assert alarm */
	/* 3V x Data/1023 = 1.11V, Data = 379 =0x17Bh */
	/* setup to 115'C */
#if (PLATFORM_ID == AMD_PLATFORM)
	ConfigHwVc(0x00C8);
#else
	ConfigHwVc(0x0092);
#endif
}

/**
 * @brief The function convert decimal float point to hexadecimal.
 *
 * This function takes an input temperature value and maps it to a corresponding
 * format value based on the following ranges:
 * - 75 or higher: Returns 0xC0
 * - 50 to 74: Returns 0x80
 * - 25 to 49: Returns 0x40
 * - Below 25: Returns 0x00
 *
 * ex: 0.25 = 1/4 = 0x40(64) / 256
 *
 * @param temp The input temperature value as an unsigned 8-bit integer.
 * @return UINT8 The formatted value corresponding to the input temperature range.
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

/**
 * @brief Reads the temperature from Thermistor1 and processes it based on the configuration.
 *
 * This function reads the temperature value from Thermistor1 (ADC #6) and converts it into a usable format.
 * The processing depends on whether THERMISTOR1_SUPPORT and AMD_STT_V20 are defined.
 * The resulting temperature value is stored in global variables and written to BRAM.
 *
 * @note If the debug temperature (u8THERMISTOR1_DBG_TEMP) is non-zero, it overrides the actual temperature value.
 *
 * @details
 * - If THERMISTOR1_SUPPORT is enabled:
 *   - If AMD_STT_V20 is defined:
 *     - Reads a 10-bit ADC value and converts it using a temperature table.
 *     - Splits the temperature into integer and fractional parts.
 *     - Converts the fractional part into a specific format and combines it with the integer part.
 *   - Otherwise:
 *     - Reads an 8-bit ADC value and converts it using a different temperature table.
 * - If THERMISTOR1_SUPPORT is not enabled:
 *   - Sets the temperature value to 0.
 *
 * @global u8THERMISTOR1_TEMP Stores the processed temperature value.
 * @global u16Thermistor1_Temp Stores the processed temperature value in a combined format (if AMD_STT_V20 is defined).
 * @global u8THERMISTOR1_DBG_TEMP Debug temperature value that overrides the actual temperature if non-zero.
 * @global BRAM[60] Stores the final temperature value for external use.
 */
void Thermistor1_ADC(void)		// [CHECKED]
{
#if (THERMISTOR1_SUPPORT)
#ifdef AMD_STT_V20
	UINT16 temp_thermistor_adc;
	UINT8 temp_thermistor_float,Thermistor1_Float;
	temp_thermistor_adc = Read_Thermistor1_Temp();
	u8THERMISTOR1_TEMP = Thermistor_10b_Temperature_Table[temp_thermistor_adc] / 100;
	temp_thermistor_float = Thermistor_10b_Temperature_Table[temp_thermistor_adc] % 100;
	Thermistor1_Float = ChangeTMFloatFormat(temp_thermistor_float);
	u16Thermistor1_Temp = (u8THERMISTOR1_TEMP << 8) + Thermistor1_Float;
#else
	UINT8 temp_thermistor_adc;
	temp_thermistor_adc = (UINT8)(Read_Thermistor1_Temp() >> 2);
	u8THERMISTOR1_TEMP = Thermistor_8b_Temperature_Table[temp_thermistor_adc];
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

/**
 * @brief Reads and processes the temperature data from Thermistor 2 .
 *
 * This function handles the temperature reading from Thermistor 2 (ADC #5) and processes
 * it based on the defined configurations. It supports both 8-bit and 10-bit
 * temperature tables depending on the platform and configuration.
 *
 * @note The function behavior is controlled by the following macros:
 *       - THERMISTOR2_SUPPORT: Enables or disables the Thermistor 2 functionality.
 *       - AMD_STT_V20: Determines whether to use 10-bit or 8-bit temperature tables.
 *
 * @details
 * - If THERMISTOR2_SUPPORT is enabled:
 *   - For AMD_STT_V20:
 *     - Reads a 10-bit ADC value from Thermistor 2.
 *     - Converts the ADC value to temperature using a 10-bit temperature table.
 *     - Formats the temperature into a specific format with integer and fractional parts.
 *   - Otherwise:
 *     - Reads an 8-bit ADC value from Thermistor 2.
 *     - Converts the ADC value to temperature using an 8-bit temperature table.
 * - If THERMISTOR2_SUPPORT is disabled:
 *   - Sets the temperature value to 0.
 *
 * Additionally, if a debug temperature value (`u8Thermistor2_Dbg_Temp`) is set,
 * it overrides the calculated temperature value.
 *
 * @global u8THERMISTOR2_TEMP Global variable to store the processed temperature value.
 * @global u16Thermistor2_Temp Global variable to store the formatted temperature value (10-bit mode).
 * @global u8Thermistor2_Dbg_Temp Debug temperature value that overrides the calculated temperature.
 */
void Thermistor2_ADC(void)		// [CHECKED]
{
#if (THERMISTOR2_SUPPORT)
#ifdef AMD_STT_V20
	UINT16 temp_thermistor_adc;
	UINT8 temp_thermistor_float,Thermistor2_Float;
	temp_thermistor_adc = Read_Thermistor2_Temp();
	u8THERMISTOR2_TEMP = Thermistor_10b_Temperature_Table[temp_thermistor_adc] / 100;
	temp_thermistor_float = Thermistor_10b_Temperature_Table[temp_thermistor_adc] % 100;
	Thermistor2_Float = ChangeTMFloatFormat(temp_thermistor_float);
	u16Thermistor2_Temp = (u8THERMISTOR2_TEMP << 8) + Thermistor2_Float;
#else
	UINT8 temp_thermistor_adc;
	temp_thermistor_adc = (UINT8)(Read_Thermistor2_Temp() >> 2);
	u8THERMISTOR2_TEMP = Thermistor_8b_Temperature_Table[temp_thermistor_adc];
#endif
#else
	u8THERMISTOR2_TEMP = 0;
#endif

	if (u8Thermistor2_Dbg_Temp != 0)
	{
		u8THERMISTOR2_TEMP = u8Thermistor2_Dbg_Temp;
	}
}

/**
 * @brief Reads and processes the temperature data from Thermistor 3.
 *
 * This function handles the temperature reading and processing for Thermistor 3 (ADC #4).
 * It supports different configurations based on the defined macros and updates
 * the global temperature variables accordingly.
 *
 * @note The function behavior depends on the following macros:
 * - THERMISTOR3_SUPPORT: Enables or disables Thermistor 3 support.
 * - AMD_STT_V20_TM4: Determines the processing logic for temperature data.
 *
 * @details
 * - If THERMISTOR3_SUPPORT is defined:
 *   - If AMD_STT_V20_TM4 is defined:
 *     - Reads the 10-bit ADC value of Thermistor 3.
 *     - Converts the ADC value to temperature using a lookup table.
 *     - Formats the temperature into a specific format and updates the global variable `u16Thermistor3_Temp`.
 *   - Otherwise:
 *     - Reads the 8-bit ADC value of Thermistor 3.
 *     - Converts the ADC value to temperature using a different lookup table.
 *     - Updates the global variable `u8THERMISTOR3_TEMP`.
 * - If THERMISTOR3_SUPPORT is not defined:
 *   - Sets `u8THERMISTOR3_TEMP` to 0.
 *
 * Additionally, if the debug temperature variable `u8Thermistor3_Dbg_Temp` is non-zero,
 * it overrides the calculated temperature value.
 *
 * @global u8THERMISTOR3_TEMP Global variable to store the processed temperature value.
 * @global u16Thermistor3_Temp Global variable to store the formatted temperature value (if AMD_STT_V20_TM4 is defined).
 * @global u8Thermistor3_Dbg_Temp Debug variable to override the temperature value.
 */
void Thermistor3_ADC(void)		// [CHECKED]
{
#if (THERMISTOR3_SUPPORT)
#ifdef AMD_STT_V20_TM4
	UINT16 temp_thermistor_adc;
	UINT8 temp_thermistor_float,Thermistor3_Float;
	temp_thermistor_adc = Read_Thermistor3_Temp();
	u8THERMISTOR3_TEMP = Thermistor_10b_Temperature_Table[temp_thermistor_adc] / 100;
	temp_thermistor_float = Thermistor_10b_Temperature_Table[temp_thermistor_adc] % 100;
	Thermistor3_Float = ChangeTMFloatFormat(temp_thermistor_float);
	u16Thermistor3_Temp = (u8THERMISTOR3_TEMP << 8) + Thermistor3_Float;
#else
	UINT8 temp_thermistor_adc;
	temp_thermistor_adc = (UINT8)(Read_Thermistor3_Temp() >> 2);
	u8THERMISTOR3_TEMP = Thermistor_8b_Temperature_Table[temp_thermistor_adc];
#endif
#else
	u8THERMISTOR3_TEMP = 0;
#endif

	if (u8Thermistor3_Dbg_Temp != 0)
	{
		u8THERMISTOR3_TEMP = u8Thermistor3_Dbg_Temp;
	}
}


/**
 * @brief Reads and processes the temperature value from Thermistor 4 ADC.
 *
 * This function reads the ADC value from Thermistor 4 and converts it to a temperature value.
 * Depending on compile-time configuration macros, it uses either a 10-bit or 8-bit conversion table.
 * For the AMD_STT_V20_TM1 configuration, the function also converts the fractional part of the temperature
 * using a specific float format. Otherwise, it uses an 8-bit conversion table.
 * If thermistor support is not enabled, the temperature is set to 0.
 * Additionally, if a debug temperature (u8Thermistor4_Dbg_Temp) is set, it overrides the measured value.
 *
 * @note
 * - Requires the macros THERMISTOR4_SUPPORT and AMD_STT_V20_TM1 for full functionality.
 * - Uses global variables for temperature storage and lookup tables for temperature conversion.
 * - Calls external functions Read_Thermistor4_Temp() and ChangeTMFloatFormat().
 */
#ifdef THERMISTOR4_SUPPORT
void Thermistor4_ADC(void)
{
#ifdef AMD_STT_V20_TM1
	UINT16 temp_thermistor_adc;
	UINT8 temp_thermistor_float,Thermistor4_Float;
	temp_thermistor_adc = Read_Thermistor4_Temp();
	u8THERMISTOR4_TEMP = Thermistor_10b_Temperature_Table[temp_thermistor_adc] / 100;
	temp_thermistor_float = Thermistor_10b_Temperature_Table[temp_thermistor_adc] % 100;
	Thermistor4_Float = ChangeTMFloatFormat(temp_thermistor_float);
	u16Thermistor4_Temp = (u8THERMISTOR4_TEMP << 8) + Thermistor4_Float;
#else
	UINT8 temp_thermistor_adc;
	temp_thermistor_adc = (UINT8)(Read_Thermistor4_Temp() >> 2);
	u8THERMISTOR4_TEMP = Thermistor_8b_Temperature_Table[temp_thermistor_adc];
#endif

	if (u8Thermistor4_Dbg_Temp != 0)
	{
		u8THERMISTOR4_TEMP = u8Thermistor4_Dbg_Temp;
	}
}
#endif

/*-----------------------------------------------------------------------------
 * End of OEM_ADC.C */
