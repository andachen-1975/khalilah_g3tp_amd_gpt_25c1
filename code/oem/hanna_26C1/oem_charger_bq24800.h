/*-----------------------------------------------------------------------------
 * TITLE: OEM_Charger_drv.H
 *
 * ISL9238C v0.0.0.1
 *
 * Copyright (c) 1983-2019, Quanta Computer Corporation. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Insyde Software Corporation.
 *---------------------------------------------------------------------------*/

#ifndef OEM_CHARGER_BQ24800_H
#define OEM_CHARGER_BQ24800_H

#include "oem_project.h"

#ifdef BQ24800
	/********************************************
	*
	* Define smart charger command (BQ24800)
	*
	*******************************************/
	/*
	* Define SMBus device address
	*/
	#define Charger_Addr       	0x12        /* charger address */
	#define Charger_SMBusCh     SMbusCh1    /* smart charger smbus channel */

	/*
	* Define smart charger command (BQ24800)
	*/
	#define SBC_C_CHG_I         0x14	/* Set Charging Current 	*/
	#define SBC_C_CHG_V         0x15	/* Set Charging Voltage 	*/
	#define SBC_C_OPTION0       0x12	/* Set Charge Option #0		*/
	#define SBC_C_OPTION1       0x3B	/* Set Charge Option #1		*/
	#define SBC_C_OPTION2       0x38	/* Set Charge Option #2 	*/
	#define SBC_C_OPTION3       0x37	/* Set Charge Option #3		*/
	#define SBC_C_PROCHOT0      0x3C	/* Set Charge Prochot Option #0 */
	#define SBC_C_PROCHOT1 	    0x3D	/* Set Charge Prochot Option #1 */
	#define SBC_C_PROCHOT_STA   0x3A	/* Get Charge Prochot Status	*/
	#define SBC_C_DC_I      	0x39	/* Set Discharge Current	*/
	#define SBC_C_SYS_MIN_V     0x3E	/* Set Minimum Shystem Voltage 	*/
	#define SBC_C_INPUT_CURR    0x3F	// Set Adapter Current Limit (Input current)
	#define SBC_C_MFID          0xFE	// Get Manufacturer ID
	#define SBC_C_DeviceID      0xFF	// Get device ID

	/*
	* Function Select/Define/Setting Table
	*/
	#define CHARGER_NVDC_SUPPORT		FALSE//TRUE
	#define VOLT_WUCHG 				    VOLT_WUCHG_3S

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
	* BQ24800 REG 0x12 Charge Option #0
	* b[15] Low Power Mode Enable -
	*	0:disable
	*	1:enable
	* b[14:13] Watchdog Timer -
	*	00:disable
	*	01:5 sec
	*	10:88 sec
	*	11:175 sec [x]
	* b[9:8] Switching Frequency -
	*	00:600KHz
	*	01:800KHz [x]
	*	10:300KHz
	*	11:400KHz
	* b[5] Learning mode -
	*	0:Disable [x]
	*	1: enable
	* b[4] IADP Amplifier Gain -
	*	0:20x [x]
	*	1:40x
	* b[3] IDCHG Amplifier Gain -
	*	0:8x/
	*	1:16x [x]
	* b[0] Charge Inhibit -
	*	0:Enable charge [x]
	*	1:Inhibit Charge
	*/
	#define REG12_EN_LWPWR				BIT15
	#define REG12_WDTMR_ADJ_H			BIT14
	#define REG12_WDTMR_ADJ_L			BIT13
	#define REG12_PWM_FREQ_H			BIT9
	#define REG12_PWM_FREQ_L			BIT8
	#define REG12_EN_LEARN				BIT5
	#define REG12_IADP_GAIN				BIT4
	#define REG12_IDCHG_GAIN			BIT3
	#define REG12_CHRG_INHIBIT			BIT0
	#define BQ24800_0x12_Setting		0x6108

	/*
	* BQ24800 REG 0x3B Charge Option #1
	* b[15:14] Battery Depletion Threshold -
	*	00:60%(2.52V/4.2V)
	* 	01:64%(2.69V/4.2V)
	*	10:68%(2.86V/4.2V)
	*	11:72%(3.02V/4.2V) [x]
	* b[13:12] RAC and RSR Ratio -
	*	00:1:1 [x]
	*	01:2:1
	*	10:1:2
	* b[11] IDCHG Buffer Enable -
	*	0:Disable [x]
	*	1:Enable
	* b[10] PMON Buffer Enable -
	*	0:Disable [x]
	*	1:Enable
	* b[9] PMON Gain - Ratio of PMON output current vs total input and battery power
	*	0:0.25uA/W(10mOhm)
	*	1:1uA/W(10mOhm)
	* b[7] Independent Comparator Reference -
	*	0:2.3V [x]
	*	1:1.2V
	* b[6] Independent Comparator Polarity -
	*	0:CMPOUT=Lo when CMPIN > threshold [x]
	*	1:CMPOUT=Hi when CMPIN > threshold
	* b[5:4] Independent Comparator Deglitch Time -
	*	00:Disable
	*	01:1us
	*	10:2ms [x]
	*	11:5sec
	* b[3] Power Path Latch-off Enable - when independent comparator is triggered
	*	0:no power path latch off [x]
	*	1:power path latch off
	* b[1] Discharge SRN for Shipping Mode - Discharge SRN pin for 140 ms with minimum 5-mA current
	*	0:Discharge mode [x]
	*	1:enable discharge mode
	*/
	#define REG3B_BAT_DEPL_VTH_H		BIT15
	#define REG3B_BAT_DEPL_VTH_L		BIT14
	#define REG3B_RSNS_RATIO_H			BIT13
	#define REG3B_RSNS_RATIO_L			BIT12
	#define REG3B_EN_IDCHG				BIT11
	#define REG3B_EN_PMON				BIT10
	#define REG3B_PMON_RATIO			BIT9
	#define REG3B_CMP_REF				BIT7
	#define REG3B_CMP_POL				BIT6
	#define REG3B_CMP_DEG_H				BIT5
	#define REG3B_CMP_DEG_L				BIT4
	#define REG3B_EN_FET_LATCHOFF		BIT3
	#define REG3B_EN_SHIP_DCHG			BIT1
	#define BQ24800_0x3B_Setting		0xC200

	/*
	* BQ24800 REG 0x38 Charge Option #2
	* b[15] Peak Power Mode Over-load Time Tovld -
	*	00:1ms [x]
	*	01:2mS
	*	10:5ms
	*	11:10ms
	* b[13] Peak Power Mode Enable -
	*	0:Disable [x]
	*	1:Enable
	* b[9:8] Peak Power Mode Cycle Time Tcycle - [
	*	00:20ms [x]
	*	01:40ms
	*	10:80ms
	*	11:2sec
	*	Relax time is Tcycle - Tovld
	* b[7] External Current Limit Enable -
	*	0:current limit by REG 0x14 and 0x39
	*	1:current limit ILM pin and REG [x]
	* b[6] Battery Only Boost Mode Enable -
	*	0:Disable [x]
	*	1:Enable
	* b[5] System Regulation Voltage in Battery Only Boost Mode -
	*	0:1.5V+Vsysmin [x]
	*	1:2.3V+Vsysmin
	*/
	#define REG38_PKPWR_TOVLD_H			BIT15
	#define REG38_PKPWR_TOVLD_L			BIT14
	#define REG38_EN_PKPWR				BIT13
	#define REG38_PKPWR_TMAX_H			BIT9
	#define REG38_PKPWR_TMAX_L			BIT8
	#define REG38_EN_EXTILIM			BIT7
	#define REG38_EN_BATT_BOOST			BIT6
	#define REG38_VBOOST				BIT5
	#define BQ24800_0x38_Setting		0x0000

	/*
	* BQ24800 REG 0x37 Charge Option #3
	* b[15] Discharge Current Regulation Enable -
	*	0:Disable [x]
	*	1:Enable
	* b[13] ACDRV Disable -
	*	0:ACFET/RBFET control based on "System Power Selection" [x]
	*	1:Turn off ACFET/RBFET
	* b[12] ACOK Deglitch Time for Primary Input
	*	0:ACOK rising edge deglitch time 150ms
	* 	1:ACOK rising edge deglitch time 1.3 sec [x]
	* b[11] Adapter Present Indicator
	*	0:AC adapter is not present
	*	1:AC adapter is present
	* b[10] ACOC Enable - ACOC protection threshold by monitoring ACP_ACN voltage
	*	0: Disable [x]
	*	1: Enable
	* b[9] ACOC Limit - ACOC protection threshold by monitoring ACP_ACN voltage
	*	0:125% ILIM2 [x]
	*	1:200% ILIM2
	* b[8] PKPWR_ENCHRG - Allow battery charging during peak power TMAX cycle
	*	0:Disable [x]
	*	1:Enable
	* b[7] HSFET VDS Threshold - MOSFET/inductor short protection by monitoring ACN to PHASE voltage
	*	0:Disable [x]
	*	1:750mV
	* b[6] LSFET VDS Threshold - MOSFET/inductor short protection by monitoring PHASE to GND voltage
	* 	0:Disable
	*	1:250mV
	* b[5] Hybrid Power Boost Mode Entry Threshold
	*	0:107%
	* 	1:104%
	* b[4:3] Fast DPM Deglitch Time - Response time from system current exceeding
	* Fast DPM Threshold to battery discharge in boost mode
	* 	00:150us
	*	01:250us
	*	1X:50us
	* b[2] Hybrid Power Boost Mode Enable
	*	0:Disable [x]
	*	1:Enable
	* b[1] Boost Mode Indication -
	*	0:not in hybird power boost
	*	1:in hybird power boost
	* b[0] Hybrid Power Boost Mode Exit Threshold
	*	0:93% [x]
	*	1:96%
	*/
	#define REG37_EN_IDCHG_REG			BIT15
	#define REG37_ACDRV_OFF				BIT13
	#define REG37_ACOK_DEG				BIT12
	#define REG37_ACOK_STAT				BIT11
	#define REG37_EN_ACOC				BIT10
	#define REG37_ACOC_VTH				BIT9
	#define REG37_PKPWR_ENCHRG			BIT8
	#define REG37_IFAULT_HI				BIT7
	#define REG37_IFAULT_LO				BIT6
	#define REG37_FDPDM_RISE			BIT5
	#define REG37_FDPM_DEG_H			BIT4
	#define REG37_FDPM_DEG_L			BIT3
	#define REG37_EN_HYBRID_BOOST		BIT2
	#define REG37_BOOST_STAT			BIT1
	#define REG37_FPDM_FALL				BIT0
	#if (PROJECT_PLATFORM == G3WA_ARL_HXR)
		#define BQ24800_0x37_Setting		0x1A60
	#else
		#define BQ24800_0x37_Setting		0x1A40
	#endif

	/*
	* BQ24800 REG 0x3C PROCHOT Option #0
	* b[14:11] Peak Adapter Current Limit - ILIM2 threshold as percentage of DPM in REG0x3F().
	*	0001:110% (+5%)
	*	1001:150% (+10%) [x]
	* 	1100:180%
	*	1101:200%
	*	1110:200%
	*	1111:250%
	* b[10:9] ICRIT Deglitch Time -
	*	00:10us
	*	01:100us [x]
	*	10:400us
	*	11:800us
	* b[7:6] Battery Voltage Threshold - Battery voltage threshold to trigger PROCHOT.
	*	00:5.75V
	*	01:6V [x]
	*	10:6.25V
	*	11:6.50V
	* b[5] PROCHOT Pulse Extension Enable - When pulse extension is enabled,
	* keep PROCHOT pin voltage low until host write 0x3C[2] = 0.
	*	0:Disabl [x]
	*	1:Enable
	* b[4:3] PROCHOT Pulse Width
	*	00:100us
	*	01:1ms
	*	10:10ms [x]
	*	11:5ms
	* b[2] PROCHOT Pulse Clear
	*	0:Clear PROCHOT pulse and drive PROCHOT pin HIGH
	* 	1:Idle
	* b[1] INOM Deglitch Time - Maximum INOM deglitch time
	*	0:1ms [x]
	*	1:15ms
	* b[0] INOM Threshold - INOM current threshold as percentage of DPM in REG0x3F().
	*	0:110% [x]
	*	1:106%
	*/
	#define REG3C_ILIM2_VTH_B3			BIT14
	#define REG3C_ILIM2_VTH_B2			BIT13
	#define REG3C_ILIM2_VTH_B1			BIT12
	#define REG3C_ILIM2_VTH_B0			BIT11
	#define REG3C_ICRIT_DEG_H			BIT10
	#define REG3C_ICRIT_DEG_L			BIT9
	#define REG3C_VBATT_VTH_H			BIT7
	#define REG3C_VBATT_VTH_L			BIT6
	#define REG3C_EN_PROCHOT_EX			BIT5
	#define REG3C_PROCHOT_WIDTH_H		BIT4
	#define REG3C_PROCHOT_WIDTH_L		BIT3
	#define REG3C_PROCHOT_CLEAR			BIT2
	#define REG3C_INOM_DEG				BIT1
	#define REG3C_INOM_VTH				BIT0
	#define BQ24800_0x3C_Setting_Init	0x7254
	#define BQ24800_0x3C_Setting_45W	0x5254
	#define BQ24800_0x3C_Setting_65W	0x5254
	#define BQ24800_0x3C_Setting_90W	0x4A54
	#define BQ24800_0x3C_Setting_120W	0x3A54
	#define BQ24800_0x3C_Setting_135W	0x4A54
	#define BQ24800_0x3C_Setting_150W	0x3A54
	#define BQ24800_0x3C_Setting_180W	0x3A54		// NEED TO CHECK 0618 ???
	#define BQ24800_0x3C_Setting_200W	0x5A54
	#define BQ24800_0x3C_Setting_230W	0x5A54
	#if (PROJECT_PLATFORM == G3WB_PTL_H)
		#define BQ24800_0x3C_Setting_280W	0x6254
		#define BQ24800_0x3C_Setting_330W	0x5A54
	#else
		#define BQ24800_0x3C_Setting_280W	0x5A54
		#define BQ24800_0x3C_Setting_330W	0x5254
	#endif

	#define BQ24800_0x3C_Setting_PD_45W		0x1254
	#define BQ24800_0x3C_Setting_PD_65W		0x0A54
	#define BQ24800_0x3C_Setting_PD_90W		0x4A54
	//#define BQ24800_0x3C_Setting_PD_100W	0x4A54
	#define BQ24800_0x3C_Setting_PD_100W	0x0A54

	/*
	* BQ24800 REG 0x3D PROCHOT Option #1
	* b[15:10] IDCHG Threshold - 0A ~ 32.256A and unit 512mA
	* b[9:8] IDCHG Deglitch Time -
	*	00:1.6ms
	*	01:100us [x]
	*	10:6ms
	*	11:12ms
	* b[6:0] PROCHOT Profile Enable -
	*	b[6]:Independent comparator
	*	b[5]:ICRIT
	*	b[4]:INOM
	*	b[3]:IDCHG
	*	b[2]:VBATT
	*	b[1]:BATPRES
	*	b[0]:ACOK
	*/
	#define REG3D_IDCHG_VTH_B5			BIT15
	#define REG3D_IDCHG_VTH_B4			BIT14
	#define REG3D_IDCHG_VTH_B3			BIT13
	#define REG3D_IDCHG_VTH_B2			BIT12
	#define REG3D_IDCHG_VTH_B1			BIT11
	#define REG3D_IDCHG_VTH_B0			BIT10
	#define REG3D_IDCHG_DEG_H			BIT9
	#define REG3D_IDCHG_DEG_L			BIT8
	#define REG3D_PROCHOT_PROFILE_B6	BIT6
	#define REG3D_PROCHOT_PROFILE_B5	BIT5
	#define REG3D_PROCHOT_PROFILE_B4	BIT4
	#define REG3D_PROCHOT_PROFILE_B3	BIT3
	#define REG3D_PROCHOT_PROFILE_B2	BIT2
	#define REG3D_PROCHOT_PROFILE_B1	BIT1
	#define REG3D_PROCHOT_PROFILE_B0	BIT0
	#define BQ24800_0x3D_Setting_Init	BQ24800_0x3D_Setting_4S1P
	//#define BQ24800_0x3D_Setting_4S1P	0x312B
	//#define BQ24800_0x3D_Setting_3S2P	0x392B
	#define BQ24800_0x3D_Setting_4S1P	0x302B	/* DC prochot debounce time change from 100us to 1.6ms */
	#define BQ24800_0x3D_Setting_3S2P	0x382B	/* DC prochot debounce time change from 100us to 1.6ms */

	/*
	* BQ24800 REG 0x3A PROCHOT Status
	* b[6:0] PROCHOT Profile Enable -
	*	b[6]:Independent comparator
	*	b[5]:ICRIT
	*	b[4]:INOM
	*	b[3]:IDCHG
	*	b[2]:VBATT
	*	b[1]:BATPRES
	*	b[0]:ACOK
	*/


	/*
	* BQ24800 REG 0x3E Minimum System Voltage
	*/
	#define BQ24800_0x3E_Setting_Init	BQ24800_0x3E_Setting_3S2P
	#define BQ24800_0x3E_Setting_4S1P	0x2F00
	#define BQ24800_0x3E_Setting_3S2P	0x2300
	#define BQ24800_0x3E_Setting_2S1P	0x1700
	#define REG3E_MSV_MASK				0x3F00
	/*
	* BQ24800 REG 0x14 Charge Current
	*/
	#define REG14_CC_MASK				0x1FC0

	/*
	* BQ24800 REG 0x15 Charge Voltage
	*/
	#define REG15_CV_MASK				0x7FF0

	/*
	* BQ24800 REG 0x3F Input Current
	*/
	#define BQ24800_0x3F_Setting_Init	0x0A00
	#define REG3F_IC_MASK				0x1FC0

	/*
	* BQ24800 REG 0x39 Discharge Current
	*/
	#define BQ24800_0x39_Setting		0x7E00	/* 6144mA */
	#define REG39_DC_MASK				0x7E00

	/*
	* BQ24800 REG 0x39 Discharge Current
	*/
	#define ISL95522_0x3D_Setting_ACS0		0x5C4C
	#define ISL95522_0x3D_Setting_ACS5		0x5C4C
	#define ISL95522_0x3D_Setting_DCS0		0x4C4C
	#define ISL95522_0x3D_Setting_DCS5		0x4C0C
	#define ISL95522_0x3D_Setting_AC_DCS0	0x584C
	#define ISL95522_0x3D_Setting_AC_DCS5	0x584C

	/*
	* ISL95522 0x3E MinChargeVoltage
	*/
	#define ISL95522_0x3E_Setting		0x2300

	/*
	* ISL95522 0x47 AC Prochot
	*/
	#define ISL95522_0x47_Setting_45W		0x0E00
	#define ISL95522_0x47_Setting_65W		0x1880
	#define ISL95522_0x47_Setting_90W		0x1C80
	#define ISL95522_0x47_Setting_Default	0x1800

	/*
	* ISL95522 0x48 DC Prochot
	*/
	#define ISL95522_0x48_Setting		0x1F00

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
	#if (PROJECT_PLATFORM == G3WB_PTL_H)
		#define BOOST_INPUT_CURRENT_RATIO			8900 // 89%
	#else
		#define BOOST_INPUT_CURRENT_RATIO			9500 // 95%
	#endif

	#define SCStep_FailCounter          3       // Re-Try times of setting charger



	#define T_PRECHG_OVP_LIMIT          15
	#define T_FASTCHG_OVP_LIMIT         15
	#define T_FASTCHG_UVP_LIMIT         15

	#define AC_CURRENT_SENSE        5       /* The project AC current sense is 10mOhm */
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
	#define AC_GAIN             	20      /* for define AC GAIN */
	#define DC_GAIN             	16      /* for define DC GAIN */

	#define VOLT_WUCHG_4S 	 		17600
	//define VOLT_WUCHG_3S 	 		13050
	#define VOLT_WUCHG_3S 	 		13296
	#define VOLT_WUCHG_2S 	 		8700
	#define VOLT_WUCHG_Intersil		9000	/* Wake up charge voltage for Intersil NVDC chargers with 2S battery */

	#define SBC_ChargeCurrent(x)	(( x * DC_CURRENT_SENSE)/DC_SENSE_BASE)
	#define SBC_InputCurrent(x)		(( x * AC_CURRENT_SENSE)/AC_SENSE_BASE)

	//#define CURR_WUCHG				SBC_ChargeCurrent(128)
	#define CURR_WUCHG				SBC_ChargeCurrent(256)
	#define CURR_PRECHG 			SBC_ChargeCurrent(256)
	#define CURR_PRECHG_128 		SBC_ChargeCurrent(128)
	#define CURR_PRECHG_192 		SBC_ChargeCurrent(192)
	#define CURR_CHG_128			SBC_ChargeCurrent(128)
	#define CURR_CHG_256			SBC_ChargeCurrent(256)
	#define CURR_CHG_384			SBC_ChargeCurrent(384)
	#define CURR_MAXCHG 			SBC_ChargeCurrent(8192)

	#define CURR_MINCHG 			0x0080	/* No need to codsider R-Sense */

	#if (BAT_CHARGER_SUPPORT)
		#define SMBUS_CHG_TABLE_SIZE 		20		/* Manual setting*/
	#endif

	extern void InitCharger(void);
	extern void EnableConfigSmartCharger(void);
	extern void DisableCharger(void);
	extern void SetBarrelAdpOCP(void);
	extern void ChargerMethod(void);
	extern UINT8 RetryToSetCharger(void);

#endif	/* end of ISL95522 */
#endif 	/* end of OEM_CHARGER_H */
