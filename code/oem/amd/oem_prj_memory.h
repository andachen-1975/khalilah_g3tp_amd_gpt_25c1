/*
 * TITLE: OEM_MEMORY.H - OEM_MEMORY.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

/*
 * [Project Memory Range]
 *
 * 0x00080600-0x000806FF   OEM RAM 6
 * 0x00080700-0x0008077F   OEM RAM 7
 * 0x00081E00-0x00081EFF   OEM RAM 1E
 * 0x00081F00-0x00081FFF   OEM RAM 1E
 *
 *---------------------------------------------------------------------------*/
#ifndef OEM_PRJ_MEMORY_H
#define OEM_PRJ_MEMORY_H

#define OEMRAM6                 EC_RAMBase+0x0600   // EC_RAMBase+0x0600
#define OEMRAM7                 EC_RAMBase+0x0700   // EC_RAMBase+0x0700

//*******************************************************************************
//-------------------------------------------------------------------------------
//  STEVEN SET MEMORY FOR BUILD PASS
//-------------------------------------------------------------------------------
//*******************************************************************************

#define nVidia_data				ECMEM_U8(OEMRAM1F+0x00)

//-----------------------------------------------------------------------------
#endif  //OEM_PRJ_MEMORY_H
/*-----------------------------------------------------------------------------
 * End of OEM_PRJ_MEMORY_H */

