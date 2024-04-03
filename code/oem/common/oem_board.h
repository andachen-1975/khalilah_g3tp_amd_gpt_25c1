/*
 * TITLE: OEM_ASM.H - OEM_BOARD.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_BOARD_H
#define OEM_BOARD_H

extern UINT16 SetupHwVcLimit(void);
extern UINT16 SetupHwVcLimitFactory(void);
extern UINT8 GetGpuIdToDxState(void);
#if (PLATFORM_ID == AMD_PLATFORM)
	extern UINT8 GetStmLimitIndex(void);
#else
	extern void WABoardIdOverWrite(void);
#endif
#endif
