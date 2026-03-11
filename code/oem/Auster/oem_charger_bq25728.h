/*-----------------------------------------------------------------------------
 * TITLE: OEM_Charger_drv.H
 *
 * BQ25728 v0.0.0.1
 *
 * Copyright (c) 1983-2019, Quanta Computer Corporation. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Insyde Software Corporation.
 *---------------------------------------------------------------------------*/

#ifndef OEM_CHARGER_BQ25728_H
#define OEM_CHARGER_BQ25728_H

#ifdef BQ25728
/********************************************
*
* Define smart charger command (BQ25728)
*
*******************************************/
/*
* Define SMBus device address
*/
#define Charger_Addr       	0x12        /* charger address */
#define Charger_SMBusCh     SMbusCh1    /* smart charger smbus channel */

#define SUP_ChargeOption0_S5

/*
* Define smart charger command (BQ25728)
*/
#define SBC_C_OPTION0		0x12	/* Set Charge Option #0 	*/
#define SBC_C_CHG_I         0x14	/* Set Charging Current 	*/
#define SBC_C_CHG_V         0x15	/* Set Charging Voltage 	*/
#define SBC_C_CHG_STA    	0x20	/* Set Charger Status	 	*/
#define SBC_C_PHOT_STA	    0x21	/* Set Prochot Status	 	*/

#define SBC_C_IIN_DPM       0x22	/* Set Input Current RO 	*/
#define SBC_C_ADC_VBUS      0x23	/* Set Input Voltage RO 	*/
#define SBC_C_ADC_IBAT	    0x24	/* Set Bat Chg/Dischg Current RO 	*/
#define SBC_C_ADC_IIN_CMP   0x25	/* Set Input Current/CMPIN voltage OR	 	*/
#define SBC_C_ADC_VSYS	    0x26	/* Set System Voltage/ Battery Voltage RO 	*/

#define SBC_C_OPTION1       0x30	/* Set Charge Option #1		*/
#define SBC_C_OPTION2       0x31	/* Set Charge Option #2 	*/
#define SBC_C_OPTION3       0x32	/* Set Charge Option #3		*/
#define SBC_C_PROC_OP1		0x33	/* Set PROCHOT Option #1	*/
#define SBC_C_PROC_OP2		0x34	/* Set PROCHOT Option #2	*/
#define SBC_C_ADC_OPTION2	0x35	/* Set ADC Option			*/
#define SBC_C_OPTION4       0x36	/* Set Charge Option #4		*/
#define SBC_C_V_A_P        	0x37	/* Set Vmin Active Proctection		*/
#define SBC_C_AUX_FUNC      0x40	/* Set Vmin AuxFunction		*/

#define SBC_C_OTG_CURR		0x3B	/* Set OTG Current			*/
#define SBC_C_OTG_VOLT      0x3C	/* Set OTG Output Voltage 	*/
#define SBC_C_INPUT_VOLT	0x3D	/* Set Input Voltage		*/
#define SBC_C_VSYS_MIN		0x3E	/* Set Min System Voltage	*/
#define SBC_C_INN_HOST		0x3F	/* Set Input Current Limit	*/

#define SBC_C_MFID          0xFE	/* Get Manufacturer ID		*/
#define SBC_C_DeviceID      0xFF	/* Get device ID            */

#define SBC_C_INPUT_CURR	SBC_C_IIN_DPM
/*
* Function Select/Define/Setting Table
*/
#define CHARGER_NVDC_SUPPORT		FALSE//TRUE
#if (PROJECT_PLATFORM == ENVY_HPT_GPT)
	#define VOLT_WUCHG 				    VOLT_WUCHG_2S	// CI04XL
	//#define VOLT_WUCHG 				    VOLT_WUCHG_4S	// HH04XL
#endif

/*
* Charger register Table
*/
/* smart charging control step */
#define SCSTEP_CHG_RD_REG           0x00
#define SCSTEP_CHG_WR_REG           0x01
#define SCSTEP_CHG_WR_REG_COMPLETE  0x02
#define SCSTEP_CHG_RB_REG			0x03
#define SCSTEP_CHG_RB_REG_COMPLETE	0x04
#define SCSTEP_FAIL                 0x05
#define SCSTEP_IDLE				    0x06


/*
* BQ25728 REG 0x3E Minimum System Voltage
*/

#define BQ25728_0x3E_Setting_4S1P_AC	0x7B00	// AC
#define BQ25728_0x3E_Setting_4S1P_DC	0x7B00	// DC
#define BQ25728_0x3E_Setting_4S1P_AC_DC	0x7B00	// AC+DC

#define BQ25728_0x3E_Setting_3S2P_AC	0x5C00
#define BQ25728_0x3E_Setting_3S2P_DC	0x5C00
#define BQ25728_0x3E_Setting_3S2P_AC_DC	0x5C00


#define BQ25728_0x3E_Setting_2S2P_AC		0x3C00
#define BQ25728_0x3E_Setting_2S2P_HPT_AC	0x3C00
#define BQ25728_0x3E_Setting_2S2P_GPT_AC	0x3C00

#define BQ25728_0x3E_Setting_2S2P_DC	0x3C00
#define BQ25728_0x3E_Setting_2S2P_AC_DC	0x3C00

#define REG3E_MSV_MASK				0x3F00
#if (PROJECT_PLATFORM == ENVY_HPT_GPT)
	#define BQ25728_0x3E_Setting_Init	BQ25728_0x3E_Setting_2S2P_AC

	//#define BQ25728_0x3E_Setting_Init	BQ25728_0x3E_Setting_4S1P
#endif
/*
* BQ25728 REG 0x14 Charge Current
*/
#define REG14_CC_MASK				0x1FC0

/*
* BQ25728 REG 0x15 Charge Voltage
*/
#define REG15_CV_MASK				0x41A0

/*
* BQ25728 REG 0x22 Input Current
*/
#define REG22_IC_MASK				0x1FC0


/*
* BQ25728 REG 0x12 Charge Option 0
*/

#define BQ25728_0x12_Setting_AC			0x064D

#define BQ25728_0x12_Setting_DC			0x064E
#define BQ25728_0x12_Setting_DC_S5		0x864E
#define BQ25728_0x12_Setting_AC_DC		0x064E

/*
* BQ25728 REG 0x30 Charge Option 1 (default 0x3300)
*/
#define BQ25728_0x30_Setting_AC			0xB620
#define BQ25728_0x30_Setting_DC			0xB720
#define BQ25728_0x30_Setting_AC_DC		0xB720

#define BQ25728_0x30_Setting_5_AC			0xBF24
#define BQ25728_0x30_Setting_5_DC			0xBF20
#define BQ25728_0x30_Setting_5_AC_DC		0xBF20

/*
* BQ25728 REG 0x31 Charge Option 2 (default 0x00B7)
*/
#if (PROJECT_PLATFORM == ENVY_HPT_GPT)
	#define BQ25728_0x31_Setting_AC			0x30B7
	#define BQ25728_0x31_Setting_DC			0x20B7
	#define BQ25728_0x31_Setting_AC_DC		0x20B7
#endif

/*
* BQ25728 REG 0x32 Charge Option 3 (default 0x0434)
*/
#define BQ25728_0x32_Setting_AC			0x0430
#define BQ25728_0x32_Setting_DC			0x0430
#define BQ25728_0x32_Setting_AC_DC		0x0430

/*
* BQ25728 REG 0x36 Charge Option 4
*/
#define BQ25728_0x36_Setting_AC			0x004C
#define BQ25728_0x36_Setting_DC			0x004C
#define BQ25728_0x36_Setting_AC_DC		0x004C

/*
* BQ25728 REG 0x20 Charge Sataus (default 0x0000)
*/
#define BQ25728_0x20_Setting_AC			0x8000
#define BQ25728_0x20_Setting_DC			0x8000
#define BQ25728_0x20_Setting_AC_DC		0x8000

/*
* BQ25728 REG 0x21 Prochot Status (default 0x)
*/
#define BQ25728_0x21_Setting_AC			0xB800
#define BQ25728_0x21_Setting_DC			0xB800
#define BQ25728_0x21_Setting_AC_DC		0xB800

/*
* BQ25728 REG 0x33 Prochot Option 0 (default 0x4A81)
*/

#define BQ25728_0x33_Setting_AC			0x006F
#define BQ25728_0x33_Setting_HPT_AC		0x006F
#define BQ25728_0x33_Setting_GPT_AC		0x006F

#define BQ25728_0x33_Setting_DC			0x028B
#define BQ25728_0x33_Setting_AC_DC		0x028B


/*
* RT9478CF REG 0x40 Prochot Status (default 0x8100)
*/
#define BQ25728_0x40_Setting_AC			0xE100
#define BQ25728_0x40_Setting_DC			0x8100
#define BQ25728_0x40_Setting_AC_DC		0x8100
#define BQ25728_0x40_Setting_Def		0x8100

/*
* BQ25728 REG 0xFE Input current
*/
#define CHG_ID_TI						0x0040
#define CHG_ID_RICHTEK					0x001E
/*
* BQ25728 REG 0x3F Input current
*/
#define BQ25728_InputRsense_5			100
#define BQ25728_InputRsense_10			50


// default
#define Bq25728_InputCurr_def			0x3A00	// 2900mA
// 140W & 100W
#if (PROJECT_PLATFORM == ENVY_HPT_GPT)
	#define Bq25728_InputCurr_100W_AC		0x6C00	// 5400mA
	//#define Bq25728_InputCurr_100W_AC		0x6400	// 5000mA
#endif
#define Bq25728_InputCurr_100W_S0		0x5900	// 4450mA
#define Bq25728_InputCurr_100W_S5		0x6300	// 4950mA
// 90W
#define Bq25728_InputCurr_90W_AC		0x6200	// 5000mA 	
#define Bq25728_InputCurr_90W_S0		0x5000	// 4000mA
#define Bq25728_InputCurr_90W_S5		0x5900	// 4450mA
// 65W
#define Bq25728_InputCurr_65W_20V_AC	0x4600	// 3500mA 	
#define Bq25728_InputCurr_65W_20V_S0	0x3A00	// 2900mA
#define Bq25728_InputCurr_65W_20V_S5	0x4000	// 3200mA
#define Bq25728_InputCurr_65W_15V_AC	0x5500	// 4250mA 	
#define Bq25728_InputCurr_65W_15V_S0	0x4D00	// 3850mA
#define Bq25728_InputCurr_65W_15V_S5	0x5600	// 4300mA
// 60W
#define Bq25728_InputCurr_60W_20V_AC	0x4100	// 3000mA
#define Bq25728_InputCurr_60W_20V_S0	0x3600	// 2700mA
#define Bq25728_InputCurr_60W_20V_S5	0x3A00	// 2900mA
#define Bq25728_InputCurr_60W_15V_AC	0x5000	// 4000mA
#define Bq25728_InputCurr_60W_15V_S0	0x4600	// 3500mA
#define Bq25728_InputCurr_60W_15V_S5	0x4E00	// 3900mA
// 45W
#define Bq25728_InputCurr_45W_20V_AC	0x3100	// 2450mA 	
#define Bq25728_InputCurr_45W_20V_S0	0x2800	// 2000mA
#define Bq25728_InputCurr_45W_20V_S5	0x2C00	// 2600mA
#define Bq25728_InputCurr_45W_15V_AC	0x4100	// 3250mA 	
#define Bq25728_InputCurr_45W_15V_S0	0x3600	// 2700mA
#define Bq25728_InputCurr_45W_15V_S5	0x3A00	// 2900mA
#define Bq25728_InputCurr_45W_12V_AC	0x4B00	// 3750mA 	
#define Bq25728_InputCurr_45W_12V_S0	0x4100	// 3250mA
#define Bq25728_InputCurr_45W_12V_S5	0x4B00	// 3750mA
// Only S5
#define Bq25728_InputCurr_30W_20V_S5	0x1900	// 1350mA
#define Bq25728_InputCurr_30W_15V_S5	0x2600	// 1800mA
#define Bq25728_InputCurr_30W_12V_S5	0x2D00	// 2250mA

#define Bq25728_InputCurr_15W_S5		0x3800	// 2800mA
#define Bq25728_InputCurr_5W_S5			0x1300	// 900mA

/*
* BQ25728 REG 0x34 Prochot Option 1	(default 0x41A0)
*/
#define BQ25728_0x34_Setting_AC			BQ25728_0x34_Setting_AC_2S
#define BQ25728_0x34_Setting_DC			0x3EBB
#define BQ25728_0x34_Setting_DC_4S		0x3EBB
#define BQ25728_0x34_Setting_DC_3S		0x4EBB
#define BQ25728_0x34_Setting_AC_DC_4S	0x3EBB
#define BQ25728_0x34_Setting_AC_DC_3S	0x4EBB

#define BQ25728_0x34_Setting_AC_2S		0x3ABF
#define BQ25728_0x34_Setting_DC_2S		0x4A3E
#define BQ25728_0x34_Setting_AC_DC_2S	0x4A3E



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
#define  SC_AC45_Limit2_L   	    0x68
#define  SC_AC45_Limit2_H   	    0x05
#define  SC_AC65_Limit2_L   	    0xD0
#define  SC_AC65_Limit2_H   	    0x07
#define  SC_AC90_Limit2_L   	    0x28
#define  SC_AC90_Limit2_H   	    0x0A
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
//#define BOOST_INPUT_CURRENT_RATIO			9300 // 93%
#define BOOST_INPUT_CURRENT_RATIO			10000 // 100%
#define BOOST_INPUT_CURRENT_RATIO_S5		10000 // 100%

#define SCStep_FailCounter          3       // Re-Try times of setting charger



#define T_PRECHG_OVP_LIMIT          15
#define T_FASTCHG_OVP_LIMIT         15
#define T_FASTCHG_UVP_LIMIT         15

#define AC_CURRENT_SENSE        10       /* The project AC current sense is 10mOhm */
#define AC_CURRENT_SENSE_PV		10
#define AC_CURRENT_SENSE_PVR	5

#define DC_CURRENT_SENSE  	    5       /* The project DC current sense is 10mOhm */
#define CHG_CURRENT_SENSE       10      /* The Project CHG current sense is 10mOhm */

/*
* The datasheet RS1 define sense is 20mOhm
* Use in Input Current, AC Protect, AC Current Limit 2
*/
#define AC_SENSE_BASE           10
/*
* The datasheet RS2 define sense is 10mOhm
* Use in Charging Current, DC Protect
*/
#define DC_SENSE_BASE           10
#define AC_GAIN             	20      /* IADPT_GAIN = 0 : 20, IADPT_GAIN = 0 : 40 */
#define DC_GAIN             	16      /* IBAT_GAIN = 0 : 8, IBAT_GAIN = 0 : 16  */

#define VOLT_WUCHG_4S 	 		16800
//define VOLT_WUCHG_3S 	 		13050
#define VOLT_WUCHG_3S 	 		12600
#define VOLT_WUCHG_2S 	 		8856
#define VOLT_WUCHG_Intersil		9000	/* Wake up charge voltage for Intersil NVDC chargers with 2S battery */

#define SBC_ChargeCurrent(x)	(( x * DC_CURRENT_SENSE)/DC_SENSE_BASE)
#define SBC_InputCurrent(x) 	(( x * AC_CURRENT_SENSE)/AC_SENSE_BASE)

//#define CURR_WUCHG				SBC_ChargeCurrent(128)
#define CURR_WUCHG				SBC_ChargeCurrent(256)
#define CURR_PRECHG  			SBC_ChargeCurrent(256)
#define CURR_PRECHG_128     	SBC_ChargeCurrent(128)
#define CURR_PRECHG_192     	SBC_ChargeCurrent(192)
#define CURR_CHG_128        	SBC_ChargeCurrent(128)
#define CURR_CHG_256        	SBC_ChargeCurrent(256)
#define CURR_CHG_384     		SBC_ChargeCurrent(384)

#if (PROJECT_PLATFORM == ENVY_HPT_GPT)
	#define CURR_MAXCHG         	SBC_ChargeCurrent(8810)	// CI04XL
	//#define CURR_MAXCHG         	SBC_ChargeCurrent(4450)	// HH04XL
#endif

#if (BAT_CHARGER_SUPPORT)
	#define SMBUS_CHG_TABLE_SIZE 		30		/* Manual setting*/
#endif


#define BQ25728_WATT_RATIO				10000		// 0.89
#if (PROJECT_PLATFORM == ENVY_HPT_GPT)
	//#define BQ25728_WATT_RATIO_AC			890			// 0.89
	#define BQ25728_WATT_RATIO_AC			1270		// 1.27
	#define BQ25728_WATT_RATIO_5m_AC		1280		// 1.28
#endif

#ifdef SUP_CHG_PTM_DIS
	#define CHG_PTM_DIS_CNT_LIMIT			5			// 5*100ms
#endif	//SUP_CHG_PTM_DIS

typedef struct BQ25728_InCurr_
{
	UINT16	BitNum;
	UINT16	CurrBase;
} BQ25728_InCurr_s;

extern void InitCharger(void);
extern void EnableConfigSmartCharger(void);
extern void DisableCharger(void);
extern void SetBarrelAdpOCP(void);
extern void ChargerMethod(void);
extern UINT8 RetryToSetCharger(void);
extern UINT16 BQ25728_Input_Current_Calc(UINT16 SysInputCurr);
#ifdef SUP_CHG_PTM_DIS
	extern void CHG_PTM_BAT_IN(void);
#endif	//SUP_CHG_PTM_DIS
#ifdef SUP_WA_LEARN_MODE
static inline BYTE is_charger_learning(void)
{
	return IS_MASK_SET(u16SBC_CHG_OPTION0, BIT5);
}


#endif	// (SUP_WA_LEARN_MODE)

#endif	/* end of BQ25728 */
#endif 	/* end of OEM_CHARGER_H */
