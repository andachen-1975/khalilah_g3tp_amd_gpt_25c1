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
/*
 * Init Enable PECI interface function
 */
void Init_PECI(void)
{
#ifdef PECI_OVER_ESPI_SUPPORT

	if (1)
	{
		SET_MASK(u8OOB_PECI_Flag, peci_from_oob_enable);
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE
		SET_MASK(ESOCTRL1, PUT_OOB_STATUS);
		SET_MASK(IER19, Int_eSPI);
		ISR19 = Int_eSPI; // W/C interrupt status
		//PECI_Ctrl_SEL.raw = 0xFFFF;
#endif
	}
	else
	{
		/* Enable PECI */
		GCR2 |= PECIE;
		CLEAR_MASK(HOCTL2R, BIT0 + BIT1 + BIT2);
		/* PECI frequency is 1MHz */
		SET_MASK(HOCTL2R, BIT0);
	}

#ifdef PECI_OVER_ESPI_INTERRUPT_MODE
	peci_center_init();
#endif
#else
	/* Enable PECI */
	GCR2 |= PECIE;
	CLEAR_MASK(HOCTL2R, BIT0 + BIT1 + BIT2);
	/* PECI frequency is 1MHz */
	SET_MASK(HOCTL2R, BIT0);
#endif
}

/*
 * Init Enable PECI interface function
 */
void PECI_Enable(void)
{
	PECI_ON();
}

/*
 * Init Disable PECI interface function
 */
void PECI_Disable(void)
{
	PECI_OFF();
}

/*
 * Init timer1 for interface time-out
 */
void PECI_InitTimeOutTimer(void)
{
	Enable_ETimer_T(30);
}

/*
 * CRC-8 polynomial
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

/*
 * Enables the PECI host controller.
 */
void PECI_HostEnable(void)
{
	HOCTLR |= (FIFOCLR+FCSERR_ABT+PECIHEN+CONCTRL);
}

/*
 * Disable the PECI host controller.
 */
void PECI_HostDisable(void)
{
	HOCTLR = 0x08;
}

/*
 * The PECI host controller will perform the desired transaction.
 */
void PECI_HostControl(UINT8 control)
{
	HOCTLR |= control;
}

/*
 * Check PECI interface busy or not
 * return :
 *          0 : 30 ms time out / 1 : OK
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

/*
 * Check PECI interface finish or not
 * return :
 *          0 : time-out or error / 1 : finish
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

/*
 * The function of clearing Host Status Register
 */
void ResetPECIStatus(void)
{
	HOSTAR = 0xFE;
}

/*
 * PECI Ping function
 *  return :
 *              1 : The targeted address of processor is able to respond
 *              0 : no respond
 *  Input :
 *              (1) addr : The address of processor
 *              (2) ReadLen read length always 0
 *              (3) WriteLen Write length always 0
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
/*
 * PECI get temperature command
 *  return :
 *              1 : done
 *              0 : error
 *  Input :
 *              (1) addr : The address of processor
 *              (2) *ReadData : the start address of variable to save data
 *              (3) ReadLen read length always 8
 *              (4) WriteLen Write length always 1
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
/*
 * PECI get temperature command
 *  return :
 *              1 : done
 *              0 : error
 *  Input :
 *              (1) addr : The address of processor
 *              (2) *ReadData : the start address of variable to save data
 *              (3) Domain : 0 or 1¡C
 *                           0 : Domain 0, 1 : Domain 1¡C
 *              (4) ReadLen read length always 2
 *              (5) WriteLen Write length always 1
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

/*
 * Read to the package configuration space (PCS) within the processor
 *  return :
 *              1 : done
 *              0 : error
 *  Input :
 *              (1) addr : The address of processor
 *              (2) *ReadData : the start address of variable to save data
 *              (3) Domain : 0 or 1¡C
 *                           0 : Domain 0, 1 : Domain 1¡C
 *              (4) Retry   0 or 1
 *              (5) Index
 *              (6) LSB of parameter
 *              (7) MSB of parameter
 *              (8) ReadLen read length 2 or 3 or 5
 *              (9) WriteLen write length 5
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

/*
 * Write to the package configuration space (PCS) within the processor
 *  return :
 *              1 : done / 0 : error
 *  Input :
 *              (1) addr : The address of processor
 *              (2) *WriteData : the start address of variable to wirte data
 *              (3) Domain : 0 or 1¡C
 *                           0 : Domain 0, 1 : Domain 1¡C
 *              (4) Retry   0 or 1
 *              (5) Index
 *              (6) LSB of parameter
 *              (7) MSB of parameter
 *              (8) ReadLen read length 1
 *              (9) WriteLen write length 0x07 or 0x08 or 0x0A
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

//-----------------------------------------------------------------------
// Read to Model Specific Registers function
//  return :
//              1 : u8_peci_done
//              0 : error
//  Input :
//              (1) addr : The address of processor
//              (2) *ReadData : the start address of variable to save data
//              (3) Domain : 0 or 1¡C
//                           0 : Domain 0, 1 : Domain 1¡C
//              (4) Retry   0 or 1
//              (5) ProcessorID
//              (6) LSB of parameter
//              (7) MSB of parameter
//              (8) ReadLen read length 0x02 or 0x03 or 0x05 or 0x09
//              (9) WriteLen write length 0x05
//-----------------------------------------------------------------------
#if 0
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
// ----------------------------------------------------------------------------
// Clear PECI turbo control variables
// ----------------------------------------------------------------------------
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

// ----------------------------------------------------------------------------
// The function of PECI3.0 Package power SKU unit read
// ----------------------------------------------------------------------------
void PECI_ReadPwrUnitOk(void)
{
	u8PECI_PowerUnit = (PECI_ReadBuffer[0] & 0x0F);		/* bit0 ~ bit3   */
	u8PECI_EnergyUnit = (PECI_ReadBuffer[1] & 0x1F);	/* bit8 ~ bit12  */
	u8PECI_TimeUnit = (PECI_ReadBuffer[2] & 0x0F);		/* bit16 ~ bit19 */
	u8PECI_Error_Time = 0;
	SetPECIPowerCtrlStep(PECI_Step_DefaultPL1);
	PECI_SetFunctionDelay(PECI_functionDelayTime);
}

void PECI_ReadPwrUnitFail(void)
{
	u8PECI_Error_Time++;
	PECI_SetFunctionDelay(PECI_functionDelayTime);
}

UINT8 PECI_ReadPowerUnit(void)
{
	UINT8 result = peci_cmd_fail;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE
		SET_MASK(u8_OOB_ServiceFlag0,peci_getpwr_unit);
#else
		result =  OOB_PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPSH, 0x00, 0x00, 0x05, 0x05);
#endif
	}
	else
	{
		result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPSH, 0x00, 0x00, 0x05, 0x05);
	}

#else
	result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPSH, 0x00, 0x00, 0x05, 0x05);
#endif
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		return (result);
	}

#endif

	if (result == peci_cmd_sccuess)
	{
		PECI_ReadPwrUnitOk();
	}
	else
	{
		PECI_ReadPwrUnitFail();
	}

	return (result);
}

void PECI_ReadDefaultPL1Ok(void)
{
	u8PECI_Error_Time = 0;
	//TDP_DefaultSetting();
	IntelSetSystemPowerState(PState_PECI_Init);
	CLEAR_MASK(u8DEVICE_FLAG1,thermister_pl1);
	SetPECIPowerCtrlStep(PECI_Step_WritePL1);
	PECI_SetFunctionDelay(PECI_functionDelayTime);
}
void PECI_ReadDefaultPL1Fail(void)
{
	u8PECI_Error_Time++;
	PECI_SetFunctionDelay(PECI_functionDelayTime);
}

UINT8 PECI_ReadDefaultPL1(void)
{
	UINT8 result = peci_cmd_fail;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE
		SET_MASK(u8_OOB_ServiceFlag0,peci_getdefault_PL1);
#else
		result = OOB_PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPSU, 0x00, 0x00, 0x05, 0x05);
#endif
	}
	else
	{
		result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPSU, 0x00, 0x00, 0x05, 0x05);
	}

#else
	result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPSU, 0x00, 0x00, 0x05, 0x05);
#endif
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		return result;
	}

#endif

	if (result == peci_cmd_sccuess)
	{
		PECI_ReadDefaultPL1Ok();
	}
	else
	{
		PECI_ReadDefaultPL1Fail();
	}

	return result;
}

// ----------------------------------------------------------------------------
// The function of PECI3.0 Package power limit 1 write
// ----------------------------------------------------------------------------
void PECI_WritePowerLimit1Prepare(void)
{
	UINT16 PL1_Watts;
	UINT8 PL1_PL1T;
	PL1_Watts = u16PECI_PL1Watts;
	//PL1_PL1T = 0x6E << 1;		/* Tau = 28 Sec */
	PL1_PL1T = 0x6F << 1;		/* Tau = 56 Sec */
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
}

void PECI_WritePowerLimit1Ok(void)
{
	u8PECI_Error_Time = 0;
	SetPECIPowerCtrlStep(PECI_Step_ReadPL1);
	PECI_SetFunctionDelay(PECI_functionDelayTime);
}
void PECI_WritePowerLimit1Fail(void)
{
	u8PECI_Error_Time++;
	PECI_SetFunctionDelay(PECI_functionDelayTime);
}

UINT8 PECI_WritePowerLimit1(UINT16 watts)
{
	UINT8 result = peci_cmd_fail;
	PECI_WritePowerLimit1Prepare();
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE
		SET_MASK(u8_OOB_ServiceFlag1,peci_set_PL1);
#else
		result =  OOB_PECI_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL1, 0x00, 0x00, 0x01, 0x0A);
#endif
	}
	else
	{
		result = PECI_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL1, 0x00, 0x00, 0x01, 0x0A);
	}

#else
	result = PECI_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL1, 0x00, 0x00, 0x01, 0x0A);
#endif
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		return result;
	}

#endif

	if (result == peci_cmd_sccuess)
	{
		PECI_WritePowerLimit1Ok();
	}
	else
	{
		PECI_WritePowerLimit1Fail();
	}

	return (result);
}

// ----------------------------------------------------------------------------
// The function of PECI3.0 Package power limit 1 read
// ----------------------------------------------------------------------------
void PECI_ReadPowerLimit1Ok(void)
{
	u16PECI_RDPL1 = (PECI_ReadBuffer[0] + ((PECI_ReadBuffer[1] &= 0x7F) * 256));
	u8PECI_RDPL1_Tau = PECI_ReadBuffer[2] >> 1;
	u8WMI_PL1_R = u16PECI_RDPL1 >> 3;
	u8PECI_Error_Time = 0;
	SetPECIPowerCtrlStep(PECI_Step_Algorithm);
	PECI_SetFunctionDelay(PECI_functionDelayTime);
}
void PECI_ReadPowerLimit1Fail(void)
{
	u8PECI_Error_Time++;
	PECI_SetFunctionDelay(PECI_functionDelayTime);
}

UINT8 PECI_ReadPowerLimit1(void)
{
	UINT8 result = peci_cmd_fail;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE
		SET_MASK(u8_OOB_ServiceFlag1,peci_get_PL1);
#else
		result = OOB_PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPL1, 0x00, 0x00, 0x05, 0x05);
#endif
	}
	else
	{
		result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPL1, 0x00, 0x00, 0x05, 0x05);
	}

#else
	result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPL1, 0x00, 0x00, 0x05, 0x05);
#endif
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		return result;
	}

#endif

	if (result == peci_cmd_sccuess)
	{
		PECI_ReadPowerLimit1Ok();
	}
	else
	{
		PECI_ReadPowerLimit1Fail();
	}

	return (result);
}

// ----------------------------------------------------------------------------
// The function of PECI3.0 Package power limit 2 write
// ----------------------------------------------------------------------------
void PECI_WritePowerLimit2Prepare(void)
{
	UINT16 PL2_SettingWatts;
	PL2_SettingWatts = u16PECI_PL2Watts ;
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
}

void PECI_WritePowerLimit2Ok(void)
{
	u8PECI_Error_Time = 0;
	SetPECIPowerCtrlStep(PECI_Step_ReadPL2);
	PECI_SetFunctionDelay(PECI_functionDelayTime);
}
void PECI_WritePowerLimit2Fail(void)
{
	u8PECI_Error_Time++;
	PECI_SetFunctionDelay(PECI_functionDelayTime);
}

UINT8 PECI_WritePowerLimit2(UINT16 watts)
{
	UINT8 result = peci_cmd_fail;
	PECI_WritePowerLimit2Prepare();
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE
		SET_MASK(u8_OOB_ServiceFlag1,peci_set_PL2);
#else
		result = OOB_PECI_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL2, 0x00, 0x00, 0x01, 0x0A);
#endif
	}
	else
	{
		result = PECI_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL2, 0x00, 0x00, 0x01, 0x0A);
	}

#else
	result = PECI_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL2, 0x00, 0x00, 0x01, 0x0A);
#endif
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		return result;
	}

#endif

	if (result == peci_cmd_sccuess)
	{
		PECI_WritePowerLimit2Ok();
	}
	else
	{
		PECI_WritePowerLimit2Fail();
	}

	return result;
}

// ----------------------------------------------------------------------------
// The function of PECI3.0 Package power limit 2 read
// ----------------------------------------------------------------------------
void PECI_ReadPowerLimit2Ok(void)
{
	u16PECI_RDPL2 = (PECI_ReadBuffer[0] + ((PECI_ReadBuffer[1] &= 0x7F) * 256));
	u8WMI_PL2_R = u16PECI_RDPL2 >> 3;
	u8PECI_Error_Time = 0;

	if (u16PECI_RDPL2 == u16PECI_PL2Watts)
	{
		SetPECIPowerCtrlStep(PECI_Step_Algorithm);
	}
	else
	{
		SetPECIPowerCtrlStep(PECI_Step_WritePL2);
	}

	PECI_SetFunctionDelay(PECI_functionDelayTime);
}
void PECI_ReadPowerLimit2Fail(void)
{
	u8PECI_Error_Time++;
	PECI_SetFunctionDelay(PECI_functionDelayTime);
}

UINT8 PECI_ReadPowerLimit2(void)
{
	UINT8 result = peci_cmd_fail;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE
		SET_MASK(u8_OOB_ServiceFlag1,peci_get_PL2);
#else
		result = OOB_PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPL2, 0x00, 0x00, 0x05, 0x05);
#endif
	}
	else
	{
		result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPL2, 0x00, 0x00, 0x05, 0x05);
	}

#else
	result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPL2, 0x00, 0x00, 0x05, 0x05);
#endif
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		return result;
	}

#endif

	if (result == peci_cmd_sccuess)
	{
		PECI_ReadPowerLimit2Ok();
	}
	else
	{
		PECI_ReadPowerLimit2Fail();
	}

	return result;
}

// ----------------------------------------------------------------------------
// The function of PECI3.0 Package power limit 4 write
// ----------------------------------------------------------------------------
void PECI_WritePowerLimit4Prepare(void)
{
	UINT16 PL4_Watts;
	PL4_Watts = u16PECI_PL4Watts;
	PECI_WriteBuffer[0] = PL4_Watts;
	PECI_WriteBuffer[1] = (PL4_Watts >> 8);
	PECI_WriteBuffer[2] = 0x00;
	PECI_WriteBuffer[3] = 0x00;
	u16PECI_RDPL4 = 0x00;
}

void PECI_WritePowerLimit4Ok(void)
{
	u8PECI_Error_Time = 0;
	SetPECIPowerCtrlStep(PECI_Step_ReadPL4);
	PECI_SetFunctionDelay(PECI_functionDelayTime);
}

void PECI_WritePowerLimit4Fail(void)
{
	u8PECI_Error_Time++;
	PECI_SetFunctionDelay(PECI_functionDelayTime);
}

UINT8 PECI_WritePowerLimit4(UINT16 watts)
{
	UINT8 result = peci_cmd_fail;
	PECI_WritePowerLimit4Prepare();
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE
		SET_MASK(u8_OOB_ServiceFlag0,peci_setPL4);
#else
		result = OOB_PECI_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL4, 0x00, 0x00, 0x01, 0x0A);
#endif
	}
	else
	{
		result = PECI_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL4, 0x00, 0x00, 0x01, 0x0A);
	}

#else
	result = PECI_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL4, 0x00, 0x00, 0x01, 0x0A);
#endif
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		return result;
	}

#endif

	if (result == peci_cmd_sccuess)
	{
		PECI_WritePowerLimit4Ok();
	}
	else
	{
		PECI_WritePowerLimit4Fail();
	}

	return (result);
}

// ----------------------------------------------------------------------------
// The function of PECI3.0 Package power limit 4 read
// ----------------------------------------------------------------------------
void PECI_ReadPowerLimit4Ok(void)
{
	u16PECI_RDPL4 = (UINT16)((UINT16)PECI_ReadBuffer[0] + (UINT16)(PECI_ReadBuffer[1] << 8));
	u8WMI_PL4_R = u16PECI_RDPL4 >> 3;
	u8PECI_Error_Time = 0;

	if (u16PECI_RDPL4 == u16PECI_PL4Watts)
	{
		SetPECIPowerCtrlStep(PECI_Step_Algorithm);
	}
	else
	{
		SetPECIPowerCtrlStep(PECI_Step_WritePL4);
	}

	PECI_SetFunctionDelay(PECI_functionDelayTime);
}
void PECI_ReadPowerLimit4Fail(void)
{
	u8PECI_Error_Time++;
	PECI_SetFunctionDelay(PECI_functionDelayTime);
}

UINT8 PECI_ReadPowerLimit4(void)
{
	UINT8 result = peci_cmd_fail;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE
		SET_MASK(u8_OOB_ServiceFlag0,peci_getPL4);
#else
		result = OOB_PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPL4, 0x00, 0x00, 0x05, 0x05);
#endif
	}
	else
	{
		result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPL4, 0x00, 0x00, 0x05, 0x05);
	}

#else
	result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPL4, 0x00, 0x00, 0x05, 0x05);
#endif
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		return result;
	}

#endif

	if (result == peci_cmd_sccuess)
	{
		PECI_ReadPowerLimit4Ok();
	}
	else
	{
		PECI_ReadPowerLimit4Fail();
	}

	return (result);
}

// ----------------------------------------------------------------------------
// The function of setting PL2 watts
// ----------------------------------------------------------------------------
void PECI_SETPL2Watts(UINT16 watts)
{
	u16PECI_PL2Watts = watts;
	SetPECIPowerCtrlStep(PECI_Step_WritePL2);
}

// ----------------------------------------------------------------------------
// The function of setting PL4 watts
// ----------------------------------------------------------------------------
void PECI_SETPL4Watts(UINT16 watts)
{
	u16PECI_PL4Watts = watts;
	SetPECIPowerCtrlStep(PECI_Step_WritePL4);
}

// ----------------------------------------------------------------------------
// The function of PECI3.0 CPU temperature read
// ----------------------------------------------------------------------------
#if (PECI_RD_CPU_TEMP)
void PECI_ReadCPUTempOK(void)
{
	UINT16 cputemp;
	UINT8 tempoffset;
	cputemp = (PECI_ReadBuffer[1] << 8) + PECI_ReadBuffer[0];	/* MSB+LSB */
	cputemp = (~cputemp) + 1;									/* 2's complement */
	tempoffset = cputemp >> 6;									/* 1/64 degrees centigrade */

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

	SetDebugModeCPUTemperature();
}

void PECI_ReadCPUTempFail(void)
{
	CpuReadFailTask();
	u8CPU_RTL_TEMP = u8THERMISTOR1_TEMP;
	CPUTemperatureAverage(u8CPU_RTL_TEMP);
	SetDebugModeCPUTemperature();
}

void PECI_ReadCPUTemp(void)		// [CHECKED]
{
	UINT8 result = peci_cmd_fail;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE
		SET_MASK(u8_OOB_ServiceFlag0,peci_getcpu_temp);
#else
		result = OOB_PECI_GetTemp(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0x02, 0x01);
#endif
	}
	else
	{
		result = PECI_GetTemp(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0x02, 0x01);
	}

#else
	result = PECI_GetTemp(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0x02, 0x01);
#endif
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		return ;
	}

#endif

	if (result == peci_cmd_sccuess)
	{
		/* Read OK */
		PECI_ReadCPUTempOK();
	}
	else
	{
		/* Read fail */
		PECI_ReadCPUTempFail();
	}
}
#endif

// ----------------------------------------------------------------------------
// The function of PECI3.0 Read the Maximum Allowed Processor Temperature
// ----------------------------------------------------------------------------
void PECI_ReadCPUTJMaxOK(void)
{
	u8CPU_TjMax_Read_Time = 0x00;
	u8CPU_TjMax = PECI_ReadBuffer[2];
}

void PECI_ReadCPUTJMaxFail(void)
{
	if (++u8CPU_TjMax_Read_Time >= PECI_Read_TjmaxTO)
	{
		u8CPU_TjMax_Read_Time = 0x00;
		CheckCPUTjmaxID();
	}
}

void PECI_ReadCPUTJMAX(void)		// [CHECKED]
{
	UINT8 result = peci_cmd_fail;

	if (u16PECI_Task_Time == 0)
	{
#ifdef PECI_OVER_ESPI_SUPPORT

		if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
		{
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE
			SET_MASK(u8_OOB_ServiceFlag0,peci_getcpu_TjMax);
#else
			result = OOB_PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_TTR, 0x00, 0x00, 0x05, 0x05);
#endif
		}
		else
		{
			result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_TTR, 0x00, 0x00, 0x05, 0x05);
		}

#else
		result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_TTR, 0x00, 0x00, 0x05, 0x05);
#endif
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE

		if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
		{
			return ;
		}

#endif

		if (result == peci_cmd_sccuess)
		{
			PECI_ReadCPUTJMaxOK();
		}
		else
		{
			PECI_ReadCPUTJMaxFail();
		}
	}
}

// ----------------------------------------------------------------------------
// The function of PECI3.0 DRAM rank channel temperature read
// ----------------------------------------------------------------------------
void PECI_ReadDRAMTempOK(void)
{
	//DIM0_temp = PECI_ReadBuffer[0];
	//DIM1_temp = PECI_ReadBuffer[1];
}

void PECI_ReadDRAMTempFail(void)
{
}

#if (PECI_RD_DRAM_TEMP)
void PECI_ReadDRAMTemperature(void)		// [CHECKED]
{
	UINT8 result = peci_cmd_fail;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE
		SET_MASK(u8_OOB_ServiceFlag0,peci_getdram_temp);
#else
		result = OOB_PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_DRCTR, 0x00, 0x00, 0x05, 0x05);
#endif
	}
	else
	{
		result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_DRCTR, 0x00, 0x00, 0x05, 0x05);
	}

#else
	result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_DRCTR, 0x00, 0x00, 0x05, 0x05);
#endif
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		return ;
	}

#endif

	if (result == peci_cmd_sccuess)
	{
		PECI_ReadDRAMTempOK();
	}
	else
	{
		PECI_ReadDRAMTempFail();
	}
}
#endif

// ----------------------------------------------------------------------------
// The function of PECI3.0 Package temperature read
// ----------------------------------------------------------------------------
#if (PECI_RD_PKG_TEMP)
void PECI_ReadPkgTempOK(void)
{
	UINT16 pkgtemp;
	UINT8 tempoffset;
	pkgtemp = (PECI_ReadBuffer[1] << 8) + PECI_ReadBuffer[0];	/* MSB+LSB */
	pkgtemp = (~pkgtemp) + 1;									/* 2's complement */
	tempoffset = pkgtemp >> 6;									/* 1/64 degrees centigrade */

	if (tempoffset <= u8CPU_TjMax)		/* PECI thermal reading temperature readings are */
	{
		/* not reliable at temperatures above Tjmax */
		//Pkg_temp = u8CPU_TjMax-tempoffset; // Save temperature
	}
}

void PECI_ReadPkgTempFail(void)
{
	u8PECI_Error_Time++;
	PECI_SetFunctionDelay(PECI_functionDelayTime);
}

void PECI_ReadPkgTemperature(void)
{
	UINT16 pkgtemp;
	UINT8 tempoffset;
	UINT8 result = peci_cmd_fail;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE
		SET_MASK(u8_OOB_ServiceFlag1,peci_getPkg_temp);
#else
		result = OOB_PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PTR, 0xFF, 0x00, 0x05, 0x05);
#endif
	}
	else
	{
		result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PTR, 0xFF, 0x00, 0x05, 0x05);
	}

#else
	result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PTR, 0xFF, 0x00, 0x05, 0x05);
#endif
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		return ;
	}

#endif

	if (result == peci_cmd_sccuess)
	{
		PECI_ReadPkgTempOK();
	}
	else
	{
		PECI_ReadPkgTempFail();
	}
}
#endif

#if (PECI_PKG_POWER_SUPPORT)
void PECI_ReadAccumulatedEnergyStatusOk(void)
{
	UINT16 Temp_H, Temp_L;
	UINT32 LTemp;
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
			LTemp = (~u16BAT1_Rate) + 1;	// 2's complement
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

void PECI_ReadAccumulatedEnergyStatusFail(void)
{
	//ECPECI_RamDebug(0xDD);
	u16Other_Watt = 0;	// reset Other watt if can NOT read CPU package power!!
}

UINT8 PECI_ReadAccumulatedEnergyStatus(void)		// [CHECKED] NEED TO CHECK DATA
{
	UINT8 result = peci_cmd_fail;
	u8CPU_Watt_Div++;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE
		SET_MASK(u8_OOB_ServiceFlag0,peci_getEnergyState);
#else
		result = OOB_PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_AESR, 0xFF, 0x00, 0x05, 0x05);
#endif
	}
	else
	{
		result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_AESR, 0xFF, 0x00, 0x05, 0x05);
	}

#else
	result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_AESR, 0xFF, 0x00, 0x05, 0x05);
#endif
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE

	if (IS_MASK_SET(u8OOB_PECI_Flag, peci_from_oob_enable))
	{
		return result;
	}

#endif

	if (result==peci_cmd_sccuess)
	{
		PECI_ReadAccumulatedEnergyStatusOk();
	}
	else
	{
		PECI_ReadAccumulatedEnergyStatusFail();
	}

	return result;
}
#endif	/* (PECI_PKG_POWER_SUPPORT) */

#if 0
// ----------------------------------------------------------------------------
// The example of PECI3.0 read MSR address 0x0400
// ----------------------------------------------------------------------------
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

// ----------------------------------------------------------------------------
// Get current platform total power
// ----------------------------------------------------------------------------
void PECI_CheckCurrentPlatformPower(void)
{
}

// ----------------------------------------------------------------------------
// The Algorithm of AC turbo control
// ----------------------------------------------------------------------------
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

#if (AC_TURBO_ALGORITHM)
/*
 * PECI power limit 2 control function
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
		result = PECI_ReadPowerUnit();
		break;

	case PECI_Step_DefaultPL1:		/* 0x08 */
		result = PECI_ReadDefaultPL1();
		break;

	case PECI_Step_ReadPL1:			/* 0x03 */
		result = PECI_ReadPowerLimit1();
		break;

	case PECI_Step_ReadPL2:			/* 0x06 */
		result = PECI_ReadPowerLimit2();
		break;

	case PECI_Step_WritePL1:		/* 0x04s */
		result = PECI_WritePowerLimit1(u16PECI_PL1Watts);
		break;

	case PECI_Step_WritePL2:		/* 0x07 */
		result = PECI_WritePowerLimit2(u16PECI_PL2Watts);
		break;

	case PECI_Step_WritePL4:		/* 0x0A */
		result = PECI_WritePowerLimit4(u16PECI_PL4Watts);
		break;

	case PECI_Step_ReadPL4:			/* 0x09 */
		result = PECI_ReadPowerLimit4();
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

// ----------------------------------------------------------------------------
// CPU Power control via PECI
// ----------------------------------------------------------------------------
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

// ----------------------------------------------------------------------------
// Set PECI power control step
// ----------------------------------------------------------------------------
void SetPECIPowerCtrlStep(UINT8 step)
{
	u8PECI_Power_Step = step;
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
#elif (PROJECT_PLATFORM == G3TC_RPL_HXR)
const UINT8 DPL1_45WCPU_AC_TABLE[] =
{
	90,  55,  45,  35,  25,  20,
};
const UINT8 DPL2_45WCPU_AC_TABLE[] =
{
	130, 130,  56,  45,  35,  30,
};
const UINT8 DPL4_45WCPU_AC_TABLE[] =
{
	200, 200,  90,  70,  55,  47,
};
#else // (PROJECT_PLATFORM == G3TE_RPL_HXR_GN22_BD1)
const UINT8 DPL1_45WCPU_AC_TABLE[] =
{
	90,  55,  45,  35,  25,  20,
};
const UINT8 DPL2_45WCPU_AC_TABLE[] =
{
	130, 130,  56,  45,  35,  30,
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

const UINT8 DPL1_45WCPU_AC_LIGHT_PD_60W_TABLE[] =
{
	25,  25,  25,  25,  15,  10,
};
const UINT8 DPL2_45WCPU_AC_LIGHT_PD_60W_TABLE[] =
{
	30,  30,  30,  30,  23,  15,
};
const UINT8 DPL4_45WCPU_AC_LIGHT_PD_60W_TABLE[] =
{
	45,  45,  45,  45,  35,  25,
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

void TDP_DefaultSetting(void)
{
#if 1
	BYTE Index;

	//if (IS_MASK_CLEAR(POWER_FLAG1, adapter_in))
	if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in) || (u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
	{
		/* DC mode or AC source is a small adapter */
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
		/* AC mode */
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

void SetCPUPLxSetting(void)
{
	UINT8 Index;

	if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in) || (u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
	{
		/* DC mode or AC source is a small adapter */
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
	else
	{
		/* AC mode */
		if (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PortEnable)
				&& (IS_MASK_SET(asPDDataS[PD_Port1].Status3, Pd_PortEnable)
					|| IS_MASK_SET(asPDDataS[PD_Port2].Status3, Pd_PortEnable))
				&& (u16PD_SysWatt == (65*2)))
		{
			PowerLimit1TDP = (DPL1_45WCPU_AC_LIGHT_PD_60W_TABLE[u8DPLX_MIN] * 8);
			PowerLimit2Max = (DPL2_45WCPU_AC_LIGHT_PD_60W_TABLE[u8DPLX_MIN] * 8);
			PowerLimit4Max = (DPL4_45WCPU_AC_LIGHT_PD_60W_TABLE[u8DPLX_MIN] * 8);
		}
		else if (IS_MASK_SET(u8SYSTEM_FLAG1, uma_only_mode)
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

//Compare PL1,PL2,PL4 which watts is lowest
void SetPL1PL2PL4_Buffer(void)
{
#if (HP_GAMING_MODEL)

	if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in) || (u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
	{
		/* DC mode or AC source is a small adapter */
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
	else
	{
		/* AC mode */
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

#if ((PLATFORM_ID == INTEL_PLATFORM) && HP_GAMING_MODEL)
void GPUTemp_DPL1_Setting(void)
{
	if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in) || (u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
	{
		/* DC mode or AC source is a small adapter */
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
	else
	{
		/* AC mode */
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
}
#endif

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

// ----------------------------------------------------------------------------
// To decrease peci function delay time
// ----------------------------------------------------------------------------
#if (DYNAMIC_PL1_SUPPORT)	// NEED TO CHECK 0617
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
// ----------------------------------------------------------------------------
//
// ----------------------------------------------------------------------------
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

	if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in) || (u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
	{
		/* DC mode or AC source is a small adapter */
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
				break;
			}
		}
	}
	else
	{
		switch (u8Board_Id)
		{
		default:
			if (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PortEnable)
					&& (IS_MASK_SET(asPDDataS[PD_Port1].Status3, Pd_PortEnable)
						|| IS_MASK_SET(asPDDataS[PD_Port2].Status3, Pd_PortEnable))
					&& (u16PD_SysWatt == (65*2)))
			{
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_45WCPU_AC_LIGHT_PD_60W_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_45WCPU_AC_LIGHT_PD_60W_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_45WCPU_AC_LIGHT_PD_60W_TABLE[u8DPLX] * 8);
			}
			else if (IS_MASK_SET(u8SYSTEM_FLAG1, uma_only_mode)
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

#ifdef PECI_OVER_ESPI_SUPPORT
#ifdef PECI_OVER_ESPI_INTERRUPT_MODE

BYTE PECI_Center_CheckHostFree(void)
{
	BYTE result;

	if (IS_MASK_CLEAR(ESUCTRL0,Upstream_Busy))	// not busy
	{
		result = TRUE;
	}
	else
	{
		result = FALSE;
	}

	return result;
}

void set_oob_GetTemp(UINT8 addr, UINT8 Domain, UINT8 ReadLen, UINT8 WriteLen)
{
	u8_OOB_center_peci_protocol = peci_protocol_get_temp;
	//ESOCTRL0 = PUT_OOB_Status;
	ESUCTRL0 = Upstream_EN|Upstream_Channe_Disable|Upstream_Done;	 /* set upstream enable */
	ESUCTRL1 = OOB_Message; 		/* cycle type */
	ESUCTRL2 = OOB_MESSAGE_TAG+0;	/* tag + length[11:8] */
	ESUCTRL3 = 0x08;				/* UPSTREAM_DATA[0] ~ N */
	UPSTREAM_DATA[0] = 0x20;		/* Dest Slave Addr */
	UPSTREAM_DATA[1] = 0x01;		/* Command Code = 01h (PECI Command) */
	UPSTREAM_DATA[2] = 0x05;		/* Byte Count = N */
	UPSTREAM_DATA[3] = 0x0F;
	UPSTREAM_DATA[4] = addr;		/* PECI Target Address : PECI_CPU_ADDR */
	UPSTREAM_DATA[5] = WriteLen;	/* Write Length */
	UPSTREAM_DATA[6] = ReadLen;		/* Read Length */
	UPSTREAM_DATA[7] = 0x01;		/* BYTE10:1 st  Data (Command) */
}


/*
 * Read PCI package value from eSPI OOB channel
 */
void set_oob_RdPkgConfig(UINT8 addr,
						 UINT8 Domain, UINT8 Retry, UINT8 Index, UINT8 LSB,
						 UINT8 MSB, UINT8 ReadLen, UINT8 WriteLen)
{
	u8_OOB_center_peci_protocol = peci_protocol_read_pkg;
	//ESOCTRL0 = PUT_OOB_Status;
	ESUCTRL0 = Upstream_EN|Upstream_Channe_Disable|Upstream_Done;    /* set upstream enable */
	ESUCTRL1 = OOB_Message;     	/* eSPI Cycle Type */
	ESUCTRL2 = OOB_MESSAGE_TAG+0;   /* Tag[3:0]+Length[11:8], */
	ESUCTRL3 = 3+4+WriteLen;		/* UPSTREAM_DATA[0] ~ N */
	UPSTREAM_DATA[0] = 0x20;    	/* PCH */
	UPSTREAM_DATA[1] = 0x01;    	/* PECI Command */
	UPSTREAM_DATA[2] = 4+WriteLen;	/*  UPSTREAM_DATA[3] ~ N */
	UPSTREAM_DATA[3] = 0x0F;    	/* eSPI Slave 0/EC */
	UPSTREAM_DATA[4] = addr;    	/* PECI Target Address */
	UPSTREAM_DATA[5] = WriteLen;
	UPSTREAM_DATA[6] = ReadLen;

	if (Domain < 2)
	{
		UPSTREAM_DATA[7] = PECI_CMD_RdPkgConfig + Domain;
	}
	else
	{
		UPSTREAM_DATA[7] = PECI_CMD_RdPkgConfig;
	}

	if (Retry < 2)
	{
		UPSTREAM_DATA[8] = (PECI_HostID << 1) + Retry;
	}
	else
	{
		UPSTREAM_DATA[8] = (PECI_HostID << 1);
	}

	UPSTREAM_DATA[9] = Index;
	UPSTREAM_DATA[10] = LSB;
	UPSTREAM_DATA[11] = MSB;
}

void set_oob_WrPkgConfig(UINT8 addr, UINT8 *WriteData,
						 UINT8 Domain, UINT8 Retry, UINT8 Index, UINT8 LSB,
						 UINT8 MSB, UINT8 ReadLen, UINT8 WriteLen)
{
	u8_OOB_center_peci_protocol = peci_protocol_write_pkg;
	//ESOCTRL0 = PUT_OOB_Status;
	ESUCTRL0 = Upstream_EN|Upstream_Channe_Disable|Upstream_Done;    /* set upstream enable */
	ESUCTRL1 = OOB_Message;     					/* eSPI Cycle Type */
	ESUCTRL2 = OOB_MESSAGE_TAG+0;           		/* Tag[3:0]+Length[11:8], */
	ESUCTRL3 = 3+ (4 + 5 + (WriteLen-5)-1);			/* Length[7:0]=N+3. minus AWFCS */
	UPSTREAM_DATA[0] = 0x20;    					/* PCH */
	UPSTREAM_DATA[1] = 0x01;    					/* PECI Command */
	UPSTREAM_DATA[2] = (4 + 5 + (WriteLen-5)-1); 	/* Byte Count N, minus AWFCS */
	UPSTREAM_DATA[3] = 0x0F;    					/* eSPI Slave 0/EC */
	UPSTREAM_DATA[4] = addr;    					/* PECI Target Address */
	UPSTREAM_DATA[5] = WriteLen;					/*  don't minus AWFCS */
	UPSTREAM_DATA[6] = ReadLen;

	if (Domain < 2)
	{
		UPSTREAM_DATA[7] = PECI_CMD_WrPkgConfig + Domain;
	}
	else
	{
		UPSTREAM_DATA[7] = PECI_CMD_WrPkgConfig;
	}

	if (Retry < 2)
	{
		UPSTREAM_DATA[8] = (PECI_HostID << 1) + Retry;
	}
	else
	{
		UPSTREAM_DATA[8] = (PECI_HostID << 1);
	}

	UPSTREAM_DATA[9] = Index;
	UPSTREAM_DATA[10] = LSB;
	UPSTREAM_DATA[11] = MSB;
	ITempB02 = 12;

	for (ITempB01 = 0; ITempB01 < (WriteLen - 6); ITempB01++)
	{
		UPSTREAM_DATA[ITempB02] = *WriteData;
		WriteData++;
		ITempB02++;
	}
}

void PECI_RdCPUTempPrepare(void)
{
	set_oob_GetTemp(PECI_CPU_ADDR, PECI_Domain_0, 0x02, 0x01);
}

void PECI_RdCPUTJMaxPrepare(void)
{
	set_oob_RdPkgConfig(PECI_CPU_ADDR, PECI_Domain_0, 0, PECI_Index_TTR, 0x00, 0x00, 0x05, 0x05);
}

void PECI_RdDRAMTempPrepare(void)
{
	set_oob_RdPkgConfig(PECI_CPU_ADDR,  PECI_Domain_0, 0, PECI_Index_DRCTR, 0x00, 0x00, 0x05, 0x05);
}

void PECI_RdPwrUnitPrepare(void)
{
	set_oob_RdPkgConfig(PECI_CPU_ADDR,  PECI_Domain_0, 0, PECI_Index_PPSH, 0x00, 0x00, 0x05, 0x05);
}

void PECI_WrPL4Prepare(void)
{
	set_oob_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL4, 0x00, 0x00, 0x01, 0x0A);
}

void PECI_RdPL4Prepare(void)
{
	set_oob_RdPkgConfig(PECI_CPU_ADDR, PECI_Domain_0, 0, PECI_Index_PPL4, 0x00, 0x00, 0x05, 0x05);
}

void PECI_RdAccumulatedEnergyStatusPrepare(void)
{
	set_oob_RdPkgConfig(PECI_CPU_ADDR, PECI_Domain_0, 0, PECI_Index_AESR, 0xFF, 0x00, 0x05, 0x05);
}
void PECI_RdDefaultPL1Prepare(void)
{
	set_oob_RdPkgConfig(PECI_CPU_ADDR, PECI_Domain_0, 0, PECI_Index_PPSU, 0x00, 0x00, 0x05, 0x05);
}

void PECI_RdPL1Prepare(void)
{
	set_oob_RdPkgConfig(PECI_CPU_ADDR, PECI_Domain_0, 0, PECI_Index_PPL1, 0x00, 0x00, 0x05, 0x05);
}
void PECI_RdPL2Prepare(void)
{
	set_oob_RdPkgConfig(PECI_CPU_ADDR, PECI_Domain_0, 0, PECI_Index_PPL2, 0x00, 0x00, 0x05, 0x05);
}
void PECI_WrPL1Prepare(void)
{
	set_oob_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL1, 0x00, 0x00, 0x01, 0x0A);
}

void PECI_WrPL2Prepare(void)
{
	set_oob_WrPkgConfig(PECI_CPU_ADDR, PECI_WriteBuffer, PECI_Domain_0, 0, PECI_Index_PPL2, 0x00, 0x00, 0x01, 0x0A);
}
void PECI_ReadPkgTempPrepare(void)
{
	set_oob_RdPkgConfig(PECI_CPU_ADDR, PECI_Domain_0, 0, PECI_Index_PTR, 0xFF, 0x00, 0x05, 0x05);
}

const PECI_CMD_TABLE PECI_TABLE[] =
{
	{ peci_getcpu_temp	 	,&u8_OOB_ServiceFlag0, PECI_RdCPUTempPrepare					,	PECI_ReadCPUTempOK					,PECI_ReadCPUTempFail				},
	{ peci_getcpu_TjMax	 	,&u8_OOB_ServiceFlag0, PECI_RdCPUTJMaxPrepare					,	PECI_ReadCPUTJMaxOK					,PECI_ReadCPUTJMaxFail				},
	{ peci_getdram_temp	 	,&u8_OOB_ServiceFlag0, PECI_RdDRAMTempPrepare					,	PECI_ReadDRAMTempOK					,PECI_ReadDRAMTempFail				},
	{ peci_getpwr_unit	 	,&u8_OOB_ServiceFlag0, PECI_RdPwrUnitPrepare					,	PECI_ReadPwrUnitOk					,PECI_ReadPwrUnitFail				},
	{ peci_setPL4			,&u8_OOB_ServiceFlag0, PECI_WrPL4Prepare						,	PECI_WritePowerLimit4Ok				,PECI_WritePowerLimit4Fail			},
	{ peci_getPL4			,&u8_OOB_ServiceFlag0, PECI_RdPL4Prepare						,	PECI_ReadPowerLimit4Ok				,PECI_ReadPowerLimit4Fail			},
	{ peci_getEnergyState	,&u8_OOB_ServiceFlag0, PECI_RdAccumulatedEnergyStatusPrepare	,	PECI_ReadAccumulatedEnergyStatusOk	,PECI_ReadAccumulatedEnergyStatusFail},
	{ peci_getdefault_PL1	,&u8_OOB_ServiceFlag0, PECI_RdDefaultPL1Prepare					,	PECI_ReadDefaultPL1Ok				,PECI_ReadDefaultPL1Fail			},

	{ peci_get_PL1			,&u8_OOB_ServiceFlag1, PECI_RdPL1Prepare						,	PECI_ReadPowerLimit1Ok				,PECI_ReadPowerLimit1Fail			},
	{ peci_get_PL2			,&u8_OOB_ServiceFlag1, PECI_RdPL2Prepare						,	PECI_ReadPowerLimit2Ok				,PECI_ReadPowerLimit2Fail			},
	{ peci_set_PL1			,&u8_OOB_ServiceFlag1, PECI_WrPL1Prepare						,	PECI_WritePowerLimit1Ok				,PECI_WritePowerLimit1Fail			},
	{ peci_set_PL2			,&u8_OOB_ServiceFlag1, PECI_WrPL2Prepare						,	PECI_WritePowerLimit2Ok				,PECI_WritePowerLimit2Fail			},
#if (PECI_RD_PKG_TEMP)
	{ peci_getPkg_temp	 	,&u8_OOB_ServiceFlag1, PECI_ReadPkgTempPrepare					,	PECI_ReadPkgTempOK					,PECI_ReadPkgTempFail				},
#endif

};

//enum peci_protocol_type
//{
//	peci_protocol_get_temp = 0,
//	peci_protocol_write_pkg,
//	peci_protocol_read_pkg,
//
//};

//typedef struct _PECI_CENTER_CONTROL
//{
//	UINT8           index;
//	UINT8           timeout;
//	UINT8           inusing;
//	UINT8           tablesize;
//	UINT8           protocol;
//} PECI_CENTER_CONTROL;
//
//PECI_CENTER_CONTROL peci_ctrl_status;

//----------------------------------------------------------------------------
// SMBus service center
//----------------------------------------------------------------------------
void peci_center(void)
{
	UINT8 tempindex,i;
	UINT8 CNT;
	tempindex = peci_ctrl_status.index;
	CNT = 0;

	if (SystemNotS0)
	{
		return;
	}

	if (IS_MASK_CLEAR(VWIDX3, F_IDX3_PLTRST))
	{
		return;
	}

	if (u8_OOB_center_wait)
	{
		u8_OOB_center_wait--;
		return;
	}
	
	if (peci_ctrl_status.inusing!=0x00)
	{
		(peci_ctrl_status.timeout)++;

		if (peci_ctrl_status.timeout > 50)
		{
			//reset bus.
			//clear status
			u8_OOB_center_fail++;
			u8_OOB_center_fail_index = tempindex;
			CLEAR_MASK(*PECI_TABLE[tempindex].ConditionVar, PECI_TABLE[tempindex].Conditionflag);
			PECI_TABLE[tempindex].errorfunc();
			//u16_service_peci_err_index = u16Debug_Ram_Index;
			//DisableAllInterrupt();
			ExRamDebug2(0x11);
			ExRamDebug2(0x22);

			for (i=0; i<30; i++)
			{
				ExRamDebug2(UPSTREAM_DATA[i]);
			}

			//EnableAllInterrupt();
			peci_ctrl_status.inusing = 0x00;
			peci_ctrl_status.timeout = 0x00;
			tempindex++;

			if (tempindex >= peci_ctrl_status.tablesize)
			{
				tempindex=0x00;
			}

			peci_ctrl_status.index = tempindex;
		}
	}
	else
	{
		peci_ctrl_status.timeout = 0x00; /* Clear time-out flag. */
		tempindex = peci_ctrl_status.index;

		if (IS_MASK_SET(*PECI_TABLE[tempindex].ConditionVar,PECI_TABLE[tempindex].Conditionflag))
		{
			// avoid erpmc interrupt trigger and packet buffer abnormal over write
			DisableAllInterrupt();

			if (IS_MASK_SET(ESUCTRL0,Upstream_Busy))
			{
				EnableAllInterrupt();
				return ;
			}

			PECI_TABLE[tempindex].Preparefunc();

			if (PECI_Center_CheckHostFree())
			{
				if (IS_MASK_SET(ESOCTRL0,PUT_OOB_STATUS))
				{
					EnableAllInterrupt();
					return ;
				}

				while (IS_MASK_CLEAR(GPDMRM, ESPI_CS_PIN)&&(++CNT));	// 140 us.

				if (IS_MASK_CLEAR(ESPI_STATUS0,OOB_FREE))
				{
					EnableAllInterrupt();
					return;
				}

				ESUCTRL0 |= Upstream_EN;		/* set upstream enable */
				ESUCTRL0 |= Upstream_GO;		/* set upstream go */
				peci_ctrl_status.protocol = u8_OOB_center_peci_protocol;
				peci_ctrl_status.inusing = 0x01;
				EnableAllInterrupt();
				return ;
			}

			EnableAllInterrupt();
			return ;
		}
		else
		{
			tempindex++;

			if (tempindex >= peci_ctrl_status.tablesize)
			{
				tempindex=0x00;
			}

			peci_ctrl_status.index = tempindex;
		}
	}
}
void service_peci(void)
{
	BYTE i,offset;
	UINT8 tempindex;
	tempindex = peci_ctrl_status.index;

	if (eSPI_PUT_OOB_Cycle_IN)
	{
		peci_ctrl_status.timeout = 0;
		eSPI_PUT_OOB_Cycle_IN = 0;

		if (peci_ctrl_status.inusing == 1)
		{
			if (peci_ctrl_status.protocol == peci_protocol_read_pkg)
			{
				PECI_CompleteCode = eSPI_OOB_Data_1[5];
				offset = 6;
			}
			else
			{
				PECI_CompleteCode = eSPI_OOB_Data_1[4];
				offset = 5;
			}

			if (eSPI_PUT_OOB_Length_1 >= 5)
			{
				for (i=0; i<eSPI_PUT_OOB_Length_1-5; i++)
				{
					PECI_ReadBuffer[i] =  eSPI_OOB_Data_1[i+offset];
				}
			}

			CLEAR_MASK(*PECI_TABLE[tempindex].ConditionVar, PECI_TABLE[tempindex].Conditionflag);

			if (IS_MASK_SET(PECI_CompleteCode,BIT7))
			{
				//u16_service_peci_err_index = u16Debug_Ram_Index;
				ExRamDebug2(0x33);
				ExRamDebug2(0x44);

				for (i=0; i<30; i++)
				{
					ExRamDebug2(UPSTREAM_DATA[i]);
				}

				u8_OOB_service_fail++;
				u8_OOB_service_fail_index = tempindex;
				u8OOB_PECICompletionCodeFail++;
				PECI_TABLE[tempindex].errorfunc();
			}
			else
			{
				u8_OOB_service_ok++;
				u8_OOB_service_ok_index = tempindex;
				PECI_TABLE[tempindex].hookfunc();
			}

			peci_ctrl_status.inusing = 0;
			tempindex++;

			if (tempindex >= peci_ctrl_status.tablesize)
			{
				tempindex=0x00;
			}

			peci_ctrl_status.index = tempindex;
		}
	}
}
void peci_center_init(void)
{
	u8_OOB_center_peci_protocol = peci_protocol_none;
	memset(&peci_ctrl_status,0,sizeof(PECI_CENTER_CONTROL)/sizeof(BYTE));
	peci_ctrl_status.tablesize = sizeof(PECI_TABLE)/sizeof(PECI_CMD_TABLE);
}
void peci_service_clear(void)
{
	u8_OOB_center_wait = 20;
	u8_OOB_ServiceFlag0 = 0;
	u8_OOB_ServiceFlag1 = 0;
	u8_OOB_ServiceFlag2 = 0;
	u8_OOB_ServiceFlag3 = 0;
}
#endif
#endif

// ****************************************************************************
// PECI Stress Tool
// ****************************************************************************
// ----------------------------------------------------------------------------
// Process PECP stress tool command
// ----------------------------------------------------------------------------
#ifdef PM3_SUPPORT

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

// ----------------------------------------------------------------------------
// Issue PECI command
// ----------------------------------------------------------------------------
void PECI_PSTIssueCmd(void)
{
	u32PECI_Error_Count = 0;
	u8PSB_Timer = 0;
	u8PSB_Rep_Interval_Time = 0;
	SET_MASK(u8PSB_Cmd_Status, SrvPECIStress);
	u32PSB_Repeat_Cycle = (*((UINT32 *)PECI_Stress_Buf));
}

// ----------------------------------------------------------------------------
// End PECI command
// ----------------------------------------------------------------------------
void PECI_PSTEndCmd(void)
{
	PECI_ClearPSTVariables();
}

// ----------------------------------------------------------------------------
// Write PECI stress tool buffer command
// ----------------------------------------------------------------------------
void PECI_PSTWriteBuffer(void)
{
	PECI_Stress_Buf[BufferLength-PM3DataCount] = PM3Data;
}

// ----------------------------------------------------------------------------
// Read PECI stress tool buffer command
// ----------------------------------------------------------------------------
void PECI_PSTReadBuffer(void)
{
	u8PSB_RDBuf_Index = BufferLength;
}

// ----------------------------------------------------------------------------
// Send buffer data to PECI stress tool (5ms time base)
// ----------------------------------------------------------------------------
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

// ----------------------------------------------------------------------------
// Read PECI error count command
// ----------------------------------------------------------------------------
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

// ----------------------------------------------------------------------------
// Read PECI status command
// ----------------------------------------------------------------------------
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
// ----------------------------------------------------------------------------
// Clear PECI stress tool variables
// ----------------------------------------------------------------------------
void PECI_ClearPSTVariables(void)
{
	u8PSB_Timer = 0;
	u8PSB_Cmd_Status = 0;
	u8PSB_Rep_Interval_Time = 0;
	u32PSB_Repeat_Cycle = 0;
	u8PSB_RDBuf_Index = 0;
}

// ----------------------------------------------------------------------------
// To set delay time of peci functions
// ----------------------------------------------------------------------------
void PECI_SetFunctionDelay(UINT16 time)   // Time base is 1ms
{
	u16PECI_Task_Time = time;
}
#endif	/* (PECI_SUPPORT) */

