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
#define ADP_280W_H              214

#define ADP_330W_L              215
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
#define ADP_PD_30W              0x03
#define ADP_PD_45W              0x04
#define ADP_PD_65W              0x05
#define ADP_PD_90W              0x06
#define ADP_PD_100W             0x07
#define ADP_Oths                0x07
#define No_ADP1                 0x08
#define OthsADP_PD_Under5W      0x09
#define OthsADP_PD_Under15W     0x0A
#define OthsADP_PD_30W          0x0B
#define OthsADP_PD_45W          0x0C
#define OthsADP_PD_65W          0x0D
#define OthsADP_PD_90W          0x0E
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
#define ADP_BARL_Oths           0x0E
#define ADP_BARL_Oths1          0x0F

/*
 * -- u8Suitable_Adapter_Id for X3x series --
 * -- by Individual project requirements    --
 */
#define System_45W				0x01	/* System suitable power for X3x series */
#define System_65W				0x02	/* System suitable power for X3x series */
#define System_90W				0x03	/* System suitable power for X3x series */
#define System_135W				0x05	/* System suitable power for X3x series */
#define X3x_System200W			0x08	/* System suitable power for X3x series */
#define X3x_System280W			0x0B	/* System suitable power for X3x series */

#define X3x_DefaultSystemPower		System_45W

/*
 * Smart Charger OCP setting
 */
#define	SC_AC40_Peak		    41
#define SC_AC40_UPLIMIT		    32
#define SC_AC40_RELEASE		    30

#define	SC_AC45_Peak		    46
#define SC_AC45_UPLIMIT		    35
#define SC_AC45_RELEASE		    33

#define SC_AC65_Peak		    67
#define SC_AC65_UPLIMIT		    51
#define SC_AC65_RELEASE		    49

#define SC_AC90_Peak		    92
#define SC_AC90_UPLIMIT		    71
#define SC_AC90_RELEASE		    69

/* 50 for 5.9A */
#define SC_AC120_Peak	        123
#define SC_AC120_UPLIMIT        95
#define SC_AC120_RELEASE	    93

/* 5mOhm
 * 50 for 5.9A, 57 for 7.6A.
 * Set to 5.9A can pass Pirates/ Marlins 135W adapter with N17P-G0 SKU test.
 */
#define SC_AC135_Peak	        138
#define SC_AC135_UPLIMIT        106
#define SC_AC135_RELEASE        104

/* 5mOhm
 * 60 for 7.0A, 50 for 5.9A.
 * Set to 5.9A can pass Pirates/ Marlins 150W adapter with N17P-G1 SKU test.
 */
#define SC_AC150_Peak	        154
#define SC_AC150_UPLIMIT        118
#define SC_AC150_RELEASE        116

#define SC_AC180_Peak	        186
#define SC_AC180_UPLIMIT        143
#define SC_AC180_RELEASE        141

/* 5mOhm 145 for 17A (New 200W adapter), 105 for 12.31A (Old 200W adapter) */
#define SC_AC200_Peak	        207
#define SC_AC200_UPLIMIT        159
#define SC_AC200_RELEASE        157

#define SC_AC230_Peak	        238
#define SC_AC230_UPLIMIT        183
#define SC_AC230_RELEASE        181

#define SC_AC330_Peak	        238
#define SC_AC330_UPLIMIT        183
#define SC_AC330_RELEASE        181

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
#define PD_15W_L				6
#define PD_15W_H				16
#define PD_30W_L				17
#define PD_30W_H				43
#define PD_45W_L				44
#define PD_45W_H				58
#define PD_65W_L				59
#define PD_65W_H				83
#define PD_90W_L				84
#define PD_90W_H				91
#define PD_100W_L				92
#define PD_100W_H				101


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
 */
#define BARREL_VOLT				390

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
extern UINT8 ReadADC(UINT8 ADCValue, UINT8 UpBoundary, UINT8 LoBoundary);
extern UINT8 ReadPD_W(UINT8 PDValue, UINT8 UpBoundary, UINT8 LoBoundary);
extern void SetBarrelAdapterType(UINT16 BarrelAdp_W, UINT16 BarrelAdp_V, UINT16 BarrelAdp_C);
extern void GetBarrelSmartId(UINT8 barrel_adc, UINT8 is_set_barrel_type);
extern void GetPDSmartId(UINT8 pd_watt, UINT8 pd_offset);
extern UINT8 CheckSystemAdpTooSmall(void);
extern UINT8 CheckSystemAdpTooSmall_PWR_ON(void);
extern void SystemPowerInACPlugOut(void);

#endif /*OEM_BARREL_H*/
