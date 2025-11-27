/*
 * TITLE: OEM_POWER.C - power sequence function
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
 * Local Parameter Definition
 */
#define DEBUG_POWERSTEP             FALSE
#define SUPPORT_POWER_SAVING        FALSE
#define SUPPORT_CHECK_TIMEOUT       FALSE
#define SUPPORT_SERVICE_PS2         FALSE
#define SUPPORT_GPD2_PLTRST         FALSE
#define SUPPORT_HOST_UART1          FALSE
#define SUPPORT_LID_SWITCH          FALSE
#define SUPPORT_S4S5_WAKEUP         TRUE

/*
 * Depends on parameter definition
 */
#if (DEBUG_POWERSTEP)
	#define PWRSEQ_RamDebug(x)           RamDebug(x)
#else
	#define PWRSEQ_RamDebug(x)           {}
#endif

#ifdef UART_DEBUG
/*
 * UART Debug : LPC Reset
 * The Finial power sequence step of EC, the next action is CPU reset and load
 * BIOS and execute BIOS code
 */
void TxMsg_LpcReset(void)
{
	if (IS_MASK_SET(u8Uart_Msg_Status,Msg_Sts_Seq))
	{
		static const char msgLPCRST[] = "CPU SYS_RST\n\r ";
		my_print2(0, msgLPCRST);
	}
}

/*
 * UART Debug : Sx to S5
 * The common power path to enter sleep #5 (shutdown)
 */
void TxMsg_EnterSxtoS5(void)
{
	if (IS_MASK_SET(u8Uart_Msg_Status,Msg_Sts_Seq))
	{
		static const char msgSxS5[] = "-- Sx_S5 -- \n\r ";
		my_print2(0, msgSxS5);
	}
}

/*
 * UART Debug : S0 to S3
 * The power path of S0 to S3
 */
void TxMsg_EnterS0toS3(void)
{
	if (IS_MASK_SET(u8Uart_Msg_Status,Msg_Sts_Seq))
	{
		static const char msgS0S3[] = "-- S0_S3 -- \n\r ";
		my_print2(0, msgS0S3);
	}
}

/*
 * UART Debug : S5 to S0
 * The power path of S5 to S0
 */
void TxMsg_EnterS5toS0(void)
{
	if (IS_MASK_SET(u8Uart_Msg_Status,Msg_Sts_Seq))
	{
		static const char msgS5S0[] = "-- S5_S0 -- \n\r ";
		my_print2(0, msgS5S0);
	}
}

/*
 * UART Debug : S3 to S0
 * The power path of S3 to S0
 */
void TxMsg_EnterS3toS0(void)
{
	if (IS_MASK_SET(u8Uart_Msg_Status,Msg_Sts_Seq))
	{
		static const char msgS3S0[] = "-- S3_S0 -- \n\r ";
		my_print2(0, msgS3S0);
	}
}

/*
 * UART Debug : The step of power sequence
 */
void TxMsg_PwrSeqStep(UINT8 step)
{
	if (IS_MASK_SET(u8Uart_Msg_Status,Msg_Sts_Seq))
	{
		static const char msgPSQ[] = "* P%d * \n\r ";
		my_print2(0, msgPSQ, (unsigned int)step);
	}
}

/*
 * UART Debug : The power sequence state change
 */
void TxMsg_PwrStateChg(void)		 // [CHECKED]
{
	if (IS_MASK_SET(u8Uart_Msg_Status, Msg_Sts_Seq))
	{
		static const char msgSYS_Step[] = "System State:0x%x \n\r ";
		my_print2(0, msgSYS_Step, u8System_Pwr_State);
	}
}

/*
 * UART Debug : The EC enter sleep mode
 */
void TxMsg_EcEnterSleep(void)
{
	if (IS_MASK_SET(u8Uart_Msg_Status,Msg_Sts_EC))
	{
		static const char msgEC_Sleep[] = "*EC enter sleep \n\r ";
		my_print2(0, msgEC_Sleep);
	}
}

#endif

/*
 * Common sub routine for power sequence function
 */

/**
 * @brief Sets the current power sequence step and initializes related state variables.
 *
 * This function updates the system power state and power sequence step to the specified value.
 * It also resets the power sequence delay counter and logs debug information.
 *
 * @param u8pwr_step The power sequence step to set.
 */
void SetPowerSeqStep(UINT8 u8pwr_step)		// [CHECKED]
{
	PWRSEQ_RamDebug(0xAA);
	PWRSEQ_RamDebug(u8pwr_step);
	u8System_Pwr_State = u8pwr_step;
	u8Power_Seq_Step = 1;
	u16Delay_PwrSeq = 0x00;
}

/**
 * @brief Turns on the DNBSWON power switch and resets the power button release timer.
 *
 * This function activates the DNBSWON_ON hardware signal and clears the
 * u8PwrBtn_Rel_Time counter to ensure the DNBSWON OFF counter is reset.
 * The function always returns 1 for consistency with the expected function type.
 *
 * @return UINT8 Always returns 1.
 */
UINT8 PF_DNBSWON_ON(void)
{
	DNBSWON_ON();
	u8PwrBtn_Rel_Time = 0x00;     // Clear DNBSWON OFF counter first
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void) to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/**
 * @brief Turns off the DNBSWON power switch.
 *
 * This function calls the DNBSWON_OFF() macro or function to turn off the DNBSWON power switch.
 * It always returns 1 to maintain consistency with the expected function type signature,
 * which has been changed from (void *)(funcPtr)(void) to (UINT8 *)(funcPtr)(void).
 *
 * Send power button release to PCH to stop PCH power button over write
 * counter (10-15 second power button overwrite)
 *
 * @return Always returns 1 (UINT8).
 */
UINT8 PF_DNBSWON_OFF(void)
{
	DNBSWON_OFF();
	return 1;
}

/**
 * @brief Asserts the RSMRST (Reset Signal) line and returns a status.
 *
 * This function calls the RSMRST_ON() macro or function to assert the RSMRST line.
 * It always returns 1 to maintain consistency with the expected function type signature.
 *
 * @return UINT8 Always returns 1 to indicate successful execution.
 */
UINT8 PF_RSMRST_ON(void)
{
	RSMRST_ON();
	return 1;
}

/**
 * @brief Turns off the RSMRST signal.
 *
 * This function calls the RSMRST_OFF() macro or function to deactivate
 * the RSMRST (Resume Reset) signal, which is typically used in power
 * management sequences. It always returns 1 to indicate success.
 *
 * @return UINT8 Always returns 1.
 */
UINT8 PF_RSMRST_OFF(void)
{
	RSMRST_OFF();
	return 1;
}

/**
 * @brief Turns on the volume mute function.
 *
 * This function calls the VOLMUTE_ON() macro or function to enable
 * the volume mute feature. It always returns 1 to indicate success.
 *
 * @return UINT8 Always returns 1.
 */
UINT8 PF_VOLMUTE_ON(void)
{
	VOLMUTE_ON();
	return 1;
}

/**
 * @brief Turns off the volume mute functionality.
 *
 * This function calls the underlying VOLMUTE_OFF() macro or function to disable
 * the volume mute state in the system.
 */
void PF_VOLMUTE_OFF(void)
{
	VOLMUTE_OFF();
}

/**
 * @brief Checks if the AC adapter is present and updates the ACPRESENT status accordingly.
 *
 * This function checks the adapter_pin bit in the u8POWER_FLAG1 variable to determine
 * if the AC adapter is present. If the adapter is present, it calls ACPRESENT_ON(),
 * otherwise it calls ACPRESENT_OFF(). The function always returns 1.
 *
 * Report system power source to chipset, chipset will to control deep sleep
 * mode, normal sleep or performance mode by power source type
 *
 * @return UINT8 Always returns 1.
 */
UINT8 PF_Check_ACPRESENT(void)
{
	if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
	{
		ACPRESENT_ON();
	}
	else
	{
		ACPRESENT_OFF();
	}

	return 1;
}

/**
 * @brief Turns on the PCH PROCHOT signal.
 *
 * This function calls the underlying PCH_PROCHOT_ON() function to enable
 * the PROCHOT (Processor Hot) signal for the Platform Controller Hub (PCH).
 * This signal is typically used to indicate thermal or power throttling
 * conditions to the processor.
 */
UINT8 PF_PCH_PROCHOT_ON(void)
{
	PCH_PROCHOT_ON();
	return 1;
}

/**
 * @brief Turns off the PCH PROCHOT signal.
 *
 * This function calls the PCH_PROCHOT_OFF() macro or function to disable the
 * Platform Controller Hub (PCH) PROCHOT (Processor Hot) signal, which is typically
 * used for thermal management or power throttling. It returns 1 to indicate success.
 *
 * @return UINT8 Returns 1 after turning off the PCH PROCHOT signal.
 */
UINT8 PF_PCH_PROCHOT_OFF(void)
{
	PCH_PROCHOT_OFF();
	return 1;
}

/**
 * @brief Powers on the PCH GPIO in S5 state.
 *
 * This function performs the necessary steps to power on the PCH GPIO
 * when the system is in the S5 (soft off) state. It calls hooks to turn off
 * SMIOFF and SCIOFF, and ensures that the PCH PROCHOT signal is deasserted.
 *
 * @return UINT8 Returns 1 upon successful execution.
 */
UINT8 S5_Pch_Gpio_PwrOn(void)
{
	Hook_SMIOFF();
	Hook_SCIOFF();
	PF_PCH_PROCHOT_OFF();
	return 1;
}

/**
 * @brief Powers off the PCH GPIO in S5 state.
 *
 * This function performs the necessary hooks to power off the PCH GPIO
 * when the system enters the S5 (soft off) state. It calls the Hook_SMION()
 * and Hook_SCION() functions to handle specific hardware operations.
 *
 * @return Returns 1 on successful execution.
 */
UINT8 S5_Pch_Gpio_PwrOff(void)
{
	Hook_SMION();
	Hook_SCION();
	return 1;
}


/**
 * @brief Powers on the PCH GPIO in S0 state.
 *
 * This function performs the necessary actions to power on the PCH GPIO
 * when entering the S0 (working) power state. It calls hardware-specific
 * hooks to enable A20 and turn off keyboard reset.
 *
 * @return Returns 1 on successful execution.
 */
UINT8 S0_Pch_Gpio_PwrOn(void)
{
#if (PMIC_FW_UPDATE)

	if (u8System_Pwr_State != SYSTEM_S3_S0)
	{
		pmic_Init_to_s0();
	}

#endif
	return 1;
}

/**
 * @brief Powers off specific PCH GPIOs by invoking related hardware hooks.
 *
 * This function calls the Hook_A20OFF and Hook_KBRSTON functions to perform
 * necessary actions for powering off certain GPIOs on the PCH (Platform Controller Hub).
 *
 * @return UINT8 Returns 1 upon successful execution.
 */
UINT8 S0_Pch_Gpio_PwrOff(void)
{
#if (ESPI_INTERFACE_SUPPORT)
	Hook_KBRSTOFF();
#else
	Hook_A20OFF();
	Hook_KBRSTON();
#endif
	return 1;
}

/**
 * @brief Reads the SUSB (Suspend Signal) status and updates power sequence flags accordingly.
 *
 * This function checks the status of the SUSB signal by calling Read_SUSB().
 * If SUSB is asserted (returns true), it sets the slps3_on flag in u8PowerSeq_Flag,
 * resets the RTC reset timer (u16RTC_Reset_Time), and returns 1.
 * If SUSB is not asserted, it clears the slps3_on flag and increments the RTC reset timer.
 *
 * Handle additional logic for RTC reset and system auto power-on based on the value of
 * u16RTC_Reset_Time.
 *
 * u16RTC_Reset_Time (workaround) -
 *		SLP_S3# not become high over 2.5 sec after PCH power button press.
 *		It will reset RTC at next booting after hold power button shutdown by EC
 *
 * @return UINT8 Returns 1 if SUSB is asserted, otherwise returns 0.
 */
UINT8 PF_Read_SUSB(void)
{
	if (Read_SUSB())
	{
		SET_MASK(u8PowerSeq_Flag, slps3_on);
		u16RTC_Reset_Time = 0;
		return (1);
	}
	else
	{
		CLEAR_MASK(u8PowerSeq_Flag, slps3_on);
		u16RTC_Reset_Time++;
	}

#if (PLATFORM_ID == AMD_PLATFORM)

	/* If DCI BIOS enabling, need to disable this code */
	if ((u16RTC_Reset_Time >= 500) && (u16RTC_Reset_Time < 510))
	{
		RSMRST_ON();
	}
	else
	{
		RSMRST_OFF();
	}

	if (u16RTC_Reset_Time >=2500)
	{
		// To trigger RTC reset before system power on
		BRAM[56] = 0x55;
		// To trigger system auto power on
		BRAM[63] = 0x55;
		ExternalWDTNow();
	}

#endif
	return (0);
}

/**
 * @brief Reads the SUSC (Suspend Control) signal and updates the power sequence flag accordingly.
 *
 * This function checks the status of the SUSC signal by calling Read_SUSC().
 * If the signal is active, it sets the 'slps5_on' bit in the u8PowerSeq_Flag variable and returns 1.
 * Otherwise, it clears the 'slps5_on' bit and returns 0.
 *
 * @return UINT8 Returns 1 if SUSC is active, 0 otherwise.
 */
UINT8 PF_Read_SUSC(void)
{
	if (Read_SUSC())
	{
		SET_MASK(u8PowerSeq_Flag,slps5_on);
		return (1);
	}
	else
	{
		CLEAR_MASK(u8PowerSeq_Flag,slps5_on);
	}

	return (0);
}

UINT8 PF_MainOnGPIO(void)
{
	return 1;
}

/**
 * @brief Powers on SSD devices during S3 to S0 transition for AMD platforms.
 *
 * This function is intended to be called when the system transitions from S3 (suspend to RAM)
 * to S0 (working state). For AMD platforms, it checks if each SSD device (SSD1 and SSD2)
 * is not in D3 Cold state (deepest power saving state) by examining the corresponding flags.
 * If a device is not in D3 Cold, it powers on the SSD by calling the appropriate function.
 *
 * The function is only compiled for AMD platforms as determined by the PLATFORM_ID macro.
 *
 * @note SSD power control and NVMe training are managed by BIOS and ACPI Source Language (ASL).
 */
UINT8 PF_SSD_ON_S3(void)
{
#if (PLATFORM_ID == AMD_PLATFORM)

	/*
	 * The AMD NVME D3 Cold control method
	 * SSD power turn on by BIOS and NVME training in ASL
	 */
	if (u8System_Pwr_State == SYSTEM_S3_S0)
	{
		if (IS_MASK_CLEAR(u8DEVICE_FLAG2,SSD1_D3Cold_en))
		{
			SSD1_PWR_ON();
		}

		if (IS_MASK_CLEAR(u8DEVICE_FLAG2,SSD2_D3Cold_en))
		{
			SSD2_PWR_ON();
		}
	}

#endif
	return 1;
}

/**
 * @brief Turns on the MAINON power and returns status.
 *
 * This function calls the MAINON_ON() macro or function to enable the MAINON power rail.
 * It then returns 1 to indicate successful operation.
 *
 * @return UINT8 Returns 1 to indicate that MAINON was turned on successfully.
 */
UINT8 PF_MAINON_ON(void)
{
	if (IS_MASK_CLEAR(u8KBLed_Event,CS_Leave_LED))
	{
		/* Normal S0 */
		if (Led_Data_CAPS)
		{
			CAPLED_ON();
		}
		else
		{
			CAPLED_OFF();
		}

		if (IS_MASK_CLEAR(u8POWER_FLAG3, touchpad_disable))
		{
			TP_LED_OFF();
		}
		else
		{
			TP_LED_ON();
		}

		FnLock_LED_Control();
		//		u8KBLed_Status = u8KBLed_Status_Last;
		//		Set_KBLED_PWM();		// NEED TO CHECK 0430
	}
	else
	{
		/* Wake From M.S (S3)*/
#if (IO830x_SUPPORT)		// PS CHECK
		CAPLED_OFF();
		TP_LED_OFF();
		FNLK_LED_OFF();
#endif
	}

	MAINON_ON();
	LAN_RST_OFF();
	WLAN_RST_OFF();
	TPM_S0I3_OFF();

	if (IS_MASK_CLEAR(u8SYSTEM_FLAG1,uma_only_mode)
			|| (u8System_Pwr_State == SYSTEM_S3_S0))
	{
		GC6_MS_EN_ON();			/* GC6 Enable */
	}

	return 1;
}

UINT8 PF_TS_Dev_ON(void)
{
	TS_RST_OFF();
	// TS_EN_ON();
	return 1;
}

UINT8 PF_TS_Dev_OFF(void)
{
	TS_EN_OFF();
	CLEAR_MASK(u8PLATFORM_MISC, touch_screen_en);
	TS_RST_ON();
	return 1;
}

UINT8 PF_SSD_ON(void)
{
#if (PLATFORM_ID == AMD_PLATFORM)
	SSD1_PWR_ON();
	SSD2_PWR_ON();
#endif
	return 1;
}

/**
 * @brief Powers on S0 devices by enabling necessary power rails and peripherals.
 *
 * This function performs the following actions:
 * - Enables OVDD power.
 * - If USB charger support is enabled (EC_USB_CHARGER), sets the USB power supply mode to CDP (Charging Downstream Port).
 * - Powers on the LTE module.
 * - If NV_DDS_SUPPORT is defined, sets the panel DDS (Direct Digital Synthesis) mode.
 *
 * @return UINT8 Returns 1 to indicate successful power-on sequence.
 */
UINT8 S0_Dev_Pwr_On(void)
{
	OVDD_EN_ON();
#if (EC_USB_CHARGER)
	OEM_USBPS_CONTROL(USBMode_CDP);
#endif	/*(EC_USB_CHARGER) */
	LTE_POWER_ON();
	PCI_SERR_OFF();
	return 1;
}

/**
 * @brief Powers on both LAN and WLAN modules.
 *
 * This function enables power to the LAN and WLAN hardware by calling
 * the respective power-on routines. It is typically used during system
 * initialization or when network connectivity is required.
 */
UINT8 PF_LANPOWER_ON(void)
{
	HUB_PWR_ON();
	LAN_POWER_ON();
	WLAN_POWER_ON();
	return 0x01;
}

/**
 * @brief Turns on USB power and configures related control signals.
 *
 * This function enables USB power by calling the appropriate hardware control macros.
 * Depending on compile-time configuration, it may also configure Type-A and Type-C
 * charging paths:
 * - If EC_USBD_DYNAMIC_CHARGE is enabled, sets the Type-A current limit selection.
 * - If CC_LOGIC_SUPPORT is enabled, enables Type-C charging and sets the corresponding control signal.
 */
UINT8 PF_USB_ON(void)
{
	/* For TYPE-A Non USB Charge Port */
	USB_PWR_ON();
	/* For TYPE-A USB Charge Port */
	TYPEA_CHG_ON();
	TYPEA_CHG_HI_ON();
	USBCTRL2_ON();
#if (EC_USBD_DYNAMIC_CHARGE)
	TYPEA_SEL_LO(); // ILIM_SEL as High
#endif
#if (CC_LOGIC_SUPPORT)
	TYPEC_CHG_ON();
	TYPEC_CHG_HI_ON();
#endif
	return 0x01;
}


/**
 * @brief Turns off LAN and WLAN power unless Wake-on-LAN is enabled.
 *
 * This function checks if the LAN wake signal is set in the u8EC_PSW register.
 * If Wake-on-LAN is enabled (ec_lan_wake bit is set), it does not turn off LAN power
 * to allow for remote wake functionality. Otherwise, it powers off both LAN and WLAN.
 */
UINT8 PF_LANPOWER_OFF(void)
{
	switch (u8System_Pwr_State)
	{
#ifndef AMD_MODERN_STANDBY_S3

	case SYSTEM_S0_S3:
		if (IS_MASK_CLEAR(u8EC_PSW, ec_lan_wake))
		{
			LAN_POWER_OFF();
			WLAN_POWER_OFF();
		}

		break;
#endif

	case SYSTEM_S0_S5:
		WLAN_POWER_OFF();

		if (IS_MASK_SET(u8SYS_MISC4, sku_6u))
		{
			if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin))
			{
				if (IS_MASK_CLEAR(u8EC_PSW, ec_lan_wake))
				{
					LAN_POWER_OFF();
				}
			}
		}
		else
		{
			if (IS_MASK_CLEAR(u8EC_PSW, ec_lan_wake))
			{
				LAN_POWER_OFF();
			}
		}

		break;
	}

	return 0x01;
}

/**
 * @brief Controls the power state of the USB subsystem based on system power state and charging configuration.
 *
 * This function manages USB power and charging logic depending on whether the system is in S3 (suspend to RAM)
 * or S4/S5 (hibernate/shutdown) states. It checks the adapter and USB charging status, and accordingly enables
 * or disables USB power, charger modes, and related control signals. The behavior is further controlled by
 * compile-time configuration macros such as EC_USB_CHARGER, EC_USBD_DYNAMIC_CHARGE, and CC_LOGIC_SUPPORT.
 *
 * @return Always returns 1 for consistency with expected function pointer types.
 */
UINT8 PF_USB_OFF(void)
{
	if (Read_SUSC())
	{
		/* If OS enter S3 */
		if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
		{
			/* For TYPE-A Non USB Charge */
			USB_PWR_ON();
			/* For TYPE-A USB Charge */
#if (EC_USB_CHARGER)
#ifndef AMD_MODERN_STANDBY_S3
			OEM_USBPS_CONTROL(USBMode_DCPWAKE);
#endif
#else
			// Non-USB charge function!!
#if (EC_USBD_DYNAMIC_CHARGE)
			TYPEA_SEL_LO(); // ILIM_SEL as High
#endif
#if (CC_LOGIC_SUPPORT)
			TYPEC_CHG_ON();
			TYPEC_CHG_HI_ON();
#endif
#endif
		}
		else
		{
			/* DC Mode */
#ifdef AMD_MODERN_STANDBY_S3
			USB_PWR_ON();					/* For TYPE-A Non USB Charge */
#else
			USB_PWR_OFF();
#endif
#if (EC_USB_CHARGER)
#ifndef AMD_MODERN_STANDBY_S3

			if (IS_MASK_SET(u8SYS_MODEL, usb_charge_en))
			{
				OEM_USBPS_CONTROL(USBMode_DCPAUTO);
			}
			else
			{
				OEM_USBPS_CONTROL(USBMode_OFF);
			}

#endif
#else
			/* Non-USB charge function!! */
#if (EC_USBD_DYNAMIC_CHARGE)
			TYPEA_SEL_LO();// ILIM_SEL as High
#endif
#if (CC_LOGIC_SUPPORT)
			TYPEC_CHG_OFF();
			TYPEC_CHG_HI_OFF();
#endif
#endif
		}
	}
	else	// OS enter S4/S5
	{
		/* For TYPE-A Non USB Charge port */
		USB_PWR_OFF();
#if (!EC_USB_CHARGER)
#if (EC_USBD_DYNAMIC_CHARGE)
		TYPEA_SEL_LO();// ILIM_SEL as High
#endif
#if (CC_LOGIC_SUPPORT)
		TYPEC_CHG_OFF();
		TYPEC_CHG_HI_OFF();
#endif
#endif
	}

	HUB_PWR_OFF();
	return 1;
}

/**
 * @brief Turns off the main power GPIO and disables OVDD.
 *
 * This function calls the necessary routines to turn off the main power GPIO
 * and disables the OVDD power rail. It returns 1 upon completion.
 *
 * @return UINT8 Returns 1 to indicate the operation was performed.
 */
UINT8 PF_MainOffGPIO(void)
{
	EC_MAINON_OFF_GPIO();
	OVDD_EN_OFF();
	return 1;
}

/*
 * Turn off periphernal device power.
 */
#if (PLATFORM_ID == AMD_PLATFORM)

#ifdef AMD_MODERN_STANDBY_S3
UINT8 PF_MAINON_OFF_S3(void)
{
	LAN_RST_ON();
	WLAN_RST_ON();
#if (PLATFORM_ID == AMD_PLATFORM)
	/* AMD EDS power group S3/S0 turn off at the same time */
	VRON_OFF();
#endif
	MAINON_OFF();
	LTE_POWER_OFF();
#ifdef SUP_KB_LED_PWR
	KB_LED_PWR_OFF();
#endif //def SUP_KB_LED_PWR
	SSD1_PWR_OFF();
	SSD2_PWR_OFF();

	if (IS_MASK_SET(u8DEVICE_FLAG2,SSD1_D3Cold_en))
	{
		CLEAR_MASK(u8DEVICE_FLAG2,SSD1_Pwr_on);
	}

	if (IS_MASK_SET(u8DEVICE_FLAG2,SSD2_D3Cold_en))
	{
		CLEAR_MASK(u8DEVICE_FLAG2,SSD2_Pwr_on);
	}

#if HP_PLN_SUPPORT
	/* de-assert PLN if hold power button > 2 sec */
	SSD_PLN_OFF();
#endif
	//	PCI_SERR_Ctrl()=INPUT;
	return 1;
}
#endif

#endif


/**
 * @brief Turns off the main power and related subsystems.
 *
 * This function performs the following actions:
 * - Turns off the main power by calling MAINON_OFF().
 * - Powers off the LTE module by calling LTE_POWER_OFF().
 * - If HP_PLN_SUPPORT is enabled, de-asserts the PLN signal by calling SSD_PLN_OFF()
 *   (typically used when the power button is held for more than 2 seconds).
 *
 * @return Always returns 1 to indicate the operation was performed.
 */
UINT8 PF_MAINON_OFF(void)
{
	WLAN_RST_ON();

	if (IS_MASK_CLEAR(u8EC_PSW, ec_lan_wake))
	{
		LAN_RST_ON();
	}

#if (PLATFORM_ID == AMD_PLATFORM)
	/* AMD EDS power group S3/S0 turn off at the same time */
	VRON_OFF();
#endif
	MAINON_OFF();
	LTE_POWER_OFF();
#if (PLATFORM_ID == AMD_PLATFORM)
	/* AMD NVME D3 cold control flow
	 * NVME(SSD) power off control by EC when system enter S4/S5
	 */
	SSD1_PWR_OFF();
	SSD2_PWR_OFF();
#if HP_PLN_SUPPORT
	/* de-assert PLN if hold power button > 2 sec */
	SSD_PLN_OFF();
#endif
#endif
	//	PCI_SERR_Ctrl()=INPUT;
	return 1;
}

/**
 * @brief Turns on the VRON (Voltage Regulator ON) signal.
 *
 * This function calls the VRON_ON() macro or function to enable the voltage regulator,
 * and returns 1 to indicate success.
 *
 * @return UINT8 Returns 1 after enabling the VRON signal.
 */
UINT8 PF_VRON_ON(void)
{
	VRON_ON();
	return 1;
}

/**
 * @brief Turns off the VRON (Voltage Regulator ON) signal.
 *
 * This function calls the VRON_OFF() macro or function to disable the voltage regulator,
 * and returns 1 to indicate the operation was performed.
 *
 * @return UINT8 Always returns 1 after turning off VRON.
 */
UINT8 PF_VRON_OFF(void)
{
	/* AMD EDS power group S3/S0 turn off at the same time , VRON power trun
	   off move to main power on */
	//	VRON_OFF();
	return 1;
}

/**
 * @brief Reads the hardware power good (HWPG) signal and handles related actions.
 *
 * This function checks the HWPG signal by calling Read_HWPG(). If HWPG is asserted (returns true),
 * it resets the HWPG timer, initializes the SIO core, sets the HWPG ON GPIO, and returns 1.
 * If HWPG is not asserted, it increments the HWPG timer. If the timer exceeds the threshold (T_HWPG),
 * it triggers a transition to S0S5 state by calling Oem_DoTriggerS0S5() and resets the timer.
 * In this case, the function returns 0.
 *
 * @return UINT8 Returns 1 if HWPG is asserted, otherwise returns 0.
 */
UINT8 PF_Read_HWPG(void)
{
	if (Read_HWPG())
	{
		u16HWPG_Timer = 0x00;
		Core_InitSio();
		EC_HWPG_ON_GPIO();
		return (1);
	}
	else
	{
		u16HWPG_Timer++;

		if (u16HWPG_Timer>T_HWPG)
		{
			Oem_DoTriggerS0S5(SC_HWPGSx_S0Off, TurnOffRVCC);
			u16HWPG_Timer = 0x00;
		}

		return (0);
	}
}

/**
 * @brief Turns on the ECPWROK signal.
 *
 * This function calls the ECPWROK_ON() macro or function to enable the ECPWROK signal,
 * which is typically used to indicate that power is OK for the Embedded Controller (EC).
 *
 * IMVP_PG -> PCH_PWROK -> EC_PWROK -> SYS_PWROK -> PLTRST(PCH) -> CPURST(CPU) -> BIOS booting (System)
 *
 * @return Always returns 1 (UINT8).
 */
UINT8 PF_ECPWROK_ON(void)
{
	ECPWROK_ON();
#ifdef SUPPORT_MCPP_WDT
#if (PLATFORM_ID == AMD_PLATFORM)

	if (u8System_Pwr_State == SYSTEM_S5_S0)
	{
		PM2_Cmd_B0();
	}

#endif
#endif
	return 1;
}

/**
 * @brief Turns off the ECPWROK signal.
 *
 * This function calls the ECPWROK_OFF() macro or function to disable the ECPWROK signal,
 * which is typically used to control power or reset states in embedded systems.
 *
 * @return Always returns 1 (UINT8).
 */
UINT8 PF_ECPWROK_OFF(void)
{
	ECPWROK_OFF();
	return 1;
}

/**
 * @brief Handles the Windows + V-key hotkey event and performs system reset operations.
 *
 * This function checks specific conditions to determine whether to trigger a system reset sequence.
 * - If BRAM[56] equals 0x55, it performs a reset by toggling S5 and RTC reset signals.
 * - Otherwise, it checks for crisis key status or specific reset timer flags (depending on compile-time options).
 *   If the condition is met, it:
 *   - Disables S5,
 *   - Pulses the RTC reset,
 *   - Clears and sets various status flags,
 *   - Optionally logs the event and disables the top swap feature,
 *   - Handles additional flags and debug output for HP-specific reset timer features.
 *
 * @return Always returns 1.
 */
UINT8 Hook_Win_Vkey(void)
{
	if (BRAM[56] == 0x55)
	{
		DisableS5_ON();
		DelayXms(50);
		RTC_Reset_ON();
		DelayXms(100);
		RTC_Reset_OFF();
	}
	else
	{
#if (HP_TWO_STEPS_RESET_TIMER)||(HP_PWRBTN_RESET_RTC)

		if (((u8CRISIS_KEY_STATUS & 0x84) == 0x84) || IS_MASK_SET(u8HP_2nd_Reset_Time_Flag, SECOND_RESET_TIMER_SET))
#else
		if ((u8CRISIS_KEY_STATUS & 0x84) == 0x84)
#endif
		{
			DisableS5_ON();
			DelayXms(50);
			RTC_Reset_ON();
			DelayXms(100);
			RTC_Reset_OFF();
			u8CRISIS_KEY_STATUS &= 0x7B;
			SET_MASK(u8BIOS_OPTION_MODE, bios_win_v);
			/* hot key to disable top swap feaute !! */
#if (EC_ROM_LOG_SUPPORT)
			Oem_ReadECRomLog();
			SPIBuffer[ECLOG_TOPSWAP_FLG] = 0;
			Oem_SaveECRomLog();
#endif
			CLEAR_MASK(u8POWER_FLAG3, topswap_pin);
#ifdef SUP_FN_AUTO
			// Default set FnSwitch auto after WIN+V
			SET_MASK(u8SYS_MISC1, fn_switch_auto + action_key_en);
#endif
#if (HP_TWO_STEPS_RESET_TIMER)||(HP_PWRBTN_RESET_RTC)

			if (IS_MASK_SET(u8HP_2nd_Reset_Time_Flag, SECOND_RESET_TIMER_SET))
			{
				/* Indicator for which condition it triggered */
				PWRSEQ_RamDebug(0xA5);
			}

			CLEAR_MASK(u8HP_2nd_Reset_Time_Flag, SECOND_RESET_TIMER_SET);
			SET_MASK(u8HP_2nd_Reset_Time_Flag, SECOND_RESET_TIMER_SET_DONE);
#endif
		}
	}

	return 1;
}

UINT8 PF_G3_RTC_RST_DONE(void)
{
	if (BRAM[56] == 0x55)
	{
		BRAM[56] = 0;
	}
	else
	{
#if (HP_TWO_STEPS_RESET_TIMER)||(HP_PWRBTN_RESET_RTC)

		if (((u8CRISIS_KEY_STATUS & 0x84) == 0x84) || IS_MASK_SET(u8HP_2nd_Reset_Time_Flag, SECOND_RESET_TIMER_SET))
#else
		if ((u8CRISIS_KEY_STATUS & 0x84) == 0x84)
#endif
		{
			u8CRISIS_KEY_STATUS &= 0x7B;
			SET_MASK(u8BIOS_OPTION_MODE, bios_win_v);
			/* hot key to disable top swap feaute !! */
#if (EC_ROM_LOG_SUPPORT)
			Oem_ReadECRomLog();
			SPIBuffer[ECLOG_TOPSWAP_FLG] = 0;
			Oem_SaveECRomLog();
#endif
			CLEAR_MASK(u8POWER_FLAG3, topswap_pin);
#if (HP_TWO_STEPS_RESET_TIMER)||(HP_PWRBTN_RESET_RTC)

			if (IS_MASK_SET(u8HP_2nd_Reset_Time_Flag, SECOND_RESET_TIMER_SET))
			{
				/* Indicator for which condition it triggered */
				PWRSEQ_RamDebug(0xA5);
			}

			CLEAR_MASK(u8HP_2nd_Reset_Time_Flag, SECOND_RESET_TIMER_SET);
			SET_MASK(u8HP_2nd_Reset_Time_Flag, SECOND_RESET_TIMER_SET_DONE);
#endif
		}
	}

	SetPowerSeqStep(SYSTEM_S5_S0);
	return 1;
}

/**
 * @brief Turns on the SUSON signal.
 *
 * This function calls the SUSON_ON() macro or function to activate the SUSON signal,
 * which is typically used to control power states or enable a subsystem.
 *
 * Turn on Suspend Power (DDR Power). This power need keep when system enter suspend.
 *
 * @return Always returns 1 to indicate the operation was performed.
 */
UINT8 PF_SUSON_ON(void)
{
	SUSON_ON();
	return 1;
}

/**
 * @brief Powers on the RVCC (Resume Voltage Common Collector) rail and related subsystems.
 *
 * This function performs the necessary sequence to power on the system from the S5 (soft off) state.
 * It checks if the system is currently in S5, and if so, executes a series of hardware control operations
 * including toggling power rails, asserting and deasserting resets, enabling power to USB ports, and
 * handling AC adapter presence. Additional steps are performed if certain hardware features are enabled
 * (e.g., eSPI interface, gaming keyboard).
 *
 * @return UINT8 Returns 1 upon completion.
 */
UINT8 PF_RVCC_ON(void)
{
	if (!Read_S5_ON())
	{
		/* S5_ON is not turn on */
#if (ESPI_INTERFACE_SUPPORT)
		CLEAR_MASK(ESGCTRL2, ESPIIPG);	/* disable eSPI gating */
#endif
		USB_PWR_OFF();			/* turn off USB port power plan!! */
		Delay1MS(70);
		RSMRST_ON();			/* asset PCH_RSMRST Low */
		Delay1MS(5);			/* delay 5ms for PCH_RSMRST */
		S5_ON();				/* Turn on 3VS5 power */
		S55V_ON();				/* Turn on 5VS5(5VPCU) power */
		LAN_RST_OFF();			/* assert LAN_RESET High */
		WLAN_RST_OFF();			/* assert WLAN_RESET High */
		Delay1MS(2);
		APU_S5_ON();
		Delay1MS(5);
		SLP_SUSON_ON();
		Delay1MS(10);

		if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
		{
			ACPRESENT_ON();
		}
		else
		{
			ACPRESENT_OFF();
		}

		RSMRST_OFF();
#if (IO8013_SUPPORT)
		IO_MCU_RST_OFF();
#endif
	}

	return 1;
}

/**
 * @brief Disables the S5_ON power rail and related signals for system power-down.
 *
 * This function is responsible for turning off the S5_ON power rail and performing
 * a sequence of power-down operations, typically used during system shutdown or
 * transition to the S5 (soft-off) state. It handles various hardware signals and
 * power rails, ensuring proper timing and order for safe power-off. The function
 * also includes conditional handling for features such as Type-C PD, USB charging,
 * IO expanders, external MCU keyboard, and eSPI interface support.
 *
 * Sequence of operations:
 *  - Checks if the EC software mirror event is clear.
 *  - Asserts RSMRST and waits for stabilization.
 *  - Turns off SLP_SUS and asserts MRESET.
 *  - Disables DPWROK_EC, sets BAT_LOW, and turns off S5.
 *  - Optionally turns off S55V (5VS5 power rail) if USB charger is not supported.
 *  - Disables DSW_ON for CPU and resets IO status if IO expander is present.
 *  - Handles external MCU keyboard reset and disables keyboard backlight if supported.
 *  - Turns off ACPRESENT and enables PF_DNBSWON.
 *  - For eSPI interface, manipulates RSTS register and sets ESPIIPG mask.
 *
 * @note The function uses several compile-time configuration macros to include or
 *       exclude feature-specific code blocks.
 */
void DisableS5_ON(void)
{
#if (PLATFORM_ID==INTEL_PLATFORM)

	/* Non-vPro */
	if (IS_MASK_CLEAR(u8EVT_Status1, EC_SW_Mirror))
#endif
	{
		/* AMD platform audio power plan is S5, need turn off S5 power
		   immediately to fix audio noise.
		 */
		RSMRST_ON();				/* */
		Delay1MS(20);				/* delay 20ms for RSMRST# stable */
		SLP_SUSON_OFF();			/* non AMD platform */
		DPWROK_EC_OFF();			/* non AMD platform */
		S5_OFF();					/* Turn Off PCH S5 power */
		APU_S5_OFF();				/* Turn Off AMD APU power */
#if (TYPEC_PD_SUPPORT)

		if (System_Pd_type == NONE_PD)
#endif
		{
#if (!EC_USB_CHARGER)
			S55V_OFF(); 			/* Turn off 5VS5 power rail */
#endif
		}

#if ((IO8013_SUPPORT) || (IO830x_SUPPORT))
		u8IO_Status = 0;
#endif
		Delay1MS(2);				/* delay 2ms for S5 power off */
		ACPRESENT_OFF();			/* PCH_AC_PRESENT assert Low for power consumption */
		PF_DNBSWON_ON();			/* PCH_DNBSW_ON assert Low for power consumption */
#if (ESPI_INTERFACE_SUPPORT)
#if (PLATFORM_ID==INTEL_PLATFORM)

		if (IS_MASK_CLEAR(u8EVT_Status1, EC_SW_Mirror))
#endif
		{
			/* AMD Platform eSPI on +3V need reset when power off */
			RSTS &= 0x3F;			/* Turn Off EC VCC power */
			DelayXms(1);
			RSTS |= 0x44;			/* Turn on EC VCC power and reset */
			SET_MASK(ESGCTRL2, ESPIIPG);	/* Gating eSPI Interface */
		}

#endif
	}
}

/**
 * @brief Handles the power-off sequence for the RVCC (standby power rail).
 *
 * This function checks various wake-up sources and determines whether to proceed
 * with turning off the PCH (Platform Controller Hub) power. If no wake-up sources
 * are active, it either disables S5_ON (if the Turn_Off_PCH_Power flag is set)
 * or sets a delay for turning off S5_ON. The function always clears the
 * Turn_Off_PCH_Power flag before returning.
 *
 * @return Always returns 1 (UINT8).
 *
 * Wake-up sources checked:
 *   - LAN wake
 *   - RTC wake (with optional AC adapter check)
 *   - Bluetooth wake
 *   - Intel debug wake
 *
 * Special handling is included for non-vPro SKUs and for systems with two RTC timers.
 */
UINT8 PF_RVCC_OFF(void)
{
	if (IS_MASK_SET(u8EC_PSW,ec_lan_wake)
#if (HP_TWO_RTC_TIMER)
			|| (IS_MASK_SET(u8EC_PSW, ec_rtc_wake_in_ac) && IS_MASK_SET(u8POWER_FLAG1, adapter_in))
#endif
			||(IS_MASK_SET(u8EC_PSW,ec_rtc_wake) && IS_MASK_SET(u8POWER_FLAG1, adapter_in))
			||IS_MASK_SET(u8EC_PSW,ec_bt_wake))
	{
		;
	}
	else
	{
		/*
		 * DC mode or RTC wake up disalbe
		 */
		/* Non-vPro sku */
		if (IS_MASK_SET(u8PowerSeq_Flag, Turn_Off_PCH_Power))
		{
			PWRSEQ_RamDebug(0x60);
			DisableS5_ON();
		}
		else
		{
			u16Dealy_Prime_Off = DelayToTurnOffS5On;
		}
	}

	CLEAR_MASK(u8PowerSeq_Flag, Turn_Off_PCH_Power);
	return 1;
}

/**
 * @brief Turns off the SUSON signal and returns success status.
 *
 * This function calls the SUSON_OFF() macro or function to deactivate
 * the SUSON signal, which is typically used to control power states
 * in hardware. After performing the operation, it returns 1 to indicate
 * successful execution.
 *
 * @return UINT8 Returns 1 to indicate the SUSON signal was turned off successfully.
 */
UINT8 PF_SUSON_OFF(void)
{
	SUSON_OFF();
	GC6_MS_EN_OFF();			/* GC6 disable */
	return 1;
}

UINT8 PF_EN_5VDDR_USM_ON(void)
{
	EN_5VDDR_USM_ON();
	return 1;
}

UINT8 PF_EN_5VDDR_USM_OFF(void)
{
	EN_5VDDR_USM_OFF();
	return 1;
}

UINT8 PF_KBC_EVENT_OFF(void)
{
	Hook_SMIOFF();
	Hook_SCIOFF();
	return 1;
}
UINT8 PF_KBC_RST_OFF(void)
{
	Hook_A20ON();
	Hook_KBRSTOFF();
	return 1;
}

UINT8 PF_KBC_RST_ON(void)
{
#if (ESPI_INTERFACE_SUPPORT)
	Hook_KBRSTOFF();
#else
	Hook_KBRSTON();
	Hook_A20OFF();
#endif
	return 1;
}

/**
 * @brief Powers off the HUB by calling the HUB_PWR_OFF function.
 *
 * This function invokes the HUB_PWR_OFF macro or function to turn off the HUB power.
 * It always returns 1 to indicate the operation was performed.
 *
 * @return UINT8 Always returns 1 after powering off the HUB.
 */
UINT8 PF_HUB_PWR_OFF(void)
{
	HUB_PWR_OFF();
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

#if (TYPEC_PD_SUPPORT && (TYPEC_PD_TYPE & IFX_PD))
/**
 * @brief Enables USB Type-C power for S3 state if the system PD type is IFX_PD.
 *
 * This function checks if the system's Power Delivery (PD) type is IFX_PD.
 * If it is, it sets the PD port enable count to 2 and clears the AlreadyEnable1
 * mask from the Type-C port enable variable. If the PD type is not IFX_PD,
 * the function returns immediately without making any changes.
 */
void PF_USB_TypeC_S3_ON(void)
{
	if (System_Pd_type != IFX_PD)
	{
		return;
	}

	u8PD_PortEnable_Count = 2;
	CLEAR_MASK(u8TypeC_Port_Enable,AlreadyEnable1);
}

/**
 * @brief Turns off USB Type-C power in S3 state under specific conditions.
 *
 * This function manages the power state of the USB Type-C port when the system enters the S3 (suspend to RAM) power state.
 * It performs the following checks and actions:
 * - If the power delivery type (`System_Pd_type`) is not `IFX_PD`, the function returns immediately.
 * - If the system is in AC mode (`adapter_in` flag set in `u8POWER_FLAG1`), no action is taken.
 * - If the system is in DC mode:
 *   - If USB charging is disabled (`usb_charge_en` flag clear in `u8SYS_MODEL`), all Type-C ports are disabled.
 *   - If USB charging is enabled and the battery is present and valid (`bat_in` in `u8BAT1_STATUS` and `bat1_valid` in `u8BAT1_MISC3`),
 *     and the remaining state of charge (`u8BAT1_RSOC_L`) is less than the defined threshold (`USBMode_OFF_RSOC`),
 *     then all Type-C ports are disabled.
 *
 * Variables affected:
 * - `u8PD_DoProc`: Set to `OEM_Disable_PORTAll` to indicate all ports should be disabled.
 * - `u8TypeC_Port_Enable`: The `AlreadyEnable1` mask is cleared to reflect the port disable state.
 */
void PF_USB_TypeC_S3_OFF(void)
{
	if (System_Pd_type != IFX_PD)
	{
		return;
	}

	if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))		// AC mode
	{
		;
	}
	else	// DC mode
	{
		if (IS_MASK_CLEAR(u8SYS_MODEL,usb_charge_en))	// F10 USB charge item is disable.
		{
			u8PD_DoProc = OEM_Disable_PORTAll;
			CLEAR_MASK(u8TypeC_Port_Enable,AlreadyEnable1);
		}
		else										// F10 USB charge item is enable.
		{
			if (IS_MASK_SET(u8BAT1_STATUS,bat_in) && IS_MASK_SET(u8BAT1_MISC3,bat1_valid)
					&& (u8BAT1_RSOC_L < USBMode_OFF_RSOC))
			{
				u8PD_DoProc = OEM_Disable_PORTAll;
				CLEAR_MASK(u8TypeC_Port_Enable,AlreadyEnable1);
			}
		}
	}
}
#endif

#if (SUPPORT_CAMERA_WP)
UINT8 PF_CAMERA_WP_ON(void)
{
	CAMERA_WP_ON();
	return 1;
}
#endif

/*
 *  Do S5,S4 -> S0 power sequnce
 */
const sPowerSEQ  asPowerSEQS5S0[]=
{
	{ 0x0000,                   0,      0,  },	// Dummy step always in the top of tabel
#ifdef HP_GAMING_EXT_MCU_KEYBOARD
	{ Hook_KBMCU_Boot_Key,		0,		0,	},
#endif
	{ Hook_Win_Vkey,            1,      0,  },  /* Win + V key */
	{ PF_DNBSWON_OFF,           0,      0,  },
	{ PF_RVCC_ON,               70,     0,  },	/* Turn on PCH power*/
	{ PF_Check_ACPRESENT,	  	130,    0,  },	/* Check AC adapter status */
	{ PF_KBC_EVENT_OFF,         0,	  	0, 	},
	{ PF_PCH_PROCHOT_OFF,       0,      0,  },
	{ PF_DNBSWON_ON,           	80,    	0,  },
#if (ESPI_INTERFACE_SUPPORT)
	{ PF_INIT_PMIO,             0,      0,  },
#endif
	{ PF_Read_SUSB,             0,      1,  },	/* check PCH SLP_S3# high */
	{ PF_Read_SUSC,             0,      1,  },	/* check PCH SLP_S5# high */
	{ PF_DNBSWON_OFF,           0,      0,  },	/* de-assert power button to PCH */
	{ PF_SUSON_ON,              30,     0,  },	/* Turn on DDR power */
	{ PF_LANPOWER_ON, 			10,     0,  },	/* Turn on LAN power */
	{ PF_USB_ON, 				10,     0,  },	/* Turn on USB power */
	{ PF_MainOnGPIO,            1,      0,  },
	{ PF_VOLMUTE_ON,            0,      0,  },
	{ PF_MAINON_ON,            	7,     	0,  },	/* Turn on Main power */
	{ PF_TS_Dev_ON,            	3,      0,  },	/* Enable touch screen module */
	{ PF_SSD_ON,				10,		0,	},
	{ S0_Dev_Pwr_On,            10,     0,  },
	{ PF_KBC_RST_OFF,        	1,      0,  },
	{ S0_Pch_Gpio_PwrOn,		0,		0,	},
#if CONFIG_RICHTEK_RT3674
	{ RT3674_Update_Function,   0,      0,  },
#elif CONFIG_RICHTEK_RT3676
	{ RT3676_Update_Function,   0,      0,  },
#endif
	{ PF_VRON_ON,             	10,    	0,  },	/* Turn on Core power */
	{ PF_Read_HWPG,            	90,     1,  },	/* All power ready */
	{ ReadThmSensorID,          0,      0,  },
	{ InitThmSensor1,           0,      1,  },
	{ InitThmSensor2,           0,      1,  },
	{ PF_ECPWROK_ON,           	15,     0,  },	/* EC power ready to PCIe reset */
#if (IR_SENSOR_SUPPORT)
	{ Init_OST_IR_Sensor,		0,		0,	},
#endif
	{ S5_S0Variable,            0,      0,  },	// always in the end of tabel
};

/*
 *  Do S0 -> S5,S4 power sequnce
 */
const sPowerSEQ  asPowerSEQS0S5[]=
{
	{ 0x0000,  					0,      0,  },	// Dummy step always in the top of tabel
	{ PF_DNBSWON_OFF,  		    0,      0,  },	/* de-assert Power button */
	{ PF_MainOffGPIO,           0,      0,  },
	//	{ PF_VRON_OFF,      	    0,      0,  },	/* Turn off Core power , move to PF_MAINON_OFF  */
	{ PF_MAINON_OFF, 			5,		0,	},	/* Turn off main power */
	{ PF_ECPWROK_OFF,   	   	0,      0,  },	/* assert EC Power OK */
	{ PF_TS_Dev_OFF,            0,      0,  },	/* Turn off touch screen module */
	{ PF_LANPOWER_OFF,			5,		0,	},	/* Turn off LAN power */
	{ PF_USB_OFF,				5,		0,	},	/* Turn off USB power */
	{ PF_KBC_RST_ON,			0,		0,	},	/* setup KBC reset GPIO */
	{ PF_KBC_EVENT_OFF,			0,		0,	},	/* setup KBC event GPIO */
	{ PF_Check_ACPRESENT,		0,		0,	},	/* check AC adapter */
	{ PF_SUSON_OFF,				5,		0,  },	/* Turn off DDR power */
#if (SUPPORT_CAMERA_WP)
	{ PF_CAMERA_WP_ON,			0,		0,	},
#endif
	{ PF_PCH_PROCHOT_OFF,		0,      0,  },	/* */
	{ PF_RVCC_OFF,				0,		0,  },	/* Check Turn Off RVCC power */
	{ PF_VOLMUTE_ON,			0,		0,  },
	{ S0_S5Variable,			0,		0,  },  // always in the end of tabel
};

/*
 *  Do S3 -> S0 power sequnce
 */
const sPowerSEQ  asPowerSEQS3S0[]=
{
	{ 0x0000,					0,		0,	},	// Dummy step always in the top of tabel
	{ PF_KBC_EVENT_OFF,			0,		0,	},
	{ PF_VOLMUTE_ON,			0,		0,	},
	{ PF_LANPOWER_ON, 			5,     	0,  },
	{ PF_USB_ON, 				5,     	0,  },
	{ PF_MainOnGPIO,            1,      0,  },
#ifdef AMD_SSD_D3HOT
	/*
	 * The AMD NVME D3 Hot control method
	 * SSD power turn on by EC
	 */
	{ PF_MAINON_ON, 			1,		0,	},
	{ PF_SSD_ON,				5,		0,	},
	{ S0_Dev_Pwr_On,            2,     	0,  },
	{ PF_TS_Dev_ON,            	3,      0,  },	/* Enable touch screen module */
#else
	{ PF_MAINON_ON, 			1,		0,	},
	{ S0_Dev_Pwr_On,            7,     0,  },
	{ PF_TS_Dev_ON,            	3,      0,  },	/* Enable touch screen module */
	{ PF_SSD_ON_S3,				0,		0,	},
#endif
	//	{ PF_USB_TypeC_S3_ON,   0,      0,  },
	{ PF_KBC_RST_OFF,			0,		0,	},
	{ S0_Pch_Gpio_PwrOn,		0,		0,	},
	{ PF_Read_HWPG, 			10,		1,	},
	//	{ PF_Enable_HSPI, 			10, 	0,	},
#ifdef AMD_MODERN_STANDBY_S3
	{ PF_VRON_ON,				55, 	0,	},
#else
	{ PF_VRON_ON,				60, 	0,	},
#endif
	{ ReadThmSensorID,			0,		0,	},
	{ InitThmSensor1,			0,		1,	},
	{ InitThmSensor2,			0,		1,	},
	{ PF_ECPWROK_ON,			0,		0,	},
	{ PF_PCH_PROCHOT_OFF,		0,		0,	},
#if (IR_SENSOR_SUPPORT)
	{ Init_OST_IR_Sensor,		0,		0,	},
#endif
	{ PF_DNBSWON_OFF,			0,		0,	},
	{ S3_S0Variable,			0,		0,	},	// always in the end of tabel
};

/*
 *  Do S0 -> S3 power sequnce
 */
const sPowerSEQ  asPowerSEQS0S3[]=
{
	{ 0x0000, 			        0,		0, 	},	// Dummy step always in the top of tabel
	{ PF_DNBSWON_OFF, 	    	0,		0,  },
	{ PF_VOLMUTE_ON,       		0,	    0,  },
#ifndef  AMD_MODERN_STANDBY_S3
	{ PF_LANPOWER_OFF,          0,      0,  },
#endif
	{ PF_USB_OFF,				0,		0,	},
	//	{ PF_USB_TypeC_S3_OFF,  0,      0,  },
	{ PF_MainOffGPIO,           0,      0,  },
	//	{ PF_VRON_OFF,				0,		0, 	},	/* move to PF_MAINON_OFF_S3 */
	{ PF_MAINON_OFF_S3,    		5,      0,  },
	{ PF_ECPWROK_OFF, 	    	0,		0,  },
	{ PF_TS_Dev_OFF,            0,      0,  },	/* Turn off touch screen module */
	{ PF_PCH_PROCHOT_OFF, 		0,      0,  },
	{ PF_KBC_RST_ON, 	    	0,		0,  },
	{ S0_S3Variable, 	   		0,		0,  },  // always in the end of tabel
};

/**
 * @brief Performs the power-off sequence for S5 sleep state.
 *
 * This function executes a series of hardware control operations to turn off
 * the SLP_SUS (Sleep Suspend), DPWROK_EC (Deep Power OK for EC), and S5 power rails,
 * followed by disabling DSW_ON for the CPU. A short delay is introduced to ensure
 * proper sequencing between operations.
 *
 * @return UINT8 Returns 1 upon completion of the power-off sequence.
 */
UINT8 PF_DS5_SLP_SUS_ON_OFF(void)
{
	SLP_SUSON_OFF();
	DPWROK_EC_OFF();
	Delay1MS(2);
	S5_OFF();
	//DSW_ON_DIS();		// Turn off DSW_ON for CPU
	return 1;
}

/**
 * @brief Checks if the SLP_SUS (Sleep Suspend) signal is deasserted.
 *
 * This function reads the state of the SLP_SUS signal using Read_SLP_SUS().
 * If the signal is deasserted (returns FALSE), it indicates that the system
 * can proceed to the next power function. Otherwise, it continues waiting.
 *
 * @return UINT8
 *         - 1 (TRUE): SLP_SUS is deasserted, proceed to next power function.
 *         - 0 (FALSE): SLP_SUS is still asserted, continue waiting.
 */
UINT8 PF_S5_WAIT_SLP_SUS(void)
{
	if (!Read_SLP_SUS())
	{
		return (1); /* TRUE: Next Power Function */
	}

	return (0);     /* FALSE: Continues Waiting */
}

/**
 * @brief Handles the SLP_SUS_ON signal in the S5 power state.
 *
 * This function triggers the SLP_SUSON_ON() routine to turn on VCC_PRIM power,
 * which is responsible for managing the SLP_SUS_ON signal when the system is in the S5 (soft off) state.
 * After executing the routine, the function returns 1 to indicate successful execution.
 *
 * @return UINT8 Returns 1 upon successful execution.
 */
UINT8 PF_S5_SLP_SUS_ON_ON(void)
{
	SLP_SUSON_ON();
	return 1;
}

/**
 * @brief Sets the system power state to S5 and checks for adapter pin status.
 *
 * This function sets the global power state variable to SYSTEM_S5. If the adapter pin
 * is set in the u8POWER_FLAG1 flag, it logs the shutdown cause as SC_SystemDS5Star
 * by calling ShutdownCauseFIFO().
 *
 * @return Always returns 1.
 */
UINT8 DS5_S5Variable(void)
{
	u8System_Pwr_State=SYSTEM_S5;

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
	{
		ShutdownCauseFIFO(SC_SystemDS5Star);    // setup shutdown case
	}

	return 1;
}

/**
 * @brief Sets the system power state to SYSTEM_DS5 and returns 1.
 *
 * This function updates the global variable `u8System_Pwr_State` to indicate
 * that the system is now in the DS5 power state. It always returns 1.
 *
 * @return Always returns 1.
 */
UINT8 S5_DS5Variable(void)
{
	u8System_Pwr_State=SYSTEM_DS5;
	return 1;
}

/*
 *  Do S5 -> DS5 power sequnce
 */
const sPowerSEQ  asPowerSEQS5DS5[]=
{
	{ 0x0000, 0, 0,  }, // Dummy step always in the top of tabel
	{ PF_RSMRST_ON,         0,      0,  },
	{ PF_DS5_SLP_SUS_ON_OFF,0,      0,  },
	{ S5_DS5Variable,       0,      0,  },  // always in the end of tabel
};

/*
 *  Do DS5 -> S5 (S5*) power sequnce
 */
const sPowerSEQ  asPowerSEQDS5S5[]=
{
	{ 0x0000, 0, 0,  }, // Dummy step always in the top of tabel
	{ PF_Check_ACPRESENT,   3,      0,  },
	{ PF_S5_SLP_SUS_ON_ON,  15,     0,  },
	{ PF_RSMRST_OFF,        0,      0,  },
	{ DS5_S5Variable,       0,      0,  },  // always in the end of tabel
};

/**
 * @brief Initializes system variables and hardware states when transitioning to S0 (working) power state.
 *
 * This function is responsible for configuring various system flags, hardware devices, and platform-specific
 * features when the system enters the S0 (fully on) state from a lower power state (such as S3/S4/S5).
 * It handles LED states, power flags, wakeup sources, thermal tables, SMBus, mailbox buffers, and device enablement.
 * Platform-specific and feature-specific initialization is performed via conditional compilation.
 *
 * Main actions performed:
 * - Resets system state step and sets power-on flag.
 * - Configures power LED and disables LED dimming mode.
 * - Initializes thermal tables and platform-specific power state.
 * - Initializes SMBus and clears mailbox buffer if supported.
 * - Configures wakeup features and clears related event flags.
 * - Sets panel brightness adjustment.
 * - Initializes fan and enables default devices (e.g., WWAN, touchpad).
 * - Resets CPU thermal and touchpad variables.
 * - Enables write protection and other HP-specific features if defined.
 * - Sets up GSENSOR and related flags for Cool Sense support.
 * - Clears suspend/enter flags and debug information if enabled.
 * - Handles deep sleep, host OBF workaround, and clears ship storage mode fail status.
 * - Resets sleep type and configures touchpad/keyboard state if lid is open.
 * - Initializes S3 resume workaround timers and error LED state.
 * - Resets keyboard backlight and touchpad LED timers.
 * - Performs IO MCU reset if supported.
 *
 * @note Many actions are controlled by compile-time macros for platform and feature support.
 */
void OEM_SX_S0CommVar(void)
{
	u8System_Sta_Step = 0x00;
	SET_MASK(u8POWER_FLAG1,power_on);
#ifdef AMD_MODERN_STANDBY_S3

	if (IS_MASK_CLEAR(u8KBLed_Event,CS_Leave_LED))
	{
		/*
		 * Configure LED state in power on
		 */
		LED_DimmingMode_Disable();
		PWRLED1_GPIO();
		PWRLED1_ON();
	}

#ifdef AMD_STT_V20
	u8APML_Counter = 4;
#endif
#else
	LED_DimmingMode_Disable();
	PWRLED1_GPIO();
	PWRLED1_ON();
#endif
#ifdef HP_BAT_SHIP_MODE
	ShipMode_Off();
#endif
#if (HP_GAMING_MODEL)
	HpOghInit();
#else
	InitThermalTable1();
	InitThermalTable2();
#endif
#if (PLATFORM_ID == AMD_PLATFORM)
	AmdSetSystemPowerState(PState_SxS0);
#else
	IntelSetSystemPowerState(PState_SxS0);
#endif
	InitSMBus();
#if (MAILBOX_RW_ECRAM)
	ClearMBoxBuffer();
#endif
	/*
	 * Configure Wakeup feature
	 */
	CLEAR_MASK(u8EC_PSW,ec_lan_wake);
#if (HP_TWO_RTC_TIMER)
	CLEAR_MASK(u8EC_PSW,(ec_rtc_wake+ec_rtc_wake_in_ac));
#else
	CLEAR_MASK(u8EC_PSW,ec_rtc_wake);
#endif
	CLEAR_MASK(u8EC_PSW,(ec_bt_wake+ec_automation));
#if (EC_ELPM_SUPPORT)
	//write clear event status
	ELPMSCSR = 0xE9;
	CLEAR_MASK(u8PowerSeq_Flag,eLPM_PWRBTN);
#endif //EC_ELPM_SUPPORT

	/*
	 * Configure panel brightness
	 */
	if (u8Brightness_Adj==0x00)
	{
		u8Brightness_Adj = (u8Brightness-1);
	}
	else
	{
		u8Brightness_Adj--;
	}

	/*
	 * Configure default Thermal variables
	 */
	FanInitOn();
	/*
	 * Configure device in power on
	 */
	SET_MASK(u8DEVICE_FLAG,bios_wwan_en);   /* default : turn on WWAN power */
	SET_MASK(u8DEVICE_FLAG1,bios_wwan_led);  /* default : Enable WWAN LED Signal */
#if (PLATFORM_ID == AMD_PLATFORM)
	u8CPU_TjMax = CPU_Tjmax_100W;
#else
	u8CPU_TjMax = 0x00;
#endif
#ifdef PECI_SUPPORT
	u8CPU_TjMax_Read_Time = 0x00;
	PECI_SetFunctionDelay(PECI_DelayTime);  // Delay 5sec // 5000(5000*1ms)
#endif
	u8TPD_Mode = F_TP_Enable;           /* Default enable touch pad */
	u8Touchpad_Mode_Last = u8TPD_Mode;
	u8Disable_ME_Hotkey=0x00;
	u16Dealy_Prime_Off=0x00;
#if (VGA_TEMP_SENSOR_SUPPORT)
	u8GPU_Offset_Temp = GPUTempOffset;
#endif
#ifdef HP_WRITE_PROTECT
	HLPC_WriteProtectEnable0();
	HLPC_WriteProtectEnable1();
	HLPC_WriteProtectEnable2();
	HLPC_WriteProtectEnable3();
#endif
#ifdef HP_BSOD_HOTKEY
	u8BSOD_Hotkey = 0x00;
#endif
#ifdef HP_GSensor
	u8GS_Bx_Threshold=0x03;
	u8GS_Mobile_Time=0x02;
#endif
	u8BAT1_ROSC_Low = 0x00;
	SET_MASK(u8GSENSOR_STATUS,gs_support);    		//[GS] support Cool Sense
	SET_MASK(u8GSENSOR_STATUS,cool_sense_support);    //[GS] support Cool Sense
	SET_MASK(u8GSENSOR_STATUS,gs_motion_state);      //[GS]
	SET_MASK(u8SYS_MISC2,poll_g_sensor);              		//Auto Polling GS in S0
	CLEAR_MASK(u8POWER_FLAG1,enter_sus);
	// AC mode in DeepSleep, wake up system every 120 second
#if (EC_PORT_80H_DEBUG)
	EC80PortDebugClearBRAM();
	SPCTRL1 = (0xC0 + INIT_I2EC);		/* set P80LEN and ACP80 of SPCTRL1 */
#if (EC_PORT_80H_DEBUG_GPIO)
	P80_CLK_Ctrl() = OUTPUT;
	P80_DATA_Ctrl() = OUTPUT;
#endif
#endif
#if (EXT3_WAKE_SUPPORT)
	DeepSleepMode = 0;
#endif
#if (HOST_OBF_WA)
	u8HOST_OBF_RST_TIMER = 0x00;
#endif
	ClearShipStorageModeFailStatus();

	if (u8SLEEP_TYPE !=0x03)
	{
		u8SLEEP_TYPE = 0;
	}

	if (IS_MASK_CLEAR(u8EVENT_STATUS,evt_lid))
	{
		/* Lid is open */
		SetupTouchpadLed();	/* setup TP status and LED */
		CLEAR_MASK(u8KBTP_MISC2,kb_disable_by_lid);
		CLEAR_MASK(u8KBTP_MISC1,tpd_send_ok);    	//0: already send
	}

	u8S3_Resume_WA1 = 30;  // when ACPI mode after 30sec(1sec*30)
	u8S3_Resume_WA2 = 180; // just check with 30+180sec=210sec.
	u8S3_Resume_WA3 = 6;

	if (u8BIOS_SerrLED == 0)
	{
		u8SYS_ERR_LED = 0;
		u16CPU_Present_Count = 700;
	}

#if 0
	ChkTouchpadVendor();
#endif
#ifdef AMD_STT_V20
	//STT_Thermistor_exist = TRUE;	// Change AMD STT 2.1 default setting from thermal IC to thermistor
#endif
	u8KBLed_Timer = 0;
	CLEAR_MASK(u8KBLed_Event,KB_BL_OFF_BY_Timeout);
	CLEAR_MASK(u8KBLed_Event,TP_work_onoff);	// clear kacklit timeout counter!!
#if (IO8013_SUPPORT)
	IO_MCU_RST_OFF();
#endif
}

/**
 * @brief Handles the transition of system variables and hardware states when entering the S0 (working) power state.
 *
 * This function performs the following actions:
 * - Sets the system power state to S0.
 * - Handles wake event logic for Windows 11 24H2, resetting SCI/SMI events as needed.
 * - Enables WUI4 and WUI63 wake-up interrupts if supported.
 * - Calls OEM-specific S0 transition handler.
 * - Clears and sets various system and battery status flags to ensure proper power and charging behavior.
 * - Enables smart charger configuration.
 * - Notifies PD controller of Sx to S0 transition.
 * - Detects keyboard backlight support and updates system status accordingly.
 * - Optionally clears GPU Dx state buffer.
 * - Clears IEC 62368 safety-related flags if supported.
 *
 * This function is typically called during the system's transition from a sleep (Sx) state to the working (S0) state.
 */
void SX_S0CommVar(void)
{
	u8System_Pwr_State=SYSTEM_S0;
	ResetSCIEvent();
	ResetSMIEvent();
#if (LPCRST_WUI4_Support)
	Enable_WUI4();
#endif
#if (PLTRST_WUI63_Support)
	Enable_WUI63();
#endif
	//#if (EC_S5_ADC_OFF_SUPPORT)
	//	DACPWRDN=0x00;
	//#endif
	OEM_SX_S0CommVar();
	CLEAR_MASK(u8EVT_Status1,Wait_PSW_Off);   		// Re-debounce power button for passing DNBSWON to PCH
	CLEAR_MASK(u8BAT1_CHARGE_STATUS,bat_block_charge);   // for ship mode disable charger
	CLEAR_MASK(u8BAT1_STATUS,bat_shipmode_error);   // ship mode for SMBus error
	CLEAR_MASK(u8RTM_EVENT,stop_smbus);          	//
	SET_MASK(u8SYS_MISC5,full_keys_mode);           // default full keyboard
	CLEAR_MASK(u8SYS_MISC2,force_shutdown);       	//
	CLEAR_MASK(u8SYS_MISC1,local_hot_to_s4);
	EnableConfigSmartCharger();
	oem_pd_SXToS0();

	// Check KB_BL_DET pin to notify BIOS system is support KBD backlit or not!!
	if (Read_KB_BL_DET())
	{
		// Support KBD backlit sku!!
		SET_MASK(u8SYSTEM_STATUS,KBLED_Support);
	}
	else
	{
		// Non-KBD backlit sku!!
		CLEAR_MASK(u8SYSTEM_STATUS,KBLED_Support);
	}

	// reset VGADx state buffer!!
	//ClearGPUDxBuffer();
#if (IEC62368_SUPPORT)
	CLEAR_MASK(u8SYS_MISC6,thm_iec_62368);
	CLEAR_MASK(u8SYS_MISC6,fan_override);
	CLEAR_MASK(u8CPU_Prochot_Cause,Safety_62368);
	CLEAR_MASK(Thermal62368Status, Trigger62368SetWatt);
#endif
}

/**
 * @brief Handles the transition from S5 (soft off) to S0 (working) power state.
 *
 * This function performs various initializations and state updates required when the system
 * transitions from the S5 (soft off) state to the S0 (working) state. It includes hardware
 * and software setup such as thermistor value handling, communication variable setup,
 * debug GPIO configuration, key IRQ enabling, power delivery (PD) port handling,
 * keyboard backlight event management, UART message status updates, and platform-specific
 * workarounds. It also manages keyboard backlight animation modes and resets related counters.
 *
 * Conditional compilation is used to include or exclude features based on platform and
 * configuration macros.
 *
 * @return UINT8 Returns 1 upon successful completion of the transition setup.
 */
UINT8 S5_S0Variable(void)
{
	//UINT32 i = 0;
#if (EC_THERMISTOR_SUPPORT)
	u8Thermistor_Val_Last = BRAM[60];
	BRAM[60] =0;
#endif
	SX_S0CommVar();
#if (EC_PORT_80H_DEBUG_GPIO)
	P80_CLK_Ctrl() = OUTPUT;
	P80_DATA_Ctrl() = OUTPUT;
#endif
#if (EC_S5_KEYSCAN_OFF_SUPPORT)
	Enable_Any_Key_Irq();
#endif
#if 0	// NLX
#if (TYPEC_PD_SUPPORT && (TYPEC_PD_TYPE & IFX_PD))
	{
		if (System_Pd_type == IFX_PD)
		{
			u8PD_DoProc = OEM_Disable_PORT;    // (1) - Disable PD port firstly.
			// u8PD_PortEnable_Count = 3;
			u8PD_PortEnable_Count = 4;            // (2) - Wait 4 sec then enable PD port.
			CLEAR_MASK(u8TypeC_Port_Enable,AlreadyEnable1);
		}
	}
#endif
#endif
	// bStorageWA1  = 8;
	// set EC WDT WA
	CLEAR_MASK(u8AMP_State,AMP_StartupMono);
#if (UCSI_SUPPORT)
	UcsiInit(UCSI_Data);
#endif
	CLEAR_MASK(u8SYSTEM_FLAG1, oobe_kbled_status);
	CLEAR_MASK(u8SYS_MODEL, oobe_status);

	if (IS_MASK_CLEAR(u8EVENT_STATUS,evt_lid))
	{
		CLEAR_MASK(u8KBLed_Event,KB_BL_OFF_BY_Lid);
	}
	else
	{
		SET_MASK(u8KBLed_Event,KB_BL_OFF_BY_Lid);
	}

	SET_MASK(u8GPU_Event,need_send_Q46);
#ifdef UART_DEBUG
	TxMsg_EnterS5toS0();
#endif
#if (HP_BLT_SUPPORT)
	BatteryAlertMessage();
#endif
#if (TYPEC_PD_SUPPORT)
	/* RTK PD WA */
	oem_pd_S5ToS0();
#endif
	SET_MASK(u8SYSTEM_FLAG3,bCold_Boot);
	SET_MASK(u8Uart_Msg_Status,Msg_Sts_EC);
	SET_MASK(u8Uart_Msg_Status,Msg_Sts_Seq);
	SET_MASK(u8Uart_Msg_IO_Flag,Msg_QEvt);
	SET_MASK(u8Uart_Msg_IO_Flag,Msg_IO_686C);
	SET_MASK(u8Uart_Msg_IO_Flag,Msg_IO_6064);
	SET_MASK(u8Uart_Msg_Device,Msg_Adapter);
	SET_MASK(u8Uart_Msg_Device,Msg_ECInputEvent);
	SET_MASK(u8Uart_Msg_Device,Msg_Battery);
	SET_MASK(u8Uart_Msg_Device,Msg_Temperature);
	SET_MASK(u8Uart_Msg_Device,Msg_Charger);
	/* Only for consistancy of function type Change function type from
	 * (void *)(funcPtr)(void) to (UINT8 *)(funcPtr)(void)
	 */
#if 0
	ITE_DBG00 = 0xBB;

	while (ITE_DBG00);

#endif
	GetKBBL_SKU_ID();
#if (HP_4ZONE_PWRON_ANIMATION)

	if (u8SKU_ID == FourZone_RGB)
	{
		/* Disable power on animation if keyboard backlight status is OFF */
		if ((u8KBLed_Status_Last == KBBL_OFF)
#if (HP_25C2_RGB_KB_OOBE_ANIMATION)
				&& (u8LEDSpecialModeForce == FALSE)
#endif
		   )
		{
			u8LEDSpecialModeRunCnt = 0;
			u8LEDSpecialMode = 0;
		}
		else
		{
			u8LEDSpecialModeRunCnt = HP_4ZONE_PWRON_ANIMATION_TIMES;
			u8LEDSpecialMode = 0;
			SET_MASK(u8LEDSpecialMode, LedPwrOn_Animation);
		}
	}

#endif
	u8FourZoneKBBLMode1 = ((Backlight_Green << 4) | (Backlight_Red));	// Default Zone1 = Red, Zone2 = Green
	u8FourZoneKBBLMode2 = ((Backlight_White << 4) | (Backlight_Blue));	// Default Zone3 = Blue, Zone4 = White
	u8FourZoneKBBLTestMode = 0; 										// Default turn off
#ifdef AMD_FW18_WA
	u8APU_FW18_WDT = 32;
#endif
#ifdef HP_GAMING_EXT_MCU_KEYBOARD
	SET_MASK(u8MCUKB_MISC1, MCUKB_UpdateSysSts+MCUKB_UpdateControl);
#endif
	return 1;
}

/**
 * @brief Handles the transition from S3 (suspend to RAM) to S0 (working) power state.
 *
 * This function performs necessary operations when the system wakes from S3 to S0.
 * It clears specific power and amplifier state flags, configures debug GPIOs if enabled,
 * sets the keyboard S3-on timer, and handles platform-specific wake events and delays.
 *
 * Key operations:
 * - Clears AMP_StartupMono and enter_sus flags.
 * - Configures debug GPIOs for port 80h if enabled.
 * - Sets keyboard S3-on timer to 30.
 * - Sends a key event if the wake source is keyboard (for WIN11_24H2_WAKE_EVENT).
 * - Sends debug messages if UART_DEBUG is enabled.
 * - Handles Type-C PD transition if supported.
 * - Sets keyboard buffer delay based on platform and configuration.
 *
 * @return UINT8 Always returns 1 to indicate successful transition handling.
 */
UINT8 S3_S0Variable(void)
{
	SX_S0CommVar();
	CLEAR_MASK(u8AMP_State,AMP_StartupMono);
	CLEAR_MASK(u8POWER_FLAG1,enter_sus);
#if (EC_PORT_80H_DEBUG_GPIO)
	P80_CLK_Ctrl() = OUTPUT;
	P80_DATA_Ctrl() = OUTPUT;
#endif
#ifdef AMD_MODERN_STANDBY_S3
	/* For AMD Modern Standby S3
	   OS keep in S0ix and no keyboard initialize after resume */
	u8KB_S3_On_Time = 3;
#else
	/* For Normal Sleep (SaveToRam),
	   System need 3 sec to keyboard initialize after resume */
	u8KB_S3_On_Time = 30;
#endif
#ifdef WIN11_24H2_WAKE_EVENT
	/*
	 * Keep EC Q-Event when system from M.S and OS will query wake source when
	 * resume.
	 */

	if (u8SYS_WAKE_SOURCE != 0)
	{
		if (IS_MASK_SET(u8SYS_WAKE_SOURCE, acin_wake))
		{
			ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
		}
		else if (IS_MASK_SET(u8SYS_WAKE_SOURCE, bat_wake))
		{
			ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_NORMAL);
		}
		else if (IS_MASK_SET(u8SYS_WAKE_SOURCE,lid_wake))
		{
			ECQEvent(Q_LID_SWITCH_EVENT, SCIMODE_NORMAL);
		}
	}

#endif
#ifdef UART_DEBUG
	TxMsg_EnterS3toS0();
#endif
#if (TYPEC_PD_SUPPORT)
	oem_pd_S3ToS0();
#endif
#if KB_OS_INIT_DELAY
#ifdef AMD_MODERN_STANDBY_S3
	/*
	 * After check AMD platform from M.S to S0, OS no send any command to KBC
	 * just need short time delay or no delay to send key code to OS.
	 * Any key wake from M.S will high fail rate when delay time set to 1.5 sec
	 */
	u8GetKbbufDelay = T_AD_AE_S3_DELAY_TIME;
#else
	u8GetKbbufDelay = T_AD_AE_DELAY_TIME;
#endif
#endif
	return 1;
}

/**
 * @brief Enables the keyboard by decrementing the S3-on timer if the system is in S0 state.
 *
 * This function checks if the system is currently in the S0 power state. If so, and if the
 * keyboard S3-on timer (`u8KB_S3_On_Time`) is not zero, it decrements the timer by one.
 * This may be used to control how long the keyboard remains enabled after a specific event.
 *
 * @note The function references `SystemIsS0` to determine the power state and modifies
 *       the global variable `u8KB_S3_On_Time`.
 *
 * @todo Check the interaction with `service_scan()` as indicated by the comment.
 */
void EnableKeyboard(void)		// [CHECKED] NEED TO CHECK service_scan()
{
	if (SystemIsS0)
	{
		if (u8KB_S3_On_Time != 0x00)
		{
			u8KB_S3_On_Time--;
#ifdef AMD_MODERN_STANDBY_S3

			if ((!u8KB_S3_On_Time)&&u8KB_Wake_entry)
			{
				if (K_KEY_FN == u8KB_Wake_entry)
				{
					simple_code(0x65, MAKE_EVENT);            // undefine key make code
					simple_code(0x65, BREAK_EVENT);           // undefine key break code
				}
				else
				{
					Send_Key(u8KB_Wake_entry, MAKE_EVENT);
					Send_Key(u8KB_Wake_entry, BREAK_EVENT);
				}

				u8KB_Wake_entry = 0x00;
			}

#endif
		}
	}
}

/**
 * @brief Resets and initializes various system variables and hardware states when transitioning
 *        from S0 (working) to Sx (sleep/hibernate/off) power states.
 *
 * This function performs a comprehensive reset of system flags, variables, and hardware controls
 * to ensure a clean state when the system is leaving the S0 power state. It handles clearing
 * status flags, resetting event variables, turning off fans and LEDs, and preparing the system
 * for low-power or shutdown modes. Platform-specific and feature-specific resets are also included
 * via conditional compilation.
 *
 * Key actions performed:
 * - Resets system step and miscellaneous status variables.
 * - Clears power, ACPI, and crisis key flags.
 * - Resets SCI events, debug variables, and exits debug modes.
 * - Turns off fans and LEDs.
 * - Clears battery, factory, and GSENSOR status flags.
 * - Handles platform-specific and feature-specific resets (e.g., AMD, HP, RTC, lighting control).
 * - Prepares battery for ship/storage mode if required.
 * - Ensures all relevant hardware and software states are set to default for Sx entry.
 *
 * This function should be called as part of the power sequence when transitioning out of S0.
 */
void OEM_S0_SXCommVar(void)
{
	u8System_Sta_Step = 0x00;
	// CLEAR_MASK(u8SYS_MISC1,action_key_en);
	ResetSCIEvent();
	ResetDebugTemperatureVariable();
	ExitOcpDebugMode();
	FanInitOff();
	CLEAR_MASK(u8POWER_FLAG1,power_on);
#ifdef AMD_MODERN_STANDBY_S3

	if (SystemIsS4 || SystemIsS5 || SystemIsDS5)  // workaround to avoid MS resume BIOS no send cmd_87
	{
		CLEAR_MASK(u8SYS_MISC1,acpi_os);
	}

#else
	CLEAR_MASK(u8SYS_MISC1,acpi_os);
#endif
	u8CRISIS_KEY_STATUS=0x00;
	u8CrisisKey_Status_Step = 0x00;
	CLEAR_MASK(u8POWER_FLAG1,enter_sus);
	ClearPCUVariables(1);                           // clear BatDebug and bat1_force_dischg
	CLEAR_MASK(u8PowerSeq_Flag,EC_Request_S0S5);
	u16EC_S0_To_S5_WDT = 0x00;
	u8EC_S0_To_S5_Retry = 0x00;
	u8Disable_ME_Hotkey=0x00;
	CLEAR_MASK(u8BAT1_STATUS,bat_critical_in_s3);
	CLEAR_MASK(u8FACTORY_MODE,FnKeyScanCode);
	// Follow spec
	S0_SXTurnOffLED();
#if (HP_AMD_FAN_POLICY_25C1)

	/*
	 * The Fan control by default theraml table with board sensor  and not to
	 * turn off fans when system enter M.S fn-#5 and SLP_S3# become low
	 */
	if (!u8HOST_CS_FLAG)
#endif
	{
		Fan1FullOff();
		Fan2FullOff();
	}

	CLEAR_MASK(u8GSENSOR_STATUS,gs_motion_state);
#ifdef HP_BSOD_HOTKEY
	u8BSOD_Hotkey = 0x00;
#endif
	u8BIOS_CMD =0;
	CLEAR_MASK(u8SYS_MISC1,amd_gpu_ready);
	CLEAR_MASK(u8SYS_MISC1,amd_gpu_init);
#if (EC_RTC_TIMER_SUPPORT)
	CLEAR_MASK(u8RTC_Misc,EC_RTC_Calibrating);
#endif
#if (EC_PORT_80H_DEBUG_GPIO)
	P80_CLK_Ctrl() = INPUT;
	P80_DATA_Ctrl() = INPUT;
#endif
#if (EC_RTC_TIMER_CAL_SUPPORT)
	u8RTC_Cal_Delay_Offset = bRTC_Cal_Delay_Offset_Default;
#endif
	CLEAR_MASK(u8RTM_EVENT,(gpu_hot_to_s4+cpu_hot_to_s4));

	if ((u8SHIP_HotKey==0x03) && IS_MASK_SET(u8BAT1_MISC3,scu_mode))
	{
		/*
		 * WinKey + Backspace Key
		 */
#if (HP_BAT_SHIP_MODE_23C1)
		u8BAT1_SHIP_MODE_STEP = Bat_Ship_mode_Start_SCU;
#else
		u8BAT1_STORAGE_MODE_STEP = Bat_Storage_mode_Start_SCU;
#endif
	}

	u8SHIP_HotKey = 0;
	CLEAR_MASK(u8BAT1_MISC3,scu_mode);
	u8FACTORY_LED_TEST1 = 0;
	u8FACTORY_LED_TEST2 = 0;
	u8FACTORY_LIGHT_LED_TEST = 0;
#ifdef HP_BLT_LCAP_DEBUG
	u16BAT1_FCC_DEBUG = 0;				/* Clear Debug FCC value */
#endif
#if (LIGHTING_CONTROL)
	LED_Init = 0;						/* Start LED Driver IC initial process */
	LED_Driver = 0;
#endif
#if (HP_BLT_SUPPORT)
	/* Keep battery changed notice flag for BIOS read.
	 * Request BIOS to clear this flag after BIOS read */
	u8BAT1_ALERT_MSG &= bat1_msg_changed;
#endif
#ifdef SUPPORT_MCPP_WDT
#if (PLATFORM_ID == AMD_PLATFORM)
	PM2_Cmd_B1();
#endif
#endif
	CLEAR_MASK(u8SYSTEM_FLAG3,bCold_Boot);
}

/**
 * @brief Resets and clears various system variables and hardware states when transitioning from S0 to SX (sleep) power states.
 *
 * This function performs a comprehensive reset of communication variables, hardware control flags, and system states
 * to ensure a clean transition from the S0 (working) state to SX (sleep/standby) states. It handles platform-specific
 * features such as PECI, PS2/TouchPad, Type-C PD, and AMD-specific workarounds, as well as general housekeeping tasks
 * like clearing system flags, resetting hotkeys, and disabling watchdog timers.
 *
 * Conditional actions are performed based on compile-time feature macros, including:
 * - Clearing PECI variables and stopping PECI power control steps.
 * - Clearing pending TouchPad data for PS2 interface.
 * - Resetting keyboard and system flags.
 * - Initializing SMBus and mouse driver state.
 * - Clearing BIOS option modes and wake sources.
 * - Resetting battery critical timers and actions.
 * - Enabling smart charger configuration.
 * - Handling Type-C PD firmware update state.
 * - Clearing IEC 62368 and CPU/GPU PROCHOT causes.
 * - Clearing AMD STT and FW18 watchdog parameters if applicable.
 *
 * This function should be called during system power state transitions to ensure all relevant variables and hardware
 * controls are properly reset.
 */
void S0_SXCommVar(void)
{
#ifdef PECI_SUPPORT
	PECI_ClearPSTVariables();
	PECI_ClearTCVariables();
	SetPECIPowerCtrlStep(PECI_Step_Stop);
#endif
#if (PS2_interface&&TouchPad_only)
	PowerOffClearTPPendingData();
#endif
	CLEAR_MASK(KBHISR,SYSF);
	Ccb42_SYS_FLAG=0;
	Hook_KBRSTON();
	Hook_A20OFF();
	InitSMBus();
	MouseDriverIn = 0;
	OEM_S0_SXCommVar();
	CLEAR_MASK(u8BIOS_OPTION_MODE,(bios_recovery_mode+thermal_factory_mode+bios_fan_fullon));
	u8SYS_WAKE_SOURCE = 0;
#ifdef AMD_MS_WAKE_DEBUG
	u8MSWake_Code = 0;
#endif
	u8BAT1_Critical_Time = 0;
	u8BAT1_Critical_Action = 0;
	EnableConfigSmartCharger();

	// set TP_OFF pin to input function to avoid leakage
	if (SystemIsS3)
	{
		;
	}
	else
	{
		//TP_EN_CTRL=INPUT;
	}

#ifdef HP_CONNECTEDSTANDBY
	u8Cs_Entry_LedOff = 0;
	u8Cs_Exit_SyncRTC = 0;
#endif // HP_CONNECTEDSTANDBY
	u8BIOS_SerrLED = 0;
#if (TYPEC_PD_SUPPORT && I2C_TRANSFER_TUNNEL_SUPPORT)
	pd_fw_update_start_stop(FALSE);
#endif
	oem_pd_S0ToSX();
	CLEAR_MASK(u8BIOS_OPTION_MODE,bios_advance_mode);
	u8BIOS_Menu_HotKey=0;
#if (IEC62368_SUPPORT)
	CLEAR_MASK(u8SYS_MISC6, thm_iec_62368);
	CLEAR_MASK(u8SYS_MISC6,fan_override);
	CLEAR_MASK(u8CPU_Prochot_Cause,Safety_62368);
	CLEAR_MASK(Thermal62368Status, Trigger62368SetWatt);
#endif
	u8CPU_Prochot_Cause = 0;
#ifdef AMD_STT_V20
	apml_clear_param();
#endif
#ifdef AMD_FW18_WA
	/* Disable FW18 Watchdog Timer when system enter S3/S4/S5 */
	u8APU_FW18_WDT = 0;
#endif
	u8KB_Wake_entry = 0x00;
	u8KB_S3_On_Time = 0x00;
}


/**
 * @brief Handles the transition of system variables and hardware states from S0 (working) to S5 (soft off) power state.
 *
 * This function performs a comprehensive reset and cleanup of various system flags, hardware states, and variables
 * when the system transitions from the S0 state to the S5 state. It ensures that all relevant subsystems, such as
 * keyboard backlight, power flags, thermal sensors, Type-C PD, and platform-specific power states, are properly
 * reset or disabled. The function also handles special cases for OOBE (Out-Of-Box Experience) status, battery safety,
 * diagnostic modes, and platform-specific features (AMD/Intel).
 *
 * Key operations include:
 * - Clearing OOBE and keyboard LED status flags.
 * - Resetting keyboard backlight and brightness settings.
 * - Clearing power, system, and event flags.
 * - Disabling touchpad and any key IRQs if supported.
 * - Handling battery safety and storage mode conditions.
 * - Resetting Type-C PD, ESPI, and debug interfaces as needed.
 * - Invoking platform-specific power state transitions.
 * - Clearing diagnostic and test modes.
 * - Ensuring consistency of function return type.
 *
 * @return UINT8 Always returns 1 to indicate successful execution.
 */
UINT8 S0_S5Variable(void)
{
	u8System_Pwr_State = SYSTEM_S5;
	/* clear lid open wake S4 debug flag */
	u8LID_WAKE_Debug = 0;
	u8BOOT_Debug = 0;
	/* clear OGH write GPU Dx state debug flag */
	CLEAR_MASK(u8GPU_Event,hp_ogh_gpu_dx);

	if (IS_MASK_SET(u8SYS_MODEL, oobe_status) || IS_MASK_SET(u8SYSTEM_FLAG1, oobe_kbled_status))
	{
		/* if keep in OOBE status then clear OOBE flag first!! */
		CLEAR_MASK(u8SYS_MODEL, oobe_status);
		CLEAR_MASK(u8SYSTEM_FLAG1, oobe_kbled_status);
		/* Change backlit stauts to default off mode!! */
		u8KBLed_Status = KBBL_OFF;
		u8KBLed_Status_Last = KBBL_OFF;
		Set_KBLED_PWM();

		/* For OGH get KB brightness status */
		if ((u8SKU_ID == FourZone_RGB) || (u8SKU_ID == OneZone_RGB))
		{
			u8Wmi_Brightness = 0;
			u8Wmi_Brightness_ON_OFF = u8Wmi_Brightness;
			u8Wmi_Brightness_ON_OFF_back= u8Wmi_Brightness;
		}
	}

	CLEAR_MASK(u8SYSTEM_FLAG1,uma_only_mode);
	CLEAR_MASK(u8KBLed_Event,CS_Leave_LED);
	S0_SXCommVar();
#if (EC_S4S5_FASTBOOT_SUPPORT)
	u16Do_PwrSeq_Dbg = EC_S4S5_FASTBOOT_TIME;
#endif
#if (EC_PORT_80H_DEBUG_GPIO)
	P80_CLK_Ctrl() = INPUT;
	P80_DATA_Ctrl() = INPUT;
#endif
#if (EC_S5_KEYSCAN_OFF_SUPPORT)
	Disable_Any_Key_Irq();
#endif
	//#if (EC_S5_ADC_OFF_SUPPORT)
	//	DACPDREG=0x03;
	//#endif
	CLEAR_MASK(u8POWER_FLAG2,quickweb_mode);
	CLEAR_MASK(u8POWER_FLAG3,quick_web_en);
	CLEAR_MASK(u8SYS_MISC3,local_sensor_fail);
	u8Thmister_Hot_Cnt = 0;
	u8SYS_WAKE_SOURCE = 0;

	if (u8SLEEP_TYPE == 0x05)
	{
	}

	//SysRamDebug(0x42);
	CLEAR_MASK(u8KBTP_MISC2,kb_disable_by_sensor);
#if (HP_BAT_SAFETY_SUPPORT)

	if (u8BAT1_RSOC <= 10)
	{
		CLEAR_MASK(u8BAT1_Safty_Status,SaftChgLockatFirst);
	}

#endif
	Led_Data = 0;
	TP_DISABLE_ON();  			/* Disable T/P */
#if (ESPI_INTERFACE_SUPPORT)
	CLEAR_MASK(u8ESPI_Status,VM_BOOT_DONE);
	CLEAR_MASK(u8ESPI_Status,VM_SUSACK_DONE);
	CLEAR_MASK(u8ESPI_Status,VM_PLTRST_LOW);
#endif
#if (PLATFORM_ID == AMD_PLATFORM)
	AmdSetSystemPowerState(PState_S0S5);
#else
	IntelSetSystemPowerState(PState_S0S5);
#endif
#if (TYPEC_PD_TYPE)
	oem_pd_S0ToS5();
#endif
#if (IO8013_SUPPORT)
	IO_MCU_RST_ON();
#endif
#if (HP_GAMING_MODEL)
	HpOghClearDplxSetting();
#endif
	GpuClearDplxSetting();
#if AMD_MUX_ERROR_SUPPORT
	// Do error handle each time of S4/S5.
	Reset_AMD_Error_Handle_Flags();
#endif /* AMD_MUX_ERROR_SUPPORT */
#ifdef UART_DEBUG
	TxMsg_EnterSxtoS5();
#endif
#if (EC_PORT_80H_DEBUG_MAXIM6958)
	MAX6958_init();
#endif
#ifdef HP_25C1_BATTERY_CHANGED
	SetBatteryChangedData();
#endif
#if 0	// NLX
#if (TYPEC_PD_SUPPORT && (TYPEC_PD_TYPE & IFX_PD))

	if (IS_MASK_CLEAR(u8SYS_MODEL,usb_charge_en)
			|| (u8BAT1_RSOC_L < USBMode_OFF_RSOC))
	{
		u8PD_DoProc = OEM_Disable_PORT;
		CLEAR_MASK(u8TypeC_Port_Enable,AlreadyEnable1);
	}

#endif
#endif
#if (HP_LID_BAT_STORAGE_MODE)

	// For sync BIOS u8SKU_ID with save value in EC eflash
	if (IS_MASK_SET(u8SYS_MISC4,sku_6u) && (u8SKU_ID_From_SPI != 0x5A))
	{
#if (EC_ROM_LOG_SUPPORT)
		Oem_ReadECRomLog();
		u8SKU_ID_From_SPI = 0x5A;
		SPIBuffer[ECLOG_SKU_ID_FLG] = u8SKU_ID_From_SPI;
		Oem_SaveECRomLog();
#endif
	}
	else if (IS_MASK_CLEAR(u8SYS_MISC4,sku_6u) && (u8SKU_ID_From_SPI != 0x00))
	{
#if (EC_ROM_LOG_SUPPORT)
		Oem_ReadECRomLog();
		u8SKU_ID_From_SPI = 0x00;
		SPIBuffer[ECLOG_SKU_ID_FLG] = u8SKU_ID_From_SPI;
		Oem_SaveECRomLog();
#endif
	}

#endif
#ifdef HP_GAMING_EXT_MCU_KEYBOARD
	SET_MASK(u8MCUKB_MISC1, MCUKB_UpdateSysSts+MCUKB_UpdateControl);
#endif
	/* Only for consistancy of function type Change function type from
	 * (void *)(funcPtr)(void) to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/**
 * @brief Handles the transition of the system power state from S0 (working) to S3 (suspend to RAM).
 *
 * This function performs the necessary operations to switch the system into the S3 power state.
 * It updates system power state variables, sets relevant flags, configures debug and control
 * signals, and clears or sets various status bits as required for the transition. Additionally,
 * it handles optional features such as port 80h debug GPIO, S3 fast boot, touchpad wake support,
 * Type-C PD state changes, and UART debug messaging, depending on compile-time configuration.
 *
 * @return UINT8 Returns 1 to indicate successful execution of the transition sequence.
 */
UINT8 S0_S3Variable(void)
{
	u8System_Pwr_State=SYSTEM_S3;
	S0_SXCommVar();
	SET_MASK(u8POWER_FLAG1,enter_sus);
#if (EC_PORT_80H_DEBUG_GPIO)
	P80_CLK_Ctrl() = INPUT;
	P80_DATA_Ctrl() = INPUT;
#endif
#if (EC_S3_FASTBOOT_SUPPORT)
	u16Do_PwrSeq_Dbg = EC_S3_FASTBOOT_TIME;
#endif
#if (TouchPad_only)
#if (EC_S3_ITPD_WAKE_SUPPORT)
	u8TP_WAKE_STATUS = 0;
	u8TP_WAKE_STATUS2 = 0;
#endif
#endif
	CLEAR_MASK(u8SYS_MISC2,force_shutdown);
#if (TYPEC_PD_TYPE)
	oem_pd_S0ToS3();
#endif
#ifdef UART_DEBUG
	TxMsg_EnterS0toS3();
#endif
	return 1;
}

/**
 * @brief Triggers the transition from S3 (suspend to RAM) to S0 (working) power state.
 *
 * This function checks if the system is already in the S0 state. If not, it initiates
 * the power sequence step to transition from S3 to S0. If UART debugging is enabled,
 * it also sends a power state change message.
 */
void Oem_TriggerS3S0(void)
{
	if (SystemIsS0)
	{
		return;
	}

	SetPowerSeqStep(SYSTEM_S3_S0);
#ifdef UART_DEBUG
	TxMsg_PwrStateChg();
#endif
}

/**
 * @brief Triggers the transition from S5 (soft off) to S0 (working) power state.
 *
 * This function initiates the power sequence to transition the system from the S5 state to the S0 state.
 * It performs several actions based on compile-time feature flags:
 * - Sets the power sequence step to SYSTEM_S5_S0.
 * - Optionally sends a debug message if UART_DEBUG is enabled.
 * - Optionally enables any key IRQ if EC_S5_KEYSCAN_OFF_SUPPORT is enabled.
 * - Optionally triggers a delayed power-on in DC mode if EC_DC_CRISIS_HOTKEY_SUPPORT is enabled.
 * - Optionally checks and updates battery storage/ship mode logs if EC_ROM_LOG_SUPPORT is enabled.
 * - Resets SHIP LED mode and battery storage/ship mode steps.
 *
 * If the system is already in S0, the function returns immediately and does nothing.
 */
void Oem_TriggerS5S0(void)
{
	if (SystemIsS0)
	{
		return;
	}

	SetPowerSeqStep(SYSTEM_S5_S0);
#ifdef UART_DEBUG
	TxMsg_PwrStateChg();
#endif
#if (EC_S5_KEYSCAN_OFF_SUPPORT)
	Enable_Any_Key_Irq();
#endif
#if (EC_DC_CRISIS_HOTKEY_SUPPORT)
	DCModeDelayPowerOn();
#endif
#if (EC_ROM_LOG_SUPPORT)
	u8Check_Resume_Ren1 = EC_BatRomLog[1];
	ECBTemp2 = EC_BatRomLog[u8Check_Resume_Ren1+1];
	ECBTemp3 = (ECBTemp2&0xF0) >> 4;	// enter storage/ship mode event!!
	ECBTemp4 = (ECBTemp2&0x0F);			// Exit storage/ship mode event!!

	if (((ECBTemp3==StorgeEnterFromFACmd)||(ECBTemp3==StorgeEnterFromReEnter)||(ECBTemp3==StorgeEnterFromHotkey))&& ((ECBTemp4==StorgeExitFromLid)||(ECBTemp4==StorgeExitFromUnknow)))
	{
		//Storage Exit check
		OEM_BatteryStorgeModeLogUpdate(0, StorgeStopFromPwrBtn);
	}
	else if ((ECBTemp3==ShipModeEnterFromFACmd)||(ECBTemp3==ShipModeEnterFromReEnter))
	{
		//Ship Exit check
		OEM_BatteryStorgeModeLogUpdate(0, StorgeStopFromPwrBtn);
	}

#endif
	u8SHIP_LED_Mode = 0;
	u8BAT1_STORAGE_MODE_STEP = Bat_Storage_mode_Stop;
	u8BAT1_SHIP_MODE_STEP = Bat_Ship_mode_Stop;
}

/*
 * Check SUSB and SUSC
*/
/**
 * @brief Checks the SLP_S3 (Sleep S3) signal and updates the power sequence flag accordingly.
 *
 * This function clears the 'slps3_on' bit in the u8PowerSeq_Flag variable, then reads the SUSB signal.
 * If the SUSB signal is active (Read_SUSB() returns true), it sets the 'slps3_on' bit in u8PowerSeq_Flag.
 *
 * Typical usage is to monitor the S3 sleep state and update internal flags for power management logic.
 */
void CheckSLP_S3(void)
{
	CLEAR_MASK(u8PowerSeq_Flag,slps3_on);

	if (Read_SUSB())
	{
		SET_MASK(u8PowerSeq_Flag,slps3_on);
	}
}

/**
 * @brief Checks the SLP_S5 (Sleep S5) signal and updates the power sequence flag accordingly.
 *
 * This function clears the 'slps5_on' bit in the u8PowerSeq_Flag variable, then reads the SUSC (Suspend Control) signal.
 * If the SUSC signal is active, it sets the 'slps5_on' bit in the u8PowerSeq_Flag variable.
 *
 * Typical usage is to monitor the system's transition into or out of the S5 (soft off) power state.
 */
void CheckSLP_S5(void)
{
	CLEAR_MASK(u8PowerSeq_Flag,slps5_on);

	if (Read_SUSC())
	{
		SET_MASK(u8PowerSeq_Flag,slps5_on);
	}
}

/**
 * @brief Handles the system power state transitions based on current power sequence flags.
 *
 * This function checks the current power sequence flags and system state, and triggers
 * appropriate power state transitions such as S0 (working), S3 (sleep), S4/S5 (shutdown).
 * It ensures that all SLP (sleep) signals are checked before acting on a state change.
 * The function manages transitions between S0, S3, and S5 states, including special handling
 * for forced shutdowns and battery/adapter conditions.
 *
 * Power state transitions handled:
 * - S0 to S5/S4: Initiates shutdown, with special handling for forced shutdown and battery/adapter status.
 * - S3 to S5/S4: Initiates shutdown from sleep.
 * - S3 to S0: Wakes system from sleep to working state.
 * - S5 to S0: Powers on system from shutdown.
 * - S0 to S3: Puts system into sleep mode.
 *
 * @note The function uses several macros and external variables to determine the current
 *       system state and to trigger the appropriate transitions.
 */
void DoPowerStatus(void)
{
	UINT8 u8_sysstate;
	u8_sysstate = (u8PowerSeq_Flag & (slps3_on+slps5_on));

	if (u8System_Sta_Last != u8_sysstate)     // To make sure all SLP is checked.
	{
		u8System_Sta_Last = u8_sysstate;
		return;
	}

	switch (u8PowerSeq_Flag & (slps3_on+slps5_on))
	{
	case 0:	/* goto S4/S5 */
		switch (u8System_Pwr_State)
		{
		case SYSTEM_S0 :

			// For 4 second override shutdown Kbd lose function after reboot
			if (IS_MASK_SET(u8SYS_MISC2,force_shutdown))
			{
				Oem_RequestTriggerS0S5(SC_S0SLPOff, TurnOffRVCC);
				CLEAR_MASK(u8SYS_MISC2,force_shutdown);
			}
			else
			{
				if ((u8BAT1_RSOC <= u8BAT_BOOT_CAP) && (IS_MASK_CLEAR(u8POWER_FLAG1,adapter_in)))
				{
					Oem_DoTriggerS0S5(SC_S0SLPOff, TurnOffRVCC);
				}
				else
				{
					Oem_DoTriggerS0S5(SC_S0SLPOff, KeepingRVCC);
				}
			}

			break;

		case SYSTEM_S3 :
			Oem_DoTriggerS0S5(SC_S3S4SLPOff, TurnOffRVCC);
			break;
		}

		break;

	case (slps3_on+slps5_on):  // goto S0
		switch (u8System_Pwr_State)
		{
		case SYSTEM_S3 :
			Oem_TriggerS3S0();
			break;

		case SYSTEM_S5 :
			Oem_TriggerS5S0();
			break;
		}

		break;

	case (slps5_on):            // goto S3
		switch (u8System_Pwr_State)
		{
		case SYSTEM_S0 :
			Oem_TriggerS0S3(SC_SystemS3);
			break;
		}

		break;
	}
}

/*
 * Monitor PCH Sleeping Status (SLP_S3#, SLP_S4#, and SLP_S5#) to control system state.
 */
/**
 * @brief Checks and updates the system power state in a stepwise manner.
 *
 * This function uses a state machine controlled by the variable `u8System_Sta_Step`
 * to sequentially check different power states and perform corresponding actions:
 *   - Step 0: Checks the SLP_S3# (or SUS_B#) signal.
 *   - Step 1: Checks the SLP_S5# (or SUS_C#) signal.
 *   - Step 2: Executes power status handling.
 * After completing all steps, the state is reset to 0.
 * If an invalid state is encountered, the state is also reset to 0.
 */
void CheckPowerState(void)
{
	switch (u8System_Sta_Step)
	{
	case 0:
		CheckSLP_S3();          // Check SLP_S3#(or SUS_B#)
		u8System_Sta_Step ++;
		break;

	case 1:
		CheckSLP_S5();          // Check SLP_S5#(or SUS_C#)
		u8System_Sta_Step ++;
		break;

	case 2:
		DoPowerStatus();
		u8System_Sta_Step = 0x00;
		break;

	default:
		u8System_Sta_Step = 0x00;
		break;
	}
}


/**
 * @brief Triggers the transition from S0 (working) to S3 (suspend to RAM) power state.
 *
 * This function initiates the system power sequence to enter the S3 state, unless certain
 * conditions are met that prevent shutdown (such as test mode or already being in S3).
 * It also handles disabling specific wake-up interrupts and logs the shutdown cause.
 *
 * @param cause The reason for triggering the S0 to S3 transition.
 *
 * @note
 * - If EC_DISABLE_SHUTDOWN is defined and ICT test mode is active, the function returns immediately.
 * - If the system is already in S3, the function returns immediately.
 * - Optionally disables WUI4 and WUI63 wake-up interrupts if supported.
 * - Records the shutdown cause and sets the power sequence step.
 * - Optionally sends a debug message if UART_DEBUG is enabled.
 */
void Oem_TriggerS0S3(UINT8 cause)
{
#if (EC_DISABLE_SHUTDOWN)

	if (Read_ICT_TEST())
	{
		return;
	}

#endif

	if (SystemIsS3)
	{
		return;
	}

#if (LPCRST_WUI4_Support)
	Disable_WUI4();
#endif
#if (PLTRST_WUI63_Support)
	Disable_WUI63();
#endif
	ShutdownCauseFIFO(cause);   // setup shutdown case
	SetPowerSeqStep(SYSTEM_S0_S3);
#ifdef UART_DEBUG
	TxMsg_PwrStateChg();
#endif
}

/**
 * @brief Triggers a transition from S0 (working) to S5 (soft off) power state.
 *
 * This function initiates the power sequence to transition the system from S0 to S5 state,
 * handling various shutdown causes and power-off behaviors. It also manages wake-up sources
 * and debug messaging as required by the system configuration.
 *
 * @param cause         The reason for triggering the S0 to S5 transition, used for logging or diagnostics.
 * @param turnoffS5On   Determines whether to keep RVCC on or turn off PCH power during S5.
 *                      - If equal to KeepingRVCC, PCH power is not turned off.
 *                      - Otherwise, PCH power is turned off and wake sources are cleared.
 *
 * @note
 * - If EC_DISABLE_SHUTDOWN is defined and ICT test mode is active, the function returns immediately.
 * - If the system is already in S5 or DS5 state, the function returns without action.
 * - Disables specific wake-up interrupts if supported.
 * - Updates shutdown cause FIFO and sets the power sequence step.
 * - Sends a debug message if UART_DEBUG is enabled.
 * - Clears or sets flags related to PCH power and wake sources based on the turnoffS5On parameter.
 */
void Oem_TriggerS0S5(UINT8 cause, UINT8 turnoffS5On)
{
#if (EC_DISABLE_SHUTDOWN)

	if (Read_ICT_TEST())
	{
		return;
	}

#endif

	if (SystemIsS5 || SystemIsDS5)
	{
		return;
	}

#if (LPCRST_WUI4_Support)
	Disable_WUI4();
#endif
#if (PLTRST_WUI63_Support)
	Disable_WUI63();
#endif
	ShutdownCauseFIFO(cause);   // setup shutdown case
	SetPowerSeqStep(SYSTEM_S0_S5);
#ifdef UART_DEBUG
	TxMsg_PwrStateChg();
#endif

	if (turnoffS5On==KeepingRVCC)
	{
		CLEAR_MASK(u8PowerSeq_Flag,Turn_Off_PCH_Power);
	}
	else
	{
		SET_MASK(u8PowerSeq_Flag,Turn_Off_PCH_Power);
		CLEAR_MASK(u8EC_PSW,ec_lan_wake);
#if (HP_TWO_RTC_TIMER)
		CLEAR_MASK(u8EC_PSW,(ec_rtc_wake+ec_rtc_wake_in_ac));
#else
		CLEAR_MASK(u8EC_PSW,ec_rtc_wake);
#endif
		CLEAR_MASK(u8EC_PSW,ec_bt_wake);
	}
}

/**
 * @brief Triggers the transition from S0 (working) to S5 (soft off) power state.
 *
 * This function initiates the power sequence to transition the system from S0 to S5 state,
 * handling various conditions and flags related to shutdown. It also manages shutdown cause
 * logging and updates relevant power sequence flags.
 *
 * @param cause         The reason for triggering the S0 to S5 transition.
 * @param turnoffS5On   Indicates whether to turn off S5 power (set to KeepingRVCC to keep RVCC on).
 *
 * @note
 * - If EC_DISABLE_SHUTDOWN is defined and ICT test mode is active, the function returns immediately.
 * - If the system is already in S5 or DS5 state, the function returns immediately.
 * - Disables WUI4 and WUI63 if their support macros are defined.
 * - If the EC_Request_S0S5 flag is already set, it is cleared; otherwise, the shutdown cause is logged.
 * - Sets the power sequence step to SYSTEM_S0_S5.
 * - Updates the Turn_Off_PCH_Power flag based on the turnoffS5On parameter.
 * - Stores the current settings to BRAM.
 */
void Oem_DoTriggerS0S5(UINT8 cause, UINT8 turnoffS5On)		// [CHECKED]
{
#if (EC_DISABLE_SHUTDOWN)

	if (Read_ICT_TEST())
	{
		return;
	}

#endif

	if (SystemIsS5 || SystemIsDS5)
	{
		return;
	}

#if (LPCRST_WUI4_Support)
	Disable_WUI4();
#endif
#if (PLTRST_WUI63_Support)
	Disable_WUI63();
#endif

	if (IS_MASK_SET(u8PowerSeq_Flag, EC_Request_S0S5))
	{
		CLEAR_MASK(u8PowerSeq_Flag, EC_Request_S0S5);
	}
	else
	{
		ShutdownCauseFIFO(cause);   // setup shutdown case
	}

	SetPowerSeqStep(SYSTEM_S0_S5);
#ifdef UART_DEBUG
	TxMsg_PwrStateChg();
#endif

	if (turnoffS5On == KeepingRVCC)
	{
		CLEAR_MASK(u8PowerSeq_Flag, Turn_Off_PCH_Power);
	}
	else
	{
		SET_MASK(u8PowerSeq_Flag, Turn_Off_PCH_Power);
	}

	StoreBramSetting();
}

/**
 * @brief Requests a transition from S0 (working) to S5 (soft off) power state.
 *
 * This function initiates the process to transition the system from the S0 state to the S5 state.
 * It first checks several conditions to ensure the request is valid:
 *   - If EC shutdown is disabled and the ICT test is active, the function returns immediately.
 *   - If the system is already in S5 or DS5 state, the function returns.
 *   - If a previous S0 to S5 request is already pending, the function returns.
 * If all checks pass, it sets the request flag, resets related watchdog and retry counters,
 * records the shutdown cause, and triggers the S0 to S5 transition process.
 *
 * @param cause        The reason for the shutdown, used for logging or diagnostic purposes.
 * @param turnoffS5On  Indicates whether to turn off S5-on power during the transition.
 */
void Oem_RequestTriggerS0S5(UINT8 cause, UINT8 turnoffS5On)
{
#if (EC_DISABLE_SHUTDOWN)

	if (Read_ICT_TEST())
	{
		return;
	}

#endif

	if (SystemIsS5 || SystemIsDS5)
	{
		return;
	}

	if (IS_MASK_SET(u8PowerSeq_Flag,EC_Request_S0S5))
	{
		return;
	}

	SET_MASK(u8PowerSeq_Flag,EC_Request_S0S5);
	u16EC_S0_To_S5_WDT = 0x00;
	u8EC_S0_To_S5_Retry = 0x00;
	ShutdownCauseFIFO(cause);   // setup shutdown case

	if (IS_MASK_SET(u8SYS_MISC1,acpi_os)) // ACPI mode
	{
		Oem_DoTriggerS0S5(cause, turnoffS5On);
	}
	else                                // Dos mode
	{
		Oem_DoTriggerS0S5(cause, turnoffS5On);
	}
}

/**
 * @brief Checks and manages the transition from S0 (working) to S5 (soft off) power states for the host.
 *
 * This function monitors the power sequence flag to determine if a transition from S0 to S5 is requested.
 * Depending on the current system mode (ACPI or DOS), it uses different timeout values to wait for a response
 * from the PCH (Platform Controller Hub). If the response is not received within the specified timeout and after
 * a certain number of retries, it triggers the S0 to S5 transition by calling Oem_DoTriggerS0S5 with the appropriate
 * parameters. In DOS mode, if the retry limit is not reached, it pulses the SB power button to attempt to wake the system.
 * If no S0 to S5 request is pending, it resets the watchdog timer and retry counter.
 *
 * Global Variables Used:
 * - u8PowerSeq_Flag: Power sequence status flags.
 * - u8SYS_MISC1: System miscellaneous status flags.
 * - u16EC_S0_To_S5_WDT: Watchdog timer for S0 to S5 transition.
 * - u8EC_S0_To_S5_Retry: Retry counter for S0 to S5 transition.
 *
 * Constants Used:
 * - EC_Request_S0S5: Bitmask for S0 to S5 request.
 * - acpi_os: Bitmask for ACPI mode.
 * - WaitPCHRespTimeOutACPI: Timeout value for ACPI mode.
 * - WaitPCHRespTimeOutDos: Timeout value for DOS mode.
 * - WaitPCHRespReTry: Maximum number of retries.
 * - SC_WaitHostTOACPI, SC_WaitHostTODOS: Status codes for transition triggers.
 * - TurnOffRVCC: Parameter for power control.
 * - T_MS_WAKE: Duration for power button pulse.
 *
 * Functions Called:
 * - Oem_DoTriggerS0S5(): Triggers the S0 to S5 transition.
 * - PulseSBPowerButton(): Pulses the SB power button.
 *
 * @note This function should be called periodically to ensure timely handling of the S0 to S5 transition.
 */
void OEM_CheckHostS0S5(void)
{
	if (IS_MASK_SET(u8PowerSeq_Flag,EC_Request_S0S5))
	{
		if (IS_MASK_SET(u8SYS_MISC1,acpi_os))     // ACPI mode
		{
			if (++u16EC_S0_To_S5_WDT>=WaitPCHRespTimeOutACPI)
			{
				u16EC_S0_To_S5_WDT = 0x00;

				if (++u8EC_S0_To_S5_Retry>=WaitPCHRespReTry)
				{
					u8EC_S0_To_S5_Retry = 0x00;
					Oem_DoTriggerS0S5(SC_WaitHostTOACPI, TurnOffRVCC);
				}
			}
		}
		else                                    // Dos mode
		{
			if (++u16EC_S0_To_S5_WDT>=WaitPCHRespTimeOutDos)
			{
				u16EC_S0_To_S5_WDT = 0x00;

				if (++u8EC_S0_To_S5_Retry>=WaitPCHRespReTry)
				{
					u8EC_S0_To_S5_Retry = 0x00;
					Oem_DoTriggerS0S5(SC_WaitHostTODOS, TurnOffRVCC);
				}
				else
				{
					PulseSBPowerButton(T_MS_WAKE);
				}
			}
		}
	}
	else
	{
		u16EC_S0_To_S5_WDT = 0x00;
		u8EC_S0_To_S5_Retry = 0x00;
	}
}







#if (EC_SLEEP_SUPPORT)
/**
 * @brief Checks whether the system can enter deep sleep mode.
 *
 * This function evaluates a series of hardware and system status flags to determine
 * if it is safe for the Embedded Controller (EC) to enter deep sleep mode. It checks
 * for various power, battery, adapter, and system state conditions, as well as
 * ongoing processes (such as PD, I2C transfers, BIOS recovery, etc.) that may prevent
 * deep sleep entry. If all conditions are met, it manages a delay counter to ensure
 * a minimum delay before entering deep sleep.
 *
 * @note The function includes support for various features via conditional compilation,
 * such as Type-C PD, I2C transfer tunnel, and HP battery storage mode.
 *
 * @return
 *   1 - System can enter deep sleep mode.
 *   0 - System cannot enter deep sleep mode (one or more conditions not met).
 */
UINT8 CheckEnterDeepSleep(void)
{
	UINT8 result;
	result = 0x00;

	if (u8BSHP_WaitFinish != 0x00)
	{
		u8SLEEP_WAIT_FLAG=0x01;
		return (0);
	}

	if ((u16Dealy_Prime_Off != 0x00) || (SystemNotS5))
	{
		u8SLEEP_WAIT_FLAG=0x02;
		return (0);
	}

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in) != Read_ACIN())
	{
		/* AC in software de-bounce , it mean the AC status is changing */
		result = 0x01;
		u8SLEEP_WAIT_FLAG=0x03;
	}

	if (IS_MASK_SET(u8Barrel_Status3, Adp_PowerSource) != Read_Barrel_In())
	{
		result = 0x01;
		u8SLEEP_WAIT_FLAG=0x04;
	}

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in)
			&& Read_ACIN()
			&& IS_MASK_SET(u8BAT1_CHARGE_STATUS, bat_incharge))
	{
		/* AC in and charging battery EC need write CC/CV/IC to charger to */
		result = 0x01;
		u8SLEEP_WAIT_FLAG=0x05;
	}

	if (IS_MASK_SET(u8MCPP_WA, autopoweron_in_s5))
	{
		/* Factory Tool Auto Power On feature */
		result = 0x01;
		u8SLEEP_WAIT_FLAG=0x06;
	}

	if (!(SystemIsS3 || SystemIsS4 || SystemIsS5 || SystemIsDS5))
	{
		/* The system state of EC enter sleep mode */
		result = 0x01;
		u8SLEEP_WAIT_FLAG=0x07;
	}

#if (TYPEC_PD_SUPPORT)

	if (Is_Pd_Int_Active())
	{
		/* PD state change and wait EC service */
		result = 0x01;
		u8SLEEP_WAIT_FLAG=0x08;
	}

	if (Is_Pd_Processing(PD_PortAll))
	{
		result = 0x01;
		u8SLEEP_WAIT_FLAG=0x09;
	}

	if (u8PD_SrvDone_Time != 0)
	{
		result = 0x01;
		u8SLEEP_WAIT_FLAG=0x0A;
	}

#endif
#if ((Support_PD_Type&TI_PD) && (Support_PD_Charger))	// NEED TO CHECK 0607

	if (IS_MASK_SET(asPDDataS[PD_Port1].Status3,PdPortEnable) != IS_MASK_SET(asPDDataS[PD_Port1].Status3,PdPowerEnable))
	{
		resault = 0x01;
		u8SLEEP_WAIT_FLAG=0x0B;
	}

#if (PD_PortAll>1)

	if (IS_MASK_SET(asPDDataS[PD_Port2].Status3,PdPortEnable) != IS_MASK_SET(asPDDataS[PD_Port2].Status3,PdPowerEnable))
	{
		resault = 0x01;
		u8SLEEP_WAIT_FLAG=0x0C;
	}

#endif
#endif

	if (IS_MASK_SET(u8EVT_Status1, Wait_PSW_Off))	/* power switch pressed */
	{
		/* Power button had pressed */
		result = 0x01;
		u8SLEEP_WAIT_FLAG=0x0D;
	}

	if (u8BAT_LOW_LED_Time != 0x00)					/* Battery Low LED */
	{
		/* Waiting for Battery Low LED blinking complete */
		result = 0x01;
		u8SLEEP_WAIT_FLAG=0x0E;
	}

	if (IS_MASK_SET(u8BAT1_MISC3, bat1_otp))
	{
		/* Waiting for Battery temperature back to normal */
		result = 0x01;
		u8SLEEP_WAIT_FLAG=0x0F;
	}

	if (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_CLEAR(u8BAT1_MISC3, bat1_valid))
	{
		/* Waiting for Battery initialized */
		result = 0x01;
		u8SLEEP_WAIT_FLAG=0x10;
	}

	if (IS_MASK_SET(u8BIOS_OPTION_MODE, bios_recovery_mode) || (u8CRISIS_KEY_STATUS != 0))
	{
		/* BIOS in recovery mode */
		result = 0x01;
		u8SLEEP_WAIT_FLAG=0x11;
	}

	if (IS_MASK_SET(u8EC_PSW, ec_automation))
	{
		/* Test application auto power on mode */
		result = 0x01;
		u8SLEEP_WAIT_FLAG=0x12;
	}

	if ((u8BAT1_SHIP_MODE_STEP) || (u8BAT1_STORAGE_MODE_STEP))
	{
		/* Battery in ship/storage mode procedure */
		result = 0x01;
		u8SLEEP_WAIT_FLAG=0x13;
	}

#if (I2C_TRANSFER_TUNNEL_SUPPORT)

	if (IS_MASK_SET(u8SYSTEM_STATUS, TBTUpdate))
	{
		/* avoid EC enter sleep when need update TBT */
		result = 0x01;
		u8SLEEP_WAIT_FLAG=0x14;
	}

#endif
	/*
	 * if(IS_MASK_SET(u8SYSTEM_STATUS,TBTUpdate))	// add to avoid EC enter sleep when need update TBT
	 * result = 0x01;
	 */
#ifdef HP_BAT_STORAGE_MODE

	if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in)
			&& (u8BAT1_STORAGE_MODE_STEP != 0x00)
			&& (SystemIsS4 || SystemIsS5 || SystemIsDS5))
	{
		result = 0x01;
		u8SLEEP_WAIT_FLAG=0x15;
	}

	if (IS_MASK_SET(u8STORAGE_MISC, ModeByBatS3Enter)
			|| IS_MASK_SET(u8STORAGE_MISC, ModeByBatS0)
			|| IS_MASK_SET(u8STORAGE_MISC, ModeByBatS3))
	{
		result = 0x01;
		u8SLEEP_WAIT_FLAG=0x16;
	}

	if (u8Check_Resume_Ren3 != 0)
	{
		result = 0x01;
		u8SLEEP_WAIT_FLAG=0x17;
	}

#endif
#if (HP_AMD_FAN_POLICY_25C1)
	/*
	 * The Fan keep rolling when temperature still high (Fan_Level > 0)
	 * System enter sleep whem temperature colling
	 */

	if (u8HOST_CS_FLAG && ((u8Fan1_Level != 0) || (u8Fan2_Level != 0)))
	{
		result = 0x01;
		u8SLEEP_WAIT_FLAG=0x18;
	}

#endif

	if (result == 0x00)
	{
		if (u8Delay_Slp_Time < 16)		/* Delay 8sec for EC deep sleep mode */
		{
			u8Delay_Slp_Time++;
			result = 0x02;
		}
		else
		{
			result = 0x00;
			u8Delay_Slp_Time = 0x00;
		}
	}
	else
	{
		u8Delay_Slp_Time = 0x00;
	}

	/*DEBUG*/
	PWRSEQ_RamDebug(result);

	/*DEBUG*/
	switch (result)
	{
	case 0:
		result = 0x01;
		break;

	case 1:
		u8Delay_Slp_Time = 0x00;
		/* AC mode in DeepSleep, wake up system every 120 second */
#if (EXT3_WAKE_SUPPORT)
		DeepSleepMode = 0;
#endif
		result = 0x00;
		break;

	case 2:
		result = 0x00;
		break;
	}

	return result;	/* For new keil c compiler */
}
#endif

/**
 * @brief Triggers the transition from DS5 (Deep Sleep 5) to S5 (Soft Off) power state.
 *
 * This function checks if the system is not currently in the DS5 state.
 * If the system is not in DS5, the function returns immediately and does nothing.
 * If the system is in DS5, it initiates the power sequence step to transition to the S5 state.
 */
void Oem_TriggerDS5S5(void)
{
	if (SystemNotDS5)
	{
		return;
	}

	SetPowerSeqStep(SYSTEM_DS5_S5);
}

/**
 * @brief Triggers the transition from S5 (soft off) to DS5 (deep sleep S5) power state.
 *
 * This function checks if the system is currently in the S5 state. If not, it returns immediately.
 * If the system is in S5, it sets up the shutdown cause as "SystemDS5" and updates the power
 * sequence step to indicate the transition to SYSTEM_S5_DS5.
 *
 * @note This function assumes that the macros and functions SystemNotS5, ShutdownCauseFIFO,
 *       and SetPowerSeqStep are defined elsewhere in the codebase.
 */
void Oem_TriggerS5DS5(void)
{
	if (SystemNotS5)
	{
		return;
	}

	ShutdownCauseFIFO(SC_SystemDS5);    // setup shutdown case
	SetPowerSeqStep(SYSTEM_S5_DS5);
}


#if (EC_SLEEP_SUPPORT)
/**
 * @brief Enters the system into deep sleep mode, configuring wake sources and disabling unnecessary modules.
 *
 * This function prepares the system to enter a low-power deep sleep state by:
 * - Disabling interrupts and unnecessary hardware modules (ADC, LEDs, etc.).
 * - Configuring GPIOs and power control registers for deep sleep.
 * - Setting up various wake-up sources (power button, AC-in, lid, battery, host access, etc.) depending on the current system state (S3, S4, S5, DS5).
 * - Handling special wake-up conditions for features such as RTC timers, external timers, Type-C PD, and IO extenders.
 * - Managing timer-based wake-up events, including periodic wake-ups for storage mode or AC mode.
 * - Entering sleep mode and waiting for wake-up interrupts.
 * - Restoring system state and re-enabling modules and interrupts after wake-up.
 * - Handling post-wake actions such as battery data reload, keyboard IRQ enable, and wake source identification.
 *
 * Conditional compilation is used extensively to support various hardware features and configurations.
 *
 * @note This function assumes that all necessary hardware abstraction and macro definitions are available.
 * @note Some wake-up and power management features depend on compile-time configuration macros.
 */
void EnterDeepSleep(void)
{
#if (EXT3_WAKE_SUPPORT)
	UINT32 u32_wake_time;
#endif
#ifdef UART_DEBUG
	TxMsg_EcEnterSleep();
#endif
#if (EC_EXTWD_SUPPORT)
	DisableExternalWDT();
#endif
	u8EC_Wake_DS3_Flag = 0;
	IER0=0x00;
	IER1=0x00;
	IER2=0x00;
	IER3=0x00;
	IER4=0x00;
	DisableAllInterrupt();
	// Disable module
	DisableAdcChannel();    // Disable ADC
	//DACPDREG=0x03;          // Disable DAC
	KSOL = 0xFF;
	KSOH1 = 0xFF;
	KSOH2 = 0xFF;
	TurnOffAllLED();
#ifdef AMD_MODERN_STANDBY_S3

	if (!u8HOST_CS_FLAG)
	{
		/* In S4/S5 */
		Fan1FullOff();
		Fan2FullOff();
	}

#if (HP_AMD_FAN_POLICY_25C1)
	/*
	 * The Fan stop when system in battery mode and Fan Always On
	 * disable with adapter mode in M.S fn-#5 and SLP_S3# become low
	 */
	else
	{
		/* In M.S (S3) */
		if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in)
				|| IS_MASK_SET(u8RTM_EVENT, fan_not_always_on))
		{
			Fan1FullOff();
			Fan2FullOff();
		}
	}

#endif
#endif	/* end of (AMD_MODERN_STANDBY_S3) */
#if (HP_TWO_RTC_TIMER)

	if ((SystemIsS5 || SystemIsDS5)
			&& (IS_MASK_CLEAR(u8EC_PSW, ec_lan_wake)
				&& IS_MASK_CLEAR(u8EC_PSW, ec_rtc_wake)
				&& IS_MASK_CLEAR(u8EC_PSW, ec_bt_wake)
				&& IS_MASK_CLEAR(u8EC_PSW, ec_rtc_wake_in_ac))
			|| (IS_MASK_SET(u8EC_PSW, ec_rtc_wake_in_ac)
				&& IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))
	   )
#else
	if ((SystemIsS5 || SystemIsDS5)
			&& (IS_MASK_CLEAR(u8EC_PSW, ec_lan_wake)
				&& IS_MASK_CLEAR(u8EC_PSW, ec_rtc_wake)
				&& IS_MASK_CLEAR(u8EC_PSW, ec_bt_wake)
				&& IS_MASK_CLEAR(u8EC_PSW, ec_intel_debug))
	   )
#endif
	{
		DeepSleepGPIOCtrl();	// turn off S5_on
	}

	CGCTRL1R = 0xFF;
	CGCTRL2R = 0xFF;
	CGCTRL3R = 0xFF;
	/*
	 * Set WUC interrupt function
	 */
	ClearAllWUIStatus();
	EnablePowerButtonWakeEvent();
	EnableACINWakeEvent();
	EnableADPINWakeEvent();
	EnableLidWakeEvent();
	EnableBatteryWakeEvent();          // 20111101 ++>> need change Battery in pin to GPIO
	Enable_HostAccess_Wake();
#ifdef HP_GAMING_EXT_MCU_KEYBOARD
	EnableKBMCUWakeEvent();
#endif

	if (SystemIsS3)
	{
#if (EC_S3_ITPD_WAKE_SUPPORT)

		if (IS_MASK_SET(u8EC_PSW,ec_tpd_wake))
		{
			EnableITPDWakeEvent();
			EnableITPIntWakeEvent();
		}

#endif
#if (EC_S3_KBD_WAKE_SUPPORT)

		if (IS_MASK_SET(u8EC_PSW,ec_anykey_wake) || IS_MASK_SET(u8POWER_FLAG2,quickweb_mode))
		{
			EnableIKBWakeEvent();
		}

#endif
		//SUSB
		EnableSLP_S3WakeEvent();
		//SUSC
		EnableSLP_S4WakeEvent();
		//HWPG
		EnableHWPGWakeEvent();
#if ((IO8013_SUPPORT) || (IO830x_SUPPORT))

		if (IS_MASK_SET(u8IO_Status, IO_InitOK))
		{
			EnableIOExtenderWakeEevnt();
		}

#endif
	}
	else if (IS_MASK_SET(u8EC_PSW,ec_lan_wake)
			 || IS_MASK_SET(u8EC_PSW,ec_rtc_wake)
#if (HP_TWO_RTC_TIMER)
			 || (IS_MASK_SET(u8EC_PSW,ec_rtc_wake_in_ac)
				 && IS_MASK_SET(u8POWER_FLAG1,adapter_in))
#endif
			 || IS_MASK_SET(u8EC_PSW,ec_bt_wake)
			 || IS_MASK_SET(u8EC_PSW,ec_intel_debug))
	{
		//S4/S5 wake
		//SUSC
		EnableSLP_S4WakeEvent();
	}

#if (EXT3_WAKE_SUPPORT)
	/*
	 * wake up system every 120 second
	 */
#if (HP_LID_BAT_STORAGE_MODE)

	if (!u8STORAGE_Start_Time) // For auto storage mode
	{
		u32_wake_time = 120 * 32;
		u16WakeSet_AutoStorage = 0;
	}
	else
	{
		u16WakeSet_AutoStorage = (AutoStorageMode_Cnt - u8STORAGE_Start_Time - 1) * 32;
		u32_wake_time = (UINT32) u16WakeSet_AutoStorage;
	}

#else
	u32_wake_time = 120 * 32;
#endif
	InitExternalTimer3(u32_wake_time);
#endif
#if (TYPEC_PD_SUPPORT)
	EnablePD1AlertWakeEvent();
#endif
	ClearAllWUIStatus();
	_nop_();
	_nop_();
#if (EC_RTC_TIMER_SUPPORT)
	//  AC mode in DeepSleep, wake up system every 120 second
#if (EXT3_WAKE_SUPPORT)

	if (DeepSleepMode==0)
	{
		DeepSleepMode = 1;

		if (!Read_ACIN())        // AC out
		{
			u8RTC_TimeBase_Changed = 0x01;
		}
	}

#else
	DeepSleepMode = 1;
	u8RTC_TimeBase_Changed = 0x01;
#endif
#endif
#if (EC_ELPM_SUPPORT)
	// write clear event status (include XLP_OUT event)
	ELPMSCSR = 0xF9;

	if (!Read_ACIN()&&IS_LPM_WAKE_EC_OFF())
	{
#if (EC_ROM_LOG_SHUTDOWN_CODE)
		OEM_ShutDownCauseUpdate();
#endif
#if (EC_LPM_RTC_TIMER_SUPPORT)
		LPMRTC_TimerSet(LPMRTC_CNTDOWN);
#endif //Support_LPM_RTCtimer
		Delay1MS(20);
		// enter LPM
		XLP_OUT_ENABLE();
	}

#endif //EC_ELPM_SUPPORT
	EnableAllInterrupt();

	if (IS_MASK_SET(IER1,Int_WKO25))		// INT14 Pwr-switch Interrupt been clear
	{
#if (EC_RTC_TIMER_SUPPORT)

		do
		{
			PowerM_Sleep();					// enter sleep mode
			_nop_();
			_nop_();
			_nop_();
			_nop_();
			_nop_();
			_nop_();
			_nop_();
			_nop_();
			RtcTimeCounter();
		}
		while (DeepSleepWakeUpIRQ==0);

#endif
	}

#if (EC_RTC_TIMER_SUPPORT)
	//  AC mode in DeepSleep, wake up system every 120 second
#if (EXT3_WAKE_SUPPORT)

	if (ExternalTimerIRQ)
	{
		DeepSleepWakeUpIRQ = 0;
		u8RTC_TimeBase_Changed = 0x00;
	}
	else
	{
		DeepSleepWakeUpIRQ = 0;
		DeepSleepMode = 0;
		u8RTC_TimeBase_Changed = 0x00;
	}

#else
	DeepSleepWakeUpIRQ = 0;
	DeepSleepMode = 0;
	u8RTC_TimeBase_Changed = 0x00;
#endif
#endif
	WUENR1 = 0x00;
	//WUENR2 = 0x00;
	WUENR3 = 0x00;
	WUENR4 = 0x00;
	//WUENR6 = 0x00;
	//WUENR7 = 0x00;
	//WUENR8 = 0x00;
	//WUENR9 = 0x00;
	IER0=0x00;
	IER1=0x00;
	IER2=0x00;
	IER3=0x00;
	IER4=0x00;
	IER6=0x00;
	IER7=0x00;
	IER8=0x00;
	IER9=0x00;
	IER10 = 0x00;
	IER11 = 0x00;
#if (EC_RTC_TIMER_SUPPORT)
	SET_MASK(IER7, Int_ET2Intr);           // Enable external timer 2 interrupt
#endif
	ClearAllWUIStatus();
	DisablePowerButtonWakeEvent();
#ifndef SUPPORT_ACOK_INT
	DisableACINWakeEvent();
#else
	EnableACINWakeEvent();
#endif
	DisableADPINWakeEvent();
	DisableLidWakeEvent();
	DisableBatteryWakeEvent();
	Disable_HostAccess_Wake();
#ifdef HP_GAMING_EXT_MCU_KEYBOARD
	DisableKBMCUWakeEvent();
#endif

	if (SystemIsS3)
	{
#if (EC_S3_ITPD_WAKE_SUPPORT)

		if (IS_MASK_SET(u8EC_PSW,ec_tpd_wake))
		{
			DisableITPDWakeEvent();
			DisableITPIntWakeEvent();
		}

#endif
#if (EC_S3_KBD_WAKE_SUPPORT)

		if (IS_MASK_SET(u8EC_PSW,ec_anykey_wake) || IS_MASK_SET(u8POWER_FLAG2,quickweb_mode))
		{
			DisableIKBWakeEvent();
		}

#endif
		//SUSB
		DisableSLP_S3WakeEvent();
		//SUSC
		DisableSLP_S4WakeEvent();
		//HWPG
		DisableHWPGWakeEvent();
#if ((IO8013_SUPPORT) || (IO830x_SUPPORT))

		if (IS_MASK_SET(u8IO_Status, IO_InitOK))
		{
			DisableIOExtenderWakeEevnt();
		}

#endif
	}
	else if (IS_MASK_SET(u8EC_PSW,ec_lan_wake)
			 || IS_MASK_SET(u8EC_PSW,ec_rtc_wake)
#if (HP_TWO_RTC_TIMER)
			 || (IS_MASK_SET(u8EC_PSW,ec_rtc_wake_in_ac)
				 && (IS_MASK_SET(u8POWER_FLAG1,adapter_in)))
#endif
			 || IS_MASK_SET(u8EC_PSW,ec_bt_wake)
			 || IS_MASK_SET(u8EC_PSW,ec_intel_debug))
	{
		//SUSC
		DisableSLP_S4WakeEvent();
	}

#if (TYPEC_PD_SUPPORT)
	DisablePD1AlertWakeEvent();
#endif
	CGCTRL1R = 0x00;
	CGCTRL2R = 0x00;
	CGCTRL3R = 0x00;
#if (EC_ADC_SUPPORT)
	EnableAdcChannel(); // enable ADC
#endif
	//#if (EC_S5_ADC_OFF_SUPPORT)
	//	if (ExternalTimerIRQ)
	//	{
	//	}
	//	else
	//	{
	//		DACPDREG=0x00;      // enable DAC
	//	}
	//#else
	//	DACPDREG=0x00;          // enable DAC
	//#endif
#if (EC_S5_KEYSCAN_OFF_SUPPORT)

	if ((SystemIsS5|| SystemIsDS5) && ExternalTimerIRQ)
	{
	}
	else
	{
		Enable_Any_Key_Irq();   // Enable Keyboard
	}

#else
	Enable_Any_Key_Irq();   // Enable Keyboard
#endif
	Init_Timers();
#if (EXT3_WAKE_SUPPORT)
#if (BAT_CHARGER_SUPPORT)
	Bat1DataManager();     //re-load battery information form guage IC
#endif
#endif

	if (ExternalTimerIRQ)
	{
		ExternalTimerIRQ = 0;
	}
	else
	{
		CLEAR_MASK(IER19,Int_ET3Intr);
		ISR19 = Int_ET3Intr;
		ET3CNTLLR = 0x00;
		ExternalTimerIRQ=0;
	}

#if (EC_EXTWD_SUPPORT)
	EnableExternalWDT();
#endif

	if (u8EC_Wake_DS3_Flag)         // S3
	{
		u8EC_Wake_DS3_Flag  = 0;

		if (IS_MASK_CLEAR(u8EVENT_STATUS,evt_lid)) // LID open
		{
#if (PS2_interface&&TouchPad_only)
			PowerOffClearTPPendingData();
#endif
			SET_MASK(u8SYS_WAKE_SOURCE,lid_wake);
			PulseSBPowerButton(T_MS_WAKE);
		}
	}

	if (SystemIsS3)
	{
#if (EC_S3_ITPD_WAKE_SUPPORT)

		if (IS_MASK_SET(u8EC_PSW,ec_tpd_wake))
		{
			//PS2Deviceactive();
		}

#endif
	}

#ifdef KB_HW_KeyScan

	if (IS_MASK_SET(SDSR, SDV))
	{
		F_Service_KEY = 1;
	}

#endif
}
#endif

/**
 * @brief Monitors the hardware power good (HWPG) signal while the system is in S0 state.
 *
 * This function checks if the system is currently in the S0 power state. If so, it reads the HWPG signal:
 * - If HWPG is not asserted (Read_HWPG() returns false), it increments a timer (u16HWPG_Timer).
 *   - If the timer exceeds 10, it triggers a request to transition from S0 to S5 state by calling
 *     Oem_RequestTriggerS0S5() with appropriate parameters, and resets the timer.
 * - If HWPG is asserted, the timer is reset to zero.
 *
 * The function is detecting HWPG status to report PCH system power good (SYS_PWROK) ready to boot
 *
 * This mechanism helps to ensure that if the HWPG signal is lost for a sustained period, the system
 * will safely power down to prevent hardware issues.
 */
void MonitorHWPG(void)
{
	if (SystemIsS0)
	{
		if (!Read_HWPG())
		{
			u16HWPG_Timer++;

			if (u16HWPG_Timer>10)
			{
				Oem_RequestTriggerS0S5(SC_HWPS0Off, TurnOffRVCC);
				u16HWPG_Timer = 0x00;
			}
		}
		else
		{
			u16HWPG_Timer = 0x00;
		}
	}
}

/**
 * @brief Monitors the IMVP (Intel Mobile Voltage Positioning) Power Good (PWRGD) signal.
 *
 * This function is intended to check and handle the status of the IMVP PWRGD signal,
 * which indicates whether the power supplied to the processor meets the required specifications.
 * The implementation should ensure proper system response based on the PWRGD status.
 *
 * The function is detecting IMVP_PWRGD to report PCH power good (PCH_PWR_OK) to next power step
 *
 * @note The function is currently not implemented.
 */
void Monitor_IMVP_PWRGD(void)
{
}

/**
 * @brief Checks and handles automatic transitions from S5 (soft off) to S0 (working) power states.
 *
 * This function manages the power state transitions based on various system flags:
 * - If a watchdog timer reset is requested (`u8EC_WDT_Reset`), it resets the flag, sets a delay for the power sequence,
 *   updates the system power state, and optionally sends a debug message.
 * - If an automatic power-on is requested (`u8EC_Auto_Power_On`), it resets the flag, sets a delay, and triggers the S5 to S0 transition.
 * - Otherwise, if either the adapter is plugged in or the battery is present, and a specific BRAM flag is set,
 *   it clears the flag, resets related system flags, and triggers the S5 to S0 transition.
 *
 * This function is typically called during system initialization or in response to power-related events.
 */
void CheckAutoS5S0(void)		// [CHECKED]
{
	if (u8EC_WDT_Reset)
	{
		u8EC_WDT_Reset = 0;
		SetDelayDoPowerSeqTime(1000);
		u8System_Pwr_State = SYSTEM_EC_WDTRST;
#ifdef UART_DEBUG
		TxMsg_PwrStateChg();
#endif
	}
	else if (u8EC_Auto_Power_On)
	{
		u8EC_Auto_Power_On = 0;
		SetDelayDoPowerSeqTime(1000);
		Oem_TriggerS5S0();
	}
	else
	{
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin) || IS_MASK_SET(u8BAT1_STATUS, bat_in))
		{
			if (BRAM[63] == 0x55)
			{
				BRAM[63] = 0x00;
				CLEAR_MASK(KBHISR, SYSF);
				Ccb42_SYS_FLAG = 0;
				Oem_TriggerS5S0();
			}
		}
	}
}

#if (HP_6U_ACIN_PWRON)
/**
 * @brief Checks if the system should power on when AC-IN is detected.
 *
 * This function evaluates several conditions to determine if the system should initiate
 * a power-on sequence when AC power is connected. The conditions checked include:
 * - The system is in S4, S5, or DS5 state.
 * - The lid event is not set (lid is closed).
 * - The battery's relative state of charge (RSOC) is above the S3 wake capacity and the battery is valid.
 * - The system adapter is not too small for power-on.
 * - The system SKU supports AC-in auto power-on.
 *
 * If all conditions are met, the function triggers either a simulated power button press
 * or a direct S5-to-S0 transition, depending on the current power sequence flag.
 * Debug information is logged for each action.
 */
void CheckACINPowerOn(void)
{
	if ((SystemIsS4 || SystemIsS5 || SystemIsDS5)
			&& IS_MASK_CLEAR(u8EVENT_STATUS,evt_lid)
			&& ((u8BAT1_RSOC > u8BAT_S3WAKE_CAP)
				&& IS_MASK_SET(u8BAT1_MISC3,bat1_valid))
			&& (!CheckSystemAdpTooSmall_PWR_ON())
			&& IS_MASK_SET(u8SYS_MISC5,acin_auto_poweron)
			&& IS_MASK_SET(u8SYS_MISC4,sku_6u))
	{
		if (IS_MASK_SET(u8PowerSeq_Flag,PCH_Power_On))
		{
			PulseSBPowerButton(T_MS_WAKE);
			PWRSEQ_RamDebug(0xAC);
			PWRSEQ_RamDebug(0x51);
		}
		else
		{
			Oem_TriggerS5S0();
			PWRSEQ_RamDebug(0xAC);
			PWRSEQ_RamDebug(0x52);
		}
	}
}

/**
 * @brief	Check if the system should power on when AC-IN is detected and contract is established.
 *
 * When AC is plugged in and power (wattage) is received, execute CheckACINPowerOn() once.
 * - Step 1: When AC is plugged in, set the AC_IN_Auto_On flag.
 * - Step 2: After contract is established, call CheckACINPowerOn() once and clear the AC_IN_Trigger flag.
 * - Step 3: If AC is unplugged, clear both the AC_IN_Trigger flag.
 */
void MonitorACINPowerOn(void)
{
	if ((IS_MASK_SET(u8Auto_Power_On_Status,AC_IN_Trigger)
			&& (u8SMART_ADAPTER_STATUS == ADP_WMI_Regular || u8SMART_ADAPTER_STATUS == ADP_WMI_Light)))
	{
		CLEAR_MASK(u8Auto_Power_On_Status,AC_IN_Trigger);
		CheckACINPowerOn();
	}
}
#endif

/**
 * @brief Handles Low Power Controller Reset (LPCRST) event.
 *
 * This function is responsible for resetting and reinitializing various system variables,
 * hardware states, and flags when a Low Power Controller Reset occurs. It ensures that
 * the system returns to a known default state, clearing pending events, restoring default
 * configurations, and preparing the system for normal operation after a reset.
 *
 * Main operations performed:
 * - Clears pending touchpad data and resets SCI events.
 * - Resets BIOS, system, and power flags to default values.
 * - Initializes SMBus and clears PCU variables.
 * - Resets debug and temperature variables.
 * - Handles PECI support and HP write protection if enabled.
 * - Resets manufacturing charge mode and resume timers.
 * - Clears keyboard/touchpad-related flags and resets error LED if necessary.
 * - Handles OOBE (Out-Of-Box Experience) status and keyboard backlight state.
 * - Disables EC panel backlight control if required.
 * - Clears platform, sensor, and AMP state flags.
 * - Initializes UCSI if supported.
 * - Handles GPU and BIOS menu hotkey events.
 * - Initializes thermal tables or HP OGH as per platform.
 * - Sets system power state for AMD or Intel platforms.
 * - Handles UART debug messaging if enabled.
 * - Manages HP 4-zone keyboard diagnostic and power-on animation modes.
 * - Sets default keyboard backlight color modes for 4-zone keyboards.
 *
 * This function is typically called during system reset or power cycle to ensure
 * all relevant subsystems are properly reinitialized.
 */
void Hook_LPCRST(void)
{
#if (PS2_interface&&TouchPad_only)
	PowerOffClearTPPendingData();
#endif
	ResetSCIEvent();
	VOLMUTE_ON();
	CLEAR_MASK(u8BIOS_OPTION_MODE,(bios_recovery_mode+bios_fan_fullon+thermal_factory_mode));
#ifdef AMD_MODERN_STANDBY_S3

	if (IS_MASK_CLEAR(u8KBLed_Event, CS_Leave_LED))
	{
		CLEAR_MASK(u8SYS_MISC1, acpi_os);
	}

#else
	CLEAR_MASK(u8SYS_MISC1, acpi_os);
#endif
	u8CrisisKey_Status_Step = 0x00;
	InitSMBus();
	ClearPCUVariables(0);
	ResetDebugTemperatureVariable();
#ifdef PECI_SUPPORT
	PECI_SetFunctionDelay(PECI_DelayTime);  	// Delay 5sec   // 5000(5000*1ms)
#endif
	CLEAR_MASK(u8FACTORY_MODE,FnKeyScanCode);
	u8TPD_Mode = F_TP_Enable;               	// Default enable touch pad
	u8Touchpad_Mode_Last = u8TPD_Mode;
#ifdef HP_WRITE_PROTECT
	HLPC_WriteProtectEnable0();
	HLPC_WriteProtectEnable1();                 //
	HLPC_WriteProtectEnable2();                 //
	HLPC_WriteProtectEnable3();                 //
#endif
	CLEAR_MASK(u8POWER_FLAG2,quickweb_mode);
	CLEAR_MASK(u8POWER_FLAG3,quick_web_en);
	CLEAR_MASK(u8GSENSOR_STATUS,gs_motion_state);
	CLEAR_MASK(u8SYS_MISC1,amd_gpu_ready);
	CLEAR_MASK(u8SYS_MISC1,amd_gpu_init);
	u8Mfg_Charge_Flow &= 0x0F;                        // Reset Mfg charge mode
	u8S3_Resume_WA1 = 30;  						// when ACPI mode after 30sec(1sec*30)
	u8S3_Resume_WA2 = 180; 						// just check with 30+180sec=210sec.
	u8S3_Resume_WA3 = 6;
	u8SYS_WAKE_SOURCE = 0;
#ifdef AMD_MS_WAKE_DEBUG
	u8MSWake_Code = 0;
#endif
	CLEAR_MASK(u8KBTP_MISC1,tpd_send_ok);

	if (u8BIOS_SerrLED == 0)
	{
		u8SYS_ERR_LED = 0;
		u16CPU_Present_Count = 700;
	}

	u8BAT1_Critical_Time = 0;
	u8BAT1_Critical_Action = 0;

	if (u8SLEEP_TYPE != 0x03)
	{
		/* If system status is not resume form S3!! */
		if (IS_MASK_SET(u8SYS_MODEL, oobe_status) || IS_MASK_SET(u8SYSTEM_FLAG1, oobe_kbled_status))
		{
			/* if keep in OOBE status then clear OOBE flag first!! */
			CLEAR_MASK(u8SYS_MODEL, oobe_status);
			CLEAR_MASK(u8SYSTEM_FLAG1, oobe_kbled_status);
			/* Change backlit stauts to default off mode!! */
			u8KBLed_Status = KBBL_OFF;
			u8KBLed_Status_Last = KBBL_OFF;
			Set_KBLED_PWM();

			/* For OGH get KB brightness status */
			if ((u8SKU_ID == FourZone_RGB) || (u8SKU_ID == OneZone_RGB))
			{
				u8Wmi_Brightness = 0;
				u8Wmi_Brightness_ON_OFF = u8Wmi_Brightness;
				u8Wmi_Brightness_ON_OFF_back= u8Wmi_Brightness;
			}
		}
		else
		{
			u8KBLed_Timer = 0;
			CLEAR_MASK(u8KBLed_Event, KB_BL_OFF_BY_Timeout);
			CLEAR_MASK(u8KBLed_Event, TP_work_onoff);	// clear kacklit timeout counter!!
			//Restore_2C18_KBLED_Status();
		}

#ifdef BOE_PANEL_NOISE_WA

		/*
		 * Disable EC Panel backlight control function
		 * Panel backlight control back to GPU/APU
		*/
		if (IS_MASK_CLEAR(u8EVENT_STATUS, evt_lid))
		{
			/* workaround only in Lid is Open */
			LID_CONTROL_Open();
		}

		// IO_EC_BKOFF_ON();
#endif
		CLEAR_MASK(u8BIOS_OPTION_MODE, uefi_F2_HP_diag);
#if (HP_BLT_SUPPORT)
		// If system status is not resume form S3!!
		BatteryAlertMessage();
#endif
	}

	CLEAR_MASK(u8PLATFORM_MISC,(dptf_driver_en+button_driver_en));
	CLEAR_MASK(u8HP_WMI0,(sensor_act1+sensor_act2));
	CLEAR_MASK(u8AMP_State,AMP_StartupMono);
#if (UCSI_SUPPORT)
	UcsiInit(UCSI_Data);
#endif
	SET_MASK(u8GPU_Event,need_send_Q46);
	CLEAR_MASK(u8BIOS_OPTION_MODE,bios_advance_mode);
	u8BIOS_Menu_HotKey=0;
#if (HP_GAMING_MODEL)
	HpOghClearDplxSetting();
#endif
	GpuClearDplxSetting();
#if (HP_GAMING_MODEL)
	HpOghInit();
#else
	InitThermalTable1();
	InitThermalTable2();
#endif
#if (PLATFORM_ID == AMD_PLATFORM)
	AmdSetSystemPowerState(PState_Reboot);
#else
	IntelSetSystemPowerState(PState_Reboot);
#endif
#ifdef HP_GAMING_EXT_MCU_KEYBOARD
	//SET_MASK(u8MCUKB_MISC1, MCUKB_UpdateSysSts+MCUKB_UpdateControl);
	SET_MASK(u8MCUKB_MISC1, MCUKB_Reset);
#endif
#ifdef UART_DEBUG
	TxMsg_LpcReset();
#endif
	/* setup APU power limit after reboot */
	u8APML_Update_Time = 150;
#if (HP_4ZONE_PWRON_ANIMATION)

	if (u8SKU_ID == FourZone_RGB)
	{
		/* Disable power on animation if keyboard backlight status is OFF */
		if ((u8KBLed_Status_Last == KBBL_OFF)
#if (HP_25C2_RGB_KB_OOBE_ANIMATION)
				&& (u8LEDSpecialModeForce == FALSE)
#endif
		   )
		{
#if (HP_25C2_RGB_KB_OOBE_ANIMATION)

			if (IS_MASK_CLEAR(u8LEDSpecialMode, LedPwrOn_Animation))
#endif
			{
				u8LEDSpecialModeRunCnt = 0;
				u8LEDSpecialMode = 0;
			}
		}
		else
		{
			if (IS_MASK_CLEAR(u8LEDSpecialMode, LedPwrOn_Animation))
			{
				u8LEDSpecialModeRunCnt = HP_4ZONE_PWRON_ANIMATION_TIMES;
				u8LEDSpecialMode = 0;
				SET_MASK(u8LEDSpecialMode, LedPwrOn_Animation);
			}
			else
			{
				//still run ,need add cun +1	?
				//u8LEDSpecialModeRunCnt = HP_4ZONE_PWRON_ANIMATION_TIMES+1;
				u8LEDSpecialModeRunCnt = HP_4ZONE_PWRON_ANIMATION_TIMES;
			}
		}
	}

#endif
	u8FourZoneKBBLMode1 = ((Backlight_Green << 4) | (Backlight_Red)); 	// Default Zone1 = Red, Zone2 = Green
	u8FourZoneKBBLMode2 = ((Backlight_White << 4) | (Backlight_Blue));	// Default Zone3 = Blue, Zone4 = White
	u8FourZoneKBBLTestMode = 0;
}

/**
 * @brief Manages the system power state transitions and related actions.
 *
 * This function is responsible for handling the system's power state machine.
 * It performs the following tasks:
 * - Calls the LPC reset service routine.
 * - Checks if the system is in S0 state and performs host S0/S5 checks.
 * - Handles delay logic for power sequencing if required.
 * - Decrements debug power sequence counter if set.
 * - Based on the current system power state (`u8System_Pwr_State`), executes
 *   appropriate monitoring, state checking, and power sequencing routines.
 * - Handles special cases such as watchdog timer reset and code mirroring.
 * - Defaults to SYSTEM_S5 state if an unknown state is encountered.
 *
 * The function uses several helper routines and macros to perform hardware-specific
 * monitoring and power sequence operations.
 */
void SystemStateManager(void)
{
	LpcResetService();

	if (SystemIsS0)
	{
		OEM_CheckHostS0S5();
	}

	/*
	 * Check if delay doing PowerSeq is needed.
	 */
	if (u16Delay_Sys_State != 0x00)
	{
		u16Delay_Sys_State--;

		if (u16Delay_Sys_State != 0x00)
		{
			return;
		}
	}

	if (u16Do_PwrSeq_Dbg != 0x00)
	{
		u16Do_PwrSeq_Dbg--;
	}

	/*
	 * Check current System PowerState to see what should we do.
	 */
	switch (u8System_Pwr_State)
	{
	case SYSTEM_S0:
		Monitor_IMVP_PWRGD();
		MonitorHWPG();
		CheckPowerState();
#if (AMD_THERMAL_SUPPORT)   // +20110921
		MonitorGPUPG();
#endif
		break;

	case SYSTEM_S3:
		CheckPowerState();
		break;

	case SYSTEM_S5:
		CheckPowerState();
		CheckAutoS5S0();
		CheckTurnOffS5_ON();
		break;

	case SYSTEM_pG3:
		CheckPowerState();
		CheckAutoS5S0();
		break;

	case SYSTEM_DS5:
		CheckPowerState();
		CheckAutoS5S0();
		CheckTurnOffS5_ON();
		break;

	case SYSTEM_S5_S0:
		Oem_PwrSequence(asPowerSEQS5S0,(sizeof(asPowerSEQS5S0)/sizeof(sPowerSEQ)));
		break;

	case SYSTEM_S3_S0:
		Oem_PwrSequence(asPowerSEQS3S0,(sizeof(asPowerSEQS3S0)/sizeof(sPowerSEQ)));
		break;

	case SYSTEM_S0_S3:
		Oem_PwrSequence(asPowerSEQS0S3,(sizeof(asPowerSEQS0S3)/sizeof(sPowerSEQ)));
		break;

	case SYSTEM_S0_S5:
		Oem_PwrSequence(asPowerSEQS0S5,(sizeof(asPowerSEQS0S5)/sizeof(sPowerSEQ)));
		break;

	case SYSTEM_S5_DS5:
		Oem_PwrSequence(asPowerSEQS5DS5,(sizeof(asPowerSEQS5DS5)/sizeof(sPowerSEQ)));
		break;

	case SYSTEM_DS5_S5:
		Oem_PwrSequence(asPowerSEQDS5S5,(sizeof(asPowerSEQDS5S5)/sizeof(sPowerSEQ)));
		break;

	case SYSTEM_EC_WDTRST:
		if (IS_MASK_SET(u8EVT_Status1,EC_SW_Mirror))
		{
			Code_Mirror();
		}
		else
		{
			ExternalWDTNow();
		}

		break;

	default:
		u8System_Pwr_State=SYSTEM_S5;
		break;
	}
}

#if 0
/**
 * @brief Checks the source of the last EC (Embedded Controller) reset and logs the shutdown cause.
 *
 * This function determines the reason for the most recent reset event by examining hardware status registers.
 * It logs the shutdown cause accordingly and handles special cases such as power button timeouts and watchdog resets.
 * Optionally, it manages two-step reset timer flags and clears related BRAM signatures if enabled.
 *
 * Conditional behaviors:
 * - If EC_ROM_LOG_SHUTDOWN_CODE is enabled, disables all interrupts and reads back the shutdown cause.
 * - If the reset was caused by a power button timeout, logs this cause and manages two-step reset timer flags if enabled.
 * - Otherwise, checks the reset status:
 *   - Case 0/1: Power-up or warm reset, logs cold boot.
 *   - Case 2: Internal watchdog reset, logs internal watchdog.
 *   - Case 3: External watchdog reset, logs external watchdog, and if two-step reset timer is enabled and signature is set,
 *     logs as reset by power button and updates timer flags.
 * - If two-step reset timer is enabled, clears the related BRAM signature at the end.
 */
void CheckResetSource(void)
{
#if (EC_ROM_LOG_SHUTDOWN_CODE)
	DisableAllInterrupt();
	OEM_ShutDownCauseReadBack();
#endif

	if (SPCTRL4&0x02)
	{
		/*
		 * EC reset source is power button timeout
		 */
		ShutdownCauseFIFO(SC_ECPWRSWTimeOut);   	/* setup shutdown case */
#if (HP_TWO_STEPS_RESET_TIMER)
		u8HP_2nd_Reset_Time_Flag = 0;
		SET_MASK(u8HP_2nd_Reset_Time_Flag,SECOND_RESET_TIMER_SET);
#endif
		return;
	}

	switch (RSTStatus&0x03)
	{
	case 0:
	case 1:	/* VSTBY Power Up Reset or Warm Reset */
		ShutdownCauseFIFO(SC_ECColdBoot);	/* setup shutdown case */
		break;

	case 2: /* Internal Watchdog Reset */
		ShutdownCauseFIFO(SC_IntWatchDog);  /* setup shutdown case */
		break;

	case 3:	/* External Watchdog Reset */
#if (HP_TWO_STEPS_RESET_TIMER)
		if (BRAM[HP_TWO_STEPS_RESET_TIMER_BRAM_ADDR] == BRAM_SET_SIGNATURE)
		{
			ShutdownCauseFIFO(SC_ExtWatchDog_by_PWR_BTN);  /* setup shutdown case */
			u8HP_2nd_Reset_Time_Flag = 0;
			SET_MASK(u8HP_2nd_Reset_Time_Flag,FIRST_RESET_TIMER_SET);
		}
		else
		{
			ShutdownCauseFIFO(SC_ExtWatchDog);	/* setup shutdown case */
		}

#else
		ShutdownCauseFIFO(SC_ExtWatchDog);		/* setup shutdown case */
#endif
		break;
	}

#if (HP_TWO_STEPS_RESET_TIMER)
	BRAM[HP_TWO_STEPS_RESET_TIMER_BRAM_ADDR]=BRAM_CLR_SIGNATURE;
#endif
}
#endif

/**
 * @brief Pulses the system power button for a specified duration to initiate a reboot or power cycle.
 *
 * This function activates the power button signal by calling DNBSWON_ON() and sets the release timer
 * to the specified duration. The timer base is 10ms, so the total pulse duration is (reboot_time * 10ms).
 *
 * @param reboot_time Duration (in units of 10ms) for which the power button should be held.
 */
void PulseSBPowerButton(UINT8 reboot_time)
{
	DNBSWON_ON();
	u8PwrBtn_Rel_Time = reboot_time;   // decrease timer base is 10ms total time 300ms
}

/**
 * @brief Checks and handles the power button release timing.
 *
 * This function decrements the power button release timer (`u8PwrBtn_Rel_Time`)
 * if it is not zero. When the timer reaches zero, it calls `PF_DNBSWON_OFF()`
 * to perform the necessary power-off operation.
 *
 * Typical usage involves calling this function periodically (e.g., in a timer interrupt
 * or main loop) to manage the power button debounce or release logic.
 */
void CheckSBPowerButton(void)
{
	if (u8PwrBtn_Rel_Time!=0x00)
	{
		u8PwrBtn_Rel_Time--;

		if (u8PwrBtn_Rel_Time==0x00)
		{
			PF_DNBSWON_OFF();
		}
	}
}

/**
 * @brief Controls GPIO settings when entering deep sleep mode.
 *
 * This function checks if the system is not in DS5 (deep sleep 5) state.
 * If so, it performs the following actions:
 *   - Calls PWRSEQ_RamDebug with a debug code (0x62) for logging or debugging purposes.
 *   - Disables the S5_ON signal by calling DisableS5_ON(), preparing the system for deep sleep.
 */
void DeepSleepGPIOCtrl(void)
{
	if (SystemNotDS5)
	{
		PWRSEQ_RamDebug(0x62);
		DisableS5_ON();
	}
}

#if (EC_S3_FASTBOOT_SUPPORT)
/**
 * @brief Performs a fast S3 (Suspend to RAM) test sequence.
 *
 * This function checks if the system is currently in the S3 power state.
 * If so, and if the debug power sequence variable `u16Do_PwrSeq_Dbg` is zero,
 * it triggers a simulated press of the Standby (SB) power button for the
 * duration specified by `T_MS_WAKE`.
 *
 * Preconditions:
 * - `SystemIsS3` must indicate the system is in S3 state.
 * - `u16Do_PwrSeq_Dbg` must be 0x00.
 *
 * Actions:
 * - Calls `PulseSBPowerButton()` to simulate a power button press.
 */
void S3FastTestFunc(void)		// [CHECKED]
{
	if (SystemIsS3)
	{
		if (u16Do_PwrSeq_Dbg == 0x00)
		{
			PulseSBPowerButton(T_MS_WAKE);
		}
	}
}
#endif

#if (EC_S4S5_FASTBOOT_SUPPORT)
/**
 * @brief Performs a fast test for S4/S5 power states and triggers appropriate actions.
 *
 * This function checks if the system is currently in S4, S5, or DS5 power states.
 * If so, and if the power sequence debug variable (`u16Do_PwrSeq_Dbg`) is zero,
 * it further checks if the PCH power-on flag is set in `u8PowerSeq_Flag`.
 * - If the flag is set, it pulses the SB power button for a predefined wake time (`T_MS_WAKE`)
 *   and sets `u16Do_PwrSeq_Dbg` to 2000.
 * - If the flag is not set, it triggers the S5 to S0 power sequence via `Oem_TriggerS5S0()`.
 */
void S4S5FastTestFunc(void)		// [CHECKED]
{
	if (SystemIsS5 || SystemIsS4 || SystemIsDS5)
	{
		if (u16Do_PwrSeq_Dbg == 0x00)
		{
			if (IS_MASK_SET(u8PowerSeq_Flag, PCH_Power_On))
			{
				PulseSBPowerButton(T_MS_WAKE);
				u16Do_PwrSeq_Dbg = 2000;
			}
			else
			{
				Oem_TriggerS5S0();
			}
		}
	}
}
#endif

#if (EC_QEVENT_DEBUG)
/**
 * @brief Handles and processes the QEvent debug flag.
 *
 * This function checks if the debug flag `u8QEvent_Debug` is set (non-zero).
 * If set, it calls the `ECQEvent` function with the debug flag and the normal
 * SCI mode as parameters, then resets the debug flag to zero.
 *
 * This is typically used for debugging purposes to trigger and log specific
 * QEvent actions during development or troubleshooting.
 */
void QEventDebugFunc(void)		// [CHECKED]
{
	if (u8QEvent_Debug != 0x00)
	{
		ECQEvent(u8QEvent_Debug, SCIMODE_NORMAL);
		u8QEvent_Debug = 0x00;
	}
}
#endif

/**
 * @brief Sets the delay time for the power sequence operation.
 *
 * This function assigns the specified time value to the system state delay variable,
 * which is used to control the timing of the power sequence.
 *
 * @param time The delay time to set for the power sequence (in units defined by WORD).
 */
void SetDelayDoPowerSeqTime(WORD time)
{
	u16Delay_Sys_State = time;
}

/**
 * @brief Checks and handles the S3 wake delay event for battery 1.
 *
 * This function decrements the S3 wake delay timer (`u8BAT1_S3Wake_Delay_Time`) if it is non-zero.
 * When the timer reaches zero, it triggers the S3 wake delay event by calling `ECQEvent` to notify
 * the BIOS to update the battery state of charge (SOC), and clears the `bat_critical_in_s3` status flag.
 *
 * (workaroound)
 * Notify event after S3 resume, to recovery resume issue.
 *
 * Typical usage: Called periodically to manage battery-related wake events during S3 (suspend to RAM) state.
 */
void Check_S3WakeDlyEvt(void)		// [CHECKED]
{
	if (u8BAT1_S3Wake_Delay_Time != 0)
	{
		u8BAT1_S3Wake_Delay_Time--;

		if (u8BAT1_S3Wake_Delay_Time == 0)
		{
			ECQEvent(Q_S3WAKE_DLY_EVENT, SCIMODE_NORMAL);           // Send this event to notify BIOS to change the battery SOC.
			CLEAR_MASK(u8BAT1_STATUS, bat_critical_in_s3);
		}
	}
}

/**
 * @brief Checks and handles the turn-off sequence for S5_ON power state.
 *
 * This function should be called with a 1ms time base. It decrements the
 * u16Dealy_Prime_Off delay counter. When the counter reaches zero, it checks
 * various wake sources (LAN, RTC, Intel debug, Bluetooth, etc.) to determine
 * if the system should remain powered for wakeup events. If no wake sources
 * are active and the system is not in DS5 state, it disables S5_ON power.
 *
 * @note The function uses several macros and global variables:
 *   - IS_MASK_SET: Checks if a specific bit is set in a variable.
 *   - u8EC_PSW: Power switch/wake status flags.
 *   - u8POWER_FLAG1: Power status flags.
 *   - adapter_in: Indicates if the adapter is connected.
 *   - SystemNotDS5: Indicates if the system is not in DS5 state.
 *   - PWRSEQ_RamDebug: Debug function for power sequence.
 *   - DisableS5_ON: Function to disable S5_ON power.
 *
 * @attention The HP_TWO_RTC_TIMER macro enables additional RTC wake logic.
 */
void CheckTurnOffS5_ON(void)    // Time base is 1ms
{
	if (u16Dealy_Prime_Off != 0x00)
	{
		if (--u16Dealy_Prime_Off == 0x00)
		{
			if (IS_MASK_SET(u8EC_PSW, ec_lan_wake)
					|| IS_MASK_SET(u8EC_PSW, ec_rtc_wake)
#if (HP_TWO_RTC_TIMER)
					|| (IS_MASK_SET(u8EC_PSW, ec_rtc_wake_in_ac)
						&& IS_MASK_SET(u8POWER_FLAG1, adapter_in))
#endif
					|| IS_MASK_SET(u8EC_PSW, ec_intel_debug)
					|| IS_MASK_SET(u8EC_PSW, ec_bt_wake))
			{
				/* Keep PCH power to wakeup system */
			}
			else
			{
				if (SystemNotDS5)
				{
					PWRSEQ_RamDebug(0x61);
					DisableS5_ON();
				}
			}
		}
	}
}

/**
 * @brief Generates a pulse on the PCI SERR (System Error) line.
 *
 * This function configures the PCI SERR line as an output, sets it high to trigger
 * a system error signal, waits for 10 milliseconds, then sets the line low and
 * returns the pin to input mode. This is typically used to signal a PCI system error event.
 *
 * Generate PCI SERR (System Error) to system and O.S will enter BSOD
 * System Error (SERR#) - report address parity errors, data parity error
 * during a special cycle and other non-parity major issue.
 */
void PulsePCI_SERR(void)
{
	//	PCI_SERR_Ctrl() = OUTPUT;
	PCI_SERR_ON();
	DelayXms(10);
	PCI_SERR_OFF();
	//	PCI_SERR_Ctrl() = INPUT;
}

#if (THERMISTER_S4_SUPPORT)
/**
 * @brief Handles thermistor-based power management and system protection.
 *
 * This function monitors the thermistor temperature and manages system behavior
 * accordingly to prevent overheating. It performs the following actions:
 *
 * - Checks if the system is not in thermal factory mode, the lid event is active,
 *   and HDMI input is not detected.
 *   - If temperature exceeds the "Prochot On" threshold, sets the CPU Prochot cause.
 *   - If temperature falls below the "Prochot Off" threshold, clears the CPU Prochot cause.
 *   - If temperature exceeds the shutdown threshold for a specified debounce time,
 *     triggers a system shutdown and resets the shutdown counter.
 *   - Otherwise, resets the shutdown counter.
 * - If the above conditions are not met, clears the CPU Prochot cause and resets the shutdown counter.
 *
 * Additionally, it manages a local hot event:
 * - If not in thermal factory mode and temperature exceeds the local hot threshold for a specified time,
 *   triggers a transition to S4 (hibernate) state, sets CPU temperature to Tj_max, and records the shutdown cause.
 * - If in thermal factory mode and temperature exceeds the local hot threshold plus 20 for a specified time,
 *   (currently disabled by #if 0) would trigger the same S4 transition.
 * - Resets the hot counter if temperature falls below the respective thresholds.
 *
 * Thermistor (NTC) thermal protect method CPU PROCHOT, enter hibernation and
 * shutdown
 *
 * The protect condition : setting by project power
 * 	1. CPU Temp (NTC) >= u8Thm_Lid_Prochot_On and Lid close : CPU PROCHOT Enable
 * 	2. CPU Temp (NTC) <= u8Thm_Lid_Prochot_Off and Lid close : CPU PROCHOT Disable
 */
void ThermistorHibernation(void)		// [CHECKED]
{
	if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE, thermal_factory_mode)
			&& IS_MASK_SET(u8EVENT_STATUS, evt_lid)
			&& (Check_HDMI_IN() == 0)
	   )
	{
		/* TM6 Fan Override */
		if ((u8T_FAN_OVERRIDE_ON_TEMP != 0) && (u8T_FAN_OVERRIDE_OFF_TEMP != 0))
		{
			if (u8THERMISTOR1_TEMP >= u8T_FAN_OVERRIDE_ON_TEMP)
			{
				SET_MASK(u8SYS_MISC6, fan_override);
			}
			else if (u8THERMISTOR1_TEMP <= u8T_FAN_OVERRIDE_OFF_TEMP)
			{
				CLEAR_MASK(u8SYS_MISC6, fan_override);
			}
		}

		/* TM6 PROCHOT Control */
		if ((u8Thm_Lid_Prochot_On != 0) && (u8Thm_Lid_Prochot_Off != 0))
		{
			if (u8THERMISTOR1_TEMP >= u8Thm_Lid_Prochot_On)
			{
				SET_MASK(u8CPU_Prochot_Cause, Thermistor_On);
			}
			else if (u8THERMISTOR1_TEMP <= u8Thm_Lid_Prochot_Off)
			{
				CLEAR_MASK(u8CPU_Prochot_Cause, Thermistor_On);
			}
		}
		else
		{
			CLEAR_MASK(u8CPU_Prochot_Cause, Thermistor_On);
		}

		/* TM6 hibernation */
		if (u8Thm_Lid_S4_Temp != 0)
		{
			if (u8THERMISTOR1_TEMP >= u8Thm_Lid_S4_Temp)
			{
				u16Thm_Lid_S4_Cnt++;

				if (u16Thm_Lid_S4_Cnt >= u16Thm_Lid_S4_Time)
				{
					SET_MASK(u8SYS_MISC1, local_hot_to_s4);
					u8CPU_TEMP = u8CPU_TjMax;
					u16Thm_Lid_S4_Cnt = 0;
					ShutdownCauseFIFO(S4_Lid_HOT_TO_S4);
				}
			}
			else
			{
				u16Thm_Lid_S4_Cnt = 0;
			}
		}
		else
		{
			u16Thm_Lid_S4_Cnt = 0;
		}

		/* TM6 EC shutdown */
		if (u8Thm_Lid_Shutdown_Temp != 0)
		{
			if (u8THERMISTOR1_TEMP >= u8Thm_Lid_Shutdown_Temp)
			{
				u16Thm_Lid_Shutdown_Cnt++;

				if (u16Thm_Lid_Shutdown_Cnt >= u16Thm_Lid_Shutdown_Time)
				{
					Oem_DoTriggerS0S5(SC_ThermistorHOT, TurnOffRVCC);		/* EC shutdown system */
					u16Thm_Lid_Shutdown_Cnt = 0;
				}
			}
			else
			{
				u16Thm_Lid_Shutdown_Cnt = 0;
			}
		}
		else
		{
			u16Thm_Lid_Shutdown_Cnt = 0;
		}
	}
	else
	{
		CLEAR_MASK(u8SYS_MISC6, fan_override);
		CLEAR_MASK(u8CPU_Prochot_Cause, Thermistor_On);
		u16Thm_Lid_Shutdown_Cnt = 0;
	}

	if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE, thermal_factory_mode)
#if 0
			&& (((u8THERMAL_MODE & 0x0F) != performance_mode) && ((u8THERMAL_MODE & 0x0F) != extreme_mode))
#endif
	   )
	{
		/* TM6 hibernation */
		if (u8THERMISTOR1_TEMP >= u8Local_Hot_Temp)
		{
			u8Thmister_Hot_Cnt++;

			if (u8Thmister_Hot_Cnt >= u8Thmister_Hot_Time)		/* Debounce time = 1s * 20 = 20 seconds */
			{
				SET_MASK(u8SYS_MISC1, local_hot_to_s4);
				u8CPU_TEMP = u8CPU_TjMax;						/* Set CPU temperature to Tj_max to notify system into S4 */
				u8Thmister_Hot_Cnt = 0;
				ShutdownCauseFIFO(S4_BOARD_HOT_TO_S4);
			}
		}
		else
		{
			u8Thmister_Hot_Cnt = 0;
		}

		/* TM6 Fan lock */
		if (u8FanLockTripTemp != 0 && u16FanLock_Time != 0)
		{
			if (IS_MASK_SET(u8PLATFORM_MISC,dual_fan_active))
			{
				if ((u8THERMISTOR1_TEMP > u8FanLockTripTemp) && (u16Fan1_Speed == 0 && u16Target_RPM1 != 0))
				{
					u16FanLock_Cnt++;

					if (u16FanLock_Cnt >= u16FanLock_Time)
					{
						if (IS_MASK_SET(u8SYS_MISC1,acpi_os))
						{
							SET_MASK(u8RTM_EVENT, fan_lock_hot_to_s4);
							u8CPU_TEMP = u8CPU_TjMax;
							u16FanLock_Cnt = 0;
							ShutdownCauseFIFO(S4_FanLock_TO_S4);
						}
					}
				}
				else
				{
					u16FanLock_Cnt = 0;
				}
			}
			else
			{
				if ((u8THERMISTOR1_TEMP > u8FanLockTripTemp) && (u16Fan1_Speed == 0 && u16Target_RPM1 != 0))
				{
					u16FanLock_Cnt++;

					if (u16FanLock_Cnt >= u16FanLock_Time)
					{
						if (IS_MASK_SET(u8SYS_MISC1,acpi_os))
						{
							SET_MASK(u8RTM_EVENT, fan_lock_hot_to_s4);
							u8CPU_TEMP = u8CPU_TjMax;
							u16FanLock_Cnt = 0;
							ShutdownCauseFIFO(S4_FanLock_TO_S4);
						}
					}
				}
				else
				{
					u16FanLock_Cnt = 0;
				}
			}
		}
	}
	else
	{
		if (u8THERMISTOR1_TEMP >= (u8Local_Hot_Temp + 20))
		{
			u8Thmister_Hot_Cnt++;
#if 0

			if (u8Thmister_Hot_Cnt >= u8Thmister_Hot_Time)					/* Debounce time =1s *10 = 10 seconds */
			{
				SET_MASK(u8SYS_MISC1,local_hot_to_s4);
				u8CPU_TEMP = u8CPU_TjMax;					/* Set CPU temperature to Tj_max to notify system into S4 */
				u8Thmister_Hot_Cnt = 0;
				ShutdownCauseFIFO(S4_BOARD_HOT_TO_S4);
			}

#endif
		}
		else
		{
			u8Thmister_Hot_Cnt = 0;
		}
	}
}
#endif


#if (IEC62368_SUPPORT)
#if (IEC62368_S4_SUPPORT)
/**
 * @brief Handles the transition to S4 state due to thermistor protection (IEC 62368).
 *
 * This function monitors the system power state, fan status, and thermistor temperature.
 * If the system is in S0 state and the fan error count exceeds the maximum allowed while
 * the thermistor temperature is above the threshold (63�XC), it increments an abnormal
 * time counter. If the abnormal time counter reaches 5, it sets the CPU temperature to
 * Tj_max, triggers a CPU hot event, and records the shutdown cause to notify the system
 * to enter S4 state for protection.
 *
 * - Increments fan error count if a fan error is detected, otherwise resets it.
 * - Increments abnormal time counter if both temperature and fan error count thresholds are met.
 * - Triggers system protection actions if abnormal time persists.
 */
void Thermistor62368Protection_Enter_S4(void)
{
	SET_MASK(u8RTM_EVENT,cpu_hot_to_s4);
	u8CPU_TEMP = u8CPU_TjMax;                // Set CPU temperature to Tj_max to notify system into S4
	ShutdownCauseFIFO(S4_IEC_62368_HOT_TO_S4);
}
#endif

/**
 * @brief Provides thermal protection logic according to IEC 62368 standard.
 *
 * This function monitors thermistor temperature, system power consumption, and battery state of charge
 * to determine if IEC 62368 safety mechanisms should be engaged or disengaged. It increments counters
 * when over-threshold or under-threshold conditions persist, and sets or clears protection flags accordingly.
 *
 * Protection is only applied if the project is not flagged as IEC 62368 valid and the system is not in
 * thermal factory mode.
 *
 * Main logic:
 * - If temperature, power, and battery thresholds are exceeded for 5 consecutive cycles, protection is enabled.
 * - If all values return below thresholds for 5 consecutive cycles, protection is disabled.
 * - Optionally, additional logic for S4 support or specific CPU/GPU SKUs may be invoked.
 *
 * When meet protect condition, turn on CPU PROCHOT function
 *
 * The protect condition : setting by project power
 * 	1. Local sensor #2 temp > 56'C and local sensor #2 temp > local senser #1
 *     temp that keep over 8 sec.
 * 	   (1) Fan Turn on override mode
 *	   (2) CPU PROCHOT assert
 *
 * 	2. when condition #1 occur, both local sensor #1 and local sensor #2 temp
 *     > 65 that keep 3 sec, system enter hibernation.
 */
void Thermistor62368Protection(void)		// BY PROJECT
{
	if (SystemIsS0
			&& IS_MASK_SET(u8SYS_MISC1,acpi_os)
			&& IS_MASK_CLEAR(u8BIOS_OPTION_MODE,thermal_factory_mode)
			&& IS_MASK_SET(u8POWER_FLAG1,adapter_in)
			//&& ((u8THERMAL_MODE & 0x0F) == balance_mode))
	   )
	{
		if (IS_SUPPORT_FAN2())
		{
			/*
				* The TM4 > 58'C  prochot
				*/
			if ((u8THERMISTOR2_TEMP >= TM5_POWER_LIMIT_ON_45W))
			{
				u8OCP_Thm_On_Time++;

				if (u8OCP_Thm_On_Time >= 8)
				{
					SET_MASK(Thermal62368Status, Trigger62368SetWatt);
					apml_runtime_pwr_tbl_waitPS|=apml_runtime_pwr_tbl_currPS; 		//trigger APML change
				}
			}
			else if ((u8THERMISTOR2_TEMP <= TM5_POWER_LIMIT_OFF_45W))			// TM4 < 50
			{
				//u8OCP_Thm_On_Time = 0;
				//CLEAR_MASK(u8SYS_MISC6,thm_iec_62368);
				////CLEAR_MASK(u8SYS_MISC6,fan_override);
				//CLEAR_MASK(u8CPU_Prochot_Cause,Safety_62368);
				if (IS_MASK_SET(Thermal62368Status, Trigger62368SetWatt))
				{
					CLEAR_MASK(Thermal62368Status, Trigger62368SetWatt);
					apml_runtime_pwr_tbl_waitPS|=apml_runtime_pwr_tbl_currPS; 		//trigger APML change
				}
			}

			if (IS_MASK_SET(Thermal62368Status,Trigger62368SetWatt))
			{
				if ((u8THERMISTOR2_TEMP >= TM5_PROCHOT_ON_45W))					// TM4 > 62
				{
					u8OCP_Thm_Off_Time++;

					if (u8OCP_Thm_Off_Time >= 3)
					{
						SET_MASK(u8SYS_MISC6,thm_iec_62368);
						//SET_MASK(u8SYS_MISC6,fan_override);
						SET_MASK(u8CPU_Prochot_Cause,Safety_62368);
						//SET_MASK(Thermal62368Status, Trigger62368SetWatt);
						//apml_runtime_pwr_tbl_waitPS|=0x01; 		//trigger APML change
#if (IEC62368_S4_SUPPORT)
						Thermistor62368Protection_Enter_S4();
#endif
					}
				}
				else if ((u8THERMISTOR2_TEMP <= TM5_PROCHOT_OFF_45W))				// TM4 < 56
				{
					u8OCP_Thm_On_Time = 0;
					CLEAR_MASK(u8SYS_MISC6,thm_iec_62368);
					//CLEAR_MASK(u8SYS_MISC6,fan_override);
					CLEAR_MASK(u8CPU_Prochot_Cause,Safety_62368);
					//CLEAR_MASK(Thermal62368Status, Trigger62368SetWatt);
					//apml_runtime_pwr_tbl_waitPS|=0x01; 		//trigger APML change
					u8OCP_Thm_Off_Time = 0;
				}
			}
			else
			{
				u8OCP_Thm_Off_Time = 0;
			}
		}
		else
		{
			if (IS_MASK_SET(u8SYS_MISC4, ace_17))
			{
				/*
				* The TM4 > 58'C  prochot
				*/
				if ((u8THERMISTOR2_TEMP >= TM5_POWER_LIMIT_ON_15W_17Inch))
				{
					u8OCP_Thm_On_Time++;

					if (u8OCP_Thm_On_Time >= 8)
					{
						SET_MASK(Thermal62368Status, Trigger62368SetWatt);
						apml_runtime_pwr_tbl_waitPS|=apml_runtime_pwr_tbl_currPS; 		//trigger APML change
					}
				}
				else if ((u8THERMISTOR2_TEMP <= TM5_POWER_LIMIT_OFF_15W_17Inch))			// TM4 < 50
				{
					//u8OCP_Thm_On_Time = 0;
					//CLEAR_MASK(u8SYS_MISC6,thm_iec_62368);
					////CLEAR_MASK(u8SYS_MISC6,fan_override);
					//CLEAR_MASK(u8CPU_Prochot_Cause,Safety_62368);
					if (IS_MASK_SET(Thermal62368Status, Trigger62368SetWatt))
					{
						CLEAR_MASK(Thermal62368Status, Trigger62368SetWatt);
						apml_runtime_pwr_tbl_waitPS|=apml_runtime_pwr_tbl_currPS; 		//trigger APML change
					}
				}

				if (IS_MASK_SET(Thermal62368Status,Trigger62368SetWatt))
				{
					if ((u8THERMISTOR2_TEMP >= TM5_PROCHOT_ON_15W_17Inch))					// TM4 > 62
					{
						u8OCP_Thm_Off_Time++;

						if (u8OCP_Thm_Off_Time >= 3)
						{
							SET_MASK(u8SYS_MISC6,thm_iec_62368);
							//SET_MASK(u8SYS_MISC6,fan_override);
							SET_MASK(u8CPU_Prochot_Cause,Safety_62368);
							//SET_MASK(Thermal62368Status, Trigger62368SetWatt);
							//apml_runtime_pwr_tbl_waitPS|=0x01; 		//trigger APML change
#if (IEC62368_S4_SUPPORT)
							Thermistor62368Protection_Enter_S4();
#endif
						}
					}
					else if ((u8THERMISTOR2_TEMP <= TM5_PROCHOT_OFF_15W_17Inch))				// TM4 < 56
					{
						u8OCP_Thm_On_Time = 0;
						CLEAR_MASK(u8SYS_MISC6,thm_iec_62368);
						//CLEAR_MASK(u8SYS_MISC6,fan_override);
						CLEAR_MASK(u8CPU_Prochot_Cause,Safety_62368);
						//CLEAR_MASK(Thermal62368Status, Trigger62368SetWatt);
						//apml_runtime_pwr_tbl_waitPS|=0x01; 		//trigger APML change
						u8OCP_Thm_Off_Time = 0;
					}
				}
				else
				{
					u8OCP_Thm_Off_Time = 0;
				}
			}
			else
			{
				/*
				* The TM4 > 58'C  prochot
				*/
				if ((u8THERMISTOR2_TEMP >= TM5_POWER_LIMIT_ON_15W_16Inch))
				{
					u8OCP_Thm_On_Time++;

					if (u8OCP_Thm_On_Time >= 8)
					{
						SET_MASK(Thermal62368Status, Trigger62368SetWatt);
						apml_runtime_pwr_tbl_waitPS|=apml_runtime_pwr_tbl_currPS; 		//trigger APML change
					}
				}
				else if ((u8THERMISTOR2_TEMP <= TM5_POWER_LIMIT_OFF_15W_16Inch))			// TM4 < 50
				{
					//u8OCP_Thm_On_Time = 0;
					//CLEAR_MASK(u8SYS_MISC6,thm_iec_62368);
					////CLEAR_MASK(u8SYS_MISC6,fan_override);
					//CLEAR_MASK(u8CPU_Prochot_Cause,Safety_62368);
					if (IS_MASK_SET(Thermal62368Status, Trigger62368SetWatt))
					{
						CLEAR_MASK(Thermal62368Status, Trigger62368SetWatt);
						apml_runtime_pwr_tbl_waitPS|=apml_runtime_pwr_tbl_currPS; 		//trigger APML change
					}
				}

				if (IS_MASK_SET(Thermal62368Status,Trigger62368SetWatt))
				{
					if ((u8THERMISTOR2_TEMP >= TM5_PROCHOT_ON_15W_16Inch))					// TM4 > 62
					{
						u8OCP_Thm_Off_Time++;

						if (u8OCP_Thm_Off_Time >= 3)
						{
							SET_MASK(u8SYS_MISC6,thm_iec_62368);
							//SET_MASK(u8SYS_MISC6,fan_override);
							SET_MASK(u8CPU_Prochot_Cause,Safety_62368);
							//SET_MASK(Thermal62368Status, Trigger62368SetWatt);
							//apml_runtime_pwr_tbl_waitPS|=0x01; 		//trigger APML change
#if (IEC62368_S4_SUPPORT)
							Thermistor62368Protection_Enter_S4();
#endif
						}
					}
					else if ((u8THERMISTOR2_TEMP <= TM5_PROCHOT_OFF_15W_16Inch))				// TM4 < 56
					{
						u8OCP_Thm_On_Time = 0;
						CLEAR_MASK(u8SYS_MISC6,thm_iec_62368);
						//CLEAR_MASK(u8SYS_MISC6,fan_override);
						CLEAR_MASK(u8CPU_Prochot_Cause,Safety_62368);
						//CLEAR_MASK(Thermal62368Status, Trigger62368SetWatt);
						//apml_runtime_pwr_tbl_waitPS|=0x01; 		//trigger APML change
						u8OCP_Thm_Off_Time = 0;
					}
				}
				else
				{
					u8OCP_Thm_Off_Time = 0;
				}
			}
		}
	}
	else
	{
		u8OCP_Thm_Off_Time = 0;
		u8OCP_Thm_On_Time = 0;
		CLEAR_MASK(u8SYS_MISC6,thm_iec_62368);
		CLEAR_MASK(u8SYS_MISC6,fan_override);
		CLEAR_MASK(u8CPU_Prochot_Cause,Safety_62368);
		CLEAR_MASK(Thermal62368Status, Trigger62368SetWatt);
	}
}
#endif

#if (EC_USB_CHARGER)
/*
 * USB charging mode control routine.
 */
/**
 * @brief Controls the USB power supply and charging mode based on the specified mode.
 *
 * This function manages the USB power and charging control logic for different USB modes,
 * including CDP (Charging Downstream Port), OFF, DCPAUTO, DCPWAKE, and optionally SDP2 (if dynamic charge is enabled).
 * It also handles additional logic for Type-C Power Delivery (PD) if supported,
 * and sets the appropriate port roles and power controls for TI_PD and RTK_PD controllers.
 *
 * @param mode The USB mode to set. Supported values:
 *             - USBMode_CDP: Enable charging downstream port.
 *             - USBMode_OFF: Disable USB power and charging.
 *             - USBMode_DCPAUTO: Automatic DCP mode (Type-A does not support BC1.2 charge).
 *             - USBMode_DCPWAKE: Wake up and enable DCP mode.
 *             - USBMode_SDP2: (If EC_USBD_DYNAMIC_CHARGE is enabled) Enable SDP2 mode with low ILIM_SEL.
 *
 * @note This function contains conditional compilation blocks for features such as dynamic charging,
 *       Type-C logic, and Power Delivery support. The actual behavior depends on the enabled features
 *       and system configuration.
 */
void OEM_USBPS_CONTROL(UINT8 mode)
{
	if (mode == USBMode_CDP)
	{
		TYPEA_CHG_ON();
		TYPEA_CHG_HI_ON();
		USBCTRL2_ON();
#if (EC_USBD_DYNAMIC_CHARGE)
		TYPEA_SEL_LO();	// ILIM_SEL as High
#endif
#if (CC_LOGIC_SUPPORT)
		TYPEC_CHG_ON();
		TYPEC_CHG_HI_ON();
#endif
	}
	else if (mode == USBMode_OFF)
	{
		TYPEA_CHG_OFF();
		TYPEA_CHG_HI_OFF();
		USBCTRL2_OFF();
#if (EC_USBD_DYNAMIC_CHARGE)
		TYPEA_SEL_LO();	// ILIM_SEL as High
#endif
#if (CC_LOGIC_SUPPORT)
		TYPEC_CHG_OFF();
		TYPEC_CHG_HI_OFF();
#endif
	}
	else if (mode == USBMode_DCPAUTO)
	{
		TYPEA_CHG_ON();
		TYPEA_CHG_HI_ON();
		USBCTRL2_OFF();
#if (EC_USBD_DYNAMIC_CHARGE)
		TYPEA_SEL_LO();	// ILIM_SEL as High
#endif
#if (CC_LOGIC_SUPPORT)
		TYPEC_CHG_ON();
		TYPEC_CHG_HI_ON();
#endif
	}
	else if (mode == USBMode_DCPWAKE)
	{
		TYPEA_CHG_ON();
		TYPEA_CHG_HI_ON();
		USBCTRL2_ON();
#if (EC_USBD_DYNAMIC_CHARGE)
		TYPEA_SEL_LO();	// ILIM_SEL as High
#endif
#if (CC_LOGIC_SUPPORT)
		TYPEC_CHG_ON();
		TYPEC_CHG_HI_ON();
#endif
	}

#if (EC_USBD_DYNAMIC_CHARGE)
	else if (mode == USBMode_SDP2)
	{
		USBCTRL2_ON();
		TYPEA_SEL_HI();	// ILIM_SEL as Low
	}

#endif
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & TI_PD))

	if (System_Pd_type == TI_PD)
	{
		if (mode == USBMode_OFF)
		{
			if (IS_MASK_CLEAR(u8EC_PSW,ec_automation))
			{
				asPDDataS[PD_Port1].BC12_Status.field.SetPortRole = PD_PORT_SINK;
#if (PD_PortAll >= 2)
				asPDDataS[PD_Port2].BC12_Status.field.SetPortRole = PD_PORT_SINK;
#endif
			}
		}
		else
		{
			if ((u8BAT1_RSOC <= USBMode_OFF_RSOC)&&(IS_MASK_SET(asPDDataS[PD_Port1].Status3,Pd_PowerSource))&&(SystemNotS0))
			{
			}
			else
			{
				asPDDataS[PD_Port1].BC12_Status.field.SetPortRole = PD_PORT_DRP;
			}

#if (PD_PortAll >= 2)

			// When PD port is power source, it's don't need to switch.
			// To avoid power drop by re-detect.
			if ((u8BAT1_RSOC <= USBMode_OFF_RSOC)&&(IS_MASK_SET(asPDDataS[PD_Port2].Status3,Pd_PowerSource))&&(SystemNotS0))
			{
			}
			else
			{
				asPDDataS[PD_Port2].BC12_Status.field.SetPortRole = PD_PORT_DRP;
			}

#endif
		}
	}

#endif
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & RTK_PD))

	if (System_Pd_type == RTK_PD)
	{
#if (PD_PortAll == 1)

		if ((u8SYS_USB_MODE != mode) && IS_MASK_SETS(asPDDataS[PD_Port1].Status0,PdRunInNormal+PdRunInit))
		{
			u8SYS_USB_MODE = mode;
			Oem_Pd_usb_port_power_ctrl(PD_Port1);
		}

#endif
#if (PD_PortAll >= 2)

		if ((u8SYS_USB_MODE != mode) && IS_MASK_SETS(asPDDataS[PD_Port1].Status0,PdRunInNormal+PdRunInit) && IS_MASK_SETS(asPDDataS[PD_Port2].Status0,PdRunInNormal+PdRunInit))
		{
			u8SYS_USB_MODE = mode;
			Oem_Pd_usb_port_power_ctrl(PD_Port1);
			Oem_Pd_usb_port_power_ctrl(PD_Port2);
		}

#endif
	}

#endif
}

/**
 * @brief Monitors and controls USB power supply (USBPS) based on system power state and charging conditions.
 *
 * This function manages the USB power supply modes depending on the current system state (S0, S3, S4, S5, DS5),
 * AC/DC power source, battery state of charge, and USB charging enable flags. It ensures appropriate USB power
 * control for different power scenarios, including transitions between sleep, hibernate, and working states.
 *
 * Behavior:
 * - In S3 (suspend to RAM), enables 5V supply and selects USB power mode based on AC/DC and charging enable.
 * - In S4/S5/DS5 (hibernate/off/deep sleep), manages 5V supply and USB power mode, with additional power cycling if needed.
 * - In S0 (working), sets USB power mode to CDP (Charging Downstream Port).
 *
 * Key conditions:
 * - Checks if system is in S3, S4, S5, or DS5 before handling USB power.
 * - Differentiates between AC and DC power sources using adapter_in flag.
 * - Considers battery state of charge (u8BAT1_RSOC) for USB power-off threshold.
 * - Handles USB charging enable flag (usb_charge_en) to determine charging capability.
 * - Performs power cycling of USB and 5V supply if required.
 *
 * Dependencies:
 * - Relies on hardware-specific functions/macros: S55V_ON, USB_PWR_OFF, USB_PWR_ON, DelayXms, Read_S55V,
 *   IS_MASK_SET, OEM_USBPS_CONTROL, and various system state flags.
 */
void OEM_MonitorUSBPS(void)
{
	if (SystemIsS3 || SystemIsS4 || SystemIsS5 || SystemIsDS5)
	{
		if (SystemIsS3)
		{
			/* If OS enter S3 */
			S55V_ON();
#ifdef AMD_MODERN_STANDBY_S3

			if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
			{
				/* AC Mode */
				if (IS_MASK_SET(u8SYS_MODEL, usb_charge_en))
				{
					OEM_USBPS_CONTROL(USBMode_CDP);
				}
				else
				{
					OEM_USBPS_CONTROL(USBMode_CDP);
				}
			}
			else
			{
				/* DC Mode */
				if ((u8BAT1_RSOC <= USBMode_OFF_RSOC))
				{
					OEM_USBPS_CONTROL(USBMode_CDP);
				}
				else
				{
					if (IS_MASK_SET(u8SYS_MODEL, usb_charge_en))
					{
						OEM_USBPS_CONTROL(USBMode_CDP);
					}
					else
					{
						OEM_USBPS_CONTROL(USBMode_CDP);
					}
				}
			}

#else

			if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
			{
				/* AC Mode */
				if (IS_MASK_SET(u8SYS_MODEL, usb_charge_en))
				{
					OEM_USBPS_CONTROL(USBMode_DCPWAKE);
				}
				else
				{
					OEM_USBPS_CONTROL(USBMode_DCPWAKE);
				}
			}
			else
			{
				/* DC Mode */
				if ((u8BAT1_RSOC <= USBMode_OFF_RSOC))
				{
					OEM_USBPS_CONTROL(USBMode_OFF);
				}
				else
				{
					if (IS_MASK_SET(u8SYS_MODEL, usb_charge_en))
					{
						OEM_USBPS_CONTROL(USBMode_DCPAUTO);
					}
					else
					{
						OEM_USBPS_CONTROL(USBMode_OFF);
					}
				}
			}

#endif
		}
		else
		{
			/* If OS enter S4/S5 */
			if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
			{
				/* AC Mode */
				if (IS_MASK_SET(u8SYS_MODEL, usb_charge_en))
				{
					if (!Read_S55V())
					{
						S55V_ON();
						DelayXms(5);
					}

					OEM_USBPS_CONTROL(USBMode_DCPAUTO);
				}
				else
				{
					OEM_USBPS_CONTROL(USBMode_OFF);
				}
			}
			else
			{
				/* DC Mode */
				if ((u8BAT1_RSOC <= USBMode_OFF_RSOC))
				{
					OEM_USBPS_CONTROL(USBMode_OFF);
				}
				else
				{
					if (IS_MASK_SET(u8SYS_MODEL, usb_charge_en))
					{
						if (!Read_S55V())
						{
							S55V_ON();
							DelayXms(5);
						}

						OEM_USBPS_CONTROL(USBMode_DCPAUTO);
					}
					else
					{
						OEM_USBPS_CONTROL(USBMode_OFF);
					}
				}
			}
		}
	}
	else if (SystemIsS0) // if OS in S0
	{
		/* If OS in S0 */
		OEM_USBPS_CONTROL(USBMode_CDP);
	}
}
#endif

#if (CC_LOGIC_SUPPORT)
/**
 * @brief Checks the polarity of the CC (Configuration Channel) and updates the PD1_FAStatus accordingly.
 *
 * This function reads the ID2 and EXT_SEL signals to determine the connection status and polarity
 * of the USB Type-C port. It sets the PD1_FAStatus variable with appropriate flags:
 * - If ID2 is active:
 *   - If EXT_SEL is also active, sets PORT_PARTNER_CONN_STATUS, CC_POLARITY, and DFP_ATTACHED flags.
 *   - If EXT_SEL is not active, sets PORT_PARTNER_CONN_STATUS and DFP_ATTACHED flags.
 * - If ID2 is not active, clears PD1_FAStatus.
 *
 * Dependencies:
 * - Read_ID2(): Returns non-zero if ID2 signal is active.
 * - Read_EXT_SEL(): Returns non-zero if EXT_SEL signal is active.
 * - PD1_FAStatus: Status variable to be updated.
 * - PORT_PARTNER_CONN_STATUS, CC_POLARITY, DFP_ATTACHED: Status flag macros.
 */
void Check_F_CC_POLARITY(void)
{
	if (Read_ID2())
	{
		if (Read_EXT_SEL())
		{
			PD1_FAStatus = PORT_PARTNER_CONN_STATUS | CC_POLARITY | DFP_ATTACHED;
		}
		else
		{
			PD1_FAStatus = PORT_PARTNER_CONN_STATUS | DFP_ATTACHED;
		}
	}
	else
	{
		PD1_FAStatus = 0;
	}
}
#endif









/*
#if (HP_ALT_MODE_SUPPORT && !(Support_PD_Charger))
void Enable_WakeFromG1(void)
{
	SET_MASK(WUESR12, BIT4);    // Write clear for WU116
	SET_MASK(WUEMR12, BIT4);	// wake-up Falling-edge WU116 for GPG1
	ISR15 = BIT1;        		// clear int for GPG1 (WKO116)
	SET_MASK(IER15,BIT1);       // enable int for GPG1 (WKO116)
}


void Disable_WakeFromG1(void)
{
	CLEAR_MASK(IER15,BIT1);  	// disable int for GPG1 (WKO116)
	ISR15 = BIT1;				// clear int for GPG1 (WKO116)
	SET_MASK(WUEMR12,BIT4);		// wake-up Falling-edge WU116 for GPG1
}
#endif
*/

/*
 * (WA) Detection SLP_S4#
 */
/**
 * @brief Monitors the SLP_S4 (Sleep S4) signal and initiates a shutdown sequence if the signal goes low.
 *
 * This function repeatedly checks the SLP_S4 signal (via Read_SUSC()) up to 10 times, with a delay between each check.
 * If the RSMRST signal is high, it acknowledges an eSPI reset if the eSPI interface is supported.
 * The function uses a timer to wait for either the SLP_S4 signal to go low or a timeout to occur.
 * If SLP_S4 goes low, it clears delay values, records the shutdown cause, updates power state variables,
 * and initiates the S0 to S5 power sequence.
 *
 * @note
 * - The function is intended for use in power management scenarios, particularly for handling S4 sleep state transitions.
 * - Debug messages may be sent if UART_DEBUG is defined.
 * - The function relies on several hardware-specific macros and functions.
 */
void WA_Monitor_SLP_S4(void)
{
	UINT8 i;

	for (i = 0; i <10; i++)
	{
		if (IS_RSMRST_HI())
		{
			//Process_eSPI_OOB_Data();
			//EC_ACK_eSPI_SUS_WARN();
#if (ESPI_INTERFACE_SUPPORT)
			EC_ACK_eSPI_Reset();
#endif
		}

		Enable_ETimer_T(50);
		_nop_();
		_nop_();
		_nop_();
		_nop_();

		while ((Check_ETimer_T_Overflow()==ExTimerNoOverflow) && Read_SUSC()); // check SLP_S4 or time-out

		Stop_ETimer_T();

		if (!Read_SUSC())  // check SLP_S4 is low
		{
			break;
		}
	}

	if (!Read_SUSC())
	{
		// clear delay value and call shutdown.
		WNCKR = 0x00;               // Delay 15.26 us
		WNCKR = 0x00;               // Delay 15.26 us
		WNCKR = 0x00;               // Delay 15.26 us
		WNCKR = 0x00;               // Delay 15.26 us
		WNCKR = 0x00;               // Delay 15.26 us
		WNCKR = 0x00;               // Delay 15.26 us
		ShutdownCauseFIFO(SC_WA_ShutDown);  //0x1A
		u8System_Pwr_State=SYSTEM_S0_S5;
		u8Power_Seq_Step = 1;
		u16Delay_PwrSeq = 0x00;
#ifdef UART_DEBUG
		TxMsg_PwrStateChg();
#endif
		//Oem_S0S5Sequence();
		Oem_PwrSequence(asPowerSEQS0S5,(sizeof(asPowerSEQS0S5)/sizeof(sPowerSEQ)));
	}
}



#if (SUPPORT_SHUTTERCAM)
/*
 * Camera Shutter Manager,
 */
/**
 * @brief Controls the camera shutter and status based on system state and flags.
 *
 * This function manages the camera control logic, including shutter gating timing,
 * camera on/off status, and event notifications. It checks the system power state,
 * host control flags, and internal timing variables to determine when to enable or
 * disable the camera, update status flags, and trigger related events.
 *
 * Behavior:
 * - If the system is in S0 (active) state:
 *   - If the host control flag is set, disables the camera input control and sets the shutter gating timer.
 *   - If the shutter gating timer is active, decrements the timer and, upon expiration, enables the camera input,
 *     updates control flags, and handles resend and off conditions.
 *   - If the timer is not active, checks for changes in the camera shutter status and updates flags and events accordingly.
 * - If the system is not in S0 state:
 *   - Disables the camera input control and sets the shutter gating timer to a default value.
 *
 * Side Effects:
 * - Modifies hardware control registers and several global status/control variables.
 * - May trigger camera status change events and keyboard scan code events.
 */
void Oem_CamCtrl(void)
{
	if (SystemIsS0)
	{
		if (u8HOST_CS_FLAG)
		{
			CLEAR_MASK(GCR34,CAMINCTL);
			u8Shutter_Gatting_Time = 2;
		}
		else if (u8Shutter_Gatting_Time)
		{
			u8Shutter_Gatting_Time--;

			if (!u8Shutter_Gatting_Time)
			{
				SET_MASK(GCR34,CAMINCTL);
				CLEAR_MASK(u8Shutter_Control,cam_off);

				if (IS_MASK_SET(u8Shutter_Control,cam_resend))
				{
					CLEAR_MASK(u8Shutter_Control,cam_resend);
					SET_MASK(GCR34,RSDENB);
				}

				if (IS_MASK_SET(GCR34,SHUTTER_STAT))
				{
					SET_MASK(u8Shutter_Control,cam_off);
				}
			}
		}
		else
		{
			if (IS_MASK_SET(GCR34,SHUTTER_STAT)!=IS_MASK_SET(u8Shutter_Control,cam_off))
			{
				CLEAR_MASK(u8Shutter_Control,cam_off);
				CLEAR_MASK(u8SYSTEM_FLAG1,camera_status);

				if (IS_MASK_SET(GCR34,SHUTTER_STAT))
				{
					SET_MASK(u8Shutter_Control,cam_off);
					SET_MASK(u8SYSTEM_FLAG1,camera_status);
				}

				ECQEvent(Q_CAMERA_STATUS_CHANGE, SCIMODE_NORMAL);

				//CLEAR_MASK(GCR34,CAMINCTL);
				//u8Shutter_Gatting_Time = 30;
				if (IS_MASK_SET(u8FACTORY_MODE,FnKeyScanCode))	//Fn right key
				{
					e0_prefix_(0x1D, MAKE_EVENT);            // E0 11
				}
			}
		}
	}
	else
	{
		CLEAR_MASK(GCR34,CAMINCTL);
		u8Shutter_Gatting_Time = 10;
	}
}
#endif  //  SUPPORT_SHUTTERCAM


/**
 * @brief Handles the disabling of the power button based on the BIOS command.
 *
 * This function processes the current BIOS command (`u8BIOS_CMD`) and performs actions
 * related to power button control and fan operation:
 * - If the BIOS command is 0x5E, it enables full fan operation and thermal factory mode
 *   to prevent thermal shutdown during BIOS flashing, turns off the DNBSWON signal,
 *   and initializes the power switch-off timer (`u16PSW_Timer`) to `T_PSWOFF`.
 * - If the BIOS command is 0x00, it clears the fan full-on and thermal factory mode options.
 *
 * No action is taken for other command values.
 */
void Hook_E5_DisablePowerButton(void)
{
	switch (u8BIOS_CMD)
	{
	case 0x5E :
		/* for BIOS flash process need turn on Fan to avoid thermal shutdown!! */
		SET_MASK(u8BIOS_OPTION_MODE,(bios_fan_fullon+thermal_factory_mode));
		DNBSWON_DISABLE();
		/* initialize counter, Counter size: Word */
		u16PSW_Timer = T_PSWOFF;
		break;

	case 0x00 :
		CLEAR_MASK(u8BIOS_OPTION_MODE,(bios_fan_fullon+thermal_factory_mode));
		DNBSWON_ENABLE();
		break;
	}
}



/*------------------------------------------------------------------------------
 * OEM Power Squencce routine, which includes:
 * S5  -> S0
 * S0  -> S5
 * S3  -> S0
 * S0  -> S3
 * DS3 -> S3
 * S3  -> DS3
 * DS5 -> S5
 * S5  -> DS5
 *----------------------------------------------------------------------------*/
/**
 * @brief Executes a power sequence based on the provided sequence table.
 *
 * This function processes a sequence of power control steps defined in the `pwr_seq` array.
 * Each step may either execute a function directly or check a status condition before proceeding.
 * Delays between steps are handled using the `u16Delay_PwrSeq` variable, which acts as a countdown timer.
 * The function is intended to be called periodically (e.g., in a timer interrupt or main loop).
 *
 * @param pwr_seq Pointer to an array of sPowerSEQ structures, each defining a step in the power sequence.
 * @param pwr_seq_len The number of steps in the power sequence array.
 *
 * @note
 * - The function uses global/static variables `u16Delay_PwrSeq` and `u8Power_Seq_Step` to track delay and sequence progress.
 * - If UART_DEBUG is defined, the function transmits the current step via `TxMsg_PwrSeqStep`.
 * - The function returns early if a delay is still pending.
 * - Each step can either execute a function or check a status pin before proceeding.
 */
void Oem_PwrSequence(const sPowerSEQ* pwr_seq, UINT8 pwr_seq_len)
{
	if (u16Delay_PwrSeq != 0x00)
	{
		u16Delay_PwrSeq--;              // 1 mSec count base

		if (u16Delay_PwrSeq != 0x00)
		{
			return;
		}
	}

	while (u8Power_Seq_Step < pwr_seq_len)
	{
		if (pwr_seq[u8Power_Seq_Step].checkstatus==0x00) // Do function
		{
			(pwr_seq[u8Power_Seq_Step].func)();
			u16Delay_PwrSeq = pwr_seq[u8Power_Seq_Step].delay;
#ifdef UART_DEBUG
			TxMsg_PwrSeqStep(u8Power_Seq_Step);
#endif
			u8Power_Seq_Step++;

			if (u16Delay_PwrSeq!=0x00)
			{
				break;
			}
		}
		else                                            // Check input status pin
		{
			if ((pwr_seq[u8Power_Seq_Step].func)())
			{
				u16Delay_PwrSeq = pwr_seq[u8Power_Seq_Step].delay;
#ifdef UART_DEBUG
				TxMsg_PwrSeqStep(u8Power_Seq_Step);
#endif
				u8Power_Seq_Step++;
			}

			break;
		}
	}
}

/*-----------------------------------------------------------------------------
 * @endcode  End of OEM_POWER.C
 */
