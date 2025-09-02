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

#ifndef OEM_PMIC_RT3674_H
#define OEM_PMIC_RT3674_H

#include "oem_project.h"

#if (PMIC_FW_UPDATE_RICHTEK)
#if (CONFIG_RICHTEK_RT3674)

#define RT_BYTE							0x01
#define RT_WORD							0x02
//	STEP



typedef enum
{
	RT_Check_PR_Id 		 = 0,		/* 0x00 */
	RT_Check_CRC1_CRC2		,		/* 0x01 */
	RT_Check_FW_Version		,		/* 0x02 */
	RT_Check_NVM_Status		,		/* 0x03 */
	RT_Unlock_NVM			,		/* 0x04 */
	RT_Write_Data			,		/* 0x05 */
	RT_Store_NVM			,		/* 0x06 */
	RT_ReStore_NVM			,		/* 0x07 */
	RT_Check_FW_Version_af	,		/* 0x08 */
	RT_Check_CRC_CRC2_af	,		/* 0x09 */
	RT_Feature			,		/* 0x0A */
	RT_Lock_NVM				,		/* 0x0B */
	RT_Update_Done			,		/* 0x0C */
} _pmic_rt3674_update_step;

typedef struct board_pmic_fw_info_struct
{
	UINT8   BOARD_ID;
	UINT8	signture[20];
} board_pmic_fw_info;

#define RTVcore_SMBusCh					SMbusCh1
#define RTVcore3674_Addr				0x46

#define RT3674_PAGE02					0x02
#define RT3674_PAGE08					0x08
#define RT3674_PAGE0E					0x0E


// 	RT3674 cmd list
#define RT3674_NVM_STATUS_REG			0xEC
#define RT3674_PRODUCT_ID_REG			0xFB
#define RT3674_CONFIG_ID_REG			0xFA
#define RT3674_REVISION_ID_REG			0xE0
#define RT3674_FW_VERSION_LSB_REG		0x41
#define RT3674_FW_VERSION_MSB_REG		0x42
#define RT3674_NVM_CRC1_REG				0xEC
#define RT3674_NVM_PAGE_REG				0xEF
#define RT3674_NVM_CRC2_REG				0x0F
#define RT3674_NVM_Lock_Unlock_REG		0xF1
#define RT3674_NVM_Store_REG			0xED
#define RT3674_NVM_Check_ReStore_REG	0x3C
#define RT3674_NVM_ReStore_Value		0xE0
#define RT3674_NVM_Feature_REG			0xF7
#define RT3674_NVM_Feature_Value		0x40

// RT3674 value list
#define RT3674_PRODUCT_ID				0x74
#define RT3674_CONFIG_ID				0x00
#define RT3674_REVISION_ID				0x01

#define RT3674_FW_VERSION_LSB			0x09
#define RT3674_FW_VERSION_MSB			0x01
#define RT3674_CRC1_VALUE				0xA0
#define RT3674_CRC2_VALUE				0x64

#define RT3674_NVM_Unlock_1				0x24
#define RT3674_NVM_Unlock_2				0x54
#define RT3674_NVM_Unlock_3				0x00

#define RT3674_NVM_Store				0xAA
#define RT3674_NVM_Check_ReStore		0x22
#define RT3674_NVM_ReStore				0x66
#define RT3674_NVM_Lock					0xFF

#define Err_STEP3						0x01
#define Err_STEP4						0x02
#define Err_STEP5						0x03
#define Err_STEP6						0x04
#define Err_STEP7						0x05
#define Err_STEP8						0x06
#define Err_STEP17						0x07
#define Err_STEP18						0x08
#define Err_STEP19						0x09
#define Err_STEP20						0x0A
#define Err_STEP21						0x0B
#define Err_STEP22						0x0C
#define Err_STEP23						0x0D
#define Err_STEP24						0x0E
#define Err_STEP25						0x0F

#define Err_I2C_Fail_1					0x10
#define Err_I2C_Fail_2					0x20
#define Err_I2C_Fail_3					0x30
#define Err_I2C_Fail_4					0x40
#define Err_I2C_Fail_5					0x50
#define Err_I2C_Fail_6					0x60
#define Err_I2C_Fail_7					0x70
#define Err_I2C_Fail_8					0x80
#define Err_I2C_Fail_9					0x90

//=======================================
// 	RT3674
//=======================================
extern UINT8 RT3674_Update_Function(void);
extern UINT8 RT_Set_Page(UINT8 PageNo);
extern UINT8 RT_Write_Reg(UINT8 Cmd, UINT8 ByteCount, UINT8 LowByte, UINT8 HighByte);
extern UINT8 RT_Read_Reg(UINT8 Cmd, UINT8 *Data, UINT8 ByteCount);
extern UINT8 RT_GET_NVM_Status(void);
extern UINT8 RT_GET_MFR_Status(void);
extern UINT8 RT_GET_FW_Version(void);
extern UINT8 RT_GET_CRC1_CRC2(void);
extern UINT8 RT_SET_Unlock_NVM(void);

//========================================
#endif
#endif
#endif /* OEM_PMIC_MPS_CPU_H */
