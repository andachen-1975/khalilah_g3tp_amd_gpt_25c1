/*
 * TITLE: OEM_I2C_TRANSFER_TUNNEL.C - I2C interface for PD FW update function code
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
#define DEBUG_PDFW_UPDATE		FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_PDFW_UPDATE)
	#define PDFW_RamDebug(x)		RamDebug(x)
#else
	#define PDFW_RamDebug(x)   		{}
#endif

#if (I2C_TRANSFER_TUNNEL_SUPPORT)
/*
 * The original function struct is use to support Cypress FW update tunnel.
 * Due to Cypress command is defined TWO BYTES, when we want use to other
 * 	device (e.g. TI PD chipset)
 * We MUST need set up PFT_I2C_CMD[0] for command byte and PFT_I2C_CMD[1]
 * 	for first data byte.
 *
 * Send I2C data condition:
 *  1. u8I2C_Channel_Use_Status != I2C_Channel_Use_STATUS_NAP
 *  2. PFT_WIP != 0
 *  3. PFT_I2C_ADDR != 0
 *
 * Note:
 *  1. The item 1&2 are set up by port 68/6C command 0xF0 with specific data for individual device
 *   	to hook enter / exit condiitions
 *  2. u8I2C_Channel_Use_Status also can add for individual device if it is necessary
 *
 * Transfer complete:
 * 	PFT_I2C_ADDR clear to zero.
 */

/*
 * Flow :
 * 1. get status (Write)
 * 	  - PFT_I2C_CMD[0] = 0x3A;			(Get IC status)
 *	  - PFT_I2C_Byte_Count = 0x03;		(What size cmd want)
 * 	  - PFT_I2C_DATA[0] = 0;			(offset)
 *	  - PFT_I2C_DATA[1] = 0;			(reserved)
 * 	  - PFT_I2C_DATA[2] = 0x1f;			(length)
 * 	  - PFT_I2C_ADDR = 0xCC;
 *
 * 2. get ping status (Read)
 * 	  - no need PFT_I2C_CMD[0] = 0x3A;
 *	  - PFT_I2C_Byte_Count = 0x00;
 * 	  - PFT_I2C_DATA[0] = 0x00;
 * 	  - PFT_I2C_ADDR = 0xCD;
 */

#define I2C_RAM_DEBUG	FALSE
/*
 * i2c Tunnel Manager - handle PD FW update
 */
void handle_i2c_tunnel(void)
{
	UINT16 wMoveCNT;
	UINT16 wPFT_I2C_BYTE_COUNT;
	UINT16 wWrLengthCNT = 0;
	UINT8 ret;

	if (SystemIsS0)
	{
		if ((u8I2C_Channel_Use_Status != I2C_Channel_Use_STATUS_NAP))
		{
			if (u8I2C_Channel_Use_Status == I2C_Channel_Use_STATUS_PD)
			{
				if ((u8PFT_I2C_Addr > 0) && IS_MASK_SET(u8PD_FW_Tunnel_Misc, PFT_WIP))
				{
					SET_MASK(u8PD_FW_Tunnel_Status, PFT_BUSY);
					CLEAR_MASK(u8PD_FW_Tunnel_Status, PFT_ERROR);
					wPFT_I2C_BYTE_COUNT = (UINT16)PFT_I2C_Byte_Count;
					wPFT_I2C_BYTE_COUNT = (wPFT_I2C_BYTE_COUNT > 128) ? 128 : wPFT_I2C_BYTE_COUNT;

					if (IS_MASK_SET(u8PFT_I2C_Addr, PFT_I2C_Is_Read))
					{
						switch (System_Pd_type)
						{
						case RTK_PD:
							wWrLengthCNT = (PFT_I2C_Byte_Count == 0) ? 0 : 1;
							ret = I2CCompatibleWrite2Read(u8PFT_I2C_Channel, (u8PFT_I2C_Addr & 0xFE)
														  ,wWrLengthCNT, &PFT_I2C_CMD[0]
														  ,(wPFT_I2C_BYTE_COUNT + 1), &PFT_I2C_DATA[0]);
							break;

						case IFX_PD:
							ret = I2CCompatibleWrite2Read(u8PFT_I2C_Channel, (u8PFT_I2C_Addr & 0xFE)
														  ,2,&PFT_I2C_CMD[0]
														  ,(wPFT_I2C_BYTE_COUNT), &PFT_I2C_DATA[0]);
							break;

						case TI_PD:
						default:
							ret = I2CCompatibleWrite2Read(u8PFT_I2C_Channel, (u8PFT_I2C_Addr & 0xFE)
														  ,1,&PFT_I2C_CMD[0]
														  ,(wPFT_I2C_BYTE_COUNT + 1), &PFT_I2C_DATA[0]);
							break;
						}

						if (!ret)
						{
							/* Exception Handler for I2C read protocol */
							SET_MASK(u8PD_FW_Tunnel_Status, PFT_ERROR);
						}
						else
						{
							switch (System_Pd_type)
							{
							case RTK_PD:
							case TI_PD:
								for (wMoveCNT = 0; wMoveCNT < wPFT_I2C_BYTE_COUNT; wMoveCNT++)
								{
									PFT_I2C_DATA[wMoveCNT] = PFT_I2C_DATA[wMoveCNT + 1];
									PFT_I2C_DATA[wMoveCNT + 1] = 0;
								}

								break;
							}
						}
					}
					else
					{
						switch (System_Pd_type)
						{
						case RTK_PD:
							PFT_I2C_CRC_Check_Byte = PFT_I2C_Byte_Count;
							PFT_I2C_Byte_Count = PFT_I2C_CMD[0];
							break;

						case IFX_PD:
							for (wMoveCNT = wPFT_I2C_BYTE_COUNT; wMoveCNT > 0; wMoveCNT--)
							{
								PFT_I2C_DATA[wMoveCNT + 1] = PFT_I2C_DATA[wMoveCNT - 1];
							}

							PFT_I2C_DATA[0] = PFT_I2C_CMD[0];
							PFT_I2C_DATA[1] = PFT_I2C_CMD[1];
							break;

						case TI_PD:
							if (PFT_I2C_CRC_Check_Byte != 0xA5)
							{
								for (wMoveCNT = wPFT_I2C_BYTE_COUNT; wMoveCNT > 0; wMoveCNT--)
								{
									PFT_I2C_DATA[wMoveCNT + 1] = PFT_I2C_DATA[wMoveCNT - 1];
								}

								PFT_I2C_DATA[0] = PFT_I2C_CMD[0];
								PFT_I2C_DATA[1] = PFT_I2C_CMD[1];
							}

							break;

						default :
							PFT_I2C_Byte_Count = PFT_I2C_CMD[0];
							PFT_I2C_CRC_Check_Byte = wPFT_I2C_BYTE_COUNT;
							break;
						}

#if (!I2C_RAM_DEBUG)

						switch (System_Pd_type)
						{
						case IFX_PD:
							ret = I2CCompatibleWrite2Read(u8PFT_I2C_Channel, (u8PFT_I2C_Addr & 0xFE)
														  ,(wPFT_I2C_BYTE_COUNT + 2), &PFT_I2C_DATA[0]
														  ,0, &PFT_I2C_DATA[0]);
							break;

						case TI_PD:
							if (PFT_I2C_CRC_Check_Byte != 0xA5)
							{
								ret = I2CCompatibleWrite2Read(u8PFT_I2C_Channel, (u8PFT_I2C_Addr & 0xFE)
															  ,(wPFT_I2C_BYTE_COUNT + 2), &PFT_I2C_DATA[0]
															  ,0, &PFT_I2C_DATA[0]);
							}
							else
							{
								/* Write stream data */
								ret = I2CCompatibleWrite2Read(u8PFT_I2C_Channel, (u8PFT_I2C_Addr & 0xFE)
															  ,(wPFT_I2C_BYTE_COUNT), &PFT_I2C_DATA[0]
															  ,0, &PFT_I2C_DATA[0]);
							}

							break;

						case RTK_PD:
						default:
							ret = I2CCompatibleWrite2Read(u8PFT_I2C_Channel, (u8PFT_I2C_Addr & 0xFE)
														  ,(wPFT_I2C_BYTE_COUNT + 2), &PFT_I2C_Byte_Count
														  ,0,&PFT_I2C_DATA[0]);
							break;
						}

						if (!ret)
						{
							/* Exception Handler for I2C write protocol */
							SET_MASK(u8PD_FW_Tunnel_Status, PFT_ERROR);
						}
						else
						{
							for (wMoveCNT = 0; wMoveCNT < (wPFT_I2C_BYTE_COUNT + 2); wMoveCNT++)
							{
								PFT_I2C_DATA[wMoveCNT] = 0x00;
							}
						}

#endif
					}

					CLEAR_MASK(u8PD_FW_Tunnel_Status, PFT_BUSY);
					u8PFT_I2C_Addr = 0;
				}
			}
			else if (u8I2C_Channel_Use_Status == I2C_Channel_Use_STATUS_Tool)
			{
				if ((u8PDT_I2C_Addr > 0) && IS_MASK_SET(u8PDT_FW_Tunnel_Misc, PDT_WIP))
				{
					SET_MASK(u8PDT_FW_Tunnel_Status, PDT_BUSY);
					CLEAR_MASK(u8PDT_FW_Tunnel_Status, PDT_ERROR);
					wPFT_I2C_BYTE_COUNT = (UINT16)PDT_I2C_Byte_Count;
					wPFT_I2C_BYTE_COUNT = (wPFT_I2C_BYTE_COUNT > 32) ? 32 : wPFT_I2C_BYTE_COUNT;

					if (IS_MASK_SET(u8PDT_I2C_Addr, PDT_I2C_Is_Read))
					{
						switch (System_Pd_type)
						{
						case RTK_PD:
							wWrLengthCNT = (PDT_I2C_Byte_Count == 0) ? 0 : 1;
							ret = I2CCompatibleWrite2Read(u8PDT_I2C_Channel, (u8PDT_I2C_Addr & 0xFE)
														  ,wWrLengthCNT, &PDT_I2C_CMD[0]
														  ,(wPFT_I2C_BYTE_COUNT + 1), &PDT_I2C_DATA[0]);
							break;

						case IFX_PD:
							ret = I2CCompatibleWrite2Read(u8PDT_I2C_Channel, (u8PDT_I2C_Addr & 0xFE)
														  ,2,&PDT_I2C_CMD[0]
														  ,(wPFT_I2C_BYTE_COUNT), &PDT_I2C_DATA[0]);
							break;

						case TI_PD:
						default:
							ret = I2CCompatibleWrite2Read(u8PDT_I2C_Channel, (u8PDT_I2C_Addr & 0xFE)
														  ,1,&PDT_I2C_CMD[0]
														  ,(wPFT_I2C_BYTE_COUNT + 1), &PDT_I2C_DATA[0]);
							break;
						}

						if (!ret)
						{
							/* Exception Handler for I2C read protocol */
							SET_MASK(u8PDT_FW_Tunnel_Status, PDT_ERROR);
						}
						else
						{
							switch (System_Pd_type)
							{
							case RTK_PD:
							case TI_PD:
								for (wMoveCNT = 0; wMoveCNT < wPFT_I2C_BYTE_COUNT; wMoveCNT++)
								{
									PDT_I2C_DATA[wMoveCNT] = PDT_I2C_DATA[wMoveCNT + 1];
									PDT_I2C_DATA[wMoveCNT + 1] = 0;
								}

								break;
							}
						}
					}
					else
					{
						switch (System_Pd_type)
						{
						case RTK_PD:
							PDT_I2C_CRC_Check_Byte = PDT_I2C_Byte_Count;
							PDT_I2C_DATA[0] = PDT_I2C_CMD[0];
							break;

						case IFX_PD:
						case TI_PD:
							for (wMoveCNT = wPFT_I2C_BYTE_COUNT; wMoveCNT > 0; wMoveCNT--)
							{
								PDT_I2C_DATA[wMoveCNT + 1] = PDT_I2C_DATA[wMoveCNT - 1];
							}

							PDT_I2C_DATA[0] = PDT_I2C_CMD[0];
							PDT_I2C_DATA[1] = PDT_I2C_CMD[1];
							break;

						default :
							PDT_I2C_Byte_Count = PDT_I2C_CMD[0];
							PDT_I2C_CRC_Check_Byte = wPFT_I2C_BYTE_COUNT;
							break;
						}

#if (!I2C_RAM_DEBUG)

						switch (System_Pd_type)
						{
						case IFX_PD:
						case TI_PD:
							ret = I2CCompatibleWrite2Read(u8PDT_I2C_Channel, (u8PDT_I2C_Addr & 0xFE)
														  ,(wPFT_I2C_BYTE_COUNT + 2), &PDT_I2C_DATA[0]
														  ,0, &PDT_I2C_DATA[0]);
							break;

						case RTK_PD:
						default:
							ret = I2CCompatibleWrite2Read(u8PDT_I2C_Channel, (u8PDT_I2C_Addr & 0xFE)
														  ,(wPFT_I2C_BYTE_COUNT + 2), &PDT_I2C_Byte_Count
														  ,0,&PDT_I2C_DATA[0]);
							break;
						}

						if (!ret)
						{
							/* Exception Handler for I2C write protocol */
							SET_MASK(u8PD_FW_Tunnel_Status, PFT_ERROR);
						}
						else
						{
							for (wMoveCNT = 0; wMoveCNT < (wPFT_I2C_BYTE_COUNT + 2); wMoveCNT++)
							{
								PDT_I2C_DATA[wMoveCNT] = 0x00;
							}
						}

#endif
					}

					CLEAR_MASK(u8PDT_FW_Tunnel_Status, PDT_BUSY);
					u8PDT_I2C_Addr = 0;
				}
			}
		}
	}
}

/*
 * Initialize variable of i2c_tunnel (Interface) for PD FW update
 */
static void i2c_tunnel_init(UINT8 bWIP)
{
	UINT16 wMoveCNT;
	u8PFT_I2C_Addr = 0;
	PFT_I2C_CMD[0] = 0;
	PFT_I2C_CMD[1] = 0;
	PFT_I2C_Byte_Count = 0;
	PFT_I2C_CRC_Check_Byte = 0;

	for (wMoveCNT = 0; wMoveCNT < PFT_I2C_DATA_SIZE; wMoveCNT++)
	{
		PFT_I2C_DATA[wMoveCNT] = 0x00;
	}

	if (bWIP)
	{
		SET_MASK(u8PD_FW_Tunnel_Misc, PFT_WIP);
	}
	else
	{
		CLEAR_MASK(u8PD_FW_Tunnel_Misc, PFT_WIP);
	}
}

#if (TYPEC_PD_SUPPORT)
/*
 * Start and stop command PD FW update
 */
void pd_fw_update_start_stop(UINT8 bFSM)
{
	UINT8 u8_pd_port;

	if (bFSM)
	{
		/*
		 * PD service stop and enter PD FW update process
		 */
		switch (System_Pd_type)
		{
#if ((TYPEC_PD_TYPE & TI_PD) || (TYPEC_PD_TYPE & RTK_PD))

		case TI_PD:
		case RTK_PD:
			for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
			{
				SET_MASK(asPDDataS[u8_pd_port].Status0, PdStopService);
			}

			break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

		case IFX_PD:
			SET_MASK(u8PD_Select_Flag1, PD_Flash);
			break;
#endif
		}

		u8PFT_I2C_Channel = SmPD_Ch;
		u8I2C_Channel_Use_Status = I2C_Channel_Use_STATUS_PD;
		i2c_tunnel_init(TRUE);
	}
	else
	{
		/*
		 * stop / done of PD FW update process
		 */
		if (IS_MASK_SET(u8PD_FW_Tunnel_Misc, PFT_WIP))
		{
			switch (System_Pd_type)
			{
#if (TYPEC_PD_TYPE & TI_PD)

			case TI_PD :
				for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
				{
					CLEAR_MASK(asPDDataS[u8_pd_port].Status0, PdStopService);
				}

				break;
#endif
#if (TYPEC_PD_TYPE & RTK_PD)

			case RTK_PD:
				for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
				{
					CLEAR_MASK(asPDDataS[u8_pd_port].Status0, PdStopService);
				}

				realtek_Oem_Pd_Init();
				pPPM.power_on_delay = 1000;
				break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

			case IFX_PD :
				CLEAR_MASK(u8PD_Select_Flag1, PD_Flash);
				SET_MASK(u8PD_Select_Flag1, PD_Flash_done);
				break;
#endif
			}

			u8I2C_Channel_Use_Status = I2C_Channel_Use_STATUS_NAP;
			/*
			 * Clear all of PD FW Tunnel Variables
			 */
			u8PD_FW_Tunnel_Status = 0;
			i2c_tunnel_init(FALSE);
		}
	}
}

/*
 *
 */
void PDFWupdateReset(void)		// 20240315 NEED TO CHECK
{
#if (TYPEC_PD_TYPE & TI_PD)
	BYTE i;
#endif

	if ((SystemIsS4 || SystemIsS5 || SystemIsDS5) && IS_MASK_SET(u8SYSTEM_STATUS,TBTUpdate))
	{
		// is PD chipset is C version!!
		if (u8PD_TBT_Update_RST_Time!=0x00)
		{
			u8PD_TBT_Update_RST_Time--;
			return;
		}

		switch (u8PD_Reset_Step)
		{
		case PDStep_UpdateDone :
#if (TYPEC_PD_TYPE & TI_PD)
			if (System_Pd_type == TI_PD)
			{
				for (i = 0 ; i<PD_PortAll ; i++)
				{
					SET_MASK(asPDDataS[i].Status0,PdStopService);
				}
			}

#endif
#if (BAT_CHARGER_SUPPORT)
			/* let system into learning mode */
			SET_MASK(u8BAT1_MISC,bat1_force_dischg);
			SET_MASK(u8BAT1_MISC,pcu_mode_enter);
			/* handle battery discharging */
			ProcessBatDischarging();
			ReloadLearnSetting();
#endif
			/* set delay 2 s */
			u8PD_TBT_Update_RST_Time = 20;
			u8PD_Reset_Step = PDStep_HReset;
			break;

		case PDStep_HReset :
			PD_RESET_ON_X(250);
			/* set delay 300ms */
			u8PD_TBT_Update_RST_Time = 3;
			u8PD_Reset_Step = PDStep_HResetOff;
			break;

		case PDStep_HResetOff:
			PD_RESET_OFF();
			u8PD_Reset_Step = PDStep_ECWDT;
			break;

		case PDStep_ECWDT :
			BRAM[63]=0x55;
			u8EC_WDT_Reset = 1;
			break;
		}
	}
}

static void pd_dump_tool_i2c_tunnel_init(UINT8 bWIP)
{
	UINT16 wMoveCNT;
	u8PDT_I2C_Addr = 0;
	PDT_I2C_CMD[0] = 0;
	PDT_I2C_CMD[1] = 0;
	PDT_I2C_Byte_Count = 0;
	PDT_I2C_CRC_Check_Byte = 0;

	for (wMoveCNT = 0; wMoveCNT < PDT_I2C_DATA_SIZE; wMoveCNT++)
	{
		PDT_I2C_DATA[wMoveCNT] = 0x00;
	}

	if (bWIP)
	{
		SET_MASK(u8PDT_FW_Tunnel_Misc, PFT_WIP);
	}
	else
	{
		CLEAR_MASK(u8PDT_FW_Tunnel_Misc, PFT_WIP);
	}
}

void pd_dump_tool_start_stop(BYTE bFSM)
{
	if (bFSM)
	{
		u8I2C_Channel_Use_Status = I2C_Channel_Use_STATUS_Tool;
		pd_dump_tool_i2c_tunnel_init(TRUE);
	}
	else
	{
		u8I2C_Channel_Use_Status = I2C_Channel_Use_STATUS_NAP;
		u8PDT_FW_Tunnel_Status = 0;
		pd_dump_tool_i2c_tunnel_init(FALSE);
	}
}

#endif
#endif
