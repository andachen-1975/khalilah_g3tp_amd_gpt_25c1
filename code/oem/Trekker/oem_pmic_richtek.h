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

#ifndef OEM_PMIC_RICHTEK_H
#define OEM_PMIC_RICHTEK_H



#define RTVcore_SMBusCh				SMbusCh1
#define RTVcore3634_03_SMBusAddr	0x40
#define RTVcore3634_05_SMBusAddr	0x40 //0x42


#define RTVCore_ReTryTimes	3

#define RTVCore_WR		0x00
#define RTVCore_RD		0x10
// RTVcore HP3634CE register
#define RTVCore_ProductID_REG		0x98
#define RTVCore_RevisionID_REG		0x95
#define RTVCore_I2CFWVersion_REG	0x96	//0x01: 45W Performance
//0x02: 45W Baseline, 28W Performance
//0x03: 28W Baseline, 15W Performance
//0x04: 15W Baseline
//0x05: 9W Performance, 9W Baseline

#define RTVCore_NVM_PROGRAM_STATUS	0xEC
//--------------------------------------
#define RTVCore_CRC_GP0_GP1			BIT0
#define RTVCore_CRC_GROUP_1			BIT1
#define RTVCore_CRC_GROUP_2			BIT2
#define RTVCore_STORE_BUSY			BIT3
#define RTVCore_RESTORE_BUSY		BIT4
#define RTVCore_STORE_ALLOW			BIT5
#define RTVCore_STORE_FLAG			BIT6
#define RTVCore_RESTORE_FLAG		BIT7

#define RTVCore_STORE_RESTORE_CFG	0xED
//--------------------------------------
#define RTVCore_STORE_to_NVM		0xAA
#define RTVCore_STORE_to_NVM2		0x55
#define RTVCore_STORE_to_NVM3		0x66

#define RTVCore_PAGE_CMD			0xEF
//--------------------------------------
#define RTVCore_PAGE_82				0x82
#define RTVCore_PAGE_80				0x80


#define RTVCore_Check_Reload		0x7D
//--------------------------------------
#define RTVCore_Reload_Data			0xFF

#define RTVCore_Unlock_CMD0			0xFC
#define RTVCore_Unlock_SRT0			0x01
#define RTVCore_Lock_STR0			0x00

#define RTVCore_Unlock_CMD			0xF1
//--------------------------------------
#define RTVCore_Unlock_SRT1			0x24
#define RTVCore_Unlock_SRT2			0x54
#define RTVCore_Unlock_SRT3			0x02
#define RTVCore_Lock_SRT0			0x00
#define RTVCore_Lock_SRT1			0xFF


// Page registers
#define RTVCore_P82_VERSION_PROJECT	0x70 // page 0x82
#define RTVCore_P82_VERSION_TABLE	0x71
#define RTVCore_P82_CRC8			0x7E

//#define RTVCore_CRC8_CJ_Value		0xF8
//#define RTVCore_CRC8_CE_Value		0x6A

typedef struct RTVcore_updatestruct
{
	UINT8	cmd;
	UINT8	Var;
} RTVCore_update;
//=======================================
// For MPS issue
//=======================================
extern void RTVCore_Handler(void);
//========================================





#endif /* OEM_PMIC_RICHTEK_H */
