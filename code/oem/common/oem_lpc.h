/*
 * TITLE: OEM_LPC.H - OEM_LPC.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_LPC_H
#define OEM_LPC_H

/*
 * Protect mode define
 */
#define ProtectMode_ReadProtection      0x00    /* Read protection */
#define ProtectMode_WriteProtection     0x40    /* Write protection */
#define ProtectMode_RWProtection        0x80    /* Read+Write protection */

/*
 * Protect size define
 */
#define ProtectSize_Disable             0x00
#define ProtectSize_4K                  0x01
#define ProtectSize_8K                  0x02
#define ProtectSize_16K                 0x03
#define ProtectSize_32K                 0x04
#define ProtectSize_64K                 0x05
#define ProtectSize_128K                0x06
#define ProtectSize_256K                0x0E
#define ProtectSize_512K                0x07
#define ProtectSize_1M                  0x08
#define ProtectSize_2M                  0x09
#define ProtectSize_4M                  0x0A
#define ProtectSize_8M                  0x0B


extern void HLPC_Protect0Mode(UINT8 mode);
extern void HLPC_Protect0Size(UINT8 size);
extern void HLPC_WriteProtect0(void);
extern void HLPC_WriteProtectEnable0(void);
extern void HLPC_Protect1Mode(UINT8 mode);
extern void HLPC_Protect1Size(UINT8 size);
extern void HLPC_WriteProtect1(void);
extern void HLPC_WriteProtectEnable1(void);
extern void HLPC_Protect2Mode(UINT8 mode);
extern void HLPC_Protect2Size(UINT8 size);
extern void HLPC_WriteProtect2(void);
extern void HLPC_WriteProtectEnable2(void);
extern void HLPC_Protect3Mode(UINT8 mode);
extern void HLPC_Protect3Size(UINT8 size);
extern void HLPC_WriteProtect3(void);
extern void HLPC_WriteProtectEnable3(void);
extern void HLPC_LockProtectRelatedRegisters(void);
extern void LpcResetService(void);
#endif
