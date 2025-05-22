/*----------------------------------------------------------------------------
 * Filename: BBK_Main.C  For Chipset: ITE.IT85XX
 *
 * Function: Boot block main function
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

extern char __bbk_ramcode_begin1;
#define GET_BBK_RAMCODE_START_ADDRESS     ((unsigned long)&__bbk_ramcode_begin1)

extern char __bbk_ramcode_begin2;
#define GET_BBK_RAMCODE_START_ADDRESS2     ((unsigned long)&__bbk_ramcode_begin2)

void OEM_BOOTBLOCK BBK_Direct_Map_Core_Flash1(void)
{
#ifdef EC_INDIRECT_FOLLOW
	BBK_CacheDma(0, GET_BBK_RAMCODE_START_ADDRESS);
#endif
}

void OEM_BOOTBLOCK BBK_Direct_Map_Core_Flash2(void)
{
#ifdef EC_INDIRECT_FOLLOW
	BBK_CacheDma(0, GET_BBK_RAMCODE_START_ADDRESS2);
#endif
}


#ifdef BBK_PROTECT_SUPPORT

#ifdef EC_INDIRECT_FOLLOW
__attribute__((optimize("O0")))
void OEM_BBKFLASH2 spi_indirect_entry(void)
{
	ECINDAR3 = EC_Indirect_Selection;
	ECINDAR2 = 0xFF;
	ECINDAR0 = 0x00;				// FFFFExx = 0xFF
}

__attribute__((optimize("O0")))
static void OEM_BBKFLASH2 spi_indirect_cmd(unsigned char cmd)
{
	ECINDAR1 = 0xFE;
	ECINDDR = 0xFF; 	// SCE# high level
	ECINDAR1 = 0xFD;
	ECINDDR = cmd;
}

__attribute__((optimize("O0")))
static void OEM_BBKFLASH2 spi_indirect_exit(void)
{
	ECINDAR3 = 0x40;		//Exit follow mode
	ECINDAR2 = 0x00;
}

__attribute__((optimize("O0")))
static void OEM_BBKFLASH2 spi_wait(unsigned char and_status,unsigned char expected_value)
{
	while (1)						// waiting spi free
	{
		if ((ECINDDR & and_status) == expected_value)
		{
			break;
		}
	}
}


__attribute__((optimize("O0")))
void OEM_BBKFLASH2 BBK_SPI_Write_Status(void)
{
	spi_indirect_entry();
	spi_indirect_cmd(SPICmd_ReadStatus);
	spi_wait(SPIStatus_BUSY,0x00);
	spi_indirect_cmd(SPICmd_WREN);

	if (SPIID==SSTID)
	{
		spi_indirect_cmd(SPICmd_EWSR);
	}

	spi_indirect_cmd(SPICmd_WRSR);
	ECINDDR = SPIWriteStatus;		// Write SPIWriteStatus to spi status register
	spi_indirect_cmd(SPICmd_ReadStatus);
	spi_wait(SPIStatus_BUSY,0x00);// waiting spi free
	spi_indirect_exit();
}


__attribute__((optimize("O0")))
void OEM_BBKFLASH1 BBK_SPI_Read_ID(void)
{
	/*Force spi id = ite spi id */
	SPIID = ITE8587;

	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)>CnstFLHCTRL5R_EFlash_Size_256K)
	{
		SPIID = 0xEF;
	}

#if 0
	spi_indirect_entry();
	spi_indirect_cmd(SPICmd_ReadStatus);

	while (1)						// waiting spi free
	{
		if ((ECINDDR&SPIStatus_BUSY)==0x00)
		{
			break;
		}
	}

	spi_indirect_cmd(SPICmd_DeviceID);// Manufacture ID command

	for (SPIIndex=0x00; SPIIndex<4; SPIIndex++)
	{
		SPIIDBuf[SPIIndex] = ECINDDR;
	}

	SPIID = SPIIDBuf[0];
	spi_indirect_cmd(SPICmd_ReadStatus);// Read Status Register

	while (1)						// waiting spi free
	{
		if ((ECINDDR&SPIStatus_BUSY)==0x00)
		{
			break;
		}
	}

	spi_indirect_exit();
#endif
}

__attribute__((optimize("O0")))
void OEM_BBKFLASH1 BBK_SPI_Read_256Bytes(void)
{
	ECINDAR3 = EC_Indirect_Selection;

	if (EC_Indirect_Selection==SPI_selection_internal)	// internal
	{
		ECINDAR3 = 0x40;
	}
	else									// external
	{
		ECINDAR3 = 0x00;
	}

	ECINDAR2 = SPIAddrCycle[0];
	ECINDAR1 = SPIAddrCycle[1];
	ECINDAR0 = SPIAddrCycle[2];
	*SPIDataPointer = ECINDDR;
	SPIIndex = 0x00;

	do
	{
		*SPIDataPointer = ECINDDR;
		SPIIndex++;
		ECINDAR0++;

		if (ECINDAR0 == 0)
		{
			ECINDAR1 ++;

			if (ECINDAR1 == 0)
			{
				ECINDAR2 ++;
			}
		}

		SPIDataPointer++;
	}
	while (SPIIndex!=0x00); 				// Send 256 bytes

	ECINDAR3 = 0x40;
}

__attribute__((optimize("O0")))
void OEM_BBKFLASH2 BBK_SPI_Write_Enable_ctrl(int Ctrl)
{
	spi_indirect_entry();
	spi_indirect_cmd(SPICmd_ReadStatus);
	spi_wait(SPIStatus_BUSY,0x00);	// waiting spi free

	if (Ctrl)
	{
		spi_indirect_cmd(SPICmd_WREN);
	}
	else
	{
		spi_indirect_cmd(SPICmd_WRDI);
	}

	if (Ctrl)
	{
		if (SPIID==SSTID)
		{
			spi_indirect_cmd(SPICmd_EWSR);
		}
	}

	spi_indirect_cmd(SPICmd_ReadStatus);

	if (Ctrl)
	{
		spi_wait((SPIStatus_WEL+SPIStatus_BUSY),SPIStatus_WEL);
	}
	else
	{
		spi_wait((SPIStatus_WEL+SPIStatus_BUSY),0x00);
	}

	spi_indirect_exit();
}




__attribute__((optimize("O0")))
void OEM_BBKFLASH2 BBK_SPI_Erase(void)
{
	spi_indirect_entry();
	spi_indirect_cmd(SPICmd_ReadStatus);
	spi_wait((SPIStatus_WEL+SPIStatus_BUSY),SPIStatus_WEL);
	spi_indirect_cmd(SPIAEraseCmd);

	for (SPIIndex=0x00; SPIIndex<3; SPIIndex++)
	{
		ECINDDR = SPIAddrCycle[SPIIndex];	 // Send address cycle
	}

	spi_indirect_cmd(SPICmd_ReadStatus);
	spi_wait(SPIStatus_BUSY,0x00);	// waiting spi free
	spi_indirect_exit();
}





__attribute__((optimize("O0")))
void OEM_BBKFLASH2 BBK_SPI_Write_256Bytes_aai(void)
{
	spi_indirect_entry();
	spi_indirect_cmd(SPICmd_ReadStatus);
	spi_wait(SPIStatus_BUSY,0x00);	// waiting spi free
	spi_indirect_cmd(SPICmd_AAIWordProgram);
	ECINDDR = SPIAddrCycle[0];		// For 256 bytes function limite
	ECINDDR = SPIAddrCycle[1];
	ECINDDR = SPIAddrCycle[2];
	SPIIndex = 0x00;

	do
	{
		ECINDDR = *SPIDataPointer;
		SPIIndex++;
		SPIDataPointer++;

		if ((SPIIndex%2)==0x00)
		{
			spi_indirect_cmd(SPICmd_ReadStatus);
			spi_wait(SPIStatus_BUSY,0x00);	// waiting spi free

			if (SPIIndex!=0x00)
			{
				spi_indirect_cmd(SPICmd_AAIWordProgram);
			}
		}
	}
	while (SPIIndex!=0x00); 				// Send 256 bytes

	spi_indirect_cmd(SPICmd_ReadStatus);
	spi_wait(SPIStatus_BUSY,0x00);	// waiting spi free
	spi_indirect_cmd(SPICmd_WRDI);
	spi_indirect_cmd(SPICmd_ReadStatus);
	spi_wait(SPIStatus_BUSY,0x00);	// waiting spi free
	spi_indirect_exit();
}



void OEM_BBKFLASH2 BBK_SPI_Write_256Bytes_common(void)
{
	spi_indirect_entry();
	spi_indirect_cmd(SPICmd_ReadStatus);
	spi_wait(SPIStatus_BUSY,0x00);	// waiting spi free
	spi_indirect_cmd(SPICmd_BYTEProgram);
	ECINDDR = SPIAddrCycle[0];		// For 256 bytes function limite
	ECINDDR = SPIAddrCycle[1];
	ECINDDR = SPIAddrCycle[2];
	SPIIndex = 0x00;

	do
	{
		ECINDDR = *SPIDataPointer;
		SPIIndex++;
		SPIDataPointer++;
	}
	while (SPIIndex!=0x00); 				// Send 256 bytes

	spi_indirect_cmd(SPICmd_ReadStatus);
	spi_wait(SPIStatus_BUSY,0x00);	// waiting spi free
	spi_indirect_cmd(SPICmd_WRDI);
	spi_indirect_cmd(SPICmd_ReadStatus);
	spi_wait(SPIStatus_BUSY,0x00);	// waiting spi free
	spi_indirect_exit();
}

#endif
#endif

//=============================================================================
unsigned char OEM_BOOTBLOCK BBK_Read_FSPI_Data(unsigned char A2,unsigned char A1,unsigned char A0)
{
	ECINDAR3 = 0x00;
	ECINDAR2 = A2;
	ECINDAR1 = A1;
	ECINDAR0 = A0;
	return ECINDDR;
}

void OEM_BOOTBLOCK BBK_FSPI_3BYTE_Mode(void)
{
	CLEAR_MASK(FLHCTRL6R,FLHCTRL6R_FSPI26AMEN);    // b4@1081h = 0b [3Byte(24bit) Mode] 0b:Legacy 24-bit
	BSRAM80=BBK_Read_FSPI_Data(0x00, 0x00, 0x00);	   // dummy read fspi data
}

void OEM_BOOTBLOCK BBK_FSPI_4BYTE_Mode(void)
{
	SET_MASK(FLHCTRL6R,FLHCTRL6R_FSPI26AMEN);      // b4@1081h = 1b [4Byte(32bit) Mode]
	BSRAM80=BBK_Read_FSPI_Data(0x00, 0x00, 0x00);	   // dummy read fspi data
}

void OEM_BOOTBLOCK BBK_SwMirror(void)
{
#ifdef EC_51366_DW
	UINT32 l_time_out_ms;
	S5_OFF();
	S55V_OFF();
	BBK_DelayXms(100);
	RSMRST_ON();
	BBK_DelayXms(100);
	S5_ON();
	S55V_ON();
	BBK_DelayXms(100);
	FLHCTRL3R = 0x08;
	BBK_FSPI_3BYTE_Mode();
	PWRLED1_PWM();
	SET_MASK(ETWCTRL, EWDSCEN);
	/* External Timer Prescaler Select 1.024 KHz */
	l_time_out_ms = 5000;	// 5sec
	/* Prescaler Register */
	ET1PSR = ETPS_1_024_KHz;
	/* To enable external timer 1 is necessary. */
	ET1CNTLHR = 0xFF;
	ET1CNTLLR = 0xFF;
	/* Select clock after prescaler of the external timer 1 */
	SET_MASK(ETWCFG, (EWDSRC+EWDKEYEN));
	/* External WDT can be stopped by setting EWDSCEN bit */
	SET_MASK(ETWCTRL, EWDSCMS);
	/* External WDT is counting */
	CLEAR_MASK(ETWCTRL, EWDSCEN);
	/* External WDT Counter High */
	EWDCNTHR = (BYTE)(l_time_out_ms>>8);
	/* External WDT Counter Low */
	EWDCNTLR = (BYTE)(l_time_out_ms);
	EWDKEYR = 0x5C; 			// reset counter
	/* m1k module be part of sw mirror application */
	M1KFLHCTRL3 = 0; // Clear b5@10A8h=0b (M1KPHY) & b3@10A8h=0b (M1KRNW)
	/* sw mirror buffer, assign DLM(0x804000) */
	ECReg(EC_Register_Base_Address+0x2046)=0x10;  // 2046h write X, assign to DLM (800000h+X*400h)
	/* start sw mirror */
	FLHCTRL3R=0x08; // b3@2006h=1b, enable FSPI interface
	FLHCTRL3R=0x28; // b5@1063h=1b, start sw mirror code

	/* use infinte loop will never end, avoid other code stop external timer 1 */
	while (1);

#else
	FLHCTRL3R = 0x08;
	FLHCTRL3R = 0x18;				//bit3: enable spi I/F
	ETWCFG=EWDKEYEN;		/* enable external WDT key */
	EWDKEYR=0xFF;				/* external WDT reset */

	while (1);				/* Wait for watch dog time-out */

#endif
}

#if 0
//-----------------------------------------------------------------------------
// The function of loading function to external ram 0x600 ~ 0x6FF
//-----------------------------------------------------------------------------
void OEM_BOOTBLOCK BBK_LoadSPIFucnToRam(FUNCT_PTR_V_V funcpoint)
{
	Tmp_XPntr = 0x600;
	Tmp_code_pointer = funcpoint;
	ITempB01 = 0x00;

	do
	{
		*Tmp_XPntr = *Tmp_code_pointer;
		Tmp_XPntr++;
		Tmp_code_pointer++;
		ITempB01++;
	}
	while (ITempB01!=0x00);
}

//-----------------------------------------------------------------------------
// The function start address always at 0xFE00 (refer to link file)
//-----------------------------------------------------------------------------
void OEM_BOOTBLOCK BBK_Functo_0xFE00(void)
{
}
#endif



#ifdef BBK_CHECKSUM_SUPPORT

//#pragma ot(8, SPEED)
#if (1)
__attribute__((optimize("O0")))
WORD OEM_BBKFLASH1 BBK_CalculateChkSumbyIndirect(ulong_32 p_start_addr, ulong_32 p_end_addr, ulong_32 p_checksum_H, ulong_32 p_checksum_L)
{
	WORD l_checksum;
	WORD l_original_checksum;
	const unsigned char *edata = (const unsigned char *)(p_start_addr);
	const unsigned char *chkh = (const unsigned char *)(p_checksum_H);
	const unsigned char *chkl = (const unsigned char *)(p_checksum_L);
	ulong_32 total_byte_cnt = p_end_addr-p_start_addr+1;
	ulong_32 i;
	l_checksum = 0;
	l_original_checksum = ((*chkh)<<8)+(*chkl);
	i = 0;

	do
	{
		l_checksum += edata[i];
		i++;
	}
	while (--total_byte_cnt);

	l_original_checksum = l_original_checksum-l_checksum;
	return (l_original_checksum);
}

#else

__attribute__((optimize("O0")))
WORD OEM_BBKFLASH1 BBK_CalculateChkSumbyIndirect(ulong_32 p_start_addr, ulong_32 p_end_addr, ulong_32 p_checksum_H, ulong_32 p_checksum_L)
{
	BYTE S0,S1,S2;
	WORD l_checksum;
	WORD l_original_checksum;
	ulong_32 total_byte_cnt = p_end_addr-p_start_addr+1;
	l_checksum = 0;
	l_original_checksum = 0;
	ECINDAR3 = 0x40; // e-flsah
	ECINDAR2 = (p_checksum_H >> 16) & 0xFF;
	ECINDAR1 = (p_checksum_H >> 8) & 0xFF;
	ECINDAR0 = (p_checksum_H) & 0xFF;
	l_original_checksum = ECINDDR<<8;
	//ECINDAR2 = (p_checksum_L >> 16) & 0xFF;
	//ECINDAR1 = (p_checksum_L >> 8) & 0xFF;
	ECINDAR0 = (p_checksum_L) & 0xFF;
	l_original_checksum += ECINDDR;
	//ECINDAR3 = 0x00;
	// Start Address
	S2 = (p_start_addr >> 16) & 0xFF;
	S1 = (p_start_addr >> 8) & 0xFF;
	S0 = (p_start_addr) & 0xFF;
	// EC indirect read data
	//ECINDAR3 = 0x40; // e-flsah
	ECINDAR2 = S2;
	ECINDAR1 = S1;
	//ECINDAR0 = S0;

	do
	{
		ECINDAR0 = S0;
		l_checksum += ECINDDR;     // Data
		S0++;

		if (S0 == 0)
		{
			S1++;
			ECINDAR1 = S1;

			if (S1 == 0)
			{
				S2++;
				ECINDAR2 = S2;
			}
		}
	}
	while (--total_byte_cnt);

	ECINDAR3 = 0x40;
	ECINDAR2 = 0x00;
	//ITE_DBG01 = l_checksum;
	//ITE_DBG02 = l_original_checksum;
	l_original_checksum = l_original_checksum-l_checksum;
	return (l_original_checksum);
}

#endif

void OEM_BOOTBLOCK BBK_CheckSumFailProcess(void)
{
	BBK_ChangePLLFrequency(PLLFreqSetting01);		/* Change PLL frequency to Setting_01 (18MHz) before SW mirror by ITE's suggestion */
	BBK_SwMirror();
	//BBK_Recovery();
}


#endif
static void OEM_BOOTBLOCK BBK_DisableGlobalInt(void)
{
	//csr_clear(mstatus, MSTATUS_MIE);
	//csr_clear(mie, MIE_MEIE);
	csr_clear(mie, MIE_MEIE);
}

//------------------------------------------------------------------------------
// The function of disable all interrupts
//------------------------------------------------------------------------------
void OEM_BOOTBLOCK BBK_DisableAllInterrupt(void)
{
	//EA = 0;
	BBK_DisableGlobalInt();
}

void OEM_BOOTBLOCK BBK_ChangePLLFrequency(BYTE newsetting)
{
	BYTE ucTemp;
	RSTS &= 0x3F; // Disable eSPI module
	SET_MASK(ESGCTRL2,ESPIIPG);
	ISR19 = 0x80;
	IER19 = 0x80;

	if (newsetting != PLLFREQR)
	{
		PLLCTRL = 0x01;
		PLLFREQR=newsetting;
		ucTemp = PLLCTRL; /* dummy read */
		_cpu_sleep_inst_();
	}

	IER19 = 0x00;
	ISR19 = 0x80;
	RSTS |= 0x40; // Enable eSPI module
}




