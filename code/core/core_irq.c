/*
 * ****************************************************************************
 * core_irq.c
 * ****************************************************************************
 */

/*
 * ****************************************************************************
 * Include all header file
 * ****************************************************************************
 */
#include "..\include.h"
//
//*****************************************************************************

/**
 * ****************************************************************************
 * Input full irq lock scan
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void IrqLock_scan(void)
{
	Int_Var.Scan_Lock = 1;
}

/**
 * ****************************************************************************
 * Null function
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT0_Null(void)
{
}

/**
 * ****************************************************************************
 * WKO[20]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT1_WKO20(void)
{
	Hook_IRQ_INT1_WKO20();
}

/**
 * ****************************************************************************
 * KBC Output Buffer Empty Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT2_KBCOBE(void)
{
	Hook_IRQ_INT2_KBCOBE();
}

/**
 * ****************************************************************************
 * PMC Output Buffer Empty Intr. PMC1 Output Buffer Empty Intr.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT3_PMCPMC1OBE(void)
{
	Hook_IRQ_INT3_PMCPMC1OBE();
}

/**
 * ****************************************************************************
 * SMBus D Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT4_SMBusD(void)
{
	Hook_IRQ_INT4_SMBusD();
}

/**
 * ****************************************************************************
 * WKINTAD (WKINTA or WKINTD)
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT5_WKINTAD(void)
{
	Hook_IRQ_INT5_WKINTAD();
}

/**
 * ****************************************************************************
 * WKO[23]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT6_WKO23(void)
{
	Hook_IRQ_INT6_WKO23();
}

/**
 * ****************************************************************************
 * PWM Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT7_PWM(void)
{
	Hook_IRQ_INT7_PWM();
}

/**
 * ****************************************************************************
 * ADC Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT8_ADC(void)
{
	Hook_IRQ_INT8_ADC();
}

/**
 * ****************************************************************************
 * SMBus A Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT9_SMBusA(void)
{
	Hook_IRQ_INT9_SMBusA();
}

/**
 * ****************************************************************************
 * SMBus B Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT10_SMBusB(void)
{
	Hook_IRQ_INT10_SMBusB();
}

/**
 * ****************************************************************************
 * KB Matrix Scan Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT11_KBMatrixScan(void)
{
	/* Firmware scan keyboard */
#ifndef KB_HW_KeyScan
	CLEAR_MASK(IER1, Int_KB);
	ISR1 = Int_KB;
	/* Post service request to scan internal keyboard. */
	F_Service_KEY = 1;
	Hook_IRQ_INT11_KBMatrixScan();
#endif /* #ifndef KB_HW_KeyScan #endif*/
}

/**
 * ****************************************************************************
 * WKO[26]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT12_WKO26(void)
{
	Hook_IRQ_INT12_WKO26();
}

/**
 * ****************************************************************************
 * WKINTC
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT13_WKINTC(void)
{
	// Any Key Interrupt
	CLEAR_MASK(IER1, Int_WKINTC);
	ISR1 = Int_WKINTC;
	WUESR3 = 0xFF;
	Hook_IRQ_INT13_WKINTC();
}

/**
 * ****************************************************************************
 * WKO[25]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT14_WKO25(void)
{
	// Power Switch Inturrupt
	//WUESR2 = 0x20;
	Hook_IRQ_INT14_WKO25();
	//SET_MASK(IER1, Int_WKO25);
}

/**
 * ****************************************************************************
 * CIR Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT15_CIR(void)
{
	Hook_IRQ_INT15_CIR();
}

/**
 * ****************************************************************************
 * SMBus C Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT16_SMBusC(void)
{
	Hook_IRQ_INT16_SMBusC();
}

/**
 * ****************************************************************************
 * WKO[24]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT17_WKO24(void)
{
	Hook_IRQ_INT17_WKO24();
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT18_Null(void)
{
}
#if 0 //[51300_ps2]
// IT51300 just support PS2Interrupt0
void ISR_CODE IRQ_INT18_PS2Interrupt2(void)
{
#if PS2_interface
#if TouchPad_only
	// Disable PS2 interrupt 2
	CLEAR_MASK(IER2, Int_PS2_2);
	// Write to clear pending interrupt
	ISR2 = Int_PS2_2;

	if (SendtoAUXFlag)
	{
		for (PS2DataPinStatusCounter = 0x00; PS2DataPinStatusCounter < 5;
				PS2DataPinStatusCounter++)
		{
			// DATA Line Status is high
			if (IS_MASK_SET(GPDRF, BIT5))
			{
				break;
			}
			else
			{
				// Delay 15.26 us
				WNCKR = 0x00;
			}
		}
	}

	// Inhibit clock pin1
	PSCTL1 = PS2_InhibitMode;
	// Inhibit clock pin2
	PSCTL2 = PS2_InhibitMode;
	// Inhibit clock pin3
	PSCTL3 = PS2_InhibitMode;
	// Set PS2 2 service flag
	PS2_IRQ_Channel = 2;
	// Set main service flag
	F_Service_PS2 = 1;
	// clear start bit flag
	PS2StartBit = 0;
	PS2_SSIRQ_Channel = 0xFF;
	PS2PortxData[2] = PSDAT3;
#else

	// Transaction done interrupt
	if (IS_MASK_SET(PSSTS3, TDS))
	{
		// Disable PS2 interrupt 2
		CLEAR_MASK(IER2, Int_PS2_2);
		// Write to clear pending interrupt
		ISR2 = Int_PS2_2;

		if (SendtoAUXFlag)
		{
			for (PS2DataPinStatusCounter = 0x00; PS2DataPinStatusCounter < 5;
					PS2DataPinStatusCounter++)
			{
				// DATA Line Status is high
				if (IS_MASK_SET(PSSTS3, DLS))
				{
					break;
				}
				else
				{
					// Delay 15.26 us
					WNCKR = 0x00;
				}
			}
		}
		else
		{
		}

		// Inhibit clock pin1
		PSCTL1 = PS2_InhibitMode;
		// Inhibit clock pin2
		PSCTL2 = PS2_InhibitMode;
		// Inhibit clock pin3
		PSCTL3 = PS2_InhibitMode;
		// Set PS2 2 service flag
		PS2_IRQ_Channel = 2;
		// Set main service flag
		F_Service_PS2 = 1;
		// clear start bit flag
		PS2StartBit = 0;
		PS2_SSIRQ_Channel = 0xFF;
		PS2PortxData[2] = PSDAT3;
	}
	else     // Start bit interrupt
	{
		// Inhibit clock pin1
		PSCTL1 = PS2_InhibitMode;
		// Inhibit clock pin2
		PSCTL2 = PS2_InhibitMode;
		// Disable all PS2 interrupt
		IER2 &= ~(Int_PS2_0 + Int_PS2_1 + Int_PS2_2);
		// Write to clear all PS2 pending interrupt
		ISR2 = (Int_PS2_0 + Int_PS2_1 + Int_PS2_2);
		// Set start bit flag
		PS2StartBit = 1;
		PS2_SSIRQ_Channel = 2;
		// Enable PS2 interrupt 2
		SET_MASK(IER2, Int_PS2_2);
	}

#endif //PS2_interface
#endif
	Hook_IRQ_INT18_PS2Interrupt2();
}

#endif //[51300_ps2]
/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT19_Null(void)
{
}

#if 0 //[51300_ps2]
// IT51300 just support PS2Interrupt0
void ISR_CODE IRQ_INT19_PS2Interrupt1(void)
{
#if PS2_interface
#if TouchPad_only
	// Disable PS2 interrupt 1
	CLEAR_MASK(IER2, Int_PS2_1);
	// Write to clear pending interrupt
	ISR2 = Int_PS2_1;

	if (SendtoAUXFlag)
	{
		for (PS2DataPinStatusCounter = 0x00; PS2DataPinStatusCounter < 5;
				PS2DataPinStatusCounter++)
		{
			// DATA Line Status is high
			if (IS_MASK_SET(GPDRF, BIT3))
			{
				break;
			}
			else
			{
				// Delay 15.26 us
				WNCKR = 0x00;
			}
		}
	}

	// Inhibit clock pin1
	PSCTL1 = PS2_InhibitMode;
	// Inhibit clock pin2
	PSCTL2 = PS2_InhibitMode;
	// Inhibit clock pin3
	PSCTL3 = PS2_InhibitMode;
	// Set PS2 1 service flag
	PS2_IRQ_Channel = 1;
	// Set main service flag
	F_Service_PS2 = 1;
	// clear start bit flag
	PS2StartBit = 0;
	PS2_SSIRQ_Channel = 0xFF;
	PS2PortxData[1] = PSDAT2;
#else

	// Transaction done interrupt
	if (IS_MASK_SET(PSSTS2, TDS))
	{
		// Disable PS2 interrupt 1
		CLEAR_MASK(IER2, Int_PS2_1);
		// Write to clear pending interrupt
		ISR2 = Int_PS2_1;

		if (SendtoAUXFlag)
		{
			for (PS2DataPinStatusCounter = 0x00; PS2DataPinStatusCounter < 5;
					PS2DataPinStatusCounter++)
			{
				// DATA Line Status is high
				if (IS_MASK_SET(PSSTS2, DLS))
				{
					break;
				}
				else
				{
					// Delay 15.26 us
					WNCKR = 0x00;
				}
			}
		}
		else
		{
		}

		// Inhibit clock pin1
		PSCTL1 = PS2_InhibitMode;
		// Inhibit clock pin2
		PSCTL2 = PS2_InhibitMode;
		// Inhibit clock pin3
		PSCTL3 = PS2_InhibitMode;
		// Set PS2 1 service flag
		PS2_IRQ_Channel = 1;
		// Set main service flag
		F_Service_PS2 = 1;
		// clear start bit flag
		PS2StartBit = 0;
		PS2_SSIRQ_Channel = 0xFF;
		PS2PortxData[1] = PSDAT2;
	}
	else     // Start bit interrupt
	{
		// Inhibit clock pin1
		PSCTL1 = PS2_InhibitMode;
		// Inhibit clock pin3
		PSCTL3 = PS2_InhibitMode;
		// Disable all PS2 interrupt
		IER2 &= ~(Int_PS2_0 + Int_PS2_1 + Int_PS2_2);
		// Write to clear all PS2 pending interrupt
		ISR2 = (Int_PS2_0 + Int_PS2_1 + Int_PS2_2);
		// Set start bit flag
		PS2StartBit = 1;
		PS2_SSIRQ_Channel = 1;
		// Enable PS2 interrupt 1
		SET_MASK(IER2, Int_PS2_1);
	}

#endif //PS2_interface
#endif
	Hook_IRQ_INT19_PS2Interrupt1();
}
#endif //[51300_ps2]
/**
 * ****************************************************************************
 * PS/2 Interrupt port 0
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT20_PS2Interrupt0(void)
{
#if PS2_interface
#if TouchPad_only
	// Disable PS2 interrupt 0
	CLEAR_MASK(IER2, Int_PS2_0);
	// Write to clear pending interrupt
	ISR2 = Int_PS2_0;

	if (SendtoAUXFlag)
	{
		for (PS2DataPinStatusCounter = 0x00; PS2DataPinStatusCounter < 5;
				PS2DataPinStatusCounter++)
		{
			// DATA Line Status is high
			if (IS_MASK_SET(GPDRH, BIT4))
			{
				break;
			}
			else
			{
				// Delay 15.26 us
				WNCKR = 0x00;
			}
		}
	}

	// Inhibit clock pin1
	PSCTL1 = PS2_InhibitMode;
	// Inhibit clock pin2
	//[51300_ps2] PSCTL2 = PS2_InhibitMode;
	// Inhibit clock pin3
	//[51300_ps2] PSCTL3 = PS2_InhibitMode;
	// Set PS2 0 service flag
	PS2_IRQ_Channel = 0;
	// Set main service flag
	F_Service_PS2 = 1;
	// clear start bit flag
	PS2StartBit = 0;
	PS2_SSIRQ_Channel = 0xFF;
	PS2PortxData[0] = PSDAT1;
#else

	// Transaction done interrupt
	if (IS_MASK_SET(PSSTS1, TDS))
	{
		// Disable PS2 interrupt 0
		CLEAR_MASK(IER2, Int_PS2_0);
		// Write to clear pending interrupt
		ISR2 = Int_PS2_0;

		if (SendtoAUXFlag)
		{
			for (PS2DataPinStatusCounter = 0x00; PS2DataPinStatusCounter < 5;
					PS2DataPinStatusCounter++)
			{
				// DATA Line Status is high
				if (IS_MASK_SET(PSSTS1, DLS))
				{
					break;
				}
				else
				{
					// Delay 15.26 us
					WNCKR = 0x00;
				}
			}
		}
		else
		{
		}

		// Inhibit clock pin1
		PSCTL1 = PS2_InhibitMode;
		// Inhibit clock pin2
		//[51300_ps2] PSCTL2 = PS2_InhibitMode;
		// Inhibit clock pin3
		//[51300_ps2] PSCTL3 = PS2_InhibitMode;
		// Set PS2 0 service flag
		PS2_IRQ_Channel = 0;
		// Set main service flag
		F_Service_PS2 = 1;
		// clear start bit flag
		PS2StartBit = 0;
		PS2_SSIRQ_Channel = 0xFF;
		PS2PortxData[0] = PSDAT1;
	}
	else     // Start bit interrupt
	{
		// Inhibit clock pin2
		//[51300_ps2] PSCTL2 = PS2_InhibitMode;
		// Inhibit clock pin3
		//[51300_ps2] PSCTL3 = PS2_InhibitMode;
		// Disable all PS2 interrupt
		//[51300_ps2] IER2 &= ~(Int_PS2_0 + Int_PS2_1 + Int_PS2_2);
		IER2 &= ~(Int_PS2_0);
		// Write to clear all PS2 pending interrupt
		//[51300_ps2] ISR2 = (Int_PS2_0 + Int_PS2_1 + Int_PS2_2);
		ISR2 = (Int_PS2_0);
		// Set start bit flag
		PS2StartBit = 1;
		PS2_SSIRQ_Channel = 0;
		// Enable PS2 interrupt 0
		SET_MASK(IER2, Int_PS2_0);
	}

#endif //PS2_interface
#endif
	Hook_IRQ_INT20_PS2Interrupt0();
}

/**
 * ****************************************************************************
 * WKO[22]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT21_WKO22(void)
{
	Hook_IRQ_INT21_WKO22();
}

/**
 * ****************************************************************************
 * SMFI Semaphore Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT22_SMFISemaphore(void)
{
	Hook_IRQ_INT22_SMFISemaphore();
}

/**
 * ****************************************************************************
 * USB Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT23_Null(void)
{
	Hook_IRQ_INT23_Null();
}

/**
 * ****************************************************************************
 * KBC Input Buffer Full Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT24_KBCIBF(void)
{
	IrqLock_scan();
	CLEAR_MASK(IER3, Int_KBCIBF);
	ISR3 = Int_KBCIBF;
	F_Service_PCI = 1;
	Hook_IRQ_INT24_KBCIBF();
}

/**
 * ****************************************************************************
 * PMC Input Buffer Full Interrupt PMC1 Input Buffer Full Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT25_PMCPMC1IBF(void)
{
	if (IS_MASK_SET(PM2STS, P_IBF))   // 68/6C input buffer full
	{
		F_Service_PCI3 = 1;
	}
	else     // 62/66 input buffer full
	{
		F_Service_PCI2 = 1;
	}

	CLEAR_MASK(IER3, Int_PMCIBF);
	ISR3 = Int_PMCIBF;
	Hook_IRQ_INT25_PMCPMC1IBF();
}

/**
 * ****************************************************************************
 * PMC2 Output Buffer Empty Intr.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT26_PMC2OBE(void)
{
	Hook_IRQ_INT26_PMC2OBE();
}

/**
 * ****************************************************************************
 * PMC2 Input Buffer Full Intr.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT27_PMC2IBF(void)
{
	Hook_IRQ_INT27_PMC2IBF();
}

/**
 * ****************************************************************************
 * GINT from function 1 of GPD5
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT28_GINTofGPD5(void)
{
	Hook_IRQ_INT28_GINTofGPD5();
}

/**
 * ****************************************************************************
 * EGPC Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT29_Null(void)
{
	Hook_IRQ_INT29_Null();
}

/**
 * ****************************************************************************
 * External Timer 1 Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT30_ET1(void)
{
	/* Write to clear external timer 1 interrupt */
	ISR3 = Int_EXTimer;
	/* Request 1 mS timer service. */
	F_Service_MS_1 = 1;
	TIMER_1MS_TICKS++;
#if 1

	if (Hook_Only_Timer1msEvent()==Only_Timer1msEvent)
	{
	}
	else
	{
		/* to increase 1ms counter */
		Timer1msCounter++;

		if (Timer1msCounter>=10)
		{
			Timer1msCounter = 0x00;
		}

		if ((Timer1msCounter%5)==0)		/*0, 5*/
		{
			Service_Timer5msEventA++;
		}
		else if ((Timer1msCounter%5)==1) /*1, 6*/
		{
			Service_Timer5msEventB++;
		}
		else if (Timer1msCounter==2)
		{
			ISR_Timer10msEvent();
			Service_Timer10msEventA++;
		}
		else if (Timer1msCounter==3)
		{
			Service_Timer10msEventB++;
		}
		else if (Timer1msCounter==4)
		{
			Service_Timer10msEventC++;
		}
		else if (Timer1msCounter==7)
		{
			Timer10msCounterA++;

			if (Timer10msCounterA&1)
			{
				Service_Timer20msEventA++;
			}
			else
			{
				Timer10msCounterA = 0;
				Service_Timer20msEventB++;
			}
		}
		else if (Timer1msCounter==8)
		{
			Timer10msCounterB++;

			if (Timer10msCounterB>=10)
			{
				Timer10msCounterB = 0x00;
			}
			else if ((Timer10msCounterB%5)==0)	/*0,5*/
			{
				Service_Timer50msEventA++;
			}
			else if ((Timer10msCounterB%5)==1)	/*1,6*/
			{
				Service_Timer50msEventB++;
			}
			else if ((Timer10msCounterB%5)==2)	/*2,7*/
			{
				Service_Timer50msEventC++;
			}
			else if (Timer10msCounterB==3)
			{
				Service_Timer100msEventA++;
			}
			else if (Timer10msCounterB==4)
			{
				Service_Timer100msEventB++;
			}
			else if (Timer10msCounterB==8)
			{
				Service_Timer100msEventC++;
			}
			else if (Timer10msCounterB==9)
			{
				Timer100msCounterA ++;

				if (Timer100msCounterA>=10)
				{
					Timer100msCounterA = 0x00;
				}
				else if ((Timer100msCounterA%5)==0)	/*0,5*/
				{
					Service_Timer500msEventA++;
				}
				else if ((Timer100msCounterA%5)==1)	/*1,6*/
				{
					Service_Timer500msEventB++;
				}
				else if ((Timer100msCounterA%5)==2)	/*2,7*/
				{
					Service_Timer500msEventC++;
				}
				else if (Timer100msCounterA==3)
				{
					Service_Timer1SecEventA++;
				}
				else if (Timer100msCounterA==4)
				{
					Service_Timer1SecEventB++;
				}
				else if (Timer100msCounterA==8)
				{
					Service_Timer1SecEventC++;
				}
				else if (Timer100msCounterA==9)
				{
					Timer1secCounterA ++;

					if ((Timer1secCounterA%10)==0)
					{
						Service_Timer10SecEvent++;
					}

					if (Timer1secCounterA>=60)
					{
						Timer1secCounterA = 0x00;
						Service_Timer1MinEvent++;
					}
				}
			}
		}
	}

#endif
	Hook_IRQ_INT30_ET1();
}

/**
 * ****************************************************************************
 * WKO[21]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT31_WKO21(void)
{
	Hook_IRQ_INT31_WKO21();
}

/**
 * ****************************************************************************
 * GPINT0
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT32_GPINT0(void)
{
	Hook_IRQ_INT32_GPINT0();
}

/**
 * ****************************************************************************
 * GPINT1
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT33_GPINT1(void)
{
	Hook_IRQ_INT33_GPINT1();
}

/**
 * ****************************************************************************
 * GPINT2
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT34_GPINT2(void)
{
	Hook_IRQ_INT34_GPINT2();
}

/**
 * ****************************************************************************
 * GPINT3
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT35_GPINT3(void)
{
	Hook_IRQ_INT35_GPINT3();
}

/**
 * ****************************************************************************
 * CIR GPINT
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT36_CIRGPINT(void)
{
	Hook_IRQ_INT36_CIRGPINT();
}

/**
 * ****************************************************************************
 * SSPI Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT37_SSPI(void)
{
	Hook_IRQ_INT37_SSPI();
}

/**
 * ****************************************************************************
 * UART1 Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT38_UART1(void)
{
	Hook_IRQ_INT38_UART1();
}

/**
 * ****************************************************************************
 * UART2 Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT39_UART2(void)
{
	Hook_IRQ_INT39_UART2();
}

/**
 * ****************************************************************************
 * WKO[50]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT40_WKO50(void)
{
	Hook_IRQ_INT40_WKO50();
}

/**
 * ****************************************************************************
 * WKO[51]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT41_WKO51(void)
{
	Hook_IRQ_INT41_WKO51();
}

/**
 * ****************************************************************************
 * WKO[52]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT42_WKO52(void)
{
	Hook_IRQ_INT42_WKO52();
}

/**
 * ****************************************************************************
 * WKO[53]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT43_WKO53(void)
{
	Hook_IRQ_INT43_WKO53();
}

/**
 * ****************************************************************************
 * WKO[54]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT44_WKO54(void)
{
	Hook_IRQ_INT44_WKO54();
}

/**
 * ****************************************************************************
 * WKO[55]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT45_WKO55(void)
{
	Hook_IRQ_INT45_WKO55();
}

/**
 * ****************************************************************************
 * WKO[56]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT46_WKO56(void)
{
	Hook_IRQ_INT46_WKO56();
}

/**
 * ****************************************************************************
 * WKO[57]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT47_WKO57(void)
{
	Hook_IRQ_INT47_WKO57();
}

/**
 * ****************************************************************************
 * WKO[60]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT48_WKO60(void)
{
	Hook_IRQ_INT48_WKO60();
}

/**
 * ****************************************************************************
 * WKO[61]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT49_WKO61(void)
{
	Hook_IRQ_INT49_WKO61();
}

/**
 * ****************************************************************************
 * WKO[62]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT50_WKO62(void)
{
	Hook_IRQ_INT50_WKO62();
}

/**
 * ****************************************************************************
 * WKO[63]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT51_WKO63(void)
{
	Hook_IRQ_INT51_WKO63();
}

/**
 * ****************************************************************************
 * WKO[64]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT52_WKO64(void)
{
	Hook_IRQ_INT52_WKO64();
}

/**
 * ****************************************************************************
 * WKO[65]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT53_WKO65(void)
{
	Hook_IRQ_INT53_WKO65();
}

/**
 * ****************************************************************************
 * WKO[66]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT54_WKO66(void)
{
	Hook_IRQ_INT54_WKO66();
}

/**
 * ****************************************************************************
 * WKO[67]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT55_WKO67(void)
{
	Hook_IRQ_INT55_WKO67();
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
void ISR_CODE IRQ_INT56_RTCTAlarm1(void)
{
	Hook_IRQ_INT56_RTCTAlarm1();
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
void ISR_CODE IRQ_INT57_RTCTAlarm2(void)
{
	Hook_IRQ_INT57_RTCTAlarm2();
}

/**
 * ****************************************************************************
 * External Timer 2 Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT58_ET2(void)
{
	ISR7 = Int_ET2Intr;
	Hook_IRQ_INT58_ET2();
}

/**
 * ****************************************************************************
 * Deferred SPI Instruction Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT59_DeferredSPIInstruction(void)
{
	Hook_IRQ_INT59_DeferredSPIInstruction();
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT60_Null(void)
{
	Hook_IRQ_INT60_Null();
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT61_Null(void)
{
	Hook_IRQ_INT61_Null();
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT62_Null(void)
{
	Hook_IRQ_INT62_Null();
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT63_Null(void)
{
	Hook_IRQ_INT63_Null();
}

/**
 * ****************************************************************************
 * PMC2EX Output Buffer Empty Intr.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT64_PMC2EXOBE(void)
{
	Hook_IRQ_INT64_PMC2EXOBE();
}

/**
 * ****************************************************************************
 * PMC2EX Input Buffer Full Intr.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT65_PMC2EXIBF(void)
{
	Hook_IRQ_INT65_PMC2EXIBF();
}

/**
 * ****************************************************************************
 * PMC3 Output Buffer Empty Intr.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT66_PMC3OBE(void)
{
	Hook_IRQ_INT66_PMC3OBE();
}

/**
 * ****************************************************************************
 * PMC3 Input Buffer Full Intr.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT67_PMC3IBF(void)
{
	CLEAR_MASK(IER8, Int_PMC3IBF);
	ISR8 = Int_PMC3IBF;
	F_Service_PCI4 = 1;
	Hook_IRQ_INT67_PMC3IBF();
}

/**
 * ****************************************************************************
 * PMC4 Output Buffer Empty Intr.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT68_PMC4OBE(void)
{
	Hook_IRQ_INT68_PMC4OBE();
}

/**
 * ****************************************************************************
 * PMC4 Input Buffer Full Intr.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT69_PMC4IBF(void)
{
	CLEAR_MASK(IER8, Int_PMC4IBF);
	ISR8 = Int_PMC4IBF;
	F_Service_PCI5 = 1;
	Hook_IRQ_INT69_PMC4IBF();
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT70_Null(void)
{
	Hook_IRQ_INT70_Null();
}

/**
 * ****************************************************************************
 * I2BRAM Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT71_I2BRAM(void)
{
	Hook_IRQ_INT71_I2BRAM();
}

/**
 * ****************************************************************************
 * WKO[70]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT72_WKO70(void)
{
	Hook_IRQ_INT72_WKO70();
}

/**
 * ****************************************************************************
 * WKO[71]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT73_WKO71(void)
{
	Hook_IRQ_INT73_WKO71();
}

/**
 * ****************************************************************************
 * WKO[72]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT74_WKO72(void)
{
	Hook_IRQ_INT74_WKO72();
}

/**
 * ****************************************************************************
 * WKO[73]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT75_WKO73(void)
{
	Hook_IRQ_INT75_WKO73();
}

/**
 * ****************************************************************************
 * WKO[74]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT76_WKO74(void)
{
	Hook_IRQ_INT76_WKO74();
}

/**
 * ****************************************************************************
 * WKO[75]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT77_WKO75(void)
{
	Hook_IRQ_INT77_WKO75();
}

/**
 * ****************************************************************************
 * WKO[76]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT78_WKO76(void)
{
	Hook_IRQ_INT78_WKO76();
}

/**
 * ****************************************************************************
 * WKO[77]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT79_WKO77(void)
{
	Hook_IRQ_INT79_WKO77();
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT80_Null(void)
{
	Hook_IRQ_INT80_Null();
}

/**
 * ****************************************************************************
 * SMBus clock held interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT81_SMBusClockHeld(void)
{
	Hook_IRQ_INT81_SMBusClockHeld();
}

/**
 * ****************************************************************************
 * CEC interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT82_CEC(void)
{
	Hook_IRQ_INT82_CEC();
}

/**
 * ****************************************************************************
 * H2RAM LPC trigger
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT83_H2RAMLPC(void)
{
	Hook_IRQ_INT83_H2RAMLPC();
}

/**
 * ****************************************************************************
 * ISR of hardware key scan
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT84_KB_Valid(void)
{
	/* Hardware scan keyboard */
#ifdef KB_HW_KeyScan
	CLEAR_MASK(IER10, Int_KBSDVIntr);
	ISR10 = Int_KBSDVIntr;
	/* Post service request to scan internal keyboard. */
	F_Service_KEY = 1;
	Hook_IRQ_INT84_Null();
#endif /* #ifdef KB_HW_KeyScan #endif */
}

/**
 * ****************************************************************************
 * WKO[88]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT85_WKO88(void)
{
	Hook_IRQ_INT85_WKO88();
}

/**
 * ****************************************************************************
 * WKO[89]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT86_WKO89(void)
{
	Hook_IRQ_INT86_WKO89();
}

/**
 * ****************************************************************************
 * WKO[90]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT87_WKO90(void)
{
	Hook_IRQ_INT87_WKO90();
}

/**
 * ****************************************************************************
 * WKO[80]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT88_WKO80(void)
{
	Hook_IRQ_INT88_WKO80();
}

/**
 * ****************************************************************************
 * WKO[81]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT89_WKO81(void)
{
	Hook_IRQ_INT89_WKO81();
}

/**
 * ****************************************************************************
 * WKO[82]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT90_WKO82(void)
{
	Hook_IRQ_INT90_WKO82();
}

/**
 * ****************************************************************************
 * WKO[83]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT91_WKO83(void)
{
	Hook_IRQ_INT91_WKO83();
}

/**
 * ****************************************************************************
 * WKO[84]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT92_WKO84(void)
{
	Hook_IRQ_INT92_WKO84();
}

/**
 * ****************************************************************************
 * WKO[85]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT93_WKO85(void)
{
	Hook_IRQ_INT93_WKO85();
}

/**
 * ****************************************************************************
 * WKO[86]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT94_WKO86(void)
{
	Hook_IRQ_INT94_WKO86();
}

/**
 * ****************************************************************************
 * WKO[87]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT95_WKO87(void)
{
	Hook_IRQ_INT95_WKO87();
}

/**
 * ****************************************************************************
 * WKO[91]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT96_WKO91(void)
{
	Hook_IRQ_INT96_WKO91();
}

/**
 * ****************************************************************************
 * WKO[92]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT97_WKO92(void)
{
	Hook_IRQ_INT97_WKO92();
}

/**
 * ****************************************************************************
 * WKO[93]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT98_WKO93(void)
{
	Hook_IRQ_INT98_WKO93();
}

/**
 * ****************************************************************************
 * WKO[94]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT99_WKO94(void)
{
	Hook_IRQ_INT99_WKO94();
}

/**
 * ****************************************************************************
 * WKO[95]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT100_WKO95(void)
{
	Hook_IRQ_INT100_WKO95();
}

/**
 * ****************************************************************************
 * WKO[96]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT101_WKO96(void)
{
	Hook_IRQ_INT101_WKO96();
}

/**
 * ****************************************************************************
 * WKO[97]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT102_WKO97(void)
{
	Hook_IRQ_INT102_WKO97();
}

/**
 * ****************************************************************************
 * WKO[98]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT103_WKO98(void)
{
	Hook_IRQ_INT103_WKO98();
}

/**
 * ****************************************************************************
 * WKO[99]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT104_WKO99(void)
{
	Hook_IRQ_INT104_WKO99();
}

/**
 * ****************************************************************************
 * WKO[100]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT105_WKO100(void)
{
	Hook_IRQ_INT105_WKO100();
}

/**
 * ****************************************************************************
 * WKO[101]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT106_WKO101(void)
{
	Hook_IRQ_INT106_WKO101();
}

/**
 * ****************************************************************************
 * WKO[102]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT107_WKO102(void)
{
	Hook_IRQ_INT107_WKO102();
}

/**
 * ****************************************************************************
 * WKO[103]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT108_WKO103(void)
{
	Hook_IRQ_INT108_WKO103();
}

/**
 * ****************************************************************************
 * WKO[104]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT109_WKO104(void)
{
	Hook_IRQ_INT109_WKO104();
}

/**
 * ****************************************************************************
 * WKO[105]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT110_WKO105(void)
{
	Hook_IRQ_INT110_WKO105();
}

/**
 * ****************************************************************************
 * WKO[106]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT111_WKO106(void)
{
	Hook_IRQ_INT111_WKO106();
}

/**
 * ****************************************************************************
 * WKO[107]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT112_WKO107(void)
{
	Hook_IRQ_INT112_WKO107();
}

/**
 * ****************************************************************************
 * WKO[108]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT113_WKO108(void)
{
	Hook_IRQ_INT113_WKO108();
}

/**
 * ****************************************************************************
 * WKO[109]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT114_WKO109(void)
{
	Hook_IRQ_INT114_WKO109();
}

/**
 * ****************************************************************************
 * WKO[110]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT115_WKO110(void)
{
	Hook_IRQ_INT115_WKO110();
}

/**
 * ****************************************************************************
 * WKO[111]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT116_WKO111(void)
{
	Hook_IRQ_INT116_WKO111();
}

/**
 * ****************************************************************************
 * WKO[112]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT117_WKO112(void)
{
	Hook_IRQ_INT117_WKO112();
}

/**
 * ****************************************************************************
 * WKO[113]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT118_WKO113(void)
{
	Hook_IRQ_INT118_WKO113();
}

/**
 * ****************************************************************************
 * WKO[114]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT119_WKO114(void)
{
	Hook_IRQ_INT119_WKO114();
}

/**
 * ****************************************************************************
 * WKO[115]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT120_WKO115(void)
{
	Hook_IRQ_INT120_WKO115();
}

/**
 * ****************************************************************************
 * WKO[116]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT121_WKO116(void)
{
	Hook_IRQ_INT121_WKO116();
}

/**
 * ****************************************************************************
 * WKO[117]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT122_WKO117(void)
{
	Hook_IRQ_INT122_WKO117();
}

/**
 * ****************************************************************************
 * WKO[118]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT123_WKO118(void)
{
	Hook_IRQ_INT123_WKO118();
}

/**
 * ****************************************************************************
 * WKO[119]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT124_WKO119(void)
{
	Hook_IRQ_INT124_WKO119();
}

/**
 * ****************************************************************************
 * WKO[120]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT125_WKO120(void)
{
	Hook_IRQ_INT125_WKO120();
}

/**
 * ****************************************************************************
 * WKO[121]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT126_WKO121(void)
{
	Hook_IRQ_INT126_WKO121();
}

/**
 * ****************************************************************************
 * WKO[122]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT127_WKO122(void)
{
	Hook_IRQ_INT127_WKO122();
}

/**
 * ****************************************************************************
 * WKO[128]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT128_WKO128(void)
{
	Hook_IRQ_INT128_WKO128();
}

/**
 * ****************************************************************************
 * WKO[129]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT129_WKO129(void)
{
	Hook_IRQ_INT129_WKO129();
}

/**
 * ****************************************************************************
 * WKO[130]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT130_WKO130(void)
{
	Hook_IRQ_INT130_WKO130();
}

/**
 * ****************************************************************************
 * WKO[131]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT131_WKO131(void)
{
	Hook_IRQ_INT131_WKO131();
}

/**
 * ****************************************************************************
 * WKO[132]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT132_WKO132(void)
{
	Hook_IRQ_INT132_WKO132();
}

/**
 * ****************************************************************************
 * WKO[133]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT133_WKO133(void)
{
	Hook_IRQ_INT133_WKO133();
}

/**
 * ****************************************************************************
 * WKO[134]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT134_WKO134(void)
{
	Hook_IRQ_INT134_WKO134();
}

/**
 * ****************************************************************************
 * WKO[135]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT135_WKO135(void)
{
	Hook_IRQ_INT135_WKO135();
}

/**
 * ****************************************************************************
 * WKO[136]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT136_WKO136(void)
{
	Hook_IRQ_INT136_WKO136();
}

/**
 * ****************************************************************************
 * WKO[137]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT137_WKO137(void)
{
	Hook_IRQ_INT137_WKO137();
}

/**
 * ****************************************************************************
 * WKO[138]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT138_WKO138(void)
{
	Hook_IRQ_INT138_WKO138();
}

/**
 * ****************************************************************************
 * WKO[139]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT139_WKO139(void)
{
	Hook_IRQ_INT139_WKO139();
}

/**
 * ****************************************************************************
 * WKO[140]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT140_WKO140(void)
{
	Hook_IRQ_INT140_WKO140();
}

/**
 * ****************************************************************************
 * WKO[141]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT141_WKO141(void)
{
	Hook_IRQ_INT141_WKO141();
}

/**
 * ****************************************************************************
 * WKO[142]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT142_WKO142(void)
{
	Hook_IRQ_INT142_WKO142();
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT143_Null(void)
{
	Hook_IRQ_INT143_Null();
}

/**
 * ****************************************************************************
 * WKO[123]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT144_WKO123(void)
{
	Hook_IRQ_INT144_WKO123();
}

/**
 * ****************************************************************************
 * WKO[124]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT145_WKO124(void)
{
	Hook_IRQ_INT145_WKO124();
}

/**
 * ****************************************************************************
 * WKO[125]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT146_WKO125(void)
{
	Hook_IRQ_INT146_WKO125();
}

/**
 * ****************************************************************************
 * WKO[126]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT147_WKO126(void)
{
	Hook_IRQ_INT147_WKO126();
}

/**
 * ****************************************************************************
 * WKO[127]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT148_WKO127(void)
{
	Hook_IRQ_INT148_WKO127();
}

/**
 * ****************************************************************************
 * PMC5 output buffer empty interrupt.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT149_PMC5OBE(void)
{
	Hook_IRQ_INT149_PMC5OBE();
}

/**
 * ****************************************************************************
 * PMC5 input buffer full interrupt.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT150_PMC5IBF(void)
{
	Hook_IRQ_INT150_PMC5IBF();
}

/**
 * ****************************************************************************
 * Voltage comparator interrupt.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT151_VCI(void)
{
	Hook_IRQ_INT151_VCI();
}

/**
 * ****************************************************************************
 * PECI Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT152_PECI(void)
{
	ISR19 = Int_PECI;
	Hook_IRQ_INT152_PECI();
}

/**
 * ****************************************************************************
 * eSPI Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT153_eSPI(void)
{
	ISR19 = Int_eSPI;
	Hook_IRQ_INT153_eSPI();
}

/**
 * ****************************************************************************
 * eSPI VW Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
static BYTE vw3_pre_status;

void ISR_CODE IRQ_INT154_eSPIVW(void)
{
	ISR19 = Int_eSPIVW;
	BYTE temp = 0;
	/* get espi interrupt events */
	BYTE vwidx_updated = VWCTRL1;
	/* write-1 to clear */
	VWCTRL1 = vwidx_updated;

	if (vwidx_updated & BIT1)
	{
		temp = VWIDX3;
		temp ^= vw3_pre_status;

		if (temp & F_IDX3_PLTRST)
		{
			if (VWIDX3 & F_IDX3_PLTRST_VALID)
			{
				if (VWIDX3 & F_IDX3_PLTRST)
				{
					VWIDX6 =
						(F_IDX6_HOST_RST_ACK + F_IDX6_RCIN + F_IDX6_SMI + F_IDX6_SCI);
				}
				else
				{
					//plt_rst_interrupt_trigger();
				}
			}
		}

		vw3_pre_status = VWIDX3;
	}

	Hook_IRQ_INT154_eSPIVW();
}

/**
 * ****************************************************************************
 * Port 80h/81h Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT155_P80P81(void)
{
	ISR19 = Int_Port80;
	Hook_IRQ_INT155_P80P81();
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT156_Null(void)
{
	Hook_IRQ_INT156_Null();
}

/**
 * ****************************************************************************
 * External Timer 3 Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT157_ET3(void)
{
	Hook_IRQ_INT157_ET3();
}

/**
 * ****************************************************************************
 * Software Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT158_SW(void)
{
	ISR19 = Int_SWIntr;
	Hook_IRQ_INT158_SW();
}

/**
 * ****************************************************************************
 * PLL Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT159_PLL(void)
{
	ISR19 = Int_PLLIntr;
	Hook_IRQ_INT159_PLL();
}

/**
 * ****************************************************************************
 * SMBus E
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT160_SMBusE(void)
{
	CLEAR_MASK(IER20,Int_SMBUS4);
	ISR20 = Int_SMBUS4;
#ifdef SMBUS5_SUPPORT
	u8Service_SMBus5=1;
#endif
}

/**
 * ****************************************************************************
 * SMBus F
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT161_SMBusF(void)
{
	;
}

/**
 * ****************************************************************************
 * Crypto
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT162_Crypto(void)
{
	;
}

/**
 * ****************************************************************************
 * WKO[40]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT163_WKO40(void)
{
	;
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT164_Null(void)
{
	;
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT165_Null(void)
{
	;
}

/**
 * ****************************************************************************
 * WKO[45]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT166_WKO45(void)
{
	;
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT167_Null(void)
{
	;
}

/**
 * ****************************************************************************
 * WKO[46]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT168_WKO46(void)
{
	;
}

/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT169_Null(void)
{
	;
}

/**
 * ****************************************************************************
 * WKO[144]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT170_WKO144(void)
{
	;
}

/**
 * ****************************************************************************
 * WKO[145]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT171_WKO145(void)
{
	;
}

/**
 * ****************************************************************************
 * WKO[146]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT172_WKO146(void)
{
	;
}

/**
 * ****************************************************************************
 * WKO[147]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT173_WKO147(void)
{
	;
}

/**
 * ****************************************************************************
 * Debug_UART
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT174_Debug_UART(void)
{
	;
}

/**
 * ****************************************************************************
 * External Timer 4 Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT175_ET4(void)
{
	ISR21 = Int_ET4Intr;
	Hook_IRQ_INT175_ET4();
}


/**
 * ****************************************************************************
 * WKO[148]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT176_WKO148(void)
{
	;
}


/**
 * ****************************************************************************
 * WKO[149]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT177_WKO149(void)
{
	;
}


/**
 * ****************************************************************************
 * WKO[150]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT178_WKO150(void)
{
	;
}


/**
 * ****************************************************************************
 * WKO[151]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT179_WKO151(void)
{
	;
}


/**
 * ****************************************************************************
 * I3C_Master1
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT180_I3C_Master1(void)
{
	;
}


/**
 * ****************************************************************************
 * I3C_Master2
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT181_I3C_Master2(void)
{
	;
}


/**
 * ****************************************************************************
 * I3C_Slave1
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT182_I3C_Slave1(void)
{
	;
}


/**
 * ****************************************************************************
 * I3C_Slave2
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT183_I3C_Slave2(void)
{
	;
}


/**
 * ****************************************************************************
 * USB
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT184_USB(void)
{
	;
}


/**
 * ****************************************************************************
 * USB WDT
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT185_USB_WDT(void)
{
	;
}


/**
 * ****************************************************************************
 * WKO[152]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT186_WKO152(void)
{
	;
}


/**
 * ****************************************************************************
 * WKO[153]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT187_WKO153(void)
{
	;
}


/**
 * ****************************************************************************
 * WKO[154]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT188_WKO154(void)
{
	;
}


/**
 * ****************************************************************************
 * WKO[155]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT189_WKO155(void)
{
	;
}


/**
 * ****************************************************************************
 * WKO[156]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT190_WKO156(void)
{
	;
}


/**
 * ****************************************************************************
 * WKO[157]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT191_WKO157(void)
{
	;
}


/**
 * ****************************************************************************
 * WKO[158]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT192_WKO158(void)
{
	;
}


/**
 * ****************************************************************************
 * WKO[159]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT193_WKO159(void)
{
	;
}


/**
 * ****************************************************************************
 * WKO[160]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT194_WKO160(void)
{
	;
}


/**
 * ****************************************************************************
 * WKO[161]
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT195_WKO161(void)
{
	;
}


/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT196_Null(void)
{
	;
}


/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT197_Null(void)
{
	;
}


/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT198_Null(void)
{
	;
}


/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT199_Null(void)
{
	;
}


/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT200_Null(void)
{
	;
}


/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT201_Null(void)
{
	;
}


/**
 * ****************************************************************************
 * PMU_Calibration
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT202_PMU_Calibration(void)
{
	;
}


/**
 * ****************************************************************************
 * SMB_SlaveC
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT203_SMB_SlaveC(void)
{
	;
}


/**
 * ****************************************************************************
 * SMB_SlaveB
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT204_SMB_SlaveB(void)
{
	;
}


/**
 * ****************************************************************************
 * SMB_SlaveA
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT205_SMB_SlaveA(void)
{
	;
}


/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT206_Null(void)
{
	;
}


/**
 * ****************************************************************************
 * Null
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INT207_Null(void)
{
	;
}

/**
 * ****************************************************************************
 * ISR reserved
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ISR_CODE IRQ_INTxxx_Reserved(void)
{
}

/*
 * ****************************************************************************
 * IVT for Isr_Int1 function
 * ****************************************************************************
 */
const ISR_RODATA FUNCT_PTR_V_V IRQ_Service[] =
{
	IRQ_INT0_Null, //   INT0	Reserved
	IRQ_INT1_WKO20, //   INT1	WUC interrupt WUI0
	IRQ_INT2_KBCOBE, //   INT2	KBC output buffer empty interrupt
	IRQ_INT3_PMCPMC1OBE, //   INT3	PMC output buffer empty interrupt
	IRQ_INT4_SMBusD, //   INT4	SMBus D Interrupt
	IRQ_INT5_WKINTAD, //   INT5	WUC interrupt (WU10 ~ WU15)(WU40~47)
	IRQ_INT6_WKO23, //   INT6	WKO[23]
	IRQ_INT7_PWM, //   INT7	PWM interrupt

	IRQ_INT8_ADC, //   INT8  	ADC Interrupt
	IRQ_INT9_SMBusA, //   INT9  	SMB0 Interrupt
	IRQ_INT10_SMBusB, //   INT10 	SMB1 Interrupt
	IRQ_INT11_KBMatrixScan, //   INT11 	Key matrix scan Int
	IRQ_INT12_WKO26, //   INT12	WKO[26]
	IRQ_INT13_WKINTC, //   INT13	WUC interrupt KSI wake-up (WU30~37)
	IRQ_INT14_WKO25, //   INT14	WKO[25]
	IRQ_INT15_CIR, //   INT15 	CIR interrupt

	IRQ_INT16_SMBusC, //   INT16	SMB2 Interrupt
	IRQ_INT17_WKO24, //   INT17	WKO[24]
	IRQ_INT18_Null, //   INT18  --
	IRQ_INT19_Null, //   INT19  --
	IRQ_INT20_PS2Interrupt0, //   INT20 	PS2 P0 Interrupt
	IRQ_INT21_WKO22, //   INT21	WKO[22]
	IRQ_INT22_SMFISemaphore, //   INT22  SMFI Semaphore Interrupt
	IRQ_INT23_Null, //   INT23  --

	IRQ_INT24_KBCIBF, //   INT24 	KBC input buffer empty interrupt
	IRQ_INT25_PMCPMC1IBF, //   INT25 	PMC input buffer empty interrupt
	IRQ_INT26_PMC2OBE, //   INT26  PMC2 Output Buffer Empty Intr.
	IRQ_INT27_PMC2IBF, //   INT27  PMC2 Input Buffer Full Intr.
	IRQ_INT28_GINTofGPD5, //   INT28  GINT from function 1 of GPD5
	IRQ_INT29_Null, //   INT29  --
	IRQ_INT30_ET1, //   INT30	External Timer 1 Interrupt
	IRQ_INT31_WKO21, //   INT31		WKO[21]

	IRQ_INT32_GPINT0, //   INT32  GPINT0
	IRQ_INT33_GPINT1, //   INT33  GPINT1
	IRQ_INT34_GPINT2, //   INT34  GPINT2
	IRQ_INT35_GPINT3, //   INT35  GPINT3
	IRQ_INT36_CIRGPINT, //   INT36  CIR GPINT
	IRQ_INT37_SSPI, //   INT37  SSPI Interrupt
	IRQ_INT38_UART1, //   INT38  UART1 Interrupt
	IRQ_INT39_UART2, //   INT39  UART2 Interrupt

	IRQ_INT40_WKO50, //   INT40  WKO[50]
	IRQ_INT41_WKO51, //   INT41  WKO[51]
	IRQ_INT42_WKO52, //   INT42  WKO[52]
	IRQ_INT43_WKO53, //   INT43  WKO[53]
	IRQ_INT44_WKO54, //   INT44  WKO[54]
	IRQ_INT45_WKO55, //   INT45  WKO[55]
	IRQ_INT46_WKO56, //   INT46  WKO[56]
	IRQ_INT47_WKO57, //   INT47  WKO[57]

	IRQ_INT48_WKO60, //   INT48  WKO[60]
	IRQ_INT49_WKO61, //   INT49  WKO[61]
	IRQ_INT50_WKO62, //   INT50  WKO[62]
	IRQ_INT51_WKO63, //   INT51  WKO[63]
	IRQ_INT52_WKO64, //   INT52  WKO[64]
	IRQ_INT53_WKO65, //   INT53  WKO[65]
	IRQ_INT54_WKO66, //   INT54  WKO[66]
	IRQ_INT55_WKO67, //   INT55  WKO[67]

	IRQ_INT56_RTCTAlarm1,   //   INT56  RTCT Alarm1
	IRQ_INT57_RTCTAlarm2,   //   INT57  RTCT Alarm2
	IRQ_INT58_ET2, //   INT58  External Timer 2 Interrupt
	IRQ_INT59_DeferredSPIInstruction, //   INT59  Deferred SPI Instruction
	IRQ_INT60_Null, //   INT60  --
	IRQ_INT61_Null, //   INT61  --
	IRQ_INT62_Null, //   INT62  --
	IRQ_INT63_Null, //   INT63  --

	IRQ_INT64_PMC2EXOBE, //   INT64  PMC2EX Output Buffer Empty Intr.
	IRQ_INT65_PMC2EXIBF, //   INT65  PMC2EX Input Buffer Full Intr.
	IRQ_INT66_PMC3OBE, //   INT66  PMC3 Output Buffer Empty Intr.
	IRQ_INT67_PMC3IBF, //   INT67  PMC3 Input Buffer Full Intr.
	IRQ_INT68_PMC4OBE, //   INT68  PMC4 Output Buffer Empty Intr.
	IRQ_INT69_PMC4IBF, //   INT69  PMC4 Input Buffer Full Intr.
	IRQ_INT70_Null, //   INT70  --
	IRQ_INT71_I2BRAM, //   INT71  I2BRAM Interrupt

	IRQ_INT72_WKO70, //   INT72  WKO[70]
	IRQ_INT73_WKO71, //   INT73  WKO[71]
	IRQ_INT74_WKO72, //   INT74  WKO[72]
	IRQ_INT75_WKO73, //   INT75  WKO[73]
	IRQ_INT76_WKO74, //   INT76  WKO[74]
	IRQ_INT77_WKO75, //   INT77  WKO[75]
	IRQ_INT78_WKO76, //   INT78  WKO[76]
	IRQ_INT79_WKO77, //   INT79  WKO[77]

	IRQ_INT80_Null, //   INT80  --
	IRQ_INT81_SMBusClockHeld, //   INT81  SMBus clock held interrupt.
	IRQ_INT82_CEC, //   INT82  CEC interrupt.
	IRQ_INT83_H2RAMLPC, //   INT83  H2RAM LPC Trigger.
	IRQ_INT84_KB_Valid, //   INT84  KB scan data valid int
	IRQ_INT85_WKO88, //   INT85  WKO[88]
	IRQ_INT86_WKO89, //   INT86  WKO[89]
	IRQ_INT87_WKO90, //   INT87  WKO[90]

	IRQ_INT88_WKO80, //   INT88  WKO[80]
	IRQ_INT89_WKO81, //   INT89  WKO[81]
	IRQ_INT90_WKO82, //   INT90  WKO[82]
	IRQ_INT91_WKO83, //   INT91  WKO[83]
	IRQ_INT92_WKO84, //   INT92  WKO[84]
	IRQ_INT93_WKO85, //   INT93  WKO[85]
	IRQ_INT94_WKO86, //   INT94  WKO[86]
	IRQ_INT95_WKO87, //   INT95  WKO[87]

	IRQ_INT96_WKO91, //   INT96  WKO[91]
	IRQ_INT97_WKO92, //   INT97  WKO[92]
	IRQ_INT98_WKO93, //   INT98  WKO[93]
	IRQ_INT99_WKO94, //   INT99  WKO[94]
	IRQ_INT100_WKO95, //   INT100 WKO[95]
	IRQ_INT101_WKO96, //   INT101 WKO[96]
	IRQ_INT102_WKO97, //   INT102 WKO[97]
	IRQ_INT103_WKO98, //   INT103 WKO[98]

	IRQ_INT104_WKO99, //   INT104 WKO[99]
	IRQ_INT105_WKO100, //   INT105 WKO[100]
	IRQ_INT106_WKO101, //   INT106 WKO[101]
	IRQ_INT107_WKO102, //   INT107 WKO[102]
	IRQ_INT108_WKO103, //   INT108 WKO[103]
	IRQ_INT109_WKO104, //   INT109 WKO[104]
	IRQ_INT110_WKO105, //   INT110 WKO[105]
	IRQ_INT111_WKO106, //   INT111 WKO[106]

	IRQ_INT112_WKO107, //   INT112 WKO[107]
	IRQ_INT113_WKO108, //   INT113 WKO[108]
	IRQ_INT114_WKO109, //   INT114 WKO[109]
	IRQ_INT115_WKO110, //   INT115 WKO[110]
	IRQ_INT116_WKO111, //   INT116 WKO[111]
	IRQ_INT117_WKO112, //   INT117 WKO[112]
	IRQ_INT118_WKO113, //   INT118 WKO[113]
	IRQ_INT119_WKO114, //   INT119 WKO[114]

	IRQ_INT120_WKO115, //   INT120 WKO[115]
	IRQ_INT121_WKO116, //   INT121 WKO[116]
	IRQ_INT122_WKO117, //   INT122 WKO[117]
	IRQ_INT123_WKO118, //   INT123 WKO[118]
	IRQ_INT124_WKO119, //   INT124 WKO[119]
	IRQ_INT125_WKO120, //   INT125 WKO[120]
	IRQ_INT126_WKO121, //   INT126 WKO[121]
	IRQ_INT127_WKO122, //   INT127 WKO[122]

	IRQ_INT128_WKO128, //   INT128 WKO[128]
	IRQ_INT129_WKO129, //   INT129 WKO[129]
	IRQ_INT130_WKO130, //   INT130 WKO[130]
	IRQ_INT131_WKO131, //   INT131 WKO[131]
	IRQ_INT132_WKO132, //   INT132 WKO[132]
	IRQ_INT133_WKO133, //   INT133 WKO[133]
	IRQ_INT134_WKO134, //   INT134 WKO[134]
	IRQ_INT135_WKO135, //   INT134 WKO[135]

	IRQ_INT136_WKO136, //   INT134 WKO[136]
	IRQ_INT137_WKO137, //   INT134 WKO[137]
	IRQ_INT138_WKO138, //   INT134 WKO[138]
	IRQ_INT139_WKO139, //   INT134 WKO[139]
	IRQ_INT140_WKO140, //   INT134 WKO[140]
	IRQ_INT141_WKO141, //   INT134 WKO[141]
	IRQ_INT142_WKO142, //   INT134 WKO[142]
	IRQ_INT143_Null, //   INT143 --

	IRQ_INT144_WKO123, //   INT144 WKO[123]
	IRQ_INT145_WKO124, //   INT145 WKO[124]
	IRQ_INT146_WKO125, //   INT146 WKO[125]
	IRQ_INT147_WKO126, //   INT147 WKO[126]
	IRQ_INT148_WKO127, //   INT148 WKO[127]
	IRQ_INT149_PMC5OBE, //   INT149 PMC5 output buffer empty interrupt.
	IRQ_INT150_PMC5IBF, //   INT150 PMC5 input buffer full interrupt.
	IRQ_INT151_VCI, //   INT151 Voltage comparator interrupt.

	IRQ_INT152_PECI, //   INT152 PECI
	IRQ_INT153_eSPI, //   INT153 eSPI
	IRQ_INT154_eSPIVW, //   INT154 eSPI_VW
	IRQ_INT155_P80P81, //   INT155 P80/P81
	IRQ_INT156_Null, //   INT156 --
	IRQ_INT157_ET3, //   INT157 External Timer 3 Interrupt
	IRQ_INT158_SW, //   INT158 SoftWare
	IRQ_INT159_PLL, //   INT159 PLL Frequency Change Event

	IRQ_INT160_SMBusE, //   INT160 SMBus E Interrupt
	IRQ_INT161_SMBusF, //   INT161 SMBus F Interrupt
	IRQ_INT162_Crypto, //   INT162 Crypto
	IRQ_INT163_WKO40, //   INT163 WKO[40]
	IRQ_INT164_Null, //   INT164 --
	IRQ_INT165_Null, //   INT165 --
	IRQ_INT166_WKO45, //   INT166 WKO[45]
	IRQ_INT167_Null, //   INT167 --

	IRQ_INT168_WKO46, //   INT168 WKO[46]
	IRQ_INT169_Null, //   INT169 --
	IRQ_INT170_WKO144, //   INT170 WKO[144]
	IRQ_INT171_WKO145, //   INT171 WKO[145]
	IRQ_INT172_WKO146, //   INT172 WKO[146]
	IRQ_INT173_WKO147, //   INT173 WKO[147]
	IRQ_INT174_Debug_UART, //   INT174 Debug UART
	IRQ_INT175_ET4, //   INT175 External Timer 4 Interrupt

	IRQ_INT176_WKO148, //   INT176 WKO[148]
	IRQ_INT177_WKO149, //   INT177 WKO[149]
	IRQ_INT178_WKO150, //   INT178 WKO[150]
	IRQ_INT179_WKO151, //   INT179 WKO[151]
	IRQ_INT180_I3C_Master1, //   INT180 I3C Master 1
	IRQ_INT181_I3C_Master2, //   INT181 I3C Master 2
	IRQ_INT182_I3C_Slave1, //   INT182 I3C Slave 1
	IRQ_INT183_I3C_Slave2, //   INT183 I3C Slave 2

	IRQ_INT184_USB, //   INT184 USB
	IRQ_INT185_USB_WDT, //   INT185 USB WDT
	IRQ_INT186_WKO152, //   INT186 WKO[152]
	IRQ_INT187_WKO153, //   INT187 WKO[153]
	IRQ_INT188_WKO154, //   INT188 WKO[154]
	IRQ_INT189_WKO155, //   INT189 WKO[155]
	IRQ_INT190_WKO156, //   INT190 WKO[156]
	IRQ_INT191_WKO157, //   INT191 WKO[157]

	IRQ_INT192_WKO158, //   INT192 WKO[158]
	IRQ_INT193_WKO159, //   INT193 WKO[159]
	IRQ_INT194_WKO160, //   INT194 WKO[160]
	IRQ_INT195_WKO161, //   INT195 WKO[161]
	IRQ_INT196_Null, //   INT196 --
	IRQ_INT197_Null, //   INT197 --
	IRQ_INT198_Null, //   INT198 --
	IRQ_INT199_Null, //   INT199 --

	IRQ_INT200_Null, //   INT200 --
	IRQ_INT201_Null, //   INT201 --
	IRQ_INT202_PMU_Calibration, //   INT202 PMU Calibration
	IRQ_INT203_SMB_SlaveC, //   INT203 SMB_SlaveC
	IRQ_INT204_SMB_SlaveB, //   INT204 SMB_SlaveB
	IRQ_INT205_SMB_SlaveA, //   INT205 SMB_SlaveA
	IRQ_INT206_Null, //   INT206 --
	IRQ_INT207_Null, //   INT207 --
};

/**
 * ****************************************************************************
 * ISR for interrupt HW1
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
ulong_32 l_temp_evect;
void Section_Isr_Int1 Isr_Int1(void)
{
	l_temp_evect = csr_read(mcause);

	if (IS_MASK_SET(l_temp_evect, BIT31))   // if=1, is int, if =0 exception
	{
		l_temp_evect = IVECT;
		IVECT_BackUp = l_temp_evect;
		/* Dispatch to service handler. */
		(IRQ_Service[(l_temp_evect - 0x10)])();
		Hook_Isr_Int1();
	}
	else
	{
		General_Exception();
	}
}

/**
 * ****************************************************************************
 * The function of disable all interrupts
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void DisableAllInterrupt(void)
{
	DisableGlobalInt();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
}

/**
 * ****************************************************************************
 * The function of enable all interrupts
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void EnableAllInterrupt(void)
{
	EnableGlobalInt();
}

/**
 * ****************************************************************************
 * The function of enabling KBC Input Buffer Full (60 64 port)Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void EnableKBCIBFInt(void)
{
	SET_MASK(IER3, Int_KBCIBF);
}

/**
 * ****************************************************************************
 * The function of enabling PMC Input Buffer Full (62 66 68 6C port)Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void EnablePMCIBFInt(void)
{
	SET_MASK(IER3, Int_PMCIBF);
}

/**
 * ****************************************************************************
 * The function of enabling PMC3 Input Buffer Full (257 258 port)Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void EnablePMC3IBFInt(void)
{
	SET_MASK(IER8, Int_PMC3IBF);
}


/**
 * ****************************************************************************
 * The function of enabling PMC3 Input Buffer Full (257 258 port)Interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void EnablePMC4IBFInt(void)
{
	SET_MASK(IER8, Int_PMC4IBF);
}

/**
 * ****************************************************************************
 * The function of enabling interrupts
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void InitEnableInterrupt(void)
{
	ISR0 = 0xFF;
	ISR1 = 0xFF;
	ISR2 = 0xFF;
	ISR3 = 0xFF;
	ISR4 = 0xFF;
	ISR5 = 0xFF;
	ISR6 = 0xFF;
	ISR7 = 0xFF;
	ISR8 = 0xFF;
	ISR9 = 0xFF;
	ISR10 = 0xFF;
	ISR11 = 0xFF;
	ISR12 = 0xFF;
	ISR13 = 0xFF;
	ISR14 = 0xFF;
	ISR15 = 0xFF;
	ISR16 = 0xFF;
	ISR17 = 0xFF;
	ISR18 = 0xFF;
	ISR19 = 0xFF;
	ISR20 = 0xFF;
	EnableExternalInt();
	EnableAllInterrupt();
	//csr_set(mstatus, MSTATUS_MIE);
	/* enable global interrupt */
	// GIE_ENABLE(); //Andes
}

/**
 * ****************************************************************************
 * The function of enabling module interrupt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void EnableModuleInterrupt(void)
{
	/* Enable 60/64 port input buffer full interrup */
	EnableKBCIBFInt();
	/* Enable PMC Input Buffer Full (62 66 68 6C port)Interrupt */
	EnablePMCIBFInt();
	/* Enable PMC3 Input Buffer Full Interrupt */
	// Hank 20171219 +
#ifdef PM3_SUPPORT
	EnablePMC3IBFInt();
#endif
#ifdef PM4_SUPPORT
	EnablePMC4IBFInt();
#endif
	// Hank 20171219 -
	Hook_EnableInterrupt();
	/* enable all interrupts */
	EnableAllInterrupt();
}

/**
 * ****************************************************************************
 * Exception debug message dump function.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */

void Section_General_Exception General_Exception(void)
{
	TEST_DBG_EPC = csr_read(mepc);
	TEST_DBG_IDE = csr_read(mideleg);
	TEST_DBG_EDE = csr_read(medeleg);
	TEST_DBG_CAUSE = csr_read(mcause);
	RamDebug(0xA5);
	RamDebug(0x5A);
	RamDebug(0xFE);

	while (1)
	{
		_nop_();
	}
}
/**
 * ****************************************************************************
 * HW0 ISR
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Section_Interrupt_HW0 Interrupt_HW0(void)
{
	while (1)
		;
}

/**
 * ****************************************************************************
 * HW1 ISR
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Section_Interrupt_HW1 Interrupt_HW1(void)
{
	Isr_Int1();
}



/*
 * ****************************************************************************
 *
 * ****************************************************************************
 */
void hal_Get_MIE(void)
{
	TEST_DBG_Mstatus = csr_read(mstatus);
	TEST_DBG_MIE = csr_read(mie);
}

void hal_reStore_MIE(void)
{
	csr_write(mstatus,TEST_DBG_Mstatus);
	csr_write(mie,TEST_DBG_MIE);
}
/**
 * ****************************************************************************
 *
 *
 * @return
 *
 * @parameter
 * int_op
 *
 * ****************************************************************************
 */
inline unsigned int hal_global_int_ctl(int int_op)
{
	int ret = int_op;

	if (int_op == HAL_DISABLE_INTERRUPTS)
	{
		csr_clear(mstatus, MSTATUS_MIE);
		csr_clear(mie, MIE_MEIE);
	}
	else
	{
		csr_set(mie, MIE_MEIE);
		csr_set(mstatus, MSTATUS_MIE);
	}

	return ret ? !HAL_DISABLE_INTERRUPTS : HAL_DISABLE_INTERRUPTS;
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
void EnableGlobalInt(void)
{
	//csr_set(mie, MIE_MEIE);
	hal_global_int_ctl(HAL_ENABLE_INTERRUPTS);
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
void DisableGlobalInt(void)
{
	//csr_clear(mie, MIE_MEIE);
	hal_global_int_ctl(HAL_DISABLE_INTERRUPTS);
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
void EnableExternalInt(void)
{
	csr_set(mie, MIE_MEIE);
}


