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

void UartMsg_Prochot(UINT8 Value)
{
#ifdef UART_DEBUG
	UINT8 val = 0;

	if (Value)
	{
		val = 1;
	}

	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_Power))
	{
		my_print2(0,"PROHOT (%d) \n\r ",(unsigned int)val);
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
		SET_MASK(u8OOB_PECI_Flag,peci_from_oob_enable);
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
	PECI_Crc8 ^=sourceUINT8;
	u8_crc_data = PECI_Crc8;

	if (IS_MASK_CLEAR(u8_crc_data, BIT7))
	{
		u8_crc_data = u8_crc_data<<1;
		PECI_Crc8 ^= u8_crc_data;
	}
	else
	{
		u8_crc_data = u8_crc_data<<1;
		PECI_Crc8 ^= 0x09;
		PECI_Crc8 ^= u8_crc_data;
	}

	if (IS_MASK_CLEAR(u8_crc_data, BIT7))
	{
		u8_crc_data = u8_crc_data<<1;
		PECI_Crc8 ^= u8_crc_data;
	}
	else
	{
		u8_crc_data = u8_crc_data<<1;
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
	UINT8 u8_peci_err,u8_peci_sts,u8_peci_res;
	u8_peci_err = 0x04;           // Pre-set error
	PECI_InitTimeOutTimer();

	while (Check_ETimer_T_Overflow()==ExTimerNoOverflow)
	{
		u8_peci_sts = HOSTAR;

		if (u8_peci_sts!=0x00)
		{
			if (IS_MASK_SET(u8_peci_sts, EXTERR+BUSERR))
			{
				SET_MASK(RSTC4,BIT4);   // Reset PECI interface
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

	if (u8_peci_err!=0x00)
	{
		u8_peci_res=0x00;    // error
	}
	else
	{
		u8_peci_res=0x01;    // finish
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

	if (Domain<2)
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
			*ReadData=HORDDR;
			*(++ReadData)=HORDDR;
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

	if (Domain<2)
	{
		HOCMDR = PECI_CMD_RdPkgConfig+Domain;
	}
	else
	{
		HOCMDR = PECI_CMD_RdPkgConfig;
	}

	if (Retry<2)
	{
		HOWRDR = (PECI_HostID<<1)+Retry;
	}
	else
	{
		HOWRDR = (PECI_HostID<<1);
	}

	HOWRDR = Index;
	HOWRDR = LSB;
	HOWRDR = MSB;

	if (PECI_CheckHostBusy())
	{
		PECI_HostControl(START);

		if (PECI_CheckHostFinish())
		{
			if (HORDLR!=0x00)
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

	if (Domain<2)
	{
		HOCMDR = PECI_CMD_WrPkgConfig+Domain;
		PECI_CalcCRC8(PECI_CMD_WrPkgConfig+Domain);
	}
	else
	{
		HOCMDR = PECI_CMD_WrPkgConfig;
		PECI_CalcCRC8(PECI_CMD_WrPkgConfig);
	}

	if (Retry<2)
	{
		HOWRDR = (PECI_HostID<<1)+Retry;
		PECI_CalcCRC8((PECI_HostID<<1)+Retry);
	}
	else
	{
		HOWRDR = (PECI_HostID<<1);
		PECI_CalcCRC8(PECI_HostID<<1);
	}

	HOWRDR = Index;
	PECI_CalcCRC8(Index);
	HOWRDR = LSB;
	PECI_CalcCRC8(LSB);
	HOWRDR = MSB;
	PECI_CalcCRC8(MSB);

	for (u8_peci_count=0x00; u8_peci_count<(WriteLen-6); u8_peci_count++)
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
	PowerLimit1TDP=0;
	PowerLimit2Max=0;
	PowerLimit4Max=0;
	u16PECI_PL1Watts=0;
	u16PECI_PL2Watts=0;
	u16PECI_PL4Watts=0;
	PowerLimit1Tau=0;
	u8PECI_Cal_EnergyTime = 0;
	u16PECI_RDPL1=0;
	u8PECI_RDPL1_Tau=0;
	u16PECI_RDPL2=0;
	u16PECI_Read_PL4=0;
	u8PECI_Error_Time = 0;
	u16Dynamic_Watts = 0;
}

// ----------------------------------------------------------------------------
// The function of PECI3.0 Package power SKU unit read
// Output:
//          0 : Fail
//          1 : OK
// ----------------------------------------------------------------------------
UINT8 PECI_ReadPowerUnit(void)
{
	UINT8 result = 0;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag,peci_from_oob_enable))
	{
		result =  OOB_PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer,PECI_Domain_0,0, PECI_Index_PPSH, 0, 0, 5, 5);
	}
	else
	{
		result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPSH, 0x00, 0x00, 0x05, 0x05);
	}

#else
	result = PECI_RdPkgConfig(PECI_CPU_ADDR, PECI_ReadBuffer, PECI_Domain_0, 0, PECI_Index_PPSH, 0x00, 0x00, 0x05, 0x05);

	if (result)
	{
		u8PECI_PowerUnit = (PECI_ReadBuffer[0]&0x0F);      // bit 0 ~ bit3
		u8PECI_EnergyUnit = (PECI_ReadBuffer[1]&0x1F);     // bit 8 ~ bit12
		u8PECI_TimeUnit = (PECI_ReadBuffer[2]&0x0F);       // bit 16 ~ bit19
	}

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

// ----------------------------------------------------------------------------
// The function of PECI3.0 Package power limit 1 write
// Output:
//          0 : Fail
//          1 : OK
// ----------------------------------------------------------------------------
UINT8 PECI_WritePowerLimit1(UINT16 watts)
{
	UINT8 result;
	//UINT16 UnitofPower;
	UINT16 PL1_Watts;
	UINT8 PL1_PL1T;
	PL1_Watts = watts;
	PL1_PL1T = 0x6E<<1;			// Tau = 28 Sec
	//PL1_PL1T = 0x6F<<1;		// Tau = 56 Sec
	PECI_WriteBuffer[0]=(PL1_Watts);
	PECI_WriteBuffer[1]=(PL1_Watts)>>8;   // Set power limit 1 TDP value
#if (PECIPL1_Enable)
	PECI_WriteBuffer[1]|=0x80;               // Enables power limit 1
#else
	PECI_WriteBuffer[1]&=0x7F;               // Disables power limit 1
#endif
	PECI_WriteBuffer[2]=PL1_PL1T;            // bit17 ~ bit23 Power_Limit_1_Time (Control Time Window)
	PECI_WriteBuffer[3]=0x00;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag,peci_from_oob_enable))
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


// ----------------------------------------------------------------------------
// The function of PECI3.0 Package power limit 1 read
// Output:
//          0 : Fail
//          1 : OK
// ----------------------------------------------------------------------------
UINT8 PECI_ReadPowerLimit1(void)
{
	UINT8 result = FALSE;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag,peci_from_oob_enable))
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
		u8PECI_RDPL1_Tau = PECI_ReadBuffer[2]>>1;
		result = 0x01;
	}
	else
	{
		result = 0x00;
	}

	return (result);
}

// ----------------------------------------------------------------------------
// The function of battery mode turbo control
// ----------------------------------------------------------------------------
void PECI_ACToDCModeTurboCtrl(void)
{
	PECI_SETPL2Watts(PowerLimit1TDP);
}

// ----------------------------------------------------------------------------
// The function of setting PL2 watts
// ----------------------------------------------------------------------------
void PECI_SETPL2Watts(UINT16 watts)
{
	//--------------------------------------------
	// if use Prochot GPIO to reduce performance!!
	//--------------------------------------------
	SET_MASK(u8CPU_Prochot_Cause,PL2_Write);
	//--------------------------------------------
	// if use Prochot Duty to reduce performance!!
	//--------------------------------------------
	//CPU_PROCHOT_Duty_Buf[PL2_Write_Buffer_Index] = 200;
	u16PECI_PL2Watts = watts;
	SetPECIPowerCtrlStep(PECI_Step_WritePL2);
}

// ----------------------------------------------------------------------------
// The function of PECI3.0 Package power limit 2 write
// ----------------------------------------------------------------------------
UINT8 PECI_WritePowerLimit2(UINT16 watts)
{
	UINT8 result = FALSE;
	//UINT16 UnitofPower;
	UINT16 PL2_SettingWatts;
	PL2_SettingWatts = watts ;
	PECI_WriteBuffer[0]=(PL2_SettingWatts);
	PECI_WriteBuffer[1]=(PL2_SettingWatts)>>8;   // Set power limit 2 value
#if (PECIPL2_Enable)
	PECI_WriteBuffer[1]|=0x80;                   // Enables power limit 2
#else
	PECI_WriteBuffer[1]&=0x7F;                   // Disables power limit 2
#endif
	PECI_WriteBuffer[2]=0x00;
	PECI_WriteBuffer[3]=0x00;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag,peci_from_oob_enable))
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
		//CLEAR_MASK(PECI_Ctrl, SetPL2Request);
		result = 1;
	}
	else
	{
		result = 0;
	}

	return result;
}

// ----------------------------------------------------------------------------
// The function of PECI3.0 Package power limit 2 read
// ----------------------------------------------------------------------------
UINT8 PECI_ReadPowerLimit2(void)
{
	UINT8 result = FALSE;
	//UINT16 UnitofPower;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag,peci_from_oob_enable))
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
		u16PECI_RDPL2 = (PECI_ReadBuffer[0]+((PECI_ReadBuffer[1] &= 0x7F) *256));
		result = 1;
	}
	else
	{
		result = 0;
	}

	return result;
}

#if (PECI_RD_CPU_TEMP)
//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
void AddReadCPUErrorCUNT(void)
{
	if (IS_MASK_CLEAR(u8Thermal_Flag,ReadCPUError))
	{
		if (++u8CPU_Temp_FailCount>=MAX_CPU_FAIL_TIMES)
		{
			/*
			switch((u8CPU_TjMax))
			{
			    case CPU_Tjmax_85W:
			        u8CPU_temp = Read_CPU_Error_Tjmax_85W;

			        if (IS_MASK_SET(u8Thermal_Flag,DaulCoreThermalSensor))
			        {
			            u8CPU2_temp = Read_CPU_Error_Tjmax_85W;
			        }
			        break;

			    case CPU_Tjmax_90W:
			        u8CPU_temp = Read_CPU_Error_Tjmax_90W;

			        if (IS_MASK_SET(u8Thermal_Flag,DaulCoreThermalSensor))
			        {
			            u8CPU2_temp = Read_CPU_Error_Tjmax_90W;
			        }
			        break;

			    case CPU_Tjmax_100W:
			        u8CPU_temp = Read_CPU_Error_Tjmax_100W;

			        if (IS_MASK_SET(u8Thermal_Flag,DaulCoreThermalSensor))
			        {
			            u8CPU2_temp = Read_CPU_Error_Tjmax_100W;
			        }
			        break;

			    case CPU_Tjmax_105W:
			        u8CPU_temp = Read_CPU_Error_Tjmax_105W;

			        if (IS_MASK_SET(u8Thermal_Flag,DaulCoreThermalSensor))
			        {
			            u8CPU2_temp = Read_CPU_Error_Tjmax_105W;
			        }
			        break;

			    default:
			        u8CPU_temp = Read_CPU_Error_Tjmax_100W;

			        if (IS_MASK_SET(u8Thermal_Flag,DaulCoreThermalSensor))
			        {
			            u8CPU2_temp = Read_CPU_Error_Tjmax_100W;
			        }
			        break;
			}
			*/
			SET_MASK(u8Thermal_Flag,ReadCPUError);
		}
	}
}
//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
void ResetReadCPUErrorCUNT(void)
{
	u8CPU_Temp_FailCount = 0x00;
	CLEAR_MASK(u8Thermal_Flag,ReadCPUError);
}
//  ----------------------------------------------------------------------------
//  The function of PECI3.0 CPU temperature read
//  ----------------------------------------------------------------------------
void PECI_ReadCPUTemp(void)
{
	UINT16 cputemp;
	UINT8 tempoffset;
	UINT8 result = FALSE;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag,peci_from_oob_enable))
	{
		result = OOB_PECI_GetTemp(PECI_CPU_ADDR,PECI_ReadBuffer,PECI_Domain_0,2,1);
	}
	else
	{
		result = PECI_GetTemp(PECI_CPU_ADDR,PECI_ReadBuffer,PECI_Domain_0,2,1);
	}

#else
	result = PECI_GetTemp(PECI_CPU_ADDR,PECI_ReadBuffer,PECI_Domain_0,2,1);
#endif

	if (result) // Read OK
	{
		cputemp = (PECI_ReadBuffer[1]<<8)+PECI_ReadBuffer[0]; // MSB+LSB
		cputemp = (~cputemp)+1;                             // 2's complement
		tempoffset = cputemp>>6;                            // 1/64 degrees centigrade

		if (tempoffset<=u8CPU_TjMax)           // PECI thermal reading temperature readings are
		{
			// not reliable at temperatures above Tjmax
			//u8CPU_temp = u8CPU_TjMax-tempoffset; // Save temperature
			u8Temp_CPU_Temp = u8CPU_TjMax-tempoffset; // Save temperature

			if (u8CPU_temp == 35)
			{
				u8CPU_temp = u8Temp_CPU_Temp;
			}

			CPUTemperatureAverage(u8Temp_CPU_Temp);
			ResetReadCPUErrorCUNT();
		}
		else
		{
			AddReadCPUErrorCUNT();
			u8Temp_CPU_Temp = u8Thermistor1_Temp;
			CPUTemperatureAverage(u8Temp_CPU_Temp);
		}
	}
	else        // Read fail
	{
		AddReadCPUErrorCUNT();
		u8Temp_CPU_Temp = u8Thermistor1_Temp;
		CPUTemperatureAverage(u8Temp_CPU_Temp);
	}

	SetDebugModeCPUTemperature();
}
#endif
// ----------------------------------------------------------------------------
// The function of PECI3.0 Read the Maximum Allowed Processor Temperature
// ----------------------------------------------------------------------------
void PECI_ReadCPUTJMAX(void)
{
	UINT8 result = FALSE;

	if (u16PECI_Task_Time ==0)
	{
#ifdef PECI_OVER_ESPI_SUPPORT

		if (IS_MASK_SET(u8OOB_PECI_Flag,peci_from_oob_enable))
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
			if (++u8CPU_TjMax_Read_Time>=PECI_Read_TjmaxTO)
			{
				u8CPU_TjMax_Read_Time = 0x00;
				CheckCPUTjmaxID();
			}
		}
	}
}

#if (PECI_RD_DRAM_TEMP)
// ----------------------------------------------------------------------------
// The function of PECI3.0 DRAM rank channel temperature read
// ----------------------------------------------------------------------------
void PECI_ReadDRAMTemperature(void)
{
	UINT8 result = FALSE;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag,peci_from_oob_enable))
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
// ----------------------------------------------------------------------------
// The function of PECI3.0 Package temperature read
// ----------------------------------------------------------------------------
void PECI_ReadPkgTemperature(void)
{
	UINT16 pkgtemp;
	UINT8 tempoffset;
	UINT8 result = FALSE;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag,peci_from_oob_enable))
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
		pkgtemp = (PECI_ReadBuffer[1]<<8)+PECI_ReadBuffer[0]; // MSB+LSB
		pkgtemp = (~pkgtemp)+1;                             // 2's complement
		tempoffset = pkgtemp>>6;                            // 1/64 degrees centigrade

		if (tempoffset<=u8CPU_TjMax)           // PECI thermal reading temperature readings are
		{
			// not reliable at temperatures above Tjmax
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
	//Check deafult value is correct or not!!
	if ((u16PECI_RDPL1 == 0) || (PowerLimit1TDP == 0))
	{
		// If read PECI PL1 and TDP failed then PECI restart
		SetPECIPowerCtrlStep(PECI_Step_Start);
		return;
	}

	if (u16PECI_RDPL2 == 0)
	{
		PECI_SETPL2Watts(u16PECI_PL2Watts);
		return;
	}

	if (u16PECI_Read_PL4 == 0)
	{
		PECI_SETPL4Watts(u16PECI_PL4Watts);
		return;
	}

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

	if (u16PECI_Read_PL4 != u16PECI_PL4Watts)
	{
		SetPECIPowerCtrlStep(PECI_Step_WritePL4);
		return;
	}
}

// ADL-P/RPL 15W
const WORD ADL_P_RPL_DPL1_15W_TABLE1_AC[]=
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	25,  20,  16,  13,  10,   8,   6,    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};

const WORD ADL_P_RPL_DPL2_15W_TABLE1_AC[]=
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	41,  33,  26,  21,  17,  13,   6,    		//write to CPU DPL2 u32Adp_Watt (DPL W)
};

const WORD ADL_P_RPL_DPL4_15W_TABLE1_AC[]=
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	87,  65,  49,  37,  28,  21,   6,    		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

const WORD ADL_P_RPL_DPL1_15W_TABLE1_DC[]=
{
	//step 00    01   02   03   04   05   06   07
	//============================================
	21,  17,  13,  11,   9,   7,   6,   		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const WORD ADL_P_RPL_DPL2_15W_TABLE1_DC[]=
{
	//step 00    01   02   03   04   05   06   07
	//============================================
	30,  24,  19,  15,  12,  10,   6,   		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const WORD ADL_P_RPL_DPL4_15W_TABLE1_DC[]=
{
	//step 00    01   02   03   04   05   06   07
	//============================================
	36,  27,  20,  15,  11,   9,   6,   		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

// ADL-P/RPL 28W
const WORD ADL_P_RPL_DPL1_28W_TABLE1_AC[]=
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	45,  36,  19,  15,  12,   9,   9,    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};

const WORD ADL_P_RPL_DPL2_28W_TABLE1_AC[]=
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	80,  51,  41,  33,  26,  21,   9,    		//write to CPU DPL2 u32Adp_Watt (DPL W)
};

const WORD ADL_P_RPL_DPL4_28W_TABLE1_AC[]=
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	127, 51,  41,  33,  26,  21,   9,    			//write to CPU DPL4 u32Adp_Watt (DPL W)
};

const WORD ADL_P_RPL_DPL1_28W_TABLE1_DC[]=
{
	//step 00    01   02   03   04   05   06   07
	//============================================
	21,  17,  13,  11,   9,   7,   6,   		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const WORD ADL_P_RPL_DPL2_28W_TABLE1_DC[]=
{
	//step 00    01   02   03   04   05   06   07
	//============================================
	30,  24,  19,  15,  12,  10,   6,   		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const WORD ADL_P_RPL_DPL4_28W_TABLE1_DC[]=
{
	//step 00    01   02   03   04   05   06   07
	//============================================
	36,  29,  23,  18,  15,  12,   6,   		//write to CPU DPL4 u32Adp_Watt (DPL W)
};


// ADL-N 15W
const WORD ADL_N_DPL1_15W_TABLE1_AC[]=
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	25,  22,  19,  15,  12,   9,   9,    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};

const WORD ADL_N_DPL2_15W_TABLE1_AC[]=
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	35,  29,  24,  19,  16,  13,   9,    		//write to CPU DPL2 u32Adp_Watt (DPL W)
};

const WORD ADL_N_DPL4_15W_TABLE1_AC[]=
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	58,  47,  38,  31,  25,  20,   9,    		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

const WORD ADL_N_DPL1_15W_TABLE1_DC[]=
{
	//step 00    01   02   03   04   05   06   07
	//============================================
	21,  18,  15,  12,  10,   9,   9,   		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const WORD ADL_N_DPL2_15W_TABLE1_DC[]=
{
	//step 00    01   02   03   04   05   06   07
	//============================================
	30,  25,  21,  17,  14,  12,   9,   		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const WORD ADL_N_DPL4_15W_TABLE1_DC[]=
{
	//step 00    01   02   03   04   05   06   07
	//============================================
	55,  45,  36,  29,  24,  19,   9,   		//write to CPU DPL4 u32Adp_Watt (DPL W)
};


// ADL-N 6W
const WORD ADL_N_DPL1_6W_TABLE1_AC[]=
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	10,   9,   8,   7,   7,   6,   6,    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};

const WORD ADL_N_DPL2_6W_TABLE1_AC[]=
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	25,  20,  16,  13,  10,   8,   6,    		//write to CPU DPL2 u32Adp_Watt (DPL W)
};

const WORD ADL_N_DPL4_6W_TABLE1_AC[]=
{
	//step 	00    01   02   03   04   05   06   07
	//===========================================//
	58,  44,  33,  24,  18,  14,   6,    		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

const WORD ADL_N_DPL1_6W_TABLE1_DC[]=
{
	//step 00    01   02   03   04   05   06   07
	//============================================
	10,   9,   8,   7,   7,   6,   6,    		//write to CPU DPL1 u32Adp_Watt (DPL W)
};
const WORD ADL_N_DPL2_6W_TABLE1_DC[]=
{
	//step 00    01   02   03   04   05   06   07
	//============================================
	25,  20,  16,  13,  10,   8,   6,    		//write to CPU DPL2 u32Adp_Watt (DPL W)
};
const WORD ADL_N_DPL4_6W_TABLE1_DC[]=
{
	//step 00    01   02   03   04   05   06   07
	//============================================
	55,  41,  31,  23,  17,  13,   6,   		//write to CPU DPL4 u32Adp_Watt (DPL W)
};

void TDP_DefaultSetting(void)
{
	// Initial power limit 1/2/4
	BYTE Index;

	if (IS_MASK_SET(u8Sys_Ctrl1,acpi_os))
	{
		// if in ACPI Mode!!
		if (IS_MASK_SET(u8Power_Flag1,adapter_in))
		{
			// AC mode!!
			switch (u8Board_Id)
			{
			case RPL_CPU_RTK_PD_DIS:
			case RPL_CPU_CC_LOGIC_DIS:
				// RPL-U 15W DIS
				PowerLimit1TDP = (ADL_P_RPL_DPL1_15W_TABLE1_AC[0] << 3);
				PowerLimit2Max = (ADL_P_RPL_DPL2_15W_TABLE1_AC[0] << 3);
				PowerLimit4Max = (ADL_P_RPL_DPL4_15W_TABLE1_AC[0] << 3);
				break;

			case RPL_CPU_RTK_PD_UMA:
			case RPL_CPU_CC_LOGIC_UMA:

				/* RPL-U/RPL-P/RPL-H UMA */
				switch (u8CPU_ID)
				{
				case RPL_H : /* RPL-H45W UMA*/
				case RPL_P : /* RPL-H428 UMA*/
					// RPL-P 28W UMA
					PowerLimit1TDP = (ADL_P_RPL_DPL1_28W_TABLE1_AC[0] << 3);
					PowerLimit2Max = (ADL_P_RPL_DPL2_28W_TABLE1_AC[0] << 3);
					PowerLimit4Max = (ADL_P_RPL_DPL4_28W_TABLE1_AC[0] << 3);
					break;

				default :
					// RPL-U 15W UMA
					PowerLimit1TDP = (ADL_P_RPL_DPL1_15W_TABLE1_AC[0] << 3);
					PowerLimit2Max = (ADL_P_RPL_DPL2_15W_TABLE1_AC[0] << 3);
					PowerLimit4Max = (ADL_P_RPL_DPL4_15W_TABLE1_AC[0] << 3);
					break;
				};

				break;

			case ADLN_CPU_6W_RTK_PD_UMA:
			case ADLN_CPU_6W_CC_LOGIC_UMA:
				// ADL-N 6W
				PowerLimit1TDP = (ADL_N_DPL1_6W_TABLE1_AC[0] << 3);
				PowerLimit2Max = (ADL_N_DPL2_6W_TABLE1_AC[0] << 3);
				PowerLimit4Max = (ADL_N_DPL4_6W_TABLE1_AC[0] << 3);
				break;

			case ADLN_CPU_15W_RTK_PD_UMA:
			case ADLN_CPU_15W_CC_LOGIC_UMA:
				// ADL-N 15W
				PowerLimit1TDP = (ADL_N_DPL1_15W_TABLE1_AC[0] << 3);
				PowerLimit2Max = (ADL_N_DPL2_15W_TABLE1_AC[0] << 3);
				PowerLimit4Max = (ADL_N_DPL4_15W_TABLE1_AC[0] << 3);
				break;

			default:
				PowerLimit1TDP = (ADL_P_RPL_DPL1_15W_TABLE1_AC[0] << 3);
				PowerLimit2Max = (ADL_P_RPL_DPL2_15W_TABLE1_AC[0] << 3);
				PowerLimit4Max = (ADL_P_RPL_DPL4_15W_TABLE1_AC[0] << 3);
				break;
			}
		}
		else
		{
			// DC mode!!
			switch (u8Board_Id)
			{
			case RPL_CPU_RTK_PD_DIS:
			case RPL_CPU_CC_LOGIC_DIS:
				// RPL-U 15W DIS
				PowerLimit1TDP = (ADL_P_RPL_DPL1_15W_TABLE1_DC[0] << 3);
				PowerLimit2Max = (ADL_P_RPL_DPL2_15W_TABLE1_DC[0] << 3);
				PowerLimit4Max = (ADL_P_RPL_DPL4_15W_TABLE1_DC[0] << 3);
				break;

			case RPL_CPU_RTK_PD_UMA:
			case RPL_CPU_CC_LOGIC_UMA:

				/* RPL-U/RPL-P/RPL-H UMA */
				switch (u8CPU_ID)
				{
				case RPL_H : /* RPL-H45W UMA*/
				case RPL_P : /* RPL-H428 UMA*/
					// RPL-P 28W UMA
					PowerLimit1TDP = (ADL_P_RPL_DPL1_28W_TABLE1_DC[0] << 3);
					PowerLimit2Max = (ADL_P_RPL_DPL2_28W_TABLE1_DC[0] << 3);
					PowerLimit4Max = (ADL_P_RPL_DPL4_28W_TABLE1_DC[0] << 3);
					break;

				default:
					// RPL-U 15W UMA
					PowerLimit1TDP = (ADL_P_RPL_DPL1_15W_TABLE1_DC[0] << 3);
					PowerLimit2Max = (ADL_P_RPL_DPL2_15W_TABLE1_DC[0] << 3);
					PowerLimit4Max = (ADL_P_RPL_DPL4_15W_TABLE1_DC[0] << 3);
					break;
				};

				break;

			case ADLN_CPU_6W_RTK_PD_UMA:
			case ADLN_CPU_6W_CC_LOGIC_UMA:
				// ADL-N 6W
				PowerLimit1TDP = (ADL_N_DPL1_6W_TABLE1_DC[0] << 3);
				PowerLimit2Max = (ADL_N_DPL2_6W_TABLE1_DC[0] << 3);
				PowerLimit4Max = (ADL_N_DPL4_6W_TABLE1_DC[0] << 3);
				break;

			case ADLN_CPU_15W_RTK_PD_UMA:
			case ADLN_CPU_15W_CC_LOGIC_UMA:
				// ADL-N 15W
				PowerLimit1TDP = (ADL_N_DPL1_15W_TABLE1_DC[0] << 3);
				PowerLimit2Max = (ADL_N_DPL2_15W_TABLE1_DC[0] << 3);
				PowerLimit4Max = (ADL_N_DPL4_15W_TABLE1_DC[0] << 3);
				break;

			default:
				PowerLimit1TDP = (ADL_P_RPL_DPL1_15W_TABLE1_DC[0] << 3);
				PowerLimit2Max = (ADL_P_RPL_DPL2_15W_TABLE1_DC[0] << 3);
				PowerLimit4Max = (ADL_P_RPL_DPL4_15W_TABLE1_DC[0] << 3);
				break;
			}
		}
	}
	else
	{
		// if in Non-ACPI Mode!!
		if (IS_MASK_SET(u8Power_Flag1,adapter_in))
		{
			// AC mode!!
			switch (u8Board_Id)
			{
			case RPL_CPU_RTK_PD_DIS:
			case RPL_CPU_CC_LOGIC_DIS:
				// RPL-U 15W DIS
				PowerLimit1TDP = NonACPI_RPL_15W_AC_PL1Setting;
				PowerLimit2Max = NonACPI_RPL_15W_AC_PL2Setting;
				PowerLimit4Max = NonACPI_RPL_15W_AC_PL4Setting;
				break;

			case RPL_CPU_RTK_PD_UMA:
			case RPL_CPU_CC_LOGIC_UMA:

				/* RPL-U/RPL-P/RPL-H UMA */
				switch (u8CPU_ID)
				{
				case RPL_H : /* RPL-H45W UMA*/
				case RPL_P : /* RPL-H428 UMA*/
					// RPL-P 28W UMA
					PowerLimit1TDP = NonACPI_RPL_28W_AC_PL1Setting;
					PowerLimit2Max = NonACPI_RPL_28W_AC_PL2Setting;
					PowerLimit4Max = NonACPI_RPL_28W_AC_PL4Setting;
					break;

				default:
					// RPL-U 15W UMA
					PowerLimit1TDP = NonACPI_RPL_15W_AC_PL1Setting;
					PowerLimit2Max = NonACPI_RPL_15W_AC_PL2Setting;
					PowerLimit4Max = NonACPI_RPL_15W_AC_PL4Setting;
					break;
				};

				break;

			case ADLN_CPU_6W_RTK_PD_UMA:
			case ADLN_CPU_6W_CC_LOGIC_UMA:
				// ADL-N 6W
				PowerLimit1TDP = NonACPI_ADL_6W_AC_PL1Setting;
				PowerLimit2Max = NonACPI_ADL_6W_AC_PL2Setting;
				PowerLimit4Max = NonACPI_ADL_6W_AC_PL4Setting;
				break;

			case ADLN_CPU_15W_RTK_PD_UMA:
			case ADLN_CPU_15W_CC_LOGIC_UMA:
				// ADL-N 15W
				PowerLimit1TDP = NonACPI_ADL_15W_AC_PL1Setting;
				PowerLimit2Max = NonACPI_ADL_15W_AC_PL2Setting;
				PowerLimit4Max = NonACPI_ADL_15W_AC_PL4Setting;;
				break;

			default:
				PowerLimit1TDP = (10*8);
				PowerLimit2Max = (10*8);
				PowerLimit4Max = (36*8);
				break;
			}
		}
		else
		{
			// DC mode!!
			switch (u8Board_Id)
			{
			case RPL_CPU_RTK_PD_DIS:
			case RPL_CPU_CC_LOGIC_DIS:
				// RPL-U 15W DIS
				PowerLimit1TDP = NonACPI_RPL_15W_DC_PL1Setting;
				PowerLimit2Max = NonACPI_RPL_15W_DC_PL2Setting;
				PowerLimit4Max = NonACPI_RPL_15W_DC_PL4Setting;
				break;

			case RPL_CPU_RTK_PD_UMA:
			case RPL_CPU_CC_LOGIC_UMA:

				/* RPL-U/RPL-P/RPL-H UMA */
				switch (u8CPU_ID)
				{
				case RPL_H : /* RPL-H45W UMA*/
				case RPL_P : /* RPL-H428 UMA*/
					// RPL-P 28W UMA
					PowerLimit1TDP = NonACPI_RPL_28W_DC_PL1Setting;
					PowerLimit2Max = NonACPI_RPL_28W_DC_PL2Setting;
					PowerLimit4Max = NonACPI_RPL_28W_DC_PL4Setting;
					break;

				default:
					// RPL-U 15W UMA
					PowerLimit1TDP = NonACPI_RPL_15W_DC_PL1Setting;
					PowerLimit2Max = NonACPI_RPL_15W_DC_PL2Setting;
					PowerLimit4Max = NonACPI_RPL_15W_DC_PL4Setting;
					break;
				}

				break;

			case ADLN_CPU_6W_RTK_PD_UMA:
			case ADLN_CPU_6W_CC_LOGIC_UMA:
				// ADL-N 6W
				PowerLimit1TDP = NonACPI_ADL_6W_DC_PL1Setting;
				PowerLimit2Max = NonACPI_ADL_6W_DC_PL2Setting;
				PowerLimit4Max = NonACPI_ADL_6W_DC_PL4Setting;
				break;

			case ADLN_CPU_15W_RTK_PD_UMA:
			case ADLN_CPU_15W_CC_LOGIC_UMA:
				// ADL-N 15W
				PowerLimit1TDP = NonACPI_ADL_15W_DC_PL1Setting;
				PowerLimit2Max = NonACPI_ADL_15W_DC_PL2Setting;
				PowerLimit4Max = NonACPI_ADL_15W_DC_PL4Setting;;
				break;

			default:
				PowerLimit1TDP = (10*8);
				PowerLimit2Max = (10*8);
				PowerLimit4Max = (36*8);
				break;
			}
		}
	}

	u16PECI_PL1Watts = PowerLimit1TDP;
	u16PECI_PL2Watts = PowerLimit2Max;
	u16PECI_PL4Watts = PowerLimit4Max;

	for (Index=0; Index<4; Index++)
	{
		PECI_WPL1_Buffer[Index] = PowerLimit1TDP;
		PECI_WPL2_Buffer[Index] = PowerLimit2Max;
		PECI_WPL4_Buffer[Index] = PowerLimit4Max;
	}
}

//Compare PL1,PL2,PL4 which watts is lowest
void SetPL1PL2PL4_Buffer(void)
{
	BYTE Index;
	u16PECI_PL1Watts = PECI_WPL1_Buffer[PECI_OCP_Buffer_Index];
	u16PECI_PL2Watts = PECI_WPL2_Buffer[PECI_OCP_Buffer_Index];
	u16PECI_PL4Watts = PECI_WPL4_Buffer[PECI_OCP_Buffer_Index];

	for (Index=1; Index<4; Index++)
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
/*
 * PECI power limit 2 control function
 */
void PECI_PowerCtrlAlgorithm(void)
{
	UINT8 result  = FALSE;

	if (u16PECI_Task_Time) { return; }

	if (u8PECI_Error_Time > 10)
	{
#if 1 	// New reinit approach to avoid CPU site hang up
		SET_MASK(RSTC4,BIT4);   // Reset PECI interface
		Delay1MS(1);
#endif
		//Clear error counter!!
		u8PECI_Error_Time = 0;
		//Reset PECI interface!!
		PECI_ClearPSTVariables();
		PECI_ClearTCVariables();
#if 1 // New reinit approach to avoid CPU site hang up
		GPCRF6 = OUTPUT;
		CLEAR_MASK(GPDRF,BIT(6));
		Delay1MS(1);
		PECI_Enable();
		Delay1MS(1);
		Init_PECI();
		PECI_Ping(PECI_CPU_ADDR, 0, 0);
		ECPECI_RamDebug(0xC2);
		ECPECI_RamDebug(0x2C);
#else
		Init_PECI();
#endif
		// re initial PECI interface!!
		SetPECIPowerCtrlStep(PECI_Step_Start);
		//return;
	}

	switch (u8PECI_Power_Step)
	{
	case PECI_Step_Start:   // 0x01
		if (u8System_Pwr_State==SYSTEM_S0)
		{
			u8PECI_Error_Time = 0;
			SetPECIPowerCtrlStep(PECI_Step_ReadPSKUUnit);
		}

		break;

	case PECI_Step_ReadPSKUUnit:    // 0x02
		if (PECI_ReadPowerUnit()==0x01)     // Read power SKU unit OK
		{
			u8PECI_Error_Time = 0;
			SetPECIPowerCtrlStep(PECI_Step_DefaultPL1);
		}
		else
		{
			u8PECI_Error_Time ++;
		}

		PECI_SetFunctionDelay(100);
		break;

	case PECI_Step_DefaultPL1:  // 0x08
#ifdef PECI_OVER_ESPI_SUPPORT
		if (IS_MASK_SET(u8OOB_PECI_Flag,peci_from_oob_enable))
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
			TDP_DefaultSetting();
			CLEAR_MASK(u8Device_Flag1,thermister_pl1);
			SetPECIPowerCtrlStep(PECI_Step_WritePL1);
		}
		else
		{
			u8PECI_Error_Time ++;
		}

		PECI_SetFunctionDelay(100);
		break;

	case PECI_Step_ReadPL1:     // 0x03
		if (PECI_ReadPowerLimit1()==0x01)   // Read power limit 1 done
		{
			u8PECI_Error_Time = 0;
			SetPECIPowerCtrlStep(PECI_Step_Algorithm);
		}
		else
		{
			u8PECI_Error_Time ++;
		}

		PECI_SetFunctionDelay(100);
		break;

	case PECI_Step_ReadPL2:     // 0x06
		if (PECI_ReadPowerLimit2()==0x01)
		{
			u8PECI_Error_Time = 0;

			if (u16PECI_RDPL2 == u16PECI_PL2Watts)
			{
				SetPECIPowerCtrlStep(PECI_Step_Algorithm);
				//--------------------------------------------
				// if use Prochot GPIO to reduce performance!!
				//--------------------------------------------
				CLEAR_MASK(u8CPU_Prochot_Cause,PL2_Write);
				//--------------------------------------------
				// if use Prochot Duty to reduce performance!!
				//--------------------------------------------
				//CPU_PROCHOT_Duty_Buf[PL2_Write_Buffer_Index] = 0;
			}
			else
			{
				SetPECIPowerCtrlStep(PECI_Step_WritePL2);
			}

#if 0

			if (IS_MASK_CLEAR(u8Sys_Ctrl2,cpu_prochot))
			{
				//PCH_PROCHOT_OFF();
			}

			SetPECIPowerCtrlStep(PECI_Step_Algorithm);
#endif
		}
		else
		{
			u8PECI_Error_Time ++;
		}

		PECI_SetFunctionDelay(100);
		break;

	case PECI_Step_WritePL1:    // 0x04
		if (PECI_WritePowerLimit1(u16PECI_PL1Watts)==0x01)
		{
			u8PECI_Error_Time = 0;
			SetPECIPowerCtrlStep(PECI_Step_ReadPL1);
		}
		else
		{
			u8PECI_Error_Time ++;
		}

		PECI_SetFunctionDelay(100);
		break;

	case PECI_Step_WritePL2:    // 0x07
		if (PECI_WritePowerLimit2(u16PECI_PL2Watts)==0x01)
		{
			u8PECI_Error_Time = 0;
			SetPECIPowerCtrlStep(PECI_Step_ReadPL2);
		}
		else
		{
			u8PECI_Error_Time ++;
		}

		PECI_SetFunctionDelay(100);
		break;

	case PECI_Step_WritePL4:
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

	case PECI_Step_ReadPL4:
		if (PECI_ReadPowerLimit4() == 0x01)
		{
			u8PECI_Error_Time = 0;

			if (u16PECI_Read_PL4 == u16PECI_PL4Watts)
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

	case PECI_Step_Algorithm:   // 0x05
		PECI_ACTurboControlAlgorithm();

		if (u8PECI_Power_Step!=PECI_Step_Algorithm)
		{
			/* need updatte peci data , reset counter and delay */
			u8PECI_Cal_EnergyTime = 0;
			//PECI_SetFunctionDelay(20);	//delay 100ms or write immediately ?
		}
		else
		{
			/* all peci data ready wait 1000ms read AccumulatedEnergy */
			if ((++u8PECI_Cal_EnergyTime) ==200)
			{
				u8PECI_Cal_EnergyTime = 0;

				if (IS_MASK_SET(u8Sys_Ctrl1,acpi_os) && (!u8Host_CS_Flag))
				{
#if (PECI_PKG_POWER_SUPPORT)
					PECI_ReadAccumulatedEnergyStatus(); 	// calculate CPU watt for use
#endif
				}
			}
		}

		break;

	case PECI_Step_Stop:    // 0x10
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
	if (u8System_Pwr_State!=SYSTEM_S0)         // For PECI stress tool
	{
		return;
	}
	#ifdef PM3_SUPPORT
	if (IS_MASK_SET(u8PSB_Cmd_Status,SrvPECIStress))
	{
		if (++u8PSB_Timer >=0x02)   // 10 ms
		{
			u8PSB_Timer=0x00;

			if (u8PSB_Rep_Interval_Time==0x00)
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
	PECI_CheckCurrentPlatformPower();       // Get current platform total power every 5ms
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

// ****************************************************************************
// PECI Stress Tool
// ****************************************************************************
// ----------------------------------------------------------------------------
// Process PECP stress tool command
// ----------------------------------------------------------------------------
#ifdef PM3_SUPPORT

void ProcessPSTCmd(void)
{
	UINT8 writelen, readlen,bufindex;
	UINT8 error;
	error = 0x00;
	bufindex = 0x00;

	if (u32PSB_Repeat_Cycle!=0x00)
	{
		writelen = PECI_Stress_Buf[F_PSB_WRITE_LEN];
		readlen = PECI_Stress_Buf[F_PSB_READ_LEN];
		PECI_HostEnable();
		HOTRADDR = PECI_Stress_Buf[F_PSB_CLIENT_ADDR];
		HOWRLR = PECI_Stress_Buf[F_PSB_WRITE_LEN];
		HORDLR = PECI_Stress_Buf[F_PSB_READ_LEN];

		if (writelen!=0x00)
		{
			HOCMDR = PECI_Stress_Buf[F_PSB_CmdCode];
			writelen--;
			bufindex++;
		}

		if (PECI_Stress_Buf[F_PSB_CmdCode]==PECI_CMD_WrPkgConfig)
		{
			PECI_HostControl(AWFCS_EN);
			writelen--;
		}

		while (writelen!=0x00)
		{
			HOWRDR = PECI_Stress_Buf[F_PSB_CmdCode+bufindex];
			writelen--;
			bufindex++;
		}

		if (PECI_CheckHostBusy())
		{
			PECI_HostControl(START);

			if (PECI_CheckHostFinish()) // OK
			{
				if (PECI_Stress_Buf[F_PSB_CmdCode]==PECI_CMD_WrPkgConfig)
				{
					bufindex++;         // AWFCS
				}

				bufindex++;             // FCS

				while (readlen!=0x00)
				{
					PECI_Stress_Buf[F_PSB_CmdCode+bufindex] = HORDDR;
					readlen--;
					bufindex++;
				}

				error = 0x00;
			}
			else                        // error
			{
				error = 0x01;
			}
		}
		else
		{
			error = 0x01;
		}

		u32PSB_Repeat_Cycle--;
		(*((UINT32 *)PECI_Stress_Buf))=u32PSB_Repeat_Cycle;
		u8PSB_Rep_Interval_Time = PECI_Stress_Buf[F_PSB_REP_INTERVAL];
		PECI_HostDisable();
		ResetPECIStatus();

		if (error==0x01)
		{
			if (PECI_Stress_Buf[F_PSB_CmdCode]==PECI_CMD_WrPkgConfig)
			{
				bufindex++;             // AWFCS
			}

			bufindex++;                 // FCS

			while (readlen!=0x00)       // Clear read length buffer
			{
				PECI_Stress_Buf[F_PSB_CmdCode+bufindex] = 0x00;
				readlen--;
				bufindex++;
			}

			u32PECI_Error_Count++;

			if (PECI_Stress_Buf[F_PSB_STOP_ON_ERROR]!=0x00)
			{
				CLEAR_MASK(u8PSB_Cmd_Status,SrvPECIStress);
			}
		}
	}
	else
	{
		CLEAR_MASK(u8PSB_Cmd_Status,SrvPECIStress);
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
	SET_MASK(u8PSB_Cmd_Status,SrvPECIStress);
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
	if (u8PSB_RDBuf_Index!=0x00)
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

	for (u8_byte_index=0x00; u8_byte_index<4; u8_byte_index++)
	{
		Enable_ETimer_T(30);

		while (IS_MASK_SET(PM3STS, P_OBF))
		{
			if (Check_ETimer_T_Overflow()==ExTimerOverflow)
			{
				timeout = 0x01;
				break;
			}
			else
			{
				timeout = 0x00;
			}
		}

		if (timeout==0x01)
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
		if (Check_ETimer_T_Overflow()==ExTimerOverflow)
		{
			break;
		}
	}

	if (Check_ETimer_T_Overflow()==ExTimerNoOverflow)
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

// ----------------------------------------------------------------------------
// The function of PECI3.0 Package power limit 4 write
// Output:
//          0 : Fail
//          1 : OK
// ----------------------------------------------------------------------------
UINT8 PECI_WritePowerLimit4(UINT16 watts)
{
	UINT8 result = FALSE;
	UINT16 PL4_Watts;
	PL4_Watts = watts;
	PECI_WriteBuffer[0] = PL4_Watts; // 0xA0 Read 20
	PECI_WriteBuffer[1] = (PL4_Watts >> 8);
	PECI_WriteBuffer[2] = 0x00;
	PECI_WriteBuffer[3] = 0x00;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag,peci_from_oob_enable))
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

// ----------------------------------------------------------------------------
// The function of PECI3.0 Package power limit 4 read
// Output:
//          0 : Fail
//          1 : OK
// ----------------------------------------------------------------------------
UINT8 PECI_ReadPowerLimit4(void)
{
	UINT8 result = FALSE;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag,peci_from_oob_enable))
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
		//SysRamDebug(PECI_ReadBuffer[0]);
		//SysRamDebug(PECI_ReadBuffer[1]);
		//SysRamDebug(PECI_ReadBuffer[2]);
		//SysRamDebug(PECI_ReadBuffer[3]);
		u16PECI_Read_PL4 = (UINT16)((UINT16)PECI_ReadBuffer[0] + (UINT16)(PECI_ReadBuffer[1] << 8));
		result = 0x01;
	}
	else
	{
		result = 0x00;
	}

	return (result);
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
// To decrease peci function delay time
// ----------------------------------------------------------------------------
#if (DYNAMIC_PL1_SUPPORT)
void PeciDynamicPL1Function(void)           // Time base is 1s
{
	//WORD UnitofPower;
	//WORD PL1_MINWatts;
	//WORD PL1_TDPWatts;
	BYTE temperature_DPTF;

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

	temperature_DPTF = u8Thermistor1_Temp;
#ifdef HP_CONNECTEDSTANDBY

	if (((IS_MASK_SET(u8Platform_Ctrl,dptf_off_mode) || IS_MASK_CLEAR(u8Platform_Ctrl,dptf_driver_en))
			||(IS_MASK_CLEAR(u8Sys_Ctrl1,acpi_os))) && (!u8Host_CS_Flag))
#else
	if ((IS_MASK_SET(u8Platform_Ctrl,dptf_off_mode) || IS_MASK_CLEAR(u8Platform_Ctrl,dptf_driver_en))
			||IS_MASK_CLEAR(u8Sys_Ctrl1,acpi_os))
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

#if (IR_SENSOR_SUPPORT)

		if (!u8KBTPD_Ctrl12,kb_disable_by_sensor) //clamshell mode
		{
			if (IS_MASK_SET(u8Thermal_Mode,quiet_mode))
			{
				u16PL1_HiLimit_Watt = PL1_Quiet_UpLimit_W;
				u16PL1_LoLimit_Watt = PL1_Quiet_DnLimit_W;
				u8Thermistor_Temp_HiLimit = Thermistor_Temp_Quiet_UpLimit;
				u8Thermistor_Temp_LoLimit = Thermistor_Temp_Quiet_DnLimit;
			}
			else if (IS_MASK_SET(u8Thermal_Mode,cooler_mode))  //cooler mode //check
			{
				u16PL1_HiLimit_Watt = PL1_Cooler_UpLimit_W;
				u16PL1_LoLimit_Watt = PL1_Cooler_DnLimit_W;
				u8Thermistor_Temp_HiLimit = Thermistor_Temp_Cooler_UpLimit;
				u8Thermistor_Temp_LoLimit = Thermistor_Temp_Cooler_DnLimit;
			}
			else if (IS_MASK_SET(u8Thermal_Mode,performance_mode)) // performance mode
			{
				u16PL1_HiLimit_Watt = PL1_Perf_UpLimit_W;
				u16PL1_LoLimit_Watt = PL1_Perf_DnLimit_W;
				u8Thermistor_Temp_HiLimit = Thermistor_Temp_Perf_UpLimit;
				u8Thermistor_Temp_LoLimit = Thermistor_Temp_Perf_DnLimit;
			}
			else    //Normal Mode   //Check
			{
				u16PL1_HiLimit_Watt = PL1_Normal_UpLimit_W;
				u16PL1_LoLimit_Watt = PL1_Normal_DnLimit_W;
				u8Thermistor_Temp_HiLimit = Thermistor_Temp_Normal_UpLimit;
				u8Thermistor_Temp_LoLimit = Thermistor_Temp_Normal_DnLimit;
			}
		}
		else //tablet mode
		{
			if (IS_MASK_SET(u8Thermal_Mode,quiet_mode))
			{
				u16PL1_HiLimit_Watt = T_PL1_Quiet_UpLimit_W;
				u16PL1_LoLimit_Watt = T_PL1_Quiet_DnLimit_W;
				u8Thermistor_Temp_HiLimit = T_Thermistor_Temp_Quiet_UpLimit;
				u8Thermistor_Temp_LoLimit = T_Thermistor_Temp_Quiet_DnLimit;
			}
			else if (IS_MASK_SET(u8Thermal_Mode,cooler_mode))  //cooler mode //check
			{
				u16PL1_HiLimit_Watt = T_PL1_Cooler_UpLimit_W;
				u16PL1_LoLimit_Watt = T_PL1_Cooler_DnLimit_W;
				u8Thermistor_Temp_HiLimit = T_Thermistor_Temp_Cooler_UpLimit;
				u8Thermistor_Temp_LoLimit = T_Thermistor_Temp_Cooler_DnLimit;
			}
			else if (IS_MASK_SET(u8Thermal_Mode,performance_mode)) // performance mode
			{
				u16PL1_HiLimit_Watt = T_PL1_Perf_UpLimit_W;
				u16PL1_LoLimit_Watt = T_PL1_Perf_DnLimit_W;
				u8Thermistor_Temp_HiLimit = T_Thermistor_Temp_Perf_UpLimit;
				u8Thermistor_Temp_LoLimit = T_Thermistor_Temp_Perf_DnLimit;
			}
			else    //Normal Mode
			{
				u16PL1_HiLimit_Watt = T_PL1_Normal_UpLimit_W;
				u16PL1_LoLimit_Watt = T_PL1_Normal_DnLimit_W;
				u8Thermistor_Temp_HiLimit = T_Thermistor_Temp_Normal_UpLimit;
				u8Thermistor_Temp_LoLimit = T_Thermistor_Temp_Normal_DnLimit;
			}
		}

		u8PL1_SPL_Change++;     //

		if (u8PL1_SPL_Change >= DPL1_TChgSamplePeriod)      // charger
		{
			if (u8IR_Sensor_Temp >= u8Thermistor_Temp_HiLimit)
			{
				if ((PowerLimit1TDP + u16Dynamic_Watts) > u16PL1_LoLimit_Watt)
				{
					u16Dynamic_Watts = u16Dynamic_Watts - DPL1_1StepValud;	// 1 step 1W
					u8PECI_Error_Time = 0;
					SetPECIPowerCtrlStep(PECI_Step_WritePL1);
				}
			}
			else if (u8IR_Sensor_Temp <= u8Thermistor_Temp_LoLimit)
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
		PECI_WPL1_Buffer[PECI_ThermistorDPF_Buffer_Index] = PowerLimit1TDP;
	}
}
#endif	/*DYNAMIC_PL1_SUPPORT*/

#if (OCP_DPL1_SUPPORT)
// ----------------------------------------------------------------------------
//
// ----------------------------------------------------------------------------
void OCP_DPL1(UINT8 event)//Add Z.M for NL9 DPL1 test
{
	if (u8DPL1_Debounce_Count!=0 && event!=DPL1_SettErr && event!=DPL1_LOWEST) //if debouns time !=0
	{
		return;
	}

	u8PState_Max=6;

	switch (event)
	{
	case DPL1_StepUp:
#if 1
		if ((u8Throttle_Cause == F_ac_ocp_peak_on) || (u8Throttle_Cause == F_bat_ocp_peak_on))
		{
			u8PState_Currect = u8PState_Max;
			//SET_MASK(PECIAlreadySet, ACDCModeChangeIsSet);
		}
		else
		{
			if (u8PState_Currect < u8PState_Max)
			{
				u8PState_Currect++;
			}
		}

#else
		//--------------------------------------------
		// if use Prochot Duty to reduce performance!!
		//--------------------------------------------
		u8Prochot_Duty+=2;

		if (CPU_PROCHOT_Duty_Buf[CPU_OCP_Buffer_Index] < 200)
		{
			CPU_PROCHOT_Duty_Buf[CPU_OCP_Buffer_Index] += u8Prochot_Duty;

			if (CPU_PROCHOT_Duty_Buf[CPU_OCP_Buffer_Index] > 200)
			{
				CPU_PROCHOT_Duty_Buf[CPU_OCP_Buffer_Index] = 200;
			}

#ifdef UART_DEBUG
			UartMsg_Prochot(CPU_PROCHOT_Duty_Buf[CPU_OCP_Buffer_Index]);
#endif
		}

#endif
		break;

	case DPL1_StepDn:
#if 1
		if (u8PState_Currect > 0)
		{
			u8PState_Currect--;

			if (u8PState_Currect == 0)
			{
				//CLEAR_MASK(PECIAlreadySet, ACDCModeChangeIsSet);
			}
		}

#else
		//--------------------------------------------
		// if use Prochot Duty to reduce performance!!
		//--------------------------------------------
		u8Prochot_Duty = 0;
		CPU_PROCHOT_Duty_Buf[CPU_OCP_Buffer_Index] = u8Prochot_Duty;
		//else
		//{
		//    u8VGA_Dx_Status--;             // GPU Dx status Down
		//}
#endif
		break;

	case DPL1_LOWEST://Set u8PState_Currect = 10 & write the default PL1 to PECI
		u8PState_Currect = 6 ;
		break;

	case DPL1_StepRST://Set u8PState_Currect = 0 & write the default PL1 to PECI
		//u8PState_Currect = 0 ;
		break;

	case DPL1_SettErr://dont set the u8PState_Currect and re write the DPL1 value
		break;

	case DPL1_Fixed:
		break;
	}

	if ((u8Board_Id == RPL_CPU_RTK_PD_DIS) || (u8Board_Id == RPL_CPU_CC_LOGIC_DIS))
	{
		SetupGPUDxState();
	}

	if (u8PState_Currect == u8PState_Max)
	{
		EnableACAPUProcHot();
		SET_MASK(u8Sys_Ctrl2,cpu_prochot);
		/*
		 * if use Prochot GPIO to reduce performance!!
		 */
		SET_MASK(u8CPU_Prochot_Cause,CPU_OCP_Occur);
	}
	else
	{
		/*
		 * if use Prochot GPIO to reduce performance!!
		 */
		CLEAR_MASK(u8CPU_Prochot_Cause,CPU_OCP_Occur);
	}

	if (IS_MASK_SET(u8Power_Flag1, adapter_pin))
	{
		switch (u8Board_Id)
		{
		case RPL_CPU_RTK_PD_DIS:
		case RPL_CPU_CC_LOGIC_DIS:
			// RPL-U 15W DIS
			PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL1_15W_TABLE1_AC[u8PState_Currect] << 3);
			PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL2_15W_TABLE1_AC[u8PState_Currect] << 3);
			PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL4_15W_TABLE1_AC[u8PState_Currect] << 3);
			break;

		case RPL_CPU_RTK_PD_UMA:
		case RPL_CPU_CC_LOGIC_UMA:

			/* RPL-U/RPL-P/RPL-H UMA */
			switch (u8CPU_ID)
			{
			case RPL_H : /* RPL-H45W UMA*/
			case RPL_P : /* RPL-H428 UMA*/
				// RPL-P 28W UMA
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL1_28W_TABLE1_AC[u8PState_Currect] << 3);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL2_28W_TABLE1_AC[u8PState_Currect] << 3);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL4_28W_TABLE1_AC[u8PState_Currect] << 3);
				break;

			default:
				// RPL-U 15W UMA
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL1_15W_TABLE1_AC[u8PState_Currect] << 3);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL2_15W_TABLE1_AC[u8PState_Currect] << 3);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL4_15W_TABLE1_AC[u8PState_Currect] << 3);
				break;
			};

			break;

		case ADLN_CPU_6W_RTK_PD_UMA:
		case ADLN_CPU_6W_CC_LOGIC_UMA:
			// ADL-N 6W
			PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (ADL_N_DPL1_6W_TABLE1_AC[u8PState_Currect] << 3);
			PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (ADL_N_DPL2_6W_TABLE1_AC[u8PState_Currect] << 3);
			PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (ADL_N_DPL4_6W_TABLE1_AC[u8PState_Currect] << 3);
			break;

		case ADLN_CPU_15W_RTK_PD_UMA:
		case ADLN_CPU_15W_CC_LOGIC_UMA:
			// ADL-N 15W
			PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (ADL_N_DPL1_15W_TABLE1_AC[u8PState_Currect] << 3);
			PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (ADL_N_DPL2_15W_TABLE1_AC[u8PState_Currect] << 3);
			PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (ADL_N_DPL4_15W_TABLE1_AC[u8PState_Currect] << 3);
			break;

		default:
			PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL1_15W_TABLE1_AC[u8PState_Currect] << 3);
			PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL2_15W_TABLE1_AC[u8PState_Currect] << 3);
			PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL4_15W_TABLE1_AC[u8PState_Currect] << 3);
			break;
		}
	}
	else
	{
		switch (u8Board_Id)
		{
		case RPL_CPU_RTK_PD_DIS:
		case RPL_CPU_CC_LOGIC_DIS:
			// RPL-U 15W DIS
			PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL1_15W_TABLE1_DC[u8PState_Currect] << 3);
			PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL2_15W_TABLE1_DC[u8PState_Currect] << 3);
			PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL4_15W_TABLE1_DC[u8PState_Currect] << 3);
			break;

		case RPL_CPU_RTK_PD_UMA:
		case RPL_CPU_CC_LOGIC_UMA:

			/* RPL-U/RPL-P/RPL-H UMA */
			switch (u8CPU_ID)
			{
			case RPL_H : /* RPL-H45W UMA*/
			case RPL_P : /* RPL-H428 UMA*/
				// RPL-P 28W UMA
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL1_28W_TABLE1_DC[u8PState_Currect] << 3);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL2_28W_TABLE1_DC[u8PState_Currect] << 3);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL4_28W_TABLE1_DC[u8PState_Currect] << 3);
				break;

			default:
				// RPL-U 15W UMA
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL1_15W_TABLE1_DC[u8PState_Currect] << 3);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL2_15W_TABLE1_DC[u8PState_Currect] << 3);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL4_15W_TABLE1_DC[u8PState_Currect] << 3);
				break;
			};

			break;

		case ADLN_CPU_6W_RTK_PD_UMA:
		case ADLN_CPU_6W_CC_LOGIC_UMA:
			// ADL-N 6W
			PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (ADL_N_DPL1_6W_TABLE1_DC[u8PState_Currect] << 3);
			PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (ADL_N_DPL2_6W_TABLE1_DC[u8PState_Currect] << 3);
			PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (ADL_N_DPL4_6W_TABLE1_DC[u8PState_Currect] << 3);
			break;

		case ADLN_CPU_15W_RTK_PD_UMA:
		case ADLN_CPU_15W_CC_LOGIC_UMA:
			// ADL-N 15W
			PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (ADL_N_DPL1_15W_TABLE1_DC[u8PState_Currect] << 3);
			PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (ADL_N_DPL2_15W_TABLE1_DC[u8PState_Currect] << 3);
			PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (ADL_N_DPL4_15W_TABLE1_DC[u8PState_Currect] << 3);
			break;

		default:
			PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL1_15W_TABLE1_DC[u8PState_Currect] << 3);
			PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL2_15W_TABLE1_DC[u8PState_Currect] << 3);
			PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (ADL_P_RPL_DPL4_15W_TABLE1_DC[u8PState_Currect] << 3);
			break;
		}
	}

	SetPL1PL2PL4_Buffer();
	u8DPL1_Debounce_Count = 3;//Set DPL1 Debounce time ,time base 500ms
}
#endif /* OCP_DPL1_SUPPORT */

#if (PECI_PKG_POWER_SUPPORT)
void PECI_ReadAccumulatedEnergyStatus(void)
{
	UINT16 Temp_H,Temp_L;
	UINT32 LTemp;
	UINT16 WBuf=0;
	UINT8 result = FALSE;
#ifdef PECI_OVER_ESPI_SUPPORT

	if (IS_MASK_SET(u8OOB_PECI_Flag,peci_from_oob_enable))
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
		/*BIT 31~   0 */
		/*
		 * Energy units for this read are determined as per the
		 * PACKAGE_POWER_SKU_UNIT (PACKAGE_POWER_SKU_UNIT default is 15.3uJ)
		 */
		// Save to RAM for calculate!!
		Temp_H = (UINT16)((PECI_ReadBuffer[3]<<8) + (PECI_ReadBuffer[2]));
		Temp_L = (UINT16)((PECI_ReadBuffer[1]<<8) + (PECI_ReadBuffer[0]));
		u32PECI_Accumulated_Energy = ((UINT32)(Temp_H << 16) + Temp_L);

		if (u32PECI_Accumulated_Energy_Last < u32PECI_Accumulated_Energy)
		{
			LTemp = u32PECI_Accumulated_Energy - u32PECI_Accumulated_Energy_Last;
		}
		else if (u32PECI_Accumulated_Energy_Last > u32PECI_Accumulated_Energy)
		{
			// if accumulated value is overflow!!
			LTemp = (0xFFFFFFFF-u32PECI_Accumulated_Energy_Last)+u32PECI_Accumulated_Energy;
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
		u16CPU_Watt = (WORD)(((LTemp *(153*4))/100000)/u8CPU_Watt_Div);

		/*
		 * Calculate System power
		 */

		/*
		 * Calculate Other power
		 */
		if ((IS_MASK_SET(u8Power_Flag1,adapter_in)) && (Read_ACIN()))
		{
			if ((u16BAT1_Current&0x8000) == 0x8000)
			{
				// if battery is discharge mode(hybrid)
				LTemp = (~u16BAT1_Current)+1;  	// 2's complement
				u16Charge_Watt = (UINT16)(((UINT32)u16BAT1_Voltage * (UINT32)LTemp)/10000);

				if ((u16SYSI_Average - u16CPU_Watt + u16Charge_Watt) > 0)
				{
					u16Other_Watt = u16SYSI_Average - u16CPU_Watt + u16Charge_Watt;
				}
			}
			else
			{
				//if batteyr is charge mode
				u16Charge_Watt = (UINT16)(((UINT32)u16BAT1_Voltage * (UINT32)u16BAT1_Current)/10000);

				if ((u16SYSI_Average - u16CPU_Watt - u16Charge_Watt)>0)
				{
					u16Other_Watt = u16SYSI_Average - u16CPU_Watt - u16Charge_Watt;
				}
			}
		}
		else
		{
			u16Charge_Watt = 0;

			if ((u16SYSI_Average - u16CPU_Watt) > 0)
			{
				u16Other_Watt = u16SYSI_Average - u16CPU_Watt;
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


