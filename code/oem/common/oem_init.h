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

//*******************************************************************************
// Individual project defintion for EC RAM public portion
//*******************************************************************************
// extern UINT8   Platform_MISC1      ; // (SHQRAM + 0x027); refer to eBoardID
typedef enum
{
	NULL_BOARDID	 			= 0,
	RPL_CPU_RTK_PD_DIS 			= 0x01,		// RTK PD 5456H,    CPU 15W,    (2 Fan),	DIS,        w/ 65W adapter,     0PDJ.
	RPL_CPU_CC_LOGIC_DIS 		= 0x02, 	// CC logic 25810,  CPU 15W,    (2 Fan),	DIS,        w/ 65W adapter,     0PDJ.
	RPL_CPU_RTK_PD_UMA 			= 0x03,		// RTK PD 5456H,    CPU 28W/15W,(1 Fan),	UMA,        w/ 65W/45W adapter, 0PDI.
	RPL_CPU_CC_LOGIC_UMA 		= 0x04,		// CC logic 25810,  CPU 28W/15W,(1 Fan),	UMA,        w/ 65W/45W adapter, 0PDI.
	MTL_CPU_RTK_PD_DIS 			= 0x05,		// RTK PD 5456H,	CPU 15W,	(2 Fan),	DIS,		w/ 65W adapter, 	0PDJX.
	MTL_CPU_CC_LOGIC_DIS 		= 0x06,		// CC logic 25810,	CPU 15W,	(2 Fan),	DIS,		w/ 65W adapter, 	0PDJX.
	MTL_CPU_RTK_PD_UMA 			= 0x07,		// RTK PD 5456H,	CPU 28W/15W,(1 Fan),	UMA,		w/ 65W/45W adapter, 0PDIX.
	MTL_CPU_CC_LOGIC_UMA 		= 0x08,		// CC logic 25810,	CPU 28W/15W,(1 Fan),	UMA,		w/ 65W/45W adapter, 0PDIX.
	ADLN_CPU_6W_RTK_PD_UMA 		= 0x11,		// RTK PD 5456H,    CPU 6W,     (1 Fan),	UMA,        w/ 45W adapter,     0PDL.
	ADLN_CPU_6W_CC_LOGIC_UMA 	= 0x12,		// CC logic 25810,  CPU 6W,     (1 Fan),	UMA,        w/ 45W adapter,     0PDL.
	ADLN_CPU_15W_RTK_PD_UMA 	= 0x13, 	// RTK PD 5456H,    CPU 15W,    (1 Fan),	UMA,        w/ 45W adapter,     0PDL.
	ADLN_CPU_15W_CC_LOGIC_UMA	= 0x14,		// CC logic 25810,  CPU 15W,    (1 Fan),	UMA,        w/ 45W adapter,     0PDL.
	JSL_CPU_6W_RTK_PD_UMA 		= 0x15,		// RTK PD 5456H,    CPU 6W,     (Fanless),	UMA,        W/ 45W adapter,     0PDK. (Project drop)

	GPU_ID1_NV_GN21_X4          = 0x81,
	GPU_ID2_NV_GN21_X2          = 0x82,
	GPU_ID3_NV_GN20P0_R_K2      = 0x83,
	GPU_ID5_NV_GN20_S7_B_HPT    = 0x85,
	NO_SUPPORT_UPDATE 			= 0xFF,
} eModelID;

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
	UINT8       u8Adapter_id;
	UINT8       u8Gpu_id;
	UINT8		u8Pd_id;
} sBoardID;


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
#endif

