/*
 * ****************************************************************************
 * Api_m1k.h
 * ****************************************************************************
 */

#ifndef API_M1K_H
#define API_M1K_H

//=============================================================================
//
//	Manual Flash 1K Command
//
//=============================================================================
#define DIR_EFLH 0x00 //
#define DIR_SPI0 0x80 // BIT7:FSPI
#define DIR_SPI1 0xC0 // BIT7:FSPI + BIT6:FSCE1


//Select_path
#define M1K_Select_EM	0 // Eflash
#define M1K_Select_SPI	1 // FSPI
#define M1K_Select_fetch 2

//Select_mode
#define M1K_Read_Mode		0
#define M1K_Program_Mode		1

#define DLM_Select(X)  X    //X * 0x400   
// 0: 0x0000~0x03FF   1: 0x0400~0x07FF   2: 0x0800~0x0BFF   3: 0x0C00~0x0FFF

extern void FSPI_3BYTE_Mode(void);
extern void FSPI_4BYTE_Mode(void);

void M1K_READ(BYTE dir, DWORD src, DWORD dst, WORD bcnt);
void M1K_HP_PROG(DWORD addr, BYTE dat);
void M1K_HP_ERASE(DWORD addr);
void M1K_PROG(BYTE dir, DWORD src, DWORD dst, WORD bcnt);
void M1K_ERASE(BYTE dir, DWORD addr, WORD Sectors);
extern int OP_1K(DWORD start_addr, BYTE Sel_path, BYTE size9_4, BYTE Sel_DLM, BYTE Sel_mode);
extern int OPErase(DWORD start_addr, WORD Sectors, BYTE Sel_path);
#endif
