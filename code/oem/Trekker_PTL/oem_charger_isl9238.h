/*-----------------------------------------------------------------------------
 * TITLE: OEM_Charger_drv.H
 *
 * ISL9238 v0.0.0.1
 *
 * Copyright (c) 1983-2019, Quanta Computer Corporation. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Insyde Software Corporation.
 *---------------------------------------------------------------------------*/

#ifndef OEM_CHARGER_ISL9238_H
#define OEM_CHARGER_ISL9238_H

#ifdef ISL9238
/********************************************
*
* Define smart charger command (ISL9238)
*
*******************************************/
/*
* Define SMBus device address
*/
#define Charger_Addr                0x12        /* charger address */
#define Charger_SMBusCh             SMbusCh1    /* smart charger smbus channel */

/*
* Define smart charger command (ISL9238)
*/
#define SBC_C_CHG_I             0x14	// Set Charging Current
#define SBC_C_CHG_V             0x15	// Set Charging Voltage
#define SBC_C_CTRL7             0x38	// Set Charge Control7
#define SBC_C_CTRL0             0x39	// Set Charge Control0
#define SBC_C_INFO1             0x3A	// Set Charge Infomation1
#define SBC_C_AC_LIM2           0x3B	// Set Adapter Current Limit 2
#define SBC_C_CTRL1             0x3C	// Set Charge Control1
#define SBC_C_CTRL2             0x3D	// Set Charge Control2
#define SBC_C_MIN_CHG_V         0x3E	// Set Minimum Charging Voltage
#define SBC_C_INPUT_CURR        0x3F	// Set Adapter Current Limit (Input current)
#define SBC_C_ACOK_Ref        	0x40	// Set ACOK Reference
#define SBC_C_CTRL6             0x43	// Set Charge Control6
#define SBC_C_AC_PHOT           0x47	// Set AC Prochot
#define SBC_C_DC_PHOT           0x48	// Set DC Prochot
#define SBC_C_OTG_CURR			0x49	// Set OTG Current
#define SBC_C_OTG_VOLT      	0x4A	// Set OTG Output Voltage
#define SBC_C_VIN_VOLT			0x4B	// Set OTG Output Current
#define SBC_C_CTRL3             0x4C	// Set Charge Control3
#define SBC_C_INFO2             0x4D	// Set Charge Infomation2
#define SBC_C_CTRL4             0x4E	// Set Charge Control4
#define SBC_C_CTRL5             0x4E	// Set Charge Control5

#define SBC_C_ADC_NTC           0x80	// Set ADC NTC/GP
#define SBC_C_ADC_VBAT			0x81	// Set ADC VBAT
#define SBC_C_ADC_TJ      		0x82	// Set ADC TJ
#define SBC_C_ADC_IADP			0x83	// Set ADC IADP
#define SBC_C_ADC_DC            0x84	// Set ADC DC
#define SBC_C_ADC_CC			0x85	// Set ADC CC
#define SBC_C_ADC_VSYS      	0x86	// Set ADC VSYS
#define SBC_C_ADC_VIN			0x87	// Set ADC VIN
#define SBC_C_INFO3             0x90	// Set Charge Infomation3
#define SBC_C_INFO4             0x91	// Set Charge Infomation4
#define SBC_C_MFID              0xFE	// Get Manufacturer ID
#define SBC_C_DeviceID          0xFF	// Get device ID

/*
* Function Select/Define/Setting Table
*/
#define CHARGER_NVDC_SUPPORT		FALSE//TRUE
#define VOLT_WUCHG 				    VOLT_WUCHG_4S
#define CHG_VOLT_Def 				0x44C0	// HH04XL
/*
* Charger register Table
*/
/* smart charging control step */
#define SCSTEP_CHG_RD_REG           0x00
#define SCSTEP_CHG_WR_REG           0x01
#define SCSTEP_CHG_WR_REG_COMPLETE  0x02
#define SCSTEP_FAIL                 0x03
#define SCSTEP_IDLE				    0x04


/*
* ISL95522 0x39 Prochot Debounce Time
*/
//#define ISL95522_0x39_Setting		0x0001

/*
* ISL95522 0x3A Prochot Duration
*/
//#define ISL95522_0x3A_Setting		0x1812

/*
* ISL9238 0x3B Adapter Current Limit2
*/
#define ISL9238_0x3B_Setting		0x1000

/*
* ISL9238 0x3C Control1
*/
#define ISL9238_0x3C_Setting_AC			0x0203
#define ISL9238_0x3C_Setting_DC			0x021B
#define ISL9238_0x3C_Setting_DC_S5		0x0213
#define ISL9238_0x3C_Setting_AC_DC_S5	0x0203
#define ISL9238_0x3C_Setting_AC_DC_S0	0x020B

/*
* ISL9238 0x3D Control2
*/
#define ISL9238_0x3D_Setting_AC			0x6200
#define ISL9238_0x3D_Setting_DC			0x6200
#if (PROJECT_PLATFORM == ENVY_PTL_DIS)
	#define ISL9238_0x3D_Setting_AC_DC		0x6400
#else
	#define ISL9238_0x3D_Setting_AC_DC		0x6200
#endif
/*
* ISL9238 0x4C Control3
*/
#define ISL9238_0x4C_Setting_AC			0xC380
#define ISL9238_0x4C_Setting_DC			0xC388
#define ISL9238_0x4C_Setting_AC_DC		0xC380

/*
* ISL9238 0x4E Control4
*/
#define ISL9238_0x4E_Setting_AC			0x0000
#define ISL9238_0x4E_Setting_DC			0x0000
#define ISL9238_0x4E_Setting_AC_DC		0x0000

/*
* ISL9238 0x38 Control7
*/
#define ISL9238_0x38_Setting_AC			0x0000
#define ISL9238_0x38_Setting_DC			0x0000
#define ISL9238_0x38_Setting_AC_DC		0x0000
/*
* ISL9238 0x39 Control7
*/
#define ISL9238_0x39_Setting			0x0000

/*
* ISL9238 0x3A Information Register
*/
#define ISL9238_0x3A_Setting			0x0000

/*
* ISL9238 0x40 ACOK Reference
*/
#define ISL9238_0x40_Setting_AC			0x0000
#define ISL9238_0x40_Setting_DC			0x0000
#define ISL9238_0x40_Setting_AC_DC		0x0000

#ifdef SUP_WA_ACOK_Ref
	#define ISL9238_0x40_def				0x0000
	#define ISL9238_0x40_20V				0x2D40
	#define ISL9238_0x40_15V				0x21C0
	#define ISL9238_0x40_12V				0x1B40
	#define ISL9238_0x40_9V					0x1480
	#define ISL9238_0x40_5V					0x0B40
#endif // SUP_WA_ACOK_Ref

/*
* ISL9238 0x3E MinChargeVoltage
*/
#define ISL9238_0x3E_Setting_4Cell			0x3000
#define ISL9238_0x3E_Setting_3Cell			0x2400

/*
* ISL9238 0x47 AC Prochot
*/
#define ISL9238_0x47_Setting_45W		0x0600
#define ISL9238_0x47_Setting_65W		0x0600
#define ISL9238_0x47_Setting_90W		0x0880
#define ISL9238_0x47_Setting_100W		0x1800
#define ISL9238_0x47_Setting_Default	0x0600

/*
* ISL9238 0x47 AC Prochot For PD
*/
//#define ISL9238_AC_ProcHot_Ratio		1.25
#if (PROJECT_PLATFORM == ENVY_PTL_DIS)
	#define ISL9238_AC_ProcHot_Ratio_100W	1.25
	#define ISL9238_AC_ProcHot_Ratio		1.20
#else
	#define ISL9238_AC_ProcHot_Ratio		1.08
#endif
/*
* ISL9238 0x48 DC Prochot
*/

#define ISL9238_0x48_Setting_3S2P		0x1C00
#define ISL9238_0x48_Setting_4S1P		0x1600

/*
* 0x47 AC Prochot# ISL9238C
*/
#define  SC_AC45_Prochot_L   	    0x80
#define  SC_AC45_Prochot_H   	    0x06
#define  SC_AC65_Prochot_L   	    0x80
#define  SC_AC65_Prochot_H   	    0x09
#define  SC_AC90_Prochot_L   	    0x80
#define  SC_AC90_Prochot_H   	    0x0C
#define  SC_AC120_Prochot_L   	    0x80
#define  SC_AC120_Prochot_H   	    0x0F
#define  SC_AC135_Prochot_L   	    0x80
#define  SC_AC135_Prochot_H   	    0x13
#define  SC_AC150_Prochot_L   	    0x80
#define  SC_AC150_Prochot_H   	    0x13
//-----------------------------------
#define  SC_AC180_Prochot_L   	    0x80
#define  SC_AC180_Prochot_H   	    0x13
#define  SC_AC200_Prochot_L   	    0x80
#define  SC_AC200_Prochot_H   	    0x13
#define  SC_AC230_Prochot_L   	    0x80
#define  SC_AC230_Prochot_H   	    0x13
#define  SC_AC330_Prochot_L   	    0x80
#define  SC_AC330_Prochot_H   	    0x13

/* OPP */
//#define DEFAULT_CHARGE_AC_PROCHOT   (6912 * ( AC_CURRENT_SENSE/AC_SENSE_BASE))
/* G7HG */
#define DEFAULT_CHARGE_AC_PROCHOT   0xD80

/*
* 0x3B AC AC Limit2 ISL9238C
*/
#define  SC_AC45_Limit2_L   	    0xB8
#define  SC_AC45_Limit2_H   	    0x05
#define  SC_AC65_Limit2_L   	    0x40
#define  SC_AC65_Limit2_H   	    0x06
#define  SC_AC90_Limit2_L   	    0xB0
#define  SC_AC90_Limit2_H   	    0x08
#define  SC_AC100_Limit2_L   	    0xA8
#define  SC_AC100_Limit2_H   	    0x09
#define  SC_AC120_Limit2_L   	    0x80
#define  SC_AC120_Limit2_H   	    0x0C
#define  SC_AC135_Limit2_L   	    0xA0
#define  SC_AC135_Limit2_H   	    0x0F
#define  SC_AC150_Limit2_L   	    0xA0
#define  SC_AC150_Limit2_H   	    0x0F
//------------------------------------
#define  SC_AC180_Limit2_L   	    0x80
#define  SC_AC180_Limit2_H   	    0x0C
#define  SC_AC200_Limit2_L   	    0xA0
#define  SC_AC200_Limit2_H   	    0x0F
#define  SC_AC230_Limit2_L   	    0xA0
#define  SC_AC230_Limit2_H   	    0x0F
#define  SC_AC330_Limit2_L   	    0xA0
#define  SC_AC330_Limit2_H   	    0x0F

/* OPP */
//#define DEFAULT_CHARGE_DC_PROCHOT   (8192 * ( DC_CURRENT_SENSE/DC_SENSE_BASE))
/* G7HG */
#define DEFAULT_CHARGE_DC_PROCHOT   0x1000

//#define BOOST_INPUT_CURRENT_RATIO 		9000 // 90%
//#define BOOST_INPUT_CURRENT_RATIO			9400 // 93%
#define BOOST_INPUT_CURRENT_RATIO			8900 // 89%

#define SCStep_FailCounter          3       // Re-Try times of setting charger



#define T_PRECHG_OVP_LIMIT          15
#define T_FASTCHG_OVP_LIMIT         15
#define T_FASTCHG_UVP_LIMIT         15

#define AC_CURRENT_SENSE        10      /* The project AC current sense is 10mOhm */
#define DC_CURRENT_SENSE  	    5       /* The project DC current sense is 10mOhm */
#define CHG_CURRENT_SENSE       10      /* The Project CHG current sense is 10mOhm */

/*
* The datasheet RS1 define sense is 20mOhm
* Use in Input Current, AC Protect, AC Current Limit 2
*/
#define AC_SENSE_BASE           20
/*
* The datasheet RS2 define sense is 10mOhm
* Use in Charging Current, DC Protect
*/
#define DC_SENSE_BASE           10

#define AC_GAIN             	18      /* for define AC GAIN */
#define DC_GAIN             	18      /* for define DC GAIN */

#define VOLT_WUCHG_4S 	 		17600
#define VOLT_WUCHG_3S 	 		13200
#define VOLT_WUCHG_2S 	 		8700
#define VOLT_WUCHG_Intersil		9000	/* Wake up charge voltage for Intersil NVDC chargers with 2S battery */

#define SBC_ChargeCurrent(x)	(( x * DC_CURRENT_SENSE)/DC_SENSE_BASE)
#define SBC_InputCurrent(x) 	(( x * AC_CURRENT_SENSE)/AC_SENSE_BASE)

#define CURR_WUCHG				SBC_ChargeCurrent(128)
#define CURR_O2WUCHG			SBC_ChargeCurrent(2048)
#define CURR_PRECHG 			SBC_ChargeCurrent(256)
#define CURR_PRECHG_128 		SBC_ChargeCurrent(128)
#define CURR_PRECHG_192 		SBC_ChargeCurrent(192)
#define CURR_CHG_128			SBC_ChargeCurrent(128)
#define CURR_CHG_384			SBC_ChargeCurrent(384)
#define CURR_MAXCHG 			SBC_ChargeCurrent(6000)

#if (BAT_CHARGER_SUPPORT)
	#define SMBUS_CHG_TABLE_SIZE 		26		/* Manual setting*/
#endif

extern void InitCharger(void);
extern void EnableConfigSmartCharger(void);
extern void DisableCharger(void);
extern void SetBarrelAdpOCP(void);
extern void ChargerMethod(void);
extern UINT8 RetryToSetCharger(void);
#ifdef SUP_WA_LEARN_MODE
static inline BYTE is_charger_learning(void)
{
	return IS_MASK_SET(u16SBC_Control1, BIT12);
}
#endif	// (SUP_WA_LEARN_MODE)
#ifdef SUP_WA_LEARN_MODE_2
static inline BYTE is_charger_learning(void)
{
	return IS_MASK_SET(u16SBC_Control1, BIT12);
}
extern void SET_CHARGER_LEARNING(void);
#endif // (SUP_WA_LEARN_MODE_2)
#endif	/* end of ISL9238 */
#endif 	/* end of OEM_CHARGER_H */

