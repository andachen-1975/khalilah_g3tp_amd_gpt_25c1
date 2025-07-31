/*
 * TITLE: OEM_EVENT.H - OEM_EVENT.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_EVENT_H
#define OEM_EVENT_H

/*
 * OEM_Event.C Debounce time setting
 */
#define T_AC_DEBOUNCE               	5       // 50 ms    (timebase: 10 ms)
#ifndef SUPPORT_ACOK_INT
	#define T_AC_DEBOUNCE_QK            5       // 50 ms    (timebase: 10 ms)
#else
	#define T_AC_DEBOUNCE_QK            2       // 20 ms    (timebase: 10 ms)
	#define T_AC_DEBOUNCE_QK_OUT		1       // 10 ms    (timebase: 10 ms)
#endif
#define T_PSW_DEBOUNCE              	10      // 100 ms   (timebase: 10 ms)
#define T_BAT_DEBOUNCE              	15      // 150 ms   (timebase: 10 ms)
#define T_LPCRST                    	1       // 10 ms    (timebase: 10 ms)
//-20111130 #define T_LID           	2       // 20 ms    (timebase: 10 ms)
#define T_LID                       	60     	// 600 ms   (timebase: 10 ms)
#if (EC_ELPM_SUPPORT)
	#define T_LID_Release      				30     	// 300 ms   (timebase: 10 ms)
#else
	#define T_LID_Release        			60     	// 600 ms   (timebase: 10 ms)
#endif
#define T_LID_Qk                    	3       // 30 ms    (timebase: 10 ms)
#define T_LID_QK_Release            	150  	// 800 ms   (timebase: 10 ms)
// Vine T_LID is 300ms, T_LID_QK is 40ms.

#if ((HP_TWO_STEPS_RESET_TIMER)||(HP_PWRBTN_RESET_RTC))
	#ifdef SUP_26C1_SHUTDOWN_MODE
		#define T_PSWOFF             		1050    // (timebase: 10 Ms) EC 10 sec override turn off system power
	#else
		#define T_PSWOFF             		450    	// (timebase: 10 Ms) EC 4.5 sec override turn off system power
	#endif
#else
	#define T_PSWOFF              		500    	// (timebase: 10 Ms) EC 5sec override turn off system power
#endif
#define T_EXTEVT_DEBOUNCE           	10      // 100 ms   (timebase: 10 ms)
#define T_QUICK_BUT                 	10      // 100 ms   (timebase: 10 ms)
#define T_Barrel_AC                 	50      // 500 ms   (timebase: 10 ms)
#define T_Barrel_AC_OUT                 1       // 10 ms   (timebase: 10 ms)
//#define T_ExtBtn_VolUp            	11      // 110 ms
//#define T_ExtBtn_VolDn            	11      // 110 ms
#define T_WWAN_DEBOUNCE 	        	30      // 300 ms 	(timebase: 10 ms)
#define T_HDMI_DEBOUNCE 	        	50      // 500 ms 	(timebase: 10 ms)
#define T_DISABLEKB_DEBOUNCE        	50      // 500 ms 	(timebase: 10 ms)
#define T_ENABLEKB_DEBOUNCE        		100      // 1000 ms 	(timebase: 10 ms)
// SI fixed, correct setting
#define ScanCode_TouchPad_ON   			0x78    // Enable   make:0xE0 0X57 ; break: 0xE0 0xD7
#define ScanCode_TouchPad_OFF  			0x07    // Disable  make:0xE0 0x58 ; break: 0xE0 0xD8

#define T_ACDC_AUTO_ON					300		/* 600 sec */
#define T_ACDC_AUTO_OFF					300		/* 600 sec*/
#define T_LID_AUTO_ON					100		/* 100 sec */
#define T_LID_AUTO_OFF					3600	/* 3600 sec*/
#define T_TS_LID_OPEN					30		/* 300 ms	(timebase: 10 ms) */
#define T_TS_LID_CLOSE					0		/* 0 ms */

struct _EvtTask
{
	UINT8   		*EvtREG;
	UINT8   		EVtFlag;
	UINT8   		*EVtCounter;
	UINT8 			EvtTimePress;
	UINT8 			EvtTimeRelease;
	FUNCT_PTR_B_V	EvtReadStatus;
	FUNCT_PTR_V_V   EvtPress;
	FUNCT_PTR_V_V   EvtRelease;
	FUNCT_PTR_V_V   EvtNochange;
};

extern void EventManager(UINT8 device_id);
extern void PSWPressed(void);
extern void PSWReleased(void);
extern UINT8 GetBat1Status(void);
extern UINT8 GetACInStatus(void);
extern UINT8 Check_HDMI_IN(void);


#if (SUPPORT_ADAPTER_IN_AUTO_POWER_ON)	// 20240207 added for M1 EC(M1EC) function.
	#ifdef SUP_DELAY_ADP_AUTO_ON
		extern void DelayAutoPowerOn(void);
	#endif // (SUP_DELAY_ADP_AUTO_ON)
#endif	// SUPPORT_ADAPTER_IN_AUTO_POWER_ON		// 20240207 added for M1 EC(M1EC) function.

#endif /*OEM_EVENT_H*/
