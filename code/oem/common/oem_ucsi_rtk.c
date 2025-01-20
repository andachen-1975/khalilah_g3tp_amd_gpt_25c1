/*******************************************************************************
* Copyright (C) 2016 ITE Tech. Inc. All rights reserved.
* FileName: UCSI.C
* Author  :
* Version :
* Date    :
* Brief   :
*******************************************************************************/
/* Include all header file */
#include "..\include.h"
#include "oem_include.h"
//#include <string.h>
/*-----------------------------------------------------------------------------
 * Local Parameter Process Definition
 *---------------------------------------------------------------------------*/
#define DEBUG_RTKPDFW            FALSE

/*-----------------------------------------------------------------------------
 * Depends on parameter definition
 *---------------------------------------------------------------------------*/
#if (DEBUG_RTKPDFW)
	#define RTKPD_RamDebug(x)        RamDebug(x)
#else
	#define RTKPD_RamDebug(x)        {}
#endif

const BYTE  empty_ucsi_table[]=
{
	0x00
};



#if ((UCSI_SUPPORT) && (TYPEC_PD_TYPE & RTK_PD))



static BYTE ppm_get_portnum_on_vendor_pd(BYTE portnum_in_total_pd);

const sel_lpm_func  select_lpm_func[] =
{
	//	{ 0,read_rt_lpm_event,&rt_lpm_driver},
	//	{ 0x00,0x00,0x00},
	{ RT_PD_PORT0_ACCESS_PORTNUM,read_rt_lpm_event,(FUNCT_PTR_V_B *) &rt_lpm_driver},
#if (PD_PortAll>1)
	{ RT_PD_PORT1_ACCESS_PORTNUM,read_rt_lpm_event,(FUNCT_PTR_V_B *) &rt_lpm_driver},
#endif
};
/*------------------------------------------------------------------------------
    Setting for UCSI HAL
------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------
    Macro for UCSI HAL
------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------
    Parameter for UCSI HAL
------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
    OPM side
------------------------------------------------------------------------------*/

/****************************************************************************
#* WigglePin:                                                         *
#*                                                                          *
#***************************************************************************/
static void WigglePin(BYTE Event_type, BYTE Event_No)
{
	RTKPD_RamDebug(0x1F);
	ECQEvent(Event_No,Event_type);
}


//******************************************************************************
// Function name:
//   ucsi_opm_set_alert()
// Description:
//   EC calls method to inform BIOS about completion of command
// Arguments:
//   n/a
// Return Values:
//   n/a
// Note:
//   n/a
//******************************************************************************
static void ucsi_opm_set_alert(void)
{
	if (pPPM.u16NotifyMask & NT_CMD_COMPLETED)
	{
		//WigglePin(0x81,UCSI_Event);
		WigglePin(SCIMODE_FORCE,Q_UCSI_CMD_COMPLETE);
		// add_p2p_function>>
		pPPM.q_ack_time = 0;
		// add_p2p_function<<
	}
}

/*------------------------------------------------------------------------------
    LPM side
------------------------------------------------------------------------------*/

//#if (_rtSUPPORT_SET_UOM_)
//******************************************************************************
// Function name:
//   ucsi_lpm_set_uom()
// Description:
//   Set USB operation mode
// Arguments:
//   u8ConNum: connector number
//   u8OpMode: enum _USB_OPERATION_MODE_ROLE_
// Return Values:
//   0: success, 1: wait, other: fail
// Note:
//   n/a
//******************************************************************************
//static BYTE ucsi_lpm_set_uom(BYTE u8ConNum, BYTE u8OpMode)
//{
//	return 0;
//}
//#endif // } _SUPPORT_SET_UOM_

//#if (_rtSUPPORT_SET_PDM_)
//	//	//******************************************************************************
//	//	// Function name:
//	//	//   ucsi_lpm_set_pdm()
//	//	// Description:
//	//	//   Set power direction mode
//	//	// Arguments:
//	//	//   u8ConNum: connector number
//	//	//   u8OpMode: enum _POWER_DIRECTION_MODE_ROLE_
//	//	// Return Values:
//	//	//   0: success, 1: wait, other: fail
//	//	// Note:
//	//	//   n/a
//	//	//******************************************************************************
//	//	BYTE ucsi_lpm_set_pdm(BYTE u8ConNum,BYTE u8OpMode)
//	//	{
//	//		return 0;
//	//	}
//#endif // } _SUPPORT_SET_PDM_

//#if (_rtSUPPORT_ALT_MODE_DETAILS_)
//******************************************************************************
// Function name:
//   ucsi_lpm_get_alt_num()
// Description:
//   Get number of alternate mode
// Arguments:
//   u8ConNum: connector number
//   u8Recipient: enum _RECIPIENT_NUM_
// Return Values:
//   Number of alternate mode
// Note:
//   n/a
//******************************************************************************
//static BYTE ucsi_lpm_get_alt_num(BYTE u8ConNum, BYTE u8Recipient)
//{
//	//TOOD
//	return 0;
//}

//******************************************************************************
// Function name:
//   ucsi_lpm_get_alt_id()
// Description:
//   Get SVID & MID of alternate mode
// Arguments:
//   u8ConNum: connector number
//   u8Recipient: enum _RECIPIENT_NUM_
//   u8Index: alternate mode index
//   pSVID: SVID data pointer
//   pMID: MID data pointer
// Return Values:
//   0: success, other: fail
// Note:
//   n/a
//******************************************************************************
//static BYTE ucsi_lpm_get_alt_id(BYTE u8ConNum, BYTE u8Recipient, BYTE u8Index, WORD *pSVID, UINT32 *pMID)
//{
//	//TOOD
//	return 0;
//}

//******************************************************************************
// Function name:
//   ucsi_lpm_get_cam_supported()
// Description:
//   Check connector alternate mode supported
// Arguments:
//   u8ConNum: connector number
//   u8Index: alternate mode index
// Return Values:
//   TRUE or FALSE
// Note:
//   n/a
//******************************************************************************
//static BYTE ucsi_lpm_get_cam_supported(BYTE u8ConNum, BYTE u8Index)
//{
//	//TOOD
//	return FALSE;
//}

//******************************************************************************
// Function name:
//   ucsi_get_current_cam()
// Description:
//   Get current connector alternate mode
// Arguments:
//   u8ConNum: connector number
// Return Values:
//   Alternate mode index
// Note:
//   n/a
//******************************************************************************
//static BYTE ucsi_lpm_get_current_cam(BYTE u8ConNum)
//{
//	//TODO
//	return 0;
//}
//#endif // } _SUPPORT_ALT_MODE_DETAILS_

//******************************************************************************
// PPM parameter
//******************************************************************************
//


void rtPPM_SET_STATE(BYTE s)
{
	pPPM.u32CmdTimeout = 0;
	pPPM.u8State = s;
	pPPM.u8finistateCmd = 0;
	pPPM.u8finistate_step = 0;
	pPPM.delay = 0;
}

void rtPPM_SET_ERROR(WORD e)
{
	pPPM.u16ErrorInfo = e;
	rt_ucsi_update_status(0, (IDR_ERROR | IDR_CMD_COMPLETED), 0, PPM_WAIT_CMD_ACK);
}

static void rtPPM_SET_CMD_TIMEOUT(BYTE cmd)
{
	// ucsi>>
	//pPPM.u8finistateCmd = cmd;
	rtPPM_SET_STATE(PPM_PROCESS_CMD);
	pPPM.u8finistateCmd = cmd;
	// ucsi<<
}


//******************************************************************************
// PPM function
//******************************************************************************
void RtkUcsiReset(void)
{
	typec_port_status_data uECevent_Port_tmp[PPM_NUM_CONNECTORS];	// we will save typec port status even running UcsiInit
	P_UCSI_DATA p = pPPM.pUCSI;
	BYTE u8State_tmp		  = pPPM.u8State;
	BYTE u8finistateCmd_tmp   = pPPM.u8finistateCmd;
	BYTE u8finistate_step_tmp = pPPM.u8finistate_step;
	memcpy(&uECevent_Port_tmp[0],&pPPM.uECevent_Port[0],sizeof(typec_port_status_data)*PPM_NUM_CONNECTORS);
	memset((UINT8 *)&pPPM, 0x00, sizeof(T_PPM_HANDLE));

	// modify_ucsi>>
	//if (u8State_tmp == PPM_PROCESS_OEM_CMD)
	if (u8State_tmp == PPM_PROCESS_OEM_CMD
			||u8State_tmp == PPM_READ_LPM_EVENT)
		//				||u8State_tmp == PPM_RESET_STATE)
		// modify_ucsi<<
	{
		pPPM.u8State = u8State_tmp;
		pPPM.u8finistateCmd = u8finistateCmd_tmp;
		pPPM.u8finistate_step = u8finistate_step_tmp;
	}

	memcpy(&pPPM.uECevent_Port[0],&uECevent_Port_tmp[0],sizeof(typec_port_status_data)*PPM_NUM_CONNECTORS);
	pPPM.pUCSI = p;
}

void rt_ucsi_update_status(BYTE portnum, BYTE CCI3, BYTE u8DataLen, BYTE u8NextState)
{
	rtPPM_SET_STATE(u8NextState);
	pPPM.pUCSI->unCCI.field.b7CCI = portnum;
	pPPM.pUCSI->unCCI.byte[3] = CCI3;
	pPPM.pUCSI->unCCI.field.b8DataLen = (u8DataLen > UCSI_MAX_DATA_LENGTH) ? UCSI_MAX_DATA_LENGTH : u8DataLen;
	ucsi_opm_set_alert();

	if (CCI3&IDR_ERROR)
	{
		RTKPD_RamDebug(0xC1);
		RTKPD_RamDebug(CCI3);
		RTKPD_RamDebug(0xC2);
		RTKPD_RamDebug(u8NextState);
	}

	// +EDWU20250120
#if 1

	if (u8NextState != PPM_WAIT_CMD_ACK)
	{
		pPPM.con_num = 0;
	}

#else
	//+ modify_ucsi_function>>
	pPPM.con_num = 0;
	//+ modify_ucsi_function<<
#endif
	// -EDWU20250120
}

static BYTE ucsi_check_notify_event_is_empty(void)
{
	BYTE i;

	for (i = 0; i < PPM_NUM_CONNECTORS; i++)
	{
		if (pPPM.u16Event[i])
		{
			return FALSE;
		}
	}

	return TRUE;
}

static void ucsi_send_port_notify_event(void)
{
	BYTE i;

	//+ modify_ucsi_function>>
	//	for (i = 0; i < PPM_NUM_CONNECTORS; i++)
	//	{
	//		if (pPPM.u16Event[i])
	//		{
	//			pPPM.pUCSI->unCCI.field.b7CCI = 1 + i;
	//			WigglePin(0x81,UCSI_Event);
	//			//pPPM.u32CmdTimeout = PPM_TIMEOUT_RESEND_EVENT;
	//		}
	//	}
	if (pPPM.u16NotifyMask & NT_CMD_COMPLETED)
	{
		for (i = 0; i < PPM_NUM_CONNECTORS; i++)
		{
			if (pPPM.u16Event[i])
			{
				pPPM.pUCSI->unCCI.field.b7CCI = 1 + i;
				//WigglePin(0x81,UCSI_Event);
				WigglePin(SCIMODE_FORCE,Q_UCSI_CMD_COMPLETE);
				// add_p2p_function>>
				pPPM.q_ack_time = 0;
				// add_p2p_function<<
				//pPPM.u32CmdTimeout = PPM_TIMEOUT_RESEND_EVENT;
			}
		}
	}

	//+ modify_ucsi_function<<
}

static void ucsi_process_async_event(void)
{
	if (!ucsi_check_notify_event_is_empty())		// not empty
	{
		// set wait status
		//+ modify_ucsi_function>>
		//			if ((pPPM.u32CmdTimeout % PPM_TIMEOUT_RESEND_EVENT) == 0)
		//			{
		//				if (pPPM.u16NotifyMask & NT_CMD_COMPLETED)
		//				{
		ucsi_send_port_notify_event();
		//				}
		//			}
		//+ modify_ucsi_function<<
	}

	// modify_ucsi>>
	//		else
	//		{
	//		pPPM.con_num = 0;
	//
	//		if (hook_check_oem_pd_service())
	//		{
	//			rtPPM_SET_STATE(PPM_PROCESS_OEM_CMD);
	//		}
	//		else
	//		{
	//			rtPPM_SET_STATE(PPM_READ_LPM_EVENT);
	//		}
	//		}
	// modify_ucsi<<
}

// modify_ucsi>>
static void ucsi_process_read_event_and_oem_cmd(void)
{
	pPPM.con_num = 0;
	// add_p2p_function>>
	//		if (hook_check_oem_pd_service())
	//		{
	//			rtPPM_SET_STATE(PPM_PROCESS_OEM_CMD);
	//		}
	//		else
	//		{
	//			rtPPM_SET_STATE(PPM_READ_LPM_EVENT);
	//		}
	rtPPM_SET_STATE(PPM_READ_LPM_EVENT);
	// add_p2p_function<<
}
// modify_ucsi<<

//******************************************************************************
// UCSI command function
//******************************************************************************
static void ucsi_ppm_reset(void)
{
	UcsiInit(UCSI_Data);
	//pPPM.pUCSI->unCCI3.byte = IDR_RESET_COMPLETED;
	// modify_ucsi>>
	rtPPM_SET_STATE(PPM_RESET_STATE);
	RTKPD_RamDebug(0x5E);
	RTKPD_RamDebug(pPPM.u8State);
	//	rtPPM_SET_CMD_TIMEOUT(CMD_PPM_RESET);
	// modify_ucsi<<
}

static void ucsi_cancel(void)
{
	//TODO: cancel command
	pPPM.con_num = 0;
	rt_ucsi_update_status(0, (IDR_CANCEL_COMPLETED | IDR_CMD_COMPLETED), 0, PPM_WAIT_CMD_ACK);
}

static void ucsi_connector_reset(void)
{
	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		rtPPM_SET_CMD_TIMEOUT(CMD_CONNECTOR_RESET);
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}
}

static void ucsi_ack_cc_ci(void)
{
	// 		bit16: connector change ack. bit17: cmd completed ack.
	//		if(IS_MASK_SET(pPPM.pUCSI->stControl.pCmdSpec[0],BIT0))
	//		{	// clear wait status
	//
	//		}
	//
	//		if(IS_MASK_SET(pPPM.pUCSI->stControl.pCmdSpec[0], BIT1))
	//		{	// clear error status
	//			if( pPPM.u8ProcessCmd == CMD_GET_ERROR_STATUS )
	//			{
	//				pPPM.u16ErrorInfo = 0;
	//			}
	//		}
	//		rt_ucsi_update_status(0,IDR_ACK_CMD,0,PPM_WAIT_ASYNC_EV_ACK);
}

static void ucsi_set_notification(void)
{
	pPPM.con_num = 0;
	// ucsi>>
	pPPM.totalconnum = 0;
	// ucsi<<
	// Note: need to check Endian issue
	pPPM.u16NotifyMask = ((pPPM.pUCSI->stControl.pCmdSpec[1] << 8) | pPPM.pUCSI->stControl.pCmdSpec[0]);
#ifdef really_read_rtpd
#else
#if (!_rtSUPPORT_ALT_MODE_DETAILS_)
	pPPM.u16NotifyMask &= ~NT_SUPPORTED_CAM_CHANGE;
#endif // _SUPPORT_ALT_MODE_DETAILS_
#if (!_rtSUPPORT_PDO_DETAIL_)
	pPPM.u16NotifyMask &= ~(NT_NEGOTIATED_POWER_LV_CHANGE | NT_SUPPORTED_PROVIDER_CAP_CHANGE);
#endif // _SUPPORT_PDO_DETAIL_
#if (!_rtSUPPORT_EXT_SUPPLY_NOTIFICATION_)
	pPPM.u16NotifyMask &= ~NT_EXT_SUPPLY_CHANGE;
#endif // _SUPPORT_EXT_SUPPLY_NOTIFICATION_
#if (!_rtSUPPORT_PD_RESET_NOTIFICATION_)
	pPPM.u16NotifyMask &= ~NT_PD_RESET_COMPLETE;
#endif // _SUPPORT_PD_RESET_NOTIFICATION_
#endif

	if (pPPM.u16NotifyMask)
	{
		// ucsi>>
		rtPPM_SET_STATE(PPM_SET_NOTIFY_EVENT);
		// ucsi<<
	}
	else
	{
		UcsiInit(UCSI_Data);
	}
}

static void ucsi_get_capability(void)
{
	//+ modify_ucsi_function>>
#ifdef really_read_rtpd	// real reading from realtek pd
	pPPM.con_num = 0;
	rtPPM_SET_CMD_TIMEOUT(CMD_GET_CAPABILITY);
#else	// real reading from realtek pd
	BYTE u32OptionalFeature0 = (0x00
#if (_rtSUPPORT_SET_UOM_)
								| CAP_OPT_SET_UOM
#endif // _SUPPORT_SET_UOM_
#if (_rtSUPPORT_SET_PDM_)
								| CAP_OPT_SET_PDM
#endif // _SUPPORT_SET_PDM_
#if (_rtSUPPORT_ALT_MODE_DETAILS_)
								| CAP_OPT_ALT_MODE_DETAILS
#endif // _SUPPORT_ALT_MODE_DETAILS_
#if (_rtSUPPORT_ALT_MODE_OVERRIDE_)
								| CAP_OPT_ALT_MODE_OVERRIDE
#endif // _SUPPORT_ALT_MODE_OVERRIDE_
#if (_rtSUPPORT_PDO_DETAIL_)
								| CAP_OPT_PDO_DETAIL
#endif // _SUPPORT_PDO_DETAIL_
#if (_rtSUPPORT_CABLE_DETAILS_)
								| CAP_OPT_CABLE_DETAILS
#endif // _SUPPORT_CABLE_DETAILS_
#if (_rtSUPPORT_EXT_SUPPLY_NOTIFICATION_)
								| CAP_OPT_EXT_SUPPLY_NOTIFICATION
#endif // _SUPPORT_EXT_SUPPLY_NOTIFICATION_
#if (_rtSUPPORT_PD_RESET_NOTIFICATION_)
								| CAP_OPT_PD_RESET_NOTIFICATION
#endif // _SUPPORT_RESET_NOTIFICATION_
							   );
	BYTE u32OptionalFeature1 = 0;
	BYTE u32OptionalFeature2 = 0;
	// PPM capabilities
#define PPM_ATTRIBUTES0		(CAP_ATTR_USB_POWER_DELIVERY | CAP_ATTR_USB_TYPE_C_CURRENT)
#define PPM_ATTRIBUTES1		(CAP_ATTR_POWER_SOURCE_AC)
#define PPM_NUM_CONNECTORS			1
#define PPM_OPTIONAL_FEATURES		0x00
	//#define PPM_NUM_ALT_MODES 	0
#define PPM_NUM_ALT_MODES			1
#define PPM_BC_VERSION				0x0120		//v1.2
#define PPM_PD_VERSION				0x0300		//v3.0
#define PPM_USB_TYPE_C_VERSION		0x0130		//v1.3
	// modify_ucsi<<
#define PPM_SVID					0x048D		//TODO
#define PPM_MID						0x12345678	//TODO
	P_CAPABILITY_DATA p = (P_CAPABILITY_DATA)(pPPM.pUCSI->pMsgIn);
	pPPM.con_num = 0;
	p->bmAttributes[0] = PPM_ATTRIBUTES0;
	p->bmAttributes[1] = PPM_ATTRIBUTES1;
	p->bNumConnectors = PPM_NUM_CONNECTORS & 0x7F;
	p->bmOptionalFeatures[0] = u32OptionalFeature0;
	p->bmOptionalFeatures[1] = u32OptionalFeature1;
	p->bmOptionalFeatures[2] = u32OptionalFeature2;
	p->bNumAltModes = PPM_NUM_ALT_MODES & 0x7F;;
	p->bcdBCVersion[0] = PPM_BC_VERSION & 0xFF;
	p->bcdBCVersion[1] = (PPM_BC_VERSION >> 8) & 0xFF;
	p->bcdPDVersion[0] = PPM_PD_VERSION & 0xFF;
	p->bcdPDVersion[1] = (PPM_PD_VERSION >> 8) & 0xFF;
	p->bcdUSBTypeCVersion[0] = PPM_USB_TYPE_C_VERSION & 0xFF;
	p->bcdUSBTypeCVersion[1] = (PPM_USB_TYPE_C_VERSION >> 8) & 0xFF;
	rtPPM_CMD_COMPLETED(0x10);
#endif
	//+ modify_ucsi_function<<
}

static void ucsi_get_connector_capability(void)
{
	pPPM.con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;
	//+ modify_ucsi_function>>
#ifdef really_read_rtpd	// real reading from realtek pd

	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		rtPPM_SET_CMD_TIMEOUT(CMD_GET_CONNECTOR_CAPABILITY);
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}

#else	// real reading from realtek pd

	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		pPPM.pUCSI->pMsgIn[0] = CON_CAP_ALT_MODE|CON_CAP_USB_3|CON_CAP_USB_2|CON_CAP_DRP|CON_CAP_UFP_ONLY|CON_CAP_DFP_ONLY;		// RS5
		pPPM.pUCSI->pMsgIn[1] = CON_CAP_Provider | CON_CAP_Consumer;
		rtPPM_CMD_COMPLETED(2);		// if success
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}

#endif
	//+ modify_ucsi_function<<
}

static void ucsi_set_uom(void)
{
#ifdef really_read_rtpd

	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		rtPPM_SET_CMD_TIMEOUT(CMD_SET_UOM);
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}

#else
#if (_rtSUPPORT_SET_UOM_)

	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		rtPPM_SET_CMD_TIMEOUT(CMD_SET_UOM);
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}

#else
	rtPPM_CMD_NOT_SUPPORT();
#endif
#endif
}

static void ucsi_set_uor(void)
{
	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		// do command
		rtPPM_SET_CMD_TIMEOUT(CMD_SET_UOR);
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}
}

static void ucsi_set_pdm(void)
{
#ifdef really_read_rtpd

	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		rtPPM_SET_CMD_TIMEOUT(CMD_SET_PDM);
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}

#else
#if (_rtSUPPORT_SET_PDM_)

	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		rtPPM_SET_CMD_TIMEOUT(CMD_SET_PDM);
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}

#else
	rtPPM_CMD_NOT_SUPPORT();
#endif
#endif
}

static void ucsi_set_pdr(void)
{
	pPPM.con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		// do command
		rtPPM_SET_CMD_TIMEOUT(CMD_SET_PDR);
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}
}

static void ucsi_get_alt_mode(void)
{
#ifdef really_read_rtpd
	pPPM.con_num = (pPPM.pUCSI->stControl.pCmdSpec[1] & 0x7F) - 1;

	//+ modify_ucsi_function<<
	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		// do command
		rtPPM_SET_CMD_TIMEOUT(CMD_GET_ALTERNATE_MODES);
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}

#else
#if (_rtSUPPORT_ALT_MODE_DETAILS_)
	pPPM.con_num = (pPPM.pUCSI->stControl.pCmdSpec[1] & 0x7F) - 1;

	//+ modify_ucsi_function<<
	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		// do command
		rtPPM_SET_CMD_TIMEOUT(CMD_GET_ALTERNATE_MODES);
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}

#else
	rtPPM_CMD_NOT_SUPPORT();
#endif
#endif
}

static void ucsi_get_cam_supported(void)
{
#ifdef really_read_rtpd
	pPPM.con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		// do command
		rtPPM_SET_CMD_TIMEOUT(CMD_GET_CAM_SUPPORTED);
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}

#else
#if (_rtSUPPORT_ALT_MODE_DETAILS_)
	pPPM.con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		// do command
		rtPPM_SET_CMD_TIMEOUT(CMD_GET_CAM_SUPPORTED);
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}

#else
	rtPPM_CMD_NOT_SUPPORT();
#endif
#endif
}

static void ucsi_get_current_cam(void)
{
#ifdef really_read_rtpd
	pPPM.con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		// do command
		rtPPM_SET_CMD_TIMEOUT(CMD_GET_CURRENT_CAM);
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}

#else
#if (_rtSUPPORT_ALT_MODE_DETAILS_)
	//		if (pPPM.con_num < PPM_NUM_CONNECTORS)
	//		{
	//			if (ucsi_lpm_get_alt_num(pPPM.con_num, RECIPIENT_CONN) != 0)
	//			{
	//				pPPM.pUCSI->pMsgIn[0] = ucsi_lpm_get_current_cam(con_num);
	//				rtPPM_CMD_COMPLETED(1);
	//			}
	//			else
	//			{
	//				//rtPPM_SET_ERROR(ERR_INVALID_CMD_SPEC_PARAMETER);
	//				rtPPM_CMD_COMPLETED(0);
	//			}
	//		}
	//		else
	//		{
	//			rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	//		}
	pPPM.con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		// do command
		rtPPM_SET_CMD_TIMEOUT(CMD_GET_CURRENT_CAM);
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}

#else
	rtPPM_CMD_NOT_SUPPORT();
#endif
#endif
}

static void ucsi_set_new_cam(void)
{
#ifdef really_read_rtpd
	pPPM.con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		// do command
		rtPPM_SET_CMD_TIMEOUT(CMD_SET_NEW_CAM);
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}

#else
#if (_rtSUPPORT_ALT_MODE_OVERRIDE_)
	//		BYTE enter_or_exit = (pPPM.pUCSI->stControl.pCmdSpec[0] >> 7);
	//		BYTE new_cam = pPPM.pUCSI->stControl.pCmdSpec[1];
	//		BYTE *pParm = pPPM.pUCSI->stControl.pCmdSpec + 2;
	//		BYTE rtn;
	//
	//		if (pPPM.con_num < PPM_NUM_CONNECTORS)
	//		{
	//			rtPPM_CMD_COMPLETED(0);
	//		}
	//		else
	//		{
	//			rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	//		}
	pPPM.con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		// do command
		rtPPM_SET_CMD_TIMEOUT(CMD_SET_NEW_CAM);
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}

#else
	rtPPM_CMD_NOT_SUPPORT();
#endif
#endif
}

static void ucsi_get_pdo(void)
{
#ifdef really_read_rtpd

	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		rtPPM_SET_CMD_TIMEOUT(CMD_GET_PDOS);
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}

#else
#if (_rtSUPPORT_PDO_DETAIL_)

	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		rtPPM_SET_CMD_TIMEOUT(CMD_GET_PDOS);
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}

#else
	rtPPM_CMD_NOT_SUPPORT();
#endif
#endif
}

static void ucsi_get_cable_property(void)
{
#ifdef really_read_rtpd

	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		//+ modify_ucsi_function>>
		rtPPM_SET_CMD_TIMEOUT(CMD_GET_CABLE_PROPERTY);
		//+ modify_ucsi_function<<
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}

#else
#if (_rtSUPPORT_CABLE_DETAILS_)

	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		//+ modify_ucsi_function>>
		rtPPM_SET_CMD_TIMEOUT(CMD_GET_CABLE_PROPERTY);
		//+ modify_ucsi_function<<
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}

#else
	rtPPM_CMD_NOT_SUPPORT();
#endif
#endif
}

static void ucsi_get_connector_status(void)
{
	if (pPPM.con_num < PPM_NUM_CONNECTORS)
	{
		rtPPM_SET_CMD_TIMEOUT(CMD_GET_CONNECTOR_STATUS);
	}
	else
	{
		rtPPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
	}
}

static void ucsi_get_error_status(void)
{
	pPPM.con_num = 0;
	rtPPM_SET_CMD_TIMEOUT(CMD_GET_ERROR_STATUS);
}

// UCSI function list
static const FUNCT_PTR_V_V  pfnUCSIFunc[CMD_MAX_IDX] =
{
	NULL,										// rt_ppm_null,					// NULL						// 0x00
	ucsi_ppm_reset,								// rt_ppm_reset,					// CMD_PPM_RESET					// 0x01 //Required
	ucsi_cancel,								// rt_ppm_null,					// CMD_CANCEL					// 0x02 //R
	ucsi_connector_reset,						// rt_lpm_con_reset,				// CMD_CONNECTOR_RESET				// 0x03 //R
	ucsi_ack_cc_ci,								// rt_lpm_ack_cc_ci,				// CMD_ACK_CC_CI					// 0x04 //R
	ucsi_set_notification,						// rt_lpm_set_notification_enable,	// CMD_SET_NOTIFICATION_ENABLE		// 0x05 //R
	ucsi_get_capability,						// rt_lpm_get_capability,			// CMD_GET_CAPABILITY				// 0x06 //R
	ucsi_get_connector_capability,				// rt_lpm_get_connector_capability,	// CMD_GET_CONNECTOR_CAPABILITY		// 0x07 //R
	ucsi_set_uom,								// rt_lpm_set_uom,				// CMD_SET_UOM					// 0x08 //Optional
	ucsi_set_uor,								// rt_lpm_set_uor,				// CMD_SET_UOR					// 0x09 //R
	ucsi_set_pdm,								// rt_lpm_set_pdm,				// CMD_SET_PDM					// 0x0A //O
	ucsi_set_pdr,								// rt_lpm_set_pdr,				// CMD_SET_PDR					// 0x0B //R
	ucsi_get_alt_mode,							// rt_lpm_get_alternate_mode,		// CMD_GET_ALTERNATE_MODES			// 0x0C //O
	ucsi_get_cam_supported,						// rt_lpm_get_cam_supported,		// CMD_GET_CAM_SUPPORTED			// 0x0D //O
	ucsi_get_current_cam,						// rt_lpm_get_current_cam,			// CMD_GET_CURRENT_CAM				// 0x0E //O
	ucsi_set_new_cam,							// rt_lpm_set_new_cam,				// CMD_SET_NEW_CAM				// 0x0F //O
	ucsi_get_pdo,								// rt_lpm_get_pdos,				// CMD_GET_PDOS					// 0x10 //O
	ucsi_get_cable_property,					// rt_lpm_get_cable_property,		// CMD_GET_CABLE_PROPERTY			// 0x11 //O
	ucsi_get_connector_status,					// rt_lpm_get_connector_status,		// CMD_GET_CONNECTOR_STATUS			// 0x12 //R
	ucsi_get_error_status						// rt_lpm_get_error_status,			// CMD_GET_ERROR_STATUS			// 0x13 //R
};

static void ucsi_command_parser(BYTE u8Cmd)
{
	// modify_ucsi>>
	//		pPPM.E0cmd = u8Cmd;
	pPPM.E0cmd = 0;
	// modify_ucsi<<

	if ((u8Cmd > CMD_RESERVED) && (u8Cmd < CMD_MAX_IDX))
	{
		pPPM.con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;
		pPPM.pUCSI->unCCI.byte[0] = 0;
		pPPM.pUCSI->unCCI.byte[1] = 0;
		pPPM.pUCSI->unCCI.byte[2] = 0;
		pPPM.pUCSI->unCCI.byte[3] = 0;
		pPPM.pUCSI->stControl.u8Cmd = 0;
		RTKPD_RamDebug(0x1C);
		RTKPD_RamDebug(u8Cmd);
		memset(pPPM.pUCSI->pMsgIn, 0x00, sizeof(pPPM.pUCSI->pMsgIn));
		pfnUCSIFunc[u8Cmd]();
	}
	else
	{
		//rtPPM_SET_ERROR(ERR_UNRECOGNIZED_CMD);
		rtPPM_CMD_NOT_SUPPORT();
	}
}


//******************************************************************************
// PPM state function
//******************************************************************************
static void ppm_state_idle_0(void)
{
	if ((pPPM.pUCSI->stControl.u8Cmd == CMD_PPM_RESET) || (pPPM.pUCSI->stControl.u8Cmd == CMD_SET_NOTIFICATION_ENABLE))
	{
		ucsi_command_parser(pPPM.pUCSI->stControl.u8Cmd);
	}
	else
	{
		rtPPM_SET_STATE(PPM_READ_LPM_EVENT);
	}
}

static void ppm_state_idle_1(void)
{
	if ((pPPM.pUCSI->stControl.u8Cmd == CMD_CANCEL) || (pPPM.pUCSI->stControl.u8Cmd == CMD_PPM_RESET))
	{
		ucsi_command_parser(pPPM.pUCSI->stControl.u8Cmd);
		return;
	}

	if ((pPPM.pUCSI->unCCI.byte[3] == 0) && (pPPM.pUCSI->unCCI.byte[0] == 0))
	{
		pPPM.notruntime = 0;

		if (pPPM.pUCSI->stControl.u8Cmd)
		{
			ucsi_command_parser(pPPM.pUCSI->stControl.u8Cmd);
			return;
		}
		else
		{
			// delay a while , avoid send async event too quick
			if (pPPM.q_ack_time < PPM_Qevent_ACK_TIME)
			{
				pPPM.q_ack_time++;
			}
			else
			{
				ucsi_process_async_event();
			}

			// add_p2p_function<<
		}
	}
	else
	{
		pPPM.notruntime++;

		//ppm command completion or connector change state , opm no acknowledge CMD_ACK_CC_CI.
		if ((pPPM.notruntime % PPM_TIMEOUT_Qevent) == 0)
		{
			RTKPD_RamDebug(0x5A);
			ucsi_opm_set_alert();
		}

		if (pPPM.notruntime > PPM_TIMEOUT_HANGUP)
		{
			//RTKPD_rt_check_battery_charging_status9);
			UcsiInit(UCSI_Data);
		}
	}

	ucsi_process_read_event_and_oem_cmd();
	// modify_ucsi<<
}


static void ppm_reset_state(void)
{
	pPPM.con_num = pPPM.totalconnum;

	if (pPPM.con_num < sizeof(select_lpm_func)/sizeof(sel_lpm_func))
	{
		rtPPM_SET_CMD_TIMEOUT(CMD_PPM_RESET);
		pPPM.totalconnum++;
	}
	else
	{
		// ucsi>>
		pPPM.con_num = 0;
		pPPM.totalconnum = 0;
		// ucsi<<
		pPPM.pUCSI->unCCI.byte[3] = IDR_RESET_COMPLETED;
		rtPPM_SET_STATE(PPM_IDLE_0);
	}
}

static void ppm_state_busy(void)
{
	//TODO
	//return 0;
}

static void ppm_state_process_cmd(void)
{
	static BYTE ppm_cmd_dbg = 0xff;
	BYTE con_num = pPPM.con_num;
	BYTE cmd = pPPM.u8finistateCmd;
	BYTE portnum_on_vendor_pd = ppm_get_portnum_on_vendor_pd(con_num);
	pPPM.u32CmdTimeout++;

	// modify_ucsi>>
	//		if (pPPM.u32CmdTimeout > 500)			// if while in process cmd too long
	if (pPPM.u32CmdTimeout > PPM_TIMEOUT_PROCESS_CMD_STATE)			// if while in process cmd too long
		// modify_ucsi<<
	{
		// modify_ucsi_and_oem_process>>
		pPPM.u16ErrorInfo = ERR_UNRECOGNIZED_CMD;
		rtPPM_SET_ERROR(pPPM.u16ErrorInfo);
		return;
		// modify_ucsi_and_oem_process>
	}

	if (pPPM.pUCSI->stControl.u8Cmd)
	{
		//new command interrupt
		if ((pPPM.pUCSI->stControl.u8Cmd == CMD_CANCEL) || (pPPM.pUCSI->stControl.u8Cmd == CMD_PPM_RESET))
		{
			ucsi_command_parser(pPPM.pUCSI->stControl.u8Cmd);
		}
		else
		{
			;
		}
	}
	else
	{
		if (con_num < sizeof(select_lpm_func)/sizeof(sel_lpm_func))
		{
			if (ppm_cmd_dbg!=cmd)
			{
				RTKPD_RamDebug(0xC0);
				RTKPD_RamDebug(cmd);
				ppm_cmd_dbg = cmd;
			}

			select_lpm_func[con_num].driver[cmd](portnum_on_vendor_pd);
			// modify ucsi>>
			pPPM.E0cmd = cmd;
			// modify ucsi<<
		}
		else
		{
			; // problem
		}
	}
}

static void ppm_state_set_notify_event(void)
{
	pPPM.con_num = pPPM.totalconnum;

	if (pPPM.con_num < sizeof(select_lpm_func)/sizeof(sel_lpm_func))
	{
		rtPPM_SET_CMD_TIMEOUT(CMD_SET_NOTIFICATION_ENABLE);
		pPPM.totalconnum++;
	}
	else
	{
		if (pPPM.u16NotifyMask)
		{
			pPPM.con_num = 0;
			//rtPPM_SET_STATE(PPM_WAIT_CMD_ACK);
			rtPPM_CMD_COMPLETED(0);
		}
		else
		{
			UcsiInit(UCSI_Data);
		}
	}
}

static void ppm_state_read_lpm_event(void)
{
	BYTE port_num_index;
	BYTE checkstatus;
	BYTE index = pPPM.con_num;
	pPPM.u32CmdTimeout++;

	if (index < sizeof(select_lpm_func)/sizeof(sel_lpm_func))
	{
		port_num_index = select_lpm_func[index].portnum_on_vendor_pd;
		checkstatus = select_lpm_func[index].Func_get_event(port_num_index, index);	// INT trigger

		if ((checkstatus == lpm_readevent_finish))
		{
			pPPM.u32CmdTimeout = 0;
			pPPM.con_num++;
			pPPM.u8finistate_step = 0;
		}
	}
	else
	{
		pPPM.con_num = 0;
		//add_p2p_function>>
		//			if (pPPM.u16NotifyMask)
		//			{
		//				rtPPM_SET_STATE(PPM_IDLE_1);
		//			}
		//			else
		//			{
		//				rtPPM_SET_STATE(PPM_IDLE_0);
		//			}
		rtPPM_SET_STATE(PPM_PROCESS_OEM_CMD);
		//add_p2p_function<<
	}
}

static void ppm_state_wait_cmd_ack(void)
{
	pPPM.u32CmdTimeout++;

	if (pPPM.pUCSI->stControl.u8Cmd == CMD_ACK_CC_CI)
	{
		// +EDWU20250120
		if (pPPM.con_num > PPM_NUM_CONNECTORS)
		{
			pPPM.con_num = 0;
		}

		// -EDWU20250120
		pPPM.u32CmdTimeout = 0;
		pPPM.pUCSI->unCCI.byte[0] = 0;
		pPPM.pUCSI->unCCI.byte[1] = 0;
		pPPM.pUCSI->unCCI.byte[2] = 0;
		pPPM.pUCSI->unCCI.byte[3] = 0;
		pPPM.pUCSI->stControl.u8Cmd = 0;
		RTKPD_RamDebug(0x1D);
		RTKPD_RamDebug(0x04);
		memset(pPPM.pUCSI->pMsgIn, 0x00, sizeof(pPPM.pUCSI->pMsgIn));
		//+ modify_ucsi_function>>
		//			if ((pPPM.E0cmd == CMD_GET_CAPABILITY) || (pPPM.E0cmd == CMD_GET_CONNECTOR_STATUS) || (pPPM.E0cmd >= CMD_MAX_IDX))
		//			{
		//				rt_ucsi_update_status(0,IDR_ACK_CMD,0,PPM_WAIT_ASYNC_EV_ACK);
		//			}
		//			else
		//			{
		rtPPM_SET_CMD_TIMEOUT(CMD_ACK_CC_CI);
		//			}
		//+ modify_ucsi_function<<
	}
	else if ((pPPM.pUCSI->stControl.u8Cmd == CMD_PPM_RESET) || (pPPM.pUCSI->stControl.u8Cmd == CMD_SET_NOTIFICATION_ENABLE))
	{
		pPPM.u32CmdTimeout = 0;
		ucsi_command_parser(pPPM.pUCSI->stControl.u8Cmd);
	}

	//+ modify_ucsi_function>>
	// modify ucsi
	//if ((pPPM.u32CmdTimeout%100) == 0)
	if ((pPPM.u32CmdTimeout%PPM_TIMEOUT_RESEND_EVENT) == 0)
		// modify ucsi
	{
		//			pPPM.u32CmdTimeout = 0;
		// modify_ucsi_and_oem_process>>
		//ucsi_opm_set_alert();
		if (pPPM.pUCSI->unCCI.byte[3] != 0)
		{
			ucsi_opm_set_alert();
		}

		// modify_ucsi_and_oem_process<<
	}

	// modify ucsi
	//	if (pPPM.u32CmdTimeout > 250)
	if (pPPM.u32CmdTimeout > PPM_TIMEOUT_WAIT_CMD_ACK)
		// modify ucsi
	{
		UcsiInit(UCSI_Data);
	}

	//+ modify_ucsi_function<<
}

// modify_ucsi_and_oem_process>>
//	static void ppm_state_wait_async_ev_ack(void)
//	{
//		pPPM.u32CmdTimeout++;
//
//		if ((pPPM.pUCSI->unCCI.byte[3] != 0) && (pPPM.pUCSI->unCCI.byte[0] != 0))
//		{
//			if (pPPM.u32CmdTimeout > PPM_TIMEOUT_RECEIVE_ACK)
//			{
//				pPPM.u32CmdTimeout = 0;
//				ucsi_opm_set_alert();
//			}
//		}
//		else
//		{
//			// modify_ucsi>>
//			//if (pPPM.u32CmdTimeout > PPM_TIMEOUT_RESEND_ACK)	// delay 150 ms for Q event
//			if (pPPM.u32CmdTimeout > PPM_TIMEOUT_RESEND_EVENT)	// delay 150 ms for Q event
//				// modify_ucsi<<
//			{
//				rtPPM_SET_STATE(PPM_IDLE_1);
//			}
//			else
//			{
//				;
//			}
//		}
//
//		if ((pPPM.pUCSI->stControl.u8Cmd == CMD_CANCEL) || (pPPM.pUCSI->stControl.u8Cmd == CMD_PPM_RESET))
//		{
//			ucsi_command_parser(pPPM.pUCSI->stControl.u8Cmd);
//		}
//	}
// modify_ucsi_and_oem_process<<

static void ppm_state_process_oem_cmd(void)
{
	rt_Oem_Pd_OpCmdCenter();
}

//******************************************************************************
// External function
//******************************************************************************

//******************************************************************************
// Function name:
//   UcsiInit()
// Description:
//   UCSI initial function
// Arguments:
//   pBuffer: 48 Bytes UCSI shared memory address
// Return Values:
//   Size of UCSI data structure (48 Bytes)
// Note:
//   n/a
//******************************************************************************
void RtkUcsiInit(UINT8 *pBuffer)
{
	if (pBuffer)
	{
		memset(pBuffer, 0x00, sizeof(T_UCSI_DATA));
		pPPM.pUCSI = (P_UCSI_DATA)pBuffer;
		pPPM.pUCSI->ucsiversion[0] = (UINT8) UCSI_VERSION;
		pPPM.pUCSI->ucsiversion[1] = (UINT8) UCSI_VERSION >> 8;
		RtkUcsiReset();
	}
}

//******************************************************************************
// Function name:
//   UcsiRun()
// Description:
//   PPM state machine
// Arguments:
//   n/a
// Return Values:
//   0: no alert to OPM, other: set alert to OPM
// Note:
//   n/a
//******************************************************************************
void RtkUcsiRun(void)
{
	if (IS_MASK_SET(asPDDataS[0].Status0,PdStopService))
	{
		return;
	}

#if (PD_PortAll>1)

	if (IS_MASK_SET(asPDDataS[1].Status0,PdStopService))
	{
		return;
	}

#endif

	if (pPPM.power_on_delay)
	{
		pPPM.power_on_delay--;
		return;
	}

	//pPPM.pd_1ms_cnt ++;

	//if (pPPM.pd_1ms_cnt>=10)
	//{
	//	pPPM.pd_1ms_cnt = 0;
	//	rt_Oem_Pd_OpCmddelay();
	//}

	if (pPPM.u8State < PPM_STATE_MAX)
	{
		if (pPPM.u8State == PPM_IDLE_0)
		{
			ppm_state_idle_0();
		}
		else if (pPPM.u8State == PPM_IDLE_1)
		{
			ppm_state_idle_1();
		}
		else if (pPPM.u8State == PPM_RESET_STATE)
		{
			ppm_reset_state();
		}
		else if (pPPM.u8State == PPM_BUSY)
		{
			ppm_state_busy();
		}
		else if (pPPM.u8State == PPM_PROCESS_CMD)
		{
			ppm_state_process_cmd();
		}
		else if (pPPM.u8State == PPM_SET_NOTIFY_EVENT)
		{
			ppm_state_set_notify_event();
		}
		else if (pPPM.u8State == PPM_READ_LPM_EVENT)
		{
			ppm_state_read_lpm_event();
		}
		else if (pPPM.u8State == PPM_WAIT_CMD_ACK)
		{
			ppm_state_wait_cmd_ack();
		}
		else if (pPPM.u8State == PPM_PROCESS_OEM_CMD)
		{
			ppm_state_process_oem_cmd();
		}
	}
}

static BYTE ppm_get_portnum_on_vendor_pd(BYTE portnum_in_total_pd)
{
	return select_lpm_func[portnum_in_total_pd].portnum_on_vendor_pd;
}


#endif

