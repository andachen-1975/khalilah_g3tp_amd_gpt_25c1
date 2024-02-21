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
void UartMsgLpcRst(void)
{
	if (IS_MASK_SET(u8Uart_Msg_Status,Msg_Sts_Seq))
	{
		my_print2(0,"SYS_RST\n\r ");
	}
}

/*
 * UART Debug : Sx to S5
 * The common power path to enter sleep #5 (shutdown)
 */
void UartMsgEnterSxtoS5()
{
	if (IS_MASK_SET(u8Uart_Msg_Status,Msg_Sts_Seq))
	{
		my_print2(0,"Sx_S5\n\r ");
	}
}

/*
 * UART Debug : S0 to S3
 * The power path of S0 to S3
 */
void UartMsgEnterS0toS3()
{
	if (IS_MASK_SET(u8Uart_Msg_Status,Msg_Sts_Seq))
	{
		my_print2(0,"S0_S3\n\r ");
	}
}

/*
 * UART Debug : S5 to S0
 * The power path of S5 to S0
 */
void UartMsgEnterS5toS0()
{
	if (IS_MASK_SET(u8Uart_Msg_Status,Msg_Sts_Seq))
	{
		my_print2(0,"S5_S0\n\r ");
	}
}

/*
 * UART Debug : S3 to S0
 * The power path of S3 to S0
 */
void UartMsgEnterS3toS0()
{
	if (IS_MASK_SET(u8Uart_Msg_Status,Msg_Sts_Seq))
	{
		my_print2(0,"S3_S0\n\r ");
	}
}

/*
 * UART Debug : The step of power sequence
 */
void UartMsgPwrSeqStep(UINT8 step)
{
	if (IS_MASK_SET(u8Uart_Msg_Status,Msg_Sts_Seq))
	{
		my_print2(0,"P%d \n\r ",(unsigned int)step);
	}
}

/*
 * UART Debug : The power sequence state change
 */
void UartMsgPwrStateChg()
{
	if (IS_MASK_SET(u8Uart_Msg_Status,Msg_Sts_Seq))
	{
		my_print2(0,"PwrStateChg 0x%2x \n\r ",u8System_Pwr_State);
	}
}

/*
 * UART Debug : The EC enter sleep mode
 */
void UartMsgEnterSleep()
{
	if (IS_MASK_SET(u8Uart_Msg_Status,Msg_Sts_EC))
	{
		my_print2(0,"In_Slp\n\r ");
	}
}

#endif

/*
 * Common sub routine for power sequence function
 */

/*
 * setup power sequence state and cleae power sequence variables
 */
void SetPowerSeqStep(UINT8 u8pwr_step)
{
	RamDebug(0xAA);
	RamDebug(u8pwr_step);
	u8System_Pwr_State=u8pwr_step;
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
#if HP_PLN_SUPPORT
	NVMe_SSD_PLN_Mode(pln_Mode_main_on);
#endif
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
	if (uPower_Flag1.bit.F_AC_Power_In)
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
	return 1;
}

/*
 * Setting GPIO before PCH resume from Sleep
 */
UINT8 S0_Pch_Gpio_PwrOff(void)
{
	Hook_A20OFF();
	Hook_KBRSTON();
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
		uPowerSeq_Flag.bit.F_slps3_on=1;
		u16RTC_Reset_Time = 0;
		return (1);
	}
	else
	{
		uPowerSeq_Flag.bit.F_slps3_on=0;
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
		uPowerSeq_Flag.bit.F_slps5_on=1;
		return (1);
	}
	else
	{
		uPowerSeq_Flag.bit.F_slps5_on=0;
	}

	return (0);
}

/*
 * Turn on periphernal device power. this power only work in S0
 */
UINT8 PF_MAINON_ON(void)
{
	MAINON_ON();

    /* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
     */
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
	USBPW_ON_HI();
	USB_CTRL2_HI();

#if (EC_USBD_DYNAMIC_CHARGE)
	TYPEA_SEL_LO(); // ILIM_SEL as High
#endif

#if (CC_LOGIC_SUPPORT)
	EC_TYPEC_CHG_ON();
	EC_TYPEC_CHG_HI_ON();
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
	if (uEC_Power_State_Wake.bit.F_EC_LanWU)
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
	if (Read_SUSC())            // if OS enter S3
	{
		if (uPower_Flag1.bit.F_adapter_in)
		{
#if (EC_USB_CHARGER)
			OEM_USBPS_CONTROL(USBMode_DCPWAKE);
#else
			// Non-USB charge function!!
			USBPW_ON_HI();
#if (EC_USBD_DYNAMIC_CHARGE)
			TYPEA_SEL_LO(); // ILIM_SEL as High
#endif
#if (CC_LOGIC_SUPPORT)
			EC_TYPEC_CHG_ON();
			EC_TYPEC_CHG_HI_ON();
#endif
#endif
		}
		else
		{
#if (EC_USB_CHARGER)
			/* DC Mode */
			//USBPW_ON_HI();            // legacy USB port
			if (uSYS_Model.bit.USBCharge_En)
			{
				OEM_USBPS_CONTROL(USBMode_DCPAUTO);
			}
			else
			{
				OEM_USBPS_CONTROL(USBMode_OFF);
			}

#else
			/* Non-USB charge function!! */
			USBPW_ON_LO();
			USB_CTRL2_LO();
#if (EC_USBD_DYNAMIC_CHARGE)
			TYPEA_SEL_LO();// ILIM_SEL as High
#endif
#if (CC_LOGIC_SUPPORT)
			EC_TYPEC_CHG_OFF();
			EC_TYPEC_CHG_HI_OFF();
#endif
#endif
		}
	}
	else                        // OS enter S4/S5
	{
#if (!EC_USB_CHARGER)
		// Non-USB charge function!!
		USBPW_ON_LO();            // legacy USB port
		USB_CTRL2_LO();
#if (EC_USBD_DYNAMIC_CHARGE)
		TYPEA_SEL_LO();// ILIM_SEL as High
#endif
#if (CC_LOGIC_SUPPORT)
		EC_TYPEC_CHG_OFF();
		EC_TYPEC_CHG_HI_OFF();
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
#if HP_PLN_SUPPORT
	NVMe_SSD_PLN_Mode(pln_Mode_main_off);
#endif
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
	LTE_POWER_OFF();
#if ((PROJECT_PLATFORM == OPP_ADLN) || (PROJECT_PLATFORM == OPP_JSL))
	MUTE_LED_CNTL_EC_OFF();		// 20220906 Add "MUTE_LED_CNTL_EC" control as HW requested (Reserved)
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
 * Intel ME in production mode to update ME FW
 */
UINT8 PF_GPIO33_ON(void)
{
	GPIO33_PinType=INPUT;   // Enable ME function

    /* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
     */
    return 1;
}

UINT8 PF_TopSwap_OFF(void)
{
	TopSwap_OFF();

    /* Only for consistancy of function type.
	 * Change function type from (void *)(funcPtr)(void)
	 * to (UINT8 *)(funcPtr)(void)
     */
    return 1;
}

void PF_GPIO33_OFF(void)
{
	GPIO33_OFF();           // Disable ME function
	GPIO33_PinType=OUTPUT;
}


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
 * Power Sequence from pG3 to S5
 */
UINT8 G3_Pch_Rsmrst_On(void)
{
	if (IS_MASK_CLEAR(u8EVT_Status1,EC_SW_Mirror))
	{
		RSMRST_ON();
	}

	return 1;
}

/*
 * Turn off pch power to chip RTC reset
 */
UINT8 G3_Pch_Power_Off(void)
{
	if (IS_MASK_CLEAR(u8EVT_Status1,EC_SW_Mirror))
	{
		SLP_SUS_ON_OFF();
		MRESET_ON();

#if (DEEP_S3_SUPPORT)
		SLP_SUS_ON_OFF();
		MRESET_OFF();
#endif

		DPWROK_EC_OFF();
		BAT_LOW_LOW();
		S5_OFF();

#if (TYPEC_PD_SUPPORT)
		if (System_Pd_type == NONE_PD)
#endif
		{
#if (!EC_USB_CHARGER)
			S55V_OFF();			/* Turn off 5VS5 power rail */
#endif
		}

		DSW_ON_DIS();           /* Turn off DSW_ON for CPU */
		uPowerSeq_Flag.bit.F_PCH_Power_On=0;
		ACPRESENT_OFF();
		PF_DNBSWON_ON();
	}
	return 1;
}

UINT8 G3_Espi_Reset_On(void)
{
//#if (ESPI_INTERFACE_SUPPORT)
//	if (IS_MASK_CLEAR(u8EVT_Status1,EC_SW_Mirror))
//	{
//		RSTS &= 0x3F;
//	}
//#endif
	return 1;
}


UINT8 G3_Espi_Reset_Complete(void)
{
#if (ESPI_INTERFACE_SUPPORT)
	if (IS_MASK_CLEAR(u8EVT_Status1,EC_SW_Mirror))
	{
		RSTS &= 0x3F;
		WNCKR = 0x00;               // Delay 15.26 us
		WNCKR = 0x00;               // Delay 15.26 us
		RSTS |= 0x44;
		SET_MASK(ESGCTRL2,ESPIIPG);
	}
#endif
	return 1;
}

UINT8 G3_Rtc_Reset_On(void)
{
	RTC_Reset_ON();
	return 1;
}

UINT8 G3_Rtc_Reset_Off(void)
{
	RTC_Reset_OFF();
	return 1;
}

UINT8 G3_Rtc_Reset_Complete(void)
{
	if(BRAM[56]==0x55)
	{
		BRAM[56]=0;
	}
	else
	{
#if (HP_TWO_STEPS_RESET_TIMER)
		if (((u8CrisisKey_Status&0x84)==0x84) || uHP_2nd_Reset_Time_Flag.bit.SECOND_RESET_TIMER_SET)
#else
		if ((u8CrisisKey_Status&0x84)==0x84)
#endif
		{
			u8CrisisKey_Status &= 0x7B;
			uBios_Option_Mode.bit.F_Win_V_BIOS=1;
			/* hot key to disable top swap feaute !! */

#if (EC_ROM_LOG_SUPPORT)
			Oem_ReadECRomLog();
			SPIBuffer[ECLOG_TOPSWAP_FLG] = 0;
			Oem_SaveECRomLog();
#endif
			uPower_Flag3.bit.F_TOPSWAP_Flg=0;

#if (HP_TWO_STEPS_RESET_TIMER)
			if (uHP_2nd_Reset_Time_Flag.bit.SECOND_RESET_TIMER_SET)
			{
				/* Indicator for which condition it triggered */
				PWRSEQ_RamDebug(0xA5);
			}
			uHP_2nd_Reset_Time_Flag.bit.SECOND_RESET_TIMER_SET = 0;
#endif

		}
	}
	SetPowerSeqStep(SYSTEM_S5_S0);
	return 1;
}

/*
 * Power Sequence from S5 to S0
 */
/*
 * Setup PCH GPIOs before PCH power turn on
 */
UINT8 S5_Pch_Gpio_PwrSw(void)
{
	/*
	 * Fixed ME status incorrect!
	 */
	PF_DNBSWON_OFF();
	if (!uPowerSeq_Flag.bit.F_PCH_Power_On)
	{
#if (ESPI_INTERFACE_SUPPORT)
		CLEAR_MASK(ESGCTRL2,ESPIIPG);
#endif
		/*
		 * Turn off USB port power plan!!
		 */
		USBPW_ON_LO();
		PWRSEQ_RamDebug(0x10);
	}
	return 1;
}

/*
 * setup PCH resset pins before pch power on
 */
UINT8 S5_Pch_Chip_Reset(void)
{
	if (!uPowerSeq_Flag.bit.F_PCH_Power_On)
	{
		RSMRST_ON();
		PWRSEQ_RamDebug(0x11);
	}
	return 1;
}

/*
 * Turn on PCH power (S5_ON), the sequence follow
 * -> VCCPDSW (DSW_ON/S5_ON)
 * -> DPWROK
 * => Wait SLP_SUS (PCH)
 * -> VCCPRIM_3P3 (SLP_SUS_ON)
 * -> VCCIN_AUX
 * -> CORE_VID0/CORE_VID1
 * -> VCC_V1P05EXT_1P05
 * -> VCC_VNNEXT_1P05
 * -> RSMRST become High
 */
UINT8 S5_Turn_On_Pch_Power(void)
{
	if (!uPowerSeq_Flag.bit.F_PCH_Power_On)
	{
		S5_ON();            	/* Turn on 3VS5 power */
		S55V_ON();          	/* Turn on 5VS5 power */
		PWRSEQ_RamDebug(0x12);
	}
	return 1;
}

/*
 * Turn on DSW (Deep Sleep Well) power
 */
UINT8 S5_Turn_On_DSW_Power(void)
{
	if (!uPowerSeq_Flag.bit.F_PCH_Power_On)
	{
		DSW_ON_EN();        	/* Turn on DSW_ON for CPU */
		PWRSEQ_RamDebug(0x13);
	}
	return 1;
}

/*
 * DSW Power OK Reset Complete
 */
UINT8 S5_DSW_Power_Resume(void)
{
	if (!uPowerSeq_Flag.bit.F_PCH_Power_On)
	{
		MRESET_OFF();
		DPWROK_EC_ON();
		PWRSEQ_RamDebug(0x14);
	}
	return 1;
}

/*
 * Waiting SLP_SUS ready to prepare enter/exit deep sleep state.
 * 	-In Prepare Enter deep sleep, turn SLP_SUN power off and wait SUSWARN
 *	 handshake wirh SUSACK to enter deep S3.
 *	-In Exit deep sleep, it need turn on S5ON/SLP_SUSN_ON to enter *deep sleep
 * 	 to normal mode.
 */
UINT8 S5_Get_Pch_SLP_SUS(void)
{
	UINT8 result=FALSE;

	if (!uPowerSeq_Flag.bit.F_PCH_Power_On)
	{
		if(!Read_SLP_SUS())    	/* Low Active */
		{
			SLP_SUS_ON_ON();
			MRESET_ON();
			PWRSEQ_RamDebug(0x15);
			if (uPower_Flag1.bit.F_AC_Power_In)
			{
				ACPRESENT_ON();
			}
			else
			{
				ACPRESENT_OFF();
			}
			PWRSEQ_RamDebug(0x16);
			uPowerSeq_Flag.bit.F_PCH_Power_On=1;
			result=TRUE;
		}
	}
	else
	{
		result=TRUE;
	}
	return result;
}

/*
 * Wait PCH power ready to ds-assert RSMRST
 */
UINT8 PF_Read_1_5PWRGD(void)
{
	PWRSEQ_RamDebug(0x18);
	if (Read_1_5PWRGD())
	{
		RSMRST_OFF();
		PWRSEQ_RamDebug(0x19);
#if (IO8013_SUPPORT)
		IOExtender_McuRst_Off();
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
	if (uPower_Flag3.bit.F_TOPSWAP_Flg || uPower_Flag3.bit.F_BIOSTOPSWAP_Flg)
	{
		TopSwap_ON();
	}
	else
	{
		TopSwap_OFF();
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
	if (BRAM[62]==0x55)
	{
		BRAM[62]=0x00;
		/* pin is High : Lock ME function */
		PF_GPIO33_OFF();
	}
	else
	{
		if (IS_MASK_SET(u8Disable_ME_Hotkey,DME_Hotkey1) &&
			IS_MASK_SET(u8Disable_ME_Hotkey,DME_Hotkey2) &&
			IS_MASK_SET(u8Disable_ME_Hotkey,DME_Hotkey3))
		{
			/* pin is High : Lock ME function */
			PF_GPIO33_OFF();
		}
		else
		{
			/* pin is LOW : un Lock ME function */
			PF_GPIO33_ON();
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
		return (1);
	}
	else
	{
	}

	return (0);
}


/*
 * Turn off Resume VCC power of PCH and need keep resumce VCC power for
 * system wakeup
 */
UINT8 PF_RVCC_OFF(void)
{
	if ((uEC_Power_State_Wake.bit.F_EC_LanWU)
#if (HP_TWO_RTC_TIMER)
		|| ((uEC_Power_State_Wake.bit.F_EC_RtcWU_ACOnly) && (uPower_Flag1.bit.F_adapter_in))
#endif
		|| (uEC_Power_State_Wake.bit.F_EC_RtcWU) || (uEC_Power_State_Wake.bit.F_EC_BTWU)
		|| (uEC_Power_State_Wake.bit.F_EC_IntelDBG))
	{
		;
	}
	else
	{
		/*
		 * DC mode or RTC wake up disalbe
		 */

		/* Non-vPro sku */
		if (uPowerSeq_Flag.bit.F_Turn_Off_PCH_Power)
		{
			PWRSEQ_RamDebug(0x60);
			SetPowerSeqStep(SYSTEM_S5_pG3);
		}
		else
		{
			u16Dealy_Prime_Off = DelayToTurnOffS5On;
		}
	}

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

	if (uPower_Flag1.bit.F_adapter_in)		// AC mode
	{
		;
	}
	else	// DC mode
	{
		if (!uSYS_Model.bit.USBCharge_En)	// F10 USB charge item is disable.
		{
			u8PD_DoProc = OEM_Disable_PORTAll;
			CLEAR_MASK(u8TypeC_Port_Enable,AlreadyEnable1);
		}
		else										// F10 USB charge item is enable.
		{
			if ((uBAT1_Status.bit.F_bat_in) && (uBAT1_Misc3.bit.F_BAT_TYPE_Valid)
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
 * Detect Crisis key (Win + V) and boot to BIOS/EC flash recovery
 */
void CheckRTCResetReq(void)
{
	if((u8Power_Seq_Step == 1) && (u16Delay_PwrSeq == 0x00))
	{
		if(BRAM[56]==0x55)
		{
			/* System rtc reset requirement */
			SetPowerSeqStep(SYSTEM_pG3_S5);
		}
		else
		{
			/* hotkey hold */
#if (HP_TWO_STEPS_RESET_TIMER)
		if (((u8CrisisKey_Status&0x84)==0x84) || uHP_2nd_Reset_Time_Flag.bit.SECOND_RESET_TIMER_SET)
#else
		if ((u8CrisisKey_Status&0x84)==0x84)
#endif
			{
				SetPowerSeqStep(SYSTEM_pG3_S5);
			}
		}
	}
}

/*
 *  Do G3 -> S0 power sequnce (RTCreset + S5 )
 */
const sPowerSEQ  asPowerSEQS5pG3[]=
{
	{ 0x0000,               	0,      0,  },  // Dummy step always in the top of tabel
	{ G3_Pch_Rsmrst_On,     	20,     0,  },
	{ G3_Pch_Power_Off,     	0,      0,  },
	{ G3_Espi_Reset_On,     	2,     	0,  },
	{ G3_Espi_Reset_Complete,   50,     0,  },
	{ PF_VOLMUTE_ON,        	0,      0,  },
	{ S0_S5Variable,        	0,      0,  },  // always in the end of tabel
};

/*
 *  Do G3 -> S0 power sequnce (RTCreset + S5 )
 */
const sPowerSEQ  asPowerSEQpG3S5[]=
{
	{ 0x0000,               	0,      0,  },  // Dummy step always in the top of tabel
	{ G3_Pch_Rsmrst_On,     	20,     0,  },
	{ G3_Pch_Power_Off,     	0,      0,  },
	{ G3_Espi_Reset_On,     	2,     	0,  },
	{ G3_Espi_Reset_Complete,   50,     0,  },
	{ G3_Rtc_Reset_On,   		100,    0,  },
	{ G3_Rtc_Reset_Off,   		0,      0,  },
	{ G3_Rtc_Reset_Complete,   	0,      0,  },
};


/*
 *  Do S5,S4 -> S0 power sequnce
 */
const sPowerSEQ  asPowerSEQS5S0[]=
{
	{ 0x0000,               0,      0,  },  // Dummy step always in the top of tabel
	{ S5_Pch_Gpio_PwrSw,    40,     0,  },
	{ S5_Pch_Chip_Reset,	5,		0,	},
	{ S5_Turn_On_Pch_Power,	30,		0,	},
	{ S5_Turn_On_DSW_Power,	30,		0,	},
	{ S5_DSW_Power_Resume,	5,		0,	},
	{ S5_Get_Pch_SLP_SUS,	10,		1,	},
	{ PF_Read_1_5PWRGD,     50,     1,  },
	{ PF_TopSwapStrapPin,   0,      0,  },
	{ PF_Check_ACPRESENT,   130,    0,  },
	{ PF_MEStrapPin,        0,      0,  },
	{ S5_Pch_Gpio_PwrOn,	0,		0,	},
	{ PF_DNBSWON_ON,        80,     0,  },
#if (ESPI_INTERFACE_SUPPORT)
	{ PF_INIT_PMIO,			0,		0,  },  // for eSPI
#endif
	{ PF_Read_SUSB,         0,      1,  },
	{ PF_Read_SUSC,         0,      1,  },
	{ PF_DNBSWON_OFF,       0,      0,  },
	{ PF_SUSON_ON,          0,      0,  },
	{ S0_Usb_Dev_Pwr_On,  	5,      0,  },
	{ PF_MainOnGPIO,        1,      0,  },
	{ PF_VOLMUTE_ON,		0,		0,	},
	{ PF_MAINON_ON,         1,     	0,  },
	{ S0_Dev_Pwr_On,		10,		0,	},
	{ S0_Pch_Gpio_PwrOn,    0,      0,  },
	{ PF_VRON_ON,           0,      0,  },      // A.01
#if (TYPEC_PD_SUPPORT && (TYPEC_PD_TYPE & IFX_PD))
	{ PD_InfoPowerState_S0, 0,      0,  },
#endif
	{ PF_Read_HWPG,         10,     1,  },
	{ PF_PECI_Enable,       10,     0,  },
	{ ReadIRThermalID,      0,      0,  },
	{ InitThermalChip,      0,      1,  },
	{ PF_VRON_ON,           150,    0,  },      // orignal
	{ PF_Read_IMVP,         0,      1,  },
	{ PF_ECPWROK_ON,        15,     0,  },
	{ PF_GPIO33_ON,         0,      0,  },
	{ PF_TopSwap_OFF,       0,      0,  },
	{ S5_S0Variable,        0,      0,  },  // always in the end of tabel

};

/*
 *  Do S0 -> S5,S4 power sequnce
 */
const sPowerSEQ  asPowerSEQS0S5[]=
{

	{ 0x0000,               0,      0,  },  // Dummy step always in the top of tabel
	{ PF_DNBSWON_OFF,       0,      0,  },
	{ PF_GPIO33_ON,         0,      0,  },
	{ PF_PECI_Disable,      0,      0,  },
#if (TYPEC_PD_SUPPORT && (TYPEC_PD_TYPE & IFX_PD))
	{PD_InfoPowerState_S5,	0,	0,	},
#endif
	{ PF_ECPWROK_OFF,      40,      0,  },
	{ PF_MainOffGPIO,		1,		0,	},
	{ PF_MAINON_OFF,        0,      0,  },
	{ PF_VRON_OFF,          5,      0,  },
	{ S3_Usb_Dev_Pwr_Off,   10,     0,  },
	{ S0_Pch_Gpio_PwrOff,   0,      0,  },
	{ S5_Pch_Gpio_PwrOff,	0,		0,	},
	{ PF_Check_ACPRESENT,   0,      0,  },
	{ PF_SUSON_OFF,         0,      0,  },
	{ PF_HUB_PWR_OFF,       0,      0,  },
	{ PF_PCH_PROCHOT_OFF,   0,      0,  },
	{ PF_RVCC_OFF,          0,      0,  },
	{ PF_VOLMUTE_ON,        0,      0,  },
	{ S0_S5Variable,        0,      0,  },  // always in the end of tabel

};

/*
 *  Do S3 -> S0 power sequnce
 */
const sPowerSEQ  asPowerSEQS3S0[]=
{

	{ 0x0000,               0,      0,  },  // Dummy step always in the top of tabel
	{ PF_DNBSWON_OFF,       0,      0,  },
	{ S5_Pch_Gpio_PwrOn,  	0,      0,  },
	{ S0_Usb_Dev_Pwr_On,    5,      0,  },
#if (TYPEC_PD_SUPPORT && (TYPEC_PD_TYPE & IFX_PD))
	{ PD_InfoPowerState_S0, 0,      0,  },
#endif
	{ PF_MainOnGPIO,        1,      0,  },
	{ PF_MAINON_ON,        	1,     	0,  },
	{ S0_Dev_Pwr_On,		10,		0,	},
	{ S0_Pch_Gpio_PwrOn,    0,      0,  },
	{ PF_Read_HWPG,       	100,    1,  },
	{ PF_PECI_Enable,      	10,     0,  },
	{ PF_VRON_ON,         	150,    0,  },
	{ PF_ECPWROK_ON,        0,      0,  },
	{ PF_PCH_PROCHOT_OFF,  	0,      0,  },
	//{ PF_VOLMUTE_OFF,     0,      0,  },
	{ S3_S0Variable,        0,      0,  },  // always in the end of tabel

};

/*
 *  Do S0 -> S3 power sequnce
 */
const sPowerSEQ  asPowerSEQS0S3[]=
{

	{ 0x0000,               0,      0,  }, 	/* Dummy step always in the top of tabel */
	{ PF_DNBSWON_OFF,       0,      0,  },
	{ PF_GPIO33_ON,         0,      0,  },
	{ PF_PECI_Disable,      0,      0,  },
	{ PF_ECPWROK_OFF,       20,     0,  },
	{ PF_VOLMUTE_ON,        0,      0,  },
	{ PF_VRON_OFF,          10,     0,  },
	{ S3_Usb_Dev_Pwr_Off,   10,     0,  },
	{ PF_MainOffGPIO,		1,		0,	},
	{ PF_MAINON_OFF,        0,      0,  },
	{ PF_PCH_PROCHOT_OFF,   0,      0,  },
	{ S0_Pch_Gpio_PwrOff,   0,      0,  },
	{ S0_S3Variable,        0,      0,  },  /* always in the end of tabel */
};


#if (DEEP_S3_SUPPORT)
/*
 * Deep Sleeping handshake
 * SUSWARN <-> SUSACK
 */
UINT8 PF_DS3_WAIT_SUS_WARM(void)
{
	//return (1); //By H/W design
	if (Read_SUSWARN())
	{
		return (1); /* TRUE: Next Power Function */
	}

	return (0);     /* FALSE: Continues Waiting */
}

/*
 * Enter Deep Sleeping mode
 */
UINT8 PF_DS3_WAIT_SLP_SUS(void)
{
	if (Read_SLP_SUS())
	{
		return (1); /* TRUE: Next Power Function */
	}

	return (0);     /* FALSE: Continues Waiting */
}

/*
 * Tunn off VCC_SUS (SLP_SUS) power in enter DS3
 */
void PF_DS3_SLP_SUS_ON_OFF(void)
{
	SLP_SUS_ON_OFF();
}

/*
 * Deep Sleeping handshake
 * SUSWARN <-> SUSACK
 */
UINT8 PF_S3_WAIT_SUS_WARM(void)
{
	//return (1); //By H/W design
	if (!Read_SUSWARN())
	{
		return (1); /* TRUE: Next Power Function */
	}

	return (0);     /* FALSE: Continues Waiting */
}

/*
 * Exit Deep Sleeping mode
 */
UINT8 PF_S3_WAIT_SLP_SUS(void)
{
	if (!Read_SLP_SUS())
	{
		return (1); /* TRUE: Next Power Function */
	}

	return (0);     /* FALSE: Continues Waiting */
}

//----------------------------------------------------------------------------
void PF_S3_SLP_SUS_ON_ON(void)
{
	SLP_SUS_ON_ON();
}




/*
 * The variable of  DS3
 */
void DS3_S3Variable(void)
{
	u8System_Pwr_State=SYSTEM_S3;

	if (uPower_Flag1.bit.F_AC_Power_In)
	{
		ShutdownCauseFIFO(SC_SystemDS3Star);    // setup shutdown case
	}
}

/*
 * The variable of  DS3
 */
void S3_DS3Variable(void)
{
	u8System_Pwr_State=SYSTEM_DS3;
	//  S0_SXCommVar();
}

/*
 *  Do S3 -> DS3 power sequnce
 */
const sPowerSEQ  asPowerSEQS3DS3[]=
{

	{ 0x0000, 0, 0,  }, // Dummy step always in the top of tabel
	{ PF_DS3_SLP_SUS_ON_OFF,0,      0,  },
	{ PF_RSMRST_ON,         2,      0,  },
	{ S3_DS3Variable,       0,      0,  },  // always in the end of tabel

};

/*
 *  Do DS3 -> S3 (S3*) power sequnce
 */
const sPowerSEQ  asPowerSEQDS3S3[]=
{
	{ 0x0000, 0, 0,  }, // Dummy step always in the top of tabel
	{ PF_Check_ACPRESENT,   3,      0,  },
	{ PF_S3_SLP_SUS_ON_ON,  15,     0,  },
	{ PF_RSMRST_OFF,        0,      0,  },
	//{ PF_S3_WAIT_SUS_WARM,    0,	1,  },
	{ DS3_S3Variable,       0,      0,  },  // always in the end of tabel
};

#endif


/*
 * Turn off VCC_PRIM (SLP_SUS) power in enter deep sleep
 */
UINT8 PF_DS5_SLP_SUS_ON_OFF(void)
{
	SLP_SUS_ON_OFF();
	DPWROK_EC_OFF();
	Delay1MS(2);
	S5_OFF();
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
	SLP_SUS_ON_ON();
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

	if (uPower_Flag1.bit.F_AC_Power_In)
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
#if ((TYPEC_PD_TYPE & TI_PD) && Support_HP_ALT_MODE)
	UINT8 u8_pd_port;
#endif

	u8System_Sta_Step = 0x00;
	uPower_Flag1.bit.F_power_on=1;
	/*
	 * Configure LED state in power on
	 */
	LED_DimmingMode_Disable();
	PWRLED1_GPIO();
	PWRLED1_ON();

#ifdef HP_BAT_SHIP_MODE
	ShipMode_Off();
#endif
	/*
	 * Configure Thermal Table
	 */
	InitThermalTable1();
	InitThermalTable2();
	InitSMBus();
#if (MAILBOX_RW_ECRAM)
	ClearMBoxBuffer();
#endif
	/*
	 * Configure Wakeup feature
	 */
	uEC_Power_State_Wake.bit.F_EC_LanWU=0;
#if (HP_TWO_RTC_TIMER)
	uEC_Power_State_Wake.bit.F_EC_RtcWU=0;
	uEC_Power_State_Wake.bit.F_EC_RtcWU_ACOnly=0;
#else
	uEC_Power_State_Wake.bit.F_EC_RtcWU=0;
#endif
	uEC_Power_State_Wake.bit.F_EC_BTWU=0;
	uEC_Power_State_Wake.bit.F_EC_AutoMation=0;
#if (EC_ELPM_SUPPORT)
	//write clear event status
	ELPMSCSR = 0xE9;
	uPowerSeq_Flag.bit.F_eLPM_PWRBTN=0;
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
	uDevice_Flag.bit.F_BIOS_enWWAN=1;   	/* default : turn on WWAN power */
	uDevice_Flag1.bit.F_BIOS_WWAN_LED=1;  /* default : Enable WWAN LED Signal */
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
#ifdef HP_GenerateBSODByHotkey
	u8BSOD_Hotkey = 0x00;
#endif
#ifdef HP_GSensor
	u8GS_Bx_Threshold=0x03;
	u8GS_Mobile_Time=0x02;
#endif
	u8ROSC_Low = 0x00;
	SET_MASK(u8GSensor_Status,GS_Support);    		//[GS] support Cool Sense
	SET_MASK(u8GSensor_Status,CoolSenseSupport);    //[GS] support Cool Sense
	SET_MASK(u8GSensor_Status,GS_MotionState);      //[GS]
	ubSys_Misc2.bit.F_PollGS=1;              		//Auto Polling GS in S0
	uPower_Flag1.bit.F_enter_SUS=0;
	// AC mode in DeepSleep, wake up system every 120 second

#if (EC_PORT_80H_DEBUG)
	EC80PortDebugClearBRAM();
	//SPCTRL1 = 0xC0+Init_I2EC;       // set P80LEN and ACP80 of SPCTRL1
	SPCTRL1 = (0xC8+INIT_I2EC);
#if (EC_PORT_80H_OUT_DEBUG)
	P80_CLK_Ctrl() = OUTPUT;
	P80_DATA_Ctrl() = OUTPUT;
#endif
#endif
	#ifdef ITE_RISCV_DBG
	SPCTRL1 = (0xC8+INIT_I2EC);
	#endif
#if (EXT3_WAKE_SUPPORT)
	DeepSleepMode = 0;
#endif

#if (HOST_OBF_WA)
	HostOBFResetTime = 0x00;
#endif
	ClearShipStorageModeFailStatus();

	if (u8Sleep_Type !=0x03)
	{
		u8Sleep_Type = 0;
	}

	if (!uEVT_MGR_Status.bit.F_evt_lid)
	{	/* Lid is open */
		TP_EN_OFF_High();                    	//enable TP wake
		uKBTPD_Misc.bit.F_KBDisableByLid=0;
		uKBTPD_Misc2.bit.F_TPDSendOK=0;    	//0: already send
	}

	u8S3_Resume_WA1 = 30;  // when ACPI mode after 30sec(1sec*30)
	u8S3_Resume_WA2 = 180; // just check with 30+180sec=210sec.
	u8S3_Resume_WA3 = 6;

	if (u8BIOS_SerrLED == 0)
	{
		u8Sys_Err_Led = 0;
		u8CPU_Present_Count = 15;
	}

#if 0
	ChkTouchpadVendor();
#endif
	u8KBLed_Timer = 0;
	CLEAR_MASK(u8KBLed_Event,KB_BL_OFF_BY_Timeout);
	CLEAR_MASK(u8KBLed_Event,TP_work_onoff);	// clear kacklit timeout counter!!

#if ((TYPEC_PD_TYPE & TI_PD) && Support_HP_ALT_MODE)
	if (System_Pd_type == TI_PD)
	{
		for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
		{
			Hook_SyncPWRLED_Status(u8_pd_port,HOOK_at_S0);
		}
	}
#endif

#if (IO8013_SUPPORT)
	IOExtender_McuRst_Off();
#endif
}

/*
 *  The variable of Sx -> S0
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
	CLEAR_MASK(u8EVT_Status1,Wait_PSW_Off);   	// Re-debounce power button for passing DNBSWON to PCH
	uBAT1_Chg_Status.bit.F_BlockBatMChrg=0;   	// for ship mode disable charger
	uBAT1_Status.bit.F_bat_ship_error=0;           	// ship mode for SMBus error
	ubRtm_Event.bit.F_StopSmBus=0;          	//
	uAT6_Patch.bit.F_FullKeys=1;                   // default full keyboard
	ubSys_Misc2.bit.F_Sec4ForceShDn=0;       	//
	uSys_Misc1.bit.F_Local2Hot=0;
	EnableConfigSmartCharger();

#if (TYPEC_PD_TYPE & TI_PD)
	if (System_Pd_type == TI_PD)
	{
		for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
		{
			Check_PD_BC12(u8_pd_port);
		}
	}
#endif

	// Check KB_BL_DET pin to notify BIOS system is support KBD backlit or not!!
	if (Read_KB_BL_DET())
	{	// Support KBD backlit sku!!
		SET_MASK(u8System_Status,KBLED_Support);
	}
	else
	{	// Non-KBD backlit sku!!
		CLEAR_MASK(u8System_Status,KBLED_Support);
	}

	// reset VGADx state buffer!!
	ClearGPUDxBuffer();
#if (IEC62368_SUPPORT)
	uSYS_Flag.bit.Thrm_62368=0;
	u8CPU_Prochot_Cause.bit.Safety_62368=0;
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

#if (EC_PORT_80H_DEBUG)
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

	uSYS_Flag.bit.F_OOBE_KBDLedSta=0;
	uSYS_Model.bit.F_OOBE_Sta=0;
	if (!uEVT_MGR_Status.bit.F_evt_lid)
	{
		CLEAR_MASK(u8KBLed_Event,KB_BL_OFF_BY_Lid);
	}
	else
	{
		SET_MASK(u8KBLed_Event,KB_BL_OFF_BY_Lid);
	}

	uGPU_Event.bit.F_NeedDelayQ46=1;
	uGPU_Event.bit.F_AlreadySendQ75=0;

#ifdef UART_DEBUG
	UartMsgEnterS5toS0();
#endif

#if (HP_BLT_SUPPORT)
	BatteryAlertMessage();
#endif

#if (TYPEC_PD_SUPPORT)
	/* RTK PD WA */
	oem_pd_S5ToS0();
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
	while(ITE_DBG00);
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
	uPower_Flag1.bit.F_enter_SUS=0;

#if (EC_PORT_80H_DEBUG)
	P80_CLK_Ctrl() = OUTPUT;
	P80_DATA_Ctrl() = OUTPUT;
#endif

	u8KB_S3_On_Time = 30;

#ifdef UART_DEBUG
	UartMsgEnterS3toS0();
#endif

#if (TYPEC_PD_SUPPORT)
	oem_pd_S3ToS0();
#endif

    /* Only for consistancy of function type Change function type from
	 * (void *)(funcPtr)(void) to (UINT8 *)(funcPtr)(void)
     */
    return 1;

}

/*
 * ????
 */
void EnableKeyboard(void)
{
	if (SystemIsS0)
	{
		if (u8KB_S3_On_Time!=0x00)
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
	// uSys_Misc1.bit.F_ActionMode=0;
	ResetSCIEvent();
	ResetDebugTemperatureVariable();
	FanInitOff();
	uPower_Flag1.bit.F_power_on=0;
	uSys_Misc1.bit.F_ACPI_OS=0;
	u8CrisisKey_Status=0x00;
	u8CrisisKey_Status_Step = 0x00;
	uPower_Flag1.bit.F_enter_SUS=0;
	CLEAR_MASK(u8Device_Status,TP_ON_Check);
	ClearPCUVariables(1);                           // clear BatDebug and F_force_discA
	uPowerSeq_Flag.bit.F_EC_Request_S0S5=0;
	u16EC_S0_To_S5_WDT = 0x00;
	u8EC_S0_To_S5_Retry = 0x00;
	u8Disable_ME_Hotkey=0x00;
	uBAT1_Status.bit.F_bat_S3_critical=0;
	CLEAR_MASK(u8MPM_Mode,FnKeyScanCode);
	// Follow spec
	S0_SXTurnOffLED();
	Fan1FullOff();
	Fan2FullOff();
	CLEAR_MASK(u8GSensor_Status,GS_MotionState);

#ifdef HP_GenerateBSODByHotkey
	u8BSOD_Hotkey = 0x00;
#endif

	u8BIOS_Cmd =0;
	uSys_Misc1.bit.F_AMDInitOK=0;
	uSys_Misc1.bit.F_InitAMDVGA=0;

#if (EC_RTC_TIMER_SUPPORT)
	CLEAR_MASK(u8RTC_Misc,EC_RTC_Calibrating);
#endif

#if (EC_PORT_80H_DEBUG)
	P80_CLK_Ctrl() = INPUT;
	P80_DATA_Ctrl() = INPUT;
#endif

#if (ECRTCTimerOffset)
	u8RTC_Cal_Delay_Offset = bRTC_Cal_Delay_Offset_Default;
#endif

	ubRtm_Event.bit.F_Gpu2Hot=0;
	ubRtm_Event.bit.F_Cpu2Hot=0;

	if ((u8Ship_Mode_HotKey==0x03) && (uBAT1_Misc3.bit.F_SCU_mode))
	{
		/*
		 * WinKey + Backspace Key
		 */

#if (HP_BAT_SHIP_MODE_23C1)
		u8BSHP_Step = Bat_Ship_mode_Start_SCU;
#else
		u8BSTG_Step = Bat_Storage_mode_Start_SCU;
#endif
	}

	u8Ship_Mode_HotKey = 0;
	uBAT1_Misc3.bit.F_SCU_mode=0;
	uFactory_LED_Flag.byte = 0;
	CLEAR_MASK(u8Sys_Misc3,AmpVerbTBOk);

#if (HP_BLT_SUPPORT)
	uBAT1_AlertMsg.byte = 0;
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

#if (TouchPad_only)
	PowerOffClearTPPendingData();
#endif

	CLEAR_MASK(KBHISR,SYSF);
	Ccb42_SYS_FLAG=0;
	Hook_KBRSTON();
	Hook_A20OFF();
	InitSMBus();
	MouseDriverIn = 0;
	OEM_S0_SXCommVar();
	uBios_Option_Mode.bit.F_BIOSRecoveryMode=0;
	uBios_Option_Mode.bit.F_BIOSThrmFAMode=0;
	uBios_Option_Mode.bit.F_BIOSFanFullOn=0;
	uSys_Wake_Source.byte = 0;

#if (KB_CLICK_TWICE_WA)
	SnapState               = 0x00;
	SnapCnt                 = 0x00;
	SnapLastTableEntry      = 0x00;
	SnapKeyActive           = 0x00;
	SnapKeyActiveTableEntry = 0x00;
#endif

	u8BAT_Critical_Time = 0;
	u8Bat_Critical_Action.byte = 0;
	EnableConfigSmartCharger();

	// set TP_OFF pin to input function to avoid leakage
	if (SystemIsS3 || SystemIsDS3)
	{
		;
	}
	else
	{
		TP_EN_CTRL=INPUT;
	}

#ifdef HP_CONNECTEDSTANDBY
	u8Cs_Entry_LedOff = 0;
	u8Cs_Exit_SyncRTC = 0;
#endif // HP_CONNECTEDSTANDBY

	u8BIOS_SerrLED = 0;
#if (TYPEC_PD_SUPPORT && Support_I2C_TRANSFER_TUNNEL)
	pd_fw_update_start_stop(FALSE);
#endif

#if (TYPEC_PD_TYPE & TI_PD)
	if (System_Pd_type == TI_PD)
	{
		Check_PD_BC12(PD_Port1);
#if (PD_PortAll >= 2)
		Check_PD_BC12(PD_Port2);
#endif
	}
#endif

#if (ITEMCU_UPDATE_SUPPORT)
	uSYS_Flag.bit.F_McuupdateDone=0;
	uSYS_Flag.bit.F_McuupdateFail=0;
#endif
	uBios_Option_Mode.bit.F_BIOS_Debug=0;
	u8BIOS_Menu_HotKey=0;

#if (IEC62368_SUPPORT)
	CLEAR_MASK(uSYS_Flag, Thrm_62368);
	u8CPU_Prochot_Cause.bit.Safety_62368=0;
#endif
	u8CPU_Prochot_Cause = 0;
}

/*
 *  The variable of S0 -> S5, S5
 */
UINT8 S0_S5Variable(void)
{
	u8System_Pwr_State=SYSTEM_S5;

#ifdef HP_CONNECTEDSTANDBY
	CLEAR_MASK(u8KBLed_Event,CS_Leave_LED);
#endif

	S0_SXCommVar();

#if (EC_S4S5_FASTBOOT_SUPPORT)
	u16Do_PwrSeq_Dbg = S4S5FastTestDelayTime;
#endif

#if (EC_PORT_80H_OUT_DEBUG)
	P80_CLK_Ctrl() = INPUT;
	P80_DATA_Ctrl() = INPUT;
#endif

#if (EC_S5_KEYSCAN_OFF_SUPPORT)
	Disable_Any_Key_Irq();
#endif

//#if (EC_S5_ADC_OFF_SUPPORT)
//	DACPDREG=0x03;
//#endif

	uPower_Flag2.bit.F_QuickWebMode=0;
	uPower_Flag3.bit.F_EC_QuickWeb_On=0;
	uUni_Status.bit.F_LocalFail=0;
	u8Thmister_Hot_Time = 0;

	if (u8Sleep_Type == 0x05)
	{
	}

	//SysRamDebug(0x42);
	uKBTPD_Misc.bit.F_KBDisableBySensor=0;

#if (HP_BAT_SAFETY_SUPPORT)
	if (u8bBAT1_Rsoc <= 10)
	{
		CLEAR_MASK(BatSaftyStatus,SaftChgLockatFirst);
	}
#endif

	Led_Data = 0;
	TP_EN_OFF_Low();                        // Disable T/P
#if (ESPI_INTERFACE_SUPPORT)
	uEspi_Status.bit.F_VM_BOOT_DONE=0;
	uEspi_Status.bit.F_VM_SUSACK_DONE=0;
	uEspi_Status.bit.F_VM_PLTRST_LOW=0;
#endif
#if HP_PLN_SUPPORT
	NVMe_SSD_PLN_Mode(pln_Mode_sys_off);
#endif
#if (TYPEC_PD_TYPE)
	oem_pd_S0ToS5();
#endif

#if (IO8013_SUPPORT)
	IOExtender_McuRst_On();
#endif

#if AMD_MUX_ERROR_SUPPORT
	// Do error handle each time of S4/S5.
	Reset_AMD_Error_Handle_Flags();
#endif /* AMD_MUX_ERROR_SUPPORT */

#ifdef UART_DEBUG
	UartMsgEnterSxtoS5();
#endif

#if (EC_PORT_80H_MAXIM6958_DEBUG)
	MAX6958_init();
#endif

#if 0	// NLX
#if (TYPEC_PD_SUPPORT && (TYPEC_PD_TYPE == IFX_PD))
	if ((!uSYS_Model.bit.USBCharge_En)
		|| (u8BAT1_RSOC_L < USBMode_OFF_RSOC))
	{
		u8PD_DoProc = OEM_Disable_PORT;
		CLEAR_MASK(u8TypeC_Port_Enable,AlreadyEnable1);
	}

#endif
#endif

#if (HP_LID_BAT_STORAGE_MODE)
	// For sync BIOS SKU_ID with save value in EC eflash
	if ((uMplt_Misc.bit.F_SKU_6U) && (u8SKU_ID_From_SPI != 0x5A))
	{
#if (EC_ROM_LOG_SUPPORT)
		Oem_ReadECRomLog();
		u8SKU_ID_From_SPI = 0x5A;
		SPIBuffer[ECLOG_SKU_ID_FLG] = u8SKU_ID_From_SPI;
		Oem_SaveECRomLog();
#endif
	}
	else if ((!uMplt_Misc.bit.F_SKU_6U) && (u8SKU_ID_From_SPI != 0x00))
	{
#if (EC_ROM_LOG_SUPPORT)
		Oem_ReadECRomLog();
		u8SKU_ID_From_SPI = 0x00;
		SPIBuffer[ECLOG_SKU_ID_FLG] = u8SKU_ID_From_SPI;
		Oem_SaveECRomLog();
#endif
	}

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
	uPower_Flag1.bit.F_enter_SUS=1;

#if (EC_PORT_80H_DEBUG)
	P80_CLK_Ctrl() = INPUT;
	P80_DATA_Ctrl() = INPUT;
#endif

#if (EC_S3_FASTBOOT_SUPPORT)
	u16Do_PwrSeq_Dbg = S3FastTestDelayTime;
#endif

#if (TouchPad_only)
#if (EC_S3_ITPD_WAKE_SUPPORT)
	u8IPD_Wake_Status = 0;
	u8IPD_Wake_Step = 0;
#endif
#endif

	ubSys_Misc2.bit.F_Sec4ForceShDn=0;

#if (TYPEC_PD_TYPE)
	oem_pd_S0ToS3();
#endif

#ifdef UART_DEBUG
	UartMsgEnterS0toS3();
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
	UartMsgPwrStateChg();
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
	UartMsgPwrStateChg();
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
	BSM_LED_Mode = 0;
	u8BSTG_Step = Bat_Storage_mode_Stop;
	u8BSHP_Step = Bat_Ship_mode_Stop;
}





/*
 * Check SUSB and SUSC
*/
/*
 * The function of checking slp s3 (SUSB)
 */
void CheckSLP_S3(void)
{
	uPowerSeq_Flag.bit.F_slps3_on=0;

	if (Read_SUSB())
	{
		uPowerSeq_Flag.bit.F_slps3_on=1;
	}
}

/*
 * The function of checking slp s5 (SUSC)
 */
void CheckSLP_S5(void)
{
	uPowerSeq_Flag.bit.F_slps5_on=0;

	if (Read_SUSC())
	{
		uPowerSeq_Flag.bit.F_slps5_on=1;
	}
}

/*
 * The function do sleep state change after get stable SLP_S3# and SLP_S5# state
 */
void DoPowerStatus(void)
{
	UINT8 u8_sysstate;
	u8_sysstate = (uPowerSeq_Flag.byte & PowerSeq_Mask);

	if (u8System_Sta_Last != u8_sysstate)     // To make sure all SLP is checked.
	{
		u8System_Sta_Last = u8_sysstate;
		return;
	}

	switch (uPowerSeq_Flag.byte & PowerSeq_Mask)
	{
	case 0:	/* goto S4/S5 */
		switch (u8System_Pwr_State)
		{
		case SYSTEM_S0 :
			#if 0
			ITE_DBG00 = 0xAA;
			while(ITE_DBG00);
			#endif
			// for TPC and TPT
			if (IS_MASK_SET(u8HP_Sys_Flag,SysVeryHot2))
			{
				Oem_RequestTriggerS0S5(TPT_CPUHOT, TurnOffRVCC);
			}
			// For 4 second override shutdown Kbd lose function after reboot
			else if (ubSys_Misc2.bit.F_Sec4ForceShDn)
			{
				Oem_RequestTriggerS0S5(SC_S0SLPOff, TurnOffRVCC);
				ubSys_Misc2.bit.F_Sec4ForceShDn=0;
			}
			else
			{
				if ((u8bBAT1_Rsoc <= u8BAT1_Boot_Cap) && (!uPower_Flag1.bit.F_adapter_in))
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

#if (DEEP_S3_SUPPORT)
		case SYSTEM_DS3 :
			Oem_DoTriggerS0S5(SC_S3S4SLPOff, TurnOffRVCC);
			break;
#endif
		}

		break;

	case (PowerSeq_Slp3_SlpS5_On):  // goto S0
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

	case (PowerSeq_SlpS5_On):            // goto S3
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
	UartMsgPwrStateChg();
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
	UartMsgPwrStateChg();
#endif

	if (turnoffS5On==KeepingRVCC)
	{
		uPowerSeq_Flag.bit.F_Turn_Off_PCH_Power=0;
	}
	else
	{
		uPowerSeq_Flag.bit.F_Turn_Off_PCH_Power=1;
		uEC_Power_State_Wake.bit.F_EC_LanWU=0;
#if (HP_TWO_RTC_TIMER)
		uEC_Power_State_Wake.bit.F_EC_RtcWU=0; +
		uEC_Power_State_Wake.bit.F_EC_RtcWU_ACOnly=0;
#else
		uEC_Power_State_Wake.bit.F_EC_RtcWU=0;
#endif
		uEC_Power_State_Wake.bit.F_EC_BTWU=0;
	}
}

/*
 * System enter suspend to Disk (S4) or shutdown (S5) that decide by O.S
 */
void Oem_DoTriggerS0S5(UINT8 cause, UINT8 turnoffS5On)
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

	if (uPowerSeq_Flag.bit.F_EC_Request_S0S5)
	{
		uPowerSeq_Flag.bit.F_EC_Request_S0S5=0;
	}
	else
	{
		ShutdownCauseFIFO(cause);   // setup shutdown case
	}

	SetPowerSeqStep(SYSTEM_S0_S5);
#ifdef UART_DEBUG
	UartMsgPwrStateChg();
#endif

	if (turnoffS5On==KeepingRVCC)
	{
		uPowerSeq_Flag.bit.F_Turn_Off_PCH_Power=0;
	}
	else
	{
		uPowerSeq_Flag.bit.F_Turn_Off_PCH_Power=1;
	}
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

	if (uPowerSeq_Flag.bit.F_EC_Request_S0S5)
	{
		return;
	}

	uPowerSeq_Flag.bit.F_EC_Request_S0S5=1;
	u16EC_S0_To_S5_WDT = 0x00;
	u8EC_S0_To_S5_Retry = 0x00;
	ShutdownCauseFIFO(cause);   // setup shutdown case

	if (uSys_Misc1.bit.F_ACPI_OS) // ACPI mode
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
	if (uPowerSeq_Flag.bit.F_EC_Request_S0S5)
	{
		if (uSys_Misc1.bit.F_ACPI_OS)     // ACPI mode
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
					PulseSBPowerButton();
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

	if ((u16Dealy_Prime_Off!=0x00) || (SystemNotS5))
	{
		return (0);
	}

#if (HP_TWO_RTC_TIMER)
	if ((SystemIsS5 || SystemIsDS5) && (((!uEC_Power_State_Wake.bit.F_EC_LanWU)
		&& (!uEC_Power_State_Wake.bit.F_EC_RtcWU) && (!uEC_Power_State_Wake.bit.F_EC_BTWU)
		&& (!uEC_Power_State_Wake.bit.F_EC_RtcWU_ACOnly)) || ((uEC_Power_State_Wake.bit.F_EC_RtcWU_ACOnly)
		&& (!uPower_Flag1.bit.F_adapter_in))))
#else
	if ((SystemIsS5 || SystemIsDS5) && ((!uEC_Power_State_Wake.bit.F_EC_LanWU)
		&& (!uEC_Power_State_Wake.bit.F_EC_RtcWU) && (!uEC_Power_State_Wake.bit.F_EC_BTWU)
		&& (!uEC_Power_State_Wake.bit.F_EC_IntelDBG)))
#endif
	{
		DeepSleepGPIOCtrl();    // turn off S5_on
		return (0);
	}


	if ((uPower_Flag1.bit.F_adapter_in) != (Read_ACIN())) //Check ACIN delay is completed.
	{
		result = 0x01;
	}

	if ((uPower_Flag1.bit.F_adapter_in) && (Read_ACIN()) && (uBAT1_Chg_Status.bit.F_bat_InCharge))          // AC present
	{
		result = 0x01;
	}

	if (uMcpp_Wa.bit.F_S5AutoPoweron)
	{
		result = 0x01;
	}

#if (DEEP_S3_SUPPORT)
	if (!(SystemIsS3||SystemIsDS3||SystemIsS4||SystemIsS5||SystemIsDS5))
	{
		result = 0x01;
	}
#else
	if (!(SystemIsS3||SystemIsDS3||SystemIsS4||SystemIsS5||SystemIsDS5))
	{
		result = 0x01;
	}

#endif
#if (TYPEC_PD_SUPPORT)

	if (Is_Pd_Int_Active())	{ result = 0x01; }

	if (Is_Pd_Processing(PD_PortAll))	{ result = 0x01; }

	if (u8PD_SrvDone_Time != 0)
	{
		result = 0x01;
	}

#endif

	if (IS_MASK_SET(u8EVT_Status1,Wait_PSW_Off))  // power switch pressed
	{
		result = 0x01;
	}

	if (u8BatLow_LED_Time!=0x00)                    // Battery Low LED
	{
		result = 0x01;
	}

	if (uBAT1_Misc3.bit.F_BAT_OTP)
	{
		result = 0x01;
	}

	if ((uBAT1_Status.bit.F_bat_in) && (!uBAT1_Misc3.bit.F_BAT_TYPE_Valid))
	{
		result = 0x01;
	}

	if ((uBios_Option_Mode.bit.F_BIOSRecoveryMode) || (u8CrisisKey_Status != 0))
	{
		result = 0x01;
	}

	if (uEC_Power_State_Wake.bit.F_EC_AutoMation)
	{
		result = 0x01;
	}

	if ((u8BSHP_Step)||(u8BSTG_Step))
	{
		result = 0x01;
	}

#if (Support_I2C_TRANSFER_TUNNEL)
	if(IS_MASK_SET(u8System_Status,TBTUpdate))
	{
		/*
		 * To avoid EC enter sleep when need update TBT
		 */
		result = 0x01;
	}
#endif

	/*
	 * if(IS_MASK_SET(u8System_Status,TBTUpdate))	// add to avoid EC enter sleep when need update TBT
	 * result = 0x01;
	 */
#ifdef HP_BAT_STORAGE_MODE
	if ((!uPower_Flag1.bit.F_adapter_in) && (u8BSTG_Step != 0x00)
		&& (SystemIsS4||SystemIsS5||SystemIsDS5))
	{
		result = 0x01;
	}

	if (IS_MASK_SET(u8BSTG_Misc,ModeByBatS3Enter) || IS_MASK_SET(u8BSTG_Misc,ModeByBatS0)
		|| IS_MASK_SET(u8BSTG_Misc,ModeByBatS3))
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
		if (u8Delay_Slp_Time<16)       // Delay 8sec for EC deep sleep mode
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
		u8Delay_Slp_Time=0x00;
		//  AC mode in DeepSleep, wake up system every 120 second
#if (EXT3_WAKE_SUPPORT)
		DeepSleepMode = 0;
#endif
		return (0);
		break;

	case 2:
		return (0);
		break;
	}

	return (0); // For new keil c compiler
}
#endif

#if (DEEP_S3_SUPPORT)
//----------------------------------------------------------------------------
//
//----------------------------------------------------------------------------
void Oem_TriggerDS3S3(void)
{
	if (SystemNotDS3)
	{
		return;
	}
	SetPowerSeqStep(SYSTEM_DS3_S3);
}

/*
 * System State : S3 to DS3
 */
void Oem_TriggerS3DS3(void)
{
	if (SystemNotS3)
	{
		return;
	}

	ShutdownCauseFIFO(SC_SystemDS3);    // setup shutdown case
	SetPowerSeqStep(SYSTEM_S3_DS3);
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
	UartMsgEnterSleep();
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

	CGCTRL1R = 0xFF;
	CGCTRL2R = 0xFF;
	CGCTRL3R = 0xFF;
	/*
	 * Set WUC interrupt function
	 */
	ClearAllWUIStatus();
	EnablePowerButtonWakeEvent();
	EnableAdapterWakeEvent();
	EnableLidWakeEvent();
	EnableBatteryWakeEvent();          // 20111101 ++>> need change Battery in pin to GPIO
#if (EC_ELPM_SUPPORT)
	Enable_WakeFromLPM_WAKE_EC();
#endif //EC_ELPM_SUPPORT
#if (ESPI_INTERFACE_SUPPORT)
	//----------------------
	// LPC Interface
	//----------------------
	WUESR4 = BIT2;					// Clear WU42 wakeup status
	WUENR4 |= BIT2; 				// Enable WU42
	ISR0 = Int_WKINTAD; 			// Clear INT5 interrupt flag
	SET_MASK(IER0, Int_WKINTAD);	// Enable INT5
#endif

	if (SystemIsS3||SystemIsDS3)
	{
#if (DEEP_S3_SUPPORT)
	EnableSLP_SUSWakeEvent();    //Slp Sus for S3 / DS3 status change
#endif

#if (EC_S3_ITPD_WAKE_SUPPORT)
		if (uEC_Power_State_Wake.bit.F_EC_TPDWU)
		{
			EnableITPDWakeEvent();
			EnableITPIntWakeEvent();
		}
#endif

#if (EC_S3_KBD_WAKE_SUPPORT)
		if ((uEC_Power_State_Wake.bit.F_EC_AnyKeyWU) || (uPower_Flag2.bit.F_QuickWebMode))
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

#if (IO8013_SUPPORT)
		if (IS_MASK_SET(u8IO_Status0,IO_InitOK))
		{
			IOExtender_IntEnable();
		}
#endif
	}
	else if ((uEC_Power_State_Wake.bit.F_EC_LanWU) || (uEC_Power_State_Wake.bit.F_EC_RtcWU)
#if (HP_TWO_RTC_TIMER)
			 || ((uEC_Power_State_Wake.bit.F_EC_RtcWU_ACOnly) && (uPower_Flag1.bit.F_adapter_in))
#endif
			 || (uEC_Power_State_Wake.bit.F_EC_BTWU) || (uEC_Power_State_Wake.bit.F_EC_IntelDBG))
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
	if (!u8BSTG_Start_Time) // For auto storage mode
	{
		u32_wake_time = 120 * 32;
		u16WakeSet_AutoStorage = 0;
	}
	else
	{
		u16WakeSet_AutoStorage = (AutoStorageMode_Cnt - u8BSTG_Start_Time - 1) * 32;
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
			PLLCTRL = 1;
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
	DisableAdapterWakeEvent();
	DisableLidWakeEvent();
	DisableBatteryWakeEvent();         //  +20111101

#if (EC_ELPM_SUPPORT)
	Disable_WakeFromLPM_WAKE_EC();
#endif //EC_ELPM_SUPPORT

#if (ESPI_INTERFACE_SUPPORT)
	//----------------------
	// LPC Interface
	//----------------------
	if (IS_MASK_CLEAR(ESGCTRL2,ESPIIPG))
	{
		CLEAR_MASK(WUENR4, BIT2);				// Disable WU42
		WUESR4 = BIT2;							// Clear WU42 wakeup status
		CLEAR_MASK(IER0, Int_WKINTAD);			// Disable INT5
		ISR0 = Int_WKINTAD; 					// Clear INT5 interrupt flag
	}
#endif

	if (SystemIsS3||SystemIsDS3)
	{
#if (DEEP_S3_SUPPORT)
	DisableSLP_SUSWakeEvent();
#endif

#if (EC_S3_ITPD_WAKE_SUPPORT)
		if (uEC_Power_State_Wake.bit.F_EC_TPDWU)
		{
			DisableITPDWakeEvent();
			DisableITPIntWakeEvent();
		}
#endif

#if (EC_S3_KBD_WAKE_SUPPORT)
		if ((uEC_Power_State_Wake.bit.F_EC_AnyKeyWU) || (uPower_Flag2.bit.F_QuickWebMode))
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


#if (IO8013_SUPPORT)
		if (IS_MASK_SET(u8IO_Status0,IO_InitOK))
		{
			IOExtender_IntDisable();
		}
#endif
	}
	else if ((uEC_Power_State_Wake.bit.F_EC_LanWU) || (uEC_Power_State_Wake.bit.F_EC_RtcWU)
#if (HP_TWO_RTC_TIMER)
			 || ((uEC_Power_State_Wake.bit.F_EC_RtcWU_ACOnly) && (uPower_Flag1.bit.F_adapter_in))
#endif
			 || (uEC_Power_State_Wake.bit.F_EC_BTWU) || (uEC_Power_State_Wake.bit.F_EC_IntelDBG))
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

		if (!uEVT_MGR_Status.bit.F_evt_lid) // LID open
		{
			PowerOffClearTPPendingData();
			uSys_Wake_Source.bit.F_LID_Wake=1;
			PulseSBPowerButton();
		}
	}

	if (SystemIsS3||SystemIsDS3)
	{
#if (EC_S3_ITPD_WAKE_SUPPORT)
		if (uEC_Power_State_Wake.bit.F_EC_TPDWU)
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

/*
 * EC auto power on function
 */
void CheckAutoS5S0(void)
{
	if (u8EC_WDT_Reset)
	{
		u8EC_WDT_Reset = 0;
		SetDelayDoPowerSeqTime(1000);
		u8System_Pwr_State = SYSTEM_EC_WDTRST;
#if HP_PLN_SUPPORT
		NVMe_SSD_PLN_Mode(pln_Mode_wdrst);
#endif
#ifdef UART_DEBUG
		UartMsgPwrStateChg();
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
		if ((uPower_Flag1.bit.F_AC_Power_In)||(uBAT1_Status.bit.F_bat_in))
		{
			if (BRAM[63]==0x55)
			{
				BRAM[63]=0x00;
				CLEAR_MASK(KBHISR,SYSF);
				Ccb42_SYS_FLAG=0;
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
		&& (!uEVT_MGR_Status.bit.F_evt_lid)
		&& ((u8bBAT1_Rsoc > u8BAT_S3Wake_Cap) && (uBAT1_Misc3.bit.F_BAT_TYPE_Valid))
		&& (!CheckSystemAdpTooSmall_PWR_ON())
		&& (ubSys_Misc2.bit.F_ACINAutoPowerOn)
		&& (uMplt_Misc.bit.F_SKU_6U))
	{
		if (uPowerSeq_Flag.bit.F_PCH_Power_On)
		{
			PulseSBPowerButton();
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
#if (TouchPad_only)
	PowerOffClearTPPendingData();
#endif
	ResetSCIEvent();
	VOLMUTE_ON();
	uBios_Option_Mode.bit.F_BIOSRecoveryMode=0;
	uBios_Option_Mode.bit.F_BIOSFanFullOn=0;
	uBios_Option_Mode.bit.F_BIOSThrmFAMode=0;
	uSys_Misc1.bit.F_ACPI_OS=0;
	u8CrisisKey_Status_Step = 0x00;
	InitSMBus();
	ClearPCUVariables(0);
	ResetDebugTemperatureVariable();
#ifdef PECI_SUPPORT
	PECI_SetFunctionDelay(PECI_DelayTime);  	// Delay 5sec   // 5000(5000*1ms)
#endif
	CLEAR_MASK(u8Device_Status,TP_ON_Check);
	CLEAR_MASK(u8MPM_Mode,FnKeyScanCode);
	u8TPD_Mode = F_TP_Enable;               	// Default enable touch pad
	u8Touchpad_Mode_Last = u8TPD_Mode;
#ifdef HP_WRITE_PROTECT
	HLPC_WriteProtectEnable0();
	HLPC_WriteProtectEnable1();                 //
	HLPC_WriteProtectEnable2();                 //
	HLPC_WriteProtectEnable3();                 //
#endif
	uPower_Flag2.bit.F_QuickWebMode=0;
	uPower_Flag3.bit.F_EC_QuickWeb_On=0;
	CLEAR_MASK(u8GSensor_Status,GS_MotionState);
	uSys_Misc1.bit.F_AMDInitOK=0;
	uSys_Misc1.bit.F_InitAMDVGA=0;
	u8Mfg_Charge_Flow &= 0x0F;                        // Reset Mfg charge mode
	u8S3_Resume_WA1 = 30;  						// when ACPI mode after 30sec(1sec*30)
	u8S3_Resume_WA2 = 180; 						// just check with 30+180sec=210sec.
	u8S3_Resume_WA3 = 6;
	uSys_Wake_Source.byte = 0;
	uKBTPD_Misc2.bit.F_TPDSendOK=0;

	if (u8BIOS_SerrLED == 0)
	{
		u8Sys_Err_Led = 0;
		u8CPU_Present_Count = 15;
	}

	u8BAT_Critical_Time = 0;
	u8Bat_Critical_Action.byte = 0;

	if (u8Sleep_Type !=0x03)
	{
		/* If system status is not resume form S3!! */
		if ((uSYS_Model.bit.F_OOBE_Sta) ||  (uSYS_Flag.bit.F_OOBE_KBDLedSta))
		{
			/* if keep in OOBE status then clear OOBE flag first!! */
			uSYS_Model.bit.F_OOBE_Sta=0;
			uSYS_Flag.bit.F_OOBE_KBDLedSta=0;
			/* Change backlit stauts to default off mode!! */
			//u8KBLed_Status = KBBL_OFF;
		}
		else
		{
			u8KBLed_Timer = 0;
			CLEAR_MASK(u8KBLed_Event,KB_BL_OFF_BY_Timeout);
			CLEAR_MASK(u8KBLed_Event,TP_work_onoff);	// clear kacklit timeout counter!!
			//Restore_2C18_KBLED_Status();
		}
	}

	uPlatform_Misc.bit.F_DPTF_DrvInst=0;
	uPlatform_Misc.bit.F_Button_DrvInst=0;
	uHP_WMI0.bit.F_SensorAct1=0;
	uHP_WMI0.bit.F_SensorAct2=0;
	CLEAR_MASK(u8AMP_State,AMP_StartupMono);

#if (UCSI_SUPPORT)
	UcsiInit(UCSI_Data);
#endif
	uGPU_Event.bit.F_NeedDelayQ46=1;
	uGPU_Event.bit.F_AlreadySendQ75=0;

#if (ITEMCU_UPDATE_SUPPORT)
	uSYS_Flag.bit.F_McuupdateDone=0;
	uSYS_Flag.bit.F_McuupdateFail=0;
#endif
	uBios_Option_Mode.bit.F_BIOS_Debug=0;
	u8BIOS_Menu_HotKey=0;

#if (HP_BLT_SUPPORT)
	if (u8Sleep_Type != 0x03)
	{
		// If system status is not resume form S3!!
		BatteryAlertMessage();
	}
#endif

#ifdef UART_DEBUG
	UartMsgLpcRst();
#endif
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

	if (u16Do_PwrSeq_Dbg!=0x00)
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

#if (DEEP_S3_SUPPORT)
	case SYSTEM_S3:
		if (Read_SLP_SUS())
		{
			Oem_TriggerS3DS3();
		}
		else
		{
			CheckPowerState();
		}

		break;

	case SYSTEM_DS3:
		if (!Read_SLP_SUS())
		{
			Oem_TriggerDS3S3();
		}
		else
		{
			CheckPowerState();
		}

		break;
#else
	case SYSTEM_S3:
		CheckPowerState();
		break;
#endif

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

	case SYSTEM_S5_pG3:
		PWRSEQ_RamDebug(0x59);
		Oem_PwrSequence(asPowerSEQS5pG3,(sizeof(asPowerSEQS5pG3)/sizeof(sPowerSEQ)));
		break;

	case SYSTEM_pG3_S5:
		Oem_PwrSequence(asPowerSEQpG3S5,(sizeof(asPowerSEQpG3S5)/sizeof(sPowerSEQ)));
		break;

	case SYSTEM_S5_S0:
		CheckRTCResetReq();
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

#if (DEEP_S3_SUPPORT)
	case SYSTEM_S3_DS3:
		Oem_PwrSequence(asPowerSEQS3DS3,(sizeof(asPowerSEQS3DS3)/sizeof(sPowerSEQ)));
		break;

	case SYSTEM_DS3_S3:
		Oem_PwrSequence(asPowerSEQDS3S3,(sizeof(asPowerSEQDS3S3)/sizeof(sPowerSEQ)));
		break;
#endif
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
		uHP_2nd_Reset_Time_Flag.byte = 0;
		uHP_2nd_Reset_Time_Flag.bit.SECOND_RESET_TIMER_SET = 1;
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
			uHP_2nd_Reset_Time_Flag.byte = 0;
			uHP_2nd_Reset_Time_Flag.bit.FIRST_RESET_TIMER_SET = 1;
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

/*
 * To assert S.B. power button 300ms
 */
void PulseSBPowerButton(void)
{
	DNBSWON_ON();
	u8PwrBtn_Rel_Time = 30;   // decrease timer base is 10ms total time 300ms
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
	if ((SystemNotDS5) && (uPowerSeq_Flag.bit.F_PCH_Power_On))
	{
		PWRSEQ_RamDebug(0x62);
		SetPowerSeqStep(SYSTEM_S5_pG3);
	}
}

#if (EC_S3_FASTBOOT_SUPPORT)
/*
 * The Debug function of waking up from S3.
*/
void S3FastTestFunc(void)
{
	if (SystemIsS3||SystemIsDS3)
	{
		if (u16Do_PwrSeq_Dbg==0x00)
		{
			PulseSBPowerButton();
		}
	}
}
#endif

#if (EC_S4S5_FASTBOOT_SUPPORT)
/*
 * The Debug function of waking up from S4 or S5.
 */
void S4S5FastTestFunc(void)
{
	if (SystemIsS5 || SystemIsS4 || SystemIsDS5)
	{
		if (u16Do_PwrSeq_Dbg==0x00)
		{
			if (uPowerSeq_Flag.bit.F_PCH_Power_On)
			{
				PulseSBPowerButton();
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
void QEventDebugFunc(void)
{
	if (u8QEvent_Debug!=0x00)
	{
		ECQEvent(u8QEvent_Debug, SCIMODE_NORMAL);
		u8QEvent_Debug=0x00;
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
void Check_S3WakeDlyEvt(void)
{
	if (u8BAT1_S3Wake_Delay_Time != 0)
	{
		u8BAT1_S3Wake_Delay_Time--;

		if (u8BAT1_S3Wake_Delay_Time == 0)
		{
			ECQEvent(Q_S3WAKE_DLY_EVENT, SCIMODE_NORMAL);           // Send this event to notify BIOS to change the battery SOC.
			uBAT1_Status.bit.F_bat_S3_critical=0;
		}
	}
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
void CheckTurnOffS5_ON(void)    // Time base is 1ms
{
	if (u16Dealy_Prime_Off!=0x00)
	{
		if (--u16Dealy_Prime_Off==0x00)
		{
			if ((uEC_Power_State_Wake.bit.F_EC_LanWU) || (uEC_Power_State_Wake.bit.F_EC_RtcWU)
#if (HP_TWO_RTC_TIMER)
				|| ((uEC_Power_State_Wake.bit.F_EC_RtcWU_ACOnly) && (uPower_Flag1.bit.F_adapter_in))
#endif
				|| (uEC_Power_State_Wake.bit.F_EC_IntelDBG) || (uEC_Power_State_Wake.bit.F_EC_BTWU))
			{
				/* Keep PCH power to wakeup system */
			}
			else
			{
				if ((SystemNotDS5) && (uPowerSeq_Flag.bit.F_PCH_Power_On))
				{
					PWRSEQ_RamDebug(0x61);
					SetPowerSeqStep(SYSTEM_S5_pG3);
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
	PCI_SERR_Ctrl()=OUTPUT;
	PCI_SERR_ON();
	DelayXms(10);
	PCI_SERR_OFF();
	PCI_SERR_Ctrl()=INPUT;
}

// 20111024 for BIOS test ++>>
void ResetSystem(void)
{
	//u8ShutDown_Cause = 0x06;
	ShutdownCauseFIFO(0x06);
	Oem_DoTriggerS0S5(SC_WDTReset, TurnOffRVCC);
	Delay1MS(200);
	Delay1MS(200);
	Delay1MS(200);
	Delay1MS(200);
	Delay1MS(200);
	u8EC_Auto_Power_On = 1;
}

/*
 * SystemWatchdogTimer at 100ms timer
 * To monitor the system watchdog timer and restart system.
 */
void SystemWatchdogTimer(void)
{
	/* software watchdog for system power up */
	if (((!uPower_Flag1.bit.F_power_on)) || (u8CrisisKey_Status != 0) || (u8WDT_100ms == 0))
	{
		u8WDT_100ms = 0;
	}
	else
	{
		/* power up again to work around for system hangup */
		if (((--u8WDT_100ms) == 0)&&(!uPower_Flag3.bit.F_RESUME_S3))
		{
			ResetSystem();
		}
	}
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
 * 	3. CPU PROCHOT Enable and keep u16Thm_Lid_Prochot_S4_Time time : System enter hibernation
 * 	4. CPU PROCHOT Enable and keep u16Thm_Lid_Prochot_S5_Time time : System shutdown
 */
void ThermistorHibernation(void)
{
	if (!uBios_Option_Mode.bit.F_BIOSThrmFAMode)
	{
		if (uEVT_MGR_Status.bit.F_evt_lid)
		{

			if ((u8Thm_Lid_Prochot_On != 0) && (u8Thm_Lid_Prochot_Off != 0))
			{
				if (u8Thermistor1_Temp >= u8Thm_Lid_Prochot_On)
				{
					/*
					 * if use Prochot GPIO to reduce performance!!
					 */
					SET_MASK(u8CPU_Prochot_Cause,Thermistor_Hot_Occur);
					//--------------------------------------------
					// if use Prochot Duty to reduce performance!!
					//--------------------------------------------
					//CPU_PROCHOT_Duty_Buf[Thermistor_Buffer_Index] = 200;
				}
				else if (u8Thermistor1_Temp <= u8Thm_Lid_Prochot_Off)
				{
					//--------------------------------------------
					// if use Prochot GPIO to reduce performance!!
					//--------------------------------------------
					CLEAR_MASK(u8CPU_Prochot_Cause,Thermistor_Hot_Occur);
					//--------------------------------------------
					// if use Prochot Duty to reduce performance!!
					//--------------------------------------------
					//CPU_PROCHOT_Duty_Buf[Thermistor_Buffer_Index] = 0;
				}
			}
		}
		else
		{
			/*
			 * if use Prochot GPIO to reduce performance!!
			 */
			CLEAR_MASK(u8CPU_Prochot_Cause,Thermistor_Hot_Occur);
			//--------------------------------------------
			// if use Prochot Duty to reduce performance!!
			//--------------------------------------------
			//CPU_PROCHOT_Duty_Buf[Thermistor_Buffer_Index] = 0;
		}

		if (u8Thermistor1_Temp >= u8Local_Hot_Temp)
		{
			u8Thmister_Hot_Time++;

			if (u8Thmister_Hot_Time >= 10)                    //Debounce time =1s *10 = 10 seconds
			{
				uSys_Misc1.bit.F_Local2Hot=1;
				u8CPU_AVG_Temp = u8CPU_TjMax;                  // Set CPU temperature to Tj_max to notify system into S4
				u8Thmister_Hot_Time = 0;
			}
		}
		else
		{
			//uSys_Misc1.bit.F_Local2Hot=0;
			u8Thmister_Hot_Time = 0;
		}
	}
	else
	{
		if (u8Thermistor1_Temp >= (u8Local_Hot_Temp+20))
		{
			u8Thmister_Hot_Time++;
			/*
			if (u8Thmister_Hot_Time >= 10)                    //Debounce time =1s *10 = 10 seconds
			{
				uSys_Misc1.bit.F_Local2Hot=1;
				u8CPU_AVG_Temp = u8CPU_TjMax;                  // Set CPU temperature to Tj_max to notify system into S4
				u8Thmister_Hot_Time=0;
			}
			*/
		}
		else
		{
			//	uSys_Misc1.bit.F_Local2Hot=0;
			u8Thmister_Hot_Time=0;
		}
	}
}
#endif


#if (IEC62368_SUPPORT)
#if (IEC62368_S4_SUPPORT)
void Thermistor62368Protection_Enter_S4(void)
{
	if (u8System_Pwr_State == SYSTEM_S0)
	{
		if (uFan_Flag.bit.F_FanIsError)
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

		if ((u8Thermistor2_temp >= 63) && (u8StillFan_ErrorCount >= StillFanErrorCNT_MAX))
		{
			u8OCP_Thm_Abnormal_Time++;

			if (u8OCP_Thm_Abnormal_Time >= 5)
			{
				u8CPU_AVG_Temp = u8CPU_TjMax;                // Set CPU temperature to Tj_max to notify system into S4
				ubRtm_Event.bit.F_Cpu2Hot=1;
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
void Thermistor62368Protection(void)
{
	if ((u8Board_Id != RPL_CPU_RTK_PD_UMA) && (u8Board_Id != RPL_CPU_CC_LOGIC_UMA))
	{
		return;
	}


	if (!uBios_Option_Mode.bit.F_BIOSThrmFAMode)
	{
		// 62368 for 28W CPU
		if ((u8Thermistor2_temp > 63) && (u16Other_Watt > 2500) && (u8bBAT1_Rsoc < 12))
		{
			u8OCP_Thm_On_Time++;

			if (u8OCP_Thm_On_Time >= 5)
			{
				uSys_Misc1.bit.F_Thrm_62368=1;
				SET_MASK(u8CPU_Prochot_Cause,Safety_62368);
			}
		}
		else
		{
			u8OCP_Thm_On_Time = 0;
		}

		if ((u8Thermistor2_temp < 60) && (u16Other_Watt < 2500) && (u8bBAT1_Rsoc > 12))
		{
			u8OCP_Thm_Off_Time++;

			if (u8OCP_Thm_Off_Time >= 5)
			{
				uSys_Misc1.bit.F_Thrm_62368=0;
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
				if ((u8Thermistor2_temp > 64) && (u16Other_Watt > 2000) && (u8bBAT1_Rsoc <= 20))
				{
					u8OCP_Thm_On_Time++;

					if (u8OCP_Thm_On_Time >=8)
					{
						uSys_Misc1.bit.F_Thrm_62368=1;
					}
				}
				else
				{
					u8OCP_Thm_On_Time = 0;
				}

				if ((u8Thermistor2_temp < 60) && (u16Other_Watt < 2000))
				{
					u8OCP_Thm_Off_Time++;

					if (u8OCP_Thm_Off_Time >=8)
					{
						uSys_Misc1.bit.F_Thrm_62368=0;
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
		USBPW_ON_HI();
		USB_CTRL2_HI();
#if (EC_USBD_DYNAMIC_CHARGE)
		TYPEA_SEL_LO(); // ILIM_SEL as High
#endif
#if (CC_LOGIC_SUPPORT)
		EC_TYPEC_CHG_ON();
		EC_TYPEC_CHG_HI_ON();
#endif
	}
	else if (mode == USBMode_OFF)
	{
		USBPW_ON_LO();
		USB_CTRL2_LO();
#if (EC_USBD_DYNAMIC_CHARGE)
		TYPEA_SEL_LO();// ILIM_SEL as High
#endif
#if (CC_LOGIC_SUPPORT)
		EC_TYPEC_CHG_OFF();
		EC_TYPEC_CHG_HI_OFF();
#endif
	}
	else if (mode == USBMode_DCPAUTO)
	{
		// USB type-A did NOT support BC1.2 charge!!
		//USBPW_ON_HI();
		USBPW_ON_LO();
		USB_CTRL2_LO();
#if (EC_USBD_DYNAMIC_CHARGE)
		TYPEA_SEL_LO();// ILIM_SEL as High
#endif
#if (CC_LOGIC_SUPPORT)
		EC_TYPEC_CHG_ON();
		EC_TYPEC_CHG_HI_ON();
#endif
	}
	else if (mode == USBMode_DCPWAKE)
	{
		USBPW_ON_HI();
		USB_CTRL2_HI();
#if (EC_USBD_DYNAMIC_CHARGE)
		TYPEA_SEL_LO();// ILIM_SEL as High
#endif
#if (CC_LOGIC_SUPPORT)
		EC_TYPEC_CHG_ON();
		EC_TYPEC_CHG_HI_ON();
#endif
	}

#if (EC_USBD_DYNAMIC_CHARGE)
	else if (mode == USBMode_SDP2)
	{
		USBPW_ON_HI();
		USB_CTRL2_HI();
		TYPEA_SEL_HI();// ILIM_SEL as Low
	}

#endif
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & TI_PD))

	if (System_Pd_type == TI_PD)
	{
		if (mode == USBMode_OFF)
		{
			if (!uEC_Power_State_Wake.bit.F_EC_AutoMation)
			{
				asPDDataS[PD_Port1].BC12_Status.field.SetPortRole = PD_PORT_SINK;
#if (PD_PortAll >= 2)
				asPDDataS[PD_Port2].BC12_Status.field.SetPortRole = PD_PORT_SINK;
#endif
			}
		}
		else
		{
			if ((u8bBAT1_Rsoc <= USBMode_OFF_RSOC)&&(IS_MASK_SET(asPDDataS[PD_Port1].Status3,Pd_PowerSource))&&(SystemNotS0))
			{
			}
			else
			{
				asPDDataS[PD_Port1].BC12_Status.field.SetPortRole = PD_PORT_DRP;
			}

#if (PD_PortAll >= 2)

			// When PD port is power source, it's don't need to switch.
			// To avoid power drop by re-detect.
			if ((u8bBAT1_Rsoc <= USBMode_OFF_RSOC)&&(IS_MASK_SET(asPDDataS[PD_Port2].Status3,Pd_PowerSource))&&(SystemNotS0))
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

		if ((u8Sys_Usb_Mode != mode) && IS_MASK_VAL(asPDDataS[PD_Port1].Status0,PdRunInNormal+PdRunInit))
		{
			u8Sys_Usb_Mode = mode;
			Oem_Pd_usb_port_power_ctrl(PD_Port1);
		}

#endif
#if (PD_PortAll >= 2)

		if ((u8Sys_Usb_Mode != mode) && IS_MASK_VAL(asPDDataS[PD_Port1].Status0,PdRunInNormal+PdRunInit) && IS_MASK_SETS(asPDDataS[PD_Port2].Status0,PdRunInNormal+PdRunInit))
		{
			u8Sys_Usb_Mode = mode;
			Oem_Pd_usb_port_power_ctrl(PD_Port1);
			Oem_Pd_usb_port_power_ctrl(PD_Port2);
		}

#endif
	}

#endif
}

void OEM_MonitorUSBPS(void)
{
	if (SystemIsDS3||SystemIsS3||SystemIsS4||SystemIsS5|| SystemIsDS5)
	{
		if (SystemIsDS3||SystemIsS3)            // if OS enter S3
		{
			S55V_ON();

			if (uPower_Flag1.bit.F_adapter_in)
			{
				// AC mode
				if (uSYS_Model.bit.USBCharge_En)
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
				// DC Mode
				if ((u8bBAT1_Rsoc <= USBMode_OFF_RSOC))
				{
					OEM_USBPS_CONTROL(USBMode_OFF);
				}
				else
				{
					if (uSYS_Model.bit.USBCharge_En)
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
		else                        // OS enter S4/S5
		{
			if (uPower_Flag1.bit.F_adapter_in)
			{
				// AC mode
				if (uSYS_Model.bit.USBCharge_En)
				{
					if (!Read_S55V())
					{
						USBPW_ON_LO();
						S55V_ON();
						DelayXms(5);
						USBPW_ON_HI();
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
				// DC Mode
				if ((u8bBAT1_Rsoc <= USBMode_OFF_RSOC))
				{
					OEM_USBPS_CONTROL(USBMode_OFF);
				}
				else
				{
					if (uSYS_Model.bit.USBCharge_En)
					{
						if (!Read_S55V())   //if 3VS5 have power then keep 5VS5 power
						{
							USBPW_ON_LO();
							S55V_ON();
							DelayXms(5);
							USBPW_ON_HI();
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





void UnexpectedShutdown_wD(void)
{
	if (SystemIsS5)
	{
		if (uMcpp_Wa.bit.F_S5AutoPoweron)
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
#if (Support_HP_ALT_MODE && !(Support_PD_Charger))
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
 * CPU PROCHOT manager -
 * - select max duty to control PROHOT
 */
void CPU_Prochot_Check(void)
{
#if Support_DutyProchot
	UINT8 Index;
	//--------------------------------------------
	// if use Prochot Duty to reduce performance!!
	//--------------------------------------------
	u8CPU_Prochot_Duty = CPU_PROCHOT_Duty_Buf[CPU_OCP_Buffer_Index];

	for (Index=1; Index<8; Index++)
	{
		if (u8CPU_Prochot_Duty < CPU_PROCHOT_Duty_Buf[Index])
		{
			u8CPU_Prochot_Duty = CPU_PROCHOT_Duty_Buf[Index];
		}
	}

#if (IEC62368_SUPPORT)

	if (IS_MASK_SET(uSYS_Flag, Thrm_62368))
	{
		if (u8CPU_Prochot_Duty < 200)
		{
			u8CPU_Prochot_Duty = 200;
		}
	}

#endif

	if (Prochot_PWM != u8CPU_Prochot_Duty)
	{
		Prochot_PWM = u8CPU_Prochot_Duty;
	}

#else

	/*
	 * if use Prochot GPIO to reduce performance!!
	 */
	if (u8CPU_Prochot_Cause !=0)
	{
		PCH_PROCHOT_ON();
	}
	else
	{
		PCH_PROCHOT_OFF();
	}

#endif
}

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
		EnableECWaitTimer(50);

		_nop_();
		_nop_();
		_nop_();
		_nop_();


		while ((CheckECWaitTimerOveflow()==T_EC_WAIT_TIMER_NOF) && (IS_MASK_SET(GPDRD,BIT0))); // check SLP_S4 or time-out

		StopECWaitTimer();


		if (IS_MASK_CLEAR(GPDRD,BIT0))  // check SLP_S4 is low
		{
			break;
		}
	}

	if (IS_MASK_CLEAR(GPDRD,BIT0))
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
		UartMsgPwrStateChg();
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
		if (u8Host_CS_Flag)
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
					CLEAT_MASK(u8Shutter_Control,cam_resend);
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
				uSYS_Flag.bit.F_Camers_Status=0;

				if (IS_MASK_SET(GCR34,SHUTTER_STAT))
				{
					SET_MASK(u8Shutter_Control,cam_off);
					uSYS_Flag.bit.F_Camers_Status=1;
				}

				ECQEvent(Q_CAMERA_STATUS_CHANGE, SCIMODE_NORMAL);

				//CLEAR_MASK(GCR34,CAMINCTL);
				//u8Shutter_Gatting_Time = 30;
				if (IS_MASK_SET(u8MPM_Mode,FnKeyScanCode)) //Fn right key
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


void DisablePowerButton(void)
{
	switch(u8BIOS_Cmd)
	{
	case 0x5E :
		/* for BIOS flash process need turn on Fan to avoid thermal shutdown!! */
		uBios_Option_Mode.bit.F_BIOSThrmFAMode=1;
		uBios_Option_Mode.bit.F_BIOSFanFullOn=1;
		DNBSWON_OFF();
		/* initialize counter, Counter size: Word */
		u16PSW_Timer = T_PSWOFF;
		break;

	case 0x00 :
		uBios_Option_Mode.bit.F_BIOSThrmFAMode=0;
		uBios_Option_Mode.bit.F_BIOSFanFullOn=0;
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
			UartMsgPwrSeqStep(u8Power_Seq_Step);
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
				UartMsgPwrSeqStep(u8Power_Seq_Step);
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
