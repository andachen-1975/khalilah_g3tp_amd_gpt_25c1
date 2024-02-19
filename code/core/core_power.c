/*
 * ****************************************************************************
 * core_power.c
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
 * To read variable [RSTStatus] to get EC reset source
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
//void CheckResetSource(void)
//{
//	RSTStatus = RSTS;
//
//	/* W/C reset source */
//	RSTS |= (BIT0 + BIT1);
//}

/**
 * ****************************************************************************
 * doze mode
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void PowerM_Doze(void)
{
	BYTE ucTemp;

	PLLCTRL = 0x00; /* PLLCTRL = 00b, only cpu clock gating */
	ucTemp = PLLCTRL; /* dummy read */
	_cpu_sleep_inst_();
}

/**
 * ****************************************************************************
 * deep doze mode
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void PowerM_DeepDoze(void)
{
	BYTE ucTemp;

	PLLCTRL = 0x03; /* PLLCTRL = 11b, no disable pll, gating pll out */
	ucTemp = PLLCTRL; /* dummy read */
	_cpu_sleep_inst_();
}

/**
 * ****************************************************************************
 * sleep mode
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void PowerM_Sleep(void)
{
	BYTE ucTemp;

	// 1b: Switch the clock of eSPI Tx/Rx queues to ESCK while entering the sleep
	//      mode, witch lets eSPI Tx/Rx queues work without the PLL clock.
	SET_MASK(ESGCTRL2, F_eSPI_Queue_Clock_Switch_Enable);

	PLLCTRL = 0x01; /* PLLCTRL = 01b, disable pll */
	ucTemp = PLLCTRL; /* dummy read */
	_cpu_sleep_inst_();

	// 0b: eSPI Tx/Rx queues are clocked by the PLL clock and do not work during
	//      the sleep mode.
	CLEAR_MASK(ESGCTRL2, F_eSPI_Queue_Clock_Switch_Enable);
}

/**
 * ****************************************************************************
 * Changing PLL frequency function
 *
 * @return
 *
 * @parameter
 * PLLFREQR=0x01      // PLL Freq. 18.4Mhz 
 * PLLFREQR=0x03      // PLL Freq. 32.3Mhz 
 * PLLFREQR=0x07      // PLL Freq. 64.5Mhz 
 * PLLFREQR=0x08      // PLL Freq. 96Mhz 
 * PLLFREQR=0x09      // PLL Freq. 48Mhz 
 *
 * ****************************************************************************
 */
void ChangePLLFrequency(BYTE newsetting)
{
	BYTE ucTemp;
	
	RSTS &= 0x3F; // Disable eSPI module
	SET_MASK(ESGCTRL2,ESPIIPG);
	ISR19 = 0x80;
	IER19 = 0x80;
	if (newsetting != PLLFREQR) 
	{
		PLLCTRL = 0x01;
		PLLFREQR=newsetting;
		ucTemp = PLLCTRL; /* dummy read */
		_cpu_sleep_inst_();
	}
	IER19 = 0x00;
	ISR19 = 0x80;
	RSTS |= 0x40; // Enable eSPI module

}
