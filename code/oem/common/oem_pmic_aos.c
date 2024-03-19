/*
 * TITLE: OEM_PMIC_UPDATE.C - charger ic control routine
 *
 * Copyright (c) 2023- , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

/* Include all header file */
#include "..\include.h"
#include "oem_include.h"
#if (PMIC_FW_UPDATE_AOS)

#define GPU_FW_EC_ON()
#define GPU_FW_EC_OFF()


BYTE AOSVcore_Device_ID_TBL;			// (OEMRAM11+0xA0);
BYTE AOSVcore_Project_ID_TBL;			// (OEMRAM11+0xA1);
BYTE AOSVcore_FW_Ver_ID_TBL;			// (OEMRAM11+0xA2);
BYTE AOSVcore_Device_ID_CHIP;			// (OEMRAM11+0xA3);
BYTE AOSVcore_Project_ID_CHIP;			// (OEMRAM11+0xA4);
BYTE AOSVcore_FW_Ver_ID_CHIP;			// (OEMRAM11+0xA5);
BYTE AOSVcore_Device_ID_ReadBack;		// (OEMRAM11+0xA6);
BYTE AOSVcore_Project_ID_ReadBack;		// (OEMRAM11+0xA7);
BYTE AOSVcore_FW_Ver_ID_ReadBack;		// (OEMRAM11+0xA8);

BYTE AOSVcore_Update_Status;			// (OEMRAM11+0xB0);
#define AOSVcore_Update_Success		BIT0
#define AOSVcore_Update_Already		BIT1
#define AOSVcore_Update_Fail		BIT2

#define AOSVcore_Update_Done		BIT6
#define AOSVcore_Update_Force		BIT7

BYTE AOSVcore_Update_Result;			// (OEMRAM11+0xB1);
BYTE AOSVcore_Table_Index;				// (OEMRAM11+0xB2);
BYTE aoz_debug0;						// (OEMRAM11+0xB3);



const AOSVcore_update AOZ71137_Default_Table[] =
{
	//		reg    	Data
	{		0x20,		0x30},
	{		0x21,		0x31},
	{		0x22,		0x32},
	{		0x23,		0xD0},
	{		0x24,		0xD2},
	{		0x25,		0xB0},
	{		0x26,		0x30},
	{		0x27,		0x03},
	{		0x28,		0x7F},
	{		0x29,		0x78},
	{		0x2A,		0x00},
	{		0x2B,		0x00},
	{		0x2C,		0x00},
	{		0x30,		0x31},
	{		0x31,		0x00},
	{		0x32,		0x23},
	{		0x33,		0xFF},
	{		0x34,		0xF9},
	{		0x35,		0xF4},
	{		0x36,		0x6B},
	{		0x37,		0x8C},
	{		0x38,		0x00},
	{		0x39,		0xA6},
	{		0x3A,		0x66},
	{		0x3B,		0x4A},
	{		0x3C,		0x97},
	{		0x3D,		0xD2},
	{		0x3E,		0x04},
	{		0x3F,		0x32},
	{		0x40,		0x9C},
	{		0x41,		0x52},
	{		0x42,		0x14},
	{		0x43,		0x17},
	{		0x44,		0xEC},
	{		0x45,		0x00},
	{		0x46,		0x36},
	{		0x47,		0x86},
	{		0x48,		0x08},
	{		0x49,		0xFF},
	{		0x4A,		0x1A},
	{		0x4B,		0xA1},
	{		0x4C,		0x20},
	{		0x4D,		0x01},
	{		0x4E,		0xB8},
	{		0x4F,		0xE0},
	{		0x50,		0x1F},
	{		0x51,		0x00},
	{		0x52,		0x55},
	{		0x53,		0xFF},
	{		0x54,		0xF9},
	{		0x55,		0xF6},
	{		0x56,		0x60},
	{		0x57,		0xC4},
	{		0x58,		0x00},
	{		0x59,		0xC4},
	{		0x5A,		0xA2},
	{		0x5B,		0x5A},
	{		0x5C,		0xB6},
	{		0x5D,		0x6C},
	{		0x5E,		0xAC},
	{		0x5F,		0x31},
	{		0x60,		0x2A},
	{		0x61,		0x93},
	{		0x62,		0x00},
	{		0x63,		0x48},
	{		0x64,		0xF3},
	{		0x65,		0xDA},
	{		0x66,		0xA4},
	{		0x67,		0xEE},
	{		0x68,		0xAA},
	{		0x69,		0xC0},
	{		0x6A,		0x08},
	{		0x6B,		0x01},
	{		0x6C,		0x00},
	{		0x6D,		0x01},
	{		0x6E,		0xB8},
	{		0x6F,		0xE0},
	{		0x70,		0x13},
	{		0x71,		0x00},
	{		0x72,		0x6E},
	{		0x73,		0xFF},
	{		0x74,		0xF9},
	{		0x75,		0xF4},
	{		0x76,		0x20},
	{		0x77,		0x55},
	{		0x78,		0x00},
	{		0x79,		0x97},
	{		0x7A,		0x78},
	{		0x7B,		0x48},
	{		0x7C,		0x9E},
	{		0x7D,		0x6E},
	{		0x7E,		0x5C},
	{		0x7F,		0x60},
	{		0x80,		0x2C},
	{		0x81,		0x93},
	{		0x82,		0x00},
	{		0x83,		0x42},
	{		0x84,		0xF3},
	{		0x85,		0xB7},
	{		0x86,		0xF4},
	{		0x87,		0xB6},
	{		0x88,		0x0A},
	{		0x89,		0xE0},
	{		0x8A,		0x09},
	{		0x8B,		0x61},
	{		0x8C,		0x00},
	{		0x8D,		0x20},
	{		0x8E,		0xB8},
	{		0x8F,		0xE0},
	{		0x90,		0xE5},
	{		0x91,		0x0A},
	{		0x92,		0x00},
	{		0x93,		0xF0},
	{		0x94,		0x00},
	{		0x95,		0x65},
	{		0x96,		0x06},
	{		0x97,		0x30},

	//{		0x25,		0xB0},
	{		0xE1,		0x01},
};


const BYTE  *AOSVcore_All_Table[] =
{
	AOZ71137_Default_Table,				// 0
	AOZ71137_Default_Table,			// 1
};
const BYTE  *AOSVcore_All_Table_Size[] =
{
	sizeof(AOZ71137_Default_Table)/sizeof(AOSVcore_update),				// 0
	sizeof(AOZ71137_Default_Table)/sizeof(AOSVcore_update),			// 1
};

void AOSVcore_Power_On(void)
{
	//S5_ON();
	GPU_FW_EC_ON();
	//DelayXms(200);
	DelayXms(5);
}

void AOSVcore_Power_Off(void)
{
	//S5_OFF();
	GPU_FW_EC_OFF();
}


/*
return 1 : get table index success
return 0 : get table index fail , not support
*/
BYTE Get_AOSVcore_Table_Index(void)
{
	AOSVcore_Table_Index = 0;

	if (aoz_debug0)
	{
		AOSVcore_Table_Index = aoz_debug0;
	}

	return 1;
	//	return 0;
}

BYTE Get_AOSVcore_Table_Info(XBYTE *buf)
{
	BYTE i = 0;
	BYTE count = 0;
	BYTE Table_Size;
	AOSVcore_update *Update_Table;
	Update_Table = AOSVcore_All_Table[AOSVcore_Table_Index];
	Table_Size = AOSVcore_All_Table_Size[AOSVcore_Table_Index];

	// Device_ID_TBL  = buf[0];		/*0xE1*/
	// Project_ID_TBL = buf[1];		/*0x71*/
	// FW_Rev_ID_TBL  = buf[2];		/*0x51*/
	for (i = 0 ; i < Table_Size ; i++)
	{
		if (Update_Table[i].reg == 0xE1)
		{
			buf[0] = Update_Table[i].val;
			count++;
		}
		else if (Update_Table[i].reg == 0x71)
		{
			buf[1] = Update_Table[i].val;
			count++;
		}
		else if (Update_Table[i].reg == 0x51)
		{
			buf[2] = Update_Table[i].val;
			count++;
		}
	}

	if (count == 3)
	{
		return 1;
	}

	return 0;
}


BYTE AOSVcore_Write(void)
{
	BYTE i = 0;
	BYTE reg = 0;
	BYTE buf = 0;
	BYTE Table_Size;
	AOSVcore_update *Update_Table;
	Update_Table = AOSVcore_All_Table[AOSVcore_Table_Index];
	Table_Size = AOSVcore_All_Table_Size[AOSVcore_Table_Index];

	for (i = 0 ; i < Table_Size ; i++)
	{
		reg = Update_Table[i].reg;
		buf = Update_Table[i].val;

		if (Update_Table[i].reg == 0xE1)
		{
			continue;
		}

		if (!bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_SMBusAddr, reg, &buf, 0))
		{
			return 0;
		}
	}

	return 1;
}

BYTE AOSVcore_Read_Verify(void)
{
	BYTE i = 0;
	BYTE reg = 0;
	BYTE buf[2];
	BYTE Table_Size;
	AOSVcore_update *Update_Table;
	Update_Table = AOSVcore_All_Table[AOSVcore_Table_Index];
	Table_Size = AOSVcore_All_Table_Size[AOSVcore_Table_Index];

	for (i = 0 ; i < Table_Size ; i++)
	{
		reg = Update_Table[i].reg;
		buf[0] = Update_Table[i].val;
		buf[1] = 0xff;

		if (!bRWSMBus(AOSVcore_SMBusCh, SMbusRB, AOSVcore_SMBusAddr, reg, &buf[1], 0))
		{
			return 0;
		}
		else
		{
			if (reg == 0xE1)
			{
				AOSVcore_Device_ID_ReadBack = buf[1];
			}
			else if (reg == 0x71)
			{
				AOSVcore_Project_ID_ReadBack = buf[1];
			}
			else if (reg == 0x51)
			{
				AOSVcore_FW_Ver_ID_ReadBack = buf[1];
			}
		}

		if (buf[0] != buf[1])
		{
			return 0;
		}
	}

	return 1;
}



BYTE AOSVcore_Update_Process(void)
{
	BYTE Device_ID_TBL = 0;
	BYTE Project_ID_TBL = 0;
	BYTE FW_Rev_ID_TBL = 0;
	BYTE Device_ID_CHIP = 0xFF;
	BYTE Project_ID_CHIP = 0xFF;
	BYTE FW_Rev_ID_CHIP = 0xFF;
	BYTE buf[3] ;
	BYTE retry = 0x00;
	BYTE ret = 0x00;

	do
	{
		//#if (ECRealTimeExternalWDT)
		//		ResetExternalWDT();
		//#endif
		if (!Get_AOSVcore_Table_Index())
		{
			ret = AOSVcore_No_Table_To_Update;
			break;
		}

		if (!Get_AOSVcore_Table_Info(&buf[0]))
		{
			ret = AOSVcore_No_Found_Table_Info;
			break;
		}

		Device_ID_TBL = buf[0];		/*0xE1*/
		Project_ID_TBL = buf[1];	/*0x71*/
		FW_Rev_ID_TBL = buf[2];		/*0x51*/
		AOSVcore_Device_ID_TBL = Device_ID_TBL;
		AOSVcore_Project_ID_TBL = Project_ID_TBL;
		AOSVcore_FW_Ver_ID_TBL = FW_Rev_ID_TBL;
		/*****************************************************************************************
		Power up to VCC=5V with EN=0V and EN_SMB tied to VCC or driven by GPIO to high
		*****************************************************************************************/
		AOSVcore_Power_On();
		/*****************************************************************************************
		Wait for 1ms
		*****************************************************************************************/
		Delay1MS(2);
		/*****************************************************************************************
		Read Device_ID: Read slave addr 0x31, register 0xE1
		Device ID not match	=> abort
		SMBus fail			=> abort
		*****************************************************************************************/
		bRWSMBus(AOSVcore_SMBusCh, SMbusRB, AOSVcore_SMBusAddr, 0xE1, &Device_ID_CHIP, 0);
		AOSVcore_Device_ID_CHIP = (Device_ID_CHIP & 0x07);

		if (Device_ID_CHIP == 0xFF)
		{
			ret = AOSVcore_SMBus_Error;
			break;
		}

		if (Device_ID_CHIP != Device_ID_TBL)
		{
			ret = AOSVcore_Device_ID_Error;
			break;
		}

		/*****************************************************************************************
		1) Read Project_ID: Read: slave addr 0x31, register 0x71
		2) Read FW_Rev_ID: Read slave addr 0x31, register 0x51
		*****************************************************************************************/
		bRWSMBus(AOSVcore_SMBusCh, SMbusRB, AOSVcore_SMBusAddr, 0x71, &Project_ID_CHIP, 0);
		bRWSMBus(AOSVcore_SMBusCh, SMbusRB, AOSVcore_SMBusAddr, 0x51, &FW_Rev_ID_CHIP, 0);
		AOSVcore_Project_ID_CHIP = Project_ID_CHIP;
		AOSVcore_FW_Ver_ID_CHIP = FW_Rev_ID_CHIP;

		/*****************************************************************************************
		Both Project_ID and FW_Rev_ID correct?  yes => abort	no => continue
		*****************************************************************************************/
		if ((Project_ID_CHIP == Project_ID_TBL)
				&& (FW_Rev_ID_CHIP == FW_Rev_ID_TBL)
				&& IS_MASK_CLEAR(AOSVcore_Update_Status, AOSVcore_Update_Force)
		   )
		{
			ret = AOSVcore_FW_Rev_Correct;
			break;
		}

		CLEAR_MASK(AOSVcore_Update_Status, AOSVcore_Update_Force);

		/*****************************************************************************************
		Write Correct Project_ID
		Write to: slave addr 0x31, register 0x71
		*****************************************************************************************/
		if (Project_ID_CHIP != Project_ID_TBL)
		{
			Project_ID_CHIP = Project_ID_TBL;
			bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_SMBusAddr, 0x71, &Project_ID_CHIP, 0);
		}

		/*****************************************************************************************
		Write Correct FW_Rev_ID
		Write to: slave addr 0x31, register 0x51
		*****************************************************************************************/
		FW_Rev_ID_CHIP = FW_Rev_ID_TBL;
		bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_SMBusAddr, 0x51, &FW_Rev_ID_CHIP, 0);

		/*****************************************************************************************
		Write intended configuration parameters to all other configuration registers
		(slave addr 0x31, registers 0x20-2C, 0x30-50, 0x52-70, 0x72-97)
		*****************************************************************************************/
		if (!AOSVcore_Write())
		{
			ret = AOSVcore_Write_Failed;
			break;
		}

		/*****************************************************************************************
		IC ready for update? (Check 0xF0<6>=1)
		*****************************************************************************************/
		retry = 0;

		do
		{
			buf[0] = 0;
			Delay1MS(2);
			bRWSMBus(AOSVcore_SMBusCh, SMbusRB, AOSVcore_SMBusAddr, 0xF0, &buf[0], 0);
			retry++;
		}
		while ((!(buf[0]&BIT6)) && (retry<10));

		if (!(buf[0]&BIT6))
		{
			ret = AOSVcore_IC_Lock_Out_Error;
			break;
		}

		/*****************************************************************************************
		Execute sequence to calculate capacity needed
		*****************************************************************************************/
		buf[0] = 0x47;
		bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_SMBusAddr, 0xF2, &buf[0], 0);
		buf[0] = 0x74;
		bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_SMBusAddr, 0xF2, &buf[0], 0);
		buf[0] = 0x3E;
		bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_SMBusAddr, 0xF0, &buf[0], 0);
		/*****************************************************************************************
		Wait Tcal for calculation to complete
		*****************************************************************************************/
		Delay1MS(5);
		/*****************************************************************************************
		1) Read: slave addr 0x31, register 0xF1, data7 (available capacity)
		2) Read: slave addr 0x31, register 0xF2, data8 (capacity needed for update)
		*****************************************************************************************/
		bRWSMBus(AOSVcore_SMBusCh, SMbusRB, AOSVcore_SMBusAddr, 0xF1, &buf[0], 0);
		bRWSMBus(AOSVcore_SMBusCh, SMbusRB, AOSVcore_SMBusAddr, 0xF2, &buf[1], 0);

		/*****************************************************************************************
		Is data7 > data8? No =>	Requested update cannot be achieved on this part
		*****************************************************************************************/
		if (!(buf[0]>buf[1]))
		{
			ret = AOSVcore_Cannot_Support_Update;
			break;
		}

		/*****************************************************************************************
		Execute write sequence
		*****************************************************************************************/
		buf[0] = 0x47;
		bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_SMBusAddr, 0xF2, &buf[0], 0);
		buf[0] = 0x74;
		bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_SMBusAddr, 0xF2, &buf[0], 0);
		buf[0] = 0x3D;
		bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_SMBusAddr, 0xF0, &buf[0], 0);
		/*****************************************************************************************
		Wait Twrite for write to complete
		*****************************************************************************************/
		Delay1MS(150);
		/*****************************************************************************************
		Check write success (Check 0xF0<7>=1)
		*****************************************************************************************/
		retry = 0;

		do
		{
			buf[0] = 0;
			Delay1MS(2);
			bRWSMBus(AOSVcore_SMBusCh, SMbusRB, AOSVcore_SMBusAddr, 0xF0, &buf[0], 0);
			retry ++;
		}
		while ((!(buf[0]&BIT7)) && (retry<10));

		if (!(buf[0]&BIT7))
		{
			ret = AOSVcore_Move_To_MTP_Failed;
			break;
		}

		/*****************************************************************************************
		Execute Read-back of all programmed data to volatile memory:
		Write : slave addr 0x31, register 0xF0, data 0x3B
		*****************************************************************************************/
		buf[0] = 0x3B;
		bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_SMBusAddr, 0xF0, &buf[0], 0);
		/*****************************************************************************************
		Wait for 1ms
		*****************************************************************************************/
		Delay1MS(5);

		/*****************************************************************************************
		EC reads out data from all registers (slave addr 0x31, registers 0x20-2C,0x30-97)
		EC compare all register read-back data with intended config data
		*****************************************************************************************/
		if (!AOSVcore_Read_Verify())
		{
			ret = AOSVcore_Verify_Failed;
			break;
		}

		ret = AOSVcore_Update_FW_Success;
	}
	while (0);

	AOSVcore_Power_Off();
	return ret;
}

void AOSVcore_Handler(void)
{
	//if (SystemNotS5)
	//{
	//	return;
	//}
	if (IS_MASK_SET(AOSVcore_Update_Status, AOSVcore_Update_Force))
	{
		//AOSVcore_Update_Status = 0;
		AOSVcore_Update_Status &= 0x80;
	}

	if (IS_MASK_CLEAR(AOSVcore_Update_Status, AOSVcore_Update_Done))
	{
		AOSVcore_Update_Result = AOSVcore_Update_Process();
		SET_MASK(AOSVcore_Update_Status, AOSVcore_Update_Done);

		if (AOSVcore_Update_Result == AOSVcore_Update_FW_Success)
		{
			SET_MASK(AOSVcore_Update_Status, AOSVcore_Update_Success);
		}
		else if (AOSVcore_Update_Result == AOSVcore_FW_Rev_Correct)
		{
			SET_MASK(AOSVcore_Update_Status, AOSVcore_Update_Already);
		}
		else
		{
			SET_MASK(AOSVcore_Update_Status, AOSVcore_Update_Fail);
		}
	}
}


void AOS_Sx_to_S0_init(void)
{
	AOSVcore_Handler();
}


#endif


