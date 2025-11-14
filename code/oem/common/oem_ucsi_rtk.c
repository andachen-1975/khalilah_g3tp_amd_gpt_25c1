/**
 * @file oem_ucsi_rtk.c
 * @copyright Copyright (c) Quanta Computer Inc. All rights reserved.
 * @brief Implementation of UCSI (USB Type-C Connector System Software Interface) functions
 *        specific to Realtek (RTK) Power Delivery (PD) controllers.
 *
 * This file provides OEM-specific extensions and adaptations for the UCSI protocol,
 * enabling communication and control of RTK PD hardware within the system.
 * Functions in this file facilitate initialization, event handling, and command
 * processing for USB Type-C ports managed by RTK PD controllers, ensuring compliance
 * with UCSI specifications and seamless integration with the system firmware.
 *
 * @note This file is intended for use with Quanta OEM platforms utilizing RTK PD solutions.
 */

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
/**
 * @brief Toggles or manipulates a hardware pin based on the specified event type and event number.
 *
 * This function is likely used to signal or handle specific hardware events by interacting with
 * the platform's debug and event systems.
 *
 * @param Event_type The type of event that triggers the pin wiggle.
 * @param Event_No   The specific event number associated with the action.
 */
static void WigglePin(BYTE Event_type, BYTE Event_No)
{
	RTKPD_RamDebug(0x1F);
	ECQEvent(Event_No,Event_type);
}

/**
 * @brief Sets the UCSI OPM alert by checking the notification mask and triggering the appropriate pin.
 *
 * This function checks if the NT_CMD_COMPLETED bit is set in the notification mask (pPPM.u16NotifyMask).
 * If set, it calls WigglePin() to signal a UCSI command completion event and resets the pPPM.q_ack_time to 0.
 * This may be used to notify the system of command completion and manage timing for acknowledgments.
 */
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

/*
 * PPM parameter
 */
/**
 * @brief Sets the state of the PPM (Platform Policy Manager) and resets related fields.
 *
 * This function updates the PPM state to the specified value and resets the command timeout,
 * final state command, final state step, and delay fields to their initial values.
 *
 * @param s The new state to set for the PPM.
 */
void rtPPM_SET_STATE(BYTE s)
{
	pPPM.u32CmdTimeout = 0;
	pPPM.u8State = s;
	pPPM.u8finistateCmd = 0;
	pPPM.u8finistate_step = 0;
	pPPM.delay = 0;
}

/**
 * @brief Sets the PPM (Platform Policy Manager) error information and updates the UCSI status.
 *
 * This function assigns the specified error code to the PPM's error information field,
 * then calls rt_ucsi_update_status to notify the system of an error and command completion.
 *
 * @param e The error code to set in the PPM error information.
 */
void rtPPM_SET_ERROR(WORD e)
{
	pPPM.u16ErrorInfo = e;
	rt_ucsi_update_status(0, (IDR_ERROR | IDR_CMD_COMPLETED), 0, PPM_WAIT_CMD_ACK);
}

/**
 * @brief Sets the current command and updates the PPM state to process the command.
 *
 * This function assigns the specified command to the PPM's finish state command variable
 * and sets the PPM state to indicate that a command is being processed.
 *
 * @param cmd The command to be set for processing.
 */
static void rtPPM_SET_CMD_TIMEOUT(BYTE cmd)
{
	// ucsi>>
	//pPPM.u8finistateCmd = cmd;
	rtPPM_SET_STATE(PPM_PROCESS_CMD);
	pPPM.u8finistateCmd = cmd;
	// ucsi<<
}

/*
 * PPM function
 */

/**
 * @brief Resets the PPM (Platform Policy Manager) handle and restores certain state variables.
 *
 * This function saves the current Type-C port status and selected state variables,
 * clears the PPM handle structure, and then restores the saved state if the previous
 * state was processing an OEM command or reading an LPM event. It also restores the
 * Type-C port status and UCSI data pointer.
 *
 * Steps:
 * 1. Save current Type-C port status and relevant state variables.
 * 2. Clear the PPM handle structure.
 * 3. If the previous state was PPM_PROCESS_OEM_CMD or PPM_READ_LPM_EVENT,
 *    restore the saved state variables.
 * 4. Restore the Type-C port status and UCSI data pointer.
 */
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

/**
 * @brief Updates the UCSI (USB Type-C Connector System Software Interface) status for a given port.
 *
 * This function sets the PPM (Platform Policy Manager) state, updates the CCI (Command Completion Indicator)
 * fields, sets the data length (capped at UCSI_MAX_DATA_LENGTH), and triggers an alert.
 * If an error is indicated in the CCI3 parameter, debug information is logged.
 * Additionally, the connection number is reset based on the next state.
 *
 * @param portnum      The port number to update the status for.
 * @param CCI3         The value to set for the third byte of the CCI.
 * @param u8DataLen    The length of the data to be set (capped at UCSI_MAX_DATA_LENGTH).
 * @param u8NextState  The next state to set for the PPM.
 */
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

/**
 * @brief Checks if all UCSI notify event flags are empty for all connectors.
 *
 * Iterates through all connectors and checks the event flags in the pPPM.u16Event array.
 * Returns TRUE if all event flags are zero (empty), otherwise returns FALSE if any event flag is set.
 *
 * @return TRUE if all notify event flags are empty, FALSE otherwise.
 */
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

/**
 * @brief Sends a port notification event for each connector with a pending event.
 *
 * This function iterates over all available connectors and checks if there is a pending event
 * for each connector (indicated by pPPM.u16Event[i]). If the notification mask (pPPM.u16NotifyMask)
 * includes NT_CMD_COMPLETED, it sets the CCI (Command Completion Indicator) field for the corresponding
 * connector and triggers the event notification using WigglePin with the appropriate parameters.
 * Additionally, it resets the acknowledgment timer (q_ack_time) for each notified connector.
 *
 * The function is intended to be used in the context of UCSI (USB Type-C Connector System Software Interface)
 * event handling, ensuring that the host is notified of completed commands for each connector.
 */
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

/**
 * @brief Processes asynchronous UCSI (USB Type-C Connector System Software Interface) events.
 *
 * This function checks if there are any pending UCSI notification events.
 * If events are present, it triggers the sending of a port notification event.
 * The function contains commented-out sections indicating possible modifications
 * for handling command timeouts, notification masks, and state transitions based
 * on OEM PD service checks.
 *
 * Note: Some logic is currently commented out and may be subject to future changes.
 */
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
/**
 * @brief Processes UCSI read events and OEM commands.
 *
 * This function resets the connection number and sets the PPM state to
 * PPM_READ_LPM_EVENT. There is commented-out code indicating a possible
 * conditional state change based on OEM PD service checks, but currently,
 * the function always sets the state to PPM_READ_LPM_EVENT.
 *
 * Note: The function is marked as static and is intended for internal use only.
 */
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

/*
 * UCSI command function
 */
/**
 * @brief Resets the UCSI Platform Policy Manager (PPM) state.
 *
 * This function initializes the UCSI data structure and sets the PPM state to reset.
 * It also outputs debug information to RAM for diagnostic purposes.
 *
 * Steps performed:
 * - Initializes UCSI data via UcsiInit().
 * - Sets the PPM state to PPM_RESET_STATE.
 * - Logs debug information using RTKPD_RamDebug().
 *
 * Note: Some legacy or alternative code is commented out for reference.
 */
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

/**
 * @brief Cancels the current UCSI command.
 *
 * This function resets the command number and updates the UCSI status to indicate
 * that the cancel operation and command have been completed. It also sets the PPM
 * to wait for command acknowledgment.
 *
 * @note The actual command cancellation logic is marked as TODO and may need to be implemented.
 */
static void ucsi_cancel(void)
{
	//TODO: cancel command
	pPPM.con_num = 0;
	rt_ucsi_update_status(0, (IDR_CANCEL_COMPLETED | IDR_CMD_COMPLETED), 0, PPM_WAIT_CMD_ACK);
}

/**
 * @brief Resets the UCSI connector if the connector number is valid.
 *
 * This function checks if the current connector number (pPPM.con_num) is less than the total
 * number of connectors (PPM_NUM_CONNECTORS). If valid, it sets a command timeout for the
 * connector reset command. Otherwise, it sets an error indicating a non-existent connector number.
 */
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

/**
 * @brief Acknowledges connector change and command completion interrupts.
 *
 * This static function is intended to handle the acknowledgment of connector change (bit 16)
 * and command completed (bit 17) interrupts in the UCSI (USB Type-C Connector System Software Interface)
 * context. The function may clear wait and error statuses based on the command specification bits.
 * It also updates the UCSI status accordingly.
 *
 * Note: The implementation is currently commented out.
 */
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

/**
 * @brief Sets the UCSI notification mask and handles notification event state.
 *
 * This function initializes the notification mask (`u16NotifyMask`) for the UCSI (USB Type-C Connector System Software Interface)
 * by extracting the mask value from the UCSI control command specification. It applies several conditional masks based on
 * compile-time feature support macros to disable notifications for unsupported features:
 *   - Alternate Mode Details
 *   - PDO (Power Data Object) Details
 *   - External Supply Notification
 *   - PD (Power Delivery) Reset Notification
 *
 * If any notifications remain enabled in the mask, the function sets the PPM (Platform Policy Manager) state to notify event.
 * Otherwise, it reinitializes the UCSI data.
 *
 * @note Endianness of the notification mask extraction should be verified.
 * @note The function assumes `pPPM` and related structures are properly initialized.
 */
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

/**
 * @brief Retrieves the connector capability for the current UCSI (USB Type-C Connector System Software Interface) context.
 *
 * This function determines the connector number from the UCSI control structure and checks if it is within the valid range.
 * Depending on the build configuration, it either initiates a real command to the Realtek PD controller or simulates the
 * connector capability response. If the connector number is invalid, an error is set.
 *
 * @note The behavior is controlled by the 'really_read_rtpd' preprocessor directive.
 *       - If defined, the function interacts with the Realtek PD controller.
 *       - If not defined, it simulates the connector capability response.
 *
 * Error handling:
 *   - If the connector number is out of range, sets an error code ERR_NON_EXIST_CON_NUM.
 *
 * Simulated capabilities (when not reading from hardware) include:
 *   - Alternate Mode support
 *   - USB 3.0 and USB 2.0 support
 *   - Dual Role Power (DRP), UFP only, DFP only
 *   - Provider and Consumer roles
 */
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

/**
 * @brief Sets the UOM (Unit of Measurement) for the UCSI (USB Type-C Connector System Software Interface).
 *
 * This function attempts to set the UOM for the current connector number in the PPM (Platform Policy Manager).
 * The behavior depends on compile-time flags:
 * - If `really_read_rtpd` is defined, or if `_rtSUPPORT_SET_UOM_` is enabled, the function checks if the
 *   connector number (`pPPM.con_num`) is valid (less than `PPM_NUM_CONNECTORS`). If valid, it sets a command
 *   timeout for the `CMD_SET_UOM` command. Otherwise, it sets an error for a non-existent connector number.
 * - If neither flag is set, the function indicates that the command is not supported.
 *
 * Error handling and command execution are performed via the `rtPPM_SET_CMD_TIMEOUT`, `rtPPM_SET_ERROR`,
 * and `rtPPM_CMD_NOT_SUPPORT` macros or functions.
 */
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

/**
 * @brief Sets the UOR (UCSI Operating Role) for the current connector.
 *
 * This function checks if the current connector number (pPPM.con_num) is valid.
 * If it is less than the maximum number of connectors (PPM_NUM_CONNECTORS),
 * it issues the SET_UOR command and sets a command timeout.
 * Otherwise, it sets an error indicating a non-existent connector number.
 *
 * @note Assumes that pPPM, rtPPM_SET_CMD_TIMEOUT, CMD_SET_UOR,
 *       rtPPM_SET_ERROR, and ERR_NON_EXIST_CON_NUM are defined elsewhere.
 */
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

/**
 * @brief Sets the Power Delivery Message (PDM) for the UCSI interface.
 *
 * This function attempts to set the PDM for the current connector number.
 * - If the connector number (`pPPM.con_num`) is less than the total number of connectors (`PPM_NUM_CONNECTORS`),
 *   it sets a command timeout for the `CMD_SET_PDM` command.
 * - Otherwise, it sets an error indicating a non-existent connector number (`ERR_NON_EXIST_CON_NUM`).
 * - If the feature `_rtSUPPORT_SET_PDM_` is not enabled, it calls `rtPPM_CMD_NOT_SUPPORT()` to indicate
 *   that the command is not supported.
 *
 * The behavior is further controlled by the `really_read_rtpd` and `_rtSUPPORT_SET_PDM_` preprocessor macros.
 */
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

/**
 * @brief Sets the PDR (Power Delivery Revision) for the specified connector.
 *
 * This function extracts the connector number from the UCSI command specification,
 * validates it against the maximum number of connectors, and sets the appropriate
 * command timeout if valid. If the connector number is invalid, it sets an error.
 *
 * - Extracts connector number from pUCSI->stControl.pCmdSpec[0] (masked with 0x7F, then decremented by 1).
 * - Checks if the connector number is within the allowed range (less than PPM_NUM_CONNECTORS).
 * - If valid, initiates the SET_PDR command with a timeout.
 * - If invalid, sets an error indicating a non-existent connector number.
 */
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

/**
 * @brief Handles the UCSI "Get Alternate Modes" command for a connector.
 *
 * This function processes the UCSI command to retrieve alternate modes for a specified connector.
 * It extracts the connector number from the command specification, validates it, and either sets
 * a command timeout for retrieving alternate modes or sets an error if the connector number is invalid.
 * If alternate mode details are not supported or the function is not enabled, it indicates that the
 * command is not supported.
 *
 * Conditional compilation is used to support different build configurations:
 * - If `really_read_rtpd` is defined, the function executes the command logic.
 * - If `_rtSUPPORT_ALT_MODE_DETAILS_` is defined, the function supports alternate mode details.
 * - Otherwise, the function indicates the command is not supported.
 */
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

/**
 * @brief Handles the UCSI "Get CAM Supported" command for a specified connector.
 *
 * This function processes the UCSI command to retrieve the supported Cable Attach Modes (CAM)
 * for a given connector. The connector number is extracted from the command specification,
 * and the function checks if it is within the valid range. If valid, it sets a command timeout
 * for the operation; otherwise, it sets an error indicating a non-existent connector number.
 * If the feature is not supported, it marks the command as not supported.
 *
 * Conditional compilation is used to enable or disable the actual command handling based on
 * the presence of `really_read_rtpd` or `_rtSUPPORT_ALT_MODE_DETAILS_` macros.
 */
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

/**
 * @brief Handles the UCSI "Get Current CAM" command for the specified connector.
 *
 * This function processes the UCSI command to retrieve the current Cable Attach Mode (CAM)
 * for a given connector. The connector number is extracted from the command specification.
 * Depending on compile-time options and the validity of the connector number, the function
 * either sets up the command for execution, reports an error, or indicates that the command
 * is not supported.
 *
 * Conditional behavior:
 * - If `really_read_rtpd` is defined, the function reads the connector number, checks its validity,
 *   and sets a command timeout or error accordingly.
 * - If `_rtSUPPORT_ALT_MODE_DETAILS_` is defined, similar logic is applied, with commented-out
 *   code for handling alternate mode details.
 * - If neither is defined, the function marks the command as not supported.
 *
 * Error handling:
 * - If the connector number is invalid (greater than or equal to `PPM_NUM_CONNECTORS`), an error is set.
 *
 * Note: The actual retrieval of the current CAM and alternate mode details is dependent on
 * compile-time configuration and may not be executed if certain macros are not defined.
 */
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

/**
 * @brief Handles the UCSI "Set New CAM" command for a connector.
 *
 * This function processes the "Set New CAM" command received via UCSI (USB Type-C Connector System Software Interface).
 * It extracts the connector number from the command specification and checks if it is within the valid range.
 * If the connector number is valid, it sets a command timeout for the operation. Otherwise, it sets an error indicating
 * a non-existent connector number. The behavior may vary depending on compile-time flags:
 *   - If `really_read_rtpd` is defined, the connector number is read and validated.
 *   - If `_rtSUPPORT_ALT_MODE_OVERRIDE_` is defined, alternative mode override logic can be enabled.
 *   - If neither is defined, the command is marked as not supported.
 *
 * @note The function relies on several macros and global structures, such as `pPPM`, `rtPPM_SET_CMD_TIMEOUT`,
 *       `rtPPM_SET_ERROR`, and `rtPPM_CMD_NOT_SUPPORT`.
 */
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

/**
 * @brief Handles the retrieval of Power Data Objects (PDOs) for a UCSI connector.
 *
 * This function checks if the current connector number (`pPPM.con_num`) is valid.
 * If valid, it sets a command timeout for the `CMD_GET_PDOS` command to initiate PDO retrieval.
 * If the connector number is invalid, it sets an error code (`ERR_NON_EXIST_CON_NUM`).
 * If PDO detail support is not enabled and the function is not configured to read real-time PDOs,
 * it indicates that the command is not supported.
 *
 * The behavior is controlled by the `really_read_rtpd` and `_rtSUPPORT_PDO_DETAIL_` preprocessor macros.
 */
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

/**
 * @brief Retrieves the cable property for the current connector.
 *
 * This function checks if the current connector number (pPPM.con_num) is valid.
 * If valid, it sets a command timeout for the CMD_GET_CABLE_PROPERTY command.
 * If the connector number is invalid, it sets an error (ERR_NON_EXIST_CON_NUM).
 *
 * The behavior depends on the compilation flags:
 * - If 'really_read_rtpd' is defined, the function executes the command timeout or error logic.
 * - If '_rtSUPPORT_CABLE_DETAILS_' is defined (and 'really_read_rtpd' is not), the same logic is executed.
 * - If neither flag is defined, the function indicates that the command is not supported.
 */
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

/**
 * @brief Retrieves the status of a specified connector.
 *
 * This function checks if the current connector number (`pPPM.con_num`) is less than the total
 * number of connectors (`PPM_NUM_CONNECTORS`). If so, it sets a command timeout for the
 * `CMD_GET_CONNECTOR_STATUS` command. Otherwise, it sets an error indicating a non-existent
 * connector number (`ERR_NON_EXIST_CON_NUM`).
 */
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

/**
 * @brief Retrieves the current UCSI error status.
 *
 * This function resets the connection number in the pPPM structure to zero
 * and sets a command timeout for the CMD_GET_ERROR_STATUS command.
 * It is typically used to query and handle error conditions in the UCSI interface.
 */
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

/**
 * @brief Parses and executes a UCSI command.
 *
 * This function processes the given UCSI command byte, validates it,
 * and dispatches it to the appropriate handler function if the command
 * is within the supported range. It also resets relevant control and
 * status fields, clears message input buffers, and logs debug information.
 * If the command is not recognized or supported, it triggers an error handler.
 *
 * @param u8Cmd The UCSI command byte to parse and execute.
 */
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
/**
 * @brief Handles the PPM idle state (state 0).
 *
 * This function checks the current UCSI command in the PPM control structure.
 * If the command is either CMD_PPM_RESET or CMD_SET_NOTIFICATION_ENABLE,
 * it invokes the UCSI command parser with the current command.
 * Otherwise, it transitions the PPM state machine to the PPM_READ_LPM_EVENT state.
 */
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

/**
 * @brief Handles the PPM (Platform Policy Manager) idle state logic.
 *
 * This function manages the idle state of the PPM, processing UCSI commands and handling
 * asynchronous events. It checks for specific commands (CMD_CANCEL, CMD_PPM_RESET) and
 * processes them immediately. If no command is pending and the CCI (Command Completion Indicator)
 * is clear, it either processes a new command or manages asynchronous event timing to avoid
 * sending events too quickly. If the CCI is not clear, it increments a runtime counter and
 * triggers alerts or reinitializes UCSI if timeouts occur. At the end of the function, it
 * processes read events and OEM-specific commands.
 *
 * Key behaviors:
 * - Immediate handling of cancel and reset commands.
 * - Debouncing of asynchronous event notifications.
 * - Timeout handling for command completion or connector state changes.
 * - Reinitialization on hangup timeout.
 * - Processing of read events and OEM commands.
 */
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

/**
 * @brief Resets the PPM (Platform Policy Manager) state and handles connection counters.
 *
 * This function resets the PPM state by updating the connection number and total connection number.
 * If the current connection number is less than the number of available low power mode functions,
 * it sets a command timeout for the PPM reset command and increments the total connection number.
 * Otherwise, it resets the connection counters, marks the reset as completed in the UCSI CCI register,
 * and sets the PPM state to idle.
 *
 * Side effects:
 * - Modifies pPPM.con_num and pPPM.totalconnum.
 * - May increment pPPM.totalconnum.
 * - Updates pPPM.pUCSI->unCCI.byte[3] to indicate reset completion.
 * - Changes the PPM state via rtPPM_SET_STATE().
 */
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

/**
 * @brief Handles the PPM (Platform Policy Manager) busy state.
 *
 * This function is intended to implement the logic required when the PPM
 * enters a busy state during UCSI (USB Type-C Connector System Software Interface)
 * operations. The implementation is currently pending (TODO).
 *
 * @note This function does not return a value.
 */
static void ppm_state_busy(void)
{
	//TODO
	//return 0;
}

/**
 * @brief Processes the current PPM (Platform Policy Manager) command state.
 *
 * This function handles the processing of PPM commands, including command timeout detection,
 * error handling, and command execution. It checks for new commands, handles special commands
 * such as CMD_CANCEL and CMD_PPM_RESET, and invokes the appropriate driver function for the
 * current command and connection number. If the command processing takes too long, it sets
 * an error state.
 *
 * Key operations:
 * - Increments the command timeout counter.
 * - Checks for command timeout and sets error if exceeded.
 * - Handles new command interrupts for cancel and reset commands.
 * - Calls the appropriate driver function based on the current command and connection number.
 * - Updates debug information and command tracking variables.
 *
 * @note Assumes global structures and constants such as pPPM, select_lpm_func, and error codes are defined elsewhere.
 */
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

/**
 * @brief Sets the notification event state for the PPM (Platform Policy Manager).
 *
 * This function manages the notification event state by updating the connection number
 * and handling notification enable commands. It increments the total connection number
 * if the current connection number is less than the number of available low power mode
 * functions. If all connections have been processed, it checks the notification mask:
 * - If notifications are enabled, it completes the command.
 * - Otherwise, it reinitializes the UCSI (USB Type-C Connector System Software Interface) data.
 *
 * Globals used:
 * - pPPM: Structure holding PPM state, including connection numbers and notification mask.
 * - select_lpm_func: Array of low power mode functions.
 * - sel_lpm_func: Type or array used for size calculation.
 * - UCSI_Data: Data structure for UCSI initialization.
 *
 * Functions called:
 * - rtPPM_SET_CMD_TIMEOUT(): Sets a timeout for the notification enable command.
 * - rtPPM_CMD_COMPLETED(): Marks the command as completed.
 * - UcsiInit(): Initializes UCSI data.
 */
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

/**
 * @brief Handles the reading of LPM (Local Policy Manager) events for each port.
 *
 * This function iterates through a list of LPM event functions (`select_lpm_func`)
 * and processes events for each port, incrementing the command timeout counter.
 * For each port, it retrieves the port number and checks the event status using
 * the corresponding function pointer. If the event reading is finished, it resets
 * the command timeout, advances to the next port, and resets the finish state step.
 *
 * When all ports have been processed, it resets the port index and transitions
 * the PPM state to process OEM commands.
 *
 * Globals:
 * - pPPM: Structure holding the current PPM state, command timeout, and port index.
 * - select_lpm_func: Array of structures containing port numbers and function pointers for event handling.
 * - lpm_readevent_finish: Status value indicating event reading completion.
 * - rtPPM_SET_STATE: Macro/function to set the PPM state.
 * - PPM_PROCESS_OEM_CMD: State indicating OEM command processing.
 */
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

/**
 * @brief Handles the PPM (Platform Policy Manager) state for waiting for command acknowledgment.
 *
 * This function increments the command timeout counter and checks the current command in the UCSI (USB Type-C Connector System Software Interface) control structure.
 * - If the command is `CMD_ACK_CC_CI`, it resets relevant fields, clears the command, and sets up for the next command timeout.
 * - If the command is `CMD_PPM_RESET` or `CMD_SET_NOTIFICATION_ENABLE`, it resets the timeout and invokes the command parser.
 * - Periodically (based on `PPM_TIMEOUT_RESEND_EVENT`), if there is a pending alert (indicated by `unCCI.byte[3]`), it triggers an alert event.
 * - If the command timeout exceeds `PPM_TIMEOUT_WAIT_CMD_ACK`, it reinitializes the UCSI data.
 *
 * This function is part of the UCSI command handling state machine and ensures proper command acknowledgment and timeout handling.
 */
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

/**
 * @brief Processes OEM-specific UCSI commands by invoking the OEM PD operation command center.
 *
 * This function serves as a wrapper to handle OEM (Original Equipment Manufacturer)
 * specific UCSI (USB Type-C Connector System Software Interface) commands by calling
 * the central function responsible for OEM PD (Power Delivery) operations.
 *
 * @note This function is intended for internal use within the OEM UCSI RTK implementation.
 */
static void ppm_state_process_oem_cmd(void)
{
	rt_Oem_Pd_OpCmdCenter();
}

//******************************************************************************
// External function
//******************************************************************************
/**
 * @brief Initializes the UCSI (USB Type-C Connector System Software Interface) data structure.
 *
 * This function zeroes out the memory for the UCSI data structure pointed to by the provided buffer,
 * sets the UCSI version, and performs a UCSI reset. It assigns the initialized structure to the global
 * PPM (Platform Policy Manager) pointer.
 *
 * @param pBuffer Pointer to a buffer that will be used as the UCSI data structure.
 *                The buffer must be large enough to hold a T_UCSI_DATA structure. (48 Bytes)
 *
 * @note If pBuffer is NULL, the function does nothing.
 */
void RtkUcsiInit(UINT8 *pBuffer)
{
	if (pBuffer)
	{
		memset(pBuffer, 0x00, sizeof(T_UCSI_DATA));
		pPPM.pUCSI = (P_UCSI_DATA)pBuffer;
		pPPM.pUCSI->ucsiversion[0] = (UINT8) UCSI_VERSION;
		pPPM.pUCSI->ucsiversion[1] = (UINT8)(UCSI_VERSION >> 8);
		RtkUcsiReset();
	}
}

/**
 * @brief Executes periodic 1ms tasks for the RTK UCSI (USB Type-C Connector System Software Interface) state machine.
 *
 * This function is intended to be called every 1ms. It manages the state transitions and operations
 * of the UCSI protocol for one or more PD (Power Delivery) ports. The function performs the following:
 *   - Checks if the PD service should be stopped for each port and returns early if so.
 *   - Handles a power-on delay countdown, if active.
 *   - Executes the appropriate state handler based on the current PPM (Platform Policy Manager) state.
 *
 * State handlers include:
 *   - Idle states (PPM_IDLE_0, PPM_IDLE_1)
 *   - Reset state (PPM_RESET_STATE)
 *   - Busy state (PPM_BUSY)
 *   - Command processing (PPM_PROCESS_CMD)
 *   - Notification event setting (PPM_SET_NOTIFY_EVENT)
 *   - LPM event reading (PPM_READ_LPM_EVENT)
 *   - Command acknowledgment waiting (PPM_WAIT_CMD_ACK)
 *   - OEM command processing (PPM_PROCESS_OEM_CMD)
 *
 * @note This function assumes that global structures such as `asPDDataS` and `pPPM` are properly initialized.
 * @note The function supports multiple PD ports if `PD_PortAll > 1`.
 */
void RtkUcsiRunT1ms(void)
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

/**
 * @brief Retrieves the vendor-specific port number for a given total PD port index.
 *
 * This function accesses the select_lpm_func array using the provided
 * portnum_in_total_pd index and returns the corresponding portnum_on_vendor_pd value.
 *
 * @param portnum_in_total_pd The index of the port in the total PD port list.
 * @return BYTE The vendor-specific port number associated with the given index.
 */
static BYTE ppm_get_portnum_on_vendor_pd(BYTE portnum_in_total_pd)
{
	return select_lpm_func[portnum_in_total_pd].portnum_on_vendor_pd;
}


#endif

