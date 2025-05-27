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

/**
 * @brief Sets the LPC clock to free run mode.
 *
 * This function configures the LPC (Low Pin Count) clock to operate in free run mode.
 * If the CONFIG_ESPI_INTERFACE macro is not defined, it sets the GPCRH0 pin as output
 * and clears bit 0 of the GPDRH register to enable free running of the LPC clock.
 *
 * @note This function is hardware-specific and should only be used when the eSPI interface
 *       is not enabled.
 */
void SetLPCClockFreeRun(void)
{
#ifndef CONFIG_ESPI_INTERFACE
	GPCRH0 = OUTPUT;
	CLEAR_MASK(GPDRH,BIT(0));
#endif
}

/**
 * @brief Executes RAM code operations with optional timeout handling.
 *
 * This function manages the process of receiving and handling RAM code commands
 * from different ports (0x64, 0x66, 0x6C), with the option to enable a timeout mechanism.
 * When the timeout is enabled, a timer is started and the function will exit if the
 * operation exceeds the specified duration (approximately 2 seconds).
 *
 * The function enables host write access, waits for a command from the specified port,
 * and processes the command. If the received command is 0x55, it sets a flash mark and exits.
 * If a timeout occurs, a different flash mark is set and the function exits.
 * Host write access is disabled before the function returns.
 *
 * @param with_timeout Set to non-zero to enable timeout handling, or zero to disable.
 *
 * @note
 * - The function interacts directly with hardware registers and is platform-specific.
 * - Host write access is managed via SMECCS register.
 * - The function may reset certain hardware features if timeout is disabled and
 *   PWRSW_8S_HWRST_SUPPORT is defined.
 * - After completion, the function calls main() to restart the main program flow.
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

/**
 * @brief Programs the RAM based on the specified port and ESCD command.
 *
 * This function handles the programming of RAM by selecting the appropriate
 * actions depending on the ESCD command and the port used. It manages external
 * watchdog timers, debug signaling, memory mapping, and interrupt disabling as
 * required for the operation. The function supports conditional compilation for
 * features such as external watchdog timer support, port 80h debug, and mirror
 * code support.
 *
 * @param useport The port number indicating the source of the command (e.g., 0x64, 0x66, 0x6C).
 * @param ESCD The command to execute, typically indicating whether to update ESCD or perform a default operation.
 *
 * @note
 * - Disables all interrupts during the operation.
 * - Handles memory mapping and cache/DMA disabling as required.
 * - Some features depend on compile-time flags (e.g., Support_eRPMC, MIRROR_CODE_SUPPORT).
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
/**
 * @brief Writes to the mirror region of the SPI flash memory only if a specific condition is met.
 *
 * This function reads the SPI flash ID and then reads 256 bytes from the flash memory into the SPIBuffer.
 * If the value at index 0x4D of the SPIBuffer is not 0x00, it sets this value to 0x00, unlocks all SPI status,
 * enables writing, writes the modified buffer back to address 0x000000 of the flash, and then disables writing.
 * Finally, it disables all interrupts.
 *
 * Note: This function is intended to perform a write-once operation to a specific region of flash memory.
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

/**
 * @brief Selects the internal SPI flash for EC (Embedded Controller) operations.
 *
 * This function configures the necessary hardware registers to switch the EC's
 * flash interface to the internal SPI. It performs the following actions:
 * - Initializes the EC indirect selection to use the internal SPI.
 * - Disables FSPI by clearing the corresponding bit in FLHCTRL3R.
 * - Sets the SPI pin to tri-state mode.
 * - Clears the software mirror code write bit.
 * - Optionally, can scan the e-flash control byte and 16-byte signature (commented out).
 * - Sets the mirror code mismatch clear bit.
 *
 * Register manipulations are performed using SET_MASK and CLEAR_MASK macros.
 */
void ec_select_internal_spi(void)
{
	Init_EC_Indirect_Selection(SPI_selection_internal);
	CLEAR_MASK(FLHCTRL3R,BIT(3));   /* DISABLE FSPI */
	SET_MASK(FLHCTRL3R, BIT(0));    /* SPI Pin Tri-State */
	CLEAR_MASK(FLHCTRL3R,BIT(4));   /* Write Clear S/W mirror Code */
	//SET_MASK(HINSTC1, BIT(6));      /* Scan e-flash control byte and 16 byte Signature */
	SET_MASK(FLHCTRL3R,BIT(7));     /* Write Clear Mirror Code Dismatch. */
}

/**
 * @brief Selects the external SPI flash for EC (Embedded Controller) operations.
 *
 * This function configures the flash controller register to select the external SPI flash.
 * It sets and clears specific bits in the FLHCTRL3R register to switch the SPI selection,
 * and then calls the initialization function to finalize the selection.
 *
 * Steps performed:
 * 1. Sets BIT(3) in FLHCTRL3R to enable external SPI selection.
 * 2. Clears BIT(0) in FLHCTRL3R to ensure correct SPI configuration.
 * 3. Calls Init_EC_Indirect_Selection with SPI_selection_external to complete the setup.
 */
void ec_select_external_spi(void)
{
	SET_MASK(FLHCTRL3R,BIT(3));
	CLEAR_MASK(FLHCTRL3R, BIT(0));
	Init_EC_Indirect_Selection(SPI_selection_external);
}

/**
 * @brief Configures the SPI interface and related hardware signals for tri-state operation.
 *
 * This function performs the following actions:
 * - Initializes the EC indirect SPI selection to internal.
 * - Disables FSPI by clearing the corresponding control bit.
 * - Sets the SPI pins to tri-state mode.
 * - Clears the software mirror code write flag.
 * - Initiates a scan of the e-flash control byte and 16-byte signature.
 * - Clears the mirror code mismatch flag.
 * - Disables SPI PCH power by turning off the PCH power control signal.
 * - Asserts the RSMRST (Resume Reset) signal by setting the control to output and enabling it.
 *
 * This is typically used during power state transitions or when isolating the SPI bus.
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

/**
 * @brief Configures the system to mirror the SPI link to an external SPI ROM.
 *
 * This function performs the following actions:
 * - Sets the S5_ON_CTRL and RSMRST_CTRL pins as outputs.
 * - Activates the RSMRST and S5_ON signals.
 * - Waits for 30 milliseconds to ensure signal stabilization.
 * - Configures the FLHCTRL3R register to enable external SPI ROM access.
 * - Initializes the EC indirect selection to use the external SPI.
 * - Sets the SPIID to 0x33.
 *
 * This setup is typically used to redirect flash memory operations to an external SPI ROM device.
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

/**
 * @brief Performs the software mirror operation for the system.
 *
 * This function initiates a software mirror process, which involves configuring various hardware
 * registers and peripherals, managing power rails, and setting up the external watchdog timer (WDT).
 * The implementation is conditional based on the EC_51366_DW macro:
 *
 * - When EC_51366_DW is defined:
 *   - Powers off S5 and S55V, resets RSMRST, and powers them back on with delays.
 *   - Configures flash control and FSPI interface.
 *   - Sets up power LED and external watchdog timer with a 5-second timeout.
 *   - Clears and configures M1K module for software mirror.
 *   - Assigns the software mirror buffer.
 *   - Starts the software mirror process.
 *   - Enters an infinite loop to prevent further code execution and ensure the external timer is not stopped.
 *
 * - When EC_51366_DW is not defined:
 *   - Configures flash control and enables SPI interface.
 *   - Enables external WDT key and resets the WDT.
 *   - Sets up power LED.
 *   - Enters an infinite loop to wait for watchdog timeout.
 *
 * @note This function does not return; it enters an infinite loop after initiating the mirror process.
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
/**
 * @brief Retrieves the battery safety lock status and updates related status flags.
 *
 * This function communicates with the SPI flash to read the battery safety lock status
 * from a predefined address. It updates the `u8BAT1_Safty_Status` variable by clearing
 * or setting the `SafyChgLock` flag based on the value read from the SPI buffer.
 * If the lock is set and specific conditions in `BRAM[61]` and `u8SHUTDOWN_CAUSE` are met,
 * it also sets the `SaftChgLockatFirst` flag and resets `BRAM[61]`.
 *
 * The function ensures proper SPI bus handling by calling `Mirror_SPILink()` before
 * and `Mirror_SPITriState()` after the SPI operations.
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
/**
 * @brief Determines the BBK lock status by reading specific bytes from SPI flash memory.
 *
 * This function checks the flash size configuration and sets the address high byte accordingly.
 * It then reads 256 bytes from the computed SPI flash address and checks the last four bytes
 * for a specific pattern (0x5A, 0x5A, 0xA5, 0xA5). If the pattern matches, the BBK lock enable
 * flag is set in the system model variable.
 *
 * Flash size is determined by reading and masking the FLHCTRL5R register, and the address high
 * byte (addrH) is set based on the detected flash size (256K, 512K, or 1M).
 *
 * If PWRSW_8S_HWRST_SUPPORT is defined, the function also resets the PWSW1EN2 bit in GCR9.
 *
 * @note This function assumes that the SPI flash and related hardware registers are properly
 *       initialized and accessible.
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

/**
 * @brief Checks and performs the BBK unlock procedure for flash memory.
 *
 * This function determines the appropriate erase command and address high byte
 * based on the current flash size configuration. If the system model indicates
 * that a BBK unlock is pending and the BBK lock is enabled, it performs the following steps:
 *   - Optionally resets PWSW1EN2 if hardware reset support is enabled.
 *   - Reads the SPI flash ID.
 *   - Unlocks all SPI flash blocks by writing the unlock status.
 *   - Enables SPI write operations.
 *   - Erases a specific flash memory sector using the determined erase command and address.
 *   - Disables SPI write operations.
 *   - Rescans the 16-byte signature.
 * After the unlock operation, it clears the BBK lock and wait-unlock flags in the system model.
 *
 * @note This function relies on several hardware-specific macros and functions,
 *       such as SPI commands, register masks, and system model flags.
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
/**
 * @brief Reads SPI flash memory to search for the "$_TS" signature.
 *
 * This function initializes the SPI interface, reads blocks of 256 bytes from the SPI flash
 * starting at the specified address, and searches each block for the byte sequence "$_TS".
 * The search continues for up to 'size' blocks or until the sequence is found.
 *
 * size : 256 byte  base
 * search $_TS  (0x24, 0x5f, 0x54, 0x53)
 *
 * @param addr The starting address in SPI flash memory to begin reading.
 * @param size The maximum number of 256-byte blocks to read and search.
 * @return UINT8 Returns 1 if the "$_TS" signature is found, 0 otherwise.
 */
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

/**
 * @brief Hook function to be called before flashing EC code.
 *
 * This function is intended to perform necessary hardware preparations
 * before the Embedded Controller (EC) code is flashed. Typical actions
 * may include setting the fan PWM value, updating the output duty cycle
 * for a specific PWM channel, and configuring the RAM code port.
 *
 * Note: The actual implementation is currently commented out.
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

/**
 * @brief Protects a specific area of the embedded Flash (eFlash) by verifying and updating its contents.
 *
 * This function reads a 256-byte block from the eFlash at address 0x7FF00 into the SPIBuffer.
 * It then compares the contents of SPIBuffer at specific indices (as defined in ProtectEflash_TBL)
 * with the expected values. If any value differs, it updates the SPIBuffer with the correct value.
 * If any changes were made, the function erases the corresponding eFlash sector (using either
 * 1K or 4K erase command depending on the flash size) and writes the updated buffer back to eFlash.
 * Finally, it sets the SCECB bit in the HINSTC1 register to indicate the completion of the operation.
 *
 * The function is designed to ensure that protected areas of the eFlash contain the correct
 * configuration or protection values, preventing unauthorized modification.
 *
 * @note The function assumes that ProtectEflash_TBL and SPIBuffer are properly defined and initialized.
 * @note The erase command used depends on the flash size as determined by FLHCTRL5R.
 * @note Some code sections are commented out, possibly for alternative protection mechanisms.
 */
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

