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

/**
 * @brief Initializes the system memory mapping for external RAM to ECRam windows.
 *
 * This function configures the base addresses, access sizes, and enables the host RAM windows
 * for external RAM. The configuration depends on whether HP_BAT_SAFETY_SUPPORT is enabled.
 *
 * - Sets the base address for Host RAM Window 0 to 0x000.
 * - Sets the base address for Host RAM Window 1 to 0x800.
 * - Sets the access allow size for both windows to 2048 bytes.
 * - Enables both Window 0 and Window 1.
 *
 * @note The configuration is identical regardless of the HP_BAT_SAFETY_SUPPORT macro in this implementation,
 *       but the structure allows for future differentiation.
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

/**
 * @brief Copies a block of memory from source to destination.
 *
 * This function copies P_num bytes from the memory area pointed to by p_source
 * to the memory area pointed to by p_destination.
 *
 * @param p_destination Pointer to the destination buffer where the content is to be copied.
 * @param p_source Pointer to the source buffer from which the content is to be copied.
 * @param P_num Number of bytes to copy.
 */
void std_memcpy(UINT8 *p_destination,UINT8 *p_source,UINT16 P_num)
{
	UINT16 l_num;

	for (l_num=0x00; l_num<P_num; l_num++)
	{
		*(p_destination+l_num) = *(p_source+l_num);
	}
}


/**
 * @brief Sets a block of memory to a specified value.
 *
 * This function fills the first P_num bytes of the memory area pointed to by p_ptr
 * with the constant byte value p_value.
 *
 * @param p_ptr   Pointer to the start of the memory block to fill.
 * @param p_value Value to set each byte of the memory block to.
 * @param P_num   Number of bytes to set.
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
