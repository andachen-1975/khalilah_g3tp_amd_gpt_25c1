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

#if (PMIC_FW_UPDATE_MPS)

#define MPS_RamDebug(x)			//RamDebug(x)


BYTE  	PRODUCT_ID_USER;          	//_at_(MPSRAM+0x00);
WORD 	CONFIG_ID_MPS_First;		//_at_(MPSRAM+0x01);
WORD 	CONFIG_REV_MPS_First;		//_at_(MPSRAM+0x03);
BYTE	PRODUCT_REV_USER_First;		//_at_(MPSRAM+0x05);
WORD 	CONFIG_ID_MPS_before;     	//_at_(MPSRAM+0x06);
WORD 	CONFIG_REV_MPS_before;    	//_at_(MPSRAM+0x08);
BYTE	PRODUCT_REV_USER_before;	//_at_(MPSRAM+0x0A);
WORD 	CONFIG_ID_MPS_after;      	//_at_(MPSRAM+0x0B);
WORD 	CONFIG_REV_MPS_after;    	//_at_(MPSRAM+0x0D);
BYTE	PRODUCT_REV_USER_after;		//_at_(MPSRAM+0x0F);
BYTE	EC_INIT_FLAG;				//_at_(MPSRAM+0x10);
BYTE	MPS_FW_COMPARE_FLAG;		//_at_(MPSRAM+0x11);
#define MPS_FW_CMP_DONE			BIT0
#define MPS_FW_CMP_PASS			BIT1
#define MPS_FW_CMP_FAIL			BIT2
#define MPS_FW_Force_Update 	BIT3
#define MPS_FW_CMP_START		BIT7


const MPS_update MP2888A_Dummy_CmdTable[] =
{
	// (Word)
	//	W/R		cmd    	Date		Cmd name
	{ 1,		0x01,	0x80	},// OPERATION
	{ 1,		0x02,	0x05	},// MFR_LINE_FLOAT
	{ 2,		0x04,	0x0000  },// MFR_USER_PWD
	{ 1,		0x06,	0x10	},// MFR_EEPROM_CTRL
	{ 1,		0x12,	0x0A	},// MFR_ADC_SET
	{ 1,		0x13,	0x63	},// WRITE_PROTECT
	{ 2,		0x1B,	0x0000  },// SMBALERT_MASK
	{ 2,		0x1C,	0x5080  },// MFR_DROOP_CMPN1
	{ 2,		0x1D,	0x053F  },// MFR_DROOP_CMPN2
	{ 1,		0x1E,	0x28	},// MFR_IDROOP_CTRL
	{ 2,		0x1F,	0x0030  },// VOUT_MIN
	{ 2,		0x21,	0x0080  },// VOUT_COMMAND
	{ 2,		0x23,	0x0000  },// VOUT_CAL_OFFSET
	{ 2,		0x24,	0x00D0  },// VOUT_MAX
	{ 2,		0x25,	0x0000  },// VOUT_MARGIN_HIGH
	{ 2,		0x26,	0x0000  },// VOUT_MARGIN_LOW
	{ 1,		0x27,	0x25	},// VENDOR_ID_USER
	{ 1,		0x28,	0x88	},// PRODUCT_ID_USER
	{ 1,		0x29,	0x45	},// PRODUCT_REV_USER
	{ 2,		0x2A,	0x2220  },// MFR_DC_DIV_SET
	{ 1,		0x2B,	0x1F	},// MFR_IDROOP_OFFSET
	{ 2,		0x2C,	0x004C  },// MFR_OVUV_SEL
	{ 1,		0x2D,	0x00	},// MFR_RSAMP_OFFSET
	{ 2,		0x2E,	0x0400  },// MFR_VFB_DIGI_GAIN
	{ 2,		0x2F,	0x0400  },// MFR_IMON_DIGI_GAIN
	{ 2,		0x30,	0xD37A  },// MFR_DC_LOOP_CTRL
	{ 1,		0x31,	0xF5	},// MFR_CB_LOOP_CTRL
	{ 2,		0x32,	0x7F81  },// MFR_FS_LOOP_CTRL
	{ 2,		0x34,	0x14A0  },// MFR_T_ALERT_CTRL
	{ 2,		0x35,	0xE818  },// VIN_ON
	{ 2,		0x36,	0xE810  },// VIN_OFF
	{ 2,		0x38,	0x884A  },// IOUT_CAL_GAIN
	{ 2,		0x39,	0xF000  },// IOUT_CAL_OFFSET
	{ 2,		0x3A,	0x0101  },// MFR_PROTECT_DIS
	{ 2,		0x3B,	0xC702  },// MFR_DEBUG1
	{ 2,		0x3C,	0x1FFF  },// MFR_DEBUG2
	{ 2,		0x3D,	0x7B04  },// MFR_SLOPE_ADV
	{ 2,		0x3F,	0x007A  },// MFR_PWM_LIMIT
	{ 2,		0x40,	0x1E64  },// MFR_OSR_SET
	{ 2,		0x43,	0x0057  },// MFR_T_ALERT_CTRL2
	{ 2,		0x44,	0x6E02  },// MFR_SYS_CONFIG
	//	{ 2,		0x45,	0x7010  },// MFR_VR_CONFIG3
	{ 2,		0x47,	0xE300  },// CONFIG_REV_MPS
	{ 2,		0x4A,	0x01F4  },// IOUT_OC_WARN_LIMIT
	{ 2,		0x4C,	0x0000  },// MFR_CS_OFFSET1
	{ 2,		0x4D,	0x0000  },// MFR_CS_OFFSET2
	{ 2,		0x4E,	0x0000  },// MFR_CS_OFFSET3
	{ 2,		0x51,	0x008C  },// OT_WARN_LIMIT
	{ 2,		0x55,	0xE8C0  },// VIN_OV_FAULT_LIMIT
	{ 2,		0x58,	0xE814  },// VIN_UV_WARNING_LIMIT
	{ 2,		0x5D,	0x0000  },// MFR_DELAY_SET
	{ 2,		0x5E,	0x0070  },// POWER_GOOD_ON
	{ 2,		0x5F,	0x0000  },// POWER_GOOD_OFF
	{ 2,		0x60,	0x0000  },// TON_DELAY
	{ 2,		0x64,	0x0019  },// TOFF_DELAY
	{ 2,		0x6A,	0x03E8  },// POUT_OP_WARN_LIMIT
	{ 2,		0xA3,	0x3549  },// MFR_APS_FS_LIMIT1
	{ 2,		0xA4,	0x2028  },// MFR_APS_FS_LIMIT2
	{ 2,		0xA5,	0x151A  },// MFR_APS_FS_LIMIT3
	{ 2,		0xA6,	0x0F12  },// MFR_APS_FS_LIMIT4
	{ 2,		0xA7,	0x1ACF  },// MFR_APS_FS_CTRL1
	{ 2,		0xA8,	0x2273  },// MFR_APS_FS_CTRL2
	{ 2,		0xA9,	0x0AF6  },// MFR_PHASE_SHED_CTRL
	{ 2,		0xAA,	0x0011  },// MFR_LOW_PHASE_CNT
	{ 2,		0xAB,	0x2B9F  },// MFR_APS_CTRL
	{ 2,		0xAD,	0x01F4  },// MFR_REPORT_CTRL
	{ 2,		0xAE,	0x00BA  },// MFR_PWMVID_TARGET_CTRL
	{ 2,		0xAF,	0x0670  },// MFR_PWMVID_UP_COMP
	{ 2,		0xB0,	0x01AE  },// MFR_PWMVID_MAX_DUTY
	{ 2,		0xB1,	0x9001  },// MFR_PWMVID_FLTR_CTRL1
	{ 2,		0xB2,	0x8C2D  },// MFR_PWMVID_FLTR_CTRL2
	{ 2,		0xB3,	0x0114  },// MFR_DUTY_TO_VID_GAIN
	{ 2,		0xB4,	0x999A  },// MFR_PARM_VOUT_MIN
	{ 2,		0xB5,	0x0124  },// MFR_PARM_RC_CONST
	{ 2,		0xB6,	0x7333  },// MFR_PARM_VBOOT_DUTY
	{ 2,		0xB7,	0x0B61  },// MFR_PARM_SLEW_TRAN
	{ 2,		0xB8,	0x6666  },// MFR_PARM_BOOT_TRAN
	{ 2,		0xB9,	0x0039  },// MFR_BOOT_SR
	{ 2,		0xBA,	0x000E  },// MFR_SLEW_SR
	{ 2,		0xBB,	0x0078  },// MFR_VBOOT
	{ 2,		0xBC,	0x001F  },// MFR_VID_SD
	{ 2,		0xBD,	0x0028  },// MFR_FS
	//	{ 1,		0xBE,	0x10	},// MFR_PMBUS_ADDR *
	{ 2,		0xBF,	0x0000  },// MFR_VIN_SENSE_OFFSET
	{ 1,		0xC0,	0x80	},// MFR_VIN_SCALE_LOOP
	{ 2,		0xC1,	0x0AA0  },// MFR_TEMP_GAIN_OFFSET
	{ 2,		0xC2,	0x0052  },// MFR_CUR_GAIN
	{ 2,		0xC4,	0x00AA  },// MFR_DC_CB_KI
	{ 2,		0xC5,	0x028A  },// MFR_BLANK_TIME
	{ 2,		0xC6,	0x0001  },// MFR_SLOPE_SR_DCM
	{ 2,		0xC7,	0x0310  },// MFR_SLOPE_CNT_DCM
	{ 2,		0xC8,	0x00D5  },// MFR_SLOPE_SR_10P
	{ 2,		0xC9,	0x0034  },// MFR_SLOPE_CNT_10P
	{ 2,		0xCA,	0x0095  },// MFR_SLOPE_SR_9P
	{ 2,		0xCB,	0x003B  },// MFR_SLOPE_CNT_9P
	{ 2,		0xCC,	0x0055  },// MFR_SLOPE_SR_8P
	{ 2,		0xCD,	0x0044  },// MFR_SLOPE_CNT_8P
	{ 2,		0xCE,	0x0014  },// MFR_SLOPE_SR_7P
	{ 2,		0xCF,	0x0050  },// MFR_SLOPE_CNT_7P
	{ 2,		0xD0,	0x0010  },// MFR_SLOPE_SR_6P
	{ 2,		0xD1,	0x005F  },// MFR_SLOPE_CNT_6P
	{ 2,		0xD2,	0x000D  },// MFR_SLOPE_SR_5P
	{ 2,		0xD3,	0x0075  },// MFR_SLOPE_CNT_5P
	{ 2,		0xD4,	0x000A  },// MFR_SLOPE_SR_4P
	{ 2,		0xD5,	0x0096  },// MFR_SLOPE_CNT_4P
	{ 2,		0xD6,	0x000E  },// MFR_SLOPE_SR_3P
	{ 2,		0xD7,	0x00CC  },// MFR_SLOPE_CNT_3P
	{ 2,		0xD8,	0x0009  },// MFR_SLOPE_SR_2P
	{ 2,		0xD9,	0x0138  },// MFR_SLOPE_CNT_2P
	{ 2,		0xDA,	0x0004  },// MFR_SLOPE_SR_1P
	{ 2,		0xDB,	0x027D  },// MFR_SLOPE_CNT_1P
	{ 2,		0xDD,	0x2108  },// MFR_SLOPE_TRIM1
	{ 2,		0xDE,	0x2108  },// MFR_SLOPE_TRIM2
	{ 2,		0xDF,	0x2108  },// MFR_SLOPE_TRIM3
	{ 2,		0xE0,	0x0108  },// MFR_SLOPE_TRIM4
	{ 2,		0xE1,	0xE2A6  },// MFR_VR_CONFIG1
	{ 1,		0xE2,	0x00	},// MFR_VR_CONFIG2  //Byte
	{ 2,		0xE3,	0x0F00  },// MFR_APS_LEVEL1
	{ 2,		0xE4,	0x2D1E  },// MFR_APS_LEVEL2
	{ 2,		0xE5,	0x4B3C  },// MFR_APS_LEVEL3
	{ 2,		0xE6,	0x695A  },// MFR_APS_LEVEL4
	{ 2,		0xE7,	0x8778  },// MFR_APS_LEVEL5
	{ 1,		0xE8,	0x06	},// MFR_APS_HYS
	{ 2,		0xE9,	0x4000  },// MFR_TSNS_OT_SET
	{ 2,		0xEA,	0x969E  },// MFR_VTEMP_OT_SET
	{ 1,		0xEB,	0x00	},// MFR_VDIFF_SCP_SET
	{ 2,		0xEC,	0x234F  },// MFR_OCP_TOTAL
	{ 1,		0xED,	0x10	},// MFR_OCP_PHASE   //Byte
	{ 2,		0xEE,	0x5F14  },// MFR_OVP_UVP_SET
	{ 2,		0x45,	0x7010  },// MFR_VR_CONFIG3
	{ 2,		0x46,	0x9999  },// CONFIG_ID_MPS
};


//============================================================================================================
//MP2884 BSOD issue   [2020/06/03 Jake Add]
//Root cause:
//MP2888A RC mode / Linear mode IC Code is not only 3parameter modify, but also other 34parameter modifies.
//The one of 34 parapeter of Fsw be modified from 400Khz to 300Khz, it will let OCP point reduce to around 25%
//cause NVDD shutdown & other 33items parameter be modify also cause un-expect behavior
//============================================================================================================
const BYTE *MPS_GPU_All_Table[] =
{
	MP2888A_Dummy_CmdTable,			// 0
	MP2888A_Dummy_CmdTable,			// 1
	MP2888A_Dummy_CmdTable,			// 2
	MP2888A_Dummy_CmdTable,			// 3
	MP2888A_Dummy_CmdTable,			// 4
	MP2888A_Dummy_CmdTable,			// 5
	MP2888A_Dummy_CmdTable,			// 6
	MP2888A_Dummy_CmdTable,			// 7
	MP2888A_Dummy_CmdTable,			// 8
};
const BYTE code *MPS_GPU_All_Table_Size[] =
{
	sizeof(MP2888A_Dummy_CmdTable)/sizeof(MPS_update),
	sizeof(MP2888A_Dummy_CmdTable)/sizeof(MPS_update),
	sizeof(MP2888A_Dummy_CmdTable)/sizeof(MPS_update),
	sizeof(MP2888A_Dummy_CmdTable)/sizeof(MPS_update),
	sizeof(MP2888A_Dummy_CmdTable)/sizeof(MPS_update),
	sizeof(MP2888A_Dummy_CmdTable)/sizeof(MPS_update),
	sizeof(MP2888A_Dummy_CmdTable)/sizeof(MPS_update),
	sizeof(MP2888A_Dummy_CmdTable)/sizeof(MPS_update),
	sizeof(MP2888A_Dummy_CmdTable)/sizeof(MPS_update),
};
BYTE Get_MPS_Table_Index(void)
{
	BYTE index;
#if 0

	switch (BoardID)
	{
	case GN21_X11_150W:
		index = 1;
		break;

	case GN21_X9_150W:
		index = 2;
		break;

	case GN20_INIT:		// for test used
		//index = 2;
		break;

	case NO_SUPPORT_UPDATE:
		//index = 0;
		break;

	default:
		index = 0xFF;	// no found
		break;
	}

#endif
	index = 0;
	return index;
}
BYTE Get_MPS_CMD_Index(BYTE cmd)
{
	BYTE i = 0;
	MPS_update *Update_Table;
	BYTE Table_Size, Table_Index;
	Table_Index = Get_MPS_Table_Index();
	Update_Table = MPS_GPU_All_Table[Table_Index];
	Table_Size = MPS_GPU_All_Table_Size[Table_Index];

	for (i = 0; i < Table_Size; i++)
	{
		if (Update_Table[i].cmd == cmd)
		{
			return i;
		}
	}

	return 0xFF;		// no found
}


//All cmd will open PECSupport by vender suggest , except 15 cmd.
void MPS_Update_Function(void)
{
	BYTE retry_All = 0;
	BYTE ID1 = 0, ID4 = 0;
	WORD ID2 = 0x0000, ID3 = 0x0000;
	WORD Var;
	BYTE Var1 = 0x10;
	MPS_update *Update_Table;
	BYTE Table_Size, Table_Index;
	BYTE ID1_index, ID2_index, ID3_index, ID4_index;
	Table_Index = Get_MPS_Table_Index();

	if (Table_Index == 0xFF)		// Early return for no found MPS table index or no support Board_ID
	{
		MPS_RamDebug(0x99);
		MPS_RamDebug(0x0F);
		return;
	}

	Update_Table = MPS_GPU_All_Table[Table_Index];
	Table_Size = MPS_GPU_All_Table_Size[Table_Index];
	SET_MASK(u8RTM_EVENT, stop_smbus);//Avoid SMbus cmd overlap
	GPU_FW_ON();  //Need GPU_FW_EC turn to high to perform update FW

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_pin))
	{
		if (bRWSMBus(Charger_SMBusCh, SMbusRB, 0x20, 0x28, &ID1, 1)) //Check if Address is "0x20" and read "PRODUCT_ID"
		{
		}
		else //Check if Address is "0x60"
		{
			bRWSMBus(Charger_SMBusCh, SMbusWB, 0x60, 0xBE, &Var1, 1); //Change address to "0x20" if Address is "0x60"
			bRWSMBus(Charger_SMBusCh, SMbusRB, 0x20, 0x28, &ID1, 1);  //Read "PRODUCT_ID"
		}

		bRWSMBus(Charger_SMBusCh, SMbusRW, 0x20, 0x46, &ID2, 1);
		bRWSMBus(Charger_SMBusCh, SMbusRW, 0x20, 0x47, &ID3, 1);
		bRWSMBus(Charger_SMBusCh, SMbusRB, 0x20, 0x29, &ID4, 1);

		if (EC_INIT_FLAG == TRUE)
		{
			EC_INIT_FLAG = FALSE;
			CONFIG_ID_MPS_First = (ID2 >> 8) + (ID2 << 8); 	//Record old version to RAM for debug
			CONFIG_REV_MPS_First = (ID3 >> 8) + (ID3 << 8);	//Record old version to RAM for debug
			PRODUCT_REV_USER_First = ID4;
		}

		//Test_RAM5 = ID1;
		PRODUCT_ID_USER	= ID1;								//Record old version to RAM for debug
		CONFIG_ID_MPS_before = (ID2 >> 8) + (ID2 << 8);		//Record old version to RAM for debug
		CONFIG_REV_MPS_before = (ID3 >> 8) + (ID3 << 8);	//Record old version to RAM for debug
		PRODUCT_REV_USER_before = ID4;
		ID1_index = Get_MPS_CMD_Index(0x28);
		ID2_index = Get_MPS_CMD_Index(0x46);
		ID3_index = Get_MPS_CMD_Index(0x47);
		ID4_index = Get_MPS_CMD_Index(0x29);

		if ((ID1_index != 0xFF) && (ID2_index != 0xFF) && (ID3_index != 0xFF) && (ID4_index != 0xFF))
		{
			//if (PRODUCT_ID_USER == Update_Table[ID1_index].Var) //Check "PRODUCT_ID"
			if (PRODUCT_ID_USER >= Update_Table[ID1_index].Var) //Check "PRODUCT_ID"
			{
				if ((CONFIG_ID_MPS_before != Update_Table[ID2_index].Var)
						||(CONFIG_REV_MPS_before != Update_Table[ID3_index].Var)
						||(PRODUCT_REV_USER_before != Update_Table[ID4_index].Var)
				   ) //Check cmd "0x46" and "0x47" version
				{
					do
					{
						if (MPS_Update_Write() == 1) //Update FW register
						{
							retry_All++;		  //if write data fail will update again
						}
						else	//Write date all finish
						{
							if (MPS_Update_Read() == 1)//Check update date is right
							{
								retry_All++;		//If the read data is incorrect compared with the "CMD table" will update again
							}
							else	//Read date all finish
							{
								bRWSMBus(Charger_SMBusCh, SMbusRW, 0x20, 0x46, &ID2, 1);
								bRWSMBus(Charger_SMBusCh, SMbusRW, 0x20, 0x47, &ID3, 1);
								bRWSMBus(Charger_SMBusCh, SMbusRB, 0x20, 0x29, &ID4, 1);
								CONFIG_ID_MPS_after	= (ID2 >> 8) + (ID2 << 8);		//Record old version to RAM for debug
								CONFIG_REV_MPS_after = (ID3 >> 8) + (ID3 << 8);	//Record old version to RAM for debug
								PRODUCT_REV_USER_after = ID4;
								break;
							}
						}
					}
					while (retry_All <= 2); //total retry 3 times
				}
			}
		}
	}

#if (DEVIE_INFO_GATHERING_SUPPORT)

	if (CONFIG_REV_MPS_after)
	{
		//Device_Info.MPS_INFO[0].Type = 1;//GPU_MPS;
		uDevice_Info.MPS_INFO[0].MPSversion[0] = CONFIG_REV_MPS_after>>8;
		uDevice_Info.MPS_INFO[0].MPSversion[1] = CONFIG_REV_MPS_after;
	}
	else
	{
		//Device_Info.MPS_INFO[0].Type = 1;//GPU_MPS;
		uDevice_Info.MPS_INFO[0].MPSversion[0] = CONFIG_REV_MPS_before>>8;
		uDevice_Info.MPS_INFO[0].MPSversion[1] = CONFIG_REV_MPS_before;
	}

#endif
	GPU_FW_OFF();
	CLEAR_MASK(u8RTM_EVENT, stop_smbus);
}
BYTE MPS_Update_Write(void)
{
	BYTE index = 0;
	BYTE Protocol;
	BYTE cmd;
	WORD Var;
	BYTE retry_W = 0;
	MPS_update *Update_Table;
	BYTE Table_Size, Table_Index;
	Table_Index = Get_MPS_Table_Index();
	Update_Table = MPS_GPU_All_Table[Table_Index];
	Table_Size = MPS_GPU_All_Table_Size[Table_Index];

	do
	{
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

		if (bRWSMBus(Charger_SMBusCh, Protocol, 0x20, cmd, &Var, 1)) //Write into FW register
		{
			index++; //Pass
		}
		else //Fail
		{
			if (index==0) //if first cmd is fail
			{
				index = Table_Size; // Ignore other cmd and send 15 and 16 cmd directly to re-store date
			}
			else
			{
				retry_W++;
				Delay1MS(2);

				if (retry_W == 10) // Retry 10 times
				{
					retry_W=0;

					do
					{
						if (bRWSMBus(Charger_SMBusCh, SMbusSBC, 0x20, 0x16, 0xFF, 1)) //Re-store data
						{
							Delay1MS(2);
							return (1); //Jump out to update FW date again
						}
						else // if 16 cmd fail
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

	bRWSMBus(Charger_SMBusCh, SMbusSBC, 0x20, 0x15, 0xFF, 0);
	DelayXms(200); // Delay 200ms for 16 cmd by IC vender suggest
	bRWSMBus(Charger_SMBusCh, SMbusSBC, 0x20, 0x16, 0xFF, 1);
	Delay1MS(2);
	return (0);
}
BYTE MPS_Update_Read(void)
{
	BYTE index = 0;
	BYTE Protocol;
	BYTE cmd;
	WORD Var;
	WORD Var_readback;
	BYTE retry_R=0;
	MPS_update *Update_Table;
	BYTE Table_Size, Table_Index;
	Table_Index = Get_MPS_Table_Index();
	Update_Table = MPS_GPU_All_Table[Table_Index];
	Table_Size = MPS_GPU_All_Table_Size[Table_Index];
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

		bRWSMBus(Charger_SMBusCh, Protocol, 0x20, cmd, &Var_readback, 1); //Read back FW date to compare whether the date of cmd table is consistent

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

void MPS_Manual_Compare(void)
{
	BYTE index = 0;
	BYTE Protocol;
	BYTE cmd;
	BYTE bResult = 0;
	WORD Var;
	WORD Var_readback;
	MPS_update *Update_Table;
	BYTE Table_Size, Table_Index;

	if (IS_MASK_SET(MPS_FW_COMPARE_FLAG, MPS_FW_CMP_START) && (SystemIsS0))
	{
		MPS_FW_COMPARE_FLAG = 0;
		Table_Index = Get_MPS_Table_Index();

		if (Table_Index == 0xFF)		// Early return for no found MPS table index or no support Board_ID
		{
			MPS_RamDebug(0x99);
			MPS_RamDebug(0x0E);
			return;
		}

		Update_Table = MPS_GPU_All_Table[Table_Index];
		Table_Size = MPS_GPU_All_Table_Size[Table_Index];
		SET_MASK(u8RTM_EVENT, stop_smbus);//Avoid SMbus cmd overlap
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

			bRWSMBus(Charger_SMBusCh, Protocol, 0x20, cmd, &Var_readback, 1); //Read back FW date to compare whether the date of cmd table is consistent

			if (Var_readback == Var)
			{
				bResult++;	// Pass
			}
			else // Fail
			{
				MPS_RamDebug(0xEE);
				MPS_RamDebug(cmd);
				MPS_RamDebug(Var);
				MPS_RamDebug(Var >> 8);
				MPS_RamDebug(Var_readback);
				MPS_RamDebug(Var_readback >> 8);
			}

			index++;
		}
		while (index < Table_Size); // Confirm the date is correct

		GPU_FW_OFF();
		CLEAR_MASK(u8RTM_EVENT, stop_smbus);
		SET_MASK(MPS_FW_COMPARE_FLAG, MPS_FW_CMP_DONE);

		if (bResult == Table_Size)
		{
			SET_MASK(MPS_FW_COMPARE_FLAG, MPS_FW_CMP_PASS);
		}
		else
		{
			SET_MASK(MPS_FW_COMPARE_FLAG, MPS_FW_CMP_FAIL);
		}
	}
}

void MPS_GPU_Handler(void)
{
	MPS_Manual_Compare();
}

void MPS_GPU_Sx_to_S0_init(void)
{
	MPS_Update_Function();
}

#endif

