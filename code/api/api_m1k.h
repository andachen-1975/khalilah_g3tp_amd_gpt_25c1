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

void M1K_READ(BYTE dir, DWORD src, DWORD dst, WORD bcnt);
void M1K_HP_PROG(DWORD addr, BYTE dat);
void M1K_HP_ERASE(DWORD addr);
void M1K_PROG(BYTE dir, DWORD src, DWORD dst, WORD bcnt);
void M1K_ERASE(BYTE dir, DWORD addr, BYTE sectors);

#endif
