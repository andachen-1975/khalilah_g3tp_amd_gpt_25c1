/*
 * TITLE: OEM_MMB.C - ??? function code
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

/*
 * Local Parameter Process Definition
 */
#define DEBUG_EC_IR		FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_IR)
#define ECIR_RamDebug(x)	RamDebug(x)
#else
#define ECIR_RamDebug(x)   	{}
#endif

/*
 * SMSC/ Ti TMP007
 */
const sThermalInitTablt TI_TMP007[]=
{
	{Ti_Reg_S0    ,0x3321,   1       },
	{Ti_Reg_A1    ,0x0105,   1       },
	{Ti_Reg_A2    ,0xFF9B,   1       },
	{Ti_Reg_B0    ,0xFF3A,   1       },
	{Ti_Reg_B1    ,0xFF72,   1       },
	{Ti_Reg_B2    ,0x0553,   1       },
	{Ti_Reg_C2    ,0x0000,   1       },
	{Ti_Reg_TC0   ,0x0060,   1       },
	{Ti_Reg_TC1   ,0x0000,   1       },
};

/*
 * Ti Thermal IC Initialize
 */
UINT8 InitThermalChip_TI_TMP007(void)
{
	UINT8 initOK;
	initOK=0x00;    /* pre-set */

	if (u8Thermal_Tbl_Index<(sizeof(TI_TMP007)/sizeof(sThermalInitTablt)))
	{
		if (TI_TMP007[u8Thermal_Tbl_Index].R_Or_W == 0x01)
		{
			ECBTemp1 = TI_TMP007[u8Thermal_Tbl_Index].value>>8;		/* low byte */
			ECBTemp2 = TI_TMP007[u8Thermal_Tbl_Index].value&0xFF;	/* high byte */

			if (bRWSMBus(ThermalSMBusChannel, SMbusWW,
						 IRThermalAddr, TI_TMP007[u8Thermal_Tbl_Index].cmd, &ECBTemp1, 0))
			{
				u8Thermal_Tbl_Index++;
			}
			else
			{
				initOK = 0x01;
				return (initOK);
			}
		}
		else
		{
			u8Thermal_Tbl_Index++;
		}
	}
	else
	{
		initOK = 0x01;
		SET_MASK(u8Thermal_Flag,ThermalInitOK);
	}

	return (initOK);
}

/*
 * Reading thermal Chip ID
 */
UINT8 ReadIRThermalID(void)
{
#if (TEMP_SENSOR_SUPPORT)
	UINT8 temp[2];
	UINT8 counter;
	UINT8 WRDATA = 0x80;
	UINT8 RDDATA[6];

	/* for IR sensor init use!! */
	/* Enable SMBus interface 2 */
	Set_EC_SMB_MODE(ThermalSMBusChannel,ALT);
	DelayXms(5);
	u8Thermal_Tbl_Index = 0x00;
	u8Thermal_Id = 0x00;
//	u8Thermal_Pid = 0x00;

	for (counter = 0x00; counter<3; counter++)
	{
		/* re-try three times */

		if (bRWSMBus(ThermalSMBusChannel, SMbusRW, IRThermalAddr, TiManifactorID, &temp[0], 0))
		{
			/* Check TI_TMP007 */
			u8Thermal_Id = temp[1];
			break;
		}
		else if (I2CCompatibleWrite2Read(SMbusCh2,0x20,1,&WRDATA,6,&RDDATA[0]))
		{
			/* Check Oti IR Chip */
			u8Thermal_Id = 90;
			break;
		}
	}

	if (u8Thermal_Id==0x49)
	{
		for (counter = 0x00; counter<3; counter++)
		{
			/* re-try three times */
			if (bRWSMBus(ThermalSMBusChannel, SMbusRW, IRThermalAddr, TiDeviceID, &temp[0], 0))
			{
				//u8Thermal_Pid =  temp[1];
				break;
			}
		}
	}
	else if (u8Thermal_Id==90)
	{
	}
	else
	{
		u8Thermal_Id = 55;
	}

#endif
	return 1;
}

/*
 * Initial thermal Chip for H/W function action
 */
UINT8 InitThermalChip(void)
{
#if (TEMP_SENSOR_SUPPORT)
	UINT8 initOK = 0x00;

	if (u8Thermal_Id == 0x49)
	{
		/* enable for SuperHero */
		initOK = InitThermalChip_TI_TMP007();
	}

#if (IR_SENSOR_SUPPORT && (IR_SENSOR_TYPE == OST_IR_SENSOR))
	else if (u8Thermal_Id == 90)
	{
		initOK = Oem_OtiIRInit();
	}

#endif
	else
	{
		initOK = 1;
	}

	/* Thermal Init OK. */
	return (initOK);
#else
	//	SET_MASK(u8Thermal_Flag,ThermalInitOK);
	/* Thermal Init OK. */
	return (1);
#endif
}

#ifdef Support_IR_Thml
const UINT8 IrString[] =
{
	0xA0,0xA0
};

#define IrSensor_Smb_ch 	SMbusCh2
#define IrSensor_Smb_Addr 	0x18

#define ADDW 				0x18
#define ADDR 				0x19

#define U0     				64357
#define M      				172
#define PTAT25 				13337
#define nTemperatures 		26

const UINT8 Temperatures[nTemperatures] = {
		10,12,14,16,18,20,22,24,26,28,30,32,34,
		36,38,40,42,44,46,48,50,52,54,56,58,60};

const UINT32 Counts[nTemperatures] = {
		6094453,6160067,6226982,6295215,6364782,
		6435700,6507985,6581656,6656728,6733218,
		6811144,6890523,6971372,7053709,7137551,
		7222915,7309820,7398283,7488321,7579954,
		7673198,7768072,7864595,7962784,8062657,8164234};

UINT8 readByte(UINT8 add);
UINT32 GetTobj(UINT32 valobj, UINT32 valamb);
UINT32 GetTamb(UINT32 val);
UINT32 Interpolate(UINT32 val, UINT8 invert);

void ir_main(void)
{
	UINT32 r1 = 0;
	UINT32 r2 = 0;
	UINT32 r3 = 0;
	UINT32 r3a = 0;
	UINT32 r4 = 0;

	bRWSMBus(IrSensor_Smb_ch,SMbusWB,0x00,0x04,00,0);
	Delay1MS(1);
	r1 = readByte(1);
	r2 = readByte(2);
	r3 = readByte(3);
	r3a = r3;
	r4 = readByte(4);
	r1 = r1 << 9;
	r2 = r2 << 1;
	r3 = r3 >> 7;
	r3a = (r3a & 0x7F) << 8;
	tobj = r1 | r2 | r3;
	tamb = r3a | r4;
	getTamb = GetTamb(tamb) - 27315;
	getTobj = GetTobj(tobj,tamb) - 27315;
	mbyte = (getTobj >> 8) & 0xFF;
	lbyte = getTobj & 0xFF;
}

void writeByte(UINT8 add, UINT8 dat)
{
	bRWSMBus(IrSensor_Smb_ch,SMbusWB,IrSensor_Smb_Addr,add,&dat,0);
}

UINT8 readByte(UINT8 add)
{
	UINT8 a = 0x00;

	if (!bRWSMBus(IrSensor_Smb_ch,SMbusRB,IrSensor_Smb_Addr,add,&a,0));
	{
		SysRamDebug(add);
	}
	return a;
}

UINT32 GetTobj(UINT32 valobj, UINT32 valamb)
{
	UINT32 valobj_corr;
	UINT32 getTa;
	UINT32 getInterpolate1;

	getTa=GetTamb(valamb);
	getInterpolate1 = Interpolate(getTa, 0);
	valobj_corr = valobj*100 - U0*100 + getInterpolate1;
	return Interpolate(valobj_corr, 1);
}

UINT32 GetTamb(UINT32 val)
{
	return (2500 + 27315 + (val - PTAT25) * 100 / M);
}

UINT32 Interpolate(UINT32 val, UINT8 invert)
{
	UINT32 val_high, val_low, result_high, result_low;
	UINT8 ival;
	ival = nTemperatures-2;

	while (ival)
	{
		if (invert != 1)
		{
			val_low = 27315+Temperatures[ival]*100;
			val_high = 27315+Temperatures[ival+1]*100;
			result_low = Counts[ival];
			result_high = Counts[ival+1];
		}
		else
		{
			val_low = Counts[ival];
			val_high = Counts[ival+1];
			result_low = 27315+Temperatures[ival]*100;
			result_high = 27315+Temperatures[ival+1]*100;
		}

		if (val_low <= val && val < val_high)
		{
			/* weighted mean or linear interpolation */
			return (result_low + (val - val_low) * (result_high - result_low) / (val_high - val_low));
		}

		ival--;
	}

	return 0;
}

#endif
