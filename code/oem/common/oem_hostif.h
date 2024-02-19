/*
 * TITLE: OEM_HOSTIF.H - OEM_HOSTIF.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */
#ifndef OEM_HOSTIF_H
#define OEM_HOSTIF_H

/*-----------------------------------------------------------------------------
 * Parameter & Label Process Definition
 *---------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------
 * Data Structure Prototype
 *---------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------
 * External Calling Prototype
 *---------------------------------------------------------------------------*/
extern void InitSysMemory2ECRam(void);
extern void std_memset(UINT8 *p_ptr, UINT8 p_value, UINT16 P_num);
extern void std_memcpy(UINT8 *p_destination, UINT8 *p_source, UINT16 P_num);
//-----------------------------------------------------------------------------
#endif  //OEM_HOSTIF_H
/*-----------------------------------------------------------------------------
 * End of OEM_HOSTIF.H */
