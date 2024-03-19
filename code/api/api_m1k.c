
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

// otp_pio_addr[10:0]
// otp_pio_wdata[7:0]
//=============================================================================
unsigned char Read_FSPI_Data(unsigned char A2,unsigned char A1,unsigned char A0)
{
	ECINDAR3 = 0x00;
	ECINDAR2 = A2;
	ECINDAR1 = A1;
	ECINDAR0 = A0;
	return ECINDDR;
}

void FSPI_3BYTE_Mode(void)
{
	CLEAR_MASK(FLHCTRL6R,FLHCTRL6R_FSPI26AMEN);    // b4@1081h = 0b [3Byte(24bit) Mode] 0b:Legacy 24-bit
	BSRAM80=Read_FSPI_Data(0x00, 0x00, 0x00);	   // dummy read fspi data
}

void FSPI_4BYTE_Mode(void)
{
	SET_MASK(FLHCTRL6R,FLHCTRL6R_FSPI26AMEN);      // b4@1081h = 1b [4Byte(32bit) Mode]
	BSRAM80=Read_FSPI_Data(0x00, 0x00, 0x00);	   // dummy read fspi data
}

//=============================================================================
void set_M1K_DLM_BA(DWORD addr)
{
	M1K_DLM_BA2 = (BYTE)((addr >> 16) & 0x03); // [17:16]
	M1K_DLM_BA1 = (BYTE)((addr >> 8) & 0xFF); // [15:8]
	M1K_DLM_BA0 = (BYTE)(addr & 0xFF); // [7:0]
}

//=============================================================================
void set_M1K_READ_LBA(BYTE dir, DWORD addr)
{
	M1K_READ_LBA3 = (BYTE)((addr >> 24) & 0x03); // [25:24]
	M1K_READ_LBA2 = (BYTE)((addr >> 16) & 0xFF); // [23:16]
	M1K_READ_LBA1 = (BYTE)((addr >> 8) & 0xFF); // [15:8]
	M1K_READ_LBA0 = (BYTE)(addr & 0xFF); // [7:0]
	// Specify the flash by M1K_READ_SEL_FSPI*.
	M1K_READ_LBA3 |= dir; // BIT7:FSPI, BIT6: 0:FSCE, 1:FSCE1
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

//=============================================================================
//    {M1K-READ} - Copy (Read) data from the flash to DLM.
//
//    dir     - M1K_READ_SEL_FSPI*
//    src     - DMA Source (Flash)
//    dst     - DMA Destination (DLM)
//    bcnt    - DMA Size
//
//    After writing 1 to W1S_READ@M1KFLHCTRL1,
//    it's required to poll M1K_READ_DUTY@M1KSTS2 before checking read data/status.
//=============================================================================
void M1K_READ(BYTE dir, DWORD src, DWORD dst, WORD bcnt)
{
	M1KFLHCTRL3 |= M1KPHY; // M1K Physical Address
	// DMA Source (Flash)
	set_M1K_READ_LBA(dir, src); // [25:0]
	// DMA Destination (DLM)
	set_M1K_DLM_BA(dst); // [17:0]
	// DMA Size
	bcnt = ((bcnt - 1) & M1K_READ_BCNT); // up to 1024-byte
	M1KFLHCTRL5 = (BYTE)(bcnt >> 8); // [9:8]
	M1KFLHCTRL4 = (BYTE)(bcnt); // [7:0]
	SET_MASK_VAL(M1KFLHCTRL5, BIT7+BIT6, M1K_READ_CMD);	// b7-6@10AAh, 01b:M1K-READ  10b:read from the EC code fetch source
	//M1KFLHCTRL5 |= M1K_READ_CMD;
	// writing 1 to W1S_READ@M1KFLHCTRL1
	M1KFLHCTRL1 = W1S_READ; // Write-1-Start M1K-READ

	// polling M1K_READ_DUTY@M1KSTS2 (b4@10BCh) before checking read data/status.
	while (M1KSTS2 & M1K_READ_DUTY);

	// reset counter to 0
	//M1KFLHCTRL4=0x00;	// 10A9h, m1k_rd_B_cnt_r[7:0]
	//M1KFLHCTRL5=0x00;	// 10AAh, m1k_rd_B_cnt_r[9:8]
}

//=============================================================================
//    M1K-HP-PROG is only for e-flash
//
//    addr    - e-flash address
//    dat     - Single-byte
//
//    Before writing 1 to W1S_M1K_HP_PE@M1KFLHCTRL1 to start M1K-HP-PROG,
//    it's required to poll M1K_HP_PROG_CYC@M1KSTS1.
//=============================================================================
void M1K_HP_PROG(DWORD addr, BYTE dat)
{
	set_M1K_HP_PROG_ADR(addr); // [23:0]
	M1K_HP_PROG_DATA = dat; // Single-byte
	SET_MASK_VAL(M1KFLHCTRL8, BIT7+BIT6, M1K_HP_PROG_CMD);	// b7-6@10D4h, 01b:HP-PROG  10b:HP-ERASE  11b:HP-PROG then HP-ERASE
	//M1KFLHCTRL8 = M1K_HP_PROG_CMD; // Single-byte-program

	// poll M1K_HP_PROG_CYC@M1KSTS1.
	while (M1KSTS1 & M1K_HP_PROG_CYC);

	// writing 1 to start M1K-HP-PROG
	M1KFLHCTRL1 = W1S_M1K_HP_PE;

	// polling M1K_HP_PROG_CYC@M1KSTS1 (b4@10AFh)
	while (M1KSTS1 & M1K_HP_PROG_CYC);
}

//=============================================================================
//    {M1K-HP-ERASE} is only for e-flash size > 256K-byte (4K)
//
//    addr    - e-flash address
//
//    Before writing 1 to W1S_M1K_HP_PE@M1KFLHCTRL1 to start M1K-HP-ERASE only,
//    it's not required to poll M1K_HP_ERASE_CYC@M1KSTS1,
//    but required to poll M1K_HP_ERASE_QCNT.
//=============================================================================
void M1K_HP_ERASE(DWORD addr)
{
	set_M1K_HP_ERASE_ADR(addr); // [23:12]
	SET_MASK_VAL(M1KFLHCTRL8, BIT7+BIT6,M1K_HP_ERASE_CMD);	// b7-6@10D4h, 01b:HP-PROG  10b:HP-ERASE  11b:HP-PROG then HP-ERASE
	//M1KFLHCTRL8 = M1K_HP_ERASE_CMD; // Enqueue a 4K-byte erase command
	M1KFLHCTRL1=W1S_M1K_HP_PE;		// b2@10A6h, write-1-strat enqueue m1k_hp_ers_cmd

	// polling M1KSTS1_M1K_HP_ERASE_CYC@M1KSTS1 (b5@10AFh)
	while (M1KSTS1 & M1KSTS1_M1K_HP_ERASE_CYC);
}

//=============================================================================
//    {M1K-PROG} - Copy 1K data from DLM to the flash.
//
//    dir     - M1K_READ_SEL_FSPI*
//    src     - DMA Source (DLM)
//    dst     - DMA Destination (Flash)
//    bcnt    - DMA Size
//
// Before writing 1 to W1S_M1K_PE@M1KFLHCTRL1,
// it's required to poll M1K_PE_CYC@M1KSTS2.
// It's possible to poll M1K_*CYC after writing 1 to W1S_M1K*_PE,
// however, the fireware will stuck at the polling loop and cannot process other tasks.
//=============================================================================
void M1K_PROG(BYTE dir, DWORD src, DWORD dst, WORD bcnt)
{
	// >> CW1 workaround
#ifdef IT51385_CW1_workaround
	if (((dst + (bcnt - 1)) & 0xFF) == 0xFF)
	{
		bcnt = bcnt - 1;
		M1K_HP_PROG(dst + bcnt, ECReg(src + bcnt));
	}

#endif
	// CW1 workaround <<
	// DMA Source (DLM)
	set_M1K_DLM_BA(src); // [17:0]
	// DMA Destination (Flash)
	set_M1K_PE_LBA(dir, dst); // [25:0]
	// DMA Size
	bcnt = ((bcnt - 1) & M1K_PROG_BCNT); // up to 1024-byte
	M1KFLHCTRL7 = (BYTE)(bcnt >> 8); // [9:8]
	M1KFLHCTRL6 = (BYTE)(bcnt); // [7:0]
	SET_MASK_VAL(M1KFLHCTRL7, BIT7+BIT6, M1K_PROG_CMD);	// b7-6@10B9h, 01b:M1K-PROG  10b:M1K-ERASE
	//M1KFLHCTRL7 |= M1K_PROG_CMD;

	// poll M1K_PE_CYC@M1KSTS2
	while (M1KSTS2 & M1K_PE_CYC);

	// writing 1 to W1S_M1K_PE@M1KFLHCTRL1,
	M1KFLHCTRL1 = W1S_M1K_PE;

	// polling M1K_PE_CYC@M1KSTS2 (b6@10BCh)
	while (M1KSTS2 & M1K_PE_CYC);

	// reset counter to 0
	M1KFLHCTRL6=0x00;		// 10ABh, m1k_prog_B_cnt_r[7:0]
	M1KFLHCTRL7=0x00;		// 10B9h, m1k_prog_B_cnt_r[9:8]
}

//=============================================================================
//    {M1K-ERASE} - Erase the flash within an address range.
//=============================================================================
#define defM1K_addr_256K 256*0x400 //(256K)(0x40000)

void M1K_ERASE(BYTE dir, DWORD addr, WORD Sectors)
{
	set_M1K_PE_LBA(dir, addr); // [25:10]

	if (Sectors > 1)
	{
		if ((dir==DIR_EFLH)&&((FLHCTRL5R&0x0F)<=CnstFLHCTRL5R_EFlash_Size_256K))
		{
			addr += (0x400 * (Sectors-1)); // 1KB (1Kbyte Erase when E-flash and Flash size under 256k )
		}
		else
		{
			addr += (0x1000 * (Sectors-1)); // 4KB
		}
	}

	set_M1K_ERASE_UBA(addr); // [25:10]
	SET_MASK_VAL(M1KFLHCTRL7, BIT7+BIT6,M1K_ERASE_CMD); // b7-6@10B9h, 01b:M1K-PROG  10b:M1K-ERASE
	//M1KFLHCTRL7 = M1K_ERASE_CMD;
	// poll M1K_PE_CYC@M1KSTS2
	//while (M1KSTS2 & M1K_PE_CYC);
	// writing 1 to W1S_M1K_PE@M1KFLHCTRL1,
	M1KFLHCTRL1 = W1S_M1K_PE;

	// polling M1K_PE_CYC@M1KSTS2 (b6@10BCh)
	while (M1KSTS2 & M1K_PE_CYC);
}
//=============================================================================
//    {M1K-FETCH-READ} - Copy (Read) data from the flash to DLM.
//
//    dir     - M1K_READ_SEL_FSPI*
//    src     - DMA Source (Flash)
//    bcnt    - DMA Size
//
//    After writing 1 to W1S_READ@M1KFLHCTRL1,
//    it's required to poll M1K_READ_DUTY@M1KSTS2 before checking read data/status.
//=============================================================================
void M1K_FETCH_READ(BYTE dir, DWORD src, WORD bcnt)
{
	M1KFLHCTRL3 = M1KPHY; // M1K Physical Address
	// DMA Source (Flash)
	set_M1K_READ_LBA(dir, src); // [25:0]
	// DMA Size
	bcnt-=0x01;
	M1KFLHCTRL5 = (BYTE)(bcnt >> 8); // [9:8]
	M1KFLHCTRL4 = (BYTE)(bcnt); // [7:0]
	SET_MASK_VAL(M1KFLHCTRL5, BIT7+BIT6, M1K_FETCH_CMD);	// b7-6@10AAh, 01b:M1K-READ  10b:read from the EC code fetch source
	// writing 1 to W1S_READ@M1KFLHCTRL1
	M1KFLHCTRL1 = W1S_READ; // Write-1-Start M1K-READ

	// polling M1K_READ_DUTY@M1KSTS2 (b4@10BCh) before checking read data/status.
	while (M1KSTS2 & M1K_READ_DUTY);
}
//int OP_1K(BYTE Addr25_18,BYTE Addr17_10,BYTE Addr9_4,BYTE Sel_path,BYTE size9_4,BYTE Sel_mode)
int OP_1K(DWORD start_addr,BYTE Sel_path,BYTE size9_4,BYTE Select_DLM,BYTE Sel_mode)
{
	DWORD M1K_DLM_SEL;
	M1K_DLM_SEL = EC_RAMBase + Select_DLM*0x400;

	if (Sel_mode == M1K_Read_Mode)	//for read use
	{
		//check read size and read mode
		if (size9_4 != 0x00)
		{
		}
		else	//always 1K szie for program/erase
		{
			M1KFLHCTRL4=0xFF;	// 10A9h, m1k_rd_B_cnt_r[7:0]
			M1KFLHCTRL5=0x03;	// 10AAh, m1k_rd_cmd[1:0], 4'b0, m1k_rd_B_cnt_r[9:8]
		}

		if (Sel_path == M1K_Select_EM)
		{
			M1K_READ(DIR_EFLH, start_addr, (DWORD)M1K_DLM_SEL, 0x400);
		}
		else if (Sel_path == M1K_Select_SPI)
		{
			M1K_READ(DIR_SPI0, start_addr, (DWORD)M1K_DLM_SEL, 0x400);
		}
		else if (Sel_path == M1K_Select_fetch)
		{
			M1K_FETCH_READ(DIR_EFLH, start_addr, 0x400);
		}
	}
	else if (Sel_mode == M1K_Program_Mode) 	//for program use
	{
		if (Sel_path == M1K_Select_EM)
		{
			M1K_PROG(DIR_EFLH, (DWORD)M1K_DLM_SEL, start_addr, 0x400);
		}
		else if (Sel_path == M1K_Select_SPI)
		{
			M1K_PROG(DIR_SPI0, (DWORD)M1K_DLM_SEL, start_addr, 0x400);
		}
	}

	//while( M1KFLHCTRL1&MOBUSY  );
	return	1;
}

int OPErase(DWORD start_addr,WORD Sectors,BYTE Sel_path)
{
	if (Sel_path == M1K_Select_EM)
	{
		M1K_ERASE(DIR_EFLH, start_addr, Sectors); // 1 Sector : Flash size under 256K ->1K Byte
		//           : Flash size over  256K ->4K Byte
	}
	else if (Sel_path == M1K_Select_SPI)
	{
		M1K_ERASE(DIR_SPI0, start_addr, Sectors); // 1 Sector : 4K (FSPI just 4k Sector)
	}

	return	1;
}
//=============================================================================