/*
 * TITLE: OEM_ESPI_IF.C - eSPI function routine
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



#if (IO830x_SUPPORT)

#define IOExtenderAddr		0x42
#define IOExtenderChannel	SMbusCh2

#define Read_IO8308Alert()			Read_IOAlert()

#define USE_IT8300		FALSE	// FALSE : use 8308

void IOExtender_Init(void)
{
	BYTE data1 = 0;
	data1 = (INPUT+PULL_DW);

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRA0, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRA1, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRA2, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRA3, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRA4, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRA5, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRA6, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRA7, &data1, 0))	{ return; }

#if (USE_IT8300)
	data1 = (INPUT+PULL_DW);

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRB0, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRB1, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRB2, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRB3, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRB4, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRB5, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRB6, &data1, 0))	{ return; }

#endif
	data1 = 0x01;

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_EAE, &data1, 0))		{ return; }

	data1 = 0x5A;

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_ECA, &data1, 0))		{ return; }

	data1 = OUTPUT;

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRC0, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRC1, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRC2, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRC3, &data1, 0))	{ return; }

#if (USE_IT8300)

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRC4, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRC5, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRC6, &data1, 0))	{ return; }

#endif
#if (USE_IT8300)
	data1 = OUTPUT;

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRD0, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRD1, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRD2, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRD3, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRD4, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRD5, &data1, 0))	{ return; }

#endif
	data1 = OUTPUT;

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRE0, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRE2, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRE3, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRE4, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRE5, &data1, 0))	{ return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPCRE6, &data1, 0))	{ return; }

	//IO_GPDRC = 0x0C;
	IO_GPDRC = 0x00;

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_PDRGC, &IO_GPDRC, 0)) { return; }

	IO_GPDRC_BACKUP = IO_GPDRC;
#if (USE_IT8300)
	IO_GPDRD = 0x00;

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_PDRGD, &IO_GPDRD, 0)) { return; }

	IO_GPDRD_BACKUP = IO_GPDRD;
#endif
	//IO_GPDRE = 0x29;
	IO_GPDRE = 0x50;

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_PDRGE, &IO_GPDRE, 0)) { return; }

	IO_GPDRE_BACKUP = IO_GPDRE;
	bRWSMBus(IOExtenderChannel, SMbusRB, IOExtenderAddr, IO_PDRGA, &data1, 0);
	IO_KeyRd = ~data1;
	IO_KeyRdTemp = IO_KeyRd;
#if (USE_IT8300)
	bRWSMBus(IOExtenderChannel, SMbusRB, IOExtenderAddr, IO_PDRGB, &data1, 0);
	IO_GPDRB = data1;
	IO_GPDRB_BACKUP = data1;
#endif
	SET_MASK(IO_STATUS0, IO_InitOK);
	return ;
}

void IOExtender_Service(void)
{
	BYTE data1;
	BYTE data2;

	if (IS_MASK_CLEAR(u8PowerSeq_Flag, PCH_Power_On))
	{
		IO_STATUS0 = 0;
		IO_KeyRd = 0xFF;
		IO_KeyRdTemp = IO_KeyRd;
		IO_InitDelayCnt = 200;		// Delay 200ms init
		IO_InitFailCnt = 0;
		return;
	}

	if (IO_InitDelayCnt)
	{
		IO_InitDelayCnt--;
		return;
	}

	if (IS_MASK_SET(IO_STATUS0, IO_Stop))
	{
		return;
	}

	if (IS_MASK_CLEAR(IO_STATUS0, IO_InitOK+IO_InitFail))
	{
		IOExtender_Init();

		if (IS_MASK_CLEAR(IO_STATUS0, IO_InitOK))
		{
			IO_InitFailCnt++;
			IO_RstOn();
			DelayXms(10);
			IO_RstOff();
			IO_InitDelayCnt = 200;
		}

		if (IO_InitFailCnt > 10)
		{
			SET_MASK(IO_STATUS0, IO_InitFail);
		}

		return;
	}

	if (IS_MASK_SET(IO_STATUS0, IO_InitFail))
	{
		return;
	}

	IOExtender_SwDebounce();

	if (Read_IO8308Alert())
	{
		data1 = 0x5a;
#if 1

		if (bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_ECA, &data1, 0))
		{
			if (bRWSMBus(IOExtenderChannel, SMbusRB, IOExtenderAddr, IO_PDRGA, &data2, 0))
			{
				IO_KeyRdTemp = ~data2;
				//IO_KeyRd = ~data2;
				//F_Service_KEY = 1;
			}

#if (USE_IT8300)

			if (bRWSMBus(IOExtenderChannel, SMbusRB, IOExtenderAddr, IO_PDRGB, &data2, 0))
			{
				IO_GPDRB = data2;
				IO_GPDRB_BACKUP = data2;
			}

#endif
		}

#else

		if (bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_ECA, &data1, 0))
		{
			if (bRWSMBus(IOExtenderChannel, SMbusRB, IOExtenderAddr, IO_PDRGA, &data2, 0))
			{
				IO_KeyRdTemp = ~data2;
				//IO_KeyRd = ~data2;
				//F_Service_KEY = 1;
			}
		}

#endif
	}
	else
	{
		if (IO_GPDRC_BACKUP != IO_GPDRC)
		{
			if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_PDRGC, &IO_GPDRC, 0)) { return; }

			IO_GPDRC_BACKUP = IO_GPDRC;
		}

#if (USE_IT8300)

		if (IO_GPDRD_BACKUP != IO_GPDRD)
		{
			if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_PDRGD, &IO_GPDRD, 0)) { return; }

			IO_GPDRD_BACKUP = IO_GPDRD;
		}

#endif

		if (IO_GPDRE_BACKUP != IO_GPDRE)
		{
			if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_PDRGE, &IO_GPDRE, 0)) { return; }

			IO_GPDRE_BACKUP = IO_GPDRE;
		}
	}
}


//KB_DEBUOUNCE_TEST
//timer base 1ms
#define IOdebounce	9	//ms
void IOExtender_SwDebounce(void)
{
	BYTE i;

	for (i=0; i<8; i++)
	{
		if (IS_MASK_SET(IO_KeyRdTemp,BIT(i)) != IS_MASK_SET(IO_KeyRd,BIT(i)))
		{
			IO_DebounceCnt[i]++;

			if (IO_DebounceCnt[i] >= IOdebounce)
			{
				F_Service_KEY = 1;
				IO_DebounceCnt[i] = 0;
				CLEAR_MASK(IO_KeyRd, BIT(i));

				if (IS_MASK_SET(IO_KeyRdTemp, BIT(i)))
				{
					SET_MASK(IO_KeyRd, BIT(i));
				}
			}
		}
		else
		{
			IO_DebounceCnt[i] = 0;
		}
	}
}


//WU101,    BIT5,      WUEMR10,WUESR10,Reserved   , Int_WKO101,  IER13,ISR13//  WUI53_GPB0  INT106
void IOExtender_IntEnable(void)
{
	WUESR10 = BIT5;
	SET_MASK(WUEMR10, BIT5);            // 1 :  wake-up Falling-edge
	ISR13 = Int_WKO101;
	IER13 |= Int_WKO101;
}



void IOExtender_IntDisable(void)
{
	CLEAR_MASK(IER13, Int_WKO101);
	ISR13 = Int_WKO101;
	WUESR10 = BIT5;
}


#endif




