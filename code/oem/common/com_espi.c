/**
 * @file
 * @copyright Copyright (c) Quanta Computer Inc. All rights reserved.
 * @brief OEM eSPI access interface for C code files.
 *
 * This file provides the necessary definitions, structures, and function prototypes
 * to facilitate access to the Enhanced Serial Peripheral Interface (eSPI) for OEM
 * applications. It is intended for use in Quanta OEM firmware and software projects
 * that require direct or abstracted communication with eSPI devices.
 *
 * The interface abstracts low-level hardware operations, ensuring safe and efficient
 * access to eSPI peripherals, and is designed to be compatible with Quanta's
 * proprietary hardware platforms.
 *
 * Usage of this file and its contents is restricted to authorized Quanta OEM projects.
 * Redistribution or modification without explicit permission from Quanta Computer Inc.
 * is strictly prohibited.
 */

#include "..\include.h"
#include <string.h>

#ifdef PECI_OVER_ESPI_INTERRUPT_MODE


/****************************************************

(eSPI slave 0/EC)
PUT_OOB_DATA[0]		Dest Slave Addr [7:1] = 07h (eSPI slave 0/EC)		0x0E
PUT_OOB_DATA[1]		Command Code = 01h (PECI Command)				0x01
PUT_OOB_DATA[2]		Byte Count = M
PUT_OOB_DATA[3]		Source Slave Address [7:1] =10h (PCH) 1			0x21
PUT_OOB_DATA[4]		PECI Response/Error Status
PUT_OOB_DATA[5]		1st Data (optionally PECI Completion Code)
PUT_OOB_DATA[6]		2st Data
...
*****************************************************/
void Process_eSPI_OOB_Data(void)
{
	BYTE chgline = 0;
	BYTE i;
#ifdef Support_eRPMC
	BYTE ptr, len, flg;
#endif
	/* store Put_OOB Length to eSPI_OOB_PACKET[6] */
	eSPI_PUT_OOB_Length = ESOCTRL4;

	for (i = 0; i < eSPI_PUT_OOB_Length; i++)
	{
		eSPI_OOB_Data[i] = PUT_OOB_DATA[i];
	}

#ifdef Support_eRPMC
	eRPMC_ExtendedStatus = 0x00;
	eRPMC_Out_Message_Cnt = 0; // reset out message counter

	// check SMBus Hearer & MCTP Header
	if ((eSPI_OOB_Data[0] == eRPMC_Dest_EC) &&
			(eSPI_OOB_Data[1] == eRPMC_MCTP_SMB_CMD) &&
			(eSPI_OOB_Data[3] == eRPMC_Src_PCH))
	{
		ptr = 9; // eRPMC In Message packet start
		len = eSPI_OOB_Data[2] - 6; // eRPMC In Message Byte Count
		flg = eSPI_OOB_Data[7];

		// Start of Message flag
		if (flg & MCTP_SOM)
		{
			eRPMC_Device = eSPI_OOB_Data[ptr];
			eRPMC_In_Message_Cnt = 0; // reset in message counter
			ptr += 1; // skip RPMC Device #
			len -= 1;
		}

		for (i = 0; i < len; i++)
		{
			eRPMC_In_Message[eRPMC_In_Message_Cnt] = eSPI_OOB_Data[ptr + i];
			eRPMC_In_Message_Cnt++;
		}

		// End of Message flag
		if (flg & MCTP_EOM)
		{
			// OOB Command
			Process_eRPMC_OOB_Command();
			eRPMC_In_Message_Cnt = 0; // reset in message counter
			// OOB Response
			Process_eRPMC_OOB_Response();
		}

		u8_OOB_center_wait = 10;// oob center (peci center) wait 50 ms
		chgline = 1;
	}

#endif
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE

	if ((eSPI_OOB_Data[0] == 0x0E) &&
			(eSPI_OOB_Data[1] == 0x01) &&
			(eSPI_OOB_Data[3] == 0x21))
	{
		F_Service_OOB = 1;
		memcpy((BYTE*)eSPI_OOB_Data_1, (BYTE*)eSPI_OOB_Data, eSPI_PUT_OOB_Length);
		eSPI_PUT_OOB_Length_1 = eSPI_PUT_OOB_Length;
		eSPI_PUT_OOB_Cycle_IN = 1;
	}

#endif
	//	ESOCTRL0 = PUT_OOB_STATUS; // write clear for next OOB receive
	ESOCTRL0 = (PUT_OOB_STATUS + eRPMCSTS); // write clear for next OOB receive
#ifdef Support_eRPMC

	if (eRPMC_Out_Message_Cnt != 0)
	{
		// Initiate a upstream transation
		if (OOB_Check_Upstream_Busy() == FALSE)
		{
			eRPMC_RamDebug(0x70);
		}

		ESUCTRL0 |= Upstream_EN; // set upstream enable
		ESUCTRL0 |= Upstream_GO; // set upstream go

		if (OOB_Check_Upstream_Done() == FALSE)
		{
			eRPMC_RamDebug(0x71);
		}

		if (eRPMC_ExtendedStatus != eRPMC_Successful_Completion)
		{
			eRPMC_Error_Record(); // save error log
		}

		chgline = 1;
	}

	if (chgline)
	{
		ExRamDebugLine();
	}

#endif
}

/**
 * @brief Checks for pending eSPI OOB (Out-Of-Band) commands and processes them if present.
 *
 * This function examines the ESOCTRL0 register to determine if the PUT_OOB_STATUS flag is set,
 * indicating that there is OOB data to be processed. If the flag is set, it calls
 * Process_eSPI_OOB_Data() to handle the OOB command.
 */
void check_erpmc_oob_commands(void)
{
	if (ESOCTRL0 & PUT_OOB_STATUS)
	{
		Process_eSPI_OOB_Data();
	}
}
#endif
