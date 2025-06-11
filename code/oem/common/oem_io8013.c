/**
 * @file
 * @copyright Copyright (c) Quanta Computer Inc. OEM 8013.
 * @brief Provides functions and definitions for accessing I/O expanders.
 *
 * This file contains C code interfaces to interact with I/O expander devices,
 * enabling configuration and control of additional input/output pins beyond the
 * native capabilities of the main processor. The implementation abstracts the
 * low-level hardware access, allowing for flexible integration with various
 * I/O expander models supported by the OEM 8013 platform.
 *
 * @note Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the copyright notice and this
 * permission notice appear in all copies.
 */

/* Include all header file */
#include "..\include.h"
#include "oem_include.h"

#if (IO8013_SUPPORT)
#define IOExtenderAddr      0x40
#define IOExtenderChannel   SMbusCh4

/**
 * @brief Initializes the IO Extender (IT8013FN/CX) GPIO configuration.
 *
 * This function configures the direction, interrupt source, interrupt compare,
 * and interrupt enable registers for the IO Extender device. It also sets the
 * initial output status of the GPIO pins based on the system power state.
 * 
 * GPIO Pin Mapping:
 *  - GP7: TS_RST#_EC        (OUTPUT, default=0)
 *  - GP6: TS_OFF#_EC        (OUTPUT, default=0)
 *  - GP5: DISABLE_KB#       (INPUT,  default=1)
 *  - GP4: CAPSLED#          (OUTPUT, default=0)
 *  - GP3: TP_DISABLE#       (OUTPUT, default=0)
 *  - GP2: ISH_PWR_OFF#_EC   (OUTPUT, default=0)
 *  - GP1: WWAN_PWR_OFF#     (OUTPUT, default=0)
 *  - GP0: WWAN_DET#         (INPUT,  default=1)
 *
 * Sequence:
 * 1. Set GPIO direction (input/output) via IO_GPIODIR.
 * 2. Configure interrupt source via IO_GPIOINTSSR.
 * 3. Set interrupt compare register (IO_GPIOCR) based on current input values.
 * 4. Enable GPIO interrupts via IO_GPIOINTER.
 * 5. Clear interrupt status by reading IO_GPIOIR.
 * 6. Set GPIO output values based on system state (S5 or not).
 * 7. Mirror output status for verification.
 * 8. Set initialization status flag.
 *
 * Any SMBus communication failure will abort the initialization.
 */
void IOExtender_Init(void)
{
	UINT8 data1 = 0;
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

	SET_MASK(u8IO_Status, IO_InitOK);
	return ;
}


/**
 * @brief Services the IO Extender hardware.
 *
 * This function handles the initialization and periodic servicing of an IO Extender device.
 * It manages initialization delays, checks for initialization success or failure, and retries
 * initialization if necessary. If initialization fails after several attempts, it sets a failure status.
 * The function also handles IO alert events by reading input pin statuses and updates output pin values
 * if there are changes. Communication with the IO Extender is performed over SMBus.
 *
 * Operational flow:
 * - Waits for an initialization delay counter to expire before proceeding.
 * - Exits if the IO Extender is stopped.
 * - Attempts to initialize the IO Extender if it is not already initialized or failed.
 *   - Retries initialization up to a set count, toggling reset and applying delays between attempts.
 *   - Marks the initialization as failed if retries are exhausted.
 * - If initialization has failed, exits early.
 * - On IO alert, reads the input pin status; increments a debug counter on failure.
 * - If output pin status has changed, writes the new value to the IO Extender and reads back to confirm.
 */
void IOExtender_Service(void)
{
	if (u16IO_InitDelayCnt)
	{
		u16IO_InitDelayCnt--;
		return;
	}

	if (IS_MASK_SET(u8IO_Status, IO_Stop))
	{
		return;
	}

	if (IS_MASK_CLEAR(u8IO_Status, IO_InitOK+IO_InitFail))
	{
		IOExtender_Init();

		if (IS_MASK_CLEAR(u8IO_Status, IO_InitOK))
		{
			u8IO_InitFailCnt++;
			IO_RstOn();
			DelayXms(10);
			IO_RstOff();
			u16IO_InitDelayCnt = 200;
		}

		if (u8IO_InitFailCnt > 10)
		{
			SET_MASK(u8IO_Status, IO_InitFail);
		}

		return;
	}

	if (IS_MASK_SET(u8IO_Status, IO_InitFail))
	{
		return;
	}

	if (Read_IOAlert())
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

	if (u8GPO_Pin_Status_Mirror != u8GPO_Pin_Status)
	{
		if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPIOSOV, &u8GPO_Pin_Status, 0)) { return; }

		if (!bRWSMBus(IOExtenderChannel, SMbusRB, IOExtenderAddr, IO_GPIOSOV, &u8GPO_Pin_Status_Mirror, 0)) { return; }
	}
}

/**
 * @brief Writes to and then reads from an I/O extender via SMBus.
 *
 * This function performs a write operation to the I/O extender using the SMBus protocol,
 * followed by a read operation to verify or mirror the written value. It uses the
 * `bRWSMBus` function for both operations, passing the appropriate parameters for write
 * and read actions.
 *
 * @return BYTE Returns 1 if both the write and read operations succeed; otherwise, returns 0.
 */
BYTE IO_Externder_Wr(void)
{
	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_GPIOSOV, &u8GPO_Pin_Status, 0)) { return 0; }

	if (!bRWSMBus(IOExtenderChannel, SMbusRB, IOExtenderAddr, IO_GPIOSOV, &u8GPO_Pin_Status_Mirror, 0)) { return 0;  }

	return 1;
}

#endif /* (IO8013_SUPPORT) */

