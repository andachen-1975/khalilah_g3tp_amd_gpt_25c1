/*
 * TITLE: OEM_SMBUS.H - OEM_SMBUS.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_SMBUS_H
#define OEM_SMBUS_H

/*-----------------------------------------------------------------------------
 * Parameter & Label Process Definition
 *---------------------------------------------------------------------------*/
#define TotalSMBusChannel   4
#define ACK_Done            0x33
#define ACK_Error           0x44
#define ACK_Start           0xFF

#define SMbusQ              0x00    // Quick command
#define SMbusSRB            0x04    // Send Byte command and Receive Byte command
#define SMbusRWB            0x08    // Read byte command Write byte command
#define SMbusRWW            0x0C    // Read word command Write word command
#define SMbusRWBB           0x14    // Read block command Write block command



#define Cmd_Quick           0x00
#define Cmd_SendByte        0x01
#define Cmd_RecvByte        0x02
#define Cmd_ReadByte        0x03
#define Cmd_WriteByte       0x04
#define Cmd_ReadWord        0x05
#define Cmd_WriteWord       0x06
#define Cmd_ReadBlock       0x07
#define Cmd_WriteBlock      0x08
#define Cmd_I2cCompatible   0x09

typedef struct _i2c_command_set
{
	UINT8    		cmdidx;
	UINT8           address;
	UINT8           wr_len;
	UINT8           rd_len;
	UINT8           *wr_data;
	UINT8           *rd_data;
	FUNCT_PTR_V_B   result_func;
} i2c_command_set;


typedef struct RSmbusStruct
{
	UINT8    cmdidx;
	UINT8    protocol;
	UINT8    address;
	UINT8    cmd;
	UINT8   *smbdata;
	FUNCT_PTR_V_B   result_func;

} smb_command_set;


#if 0


enum smb_ch0_dev
{
	smb0_battery0 = 0,
	smb0_charger0,


	smb0_dev_all,
};

enum smb_ch1_dev
{
	smb1_thermal_ic0 = 0,
	smb1_thermal_ic1,


	smb1_dev_all,
};

enum smb_ch2_dev
{
	smb2_ic0 = 0,
	smb2_ic1,


	smb2_dev_all,
};

enum smb_ch3_dev
{
	smb3_ic0 = 0,
	smb3_ic1,


	smb3_dev_all,
};


typedef struct _cmd_quene
{
	UINT8           front;
	UINT8           rear;
	UINT8			isExecuting[8];
	UINT8			cancelFlag[8];
	UINT8           commands[100];
} cmd_quene;

cmd_quene smb_ch0_quene;
cmd_quene smb_ch1_quene;
cmd_quene smb_ch2_quene;
cmd_quene smb_ch3_quene;



/*-----------------------------------------------------------------------------
 * Data Structure Prototype
 *---------------------------------------------------------------------------*/





const sRSmbusStruct code _SMB_BAT0_INIT_TBL[] =
{
	{Cmd_ReadWord, C_DVOLT, (UINT8 *) &u16BAT1_DCap	, Hook_Null   },
	{Cmd_ReadWord, C_FCCAP, (UINT8 *) &u16BAT1_FCC	, Hook_Null   },

};


const sRSmbusStruct code _SMB_CHG0_INIT_TBL[] =
{
	{Cmd_ReadWord, C_DVOLT, (UINT8 *) &u16BAT1_DCap	, Hook_Null   },
	{Cmd_ReadWord, C_FCCAP, (UINT8 *) &u16BAT1_FCC	, Hook_Null    },

};

const sRSmbusStruct code _SMB_CHG0_POLLING_TBL[] =
{
	{Cmd_ReadWord, C_DVOLT, (UINT8 *) &u16BAT1_DCap	, Hook_Null   },
	{Cmd_ReadWord, C_FCCAP, (UINT8 *) &u16BAT1_FCC	, Hook_Null    },
};

const sRSmbusStruct code _SMB_BAT0_POLLING_TBL[] =
{
	{Cmd_ReadWord, C_DVOLT, (UINT8 *) &u16BAT1_DCap	, Hook_Null   },
	{Cmd_ReadWord, C_FCCAP, (UINT8 *) &u16BAT1_FCC	, Hook_Null    },

};


const sRSmbusStruct code _SMB_THML0_INIT_TBL[] =
{
	{Cmd_ReadWord, C_DVOLT, (UINT8 *) &u16BAT1_DCap	, Hook_Null   },
	{Cmd_ReadWord, C_FCCAP, (UINT8 *) &u16BAT1_FCC	, Hook_Null    },

};
const sRSmbusStruct code _SMB_THML0_POLLING_TBL[] =
{
	{Cmd_ReadWord, C_DVOLT, (UINT8 *) &u16BAT1_DCap	, Hook_Null   },
	{Cmd_ReadWord, C_FCCAP, (UINT8 *) &u16BAT1_FCC	, Hook_Null    },

};


const sRSmbusStruct code _SMB_PD0_INIT_TBL[] =
{
	{Cmd_ReadWord, C_DVOLT, (UINT8 *) &u16BAT1_DCap	, Hook_Null   },
	{Cmd_ReadWord, C_FCCAP, (UINT8 *) &u16BAT1_FCC	, Hook_Null    },
};

const sRSmbusStruct code _SMB_PD0_POLLING_TBL[] =
{
	{Cmd_ReadWord, C_DVOLT, (UINT8 *) &u16BAT1_DCap	, Hook_Null   },
	{Cmd_ReadWord, C_FCCAP, (UINT8 *) &u16BAT1_FCC	, Hook_Null    },
};

#endif


typedef struct _SMBUS_COMMAND_SET
{
	UINT8           protocol;
	UINT8           address;
	UINT8           cmd;
	UINT8           *smbdata;
	UINT8           Conditionflag;
	UINT8           *ConditionVar;
	FUNCT_PTR_V_V   hookfunc;
	FUNCT_PTR_V_V   errorfunc;
	UINT8           Bcunt;
} SMBUS_COMMAND_SET;

typedef struct _I2C_COMMAND_SET
{
	UINT16          WrLen;
	UINT16          RdLen;
	FUNCT_PTR_V_V   hookfunc;
} I2C_COMMAND_SET;


typedef struct _SMBUS_CENTER_CONTROL
{
	UINT8           *index;
	UINT8           *timeout;
	UINT8           *bytecount;
	UINT8           *inusing;
	UINT8           *tablesize;
	UINT8           *serviceflag;
	FUNCT_PTR_V_V   servicefunc;
} SMBUS_CENTER_CONTROL;

typedef struct _THERMISTORTBL
{
	UINT8 	        Level;
	UINT8 	        TFanOn;
	UINT8 	        TFanOff;
} THERMISTORTBL;

extern const SMBUS_CENTER_CONTROL SMBUS_CTRL_TBL[];
extern const SMBUS_COMMAND_SET SMBUS_CH1_TBL[];
extern const SMBUS_COMMAND_SET SMBUS_CH2_TBL[];
extern const SMBUS_COMMAND_SET SMBUS_CH3_TBL[];
extern const SMBUS_COMMAND_SET SMBUS_CH4_TBL[];

extern const I2C_COMMAND_SET I2C_CH1_TBL[];
extern const I2C_COMMAND_SET I2C_CH2_TBL[];
extern const I2C_COMMAND_SET I2C_CH3_TBL[];
extern const I2C_COMMAND_SET I2C_CH4_TBL[];

/*-----------------------------------------------------------------------------
 * External Calling Prototype
 *---------------------------------------------------------------------------*/
extern void PollSMBusSendByte(UINT8 Channel, UINT8 Addr, UINT8 cmd);
extern void PollSMBusReceiveByte(UINT8 Channel, UINT8 Addr);
extern void PollReadSMBusByte(UINT8 Channel, UINT8 Addr, UINT8 Comd);
extern void PollWriteSMBusByte(UINT8 Channel, UINT8 Addr, UINT8 Comd, UINT8 data1);
extern void PollReadSMBusWord(UINT8 Channel, UINT8 Addr, UINT8 Comd);
extern void PollWriteSMBusWord(UINT8 Channel, UINT8 Addr, UINT8 Comd, UINT8 data1, UINT8 data2);
extern void PollReadSMBusBlock(UINT8 Channel, UINT8 Addr, UINT8 Comd);
extern void PollWriteSMBusBlock(UINT8 Channel, UINT8 Addr, UINT8 Comd, UINT8 ByteCunt);
extern void InitSMBus(void);
extern void service_smbus1(void);
extern void service_smbus2(void);
extern void service_smbus3(void);
extern void service_smbus4(void) ;
extern void ClearSMBus2Variables(void);
extern void CheckSMBusTableSize(void);
extern void service_smbus(void);
extern void SMBusCenterSelection(UINT8 channel);
extern void SMBusCenter(void);
extern void WatiSMBusCHxFree(UINT8 channel);
extern void InitSMBusChannel4(void);
extern UINT8 CheckSMBusNeedService(void);
extern void Hook_GetSMBusReadBlockByteCount(UINT8 rblk_bc);

extern void Hook_PollThermal(void);
extern void Error_PollThermal(void);
extern void PollRwI2cCompatible(UINT8 Channel, UINT8 Addr, UINT8 wrlen, UINT8 rdlen, UINT8* u8_wr_buf, UINT8* rdbuf);

extern void WaitSMBusCHxFree(BYTE channel);
extern void Hook_GetSMBusReadBlockByteCount(UINT8 rblk_bc);

#ifdef SMCLK2_PIN_SEL_SUPPORT
	extern void Init_SMBus2Ex(void);
#endif

#ifdef HP_SMARTAMP
	extern void CheckMCLKSetAMP(void);
#endif

#endif	/* OEM_SMBUS_H */
