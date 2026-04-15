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

//===============================================================================
//===============================================================================
//----------------------------------------------------------------------------
// For SMBus service handler for Async communication with Hook dock [Begin] --
//----------------------------------------------------------------------------
//--------------------------------------------------------------------------
// For SMBus service handler for Async communication with Hook dock [END] --
//--------------------------------------------------------------------------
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

UINT8 PD_HPALT_Check_rdMSG(UINT8 *MSG, UINT8 bSize)
{
	UINT8 bIsMSGValid = 1;
	UINT8 bIndex;

	for (bIndex = 0; bIndex < bSize; bIndex++)
	{
		if (PD_I2C_Read_Buffer[bIndex + 1] != *(MSG + bIndex))
		{
			bIsMSGValid = 0;
			break;
		}
	}

	return bIsMSGValid;
}

void PD_HPALT_VWireDataParser(UINT8 portID)
{
	BYTE VDMCmd = 0;
	BYTE VDMCmdType = 0;
	BYTE offset = 1; // byte 0 = ti (info)
	WORD SVID = 0;
	VDMCmd = (PD_I2C_Read_Buffer[0 + offset]&0x1F);
	VDMCmdType = (PD_I2C_Read_Buffer[0 + offset]&0xC0)>>6;
	SVID = (PD_I2C_Read_Buffer[3+offset]<<8);
	SVID += PD_I2C_Read_Buffer[2+offset];

	if (SVID != HP_SVID)
	{
		return;
	}

	/*
	 *  Step1.Host receives the Attention VWire from the Dock.

	 *  Step2.After detecting the attention event, the Host sends a Get_VWire request
	 *    to query the current VWire status from the Dock.
	 *
	 *  Step3.The Dock first returns an Ack (Busy) response, indicating that the
	 *    requested data is not ready yet.
	 *
	 *  Step4.The Host then sends Get_VWire again to retry the request.
	 *    Once the data is ready, the Dock responds with the Get_VWire response.
	 */
	if (!asHPALTDataS[portID].PD_HP_ALT_STATUS.field.GetVWireAttention_Done)
	{
		switch (VDMCmd)
		{
		case pd_vdm_cmd_attention:
			if (((PD_I2C_Read_Buffer[1+offset]&0x81) == 0x81))	// Step1 Get Byte1 bit 8-10  001 Vwire_Attn & bit 15 Structured VDM
			{
				if (PD_HPALT_SetVDMsBuf(portID, \
										(UINT8 *)&HPALT_GetVWire[portID][0], \
										sizeof(HPALT_GetVWire[0]))) // Step2 Host sends a Get_VWire request
				{
					//Set up HAM_GetVWireAttention_Done after I2C ok
					asHPALTDataS[portID].PD_HP_ALT_STATUS.field.GetVWireAttention_Done = 1;
				}
			}

			break;

		case pd_vdm_cmd_get_vwire:
			if ((VDMCmdType==pd_vdm_cmd_type_busy)) // Step 3 - 4: The Dock(Monitor) first returns busy response, and then retries sending Get_VWire.
			{
				// Send Get VWire
				PD_HPALT_SetVDMsBuf(portID, \
									(UINT8 *)&HPALT_GetVWire[portID][0], \
									sizeof(HPALT_GetVWire[0]));
			}
			else if ((VDMCmdType==pd_vdm_cmd_type_ack)) // The Dock monitor receives the ACK successfully and then handles the power button event.
			{
				// Chk VDM VWire Msg
				TI_HOOK_Power_Button_Handler(portID);
			}

			break;

		case pd_vdm_cmd_discover_modes:
			/* code */
			break;

		case pd_vdm_cmd_set_config:
			/* code */
			break;

		default:
			break;
		}
	}
	else
	{
		switch (VDMCmd)
		{
		case pd_vdm_cmd_get_vwire:
			if ((VDMCmdType==pd_vdm_cmd_type_ack))	// The Dock monitor receives the ACK successfully and then handles the power button event.
			{
				// Chk VDM VWire Msg
				TI_HOOK_Power_Button_Handler(portID);
				asHPALTDataS[portID].PD_HP_ALT_STATUS.field.GetVWireAttention_Done = 0;
			}
			else
			{
				if (VDMCmdType==pd_vdm_cmd_type_busy) // Step 3 - 4: The Dock(Monitor) first returns busy response, and then retries sending Get_VWire.
				{
					// Send Get VWire
					PD_HPALT_SetVDMsBuf(portID, \
										(UINT8 *)&HPALT_GetVWire[portID][0], \
										sizeof(HPALT_GetVWire[0]));
				}
			}

			break;

		case pd_vdm_cmd_discover_modes:
			/* code */
			break;

		case pd_vdm_cmd_set_config:
			/* code */
			break;

		default:
			break;
		}
	}
}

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

void PD_SetHOOKPWRConfig(UINT8 portID, UINT8 pwr_state)
{
	/*
	 * [NOTE]
	 * Because that is called by PD_HPAltModeHandler(),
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

void TiPDHPAltModeHandler(UINT8 portID)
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

/*
 * Get Power Button Pressed in PD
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
