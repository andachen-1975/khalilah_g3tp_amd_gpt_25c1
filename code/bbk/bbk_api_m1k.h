/*
 * ****************************************************************************
 * Api_m1k.h
 * ****************************************************************************
 */

#ifndef BBK_API_M1K_H
#define BBK_API_M1K_H


#if 0
	//Jay - IT513XX_20240823_pw123 <<++
	//=============================================================================
	//	M1K RWI feature
	//=============================================================================
	#define IT51385_CW1_workaround
	//#undef IT51385_CW1_workaround

	#define M1K_RWI_En 1 // 1 / 0

	//#define  Winbond58nm_KGD_bug_workaround

	// poll M1K_HP_ERASE_QCNT (the queue is full ,if it read return 4)
	#define IS_M1K_ERASE_QCNT_Full() (M1K_HP_ERASE_QCNT >= 4)

	// polling M1K_HP_ERASE_CYC@M1KSTS1 (b5@10AFh)
	#define M1k_Check_HpErase_CycleDone() while (M1KSTS1 & M1K_HP_ERASE_CYC)

	// polling M1K_HP_PROG_CYC@M1KSTS1 (b4@10AFh)
	#define M1k_Check_HpProg_CycleDone() 	while (M1KSTS1 & M1K_HP_PROG_CYC)

	// poll M1K_PE_CYC@M1KSTS2
	//#define M1k_Check_PE_CycleDone()	while (M1KSTS2 & M1K_PE_CYC)

	// polling M1K_READ_DUTY@M1KSTS2 (b4@10BCh) before checking read data/status.
	#define M1k_Check_Read_CycleDone() 	while (M1KSTS2 & M1K_READ_DUTY)

	//=============================================================================
	//
	//	Manual Flash 1K Command
	//
	//=============================================================================
	#define DIR_EFLH 0x00 //
	#define DIR_SPI0 0x80 // BIT7:FSPI
	#define DIR_SPI1 0xC0 // BIT7:FSPI + BIT6:FSCE1

#endif

extern void OEM_BOOTBLOCK BBK_M1K_READ(BYTE dir, DWORD src, DWORD dst, WORD bcnt);
extern void OEM_BOOTBLOCK BBK_M1K_PROG(BYTE dir, DWORD src, DWORD dst, WORD bcnt);
extern void OEM_BOOTBLOCK BBK_M1K_ERASE(BYTE dir, DWORD addr, WORD Sectors);
extern void OEM_BOOTBLOCK BBK_M1K_Initialization(void);

#endif
//Jay - IT513XX_20240823_pw123 ++>>

