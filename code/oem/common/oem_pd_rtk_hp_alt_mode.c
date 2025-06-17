/*
 * TITLE: OEM_PD_RTK_HP_ALT_MODE.C - Realtek PD HP Alt Mode function code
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

/*
 * Local Parameter Process Definition
 */
#define DEBUG_RTKPDFW            FALSE

/*
 * Depends on parameter definition
 */

#if DEBUG_RTKPDFW
	#define RTKPD_RamDebug(x)        RamDebug(x)
#else
	#define RTKPD_RamDebug(x)        {}
#endif


#if ((TYPEC_PD_TYPE & RTK_PD) && HP_ALT_MODE_SUPPORT)
static void HpAltSendDiscoverModeVdm(UINT8 port);
/*
 * PD HP Alternate Mode handle
 */
/**
 * @brief Handles the HP Alternate Mode process for a given PD port every 100ms.
 *
 * This function manages the state machine for the HP Alternate Mode on the specified
 * USB Power Delivery (PD) port. It checks various status and control flags to determine
 * the next action in the alternate mode negotiation and configuration process.
 * The function performs the following steps:
 *   - Exits early if the port is not in normal or initialization state.
 *   - Exits if the PD service is stopped.
 *   - Exits if the alternate mode entry flag is not set.
 *   - Exits if a VDM (Vendor Defined Message) operation is in progress.
 *   - Exits if a power button trigger is detected.
 *   - If the Discover Mode process is not complete, initiates Discover Mode VDM.
 *   - If the Set Config process is not complete, initiates Set Config command.
 *   - If the Set Power Button command is not sent, sends the command to enable power button.
 *   - Synchronizes LED status with system power states (S0, S3, S5).
 *
 * @param port The PD port index to handle alternate mode for.
 */
void RtkPDHPAltModeHandlerT100ms(UINT8 port)
{
	if (!IS_MASK_SETS(asPDDataS[port].Status0, (PdRunInNormal + PdRunInit)))
	{
		return;
	}

	if (IS_MASK_SET(asPDDataS[port].Status0, PdStopService))
	{
		return;
	}

	if (IS_MASK_CLEAR(PD_User_AltMode_Info[port], PD_hpAlt_Enter))
	{
		return;
	}

	if (IS_MASK_SET(asPDDataS[port].FlowVar[0], (rtSet_VDM + rtGet_VDM)))
	{
		return;
	}

	if (IS_MASK_SET(PD_User_AltMode_Info[port], PD_hpAlt_PBtnTrig))
	{
		return;
	}

	if (IS_MASK_CLEAR(PD_User_AltMode_Info[port], PD_hpAlt_DiscoverOk))
	{
		if (!PD_ALTCmdDelay[port])
		{
			HpAltSendDiscoverModeVdm(port);
		}

		return;
	}

	if (IS_MASK_CLEAR(PD_User_AltMode_Info[port], PD_hpAlt_SetConfigOk))
	{
		if (!PD_ALTCmdDelay[port])
		{
			HPAltSetConfig(port);
		}

		return;
	}

	if (IS_MASK_CLEAR(PD_User_AltMode_Info[port], PD_hpAlt_SendSetPBtn))
	{
		PD_HPAlt_SetPwrBtnEnable(port);
	}

	if (SystemIsS0 || SystemIsS3 || SystemIsS5)
	{
		PD_HPAlt_SyncLedStatus(port);
	}
}

/**
 * @brief Enters the HP Alternate Mode for the specified USB-C port.
 *
 * This function checks if the HP Alternate Mode is already set for the given port.
 * If not, it handles the mode entry process and sets the corresponding flag to indicate
 * that the port is now in HP Alternate Mode.
 *
 * Set a flag to indicate that device connected to a port has entered HP Alt Mode.
 * This function initiates sending of any required HP Alt Mode VDMs.
 *
 * @param port The USB-C port index to enter HP Alternate Mode.
 */
void UsbcHpAltSetModeEnter(UINT8 port)
{
	if (IS_MASK_SET(PD_User_AltMode_Info[port], PD_Type_Of_AltMode))
	{
		return;
	}

	HpAltHandleModeEntry(port);
	SET_MASK(PD_User_AltMode_Info[port], PD_Type_Of_AltMode);
}

/**
 * @brief Exits the HP Alternate Mode for the specified USB-C port.
 *
 * This function checks if the HP Alternate Mode is currently active for the given port.
 * If it is not active, the function returns immediately. Otherwise, it clears the
 * corresponding mode flags and calls the handler to process the mode exit.
 *
 * Clear HP Alt Mode entry state for a port. This function is invoked when a
 * device connected to a port is disconnected or has exited HP Alt Mode.
 *
 * @param port The USB-C port index to exit HP Alternate Mode on.
 */
void UsbcHpAltSetModeExit(UINT8 port)
{
	if (IS_MASK_CLEAR(PD_User_AltMode_Info[port], PD_Type_Of_AltMode))
	{
		return;
	}

	CLEAR_MASK(PD_User_AltMode_Info[port], (PD_Type_Of_AltMode + PD_hpAlt_Enter));
	HpAltHandleModeExit(port);
}

/*
 * HpAltHandleModeEntry:
 *
 *  Parameters: port [in] - USBC port that has entered HP Alt Mode
 *  Return:     None
 */
/**
 * @brief Handles the entry process for HP Alternate Mode on the specified port.
 *
 * This function initializes the alternate mode state for the given port by:
 * - Resetting the user alternate mode information.
 * - Setting a command delay for alternate mode operations.
 * - Resetting the power state for HP alternate mode.
 * - Setting the flag indicating entry into HP alternate mode.
 *
 * Take necessary actions after discovering that a port has entered HP Alt mode.
 * Initialize all relevant variables and re-send Discover Modes VDM.
 * The response to this VDM would indicate the version of HP Alt Mode supported
 * by connected device.
 *
 * @param port The port number to handle HP Alternate Mode entry for.
 */
void HpAltHandleModeEntry(UINT8 port)
{
	PD_User_AltMode_Info[port] = 0;
	PD_ALTCmdDelay[port] = 150;
	HP_ALT_PWRState[port] = 0;
	SET_MASK(PD_User_AltMode_Info[port], PD_hpAlt_Enter);
}

/**
 * @brief Handles the exit process for HP Alternate Mode on the specified port.
 *
 * This function resets all relevant state and data structures associated with
 * HP Alternate Mode for the given port. It clears user alternate mode info,
 * command delays, power state, command number, and zeroes out the VDM buffer.
 *
 * Invoked when a port is no longer in HP Alt Mode. This functions is called
 * whenever a port is disconnected or when HP Alt Mode exit is detected.
 * The function cleans up the VDM queue and other intenal data
 *
 * @param port The port index for which to handle the mode exit.
 */
void HpAltHandleModeExit(UINT8 port)
{
	PD_User_AltMode_Info[port] = 0;
	PD_ALTCmdDelay[port] = 0;
	HP_ALT_PWRState[port] = 0;
	RT_HP_ALT_CmdNo[port] = rt_hpalt_lpm_cmd_null;
	memset((UINT8 *)&RT_HP_ALT_VDM_BUF[port],0,sizeof(T_PD_HP_VDM_DATABUF_));
}

/**
 * @brief Sends a Discover Modes VDM (Vendor Defined Message) for HP Alternate Mode on the specified port.
 *
 * This function prepares and sends a Discover Modes VDM command if no other HP Alt command is currently pending
 * for the given port. It initializes the VDM buffer, sets the command and SVID, clears the DiscoverOk flag,
 * sets a command delay, updates the command number, and sets the VDM flag in the flow variable.
 *
 * @param port The port index for which to send the Discover Modes VDM.
 */
static void HpAltSendDiscoverModeVdm(UINT8 port)
{
	if (RT_HP_ALT_CmdNo[port] != rt_hpalt_lpm_cmd_null)
	{
		return;
	}

	memset((UINT8 *)&RT_HP_ALT_VDM_BUF[port], 0, sizeof(T_PD_HP_VDM_DATABUF_));
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[0] = pd_vdm_cmd_discover_modes;
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[1] = 0x80;
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[2] = (UINT8)(HP_SVID & 0xFF);
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[3] = (UINT8)(HP_SVID >> 8);
	RT_HP_ALT_VDM_BUF[port].u8_wr_len = 4;
	CLEAR_MASK(PD_User_AltMode_Info[port], PD_hpAlt_DiscoverOk);
	PD_ALTCmdDelay[port] = 10;
	RT_HP_ALT_CmdNo[port] = rt_hpalt_lpm_send_discover_mode;
	SET_MASK(asPDDataS[port].FlowVar[0], rtSet_VDM);
}

/**
 * @brief Sets the configuration for HP Alt Mode on the specified port.
 *
 * This function prepares and sends a Vendor Defined Message (VDM) to set the configuration
 * for HP Alternate Mode on the given port. It first checks if a command is already pending
 * for the port and returns early if so. Otherwise, it initializes the VDM buffer, sets up
 * the VDM header and subheader fields according to the port, and updates relevant state
 * variables and flags to initiate the Set Config command.
 *
 * @param port The port index for which to set the HP Alt Mode configuration.
 */
void HPAltSetConfig(UINT8 port)
{
	if (RT_HP_ALT_CmdNo[port] != rt_hpalt_lpm_cmd_null)
	{
		return;
	}

	memset((UINT8 *)&RT_HP_ALT_VDM_BUF[port], 0, sizeof(T_PD_HP_VDM_DATABUF_));
	//VDM Header
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[0] = pd_vdm_cmd_set_config;
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[1] = 0x81;
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[2] = (HP_SVID & 0xFF);
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[3] = (HP_SVID >> 8);

	//VDM subHeader
	if (port == 0)
	{
		RT_HP_ALT_VDM_BUF[port].u8_wr_buf[4] = (HPALT_AM1_ADDR & 0xFF);		// Addr
		RT_HP_ALT_VDM_BUF[port].u8_wr_buf[5] = ((HPALT_AM1_ADDR & 0xFF00) >> 8);
		RT_HP_ALT_VDM_BUF[port].u8_wr_buf[6] = (0x00 + ((HPALT_AM1_ADDR & 0x030000) >> 16));
	}
	else
	{
		RT_HP_ALT_VDM_BUF[port].u8_wr_buf[4] = (HPALT_AM2_ADDR & 0xFF);		// Addr
		RT_HP_ALT_VDM_BUF[port].u8_wr_buf[5] = ((HPALT_AM2_ADDR & 0xFF00) >> 8);
		RT_HP_ALT_VDM_BUF[port].u8_wr_buf[6] = (0x00 + ((HPALT_AM2_ADDR & 0x030000) >> 16));
	}

	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[7] = 0x00;
	RT_HP_ALT_VDM_BUF[port].u8_wr_len = 8;
	CLEAR_MASK(PD_User_AltMode_Info[port], PD_hpAlt_SetConfigOk);
	RT_HP_ALT_CmdNo[port] = rt_hpalt_lpm_send_set_config;
	SET_MASK(asPDDataS[port].FlowVar[0], rtSet_VDM);
	PD_ALTCmdDelay[port] = 10;	// 100ms
}

/**
 * @brief Retrieves the VWire status for the specified port.
 *
 * This function prepares and sends a Vendor Defined Message (VDM) command to get the VWire status
 * from the hardware associated with the given port. It constructs the VDM command buffer, sets the
 * appropriate device address based on the port, and updates the command state.
 *
 * @param port The port index (typically 0 or 1) to retrieve the VWire status from.
 * @return UINT8 Always returns 0. The actual VWire status is handled asynchronously.
 *
 * @note The function will return immediately if a command is already in progress for the port.
 * @note The VWire status retrieval is initiated by setting up the command buffer and updating the command state.
 */
UINT8 PD_HPAlt_GetVWire(UINT8 port)
{
	// SYNC STATUS
	UINT8 ret = 0;
	UINT8 vdoCnt = 0;
	UINT16 DevAddr = 0;

	if (RT_HP_ALT_CmdNo[port] != rt_hpalt_lpm_cmd_null)
	{
		return ret;
	}

	memset((UINT8 *)&RT_HP_ALT_VDM_BUF[port], 0, sizeof(T_PD_HP_VDM_DATABUF_));
	DevAddr = HPALT_AM1_ADDR;

	if (port)
	{
		DevAddr = HPALT_AM2_ADDR;
	}

	//VDM Header
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[0] = pd_vdm_cmd_get_vwire;
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[1] = 0x81;
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[2] = (HP_SVID & 0xFF);
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[3] = (HP_SVID >> 8);
	//VDM subHeader
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[4] = (DevAddr & 0xFF);			// Addr
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[5] = ((DevAddr & 0xFF00) >> 8);
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[6] = ((DevAddr & 0x030000) >> 16);
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[6] |= ((vdoCnt&0x07) << 4);		// BIT 20 ~ BIT 22
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[7] = 0x00; 						// Reserved
	RT_HP_ALT_VDM_BUF[port].u8_wr_len = 8;
	RT_HP_ALT_CmdNo[port] = rt_hpalt_lpm_send_get_vwire;
	SET_MASK(asPDDataS[port].FlowVar[0], rtSet_VDM);
	return ret;
}

/**
 * @brief Sets the VWire value for the specified port using a Vendor Defined Message (VDM).
 *
 * This function prepares and sends a VDM command to set the VWire value for a given port.
 * It first checks if a previous command is still pending for the port. If so, it returns immediately.
 * Otherwise, it constructs the VDM buffer with the appropriate header, subheader, and data fields,
 * and marks the command as pending.
 *
 * @param port   The port number to which the VWire command will be sent.
 * @param OPCode The operation code specifying the VWire operation.
 * @param INDEX  The index value for the VWire operation.
 * @param DATA0  The first data byte to be sent with the VWire command.
 * @param DATA1  The second data byte to be sent with the VWire command.
 *
 * @return UINT8 Returns 0 if the command was not sent (e.g., previous command pending),
 *               or 0 if the command was successfully prepared and sent.
 */
UINT8 PD_HPAlt_SetVWire(UINT8 port, UINT8 OPCode,UINT8 INDEX, UINT8 DATA0, UINT8 DATA1)
{
	// SYNC STATUS
	UINT8 ret = 0;
	UINT8 vdoCnt = 1;

	if (RT_HP_ALT_CmdNo[port] != rt_hpalt_lpm_cmd_null)
	{
		return ret;
	}

	memset((UINT8 *)&RT_HP_ALT_VDM_BUF[port], 0, sizeof(T_PD_HP_VDM_DATABUF_));
	//VDM Header
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[0] = pd_vdm_cmd_set_vwire;
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[1] = 0x81;
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[2] = (HP_SVID & 0xFF);
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[3] = (HP_SVID >> 8);
	//VDM SubHeader
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[4] = (HPALT_BC_ADDR & 0xFF);		// Addr
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[5] = ((HPALT_BC_ADDR & 0xFF00) >> 8);
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[6] = (0x00 + ((HPALT_BC_ADDR & 0x030000) >> 16));
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[6] |= ((vdoCnt&0x07) << 4);		// BIT 20 ~ BIT 22
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[7] = 0x00; 						// Reserved
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[8] = OPCode;
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[9] = INDEX;
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[10] = DATA0;
	RT_HP_ALT_VDM_BUF[port].u8_wr_buf[11] = DATA1;
	RT_HP_ALT_VDM_BUF[port].u8_wr_len = 12;
	RT_HP_ALT_CmdNo[port] = rt_hpalt_lpm_send_set_vwire;
	SET_MASK(asPDDataS[port].FlowVar[0], rtSet_VDM);
	return ret;
}

/**
 * @brief Enables the power button event for the specified port in HP Alt Mode.
 *
 * This function checks if there is no ongoing HP Alt Mode command for the given port.
 * If no command is in progress, it triggers a one-shot virtual wire event to simulate
 * a power button press, updates the command state, and sets the corresponding flag
 * in the user Alt Mode information.
 *
 * @param port The port index for which to enable the power button event.
 */
void PD_HPAlt_SetPwrBtnEnable(UINT8 port)
{
	if (RT_HP_ALT_CmdNo[port] != rt_hpalt_lpm_cmd_null)
	{
		return ;
	}

	PD_HPAlt_SetVWire(port, HP_ALT_VW_OP_ONESHOT, HP_ALT_VW_INDEX_12H, HP_ALT_VW_PWR_BTN_EVENT, 0x00);
	RT_HP_ALT_CmdNo[port] = rt_hpalt_lpm_send_set_pwrbtn;
	SET_MASK(PD_User_AltMode_Info[port], PD_hpAlt_SendSetPBtn);
}

/**
 * @brief Handles the successful completion of a VDM (Vendor Defined Message) command for a given port.
 *
 * This function checks which VDM command was successfully executed for the specified port and sets the corresponding
 * status flag in the PD_User_AltMode_Info array. It then performs debug logging, clears the VDM buffer for the port,
 * and resets the command number to indicate no pending command.
 *
 * @param port The port index for which the VDM command was completed.
 *
 * Command handling:
 * - If the command was `rt_hpalt_lpm_send_discover_mode`, sets the `PD_hpAlt_DiscoverOk` flag.
 * - If the command was `rt_hpalt_lpm_send_set_config`, sets the `PD_hpAlt_SetConfigOk` flag.
 * - For other command types (`set_pwrbtn`, `set_vwire`, `get_vwire`), no additional action is taken.
 *
 * Side effects:
 * - Logs debug information using `RTKPD_RamDebug`.
 * - Clears the VDM data buffer for the port.
 * - Resets the command number for the port to `rt_hpalt_lpm_cmd_null`.
 */
void rt_pd_send_vdm_cmd_success(UINT8 port)
{
	if (RT_HP_ALT_CmdNo[port] == rt_hpalt_lpm_send_discover_mode)
	{
		SET_MASK(PD_User_AltMode_Info[port], PD_hpAlt_DiscoverOk);
	}
	else if (RT_HP_ALT_CmdNo[port] == rt_hpalt_lpm_send_set_config)
	{
		SET_MASK(PD_User_AltMode_Info[port],PD_hpAlt_SetConfigOk);
	}
	else if (RT_HP_ALT_CmdNo[port] == rt_hpalt_lpm_send_set_pwrbtn)
	{
	}
	else if (RT_HP_ALT_CmdNo[port] == rt_hpalt_lpm_send_set_vwire)
	{
	}
	else if (RT_HP_ALT_CmdNo[port] == rt_hpalt_lpm_send_get_vwire)
	{
	}

	RTKPD_RamDebug(0xA0);
	RTKPD_RamDebug(RT_HP_ALT_CmdNo[port]);
	memset((UINT8 *)&RT_HP_ALT_VDM_BUF[port], 0, sizeof(T_PD_HP_VDM_DATABUF_));
	RT_HP_ALT_CmdNo[port] = rt_hpalt_lpm_cmd_null;
}

/**
 * @brief Handles error checking for VDM (Vendor Defined Message) command transmission on the specified port.
 *
 * This function performs the following actions:
 *   1. Logs a debug code (0xE3) to RAM for diagnostic purposes.
 *   2. Logs the current VDM command number for the specified port.
 *   3. Clears the VDM data buffer for the specified port by setting it to zero.
 *   4. Resets the VDM command number for the port to the null command.
 *
 * @param port The port index for which to perform VDM command error checking.
 */
void rt_pd_send_vdm_cmd_error_chk(UINT8 port)
{
	RTKPD_RamDebug(0xE3);
	RTKPD_RamDebug(RT_HP_ALT_CmdNo[port]);
	memset((UINT8 *)&RT_HP_ALT_VDM_BUF[port], 0, sizeof(T_PD_HP_VDM_DATABUF_));
	RT_HP_ALT_CmdNo[port] = rt_hpalt_lpm_cmd_null;
}

/**
 * @brief Checks for VDM (Vendor Defined Message) command errors on the specified port.
 *
 * This function performs the following actions for the given port:
 *   - Logs a debug value (0xE4) and the current VDM command number.
 *   - Clears the VDM data buffer associated with the port.
 *   - Resets the VDM command number to the null command.
 *
 * @param port The port index to perform the error check on.
 */
void rt_pd_get_vdm_cmd_error_chk(UINT8 port)
{
	RTKPD_RamDebug(0xE4);
	RTKPD_RamDebug(RT_HP_ALT_CmdNo[port]);
	memset((UINT8 *)&RT_HP_ALT_VDM_BUF[port], 0, sizeof(T_PD_HP_VDM_DATABUF_));
	RT_HP_ALT_CmdNo[port] = rt_hpalt_lpm_cmd_null;
}

/**
 * @brief Checks if the power button has been pressed on any PD port.
 *
 * Iterates through all available PD ports and checks if the power button trigger
 * flag (PD_hpAlt_PBtnTrig) is set in the PD_User_AltMode_Info array for any port.
 *
 * @return UINT8 Returns TRUE if the power button is pressed on any port, otherwise FALSE.
 */
UINT8 RtkPDGetPowerButtonPressed(void)
{
	UINT8 power_button_pressed = FALSE, u8_pd_port;

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		if (IS_MASK_SET(PD_User_AltMode_Info[u8_pd_port], PD_hpAlt_PBtnTrig))
		{
			power_button_pressed = TRUE;
		}
	}

	return power_button_pressed;
}

/**
 * @brief Synchronizes the LED status for High Power Alternate (HP ALT) mode on the specified port.
 *
 * This function updates the LED status based on the current system power state, debug flags, and platform-specific conditions.
 * It manages the LED behavior (off, blink, breath, on) according to the power state transitions (S0, S3, S5) and debug overrides.
 * The function also handles command delays and sets virtual wire signals as needed for the LED patterns.
 *
 * @param port The port index for which to synchronize the LED status.
 *
 * @note
 * - The function returns early if the system is not in S0, S3, or S5 states, or if a command is pending.
 * - Platform-specific behavior is included for AMD platforms.
 * - LED steps are managed through the HP_ALT_LEDSTEP array, and debug overrides are handled via RT_HP_ALT_DebugLed.
 * - Virtual wire signals are set using PD_HPAlt_SetVWire for different LED patterns and power states.
 */
void PD_HPAlt_SyncLedStatus(UINT8 port)
{
	UINT8 update = 0;

	if (SystemNotS0 && SystemNotS3 && SystemNotS5)
	{
		return;
	}

	if (RT_HP_ALT_CmdNo[port] != rt_hpalt_lpm_cmd_null)
	{
		return;
	}

	ECBTemp1 = (HP_ALT_PWRState[port]);
	ECBTemp2 = (u8System_Pwr_State + u8HOST_CS_FLAG);
#if (PLATFORM_ID == AMD_PLATFORM)

	if (u8HOST_CS_FLAG)
	{
		if ((ECBTemp1 == (SYSTEM_S3 + u8HOST_CS_FLAG))
				||(ECBTemp1 == (SYSTEM_S0 + u8HOST_CS_FLAG))
		   )
		{
			// Do updated to prevent blinking.
			ECBTemp2 = ECBTemp1;
		}
	}

#endif

	// SYNC STATUS
	if ((ECBTemp1 != ECBTemp2) || RT_HP_ALT_DebugLed[port])
	{
		update = 1;

		if (!HP_ALT_LEDSTEP[port])
		{
			HP_ALT_LEDSTEP[port] = 1;
		}
	}

	if (!update && (!HP_ALT_LEDSTEP[port]))
	{
		return;
	}

	if (HP_ALT_LEDSTEP[port])
	{
		if (HP_ALT_LEDSTEP[port] == 1)
		{
			PD_ALTCmdDelay[port] = 2;
			// All off
			PD_HPAlt_SetVWire(port, HP_ALT_VW_OP_DEASSERT, HP_ALT_VW_INDEX_10H, (HP_ALT_VW_PWR_LED_ON | HP_ALT_VW_PWR_LED_PATTERN_ON | HP_ALT_VW_PWR_LED_PATTERN_SELECT), 0x00);

			if (RT_HP_ALT_DebugLed[port])
			{
				HP_ALT_LEDSTEP[port] = (RT_HP_ALT_DebugLed[port] & 0x0F);
			}
			else if (SystemIsS0)
			{
				HP_ALT_LEDSTEP[port] = 3;
			}
			else if (SystemIsS3)
			{
#if (PLATFORM_ID == AMD_PLATFORM)

				if (HP_ALT_PWRState[port] != (SYSTEM_S3 + u8HOST_CS_FLAG))
				{
					HP_ALT_LEDSTEP[port] = 3;
				}

#else
				HP_ALT_LEDSTEP[port] = 2;
#endif
			}
			else
			{
				HP_ALT_LEDSTEP[port] = 4;
			}
		}
		else if (HP_ALT_LEDSTEP[port] == 2)
		{
			// Blink
			PD_HPAlt_SetVWire(port, HP_ALT_VW_OP_ASSERT, HP_ALT_VW_INDEX_10H, (HP_ALT_VW_PWR_LED_ON | HP_ALT_VW_PWR_LED_PATTERN_ON | HP_ALT_VW_PWR_LED_PATTERN_SELECT), 0x00);

			if (RT_HP_ALT_DebugLed[port])
			{
				RT_HP_ALT_DebugLed[port] = 0;
			}
			else
			{
				HP_ALT_PWRState[port] = SYSTEM_S3;
			}

			HP_ALT_LEDSTEP[port] = 10;
		}
		else if (HP_ALT_LEDSTEP[port] == 3)
		{
			// Breath
			if (u8HOST_CS_FLAG ||(RT_HP_ALT_DebugLed[port] & 0x80))
			{
				if (RT_HP_ALT_DebugLed[port])
				{
					RT_HP_ALT_DebugLed[port] = 0;
				}
				else
				{
#if (PLATFORM_ID == AMD_PLATFORM)

					if (SystemIsS3)
					{
						HP_ALT_PWRState[port] = (SYSTEM_S3 + u8HOST_CS_FLAG);
					}
					else
					{
						HP_ALT_PWRState[port] = (SYSTEM_S0 + u8HOST_CS_FLAG);
					}

#else
					HP_ALT_PWRState[port] = (SYSTEM_S0 + u8HOST_CS_FLAG);
#endif
				}

				PD_HPAlt_SetVWire(port, HP_ALT_VW_OP_ASSERT, HP_ALT_VW_INDEX_10H, (HP_ALT_VW_PWR_LED_ON | HP_ALT_VW_PWR_LED_PATTERN_ON | HP_ALT_VW_PWR_LED_PATTERN_SELECT), 0x00);
			}
			else
			{
				// On
				if (RT_HP_ALT_DebugLed[port])
				{
					RT_HP_ALT_DebugLed[port] = 0;
				}
				else
				{
					HP_ALT_PWRState[port] = SYSTEM_S0;
				}

				PD_HPAlt_SetVWire(port, HP_ALT_VW_OP_ASSERT, HP_ALT_VW_INDEX_10H, (HP_ALT_VW_PWR_LED_ON), 0x00);
			}

			HP_ALT_LEDSTEP[port] = 10;
		}
		else if (HP_ALT_LEDSTEP[port] == 4)
		{
			// OFF
			// All off
			if (RT_HP_ALT_DebugLed[port])
			{
				RT_HP_ALT_DebugLed[port] = 0;
			}
			else
			{
				HP_ALT_PWRState[port] = SYSTEM_S5;
			}

			HP_ALT_LEDSTEP[port] = 10;
		}
		else if (HP_ALT_LEDSTEP[port] == 10)
		{
			PD_ALTCmdDelay[port] = 5;
			HP_ALT_LEDSTEP[port] = 11;
		}
		else if (HP_ALT_LEDSTEP[port] == 11)
		{
			if (u8System_Pwr_State == SYSTEM_S0)
			{
				if (u8HOST_CS_FLAG)
				{
					PD_HPAlt_SetVWire(port, HP_ALT_VW_OP_ASSERT, HP_ALT_VW_INDEX_05H, 0x00, (HP_ALT_VW_Modern_Standby));
				}
				else
				{
					PD_HPAlt_SetVWire(port, HP_ALT_VW_OP_DEASSERT, HP_ALT_VW_INDEX_05H, (HP_ALT_VW_SLP_S3|HP_ALT_VW_SLP_S4|HP_ALT_VW_SLP_S5), (HP_ALT_VW_Modern_Standby));
				}
			}
			else if (u8System_Pwr_State == SYSTEM_S3)
			{
				PD_HPAlt_SetVWire(port, HP_ALT_VW_OP_ASSERT, HP_ALT_VW_INDEX_05H, (HP_ALT_VW_SLP_S3), 0x00);
			}
			else //if (u8System_Pwr_State == SYSTEM_S5)
			{
				PD_HPAlt_SetVWire(port, HP_ALT_VW_OP_ASSERT, HP_ALT_VW_INDEX_05H, (HP_ALT_VW_SLP_S3|HP_ALT_VW_SLP_S4|HP_ALT_VW_SLP_S5), 0x00);
			}

			HP_ALT_LEDSTEP[port] = 0;
		}
	}
}

/**
 * The VDM data structure
 *	Offset(Bit)	Field		Size(Bits)	Description
 *	8			Origion		2			The origion of VDM Value Meaning
 *										0	SOP
 *										1	SOP'
 *										2	SOP''
 *										3	Reserved
 * 	10  		Reserved	6			Reserved and shall be set to zero
 *	16			VDM Header	32			VDM Header
 *	48			VDO1		32			VDO1
 *	80
 *	�K
 *	�K
 */
/**
 * @brief Processes received Vendor Defined Message (VDM) for a given port.
 *
 * This function parses and handles incoming VDM messages according to the USB Power Delivery (PD)
 * specification and HP Alternate Mode requirements. It extracts the VDM command, command type, and SVID,
 * and performs actions based on the command and SVID values, such as handling Discover Identity, Discover SVIDs,
 * Attention, Get VWire, Discover Modes, and Set Config commands.
 *
 * @param port         The PD port number on which the VDM message was received.
 * @param vdm_msg_len  The length of the received VDM message in bytes.
 * @param vdm_msg      Pointer to the buffer containing the received VDM message.
 *
 * @note
 * - Handles HP SVID and optionally DP SVID (if Support_Get_DP_Status is enabled).
 * - Updates internal state and triggers events or further PD commands as required.
 * - Assumes that vdm_msg is at least vdm_msg_len bytes long.
 */
void PD_Proc_VDMMsgReceive(UINT8 port,UINT8 vdm_msg_len,UINT8 *vdm_msg)
{
	UINT16 SVID;
	UINT8 VDMCmd;
	UINT8 VDMCmdType;
	UINT8 offset;
	offset = 1;	// byte 0 = Origion

	//4) Byte 0-3: VDM header
	//5) Byte 0 B0:B4 = command
	//					0 = Reserved, Shall Not be used
	//					1 = Discover Identity
	//					2 = Discover SVIDs
	//					3 = Discover Modes
	//					4 = Enter Mode
	//					5 = Exit Mode
	//					6 = Attention
	//					7-15 = Reserved, shall not be used
	//					16 = Set_config
	//					17 = Get_config
	//					18 = Set_vwire
	//					19 = Get_vwire
	//					20 = Set_data
	//					21 = Get_data
	// Byte 0 B6:B7 = 	Command Type
	//					00b = Initiator
	//					01b = Responder ACK
	//					10b = Responder NAK
	//					11b = Responder BUSY
	//6) Byte 4-7: VDO 0
	//7) Byte 8-11: VDO 1
	//8) ...
	VDMCmd = (vdm_msg[0 + offset] & 0x1F);
	VDMCmdType = (vdm_msg[0 + offset] & 0xC0) >> 6;
	//HP_ALT_MSG_CMDCODE_DBG = VDMCmd;
	//HP_ALT_MSG_CMDTYPE_DBG = VDMCmdType;

	//Discover Identity,Discover SVIDs
	if ((VDMCmd == pd_vdm_cmd_discover_ident)||(VDMCmd == pd_vdm_cmd_discover_svid))
	{
		//if ((VDMCmdType==pd_vdm_cmd_type_ack)&& (vdm_msg_len>4))	// Response ack
		//{
		//	SVID = vdm_msg[5]<<8;
		//	SVID+= vdm_msg[4];
		//	asPDDataS[port].SVID = SVID;
		//	if (SVID == HP_SVID)
		//	{
		//		PD_SetProcEvent(OEM_GET_HP_ALT_MODE_STATUSPORT0+0x10*port,0);
		//	}
		//}
	}
	else
	{
		//Attention
		SVID = (vdm_msg[3 + offset] << 8);
		SVID += vdm_msg[2 + offset];
		//HP_ALT_MSG_SVID_DBG = SVID;

		if (SVID == HP_SVID)
		{
			if (VDMCmd == pd_vdm_cmd_attention)
			{
				if (((vdm_msg[1 + offset] & 0x81) == 0x81))
				{
					// Send Get VWire
					if (RT_HP_ALT_CmdNo[port] != rt_hpalt_lpm_cmd_null)
					{
						RTKPD_RamDebug(0xee);
						RTKPD_RamDebug(0xe1);
					}

					PD_HPAlt_GetVWire(port);
				}
			}
			else if (VDMCmd == pd_vdm_cmd_get_vwire)
			{
				if ((VDMCmdType == pd_vdm_cmd_type_busy))
				{
					if (RT_HP_ALT_CmdNo[port] != rt_hpalt_lpm_cmd_null)
					{
						RTKPD_RamDebug(0xee);
						RTKPD_RamDebug(0xe2);
					}

					// Send Get VWire
					PD_HPAlt_GetVWire(port);
				}
				else if ((VDMCmdType == pd_vdm_cmd_type_ack))
				{
					// Chk VDM VWire Msg
					if (vdm_msg_len > 8)
					{
						PD_HPAlt_ChkVWMsg(port, &vdm_msg[4 + offset]);
					}
				}
			}
			else if (VDMCmd == pd_vdm_cmd_discover_modes)
			{
				if ((VDMCmdType == pd_vdm_cmd_type_ack))
				{
					asPDDataS[port].bdbg1++;
					/* To disable WA (enter ALT mode) after received
					    discover_modes by RTK vendor request. [BGN]
					*/
					// UsbcHpAltSetModeEnter(port);
					// [END]
					SET_MASK(PD_User_AltMode_Info[port], PD_hpAlt_DiscoverOk);
				}
			}
			else if (VDMCmd == pd_vdm_cmd_set_config)
			{
				if ((VDMCmdType == pd_vdm_cmd_type_ack))
				{
					SET_MASK(PD_User_AltMode_Info[port], PD_hpAlt_SetConfigOk);
				}
			}

#if Support_Get_DP_Status

			if (SVID == DP_SVID)
			{
				if (VDMCmd == pd_vdm_cmd_attention)
				{
					// Check HPD high
					if (((vdm_msg[4 + offset] & 0x81) == 0x81))
					{
						SET_MASK(asPDDataS[port].PD_DP_Status, Port_DP_HPD);
					}
					else
					{
						CLEAR_MASK(asPDDataS[port].PD_DP_Status, Port_DP_HPD);
					}
				}
			}

#endif  // Support_Get_DP_Status
		}
	}
}

/**
 * @brief Checks and processes a Virtual Wire (VW) message for HP Alternate Mode.
 *
 * This function validates and interprets a received VW message for the specified port.
 * It checks if the message is addressed to the correct device and processes power button
 * events (press/release) based on the message content. The function updates the
 * PD_User_AltMode_Info status accordingly.
 *
 * @param port The port number (0 or 1) to check the message for.
 * @param vw_msg Pointer to the VW message buffer (expected to be at least 8 bytes).
 *
 * Message Format (vw_msg):
 *   vw_msg[0]: Device Address (low byte)
 *   vw_msg[1]: Device Address (high byte)
 *   vw_msg[2]: Device Address (bits 16-17)
 *   vw_msg[3]: VDO count (bits 20-22)
 *   vw_msg[4]: Operation (bits 3:0)
 *   vw_msg[5]: Virtual wire index
 *   vw_msg[6]: Data (low byte)
 *   vw_msg[7]: Data (high byte)
 *
 * Power Button Event:
 *   - If vw_msg[5] == HP_ALT_VW_INDEX_12H and HP_ALT_VW_PWR_BTN_EVENT bit is set in vw_msg[6]:
 *     - vw_msg[4] == 0x01: Power button released (clear trigger)
 *     - vw_msg[4] == 0x02: Power button pressed (set trigger)
 *     - Otherwise: clear trigger
 */
void PD_HPAlt_ChkVWMsg(UINT8 port,UINT8 *vw_msg)
{
	/**
	PD_rdVWire_MSG[0]: DevAddr & 0xFF);		// Addr
	PD_rdVWire_MSG[1]: (DevAddr & 0xFF00) >> 8);
	PD_rdVWire_MSG[2]: (DevAddr & 0x030000) >> 16);
	PD_rdVWire_MSG[3]: ((vdoCnt&0x07)<<4);	//	BIT 20 ~ BIT 22
	PD_rdVWire_MSG[4]: b[3:0]: Operation
	PD_rdVWire_MSG[5]: Virual wire index
	PD_rdVWire_MSG[6]: Low byte of Data
	PD_rdVWire_MSG[7]: High byte of Data
	**/
	/**
	b[0]: Power Button
	**/
	if ((port == 0) && (vw_msg[0] != HPALT_AM1_ADDR))	{ return; }

	if ((port == 1) && (vw_msg[0] != HPALT_AM2_ADDR))	{ return; }

	if ((vw_msg[5] == HP_ALT_VW_INDEX_12H) && IS_MASK_SET(vw_msg[6], HP_ALT_VW_PWR_BTN_EVENT))
	{
		switch (vw_msg[4])
		{
		case 0x01: //Power button is released
			CLEAR_MASK(PD_User_AltMode_Info[port], PD_hpAlt_PBtnTrig);
			break;

		case 0x02: // Power button pressed
			SET_MASK(PD_User_AltMode_Info[port], PD_hpAlt_PBtnTrig);
			break;

		default:
			CLEAR_MASK(PD_User_AltMode_Info[port], PD_hpAlt_PBtnTrig);
			break;
		}
	}
}

#endif

