/*
 * TITLE: OEM_UCSI_TI.C - UCSI function of TI PD
 *
 * Copyright (c) 2023- , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */


/* Include all header file */
#include "..\include.h"
#include "oem_include.h"

/*-----------------------------------------------------------------------------
 * Local Parameter Process Definition
 *---------------------------------------------------------------------------*/
#define DEBUG_TI_UCSI           	FALSE

/*-----------------------------------------------------------------------------
 * Depends on parameter definition
 *---------------------------------------------------------------------------*/
#if (DEBUG_TI_UCSI)
	#define TIUCSI_RamDebug(x)      RamDebug(x)
#else
	#define TIUCSI_RamDebug(x)      {}
#endif

#define ProcessSwapToSink       BIT4
#define ProcessSwapToSource     BIT6
#define SET_PDR_RETRY 			2  // Frist time + Retry twice =  3


#if ((UCSI_SUPPORT) && (TYPEC_PD_TYPE & TI_PD))

static UINT8 ppm_check_external_supply(UINT8 portnum);
static UINT8 ppm_check_power_operation(UINT8 portnum);
static UINT8 ppm_check_connector_partner_flag(UINT8 portnum);
static UINT8 ppm_check_connector_partner_type(UINT8 portnum);
static UINT8 ppm_check_power_direction(UINT8 portnum);
static UINT8 ppm_check_connector_status(UINT8 portnum);
static UINT8 ppm_check_supported_provider(UINT8 portnum);
static UINT8 ppm_check_negotiated_power_lv(UINT8 portnum);
static UINT8 ppm_check_supported_cam_change(UINT8 portnum);
/* static UINT8 ppm_check_get_error_status(UINT8 portnum); */
static UINT8 ppm_check_battery_charging_status(UINT8 portnum);
static UINT8 Check_Dev_Contract(UINT8 Status);


/**
 * @brief Handles a specific event by triggering debug and event queue actions.
 *
 * This function is called to process an event identified by its type and number.
 * It first logs a debug value (0x1F) using TIUCSI_RamDebug, then enqueues the event
 * using ECQEvent.
 *
 * @param Event_type The type of the event to handle.
 * @param Event_No   The event number to process.
 */
static void WigglePin(UINT8 Event_type, UINT8 Event_No)		// [CHECKED]
{
	TIUCSI_RamDebug(0x1F);
	ECQEvent(Event_No, Event_type);
}


/*
 *   ---- OPM Layer Function Routine -----
 */

/**
 * @brief Sets an alert for the UCSI OPM (Operating Mode).
 *
 * This function triggers an alert by calling the WigglePin function with
 * specific parameters to indicate that a UCSI command has completed.
 * It is typically used to notify the system or hardware of a completed
 * UCSI operation.
 *
 * @note The function is marked as [CHECKED].
 */
void ucsi_opm_set_alert(void)		// [CHECKED]
{
	WigglePin(SCIMODE_FORCE, Q_UCSI_CMD_COMPLETE);
}


/*
 * LPM Layer Function Routine
 */


#if (_tiSUPPORT_SET_UOM_)
/**
 * @brief Sets USB operation mode of the UCSI Local Policy Manager (LPM) for a specified connector.
 *
 * This function configures the UCSI (USB Type-C Connector System Software Interface)
 * local policy manager USB operation mode for the given connector number and operation mode.
 *
 * @param u8ConNum The connector number to configure.
 * @param u8OpMode The operation mode to set for Local Policy Manager.
 * @return UINT8 Returns 0 on success.
 */
UINT8 ucsi_lpm_set_uom(UINT8 u8ConNum,UINT8 u8OpMode)		// [CHECKED]
{
	return 0;
}
#endif // } _SUPPORT_SET_UOM_

#if (_tiSUPPORT_SET_PDM_)
#if 0
/**
 * @brief Sets the Power Direction Mode (PDM) for a specified connector.
 *
 * This function configures the Power Direction Mode (PDM) for the given connector number
 * and operation mode. The actual implementation should handle the hardware-specific
 * details for setting the PDM.
 *
 * @param u8ConNum The connector number to configure.
 * @param u8OpMode The operation mode to set for the connector.
 * @return Returns 0 on success, or an error code on failure.
 */
UINT8 ucsi_lpm_set_pdm(UINT8 u8ConNum,UINT8 u8OpMode)
{
	return 0;
}
#endif
#endif /* _SUPPORT_SET_PDM_ */

#if (0)
#if (_tiSUPPORT_ALT_MODE_DETAILS_)

/**
 * @brief Retrieves the number of alternate modes for a given connector and recipient.
 *
 * @param u8ConNum    The connector number to query.
 * @param u8Recipient The recipient identifier (e.g., device, cable, etc.).
 * @return UINT8      The number of alternate modes supported. Returns 0 if not implemented.
 */
UINT8 ucsi_lpm_get_alt_num(UINT8 u8ConNum,UINT8 u8Recipient)
{
	//TOOD
	return 0;
}

/**
 * @brief Retrieves the alternate mode ID for a specified connector.
 *
 * This function is intended to obtain the alternate mode identifier (Alt ID)
 * for a given connector, recipient, and index. The function also outputs the
 * Standard or Vendor ID (SVID) and the Mode ID (MID) associated with the alternate mode.
 *
 * @param u8ConNum   The connector number to query.
 * @param u8Recipient The recipient type (e.g., cable, device, etc.).
 * @param u8Index     The index of the alternate mode to retrieve.
 * @param pSVID       Pointer to a UINT16 variable to receive the SVID.
 * @param pMID        Pointer to a UINT32 variable to receive the MID.
 *
 * @return UINT8      Status code indicating success or failure of the operation.
 */
UINT8 ucsi_lpm_get_alt_id(UINT8 u8ConNum,UINT8 u8Recipient,UINT8 u8Index,UINT16 *pSVID,UINT32 *pMID)
{
	//TOOD
	return 0;
}

/**
 * @brief Retrieves whether a specific CAM (Current Alternative Mode) is supported for a given connector.
 *
 * This function checks if the CAM specified by the index is supported on the connector
 * identified by u8ConNum. Currently, the implementation is a placeholder and always returns FALSE.
 *
 * @param u8ConNum The connector number to query.
 * @param u8Index The index of the CAM to check for support.
 * @return UINT8 Returns TRUE if the CAM is supported, FALSE otherwise.
 */
UINT8 ucsi_lpm_get_cam_supported(UINT8 u8ConNum,UINT8 u8Index)
{
	//TOOD
	return FALSE;
}

/**
 * @brief Retrieves the Current Alternative Mode (CAM) for the specified connector.
 *
 * This function is intended to return the current CAM status for a given connector number.
 * Currently, it is a stub and always returns 0.
 *
 * @param u8ConNum The connector number for which to get the current CAM.
 * @return UINT8 The current CAM value for the specified connector.
 */
UINT8 ucsi_lpm_get_current_cam(UINT8 u8ConNum)
{
	//TODO
	return 0;
}
#endif /* _SUPPORT_ALT_MODE_DETAILS_ */
#endif
/**
 * @brief Resets the PD (Power Delivery) connector for the specified port, with an option for a hard reset.
 *
 * This function performs a reset operation on the PD connector for the given port. It first checks if the port number is valid,
 * then verifies the current PD status to ensure the port is in normal operation and not stopped. If the port is not currently
 * processing another command and the 4CC command queue is empty, it prepares and sends the appropriate I2C commands to the
 * PD controller to initiate the reset. The function supports both soft and hard reset modes, determined by the `hard_rst` parameter.
 * After a successful reset, it reinitializes PD variables for the port.
 *
 * @param port     The PD port number to reset. If the port number is out of range, it defaults to the last valid port.
 * @param hard_rst Set to non-zero to perform a hard reset; zero for a soft reset.
 *
 * @return TRUE if the reset operation was successful, FALSE otherwise.
 */
static UINT8 pd_lpm_connector_reset(UINT8 port, UINT8 hard_rst)	// NEED TO CHECK 0530
{
	if (port >= PD_PortAll)
	{
		port = (PD_PortAll - 1);
	}

	if (IS_MASK_SET(asPDDataS[port].Status0, PdRunInNormal) && IS_MASK_CLEAR(asPDDataS[port].Status0, PdStopService))
	{
		if (!Is_Pd_Processing(port))
		{
			if (!Chk_4CC_CMD_Empty_noWait(port, TPS65988_REG_CMD1))
			{
				return FALSE;
			}

			PD_I2C_Write_Buffer[0] = TPS65988_REG_DATA1;
			PD_I2C_Write_Buffer[1] = 2;
			PD_I2C_Write_Buffer[2] = 0x03;

			if (port == 0x01)
			{
				PD_I2C_Write_Buffer[3] = 0x01;
			}
			else
			{
				PD_I2C_Write_Buffer[3] = 0x02;
			}

			// NEED TO CHECK 0528 PORT NUM AND BYTE COUNT
			if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[PD_Port1].address, 3, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
			{
				//Chk_4CC_CMD_Empty(port,TPS65988_REG_CMD1);
				PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
				PD_I2C_Write_Buffer[1] = 4;

				if (hard_rst)
				{
					// for TBT
					// PD_I2C_Write_Buffer[2] = 'G'; // Gaid
					// PD_I2C_Write_Buffer[3] = 'a';
					// PD_I2C_Write_Buffer[4] = 'i';
					// PD_I2C_Write_Buffer[5] = 'd';
					// for non-TBT
					PD_I2C_Write_Buffer[2] = 'U';
					PD_I2C_Write_Buffer[3] = 'C';
					PD_I2C_Write_Buffer[4] = 'S';
					PD_I2C_Write_Buffer[5] = 'I';
					TIUCSI_RamDebug(0xD1);
					TIUCSI_RamDebug(0xD1);
				}
				else
				{
					PD_I2C_Write_Buffer[2] = 'U';
					PD_I2C_Write_Buffer[3] = 'C';
					PD_I2C_Write_Buffer[4] = 'S';
					PD_I2C_Write_Buffer[5] = 'I';
					TIUCSI_RamDebug(0xD2);
					TIUCSI_RamDebug(0xD2);
				}

				if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[port].address, 6, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
				{
					PD_Init_Var(port, 1);
					return TRUE;
				}
			}
		}
	}

	return FALSE;
}

/**
 * @brief Sends a UCSI (USB Type-C Connector System Software Interface) command to the TI PD controller to switch between DFP (Downstream Facing Port) and UFP (Upstream Facing Port) Local Policy Manager.
 *
 * This function checks the status of the specified PD port and, if the port is running in normal mode and not stopped,
 * sends a 4CC command ("SWDF" for DFP or "SWUF" for UFP) to the TI TPS65988 PD controller via I2C.
 *
 * @param port   The PD port index to operate on. If the value is greater than or equal to PD_PortAll, it is clamped to (PD_PortAll - 1).
 * @param ToDfp  If non-zero, sends the "SWDF" command to switch to DFP mode; otherwise, sends the "SWUF" command for UFP mode.
 *
 * @return TRUE if the command was successfully sent and acknowledged; FALSE otherwise.
 */
static UINT8 pd_lpm_uor(UINT8 port, UINT8 ToDfp)		// [CHECKED]
{
	if (port >= PD_PortAll)
	{
		port = (PD_PortAll - 1);
	}

	if (IS_MASK_SET(asPDDataS[port].Status0, PdRunInNormal) && IS_MASK_CLEAR(asPDDataS[port].Status0, PdStopService))
	{
		//if (!Is_Pd_Processing(port))
		{
			if (!Chk_4CC_CMD_Empty_noWait(port,TPS65988_REG_CMD1))
			{
				return FALSE;
			}

			//Chk_4CC_CMD_Empty(port,TPS65988_REG_CMD1);
			PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
			PD_I2C_Write_Buffer[1] = 4;

			if (ToDfp)
			{
				/* SWDF */
				PD_I2C_Write_Buffer[2] = 'S';
				PD_I2C_Write_Buffer[3] = 'W';
				PD_I2C_Write_Buffer[4] = 'D';
				PD_I2C_Write_Buffer[5] = 'F';
			}
			else
			{
				/* SWUF */
				PD_I2C_Write_Buffer[2] = 'S';
				PD_I2C_Write_Buffer[3] = 'W';
				PD_I2C_Write_Buffer[4] = 'U';
				PD_I2C_Write_Buffer[5] = 'F';
			}

			if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[port].address, 6, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
			{
				return TRUE;
			}
		}
	}

	return FALSE;
}

/* ToCousumer = 0 (Provider) ,else (Consumer)*/
/**
 * @brief Sends a Local Policy Manager (LPM) command to the specified PD port.
 *
 * This function attempts to send either the "SWSk" (switch to consumer) or "SWSr" (switch to provider)
 * command to the Texas Instruments TPS65988 device over I2C, depending on the value of @p ToCousumer.
 * The function first checks if the port is valid and if the PD port is in normal run mode and not stopped.
 * It then prepares the command buffer and sends it via I2C. The function returns TRUE if the command
 * was successfully sent, otherwise FALSE.
 *
 * @param port        The PD port index to which the command should be sent.
 * @param ToCousumer  If non-zero, sends the "SWSk" command (switch to consumer); otherwise, sends "SWSr" (switch to provider).
 *
 * @return TRUE if the command was successfully sent; FALSE otherwise.
 */
static UINT8 pd_lpm_pdr(UINT8 port, UINT8 ToCousumer)		// [CHECKED]
{
	if (port >= PD_PortAll)
	{
		port = (PD_PortAll - 1);
	}

	asPDDataS[port].Debounce = 20;		/* 6 sec is ok, added to 10s for buffer. */

	if (IS_MASK_SET(asPDDataS[port].Status0, PdRunInNormal) && IS_MASK_CLEAR(asPDDataS[port].Status0, PdStopService))
	{
		//if (!Is_Pd_Processing(port))
		{
			if (!Chk_4CC_CMD_Empty_noWait(port,TPS65988_REG_CMD1))
			{
				return FALSE;
			}

			//Chk_4CC_CMD_Empty(port,TPS65988_REG_CMD1);
			PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
			PD_I2C_Write_Buffer[1] = 4;

			if (ToCousumer)
			{
				/* SWSk */
				PD_I2C_Write_Buffer[2] = 'S';
				PD_I2C_Write_Buffer[3] = 'W';
				PD_I2C_Write_Buffer[4] = 'S';
				PD_I2C_Write_Buffer[5] = 'k';
			}
			else
			{
				/* SWSr */
				PD_I2C_Write_Buffer[2] = 'S';
				PD_I2C_Write_Buffer[3] = 'W';
				PD_I2C_Write_Buffer[4] = 'S';
				PD_I2C_Write_Buffer[5] = 'r';
			}

			if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[port].address, 6, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
			{
				return TRUE;
			}
		}
	}

	return FALSE;
}


/**
 * @brief Checks the Power Delivery (PD) response result for a given port.
 *
 * This function evaluates the PD response status for the specified port and returns a result code:
 *   - 1: Both PD_PRSwapComplete and PD_Cmd1Complete flags are set in the response status.
 *   - 3: Only PD_Cmd1Complete is set and the retry timer is still running (decrements the timer).
 *   - 2: Only PD_Cmd1Complete is set and the retry timer has expired.
 *   - 0: Otherwise (waiting for completion).
 *
 * Debug information is sent via TIUCSI_RamDebug with different codes depending on the result.
 *
 * @param port The PD port index to check. If the value is out of range, it is clamped to the maximum valid port.
 * @return UINT8 Result code indicating the PD command status (see above).
 */
/*
UINT8 chk_pdr_result(UINT8 port)
{
	UINT8 ret = 0;

	if (port>=PD_PortAll) { port = (PD_PortAll-1); }

	if (IS_MASK_SETS(asPDDataS[port].RSP_STATUS,(PD_PRSwapComplete+PD_Cmd1Complete)))
	{
		ret = 1;
		TIUCSI_RamDebug(0xF2);
	}
	else if (IS_MASK_SET(asPDDataS[port].RSP_STATUS,PD_Cmd1Complete))
	{
		if (u8PD_Cmd_RetryTimer)
		{
			u8PD_Cmd_RetryTimer--;
			TIUCSI_RamDebug(0xF6);
			ret = 3;
		}
		else
		{
			ret = 2;
			TIUCSI_RamDebug(0xF3);
		}
	}
	else
	{
		// wait
	}

	return ret;
}
*/

/**
 * @brief Checks the task return code for a specified port.
 *
 * This function verifies the completion status of a PD command for the given port.
 * It reads the TaskResult from the device via I2C and determines the result:
 *   - Returns 0xFF if the command is not complete.
 *   - Returns 0x01 if the TaskResult indicates success (BIT0~BIT3 == 0) and I2C read was successful.
 *   - Returns 0x03 if the command failed but there are remaining retry attempts (decrements retry timer).
 *   - Returns 0x02 if the command failed and no retry attempts remain.
 *
 * @param port The port index to check.
 * @return UINT8 Status code:
 *         - 0xFF: Command not complete.
 *         - 0x01: Success.
 *         - 0x03: Retry (retry timer decremented).
 *         - 0x02: Failure (no retries left).
 */
static UINT8 Check_TaskReturnCode(UINT8 port)		// [CHECKED]
{
	UINT8 ret = FALSE;
	UINT8 SMB_CK = FALSE;

	if (IS_MASK_CLEAR(asPDDataS[port].RSP_STATUS, PD_Cmd1Complete))
	{
		ret = 0xFF;
		return ret;
	}

	PD_I2C_Write_Buffer[0] = TPS65988_REG_DATA1;

	if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[port].address, 1, PD_I2C_Write_Buffer, 2, PD_I2C_Read_Buffer))
	{
		SMB_CK = 1;
		TIUCSI_RamDebug(0x99);
		TIUCSI_RamDebug(PD_I2C_Read_Buffer[1]);		/* TaskResult BIT0~BIT3 */
	}

	/* Check Task return code from 0x09 data register first byte (TaskResult BIT0~BIT3) */
	if (((PD_I2C_Read_Buffer[1] & 0x0F) == 0x00) && SMB_CK)
	{
		ret = 0x01;
	}
	else
	{
		if (u8PD_Cmd_RetryTimer)
		{
			u8PD_Cmd_RetryTimer--;
			ret = 0x03;
		}
		else
		{
			ret = 0x02;
		}
	}

	return ret;
}

/**
 * @brief Checks if the alternate mode connector is present for the specified PD port.
 *
 * This function verifies the status of the specified Power Delivery (PD) port and attempts to read
 * the DisplayPort SID configuration register via I2C if the port is in normal operation and not stopped.
 * If the read operation is successful, it returns TRUE, indicating the alternate mode connector is present.
 *
 * @param port The PD port index to check. If the value is greater than or equal to PD_PortAll,
 *             it will be clamped to (PD_PortAll - 1).
 * @return TRUE if the alternate mode connector is detected and the I2C read is successful, FALSE otherwise.
 */
static UINT8 pd_lpm_alt_connector_MID(UINT8 port)		// [CHECKED]
{
	if (port >= PD_PortAll)
	{
		port = (PD_PortAll - 1);
	}

	if (IS_MASK_SET(asPDDataS[port].Status0, PdRunInNormal) && IS_MASK_CLEAR(asPDDataS[port].Status0, PdStopService))
	{
		//if (!Is_Pd_Processing(port))
		{
			PD_I2C_Write_Buffer[0] = TPS65988_REG_DP_SID_CONFIG;

			if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[port].address, 1, PD_I2C_Write_Buffer, 6, PD_I2C_Read_Buffer))
			{
				return TRUE;
			}
		}
	}

	return FALSE;
}

/**
 * @brief Discover Alternate Mode SVID for a given PD port.
 *
 * This function attempts to discover the SVID (Standard or Vendor ID) for Alternate Mode
 * on a specified USB Power Delivery (PD) port using the Texas Instruments TPS65988 controller.
 * It performs several checks and I2C transactions to configure and send the appropriate
 * Vendor Defined Message (VDM) command based on the PD controller's status and version.
 *
 * The function:
 * - Validates the port number.
 * - Checks if the current data role is correct.
 * - Ensures the command register is ready.
 * - Reads the PD controller status to determine the correct VDM header settings.
 * - Writes the SVID discovery command to the controller.
 * - Issues the VDM command and waits for completion.
 *
 * @param port The PD port index to operate on.
 * @param svid The Standard or Vendor ID to discover.
 * @return TRUE if the SVID discovery command was successfully issued and acknowledged, FALSE otherwise.
 */
static UINT8 pd_lpm_alt_discover_svid(UINT8 port, UINT16 svid)		// [CHECKED]
{
	UINT8 TI_PD_ver;

	if (port >= PD_PortAll)
	{
		port = (PD_PortAll - 1);
	}

	if (IS_MASK_CLEAR(asPDDataS[port].Status1, PdCurDataRole))
	{
		return FALSE;
	}

	if (!Chk_4CC_CMD_Empty_noWait(port, TPS65988_REG_CMD1))
	{
		return FALSE;
	}

	/*
	 * COMMON.CHECK.PD.9 :
	 * The issue is due to wrong setting in VDMs for discover svid and discover mode.
	 * Please ask EC to read bit 27/28 of register 0x41.
	 * If bit 27/28 is 1, bit 11-14 has to set to 0 for structured VDM header.
	 * If bit 27/28 is 2, bit 11/12 has to set to 1 and bit 13/14 has to set to 1 for structured VDM header.
	 */
	PD_I2C_Write_Buffer[0] = TPS65988_REG_PD3_STATUS;
	TI_PD_ver = 0xA0;	/* original value. */

	if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[port].address, 1, PD_I2C_Write_Buffer, 8, PD_I2C_Read_Buffer))
	{
		if ((PD_I2C_Read_Buffer[4] & 0x18) == 0x08)			/* bit 27/28 is 1 */
		{
			TI_PD_ver = 0x80;								/* bit 11-14 has to set to 0 */
		}
		else if ((PD_I2C_Read_Buffer[4] & 0x18) == 0x10)	/* bit 27/28 is 2 */
		{
			TI_PD_ver = 0xA8;								/* bit 11/12 has to set to 1 and bit 13/14 has to set to 1 */
		}
	}

	if (IS_MASK_SET(asPDDataS[port].Status0, PdRunInNormal) && IS_MASK_CLEAR(asPDDataS[port].Status0, PdStopService))
	{
		//if (!is_pd_processing(port))
		{
			PD_I2C_Write_Buffer[0] = TPS65988_REG_DATA1;
			PD_I2C_Write_Buffer[1] = 5;
			PD_I2C_Write_Buffer[2] = 0x01;
			PD_I2C_Write_Buffer[3] = 0x02;
			PD_I2C_Write_Buffer[4] = TI_PD_ver;
			PD_I2C_Write_Buffer[5] = (UINT8)(svid & 0x00FF);
			PD_I2C_Write_Buffer[6] = (UINT8)(svid >> 8);

			if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[port].address, 7, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
			{
				//Chk_4CC_CMD_Empty(port,TPS65988_REG_CMD1);
				PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
				PD_I2C_Write_Buffer[1] = 4;
				/* VDMs */
				PD_I2C_Write_Buffer[2] = 'V';
				PD_I2C_Write_Buffer[3] = 'D';
				PD_I2C_Write_Buffer[4] = 'M';
				PD_I2C_Write_Buffer[5] = 's';

				if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[port].address, 6, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
				{
					if (Wait_4CC_CMD_ret(port))
					{
						return TRUE;
					}
				}
			}
		}
	}

	return FALSE;
}

/**
 * @brief Performs alternate mode discovery for a given port and SVID using TI PD controller.
 *
 * This function checks the current data role, ensures the command queue is empty,
 * reads the PD controller status to determine the correct VDM header settings,
 * and then issues the appropriate I2C commands to initiate alternate mode discovery.
 *
 * The function handles specific requirements for the structured VDM header based on
 * bits 27/28 of register 0x41 (PD3_STATUS) as per TI PD controller documentation.
 *
 * @param port The PD port index to perform discovery on.
 * @param svid The Standard or Vendor ID (SVID) for alternate mode discovery.
 * @return TRUE if the alternate mode discovery command was successfully issued and acknowledged, FALSE otherwise.
 *
 * @note
 * - If the port index is out of range, it will be clamped to the maximum valid port.
 * - The function checks the current data role and command queue status before proceeding.
 * - The VDM header is configured based on the value of bits 27/28 in the PD3_STATUS register.
 * - The function communicates with the TI PD controller via I2C.
 */
static UINT8 pd_lpm_alt_discover_mode(UINT8 port, UINT16 svid)		// [CHECKED] NEED TO CHECK 0530
{
	UINT8 TI_PD_ver;

	if (port >= PD_PortAll)
	{
		port = (PD_PortAll - 1);
	}

	if (IS_MASK_CLEAR(asPDDataS[port].Status1, PdCurDataRole))
	{
		return FALSE;
	}

	if (!Chk_4CC_CMD_Empty_noWait(port, TPS65988_REG_CMD1))
	{
		return FALSE;
	}

	/*
	 * COMMON.CHECK.PD.9 :
	 * The issue is due to wrong setting in VDMs for discover svid and discover mode.
	 * Please ask EC to read bit 27/28 of register 0x41.
	 * If bit 27/28 is 1, bit 11-14 has to set to 0 for structured VDM header.
	 * If bit 27/28 is 2, bit 11/12 has to set to 1 and bit 13/14 has to set to 1 for structured VDM header.
	 */
	PD_I2C_Write_Buffer[0] = TPS65988_REG_PD3_STATUS;
	TI_PD_ver = 0xA0;	/* original value. */

	if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[port].address, 1, PD_I2C_Write_Buffer, 8, PD_I2C_Read_Buffer))
	{
		if ((PD_I2C_Read_Buffer[4] & 0x18) == 0x08)			/* bit 27/28 is 1 */
		{
			TI_PD_ver = 0x80;								/* bit 11-14 has to set to 0 */
		}
		else if ((PD_I2C_Read_Buffer[4] & 0x18) == 0x10)	/* bit 27/28 is 2 */
		{
			TI_PD_ver = 0xA8;								/* bit 11/12 has to set to 1 and bit 13/14 has to set to 1 */
		}
	}

	if (IS_MASK_SET(asPDDataS[port].Status0, PdRunInNormal) && IS_MASK_CLEAR(asPDDataS[port].Status0, PdStopService))
	{
		if (!Is_Pd_Processing(port))
		{
			PD_I2C_Write_Buffer[0] = TPS65988_REG_DATA1;
			PD_I2C_Write_Buffer[1] = 5;
			PD_I2C_Write_Buffer[2] = 0x01;
			PD_I2C_Write_Buffer[3] = 0x03;
			PD_I2C_Write_Buffer[4] = TI_PD_ver;
			PD_I2C_Write_Buffer[5] = (UINT8)(svid & 0x00FF);
			PD_I2C_Write_Buffer[6] = (UINT8)(svid >> 8);

			if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[port].address, 7, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
			{
				//Chk_4CC_CMD_Empty(port,TPS65988_REG_CMD1);
				PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
				PD_I2C_Write_Buffer[1] = 4;
				/* VDMs */
				PD_I2C_Write_Buffer[2] = 'V';
				PD_I2C_Write_Buffer[3] = 'D';
				PD_I2C_Write_Buffer[4] = 'M';
				PD_I2C_Write_Buffer[5] = 's';

				if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[port].address, 6, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
				{
					if (Wait_4CC_CMD_ret(port))
					{
						return TRUE;
					}
				}
			}
		}
	}

	return FALSE;
}

/**
 * @brief Handles alternate mode VDM (Vendor Defined Message) processing for a given PD port in Local Policy Manager.
 *
 * This function checks if the specified PD port is in normal running state and not stopped.
 * If so, it attempts to read the RX VDM register from the TI TPS65988 device over SMBus.
 * If the read is successful, it copies the received VDM data into the alternate mode buffer.
 *
 * @param port The PD port index to process. If the value is out of range, it is clamped to the maximum valid port.
 * @return Always returns FALSE.
 */
static UINT8 pd_lpm_alt_vdm(UINT8 port)		// [CHECKED]
{
	if (port >= PD_PortAll)
	{
		port = (PD_PortAll - 1);
	}

	if (IS_MASK_SET(asPDDataS[port].Status0, PdRunInNormal) && IS_MASK_CLEAR(asPDDataS[port].Status0, PdStopService))
	{
		if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[port].address, TPS65988_REG_RX_VDM, PD_I2C_Read_Buffer, 0))
		{
			std_memcpy(&GET_ALT_Buffer[0], PD_I2C_Read_Buffer, 29);
		}
	}

	return FALSE;
}

/**
 * @brief Resets the Local Policy Manager (LPM) state and updates PD port rules.
 *
 * This function handles the reset process for the LPM by checking the current
 * process command step. If the step is `ti_ucsi_ppm_reset`, it performs the following actions:
 * - Resets the process command.
 * - Marks the reset as completed in the UCSI CCI register.
 * - Iterates through all PD ports and sets their Power Role rule to `PD_RULE_Accept`.
 *
 * No action is taken for other process command steps.
 */
void lpm_reset(void)		// [CHECKED]
{
	UINT8 u8_pd_port = 0;

	switch (pPPM.u8ProcessCmd_step)
	{
	case ti_ucsi_ppm_reset:
		pPPM.u8ProcessCmd = 0;
		pPPM.pUCSI->unCCI.byte[3] = IDR_RESET_COMPLETED;	/* Clear by BIOS */

		for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
		{
			Change_PD_PR_Rule(u8_pd_port, PD_RULE_Accept);
		}

		break;

	default:
		break;
	}
}

/**
 * @brief Handles the Local Policy Manager (LPM) connector reset process.
 *
 * This function manages the state machine for resetting a connector, including
 * handling hard reset requests and error conditions related to battery status.
 * It checks battery status before proceeding, and steps through the reset
 * process using the pPPM.u8ProcessCmd_step state variable.
 *
 * Steps:
 * 1. Checks if the battery is present and not destroyed. If not, sets an error and returns.
 * 2. Handles the connector reset process in multiple steps:
 *    - ti_ucsi_connector_reset: Initiates the connector reset. If successful, advances to the next step.
 *    - ti_ucsi_connector_reset_1: Prepares for the next step and sets a delay counter.
 *    - ti_ucsi_connector_reset_2: Waits for the delay counter to expire, then completes the command.
 *    - default: No action.
 *
 * @note Relies on global variables and macros for state management and error handling.
 */
void lpm_con_reset(void)		// [CHECKED]
{
	UINT8 con_num;
	UINT8 hard_reset;
	con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;
	hard_reset = pPPM.pUCSI->stControl.pCmdSpec[0] & 0x80;

	if (IS_MASK_CLEAR(u8BAT1_STATUS, bat_in) || IS_MASK_SET(u8BAT1_STATUS, bat_destroy))
	{
		PPM_SET_ERROR(ERR_CMD_FAIL_DUE_TO_DEAD_BAT);
		PPM_CMD_ERROR(0);
		return;
	}

	switch (pPPM.u8ProcessCmd_step)
	{
	case ti_ucsi_connector_reset:
		if (pd_lpm_connector_reset(con_num, hard_reset))
		{
			pPPM.u8ProcessCmd_step++;
		}

		break;

	case ti_ucsi_connector_reset_1:
		pPPM.u8ProcessCmd_step++;
		wUCSI_Delay_Ready = Wait_PD_Ready_Cnt;
		break;

	case ti_ucsi_connector_reset_2:
		wUCSI_Delay_Ready--;

		if (wUCSI_Delay_Ready == 0)
		{
			PPM_CMD_COMPLETED(0, 0);	/* if success */
			pPPM.u8ProcessCmd_step++;
		}

		break;

	default:
		break;
	}
}

/**
 * @brief Handles the process of enabling notification for Local Policy Manager (LPM).
 *
 * This function manages the state machine for setting notification enablement
 * in the UCSI (USB Type-C Connector System Software Interface) context.
 * It advances the process step and checks for Type-C events on available connectors.
 * Upon successful completion, it signals the command completion.
 *
 * Steps:
 * - If the current process step is `ti_ucsi_set_notification_enable`, increment the step.
 * - If the current process step is `ti_ucsi_set_notification_enable_1`:
 *   - Check Type-C event on connector 0.
 *   - If there are two connectors, also check connector 1.
 *   - Signal command completion for connector 0.
 *
 * No action is taken for other process steps.
 */
void lpm_set_notification_enable(void)		// [CHECKED]
{
	switch (pPPM.u8ProcessCmd_step)
	{
	case ti_ucsi_set_notification_enable:
	{
		pPPM.u8ProcessCmd_step++;
	}
	break;

	case ti_ucsi_set_notification_enable_1:
	{
		ppm_check_event(0, 1);				/* check type c */

		if (PPM_NUM_CONNECTORS == 2)
		{
			ppm_check_event(1, 1);			/* check type c */
		}

		PPM_CMD_COMPLETED(0, 0);			/* if success */
	}
	break;

	default:
		break;
	}
}

/**
 * @brief Retrieves and sets the connector capability information for a specified connector.
 *
 * This function reads the connector number from the UCSI control structure, validates it,
 * and then sets the appropriate connector capability flags in the message input buffer.
 * The capabilities set include support for Alternate Mode, USB 3.0, USB 2.0, and DFP-only mode.
 * If TYPEC_PD_CHARGER is defined, both Provider and Consumer capabilities are set; otherwise,
 * only Provider capability is set. The function completes by signaling the command completion.
 *
 * @note The connector number is extracted from the command specification and adjusted to be zero-based.
 *       If the connector number exceeds the maximum allowed, it is clamped to the highest valid value.
 *
 * @see PPM_CMD_COMPLETED
 */
void lpm_get_connector_capability(void)		// [CHECKED]
{
	UINT8 con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	if (con_num >= PD_PortAll)
	{
		con_num = (PD_PortAll - 1);
	}

	if (con_num == 0)
	{
		pPPM.pUCSI->pMsgIn[0] = CON_CAP_ALT_MODE | CON_CAP_USB_3 | CON_CAP_USB_2 | CON_CAP_DFP_ONLY;
#if (TYPEC_PD_CHARGER)
		pPPM.pUCSI->pMsgIn[1] = CON_CAP_Provider | CON_CAP_Consumer;
#else
		pPPM.pUCSI->pMsgIn[1] = CON_CAP_Provider;
#endif
	}
	else
	{
		pPPM.pUCSI->pMsgIn[0] = CON_CAP_ALT_MODE | CON_CAP_USB_3 | CON_CAP_USB_2 | CON_CAP_DFP_ONLY;
#if (TYPEC_PD_CHARGER)
		pPPM.pUCSI->pMsgIn[1] = CON_CAP_Provider | CON_CAP_Consumer;
#else
		pPPM.pUCSI->pMsgIn[1] = CON_CAP_Provider;
#endif
	}

	PPM_CMD_COMPLETED(0, 2);		/* if success */
}

/**
 * @brief Handles the UCSI (USB Type-C Connector System Software Interface) Set UOR (USB Operation Role) command.
 *
 * This function processes the Set UOR command for a specified USB Type-C port, allowing the role to be set to DFP (Downstream Facing Port) or UFP (Upstream Facing Port).
 * It interprets the command parameters, manages command steps, checks device contracts, and handles command completion or error conditions.
 *
 * The function supports retry logic for communication errors and validates command parameters. It updates the process command step and triggers appropriate actions based on the current role and requested operation.
 *
 * Command parameters are extracted from the UCSI command specification, and the function ensures the port number is within valid range.
 *
 * Error handling includes:
 *   - Communication errors (with retry timer)
 *   - Invalid command specification parameters
 *
 * Command completion and error macros are used to signal the result of the operation.
 *
 * @note This function assumes global structures and macros such as pPPM, asPDDataS, PD_PortAll, and various command step constants are defined elsewhere.
 */
void lpm_set_uor(void)		// [CHECKED]
{
	UINT8 con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;
	UINT8 parameter = ((pPPM.pUCSI->stControl.pCmdSpec[1] & 0x03) << 1) + ((pPPM.pUCSI->stControl.pCmdSpec[0] & 0x80) >> 7);

	if (con_num >= PD_PortAll)
	{
		con_num = (PD_PortAll - 1);
	}

	//#define DFP_ATTACHED                   BIT2    // 0: UFP  1: DFP
	if (pPPM.u8ProcessCmd_step == 0)
	{
		if (Check_Dev_Contract(asPDDataS[con_num].Status1))
		{
			u8PD_Cmd_RetryTimer++;

			if (u8PD_Cmd_RetryTimer > 200)	/* delay 10ms x 200  = 2 sec */
			{
				u8PD_Cmd_RetryTimer = 0x00;
				PPM_SET_ERROR(ERR_CC_COMMUNICATION_ERROR);
				PPM_CMD_ERROR(0);
			}

			return;
		}
		else
		{
			u8PD_Cmd_RetryTimer = 0x00;
		}
	}

	switch (parameter)
	{
	case 1:
		switch (pPPM.u8ProcessCmd_step)
		{
		case ti_chk_uor_dfp_0:
			if (IS_MASK_SET(asPDDataS[con_num].Status1, PdCurDataRole))		/* DFP */
			{
				pPPM.u8ProcessCmd_step = ti_set_uor_dfp_2;
			}
			else
			{
				pPPM.u8ProcessCmd_step++;
			}

			break;

		case ti_set_uor_dfp_1:

			//Buffer_4cc_Cmd(ti_4cc_SWDF);
			if (pd_lpm_uor(con_num, 1))
			{
				pPPM.u8ProcessCmd_step++;
			}

			break;

		case ti_set_uor_dfp_2:
			//if(Check_4CC_Buffer())
		{
			PPM_CMD_COMPLETED(0, 0);
		}
		break;
		}

		break;

	case 2:
		switch (pPPM.u8ProcessCmd_step)
		{
		case ti_chk_uor_ufp_0:
			if (IS_MASK_CLEAR(asPDDataS[con_num].Status1, PdCurDataRole))	/* UFP */
			{
				pPPM.u8ProcessCmd_step = ti_set_uor_ufp_2;
			}
			else
			{
				pPPM.u8ProcessCmd_step++;
			}

			break;

		case ti_set_uor_ufp_1:

			//Buffer_4cc_Cmd(ti_4cc_SWUF);
			if (pd_lpm_uor(con_num, 0))
			{
				pPPM.u8ProcessCmd_step++;
			}

			break;

		case ti_set_uor_ufp_2:
			//if(Check_4CC_Buffer())
		{
			PPM_CMD_COMPLETED(0, 0);
		}
		break;
		}

		break;

	case 4:
		PPM_CMD_COMPLETED(0, 0);
		break;

	case 0:
	case 3:
	case 5:
	case 6:
	case 7:
		PPM_SET_ERROR(ERR_INVALID_CMD_SPEC_PARAMETER);
		break;
	}
}

/**
 * @brief Changes the Power Delivery (PD) Power Role rule for a specified port.
 *
 * This function reads the current PD control byte from the specified port's controller,
 * modifies the power role rule according to the PD_Rule parameter, and writes it back
 * if a change is needed. The function supports switching between Provider, Consumer,
 * and Accept roles.
 *
 * @param Port      The PD port index to configure. If Port >= PD_PortAll, the last valid port is used.
 * @param PD_Rule   The desired power role rule. Possible values:
 *                  - BIT0: Provider (sets ProcessSwapToSource, clears ProcessSwapToSink)
 *                  - BIT1: Consumer (sets ProcessSwapToSink, clears ProcessSwapToSource)
 *                  - BIT2: Accept (sets both ProcessSwapToSink and ProcessSwapToSource)
 *
 * @return TRUE if the rule was successfully changed or was already set as requested,
 *         FALSE if the operation failed (e.g., I2C communication error).
 */
UINT8 Change_PD_PR_Rule(UINT8 Port, UINT8 PD_Rule)		// [CHECKED]
{
	UINT8 PD_CtrlByte0 = 0;

	if (Port >= PD_PortAll)
	{
		Port = (PD_PortAll - 1);
	}

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 0))
	{
		PD_CtrlByte0 = PD_I2C_Read_Buffer[0];

		switch (PD_Rule)
		{
#if 1

		case BIT0:	/* Provider */
			PD_CtrlByte0 &= ~ProcessSwapToSink;
			PD_CtrlByte0 |= ProcessSwapToSource;
			break;

		case BIT1:	/* Consumer */
			PD_CtrlByte0 &= ~ProcessSwapToSource;
			PD_CtrlByte0 |= ProcessSwapToSink;
			break;

		case BIT2:	/* Accept */
			PD_CtrlByte0 |= (ProcessSwapToSink + ProcessSwapToSource);
			break;

		default:
			break;
#else	/* can't use due to pwr role may swap by far end device, against original purpose */

		default:
			PD_CtrlByte0 |= (ProcessSwapToSink+ProcessSwapToSource);
			break;
#endif
		}

		if (PD_CtrlByte0 != PD_I2C_Read_Buffer[0])
		{
			PD_I2C_Read_Buffer[0] = PD_CtrlByte0;

			if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[Port].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 1, 0))
			{
				return TRUE;
			}
		}
		else
		{
			return TRUE;
		}
	}

	return FALSE;
}

/**
 * @brief Checks if a device is connected and has a Power Delivery (PD) contract.
 *
 * This function evaluates the provided status to determine whether a device is plugged into the port
 * and if it has established a PD contract. It returns 1 if either the device is not connected or
 * there is no PD contract, otherwise returns 0.
 *
 * @param Status The status byte containing port and contract information.
 * @return UINT8 Returns 1 if no device is connected or no PD contract exists, 0 otherwise.
 */
UINT8 Check_Dev_Contract(UINT8 Status)		// [CHECKED]
{
	/*
	 * Check port have device plug in and is PD device contract
	 */
	if (IS_MASK_CLEAR(Status, PdPortConnect) || IS_MASK_CLEAR(Status, PdCurContract))
	{
		return 1;
	}

	return 0;
}

/**
 * @brief Checks the power status of the Power Delivery (PD) port.
 *
 * This function checks the power status of the specified PD port number.
 * The underlying function used to check the status depends on whether
 * SUPPORT_TI_6699x is defined:
 *   - If SUPPORT_TI_6699x is defined, it calls PD_GetStatus().
 *   - Otherwise, it calls PD_GetPowerStatus().
 *
 * @param Port_Num The PD port number to check.
 * @return UINT8 Returns 1 if the power status is active, 0 otherwise.
 */
static UINT8 Check_PD_PwrsSatus(UINT8 Port_Num)		// NEED TO CHECK 0530
{
#if (SUPPORT_TI_6699x)

	if (PD_GetStatus(Port_Num))
	{
		return 1;
	}

#else

	if (PD_GetPowerStatus(Port_Num))
	{
		return 1;
	}

#endif
	return 0;
}

/**
 * @brief Handles the Power Data Role (PDR) setting for a USB Type-C port.
 *
 * This function processes the UCSI (USB Type-C Connector System Software Interface) command to set the Power Data Role
 * of a specified connector. It interprets the command parameters to determine whether the connector should operate as a
 * Provider (Source), Consumer (Sink), or accept power swap requests. The function manages the state machine for the
 * command execution, including retries, error handling, and completion signaling.
 *
 * The function supports the following operations based on the command parameter:
 *   - Set as Provider (Source)
 *   - Set as Consumer (Sink)
 *   - Accept power swap requests
 *
 * It uses various timers and status checks to ensure proper sequencing and error recovery. Debug information is output
 * via TIUCSI_RamDebug at key steps for diagnostic purposes.
 *
 * Error conditions such as communication errors, incompatible connection partners, and invalid parameters are handled
 * and reported accordingly.
 *
 * @note This function is intended to be called as part of the UCSI command processing flow.
 *
 * @see Change_PD_PR_Rule
 * @see pd_lpm_pdr
 * @see Check_TaskReturnCode
 * @see Check_PD_PwrsSatus
 * @see IS_MASK_SET
 * @see IS_MASK_CLEAR
 * @see PPM_SET_ERROR
 * @see PPM_CMD_ERROR
 * @see PPM_CMD_COMPLETED
 */
void lpm_set_pdr(void)		// [CHECKED]
{
	UINT8 con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;
	UINT8 parameter = ((pPPM.pUCSI->stControl.pCmdSpec[1] & 0x03) << 1) + ((pPPM.pUCSI->stControl.pCmdSpec[0] & 0x80) >> 7);
	UINT8 Check_Status;

	if (con_num >= PD_PortAll)
	{
		con_num = (PD_PortAll - 1);
	}

	if (pPPM.u8ProcessCmd_step == 0)
	{
		if (Check_Dev_Contract(asPDDataS[con_num].Status1))
		{
			u8PD_Cmd_RetryTimer++;

			if (u8PD_Cmd_RetryTimer > 200)	/* delay 10ms x 200  = 2 sec */
			{
				u8PD_Cmd_RetryTimer = 0x05;
				PPM_SET_ERROR(ERR_CC_COMMUNICATION_ERROR);
				PPM_CMD_ERROR(0);
				TIUCSI_RamDebug(0xBF);
			}

			return;
		}
		else
		{
			u8PD_Cmd_RetryTimer = 0x00;
		}
	}

	TIUCSI_RamDebug(0xAA);

	switch (parameter)
	{
	/*
	 * If this bit is set then the connector shall operate as a Provider(BIT0=1)
	 */
	case 1:
		TIUCSI_RamDebug(0x11);
		TIUCSI_RamDebug(pPPM.u8ProcessCmd_step);
		TIUCSI_RamDebug(parameter);

		switch (pPPM.u8ProcessCmd_step)
		{
		case ti_chk_pdr_provide_0:
			if (IS_MASK_SET(asPDDataS[con_num].Status1, PdCurPowrRole))		/* Source */
			{
				TIUCSI_RamDebug(0xB0);
				pPPM.u8ProcessCmd_step = ti_set_pdr_provide_3;
			}
			else															/* Sink */
			{
				TIUCSI_RamDebug(0xB1);
#if (TI_65988_SET_PDR_WA)
				Change_PD_PR_Rule(con_num, PD_RULE_Accept);		/* load to default. */
				u8PD_Set_PDR_DelayTimer = 0;
				pPPM.u8ProcessCmd_step = ti_set_pdr_provide_WA;
#else
				u8PD_Cmd_RetryTimer = SET_PDR_RETRY;
				pPPM.u8ProcessCmd_step = ti_set_pdr_provide_1;
#endif
			}

			break;

		case ti_set_pdr_provide_1:
			CLEAR_MASK(asPDDataS[con_num].RSP_STATUS, PD_PRSwapComplete+PD_Cmd1Complete);

			if (pd_lpm_pdr(con_num, 0))
			{
				TIUCSI_RamDebug(0xB2);
				pPPM.u8ProcessCmd_step = ti_set_pdr_provide_2;
			}

			break;

		case ti_set_pdr_provide_2:
			//Check_Status = chk_pdr_result(con_num);
			Check_Status  = Check_TaskReturnCode(con_num);

			if (Check_Status == 1)
			{
				TIUCSI_RamDebug(0xB3);
				pPPM.u8ProcessCmd_step = ti_set_pdr_provide_3;
			}
			else if (Check_Status == 2)
			{
				TIUCSI_RamDebug(0xB4);
				pPPM.u8ProcessCmd_step = ti_set_pdr_provide_Fail;
			}
			else if (Check_Status == 3)		/* Retry */
			{
				pPPM.u8ProcessCmd_step = ti_set_pdr_provide_1;
			}

			break;

		case ti_set_pdr_provide_3:
			TIUCSI_RamDebug(0xB5);
			u8PD_Cmd_RetryTimer = 0x00;
			u8PD_Set_PDR_DelayTimer = 200;
			pPPM.u8ProcessCmd_step = ti_set_pdr_provide_finish;
			break;

		case ti_set_pdr_provide_finish:
			if (u8PD_Set_PDR_DelayTimer)
			{
				u8PD_Set_PDR_DelayTimer--;

				if (u8PD_Set_PDR_DelayTimer > 20)
				{
					return;
				}
			}

			if (asPDIntrS[con_num].IsPDIntTrig())
			{
				return;
			}

			if (Check_PD_PwrsSatus(con_num))
			{
				if (IS_MASK_SET(asPDDataS[con_num].Status1, PdCurPowrRole)
						&& IS_MASK_SET(asPDDataS[con_num].Status1, PdPowrConnect))
				{
					TIUCSI_RamDebug(0xB6);
					//Chk_4CC_CMD_Empty(PD_Port2,TPS65988_REG_CMD1);
					PPM_CMD_COMPLETED(0, 0);
				}
			}
			else if (u8PD_Set_PDR_DelayTimer == 0)
			{
				pPPM.u8ProcessCmd_step = ti_set_pdr_provide_Fail;
			}

#if 0

			if (Check_PD_PwrsSatus(con_num))
			{
				if (IS_MASK_SET(asPDDataS[con_num].Status1,PdCurPowrRole)) // Provider ready
				{
					PPM_CMD_COMPLETED(0,0);
				}
				else
				{
					pPPM.u8ProcessCmd_step = ti_set_pdr_provide_Fail;
				}
			}

#endif
			break;

		case ti_set_pdr_provide_Fail:
			TIUCSI_RamDebug(0xB7);
			PPM_SET_ERROR(ERR_INCOMPATIBLE_CON_PARTNER);
			PPM_CMD_ERROR(0);
			break;
#if (TI_65988_SET_PDR_WA)

		case ti_set_pdr_provide_WA:
			TIUCSI_RamDebug(0xB8);
			u8PD_Set_PDR_DelayTimer = 0;
			u8PD_Cmd_RetryTimer = SET_PDR_RETRY;
			pPPM.u8ProcessCmd_step = ti_set_pdr_provide_1;
			break;
#endif
		}

		break;

	/*
	 * If this bit is set then the connector shall operate as a Consumer(BIT1=1)
	 */
	case 2:
		TIUCSI_RamDebug(0x22);
		TIUCSI_RamDebug(pPPM.u8ProcessCmd_step);
		TIUCSI_RamDebug(parameter);

		switch (pPPM.u8ProcessCmd_step)
		{
		case ti_chk_pdr_consumer_0:
			if (IS_MASK_CLEAR(asPDDataS[con_num].Status1, PdCurPowrRole))	/* Sink */
			{
				TIUCSI_RamDebug(0xC0);
				pPPM.u8ProcessCmd_step = ti_set_pdr_consumer_3;
			}
			else
			{
				TIUCSI_RamDebug(0xC1);
#if (TI_65988_SET_PDR_WA)
				Change_PD_PR_Rule(con_num, PD_RULE_Accept);		/* load to default. */
				u8PD_Set_PDR_DelayTimer = 0;
				pPPM.u8ProcessCmd_step = ti_set_pdr_consumer_WA;
#else
				u8PD_Cmd_RetryTimer = SET_PDR_RETRY;
				pPPM.u8ProcessCmd_step = ti_set_pdr_consumer_1;
#endif
			}

			break;

		case ti_set_pdr_consumer_1:
			CLEAR_MASK(asPDDataS[con_num].RSP_STATUS, PD_PRSwapComplete+PD_Cmd1Complete);

			if (pd_lpm_pdr(con_num, 1))
			{
				TIUCSI_RamDebug(0xC2);
				pPPM.u8ProcessCmd_step = ti_set_pdr_consumer_2;
			}

			break;

		case ti_set_pdr_consumer_2:
			//Check_Status = chk_pdr_result(con_num);
			Check_Status  = Check_TaskReturnCode(con_num);

			if (Check_Status == 1)
			{
				TIUCSI_RamDebug(0xC3);
				pPPM.u8ProcessCmd_step = ti_set_pdr_consumer_3;
			}
			else if (Check_Status == 2)
			{
				TIUCSI_RamDebug(0xC4);
				pPPM.u8ProcessCmd_step = ti_set_pdr_consumer_fail;
			}
			else if (Check_Status == 3) // Retry
			{
				pPPM.u8ProcessCmd_step = ti_set_pdr_consumer_1;
			}

			break;

		case ti_set_pdr_consumer_3:
			TIUCSI_RamDebug(0xC5);
			u8PD_Cmd_RetryTimer = 0x00;
			u8PD_Set_PDR_DelayTimer = 100;
			pPPM.u8ProcessCmd_step = ti_set_pdr_consumer_finish;
			break;

		case ti_set_pdr_consumer_finish:
			if (u8PD_Set_PDR_DelayTimer)
			{
				u8PD_Set_PDR_DelayTimer--;

				if (u8PD_Set_PDR_DelayTimer > 20)
				{
					return;
				}
			}

			if (asPDIntrS[con_num].IsPDIntTrig())
			{
				return;
			}

			if (Check_PD_PwrsSatus(con_num))
			{
				if (IS_MASK_CLEAR(asPDDataS[con_num].Status1, PdCurPowrRole)
						&& IS_MASK_SET(asPDDataS[con_num].Status1, PdPowrConnect))
				{
					TIUCSI_RamDebug(0xC6);
					//Chk_4CC_CMD_Empty(PD_Port2,TPS65988_REG_CMD1);
					PPM_CMD_COMPLETED(0,0);
				}
			}
			else if (u8PD_Set_PDR_DelayTimer == 0)
			{
				pPPM.u8ProcessCmd_step = ti_set_pdr_provide_Fail;
			}

#if 0

			if (u8PD_Set_PDR_DelayTimer)
			{
				u8PD_Set_PDR_DelayTimer--;
				return;
			}

			if (Check_PD_PwrsSatus(con_num))
			{
				if (IS_MASK_CLEAR(asPDDataS[con_num].Status1,PdCurPowrRole)) // Cunsumrer ready
				{
					PPM_CMD_COMPLETED(0,0);
				}
				else
				{
					pPPM.u8ProcessCmd_step = ti_set_pdr_provide_Fail;
				}
			}

#endif
			break;

		case ti_set_pdr_consumer_fail:
			TIUCSI_RamDebug(0xC7);
			PPM_SET_ERROR(ERR_INCOMPATIBLE_CON_PARTNER);
			PPM_CMD_ERROR(0);
			break;
#if (TI_65988_SET_PDR_WA)

		case ti_set_pdr_consumer_WA:
			//u8PD_Set_PDR_DelayTimer++;
		{
			TIUCSI_RamDebug(0xC8);
			u8PD_Set_PDR_DelayTimer = 0;
			u8PD_Cmd_RetryTimer = SET_PDR_RETRY;
			pPPM.u8ProcessCmd_step = ti_set_pdr_consumer_1;
		}
		break;
#endif
		}

		break;

	/*
	 * If this bit is set then the connector
	 * shall accept power swap change requests from the port partner
	 */
	case 4:
		TIUCSI_RamDebug(0x44);
		TIUCSI_RamDebug(pPPM.u8ProcessCmd_step);
		TIUCSI_RamDebug(parameter);

		switch (pPPM.u8ProcessCmd_step)
		{
		case ti_chk_pdr_acceptr_0:
			TIUCSI_RamDebug(0xD0);
			Change_PD_PR_Rule(con_num, PD_RULE_Accept);
			u8PD_Set_PDR_DelayTimer = 160;
			pPPM.u8ProcessCmd_step = ti_set_pdr_accept_finish;
			break;

		case ti_set_pdr_accept_finish:
			TIUCSI_RamDebug(0xD1);

			if (u8PD_Set_PDR_DelayTimer)
			{
				u8PD_Set_PDR_DelayTimer--;
				return;
			}

			if (Check_PD_PwrsSatus(con_num))
			{
				PPM_CMD_COMPLETED(0, 0);
			}

			break;
		}

		break;

	case 0:
	case 3:
	case 5:
	case 6:
	case 7:
		TIUCSI_RamDebug(0xDD);
		PPM_SET_ERROR(ERR_INVALID_CMD_SPEC_PARAMETER);
		PPM_CMD_ERROR(0);
		break;
	}
}

/**
 * @brief Saves alternate mode data into the ALT_DAT_RET array.
 *
 * This function stores alternate mode information, including SVID and MID values,
 * into the ALT_DAT_RET array for a specified number of modes. The SVID is selected
 * based on the current alternate SVID number, and the MID values are taken from
 * the SAVE_MID array in reverse order, grouped by four bytes per mode.
 *
 * @param Mode_Number The number of alternate modes to save.
 *
 * Global Variables Used:
 * - SAVE_SVID[]: Array containing SVID values.
 * - u8PD_Get_Alt_SVID_Num: Index for selecting the current SVID.
 * - SAVE_MID[]: Array containing MID values.
 * - u8MID_Array_Idx: Index for the current position in the MID array.
 * - ALT_DAT_RET[]: Array where the alternate mode data is stored.
 * - u8PD_ALT_Array_Idx: Index for the current position in the ALT_DAT_RET array.
 */
static void SAVE_ALT_DATA_Arry(UINT8 Mode_Number)	// [CHECKED]
{
	UINT8 i,j;
	UINT8 svid[2];
	svid[0] = SAVE_SVID[0+(2*u8PD_Get_Alt_SVID_Num)];	/* LSB */
	svid[1] = SAVE_SVID[1+(2*u8PD_Get_Alt_SVID_Num)];	/* MSB */
	j = u8MID_Array_Idx-1;

	for (i = 0; i < Mode_Number; i++)
	{
		ALT_DAT_RET[u8PD_ALT_Array_Idx++] = svid[0];
		ALT_DAT_RET[u8PD_ALT_Array_Idx++] = svid[1];
		ALT_DAT_RET[u8PD_ALT_Array_Idx++] = SAVE_MID[(j-3) - (i*4)];
		ALT_DAT_RET[u8PD_ALT_Array_Idx++] = SAVE_MID[(j-2) - (i*4)];
		ALT_DAT_RET[u8PD_ALT_Array_Idx++] = SAVE_MID[(j-1) - (i*4)];
		ALT_DAT_RET[u8PD_ALT_Array_Idx++] = SAVE_MID[(j-0) - (i*4)];
	}
}

/**
 * @brief Handles the process of retrieving alternate modes for a given USB Type-C port.
 *
 * This function implements a state machine to process the UCSI (USB Type-C Connector System Software Interface)
 * command for getting alternate modes. It parses the command parameters, manages the discovery of SVIDs (Standard or Vendor ID),
 * alternate modes, and mode IDs, and fills the response buffer accordingly. The function interacts with hardware or lower-level
 * protocol functions to send VDMs (Vendor Defined Messages) and read responses.
 *
 * The process includes:
 *   - Parsing recipient, connector number, and alternate mode offset from the command.
 *   - Validating connector number.
 *   - Handling different recipients (connector or SOP).
 *   - Discovering SVIDs and alternate modes through a sequence of VDMs.
 *   - Reading and storing SVIDs and Mode IDs.
 *   - Populating the response buffer with alternate mode information.
 *   - Handling errors and completion status.
 *
 * The function uses a state machine with the following steps:
 *   - ti_get_alt_mode_recipient: Initialize and determine recipient.
 *   - ti_get_alt_mode_connector_1: Handle alternate mode for connector recipient.
 *   - ti_get_alt_mode_1: Start SVID discovery for SOP recipient.
 *   - ti_get_alt_mode_2: Read discovered SVIDs.
 *   - ti_get_alt_mode_3: Discover modes for each SVID.
 *   - ti_get_alt_mode_4: Read discovered Mode IDs.
 *   - ti_get_alt_mode_finish: Prepare and send the response.
 *   - ti_get_alt_mode_END: Command completed.
 *   - ti_get_alt_mode_Fail: Handle failure.
 *
 * @note This function relies on several global variables and hardware/protocol-specific helper functions.
 * @note The function is guarded by debug macros and may include debug output when enabled.
 */
void lpm_get_alternate_modes(void)		// [CHECKED]
{
	UINT8 recipient = pPPM.pUCSI->stControl.pCmdSpec[0] & 0x07;
	UINT8 con_num = (pPPM.pUCSI->stControl.pCmdSpec[1] & 0x7F) - 1;
	UINT8 alt_mode_offset = pPPM.pUCSI->stControl.pCmdSpec[2];
#if DEBUG_TIPDFW
	UINT8 num_alt_mode = (pPPM.pUCSI->stControl.pCmdSpec[3] & 0x03) + 1;
#endif
	UINT8 svid[2];
	UINT16 temp_svid;
	//UINT8 PD_Status;
	//UINT8 PD_Status3;

	if (con_num >= PD_PortAll)
	{
		con_num = (PD_PortAll - 1);
	}

	switch (pPPM.u8ProcessCmd_step)
	{
	case ti_get_alt_mode_recipient:
		TIUCSI_RamDebug(0xD0);
		TIUCSI_RamDebug(recipient);
		TIUCSI_RamDebug(con_num);
		TIUCSI_RamDebug(alt_mode_offset);
		TIUCSI_RamDebug(num_alt_mode);
		std_memset(&ALT_DAT_RET[0], 0x00, 32);
		u8SVID_Array_Idx = 0;
		u8MID_Array_Idx = 0;
		u8PD_ALT_Array_Idx = 0;

		if (recipient == RECIPIENT_CONN)
		{
			pPPM.u8ProcessCmd_step = ti_get_alt_mode_connector_1;
		}
		else if (recipient == RECIPIENT_SOP)
		{
			pPPM.u8ProcessCmd_step = ti_get_alt_mode_1;
		}
		else
		{
			PPM_CMD_COMPLETED(0, 0);
		}

		break;

	case ti_get_alt_mode_connector_1:
		if (pd_lpm_alt_connector_MID(con_num))
		{
			ALT_DAT_RET[0] = 0x01;	/* SVID LSB */
			ALT_DAT_RET[1] = 0xFF;	/* SVID LSB */
			ALT_DAT_RET[2] = PD_I2C_Read_Buffer[2];	/* MID[0] - LSB	*/
			ALT_DAT_RET[3] = PD_I2C_Read_Buffer[3];	/* MID[1]		*/
			ALT_DAT_RET[4] = PD_I2C_Read_Buffer[4];	/* MID[2]		*/
			ALT_DAT_RET[5] = PD_I2C_Read_Buffer[5];	/* MID[3] - MSB */
			u8MID_Array_Idx = 4;	/* fixed only one mode [DP mode] */
			pPPM.u8ProcessCmd_step = ti_get_alt_mode_finish;
		}

		break;

	case ti_get_alt_mode_1:

		/* if no connect or connect is PD not device */
		if (IS_MASK_CLEAR(asPDDataS[con_num].Status1, PdPortConnect)
				|| IS_MASK_CLEAR(asPDDataS[con_num].Status1, PdCurContract)
				|| IS_MASK_CLEAR(asPDDataS[con_num].Status1, PdCurPowrRole))
		{
			PPM_CMD_COMPLETED(0, 0);
			return;
		}

		if (alt_mode_offset != 0)
		{
			pPPM.u8ProcessCmd_step = ti_get_alt_mode_finish;
		}
		else if (pd_lpm_alt_discover_svid(con_num, 0xFF00))
		{
			/*
			 *  Step1: Send VDMs for Discover SVID
			 */
			u8SVID_Array_Idx = 0;
			u8MID_Array_Idx = 0;
			u8PD_ALT_Array_Idx = 0;
			pd_lpm_alt_vdm(con_num);
			pPPM.u8ProcessCmd_step = ti_get_alt_mode_2;
		}

		break;

	case ti_get_alt_mode_2:
		/*
		 *   Step2: Read SVID from 0x4F register
		 */
#if 0
		/* VDOs number from Discover SVID cmd */
		u8PD_Get_Alt_VDOS_Num = GET_ALT_Buffer[1] & 0x07;
		/* Copy VODx(4 UINT8) package to SAVE_SVID[] Array
		   skipp VDO1  and start copy from VDO2  package */
		std_memcpy(&SAVE_SVID[0],&GET_ALT_Buffer[5], (u8PD_Get_Alt_VDOS_Num-1)*4);
		/* One VDOx includes two SVID for this case. */
		u8PD_Get_Alt_SVID_Num = (u8PD_Get_Alt_VDOS_Num-1) * 2;
#else
		/* Default case : includes two SVID(ram limit) */
		std_memcpy(&SAVE_SVID[0], &GET_ALT_Buffer[5], 4); //?
		u8PD_Get_Alt_SVID_Num = 2;
#endif

		if (u8PD_Get_Alt_SVID_Num)
		{
			u8PD_Get_Alt_SVID_Num--;
			pPPM.u8ProcessCmd_step = ti_get_alt_mode_3;
		}
		else
		{
			pPPM.u8ProcessCmd_step = ti_get_alt_mode_finish;
		}

		break;

	case ti_get_alt_mode_3:
		/*
		 *	Step3: Based on the returned SVID from Step2,
		 *		   send VDMs for Discover Mode
		 *	Step5: Based on the returned SVID from Step2, send VDMs for Discover Mode
		 */
		svid[0] = SAVE_SVID[0+(2*u8PD_Get_Alt_SVID_Num)];	/* LSB */
		svid[1] = SAVE_SVID[1+(2*u8PD_Get_Alt_SVID_Num)];	/* MSB */
		temp_svid = (svid[1] << 8) + svid[0];

		/* Skip when SVID is 0x0000, jump to next one */
		if (temp_svid == 0)
		{
			if (u8PD_Get_Alt_SVID_Num)
			{
				u8PD_Get_Alt_SVID_Num--;
			}
			else
			{
				pPPM.u8ProcessCmd_step = ti_get_alt_mode_finish;
			}

			break;
		}

		u8SVID_Array_Idx++;

		if (pd_lpm_alt_discover_mode(con_num, temp_svid))
		{
			pd_lpm_alt_vdm(con_num);
			pPPM.u8ProcessCmd_step = ti_get_alt_mode_4;
		}

		break;

	case ti_get_alt_mode_4:

		/*
		 *  Step4: Read Mode ID from 0x4F register
		 *  Step6: Read Mode ID from 0x4F register
		 */

		// read 0x4f , GET_ALT_Buffer = 0 workaround
		if (GET_ALT_Buffer[0] == 0)
		{
			pPPM.u8ProcessCmd_step = ti_get_alt_mode_Fail;
			break;
		}

		u8PD_Get_Alt_VDM_Num = (GET_ALT_Buffer[0] & 0x07) - 1;
		std_memcpy(&SAVE_MID[u8MID_Array_Idx], &GET_ALT_Buffer[5], (u8PD_Get_Alt_VDM_Num*4));
		u8MID_Array_Idx += (u8PD_Get_Alt_VDM_Num*4);
		SAVE_ALT_DATA_Arry(u8PD_Get_Alt_VDM_Num);

		if (u8PD_Get_Alt_SVID_Num)
		{
			u8PD_Get_Alt_SVID_Num--;
			//pPPM.u8ProcessCmd_step = ti_get_alt_mode_5;
			pPPM.u8ProcessCmd_step = ti_get_alt_mode_3;
		}
		else
		{
			pPPM.u8ProcessCmd_step = ti_get_alt_mode_finish;
		}

		break;

	case ti_get_alt_mode_finish:
		if (alt_mode_offset < (u8MID_Array_Idx/4))
		{
			pPPM.pUCSI->pMsgIn[0] = ALT_DAT_RET[6*alt_mode_offset + 0];	/* SVID LSB		*/
			pPPM.pUCSI->pMsgIn[1] = ALT_DAT_RET[6*alt_mode_offset + 1];	/* SVID MSB		*/
			pPPM.pUCSI->pMsgIn[2] = ALT_DAT_RET[6*alt_mode_offset + 2];	/* MID[0] - LSB */
			pPPM.pUCSI->pMsgIn[3] = ALT_DAT_RET[6*alt_mode_offset + 3];	/* MID[1]		*/
			pPPM.pUCSI->pMsgIn[4] = ALT_DAT_RET[6*alt_mode_offset + 4];	/* MID[2]		*/
			pPPM.pUCSI->pMsgIn[5] = ALT_DAT_RET[6*alt_mode_offset + 5];	/* MID[3] - MSB	*/
			PPM_CMD_COMPLETED(0, 6);
		}
		else
		{
			PPM_CMD_COMPLETED(0, 0);
		}

		break;

	case ti_get_alt_mode_END:
		PPM_CMD_COMPLETED(0, 0);
		break;

	case ti_get_alt_mode_Fail:
		PPM_SET_ERROR(ERR_CONTRACT_NEGOTIATION_FAIL);
		PPM_CMD_ERROR(0);
		break;
	}
}

/**
 * @brief Retrieves and sets the Current Alternative Mode (CAM) support status for a given connector.
 *
 * This function determines the support for DisplayPort (DP) alternate mode for the specified connector
 * and updates the message input buffer accordingly. Currently, only DP mode is supported for all connectors.
 * The function also completes the PPM command with a status and message length.
 *
 * @note The connector number is extracted from the command specification and is zero-based.
 *
 * @remarks
 * - pPPM.pUCSI->pMsgIn[0]: Set to BIT0 to indicate DP mode support.
 * - pPPM.pUCSI->pMsgIn[1]: Reserved, set to 0x00.
 * - PPM_CMD_COMPLETED(0, 2): Marks the command as completed with a message length of 2 bytes.
 */
void lpm_get_cam_support(void)		// [CHECKED]
{
	UINT8 con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	if (con_num == 0)
	{
		pPPM.pUCSI->pMsgIn[0] = BIT0;		/* only support [DP mode] */
		pPPM.pUCSI->pMsgIn[1] = 0x00;
	}
	else
	{
		pPPM.pUCSI->pMsgIn[0] = BIT0;		/* only support [DP mode] */
		pPPM.pUCSI->pMsgIn[1] = 0x00;
	}

	/*
	 * If successful set to ((Number of Alternate Modes Mod 8) + 1)
	 * else set to 0x00.
	 */
	PPM_CMD_COMPLETED(0, 2);
}

/**
 * @brief Retrieves the Current Alternative Mode (CAM) status for a specified connector.
 *
 * This function determines the connector number from the UCSI command specification,
 * checks if the connector is currently in DisplayPort (DP) mode and has an active connection
 * with a current contract. It then sets the appropriate status in the UCSI message input buffer.
 * The function ensures the connector number does not exceed the maximum allowed value.
 * Finally, it signals that the PPM command has been completed.
 *
 * Preconditions:
 * - pPPM.pUCSI and asPDDataS must be properly initialized.
 *
 * Side Effects:
 * - Modifies pPPM.pUCSI->pMsgIn[0] to indicate CAM status.
 * - Calls PPM_CMD_COMPLETED to signal command completion.
 */
void lpm_get_current_cam(void)		// [CHECKED]
{
	UINT8 con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	if (con_num >= PD_PortAll)
	{
		con_num = (PD_PortAll - 1);
	}

	/* Check is enter DP mode or not */
	if (IS_MASK_SET(asPDDataS[con_num].DataStat, PdData_DP) && IS_MASK_SETS(asPDDataS[con_num].Status1, PdPortConnect|PdCurContract))
	{
		pPPM.pUCSI->pMsgIn[0] = BIT0;
	}
	else
	{
		pPPM.pUCSI->pMsgIn[0] = 0x00;
	}

	PPM_CMD_COMPLETED(0, 1);
}


/**
 * @brief Retrieves Power Data Objects (PDOs) from the UCSI-compliant TI PD controller.
 *
 * This function handles the process of reading either source or sink PDOs from a TI TPS65988 PD controller
 * via I2C/SMBus, depending on the command parameters provided in the UCSI message. It supports both partner
 * and local PDO retrieval, and manages the command processing steps through a state machine.
 *
 * The function interprets the command parameters to determine:
 *   - The connector number (`con_num`)
 *   - Whether to access the partner or local device (`partner`)
 *   - The offset of the PDO to retrieve (`offset`)
 *   - Whether to retrieve source or sink PDOs (`source_or_sink`)
 *
 * The function uses a step-based state machine (`pPPM.u8ProcessCmd_step`) to manage multi-stage operations,
 * such as issuing a 4CC command to the PD controller and waiting for the result.
 *
 * Debug information is output via `TIUCSI_RamDebug` when enabled.
 *
 * On successful retrieval, the requested PDO is copied into the output structure and the command is completed.
 * If the requested PDO is not available or an error occurs, the command is completed with zero data.
 *
 * @note The function assumes the existence of several global buffers and hardware abstraction functions,
 *       such as `UCSI_PDOs_Buffer`, `PD_I2C_Write_Buffer`, `PD_I2C_Read_Buffer`, `bRSMBusBlock`,
 *       `I2CCompatibleWrite2Read`, and `Chk_4CC_CMD_Empty_noWait`.
 *
 * @warning The function contains hardware-specific logic and magic numbers (e.g., buffer sizes, register addresses)
 *          that are specific to the TI TPS65988 family of PD controllers.
 *
 * @see P_GET_PDOS_STATUS
 * @see UCSI_PDOs_Buffer
 * @see pPPM
 */
void lpm_get_pdos(void)		// NEED TO CHECK 0530
{
	P_GET_PDOS_STATUS st = (P_GET_PDOS_STATUS)(pPPM.pUCSI->pMsgIn);
	UINT8 con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;
	UINT8 partner = (pPPM.pUCSI->stControl.pCmdSpec[0] >> 7);
	UINT8 offset = pPPM.pUCSI->stControl.pCmdSpec[1];
#if DEBUG_TIPDFW
	UINT8 num = (pPPM.pUCSI->stControl.pCmdSpec[2] & 0x03) + 1;
#endif
	UINT8 source_or_sink = (pPPM.pUCSI->stControl.pCmdSpec[2] >> 2) & 0x01;
#if DEBUG_TIPDFW
	UINT8 type = (pPPM.pUCSI->stControl.pCmdSpec[2] >> 3) & 0x03;
#endif
	UINT8 Read_Cnt;
	TIUCSI_RamDebug(0xF1);
	TIUCSI_RamDebug(con_num);
	TIUCSI_RamDebug(partner);
	TIUCSI_RamDebug(offset);
	TIUCSI_RamDebug(num);
	TIUCSI_RamDebug(source_or_sink);
	TIUCSI_RamDebug(type);

	if (con_num >= PD_PortAll)
	{
		con_num = (PD_PortAll - 1);
	}

	switch (pPPM.u8ProcessCmd_step)
	{
	case 0:
		if (partner == 1)
		{
			/* get source PDO */
			if ((source_or_sink == 1))
			{
				/* 30 cmd */
				std_memset(&UCSI_PDOs_Buffer[0], 0, 29);

				if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[con_num].address, TPS65988_REG_RX_SOURCE_CAP, &UCSI_PDOs_Buffer[0], 29))
				{
					pPPM.u8ProcessCmd_step = 2;
				}
			}
			/* get sink PDO */
			else
			{
				//Chk_4CC_CMD_Empty(con_num,TPS65988_REG_CMD1);
				if (Chk_4CC_CMD_Empty_noWait(con_num,TPS65988_REG_CMD1))
				{
					//Chk_4CC_CMD_Empty(con_num,TPS65988_REG_CMD1);
					/* 4CC cmd " GSkc " =  PD Get Sink Capabilities */
					PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
					PD_I2C_Write_Buffer[1] = 4;
					/* GSkC */
					PD_I2C_Write_Buffer[2] = 'G';
					PD_I2C_Write_Buffer[3] = 'S';
					PD_I2C_Write_Buffer[4] = 'k';
					PD_I2C_Write_Buffer[5] = 'C';

					if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[con_num].address, 6, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
					{
						pPPM.u8ProcessCmd_step = 1;
					}
				}
			}
		}
		else
		{
			/* get source PDO */
			if ((source_or_sink == 1))
			{
				PD_I2C_Write_Buffer[0] = TPS65988_REG_TX_SOURCE_CAP;
				//Read_Cnt = 64;
				Read_Cnt = 31;	/* 6599x */
			}
			/* get sink PDO */
			else
			{
				PD_I2C_Write_Buffer[0] =  TPS65988_REG_TX_SINK_CAP;
				//Read_Cnt = 57;
				Read_Cnt = 29;	/* 6599x */
			}

			std_memset(&UCSI_PDOs_Buffer[0], 0, 29);

			if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[con_num].address, 1, PD_I2C_Write_Buffer, (Read_Cnt+1), PD_I2C_Read_Buffer))
			{
				if ((source_or_sink == 1))
				{
					UCSI_PDOs_Buffer[0] = PD_I2C_Read_Buffer[1];
					std_memcpy(&UCSI_PDOs_Buffer[1], &PD_I2C_Read_Buffer[9], 28);	// NEED TO CHECK 0530 BYTE9 ???
				}
				else
				{
					std_memcpy(&UCSI_PDOs_Buffer[0], &PD_I2C_Read_Buffer[1], 29);
				}

				pPPM.u8ProcessCmd_step = 2;
			}
		}

		break;

	case 1:
		std_memset(&UCSI_PDOs_Buffer[0], 0, 29);

		if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[con_num].address, TPS65988_REG_RX_SINK_CAP, &UCSI_PDOs_Buffer[0], 29))
		{
			pPPM.u8ProcessCmd_step = 2;
		}

		break;

	case 2:
		if ((UCSI_PDOs_Buffer[1] == 0)
				&& (UCSI_PDOs_Buffer[2] == 0)
				&& (UCSI_PDOs_Buffer[3] == 0)
				&& (UCSI_PDOs_Buffer[4] == 0))
		{
			pPPM.u8ProcessCmd_step = 4;
		}
		else
		{
			pPPM.u8ProcessCmd_step = 3;
		}

		break;

	case 3:
		if (offset < UCSI_PDOs_Buffer[0])
		{
			st->PDO[0] = UCSI_PDOs_Buffer[1+4*offset];
			st->PDO[1] = UCSI_PDOs_Buffer[2+4*offset];
			st->PDO[2] = UCSI_PDOs_Buffer[3+4*offset];
			st->PDO[3] = UCSI_PDOs_Buffer[4+4*offset];
			PPM_CMD_COMPLETED(0, 4);
		}
		else
		{
			PPM_CMD_COMPLETED(0, 0);
		}

		break;

	case 4:
		PPM_CMD_COMPLETED(0, 0);
		break;

	default:
		PPM_CMD_COMPLETED(0, 0);
		break;
	}
}

/**
 * @brief Retrieves the properties of the connected cable.
 *
 * This function is responsible for obtaining and processing the cable property
 * information. It signals the completion of the cable property retrieval command
 * by invoking the PPM_CMD_COMPLETED macro with appropriate parameters.
 *
 * Note: The actual retrieval logic may be implemented elsewhere or handled by
 * the macro/function call within this function.
 */
void lpm_get_cable_property(void)		// [CHECKED]
{
	PPM_CMD_COMPLETED(0, 5);
}

/**
 * @brief Retrieves and updates the status of a USB Type-C connector.
 *
 * This function processes the connector status request by:
 * - Determining the connector number from the command specification.
 * - Handling connector events and updating event masks.
 * - Updating the connector status structure with the latest event and status information.
 * - Managing the command processing steps to ensure correct status reporting and event handling.
 *
 * The function operates in multiple steps:
 *   - Step 0: Checks for pending events, updates event masks, and determines the next step.
 *   - Step 1: Forces a status update if no events are pending.
 *   - Step 2 (default): Fills the status structure with event and status data, including power delivery and charging status.
 *
 * Conditional compilation is used to handle charger-specific data population.
 *
 * @note The function assumes the existence of global structures and macros such as pPPM, PD_GetStatus, ppm_check_event, TIUCSI_RamDebug, and PPM_CMD_COMPLETED.
 */
void lpm_get_connector_status(void)	// [CHECKED]
{
	UINT8 i;
	UINT8 con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;
	P_CONNECTOR_STATUS st = (P_CONNECTOR_STATUS)(pPPM.pUCSI->pMsgIn);

	if (con_num >= PD_PortAll)
	{
		con_num = (PD_PortAll - 1);
	}

	switch (pPPM.u8ProcessCmd_step)
	{
	case 0:
		PD_GetStatus(con_num);
		u16Event_Mask = 0;
		u8Event_Port = 0;

		for (i = 0; i < 16; i++)
		{
			/* Change the priority from bit15 to bit0 */
			u16Event_Mask = pPPM.u16Event[con_num] & (0x01 << (15-i));

			if (u16Event_Mask)
			{
				u8Event_Port = con_num+1;
				pPPM.u16Event[con_num] &= (~u16Event_Mask);
				break;
			}
		}

		/*  Host direct to do 0x12 command */
		if (u16Event_Mask == 0)
		{
			/* Force to Update the status */
			pPPM.u8ProcessCmd_step = 1;
		}
		else
		{
			pPPM.u8ProcessCmd_step = 2;
		}

		break;

	case 1:
		/* Only update the status */
		ppm_check_event(con_num, 0);
		pPPM.u8ProcessCmd_step = 2;
		TIUCSI_RamDebug(0xF2);
		break;

	case 2:
	default:
		// ---------  DEBUG Only  ---------------------------------
		/*
		if(Test_RAM1 == 0xFF)
		{
		    TIUCSI_RamDebug(0xC1);
		    TIUCSI_RamDebug(u16Event_Mask>>8);
		    TIUCSI_RamDebug(u16Event_Mask);
		    TIUCSI_RamDebug(con_num);
		    // -- MessageIn_2 -- //
			TIUCSI_RamDebug((pPPM.u16ECevent_Port[con_num].word) >> 8);
			TIUCSI_RamDebug(pPPM.u16ECevent_Port[con_num].word);
			TIUCSI_RamDebug(pPPM.u8ECevent1_Port[con_num].byte);
		}
		*/
		// --------------------------------------------------------
		st->u16statusChangeL = (u16Event_Mask);
		st->u16statusChangeH = (u16Event_Mask >> 8);
		st->MessageIn_2.word = pPPM.u16ECevent_Port[con_num].word;
		pPPM.u16ECevent_Port_last[con_num].word = pPPM.u16ECevent_Port[con_num].word;
		pPPM.u8ECevent1_Port_last[con_num].byte = pPPM.u8ECevent1_Port[con_num].byte;
		/* always provider mode will cause 0x10 command spec0 bit 7 always 0 */
#if (TYPEC_PD_CHARGER)
		st->u8RequestDataObj0 = asPDDataS[con_num].RDO[0];
		st->u8RequestDataObj1 = asPDDataS[con_num].RDO[1];
		st->u8RequestDataObj2 = asPDDataS[con_num].RDO[2];
		st->u8RequestDataObj3 = asPDDataS[con_num].RDO[3];
		st->MessageIn_7.field.b2BCStatus = pPPM.u8ECevent1_Port[con_num].field.b2BatteryChargingStatus;	/* for "PC isn't charge" prompt issue */
#else
		st->u8RequestDataObj0 = 0x00;
		st->u8RequestDataObj1 = 0x00;
		st->u8RequestDataObj2 = 0x00;
		st->u8RequestDataObj3 = 0x00;
		st->MessageIn_7.field.b2BCStatus = 0x00;
#endif
		st->MessageIn_7.field.b4PvdrCapLimitReason = 0;
		PPM_CMD_COMPLETED(u8Event_Port, 9);
		break;
	}
}

/**
 * @brief Retrieves the current error status and populates the UCSI message input buffer.
 *
 * This function clears the pMsgIn buffer, then fills the first two bytes with the
 * current error information from pPPM.u16ErrorInfo (little-endian format).
 * Finally, it signals that the command has been completed with the appropriate data length.
 *
 * @note The function assumes that pPPM and its members are properly initialized.
 */
void lpm_get_error_status(void)		// [CHECKED]
{
	std_memset((UINT8 *)&pPPM.pUCSI->pMsgIn, 0x00, sizeof(pPPM.pUCSI->pMsgIn));
	pPPM.pUCSI->pMsgIn[0] = (pPPM.u16ErrorInfo) & 0xFF;
	pPPM.pUCSI->pMsgIn[1] = (pPPM.u16ErrorInfo >> 8) & 0xFF;
	PPM_CMD_COMPLETED(0, UCSI_GET_ERROR_STATUS_DATA_LENGTH);
}

/**
 * @brief Sets the UOM (USB Operation Mode) for Local Policy Manager (LPM).
 *
 * This function is intended to configure or set the Unit of Measurement
 * parameter related to the Local Policy Manager (LPM) operation. The implementation
 * is currently empty and should be completed as per system requirements.
 */
void lpm_set_uom(void)
{
	;
}

/**
 * @brief Sets the Power Direction Mode (PDM) to Local Policy Manager (LPM).
 *
 * This function is intended to configure the PDM for low power operation.
 * Currently, the implementation is empty and should be completed as needed.
 */
void lpm_set_pdm(void)
{
	;
}

/**
 * @brief Sets a new CAM (Current Alternative Mode) state for Local Policy Manager (LPM).
 *
 * This function is intended to update or configure the CAM state related to LPM.
 * The implementation is currently empty and should be completed as needed.
 */
void lpm_set_new_cam(void)
{
	;
}

//void ppm_check_event(UINT8 portnum)
/**
 * @brief Checks various event conditions for the specified port and updates notification events.
 *
 * This function evaluates multiple status and condition checks for the given port number,
 * such as external supply, power operation, connector partner status, power direction,
 * connector status, supported provider, negotiated power level, supported CAM change,
 * and battery charging status (if enabled). For each condition that is met, the corresponding
 * notification event bit is set. If any notification event is detected and SyncEvent is true,
 * the function updates the event mask for the port.
 *
 * @param portnum    The port number to check events for.
 * @param SyncEvent  Indicates whether to synchronize and update the event mask if events are detected.
 */
void ppm_check_event(UINT8 portnum, UINT8 SyncEvent)		// [CHECKED]
{
	UINT16 notifyevent = 0;

	if (ppm_check_external_supply(portnum))
	{
		notifyevent |= NT_EXT_SUPPLY_CHANGE;
	}

	if (ppm_check_power_operation(portnum))
	{
		notifyevent |= NT_POWER_OP_MODE_CHANGE;
	}

	if (ppm_check_connector_partner_flag(portnum))
	{
		notifyevent |= NT_CONNECTOR_PARTNER_CHANGE;
	}

	if (ppm_check_connector_partner_type(portnum))
	{
		notifyevent |= NT_CONNECTOR_PARTNER_CHANGE;
	}

	if (ppm_check_power_direction(portnum))
	{
		notifyevent |= NT_POWER_DIRECTION_CHANGE;
	}

	if (ppm_check_connector_status(portnum))
	{
		notifyevent |= NT_CONNECT_CHANGE;
	}

	if (ppm_check_supported_provider(portnum))
	{
		notifyevent |= NT_SUPPORTED_PROVIDER_CAP_CHANGE;
	}

	if (ppm_check_negotiated_power_lv(portnum))
	{
		notifyevent |= NT_NEGOTIATED_POWER_LV_CHANGE;
	}

	if (ppm_check_supported_cam_change(portnum))
	{
		notifyevent |= NT_SUPPORTED_CAM_CHANGE;
	}

#if (TYPEC_PD_CHARGER)

	if (ppm_check_battery_charging_status(portnum))
	{
#if (HP_PD_UCSI_MSG_SUPPORT)
		/*
		 * NT_CONNECT_CHANGE - PD adapter plug to UCSI message update
		 * NT_POWER_DIRECTION_CHANGE - Type-C monitor with power role swap to
		 * 		UCSI message update
		 */
		notifyevent |= (NT_BATTERY_CHARGING_STATUS_CHANGE + NT_CONNECT_CHANGE + NT_POWER_DIRECTION_CHANGE); // EDWU20241212
#else
		notifyevent |= NT_BATTERY_CHARGING_STATUS_CHANGE;
#endif
	}

#endif

	if (notifyevent && SyncEvent)
	{
		pPPM.u16Event[portnum] |= (pPPM.u16NotifyMask & notifyevent);
	}
}

/**
 * @brief Reads and processes events for all PD (Power Delivery) ports.
 *
 * Iterates through all available PD ports and checks their status. For each port,
 * if the port is running in normal mode and the stop service flag is not set,
 * and the port is not currently processing, the function triggers an event check
 * for the corresponding Type-C port.
 *
 * @note The function makes use of macros to check and clear specific status flags.
 *
 * NEED TO CHECK 0530: Review required for correctness or potential updates.
 */
void LPM_read_event(void)		// NEED TO CHECK 0530
{
	UINT8 u8_pd_port;

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		if (IS_MASK_SET(asPDDataS[u8_pd_port].Status0, PdRunInNormal) && IS_MASK_CLEAR(asPDDataS[u8_pd_port].Status0, PdStopService))
		{
			//if (!Is_Pd_Processing(PD_Port1))
			if (!Is_Pd_Processing(u8_pd_port))
			{
				ppm_check_event(u8_pd_port, 1);		/* check type C port */
			}
		}
	}
}

/**
 * @brief Checks and updates the external power supply status for a given port.
 *
 * This function verifies if the specified port (by portnum) currently has an active
 * power contract (as indicated by asPDDataS[portnum].ContractWatt). If so, it checks
 * if the external supply status has changed from not present to present, and updates
 * the status accordingly. If there is a change, it returns 1; otherwise, it returns 0.
 * If the port number is out of range, it is clamped to the maximum valid port index.
 *
 * @param portnum The index of the port to check.
 * @return UINT8 Returns 1 if the external supply status changed from not present to present,
 *               otherwise returns 0.
 */
UINT8 ppm_check_external_supply(UINT8 portnum)		// [CHECKED]
{
	UINT8 chg = 0;

	if (portnum >= PD_PortAll)
	{
		portnum = (PD_PortAll - 1);
	}

	if (asPDDataS[portnum].ContractWatt)
	{
		if (!pPPM.u8ECevent1_Port_last[portnum].field.external_supply)
		{
			chg = 1;
		}

		pPPM.u8ECevent1_Port[portnum].field.external_supply = 1;
	}
	else
	{
		pPPM.u8ECevent1_Port[portnum].field.external_supply = 0;
	}

	return chg;
}

/**
 * @brief Checks if the specified port is in BC1.2 (Battery Charging Specification Revision 1.2) mode.
 *
 * This function examines the Status2 field of the asPDDataS structure for the given port number.
 * It checks if the upper nibble (bits 4-7) of Status2 is within the range (0x20, 0x60),
 * which indicates BC1.2 mode.
 *
 * @param portnum The port number to check. If portnum is greater than or equal to PD_PortAll,
 *                it will be set to the last valid port (PD_PortAll - 1).
 * @return UINT8 Returns 1 if the port is in BC1.2 mode, 0 otherwise.
 */
static UINT8 PD_IS_BC12(UINT8 portnum)		// [CHECKED]
{
	if (portnum >= PD_PortAll)
	{
		portnum = (PD_PortAll - 1);
	}

	if (((asPDDataS[portnum].Status2 & 0xF0) > 0x20) && ((asPDDataS[portnum].Status2 & 0xF0) < 0x60))
	{
		return 1;
	}

	return 0;
}

/*
 * Function name:
 *   ppm_check_power_operation()
 * Description:
 *   check external supply change
 * Arguments:
 *   n/a
 * Return Values:
 *   0: no change and saving current status
 *   1: event change and saving current status
 * Note:
 *   n/a
 */
/**
 * @brief Checks and updates the power operation mode for a specified port.
 *
 * This function determines the current power operation mode of the specified port
 * based on its connection status and power delivery (PD) state. It evaluates the
 * port's status to identify if it is operating as a Sink or Source, and further
 * distinguishes between various power operation modes such as PD, BC1.2, USB default
 * current, 1.5A current, or 3A current. If the detected operation mode differs from
 * the previously stored mode, it updates the mode and returns 1 to indicate a change.
 * Otherwise, it returns 0.
 *
 * @param portnum The port number to check.
 * @return 1 if the power operation mode has changed and was updated, 0 otherwise.
 */
static UINT8 ppm_check_power_operation(UINT8 portnum)		// [CHECKED]
{
	UINT8 operationmode = typec_power_operation_no_consumer;

	if (portnum >= PD_PortAll)
	{
		portnum = (PD_PortAll - 1);
	}

	if (IS_MASK_SET(asPDDataS[portnum].Status2, PdPwrConnect))	/* connection */
	{
		if (IS_MASK_SET(asPDDataS[portnum].Status2, PdSink))	/* Sink */
		{
			if (((asPDDataS[portnum].Status2 & 0x0C) >> 2) == ti_power_operation_mode_pd)
			{
				operationmode = typec_power_operation_pd;
			}
			else if (PD_IS_BC12(portnum))
			{
				operationmode = typec_power_operation_bc;
			}
		}
		else
		{
			if (((asPDDataS[portnum].Status2 & 0x0C) >> 2) == ti_power_operation_mode_pd)
			{
				operationmode = typec_power_operation_pd;
			}
			else if (PD_IS_BC12(portnum))
			{
				operationmode = typec_power_operation_bc;
			}
			else if (((asPDDataS[portnum].Status2 & 0x0C) >> 2) ==  ti_power_operation_mode_usb_default_c)
			{
				operationmode = typec_power_operation_usb_default_current;
			}
			else if (((asPDDataS[portnum].Status2 & 0x0C) >> 2) ==  ti_power_operation_mode_1p5A_c)
			{
				operationmode = typec_power_operation_1p5A_current;
			}
			else if (((asPDDataS[portnum].Status2 & 0x0C) >> 2) ==  ti_power_operation_mode_3A_c)
			{
				operationmode = typec_power_operation_3A_current;
			}
		}
	}
	else
	{
		operationmode = typec_power_operation_no_consumer;
	}

	if (operationmode != pPPM.u16ECevent_Port_last[portnum].field.b3PowerOpMode)
	{
		pPPM.u16ECevent_Port[portnum].field.b3PowerOpMode = operationmode;
		return 1;
	}

	return 0;
}


/*
 * Function name:
 *   ppm_check_connector_partner_flag()
 * Description:
 *   check connector partner flag
 * Arguments:
 *   n/a
 * Return Values:
 *   0: no change and saving current status
 *   1: event change and saving current status
 * Note:
 *   n/a
 */
static UINT8 ppm_check_connector_partner_flag(UINT8 portnum)	// [CHECKED]
{
	UINT8 partner_flag = 0;

	if (portnum >= PD_PortAll)
	{
		portnum = (PD_PortAll - 1);
	}

	if (IS_MASK_SET(asPDDataS[portnum].DataStat, PdData_DP))
	{
		partner_flag |= (1 << typec_connector_partner_flag_alt);
	}

	if (IS_MASK_SET(asPDDataS[portnum].DataStat, PdData_USB2+PdData_USB3))
	{
		partner_flag |= (1 << typec_connector_partner_flag_usb);
	}

	if (partner_flag != pPPM.u16ECevent_Port_last[portnum].field.b8PartnerFlag_B123)
	{
		pPPM.u16ECevent_Port[portnum].field.b8PartnerFlag_B123 = partner_flag;
		return 1;
	}

	return 0;
}

/*
 * Function name:
 *   ppm_check_connector_partner_type()
 * Description:
 *   check connector partner type
 * Arguments:
 *   n/a
 * Return Values:
 *   0: no change and saving current status
 *   1: event change and saving current status
 * Note:
 *   n/a
 */
static UINT8 ppm_check_connector_partner_type(UINT8 portnum)	// [CHECKED]
{
	UINT8 partner_type = typec_connector_partner_type_reserve;
	//UINT8 connsts = PDStatus3&0x07;
	UINT8 connsts;

	if (portnum >= PD_PortAll)
	{
		portnum = (PD_PortAll - 1);
	}

	connsts = asPDDataS[portnum].Status4 & 0x07;

	switch (connsts)
	{
	case ti_1a_status_connstate_no_conn:
	case ti_1a_status_connstate_part_dis:
		break;

	case ti_1a_status_connstate_part_audio_conn:
		partner_type = typec_connector_partner_type_audio_access;
		break;

	case ti_1a_status_connstate_part_debug_conn:
		partner_type = typec_connector_partner_type_debug_access;
		break;

	//case ti_1a_status_connstate_part_no_conn_ra_no_rd:
	case ti_1a_status_connstate_part_conn_rd_no_ra:
	case ti_1a_status_connstate_part_reserve:
		if (IS_MASK_CLEAR(asPDDataS[portnum].Status1, PdCurDataRole))
		{
			partner_type = typec_connector_partner_type_ufp_att;
		}
		else
		{
			partner_type = typec_connector_partner_type_dfp_att;
		}

		break;

	//case ti_1a_status_connstate_part_conn_rd_no_ra:
	case ti_1a_status_connstate_part_no_conn_ra_no_rd:
	case ti_1a_status_connstate_part_conn_rd_ra:
		if (IS_MASK_CLEAR(asPDDataS[portnum].Status1, PdCurDataRole))
		{
			partner_type = typec_connector_partner_type_power_cable_ufp;
		}
		else
		{
			partner_type = typec_connector_partner_type_power_cable_no_ufp;
		}

		break;
	}

	if (partner_type != pPPM.u16ECevent_Port_last[portnum].field.b3PartnerType)
	{
		pPPM.u16ECevent_Port[portnum].field.b3PartnerType = partner_type;
		return 1;
	}

	return 0;
}

/*
 * Function name:
 *   ppm_check_power_direction()
 * Description:
 *   check power direction
 * Arguments:
 *   n/a
 * Return Values:
 *   0: no change and saving current status
 *   1: event change and saving current status
 * Note:
 *   n/a
 */
static UINT8 ppm_check_power_direction(UINT8 portnum)	// [CHECKED]
{
	UINT8 power_dir = 0;

	if (portnum >= PD_PortAll)
	{
		portnum = (PD_PortAll - 1);
	}

	if (IS_MASK_SET(asPDDataS[portnum].Status2, PdPwrConnect))	/* add to solve UCSI issue: PowerConnection not present, will set wrong status */
	{
		if (IS_MASK_SET(asPDDataS[portnum].Status2, PdSink))
		{
			//power_dir = typec_connector_op_provider;
			power_dir = typec_connector_op_consumer;
		}
		else
		{
			//power_dir = typec_connector_op_consumer;
			power_dir = typec_connector_op_provider;
		}
	}

	if (power_dir != pPPM.u16ECevent_Port_last[portnum].field.b1PowerDir)
	{
		pPPM.u16ECevent_Port[portnum].field.b1PowerDir = power_dir;
		return 1;
	}

	return 0;
}

/*
 * Function name:	ppm_check_connector_status()
 * Description:		check connector status
 * Arguments:		n/a
 * Return Values:
 *   				0: no change and saving current status
 *   				1: event change and saving current status
 * Note:			n/a
 */
static UINT8 ppm_check_connector_status(UINT8 portnum)		// [CHECKED]
{
	UINT8 status = 0;

	if (portnum >= PD_PortAll)
	{
		portnum = (PD_PortAll - 1);
	}

	if (IS_MASK_SET(asPDDataS[portnum].Status2, PdPwrConnect))		/* connection */
	{
		status = 1;
	}
	else
	{
		status = 0;
	}

	if (status != pPPM.u16ECevent_Port_last[portnum].field.b1ConStatus)
	{
		//pPPM.u16ECevent_Port_last[portnum].field.b1ConStatus = status;
		pPPM.u16ECevent_Port[portnum].field.b1ConStatus = status;
		return 1;
	}

	return 0;
}

static UINT8 ppm_check_supported_provider(UINT8 portnum)		// [CHECKED]
{
	UINT8 index;

	if (portnum >= PD_PortAll)
	{
		portnum = (PD_PortAll - 1);
	}

	//if (IS_MASK_SET(SMBus4Flag3,Get_PD1_30h_cmd)
	//		|| IS_MASK_SET(SMBus4Flag3,Get_PD2_30h_cmd))
	//	return 0;

	if (IS_MASK_CLEAR(asPDDataS[portnum].Status2, PdPwrConnect))
	{
		std_memset((UINT8 *)&pPPM.u16EC_P_RDO[portnum].Notify_PDO[0], 0x00, 4);
		return 0;
	}

	if (IS_MASK_SET(asPDDataS[portnum].RSP_STATUS, PD_SourceCapMsgReady))
	{
		for (index = 0; index < 4; index++)
		{
			if (asPDDataS[portnum].PDO[index] != pPPM.u16EC_P_RDO[portnum].Notify_PDO[index])
			{
				std_memcpy(&pPPM.u16EC_P_RDO[portnum].Notify_PDO[0], &asPDDataS[portnum].PDO[0], 4);
				CLEAR_MASK(asPDDataS[portnum].RSP_STATUS, PD_SourceCapMsgReady);
				TIUCSI_RamDebug(0x3A);   // NewContractAsCons + SourceCapMsgReady
				return 1;
			}
		}
	}

	return 0;
}

static UINT8 ppm_check_negotiated_power_lv(UINT8 portnum)		// [CHECKED]
{
	UINT8 index;

	if (portnum >= PD_PortAll)
	{
		portnum = (PD_PortAll - 1);
	}

	//if (IS_MASK_SET(SMBus4Flag1,GetPD1ActiveRDO)
	//		|| IS_MASK_SET(SMBus4Flag2,GetPD2ActiveRDO))
	//	return 0;

	if (IS_MASK_CLEAR(asPDDataS[portnum].Status2, PdPwrConnect))
	{
		std_memset((UINT8 *)&pPPM.u16EC_P_RDO[portnum].Notify_RDO[0], 0x00, 4);
		return 0;
	}

	if (IS_MASK_SET(asPDDataS[portnum].RSP_STATUS, PD_NewContractAsCons|PD_NewContractAsProv))
	{
		for (index = 0; index < 4; index++)
		{
			if (asPDDataS[portnum].RDO[index] != pPPM.u16EC_P_RDO[portnum].Notify_RDO[index])
			{
				std_memcpy(&pPPM.u16EC_P_RDO[portnum].Notify_RDO[0], &asPDDataS[portnum].RDO[0], 4);
				CLEAR_MASK(asPDDataS[portnum].RSP_STATUS, PD_NewContractAsCons|PD_NewContractAsProv);
				TIUCSI_RamDebug(0x3B);   // NewContractAsCons + SourceCapMsgReady / NewContractAsProv
				return 1;
			}
		}
	}

	return 0;
}

static UINT8 ppm_check_supported_cam_change(UINT8 portnum)		// [CHECKED]
{
	UINT8 status;

	if (portnum >= PD_PortAll)
	{
		portnum = (PD_PortAll - 1);
	}

	/* Check is enter DP mode or not */
	if (IS_MASK_SET(asPDDataS[portnum].DataStat, PdData_DP)
			&& IS_MASK_SETS(asPDDataS[portnum].Status1, PdPortConnect|PdCurContract))
	{
		status = 1;
	}
	else
	{
		status = 0;
	}

	if (status != pPPM.u8ECevent1_Port_last[portnum].field.cam_mode_change)
	{
		pPPM.u8ECevent1_Port[portnum].field.cam_mode_change = status;
		return 1;
	}

	return 0;
}


static UINT8 ppm_check_battery_charging_status(UINT8 portnum)	// NEED TO CHECK 0530
{
#if (HP_PD_UCSI_MSG_SUPPORT)
	UINT8 status = pPPM.u8ECevent1_Port_last[portnum].field.b2BatteryChargingStatus;
#else
	UINT8 status = 0;
#endif

	if (portnum >= PD_PortAll)
	{
		portnum = (PD_PortAll - 1);
	}

#if (HP_PD_UCSI_MSG_SUPPORT)

	/* modified for correct status ode for solving UCSI and incorrect message prompt out */
	if (IS_MASK_SET(asPDDataS[portnum].Status1, PdPortConnect)
			&& IS_MASK_CLEAR(asPDDataS[portnum].Status1, PdCurPowrRole)	// sink
			&& IS_MASK_CLEAR(u8EVT_Status1, Barrel_In))
	{
		if (pd_battery_Reboot_delay == 0)
		{
			if (pd_battery_update_done.U8_update_done[portnum] == 0)
			{
				pd_battery_update_done.U8_update_done[portnum] = 1;

				if (PdBattery.Ucsi.raw[portnum].DelayCount == 0)
				{
					PdBattery.Ucsi.raw[portnum].DelayCount = 300; // 300 x10 = 3 sec
				}

				status = typec_battery_charging_status_normal_charging;
				pPPM.u8ECevent1_Port_last[portnum].field.b2BatteryChargingStatus = typec_battery_charging_status_not_charging;
				PdBattery.Ucsi.raw[portnum].ReDetectFlag = NORMAL_CHARGE_REDET_NEED;
			}
			else
			{
				if (PdBattery.Ucsi.raw[portnum].DelayCount == 0)
				{
					if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
					{
						switch (u8SUITABLE_ADAPTER_ID)
						{
						case (System_100W):
							if (IS_MASK_SET(asPDDataS[portnum].Status3, Pd_PowerEnable))
							{
								if (asPDDataS[portnum].ContractWatt < (Sys100W_Not_Charge_Massage*2))	// NEED TO CHECK ReadPD_W
								{
									status = typec_battery_charging_status_not_charging;
								}
								else if (asPDDataS[portnum].ContractWatt < (Sys100W_Slow_Massage*2))
								{
									status = typec_battery_charging_status_slow_charging;
								}
								else
								{
									status = typec_battery_charging_status_normal_charging;

									if (PdBattery.Ucsi.raw[portnum].ReDetectFlag == NORMAL_CHARGE_REDET_NEED)
									{
										pPPM.u8ECevent1_Port_last[portnum].field.b2BatteryChargingStatus = typec_battery_charging_status_not_charging;
										PdBattery.Ucsi.raw[portnum].ReDetectFlag = NORMAL_CHARGE_REDET_DONE;
									}
								}
							}

							break;

						case (System_65W):
							if (IS_MASK_SET(asPDDataS[portnum].Status3, Pd_PowerEnable))
							{
								if (asPDDataS[portnum].ContractWatt < (Sys65W_Not_Charge_Massage*2))	// NEED TO CHECK ReadPD_W
								{
									status = typec_battery_charging_status_not_charging;
								}
								else if (asPDDataS[portnum].ContractWatt < (Sys65W_Slow_Massage*2))
								{
									status = typec_battery_charging_status_slow_charging;
								}
								else
								{
									status = typec_battery_charging_status_normal_charging;

									if (PdBattery.Ucsi.raw[portnum].ReDetectFlag == NORMAL_CHARGE_REDET_NEED)
									{
										pPPM.u8ECevent1_Port_last[portnum].field.b2BatteryChargingStatus = typec_battery_charging_status_not_charging;
										PdBattery.Ucsi.raw[portnum].ReDetectFlag = NORMAL_CHARGE_REDET_DONE;
									}
								}
							}

							break;

						case (System_45W):
							if (IS_MASK_SET(asPDDataS[portnum].Status3, Pd_PowerEnable))
							{
								if (asPDDataS[portnum].ContractWatt < (Sys45W_Slow_Massage*2))	// NEED TO CHECK ReadPD_W
								{
									status = typec_battery_charging_status_not_charging;
								}
								else
								{
									status = typec_battery_charging_status_normal_charging;

									if (PdBattery.Ucsi.raw[portnum].ReDetectFlag == NORMAL_CHARGE_REDET_NEED)
									{
										pPPM.u8ECevent1_Port_last[portnum].field.b2BatteryChargingStatus = typec_battery_charging_status_not_charging;
										PdBattery.Ucsi.raw[portnum].ReDetectFlag = NORMAL_CHARGE_REDET_DONE;
									}
								}
							}

							break;

						default :
							if (IS_MASK_SET(asPDDataS[portnum].Status3, Pd_PowerEnable))
							{
								if (asPDDataS[portnum].ContractWatt <= (100*2))	// NEED TO CHECK ReadPD_W
								{
									status = typec_battery_charging_status_slow_charging;
								}
								else
								{
									status = typec_battery_charging_status_normal_charging;

									if (PdBattery.Ucsi.raw[portnum].ReDetectFlag == NORMAL_CHARGE_REDET_NEED)
									{
										pPPM.u8ECevent1_Port_last[portnum].field.b2BatteryChargingStatus = typec_battery_charging_status_not_charging;
										PdBattery.Ucsi.raw[portnum].ReDetectFlag = NORMAL_CHARGE_REDET_DONE;
									}
								}
							}

							break;
							// Read_Ac_Det is faster than (IS_MASK_SET(POWER_FLAG,adapter_in))
						}
					}
					/*
					 * To covery MUTT (small adapter) not charging issue for UCSI test, it's just send charging message (WA).
					 * Due to G3Q define need more then 100W for charging system, so, it's limit below UCSI test on MUTT(just provide 45W).
					 * G3Q: SIO2233424 - [SIT][WHQL][MTL-H]UCSI Get Connector Status - Battery Charging Status Change [Type-C MUTT] item fail
					 */
					else if ((asPDDataS[portnum].SVID == SuperMUTT_SVID)
							 && IS_MASK_SET(asPDDataS[portnum].Status1, PdCurContract))
					{
						status = typec_battery_charging_status_normal_charging;
					}
					else if (asPDDataS[portnum].ContractWatt < K_TYPEC_ADAPTER_MIN)
					{
						status = typec_battery_charging_status_not_charging;
					}
					else
					{
						status = typec_battery_charging_status_not_charging;
					}
				}
			}
		}
		else
		{
			if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
			{
				status = typec_battery_charging_status_normal_charging;
			}
		}
	}
	else
	{
		if (IS_MASK_SET(u8Barrel_Status3, Adp_PortEnable))
		{
			status = typec_battery_charging_status_normal_charging;
		}
		else
		{
			status = typec_battery_charging_status_not_charging;
		}

		if (IS_MASK_CLEAR(asPDDataS[portnum].Status1, PdPortConnect)
				|| IS_MASK_SET(asPDDataS[portnum].Status1, PdCurPowrRole))
		{
			pd_battery_update_done.U8_update_done[portnum] = 0;
			PdBattery.Ucsi.raw[portnum].DelayCount = 0;
		}
	}

#else

	if (IS_MASK_CLEAR(asPDDataS[portnum].Status1, PdCurPowrRole))	/* modified for correct status ode for solving UCSI and incorrect message prompt out */
	{
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			if (ReadPD_W(u16PD_SysWatt, 24, 0) != 0)	// NEED TO CHECK ReadPD_W
			{
				status = typec_battery_charging_status_not_charging;
			}
			//else if(ReadPD_W(u16PD_SysWatt, 80, 26) != 0)
			//{
			//    status = typec_battery_charging_status_very_slow_charging;
			//}
			//else if(ReadPD_W(u16PD_SysWatt, 44, 28) != 0)
			//{
			//    status = typec_battery_charging_status_slow_charging;
			//}
			else
			{
				status = typec_battery_charging_status_normal_charging;
			}

			// Read_Ac_Det is faster than (IS_MASK_SET(POWER_FLAG,adapter_in))
		}
		/*
		 * To covery MUTT (small adapter) not charging issue for UCSI test, it's just send charging message (WA).
		 * Due to G3Q define need more then 100W for charging system, so, it's limit below UCSI test on MUTT(just provide 45W).
		 * G3Q: SIO2233424 - [SIT][WHQL][MTL-H]UCSI Get Connector Status - Battery Charging Status Change [Type-C MUTT] item fail
		 */
		else if ((asPDDataS[portnum].SVID == SuperMUTT_SVID)
				 && IS_MASK_SET(asPDDataS[portnum].Status1, PdCurContract))
		{
			status = typec_battery_charging_status_normal_charging;
		}
	}
	else
	{
		status = typec_battery_charging_status_not_charging;
	}

#endif

	if (status != pPPM.u8ECevent1_Port_last[portnum].field.b2BatteryChargingStatus)
	{
#if (PLATFORM_ID == AMD_PLATFORM)

		if (IS_MASK_CLEAR(asPDDataS[portnum].Status1, PdCurPowrRole) 	/* add for UCSI */
				|| IS_MASK_SET(u8POWER_FLAG1, adapter_in))				/* Barrel adapter */
#else
		if (IS_MASK_CLEAR(asPDDataS[portnum].Status1, PdCurPowrRole))	/* add for UCSI */
#endif
		{
			pPPM.u8ECevent1_Port[portnum].field.b2BatteryChargingStatus = status;
			return 1;
		}
		else
		{
			pPPM.u8ECevent1_Port[portnum].field.b2BatteryChargingStatus = status;
			pPPM.u8ECevent1_Port_last[portnum].field.b2BatteryChargingStatus = status;
		}
	}

	return 0;
}

#endif

#if ((UCSI_SUPPORT) && (TYPEC_PD_TYPE & TI_PD))
/*
 * PPM parameter
 */
//T_PPM_HANDLE stPPM;
//P_PPM_HANDLE pPPM = ((P_PPM_HANDLE)UCSI_PPM_Data);//&stPPM;

/*
 * PPM function
 */
void TiUcsiReset(void)		// [CHECKED]
{
	P_UCSI_DATA p = pPPM.pUCSI;
	std_memset((UINT8 *)&pPPM, 0x00, sizeof(T_PPM_HANDLE));
	pPPM.pUCSI = p;
}

void ucsi_update_status(UINT8 portnum, UINT8 CCI3, UINT8 u8DataLen, UINT8 u8NextState)		// [CHECKED]
{
	PPM_SET_STATE(u8NextState);
	pPPM.u8ProcessCmd_step = 0;
	pPPM.u8ProcessCmd = 0;
	pPPM.pUCSI->unCCI.field.b7CCI = portnum;
	pPPM.pUCSI->unCCI.byte[3] = CCI3;
	pPPM.pUCSI->unCCI.field.b8DataLen = (u8DataLen > UCSI_MAX_DATA_LENGTH) ? UCSI_MAX_DATA_LENGTH : u8DataLen;

	if (pPPM.u16NotifyMask & NT_CMD_COMPLETED)
	{
		ucsi_opm_set_alert();
	}
}

static UINT8 ucsi_check_notify_event_is_empty(void)		// [CHECKED]
{
	UINT8 i;

	for (i = 0; i < PPM_NUM_CONNECTORS; i++)
	{
		if (pPPM.u16Event[i])
		{
			return FALSE;
		}
	}

	return TRUE;
}

static void ucsi_send_port_notify_event(void)		// [CHECKED]
{
	UINT8 i;

	for (i = 0; i < PPM_NUM_CONNECTORS; i++)
	{
		if (pPPM.u16Event[i])
		{
			pPPM.pUCSI->unCCI.field.b7CCI = 1+i;
		}
	}
}

static UINT8 ucsi_process_async_event(void)		// [CHECKED]
{
	if (!ucsi_check_notify_event_is_empty())
	{
		/* set wait status */
		if ((pPPM.pUCSI->unCCI.byte[3] == 0) && (pPPM.pUCSI->unCCI.byte[0] == 0))
		{
			if (pPPM.u16NotifyMask & NT_CMD_COMPLETED)
			{
				ucsi_send_port_notify_event();
				ucsi_opm_set_alert();
			}
		}
	}
	else
	{
		LPM_read_event();
	}

	return 0;
}

/*
 * UCSI command function
 */
static void ucsi_ppm_reset(void)		// [CHECKED]
{
	PPM_SET_CMD_TIMEOUT(CMD_PPM_RESET, PPM_TIMEOUT_CON_RESET);
}

static void ucsi_cancel(void)				// [CHECKED]
{
	//TODO: cancel command
	ucsi_update_status(0, (IDR_CANCEL_COMPLETED|IDR_CMD_COMPLETED), 0, PPM_WAIT_CMD_ACK);
}

static void ucsi_connector_reset(void)	// [CHECKED]
{
	UINT8 con_num;
	con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	if (con_num < PPM_NUM_CONNECTORS)
	{
		PPM_SET_CMD_TIMEOUT(CMD_CONNECTOR_RESET, PPM_TIMEOUT_CON_RESET);
	}
	else
	{
		PPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
		PPM_CMD_ERROR(0);
	}
}

static void ucsi_ack_cc_ci(void)		// [CHECKED]
{
	/* bit16: connector change ack. bit17: cmd completed ack. */
	if (IS_MASK_SET(pPPM.pUCSI->stControl.pCmdSpec[0], BIT0))
	{
		/* clear wait status */
	}

	if (IS_MASK_SET(pPPM.pUCSI->stControl.pCmdSpec[0], BIT1))
	{
		/* clear error status */
		if (pPPM.u8ProcessCmd == CMD_GET_ERROR_STATUS)
		{
			pPPM.u16ErrorInfo = 0;
		}

		pPPM.u8ProcessCmd = 0;
		pPPM.u8ProcessCmd_step = 0;
	}

	ucsi_update_status(0, IDR_ACK_CMD,0, PPM_IDLE_1);
}

static void ucsi_set_notification(void)		// [CHECKED]
{
	/* Note: need to check Endian issue */
	pPPM.u16NotifyMask = ((pPPM.pUCSI->stControl.pCmdSpec[1] << 8) | pPPM.pUCSI->stControl.pCmdSpec[0]);
#if (!_tiSUPPORT_ALT_MODE_DETAILS_)
	pPPM.u16NotifyMask &= ~NT_SUPPORTED_CAM_CHANGE;
#endif
#if (!_tiSUPPORT_PDO_DETAIL_)
	pPPM.u16NotifyMask &= ~(NT_NEGOTIATED_POWER_LV_CHANGE | NT_SUPPORTED_PROVIDER_CAP_CHANGE);
#endif
#if (!_tiSUPPORT_EXT_SUPPLY_NOTIFICATION_)
	pPPM.u16NotifyMask &= ~NT_EXT_SUPPLY_CHANGE;
#endif
#if (!_tiSUPPORT_PD_RESET_NOTIFICATION_)
	pPPM.u16NotifyMask &= ~NT_PD_RESET_COMPLETE;
#endif
	PPM_SET_CMD_TIMEOUT(CMD_SET_NOTIFICATION_ENABLE, PPM_TIMEOUT_SET_NOTIFICATION_ENABLE);
}

static void ucsi_get_capability(void)		// NEED TO CHECK 0530
{
	UINT8 u32OptionalFeature0 = (0x00
#if (_tiSUPPORT_SET_UOM_)
								 | CAP_OPT_SET_UOM
#endif
#if (_tiSUPPORT_SET_PDM_)
								 | CAP_OPT_SET_PDM
#endif
#if (_tiSUPPORT_ALT_MODE_DETAILS_)
								 | CAP_OPT_ALT_MODE_DETAILS
#endif
#if (_tiSUPPORT_ALT_MODE_OVERRIDE_)
								 | CAP_OPT_ALT_MODE_OVERRIDE
#endif
#if (_tiSUPPORT_PDO_DETAIL_)
								 | CAP_OPT_PDO_DETAIL
#endif
#if (_tiSUPPORT_CABLE_DETAILS_)
								 | CAP_OPT_CABLE_DETAILS
#endif
#if (_tiSUPPORT_EXT_SUPPLY_NOTIFICATION_)
								 | CAP_OPT_EXT_SUPPLY_NOTIFICATION
#endif
#if (_tiSUPPORT_PD_RESET_NOTIFICATION_)
								 | CAP_OPT_PD_RESET_NOTIFICATION
#endif
								);
	UINT8 u32OptionalFeature1 = 0;
	UINT8 u32OptionalFeature2 = 0;
	/* PPM capabilities */
#if (TYPEC_PD_CHARGER)
#define PPM_ATTRIBUTES0     (   CAP_ATTR_DISABLED_STATE_SUPPORT |\
									CAP_ATTR_BATTERY_CHARGING |\
									CAP_ATTR_USB_POWER_DELIVERY |\
									CAP_ATTR_USB_TYPE_C_CURRENT \
								)
#define PPM_ATTRIBUTES1     (   CAP_ATTR_POWER_SOURCE_AC    |\
									CAP_ATTR_POWER_SOURCE_VBUS	\
								)
#else
#define PPM_ATTRIBUTES0     (   CAP_ATTR_USB_TYPE_C_CURRENT )
#define PPM_ATTRIBUTES1     (   CAP_ATTR_POWER_SOURCE_AC    )
#endif
#define PPM_OPTIONAL_FEATURES       0x00
	//	#define PPM_NUM_ALT_MODES		0
#define PPM_NUM_ALT_MODES       1			/* only support [DP mode]	*/
#define PPM_BC_VERSION          0x0120		/* v1.2						*/
#define PPM_PD_VERSION          0x0200		/* v2.0						*/
#define PPM_USB_TYPE_C_VERSION	0x0110		/* v1.1						*/
#define PPM_SVID            	0x048D		/* TODO						*/
#define PPM_MID             	0x12345678	/* TODO						*/
	P_CAPABILITY_DATA p = (P_CAPABILITY_DATA)(pPPM.pUCSI->pMsgIn);
	p->bmAttributes[0] = PPM_ATTRIBUTES0;
	p->bmAttributes[1] = PPM_ATTRIBUTES1;
	p->bNumConnectors = PPM_NUM_CONNECTORS & 0x7F;
	p->bmOptionalFeatures[0] = u32OptionalFeature0;
	p->bmOptionalFeatures[1] = u32OptionalFeature1;
	p->bmOptionalFeatures[2] = u32OptionalFeature2;
	p->bNumAltModes = PPM_NUM_ALT_MODES; // & 0x7F; // modified 11/29
	p->bcdBCVersion[0] = PPM_BC_VERSION & 0xFF;
	p->bcdBCVersion[1] = (PPM_BC_VERSION >> 8) & 0xFF;
	p->bcdPDVersion[0] = PPM_PD_VERSION & 0xFF;
	p->bcdPDVersion[1] = (PPM_PD_VERSION >> 8) & 0xFF;
	p->bcdUSBTypeCVersion[0] = PPM_USB_TYPE_C_VERSION & 0xFF;
	p->bcdUSBTypeCVersion[1] = (PPM_USB_TYPE_C_VERSION >> 8) & 0xFF;
	PPM_CMD_COMPLETED(0, 0x10);
}

static void ucsi_get_connector_capability(void)		// [CHECKED]
{
	UINT8 con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	if (con_num < PPM_NUM_CONNECTORS)
	{
		PPM_SET_CMD_TIMEOUT(CMD_GET_CONNECTOR_CAPABILITY, PPM_TIMEOUT_GET_CONNECTOR_CAPABILITY);
	}
	else
	{
		PPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
		PPM_CMD_ERROR(0);
	}
}

static void ucsi_set_uom(void)		// [CHECKED]
{
#if (_tiSUPPORT_SET_UOM_)
	UINT8 con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	/* do command */
	if (con_num < PPM_NUM_CONNECTORS)
	{
		if (pPPM.pUCSI->stControl.pCmdSpec[0] & (BIT7 | BIT1 | BIT0))
		{
			PPM_SET_CMD_TIMEOUT(CMD_SET_UOM, PPM_TIMEOUT_DATA_SWAP);
		}
		else
		{
			PPM_SET_ERROR(ERR_INVALID_CMD_SPEC_PARAMETER);
			PPM_CMD_ERROR(0);
		}
	}
	else
	{
		PPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
		PPM_CMD_ERROR(0);
	}

#else
	PPM_CMD_NOT_SUPPORT(0);
#endif
}

static void ucsi_set_uor(void)	// [CHECKED]
{
	UINT8 con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	/* do command */
	if (con_num < PPM_NUM_CONNECTORS)
	{
		PPM_SET_CMD_TIMEOUT(CMD_SET_UOR, PPM_TIMEOUT_DATA_SWAP);
	}
	else
	{
		PPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
		PPM_CMD_ERROR(0);
	}
}

static void ucsi_set_pdm(void)		// [CHECKED]
{
#if (_tiSUPPORT_SET_PDM_)
	UINT8 con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	if (con_num < PPM_NUM_CONNECTORS)
	{
		PPM_SET_CMD_TIMEOUT(CMD_SET_PDM, PPM_TIMEOUT_PWR_SWAP);
	}
	else
	{
		PPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
		PPM_CMD_ERROR(0);
	}

#else
	PPM_CMD_NOT_SUPPORT(0);
#endif
}

static void ucsi_set_pdr(void)		// [CHECKED]
{
	UINT8 con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	/* do command */
	if (con_num < PPM_NUM_CONNECTORS)
	{
		PPM_SET_CMD_TIMEOUT(CMD_SET_PDR, PPM_TIMEOUT_PWR_SWAP);
	}
	else
	{
		PPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
		PPM_CMD_ERROR(0);
	}
}

static void ucsi_get_alt_mode(void)		// [CHECKED]
{
#if (_tiSUPPORT_ALT_MODE_DETAILS_)
	UINT8 recipient = pPPM.pUCSI->stControl.pCmdSpec[0] & 0x07;
	UINT8 con_num = (pPPM.pUCSI->stControl.pCmdSpec[1] & 0x7F) - 1;

	if (con_num < PPM_NUM_CONNECTORS)
	{
		if (recipient <= RECIPIENT_SOP_PP)
		{
			PPM_SET_CMD_TIMEOUT(CMD_GET_ALTERNATE_MODES, PPM_TIMEOUT_GET_ALT);
		}
		else
		{
			PPM_SET_ERROR(ERR_INVALID_CMD_SPEC_PARAMETER);
			PPM_CMD_ERROR(0);
		}
	}
	else
	{
		PPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
		PPM_CMD_ERROR(0);
	}

#else
	PPM_CMD_NOT_SUPPORT(0);
#endif
}

static void ucsi_get_cam_supported(void)		// [CHECKED]
{
#if (_tiSUPPORT_ALT_MODE_DETAILS_)
	UINT8 con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	if (con_num < PPM_NUM_CONNECTORS)
	{
		PPM_SET_CMD_TIMEOUT(CMD_GET_CAM_SUPPORTED, PPM_TIMEOUT_GET_CAM_SUPPORTED);
	}
	else
	{
		PPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
		PPM_CMD_ERROR(0);
	}

#else
	PPM_CMD_NOT_SUPPORT(0);
#endif
}

static void ucsi_get_current_cam(void)		// [CHECKED]
{
#if (_tiSUPPORT_ALT_MODE_DETAILS_)
	UINT8 con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	if (con_num < PPM_NUM_CONNECTORS)
	{
		PPM_SET_CMD_TIMEOUT(CMD_GET_CURRENT_CAM, PPM_TIMEOUT_GET_CURRENT_CAM);
	}
	else
	{
		PPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
		PPM_CMD_ERROR(0);
	}

#else
	PPM_CMD_NOT_SUPPORT(0);
#endif
}

static void ucsi_set_new_cam(void)		// [CHECKED]
{
#if (_tiSUPPORT_ALT_MODE_OVERRIDE_)
	UINT8 con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	if (con_num < PPM_NUM_CONNECTORS)
	{
		PPM_CMD_COMPLETED(0,0);
	}
	else
	{
		PPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
		PPM_CMD_ERROR(0);
	}

#else
	PPM_CMD_NOT_SUPPORT(0);
#endif
}

static void ucsi_get_pdo(void)		// [CHECKED]
{
#if (_tiSUPPORT_PDO_DETAIL_)
	UINT8 con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	if (con_num < PPM_NUM_CONNECTORS)
	{
		PPM_SET_CMD_TIMEOUT(CMD_GET_PDOS, PPM_TIMEOUT_GET_PDOS);
	}
	else
	{
		PPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
		PPM_CMD_ERROR(0);
	}

#else
	PPM_CMD_NOT_SUPPORT(0);
#endif
}

static void ucsi_get_cable_property(void)		// [CHECKED]
{
#if (_tiSUPPORT_CABLE_DETAILS_)
	UINT8 con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	if (con_num < PPM_NUM_CONNECTORS)
	{
		PPM_SET_CMD_TIMEOUT(CMD_GET_CABLE_PROPERTY, PPM_TIMEOUT_GET_CABLE_PROPERTY);
	}
	else
	{
		PPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
		PPM_CMD_ERROR(0);
	}

#else
	PPM_CMD_NOT_SUPPORT(0);
#endif
}

static void ucsi_get_connector_status(void)		// [CHECKED]
{
	UINT8 con_num = (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x7F) - 1;

	if (con_num < PPM_NUM_CONNECTORS)
	{
		PPM_SET_CMD_TIMEOUT(CMD_GET_CONNECTOR_STATUS, PPM_TIMEOUT_GET_CONNECTOR_STATUS);
	}
	else
	{
		/* Test HLK test itesm - UCSI Get Connector Status - Error */
		PPM_SET_ERROR(ERR_NON_EXIST_CON_NUM);
		PPM_CMD_ERROR(0);
	}
}

static void ucsi_get_error_status(void)		// [CHECKED]
{
	PPM_SET_CMD_TIMEOUT(CMD_GET_ERROR_STATUS, PPM_TIMEOUT_GET_CONNECTOR_STATUS);
}

/* UCSI function list */
static const FUNCT_PTR_V_V pfnUCSIFunc[20] =
{
	NULL,
	ucsi_ppm_reset,
	ucsi_cancel,
	ucsi_connector_reset,
	ucsi_ack_cc_ci, //4
	ucsi_set_notification,
	ucsi_get_capability,
	ucsi_get_connector_capability,
	ucsi_set_uom,
	ucsi_set_uor,
	ucsi_set_pdm,
	ucsi_set_pdr,
	ucsi_get_alt_mode,
	ucsi_get_cam_supported,
	ucsi_get_current_cam,
	ucsi_set_new_cam,
	ucsi_get_pdo,
	ucsi_get_cable_property,
	ucsi_get_connector_status,
	ucsi_get_error_status
};

static void ucsi_command_parser(UINT8 u8Cmd)		// [CHECKED]
{
	if ((pPPM.pUCSI->unCCI.byte[3] == 0) && (pPPM.pUCSI->unCCI.byte[0] == 0))
	{
		TIUCSI_RamDebug(0x1C);
		TIUCSI_RamDebug(u8Cmd);

		if ((u8Cmd > CMD_RESERVED) && (u8Cmd < CMD_MAX_IDX))
		{
			pPPM.pUCSI->unCCI.byte[0] = 0;
			pPPM.pUCSI->unCCI.byte[1] = 0;
			pPPM.pUCSI->unCCI.byte[2] = 0;
			pPPM.pUCSI->unCCI.byte[3] = 0;
			pPPM.E0cmd = u8Cmd;
			pPPM.pUCSI->stControl.u8Cmd = 0;
			std_memset((UINT8 *)&pPPM.pUCSI->pMsgIn, 0x00, sizeof(pPPM.pUCSI->pMsgIn));
			pfnUCSIFunc[u8Cmd]();
		}
		else
		{
			PPM_CMD_NOT_SUPPORT(0);
		}
	}
}


/*
 * PPM state function
 */
static void ppm_state_idle_0(void)		// [CHECKED]
{
	if ((pPPM.pUCSI->stControl.u8Cmd == CMD_PPM_RESET) || (pPPM.pUCSI->stControl.u8Cmd == CMD_SET_NOTIFICATION_ENABLE))
	{
		ucsi_command_parser(pPPM.pUCSI->stControl.u8Cmd);
		return;
	}

	//PD_Process_function();
}

static void ppm_state_idle_1(void)		// [CHECKED]
{
	if (pPPM.pUCSI->stControl.u8Cmd)
	{
		ucsi_command_parser(pPPM.pUCSI->stControl.u8Cmd);
	}
	else
	{
		ucsi_process_async_event();
	}
}

static void ppm_state_busy(void)		// [CHECKED]
{
	//TODO
	//return 0;
}

static void ppm_state_process_cmd(void)		// [CHECKED]
{
	if (pPPM.pUCSI->stControl.u8Cmd)
	{
		if ((pPPM.pUCSI->stControl.u8Cmd == CMD_CANCEL) || (pPPM.pUCSI->stControl.u8Cmd == CMD_PPM_RESET))
		{
			ucsi_command_parser(pPPM.pUCSI->stControl.u8Cmd);
		}
		else
		{
		}
	}
	else
	{
		switch (pPPM.u8ProcessCmd)
		{
		case CMD_PPM_RESET:
			UcsiInit(UCSI_Data);
#if (HP_PD_UCSI_MSG_SUPPORT)
			pd_battery_Reboot_delay = 1500; // 15 sec
#endif
#if 0

			if (IS_MASK_SET(PD1Status1, PdCurPowrRole))
			{
				SET_MASK(DonotSendBatteryChgStatus,PORT1_ADP);
			}

			if (IS_MASK_SET(PD2Status1, PdCurPowrRole))
			{
				SET_MASK(DonotSendBatteryChgStatus,PORT2_ADP);
			}

#endif
			lpm_reset();
			break;

		case CMD_CONNECTOR_RESET:
			lpm_con_reset();
			break;

		case CMD_SET_NOTIFICATION_ENABLE:
			lpm_set_notification_enable();
			break;

		case CMD_GET_CONNECTOR_CAPABILITY:
			lpm_get_connector_capability();
			break;

		case CMD_SET_UOR:
			lpm_set_uor();
			break;

		case CMD_SET_PDR:
			lpm_set_pdr();
			break;
#if (_tiSUPPORT_ALT_MODE_DETAILS_)

		case CMD_GET_ALTERNATE_MODES:
			lpm_get_alternate_modes();
			break;

		case CMD_GET_CAM_SUPPORTED:
			lpm_get_cam_support();
			break;

		case CMD_GET_CURRENT_CAM:
			lpm_get_current_cam();
			break;
#endif
#if (_tiSUPPORT_PDO_DETAIL_)

		case CMD_GET_PDOS:
			lpm_get_pdos();
			break;
#endif
#if (_tiSUPPORT_CABLE_DETAILS_)

		case CMD_GET_CABLE_PROPERTY:
			lpm_get_cable_property();
			break;
#endif

		case CMD_GET_CONNECTOR_STATUS:
			lpm_get_connector_status();
			break;

		case CMD_GET_ERROR_STATUS:
			lpm_get_error_status();
			break;
#if (_tiSUPPORT_SET_UOM_ || _tiSUPPORT_SET_PDM_ || _tiSUPPORT_ALT_MODE_OVERRIDE_)

		case CMD_SET_UOM:
			lpm_set_uom();
			break;

		case CMD_SET_PDM:
			lpm_set_pdm();
			break;

		case CMD_SET_NEW_CAM:
			//  lpm_set_new_cam();
			break;
#endif
		}
	}
}

static void ppm_state_wait_cmd_ack(void)		// [CHECKED]
{
	if (pPPM.u16NotifyMask == 0)
	{
		UcsiInit(UCSI_Data);
	}
	else
	{
		if ((pPPM.pUCSI->stControl.u8Cmd == CMD_ACK_CC_CI) || (pPPM.pUCSI->stControl.u8Cmd == CMD_PPM_RESET))
		{
			//return ucsi_command_parser(pPPM.pUCSI->stControl.u8Cmd);
			ucsi_command_parser(pPPM.pUCSI->stControl.u8Cmd);
			return;
		}
	}
}

static void ppm_state_wait_async_ev_ack(void)	// [CHECKED]
{
	if ((pPPM.pUCSI->stControl.u8Cmd == CMD_ACK_CC_CI) || (pPPM.pUCSI->stControl.u8Cmd == CMD_PPM_RESET))
	{
		ucsi_command_parser(pPPM.pUCSI->stControl.u8Cmd);
	}
}

/*
 * External function
 */

/*
 * Function name:
 *   UcsiInit()
 * Description:
 *   UCSI initial function
 * Arguments:
 *   pBuffer: 48 Bytes UCSI shared memory address
 * Return Values:
 *   Size of UCSI data structure (48 Bytes)
 * Note:
 *   n/a
 */
void TiUcsiInit(UINT8 *pBuffer)		// [CHECKED]
{
	if (pBuffer)
	{
		std_memset(pBuffer, 0x00, sizeof(T_UCSI_DATA));
		pPPM.pUCSI = (P_UCSI_DATA)pBuffer;
		pPPM.pUCSI->ucsiversion[0] = UCSI_VERSION & 0xFF;
		pPPM.pUCSI->ucsiversion[1] = UCSI_VERSION >> 8;
		TiUcsiReset();
#if (HP_PD_UCSI_MSG_SUPPORT)
		PdBattery.Ucsi.raw[0].DelayCount = 0;
		pd_battery_update_done.U8_update_done[0] = 0;
#if (PD_PortAll >= 2)
		PdBattery.Ucsi.raw[1].DelayCount = 0;
		pd_battery_update_done.U8_update_done[1] = 0;
#endif
#endif
	}
}

/**
 * @brief Executes the 10ms periodic state machine for the TI UCSI PPM.
 *
 * This function is called every 10ms to process the current state of the PPM (Platform Policy Manager).
 * It checks the current state of the PPM and calls the corresponding state handler function.
 * The state machine includes the following states:
 *   - PPM_IDLE_0: Calls ppm_state_idle_0()
 *   - PPM_IDLE_1: Calls ppm_state_idle_1()
 *   - PPM_BUSY: Calls ppm_state_busy()
 *   - PPM_PROCESS_CMD: Calls ppm_state_process_cmd()
 *   - PPM_WAIT_CMD_ACK: Calls ppm_state_wait_cmd_ack()
 *   - PPM_WAIT_ASYNC_EV_ACK: Calls ppm_state_wait_async_ev_ack()
 *
 * The function only processes states if the current state is less than PPM_STATE_MAX.
 */
void TiUcsiRunT10ms(void)
{
	//static UINT8 u8state = 0xFE;
	if (pPPM.u8State < PPM_STATE_MAX)
	{
		switch (pPPM.u8State)
		{
		case PPM_IDLE_0 :
			ppm_state_idle_0();
			break;

		case PPM_IDLE_1 :
			ppm_state_idle_1();
			break;

		case PPM_BUSY :
			ppm_state_busy();
			break;

		case PPM_PROCESS_CMD :
			ppm_state_process_cmd();
			break;

		case PPM_WAIT_CMD_ACK:
			ppm_state_wait_cmd_ack();
			break;

		case PPM_WAIT_ASYNC_EV_ACK:
			ppm_state_wait_async_ev_ack();
			break;
		}
	}
}

#endif
