/*
 * TITLE: OEM_ADC.H - OEM_ADC.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_ADC_H
#define OEM_ADC_H

/*
 * The function of scaning ADC input
 */
#define ADCChannel_0     0x80
#define ADCChannel_1     0x81
#define ADCChannel_2     0x82
#define ADCChannel_3     0x83
#define ADCChannel_4     0x84
#define ADCChannel_5     0x85
#define ADCChannel_6     0x86
#define ADCChannel_7     0x87

/*
 * Define used ADC channel
 * Note :
 *      If the project doesn't use the channel. Please mark the define.
 */

#define FixCh1          ADCChannel_1   	 // Save to Fix_ADCAvg1	(switchable)
#define FixCh2          ADCChannel_2    // Save to Fix_ADCAvg2	(switchable)
#define FixCh3        	ADCChannel_3    // Save to Fix_ADCAvg3	(switchable)   //@520600-5
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
#define FixCh4						// only for ADC channel 4 (Fixed)
#define FixCh5						// only for ADC channel 5 (Fixed)
#define FixCh6						// only for ADC channel 6 (Fixed)
#define FixCh7      				// only for ADC channel 7 (Fixed)


/*
 * ADC input
 */

#define Read_AD_SELECT() 	        u16Fix_Avg_ADC2		// ADAPTER_SEL_EC (aka EC Board ID)
#define Read_SYS_I()                u16Fix_Avg_ADC7 	// SYS_I
#define Read_AD_TYPE()              u16Fix_Avg_ADC1 	// AD_TYPE
#define Read_BAT_I()  		        u16Fix_Avg_ADC3 	// BSYS_I
//#define Read_Thermistor1_Temp()	0	//Fix_ADCAvg4	// THERMISTOR
//#define Read_Thermistor2_Temp()	Fix_ADCAvg5
#define Read_Thermistor3_Temp()     u16Fix_Avg_ADC4		// THERMISTOR_AMBIENT (ADC4) TM5402
#define Read_Thermistor2_Temp()     u16Fix_Avg_ADC5		// THRM_MOINTOR (ADC5) TM5400
#define Read_Thermistor1_Temp()     u16Fix_Avg_ADC6		// THRM_MOINTOR_SHDN (ADC6) TM5401

/*
 * For BSYS_I feature
 * Note:
 * There are for second ADC pin to monitor battery power if charger IC support
 * (1) default BSYS_I @ GPI3 (ADC3)
 * (2) If don't suuport please define to 0
 */
#define Read_ABat_I()               0

/*
 * External Calling Prototype
 */
extern void disable_ADC_module(void);
extern void enable_ADC_module(void);
extern void DisableAdcChannel(void);
extern void EnableAdcChannel(void);
extern void enable_ADC_fix_channel(void);
extern void ScanAdcFixChannel1(void);
extern void ScanAdcFixChannel2(void);
extern void get_ADC_value(UINT8 adcCh, UINT16 *adcVal);
extern void init_ADC(void);
extern void init_HW_VC(void);
extern void init_HW_VC_factory_mode(void);
extern void init_HW_VC_tablet_mode(void);
extern void Thermistor1_ADC(void);
extern void Thermistor2_ADC(void);
extern void Thermistor3_ADC(void);
extern UINT8 ChangeTMFloatFormat(UINT8 temp);

#endif  //OEM_ADC_H
/*-----------------------------------------------------------------------------
 * End of OEM_ADC.H */
