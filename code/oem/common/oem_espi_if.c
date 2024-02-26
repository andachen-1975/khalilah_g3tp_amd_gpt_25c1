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

/*
 * Local Parameter Process Definition
 */
#define DEBUG_ESPI_OOB			FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_ESPI_OOB)
	#define ESPI_OOB_RamDebug(x)	RamDebug(x)
#else
	#define ESPI_OOB_RamDebug(x)   	{}
#endif

#ifdef OOB_PECI_SUPPORT

#define OOB_MESSAGE_TAG			(0x02<<4)

/*
 * eSPI OOB channel function : upstream data to host
 * - Send espi Alert
 * - Ack data to Host and wait Done
 */
UINT8 OOB_Check_Upstream_Done(void)
{
	/* Check upstream done */
	UINT8 xOOB_Failed;
	xOOB_Failed = 0;
	u8OOB_Timeout = 255;

	while (1)
	{
		if (ESUCTRL0 & Upstream_Done)
		{
			break;
		}

		if (u8OOB_Timeout > 0)
		{
			u8OOB_Timeout--;
		}
		else
		{
			xOOB_Failed = 1;
			break;
		}

		/* Delay 15.26 us */
		WNCKR = 0x00;
	}

	if (xOOB_Failed > 0)
	{
		u8OOB_FailedCount++;
		/* Wrtie-1 to clear Upstream Done */
		ESUCTRL0 |= Upstream_Done;
		/* Write clear for next OOB receive */
		ESOCTRL0 = PUT_OOB_Status;
		return FALSE;
	}

	ESUCTRL0 |= Upstream_Done;
	return TRUE;
}

/*
 * eSPI OOB channel function : Get status of eSPI OOB
 */
UINT8 OOB_Check_OOB_Status(void)
{
	/* Check OOB status */
	UINT8 xOOB_Failed;
	xOOB_Failed = 0;
	u8OOB_Timeout = 255;

	while (1)
	{
		if (ESOCTRL0 & PUT_OOB_Status)
		{
			break;
		}

		if (u8OOB_Timeout > 0)
		{
			u8OOB_Timeout--;
		}
		else
		{
			xOOB_Failed = 1;
			break;
		}

		WNCKR = 0x00;			/* Delay 15.26 us */
	}

	if (xOOB_Failed > 0)
	{
		u8OOB_FailedCount++;
		/* Write clear for next OOB receive */
		ESOCTRL0 = PUT_OOB_Status;
		SET_MASK(u8OOB_PECI_Flag,Timeout_Wait_Put_OOB_Msg);
		return FALSE;
	}

	return TRUE;
}

/*
 * eSPI OOB channel function :
 */
void OOB_Wait_PUT_OOB(void)
{
	if (IS_MASK_SET(u8OOB_PECI_Flag,Timeout_Wait_Put_OOB_Msg))
	{
		if ((ESOCTRL0 & PUT_OOB_Status) || (IS_MASK_CLEAR(VWIDX3,F_IDX3_PLTRST)))
		{
			/* Write clear for next OOB receive */
			ESOCTRL0 = PUT_OOB_Status;
			CLEAR_MASK(u8OOB_PECI_Flag,Timeout_Wait_Put_OOB_Msg);
		}
		else
		{
			SET_MASK(u8OOB_PECI_Flag,Timeout_Wait_Put_OOB_Msg);
		}
	}
}

/*
 * 2.8.3 PCH/SoC RTC Time/Date to EC/BMC over eSPI OOB Channel
 * Figure 11: OOB Ch. Request and Response Packet Formats for PCH/SoC RTC Time Data
 *
 *  eSPI Slave to PCH: Request for RTC Time
 *	BYTE[0] : espi cycle type : oob message = 21h					===> ESUCTRL1
 *	BYTE[1] : Tag[3:0] Length[11:8] = 0h							===> ESUCTRL2
 *	BYTE[2] : Length = 04h											===> ESUCTRL3
 *	BYTE[3] : Dest Slave Addr [7:1] = 01h (PCH OOB HW Handler) | 0	===> UPSTREAM_DATA[0]
 *	BYTE[4] : Command Code = 02h (Get_PCH_RTC_Time)					===> UPSTREAM_DATA[1]
 *	BYTE[5] : Byte Count = 01h										===> UPSTREAM_DATA[2]
 *	BYTE[6] : Source Slave Address [7:0] =0Fh (eSPI Slave 0/EC)		===> UPSTREAM_DATA[3]
 *
 *  PCH to eSPI Slave: Response with PCH RTC Time
 *	BYTE[0] : eSPI Cycle Type: OOB Message = 21h					===>
 *	BYTE[1] : Tag[3:0] Length[11:8] = 0h							===>
 *	BYTE[2] : Length[7:0] =0Ch										===> ESOCTRL4
 *	BYTE[3] : Dest Slave Addr [7:0] = 0Eh (eSPI slave 0/EC)			===> PUT_OOB_DATA[0]
 *	BYTE[4] : Command Code = 02h (Get_PCH_RTC_Time)					===> PUT_OOB_DATA[1]
 *	BYTE[5] : 4Byte Count = 09H										===> PUT_OOB_DATA[2]
 *	BYTE[6] : Source Slave Address [7:1] =01h (PCH OOB HW Handler) | 1	===> PUT_OOB_DATA[3]
 *	BYTE[7] : Reserved|DM|HF|DS										===> PUT_OOB_DATA[4]
 *	BYTE[8] : PCH RTC Time: Seconds									===> PUT_OOB_DATA[5]
 *	BYTE[9] : PCH RTC Time: Minutes									===> PUT_OOB_DATA[6]
 *	BYTE[10] : PCH RTC Time: Hours									===> PUT_OOB_DATA[7]
 *	BYTE[11] : PCH RTC Time: Day of Week							===> PUT_OOB_DATA[8]
 *	BYTE[12] : PCH RTC Time: Day of Month							===> PUT_OOB_DATA[9]
 *	BYTE[13] : PCH RTC Time: Month									===> PUT_OOB_DATA[10]
 *	BYTE[14] : PCH RTC Time: Year									===> PUT_OOB_DATA[11]
 */

/*
 * Get RTC time from eSPI OOB channel
 */
void Get_OOB_RTC_Time(void)
{
	UINT8    xOOB_PacketMaxLength = 12;

	if ((SystemNotS0) || (IS_MASK_SET(u8OOB_PECI_Flag,Timeout_Wait_Put_OOB_Msg))
			|| (IS_MASK_CLEAR(VWIDX3,F_IDX3_PLTRST)))
	{
		/* Wait chipset active and previous PUT_OOB complete  */
		return;
	}

	Tmp_XPntr = (UINT8 *)eSPI_RTC_DATA;
	ESOCTRL0 = PUT_OOB_Status;
	ESUCTRL0 = Upstream_EN|Upstream_Channe_Disable|Upstream_Done;	/* set upstream enable */
	ESUCTRL1 = OOB_Message;			/* cycle type */
	ESUCTRL2 = OOB_MESSAGE_TAG+0;
	ESUCTRL3 = 0x04;				/* Length */
	UPSTREAM_DATA[0] = 0x02;		/* Dest Slave Addr [7:1] = 01h (PCH OOB HW Handler) | 0 */
	UPSTREAM_DATA[1] = 0x02;		/* Command Code = 02h (Get_PCH_RTC_Time) */
	UPSTREAM_DATA[2] = 0x01;		/* Byte Count = 01h */
	UPSTREAM_DATA[3] = 0x0F;		/* Source Slave Address [7:0] =0Fh (eSPI Slave 0/EC) */
	ESUCTRL0 |= Upstream_EN;		/* set upstream enable */
	ESUCTRL0 |= Upstream_GO;		/* set upstream go */

	/* Check upstream done */
	if (!OOB_Check_Upstream_Done())
	{
		return;
	}

	/* Check oob status */
	if (!OOB_Check_OOB_Status())
	{
		return;
	}

	/* Store Put_OOB Length to xOOB_PacketLength */
	ITempB01 = ESOCTRL4;

	//xOOB_PacketLength = ITempB01;
	if (ITempB01 > xOOB_PacketMaxLength)
	{
		ITempB01 = xOOB_PacketMaxLength;
	}

	ITempB02 = 0;

	while (ITempB01 > 0)
	{
		/* Read OOB return data */
		*Tmp_XPntr = PUT_OOB_DATA[ITempB02];
		ITempB02++;
		Tmp_XPntr++;
		ITempB01--;
	}

	// length = ESOCTRL4
	//PUT_OOB_DATA[0] =  Dest Slave Addr [7:0] = 0Eh (eSPI slave 0/EC)
	//PUT_OOB_DATA[1] =  Command Code = 02h (Get_PCH_RTC_Time)
	//PUT_OOB_DATA[2] =  4Byte Count = 09H
	//PUT_OOB_DATA[3] =  Source Slave Address [7:1] =01h (PCH OOB HW Handler) | 1
	//PUT_OOB_DATA[4] =  Reserved|DM|HF|DS
	//PUT_OOB_DATA[5] =  PCH RTC Time: Seconds
	//PUT_OOB_DATA[6] =  PCH RTC Time: Minutes
	//PUT_OOB_DATA[7] =  PCH RTC Time: Hours
	//PUT_OOB_DATA[8] =  PCH RTC Time: Day of Week
	//PUT_OOB_DATA[9] =  PCH RTC Time: Day of Month
	//PUT_OOB_DATA[10] = PCH RTC Time: Month
	//PUT_OOB_DATA[11] = PCH RTC Time: Year
}

/*
 * 2.8.2 PCH/SoC Temperature Data to EC over eSPI OOB Channel
 * Figure 10: OOB Ch. Request and Response Packet Formats for PCH/SoC Temperature
 *
 *   eSPI Slave to PCH: Request for PCH Temperature
 *	BYTE[0] : eSPI Cycle Type: OOB Message = 21h					===> ESUCTRL1
 *	BYTE[1] : Tag[3:0] Length[11:8] = 0h							===> ESUCTRL2
 *	BYTE[2] : Length[7:0] =4										===> ESUCTRL3
 *	BYTE[3] : Dest Slave Addr [7:1] = 01h (PCH OOB HW Handler) | 0	===> UPSTREAM_DATA[0]
 *	BYTE[4] : Command Code = 01h (Get_PCH_Temp)						===> UPSTREAM_DATA[1]
 *	BYTE[5] : Byte Count = 01h										===> UPSTREAM_DATA[2]
 *	BYTE[6] : Source Slave Address [7:1] =07h (eSPI Slave 0/EC) | 1	===> UPSTREAM_DATA[3]
 *
 *
 *   PCH to eSPI Slave: Response with PCH Temperature
 *	BYTE[0] : eSPI Cycle Type: OOB Message = 21h			===>
 *	BYTE[1] : Tag[3:0] Length[11:8] = 0h					===>
 *	BYTE[2] : Length[7:0] =05h								===> ESOCTRL4
 *	BYTE[3] : Dest Slave Addr [7:1] = 0Eh (eSPI slave 0/EC)	===> PUT_OOB_DATA[0]
 *	BYTE[4] : Command Code = 01h (Get_PCH_Temp)				===> PUT_OOB_DATA[1]
 *	BYTE[5] : Byte Count = 02h								===> PUT_OOB_DATA[2]
 *	BYTE[6] : Source Slave Address [7:1] = 01h | 1			===> PUT_OOB_DATA[3]
 *	BYTE[7] : PCH Temerature Data[7:0]						===> PUT_OOB_DATA[4]
 */

/*
 * Get PCH Temperature from eSPI OOB
 */
void Get_OOB_PCH_Temperature(void)
{
	UINT8 xOOB_PacketMaxLength = 16;

	if ((IS_MASK_SET(u8OOB_PECI_Flag,Timeout_Wait_Put_OOB_Msg))
			|| (IS_MASK_CLEAR(VWIDX3,F_IDX3_PLTRST)))
	{
		/* Wait chipset active and previous PUT_OOB complete  */
		return;
	}

	ESOCTRL0 = PUT_OOB_Status;
	ESUCTRL0 = Upstream_EN|Upstream_Channe_Disable|Upstream_Done;	 /* set upstream enable */
	/* OOB Ch. Request and Response Packet Formats for PCH/SoC Temperature */
	ESUCTRL1 = OOB_Message; 		/* cycle type */
	ESUCTRL2 = OOB_MESSAGE_TAG+0;	/*  */
	ESUCTRL3 = 0x04;				/* Length */
	UPSTREAM_DATA[0] = 0x02;		/* Dest Slave Addr [7:1] = 01h (PCH OOB HW Handler) | 0 */
	UPSTREAM_DATA[1] = 0x01;		/* Command Code = 01h (Get_PCH_Temp) */
	UPSTREAM_DATA[2] = 0x01;		/* Byte Count = 01h */
	UPSTREAM_DATA[3] = 0x0F;		/* Source Slave Address [7:0] =0Fh (eSPI Slave 0/EC) */
	ESUCTRL0 |= Upstream_EN;		/* set upstream enable */
	ESUCTRL0 |= Upstream_GO;		/* set upstream go */

	/* Check upstream done */
	if (!OOB_Check_Upstream_Done())
	{
		return;
	}

	/* Check upstream done */
	if (!OOB_Check_OOB_Status())
	{
		return;
	}

	/* Store Put_OOB Length to xOOB_PacketLength */
	ITempB01 = ESOCTRL4;

	//xOOB_PacketLength = ITempB01;
	if (ITempB01 > xOOB_PacketMaxLength)
	{
		ITempB01 = xOOB_PacketMaxLength;
	}

	/*  length = ESOCTRL4 */
	/* [0] Dest Slave Addr [7:0] = 0Eh (eSPI slave 0/EC) */
	/* [1] Command Code = 01h (Get_PCH_Temp) */
	/* [2] Byte Count = 01h */
	/* [3] Source Slave Address [7:1] =01h (PCH OOB HW Handler) */
	/* [4] PCH Temperature Data */
	//xOOB_PCH_Temperature = PUT_OOB_DATA[4];
	/* Write clear for next OOB receive */
	ESOCTRL0 = PUT_OOB_Status;
}

/*
 * 2.13.2  PECI over eSPI Packet Format
 * Figure 2-15. eSPI PECI Command Format
 *	BYTE[0] : eSPI Cycle Type: OOB Message = 21h				===> ESUCTRL1
 *	BYTE[1] : Tag[3:0] Length[11:8] = 0h						===> ESUCTRL2
 *	BYTE[2] : Length[7:0] =N+3									===> ESUCTRL3
 *	BYTE[3] : Dest Slave Addr [7:1] = 10h (PCH)					===> UPSTREAM_DATA[0]
 *	BYTE[4] : Command Code = 01h (PECI Command)					===> UPSTREAM_DATA[1]
 *	BYTE[5] : Byte Count = N									===> UPSTREAM_DATA[2]
 *	BYTE[6] : Source Slave Address [7:1] =07h (eSPI Slave 0/EC)	===> UPSTREAM_DATA[3]
 *	BYTE[7] : PECI Target Address
 *	BYTE[8] : Write Length
 *	BYTE[9] : Read Length
 *	BYTE[10] : 1 st  Data (Command)
 *	BYTE[11] : 2 nd  Data
 *	...
 *	BYTE[N+5] : Last Data
 *
 *
 * Figure 2-16. eSPI PECI Response Format
 *	BYTE[0] : eSPI Cycle Type: OOB Message = 21h			===>
 *	BYTE[1] : Tag[3:0] Length[11:8] = 0h					===>
 *	BYTE[2] : Length[7:0] =M+3								===> ESOCTRL4
 *	BYTE[3] : Dest Slave Addr [7:1] = 07h (eSPI slave 0/EC)	===> PUT_OOB_DATA[0]
 *	BYTE[4] : Command Code = 01h (PECI Command) 			===> PUT_OOB_DATA[1]
 *	BYTE[5] : Byte Count = M								===> PUT_OOB_DATA[2]
 *	BYTE[6] : Source Slave Address [7:1] =10h (PCH)			===> PUT_OOB_DATA[3]
 *	BYTE[7] : PECI Response/Error Status					===> PUT_OOB_DATA[4]
 *	BYTE[8] : 1 st  Data  (optionally PECI Completion Code)	===> PUT_OOB_DATA[5]
 *	BYTE[9] : 2 nd  Data									===> PUT_OOB_DATA[6]
 *	...
 *	BYTEN+5:Last Data
 */

/*
 * Get CPU Temperature from eSPI OOB channel
 */
UINT8 OOB_PECI_GetTemp(UINT8 addr, UINT8 *ReadData, UINT8 Domain, UINT8 ReadLen, UINT8 WriteLen)
{
	if ((IS_MASK_SET(u8OOB_PECI_Flag,Timeout_Wait_Put_OOB_Msg))
			|| (IS_MASK_CLEAR(VWIDX3,F_IDX3_PLTRST)))
	{
		/* Wait chipset active and previous PUT_OOB complete  */
		return 0;
	}

	ESOCTRL0 = PUT_OOB_Status;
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
	ESUCTRL0 |= Upstream_EN;		/* set upstream enable */
	ESUCTRL0 |= Upstream_GO;		/* set upstream go */

	/* Check upstream done */
	if (!OOB_Check_Upstream_Done())
	{
		return FALSE;
	}

	/* Check upstream done */
	if (!OOB_Check_OOB_Status())
	{
		return FALSE;
	}

	/* Store Put_OOB Length to xOOB_PacketLength */
	ITempB01 = ESOCTRL4;
	PECI_CompleteCode = PUT_OOB_DATA[4];

	if (ITempB01 > ReadLen+5)
	{
		ITempB01 = ReadLen+5;
	}

	for (ITempB02 = 5 ; ITempB02 < ITempB01; ITempB02++)
	{
		*ReadData = PUT_OOB_DATA[ITempB02];
		ReadData++;
	}

	ESOCTRL0 = PUT_OOB_Status;  /* Write clear for next OOB receive */

	if (IS_MASK_SET(PECI_CompleteCode,BIT7))
	{
		u8OOB_PECICompletionCodeFail++;
		return FALSE;
	}

	return TRUE;
#if 0

	while (ITempB01 > 0)
	{
		/* Read OOB return data */
		*Tmp_XPntr = PUT_OOB_DATA[ITempB02];
		ITempB02++;
		Tmp_XPntr++;
		ITempB01--;
	}

	xOOB_PECI_Temper[0] = PECI_ReadBuffer[5];
	xOOB_PECI_Temper[1] = PECI_ReadBuffer[6];
	ITempW01 = (UINT16)(xOOB_PECI_Temper[1] << 8) + xOOB_PECI_Temper[0];
	ITempW01 = (~ITempW01) + 1;     /* 2's complement */
	ITempB05 = ITempW01 >> 6;       /* 1/64 degrees centigrade */

	if (xOOB_PECI_Tj_max == 0)
	{
		xOOB_PECI_CPU_T = 100 - ITempB05;
	}
	else
	{
		if ((ITempB05 & 0x80) == 0x00)
		{
			xOOB_PECI_CPU_T = xOOB_PECI_Tj_max - ITempB05;
		}
		else
		{
			ITempB05 = (~ITempB05);
			xOOB_PECI_CPU_T = xOOB_PECI_Tj_max + ITempB05;
		}
	}

#endif
}

/*
 * Read PCI package value from eSPI OOB channel
 */
UINT8 OOB_PECI_RdPkgConfig(UINT8 addr, UINT8 *ReadData,
						   UINT8 Domain, UINT8 Retry, UINT8 Index, UINT8 LSB,
						   UINT8 MSB, UINT8 ReadLen, UINT8 WriteLen)
{
	if ((IS_MASK_SET(u8OOB_PECI_Flag,Timeout_Wait_Put_OOB_Msg))
			|| (IS_MASK_CLEAR(VWIDX3,F_IDX3_PLTRST)))
	{
		/* Wait chipset active and previous PUT_OOB complete  */
		return 0;
	}

	ESOCTRL0 = PUT_OOB_Status;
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
	ESUCTRL0 |= Upstream_EN;    /* set upstream enable */
	ESUCTRL0 |= Upstream_GO;    /* set upstream go */

	/* Check upstream done */
	if (!OOB_Check_Upstream_Done())
	{
		return FALSE;
	}

	/* Check upstream done */
	if (!OOB_Check_OOB_Status())
	{
		return FALSE;
	}

	/* Store Put_OOB Length to xOOB_PacketLength */
	ITempB02 = ESOCTRL4;

	//xOOB_PacketLength = ITempB01;
	if (ITempB02 > (ReadLen+5))
	{
		ITempB02 = ReadLen+5;
	}

	for (ITempB01 = 5 ; ITempB01 < ITempB02; ITempB01++)
	{
		if (ITempB01 == 5)
		{
			PECI_CompleteCode = PUT_OOB_DATA[ITempB01];
		}
		else
		{
			*ReadData = PUT_OOB_DATA[ITempB01];
			ReadData++;
		}
	}

	ESOCTRL0 = PUT_OOB_Status;  /* Write clear for next OOB receive */

	//xOOB_DataCounter++;
	if (IS_MASK_SET(PECI_CompleteCode,BIT7))
	{
		u8OOB_PECICompletionCodeFail++;
		return FALSE;
	}

	return TRUE;
}

/*
 * Write PECI packkage value from eSPI OOB channel
 */
UINT8 OOB_PECI_WrPkgConfig(UINT8 addr, UINT8 *WriteData,
						   UINT8 Domain, UINT8 Retry, UINT8 Index, UINT8 LSB,
						   UINT8 MSB, UINT8 ReadLen, UINT8 WriteLen)
{
	if ((IS_MASK_SET(u8OOB_PECI_Flag,Timeout_Wait_Put_OOB_Msg))
			|| (IS_MASK_CLEAR(VWIDX3,F_IDX3_PLTRST)))
	{
		/* Wait chipset active and previous PUT_OOB complete  */
		return 0;
	}

	ESOCTRL0 = PUT_OOB_Status;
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

	//UPSTREAM_DATA[ITempB02] = 0xAA;	// dummy AWFCS
	ESUCTRL0 |= Upstream_EN;    /* set upstream enable */
	ESUCTRL0 |= Upstream_GO;    /* set upstream go */

	/* Check upstream done */
	if (!OOB_Check_Upstream_Done())
	{
		return FALSE;
	}

	/* Check upstream done */
	if (!OOB_Check_OOB_Status())
	{
		return FALSE;
	}

	PECI_CompleteCode = PUT_OOB_DATA[4];
	ESOCTRL0 = PUT_OOB_Status;  /* Write clear for next OOB receive */

	//xOOB_DataCounter++;
	if (IS_MASK_SET(PECI_CompleteCode,BIT7))
	{
		u8OOB_PECICompletionCodeFail ++;
		return FALSE;
	}

	return TRUE;
}
#endif

#if (ESPI_INTERFACE_SUPPORT)
/*
 * @subroutine - EC_ACK_eSPI_Reset
 * @function - EC_ACK_eSPI_Reset
 * @upstream - By call
 * @input    - None
 * @return   - None
 * @note     -
 * Peripheral channel is reset when eSPI Host Bridge is reset by Platform
 * Reset (PLTRST#). Prior to PLTRST# assertion, eSPI master and slave complete
 * the HOST_RST_WARN and HOST_RST_ACK Virtual Wires handshake. After sending
 * the HOST_RST_ACK, eSPI slave must not send any Peripheral channel
 * transaction, nor any host domain Virtual Wires (i.e. Virtual Wires reset
 * by PLTRST#) such as SMI#, SCI#, RCIN# or IRQ. Until PLTRST# is
 * non-assertion, no transaction shall occur on eSPI peripheral channel and
 * no host domain Virtual Wires shall be sent from eSPI master or slave.
 * eSPI peripheral channel is enabled by default after PLTRST# non-assertion.
 */

/*
 * Completed eSPI OOB channel
 */
void EC_Completed_eSPI_Boot(void)
{
	if (VWIDX5!= (F_IDX5_SLAVE_BOOT_LOAD_STATUS_VALID +
				  F_IDX5_SLAVE_BOOT_LOAD_DONE_VALID +
				  F_IDX5_SLAVE_BOOT_LOAD_STATUS +
				  F_IDX5_SLAVE_BOOT_LOAD_DONE))
	{
		if (IS_MASK_SET(EC310F, F_VW_CHN_ENABLE))
		{
			if (IS_MASK_SET(EC310F, F_VW_CHN_READY))
			{
				VWIDX5 = (F_IDX5_SLAVE_BOOT_LOAD_STATUS_VALID +
						  F_IDX5_SLAVE_BOOT_LOAD_DONE_VALID +
						  F_IDX5_SLAVE_BOOT_LOAD_STATUS +
						  F_IDX5_SLAVE_BOOT_LOAD_DONE);
			}
		}
	}

	/*
	 * Configure SUS_WARN pin
	 */
	if (IS_MASK_SET(VWIDX41, F_IDX41_SUS_WARN))
	{
		if (IS_MASK_SET(VWIDX41, F_IDX41_VALID))
		{
			VWIDX40 |= F_IDX40_SUSACK + F_IDX40_VALID;
		}
	}
}

/*
 * Configure PCH WARN and return ACK if WARN
 */
void EC_ACK_eSPI_Reset(void)
{
	if (IS_MASK_SET(VWIDX7, F_IDX7_HOST_RST_WARN))
	{
		VWIDX6 |= (F_IDX6_HOST_RST_ACK_VALID+ F_IDX6_HOST_RST_ACK);
	}

	if (IS_MASK_SET(VWIDX3, F_IDX3_OOB_RST_WARN))
	{
		VWIDX4 = (F_IDX4_OOB_RST_ACK_VALID+F_IDX4_OOB_RST_ACK);
	}

	EC_Completed_eSPI_Boot();
}

/*
 *
 */
BYTE PF_INIT_PMIO(void)
{
	VWIDX4 = (F_IDX4_PME_VALID +
			  F_IDX4_WAKE_VALID +
			  F_IDX4_PME +
			  F_IDX4_WAKE);
	//VWIDX2 = 0x70;
	return 0;
}

#if (0)
/*
 *
 */
void EC_ACK_eSPI_SUS_WARN(void)
{
	if (IS_MASK_SET(REG_32A6, BIT3))
	{
		VWIDX40 = (F_IDX40_VALID + F_IDX40_SUSACK);
		REG_32A6 = 0x0F;
	}
}

/*
 *
 */
BYTE EC_Chk_eSPI_BootLoad(void)
{
	BYTE ret = 0;

	if (IS_MASK_SET(VWREG_0F, F_VW_CHN_ENABLE))
	{
		if (IS_MASK_SET(VWREG_0F, F_VW_CHN_READY))
		{
			VWIDX5 = (F_IDX5_SLAVE_BOOT_LOAD_STATUS_VALID +
					  F_IDX5_SLAVE_BOOT_LOAD_DONE_VALID +
					  F_IDX5_SLAVE_BOOT_LOAD_STATUS +
					  F_IDX5_SLAVE_BOOT_LOAD_DONE);
			ret++;
			SET_MASK(u8ESPI_Status,VM_BOOT_DONE);
		}
	}

	if (IS_MASK_SET(VWIDX41, F_IDX41_SUS_WARN))
	{
		if (IS_MASK_SET(VWIDX41, F_IDX41_VALID))
		{
			VWIDX40 |= F_IDX40_SUSACK + F_IDX40_VALID;
			ret++;
		}
	}

	if (ret == 2)
	{
		return 1;
	}

	return 0;
}
#endif

/*
 * Check eSPI Platform Reset
 * ESPI status remain time ~ 10 ms
 */
void EC_Chk_eSPI_Pltrst(void)
{
	if (IS_MASK_CLEAR(VWIDX3,F_IDX3_PLTRST))
	{
		if (IS_MASK_CLEAR(u8ESPI_Status,VM_PLTRST_LOW))
		{
			SET_MASK(u8ESPI_Status,VM_PLTRST_LOW);
		}
	}
	else
	{
		if (IS_MASK_SET(u8ESPI_Status,VM_PLTRST_LOW))
		{
			CLEAR_MASK(u8ESPI_Status,VM_PLTRST_LOW);
			SET_MASK(u8EVT_Status1,LPCReset);
		}
	}
}
#endif

