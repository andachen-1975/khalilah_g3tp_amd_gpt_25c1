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



static void OEM_BOOTBLOCK BBK_InitTimers(void);



//----------------------------------------------------------------------------
// FUNCTION: Boot block main function
//----------------------------------------------------------------------------
void OEM_BOOTBLOCK bbk_main(void)
{
	BBK_DisableAllInterrupt();
	_init_sp_();
#ifdef PWRSW_8S_HWRST_SUPPORT   //
	pwr_btn_hw_reset(PWRSW_8S_HWRST_SUPPORT);
#endif
	RSTStatus = RSTS;
	SPCTRL4Status = SPCTRL4;
	BBK_ChangePLLFrequency(ProjectPLLSetting);
#ifdef BBK_PROTECT_SUPPORT
	BBK_Mirror_SPITriState();//Tri state
	Protect_Eflash_Area();
#else
	BBK_Mirror_SPITriState();//Tri state
#endif
	BBK_InitGPIO();
	BBK_InitTimers();
#ifdef BBK_CHECKSUM_SUPPORT
	BBK_Direct_Map_Core_Flash1();

	if (BBK_CalculateChkSumbyIndirect(0x2000,0x3EFFD,0x3EFFE,0x3EFFF)!=0x0000)
	{
		BBK_DisableCacheDma();
		BBK_CheckSumFailProcess();
	}

	BBK_DisableCacheDma();
	//
#endif
	//BBK_CheckSumFailProcess();
	main();           // Jump to 0x2000, Start up
}



//-------------------------------------------------------------------------------------------------
// Below routines are for normal and BBK compiled to link each other address. (For keil C compile)
//-------------------------------------------------------------------------------------------------

void OEM_BOOTBLOCK BBK_EC_Indirect_Selection(BYTE selection)
{
	if (selection==SPI_selection_internal)  /* Internal */
	{
		EC_Indirect_Selection = 0x4F;
	}
	else                                    /* external */
	{
		EC_Indirect_Selection = 0x0F;
	}
}


void OEM_BOOTBLOCK BBK_Mirror_SPITriState(void)
{
	CLEAR_MASK(FLHCTRL3R,BIT(3));   //DISABLE FSPI
	SET_MASK(FLHCTRL3R, BIT(0));    //SPI Pin Tri-State
	CLEAR_MASK(FLHCTRL3R,BIT(4));   //Write Clear S/W mirror Code
	SET_MASK(HINSTC1, BIT(6));      //Scan e-flash control byte and 16 byte Signature
	SET_MASK(FLHCTRL3R,BIT(7));     //Write Clear Mirror Code Dismatch.
	//Disable SPI PCH power
	S5_ON_CTRL = OUTPUT;
	S5_OFF();
	//Resume reset on
	RSMRST_CTRL = OUTPUT;
	RSMRST_ON();
	BBK_EC_Indirect_Selection(SPI_selection_internal);
}


static void OEM_BOOTBLOCK BBK_InitTimers(void)
{
	/* setup ET4 for 1ms timer */
	/* Prescaler 32.768KHz */
	ET1PSR = ETPS_32_768_KHz;
	/* 1ms of 32.768KHz */
	ET1CNTLHR = 0x00;
	ET1CNTLLR = 32;
	ET4PSR = ETPS_32_768_KHz;
	/* 5ms of 32.768KHz */
	ET4CNTLLR = 32 * 5;
	Timer1msCounter = 0x00;
}


#if 0

//-------------------------------------------------------------------------------------------------
// BBK_CheckEnterBootBlockMode :
// The routine Will check into boot block or normal mode.
//-------------------------------------------------------------------------------------------------

void OEM_BOOTBLOCK BBK_Initialization(void)
{
	BBK_InitClearInternalRam(); // To chear internel ram
	BBK_InitClearExternalRam(); // To chear externel ram
	BBK_InitTimers();
	BBK_InitRegs();
	BBK_InitSio(); // BBK_initsio_table
	BBK_ACPI();
}




//const struct REG_INIT_DEF code reg_init_table[] =
const OEM_BOOTBLOCK sREG_INIT_DEF bbk_reg_init_table[] =
{
	{ &DCache,0x03               },         // Disable 256 bytes cache
	// HOST interface
	{ &SPCTRL1,INIT_I2EC			},		// Enable I2EC R/W
	{ &BADRSEL,INIT_BADR			},		// Base address select 0b00:2E 2F 0b01:4E 4F 0b10:User define
	{ &SWCBALR,INIT_SWCBALR 		},
	{ &SWCBAHR,INIT_SWCBAHR 		},
	{ &SPECTRL2,0x20				},
	{ &RSTS,0x47               		},
	{ &SPECTRL4,0x07               	},        //20140325 Reset From PWRSW8S
#ifdef Support_Mirror_code
	{ &HINSTC2,0x30               },        //For Host Indirect cycle /LPC memory cycle      target select to E-Flash
#endif
	{ &KBIRQR,0x00               },         // Disable KBC IRQ
	{ &KBHICR,BIT3+BIT6          },         // KBC port control IBFCIE+PMICIE
	{ &PM1CTL,BIT0+BIT6          },         // EC port control  IBFCIE+SCI low active
	{ &PM2CTL,BIT0+BIT6          },         // EC port2 control IBFCIE+SCI low active
#ifdef PMC3_Support
	{ &PM3CTL,BIT0               },         // PMC3 input buffer full interrupt enable
#endif
};


void OEM_BOOTBLOCK BBK_InitRegs(void)
{
	uchar_8 *Tmp_XPntr;
	UINT8 index = 0x00;

	while (index < (sizeof(bbk_reg_init_table)/sizeof(sREG_INIT_DEF)))
	{
		Tmp_XPntr = bbk_reg_init_table[index].address;
		*Tmp_XPntr = bbk_reg_init_table[index].initdata;
		index ++;
	}
}




const BYTE OEM_BOOTBLOCK BBK_initsio_table[]=
{
	// Configure and Enable Logical Device 06h(KBD)
	0x07,0x06,  // Select Logical Device 06h(KBD)
	0x70,0x01,  // Set IRQ=01h for Logical Device 06h(KBD)
	0x30,0x01,  // Enable Logical Device 06h(Mouse)
	// Configure and Enable Logical Device 05h(Mouse)
	0x07,0x05,  // Select Logical Device 05h(Mouse)
	0x70,0x0C,  // Set IRQ=0Ch for Logical Device 05h(Mouse)
	0x30,0x01,  // Enable Logical Device 05h(Mouse)
	// Enable Logical Device 11h(PM1)
	0x07,0x11,  // Select Logical Device 11h(PM1)
	0x70,0x00,  // Clear IRQ=0 for  Logical Device 11h(PM1)
	0x30,0x01,  // Enable Logical Device 11h(PM1)
	// Enable Logical Device 12h(PM2)
	0x07,0x12,  // Select Logical Device 12h(PM2)
	0x70,0x00,  // Clear IRQ=0 for  Logical Device 12h(PM2)
	0x30,0x01,  // Enable Logical Device 12h(PM2)
	// Enable Logical Device 04h(MSWC)
	0x07,0x04,  // Logical Device 04h(MSWC)
	0x30,0x00,  // Enable MSWC


	0x07,0x10,  // Logical Device 10h(BRAM)
	//  0x60 ,0x03,
	//  0x61 ,0x82, // BRAMLD address is 0x380 (index) and 0x381 (data)
	0x62,0x03,
	0x63,0x80,  // BRAMLD address is 0x380 (index) and 0x381 (data)
	0xF3,0x80,  // BRAMLD address is 0x380 (index) and 0x381 (data) +20121208 for 8528 mailbox
	//#if (EC80PortDebug)   // 20120405_1
#if (SUPPORT_SIO_BRAMP80)   // 20120405_1
	0xF3,(EC_P80_Value|0x80),  // P80 begin index of logical device     P80 value begin of BRAM
	0xF4,EC_P80_Value,  // P80 end index of logical device      P80 value end of BRAM
	0xF5,EC_P80_Index,  // P80 current index                    P80 value index of BRAM
#endif
	0x30,0x01,  // Enable BRAM

	// Enable Logical Device 0Fh(Shared Memory)
	0x07,0x0F,  // Logical Device 0Fh(Shared Memory)
	0x60, 0x02, // I/O Base Address 200h
	0x61, 0x00, //
	0xF4,0x09,  // MSWC Shared Memory
	0x30,0x01,  // MSWC Shared Memory


};
//----------------------------------------------------------------------------
// Init super IO function
//----------------------------------------------------------------------------
void OEM_BOOTBLOCK BBK_InitSio(void)
{
	//BYTE code * data_pntr;
	const CBYTE *data_pntr;
	BYTE cnt;
	SET_MASK(LSIOHA,LKCFG);
	SET_MASK(IBMAE,CFGAE);
	SET_MASK(IBCTL,CSAE);
	cnt=0;
	data_pntr=BBK_initsio_table;

	while (cnt < (sizeof(BBK_initsio_table)/2))
	{
		IHIOA=0;              // Set indirect Host I/O Address
		IHD=*data_pntr;

		while (IS_MASK_SET(IBCTL,CWIB));

		data_pntr ++;
		IHIOA=1;              // Set indirect Host I/O Address
		IHD=*data_pntr;

		while (IS_MASK_SET(IBCTL,CWIB));

		data_pntr ++;
		cnt ++;
	}

	CLEAR_MASK(LSIOHA,LKCFG);
	CLEAR_MASK(IBMAE,CFGAE);
	CLEAR_MASK(IBCTL,CSAE);
}




//----------------------------------------------------------------------------
// Name: BBK_InitClearInternalRam
// Description: Clear internal RAM from 0x20 to 0xBF
//----------------------------------------------------------------------------
void OEM_BOOTBLOCK BBK_InitClearInternalRam(void)
{
	//	IIBYTE *iibRamIndex;
	//	iibRamIndex = 0x20;
	//
	//	while (iibRamIndex<0xC0)        // Clear internal RAM (0x20~0xBF)
	//	{
	//		*iibRamIndex=0;
	//		iibRamIndex ++;
	//	}
}

//----------------------------------------------------------------------------
// Name: BBK_InitClearExternalRam
// Description: Clear external RAM from 0x000 to 0x0FF
//----------------------------------------------------------------------------
void OEM_BOOTBLOCK BBK_InitClearExternalRam(void)
{
	//	Tmp_XPntr = 0X00;
	//
	//	while (Tmp_XPntr<0x1000) // Clear external ram (0x000~0xFFF)
	//	{
	//		*Tmp_XPntr=0;
	//		Tmp_XPntr ++;
	//	}
	//
	//	Tmp_XPntr = 0X9000;
	//
	//	while (Tmp_XPntr<0x9800) // Clear external ram (0x9000~0x97FF)
	//	{
	//		*Tmp_XPntr=0;
	//		Tmp_XPntr ++;
	//	}
}

void OEM_BOOTBLOCK BBK_ACPI(void)
{
	u8System_Pwr_State=SYSTEM_S5;
}




#endif

//-----------------------------------------------------------------
// Boot block cache dma function
//-----------------------------------------------------------------
void OEM_BOOTBLOCK BBK_CacheDma(BYTE num,DWORD addr)
{
	SCRA0H = 0x80;
	SCRA0L = 0x00;
	SCRA0M = (unsigned char)((addr & 0x0000FC00) >> 8);
	SCRA0H = (unsigned char)((addr & 0x00FF0000) >> 16);
}

void OEM_BOOTBLOCK BBK_DisableCacheDma(void)
{
	//if (ECHIPID2==0x12)
	//{
	//	REG_2049 = 0x60;
	//}
	SCRA0H = 0x0F;
}



#ifdef BBK_PROTECT_SUPPORT


const OEM_BOOTBLOCK_RODATA UINT8 ProtectEflash_TBL[]=
{
	0xF1,BBkMirrorSize,     // enable Protect zone , Mirror size reference by this byte
	0xFC,0xA5, //Protect signature
	0xFD,0xA5, //Protect signature
	0xFE,0x5A, //Protect signature
	0xFF,0x5A, //Protect signature
	//DBGR
	//  0xF4 ,0xFE,//0000h ~ 1FFFh  write protect
	//HOST
	0xF5,0xFE, //0000h ~ 1FFFh  write protect
	//EC
	//  0xF3 ,0xFE,//0000h ~ 1FFFh  write protect
};



#ifdef EC_INDIRECT_FOLLOW

//----------------------------------------------------------------------------
// The function of protect eflash
//----------------------------------------------------------------------------
void OEM_BOOTBLOCK Protect_Eflash_Area(void)
{
	BYTE i,NeedWrite = 0;
	BYTE idx = 0;
	BYTE erase_cmd = SPICmd_Erase1KByte;
	BYTE target_addr = 0x03;

	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)>CnstFLHCTRL5R_EFlash_Size_256K)
	{
		erase_cmd = SPICmd_Erase4KByte;
	}

	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)==CnstFLHCTRL5R_EFlash_Size_256K)
	{
		target_addr = 0x3;
	}
	else if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)==CnstFLHCTRL5R_EFlash_Size_512K)
	{
		target_addr = 0x7;
	}
	else if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)==CnstFLHCTRL5R_EFlash_Size_1MK)
	{
		target_addr = 0xf;
	}
	else
	{
		return;
	}

	SPIID = 0x33;
	BBK_Direct_Map_Core_Flash1();
	BBK_SPI_Read_ID();
	//#if (EC_CODE_SIZE == EC_128KB)
	//	SPIAddrCycle[0] = 0x01;
	//#else
	SPIAddrCycle[0] = target_addr;
	//#endif
	SPIAddrCycle[1] = 0xFF;
	SPIAddrCycle[2] = 0x00;
	SPIDataPointer = SPIBuffer;
	BBK_SPI_Read_256Bytes();
	BBK_Direct_Map_Core_Flash2();

	for (i=0 ; i<(sizeof(ProtectEflash_TBL)/2); i++)
	{
		idx = ProtectEflash_TBL[i*2];

		if (SPIBuffer[idx] != ProtectEflash_TBL[i*2+1])
		{
			NeedWrite = 1;
			SPIBuffer[idx] = ProtectEflash_TBL[i*2+1];
		}
	}

	if (NeedWrite)
	{
		/* eflash >256 k , write unlock status need 2 bytes*/
		if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)<=CnstFLHCTRL5R_EFlash_Size_256K)
		{
			SPIWriteStatus = SPIStatus_UnlockAll;
			//BBK_CacheDma(0,BBK_SPI_Write_Status);
			BBK_SPI_Write_Status();
		}

		//BBK_CacheDma(0,BBK_SPI_Write_Enable);
		BBK_SPI_Write_Enable_ctrl(1);
		SPIAEraseCmd = erase_cmd;
		//#if (EC_CODE_SIZE == EC_128KB)
		//		SPIAddrCycle[0] = 0x01;
		//#else
		SPIAddrCycle[0] = target_addr;

		//#endif
		if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)>CnstFLHCTRL5R_EFlash_Size_256K)
		{
			// 4k base
			SPIAddrCycle[1] = 0xF0;
		}
		else
		{
			SPIAddrCycle[1] = 0xFC;
		}

		SPIAddrCycle[2] = 0x00;
		//BBK_CacheDma(0,BBK_SPI_Erase);
		BBK_SPI_Erase();
		//BBK_CacheDma(0,BBK_SPI_Write_Enable);
		//BBK_SPI_Write_Enable();
		BBK_SPI_Write_Enable_ctrl(1);
		SPIDataPointer = SPIBuffer;
		//#if (EC_CODE_SIZE == EC_128KB)
		//		SPIAddrCycle[0] = 0x01;
		//#else
		SPIAddrCycle[0] = target_addr;
		//#endif
		SPIAddrCycle[1] = 0xFF;
		SPIAddrCycle[2] = 0x00;

		//BBK_CacheDma(0,BBK_SPI_Write_256Bytes);
		if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)>CnstFLHCTRL5R_EFlash_Size_256K)
		{
			BBK_SPI_Write_256Bytes_common();
		}
		else
		{
			BBK_SPI_Write_256Bytes_aai();
		}

		BBK_SPI_Write_Enable_ctrl(0);
		SET_MASK(HINSTC1,SCECB);    // Rescan 16 byte signature
		SET_MASK(FLHCTRL3R,BIT7);
	}
}

#else
//----------------------------------------------------------------------------
// The function of protect eflash
//----------------------------------------------------------------------------
void OEM_BOOTBLOCK Protect_Eflash_Area(void)
{
	BYTE i,NeedWrite = 0;
	BYTE idx = 0;
	BYTE erase_cmd = SPICmd_Erase1KByte;
	DWORD target_addr = 0x3ff00;

	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)>CnstFLHCTRL5R_EFlash_Size_256K)
	{
		erase_cmd = SPICmd_Erase4KByte;
	}

	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)==CnstFLHCTRL5R_EFlash_Size_256K)
	{
		target_addr = 0x3ff00;
	}
	else if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)==CnstFLHCTRL5R_EFlash_Size_512K)
	{
		target_addr = 0x7ff00;
	}
	else if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)==CnstFLHCTRL5R_EFlash_Size_1MK)
	{
		target_addr = 0xfff00;
	}
	else
	{
		return;
	}

	BBK_M1K_READ(DIR_EFLH, target_addr, (DWORD)SPIBuffer, 256);

	for (i=0 ; i<(sizeof(ProtectEflash_TBL)/2); i++)
	{
		idx = ProtectEflash_TBL[i*2];

		if (SPIBuffer[idx] != ProtectEflash_TBL[i*2+1])
		{
			NeedWrite = 1;
			SPIBuffer[idx] = ProtectEflash_TBL[i*2+1];
		}
	}

	if (NeedWrite)
	{
		BBK_M1K_ERASE(DIR_EFLH, (DWORD)target_addr,0);
		BBK_M1K_PROG(DIR_EFLH, (DWORD)SPIBuffer, (target_addr), 256);
		SET_MASK(HINSTC1,SCECB);    // Rescan 16 byte signature
		SET_MASK(FLHCTRL3R,BIT7);
	}
}

#endif


#endif




