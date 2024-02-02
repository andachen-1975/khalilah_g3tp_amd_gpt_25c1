/*******************************************************************************
* Copyright (C) 2016 ITE Tech. Inc. All rights reserved.
* FileName: ucsi.h
* Author  : Shawn Wang (ite01347)
* Version :
* Date    : 2016-3-22
* Brief   :
*******************************************************************************/
#ifndef _RTK_UCSI_H_
#define _RTK_UCSI_H_


#if (TYPEC_PD_TYPE == RTK_PD)


	// LPM event
	/* 0~15: Table 4-46 */
	//	#define LPM_EV_EXTERNAL_SUPPLY          BIT1
	//	#define LPM_EV_POWER_OP_MODE            BIT2
	//	#define LPM_EV_SUPPORTED_PROVIDER_CAP   BIT5
	//	#define LPM_EV_NEGOTIATED_POWER_LV      BIT6
	//	#define LPM_EV_PD_RESET_COMPLETE        BIT7
	//
	//	#define LPM_EV_SUPPORTED_CAM            BIT0
	//	#define LPM_EV_BC_STATUS                BIT1
	//	#define LPM_EV_CONNECTOR_PARTNER        BIT3
	//	#define LPM_EV_POWER_DIR                BIT4
	//	#define LPM_EV_CONNECT                  BIT6
	//	#define LPM_EV_ERROR                    BIT7
	//	/* 16~31: for process command check */
	//	#define LPM_EV_DEVICE_ATTACH            BIT0
	//	#define LPM_EV_HW_RESET                 BIT1
	//	#define LPM_EV_DATA_SWAP_DONE           BIT2
	//	#define LPM_EV_DATA_SWAP_FAIL           BIT3
	//	#define LPM_EV_PWR_SET_DONE             BIT4
	//	#define LPM_EV_PWR_SET_FAIL             BIT5
	//	#define LPM_EV_VDM_ENTER                BIT6
	//	#define LPM_EV_VDM_EXIT                 BIT7

	// OPM function
	//BYTE ucsi_opm_cmd_in(void);
	//void ucsi_opm_set_alert(void);

	// LPM function
	//BYTE ucsi_lpm_get_event(unsigned long int *pEvent);
	//BYTE ucsi_lpm_set_uom(BYTE u8ConNum, BYTE u8OpMode);
	//BYTE ucsi_lpm_set_uor(BYTE u8ConNum, BYTE u8Role);
	//BYTE ucsi_lpm_set_pdm(BYTE u8ConNum, BYTE u8OpMode);
	//BYTE ucsi_lpm_set_pdr(BYTE u8ConNum, BYTE u8Role);
	//BYTE ucsi_lpm_get_alt_num(BYTE u8ConNum, BYTE u8Recipient);
	//BYTE ucsi_lpm_get_alt_id(BYTE u8ConNum, BYTE u8Recipient, BYTE u8Index, WORD *pSVID, UINT32 *pMID);
	//BYTE ucsi_lpm_get_cam_supported(BYTE u8ConNum, BYTE u8Index);
	//BYTE ucsi_lpm_get_current_cam(BYTE u8ConNum);




	//#define PPM_CMD_COMPLETED1(len)		ucsi_update_status(0, IDR_CMD_COMPLETED,(len),PPM_WAIT_CMD_TOTAL_ACK)
	//	#define PPM_CMD_COMPLETED_GOTO_IDLE0()	ucsi_update_status(0,IDR_CMD_COMPLETED,0,PPM_IDLE_0)

	//	#define PPM_CMD_WAIT()					ucsi_update_status(0,IDR_BUSY,0,PPM_PROCESS_CMD)



	//******************************************************************************
	// PPM define
	//******************************************************************************
	//#define PPM_EVENT_QUEUE_SIZE	3
	// Base time 5ms
	// modify_ucsi>>
	//	#define PPM_TIMEOUT_RESEND_ACK					30
	//	#define PPM_TIMEOUT_RECEIVE_ACK					200
	//	#define PPM_TIMEOUT_RESEND_EVENT				30
	//	#define PPM_TIMEOUT_WAIT_CMD_ACK				180
	//	#define PPM_TIMEOUT_PPM_RESET					20
	//	#define PPM_TIMEOUT_CMD_ACK_CC_CI				20
	//	#define PPM_TIMEOUT_SET_NOTIFICATION_ENABLE		20
	//	#define PPM_TIMEOUT_GET_CONNECTOR_CAPABILITY	20
	//	#define PPM_TIMEOUT_GET_PDOS					20
	//	#define PPM_TIMEOUT_GET_CABLE_PROPERTY			20
	//	#define PPM_TIMEOUT_GET_CONNECTOR_STATUS		20
	//	#define PPM_TIMEOUT_CON_RESET					20
	//	#define PPM_TIMEOUT_DATA_SWAP					25
	//	#define PPM_TIMEOUT_PWR_SWAP					30
	//	#define PPM_TIMEOUT_VDM							30

	#define PPM_TIMEOUT_RESEND_ACK					300
	#define PPM_TIMEOUT_RECEIVE_ACK					500
	// modify_ucsi_and_oem_process>>
	//#define PPM_TIMEOUT_RESEND_EVENT				150
	#define PPM_TIMEOUT_RESEND_EVENT				300
	// modify_ucsi_and_oem_process<<
	#define PPM_TIMEOUT_WAIT_CMD_ACK				2500
	#define PPM_TIMEOUT_PPM_RESET					200
	// modify_ucsi_and_oem_process>>
	//#define PPM_TIMEOUT_PROCESS_CMD_STATE			5000
	#define PPM_TIMEOUT_PROCESS_CMD_STATE			3000
	// modify_ucsi_and_oem_process<<
	#define PPM_TIMEOUT_Qevent						300
	#define PPM_TIMEOUT_HANGUP						5000
	// modify_ucsi<<
	// add_p2p_function>>
	#define PPM_Qevent_ACK_TIME						80
	// add_p2p_function<<



	//FUNCT_PTR_V_V (*PPM_FUNC)(void);


#endif


#if (TYPEC_PD_TYPE & RTK_PD)

#define really_read_rtpd


// PPM features
#ifdef really_read_rtpd
	//#define _rtSUPPORT_SET_UOM_					1
	//#define _rtSUPPORT_SET_PDM_					0
	//#define _rtSUPPORT_ALT_MODE_DETAILS_		1 //TODO
	//#define _rtSUPPORT_ALT_MODE_OVERRIDE_		1 //TODO
	//#define _rtSUPPORT_PDO_DETAIL_				1 //TODO
	//#define _rtSUPPORT_CABLE_DETAILS_			1 //TODO
	//#define _rtSUPPORT_EXT_SUPPLY_NOTIFICATION_	1
	//#define _rtSUPPORT_PD_RESET_NOTIFICATION_	1
#else
	#define _rtSUPPORT_SET_UOM_					0
	#define _rtSUPPORT_SET_PDM_					0
	#define _rtSUPPORT_ALT_MODE_DETAILS_		1 //TODO
	#define _rtSUPPORT_ALT_MODE_OVERRIDE_		0 //TODO
	#define _rtSUPPORT_PDO_DETAIL_				1 //TODO
	#define _rtSUPPORT_CABLE_DETAILS_			1 //TODO
	#define _rtSUPPORT_EXT_SUPPLY_NOTIFICATION_	0
	#define _rtSUPPORT_PD_RESET_NOTIFICATION_	1


#endif



#define lpm_readevent_finish		0x01
#define lpm_readevent_not_finish	0x00

// Base time 5ms
// modify_ucsi>>
//	#define PPM_TIMEOUT_RESEND_ACK					30
//	#define PPM_TIMEOUT_RECEIVE_ACK					200
//	#define PPM_TIMEOUT_RESEND_EVENT				30
//	#define PPM_TIMEOUT_WAIT_CMD_ACK				180
//	#define PPM_TIMEOUT_PPM_RESET					20
//	#define PPM_TIMEOUT_CMD_ACK_CC_CI				20
//	#define PPM_TIMEOUT_SET_NOTIFICATION_ENABLE		20
//	#define PPM_TIMEOUT_GET_CONNECTOR_CAPABILITY	20
//	#define PPM_TIMEOUT_GET_PDOS					20
//	#define PPM_TIMEOUT_GET_CABLE_PROPERTY			20
//	#define PPM_TIMEOUT_GET_CONNECTOR_STATUS		20
//	#define PPM_TIMEOUT_CON_RESET					20
//	#define PPM_TIMEOUT_DATA_SWAP					25
//	#define PPM_TIMEOUT_PWR_SWAP					30
//	#define PPM_TIMEOUT_VDM							30

#define PPM_TIMEOUT_RESEND_ACK					300
#define PPM_TIMEOUT_RECEIVE_ACK					500
// modify_ucsi_and_oem_process>>
//#define PPM_TIMEOUT_RESEND_EVENT				150
#define PPM_TIMEOUT_RESEND_EVENT				300
// modify_ucsi_and_oem_process<<
#define PPM_TIMEOUT_WAIT_CMD_ACK				2500
#define PPM_TIMEOUT_PPM_RESET					200
// modify_ucsi_and_oem_process>>
//#define PPM_TIMEOUT_PROCESS_CMD_STATE			5000
#define PPM_TIMEOUT_PROCESS_CMD_STATE			3000
// modify_ucsi_and_oem_process<<
#define PPM_TIMEOUT_Qevent						300
#define PPM_TIMEOUT_HANGUP						5000
// modify_ucsi<<
// add_p2p_function>>
#define PPM_Qevent_ACK_TIME						80
// add_p2p_function<<


typedef struct _get_lpm_event_func_
{
	FUNCT_PTR_B_B check_external_supply;
	FUNCT_PTR_B_B check_power_operation;
	FUNCT_PTR_B_B check_connector_partner_flag;
	FUNCT_PTR_B_B check_connector_partner_type;
	FUNCT_PTR_B_B check_power_direction;
	FUNCT_PTR_B_B check_connector_status;
} get_lpm_event_func;


typedef struct _sel_lpm_func_no_
{
	BYTE portnum_on_vendor_pd;	// vendor pd port num
	FUNCT_PTR_B_BS Func_get_event;
	FUNCT_PTR_V_B *driver;
} sel_lpm_func;

extern const sel_lpm_func select_lpm_func[];

extern void RtkUcsiInit(UINT8 *pBuffer);
extern void RtkUcsiRun(void);
extern void RtkUcsiReset(void);
extern void rt_ucsi_update_status(BYTE portnum, BYTE CCI3, BYTE u8DataLen, BYTE u8NextState);
extern void rtPPM_SET_STATE(BYTE s);
extern void rtPPM_SET_ERROR(WORD e);
//extern void PPM_SET_CMD_TIMEOUT(BYTE cmd);
//extern BYTE ppm_get_portnum_on_vendor_pd(BYTE portnum_in_total_pd);


#define rtPPM_CMD_NOT_SUPPORT()	rt_ucsi_update_status(0, (IDR_NOT_SUPPORTED | IDR_CMD_COMPLETED), 0, PPM_WAIT_CMD_ACK)

#define rtPPM_CMD_COMPLETED(len)		rt_ucsi_update_status(0, IDR_CMD_COMPLETED, (len), PPM_WAIT_CMD_ACK)


#endif

#endif // } _RTK_UCSI_H_

