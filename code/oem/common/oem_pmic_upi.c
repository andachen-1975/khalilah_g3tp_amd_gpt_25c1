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


#if (PMIC_FW_UPDATE_UPI)

#define UPI_RamDebug(x)		//	RamDebug(x)
#define GPU_FW_ON()
#define GPU_FW_OFF()


UINT8 UPI_MISC;                   
#define UPI_EC_INIT_FLAG        BIT0
#define UPI_SMBus_Lock_Pass     BIT1		// 1: Lock successful   ; 0 Lock Fail.
#define UPI_SMBus_UnLock_Pass   BIT2		// 1: UnLock successful ; 0:Unlock Fail.
#define SKIP_UPI_FW_UPDATE      BIT7

UINT8 UPI_FW_COMPARE_FLAG;        
#define UPI_FW_CMP_DONE     	BIT0
#define UPI_FW_CMP_PASS     	BIT1
#define UPI_FW_CMP_FAIL     	BIT2
#define UPI_FW_Force_Update 	BIT3
#define UPI_FW_CMP_START    	BIT7

UINT8 UPI_IC_Vendor_ID;      
UINT8 UPI_IC_Device_ID;      


//=============================================================================
// UPI - uP9512R NV GPU VCore IC.
// Register		Register		Access		Default
// Address		Name
//-----------------------------------------------------------------------------
// 0x01~0x0F					R/W
// 0x10~0x1F					R/W
// 0x20~0x24					R/W
// 0x26			GCOMP[3:0]		R/W			0x00
// 0x27			Vendor ID		RO			0x00
// 0x28			Device ID		RO			0x2B
// 0x2A			Misc2[6:2]		R/W			0x20
// 0x2C			IOUT			RO			--
// 0x2D			VOUT			RO			--
// 0x33			ZC_OFFSET		R/W			0x26
// 0x35			PROT_IND2[7:0]	RO			0x00
// 0x37			PWM1_H_Mid_BF	R/W			0x02
// 0x38			ALL_VOCL_MIN	R/W			0x2C
// 0x39			SMBus_Lock		R/W			0x00
// 0x3A			SL_RAMP			R/W			0xC0
// 0x3B			PROT_IND		RO			0x00
// 0x3C			Misc1			R/W			0x0F
// 0x3D			IOUT_AVG		RO			0x00
//=============================================================================
// N18P-G61-A 50W Max-P support up to 50W TGP+ PD PD RTK + GPU UPI
// (BoardID = G3x_GN20_P0P1_60W_UPI)
//=========================================
const UPI_update UPI_G3x_N18P_G61_50W_CmdTable[] =		// 3phase
{
	// (Word)
	//	W/R		cmd			Data		//	Cmd name
	//	{	1	,	0x39	,	0x94	},	//	Unlock SMBUS[7:0]
	{	1	,	0x17	,	0x4C	},	//	New item from 3phase table 20220620
	{	1	,	0x2A	,	0x10	},	//	Misc2[6:2]
	{	1	,	0x01	,	0x5C	},	//	APL1[7:0], Set Auto Phase Shedding Threshold 1
	{	1	,	0x02	,	0x48	},	//	APL2[7:0], Set Auto Phase Shedding Threshold 2
	{	1	,	0x03	,	0x31	},	//	APL3[7:0], Set Auto Phase Shedding Threshold 3
	{	1	,	0x04	,	0x3D	},	//	APL4[7:0], Set Auto Phase Shedding Threshold 4
	{	1	,	0x05	,	0x44	},	//	PWM_Mid[7], APL_Hys4[6:4],APL_Hys3[2:0]
	{	1	,	0x06	,	0x44	},	//				APL_Hys2[6:4],APL_Hys1[2:0]
	{	1	,	0x07	,	0x75	},	//	IICP0[6:4],IICP1[2:0]
	{	1	,	0x08	,	0x31	},	//	IICP2[6:4],IICP3[2:0]
	{	1	,	0x09	,	0x10	},	//	IICP4[6:4]
	{	1	,	0x18	,	0x2C	},	// 	Bit[7] & Bit[1:0] : Don't care.PH2_IGAIN[6:2] : PHASE2 current balance gain adjustment.
	{	1	,	0x19	,	0x2C	},	//	Bit[7] & Bit[1:0] : Don't care.PH1_IGAIN[6:2] : PHASE1 current balance gain adjustment.
	//	{	1	,	0x39	,	0x87	},	//	Lock SMBUS[7:0]
};


const BYTE *UPI_All_Table[] =
{
	UPI_G3x_N18P_G61_50W_CmdTable,			// 0
	UPI_G3x_N18P_G61_50W_CmdTable,			// 1
};

const BYTE *UPI_All_Table_Size[] =
{
	sizeof(UPI_G3x_N18P_G61_50W_CmdTable)/sizeof(UPI_update),		// 0
	sizeof(UPI_G3x_N18P_G61_50W_CmdTable)/sizeof(UPI_update),		// 0
};

BYTE Get_UPI_Table_Index(void)
{
	BYTE index = 0;
	#if 0
	switch (BoardID)
	{
	case GN21_X6_115W:	// 0x20
		index = 0;
		break;

	default:
		index = 0xFF;		// no found
		break;
	}
	#endif
	

	return index;
}

BYTE Get_UPI_CMD_Index(BYTE cmd)
{
	BYTE i = 0;
	UPI_update *Update_Table;
	BYTE Table_Size, Table_Index;
	Table_Index = Get_UPI_Table_Index();
	Update_Table = UPI_All_Table[Table_Index];
	Table_Size = UPI_All_Table_Size[Table_Index];

	for (i = 0; i < Table_Size; i++)
	{
		if (Update_Table[i].cmd == cmd)
		{
			return i;
		}
	}

	return 0xFF;		// no found
}

void UPI_Update_Function(void)
{
	BYTE retry_All = 0;
	//BYTE UPI_IC_Vendor_ID = 0, UPI_IC_Device_ID = 0;
	//WORD Var;
	UPI_update *Update_Table;
	BYTE Table_Size, Table_Index;
	Table_Index = Get_UPI_Table_Index();

	if (Table_Index == 0xFF)		// Early return for no found UPI table index or no support Board_ID
	{
		UPI_RamDebug(0x9A);
		UPI_RamDebug(0x0F);
		CLEAR_MASK(UPI_FW_COMPARE_FLAG, UPI_FW_Force_Update);
		return;
	}

	Update_Table = UPI_All_Table[Table_Index];
	Table_Size = UPI_All_Table_Size[Table_Index];
	SET_MASK(u8Rtm_Event, stop_smbus);//Avoid SMbus cmd overlap
	GPU_FW_ON();  //Need GPU_FW_EC turn to high to perform update FW
	//if (IS_MASK_SET(POWER_FLAG1, adapter_pin))
	{
		if (bRWSMBus(Charger_SMBusCh, SMbusRB, UPI_I2C_Addr, 0x27, &UPI_IC_Vendor_ID, 0)) //Check if Address is "0x48" and read UPI "Vendor ID"
		{
			UPI_RamDebug(0x9A);
			UPI_RamDebug(0x01);
			UPI_RamDebug(UPI_IC_Vendor_ID);
		}

		if (bRWSMBus(Charger_SMBusCh, SMbusRB, UPI_I2C_Addr, 0x28, &UPI_IC_Device_ID, 0)) //Check if Address is "0x48" and read UPI "Device ID"
		{
			UPI_RamDebug(0x9A);
			UPI_RamDebug(0x02);
			UPI_RamDebug(UPI_IC_Device_ID);
		}

		if (IS_MASK_SET(UPI_MISC, UPI_EC_INIT_FLAG))
		{
			CLEAR_MASK(UPI_MISC, UPI_EC_INIT_FLAG);
		}

		if ((UPI_IC_Vendor_ID == 0x00) && (UPI_IC_Device_ID == 0x2B))	//Check this device is UPI of uP9512R
		{
			UPI_Unlock_SMBUS();

			do
			{
				if (UPI_Update_Write() == 1) //Update FW register
				{
					retry_All++;			//if write data fail will update again
				}
				else	//Write date all finish
				{
					UPI_Unlock_SMBUS();

					if (UPI_Update_Read() == 1)//Check update date is right
					{
						retry_All++;		//If the read data is incorrect compared with the "CMD table" will update again
					}
					else	//Read date all finish
					{
						//	CLEAR_MASK(UPI_MISC, UPI_EC_INIT_FLAG);
						break;
					}
				}
			}
			while (retry_All <= 2); //total retry 3 times

			UPI_Lock_SMBUS();
		}
		else
		{
			UPI_RamDebug(0x9A);
			UPI_RamDebug(0xE0);
			UPI_RamDebug(UPI_IC_Vendor_ID);
			UPI_RamDebug(UPI_IC_Device_ID);
		}
	}
	GPU_FW_OFF();
	CLEAR_MASK(u8Rtm_Event, stop_smbus);
	CLEAR_MASK(UPI_FW_COMPARE_FLAG, UPI_FW_Force_Update);
}

BYTE UPI_Update_Write(void)
{
	BYTE index = 0;
	BYTE Protocol;
	BYTE cmd;
	WORD Var;
	BYTE retry_W = 0;
	UPI_update *Update_Table;
	BYTE Table_Size, Table_Index;
	Table_Index = Get_UPI_Table_Index();
	Update_Table = UPI_All_Table[Table_Index];
	Table_Size = UPI_All_Table_Size[Table_Index];

	do
	{
		Var = 0x0000;
		cmd = Update_Table[index].cmd;

		if (Update_Table[index].Protocol == 2) //Write Word
		{
			Protocol = SMbusWW;  //Because Var is define WORD need to shift to comply with write byte
			Var = (Update_Table[index].Var >> 8) + (Update_Table[index].Var << 8);
		}
		else //Write byte
		{
			Protocol = SMbusWB;
			Var = (Update_Table[index].Var << 8);
		}

		if (bRWSMBus(Charger_SMBusCh, Protocol, UPI_I2C_Addr, cmd, &Var, 0)) //Write into FW register without PEC Support.
		{
			//	UPI_RamDebug(0x9A);
			//	UPI_RamDebug(0xA9);
			//	UPI_RamDebug(cmd);
			//	UPI_RamDebug(Var);
			index++; //Pass
		}
		else //Fail
		{
			if (index == 0) //if first cmd is fail
			{
				index = Table_Size; // Ignore other cmd and send 15 and 16 cmd directly to re-store date
			}
			else
			{
				retry_W++;
				Delay1MS(2);

				if (retry_W == 10) // Retry 10 times
				{
					retry_W = 0;

					do
					{
						//if (bRWSMBus(Charger_SMBusCh, SMbusSBC, UPI_I2C_Addr, 0x16, 0xFF, 0)) //Re-store data
						//{
						//	Delay1MS(2);
						//	return (1); //Jump out to update FW date again
						//}
						//else // if 16 cmd fail
						{
							retry_W++;
							Delay1MS(2);

							if (retry_W == 10)
							{
								return (1); //Jump out to update FW date again
							}
						}
					}
					while (retry_W <= 10);
				}
			}
		}
	}
	while (index < Table_Size); // Confirm the update is complete

	Delay1MS(2);
	return (0);
}

void UPI_Unlock_SMBUS(void)
{
	BYTE UPI_SMBUS_Data;
	UPI_SMBUS_Data = 0x94;

	if (bRWSMBus(Charger_SMBusCh, SMbusWB, UPI_I2C_Addr, 0x39, &UPI_SMBUS_Data, 0)) // Unlock SMBUS[7:0]
	{
		SET_MASK(UPI_MISC, UPI_SMBus_UnLock_Pass);
		CLEAR_MASK(UPI_MISC, UPI_SMBus_Lock_Pass);
	}
	else
	{
		CLEAR_MASK(UPI_MISC, UPI_SMBus_UnLock_Pass);
	}
}

void UPI_Lock_SMBUS(void)
{
	BYTE UPI_SMBUS_Data_2;
	UPI_SMBUS_Data_2 = 0x87;

	if (bRWSMBus(Charger_SMBusCh, SMbusWB, UPI_I2C_Addr, 0x39, &UPI_SMBUS_Data_2, 0)) // Lock SMBUS[7:0]
	{
		SET_MASK(UPI_MISC, UPI_SMBus_Lock_Pass);
		CLEAR_MASK(UPI_MISC, UPI_SMBus_UnLock_Pass);
	}
	else
	{
		CLEAR_MASK(UPI_MISC, UPI_SMBus_Lock_Pass);
	}
}

BYTE UPI_Update_Read(void)
{
	BYTE index = 0;
	BYTE Protocol;
	BYTE cmd;
	WORD Var;
	WORD Var_readback;
	BYTE retry_R=0;
	UPI_update *Update_Table;
	BYTE Table_Size, Table_Index;
	Table_Index = Get_UPI_Table_Index();
	Update_Table = UPI_All_Table[Table_Index];
	Table_Size = UPI_All_Table_Size[Table_Index];
	Delay1MS(2);

	do
	{
		cmd = Update_Table[index].cmd;
		Var = Update_Table[index].Var;

		if (Update_Table[index].Protocol == 2) //Read Word
		{
			Protocol = SMbusRW;  //Because Var is define WORD need to shift to comply with write byte
			Var = (Update_Table[index].Var >> 8) + (Update_Table[index].Var << 8);
		}
		else //Read byte
		{
			Protocol = SMbusRB;
			Var = (Update_Table[index].Var << 8);  //Because Var is define WORD need to shift to comply with write byte
			Var_readback = 0x0000;//Because the data read is a byte, Ram must be cleared, otherwise the high byte of RAM will retain the data of the last Word
		}

		bRWSMBus(Charger_SMBusCh, Protocol, UPI_I2C_Addr, cmd, &Var_readback, 0); //Read back FW date to compare whether the date of cmd table is consistent

		if (Var_readback == Var)
		{
			index++; //PASS
		}
		else // Fail
		{
			retry_R++;
			Delay1MS(2);

			if (retry_R == 10) //retry 10 times
			{
				retry_R = 0;
				return (1);
			}
		}
	}
	while (index < Table_Size); // Confirm the date is correct

	return (0);
}

void UPI_Manual_Compare(void)
{
	BYTE index = 0;
	BYTE Protocol;
	BYTE cmd;
	BYTE bResult = 0;
	WORD Var;
	WORD Var_readback;
	UPI_update *Update_Table;
	BYTE Table_Size, Table_Index;

	if (IS_MASK_SET(UPI_FW_COMPARE_FLAG, UPI_FW_CMP_START) && (SystemIsS0))
	{
		UPI_FW_COMPARE_FLAG = 0;
		Table_Index = Get_UPI_Table_Index();

		if (Table_Index == 0xFF)		// Early return for no found UPI table index or no support Board_ID
		{
			UPI_RamDebug(0x9A);
			UPI_RamDebug(0x0E);
			return;
		}

		Update_Table = UPI_All_Table[Table_Index];
		Table_Size = UPI_All_Table_Size[Table_Index];
		SET_MASK(u8Rtm_Event, stop_smbus);//Avoid SMbus cmd overlap
		GPU_FW_ON();  //Need GPU_FW_EC turn to high to perform update FW

		//Delay1MS(2);
		do
		{
			cmd = Update_Table[index].cmd;
			Var = Update_Table[index].Var;

			if (Update_Table[index].Protocol == 2) //Read Word
			{
				Protocol = SMbusRW;  //Because Var is define WORD need to shift to comply with write byte
				Var = (Update_Table[index].Var >> 8) + (Update_Table[index].Var << 8);
			}
			else //Read byte
			{
				Protocol = SMbusRB;
				Var = (Update_Table[index].Var << 8);  //Because Var is define WORD need to shift to comply with write byte
				Var_readback = 0x0000;//Because the data read is a byte, Ram must be cleared, otherwise the high byte of RAM will retain the data of the last Word
			}

			bRWSMBus(Charger_SMBusCh, Protocol, UPI_I2C_Addr, cmd, &Var_readback, 0); //Read back FW date to compare whether the date of cmd table is consistent

			if (Var_readback == Var)
			{
				bResult++;	// Pass
			}
			else // Fail
			{
				UPI_RamDebug(0x9A);
				UPI_RamDebug(0xEE);
				UPI_RamDebug(cmd);
				UPI_RamDebug(Var);
				//UPI_RamDebug(Var >> 8);
				UPI_RamDebug(Var_readback);
				//UPI_RamDebug(Var_readback >> 8);
			}

			index++;
		}
		while (index < Table_Size); // Confirm the date is correct

		GPU_FW_OFF();
		CLEAR_MASK(u8Rtm_Event, stop_smbus);
		SET_MASK(UPI_FW_COMPARE_FLAG, UPI_FW_CMP_DONE);

		if (bResult == Table_Size)
		{
			SET_MASK(UPI_FW_COMPARE_FLAG, UPI_FW_CMP_PASS);
		}
		else
		{
			SET_MASK(UPI_FW_COMPARE_FLAG, UPI_FW_CMP_FAIL);
		}
	}
}


void UPI_Handler(void)
{
	UPI_Manual_Compare();
	if (IS_MASK_SET(UPI_FW_COMPARE_FLAG, UPI_FW_Force_Update) && (SystemIsS0))
	{
		SET_MASK(UPI_MISC, UPI_EC_INIT_FLAG);
		UPI_Update_Function();
	}
}

void UPI_Sx_to_S0_init(void)
{
	if (u8System_Pwr_State != SYSTEM_S3_S0)
	{
		if (IS_MASK_CLEAR(UPI_MISC, SKIP_UPI_FW_UPDATE))
		{
			UPI_Update_Function();
		}
	}
}

#endif


