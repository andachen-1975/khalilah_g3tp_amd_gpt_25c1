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
void RtkPDHPAltModeHandler(UINT8 port)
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

/*
 * UsbcHpAltSetModeEnter:
 * 	Set a flag to indicate that device connected to a port has entered HP Alt Mode.
 *  This function initiates sending of any required HP Alt Mode VDMs.
 *
 * Parameters: port [in] - USBC port that has entered HP Alt Mode
 * Return: None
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


/*
 * UsbcHpAltSetModeExit:
 * 	Clear HP Alt Mode entry state for a port. This function is invoked when a
 * 	device connected to a port is disconnected or has exited HP Alt Mode.
 *
 * Parameters: port [in] - USBC port where HP Alt Mode is no longer active.
 * Return: None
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
 *  Take necessary actions after discovering that a port has entered HP Alt
 * 	mode. Initialize all relevant variables and re-send Discover Modes VDM.
 * 	The response to this VDM would indicate the version of HP Alt Mode supported
 * 	by connected device.
 *
 *  Parameters: port [in] - USBC port that has entered HP Alt Mode
 *  Return:     None
 */
void HpAltHandleModeEntry(UINT8 port)
{
	PD_User_AltMode_Info[port] = 0;
	PD_ALTCmdDelay[port] = 150;
	HP_ALT_PWRState[port] = 0;
	SET_MASK(PD_User_AltMode_Info[port], PD_hpAlt_Enter);
}

/*
 * HpAltHandleModeExit:
 * 	Invoked when a port is no longer in HP Alt Mode. This functions is called
 * 	whenever a port is disconnected or when HP Alt Mode exit is detected.
 *  The function cleans up the VDM queue and other intenal data
 *
 * Parameters: port [in] - USBC port that's no longer operating HP Alt Mode
 * Return:     None
 */
void HpAltHandleModeExit(UINT8 port)
{
	PD_User_AltMode_Info[port] = 0;
	PD_ALTCmdDelay[port] = 0;
	HP_ALT_PWRState[port] = 0;
	RT_HP_ALT_CmdNo[port] = rt_hpalt_lpm_cmd_null;
	memset((UINT8 *)&RT_HP_ALT_VDM_BUF[port],0,sizeof(T_PD_HP_VDM_DATABUF_));
}

/*
 *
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

/*
 *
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

/*
 *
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

/*
 *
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

/*
 *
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

/*
 *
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

/*
 *
 */
void rt_pd_send_vdm_cmd_error_chk(UINT8 port)
{
	RTKPD_RamDebug(0xE3);
	RTKPD_RamDebug(RT_HP_ALT_CmdNo[port]);
	memset((UINT8 *)&RT_HP_ALT_VDM_BUF[port], 0, sizeof(T_PD_HP_VDM_DATABUF_));
	RT_HP_ALT_CmdNo[port] = rt_hpalt_lpm_cmd_null;
}

/*
 *
 */
void rt_pd_get_vdm_cmd_error_chk(UINT8 port)
{
	RTKPD_RamDebug(0xE4);
	RTKPD_RamDebug(RT_HP_ALT_CmdNo[port]);
	memset((UINT8 *)&RT_HP_ALT_VDM_BUF[port], 0, sizeof(T_PD_HP_VDM_DATABUF_));
	RT_HP_ALT_CmdNo[port] = rt_hpalt_lpm_cmd_null;
}

/*
 *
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

/*
 *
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

/***************************
Offset(Bit)	Field	Size(Bits)
	8		Origion		2
							The origion of VDM Value Meaning
							0	SOP
							1	SOP��
							2	SOP����
							3	Reserved
	10  	Reserved	6
							Reserved and shall be set to zero
	16		VDM Header	32
							VDM Header
	48		VDO1		32
							VDO1
	80
	�K
	�K
***************************/
void PD_Proc_VDMMsgReceive(UINT8 port,UINT8 vdm_msg_len,UINT8 *vdm_msg)
{
	UINT16 SVID;
	UINT8 VDMCmd;
	UINT8 VDMCmdType;
	UINT8 offset;
	offset = 1;	// byte 0 = Origion
	//4) Byte 0-3: VDM header
	//5) Byte 0 B0:B4 = command
	//	0 = Reserved, Shall Not be used
	//	1 = Discover Identity
	//	2 = Discover SVIDs
	//	3 = Discover Modes
	//	4 = Enter Mode
	//	5 = Exit Mode
	//	6 = Attention
	//	7-15 = Reserved, shall not be used
	//	16 = Set_config
	//	17 = Get_config
	//	18 = Set_vwire
	//	19 = Get_vwire
	//	20 = Set_data
	//	21 = Get_data
	// Byte 0 B6:B7 = Command Type
	//	00b = Initiator
	//	01b = Responder ACK
	//	10b = Responder NAK
	//	11b = Responder BUSY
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

/*
 *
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

