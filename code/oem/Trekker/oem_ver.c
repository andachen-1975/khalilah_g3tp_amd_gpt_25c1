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

#if (PROJECT_PLATFORM == ENVY_ARL_DIS)
	/* ----------------------------------------------------------------------------
	* Quanta internal information
	* ---------------------------------------------------------------------------- */
	const OEM_VERSION_RODATA unsigned char KBCInformation[] 	= "ITE 51366";
	const OEM_VERSION_RODATA unsigned char QuantaModelName[] 	= "G7J";
	const OEM_VERSION_RODATA unsigned char QuantaBuildDate[] 	= "2025/01/06";
	/* ----------------------------------------------------------------------------
	* Customer informations
	* ---------------------------------------------------------------------------- */
	const OEM_VERSION_RODATA unsigned char CustomerInfo[] 		= "Trekker 1.0 ARL-H 25C1";
	#if (SUPPORT_M1_EC)
		const OEM_VERSION_RODATA unsigned char CustomerRev[] 		= "86151M";
	#else
		const OEM_VERSION_RODATA unsigned char CustomerRev[] 		= "861500";
	#endif
	const OEM_VERSION_RODATA unsigned char RevSignature[] 		= "$Rev$";
#elif (PROJECT_PLATFORM == ENVY_ARL_UMA)
	/* ----------------------------------------------------------------------------
	* Quanta internal information
	* ---------------------------------------------------------------------------- */
	const OEM_VERSION_RODATA unsigned char KBCInformation[] 	= "ITE 51366";
	const OEM_VERSION_RODATA unsigned char QuantaModelName[] 	= "G7JA";
	const OEM_VERSION_RODATA unsigned char QuantaBuildDate[] 	= "2025/01/06";
	/* ----------------------------------------------------------------------------
	* Customer informations
	* ---------------------------------------------------------------------------- */
	const OEM_VERSION_RODATA unsigned char CustomerInfo[] 		= "Trekker 1.0 ARL-H 25C1";
	#if (SUPPORT_M1_EC)
		const OEM_VERSION_RODATA unsigned char CustomerRev[] 		= "83151M";
	#else
		const OEM_VERSION_RODATA unsigned char CustomerRev[] 		= "831500";
	#endif
	const OEM_VERSION_RODATA unsigned char RevSignature[] 		= "$Rev$";
#elif (PROJECT_PLATFORM == ENVY_RPL)
	/* ----------------------------------------------------------------------------
	* Quanta internal information
	* ---------------------------------------------------------------------------- */
	const OEM_VERSION_RODATA unsigned char KBCInformation[] 	= "ITE 51366";
	const OEM_VERSION_RODATA unsigned char QuantaModelName[] 	= "G7JB";
	const OEM_VERSION_RODATA unsigned char QuantaBuildDate[] 	= "2025/01/06";
	/* ----------------------------------------------------------------------------
	* Customer informations
	* ---------------------------------------------------------------------------- */
	const OEM_VERSION_RODATA unsigned char CustomerInfo[] 		= "Trekker 1.0 RPL-H 25C1";
	#if (SUPPORT_M1_EC)
		const OEM_VERSION_RODATA unsigned char CustomerRev[] 		= "82151M";
	#else
		const OEM_VERSION_RODATA unsigned char CustomerRev[] 		= "821500";
	#endif
	const OEM_VERSION_RODATA unsigned char RevSignature[] 		= "$Rev$";
#elif (PROJECT_PLATFORM == ENVY_ARL_UMA_14)
	/* ----------------------------------------------------------------------------
	* Quanta internal information
	* ---------------------------------------------------------------------------- */
	const OEM_VERSION_RODATA unsigned char KBCInformation[] 	= "ITE 51366";
	const OEM_VERSION_RODATA unsigned char QuantaModelName[] 	= "G7KA";
	const OEM_VERSION_RODATA unsigned char QuantaBuildDate[] 	= "2024/12/20";
	/* ----------------------------------------------------------------------------
	* Customer informations
	* ---------------------------------------------------------------------------- */
	const OEM_VERSION_RODATA unsigned char CustomerInfo[] 		= "Agusta 1.0 ARL-H 25C1";
	#if (SUPPORT_M1_EC)
		const OEM_VERSION_RODATA unsigned char CustomerRev[] 		= "94081M";
	#else
		const OEM_VERSION_RODATA unsigned char CustomerRev[] 		= "940800";
	#endif
	const OEM_VERSION_RODATA unsigned char RevSignature[] 		= "$Rev$";
#else	//if (PROJECT_PLATFORM == ENVY_RPL_14)
	/* ----------------------------------------------------------------------------
	* Quanta internal information
	* ---------------------------------------------------------------------------- */
	const OEM_VERSION_RODATA unsigned char KBCInformation[] 	= "ITE 51366";
	const OEM_VERSION_RODATA unsigned char QuantaModelName[] 	= "G7K";
	const OEM_VERSION_RODATA unsigned char QuantaBuildDate[] 	= "2024/12/20";
	/* ----------------------------------------------------------------------------
	* Customer informations
	* ---------------------------------------------------------------------------- */
	const OEM_VERSION_RODATA unsigned char CustomerInfo[] 		= "Agusta 1.0 RPL-H 25C1";
	#if (SUPPORT_M1_EC)
		const OEM_VERSION_RODATA unsigned char CustomerRev[] 		= "93081M";
	#else
		const OEM_VERSION_RODATA unsigned char CustomerRev[] 		= "930800";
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