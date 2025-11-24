/*-----------------------------------------------------------------------------
 * TITLE: oem_pmic_update.h
 *
 * MP2888A v0.0.0.1
 *
 * Copyright (c) 1983-2019, Quanta Computer Corporation. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Insyde Software Corporation.
 *---------------------------------------------------------------------------*/

#ifndef OEM_PMIC_HAL_H
#define OEM_PMIC_HAL_H

enum pmic_enum
{
	pmic_mps_cpu = 1,
	pmic_mps_gpu,
	pmic_upi,
	pmic_aos,
	pmic_ricktek,
	pmic_aoz,
	pmic_unknow,

};

extern void pmic_handler(void);
extern void pmic_Init_to_s0(void);
extern void pmic_Init_to_sX(void);
extern void pmic_device_check(void);
extern void pmic_fw_update_check(void);

#endif /* OEM_PMIC_HAL_H */
