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



#define Right_Shift_key 	0xB9        // 2013042401 for shift stick issue
#define Left_Shift_key 		0xBE        // 2013042401 for shift stick issue
#define Fn_Key 				0x8E
#define Fn_RKey 			0x90		// Fn R key
#define Esc_Key				0xEC
#define B_Key				0x32
#define F11_Key				0xB7
#define LWin_Key			0x82
#define RWin_Key			0x83
#define LCtl_Key			0x8C
#define LAlt_Key			0x8A
#define RCtl_Key			0x8D
#define RAlt_Key			0x8B
#define P_Key				0x4D
#define W_Key				0x1D
#define D_Key				0x23
#define V_Key				0x2A
#define Backspace_Key		0x66
#define LArrow_Key			0xE6
#define RArrow_Key			0xE7

#define BSODHotkey01        RCtl_Key		// RIGHT CTRL
#define BSODHotkey02        Right_Shift_key	// RIGHT SHIFT
#define BSODHotkey03        LWin_Key		// Left Window
#define BSODHotkey04        Esc_Key			// ESC

#define Crisiskey01         	B_Key
#define Crisiskey02         	LWin_Key
#define Crisiskey03         	F11_Key
#define Crisiskey04         	LCtl_Key
#define Crisiskey05         	LAlt_Key
#define Crisiskey06         	RCtl_Key
#define Crisiskey07         	RAlt_Key

#define TPSWKey01           	P_Key    // "P" key
#define TPSWKey02           	W_Key    // "W" key

#define Debugkey01          	D_Key
#define Startup_Key         	Esc_Key
#define ClearCMOS_Key       	V_Key

#define Ship_Storage_Winkey     LWin_Key
#define Ship_storage_BSkey      Backspace_Key

#define DisableMEkey01  		RAlt_Key		//LWin_Key is ghost key in X3D KB
#define DisableMEkey02  		LArrow_Key
#define DisableMEkey03  		RArrow_Key

//const UINT8  KB_S3WakeUP_Tables[];
//const UINT8  EtKey_S3WakeUP_Tables[];
extern const FUNCT_PTR_V_B  HotKey_Fn_Fx[];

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
extern BYTE Hook_calc_index_comb_BIT6(void);
extern BYTE Hook_calc_index_comb_BIT7(BYTE p_table_entry, BYTE p_event);
extern void Hook_Control_Effect_E0_KeyMake(BYTE state);
extern void Hook_Control_Effect_E0_KeyBreak(BYTE state);
extern void Hook_costomer_function(BYTE code_byte, BYTE event);
extern void Hook_Control_Effect_KeyMake(BYTE state);
extern void Hook_Control_Effect_KeyBreak(BYTE state);
extern void Hook_SendKey_update(BYTE event);
extern void HotKey_Fn_P(UINT8 event);
extern void HotKey_Fn_OMEN(UINT8 event);
extern void Keyboard_Backlit(UINT8 event);
extern void WinKeyLock(UINT8 event);
extern void Touchpad_OnOff(UINT8 event);
extern void SettingsKey(UINT8 event);
extern void HotKey_Fn_LSHIFT(UINT8 event);

#endif
