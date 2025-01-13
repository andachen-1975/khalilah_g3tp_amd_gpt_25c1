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

#define FixCh0          ADCChannel_0    /* Save to u16Fix_Avg_ADC0  (switchable)	*/
#define FixCh1          ADCChannel_1    /* Save to u16Fix_Avg_ADC1  (switchable)	*/
#define FixCh2          ADCChannel_2    /* Save to u16Fix_Avg_ADC2  (switchable)	*/
#define FixCh3          ADCChannel_3    /* Save to u16Fix_Avg_ADC3  (switchable)	*/
#define FixCh4                          /* only for ADC channel 4 (Fixed)			*/
#define FixCh5                          /* only for ADC channel 5 (Fixed)			*/
#define FixCh6                          /* only for ADC channel 6 (Fixed)			*/
#define FixCh7                          /* only for ADC channel 7 (Fixed)			*/

/*
 * ADC input
 */
#define Read_KBBL_ID()				u16Fix_Avg_ADC0		/* (ADC0) KB4Z_ID			*/
#define Read_AD_TYPE()				u16Fix_Avg_ADC1		/* (ADC1) AD_TYPE			*/
#define Read_AD_SELECT()  			u16Fix_Avg_ADC2		/* (ADC2) ADAPTER_SEL_EC	*/

#if (PROJECT_PLATFORM == ENVY_ARL_DIS)										// ISL9241
	#define Read_BAT_I()				u16Fix_Avg_ADC7 	/* (ADC3) BSYS_I				*/
#else 	//(PROJECT_PLATFORM == ENVY_RPL) ||(PROJECT_PLATFORM == ENVY_ARL_UMA)		// BQ25728
	//(PROJECT_PLATFORM == ENVY_RPL_14) ||(PROJECT_PLATFORM == ENVY_ARL_UMA_14)
	#define Read_BAT_I()				u16Fix_Avg_ADC3 	/* (ADC3) BAT_I				*/
#endif

#define Read_Thermistor3_Temp() 	u16Fix_Avg_ADC4		/* (ADC4) TM_ADC4			*/
#define Read_Thermistor2_Temp() 	u16Fix_Avg_ADC5		/* (ADC5) TM_ADC5			*/
#define Read_Thermistor1_Temp() 	u16Fix_Avg_ADC6		/* (ADC6) TM_ADC6			*/
#define Read_SYS_I()            	u16Fix_Avg_ADC7		/* (ADC7) SYS_I				*/

/*
 * HW_VC CHx
 */
#ifdef SUP_HW_VC_CH
	#if (PROJECT_PLATFORM == ENVY_ARL_DIS)
		/* Set ADC5 */
		#define Prj_HW_VC_Chx		6
	#elif (PROJECT_PLATFORM == ENVY_ARL_DIS)
		/* Set ADC5 */
		#define Prj_HW_VC_Chx		5
	#elif (PROJECT_PLATFORM == ENVY_RPL)
		/* Set ADC5 */
		#define Prj_HW_VC_Chx		5
	#elif (PROJECT_PLATFORM == ENVY_ARL_DIS_14)
		/* Set ADC5 */
		#define Prj_HW_VC_Chx		6
	#else //(PROJECT_PLATFORM == ENVY_RPL_14)
		/* Set ADC5 */
		#define Prj_HW_VC_Chx		6
	#endif
#endif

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
extern void init_HW_VC_Chx(void);
extern void init_HW_VC_factory_mode(void);
extern void init_HW_VC_tablet_mode(void);
extern void Thermistor1_ADC(void);
extern void Thermistor2_ADC(void);
extern void Thermistor3_ADC(void);


#endif  //OEM_ADC_H
/*-----------------------------------------------------------------------------
 * End of OEM_ADC.H */
