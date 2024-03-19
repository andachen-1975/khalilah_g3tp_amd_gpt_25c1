/*
 * TITLE: OEM_ASM.C - Assembly function code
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

#if (IO8013_SUPPORT)


#define IOExtenderAddr      0x40
#define IOExtenderChannel   SMbusCh4

#define Read_IO8013Alert()			Read_IOAlert()


void IOExtender_Init(void)
{
	//BYTE failCnt = 0;
	BYTE data1 = 0;
	/*
	 * X3C(Wikus) U4900 IT8013FN/CX
	 * ---------------------------------------------
	 * GP7		TS_RST#_EC			OUTPUT		0
	 * GP6  	TS_OFF#_EC			OUTPUT		0
	 * GP5  	DISABLE_KB#			INPUT		1
	 * GP4     	CAPSLED#			OUTPUT		0
	 * GP3		TP_DISABLE#			OUTPUT		0
	 * GP2      ISH_PWR_OFF#_EC		OUTPUT		0
	 * GP1     	WWAN_PWR_OFF#		OUTPUT		0
	 * GP0     	WWAN_DET#			INPUT		1
	 */
	/* Set GPI or GPO.                 GP7, GP7, GP5, GP4  ;  GP3, GP2, GP1, GP0 */
	data1 = 0x21;                   /*  0    0    1    0   ;   0    0    0    1  */

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPIODIR, &data1, 0))	{ return; }

	/* Set interrupt source            GP7, GP7, GP5, GP4  ;  GP3, GP2, GP1, GP0 */
	data1 = 0x00;                   /*  0    0    1    0   ;   0    0    0    1  */

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPIOINTSSR, &data1, 0))	{ return; }

	/* Set interrupt compare Reg       GP7, GP7, GP5, GP4  ;  GP3, GP2, GP1, GP0
	 * 1. read back gpi value ,
	 * 2. ~ value and write to IO_GPIOCR
	 */
	if (!bRWSMBus(IOExtenderChannel, SMbusRB, IOExtenderAddr, IO_GPIOIR, &u8GPI_Pin_Status, 0)) { return; }

	u8GPI_Pin_Status = u8GPI_Pin_Status&0x21;
	/* Set GPI interrupt Enable        GP7, GP7, GP5, GP4  ;  GP3, GP2, GP1, GP0 */
	data1 = 0x21;                   /*  0    0    1    0   ;   0    0    0    1  */

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPIOINTER, &data1, 0)) { return; }

	/* Clear interrupt status */
	if (!bRWSMBus(IOExtenderChannel, SMbusRB, IOExtenderAddr, IO_GPIOIR, &data1, 0)) { return; }

	if (SystemIsS5)
	{
		u8GPO_Pin_Status = 0x00;
	}
	else
	{
		u8GPO_Pin_Status = 0x80;
	}

	/* Set GPO STATUS. */
	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPIOSOV, &u8GPO_Pin_Status, 0)) { return; }

	if (!bRWSMBus(IOExtenderChannel, SMbusRB, IOExtenderAddr, IO_GPIOSOV, &u8GPO_Pin_Status_Mirror, 0)) { return; }

	SET_MASK(u8IO_Status0,IO_InitOK);
	return ;
}


void IOExtender_Service(void)
{
	//BYTE data1;
	//BYTE data2;
	if (u8IO_delayTimer1)
	{
		u8IO_delayTimer1--;
		return;
	}

	if (IS_MASK_SET(u8IO_Status0,IO_Stop))
	{
		return;
	}

	if (IS_MASK_CLEAR(u8IO_Status0,IO_InitOK+IO_InitFail))
	{
		IOExtender_Init();

		if (IS_MASK_CLEAR(u8IO_Status0,IO_InitOK))
		{
			u8IO_delayTimer0++;
			IO_RstOn();
			DelayXms(10);
			IO_RstOff();
			u8IO_delayTimer1 = 200;
		}

		if (u8IO_delayTimer0>10)
		{
			SET_MASK(u8IO_Status0,IO_InitFail);
		}

		return;
	}

	if (IS_MASK_SET(u8IO_Status0,IO_InitFail))
	{
		return;
	}

	if (Read_IO8013Alert())
	{
		/*
		 * 1. read back gpi value ,
		 * 2. ~ value and write to IO_GPIOCR
		 */
		if (bRWSMBus(IOExtenderChannel, SMbusRB, IOExtenderAddr, IO_GPIOIR, &u8GPI_Pin_Status, 0))
		{
			u8GPI_Pin_Status = u8GPI_Pin_Status&0x21;
		}
		else
		{
			u8IO_DBG++;
		}
	}
	else
	{
	}

	if (u8GPO_Pin_Status_Mirror!=u8GPO_Pin_Status)
	{
		if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPIOSOV, &u8GPO_Pin_Status, 0)) { return; }

		if (!bRWSMBus(IOExtenderChannel, SMbusRB, IOExtenderAddr, IO_GPIOSOV, &u8GPO_Pin_Status_Mirror, 0)) { return; }
	}
}


BYTE IO_Externder_Wr(void)
{
	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPIOSOV, &u8GPO_Pin_Status, 0)) { return 0; }

	if (!bRWSMBus(IOExtenderChannel, SMbusRB, IOExtenderAddr, IO_GPIOSOV, &u8GPO_Pin_Status_Mirror, 0)) { return 0;  }

	return 1;
}

//WU101,    BIT5,      WUEMR10,WUESR10,Reserved   , Int_WKO101,  IER13,ISR13//  WUI53_GPB0  INT106
//WU90,     BIT2,      WUEMR9, WUESR9, Reserved   , Int_WKO90   ,IER10,ISR10//  WUI42_GPH6 INT87 
void IOExtender_IntEnable(void)
{
	WUESR9 = BIT2;

	if (Read_IO8013Alert())
	{
		CLEAR_MASK(WUEMR9, BIT2);   /* 0 : wake-up Rising-edge */
	}
	else
	{
		SET_MASK(WUEMR9, BIT2);     /* 1 : wake-up Falling-edge */
	}

	ISR10 = Int_WKO90;
	IER10|= Int_WKO90;
}

void IOExtender_IntDisable(void)
{
	CLEAR_MASK(IER10,Int_WKO90);
	ISR10 = Int_WKO90;
	WUESR9 = BIT2;
}

#endif /* (IO8013_SUPPORT) */

