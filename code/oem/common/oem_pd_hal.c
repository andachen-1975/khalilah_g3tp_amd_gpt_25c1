/*
 * TITLE: OEM_PD_HAL.C - TYPEC PD HAL functin code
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
#define DEBUG_PD_HAL		FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_PD_HAL)
	#define PDHAL_RamDebug(x)	RamDebug(x)
#else
	#define PDHAL_RamDebug(x)   {}
#endif

/*
 * UART Message : pd power path
 */
#if (DEBUG_PD_HAL)
void TxMsg_GetPDPowerPath(WORD Value)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_PD))
	{
		static const char msgPD_pwr[] = "PD Get Power Path:0x%x \n\r ";
		my_print2(0, msgPD_pwr, Value);
	}
}


#endif

/**
 * @brief Sets the current capability for a specified PD (Power Delivery) port.
 *
 * This function configures the current level for the given port number based on the
 * active PD controller type (RTK_PD, IFX_PD, or TI_PD). The actual implementation
 * may delegate to a controller-specific function, such as TiPdSetPortCurrent, depending
 * on the PD type defined at compile time.
 *
 * @param port_num      The PD port number to configure.
 * @param port_current  The desired current setting for the specified port.
 */
void PdSetPortCurrent(UINT8 port_num, UINT8 port_current)
{
	switch (System_Pd_type)
	{
#if (TYPEC_PD_TYPE & RTK_PD)

	case RTK_PD :
		break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

	case IFX_PD :
		break;
#endif
#if (TYPEC_PD_TYPE & TI_PD)

	case TI_PD :
		TiPdSetPortCurrent(port_num, port_current);
		break;
#endif
	}
}


#if (TYPEC_PD_SUPPORT)

#if (TYPEC_PD_CHARGER)
/**
 * @brief Retrieves the power path status for the specified PD port.
 *
 * This function determines the power path status based on the current PD (Power Delivery) type
 * defined by the global variable `System_Pd_type`. It calls the appropriate function for the
 * detected PD type (RTK_PD, IFX_PD, or TI_PD) to get the power path status for the given port.
 * Optionally, if debugging is enabled, it logs the power path status.
 *
 * @param Port_Num The port number for which to retrieve the power path status.
 * @return UINT8 Returns the power path status (TRUE or FALSE) for the specified port.
 */
UINT8 PD_GetPowerPath(UINT8 Port_Num)
{
	UINT8 power_path = FALSE;

	switch (System_Pd_type)
	{
#if (TYPEC_PD_TYPE & RTK_PD)

	case RTK_PD :
		power_path = RtkPDGetPowerPath(Port_Num);
		break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

	case IFX_PD :
		power_path = IfxPDGetPowerPath(Port_Num);
		break;
#endif
#if (TYPEC_PD_TYPE & TI_PD)

	case TI_PD :
		power_path = TiPDGetPowerPath(Port_Num);
		break;
#endif
	}

#if (DEBUG_PD_HAL)
	TxMsg_GetPDPowerPath(ret);
#endif
	return power_path;
}

/**
 * @brief Disables power for the specified PD (Power Delivery) port.
 *
 * This function attempts to disable power on the given port number based on the current
 * PD controller type (RTK_PD, IFX_PD, or TI_PD). The actual disable operation is delegated
 * to the respective hardware-specific function, depending on the value of System_Pd_type
 * and the compile-time configuration (TYPEC_PD_TYPE).
 *
 * If power is successfully disabled, the corresponding bit in u8PD_Source_Port is cleared.
 *
 * @param Port_Num The PD port number to disable power for.
 * @return UINT8 Returns TRUE if power was disabled, FALSE otherwise.
 */
UINT8 PD_SetPowerDisable(UINT8 Port_Num)		// NEED TO CHECK 0521
{
	UINT8 power_disable = FALSE;

	switch (System_Pd_type)
	{
	case RTK_PD :
#if (TYPEC_PD_TYPE & RTK_PD)
		power_disable = RtkPDSetPowerDisable(Port_Num);
		break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

	case IFX_PD :
		power_disable = IfxPDSetPowerDisable(Port_Num);
		break;
#endif
#if (TYPEC_PD_TYPE & TI_PD)

	case TI_PD :
		power_disable = TiPDSetPowerDisable(Port_Num);
		break;
#endif
	}

	if (power_disable)
	{
		CLEAR_MASK(u8PD_Source_Port, (source_pd_port1 << Port_Num));
	}

	return power_disable;
}

/**
 * @brief Enables power for the specified PD (Power Delivery) port based on the system PD type.
 *
 * This function selects the appropriate PD controller (RTK, IFX, or TI) according to the
 * current system PD type and attempts to enable power on the specified port. For TI PD,
 * additional logic may be executed, such as debounce handling, power ready workarounds,
 * and optional learning mode configuration for smart charging.
 *
 * If power is successfully enabled, the corresponding bit in the source port mask is set.
 *
 * @param Port_Num The PD port number to enable power for.
 * @return UINT8 Returns TRUE if power was successfully enabled, FALSE otherwise.
 *
 * @note The function uses compile-time flags to include/exclude support for different PD types.
 *       Additional features such as power switch debounce, SRDY retry, and sink ready handling
 *       are also controlled by compile-time flags.
 */
UINT8 PD_SetPowerEnable(UINT8 Port_Num)		// NEED TO CHECK 0521
{
	UINT8 power_enable = FALSE;

	switch (System_Pd_type)
	{
#if (TYPEC_PD_TYPE & RTK_PD)

	case RTK_PD :
		power_enable = RtkPDSetPowerEnable(Port_Num);
		break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

	case IFX_PD :
		power_enable = IfxPDSetPowerEnable(Port_Num);
		break;
#endif
#if (TYPEC_PD_TYPE & TI_PD)

	case TI_PD :
#if 0 // 1
		power_enable = TiPDSetPowerEnable(Port_Num);
#else

		if (TiPDSetPowerEnable(Port_Num))
		{
#if (Support_PD_pwr_switch_DelayNew)
			PwrSourceDebounce = T_MultPowerSwap_DEBOUNCE; // times base 10ms
#endif
#if (SUPPORT_SRDY_RETRY)
			TI_SetPwrRdy_WA[Port_Num] = 0;
#endif
#if 0 // (SUPPORT_SINK_READY)

			//Port 1 need learning mode setting,avoid PD internal MOS damage.
			//port 2 is EPR port,no need
			if (Port_Num == PD_Port1)
			{
				if (IS_MASK_CLEAR(learn_mode_status, pd_chger_start_learn_cnt))
				{
					if (IS_MASK_SET(INPUT_OPTION1_HI,BIT4)) //DC mode.
					{
						SET_MASK(learn_mode_status, pd_chger_start_learn_cnt);
						learn_mode_cnt=0;
						EnableConfigSmartCharger();
					}
					else
					{
						learn_mode_cnt=0;
						CLEAR_MASK(learn_mode_status, pd_chger_start_learn_cnt);
						SET_MASK(learn_mode_status,pd_chger_stop_learn+pd_chger_start_learn_done);
					}
				}
			}

			if (Port_Num==PD_Port2)
			{
				learn_mode_cnt=0;
				CLEAR_MASK(learn_mode_status, pd_chger_start_learn_cnt);
				SET_MASK(learn_mode_status,pd_chger_stop_learn+pd_chger_start_learn_done);
			}

#endif
			power_enable = TRUE;
		}
		else
		{
			power_enable = FALSE;
		}

#endif
		break;
#endif
	}

	if (power_enable)
	{
		SET_MASK(u8PD_Source_Port, (source_pd_port1 << Port_Num));
	}

	return power_enable;
}
#endif /*(TYPEC_PD_CHARGER)*/


#if (HP_ALT_MODE_SUPPORT)
/**
 * @brief Handles High Priority Alternate Mode (HP Alt Mode) events for the specified PD port.
 *
 * This function dispatches the HP Alt Mode handling to the appropriate PD controller
 * implementation based on the current System_Pd_type. Supported PD types include RTK_PD,
 * IFX_PD, and TI_PD, depending on compile-time configuration.
 *
 * @param port The PD port number to handle HP Alt Mode events for.
 */
void PDHPAltModeHandlerT100ms(UINT8 port)
{
	switch (System_Pd_type)
	{
#if (TYPEC_PD_TYPE & RTK_PD)

	case RTK_PD :
		RtkPDHPAltModeHandlerT100ms(port);
		break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

	case IFX_PD :
		IfxPDHPALTModeHandlerT100ms(port);
		break;
#endif
#if (TYPEC_PD_TYPE & TI_PD)

	case TI_PD :
		TiPDHPAltModeHandlerT100ms(port);
		break;
#endif
	}
}
#endif  /* (HP_ALT_MODE_SUPPORT) */

#if (UCSI_SUPPORT)
/**
 * @brief Resets the UCSI (USB Type-C Connector System Software Interface) for the current PD (Power Delivery) controller.
 *
 * This function checks the current PD controller type (RTK_PD, IFX_PD, or TI_PD) and calls the corresponding
 * reset function for that controller. The available controller types are determined at compile time via
 * the TYPEC_PD_TYPE macro.
 *
 * @note The function relies on the global variable System_Pd_type to determine the active PD controller.
 *       Only the reset function for the enabled controller types (as defined by TYPEC_PD_TYPE) will be compiled.
 */
void UcsiReset(void)
{
	switch (System_Pd_type)
	{
#if (TYPEC_PD_TYPE & RTK_PD)

	case RTK_PD :
		RtkUcsiReset();
		break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

	case IFX_PD :
		IfxUcsiReset();
		break;
#endif
#if (TYPEC_PD_TYPE & TI_PD)

	case TI_PD :
		TiUcsiReset();
		break;
#endif
	}
}

/**
 * @brief Initializes the UCSI (USB Type-C Connector System Software Interface) for the detected PD (Power Delivery) type.
 *
 * This function selects the appropriate UCSI initialization routine based on the current System_Pd_type.
 * It supports multiple PD controller types (RTK_PD, IFX_PD, TI_PD), and calls the corresponding initialization
 * function for each type if enabled at compile time.
 *
 * @param pBuffer Pointer to a buffer used during initialization.
 * @return Always returns 0.
 *
 * @note The available PD types and their initialization routines are included conditionally based on the
 *       TYPEC_PD_TYPE compile-time configuration.
 */
UINT8 UcsiInit(UINT8 *pBuffer)
{
	switch (System_Pd_type)
	{
#if (TYPEC_PD_TYPE & RTK_PD)

	case RTK_PD :
		RtkUcsiInit(pBuffer);
		break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

	case IFX_PD :
		IfxUcsiInit(pBuffer);
		break;
#endif
#if (TYPEC_PD_TYPE & TI_PD)

	case TI_PD :
		TiUcsiInit(pBuffer);
		break;
#endif
	}

	return 0;
}

/**
 * @brief Executes the UCSI (USB Type-C Connector System Software Interface) run routine
 *        based on the current PD (Power Delivery) controller type.
 *
 * This function selects and calls the appropriate UCSI run function depending on the
 * value of the global variable `System_Pd_type`. The supported PD controller types
 * are RTK_PD, IFX_PD, and TI_PD, which are conditionally compiled based on the
 * TYPEC_PD_TYPE macro.
 *
 * - If RTK_PD is enabled and selected, calls RtkUcsiRunT1ms().
 * - If IFX_PD is enabled and selected, calls IfxUcsiRunT10ms().
 * - If TI_PD is enabled and selected, calls TiUcsiRunT10ms().
 *
 * The function assumes that the relevant macros and functions are defined elsewhere.
 */
void UcsiRunT10ms(void)
{
	switch (System_Pd_type)
	{
#if (TYPEC_PD_TYPE & RTK_PD)

	case RTK_PD :
		break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

	case IFX_PD :
		IfxUcsiRunT10ms();
		break;
#endif
#if (TYPEC_PD_TYPE & TI_PD)

	case TI_PD :
		TiUcsiRunT10ms();
		break;
#endif
	}
}
#endif

/**
 * @brief Executes a 1ms periodic task for the configured PD (Power Delivery) type.
 *
 * This function checks the current PD type configured in the system (System_Pd_type)
 * and calls the corresponding 1ms task handler for the detected PD type.
 * Supported PD types are RTK_PD, IFX_PD, and TI_PD, depending on the compile-time
 * configuration (TYPEC_PD_TYPE).
 *
 * The function uses conditional compilation to include only the relevant PD type
 * handlers based on the TYPEC_PD_TYPE macro.
 *
 * @note This function should be called every 1ms to ensure timely execution of PD tasks.
 */
void oem_pd_1ms(void)
{
	switch (System_Pd_type)
	{
#if (TYPEC_PD_TYPE & RTK_PD)

	case RTK_PD :
		RtkT1msTask();
		break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

	case IFX_PD :
		IfxT1msTask();
		break;
#endif
#if (TYPEC_PD_TYPE & TI_PD)

	case TI_PD :
		TiT1msTask();
		break;
#endif
	}
}

/**
 * @brief Executes a 5ms periodic task for the active PD (Power Delivery) controller.
 *
 * This function checks the current PD controller type (RTK_PD, IFX_PD, or TI_PD)
 * and calls the corresponding 5ms task handler function. The available PD types
 * and their handlers are included based on compile-time configuration macros.
 *
 * - RTK_PD: Calls RtkT5msTask() if enabled.
 * - IFX_PD: Calls IfxT5msTask() if enabled.
 * - TI_PD:  Calls TiT5msTask() if enabled.
 *
 * The function is intended to be called every 5ms as part of a periodic scheduler.
 */
void oem_pd_5ms(void)
{
	switch (System_Pd_type)
	{
#if (TYPEC_PD_TYPE & RTK_PD)

	case RTK_PD :
		RtkT5msTask();
		break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

	case IFX_PD :
		IfxT5msTask();
		break;
#endif
#if (TYPEC_PD_TYPE & TI_PD)

	case TI_PD :
		TiT5msTask();
		break;
#endif
	}
}

/**
 * @brief Executes a 10ms periodic task based on the current PD (Power Delivery) type.
 *
 * This function checks the global variable `System_Pd_type` and calls the corresponding
 * 10ms task handler for the detected PD type. The supported PD types and their handlers are:
 *   - RTK_PD: Calls `RtkT10msTask()`
 *   - IFX_PD: Calls `IfxT10msTask()`
 *   - TI_PD:  Calls `TiT10msTask()`
 *
 * The available PD types are determined at compile time by the `TYPEC_PD_TYPE` macro.
 */
void oem_pd_10ms_A(void)
{
	switch (System_Pd_type)
	{
#if (TYPEC_PD_TYPE & RTK_PD)

	case RTK_PD :
		RtkT10msTask();
		break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

	case IFX_PD :
		IfxT10msTask();
		break;
#endif
#if (TYPEC_PD_TYPE & TI_PD)

	case TI_PD :
		TiT10msTask();
		break;
#endif
	}
}

/**
 * @brief Executes periodic 10ms tasks for OEM Power Delivery (PD) handling.
 *
 * This function is called every 10ms (Task B) to perform necessary
 * operations related to USB Type-C Connector System Software Interface (UCSI),
 * if UCSI support is enabled. It invokes the UcsiRunT10ms() function to
 * handle UCSI-specific periodic tasks.
 *
 * @note The function body is conditionally compiled based on the UCSI_SUPPORT macro.
 */
void oem_pd_10ms_B(void)
{
#if (UCSI_SUPPORT)
	UcsiRunT10ms();
#endif
}

/**
 * @brief Periodic 100ms handler for PD (Power Delivery) alternate mode operations.
 *
 * This function is called every 100ms to handle HP (High Power) Alternate Mode operations
 * for all PD ports, if HP_ALT_MODE_SUPPORT is enabled. It iterates over all PD ports and
 * calls the handler for alternate mode. Additionally, if the system PD type is TI_PD and
 * TYPEC_PD_TYPE includes TI_PD, it also handles the alternate power button for each port.
 *
 * Conditional compilation is used to include or exclude functionality based on the
 * configuration macros:
 * - HP_ALT_MODE_SUPPORT: Enables HP Alternate Mode handling.
 * - TYPEC_PD_TYPE & TI_PD: Enables TI_PD specific handling.
 *
 * No parameters or return value.
 */
void oem_pd_100ms_A(void)
{
#if (HP_ALT_MODE_SUPPORT)
	UINT8 u8_pd_port;

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		PDHPAltModeHandlerT100ms(u8_pd_port);
	}

#if (TYPEC_PD_TYPE & TI_PD)

	if (System_Pd_type == TI_PD)
	{
		for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
		{
			PD_HPAltPwrBtnHandler(u8_pd_port);
		}
	}

#endif
#endif
}

/**
 * @brief Executes a 100ms periodic task based on the current PD (Power Delivery) type.
 *
 * This function checks the global variable `System_Pd_type` and calls the corresponding
 * 100ms task function for the detected PD type. The supported PD types and their
 * associated task functions are:
 *   - RTK_PD: Calls RtkT100msTask()
 *   - IFX_PD: Calls IfxT1000msTask()
 *   - TI_PD:  Calls TiT100msTask()
 *
 * The inclusion of each PD type is controlled by the TYPEC_PD_TYPE compile-time flag.
 *
 * @note Ensure that the appropriate PD type macros and task functions are defined
 *       and implemented for your platform.
 */
void oem_pd_100ms_B(void)
{
	switch (System_Pd_type)
	{
#if (TYPEC_PD_TYPE & RTK_PD)

	case RTK_PD :
		RtkT100msTask();
		break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

	case IFX_PD :
		IfxT1000msTask();
		break;
#endif
#if (TYPEC_PD_TYPE & TI_PD)

	case TI_PD :
		TiT100msTask();
		break;
#endif
	}
}

/**
 * @brief Handles a 500ms periodic check for PD (Power Delivery) workaround specific to IFX_PD type.
 *
 * This function implements a workaround for a PD interrupt issue where the interrupt remains low,
 * preventing the SUSC/B signal from being sent to the PCH. It checks if the system is using IFX_PD,
 * and if certain wake and connection status conditions are met. If the SUSB signal is not detected,
 * it increments a reset counter. Upon reaching a threshold, it issues a PD reset command, waits for
 * 50ms, triggers a power state transition, sets the auto power-on flag, and resets the counter.
 *
 * Conditional compilation is used to ensure this code is only included for IFX_PD configurations.
 */
void oem_pd_500ms_A(void)
{
#if (TYPEC_PD_TYPE & IFX_PD)

	if (System_Pd_type == IFX_PD)
	{
		/*
		 * PD workround : The PD interrupt will keep low, causing the SUSC/B
		 * signal of the PCH to not be sent
		 */
		if (IS_MASK_SET(u8SYS_WAKE_SOURCE, pwrbtn_wake) && (IS_MASK_SET(PD1_FAStatus, PORT_PARTNER_CONN_STATUS)))
		{
			if (!Read_SUSB())
			{
				u8PD_RST_Count2++;

				if (u8PD_RST_Count2 >= 4)
				{
					PD_Reset_CMD();
					DelayXms(50);
					Oem_TriggerS0S5(SC_CYP_PD_WA, TurnOffRVCC);
					u8EC_Auto_Power_On = 1;
					u8PD_RST_Count2 = 0;
				}
			}
		}
	}

#endif
}

/**
 * @brief Executes periodic 500ms tasks for PD (Power Delivery) alternate mode high resolution switching.
 *
 * This function checks if the system is in the S0 power state. If so, it selects the appropriate
 * Power Delivery (PD) controller type and sets the Alternate Mode High Resolution Mode for that controller.
 * The PD controller type is determined by the value of `System_Pd_type` and the compile-time configuration
 * of `TYPEC_PD_TYPE`. Supported controller types include TI_PD, IFX_PD, and RTK_PD.
 *
 * The corresponding function for each PD type is called:
 *   - TI_PD:  `TiSetPDAltModeHighResolutionModeT500ms()`
 *   - IFX_PD: `IfxSetPDAltModeHighResolutionModeT500ms()`
 *   - RTK_PD: `RtkSetPDAltModeHighResolutionModeT500ms()`
 *
 * This function is intended to be called every 500ms as part of a periodic task.
 */
void oem_pd_500ms_B(void)
{
	if (SystemIsS0)
	{
		switch (System_Pd_type)
		{
#if (TYPEC_PD_TYPE & TI_PD)

		case TI_PD :
			TiSetPDAltModeHighResolutionModeT500ms();
			break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

		case IFX_PD :
			IfxSetPDAltModeHighResolutionModeT500ms();
			break;
#endif
#if (TYPEC_PD_TYPE & RTK_PD)

		case RTK_PD :
			RtkSetPDAltModeHighResolutionModeT500ms();
			break;
#endif
		}
	}
}

/**
 * @brief Executes a 500ms periodic task based on the current PD (Power Delivery) type.
 *
 * This function checks the global variable `System_Pd_type` and, depending on its value,
 * calls the corresponding 500ms task function for the detected PD type. The supported PD types
 * and their associated tasks are conditionally compiled based on the `TYPEC_PD_TYPE` macro:
 *   - RTK_PD: Calls `RtkT500msTask()`
 *   - IFX_PD: Calls `IfxT500msTask()`
 *   - TI_PD:  Calls `TiT500msTask()`
 *
 * The function uses a switch-case structure and only includes cases for PD types enabled
 * at compile time.
 */
void oem_pd_500ms_C(void)
{
	switch (System_Pd_type)
	{
#if (TYPEC_PD_TYPE & RTK_PD)

	case RTK_PD :
		RtkT500msTask();
		break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

	case IFX_PD :
		IfxT500msTask();
		break;
#endif
#if (TYPEC_PD_TYPE & TI_PD)

	case TI_PD :
		TiT500msTask();
		break;
#endif
	}
}

/**
 * @brief Executes periodic 1-second tasks related to Power Delivery (PD) handling.
 *
 * This function is intended to be called every second. It performs the following actions:
 * - If TI PD support is enabled and the system PD type is TI_PD, it decrements the PD switch LED delay timer.
 * - If PD DisplayPort (DP) device notification is supported, it calls the notification handler.
 * - If Realtek automatic BBR (Battery Backup Restore) is supported, it decrements the auto BBR delay timer.
 *   When the delay timer reaches zero, it sets the BBR enable mask for both PD ports and updates the BBR control flag.
 *
 * Conditional compilation is used to include or exclude functionality based on defined macros:
 * - TYPEC_PD_TYPE & TI_PD: TI PD support
 * - SUPPORT_PD_DP_DEVICE_NOTIFY: PD DP device notification support
 * - SUP_RTK_AUTO_BBR: Realtek auto BBR support
 */
void oem_pd_1Sec_A(void)
{
#if (TYPEC_PD_TYPE & TI_PD)

	if (System_Pd_type == TI_PD)
	{
		if (u8PDSwitch_LED_DelayTimer != 0)
		{
			u8PDSwitch_LED_DelayTimer--;
		}
	}

#endif
#ifdef SUPPORT_PD_DP_DEVICE_NOTIFY
	PD_DP_DEVICE_NOTIFY();
#endif
#ifdef SUP_RTK_AUTO_BBR

	if (u8Auto_BBR_Delay != 0)
	{
		u8Auto_BBR_Delay--;

		if (u8Auto_BBR_Delay == 0)
		{
			SET_MASK(asPDDataS[PD_Port1].FlowVar[1], rtSet_BBR_en);
			SET_MASK(asPDDataS[PD_Port2].FlowVar[1], rtSet_BBR_en);
			u8PD_BBR_Ctrl = 1;
		}
	}

#endif
}

/**
 * @brief Handles 1-second periodic tasks for Power Delivery (PD) operations.
 *
 * This function is intended to be called every second. It decrements the PD service done timer
 * (`u8PD_SrvDone_Time`) if it is not zero. Additional code (currently disabled with `#if 0`)
 * handles the countdown and enabling of the PD port after a specified delay, including checks
 * for specific PD types and event states.
 *
 * Note: Some functionality is conditionally compiled and currently disabled.
 */
void oem_pd_1Sec_B(void)
{
	if (u8PD_SrvDone_Time != 0)
	{
		u8PD_SrvDone_Time--;
	}

#if 0	// NLX

	if (u8PD_PortEnable_Count != 0)
	{
		u8PD_PortEnable_Count--;

		if (u8PD_PortEnable_Count==0)
		{
#if (TYPEC_PD_SUPPORT && (TYPEC_PD_TYPE & IFX_PD))

			if (System_Pd_type == IFX_PD)
			{
				if (u8PD_DoProc == OEM_PD_EVENT_IDLE)
				{
					if (IS_MASK_CLEAR(u8TypeC_Port_Enable,AlreadyEnable1))
					{
						u8PD_DoProc = OEM_Enable_PORTAll;
						SET_MASK(u8TypeC_Port_Enable,AlreadyEnable1);
					}
				}
			}

#endif //Support_CCG4
		}
	}

#endif
}

/**
 * @brief Checks if any PD (Power Delivery) interrupt is active.
 *
 * This function checks the status of PD1 and, if applicable, PD2 interrupt lines.
 * Additionally, if the system PD type is RTK_PD, it checks for RTK PD port interrupts.
 *
 * @return UINT8 Returns 1 if any PD interrupt is active, otherwise returns 0.
 */
UINT8 Is_Pd_Int_Active(void)
{
	UINT8 ret = 0;

	if (IS_PD1_IRQ_ASSERT())
	{
		ret = 0x01;
	}

#if (PD_PortAll > 1)

	if (IS_PD2_IRQ_ASSERT())
	{
		ret = 0x01;
	}

#endif
#if (TYPEC_PD_TYPE & RTK_PD)

	if (System_Pd_type == RTK_PD)
	{
		if (u8RtkPD_Port_Int)
		{
			ret = 1;
		}
	}

#endif
	return ret;
}

/**
 * @brief Checks if any PD (Power Delivery) port is enabled.
 *
 * This function checks the status of PD ports (PD_Port1 and, if available, PD_Port2)
 * to determine if at least one port is enabled. It returns 1 if any port is enabled,
 * otherwise returns 0.
 *
 * @return UINT8 Returns 1 if any PD port is enabled, 0 otherwise.
 */
UINT8 Is_Pd_Port_Enable(void)
{
	UINT8 ret = 0;

	if (IS_MASK_SET(asPDDataS[PD_Port1].Status3, Pd_PortEnable))
	{
		ret = 1;
	}

#if (PD_PortAll > 1)

	if (IS_MASK_SET(asPDDataS[PD_Port2].Status3, Pd_PortEnable))
	{
		ret = 1;
	}

#endif
	return ret;
}

/**
 * @brief Checks if any PD (Power Delivery) port is power source.
 *
 * This function checks the status of PD ports (PD_Port1 and, if available, PD_Port2)
 * to determine if at least one port is power source. It returns 1 if any port is power source,
 * otherwise returns 0.
 *
 * @return UINT8 Returns 1 if any PD port is power source, 0 otherwise.
 */
UINT8 Is_Pd_Port_PowerSource(void)
{
	UINT8 ret = 0;

	if (IS_MASK_SET(asPDDataS[PD_Port1].Status3, Pd_PowerSource))
	{
		ret = 1;
	}

#if (PD_PortAll > 1)

	if (IS_MASK_SET(asPDDataS[PD_Port2].Status3, Pd_PowerSource))
	{
		ret = 1;
	}

#endif
	return ret;
}

/**
 * @brief Checks if Power Delivery (PD) processing is ongoing for the specified port.
 *
 * This function determines whether PD processing is currently active on the given port,
 * depending on the system PD type (RTK_PD, IFX_PD, or TI_PD). It calls the appropriate
 * handler function based on the PD type, or returns 0 if not applicable.
 *
 * @param portID The identifier of the port to check.
 * @return UINT8 Returns 1 if PD processing is ongoing for the specified port, 0 otherwise.
 */
UINT8 Is_Pd_Processing(UINT8 portID)		// NEED TO CHECK 0521
{
	UINT8 in_process = 0;

	switch (System_Pd_type)
	{
#if (TYPEC_PD_TYPE & RTK_PD)

	case RTK_PD :
		in_process = is_rt_pd_process(portID);
		break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

	case IFX_PD :
		in_process = 0;
		break;
#endif
#if (TYPEC_PD_TYPE & TI_PD)

	case TI_PD :
		in_process = is_ti_pd_process(portID);
		break;
#endif
	}

	return in_process;
}

/**
 * @brief Initializes the Power Delivery (PD) hardware during system power-on.
 *
 * This function selects the appropriate PD initialization routine based on the
 * current System_Pd_type and the enabled PD types at compile time. It supports
 * multiple PD controller types (RTK_PD, IFX_PD, TI_PD) and calls the corresponding
 * initialization function for the detected PD type.
 *
 * The available PD types are determined by the TYPEC_PD_TYPE macro and the
 * corresponding compile-time flags.
 *
 * No parameters.
 * No return value.
 */
void oem_pd_power_on_init(void)
{
	switch (System_Pd_type)
	{
#if (TYPEC_PD_TYPE & RTK_PD)

	case RTK_PD :
		RtkPDPowerOnInit();
		break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

	case IFX_PD :
		IfxPDPowerOnInit();
		break;
#endif
#if (TYPEC_PD_TYPE & TI_PD)

	case TI_PD :
		TiPDPowerOnInit();
		break;
#endif
	}
}

/**
 * @brief Handles the transition of the system power state from S5 (soft off) to S0 (working).
 *
 * This function performs various actions depending on the PD (Power Delivery) controller type and feature support:
 * - For TI PD controllers with alternate mode support, it synchronizes the power LED status for all PD ports.
 * - For RTK PD controllers (if enabled), it may set reconnection flags based on battery status and state of charge.
 * - If EPR (Extended Power Range) change support is enabled, it sets the appropriate flags to indicate EPR support.
 * - For RTK PD controllers, it initializes the power state delay counter.
 * - If RTK auto BBR (Battery Backup Restore) is supported, it sets the auto BBR delay to 60 seconds.
 *
 * The function uses conditional compilation to include or exclude code based on build-time configuration macros.
 */
void oem_pd_S5ToS0(void)
{
#if ((TYPEC_PD_TYPE & TI_PD) && HP_ALT_MODE_SUPPORT)
	UINT8 u8_pd_port;

	if (System_Pd_type == TI_PD)
	{
		for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
		{
			Hook_SyncPWRLED_Status(u8_pd_port, HOOK_at_S0);
		}
	}

#endif
#if 0 //(TYPEC_PD_TYPE & RTK_PD) // RTK PD WA
	UINT8 u8_pd_port;

	if (System_Pd_type == RTK_PD)
	{
		if (IS_MASK_SET(u8BAT1_STATUS,bat_in) && IS_MASK_SET(u8BAT1_MISC3,bat1_valid)
				&& (u8BAT1_RSOC_L >= 3))
		{
			for (u8_pd_port=0 ; u8_pd_port<PD_PortAll ; u8_pd_port++)
			{
				SET_MASK(asPDDataS[u8_pd_port].FlowVar[1],rtSet_reconnector);
			}
		}
	}

#endif
#if (SUPPORT_EPR_CHANGE)
	SET_MASK(PD_MISC2, PD_Set_Sup_EPR);
	SET_MASK(PD_MISC2, PD_Set_Sup_EPR2);
#endif
#if (TYPEC_PD_TYPE & RTK_PD)

	if (System_Pd_type == RTK_PD)
	{
		u8RtkPD_PWRSTATE_DlyCNT = PWRSTATE_DlyMAXCNT;
	}

#endif
#ifdef SUP_RTK_AUTO_BBR
	u8Auto_BBR_Delay = 60; // 60s 1min
#endif //SUP_RTK_AUTO_BBR
}

/**
 * @brief Handles the transition of the system from S3 (suspend to RAM) to S0 (working) state for PD (Power Delivery) controllers.
 *
 * This function performs necessary actions when the system resumes from S3 to S0, depending on the type of PD controller in use.
 * - For TI PD controllers (when TYPEC_PD_TYPE & TI_PD and HP_ALT_MODE_SUPPORT are enabled):
 *   - Iterates through all PD ports and synchronizes the power LED status to S0 state.
 *   - If AMD_MODERN_STANDBY_S3 is defined and certain UCSI CCI bytes are set, triggers a UCSI alert operation.
 * - For RTK PD controllers (when TYPEC_PD_TYPE & RTK_PD is enabled):
 *   - Sets the RTK PD power state delay counter to its maximum value if the current PD type is RTK_PD.
 */
void oem_pd_S3ToS0(void)
{
#if ((TYPEC_PD_TYPE & TI_PD) && HP_ALT_MODE_SUPPORT)
	UINT8 u8_pd_port;

	if (System_Pd_type == TI_PD)
	{
		for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
		{
			Hook_SyncPWRLED_Status(u8_pd_port, HOOK_at_S0);
		}

#ifdef AMD_MODERN_STANDBY_S3

		if (pPPM.pUCSI->unCCI.byte[3] || pPPM.pUCSI->unCCI.byte[0])
		{
			ucsi_opm_set_alert();
		}

#endif
	}

#endif
#if (TYPEC_PD_TYPE & RTK_PD)

	if (System_Pd_type == RTK_PD)
	{
		u8RtkPD_PWRSTATE_DlyCNT = PWRSTATE_DlyMAXCNT;
	}

#endif
}

/**
 * @brief Handles the transition from S0 (working) to S5 (soft off) power state for PD (Power Delivery) controllers.
 *
 * This function performs necessary actions when the system transitions from S0 to S5 state,
 * depending on the PD controller type and feature support:
 * - For TI PD controllers with HP_ALT_MODE_SUPPORT, it synchronizes the power LED status for all PD ports.
 * - If EPR (Extended Power Range) change is supported, it sets the relevant EPR support flags.
 * - For RTK PD controllers, it initializes the power state delay counter.
 *
 * Conditional compilation is used to include/exclude code based on build-time configuration macros.
 */
void oem_pd_S0ToS5(void)	// NEED TO CHECK 0521
{
#if ((TYPEC_PD_TYPE & TI_PD) && HP_ALT_MODE_SUPPORT)
	UINT8 u8_pd_port;

	if (System_Pd_type == TI_PD)
	{
		for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
		{
			Hook_SyncPWRLED_Status(u8_pd_port, HOOK_at_S4S5);
		}
	}

#endif
#if (SUPPORT_EPR_CHANGE)
	SET_MASK(PD_MISC2, PD_Set_Sup_EPR);
	SET_MASK(PD_MISC2, PD_Set_Sup_EPR2);
#endif
#if (TYPEC_PD_TYPE & RTK_PD)

	if (System_Pd_type == RTK_PD)
	{
		u8RtkPD_PWRSTATE_DlyCNT = PWRSTATE_DlyMAXCNT;
	}

#endif
}

/**
 * @brief Handles the transition of the system from S0 (working) to S3 (sleep) state for PD (Power Delivery) controllers.
 *
 * This function performs necessary actions when the system enters the S3 power state, depending on the type of PD controller in use.
 * - For TI PD controllers (when TYPEC_PD_TYPE & TI_PD is true, and HP_ALT_MODE_SUPPORT and HP_S3_PWRLED_DIM are enabled):
 *   - Iterates through all PD ports and synchronizes the power LED status to indicate S3 state.
 * - For RTK PD controllers (when TYPEC_PD_TYPE & RTK_PD is true):
 *   - Sets a delay counter for the RTK PD power state transition.
 *
 * Conditional compilation is used to include code specific to the PD controller type and hardware platform.
 */
void oem_pd_S0ToS3(void)
{
#if ((TYPEC_PD_TYPE & TI_PD) && HP_ALT_MODE_SUPPORT && HP_S3_PWRLED_DIM)
	UINT8 u8_pd_port;

	if (System_Pd_type == TI_PD)
	{
		for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
		{
			Hook_SyncPWRLED_Status(u8_pd_port, HOOK_at_S3);
		}
	}

#endif
#if (TYPEC_PD_TYPE & RTK_PD)

	if (System_Pd_type == RTK_PD)
	{
		u8RtkPD_PWRSTATE_DlyCNT = PWRSTATE_DlyMAXCNT;
	}

#endif
}

/**
 * @brief Handles the transition from S0 to S0iX power states for PD (Power Delivery) ports.
 *
 * This function performs necessary actions when the system transitions from the S0 (fully on)
 * to S0iX (low-power idle) state, specifically for systems with HP Alternate Mode support.
 * For each PD port, it calls the alternate mode handler. If the system PD type is TI_PD,
 * it also synchronizes the power LED status for each PD port.
 *
 * Conditional compilation is used to include or exclude functionality based on the
 * HP_ALT_MODE_SUPPORT and TYPEC_PD_TYPE macros.
 */
void oem_pd_S0ToS0iX(void)
{
#if(HP_ALT_MODE_SUPPORT)
	UINT8 u8_pd_port;

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		PDHPAltModeHandlerT100ms(u8_pd_port);
	}

#if (TYPEC_PD_TYPE & TI_PD)

	if (System_Pd_type == TI_PD)
	{
		for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
		{
			Hook_SyncPWRLED_Status(u8_pd_port, HOOK_at_S3);
		}
	}

#endif
#endif
}

/**
 * @brief Handles the transition from S0iX low-power state to S0 active state for PD (Power Delivery) ports.
 *
 * This function is only compiled if both TI_PD and HP_ALT_MODE_SUPPORT are enabled in TYPEC_PD_TYPE.
 * It checks if the current PD type is TI_PD, and if so, iterates through all PD ports,
 * synchronizing the power LED status for each port to indicate the S0 state.
 *
 * @note Relies on the global variable System_Pd_type and the macro PD_PortAll.
 * @note Calls Hook_SyncPWRLED_Status for each PD port.
 */
void oem_pd_S0iXToS0(void)
{
#if ((TYPEC_PD_TYPE & TI_PD) && HP_ALT_MODE_SUPPORT)
	UINT8 u8_pd_port;

	if (System_Pd_type == TI_PD)
	{
		for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
		{
			Hook_SyncPWRLED_Status(u8_pd_port, HOOK_at_S0);
		}
	}

#endif
}

/**
 * @brief Handles the transition from Sx (sleep) to S0 (active) power state for PD (Power Delivery).
 *
 * This function checks if the system PD type is TI_PD. If so, it iterates over all PD ports and
 * performs BC1.2 detection using TiCheck_PD_BC12 for each port. After checking all ports, it sets
 * the system status to PD using TiSetSystemStatusToPD.
 *
 * The function is only compiled if TYPEC_PD_TYPE includes TI_PD.
 */
void oem_pd_SXToS0(void)
{
#ifdef AMD_MODERN_STANDBY_S3
	OEM_MonitorUSBPS();
#endif
#if (TYPEC_PD_TYPE & TI_PD)
	UINT8 u8_pd_port;

	if (System_Pd_type == TI_PD)
	{
		for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
		{
			TiCheck_PD_BC12(u8_pd_port);
		}
	}

	TiSetSystemStatusToPD();
#endif
}

/**
 * @brief Handles the transition from S0 (working) power state to SX (sleep) state for PD (Power Delivery).
 *
 * This function checks if the system PD type is TI_PD and, if so, iterates over all PD ports to perform
 * BC1.2 detection using TiCheck_PD_BC12 for each port. After checking all ports, it sets the system status
 * to PD using TiSetSystemStatusToPD.
 *
 * The function is only compiled if TYPEC_PD_TYPE includes TI_PD.
 */
void oem_pd_S0ToSX(void)
{
#ifdef AMD_MODERN_STANDBY_S3
	OEM_MonitorUSBPS();
#endif
#if (TYPEC_PD_TYPE & TI_PD)
	UINT8 u8_pd_port;

	if (System_Pd_type == TI_PD)
	{
		for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
		{
			TiCheck_PD_BC12(u8_pd_port);
		}
	}

	TiSetSystemStatusToPD();
#endif
}

#ifdef SUPPORT_PD_DP_DEVICE_NOTIFY
/**
 * @brief Notifies the system of DisplayPort (DP) device connection or disconnection events on all PD ports.
 *
 * This function checks if the system is in the S0 state and the ACPI OS is present. For each PD port,
 * it verifies if the port is connected and if its data status matches any of the following:
 * DP, Thunderbolt (TBT), USB4, or HPD (Hot Plug Detect). If a DP device is newly connected or disconnected,
 * it updates the device status mask and triggers a corresponding ECQ event.
 *
 * The function ensures that the system is notified only when there is a change in the DP device connection status.
 */
void PD_DP_DEVICE_NOTIFY(void)
{
	UINT8 i;

	if ((SystemIsS0) && IS_MASK_SET(u8SYS_MISC1, acpi_os))
	{
		for (i = 0 ; i < PD_PortAll ; i++)
		{
			if (IS_MASK_SET(asPDDataS[i].Status1,PdPortConnect)
					&& (IS_MASK_SET(asPDDataS[i].DataStat, PdData_DP)
						|| IS_MASK_SET(asPDDataS[i].DataStat, PdData_TBT)
						|| IS_MASK_SET(asPDDataS[i].DataStat, PdData_USB4)
						|| IS_MASK_SET(asPDDataS[i].DataStat, PdData_HPD))
			   )
			{
				if (IS_MASK_CLEAR(u8PD_DEVICE, (PD_Port_1_DP << i)))
				{
					SET_MASK(u8PD_DEVICE, (PD_Port_1_DP << i));
					//ECQEvent(Q_PD_DP_DEVICE, SCIMODE_NORMAL);
					u8PD_DP_Notify_Delay = 30;	/* 3 sec */
				}
			}
			else
			{
				if (IS_MASK_SET(u8PD_DEVICE, (PD_Port_1_DP << i)))
				{
					CLEAR_MASK(u8PD_DEVICE, (PD_Port_1_DP << i));
					ECQEvent(Q_PD_DP_DEVICE, SCIMODE_NORMAL);
					u8PD_DP_Notify_Delay = 0;
				}
			}
		}
	}
}
#endif	/* end of (SUPPORT_PD_DP_DEVICE_NOTIFY) */
#endif

