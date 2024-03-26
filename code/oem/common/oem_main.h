/*
 * TITLE: OEM_MAIN.H - OEM_MAIN.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_MAIN_H
#define OEM_MAIN_H

//-----------------------------------------------------------------------------
// Function prototype
//-----------------------------------------------------------------------------
extern void service_routine_after_any_event(void);

extern void Hook_Service_1ms(void);
extern void Hook_Timer1msEvent(BYTE EventId);
extern void Hook_Timer5msEvent(void);
extern void Hook_Timer5msEventB(void);
extern void Hook_Timer10msEventA(void);
extern void Hook_Timer10msEventB(void);
extern void Hook_Timer20msEventA(void);
extern void Hook_Timer20msEventB(void);
extern void Hook_Timer50msEventA(void);
extern void Hook_Timer50msEventB(void);
extern void Hook_Timer50msEventC(void);
extern void Hook_Timer100msEventA(void);
extern void Hook_Timer100msEventB(void);
extern void Hook_Timer100msEventC(void);
extern void Hook_Timer500msEventA(void);
extern void Hook_Timer500msEventB(void);
extern void Hook_Timer500msEventC(void);
extern void Hook_Timer1SecEventA(void);
extern void Hook_Timer1SecEventB(void);
extern void Hook_Timer1SecEventC(void);
extern void Hook_Timer10SecEvent(void);
extern void Hook_Timer1MinEvent(void);
extern void service_OEM_1(void);
extern void service_OEM_2(void);
extern void service_OEM_3(void);
extern void service_OEM_4(void);
extern void service_reserved_16(void);
extern void service_reserved_17(void);
extern void service_reserved_18(void);
extern void service_reserved_19(void);
extern void service_reserved_20(void);
extern void service_reserved_21(void);
extern void service_reserved_22(void);
extern void service_reserved_23(void);
extern void service_reserved_24(void);
extern void service_reserved_25(void);
extern void service_reserved_26(void);
extern void service_reserved_27(void);
extern void service_reserved_28(void);
extern void service_reserved_29(void);
extern void service_reserved_30(void);
extern void service_reserved_31(void);
//extern void Hook_main_service_H(void);
//extern void Hook_main_service_L(void);
extern UINT8 Hook_Only_Timer1msEvent(void);
extern UINT8 OEM_SkipMainServiceFunc(void);
extern UINT8 Hook_StartECHandleTask(void);

#if (TYPEC_PD_SUPPORT)
	extern void TypeCPDManager(void);
#endif

extern void ECAutoMation(void);
#endif