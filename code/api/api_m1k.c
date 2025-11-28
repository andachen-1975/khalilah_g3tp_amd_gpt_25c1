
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

#include <include.h>

//=============================================================================
unsigned char Read_FSPI_Data(unsigned char A2,unsigned char A1,unsigned char A0)
{
	if (IS_MASK_CLEAR(FLHCTRL3R,BIT(3)))
	{
		ECINDAR3 = 0x40;
	}
	else
	{
		ECINDAR3 = 0x00;
	}

	ECINDAR2 = A2;
	ECINDAR1 = A1;
	ECINDAR0 = A0;
	return ECINDDR;
}

void FSPI_3BYTE_Mode(void)
{
	UINT8 dummy_data = 0;
	CLEAR_MASK(FLHCTRL6R,FLHCTRL6R_FSPI26AMEN);    // b4@1081h = 0b [3Byte(24bit) Mode] 0b:Legacy 24-bit
	dummy_data=Read_FSPI_Data(0x00, 0x00, 0x00);	   // dummy read fspi data
}

void FSPI_4BYTE_Mode(void)
{
	UINT8 dummy_data = 0;
	SET_MASK(FLHCTRL6R,FLHCTRL6R_FSPI26AMEN);      // b4@1081h = 1b [4Byte(32bit) Mode]
	dummy_data=Read_FSPI_Data(0x00, 0x00, 0x00);	   // dummy read fspi data
}

#ifndef EC_INDIRECT_FOLLOW
//Jay - IT513XX_20240903_pw123 update <<
//Jay - IT513XX_20240823_pw123 <<++
#define IT51385_CW1_workaround
// otp_pio_addr[10:0]
// otp_pio_wdata[7:0]

//=============================================================================
void set_M1K_DLM_BA(DWORD addr)
{
	M1K_DLM_BA2 = (BYTE)((addr >> 16) & 0x03);	// [17:16]
	M1K_DLM_BA1 = (BYTE)((addr >> 8) & 0xFF);	// [15:8]
	M1K_DLM_BA0 = (BYTE)(addr & 0xFF);		// [7:0]
}

//=============================================================================
void set_M1K_READ_LBA(BYTE dir, DWORD addr)
{
	M1K_READ_LBA3 = (BYTE)((addr >> 24) & 0x03);	// [25:24]
	M1K_READ_LBA2 = (BYTE)((addr >> 16) & 0xFF);	// [23:16]
	M1K_READ_LBA1 = (BYTE)((addr >> 8) & 0xFF);	// [15:8]
	M1K_READ_LBA0 = (BYTE)(addr & 0xFF);		// [7:0]
	// Specify the flash by M1K_READ_SEL_FSPI*.
	M1K_READ_LBA3 |= dir;
}

//=============================================================================
void set_M1K_PE_LBA(BYTE dir, DWORD addr)
{
	M1K_PE_LBA3 = (BYTE)((addr >> 24) & 0x03); // [25:24]
	M1K_PE_LBA2 = (BYTE)((addr >> 16) & 0xFF); // [23:16]
	M1K_PE_LBA1 = (BYTE)((addr >> 8) & 0xFF); // [15:8]
	M1K_PE_LBA0 = (BYTE)(addr & 0xFF); // [7:0]
	// M1K_READ_SEL_FSPI*
	M1K_PE_LBA3 |= dir; // fsce / fsce1 / e-flash
}

//=============================================================================
void set_M1K_ERASE_UBA(DWORD addr)
{
	M1K_ERASE_UBA3 = (BYTE)((addr >> 24) & 0x03); // [25:24]
	M1K_ERASE_UBA2 = (BYTE)((addr >> 16) & 0xFF); // [23:16]
	M1K_ERASE_UBA1 = (BYTE)((addr >> 8) & 0xFC); // [15:10], 2'b00
}

//=============================================================================
void set_M1K_HP_PROG_ADR(DWORD addr)
{
	M1K_HP_PROG_ADR2 = (BYTE)((addr >> 16) & 0xFF); // [23:16]
	M1K_HP_PROG_ADR1 = (BYTE)((addr >> 8) & 0xFF); // [15:8]
	M1K_HP_PROG_ADR0 = (BYTE)(addr & 0xFF); // [7:0]
}

//=============================================================================
void set_M1K_HP_ERASE_ADR(DWORD addr)
{
	M1K_HP_ERASE_ADR2 = (BYTE)((addr >> 16) & 0xFF); // [23:16]
	M1K_HP_ERASE_ADR1 = (BYTE)((addr >> 8) & 0xF0); // [15:12]
}

/*
 * Set M1K READ CMD (b7-6@10AAh)
 *   01b : M1K-READ
 *   10b : read from the EC code fetch source
 */
void set_M1K_READ_CMD(BYTE cmd)
{
	SET_MASK_VAL(M1KFLHCTRL5, (BIT7 + BIT6), cmd);
}

/*
 * Set M1K PE Command (b7-6@10B9h)
 *   01b : M1K-PROG
 *   10b : M1K-ERASE
 */
void set_M1K_PE_CMD(BYTE cmd)
{
	SET_MASK_VAL(M1KFLHCTRL7, (BIT7 + BIT6), cmd);
}

/*
 * Set M1K HP PE Command (b7-6@10D4h)
 *   01b : HP-PROG  - Single-byte-program
 *   10b : HP-ERASE - Enqueue a 4K-byte erase command
 *   11b : HP-PROG then HP-ERASE
 *   Otherwise: Reserved
 */
void set_M1K_HP_PE_CMD(BYTE cmd)
{
	SET_MASK_VAL(M1KFLHCTRL8, (BIT7 + BIT6), cmd);
}

/*
 * Check PROG/ERASE Cycle Done
 */
void M1k_Check_PE_CycleDone(void)
{
	int i = 0;

	while (1)
	{
		if (!(M1KSTS2 & M1K_PE_CYC))
		{
			break;
		}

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
	}
}

/*
 * ****************************************************************************
 *
 * ****************************************************************************
 */
static UINT32 bk_Mstatus;
static UINT32 bk_MIE;
void bak_MIE(void)
{
	bk_Mstatus = csr_read(mstatus);
	bk_MIE = csr_read(mie);
}

void reStore_MIE(void)
{
	csr_write(mstatus,bk_Mstatus);
	csr_write(mie,bk_MIE);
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
__attribute__((optimize("O0"))) void M1K_READ(BYTE dir, DWORD src, DWORD dst, WORD bcnt)
{
	bak_MIE();
	DisableAllInterrupt();
	M1KFLHCTRL3 |= M1KPHY; // M1K Physical Address
	// DMA Source (Flash)
	set_M1K_READ_LBA(dir, src); // [25:0]
	// DMA Destination (DLM)
	set_M1K_DLM_BA(dst); // [17:0]
	// DMA Size
	bcnt = ((bcnt - 1) & M1K_READ_BCNT); // up to 1024-byte
	M1KFLHCTRL5 = (BYTE)(bcnt >> 8); // [9:8]
	M1KFLHCTRL4 = (BYTE)(bcnt); // [7:0]
	set_M1K_READ_CMD(M1K_READ_CMD);
	// writing 1 to W1S_READ@M1KFLHCTRL1
	M1KFLHCTRL1 = W1S_READ; // Write-1-Start M1K-READ
	// polling M1K_READ_DUTY@M1KSTS2 (b4@10BCh) before checking read data/status.
	M1k_Check_Read_CycleDone();
	reStore_MIE();
}

//=============================================================================
//	M1K-HP-PROG is only for e-flash
//
//	addr	- e-flash address
//	dat 	- Single-byte
//
//	Before writing 1 to W1S_M1K_HP_PE@M1KFLHCTRL1 to start M1K-HP-PROG,
//	it's required to poll M1K_HP_PROG_CYC@M1KSTS1.
//=============================================================================
__attribute__((optimize("O0"))) void M1K_HP_PROG(DWORD addr, BYTE dat)
{
	// >> CW1 Limitation
	//	M1KFLHCTRL6++;
	//if(!M1KFLHCTRL6) {
	// M1KFLHCTRL6 = 5;
	//	}
	// CW1 Limitation <<
	bak_MIE();
	DisableAllInterrupt();
	set_M1K_HP_PROG_ADR(addr); // [23:0]
	M1K_HP_PROG_DATA = dat; // Single-byte
	set_M1K_HP_PE_CMD(M1K_HP_PROG_CMD);
	// poll M1K_HP_PROG_CYC@M1KSTS1.
	M1k_Check_HpProg_CycleDone();
	// writing 1 to start M1K-HP-PROG
	M1KFLHCTRL1 = W1S_M1K_HP_PE;
	// poll M1K_HP_PROG_CYC@M1KSTS1.
	M1k_Check_HpProg_CycleDone();
	reStore_MIE();
}

//=============================================================================
//	{M1K-HP-ERASE} is only for e-flash size > 256K-byte (4K)
//
//	addr	- e-flash address
//
//	Before writing 1 to W1S_M1K_HP_PE@M1KFLHCTRL1 to start M1K-HP-ERASE only,
//	it's not required to poll M1K_HP_ERASE_CYC@M1KSTS1,
//	but required to poll M1K_HP_ERASE_QCNT.
//=============================================================================
__attribute__((optimize("O0"))) void M1K_HP_ERASE(DWORD addr)
{
	bak_MIE();
	DisableAllInterrupt();
	set_M1K_HP_ERASE_ADR(addr); // [23:12]
	set_M1K_HP_PE_CMD(M1K_HP_ERASE_CMD);

	// poll M1K_HP_ERASE_QCNT
	while (IS_M1K_ERASE_QCNT_Full());

	// writing 1 to start M1K-HP-ERASE only
	M1KFLHCTRL1 = W1S_M1K_HP_PE;
	reStore_MIE();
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

__attribute__((optimize("O0"))) void M1K_PROG(BYTE dir, DWORD src, DWORD dst, WORD bcnt)
{
	if ((bcnt == 0) || (bcnt > 1024))
	{
		return;
	}

	hal_Get_MIE(); // intr_value = GET_INT_MASK(); // save
	DisableAllInterrupt();
	// DMA Source (DLM)
	set_M1K_DLM_BA(src); // [17:0]
	// DMA Destination (Flash)
	set_M1K_PE_LBA(dir, dst); // [25:0]
	// DMA Size
	bcnt = ((bcnt - 1) & M1K_PROG_BCNT); // up to 1024-byte
	M1KFLHCTRL7 = (BYTE)(bcnt >> 8); // [9:8]
	M1KFLHCTRL6 = (BYTE)(bcnt); // [7:0]
	set_M1K_PE_CMD(M1K_PROG_CMD);
	// poll M1K_PE_CYC@M1KSTS2
	M1k_Check_PE_CycleDone();
	// writing 1 to W1S_M1K_PE@M1KFLHCTRL1,
	M1KFLHCTRL1 = W1S_M1K_PE;
	// poll M1K_*CYC after writing 1 to W1S_M1K*_PE
	M1k_Check_PE_CycleDone();
	//M1KFLHCTRL7 = (BYTE)((bcnt+1) >> 8); // [9:8]
	//M1KFLHCTRL6 = (BYTE)(bcnt+1); // [7:0]
	bcnt = ((bcnt + 1) & M1K_PROG_BCNT); // up to 1024-byte
	M1KFLHCTRL7 = (BYTE)(bcnt >> 8); // [9:8]
	M1KFLHCTRL6 = (BYTE)(bcnt); // [7:0]
	hal_reStore_MIE(); // EnableAllInterrupt, restore SET_INT_MASK(intr_value);
}

__attribute__((optimize("O0"))) void M1K_PROG_HDL(BYTE dir, DWORD src, DWORD dst, WORD bcnt)
{
	bak_MIE();
	DisableAllInterrupt();

	if (ECHIPVER >= CHIPVER_IT513xx_DW)
	{
		M1K_PROG(dir, src, dst, bcnt);
	}
	else
	{
		// >> CW1 Limitation
		if (((dst + (bcnt - 1)) & 0xFF) == 0xFF)
		{
			/* 1st round -> n-1 bytes */
			bcnt = bcnt - 1;
			M1K_PROG(dir, src, dst, bcnt);
			/* 2nd round -> 2 byte with dummy FF */
			M1K_Buffer[0] = ECReg(src + bcnt);
			M1K_Buffer[1] = 0xFF;
			M1K_PROG(dir, (DWORD)M1K_Buffer, (dst + bcnt), 2);
		}
		else
		{
			M1K_PROG(dir, src, dst, bcnt);
		}

		// CW1 Limitation <<
	}

	reStore_MIE();
}

//=============================================================================
//	{M1K-ERASE} - Erase the flash within an address range.
//=============================================================================
__attribute__((optimize("O0"))) void M1K_ERASE(BYTE dir, DWORD addr, WORD sectors)
{
	/* >> KGD workaround */
	int	i;
	bak_MIE();
	DisableAllInterrupt();

	if ((dir == DIR_EFLH) && ((FLHCTRL5R & 0x0F) > CnstFLHCTRL5R_EFlash_Size_256K))
	{
		M1K_Buffer[0] = 0;

		for (i = 0; i < sectors; i++)
		{
			/* Make the flash content not all 0xFF */
			M1K_PROG(dir, (DWORD)M1K_Buffer, (addr + (0x1000 * i)), 1);
		}
	}

	/* KGD workaround << */
	set_M1K_PE_LBA(dir, addr); // [25:10]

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

	set_M1K_ERASE_UBA(addr); // [25:10]
	set_M1K_PE_CMD(M1K_ERASE_CMD);
	// poll M1K_PE_CYC@M1KSTS2
	M1k_Check_PE_CycleDone();
	// writing 1 to W1S_M1K_PE@M1KFLHCTRL1,
	M1KFLHCTRL1 = W1S_M1K_PE;
	// poll M1K_*CYC after writing 1 to W1S_M1K*_PE
	M1k_Check_PE_CycleDone();
	reStore_MIE();
}

//=============================================================================
//	{M1K_Initialization}
//=============================================================================
void M1K_Initialization(void)
{
#if M1K_HpErase_RWI_En
	/* Resuem 850us / Suspend 850us */
	M1KRSM_TIMER_UB = 0x11;
	M1KSUS_TIMER_UB = 0x11;
	/* RWI Enable */
	M1KFLHCTRL8 = M1K_HpErase_RWI_init;
#endif
}
#endif

//=============================================================================