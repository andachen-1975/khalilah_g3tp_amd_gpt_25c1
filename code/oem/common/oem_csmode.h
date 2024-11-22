/*
 * TITLE: OEM_CSMODE.H - OEM_CSMODE.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_CSMODE_H
#define OEM_CSMODE_H

#ifdef HP_CONNECTEDSTANDBY

	#define CS_CRITICAL_TEMP        	100
	//#ifdef ECConnectStandbySupport
	#define EC_PD_Normal            	0x00
	#define EC_PD_DeepDoze          	0x01
	#define EC_KernelEventPending   	0x01
	#define EC_KernelEventClear     	0x00
	//--------------------------------------------------
	// Time based is 1 Sec
	//--------------------------------------------------
	#define EC_PD_KeepWakeDuration  	4       // 2 sec
	#define EC_PD_RemainDuration    	60     // 60 Sec
	#define EC_CSTEMP_CRITICAL_1    	70
	#define EC_CSTEMP_CRITICAL      	80
	#define EC_TM6_CSTEMP_CRITICAL_1	50
	#define EC_TM6_CSTEMP_CRITICAL  	55

	extern void SetPeriodWakeUpTimerForPDMode(UINT8 period, UINT8 keepwakeuptime);
	extern UINT8 Hook_ECAllowPowerDownMode(void);
	extern void ECPowerDownModeManager(void);
	extern void ECPowerDownModeSelection(UINT8 PDMode);
	extern void ECPrepareEnterDeepDozeMode(void);
	extern UINT8 ECAllowPowerDownMode(void);
	extern void ECExitDeepDozeMode(void);
	extern void ECPowerDownEnableExternalTimer3(void);
	extern void CS_User_Absent(void);
	extern void ChkCsExitVar(void);
	extern void service_CsSpecial1ms(void);

#endif /*HP_CONNECTEDSTANDBY*/
#endif
