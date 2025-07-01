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
	EC Firmware Informations
   -------------------------------------------------------------------------- */
#if (PROJECT_PLATFORM == OPP_0B3_GRG)
	/* ------------------------------------------------------------------------
	* Quanta internal information
	*------------------------------------------------------------------------*/
	const OEM_VERSION_RODATA unsigned char KBCInformation[] 	= "ITE 51366";
	const OEM_VERSION_RODATA unsigned char QuantaModelName[] 	= "0PEN";
	const OEM_VERSION_RODATA unsigned char QuantaBuildDate[] 	= "2025/06/09";
	/* ------------------------------------------------------------------------
	* Customer informations
	*------------------------------------------------------------------------*/
	const OEM_VERSION_RODATA unsigned char CustomerInfo[] 		= "Costa_GRG_26C1";
	#if (SUPPORT_M1_EC)
		const OEM_VERSION_RODATA unsigned char CustomerRev[] 	= "08001M";
	#else
		const OEM_VERSION_RODATA unsigned char CustomerRev[] 	= "080000";
	#endif
	const OEM_VERSION_RODATA unsigned char RevSignature[] 		= "$Rev$";
#elif (PROJECT_PLATFORM == OPP_0B3_HPT)
	/* ------------------------------------------------------------------------
	* Quanta internal information
	*------------------------------------------------------------------------*/
	const OEM_VERSION_RODATA unsigned char KBCInformation[] 	= "ITE 51366";
	const OEM_VERSION_RODATA unsigned char QuantaModelName[] 	= "0PEL_0PEM";
	const OEM_VERSION_RODATA unsigned char QuantaBuildDate[] 	= "2025/06/13";
	/* ------------------------------------------------------------------------
	* Customer informations
	*------------------------------------------------------------------------*/
	const OEM_VERSION_RODATA unsigned char CustomerInfo[] 		= "Costa_HPT_26C1";
	#if (SUPPORT_M1_EC)
		const OEM_VERSION_RODATA unsigned char CustomerRev[] 	= "09001M";
	#else
		const OEM_VERSION_RODATA unsigned char CustomerRev[] 	= "090200";
	#endif
	const OEM_VERSION_RODATA unsigned char RevSignature[] 		= "$Rev$";
#elif (PROJECT_PLATFORM == OPP_0B3_MDC)
	/* ------------------------------------------------------------------------
	* Quanta internal information
	*------------------------------------------------------------------------*/
	const OEM_VERSION_RODATA unsigned char KBCInformation[] 	= "ITE 51366";
	const OEM_VERSION_RODATA unsigned char QuantaModelName[] 	= "0PEK";
	const OEM_VERSION_RODATA unsigned char QuantaBuildDate[] 	= "2025/05/14";
	/* ------------------------------------------------------------------------
	* Customer informations
	*------------------------------------------------------------------------*/
	const OEM_VERSION_RODATA unsigned char CustomerInfo[] 		= "Costa_MDC_26C1";
	#if (SUPPORT_M1_EC)
		const OEM_VERSION_RODATA unsigned char CustomerRev[] 	= "10001M";
	#else
		const OEM_VERSION_RODATA unsigned char CustomerRev[] 	= "100000";
	#endif
	const OEM_VERSION_RODATA unsigned char RevSignature[] 		= "$Rev$";
#endif

void LoadECVerToRam(void)
{
	UINT8 i;

	for (i=0; i<=5; i++)
	{
		EC_Ver_Ram_Buf[i]=CustomerRev[i];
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