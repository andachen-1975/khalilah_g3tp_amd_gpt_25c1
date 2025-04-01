/*
 * ****************************************************************************
 * core_flash.c
 * ****************************************************************************
 */

/*
 * ****************************************************************************
 * Include all header file
 * ****************************************************************************
 */
#include "..\include.h"
#include "oem_include.h"
extern char __Flash_begin;
extern char __Flash_begin2;
extern char __Flash_begin3;
#define GET_RAMCODE_START_ADDRESS 	((unsigned long)&__Flash_begin)
#define GET_RAMCODE_START_ADDRESS2 	((unsigned long)&__Flash_begin2)
#define GET_RAMCODE_START_ADDRESS3 	((unsigned long)&__Flash_begin3)

/**
 * ****************************************************************************
 * To reset immu
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */

BYTE M1K_path_dir(void)
{
	if (EC_Indirect_Selection == 0x4F)
	{
		return DIR_EFLH;
	}
	else
	{
		return DIR_SPI0;
	}
}


/**
 * ****************************************************************************
 * The function of EC flash
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
__attribute__((optimize("O0")))
void CORE_FLASH_CODE2 FlashECCode(void)
{
	RamcodeCmd = 0x00;
	RamcodeSend = 0x00;
	PM1DO = 0x33;		/* ACK */

	while (1)
	{
		if (IS_MASK_SET(KBHISR, IBF))
		{
			RamcodeCmd = KBHIDIR;
			continue;
		}

		if (IS_MASK_CLEAR(PM1STS, P_IBF)) { continue; }

		if (IS_MASK_CLEAR(PM1STS, P_C_D)) { continue; }

		RamcodeCmd = PM1DI;
#ifdef EC_INDIRECT_FOLLOW

		if (RamcodeSend == 1)
		{
			ECINDDR = RamcodeCmd;
			RamcodeSend = 0x00;
			continue;
		}

		if (RamcodeCmd == 0x01)
		{
			//ECINDAR3 = EC_Indirect_Selection;   /* Enter follow mode */
			ECINDAR3 = 0x4F;
			ECINDAR2 = 0xFF;
			ECINDAR1 = 0xFE;
			ECINDAR0 = 0x00;   		/* FFFFExx = 0xFF */
			ECINDDR = 0x00;			/* SCE# high level */
		}
		else if (RamcodeCmd == 0x02)
		{
			/* Send SPI command */
			ECINDAR1 = 0xFD;
			RamcodeSend = 1;
		}
		else if (RamcodeCmd == 0x03)
		{
			/* write byte to spi */
			RamcodeSend = 1;
		}
		else if (RamcodeCmd == 0x04)
		{
			/* while(IS_MASK_SET(PM1STS,P_OBF)); */
			PM1DO = ECINDDR;			/* Read byte from spi */
		}
		else if (RamcodeCmd == 0x05)
		{
			//ECINDAR3 = 0x00;     	/* Exit follow mode */
			ECINDAR3 = 0x40;     	/* Exit follow mode */
			ECINDAR2 = 0x00;
		}

#endif
#if 0	// no support jump main
		else if (RamcodeCmd == 0xFC)
		{
			WinFlashMark = 0x33;
			break;
		}

#endif
#ifndef EC_INDIRECT_FOLLOW

		if (RamcodeCmd==0xFB)
		{
			if (RamCodePort==0x66)
			{
				PM1DO = ((M1K_DLMBase&0xFC00)>>8);    // Read M1K buffer offset
			}
		}

#endif
		//else if (RamcodeCmd==0xFD)
		//{
		//	ETWCFG=EWDKEYEN;		/* enable external WDT key */
		//	EWDKEYR=0xFF;				/* external WDT reset */
		//	while (1);				/* Wait for watch dog time-out */
		//}
		else if (RamcodeCmd == 0xFE)
		{
			BRAM[63]=0x55;
			ETWCFG = EWDKEYEN;  	  /* enable external WDT key */
			EWDKEYR = 0xFF;         /* external WDT reset */

			while (1);				/* Wait for watch dog time-out */
		}
	}

	/*
	 * for(RamcodeCmd=0x00; RamcodeCmd<DM_MAX_NUM; RamcodeCmd++)
	 * {
	 *   dm_set_segment_invalid(RamcodeCmd);
	 * }
	 */
	RamcodeCmd = 0x00;
	/* reset immu */
	//Reset_Immu_Tag_Sram();
	/* immu_reset_ext(); */
#if 0	// no support jump main
	main();                         /* return to main */
#endif
}

/**
 * ****************************************************************************
 * The function for flash utility
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void ITE_Flash_Utility(void)
{
	DisableAllInterrupt();  /* Disable all interrupt */
	ec_select_internal_spi();
#if (EC_EXTWD_SUPPORT)
	DisableExternalWDT();
#endif
	Direct_Map_Core_Flash2();
	FlashECCode();
}

/**
 * ****************************************************************************
 * EC-indirect fast read.
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
#ifdef EC_INDIRECT_FOLLOW
void ECIndirectFastRead(BYTE add2, BYTE add1, BYTE add0, BYTE selection,
						WORD length, BYTE *bufferindex)
{
	//
	// function direct map
	//
	BYTE ECINDAR3_Store;
	BYTE FLHCTRL3R_Store;
	ECINDAR3_Store = ECINDAR3;
	FLHCTRL3R_Store = FLHCTRL3R;

	if (selection == SPI_selection_internal ||
			selection == SPI_selection_external)
	{
		if (selection == SPI_selection_internal)   // internal
		{
			ECINDAR3 = 0x40;
		}
		else     // external
		{
			ECINDAR3 = 0x00;
			CLEAR_MASK(FLHCTRL3R, BIT0);
		}

		ECINDAR2 = add2; // start address
		ECINDAR1 = add1;
		ECINDAR0 = add0;

		while (length)
		{
			ECINDAR2 = add2; // start address
			ECINDAR1 = add1;
			ECINDAR0 = add0;
			*bufferindex = ECINDDR;

			if (++add0 == 0x00)
			{
				if (++add1 == 0x00)
				{
					add2++;
				}
			}

			bufferindex++; // external ram pointer ++
			length--;
		}

		ECINDAR3 = ECINDAR3_Store;
		FLHCTRL3R = FLHCTRL3R_Store;
	}
}
#endif
/**
 * ****************************************************************************
 *
 *
 * @return
 *
 * @parameter
 * selection, SPI_selection_internal | SPI_selection_external
 *
 * @note
 *
 * ****************************************************************************
 */
void Init_EC_Indirect_Selection(BYTE selection)
{
	if (selection == SPI_selection_internal)   /* Internal */
	{
		EC_Indirect_Selection = 0x4F;
	}
	else     /* external */
	{
		EC_Indirect_Selection = 0x0F;
	}
}

/**
 * ****************************************************************************
 * The function of direct map
 *
 * @return
 *
 * @parameter
 * sramnum, only use [0].
 * addr, 4K boundary.
 * option, 1 valid, enabke. 0 invalid, disable.
 *
 * @note
 *
 * ****************************************************************************
 */
void CacheDma(BYTE sramnum, DWORD addr, BYTE option)
{
#ifdef EC_INDIRECT_FOLLOW
	// enable Written scratch
	SCRA0H |= 0x80;
	// set address
	SCRA0L = 0x00;
	SCRA0M = (unsigned char)((addr & 0x0000FC00) >> 8);
	SCRA0H = 0x00;
#endif
}

void  DisableCacheDma(void)
{
#ifdef EC_INDIRECT_FOLLOW
	SCRA0H = 0x0F;
#endif
}

/**
 * ****************************************************************************
 *
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */

void Direct_Map_Core_Flash(void)
{
#if DEF_DIRECT_MAPPING_CORE_FLASH_SECTION
	CacheDma(0, GET_RAMCODE_START_ADDRESS, 1);
#endif
}

void Direct_Map_Core_Flash2(void)
{
#if DEF_DIRECT_MAPPING_CORE_FLASH_SECTION
	CacheDma(0, GET_RAMCODE_START_ADDRESS2, 1);
#endif
}

void Direct_Map_Core_Flash3(void)
{
#if DEF_DIRECT_MAPPING_CORE_FLASH_SECTION
	CacheDma(0, GET_RAMCODE_START_ADDRESS3, 1);
#endif
}


#ifdef EC_INDIRECT_FOLLOW


//*****************************************************************************
void CORE_FLASH_CODE enter_follow_mode(void)
{
	ECINDAR3 = EC_Indirect_Selection;
	ECINDAR2 = 0xFF;
	ECINDAR0 = 0x00; // FFFFExx = 0xFF
	ECINDAR1 = 0xFE;
	ECINDDR = 0xFF; // SCE# high level
}

//*****************************************************************************
void CORE_FLASH_CODE exit_follow_mode(void)
{
	//ECINDAR3 = EC_Indirect_Selection & 0xF0; // Exit follow mode
	ECINDAR3 = 0x40; // Exit follow mode
	ECINDAR2 = 0x00; // For 256 bytes function limite
}

//*****************************************************************************
void CORE_FLASH_CODE spi_cmd(unsigned char Cmd)
{
	ECINDAR1 = 0xFE;
	ECINDDR = 0xFF; // SCE# high level
	ECINDAR1 = 0xFD;
	ECINDDR = Cmd; // SPI command
}

//*****************************************************************************
void CORE_FLASH_CODE spi_wait(unsigned char and_status,unsigned char expected_value)
{
	while (1)   // waiting spi free
	{
		if ((ECINDDR & and_status) == expected_value)
		{
			break;
		}
	}
}

//*****************************************************************************
void CORE_FLASH_CODE spi_write_enable_disable(unsigned char Ctrl)
{
	enter_follow_mode();
	spi_cmd(SPICmd_ReadStatus); // Read Status Register
	spi_wait(SPIStatus_BUSY,0x00);

	if (Ctrl)
	{
		spi_cmd(SPICmd_WREN); // Write enable
	}
	else
	{
		spi_cmd(SPICmd_WRDI); // Write disable
	}

	if (Ctrl)
	{
		if (SPIID == SSTID)
		{
			spi_cmd(SPICmd_EWSR); // Enable Write Status Register
		}
	}

	spi_cmd(SPICmd_ReadStatus); // Read Status Register

	if (Ctrl)
	{
		spi_wait((SPIStatus_WEL + SPIStatus_BUSY),SPIStatus_WEL);
	}
	else
	{
		spi_wait((SPIStatus_WEL + SPIStatus_BUSY),0x00);
	}

	exit_follow_mode();
}

//*****************************************************************************
void CORE_FLASH_CODE spi_write_status(unsigned char status)
{
	enter_follow_mode();
	spi_cmd(SPICmd_ReadStatus); // Read Status Register
	spi_wait(SPIStatus_BUSY,0x00);
	spi_cmd(SPICmd_WREN); // Write enable

	if (SPIID == SSTID)
	{
		spi_cmd(SPICmd_EWSR); // Enable Write Status Register
	}

	spi_cmd(SPICmd_WRSR); // Enable Write Status Register
	ECINDDR = SPIWriteStatus;       // Write SPIWriteStatus to spi status register
	ECINDDR = 0x02;					// status 2 byte mode.
	spi_cmd(SPICmd_ReadStatus); // Enable Write Status Register
	spi_wait(SPIStatus_BUSY,0x00);
	exit_follow_mode();
}


//*****************************************************************************

void CORE_FLASH_CODE spi_erase(unsigned char ucSPIEraseCmd, unsigned long ulSPIAddress)
{
	enter_follow_mode();
	spi_cmd(SPICmd_ReadStatus); // Read Status Register
	spi_wait((SPIStatus_BUSY + SPIStatus_WEL),SPIStatus_WriteEnable);
	spi_cmd(ucSPIEraseCmd); // SPIAEraseCmd;   // Send erase command
	ECINDDR = ((ulSPIAddress >> 16) & 0xFF);
	ECINDDR = ((ulSPIAddress >> 8) & 0xFF);
	ECINDDR = (ulSPIAddress & 0xFF);
	spi_cmd(SPICmd_ReadStatus); // Read Status Register
	spi_wait(SPIStatus_BUSY,0x00);
	exit_follow_mode();
}

#define _EX4B 0xE9
void CORE_FLASH_CODE SPI_Exit4BMode(void)
{
	CLEAR_MASK(FLHCTRL3R, BIT0); // Enable spi interface
	// Enable follow mode for external spi
	ECINDAR3 = 0xCF; // Select external spi
	ECINDAR2 = 0xFF;
	ECINDAR0 = 0x00;
	// Send command EX4B
	spi_cmd(_EX4B);
	ECINDAR3 = EC_Indirect_Selection & 0xF0; // Exit follow mode
	SET_MASK(FLHCTRL3R, BIT0); // Disable spi interface
}
#endif

//************************************************************************************
// void CORE_FLASH_CODE eflash_rescan_signature(void)
void eflash_rescan_signature(void)
{
	SET_MASK(HINSTC1, BIT6); // Rescan 16 byte signature
}

#ifdef EC_INDIRECT_FOLLOW

//-----------------------------------------------------------------------------
// The function of other SPI write 256 bytes
//-----------------------------------------------------------------------------
#if 0
__attribute__((optimize("O0"))) void CORE_FLASH_CODE
SPI_Write_Word(unsigned char *data_buf, unsigned char data_length, unsigned long ulSPIAddress)
{
	enter_follow_mode();
	spi_cmd(SPICmd_ReadStatus); // Read Status Register
	spi_wait(SPIStatus_BUSY,0x00);
	SPIIndex = 0x00;

	do
	{
		spi_cmd(SPICmd_AAIWordProgram); // Send Program word command

		if (SPIIndex == 0)
		{
			ECINDDR = ((ulSPIAddress >> 16) & 0xFF);
			ECINDDR = ((ulSPIAddress >> 8) & 0xFF);
			ECINDDR = (ulSPIAddress & 0xFF);
		}

		ECINDDR = *data_buf;
		SPIIndex++;
		data_buf++;
		ECINDDR = *data_buf;
		SPIIndex++;
		data_buf++;
		spi_cmd(SPICmd_ReadStatus); // Read Status Register
		spi_wait(SPIStatus_BUSY,0x00);
	}
	while (SPIIndex != data_length);   // Send 256 bytes

	exit_follow_mode();
}
#endif

__attribute__((optimize("O0"))) void CORE_FLASH_CODE
SPI_Write_256Bytes_common(unsigned char *data_buf, unsigned long ulSPIAddress)
{
	enter_follow_mode();
	spi_cmd(SPICmd_ReadStatus);
	spi_wait(SPIStatus_BUSY,0x00);
	spi_cmd(SPICmd_BYTEProgram);
	ECINDDR = ((ulSPIAddress >> 16) & 0xFF);
	ECINDDR = ((ulSPIAddress >> 8) & 0xFF);
	//ECINDDR = (ulSPIAddress & 0xFF);
	ECINDDR = 0x00;
	SPIIndex = 0x00;
	//ECINDDR = *data_buf;
	//SPIIndex++;
	//data_buf++;

	do
	{
		ECINDDR = *data_buf;
		SPIIndex++;
		data_buf++;
	}
	while (SPIIndex!=0x00); 				// Send 256 bytes

	spi_cmd(SPICmd_ReadStatus); // Read Status Register
	spi_wait(SPIStatus_BUSY,0x00);
	spi_cmd(SPICmd_WRDI);
	spi_cmd(SPICmd_ReadStatus); // Read Status Register
	spi_wait(SPIStatus_BUSY,0x00);
	exit_follow_mode();
}


__attribute__((optimize("O0"))) void CORE_FLASH_CODE
SPI_Write_256Bytes_aai(unsigned char *data_buf, unsigned long ulSPIAddress)
{
#if 0
	enter_follow_mode();
	spi_cmd(SPICmd_ReadStatus);
	spi_wait(SPIStatus_BUSY,0x00);
	spi_cmd(SPICmd_AAIWordProgram);
	ECINDDR = ((ulSPIAddress >> 16) & 0xFF);
	ECINDDR = ((ulSPIAddress >> 8) & 0xFF);
	ECINDDR = (ulSPIAddress & 0xFF);
	SPIIndex = 0x00;

	do
	{
		ECINDDR = *data_buf;
		SPIIndex++;
		data_buf++;

		if ((SPIIndex%2)==0x00)
		{
			spi_cmd(SPICmd_ReadStatus);
			spi_wait(SPIStatus_BUSY,0x00);

			if (SPIIndex!=0x00)
			{
				spi_cmd(SPICmd_AAIWordProgram);
			}
		}
	}
	while (SPIIndex!=0x00); 				// Send 256 bytes

	spi_cmd(SPICmd_WRDI);
	spi_cmd(SPICmd_ReadStatus); // Read Status Register
	spi_wait(SPIStatus_BUSY,0x00);
	exit_follow_mode();
#endif
}





//-----------------------------------------------------------------------------
// The function of other SPI write 256 bytes
//-----------------------------------------------------------------------------
__attribute__((optimize("O0"))) void CORE_FLASH_CODE
SPI_Write_Byte(unsigned char *data_buf,  unsigned long ulSPIAddress)
{
	enter_follow_mode();
	spi_cmd(SPICmd_ReadStatus); // Read Status Register
	spi_wait(SPIStatus_BUSY,0x00);
	spi_cmd(SPICmd_BYTEProgram); // Send Program word command
	ECINDDR = ((ulSPIAddress >> 16) & 0xFF);
	ECINDDR = ((ulSPIAddress >> 8) & 0xFF);
	ECINDDR = (ulSPIAddress & 0xFF);
	ECINDDR = *data_buf;
	spi_cmd(SPICmd_ReadStatus); // Read Status Register
	spi_wait(SPIStatus_BUSY,0x00);
	spi_cmd(SPICmd_WRDI); // Read Status Register
	spi_cmd(SPICmd_ReadStatus); // Read Status Register
	spi_wait(SPIStatus_BUSY,0x00);
	exit_follow_mode();
}



//*****************************************************************************
void CORE_FLASH_CODE3 enter_follow_mode3(void)
{
	ECINDAR3 = EC_Indirect_Selection;
	ECINDAR2 = 0xFF;
	ECINDAR0 = 0x00; // FFFFExx = 0xFF
	ECINDAR1 = 0xFE;
	ECINDDR = 0xFF; // SCE# high level
}

//*****************************************************************************
void CORE_FLASH_CODE3 exit_follow_mode3(void)
{
	//ECINDAR3 = EC_Indirect_Selection & 0xF0; // Exit follow mode
	ECINDAR3 = 0x40; // Exit follow mode
	ECINDAR2 = 0x00; // For 256 bytes function limite
}

//*****************************************************************************
void CORE_FLASH_CODE3 spi_cmd3(unsigned char Cmd)
{
	ECINDAR1 = 0xFE;
	ECINDDR = 0xFF; // SCE# high level
	ECINDAR1 = 0xFD;
	ECINDDR = Cmd; // SPI command
}

//*****************************************************************************
void CORE_FLASH_CODE3 spi_wait3(unsigned char and_status,unsigned char expected_value)
{
	while (1)   // waiting spi free
	{
		if ((ECINDDR & and_status) == expected_value)
		{
			break;
		}
	}
}


//*****************************************************************************
void CORE_FLASH_CODE3 spi_read_id(void)
{
	enter_follow_mode3();
	spi_cmd3(SPICmd_ReadStatus);
	spi_wait3(SPIStatus_BUSY,0);
	spi_cmd3(SPICmd_DeviceID);// Manufacture ID command

	for (SPIIndex=0x00; SPIIndex<4; SPIIndex++)
	{
		SPIIDBuf[SPIIndex] = ECINDDR;
	}

	SPIID = SPIIDBuf[0];
	spi_cmd3(SPICmd_ReadStatus);// Read Status Register
	spi_wait3(SPIStatus_BUSY,0);
	exit_follow_mode3();
}

void CORE_FLASH_CODE3 SPI_Read_256Bytes_Ex(unsigned char *data_buf,  unsigned long ulSPIAddress)
{
	enter_follow_mode3();
	spi_cmd3(SPICmd_ReadStatus);
	spi_wait3(SPIStatus_BUSY,0);
	spi_cmd3(SPICmd_FRd4ByteAdr);
	ECINDDR = ((ulSPIAddress >> 24) & 0xFF);
	ECINDDR = ((ulSPIAddress >> 16) & 0xFF);
	ECINDDR = ((ulSPIAddress >> 8) & 0xFF);
	ECINDDR = (ulSPIAddress & 0xFF);
	ECINDDR = 0x00;		// dummy byte
	SPIIndex = 0x00;

	do
	{
		*SPIDataPointer = ECINDDR;;
		SPIIndex++;
		SPIDataPointer++;
	}
	while (SPIIndex!=0x00);	// Send 256 bytes

	spi_cmd3(SPICmd_ReadStatus);
	spi_wait3(SPIStatus_BUSY,0);
	exit_follow_mode3();
}


void CORE_FLASH_CODE3 SPI_Read_256Bytes(unsigned char *data_buf,  unsigned long ulSPIAddress)
{
	enter_follow_mode3();
	spi_cmd3(SPICmd_ReadStatus);
	spi_wait3(SPIStatus_BUSY,0);
	spi_cmd3(SPICmd_HighSpeedRead);
	ECINDDR = ((ulSPIAddress >> 16) & 0xFF);
	ECINDDR = ((ulSPIAddress >> 8) & 0xFF);
	ECINDDR = (ulSPIAddress & 0xFF);
	*SPIDataPointer = ECINDDR;
	SPIIndex = 0x00;

	do
	{
		*SPIDataPointer = ECINDDR;;
		SPIIndex++;
		SPIDataPointer++;
	}
	while (SPIIndex!=0x00);	// Send 256 bytes

	spi_cmd3(SPICmd_ReadStatus);
	spi_wait3(SPIStatus_BUSY,0);
	exit_follow_mode3();
}
#endif

/*
void CORE_FLASH_CODE spi_write_enable_disable2(unsigned char
ucIndirectSelection, unsigned char ucEnableWriteStatusReg, unsigned char Ctrl)
{
	ECINDAR3 = EC_Indirect_Selection;
	ECINDAR2 = 0xFF;
	ECINDAR0 = 0x00;   				// FFFFExx = 0xFF

	ECINDAR1 = 0xFE;
	ECINDDR = 0xFF;					// SCE# high level
	ECINDAR1 = 0xFD;
	ECINDDR = SPICmd_ReadStatus;	// Read Status Register
	while (1) {					// waiting spi free
		if ((ECINDDR & SPIStatus_BUSY) == 0x00) {
			break;
		}
	}

	ECINDAR1 = 0xFE;
	ECINDDR = 0xFF;					// SCE# high level
	ECINDAR1 = 0xFD;
	if (Ctrl) ECINDDR = SPICmd_WREN;			// Write enable
	else ECINDDR = SPICmd_WRDI;			    // Write disable

	if (Ctrl) {
		if (SPIID == SSTID) {
			ECINDAR1 = 0xFE;
			ECINDDR = 0xFF;				// SCE# high
level ECINDAR1 = 0xFD; ECINDDR = SPICmd_EWSR;		// Enable Write Status
Register
		}
	}

	ECINDAR1 = 0xFE;
	ECINDDR = 0xFF;					// SCE# high level
	ECINDAR1 = 0xFD;
	ECINDDR = SPICmd_ReadStatus;	// Read Status Register
	while (1) {					// waiting spi free
		if (Ctrl) {
			if ((ECINDDR & (SPIStatus_WEL + SPIStatus_BUSY)) ==
0x02) { // Check write enable and spi not busy break;
			}
		} else {
			if ((ECINDDR & (SPIStatus_WEL + SPIStatus_BUSY)) ==
0x00) { // Check write disable and spi not busy break;
			}
		}
	}

	ECINDAR3 = 0x00;     			//Exit follow mode
	ECINDAR2 = 0x00;
}
*/
//=============================================================================

#if 0
//tony test use
__attribute__((optimize("O0")))
void __attribute__((section(".core_flash_reset_immu"))) flash_update_loop(void)
{
	/*
	set 1020 bit5
	dma and jmp fun
	KBHIIDOR = 0xFA

	loop wait KBHIDIR = 0xFF
	check 2294h bit0 , 1: program
	    	           0: not program
	    */
#if 1
	KBHIKDOR = 0xFA;	//jump to sram and return FA to host
	GPDRA = 0x09;

	while (KBHIDIR != 0xFF)	//wait KBHIDIR = 0xFF
	{
		BSRAM94++;
		GPDRA++;
	}

	GPDRA = 0x01;

	if (BSRAM90 & 0x01)
	{
		_cpu_cache_reset_();
		WinFlashMark = 0x33;
		main();

		//ETWCFG=0x20;  	 	    // enable external WDT key
		//EWDKEYR=0xFF;           // external WDT reset
		while (1);				// Wait for watch dog time-out
	}

	while ((SMECCS & 0x20))	//check and disable follow mode
	{
		SMECCS &= 0xDF;
	}

	GPDRA = 0x02;
#endif
}
#endif





/*
 * The function for oem code write spi status
 */
void Do_SPI_Write_Status(BYTE statusvalue)
{
#ifdef EC_INDIRECT_FOLLOW
	SPIWriteStatus = statusvalue;
	/* eflash >256 k , write unlock status need 2 bytes*/
	//if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)>CnstFLHCTRL5R_EFlash_Size_256K)
	//{
	//	return;
	//}
	DisableAllInterrupt();              // Disable all interrupt
	Direct_Map_Core_Flash();
	spi_write_status(SPIWriteStatus);
	DisableCacheDma();
	EnableAllInterrupt();               // Enable all interrupt
#endif
}



/*
 * The function for oem code read spi ID (command 0x9F)
 *      Note : SPI ID always save to array SPIIDBuf[]
 */
void Do_SPI_Read_ID(void)
{
#ifdef EC_INDIRECT_FOLLOW
	DisableAllInterrupt();          // Disable all interrupt
	//CacheDma(0,(UINT32)&SPI_Read_ID,0);
	Direct_Map_Core_Flash3();
	spi_read_id();
	DisableCacheDma();
	EnableAllInterrupt();           // Enable all interrupt
#else
	SPIID = WinbondID;
	//	SPIEraseSize = 4;
#endif
}



/*
 * The function for oem code erase spi
 *      Input : 1 EraseCmd --> Only support SPICmd_Erase4KByte,
 *                              SPICmd_Erase32KByte, and SPICmd_Erase64KByte.
 *              2 Addr2    --> A23 ~ A16
 *              3 Addr1    --> A15 ~ A8
 *              4 Addr0    --> A7  ~ A0
 */
void Do_SPI_Erase(BYTE EraseCmd, UINT32 ulSPIAddress)
{
#ifdef EC_INDIRECT_FOLLOW
	SPIAEraseCmd = EraseCmd;
	SPIAddrCycle[2] = (ulSPIAddress & 0xFF);

	/* eflash >256 k , erase 4k base, otherwise 1k base */
	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)>CnstFLHCTRL5R_EFlash_Size_256K)
	{
		SPIAddrCycle[1] = ((ulSPIAddress >> 8) & 0xF0);
	}
	else
	{
		SPIAddrCycle[1] = ((ulSPIAddress >> 8) & 0xFF);
	}

	//SPIAddrCycle[1] = ((ulSPIAddress >> 8) & 0xFF);
	SPIAddrCycle[0] = ((ulSPIAddress >> 16) & 0xFF);
	DisableAllInterrupt();          // Disable all interrupt
	Direct_Map_Core_Flash();
	spi_erase(SPIAEraseCmd,ulSPIAddress);
	DisableCacheDma();
	EnableAllInterrupt();           // Enable all interrupt
#else
	//	DisableAllInterrupt();          // Disable all interrupt
	M1K_ERASE(M1K_path_dir(),ulSPIAddress,0);	// always 4k
	//	EnableAllInterrupt();           // Enable all interrupt
#endif
}


/*
 * The function for oem code spi write enable
 */
void Do_SPI_Write_Enable(void)
{
#ifdef EC_INDIRECT_FOLLOW
	DisableAllInterrupt();              // Disable all interrupt
	Direct_Map_Core_Flash();
	spi_write_enable_disable(1);
	DisableCacheDma();
	EnableAllInterrupt();               // Enable all interrupt
#endif
}

/*
 * The function for oem code spi write disable
 */
void Do_SPI_Write_Disable(void)
{
#ifdef EC_INDIRECT_FOLLOW
	DisableAllInterrupt();              // Disable all interrupt
	Direct_Map_Core_Flash();
	spi_write_enable_disable(0);
	DisableCacheDma();
	EnableAllInterrupt();               // Enable all interrupt
#endif
}


void Do_SPI_Write_Byte(UINT8 *DataPointer, UINT32 ulSPIAddress)
{
#ifdef EC_INDIRECT_FOLLOW
	SPIDataPointer = DataPointer;
	SPIAddrCycle[2] = (ulSPIAddress & 0xFF);
	SPIAddrCycle[1] = ((ulSPIAddress >> 8) & 0xFF);
	SPIAddrCycle[0] = ((ulSPIAddress >> 16) & 0xFF);
	DisableAllInterrupt();              // Disable all interrupt
	Direct_Map_Core_Flash();
	SPI_Write_Byte(SPIDataPointer,ulSPIAddress);
	DisableCacheDma();
	EnableAllInterrupt();               // Enable all interrupt
#else
	//	DisableAllInterrupt();              // Disable all interrupt
	//M1K_PROG(M1K_path_dir(),(DWORD)DataPointer,ulSPIAddress,1);
	M1K_PROG_HDL(M1K_path_dir(),(DWORD)DataPointer,ulSPIAddress,1);
	//	EnableAllInterrupt();               // Enable all interrupt
#endif
}

/*
 * The function for oem code write spi 256 bytes
 *      Input : 1 DataPointer --> Pointe to external memory
 *              2 Addr2    --> A23 ~ A16
 *              3 Addr1    --> A15 ~ A8
 *              4 Addr0    --> A7  ~ A0
 */

void Do_SPI_Write_256Bytes(UINT8 *DataPointer, UINT32 ulSPIAddress)
{
#ifdef EC_INDIRECT_FOLLOW
	SPIDataPointer = DataPointer;
	SPIAddrCycle[2] = (ulSPIAddress & 0xFF);
	SPIAddrCycle[1] = ((ulSPIAddress >> 8) & 0xFF);
	SPIAddrCycle[0] = ((ulSPIAddress >> 16) & 0xFF);
	DisableAllInterrupt();              				// Disable all interrupt
	Direct_Map_Core_Flash();

	//20240402 add for eflash program write
	/* eflash >256 k , erase 4k base, otherwise 1k base */
	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)>CnstFLHCTRL5R_EFlash_Size_256K)
	{
		SPI_Write_256Bytes_common(SPIDataPointer,ulSPIAddress);
	}
	else
	{
		SPI_Write_256Bytes_aai(SPIDataPointer,ulSPIAddress);    // Load function to ram
	}

	DisableCacheDma();
	EnableAllInterrupt();               // Enable all interrupt
#else
	//	DisableAllInterrupt();              // Disable all interrupt
	//M1K_PROG(M1K_path_dir(),(DWORD)DataPointer,ulSPIAddress,256);
	M1K_PROG_HDL(M1K_path_dir(),(DWORD)DataPointer,ulSPIAddress,256);
	//	EnableAllInterrupt();               // Enable all interrupt
#endif
}

#if 1

/*
 * The function for oem code read spi 256 bytes to external memory
 *      Input : 1 DataPointer --> Pointe to external memory
 *              2 Addr2    --> A23 ~ A16
 *              3 Addr1    --> A15 ~ A8
 *              4 Addr0    --> A7  ~ A0
 */
void Do_SPI_Read_256Bytes(UINT8 *DataPointer, UINT32 ulSPIAddress)
{
#ifdef EC_INDIRECT_FOLLOW
	SPIDataPointer = DataPointer;
	SPIAddrCycle[3] = (ulSPIAddress & 0xFF);
	SPIAddrCycle[2] = ((ulSPIAddress >> 8) & 0xFF);
	SPIAddrCycle[1] = ((ulSPIAddress >> 16) & 0xFF);
	SPIAddrCycle[0] = ((ulSPIAddress >> 24) & 0x0F);
	DisableAllInterrupt();              // Disable all interrupt
	Direct_Map_Core_Flash3();

	if (SPIAddrCycle[0])
	{
		SPI_Read_256Bytes_Ex(DataPointer,ulSPIAddress);
	}
	else
	{
		SPI_Read_256Bytes(DataPointer,ulSPIAddress);
	}

	DisableCacheDma();
	EnableAllInterrupt();               // Enable all interrupt
#else
	//	DisableAllInterrupt();              // Disable all interrupt
	M1K_READ(M1K_path_dir(), ulSPIAddress, (DWORD)DataPointer, 256);
	//	EnableAllInterrupt();               // Enable all interrupt
#endif
}




#endif










#ifdef MIRROR_CODE_SUPPORT
__attribute__((optimize("O0")))
void Code_Mirror(void)
{
	ChangePLLFrequency(PLLFreqSetting01);
	/*
	//Disable SPI PCH power
	S5_OFF();
	S55V_OFF();
	//Resume reset on
	*/
	//	RSMRST_ON();
	//	DelayXms(100);
	//enable SPI PCH power
	S5_ON_CTRL = OUTPUT;
	S5_ON();
	//	APU_S5_ON();
	//Resume reset on
	RSMRST_CTRL = OUTPUT;
	RSMRST_ON();
	//	RSMRST_CTRL = OUTPUT;
	LED_DimmingMode_Disable();
	//	DelayXms(100);      // dealy 10ms
	DisableAllInterrupt();              // Disable all interrupt
	//LoadSPIFucnToRam(Mirror_SwMirror);
	//SET_MASK(FBCFG,SSMC);               // enable scatch ROM
	//FuncAt_0xFE00();                    // do function in extern ram 0x600
	//CacheDma(0,(UINT32)&Mirror_SwMirror,0);
	Mirror_SwMirror();
}
#endif /*MIRROR_CODE_SUPPORT*/


