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

// ----------------------------------------------------------------------------
// To define "Hook_ECACKMouseDriver" is necessary
// If define "Hook_ECACKMouseDriver" EC firmware need Respond mouse driver
//  via Hook_ECRespondtoMouseDriver function
// ----------------------------------------------------------------------------
#ifdef ITPD_DRIVER_ACK_SUPPORT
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
// ----------------------------------------------------------------------------
// Hook kernel service_ps2 function
// ----------------------------------------------------------------------------
void Hook_service_ps2(BYTE ps2_channel, BYTE ps2_data)
{
}

// ----------------------------------------------------------------------------
// Disable port 0 ( send 0xF5 command to device)
// ----------------------------------------------------------------------------
void Hook_DisablePS2Port_0(void)
{
	DisablePS2Port_0();
}



// ----------------------------------------------------------------------------
// Enable port 0 ( send 0xF4 command to device)
// ----------------------------------------------------------------------------
void Hook_EnablePS2Port_0(void)
{
	EnablePS2Port_0();
}
#endif


// ----------------------------------------------------------------------------
//
// ----------------------------------------------------------------------------
void Hook_TPOnlyLowLevelFunc(void)
{
}

#ifdef Hook_Func_DisablePS2     // For internal TB disable
//*****************************************************************************
// Hook function for disabling/enabling internal TB.
//
//  parameter :
//      none
//
//  return :
//      InternalTB_Disable : Internal TB is disabled.
//      InternalTB_Enable  : Internal TB is Enabled.
//
//  Note : Always return "InternalTB_Enable" if you don't understand the
//          the use of this function.
//
//*****************************************************************************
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
					TS_PWR_OFF();
					CLEAR_MASK(u8PLATFORM_MISC, touch_screen_en);
				}
				else
				{
					TS_PWR_ON();
					SET_MASK(u8PLATFORM_MISC, touch_screen_en);
				}
			}
		}
	}
}




#if (PS2_interface)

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

// ----------------------------------------------------------------------------
//
// ----------------------------------------------------------------------------

/*
 * Read Touchpad Vendor ID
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

