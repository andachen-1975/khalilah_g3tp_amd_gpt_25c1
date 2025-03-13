/*
 * ****************************************************************************
 * core_flash.h
 * ****************************************************************************
 */

#ifndef CORE_FLASH_H
#define CORE_FLASH_H

/*
 * ****************************************************************************
 * definition
 * ****************************************************************************
 */
#define SSTID 					0xBF
#define SSTID_Old 				0x01
#define ITE8587                 0xFF
#define	WinbondID				0xEF

/*
 * ****************************************************************************
 * function prototype
 * ****************************************************************************
 */
extern void ITE_Flash_Utility(void);
extern void FlashECCode(void);
extern void Reset_Immu_Tag_Sram(void);

extern void ECIndirectFastRead(BYTE add2, BYTE add1, BYTE add0, BYTE selection,
							   WORD length, BYTE *bufferindex);
extern void Init_EC_Indirect_Selection(BYTE selection);
extern void Direct_Map_Core_Flash(void);
extern void Direct_Map_Core_Flash2(void);
extern void Direct_Map_Core_Flash3(void);
extern void CacheDma(BYTE sramnum, DWORD addr, BYTE option);
extern void  DisableCacheDma(void);

// Flash
extern void spi_erase(unsigned char ucSPIEraseCmd, unsigned long ulSPIAddress);
extern void spi_write_enable_disable(unsigned char Ctrl);
extern void SPI_Write_Word(unsigned char *data_buf, unsigned char data_length, unsigned long ulSPIAddress);
extern void SPI_Write_Byte(unsigned char *data_buf, unsigned long ulSPIAddress);
extern void SPI_Exit4BMode(void);

// eFlash
extern void eflash_rescan_signature(void);
extern void Do_SPI_Read_Status(void);
extern void Do_SPI_Write_Status(BYTE statusvalue);
extern void Do_SPI_Read_ID(void);
extern void Do_SPI_Read_ID_WithTimeout(void);
extern void Do_SPI_Erase(BYTE EraseCmd, UINT32 ulSPIAddress);
extern void Do_SPI_Write_256Bytes(UINT8 *DataPointer, UINT32 ulSPIAddress);
extern void Do_SPI_Write_Byte(UINT8 *DataPointer, UINT32 ulSPIAddress);
extern void Do_SPI_Read_256Bytes(UINT8 *DataPointer, UINT32 ulSPIAddress);
extern void Do_SPI_Write_Enable(void);
extern void Do_SPI_Write_Disable(void);


extern void flash_update_loop(void);
void Code_Mirror(void);

#endif
