/*
 * TITLE: OEM_VER.C - EC firmware version function code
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

#define EC_FW_INDEX				5

/* EC firmware version */
#define Num_PDAdapter 			2
#define Num_Fan 				2
#define Num_Bat 				1
#define CustomerName  			0xA1
/* 00: Unknow */
/* A1: Hp */
/* A2: LG */
/* A3: CB */

/* Platform Specificition */
#define PS_SmartAdapter 		1   /* bit0 */
#define PS_SmartCharger 		1   /* bit1 */
#define PS_TP_LED       		0   /* bit2 */
#define PS_CapsBtn      		0   /* bit3 */
#define PS_WiFi_LED     		0   /* bit4 */
#define PS_BAT_ADT      		1   /* bit5 */
#define PS_Pstate       		1   /* bit6 */
/* ----------------------------------------------------------------------------
	Customer informations
	---------------------------------------------------------------------------- */
const OEM_VERSION_RODATA CBYTE oem_version_table[] =
{
#if (PROJECT_PLATFORM == OPP_RPL)
	"$Rev$"								/* RevSignature */
	"010400"							/* CustomerRev */
	"Sebastian 1.0_RPL_PD_23C1" 		/* CustomerInfo */
	"#2023/06/01"						/* QuantaBuildDate */
	"0PDI/0PDJ_RPLP/U"					/* QuantaModelName */
	"ITE 5120"							/* KBCInformation*/
#elif (PROJECT_PLATFORM == OPP_ADLN)
	"$Rev$"								/* RevSignature */
	"622100"							/* CustomerRev */
	"Sebastian 1.0_ADLN_23C1" 			/* CustomerInfo */
	"#2023/02/09"						/* QuantaBuildDate */
	"0PDL_ADLN"							/* QuantaModelName */
	"ITE 5120"							/* KBCInformation*/
#elif (PROJECT_PLATFORM == OPP_JSL)
	"$Rev$"								/* RevSignature */
	"630700"							/* CustomerRev */
	"Sebastian 1.0_JSL_23C1" 			/* CustomerInfo */
	"#2022/09/15"						/* QuantaBuildDate */
	"0PDK_JSL"							/* QuantaModelName */
	"ITE 5120"							/* KBCInformation*/
#endif
};

void LoadECVerToRam(void)
{
	UINT8 i;

	for (i=0; i<=5; i++)
	{
		EC_Ver_Ram_Buf[i]=oem_version_table[EC_FW_INDEX+i];
	}

	u8PsByte0=CustomerName;
	u8PsByte1=(Num_Fan+(Num_Bat << 4));
	//u8PsByte2=(PS_SmartAdapter +(PS_SmartCharger<< 1)+(PS_TP_LED<<2)+(PS_CapsBtn<<3)+(PS_WiFi_LED<<4)+(PS_BAT_ADT<<5)+(PS_Pstate<<6) );
	u8PsByte2 = (Num_PDAdapter);
	//#ifdef BBK_PROTECT_SUPPORT
	//	u8BBKVersion = BBKString[7];
	//#else
	u8BBKVersion = 0x00;
	//#endif
}