/*----------------------------------------------------------------------------
 * Filename: OEM_ITEMCU.H  For Chipset: ITE.IT85XX
 *
 * Author  : Dino
 *
 * Copyright (c) 2009 - , ITE Tech. Inc. All Rights Reserved.
 *
 * You may not present,reproduce,distribute,publish,display,modify,adapt,
 * perform,transmit,broadcast,recite,release,license or otherwise exploit
 * any part of this publication in any form,by any means,without the prior
 * written permission of ITE Tech. Inc.
 *---------------------------------------------------------------------------*/

#ifndef OEM_ITEMCU_H
#define OEM_ITEMCU_H


#define SST					    0xBF
#define Winbond				    0xEF
#define Atmel				    0x9F
#define ST					    0x20
#define Spansion			    0x01
#define MXIC				    0xC2
#define AMIC				    0x37
#define EON					    0x1C
#define ESMT				    0x8C
#define GIGAD					0xC8
#define ITE					    0xFF
#define NONDEVICE			    0xFF


#define Read_Status_Register			0x05
#define Status_Write_en 				BIT1
#define Status_Write_busy				BIT0

#define Write_en 						0x06
#define Write_Disable 					0x04
#define ReadID 							0x9F


typedef struct
{
	BYTE PartID;
	BYTE Erase;
	BYTE EraseSize;
	BYTE Program;
	BYTE FastRead;
	//BYTE PartName[15];
	//unsigned long Partlength;
} sSpi;



#define BASEFW_SPI_BASE_ADDRESSH			0x03
#define BASEFW_SPI_BASE_ADDRESSM			0x00
#define BASEFW_SPI_BASE_ADDRESSL			0x00


//Eflash Addr
#define BASEFW_VER_SPI_BASE_ADDRESSH			0x03
#define BASEFW_VER_SPI_BASE_ADDRESSM			0x00+0x42
#define BASEFW_VER_SPI_BASE_ADDRESSL			0x00

//Eflash Addr // X3B CML.
//#define AMPR0_ADDRESSH			0x41
//#define AMPR0_ADDRESSM			0xFD
//#define AMPR0_ADDRESSL			0x00

//Eflash Addr // X3BB TGL
//#define AMPR0_ADDRESSH			0x59
//#define AMPR0_ADDRESSM			0xFD
//#define AMPR0_ADDRESSL			0x00

//Eflash Addr // X3C TGL   // Due to X3C have PD BIN, shift to new addr, modify at BIOS B.05/ EC: v40.11.00
//#define AMPR0_ADDRESSH			0x5A
//#define AMPR0_ADDRESSM			0xFD
//#define AMPR0_ADDRESSL			0x00

//Eflash Addr // X3C TGL   // Due to X3C have PD BIN, and BIOS RC code change, shift to new addr, modify at BIOS B.10TXX/ EC: v40.12.TD
// for SI ES CPU
//#if (R0_Addr_SEL_ES)
//	#define AMPR0_ADDRESSH			0x81
//	#define AMPR0_ADDRESSM			0xFD
//	#define AMPR0_ADDRESSL			0x00
//#else
// for PV-1 QS CPU
#define AMPR0_ADDRESSH			0x80
#define AMPR0_ADDRESSM			0x15
#define AMPR0_ADDRESSL			0x30
//#endif


/*
	// B.11 and B.12  for SI of ES CPU.
//	BIOSR0_Addr_H = 0x81;
//	BIOSR0_Addr_M = 0xFD;
//	BIOSR0_Addr_L = 0x00;


	// B.11T01 for PV-1 QS CPU and B.12_QS
	BIOSR0_Addr_H = 0x80;
	BIOSR0_Addr_M = 0x15;
	BIOSR0_Addr_L = 0x30;

/* BIOS code B.10
	#define NEW_SMART_AMP_ADDRESS  0xff81f000
	#define NEW_SMART_AMP_SIZE  	0x100
	#define NEW_SMART_AMP_OFFSET     0xd00
*/


#define _ACPI_WMI_CMD_RBYTE          0xC0  		//hOST READ
#define _ACPI_WMI_CMD_WBYTE          0xC1
#define _ACPI_WMI_CMD_RWORD          0xC2  		//hOST READ
#define _ACPI_WMI_CMD_RBLK           0xC3  		//hOST READ
#define _ACPI_WMI_CMD_RPAGE          0xC4  		//hOST READ
#define _ACPI_WMI_CMD_WPAGE          0xC5   	//128 Byte
//#define _ACPI_WMI_CMD_RESERVE        0xC5
//#define _ACPI_WMI_CMD_RESERVE        0xC6
//#define _ACPI_WMI_CMD_RESERVE        0xC7
//#define _ACPI_WMI_CMD_RESERVE        0xC8
//#define _ACPI_WMI_CMD_RESERVE        0xC9
//#define _ACPI_WMI_CMD_RESERVE        0xCA
//#define _ACPI_WMI_CMD_RESERVE        0xCB
//#define _ACPI_WMI_CMD_RESERVE        0xCC
//#define _ACPI_WMI_CMD_RESERVE        0xCD
#define _ACPI_WMI_CMD_RPAGE_RET 	 0xCE  		//hOST READ
#define _ACPI_WMI_CMD_RBLK_RET		 0xCF  		//hOST READ


#define MCU_UPDATE_ALL	0
#define MCU_UPDATE_R0DATA	1

extern void Get_SPI_MCUFwVersion(void);
extern BYTE Flash_Mcu_Process(BYTE mode);
extern BYTE i2ec_readbyte(WORD address, BYTE *data1);
extern void Oem_iTEMCU_CtrlCenter(void);
extern void Oem_iTEMCU_init(void);
extern BYTE Oem_iTEMCU_SyncAll(void);
extern BYTE Oem_iTEMCU_WritePwrStatus(void);
extern BYTE Oem_iTEMCU_WriteAmpVerbStatus(void);
extern BYTE Oem_iTEMCU_acpi_smbus_transfer(BYTE mode);
extern void Oem_iTEMCU_RstInit(void); // (Support_iTEMCU_Update)
extern void iTEMCU_GetRomR0(void);
extern void Oem_iTEMCU_SyncR0(void);
extern BYTE iTEMCU_GetFwVersion(void);
#endif
