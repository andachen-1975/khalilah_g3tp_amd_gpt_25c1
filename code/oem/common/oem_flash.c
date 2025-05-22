/*
 * TITLE: OEM_FLASH.C - api flash access function code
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
#define DEBUG_EC_FLASH			FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_FLASH)
	#define ECFLASH_RamDebug(x)		RamDebug(x)
#else
	#define ECFLASH_RamDebug(x)   	{}
#endif

#if (HP_BAT_SAFETY_SUPPORT)
	#define EC_BATLCOK_ADDR         0x474050
#endif

/*
 *
 */
void SetLPCClockFreeRun(void)
{
#ifndef CONFIG_ESPI_INTERFACE
	GPCRH0 = OUTPUT;
	CLEAR_MASK(GPDRH,BIT(0));
#endif
}


#if 0
/*
 * The function of flashing
 */
void CORE_FLASH_CODE2 RamCode(void)
{
	KBHICR &= 0xFC;
	RamcodeCmd = 0x00;
	//SET_MASK(SMECCS,HOSTWA);    	/* Host write allow */
	SET_MASK(SMECCS,SMECCS_HOSTWA);    	/* Host write allow */

	switch (RamCodePort)
	{
	case 0x64 :
		KBHIKDOR = 0xFA;
		break;

	case 0x66 :
		PM1DO = 0xFA;
		break;

	case 0x6C :
		PM2DO = 0xFA;
		break;
	}

	while (1)
	{
#ifdef PWRSW_8S_HWRST_SUPPORT
		/* reset PWSW1EN2 */
		SET_MASK(GCR9, BIT2);
#endif /* (PWRSW_8S_HWRST_SUPPORT) */

		switch (RamCodePort)
		{
		case 0x64 :
			if (IS_MASK_CLEAR(KBHISR,IBF))
			{
				continue;
			}

			if (IS_MASK_CLEAR(KBHISR,C_D))
			{
				RamcodeCmd = KBHIDIR;
				continue;
			}
			else
			{
				RamcodeCmd = KBHIDIR;
			}

			break;

		case 0x66:
			if (IS_MASK_CLEAR(PM1STS,P_IBF))
			{
				continue;
			}

			if (IS_MASK_CLEAR(PM1STS,P_C_D))
			{
				RamcodeCmd = PM1DI;
				continue;
			}
			else
			{
				RamcodeCmd = PM1DI;
			}

			break;

		case 0x6C :
			if (IS_MASK_CLEAR(PM2STS,P_IBF))
			{
				continue;
			}

			if (IS_MASK_CLEAR(PM2STS,P_C_D))
			{
				RamcodeCmd = PM2DI;
				continue;
			}
			else
			{
				RamcodeCmd = PM2DI;
			}

			break;
		}

		if (RamcodeCmd == 0x55)
		{
			WinFlashMark = 0x33;
			break;
		}
	}

	CLEAR_MASK(SMECCS,SMECCS_HOSTWA);  /* Host write not allow */
	//CLEAR_MASK(SMECCS,HOSTWA);  /* Host write not allow */
	_nop_();
	GPCRH0 = ALT;
	main();
}

/*
 * The function of flashing with time out
 */
void CORE_FLASH_CODE2 RamCodeWithTimeOut(void)
{
	u8ESCD_Timer = 0x00;
	RamcodeCmd = 0x00;
	SET_MASK(SMECCS,SMECCS_HOSTWA);    /* Host write allow */
	//SET_MASK(SMECCS,HOSTWA);    /* Host write allow */
	Enable_ETimer_T(80);		/* To enable 80ms time-out timer */

	switch (RamCodePort)
	{
	case 0x64 :
		KBHIKDOR = 0xFA;
		break;

	case 0x66 :
		PM1DO = 0xFA;
		break;

	case 0x6C :
		PM2DO = 0xFA;
		break;
	}

	while (1)
	{
		if (Check_ETimer_T_Overflow()==ExTimerOverflow)
		{
			if (++u8ESCD_Timer>25)       /* Time out (2sec) */
			{
				WinFlashMark = 0xDD;    /* Wake up */
				break;
			}
			else
			{
				Enable_ETimer_T(80);
			}
		}

		switch (RamCodePort)
		{
		case 0x64 :
			if (IS_MASK_CLEAR(KBHISR,IBF))
			{
				continue;
			}

			if (IS_MASK_CLEAR(KBHISR,C_D))
			{
				RamcodeCmd = KBHIDIR;
				continue;
			}
			else
			{
				RamcodeCmd = KBHIDIR;
			}

			break;

		case 0x66 :
			if (IS_MASK_CLEAR(PM1STS,P_IBF))
			{
				continue;
			}

			if (IS_MASK_CLEAR(PM1STS,P_C_D))
			{
				RamcodeCmd = PM1DI;
				continue;
			}
			else
			{
				RamcodeCmd = PM1DI;
			}

			break;

		case 0x6C :
			if (IS_MASK_CLEAR(PM2STS,P_IBF))
			{
				continue;
			}

			if (IS_MASK_CLEAR(PM2STS,P_C_D))
			{
				RamcodeCmd = PM2DI;
				continue;
			}
			else
			{
				RamcodeCmd = PM2DI;
			}

			break;
		}

		if (RamcodeCmd == 0x55)
		{
			WinFlashMark = 0x33;
			break;
		}
	}

	CLEAR_MASK(SMECCS,SMECCS_HOSTWA);    /* Host write not allow */
	//CLEAR_MASK(SMECCS,HOSTWA);  /* Host write not allow */
	Stop_ETimer_T();			/* To stop timer */
	GPCRH0 = ALT;
	main();
}
#else
/*
 * The function of flashing
 */
void CORE_FLASH_CODE2 RamCode(UINT8 with_timeout)
{
	if (with_timeout)
	{
		u8ESCD_Timer = 0;
		Enable_ETimer_T(80);		/* To enable 80ms time-out timer */
	}
	else
	{
		KBHICR &= 0xFC;
	}

	RamcodeCmd = 0x00;
	//SET_MASK(SMECCS,HOSTWA);    	/* Host write allow */
	SET_MASK(SMECCS,SMECCS_HOSTWA);    	/* Host write allow */

	switch (RamCodePort)
	{
	case 0x64 :
		KBHIKDOR = 0xFA;
		break;

	case 0x66 :
		PM1DO = 0xFA;
		break;

	case 0x6C :
		PM2DO = 0xFA;
		break;
	}

	while (1)
	{
		if (with_timeout)
		{
			if (Check_ETimer_T_Overflow()==ExTimerOverflow)
			{
				if (++u8ESCD_Timer>25)       /* Time out (2sec) */
				{
					WinFlashMark = 0xDD;    /* Wake up */
					break;
				}
				else
				{
					Enable_ETimer_T(80);
				}
			}
		}
		else
		{
#ifdef PWRSW_8S_HWRST_SUPPORT
			/* reset PWSW1EN2 */
			SET_MASK(GCR9, BIT2);
#endif /* (PWRSW_8S_HWRST_SUPPORT) */
		}

		switch (RamCodePort)
		{
		case 0x64 :
			if (IS_MASK_CLEAR(KBHISR,IBF))
			{
				continue;
			}

			if (IS_MASK_CLEAR(KBHISR,C_D))
			{
				RamcodeCmd = KBHIDIR;
				continue;
			}
			else
			{
				RamcodeCmd = KBHIDIR;
			}

			break;

		case 0x66:
			if (IS_MASK_CLEAR(PM1STS,P_IBF))
			{
				continue;
			}

			if (IS_MASK_CLEAR(PM1STS,P_C_D))
			{
				RamcodeCmd = PM1DI;
				continue;
			}
			else
			{
				RamcodeCmd = PM1DI;
			}

			break;

		case 0x6C :
			if (IS_MASK_CLEAR(PM2STS,P_IBF))
			{
				continue;
			}

			if (IS_MASK_CLEAR(PM2STS,P_C_D))
			{
				RamcodeCmd = PM2DI;
				continue;
			}
			else
			{
				RamcodeCmd = PM2DI;
			}

			break;
		}

		if (RamcodeCmd == 0x55)
		{
			WinFlashMark = 0x33;
			break;
		}
	}

	CLEAR_MASK(SMECCS,SMECCS_HOSTWA);  /* Host write not allow */
	//CLEAR_MASK(SMECCS,HOSTWA);  /* Host write not allow */
	_nop_();
#ifndef CONFIG_ESPI_INTERFACE
	GPCRH0 = ALT;
#endif
	main();
}

#endif

/*
 * The function of Scratch rom
 */
void RamProgram(UINT8 useport, UINT8 ESCD)
{
#if (EC_EXTWD_SUPPORT)
	DisableExternalWDT();
#endif
#if (EC_PORT_80H_DEBUG)
	//TODO SendByte(0xEC);      /* in follow mode */
#endif
#ifdef MIRROR_CODE_SUPPORT
	/*
	 * For Host Indirect cycle /LPC memory cycle
	 * target select to E-Flash
	 */
	HINSTC2 |= 0x30;
#endif /* (MIRROR_CODE_SUPPORT) */
	SetLPCClockFreeRun();
	/*
	 * SRAM 0x0046, save command come from, ex: 64,66,6C port
	 */
	RamCodePort = useport;
	DisableAllInterrupt();

	switch (ESCD)
	{
	case UpdateESCD :
#ifndef Support_eRPMC
		Direct_Map_Core_Flash2();
		RamCode(1);
		DisableCacheDma();
#else
		RamCode(1);
#endif
		break;

	default:
#ifndef Support_eRPMC
		Direct_Map_Core_Flash2();
		RamCode(0);
		DisableCacheDma();
#else
		RamCode(0);
#endif
		break;
	}
}

#ifdef MIRROR_CODE_SUPPORT
#ifdef MIRROR_WRITEONCE_SUPPORT
/*
 * The function of Mirror code , Write E-Flash Mirror size = 0
 */
void Mirror_WriteOnce(void)
{
	Do_SPI_Read_ID();
	Do_SPI_Read_256Bytes(SPIBuffer,0x0);

	if (SPIBuffer[0x4D] != 0x00)
	{
		SPIBuffer[0x4D] = 0x00;
		Do_SPI_Write_Status(SPIStatus_UnlockAll);
		Do_SPI_Write_Enable();
		Do_SPI_Write_256Bytes(SPIBuffer,(UINT32)0x000000);
		Do_SPI_Write_Disable();
	}

	DisableAllInterrupt();
}
#endif /* (MIRROR_WRITEONCE_SUPPORT) */

void ec_select_internal_spi(void)
{
	Init_EC_Indirect_Selection(SPI_selection_internal);
	CLEAR_MASK(FLHCTRL3R,BIT(3));   /* DISABLE FSPI */
	SET_MASK(FLHCTRL3R, BIT(0));    /* SPI Pin Tri-State */
	CLEAR_MASK(FLHCTRL3R,BIT(4));   /* Write Clear S/W mirror Code */
	//SET_MASK(HINSTC1, BIT(6));      /* Scan e-flash control byte and 16 byte Signature */
	SET_MASK(FLHCTRL3R,BIT(7));     /* Write Clear Mirror Code Dismatch. */
}


void ec_select_external_spi(void)
{
	SET_MASK(FLHCTRL3R,BIT(3));
	CLEAR_MASK(FLHCTRL3R, BIT(0));
	Init_EC_Indirect_Selection(SPI_selection_external);
}


/*
 * EC SPI interface tri-state : disconnect with system BIOS flash
 */
void Mirror_SPITriState(void)
{
	Init_EC_Indirect_Selection(SPI_selection_internal);
	CLEAR_MASK(FLHCTRL3R,BIT(3));   /* DISABLE FSPI */
	SET_MASK(FLHCTRL3R, BIT(0));    /* SPI Pin Tri-State */
	CLEAR_MASK(FLHCTRL3R,BIT(4));   /* Write Clear S/W mirror Code */
	SET_MASK(HINSTC1, BIT(6));      /* Scan e-flash control byte and 16 byte Signature */
	SET_MASK(FLHCTRL3R,BIT(7));     /* Write Clear Mirror Code Dismatch. */
	/*
	 * Disable SPI PCH power (Turn off PCH power)
	 */
	S5_ON_CTRL = OUTPUT;
	S5_OFF();
	//SLP_SUSON_OFF();
	/*
	 * Resume reset on (assert RSMRST low)
	 */
	RSMRST_CTRL = OUTPUT;
	RSMRST_ON();
}

/*
 * EC SPI interface : connect with system BIOS flash
 */
void Mirror_SPILink(void)
{
	S5_ON_CTRL = OUTPUT;
	RSMRST_CTRL = OUTPUT;
	RSMRST_ON();
	S5_ON();
	//SLP_SUSON_ON();
	DelayXms(30);
	/* Link to external SPI ROM!! */
	SET_MASK(FLHCTRL3R,BIT(3));
	CLEAR_MASK(FLHCTRL3R, BIT(0));
	Init_EC_Indirect_Selection(SPI_selection_external);
	SPIID = 0x33;
}

/*
 * EC SPI interface : software mirror
 */
void Mirror_SwMirror(void)
{
#ifdef EC_51366_DW
	UINT32 l_time_out_ms;
	S5_OFF();
	S55V_OFF();
	DelayXms(100);
	RSMRST_ON();
	DelayXms(100);
	S5_ON();
	S55V_ON();
	DelayXms(100);
	FLHCTRL3R = 0x08;
	FSPI_3BYTE_Mode();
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
	EWDKEYR = 0x5C;				// reset counter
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
	FLHCTRL3R = 0x18;               /* bit[3] : enable spi I/F */
	ETWCFG=EWDKEYEN;                /* enable external WDT key */
	EWDKEYR=0xFF;                   /* external WDT reset */
	PWRLED1_PWM();

	while (1);                      /* Wait for watch dog time-out */

#endif
}
#endif /* (MIRROR_CODE_SUPPORT) */


#if (HP_BAT_SAFETY_SUPPORT)
/*
 * Get battery safety lock
 */
void Oem_GetBatterySaftyLock(void)
{
	Mirror_SPILink();
	Do_SPI_Read_ID();
	SPIBuffer[0] = 0xff;
	Do_SPI_Read_256Bytes(SPIBuffer,EC_BATLCOK_ADDR);
	CLEAR_MASK(u8BAT1_Safty_Status,SafyChgLock);

	if (SPIBuffer[0]==1)
	{
		SET_MASK(u8BAT1_Safty_Status,SafyChgLock);

		if (BRAM[61]==0x55 && u8SHUTDOWN_CAUSE == SC_ExtWatchDog)
		{
			BRAM[61]=0x00;
			SET_MASK(u8BAT1_Safty_Status,SaftChgLockatFirst);
		}
	}

	Mirror_SPITriState();
}
#endif

#ifdef BBK_PROTECT_SUPPORT
/*
 * Get battery lock status
 */
void Get_BbkLockStatus(void)
{
	UINT32 SpiFlash_Addr ;
	UINT8 addrH = 1;

	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)==CnstFLHCTRL5R_EFlash_Size_256K)
	{
		addrH = 0x03;
	}

	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)==CnstFLHCTRL5R_EFlash_Size_512K)
	{
		addrH = 0x07;
	}

	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)==CnstFLHCTRL5R_EFlash_Size_1MK)
	{
		addrH = 0x0f;
	}

#ifdef PWRSW_8S_HWRST_SUPPORT
	/* reset PWSW1EN2 */
	SET_MASK(GCR9, BIT2);
#endif
	SPIID = 0x33;
	ec_select_internal_spi();
	Do_SPI_Read_ID();
	SpiFlash_Addr = 0;
	SpiFlash_Addr = (((UINT32)addrH << 16) + 0xFF00);
	Do_SPI_Read_256Bytes(SPIBuffer, SpiFlash_Addr);
	CLEAR_MASK(u8SYS_MODEL,bbk_lock_en);

	if ((SPIBuffer[0xFF]==0x5A)&&(SPIBuffer[0xFE]==0x5A)
			&&(SPIBuffer[0xFD]==0xA5)&&(SPIBuffer[0xFC]==0xA5))
	{
		SET_MASK(u8SYS_MODEL,bbk_lock_en);
	}
}

/*
 *
 */
void Check_BbkUnLock(void)
{
	UINT8 addrH = 1;
	BYTE erase_cmd = SPICmd_Erase1KByte;

	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)>CnstFLHCTRL5R_EFlash_Size_256K)
	{
		erase_cmd = SPICmd_Erase4KByte;
	}

	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)==CnstFLHCTRL5R_EFlash_Size_256K)
	{
		addrH = 0x03;
	}

	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)==CnstFLHCTRL5R_EFlash_Size_512K)
	{
		addrH = 0x07;
	}

	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)==CnstFLHCTRL5R_EFlash_Size_1MK)
	{
		addrH = 0x0f;
	}

	if (IS_MASK_SET(u8SYS_MODEL,bbk_wait_unlock))
	{
		if (IS_MASK_SET(u8SYS_MODEL,bbk_lock_en))
		{
#ifdef PWRSW_8S_HWRST_SUPPORT
			/* reset PWSW1EN2 */
			SET_MASK(GCR9, BIT2);
#endif
			SPIID = 0x33;
			Do_SPI_Read_ID();
			Do_SPI_Write_Status(SPIStatus_UnlockAll);
			Do_SPI_Write_Enable();
			Do_SPI_Erase(erase_cmd,((addrH<<16)+(0xF0<<8)+0x00));
			Do_SPI_Write_Disable();
			/* Rescan 16 byte signature */
			SET_MASK(HINSTC1,SCECB);
			SET_MASK(FLHCTRL3R,BIT7);
		}

		CLEAR_MASK(u8SYS_MODEL,bbk_lock_en);
		CLEAR_MASK(u8SYS_MODEL,bbk_wait_unlock);
	}
}
#endif /* BBK_PROTECT_SUPPORT */

#ifdef MIRROR_CODE_SUPPORT
/* size : 256 byte  base */
/* search $_TS  (0x24, 0x5f, 0x54, 0x53) */
UINT8 Oem_ReadTopSwapSpi(UINT32 addr,UINT16 size)
{
	UINT8 findit = 0;
	UINT32 SpiFlash_Addr;
	UINT16 i;
	UINT16 j;
	Mirror_SPILink();
	DelayXms(50);
	Do_SPI_Read_ID();
	SpiFlash_Addr = addr;
	i = 0;

	do
	{
		Do_SPI_Read_256Bytes(SPIBuffer,SpiFlash_Addr);

		for (j = 0 ; j < 253 ; j++)
		{
			if ((SPIBuffer[j]=='$')
					&&(SPIBuffer[j+1]=='_')
					&&(SPIBuffer[j+2]=='T')
					&&(SPIBuffer[j+3]=='S'))
			{
				findit = 1;
				j = 253;
			}
		}

		SpiFlash_Addr += 0x100;

		if ((SpiFlash_Addr & 0x00FF00) == 0)
		{
			SpiFlash_Addr += 0x10000;
		}

		i++;
	}
	while ((i<size)&&(!findit));

	Mirror_SPITriState();
	return findit;
}
#endif

/*
 * @subroutine - Hook_Before_FlashECCode
 * @function - Hook function 0xDC
 * @upstream - By call
 * @input    - None
 * @return   - None
 * @note     - None
 */


//void Hook_Before_FlashECCode(void)
//{
//    PWM_Fan1Value = 0x98;
//    PWM_Channelx_Output_Duty(PWM_Channel_0, 0x98);
//    RamCodePort = 0x66;
//}

#ifdef ERPMC_PROTECT
/*
 * One case is not only protect erpmc eflash area but also ODM eflash area
 * Create it in oem_flash.c
 *
 */
//----------------------------------------------------------------------------
// ProtectEflash_TBL
// P.S. Table index should be sequencial from small to large
//----------------------------------------------------------------------------
//+Jay20121204 add_eflash_protect
const sInitProtectEflashReg ProtectEflash_TBL[] =
{
	// DBGR
	{0xCC, 0x3F},	// 6FFFFh ~ 68000h write protect
	{0xCD, 0xFC},	// 77FFFh ~ 70000h write protect
	{0xF8, 0xAA},   // 7FFFFh ~ 7C000h write protect
	{0xF9, 0xAA},	// 7BFFFh ~ 78000h write protect
	// EC
	// +EDWU20141029
	{0xF1, EC_Signature_Addr},   // Hardware mirror size , 352k
	// -EDWU20141029
	// Signature
	{0xFC, 0xA5},   // Protect signature
	{0xFD, 0xA5},   // Protect signature
	{0xFE, 0x5A},   // Protect signature
	{0xFF, 0x5A},   // Protect signature
};
//-Jay20130110 modify_protect_Eflash_Area
void eRPMC_Protect_Eflash_Area(void)
{
	WORD i,j;
	BYTE value_different;
	BYTE erase_cmd = SPICmd_Erase1KByte;

	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)>CnstFLHCTRL5R_EFlash_Size_256K)
	{
		erase_cmd = SPICmd_Erase4KByte;
	}

	//if( (ECHIPID1 == 0x05) && (ECHIPID2 == 0x13) && ( ECHIPID3 == 0x68) && (ECHIPVER > 2) )
	{
		//eFlashRead(0x07, 0xFF, 0x00, eflashbuf, 256);
		Do_SPI_Read_256Bytes(SPIBuffer,0x7FF00);
		value_different = 0;

		for (i=0,j=0; (i<256) && (j<sizeof(ProtectEflash_TBL)/sizeof(sInitProtectEflashReg)); i++)
		{
			if (i == ProtectEflash_TBL[j].index)
			{
				if (SPIBuffer[i] != ProtectEflash_TBL[j].value)
				{
					SPIBuffer[i] = ProtectEflash_TBL[j].value;
					value_different = 1;
				}

				j++;
			}

			//			block for bbk protect
			//			else
			//			{
			//				if( SPIBuffer[i] != 0xFF )
			//				{
			//					value_different = 1;
			//				}
			//			}
		}

		if (value_different)
		{
			Do_SPI_Erase(erase_cmd,0x7F000);
			Do_SPI_Write_256Bytes(SPIBuffer,0x7FF00);
			//			block for bbk protect
			//eFlashErase(0x07,0xF0,0x00);
			//memset(eflashbuf,0xFF,256);
			//for(i=0;i<sizeof(ProtectEflash_TBL)/sizeof(sInitProtectEflashReg);i++)
			//{
			//	eflashbuf[ProtectEflash_TBL[i].index] = ProtectEflash_TBL[i].value;
			//}
			//eFlashWrite(0x07,0xFF,0x00,eflashbuf,256);
			SET_MASK(HINSTC1,SCECB);
		}
	}
}
#endif

