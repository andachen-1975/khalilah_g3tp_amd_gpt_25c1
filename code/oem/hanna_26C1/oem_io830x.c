/**
 * @file oem830x_io_exp.h
 * @copyright Copyright (c) Quanta Computer Inc. All rights reserved.
 * @brief Header file for OEM 830x IO Expander access functions.
 *
 * This file provides the interface and necessary definitions for accessing and controlling
 * IO expanders on the OEM 830x platform. It includes function prototypes, macros, and data
 * structures required for communication with the IO expander hardware.
 *
 * The implementation enables initialization, configuration, and data transfer operations
 * between the main controller and the IO expander devices, supporting various use cases
 * such as GPIO extension and peripheral management.
 *
 * Usage of this file and its contents is subject to the terms and conditions defined by
 * Quanta Computer Inc. Redistribution or modification without explicit permission is prohibited.
 */

/* Include all header file */
#include "..\include.h"
#include "oem_include.h"

#if (IO830x_SUPPORT)
#define IOExtenderChannel	SMbusCh2
#define IOExtenderAddr		0x42

#define USE_IT8300			FALSE	/* True: Use IT8300/False: Use IT8308 */

/**
 * @brief Initializes the IO Extender by configuring its registers via SMBus.
 *
 * This function sets up the IO Extender by writing configuration values to various
 * control and data registers. It configures the direction and pull settings for
 * multiple IO ports (A, B, C, D, E) depending on the hardware configuration.
 * The function uses the bRWSMBus function to communicate with the IO Extender over SMBus.
 *
 * The initialization includes:
 * - Setting input mode and pull-down for port A (and B if USE_IT8300 is defined).
 * - Enabling extended access and configuration.
 * - Setting output mode for port C, D, and E as required.
 * - Initializing port data registers and backing up their values.
 * - Reading initial key states and updating status flags.
 *
 * If any SMBus write operation fails, the function returns early.
 *
 * @note Some register configurations and operations are conditional on the USE_IT8300 macro.
 * @note The function updates several global variables for backup and status.
 */
void IOExtender_Init(void)
{
	UINT8 data1 = 0;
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

	u8IO_GPDRC = 0x00;

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_PDRGC, &u8IO_GPDRC, 0)) { return; }

	u8IO_GPDRC_BACKUP = u8IO_GPDRC;
#if (USE_IT8300)
	u8IO_GPDRD = 0x00;

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_PDRGD, &u8IO_GPDRD, 0)) { return; }

	u8IO_GPDRD_BACKUP = u8IO_GPDRD;
#endif
	//u8IO_GPDRE = 0x30;	/* CAPS_LOCK_LED#(IO_GPE4) and TPLED#(IO_GPE5) is low active */
	u8IO_GPDRE = 0x00;
	/* Set IO8303 GPDRE default */
	/* CAPS_LOCK_LED#(IO_GPE4) and TPLED#(IO_GPE5) is low active */
	IO_CAPS_LED_OFF();
	IO_TP_LED_OFF();
#if (SUPPORT_DDS_PANEL)
	IO_EC_BKOFF_ON();
	IO_PANEL_RESET_OFF();
#endif

	if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_PDRGE, &u8IO_GPDRE, 0)) { return; }

	u8IO_GPDRE_BACKUP = u8IO_GPDRE;
	bRWSMBus(IOExtenderChannel, SMbusRB, IOExtenderAddr, IO_PDRGA, &data1, 0);
	u8IO_KeyRd = ~data1;
	u8IO_KeyRdTemp = u8IO_KeyRd;
#if (USE_IT8300)
	bRWSMBus(IOExtenderChannel, SMbusRB, IOExtenderAddr, IO_PDRGB, &data1, 0);
	u8IO_GPDRB = data1;
	u8IO_GPDRB_BACKUP = data1;
#endif
	SET_MASK(u8IO_Status, IO_InitOK);
	return ;
}

/**
 * @brief Services the IO Extender by handling initialization, debounce, and IO read/write operations.
 *
 * This function manages the IO Extender state machine, including initialization, debounce logic,
 * and communication with the IO Extender device over SMBus. It handles power sequencing, initialization
 * delays, failure counting, and read/write operations to various IO registers. The function also manages
 * backup and update of IO port data, and supports conditional compilation for additional features.
 *
 * Operation flow:
 * - Checks if the power sequence is complete; if not, resets IO status and initializes delay counters.
 * - Waits for the initialization delay to expire before proceeding.
 * - Handles IO stop and initialization failure states.
 * - Attempts to initialize the IO Extender, with retries and failure counting.
 * - Performs software debounce for IO switches.
 * - If an IO alert is detected, reads key and port data from the IO Extender.
 * - If no alert, updates IO port data if changes are detected, writing to the IO Extender as needed.
 *
 * Conditional compilation:
 * - Additional IO port handling is included if USE_IT8300 is defined.
 *
 * Note:
 * - Relies on several global variables and macros for state management and hardware interaction.
 * - Uses SMBus communication functions for IO Extender access.
 */
void IOExtender_Service(void)
{
	UINT8 data1;
	UINT8 data2;

	if (IS_MASK_CLEAR(u8PowerSeq_Flag, PCH_Power_On))
	{
		u8IO_Status = 0;
		u8IO_KeyRd = 0xFF;
		u8IO_KeyRdTemp = u8IO_KeyRd;
		u16IO_InitDelayCnt = 200;		// Delay 200ms init
		u8IO_InitFailCnt = 0;
		return;
	}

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

	IOExtender_SwDebounce();

	if (Read_IOAlert())
	{
		data1 = 0x5a;
#if 1

		if (bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_ECA, &data1, 0))
		{
			if (bRWSMBus(IOExtenderChannel, SMbusRB, IOExtenderAddr, IO_PDRGA, &data2, 0))
			{
				u8IO_KeyRdTemp = ~data2;
				//u8IO_KeyRd = ~data2;
				//F_Service_KEY = 1;
			}

#if (USE_IT8300)

			if (bRWSMBus(IOExtenderChannel, SMbusRB, IOExtenderAddr, IO_PDRGB, &data2, 0))
			{
				u8IO_GPDRB = data2;
				u8IO_GPDRB_BACKUP = data2;
			}

#endif
		}

#else

		if (bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_ECA, &data1, 0))
		{
			if (bRWSMBus(IOExtenderChannel, SMbusRB, IOExtenderAddr, IO_PDRGA, &data2, 0))
			{
				u8IO_KeyRdTemp = ~data2;
				//u8IO_KeyRd = ~data2;
				//F_Service_KEY = 1;
			}
		}

#endif
	}
	else
	{
		if (u8IO_GPDRC_BACKUP != u8IO_GPDRC)
		{
			if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_PDRGC, &u8IO_GPDRC, 0)) { return; }

			u8IO_GPDRC_BACKUP = u8IO_GPDRC;
		}

#if (USE_IT8300)

		if (u8IO_GPDRD_BACKUP != u8IO_GPDRD)
		{
			if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_PDRGD, &u8IO_GPDRD, 0)) { return; }

			u8IO_GPDRD_BACKUP = u8IO_GPDRD;
		}

#endif

		if (u8IO_GPDRE_BACKUP != u8IO_GPDRE)
		{
			if (!bRWSMBus(IOExtenderChannel, SMbusWB, IOExtenderAddr, IO_PDRGE, &u8IO_GPDRE, 0)) { return; }

			u8IO_GPDRE_BACKUP = u8IO_GPDRE;
		}
	}
}


//KB_DEBUOUNCE_TEST
//timer base 1ms
#define IOdebounce	9	//ms
/**
 * @brief Performs software debounce on IO extender key inputs.
 *
 * This function checks each of the 8 IO key inputs for changes by comparing the
 * temporary key read value (`u8IO_KeyRdTemp`) with the current key read value (`u8IO_KeyRd`).
 * If a difference is detected for a key, a debounce counter (`IO_DebounceCnt[i]`) is incremented.
 * When the counter reaches the debounce threshold (`IOdebounce`), the key state is updated,
 * the debounce counter is reset, and a service flag (`F_Service_KEY`) is set to indicate
 * that a key event has occurred. If no change is detected, the debounce counter is reset.
 *
 * This mechanism helps to filter out spurious transitions (bounces) on the key inputs,
 * ensuring that only stable key presses or releases are registered.
 */
void IOExtender_SwDebounce(void)
{
	BYTE i;

	for (i=0; i<8; i++)
	{
		if (IS_MASK_SET(u8IO_KeyRdTemp,BIT(i)) != IS_MASK_SET(u8IO_KeyRd,BIT(i)))
		{
			IO_DebounceCnt[i]++;

			if (IO_DebounceCnt[i] >= IOdebounce)
			{
				F_Service_KEY = 1;
				IO_DebounceCnt[i] = 0;
				CLEAR_MASK(u8IO_KeyRd, BIT(i));

				if (IS_MASK_SET(u8IO_KeyRdTemp, BIT(i)))
				{
					SET_MASK(u8IO_KeyRd, BIT(i));
				}
			}
		}
		else
		{
			IO_DebounceCnt[i] = 0;
		}
	}
}

#endif

