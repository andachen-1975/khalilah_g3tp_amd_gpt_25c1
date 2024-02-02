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

#ifndef BBK_MAIN_H
#define BBK_MAIN_H
#if 1

	#define LCTRLKSI        2
	#define LCTRLKSO        0
	#define RCTRLKSI        4
	#define RCTRLKSO        0


	//static void BBK_NormalMain(void);

	//static void BBK_Initialization(void);
	//static void BBK_InitRegs(void);
	//static void BBK_InitSio(void);
	//static void BBK_InitTimers(void);
	//static void BBK_ACPI(void);
	void OEM_BOOTBLOCK BBK_DisableAllInterrupt(void);
	void OEM_BOOTBLOCK BBK_Mirror_SPITriState(void);
	void OEM_BOOTBLOCK BBK_NormalMain(void);
	//static void BBK_InitClearInternalRam(void);
	//static void BBK_InitClearExternalRam(void);
	//void BBK_RamCode(BYTE useport);
	void OEM_BOOTBLOCK BBK_DisableCacheDma(void);
	void OEM_BOOTBLOCK BBK_Direct_Map_Core_Flash1(void);
	void OEM_BOOTBLOCK BBK_Direct_Map_Core_Flash2(void);
	void OEM_BOOTBLOCK BBK_CacheDma(BYTE num, DWORD addr);
	#ifdef BBK_PROTECT_SUPPORT
		void OEM_BOOTBLOCK Protect_Eflash_Area(void);
	#endif
	void OEM_BOOTBLOCK BBK_EC_Indirect_Selection(BYTE selection);



#endif
#endif

