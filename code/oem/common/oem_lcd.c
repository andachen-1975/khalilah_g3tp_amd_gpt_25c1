/*
 * TITLE: OEM_LCD.C - panel control function code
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
#define DEBUG_EC_LCD		FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_LCD)
	#define ECLCD_RamDebug(x)	RamDebug(x)
#else
	#define ECLCD_RamDebug(x)   {}
#endif

/**
 * @brief Enables the touchscreen by resetting and enabling the touchscreen hardware.
 *
 * This function performs the following actions:
 * - Turns off the touchscreen reset signal (TS_RST_OFF).
 * - Turns on the touchscreen enable signal (TS_EN_ON).
 *
 * Call this function to initialize or re-enable the touchscreen interface.
 */
void TouchScreenEnable(void)
{
	TS_RST_OFF();
	TS_EN_ON();
}

/**
 * @brief Disables the touchscreen functionality.
 *
 * This function turns off the touchscreen by deactivating the enable signal
 * and activating the reset signal. It is typically used to power down or
 * reset the touchscreen hardware.
 */
void TouchScreenDisable(void)
{
	TS_EN_OFF();
	TS_RST_ON();
}