/*
 * ****************************************************************************
 * api_sspi.c
 * Version, 1.10
 * Note, To link [api_xxx.o] if related api function be used.
 * ****************************************************************************
 */

/*
 * ****************************************************************************
 * Include all header file
 * ****************************************************************************
 */
#include "..\include.h"

/**
 * ****************************************************************************
 * Init SPI interface function
 *
 * @return
 *
 * @parameter
 * channel, SPI_Channel_0   SPI channel 0 enable.
 *          SPI_Channel_1   SPI channel 1 enable.
 *          SPI_Channel_0N1 SPI channel 0 and 1 enable.
 * supportbusy
 *
 * ****************************************************************************
 */
void Init_SPIInterface(BYTE channel, BYTE supportbusy)
{
	BYTE settingOK;
	/* Pr-set OK */
	settingOK = 0x01;

	if (channel == SPI_Channel_0)
	{
		GCR1 |= SPICTRL_0;
		SSCE0 = ALT;
	}
	else if (channel == SPI_Channel_1)
	{
		GCR1 |= SPICTRL_1;
		SSCE1 = ALT;
	}
	else if (channel == SPI_Channel_0N1)
	{
		GCR1 |= (SPICTRL_0 + SPICTRL_1);
		SSCE0 = ALT;
		SSCE1 = ALT;
	}
	else
	{
		GCR1 &= ~(SPICTRL_0 + SPICTRL_1);
		settingOK = 0x00;
	}

	if (settingOK == 0x01)
	{
		if (supportbusy == SPI_SupportBusy)
		{
			GCR1 |= SSSPIBP;
		}

		SSCK = ALT;
		SMOSI = ALT;
		SMISO = ALT;
		/* 100b: 1/10 FreqEC, Interrupt Enable, 4-wire */
		/* SPICTRL1 |= (SCKFREQ2+NTREN); */
		/* 100b: 1/10 FreqEC, Interrupt Disable, 4-wir, mode 3 */
		SPICTRL1 |= SCKFREQ2 + CLPOL + CLPHS;
	}
}

/**
 * ****************************************************************************
 * Disable SPI interface function
 *
 * @return
 *
 * @parameter
 * channel, SPI_Channel_0   SPI channel 0 enable.
 *          SPI_Channel_1   SPI channel 1 enable.
 *          SPI_Channel_0N1 SPI channel 0 and 1 enable.
 *
 * ****************************************************************************
 */
void Disable_SPIInterface(BYTE channel)
{
	/* Disable SPI channel 0 */
	if (channel == SPI_Channel_0)
	{
		GCR1 &= ~(SPICTRL_0 + SSSPIBP);
		SSCE0 = INPUT;

		/* If SPI cnannel 1 is disabled or no used. */
		if (IS_MASK_CLEAR(GCR1, SPICTRL_1))
		{
			SSCK = INPUT;
			SMOSI = INPUT;
			SMISO = INPUT;
		}
	}
	/* Disable SPI channel 1 */
	else if (channel == SPI_Channel_1)
	{
		GCR1 &= ~(SPICTRL_1 + SSSPIBP);
		SSCE1 = INPUT;

		/* If SPI cnannel 0 is disabled or no used. */
		if (IS_MASK_CLEAR(GCR1, SPICTRL_0))
		{
			SSCK = INPUT;
			SMOSI = INPUT;
			SMISO = INPUT;
		}
	}
	/* Disable SPI channel 0 and 1. */
	else if (channel == SPI_Channel_0N1)
	{
		GCR1 &= ~(SPICTRL_0 + SPICTRL_1 + SSSPIBP);
		SSCE0 = INPUT;
		SSCE1 = INPUT;
		SSCK = INPUT;
		SMOSI = INPUT;
		SMISO = INPUT;
	}
}

/**
 * ****************************************************************************
 * Example for enabling SPI interface channel 0 function.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Enable_SPIInterface(void)
{
	Init_SPIInterface(SPI_Channel_0, SPI_NoSupportBusy);
}

/**
 * ****************************************************************************
 * To end the SPI transmission
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void SPITransmissionEnd(void)
{
	BYTE l_time_out;
	/* To end SPI Transmission */
	SPISTS = TRANEND;

	/* To wait "Transfer End Flag" */
	for (l_time_out = 0x00; l_time_out < 100; l_time_out++)
	{
		if (IS_MASK_SET(SPISTS, TRANENDIF))
		{
			break;
		}

		WNCKR = 0x00;
	}

	// End SPI Transacation
	SPISTS |= TRANEND;
	// Clear SPI Transfer end flag
	SPISTS |= TRANENDIF;
}

/**
 * ****************************************************************************
 * To write byte of SPI interface. (Blocking mode)
 *
 * @return
 *
 * @parameter
 * spidata,
 * channel, SPI_Channel_0 || SPI_Channel_1.
 *
 * ****************************************************************************
 */
void SPIWriteByte(BYTE spidata, BYTE channel)
{
	SPIDATA = spidata;
	/* Blocking selection. */
	SET_MASK(SPICTRL2, BLKSEL);
	/* Write cycle. */
	CLEAR_MASK(SPICTRL2, CHRW);

	if (channel == SPI_Channel_0)
	{
		SET_MASK(SPISTS, CH0START);
	}
	else if (channel == SPI_Channel_1)
	{
		SET_MASK(SPISTS, CH1START);
	}

	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	SPITransmissionEnd();
}

/**
 * ****************************************************************************
 * To write word of SPI interface. (Blocking mode)
 *
 * @return
 *
 * @parameter
 * MSB, msb of word.
 * LSB, lsb of word.
 * channel, SPI_Channel_0 || SPI_Channel_1.
 *
 * ****************************************************************************
 */
void SPIWriteWord(BYTE MSB, BYTE LSB, BYTE channel)
{
	SPIDATA = MSB;
	/* Blocking selection. */
	SET_MASK(SPICTRL2, BLKSEL);
	/* Write cycle. */
	CLEAR_MASK(SPICTRL2, CHRW);

	if (channel == SPI_Channel_0)
	{
		SET_MASK(SPISTS, CH0START);
		_nop_();
		_nop_();
		_nop_();
		_nop_();
		_nop_();
		SPIDATA = LSB;
		SET_MASK(SPISTS, CH0START);
	}
	else if (channel == SPI_Channel_1)
	{
		SET_MASK(SPISTS, CH1START);
		_nop_();
		_nop_();
		_nop_();
		_nop_();
		_nop_();
		SPIDATA = LSB;
		SET_MASK(SPISTS, CH1START);
	}

	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	SPITransmissionEnd();
}

/**
 * ****************************************************************************
 * To read byte of SPI interface. (Blocking mode)
 *
 * @return
 * l_spi_byte, SPI data.
 *
 * @parameter
 * channel, SPI_Channel_0 || SPI_Channel_1.
 *
 * ****************************************************************************
 */
BYTE SPIReadByte(BYTE channel)
{
	BYTE l_spi_byte;
	l_spi_byte = 0x00;
	/* Blocking selection. */
	SET_MASK(SPICTRL2, BLKSEL);
	/* Read cycle. */
	SET_MASK(SPICTRL2, CHRW);

	if (channel == SPI_Channel_0)
	{
		SET_MASK(SPISTS, CH0START);
	}
	else if (channel == SPI_Channel_1)
	{
		SET_MASK(SPISTS, CH1START);
	}

	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	l_spi_byte = SPIDATA;
	SPITransmissionEnd();
	return (l_spi_byte);
}

/**
 * ****************************************************************************
 * To read word of SPI interface. (Blocking mode)
 *
 * @return
 * l_spi_word, word SPI data.
 *
 * @parameter
 * channel, SPI_Channel_0 || SPI_Channel_1.
 *
 * ****************************************************************************
 */
WORD SPIReadWord(BYTE channel)
{
	WORD l_spi_word;
	l_spi_word = 0x00;
	/* Blocking selection. */
	SET_MASK(SPICTRL2, BLKSEL);
	/* Read cycle. */
	SET_MASK(SPICTRL2, CHRW);

	if (channel == SPI_Channel_0)
	{
		SET_MASK(SPISTS, CH0START);
	}
	else if (channel == SPI_Channel_1)
	{
		SET_MASK(SPISTS, CH1START);
	}

	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	/* read LSB */
	l_spi_word += SPIDATA;

	if (channel == SPI_Channel_0)
	{
		SET_MASK(SPISTS, CH0START);
	}
	else if (channel == SPI_Channel_1)
	{
		SET_MASK(SPISTS, CH1START);
	}

	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	/* read MSB */
	l_spi_word += (SPIDATA * 256);
	SPITransmissionEnd();
	return (l_spi_word);
}

//===============================================================================
//SSPI FIFO
void SSPI0_init(void)
{
	// SSPI0
	SET_MASK(GCR1,SPICTRL_0);   // enable SSCK/SMOSI/SMISO/SSCE0#
	CLEAR_MASK(GCR5,TACH0BEN);
	CLEAR_MASK(GCR32,ALERTPSEL);
	Init_SPIInterface(SPI_Channel_0, SPI_NoSupportBusy);
	SPICTRL1 = 0x00;    // CS#, mode 0, 12MHz, Interrupt Disable, 4-wire
	SPICTRL2 = 0x02;    // 8-bit, write cycle, blocking
	//Byte_Count
	//LEPS = 0x01;      // 2606 page size[10:3] - 0000 0001xxx  -> 8 byte
	//LEPS = 0xFF;      // 2606 page size[10:3] - 111 1111 1xxx  -> 2048 byte
	//LEPS = 0x20;      // 2606 page size[10:3] - 0010 0000xxx  -> 256 byte
	//DLM_Addr
	//LEFBA = 0x0E;    // 2609[6:0] base address[14:08] - 0x00800E00 (0x00800000 ~ 0x0083FF00)
	//LEFBA2 = 0x00;   // 2609[2:0] base address[17:15]
	//SPICTRL4 = 0x20;    // 380E = 20, fifo full interrupt enable
}

//=============================================================================
void SPI_END_CYCLE(BYTE lb_need_end)
{
	if (lb_need_end == 0x01)
	{
		// End SPI Transacation
		SPISTS |= 0x20;
		// Clear SPI Transfer end flag
		SPISTS |= 0x02;
	}
}
//=============================================================================
void SSPI_Write_byte(BYTE spidata, BYTE channel,BYTE lb_need_end)
{
	/* Write 1 to clear Byte Done interrupt status */
	SET_MASK(SPICTRL3, BYTEDONEIS);
	SPIDATA = spidata;
	/* Blocking selection. */
	SET_MASK(SPICTRL2, BLKSEL);
	/* Write cycle. */
	CLEAR_MASK(SPICTRL2, CHRW);

	if (channel == SPI_Channel_0)
	{
		SET_MASK(SPISTS, CH0START);
	}
	else if (channel == SPI_Channel_1)
	{
		SET_MASK(SPISTS, CH1START);
	}

	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();

	if (lb_need_end == TRUE)
	{
		SPITransmissionEnd();
	}
}
//=============================================================================
BYTE SSPI_Read_byte(BYTE channel,BYTE lb_need_end)
{
	BYTE l_spi_byte;
	/* Write 1 to clear Byte Done interrupt status */
	SET_MASK(SPICTRL3, BYTEDONEIS);
	/* Blocking selection. */
	SET_MASK(SPICTRL2, BLKSEL);
	/* Read cycle. */
	SET_MASK(SPICTRL2, CHRW);

	if (channel == SPI_Channel_0)
	{
		SET_MASK(SPISTS, CH0START);
	}
	else if (channel == SPI_Channel_1)
	{
		SET_MASK(SPISTS, CH1START);
	}

	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	l_spi_byte = SPIDATA;

	if (lb_need_end == TRUE)
	{
		SPITransmissionEnd();
	}

	return (l_spi_byte);
}
//=============================================================================
// Read Status
BYTE SSPI0_ReadStatus_Func(void)
{
	BYTE l_spi_RDSR_byte;
	SSPI_Write_byte(sSPICmd_RDSR,SPI_Channel_0,FALSE);
	l_spi_RDSR_byte=SSPI_Read_byte(SPI_Channel_0,FALSE);
	l_spi_RDSR_byte=SSPI_Read_byte(SPI_Channel_0,TRUE);
	return (l_spi_RDSR_byte);
}

BYTE SSPI0_Check_Interface_Busy_Func(void)
{
	BYTE l_spi_RDSR_byte;

	if (IS_MASK_SET(SPISTS,SPIBUSY))
	{
		return 0xFB; // Busy
	}

	l_spi_RDSR_byte=SSPI0_ReadStatus_Func();

	if ((l_spi_RDSR_byte&sSPIbit_WIP)!=0x00)
	{
		return 0xFB; // Busy
	}

	return 0xFA;
}

void SSPI0_Check_Device_Ready_Func(void)
{
	WORD delay;
	BYTE l_spi_RDSR_byte;

	do
	{
		/* Delay ~= 1ms 70 */ // 7000: 111.27ms
		for (delay = 0x00; delay <= 7000; delay++)
		{
			WNCKR = 0x00; /* Delay 15.26 us */
		}

		l_spi_RDSR_byte=SSPI0_ReadStatus_Func();
	}
	while ((l_spi_RDSR_byte&sSPIbit_WIP)!=0x00); //Write in progress (Busy)
}
//=============================================================================
// ChipErase
// Note 1)  ChipErase process(32M) need  811*111.27ms = 90239.97ms = 90.23997 sec.
//      2)  ChipErase done that WLP and WEL will clear to 0

BYTE SSPI0_ChipErase_Func(void)
{
#if 1 //Evaluate for yourself 
	BYTE temp;
	temp = SSPI0_Check_Interface_Busy_Func();

	if (temp != 0xFA)
	{
		return temp;
	}

#endif
	SSPI_Write_byte(sSPICmd_WREN,SPI_Channel_0,TRUE); // Write Enable
	SSPI_Write_byte(sSPICmd_EX4B,SPI_Channel_0,TRUE); // Exit 4 byte mode.
	SSPI_Write_byte(sSPICmd_ChipErase,SPI_Channel_0,TRUE); // Chip Erase
#if 1 //Evaluate for yourself 
	SSPI0_Check_Device_Ready_Func();
#endif
	SPITransmissionEnd();
	return 0xFA;
}

//=============================================================================
// SectorErase 1sector : 4K
// SSPI0_SectorErase_Func((DWORD)0x00000000);

#define sSPI_4k_L 0x1000 //4096
BYTE SSPI0_SectorErase_Func(DWORD SSPI_SectorErase_Addr)
{
#if 1 //Evaluate for yourself 
	BYTE temp;
	temp = SSPI0_Check_Interface_Busy_Func();

	if (temp != 0xFA)
	{
		return temp;
	}

#endif
	// -[1] first step need Write_Enable, wait read status[1]=1
	SSPI_Write_byte(sSPICmd_WREN,SPI_Channel_0,TRUE); // Write Enable

	// +++++++++++++++++++++++++++++++++++++++++++++++++++++++
	// -[2] send command + address (24 bits ) + Data0 + Data1
	// +++++++++++++++++++++++++++++++++++++++++++++++++++++++
	if ((SSPI_SectorErase_Addr+sSPI_4k_L) <= 0xFFFFFF)
	{
		// 3- byte mode
		SSPI_Write_byte(sSPICmd_EX4B,SPI_Channel_0,TRUE); // Exit 4 byte mode.
		SSPI_Write_byte(sSPICmd_SectorErase,SPI_Channel_0,FALSE); // Page Program
		SSPI_Write_byte((BYTE)((SSPI_SectorErase_Addr & 0x00FF0000)>>16),SPI_Channel_0,FALSE);
		SSPI_Write_byte((BYTE)((SSPI_SectorErase_Addr & 0x0000FF00)>> 8),SPI_Channel_0,FALSE);
		SSPI_Write_byte((BYTE)((SSPI_SectorErase_Addr & 0x000000FF)>> 0),SPI_Channel_0,TRUE);
	}
	else
	{
		// 4- byte mode
		SSPI_Write_byte(sSPICmd_EN4B,SPI_Channel_0,TRUE); // Enter 4 byte mode.
		SSPI_Write_byte(sSPICmd_SectorErase_4B,SPI_Channel_0,FALSE); // Page Program
		SSPI_Write_byte((BYTE)((SSPI_SectorErase_Addr & 0xFF000000)>>24),SPI_Channel_0,FALSE);
		SSPI_Write_byte((BYTE)((SSPI_SectorErase_Addr & 0x00FF0000)>>16),SPI_Channel_0,FALSE);
		SSPI_Write_byte((BYTE)((SSPI_SectorErase_Addr & 0x0000FF00)>> 8),SPI_Channel_0,FALSE);
		SSPI_Write_byte((BYTE)((SSPI_SectorErase_Addr & 0x000000FF)>> 0),SPI_Channel_0,TRUE);
	}

#if 1 //Evaluate for yourself 
	SSPI0_Check_Device_Ready_Func();
#endif
	SPITransmissionEnd();
	return 0xFA;
}

//=============================================================================
// Fast Read
//SSPI0_FIFO_FastRead_Func((DWORD)0x00000000,(WORD)0x0E00,(WORD)256);
BYTE SSPI0_FIFO_FastRead_Func(DWORD SSPI_FIFO_Read_Addr,WORD wDLM_Addr,WORD wRCount)
{
#if 1 //Evaluate for yourself 
	BYTE temp;
	temp = SSPI0_Check_Interface_Busy_Func();

	if (temp != 0xFA)
	{
		return temp;
	}

#endif

	// [1] send command
	if ((SSPI_FIFO_Read_Addr+wRCount) <= 0xFFFFFF)
	{
		// 3- byte mode
		SSPI_Write_byte(sSPICmd_EX4B,SPI_Channel_0,TRUE); // Exit 4 byte mode.
		SSPI_Write_byte(sSPICmd_FastRead,SPI_Channel_0,FALSE); // FAST Read
		SSPI_Write_byte((BYTE)((SSPI_FIFO_Read_Addr & 0x00FF0000)>>16),SPI_Channel_0,FALSE);
		SSPI_Write_byte((BYTE)((SSPI_FIFO_Read_Addr & 0x0000FF00)>> 8),SPI_Channel_0,FALSE);
		SSPI_Write_byte((BYTE)((SSPI_FIFO_Read_Addr & 0x000000FF)>> 0),SPI_Channel_0,FALSE);
		SSPI_Write_byte(sSPICmd_Dummy,SPI_Channel_0,FALSE);  // Dummy
	}
	else
	{
		// 4- byte mode
		SSPI_Write_byte(sSPICmd_EN4B,SPI_Channel_0,TRUE); // Enter 4 byte mode.
		SSPI_Write_byte(sSPICmd_FastRead_4B,SPI_Channel_0,FALSE); // FAST Read
		SSPI_Write_byte((BYTE)((SSPI_FIFO_Read_Addr & 0xFF000000)>>24),SPI_Channel_0,FALSE);
		SSPI_Write_byte((BYTE)((SSPI_FIFO_Read_Addr & 0x00FF0000)>>16),SPI_Channel_0,FALSE);
		SSPI_Write_byte((BYTE)((SSPI_FIFO_Read_Addr & 0x0000FF00)>> 8),SPI_Channel_0,FALSE);
		SSPI_Write_byte((BYTE)((SSPI_FIFO_Read_Addr & 0x000000FF)>> 0),SPI_Channel_0,FALSE);
		SSPI_Write_byte(sSPICmd_Dummy,SPI_Channel_0,FALSE);  // Dummy
	}

	// -change to FIFO mode.
	// [3] Read Cycle
	{
		//LEPS = 0x00;      // 2606 page size[10:3] - 0000 0001xxx +1  -> 8 byte
		//LEPS = 0xFF;      // 2606 page size[10:3] - 111 1111 1xxx+1  -> 2048 byte
		//LEPS = 0x1F;      // 2606 page size[10:3] - 000 1111 1xxx+1  -> 256 byte
		wRCount--;
		LEPS = (BYTE)((wRCount & 0x0FFFF)>> 3);
		//LEFBA = 0x0E;    // 2609[6:0] base address[14:08] - 0x00800E00 (0x00800000 ~ 0x0083FF00)
		//LEFBA2 = 0x00;   // 2609[2:0] base address[17:15]
		LEFBA  = (BYTE)((wDLM_Addr >> 8)&0x7F);
		LEFBA2 = (BYTE)((wDLM_Addr>> 15)&0x07);
		// -2602[2]=1, read cmd
		SET_MASK(SPICTRL2,CHRW);
		// -2602[1]=0, Non-Blocking Selection
		CLEAR_MASK(SPICTRL2, BLKSEL);
		// -2604[4]=1, Write 1 to clear Byte Done interrupt status */
		SET_MASK(SPICTRL3, BYTEDONEIS);
		// -260B[1]=0, disable stop Terminate FIFO
		CLEAR_MASK(LEFC,W1TTX);
		// -260E[4]=1  write 1 to clear SPI FIFO Full
		SET_MASK(SPICTRL4,SPIFIFOFULLIS);
		// 260B[0] write 1 to start
		LEFC = W1STXF;

		do
		{
			_nop_();
			_nop_();
			_nop_();
			// -260E[4] returns 1b is SPI FIFO Full
		}
		while (IS_MASK_CLEAR(SPICTRL4,SPIFIFOFULLIS));

		// -260B[1]=1, Write 1 to stop Terminate FIFO
		SET_MASK(LEFC,W1TTX);
		// -260E[4]=1  write 1 to clear SPI FIFO Full
		SET_MASK(SPICTRL4,SPIFIFOFULLIS);
		// [4]
		SPITransmissionEnd();
		// #
	}
	return 0xFA;
}


//=============================================================================
// page program up to 256Byte
// SSPI0_FIFO_PageProgram_Func((DWORD)0x00000000,(WORD)0x0E00);
BYTE SSPI0_FIFO_PageProgram_Func(DWORD SSPI_FIFO_Write_Addr,WORD wDLM_Addr)
{
#if 1 //Evaluate for yourself 
	BYTE temp;
	temp = SSPI0_Check_Interface_Busy_Func();

	if (temp != 0xFA)
	{
		return temp;
	}

#endif
	// -[1] first step need Write_Enable, wait read status[1]=1
	SSPI_Write_byte(sSPICmd_WREN,SPI_Channel_0,TRUE); // Write Enable

	// +++++++++++++++++++++++++++++++++++++++++++++++++++++++
	// -[2] send command + address (24 bits ) + Data0 + Data1
	// +++++++++++++++++++++++++++++++++++++++++++++++++++++++
	if ((SSPI_FIFO_Write_Addr+256) <= 0xFFFFFF)
	{
		// 3- byte mode
		SSPI_Write_byte(sSPICmd_EX4B,SPI_Channel_0,TRUE); // Exit 4 byte mode.
		SSPI_Write_byte(sSPICmd_PageProgram,SPI_Channel_0,FALSE); // Page Program
		SSPI_Write_byte((BYTE)((SSPI_FIFO_Write_Addr & 0x00FF0000)>>16),SPI_Channel_0,FALSE);
		SSPI_Write_byte((BYTE)((SSPI_FIFO_Write_Addr & 0x0000FF00)>> 8),SPI_Channel_0,FALSE);
		SSPI_Write_byte((BYTE)((SSPI_FIFO_Write_Addr & 0x000000FF)>> 0),SPI_Channel_0,FALSE);
	}
	else
	{
		// 4- byte mode
		SSPI_Write_byte(sSPICmd_EN4B,SPI_Channel_0,TRUE); // Enter 4 byte mode.
		SSPI_Write_byte(sSPICmd_PageProgram_4B,SPI_Channel_0,FALSE); // Page Program
		SSPI_Write_byte((BYTE)((SSPI_FIFO_Write_Addr & 0xFF000000)>>24),SPI_Channel_0,FALSE);
		SSPI_Write_byte((BYTE)((SSPI_FIFO_Write_Addr & 0x00FF0000)>>16),SPI_Channel_0,FALSE);
		SSPI_Write_byte((BYTE)((SSPI_FIFO_Write_Addr & 0x0000FF00)>> 8),SPI_Channel_0,FALSE);
		SSPI_Write_byte((BYTE)((SSPI_FIFO_Write_Addr & 0x000000FF)>> 0),SPI_Channel_0,FALSE);
	}

	//LEPS = 0x00;      // 2606 page size[10:3] - 0000 0001xxx +1  -> 8 byte
	//LEPS = 0xFF;      // 2606 page size[10:3] - 111 1111 1xxx+1  -> 2048 byte
	LEPS = 0x1F;        // 2606 page size[10:3] - 000 1111 1xxx+1  -> 256 byte
	//LEFBA = 0x0E;    // 2609[6:0] base address[14:08] - 0x00800E00 (0x00800000 ~ 0x0083FF00)
	//LEFBA2 = 0x00;   // 2609[2:0] base address[17:15]
	LEFBA  = (BYTE)((wDLM_Addr >> 8)&0x7F);
	LEFBA2 = (BYTE)((wDLM_Addr>> 15)&0x07);
	// -2609[7]=1, Big Endian Enable(BEE)
	SET_MASK(LEFBA,BEE);
	// -2602[2]=0, write cmd
	CLEAR_MASK(SPICTRL2,CHRW);
	// -2602[1]=0, Non-Blocking Selection
	CLEAR_MASK(SPICTRL2, BLKSEL);
	// -2604[4]=1, Write 1 to clear Byte Done interrupt status */
	SET_MASK(SPICTRL3, BYTEDONEIS);
	// -260B[3] write 1 to GSCLK interrupt Status
	SET_MASK(LEFC, GSIIS);
	// -260B[1]=0, disable stop Terminate FIFO
	CLEAR_MASK(LEFC,W1TTX);
	// -2624[7]=1, GSCLK End Point Interrupt Enable
	GSMDHKA = (GSEDHKIE+GSEDHK2);
	// 260B[0] write 1 to start
	LEFC = W1STXF;

	do
	{
		_nop_();
		_nop_();
		_nop_();
		// -260B[3] returns 1b: GSCLK interrupt Status
	}
	while (IS_MASK_CLEAR(LEFC,GSIIS));

	// -260B[1]=1, Write 1 to stop Terminate FIFO
	SET_MASK(LEFC,W1TTX);
	// -2624[7]=0, GSCLK End Point Interrupt Disable
	GSMDHKA= 0x00;
	// -260B[3] write 1 to GSCLK interrupt Status
	SET_MASK(LEFC, GSIIS);
	// [4]
	SPITransmissionEnd();
#if 1 //Evaluate for yourself 
	SSPI0_Check_Device_Ready_Func();
#endif
	// #
	return 0xFA;
}
