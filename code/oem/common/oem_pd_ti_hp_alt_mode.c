/*
 * TITLE: OEM_PDTI_HP_ALT_MODE.C - HP ALT MODE function of TI PD IC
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
#define DEBUG_TIPDFW            FALSE

/*-----------------------------------------------------------------------------
 * Depends on parameter definition
 *---------------------------------------------------------------------------*/
#if DEBUG_TIPDFW
	#define TIAlt_RamDebug(x)		RamDebug(x)
#else
	#define TIAlt_RamDebug(x)		{}
#endif

#if ((TYPEC_PD_TYPE & TI_PD) && HP_ALT_MODE_SUPPORT)

#define HPALT_AM1_ADDR  0x08	/* The root HOOK address for PD1 */
#define HPALT_AM2_ADDR  0x09	/* The root HOOK address for PD2 */
#define HPALT_BC_ADDR   0x3FFFF /* Broadcast from host */
#define HPALT_HOST_ADDR 0x00    /* To the host */

/*
 * Refer dcoument "HP Alt Mode - ODM Training" [BEGIN]
 */
const UINT8 HPALT_SetConfig[PD_PortAll][8] =
{
	{
		0x10,   /** Set_config **/
		0x81,
		0xF0,
		0x03,
		//-----------------
		(HPALT_AM1_ADDR & 0xFF),
		((HPALT_AM1_ADDR & 0xFF00) >> 8),
		(0x00 + ((HPALT_AM1_ADDR & 0x0F0000) >> 16)),  /** VDO_Cnt = 0 **/
		0x00
		//-----------------
	},
#if (PD_PortAll >= 2)
	{
		0x10,   /** Set_config **/
		0x81,
		0xF0,
		0x03,
		//-----------------
		(HPALT_AM2_ADDR & 0xFF),
		((HPALT_AM2_ADDR & 0xFF00) >> 8),
		(0x00 + ((HPALT_AM2_ADDR & 0x0F0000) >> 16)),  /** VDO_Cnt = 0 **/
		0x00
		//-----------------
	},
#endif
};

const UINT8 HPALT_GetVWire_Attention[PD_PortAll][8] =
{
	{
		0x06,   /** Get_vwire_Attention **/
		0x81,
		0xF0,
		0x03,
		//-----------------
		(HPALT_AM1_ADDR & 0xFF),
		((HPALT_AM1_ADDR & 0xFF00) >> 8),
		(0x00 + ((HPALT_AM1_ADDR & 0x0F0000) >> 16)),  /** VDO_Cnt = 0 **/
		0x00
		//-----------------
	},
#if (PD_PortAll >= 2)
	{
		0x06,   /** Get_vwire_Attention **/
		0x81,
		0xF0,
		0x03,
		//-----------------
		(HPALT_AM2_ADDR & 0xFF),
		((HPALT_AM2_ADDR & 0xFF00) >> 8),
		(0x00 + ((HPALT_AM2_ADDR & 0x0F0000) >> 16)),  /** VDO_Cnt = 0 **/
		0x00
		//-----------------
	},
#endif
};

const UINT8 HPALT_GetVWire[PD_PortAll][8] =
{
	{
		0x13,   /** Get_vwire **/
		0x81,
		0xF0,
		0x03,
		//-----------------
		(HPALT_AM1_ADDR & 0xFF),
		((HPALT_AM1_ADDR & 0xFF00) >> 8),
		(0x00 + ((HPALT_AM1_ADDR & 0x0F0000) >> 16)),  /** VDO_Cnt = 0 **/
		0x00,
		//-----------------
	},
#if (PD_PortAll >= 2)
	{
		0x13,   /** Get_vwire **/
		0x81,
		0xF0,
		0x03,
		//-----------------
		(HPALT_AM2_ADDR & 0xFF),
		((HPALT_AM2_ADDR & 0xFF00) >> 8),
		(0x00 + ((HPALT_AM2_ADDR & 0x0F0000) >> 16)),  /** VDO_Cnt = 0 **/
		0x00,
		//-----------------
	},
#endif
};

const UINT8 HPALT_GetVWire_Busy[4] =
{
	0xD3,   /** Busy **/
	0x81,
	0xF0,
	0x03,
};

const UINT8 HPALT_SetVWire_PWRLED_Breath_Blink_Off[] =
{
	0x12,   /** Set_vwire **/
	0x81,
	0xF0,
	0x03,
	//-----------------
	(HPALT_BC_ADDR & 0xFF),
	((HPALT_BC_ADDR & 0xFF00) >> 8),
	(0x10 + ((HPALT_BC_ADDR & 0x0F0000) >> 16)),  /** VDO_Cnt = 1 **/
	0x00,
	//-----------------
	0x01,   /** De-assert **/
	0x10,   /** Virual wire index = 0x10 **/
	0x20,   /** BIT5: Power LED breathe/blink on/off  **/
	0x00,
	//-----------------
};

const UINT8 HPALT_SetVWire_PWRLED_Off[] =
{
	0x12,   /** Set_vwire **/
	0x81,
	0xF0,
	0x03,
	//-----------------
	(HPALT_BC_ADDR & 0xFF),
	((HPALT_BC_ADDR & 0xFF00) >> 8),
	(0x10 + ((HPALT_BC_ADDR & 0x0F0000) >> 16)),  /** VDO_Cnt = 1 **/
	0x00,
	//-----------------
	0x01,   /** De-assert **/
	0x10,   /** Virual wire index = 0x10 **/
	0x30,   /** BIT4: Power LED on/off, BIT5: Power LED breathe/blink on/off  **/
	0x00,
	//-----------------
};

const UINT8 HPALT_SetVWire_PWRLED_On[] =
{
	0x12,   /** Set_vwire **/
	0x81,
	0xF0,
	0x03,
	//-----------------
	(HPALT_BC_ADDR & 0xFF),
	((HPALT_BC_ADDR & 0xFF00) >> 8),
	(0x10 + ((HPALT_BC_ADDR & 0x0F0000) >> 16)),  /** VDO_Cnt = 1 **/
	0x00,
	//-----------------
	0x02,   /** Assert **/
	0x10,   /** Virual wire index = 0x10 **/
	0x10,   /** BIT4: Power LED on/off  **/
	0x00,
	//-----------------
};

#if (HP_S3_PWRLED_DIM)
#if (S3_PWRLED_BREATH_SUPPORT)
const UINT8 HPALT_SetVWire_PWRLED_Breath_On[] =
{
	0x12,   /** Set_vwire **/
	0x81,
	0xF0,
	0x03,
	//-----------------
	(HPALT_BC_ADDR & 0xFF),
	((HPALT_BC_ADDR & 0xFF00) >> 8),
	(0x10 + ((HPALT_BC_ADDR & 0x0F0000) >> 16)),  /** VDO_Cnt = 1 **/
	0x00,
	//-----------------
	0x02,   /** Assert **/
	0x10,   /** Virual wire index = 0x10 **/
	0x60,   /** BIT5: Power LED breathe/blink on/off, BIT6: Power breathe/blink select 1=Breathe 0=Blink **/
	0x00,
	//-----------------
};
#else
const UINT8 HPALT_SetVWire_PWRLED_Select_Blink[] =
{
	0x12,   /** Set_vwire **/
	0x81,
	0xF0,
	0x03,
	//-----------------
	(HPALT_BC_ADDR & 0xFF),
	((HPALT_BC_ADDR & 0xFF00) >> 8),
	(0x10 + ((HPALT_BC_ADDR & 0x0F0000) >> 16)),  /** VDO_Cnt = 1 **/
	0x00,
	//-----------------
	0x01,   /** De-assert **/
	0x10,   /** Virual wire index = 0x10 **/
	0x40,   /** BIT6: Power breathe/blink select 1=Breathe 0=Blink **/
	0x00,
	//-----------------
};

const UINT8 HPALT_SetVWire_PWRLED_Blink_On[] =
{
	0x12,   /** Set_vwire **/
	0x81,
	0xF0,
	0x03,
	//-----------------
	(HPALT_BC_ADDR & 0xFF),
	((HPALT_BC_ADDR & 0xFF00) >> 8),
	(0x10 + ((HPALT_BC_ADDR & 0x0F0000) >> 16)),  /** VDO_Cnt = 1 **/
	0x00,
	//-----------------
	0x02,   /** Assert **/
	0x10,   /** Virual wire index = 0x10 **/
	0x20,   /** BIT5: Power LED breathe/blink on/off **/
	0x00,
	//-----------------
};
#endif
#endif

const UINT8 HPALT_SetVWire_System_S0[] =
{
	0x12,   /** Set_vwire **/
	0x81,
	0xF0,
	0x03,
	//-----------------
	(HPALT_BC_ADDR & 0xFF),
	((HPALT_BC_ADDR & 0xFF00) >> 8),
	(0x10 + ((HPALT_BC_ADDR & 0x0F0000) >> 16)),  /** VDO_Cnt = 1 **/
	0x00,
	//-----------------
	0x01,   /** De-assert **/
	0x05,   /** Virual wire index = 0x10 **/
	0x07,   /** BIT0: SLP_S3, BIT1: SLP_S4, BIT2: SLP_S5 **/
	0x01,	/** BIT8: ModernStandby **/
	//-----------------
};

const UINT8 HPALT_SetVWire_System_S5[] =
{
	0x12,   /** Set_vwire **/
	0x81,
	0xF0,
	0x03,
	//-----------------
	(HPALT_BC_ADDR & 0xFF),
	((HPALT_BC_ADDR & 0xFF00) >> 8),
	(0x10 + ((HPALT_BC_ADDR & 0x0F0000) >> 16)),  /** VDO_Cnt = 1 **/
	0x00,
	//-----------------
	0x02,   /** Assert **/
	0x05,   /** Virual wire index = 0x05 **/
	0x07,   /** BIT0: SLP_S3, BIT1: SLP_S4, BIT2: SLP_S5 **/
	0x00,
	//-----------------
};

const UINT8 HPALT_SetVWire_System_MS[] =
{
	0x12,   /** Set_vwire **/
	0x81,
	0xF0,
	0x03,
	//-----------------
	(HPALT_BC_ADDR & 0xFF),
	((HPALT_BC_ADDR & 0xFF00) >> 8),
	(0x10 + ((HPALT_BC_ADDR & 0x0F0000) >> 16)),  /** VDO_Cnt = 1 **/
	0x00,
	//-----------------
	0x02,   /** Assert **/
	0x05,   /** Virual wire index = 0x10 **/
	0x00,
	0x01,	/** BIT8: ModernStandby **/
	//-----------------
};

const UINT8 HPALT_GetVWire_MSG_HEADER[PD_PortAll][8] =
{
	{
		0x53,   /** Get_vwire + Responder ACK **/
		0x81,
		0xF0,
		0x03,
		//-----------------
		HPALT_AM1_ADDR,
		0x00,
		0x10,   /** VDO_Cnt = 1 **/
		0x00,
	},
#if (PD_PortAll >= 2)
	{
		0x53,   /** Get_vwire + Responder ACK **/
		0x81,
		0xF0,
		0x03,
		//-----------------
		HPALT_AM2_ADDR,
		0x00,
		0x10,   /** VDO_Cnt = 1 **/
		0x00,
	},
#endif

};

/**
 * @brief Handles the power button event for the specified port.
 *
 * This function is called when the power button is pressed or released.
 * It performs the necessary actions to handle the power button event
 * for the given port.
 *
 * @param portID The identifier of the port where the power button event occurred.
 */
void TI_HOOK_Power_Button_Handler(UINT8 portID)
{
	/**
	PD_rdVWire_MSG[09]: b[3:0]: Operation
	PD_rdVWire_MSG[10]: Virual wire index
	PD_rdVWire_MSG[11]: Low byte of Data
	PD_rdVWire_MSG[12]: High byte of Data
	**/
	/**
	b[0]: Power Button
	b[1]: WOL wake
	b[2]: OOB USB wake
	b[9:3]: Reserved
	b[10]: Over temerature fault
	b[11]: Fan stall fault
	b[12]: Fan under-speed fault
	b[13]: Fan over-speed fault
	b[15:14]: Reserved
	**/
	if ((PD_I2C_Read_Buffer[10] == 0x12) && IS_MASK_SET(PD_I2C_Read_Buffer[11], BIT0))
	{
		asHPALTDataS[portID].PD_HP_HOOK_STATUS.byte &= 0xE0;	/* Clear PWRBTN behavior. */

		switch (PD_I2C_Read_Buffer[9])
		{
		/* Power button is released */
		case 0x01:
			asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.PWRBTN_DEASSERT = 1;

			if (asHPALTDataS[portID].PD_HP_HOOK_PWRBTN_ASSERT_DURATION.field.Enable)
			{
				if (u16PSW_Timer != 0)
				{
					/* Power button release has not done in IFX_HPALT_PWRBTN_Handler() */
					TIAlt_RamDebug(0x01);
					PSWReleased();
					asHPALTDataS[portID].PD_HP_HOOK_PWRBTN_ASSERT_DURATION.field.DURATION = 0;
				}
			}

			asHPALTDataS[portID].PD_HP_HOOK_PWRBTN_ASSERT_DURATION.byte = 0;
			break;

		/* Power button pressed */
		case 0x02:
			asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.PWRBTN_ASSERT = 1;

			if (!asHPALTDataS[portID].PD_HP_HOOK_PWRBTN_ASSERT_DURATION.field.Enable)
			{
				asHPALTDataS[portID].TI_HP_ALT_MODE_MISC_PD.field.TI_HAM_PWRBTN_Pressed = 1;
				/* Indicate HOOK's power button total pressed count */
				asHPALTDataS[portID].TI_HP_ALT_MODE_MISC_PD.field.HOOK_POWER_BUTTON_CNT++;
				TIAlt_RamDebug(0x02);
				PSWPressed();
				asHPALTDataS[portID].PD_HP_HOOK_PWRBTN_ASSERT_DURATION.field.DURATION = 0;
			}

			asHPALTDataS[portID].PD_HP_HOOK_PWRBTN_ASSERT_DURATION.field.Enable = 1;
			break;

		case 0x03:
			asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.PWRBTN_TOGGLE = 1;
			break;

		case 0x04:
			asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.PWRBTN_TOGGLE = 1;
			break;

		case 0x05:
			asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.PWRBTN_TOGGLE = 1;
			break;
		}
	}
}

/**
 * @brief Checks the received message (rdMSG) for validity or specific conditions.
 *
 * This function analyzes the provided message buffer and its size to determine
 * if the message meets certain criteria or is valid according to the protocol.
 *
 * @param MSG   Pointer to the message buffer to be checked.
 * @param bSize Size of the message buffer in bytes.
 * @return UINT8 Returns a status code indicating the result of the check.
 *               The meaning of the return value depends on the implementation.
 */
UINT8 PD_HPALT_Check_rdMSG(UINT8 *MSG, UINT8 bSize)
{
	UINT8 bIsMSGValid = 1;
	UINT8 bIndex;
	// Byte 0 B0:B4 = command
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
	bIndex = 0;

	if (PD_I2C_Read_Buffer[bIndex + 1] != *(MSG + bIndex))
	{
		return 0;
	}

	// Byte 1 B10 : 8
	//	For the Attention Command in the HP Alt Mode:
	//	000b = Reserved
	//	001b = Vwire_Attn
	//	010b = Config_Attn
	//	011b = Data_Attn
	//	100b  V 111b = Reserved
	// Byte 1 B12..11
	//	Reserved  Shall be set to 0 and shall be ignored
	// Byte 1 B14..13
	//	Structured VDM Version  Version Number of the Structured VDM (not this specification Version):
	//	Version 1.0 = 0
	// Byte 1 B15  VDM Type  1 = Structured VDM
	// BIT11 to BIT14 ignore
	bIndex = 1;

	if ((PD_I2C_Read_Buffer[bIndex + 1] & 0x87) != *(MSG + bIndex))
	{
		return 0;
	}

	for (bIndex = 2; bIndex < bSize; bIndex++)
	{
		if (PD_I2C_Read_Buffer[bIndex + 1] != *(MSG + bIndex))
		{
			bIsMSGValid = 0;
			break;
		}
	}

	return bIsMSGValid;
}

/**
 * @brief Parses VWire data for the specified port in HP ALT mode.
 *
 * This function processes or interprets VWire (Virtual Wire) data for a given port,
 * identified by the portID parameter, as part of the High Power Alternate (HP ALT) mode
 * operations in the OEM Power Delivery (PD) stack.
 *
 * @param portID The identifier of the port for which VWire data should be parsed.
 */
void PD_HPALT_VWireDataParser(UINT8 portID)
{
	if (!asHPALTDataS[portID].PD_HP_ALT_STATUS.field.GetVWireAttention_Done)
	{
		if (PD_HPALT_Check_rdMSG((UINT8 *)&HPALT_GetVWire_Attention[portID][0], \
								 sizeof(HPALT_GetVWire_Attention[0])))
		{
			if (PD_HPALT_SetVDMsBuf(portID, \
									(UINT8 *)&HPALT_GetVWire[portID][0], \
									sizeof(HPALT_GetVWire[0])))
			{
				/* Set up HAM_GetVWireAttention_Done after I2C ok */
				asHPALTDataS[portID].PD_HP_ALT_STATUS.field.GetVWireAttention_Done = 1;
			}
		}
		else if (PD_HPALT_Check_rdMSG((UINT8 *)&HPALT_GetVWire_Busy[0], \
									  sizeof(HPALT_GetVWire_Busy)))
		{
			PD_HPALT_SetVDMsBuf(portID, \
								(UINT8 *)&HPALT_GetVWire[portID][0], \
								sizeof(HPALT_GetVWire[0]));
		}
		else if (PD_HPALT_Check_rdMSG((UINT8 *)&HPALT_GetVWire_MSG_HEADER[portID][0], \
									  sizeof(HPALT_GetVWire_MSG_HEADER[0])))
		{
			TIAlt_RamDebug(0xA3);
			TIAlt_RamDebug(0xD1);
			TI_HOOK_Power_Button_Handler(portID);
		}
	}
	else
	{
		if (PD_HPALT_Check_rdMSG((UINT8 *)&HPALT_GetVWire_MSG_HEADER[portID][0], \
								 sizeof(HPALT_GetVWire_MSG_HEADER[0])))
		{
			TIAlt_RamDebug(0xA3);
			TIAlt_RamDebug(0xD2);
			TI_HOOK_Power_Button_Handler(portID);
			asHPALTDataS[portID].PD_HP_ALT_STATUS.field.GetVWireAttention_Done = 0;
		}
		else
		{
			/* HPALT_GetVWire_Busy[] or other unknow condition */
			PD_HPALT_SetVDMsBuf(portID, \
								(UINT8 *)&HPALT_GetVWire[portID][0], \
								sizeof(HPALT_GetVWire[0]));
		}
	}
}

/**
 * @brief Clears the High Power Alternate Mode (HP ALT) related variables for the specified port.
 *
 * This function resets or clears all variables associated with the HP ALT mode
 * for the given port identified by portID. It is typically called during mode
 * transitions or when reinitializing the port's alternate mode state.
 *
 * @param portID The identifier of the port whose HP ALT variables are to be cleared.
 */
void PD_ClearHPALTVariables(UINT8 portID)
{
	/* release Hook power button, if it's press state. */
	if (asHPALTDataS[portID].PD_HP_ALT_STATUS.field.HPALTMode
			&& asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.PWRBTN_ASSERT)
	{
		PSWReleased();
	}

	asHPALTDataS[portID].PD_HP_HOOK_STATUS.byte = 0;
	asHPALTDataS[portID].PD_HP_HOOK_STATE.byte = 0xCC;	/* Set IFX_HP_HOOK_PWR_LAST & IFX_HP_HOOK_PWRLED_LAST as HOOK_at_Reset */
	asHPALTDataS[portID].PD_HP_HOOK_PWRBTN_ASSERT_DURATION.byte = 0;
	asHPALTDataS[portID].TI_HP_ALT_MODE_MISC_PD.byte = 0;
	asHPALTDataS[portID].PD_HP_ALT_MODE.byte = 0;
	asHPALTDataS[portID].WaitState = 0;
}

/**
 * @brief Synchronizes the power LED status for a specified port.
 *
 * This function updates or synchronizes the status of the power LED
 * based on the provided power state for the given port ID.
 *
 * @param portID    The identifier of the port whose power LED status is to be synchronized.
 * @param pwr_state The desired power state to set for the LED (e.g., ON, OFF).
 */
void Hook_SyncPWRLED_Status(UINT8 portID, UINT8 pwr_state)
{
	if (asHPALTDataS[portID].PD_HP_ALT_MODE.field.HAM_VWIRE_ENABLED)
	{
		asHPALTDataS[portID].PD_HP_HOOK_STATE.field.PWRLED = pwr_state;
		asHPALTDataS[portID].PD_HP_HOOK_STATE.field.PWR = pwr_state;
		asHPALTDataS[portID].WaitState = 0;
		asHPALTDataS[portID].PD_HP_ALT_MODE.field.HAM_FSM = HPALT_setVWIRE_PWRLED;
		asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT = 0;
	}
}

/**
 * @brief Sets the HOOKPWR (hook power) configuration for a specified port.
 *
 * This function configures the power state of the HOOKPWR for the given port.
 *
 * @param portID    The identifier of the port to configure.
 * @param pwr_state The desired power state to set for the port.
 */
void PD_SetHOOKPWRConfig(UINT8 portID, UINT8 pwr_state)
{
	/*
	 * [NOTE]
	 * Because that is called by PDHPAltModeHandlerT100ms(),
	 * using common variable to deal with by itself
	 * such as _PD_HP_HOOK_STATE_TEMP, _PD_HP_ALT_MODE_TEMP and PD_HP_ALT_MODE_WaitState_TEMP
	 */
	asHPALTDataS[portID].PD_HP_HOOK_STATE.field.PWRLED = pwr_state;
	asHPALTDataS[portID].PD_HP_HOOK_STATE.field.PWR = pwr_state;
	/* --------------------------------------------------------------------
	 * Set HOOK's Power LED shall de-assert all before set desired behavior */
	asHPALTDataS[portID].PD_HP_ALT_MODE.field.HAM_FSM = HPALT_setVWIRE_PWRLED;
	asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT = 0;
	/* -------------------------------------------------------------------- */
	asHPALTDataS[portID].WaitState = 2;		/* Wait for 2-second */
}

/**
 * @brief Sets the Vendor Defined Messages (VDMs) buffer for the specified port.
 *
 * This function configures the VDMs buffer with the provided message data for a given port.
 *
 * @param portID The identifier of the port to set the VDMs buffer for.
 * @param MSG Pointer to the buffer containing the VDM message data.
 * @param bSize The size (in bytes) of the VDM message data.
 *
 * @return Status code indicating success or failure of the operation.
 */
UINT8 PD_HPALT_SetVDMsBuf(UINT8 portID, UINT8 *MSG, UINT8 bSize)
{
#if (PD_PortAll >= 2)
	UINT8 PDAddr[PD_PortAll] = {TI_PD1_SMB_ADDR, TI_PD2_SMB_ADDR};
#else
	UINT8 PDAddr[PD_PortAll] = {TI_PD1_SMB_ADDR};
#endif
	UINT8 bSuccess = FALSE;
	UINT8 bDummyByte[1]= {0};
	UINT8 TI_wrVWire_MSG_CNT = 0x00;
	UINT8 TI_VDMs_CMD2_CNT = 0x00;
	/*
	 * -----------------------------------------------------------------------------------------
	 * -- Refer to VDMs - PD and VDM (Table 4-21) at page 119 of TPS65988_HostInterface_V0.96 --
	 * -----------------------------------------------------------------------------------------
	 */
	UINT8 bIndex;

	if (IS_MASK_CLEAR(asPDDataS[portID].Status1, PdCurDataRole))
	{
		return bSuccess;
	}

	if (!Chk_4CC_CMD_Empty_noWait(portID, TPS65988_REG_CMD1))
	{
		return bSuccess;
	}

	TI_wrVWire_MSG_CNT = bSize + 3;
	PD_I2C_Write_Buffer[0] = TPS65988_REG_DATA1;
	PD_I2C_Write_Buffer[1] = (bSize + 1);
	PD_I2C_Write_Buffer[2] = (bSize >> 2);	/* Number of VDOs, One VDO has 4-byte data length bit[2:0] Max = 7 */

	for (bIndex = 0; bIndex < bSize; bIndex++)
	{
		PD_I2C_Write_Buffer[bIndex + 3] = *(UINT8 *)(MSG + bIndex);
	}

	if ((PD_I2C_Write_Buffer[3] == 0x13)
			&& (PD_I2C_Write_Buffer[4] == 0x81)
			&& (PD_I2C_Write_Buffer[5] == 0xF0)
			&& (PD_I2C_Write_Buffer[6] == 0x03))
	{
		/* HPALT_GetVWire */
		if (asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.PWRBTN_ASSERT == 1)
		{
			HPALT_VDMCmdTrig[portID] = 1;
		}
	}

	TIAlt_RamDebug(0xA1);
	TIAlt_RamDebug(TPS65988_REG_DATA1);

	for (DebugTest = 0; DebugTest < bSize+1; DebugTest++)
	{
		TIAlt_RamDebug(PD_I2C_Write_Buffer[DebugTest + 1]);
	}

	if (I2CCompatibleWrite2Read(SmPD_Ch, PDAddr[portID], \
								TI_wrVWire_MSG_CNT, &PD_I2C_Write_Buffer[0], \
								0, &bDummyByte[0]))
	{
		//Chk_4CC_CMD_Empty(portID,TPS65988_REG_CMD1);
		TI_VDMs_CMD2_CNT = 6;
		PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
		PD_I2C_Write_Buffer[1] = 4;
		/* VDMs */
		PD_I2C_Write_Buffer[2] = 0x56;	/* V */
		PD_I2C_Write_Buffer[3] = 0x44;	/* D */
		PD_I2C_Write_Buffer[4] = 0x4D;	/* M */
		PD_I2C_Write_Buffer[5] = 0x73;	/* s */

		if (I2CCompatibleWrite2Read(SmPD_Ch, PDAddr[portID], \
									TI_VDMs_CMD2_CNT, &PD_I2C_Write_Buffer[0], \
									0, &bDummyByte[0]))
		{
			TIAlt_RamDebug(0xA2);
			TIAlt_RamDebug(TPS65988_REG_CMD1);

			for (DebugTest = 0; DebugTest < 4; DebugTest++)
			{
				TIAlt_RamDebug(PD_I2C_Write_Buffer[DebugTest + 2]);
			}

			bSuccess = TRUE;
		}
	}

	return bSuccess;
}

/**
 * @brief Handles the HP Alternate Mode state machine for the specified PD port every 100ms.
 *
 * This function manages the state transitions and actions required for the HP Alternate Mode
 * (HPALT) on a given USB Power Delivery (PD) port. It checks for ongoing PD processing,
 * waits for VDM command responses, and processes the HPALT state machine, including
 * configuration and VWire (virtual wire) power LED control based on system power state.
 *
 * The function performs the following:
 * - Skips processing if PD is busy, waiting for VDM command, or port is not ready.
 * - Handles state transitions for HPALT_IDLE, HPALT_DETECTED, HPALT_SET_CONFIG, and HPALT_setVWIRE_PWRLED.
 * - Sends appropriate VDM commands to configure HPALT and control power LED behavior
 *   according to the system power state (S0, S3, S4, S5).
 * - Manages LED command sequences and ensures correct state tracking.
 *
 * @param portID The identifier of the PD port to process.
 *
 * @note This function should be called periodically (every 100ms) as part of the PD task loop.
 * @note Relies on several global variables and structures for state tracking and configuration.
 */
void TiPDHPAltModeHandlerT100ms(UINT8 portID)
{
	UINT8 bSuccess = TRUE;

	if (Is_Pd_Processing(PD_PortAll))
	{
		return;
	}

	if (HPALT_VDMCmdWait[portID])
	{
		/* Wait VDM cmd recievd data (WA) */
		HPALT_VDMCmdWait[portID]--;
		return;
	}

	if ((!asHPALTDataS[portID].PD_HP_ALT_STATUS.field.UserVIDAltModeEntered)
			|| asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.PWRBTN_ASSERT
			|| IS_MASK_SET(asPDDataS[portID].Status0, PdStopService)
			|| ((portID == PD_Port1) && (u8PD1_IRQ_Debounce != 0))
#if (PD_PortAll >= 2)
			|| ((portID == PD_Port2) && (u8PD2_IRQ_Debounce != 0))
#endif
			|| (asPDDataS[portID].SVID != HP_SVID))
	{
		/* Port 1/2 is busy or invalided */
		return;
	}

	switch (asHPALTDataS[portID].PD_HP_ALT_MODE.field.HAM_FSM)
	{
	case HPALT_IDLE:
		break;

	case HPALT_DETECTED:
		if (asHPALTDataS[portID].WaitState)
		{
			asHPALTDataS[portID].WaitState--;
		}
		else
		{
			asHPALTDataS[portID].PD_HP_ALT_MODE.field.HAM_FSM = HPALT_SET_CONFIG;
		}

		break;

	case HPALT_SET_CONFIG:
		asHPALTDataS[portID].PD_HP_ALT_MODE.field.HAM_VWIRE_ENABLED = 1;

		if (PD_HPALT_SetVDMsBuf(portID, \
								(UINT8 *)&HPALT_SetConfig[portID][0], \
								sizeof(HPALT_SetConfig[0])))
		{
			/* HPALT_SetConfig is success */
			switch (u8System_Pwr_State)
			{
			case SYSTEM_S0:
				if (!u8HOST_CS_FLAG)
				{
					PD_SetHOOKPWRConfig(portID, HOOK_at_S0);
				}
				else
				{
					PD_SetHOOKPWRConfig(portID, HOOK_at_S3);
				}

				break;

			case SYSTEM_S3:
				PD_SetHOOKPWRConfig(portID, HOOK_at_S3);
				break;

			case SYSTEM_S4:
			case SYSTEM_S5:
				PD_SetHOOKPWRConfig(portID, HOOK_at_S4S5);
				break;
			}
		}

		break;

	case HPALT_setVWIRE_PWRLED:
		if (!asHPALTDataS[portID].PD_HP_ALT_MODE.field.HAM_VWIRE_ENABLED)
		{
			asHPALTDataS[portID].PD_HP_ALT_MODE.field.HAM_FSM = HPALT_IDLE;
			break;
		}

		if (asHPALTDataS[portID].WaitState)
		{
			asHPALTDataS[portID].WaitState--;
		}
		else
		{
			if (asHPALTDataS[portID].PD_HP_HOOK_STATE.field.PWRLED_LAST != asHPALTDataS[portID].PD_HP_HOOK_STATE.field.PWRLED)
			{
				switch (asHPALTDataS[portID].PD_HP_HOOK_STATE.field.PWRLED)
				{
				case HOOK_at_S4S5:
					if (asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT == 0)
					{
						if (PD_HPALT_SetVDMsBuf(portID, \
												(UINT8 *)&HPALT_SetVWire_PWRLED_Off[0], \
												sizeof(HPALT_SetVWire_PWRLED_Off)))
						{
							asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT++;
						}
					}
					else if (asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT == 1)
					{
						if (PD_HPALT_SetVDMsBuf(portID, \
												(UINT8 *)&HPALT_SetVWire_System_S5[0], \
												sizeof(HPALT_SetVWire_System_S5)))
						{
							asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT++;
						}
					}

					if (asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT == 2)
					{
						bSuccess = TRUE;
					}
					else
					{
						bSuccess = FALSE;
					}

					break;

				case HOOK_at_S3:
#if (HP_S3_PWRLED_DIM)
#if (S3_PWRLED_BREATH_SUPPORT)
					if (asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT == 0)
					{
						if (PD_HPALT_SetVDMsBuf(portID, \
												(UINT8 *)&HPALT_SetVWire_System_MS[0], \
												sizeof(HPALT_SetVWire_System_MS)))
						{
							asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT++;
						}
					}
					else if (asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT == 1)
					{
#if 0

						/*
						 * The HP docking Torvalds LED keep off after send LED off command
						 * and breathle command.
						 * Check most bNB EC not send LED off command before breathle command
						 * Remove LED off command before breathle command.
						 */
						if (PD_HPALT_SetVDMsBuf(portID, \
												(UINT8 *)&HPALT_SetVWire_PWRLED_Off[0], \
												sizeof(HPALT_SetVWire_PWRLED_Off)))
#endif
						{
							asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT++;
						}
					}
					else if (asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT == 2)
					{
						if (PD_HPALT_SetVDMsBuf(portID, \
												(UINT8 *)&HPALT_SetVWire_PWRLED_Breath_On[0], \
												sizeof(HPALT_SetVWire_PWRLED_Breath_On)))
						{
							asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT++;
						}
					}

					if (asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT == 3)
					{
						bSuccess = TRUE;
					}
					else
					{
						bSuccess = FALSE;
					}

#else

					if (asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT == 0)
					{
						if (PD_HPALT_SetVDMsBuf(portID, \
												(UINT8 *)&HPALT_SetVWire_System_MS[0], \
												sizeof(HPALT_SetVWire_System_MS)))
						{
							asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT++;
						}
					}
					else if (asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT == 1)
					{
						if (PD_HPALT_SetVDMsBuf(portID, \
												(UINT8 *)&HPALT_SetVWire_PWRLED_Off[0], \
												sizeof(HPALT_SetVWire_PWRLED_Off)))
						{
							asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT++;
						}
					}
					else if (asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT == 2)
					{
						if (PD_HPALT_SetVDMsBuf(portID, \
												(UINT8 *)&HPALT_SetVWire_PWRLED_Select_Blink[0], \
												sizeof(HPALT_SetVWire_PWRLED_Select_Blink)))
						{
							asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT++;
						}
					}
					else if (asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT == 3)
					{
						if (PD_HPALT_SetVDMsBuf(portID, \
												(UINT8 *)&HPALT_SetVWire_PWRLED_Blink_On[0], \
												sizeof(HPALT_SetVWire_PWRLED_Blink_On)))
						{
							asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT++;
						}
					}

					if (asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT == 4)
					{
						bSuccess = TRUE;
					}
					else
					{
						bSuccess = FALSE;
					}

#endif
#endif
					break;

				case HOOK_at_S0:
					if (asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT == 0)
					{
						if (PD_HPALT_SetVDMsBuf(portID, \
												(UINT8 *)&HPALT_SetVWire_PWRLED_Breath_Blink_Off[0], \
												sizeof(HPALT_SetVWire_PWRLED_Breath_Blink_Off)))
						{
							asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT++;
						}
					}
					else if (asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT == 1)
					{
						if (PD_HPALT_SetVDMsBuf(portID, \
												(UINT8 *)&HPALT_SetVWire_PWRLED_On[0], \
												sizeof(HPALT_SetVWire_PWRLED_On)))
						{
							asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT++;
						}
					}
					else if (asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT == 2)
					{
						if (PD_HPALT_SetVDMsBuf(portID, \
												(UINT8 *)&HPALT_SetVWire_System_S0[0], \
												sizeof(HPALT_SetVWire_System_S0)))
						{
							asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT++;
						}
					}

					if (asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.LED_VDO_CNT == 3)
					{
						bSuccess = TRUE;
					}
					else
					{
						bSuccess = FALSE;
					}

					break;
				}

				if (bSuccess == TRUE)
				{
					asHPALTDataS[portID].PD_HP_HOOK_STATE.field.PWRLED_LAST = asHPALTDataS[portID].PD_HP_HOOK_STATE.field.PWRLED;
				}
			}

			if (bSuccess == TRUE)
			{
				asHPALTDataS[portID].PD_HP_ALT_MODE.field.HAM_FSM = HPALT_IDLE;
			}

			break;
		}
	}
}

/**
 * @brief Handles the power button event for HP Alternate Mode on the specified port.
 *
 * This function processes the power button press or release event for the HP Alternate Mode
 * on the given port. It is responsible for managing the power delivery state or triggering
 * related actions based on the button event.
 *
 * @param portID The identifier of the port where the power button event occurred.
 */
void PD_HPAltPwrBtnHandler(UINT8 portID)
{
	UINT8 DURATION_Temp;

	if (asHPALTDataS[portID].PD_HP_ALT_MODE.field.HAM_VWIRE_ENABLED)
	{
		if (asHPALTDataS[portID].PD_HP_HOOK_PWRBTN_ASSERT_DURATION.field.Enable)
		{
			if (asHPALTDataS[portID].PD_HP_HOOK_PWRBTN_ASSERT_DURATION.field.DURATION < PD_PBAD_DEBOUNCE_DUR)
			{
				asHPALTDataS[portID].PD_HP_HOOK_PWRBTN_ASSERT_DURATION.field.DURATION++;
				DURATION_Temp = (asHPALTDataS[portID].PD_HP_HOOK_PWRBTN_ASSERT_DURATION.field.DURATION & 0x7F);

				if ((DURATION_Temp % 10) == 0)	/* indeed polling about 1 sec. */
				{
					/* Redetect hook's power button */
					PD_GetVID_OTHER_VDM(portID);
				}
			}
			else
			{
				asHPALTDataS[portID].PD_HP_HOOK_PWRBTN_ASSERT_DURATION.field.Enable = 0;
				asHPALTDataS[portID].PD_HP_HOOK_STATUS.field.PWRBTN_ASSERT = 0;
			}
		}
	}
}

/**
 * @brief Checks if the power button is pressed on the TI PD (Power Delivery) hardware.
 *
 * This function queries the hardware to determine whether the power button
 * has been pressed. It returns a value indicating the button's state.
 *
 * @return UINT8 Returns a non-zero value if the power button is pressed, 0 otherwise.
 */
UINT8 TiPDGetPowerButtonPressed(void)
{
	UINT8 power_button_pressed = FALSE, u8_pd_port;

	if (System_Pd_type != TI_PD)
	{
		return  power_button_pressed;
	}

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		if (asHPALTDataS[u8_pd_port].PD_HP_ALT_STATUS.field.HPALTMode
				&& asHPALTDataS[u8_pd_port].TI_HP_ALT_MODE_MISC_PD.field.TI_HAM_PWRBTN_Pressed)
		{
			/* Hook's power button has been pressed */
			power_button_pressed = TRUE;
		}
	}

	return power_button_pressed;
}

/**
 * @brief Handles the event when the power button is released.
 *
 * This function is called to process actions required upon the release
 * of the power button in the Texas Instruments Power Delivery (PD) context.
 * It may update internal state, notify other components, or trigger
 * hardware-specific behavior related to power management.
 *
 * @note The specific implementation details depend on the system requirements.
 */
void TiPDSetPowerButtonRelease(void)
{
	UINT8 u8_pd_port;

	if (System_Pd_type != TI_PD)
	{
		return;
	}

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		asHPALTDataS[u8_pd_port].TI_HP_ALT_MODE_MISC_PD.field.TI_HAM_PWRBTN_Pressed = 0;
	}
}
#else
const unsigned char TiALTPD[]  = "NoTiALT";
#endif
