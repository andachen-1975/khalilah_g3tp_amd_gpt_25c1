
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
	M1KFLHCTRL3 = M1KPHY; // M1K Physical Address

	// DMA Source (Flash)
	set_M1K_READ_LBA(dir, src); // [25:0]

	// DMA Destination (DLM)
	set_M1K_DLM_BA(dst); // [17:0]

	// DMA Size
	bcnt = ((bcnt - 1) & M1K_READ_BCNT); // up to 1024-byte
	M1KFLHCTRL5 = (BYTE)(bcnt >> 8); // [9:8]
	M1KFLHCTRL4 = (BYTE)(bcnt); // [7:0]

	M1KFLHCTRL5 |= M1K_READ_CMD;

	// writing 1 to W1S_READ@M1KFLHCTRL1
	M1KFLHCTRL1 = W1S_READ; // Write-1-Start M1K-READ

	// poll M1K_READ_DUTY@M1KSTS2 before checking read data/status.
	while (M1KSTS2 & M1K_READ_DUTY)
		;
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

	M1KFLHCTRL8 = M1K_HP_PROG_CMD; // Single-byte-program

	// poll M1K_HP_PROG_CYC@M1KSTS1.
	while (M1KSTS1 & M1K_HP_PROG_CYC)
		;

	// writing 1 to start M1K-HP-PROG
	M1KFLHCTRL1 = W1S_M1K_HP_PE;

	// poll M1K_HP_PROG_CYC@M1KSTS1.
	while (M1KSTS1 & M1K_HP_PROG_CYC)
		;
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

	M1KFLHCTRL8 = M1K_HP_ERASE_CMD; // Enqueue a 4K-byte erase command

	// poll M1K_HP_ERASE_QCNT
	while (M1K_HP_ERASE_QCNT >= 4)
		;

	// writing 1 to start M1K-HP-ERASE only
	M1KFLHCTRL1 = W1S_M1K_HP_PE;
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
	// DMA Source (DLM)
	set_M1K_DLM_BA(src); // [17:0]

	// DMA Destination (Flash)
	set_M1K_PE_LBA(dir, dst); // [25:0]

	// DMA Size
	bcnt = ((bcnt - 1) & M1K_PROG_BCNT); // up to 1024-byte
	M1KFLHCTRL7 = (BYTE)(bcnt >> 8); // [9:8]
	M1KFLHCTRL6 = (BYTE)(bcnt); // [7:0]

	M1KFLHCTRL7 |= M1K_PROG_CMD;

	// poll M1K_PE_CYC@M1KSTS2
	while (M1KSTS2 & M1K_PE_CYC)
		;

	// writing 1 to W1S_M1K_PE@M1KFLHCTRL1,
	M1KFLHCTRL1 = W1S_M1K_PE;

	// poll M1K_*CYC after writing 1 to W1S_M1K*_PE
	while (M1KSTS2 & M1K_PE_CYC)
		;
}

//=============================================================================
//    {M1K-ERASE} - Erase the flash within an address range.
//=============================================================================
void M1K_ERASE(BYTE dir, DWORD addr, BYTE sectors)
{
	set_M1K_PE_LBA(dir, addr); // [25:10]

	addr += (0x1000 * sectors); // 4KB

	set_M1K_ERASE_UBA(addr); // [25:10]

	M1KFLHCTRL7 = M1K_ERASE_CMD;

	// poll M1K_PE_CYC@M1KSTS2
	while (M1KSTS2 & M1K_PE_CYC)
		;

	// writing 1 to W1S_M1K_PE@M1KFLHCTRL1,
	M1KFLHCTRL1 = W1S_M1K_PE;

	// poll M1K_*CYC after writing 1 to W1S_M1K*_PE
	while (M1KSTS2 & M1K_PE_CYC)
		;
}

//=============================================================================