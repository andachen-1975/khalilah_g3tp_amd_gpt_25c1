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

/**
 * @brief Handles I2C tunnel operations for PD and Tool channels.
 *
 * This function manages I2C communication tunnels based on the current system state and
 * the status of I2C channels. It supports different PD controller types (RTK_PD, IFX_PD, TI_PD)
 * and handles both read and write operations for PD and Tool channels.
 *
 * The function performs the following:
 * - Checks if the system is in S0 state and if the I2C channel is active.
 * - For PD channel (when status is PD):
 *   - If a valid I2C address and WIP flag are set, processes read or write operations
 *     according to the PD controller type.
 *   - Handles data movement, CRC checks, and error/status flags.
 *   - Clears the busy flag and resets the I2C address after operation.
 * - For Tool channel (when status is Tool):
 *   - Similar handling as PD channel, but with different buffer sizes and status flags.
 *   - Processes read/write operations and manages data buffers accordingly.
 * - Uses the I2CCompatibleWrite2Read function for actual I2C transactions.
 * - Handles error conditions by setting appropriate error flags.
 *
 * Note:
 * - The function uses several global variables and macros for status and data management.
 * - Some code sections are conditionally compiled based on the I2C_RAM_DEBUG macro.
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

/**
 * @brief Initializes the I2C tunnel state and related variables.
 *
 * This function resets the I2C tunnel command, address, byte count, CRC check byte,
 * and clears the data buffer. It also sets or clears the PFT_WIP (Write In Progress)
 * flag in the u8PD_FW_Tunnel_Misc variable based on the input parameter.
 *
 * @param bWIP If non-zero, sets the PFT_WIP flag to indicate write in progress;
 *             otherwise, clears the flag.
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
/**
 * @brief Starts or stops the PD (Power Delivery) firmware update process.
 *
 * This function manages the transition into and out of the PD firmware update process,
 * depending on the value of the input parameter `bFSM`.
 *
 * When `bFSM` is non-zero (TRUE), the function:
 *   - Stops the PD service for the current PD type (TI_PD, RTK_PD, or IFX_PD).
 *   - Sets appropriate flags or masks to indicate the PD service is stopped or in FW update mode.
 *   - Initializes the I2C tunnel for PD communication.
 *
 * When `bFSM` is zero (FALSE), the function:
 *   - Checks if a PD firmware update is in progress.
 *   - Restores the PD service for the current PD type.
 *   - Clears or sets flags/masks as appropriate to indicate the end of the FW update process.
 *   - Re-initializes the I2C tunnel for normal operation.
 *   - Clears all PD FW tunnel variables.
 *
 * @param bFSM
 *        TRUE  - Start the PD firmware update process (stop PD service and prepare for update).
 *        FALSE - Stop or complete the PD firmware update process (restore PD service and cleanup).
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

/**
 * @brief Handles the reset and update sequence for the PD firmware update process.
 *
 * This function manages the step-by-step reset process required during a PD (Power Delivery)
 * firmware update, particularly for systems in S4, S5, or DS5 states and when a Thunderbolt (TBT)
 * update is pending. The function uses a state machine (u8PD_Reset_Step) to perform the following:
 *   - Stops PD services if using a TI PD chipset.
 *   - Forces the battery into discharge/learning mode if battery charger support is enabled.
 *   - Initiates hardware reset sequences with appropriate delays.
 *   - Triggers an EC watchdog timer reset at the final step.
 *
 * The function uses a countdown timer (u8PD_TBT_Update_RST_Time) to manage delays between steps.
 * It is intended to be called periodically (e.g., from a system tick or main loop).
 *
 * @note This function is conditionally compiled based on TYPEC_PD_TYPE and BAT_CHARGER_SUPPORT macros.
 * @note The function assumes the existence of several global variables and macros for system state,
 *       PD port management, and battery control.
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

/**
 * @brief Initializes the I2C tunnel for the PD dump tool.
 *
 * This function resets the I2C tunnel state by clearing the address, command,
 * byte count, CRC check byte, and data buffer. It also sets or clears the
 * Work-In-Progress (WIP) flag in the tunnel miscellaneous status based on the
 * input parameter.
 *
 * @param bWIP If non-zero, sets the WIP flag; otherwise, clears the WIP flag.
 */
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

/**
 * @brief Starts or stops the PD dump tool I2C tunnel based on the FSM state.
 *
 * This function initializes or deinitializes the PD dump tool I2C tunnel depending on the value of the input parameter.
 * If the input parameter `bFSM` is non-zero (TRUE), the function sets the I2C channel status to tool mode and initializes the tunnel.
 * If `bFSM` is zero (FALSE), it sets the I2C channel status to NAP mode, resets the firmware tunnel status, and deinitializes the tunnel.
 *
 * @param bFSM Boolean flag indicating whether to start (TRUE) or stop (FALSE) the PD dump tool I2C tunnel.
 */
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
