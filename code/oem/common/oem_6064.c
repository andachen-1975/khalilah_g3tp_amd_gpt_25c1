/*
 * TITLE: OEM_6064.C - OEM command service on KBC channel (PORT 60/64)
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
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
#define DEBUG_KB6064            FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_KB6064)
	#define KB6064_RamDebug(x)      RamDebug(x)
#else
	#define KB6064_RamDebug(x)      {}
#endif

/*
 * Capture I/O Port 60H data for debug
 */
void Hook_60PortDebug(void)
{
	KB6064_RamDebug(0x60);
	KB6064_RamDebug(KBHIData);
#ifdef UART_DEBUG
	TxMsg_IO(0x60,KBHIData);
#endif
}

/*
 * Capture I/O Port 64H command for debug
 */
void Hook_64PortDebug(void)
{
	KB6064_RamDebug(0x64);
	KB6064_RamDebug(KBHICmd);
#ifdef UART_DEBUG
	TxMsg_IO(0x64,KBHICmd);
#endif
#if (EC_ITPD_WAKE_DEBUG)

	/* TPD lose function test ++> */
	if (TPACKCounter!=0)
	{
		KB6064_RamDebug(0xA5);   	/* just for hint */
		KB6064_RamDebug(0xA5);     	/* just for hint */
		KB6064_RamDebug(KBHICmd); 	/* get new cmd when TP still has data not return */
	}

	/* TPD lose function test <++ */
#endif
}

/**
 * @brief Handles the KBC (Keyboard Controller) command 0x55 (Enable ITE Scatch ROM)
 *
 * This function performs the following actions:
 * 1. Sends debug data (0x60 and 0x55) to the KB6064 RAM for debugging purposes.
 * 2. Enables the scratch ROM.
 * 3. Sends a response (0xFA) to the host to indicate successful execution.
 *
 * @note This function is specific to the KB6064 keyboard controller.
 */
void KBC_Cmd_55(void)
{
	KB6064_RamDebug(0x60);
	KB6064_RamDebug(0x55);
	/* enable scatch ROM */
	Data_To_Host(0xFA);
}

/**
 * @brief Handles the KBC (Keyboard Controller) command 0x94 (AMI BIOS Flash Utility)
 *
 * This function performs specific operations related to the KBC command 0x94.
 * It includes debugging operations and a RAM programming step for AMI BIOS
 * flash utility support.
 *
 * @note The function interacts with the KB6064 RAM debug and programming
 *       mechanisms.
 *
 * Operations:
 * - Sends debug data (0x60 and 0x94) to the KB6064 RAM debug interface.
 * - Executes a RAM programming operation with the provided parameters.
 *
 * @param None
 * @return None
 */
void KBC_Cmd_94(void)
{
	KB6064_RamDebug(0x60);
	KB6064_RamDebug(0x94);
	RamProgram(0x64, FlashBIOS);	/* For AMI BISO flash utility */
}

/**
 * @brief Handles the KBC command 0x97.
 *
 * This function sets up the handling of the KBC command 0x97 by preparing
 * the necessary data for further processing.
 */
void KBC_Cmd_97(void)
{
	SetHandleCmdData(1);
}

/**
 * @brief Handles the data associated with KBC command 0x97.
 *
 * This function processes the data for KBC command 0x97. It includes
 * functionality to enable or disable the touchpad, control the touchpad
 * LED, and manage keyboard backlight events. The specific behavior is
 * determined by the data received with the command.
 *
 * @note Some sections of the code are conditionally compiled and may be
 *       disabled using preprocessor directives.
 *
 * Data values and their corresponding actions:
 * - 0x01: Disable the touchpad (conditionally compiled).
 * - 0x02: Enable the touchpad (conditionally compiled).
 * - 0x03: Reserved for future use.
 * - 0x04: Enable keyboard backlight and reset timeout.
 * - 0x05: Disable keyboard backlight.
 * - Default: No action.
 */
void KBC_Cmd_97Data(void)
{
	switch (KBHIData)
	{
	case 0x01:	/* Disable TPD */
#if 0
		SET_MASK(u8POWER_FLAG3,touchpad_disable);
		TP_LED_ON();              		/* Touchpad is disabled */
		KB6064_RamDebug(0x60);
		KB6064_RamDebug(0x97);
		KB6064_RamDebug(0x11);
#endif
		break;

	case 0x02:	/* Enable TPD */
#if 0
		CLEAR_MASK(u8POWER_FLAG3,touchpad_disable);
		TP_LED_OFF();               	/* Touchpad is enabled */
		KB6064_RamDebug(0x60);
		KB6064_RamDebug(0x97);
		KB6064_RamDebug(0x22);
#endif
		break;

	case 0x03:
		break;

	case 0x04:
		SET_MASK(u8KBLed_Event,TP_work_onoff);
		CLEAR_MASK(u8KBLed_Event,KB_BL_OFF_BY_Timeout);
		u8KBLed_Timer = 0;
		break;

	case 0x05:
		CLEAR_MASK(u8KBLed_Event,TP_work_onoff);
		break;

	default:
		break;
	}
}

/**
 * @brief Handles the KBC (Keyboard Controller) command 0xB4 (Phoenix BIOS flash utility)
 *
 * This function performs a series of operations related to the KBC command 0xB4.
 * It includes debugging and programming operations using specific RAM and Flash BIOS functions.
 *
 * @note This function appears to interact with hardware or low-level firmware components.
 *       Ensure proper understanding of the underlying hardware before making modifications.
 *
 * Operations:
 * - Logs debug information with the values 0x60 and 0xB4.
 * - Executes a RAM programming operation with the value 0x64 and the FlashBIOS function.
 */
void KBC_Cmd_B4(void)
{
	KB6064_RamDebug(0x60);
	KB6064_RamDebug(0xB4);
	RamProgram(0x64, FlashBIOS);
}

/**
 * @brief Handles the KBC (Keyboard Controller) command 0xD8 (Phoenix BIOS flash utility)
 *
 * This function performs the following operations:
 * 1. Logs debug information for the KBC command 0x60 and 0xD8.
 * 2. Activates both fan1 and fan2 to full speed.
 * 3. Executes a RAM programming operation with the specified parameters.
 *
 * @note This function appears to be specific to a hardware implementation
 *       and interacts with low-level components such as fans and RAM.
 */
void KBC_Cmd_D8(void)
{
	KB6064_RamDebug(0x60);
	KB6064_RamDebug(0xD8);
	Fan1FullOn();
	Fan2FullOn();
	RamProgram(0x64, FlashBIOS);
}

/**
 * @brief Handles the KBC (Keyboard Controller) command 0xDD (Phoenix ESCD flash utility)
 *
 * This function performs the following operations:
 * 1. Sends debug information with the values 0x60 and 0xDD to the KB6064 RAM debugger.
 * 2. Turns off the DNBSW (presumably a switch or signal).
 * 3. Sets the PSW (Power Switch) timer to the predefined value `T_PSWOFF`.
 * 4. Executes the `RamProgram` function with the parameters 0x64 and `UpdateESCD`.
 *
 * @note Ensure that the KB6064 RAM debugger and related hardware components
 *       are properly initialized before calling this function.
 */
void KBC_Cmd_DD(void)
{
	KB6064_RamDebug(0x60);
	KB6064_RamDebug(0xDD);
	DNBSWON_OFF();
	u16PSW_Timer = T_PSWOFF;
	RamProgram(0x64, UpdateESCD);
}

/**
 * @brief Handles the KBC (Keyboard Controller) command E3. (Get AC/Battery status)
 *
 * This function retrieves the status of Battery 1 using the `GetBat1Status()`
 * function and sends the response as keyboard data using the `ResponseKBData()` function.
 *
 * @note Ensure that the `GetBat1Status()` and `ResponseKBData()` functions are
 * properly implemented and accessible for this function to work correctly.
 */
void KBC_Cmd_E3(void)
{
	ResponseKBData(GetBat1Status());
}

/**
 * @brief Handles the KBC (Keyboard Controller) command 0xE8. (Audio active)
 *
 * This function performs the following actions:
 * 1. Logs debug information with the values 0x64 and 0xE8 using the KB6064_RamDebug function.
 * 2. Turns off the volume mute functionality by calling the VOLMUTE_OFF macro or function.
 *
 * @note Ensure that the KB6064_RamDebug and VOLMUTE_OFF functions/macros are properly defined
 *       and implemented before using this function.
 */
void KBC_Cmd_E8(void)
{
	KB6064_RamDebug(0x64);
	KB6064_RamDebug(0xE8);
	VOLMUTE_OFF();
}

/**
 * @brief Handles the KBC (Keyboard Controller) command E9. (Audio shutdown)
 *
 * This function is responsible for executing the specific behavior
 * associated with the E9 command, which in this case activates the
 * volume mute functionality by calling the `VOLMUTE_ON()` function.
 *
 * @note Ensure that the `VOLMUTE_ON()` function is properly defined
 *       and implemented to avoid unexpected behavior.
 */
void KBC_Cmd_E9(void)
{
	VOLMUTE_ON();
}

/**
 * @brief Handles specific commands sent to the 60h port of the keyboard controller.
 *
 * This function processes the input data received from the keyboard controller's
 * 60h port and executes the corresponding command based on the data value.
 * KBHIStep !=0x00 is necssary
 *
 * @param KBCData The data received from the keyboard controller's 60h port.
 *                - 0x97: Calls the `KBC_Cmd_97Data` function to handle the specific command.
 *                - Default: No action is taken.
 */
void Hook_60Port(UINT8 KBCData)
{
	switch (KBCData)
	{
#ifndef SUP_KBC_TIMING_V03

	case 0x97:
		KBC_Cmd_97Data();
		break;
#endif

	default:
		break;
	}
}

/**
 * @brief Handles KBC (Keyboard Controller) commands by executing the corresponding function
 *        based on the provided command byte.
 *
 * @param KBCCmd The command byte received from the keyboard controller.
 *               The function executes specific actions for the following command values:
 *               - 0x55: Calls KBC_Cmd_55()
 *               - 0x94: Calls KBC_Cmd_94()
 *               - 0x97: Calls KBC_Cmd_97()
 *               - 0xB4: Calls KBC_Cmd_B4()
 *               - 0xD8: Calls KBC_Cmd_D8()
 *               - 0xDD: Calls KBC_Cmd_DD()
 *               - 0xE3: Calls KBC_Cmd_E3()
 *               - 0xE8: Calls KBC_Cmd_E8()
 *               - 0xE9: Calls KBC_Cmd_E9()
 *               For any other command value, no action is performed.
 */
void Hook_64Port(BYTE KBCCmd)
{
	switch (KBCCmd)
	{
	case 0x55:
		KBC_Cmd_55();
		break;

	case 0x94:
		KBC_Cmd_94();
		break;
#ifndef SUP_KBC_TIMING_V03

	case 0x97:
		KBC_Cmd_97();
		break;
#endif

	case 0xB4:
		KBC_Cmd_B4();
		break;

	case 0xD8:
		KBC_Cmd_D8();
		break;

	case 0xDD:
		KBC_Cmd_DD();
		break;

	case 0xE3:
		KBC_Cmd_E3();
		break;

	case 0xE8:
		KBC_Cmd_E8();
		break;

	case 0xE9:
		KBC_Cmd_E9();
		break;

	default:
		break;
	}
}

#if (HOST_OBF_WA)
/**
 * @brief Resets the Keyboard Controller (KBC) module.
 *
 * (OBF WA) when HOST hang not to access OBF data or KBC module not
 * clear OBF after HOST access. EC will reset KBC module and peripherial
 *
 * This function performs a reset operation on the KBC module by setting the
 * appropriate reset control bit, introducing a series of no-operation (NOP)
 * instructions to ensure proper timing, and disabling the KBC IRQ. It also
 * configures the KBC Host Interface Control Register and increments the
 * host output buffer reset timer.
 *
 * @note The function directly manipulates hardware registers, so it should
 *       be used with caution to avoid unintended side effects.
 */
void ResetKBCModule(void)
{
	RSTC1 = BIT4;
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	/* Disable KBC IRQ */
	KBIRQR = 0x00;
	KBHICR = (BIT3+BIT6);
	u8HOST_OBF_RST_TIMER ++;
}

/**
 * @brief Monitors the Host Output Buffer Full (OBF) status and performs necessary actions.
 *
 * This function checks the system's power state and ACPI mode, and monitors the Host OBF status.
 * If certain conditions are met, it performs actions such as clearing the keyboard buffer,
 * resetting the keyboard controller module, and handling keyboard or mouse data.
 *
 * @details
 * - The function operates only when the system is in S0 state and ACPI mode is enabled.
 * - It checks the OBF and Input Buffer Full (IBF) flags in the keyboard controller status register.
 * - If the OBF flag is set and the IBF flag is clear, it increments a timer to track the duration
 *   of the OBF condition.
 * - If the timer exceeds 10 seconds (100 iterations of 100ms), it resets the timer and retries
 *   up to 50 times to clear the OBF condition by:
 *   - Clearing the keyboard buffer.
 *   - Resetting the keyboard controller module.
 *   - Updating the system flag in the status register based on the `Ccb42_SYS_FLAG`.
 *   - Handling keyboard data if the keyboard is enabled and interrupts are allowed.
 *   - (Commented out) Handling mouse data if the touchpad is I2C type and mouse driver is active.
 * - If the OBF condition is not met, the timer is reset to 0.
 *
 * @note The function includes commented-out code for handling mouse data, which is currently disabled.
 *
 * @remarks
 * - The timing and retry logic are based on 100ms intervals and a maximum of 50 retries.
 */
void MonitorHostOBF(void)		// NEED TO CHECK
{
	if ((SystemIsS0) && IS_MASK_SET(u8SYS_MISC1,acpi_os))
	{
		/* system in S0 and ACPI mode */
		if (IS_MASK_SET(KBHISR,OBF) && IS_MASK_CLEAR(KBHISR,P_IBF))
		{
			/* OBF and IBE */
			if (++u8HOST_OBF_CHK_TIMER > 100)
			{
				/* 10 seconds, 100ms time based */
				u8HOST_OBF_CHK_TIMER = 0x00;

				if (u8HOST_OBF_RST_TIMER < 50)
				{
					/* Re-try 50 time */
					Clear_Key();
					ResetKBCModule();

					if (Ccb42_SYS_FLAG)
					{
						/* Put system flag bit in Status Reg. */
						SET_MASK(KBHISR, SYSF);
					}
					else
					{
						CLEAR_MASK(KBHISR, SYSF);
					}

					if (IS_MASK_SET(KBHISR, KEYL))
					{
						/* Keyboard data */
						if ((Ccb42_DISAB_KEY==0) && (Ccb42_INTR_KEY))
						{
							SET_MASK(KBHICR, OBFKIE);
							SET_MASK(KBHISR, KEYL);
							GENIRQ=1;
						}
					}

					/* Touchpad is I2C Type */
					//else
					//{
					/* Mouse data */
					//	if ((MouseDriverIn == 1)
					//			&& (Ccb42_DISAB_AUX == 0)
					//			&& (Ccb42_INTR_AUX))
					//	{
					//		ResetMSPendingData();
					//		/* Reset command */
					//		Send2Port((Main_MOUSE_CHN - 1), 0xFF, SendCmdToMS);
					//	}
					//}
				}
			}
		}
		else
		{
			u8HOST_OBF_CHK_TIMER = 0x00;
		}
	}
}
#endif

/**
 * @brief Hook function to handle keyboard commands.
 *
 * This function is a placeholder for handling keyboard controller commands.
 * It is currently empty and can be implemented as needed.
 *
 * @param kbcmd The keyboard command byte to be processed from port 60H
 */
void Hook_Keyboard_Cmd(BYTE kbcmd)
{
}

/**
 * @brief Hook function for handling keyboard command parameters.
 *
 * This function is intended to process or handle a keyboard command parameter.
 * The implementation is currently empty and can be customized as needed.
 *
 * @param kbcmdp The keyboard command parameter of type BYTE.
 * for example keyboard command (0xED, 0xF0, 0xF3)
 */
void Hook_Keyboard_Cmd_Parameter(BYTE kbcmdp)
{
}

