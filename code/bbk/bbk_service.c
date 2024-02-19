/*----------------------------------------------------------------------------
 * Filename: BBK_SERVICE.C  For Chipset: ITE.IT85XX
 *
 * Function: Boot block main service function
 *
 * Copyright (c) 2012 - , ITE Tech. Inc. All Rights Reserved.
 *
 * You may not present,reproduce,distribute,publish,display,modify,adapt,
 * perform,transmit,broadcast,recite,release,license or otherwise exploit
 * any part of this publication in any form,by any means,without the prior
 * written permission of ITE Tech. Inc.
 *---------------------------------------------------------------------------*/

#include "..\include.h"
#include "oem_include.h"
#include "BBK_INCLUDE.H"




//----------------------------------------------------------------------------
// FUNCTION: Boot block by-pass power button function
//----------------------------------------------------------------------------
void OEM_BOOTBLOCK BBK_Hook_5msTimerEvent(void)
{
	//WorkAround for BIOS send mailbox cmd
	//    if(BRAM[0])
	//        BRAM[0] = 0x00;
	//WorkAround for acpi smbus cmd
	//    if(SMB_PRTC)
	//    {
	//        SMB_STS = 0x5A;
	//        SMB_PRTC = 0x00;
	//    }
	//    BBK_SysPowerContrl();
}

//----------------------------------------------------------------------------
// Boot block 10ms time base event
//----------------------------------------------------------------------------
void OEM_BOOTBLOCK BBK_10msTimerEvent(void)
{
	//BBK_CheckSBPowerButton();
}

//----------------------------------------------------------------------------
// Boot block 50ms time base event
//----------------------------------------------------------------------------
void OEM_BOOTBLOCK BBK_50msTimerEvent(void)
{
}

//----------------------------------------------------------------------------
// Boot block 100ms time base event
//----------------------------------------------------------------------------
void OEM_BOOTBLOCK BBK_100msTimerEvent(void)
{
}

//----------------------------------------------------------------------------
// Boot block 500ms time base event
//----------------------------------------------------------------------------
void OEM_BOOTBLOCK BBK_500msTimerEvent(void)
{
	//
}

//----------------------------------------------------------------------------
// Boot block 1sec time base event
//----------------------------------------------------------------------------
void OEM_BOOTBLOCK BBK_1secTimerEvent(void)
{
	AC_LED_INVERSE();
	PWRLED_INVERSE();
}

//----------------------------------------------------------------------------
// Boot block 5ms time base event
//----------------------------------------------------------------------------
void OEM_BOOTBLOCK BBK_5msTimerEvent(void)
{
	//BYTE index;
	Timer1msCounter++;                  // 5 ms
	BBK_Hook_5msTimerEvent();

	if (Timer1msCounter%2 ==0x00)       // 10 ms
	{
		BBK_10msTimerEvent();
	}

	if (Timer1msCounter%10 ==0x00)      // 50 ms
	{
		BBK_50msTimerEvent();
	}

	if (Timer1msCounter%20 ==0x00)      // 100 ms
	{
		BBK_100msTimerEvent();
	}

	if (Timer1msCounter%100 ==0x00)     // 500 ms
	{
		BBK_500msTimerEvent();
	}

	if (Timer1msCounter%200 ==0x00)     // 1 sec
	{
		BBK_1secTimerEvent();
		Timer1msCounter = 0x00;
	}
}


//----------------------------------------------------------------------------
// FUNCTION: Boot block recover main function
//----------------------------------------------------------------------------
void OEM_BOOTBLOCK BBK_Recovery(void)
{
    ET1CNTLHR = 0x00;
    ET1CNTLLR = 32*5;
	ISR3 = Int_EXTimer;   
	do
	{
		if (ISR3&Int_EXTimer)                    // 5ms time base
		{
			BBK_5msTimerEvent();
		    /* 5ms of 32.768KHz */
		    ET1CNTLHR = 0x00;
		    ET1CNTLLR = 32*5;
			ISR3 = Int_EXTimer;    
		}
	}while (1);
}



void OEM_BOOTBLOCK BBK_DelayXms(BYTE bMS)
{
	#if 1
	/* Disable ext timer4 interrupt */
	ISR21 = Int_ET4Intr;
	_nop_();
	_nop_();
	_nop_();
	_nop_();

	for (; bMS!=0; bMS--)
	{
		ET4CNTLLR = 32;
		while (IS_MASK_CLEAR(ETWCTRL,ET4TC));
	}
	ET4CNTLLR = 0;
	#endif
}




