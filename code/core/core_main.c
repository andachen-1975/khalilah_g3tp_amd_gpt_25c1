/*
 * ****************************************************************************
 * core_main.c
 * ****************************************************************************
 */

/*
 * ****************************************************************************
 * Include all header file
 * ****************************************************************************
 */
#include "..\include.h"

/**
 * ****************************************************************************
 * main function
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
int __attribute__((section(".func__main"))) main(void);
int main(void)
{
	DisableAllInterrupt();
	InitDisableInterrupt();
	_init_sp_();
	DisableCacheDma();
	/* Enable WDT before initial EC */
#if (EC_EXTWD_SUPPORT)
	EnableExternalWDT();
#endif

	/* Exit from follow mode or EC scatch ROM */
	if (Hook_ECRetunrMainFuncKeepCondition() == 0x33)
	{
		//Direct_Map_Core_Flash();
		WinFlashMark = 0x00;
		Hook_ECExitFollowMode();
		//		Init_Timers();
		EnableModuleInterrupt();
	}
	else
	{
		Core_Initialization();
		OemHWInitialize();
		InitEnableInterrupt();
		OemFWInitialize();
	}

#if HP_PWRBTN_RESET_RTC

	//avoid system auto pwr on,when user keep press pwr btn after pwrbtn reset.
	if (Read_NBSW() && ((u8SHUTDOWN_CAUSE == SC_ECPWRSWTimeOut) || (u8SHUTDOWN_CAUSE == SC_ExtWatchDog_by_PWR_BTN)))
	{
		SET_MASK(u8EVT_Status1, Wait_PSW_Off);
	}

#endif

	while (1)
	{
		// ^======================================================================
		if (OEM_SkipMainServiceFunc()==Normal_MainService)
		{
			main_service();
			EnableModuleInterrupt();
			_nop_();
			_nop_();
			_nop_();
			_nop_();
#if PS2_interface
#if TouchPad_only
#else

			if (PS2CheckPendingISR() == 0x00 && (PS2StartBit == 0) &&
					(F_Service_PS2==0))
			{
				ScanAUXDeviceStep();
			}

#endif
#endif

			/* No pending service event. */
			if (CheckEventPending()==0x00)
			{
#if DEF_EC_FIRMWARE_DOZE_SUPPORT
				PowerM_Doze();
#endif /* EC_FEATURE_ONLY */
				_nop_();
				_nop_();
				_nop_();
				_nop_();
			}
		}
	}

	return (0x0001);
}

/*
 * ****************************************************************************
 * table of main_service function
 * ****************************************************************************
 */
const FUNCT_PTR_V_V service_table[32] =
{
	service_kbc, /* KBC command/data service */
	service_extend_task, /* service event */
	service_send, /* Send byte from KBC */
	service_PS2_data, /* Send PS2 interface data */
	service_ps2, /* process PS2 interface data */
	service_acpi, /* ACPI command/data service */
	service_1mS,            /* 1 millisecond elapsed */
	service_scan, /* Keyboard scanner service */

	service_Low_LVEvent, /* Low level event */
	service_pm2,/* PM2 command/data service */
	service_cir, /* CIR IRQ. */
	service_OEM_1, /* PM3 command/data service */
	service_smbus,
	service_OEM_2, /* PM4 command/data service */
	service_OEM_3,
	service_OEM_4,

	service_reserved_16,
	service_reserved_17,
	service_reserved_18,
	service_reserved_19,
	service_reserved_20,
	service_reserved_21,
	service_reserved_22,
	service_reserved_23,

	service_reserved_24,
	service_reserved_25,
	service_reserved_26,
	service_reserved_27,
	service_reserved_28,
	service_reserved_29,
	service_reserved_30,
	service_reserved_31,
};

/**
 * ****************************************************************************
 * main service function
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void main_service(void)
{
	ulong_32 service_index;

	/* service event not free. */
	while (CheckEventPending()==0x01)
	{
		for (service_index = 0; service_index<32; service_index++)
		{
			/* new event need service */
			if (F_Service_All[service_index]!=0x00)
			{
				TEST_SERVICE_IDX = service_index;
				F_Service_All[service_index]=0x00;
#ifdef EC_HANG_DEBUG
				uServiceIdx++;

				if (uServiceIdx>0xF)
				{
					uServiceIdx = 0;
				}

				uServiceDbg[uServiceIdx] = service_index;
#endif
				/* Dispatch to service handler */
				(service_table[service_index])();
#ifdef DEF_SERVICE_ROUTINE_AFTER_ANY_EVENT
				service_routine_after_any_event();
#endif
#if DEF_MAIN_SERVICE_WITH_PRIORITY
				break;
#endif
			}
		}
	}
}

/**
 * ****************************************************************************
 * service_Low_LVEvent
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void service_Low_LVEvent(void)
{
	if (IS_MASK_SET(KBHISR,P_IBF))
	{
		F_Service_PCI = 1;
	}

	if (IS_MASK_SET(PM1STS,P_IBF))
	{
		F_Service_PCI2 = 1;
	}

	if (IS_MASK_SET(PM2STS,P_IBF))
	{
		F_Service_PCI3= 1;
	}

	if (IS_MASK_SET(PM3STS,P_IBF))
	{
		F_Service_PCI4 = 1;
	}

	if (IS_MASK_SET(PM4STS,P_IBF))
	{
		F_Service_PCI5 = 1;
	}
}

/**
 * ****************************************************************************
 * service_unlock
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void service_unlock(void)
{
	Unlock_Scan();
}

/**
 * ****************************************************************************
 * core 5ms / 33ms service function
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void service_1mS(void)
{
	TEST_TMR_IDX = 1;
	Timer1msEvent();
	Timer1msCnt++;

	if (Timer1msCnt>=10)
	{
		Timer1msCnt = 0x00;
	}

	TEST_TMR_IDX = 2;

	if (Hook_Only_Timer1msEvent()==Only_Timer1msEvent)
	{
#ifdef DEF_PCUSTOM_TIMER
		oem_timer_hook();
#endif
	}
	else
	{
		if (Service_Timer5msEventA)
		{
			TEST_TMR_IDX = 3;
			Service_Timer5msEventA = 0;
			Timer5msEventA();
		}

		if (Service_Timer5msEventB)
		{
			TEST_TMR_IDX = 4;
			Service_Timer5msEventB = 0;
			Timer5msEventB();
		}

		if (Service_Timer10msEventA)
		{
			TEST_TMR_IDX = 5;
			Service_Timer10msEventA = 0;
			Timer10msEventA();
		}

		if (Service_Timer10msEventB)
		{
			TEST_TMR_IDX = 6;
			Service_Timer10msEventB = 0;
			Timer10msEventB();
		}

		if (Service_Timer10msEventC)
		{
			TEST_TMR_IDX = 7;
			Service_Timer10msEventC = 0;
			Timer10msEventC();
		}

		if (Service_Timer20msEventA)
		{
			TEST_TMR_IDX = 8;
			Service_Timer20msEventA = 0;
			Timer20msEventA();
		}

		if (Service_Timer20msEventB)
		{
			TEST_TMR_IDX = 9;
			Service_Timer20msEventB = 0;
			Timer20msEventB();
		}

		if (Service_Timer50msEventA)
		{
			TEST_TMR_IDX = 10;
			Service_Timer50msEventA = 0;
			Timer50msEventA();
		}

		if (Service_Timer50msEventB)
		{
			TEST_TMR_IDX = 11;
			Service_Timer50msEventB = 0;
			Timer50msEventB();
		}

		if (Service_Timer50msEventC)
		{
			TEST_TMR_IDX = 12;
			Service_Timer50msEventC = 0;
			Timer50msEventC();
		}

		if (Service_Timer100msEventA)
		{
			TEST_TMR_IDX = 13;
			Service_Timer100msEventA = 0;
			Timer100msEventA();
		}

		if (Service_Timer100msEventB)
		{
			TEST_TMR_IDX = 14;
			Service_Timer100msEventB = 0;
			Timer100msEventB();
		}

		if (Service_Timer100msEventC)
		{
			TEST_TMR_IDX = 15;
			Service_Timer100msEventC = 0;
			Timer100msEventC();
		}

		if (Service_Timer500msEventA)
		{
			TEST_TMR_IDX = 16;
			Service_Timer500msEventA = 0;
			Timer500msEventA();
		}

		if (Service_Timer500msEventB)
		{
			TEST_TMR_IDX = 17;
			Service_Timer500msEventB = 0;
			Timer500msEventB();
		}

		if (Service_Timer500msEventC)
		{
			TEST_TMR_IDX = 18;
			Service_Timer500msEventC = 0;
			Timer500msEventC();
		}

		if (Service_Timer1SecEventA)
		{
			TEST_TMR_IDX = 19;
			Service_Timer1SecEventA = 0;
			Timer1SecEventA();
		}

		if (Service_Timer1SecEventB)
		{
			TEST_TMR_IDX = 20;
			Service_Timer1SecEventB = 0;
			Timer1SecEventB();
		}

		if (Service_Timer1SecEventC)
		{
			TEST_TMR_IDX = 21;
			Service_Timer1SecEventC = 0;
			Timer1SecEventC();
		}

		if (Service_Timer10SecEvent)
		{
			TEST_TMR_IDX = 22;
			Service_Timer10SecEvent = 0;
			Timer10SecEvent();
		}

		if (Service_Timer1MinEvent)
		{
			TEST_TMR_IDX = 23;
			Service_Timer1MinEvent = 0;
			Timer1MinEvent();
		}
	}

	TEST_TMR_IDX = 24;
}

/**
 * ****************************************************************************
 * ISR 10ms events
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
//void ISR_Timer1msEvent(void)
//{
//	Timer1msEvent();
//}

/**
 * ****************************************************************************
 * 1ms service function
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
//void ISR_Timer5msEvent(void)
//{
//    Timer5msEvent();
//}

/**
 * ****************************************************************************
 * ISR 10ms events
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_Timer10msEvent(void)
{
#if (!TouchPad_only)
	SetStartScanAUXFlag();
#endif
}

/**
 * ****************************************************************************
 * 1ms service function
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Timer1msEvent(void)
{
#ifdef Support_eRPMC
	Check_n_Clear_Counter();
#endif
#if PS2_interface
	ReSendPS2PendingData();
#endif
	Hook_Timer1msEvent(Timer1msCnt);

	if ((KBPendingTXCount != KBPendingRXCount)||
			(scan.kbf_head != scan.kbf_tail))
	{
		/* 2ms time based */
		if ((Timer1msCnt&2)==0)
		{
			/* Post service request. */
			F_Service_SEND = 1;
		}
	}
}

/**
 * ****************************************************************************
 * 5ms or 33ms service function
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Timer5msEvent(void)
{
	F_Service_Low_LV = 1;

	if (Timer_A.fbit.TMR_SCAN)
	{
#ifdef KB_HW_KeyScan
		HW_KB_Check_TM();
#else
		/* Request scanner service. */
		F_Service_KEY = 1;
#endif  /* #ifdef KB_HW_KeyScan #endif */
	}

	Hook_Timer5msEvent();
#if (ACPI_QEVENT_PEND)
	Get_PendingECQEvent();
#endif
}


void Timer5msEventA(void)
{
	Timer5msEvent();
}


void Timer5msEventB(void)
{
	Hook_Timer5msEventB();
}


/**
 * ****************************************************************************
 * 10ms service function A
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Timer10msEventA(void)
{
	Hook_Timer10msEventA();
#if KB_OS_INIT_DELAY

	if (u8GetKbbufDelay)
	{
		u8GetKbbufDelay--;
	}

#endif
}

/**
 * ****************************************************************************
 * 10ms service function B
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Timer10msEventB(void)
{
	Hook_Timer10msEventB();
}

void Timer10msEventC(void)
{
}



/**
 * ****************************************************************************
 * 20ms service function A
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Timer20msEventA(void)
{
	Hook_Timer20msEventA();
}


/**
 * ****************************************************************************
 * 20ms service function B
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Timer20msEventB(void)
{
	Hook_Timer20msEventB();
}



/**
 * ****************************************************************************
 * 50ms service function A
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Timer50msEventA(void)
{
	Hook_Timer50msEventA();
}

/**
 * ****************************************************************************
 * 50ms service function B
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Timer50msEventB(void)
{
	Hook_Timer50msEventB();
}

/**
 * ****************************************************************************
 * 50ms service function C
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Timer50msEventC(void)
{
	Hook_Timer50msEventC();
}

/**
 * ****************************************************************************
 * 100ms service function A
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Timer100msEventA(void)
{
	Hook_Timer100msEventA();
}

/**
 * ****************************************************************************
 * 100ms service function B
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Timer100msEventB(void)
{
	Hook_Timer100msEventB();
}

/**
 * ****************************************************************************
 * 100ms service function C
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Timer100msEventC(void)
{
	Hook_Timer100msEventC();
}

/**
 * ****************************************************************************
 * 500ms service function A
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Timer500msEventA(void)
{
	Hook_Timer500msEventA();
}

/**
 * ****************************************************************************
 * 500ms service function B
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Timer500msEventB(void)
{
	Hook_Timer500msEventB();
}

/**
 * ****************************************************************************
 * 500ms service function C
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Timer500msEventC(void)
{
	Hook_Timer500msEventC();
}

/**
 * ****************************************************************************
 * 1sec service function A
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Timer1SecEventA(void)
{
	Hook_Timer1SecEventA();
}

/**
 * ****************************************************************************
 * 1sec service function B
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Timer1SecEventB(void)
{
	Hook_Timer1SecEventB();
}

/**
 * ****************************************************************************
 * 1sec service function C
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Timer1SecEventC(void)
{
	Hook_Timer1SecEventC();
}

/**
 * ****************************************************************************
 * 10sec service function
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Timer10SecEvent(void)
{
	Hook_Timer10SecEvent();
}

/**
 * ****************************************************************************
 * 1min service function
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Timer1MinEvent(void)
{
	Hook_Timer1MinEvent();
}

/**
 * ****************************************************************************
 * To check service event free or not.
 *
 * @return
 * 0x01, service event not free.
 * 0x00, No pending service event.
 *
 * @parameter
 *
 * ****************************************************************************
 */
BYTE CheckEventPending(void)
{
	if ((F_Service_0 != 0x00)||(F_Service_1 != 0x00)||
			(F_Service_2 != 0x00)||(F_Service_3 != 0x00)||
			(F_Service_4 != 0x00)||(F_Service_5 != 0x00)||
			(F_Service_6 != 0x00)||(F_Service_7 != 0x00))
	{
		return (0x01);
	}
	else
	{
		return (0x00);
	}
}

/**
 * ****************************************************************************
 * handle hid_main()
 *
 * @return
 *
 * @parameter
 *
 * note, 1 ms time based
 *
 * ****************************************************************************
 */
void service_extend_task(void)
{
}

