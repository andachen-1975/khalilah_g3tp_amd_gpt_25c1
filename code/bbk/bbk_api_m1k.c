
/*
 * ****************************************************************************
 * API_m1k.c
 * ****************************************************************************
 */

/*
 * ****************************************************************************
 * Include all header file
 * ****************************************************************************
 */

#include "..\include.h"
#include "oem_include.h"
#include "BBK_INCLUDE.H"

#ifndef EC_INDIRECT_FOLLOW
//Jay - IT513XX_20240903_pw123 update <<
//Jay - IT513XX_20240823_pw123 <<++
#define IT51385_CW1_workaround
// otp_pio_addr[10:0]
// otp_pio_wdata[7:0]


//=============================================================================
void OEM_BOOTBLOCK bbk_set_M1K_DLM_BA(DWORD addr)
{
	M1K_DLM_BA2 = (BYTE)((addr >> 16) & 0x03);	// [17:16]
	M1K_DLM_BA1 = (BYTE)((addr >> 8) & 0xFF);	// [15:8]
	M1K_DLM_BA0 = (BYTE)(addr & 0xFF);		// [7:0]
}

//=============================================================================
void OEM_BOOTBLOCK bbk_set_M1K_READ_LBA(BYTE dir, DWORD addr)
{
	M1K_READ_LBA3 = (BYTE)((addr >> 24) & 0x03);	// [25:24]
	M1K_READ_LBA2 = (BYTE)((addr >> 16) & 0xFF);	// [23:16]
	M1K_READ_LBA1 = (BYTE)((addr >> 8) & 0xFF);	// [15:8]
	M1K_READ_LBA0 = (BYTE)(addr & 0xFF);		// [7:0]
	// Specify the flash by M1K_READ_SEL_FSPI*.
	M1K_READ_LBA3 |= dir;
}

//=============================================================================
void OEM_BOOTBLOCK bbk_set_M1K_PE_LBA(BYTE dir, DWORD addr)
{
	M1K_PE_LBA3 = (BYTE)((addr >> 24) & 0x03); // [25:24]
	M1K_PE_LBA2 = (BYTE)((addr >> 16) & 0xFF); // [23:16]
	M1K_PE_LBA1 = (BYTE)((addr >> 8) & 0xFF); // [15:8]
	M1K_PE_LBA0 = (BYTE)(addr & 0xFF); // [7:0]
	// M1K_READ_SEL_FSPI*
	M1K_PE_LBA3 |= dir; // fsce / fsce1 / e-flash
}

//=============================================================================
void OEM_BOOTBLOCK bbk_set_M1K_ERASE_UBA(DWORD addr)
{
	M1K_ERASE_UBA3 = (BYTE)((addr >> 24) & 0x03); // [25:24]
	M1K_ERASE_UBA2 = (BYTE)((addr >> 16) & 0xFF); // [23:16]
	M1K_ERASE_UBA1 = (BYTE)((addr >> 8) & 0xFC); // [15:10], 2'b00
}



/*
 * Set M1K READ CMD (b7-6@10AAh)
 *   01b : M1K-READ
 *   10b : read from the EC code fetch source
 */
void OEM_BOOTBLOCK bbk_set_M1K_READ_CMD(BYTE cmd)
{
	SET_MASK_VAL(M1KFLHCTRL5, (BIT7 + BIT6), cmd);
}

/*
 * Set M1K PE Command (b7-6@10B9h)
 *   01b : M1K-PROG
 *   10b : M1K-ERASE
 */
void OEM_BOOTBLOCK bbk_set_M1K_PE_CMD(BYTE cmd)
{
	SET_MASK_VAL(M1KFLHCTRL7, (BIT7 + BIT6), cmd);
}


/*
 * Check PROG/ERASE Cycle Done
 */
void OEM_BOOTBLOCK bbk_M1k_Check_PE_CycleDone(void)
{
	while (1)
	{
		if (!(M1KSTS2 & M1K_PE_CYC))
		{
			break;
		}

#if M1K_RWI_En
		int i = 0;

		if (M1KSTS3 & EFLH_ERASE_SUS)
		{
			i++;
			/* Delay 15.26 us */
			WNCKR = 0x00;

			if (i >= 64)
			{
				/* over 1ms */
				M1KFLHCTRL1 = W1S_RSM_ERS;
				i = 0;
			}
		}
		else
		{
			i = 0;
		}

#endif
	}
}

//=============================================================================
//	{M1K-READ} - Copy (Read) data from the flash to DLM.
//
//	dir 	- M1K_READ_SEL_FSPI*
//	src 	- DMA Source (Flash)
//	dst 	- DMA Destination (DLM)
//	bcnt	- DMA Size
//
//	After writing 1 to W1S_READ@M1KFLHCTRL1,
//	it's required to poll M1K_READ_DUTY@M1KSTS2 before checking read data/status.
//=============================================================================
void OEM_BOOTBLOCK BBK_M1K_READ(BYTE dir, DWORD src, DWORD dst, WORD bcnt)
{
	M1KFLHCTRL3 |= M1KPHY; // M1K Physical Address
	// DMA Source (Flash)
	bbk_set_M1K_READ_LBA(dir, src); // [25:0]
	// DMA Destination (DLM)
	bbk_set_M1K_DLM_BA(dst); // [17:0]
	// DMA Size
	bcnt = ((bcnt - 1) & M1K_READ_BCNT); // up to 1024-byte
	M1KFLHCTRL5 = (BYTE)(bcnt >> 8); // [9:8]
	M1KFLHCTRL4 = (BYTE)(bcnt); // [7:0]
	bbk_set_M1K_READ_CMD(M1K_READ_CMD);
	// writing 1 to W1S_READ@M1KFLHCTRL1
	M1KFLHCTRL1 = W1S_READ; // Write-1-Start M1K-READ
	// polling M1K_READ_DUTY@M1KSTS2 (b4@10BCh) before checking read data/status.
	M1k_Check_Read_CycleDone();
}


//=============================================================================
//	{M1K-PROG} - Copy 1K data from DLM to the flash.
//
//	dir 	- M1K_READ_SEL_FSPI*
//	src 	- DMA Source (DLM)
//	dst 	- DMA Destination (Flash)
//	bcnt	- DMA Size
//
// Before writing 1 to W1S_M1K_PE@M1KFLHCTRL1,
// it's required to poll M1K_PE_CYC@M1KSTS2.
// It's possible to poll M1K_*CYC after writing 1 to W1S_M1K*_PE,
// however, the fireware will stuck at the polling loop and cannot process other tasks.
//=============================================================================
// >> CW1 Limitation
#ifdef IT51385_CW1_workaround
	void OEM_BOOTBLOCK BBK_M1K_PROG_WA(BYTE dir, DWORD src, DWORD dst, WORD bcnt)
#else
	void OEM_BOOTBLOCK BBK_M1K_PROG(BYTE dir, DWORD src, DWORD dst, WORD bcnt)
#endif
// CW1 Limitation <<
{
	if ((bcnt == 0) || (bcnt > 1024))
	{
		return;
	}

	// DMA Source (DLM)
	bbk_set_M1K_DLM_BA(src); // [17:0]
	// DMA Destination (Flash)
	bbk_set_M1K_PE_LBA(dir, dst); // [25:0]
	// DMA Size
	bcnt = ((bcnt - 1) & M1K_PROG_BCNT); // up to 1024-byte
	M1KFLHCTRL7 = (BYTE)(bcnt >> 8); // [9:8]
	M1KFLHCTRL6 = (BYTE)(bcnt); // [7:0]
	bbk_set_M1K_PE_CMD(M1K_PROG_CMD);
	// poll M1K_PE_CYC@M1KSTS2
	bbk_M1k_Check_PE_CycleDone();
	// writing 1 to W1S_M1K_PE@M1KFLHCTRL1,
	M1KFLHCTRL1 = W1S_M1K_PE;
	// poll M1K_*CYC after writing 1 to W1S_M1K*_PE
	bbk_M1k_Check_PE_CycleDone();
}

// >> CW1 workaround
#ifdef IT51385_CW1_workaround
void OEM_BOOTBLOCK BBK_M1K_PROG(BYTE dir, DWORD src, DWORD dst, WORD bcnt)
{
	if (((dst + (bcnt - 1)) & 0xFF) == 0xFF)
	{
		/* 1st round -> n-1 bytes */
		bcnt = bcnt - 1;
		BBK_M1K_PROG_WA(dir, src, dst, bcnt);
		/* 2nd round -> 2 byte with dummy FF */
		M1K_Buffer[0] = ECReg(src + bcnt);
		M1K_Buffer[1] = 0xFF;
		BBK_M1K_PROG_WA(dir, (DWORD)M1K_Buffer, (dst + bcnt), 2);
	}
	else
	{
		BBK_M1K_PROG_WA(dir, src, dst, bcnt);
	}
}
#endif
// CW1 Limitation <<

//=============================================================================
//	{M1K-ERASE} - Erase the flash within an address range.
//=============================================================================
void OEM_BOOTBLOCK BBK_M1K_ERASE(BYTE dir, DWORD addr, WORD sectors)
{
	/* >> Winbond 58nm KGD bug workaround */
#ifdef Winbond58nm_KGD_bug_workaround
	int	i;
	M1K_Buffer[0] = 0;

	for (i = 0; i < sectors; i++)
	{
		/* Make the flash content not all 0xFF */
		BBK_M1K_PROG(dir, (DWORD)M1K_Buffer, (addr + (0x1000 * i)), 1);
	}

#endif
	/* Winbond 58nm KGD bug workaround << */
	bbk_set_M1K_PE_LBA(dir, addr); // [25:10]

	if (sectors > 1)
	{
		if ((dir == DIR_EFLH) && ((FLHCTRL5R & 0x0F) <= CnstFLHCTRL5R_EFlash_Size_256K))
		{
			addr += (0x400 * (sectors-1)); // 1KB (1Kbyte Erase when E-flash and Flash size under 256k )
		}
		else
		{
			addr += (0x1000 * (sectors-1)); // 4KB
		}
	}

	bbk_set_M1K_ERASE_UBA(addr); // [25:10]
	bbk_set_M1K_PE_CMD(M1K_ERASE_CMD);
	// poll M1K_PE_CYC@M1KSTS2
	bbk_M1k_Check_PE_CycleDone();
	// writing 1 to W1S_M1K_PE@M1KFLHCTRL1,
	M1KFLHCTRL1 = W1S_M1K_PE;
	// poll M1K_*CYC after writing 1 to W1S_M1K*_PE
	bbk_M1k_Check_PE_CycleDone();
}

//=============================================================================
//	{M1K_Initialization}
//=============================================================================
void OEM_BOOTBLOCK BBK_M1K_Initialization(void)
{
#if M1K_RWI_En
	/* Resuem 850us / Suspend 850us */
	M1KRSM_TIMER_UB = 0x11;
	M1KSUS_TIMER_UB = 0x11;
	/* RWI Enable */
	M1k_RWICFG_Enalbe();
#endif
}

#endif
//=============================================================================
