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

#ifndef OEM_PMIC_MPS_GPU_H
#define OEM_PMIC_MPS_GPU_H

typedef struct MPS_updatestruct
{
	BYTE	Protocol;
	BYTE	cmd;
	WORD	Var;
} MPS_update;
//=======================================
// For MPS issue
//=======================================
//extern void MPS_Update_Function(void);
//extern BYTE MPS_Update_Write(void);
//extern BYTE MPS_Update_Read(void);
//extern void MPS_Manual_Compare(void);
extern void MPS_GPU_Handler(void);
extern void MPS_GPU_Sx_to_S0_init(void);
//========================================

#endif /* OEM_PMIC_MPS_GPU_H */
