/*-----------------------------------------------------------------------------
 * TITLE: OEM_Charger.H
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

#ifndef OEM_CHARGER_H
#define OEM_CHARGER_H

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
#define SBC_C_T1                0x37	// Set Charger T1
#define SBC_C_T2                0x38	// Set Charger T2
#define SBC_C_PHOT_DBC          0x39	// Set Prochot Debounce
#define SBC_C_PHOT_DUR          0x3A	// Set Prochot Duration
#define SBC_C_AC_LIM2           0x3B	// Set Adapter Current Limit 2
#define SBC_C_CTRL2             0x3C	// Set Charge Control2
#define SBC_C_CTRL1             0x3D	// Set Charge Control1
#define SBC_C_MIN_CHG_V         0x3E	// Set Minimum Charging Voltage
#define SBC_C_INPUT_CURR        0x3F	// Set Adapter Current Limit (Input current)
#define SBC_C_AC_PHOT           0x47	// Set AC Prochot
#define SBC_C_DC_PHOT           0x48	// Set DC Prochot
#define SBC_C_MFID              0xFE	// Get Manufacturer ID
#define SBC_C_DeviceID          0xFF	// Get device ID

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
#define SCSTEP_FAIL                 0x03
#define SCSTEP_IDLE				    0x04

/*
 * ISL95522 0x37 T1 Duration
 */
#define ISL95522_0x37_Setting		0x0006

/*
 * ISL95522 0x38 T2 Duration
 */
#define ISL95522_0x38_Setting		0x0001

/*
 * ISL95522 0x39 Prochot Debounce Time
 */
#define ISL95522_0x39_Setting		0x0001

/*
 * ISL95522 0x3A Prochot Duration
 */
#define ISL95522_0x3A_Setting		0x0003

/*
 * ISL95522 0x3B Adapter Current Limit2
 */
#define ISL95522_0x3B_Setting		0x1000

/*
 * ISL95522 0x3C Control2
 */
#define ISL95522_0x3C_Setting		0x2000

/*
 * ISL95522 0x3D Control1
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

//#define BOOST_INPUT_CURRENT_RATIO			9000 // 90%
#define BOOST_INPUT_CURRENT_RATIO			9300 // 93%

#define SCStep_FailCounter          3       // Re-Try times of setting charger

/*
 * OTP setting , battery temperature definition
 */
#define T_SMB_ZeroConst             2732
#define T_SMB_N10                   T_SMB_ZeroConst-100
#define T_SMB_N5                    T_SMB_ZeroConst-50
#define T_SMB_0                     T_SMB_ZeroConst
#define T_SMB_5                     T_SMB_ZeroConst+50
#define T_SMB_10                    T_SMB_ZeroConst+100
#define T_SMB_15                    T_SMB_ZeroConst+150
#define T_SMB_40                    T_SMB_ZeroConst+400
#define T_SMB_44                    T_SMB_ZeroConst+440
#define T_SMB_45                    T_SMB_ZeroConst+450
#define T_SMB_46                    T_SMB_ZeroConst+460
#define T_SMB_48                    T_SMB_ZeroConst+480
#define T_SMB_49                    T_SMB_ZeroConst+490
#define T_SMB_495                   T_SMB_ZeroConst+495
#define T_SMB_50                    T_SMB_ZeroConst+500
#define T_SMB_51                    T_SMB_ZeroConst+510
#define T_SMB_52                    T_SMB_ZeroConst+520
#define T_SMB_53                    T_SMB_ZeroConst+530
#define T_SMB_535                   T_SMB_ZeroConst+535
#define T_SMB_54                    T_SMB_ZeroConst+540
#define T_SMB_55                    T_SMB_ZeroConst+550
#define T_SMB_56                    T_SMB_ZeroConst+560
#define T_SMB_57                    T_SMB_ZeroConst+570
#define T_SMB_58                    T_SMB_ZeroConst+580
#define T_SMB_59                    T_SMB_ZeroConst+590
#define T_SMB_594                   T_SMB_ZeroConst+594
#define T_SMB_60                    T_SMB_ZeroConst+600
#define T_SMB_605                   T_SMB_ZeroConst+605
#define T_SMB_61                    T_SMB_ZeroConst+610
#define T_SMB_615                   T_SMB_ZeroConst+615
#define T_SMB_62                    T_SMB_ZeroConst+620
#define T_SMB_63                    T_SMB_ZeroConst+630
#define T_SMB_65                    T_SMB_ZeroConst+650
#define T_SMB_66                    T_SMB_ZeroConst+660
#define T_SMB_67                    T_SMB_ZeroConst+670
#define T_SMB_68                    T_SMB_ZeroConst+680

/*
 * Battery Cell Selections for charging
 */
// [TODO]: 3 cells (0x3390, 13.2V) or 4 cells (0x44C0, 17.6V)
#define BatteryChargeVoltage_for_3Cell			0x3390		// Using 3-cell battery (13.2V)
#define BatteryChargeVoltage_for_4Cell			0x44C0		// Using 4-cell battery	(17.6V)
#define BatteryChargeVoltage_for_3Cell_FULL		0x32F8		// Using 3-cell battery (13.048V)

//#define DefaultSupportedBattery	BatteryChargeVoltage_for_3Cell	// [TODO] It is relied on battery cell choose
#define DefaultSupportedBattery	BatteryChargeVoltage_for_3Cell	// [TODO] It is relied on battery cell choose

#define T_PRECHG_OVP_LIMIT          15
#define T_FASTCHG_OVP_LIMIT         15
#define T_FASTCHG_UVP_LIMIT         15

#define AC_CURRENT_SENSE        10      /* The project AC current sense is 10mOhm */
#define DC_CURRENT_SENSE  	    10      /* The project DC current sense is 10mOhm */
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
#define AC_GAIN             	32      /* for define AC GAIN */
#define DC_GAIN             	32      /* for define DC GAIN */

#define VOLT_WUCHG_4S 	 		17400
#define VOLT_WUCHG_3S 	 		13050
#define VOLT_WUCHG_2S 	 		8700
#define VOLT_WUCHG_Intersil		9000	/* Wake up charge voltage for Intersil NVDC chargers with 2S battery */

#define CURR_WUCHG				((128  * (DC_CURRENT_SENSE))/DC_SENSE_BASE)
#define CURR_O2WUCHG			((2048 * (DC_CURRENT_SENSE))/DC_SENSE_BASE)
#define CURR_PRECHG  			((256  * (DC_CURRENT_SENSE))/DC_SENSE_BASE)
#define CURR_PRECHG_128     	((128  * (DC_CURRENT_SENSE))/DC_SENSE_BASE)
#define CURR_PRECHG_192     	((192  * (DC_CURRENT_SENSE))/DC_SENSE_BASE)
#define CURR_CHG_128        	((128  * (DC_CURRENT_SENSE))/DC_SENSE_BASE)
#define CURR_CHG_384     		((384  * (DC_CURRENT_SENSE))/DC_SENSE_BASE)
#define CURR_MAXCHG         	((6000 * (DC_CURRENT_SENSE))/DC_SENSE_BASE)

#if (BAT_CHARGER_SUPPORT)
	#define SMBUS_CHG_TABLE_SIZE 		18		/* Manual setting*/
#endif

extern void InitCharger(void);
extern void EnableConfigSmartCharger(void);
extern void DisableCharger(void);
extern void SetBarrelAdpOCP(void);
extern void ChargerMethod(void);
extern UINT8 RetryToSetCharger(void);
extern void ChargerManager(void);
extern void SetChargerFlowState(UINT8 charge_step);
extern void WakeUpChargeBattery(void);
extern void CheckTimerProtect(void);
extern void CheckFastChrgVoltage(void);
#endif /* OEM_CHARGER_H */
