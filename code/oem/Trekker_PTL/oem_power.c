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
		static const char msgLPCRST[] = "CPU SYS_RST \n\r ";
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

/*
 * setup power sequence state and cleae power sequence variables
 */
void SetPowerSeqStep(UINT8 u8pwr_step)		// [CHECKED]
{
	PWRSEQ_RamDebug(0xAA);
	PWRSEQ_RamDebug(u8pwr_step);
	u8System_Pwr_State = u8pwr_step;
	u8Power_Seq_Step = 1;
	u16Delay_PwrSeq = 0x00;
}

/*
 * Send power button press to PCH to turn on PCH power on state machine.
 */
UINT8 PF_DNBSWON_ON(void)
{
	DNBSWON_ON();
	u8PwrBtn_Rel_Time = 0x00;     // Clear DNBSWON OFF counter first
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * Send power button release to PCH to stop PCH power button over write
 * counter (4 second shutdown)
 */
UINT8 PF_DNBSWON_OFF(void)
{
	DNBSWON_OFF();
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * Assert PCH RSMRST to Low
 */
UINT8 PF_RSMRST_ON(void)
{
	RSMRST_ON();
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * De-assert PCH RSMRST to High
 */
UINT8 PF_RSMRST_OFF(void)
{
	RSMRST_OFF();
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

UINT8 PF_MainOnGPIO(void)
{
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}
/*
 * Enable MUTE (shutdown) audio amplifier to fix bo when amplifier power on
 */
UINT8 PF_VOLMUTE_ON(void)
{
	VOLMUTE_ON();
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * Disable MUTE (shutdown) audio amplifier after audio chipset ready to play
 */
void PF_VOLMUTE_OFF(void)
{
	VOLMUTE_OFF();
}

/*
 * Report system power source to chipset, chipset will to control deep sleep
 * mode, normal sleep or performance mode by power source type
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

	return 1;                  /* Only for consistancy of function type.
	                            * Change function type from (void *)(funcPtr)(void)
	                            * to (UINT8 *)(funcPtr)(void)
	                            */
}

/*
 * Assert CPU PROCHOT to reduction power consumprtion in system off
 */
void PF_PCH_PROCHOT_ON(void)
{
	PCH_PROCHOT_ON();
}

/*
 * disable CPU PROCHOT (throttle) function
 */
UINT8 PF_PCH_PROCHOT_OFF(void)
{
	PCH_PROCHOT_OFF();
	/* Only for consistancy of function type Change function type from
	 * (void *)(funcPtr)(void) to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * Setting GPIO before PCH resume from Sleep
 */
UINT8 S5_Pch_Gpio_PwrOn(void)
{
	Hook_SMIOFF();
	Hook_SCIOFF();
	PF_PCH_PROCHOT_OFF();
	return 1;
}

/*
 * Setting GPIO before PCH resume from Sleep
 */
UINT8 S5_Pch_Gpio_PwrOff(void)
{
	Hook_SMION();
	Hook_SCION();
	return 1;
}


/*
 * Setting GPIO before PCH resume from Sleep
 */
UINT8 S0_Pch_Gpio_PwrOn(void)
{
	Hook_A20ON();
	Hook_KBRSTOFF();
#ifdef HDMI_Retimer_FW_UPDATE
	ANX_Init();
	ANX_Update_Function();
#endif
	return 1;
}

/*
 * Setting GPIO before PCH resume from Sleep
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

/*
 * Read PCH SLP_S3# status to enter/exit S3 or Deep S3.
 * u16RTC_Reset_Time (workaround) -
 *		SLP_S3# not become high over 2.5 sec after PCH power button press.
 *		It will reset RTC at next booting after hold power button shutdown by EC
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

#if 0 // If DCI enabling to disable this

	if ((u16RTC_Reset_Time >=1000)&&(u16RTC_Reset_Time <1010))
	{
		//RSMRST_ON();
	}
	else
	{
		//RSMRST_OFF();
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

/*
 * Read PCH SLP_S4# status to enter/exit S4/S5 or Deep S4/S5.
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

/*
 * Turn on periphernal device power. this power only work in S0
 */
UINT8 PF_MAINON_ON(void)
{
#if (IO830x_SUPPORT)		// PS CHECK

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

#ifdef SUP_FN_MAJOR_HOTKEY

	if (IS_MASK_SET(u8SYS_MISC1, action_key_en)) // Action mode disable, FN Lock is turn on
	{
		FNLK_LED_OFF();
	}
	else
	{
		FNLK_LED_ON();
	}

#else

	if (IS_MASK_SET(u8SYS_MISC1, action_key_en)) // Action mode disable, FN Lock is turn on
	{
		FNLK_LED_ON();
	}
	else
	{
		FNLK_LED_OFF();
	}

#endif //SUP_FN_MAJOR_HOTKEY
#endif
	MAINON_ON();
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * Turn on KB LED PWR
 */
UINT8 PF_KB_LED_PWR_ON(void)
{
	KB_LED_PWR_ON();
	return 1;
}
/*
 * Turn off KB LED PWR
 */
UINT8 PF_KB_LED_PWR_OFF(void)
{
	KB_LED_PWR_OFF();
	return 1;
}


/*
 * Trun on device power
 */
UINT8 S0_Dev_Pwr_On(void)
{
	OVDD_EN_ON();
#if (EC_USB_CHARGER)
	OEM_USBPS_CONTROL(USBMode_CDP);
#endif	/*(EC_USB_CHARGER) */
	LTE_POWER_ON();
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * Turn on Ethernet module power include local and wireless LAN module
 */
void PF_LANPOWER_ON(void)
{
	LAN_POWER_ON();
	WLAN_POWER_ON();
}

/*
 * Turn on USB port power and setting BC 1.2 mode
 */
void PF_USB_ON(void)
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
}

/*
 * Turn on USB device power
 */
UINT8 S0_Usb_Dev_Pwr_On(void)
{
	HUB_PWR_ON();
	PF_LANPOWER_ON();
	PF_USB_ON();
	return 1;
}

/*
 * Turn off Ethernet module power
 */
void PF_LANPOWER_OFF(void)
{
	if (IS_MASK_SET(u8EC_PSW, ec_lan_wake))
	{
		// Don't turn off lan power for wake on lan
	}
	else
	{
		// for Non-vPro mode
		LAN_POWER_OFF();
		WLAN_POWER_OFF();
	}
}

/*
 * Turn off USB port power and only call in sleeping mode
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
			OEM_USBPS_CONTROL(USBMode_DCPWAKE);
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
			/* For TYPE-A Non USB Charge */
#if (Support_AMD_ModernStandby)
			USB_PWR_ON();
#else
			USB_PWR_OFF();
#endif
#if (EC_USB_CHARGER)

			/* DC Mode */
			if (IS_MASK_SET(u8SYS_MODEL, usb_charge_en))
			{
				OEM_USBPS_CONTROL(USBMode_DCPAUTO);
			}
			else
			{
				OEM_USBPS_CONTROL(USBMode_OFF);
			}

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
	else                        // OS enter S4/S5
	{
		/* If OS enter S4/S5 */
		/* For TYPE-A Non USB Charge */
		USB_PWR_OFF();
#if (!EC_USB_CHARGER)
		// Non-USB charge function!!
#if (EC_USBD_DYNAMIC_CHARGE)
		TYPEA_SEL_LO();// ILIM_SEL as High
#endif
#if (CC_LOGIC_SUPPORT)
		TYPEC_CHG_OFF();
		TYPEC_CHG_HI_OFF();
#endif
#endif
	}

	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}


/*
 * Turn off USB device power
 */
UINT8 S3_Usb_Dev_Pwr_Off(void)
{
	PF_LANPOWER_OFF();
	PF_USB_OFF();
	HUB_PWR_OFF();
	return 1;
}


/*
 * Trun off device power
 */
UINT8 PF_MainOffGPIO(void)
{
	EC_MAINON_OFF_GPIO();
	OVDD_EN_OFF();
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * Turn off periphernal device power.
 */
UINT8 PF_MAINON_OFF(void)
{
	MAINON_OFF();
#ifdef HP_FPS_SUPPORT
	DelayXms(20);
	FPR_OS_STATE_OFF();
#endif
	LTE_POWER_OFF();
	KB_LED_PWR_OFF();
#if HP_PLN_SUPPORT
	/* de-assert PLN if hold power button > 2 sec */
	SSD_PLN_OFF();
#endif
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * Turn on CPU Core power. this power only work in S0
 */
UINT8 PF_VRON_ON(void)
{
	VRON_ON();
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * Turn off CPU Core power.
 */
UINT8 PF_VRON_OFF(void)
{
	VRON_OFF();
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * detect HW power good ready to booting. EC will shutdown power off if HW
 * power good not ready over 500ms to protect CPU.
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

/*
 * Send EC (System) Power OK to PCH to ready to BIOS booting.
 * 	IMVP_PG -> PCH_PWROK -> EC_PWROK -> SYS_PWROK -> PLTRST(PCH)
 *		-> CPURST(CPU) -> BIOS booting (System)
 */
UINT8 PF_ECPWROK_ON(void)
{
	ECPWROK_ON();
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * Assert EC Power OK (Low) to enter sleep mode
 */
UINT8 PF_ECPWROK_OFF(void)
{
	ECPWROK_OFF();
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * Detect Crisis key (Win + V) and boot to BIOS/EC flash recovery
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

/*
 * Intel ME in production mode to update ME FW
 */
UINT8 PF_ME_LOCK(void)
{
	ME_LOCK();
	//ME_UNLOCK_PinType=INPUT;   // Enable ME function
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

UINT8 PF_TOP_SWAP_OFF(void)
{
	TOP_SWAP_OFF();
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

void PF_ME_UNLOCK(void)
{
	ME_UNLOCK();           // Disable ME function
	//ME_UNLOCK_PinType=OUTPUT;
}

#if (SUPPORT_CAMERA_WP)
UINT8 PF_CAMERA_WP_ON(void)
{
	CAMERA_WP_ON();
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}
#endif

/*
 * Enable CPU PECI Pin
 */
UINT8 PF_PECI_Enable(void)
{
#ifdef PECI_SUPPORT
	PECI_Enable();
#endif
	return 1;
}

/*
 * Disable CPU PECI Pin
 */
UINT8 PF_PECI_Disable(void)
{
#ifdef PECI_SUPPORT
	PECI_Disable();
#endif
	return 1;
}

/*
 * Wait PCH power ready to ds-assert RSMRST
 */
UINT8 PF_Read_1_5PWRGD(void)
{
	PWRSEQ_RamDebug(0x18);

	if (Read_1_5PWRGD())
	{
		Delay1MS(70);
		RSMRST_OFF();
		PWRSEQ_RamDebug(0x19);
#if (IO8013_SUPPORT)		// PS CHECK
		IO_MCU_RST_OFF();
#endif
		return (1);
	}

	return (0);
}

/*
 * Configuration "Top-Block Swap" function, PCH swap top block in SPI flash
 * (the boot block) with another location. The allows safe update the Boot
 * Block even if a power failure occurs.
 *
 * Top Swap strip pin is combine pin 2 function
 *  - Top Swap strip for boot block before PLTRST
 *  - Audio Codec ACZ_SPKR in S0, EC need set to input
 */
UINT8 PF_TopSwapStrapPin(void)
{
	if (IS_MASK_SET(u8POWER_FLAG3, topswap_pin) || IS_MASK_SET(u8POWER_FLAG3, bios_topswap_en))
	{
		TOP_SWAP_ON();
	}
	else
	{
		TOP_SWAP_OFF();
	}

	/* Only for consistancy of function type Change function type from
	 * (void *)(funcPtr)(void) to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * Intel ME strip to control ME operation mode.
 * - high : ME in development mode and can update ME firmware
 * - Low : ME in production mode and ME firmware is lock can't update it
 */
UINT8 PF_MEStrapPin(void)
{
	if (BRAM[62] == 0x55)
	{
		BRAM[62] = 0x00;
		/* pin is High : Un-lock ME function */
		PF_ME_UNLOCK();
	}
	else
	{
		if (IS_MASK_SET(u8Disable_ME_Hotkey, DME_Hotkey1)
				&& IS_MASK_SET(u8Disable_ME_Hotkey, DME_Hotkey2)
				&& IS_MASK_SET(u8Disable_ME_Hotkey, DME_Hotkey3))
		{
			/* pin is High : Un-lock ME function */
			PF_ME_UNLOCK();
		}
		else
		{
			/* pin is LOW : Lock ME function */
			PF_ME_LOCK();
		}
	}

	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * Turn on Suspend Power (DDR Power). This power need keep when system
 * enter suspend.
 */
UINT8 PF_SUSON_ON(void)
{
	SUSON_ON();
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * Read CPU Core power good ready to booting
 */
UINT8 PF_Read_IMVP(void)
{
	if (Read_IMVP_PWRGD())
	{
		return 1;
	}
	else
	{
	}

	return 0;
}

UINT8 PF_TS_RST_LO(void)
{
	TS_RST_LO();            //(1) Set TS RST# pin to LOW. EC RAM BIT7 flag set 0.
	return 1;
}

UINT8 PF_TS_RST_HI(void)
{
	TS_RST_HI();            //(1) Set TS RST# pin to LOW. EC RAM BIT7 flag set 0.
	return 1;
}

UINT8 PF_EN_5V_DDR_ON(void)
{
	EN_5V_DDR_ON();
	return 1;
}

UINT8 PF_EN_5V_DDR_OFF(void)
{
	EN_5V_DDR_OFF();
	return 1;
}

UINT8 PF_RVCC_ON(void)
{
#ifdef HP_FPS_SUPPORT
	u8FPS_OSstate_Debounce = 50;	/* Time base: 10ms */
#endif

	if (!Read_S5_ON())
	{
#if (ESPI_INTERFACE_SUPPORT)
		CLEAR_MASK(ESGCTRL2, ESPIIPG);
#endif
		DNBSWON_OFF();		/* Fixed ME status incorrect! */
		USB_PWR_OFF();		/* turn off USB port power plan!! */
		Delay1MS(50);
		RSMRST_ON();
		Delay1MS(5);		/* Delay 5ms for rsmrst */
		S05V_ON();
		S5_ON();			/* Turn on 3VS5 power */
		S55V_ON();			/* Turn on 5VS5 power */
		Delay1MS(15);
		EN_5V_DDR_ON();
		DPWROK_EC_ON();
		Delay1MS(10);
		MRESET_OFF();
		SLP_SUSON_ON();
#if ((PROJECT_PLATFORM == ENVY_PTL_DIS) || (PROJECT_PLATFORM == ENVY_PTL_UMA))
		PF_MEStrapPin();
#endif
	}

#if (HP_GAMING_EXT_MCU_KEYBOARD)
	PerKeyCheckBootHotkey();
	MCUKB_RESET_OFF();
	Enable_MCU_KBBL();
#endif
	return 1;
}

void DisableS5_ON(void)
{
	/* Non-vPro */
	if (IS_MASK_CLEAR(u8EVT_Status1, EC_SW_Mirror))
	{
		DPWROK_EC_OFF();
		RSMRST_ON();
		Delay1MS(1);
		SLP_SUSON_OFF();
		MRESET_ON();
		Delay1MS(1);
		DPWROK_EC_OFF();
		EN_5V_DDR_OFF();
		BAT_LOW_LOW();
		S5_OFF();
		S05V_OFF();
#if (TYPEC_PD_SUPPORT)

		if (System_Pd_type == NONE_PD)
#endif
		{
#if (!EC_USB_CHARGER)
			S55V_OFF(); 		/* Turn off 5VS5 power rail */
#endif
		}

		DSW_ON_DIS();			/* Turn off DSW_ON for CPU */
#if ((IO8013_SUPPORT) || (IO830x_SUPPORT))
		u8IO_Status = 0;
#endif
#if (HP_GAMING_EXT_MCU_KEYBOARD)
		MCUKB_RESET_ON();
		Disable_MCU_KBBL();
#endif
		ACPRESENT_OFF();
		PF_DNBSWON_ON();
#if (ESPI_INTERFACE_SUPPORT)
		RSTS &= 0x3F;
		DelayXms(1);
		RSTS |= 0x44;
		SET_MASK(ESGCTRL2, ESPIIPG);
#endif
	}
}

/*
 * Turn off Resume VCC power of PCH and need keep resumce VCC power for
 * system wakeup
 */
UINT8 PF_RVCC_OFF(void)
{
#ifdef SUPPORT_RTC_WAKEUP_BY_EC

	if (IS_MASK_SET(u8EC_PSW, ec_lan_wake)
			||IS_MASK_SET(u8EC_PSW, ec_bt_wake) // 20120604
			||IS_MASK_SET(u8EC_PSW,ec_intel_debug))
#else
	if (IS_MASK_SET(u8EC_PSW, ec_lan_wake)
#if (HP_TWO_RTC_TIMER)
			|| (IS_MASK_SET(u8EC_PSW, ec_rtc_wake_in_ac) && IS_MASK_SET(u8POWER_FLAG1, adapter_in))
			|| IS_MASK_SET(u8EC_PSW, ec_rtc_wake)
			|| IS_MASK_SET(u8EC_PSW, ec_bt_wake)
			|| IS_MASK_SET(u8EC_PSW, ec_intel_debug))
#endif
#endif
	{
		;
	}
	else
	{
		/*
		 * DC mode or RTC wake up disalbe
		 */
		/* Non-vPro sku */
		if (IS_MASK_SET(u8PowerSeq_Flag, Turn_Off_PCH_Power)
#ifdef SUPPORT_RTC_WAKEUP_BY_EC
				|| (IS_MASK_SET(u8EC_PSW, ec_rtc_wake) && (u8BIOS_Rtc_Write==0xA5))
#endif
#if (SUPPORT_PSEUDO_G3)
				|| (IS_MASK_CLEAR(u8EC_PSW, ec_rtc_wake)
					&& IS_MASK_SETS(VWIDX41,F_IDX41_PRIMPWRDNACK+F_IDX41_PRIMPWRDNACK_VALID))
#endif
		   )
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
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}



/*
 * Turn off Suspend Power (DDR Power).
 */
UINT8 PF_SUSON_OFF(void)
{
	SUSON_OFF();
	/* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}


/*
 * Turn off Sensor Hub power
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
/*
 * Turn on TYPE-C PD IC port power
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

/*
 * Turn off TYPE-C PD IC port power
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






/*
 * Report system power source is AC adapter to Chipset
 */
void PF_ACPRESENT_ON(void)
{
	ACPRESENT_ON();
}

/*
 *  Do S5,S4 -> S0 power sequnce
 */
const sPowerSEQ  asPowerSEQS5S0[]=
{
	{ 0x0000,                   0,      0,  },  // Dummy step always in the top of tabel
	{ Hook_Win_Vkey,            1,		0,	},
	{ PF_DNBSWON_OFF,           0,		0,	},
	{ PF_TS_RST_LO,             0, 		0,	},
	{ PF_RVCC_ON,               20, 	0,	},
	{ PF_Read_1_5PWRGD,         50,     1,  },
	{ PF_TopSwapStrapPin,       0,      0,  },
	{ PF_Check_ACPRESENT,       130,    0,  },
#if ((PROJECT_PLATFORM != ENVY_PTL_DIS) || (PROJECT_PLATFORM != ENVY_PTL_UMA))
	{ PF_MEStrapPin,            0,      0,  },
#endif
	{ S5_Pch_Gpio_PwrOn,        0,      0,  },
	{ PF_DNBSWON_ON,            80,     0,  },
	{ PF_DNBSWON_OFF,           0,      0,  },
#if (ESPI_INTERFACE_SUPPORT)
	{ PF_INIT_PMIO,             0,      0,  },  // for eSPI
#endif
	{ PF_Read_SUSB,             0,      1,  },
	{ PF_Read_SUSC,             0,      1,  },
	{ PF_SUSON_ON,              0,      0,  },
	{ S0_Usb_Dev_Pwr_On,        5,      0,  },
	{ PF_MainOnGPIO,            1,      0,  },
	{ PF_VOLMUTE_ON,            0,      0,  },
	{ PF_MAINON_ON,             1,      0,  },
	{ PF_KB_LED_PWR_ON,         0,      0,  },
	{ PF_TS_RST_HI,             0, 		0,	},
	{ S0_Dev_Pwr_On,            10,     0,  },
	{ S0_Pch_Gpio_PwrOn,        0,      0,  },
#if CONFIG_RICHTEK_RT3700
	{ RT3700_Update_Function,   0,      0,  },
#endif
#if CONFIG_RICHTEK_RT3645
#if (PROJECT_PLATFORM == ENVY_PTL_UMA)
	{ RT3645_Update_Function,   0,      0,  },
#endif
#endif
	{ PF_VRON_ON,               0,      0,  },
#if (TYPEC_PD_SUPPORT && (TYPEC_PD_TYPE & IFX_PD))
	{ PD_InfoPowerState_S0,     0,      0,  },
#endif
	{ PF_Read_HWPG,             10,     1,  },
	{ PF_VRON_ON,               150,    0,  },      // orignal
	{ PF_PECI_Enable,           10,     0,  },
	{ ReadThmSensorID,          0,      0,  },
	{ InitThmSensor1,           0,      1,  },
	{ InitThmSensor2,           0,      1,  },
	{ PF_Read_IMVP,             0,      1,  },
	{ PF_ECPWROK_ON,            15,     0,  },
	{ PF_ME_LOCK,               0,      0,  },
	{ PF_TOP_SWAP_OFF,          0,      0,  },
#if (IR_SENSOR_SUPPORT)
	{ Init_OST_IR_Sensor,       0,      0,  },
#endif
	{ S5_S0Variable,            0,      0,  },  // always in the end of tabel

};

/*
 *  Do S0 -> S5,S4 power sequnce
 */
const sPowerSEQ  asPowerSEQS0S5[]=
{

	{ 0x0000,                   0,      0,  },  // Dummy step always in the top of tabel
	{ PF_DNBSWON_OFF,           0,      0,  },
#if (HP_PC_BEEPSOUND_SUPPORT)
	{ PF_TOP_SWAP_OFF,          0,      0,  },	// for leakage (aka PC beep)
#endif //HP_PC_BEEPSOUND_SUPPORT
	{ PF_ME_LOCK,               0,      0,  },
	{ PF_PECI_Disable,          0,      0,  },
#if (TYPEC_PD_SUPPORT && (TYPEC_PD_TYPE & IFX_PD))
	{PD_InfoPowerState_S5,      0,      0,  },
#endif
	{ PF_ECPWROK_OFF,           40,     0,  },
	{ PF_MainOffGPIO,           1,      0,  },
	{ PF_KB_LED_PWR_OFF,        0,      0,  },
	{ PF_MAINON_OFF,            0,      0,  },
	{ PF_TS_RST_LO,             0, 		0,	},
	{ PF_VRON_OFF,              5,      0,  },
	{ S3_Usb_Dev_Pwr_Off,       10,     0,  },
	{ S0_Pch_Gpio_PwrOff,       0,      0,  },
	{ S5_Pch_Gpio_PwrOff,       0,      0,  },
	{ PF_Check_ACPRESENT,       0,      0,  },
	{ PF_SUSON_OFF,             0,      0,  },
	{ PF_HUB_PWR_OFF,           0,      0,  },
#if (SUPPORT_CAMERA_WP)
	{ PF_CAMERA_WP_ON,			0,		0,	},
#endif
	{ PF_PCH_PROCHOT_OFF,       0,      0,  },
	{ PF_RVCC_OFF,              0,      0,  },
	{ PF_VOLMUTE_ON,            0,      0,  },
	{ S0_S5Variable,            0,      0,  },  // always in the end of tabel

};

/*
 *  Do S3 -> S0 power sequnce
 */
const sPowerSEQ  asPowerSEQS3S0[]=
{

	{ 0x0000,                   0,      0,  },  // Dummy step always in the top of tabel
	{ PF_DNBSWON_OFF,           0,      0,  },
	{ S5_Pch_Gpio_PwrOn,        0,      0,  },
	{ S0_Usb_Dev_Pwr_On,        5,      0,  },
#if (TYPEC_PD_SUPPORT && (TYPEC_PD_TYPE & IFX_PD))
	{ PD_InfoPowerState_S0,     0,      0,  },
#endif
	{ PF_MainOnGPIO,            1,      0,  },
	{ PF_MAINON_ON,        	    1,     	0,  },
	{ S0_Dev_Pwr_On,            10,     0,  },
	{ S0_Pch_Gpio_PwrOn,        0,      0,  },
	{ PF_Read_HWPG,             100,    1,  },
	{ PF_PECI_Enable,           10,     0,  },
	{ PF_VRON_ON,               150,    0,  },
	{ ReadThmSensorID,          0,      0,  },
	{ InitThmSensor1,           0,      1,  },
	{ InitThmSensor2,           0,      1,  },
	{ PF_ECPWROK_ON,            0,      0,  },
	{ PF_PCH_PROCHOT_OFF,       0,      0,  },
	//{ PF_VOLMUTE_OFF,         0,      0,  },
#if (IR_SENSOR_SUPPORT)
	{ Init_OST_IR_Sensor,       0,      0,  },
#endif
	{ S3_S0Variable,            0,      0,  },  // always in the end of tabel

};

/*
 *  Do S0 -> S3 power sequnce
 */
const sPowerSEQ  asPowerSEQS0S3[]=
{

	{ 0x0000,                   0,      0,  }, 	/* Dummy step always in the top of tabel */
	{ PF_DNBSWON_OFF,           0,      0,  },
	{ PF_ME_LOCK,               0,      0,  },
	{ PF_PECI_Disable,          0,      0,  },
	{ PF_ECPWROK_OFF,           20,     0,  },
	{ PF_VOLMUTE_ON,            0,      0,  },
	{ PF_VRON_OFF,              10,     0,  },
	{ S3_Usb_Dev_Pwr_Off,       10,     0,  },
	{ PF_MainOffGPIO,           1,      0,  },
	{ PF_MAINON_OFF,            0,      0,  },
	{ PF_PCH_PROCHOT_OFF,       0,      0,  },
	{ S0_Pch_Gpio_PwrOff,       0,      0,  },
	{ S0_S3Variable,            0,      0,  },  /* always in the end of tabel */
};




/*
 * Turn off VCC_PRIM (SLP_SUS) power in enter deep sleep
 */
UINT8 PF_DS5_SLP_SUS_ON_OFF(void)
{
	SLP_SUSON_OFF();
	DPWROK_EC_OFF();
	EN_5V_DDR_OFF();
	Delay1MS(2);
	S5_OFF();
	S05V_OFF();
	DSW_ON_DIS();		// Turn off DSW_ON for CPU
	/* Only for consistancy of function type Change function type from
	 * (void *)(funcPtr)(void) to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * Enter deep sleeping when SLP_SUS become low
 */
UINT8 PF_S5_WAIT_SLP_SUS(void)
{
	if (!Read_SLP_SUS())
	{
		return (1); /* TRUE: Next Power Function */
	}

	return (0);     /* FALSE: Continues Waiting */
}

/*
 * Turn on VCC_PRIM (SLP_SUS) power in exit deep sleep
 */
UINT8 PF_S5_SLP_SUS_ON_ON(void)
{
	SLP_SUSON_ON();
	/* Only for consistancy of function type Change function type from
	 * (void *)(funcPtr)(void) to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * The variable of  DS5
 */
UINT8 DS5_S5Variable(void)
{
	u8System_Pwr_State=SYSTEM_S5;

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
	{
		ShutdownCauseFIFO(SC_SystemDS5Star);    // setup shutdown case
	}

	/* Only for consistancy of function type Change function type from
	 * (void *)(funcPtr)(void) to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * The variable of  DS5
 */
UINT8 S5_DS5Variable(void)
{
	u8System_Pwr_State=SYSTEM_DS5;
	/* Only for consistancy of function type Change function type from
	 * (void *)(funcPtr)(void) to (UINT8 *)(funcPtr)(void)
	 */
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

/*
 *  The OEM variable of Sx -> S0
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
	//STT_Thermistor_exist = TRUE;
	u8APML_Counter = 5;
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
	SET_MASK(u8DEVICE_FLAG1,bios_wwan_led); /* default : Enable WWAN LED Signal */
	u8CPU_TjMax = 0x00;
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
		SetupTouchpadLed();                    	//enable TP wake
		CLEAR_MASK(u8KBTP_MISC2,kb_disable_by_lid);
		CLEAR_MASK(u8KBTP_MISC1,tpd_send_ok);    	//0: already send
	}

	u8S3_Resume_WA1 = 30;  // when ACPI mode after 30sec(1sec*30)
	u8S3_Resume_WA2 = 180; // just check with 30+180sec=210sec.
	u8S3_Resume_WA3 = 6;

	if (u8BIOS_SerrLED == 0)
	{
		u8SYS_ERR_LED = 0;
		u16CPU_Present_Count = 100;
	}

#if 0
	ChkTouchpadVendor();
#endif
	u8KBLed_Timer = 0;
	CLEAR_MASK(u8KBLed_Event,KB_BL_OFF_BY_Timeout);
	CLEAR_MASK(u8KBLed_Event,TP_work_onoff);	// clear kacklit timeout counter!!
#if (IO8013_SUPPORT)
	IO_MCU_RST_OFF();
#endif
#ifdef SUPPORT_RTC_WAKEUP_BY_EC
	BiosRtcWakeInit();
#endif
}

/*
 *  The variable of Sx -> S0
 */
void SX_S0CommVar(void)
{
	u8System_Pwr_State=SYSTEM_S0;
#ifdef WIN11_24H2_WAKE_EVENT

	/*
	 * Keep EC Q-Event when system from M.S and OS will query wake source when
	 * resume.
	 */
	if (!u8SYS_WAKE_SOURCE)
	{
		ResetSCIEvent();
		ResetSMIEvent();
	}

#else
	ResetSCIEvent();
	ResetSMIEvent();
#endif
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
	CLEAR_MASK(u8CPU_Prochot_Cause,Safety_62368);
#endif
}

/*
 * The variable of S5,S4 -> S0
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
#if (PLATFORM_ID == AMD_PLATFORM)
	SET_MASK(u8SYSTEM_FLAG3,bCold_Boot);
#endif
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
#if (HP_25C2_RGB_KB_OOBE_ANIMATION)
			u8LEDSpecialModeForce = FALSE;
#endif
		}
	}

#endif
	u8FourZoneKBBLMode1 = ((Backlight_Green << 4) | (Backlight_Red));	// Default Zone1 = Red, Zone2 = Green
	u8FourZoneKBBLMode2 = ((Backlight_White << 4) | (Backlight_Blue));	// Default Zone3 = Blue, Zone4 = White
	u8FourZoneKBBLTestMode = 0; 										// Default turn off
#ifdef AMD_FW18_WA
	u8APU_FW18_WDT = 32;
#endif
	return 1;
}

/*
 * The variable of S3 -> S0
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
	u8KB_S3_On_Time = 30;
#ifdef WIN11_24H2_WAKE_EVENT

	/*
	 * Add send key when user any key wake on M.S
	 */
	if (IS_MASK_SET(u8SYS_WAKE_SOURCE,kbd_wake))
	{
		simple_code(0x65, MAKE_EVENT);            // undefine key make code
		simple_code(0x65, BREAK_EVENT);           // undefine key break code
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

/*
 * ????
 */
void EnableKeyboard(void)		// [CHECKED] NEED TO CHECK service_scan()
{
	if (SystemIsS0)
	{
		if (u8KB_S3_On_Time != 0x00)
		{
			u8KB_S3_On_Time--;
		}
	}
}

/*
 *  The OEM variable of S0 -> Sx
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
	Fan1FullOff();
	Fan2FullOff();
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
}

/*
 *  The variable of S0 -> Sx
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
	CLEAR_MASK(u8SYS_MISC1, thm_iec_62368);
	CLEAR_MASK(u8CPU_Prochot_Cause,Safety_62368);
#endif
	u8CPU_Prochot_Cause = 0;
	u8GPU_Prochot_Cause = 0;
#ifdef AMD_STT_V20
	apml_clear_param();
#endif
#ifdef AMD_FW18_WA
	/* Disable FW18 Watchdog Timer when system enter S3/S4/S5 */
	u8APU_FW18_WDT = 0;
#endif
}

/*
 *  The variable of S0 -> S5, S5
 */
UINT8 S0_S5Variable(void)
{
	u8System_Pwr_State=SYSTEM_S5;
	/* clear lid open wake S4 debug flag */
	u8LID_WAKE_Debug = 0;
	/* clear OGH write GPU Dx state debug flag */
	CLEAR_MASK(u8GPU_Event,hp_ogh_gpu_dx);

	if (IS_MASK_SET(u8SYS_MODEL, oobe_status) || IS_MASK_SET(u8SYSTEM_FLAG1, oobe_kbled_status))
	{
		/* if keep in OOBE status then clear OOBE flag first!! */
		CLEAR_MASK(u8SYS_MODEL, oobe_status);
		CLEAR_MASK(u8SYSTEM_FLAG1, oobe_kbled_status);
		/* Change backlit stauts to default off mode!! */
#if (HP_GAMING_EXT_MCU_KEYBOARD)

		if (u8SKU_ID == PerKey)
		{
			MCUKB_backlihgtOff();
		}
		else
#endif
		{
			u8KBLed_Status = KBBL_OFF;
			u8KBLed_Status_Last = KBBL_OFF;
			Set_KBLED_PWM();

			/* For OGH get KB brightness status */
			if ((u8SKU_ID == FourZone_RGB) || (u8SKU_ID == OneZone_RGB))
			{
				u8Wmi_Brightness = 0;
				u8Wmi_Brightness_ON_OFF = u8Wmi_Brightness;
				u8Wmi_Brightness_ON_OFF_back= u8Wmi_Brightness;
#if (HP_25C2_RGB_KB_OOBE_ANIMATION)
				u8LEDSpecialModeForce = TRUE;
#endif
			}
		}
	}

#ifdef HP_CONNECTEDSTANDBY
	CLEAR_MASK(u8KBLed_Event,CS_Leave_LED);
#endif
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
	u8Thmister_Hot_Time = 0;
	u8SYS_WAKE_SOURCE=0;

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
	TP_DISABLE_ON();                        // Disable T/P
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
	HpOghClearDplxSetting();
	GpuClearDplxSetting();
#if (PD_MUX_ERROR_HANDLING)
	// Do MUX error handle each time of S4/S5.
	Reset_Mux_Error_Handle_Flags();
#endif /* PD_MUX_ERROR_HANDLING */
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

	// For sync BIOS SKU_ID with save value in EC eflash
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
#if (UCSI_SUPPORT)
	UcsiInit(UCSI_Data);
#endif
	/* Only for consistancy of function type Change function type from
	 * (void *)(funcPtr)(void) to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * The variable of S0 -> S3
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
	/* Only for consistancy of function type Change function type from
	 * (void *)(funcPtr)(void) to (UINT8 *)(funcPtr)(void)
	 */
	return 1;
}

/*
 * Start S3 -> S0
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

/*
 * Start S5,S4 -> S0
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
/*
 * The function of checking slp s3 (SUSB)
 */
void CheckSLP_S3(void)
{
	CLEAR_MASK(u8PowerSeq_Flag,slps3_on);

	if (Read_SUSB())
	{
		SET_MASK(u8PowerSeq_Flag,slps3_on);
	}
}

/*
 * The function of checking slp s5 (SUSC)
 */
void CheckSLP_S5(void)
{
	CLEAR_MASK(u8PowerSeq_Flag,slps5_on);

	if (Read_SUSC())
	{
		SET_MASK(u8PowerSeq_Flag,slps5_on);
	}
}

/*
 * The function do sleep state change after get stable SLP_S3# and SLP_S5# state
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
#if 0
			ITE_DBG00 = 0xAA;

			while (ITE_DBG00);

#endif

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
 * Monitor PCH Sleeping Status (SLP_S3#, SLP_S4#, and SLP_S5#) to control
 * system state.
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


/*
 * System enter suspend to RAM (S3)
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

/*
 * System enter suspend to Disk (S4) or shutdown (S5) that decide by O.S
 * and clear wakeup flag.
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

/*
 * System enter suspend to Disk (S4) or shutdown (S5) that decide by O.S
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

/*
 * System enter suspend to Disk (S4) or shutdown (S5) that decide by O.S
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

/*
 * System enter suspend to Disk (S4) or shutdown (S5) that decide by O.S
 * with timeout retry.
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
/*
 * check Enter Deep Sleep mode
 *      Timer base : 500 ms
 * Return : 1 -> Enter Deep Sleep
 *        : 0 -> Nomral
 */
UINT8 CheckEnterDeepSleep(void)
{
	UINT8 result;
	result = 0x00;

	if (u8BSHP_WaitFinish != 0x00)
	{
		return (0);
	}

	if ((u16Dealy_Prime_Off != 0x00) || (SystemNotS5))
	{
		return (0);
	}

#ifdef SUPPORT_RTC_WAKEUP_BY_EC

	if (IS_MASK_SET(u8BIOS_Rtc_Ctrl,RTC_Auto_Power_On))
	{
		result = 0x01;
	}

#endif

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in) != Read_ACIN())	/* Check ACIN delay is completed. */
	{
		result = 0x01;
	}

	if (IS_MASK_SET(u8Barrel_Status3, Adp_PowerSource) != Read_Barrel_In())	/* Check Adp_in delay is completed. */
	{
		result = 0x01;
	}

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in)
			&& Read_ACIN()
			&& IS_MASK_SET(u8BAT1_CHARGE_STATUS, bat_incharge))	/* AC present */
	{
		result = 0x01;
	}

	if (IS_MASK_SET(u8MCPP_WA, autopoweron_in_s5))
	{
		result = 0x01;
	}

	if (!(SystemIsS3 || SystemIsS4 || SystemIsS5 || SystemIsDS5))
	{
		result = 0x01;
	}

#if (TYPEC_PD_SUPPORT)

	if (Is_Pd_Int_Active())
	{
		result = 0x01;
	}

	if (Is_Pd_Processing(PD_PortAll))
	{
		result = 0x01;
	}

	if (u8PD_SrvDone_Time != 0)
	{
		result = 0x01;
	}

#endif
#if ((Support_PD_Type&TI_PD) && (Support_PD_Charger))	// NEED TO CHECK 0607

	if (IS_MASK_SET(asPDDataS[PD_Port1].Status3,PdPortEnable) != IS_MASK_SET(asPDDataS[PD_Port1].Status3,PdPowerEnable))
	{ resault = 0x01; }

#if (PD_PortAll>1)

	if (IS_MASK_SET(asPDDataS[PD_Port2].Status3,PdPortEnable) != IS_MASK_SET(asPDDataS[PD_Port2].Status3,PdPowerEnable))
	{ resault = 0x01; }

#endif
#endif

	if (IS_MASK_SET(u8EVT_Status1, Wait_PSW_Off))	/* power switch pressed */
	{
		result = 0x01;
	}

	if (u8BAT_LOW_LED_Time != 0x00)					/* Battery Low LED */
	{
		result = 0x01;
	}

	if (IS_MASK_SET(u8BAT1_MISC3, bat1_otp))
	{
		result = 0x01;
	}

	if (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_CLEAR(u8BAT1_MISC3, bat1_valid))
	{
		result = 0x01;
	}

	if (IS_MASK_SET(u8BIOS_OPTION_MODE, bios_recovery_mode) || (u8CRISIS_KEY_STATUS != 0))
	{
		result = 0x01;
	}

	if (IS_MASK_SET(u8EC_PSW, ec_automation))
	{
		result = 0x01;
	}

	if ((u8BAT1_SHIP_MODE_STEP) || (u8BAT1_STORAGE_MODE_STEP))
	{
		result = 0x01;
	}

#if (I2C_TRANSFER_TUNNEL_SUPPORT)

	if (IS_MASK_SET(u8SYSTEM_STATUS, TBTUpdate))
	{
		/*
		 * To avoid EC enter sleep when need update TBT
		 */
		result = 0x01;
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
	}

	if (IS_MASK_SET(u8STORAGE_MISC, ModeByBatS3Enter)
			|| IS_MASK_SET(u8STORAGE_MISC, ModeByBatS0)
			|| IS_MASK_SET(u8STORAGE_MISC, ModeByBatS3))
	{
		result = 0x01;
	}

	if (u8Check_Resume_Ren3 != 0)
	{
		result = 0x01;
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
		return (1);
		break;

	case 1:
		u8Delay_Slp_Time = 0x00;
		/* AC mode in DeepSleep, wake up system every 120 second */
#if (EXT3_WAKE_SUPPORT)
		DeepSleepMode = 0;
#endif
		return (0);
		break;

	case 2:
		return (0);
		break;
	}

	return (0);	/* For new keil c compiler */
}
#endif


/*
 * System state : DS5 -> S5
 */
void Oem_TriggerDS5S5(void)
{
	if (SystemNotDS5)
	{
		return;
	}

	SetPowerSeqStep(SYSTEM_DS5_S5);
}

/*
 * system state : S5 -> DS5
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
/*
 * EC Enter Deep Sleep mode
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
#ifdef SUPPORT_RTC_WAKEUP_BY_EC

	if ((SystemIsS5 || SystemIsDS5)
			&& (! IS_MASK_SET(u8EC_PSW, ec_lan_wake)
				&&(! IS_MASK_SET(u8EC_PSW, ec_bt_wake))
				&&(! IS_MASK_SET(u8EC_PSW, ec_intel_debug)))
	   )
#elif (HP_T WO_RTC_TIMER)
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

#ifdef SUPPORT_RTC_WAKEUP_BY_EC
	else if (IS_MASK_SET(u8EC_PSW, ec_lan_wake)
			 || IS_MASK_SET(u8EC_PSW, ec_bt_wake)
			 || IS_MASK_SET(u8EC_PSW, ec_intel_debug))
#else
	else if (IS_MASK_SET(u8EC_PSW,ec_lan_wake)
			 || IS_MASK_SET(u8EC_PSW,ec_rtc_wake)
#if (HP_TWO_RTC_TIMER)
			 || (IS_MASK_SET(u8EC_PSW,ec_rtc_wake_in_ac)
				 && IS_MASK_SET(u8POWER_FLAG1,adapter_in))
#endif
			 || IS_MASK_SET(u8EC_PSW,ec_bt_wake)
			 || IS_MASK_SET(u8EC_PSW,ec_intel_debug))
#endif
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
#if (HP_AMD_FAN_POLICY_25C1)

		if (u8HOST_CS_FLAG)
		{
			/*
			 * The EC enter deep sleep mode time interval is 60 sec in M.S
			 * to sync with intel project
			 */
			u32_wake_time = 60 * 32;
		}

#endif
		{
			u32_wake_time = 120 * 32;
		}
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
	DisableACINWakeEvent();
	DisableADPINWakeEvent();
	DisableLidWakeEvent();
	DisableBatteryWakeEvent();
	Disable_HostAccess_Wake();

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

/*
 * The function is detecting HWPG status to report PCH system power good
 * (SYS_PWROK) ready to boot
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

/*
 * The function is detecting IMVP_PWRGD to report PCH power good (PCH_PWR_OK)
 * to next power step
 */
void Monitor_IMVP_PWRGD(void)
{
}
#ifdef HP_FPS_SUPPORT
void Monitor_FPR_OS_State(void)
{
	if (u8FPS_OSstate_Debounce)
	{
		u8FPS_OSstate_Debounce--;

		if (!u8FPS_OSstate_Debounce)
		{
			//MAINON_ON();	// Aka FPR_OS_STATE
			FPR_OS_STATE_ON();
		}
	}
}
#endif
/*
 * EC auto power on function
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

/*
 * Power on when AC detected in 6U SKU for AC auto power-on function
 */
void CheckACINPowerOn(void)
{
	if ((SystemIsS4 || SystemIsS5 || SystemIsDS5)
			&& IS_MASK_CLEAR(u8EVENT_STATUS,evt_lid)
			&& ((u8BAT1_RSOC > u8BAT_S3WAKE_CAP)
				&& IS_MASK_SET(u8BAT1_MISC3,bat1_valid))
			&& (!CheckSystemAdpTooSmall_PWR_ON())
			//		&& IS_MASK_SET(u8SYS_MISC5,acin_auto_poweron)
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

/*
 * If system is S0 and LCPRST is asserted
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
	CLEAR_MASK(u8KBTP_MISC1,tpd_send_ok);

	if (u8BIOS_SerrLED == 0)
	{
		u8SYS_ERR_LED = 0;
		u16CPU_Present_Count = 100;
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
#if (HP_GAMING_EXT_MCU_KEYBOARD)

			if (u8SKU_ID == PerKey)
			{
				MCUKB_backlihgtOff();
			}
			else
#endif
			{
				u8KBLed_Status = KBBL_OFF;
				u8KBLed_Status_Last = KBBL_OFF;
				Set_KBLED_PWM();

				/* For OGH get KB brightness status */
				if ((u8SKU_ID == FourZone_RGB) || (u8SKU_ID == OneZone_RGB))
				{
					u8Wmi_Brightness = 0;
					u8Wmi_Brightness_ON_OFF = u8Wmi_Brightness;
					u8Wmi_Brightness_ON_OFF_back= u8Wmi_Brightness;
#if (HP_25C2_RGB_KB_OOBE_ANIMATION)
					u8LEDSpecialModeForce = TRUE;
#endif
				}
			}
		}
		else
		{
			u8KBLed_Timer = 0;
			CLEAR_MASK(u8KBLed_Event, KB_BL_OFF_BY_Timeout);
			CLEAR_MASK(u8KBLed_Event, TP_work_onoff);	// clear kacklit timeout counter!!
			//Restore_2C18_KBLED_Status();
		}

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
	HpOghClearDplxSetting();
	GpuClearDplxSetting();
#if (HP_GAMING_MODEL)
	HpOghInit();
#endif
#if (PLATFORM_ID == AMD_PLATFORM)
	AmdSetSystemPowerState(PState_Reboot);
#endif
#ifdef UART_DEBUG
	TxMsg_LpcReset();
#endif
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
#if (HP_25C2_RGB_KB_OOBE_ANIMATION)
				u8LEDSpecialModeForce = FALSE;
#endif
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

/*
 * Handle System Power Control
 * Called by service_1mS -> Timer1msEvent -> Hook_Timer1msEvent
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
/*
 * The function use detecting EC chip reset source for debug and store
 * EC shutdown code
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

/*
 * To assert S.B. power button 300ms
 */
void PulseSBPowerButton(UINT8 reboot_time)
{
	DNBSWON_ON();
	u8PwrBtn_Rel_Time = reboot_time;   // decrease timer base is 10ms total time 300ms
}

/*
 * The function of releasing S.B. power button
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

/*
 * Turn off PCH power when system in S5 and EC enter deep sleep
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
/*
 * The Debug function of waking up from S3.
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
/*
 * The Debug function of waking up from S4 or S5.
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

/*
 * The debug function of EC Q-event
 */
#if (EC_QEVENT_DEBUG)
void QEventDebugFunc(void)		// [CHECKED]
{
	if (u8QEvent_Debug != 0x00)
	{
		ECQEvent(u8QEvent_Debug, SCIMODE_NORMAL);
		u8QEvent_Debug = 0x00;
	}
}
#endif

/*
 *
 */
void SetDelayDoPowerSeqTime(WORD time)
{
	u16Delay_Sys_State = time;
}

/*
 * (workaroound)
 * Notify event after S3 resume, to recovery resume issue.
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

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
void CheckTurnOffS5_ON(void)    // Time base is 1ms
{
	if (u16Dealy_Prime_Off != 0x00)
	{
		if (--u16Dealy_Prime_Off == 0x00)
		{
			if (IS_MASK_SET(u8EC_PSW, ec_lan_wake)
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

/*
 * Generate PCI SERR (System Error) to system and O.S will enter BSOD
 * System Error (SERR#) - report address parity errors, data parity error
 * during a special cycle and other non-parity major issue.
 */
void PulsePCI_SERR(void)
{
	PCI_SERR_Ctrl() = OUTPUT;
	PCI_SERR_ON();
	DelayXms(10);
	PCI_SERR_OFF();
	PCI_SERR_Ctrl() = INPUT;
}

// into hibernation first before Thermistor shutdown
#if (THERMISTER_S4_SUPPORT)
/*
 * Thermistor (NTC) thermal protect method CPU PROCHOT, enter hibernation and
 * shutdown
 *
 * The protect condition : setting by project power
 * 	1. CPU Temp (NTC) >= u8Thm_Lid_Prochot_On and Lid close : CPU PROCHOT Enable
 * 	2. CPU Temp (NTC) <= u8Thm_Lid_Prochot_Off and Lid close : CPU PROCHOT Disable
 */
void ThermistorHibernation(void)		// [CHECKED]
{
#if 1

	if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE, thermal_factory_mode)
			//		&& (Check_HDMI_IN() == 0)
	   )
	{
		if (IS_MASK_SET(u8EVENT_STATUS,evt_lid))
		{
			if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
			{
				u8Thm_Lid_Shutdown_Temp = Local_Hot_wLID;   // 80C, LID close mode.
			}
			else
			{
				u8Thm_Lid_Shutdown_Temp = Local_Hot_wLID_DC;   // 80C, LID close mode.
			}
		}
		else
		{
			u8Thm_Lid_Shutdown_Temp = Local_HOT_C;      // 85C, LID open to clamshell mode
		}

		if (u8Thm_Lid_Shutdown_Temp != 0)
		{
			if (u8THERMISTOR1_TEMP >= u8Thm_Lid_Shutdown_Temp)
			{
				u16Thm_Lid_Shutdown_Cnt++;

				if (((u16Thm_Lid_Shutdown_Cnt >= 10) && IS_MASK_CLEAR(u8EVENT_STATUS, evt_lid))  //Debounce time = 1s *10 = 10 seconds
						|| ((u16Thm_Lid_Shutdown_Cnt >= 3) && IS_MASK_SET(u8EVENT_STATUS, evt_lid)))
				{
					SET_MASK(u8SYS_MISC1, local_hot_to_s4);
					u8CPU_TEMP = u8CPU_TjMax;                  // Set CPU temperature to Tj_max to notify system into S4
					u16Thm_Lid_Shutdown_Cnt=0;

					if (IS_MASK_CLEAR(u8EVENT_STATUS, evt_lid))
					{
						RamDebug(0xF2);
						//Thrm_CPU_OT_Shdn_ID = 0x03;

						if (IS_MASK_CLEAR(u8HPSysFlag, SysOVPTYP2))
						{
							SET_MASK(u8HPSysFlag, SysOVPTYP2);
							ECQEvent(Q_THERMISTOR_OVT_LIDO, SCIMODE_NORMAL);
						}

						ShutdownCauseFIFO(S4_BOARD_HOT_TO_S4);
					}
					else
					{
						RamDebug(0xF5);
						//Thrm_CPU_OT_Shdn_ID = 0x05;

						if (IS_MASK_CLEAR(u8HPSysFlag, SysOVPTYP3))
						{
							SET_MASK(u8HPSysFlag, SysOVPTYP3);
							ECQEvent(Q_THERMISTOR_OVT_LIDC, SCIMODE_NORMAL);
						}

						ShutdownCauseFIFO(S4_BOARD_HOT_TO_S4_LID);
					}
				}
			}
			else
			{
				//CLEAR_MASK(SYS_MISC1, Local2Hot);
				u16Thm_Lid_Shutdown_Cnt=0;
			}
		}

#if (PROJECT_PLATFORM == ENVY_PTL_UMA)

		if (u8THERMISTOR1_TEMP >= (u8Thm_Shutdown_Temp))
		{
			u8Thm_Shutdown_Cnt++;

			if (u8Thm_Shutdown_Cnt >= u16Thm_Lid_Shutdown_Time)                    //Debounce time =1s *10 = 10 seconds
			{
				Oem_DoTriggerS0S5(SC_ThermistorHOT, TurnOffRVCC);		/* EC shutdown system */
				u8Thm_Shutdown_Cnt = 0;
			}
		}
		else
		{
			u8Thm_Shutdown_Cnt = 0;
		}

#endif
	}
	else
	{
		if (u8THERMISTOR1_TEMP >= (u8Thm_Lid_Shutdown_Temp+20))
		{
			u16Thm_Lid_Shutdown_Cnt++;

			if (u16Thm_Lid_Shutdown_Cnt >= 10)                    //Debounce time =1s *10 = 10 seconds
			{
				SET_MASK(u8SYS_MISC1, local_hot_to_s4);
				u8CPU_TEMP = u8CPU_TjMax;                 // Set CPU temperature to Tj_max to notify system into S4 in BIOSThrmFAMode mode.
				u16Thm_Lid_Shutdown_Cnt=0;
				RamDebug(0xF3);
				//Thrm_CPU_OT_Shdn_ID = 0x04;
				ShutdownCauseFIFO(S4_BOARD_HOT_TO_S4_FA);
			}
		}
		else
		{
			//CLEAR_MASK(SYS_MISC1, Local2Hot);
			u16Thm_Lid_Shutdown_Cnt=0;
		}
	}

#else

	if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE, thermal_factory_mode)
			&& IS_MASK_SET(u8EVENT_STATUS, evt_lid)
			&& (Check_HDMI_IN() == 0)
	   )
	{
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
		CLEAR_MASK(u8CPU_Prochot_Cause, Thermistor_On);
		u16Thm_Lid_Shutdown_Cnt = 0;
	}

	if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE, thermal_factory_mode))
	{
		if (u8THERMISTOR1_TEMP >= u8Local_Hot_Temp)
		{
			u8Thmister_Hot_Cnt++;

			if (u8Thmister_Hot_Cnt >= u8Thmister_Hot_Time)		/* Debounce time = 1s * 20 = 20 seconds */
			{
				SET_MASK(u8SYS_MISC1, local_hot_to_s4);
				u8CPU_TEMP = u8CPU_TjMax;						/* Set CPU temperature to Tj_max to notify system into S4 */
				u8Thmister_Hot_Cnt = 0;
			}
		}
		else
		{
			u8Thmister_Hot_Cnt = 0;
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
			}

#endif
		}
		else
		{
			u8Thmister_Hot_Cnt = 0;
		}
	}

#endif
}
#endif //(THERMISTER_S4_SUPPORT)


#if (IEC62368_SUPPORT)
#if (IEC62368_S4_SUPPORT)
void Thermistor62368Protection_Enter_S4(void)
{
	if (u8System_Pwr_State == SYSTEM_S0)
	{
		if (u8FAN_FLAG,fan_msg_90b)
		{
			if (u8StillFan_ErrorCount < StillFanErrorCNT_MAX)
			{
				u8StillFan_ErrorCount++;
			}
		}
		else
		{
			u8StillFan_ErrorCount = 0;
		}

		if ((u8THERMISTOR2_TEMP >= 63) && (u8StillFan_ErrorCount >= StillFanErrorCNT_MAX))
		{
			u8OCP_Thm_Abnormal_Time++;

			if (u8OCP_Thm_Abnormal_Time >= 5)
			{
				u8CPU_TEMP = u8CPU_TjMax;                // Set CPU temperature to Tj_max to notify system into S4
				SET_MASK(u8RTM_EVENT,cpu_hot_to_s4);
				ShutdownCauseFIFO(S4_IEC_62368_HOT_TO_S4);
			}
		}
		else
		{
			u8OCP_Thm_Abnormal_Time = 0;
		}
	}
}
#endif

/*
 * When meet protect condition, turn on CPU PROCHOT function
 *
 * The protect condition : setting by project power
 * 	1. CPU Temp (NTC) >= 64 and Battery Capacity < 20% and
 *     u16Other_Watt (w/o CPU) > 20W (uint 10mW)
 *
 * The unprotect condition : setting by project power
 * 	2. CPU Temp (NTC) < 60 and u16Other_Watt (w/o CPU) < 20W (uint 10mW)
 */
void Thermistor62368Protection(void)		// BY PROJECT
{
	if (GetIec62368ValidProject())
	{
		return;
	}

	if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE,thermal_factory_mode))
	{
		// 62368 for 28W CPU
		if ((u8THERMISTOR2_TEMP > 63) && (u16Other_Watt > 2500) && (u8BAT1_RSOC < 12))
		{
			u8OCP_Thm_On_Time++;

			if (u8OCP_Thm_On_Time >= 5)
			{
				SET_MASK(u8SYS_MISC6,thm_iec_62368);
				SET_MASK(u8CPU_Prochot_Cause,Safety_62368);
			}
		}
		else
		{
			u8OCP_Thm_On_Time = 0;
		}

		if ((u8THERMISTOR2_TEMP < 60) && (u16Other_Watt < 2500) && (u8BAT1_RSOC > 12))
		{
			u8OCP_Thm_Off_Time++;

			if (u8OCP_Thm_Off_Time >= 5)
			{
				CLEAR_MASK(u8SYS_MISC6,thm_iec_62368);
				CLEAR_MASK(u8CPU_Prochot_Cause,Safety_62368);
			}
		}
		else
		{
			u8OCP_Thm_Off_Time = 0;
		}

		/*	// Chris check
			if (u8CPU_ID == 0x02)
			{
				// 62368 for 28W CPU
				if ((u8THERMISTOR2_TEMP > 64) && (u16Other_Watt > 2000) && (u8BAT1_RSOC <= 20))
				{
					u8OCP_Thm_On_Time++;

					if (u8OCP_Thm_On_Time >=8)
					{
						SET_MASK(u8SYS_MISC6,thm_iec_62368);
					}
				}
				else
				{
					u8OCP_Thm_On_Time = 0;
				}

				if ((u8THERMISTOR2_TEMP < 60) && (u16Other_Watt < 2000))
				{
					u8OCP_Thm_Off_Time++;

					if (u8OCP_Thm_Off_Time >=8)
					{
						CLEAR_MASK(u8SYS_MISC6,thm_iec_62368);
					}
				}
				else
				{
					u8OCP_Thm_Off_Time = 0;
				}
			}
		*/
#if (IEC62368_S4_SUPPORT)
		//else
		{
			// 62368 for 15W CPU w/ GPU SKU
			//if (u8GPU_ID == NV_GN18)
			{
				Thermistor62368Protection_Enter_S4();
			}
		}
#endif
	}
}
#endif

#if (EC_USB_CHARGER)
/*
 * USB charging mode control routine.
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

void OEM_MonitorUSBPS(void)
{
	if (SystemIsS3 || SystemIsS4 || SystemIsS5 || SystemIsDS5)
	{
		if (SystemIsS3)
		{
			/* If OS enter S3 */
			S55V_ON();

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
		}
		else
		{
			/* If OS enter S4/S5 */
			if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
			{
				/* AC Mode */
				if (IS_MASK_SET(u8SYS_MODEL, usb_charge_en))
				{
#if 0

					if (!Read_S55V())
					{
						S55V_ON();
						DelayXms(5);
					}

#endif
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
#if 0

						if (!Read_S55V())
						{
							S55V_ON();
							DelayXms(5);
						}

#endif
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





void UnexpectedShutdown_wD(void)		// [CHECKED]
{
	if (SystemIsS5)
	{
		if (IS_MASK_SET(u8MCPP_WA, autopoweron_in_s5))
		{
			u8Reboot_WDT_Time++;

			if (u8Reboot_WDT_Time >= u8Reboot_WDT_Timeout_Time)
			{
				u8Reboot_WDT_Time = 0;
				Oem_TriggerS5S0();
			}
		}
	}
	else
	{
		u8Reboot_WDT_Time = 0;
	}
}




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


void Hook_E5_DisablePowerButton(void)
{
	switch (u8BIOS_CMD)
	{
	case 0x5E :
		/* for BIOS flash process need turn on Fan to avoid thermal shutdown!! */
		SET_MASK(u8BIOS_OPTION_MODE,(bios_fan_fullon+thermal_factory_mode));
		DNBSWON_OFF();
		/* initialize counter, Counter size: Word */
		u16PSW_Timer = T_PSWOFF;
		break;

	case 0x00 :
		CLEAR_MASK(u8BIOS_OPTION_MODE,(bios_fan_fullon+thermal_factory_mode));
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

/*
 * Save the wakeup reason array to debug
 */
void WakeUpReasonFIFO(UINT8 WakeID)
{
	int i;

	for (i=15; i>0; i--)
	{
		WakeUpReason_Array[i] = WakeUpReason_Array[i-1];	// OEMRAM17+0xC0
	}

	WakeUpReason_Array[0] = WakeID;
}

/*-----------------------------------------------------------------------------
 * @endcode  End of OEM_POWER.C
 */
