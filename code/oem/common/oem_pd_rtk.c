//*****************************************************************************
// Filename: OEM_PD_RTK.c  For Chipset: ITE.IT85XX
//
// Function: USB-C Power delivery chip function example
//
// Author: ITE
//
// Created on: 2017/xx/xx
//
// Copyright (c) 2009 - , ITE Tech. Inc. All Rights Reserved.
//*****************************************************************************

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

#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & RTK_PD))

#define CSD_Mode_Sink 			0
#define CSD_Mode_Drp  			1
#define CSD_Mode_Src  			2

/* static function prototype */
static UINT8 i2c_rt_have_received_Alert(UINT8 portnum_on_vendor_pd);
static UINT8 i2c_rt_ack_cc_ci(UINT8 portnum_on_vendor_pd);
static UINT8 i2c_rt_lpm_get_status(UINT8 portnum_on_vendor_pd);
static void rt_check_oem_policy_function(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd);
static void rt_check_int_event(UINT8 portnum_in_total_pd);
static void rt_lpm_get_error_status(UINT8 portnum_on_vendor_pd);
static void rt_lpm_get_connector_status(UINT8 portnum_on_vendor_pd);
static void rt_lpm_get_cable_property(UINT8 portnum_on_vendor_pd);
static void rt_lpm_get_pdos(UINT8 portnum_on_vendor_pd);
static void rt_lpm_get_cam_supported(UINT8 portnum_on_vendor_pd);
static void rt_lpm_get_alternate_mode(UINT8 portnum_on_vendor_pd);
static void rt_lpm_get_current_cam(UINT8 portnum_on_vendor_pd);
static void rt_ppm_null(UINT8 portnum_on_vendor_pd);
static void rt_ppm_reset(UINT8 portnum_on_vendor_pd);
static void rt_lpm_con_reset(UINT8 portnum_on_vendor_pd);
static void rt_lpm_ack_cc_ci(UINT8 portnum_on_vendor_pd);
static void rt_lpm_set_notification_enable(UINT8 portnum_on_vendor_pd);
static void rt_lpm_get_capability(UINT8 portnum_on_vendor_pd);
static void rt_lpm_get_connector_capability(UINT8 portnum_on_vendor_pd);
static void rt_lpm_set_uor(UINT8 portnum_on_vendor_pd);
static void rt_lpm_set_pdr(UINT8 portnum_on_vendor_pd);
static void rt_lpm_set_uom(UINT8 portnum_on_vendor_pd);
static void rt_lpm_set_pdm(UINT8 portnum_on_vendor_pd);
static void rt_lpm_set_new_cam(UINT8 portnum_on_vendor_pd);
static UINT8 rt_lpm_set_mod_id(UINT8 portnum_on_vendor_pd);
static UINT8 rt_lpm_get_mod_id(UINT8 portnum_on_vendor_pd);

static UINT8 rt_PD_null(UINT8 portnum_on_vendor_pd, UINT8 portnum_in_total_pd);
static UINT8 rt_PD_INIT(UINT8 portnum_on_vendor_pd, UINT8 portnum_in_total_pd);
static UINT8 rt_PD_GetPDO(UINT8 portnum_on_vendor_pd, UINT8 portnum_in_total_pd);
static UINT8 rt_PD_SetPwrSwitch(UINT8 portnum_on_vendor_pd, UINT8 portnum_in_total_pd);
static UINT8 rt_PD_reconnect(UINT8 portnum_on_vendor_pd, UINT8 portnum_in_total_pd);
static UINT8 rt_PD_getvdm(UINT8 portnum_on_vendor_pd, UINT8 portnum_in_total_pd);
static UINT8 rt_PD_sendvdm(UINT8 portnum_on_vendor_pd, UINT8 portnum_in_total_pd);
static UINT8 rt_PD_GetVDO(UINT8 portnum_on_vendor_pd, UINT8 portnum_in_total_pd);
static UINT8 rt_PD_GetIcStatus(UINT8 portnum_on_vendor_pd, UINT8 portnum_in_total_pd);
static UINT8 rt_PD_Set_TPC_CSD_OpMode(UINT8 portnum_on_vendor_pd, UINT8 portnum_in_total_pd);
static UINT8 rt_PD_mux_reset(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd);
static UINT8 rt_PD_SetSrcPdo(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd);
static UINT8 rt_PD_SetSnkPdo(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd);
static UINT8 rt_PD_SetPrSwap(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd);
static UINT8 rt_PD_Set_DP_CFG_VDO(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd);
static UINT8 rt_PD_SetAlert(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd);
static UINT8 rt_PD_SetModId(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd);
static UINT8 rt_PD_GetModId(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd);
static UINT8 rt_PD_SetPdReset(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd);
static UINT8 rt_PD_SetAuxmuxAuto(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd);
static UINT8 rt_PD_Set_BBR(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd);
static UINT8 rt_PD_Set_SYS_PWR_STATE(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd);
#if SUPPORT_REIMER_UPDATE
	static UINT8 rt_PD_Set_Retimer_FW_Update_Mode(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd);
#endif //SUPPORT_REIMER_UPDATE
static UINT8 rt_PD_GetPwrState(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd);
static void rt_PD_Init_Var(UINT8 PortN,UINT8 all);
static void rt_PD_UnconstrainedPwrCtrl(void);

#if (TYPEC_PD_CHARGER)
	static void Oem_Pd_CheckPortPwr(void);
	static void Oem_Pd_CheckPortLimit(void);
	static void rtkOem_Pd_SetPortLimit(UINT8 port);
#endif


const sRtkPDConfigS  asRtkPDConfigS[] =
{
	{RT_PD_CH,RT_PD_SLAVEADDR,RT_ALT_PD_SLAVEADDR},
#if (PD_PortAll>=2)
	{RT_PD_CH,RT_PD2_SLAVEADDR,RT_ALT_PD2_SLAVEADDR},
#endif
};

/**
 * @brief Initializes the power-on delay parameter for the RTK PD module.
 *
 * This function sets the power_on_delay field of the pPPM structure to 1200,
 * configuring the delay time (in milliseconds or relevant units) required during
 * the power-on sequence of the RTK PD (Power Delivery) system.
 */
void RtkPDPowerOnInit(void)
{
	pPPM.power_on_delay = 1200;
}

/**
 * @brief Checks if any OEM command is busy for the specified port.
 *
 * Iterates through all PD flow entries for the given port and checks if any flow variable
 * is non-zero, indicating that an OEM command is currently busy.
 *
 * @param port The port index to check for busy OEM commands.
 * @return UINT8 Returns 1 if any OEM command is busy, 0 otherwise.
 */
UINT8 RtkCheckOemCmdBusy(UINT8 port)
{
	UINT8 i ;

	for (i = 0 ; i < PD_FLOWSIZE; i++)
	{
		if (asPDDataS[port].FlowVar!=0)
		{
			return 1;
		}
	}

	return 0;
}

/**
 * @brief Clears the interrupt status for a specified PD port.
 *
 * This function clears the interrupt status bit corresponding to the given
 * port number in the u8RtkPD_Port_Int register. It is typically used to
 * acknowledge or reset the interrupt flag for a particular vendor PD port.
 *
 * @param portnum_on_vendor_pd The port number (as an unsigned 8-bit integer)
 *        for which the interrupt status should be cleared.
 */
static void RtkClearIntStatus(UINT8 portnum_on_vendor_pd)
{
	CLEAR_MASK(u8RtkPD_Port_Int, BIT(portnum_on_vendor_pd));
}

/**
 * @brief Checks if the I2C interrupt is active for a given PD port.
 *
 * This function determines whether the I2C interrupt is active for the specified
 * port number (portnum_on_vendor_pd). It first checks if the interrupt flag is set
 * for the port. If not, it checks if the PD1 IRQ is asserted and if an alert has
 * been received on I2C port 0. If so, it updates the interrupt flags based on the
 * address in the I2C read buffer. The function returns TRUE if the interrupt is
 * active for the specified port, otherwise returns 0.
 *
 * @param portnum_on_vendor_pd The port number to check for I2C interrupt activity.
 * @return TRUE if the I2C interrupt is active for the specified port, 0 otherwise.
 */
UINT8 RtkCheckI2CIntActive(UINT8 portnum_on_vendor_pd)
{
	if (IS_MASK_SET(u8RtkPD_Port_Int, BIT(portnum_on_vendor_pd)))
	{
		return TRUE;
	}

	if (IS_PD1_IRQ_ASSERT())
	{
		if (i2c_rt_have_received_Alert(0))
		{
			if (PD_I2C_Read_Buffer[0] == asRtkPDConfigS[0].pd_addr)
			{
				SET_MASK(u8RtkPD_Port_Int, BIT(0));
			}
			else
			{
				SET_MASK(u8RtkPD_Port_Int, BIT(1));
			}
		}
	}

	if (IS_MASK_SET(u8RtkPD_Port_Int, BIT(portnum_on_vendor_pd)))
	{
		return TRUE;
	}

	return 0;
}

#ifndef SUP_RTK_UCSI_MSG
/**
 * @brief Checks the adapter-in status for a 2-port Power Delivery (PD) system.
 *
 * This function evaluates the power status of two PD ports (PD_Port1 and PD_Port2)
 * by checking if both have the PD_Ada bit set in their PwrStat fields. If both ports
 * have the adapter detected (PD_Ada set), it further checks if the specified port
 * (given by portnum_in_total_pd) has the PD_Enable bit set in its PwrStat field.
 * The function returns TRUE if either:
 *   - Both ports have adapter detected and the specified port is enabled, or
 *   - At least one of the ports does not have the adapter detected.
 * Otherwise, it returns FALSE.
 *
 * @param portnum_in_total_pd The index of the PD port to check for PD_Enable status.
 * @return BYTE Returns TRUE if the adapter-in condition is met, otherwise FALSE.
 */
UINT8 Check_2Port_PD_AdpIn(UINT8 portnum_in_total_pd)
{
	UINT8 result = FALSE;

	if (IS_MASK_SET(asPDDataS[PD_Port1].PwrStat, PD_Ada)
			&& IS_MASK_SET(asPDDataS[PD_Port2].PwrStat, PD_Ada))
	{
		if (IS_MASK_SET(asPDDataS[portnum_in_total_pd].PwrStat, PD_Enable))
		{
			result = TRUE;
		}
	}
	else
	{
		result = TRUE;
	}

	return result;
}

static UINT8 bk_chargestatus[2];
/**
 * @brief Checks and updates the battery charging status for a given PD port.
 *
 * This function evaluates the connection and power direction status of the specified
 * PD port. If the port is connected and acting as a consumer, and battery charging
 * detection is not already active, it checks if a 2-port PD adapter is present.
 * If so, it sets the battery charging status to normal charging, updates backup
 * charge status, sets a polling timer, and marks battery charging as detected.
 *
 * If the port is not connected or not a consumer, it resets the battery charging
 * detection and polling timer if the backup charge status indicates charging was
 * previously detected. Additionally, if the port is unplugged, it checks the other
 * PD port to see if an adapter is present and enabled, and updates the backup
 * charge status accordingly.
 *
 * @param eventmask Mask of events to check (unused in this function).
 * @param portnum_in_total_pd The PD port number to check (e.g., PD_Port1 or PD_Port2).
 */
static void RtkCheckBatChargeStatusStart(UINT16 eventmask,UINT8 portnum_in_total_pd)
{
	if ((pPPM.uECevent_Port[portnum_in_total_pd].field.b1ConStatus == typec_connector_in)
			&& (pPPM.uECevent_Port[portnum_in_total_pd].field.b1PowerDir == typec_connector_op_consumer))
	{
		if (pPPM.detect_battcharging == 0)
		{
			// +EDWU20250205
			if (Check_2Port_PD_AdpIn(portnum_in_total_pd))
			{
				pPPM.uECevent_Port[portnum_in_total_pd].field.batterychargingstatus = typec_battery_charging_status_normal_charging;
				bk_chargestatus[portnum_in_total_pd] = 0xff;
				pPPM.pollingbatterychargingstatus_time = 300;
				pPPM.detect_battcharging = 1;
			}
		}
	}
	else
	{
		// +EDWU20250303
		if (bk_chargestatus[portnum_in_total_pd] == 0xff)
		{
			pPPM.detect_battcharging = 0;
			pPPM.pollingbatterychargingstatus_time = 0;
			bk_chargestatus[portnum_in_total_pd] = 0x00;
		}

		// -EDWU20250303

		// +EDWU20250204
		if (portnum_in_total_pd == PD_Port1) // Port1 plug out,
		{
			/* then check Port2 is plug in adpater */
			if (IS_MASK_SET(asPDDataS[PD_Port2].PwrStat, PD_Ada)
					&& IS_MASK_CLEAR(asPDDataS[PD_Port2].PwrStat, PD_Enable))
			{
				//RamDebug(0x51);
				//RamDebug(asPDDataS[PD_Port2].PwrStat);
				bk_chargestatus[PD_Port2] = 0xff;
			}
		}
		else  if (portnum_in_total_pd == PD_Port2)  // Port2 plug out,
		{
			/*  then check Port1 is plug in adpater */
			if (IS_MASK_SET(asPDDataS[PD_Port1].PwrStat, PD_Ada)
					&& IS_MASK_CLEAR(asPDDataS[PD_Port1].PwrStat, PD_Enable))
			{
				//RamDebug(0x52);
				//RamDebug(asPDDataS[PD_Port1].PwrStat);
				bk_chargestatus[PD_Port1] = 0xff;
			}
		}
	}
}

static void RtkCheckBatChargeStatus(UINT8 portnum_in_total_pd)
{
	UINT8 u8_battery_charge_status;
	u8_battery_charge_status = pPPM.uECevent_Port[portnum_in_total_pd].field.batterychargingstatus;
	UINT16 u16PD_WattNotChgLimit;
	UINT16 u16PD_WattSlowChgLimit;
	//UINT16 u16PD_MsgWatt;

	if ((pPPM.uECevent_Port[portnum_in_total_pd].field.b1ConStatus == typec_connector_in)
			&& (pPPM.uECevent_Port[portnum_in_total_pd].field.b1PowerDir == typec_connector_op_consumer))
	{
		if (pPPM.pollingbatterychargingstatus_time && Check_2Port_PD_AdpIn(portnum_in_total_pd))
			//if (pPPM.pollingbatterychargingstatus_time)
		{
			pPPM.pollingbatterychargingstatus_time--;

			if (pPPM.pollingbatterychargingstatus_time == 0)
			{
				if (pPPM.uECevent_Port[portnum_in_total_pd].field.b3PowerOpMode == typec_power_operation_pd)
				{
#if 1

					switch (u8SUITABLE_ADAPTER_ID)
					{
					case System_140W:
						u16PD_WattNotChgLimit  = K_UCSI_BC_NOT_CHARGE_140;
						u16PD_WattSlowChgLimit = K_UCSI_BC_SLOW_CHARGE_140;
						break;

					case System_100W:
						u16PD_WattNotChgLimit  = K_UCSI_BC_NOT_CHARGE_100;
						u16PD_WattSlowChgLimit = K_UCSI_BC_SLOW_CHARGE_100;
						break;

					case System_90W:
						u16PD_WattNotChgLimit  = K_UCSI_BC_NOT_CHARGE_90;
						u16PD_WattSlowChgLimit = K_UCSI_BC_SLOW_CHARGE_90;
						break;

					case System_65W:
						u16PD_WattNotChgLimit  = K_UCSI_BC_NOT_CHARGE_65;
						u16PD_WattSlowChgLimit = K_UCSI_BC_SLOW_CHARGE_65;
						break;

					case System_45W:
					default:
						u16PD_WattNotChgLimit  = K_UCSI_BC_NOT_CHARGE_45;
						u16PD_WattSlowChgLimit = K_UCSI_BC_SLOW_CHARGE_45;
						break;
					}

#endif

					if (u16PD_SysWatt)
					{
						if (u16PD_SysWatt >= (u16PD_WattNotChgLimit) && u16PD_SysWatt < (u16PD_WattSlowChgLimit))
						{
							//debug_test0 = 1;
							pPPM.uECevent_Port[portnum_in_total_pd].field.batterychargingstatus = typec_battery_charging_status_slow_charging;
						}
						else if (u16PD_SysWatt < (u16PD_WattNotChgLimit))
						{
							//debug_test0 = 2;
							pPPM.uECevent_Port[portnum_in_total_pd].field.batterychargingstatus = typec_battery_charging_status_not_charging;
						}
						else
						{
							//debug_test0 = 3;
							pPPM.uECevent_Port[portnum_in_total_pd].field.batterychargingstatus = typec_battery_charging_status_normal_charging;
						}
					}
					else
					{
						//debug_test0 = 4;
						pPPM.uECevent_Port[portnum_in_total_pd].field.batterychargingstatus = typec_battery_charging_status_not_charging;
						RamDebug(0xC1);
					}
				}
				else
				{
					pPPM.uECevent_Port[portnum_in_total_pd].field.batterychargingstatus = typec_battery_charging_status_not_charging;
					RamDebug(0xC1);
				}
			}
			else
			{
				pPPM.uECevent_Port[portnum_in_total_pd].field.batterychargingstatus = typec_battery_charging_status_normal_charging;
			}
		}
	}
	else
	{
		pPPM.uECevent_Port[portnum_in_total_pd].field.batterychargingstatus = typec_battery_charging_status_not_charging;
	}

	if ((u8_battery_charge_status != pPPM.uECevent_Port[portnum_in_total_pd].field.batterychargingstatus) || bk_chargestatus[portnum_in_total_pd])
	{
		bk_chargestatus[portnum_in_total_pd] = 0;
		//pPPM.u16Event[portnum_in_total_pd] |= (pPPM.u16NotifyMask & (NT_BATTERY_CHARGING_STATUS_CHANGE|NT_CONNECT_CHANGE));
		pPPM.u16Event[portnum_in_total_pd] |= (pPPM.u16NotifyMask & (NT_BATTERY_CHARGING_STATUS_CHANGE));
		//debug_test1[portnum_in_total_pd] = pPPM.uECevent_Port[portnum_in_total_pd].field.batterychargingstatus;
	}
}

/**
 * @brief Handles power path change events for a specified port.
 *
 * This function is called when a battery charging detection event occurs.
 * It checks if both PD ports are in adapter mode. If so, it updates the
 * battery charging status and event notification flags for both ports,
 * ensuring that only one port is marked as charging at a time.
 *
 * @param Port_Num The port number (e.g., PD_Port1 or PD_Port2) for which the power path change is being handled.
 *
 * @note
 * - Resets the battery charging detection flag.
 * - Updates battery charging status and event notification masks for both ports.
 * - Calls RamDebug with different codes depending on which port triggered the event.
 */
void RtkChgPwrPath_Hook(UINT8 Port_Num)
{
	if (pPPM.detect_battcharging)
	{
		pPPM.detect_battcharging = 0;

		// +EDWU20250207
		if (IS_MASK_SET(asPDDataS[PD_Port1].PwrStat, PD_Ada)
				&& IS_MASK_SET(asPDDataS[PD_Port2].PwrStat, PD_Ada))
		{
			if (Port_Num == PD_Port1)
			{
				pPPM.uECevent_Port[PD_Port2].field.batterychargingstatus = typec_battery_charging_status_not_charging;
				pPPM.u16Event[PD_Port2] |= (pPPM.u16NotifyMask & (NT_CONNECT_CHANGE));
				pPPM.u16Event[PD_Port1] |= (pPPM.u16NotifyMask & (NT_BATTERY_CHARGING_STATUS_CHANGE));
				RamDebug(0x60);
			}
			else
			{
				pPPM.uECevent_Port[PD_Port1].field.batterychargingstatus = typec_battery_charging_status_not_charging;
				pPPM.u16Event[PD_Port1] |= (pPPM.u16NotifyMask & (NT_CONNECT_CHANGE));
				pPPM.u16Event[PD_Port2] |= (pPPM.u16NotifyMask & (NT_BATTERY_CHARGING_STATUS_CHANGE));
				RamDebug(0x61);
			}
		}

		// -EDWU20250207
	}
}
// -EDWU20250206
#endif // (SUP_RTK_UCSI_MSG)

/**
 * @brief Sends an I2C command to acknowledge and clear interrupt status for a specified PD port.
 *
 * This function prepares a command structure in the I2C write buffer to acknowledge
 * and clear interrupt status flags for the given port. It sets the appropriate fields
 * in the buffer, including the command code, reserved byte, write data length, port number,
 * interrupt status mask values, and command complete acknowledgment. The function then
 * initiates an I2C write-read operation to the PD controller using the configured channel
 * and address for the specified port.
 *
 * ACK_CC_CI (Acknowledge Command Completion and/or Change Indication) : 0x0A
 * This Command is used by PPM (Platform Policy Manager) to acknowledge to the TCPM that the PPM received
 * and processed a Command Completion and/or Port Change Indication.
 *
 * command [0] = 0x0A
 * command [1] = 0x07 (write data length)
 * data [1] = 0x00 (port number)
 * data [5:2] = Change Indication Mask
 * data [6] = b[0] : 	Command Completed Acknowledge
 * 						1-The PPM shall set this field to a one to acknowledge that a command completed
 *
 * @param portnum_on_vendor_pd The index of the PD port in the vendor-specific configuration array.
 * @return UINT8 Result of the I2CCompatibleWrite2Read operation.
 */
static UINT8 i2c_rt_ack_cc_ci(UINT8 portnum_on_vendor_pd)
{
	rt_ack_cc_ci_s *s = (rt_ack_cc_ci_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x0A;
	s->reserve = 0x00;
	s->wr_data_len = 0x07;
	s->port_num = 0;
	s->DATA_32[0] = RT_INT_STATUS_MASK[0];	/* This flag will clear INT status */
	s->DATA_32[1] = RT_INT_STATUS_MASK[1];	/* This flag will clear INT status */
	s->DATA_32[2] = RT_INT_STATUS_MASK[2];	/* This flag will clear INT status */
	s->DATA_32[3] = RT_INT_STATUS_MASK[3];	/* This flag will clear INT status */
	s->command_complete_ack = 1;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,9,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/**
 * @brief Retrieves the ping status from the I2C-compatible PD controller for the specified port.
 *
 * This function communicates with the PD controller over I2C to obtain the current ping status.
 * The ping status is encoded in the response as follows:
 *   - CMD_STS b[1:0]:
 *       - 0b00: Not processed or in process
 *       - 0b01: Complete
 *       - 0b10: Deferred
 *       - 0b11: Error
 *   - Data_Length b[7:1]: Length of the data
 *
 * A GET_PING_STATUS is implemented by Receive Byte defined in SMBUS Protocol,
 * which is used by the PPM to polling the command status after write command
 * to the TCPM.
 * If write command finish, PPM need to wait [5ms -10ms] for get command status,
 * some of the special command related with port partner (ex: Set_UOR/Set_PDR..)
 * may need more time to check status.
 *
 * @param portnum_on_vendor_pd The index of the port in the vendor PD configuration array.
 * @return UINT8 The result of the I2C read operation, containing the ping status.
 */
UINT8 i2c_rt_get_ping_status(UINT8 portnum_on_vendor_pd)
{
	/*
	 * Ping Status :
	 * CMD_STS b[1:0]	= 2'b00 : not processed or in process
	 * 					  2'b01 : Complete
	 * 					  2'b10 : Deferred
	 * 					  2'b11 : Error
	 * Data_Length b[7:1]
	 */
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,0,PD_I2C_Write_Buffer,1,PD_I2C_Read_Buffer);
}

/**
 * @brief Reads the MESSAGEOUT buffer from an external I2C RT LPM device for a given port.
 *
 * This function attempts to read a block of data (up to 32 bytes) from the MESSAGEOUT register (0x80)
 * of the PD controller associated with the specified port. The data is response from alert or command
 * and read into the global buffer PD_I2C_Read_Buffer. The message format defined by the command.
 * If the read is successful, the global variable u8RtkPD_Message_Len is updated
 * with the number of bytes read.
 *
 * @param portnum_on_vendor_pd The index of the port in the asRtkPDConfigS array, representing the target PD controller.
 * @return UINT8 Returns 0 on success, or a non-zero value if the read operation failed.
 */
UINT8 i2c_rt_lpm_ext_get_MESSAGEOUT(UINT8 portnum_on_vendor_pd)
{
	UINT8 ret;
	PD_I2C_Read_Buffer[0] = 0;
	PD_I2C_Read_Buffer[1] = 0;
	ret = bRSMBusBlock(asRtkPDConfigS[portnum_on_vendor_pd].channel
					   ,SMbusRBK,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
					   ,0x80,PD_I2C_Read_Buffer,32);

	if (ret)
	{
		u8RtkPD_Message_Len = u8SMbus_Byte_Count;
	}

	return ret;
}

/**
 * @brief Checks if an I2C alert has been received on the specified PD port.
 *
 * This function performs an I2C-compatible write-then-read operation to determine
 * if an alert has been received for the given port number on the vendor PD.
 *
 * @param portnum_on_vendor_pd The index of the PD port to check.
 * @return UINT8 Result of the I2C write-then-read operation, indicating alert status.
 */
static UINT8 i2c_rt_have_received_Alert(UINT8 portnum_on_vendor_pd)
{
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].alt_addr
								   ,0,PD_I2C_Write_Buffer,1,PD_I2C_Read_Buffer);
}

/*
 * GET_Realtek_STATUS : 0x09
 */
/*
 * GET_Realtek_STATUS :
 * This command is used by PPM to get current status of TCPM identified by this
 * command.
 *
 * command [0] = 0x09
 * command [1] = 0x03 (write data length)
 * data [0] = 0x00 (0ffset)
 * data [1] = 0x00 (port number)
 * data [2] = 0x0E (read data byte length)
 *
 * The RTK PD status
 * B[0] = byte count
 * B[4:1] = Indicate the types of status changes that have event occurred on
 * 			the port
 * B[5] =
 * 		b[0] Supply : Indicate the type of supply that is attached to this Port
 * 		b[3:1] Port Operation Mode :
 * 				0-no consumer
 * 				1-USB default
 * 			 	2-BC
 * 				3-PD
 * 				4-Type-C 1.5A
 * 				5-Type-C 3A
 * 		b[4] Insertion Detect : Indicate the current status of whether a cable
 * 			is plugged into this port.
 * 		b[5] PD Capable Cable : Indicate the current status of whether a PD
 * 			Capable cable is plugged into this port.
 * 		b[6] Power Direction : Indicate whether the port is operating as a
 * 			consumer(0) or provider(1)
 * 		b[7] Connect Status : Indicates the current connect status of the
 * 			connector. Unattached(0)/Attached(1)
 * B[6] = Port Partner Flags : only valid when the Connect Status=1
 * 		b[0] USB
 * 		b[1] Alternate Mode
 * 		b[3] HP Alt Mode Enter
 * 		b[4] TBT Alt Mode Enter
 * B[10:7] = Request Data Object
 * B[11] =
 * 		b[2:0] Port Partner Type :
 * 				1-DFP attached
 * 				2-UFP attached
 * 			 	4-Powered Cable/UFP attached
 * 				5-Debug Accessory attached
 *			 	6-Audio Adapter Accessory attached
 *		b[5] PD Sourcing Vconn : Port is sourcing Vconn(1) or not
 *			sourcing Vconn(0)
 *		b[6] PD responsible for VCONN : Indicates that whether the port is
 *			responsible for sourcing Vconn
 *		b[7] PD AMS in Progress : 0??淳_xx_Ready / 1??涼 AMS in Progress
 * B[12] =
 * 		b[3:0] Last or current PD AMS :
 * 				0x01-Power Role Swap
 * 				0x02-Data Role Swap
 * 				0x03-Vconn Swap
 * 				0x04-Power Negotiation
 * 				0x06-Soft Reset
 * 				0x07-Hard Reset
 * 				0x08-GotoMin
 * 				0x09-Get Sink Caps
 * 				0x0A-Get Source Caps
 * 				0x0B-VDM
 * 		b[4] Port Partner not support PD : Port partner not support PD(1) or may support PD(0).
 * 		b[5] Plug Direction : Obverse(0) or Reverse(1)
 * 		b[6] DP Role : DP Sink(0) or DP Source(1)
 * 		b[7] PD Connected : PD has exchanged pd message and goodcrc(1) or not
 * 			exchanged pd message and goodcrc(0)
 * B[13] =
 * 		b[1:0] VBSIN_EN switch status :
 * 				0-Off
 * 				1-Diode
 * 				3-On
 * 		b[3:2] LP_EN switch status :
 * 				0-Off
 * 				1-Diode
 * 				3-On
 * 		b[5:4] Cable spec version :
 * 				0-PD version 1.0
 * 				1-PD version 2.0
 * 			 	2-PD version 3.0
 * 		b[7:6] Port partner spec version :
 * 				0-PD version 1.0
 * 				1-PD version 2.0
 * 			 	2-PD version 3.0
 * B[14] =
 * 		b[2:0] Alt mode related status :
 * 				0-Discover Identity Not
 * 			 	1-Discover Identity Done
 * 				2-Discover SVID Done
 * 			 	3-Discover Mode Done
 * 				4-Enter Mode Done
 * 			 	5-DP Status update Command Done
 * 				6-DP Configure Command Done
 * 		b[3] DP Lane SWAP setting : 0-Not SWAP / 1-DP Lane SWAP
 * 		b[4] Contract valid : 0-contract is invalid / 0-contract is valid
 * 		b[5] Unchunked extended message support :
 * 				0-Unchunked support
 * 			 	1-only support chunked message transmit and not support unchunked message transmit
 * 		b[6] fr_swap support : 0-fr swap not supported / 1-fr swap supported
 *
 */
/**
 * @brief Retrieves the status from the RT LPM (Local Policy Manager) device via I2C for a specified port.
 *
 * This function prepares a command structure in the I2C write buffer to request the status
 * from the RT LPM device. It then performs an I2C write-then-read operation to obtain the status.
 *
 * @param portnum_on_vendor_pd The index of the port in the vendor PD configuration array.
 * @return UINT8 The result of the I2CCompatibleWrite2Read operation, typically indicating success or failure.
 */
static UINT8 i2c_rt_lpm_get_status(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_get_status_s *s = (rt_lpm_get_status_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x09;
	s->wr_data_len = 0x03;
	s->offset = 0;
	s->port_num = 0;
	s->sts_len = 0x0E;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,5,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/**
 * @brief Checks and applies OEM-specific policy functions for a given PD port.
 *
 * This function processes the status of a USB Type-C/PD port, applying various OEM-specific
 * workarounds and policy decisions based on the current connection and power status.
 * It handles AMD boot-time USB disk detection, power negotiation, Type-C current mode
 * selection, HP Alt Mode events, and VDM (Vendor Defined Message) handling.
 *
 * @param portnum_on_vendor_pd   The port number as recognized by the vendor PD implementation.
 * @param portnum_in_total_pd    The port number in the total PD port array.
 *
 * Functionality includes:
 * - AMD-specific workaround for USB disk detection during boot.
 * - Updates to power negotiation and PDO index based on connection and power direction.
 * - Type-C current mode selection and status flag updates.
 * - HP Alt Mode entry/exit event signaling.
 * - Debug and status incrementing on connector change.
 * - Handling of VDM received events and SVID acquisition.
 *
 * Conditional compilation is used for AMD boot-time disk detection, HP Alt Mode support,
 * and alternate VDM/Lenovo-specific flows.
 */
static void rt_check_oem_policy_function(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_lpm_get_status_status_data_s *s = (rt_lpm_get_status_status_data_s*)(PD_I2C_Read_Buffer);
#ifdef AMD_BOOTTIME_TYPEC_DISK

	/* AMD WA for detect USB Disk Plug in need 2 sec in boot time */
	if (s->connect_status)
	{
		if (s->port_partner_usb)
		{
			SET_MASK(u8EVENT_PENDING,evt_usbdisk);
		}
	}
	else
	{
		CLEAR_MASK(u8EVENT_PENDING,evt_usbdisk);
	}

#endif

	if ((s->connect_status) && (s->power_dir == typec_connector_op_consumer)
			&& (s->port_opt_mode == PWR_PD))
	{
		if ((s->statuschangeL.fbit.negotiated_power_level_change)
				|| (asPDDataS[portnum_in_total_pd].ContractCurrent == 0))
		{
			u8RtkPDO_Index[portnum_in_total_pd] = (s->pdo[3] >> 4) & 0x07;
			SET_MASK(asPDDataS[portnum_in_total_pd].FlowVar[0], rtGet_PDO);
			SET_MASK(asPDDataS[portnum_in_total_pd].FlowVar[2], rtGet_PORT_PWR);
			// +EDWU20250318
			pPPM.detect_battcharging = 0;
			// -EDWU20250318
		}
	}
	else
	{
		if ((s->connect_status) && (s->power_dir == typec_connector_op_consumer))
			//if (s->statuschangeL.fbit.power_operation_mode_change)
		{
			//RamDebug(0xCA);
			//RamDebug(s->port_opt_mode);
			if ((s->port_opt_mode == PWR_TYPEC_3A) || (s->port_opt_mode == PWR_TYPEC_HP_3A))
			{
				CLEAR_MASK(asPDDataS[portnum_in_total_pd].Status2,BIT2+BIT3);
				SET_MASK(asPDDataS[portnum_in_total_pd].Status2,PdTypeCCurrent1);
				SET_MASK(asPDDataS[portnum_in_total_pd].Status2,PdTypeCCurrent0);
			}
			else if (s->port_opt_mode == PWR_TYPEC_1_5A)
			{
				CLEAR_MASK(asPDDataS[portnum_in_total_pd].Status2,BIT2+BIT3);
				SET_MASK(asPDDataS[portnum_in_total_pd].Status2,PdTypeCCurrent1);
			}
			else //if (s->port_opt_mode == PWR_USB_TYPEC_DEFAULT)
			{
				CLEAR_MASK(asPDDataS[portnum_in_total_pd].Status2,BIT2+BIT3);
				SET_MASK(asPDDataS[portnum_in_total_pd].Status2,PdTypeCCurrent0);
			}
		}
	}

#if (HP_ALT_MODE_SUPPORT)

	if (s->port_partner_hp_alt_mode_enter == 1)
	{
		/*
		 * HP Alt Mode is active on this port
		 * Generate an event to core EC to indicate port partner has entered
		 * HP Alt Mode
		 */
		UsbcHpAltSetModeEnter(portnum_in_total_pd);
		//asPDDataS[portnum_in_total_pd].bdbg0++;
	}
	else
	{
		/*
		 * HP Alt Mode is not active
		 * Generate an event to core EC to indicate that port partner has exited
		 * HP Alt Mode
		 */
		UsbcHpAltSetModeExit(portnum_in_total_pd);
	}

#endif

	if (s->statuschangeH.fbit.connector_change)
	{
		asPDDataS[portnum_in_total_pd].bdbg2++;
	}

#if 0

	if (s->statuschangeH.fbit.connector_change && (s->connect_status)
			&& (s->lenovo_dock))
	{
		asVOLALTDataS[portnum_in_total_pd].PD_VOL_ALT_STATUS.field.VOL_ALTMode = 1;
		SET_MASK(asPDDataS[portnum_in_total_pd].FlowVar[0],send_vdm_get_lenovo_status);
	}

#if Support_VOL_P2P_MODE

	if (s->statuschangeH.fbit.connector_change && (s->connect_status)
			&& (s->lenovo_P2P))
	{
		asVOLALTDataS[portnum_in_total_pd].PD_VOL_ALT_P2P_STATUS.field.VOL_P2PMode = 1;

		if (s->power_dir == typec_connector_op_provider) //Only Source send VDM
		{
			asVOLALTDataS[portnum_in_total_pd].PD_VOL_ALT_STATUS.field.VDM_NEED_ACK = 0;
			SET_MASK(asPDDataS[portnum_in_total_pd].FlowVar[0],send_vdm_p2p_status);
			asVOLALTDataS[portnum_in_total_pd].PD_VOL_P2P_Local_VDO_STATUS.field.L_First_Connect = 1;
			asVOLALTDataS[portnum_in_total_pd].PD_VOL_P2P_Local_VDO_STATUS.field.L_First_Connect_Timeout = 4;
			P2P_control_step[portnum_in_total_pd] = Lenovo_p2p_flow_first_plug_in;
		}
		else
		{
		}
	}

#endif /* (Support_VOL_P2P_MODE) */

	if (s->statuschangeH.fbit.connector_change &&(!(s->connect_status)))
	{
		asVOLALTDataS[portnum_in_total_pd].PD_VOL_ALT_STATUS.field.VOL_ALTMode = 0;
	}

	PD_ClearVOLALTVariables(portnum_in_total_pd);
#if Support_VOL_P2P_MODE
	asVOLALTDataS[portnum_in_total_pd].PD_VOL_ALT_P2P_STATUS.field.VOL_P2PMode = 0;
#endif /* (Support_VOL_P2P_MODE) */
#else

	if (s->statuschangeUH.fbit.vdm_received)
	{
		if (!asPDDataS[portnum_in_total_pd].SVID)
		{
			asPDDataS[portnum_in_total_pd].get_svid_dly = 100;
			SET_MASK(asPDDataS[portnum_in_total_pd].FlowVar[0], rtGet_VDO);
		}

		SET_MASK(asPDDataS[portnum_in_total_pd].FlowVar[0], rtGet_VDM);
	}

#endif
}

/**
 * @brief Handles the RTK UCSI LPM (Local Policy Manager) event state machine for a given PD port.
 *
 * This function processes the LPM event for a specified vendor PD port and total PD port number.
 * It operates as a state machine, advancing through several steps to handle I2C interrupts,
 * status checks, message retrieval, and event acknowledgment. The function interacts with
 * hardware registers and buffers, and manages the state transitions based on the results
 * of various hardware and protocol checks.
 *
 * @param portnum_on_vendor_pd The vendor-specific port number for PD (Power Delivery).
 * @param portnum_in_total_pd The total PD port number in the system.
 *
 * @return UINT8
 *         - lpm_readevent_finish: If the LPM event processing is complete or should be terminated.
 *         - lpm_readevent_not_finish: If the LPM event processing is not yet complete and should continue.
 *
 * @note
 * - The function relies on several external variables, macros, and hardware-specific functions.
 * - State transitions are managed via the pPPM.u8finistate_step variable.
 * - Debug information is output using RTKPD_RamDebug at key points.
 * - Error handling resets the state machine to the initial step as needed.
 */
UINT8 read_rt_lpm_event(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_ucsi_lpm_read_event:
#ifndef SUP_RTK_UCSI_MSG
		RtkCheckBatChargeStatus(portnum_in_total_pd);
#endif

		// Reserved by Steven.
		//	if (IS_MASK_SET(asPDDataS[portnum_on_vendor_pd].FlowVar[0], rtGet_VDM))
		//	{
		//		return FALSE;
		//	}

		if (RtkCheckI2CIntActive(portnum_on_vendor_pd))
		{
			u8PD_SrvDone_Time = 3;	//delay 3 sec for adapter check and path open
			RTKPD_RamDebug(0xD0);
			RTKPD_RamDebug(rt_ucsi_lpm_read_event);
			RtkClearIntStatus(portnum_on_vendor_pd);
			pPPM.u8finistate_step++;
		}
		else
		{
			return lpm_readevent_finish;	/* No INT so just return */
		}

		break;

	case rt_ucsi_lpm_read_event_1:
		if (i2c_rt_lpm_get_status(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_ucsi_lpm_read_event_2:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				if (s->fbit.length)
				{
					pPPM.u8finistate_step++;
				}
				else
				{
					return lpm_readevent_finish;
				}
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				pPPM.u8finistate_step = rt_ucsi_lpm_read_event;
			}
		}

		break;

	case rt_ucsi_lpm_read_event_3:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			rt_check_oem_policy_function(portnum_on_vendor_pd,portnum_in_total_pd);
			rt_check_int_event(portnum_in_total_pd);
			pPPM.u8finistate_step++;
		}

		break;

	case rt_ucsi_lpm_read_event_4:
		if (IS_MASK_SET(u8SYS_MISC1,acpi_os))
		{
			return lpm_readevent_finish;
		}
		else if (i2c_rt_ack_cc_ci(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_ucsi_lpm_read_event_5:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				RTKPD_RamDebug(0xD0);
				RTKPD_RamDebug(rt_ucsi_lpm_read_event_5);
				return lpm_readevent_finish;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				pPPM.u8finistate_step = rt_ucsi_lpm_read_event;
			}
		}

		break;
	}

	return lpm_readevent_not_finish;
}



#if (0)	//(Support_VOL_P2P_MODE)

const UINT8  send_vdm_ack_vdm_with_update_p2p_status[]=
{
	0x12,0xA0,0xEF,0x17,
};

const UINT8  send_vdm_with_sink_ctl_request_status[]=
{
	0x13,0xA0,0xEF,0x17,
};

const UINT8  send_vdm_get_lenovo_notebook_status[]=
{
	vdm_cmd_reserve_get_lenovo_notebook_status,0xA0,0xEF,0x17,
};

const UINT8  send_vdm_sink_disable_request[]=
{
	vdm_cmd_reserve_sink_disable_requese,0xA0,0xEF,0x17,
};

/**
 * @brief Sends a Vendor Defined Message (VDM) for point-to-point (P2P) status over I2C for a specified port.
 *
 * This function prepares and sends a VDM to report the status of a Lenovo notebook over I2C.
 * It sets up the command structure, fills in the VDM header, and handles the case where an ACK is needed.
 * The function then writes the VDM data to the appropriate buffer and initiates an I2C write-read operation.
 *
 * @param portnum_on_vendor_pd The port number on the vendor PD to which the VDM should be sent.
 * @return UINT8 Returns the result of the I2CCompatibleWrite2Read operation.
 */
UINT8 i2c_rt_lpm_ext_send_vdm_p2p_status_vdm(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_send_p2p_vdm_s *s = (rt_lpm_send_p2p_vdm_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x0A;
	s->sub_cmd = 0x19;
	s->port_num = 0;
	memcpy(&s->vdm_head[0],&send_vdm_get_lenovo_notebook_status[0],4);

	if (asVOLALTDataS[portnum_on_vendor_pd].PD_VOL_ALT_STATUS.field.VDM_NEED_ACK)
	{
		s->vdm_head[0] = vdm_cmd_reserve_ack_vdm_with_get_lenovo_notebook_status;
	}

	PD_VOLALT_SetVDMsBuf_p2p(portnum_on_vendor_pd, &s->VDO1_S.vdo1[0]);
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr,0x0C
								   ,PD_I2C_Write_Buffer,0, PD_I2C_Read_Buffer,FALSE);
}

/**
 * @brief Sends a Vendor Defined Message (VDM) Sink Control VDM command over I2C to a specified PD port.
 *
 * This function prepares and sends a VDM Sink Control command using the I2C interface.
 * It constructs the command structure, sets the appropriate command and sub-command values,
 * copies the VDM header, and invokes the necessary buffer setup before performing the I2C write-read operation.
 *
 * @param portnum_on_vendor_pd The port number on the vendor PD to which the command is sent.
 * @return UINT8 Result of the I2C write-read operation.
 */
/*
UINT8 i2c_rt_lpm_ext_send_vdm_sink_ctl_vdm(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_send_p2p_vdm_s *s = (rt_lpm_send_p2p_vdm_s*)(PD_I2C_Write_Buffer);

	s->cmd = 0x08;
	s->wr_data_len = 0x0A;
	s->sub_cmd = 0x19;
	s->port_num = 0;
	memcpy(&s->vdm_head[0],&send_vdm_ack_vdm_with_update_p2p_status[0],4);
	PD_VOLALT_SetVDMsBuf_Sink_Ctl(portnum_on_vendor_pd, s);
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
				,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr,0x0C
				,PD_I2C_Write_Buffer,0, PD_I2C_Read_Buffer,FALSE);
}
*/


/**
 * @brief Sends a Vendor Defined Message (VDM) to disable sink control via I2C for a specified port.
 *
 * This function prepares and sends a VDM sink disable request using the I2C interface.
 * It constructs the VDM command structure, sets the appropriate command and sub-command,
 * copies the VDM header, and invokes the lower-level buffer and I2C write/read operations.
 *
 * @param portnum_on_vendor_pd The port number on the vendor PD controller to which the VDM should be sent.
 * @return UINT8 Returns the result of the I2CCompatibleWrite2Read operation.
 */
UINT8 i2c_rt_lpm_ext_send_vdm_sink_ctl_vdm(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_send_p2p_vdm_s *s = (rt_lpm_send_p2p_sink_disable_request_vdm_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x0A;
	s->sub_cmd = 0x19;
	s->port_num = 0;
	memcpy(&s->vdm_head[0],&send_vdm_sink_disable_request[0],4);
	PD_VOLALT_SetVDMsBuf_Sink_Ctl(portnum_on_vendor_pd, &s->VDO1_S.vdo1[0]);
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr,0x0C
								   ,PD_I2C_Write_Buffer,0, PD_I2C_Read_Buffer,FALSE);
}

/**
 * @brief Controls the sink functionality of a PD (Power Delivery) port via I2C.
 *
 * This function prepares and sends a control command to a specified PD port
 * using I2C communication. It sets up the command structure with the appropriate
 * command code, data length, sub-command, port number, and sink control value,
 * then performs an I2C write-read operation to the PD controller.
 *
 * @param portnum_on_vendor_pd The index of the PD port to control, corresponding
 *        to the vendor-specific PD configuration.
 *
 * @return UINT8 Result of the I2CCompatibleWrite2Read operation, typically indicating
 *         success or failure of the I2C transaction.
 */
UINT8 i2c_rt_Sink_Ctrl(UINT8 portnum_on_vendor_pd)
{
	rt_PD_Ctrl_s *s = (rt_PD_Ctrl_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x15;
	s->wr_data_len = 0x03;
	s->sub_cmd = 0;
	s->port_num = 0;
	s->PD_Ctrl =
		asVOLALTDataS[portnum_on_vendor_pd].PD_VOL_P2P_SINK_CTL.field.SINK_CTRL;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr,0x05
								   ,PD_I2C_Write_Buffer,0, PD_I2C_Read_Buffer,FALSE);
}

/*
 * Do PR_SWAP by INIT_PD_AMS()
 */
UINT8 i2c_rt_INIT_PD_AMS(UINT8 portnum_on_vendor_pd, UINT8 PD_AMS)
{
	rt_PD_Ctrl_s *s = (rt_PD_Ctrl_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x03;
	s->sub_cmd = 0x20;
	s->port_num = 0;
	s->PD_Ctrl = PD_AMS;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr,0x05
								   ,PD_I2C_Write_Buffer,0, PD_I2C_Read_Buffer,FALSE);
}
#endif /* (Support_VOL_P2P_MODE) */

const FUNCT_PTR_V_B  rt_lpm_driver[]=
{
	rt_ppm_null,						/* NULL							*/
	rt_ppm_reset,						/* CMD_PPM_RESET				0x01 (R)	*/
	rt_ppm_null,						/* CMD_CANCEL					0x02 (R)	*/
	rt_lpm_con_reset,					/* CMD_CONNECTOR_RESET			0x03 (R)	*/
	rt_lpm_ack_cc_ci,					/* CMD_ACK_CC_CI				0x04 (R)	*/
	rt_lpm_set_notification_enable,		/* CMD_SET_NOTIFICATION_ENABLE	0x05 (R)	*/
	rt_lpm_get_capability,				/* CMD_GET_CAPABILITY			0x06 (R)	*/
	rt_lpm_get_connector_capability,	/* CMD_GET_CONNECTOR_CAPABILITY	0x07 (R)	*/
	rt_lpm_set_uom,						/* CMD_SET_UOM					0x08 (O)	*/
	rt_lpm_set_uor,						/* CMD_SET_UOR					0x09 (R)	*/
	rt_lpm_set_pdm,						/* CMD_SET_PDM					0x0A (O)	*/
	rt_lpm_set_pdr,						/* CMD_SET_PDR					0x0B (R)	*/
	rt_lpm_get_alternate_mode,			/* CMD_GET_ALTERNATE_MODES		0x0C (O)	*/
	rt_lpm_get_cam_supported,			/* CMD_GET_CAM_SUPPORTED		0x0D (O)	*/
	rt_lpm_get_current_cam,				/* CMD_GET_CURRENT_CAM			0x0E (O)	*/
	rt_lpm_set_new_cam,					/* CMD_SET_NEW_CAM				0x0F (O)	*/
	rt_lpm_get_pdos,					/* CMD_GET_PDOS					0x10 (O)	*/
	rt_lpm_get_cable_property,			/* CMD_GET_CABLE_PROPERTY		0x11 (O)	*/
	rt_lpm_get_connector_status,		/* CMD_GET_CONNECTOR_STATUS		0x12 (R)	*/
	rt_lpm_get_error_status,			/* CMD_GET_ERROR_STATUS			0x13 (R)	*/
};

/*
 * UCSI_GET_ERROR_STATUS :
 * If PPM get PING_STATUS error, may send GET_ERROR_STATUS from TCPM, TCPM will
 * return error status of PD or CC communication error information.
 *
 * command [0] = 0x0E
 * command [1] = 0x02 (write data length)
 * data [0] = 0x13 (sub command)
 * data [1] = 0x00 (port number)
 */
static UINT8 i2c_rt_lpm_ext_get_error_status(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_error_status_s *s = (rt_lpm_error_status_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x0E;
	s->wr_data_len = 0x02;
	s->sub_cmd = 0x13;
	s->port_num = 0;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,4,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/*
 *
 */
static void rt_ppm_null(UINT8 portnum_on_vendor_pd)
{
}

/*
 * This Command is used to reset the PPM. But in TCPM, it will used to reset all
 * UCSI parameter (like Set_UOR/Set_PDR/Set_New_Alt_CAM parameter) sent from
 * PPM to TCPM, so after PPM reset success, may sent PPM_Reset command to TCPM.
 * It may be sent at any time by the PPM to the TCPM.
 *
 * command [0] = 0x0E
 * command [1] = 0x02 (write data length)
 * data [0] = 0x01 (sub command)
 * data [1] = 0 (port number)
 */
static UINT8 i2c_rt_ppm_reset(UINT8 portnum_on_vendor_pd)
{
	rt_ppm_reset_s *s = (rt_ppm_reset_s *)(PD_I2C_Write_Buffer);
	s->cmd = 0x0E;
	s->wr_data_len = 0x02;
	s->sub_cmd = 0x01;
	s->port_num = 0;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,4,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/*
 * This Command is used to reset the PPM
 */
static void rt_ppm_reset(UINT8 portnum_on_vendor_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_ucsi_ppm_reset:
		if (i2c_rt_ppm_reset(portnum_on_vendor_pd) == rt_i2c_command_success)
		{
			pPPM.u8finistate_step = rt_ucsi_ppm_reset_1;
		}

		break;

	case rt_ucsi_ppm_reset_1:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd) == rt_i2c_command_success)
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				rtPPM_SET_STATE(PPM_RESET_STATE);
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				SET_MASK(asPDDataS[0].FlowVar[0], rtSet_INIT);
#if (PD_PortAll >= 2)
				SET_MASK(asPDDataS[1].FlowVar[0], rtSet_INIT);
#endif
				pPPM.u8finistate_step++;
			}
		}

		break;
	}
}

/*
 * CONNECTOR_RESET : 0x0E/0x03
 */

/*
 * CONNECTOR_RESET:
 * This Command is used to do PD reset of TCPM and port partner. It may be sent
 * at any time by the PPM to the TCPM. The TCPM shall perform a PD Reset on
 * specific port that is attached to this TCPM.
 *
 * command [0] = 0x0E
 * command [1] = 0x03 (write data length)
 * data [0] = 0x03 (sun command)
 * data [1] = 0x00 (port number)
 * data [2] = 0-Soft-Reset / 1-Hard-Reset
 */
static UINT8 i2c_rt_lpm_con_reset(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_con_reset_s *s = (rt_lpm_con_reset_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x0E;
	s->wr_data_len = 0x03;
	s->sub_cmd = 0x03;
	s->port_num = 0;

	if (pPPM.pUCSI->stControl.pCmdSpec[0] & 0x80)
	{
		s->hard_reset = 0x01;
	}
	else
	{
		s->hard_reset = 0x00;
	}

	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,5,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/*
 * This Command is used to do PD reset of TCPM and port partner.
 */
static void rt_lpm_con_reset(UINT8 portnum_on_vendor_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_lpm_con_reset_init:
		pPPM.delay = 500;
		pPPM.u8finistate_step = rt_lpm_con_reset_stp1;
		break;

	case rt_lpm_con_reset_stp1:
		if (pPPM.delay)
		{
			pPPM.delay--;
		}
		else if (pPPM.uECevent_Port[portnum_on_vendor_pd].field.b1ConStatus)
		{
			if (i2c_rt_lpm_con_reset(portnum_on_vendor_pd) == rt_i2c_command_success)
			{
				pPPM.delay = 0;
				pPPM.u8finistate_step++;
			}
		}
		else
		{
#ifdef SUP_UCSI_CON_RESET_WA
			pPPM.delay = 0;
			pPPM.u8finistate_step++;
#else
			rtPPM_SET_ERROR(ERR_CC_COMMUNICATION_ERROR);
#endif
		}

		break;

	case rt_lpm_con_reset_stp2:
		if (pPPM.delay)
		{
			pPPM.delay--;
		}
		else
		{
			if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
			{
				if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
				{
					pPPM.u8finistate_step = rt_lpm_con_reset_success;
				}

				if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
				{
					pPPM.delay = 500;
					pPPM.u8finistate_step = rt_lpm_con_reset_fail;
				}
			}
		}

		break;

	case rt_lpm_con_reset_success:
		if (pPPM.delay)
		{
			pPPM.delay--;
		}
		else
		{
			if (PD_I2C_Write_Buffer[4] == 0x01) //s->hard_reset
			{
				asPDDataS[portnum_on_vendor_pd].Status3 = 0;
				asPDDataS[portnum_on_vendor_pd].PwrSwitch = 0;
			}

			rtPPM_CMD_COMPLETED(0);
		}

		break;

	case rt_lpm_con_reset_fail:
		if (pPPM.delay)
		{
			pPPM.delay--;
		}
		else
		{
			rtPPM_SET_ERROR(ERR_CC_COMMUNICATION_ERROR);
		}

		break;
	}
}

static void rt_lpm_ack_cc_ci(UINT8 portnum_on_vendor_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);
	//		if (!pPPM.E0cmd
	//				|| (pPPM.E0cmd == CMD_GET_CONNECTOR_STATUS)
	//				|| (pPPM.E0cmd == CMD_GET_ERROR_STATUS))	// have really access command to PD
	//			// modify_ucsi
	//		{
	//			RTKPD_RamDebug(0x40);
	//			// add_p2p_function>>
	//			//			rt_ucsi_update_status(0,IDR_ACK_CMD,0,PPM_WAIT_ASYNC_EV_ACK);
	//			rt_ucsi_update_status(0,IDR_ACK_CMD,0,PPM_IDLE_1);
	//			// add_p2p_function<<
	//			return;
	//		}
	RTKPD_RamDebug(0x41);

	switch (pPPM.u8finistate_step)
	{
	case rt_lpm_ack_cc_ci_init:
		if (i2c_rt_ack_cc_ci(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step = rt_lpm_ack_cc_ci_stp1;
		}

		break;

	case rt_lpm_ack_cc_ci_stp1:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				/* add_p2p_function */
				rt_ucsi_update_status(0, IDR_ACK_CMD, 0, PPM_IDLE_1);
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				/* ucsi_yellow_bang */
				//	pPPM.u8finistate_step = rt_lpm_ack_cc_ci_init;
			}
		}

		break;
	}
}

/*
 * SET_NOTIFICATION_ENABLE : 0x08/0x01
 */
/*
 * SET_NOTIFICATION_ENABLE :
 * This Command is used to set list of asynchronous event that the TCPM may send
 * notification to the PPM. Realtek extends 2 bytes (NOTE1) of this UCSI
 * standard command for customize design.
 *
 * command [0] = 0x08
 * command [1] = 0x06 (write data length)
 * data [0] = 0x01 (sub command)
 * data [1] = 0x00 (port number)
 * data [5:2] = Notification Enable
 */
static UINT8 i2c_rt_lpm_set_notification_enable(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_set_notification_enable_s *s = (rt_lpm_set_notification_enable_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x06;
	s->sub_cmd = 0x01;
	s->port_num = 0;
	s->DATA_32[0] = pPPM.u16NotifyMask|NT_NEGOTIATED_POWER_LV_CHANGE;
	s->DATA_32[1] = ((pPPM.u16NotifyMask|NT_POWER_DIRECTION_CHANGE|NT_CONNECT_CHANGE) >> 8);
	s->DATA_32[2] = 0;
	s->DATA_32[3] = NT_VDM_RECEIVED;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,8,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}





/*
 * Realtek extends 2 bytes (NOTE1) of this UCSI standard command for customize
 *  design.
 */
static void rt_lpm_set_notification_enable(UINT8 portnum_on_vendor_pd)
{
	UINT8 con_num = pPPM.con_num;	/* which port in total port num */
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_ucsi_set_notification_enable:
		if (i2c_rt_lpm_set_notification_enable(portnum_on_vendor_pd))
		{
			if (pPPM.u16NotifyMask & 0xFFFE)
			{
			}

			pPPM.delay = RT_PPM_LPM_NOTIFICATION_DELAY_TIME;
			pPPM.u8finistate_step++;
		}

		break;

	case rt_ucsi_set_notification_enable_1:
		if (pPPM.delay)
		{
			pPPM.delay--;
		}
		else
		{
			if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
			{
				if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
				{
					if (pPPM.u16NotifyMask)
					{
						pPPM.u8finistate_step++;
					}
					else
					{
						pPPM.con_num++;
						rtPPM_SET_STATE(PPM_SET_NOTIFY_EVENT);
					}
				}
				else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
				{
					pPPM.u8finistate_step = rt_ucsi_set_notification_enable;
				}
			}
		}

		break;

	case rt_ucsi_set_notification_enable_2:
		if (i2c_rt_lpm_get_status(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_ucsi_set_notification_enable_3:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				if (s->fbit.length)
				{
					pPPM.u8finistate_step++;
				}
				else
				{
					rtPPM_SET_STATE(PPM_SET_NOTIFY_EVENT);
				}
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
			}
		}

		break;

	case rt_ucsi_set_notification_enable_4:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			rt_check_oem_policy_function(portnum_on_vendor_pd,con_num);
			rt_check_int_event(portnum_on_vendor_pd);
			pPPM.u8finistate_step++;
		}

		break;

	case rt_ucsi_set_notification_enable_5:
		if (i2c_rt_ack_cc_ci(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_ucsi_set_notification_enable_6:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				rtPPM_SET_STATE(PPM_SET_NOTIFY_EVENT);
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
			}
		}

		break;
	}
}

/*
 * GET_CONNECTOR_CAPABILITY : 0x0E/0x07
 */
/*
 * GET_CONNECTOR_CAPABILITY :
 * This Command is used to get port capabilities of the TCPM.
 *
 * command [0] - oxoE
 * command [1] - 0x02 (write data length)
 * data [0] - 0x07 (sub command)
 * data [1] - 0x00 (port number)
 */
static UINT8 i2c_rt_lpm_get_connector_capability(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_get_connector_capability_s *s = (rt_lpm_get_connector_capability_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x0E;
	s->wr_data_len = 0x02;
	s->sub_cmd = 0x07;
	s->port_num = 0;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,4,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/*
 * This Command is used to get port capabilities of the TCPM.
 */
static void rt_lpm_get_connector_capability(UINT8 portnum_on_vendor_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_lpm_get_connector_capability_init:
		if (i2c_rt_lpm_get_connector_capability(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_lpm_get_connector_capability_stp1:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				if (s->fbit.length)
				{
					pPPM.u8finistate_step++;
				}
				else
				{
					rtPPM_CMD_COMPLETED(0);
				}
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				pPPM.u8finistate_step = rt_lpm_get_connector_capability_fail;
			}
		}

		break;

	case rt_lpm_get_connector_capability_stp2:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			memcpy(&pPPM.pUCSI->pMsgIn[0], PD_I2C_Read_Buffer, 0x02);
			rtPPM_CMD_COMPLETED(2);
		}

		break;

	case rt_lpm_get_connector_capability_fail:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			pPPM.u16ErrorInfo = ((PD_I2C_Read_Buffer[1] << 8) | PD_I2C_Read_Buffer[0]);
			rtPPM_SET_ERROR(pPPM.u16ErrorInfo);
		}

		break;
	}
}

/*
 * GET_CAPABILITY : 0x0E/0x06
 */
/*
 * GET_CAPABILITY :
 * This Command is used to get port capabilities of the TCPM.
 *
 * command [0] = 0x0E
 * command [1] = 0x02 (write data length)
 * data [0] = 0x06 (sub command)
 * data [1] = 0x00 (port number)
 */
static UINT8 i2c_rt_lpm_get_capability(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_get_connector_capability_s *s = (rt_lpm_get_connector_capability_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x0E;
	s->wr_data_len = 0x02;
	s->sub_cmd = 0x06;
	s->port_num = 0;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,4,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/*
 * This Command is used to get port capabilities of the TCPM.
 */
static void rt_lpm_get_capability(UINT8 portnum_on_vendor_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_lpm_get_capability_init:
		if (i2c_rt_lpm_get_capability(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_lpm_get_capability_stp1:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				if (s->fbit.length)
				{
					pPPM.u8finistate_step++;
				}
				else
				{
					rtPPM_CMD_COMPLETED(0);
				}
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				pPPM.u8finistate_step = rt_lpm_get_capability_init;
			}
		}

		break;

	case rt_lpm_get_capability_stp2:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			memcpy(&pPPM.pUCSI->pMsgIn[0], PD_I2C_Read_Buffer, 0x10);
			rtPPM_CMD_COMPLETED(0x10);
		}

		break;
	}
}

/*
 * SET_UOR : 0x0E/0x09
 */
/*
 * SET_UOR :
 * This command is used to set the USB operation role that the PPM wants the
 * port to operate at, for the current connection. If the port does not have
 * an active connection, this command has no effect and the command should be
 * failed.
 *
 * If the port is already in the operation role that is being requested, the
 * command has no effect and the command should be completed successfully.
 *
 * command [0] = 0x0E
 * command [1] = 0x03 (write data length)
 * data [0] = 0x09 (sub command)
 * data [1] = 0x00 (port number)
 * data [2] = USB Operation Role b[0] = 1: DFP / b[1] = 1: UFP
 * 				 / b[2] = 1: DRP
 */
static UINT8 i2c_rt_lpm_set_uor(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_set_uor_s *s = (rt_lpm_set_uor_s*)(PD_I2C_Write_Buffer);
	UINT8 parameter = ((pPPM.pUCSI->stControl.pCmdSpec[1] & 0x03) << 1) + ((pPPM.pUCSI->stControl.pCmdSpec[0] & 0x80) >> 7);
	s->cmd = 0x0E;
	s->wr_data_len = 0x03;
	s->sub_cmd = 0x09;
	s->port_num = 0;

	if (parameter & BIT2)
	{
		parameter &= 0xFC;		/* if DRP(bit2) is set, then clear bit1(UFP), bit0(DFP) */
	}

	s->usb_opt_role = parameter;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,5,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/*
 * This command is used to set the USB operation role that the PPM wants the
 * port to operate at, for the current connection.
 */
static void rt_lpm_set_uor(UINT8 portnum_on_vendor_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_lpm_set_uor_init:
		if (i2c_rt_lpm_set_uor(portnum_on_vendor_pd))
		{
			pPPM.delay = SET_UOR_DELAY_TIME;
			pPPM.u8finistate_step++;
		}

		break;

	case rt_lpm_set_uor_stp1:
		if (pPPM.delay)
		{
			pPPM.delay--;
		}
		else
		{
			if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
			{
				if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
				{
					rtPPM_CMD_COMPLETED(0);
				}
				else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
				{
					pPPM.u8finistate_step++;
				}
			}
		}

		break;

	case rt_lpm_set_uor_fail:
		if (i2c_rt_lpm_ext_get_error_status(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_lpm_set_uor_fail1:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				pPPM.u8finistate_step++;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				;
			}
		}

		break;

	case rt_lpm_set_uor_fail2:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			pPPM.u16ErrorInfo = ((PD_I2C_Read_Buffer[1] << 8) | PD_I2C_Read_Buffer[0]);
			rtPPM_SET_ERROR(pPPM.u16ErrorInfo);
		}

		break;
	}
}

/*
 * SET_PDR : 0x0E/0x0B
 */
/*
 * SET_PDR :
 * This command is used to set the Power direction that the PPM wants the port
 * to operate at, for the current connection.
 *
 * If the port does not have an active connection, or the partner is not
 * PD-capable, this command has no effect and the command should be failed.
 *
 * If the power direction is already the one that is being requested, the
 * command has no effect and the command should be completed successfully.
 *
 * command [0] = 0x0E
 * command [1] = 0x03 (write data length)
 * data [0] = 0x0B (sub command)
 * data [1] = 0x00 (port number)
 * data [2] = Power Direction Role b[2:0] : 1-Provider / 2-Consumer
 * 		 		/ 4-Should accept
 */
static UINT8 i2c_rt_lpm_set_pdr(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_set_pdr_s *s = (rt_lpm_set_pdr_s*)(PD_I2C_Write_Buffer);
	UINT8 parameter = ((pPPM.pUCSI->stControl.pCmdSpec[1] & 0x03) << 1) + ((pPPM.pUCSI->stControl.pCmdSpec[0]&0x80) >> 7);
	s->cmd = 0x0E;
	s->wr_data_len = 0x03;
	s->sub_cmd = 0x0B;
	s->port_num = 0;
	s->power_dir_role = parameter;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,5,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/*
 * This command is used to set the Power direction that the PPM wants the port
 * to operate at, for the current connection.
 */
static void rt_lpm_set_pdr(UINT8 portnum_on_vendor_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_lpm_set_pdr_init:
		if (i2c_rt_lpm_set_pdr(portnum_on_vendor_pd))
		{
			pPPM.delay = SET_PDR_DELAY_TIME;
			pPPM.u8finistate_step = rt_lpm_set_pdr_stp1;
		}

		break;

	case rt_lpm_set_pdr_stp1:
		if (pPPM.delay)
		{
			pPPM.delay--;
		}
		else
		{
			if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
			{
				if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
				{
					rtPPM_CMD_COMPLETED(0);
				}
				else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
				{
					pPPM.u8finistate_step++;
				}
			}
		}

		break;

	case rt_lpm_set_pdr_fail:
		if (i2c_rt_lpm_ext_get_error_status(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_lpm_set_pdr_fail1:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				pPPM.u8finistate_step++;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				;
			}
		}

		break;

	case rt_lpm_set_pdr_fail2:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			pPPM.u16ErrorInfo = ((PD_I2C_Read_Buffer[1]<<8)|PD_I2C_Read_Buffer[0]);
			rtPPM_SET_ERROR(pPPM.u16ErrorInfo);
		}

		break;
	}
}

/*
 * GET_ALTERNATE_MODE : 0x0E/0x0C
 */
/*
 * GET_ALTERNATE_MODE :
 * This command is used to get the Alternate Modes that the TCPM/Cable/Attached
 * Device supports.
 * If the TCPM/Cable/Attached device does not support the number of Alternate
 * Modes requested, starting from the value in the Alternate Mode offset field,
 * it shall return only (six times the number of Alternate Mode) bytes to
 * report the number of Alternate Modes it supports.
 *
 * command [0] = 0x0E
 * command [1] = 0x05 (write data length)
 * data [0] = 0x0C (sub command)
 * data [1] = 0x00 (port number)
 * data [2] = Recipient b[2:0] : 0-TCPM / 1-SOP / 2-SOP' / 3-SOP''
 * data [3] = Alternate Mode offset
 * data [4] = Number of Alt Mode b[1:0]
 */
static UINT8 i2c_rt_lpm_get_alternate_modes(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_get_alternate_mode_s *s = (rt_lpm_get_alternate_mode_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x0E;
	s->wr_data_len = 0x05;
	s->sub_cmd = 0x0C;
	s->port_num = 0;
	s->Recipient = pPPM.pUCSI->stControl.pCmdSpec[0] & 0x07;
	s->Alternate_Mode_offset = pPPM.pUCSI->stControl.pCmdSpec[2];
	s->Number_of_Alt_Mode = pPPM.pUCSI->stControl.pCmdSpec[3] & 0x03;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,7,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/*
 * This command is used to get the Alternate Modes that the TCPM/Cable/Attached
 * Device supports.
 */
static void rt_lpm_get_alternate_mode(UINT8 portnum_on_vendor_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_lpm_get_alternate_mode_init:
		if (i2c_rt_lpm_get_alternate_modes(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step = rt_lpm_get_alternate_mode_stp1;
		}

		break;

	case rt_lpm_get_alternate_mode_stp1:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				if (s->fbit.length)
				{
					pPPM.u8finistate_step++;
				}
				else
				{
					rtPPM_CMD_COMPLETED(0);
				}
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				rtPPM_SET_ERROR(ERR_CC_COMMUNICATION_ERROR);
			}
		}

		break;

	case rt_lpm_get_alternate_mode_stp2:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			memcpy(&pPPM.pUCSI->pMsgIn[0], PD_I2C_Read_Buffer, 0x10);

			if (pPPM.pUCSI->stControl.pCmdSpec[2] < 80)
			{
				rtPPM_CMD_COMPLETED(u8RtkPD_Message_Len);
			}
			else
			{
				rtPPM_CMD_COMPLETED(0);
			}
		}

		break;
	}
}

/*
 * GET_PAM_SUPPORTED : 0x0E/0x0D
 */
/*
 * GET_PAM_SUPPORTED :
 * This command is used to get the list of Alternate Modes that are supported
 * on the port identified by this command.
 *
 * This shall be a subset of the complete list of Alternate Modes supported by
 * the TCPM.
 *
 * The list is returned as a bit vector with one bit per Alternate Mode
 * supported in the order that they were returned by the TCPM in response to
 * the GET_FIRST_PAM and GET_NEXT_PAM commands.
 *
 * command [0] = 0x0E
 * command [1] = 0x02 (write data length)
 * data [0] = 0x0D (sub command)
 * data [1] = 0x00 (port number)
 */
static UINT8 i2c_rt_lpm_get_cam_supported(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_get_cam_supported_s *s = (rt_lpm_get_cam_supported_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x0E;
	s->wr_data_len = 0x02;
	s->sub_cmd = 0x0D;
	s->port_num = 0;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,4,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/*
 * This command is used to get the list of Alternate Modes that are supported
 * on the port identified by this command.
 */
static void rt_lpm_get_cam_supported(UINT8 portnum_on_vendor_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_lpm_get_cam_supported_init:
		if (i2c_rt_lpm_get_cam_supported(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_lpm_get_cam_supported_stp1:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				if (s->fbit.length)
				{
					pPPM.u8finistate_step++;
				}
				else
				{
					rtPPM_CMD_COMPLETED(0);
				}
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				rtPPM_SET_ERROR(ERR_CC_COMMUNICATION_ERROR);
			}
		}

		break;

	case rt_lpm_get_cam_supported_stp2:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			memcpy(&pPPM.pUCSI->pMsgIn[0],PD_I2C_Read_Buffer,0x10);

			if (pPPM.pUCSI->stControl.pCmdSpec[2] < 80)
			{
				rtPPM_CMD_COMPLETED(u8RtkPD_Message_Len);
			}
			else
			{
				rtPPM_CMD_COMPLETED(0);
			}
		}

		break;
	}
}

/*
 * GET_CURRENT_CONNECTOR_ALT_MODE : 0x0E/0x0E
 */
/**
 * @brief Retrieves the current camera index for the specified I2C port number on the vendor PD. (GET_CURRENT_CONNECTOR_ALT_MODE)
 *
 * This function returns the current camera index associated with the given I2C port number
 * as recognized by the vendor's Power Delivery (PD) implementation.
 * This command is used to get the current Alternate Mode that the port is
 * operating in.
 *
 * command [0] = 0x0E
 * command [1] = 0x02 (write data length)
 * data [0] = 0x0E (sub command)
 * data [1] = 0x00 (port number)
 *
 * @param portnum_on_vendor_pd The I2C port number as defined by the vendor's PD specification.
 * @return UINT8 The current camera index corresponding to the specified port number.
 */
static UINT8 i2c_rt_lpm_get_current_cam(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_get_current_cam_s *s = (rt_lpm_get_current_cam_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x0E;
	s->wr_data_len = 0x02;
	s->sub_cmd = 0x0E;
	s->port_num = 0;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,4,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/*
 * This command is used to get the current Alternate Mode that the port is
 * operating in.
 */
static void rt_lpm_get_current_cam(UINT8 portnum_on_vendor_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_lpm_get_current_cam_init:
		if (i2c_rt_lpm_get_current_cam(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_lpm_get_current_cam_stp1:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				if (s->fbit.length)
				{
					pPPM.u8finistate_step++;
				}
				else
				{
					rtPPM_CMD_COMPLETED(0);
				}
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				rtPPM_SET_ERROR(ERR_CC_COMMUNICATION_ERROR);
			}
		}

		break;

	case rt_lpm_get_current_cam_stp2:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			memcpy(&pPPM.pUCSI->pMsgIn[0],PD_I2C_Read_Buffer,0x10);
			rtPPM_CMD_COMPLETED(u8RtkPD_Message_Len);
		}

		break;
	}
}

/*
 * UCSI_GET_PDO : 0x0E/0x10
 */
/**
 * @brief Retrieves the Power Data Objects (PDOs) for a specified I2C port. (UCSI_GET_PDO)
 *
 * This function obtains the PDOs associated with the given vendor-specific PD port number.
 * This command is UCSI standard defined command, used to get source or sink
 * PDO of TCPM port or its port partner.
 *
 * If port partner?謒?PDO has not been received, the GET_PDO fails and PPM may
 * trigger port to initialize a PD AMS
 *
 * command [0] = 0x0E
 * command [1] = 0x03 (write data length)
 * data [0] = 0x10 (sub command)
 * data [1] = 0x00 (port number)
 * data [2] = 	PDO Type b[0] : 0??痣nk PD / 1??發urce PDO
 * 				PDO b[1] : 0??詆PM PDO / 1??詆PM Port Partner PDO
 * 				PDO Offset b[4:2] : Offset of PDO
 * 				Number of PDOs b[7:5] : Number of PDOs
 *
 * @param portnum_on_vendor_pd The vendor-specific port number for which to retrieve PDOs.
 * @return UINT8 The number of PDOs retrieved or a status code indicating the result.
 */
static UINT8 i2c_rt_lpm_get_pdos(UINT8 portnum_on_vendor_pd)
{
	P_GET_PDOS cmds = (P_GET_PDOS)(&pPPM.pUCSI->stControl);
	rt_lpm_get_pdos_s *s = (rt_lpm_get_pdos_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x0E;
	s->wr_data_len = 0x03;
	s->sub_cmd = 0x10;
	s->port_num = 0;
	s->num_of_pdos = cmds->num_of_pdos;
	s->pdo_type = cmds->SourceOrSinkPDOS;
	s->pdo = cmds->PartPDO;
	s->pdos_offset = cmds->PDOoffset;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,5,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/**
 * @brief Retrieves the Power Data Objects (PDOs) for a given port number on a vendor-specific PD (Power Delivery) implementation.
 *
 * This function is responsible for obtaining the PDOs associated with the specified port number,
 * which are used in USB Power Delivery negotiations to describe the power capabilities of the port.
 * This command is UCSI standard defined command, used to get source or sink PDO of TCPM port or its port partner.
 *
 * @param portnum_on_vendor_pd The port number for which to retrieve the PDOs, specific to the vendor's PD implementation.
 */
static void rt_lpm_get_pdos(UINT8 portnum_on_vendor_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_lpm_get_pdos_init:
		if (i2c_rt_lpm_get_pdos(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_lpm_get_pdos_stp1:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				if (s->fbit.length)
				{
					pPPM.u8finistate_step++;
				}
				else
				{
					rtPPM_CMD_COMPLETED(0);
				}
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				rtPPM_SET_ERROR(ERR_CC_COMMUNICATION_ERROR);
			}
		}

		break;

	case rt_lpm_get_pdos_stp2:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			memcpy(&pPPM.pUCSI->pMsgIn[0], PD_I2C_Read_Buffer, 0x10);
			rtPPM_CMD_COMPLETED(u8RtkPD_Message_Len);
		}

		break;
	}
}

/*
 * GET_CABLE_PROPERTY : 0x0E/0x11
 */
/**
 * @brief Retrieves the cable property for a given port number on the vendor PD.
 *
 * This function queries the I2C RT LPM (Low Power Mode) interface to obtain
 * specific cable properties associated with the provided port number.
 *
 * GET_CABLE_PROPERTY :
 * This command is used to get the Cable properties on the port identified by this command.
 *
 * command [0] = 0x0E
 * command [1] = 0x02 (write data length)
 * data [0] = 0x11 (sub command)
 * data [1] = 0x00 (port number)
 *
 * @param portnum_on_vendor_pd The port number as recognized by the vendor's PD implementation.
 * @return UINT8 The cable property value associated with the specified port.
 */
static UINT8 i2c_rt_lpm_get_cable_property(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_get_cable_property_s *s = (rt_lpm_get_cable_property_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x0E;
	s->wr_data_len = 0x02;
	s->sub_cmd = 0x11;
	s->port_num = 0;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,4,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/**
 * @brief Retrieves the cable properties for a given port number using vendor-specific PD (Power Delivery) commands.
 *
 * This function is intended to obtain and process cable characteristics or properties
 * for the specified port, which is identified by the vendor-specific port number.
 *
 * @param portnum_on_vendor_pd The port number as defined by the vendor's Power Delivery implementation.
 */
static void rt_lpm_get_cable_property(UINT8 portnum_on_vendor_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_lpm_get_cable_property_init:
		if (i2c_rt_lpm_get_cable_property(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_lpm_get_cable_property_stp1:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				if (s->fbit.length)
				{
					pPPM.u8finistate_step++;
				}
				else
				{
					rtPPM_CMD_COMPLETED(0);
				}
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				rtPPM_SET_ERROR(ERR_CC_COMMUNICATION_ERROR);
			}
		}

		break;

	case rt_lpm_get_cable_property_stp2:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			memcpy(&pPPM.pUCSI->pMsgIn[0],PD_I2C_Read_Buffer,0x10);
			rtPPM_CMD_COMPLETED(u8RtkPD_Message_Len);
		}

		break;
	}
}

/*
 * UCSI_GET_CONNECTOR_STATUS : 0x0E/0x12
 */
/**
 * @brief Retrieves the connector status for a given port number on the vendor PD.
 *
 * This function queries the status of the connector associated with the specified
 * port number on the vendor's Power Delivery (PD) interface. It is typically used
 * to determine if a device is connected or disconnected on the specified port.
 *
 * UCSI_GET_CONNECTOR_STATUS :
 * This command is used by PPM to get current status of TCPM identified by this command.
 *
 * command [0] = 0x0E
 * command [1] = 0x02 (write data length)
 * data [0] = 0x12 (sub command)
 * data [1] = 0x00 (port number)
 *
 * @param portnum_on_vendor_pd The port number on the vendor PD to check the connector status for.
 * @return UINT8 Status of the connector (implementation-defined, e.g., 0 for disconnected, 1 for connected).
 */
static UINT8 i2c_rt_lpm_get_connector_status(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_get_connector_status_s *s = (rt_lpm_get_connector_status_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x0E;
	s->wr_data_len = 0x02;
	s->sub_cmd = 0x12;
	s->port_num = 0;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,4,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/**
 * @brief Retrieves the connector status for a specified port number on a vendor-specific PD (Power Delivery) implementation.
 *
 * This function is responsible for obtaining the current status of the connector associated with the given port number.
 * The port number is provided in a vendor-specific format for Power Delivery operations.
 *
 * This command is used by PPM to get current status of TCPM identified by this command.
 *
 * @param portnum_on_vendor_pd The port number (UINT8) as defined by the vendor's PD implementation.
 */
static void rt_lpm_get_connector_status(UINT8 portnum_on_vendor_pd)
{
	UINT16 eventmask;
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);
	UINT8 con_num = pPPM.con_num;
#if (PD_PortAll > 1)
	{
		if (portnum_on_vendor_pd == PD_Port2)
		{
			con_num = PD_Port2;
		}
	}
#endif

	switch (pPPM.u8finistate_step)
	{
	case rt_lpm_get_connector_status_init:
		if (i2c_rt_lpm_get_connector_status(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_lpm_get_connector_status_stp1:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				pPPM.u8finistate_step++;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				pPPM.u8finistate_step = rt_lpm_get_connector_status_fail;
			}
		}

		break;

	case rt_lpm_get_connector_status_stp2:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			memcpy(&pPPM.pUCSI->pMsgIn[0], PD_I2C_Read_Buffer, 0x09);
			pPPM.u8finistate_step = rt_lpm_get_connector_status_rd_event;
		}

		break;

	case rt_lpm_get_connector_status_rd_event:
#ifndef SUP_RTK_UCSI_MSG
		RtkCheckBatChargeStatus(portnum_on_vendor_pd);
#endif

		if (RtkCheckI2CIntActive(portnum_on_vendor_pd))
		{
			//if (i2c_rt_have_received_Alert(portnum_on_vendor_pd))
			{
				RtkClearIntStatus(portnum_on_vendor_pd);
				pPPM.u8finistate_step++;
			}
		}
		else
		{
			pPPM.u8finistate_step = rt_lpm_get_connector_status_ok;
		}

		break;

	case rt_lpm_get_connector_status_rd_event_1:
		if (i2c_rt_lpm_get_status(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_lpm_get_connector_status_rd_event_2:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				if (s->fbit.length)
				{
					pPPM.u8finistate_step++;
				}
				else
				{
					pPPM.u8finistate_step = rt_lpm_get_connector_status_ok;
				}
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				pPPM.u8finistate_step = rt_lpm_get_connector_status_rd_event;
			}
		}

		break;

	case rt_lpm_get_connector_status_rd_event_3:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			rt_check_oem_policy_function(portnum_on_vendor_pd,con_num);
			rt_check_int_event(portnum_on_vendor_pd);
			pPPM.u8finistate_step++;
		}

		break;

	case rt_lpm_get_connector_status_rd_event_4:
		if (i2c_rt_ack_cc_ci(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_lpm_get_connector_status_rd_event_5:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				pPPM.u8finistate_step = rt_lpm_get_connector_status_ok;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				pPPM.u8finistate_step = rt_lpm_get_connector_status_rd_event;
			}
		}

		break;

	case rt_lpm_get_connector_status_ok:
#ifndef SUP_RTK_UCSI_MSG
		RtkCheckBatChargeStatusStart(eventmask,con_num);
#endif
		eventmask = pPPM.u16Event[con_num];
		ECWTemp1 = (pPPM.pUCSI->pMsgIn[1] << 8) | (pPPM.pUCSI->pMsgIn[0]);
		ECWTemp2 = (eventmask | ECWTemp1);
		pPPM.pUCSI->pMsgIn[0] = ECWTemp2;
		pPPM.pUCSI->pMsgIn[1] = ECWTemp2 >> 8;
		pPPM.u16Event[con_num] = 0;
#ifndef SUP_RTK_UCSI_MSG
		ECWTemp1 = (pPPM.pUCSI->pMsgIn[8] & 0xFC);
		pPPM.pUCSI->pMsgIn[8] = (ECWTemp1 | pPPM.uECevent_Port[con_num].field.batterychargingstatus);
#endif
		rtPPM_CMD_COMPLETED(0x09);
		break;

	case rt_lpm_get_connector_status_fail:
		rtPPM_SET_ERROR(ERR_CC_COMMUNICATION_ERROR);
		break;
	}
}

static void rt_lpm_get_error_status(UINT8 portnum_on_vendor_pd)
{
	pPPM.pUCSI->pMsgIn[0] = (pPPM.u16ErrorInfo) & 0xFF;
	pPPM.pUCSI->pMsgIn[1] = (pPPM.u16ErrorInfo >> 8) & 0xFF;
	rtPPM_CMD_COMPLETED(UCSI_GET_ERROR_STATUS_DATA_LENGTH);
}

/*
 * SET_UOM : 0x0E/0x08
 */
/*
 * SET_UOM :
 *
 * command [0] = 0x08
 * command [1] = 0x03 (write data length)
 * data [0] = 0x08 (sub command)
 * data [1] = 0x00 (port number)
 * data [2] =
 */
static UINT8 i2c_rt_lpm_set_uom(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_set_uom_s *s = (rt_lpm_set_uom_s*)(PD_I2C_Write_Buffer);
	UINT8 parameter = ((pPPM.pUCSI->stControl.pCmdSpec[1] & 0x03) << 1) + ((pPPM.pUCSI->stControl.pCmdSpec[0] & 0x80) >> 7);
	s->cmd = 0x0E;
	s->wr_data_len = 0x03;
	s->sub_cmd = 0x08;
	s->port_num = 0;
	s->usb_opt_mode = parameter;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,5,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/**
 * @brief Sets the Unit of Measurement (UOM) for low power mode (LPM) on a specified port.
 *
 * This function configures the UOM for the given port number in the context of vendor-specific
 * Power Delivery (PD) operations. It is typically used to adjust power management settings
 * according to the requirements of the connected device or vendor PD implementation.
 *
 * @param portnum_on_vendor_pd The port number associated with the vendor-specific PD to configure.
 */
static void rt_lpm_set_uom(UINT8 portnum_on_vendor_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_lpm_set_uom_init:
		if (i2c_rt_lpm_set_uom(portnum_on_vendor_pd))
		{
			pPPM.delay = SET_UOM_DELAY_TIME;
			pPPM.u8finistate_step++;
		}

		break;

	case rt_lpm_set_uom_stp1:
		if (pPPM.delay)
		{
			pPPM.delay--;
		}
		else
		{
			if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
			{
				switch (s->fbit.cmd_sts)
				{
				case rt_i2c_command_finish_success :
					rtPPM_CMD_COMPLETED(0);
					break;

				case rt_i2c_command_finish_error :
					pPPM.u8finistate_step++;
					break;
				}
			}
		}

		break;

	case rt_lpm_set_uom_fail:
		if (i2c_rt_lpm_ext_get_error_status(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_lpm_set_uom_fail1:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)   // success
			{
				pPPM.u8finistate_step++;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)   // success
			{
				;
			}
		}

		break;

	case rt_lpm_set_uom_fail2:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			pPPM.u16ErrorInfo = ((PD_I2C_Read_Buffer[1] << 8) | PD_I2C_Read_Buffer[0]);
			rtPPM_SET_ERROR(pPPM.u16ErrorInfo);
		}

		break;
	}
}

/**
 * @brief Sets the Power Delivery Mode (PDM) for a given port number on a vendor-specific PD implementation.
 *
 * This function configures the low power management (LPM) settings for the specified port,
 * enabling or adjusting power delivery features as required by the vendor's PD protocol.
 *
 * @param portnum_on_vendor_pd The port number to configure for vendor-specific Power Delivery mode.
 */
static void rt_lpm_set_pdm(UINT8 portnum_on_vendor_pd)
{
	// ucsi_yellow_bang
	//		//+ modify_ucsi_function>>
	//		rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);
	//		//+ modify_ucsi_function<<
	//
	//		switch (pPPM.u8finistate_step)
	//		{
	//		case rt_lpm_set_pdm_init:
	//			if (i2c_rt_lpm_set_pdm(portnum_on_vendor_pd))
	//			{
	//				pPPM.delay = SET_PDM_DELAY_TIME;
	//				pPPM.u8finistate_step++;
	//			}
	//
	//			break;
	//
	//		case rt_lpm_set_pdm_stp1:
	//			if (pPPM.delay)
	//			{
	//				pPPM.delay--;
	//			}
	//			else
	//			{
	//				if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
	//				{
	//					//					if ((PD_I2C_Read_Buffer[0]&0x03) == rt_i2c_command_finish_success)
	//					if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
	//					{
	//						rtPPM_CMD_COMPLETED(0);
	//					}
	//					//					else if ((PD_I2C_Read_Buffer[0]&0x03) == rt_i2c_command_finish_error)
	//					else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
	//					{
	//						pPPM.u8finistate_step++;
	//					}
	//				}
	//			}
	//
	//			break;
	//
	//		//+ modify_ucsi_function>>
	//
	//		//		case rt_lpm_set_pdm_fail:
	//		//			if (i2c_rt_lpm_ext_get_error_status(portnum_on_vendor_pd))
	//		//			{
	//		//				pPPM.u8finistate_step++;
	//		//			}
	//		//
	//		//			break;
	//		//
	//		//		case rt_lpm_set_pdm_fail1:
	//		//			if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
	//		//			{
	//		//				if ((PD_I2C_Read_Buffer[0]&0x03) == rt_i2c_command_finish_success)   // Success
	//		//				{
	//		//					pPPM.u8finistate_step++;
	//		//				}
	//		//				else if ((PD_I2C_Read_Buffer[0]&0x03) == rt_i2c_command_finish_error)    // Error
	//		//				{
	//		//					;
	//		//				}
	//		//			}
	//		//
	//		//			break;
	//		//
	//		//		case rt_lpm_set_pdm_fail2:
	//		// ucsi modify>>
	//		case rt_lpm_set_pdm_fail:
	//			if (i2c_rt_lpm_ext_get_error_status(portnum_on_vendor_pd))
	//			{
	//				pPPM.u8finistate_step++;
	//			}
	//
	//			break;
	//
	//		// ucsi modify
	//		case rt_lpm_set_pdm_fail1:
	//			if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
	//			{
	//				//				if ((PD_I2C_Read_Buffer[0]&0x03) == rt_i2c_command_finish_success)   // Success
	//				if (s->fbit.cmd_sts == rt_i2c_command_finish_success)   // success
	//				{
	//					pPPM.u8finistate_step++;
	//				}
	//				//				else if ((PD_I2C_Read_Buffer[0]&0x03) == rt_i2c_command_finish_error)    // Error
	//				else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)   // success
	//				{
	//					;
	//				}
	//			}
	//
	//			break;
	//
	//		case rt_lpm_set_pdm_fail2:
	//
	//			// modify ucsi <<
	//			if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
	//			{
	//				pPPM.u16ErrorInfo = ((PD_I2C_Read_Buffer[1]<<8)|PD_I2C_Read_Buffer[0]);
	//				rtPPM_SET_ERROR(pPPM.u16ErrorInfo);
	//			}
	//
	//			break;
	//		}
	// ucsi_yellow_bang
}

static UINT8 i2c_rt_lpm_set_new_cam(UINT8 portnum_on_vendor_pd)		// 20240313 CHECK AGAIN
{
	rt_lpm_set_new_cam_s *s = (rt_lpm_set_new_cam_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x0E;
	s->wr_data_len = 0x08;
	s->sub_cmd = 0x0F;
	s->port_num = 0;
	s->param1.field.enterorexit = pPPM.pUCSI->stControl.pCmdSpec[0] & 0x01;
	s->param2.field.newcam = pPPM.pUCSI->stControl.pCmdSpec[1];
	s->amspecific.byte[0] = pPPM.pUCSI->stControl.pCmdSpec[2];
	s->amspecific.byte[1] = pPPM.pUCSI->stControl.pCmdSpec[3];
	s->amspecific.byte[2] = pPPM.pUCSI->stControl.pCmdSpec[4];
	s->amspecific.byte[3] = pPPM.pUCSI->stControl.pCmdSpec[5];
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,10,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/**
 * @brief Sets a new CAM (Connection/Configuration Access Module) for low power mode (LPM) operation.
 *
 * This function configures the CAM for the specified port to enable or update
 * low power mode settings, typically used in power delivery or power management
 * scenarios.
 *
 * @param portnum_on_vendor_pd The port number as defined by the vendor's Power Delivery (PD) implementation.
 */
static void rt_lpm_set_new_cam(UINT8 portnum_on_vendor_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_lpm_set_new_cam_init:
		if (i2c_rt_lpm_set_new_cam(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_lpm_set_new_cam_stp1:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				rtPPM_CMD_COMPLETED(0);
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				rtPPM_SET_ERROR(ERR_CC_COMMUNICATION_ERROR);
			}
		}

		break;
	}
}

/**
 * @brief Checks for interrupt events on the specified PD port.
 *
 * This static function processes and handles any interrupt events that may have occurred
 * on the given Power Delivery (PD) port. It is intended for internal use within this module.
 *
 * @param portnum_in_total_pd The index or number of the PD port to check for interrupt events.
 */
static void rt_check_int_event(UINT8 portnum_in_total_pd)
{
	UINT16 notifyevent = 0;
#ifdef SUP_PD_PWR_SWITCH_DELAY
	UINT8 u8ConnectSta = 0;
#endif
	rt_lpm_get_status_status_data_s *s = (rt_lpm_get_status_status_data_s*)(PD_I2C_Read_Buffer);
	notifyevent = ((s->statuschangeH.byte << 8) | s->statuschangeL.byte);
#ifdef SUP_PD_PWR_SWITCH_DELAY

	if (IS_MASK_SET(asPDDataS[PD_Port1].Status1, PdCurContract)
			&& IS_MASK_SET(asPDDataS[PD_Port2].Status1, PdCurContract)
	   )
	{
		u8ConnectSta = 2;
	}

#endif

	if (notifyevent)
	{
		pPPM.u16Event[portnum_in_total_pd] |= (pPPM.u16NotifyMask & notifyevent);
	}

	RT_INT_STATUS_MASK[0] = s->statuschangeL.byte;
	RT_INT_STATUS_MASK[1] = s->statuschangeH.byte;
	RT_INT_STATUS_MASK[2] = s->statuschangeUL.byte;
	RT_INT_STATUS_MASK[3] = s->statuschangeUH.byte;
	pPPM.uECevent_Port[portnum_in_total_pd].field.b3PowerOpMode = s->port_opt_mode;
	pPPM.uECevent_Port[portnum_in_total_pd].field.b1ConStatus = s->connect_status;
	pPPM.uECevent_Port[portnum_in_total_pd].field.b1PowerDir = s->power_dir;
	CLEAR_MASK(asPDDataS[portnum_in_total_pd].Status1, (PdCurContract + PdCurPowrRole + PdCurDataRole));

	// add_p2p_function>>
	if (s->power_dir)
	{
		SET_MASK(asPDDataS[portnum_in_total_pd].Status1, PdCurPowrRole);
	}
	else
	{
		CLEAR_MASK(asPDDataS[portnum_in_total_pd].Status1, PdCurPowrRole);
	}

	// add_p2p_function<<
	ECBTemp1 = pPPM.uECevent_Port[portnum_in_total_pd].field.b8PartnerFlag;
	pPPM.uECevent_Port[portnum_in_total_pd].field.b8PartnerFlag = (s->port_partner_usb<<0)						\
		+(s->port_partner_alternate_mode<<1)		\
		+(s->port_partner_reserved0<<2)				\
		+(s->port_partner_hp_alt_mode_enter<<3)		\
		+(s->port_partner_tbt_alt_mode_enter<<4);
	//+(s->port_partner_reserved1<<5);
	ECBTemp1 = pPPM.uECevent_Port[portnum_in_total_pd].field.b3PartnerType;
	pPPM.uECevent_Port[portnum_in_total_pd].field.b3PartnerType = s->port_partner_type;
	pPPM.uECevent_Port[portnum_in_total_pd].field.RDO0 = s->pdo[0];
	pPPM.uECevent_Port[portnum_in_total_pd].field.RDO1 = s->pdo[1];
	pPPM.uECevent_Port[portnum_in_total_pd].field.RDO2 = s->pdo[2];
	pPPM.uECevent_Port[portnum_in_total_pd].field.RDO3 = s->pdo[3];

	if (IS_MASK_SET(asPDDataS[portnum_in_total_pd].Status1,PdPortConnect)!=s->connect_status)
	{
		u8SYS_USB_MODE = 0xff;					//  reset usb mode
	}

	if (s->connect_status == 1)
	{
		SET_MASK(asPDDataS[portnum_in_total_pd].Status1, PdPortConnect);
		u8PdAdp_MSGID_Time = 6;		// 6 * 0.5s = 3s

		if (s->plug_direction)
		{
			SET_MASK(asPDDataS[portnum_in_total_pd].Status1, PdCCPolarity);
		}
		else
		{
			CLEAR_MASK(asPDDataS[portnum_in_total_pd].Status1, PdCCPolarity);
		}

		if (s->power_dir == typec_connector_op_consumer)
		{
			CLEAR_MASK(asPDDataS[portnum_in_total_pd].Status1, PdCurPowrRole);
		}
		else
		{
			// Set means work as provider
			SET_MASK(asPDDataS[portnum_in_total_pd].Status1, PdCurPowrRole);
			//CLEAR_MASK(Sensor_Status0,TypeC_AC_In);
			//typec_power_misc[portnum_in_total_pd].pdcontrol.fd.PD_DRP_SUPPORT = 0;
			asPDDataS[portnum_in_total_pd].ContractCurrent = 0;	//*10
			asPDDataS[portnum_in_total_pd].ContractVolt = 0;	//*50
			asPDDataS[portnum_in_total_pd].ContractWatt = 0;
		}

		// if parter is DFP, PD is UFP
		if (s->port_partner_type == typec_connector_partner_type_dfp_att)
		{
			CLEAR_MASK(asPDDataS[portnum_in_total_pd].Status1, PdCurDataRole);
		}
		// if parter is UFP, PD is DFP
		else if (s->port_partner_type == typec_connector_partner_type_ufp_att)
		{
			SET_MASK(asPDDataS[portnum_in_total_pd].Status1, PdCurDataRole);
		}

		//check Port Operation Mode: This field shall indicate the current mode of operation of the port.
		if (s->port_opt_mode == PWR_PD)
		{
			SET_MASK(asPDDataS[portnum_in_total_pd].Status1, PdCurContract);
		}
		else if (s->port_opt_mode == PWR_TYPEC_3A)
		{
		}
		else if (s->port_opt_mode == PWR_USB_TYPEC_DEFAULT)
		{
		}
	}
	else
	{
#ifdef SUP_PD_PWR_SWITCH_DELAY

		if (u8ConnectSta == 2)
		{
			u8PwrSourceDebounce = T_MultPowerSwap_DEBOUNCE;
			//RamDebug(0xCA);
		}

#endif
		rt_PD_Init_Var(portnum_in_total_pd,0);
		pPPM.pollingbatterychargingstatus_time = 0;
		memset(&pPPM.uECevent_Port[portnum_in_total_pd].status_data[0], 0, 7);
		pPPM.detect_battcharging = 0;

		if (IS_MASK_CLEAR(asPDDataS[PD_Port1].Status3, Pd_PortEnable)
				&&IS_MASK_CLEAR(asPDDataS[PD_Port2].Status3, Pd_PortEnable))
		{
			u16PD_SysVoltage = 0;
			u16PD_SysCurrent = 0;
			u16PD_SysWatt = 0;
		}

#if (HP_ALT_MODE_SUPPORT)
		UsbcHpAltSetModeExit(portnum_in_total_pd);
#endif
	}

	if ((s->connect_status == typec_connector_in)
			&&(s->power_dir == typec_connector_op_consumer)
	   )
	{
	}

	if (IS_MASK_SET(asPDDataS[portnum_in_total_pd].Status1, PdPortConnect))
	{
		if (IS_MASK_SET(asPDDataS[portnum_in_total_pd].Status1, PdCCPolarity))		// PD CC Polarity ;  0:CC1 ;1:CC2.
		{
			asPDDataS[portnum_in_total_pd].FAStat = (PORT_PARTNER_CONN_STATUS | CC_POLARITY | DFP_ATTACHED);
		}
		else
		{
			asPDDataS[portnum_in_total_pd].FAStat = (PORT_PARTNER_CONN_STATUS | DFP_ATTACHED);
		}

		if (IS_MASK_SET(asPDDataS[portnum_in_total_pd].Status1, PdCurPowrRole))
		{
			CLEAR_MASK(asPDDataS[portnum_in_total_pd].FAStat, PWR_ATTACHED);		// for factory tool use!
			SET_MASK(asPDDataS[portnum_in_total_pd].FAStat, DFP_ATTACHED);			// for factory tool use!
		}
		else
		{
			SET_MASK(asPDDataS[portnum_in_total_pd].FAStat,PWR_ATTACHED);			// for factory tool use!
			CLEAR_MASK(asPDDataS[portnum_in_total_pd].FAStat,DFP_ATTACHED);			// for factory tool use!
		}

		// When PD not contract, the PdCurPowrRole is invalid.
		if (IS_MASK_CLEAR(asPDDataS[portnum_in_total_pd].Status1, PdCurContract))
		{
			CLEAR_MASK(asPDDataS[portnum_in_total_pd].FAStat, PWR_ATTACHED);
			SET_MASK(asPDDataS[portnum_in_total_pd].FAStat, DFP_ATTACHED);			// for factory tool use!
		}
	}
	else
	{
		CLEAR_MASK(asPDDataS[portnum_in_total_pd].FAStat, (PORT_PARTNER_CONN_STATUS + CC_POLARITY + DFP_ATTACHED + PWR_ATTACHED));
	}

	PD_FAStatus[portnum_in_total_pd] = asPDDataS[portnum_in_total_pd].FAStat;
}

/**
 * @brief Checks the status of the connector for a given port.
 *
 * This function evaluates the current status of a connector based on the provided
 * port numbers. It may be used to determine if a connector is properly attached,
 * detached, or in an error state.
 *
 * @param portnum_on_vendor_pd The port number as recognized by the vendor's PD (Power Delivery) implementation.
 * @param portnum The logical or physical port number used by the system.
 */
void rt_check_connector_status(UINT8 portnum_on_vendor_pd,UINT8 portnum)
{
}


/**
 * @brief Checks and retrieves the Power Data Object (PDO) for the specified port.
 *
 * This function performs validation and retrieval of the PDO for a given port number
 * in the total Power Delivery (PD) system. It is used internally to ensure that the
 * correct PDO is accessed based on the provided port index.
 *
 * @param portnum_in_total_pd The index of the port in the total PD system for which
 *                            the PDO should be checked and retrieved.
 */
static void rt_check_get_pdo(UINT8 portnum_in_total_pd)
{
	UINT8 pdo_index = u8RtkPDO_Index[portnum_in_total_pd] - 1;
	UINT16  ContractWattbk;
	rt_lpm_get_sink_pdos_data_s *s = (rt_lpm_get_sink_pdos_data_s*)(PD_I2C_Read_Buffer);
	decode_typec_pdos_data_s *pd = (decode_typec_pdos_data_s*)(&s->pdo[pdo_index]);
	RTKPD_RamDebug(0xF3);
	RTKPD_RamDebug(s->pdo[pdo_index] >> 24);
	RTKPD_RamDebug(s->pdo[pdo_index] >> 16);
	RTKPD_RamDebug(s->pdo[pdo_index] >> 8);
	RTKPD_RamDebug(s->pdo[pdo_index]);

	if (pd->typec_pdos.fb.cap_dual_role_power)
	{
		//			SET_MASK(asPDDataS[portnum_in_total_pd].PwrStat,PD_DRP_SUPPORT);
		//typec_power_misc[portnum_in_total_pd].pdcontrol.fd.PD_DRP_SUPPORT = 1;
	}

	asPDDataS[portnum_in_total_pd].ContractCurrent = ((pd->typec_pdos.fb.cap_max_curh << 8) + pd->typec_pdos.fb.cap_max_cur) & 0x3FF;
	asPDDataS[portnum_in_total_pd].ContractCurrent_Lo = pd->typec_pdos.fb.cap_max_cur;
	asPDDataS[portnum_in_total_pd].ContractCurrent_Hi = (pd->typec_pdos.fb.cap_max_curh & 0x03);
	asPDDataS[portnum_in_total_pd].ContractVolt = ((pd->typec_pdos.fb.cap_volth << 6) + pd->typec_pdos.fb.cap_volt) & 0x3FF;
	asPDDataS[portnum_in_total_pd].ContractVolt_Lo = (UINT8) asPDDataS[portnum_in_total_pd].ContractVolt;
	asPDDataS[portnum_in_total_pd].ContractVolt_Hi = (UINT8)(asPDDataS[portnum_in_total_pd].ContractVolt >> 8);
	u32PDAdp_Volt = asPDDataS[portnum_in_total_pd].ContractVolt;
	u32PDAdp_Curr = asPDDataS[portnum_in_total_pd].ContractCurrent;
	//asPDDataS[portnum_in_total_pd].ContractWatt= ((((asPDDataS[portnum_in_total_pd].ContractVolt)/10) * ((asPDDataS[portnum_in_total_pd].ContractCurrent/10)))/10);
	ContractWattbk = asPDDataS[portnum_in_total_pd].ContractWatt;
	asPDDataS[portnum_in_total_pd].ContractWatt= ((u32PDAdp_Volt * u32PDAdp_Curr)/1000);
	asPDDataS[portnum_in_total_pd].ContractWatt_Lo = (UINT8)asPDDataS[portnum_in_total_pd].ContractWatt;
	asPDDataS[portnum_in_total_pd].ContractWatt_Hi = (UINT8)(asPDDataS[portnum_in_total_pd].ContractWatt >> 8);

	if (ContractWattbk!=asPDDataS[portnum_in_total_pd].ContractWatt)
	{
		//asPDDataS[portnum_in_total_pd].Status3 = 0;
		//asPDDataS[portnum_in_total_pd].PwrSwitch = 0;
		CLEAR_MASK(asPDDataS[portnum_in_total_pd].PwrSwitch, PD_PwrStatusConfirm);
		CLEAR_MASK(asPDDataS[portnum_in_total_pd].PwrSwitch, PD_PwrEnable);
		CLEAR_MASK(asPDDataS[portnum_in_total_pd].Status3, PdPortEnableDone|Pd_PortEnable);
		u8PD_SrvDone_Time = 4;	//delay 4 sec for adapter check and path open
	}

#if 1 //(Support_PD_UPCtrl)
	pd = (decode_typec_pdos_data_s*)(&s->pdo[0]);	// unconstrain power status at pdo 0

	if (pd->typec_pdos.fb.cap_unconstr_Power)
	{
		// has external power supply
		SET_MASK(asPDDataS[portnum_in_total_pd].Status1,PdunconstrPwr);
	}
	else
	{
		CLEAR_MASK(asPDDataS[portnum_in_total_pd].Status1,PdunconstrPwr);
	}

#endif	//Support_PD_UPCtrl
}
//New_Old_docking>>
//	const UINT8  lenovo_attention_vdm[]=
//	{
//		0x06,0x81,0xEF,0x17,
//	};
//
//	const UINT8  ack_vdm_with_update_lenovo_status[]=
//	{
//		0x50,0x80,0xEF,0x17,
//	};
//const UINT8  lenovo_svid_vdm[]=
//{
//	0xEF,0x17,
//};
// add_p2p_function>>
//enum _lenovo_vdm_command_
//{
//	vdm_cmd_attention = 0x06,
//	//		vdm_cmd_reserve_ack_vdm_with_update_p2p_status = 0x12,
//	vdm_cmd_reserve_ack_vdm_with_update_lenovo_status = 0x50,
//};
// add_p2p_function<<

static void rt_check_get_vdm(UINT8 portnum_in_total_pd)
{
	//rt_lpm_get_vdm_data_s *s = (rt_lpm_get_vdm_data_s*)(PD_I2C_Read_Buffer);
	//pdecode_typec_vdm_data_s st = (pdecode_typec_vdm_data_s)(PD_I2C_Read_Buffer);
	//asPDDataS[portnum_in_total_pd].SVID = st->typec_vdm.fb.svid;
#if (HP_ALT_MODE_SUPPORT)
	PD_Proc_VDMMsgReceive(portnum_in_total_pd, u8RtkPD_Message_Len, PD_I2C_Read_Buffer);
#endif
}

/**
 * @brief Resets the Realtek OEM Power Delivery (PD) controller.
 *
 * This function performs a reset operation on the Realtek OEM PD controller,
 * reinitializing its state and configuration as required by the system.
 * It should be called whenever a PD reset is necessary, such as during
 * error recovery or system reinitialization.
 *
 * @note Ensure that any ongoing PD transactions are properly handled before
 *       invoking this reset to avoid unexpected behavior.
 */
void realtek_Oem_Pd_Reset(void)
{
	if (System_Pd_type == RTK_PD)
	{
		SET_MASK(asPDDataS[0].FlowVar[2], rtSet_Pd_Reset);
		CLEAR_MASK(asPDDataS[0].FlowVar[0], rtSet_INIT);
#if (PD_PortAll > 1)
		SET_MASK(asPDDataS[1].FlowVar[2], rtSet_Pd_Reset);
		CLEAR_MASK(asPDDataS[1].FlowVar[0], rtSet_INIT);
#endif
	}
}

/**
 * @brief Initializes the Realtek OEM Power Delivery (PD) functionality.
 *
 * This function sets up the necessary hardware and software resources required
 * for Power Delivery operations specific to Realtek OEM implementations.
 * It should be called during system initialization before any PD-related
 * operations are performed.
 *
 * @note Ensure that all dependencies for PD initialization are met before calling this function.
 */
void realtek_Oem_Pd_Init(void)
{
	if (System_Pd_type == RTK_PD)
	{
		SET_MASK(asPDDataS[0].FlowVar[0], rtSet_INIT);
#if (PD_PortAll > 1)
		SET_MASK(asPDDataS[1].FlowVar[0], rtSet_INIT);
#endif
		/* oem pd init process first */
		pPPM.con_num = 0;
		rtPPM_SET_STATE(PPM_PROCESS_OEM_CMD);
	}
}

//******************************************************************************
// Function table for oem pd control process
//
//
//	//0			rt_PD_null
//	//1			rt_PD_INIT
//	//2			rt_PD_GetPDO
//******************************************************************************


//#define Set_INIT						BIT0
//#define Get_IC_STS					BIT1
//#define Get_PDO 						BIT2
//#define Set_PORT_PWR					BIT3
//#define Get_VDM						BIT4
//#define Set_VDM						BIT5
//#define Get_VDO						BIT6
//#define Set_TPC_CSD_OpMode			BIT7
//
//#define Set_Mux_reset					BIT0
//#define Set_reconnector				BIT1
//#define Set_PDO						BIT2

const FUNCT_PTR_B_BS  realtek_pd_oem_driver[]=
{
	rt_PD_INIT,						/* FlowVar[0],BIT0	rtSet_INIT */
	rt_PD_GetIcStatus,				/* FlowVar[0],BIT1	rtGet_IC_STS */
	rt_PD_GetPDO,					/* FlowVar[0],BIT2	rtGet_PDO */
	rt_PD_SetPwrSwitch,				/* FlowVar[0],BIT3	rtSet_PORT_PWR */
	rt_PD_getvdm,					/* FlowVar[0],BIT4	rtGet_VDM */
	rt_PD_sendvdm,					/* FlowVar[0],BIT5	rtSet_VDM */
	rt_PD_GetVDO,					/* FlowVar[0],BIT6	rtGet_VDO */
	rt_PD_Set_TPC_CSD_OpMode,		/* FlowVar[0],BIT7	rtSet_TPC_CSD_OpMode */

	rt_PD_mux_reset,				/* FlowVar[1],BIT0	rtSet_Mux_reset */
	rt_PD_Set_SYS_PWR_STATE,		/* FlowVar[1],BIT1	rtSet_SYS_PWR_STATE */
	rt_PD_reconnect,				/* FlowVar[1],BIT2	rtSet_reconnector */
	rt_PD_SetSrcPdo,				/* FlowVar[1],BIT3	rtSet_SrcPDO */
	rt_PD_Set_DP_CFG_VDO,			/* FlowVar[1],BIT4	rtSet_DP_CFG_VDO */
	rt_PD_Set_BBR,					/* FlowVar[1],BIT5 	rtSet_BBR_en */
	rt_PD_SetSnkPdo,				/* FlowVar[1],BIT6	rtSet_SnkPDO */
	rt_PD_SetPrSwap,				/* FlowVar[1],BIT7	rtSet_PRSwap */

	rt_PD_SetAlert,					/* FlowVar[2],BIT0	rtSet_Alert */
#ifdef RTK_Unify_Mod_ID
	rt_PD_SetModId,					/* FlowVar[2],BIT1  rtSet_Mod_ID */
	rt_PD_GetModId,					/* FlowVar[2],BIT2  rtGet_Mod_ID */
#else
	rt_PD_null,						/* FlowVar[2],BIT1 */
	rt_PD_null,						/* FlowVar[2],BIT2 */
#endif
	rt_PD_GetPwrState,				/* FlowVar[2],BIT3 	rtGet_PORT_PWR */
	rt_PD_SetPdReset,				/* FlowVar[2],BIT4  rtSet_Pd_Reset */
#ifdef RTK_Unify_Mod_ID
	rt_PD_SetAuxmuxAuto,			/* FlowVar[2],BIT5  rtSet_AuxMux_Auto */
#else
	rt_PD_null,						/* FlowVar[2],BIT5 */
#endif
#if SUPPORT_REIMER_UPDATE
	rt_PD_Set_Retimer_FW_Update_Mode,/* FlowVar[2],BIT6 rtSet_Retimer_FW_mode*/
#else
	rt_PD_null,						/* FlowVar[2],BIT6 */
#endif
	rt_PD_null,						/* FlowVar[2],BIT7 */
};

static UINT8 rt_PD_null(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	return lpm_oem_func_finish;
}

/*
 * VENDOR_CMD_ENABLE : 0x01/0xDA/0x01
 */
/**
 * @brief Handles SMBus events for the specified I2C port in low power mode.
 *
 * This function processes SMBus events on a given vendor-specific PD (Power Delivery)
 * I2C port when the system is in low power mode (LPM). The exact behavior depends
 * on the implementation and the hardware platform.
 *
 * VENDOR_CMD_ENABLE :
 * This command should be sent first by PPM, that to enable TCPM SMBus command
 * function, otherwise any command sent by PPM will response Ping_Status error
 * (0x23), format refer to Table as below. The command can be set in power on
 * state.
 *
 * command [0] = 0x01
 * command [1] = 0x03 (write data length)
 * data [0] = 0xDA (sub command 1)
 * data [1] = 0x0B (sub command 2)
 * data [2] = 0x01 (sub command 3)
 *
 * @param portnum_on_vendor_pd The I2C port number as defined by the vendor's PD implementation.
 * @return UINT8 Status code indicating the result of the SMBus event handling.
 */
static UINT8 i2c_rt_lpm_smbusen(UINT8 portnum_on_vendor_pd)
{
	rt_ppm_smbusen_s *s = (rt_ppm_smbusen_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x01;
	s->wr_data_len = 0x03;
	s->sub_cmd = 0xDA;
	s->cmd1 = 0x0B;
	s->cmd2 = 0x01;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,5,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

#ifdef SUP_RTK_UCSI_MSG
/**
 * @brief Sets the battery charging wattage for a given I2C port.
 *
 * This function configures the battery charging wattage for the specified
 * vendor PD (Power Delivery) port using I2C communication in low power mode.
 *
 * @param portnum_on_vendor_pd The port number on the vendor PD to set the charging wattage for.
 * @return UINT8 Status code indicating success or failure of the operation.
 */
static UINT8 i2c_rt_lpm_set_bat_chg_watt(UINT8 portnum_on_vendor_pd)
{
	UINT16 u16PD_WattNotChgLimit;
	UINT16 u16PD_WattSlowChgLimit;
	rt_lpm_set_bat_chg_watt_s *s = (rt_lpm_set_bat_chg_watt_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x05;
	s->sub_cmd = 0x3A;
	s->port_num = 0;

	switch (u8SUITABLE_ADAPTER_ID)
	{
	case System_140W:
		u16PD_WattNotChgLimit  = (65);
		u16PD_WattSlowChgLimit = (140);
		break;

	case System_100W:
		u16PD_WattNotChgLimit  = (45);
		u16PD_WattSlowChgLimit = (100);
		break;

	case System_90W:
		u16PD_WattNotChgLimit  = (45);
		u16PD_WattSlowChgLimit = (90);
		break;

	case System_65W:
		u16PD_WattNotChgLimit  = (25);
		u16PD_WattSlowChgLimit = (65);
		break;

	case System_45W:
	default:
		u16PD_WattNotChgLimit  = (25);
		u16PD_WattSlowChgLimit = (45);
		break;
	}

	s->DATA_24[0] = u16PD_WattSlowChgLimit;
	s->DATA_24[1] = u16PD_WattNotChgLimit;
	s->DATA_24[2] = 0;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,7,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}
#endif // (SUP_RTK_UCSI_MSG)
/*
 * RTK PD power on initialize
 * 1. enable TCPM smbus command function
 * 2. enable Notification event (Alert)
 */
static UINT8 rt_PD_INIT(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_init_smbus_en:
		if (i2c_rt_lpm_smbusen(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_init_smbus_en_trans_done:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				pPPM.u8finistate_step++;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				;
			}
		}

		break;

	case rt_pd_init_notify:
		if (i2c_rt_lpm_set_notification_enable(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_init_notify_trans_done:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				pPPM.u8finistate_step++;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				pPPM.u8finistate_step = rt_pd_init_smbus_en;
			}
		}

		break;
#ifdef SUP_RTK_UCSI_MSG

	case rt_pd_init_bat_chg_watt:
		if (i2c_rt_lpm_set_bat_chg_watt(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_init_bat_chg_watt_trans_done:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				pPPM.u8finistate_step++;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				pPPM.u8finistate_step++;
				//pPPM.u8finistate_step = rt_pd_init_smbus_en;
			}
		}

		break;
#endif // (SUP_RTK_UCSI_MSG)

	case rt_pd_init_read_connector_status:
		if (pPPM.delay)
		{
			pPPM.delay--;
		}
		else if (i2c_rt_lpm_get_status(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_init_read_connector_status_ping:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				pPPM.u8finistate_step++;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				;
			}
		}

		break;

	case rt_pd_init_read_connector_status_ready:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			RTKPD_RamDebug(0xDC);
			RTKPD_RamDebug(0x01);
			rt_check_oem_policy_function(portnum_on_vendor_pd, portnum_in_total_pd);
			rt_check_int_event(portnum_in_total_pd);
			SET_MASK(asPDDataS[portnum_in_total_pd].Status0, (PdRunInNormal + PdRunInit));
			SET_MASK(asPDDataS[portnum_in_total_pd].FlowVar[0], rtGet_IC_STS);
			SET_MASK(asPDDataS[portnum_in_total_pd].FlowVar[1], rtSet_SrcPDO);
			u8SYS_USB_MODE = 0xFF;
			u8RtkPD_PWRSTATE_DlyCNT = PWRSTATE_DlyMAXCNT;
			return lpm_oem_func_finish;
		}
	}

	return lpm_oem_func_notfinish;
}

/**
 * @brief Retrieves the source PDO (Power Data Object) of the partner device on the specified I2C RT LPM extension port.
 *
 * This function queries the partner device connected to the given port number and obtains its source PDO,
 * which describes the power capabilities offered by the partner device.
 *
 * @param portnum_on_vendor_pd The port number on the vendor-specific PD (Power Delivery) interface.
 * @return UINT8 The source PDO value retrieved from the partner device.
 */
static UINT8 i2c_rt_lpm_ext_get_partner_src_pdo(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_get_sink_pdo_s *s = (rt_lpm_get_sink_pdo_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x03;
	s->sub_cmd = 0x83;
	s->port_num = 0;
	s->PDO_S.PDO_T.field.pdotype = 1;	// 0:sink pdo 1:source pdo
	s->PDO_S.PDO_T.field.pdo = 1;		// 0:TCPM pdo 1:TCPM port partner pdo
	s->PDO_S.PDO_T.field.pdo_offset = 0;
	s->PDO_S.PDO_T.field.numofpdo = u8RtkPDO_Index[portnum_on_vendor_pd];
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,5,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/**
 * @brief Retrieves the Power Data Object (PDO) for a specified port.
 *
 * This function obtains the PDO information for a given port, based on the vendor-specific
 * port number and the total number of PD (Power Delivery) ports available.
 *
 * @param portnum_on_vendor_pd The port number as defined by the vendor's PD implementation.
 * @param portnum_in_total_pd The port number in the context of the total PD ports.
 * @return UINT8 The PDO value or status for the specified port.
 */
static UINT8 rt_PD_GetPDO(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_getpdo_reset:
		if (i2c_rt_lpm_ext_get_partner_src_pdo(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_getpdo_wait_ping_success:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				if (s->fbit.length)
				{
					pPPM.u8finistate_step++;
				}
				else
				{
					return lpm_oem_func_finish;
				}
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				return lpm_oem_func_fail;
			}
		}

		break;

	case rt_pd_getpdo_get:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			rt_check_get_pdo(portnum_in_total_pd);
			return lpm_oem_func_finish;
		}

		break;
	}

	return lpm_oem_func_notfinish;
}

/**
 * @brief Attempts to reconnect the I2C RT LPM (Local Policy Manager) external device on the specified vendor PD port.
 *
 * This function handles the reconnection process for an external device connected via I2C
 * on a given port number associated with the vendor's Power Delivery (PD) implementation.
 *
 * @param portnum_on_vendor_pd The port number as defined by the vendor's PD specification.
 * @return UINT8 Returns a status code indicating the result of the reconnection attempt.
 *               Typically, 0 indicates success, while non-zero values indicate failure.
 */
static UINT8 i2c_rt_lpm_ext_reconnect(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_get_connector_reset_s *s = (rt_lpm_get_connector_reset_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x03;
	s->sub_cmd = 0x1F;
	s->port_num = 0;
	s->hard_reset = 0x01;			// 1: hard reset 0: soft reset
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,5,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/**
 * @brief Handles the PD (Power Delivery) reconnection process for a specified port.
 *
 * This function manages the reconnection logic for a given vendor-specific PD port.
 *
 * @param portnum_on_vendor_pd The port number as recognized by the vendor-specific PD implementation.
 * @param portnum_in_total_pd The total number of PD ports available in the system.
 * @return UINT8 Status code indicating the result of the reconnection operation.
 */
static UINT8 rt_PD_reconnect(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_oem_lpm_reconnect:
		if (i2c_rt_lpm_ext_reconnect(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_oem_lpm_reconnect_wait_ping_success:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				return lpm_oem_func_finish;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				return lpm_oem_func_fail;
			}
		}

		break;
	}

	return lpm_oem_func_notfinish;
}

/**
 * @brief Resets the external multiplexer for low power mode on the specified I2C port.
 *
 * This function performs a reset operation on the external multiplexer (MUX)
 * associated with the given vendor-specific PD (Power Delivery) port number.
 *
 * @param portnum_on_vendor_pd The vendor-specific PD port number to identify which I2C port's MUX to reset.
 * @return UINT8 Status code indicating the result of the reset operation.
 */
static UINT8 i2c_rt_lpm_ext_mux_reset(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_mux_reset *s = (rt_lpm_mux_reset*)(PD_I2C_Write_Buffer);
	s->cmd = 0x1E;
	s->wr_data_len = 0x03;
	s->reserve = 0;
	s->port_num = 0;
	s->mux = 1;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,5,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

static UINT8 rt_PD_mux_reset(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_oem_lpm_mux_reset:
		if (i2c_rt_lpm_ext_mux_reset(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_oem_lpm_mux_reset_wait_ping_success:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				return lpm_oem_func_finish;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				return lpm_oem_func_fail;
			}
		}

		break;
	}

	return lpm_oem_func_notfinish;
}

/*
 * SEND_VDM : 0x08/0x19
 */

/*
 * SEND_VDM :
 * This request instructs TCPM to send a VDM to the one of three possible
 * recipients (SOP, SOP??or SOP?謕? attached to the TCPM.
 * command [0] = 0x08
 * command [1] = 2 + 4 *(N+1)
 * data [0] = 0x19 (sub command)
 * data [1] = 0x00 (port number)
 * data
 */
static UINT8 i2c_rt_lpm_sent_vdm(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_send_vdm_s *s = (rt_lpm_send_vdm_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = RT_HP_ALT_VDM_BUF[portnum_on_vendor_pd].u8_wr_len + 2;
	s->sub_cmd = 0x19;
	s->port_num = 0;
	/*
	 * VDM B[0] = pd vdm command
	 * VDM B[1] = 0x80/0x81
	 * VDM B[3:2] = SVID
	 */
	memcpy(&s->vdm_head[0], &RT_HP_ALT_VDM_BUF[portnum_on_vendor_pd].u8_wr_buf[0], 4);

	if (RT_HP_ALT_VDM_BUF[portnum_on_vendor_pd].u8_wr_len >= 8)
	{
		memcpy(&s->vdo1[0], &RT_HP_ALT_VDM_BUF[portnum_on_vendor_pd].u8_wr_buf[4], 4);
	}

	if (RT_HP_ALT_VDM_BUF[portnum_on_vendor_pd].u8_wr_len >= 12)
	{
		memcpy(&s->vdo2[0], &RT_HP_ALT_VDM_BUF[portnum_on_vendor_pd].u8_wr_buf[8], 4);
	}

	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,(s->wr_data_len + 2),PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/*
 * TCPM should act as a DFP which can initiate a VDM Request.
 * If TCPM act as a UFP, it can only send Attention.
 */
static UINT8 rt_PD_sendvdm(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	static UINT8  SendVDNRetryCNT = 0;
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_send_vdm_init:
		if (RtkCheckI2CIntActive(portnum_on_vendor_pd))
		{
			return lpm_oem_func_int_break;
		}

		if (pPPM.delay)
		{
			pPPM.delay--;
		}
		else if (i2c_rt_lpm_sent_vdm(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_send_vdm_wait_ping_suscess:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				//set ec vdm control param
#if (HP_ALT_MODE_SUPPORT)
				rt_pd_send_vdm_cmd_success(portnum_on_vendor_pd);
#endif
				SendVDNRetryCNT = 0;
				pPPM.delay = 0;
				return lpm_oem_func_finish;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
#if (RTK_PD_GETVDO_WA)

				if (1)	// To wait for rt_PD_sendvdm til success to avoid PD hang up
#else
				if (SendVDNRetryCNT < 10)
#endif
				{
					SendVDNRetryCNT++;
					pPPM.delay = 2;
					pPPM.u8finistate_step = rt_pd_send_vdm_init; // Resend VDM from RTK suggestions
				}
				else
				{
					pPPM.u8finistate_step++;
				}
			}
		}

		break;

	case rt_pd_send_vdm_done:
#if 0	// VDM error then need not read message
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
#endif
		{
			// Read error return
#if (HP_ALT_MODE_SUPPORT)
			rt_pd_send_vdm_cmd_error_chk(portnum_on_vendor_pd);
#endif
			SendVDNRetryCNT = 0;
			pPPM.delay = 0;
			return lpm_oem_func_finish;
		}

		break;
	}

	return lpm_oem_func_notfinish;
}

/*
 * GET_VDM : 0x08/0x99
 */

/*
 * GET_VDM :
 * This request instructs the TCPM to return the VDMs that it received from a
 * cable or device attached to the TCPM. The response to each request shall
 * contain only one VDM. VDMs shall be returned in the order they were received
 * by the Port. If there are no VDMs to return for the TCPM, the TCPM shall
 * return a zero length packet. The length of return data are indicated in
 * Data length filed of PING_STATUS.
 *
 * command [0] = 0x08
 * command [1] = 0x02 (write data length)
 * data [0] = 0x99 (sub command)
 * data [1] = 0x00 (port number)
 */
static UINT8 i2c_rt_lpm_ext_get_vdm(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_get_vdm_s *s = (rt_lpm_get_vdm_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x02;
	s->sub_cmd = 0x99;
	s->port_num = 0;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,4,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/*
 *
 */
static UINT8 rt_PD_getvdm(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_get_vdm_init:
		if (i2c_rt_lpm_ext_get_vdm(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_get_vdm_wait_ping_suscess:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				if (s->fbit.length)
				{
					pPPM.u8finistate_step++;
				}
				else
				{
					return lpm_oem_func_finish;
				}
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				rt_pd_get_vdm_cmd_error_chk(portnum_on_vendor_pd);
				return lpm_oem_func_fail;
			}
		}

		break;

	case rt_pd_get_vdm_done:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			rt_check_get_vdm(portnum_in_total_pd);
			return lpm_oem_func_finish;
		}

		break;
	}

	return lpm_oem_func_notfinish;
}

/*
 * FORCE_SET_POWER_SWITCH : 0x08/0x21
 */
/*
 * FORCE_SET_POWER_SWITCH :
 * This command is used to force TCPM to turn on/turn off its power switch
 * command [0] = 0x08
 * command [1] = 0x03 (write data length)
 * data [0] = 0x21 (sub command)
 * data [1] = 0x00 (port number)
 * data [2] : force set power switch data
 */
static UINT8 i2c_rt_lpm_set_port_power(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_force_set_power_switch_s *s = (rt_lpm_force_set_power_switch_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x03;
	s->sub_cmd = 0x21;
	s->port_num = 0;
	s->vbsin_en = 0;

	/*
	 * force set power switch data
	 * 	VBSIN_EN b[1:0] = 		2'b00 : VBSIN_EN off
	 * 							2'b01 : VBSIN_EN Diode
	 * 							2'b11 : VBSIN_EN On
	 * 	LP_EN b[3:2] =			2'b00 : LP_EN off
	 *							2'b01 : LP_EN Diode
	 *							2'b11 : LP_EN On
	 * 	VBSIN_EN Control b[6] =	1'b1 : TCPM shall set VBSIN_EN as b[1:0]
	 * 	LP_EN Control b[7] =	1'b1 : TCPM shall set LP_EN as b[3:2]
	 */

	if (IS_MASK_SET(asPDDataS[portnum_on_vendor_pd].PwrSwitch, PD_SetEnable))
	{
		s->vbsin_en = 3;
		CLEAR_MASK(asPDDataS[portnum_on_vendor_pd].Status3, PdPortSetDisable);
	}
	else
	{
		s->vbsin_en = 0;
		SET_MASK(asPDDataS[portnum_on_vendor_pd].Status3, PdPortSetDisable);
	}

	s->lp_en = 0;
	s->reserved = 0;
	s->vbsin_en_ctrl = 1;
	s->lp_en_ctrl = 0;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,5,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/*
 * The command is used to force TCPM to turn on/turn off its power switch
 */
static UINT8 rt_PD_SetPwrSwitch(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);
	RTKPD_RamDebug(0x13);
	RTKPD_RamDebug(pPPM.u8finistate_step);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_set_port_power:
		if (i2c_rt_lpm_set_port_power(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_set_port_power_wait_ping_suscess:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			CLEAR_MASK(asPDDataS[portnum_on_vendor_pd].PwrSwitch, PD_WaitPwrChg);

			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				SET_MASK(asPDDataS[portnum_on_vendor_pd].PwrSwitch, PD_PwrConfirm);

				if (IS_MASK_SET(asPDDataS[portnum_on_vendor_pd].PwrSwitch, PD_SetEnable))
				{
					SET_MASK(asPDDataS[portnum_on_vendor_pd].PwrSwitch, PD_PwrEnable);
				}
				else
				{
					CLEAR_MASK(asPDDataS[portnum_on_vendor_pd].PwrSwitch, PD_PwrEnable);
					//CLEAR_MASK(asPDDataS[portnum_on_vendor_pd].Status3, PdPortEnableDone|Pd_PortEnable);
					CLEAR_MASK(asPDDataS[portnum_on_vendor_pd].Status3, PdPortEnableDone);
				}

				return lpm_oem_func_finish;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				CLEAR_MASK(asPDDataS[portnum_on_vendor_pd].PwrSwitch, PD_PwrConfirm);
				return lpm_oem_func_fail;
			}
		}

		break;
	}

	return lpm_oem_func_notfinish;
}

/*
 * GET_VDO : 0x08/0x9A
 */

/*
 * GET_VDO :
 * This request is used to get VDO of TCPM/Cable/Attached Device supports.
 * The GET_VDO command indicates number of VDOs that PPM want to get in one
 * single GET_VDO Command.
 *
 * command [0] = 0x08
 * command [1] = 0x04 (write data length)
 * data [0] = 0x9A (sub command)
 * data [1] = 0x00 (port number)
 * data [2] = Number of VDOs b[2:0] :
 * 			  VDO Origin b[3] : 0 : Port VDO / 1 : Port Partner VDO
 * data [3] = VDO1 Type
 * data [4] = VDO2 Type
 */
static UINT8 i2c_rt_lpm_get_vdo(UINT8 portnum_on_vendor_pd)
{
	_rt_lpm_get_vdo_s *s = (_rt_lpm_get_vdo_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x03 + 1;	/* vdo num = 1 */
	s->sub_cmd = 0x9A;
	s->port_num = 0;
	s->Num_of_vdo = 1;
	s->VDO_Origin= 1;			/*	1 : Port Partner VDO */
	/*	0 : Port VDO */
	s->Reserved = 0;
	s->VDO1_Type= rt_pd_id_header_vdo;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,6,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/*
 *
 */
static UINT8 rt_check_vdo(UINT8 portnum_on_vendor_pd)	// 20240313 CHECK AGAIN
{
	asPDDataS[portnum_on_vendor_pd].SVID = 0;

	if (u8RtkPD_Message_Len >= 7)
	{
		/* From I2C Salease Log in RTK 5456
		 * PD_I2C_Read_Buffer[0] = 0x9A
		 * PD_I2C_Read_Buffer[1] = 0x00
		 * PD_I2C_Read_Buffer[2] = 0x09
		 * PD_I2C_Read_Buffer[3] = 0x01
		 * PD_I2C_Read_Buffer[4] = 0xFF
		 * PD_I2C_Read_Buffer[5] = 0xF0
		 * PD_I2C_Read_Buffer[6] = 0x03
		 */
		asPDDataS[portnum_on_vendor_pd].SVID = (*(UINT16*)(&PD_I2C_Read_Buffer[5]));
		asPDDataS[portnum_on_vendor_pd].SVID_Lo = PD_I2C_Read_Buffer[5];
		asPDDataS[portnum_on_vendor_pd].SVID_Hi = PD_I2C_Read_Buffer[6];
	}
	else if (u8RtkPD_Message_Len >= 4)
	{
		asPDDataS[portnum_on_vendor_pd].SVID = (*(UINT16*)(&PD_I2C_Read_Buffer[0]));
		asPDDataS[portnum_on_vendor_pd].SVID_Lo = PD_I2C_Read_Buffer[0];
		asPDDataS[portnum_on_vendor_pd].SVID_Hi = PD_I2C_Read_Buffer[1];
	}

	if (asPDDataS[portnum_on_vendor_pd].SVID != 0x0000)
	{
		asPDDataS[portnum_on_vendor_pd].get_svid_dly = 0;
	}

	return 1;
}

/*
 * The GET_VDO command indicates number of VDOs that PPM want to get in one
 * single GET_VDO Command.
 */
static UINT8 rt_PD_GetVDO(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_get_vdo_cmd:
		if (i2c_rt_lpm_get_vdo(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_get_vdo_wait_ping_success:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			//if ((PD_I2C_Read_Buffer[0] & 0x03) == rt_i2c_command_finish_success)
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				pPPM.u8finistate_step++;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				return lpm_oem_func_fail;
			}
		}

		break;

	case rt_pd_get_vdo_done:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			rt_check_vdo(portnum_in_total_pd);
			return lpm_oem_func_finish;
		}

		break;
	}

	return lpm_oem_func_notfinish;
}

/*
 * GET_IC_STATUS 0x3A
 */
/*
 * GET_IC_STATUS :
 * This command is used to get IC Status.
 *
 * command [0] = 0x3A
 * command [1] = 0x03 (write data length)
 * data [0] = 0x00-0x1E (offset)
 * data [1] = 0x00 (Reserved)
 * data [2] = 0x1F (data length)
 */
static UINT8 i2c_rt_lpm_ext_get_ic_status(UINT8 portnum_on_vendor_pd)
{
	_rt_lpm_get_ic_status_s *s = (_rt_lpm_get_ic_status_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x3A;
	s->wr_data_len = 0x03 ;
	s->offset = 0;
	s->Reserved= 0;
	s->datalen = 0x1F;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,5,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/*
 * Check PD information , PD read and Type-C connected
 */
static UINT8 rt_check_ic_status(UINT8 portnum_on_vendor_pd)
{
	if (u8RtkPD_Message_Len)
	{
		/*
			PD_I2C_Read_Buffer[0];	//	Rom Code: 0x0 Flash Code: 0x1
			PD_I2C_Read_Buffer[1];	//
			PD_I2C_Read_Buffer[2];	//	Not Care
			PD_I2C_Read_Buffer[3];	//	FW main version
			PD_I2C_Read_Buffer[4];	//	FW sub version1
			PD_I2C_Read_Buffer[5];	//	FW sub version2
			PD_I2C_Read_Buffer[6];	//
			PD_I2C_Read_Buffer[7];	//	Not Care
			PD_I2C_Read_Buffer[8];	//	Bit[0]:	0b:PD not ready;
												1b:PD is ready
		                                Bit[3]:	0b:TypeC not connected;
											  	1b:TypeC is connected;
		*/
		u8RtkPD_FW_MainVersion = PD_I2C_Read_Buffer[3];
		u8RtkPD_FW_SubVersion0 = PD_I2C_Read_Buffer[4];
		u8RtkPD_FW_SubVersion1 = PD_I2C_Read_Buffer[5];
		u8RtkPD_FW_Ready = PD_I2C_Read_Buffer[8] & 0x01;
#if (DEVIE_INFO_GATHERING_SUPPORT)
		uDevice_Info[0].PD_INFO[portnum_on_vendor_pd].PDversion[0] = PD_I2C_Read_Buffer[3];
		uDevice_Info[0].PD_INFO[portnum_on_vendor_pd].PDversion[1] = PD_I2C_Read_Buffer[4];
#endif
#ifdef RTK_Unify_Mod_ID

		if (PD_I2C_Read_Buffer[26] == 1)
		{
			SET_MASK(asPDDataS[0].FlowVar[2], rtSet_Mod_ID);
			RamDebug(0xCE);
		}
		else
		{
			RamDebug(0xCF);
			RamDebug(PD_I2C_Read_Buffer[26]);
		}

#endif
	}

	return 1;
}

/*
 * Get RTK IC status (information) function, the information inlcude firmware
 * version and id.
 *
 * The status (information) define
 * B[0] = data byte count
 * B[1] = 0 : Rom code / 1 : Flash code
 * B[4] = PD FW main version
 * B[5] = PD FW sub version #1
 * B[6] = PD FW sub version #2
 * B[9] = b[0] 0 : PD not ready / 1 : PD ready
 * 		  b[3] 0 : TypeC not connected / 1 : TypeC is connected
 * B[13:10] = PID/VID
 * B[15] = Running Flash Bank Offset
 */
static UINT8 rt_PD_GetIcStatus(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_get_ic_status_reset:
		if (i2c_rt_lpm_ext_get_ic_status(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_get_ic_status_wait_ping_success:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				pPPM.u8finistate_step++;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				return lpm_oem_func_fail;
			}
		}

		break;

	case rt_pd_get_ic_status_get:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			rt_check_ic_status(portnum_in_total_pd);
			return lpm_oem_func_finish;
		}

		break;
	}

	return lpm_oem_func_notfinish;
}

/*
 * SET_TPC_CSD_OPERATION_MODE : 0x08/0x1D
 */
/*
 * This command is used to set the mode that the port shall operate at.
 * The mode shall be subset of allowed mode reported in Port Capability.
 *
 * command [0] = 0x08
 * command [1] = 0x03 (write data length)
 * data [0] = 0x1D (sub command)
 * data [1] = 0x00 (port number)
 * data [2] = 	CSD Mode b[1:0]  : 0-Sink / 1-DRP / 2-Source
 * 				Accessory Support b[2] : 0-Not Support / 1-Support
 * 				DRP Mode b[4:3] : 0-normal / 1-with Try.Src / 2-with Try.Snk
 */
static UINT8 i2c_rt_lpm_set_tpc_csd_operation_mode(UINT8 portnum_on_vendor_pd)
{
	_rt_lpm_set_tpc_csd_operation_mode_s *s = (_rt_lpm_set_tpc_csd_operation_mode_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x03;
	s->sub_cmd = 0x1D;
	s->port_num = 0;

	/*
	 * Setup CSD mode of data byte
	 * 0 - Sink   disable port charge out
	 * 1 - DRP    normal operator
	 * 2 - Source
	 */
	if (IS_MASK_SET(u8RtkPD_Port_Cfg, (Rtk_Set_Port_Sink << portnum_on_vendor_pd)))
	{
		s->CSD_Mode = CSD_Mode_Sink;
	}
	else
	{
		s->CSD_Mode = CSD_Mode_Drp;
	}

	/* Accessory Support (1) */
	s->Accessory_Support = 0;
	/*
	 * DRP Mode
	 * 0 - normal
	 * 1 - with Try.Src
	 * 2 - with Try.Snk
	 */
	s->DRP_Mode = 0;
	s->Reserved = 0;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,5,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/*
 *
 */
static UINT8 rt_PD_Set_TPC_CSD_OpMode(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_set_tpc_csd_operation_mode:
		if (i2c_rt_lpm_set_tpc_csd_operation_mode(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_set_tpc_csd_operation_mode_wait_ping_success:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				pPPM.u8finistate_step++;

				if (IS_MASK_SET(u8RtkPD_Port_Cfg, (Rtk_Set_Port_Sink << portnum_on_vendor_pd)))
				{
#if 1

					// To avoid attached device phone can not be charged if DRP --> SINK
					// From RTK suggestions

					if (IS_MASK_CLEAR(u8RtkPD_Port_Cfg, (Rtk_Set_Port_New_Sink << portnum_on_vendor_pd))) // Current is source
					{
						if (IS_MASK_SET(asPDDataS[portnum_on_vendor_pd].Status1, PdPortConnect)
								&& (IS_MASK_SET(asPDDataS[portnum_on_vendor_pd].Status1, PdCurPowrRole))) // Sink role
						{
							SET_MASK(asPDDataS[portnum_on_vendor_pd].FlowVar[1], rtSet_reconnector);
						}
					}

#endif
					SET_MASK(u8RtkPD_Port_Cfg, (Rtk_Set_Port_New_Sink << portnum_on_vendor_pd));
				}
				else
				{
#if 1

					// To avoid attached device phone can not be charged if SINK --> DRP
					// From RTK suggestions

					if (IS_MASK_SET(u8RtkPD_Port_Cfg, (Rtk_Set_Port_New_Sink << portnum_on_vendor_pd))) // Current is sink
					{
						if (IS_MASK_SET(asPDDataS[portnum_on_vendor_pd].Status1, PdPortConnect)
								&& (IS_MASK_CLEAR(asPDDataS[portnum_on_vendor_pd].Status1, PdCurPowrRole))) // source role
						{
							SET_MASK(asPDDataS[portnum_on_vendor_pd].FlowVar[1], rtSet_reconnector);
						}
					}

#endif
					CLEAR_MASK(u8RtkPD_Port_Cfg, (Rtk_Set_Port_New_Sink << portnum_on_vendor_pd));
				}
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				if (IS_MASK_SET(u8RtkPD_Port_Cfg, (Rtk_Set_Port_Sink << portnum_on_vendor_pd)))
				{
					CLEAR_MASK(u8RtkPD_Port_Cfg, (Rtk_Set_Port_New_Sink << portnum_on_vendor_pd));
				}
				else
				{
					SET_MASK(u8RtkPD_Port_Cfg, (Rtk_Set_Port_New_Sink << portnum_on_vendor_pd));
				}

				return lpm_oem_func_fail;
			}
		}

		break;

	case rt_pd_set_tpc_csd_operation_mode_done:
		return lpm_oem_func_finish;
		break;
	}

	return lpm_oem_func_notfinish;
}

/*
 * SET_PDO : 0x08/0x03
 */

/*
 * SET_PDO :
 * This command is used to set TCPM Source or Sink PDO.
 *
 * command [0] = 0x08
 * command [1] = 3+4*N (write data length)
 * data [0] = 0x03 (sub command)
 * data [1] = 0x00 (port number)
 * data [2] = 	PDO Number b[2:0] :
 * 				PDO Type b[3] : 0??痣nk PDO of TCPM / 1??發urce PDO of TCPM
 * data [6:3] = PDO1
 * data [10:7] = PDO2
 */
static UINT8 i2c_rt_lpm_set_src_pdo(UINT8 portnum_on_vendor_pd)		// CHRIS CHECK AGAIN
{
	_rt_lpm_set_pdo_s *s = (_rt_lpm_set_pdo_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x07 ;		/* 3+4*pdo num */
	s->sub_cmd = 0x03;
	s->port_num = 0;
	s->pdo_num = 1;				/* 0 is reserved and 1~7 is valid */
	s->pdo_type = 1; 			/* 1 = source pdo 0 = sink pdo */
	s->reserved = 0;

	/* 5V 0.9A */
	//s->pdo0[0] = 0x5a;		/* 90 *10 mA = 900 mA */
	//s->pdo0[1] = 0x90;
	//s->pdo0[2] = 0x11;
	//s->pdo0[3] = 0x3e;
	if (IS_MASK_SET(asPDDataS[portnum_on_vendor_pd].Status3, PdPortPwrLimit))
	{
		/* 5V 1.5A */
		s->pdo0[0] = 0x96;	/* 150 *10 mA = 1500mA */
		s->pdo0[1] = 0x90;
		s->pdo0[2] = 0x11;
#if (TYPEC_PD_CHARGER)
		/* Bit27: externally powered = 0 */
		s->pdo0[3] = 0x37;	/* 0x3e; */
#else
		s->pdo0[3] = 0x1C;	/* Set bit25(Data Role Swap), and bit29(Dual-Role Power) */
#endif
	}
	else
	{
		// 5V 3.0A
		s->pdo0[0] = 0x2C;	/* 0x12C * 10 mA = 3000 mA */
		s->pdo0[1] = 0x91;
		s->pdo0[2] = 0x11;
#if (TYPEC_PD_CHARGER)
		/* Bit27: externally powered = 0 */
		s->pdo0[3] = 0x37;	/* 0x3e; */
#else
		/* Set bit25(Data Role Swap), and bit29(Dual-Role Power) */
		s->pdo0[3] = 0x1C;
#endif
	}

#ifdef Support_PD_UPCtrl

	if (IS_MASK_SET(asPDDataS[portnum_on_vendor_pd].UnConsPWRStatus,ext_power_enable))
	{
		s->pdo0[3] = (s->pdo0[3]|0x08); 	//Bit27 ( 1 bit) Externally Powered 			: pdo0[3] bit3
	}

#endif // (Support_PD_UPCtrl)
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,9,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

#define rt_pd_set_pdo_tcpm_is_connected_as_source_success 0x02
//#define rt_pd_set_pdo_tcpm_is_connected_as_sink_success 0x01
//#define rt_pd_set_pdo_cmd_fail 0x03

/*
 * This command is used to set TCPM Source or Sink PDO.
 */
static UINT8 rt_PD_SetSrcPdo(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)		// [CHECKED]
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_set_pdo_cmd:
		if (i2c_rt_lpm_set_src_pdo(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_set_pdo_cmd_wait:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			//if ((s->fbit.cmd_sts == rt_i2c_command_finish_success)
			//		|| (s->fbit.cmd_sts == rt_pd_set_pdo_tcpm_is_connected_as_source_success))
			if ((s->fbit.cmd_sts == rt_i2c_command_finish_success))
			{
				pPPM.u8finistate_step++;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				return lpm_oem_func_fail;
			}
		}

		break;

	case rt_pd_set_pdo_cmd_done:
		return lpm_oem_func_finish;
		break;
	}

	return lpm_oem_func_notfinish;
}

static UINT8 i2c_rt_lpm_ext_get_tcpm_sink_pdo(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_get_sink_pdo_s *s = (rt_lpm_get_sink_pdo_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x03;
	s->sub_cmd = 0x83;
	s->port_num = 0;
	s->PDO_S.PDO_T.field.pdotype = 0;	// 0:sink pdo 1:source pdo
	s->PDO_S.PDO_T.field.pdo = 0;		// 0:TCPM pdo 1:TCPM port partner pdo
	s->PDO_S.PDO_T.field.pdo_offset = 0;
	s->PDO_S.PDO_T.field.numofpdo = 7;	// MAX Num = 7
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,5,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

static UINT8 i2c_rt_lpm_set_snk_pdo(UINT8 portnum_on_vendor_pd)	// 20240313 CHECK AGAIN
{
	UINT8 i;
	UINT8 pdo_num = (u8RtkPD_Message_Len / 4);	// according received SINK PDO data to set PDO number.
	_rt_lpm_set_pdo_s *s = (_rt_lpm_set_pdo_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = (3 + 4*pdo_num);
	s->sub_cmd = 0x03;
	s->port_num = 0;
	s->pdo_num = pdo_num;			// 0 is reserved
	s->pdo_type = 0;				// 1 = source pdo 0 = sink pdo
	s->reserved = 0;
	//s->pdo0[0] = i2C_OneShotRdBuf[0];
	//s->pdo0[1] = i2C_OneShotRdBuf[1];
	//s->pdo0[2] = i2C_OneShotRdBuf[2];
	//s->pdo0[3] = i2C_OneShotRdBuf[3];

	for (i = 0 ; i < pdo_num ; i++)
	{
		PD_I2C_Write_Buffer[5+0+i*4] = PD_I2C_Read_Buffer[0+i*4];
		PD_I2C_Write_Buffer[5+1+i*4] = PD_I2C_Read_Buffer[1+i*4];
		PD_I2C_Write_Buffer[5+2+i*4] = PD_I2C_Read_Buffer[2+i*4];
		PD_I2C_Write_Buffer[5+3+i*4] = PD_I2C_Read_Buffer[3+i*4];
	}

#ifdef Support_PD_UPCtrl
	s->pdo0[3] &= (~(0x08));

	if (IS_MASK_SET(asPDDataS[portnum_on_vendor_pd].UnConsPWRStatus,ext_power_enable))
	{
		s->pdo0[3] = (s->pdo0[3]|0x08); 	//Bit27 ( 1 bit) Externally Powered 			: pdo0[3] bit3
	}

#endif	// (Support_PD_UPCtrl)
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,(s->wr_data_len + 2),PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

static UINT8 rt_PD_SetSnkPdo(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_get_snk_pdo_cmd:
		if (i2c_rt_lpm_ext_get_tcpm_sink_pdo(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_get_snk_pdo_cmd_wait:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				if (s->fbit.length)
				{
					pPPM.u8finistate_step++;
				}
				else
				{
					return lpm_oem_func_finish;
				}
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				return lpm_oem_func_fail;
			}
		}

		break;

	case rt_pd_get_snk_pdo_cmd_get:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			if (i2c_rt_lpm_set_snk_pdo(portnum_in_total_pd))
			{
				pPPM.u8finistate_step = rt_pd_set_snk_pdo_cmd_wait;
			}
			else
			{
				return lpm_oem_func_fail;
			}
		}

	case rt_pd_set_snk_pdo_cmd_wait:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if ((s->fbit.cmd_sts == rt_i2c_command_finish_success))
			{
				pPPM.u8finistate_step++;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				return lpm_oem_func_fail;
			}
		}

		break;

	case rt_pd_set_snk_pdo_cmd_done:
		return lpm_oem_func_finish;
		break;
	}

	return lpm_oem_func_notfinish;
}

static UINT8 i2c_rt_lpm_set_dp_cfg_vdo(UINT8 portnum_on_vendor_pd)
{
	UINT8 u8RTK_PD_HiRes_Data;
	_rt_lpm_set_vdo_s *s = (_rt_lpm_set_vdo_s*)(PD_I2C_Write_Buffer);

	if (IS_MASK_SET(u8SYS_MISC2, high_resolution_mode))
	{
		u8RTK_PD_HiRes_Data = 0x04;	/* (PinD,(4Lane) DisplayPort Config.) [CC log -> DP Config: 0x806] */
	}
	else
	{
		// For RTK common fullprint , before is 0x00.
		u8RTK_PD_HiRes_Data = 0x08;	/* (default & detection mode) */
	}

	s->cmd = 0x08;
	s->wr_data_len = 0x03 + 0x05;
	s->sub_cmd = 0x1A;
	s->port_num = 0x00;
	s->vdo_misc = 0x01;
	s->vdo_type = 0x0E;
	s->vdo1_data[0] = 0x06;
	s->vdo1_data[1] = u8RTK_PD_HiRes_Data;
	s->vdo1_data[2] = 0x00;
	s->vdo1_data[3] = 0x00;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,10,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

static UINT8 rt_PD_Set_DP_CFG_VDO(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_set_dp_cfg_vdo_cmd:
		if (i2c_rt_lpm_set_dp_cfg_vdo(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_set_dp_cfg_vdo_cmd_wait:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if ((s->fbit.cmd_sts == rt_i2c_command_finish_success))
			{
				pPPM.u8finistate_step++;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				return lpm_oem_func_fail;
			}
		}

		break;

	case rt_pd_set_dp_cfg_vdo_cmd_done:
		return lpm_oem_func_finish;
		break;
	}

	return lpm_oem_func_notfinish;
}

static UINT8 rt_lpm_set_bbr_cts(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_set_bbr_cts_s *s = (rt_lpm_set_bbr_cts_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x03;
	s->sub_cmd = 0x27;
	s->port_num = 0;
	s->data8 = u8PD_BBR_Ctrl;			//enable bbr cts
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,5,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

static UINT8 rt_PD_Set_BBR(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)		// CHRIS CHECK AGAIN
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_set_bbr_cmd:
		if (rt_lpm_set_bbr_cts(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_set_bbr_cmd_wait:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if ((s->fbit.cmd_sts == rt_i2c_command_finish_success))
			{
				pPPM.u8finistate_step++;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				return lpm_oem_func_fail;
			}
		}

		break;

	case rt_pd_set_bbr_cmd_done:
		return lpm_oem_func_finish;
		break;
	}

	return lpm_oem_func_notfinish;
}
#if SUPPORT_REIMER_UPDATE
static UINT8 rt_lpm_set_retimer_FW_mode(UINT8 portnum_on_vendor_pd)
{
	_rt_lpm_set_retimer_FW_s *s = (_rt_lpm_set_retimer_FW_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x20;
	s->wr_data_len = 0x03;
	s->sub_cmd = 0x00;
	s->port_num = 0;

	//if (SystemIsS5)
	if (IS_MASK_SET(RetimerFWUpdateStatus,TBT_UpdateStart)) // to amend timing by PD vendor's request.
	{
		s->data8 = 0x00;    				// 0 : fw updte starts
	}
	else //if(SystemIsS0)
	{
		s->data8 = 0x01;    				// 1 : fw updte ends
	}

	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,5,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

static UINT8 rt_PD_Set_Retimer_FW_Update_Mode(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	//#define rt_pd_set_pdo_tcpm_is_connected_as_source_success 0x02
	//#define rt_pd_set_pdo_tcpm_is_connected_as_sink_success 0x01
	//#define rt_pd_set_pdo_cmd_fail 0x03
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_set_retimer_update_cmd:
		if (rt_lpm_set_retimer_FW_mode(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_set_retimer_update_cmd_wait:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if ((s->fbit.cmd_sts == rt_i2c_command_finish_success)) 		// success
			{
				pPPM.u8finistate_step++;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)   // Error
			{
				SET_MASK(RetimerFWUpdateStatus, TBT_updateCmdFail);
				return lpm_oem_func_fail;
			}
		}

		break;

	case rt_pd_set_retimer_update_cmd_done:
		//asPDDataS[portnum_on_vendor_pd].bdbg1= 0xa4;
		SET_MASK(RetimerFWUpdateStatus, TBT_updateCmdDone);

		if (IS_MASK_SET(RetimerFWUpdateStatus, TBT_UpdateStart)) // to amend timing by PD vendor's request.
		{
			SET_MASK(RetimerFWUpdateStatus, TBT_updateBBR_Sta);
		}
		else
		{
			CLEAR_MASK(RetimerFWUpdateStatus, TBT_updateBBR_Sta);
		}

		return lpm_oem_func_finish;
		break;
	}

	return lpm_oem_func_notfinish;
}
#endif
static UINT8 rt_lpm_set_sys_pwr_state(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_set_sys_pwr_state_s *s = (rt_lpm_set_sys_pwr_state_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x03;
	s->sub_cmd = 0x2B;
	s->port_num = 0;
	/*
	 * 0x1: S0
	 * 0x2: S3
	 * 0x3: S5
	 * 0x4: S4
	 * 0x5: S0i3 (v3.3.26)
	 */

	if (SystemIsS4 || SystemIsS5)
	{
		s->data8 = 3;	/* Set sys pwr state as S5 */
	}
	else if (SystemIsS3)
	{
		s->data8 = 2;	/* Set sys pwr state as S3 */
	}
	else
	{
		s->data8 = 1;	/* Set sys pwr state as S0 */
	}

	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,5,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

static UINT8 rt_PD_Set_SYS_PWR_STATE(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_set_pwr_state_cmd:
		if (rt_lpm_set_sys_pwr_state(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_set_pwr_state_cmd_wait:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if ((s->fbit.cmd_sts == rt_i2c_command_finish_success))
			{
				pPPM.u8finistate_step++;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				return lpm_oem_func_fail;
			}
		}

		break;

	case rt_pd_set_pwr_state_cmd_done:
		//asPDDataS[portnum_on_vendor_pd].bdbg1= 0xa4;
		return lpm_oem_func_finish;
		break;
	}

	return lpm_oem_func_notfinish;
}

static UINT8 rt_lpm_init_pd_ams(UINT8 portnum_on_vendor_pd,UINT8 PD_AMS)
{
	rt_lpm_init_pd_ams_s *s = (rt_lpm_init_pd_ams_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x03;
	s->sub_cmd = 0x20;
	s->port_num = 0;
	s->pd_cmd = PD_AMS;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,5,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

static UINT8 rt_PD_SetPrSwap(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_set_pr_swap_init:
		if (rt_lpm_init_pd_ams(portnum_on_vendor_pd, 0x01))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_set_pr_swap_wait_ping_suscess:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				return lpm_oem_func_finish;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				return lpm_oem_func_finish;
				//return lpm_oem_func_fail;
			}
		}

		break;
	}

	return lpm_oem_func_notfinish;
}

static UINT8 rt_lpm_set_alert(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_set_alert_s *s = (rt_lpm_set_alert_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x06;
	s->sub_cmd = 0x35;
	s->port_num = 0;
	s->ADO[3] = 0x06;
	s->ADO[2] = 0x41;
	s->ADO[1] = 0x2C;
	s->ADO[0] = 0x07;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,8,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/*
	MOD_ID	|	INTEL Dual Port Design (RTS5458P)
	 0x01	|	DPMF w/o MUX
	 0x02	|	DPMF w/ MUX (PS8818)
	 0x03	|	TBT w/ dual retimer
	 0x04	|	TBT w/ discrete TBT controller (Barlow Ridge)
	 0x05	|	Port 1 : TBT w/ single retimer
			|	Port 2 : DPMF w/o Mux
	 0x06	|	NA
	 0x07	|	NA
	 0x08	|	NA
	 0x09	|	Port 1 : DPMF w/o Mux
	 		|	Port 2 : TBT w/ single retimer
	 0x0A	|	NA
	 0x0B	|	NA
	 0x0C	|	Port 1 : TBT w/ single retimer
	 		|	Port 2 : DPMF w/ Re-driver
	 0x0D	|	Port 1 : DPMF w/ Re-driver
	 		|	Port 2 : DPMF w/0 Re-driver
-------------------------------------------------------------------
 INTEL_PLAT	|	INTEL Dual Port Design (RTS5458P)
	 0x00	|	LNL
	 0x01	|	ARL/MTL
	 0x02	|	RPL/ADL
-------------------------------------------------------------------
RedriverType|	INTEL Dual Port Design (RTS5458P)
	 0x00	|	No re-driver
	 0x01	|	TUSB1044RNQR
	 0x02	|	PS8818


*/
#ifdef RTK_Unify_Mod_ID
static UINT8 rt_lpm_set_mod_id(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_set_mod_id_s *s = (rt_lpm_set_mod_id_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x05;
	s->sub_cmd = 0x38;
	s->port_num = 0;
	s->mod_id = Prj_Unify_mod_id;	// mod id depends on prj pd conncet device.
	s->intel_palt = Prj_Unify_Palt;
	s->redriver_type = Prj_Redriver_Type;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,7,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

static UINT8 rt_lpm_get_mod_id(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_get_mod_id_s *s = (rt_lpm_get_mod_id_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x02;
	s->sub_cmd = 0xB9;
	s->port_num = 0;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,4,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

/*
	AUXMUX AUTo	|	(RTS5458P)
		0x00	|	Auto Flip AUXMUX
		0x01	|	Bypass Signal 		(PD default set).
*/

static UINT8 rt_lpm_set_auxmux_suto(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_set_auxmux_auto_s *s = (rt_lpm_set_auxmux_auto_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x03;
	s->sub_cmd = 0x39;
	s->port_num = 0;

	if (portnum_on_vendor_pd == PD_Port1)
	{
		s->auxmux = Prj_Auxmux_Auto_Port1;		// Port_1
	}
	else	//(portnum_on_vendor_pd == PD_Port2)
	{
		s->auxmux = Prj_Auxmux_Auto_Port2;		// Port_2
	}

	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,5,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}

static UINT8 rt_PD_SetModId(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_set_mod_id_init:
		if (rt_lpm_set_mod_id(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_set_mod_id_wait_ping_suscess:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				SET_MASK(asPDDataS[portnum_in_total_pd].FlowVar[2], rtGet_Mod_ID);
				//RamDebug(0xCC);
				return lpm_oem_func_finish;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				return lpm_oem_func_fail;
			}
		}

		break;
	}

	return lpm_oem_func_notfinish;
}

/*
 *	This command is used to Get mod id, if return error, means can’t support mod id config by smbus command.
 */
static UINT8 rt_PD_GetModId(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_get_mod_id_cmd:
		if (rt_lpm_get_mod_id(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_get_mod_id_wait_ping_success:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			//if ((PD_I2C_Read_Buffer[0] & 0x03) == rt_i2c_command_finish_success)
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				pPPM.u8finistate_step++;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				return lpm_oem_func_fail;
			}
		}

		break;

	case rt_pd_get_mod_id_done:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			//rt_check_mod_id(portnum_in_total_pd);
			SET_MASK(asPDDataS[PD_Port1].FlowVar[2], rtSet_AuxMux_Auto);
#if (PD_PortAll >= 2)
			SET_MASK(asPDDataS[PD_Port2].FlowVar[2], rtSet_AuxMux_Auto);
#endif
			return lpm_oem_func_finish;
		}

		break;
	}

	return lpm_oem_func_notfinish;
}

static UINT8 rt_PD_SetAuxmuxAuto(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_set_auxmux_auto_init:
		if (rt_lpm_set_auxmux_suto(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_set_auxmux_auto_wait_ping_suscess:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				RamDebug(0xCD);
				return lpm_oem_func_finish;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				CLEAR_MASK(asPDDataS[PD_Port1].FlowVar[2], rtSet_AuxMux_Auto);
#if (PD_PortAll >= 2)
				CLEAR_MASK(asPDDataS[PD_Port2].FlowVar[2], rtSet_AuxMux_Auto);
#endif
				SET_MASK(u8PD_ErrStatus, AuxMux_Auto_Error);
				return lpm_oem_func_fail;
			}
		}

		break;
	}

	return lpm_oem_func_notfinish;
}
#endif // (ifdef RTK_Unify_Mod_ID)

/*
 * PD Reset Cmd : 0x08/0x00
 */
#if 1
static UINT8 rt_lpm_set_pd_reset(UINT8 portnum_on_vendor_pd)
{
	rt_pd_set_pd_reset_s *s = (rt_pd_set_pd_reset_s *)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x03;
	s->sub_cmd = 0x00;
	s->port_num = 0;
	s->sw_reset = 0x01;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,5,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}
#endif

static UINT8 rt_PD_SetPdReset(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_set_pd_reset_init:
		if (rt_lpm_set_pd_reset(portnum_on_vendor_pd))
			//if (i2c_rt_lpm_con_reset(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_set_pd_reset_wait_ping_suscess:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				asPDDataS[portnum_on_vendor_pd].Status3 = 0;
				asPDDataS[portnum_on_vendor_pd].PwrSwitch = 0;
				realtek_Oem_Pd_Init();
				return lpm_oem_func_finish;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				CLEAR_MASK(asPDDataS[portnum_on_vendor_pd].FlowVar[2], rtSet_Pd_Reset);
				return lpm_oem_func_fail;
			}
		}

		break;
	}

	return lpm_oem_func_notfinish;
}

/*
 * GET_POWER_SWITCH_STATE : 0x08/0x2/0xB8
 */
/*
 * FORCE_SET_POWER_SWITCH :
 * This command is used to get power switch state from FORCE_SET_POWER_SWITCH state.
 * command [0] = 0x08
 * command [1] = 0x02 (write data length)
 * data [0] = 0xB8 (sub command)
 * data [1] = 0x00 (port number)
 */
static UINT8 i2c_rt_lpm_get_port_power(UINT8 portnum_on_vendor_pd)
{
	rt_lpm_get_power_switch_state_s *s = (rt_lpm_get_power_switch_state_s*)(PD_I2C_Write_Buffer);
	s->cmd = 0x08;
	s->wr_data_len = 0x02;
	s->sub_cmd = 0xB8;
	s->port_num = 0;
	return I2CCompatibleWrite2Read(asRtkPDConfigS[portnum_on_vendor_pd].channel
								   ,asRtkPDConfigS[portnum_on_vendor_pd].pd_addr
								   ,4,PD_I2C_Write_Buffer,0,PD_I2C_Read_Buffer);
}


static UINT8 rt_PD_GetPwrState(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);
	RTKPD_RamDebug(0x14);
	RTKPD_RamDebug(pPPM.u8finistate_step);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_get_port_power:
		if (i2c_rt_lpm_get_port_power(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_get_port_power_wait_ping_suscess:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				pPPM.u8finistate_step++;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				CLEAR_MASK(asPDDataS[portnum_on_vendor_pd].PwrSwitch, PD_PwrStatusConfirm);
				return lpm_oem_func_fail;
			}
		}

		break;

	case rt_pd_get_port_power_done:
		if (i2c_rt_lpm_ext_get_MESSAGEOUT(portnum_on_vendor_pd))
		{
			CLEAR_MASK(asPDDataS[portnum_on_vendor_pd].PwrSwitch, PD_GetPwrStatusWait);
			SET_MASK(asPDDataS[portnum_on_vendor_pd].PwrSwitch, PD_PwrStatusConfirm);

			/********************************
			BIT0~BIT1 	VBSIN_EN
						2��b00: VBSIN_EN off
						2��b01: VBSIN_EN Diode
						2��b11: VBSIN_EN On
			BIT2~BIT5 	TBD
			BIT7 		Dead Battery Status
						1: Power On from Dead Battery
						0: Not Power On from Dead Battery
			********************************/
			//u8learn_mode_DEBUG3 = PD_I2C_Read_Buffer[0];

			if ((PD_I2C_Read_Buffer[0]&0x80)||((PD_I2C_Read_Buffer[0]&0x03)==0x03))
			{
				SET_MASK(asPDDataS[portnum_on_vendor_pd].PwrSwitch, PD_PwrEnable);
				//enable
			}
			else //if((PD_I2C_Read_Buffer[0]&0x03)==0x00)
			{
				//disable
				CLEAR_MASK(asPDDataS[portnum_on_vendor_pd].PwrSwitch, PD_PwrEnable);
				CLEAR_MASK(asPDDataS[portnum_on_vendor_pd].Status3, PdPortEnableDone|Pd_PortEnable);
			}

			//rt_check_mod_id(portnum_in_total_pd);
			return lpm_oem_func_finish;
		}

		break;
	}

	return lpm_oem_func_notfinish;
}


static UINT8 rt_PD_SetAlert(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_pd_set_alert_init:
		if (rt_lpm_set_alert(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_pd_set_alert_wait_ping_suscess:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				return lpm_oem_func_finish;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
#if 0 // Charles amend
				return lpm_oem_func_notfinish;
#else
				return lpm_oem_func_finish; // Backward compatible if PD FW has not supported.
#endif
				//return lpm_oem_func_fail;
			}
		}

		break;
	}

	return lpm_oem_func_notfinish;
}

#if 0	//(Support_VOL_P2P_MODE)
UINT8 rt_PD_send_vdm_p2p_status(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_oem_lpm_send_vdm_p2p_status_init:
		if (i2c_rt_lpm_ext_send_vdm_p2p_status_vdm(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_oem_lpm_send_vdm_p2p_status_wait_ping_suscess:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				return lpm_oem_func_finish;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				return lpm_oem_func_fail;
			}
		}

		break;
	}

	return lpm_oem_func_notfinish;
}

/*
UINT8 rt_PD_send_vdm_sink_ctl(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	switch (pPPM.u8finistate_step)
	{
	case rt_oem_lpm_send_vdm_sink_ctl_vdm_init:
		if (i2c_rt_lpm_ext_send_vdm_sink_ctl_vdm(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_oem_lpm_send_vdm_sink_ctl_vdm_wait_ping_suscess:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if ((PD_I2C_Read_Buffer[0]&0x03) == rt_i2c_command_finish_success)
			{
				return lpm_oem_func_finish;
			}
			else if ((PD_I2C_Read_Buffer[0]&0x03) == rt_i2c_command_finish_error)
			{
				pPPM.u8finistate_step = rt_oem_lpm_send_vdm_sink_ctl_vdm_init;
			}
		}

		break;
	}

	return lpm_oem_func_notfinish;
}
*/

UINT8 rt_PD_send_vdm_sink_ctl(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_oem_lpm_send_vdm_sink_ctl_vdm_init:
		if (i2c_rt_lpm_ext_send_vdm_sink_ctl_vdm(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_oem_lpm_send_vdm_sink_ctl_vdm_wait_ping_suscess:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				return lpm_oem_func_finish;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				return lpm_oem_func_fail;
			}
		}

		break;
	}

	return lpm_oem_func_notfinish;
}

UINT8 rt_PD_sink_ctl(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_oem_PD_sink_ctl_init:
		if (i2c_rt_Sink_Ctrl(portnum_on_vendor_pd))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_oem_PD_sink_ctl_wait_ping_suscess:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				return lpm_oem_func_finish;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				return lpm_oem_func_fail;
			}
		}

		break;
	}

	return lpm_oem_func_notfinish;
}

/**
 * @brief Handles the Power Role Swap (PR_SWAP) process for a specified PD port.
 *
 * This function manages the state machine for initiating and monitoring a Power Role Swap
 * operation on a given USB Power Delivery (PD) port. It interacts with the I2C interface to
 * start the PR_SWAP process and checks the status of the operation.
 *
 * @param portnum_on_vendor_pd The PD port number as recognized by the vendor-specific implementation.
 * @param portnum_in_total_pd  The total number of PD ports in the system.
 *
 * @return UINT8
 *         - lpm_oem_func_finish: PR_SWAP operation completed successfully.
 *         - lpm_oem_func_fail:   PR_SWAP operation failed.
 *         - lpm_oem_func_notfinish: PR_SWAP operation is still in progress.
 */
UINT8 rt_PD_PR_SWAP(UINT8 portnum_on_vendor_pd,UINT8 portnum_in_total_pd)
{
	rt_ping_s *s = (rt_ping_s*)(PD_I2C_Read_Buffer);

	switch (pPPM.u8finistate_step)
	{
	case rt_oem_PD_PR_SWAP_init:
		if (i2c_rt_INIT_PD_AMS(portnum_on_vendor_pd,rt_pd_ams_PR_SWAP))
		{
			pPPM.u8finistate_step++;
		}

		break;

	case rt_oem_PD_PR_SWAP_wait_ping_suscess:
		if (i2c_rt_get_ping_status(portnum_on_vendor_pd))
		{
			if (s->fbit.cmd_sts == rt_i2c_command_finish_success)
			{
				return lpm_oem_func_finish;
			}
			else if (s->fbit.cmd_sts == rt_i2c_command_finish_error)
			{
				return lpm_oem_func_fail;
			}
		}

		break;
	}

	return lpm_oem_func_notfinish;
}

#endif /* (Support_VOL_P2P_MODE) */

/*
 * The sequence of priority must be the same with
 */
const sel_pd_oem_func select_pd_oem_func[] =
{
	{ RT_PD_PORT0_ACCESS_PORTNUM,(FUNCT_PTR_B_BS *) &realtek_pd_oem_driver},
#if (PD_PortAll>1)
	{ RT_PD_PORT1_ACCESS_PORTNUM,(FUNCT_PTR_B_BS *) &realtek_pd_oem_driver},
#endif
};

/**
 * @brief Handles the delay for SVID (Standard or Structured Vendor ID) operations on all PD ports.
 *
 * This function iterates through all PD ports and checks if there is a pending delay for obtaining the SVID.
 * If a delay is present, it decrements the delay counter. When the delay reaches zero and the SVID has not yet been obtained,
 * it sets the appropriate flag to trigger the SVID retrieval operation.
 *
 * The function operates on the global array `asPDDataS`, with each element representing a PD port's state.
 *
 * - Decrements the `get_svid_dly` delay counter for each port if it is non-zero.
 * - When the delay counter reaches zero and the SVID is not set, it sets the `rtGet_VDO` mask in the port's `FlowVar[0]`.
 *
 * @note Assumes `PD_PortAll` defines the total number of PD ports and that `asPDDataS` is properly initialized.
 */
void rt_Oem_Pd_OpCmddelayT10ms(void)
{
	UINT8 u8_pd_port;

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		if (asPDDataS[u8_pd_port].get_svid_dly)
		{
			asPDDataS[u8_pd_port].get_svid_dly--;

			if ((!asPDDataS[u8_pd_port].get_svid_dly) && (!asPDDataS[u8_pd_port].SVID))
			{
				SET_MASK(asPDDataS[u8_pd_port].FlowVar[0], rtGet_VDO);  //get svid
			}
		}
	}
}

/**
 * @brief Controls the power state of a USB PD port based on system and port status.
 *
 * This function manages the power control logic for a specified USB Power Delivery (PD) port.
 * It checks the current power role, contract status, and system USB mode to determine whether
 * to enable or disable the port's sink role and update related configuration flags.
 *
 * @param portNum The index of the PD port to control.
 *
 * Logic Overview:
 * - If the port is in sink role and has an active PD contract with non-zero voltage and current,
 *   it sets an internal flag (`ada`).
 * - If the system USB mode is OFF and the port is not in an active contract:
 *   - If the device is allowed to act as a sink (based on charger type and battery status),
 *     it sets the port sink role and updates the corresponding flow variable.
 * - If the system USB mode is ON and the port sink role is set:
 *   - It clears the port sink role and updates the corresponding flow variable.
 *
 * Conditional compilation is used to handle differences between charger types (TYPEC_PD_CHARGER).
 */
void Oem_Pd_usb_port_power_ctrl(UINT8 portNum)
{
	UINT8 ada = 0;

	if (IS_MASK_CLEAR(asPDDataS[portNum].Status1, PdCurPowrRole) && IS_MASK_SET(asPDDataS[portNum].Status1, PdCurContract))
	{
		if ((asPDDataS[portNum].ContractVolt != 0) && (asPDDataS[portNum].ContractCurrent != 0))
		{
			ada = 1;
		}
	}

	if (u8SYS_USB_MODE == USBMode_OFF)
	{
		if ((!ada))
		{
			//system has other power source
#if (TYPEC_PD_CHARGER)
			if (IS_MASK_SET(asPDDataS[portNum].Status1, PdCurPowrRole)) // Only allow device as sink to set port sink role to avoid PD hard reset
#else
			if (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_CLEAR(u8BAT1_STATUS, bat_destroy))
#endif
			{
				if (IS_MASK_CLEAR(u8RtkPD_Port_Cfg, (Rtk_Set_Port_Sink << portNum)))
				{
					SET_MASK(u8RtkPD_Port_Cfg, (Rtk_Set_Port_Sink << portNum));
#if (TYPEC_PD_CHARGER)
					SET_MASK(asPDDataS[portNum].FlowVar[0], rtSet_TPC_CSD_OpMode);
#else
					SET_MASK(asPDDataS[portNum].FlowVar[1], rtSet_Disconnector);
#endif
				}
			}
		}
	}
	else
	{
		if (IS_MASK_SET(u8RtkPD_Port_Cfg, (Rtk_Set_Port_Sink << portNum)))
		{
			CLEAR_MASK(u8RtkPD_Port_Cfg, (Rtk_Set_Port_Sink << portNum));
#if (TYPEC_PD_CHARGER)
			SET_MASK(asPDDataS[portNum].FlowVar[0], rtSet_TPC_CSD_OpMode);
#else
			SET_MASK(asPDDataS[portNum].FlowVar[1], rtSet_reconnector);
#endif
		}
	}
}

/**
 * @brief Handles the OEM PD operation command center logic.
 *
 * This function manages the processing of OEM PD (Power Delivery) commands for each PD port.
 * It checks for pending commands, handles command timeouts, and invokes the appropriate
 * command handler functions. The function also manages the state transitions and flow control
 * for PD command processing.
 *
 * Main operations:
 * - Increments the command timeout counter and checks if a timeout has occurred.
 *   If a timeout is detected, it clears the current command and advances the flow.
 * - Iterates through all PD ports, checking if the port is active and not stopped.
 * - For each port, checks if there are pending commands in the flow variable array.
 *   If a command is found, it sets up the command index and invokes the corresponding handler.
 * - Handles the result of the command handler:
 *   - On success, clears the command and advances the flow.
 *   - On failure, clears the command and advances the flow.
 *   - On interrupt break, sets the state to read LPM event and advances the flow.
 * - If no commands are pending for the current port, advances to the next port.
 * - When all ports are processed, sets the state to idle based on the notification mask.
 *
 * Special handling is included for quickly servicing PD events such as VDM (Vendor Defined Message)
 * retrieval, with conditional compilation for different service strategies.
 *
 * Note:
 * - The function relies on several global structures and macros, such as pPPM, asPDDataS,
 *   select_pd_oem_func, and various state and bit manipulation macros.
 * - Debug information is output via RTKPD_RamDebug at key points.
 */
void rt_Oem_Pd_OpCmdCenter(void)
{
	UINT8 i,j;
	UINT8 cnt,has_cmd;
	UINT8 cmdindex;
	UINT8 process_status;
	UINT8 portnum_in_total_pd = pPPM.do_oem_ctrl_port;
	pPPM.u32CmdTimeout++;

	//if (pPPM.u32CmdTimeout > 500) 	// wait_too_long
	if (pPPM.u32CmdTimeout > 2000)		// wait_too_long (Modify from 500ms to 2Sec) 20230111__NLJB_UCSI YB issue when connect "C to HDMI monitor" resuem from S4.
	{
		if (pPPM.u8finistateCmd)
		{
			cmdindex = pPPM.u8finistateCmd - 1;
			j = (cmdindex) / 8;
			i = (cmdindex) % 8;
			pPPM.u8finistateCmd = 0;
			pPPM.u32CmdTimeout = 0;
			pPPM.u8finistate_step = 0;

			if (cmdindex != 0)	//Set_INIT
			{
				CLEAR_MASK(asPDDataS[portnum_in_total_pd].FlowVar[j], BIT(i));
			}

			asPDDataS[portnum_in_total_pd].FlowVarIndex++;
			pPPM.do_oem_ctrl_port++;
		}
	}

	if (IS_MASK_CLEAR(asPDDataS[portnum_in_total_pd].Status0, PdStopService))
	{
		if (pPPM.do_oem_ctrl_port < sizeof(select_pd_oem_func)/sizeof(sel_pd_oem_func))
		{
			if (pPPM.u8finistateCmd == 0)
			{
#if (1) // For quickly service PD event for get vdm - 20250210
				has_cmd = 0;

				if (IS_MASK_SET(asPDDataS[portnum_in_total_pd].FlowVar[0], rtGet_VDM))
				{
					asPDDataS[portnum_in_total_pd].FlowVarIndex = 4;
					cmdindex = asPDDataS[portnum_in_total_pd].FlowVarIndex;
					pPPM.u8finistateCmd = asPDDataS[portnum_in_total_pd].FlowVarIndex + 1;
					cnt = (PD_FLOWSIZE * 8);
				}
				else
				{
					for (i = 0 ; i < PD_FLOWSIZE ; i++)
					{
						if (asPDDataS[portnum_in_total_pd].FlowVar[i])
						{
							has_cmd = 1;
							break;
						}
					}

					cnt = 0;
				}

				while (has_cmd && (cnt<(PD_FLOWSIZE * 8)))
				{
					if (asPDDataS[portnum_in_total_pd].FlowVarIndex >= PD_FLOWSIZE * 8)
					{
						asPDDataS[portnum_in_total_pd].FlowVarIndex = 0;
					}

					cmdindex = asPDDataS[portnum_in_total_pd].FlowVarIndex;
					j = cmdindex / 8;
					i = (cmdindex % 8);

					if (IS_MASK_SET(asPDDataS[portnum_in_total_pd].FlowVar[j], BIT(i)))
					{
						pPPM.u8finistateCmd = asPDDataS[portnum_in_total_pd].FlowVarIndex + 1;
						RTKPD_RamDebug(0xD1);
						RTKPD_RamDebug(pPPM.u8finistateCmd);
						break;
					}

					asPDDataS[portnum_in_total_pd].FlowVarIndex++;
					cnt++;
				}

#else	// (1)

				if (asPDDataS[portnum_in_total_pd].FlowVarIndex >= PD_FLOWSIZE * 8)
				{
					asPDDataS[portnum_in_total_pd].FlowVarIndex = 0;
				}

				cmdindex = asPDDataS[portnum_in_total_pd].FlowVarIndex;
				j = cmdindex / 8;

				for (i = (cmdindex % 8); i < 8; i++)
				{
					if (IS_MASK_SET(asPDDataS[portnum_in_total_pd].FlowVar[j], BIT(i)))
					{
						pPPM.u8finistateCmd = asPDDataS[portnum_in_total_pd].FlowVarIndex + 1;
						RTKPD_RamDebug(0xD1);
						RTKPD_RamDebug(pPPM.u8finistateCmd);
						break;
					}

					asPDDataS[portnum_in_total_pd].FlowVarIndex++;
				}

#endif	// (1)
			}

			if (pPPM.u8finistateCmd)
			{
				cmdindex = pPPM.u8finistateCmd - 1;
				process_status = select_pd_oem_func[portnum_in_total_pd].driver[cmdindex](select_pd_oem_func[portnum_in_total_pd].portnum_on_vendor_pd, portnum_in_total_pd);

				if (process_status == lpm_oem_func_finish)
				{
					RTKPD_RamDebug(0xD2);
					RTKPD_RamDebug(pPPM.u8finistateCmd);
					j = (cmdindex) / 8;
					i = (cmdindex) % 8;
					pPPM.u8finistateCmd = 0;
					pPPM.u32CmdTimeout = 0;
					pPPM.u8finistate_step = 0;
					CLEAR_MASK(asPDDataS[portnum_in_total_pd].FlowVar[j], BIT(i));
					asPDDataS[portnum_in_total_pd].FlowVarIndex++;
					pPPM.do_oem_ctrl_port++;
				}
				else if (process_status == lpm_oem_func_fail)
				{
					RTKPD_RamDebug(0xD3);
					RTKPD_RamDebug(pPPM.u8finistateCmd);
					pPPM.u8finistate_step = 0;
					pPPM.u8finistateCmd = 0;
					pPPM.u32CmdTimeout = 0;
					pPPM.u8finistate_step = 0;
					asPDDataS[portnum_in_total_pd].FlowVarIndex++;
					pPPM.do_oem_ctrl_port++;
				}
				else if (process_status == lpm_oem_func_int_break)
				{
					rtPPM_SET_STATE(PPM_READ_LPM_EVENT);
					asPDDataS[portnum_in_total_pd].FlowVarIndex++;
				}
			}
			else
			{
				pPPM.do_oem_ctrl_port++;
			}
		}
		else
		{
			pPPM.do_oem_ctrl_port = 0;

			if (pPPM.u16NotifyMask)
			{
				rtPPM_SET_STATE(PPM_IDLE_1);
			}
			else
			{
				rtPPM_SET_STATE(PPM_IDLE_0);
			}
		}
	}
	else
	{
		;
	}
}

static void rt_PD_Init_Var(UINT8 PortN,UINT8 all)
{
	if (all)
	{
		asPDDataS[PortN].Status0 = 0x00;
		//asPDDataS[PortN].PwrStat= 0x00;
		//asPDDataS[PortN].PwrSwitch = 0x00;
	}

#ifdef SUP_WA_LEARN_MODE

	if (IS_MASK_SET(asPDDataS[PortN].Status3, Pd_PortEnable))
	{
		u8learn_mode_status = 0;
		u8learn_mode_cnt=0;
	}

#endif //(SUP_WA_LEARN_MODE)
#ifdef SUP_WA_LEARN_MODE_2

	if (IS_MASK_SET(asPDDataS[PortN].PwrSwitch, PD_PwrEnable) || (!Read_ACIN()))
	{
		SET_CHARGER_LEARNING();
		u8learn_mode_cnt=0;
	}

#endif	// SUP_WA_LEARN_MODE_2
	CLEAR_MASK(asPDDataS[PortN].Status0, PdUSBInit_OK);
	asPDDataS[PortN].Status3 = 0x00;
	asPDDataS[PortN].Status1 = 0x00;
	asPDDataS[PortN].Status2 = 0x00;
	CLEAR_MASK(u8PD_Source_Port, (source_pd_port1 << PortN));
	asPDDataS[PortN].PwrStat= 0x00;
	asPDDataS[PortN].PwrSwitch = 0x00;
	asPDDataS[PortN].ContractCurrent_Hi= 0x00;
	asPDDataS[PortN].ContractCurrent_Lo= 0x00;
	asPDDataS[PortN].ContractVolt_Hi = 0x00;
	asPDDataS[PortN].ContractVolt_Lo = 0x00;
	asPDDataS[PortN].ContractWatt_Hi = 0x00;
	asPDDataS[PortN].ContractWatt_Lo = 0x00;
	asPDDataS[PortN].SVID = 0x00;
	asPDDataS[PortN].ContractVolt = 0x00;
	asPDDataS[PortN].ContractCurrent = 0x00;
	asPDDataS[PortN].ContractWatt = 0x00;
	asPDDataS[PortN].get_svid_dly = 0;
	asPDDataS[PortN].SVIDMsgID = 0;
	asPDDataS[PortN].PD_DP_Status = 0;
	asPDDataS[PortN].BC12Current = 0;
#if (HP_ALT_MODE_SUPPORT)
	UsbcHpAltSetModeExit(PortN);
#endif
	PD_FAStatus[PortN] = 0;
#ifdef Support_PD_UPCtrl
	CLEAR_MASK(asPDDataS[PortN].UnConsPWRStatus,ext_power_snk_enable+ext_power_set2+ext_power_enable);
#endif
}

#if (TYPEC_PD_CHARGER)
/*
 * Get PD power status (VBSIN status)
 */
UINT8 RtkPDGetPowerPath(UINT8 Port_Num)
{
	UINT8 u8_vbin_status = 0x00;

	if (Port_Num >= PD_PortAll)	{ return FALSE; }

#if (TYPEC_PD_PORT_POWER_CONTROL)

	if (Port_Num == PD_Port1)
	{
		if (IS_EC_P1_ON())
		{
			u8_vbin_status = 3;
		}
	}
	else
	{
		if (IS_EC_P2_ON())
		{
			u8_vbin_status = 3;
		}
	}

#else

	if (IS_MASK_CLEAR(asPDDataS[Port_Num].PwrSwitch, PD_PwrConfirm))
	{
		if (IS_MASK_SET(asPDDataS[Port_Num].Status1, PdPortConnect)
				&& IS_MASK_CLEAR(asPDDataS[Port_Num].Status1, PdCurPowrRole))
		{
			u8_vbin_status = 3;
		}
		else
		{
			u8_vbin_status = 0;
		}
	}

	if (IS_MASK_SET(asPDDataS[Port_Num].PwrSwitch, PD_PwrEnable))
	{
		u8_vbin_status = 3;
	}

#endif

	if (u8_vbin_status == 3)
	{
		SET_MASK(asPDDataS[Port_Num].Status3, PdPortEnableDone);
	}
	else
	{
		CLEAR_MASK(asPDDataS[Port_Num].Status3, PdPortEnableDone);
	}

	return TRUE;
}

/**
 * @brief Disables power for the specified PD port.
 *
 * This function attempts to disable power for the given PD port number.
 * It handles different configurations based on compile-time macros such as
 * SUP_WA_LEARN_MODE, SUP_WA_LEARN_MODE_2, and TYPEC_PD_PORT_POWER_CONTROL.
 * The function updates internal state and control registers as needed.
 *
 * @param Port_Num The PD port number to disable power for.
 *                Must be less than PD_PortAll.
 *
 * @return TRUE if the power disable operation is successful or already disabled,
 *         FALSE if the operation could not be completed at this time or if the port number is invalid.
 */
UINT8 RtkPDSetPowerDisable(UINT8 Port_Num)
{
	if (Port_Num >= PD_PortAll)	{ return FALSE; }

#ifdef SUP_WA_LEARN_MODE
	u8learn_mode_status = 0;
	u8learn_mode_cnt=0;
#endif //(SUP_WA_LEARN_MODE)
#ifdef SUP_WA_LEARN_MODE_2
	u8learn_mode_cnt=0;
#endif //(SUP_WA_LEARN_MODE)
#if (TYPEC_PD_PORT_POWER_CONTROL)

	if (Port_Num == PD_Port1)
	{
		SET_EC_P1_DISABLE();
	}
	else
	{
		SET_EC_P2_DISABLE();
	}

	return TRUE;
#else

	if (IS_MASK_SET(asPDDataS[Port_Num].PwrSwitch, PD_WaitPwrChg))
	{
		return FALSE;
	}

	if (IS_MASK_SET(asPDDataS[Port_Num].PwrSwitch, PD_PwrConfirm))
	{
		if (IS_MASK_SET(asPDDataS[Port_Num].PwrSwitch, PD_PwrEnable))
		{
			SET_MASK(asPDDataS[Port_Num].PwrSwitch, PD_WaitPwrChg);
			CLEAR_MASK(asPDDataS[Port_Num].PwrSwitch, PD_SetEnable);
			SET_MASK(asPDDataS[Port_Num].FlowVar[0], rtSet_PORT_PWR);
			return FALSE;
		}
		else
		{
			return TRUE;
		}
	}

	SET_MASK(asPDDataS[Port_Num].FlowVar[0], rtSet_PORT_PWR);
	SET_MASK(asPDDataS[Port_Num].PwrSwitch, PD_WaitPwrChg);
	CLEAR_MASK(asPDDataS[Port_Num].PwrSwitch, PD_SetEnable);
	return FALSE;
#endif
}

/**
 * @brief Enables power for the specified PD port, handling various learning and power control modes.
 *
 * This function attempts to enable power on the given PD port, taking into account different
 * hardware and firmware workarounds such as learning mode, learning mode 2, and port power control.
 * The function manages state transitions, checks for ongoing operations, and sets or clears
 * appropriate status flags and masks.
 *
 * @param Port_Num The PD port number to enable power for. Must be less than PD_PortAll.
 * @return TRUE if power is enabled or the operation is successful, FALSE otherwise.
 *
 * @note
 * - The function is conditionally compiled based on macros such as SUP_WA_LEARN_MODE_2,
 *   SUP_WA_LEARN_MODE, and TYPEC_PD_PORT_POWER_CONTROL.
 * - Handles charger learning state and related counters/status.
 * - Manages power enable/disable requests and waits for confirmation/status.
 * - May interact with external hooks or hardware-specific enable functions.
 * - Uses various macros and bitmask operations to manipulate port and charger states.
 */
UINT8 RtkPDSetPowerEnable(UINT8 Port_Num)
{
	if (Port_Num >= PD_PortAll)	{ return FALSE; }

#ifdef SUP_WA_LEARN_MODE_2

	if (!is_charger_learning())
	{
		if (IS_MASK_SET(asPDDataS[Port_Num].PwrSwitch, PD_GetPwrStatusWait))
		{
			return FALSE;
		}

		if (IS_MASK_SET(asPDDataS[Port_Num].PwrSwitch, PD_PwrStatusConfirm))
		{
			if (IS_MASK_SET(asPDDataS[Port_Num].PwrSwitch, PD_PwrEnable))
			{
				//already enable
				u8learn_mode2_cnt = 0;
				SET_MASK(asPDDataS[Port_Num].PwrSwitch, PD_SetEnable);
				return TRUE;
			}
		}
		else
		{
			SET_MASK(asPDDataS[Port_Num].FlowVar[2], rtGet_PORT_PWR);
			SET_MASK(asPDDataS[Port_Num].PwrSwitch, PD_GetPwrStatusWait);
			return FALSE;
		}

		if (!is_charger_learning())
		{
			u8learn_mode2_cnt = 10;
			SET_CHARGER_LEARNING();
		}

		return FALSE;
	}

#endif // SUP_WA_LEARN_MODE_2
#ifdef SUP_WA_LEARN_MODE

	if (!is_charger_learning())
	{
		if (IS_MASK_SET(asPDDataS[Port_Num].PwrSwitch, PD_GetPwrStatusWait))
		{
			return FALSE;
		}

		if (IS_MASK_SET(asPDDataS[Port_Num].PwrSwitch, PD_PwrStatusConfirm))
		{
#if 1 // 0 : Force learn to open

			if (IS_MASK_SET(asPDDataS[Port_Num].PwrSwitch, PD_PwrEnable))
			{
#ifdef SUP_WA_LEARN_DEBUG
				u8learn_mode_DEBUG2 = 0xa3;
#endif // SUP_WA_LEARN_DEBUG
				//already enable
#if 1 // always send 0x21

				if (IS_MASK_CLEAR(u8learn_mode_status, pd_chger_set_force_cmd))
				{
					CLEAR_MASK(asPDDataS[Port_Num].PwrSwitch, PD_PwrEnable);
					SET_MASK(u8learn_mode_status, pd_chger_set_learn_done);
					SET_MASK(u8learn_mode_status, pd_chger_set_force_cmd);
				}

#else
				SET_MASK(asPDDataS[Port_Num].PwrSwitch, PD_SetEnable);
				return TRUE;
#endif
			}
			else
#endif
			{
				if (IS_MASK_CLEAR(u8learn_mode_status, pd_chger_set_learn))
				{
#ifdef SUP_WA_LEARN_DEBUG
					u8learn_mode_DEBUG2 = 0xa1;
#endif //SUP_WA_LEARN_DEBUG
					u8learn_mode_status = 0;
					SET_MASK(u8learn_mode_status, pd_chger_set_learn);
					SET_MASK(u8learn_mode_status, pd_chger_start_learn_cnt);
					u8learn_mode_cnt=0;
					EnableConfigSmartCharger();
				}

				return FALSE;
			}
		}
		else
		{
#ifdef SUP_WA_LEARN_DEBUG
			u8learn_mode_DEBUG2 = 0xa2;
#endif //SUP_WA_LEARN_DEBUG
			SET_MASK(asPDDataS[Port_Num].FlowVar[2], rtGet_PORT_PWR);
			SET_MASK(asPDDataS[Port_Num].PwrSwitch, PD_GetPwrStatusWait);
			return FALSE;
		}
	}

	if (IS_MASK_CLEAR(u8learn_mode_status, pd_chger_set_learn_done))
	{
#ifdef SUP_WA_LEARN_DEBUG
		u8learn_mode_DEBUG2 = 0xa4;
#endif //SUP_WA_LEARN_DEBUG

		if (u8learn_mode_cnt < 40)
		{
			return FALSE;
		}
	}

#endif //SUP_WA_LEARN_MODE
#if (TYPEC_PD_PORT_POWER_CONTROL)

	if (Port_Num == PD_Port1)
	{
		SET_EC_P1_ENABLE();
	}
	else
	{
		SET_EC_P2_ENABLE();
	}

	return TRUE;
#else

	if (IS_MASK_SET(asPDDataS[Port_Num].PwrSwitch, PD_WaitPwrChg))
	{
		return FALSE;
	}

	if (IS_MASK_SET(asPDDataS[Port_Num].PwrSwitch, PD_PwrConfirm))
	{
#ifndef SUP_RTK_UCSI_MSG
		RtkChgPwrPath_Hook(Port_Num); // +EDWU20250207
#endif

		if (IS_MASK_CLEAR(asPDDataS[Port_Num].PwrSwitch, PD_PwrEnable))
		{
			SET_MASK(asPDDataS[Port_Num].FlowVar[0], rtSet_PORT_PWR);
			SET_MASK(asPDDataS[Port_Num].PwrSwitch, PD_WaitPwrChg);
			SET_MASK(asPDDataS[Port_Num].PwrSwitch, PD_SetEnable);
			return FALSE;
		}
		else
		{
			return TRUE;
		}
	}

	SET_MASK(asPDDataS[Port_Num].FlowVar[0], rtSet_PORT_PWR);
	SET_MASK(asPDDataS[Port_Num].PwrSwitch, PD_WaitPwrChg);
	SET_MASK(asPDDataS[Port_Num].PwrSwitch, PD_SetEnable);
	return FALSE;
#endif
}


/**
 * @brief Checks and updates the PD (Power Delivery) and BC1.2 (Battery Charging) status for the specified port.
 *
 * This function evaluates the current status of the specified port to determine if it is connected,
 * operating as a sink (not a power source), and has an active power contract or BC1.2 current detection.
 * Based on the detection, it updates the BC12Current value and sets or clears the PD_Ada and PD_Enable
 * flags in the port's power status.
 *
 * @param Port The index of the port to check and update.
 *
 * Status checks performed:
 * - Port must be connected and not currently a power source.
 * - If a valid PD contract exists (non-zero voltage and current), or
 *   if BC1.2 current detection bits are set, the function sets the appropriate current value.
 * - Updates the power status flags to indicate if the port is powered by PD or BC1.2.
 */
static void rtkCheck_PD_BC12(UINT8 Port)
{
	UINT8 ada = 0;

	if (IS_MASK_SET(asPDDataS[Port].Status1, PdPortConnect)&&IS_MASK_CLEAR(asPDDataS[Port].Status1, PdCurPowrRole))
	{
		if (IS_MASK_CLEAR(asPDDataS[Port].Status1, PdCurPowrRole))
		{
			if (IS_MASK_SET(asPDDataS[Port].Status1, PdCurContract))
			{
				if ((asPDDataS[Port].ContractVolt != 0) && (asPDDataS[Port].ContractCurrent != 0))
				{
					ada = 1;
				}
			}
			else if (IS_MASK_SET(asPDDataS[Port].Status2,PdTypeCCurrent0))
			{
				if (IS_MASK_SET(asPDDataS[Port].Status2,PdTypeCCurrent1))
				{
					ada = 1;
					asPDDataS[Port].BC12Current = 300;
				}
				else
				{
					ada = 1;
					asPDDataS[Port].BC12Current = 90;
				}
			}
			else if (IS_MASK_SET(asPDDataS[Port].Status2,PdTypeCCurrent1))
			{
				ada = 1;
				asPDDataS[Port].BC12Current = 150;
			}
		}
	}

	if (ada == 1)
	{
		/* make sure power source is PD or BC 1.2 */
		SET_MASK(asPDDataS[Port].PwrStat, PD_Ada);
		SET_MASK(asPDDataS[Port].PwrStat, PD_Enable);
	}
	else
	{
		CLEAR_MASK(asPDDataS[Port].PwrStat, PD_Ada);
		CLEAR_MASK(asPDDataS[Port].PwrStat, PD_Enable);
	}
}



/**
 * @brief Checks and manages the status of a smart Power Delivery (PD) adapter for the specified port.
 *
 * This function evaluates the current PD adapter status and power contract for the given port.
 * It enables or disables power delivery based on the adapter's voltage, current, and wattage,
 * as well as the system's power state and required adapter wattage (e.g., 45W, 65W, 90W, 100W).
 * The function also sets the appropriate SVID message ID for WMI communication, depending on
 * the suitability of the connected adapter.
 *
 * Adapter wattage is calculated from the contract voltage and current if available, or falls back
 * to a default value and BC1.2 current otherwise. The function applies different thresholds and
 * requirements depending on compile-time configuration macros (e.g., RTK_VOLT_LIMIT, SUP_20W_PD_ADP).
 *
 * Power delivery is enabled or disabled by setting or clearing specific status bits, and the
 * function handles different system power states (S0, S3, S4, S5, DS5, and SYSTEM_S5_S0).
 *
 * @param Port The PD port index to check and manage.
 */
static void PD_Check_Smart_Ada(UINT8 Port)
{
	if (IS_MASK_SET(asPDDataS[Port].PwrStat, PD_Ada))
	{
		SET_MASK(asPDDataS[Port].PwrStat, PD_Enable);
		SET_MASK(asPDDataS[Port].Status3, Pd_PowerEnable);

		/*
		 * calculate PD1 adapter watt!!
		 */
		if (asPDDataS[Port].ContractVolt && asPDDataS[Port].ContractCurrent)
		{
			ECWTemp1 = asPDDataS[Port].ContractVolt;
			ECWTemp2 = asPDDataS[Port].ContractCurrent;
		}
		else
		{
			ECWTemp1 = 100;
			ECWTemp2 = asPDDataS[Port].BC12Current;
		}

		u32PDAdp_Volt = ECWTemp1;
		u32PDAdp_Curr = ECWTemp2;
		u32Adp_Watt = ((u32PDAdp_Volt * u32PDAdp_Curr)/1000);  /* the unit is 0.5W */
		/*
		 * check PD1 adapter message!!
		 */

		if (SystemIsS0)
		{
			switch (u8SUITABLE_ADAPTER_ID)
			{
			case (System_45W):
				//if ((bPD_Adapter_W >= (25*2)) || (PD1_SVID == HP_SVID))
#ifdef RTK_VOLT_LIMIT
				if ((u32PDAdp_Volt >= 300) && (u32Adp_Watt >= (25*2)))
#else
				if (u32Adp_Watt >= (25*2))
#endif
				{
#if 1
					(asPDDataS[Port].SVIDMsgID) = 0;		// ID for WMI
#else

					if (IS_MASK_CLEAR(asPDDataS[Port].PwrStat, PD_Hp))
					{
						(asPDDataS[Port].SVIDMsgID) = 10;		// ID for WMI
					}
					else
					{
						(asPDDataS[Port].SVIDMsgID) = 0;		// ID for WMI
					}

#endif
				}
				else
				{
#ifdef RTK_VOLT_LIMIT

					if ((u32PDAdp_Volt >= 300) && (u32Adp_Watt >= (6*2)))
#else
					if (u32Adp_Watt >= (6*2))
#endif
					{
						(asPDDataS[Port].SVIDMsgID) = 1;		// ID for WMI
					}
					else
					{
						if (u32Adp_Watt != 0)
						{
							(asPDDataS[Port].SVIDMsgID) = 7;	// ID for WMI
						}
					}

					CLEAR_MASK(asPDDataS[Port].PwrStat,PD_Enable);
					CLEAR_MASK(asPDDataS[Port].Status3,Pd_PowerEnable);
				}

				break;

			case (System_65W):
#ifdef RTK_VOLT_LIMIT
				if ((u32PDAdp_Volt >= 300) && (u32Adp_Watt >= (25*2)))
#else
				if (u32Adp_Watt >= (25*2))
#endif
				{
#if 1
					(asPDDataS[Port].SVIDMsgID) = 0;		// ID for WMI
#else

					if (IS_MASK_CLEAR(asPDDataS[Port].PwrStat, PD_Hp))
					{
						(asPDDataS[Port].SVIDMsgID) = 10;		// ID for WMI
					}
					else
					{
						(asPDDataS[Port].SVIDMsgID) = 0;		// ID for WMI
					}

#endif
				}
				else
				{
#ifdef RTK_VOLT_LIMIT

					if ((u32PDAdp_Volt >= 300) && (u32Adp_Watt >= (6*2)))
#else
					if (u32Adp_Watt >= (6*2))
#endif
					{
						(asPDDataS[Port].SVIDMsgID) = 1;		// ID for WMI
					}
					else
					{
						if (u32Adp_Watt != 0)
						{
							(asPDDataS[Port].SVIDMsgID) = 7;	// ID for WMI
						}
					}

					CLEAR_MASK(asPDDataS[Port].PwrStat,PD_Enable);
					CLEAR_MASK(asPDDataS[Port].Status3,Pd_PowerEnable);
				}

				break;

			case (System_90W):
			case (System_100W):
#ifdef RTK_VOLT_LIMIT
				if ((u32PDAdp_Volt >= 300) && (u32Adp_Watt >= (45*2)))
#else
#ifdef SUP_20W_PD_ADP
				if (u32Adp_Watt >= (20*2))
#else
				if (u32Adp_Watt >= (45*2))
#endif
#endif
				{
#if 1
					(asPDDataS[Port].SVIDMsgID) = 0;		// ID for WMI
#else

					if (IS_MASK_CLEAR(asPDDataS[Port].PwrStat, PD_Hp))
					{
						(asPDDataS[Port].SVIDMsgID) = 10;		// ID for WMI
					}
					else
					{
						(asPDDataS[Port].SVIDMsgID) = 0;		// ID for WMI
					}

#endif
				}
				else
				{
#ifdef RTK_VOLT_LIMIT

					if ((u32PDAdp_Volt >= 300) && (u32Adp_Watt >= (6*2)))
#else
					if (u32Adp_Watt >= (6*2))
#endif
					{
						(asPDDataS[Port].SVIDMsgID) = 1;		// ID for WMI
					}
					else
					{
						if (u32Adp_Watt != 0)
						{
							(asPDDataS[Port].SVIDMsgID) = 7;	// ID for WMI
						}
					}

					CLEAR_MASK(asPDDataS[Port].PwrStat,PD_Enable);
					CLEAR_MASK(asPDDataS[Port].Status3,Pd_PowerEnable);
				}

				break;

			default:
				break;
			}
		}
		else if (SystemIsS3 || SystemIsS4 || SystemIsS5 || SystemIsDS5 || (u8System_Pwr_State == SYSTEM_S5_S0))
		{
#ifdef RTK_VOLT_LIMIT

			if ((u32PDAdp_Volt >= 300) && (u32Adp_Watt >= (15*2)))
#else
			if (u32Adp_Watt >= (15*2))
#endif
			{
			}
			else
			{
				CLEAR_MASK(asPDDataS[Port].PwrStat,PD_Enable);
				CLEAR_MASK(asPDDataS[Port].Status3,Pd_PowerEnable);
			}
		}
	}
}

/**
 * @brief Checks and manages the power status of all PD (Power Delivery) ports.
 *
 * This function performs several tasks related to PD port power management:
 * 1. Iterates through all PD ports to check for service stop or I2C interrupt activity.
 * 2. Optionally checks for AC and battery input conditions (if SUPPORT_NOT_SW_PORT_POWER is defined).
 * 3. Resets the power status for each port and sets specific flags based on SVID.
 * 4. Calls functions to check BC1.2 and smart adapter status for each port.
 * 5. Determines which port is currently acting as the power source by comparing contract wattage and voltage.
 * 6. Updates system-wide power variables if the selected port's power parameters have changed.
 * 7. Handles PD message display logic, including SVID message ID management and event triggering.
 * 8. Clears or sets various status and flag bits as appropriate for each port.
 *
 * The function relies on several global variables and macros for status tracking, flag manipulation,
 * and hardware interaction. It is intended to be called periodically or in response to relevant events
 * to ensure correct PD port power management and system state synchronization.
 *
 * @note This function uses conditional compilation for features such as non-software port power support,
 *       HP PD message display, and learn mode workaround.
 */
static void Oem_Pd_CheckPortPwr(void)		// CHECK 2 PORT MESSAGE
{
	UINT8 u8_pd_port;
	UINT16 PortPowerWatt = 0;
	UINT16 PortPowerVolt = 0;
	UINT16 PortPowerCurrent = 0;
	UINT8 PortNum = 0;

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		if (IS_MASK_SET(asPDDataS[u8_pd_port].Status0, PdStopService))
		{
			return;
		}

		if (RtkCheckI2CIntActive(u8_pd_port))
		{
			return;
		}

#ifdef SUPPORT_NOT_SW_PORT_POWER

		if ((Read_ACIN() && (Read_BAT1_In())) && (IS_MASK_SETS(asPDDataS[u8_pd_port].PwrStat, (PD_Ada+PD_Enable))))		// AC only
		{
			return;
		}

#endif
	}

	for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		asPDDataS[u8_pd_port].PwrStat = 0; 	/* RESET STATUS. */

		if (asPDDataS[u8_pd_port].SVID == HP_SVID)
		{
			SET_MASK(asPDDataS[u8_pd_port].PwrStat, PD_Hp);
		}

		rtkCheck_PD_BC12(u8_pd_port);
		PD_Check_Smart_Ada(u8_pd_port);
	}

	/*
	 * check who is power source!!
	 */
	PortNum = 0xFF;
	ECWTemp0 = 0;
	ECWTemp1 = 0;
	ECWTemp2 = 0;

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		if (IS_MASK_SETS(asPDDataS[u8_pd_port].PwrStat, (PD_Ada+PD_Enable)))
		{
			RTKPD_RamDebug(0x05);

			if (asPDDataS[u8_pd_port].ContractWatt)
			{
				/* contract */
				ECWTemp0 = asPDDataS[u8_pd_port].ContractCurrent;
				ECWTemp1 = asPDDataS[u8_pd_port].ContractWatt;
				ECWTemp2 = asPDDataS[u8_pd_port].ContractVolt;
			}
			else
			{
				/* BC12 */
				ECWTemp0 = asPDDataS[u8_pd_port].BC12Current;
				ECWTemp1 = (asPDDataS[u8_pd_port].BC12Current/10);  /* the unit is 0.5W */
				ECWTemp2 = 100;
			}

			if ((ECWTemp1 > PortPowerWatt) || ((ECWTemp1 == PortPowerWatt) && (ECWTemp2 > PortPowerVolt)))
			{
				PortNum = u8_pd_port;
				PortPowerWatt = ECWTemp1;
				PortPowerVolt = ECWTemp2;
				PortPowerCurrent = ECWTemp0;
			}
		}
	}

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		if (IS_MASK_SETS(asPDDataS[u8_pd_port].PwrStat, PD_Enable) && (u8_pd_port == PortNum))
		{
			RTKPD_RamDebug(0x09);
			SET_MASK(asPDDataS[u8_pd_port].Status3, Pd_PowerSource);
		}
		else
		{
			RTKPD_RamDebug(0x0A);
#ifdef SUP_WA_LEARN_MODE

			//org enable
			if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3, PD_Enable))
			{
				u8learn_mode_status = 0;
				u8learn_mode_cnt=0;
			}

#endif //(SUP_WA_LEARN_MODE)
			CLEAR_MASK(asPDDataS[u8_pd_port].PwrStat, PD_Enable);
			CLEAR_MASK(asPDDataS[u8_pd_port].Status3, Pd_PowerSource);
			CLEAR_MASK(asPDDataS[u8_pd_port].Status3, Pd_PowerEnable);
		}
	}

	if ((PortPowerVolt != u16PD_SysVoltage) || (PortPowerCurrent != u16PD_SysCurrent) || (PortPowerWatt != u16PD_SysWatt))
	{
		u16PD_SysVoltage = PortPowerVolt;
		u16PD_SysCurrent = PortPowerCurrent;
		u32PDAdp_Volt = PortPowerVolt;
		u32PDAdp_Curr = PortPowerCurrent;
		u16PD_SysWatt = ((u32PDAdp_Volt * u32PDAdp_Curr)/1000);		/* the unit is 0.5W	; */
		/* Reset Adapter parms. */
		CLEAR_MASK(u8BAT1_MISC, bat1_force_dischg);					/* clear force discharge flag */
		SET_MASK(u8POWER_FLAG2, smart_adp_error);
	}

	/*
	 * Show PD message!
	 */
#ifndef Disable_HP_PD_MSG

	if (u8PdAdp_MSGID_Time)
	{
		u8PdAdp_MSGID_Time--;
	}

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		if (IS_MASK_SET(asPDDataS[u8_pd_port].PwrStat, PD_Ada))
		{
#if 0

			if (asPDDataS[u8_pd_port].SVID == 0x0000)
			{
				/* try to read again. */
				if (asPDCntS[u8_pd_port].SvidRetry <= 2)
				{
					//PD_GetSVID(u8_pd_port);
					asPDCntS[u8_pd_port].SvidRetry++;
					asPDDataS[u8_pd_port].SVIDMsgID = u8PD_MESSAGE_ID;	/* do nothing */
				}
			}
			else
			{
				asPDCntS[u8_pd_port].SvidRetry = 0;
			}

#endif

			if (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PowerSource))
			{
				if (asPDDataS[0].ContractWatt > asPDDataS[1].ContractWatt)
				{
					if (u8PD_Msg_ID[0] != (asPDDataS[0].SVIDMsgID)
							&& u8PdAdp_MSGID_Time == 0)
					{
						u8PD_MESSAGE_ID = u8PD_Msg_ID[0] = (asPDDataS[0].SVIDMsgID);
						ECQEvent(Q_PD_MESSAGE, SCIMODE_NORMAL);
					}
				}
				else if (asPDDataS[0].ContractWatt < asPDDataS[1].ContractWatt)
				{
					if (u8PD_Msg_ID[1] != (asPDDataS[1].SVIDMsgID)
							&& u8PdAdp_MSGID_Time == 0)
					{
						u8PD_MESSAGE_ID = u8PD_Msg_ID[1] = (asPDDataS[1].SVIDMsgID);
						ECQEvent(Q_PD_MESSAGE, SCIMODE_NORMAL);
					}
				}
				else if (asPDDataS[u8_pd_port].SVIDMsgID != 0)
				{
					if (u8PD_Msg_ID[u8_pd_port] != (asPDDataS[u8_pd_port].SVIDMsgID)
							&& u8PdAdp_MSGID_Time == 0)
					{
						u8PD_MESSAGE_ID = u8PD_Msg_ID[u8_pd_port] = (asPDDataS[u8_pd_port].SVIDMsgID);
						ECQEvent(Q_PD_MESSAGE, SCIMODE_NORMAL);
					}
				}
				else //if(asPDDataS[0].ContractWatt == asPDDataS[1].ContractWatt)
				{
					// Don't need to show.
				}
			}
		}
		else
		{
			u8PD_Msg_ID[u8_pd_port] = 0;
			asPDDataS[u8_pd_port].SVIDMsgID = 0;
			//asPDCntS[u8_pd_port].SvidRetry = 0;
		}
	}

#endif
#endif
}

/**
 * @brief Checks and enforces power delivery (PD) port connection and device limits.
 *
 * This function manages the PD port connection status and applies power delivery limits
 * based on the number of connected devices and their roles. It determines which port was
 * plugged in first, counts the number of PD devices, and sets or clears limit flags accordingly.
 *
 * The function operates as follows:
 * - If a power-on delay is active, it returns immediately.
 * - Identifies the first PD port that was plugged in.
 * - Iterates through all PD ports to:
 *   - Clear previous device and limit flags.
 *   - Set the first port flag if not already set.
 *   - Mark ports as devices if they are connected and in the correct power role.
 * - If more than one device is connected, applies the PD_Limit flag to all devices except the first.
 * - (Optionally, if IEC62368 support is enabled and the corresponding flag is set, applies PD_Limit to all devices.)
 *
 * @note This function assumes the existence of global variables and macros such as
 *       `asPDDataS`, `PD_PortAll`, `IS_MASK_SET`, `IS_MASK_SETS`, `SET_MASK`, and `CLEAR_MASK`.
 *       It also relies on specific status and power state bit definitions.
 */
static void Oem_Pd_CheckPortLimit(void)
{
	UINT8 u8_pd_port, pd_dev;
	UINT8 DevCnt = 0;
	UINT8 PortXFirst = 0;

	if (pPPM.power_on_delay)
	{
		return;
	}

	PortXFirst = 0xFF;

	/* Search which Port plug in first. */
	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3, PdPortFisrt))
		{
			PortXFirst = u8_pd_port;
		}
	}

	for (pd_dev = 0; pd_dev < PD_PortAll; pd_dev++)
	{
		/* default set no limit */
		CLEAR_MASK(asPDDataS[pd_dev].PwrStat, PD_Dev);
		CLEAR_MASK(asPDDataS[pd_dev].PwrStat, PD_Limit);

		if (IS_MASK_SET(asPDDataS[pd_dev].Status1, PdPortConnect))
		{
			if (PortXFirst == 0xFF)
			{
				SET_MASK(asPDDataS[pd_dev].Status3, PdPortFisrt);
				PortXFirst = pd_dev;
			}
		}

		if (IS_MASK_SETS(asPDDataS[pd_dev].Status1, (PdPortConnect+PdCurPowrRole)))
		{
			/* PD is device. */
			SET_MASK(asPDDataS[pd_dev].PwrStat, PD_Dev);
			DevCnt++;
		}
	}

#if (PD_PortAll > 1)
	/* Condition 1 : 0 device , 0 ada */
	/* Condition 2 : 0 device , 2 ada */
	/* Condition 3 : 1 device , 1 ada */
	/* PD_Limit clear */

	/* Condition 4 : 2 device , 0 ada */
	if (DevCnt > 1)
	{
		for (u8_pd_port = 0; u8_pd_port< PD_PortAll; u8_pd_port++)
		{
			if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3, PdPortFisrt))
			{
				for (pd_dev = 0; pd_dev < PD_PortAll; pd_dev++)
				{
					if ((pd_dev != u8_pd_port) && IS_MASK_SET(asPDDataS[pd_dev].PwrStat, PD_Dev))
					{
						SET_MASK(asPDDataS[pd_dev].PwrStat, PD_Limit);
					}
				}
			}
		}
	}

#endif
#if 0		//(IEC62368_SUPPORT)

	if (IS_MASK_SET(u8SYS_MISC6, thm_iec_62368))
	{
		for (u8_pd_port=0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
		{
			if (IS_MASK_SET(asPDDataS[u8_pd_port].PwrStat,PD_Dev))
			{
				SET_MASK(asPDDataS[u8_pd_port].PwrStat,PD_Limit);
			}
		}
	}

#endif
}

/**
 * @brief Sets the power delivery (PD) port current limit for the specified port.
 *
 * This function checks various status flags and conditions to determine whether
 * to set the current limit for the given PD port. It handles the logic for switching
 * between different current levels (1.5A and 3A) based on the port's power status,
 * role, and other PD-related flags. The function ensures that the current limit is
 * only set when appropriate, and updates relevant status flags accordingly.
 *
 * @param port The PD port index to configure.
 *
 * @note This function is only compiled if TYPEC_PD_POWER_LIMIT is enabled.
 * @note The function will return early if the system is in power-on delay,
 *       the port is not in normal run mode, the service is stopped, or the port
 *       is not acting as a source.
 */
static void rtkOem_Pd_SetPortLimit(UINT8 port)
{
	if (pPPM.power_on_delay)
	{
		return;
	}

#if (TYPEC_PD_POWER_LIMIT)

	if (IS_MASK_CLEAR(asPDDataS[port].Status0, PdRunInNormal))	{ return; }

	if (IS_MASK_SET(asPDDataS[port].Status0, PdStopService))	{ return; }

	/* Source then skip it */
	if (IS_MASK_CLEAR(asPDDataS[port].Status1, PdCurPowrRole))	{ return; }

	if ((IS_MASK_SET(asPDDataS[port].Status3, PdPortPwrLimit) != IS_MASK_SET(asPDDataS[port].PwrStat, PD_Limit))
			|| (IS_MASK_CLEAR(asPDDataS[port].Status0, PdUSBInit_OK) && IS_MASK_SET(asPDDataS[port].PwrStat, PD_Dev)))
	{
		/*
		 * Implement set current limit for EC_TYPEC_CHG/EC_TYPEC_CHG_HI and RTK PD (by RDO)
		 * EC_TYPEC_CHG/EC_TYPEC_CHG_HI
		 * L/L : 0.9A
		 * H/L : 1.5A
		 * L/H : 3A
		 */
		if (IS_MASK_SET(asPDDataS[port].PwrStat, PD_Limit))
		{
			/* Keep 1.5A */
			TYPEC_CHG_ON();
			TYPEC_CHG_HI_OFF();
			SET_MASK(asPDDataS[port].Status3, PdPortPwrLimit);
		}
		else
		{
			/* Keep 3A */
			TYPEC_CHG_OFF();
			TYPEC_CHG_HI_ON();
			CLEAR_MASK(asPDDataS[port].Status3, PdPortPwrLimit);
		}

		SET_MASK(asPDDataS[port].FlowVar[1], rtSet_SrcPDO);
		SET_MASK(asPDDataS[port].Status0, PdUSBInit_OK);
	}

#endif
}

/**
 * @brief Executes a step-by-step host PD (Power Delivery) tunnel test sequence.
 *
 * This function performs a series of I2C commands and status checks to test the PD tunnel
 * communication between the host and a connected device. The test is controlled by the
 * global variable `u8Host_PD_Ctrl_Debug`, which acts as a state machine to progress through
 * each step of the test. The function will only execute if `u8Host_PD_Ctrl_Debug` is non-zero.
 *
 * Test sequence steps:
 *   1. Initiate PD firmware update start.
 *   2. Send a command to get IC status.
 *   3. Wait for I2C address to be cleared.
 *   4. Request status from the device.
 *   5. Wait for status response and check for success or error.
 *   6. If successful, request the success message.
 *   7. Wait for the message to be received.
 *   8. Complete the test by stopping the PD firmware update.
 *
 * The function uses several global variables and buffers for I2C communication:
 *   - PFT_I2C_CMD: Command buffer for I2C operations.
 *   - PFT_I2C_Byte_Count: Number of bytes to write/read.
 *   - PFT_I2C_DATA: Data buffer for I2C operations.
 *   - u8PFT_I2C_Addr: I2C address for communication.
 *   - u8Host_PD_Ctrl_Debug: State variable controlling the test sequence.
 *
 * The function is intended for debugging and development purposes.
 */
void Test_host_Pd_tunnel(void)
{
	if (!u8Host_PD_Ctrl_Debug)
	{
		return;
	}

	switch (u8Host_PD_Ctrl_Debug)
	{
	case 1:		/* 1: send 6c cmd 0xf0 , send 68 data 0x5a */
		pd_fw_update_start_stop(TRUE);
		u8Host_PD_Ctrl_Debug++;
		break;

	case 2:		/* 2.send : get ic status cmd */
		PFT_I2C_CMD[0] = 0x3A ;
		PFT_I2C_Byte_Count  = 0x03; 	/* cmd wr length */
		PFT_I2C_DATA[0] = 0 ;			/* offset */
		PFT_I2C_DATA[1] = 0 ;			/* reserved */
		PFT_I2C_DATA[2] = 0x1f ;		/* datalen */
		u8PFT_I2C_Addr = 0xCC ;
		u8Host_PD_Ctrl_Debug++;
		break;

	case 3:		/* 3. wait u8PFT_I2C_Addr.byte = 0 */
		if (u8PFT_I2C_Addr == 0)
		{
			u8Host_PD_Ctrl_Debug++;
		}

		break;

	case 4:		/* 4. get stauts */
		PFT_I2C_Byte_Count  = 0x00;
		PFT_I2C_DATA[0] = 0 ;			/* clear buffer */
		u8PFT_I2C_Addr = 0xCD ;
		u8Host_PD_Ctrl_Debug++;
		break;

	case 5:		/* 5. wait */
		if (u8PFT_I2C_Addr == 0)
		{
			if (PFT_I2C_DATA[0] == rt_i2c_command_finish_success)		//0x01
			{
				u8Host_PD_Ctrl_Debug++;
			}
			else if (PFT_I2C_DATA[0] == rt_i2c_command_finish_error)	//0x03
			{
				u8Host_PD_Ctrl_Debug = 8;
			}
			else
			{
				u8Host_PD_Ctrl_Debug = 4; /* keep get status */
			}
		}

		break;

	case 6:		/* 6.get success message */
		PFT_I2C_CMD[0] = 0x80 ;
		PFT_I2C_Byte_Count = 0x1f;		/* (What size you want) = 0x20  (byte cnt + max read byte 32) */
		memset(&PFT_I2C_DATA[0],0,130);
		u8PFT_I2C_Addr = 0xCD ;
		u8Host_PD_Ctrl_Debug ++;
		break;

	case 7:		/* 7. wait */
		if (u8PFT_I2C_Addr == 0)
		{
			u8Host_PD_Ctrl_Debug++;
			/*	PFT_I2C_DATA[0] = byte cnt; 	*/
			/*	PFT_I2C_DATA[1]~[31] = data; 	*/
		}

		break;

	case 8:		/* 8 send 6c cmd 0xf0 */
		/* send 68 data 0xa5 */
		pd_fw_update_start_stop(FALSE);
		u8Host_PD_Ctrl_Debug = 0;
		break;
	}
}

/**
 * @brief Executes a 1ms periodic task for RTK PD firmware.
 *
 * This function checks if the PFT_WIP bit is clear in the u8PD_FW_Tunnel_Misc variable.
 * If the bit is clear, it calls the RtkUcsiRunT1ms() function to perform UCSI-related
 * operations that need to run every 1ms.
 *
 * Typical usage is as a periodic task handler in the firmware main loop or timer interrupt.
 */
void RtkT1msTask(void)
{
	if (IS_MASK_CLEAR(u8PD_FW_Tunnel_Misc, PFT_WIP))
	{
		RtkUcsiRunT1ms();
	}
}

/**
 * @brief Periodic task executed every 5 milliseconds.
 *
 * This function is intended to be called by the RTK (Real-Time Kernel) scheduler
 * at a 5ms interval. Implement periodic operations or checks that need to run
 * at this frequency within this function.
 */
void RtkT5msTask(void)
{
}

/**
 * @brief Executes periodic 10ms tasks related to PD (Power Delivery) and system power state management.
 *
 * This function is intended to be called every 10ms. It performs the following operations:
 * - Decrements alternate mode command delay counters for each supported PD port if HP_ALT_MODE_SUPPORT is enabled.
 * - Calls a function to handle PD operation command delays.
 * - Manages a power state delay counter. When the counter reaches zero, it sets the system power state flag for all PD ports.
 * - If SUP_WA_LEARN_MODE is enabled, manages the charger learning mode by incrementing a counter and enabling smart charger configuration
 *   after a certain threshold is reached, provided the charger is in learning mode and the operation hasn't been completed yet.
 *
 * @note This function relies on several global variables and macros, such as PD_ALTCmdDelay, PD_PortAll, u8RtkPD_PWRSTATE_DlyCNT,
 *       asPDDataS, u8learn_mode_status, u8learn_mode_cnt, and others.
 */
void RtkT10msTask(void)
{
	UINT8 u8_pd_port;
#if (HP_ALT_MODE_SUPPORT)

	if (PD_ALTCmdDelay[PD_Port1])
	{
		PD_ALTCmdDelay[PD_Port1]--;
	}

#if (PD_PortAll >= 2)

	if (PD_ALTCmdDelay[PD_Port2])
	{
		PD_ALTCmdDelay[PD_Port2]--;
	}

#endif
#endif
	rt_Oem_Pd_OpCmddelayT10ms();

	if (u8RtkPD_PWRSTATE_DlyCNT)
	{
		u8RtkPD_PWRSTATE_DlyCNT--;

		if (!u8RtkPD_PWRSTATE_DlyCNT)
		{
			for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
			{
				SET_MASK(asPDDataS[u8_pd_port].FlowVar[1], rtSet_SYS_PWR_STATE);
			}
		}
	}

#ifdef SUP_WA_LEARN_MODE

	if (IS_MASK_SET(u8learn_mode_status, pd_chger_set_learn)&&IS_MASK_CLEAR(u8learn_mode_status, pd_chger_set_learn_done))
	{
		if (is_charger_learning())
		{
			u8learn_mode_cnt++;

			if (u8learn_mode_cnt>80)
			{
				SET_MASK(u8learn_mode_status, pd_chger_set_learn_done);
				u8learn_mode_cnt=0;
				EnableConfigSmartCharger();
			}
		}
	}

#endif	//SUP_WA_LEARN_MODE
}

/**
 * @brief Executes tasks that need to run every 100 milliseconds for the RTK module.
 *
 * This function is conditionally compiled if SUP_WA_LEARN_MODE_2 is defined.
 * When enabled, it decrements the `u8learn_mode2_cnt` counter if it is non-zero.
 * This is typically used for timing or delay management in learn mode 2 operations.
 */
void RtkT100msTask(void)
{
#ifdef SUP_WA_LEARN_MODE_2

	if (u8learn_mode2_cnt)
	{
		u8learn_mode2_cnt--;
	}

#endif // SUP_WA_LEARN_MODE_2
}

/**
 * @brief Executes tasks that need to run every 500ms for RTK (Realtek) platform.
 *
 * This function performs periodic checks and controls related to USB Type-C Power Delivery (PD)
 * charging functionality. Specifically, it:
 * - Checks the power status of the PD port.
 * - Checks and sets current limits for one or more PD ports (e.g., 3A/0.9A).
 * - Optionally controls unconstrained power if supported.
 *
 * Conditional compilation is used to include or exclude PD charger and unconstrained power control
 * features based on build-time macros.
 */
void RtkT500msTask(void)
{
#if (TYPEC_PD_CHARGER)
	Oem_Pd_CheckPortPwr();
	Oem_Pd_CheckPortLimit(); 			/* same as TI's Oem_Pd_CheckPortPwr() so far */
	rtkOem_Pd_SetPortLimit(PD_Port1);	/* limit Port Power 3A/0.9A */
#if (PD_PortAll >= 2)
	rtkOem_Pd_SetPortLimit(PD_Port2);	/* limit Port Power 3A/0.9A */
#endif
#endif
#ifdef Support_PD_UPCtrl		// Chris check
	rt_PD_UnconstrainedPwrCtrl();
#endif // Support_PD_UPCtrl
}

/**
 * @brief Checks if there is any ongoing PD (Power Delivery) process or HP Alt Mode process for the specified port.
 *
 * This function inspects the PD process state for a given port or for all ports, depending on the value of `portID`.
 * It checks if any PD flow variable is active, and if HP Alt Mode support is enabled, it also checks if the HP Alt Mode
 * process is ongoing for the port(s).
 *
 * @param portID The port to check. If set to PD_PortAll, all ports are checked; otherwise, only the specified port is checked.
 * @return TRUE if any PD process or HP Alt Mode process is ongoing for the specified port(s), FALSE otherwise.
 */
UINT8 is_rt_pd_process(UINT8 portID)
{
	UINT8 u8_pd_port, pd_flag;

	if (portID == PD_PortAll)
	{
		for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
		{
			for (pd_flag = 0; pd_flag < PD_FLOWSIZE; pd_flag++)
			{
				if (asPDDataS[u8_pd_port].FlowVar[pd_flag])	{ return TRUE; }
			}
		}
	}
	else if (portID < PD_PortAll)
	{
		for (pd_flag = 0; pd_flag < PD_FLOWSIZE; pd_flag++)
		{
			if (asPDDataS[portID].FlowVar[pd_flag])	{ return TRUE; }
		}
	}

#if (HP_ALT_MODE_SUPPORT)

	if (portID == PD_PortAll)
	{
		for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
		{
			if (IS_MASK_SET(PD_User_AltMode_Info[u8_pd_port], PD_hpAlt_Enter))
			{
				if (HP_ALT_PWRState[u8_pd_port] != (u8System_Pwr_State + u8HOST_CS_FLAG))
				{
					return TRUE;
				}
			}
		}
	}
	else if (portID < PD_PortAll)
	{
		if (IS_MASK_SET(PD_User_AltMode_Info[portID], PD_hpAlt_Enter))
		{
			if (HP_ALT_PWRState[portID] != (u8System_Pwr_State + u8HOST_CS_FLAG))
			{
				return TRUE;
			}
		}
	}

#endif
	return FALSE;
}

/**
 * @brief Sets the PD (Power Delivery) Alternate Mode High Resolution mode with a 500ms delay.
 *
 * This function configures the DisplayPort (DP) Alternate Mode high resolution setting for PD ports,
 * depending on system and power status. It checks if the high resolution mode should be enabled or disabled
 * based on the F10 (EC RAM 0x368 bit7) setting and certain power/battery conditions.
 *
 * - If TYPEC_PD_CHARGER is defined:
 *   - The function enables high resolution mode if:
 *     - The barrel adapter is connected, or
 *     - The battery is present, valid, and above 3% charge.
 *   - It then checks the high_resolution_mode setting:
 *     - If enabled, and an update is needed, sets the DP config VDO for each PD port and clears the update flag.
 *     - If disabled, and an update is needed, sets the DP config VDO for each PD port and clears the update flag.
 * - If TYPEC_PD_CHARGER is not defined:
 *   - The function only checks the high_resolution_mode setting:
 *     - If enabled, and an update is needed, sets the DP config VDO for each PD port and clears the update flag.
 *     - If disabled, and an update is needed, sets the DP config VDO for each PD port and clears the update flag.
 *
 *  1: Enable HI_RES( HI RES ; High Resolution):
 * 		Enable USB Type-C port DP Hi Res (DP 4-lane + USB2.0),
 * 		CC log DisplayPort configure to Pin Assignment C (0x406).
 *
 *  0: Disable HI_RES( HI RES ; High Resolution):
 * 		Disable USB Type-C port DP Hi Res(DP 2-lane + USB3.0),
 * 		CC log DisplayPort configure to Pin Assignment D (0x806).
 *
 *  [RTK PD RTS5456: Cmd: 0x08, sub cmd: 0x1A, byte5(Data byte 1)
 * 								D0	D1	D2	D3
 * 		Byte	0	1	2	3	4	5	6	7
 * ------------------------------------------------------------------------------------
 * Ex:	08	08	1A	00	01	0E	06	08	00	00"	(Pin assignment D,(4-Lane) DisplayPort Config, HI_RES = Enable)
 * Ex:	08	08	1A	00	01	0E	06	04	00	00"	(Pin assignment C,(2-Lane) DisplayPort Config, HI_RES = Disable)
 *
 * @note The function operates on the PD port structures and status variables, and is dependent on the
 *       configuration macros and system state.
 */
void RtkSetPDAltModeHighResolutionModeT500ms(void)
{
#if (TYPEC_PD_CHARGER)

	if (IS_MASK_SET(u8Barrel_Status3, Adp_PortEnable)															// (1) Barrel ADP only.
			|| (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid) && (u8BAT1_RSOC_L > 3))	// (2) with battery > 3%.
	   )
	{
		if (IS_MASK_SET(u8SYS_MISC2, high_resolution_mode))					// F10 setting is enable  (EC ram 0x368 bit7 is 1)
		{
			if (IS_MASK_SET(u8PDHighResolutionStatus, NeedSetPD_0x51Reg))	// Set PD to "Enable" HI_RES(high resolution).
			{
				SET_MASK(asPDDataS[PD_Port1].FlowVar[1], rtSet_DP_CFG_VDO);
#if (PD_PortAll >= 2)
				SET_MASK(asPDDataS[PD_Port2].FlowVar[1], rtSet_DP_CFG_VDO);
#endif
				CLEAR_MASK(u8PDHighResolutionStatus, NeedSetPD_0x51Reg);
			}
		}
		else																// F10 setting is disable(lost CMOS of default)  (EC ram 0x368 bit7 is 0)
		{
			if (IS_MASK_SET(u8PDHighResolutionStatus, NeedSetPD_0x51Reg))	// Set PD to "Disable" HI_RES(high resolution).
			{
				SET_MASK(asPDDataS[PD_Port1].FlowVar[1], rtSet_DP_CFG_VDO);
#if (PD_PortAll >= 2)
				SET_MASK(asPDDataS[PD_Port2].FlowVar[1], rtSet_DP_CFG_VDO);
#endif
				CLEAR_MASK(u8PDHighResolutionStatus, NeedSetPD_0x51Reg);
			}
		}
	}

#else

	if (IS_MASK_SET(u8SYS_MISC2, high_resolution_mode))						// F10 setting is enable  (EC ram 0x368 bit7 is 1)
	{
		if (IS_MASK_SET(u8PDHighResolutionStatus, NeedSetPD_0x51Reg))		// Set PD to "Enable" HI_RES(high resolution).
		{
			SET_MASK(asPDDataS[PD_Port1].FlowVar[1], rtSet_DP_CFG_VDO);
#if (PD_PortAll >= 2)
			SET_MASK(asPDDataS[PD_Port2].FlowVar[1], rtSet_DP_CFG_VDO);
#endif
			CLEAR_MASK(u8PDHighResolutionStatus, NeedSetPD_0x51Reg);
		}
	}
	else																	// F10 setting is disable  (EC ram 0x368 bit7 is 0)
	{
		if (IS_MASK_SET(u8PDHighResolutionStatus, NeedSetPD_0x51Reg))		// Set PD to "Disable" HI_RES(high resolution).
		{
			SET_MASK(asPDDataS[PD_Port1].FlowVar[1], rtSet_DP_CFG_VDO);
#if (PD_PortAll >= 2)
			SET_MASK(asPDDataS[PD_Port2].FlowVar[1], rtSet_DP_CFG_VDO);
#endif
			CLEAR_MASK(u8PDHighResolutionStatus, NeedSetPD_0x51Reg);
		}
	}

#endif /* (TYPEC_PD_CHARGER) */
}

#ifdef Support_PD_UPCtrl
/**
 * @brief Controls the unconstrained power state for PD (Power Delivery) ports.
 *
 * This function manages the enabling and disabling of "unconstrained power" for each PD port,
 * based on the current system state, port status, and power contracts. It ensures that the
 * correct power roles and contracts are established for each port, and coordinates power role
 * swaps (PR_SWAP) when necessary.
 *
 * The function performs the following steps:
 * 1. Checks for system-level delays or swap delays and exits early if necessary.
 * 2. Iterates through all PD ports to ensure none are in a stop service state, not in normal/init state,
 *    or have pending I2C interrupts.
 * 3. Determines whether external power should be enabled for each port based on the barrel adapter status,
 *    system state, and port-specific power contracts.
 * 4. Updates the unconstrained power status for each port, setting or clearing the appropriate enable/default bits,
 *    and triggers PDO (Power Data Object) updates as needed.
 * 5. Handles power role swap logic for each port, including setting swap delays and managing sink enable states.
 *
 * Special handling is included for systems with more than one PD port, and for specific scenarios such as
 * OMEN systems with large power source gaps.
 *
 * @note This function relies on several macros and external variables/structures, such as IS_MASK_SET,
 *       SET_MASK, CLEAR_MASK, asPDDataS, PD_PortAll, PD_Port1, PD_Port2, and various status/flag definitions.
 *       It is intended to be called periodically as part of the PD management task loop.
 */
static void rt_PD_UnconstrainedPwrCtrl(void)
{
	UINT8 ex_pwr_p1 = 0;
	UINT8 ex_pwr_p2 = 0;
	UINT8 i;
	static UINT8 swap_delay = 0;

	if (pPPM.power_on_delay)
	{
		return;
	}

	if (swap_delay)
	{
		swap_delay--;
		return;
	}

	for (i = 0 ; i<PD_PortAll ; i++)
	{
		if (IS_MASK_SET(asPDDataS[i].Status0,PdStopService))
		{
			return;
		}

		if (!IS_MASK_SETS(asPDDataS[i].Status0,PdRunInNormal+PdRunInit))
		{
			return;
		}

		if (RtkCheckI2CIntActive(i))
		{
			return;
		}
	}

	if (IS_MASK_SET(u8Barrel_Status3, Pd_PortEnable))
	{
		ex_pwr_p1 = 1;
		ex_pwr_p2 = 1;
	}

#if 1	// Hendrick (G3N/G3NA) HP PM Nick's suggestion, due to OMEN scenario have big gap of power source,
	// so, the only regular of smart adapter (barrel) need to set up dual port up bit
#if (PD_PortAll > 1)
	else
	{
		if (SystemIsS5 && IS_MASK_CLEAR(u8SYS_MODEL, usb_charge_en))
		{
		}
		else
		{
			//if ((asPDDataS[PD_Port1].ContractWatt> 120))	// 60W, according to gaming, it may need set 100W
			//{
			//	//port 1 > 60 W
			//	ex_pwr_p2 = 1;
			//}
			//else
			if ((IS_MASK_CLEAR(asPDDataS[PD_Port1].Status1,PdCurPowrRole)
					&&IS_MASK_SET(asPDDataS[PD_Port1].Status1,PdCurContract))
					&&IS_MASK_SET(asPDDataS[PD_Port1].Status1,PdunconstrPwr)&&(asPDDataS[PD_Port1].ContractWatt> 120))
			{
				//port 1 has unconstrained power
				ex_pwr_p2 = 1;
			}

			//if ((asPDDataS[PD_Port2].ContractWatt> 120))
			//{
			//	ex_pwr_p1 = 1;
			//}
			//else
			if ((IS_MASK_CLEAR(asPDDataS[PD_Port2].Status1,PdCurPowrRole)
					&&IS_MASK_SET(asPDDataS[PD_Port2].Status1,PdCurContract))
					&&IS_MASK_SET(asPDDataS[PD_Port2].Status1,PdunconstrPwr)&&(asPDDataS[PD_Port2].ContractWatt> 120))
			{
				ex_pwr_p1 = 1;
			}
		}
	}

#endif // 1
#endif // (PD_PortAll > 1)

	if ((ex_pwr_p1 != IS_MASK_SET(asPDDataS[PD_Port1].UnConsPWRStatus,ext_power_enable))
			||IS_MASK_SET(asPDDataS[PD_Port1].UnConsPWRStatus,ext_power_default))
	{
		CLEAR_MASK(asPDDataS[PD_Port1].UnConsPWRStatus,ext_power_default);

		if (ex_pwr_p1)
		{
			SET_MASK(asPDDataS[PD_Port1].UnConsPWRStatus,ext_power_enable);
		}
		else
		{
			CLEAR_MASK(asPDDataS[PD_Port1].UnConsPWRStatus,ext_power_enable);
		}

		SET_MASK(asPDDataS[PD_Port1].FlowVar[1],rtSet_SrcPDO);
		SET_MASK(asPDDataS[PD_Port1].FlowVar[1],rtSet_SnkPDO);
	}

#if (PD_PortAll > 1)

	if ((ex_pwr_p2 != IS_MASK_SET(asPDDataS[PD_Port2].UnConsPWRStatus,ext_power_enable))
			||IS_MASK_SET(asPDDataS[PD_Port2].UnConsPWRStatus,ext_power_default))
	{
		CLEAR_MASK(asPDDataS[PD_Port2].UnConsPWRStatus,ext_power_default);

		if (ex_pwr_p2)
		{
			SET_MASK(asPDDataS[PD_Port2].UnConsPWRStatus,ext_power_enable);
		}
		else
		{
			CLEAR_MASK(asPDDataS[PD_Port2].UnConsPWRStatus,ext_power_enable);
		}

		SET_MASK(asPDDataS[PD_Port2].FlowVar[1],rtSet_SrcPDO);
		SET_MASK(asPDDataS[PD_Port2].FlowVar[1],rtSet_SnkPDO);
	}

#endif // (PD_PortAll > 1)

	for (i = 0 ; i < PD_PortAll ; i++)
	{
		if (IS_MASK_SET(asPDDataS[i].FlowVar[1],rtSet_SrcPDO+rtSet_SnkPDO))
		{
			return;
		}
	}

	//	if (ex_pwr_p1
	//			&& (IS_MASK_CLEAR(asPDDataS[PD_Port1].Status1,PdCurPowrRole)
	//				&&IS_MASK_SET(asPDDataS[PD_Port1].Status1,PdCurContract)
	//				&&IS_MASK_CLEAR(asPDDataS[PD_Port1].Status1,PdunconstrPwr)
	//			   ))
	//	{
	//		// port 1 is power bank , try pr swap
	//		SET_MASK(asPDDataS[PD_Port1].FlowVar[1],rtSet_PRSwap);
	//	}
	if (ex_pwr_p1)
	{
		if (IS_MASK_CLEAR(asPDDataS[PD_Port1].Status1,PdCurPowrRole)
				&&IS_MASK_SET(asPDDataS[PD_Port1].Status1,PdCurContract)
				&&IS_MASK_CLEAR(asPDDataS[PD_Port1].Status1,PdunconstrPwr)
		   )
		{
			// port 1 is power bank , try pr swap
			if (IS_MASK_CLEAR(asPDDataS[PD_Port1].UnConsPWRStatus,ext_power_snk_enable))
			{
				if (IS_MASK_CLEAR(asPDDataS[PD_Port1].UnConsPWRStatus,ext_power_set2))
				{
					SET_MASK(asPDDataS[PD_Port1].FlowVar[1],rtSet_SrcPDO);
					SET_MASK(asPDDataS[PD_Port1].FlowVar[1],rtSet_SnkPDO);
					SET_MASK(asPDDataS[PD_Port1].UnConsPWRStatus,ext_power_set2);
					return;
				}

				SET_MASK(asPDDataS[PD_Port1].FlowVar[1],rtSet_PRSwap);
			}

			swap_delay = 3;
			SET_MASK(asPDDataS[PD_Port1].UnConsPWRStatus,ext_power_snk_enable);
		}
	}
	else
	{
		if (IS_MASK_SET(asPDDataS[PD_Port1].UnConsPWRStatus,ext_power_snk_enable))
		{
			if (IS_MASK_SET(asPDDataS[PD_Port1].Status1,PdCurContract))
			{
				SET_MASK(asPDDataS[PD_Port1].FlowVar[1],rtSet_PRSwap);
				swap_delay = 3;
			}

			CLEAR_MASK(asPDDataS[PD_Port1].UnConsPWRStatus,ext_power_snk_enable);
		}
	}

#if (PD_PortAll > 1)

	//if (ex_pwr_p2
	//		&& (IS_MASK_CLEAR(asPDDataS[PD_Port2].Status1,PdCurPowrRole)
	//			&&IS_MASK_SET(asPDDataS[PD_Port2].Status1,PdCurContract)
	//			&&IS_MASK_CLEAR(asPDDataS[PD_Port2].Status1,PdunconstrPwr)
	//		   ))
	//{
	//	// port 2 is power bank , try pr swap
	//	SET_MASK(asPDDataS[PD_Port2].FlowVar[1],rtSet_PRSwap);
	//	SET_MASK(asPDDataS[PD_Port1].UnConsPWRStatus,ext_power_snk_enable);
	//}

	if (ex_pwr_p2)
	{
		if (IS_MASK_CLEAR(asPDDataS[PD_Port2].Status1,PdCurPowrRole)
				&&IS_MASK_SET(asPDDataS[PD_Port2].Status1,PdCurContract)
				&&IS_MASK_CLEAR(asPDDataS[PD_Port2].Status1,PdunconstrPwr)
		   )
		{
			// port 2 is power bank , try pr swap
			if (IS_MASK_CLEAR(asPDDataS[PD_Port2].UnConsPWRStatus,ext_power_snk_enable))
			{
				if (IS_MASK_CLEAR(asPDDataS[PD_Port2].UnConsPWRStatus,ext_power_set2))
				{
					SET_MASK(asPDDataS[PD_Port2].FlowVar[1],rtSet_SrcPDO);
					SET_MASK(asPDDataS[PD_Port2].FlowVar[1],rtSet_SnkPDO);
					SET_MASK(asPDDataS[PD_Port2].UnConsPWRStatus,ext_power_set2);
					return;
				}

				SET_MASK(asPDDataS[PD_Port2].FlowVar[1],rtSet_PRSwap);
			}

			swap_delay = 3;
			SET_MASK(asPDDataS[PD_Port2].UnConsPWRStatus,ext_power_snk_enable);
		}
	}
	else
	{
		if (IS_MASK_SET(asPDDataS[PD_Port2].UnConsPWRStatus,ext_power_snk_enable))
		{
			if (IS_MASK_SET(asPDDataS[PD_Port2].Status1,PdCurContract))
			{
				SET_MASK(asPDDataS[PD_Port2].FlowVar[1],rtSet_PRSwap);
				swap_delay = 3;
			}

			CLEAR_MASK(asPDDataS[PD_Port2].UnConsPWRStatus,ext_power_snk_enable);
		}
	}

#endif // (PD_PortAll > 1)
}
#endif // Support_PD_UPCtrl

#else
const CBYTE RtkPD[]  = "NotRTKPD";
#endif

