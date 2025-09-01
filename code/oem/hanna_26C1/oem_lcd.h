/*
 * TITLE: OEM_LCD.H - OEM_LCD.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_LCD_H
#define OEM_LCD_H

#if (SUPPORT_DDS_PANEL)
	extern void Hook_F0_DDS_Mode(void);
	extern void Hook_B8_DDS_PWM(void);
#endif
#endif

