/*
 * TITLE: OEM_SCANTABS.H - OEM_SCANTABS.C Function prototype include definition 
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_SCANTABS_H
#define OEM_SCANTABS_H

//const UINT8  KB_S3WakeUP_Tables[];
//const UINT8  EtKey_S3WakeUP_Tables[];
const FUNCT_PTR_V_B  HotKey_Fn_Fx[21];

extern void Hook_Setup_Scanner_Pntr(void);
extern void Hook_keyboard(UINT8 KSIValus, UINT8 KSOValus);
extern void Et_Hook_keyboard(UINT8 KSIValus, UINT8 KSOValus);
extern void Hook_SetGPIOScanPinH(void);
extern void Hook_SetGPIOScanPinL(void);
extern void Hook_SetGPIOScanPinCtrl(void);
extern void ProcessWinKeyBreakScanCode(void);
extern void OEM_Hook_Send_Key(UINT8 table_entry, UINT8 event);
extern void DCModeDelayPowerOn(void);
extern void Hook_HotkeyDebounceTime(void);
BYTE Hook_calc_index_comb_BIT6(void);
BYTE Hook_calc_index_comb_BIT7(void);
#endif