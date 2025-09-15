/*
 * Copyright (c) Quanta Computer Inc. All rights reserved.
 * This file contains definitions for the Richtek RT3676 PMIC IC.
 * The information and code herein are proprietary to Quanta Computer Inc.
 * Unauthorized copying or distribution of this file, via any medium, is strictly prohibited.
 * For use only in Quanta RDC projects involving Richtek Power PMIC IC 3676.
 */

#ifndef OEM_PMIC_RT3676_H
#define OEM_PMIC_RT3676_H

#include "oem_project.h"

#if (PMIC_FW_UPDATE_RICHTEK)
#if (CONFIG_RICHTEK_RT3676)

#define RT_BYTE							0x01
#define RT_WORD							0x02
//	STEP



typedef enum
{
	RT_Check_NVM_Status_Id = 0,		/* 0x00 */
	RT_Check_MFR_Id			,		/* 0x01 */
	RT_Check_PR_Id			,		/* 0x02 */
	RT_Check_CRC1_CRC2		,		/* 0x03 */
	RT_Check_FW_Version		,		/* 0x04 */
	RT_Check_NVM_Status		,		/* 0x05 */
	RT_Unlock_NVM			,		/* 0x06 */
	RT_Write_Data			,		/* 0x07 */
	RT_Store_NVM			,		/* 0x08 */
	RT_ReStore_NVM			,		/* 0x09 */
	RT_Check_FW_Version_af	,		/* 0x0A */
	RT_Check_CRC_CRC2_af	,		/* 0x0B */
	RT_Lock_NVM				,		/* 0x0C */
	RT_Update_Done			,		/* 0x0D */
	RT_Update_Finish		,		/* 0x0E */
} _pmic_rt3676_update_step;

typedef struct board_pmic_fw_info_struct
{
	UINT8   BOARD_ID;
	UINT8	signture[20];
} board_pmic_fw_info;

#define RTVcore_SMBusCh					SMbusCh1
#define RTVcore3676_Addr				0x40

#define RT3676_PAGE0					0x00
#define RT3676_PAGE1					0x01
#define RT3676_PAGE2					0x02
#define RT3676_PAGE50					0x50


// 	RT3676 cmd list
#define RT3676_NVM_STATUS_REG			0xED
#define RT3676_MFR_ID_REG				0x99
#define RT3676_MFR_MODEL_REG			0x9A
#define RT3676_MFR_REVISION_REG			0x9B
#define RT3676_MFR_CONFIG_ID_REG		0x9E
#define RT3676_MFR_PROJ_CODE_REG		0x9F
#define RT3676_FW_VERSION_REG			0xEF
#define RT3676_NVM_CRC_REG				0xF0
#define RT3676_NVM_PAGE_REG				0x00
#define RT3676_NVM_CRC2_REG				0x0F
#define RT3676_NVM_Lock_Unlock_REG		0xFC
#define RT3676_NVM_Store_REG			0xED
#define RT3676_NVM_Check_ReStore_REG	0x3C
#define RT3676_NVM_Offset_REG			0xCF

/* PAGE 2 */
#define RT3676_VOUT_CMD					0x21
#define RT3676_EN_VFIX_CMD				0xCF

// RT3676 value list
#define RT3676_MFR_ID					0x5452
#define RT3676_MFR_MODEL				0x4541
#define RT3676_MFR_REVISION				0x3230
#define RT3676_MFR_CONFIG_ID			0x00
#define RT3676_MFR_PROJ_CODE			0x0000


#define RT3676_NVM_Unlock_MSB			0x24
#define RT3676_NVM_Unlock_LSB			0x54


#define RT3676_NVM_Store				0x15
#define RT3676_NVM_ReStore				0x16
#define RT3676_NVM_ReStore_Value		0xE0

#define Err_STEP3						0x01
#define Err_STEP4						0x02
#define Err_STEP5						0x03

#define Err_STEP6						0x04
#define Err_STEP7						0x05
#define Err_STEP8						0x06
#define Err_STEP9						0x07
#define Err_STEP10						0x08
#define Err_STEP11						0x09
#define Err_STEP12						0x0A
#define Err_STEP13						0x0B
#define Err_STEP14						0x0C
#define Err_STEP15						0x0D
#define Err_STEP16						0x0E
#define Err_STEP17						0x0F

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
extern UINT8 RT3676_Update_Function(void);
extern UINT8 RT_Set_Page(UINT8 PageNo);
extern UINT8 RT_GET_NVM_Status(void);
extern UINT8 RT_GET_MFR_Status(void);
extern UINT8 RT_GET_FW_Version(void);
extern UINT8 RT_GET_CRC1_CRC2(void);
extern UINT8 RT_SET_Unlock_NVM(void);
extern UINT8 RT_Write_Reg(UINT8 Cmd, UINT8 ByteCount, UINT8 LowByte, UINT8 HighByte);

//========================================
#endif
#endif
#endif /* OEM_PMIC_MPS_CPU_H */
