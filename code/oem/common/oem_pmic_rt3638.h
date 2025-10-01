/*-----------------------------------------------------------------------------
 * TITLE: oem_pmic_update.h
 *
 * RT3700 v0.0.0.1
 *
 * Copyright (c) 1983-2019, Quanta Computer Corporation. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Insyde Software Corporation.
 *---------------------------------------------------------------------------*/

#ifndef OEM_PMIC_RT3638_H
#define OEM_PMIC_RT3638_H

#include "oem_project.h"

#if (PMIC_FW_UPDATE_RICHTEK)
#if (CONFIG_RICHTEK_RT3638)

#define RT_BYTE						0x01
#define RT_WORD						0x02
//	STEP



typedef enum
{
	RT_Set_Unlock_I2C 	 = 0,
	RT_Get_NVM_Status		,		//0x01
	RT_Set_Unlock_NVM		,		//0x02
	RT_Set_Function_Page	,		//0x03
	RT_Check_Ver_PID_CRC	,		//0x04
	RT_Write_Data			,		//0x05
	RT_Set_On_Status		,		//0x06
	RT_Store_NVM			,		//0x07
	RT_ReLoad_NVM			,		//0x08
	RT_Check_Ver_CRC_After	,		//0x09
	RT_Lock_NVM				,		//0x0A
	RT_Update_Done			,		//0x0B

} _pmic_rt3638_update_step;

//#define RT_Get_NVM_Status			0x00
//#define RT_Get_MFR_Status 			0x01
//#define RT_Get_Checksum_and_Ver		0x02
//#define RT_Unlock_NVM				0x03
//#define RT_Write_Data				0x04
//#define RT_Store_NVM				0x05
//#define RT_ReStore_NVM				0x06
//#define RT_Get_Checksum_and_Ver_af	0x07
//#define RT_Lock_NVM					0x08
//#define RT_Update_Done				0x09

typedef struct board_pmic_fw_info_struct
{
	UINT8   BOARD_ID;
	UINT8	signture[20];
} board_pmic_fw_info;

#define RTVcore_SMBusCh			SMbusCh1
#define RTVcore3638_Addr		0x40

#define RT_PAGE82				0x82

// 	RT3638 cmd list
#define RT_I2C_CONTROL_REG		0xFC
#define RT_NVM_STATUS_REG		0xEC
#define RT_NVM_Lock_Unlock_REG	0xF1
#define RT_NVM_CRC_REG			0x7F
#define RT_FW_VERSION1_REG		0x70
#define RT_FW_VERSION2_REG		0x71
#define RT_PRODUCT_ID_REG		0x74
#define RT_ON_STATUS_REG		0x66
#define RT_NVM_Store_REG		0xED
#define RT_BACK_SVID_REG		0xEF

// RT3638 value list
#define RT_I2C_UNLOCK			0x01
#define RT_I2C_LOCK				0x00
#define RT_NVM_Unlock_1			0x24
#define RT_NVM_Unlock_2			0x54
#define RT_NVM_Unlock_3			0x00

#define RT_PRODUCT_ID			0x38

#define RT_ON_STATUS			0x80
#define RT_BACK_SVID			0x80
#define RT_NVM_Store			0xAA
#define RT_NVM_ReStore			0x66
#define RT_NVM_Lock				0xFF


#define Err_STEP4				0x01
#define Err_STEP6				0x02
#define Err_STEP7				0x03
#define Err_STEP8				0x04
#define Err_STEP9				0x05
#define Err_STEP10				0x06
#define Err_STEP11				0x07
#define Err_STEP12				0x08
#define Err_STEP14				0x09
#define Err_STEP15				0x0A
#define Err_STEP18				0x0B
#define Err_STEP19				0x0C

#define Err_I2C_Fail_1			0x10
#define Err_I2C_Fail_2			0x20
#define Err_I2C_Fail_3			0x30
#define Err_I2C_Fail_4			0x40
#define Err_I2C_Fail_5			0x50
#define Err_I2C_Fail_6			0x60
#define Err_I2C_Fail_7			0x70
#define Err_I2C_Fail_8			0x80
#define Err_I2C_Fail_9			0x90

//=======================================
// 	RT3638
//=======================================
extern UINT8 RT3638_Update_Function(void);
extern UINT8 RT_Set_Page(UINT8 PageNo);
extern UINT8 RT_Write_Reg(UINT8 Cmd, UINT8 ByteCount, UINT8 LowByte, UINT8 HighByte);
extern UINT8 RT_Read_Reg(UINT8 Cmd, UINT8 *Data, UINT8 ByteCount);
extern UINT8 RT_Check_NVM_Status(void);
extern UINT8 RT_Check_Product_ID(void);
extern UINT8 RT_Check_FW_Version(void);
extern UINT8 RT_Check_CRC(void);
extern UINT8 RT_Unlock_NVM(void);

//========================================
#endif
#endif
#endif /* OEM_PMIC_MPS_CPU_H */
