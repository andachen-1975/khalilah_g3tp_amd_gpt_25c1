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

#ifndef OEM_PMIC_AOZ71138_H
#define OEM_PMIC_AOZ71138_H

#define AOZVcore_SMBusCh				SMbusCh1
#define AOZVcore_SMBusAddr				0x62		//8 bits

#define AOZ_Get_Device_ID				0x00
#define AOZ_Get_Project_ID				0x01
#define AOZ_Get_FW_Rev_ID				0x02
#define AOZ_Write_Project_ID			0x03
#define AOZ_Write_FW_Rev_ID				0x04
#define AOZ_Write_Data					0x05
#define AOZ_Check_IC_Ready_for_update	0x06
#define AOZ_Execute_Calculate			0x07
#define AOZ_Check_Write_Success			0x08
#define AOZ_Data_Verify					0x09
/* Reserve */
#define AOZ_Update_Done					0x0F

#define Err_AOZ_No_Table_To_Update  	0xE1
#define Err_AOZ_No_Found_Table_Index	0xE2
#define Err_AOZ_Device_ID_Not_Match		0xE3
#define Err_AOZ_ProjectID_FW_Rev_Match	0xE4
#define Err_AOZ_IC_Locked_out			0xE5
#define Err_AOZ_Requested_update_Fail	0xE6
#define Err_AOZ_Update_Fail				0xE7
#define AOZ_Update_Success				0xE8

#define Err_AOZ_SMBUS_Fail_0			0xB0
#define Err_AOZ_SMBUS_Fail_1			0xB1
#define Err_AOZ_SMBUS_Fail_2			0xB2
#define Err_AOZ_SMBUS_Fail_3			0xB3
#define Err_AOZ_SMBUS_Fail_4			0xB4
#define Err_AOZ_SMBUS_Fail_5			0xB5
#define Err_AOZ_SMBUS_Fail_6			0xB6
#define Err_AOZ_SMBUS_Fail_7			0xB7
#define Err_AOZ_SMBUS_Fail_8			0xB8
#define Err_AOZ_SMBUS_Fail_9			0xB9
#define Err_AOZ_SMBUS_Fail_10			0xBA
#define Err_AOZ_SMBUS_Fail_11			0xBB
#define Err_AOZ_SMBUS_Fail_12			0xBC

typedef struct AOZVcore_updatestruct
{
	UINT8	reg;
	UINT8	val;
} AOZVcore_update;

extern void AOZVcore_Handler(void);
extern void AOZ_Sx_to_S0_init(void);
#endif /* OEM_PMIC_AOZ71138_H */
