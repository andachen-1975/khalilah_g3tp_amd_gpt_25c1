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

#ifndef OEM_PMIC_MPS_CPU_H
#define OEM_PMIC_MPS_CPU_H

typedef struct MP2900_updatestruct
{
	UINT8	Reg;
	UINT8	ByteCount;
	UINT8	L_Byte;
	UINT8	H_Byte;
} MP2900_update;

#define MPS_Get_IC_ID				0x00
#define MPS_Check_Device_ID 		0x01
#define MPS_Check_CRC_Fault			0x02
#define MPS_Check_Others_ID			0x03
#define MPS_PW_Unlock				0x04
#define MPS_Write_Data				0x05
#define MP2900_Check_CRC_Fault_1	0x06
#define MPS_Check_Checksum			0x07
#define MPS_PW_Lock					0x08
#define MPS_Clear_Fault				0x09
#define MPS_Update_Done				0x0A


#define MP2900_Addr					0x40

#define MPS_VR_SMBusCh				Charger_SMBusCh

#define MPS_PAGE0					0x00
#define MPS_PAGE1					0x01
#define MPS_PAGE2					0x02

#define MPS_CLEAR_FAULTS			0x03
#define MPS_STORE_USER_ALL			0x15
#define MPS_RESTORE_USER_ALL		0x16

#ifdef PMIC_MPS_2825
	#define MPS_MFR_SYS_PW				0x82
	#define MPS_MFR_INPUT_PW			0xD0
	#define MPS_CHECK_SUM_USER			0xAE
	#define MPS_STATUS_CML				0xBE
#else
	#define MPS_MFR_SYS_PW				0x50
	#define MPS_MFR_INPUT_PW			0x51
	#define MPS_CHECK_SUM_USER			0x77
	#define MPS_STATUS_CML				0x7E
#endif

#ifdef PMIC_MPS_2825
	#define MPS_VENDOR_ID				0x78
	#define MPS_CONFIG_ID				0x85	/* PAGE 0 */
	#define MPS_VERSION_ID				0x85	/* PAGE 1 */
#else
	#define MPS_VENDOR_ID				0x92
	#define MPS_CONFIG_ID				0x93
	#define MPS_VERSION_ID				0x94
#endif

#define MPS_BYTE					0x01
#define MPS_WORD					0x02

#ifdef PMIC_MPS_2825
	#define MPS_DEFAULT_PW				0x5AA5
#else
	#define MPS_DEFAULT_PW				0x00A5
#endif

#define Err_No_Found_Table_Index	0x01
#define Err_DeviceID_Not_Match		0x02
#define Err_Write_Fail				0x03
#define Err_Check_CRC_Fail			0x04
#define Err_Checksum_Fail			0x05
#define Err_PW_Lock_Fail			0x06

#define Err_SMBUS_Fail_0			0xB0
#define Err_SMBUS_Fail_2			0xB2
#define Err_SMBUS_Fail_4			0xB4
#define Err_SMBUS_Fail_6			0xB6
#define Err_SMBUS_Fail_7			0xB7
#define Err_SMBUS_Fail_8			0xB8
#define Err_SMBUS_Fail_9			0xB9

//=======================================
// For MPS issue
//=======================================
extern void MPS_CPU_Update_Function(void);
extern UINT8 MPS_CPU_Update_Write(void);
extern UINT8 MPS_CPU_Update_Read(void);
extern void MPS_Manual_Compare(void);
extern void MPS_CPU_Handler(void);
extern void MPS_CPU_Sx_to_S0_init(void);
//========================================

#endif /* OEM_PMIC_MPS_CPU_H */
