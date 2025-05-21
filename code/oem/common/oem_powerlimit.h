/*
 * TITLE: OEM_PECI.H - OEM_PECI.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */
#ifndef OEM_POWERLIMIT_H
#define OEM_POWERLIMIT_H

#include "oem_project.h"

#if (PLATFORM_ID == AMD_PLATFORM)
	extern void HookDplxInBatteryMode(void);
#endif

#endif