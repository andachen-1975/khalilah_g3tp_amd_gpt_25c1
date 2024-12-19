/*
 * TITLE: OEM_HPPLN.H - OEM_HPPLN.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */
#ifndef _OEM_HPPLN_H
#define _OEM_HPPLN_H

/*
 * SSD PLN state machine code
 */
#define pln_Mode_main_on 			1
#define pln_Mode_pwrsw_press		2
#define pln_Mode_pwrsw_release		3
#define pln_Mode_pwrsw_hold			4
#define pln_Mode_main_off			5
#define pln_Mode_ssd1_on 			6
#define pln_Mode_ssd2_on 			7

#define T_NON_CS_PLN			200
#define T_CS_PLN				800

#if HP_PLN_SUPPORT
	extern void NVMe_SSD_PLN_Mode(UINT8 u8_pln_mode);
	extern void NVME_SSD_PLN_PowerOn(void);
#endif

#endif  /* _OEM_HPPLN_H */
/*-----------------------------------------------------------------------------
 * End of OEM_Ver.H */
