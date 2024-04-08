/*----------------------------------------------------------------------------
 * Filename: BBK_Main.h  For Chipset: ITE.IT85XX
 *
 * Copyright (c) 2012 - , ITE Tech. Inc. All Rights Reserved.
 *
 * You may not present,reproduce,distribute,publish,display,modify,adapt,
 * perform,transmit,broadcast,recite,release,license or otherwise exploit
 * any part of this publication in any form,by any means,without the prior
 * written permission of ITE Tech. Inc.
 *---------------------------------------------------------------------------*/

#ifndef BBK_SPI_H
	#define BBK_SPI_H

	//typedef volatile unsigned char uchar_8;
	//typedef volatile unsigned short uint_16;
	//typedef volatile unsigned long ulong_32;

	#ifdef BBK_PROTECT_SUPPORT

		void OEM_BBKFLASH1 BBK_SPI_Read_ID(void);
		void OEM_BBKFLASH1 BBK_SPI_Read_256Bytes(void);
		void OEM_BBKFLASH2 BBK_SPI_Write_Status(void);
		void OEM_BBKFLASH2 BBK_SPI_Write_Enable_ctrl(int Ctrl);
		void OEM_BBKFLASH2 BBK_SPI_Erase(void);
		void OEM_BBKFLASH2 BBK_SPI_Write_256Bytes_aai(void);
		void OEM_BBKFLASH2 BBK_SPI_Write_256Bytes_common(void);

	#endif
	void OEM_BOOTBLOCK BBK_SwMirror(void);
	//void BBK_LoadSPIFucnToRam(FUNCT_PTR_V_V funcpoint);
	//void BBK_Functo_0xFE00(void);
#endif
void OEM_BOOTBLOCK BBK_Recovery(void);
#ifdef BBK_CHECKSUM_SUPPORT
	WORD OEM_BBKFLASH1 BBK_CalculateChkSumbyIndirect(ulong_32 p_start_addr, ulong_32 p_end_addr, ulong_32 p_checksum_H, ulong_32 p_checksum_L);
	//WORD BBK_CalculateWordCheckSum(ulong_32 p_start_addr, ulong_32 p_end_addr, ulong_32 p_checksum_H, ulong_32 p_checksum_L);
	void OEM_BOOTBLOCK BBK_CheckSumFailProcess(void);
#endif

void OEM_BOOTBLOCK BBK_ChangePLLFrequency(BYTE newseting);


