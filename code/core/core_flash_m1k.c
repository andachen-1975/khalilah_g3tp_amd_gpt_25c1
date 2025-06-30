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

#ifndef EC_INDIRECT_FOLLOW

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

		if (RamcodeCmd==0xFB)
		{
			if (RamCodePort==0x66)
			{
				PM1DO = ((M1K_DLMBase&0xFC00)>>8);    // Read M1K buffer offset
			}
		}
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


/*
 * The function for oem code write spi status
 */
void Do_SPI_Write_Status(BYTE statusvalue)
{
}



/*
 * The function for oem code read spi ID (command 0x9F)
 *      Note : SPI ID always save to array SPIIDBuf[]
 */
void Do_SPI_Read_ID(void)
{
	SPIID = WinbondID;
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
	M1K_ERASE(M1K_path_dir(),ulSPIAddress,0);	// always 4k
}


/*
 * The function for oem code spi write enable
 */
void Do_SPI_Write_Enable(void)
{
}

/*
 * The function for oem code spi write disable
 */
void Do_SPI_Write_Disable(void)
{
}


void Do_SPI_Write_Byte(UINT8 *DataPointer, UINT32 ulSPIAddress)
{
	M1K_PROG_HDL(M1K_path_dir(),(DWORD)DataPointer,ulSPIAddress,1);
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
	M1K_PROG_HDL(M1K_path_dir(),(DWORD)DataPointer,ulSPIAddress,256);
}

/*
 * The function for oem code read spi 256 bytes to external memory
 *      Input : 1 DataPointer --> Pointe to external memory
 *              2 Addr2    --> A23 ~ A16
 *              3 Addr1    --> A15 ~ A8
 *              4 Addr0    --> A7  ~ A0
 */
void Do_SPI_Read_256Bytes(UINT8 *DataPointer, UINT32 ulSPIAddress)
{
	if (M1K_path_dir()==DIR_SPI0)
	{
		FSPI_3BYTE_Mode();

		if (((ulSPIAddress >> 24) & 0x0F)!=0x00)
		{
			FSPI_4BYTE_Mode();
		}
	}

	M1K_READ(M1K_path_dir(), ulSPIAddress, (DWORD)DataPointer, 256);

	if (M1K_path_dir()==DIR_SPI0)
	{
		if (((ulSPIAddress >> 24) & 0x0F)!=0x00)
		{
			FSPI_3BYTE_Mode();
		}
	}
}




#endif


