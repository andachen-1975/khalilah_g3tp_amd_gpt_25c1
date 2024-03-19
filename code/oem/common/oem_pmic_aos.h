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

#ifndef OEM_PMIC_AOS_H
#define OEM_PMIC_AOS_H

#define AOSVcore_SMBusCh	SMbusCh1
#define AOSVcore_SMBusAddr	0x62		//8 bits

enum _AOSVcore_Update_Result_
{
	AOSVcore_No_Table_To_Update = 0x01,	// 0x01
	AOSVcore_No_Found_Table_Info,		// 0x02
	AOSVcore_SMBus_Error,				// 0x03
	AOSVcore_Device_ID_Error,			// 0x04
	AOSVcore_IC_Lock_Out_Error,			// 0x05
	AOSVcore_Cannot_Support_Update,		// 0x06
	AOSVcore_Write_Failed,				// 0x07
	AOSVcore_Move_To_MTP_Failed,		// 0x08
	AOSVcore_Verify_Failed,				// 0x09

	AOSVcore_Update_FW_Success,			// 0x0A
	AOSVcore_FW_Rev_Correct,			// 0x0B
};



typedef struct AOSVcore_updatestruct
{
	BYTE	reg;
	BYTE	val;
} AOSVcore_update;


extern void AOSVcore_Handler(void);
extern void AOS_Sx_to_S0_init(void);



#endif /* OEM_PMIC_AOS_H */
