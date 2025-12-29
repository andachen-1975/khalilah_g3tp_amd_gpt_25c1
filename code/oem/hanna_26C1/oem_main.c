/*
 * TITLE: OEM_MAIN.C - oem main function code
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

void DelayTask1ms(void);
void DelayTask5ms(void);
void DelayTask10ms(void);
void DelayTask100ms(void);
void DelayTask500ms(void);
void DelayTask1Sec(void);

/*
 * Local Parameter Process Definition
 */

/*
 * Local Parameter Definition
 */
#define DEBUG_TIMESRV             	FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_TIMESRV)
	#define SERV_RamDebug(x) RamDebug(x)
#else
	#define SERV_RamDebug(x) {}
#endif

#if (DEF_HOOK_FUNCTION_WITH_SERVICE_1MS)
/*
 *  The hook function for "service_1mS()"
 *  parameter :	none
 *  return : none
 */
void Hook_Service_1ms(void)
{
}
#endif

/*
 *
 */
void service_routine_after_any_event(void)
{
}


/*
 * Hook 1ms events
 * EventId is 0 ~ 9 cycle
 */
extern void Test_host_Pd_tunnel(void);
void Hook_Timer1msEvent(UINT8 EventId)
{
#ifdef HP_CONNECTEDSTANDBY

	if (u8HOST_CS_FLAG && ExternalTimerIRQ)
	{
		service_CsSpecial1ms();
		return;
	}
	else
	{
		ExternalTimerIRQ = 0;
	}

#endif
	/* polling system event */
	EventManager(EventId);
	/* system power control */
	SystemStateManager();
#if (MAILBOX_RW_ECRAM)
	/* mailbox control */
	HandleMailBox_1ms();
#endif
#if ((TYPEC_PD_SUPPORT) || (I2C_TRANSFER_TUNNEL_SUPPORT))
	/* test PD flash tunnel function */
	//Test_host_Pd_tunnel();
	/* PD flash tunnel function */
	handle_i2c_tunnel();
#endif
#if(MMIO_ECRAM_SUPPORT)
	/* enable use MMIO interface to read/write EC RAM */
	Handle_MM_ECRAM();
#endif
	/* Hook delay task */
	DelayTask1ms();
#if (EC_EXTWD_SUPPORT)
	ResetExternalWDT();
#endif
#if (ESPI_INTERFACE_SUPPORT)
	//-------------------------------------------------------------------------
	// eSPI Interface Control
	//-------------------------------------------------------------------------
	//EC_Chk_eSPI_BootLoad();

	if (IS_RSMRST_HI())
	{
		//Process_eSPI_OOB_Data();
		//EC_ACK_eSPI_SUS_WARN();
		EC_ACK_eSPI_Reset();
	}

	if (SystemIsS0)
	{
#if (VW_PLTRST_SUPPORT)
		EC_Chk_eSPI_Pltrst();
#endif
#if (PLATFORM_ID == AMD_PLATFORM)
		ApuEspiSocInZx();				/* ENABLE : need run time update status */
#endif
	}

#endif
#ifdef PWRSW_8S_HWRST_SUPPORT

	if (u8BIOS_CMD == 0x5E)
	{
		SET_MASK(GCR9, BIT2);	/* reset PWSW1EN2 */
	}

	/* monitor LID_EC pin if low, it mean's LID is close
	 * that need disable HW power button WDT to avoid power button to reset system!! */
#if (DISABLE_PWRBTNRST_BY_LID)

	if (Read_LID())
	{
		SET_MASK(GCR9, BIT2);	/* reset PWSW1EN2 */
	}

#endif
#endif
#ifdef SMBUS_CENTER_SUPPORT
	SMBusCenter();
#endif
#if (EXTEND_KEYBOARD_FROM_GPIO)
	IOKey_Service();
#endif
#if ((IO8013_SUPPORT) || (IO830x_SUPPORT))
	IOExtender_Service();
#endif
#if (TYPEC_PD_SUPPORT)
	oem_pd_1ms();
#endif
}

/*
 * 1ms time delay Task
 */
void DelayTask1ms(void)
{
	if (u8SBC_Step_Delay!=0)
	{
		u8SBC_Step_Delay--;
	}

#ifdef PECI_SUPPORT

	if (SystemIsS0)
	{
		if (u16PECI_Task_Time!=0x00)
		{
			u16PECI_Task_Time--;
		}
	}

#endif
	SynchronizePeakShiftTime();
	/*
	 * AMD Renoir SB power button event timing sample scale max is 20ms,
	 * So need change SB power button counter timing to 1ms period
	 */
	CheckSBPowerButton();
}

/*
 * Hook 5ms events
 */
void Hook_Timer5msEvent(void)
{
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE
	peci_center();
#endif
	/* system S3 touchpad wakeup control */
	Monitor_S3_WakeSource();
#if 0

	if (SystemIsS0)
	{
		/* monitor AC System Power Manager */
		SystemPowerManager();
	}

#endif
#ifdef PECI_SUPPORT

	if (u16PECI_Task_Time==0x00)
	{
		/* PECI control */
		PECI_PowerCtrlCenter();
	}

#ifdef PM3_SUPPORT

	if (SystemIsS0)
	{
		if (u16PECI_Task_Time==0x00)
		{
			/* PM3 command */
			PECI_SendBufferData();
		}
	}

#endif	/*PM3_SUPPORT*/
#endif	/*PECI_SUPPORT*/
#if (EC_PORT_80H_DEBUG)
	/* 80 port debug(smbus) */
	EC80PortDebugShowNumber();
#endif

	if ((SystemIsS0) && IS_MASK_SET(u8SYS_MISC1,dgpu_en))
	{
		/* VGA GC6 control */
		Check_GC6_Status();
	}

#if (EC_USB_CHARGER)
	/* update for usb power share */
	OEM_MonitorUSBPS();
#endif
#if (CC_LOGIC_SUPPORT)

	if (System_Pd_type == NONE_PD)
	{
		Check_F_CC_POLARITY(); /* CC control (no PD) */
	}

#endif
#ifdef HP_CONNECTEDSTANDBY
	/* connnect standby enter */
	CS_User_Absent();
#endif /*HP_CONNECTEDSTANDBY*/

	if ((SystemIsS0) && (!u8HOST_CS_FLAG))
	{
#ifndef SUP_DISABLE_CPU_PROCHOT
		/* CPU prochot control */
		CPU_Prochot_Check();
#endif
		/* GPU prochot control */
		GPU_Prochot_Check();
		// #if 0 //(PLATFORM_ID == INTEL_PLATFORM)
		//		gpu_get_dx_state();						// D notify workaround
		// #endif
	}

#ifdef AMD_STT_V20
	apml_mailbox_runtime_service();
#endif
	/* 5 ms timer task */
	DelayTask5ms();
}

/*
 * 5ms delay task
 */
void DelayTask5ms(void)
{
#if (HP_4ZONE_ANIMATION_26C1)

	if (u8KBA_WMI_Timeout_Cnt)
	{
		u8KBA_WMI_Timeout_Cnt--;

		if (u8KBA_WMI_Timeout_Cnt == 0)
		{
			LED_Run_Mode = u8KBA_EC_Next_Mode;
			Previous_LED_Run_Mode = u8KBA_EC_Next_Mode;
		}
	}

#endif
}


void Hook_Timer5msEventB(void)
{
#if (TYPEC_PD_SUPPORT)
	oem_pd_5ms();
#endif
}
/*
 * Hook 10ms events
 */
void Hook_Timer10msEventA(void)		// [CHECKED]
{
#ifdef PECI_OVER_ESPI_SUPPORT
	/* Leo20230426  */
#ifndef PECI_OVER_ESPI_INTERRUPT_MODE
#if 0
	OOB_Wait_PUT_OOB();
#endif
#endif
#endif
#if (EC_ADC_SUPPORT)
	ScanAdcFixChannel1();
#endif
#if (CHARGER_NVDC_SUPPORT)
	NVDC_Ctrl();
#endif
#if (BAT_CSP_SUPPORT)
	/* read Battery CSP (Cell Swelling Prevention) data for WMI */
	GetBatCSPExtInfo();
#endif
	DelayTask10ms();
#if (TYPEC_PD_SUPPORT)
	oem_pd_10ms_A();
#endif
#ifdef HP_GAMING_EXT_MCU_KEYBOARD
	MCUKeyboard_main();
	MCUKBRepeat_event();
#endif
#if (PMIC_FW_UPDATE)
	pmic_handler();
#endif
#if (HP_4ZONE_ANIMATION_26C1)
	GamingMain();
#endif
}

/*
 * 10ms delay task event
 */
void DelayTask10ms(void)
{
#if (OCP_DPL1_SUPPORT)

	if (SystemIsS0)
	{
		if (u8DPL1_Debounce_Count != 0)
		{
			u8DPL1_Debounce_Count--;
		}
	}

#endif
#ifdef HP_ACTION_KEY
	ProcessWinKeyBreakScanCode();
#endif
#if (HP_PC_BEEPSOUND_SUPPORT)

	if (PC_Beep_Duration)
	{
		PC_Beep_Duration--;

		if (!PC_Beep_Duration)
		{
			PC_Beep_PWM_OFF();
		}
	}

#endif //HP_PC_BEEPSOUND_SUPPORT
#if (HP_KB_BL_HOTKEY_25C1)

	if (u8Notify_OGH_Delay_Time)
	{
		u8Notify_OGH_Delay_Time--;

		if (!u8Notify_OGH_Delay_Time)
		{
			ECQEvent(Q_KB_BRIGHTNESS_STATUS, SCIMODE_NORMAL);
		}
	}

#endif
#if (HP_PD_UCSI_MSG_SUPPORT)

	if (pd_battery_update_done.U8_update_done[0] && PdBattery.Ucsi.raw[0].DelayCount)
	{
		PdBattery.Ucsi.raw[0].DelayCount--;
	}

#if (PD_PortAll >= 2)

	if (pd_battery_update_done.U8_update_done[1] && PdBattery.Ucsi.raw[1].DelayCount)
	{
		PdBattery.Ucsi.raw[1].DelayCount--;
	}

#endif

	if (pd_battery_Reboot_delay)
	{
		pd_battery_Reboot_delay--;
	}

#endif
}

/*
 * Hook 10ms events
 */
void Hook_Timer10msEventB(void)		// [CHECKED]
{
#if (HP_4ZONE_PWRON_ANIMATION)
	FourZoneLed_SpecialCtrlT10ms();
#endif
#if (EC_ADC_SUPPORT)
	ScanAdcFixChannel2();
#endif

	if (SystemIsS0)
	{
		//#if (HP_OMEN_KB_BL_ANIMATION)
		//		KBLedDrvManagerT100ms();
		//#endif
#if (HP_4ZONE_ANIMATION_26C1)
		Service_Led_Main_Func();
#endif
#if (EC_QEVENT_DEBUG)
		/* Qevent debug */
		QEventDebugFunc();
#endif
		AmdSystemPowerStateManager();	/* DPLx state update in AMD platform */
		/* monitor AC System Power Manager */
		/* Move to 10ms for GN22 */
		SystemPowerManager();
	}

	if (SystemIsS0 || SystemIsS5S0)
	{
#ifdef HP_FPS_SUPPORT
		Monitor_FPR_OS_State();
#endif
	}

	/* control TP/TS enable/disable */
	ECControlTP();
#if (SUPPORT_SHUTTERCAM)
	/* shutter cammer control */
	Oem_CamCtrl();
#endif
	Check_2C18_KBLED_Status();
#if (TYPEC_PD_SUPPORT)
	oem_pd_10ms_B();
#endif
#ifdef UART_DEBUG
	Uart_Center();
#endif
}

/*
 * Hook 20ms events
 */
void Hook_Timer20msEventA(void)		// [CHECKED]
{
}

/*
 * Hook 20ms events
 */
void Hook_Timer20msEventB(void)		// [CHECKED]
{
}

/*
 * Hook 50ms events A
 */
void Hook_Timer50msEventA(void)		// [CHECKED]
{
#if (IR_SENSOR_SUPPORT)

	if (SystemIsS0
			&& IS_MASK_SET(u8Thermal_Flag, IRSensorInitOK)
			&& IS_MASK_CLEAR(u8Thermal_Flag, ThermStopService)
			&& (u8Thermal_Id == Use_IR_Sensor))
	{
		OST_IR_Sensor_Service();
	}

#endif
#if (LIGHTING_CONTROL)

	//if (SystemIsS0 && (u8IR_Init_Proc != Init_Start) && (LED_Init != Init_Done))
	if (SystemIsS0 && (LED_Init != Init_Done))
	{
		KB_BL_4ZoneAddrScanT50ms();
	}

#endif
}

/*
 * Hook 50ms events B
 */
void Hook_Timer50msEventB(void)		// [CHECKED]
{
#ifdef HP_4ZONE_COLOR_TUNING

	if (IS_MASK_SET(u8IdTune4zStatus, ID_TUNE_4Z_EN))
	{
		LedWmiMode4Pattern(u8IdTune4zBrightness);
	}

#endif
}

/*
 * Hook 50ms events C
 */
void Hook_Timer50msEventC(void)		// [CHECKED]
{
#if (EC_RTC_TIMER_SUPPORT)
	/* RTC timer counter */
	RtcTimeCounter();
#endif
}

/*
 * Hook 100ms events A
 */
void Hook_Timer100msEventA(void)	// [CHECKED]
{
#if (BAT_CHARGER_SUPPORT)
	/* battery first time read data */
	PollBat1IdentifyData();
#endif
#ifdef HP_GSENSOR
	GetGSensorInformation();
#endif
#if (EC_LED_SUPPORT)
	SystemLedManager();
#endif
#if ((TYPEC_PD_SUPPORT) && (I2C_TRANSFER_TUNNEL_SUPPORT))
	PDFWupdateReset();
#endif
#ifdef SUP_Reload_PLx_Delay_AC
	Reload_PLx_Delay_AC();
#endif
#if (TYPEC_PD_SUPPORT)
	oem_pd_100ms_A();
#endif
}

/*
 * Hook 100ms events B
 */
extern UINT8 check_rt_romdata_exist(void);
void Hook_Timer100msEventB(void)		// [CHECKED]
{
	if (SystemIsS0)
	{
#ifdef AMD_GPU_POWER_CONTROL
		GPU_Power_Control();
#endif
#if ((!HP_4ZONE_ANIMATION_26C1) && (LIGHTING_CONTROL))	//(LIGHTING_CONTROL)
		KBLedDrvManagerT100ms();
#endif
	}

	/* charger IC control */
	ChargerMethod();
	DelayTask100ms();
#if (TYPEC_PD_SUPPORT)
	oem_pd_100ms_B();
#if 1//(Support_HP_ADP_PDO_SELECT)	// NEED TO CHECK 0613
#if (TYPEC_PD_TYPE & TI_PD)
	Hook_CheckActivePDO();
#endif
#endif
#endif
}

/* Hook at 100ms routine */
void DelayTask100ms(void)		// [CHECKED]
{
	EnableKeyboard();
#if (EC_ROM_LOG_SUPPORT)
	CheckSystemResumeSource();
#endif

	/* Delay to keyboard disable */
	if (u8KBDisable_InitCount != 0)
	{
		u8KBDisable_InitCount--;
	}

	SystemPowerInACPlugOut();

	if (SystemIsS0)
	{
		//SystemPowerInACPlugOut();
#if (EC_ACPI_ERR13_RETRY)
		Hook_Acpi_Error_13_WA();
#endif
	}

#ifdef AMD_STT_V20
	apmlPowerLimitUpdate();
#endif
#ifdef SUPPORT_PD_DP_DEVICE_NOTIFY

	if (u8PD_DP_Notify_Delay)
	{
		u8PD_DP_Notify_Delay--;

		if (!u8PD_DP_Notify_Delay)
		{
			ECQEvent(Q_PD_DP_DEVICE, SCIMODE_NORMAL);
		}
	}

#endif
}

/*
 * Hook 100ms events C
 */
void Hook_Timer100msEventC(void)		// [CHECKED]
{
#if (HP_AMD_FAN_POLICY_25C1 || HP_INTEL_FAN_POLICY_25C1)

	if (SystemIsS0 || u8HOST_CS_FLAG)
#else
	if (SystemIsS0 && !u8HOST_CS_FLAG)
#endif
	{
		/* fan control */
		FanManager();
#if (HP_FAN_RUN_TIME_CHECK)
		/* reset fan */
		FanQuickStart();
#endif
	}

	if (SystemIsS0)
	{
		/* for BIOS test. */
		SystemWatchdogTimer();
		/* de-bounce time of hotkey */
		Hook_HotkeyDebounceTime();
		/* HDMI redriver firmware programming manager */
		Anx74xxManager();
#ifdef HP_GAMING_EXT_MCU_KEYBOARD
		//Monitor_MCU_FW_Status();	//check mcu FW whether hang up
#endif
	}

#ifdef HP_GAMING_EXT_MCU_KEYBOARD
#if 0

	if (u8MCU_FW_RST_counter !=0)
	{
		u8MCU_FW_RST_counter--;
		u8MCU_FW_RST_counter = 0;
		u8MCU_FW_counter = 0;
		u8MCU_FW_counter1 = 0;
	}

#endif
#endif
	SystemDleayTimerEvt();
#if (HOST_OBF_WA)
	/* monitor OBF (WA) */
	MonitorHostOBF();
#endif
#if (PD_MUX_ERROR_HANDLING)
	/* PD MUX WA */
	Check_Mux_Reset();
#endif

	/*
	 * Support Hotkey force function.
	 */
	if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin))
	{
		/* ship mode hotkey */
		HotkeyBatShipMode(u8SHP_Control_Hotkey);
	}

#if (SUPPORT_ADAPTER_IN_AUTO_POWER_ON)	// 20240207 added for M1 EC(M1EC) function.
#ifdef SUP_DELAY_ADP_AUTO_ON
	DelayAutoPowerOn();
#endif // (SUP_DELAY_ADP_AUTO_ON)
#endif	// SUPPORT_ADAPTER_IN_AUTO_POWER_ON		// 20240207 added for M1 EC(M1EC) function
}

/*
 * Hook 500ms events A
 */
void Hook_Timer500msEventA(void)
{
#if 0
	BYTE erase_cmd = SPICmd_Erase1KByte;

	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)>CnstFLHCTRL5R_EFlash_Size_256K)
	{
		erase_cmd = SPICmd_Erase4KByte;
	}

	if (u8Steven_Test0)
	{
		switch (u8Steven_Test0)
		{
		case 0xF1:
			memset(SPIBuffer,0,256);
			Mirror_SPITriState();
			Do_SPI_Read_ID();
			break;

		case 0xF2:
			memset(SPIBuffer,0,256);
			Mirror_SPILink();
			Do_SPI_Read_ID();
			break;

		case 0xF3:
			memset(SPIBuffer,0,256);
			Mirror_SPITriState();
			Do_SPI_Read_ID();
			Do_SPI_Read_256Bytes(SPIBuffer,0x000000);
			break;

		case 0xF4:
			memset(SPIBuffer,0,256);
			Mirror_SPILink();
			Do_SPI_Read_ID();
			Do_SPI_Read_256Bytes(SPIBuffer,0x000000);
			break;

		case 0xF5:
			memset(SPIBuffer,0,256);
			Mirror_SPILink();
			Do_SPI_Read_ID();
			Do_SPI_Read_256Bytes(SPIBuffer,0x1000000);
			break;

		case 0xF8:
			memset(SPIBuffer,0,256);
			Mirror_SPITriState();
			Do_SPI_Read_ID();
			Do_SPI_Read_256Bytes(SPIBuffer,0x3f800);
			break;

		case 0xF9:
			memset(SPIBuffer,0,256);
			Mirror_SPITriState();
			Do_SPI_Read_ID();
			Do_SPI_Write_Status(SPIStatus_UnlockAll);
			Do_SPI_Write_Enable();
			Do_SPI_Erase(erase_cmd,0x3f800);
			Do_SPI_Write_Disable();
			break;

		case 0xFa:
			memset(SPIBuffer,0xab,128);
			Mirror_SPITriState();
			Do_SPI_Read_ID();
			Do_SPI_Write_Status(SPIStatus_UnlockAll);
			Do_SPI_Write_Enable();
			Do_SPI_Write_256Bytes(SPIBuffer,0x3f800);
			Do_SPI_Write_Disable();
			break;

		case 0xFb:
			memset(&SPIBuffer[128],0xCC,128);
			Mirror_SPITriState();
			Do_SPI_Read_ID();
			Do_SPI_Write_Status(SPIStatus_UnlockAll);
			SPIBuffer[128] = 0x11;
			Do_SPI_Write_Enable();
			Do_SPI_Write_Byte(&SPIBuffer[128],0x3f880);
			SPIBuffer[128] = 0x22;
			Do_SPI_Write_Enable();
			Do_SPI_Write_Byte(&SPIBuffer[128],0x3f881);
			SPIBuffer[128] = 0x33;
			Do_SPI_Write_Enable();
			Do_SPI_Write_Byte(&SPIBuffer[128],0x3f882);
			SPIBuffer[128] = 0x44;
			Do_SPI_Write_Enable();
			Do_SPI_Write_Byte(&SPIBuffer[128],0x3f89A);
			SPIBuffer[128] = 0x44;
			Do_SPI_Write_Enable();
			Do_SPI_Write_Byte(&SPIBuffer[128],0x3f8D0);
			Do_SPI_Write_Disable();
			break;

		case 0xE0:
			//read eflash
			Mirror_SPITriState();
			M1K_READ(0x00,0x000000,0x000802000,1024);
			break;

		case 0xE1:
			//read ex-flash
			Mirror_SPILink();
			M1K_READ(0x80,0x000000,0x000802000,1024);
			break;

		case 0xE2:
			//read eflash fast
			ECIndirectFastRead(0,0,0,SPI_selection_internal,256,SPIBuffer);
			break;

		default:
			u8Steven_Test0 = 0x00;
			return;
		}

		u8Steven_Test0 = 0xff;
	}

#endif
#if (EC_SLEEP_SUPPORT)

	/* check EC enter sleep mode */
	if (CheckEnterDeepSleep())
	{
		/* EC enter sleep mode setting */
		EnterDeepSleep();
	}

#endif
#ifdef HP_CONNECTEDSTANDBY
	/* EC enter deepdoze */
	ECPowerDownModeManager();
#endif /*HP_CONNECTEDSTANDBY*/
#if ((PLATFORM_ID == INTEL_PLATFORM) && HP_GAMING_MODEL)
	OGH_GPUDxState();
#endif
#if (TYPEC_PD_SUPPORT)
	oem_pd_500ms_A();
#endif
}

/*
 * Hook 500ms events B
 */
void Hook_Timer500msEventB(void)		// [CHECKED]
{
	if (SystemIsS0)
	{
#if (VGA_TEMP_SENSOR_SUPPORT)
		ReadGPUThermalSensor();
#endif
	}

#if (TYPEC_PD_SUPPORT)
	oem_pd_500ms_B();
#endif
}

/*
 * Hook 500ms events C
 */
void Hook_Timer500msEventC(void)		// [CHECKED]
{
	/* 500 ms timer task */
	DelayTask500ms();
#if (TYPEC_PD_SUPPORT)
	oem_pd_500ms_C();
#endif
}

void DelayTask500ms(void)		// [CHECKED]
{
#ifdef HP_CONNECTEDSTANDBY

	if (u8Cs_Exit_SyncRTC && SystemIsS0)
	{
		u8Cs_Exit_SyncRTC--;

		if (!u8Cs_Exit_SyncRTC)
		{
			ECQEvent(Q_UPDATE_RTC, SCIMODE_NORMAL);
			SET_MASK(u8RTC_Misc, EC_RTC_QEventUpdate);
		}
	}

#endif
}

/*
 * Hook 1sec events A
 */
void Hook_Timer1SecEventA(void)		// [CHECKED]
{
#ifdef SUPPORT_RTC_WAKEUP_BY_EC
	BiosRtcRuntimeCheck();
#endif
#ifdef UART_DEBUG
	/* Uart message out */
	TxMsg_1000mS();
#endif
#ifdef BBK_PROTECT_SUPPORT
	/* BBK protect */
	Check_BbkUnLock();
#endif
	/* Fan control by default thermal table when system in MS fn-#5 and fn-#6
	 * EC still control fan speed when temperature over limit when EC wakeup
	 */
#if (HP_AMD_FAN_POLICY_25C1 || HP_INTEL_FAN_POLICY_25C1)

	if (SystemIsS0 || u8HOST_CS_FLAG)
#else
	if (SystemIsS0)
#endif
	{
		/* fan1 RPM control */
		Fan1ThermalManager();
	}

	if (SystemIsS0)
	{
#if (PLATFORM_ID == AMD_PLATFORM)
		SET_MASK(u8SMBus2_Flag1, F_Poll_CPU);
#endif
#ifdef SUPPORT_FAN_CLEAN
		FanReverseCheck();
#endif
	}

#if (HP_BLT_SUPPORT)

	if (u16BAT1_Temp <= T_SMB_15)
	{
		/* make sure if battery temperature is low than 10c, then start to check LTemp flag!! */
		/* battery low temp function */
		BatLowTempBehavior();
	}

#endif
#ifdef PECI_SUPPORT

	if (SystemIsS0)
	{
#if (PECI_RD_DRAM_TEMP)

		if ((u16PECI_Task_Time == 0x00)
				&& ((u8PECI_Power_Step == PECI_Step_Algorithm) || (u8PECI_Power_Step == PECI_Step_Stop)))
		{
			PECI_ReadDRAMTemperature();
		}

#endif

		if (IS_MASK_CLEAR(u8RTM_EVENT, cpu_hot_to_s4)
				&& IS_MASK_CLEAR(u8RTM_EVENT, gpu_hot_to_s4)
				&& IS_MASK_CLEAR(u8RTM_EVENT, bat_hot_to_s4)
				&& IS_MASK_CLEAR(u8RTM_EVENT, stop_smbus)
				&& IS_MASK_CLEAR(u8SYS_MISC1, local_hot_to_s4)
				&& IS_MASK_CLEAR(u8RTM_EVENT, fan_lock_hot_to_s4))
		{
#if (PECI_RD_CPU_TEMP)

			if ((u16PECI_Task_Time == 0x00)
					&&((u8PECI_Power_Step == PECI_Step_Algorithm) || (u8PECI_Power_Step == PECI_Step_Stop)))
			{
				/* Need to read CPU Tjmax */
				if (u8CPU_TjMax == 0x00)
				{
					/* read cpu Tj max function */
					PECI_ReadCPUTJMAX();

					if (u8CPU_TjMax)
					{
#if (AC_TURBO_ALGORITHM)
						SetPECIPowerCtrlStep(PECI_Step_Start);
#endif
					}
				}
				else
				{
					/* Use PECI interface to read cpu temperature */
					PECI_ReadCPUTemp();
				}
			}

#endif
		}
	}

#endif
#if (PLATFORM_ID == AMD_PLATFORM)

	if (SystemIsS0)
	{
		if (IS_MASK_CLEAR(u8RTM_EVENT, cpu_hot_to_s4)
				&& IS_MASK_CLEAR(u8RTM_EVENT, gpu_hot_to_s4)
				&& IS_MASK_CLEAR(u8RTM_EVENT, bat_hot_to_s4)
				&& IS_MASK_CLEAR(u8RTM_EVENT, stop_smbus)
				&& IS_MASK_CLEAR(u8SYS_MISC1, local_hot_to_s4)
				&& IS_MASK_CLEAR(u8RTM_EVENT, fan_lock_hot_to_s4))
		{
			CPUTemperatureAverage(u8CPU_RTL_TEMP);
		}
	}

#endif
#if (BAT_CHARGER_SUPPORT)
	/* Re-charge battery */
	ReChargeBattery();
#ifdef HP_BAT_STORAGE_MODE
	/* battery storage mode function */
	BatStorageModeManager();
#endif
#endif
#if (TYPEC_PD_SUPPORT)
	oem_pd_1Sec_A();
#endif
}

/*
 * Hook 1sec events B
 */
void Hook_Timer1SecEventB(void)		// [CHECKED]
{
	if (SystemIsS0)
	{
		/* read thermal IC polling */
		ReadThermalIC();
		/* monitor GPU temperature */
		GPUTempManager();
		/* Monitor local temperature of thermal sensor */
		MonitorLocalTemprature();
		/* Monitor u8CPU_TEMP */
		MonitorCPUTemprature();
#if (THERMISTER_S4_SUPPORT)
		/* thermal thermistor S4 prochot */
		ThermistorHibernation();
#endif
#if (IEC62368_SUPPORT)
		/* thermal 62368 protect */
		Thermistor62368Protection();
#endif
#ifdef SUP_PROT_NVDC
		Protect_NVDC_Detect();
#endif
#ifdef HWPM_DEFINE_DPLX
		SetCPUPLxSetting();
#endif
		/* Monitor u8CPU_TEMP or u8CORE2_TEMP, if temp 75C, 85C, then issue SCI. */
		TemperaturChangeQevent();
#if (CHARGER_NVDC_SUPPORT)
		Check_NVDC_Disable_Charger();
#endif
#if ((PLATFORM_ID == INTEL_PLATFORM) && HP_GAMING_MODEL)
		GPUTemp_DPL1_Setting();
#endif
#if 0
		/* monitor temp send Qevent */
		NVidiaTc75Manager();
#endif
		/* keyboard backlight timeout function after key release */
		SetKBLedTimeoutState();
	}

#if (HP_AMD_FAN_POLICY_25C1 || HP_INTEL_FAN_POLICY_25C1)

	if (SystemIsS0 || u8HOST_CS_FLAG)
#else
	if (SystemIsS0)
#endif
	{
		Fan2ThermalManager();
	}

#if (HP_6U_ACIN_PWRON)
	MonitorACINPowerOn();
#endif
#if (INTEL_DPTF_SUPPORT)
	/* check DPTF driver */
	CheckDPTFdriver();
	/* DPTF trip point send Qevent */
	DoDptfIntEvent();
#ifdef SUP_DDT_NOTIFY
	ECNotifyDTT();
#endif
#endif
#ifdef HP_CONNECTEDSTANDBY
	/* exit MS hook */
	ChkCsExitVar();
#endif
#ifdef HP_BAT_SHIP_MODE
	/* battery ship mode function */
	BatShipModeManager();
#endif
#if (BAT_CSP_SUPPORT)
	/* Battery CSP (Cell Swelling Prevention) mode */
	CheckBatCSPModeState();
#endif
#ifdef AMD_STT_V20
	AMD_STT_Manager();
#endif
	/* 1 sec delay task */
	DelayTask1Sec();
#if (TYPEC_PD_SUPPORT)
	oem_pd_1Sec_B();
#endif
}

/* Hook at 1sec B routine */
void DelayTask1Sec(void)		// [CHECKED]
{
	/* For Fn+P key repeat time */
	u8Fn_P_Timer ++;

	/* Stop power button for BIOS flash */
	if (u8BIOS_CMD == 0x5E)
	{
		if (--u16DisPwrBtn_Time == 0)
		{
			u8BIOS_CMD = 0;
#ifdef HP_GAMING_EXT_MCU_KEYBOARD
			SET_MASK(u8MCUKB_MISC1, MCUKB_UpdateControl);
#endif
		}
	}
	else
	{
		/* Because BIOS flash size is get bigger and eSPI Freq just 20Mhz,
		 * so BIOS flash time need extend to 7 mins */
		u16DisPwrBtn_Time = 600;
	}

	/* WA for issue #1034008 -[MAS][INT]Keyboard(except:F2/F3/F12 keys) and touchpad lost function after opened lid with setting */
	if ((u8S3_Resume_WA1 != 0) || (u8S3_Resume_WA2 != 0))
	{
		if ((SystemIsS0) && IS_MASK_SET(u8SYS_MISC1, acpi_os))
		{
			if (u8S3_Resume_WA1 != 0)
			{
				u8S3_Resume_WA1--;
			}

			if ((u8S3_Resume_WA1 == 0) && (u8S3_Resume_WA2 != 0))
			{
				u8S3_Resume_WA2--;

				if ((Ccb42_DISAB_KEY == 1) && (u8S3_Resume_WA3 != 0))
				{
					u8S3_Resume_WA3--;
					/* Enable auxiliary keyboard. */
					Ccb42_DISAB_KEY = 0;
					/* Enable scanner (internal keyboard). */
					Flag.SCAN_INH = 0;
				}
			}
		}
	}
}

/*
 * Hook 1sec events C
 */
void Hook_Timer1SecEventC(void)		// [CHECKED]
{
#if (BAT_CHARGER_SUPPORT)

	if ((((u8BAT1_SHIP_MODE_STEP != Bat_Ship_mode_Stop) && (u8BAT1_SHIP_MODE_STEP != Bat_Ship_mode_Fail))
#ifdef HP_BAT_STORAGE_MODE
			|| (u8BAT1_STORAGE_MODE_STEP != Bat_Storage_mode_Stop)
#endif
		)
			&& (SystemIsS4 || SystemIsS5 || SystemIsDS5))
	{
		;
	}
	else
	{
		CheckBatShipComplete();
		SetBatDisChgPin();
		Bat1DataManager();
		/* charging control */
		ChargerManager();
	}

	/* battery trip point function */
	BTP_Function();
#endif
#if (EC_S3_FASTBOOT_SUPPORT)
	/* EC wakes up system from S3 automatic */
	S3FastTestFunc();
#endif
#if (EC_S4S5_FASTBOOT_SUPPORT)
	/* EC wakes up system from S4 or S5 automatic */
	S4S5FastTestFunc();
#endif

	if (SystemIsS0)
	{
		/* system resume S3 send Qevent */
		Check_S3WakeDlyEvt();
	}

	/* system auto wakeup */
	ECAutoMation();

	if (SystemIsS0)
	{
#if (HP_FAN_RUN_TIME_CHECK)
#ifdef HP_CONNECTEDSTANDBY

		if ((!u8HOST_CS_FLAG) && (!u8CS_INTERNAL_FLAG))
#endif
		{
			/* to make sure system in S0 NOT in S0ix */
			/* check fan error */
			CheckFanError();
		}

#endif	/*HP_FAN_RUN_TIME_CHECK*/
	}

#if (HP_AMD_FAN_POLICY_25C1)

	/* Fan control by default thermal table when system in MS fn-#5 and fn-#5
	 * EC still control fan speed when temperature over limit when EC wakeup
	 */
	if ((SystemIsS0) || u8HOST_CS_FLAG)
#else
	if (SystemIsS0)
#endif
	{
#if (EC_THERMISTOR_SUPPORT)
		/* read thermistor1 temp */
		Thermistor1_ADC();
		/* read thermistor2 temp */
		Thermistor2_ADC();
		/* read thermistor3 temp */
		Thermistor3_ADC();
#ifdef THERMISTOR4_SUPPORT
		/* read thermistor4 temp */
		Thermistor4_ADC();
#endif
#endif
	}

	/* MCPP shutdown power on fucntion */
	UnexpectedShutdown_wD();
#if (HP_GAMING_MODEL)
	HpOghStatus();
#endif
#ifndef AMD_STT_V20
	/* AMD change power-state (DPLx) to replace CPU throttle by APML */
	ECCheckOCPSendQevent();
#endif
}

/*
 * Hook 10sec events
 */
void Hook_Timer10SecEvent(void)		// [CHECKED]
{
	CheckAcIcon();
}

/*
 * Hook1min events
 */
void Hook_Timer1MinEvent(void)		// [CHECKED]
{
	/* for factory use */
	MCPP_WDT();
#if defined(SUPPORT_FAN_CLEAN) && defined(FAN_CLEAN_BY_EC)
	AutoFanClean();
#endif
}

/*
 * service_OEM_1
 */
void service_OEM_1(void)
{
#ifdef PM3_SUPPORT
	service_pm3();
#endif
}

/*
 * service_OEM_2
 */
void service_OEM_2(void)
{
#ifdef PM4_SUPPORT
	service_pm4();
#endif
}

/*
 * service_OEM_3
 */
void service_OEM_3(void)
{
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE
	service_peci();
#endif
}

/*
 * service_OEM_4
 */
void service_OEM_4(void)
{
}

/*
 * service_reserved_16
 */
void service_reserved_16(void)
{
}

/*
 * service_reserved_17
 */
void service_reserved_17(void)
{
}

/*
 * service_reserved_18
 */
void service_reserved_18(void)
{
}

/*
 * service_reserved_19
 */
void service_reserved_19(void)
{
}

/*
 * service_reserved_20
 */
void service_reserved_20(void)
{
}

/*
 * service_reserved_21
 */
void service_reserved_21(void)
{
}

/*
 * service_reserved_22
 */
void service_reserved_22(void)
{
}

/*
 * service_reserved_23
 */
void service_reserved_23(void)
{
}

/*
 * service_reserved_24
 */
void service_reserved_24(void)
{
}

/*
 * service_reserved_25
 */
void service_reserved_25(void)
{
}

/*
 * service_reserved_26
 */
void service_reserved_26(void)
{
}

/*
 * service_reserved_27
 */
void service_reserved_27(void)
{
}

/*
 * service_reserved_28
 */
void service_reserved_28(void)
{
}

/*
 * service_reserved_29
 */
void service_reserved_29(void)
{
}

/*
 * service_reserved_30
 */
void service_reserved_30(void)
{
}

/*
 * service_reserved_31
 */
void service_reserved_31(void)
{
}

/*
 * Hook_main_service_H
 */
/*void Hook_main_service_H(void)
{

}*/

/*
 * Hook_main_service_L
 */
/*void Hook_main_service_L(void)
{

}*/

/*
 * Timer event control function
 * Return :
 * Only_Timer1msEvent : Only Timer1msEvent and Hook_Timer1msEvent function
 * All_TimerEvent : All timer events are OK.
 */
UINT8 Hook_Only_Timer1msEvent(void)
{
	/*
	 * Return :
	 * Only_Timer1msEvent : Only Timer1msEvent and Hook_Timer1msEvent function
	 * All_TimerEvent : All timer events are OK.
	 */
#ifdef HP_CONNECTEDSTANDBY
	if (u8HOST_CS_FLAG && ExternalTimerIRQ)
	{
		return (Only_Timer1msEvent);
	}

#endif
	return (All_TimerEvent);
}

/*
 * OEM_SkipMainServiceFunc
 *  Note:
 *      1. Always return(0xFF|Normal_MainService) to run normal main_service
 *         function.
 *      2. If you don't understand the use of OEM_SkipMainServiceFunc
 *         function, don't change anything.
 */
UINT8 OEM_SkipMainServiceFunc(void)
{
	/* Return : */
	return (Normal_MainService);
}

/*
 * Return [0xFF] to start handle sensor hub feature.
 *
 * parameter :
 *    none
 *
 * return :
 *    0xFF        :
 *    0 ~ 0xFE    :
 */
UINT8 Hook_StartECHandleTask(void)
{
	/* To add condition here...  */
	return (0x00);
}

/*
 *
 */
void ECAutoMation(void)		// NEED TO CHECK
{
	if ((SystemIsS4) || (SystemIsS5) || (SystemIsDS5))
	{
		if (IS_MASK_SET(u8EC_PSW, ec_automation))
		{
			SET_MASK(u8LID_WAKE_Debug,lid_wake_auto);

			if ((--u8AUTOMATION_RESUME) == 0)
			{
				CLEAR_MASK(u8EC_PSW, ec_automation);

				/* Lid close */
				if (IS_MASK_SET(u8EVENT_STATUS, evt_lid)
#if (LID_OFF_PWRON_HDMI_SUPPORT)		// NEED TO CHECK
						/* It's not meet HDMI IN power on condition */
						&& (Check_HDMI_IN() == 0)
#endif
				   )
				{
					SET_MASK(u8LID_WAKE_Debug,lid_wake_close);
					return;
				}

#if (EC_ELPM_SUPPORT)
				CLEAR_MASK(u8PowerSeq_Flag, eLPM_PWRBTN);
#endif
#if (HP_BAT_SAFETY_SUPPORT)

				if (IS_MASK_SET(u8BAT1_Safty_Status, SafyChgLock)
						&& (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin) && ((u8BAT1_RSOC <= 10) || (u16BAT1_Temp >T_SMB_58))))
				{
					if (u8BAT_LOW_LED_Time == 0x00)
					{
						u8BAT_LOW_LED_Time = 0x0F;
					}
				}
				else if (IS_MASK_CLEAR(u8BAT1_Safty_Status, SafyChgLock)
						 && (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in) && ((u8BAT1_RSOC <= u8BAT_BOOT_CAP) || (u16BAT1_Temp > T_SMB_58))))
#else
				if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in)
						&& (IS_MASK_CLEAR(u8BAT1_MISC3,bat1_valid) || (u8BAT1_RSOC <= u8BAT_BOOT_CAP) || (u16BAT1_Temp > T_SMB_58)))
#endif
				{
					if (u8BAT_LOW_LED_Time == 0x00)
					{
						u8BAT_LOW_LED_Time = 0x0F;
					}

					SET_MASK(u8LID_WAKE_Debug,lid_wake_bat_lo);
				}
				else
				{
					if (IS_MASK_SET(u8PowerSeq_Flag, PCH_Power_On))
					{
						PulseSBPowerButton(T_MS_WAKE);
						SET_MASK(u8LID_WAKE_Debug,lid_wake_pwrsw);
					}
					else
					{
						if (CheckSystemAdpTooSmall_PWR_ON()
								&& IS_MASK_SET(u8POWER_FLAG1, adapter_pin)
								&& IS_MASK_CLEAR(u8POWER_FLAG1, power_on))
						{
							if ((u8BAT1_RSOC > u8BAT_BOOT_CAP) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
							{
								Oem_TriggerS5S0();
								SET_MASK(u8LID_WAKE_Debug,lid_wake_pwrseq);
							}
						}
						else
						{
							Oem_TriggerS5S0();
							SET_MASK(u8LID_WAKE_Debug,lid_wake_pwrseq);
						}
					}

#ifdef AMD_MODERN_STANDBY_S3
					SET_MASK(u8SYS_WAKE_SOURCE, ec_automation_wake);
					WakeUpReasonFIFO(u8SYS_WAKE_SOURCE);
#endif
#if (EC_S5_KEYSCAN_OFF_SUPPORT)
					SetDelayDoPowerSeqTime(100);
					Enable_Any_Key_Irq();
#endif
					CLEAR_MASK(u8POWER_FLAG3, quick_web_en);
				}
			}
		}
	}
}

/*-----------------------------------------------------------------------------
 * End of OEM_MAIN.C */
