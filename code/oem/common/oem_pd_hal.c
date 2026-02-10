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

/*
 * Set TYPE-C port current when system loading over limit and back to normal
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
/*
 * Get Power Enable Status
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

/*
 * Set Power Disable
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

/*
 * Set Power Enable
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
/*
 *
 */
void PD_HPAltModeHandler(UINT8 port)
{
	switch (System_Pd_type)
	{
#if (TYPEC_PD_TYPE & RTK_PD)

	case RTK_PD :
		RtkPDHPAltModeHandler(port);
		break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

	case IFX_PD :
		IfxPDHPALTModeHandler(port);
		break;
#endif
#if (TYPEC_PD_TYPE & TI_PD)

	case TI_PD :
		TiPDHPAltModeHandler(port);
		break;
#endif
	}
}
#endif  /* (HP_ALT_MODE_SUPPORT) */

#if (UCSI_SUPPORT)
/*
 * UCSI Reset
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

/*
 * UCSI Initialize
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

/*
 * Ucsi Run
 */
void UcsiRun(void)
{
	switch (System_Pd_type)
	{
#if 0	/* (TYPEC_PD_TYPE & RTK_PD) it's has call RtkUcsiRun in 1ms. */

	case RTK_PD :
		RtkUcsiRun();
		break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

	case IFX_PD :
		IfxUcsiRun();
		break;
#endif
#if (TYPEC_PD_TYPE & TI_PD)

	case TI_PD :
		TiUcsiRun();
		break;
#endif
	}
}
#endif

/*
 * The 1ms Task of PD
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

/*
 * The 5ms Task of PD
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

/*
 * The 10ms Task of PD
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

/*
 * The 10ms Task of PD
 */
void oem_pd_10ms_B(void)
{
#if (UCSI_SUPPORT)
	UcsiRun();
#endif
}

/*
 * The 100ms Task of PD
 */
void oem_pd_100ms_A(void)
{
#if (HP_ALT_MODE_SUPPORT)
	UINT8 u8_pd_port;

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		PD_HPAltModeHandler(u8_pd_port);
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

/*
 * The 100ms Task of PD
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

/*
 * The 100ms Task of PD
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

/*
 * The 500ms Task of PD
 */
void oem_pd_500ms_B(void)
{
	if (SystemIsS0)
	{
		switch (System_Pd_type)
		{
#if (TYPEC_PD_TYPE & TI_PD)

		case TI_PD :
			TiSetPDAltModeHighResolutionMode();
			break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

		case IFX_PD :
			IfxSetPDAltModeHighResolutionMode();
			break;
#endif
#if (TYPEC_PD_TYPE & RTK_PD)

		case RTK_PD :
			RtkSetPDAltModeHighResolutionMode();
			break;
#endif
		}
	}
}

/*
 * The 500ms Task of PD
 */
void oem_pd_500ms_C(void)
{
	switch (System_Pd_type)
	{
#if (TYPEC_PD_TYPE & RTK_PD)

	case RTK_PD :
		RtkT500Task();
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

/*
 * The 1s Task of PD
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

/*
 * The 1s Task of PD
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

/*
 *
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

/*
 * setup power state from shutdown (S5) to system on (S0)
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
#ifdef AMD_MODERN_STANDBY_S3
#if (TYPEC_PD_TYPE & TI_PD)

	if (System_Pd_type == TI_PD)
	{
		for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
		{
			TiCheck_PD_BC12(u8_pd_port);
		}
	}

	TiSetSystemStatusToPD();
#endif
#endif
#ifdef SUP_RTK_AUTO_BBR
	u8Auto_BBR_Delay = 60; // 60s 1min
#endif //SUP_RTK_AUTO_BBR
}

/*
 * setup power state from standby (S3) to system on (S0)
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

		if (pPPM.pUCSI->unCCI.byte[3] || pPPM.pUCSI->unCCI.byte[0])
		{
			ucsi_opm_set_alert();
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

/*
 * setup power state from system on (S0) to shutdown (S5)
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
#ifdef AMD_MODERN_STANDBY_S3
#if (TYPEC_PD_TYPE & TI_PD)

	if (System_Pd_type == TI_PD)
	{
		for (u8_pd_port = 0 ; u8_pd_port < PD_PortAll ; u8_pd_port++)
		{
			TiCheck_PD_BC12(u8_pd_port);
		}
	}

	TiSetSystemStatusToPD();
#endif
#endif
}


/*
 * setup power state from system on (S0) to standby (S3)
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

/*
 * setup power state from system on (S0) to standby (S0iX)
 */
void oem_pd_S0ToS0iX(void)
{
#if(HP_ALT_MODE_SUPPORT)
	UINT8 u8_pd_port;

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		PD_HPAltModeHandler(u8_pd_port);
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

/*
 * setup power state from sleep (S0iX) to system on (S0)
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

void oem_pd_SXToS0(void)
{
#ifdef AMD_MODERN_STANDBY_S3
	OEM_MonitorUSBPS();
#endif
#ifndef AMD_MODERN_STANDBY_S3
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
#endif
}

void oem_pd_S0ToSX(void)
{
#ifdef AMD_MODERN_STANDBY_S3
	OEM_MonitorUSBPS();
#endif
#ifndef AMD_MODERN_STANDBY_S3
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
#endif
}

#ifdef SUPPORT_PD_DP_DEVICE_NOTIFY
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
					ECQEvent(Q_PD_DP_DEVICE, SCIMODE_NORMAL);
				}
			}
			else
			{
				if (IS_MASK_SET(u8PD_DEVICE, (PD_Port_1_DP << i)))
				{
					CLEAR_MASK(u8PD_DEVICE, (PD_Port_1_DP << i));
					ECQEvent(Q_PD_DP_DEVICE, SCIMODE_NORMAL);
				}
			}
		}
	}
}
#endif
#endif

