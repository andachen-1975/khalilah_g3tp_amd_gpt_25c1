/*
 * TITLE: OEM_HOSTIF.C -host (SUPER I/O) access function code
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
#define DEBUG_EC_HOST		FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_HOST)
	#define HOST_RamDebug(x)	RamDebug(x)
#else
	#define HOST_RamDebug(x)   	{}
#endif

/*
 * Local Parameter Process Definition
 */

/*
 * Init system memory cycle to EC external ram
 */
void InitSysMemory2ECRam(void)
{
#if (HP_BAT_SAFETY_SUPPORT)
	HRAMW0BA   = 0x00;                      /* Host RAM Winodws 0 Base Address external ram 0x000 */
	HRAMW1BA   = 0x80;                      /* Host RAM Windows 1 Base Address external ram 0x800 */
	HRAMW0AAS  = HostRamSize2048Byte;       /* Host RAM Windows 0 Access Allow Size (2048 bytes) */
	HRAMW1AAS  = HostRamSize2048Byte;       /* Host RAM Windows 1 Access Allow Size (2048 bytes) */
	HRAMWC     = Window0En | Window1En;     /* Host RAM Window Control window 0~1 enable */
#else
	HRAMW0BA   = 0x00;                      /* Host RAM Winodws 0 Base Address external ram 0x000 */
	HRAMW1BA   = 0x80;                      /* Host RAM Windows 1 Base Address external ram 0x800 */
	HRAMW0AAS  = HostRamSize2048Byte;       /* Host RAM Windows 0 Access Allow Size (2048 bytes) */
	HRAMW1AAS  = HostRamSize2048Byte;       /* Host RAM Windows 1 Access Allow Size (2048 bytes) */
	HRAMWC     = Window0En | Window1En;     /* Host RAM Window Control window 0~1 enable */
#endif
}

#if (UCSI_SUPPORT || TYPEC_PD_SUPPORT)

/*
 * external memory copy
 */
void std_memcpy(UINT8 *p_destination,UINT8 *p_source,UINT16 P_num)
{
	UINT16 l_num;

	for (l_num=0x00; l_num<P_num; l_num++)
	{
		*(p_destination+l_num) = *(p_source+l_num);
	}
}


/*
 * external memory set
 */
void std_memset(UINT8 *p_ptr,UINT8 p_value,UINT16 P_num)
{
	UINT16 l_num;

	for (l_num=0x00; l_num<P_num; l_num++)
	{
		*(p_ptr+l_num) = p_value;
	}
}
#endif

/*-----------------------------------------------------------------------------
 * End of OEM_HOSTIF.C */
