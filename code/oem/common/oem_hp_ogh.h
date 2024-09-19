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
#ifndef _OEM_HP_OGH_H
#define _OEM_HP_OGH_H

#define T_OGH_1ST_RUN_TIME					60
#define T_OGH_TIMEOUT						120

#if (HP_GAMING_MODEL)
	extern void HpOghInit(void);
	extern void HpOghStatus(void);
#endif
extern void HpOghClearDplxSetting(void);


#endif  /* _OEM_HPPLN_H */
/*-----------------------------------------------------------------------------
 * End of OEM_Ver.H */
