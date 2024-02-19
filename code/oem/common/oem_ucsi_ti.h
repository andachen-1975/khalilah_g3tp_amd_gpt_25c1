/*
 * TITLE: OEM_OCSI_TI.H - OEM_UCSI_TI.C Function prototype include definition 
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_UCSI_TI_H
#define OEM_UCSI_TI_H

#if (TYPEC_PD_SUPPORT && UCSI_SUPPORT && (TYPEC_PD_TYPE & TI_PD))

// PPM features
#define _tiSUPPORT_SET_UOM_                   0
#define _tiSUPPORT_SET_PDM_                   0
#define _tiSUPPORT_ALT_MODE_DETAILS_          1      
#define _tiSUPPORT_ALT_MODE_OVERRIDE_         0

#if (TYPEC_PD_CHARGER)
#define _tiSUPPORT_PDO_DETAIL_                1
#else
#define _tiSUPPORT_PDO_DETAIL_                0
#endif

#define _tiSUPPORT_CABLE_DETAILS_             0
#define _tiSUPPORT_EXT_SUPPLY_NOTIFICATION_   0
#define _tiSUPPORT_PD_RESET_NOTIFICATION_     0




// LPM event
/* 0~15: Table 4-46 */
//  #define LPM_EV_EXTERNAL_SUPPLY          BIT1
//  #define LPM_EV_POWER_OP_MODE            BIT2
//  #define LPM_EV_SUPPORTED_PROVIDER_CAP   BIT5
//  #define LPM_EV_NEGOTIATED_POWER_LV      BIT6
//  #define LPM_EV_PD_RESET_COMPLETE        BIT7
//
//  #define LPM_EV_SUPPORTED_CAM            BIT0
//  #define LPM_EV_BC_STATUS                BIT1
//  #define LPM_EV_CONNECTOR_PARTNER        BIT3
//  #define LPM_EV_POWER_DIR                BIT4
//  #define LPM_EV_CONNECT                  BIT6
//  #define LPM_EV_ERROR                    BIT7
//  /* 16~31: for process command check */
//  #define LPM_EV_DEVICE_ATTACH            BIT0
//  #define LPM_EV_HW_RESET                 BIT1
//  #define LPM_EV_DATA_SWAP_DONE           BIT2
//  #define LPM_EV_DATA_SWAP_FAIL           BIT3
//  #define LPM_EV_PWR_SET_DONE             BIT4
//  #define LPM_EV_PWR_SET_FAIL             BIT5
//  #define LPM_EV_VDM_ENTER                BIT6
//  #define LPM_EV_VDM_EXIT                 BIT7



#define Wait_PD_Ready_Cnt   800 // 10ms x 800 = 8 sec

typedef struct PSCS
{
	UINT8   *ConditionVar;
	UINT8    Conditionflag;
	UINT8    cmd;
	UINT8    readlen;
	UINT8    protocal; //define read or write
} sPSCS1;

#define OEM_PD_EVENT_IDLE                   0xFF
//#define TI_PD1_SMB_ADDR       0x46

#define PD_PWR_STAT_S5 0x05
#define PD_PWR_STAT_S4 0x04
#define PD_PWR_STAT_S3 0x03
#define PD_PWR_STAT_S0 0x00

/* 
 * PD_INT_MASK #8
 * BIT(59) : UserVIDAltModeOtherVDM 
 * BIT(58) : UserVIDAltModeAttnVDM 
 * BIT(57) : UserVIDAltModeExited   
 * BIT(56) : UserVIDAltModeEntered
 */
#define PD1_INTMASK_BYTE8 0x0C

/* 
 * PD_INT_MASK #7
 * BIT(52) : ExitModeComplete      
 * BIT(51) : DiscoverModesComplete
 * BIT(47) : VDMEnteredMode
 */
#define PD1_INTMASK_BYTE7 0x00

/* 
 * PD_INT_MASK #6
 * BIT(46) : Error_UnableToSource
 * BIT(42) : SnkTransition
 * BIT(41) : Error_DischargeFailed
 */
#define PD1_INTMASK_BYTE6 0x00

/* 
 * PD_INT_MASK #5
 * BIT(39) : Error_MessageData     
 * BIT(38) : Error_ProtocolError
 * BIT(36) : Error MissingGetCapMsg                 
 * BIT(35) : Error PowerEventOccurred                  
 * BIT(34) : Error Can ProvideVoltOrCurLater               
 * BIT(33) : Error Can not ProvideVoltOrCur                 
 * BIT(32) : Error DeviceIncompatible                                                                                 
 */
#define PD1_INTMASK_BYTE5 0x00


/* 
 * PD_INT_MASK #4
 * BIT(31) : Cmd2Complete
 * BIT(30) : Cmd1Complete
 * BIT(29) : ADCHighThreshold
 * BIT(28) : ADCLowThreshold
 * BIT(27) : PDStatusUpdate  
 * BIT(26) : StatusUpdate
 * BIT(25) : DataStatusUpdate
 * BIT(24) : PowerStatusUpdate
 */
#define PD1_INTMASK_BYTE4 0xCF

/* 
 * PD_INT_MASK #3
 * BIT(23) : PPswitchChanged       
 * BIT(22) : HighVoltageWarning    
 * BIT(21) : UsbHostPresentNoLonger 
 * BIT(20) : UsbHostPresent       
 * BIT(19) : GotoMinReceived
 * BIT(17) : SwapRequested
 */
#define PD1_INTMASK_BYTE3 0x00

/*
 * PD_INT_MASK #2
 * BIT(15) : SinkCapMsgReady
 * BIT(14) : SourceCapMsgReady
 * BIT(13) : NewContractAsProv
 * BIT(12) : NewContractAsCons
 * BIT(11) : VDMReceived
 * BIT(10) : AttentionReceived
 * BIT(9)  : Overcurrent
 * BIT(8)  : BIST
 */
#define PD1_INTMASK_BYTE2 0x38

/*
 * PD_INT_MASK #1
 * BIT(7) : RdoReceivedFromSink
 * BIT(5) : DRSwapComplete
 * BIT(4) : PRSwapComplete
 * BIT(3) : PlugInsertOrRemoval
 * BIT(1) : HardReset
 * BIT(0) : SoftReset
 */
#define PD1_INTMASK_BYTE1 0x0B

//#define PDPORT_1    0
//#define PDPORT_2    1
#define PD_RULE_Provider    BIT0
#define PD_RULE_Consumer    BIT1
#define PD_RULE_Accept      BIT2

//******************************************************************************
// PPM define
//******************************************************************************
//#define PPM_EVENT_QUEUE_SIZE    3

#define PPM_TIMEOUT_SET_NOTIFICATION_ENABLE     100 // ms
#define PPM_TIMEOUT_GET_CONNECTOR_CAPABILITY    100 // ms
#define PPM_TIMEOUT_GET_PDOS                    100 // ms
#define PPM_TIMEOUT_GET_CABLE_PROPERTY          100 // ms
#define PPM_TIMEOUT_GET_CONNECTOR_STATUS        100 // ms
#define PPM_TIMEOUT_CON_RESET                   100 // ms
#define PPM_TIMEOUT_DATA_SWAP                   150 // ms
#define PPM_TIMEOUT_PWR_SWAP                    2000// ms
#define PPM_TIMEOUT_VDM                         2000// ms
#define PPM_TIMEOUT_GET_ALT                     2000// ms   
#define PPM_TIMEOUT_GET_CAM_SUPPORTED           100 // ms   
#define PPM_TIMEOUT_GET_CURRENT_CAM             100 // ms   

enum _ti_1A_status_connstate_
{
	ti_1a_status_connstate_no_conn,
	ti_1a_status_connstate_part_dis,
	ti_1a_status_connstate_part_audio_conn,
	ti_1a_status_connstate_part_debug_conn,
	ti_1a_status_connstate_part_no_conn_ra_no_rd,
	ti_1a_status_connstate_part_reserve,
	ti_1a_status_connstate_part_conn_rd_no_ra,
	ti_1a_status_connstate_part_conn_rd_ra,
};

enum _ti_pd_ReadCode_t_
{
	PD_Start_Init = 0x00,
	PD_Read_Int = 0x02,
	PD_Start_Set_INT_MASK,
	PD_Start_Soft_Reset,
	PD_Start_Read_RspCode,
	PD_Wait_OEM_DO_TimeOut = 0x40,
	PD_Wait_OEM_DO = 0x45,
};

enum _ti_4cc_command_no_
{
	ti_4cc_none,
	ti_4cc_Gaid,
	ti_4cc_GAID,
	ti_4cc_LOCK,
	ti_4cc_DISC,
	ti_4cc_ABRT,
	ti_4cc_ADCs,
	ti_4cc_SWSk,
	ti_4cc_SWSr,
	ti_4cc_SWDF,
	ti_4cc_SWUF,
	ti_4cc_SWVC,
	ti_4cc_SRDY,
	ti_4cc_SRYR,
	ti_4cc_DBfg,
	ti_4cc_GSkC,
	ti_4cc_GSrC,
	ti_4cc_HRST,
	ti_4cc_CRST,
	ti_4cc_VDMs,
	ti_4cc_GO2M,
	ti_4cc_RRDO,
	ti_4cc_ARDO,
	ti_4cc_SRDO,
	ti_4cc_ANeg,
	ti_4cc_AMEn,
	ti_4cc_AMEx,
	ti_4cc_AMDs,
	ti_4cc_GCdm,
	ti_4cc_SSrC,
	ti_4cc_FLrr,
	ti_4cc_FLer,
	ti_4cc_FLrd,
	ti_4cc_FLem,
	ti_4cc_FLad,
	ti_4cc_FLwd,
	ti_4cc_FLvy,
	ti_4cc_OTPw,
};

enum _ucsi_lpm_read_event_step_no_
{
	ucsi_lpm_read_event,
	ucsi_lpm_read_event_1,
	ucsi_lpm_read_event_port0_sync,
	ucsi_lpm_read_event_2,
	ucsi_lpm_read_event_3,
	ucsi_lpm_read_event_port1_sync,
	ucsi_lpm_read_event_finsish,
};

enum _ti_ucsi_ppm_reset_step_no_
{
	ti_ucsi_ppm_reset,
	ti_ucsi_ppm_reset_1,
	ti_ucsi_ppm_reset_finish,
};

enum _ti_ucsi_connector_reset_step_no_
{
	ti_ucsi_connector_reset,
	ti_ucsi_connector_reset_1,
	ti_ucsi_connector_reset_2,
	ti_ucsi_connector_reset_finish,
};

enum _ti_ucsi_set_notification_enable_step_no_
{
	ti_ucsi_set_notification_enable,
	ti_ucsi_set_notification_enable_1,
	ti_ucsi_set_notification_enable_2,
	ti_ucsi_set_notification_enable_3,
	ti_ucsi_set_notification_finish,
};

enum _ti_power_operation_mode_no_
{
	ti_power_operation_mode_usb_default_c,
	ti_power_operation_mode_1p5A_c,
	ti_power_operation_mode_3A_c,
	ti_power_operation_mode_pd,
};

enum _ti_set_uor_dfp_no_
{
	ti_chk_uor_dfp_0,
	ti_set_uor_dfp_1,
	ti_set_uor_dfp_2,
	ti_set_uor_dfp_finish,
};

enum _ti_set_uor_ufp_no_
{
	ti_chk_uor_ufp_0,
	ti_set_uor_ufp_1,
	ti_set_uor_ufp_2,
	ti_set_uor_ufp_finish,
};

enum _ti_set_pdr_provide_no_
{
	ti_chk_pdr_provide_0,
	ti_set_pdr_provide_1,
	ti_set_pdr_provide_2,
	ti_set_pdr_provide_3,
	ti_set_pdr_provide_finish,
	ti_set_pdr_provide_Fail,
#if (TI_65988_SET_PDR_WA)
	ti_set_pdr_provide_WA,
#endif
};

enum _ti_set_pdr_consumer_no_
{
	ti_chk_pdr_consumer_0,
	ti_set_pdr_consumer_1,
	ti_set_pdr_consumer_2,
	ti_set_pdr_consumer_3,
	ti_set_pdr_consumer_finish,
	ti_set_pdr_consumer_fail,
#if (TI_65988_SET_PDR_WA)
	ti_set_pdr_consumer_WA,
#endif
};

enum _ti_set_pdr_accept_no_
{
	ti_chk_pdr_acceptr_0,
	ti_set_pdr_accept_finish,
};



enum _ti_get_alt_mode_no_
{
	ti_get_alt_mode_recipient,
	ti_get_alt_mode_connector_1,
	ti_get_alt_mode_1,
	ti_get_alt_mode_2,
	ti_get_alt_mode_3,
	ti_get_alt_mode_4,
	ti_get_alt_mode_5,
	ti_get_alt_mode_6,
	ti_get_alt_mode_finish,
	ti_get_alt_mode_END,
	ti_get_alt_mode_Fail,
};

#define PPM_SET_STATE(s)    do{pPPM.u8State = (s);}while(0)
#define PPM_SET_ERROR(e)    do{pPPM.u16ErrorInfo = (e);}while(0)

#define PPM_SET_CMD_TIMEOUT(cmd, timeout)    \
 do{pPPM.u8ProcessCmd = (cmd);  \
    pPPM.u32CmdTimeout = (timeout); \
    pPPM.u8ProcessCmd_step = 0; \
    PPM_SET_STATE(PPM_PROCESS_CMD); \
   }while(0)

//  #define PPM_SET_CMD_WAIT(cmd, event)    do{pPPM.u8ProcessCmd = (cmd);}while(0)

#define PPM_CMD_NOT_SUPPORT(portn)      ucsi_update_status(portn,(IDR_NOT_SUPPORTED | IDR_CMD_COMPLETED),0,PPM_WAIT_CMD_ACK)
#define PPM_CMD_ERROR(portn)            ucsi_update_status(portn,(IDR_ERROR | IDR_CMD_COMPLETED),0,PPM_WAIT_CMD_ACK)
#define PPM_CMD_COMPLETED(portn,len)    ucsi_update_status(portn,IDR_CMD_COMPLETED,(len),PPM_WAIT_CMD_ACK)
#define PPM_CMD_COMPLETED_GOTO_IDLE0(portn) ucsi_update_status(portn,IDR_CMD_COMPLETED,0,PPM_IDLE_0)
#define PPM_CMD_WAIT(portn)                 ucsi_update_status(portn,IDR_BUSY,0,PPM_PROCESS_CMD)


// OPM function
void ucsi_opm_set_alert(void);

// LPM function
UINT8 ucsi_lpm_get_event(unsigned long int *pEvent);
UINT8 ucsi_lpm_set_uom(UINT8 u8ConNum, UINT8 u8OpMode);
UINT8 ucsi_lpm_set_uor(UINT8 u8ConNum, UINT8 u8Role);
UINT8 ucsi_lpm_set_pdm(UINT8 u8ConNum, UINT8 u8OpMode);
UINT8 ucsi_lpm_set_pdr(UINT8 u8ConNum, UINT8 u8Role);
UINT8 ucsi_lpm_get_alt_num(UINT8 u8ConNum, UINT8 u8Recipient);
UINT8 ucsi_lpm_get_alt_id(UINT8 u8ConNum, UINT8 u8Recipient, UINT8 u8Index, UINT16 *pSVID, UINT32 *pMID);
UINT8 ucsi_lpm_get_cam_supported(UINT8 u8ConNum, UINT8 u8Index);
UINT8 ucsi_lpm_get_current_cam(UINT8 u8ConNum);

extern void lpm_reset(void);
extern void lpm_con_reset(void);
extern void lpm_set_notification_enable(void);
extern void lpm_get_connector_capability(void);
extern void lpm_set_uor(void);
extern void lpm_set_pdr(void);
extern void lpm_get_pdos(void);
extern void lpm_get_cable_property(void);
extern void lpm_get_connector_status(void);
extern void lpm_get_error_status(void);
extern void lpm_set_uom(void);
extern void lpm_set_pdm(void);
extern void lpm_set_new_cam(void);
extern void LPM_read_event(void);
extern void ppm_check_event(UINT8 portnum, UINT8 SyncEvent);
extern void lpm_get_alternate_modes(void);
extern void lpm_get_cam_support(void);
extern void lpm_get_current_cam(void);
extern UINT8 Change_PD_PR_Rule(UINT8 Port, UINT8 PD_Rule);

#if (AMD_MUX_ERROR_SUPPORT)
extern void CHK_AMD_Error_Handle(void);
extern void Reset_AMD_Error_Handle_Flags(void);
extern void CHK_MUX_Reset(void);
#endif //AMD_MUX_ERROR_SUPPORT

extern void  TiUcsiInit(UINT8 *pBuffer);
extern void  TiUcsiRun(void);
extern void  TiUcsiReset(void);
extern void  ucsi_update_status(UINT8 portnum, UINT8 CCI3, UINT8 u8DataLen, UINT8 u8NextState);

#endif
#endif
