/*
 * TITLE: OEM_PS2.C - PS/2 interface access function code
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
#define DEBUG_EC_PS2			FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_PS2)
	#define ECPS2_RamDebug(x)		RamDebug(x)
#else
	#define ECPS2_RamDebug(x)   	{}
#endif

#ifdef ITPD_DRIVER_ACK_SUPPORT
/**
 * @brief Handles PS/2 mouse driver commands and responses.
 *
 * This function processes commands sent from the host to the embedded controller (EC)
 * for a PS/2 mouse device. It interprets various PS/2 protocol commands (such as setting
 * resolution, sampling rate, enabling/disabling data reporting, etc.), updates internal
 * state variables accordingly, and prepares appropriate response bytes to be sent back
 * to the host.
 *
 * The function also manages command acknowledgment counters and handles special cases
 * such as device reset, status requests, and device ID queries. It supports both single
 * and multi-byte command responses as required by the PS/2 protocol.
 *
 * Conditional compilation is used to optionally include handling for non-touchpad-only
 * configurations, including device plug-out detection and PS/2 inhibit timing.
 *
 * Note: The function is currently disabled by a preprocessor directive (#if 0).
 */
void Hook_ECRespondtoMouseDriver(void)
{
#if 0
	UINT8 ack,ack1,ack2,ack3;
	Cmd_A8();
	ResetMSPendingData();
	SetPS2CmdACKCounter(0);
	MSPendingRXCount = 0x00;
	MSPendingTXCount = 0x00;
	ack = 0x00;
	ack1 = 0x00;
	ack2 = 0x00;
	ack3 = 0x00;

	if (AUX2ByteCommand)
	{
		if (TPResolution == 0xFF)
		{
			TPResolution = KBHIData;
		}
		else if (TPSamplingRate == 0xFF)
		{
			TPSamplingRate = KBHIData;
		}

		AUX2ByteCommand = 0;
		ack=0xFA;
		MS_DataToHost(ack);
		return;
	}

	switch (KBHIData)
	{
	case 0xE8:          // Set Resolution (2 byte)
		TPResolution = 0xFF;
		AUX2ByteCommand=1;
		ack = 0xFA;
		break;

	case 0xF3:          // Set Sampling Rate (2 byte)
		TPSamplingRate = 0xFF;
		AUX2ByteCommand=1;
		ack = 0xFA;
		break;

	case 0xF4:          // Enable Data Reporting
		SET_MASK(E9StatusByte1, Device_Enable);
		MouseDriverIn = 1;
		ack = 0xFA;
		break;

	case 0xF5:          // Disable Data Reporting
		CLEAR_MASK(E9StatusByte1, Device_Enable);
		MouseDriverIn = 0;
		ack = 0xFA;
		break;

	case 0xE6:          // Set Scaling 1:1
		CLEAR_MASK(E9StatusByte1, Device_Scaling);
		ack = 0xFA;
		break;

	case 0xE7:          // Set Scaling 2:1
		SET_MASK(E9StatusByte1, Device_Scaling);
		ack = 0xFA;
		break;

	case 0xEA:          // Set Stream Mode
		CLEAR_MASK(E9StatusByte1, Device_Mode);
		ack = 0xFA;
		break;

	case 0xEC:          // Reset Wrap Mode
		ack = 0xFA;
		break;

	case 0xF0:          // Set Remote Mode
		SET_MASK(E9StatusByte1, Device_Mode);
		ack = 0xFA;
		break;

	case 0xF6:          // Set Defaults
		TPSamplingRate=100;
		TPResolution=2;
		CLEAR_MASK(E9StatusByte1, Device_Mode);
		ack = 0xFA;
		break;

	case 0xE9:          // Status Request
		ack = 0xFA;
		ack1 = E9StatusByte1;
		ack2 = TPResolution;
		ack3 = TPSamplingRate;
		break;

	case 0xF2:          // Get Device ID
		ack = 0xFA;
		ack1 = 0x00;    // Always report 3byte device for driver
		MS_DRIVER_TYPE=0x00;
		break;

	case 0xEE:          // Set Wrap Mode
		ack = 0xFA;
		break;

	case 0xEB:          // Read Data
	case 0xFE:          // Resend
		break;

	case 0xFF:
		TPSamplingRate=100;
		TPResolution=2;
		E9StatusByte1=0x00;
		MouseDriverIn = 0;
		MULPX_Multiplex = 0;        // Disable Activate Multiplex mode
		ack = 0xFA;
		ack1 = 0xAA;
		ack2 = 0x00;
		break;

	default:                        // Invalid command
		break;
	}

	switch (KBHIData)
	{
	case 0xFF : /* Reset command */
		SetPS2CmdACKCounter(3);
		break;

	case 0xF2 : /* Read ID command */
		SetPS2CmdACKCounter(2);
		break;

	case 0xE9 : /* Read status cmmand */
		SetPS2CmdACKCounter(4);
		break;

	default :   /* Other commands */
		SetPS2CmdACKCounter(1);
		break;
	}

	switch (TPACKCounter)
	{
	case 0x01 :
		MS_DataPending(ack);
		break;

	case 0x02 :
		MS_DataPending(ack);
		MS_DataPending(ack1);
		break;

	case 0x03 :
		MS_DataPending(ack);
		MS_DataPending(ack1);
		MS_DataPending(ack2);
		break;

	case 0x04 :
		MS_DataPending(ack);
		MS_DataPending(ack1);
		MS_DataPending(ack2);
		MS_DataPending(ack3);
		break;
	}

#if (!TouchPad_only)

	if (ECSendtoAUXFlag)
	{
		if (WaitPS2DeviceACK(AUX_SCAN_INDEX)==0x01)
		{
			AUXDevicePlugOutClearVariables();
		}
	}

	SetPS2InhibitTime(InactiveTime);
	ClaerPS2IFPendingEvent();
	AUX_SCAN_INDEX_HS = 0x00;
#endif
#endif
}
#endif


#if (PS2_interface)
/**
 * @brief Hook function to handle PS/2 service events.
 *
 * This function is intended to be called when a PS/2 event occurs on a specific channel.
 * It can be used to process or handle incoming PS/2 data.
 *
 * @param ps2_channel The PS/2 channel identifier.
 * @param ps2_data    The data received from the PS/2 device.
 */
void Hook_service_ps2(BYTE ps2_channel, BYTE ps2_data)
{
}

/**
 * @brief Disables PS/2 Port 0 by invoking the DisablePS2Port_0 function.
 *
 * This function serves as a hook to disable the PS/2 port 0, typically used for
 * keyboard or mouse connections. It calls the underlying DisablePS2Port_0 function
 * to perform the actual hardware operation.
 */
void Hook_DisablePS2Port_0(void)
{
	DisablePS2Port_0();
}

/**
 * @brief Enables the PS/2 port 0 by calling the underlying hardware-specific function.
 *
 * This function acts as a hook to enable PS/2 port 0, typically used for
 * initializing or re-enabling the PS/2 interface on the hardware.
 * It delegates the actual enabling process to the EnablePS2Port_0() function.
 */
void Hook_EnablePS2Port_0(void)
{
	EnablePS2Port_0();
}
#endif

/**
 * @brief Hook function for low-level touchpad-only operations.
 *
 * This function is intended to be used as a hook for handling
 * low-level operations specific to touchpad-only scenarios.
 * Currently, it is implemented as an empty stub and can be
 * customized as needed.
 */
void Hook_TPOnlyLowLevelFunc(void)
{
}

#ifdef Hook_Func_DisablePS2     // For internal TB disable
/**
 * @brief Determines whether the internal touchpad (TB) should be enabled or disabled.
 *
 * This function checks the project configuration and system event status to decide
 * if the internal touchpad should be enabled or disabled.
 *
 * @return BYTE Returns InternalTB_Enable or InternalTB_Disable based on the following:
 *         - For TouchPad-only projects: Returns InternalTB_Disable if the lid event is set (evt_lid),
 *           otherwise returns InternalTB_Enable.
 *         - For other projects: Always returns InternalTB_Enable.
 */
BYTE Hook_DisableInternalTB(void)
{
	BYTE result;
#if (TouchPad_only)                 // For Touchpad only project.
	result = InternalTB_Enable;     // return internal tb enable or disable here by condition.

	if (IS_MASK_SET(u8EVENT_STATUS,evt_lid))
	{
		result = InternalTB_Disable;
	}

#else
	result = InternalTB_Enable;     // Always return Internal TB is Enabled here.
#endif
	return (result);
}
#endif

/**
 * @brief Controls the state of the Touchpad (TP) and Touchscreen (TS) based on lid and system events.
 *
 * This function manages delayed enable/disable actions for the touchpad and touchscreen.
 * It decrements delay counters (`u8LidDly_Ctrl_TP` for the touchpad and `u8LidDly_Ctrl_TS` for the touchscreen)
 * and, when the counters reach zero, performs the appropriate hardware control actions depending on the
 * system state and event status.
 *
 * Touchpad (TP) control:
 * - If the system is in S0 state and the lid event is set, enables TP wake and marks the TP data as sent.
 * - If the lid event is not set and the KBC disable event is clear, enables TP wake and clears the TP data sent flag.
 *
 * Touchscreen (TS) control:
 * - If the system is in S0 state and the lid event is set, powers off the touchscreen and disables it.
 * - If the lid event is not set, powers on the touchscreen and enables it.
 *
 * The function assumes the existence of macros/functions for hardware control and bit manipulation:
 * - TP_DISABLE_ON(), TP_DISABLE_OFF(),
 * - IS_MASK_SET(), IS_MASK_CLEAR(), SET_MASK(), CLEAR_MASK()
 *
 * Global variables used:
 * - u8LidDly_Ctrl_TP: Delay counter for touchpad control.
 * - u8LidDly_Ctrl_TS: Delay counter for touchscreen control.
 * - u8EVENT_STATUS, u8KBTP_MISC1, u8PLATFORM_MISC: Status and control registers/variables.
 * - SystemIsS0: Indicates if the system is in S0 (working) state.
 * - evt_lid, evt_kbc_disable, tpd_send_ok, touch_screen_en: Bit masks for event/status flags.
 */
void ECControlTP(void)		// [CHECKED]
{
	if (u8LidDly_Ctrl_TP)
	{
		u8LidDly_Ctrl_TP--;

		if (!u8LidDly_Ctrl_TP)
		{
			if (SystemIsS0)
			{
				if (IS_MASK_SET(u8EVENT_STATUS, evt_lid))
				{
					TP_DISABLE_ON();							//enable TP wake
					SET_MASK(u8KBTP_MISC1, tpd_send_ok);		//0: already send
				}
				else if (IS_MASK_CLEAR(u8EVENT_STATUS, evt_kbc_disable))
				{
					TP_DISABLE_OFF();							//enable TP wake
					CLEAR_MASK(u8KBTP_MISC1, tpd_send_ok);		//0: already send
				}
			}
		}
	}

	if (u8LidDly_Ctrl_TS)
	{
		u8LidDly_Ctrl_TS--;

		if (!u8LidDly_Ctrl_TS)
		{
			if (SystemIsS0)
			{
				if (IS_MASK_SET(u8EVENT_STATUS, evt_lid))
				{
					TS_EN_OFF();
					CLEAR_MASK(u8PLATFORM_MISC, touch_screen_en);
				}
				else
				{
					TS_EN_ON();
					SET_MASK(u8PLATFORM_MISC, touch_screen_en);
				}
			}
		}
	}

#ifdef MonitorEMU_TS_ON_OFF

	if (SystemIsS0 && (u8LidDly_Ctrl_TS == 0))
	{
		if (EMU_LID_HI() && IS_MASK_CLEAR(u8PLATFORM_MISC,touch_screen_en))
		{
			TS_EN_ON();
			SET_MASK(u8PLATFORM_MISC, touch_screen_en);
		}
		else if (EMU_LID_LO() && IS_MASK_SET(u8PLATFORM_MISC,touch_screen_en))
		{
			TS_EN_OFF();
			CLEAR_MASK(u8PLATFORM_MISC, touch_screen_en);
		}
	}

#endif
}

#if (PS2_interface)

/**
 * @brief Checks and handles PS/2 device state during S3 (suspend) or related power states.
 *
 * This function determines if the system is in the S3 (suspend to RAM) state and performs
 * appropriate actions for the PS/2 device on the specified channel. If the internal touchpad
 * is disabled, it clears pending touchpad data and sets the wake source. Otherwise, it sets
 * the PS/2 channel to receive mode. The function also handles AMD Modern Standby S3 scenarios.
 *
 * @param channel The PS/2 channel to check and handle.
 * @return TRUE if the system is in S3 or the host control flag is set (AMD Modern Standby S3),
 *         otherwise FALSE.
 */
BYTE oem_check_ps2_in_Sx(BYTE channel)
{
#if 0

	if (SystemIsS3 || SystemIsDS3)         // S3
	{
		/*
		#ifdef HP_GSensor
				if (IS_MASK_CLEAR(u8EVENT_STATUS, evt_lid) && (IS_MASK_CLEAR(GS_Status2,TabletMode) && IS_MASK_CLEAR(KBTPMISC2, KBDisableByUnKnowAngle)) && (GSTabletStatusCnt == 0)) // LID open
		#else
				if (IS_MASK_CLEAR(u8EVENT_STATUS, evt_lid) && IS_MASK_CLEAR(KBTPMISC2, KBDisableByUnKnowAngle)) // LID open
		#endif
		*/
		if (IS_MASK_CLEAR(u8EVENT_STATUS, evt_lid) && IS_MASK_CLEAR(KBTPMISC2, KBDisableByUnKnowAngle)) // LID open
			//moMo [Add] 20141121_1-
			//moMo [Add] 20150630_2-
		{
			PowerOffClearTPPendingData();
			SET_MASK(u8SYS_WAKE_SOURCE, tpd_wake);
			WakeUpReasonFIFO(u8SYS_WAKE_SOURCE);
#ifdef AMD_MODERN_STANDBY_S3
			PulseSBPowerButton(T_MS_WAKE);
#endif
		}
		else
		{
			*asPS2Struct[channel].ps2ctrl=PS2_ReceiveMode;
			SET_MASK(*asPS2Struct[channel].ps2ier, asPS2Struct[channel].ctrlbit);
		}

		return TRUE;
	}

#endif

	if (SystemIsS3)		    // S3
	{
		if (Hook_DisableInternalTB() == InternalTB_Disable)
		{
			PowerOffClearTPPendingData();
			SET_MASK(u8SYS_WAKE_SOURCE, tpd_wake);
			WakeUpReasonFIFO(u8SYS_WAKE_SOURCE);
		}
		else
		{
			PS2ReceiveMode_OneChannel(channel, 0x00);
		}

		return TRUE;
	}

#ifdef AMD_MODERN_STANDBY_S3

	if (u8HOST_CS_FLAG)
	{
		return TRUE;
	}

#endif
	return FALSE;
}


/**
 * @brief Detects and sets the touchpad vendor type by sending specific command sequences
 *        to the PS/2 port and reading the responses.
 *
 * This function checks the current touchpad vendor identifier (`u8TPD_Vendor`).
 * If it is unset (0), it sends a series of PS/2 commands to the touchpad to
 * determine the vendor. The detection process is as follows:
 *
 * 1. Sends a sequence of 0xE8 and 0x00 commands, followed by 0xE9, and reads three response bytes.
 *    - If the second response byte (`ITempB02`) is 0x47, the vendor is Synaptics.
 *    - If the second response byte is 0xCC, the vendor is Cypress.
 * 2. If the vendor is not Synaptics or Cypress, sends three 0xE6 commands and 0xE9, then reads responses.
 *    - If the second response byte is 0x03, the vendor is ELAN.
 * 3. If the vendor is still unidentified, sends three 0xE7 commands and 0xE9, then reads responses.
 *    - The first response byte (`ITempB01`) is used as the vendor code (0x73 for ALPS).
 *
 * The function updates `u8TPD_Vendor` with the detected vendor code.
 *
 * @note This function assumes that the PS/2 communication functions (`Send2PortNWait`,
 *       `bExtAUXTimeOutCheck`, etc.) and related variables are properly defined elsewhere.
 * @note Vendor codes:
 *       - 0x47: Synaptics
 *       - 0xCC: Cypress
 *       - 0x03: ELAN
 *       - 0x73: ALPS
 */
void ChkTouchpadVendor()
{
	if (u8TPD_Vendor==0)
	{
		Send2PortNWait(0x00,0xE8,1);
		Send2PortNWait(0x00,0x00,1);
		Send2PortNWait(0x00,0xE8,1);
		Send2PortNWait(0x00,0x00,1);
		Send2PortNWait(0x00,0xE8,1);
		Send2PortNWait(0x00,0x00,1);
		Send2PortNWait(0x00,0xE8,1);
		Send2PortNWait(0x00,0x00,1);
		Send2PortNWait(0x00,0xE9,1);
		*asPS2Struct[0x00].ps2ctrl=PS2_ReceiveMode;  // Get Last ACK by bytecunt

		if (!bExtAUXTimeOutCheck(0x00,PS2_Receive_Mode))
		{
			ITempB01=PS2IFAck;
		}

		*asPS2Struct[0x00].ps2ctrl=PS2_ReceiveMode;  // Get Last ACK by bytecunt

		if (!bExtAUXTimeOutCheck(0x00,PS2_Receive_Mode))
		{
			ITempB02=PS2IFAck;
		}

		*asPS2Struct[0x00].ps2ctrl=PS2_ReceiveMode;  // Get Last ACK by bytecunt

		if (!bExtAUXTimeOutCheck(0x00,PS2_Receive_Mode))
		{
			ITempB03=PS2IFAck;
		}

		if (ITempB02==0x47||ITempB02==0xCC)
		{
			u8TPD_Vendor=ITempB02;  //0x47:Synaptics, 0xCC:Cypress
		}

		if (ITempB02!=0x47&&ITempB02!=0xCC)
		{
			Send2PortNWait(0x00,0xE6,1);
			Send2PortNWait(0x00,0xE6,1);
			Send2PortNWait(0x00,0xE6,1);
			Send2PortNWait(0x00,0xE9,1);
			*asPS2Struct[0x00].ps2ctrl=PS2_ReceiveMode;  // Get Last ACK by bytecunt

			if (!bExtAUXTimeOutCheck(0x00,PS2_Receive_Mode))
			{
				ITempB01=PS2IFAck;
			}

			*asPS2Struct[0x00].ps2ctrl=PS2_ReceiveMode;  // Get Last ACK by bytecunt

			if (!bExtAUXTimeOutCheck(0x00,PS2_Receive_Mode))
			{
				ITempB02=PS2IFAck;
			}

			*asPS2Struct[0x00].ps2ctrl=PS2_ReceiveMode;  // Get Last ACK by bytecunt

			if (!bExtAUXTimeOutCheck(0x00,PS2_Receive_Mode))
			{
				ITempB03=PS2IFAck;
			}

			u8TPD_Vendor=ITempB02;  //0x03:ELAN
		}

		if (ITempB02!=0x47&&ITempB02!=0xCC&&ITempB02!=0x03)
		{
			Send2PortNWait(0x00,0xE7,1);
			Send2PortNWait(0x00,0xE7,1);
			Send2PortNWait(0x00,0xE7,1);
			Send2PortNWait(0x00,0xE9,1);
			*asPS2Struct[0x00].ps2ctrl=PS2_ReceiveMode;  // Get Last ACK by bytecunt

			if (!bExtAUXTimeOutCheck(0x00,PS2_Receive_Mode))
			{
				ITempB01=PS2IFAck;
			}

			*asPS2Struct[0x00].ps2ctrl=PS2_ReceiveMode;  // Get Last ACK by bytecunt

			if (!bExtAUXTimeOutCheck(0x00,PS2_Receive_Mode))
			{
				ITempB02=PS2IFAck;
			}

			*asPS2Struct[0x00].ps2ctrl=PS2_ReceiveMode;  // Get Last ACK by bytecunt

			if (!bExtAUXTimeOutCheck(0x00,PS2_Receive_Mode))
			{
				ITempB03=PS2IFAck;
			}

			u8TPD_Vendor=ITempB01;  //0x73:ALPS
		}
	}
}

#endif

