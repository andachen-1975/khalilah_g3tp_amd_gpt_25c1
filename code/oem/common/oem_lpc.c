/*
 * TITLE: OEM_LPC.C - LPC function code
 *
 * Copyright (c) 2023- , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

/* Include all header file */
#include "..\include.h"
#include "oem_include.h"

/*
 * Local Parameter Process Definition
 */
#define DEBUG_EC_LPC		FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_LPC)
	#define ECLPC_RamDebug(x)	RamDebug(x)
#else
	#define ECLPC_RamDebug(x)   {}
#endif

/*
 * HLPC: Host Translation
 * The SMFI provides an HLPC interface between the host bus and the M bus.
 * The flash is mapped into the host memory address space for host accesses.
 * The flash is also mapped into the EC memory address space for EC accesses.
 *
 * After the LPC address translation is done, the host memory transaction is
 * forwarded to M-bus (flash interface) if it is accessing an unprotected
 * region. The host side can��t issue a write transaction until the firmware
 * write 1 to HOSTWA bit SMECCS register.
 */

/*
 * The selection of HLPC protect mode use P0ZR
 */
void HLPC_Protect0Mode(UINT8 mode)
{
	if (mode==ProtectMode_ReadProtection ||
			mode==ProtectMode_WriteProtection ||
			mode==ProtectMode_RWProtection)
	{
		P0ZR|=mode;
	}
}

/*
 * The selection of HLPC protect size use P0ZR
 */
void HLPC_Protect0Size(UINT8 size)
{
	P0ZR|=size;
}

/*
 * The selection of HLPC protect mode use P1ZR
 */
void HLPC_Protect1Mode(UINT8 mode)
{
	if (mode==ProtectMode_ReadProtection ||
			mode==ProtectMode_WriteProtection ||
			mode==ProtectMode_RWProtection)
	{
		P1ZR|=mode;
	}
}

/*
 * The selection of HLPC protect size use P1ZR
 */
void HLPC_Protect1Size(UINT8 size)
{
	P1ZR|=size;
}

/*
 * The selection of HLPC protect mode use P0ZR
 */
void HLPC_Protect2Mode(UINT8 mode)
{
	if (mode==ProtectMode_ReadProtection ||
			mode==ProtectMode_WriteProtection ||
			mode==ProtectMode_RWProtection)
	{
		P2ZR|=mode;
	}
}

/*
 * The selection of HLPC protect size use P0ZR
 */
void HLPC_Protect2Size(UINT8 size)
{
	P2ZR|=size;
}

/*
 * The selection of HLPC protect mode use P1ZR
 */
void HLPC_Protect3Mode(UINT8 mode)
{
	if (mode==ProtectMode_ReadProtection ||
			mode==ProtectMode_WriteProtection ||
			mode==ProtectMode_RWProtection)
	{
		P3ZR|=mode;
	}
}

/*
 * The selection of HLPC protect size use P1ZR
 */
void HLPC_Protect3Size(UINT8 size)
{
	P3ZR|=size;
}

/*
 * To lock protect related registers
 */
void HLPC_LockProtectRelatedRegisters(void)
{
	SET_MASK(SMECCS, LKPRR);
}

/*
 * The example of writeing protect 0x180000 ~ 0x1FFFFF
 *  bit 23  P1BA0R.bit3
 *  bit 22  P1BA0R.bit2
 *  bit 21  P1BA0R.bit1
 *  bit 20  P1BA0R.bit0

 *  bit 19  P1BA1R.bit7
 *  bit 18  P1BA1R.bit6
 *  bit 17  P1BA1R.bit5
 *  bit 16  P1BA1R.bit4
 *  bit 15  P1BA1R.bit3
 *  bit 14  P1BA1R.bit2
 *  bit 13  P1BA1R.bit1
 *  bit 12  P1BA1R.bit0
 */

/*
 *8k		0x336000 ~0x338000
 *32k       0x338000 ~0x340000
 *256k      0x340000 ~0x380000
 *512k      0x380000 ~0x400000
 */

/*
 * Setup protect window #0
 * EC eFlash protection
 */
void HLPC_WriteProtect0(void)
{
#ifdef MIRROR_CODE_SUPPORT
	/* 0x000000 ~ 0x20000 128K */
	P0BA0R = 0x00;
	P0BA1R = 0x00;
	HLPC_Protect0Mode(ProtectMode_WriteProtection);
	//#if (EC_CODE_SIZE == EC_128KB)
	//	HLPC_Protect0Size(ProtectSize_128K);
	//#else
	HLPC_Protect0Size(ProtectSize_256K);
	//#endif
#else
	/* 0x336000 ~0x338000 8K */
	P0BA0R = 0x3;
	P0BA1R = 0x36;
	HLPC_Protect0Mode(ProtectMode_WriteProtection);
	HLPC_Protect0Size(ProtectSize_8K);
#endif /* (MIRROR_CODE_SUPPORT) */
}

/*
 * Enable Protect Window #0
 */
void HLPC_WriteProtectEnable0(void)
{
	P0BA0R = 0x00;
	P0BA1R = 0x00;
	P0ZR = 0x00;
}

/*
 * Setup protect window #1
 */
void HLPC_WriteProtect1(void)
{
#ifdef MIRROR_CODE_SUPPORT
#else
	/* 0x338000 ~0x340000    32K */
	P1BA0R = 0x03;
	P1BA1R = 0x38;
	HLPC_Protect1Mode(ProtectMode_WriteProtection);
	HLPC_Protect1Size(ProtectSize_32K);
#endif /* (MIRROR_CODE_SUPPORT) */
}

/*
 * Enable Protect Window #1
 */
void HLPC_WriteProtectEnable1(void)
{
	P1BA0R = 0x00;
	P1BA1R = 0x00;
	P1ZR = 0x00;
}

/*
 * Setup protect window #2
 */
void HLPC_WriteProtect2(void)
{
#ifdef MIRROR_CODE_SUPPORT
#else
	/* 0x340000 ~0x380000 256k */
	P2BA0R = 0x03;
	P2BA1R = 0x40;
	HLPC_Protect2Mode(ProtectMode_WriteProtection);
	HLPC_Protect2Size(ProtectSize_256K);
#endif /* (MIRROR_CODE_SUPPORT) */
}

/*
 * Enable Protect Window #2
 */
void HLPC_WriteProtectEnable2(void)
{
	P2BA0R = 0x00;
	P2BA1R = 0x00;
	P2ZR = 0x00;
}

/*
 * Setup protect window #3
 */
void HLPC_WriteProtect3(void)
{
#ifndef MIRROR_CODE_SUPPORT
	/* 0x340000 ~0x380000 256k */
	P3BA0R = 0x03;
	P3BA1R = 0x80;
	HLPC_Protect3Mode(ProtectMode_WriteProtection);
	HLPC_Protect3Size(ProtectSize_512K);
#endif /* (MIRROR_CODE_SUPPORT) */
}

/*
 * Enable Protect Window #3
 */
void HLPC_WriteProtectEnable3(void)
{
	P3BA0R = 0x00;
	P3BA1R = 0x00;
	P3ZR = 0x00;
}

/*
 * The function of service LPC reset interrupt in system on
 */
void LpcResetService(void)
{
	if (IS_MASK_SET(u8EVT_Status1,LPCReset))
	{
		CLEAR_MASK(u8EVT_Status1,LPCReset);
		/*
		 * GPD4 (PLTRST) ->
		 * FLOW #1 : WKO[24] -> WUI4(WU24) -> INT17 (INT G2-1)
		 * FLOW #2 : WKO[111] -> WUI63(WU111) -> INT116 (INT G14-4)
		 */
#if (LPCRST_WUI4_Support)
		/* Enable WUI4 */
		//SET_MASK(WUENR2, BIT4);
		/* Enable WU4 interrupt */
		SET_MASK(IER2, BIT1);
#endif
#if (PLTRST_WUI63_Support)
		/* Enable  interrupt */
		SET_MASK(IER14, BIT4);
#endif

		if (SystemIsS0)
		{
			Hook_LPCRST();
		}
	}
}
