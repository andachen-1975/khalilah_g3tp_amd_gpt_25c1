/*
 * TITLE: OEM_PECI.C - intel PECI control function code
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

/*
 * Local Parameter Process Definition
 */
#define DEBUG_EC_PECI	FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_PECI)
	#define ECPECI_RamDebug(x)		RamDebug(x)
#else
	#define ECPECI_RamDebug(x)   	{}
#endif

void TxMsg_Prochot(UINT8 Value)
{
#ifdef UART_DEBUG
	UINT8 val = 0;

	if (Value)
	{
		val = 1;
	}

	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_Power))
	{
		static const char msgPROCHOT[] = "PROCHOT (%d) \n\r ";
		my_print2(0, msgPROCHOT, (unsigned int)val);
	}

#endif
}

#ifdef PECI_SUPPORT
/**
 * @brief Initializes the PECI (Platform Environment Control Interface) hardware.
 *
 * This function configures and enables the PECI interface. If PECI over eSPI support
 * is enabled (PECI_OVER_ESPI_SUPPORT), it sets the appropriate flag to enable PECI
 * from OOB (Out-Of-Band) communication. Otherwise, it enables the PECI hardware,
 * clears the frequency selection bits, and sets the PECI frequency to 1MHz.
 *
 * Conditional compilation is used to handle different initialization paths depending
 * on whether PECI over eSPI is supported.
 */
void Init_PECI(void)
{
#ifdef PECI_OVER_ESPI_SUPPORT

	if (1)
	{
		SET_MASK(u8OOB_PECI_Flag, peci_from_oob_enable);
	}
	else
	{
		/* Enable PECI */
		GCR2 |= PECIE;
		CLEAR_MASK(HOCTL2R, BIT0 + BIT1 + BIT2);
		/* PECI frequency is 1MHz */
		SET_MASK(HOCTL2R, BIT0);
	}

#else
	/* Enable PECI */
	GCR2 |= PECIE;
	CLEAR_MASK(HOCTL2R, BIT0 + BIT1 + BIT2);
	/* PECI frequency is 1MHz */
	SET_MASK(HOCTL2R, BIT0);
#endif
}

/**
 * @brief Enables the PECI (Platform Environment Control Interface) module.
 *
 * This function activates the PECI interface by calling the PECI_ON() macro,
 * which is responsible for powering on or initializing the PECI hardware.
 */
void PECI_Enable(void)
{
	PECI_ON();
}

/**
 * @brief Disables the PECI (Platform Environment Control Interface) module.
 *
 * This function turns off or disables the PECI hardware interface by calling
 * the PECI_OFF() macro or function. Use this function to ensure that the PECI
 * interface is properly shut down when it is no longer needed.
 */
void PECI_Disable(void)
{
	PECI_OFF();
}

/**
 * @brief Initializes the PECI timeout timer.
 *
 * This function enables the ETimer_T with a timeout value of 30 units.
 * It is typically used to set up a timer for PECI (Platform Environment Control Interface)
 * operations to ensure they do not exceed a specified duration.
 */
void PECI_InitTimeOutTimer(void)
{
	Enable_ETimer_T(30);
}

/**
 * @brief Calculates and updates the PECI CRC8 value using the provided source byte.
 *
 * This function performs a CRC8 calculation on the input byte (`sourceUINT8`)
 * and updates the global variable `PECI_Crc8` accordingly. The calculation is
 * performed only if the `PECI_Softwave_AWFCS` macro is enabled.
 *
 * The function uses bitwise operations and conditional logic to process the
 * input byte and apply the CRC8 polynomial, with specific handling for the
 * most significant bit (BIT7) at each step.
 *
 * @param sourceUINT8 The input byte to be included in the CRC8 calculation.
 */
void PECI_CalcCRC8(UINT8 sourceUINT8)
{
#if (PECI_Softwave_AWFCS)
	UINT8 u8_crc_data;
	PECI_Crc8 ^= sourceUINT8;
	u8_crc_data = PECI_Crc8;

	if (IS_MASK_CLEAR(u8_crc_data, BIT7))
	{
		u8_crc_data = u8_crc_data << 1;
		PECI_Crc8 ^= u8_crc_data;
	}
	else
	{
		u8_crc_data = u8_crc_data << 1;
		PECI_Crc8 ^= 0x09;
		PECI_Crc8 ^= u8_crc_data;
	}

	if (IS_MASK_CLEAR(u8_crc_data, BIT7))
	{
		u8_crc_data = u8_crc_data << 1;
		PECI_Crc8 ^= u8_crc_data;
	}
	else
	{
		u8_crc_data = u8_crc_data << 1;
		PECI_Crc8 ^= 0x07;
		PECI_Crc8 ^= u8_crc_data;
	}

#endif
}

/**
 * @brief Enables the PECI host interface by setting the appropriate control bits.
 *
 * This function sets the FIFO clear, frame check sequence error abort,
 * PECI host enable, and control bits in the HOCTLR register to enable
 * the PECI host functionality.
 */
void PECI_HostEnable(void)
{
	HOCTLR |= (FIFOCLR+FCSERR_ABT+PECIHEN+CONCTRL);
}

/**
 * @brief Disables the PECI host interface.
 *
 * This function sets the HOCTLR register to 0x08, which disables the PECI (Platform Environment Control Interface)
 * host functionality. Use this function when the PECI host interface needs to be turned off.
 */
void PECI_HostDisable(void)
{
	HOCTLR = 0x08;
}

/**
 * @brief Controls the PECI host by setting specific control bits.
 *
 * This function sets the specified control bits in the HOCTLR register
 * to manage the PECI (Platform Environment Control Interface) host behavior.
 *
 * @param control The control bits to set in the HOCTLR register.
 */
void PECI_HostControl(UINT8 control)
{
	HOCTLR |= control;
}

/**
 * @brief Checks if the PECI host is busy or free, with timeout handling.
 *
 * This function initializes a timeout timer and continuously checks the host status.
 * If the host is free before the timer overflows, it returns 0x01.
 * If the timer overflows before the host becomes free, it returns 0x00.
 * The function stops the timer before returning.
 *
 * @return UINT8 Returns 0x01 if the host is free, 0x00 if timeout occurs or host remains busy. (>30ms)
 */
UINT8 PECI_CheckHostBusy(void)
{
	BYTE result;
	/* pre-set time out */
	result = 0x00;
	PECI_InitTimeOutTimer();

	while (1)
	{
		/* No overflow */
		if (Check_ETimer_T_Overflow() == ExTimerNoOverflow)
		{
			/* Host free */
			if (IS_MASK_CLEAR(HOSTAR, HOBY))
			{
				result = 0x01;
				break;
			}
			/* Host Busy */
			else
			{
			}
		}
		/* time out */
		else
		{
			result = 0x00;
			break;
		}
	}

	Stop_ETimer_T();
	return (result);
}

/**
 * @brief Checks if the PECI host operation has finished.
 *
 * This function initializes a timeout timer and polls the PECI host status register (HOSTAR)
 * until either a timeout occurs or a terminal status is detected. It checks for various error
 * conditions and resets or reinitializes the PECI interface as needed. The function returns
 * a result indicating whether the operation finished successfully or encountered an error.
 *
 * @return UINT8
 *         - 0x01: Operation finished successfully.
 *         - 0x00: Operation encountered an error (timeout or PECI error).
 */
UINT8 PECI_CheckHostFinish(void)
{
	UINT8 u8_peci_err, u8_peci_sts, u8_peci_res;
	u8_peci_err = 0x04;			/* Pre-set error */
	PECI_InitTimeOutTimer();

	while (Check_ETimer_T_Overflow() == ExTimerNoOverflow)
	{
		u8_peci_sts = HOSTAR;

		if (u8_peci_sts != 0x00)
		{
			if (IS_MASK_SET(u8_peci_sts, EXTERR+BUSERR))
			{
				SET_MASK(RSTC4, BIT4);		/* Reset PECI interface */
				Init_PECI();
				u8_peci_err = 0x02;
				break;
			}
			else if (IS_MASK_SET(u8_peci_sts, RD_FCS_ERR+WR_FCS_ERR+TEMPERR))
			{
				Init_PECI();
				u8_peci_err = 0x01;
				break;
			}
			else if (IS_MASK_SET(u8_peci_sts, FINISH))
			{
				u8_peci_err = 0x00;
				break;
			}
		}
	}

	if (u8_peci_err != 0x00)
	{
		u8_peci_res = 0x00;		/* Error */
	}
	else
	{
		u8_peci_res = 0x01;		/* Finish */
	}

	Stop_ETimer_T();
	return (u8_peci_res);
}

/**
 * @brief Resets the PECI (Platform Environment Control Interface) status.
 *
 * This function sets the HOSTAR register to 0xFE, which is typically used to
 * clear or reset the PECI status flags. The exact behavior depends on the
 * hardware specification for the HOSTAR register.
 */
void ResetPECIStatus(void)
{
	HOSTAR = 0xFE;
}

/**
 * @brief Initiates a PECI (Platform Environment Control Interface) ping operation.
 *
 * This function enables the PECI host, sets the target address, write length, and read length,
 * and starts the PECI transaction if the host is not busy. It waits for the transaction to finish,
 * then disables the PECI host and resets the PECI status.
 *
 * @param addr     The PECI target address.
 * @param ReadLen  The number of bytes to read.
 * @param WriteLen The number of bytes to write.
 *
 * @return UINT8   Returns 0x01 if the PECI transaction completed successfully, 0x00 otherwise.
 */
UINT8 PECI_Ping(UINT8 addr, UINT8 ReadLen, UINT8 WriteLen)
{
	UINT8 u8_peci_done;
	u8_peci_done = 0x00;
	PECI_HostEnable();
	HOTRADDR = addr;
	HOWRLR = WriteLen;
	HORDLR = ReadLen;

	if (PECI_CheckHostBusy())
	{
		PECI_HostControl(START);

		if (PECI_CheckHostFinish())
		{
			u8_peci_done = 0x01;
		}
	}

	PECI_HostDisable();
	ResetPECIStatus();
	return (u8_peci_done);
}

#if 0
/**
 * @brief Performs a PECI (Platform Environment Control Interface) GetDIB (Device Info Block) transaction.
 *
 * This function initiates a PECI GetDIB command to the specified address, reads the requested number of bytes,
 * and stores them in the provided buffer. It handles enabling/disabling the PECI host, setting up the transaction,
 * and checking for completion.
 *
 * @param addr      The PECI target address.
 * @param ReadData  Pointer to the buffer where the read data will be stored.
 * @param ReadLen   Number of bytes to read from the PECI device.
 * @param WriteLen  Number of bytes to write to the PECI device (usually 0 for GetDIB).
 *
 * @return UINT8    Returns 0x01 if the transaction was successful and data was read, 0x00 otherwise.
 */
UINT8 PECI_GetDIB(UINT8 addr, UINT8 *ReadData, UINT8 ReadLen, UINT8 WriteLen)
{
	UINT8 u8_peci_done, u8_peci_index;
	u8_peci_done = 0x00;
	PECI_HostEnable();
	HOTRADDR = addr;
	HOWRLR = WriteLen;
	HORDLR = ReadLen;
	HOCMDR = PECI_CMD_GetDIB;

	if (PECI_CheckHostBusy())
	{
		PECI_HostControl(START);

		if (PECI_CheckHostFinish())
		{
			for (u8_peci_index=0x00; u8_peci_index<HORDLR; u8_peci_index++)
			{
				*(ReadData+u8_peci_index)=HORDDR;
			}

			u8_peci_done = 0x01;
		}
	}

	PECI_HostDisable();
	ResetPECIStatus();
	return (u8_peci_done);
}
#endif

#if (PECI_RD_CPU_TEMP)
/**
 * @brief Retrieves the temperature from a PECI (Platform Environment Control Interface) device.
 *
 * This function initiates a PECI transaction to read the temperature from a device at the specified address.
 * It configures the PECI host controller, sends the appropriate command based on the domain, and reads the
 * temperature data into the provided buffer if the transaction completes successfully.
 *
 * @param addr      The PECI address of the target device.
 * @param ReadData  Pointer to a buffer where the read temperature data will be stored.
 * @param Domain    The domain to select the temperature source (typically 0 or 1).
 * @param ReadLen   Number of bytes (2 bytes) to read from the device.
 * @param WriteLen  Number of bytes (1 byte) to write to the device.
 *
 * @return UINT8    Returns 0x01 if the temperature was successfully read, 0x00 otherwise.
 */
UINT8 PECI_GetTemp(UINT8 addr, UINT8 *ReadData, UINT8 Domain, UINT8 ReadLen, UINT8 WriteLen)
{
	UINT8 u8_peci_done;
	u8_peci_done = 0x00;
	PECI_HostEnable();
	HOTRADDR = addr;
	HOWRLR = WriteLen;
	HORDLR = ReadLen;

	if (Domain < 2)
	{
		HOCMDR = PECI_CMD_GetTemp+Domain;
	}
	else
	{
		HOCMDR = PECI_CMD_GetTemp;
	}

	if (PECI_CheckHostBusy())
	{
		PECI_HostControl(START);

		if (PECI_CheckHostFinish())
		{
			*ReadData = HORDDR;
			*(++ReadData) = HORDDR;
			u8_peci_done = 0x01;
		}
	}

	PECI_HostDisable();
	ResetPECIStatus();
	return (u8_peci_done);
}
#endif

/**
 * @brief Reads package configuration data from a PECI (Platform Environment Control Interface) device.
 *
 * This function initiates a PECI RdPkgConfig command to read configuration data from a specified
 * package domain. It handles command setup, retries, and reads the response data into the provided buffer.
 *
 * @param addr      The PECI target address.
 * @param ReadData  Pointer to the buffer where the read data will be stored.
 * @param Domain    The domain to read from (typically 0 or 1).
 * @param Retry     Retry count or index for the command.
 * @param Index     Index value for the RdPkgConfig command.
 * @param LSB       Least significant byte of the parameter.
 * @param MSB       Most significant byte of the parameter.
 * @param ReadLen   Number of bytes (2/3/5 bytes) to read from the PECI device.
 * @param WriteLen  Number of bytes (5 bytes) to write to the PECI device.
 *
 * @return UINT8    Returns 1 if the read operation is successful and the completion code is valid,
 *                  otherwise returns 0.
 */
UINT8 PECI_RdPkgConfig(UINT8 addr, UINT8 *ReadData, UINT8 Domain, UINT8 Retry, UINT8 Index, UINT8 LSB, UINT8 MSB, UINT8 ReadLen, UINT8 WriteLen)
{
	UINT8 u8_peci_done, u8_peci_count;
	u8_peci_done = 0x00;
	PECI_HostEnable();
	HOTRADDR = addr;
	HOWRLR = WriteLen;
	HORDLR = ReadLen;

	if (Domain < 2)
	{
		HOCMDR = PECI_CMD_RdPkgConfig+Domain;
	}
	else
	{
		HOCMDR = PECI_CMD_RdPkgConfig;
	}

	if (Retry < 2)
	{
		HOWRDR = (PECI_HostID << 1)+Retry;
	}
	else
	{
		HOWRDR = (PECI_HostID << 1);
	}

	HOWRDR = Index;
	HOWRDR = LSB;
	HOWRDR = MSB;

	if (PECI_CheckHostBusy())
	{
		PECI_HostControl(START);

		if (PECI_CheckHostFinish())
		{
			if (HORDLR != 0x00)
			{
				for (u8_peci_count = 0x00; u8_peci_count < HORDLR; u8_peci_count++)
				{
					if (u8_peci_count == 0x00)
					{
						PECI_CompleteCode = HORDDR;
					}
					else
					{
						*(ReadData+u8_peci_count-1) = HORDDR;
					}
				}

				if (PECI_CompleteCode == PECI_CC_Valid)
				{
					u8_peci_done = 0x01;
				}
				else
				{
					u8_peci_done = 0x00;
				}
			}
			else
			{
				u8_peci_done = 0x00;
			}
		}
	}

	PECI_HostDisable();
	ResetPECIStatus();
	return (u8_peci_done);
}

/**
 * @brief Writes a Package Configuration command over the PECI interface.
 *
 * This function sends a Write Package Configuration (WrPkgConfig) command to a PECI device,
 * allowing the user to write configuration data to a specified package domain.
 * It handles CRC calculation, command formatting, and checks for command completion.
 *
 * @param addr      The PECI target address.
 * @param WriteData Pointer to the data buffer to be written (excluding command header).
 * @param Domain    The domain to write to (typically 0 or 1).
 * @param Retry     Retry count or flag for the command.
 * @param Index     Index value for the command.
 * @param LSB       Least significant byte of the parameter.
 * @param MSB       Most significant byte of the parameter.
 * @param ReadLen   Number of bytes (1 byte) to read in response.
 * @param WriteLen  Number of bytes (7/8/10 bytes) to write (including command header and data).
 *
 * @return UINT8    Returns 1 if the command completed successfully (PECI_CC_Valid), 0 otherwise.
 */
UINT8 PECI_WrPkgConfig(UINT8 addr, UINT8 *WriteData, UINT8 Domain, UINT8 Retry, UINT8 Index, UINT8 LSB, UINT8 MSB, UINT8 ReadLen, UINT8 WriteLen)
{
	UINT8 u8_peci_done, u8_peci_count;
	u8_peci_done = 0x00;
	PECI_CompleteCode = 0x00;
	PECI_HostEnable();
#if PECI_Softwave_AWFCS
	PECI_Crc8 = 0x00;
#else
	PECI_HostControl(AWFCS_EN);
#endif
	HOTRADDR = addr;
	PECI_CalcCRC8(addr);
	HOWRLR = WriteLen;
	PECI_CalcCRC8(WriteLen);
	HORDLR = ReadLen;
	PECI_CalcCRC8(ReadLen);

	if (Domain < 2)
	{
		HOCMDR = PECI_CMD_WrPkgConfig+Domain;
		PECI_CalcCRC8(PECI_CMD_WrPkgConfig+Domain);
	}
	else
	{
		HOCMDR = PECI_CMD_WrPkgConfig;
		PECI_CalcCRC8(PECI_CMD_WrPkgConfig);
	}

	if (Retry < 2)
	{
		HOWRDR = (PECI_HostID << 1)+Retry;
		PECI_CalcCRC8((PECI_HostID << 1)+Retry);
	}
	else
	{
		HOWRDR = (PECI_HostID << 1);
		PECI_CalcCRC8(PECI_HostID << 1);
	}

	HOWRDR = Index;
	PECI_CalcCRC8(Index);
	HOWRDR = LSB;
	PECI_CalcCRC8(LSB);
	HOWRDR = MSB;
	PECI_CalcCRC8(MSB);

	for (u8_peci_count = 0x00; u8_peci_count < (WriteLen-6); u8_peci_count++)
	{
		HOWRDR = *(WriteData+u8_peci_count);
		PECI_CalcCRC8(*(WriteData+u8_peci_count));
	}

#if PECI_Softwave_AWFCS
	PECI_Crc8 ^= 0x80;          // Inverted MSb of preliminary FCS result
	HOWRDR = PECI_Crc8;
#endif

	if (PECI_CheckHostBusy())
	{
		PECI_HostControl(START);

		if (PECI_CheckHostFinish())
		{
			PECI_CompleteCode = HORDDR;

			if (PECI_CompleteCode == PECI_CC_Valid)
			{
				u8_peci_done = 0x01;
			}
			else
			{
				u8_peci_done = 0x00;
			}
		}
	}

	PECI_HostDisable();
	ResetPECIStatus();
	return (u8_peci_done);
}

#if 0
/**
 * @brief Reads IA MSR (Model Specific Register) data via PECI interface.
 *
 * This function initiates a PECI (Platform Environment Control Interface) transaction to read
 * IA MSR data from a specified processor. It configures the PECI host controller, sends the
 * appropriate command and parameters, and retrieves the read data if the transaction completes
 * successfully.
 *
 * @param addr         The PECI address of the target device.
 * @param ReadData     Pointer to a buffer where the read data will be stored.
 * @param Domain       Domain selection for the command (typically 0 or 1).
 * @param Retry        Retry count or flag for the transaction (typically 0 or 1).
 * @param ProcessorID  The ID of the target processor.
 * @param LSB          Least significant byte of the MSR address.
 * @param MSB          Most significant byte of the MSR address.
 * @param ReadLen      Number of bytes (2/3/5/9 bytes) to read from the target.
 * @param WriteLen     Number of bytes (5 bytes) to write to the target.
 *
 * @return UINT8       Returns 1 if the transaction is successful and the completion code is valid,
 *                     otherwise returns 0.
 *
 * @note This function assumes that the PECI host controller and related hardware registers
 *       (HOTRADDR, HOWRLR, HORDLR, HOCMDR, HOWRDR, HORDDR, etc.) are properly defined and accessible.
 *       It also assumes the existence of helper functions such as PECI_HostEnable(), PECI_HostDisable(),
 *       PECI_CheckHostBusy(), PECI_CheckHostFinish(), PECI_HostControl(), and ResetPECIStatus().
 */
UINT8 PECI_RdIAMSR(UINT8 addr, UINT8 *ReadData, UINT8 Domain, UINT8 Retry, UINT8 ProcessorID, UINT8 LSB, UINT8 MSB, UINT8 ReadLen, UINT8 WriteLen)
{
	UINT8 u8_peci_done, u8_peci_count;
	u8_peci_done = 0x00;
	PECI_HostEnable();
	HOTRADDR = addr;
	HOWRLR = WriteLen;
	HORDLR = ReadLen;

	if (Domain<2)
	{
		HOCMDR = PECI_CMD_RdIAMSR+Domain;
	}
	else
	{
		HOCMDR = PECI_CMD_RdIAMSR;
	}

	if (Retry<2)
	{
		HOWRDR = (PECI_HostID<<1)+Retry;
	}
	else
	{
		HOWRDR = (PECI_HostID<<1);
	}

	HOWRDR = ProcessorID;
	HOWRDR = LSB;
	HOWRDR = MSB;

	if (PECI_CheckHostBusy())
	{
		PECI_HostControl(START);

		if (PECI_CheckHostFinish())
		{
			for (u8_peci_count=0x00; u8_peci_count<HORDLR; u8_peci_count++)
			{
				if (u8_peci_count==0x00)
				{
					PECI_CompleteCode = HORDDR;
				}
				else
				{
					*(ReadData+u8_peci_count-1)=HORDDR;
				}
			}

			if (PECI_CompleteCode == PECI_CC_Valid)
			{
				u8_peci_done = 0x01;
			}
			else
			{
				u8_peci_done = 0x00;
			}
		}
	}

	PECI_HostDisable();
	ResetPECIStatus();
	return (u8_peci_done);
}
#endif

/**
 * @brief Clears all thermal control (TC) related PECI variables.
 *
 * This function resets various global variables related to power limits,
 * energy calculations, and error tracking used in PECI (Platform Environment Control Interface)
 * thermal control logic. All variables are set to zero to ensure a clean state
 * before starting new measurements or calculations.
 *
 * Variables cleared include:
 * - Power limit thresholds (PL1, PL2, PL4)
 * - Power limit time constants (Tau)
 * - Calculated wattage values
 * - Energy and error timing counters
 * - Dynamic power values
 */
void PECI_ClearTCVariables(void)
{
	PowerLimit1TDP = 0;
	PowerLimit2Max = 0;
	PowerLimit4Max = 0;
	u16PECI_PL1Watts = 0;
	u16PECI_PL2Watts = 0;
	u16PECI_PL4Watts = 0;
	PowerLimit1Tau = 0;
	u8PECI_Cal_EnergyTime = 0;
	u16PECI_RDPL1 = 0;
	u8PECI_RDPL1_Tau = 0;
	u16PECI_RDPL2 = 0;
	u16PECI_RDPL4 = 0;
	u8PECI_Error_Time = 0;
	u16Dynamic_Watts = 0;
}

/**
 * @brief Reads the power, energy, and time units from the PECI interface.
 *
 * This function attempts to read the power unit, energy unit, and time unit values
 * from the PECI (Platform Environment Control Interface) registers. If PECI over eSPI
 * is supported and enabled, it uses the OOB (Out-Of-Band) PECI read function; otherwise,
 * it uses the standard PECI read function. The results are stored in the global variables
 * u8PECI_PowerUnit, u8PECI_EnergyUnit, and u8PECI_TimeUnit.
 *
 * @return UINT8 Returns 0x01 if the read operation was successful and the units were updated,
 *               otherwise returns 0x00.
 */
UINT8 PECI_ReadPowerUnit(void)
{
	UINT8 result = 0;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		result =  OOB_PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPSH, 0x00, 0x00, 0x05, 0x05);
	}
	else
	{
		result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPSH, 0x00, 0x00, 0x05, 0x05);
	}

#else
	result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPSH, 0x00, 0x00, 0x05, 0x05);
#endif

	if (result)
	{
		u8PECI_PowerUnit = (PECI_ReadBuffer[0] & 0x0F);		/* bit0 ~ bit3   */
		u8PECI_EnergyUnit = (PECI_ReadBuffer[1] & 0x1F);	/* bit8 ~ bit12  */
		u8PECI_TimeUnit = (PECI_ReadBuffer[2] & 0x0F);		/* bit16 ~ bit19 */
	}

	if (result)
	{
		result = 0x01;
	}
	else
	{
		result = 0x00;
	}

	return (result);
}

/**
 * @brief Sets the Power Limit 1 (PL1) value for the CPU via PECI interface.
 *
 * This function configures the CPU's Power Limit 1 (PL1) value, which defines the maximum average power
 * the CPU can consume over a specified time window (Tau). The function prepares the PECI write buffer
 * with the provided power limit (in watts), sets the time window, and enables or disables the power limit
 * based on the PECIPL1_Enable macro. It then sends the configuration to the CPU using the appropriate
 * PECI write function, depending on whether OOB PECI over eSPI is enabled.
 *
 * @param watts The desired power limit (PL1) in watts.
 * @return UINT8 Returns 0x01 on success, 0x00 on failure.
 */
UINT8 PECI_WritePowerLimit1(UINT16 watts)
{
	UINT8 result = 0;
	UINT16 PL1_Watts;
	UINT8 PL1_PL1T;
	PL1_Watts = watts;
	PL1_PL1T = 0x6E << 1;		/* Tau = 28 Sec */
	//PL1_PL1T = 0x6F << 1;		/* Tau = 56 Sec */
	PECI_WriteBuffer[0] = (PL1_Watts);
	PECI_WriteBuffer[1] = (PL1_Watts) >> 8;		/* Set power limit 1 TDP value */
#if (PECIPL1_Enable)
	PECI_WriteBuffer[1] |= 0x80;				/* Enables power limit 1 */
#else
	PECI_WriteBuffer[1] &= 0x7F;				/* Disables power limit 1 */
#endif
	PECI_WriteBuffer[2] = PL1_PL1T;				/* bit17 ~ bit23 Power_Limit_1_Time (Control Time Window) */
	PECI_WriteBuffer[3] = 0x00;
	u16PECI_RDPL1 = 0x00;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		result =  OOB_PECI_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL1, 0x00, 0x00, 0x01, 0x0A);
	}
	else
	{
		result = PECI_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL1, 0x00, 0x00, 0x01, 0x0A);
	}

#else
	result = PECI_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL1, 0x00, 0x00, 0x01, 0x0A);
#endif

	if (result)
	{
		result = 0x01;
	}
	else
	{
		result = 0x00;
	}

	return (result);
}

/**
 * @brief Reads the Power Limit 1 (PL1) value from the CPU via PECI.
 *
 * This function retrieves the PL1 value using the PECI (Platform Environment Control Interface)
 * protocol. If PECI over eSPI support is enabled and the OOB (Out-Of-Band) PECI flag is set,
 * it reads the value using the OOB PECI interface; otherwise, it uses the standard PECI interface.
 * The function parses the read buffer to extract the PL1 value, Tau, and a right-shifted PL1 value
 * for WMI reporting.
 *
 * @return UINT8 Returns 0x01 if the PL1 value was successfully read and parsed, 0x00 otherwise.
 */
UINT8 PECI_ReadPowerLimit1(void)
{
	UINT8 result = 0;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		result = OOB_PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPL1, 0x00, 0x00, 0x05, 0x05);
	}
	else
	{
		result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPL1, 0x00, 0x00, 0x05, 0x05);
	}

#else
	result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPL1, 0x00, 0x00, 0x05, 0x05);
#endif

	if (result)
	{
		u16PECI_RDPL1 = (PECI_ReadBuffer[0] + ((PECI_ReadBuffer[1] &= 0x7F) * 256));
		u8PECI_RDPL1_Tau = PECI_ReadBuffer[2] >> 1;
		u8WMI_PL1_R = u16PECI_RDPL1 >> 3;
		result = 0x01;
	}
	else
	{
		result = 0x00;
	}

	return (result);
}

/**
 * @brief Controls the Turbo mode for AC to DC power mode transition via PECI.
 *
 * This function sets the PL2 (Power Limit 2) value in watts using the
 * Power Limit 1 TDP value. It is typically used to manage the turbo
 * power limits during transitions between AC and DC power modes.
 *
 * @note Relies on the PECI_SETPL2Watts function and the PowerLimit1TDP variable.
 */
void PECI_ACToDCModeTurboCtrl(void)
{
	PECI_SETPL2Watts(PowerLimit1TDP);
}

/**
 * @brief Sets the PL2 power limit in watts for PECI (Platform Environment Control Interface).
 *
 * This function assigns the specified power limit (in watts) to the global variable
 * responsible for PL2, and then initiates the PECI power control step to write the PL2 value.
 *
 * @param watts The PL2 power limit to set, in watts.
 */
void PECI_SETPL2Watts(UINT16 watts)
{
	u16PECI_PL2Watts = watts;
	SetPECIPowerCtrlStep(PECI_Step_WritePL2);
}

/**
 * @brief Writes the Power Limit 2 (PL2) value to the PECI interface.
 *
 * This function sets the PL2 value (in watts) to the PECI write buffer and sends it to the CPU
 * using the PECI protocol. The function enables or disables PL2 based on the PECIPL2_Enable macro.
 * If PECI_OVER_ESPI_SUPPORT is defined and the OOB PECI flag is set, the function uses the
 * OOB_PECI_WrPkgConfig function to write the value; otherwise, it uses PECI_WrPkgConfig.
 *
 * @param watts The desired PL2 value in watts.
 * @return UINT8 Returns 0x01 if the write operation was successful, 0x00 otherwise.
 */
UINT8 PECI_WritePowerLimit2(UINT16 watts)
{
	UINT8 result = 0;
	UINT16 PL2_SettingWatts;
	PL2_SettingWatts = watts ;
	PECI_WriteBuffer[0] = (PL2_SettingWatts);
	PECI_WriteBuffer[1] = (PL2_SettingWatts) >> 8;	/* Set power limit 2 value */
#if (PECIPL2_Enable)
	PECI_WriteBuffer[1] |= 0x80;					/* Enables power limit 2 */
#else
	PECI_WriteBuffer[1] &= 0x7F;					/* Disables power limit 2 */
#endif
	PECI_WriteBuffer[2] = 0x00;
	PECI_WriteBuffer[3] = 0x00;
	u16PECI_RDPL2 = 0x00;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		result = OOB_PECI_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL2, 0x00, 0x00, 0x01, 0x0A);
	}
	else
	{
		result = PECI_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL2, 0x00, 0x00, 0x01, 0x0A);
	}

#else
	result = PECI_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL2, 0x00, 0x00, 0x01, 0x0A);
#endif

	if (result)
	{
		result = 0x01;
	}
	else
	{
		result = 0x00;
	}

	return result;
}

/**
 * @brief Reads the Power Limit 2 (PL2) value from the CPU via PECI.
 *
 * This function attempts to read the Power Limit 2 (PL2) value using the PECI (Platform Environment Control Interface).
 * If PECI over eSPI support is enabled and the OOB (Out-Of-Band) PECI flag is set, it uses the OOB PECI read function.
 * Otherwise, it uses the standard PECI read function. The read value is processed and stored in global variables.
 *
 * @return UINT8 Returns 0x01 if the read was successful and the value was updated, 0x00 otherwise.
 */
UINT8 PECI_ReadPowerLimit2(void)
{
	UINT8 result = 0;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		result = OOB_PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPL2, 0x00, 0x00, 0x05, 0x05);
	}
	else
	{
		result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPL2, 0x00, 0x00, 0x05, 0x05);
	}

#else
	result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPL2, 0x00, 0x00, 0x05, 0x05);
#endif

	if (result)
	{
		u16PECI_RDPL2 = (PECI_ReadBuffer[0] + ((PECI_ReadBuffer[1] &= 0x7F) * 256));
		u8WMI_PL2_R = u16PECI_RDPL2 >> 3;
		result = 0x01;
	}
	else
	{
		result = 0x00;
	}

	return result;
}

#if (PECI_RD_CPU_TEMP)
//  ----------------------------------------------------------------------------
//  The function of PECI3.0 CPU temperature read
//  ----------------------------------------------------------------------------
/**
 * @brief Reads the CPU temperature via PECI and updates relevant temperature variables.
 *
 * This function attempts to read the CPU temperature using the PECI interface.
 * If PECI over eSPI is supported and enabled, it uses OOB_PECI_GetTemp; otherwise, it uses PECI_GetTemp.
 * The temperature value is extracted from the PECI read buffer, converted from 2's complement,
 * and right-shifted to obtain the temperature offset in 1/64 degrees centigrade.
 * If the temperature offset is within the Tjmax limit, the CPU temperature is updated and
 * temperature averaging and pass tasks are executed. If the reading is invalid or fails,
 * a fail task is executed and the temperature is set to a backup thermistor value.
 * The function also updates the debug mode CPU temperature.
 *
 * @note The function handles both successful and failed PECI reads, and ensures
 *       temperature values are kept within safe operating limits.
 */
void PECI_ReadCPUTemp(void)		// [CHECKED]
{
	UINT16 cputemp;
	UINT8 tempoffset;
	UINT8 result = 0;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		result = OOB_PECI_GetTemp(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0x02, 0x01);
	}
	else
	{
		result = PECI_GetTemp(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0x02, 0x01);
	}

#else
	result = PECI_GetTemp(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0x02, 0x01);
#endif

	if (result)	/* Read OK */
	{
		cputemp = (PECI_ReadBuffer[1] << 8) + PECI_ReadBuffer[0];   /* MSB+LSB */
		cputemp = (~cputemp) + 1;                                   /* 2's complement */
		tempoffset = cputemp >> 6;                                  /* 1/64 degrees centigrade */

		/*
		 * PECI thermal reading temperature readings are
		 * not reliable at temperatures above Tjmax
		 */
		if (tempoffset <= u8CPU_TjMax)
		{
			//u8CPU_TEMP = u8CPU_TjMax - tempoffset;		/* Save temperature */
			u8CPU_RTL_TEMP = u8CPU_TjMax - tempoffset;		/* Save temperature */

			if (u8CPU_TEMP == 35)
			{
				u8CPU_TEMP = u8CPU_RTL_TEMP;
			}

			CPUTemperatureAverage(u8CPU_RTL_TEMP);
			CpuReadPassTask();
		}
		else
		{
			CpuReadFailTask();
			u8CPU_RTL_TEMP = u8THERMISTOR1_TEMP;
			CPUTemperatureAverage(u8CPU_RTL_TEMP);
		}
	}
	else        // Read fail
	{
		CpuReadFailTask();
		u8CPU_RTL_TEMP = u8THERMISTOR1_TEMP;
		CPUTemperatureAverage(u8CPU_RTL_TEMP);
	}

	SetDebugModeCPUTemperature();
}
#endif

/**
 * @brief Reads the CPU TjMax (maximum junction temperature) value via PECI.
 *
 * This function attempts to read the CPU's TjMax value using the PECI interface.
 * If PECI over eSPI is supported and enabled, it uses the OOB (Out-Of-Band) PECI read function;
 * otherwise, it uses the standard PECI read function. The function updates the global
 * u8CPU_TjMax variable with the read value if successful. If the read fails, it retries
 * up to PECI_Read_TjmaxTO times before calling CheckCPUTjmaxID() for further handling.
 *
 * Preconditions:
 * - Should be called only when u16PECI_Task_Time is zero.
 *
 * Globals Modified:
 * - u8CPU_TjMax_Read_Time: Counter for read attempts.
 * - u8CPU_TjMax: Stores the read TjMax value.
 *
 * Globals Used:
 * - u16PECI_Task_Time: Task timer for PECI operations.
 * - u8OOB_PECI_Flag: Flag indicating OOB PECI enable status.
 * - PECI_ReadBuffer: Buffer to store PECI read data.
 *
 * @note This function is guarded by the PECI_OVER_ESPI_SUPPORT macro for conditional compilation.
 */
void PECI_ReadCPUTJMAX(void)		// [CHECKED]
{
	UINT8 result = 0;

	if (u16PECI_Task_Time == 0)
	{
#ifdef PECI_OVER_ESPI_SUPPORT

		if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
		{
			result = OOB_PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_TTR, 0x00, 0x00, 0x05, 0x05);
		}
		else
		{
			result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_TTR, 0x00, 0x00, 0x05, 0x05);
		}

#else
		result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_TTR, 0x00, 0x00, 0x05, 0x05);
#endif

		if (result)
		{
			u8CPU_TjMax_Read_Time = 0x00;
			u8CPU_TjMax = PECI_ReadBuffer[2];
		}
		else
		{
			if (++u8CPU_TjMax_Read_Time >= PECI_Read_TjmaxTO)
			{
				u8CPU_TjMax_Read_Time = 0x00;
				CheckCPUTjmaxID();
			}
		}
	}
}

#if (PECI_RD_DRAM_TEMP)
/**
 * @brief Reads the DRAM temperature via PECI interface.
 *
 * This function reads the DRAM temperature from the CPU using the PECI (Platform Environment Control Interface).
 * If PECI over eSPI support is enabled and the OOB (Out-Of-Band) PECI flag is set, it uses the OOB PECI read function.
 * Otherwise, it uses the standard PECI read function. The temperature data is read into the PECI_ReadBuffer.
 *
 * The function checks the result of the PECI read operation, but currently does not process or store the temperature values.
 *
 * @note The actual assignment of temperature values from PECI_ReadBuffer is commented out.
 */
void PECI_ReadDRAMTemperature(void)		// [CHECKED]
{
	UINT8 result = 0;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		result = OOB_PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_DRCTR, 0x00, 0x00, 0x05, 0x05);
	}
	else
	{
		result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_DRCTR, 0x00, 0x00, 0x05, 0x05);
	}

#else
	result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_DRCTR, 0x00, 0x00, 0x05, 0x05);
#endif

	if (result)
	{
		//DIM0_temp = PECI_ReadBuffer[0];
		//DIM1_temp = PECI_ReadBuffer[1];
	}
	else
	{
		;
	}
}
#endif

#if (PECI_RD_PKG_TEMP)
/**
 * @brief Reads the CPU package temperature using the PECI interface.
 *
 * This function reads the package temperature from the CPU via the PECI (Platform Environment Control Interface).
 * It supports reading over eSPI if enabled. The temperature is retrieved by issuing a PECI RdPkgConfig command,
 * and the result is processed to obtain the temperature offset in 1/64 degrees centigrade.
 * The function checks if the temperature reading is reliable (i.e., below Tjmax) before using it.
 *
 * @note The actual saving or usage of the calculated temperature is commented out in the current implementation.
 *
 * @return None.
 */
void PECI_ReadPkgTemperature(void)
{
	UINT16 pkgtemp;
	UINT8 tempoffset;
	UINT8 result = FALSE;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		result = OOB_PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PTR, 0xFF, 0x00, 0x05, 0x05);
	}
	else
	{
		result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PTR, 0xFF, 0x00, 0x05, 0x05);
	}

#else
	result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PTR, 0xFF, 0x00, 0x05, 0x05);
#endif

	if (result)
	{
		pkgtemp = (PECI_ReadBuffer[1] << 8) + PECI_ReadBuffer[0];	/* MSB+LSB */
		pkgtemp = (~pkgtemp) + 1;									/* 2's complement */
		tempoffset = pkgtemp >> 6;									/* 1/64 degrees centigrade */

		if (tempoffset <= u8CPU_TjMax)		/* PECI thermal reading temperature readings are */
		{
			/* not reliable at temperatures above Tjmax */
			//Pkg_temp = u8CPU_TjMax-tempoffset; // Save temperature
		}
	}
	else
	{
		;
	}
}
#endif

#if 0
/**
 * @brief Example function demonstrating how to read a Model-Specific Register (MSR) using PECI.
 *
 * This function attempts to read an MSR from a CPU using the PECI_RdIAMSR function.
 * The parameters used in the PECI_RdIAMSR call are specific to the target CPU and MSR.
 * The function does not perform any actions based on the result of the read operation.
 *
 * @note The actual handling of the read result should be implemented as needed.
 */
void PECI_ReadMSRExample(void)
{
	if (PECI_RdIAMSR(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, 0, 0x00, 0x04, 0x09, 0x05))
	{
	}
	else
	{
	}
}
#endif

/**
 * @brief Checks the current platform power status via PECI.
 *
 * This function is intended to perform a check of the current platform power
 * using the Platform Environment Control Interface (PECI). The implementation
 * should query the relevant PECI registers or sensors to determine the power
 * state or consumption of the platform.
 *
 * @note The function is currently not implemented.
 */
void PECI_CheckCurrentPlatformPower(void)
{
}

/**
 * @brief Controls the PECI (Platform Environment Control Interface) turbo algorithm.
 *
 * This function manages the power limit (PL1, PL2, PL4) settings for the PECI interface.
 * It performs the following steps:
 *   - Checks if the default values for PL1 and TDP are valid. If not, restarts the PECI power control step.
 *   - Checks if the read values for PL2 and PL4 are valid. If not, sets the corresponding PL2 or PL4 watts.
 *   - Updates the PL1, PL2, and PL4 buffer values.
 *   - Compares the read values with the expected PL1, PL2, and PL4 watts. If they differ, sets the appropriate PECI power control step to write the new value.
 *
 * @note This function assumes that the global variables u16PECI_RDPL1, u16PECI_RDPL2, u16PECI_RDPL4,
 *       u16PECI_PL1Watts, u16PECI_PL2Watts, u16PECI_PL4Watts, and PowerLimit1TDP are properly initialized.
 */
void PECI_ACTurboControlAlgorithm(void)
{
	/* Check deafult value is correct or not!! */
	if ((u16PECI_RDPL1 == 0) || (PowerLimit1TDP == 0))
	{
		/* If read PECI PL1 and TDP failed then PECI restart */
		SetPECIPowerCtrlStep(PECI_Step_Start);
		return;
	}

	if (u16PECI_RDPL2 == 0)
	{
		PECI_SETPL2Watts(u16PECI_PL2Watts);
		return;
	}

	if (u16PECI_RDPL4 == 0)
	{
		PECI_SETPL4Watts(u16PECI_PL4Watts);
		return;
	}

	SetPL1PL2PL4_Buffer();

	if (u16PECI_RDPL1 != u16PECI_PL1Watts)
	{
		SetPECIPowerCtrlStep(PECI_Step_WritePL1);
		return;
	}

	if (u16PECI_RDPL2 != u16PECI_PL2Watts)
	{
		SetPECIPowerCtrlStep(PECI_Step_WritePL2);
		return;
	}

	if (u16PECI_RDPL4 != u16PECI_PL4Watts)
	{
		SetPECIPowerCtrlStep(PECI_Step_WritePL4);
		return;
	}
}

#ifndef SEPARATE_POWER_LIMIT
#if (PROJECT_PLATFORM == G3T_G3TB_G3U_ARL)
const UINT8 DPL1_45WCPU_AC_TABLE[] =
{
	77,  45,  45,  35,  25,  21,
};
const UINT8 DPL2_45WCPU_AC_TABLE[] =
{
	77,  77,  56,  45,  35,  30,
};
const UINT8 DPL4_45WCPU_AC_TABLE[] =
{
	168, 168,  90,  70,  55,  47,
};
#elif (PROJECT_PLATFORM == G3TA_RPL_HR)
const UINT8 DPL1_45WCPU_AC_TABLE[] =
{
	82,  45,  45,  35,  25,  21,
};
const UINT8 DPL2_45WCPU_AC_TABLE[] =
{
	82,  82,  56,  45,  35,  30,
};
const UINT8 DPL4_45WCPU_AC_TABLE[] =
{
	155, 155,  90,  70,  55,  47,
};
#else /* (PROJECT_PLATFORM == G3TC_RPL_HXR) */
const UINT8 DPL1_45WCPU_AC_TABLE[] =
{
	90,  55,  45,  35,  25,  20,
};
const UINT8 DPL2_45WCPU_AC_TABLE[] =
{
	90, 130,  56,  45,  35,  30,
};
const UINT8 DPL4_45WCPU_AC_TABLE[] =
{
	200, 200,  90,  70,  55,  47,
};
#endif

const UINT8 DPL1_45WCPU_AC_LIGHT_UMA_TABLE[] =
{
	45,  45,  45,  45,  25,  21,
};
const UINT8 DPL2_45WCPU_AC_LIGHT_UMA_TABLE[] =
{
	70,  70,  70,  70,  35,  30,
};
const UINT8 DPL4_45WCPU_AC_LIGHT_UMA_TABLE[] =
{
	100, 100,  100,  100,  55,  47,
};

const UINT8 DPL1_45WCPU_DC_TABLE[] =
{
	35,  30,  25,  25,  15,  10,
};
const UINT8 DPL2_45WCPU_DC_TABLE[] =
{
	45,  40,  35,  30,  15,  10,
};
const UINT8 DPL4_45WCPU_DC_TABLE[] =
{
	70,  60,  55,  30,  15,  10,
};

const UINT8 NV_DPL1_45WCPU_DC_TABLE[] =
{
	45,  30,  25,  25,  15,  10,
};
const UINT8 NV_DPL2_45WCPU_DC_TABLE[] =
{
	56,  40,  35,  30,  15,  10,
};
const UINT8 NV_DPL4_45WCPU_DC_TABLE[] =
{
	70,  60,  55,  30,  15,  10,
};

/**
 * @brief Sets the default TDP (Thermal Design Power) and power limit values based on power source and system status.
 *
 * This function initializes the power limit variables (PowerLimit1TDP, PowerLimit2Max, PowerLimit4Max)
 * according to the current power source (AC or DC), adapter status, and NV driver status.
 * It selects the appropriate power limit tables or default values, multiplies the selected value by 8,
 * and assigns them to the corresponding power limit variables.
 * The calculated power limits are also stored in the PECI (Platform Environment Control Interface) buffers
 * and output variables (u16PECI_PL1Watts, u16PECI_PL2Watts, u16PECI_PL4Watts).
 *
 * The function supports two modes (controlled by preprocessor directive):
 *   - Simplified mode (default): Uses a basic logic to select power limits based on adapter and NV driver status.
 *   - Detailed mode: Considers ACPI mode and board ID for more granular power limit selection.
 *
 * @note This function assumes the existence and correct initialization of global variables and tables such as:
 *       - u8POWER_FLAG1, adapter_in, u8SMART_ADAPTER_STATUS, ADP_WMI_Small
 *       - u8NV_Status, nv_driver_en, NV_DPL1_45WCPU_DC_TABLE, etc.
 *       - DPL1_45WCPU_AC_TABLE, DPL1_45WCPU_DC_TABLE, etc.
 *       - PECI_WPL1_Buffer, PECI_WPL2_Buffer, PECI_WPL4_Buffer
 *       - u16PECI_PL1Watts, u16PECI_PL2Watts, u16PECI_PL4Watts
 */
void TDP_DefaultSetting(void)
{
#if 1
	BYTE Index;

	//if (IS_MASK_CLEAR(POWER_FLAG1, adapter_in))
	if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
	{
		if (IS_MASK_SET(u8NV_Status, nv_driver_en))
		{
			PowerLimit1TDP = (NV_DPL1_45WCPU_DC_TABLE[0] * 8);
			PowerLimit2Max = (NV_DPL2_45WCPU_DC_TABLE[0] * 8);
			PowerLimit4Max = (NV_DPL4_45WCPU_DC_TABLE[0] * 8);
		}
		else
		{
			PowerLimit1TDP = (DPL1_45WCPU_DC_TABLE[0] * 8);
			PowerLimit2Max = (DPL2_45WCPU_DC_TABLE[0] * 8);
			PowerLimit4Max = (DPL4_45WCPU_DC_TABLE[0] * 8);
		}
	}
	else
	{
		PowerLimit1TDP = (DPL1_45WCPU_AC_TABLE[0] * 8);
		PowerLimit2Max = (DPL2_45WCPU_AC_TABLE[0] * 8);
		PowerLimit4Max = (DPL4_45WCPU_AC_TABLE[0] * 8);
	}

#else
	// Initial power limit 1/2/4
	UINT8 Index;

	if (IS_MASK_SET(u8SYS_MISC1, acpi_os))
	{
		// if in ACPI Mode!!
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			// AC mode!!
			switch (u8Board_Id)
			{
			default:
				PowerLimit1TDP = (DPL1_45WCPU_AC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_45WCPU_AC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_45WCPU_AC_TABLE[0] * 8);
				break;
			}
		}
		else
		{
			// DC mode!!
			switch (u8Board_Id)
			{
			default:
				PowerLimit1TDP = (DPL1_45WCPU_DC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_45WCPU_DC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_45WCPU_DC_TABLE[0] * 8);
				break;
			}
		}
	}
	else
	{
		// if in Non-ACPI Mode!!
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			// AC mode!!
			switch (u8Board_Id)
			{
			default:
				PowerLimit1TDP = (45 * 8);
				PowerLimit2Max = (77 * 8);
				PowerLimit4Max = (168 * 8);
				break;
			}
		}
		else
		{
			// DC mode!!
			switch (u8Board_Id)
			{
			default:
				PowerLimit1TDP = (39 * 8);
				PowerLimit2Max = (49 * 8);
				PowerLimit4Max = (74 * 8);
				break;
			}
		}
	}

#endif
	u16PECI_PL1Watts = PowerLimit1TDP;
	u16PECI_PL2Watts = PowerLimit2Max;
	u16PECI_PL4Watts = PowerLimit4Max;

	for (Index = 0; Index < 4; Index++)
	{
		PECI_WPL1_Buffer[Index] = PowerLimit1TDP;
		PECI_WPL2_Buffer[Index] = PowerLimit2Max;
		PECI_WPL4_Buffer[Index] = PowerLimit4Max;
	}
}

/**
 * @brief Sets the CPU PLx (Power Limit) settings based on current power source and system status.
 *
 * This function configures the CPU power limits (PL1, PL2, PL4) according to the current power source
 * (adapter or battery), battery status, system flags, and NV driver status. It selects the appropriate
 * power limit tables and updates the global variables and PECI buffers accordingly.
 *
 * The function logic is as follows:
 * - If the system is running on adapter power:
 *   - If the battery is present and valid:
 *     - If low power OCP is supported, use the low power OCP tables.
 *     - Otherwise, check if UMA-only mode and light adapter are active to select the corresponding table.
 *     - If not, use the default AC table.
 *   - If the battery is not present or not valid, use the default AC table.
 * - If the system is running on battery (not adapter):
 *   - If the NV driver is enabled, use the NV DC tables.
 *   - Otherwise, use the default DC tables.
 *
 * The selected power limits are then stored in the global variables and copied to the PECI buffers.
 *
 * @note The function assumes that all required macros, tables, and global variables are defined elsewhere.
 */
void SetCPUPLxSetting(void)
{
	UINT8 Index;

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
	{
		if (IS_MASK_SET(u8BAT1_STATUS, bat_in)
				&& IS_MASK_SET(u8BAT1_MISC3, bat1_valid)
				//&& IS_MASK_SET(BatOCPStep, AcBatOCPStep))
		   )
		{
#if Sup_Low_power_OCP
			PowerLimit1TDP = (DPL1_15WCPU_ACDC_10P_TABLE[u8DPLX_MIN] * 8);
			PowerLimit2Max = (DPL2_15WCPU_ACDC_10P_TABLE[u8DPLX_MIN] * 8);
			PowerLimit4Max = (DPL4_15WCPU_ACDC_10P_TABLE[u8DPLX_MIN] * 8);
#else

			if (IS_MASK_SET(u8SYSTEM_FLAG1, uma_only_mode)
					&& (u8SMART_ADAPTER_STATUS == ADP_WMI_Light))
			{
				PowerLimit1TDP = (DPL1_45WCPU_AC_LIGHT_UMA_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_45WCPU_AC_LIGHT_UMA_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_45WCPU_AC_LIGHT_UMA_TABLE[u8DPLX_MIN] * 8);
			}
			else
			{
				PowerLimit1TDP = (DPL1_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
			}

#endif
		}
		else
		{
			PowerLimit1TDP = (DPL1_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
			PowerLimit2Max = (DPL2_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
			PowerLimit4Max = (DPL4_45WCPU_AC_TABLE[u8DPLX_MIN] * 8);
		}
	}
	else
	{
		if (IS_MASK_SET(u8NV_Status, nv_driver_en))
		{
			PowerLimit1TDP = (NV_DPL1_45WCPU_DC_TABLE[u8DPLX_MIN] * 8);
			PowerLimit2Max = (NV_DPL2_45WCPU_DC_TABLE[u8DPLX_MIN] * 8);
			PowerLimit4Max = (NV_DPL4_45WCPU_DC_TABLE[u8DPLX_MIN] * 8);
		}
		else
		{
			PowerLimit1TDP = (DPL1_45WCPU_DC_TABLE[u8DPLX_MIN] * 8);
			PowerLimit2Max = (DPL2_45WCPU_DC_TABLE[u8DPLX_MIN] * 8);
			PowerLimit4Max = (DPL4_45WCPU_DC_TABLE[u8DPLX_MIN] * 8);
		}
	}

	u16PECI_PL1Watts = PowerLimit1TDP;
	u16PECI_PL2Watts = PowerLimit2Max;
	u16PECI_PL4Watts = PowerLimit4Max;

	for (Index = 0; Index < 4; Index++)
	{
		PECI_WPL1_Buffer[Index] = PowerLimit1TDP;
		PECI_WPL2_Buffer[Index] = PowerLimit2Max;
		PECI_WPL4_Buffer[Index] = PowerLimit4Max;
	}
}

#endif // (SEPARATE_POWER_LIMIT)

/**
 * @brief Sets the PL1, PL2, and PL4 power limit buffer values based on the current power mode and system status.
 *
 * This function updates the global power limit variables (u16PECI_PL1Watts, u16PECI_PL2Watts, u16PECI_PL4Watts)
 * by selecting appropriate values from PECI_WPL1_Buffer, PECI_WPL2_Buffer, and PECI_WPL4_Buffer arrays.
 * The selection logic depends on whether the system is in DC or AC mode, the adapter status, OCP trigger status,
 * and the presence of HP OGH (Overclocking Gaming Hub).
 * If the conditions for direct assignment are not met, the function delegates to ComparePL1PL2PL4SetLowest()
 * to determine the lowest suitable power limits.
 *
 * @note The behavior is conditional on the HP_GAMING_MODEL macro. If not defined, always calls ComparePL1PL2PL4SetLowest().
 */
void SetPL1PL2PL4_Buffer(void)
{
#if (HP_GAMING_MODEL)

	if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in)) || (u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))	/* DC mode */
	{
		if (u8DPLX == 0)													/* no OCP trigger and OGH set WMI PL1/PL2/PL4 */
		{
			if (PECI_WPL1_Buffer[PECI_NV_Buffer_Index] != 0)
			{
				u16PECI_PL1Watts = PECI_WPL1_Buffer[PECI_NV_Buffer_Index];
			}

			if (PECI_WPL2_Buffer[PECI_NV_Buffer_Index] != 0)
			{
				u16PECI_PL2Watts = PECI_WPL2_Buffer[PECI_NV_Buffer_Index];
			}

			if (PECI_WPL4_Buffer[PECI_NV_Buffer_Index] != 0)
			{
				u16PECI_PL4Watts = PECI_WPL4_Buffer[PECI_NV_Buffer_Index];
			}
		}
		else
		{
			ComparePL1PL2PL4SetLowest();
		}
	}
	else	/* AC mode */
	{
		if (IS_MASK_SET(u8HP_OGH_FLAG, HP_OGH_is_Existed) && (u8DPLX == 0))	/* no OCP trigger and OGH set WMI PL1/PL2/PL4 */
		{
			if (PECI_WPL1_Buffer[PECI_OGH_Buffer_Index] != 0)
			{
				u16PECI_PL1Watts = PECI_WPL1_Buffer[PECI_OGH_Buffer_Index];
			}

			if (PECI_WPL2_Buffer[PECI_OGH_Buffer_Index] != 0)
			{
				u16PECI_PL2Watts = PECI_WPL2_Buffer[PECI_OGH_Buffer_Index];
			}

			if (PECI_WPL4_Buffer[PECI_OGH_Buffer_Index] != 0)
			{
				u16PECI_PL4Watts = PECI_WPL4_Buffer[PECI_OGH_Buffer_Index];
			}
		}
		else
		{
			ComparePL1PL2PL4SetLowest();
		}
	}

#else
	ComparePL1PL2PL4SetLowest();
#endif
}

/**
 * @brief Sets the GPU temperature DPL1 (Dynamic Power Limit 1) settings based on various system flags and conditions.
 *
 * This function adjusts the PECI_WPL1_Buffer for the GPU temperature based on the current power source (adapter or battery),
 * BIOS options, GPU temperature, battery status, and other system flags. The settings are determined as follows:
 * - If the system is on adapter power and not in thermal factory mode:
 *   - If HP OGH exists, a specific table value would be set (currently commented out).
 *   - Otherwise, the buffer is set based on the GPU temperature:
 *     - >70°C: set to 30*8
 *     - >65°C: set to 40*8
 *     - <60°C: set to a value from DPL1_45WCPU_AC_TABLE for no OGH/HPCC.
 * - If the system is on battery and the battery is valid:
 *   - If battery RSOC < 40% and not in ACPI OS mode, set minimum DPLX and buffer using DPL1_45WCPU_DC_TABLE for lower 40%.
 *   - If battery is in low temperature environment and not in ACPI OS mode, set minimum DPLX and buffer using DPL1_45WCPU_DC_TABLE for low temp.
 *
 * @note Some settings for HP OGH and thermal factory mode are currently commented out.
 * @note Relies on several global variables and macros for system state and buffer access.
 */
void GPUTemp_DPL1_Setting(void)
{
	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
	{
		if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE, thermal_factory_mode))
		{
			if (IS_MASK_SET(u8HP_OGH_FLAG, HP_OGH_is_Existed))
			{
				//PECI_WPL1_Buffer[VGAtemp_Buffer_Index] = (DPL1_45WCPU_AC_TABLE[u8DPLX] * 8);
			}
			else
			{
				if (u8GPU_TEMP > 70)
				{
					PECI_WPL1_Buffer[VGAtemp_Buffer_Index] = (30*8);
				}
				else if (u8GPU_TEMP > 65)
				{
					PECI_WPL1_Buffer[VGAtemp_Buffer_Index] = (40*8);
				}
				else if (u8GPU_TEMP < 60)
				{
					PECI_WPL1_Buffer[VGAtemp_Buffer_Index] = (DPL1_45WCPU_AC_TABLE[DPLX_NO_OGH_HPCC] * 8);
				}
			}
		}
		else
		{
			//PECI_WPL1_Buffer[VGAtemp_Buffer_Index] = (DPL1_45WCPU_AC_TABLE[u8DPLX] * 8);
		}
	}
	else
	{
		if (IS_MASK_SET(u8BAT1_STATUS, bat_in) && IS_MASK_SET(u8BAT1_MISC3, bat1_valid))
		{
			if (u8BAT1_RSOC < 40)
			{
				if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
				{
					u8DPLX_MIN = DPLX_DC_LOWER_40;
					PECI_WPL1_Buffer[VGAtemp_Buffer_Index] = (DPL1_45WCPU_DC_TABLE[DPLX_DC_LOWER_40] * 8);
				}
			}

			if (IS_MASK_SET(u8BAT1_MISC5, BAT_LowTempEnv))
			{
				if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
				{
					u8DPLX_MIN = DPLX_DC_LOW_TEMP;
					PECI_WPL1_Buffer[VGAtemp_Buffer_Index] = (DPL1_45WCPU_DC_TABLE[DPLX_DC_LOW_TEMP] * 8);
				}
			}
		}
	}
}

/**
 * @brief Compares the PL1, PL2, and PL4 power limit wattage values across multiple buffers
 *        and sets each to the lowest value found.
 *
 * This function iterates through the PECI_WPL1_Buffer, PECI_WPL2_Buffer, and PECI_WPL4_Buffer arrays,
 * comparing the power limit values (in watts) for PL1, PL2, and PL4. It updates the global variables
 * u16PECI_PL1Watts, u16PECI_PL2Watts, and u16PECI_PL4Watts to the lowest value found for each limit.
 *
 * The number of buffers compared depends on the HP_GAMING_MODEL macro:
 *   - If HP_GAMING_MODEL is defined, only buffer 0 and buffer 1 are compared.
 *   - Otherwise, buffers 0 through 3 are compared.
 *
 * @note Buffers 3 and 4 are reserved for OGH and NV when HP_GAMING_MODEL is defined.
 */
void ComparePL1PL2PL4SetLowest(void)//Compare PL1,PL2,PL4 which watts is lowest
{
	UINT8 Index = 0;
	u16PECI_PL1Watts = PECI_WPL1_Buffer[Index];
	u16PECI_PL2Watts = PECI_WPL2_Buffer[Index];
	u16PECI_PL4Watts = PECI_WPL4_Buffer[Index];
#if (HP_GAMING_MODEL)

	/*
	 * only compare buffer 0 and buffer 1
	 * cause buffer 3 and buffer 4 is use by OGH and NV
	 */
	for (Index = 1; Index < 2; Index++)
#else
	for (Index = 1; Index < 4; Index++)
#endif
	{
		if (u16PECI_PL1Watts > PECI_WPL1_Buffer[Index])
		{
			u16PECI_PL1Watts = PECI_WPL1_Buffer[Index];
		}

		if (u16PECI_PL2Watts > PECI_WPL2_Buffer[Index])
		{
			u16PECI_PL2Watts = PECI_WPL2_Buffer[Index];
		}

		if (u16PECI_PL4Watts > PECI_WPL4_Buffer[Index])
		{
			u16PECI_PL4Watts = PECI_WPL4_Buffer[Index];
		}
	}
}

#if (AC_TURBO_ALGORITHM)
/**
 * @brief Controls the PECI (Platform Environment Control Interface) power management algorithm.
 *
 * This function implements a state machine to manage the power control sequence for the PECI interface.
 * It handles error recovery, initialization, reading and writing of power limits (PL1, PL2, PL4), and
 * executes the main power control algorithm. The function also manages error counters and delays between
 * PECI operations to ensure proper timing and error handling.
 *
 * The main steps include:
 *   - Error handling and PECI interface reinitialization if error count exceeds threshold.
 *   - State transitions for reading and writing power SKU units and power limits.
 *   - Execution of the main power control algorithm (e.g., turbo control).
 *   - Periodic reading of accumulated energy for CPU power calculation.
 *
 * The function uses several global variables and macros to track the current state, error counts,
 * and to interact with hardware registers and PECI commands.
 *
 * @note This function should be called periodically (e.g., from a timer or main loop) to advance the
 *       PECI power control state machine.
 */
void PECI_PowerCtrlAlgorithm(void)
{
	UINT8 result = 0;

	if (u16PECI_Task_Time)
	{
		return;
	}

	if (u8PECI_Error_Time > 10)
	{
#ifndef PECI_OVER_ESPI_SUPPORT
		/* New reinit approach to avoid CPU site hang up */
		SET_MASK(RSTC4, BIT4);		/* Reset PECI interface */
		Delay1MS(1);
#endif
		/* Clear error counter!! */
		u8PECI_Error_Time = 0;
		/* Reset PECI interface!! */
		PECI_ClearPSTVariables();
		PECI_ClearTCVariables();
#ifndef PECI_OVER_ESPI_SUPPORT
		/* New reinit approach to avoid CPU site hang up */
		GPCRF6 = OUTPUT;
		CLEAR_MASK(GPDRF,BIT(6));
		Delay1MS(1);
		PECI_Enable();
		Delay1MS(1);
		Init_PECI();
		PECI_Ping(PECI_CPU_ADDR, 0, 0);
#else
		Init_PECI();
#endif
		ECPECI_RamDebug(0xC2);
		ECPECI_RamDebug(0x2C);
		/* re initial PECI interface!! */
		SetPECIPowerCtrlStep(PECI_Step_Start);
		//return;
	}

	switch (u8PECI_Power_Step)
	{
	case PECI_Step_Start:			/* 0x01 */
		if (u8System_Pwr_State == SYSTEM_S0)
		{
			u8PECI_Error_Time = 0;
			SetPECIPowerCtrlStep(PECI_Step_ReadPSKUUnit);
		}

		break;

	case PECI_Step_ReadPSKUUnit:	/* 0x02 */
		if (PECI_ReadPowerUnit() == 0x01)		/* Read power SKU unit OK */
		{
			u8PECI_Error_Time = 0;
			SetPECIPowerCtrlStep(PECI_Step_DefaultPL1);
		}
		else
		{
			u8PECI_Error_Time++;
		}

		PECI_SetFunctionDelay(PECI_functionDelayTime);
		break;

	case PECI_Step_DefaultPL1:		/* 0x08 */
#ifdef PECI_OVER_ESPI_SUPPORT
		if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
		{
			result = OOB_PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPSU, 0x00, 0x00, 0x05, 0x05);
		}
		else
		{
			result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPSU, 0x00, 0x00, 0x05, 0x05);
		}

#else
		result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPSU, 0x00, 0x00, 0x05, 0x05);
#endif

		if (result)
		{
			u8PECI_Error_Time = 0;
			//TDP_DefaultSetting();
			IntelSetSystemPowerState(PState_PECI_Init);
			CLEAR_MASK(u8DEVICE_FLAG1,thermister_pl1);
			SetPECIPowerCtrlStep(PECI_Step_WritePL1);
		}
		else
		{
			u8PECI_Error_Time++;
		}

		PECI_SetFunctionDelay(PECI_functionDelayTime);
		break;

	case PECI_Step_ReadPL1:			/* 0x03 */
		if (PECI_ReadPowerLimit1() == 0x01)		/* Read power limit 1 done */
		{
			u8PECI_Error_Time = 0;
			SetPECIPowerCtrlStep(PECI_Step_Algorithm);
		}
		else
		{
			u8PECI_Error_Time++;
		}

		PECI_SetFunctionDelay(PECI_functionDelayTime);
		break;

	case PECI_Step_ReadPL2:			/* 0x06 */
		if (PECI_ReadPowerLimit2() == 0x01)
		{
			u8PECI_Error_Time = 0;

			if (u16PECI_RDPL2 == u16PECI_PL2Watts)
			{
				SetPECIPowerCtrlStep(PECI_Step_Algorithm);
			}
			else
			{
				SetPECIPowerCtrlStep(PECI_Step_WritePL2);
			}
		}
		else
		{
			u8PECI_Error_Time++;
		}

		PECI_SetFunctionDelay(PECI_functionDelayTime);
		break;

	case PECI_Step_WritePL1:		/* 0x04s */
		if (PECI_WritePowerLimit1(u16PECI_PL1Watts) == 0x01)
		{
			u8PECI_Error_Time = 0;
			SetPECIPowerCtrlStep(PECI_Step_ReadPL1);
		}
		else
		{
			u8PECI_Error_Time ++;
		}

		PECI_SetFunctionDelay(PECI_functionDelayTime);
		break;

	case PECI_Step_WritePL2:		/* 0x07 */
		if (PECI_WritePowerLimit2(u16PECI_PL2Watts) == 0x01)
		{
			u8PECI_Error_Time = 0;
			SetPECIPowerCtrlStep(PECI_Step_ReadPL2);
		}
		else
		{
			u8PECI_Error_Time ++;
		}

		PECI_SetFunctionDelay(PECI_functionDelayTime);
		break;

	case PECI_Step_WritePL4:		/* 0x0A */
		if (PECI_WritePowerLimit4(u16PECI_PL4Watts) == 0x01)
		{
			u8PECI_Error_Time = 0;
			SetPECIPowerCtrlStep(PECI_Step_ReadPL4);
		}
		else
		{
			u8PECI_Error_Time ++;
		}

		PECI_SetFunctionDelay(PECI_functionDelayTime);
		break;

	case PECI_Step_ReadPL4:			/* 0x09 */
		if (PECI_ReadPowerLimit4() == 0x01)
		{
			u8PECI_Error_Time = 0;

			if (u16PECI_RDPL4 == u16PECI_PL4Watts)
			{
				SetPECIPowerCtrlStep(PECI_Step_Algorithm);
			}
			else
			{
				SetPECIPowerCtrlStep(PECI_Step_WritePL4);
			}
		}
		else
		{
			u8PECI_Error_Time ++;
		}

		PECI_SetFunctionDelay(PECI_functionDelayTime);
		break;

	case PECI_Step_Algorithm:		/* 0x05 */
		PECI_ACTurboControlAlgorithm();

		if (u8PECI_Power_Step != PECI_Step_Algorithm)
		{
			/* need updatte peci data , reset counter and delay */
			u8PECI_Cal_EnergyTime = 0;
			//PECI_SetFunctionDelay(20);	//delay 100ms or write immediately ?
		}
		else
		{
			/* all peci data ready wait 1000ms read AccumulatedEnergy */
			if ((++u8PECI_Cal_EnergyTime) == 200)	/* 5ms * 200 = 1000ms */
			{
				u8PECI_Cal_EnergyTime = 0;

				if (IS_MASK_SET(u8SYS_MISC1, acpi_os) && (!u8HOST_CS_FLAG))
				{
#if (PECI_PKG_POWER_SUPPORT)
					PECI_ReadAccumulatedEnergyStatus();		/* calculate CPU watt for use */
#endif
				}
			}
		}

		break;

	case PECI_Step_Stop:			/* 0x10 */
		if (u16PECI_RDPL1 == 0)
		{
			SetPECIPowerCtrlStep(PECI_Step_Start);
		}

		break;

	default:
		break;
	}
}
#endif /*(AC_TURBO_ALGORITHM)*/

/**
 * @brief Controls the PECI (Platform Environment Control Interface) power management center.
 *
 * This function manages power control logic based on the current system power state.
 * - If the system is not in the S0 (working) state, the function returns immediately.
 * - If PM3_SUPPORT is enabled and the PECI stress tool is active (SrvPECIStress flag set in u8PSB_Cmd_Status),
 *   it handles the stress tool timing and command processing:
 *   - Increments a timer every 5ms, and when it reaches 10ms, processes the PST command or decrements the repeat interval.
 *   - Returns after handling the stress tool logic.
 * - Otherwise, it checks the current platform power every 5ms.
 * - If AC_TURBO_ALGORITHM is enabled, it also runs the power control algorithm.
 */
void PECI_PowerCtrlCenter(void)
{
	if (u8System_Pwr_State != SYSTEM_S0)		/* For PECI stress tool */
	{
		return;
	}

#ifdef PM3_SUPPORT

	if (IS_MASK_SET(u8PSB_Cmd_Status, SrvPECIStress))
	{
		if (++u8PSB_Timer >= 0x02)		/* 5ms * 2 = 10 ms */
		{
			u8PSB_Timer = 0x00;

			if (u8PSB_Rep_Interval_Time == 0x00)
			{
				ProcessPSTCmd();
			}
			else
			{
				u8PSB_Rep_Interval_Time--;
			}
		}

		return;
	}

#endif
	PECI_CheckCurrentPlatformPower();		/* Get current platform total power every 5ms */
#if (AC_TURBO_ALGORITHM)
	PECI_PowerCtrlAlgorithm();
#endif
}

/**
 * @brief Sets the current PECI power control step.
 *
 * This function updates the global variable `u8PECI_Power_Step` to the specified step value.
 *
 * @param step The desired PECI power control step to set.
 */
void SetPECIPowerCtrlStep(UINT8 step)
{
	u8PECI_Power_Step = step;
}

// ****************************************************************************
// PECI Stress Tool
// ****************************************************************************
// ----------------------------------------------------------------------------
// Process PECP stress tool command
// ----------------------------------------------------------------------------
#ifdef PM3_SUPPORT

/**
 * @brief Processes a PECI Stress Test (PST) command.
 *
 * This function handles the execution of a PECI stress command by configuring the PECI host,
 * sending write data, initiating the PECI transaction, and reading the response. It manages
 * repeat cycles, error handling, and updates relevant status and control variables.
 *
 * Operation steps:
 * - Checks if there are repeat cycles remaining.
 * - Sets up write and read lengths, client address, and command code.
 * - Sends write data to the PECI host, including special handling for WrPkgConfig commands.
 * - Starts the PECI transaction and waits for completion.
 * - On success, reads the response data into the buffer.
 * - On error, clears the read buffer and increments the error count.
 * - Updates repeat cycle count and interval time.
 * - Disables the PECI host and resets status.
 * - Stops the stress test on error if configured to do so.
 *
 * Global variables used/modified:
 * - u32PSB_Repeat_Cycle: Number of repeat cycles remaining.
 * - PECI_Stress_Buf: Buffer containing command parameters and data.
 * - u8PSB_Rep_Interval_Time: Interval time between repeat cycles.
 * - u32PECI_Error_Count: Counter for PECI errors.
 * - u8PSB_Cmd_Status: Status flags for the PECI stress command.
 *
 * Note:
 * - Assumes that all hardware-specific registers and macros (e.g., HOTRADDR, HOWRLR, HORDLR, etc.)
 *   are defined and accessible.
 * - Relies on external functions for PECI host control and status checking.
 */
void ProcessPSTCmd(void)
{
	UINT8 writelen, readlen, bufindex;
	UINT8 error;
	error = 0x00;
	bufindex = 0x00;

	if (u32PSB_Repeat_Cycle != 0x00)
	{
		writelen = PECI_Stress_Buf[F_PSB_WRITE_LEN];
		readlen = PECI_Stress_Buf[F_PSB_READ_LEN];
		PECI_HostEnable();
		HOTRADDR = PECI_Stress_Buf[F_PSB_CLIENT_ADDR];
		HOWRLR = PECI_Stress_Buf[F_PSB_WRITE_LEN];
		HORDLR = PECI_Stress_Buf[F_PSB_READ_LEN];

		if (writelen != 0x00)
		{
			HOCMDR = PECI_Stress_Buf[F_PSB_CmdCode];
			writelen--;
			bufindex++;
		}

		if (PECI_Stress_Buf[F_PSB_CmdCode] == PECI_CMD_WrPkgConfig)
		{
			PECI_HostControl(AWFCS_EN);
			writelen--;
		}

		while (writelen != 0x00)
		{
			HOWRDR = PECI_Stress_Buf[F_PSB_CmdCode+bufindex];
			writelen--;
			bufindex++;
		}

		if (PECI_CheckHostBusy())
		{
			PECI_HostControl(START);

			if (PECI_CheckHostFinish())	/* OK */
			{
				if (PECI_Stress_Buf[F_PSB_CmdCode] == PECI_CMD_WrPkgConfig)
				{
					bufindex++;			/* AWFCS */
				}

				bufindex++;				/* FCS */

				while (readlen != 0x00)
				{
					PECI_Stress_Buf[F_PSB_CmdCode+bufindex] = HORDDR;
					readlen--;
					bufindex++;
				}

				error = 0x00;
			}
			else						/* error */
			{
				error = 0x01;
			}
		}
		else
		{
			error = 0x01;
		}

		u32PSB_Repeat_Cycle--;
		(*((UINT32 *)PECI_Stress_Buf)) = u32PSB_Repeat_Cycle;
		u8PSB_Rep_Interval_Time = PECI_Stress_Buf[F_PSB_REP_INTERVAL];
		PECI_HostDisable();
		ResetPECIStatus();

		if (error == 0x01)
		{
			if (PECI_Stress_Buf[F_PSB_CmdCode] == PECI_CMD_WrPkgConfig)
			{
				bufindex++;				/* AWFCS */
			}

			bufindex++;					/* FCS */

			while (readlen != 0x00)		/* Clear read length buffer */
			{
				PECI_Stress_Buf[F_PSB_CmdCode+bufindex] = 0x00;
				readlen--;
				bufindex++;
			}

			u32PECI_Error_Count++;

			if (PECI_Stress_Buf[F_PSB_STOP_ON_ERROR] != 0x00)
			{
				CLEAR_MASK(u8PSB_Cmd_Status, SrvPECIStress);
			}
		}
	}
	else
	{
		CLEAR_MASK(u8PSB_Cmd_Status, SrvPECIStress);
	}
}

/**
 * @brief Issues a PECI (Platform Environment Control Interface) stress command.
 *
 * This function initializes error counters and timers related to PECI stress testing,
 * sets the command status flag for PECI stress, and loads the repeat cycle count
 * from the PECI stress buffer.
 *
 * Global Variables Modified:
 * - u32PECI_Error_Count: Reset to 0.
 * - u8PSB_Timer: Reset to 0.
 * - u8PSB_Rep_Interval_Time: Reset to 0.
 * - u8PSB_Cmd_Status: SrvPECIStress bit is set.
 * - u32PSB_Repeat_Cycle: Loaded from PECI_Stress_Buf.
 */
void PECI_PSTIssueCmd(void)
{
	u32PECI_Error_Count = 0;
	u8PSB_Timer = 0;
	u8PSB_Rep_Interval_Time = 0;
	SET_MASK(u8PSB_Cmd_Status, SrvPECIStress);
	u32PSB_Repeat_Cycle = (*((UINT32 *)PECI_Stress_Buf));
}

/**
 * @brief Ends the PECI PST (Platform Service Test) command sequence.
 *
 * This function clears all PST-related variables by calling PECI_ClearPSTVariables().
 * It is typically used to reset or clean up the state after a PST command operation.
 */
void PECI_PSTEndCmd(void)
{
	PECI_ClearPSTVariables();
}

/**
 * @brief Writes the value of PM3Data into the PECI_Stress_Buf buffer at a calculated position.
 *
 * This function stores the current value of PM3Data into the PECI_Stress_Buf array.
 * The position in the buffer is determined by subtracting PM3DataCount from BufferLength.
 *
 * Note:
 * - Assumes that PECI_Stress_Buf, BufferLength, PM3DataCount, and PM3Data are defined and valid.
 * - No bounds checking is performed on the calculated index.
 */
void PECI_PSTWriteBuffer(void)
{
	PECI_Stress_Buf[BufferLength-PM3DataCount] = PM3Data;
}

/**
 * @brief Sets the PECI PST read buffer index to the current buffer length.
 *
 * This function updates the global variable `u8PSB_RDBuf_Index` to match the value of `BufferLength`.
 * It is typically used to reset or synchronize the read buffer index with the current length of the buffer.
 *
 * Note: Ensure that `u8PSB_RDBuf_Index` and `BufferLength` are properly defined and accessible in the scope.
 */
void PECI_PSTReadBuffer(void)
{
	u8PSB_RDBuf_Index = BufferLength;
}

/**
 * @brief Sends buffered PECI data if available.
 *
 * This function checks if there is data in the PECI stress buffer to be sent.
 * If the read buffer index (u8PSB_RDBuf_Index) is not zero and the output buffer flag (P_OBF)
 * in the PM3STS register is clear, it sends the next byte from the PECI_Stress_Buf
 * using the PMC3Output function and decrements the buffer index.
 *
 * Preconditions:
 * - u8PSB_RDBuf_Index, BufferLength, PECI_Stress_Buf, PM3STS, and P_OBF must be defined.
 * - PMC3Output and IS_MASK_CLEAR must be implemented.
 *
 * Side Effects:
 * - Modifies u8PSB_RDBuf_Index.
 * - Sends data via PMC3Output.
 */
void PECI_SendBufferData(void)
{
	if (u8PSB_RDBuf_Index != 0x00)
	{
		if (IS_MASK_CLEAR(PM3STS, P_OBF))
		{
			PMC3Output(PECI_Stress_Buf[BufferLength-u8PSB_RDBuf_Index]);
			u8PSB_RDBuf_Index--;
		}
	}
}

/**
 * @brief Reads the PECI error count and outputs each byte via PMC3.
 *
 * This function retrieves the 32-bit PECI error count, splits it into 4 bytes,
 * and attempts to output each byte through PMC3. For each byte, it enables a timer
 * and waits for the output buffer to be free. If the timer overflows before the buffer
 * is available, the operation is aborted. The timer is stopped at the end of the process.
 *
 * @note The function uses a timeout mechanism to avoid indefinite waiting if the output
 *       buffer is not ready.
 */
void PECI_PSTReadErrorCount(void)
{
	UINT8 u8_byte_index, timeout;
	UINT8 u8_peci_err_count[4];
	timeout = 0x00;
	(*((UINT32 *)u8_peci_err_count)) = u32PECI_Error_Count;

	for (u8_byte_index = 0x00; u8_byte_index < 4; u8_byte_index++)
	{
		Enable_ETimer_T(30);

		while (IS_MASK_SET(PM3STS, P_OBF))
		{
			if (Check_ETimer_T_Overflow() == ExTimerOverflow)
			{
				timeout = 0x01;
				break;
			}
			else
			{
				timeout = 0x00;
			}
		}

		if (timeout == 0x01)
		{
			break;
		}
		else
		{
			PMC3Output(u8_peci_err_count[u8_byte_index]);
		}
	}

	Stop_ETimer_T();
}

/**
 * @brief Reads the PECI PST (Platform Environment Control Interface Power Status Table) status.
 *
 * This function enables a timer and waits for the PM3STS output buffer full (OBF) flag to clear,
 * or until the timer overflows. If the timer does not overflow and the OBF flag is cleared,
 * it outputs the PSB command status via PMC3Output. The timer is stopped at the end of the operation.
 *
 * The function ensures that the PECI status is only read when the output buffer is ready,
 * and provides a timeout mechanism to avoid indefinite waiting.
 *
 * @note
 * - Relies on hardware-specific macros and functions: Enable_ETimer_T, IS_MASK_SET, Check_ETimer_T_Overflow,
 *   ExTimerOverflow, ExTimerNoOverflow, PMC3Output, Stop_ETimer_T.
 * - Assumes u8PSB_Cmd_Status is a valid command/status byte for output.
 */
void PECI_PSTReadStatus(void)
{
	Enable_ETimer_T(30);

	while (IS_MASK_SET(PM3STS, P_OBF))
	{
		if (Check_ETimer_T_Overflow() == ExTimerOverflow)
		{
			break;
		}
	}

	if (Check_ETimer_T_Overflow() == ExTimerNoOverflow)
	{
		PMC3Output(u8PSB_Cmd_Status);
	}

	Stop_ETimer_T();              // Disable timer1
}
#endif

/**
 * @brief Clears and resets all PECI PST (Platform Service Timer) related variables to their default values.
 *
 * This function sets all global variables associated with the PECI PST mechanism to zero.
 * It is typically used to reinitialize the state before starting a new PECI operation or after completing one.
 *
 * Variables cleared:
 * - u8PSB_Timer: Timer counter for PST operations.
 * - u8PSB_Cmd_Status: Status of the last PST command.
 * - u8PSB_Rep_Interval_Time: Interval time for PST repeat operations.
 * - u32PSB_Repeat_Cycle: Counter for the number of PST repeat cycles.
 * - u8PSB_RDBuf_Index: Index for the PST read buffer.
 */
void PECI_ClearPSTVariables(void)
{
	u8PSB_Timer = 0;
	u8PSB_Cmd_Status = 0;
	u8PSB_Rep_Interval_Time = 0;
	u32PSB_Repeat_Cycle = 0;
	u8PSB_RDBuf_Index = 0;
}

/**
 * @brief Sets the delay time for the PECI function.
 *
 * This function sets the delay time for the PECI task. The time base is 1 millisecond.
 *
 * @param time The delay time in milliseconds to be set for the PECI task.
 */
void PECI_SetFunctionDelay(UINT16 time)   // Time base is 1ms
{
	u16PECI_Task_Time = time;
}

/**
 * @brief Writes the specified power limit (PL4) value to the CPU via PECI.
 *
 * This function sets the PL4 (Power Limit 4) value for the CPU by preparing
 * the appropriate PECI write buffer and invoking the PECI write command.
 * It supports both standard PECI and PECI over eSPI (if enabled).
 *
 * @param watts The power limit value in watts to be written to PL4.
 * @return UINT8 Returns 0x01 if the write operation was successful, 0x00 otherwise.
 */
UINT8 PECI_WritePowerLimit4(UINT16 watts)
{
	UINT8 result = 0;
	UINT16 PL4_Watts;
	PL4_Watts = watts;
	PECI_WriteBuffer[0] = PL4_Watts;
	PECI_WriteBuffer[1] = (PL4_Watts >> 8);
	PECI_WriteBuffer[2] = 0x00;
	PECI_WriteBuffer[3] = 0x00;
	u16PECI_RDPL4 = 0x00;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		result = OOB_PECI_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL4, 0x00, 0x00, 0x01, 0x0A);
	}
	else
	{
		result = PECI_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL4, 0x00, 0x00, 0x01, 0x0A);
	}

#else
	result = PECI_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL4, 0x00, 0x00, 0x01, 0x0A);
#endif

	if (result)
	{
		result = 0x01;
	}
	else
	{
		result = 0x00;
	}

	return (result);
}

/**
 * @brief Reads the Power Limit 4 (PL4) value from the CPU via PECI.
 *
 * This function attempts to read the PL4 value using either the OOB (Out-Of-Band) PECI interface
 * or the standard PECI interface, depending on the configuration and runtime flags.
 * The function updates the global variables `u16PECI_RDPL4` and `u8WMI_PL4_R` with the
 * retrieved PL4 value if the read is successful.
 *
 * @return UINT8
 *         - 0x01: Read operation was successful and PL4 value was updated.
 *         - 0x00: Read operation failed.
 *
 * @note Requires the following global variables and macros:
 *       - u8OOB_PECI_Flag, peci_from_oob_enable, IS_MASK_SET
 *       - PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, PECI_Index_PPL4
 *       - OOB_PECI_RdPkgConfig(), PECI_RdPkgConfig()
 *       - u16PECI_RDPL4, u8WMI_PL4_R
 *       - PECI_OVER_ESPI_SUPPORT (compile-time macro)
 */
UINT8 PECI_ReadPowerLimit4(void)
{
	UINT8 result = 0;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		result = OOB_PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPL4, 0x00, 0x00, 0x05, 0x05);
	}
	else
	{
		result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPL4, 0x00, 0x00, 0x05, 0x05);
	}

#else
	result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPL4, 0x00, 0x00, 0x05, 0x05);
#endif

	if (result)
	{
		u16PECI_RDPL4 = (UINT16)((UINT16)PECI_ReadBuffer[0] + (UINT16)(PECI_ReadBuffer[1] << 8));
		u8WMI_PL4_R = u16PECI_RDPL4 >> 3;
		result = 0x01;
	}
	else
	{
		result = 0x00;
	}

	return (result);
}

/**
 * @brief Sets the PL4 power limit in watts for PECI (Platform Environment Control Interface).
 *
 * This function assigns the specified power limit (in watts) to the global variable
 * `u16PECI_PL4Watts` and initiates the process to write the PL4 value by calling
 * `SetPECIPowerCtrlStep` with the `PECI_Step_WritePL4` step.
 *
 * @param watts The PL4 power limit to set, in watts.
 */
void PECI_SETPL4Watts(UINT16 watts)
{
	u16PECI_PL4Watts = watts;
	SetPECIPowerCtrlStep(PECI_Step_WritePL4);
}

#if (DYNAMIC_PL1_SUPPORT)	// NEED TO CHECK 0617
/**
 * @brief Dynamically adjusts the PL1 (Power Limit 1) value based on thermal and platform conditions.
 *
 * This function is intended to be called periodically (time base: 1 second) to manage the CPU power limit
 * according to the current board configuration, CPU type, and thermal sensor readings. It supports different
 * board and CPU configurations, and adapts PL1 high/low limits and thermal thresholds accordingly.
 *
 * The function operates in two main modes:
 *   - If SEPARATE_POWER_LIMIT is defined, it uses PECI_Dynamic_Set and PECI_Dynamic_Temp to determine limits and temperature.
 *   - Otherwise, it selects limits and thresholds based on board and CPU IDs, and uses a thermistor temperature reading.
 *
 * If DPTF (Dynamic Platform and Thermal Framework) is inactive or disabled, the function increments or decrements
 * the PL1 value in steps (DPL_StepSize) based on the temperature crossing high or low thresholds, ensuring PL1 stays
 * within defined limits. It also resets the error timer on each adjustment.
 *
 * If DPTF is active, PL1 is set to the default PowerLimit1TDP value.
 *
 * Optionally, if HP_CONNECTEDSTANDBY or IR_SENSOR_SUPPORT are enabled, additional logic is included for handling
 * connected standby and IR sensor-based thermal management.
 *
 * @note This function relies on several global variables and macros for platform state, configuration, and thresholds.
 * @note The function is designed for embedded firmware (e.g., EC/BIOS) and assumes 1-second periodic invocation.
 */
void PeciDynamicPL1Function(void)           // Time base is 1s
{
	//WORD UnitofPower;
	//WORD PL1_MINWatts;
	//WORD PL1_TDPWatts;
	BYTE temperature_DPTF;
#ifdef SEPARATE_POWER_LIMIT
	// Set Temp limit & PLx Max min limit
	PECI_Dynamic_Set();
	// Get temp
	temperature_DPTF = PECI_Dynamic_Temp();
#else

	switch (u8Board_Id)
	{
	case RPL_CPU_RTK_PD_DIS:
	case RPL_CPU_CC_LOGIC_DIS:
		// RPL-U 15W DIS
		u16PL1_HiLimit_Watt = DPL1_RPL_15W_Max;
		u16PL1_LoLimit_Watt = DPL1_RPL_15W_Min;
		u8Thermistor_Temp_HiLimit = ThermistorTriggerPoint_RPL_15W;
		u8Thermistor_Temp_LoLimit = ThermistorReleasePoint_RPL_15W;
		break;

	case RPL_CPU_RTK_PD_UMA:
	case RPL_CPU_CC_LOGIC_UMA:

		/* RPL-U/RPL-P/RPL-H UMA */
		switch (u8CPU_ID)
		{
		case RPL_H : /* RPL-H45W UMA*/
		case RPL_P : /* RPL-H428 UMA*/
			// RPL-P 28W UMA
			u16PL1_HiLimit_Watt = DPL1_RPL_28W_Max;
			u16PL1_LoLimit_Watt = DPL1_RPL_28W_Min;
			u8Thermistor_Temp_HiLimit = ThermistorTriggerPoint_RPL_28W;
			u8Thermistor_Temp_LoLimit = ThermistorReleasePoint_RPL_28W;
			break;

		default:
			// RPL-U 15W UMA
			u16PL1_HiLimit_Watt = DPL1_RPL_15W_Max;
			u16PL1_LoLimit_Watt = DPL1_RPL_15W_Min;
			u8Thermistor_Temp_HiLimit = ThermistorTriggerPoint_RPL_15W;
			u8Thermistor_Temp_LoLimit = ThermistorReleasePoint_RPL_15W;
			break;
		};

		break;

	case ADLN_CPU_6W_RTK_PD_UMA:
	case ADLN_CPU_6W_CC_LOGIC_UMA:
		// ADL-N 6W
		u16PL1_HiLimit_Watt = DPL1_ADL_6W_Max;
		u16PL1_LoLimit_Watt = DPL1_ADL_6W_Min;
		u8Thermistor_Temp_HiLimit = ThermistorTriggerPoint_ADL_6W;
		u8Thermistor_Temp_LoLimit = ThermistorReleasePoint_ADL_6W;
		break;

	case ADLN_CPU_15W_RTK_PD_UMA:
	case ADLN_CPU_15W_CC_LOGIC_UMA:
		// ADL-N 15W
		u16PL1_HiLimit_Watt = DPL1_ADL_15W_Max;
		u16PL1_LoLimit_Watt = DPL1_ADL_15W_Min;
		u8Thermistor_Temp_HiLimit = ThermistorTriggerPoint_ADL_15W;
		u8Thermistor_Temp_LoLimit = ThermistorReleasePoint_ADL_15W;
		break;

	default:
		u16PL1_HiLimit_Watt = DPL1_RPL_15W_Max;
		u16PL1_LoLimit_Watt = DPL1_RPL_15W_Min;
		u8Thermistor_Temp_HiLimit = ThermistorTriggerPoint_RPL_15W;
		u8Thermistor_Temp_LoLimit = ThermistorReleasePoint_RPL_15W;
		break;
	}

	temperature_DPTF = u8THERMISTOR1_TEMP;
#endif // (SEPARATE_POWER_LIMIT)
#ifdef HP_CONNECTEDSTANDBY

	if (((IS_MASK_SET(u8PLATFORM_MISC,dptf_off_mode)
			|| IS_MASK_CLEAR(u8PLATFORM_MISC,dptf_driver_en))
			|| IS_MASK_CLEAR(u8SYS_MISC1,acpi_os))
			&& (!u8HOST_CS_FLAG)
			&& (IS_MASK_CLEAR(u8BIOS_OPTION_MODE,thermal_factory_mode))
	   )
#else
	if ((IS_MASK_SET(u8PLATFORM_MISC,dptf_off_mode) || IS_MASK_CLEAR(u8PLATFORM_MISC,dptf_driver_en))
			||IS_MASK_CLEAR(u8SYS_MISC1,acpi_os))
#endif /*HP_CONNECTEDSTANDBY*/
	{
		u8Thm_PL1_SPL_Change++;

		if (u8Thm_PL1_SPL_Change >= DPL1_TChgSamplePeriod_Thm)      // charger
		{
			u8Thm_PL1_SPL_Change = 0;

			if (temperature_DPTF >= u8Thermistor_Temp_HiLimit)
			{
				if (PECI_WPL1_Buffer[PECI_ThermistorDPF_Buffer_Index] > u16PL1_LoLimit_Watt)			//if current PL1 more than u16PL1_LoLimit_Watt
				{
					PECI_WPL1_Buffer[PECI_ThermistorDPF_Buffer_Index] -= DPL_StepSize;

					if (PECI_WPL1_Buffer[PECI_ThermistorDPF_Buffer_Index] < u16PL1_LoLimit_Watt)
					{
						PECI_WPL1_Buffer[PECI_ThermistorDPF_Buffer_Index] = u16PL1_LoLimit_Watt;
					}

					u8PECI_Error_Time = 0;
				}
			}
			else if (temperature_DPTF <= u8Thermistor_Temp_LoLimit)
			{
				if (PECI_WPL1_Buffer[PECI_ThermistorDPF_Buffer_Index] < u16PL1_HiLimit_Watt)			//if current PL1 less than u16PL1_HiLimit_Watt
				{
					PECI_WPL1_Buffer[PECI_ThermistorDPF_Buffer_Index] += DPL_StepSize;

					if (PECI_WPL1_Buffer[PECI_ThermistorDPF_Buffer_Index] >= u16PL1_HiLimit_Watt)
					{
						PECI_WPL1_Buffer[PECI_ThermistorDPF_Buffer_Index] = u16PL1_HiLimit_Watt;
					}

					u8PECI_Error_Time = 0;
				}
			}

			SetPL1PL2PL4_Buffer();
		}

#if 0 //(IR_SENSOR_SUPPORT)		// NEED TO CHECK

		if (!u8KBTP_MISC2,kb_disable_by_sensor) //clamshell mode
		{
			switch (u8THERMAL_MODE & 0x0F)
			{
			case quiet_mode :
				u16PL1_HiLimit_Watt = PL1_Quiet_UpLimit_W;
				u16PL1_LoLimit_Watt = PL1_Quiet_DnLimit_W;
				u8Thermistor_Temp_HiLimit = Thermistor_Temp_Quiet_UpLimit;
				u8Thermistor_Temp_LoLimit = Thermistor_Temp_Quiet_DnLimit;
				break;

			case cooler_mode :  //cooler mode //check
				u16PL1_HiLimit_Watt = PL1_Cooler_UpLimit_W;
				u16PL1_LoLimit_Watt = PL1_Cooler_DnLimit_W;
				u8Thermistor_Temp_HiLimit = Thermistor_Temp_Cooler_UpLimit;
				u8Thermistor_Temp_LoLimit = Thermistor_Temp_Cooler_DnLimit;
				break;

			case performance_mode: // performance mode
				u16PL1_HiLimit_Watt = PL1_Perf_UpLimit_W;
				u16PL1_LoLimit_Watt = PL1_Perf_DnLimit_W;
				u8Thermistor_Temp_HiLimit = Thermistor_Temp_Perf_UpLimit;
				u8Thermistor_Temp_LoLimit = Thermistor_Temp_Perf_DnLimit;
				break;

			default:    //Normal Mode   //Check
				u16PL1_HiLimit_Watt = PL1_Normal_UpLimit_W;
				u16PL1_LoLimit_Watt = PL1_Normal_DnLimit_W;
				u8Thermistor_Temp_HiLimit = Thermistor_Temp_Normal_UpLimit;
				u8Thermistor_Temp_LoLimit = Thermistor_Temp_Normal_DnLimit;
				break;
			}
		}
		else //tablet mode
		{
			switch (u8THERMAL_MODE & 0x0F)
			{
			case quiet_mode:
				u16PL1_HiLimit_Watt = T_PL1_Quiet_UpLimit_W;
				u16PL1_LoLimit_Watt = T_PL1_Quiet_DnLimit_W;
				u8Thermistor_Temp_HiLimit = T_Thermistor_Temp_Quiet_UpLimit;
				u8Thermistor_Temp_LoLimit = T_Thermistor_Temp_Quiet_DnLimit;
				break;

			case cooler_mode:  //cooler mode //check
				u16PL1_HiLimit_Watt = T_PL1_Cooler_UpLimit_W;
				u16PL1_LoLimit_Watt = T_PL1_Cooler_DnLimit_W;
				u8Thermistor_Temp_HiLimit = T_Thermistor_Temp_Cooler_UpLimit;
				u8Thermistor_Temp_LoLimit = T_Thermistor_Temp_Cooler_DnLimit;
				break;

			case performance_mode: // performance mode
				u16PL1_HiLimit_Watt = T_PL1_Perf_UpLimit_W;
				u16PL1_LoLimit_Watt = T_PL1_Perf_DnLimit_W;
				u8Thermistor_Temp_HiLimit = T_Thermistor_Temp_Perf_UpLimit;
				u8Thermistor_Temp_LoLimit = T_Thermistor_Temp_Perf_DnLimit;
				break;

			default:    //Normal Mode
				u16PL1_HiLimit_Watt = T_PL1_Normal_UpLimit_W;
				u16PL1_LoLimit_Watt = T_PL1_Normal_DnLimit_W;
				u8Thermistor_Temp_HiLimit = T_Thermistor_Temp_Normal_UpLimit;
				u8Thermistor_Temp_LoLimit = T_Thermistor_Temp_Normal_DnLimit;
				break;
			}
		}

		u8PL1_SPL_Change++;     //

		if (u8PL1_SPL_Change >= DPL1_TChgSamplePeriod)      // charger
		{
			if (u8IR_SENSOR_TEMP >= u8Thermistor_Temp_HiLimit)
			{
				if ((PowerLimit1TDP + u16Dynamic_Watts) > u16PL1_LoLimit_Watt)
				{
					u16Dynamic_Watts = u16Dynamic_Watts - DPL1_1StepValud;	// 1 step 1W
					u8PECI_Error_Time = 0;
					SetPECIPowerCtrlStep(PECI_Step_WritePL1);
				}
			}
			else if (u8IR_SENSOR_TEMP <= u8Thermistor_Temp_LoLimit)
			{
				if ((PowerLimit1TDP + u16Dynamic_Watts) < u16PL1_HiLimit_Watt)
				{
					u16Dynamic_Watts = u16Dynamic_Watts + DPL1_1StepValud;	// 1 step 1W
					u8PECI_Error_Time = 0;
					SetPECIPowerCtrlStep(PECI_Step_WritePL1);
				}
			}

			u8PL1_SPL_Change = 0;
		}

#endif
	}
	else
	{
		//if DPTF active set PL1 and PL2 to MAX(perference mode)
		if (PECI_WPL1_Buffer[PECI_ThermistorDPF_Buffer_Index] != PowerLimit1TDP)
		{
			PECI_WPL1_Buffer[PECI_ThermistorDPF_Buffer_Index] = PowerLimit1TDP;
		}
	}
}
#endif	/*DYNAMIC_PL1_SUPPORT*/

#if (OCP_DPL1_SUPPORT)
/**
 * @brief Handles Dynamic Power Limit 1 (DPL1) state transitions and updates related buffers.
 *
 * This function manages the DPL1 state machine based on the provided event. It adjusts the DPL1 index (`u8DPLX`)
 * according to the event type, updates system flags and causes, and writes the appropriate power limit values
 * to PECI buffers. It also manages debounce timing and interacts with GPU Dx state and AC/DC power conditions.
 *
 * @param event The DPL1 event to process. Supported events include:
 *              - DPLX_STEP_UP: Increase DPL1 index.
 *              - DPLX_STEP_DOWN: Decrease DPL1 index.
 *              - DPLX_SET_LOWEST: Set DPL1 index to maximum.
 *              - DPLX_SET_RESET: Reset DPL1 index (currently commented out).
 *              - DPLX_SET_ERROR: Do not change DPL1 index, but rewrite DPL1 value.
 *              - DPLX_SET_FIXED: Reserved for fixed DPL1 index.
 *
 * @note
 * - The function checks debounce count and only processes certain events if the count is zero.
 * - Updates system flags for CPU/GPU PROCHOT and OCP protection based on DPL1 index.
 * - Selects appropriate power limit tables based on AC/DC status, board ID, and other system flags.
 * - Handles special cases for factory mode and non-ACPI mode.
 * - Sets debounce count to 3 (time base 500ms) after processing.
 */
void OCP_DPL1(UINT8 event)//Add Z.M for NL9 DPL1 test
{
	if ((u8DPL1_Debounce_Count != 0)
			&& (event != DPLX_SET_ERROR)
			&& (event != DPLX_SET_LOWEST)
	   )
	{
		return;
	}

	switch (event)
	{
	case DPLX_STEP_UP:
		if ((u8Throttle_Cause == throttle_ac_ocp_peak_on) || (u8Throttle_Cause == throttle_bat_ocp_peak_on))
		{
			u8DPLX = u8DPLX_MAX;
		}
		else
		{
			if (u8DPLX < u8DPLX_MAX)
			{
				u8DPLX++;
			}
		}

		break;

	case DPLX_STEP_DOWN:
		if (u8DPLX > u8DPLX_MIN)
		{
			u8DPLX--;
		}
		else
		{
			u8DPLX = u8DPLX_MIN;
		}

		break;

	case DPLX_SET_LOWEST://Set u8DPLX = 10 & write the default PL1 to PECI
		u8DPLX = u8DPLX_MAX;
		break;

	case DPLX_SET_RESET://Set u8DPLX = 0 & write the default PL1 to PECI
		//u8DPLX = 0 ;
		break;

	case DPLX_SET_ERROR://dont set the u8DPLX and re write the DPL1 value
		break;

	case DPLX_SET_FIXED:
		break;
	}

	if (GetGpuIdToDxState())
	{
		SetupGPUDxState();
	}

	if (u8DPLX == u8DPLX_MAX)
	{
		EnableACAPUProcHot();
		SET_MASK(u8SYS_MISC2, cpu_prochot);
		SET_MASK(u8CPU_Prochot_Cause, CPU_OCP_Peak);
		SET_MASK(u8SYS_MISC2, gpu_ocp_protect);
		SET_MASK(u8GPU_Prochot_Cause, GPU_OCP_Peak);
	}
	else
	{
		CLEAR_MASK(u8SYS_MISC2, cpu_prochot);
		CLEAR_MASK(u8CPU_Prochot_Cause, CPU_OCP_Peak);
		CLEAR_MASK(u8SYS_MISC2, gpu_ocp_protect);
		CLEAR_MASK(u8GPU_Prochot_Cause, GPU_OCP_Peak);
	}

#ifndef HWPM_DEFINE_DPLX
#ifdef SEPARATE_POWER_LIMIT
	Set_PLx_OCP_Buff();
#else

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
	{
		switch (u8Board_Id)
		{
		default:
			if (IS_MASK_SET(u8SYSTEM_FLAG1, uma_only_mode)
					&& (u8SMART_ADAPTER_STATUS == ADP_WMI_Light))
			{
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_45WCPU_AC_LIGHT_UMA_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_45WCPU_AC_LIGHT_UMA_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_45WCPU_AC_LIGHT_UMA_TABLE[u8DPLX] * 8);
			}
			else
			{
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_45WCPU_AC_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_45WCPU_AC_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_45WCPU_AC_TABLE[u8DPLX] * 8);
			}

			break;
		}
	}
	else
	{
		if (IS_MASK_SET(u8NV_Status, nv_driver_en))
		{
			switch (u8Board_Id)
			{
			default:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (NV_DPL1_45WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (NV_DPL2_45WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (NV_DPL4_45WCPU_DC_TABLE[u8DPLX] * 8);
				break;
			}
		}
		else
		{
			switch (u8Board_Id)
			{
			default:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_45WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_45WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_45WCPU_DC_TABLE[u8DPLX] * 8);
				//RamDebug(0xFF);
				//RamDebug(0x06);
				break;
			}
		}
	}

	//Check Non ACPI mode protect
	//if (IS_MASK_SET(u8BIOS_OPTION_MODE, uefi_F2_HP_diag))
	//{
	//PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = DPL1_45WCPU_SHELL_TABLE[Curr_PS];
	//PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = DPL2_45WCPU_SHELL_TABLE[Curr_PS];
	//	PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (NV_DPL1_45WCPU_DC_TABLE[u8DPLX] * 8);
	//	PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (NV_DPL2_45WCPU_DC_TABLE[u8DPLX] * 8);
	//	PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (NV_DPL4_45WCPU_DC_TABLE[u8DPLX] * 8);
	//}
	if (IS_MASK_SET(u8Factory_MODS, MODS_ON))
	{
		PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (35*8);
	}

#endif // (#ifndef SEPARATE_POWER_LIMIT)
	SetPL1PL2PL4_Buffer();
	u8DPL1_Debounce_Count = 3;//Set DPL1 Debounce time ,time base 500ms
#endif
}
#endif /* OCP_DPL1_SUPPORT */

#if (PECI_PKG_POWER_SUPPORT)
/**
 * @brief Reads the accumulated energy status from the CPU via PECI and calculates power metrics.
 *
 * This function communicates with the CPU using the PECI (Platform Environment Control Interface)
 * to read the accumulated energy value. It then calculates the CPU power consumption based on the
 * difference between the current and previous accumulated energy readings, taking into account
 * possible overflow. The function also computes the system power and "other" power consumption,
 * considering battery charge/discharge status and AC input.
 *
 * Power calculations use the energy unit defined by PACKAGE_POWER_SKU_UNIT (default 15.3uJ),
 * and the results are scaled to 10mW units. The function updates global variables for CPU wattage,
 * charge wattage, and other wattage accordingly.
 *
 * Global Variables Modified:
 *   - u32PECI_Accumulated_Energy
 *   - u32PECI_Accumulated_Energy_Last
 *   - u16CPU_Watt
 *   - u16Charge_Watt
 *   - u16Other_Watt
 *   - u8CPU_Watt_Div
 *
 * Preconditions:
 *   - PECI interface must be initialized and available.
 *   - Global variables used for power and energy tracking must be defined.
 *
 * Notes:
 *   - Handles overflow of the accumulated energy counter.
 *   - Supports reading via OOB PECI over eSPI if enabled.
 *   - Resets "other watt" value if PECI read fails.
 */
void PECI_ReadAccumulatedEnergyStatus(void)		// [CHECKED] NEED TO CHECK DATA
{
	UINT16 Temp_H, Temp_L;
	UINT32 LTemp;
	UINT8 result = FALSE;
	u8CPU_Watt_Div++;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		result = OOB_PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_AESR, 0xFF, 0x00, 0x05, 0x05);
	}
	else
	{
		result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_AESR, 0xFF, 0x00, 0x05, 0x05);
	}

#else
	result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_AESR, 0xFF, 0x00, 0x05, 0x05);
#endif

	if (result)
	{
		/*
		 * Calculate CPU power
		 */
		/*BIT 31~0 */
		/*
		 * Energy units for this read are determined as per the
		 * PACKAGE_POWER_SKU_UNIT (PACKAGE_POWER_SKU_UNIT default is 15.3uJ)
		 */
		// Save to RAM for calculate!!
		Temp_H = (UINT16)((PECI_ReadBuffer[3] << 8) + (PECI_ReadBuffer[2]));
		Temp_L = (UINT16)((PECI_ReadBuffer[1] << 8) + (PECI_ReadBuffer[0]));
		u32PECI_Accumulated_Energy = ((UINT32)(Temp_H << 16) + Temp_L);

		if (u32PECI_Accumulated_Energy_Last < u32PECI_Accumulated_Energy)
		{
			LTemp = u32PECI_Accumulated_Energy - u32PECI_Accumulated_Energy_Last;
		}
		else if (u32PECI_Accumulated_Energy_Last > u32PECI_Accumulated_Energy)
		{
			// if accumulated value is overflow!!
			LTemp = (0xFFFFFFFF - u32PECI_Accumulated_Energy_Last) + u32PECI_Accumulated_Energy;
		}
		else
		{
			//if u32PECI_Accumulated_Energy_Last = u32PECI_Accumulated_Energy, maybe have someting worng, reset Other watt first!!
			//ECPECI_RamDebug(0xEE);
			u16Other_Watt = 0;
		}

		/*
		 * unit is 15.3uJ then change to 10mW(unit)
		 * energy unit is 14, so detect unit is 15.3u * 4 on this project!!
		 */
		u16CPU_Watt = (WORD)(((LTemp * (153 * 4)) / 100000) / u8CPU_Watt_Div);

		/*
		 * Calculate System power
		 */

		/*
		 * Calculate Other power
		 */
		if ((IS_MASK_SET(u8POWER_FLAG1, adapter_in)) && (Read_ACIN()))
		{
			if ((u16BAT1_Rate & 0x8000) == 0x8000)
			{
				// if battery is discharge mode (hybrid)
				LTemp = (~u16BAT1_Rate) + 1;  	// 2's complement
				u16Charge_Watt = (UINT16)(((UINT32)u16BAT1_Volt * (UINT32)LTemp) / 10000);

				if ((u16SYSW_Average - u16CPU_Watt + u16Charge_Watt) > 0)
				{
					u16Other_Watt = u16SYSW_Average - u16CPU_Watt + u16Charge_Watt;
				}
			}
			else
			{
				//if batteyr is charge mode
				u16Charge_Watt = (UINT16)(((UINT32)u16BAT1_Volt * (UINT32)u16BAT1_Rate) / 10000);

				if ((u16SYSW_Average - u16CPU_Watt - u16Charge_Watt) > 0)
				{
					u16Other_Watt = u16SYSW_Average - u16CPU_Watt - u16Charge_Watt;
				}
			}
		}
		else
		{
			u16Charge_Watt = 0;

			if ((u16SYSW_Average - u16CPU_Watt) > 0)
			{
				u16Other_Watt = u16SYSW_Average - u16CPU_Watt;
			}
		}

		u32PECI_Accumulated_Energy_Last = u32PECI_Accumulated_Energy;
		u8CPU_Watt_Div = 0;
	}
	else
	{
		//ECPECI_RamDebug(0xDD);
		u16Other_Watt = 0;	// reset Other watt if can NOT read CPU package power!!
	}
}
#endif	/* (PECI_PKG_POWER_SUPPORT) */
#endif	/* (PECI_SUPPORT) */


