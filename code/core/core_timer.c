/*
 * ****************************************************************************
 * core_timer.c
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
 *
 *
 * @return
 *
 * @parameter
 * time_out_ms, 1 ~ 0xFFFF
 *
 * ****************************************************************************
 */
void Enable_ETimer_T(WORD time_out_ms)
{
	time_out_counter = time_out_ms * 34;
}

/**
 * ****************************************************************************
 *
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Stop_ETimer_T(void)
{
	time_out_counter = 0x00;
}

/**
 * ****************************************************************************
 *
 *
 * @return
 * ExTimerOverflow, external timer has counted down to zero.
 * ExTimerNoOverflow, external timer counting
 *
 * @parameter
 *
 * ****************************************************************************
 */
BYTE Check_ETimer_T_Overflow(void)
{
	/* global variable "time_out_counter" counted down to zero. */
	if (time_out_counter == 0x00)
	{
		return (ExTimerOverflow);
	}
	else
	{
		time_out_counter--;
		/* Delay 15.26 us */
		WNCKR = 0x00;
		/* Delay 15.26 us */
		WNCKR = 0x00;
		return (ExTimerNoOverflow);
	}
}

/**
 * ****************************************************************************
 * external timer 3 init
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Init_Timers(void)
{
	/* ETWD clock operation */
	CLEAR_MASK(CGCTRL1R, BIT6);
	/* Prescaler 32.768KHz */
	ET1PSR = ETPS_32_768_KHz;
	/* 1ms of 32.768KHz */
	ET1CNTLHR = 0x00;
	ET1CNTLLR = 32;
	/* Write to clear external timer 1 interrupt */
	ISR3 = Int_EXTimer;    // INT30  bit6
	/* Enable external timer 1 interrupt */
	SET_MASK(IER3, Int_EXTimer);
}

/**
 * ****************************************************************************
 * delay xms use instruction delay and disabling all interrupt
 *
 * @return
 *
 * @parameter
 * bMS 1 ~ FFFFFFh ms
 *
 * ****************************************************************************
 */
void Delay1MS(DWORD bMS)
{
	BYTE need_chk = 0;

	if ((SystemIsS0||SystemIsS5S0)&&(peci_ctrl_status.inusing==0))
	{
		need_chk = 1;
	}

	DisableGlobalInt();
	InstructionDelayXms(bMS);

	if (need_chk&&IS_MASK_SET(ESOCTRL0,PUT_OOB_STATUS))
	{
		if (bMS>u16_Debug_DelayXms)
		{
			u16_Debug_DelayXms = bMS;
		}
	}

	EnableGlobalInt();
}

/**
 * ****************************************************************************
 * delay xms use instruction delay
 *
 * @return
 *
 * @parameter
 * bMS 1 ~ FFFFFFh ms
 *
 * ****************************************************************************
 */
void DelayXms(DWORD bMS)
{
	BYTE need_chk = 0;

	if ((SystemIsS0||SystemIsS5S0)&&(peci_ctrl_status.inusing==0))
	{
		need_chk = 1;
	}

	InstructionDelayXms(bMS);

	if (need_chk&&IS_MASK_SET(ESOCTRL0,PUT_OOB_STATUS))
	{
		if (bMS>u16_Debug_DelayXms)
		{
			u16_Debug_DelayXms = bMS;
		}
	}
}

/**
 * ****************************************************************************
 * To disable external timer 3 interrupt.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Core_Disable_Period_External_Timer_Interrupt(void)
{
	/* Disable external timer 1 interrupt */
	CLEAR_MASK(IER3, Int_EXTimer);
	/* Write to clear external timer 1 interrupt */
	ISR3 = Int_EXTimer;
}

/**
 * ****************************************************************************
 * To enable external timer 3 interrupt.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Core_Enable_Period_External_Timer_Interrupt(void)
{
	/* Write to clear external timer 1 interrupt */
	ISR3 = Int_EXTimer;
	/* Enable external timer 1 interrupt */
	SET_MASK(IER3, Int_EXTimer);
}

/**
 * ****************************************************************************
 * Instruction delay Xms function
 *
 * @return
 *
 * @parameter
 * ms
 *
 * ****************************************************************************
 */
void InstructionDelayXms(DWORD ms)
{
	DWORD l_1ms_counter;

	while (ms)
	{
		for (l_1ms_counter = 0x00; l_1ms_counter < 66; l_1ms_counter++)
		{
			/* Delay 15.26 us */
			WNCKR = 0x00;
		}

		ms--;
	}
}

//----------------------------------------------------------------------------
// Enable external watch dog and waiting EC reset
//----------------------------------------------------------------------------
void ExternalWDTNow(void)
{
	ETWCFG=EWDKEYEN;  	    /* enable external WDT key */
	EWDKEYR=0xFF;           	/* external WDT reset */

	while (1);				/* Wait for watch dog time-out */
}


#if (EC_EXTWD_SUPPORT)
//----------------------------------------------------------------------------
// Enable External watch dog and waiting EC reset
//----------------------------------------------------------------------------
void EnableExternalWDT(void)
{
	UINT16 l_time_out_ms = 10000;   /* uint : 1ms form ET1 */
	/* Select clock after prescaler of the external timer 1 */
	CLEAR_MASK(ETWCFG, EWDSRC);
	SET_MASK(ETWCFG, EWDKEYEN);
	/* External WDT can be stopped by setting EWDSCEN bit */
	SET_MASK(ETWCTRL, EWDSCMS);
	/* External WDT is counting */
	CLEAR_MASK(ETWCTRL, EWDSCEN);
	/* External WDT Counter High */
	EWDCNTHR = (BYTE)(l_time_out_ms>>8);
	/* External WDT Counter Low */
	EWDCNTLR = (BYTE)(l_time_out_ms);
	EWDKEYR = 0x5C;				// reset counter
}
//----------------------------------------------------------------------------
// Enable External watch dog and waiting EC reset
//----------------------------------------------------------------------------
void ResetExternalWDT(void)
{
	EWDKEYR = 0x5C;
}

//----------------------------------------------------------------------------
// Disable External watch dog
//----------------------------------------------------------------------------
void DisableExternalWDT(void)		// [CHECKED]
{
	/* External WDT Stop Count Enable */
	SET_MASK(ETWCTRL, EWDSCEN);
	// Cant Disable Key
	// Set Long WDT Tmr.
	//CLEAR_MASK(ETWCFG,EWDKEYEN);
	//EWDCNTHR = 0x02;
	//EWDCNTLR = 0x58;				// 0x258 sec  ExWdt = 10x ExTmr
}
#endif
/*
 * External Timer #3
 */
void ReCntExternalTimer3(void)
{
	ET3CNTLLR = 0x00;
}

void DisableExternalTimer3(void)
{
	CLEAR_MASK(IER19,Int_ET3Intr);
	ISR19 = Int_ET3Intr;
}

void InitExternalTimer3(UINT32 et3_time)
{
	DisableExternalTimer3();
	ET3PSR = 0x02;                  /* Prescaler 32 HZ */
	ET3CNTLLR = (UINT8)(et3_time);
	ET3CNTLHR = (UINT8)(et3_time >> 8);
	ET3CNTLH2R = (UINT8)(et3_time >> 16);
	SET_MASK(IER19,Int_ET3Intr);
	ExternalTimerIRQ = 0;
}


/*
 * External Timer 2 WA
 * re-enable external timer2 after EC Wake from deep doze mode
 */
void ReEnableExtTimer2(void)
{
	CLEAR_MASK(IER7, Int_ET2Intr);     // Disable external timer 2 interrupt
	ISR7 = Int_ET2Intr;                // Write to clear external timer 2 interrupt
	SET_MASK(IER7, Int_ET2Intr);       // Disable external timer 2 interrupt
}








