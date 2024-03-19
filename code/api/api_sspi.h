/*
 * ****************************************************************************
 * api_sspi.h
 * Version, 1.10
 * Note, To link [api_xxx.o] if related api function be used.
 * ****************************************************************************
 */

#ifndef API_SSPI_H
#define API_SSPI_H

/*
 * ****************************************************************************
 * definition
 * ****************************************************************************
 */
#define SPI_Channel_0 0x00
#define SPI_Channel_1 0x01
#define SPI_Channel_0N1 0x02

#define SPI_SupportBusy 0x01
#define SPI_NoSupportBusy 0x00

#define SSCK GPCRA6
#define SMOSI GPCRC6
#define SMISO GPCRC4
#define SSCE1 GPCRH7
#define SSCE0 GPCRJ7

#define sSPICmd_Read 0x03
#define sSPICmd_FastRead 0x0B
#define sSPICmd_PageProgram 0x02
#define sSPICmd_ChipErase 0x60  // 0x60 or 0xC7
#define sSPICmd_Block64kErase 0xD8  // 1block : 64K
#define sSPICmd_Block32kErase 0x52  // 1block : 32K
#define sSPICmd_SectorErase 0x20    // 1sector : 4K 

#define sSPICmd_Read_4B 0x13
#define sSPICmd_FastRead_4B 0x0C
#define sSPICmd_PageProgram_4B 0x12
#define sSPICmd_Block64kErasec_4B 0xDC  // 1block : 64K
#define sSPICmd_Block32kErase_4B 0x5C  // 1block : 32K
#define sSPICmd_SectorErase_4B 0x21    // 1sector : 4K 

#define sSPICmd_WREN 0x06  // Write Enable
#define sSPICmd_WRDI 0x04  // Write Disable
#define sSPICmd_EN4B 0xB7  // Enter 4-byte mode
#define sSPICmd_EX4B 0xE9  // Exit  4-byte mode
#define sSPICmd_Dummy 0x00

#define sSPICmd_RDSR 0x05  // Read Status reg.
#define sSPIbit_WIP  BIT0  // Write in progress bit. 1b: Write Operation(Busy)
#define sSPIbit_WEL  BIT1  // Write enable latch     1b: Write Enable

/*
 * ****************************************************************************
 * function prototype
 * ****************************************************************************
 */
extern void Init_SPIInterface(BYTE channel, BYTE supportbusy);
extern void Disable_SPIInterface(BYTE channel);
extern void Enable_SPIInterface(void);
extern void SPITransmissionEnd(void);
extern void SPIWriteByte(BYTE spidata, BYTE channel);
extern void SPIWriteWord(BYTE MSB, BYTE LSB, BYTE channel);
extern BYTE SPIReadByte(BYTE channel);
extern WORD SPIReadWord(BYTE channel);

extern void SSPI0_init(void);
extern BYTE SSPI0_ChipErase_Func(void);
extern BYTE SSPI0_SectorErase_Func(DWORD SSPI_SectorErase_Addr);
extern BYTE SSPI0_FIFO_FastRead_Func(DWORD SSPI_FIFO_Read_Addr, WORD wDLM_Addr, WORD wRCount);
extern BYTE SSPI0_FIFO_PageProgram_Func(DWORD SSPI_FIFO_Write_Addr, WORD wDLM_Addr);



#endif
