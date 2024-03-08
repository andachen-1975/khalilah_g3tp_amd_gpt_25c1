/*
 * TITLE: OEM_PD_TI.H - OEM_PD_TI.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_PD_TI_H
#define OEM_PD_TI_H

#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & TI_PD))
#define TI_PD1_SMB_ADDR     0x42	// 8-bit represent
#define TI_PD2_SMB_ADDR     0x48	// 8-bit represent

#define TPS65988_REG_TBTVID						0x00	// RO w/ Length 4-Byte
#define TPS65988_REG_DID						0x01	// RO w/ Length 4-Byte
#define TPS65988_REG_PROTOVER					0x02	// RO w/ Length 4-Byte
#define TPS65988_REG_MODE						0x03	// RO w/ Value 0x4CC
#define TPS65988_REG_TYPE						0x04	// RO w/ Value 0x4CC
#define TPS65988_REG_UID						0x05	// RO w/ Length 16-Byte
#define TPS65988_REG_CUSTUSE					0x06	// RO w/ Length 8-Byte
#define TPS65988_REG_CMD1						0x08	// RW w/ Value 0x4CC
#define TPS65988_REG_DATA1						0x09	// RW w/ Length 64-Byte

#define TPS65988_REG_VERSION					0x0F	// RO w/ Length 4-Byte
#define TPS65988_REG_CMD2						0x10	// RW w/ Value 0x4CC
#define TPS65988_REG_DATA2						0x11	// RW w/ Length 64-Byte
#define TPS65988_REG_INTEVT1					0x14	// RO w/ Length 11-Byte
#define TPS65988_REG_INTEVT2					0x15	// RO w/ Length 11-Byte
#define TPS65988_REG_INTMASK1					0x16	// RW w/ Length 11-Byte
#define TPS65988_REG_INTMASK2					0x17	// RW w/ Length 11-Byte
#define TPS65988_REG_INTCLR1					0x18	// RW w/ Length 11-Byte
#define TPS65988_REG_INTCLR2					0x19	// RW w/ Length 11-Byte
#define TPS65988_REG_STAUS						0x1A	// RO w/ Length 6-Byte
#define TPS65988_REG_SYS_PWR_STATE				0x20	// RW w/ Length 1-Byte

#define TPS65988_REG_PWR_PATH					0x26	// RO w/ Length 6-Byte
#define TPS65988_REG_SYS_CONFIG					0x27	// RW w/ Length 14-Byte
#define TPS65988_REG_PORT_CONFIG				0x28	// RW w/ Length 5-Byte
#define TPS65988_REG_PORT_CTRL					0x29	// RW w/ Length 4-Byte

#define TPS65988_REG_OTP_CONFIG					0x2D	// RO w/ Length 12-Byte
#define TPS65988_REG_BUILD_IDENT				0x2E	// RO w/ Length 49-Byte
#define TPS65988_REG_DEV_INFO					0x2F	// RO w/ Length 47-Byte
#define TPS65988_REG_RX_SOURCE_CAP				0x30	// RO w/ Length 29-Byte
#define TPS65988_REG_RX_SINK_CAP				0x31	// RO w/ Length 29-Byte
#define TPS65988_REG_TX_SOURCE_CAP				0x32	// RW w/ Length 64-Byte
#define TPS65988_REG_TX_SINK_CAP				0x33	// RW w/ Length 57-Byte
#define TPS65988_REG_ACTIVE_CONTRACT_PDO		0x34	// RO w/ Length 6-Byte
#define TPS65988_REG_ACTIVE_CONTRACT_RDO		0x35	// RO w/ Length 4-Byte
#define TPS65988_REG_SINK_REQ_RDO				0x36	// RO w/ Length 4-Byte
#define TPS65988_REG_AUTO_NEGOTIATE_SINK		0x37	// RW w/ Length 20-Byte
#define TPS65988_REG_ALT_MODE_ENTRY_SEQ			0x38	// RW w/ Length 12-Byte
#define TPS65988_REG_POWER_STATUS				0x3F	// RO w/ Length 2-Byte

#define TPS65988_REG_PD_STATUS					0x40	// RO w/ Length 4-Byte
#define TPS65988_REG_TX_IDENT					0x47	// RW w/ Length 49-Byte
#define TPS65988_REG_RX_IDENT_SOP				0x48	// RO w/ Length 25-Byte
#define TPS65988_REG_RX_IDENT_SOP2				0x49	// RO w/ Length 25-Byte
//	#define TPS65988_REG_RX_IDENT_SOP3_DBG			0x4B	// Reserved 0x4B ~ 0x4D
#define TPS65988_REG_RX_ATTENTION				0x4E	// RO w/ Length 29-Byte
#define TPS65988_REG_RX_VDM						0x4F	// RO w/ Length 29-Byte
#define TPS65988_REG_DATA_CTRL					0x50	// RW w/ Length 4-Byte
#define TPS65988_REG_DP_SID_CONFIG				0x51	// RW w/ Length 6-Byte
#define TPS65988_REG_INTEL_VID_CONFIG			0x52	// RW w/ Length 7-Byte
#define TPS65988_REG_TI_VID_CONFIG				0x54	// RW w/ Length 8-Byte
#define TPS65988_REG_USER_VID_STATUS			0x57	// RO w/ Length 2-Byte
#define TPS65988_REG_DP_SID_STATUS				0x58	// RO w/ Length 17-Byte
#define TPS65988_REG_INTEL_VID_STATUS			0x59	// RO w/ Length 11-Byte
#define TPS65988_REG_TI_VID_STATUS				0x5B	// RO w/ Length 1-Byte
#define TPS65988_REG_DATA_STATUS				0x5F	// RO w/ Length 4-Byte
#define TPS65988_REG_RX_USER_VID_ATT_VDM		0x60	// RO w/ Length 29-Byte
#define TPS65988_REG_RX_USER_VID_OTHER_VDM		0x61	// RO w/ Length 29-Byte
#define TPS65988_REG_C_CCn_PIN_STATES			0x69	// RO w/ Length 4-Byte
#define TPS65988_REG_SLEEP_CONFIG				0x70	// RW w/ Length 1-Byte
#define TPS65988_REG_GPIO_STATUS				0x72	// RO w/ Length 8-Byte


#define CYPRESS_SVID        0x04B4 /* Cypress SVID */
#define HP_SVID             0x03F0 /* HP SVID */
#define SuperMUTT_SVID      0x045E /* Super MUTT SVID */


#define IS_PD_CONTRACT(X)           (((X&0x0C)==0x0C)? 1 : 0)
#define IS_PD_3A(X)                 (((X&0x0C)==0x08)? 1 : 0)
#define IS_PD_1A5(X)                (((X&0x0C)==0x04)? 1 : 0)
#define IS_PD_0A9(X)                (((X&0x0C)==0x00)? 1 : 0)


#define IS_BC12_DCP(X)              (((X&0x60)==0x60)? 1 : 0)
#define IS_BC12_CDP(X)              (((X&0x60)==0x40)? 1 : 0)
#define IS_BC12_None(X)             (((X&0x60)==0x20)? 1 : 0)
#define IS_BC12_SDP(X)              (((X&0x60)==0x00)? 1 : 0)


//----------------------------------
// Define BC1.2 stauts
//----------------------------------
#define BC12_Disable        0
#define BC12_Enable         1
#define BC12_DCP            2
#define BC12_CDP            3

//----------------------------------
// Define Roles stauts (type C state machine)
// follow spec bit defined.
//----------------------------------
#define PD_PORT_SINK			0
#define PD_PORT_SOURCE			1
#define PD_PORT_DRP				2
#define PD_PORT_DISABLE			3

typedef struct TiPDConfigS
{
	UINT8    channel;
	UINT8    address;
} sTiPDConfigS;


typedef struct _T_PD_RETRY_
{
	UINT8   PdoRetry  ;
	UINT8   PdoRetryDly;
	UINT8   SvidRetry ;
	UINT8   InitRetry;
} T_PD_RETRY_;


typedef struct PDIntrS
{
	UINT8    *Delay;
	FUNCT_PTR_B_V   IsPDIntTrig;
	FUNCT_PTR_V_B   hookGetfunc;
} sPDIntrS;


typedef struct RPDOPFuncStruct
{
	UINT8	bitmap;
	FUNCT_PTR_B_B   hookFunc;
	//	FUNCT_PTR_V_V   OkFunc;
	//	FUNCT_PTR_V_V   ErrFunc;
} sRPDOPFuncStruct;

//typedef volatile union _TIMER
typedef struct _T_HP_ALT_DATA_
{
	union
	{
		UINT8 byte;
		struct
		{
			FIELD UserVIDAltModeExited:     1; /* bit[0] */
			FIELD UserVIDAltModeEntered:    1; /* bit[1] */
			FIELD UserVIDAltModeOtherVDM:   1; /* bit[2] */
			FIELD UserVIDAltModeAttnVDM:    1; /* bit[3] */
			FIELD GetVWireAttention_Done:   1; /* bit[4] */
			FIELD HPALTMode:                1; /* bit[5] */
			FIELD RESERVE:                  2; /* bit[6:7] */
		} field;
	} PD_HP_ALT_STATUS;                 // 0x00

	union
	{
		UINT8 byte;
		struct
		{
			FIELD HAM_FSM:               4; /* bit[0:3] */
			FIELD HAM_DETECTED:          1; /* bit[4] */
			FIELD HAM_SETTING_CONFIG:    1; /* bit[5] */
			FIELD HAM_VWIRE_ENABLED:     1; /* bit[6] */
			FIELD HAM_VMD_FAILED:        1; /* bit[7] */
		} field;
	} PD_HP_ALT_MODE;                   // 0x01

	UINT8 WaitState;

	union
	{
		UINT8 byte;
		struct
		{
			FIELD PWR:           2; /* bit[0:1] */
			FIELD PWR_LAST:      2; /* bit[2:3] */
			FIELD PWRLED:        2; /* bit[4:5] */
			FIELD PWRLED_LAST:   2; /* bit[6:7] */
		} field;
	} PD_HP_HOOK_STATE;                   // 0x03

	union
	{
		UINT8 byte;
		struct
		{
			FIELD PWRBTN_DEASSERT:  1; /* bit[0] */
			FIELD PWRBTN_ASSERT:    1; /* bit[1] */
			FIELD PWRBTN_TOGGLE:    1; /* bit[2] */
			FIELD PWRBTN_SAMPLE:    1; /* bit[3] */
			FIELD PWRBTN_ONESHOT:   1; /* bit[4] */
			FIELD RESERVE:          3; /* bit[5:7] */
		} field;
	} PD_HP_HOOK_STATUS;                   // 0x04

	union
	{
		UINT8 byte;
		struct
		{
			FIELD DURATION: 7; /* bit[0:6] */
			FIELD Enable:   1; /* bit[7] */
		} field;
	} PD_HP_HOOK_PWRBTN_ASSERT_DURATION;// 0x05

	union
	{
		UINT8 byte;
		struct
		{
			FIELD HOOK_POWER_BUTTON_CNT:    4; /* bit[0:3] */
			FIELD TI_HAM_PWRBTN_Pressed:    1; /* bit[4] */
			FIELD RESERVE:                  3; /* bit[5:7] */
		} field;
	} TI_HP_ALT_MODE_MISC_PD;           // 0x06

} T_HP_ALT_DATA_, *P_HP_ALT_DATA_;

// TYPEC_PD_ROMLESS
enum _ti_pd_get_mode_status_
{
	ti_pd_get_mode_status_app,      // 0
	ti_pd_get_mode_status_boot,     // 1
	ti_pd_get_mode_status_patch,    // 2
	ti_pd_get_mode_status_unknow,   // 3
};

extern void TiPDPowerOnInit(void);
extern UINT8 PD_GetSVID(UINT8 Port_Num);
extern UINT8 PD_GetActivePDO(UINT8 Port_Num);
extern UINT8 PD_GetActiveRDO(UINT8 Port_Num);
extern UINT8 PD_GetVersion(UINT8 Port_Num);
extern UINT8 PD_GetOTPConfig(UINT8 Port_Num);
extern UINT8 PD_ClrDeadBattery(UINT8 Port_Num);
extern UINT8 PD_GetCusVerion(UINT8 Port_Num);
extern UINT8 PD_GetStatus(UINT8 Port_Num);
extern UINT8 PD_GetPowerStatus(UINT8 Port_Num);
extern UINT8 PD_GetDataStatus(UINT8 Port_Num);
extern UINT8 PD_GetPdStatus(UINT8 Port_Num);
extern UINT8 PD_GetPDO(UINT8 Port_Num);
extern UINT8 TiPDSetPowerDisable(UINT8 Port_Num);
extern UINT8 TiPDSetPowerEnable(UINT8 Port_Num);
extern UINT8 TiPDGetPowerPath(UINT8 Port_Num);
extern UINT8 PD_GetBootMode(UINT8 Port_Num);
extern UINT8 PD_GetPDFlashStatus(UINT8 Port_Num);

extern void Hook_SMBPdGetIntEvtOk(UINT8 PortN);
extern void Hook_SMBPdGetActivePDOOk(UINT8 Port_Num);
extern void Hook_SMBPdGetStatusOk(UINT8 Port_Num);
extern void Hook_SMBPdGetPwrStatusOk(UINT8 Port_Num);
extern void Hook_SMBPdGetDataStatusOk(UINT8 Port_Num);

extern void Oem_Pd_SetPortLimit(UINT8 port);
extern UINT8 is_ti_pd_process(UINT8 portID);
extern void PD_Check_Smart_Ada(UINT8 Port);

extern void Oem_Pd_OpCmdCenter(void);
extern void Oem_Pd_InterruptService(void);
extern void Oem_Pd_Init(void);
extern void Oem_Pd_WdtMonitor(void);
extern UINT8 is_pd1_Int(void);
extern UINT8 is_pd2_Int(void);
extern void PD_Init_Var(UINT8 PortN, UINT8 all);
extern void Check_PD_BC12(UINT8 Port);
extern void Set_PD_BC12(UINT8 Port, UINT8 wrPdConfig);
extern void TiPDSetPortRole(void);

#if (TYPEC_PD_PORT_POWER_CONTROL)
	extern UINT8 PD_GpioPowerCtrl(UINT8 Port_Num, UINT8 enable);
#endif

#if (AMD_MUX_ERROR_SUPPORT)
	extern UINT8 ti_PD_GetDP_SIDStatus(UINT8 PortN);
	extern UINT8 ti_PD_MuxReset(UINT8 PortN);
	extern UINT8 ti_PD_AlterModeExit(UINT8 PortN);
	extern UINT8 ti_PD_AlterModeEntry(UINT8 PortN);
#endif //AMD_MUX_ERROR_SUPPORT

extern const sTiPDConfigS asTiPDConfigS[];
extern const sPDIntrS asPDIntrS[];

extern UINT8 Chk_4CC_CMD_Empty(UINT8 Port, UINT8 cmd);
extern BYTE Wait_4CC_CMD_ret(BYTE Port);
extern BYTE PD_4CC_ReturnCode(BYTE port, BYTE CmdNum);
extern void PD_PatchLoadCode(void); // TYPEC_PD_ROMLESS
extern void TiSetPDAltModeHighResolutionMode(void);
extern void TiSetSystemStatusToPD(void);

#if (Sup_EPR_Change)
	extern void Ti_Monitor_CHANGE_EPR(BYTE Port_x);
#endif //(Sup_EPR_Change)

#if (HP_ALT_MODE_SUPPORT)
	extern UINT8 PD_GetVID_STATUS(UINT8 Port_Num);
	extern UINT8 PD_GetVID_ATT_VDM(UINT8 Port_Num);
	extern UINT8 PD_GetVID_OTHER_VDM(UINT8 Port_Num);
#endif

#endif
extern void TiT1msTask(void);
extern void TiT5msTask(void);
extern void TiT10msTask(void);
extern void TiT100msTask(void);
extern void TiT500msTask(void);



#endif  /* OEM_PD_TI_H */
