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

#define AOSVcore_SMBusCh				SMbusCh1
#define AOSVcore_SMBusAddr				0x62		//8 bits
#define AOSVcore_Fuse_Addr				0x0A		//8 bits

#define AOS_Get_Vendor_ID				0x00
#define AOS_Enter_Access_Mode			0x01
#define AOS_Check_Fused					0x02
#define AOS_Write_Correct_Value			0x03
#define AOS_Check_Trim_Finish			0x04
#define AOS_Write_Recall_Verify			0x05
#define AOS_Exit_Access_Mode			0x06
#define AOS_Get_Product_ID				0x07
#define AOS_Check_MEM_CRC				0x08
#define AOS_Get_Config_ID				0x09
#define AOS_Get_Revision_ID				0x0A
#define AOS_Write_Data					0x0B
#define AOS_Store_Command				0x0C
#define AOS_Restore_Command				0x0D
#define AOS_Check_MEM_CRC_1				0x0E
#define AOS_Data_Verify					0x0F
/* Reserve */
#define AOS_Update_Done					0x10

#define Err_AOS_No_Table_To_Update  	0xE1
#define Err_AOS_No_Found_Table_Index	0xE2
#define Err_AOS_VendorID_Not_Match		0xE3
#define Err_AOS_IC_Fuse_Failure			0xE4
#define Err_AOS_Access_Mode_Error		0xE5
#define Err_AOS_ProductID_Not_Match		0xE6
#define Err_AOS_CRC_Cnt_Over			0xE7
#define Err_AOS_Rewrite_Cnt_Over		0xE8

#define Err_AOS_SMBUS_Fail_0			0xB0
#define Err_AOS_SMBUS_Fail_1			0xB1
#define Err_AOS_SMBUS_Fail_2			0xB2
#define Err_AOS_SMBUS_Fail_3			0xB3
#define Err_AOS_SMBUS_Fail_4			0xB4
#define Err_AOS_SMBUS_Fail_5			0xB5
#define Err_AOS_SMBUS_Fail_6			0xB6
#define Err_AOS_SMBUS_Fail_7			0xB7
#define Err_AOS_SMBUS_Fail_8			0xB8
#define Err_AOS_SMBUS_Fail_9			0xB9
#define Err_AOS_SMBUS_Fail_10			0xBA
#define Err_AOS_SMBUS_Fail_11			0xBB
#define Err_AOS_SMBUS_Fail_12			0xBC

typedef struct AOSVcore_updatestruct
{
	UINT8	reg;
	UINT8	val;
} AOSVcore_update;

extern void AOSVcore_Handler(void);
extern void AOS_Sx_to_S0_init(void);
#endif /* OEM_PMIC_AOS_H */
