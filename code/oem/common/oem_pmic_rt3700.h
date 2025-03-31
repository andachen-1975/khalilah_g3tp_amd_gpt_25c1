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

#ifndef OEM_PMIC_RT3700_H
#define OEM_PMIC_RT3700_H

#if (PMIC_FW_UPDATE_RICHTEK)
#if (CONFIG_RICHTEK_RT3700)

#define RT_BYTE						0x01
#define RT_WORD						0x02
//	STEP



typedef enum
{
	RT_Get_NVM_Status		= 0,	//0x00
	RT_Get_MFR_Status 		,		//0x01
	RT_Get_Checksum_and_Ver	,		//0x02
	RT_Unlock_NVM			,		//0x03
	RT_Write_Data			,		//0x04
	RT_Store_NVM			,		//0x05
	RT_ReStore_NVM			,		//0x06
	RT_Get_Checksum_and_Ver_af,		//0x07
	RT_Lock_NVM				,		//0x08
	RT_Update_Done			,		//0x09
} _pmic_rt3700_update_step;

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

#define RTVcore_SMBusCh				SMbusCh1
#define RTVcore3700_Addr			0x40

#define RT_PAGE0					0x00
#define RT_PAGE50					0x50


// 	RT3700 cmd list
#define RT_NVM_STATUS_REG			0xED
#define RT_MFR_ID_REG				0x99
#define RT_MFR_MODEL_REG			0x9A
#define RT_MFR_REVISION_REG			0x9B
#define RT_MFR_CONFIG_ID_REG		0x9E
#define RT_FW_VERSION_REG			0xEF
#define RT_NVM_CHECKSUM_REG			0xF0
#define RT_NVM_Lock_Unlock_REG		0xFC
#define RT_Page_REG					0x00
// RT3700 value list
#define RT_MFR_ID					0x5452
#define RT_MFR_MODEL				0x3030
#define RT_MFR_REVISION 			0x0000
#define RT_MFR_CONFIG_ID 			0x00
#define RT_FW_VERSION				0x00
#define RT_NVM_CHECKSUM				0x008B
#define RT_NVM_Unlock				0x2454
#define RT_NVM_Lock					0x1234
#define RT_NVM_Store				0x15
#define RT_NVM_ReStore				0x16

#define Err_STEP3			0x01
#define Err_STEP4n5			0x02
#define Err_STEP6			0x03
#define Err_STEP7			0x04
#define Err_STEP8			0x05
#define Err_STEP9			0x06
#define Err_STEP10			0x07
#define Err_STEP11			0x08
#define Err_STEP12			0x09
#define Err_STEP13			0x0A
#define Err_STEP14			0x0B
#define Err_STEP15			0x0C
#define Err_STEP16			0x0D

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
// 	RT3700
//=======================================
extern UINT8 RT3700_Update_Function(void);
extern UINT8 RT_Set_Page(UINT8 PageNo);
extern UINT8 RT_Write_Reg(UINT8 Cmd, UINT8 ByteCount, UINT8 LowByte, UINT8 HighByte);
extern UINT8 RT_Read_Reg(UINT8 Cmd, UINT16 *Data, UINT8 ByteCount);
extern UINT8 RT_Check_NVM_Status(void);
extern UINT8 RT_Check_MFR_Status(void);
extern UINT8 RT_Check_Checksum_and_Ver(void);
//========================================
#endif
#endif
#endif /* OEM_PMIC_MPS_CPU_H */
