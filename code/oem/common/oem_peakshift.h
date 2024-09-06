/*
 * TITLE: OEM_PEAKSHIFT.H - OEM_PEAKSHIFT.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_PEAKSHIFT_H
#define OEM_PEAKSHIFT_H

extern void InitPeakShiftData(void);
extern void Hook_DA_PeakShiftData(void);
extern void GetPeakShiftState(void);
extern UINT8 CheckPeakShiftBatLow(void);
extern void SynchronizePeakShiftTime(void);


#endif
