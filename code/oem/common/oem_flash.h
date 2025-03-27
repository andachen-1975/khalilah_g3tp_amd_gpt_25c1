/*
 * TITLE: OEM_FLASH.H - OEM_FLASH.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_FLASH_H
#define OEM_FLASH_H

#define FlashBIOS               0x00
#define UpdateESCD              0x01

typedef struct InitProtectEflashReg
{
	UINT8    index;
	UINT8    value;
} sInitProtectEflashReg;


extern void RamProgram(UINT8 useport, UINT8 ESCD);
extern void RamCode(UINT8 with_timeout);
extern void RamCodeWithTimeOut(void);
extern void Get_BbkLockStatus(void);
extern void Check_BbkUnLock(void);

#ifdef MIRROR_CODE_SUPPORT

	#ifdef MIRROR_WRITEONCE_SUPPORT
		extern void Mirror_WriteOnce(void);
	#endif /*MIRROR_WRITEONCE_SUPPORT*/

	extern void Mirror_SPITriState(void);
	extern void Mirror_SwMirror(void);
	extern void Mirror_SPILink(void);
	extern void ec_select_internal_spi(void);

	#if (HP_BAT_SAFETY_SUPPORT)
		extern void Oem_GetBatterySaftyLock(void);
	#endif
#endif /*MIRROR_CODE_SUPPORT*/

extern UINT8 Oem_ReadTopSwapSpi(UINT32 addr, UINT16 size);
extern void Hook_Before_FlashECCode(void);
extern void eRPMC_Protect_Eflash_Area(void);
#endif