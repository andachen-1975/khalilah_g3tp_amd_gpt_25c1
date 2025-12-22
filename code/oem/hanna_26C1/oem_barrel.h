/*
 * TITLE: OEM_ADAPTER.H - OEM_ADAPTER.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_BARREL_H
#define OEM_BARREL_H
#define AC_Off_Line             0
#define AC_On_Line              1

#define NormalAda_Up            0xFF	/* normal adapter up voltage */
#define NormalAda_Low           0xC2    /* normal adapter low voltage, 16.5*12.4k/(12.4k+75k) */

/* The resister of barrel ID pin is 12.1K on mainboard
   To detect AD_ID pin ADC value!!
 */
#define ADP_45W_L               18
#define ADP_45W_H               25

#define ADP_65W_L               26
#define ADP_65W_H               34

#define ADP_90W_L               35
#define ADP_90W_H               44

#define ADP_120W_L              45
#define ADP_120W_H              59

#define ADP_135W_L              60
#define ADP_135W_H              76

#define ADP_150W_L              77
#define ADP_150W_H              98

#define ADP_180W_L              99
#define ADP_180W_H              119

#define ADP_200W_L              120
#define ADP_200W_H              138

#define ADP_230W_L              139
#define ADP_230W_H              160

#define ADP_280W_L              161
#define ADP_280W_H              195

#define ADP_330W_L              196		/* Added HP new 330W adapter ID (51.1K ohm)*/
#define ADP_330W_H              253

#define ADP_Unknow_L            254
#define ADP_Unknow_H            255


/*
 * Smart Charger OCP setting use TI
 */
#define ACOCP_ReleaseConstant   2

/*
 * TI BQ24738H
 */

/*
 * AC Adapter charger hybrid power boost setting
 */


/*
 * Air line AC Adapter Smart Charger OCP setting
 */

#define No_ADP                  0x00

/* Use for PD adapter */
#define ADP_PD_Under5W          0x01
#define ADP_PD_Under15W         0x02
#ifdef SUP_25C1_PD_MSG_25W
	#define ADP_PD_25W              0x03
#else
	#ifdef SUP_20W_PD_ADP
		#define ADP_PD_20W              0x03
	#else
		#define ADP_PD_30W              0x03
	#endif
#endif
#define ADP_PD_45W              0x04
#define ADP_PD_65W              0x05
#define ADP_PD_90W              0x06
#define ADP_PD_100W             0x07
#define	ADP_PD_140W				0x08

#define ADP_PD_NonSupport       0x00
#define ADP_Oths                0x0D
#define No_ADP1                 0x0E
#define ADP_Oths1               0x0F

/* use for Barrel adapter */
#define ADP_BARL_45W            0x01
#define ADP_BARL_65W            0x02
#define ADP_BARL_90W            0x03
#define ADP_BARL_120W           0x04
#define ADP_BARL_135W           0x05
#define ADP_BARL_150W           0x06
#define ADP_BARL_180W           0x07
#define ADP_BARL_200W           0x08
#define ADP_BARL_230W           0x09
#define ADP_BARL_280W           0x0A
#define ADP_BARL_330W           0x0B
#define ADP_BARL_360W			0x0C	/* Reserve	*/
#define ADP_BARL_Oths           0x0E
#define ADP_BARL_Oths1          0x0F

/*
 * -- u8SUITABLE_ADAPTER_ID for X3x series --
 * -- by Individual project requirements    --
 */
#define System_45W				0x01	/* System suitable power 45W for barrel and PD */
#define System_65W				0x02	/* System suitable power 65W for barrel and PD */
#define System_90W				0x03	/* System suitable power 90W for barrel and PD */
#define System_120W				0x04	/* System suitable power 120W for barrel */
#define System_135W				0x05	/* System suitable power 135W for barrel */
#define System_150W				0x06	/* System suitable power 150W for barrel */
#define System_180W				0x07	/* System suitable power 180W for barrel */
#define System_200W				0x08	/* System suitable power 200W for barrel */
#define System_230W				0x09	/* System suitable power 230W for barrel */
#define System_280W				0x0A	/* System suitable power 280W for barrel */
#define System_330W				0x0B	/* System suitable power 330W for barrel */
#define System_360W				0x0C	/* System suitable power 360W for barrel */ /* Reserve	*/
#define System_100W				0x0D	/* System suitable power 100W for PD */
#define System_140W				0x0E	/* System suitable power 140W for PD */

#define X3x_DefaultSystemPower		System_45W

/*
 * Smart Charger OCP setting
 */
#define	SC_AC40_Peak			21
#define SC_AC40_UPLIMIT			18
#define SC_AC40_RELEASE			16

#define	SC_AC45_Peak			24
#define SC_AC45_UPLIMIT			20
#define SC_AC45_RELEASE			18

#define SC_AC65_Peak			34
#define SC_AC65_UPLIMIT			28
#define SC_AC65_RELEASE			26

#define SC_AC90_Peak			47
#define SC_AC90_UPLIMIT			39
#define SC_AC90_RELEASE			37

#define SC_AC120_Peak			63
#define SC_AC120_UPLIMIT		53
#define SC_AC120_RELEASE		51

#define SC_AC135_Peak			85
#define SC_AC135_UPLIMIT		58
#define SC_AC135_RELEASE		56

#define SC_AC150_Peak			85
#define SC_AC150_UPLIMIT		66
#define SC_AC150_RELEASE		64

#define SC_AC180_Peak			95
#define SC_AC180_UPLIMIT		79
#define SC_AC180_RELEASE		77

#define SC_AC200_Peak			128
#define SC_AC200_UPLIMIT		88
#define SC_AC200_RELEASE		86

#define SC_AC230_Peak			154
#define SC_AC230_UPLIMIT		101
#define SC_AC230_RELEASE		99

#define SC_AC280_Peak			196
#define SC_AC280_UPLIMIT		119
#define SC_AC280_RELEASE		117

#define SC_AC330_Peak			205
#define SC_AC330_UPLIMIT		144
#define SC_AC330_RELEASE		142

#define BARREL_45W				45
#define BARREL_65W				65
#define BARREL_90W				90
#define BARREL_120W				120
#define BARREL_135W				135
#define BARREL_150W				150
#define BARREL_180W				180
#define BARREL_200W				200
#define BARREL_230W				230
#define BARREL_280W				280
#define BARREL_330W				330

typedef struct BARREL_ID_DATA
{
	UINT8   	u8ADC_Lo_Limit;
	UINT8 		u8ADC_Hi_Limit;
	UINT8 		u8HpAdp_Id;
	UINT16  	u16HpAdp_Watt;
	UINT16  	u16HpAdp_Volt;
	UINT16  	u16HpAdp_Ocp;
} pBARREL_ID_DATA ;


#define PD_5W_L					1
#define PD_5W_H					6

#ifdef SUP_25C1_PD_MSG_25W
	#define PD_15W_L				6
	#define PD_15W_H				23
	#define PD_25W_L				24
	#define PD_25W_H				43
#else
	#ifdef SUP_20W_PD_ADP
		#define PD_15W_L				6
		#define PD_15W_H				20
		#define PD_20W_L				21
		#define PD_20W_H				43
	#else
		#define PD_15W_L				6
		#define PD_15W_H				16
		#define PD_30W_L				17
		#define PD_30W_H				43
	#endif
#endif
#define PD_45W_L				44
#define PD_45W_H				58
#define PD_65W_L				59
#define PD_65W_H				80
#define PD_90W_L				81		/* 0.9 * 90 = 81 */
#define PD_90W_H				94		/* 1.05 * 90 = 94 */
#define PD_100W_L				95		/* 0.95 * 100 = 95 */
#define PD_100W_H				125		/* 1.1 * 100 = 125 */
#define PD_140W_L				126		/* 0.9 * 140 = 126 */
#define PD_140W_H				154		/* 1.1 * 140 = 154 */


typedef struct PD_ID_DATA
{
	UINT8   bPDW_Lo_Limit;
	UINT8 	bPDW_Hi_Limit;
	UINT8 	bPD_Id;
} pPD_ID_DATA ;



/*
 * Barrel Voltage = 19.5V
 * The Voltage is 50mV in PD design
 * BARREL_VOLT = (19.5 * 1000) /50 = 390
 * BARREL_VOLT_20 = (20.0 * 1000) /50 = 400
 */
#define BARREL_VOLT				390
#define BARREL_VOLT_20			400		// 0x0190

/*
 * Barrel Over Current = 1.03 * Watt / Volt
 */
#define BARREL_45W_OCP			2360
#define BARREL_65W_OCP			3420
#define BARREL_90W_OCP			4730
#define BARREL_120W_OCP			6315
#define BARREL_135W_OCP			7105
#define BARREL_150W_OCP			7894
#define BARREL_180W_OCP			9473
#define BARREL_200W_OCP			10526
#define BARREL_230W_OCP			12205
#define BARREL_280W_OCP			14736
#define BARREL_330W_OCP			17368


typedef enum
{
	ADP_WMI_Null = 0,
	ADP_WMI_Regular = 1,
	ADP_WMI_Light = 2,
	ADP_WMI_Low_Performance = 2,
	ADP_WMI_Small = 3,
	ADP_WMI_Unknow = 4,
} eAdapter_WMI;

extern void ConfigACIn(void);
extern void ConfigACOut(void);
extern void ConfigBATOut(void);
extern void ConfigBATIn(void);
extern void CheckAdapterID(void);
extern void SetACOnLine(void);
extern void SetACOffLine(void);
extern void CheckAcIcon(void);
extern void ReDetectAdapterID(void);
extern UINT8 ReadPD_W(UINT8 PDValue, UINT8 UpBoundary, UINT8 LoBoundary);
extern void SetBarrelAdapterType(UINT16 BarrelAdp_W, UINT16 BarrelAdp_V, UINT16 BarrelAdp_C);
extern void GetBarrelSmartId(UINT8 barrel_adc, UINT8 is_set_barrel_type);
extern void GetPDSmartId(UINT8 pd_watt, UINT8 pd_offset);
extern UINT8 CheckSystemAdpTooSmall(void);
extern UINT8 CheckSystemAdpTooSmall_PWR_ON(void);
extern void SystemPowerInACPlugOut(void);

#endif /*OEM_BARREL_H*/
