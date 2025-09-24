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

#ifndef OEM_PMIC_RT3645_H
#define OEM_PMIC_RT3645_H

#include "oem_project.h"

#if (PMIC_FW_UPDATE_RICHTEK)
#if (CONFIG_RICHTEK_RT3645)

#define RT_BYTE						0x01
#define RT_WORD						0x02
//	STEP



typedef enum
{
	RT_Get_NVM_Status		= 0,	//0x00
	RT_Get_MFR_Status 		,		//0x01
	RT_Get_FW_Version		,		//0x02
	RT_Get_CRC1_CRC2		,		//0x03
	RT_Set_Unlock_NVM		,		//0x04
	RT_Write_Data			,		//0x05
	RT_Store_NVM			,		//0x06
	RT_ReStore_NVM			,		//0x07
	RT_Get_FW_Version_af	,		//0x08
	RT_Get_CRC_CRC2_af	,		//0x09
	RT_Lock_NVM				,		//0x0A
	RT_Update_Done			,		//0x0B
} _pmic_rt3645_update_step;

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

#define RTVcore_SMBusCh				SMbusCh1
#define RTVcore3645_Addr			0x44

#define RT_PAGE08					0x08
#define RT_PAGE0E					0x0E


// 	RT3645 cmd list
#define RT_NVM_STATUS_REG			0xEC
#define RT_PRODUCT_ID_REG			0xFE
#define RT_CONFIG_ID_REG			0xFA
#define RT_REVISION_ID_REG			0xE0
#define RT_FW_VERSION_REG			0x09
#define RT_NVM_CRC1_REG				0x0A
#define RT_NVM_CRC2_REG				0x0F
#define RT_NVM_Lock_Unlock_REG		0xF1
#define RT_NVM_Store_REG			0xED
// RT3645 value list
#ifdef RT3645BE
	#define RT_PRODUCT_ID			0x45
#else
	#define RT_PRODUCT_ID			0xC5
#endif
#define RT_CONFIG_ID				0x00
#define RT_REVISION_ID				0x01

#define RT_FW_VERSION				0x03

#define RT_NVM_Unlock_1				0x24
#define RT_NVM_Unlock_2				0x54
#define RT_NVM_Unlock_3				0x02

#define RT_NVM_Store				0xA6
#define RT_NVM_ReStore				0x66
#define RT_NVM_Lock					0xFF

#define Err_STEP3			0x01
#define Err_STEP4			0x02
#define Err_STEP5			0x03

#define Err_STEP6			0x04
#define Err_STEP7			0x05
#define Err_STEP8			0x06
#define Err_STEP9			0x07
#define Err_STEP10			0x08
#define Err_STEP11			0x09
#define Err_STEP12			0x0A
#define Err_STEP13			0x0B
#define Err_STEP14			0x0C
#define Err_STEP15			0x0D
#define Err_STEP16			0x0E
#define Err_STEP17			0x0F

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
// 	RT3645
//=======================================
extern UINT8 RT3645_Update_Function(void);
extern UINT8 RT_Set_Page(UINT8 PageNo);
extern UINT8 RT_Write_Reg(UINT8 Cmd, UINT8 ByteCount, UINT8 LowByte, UINT8 HighByte);
extern UINT8 RT_Read_Reg(UINT8 Cmd, UINT8 *Data, UINT8 ByteCount);
extern UINT8 RT_Check_NVM_Status(void);
extern UINT8 RT_Check_MFR_Status(void);
extern UINT8 RT_Check_FW_Version(void);
extern UINT8 RT_Check_CRC1_CRC2(void);
extern UINT8 RT_Unlock_NVM(void);

//========================================
#endif
#endif
#endif /* OEM_PMIC_MPS_CPU_H */
