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
#ifdef TI_PD_PORT_ADDR_SWAP
	#define TI_PD1_SMB_ADDR     0x48	// 8-bit represent
	#if (SUPPORT_TI_6699x)
		#define TI_PD2_SMB_ADDR     0x40	// 8-bit represent
	#else
		#define TI_PD2_SMB_ADDR     0x46	// 8-bit represent
	#endif
#else
	#if (SUPPORT_TI_6699x)
		#define TI_PD1_SMB_ADDR     0x40	// 8-bit represent
	#else
		#define TI_PD1_SMB_ADDR     0x46	// 8-bit represent
	#endif
	#define TI_PD2_SMB_ADDR     0x48	// 8-bit represent
#endif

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
#define TPS65988_REG_PD3_STATUS				    0x41	// RO w/ Length 8-Byte PD3 Status Register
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
#define TPS65988_REG_TX_SDB						0x79	// RW w/ Length 7-Byte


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
	UINT8   PdoRetry;				/* [0x1A]/[0x1E] - */
	UINT8   PdoRetryDly;			/* [0x1B]/[0x1F] -  */
	UINT8   SvidRetry;				/* [0x1C]/[0x20] -  */
	UINT8   InitRetry;				/* [0x1D]/[0x21] -  */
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
extern void Hook_SMBPdGetPdStatusOk(UINT8 Port_Num);
extern void Hook_SMBPdGetPwrStatusOk(UINT8 Port_Num);
extern void Hook_SMBPdGetDataStatusOk(UINT8 Port_Num);
extern void Hook_CheckActivePDO(void);

extern void Oem_Pd_SetPortLimit(UINT8 port);
extern UINT8 is_ti_pd_process(UINT8 portID);

extern void Oem_Pd_OpCmdCenterT5ms(void);
extern void Oem_Pd_InterruptService(void);
extern void Oem_Pd_Init(void);
extern void Oem_Pd_WdtMonitor(void);
extern UINT8 is_pd1_Int(void);
extern UINT8 is_pd2_Int(void);
extern void PD_Init_Var(UINT8 PortN, UINT8 all);
extern void TiCheck_PD_BC12(UINT8 Port);
extern void Set_PD_BC12(UINT8 Port, UINT8 wrPdConfig);
extern void TiPDSetPortRole(void);
extern void TiPdSetPortCurrent(UINT8 port_num, UINT8 port_current);

#if (TYPEC_PD_PORT_POWER_CONTROL)
	extern UINT8 PD_GpioPowerCtrl(UINT8 Port_Num, UINT8 enable);
#endif

#if (PD_MUX_ERROR_HANDLING)
	extern UINT8 Ti_PD_GetDP_SIDStatus(UINT8 PortN);
	extern UINT8 Ti_PD_MuxReset(UINT8 PortN);
	extern UINT8 Ti_PD_AltModeExit(UINT8 PortN);
	extern UINT8 Ti_PD_AltModeEntry(UINT8 PortN);
	extern void CHK_AMD_Error_Handle(void);
	extern void Reset_Mux_Error_Handle_Flags(void);
	extern void Check_Mux_Reset(void);
#endif /* PD_MUX_ERROR_HANDLING */

extern const sTiPDConfigS asTiPDConfigS[];
extern const sPDIntrS asPDIntrS[];

extern UINT8 Chk_4CC_CMD_Empty(UINT8 Port, UINT8 cmd);
extern BYTE Wait_4CC_CMD_ret(BYTE Port);
extern BYTE PD_4CC_ReturnCode(BYTE port, BYTE CmdNum);
extern void PD_PatchLoadCode(UINT8 port); // TYPEC_PD_ROMLESS
extern void TiSetPDAltModeHighResolutionModeT500ms(void);
extern void TiSetSystemStatusToPD(void);

extern void Ti_Port_Reconnect(BYTE Port);
extern UINT8 Chk_4CC_CMD_Empty_noWait(UINT8 Port, UINT8 cmd);
extern UINT8 PD_Chk4ccCmdEmpty(UINT8 Port_Num);

#if (SUPPORT_EPR_CHANGE)
	extern void Ti_Monitor_CHANGE_EPR(BYTE Port_x);
#endif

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
