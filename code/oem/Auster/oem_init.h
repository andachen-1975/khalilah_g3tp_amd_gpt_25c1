/*
 * TITLE: OEM_INIT.H - OEM_INIT.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */
#ifndef OEM_INI_H
#define OEM_INI_H


#define SELECT_BOARD_ID_LEVEL1_H	1023	// 2.972V
#define SELECT_BOARD_ID_LEVEL1_L	959		// Range: 3V ~ 2.8096V

#define SELECT_BOARD_ID_LEVEL2_H	958		// 2.643V
#define SELECT_BOARD_ID_LEVEL2_L	845		// Range: 2.8066V ~ 2.4756V

#define SELECT_BOARD_ID_LEVEL3_H	844		// 2.305V
#define SELECT_BOARD_ID_LEVEL3_L	732		// Range: 2.4727V ~ 2.1445V

#define SELECT_BOARD_ID_LEVEL4_H	731		// 1.981V
#define SELECT_BOARD_ID_LEVEL4_L	620		// Range: 2.1416V ~ 1.8164V

#define SELECT_BOARD_ID_LEVEL5_H	619		// 1.65V
#define SELECT_BOARD_ID_LEVEL5_L	507		// Range: 1.8135V ~ 1.4854V

#define SELECT_BOARD_ID_LEVEL6_H	506		// 1.318V
#define SELECT_BOARD_ID_LEVEL6_L	395		// Range: 1.4824V ~ 1.1572V

#define SELECT_BOARD_ID_LEVEL7_H	394		// 0.994V
#define SELECT_BOARD_ID_LEVEL7_L	282		// Range: 1.1543V ~ 0.8262V

#define SELECT_BOARD_ID_LEVEL8_H	281		// 0.656V
#define SELECT_BOARD_ID_LEVEL8_L	169		// Range: 0.8232V ~ 0.4951V

#define SELECT_BOARD_ID_LEVEL9_H	168		// 0.327V
#define SELECT_BOARD_ID_LEVEL9_L	0		// Range: 0.4922V ~ 0V


typedef struct REG_INIT_DEF
{
	uchar_8     *address;
	UINT8       initdata;
} sREG_INIT_DEF;

typedef struct BoardIDlstruct
{
	UINT8       u8Level;
	UINT16      u16Low_limit;
	UINT16      u16High_limit;
	UINT8       u8SysPower_id;;
	UINT8       u8Gpu_id;
	UINT8		u8Pd_id;
} sBoardID;

#define DB_Phase	0
#define SI_Phase	1
#define SI_2_Phase	2
#define PV_Phase	3
#define PVR_Phase	4
#define MV_Phase	5

#define ID_Reserved	0xFF
typedef struct PhaseIDlstruct
{
	UINT16      u16Low_limit;
	UINT16      u16High_limit;
	UINT8		u8Phase_id;
} sPhaseID;

static inline void pwr_btn_hw_reset(BYTE sec)
{
	if (sec > 12)	{ return; }

	GCR11 = (sec - 4);
	SET_MASK(GCR9, BIT2);// enable PWSW1EN2
}


extern void Oem_StartUp(void);
extern void OemHWInitialize(void);
extern void OemFWInitialize(void);
//extern void Init_ClearRam(void);
extern void InitECExitFollowMode(void);
extern BYTE Hook_ECRetunrMainFuncKeepCondition(void);
extern void init_get_board_hwid(void);
extern void init_set_sharerom_cmd(UINT8 updatePLL);
extern void InitECRegs(void);
extern void ClearPCUVariables(BYTE state);
extern void InitOemVariable(void);
extern void Hook_ECExitFollowMode(void);
extern void Init_PC_Beep_Freq(void);
extern void ReloadBramShutdownCode(void);
extern void StoreBramSetting(void);
extern void ReloadBramSetting(void);
#endif

