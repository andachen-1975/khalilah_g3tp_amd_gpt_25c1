/*-----------------------------------------------------------------------------
 * TITLE: OEM_ANX74XX.C
 *
 * Author :
 *
 * The file allows to insert assembly code.
 *---------------------------------------------------------------------------*/
/* Include all header file */
#include "..\include.h"
#include "oem_include.h"

/*-----------------------------------------------------------------------------
 * Local Parameter Process Definition
 *---------------------------------------------------------------------------*/
#define DEBUG_ANX74XX                	FALSE

/*-----------------------------------------------------------------------------
 * Depends on parameter definition
 *---------------------------------------------------------------------------*/
#if (DEBUG_ANX74XX)
	#define Anx74xxRamDebug(x)          RamDebug(x)
#else
	#define Anx74xxRamDebug(x)          {}
#endif

const ANX74XX_FW Anx74XX_Reg_Tbl[] =
{
	{ANX74XX_ENTER,   	0xA2,   0x7E,   0xC6},
	{0x01,      		0x1C,   0x15,	0x00},
	{0x02,      		0x1D,   0x01,	0x00},
	{0x03,      		0x1E,   0x20,	0x00},
	{0x04,      		0x1F,   0x93,	0x00},
	{0x05,      		0x20,   0x34,	0x00},
	{0x06,      		0x21,   0x63,	0x00},
	{0x07,      		0x22,   0x48,	0x00},
	{0x08,      		0x23,   0x93,	0x00},
	{0x09,      		0x24,   0x5C,	0x00},
	{0x0A,      		0x25,   0x93,	0x00},
	{0x0B,      		0x26,   0x22,	0x00},
	{0x0c,      		0x27,   0xFE,	0x00},
	{0x0D,      		0x28,   0x36,	0x00},
	{0x0E,      		0x29,   0xFE,	0x00},
	{0x0F,      		0x2A,   0x4A,	0x00},
	{0x10,      		0x2B,   0xFE,	0x00},
	{0x11,      		0x2C,   0x5E,	0x00},
	{0x12,      		0x2D,   0xFE,	0x00},
	{0x13,      		0x2E,   0x24,	0x00},
	{0x14,      		0x2F,   0x50,	0x00},
	{0x15,      		0x30,   0x38,	0x00},
	{0x16,      		0x31,   0x50,	0x00},
	{0x17,      		0x32,   0x4C,	0x00},
	{0x18,      		0x33,   0x50,	0x00},
	{0x19,      		0x34,   0x60,	0x00},
	{0x1A,      		0x35,   0x50,	0x00},
	{0x1B,      		0x36,   0x21,	0x00},
	{0x1C,      		0x37,   0x2E,	0x00},
	{0x1D,      		0x38,   0x35,	0x00},
	{0x1E,      		0x39,   0x2E,	0x00},
	{0x1F,      		0x3A,   0x49,	0x00},
	{0x20,      		0x3B,   0x2E,	0x00},
	{0x21,      		0x3C,   0x5D,	0x00},
	{0x22,      		0x3D,   0x2E,	0x00},
	{ANX74XX_EXIT,      0x00,   0x00,   0x00},
};

void Anx74xxManager(void)		// NEED TO CHECK
{
	if (IS_MASK_SET(u8Event_Status,bit_anx74xx_rd))
	{
		CLEAR_MASK(u8Event_Status,bit_anx74xx_rd);
		Anx74xxReadEqSetting();
	}

	if (IS_MASK_SET(u8Event_Status,bit_anx74xx_wr))
	{
		CLEAR_MASK(u8Event_Status,bit_anx74xx_wr);
		Anx74xxWriteEqSetting();
	}
}

void Anx74xxReadEqSetting(void)
{
	//	IO_ANX748XX_I2C_ON();
	u8Anx74xx_Cmd=ANX74XX_CMD_READ;
	u8Amx7484_Index=0;
	u8Anx74xx_Fail_Times=0;
	ANX74XX_DATA[0] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_cmd;
	ANX74XX_DATA[1] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_addr;
	ANX74XX_DATA[2] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data0;
	ANX74XX_DATA[3] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data1;
	SET_MASK(u8SMBus3_Flag2,F_ANX74XX_OP1);
	Anx74xxRamDebug(0x50);
}

void Anx74xxWriteEqSetting(void)
{
	//	IO_ANX748XX_I2C_ON();
	u8Anx74xx_Cmd=ANX74XX_CMD_WRITE;
	u8Anx74xx_Fail_Times=0;
	u8Amx7484_Index=0;
	ANX74XX_DATA[0] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_cmd;
	ANX74XX_DATA[1] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_addr;
	ANX74XX_DATA[2] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data0;
	ANX74XX_DATA[3] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data1;
	SET_MASK(u8SMBus3_Flag2,F_ANX74XX_OP1);
	Anx74xxRamDebug(0x58);
}

void Anx74xxOpMode1_OK(void)
{
	SET_MASK(u8SMBus3_Flag2,F_ANX74XX_OP2);
	Anx74xxRamDebug(0x51);
}

void Anx74xxOpMode2_OK(void)
{
	SET_MASK(u8SMBus3_Flag2,F_ANX74XX_OP3);
	Anx74xxRamDebug(0x52);
}

void Anx74xxOpMode3_OK(void)
{
	switch (ANX74XX_DATA[0])
	{
	case ANX74XX_ENTER :
		u8Amx7484_Index++;

		if (u8Amx7484_Index == Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_cmd)
		{
			switch (u8Anx74xx_Cmd)
			{
			case ANX74XX_CMD_READ :
				ANX74XX_DATA[1] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_addr;
				ANX74XX_DATA[2] = ANX74XX_CMD_READ;
				SET_MASK(u8SMBus3_Flag3,F_ANX74XX_RD1);
				Anx74xxRamDebug(0x53);
				break;

			case ANX74XX_CMD_WRITE :
				ANX74XX_DATA[1] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data0;
				ANX74XX_DATA[2] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_addr;
				ANX74XX_DATA[3] = ANX74XX_CMD_WRITE;
				SET_MASK(u8SMBus3_Flag2,F_ANX74XX_WR1);
				Anx74xxRamDebug(0x54);
				break;
			}
		}

		break;

	case ANX74XX_EXIT :
		ANX74XX_DATA[0]=ANX74XX_IDLE;
		//IO_ANX74XX_I2C_OFF();
		break;
	}
}

void Anx74xxWriteMode1_OK(void)
{
	SET_MASK(u8SMBus3_Flag2,F_ANX74XX_WR2);
	Anx74xxRamDebug(0x55);
}

void Anx74xxWriteMode2_OK(void)
{
	SET_MASK(u8SMBus3_Flag2,F_ANX74XX_WR3);
	Anx74xxRamDebug(0x56);
}

void Anx74xxWriteMode3_OK(void)
{
	u8Amx7484_Index++;
	ANX74XX_DATA[0] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_cmd;

	switch (ANX74XX_DATA[0])
	{
	default:
		if (u8Amx7484_Index == ANX74XX_DATA[0])
		{
			ANX74XX_DATA[1] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data0;
			ANX74XX_DATA[2] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_addr;
			ANX74XX_DATA[3] = ANX74XX_CMD_WRITE;
			SET_MASK(u8SMBus3_Flag2,F_ANX74XX_WR1);
			Anx74xxRamDebug(0x57);
		}

		break;

	case ANX74XX_EXIT:
		ANX74XX_DATA[1] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_addr;
		ANX74XX_DATA[2] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data0;
		ANX74XX_DATA[3] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data1;
		SET_MASK(u8SMBus3_Flag2,F_ANX74XX_OP1);
		Anx74xxRamDebug(0x5F);
		break;
	}
}

void Anx74xxReadMode1_OK(void)
{
	SET_MASK(u8SMBus3_Flag3,F_ANX74XX_RD2);
	Anx74xxRamDebug(0x59);
}

void Anx74xxReadMode2_OK(void)
{
	SET_MASK(u8SMBus3_Flag3,F_ANX74XX_RD3);
	Anx74xxRamDebug(0x5A);
}

void Anx74xxReadMode3_OK(void)
{
	if (Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data0!=ANX74XX_DATA[3])
	{
		u8Anx74xx_Fail_Times++;
	}

	u8Amx7484_Index++;
	ANX74XX_DATA[0] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_cmd;

	switch (ANX74XX_DATA[0])
	{
	default:
		if (ANX74XX_DATA[0] == u8Amx7484_Index)
		{
			ANX74XX_DATA[1] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_addr;
			ANX74XX_DATA[2] = ANX74XX_CMD_READ;
			SET_MASK(u8SMBus3_Flag3,F_ANX74XX_RD1);
			Anx74xxRamDebug(0x5B);
		}

		break;

	case ANX74XX_EXIT:
		ANX74XX_DATA[1] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_addr;
		ANX74XX_DATA[2] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data0;
		ANX74XX_DATA[3] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data1;
		SET_MASK(u8SMBus3_Flag2,F_ANX74XX_OP1);
		Anx74xxRamDebug(0x5F);
		break;
	}
}

void Anx74xxOpMode_Fail(void)
{
	Anx74xxRamDebug(0x5C);
	u8Anx74xx_Fail_Times++;
}

void Anx74xxWriteMode_Fail(void)
{
	Anx74xxRamDebug(0x5D);
	u8Anx74xx_Fail_Times++;
	//	ANX74XX_DATA[0]=ANX74XX_EXIT;
	//	ANX74XX_DATA[1]=0x00;
	//	ANX74XX_DATA[2]=0x00;
	//	ANX74XX_DATA[3]=0x00;
	//	SET_MASK(u8SMBus3_Flag2,F_ANX74XX_OP1);
}

void Anx74xxReadMode_Fail(void)
{
	Anx74xxRamDebug(0x5E);
	u8Anx74xx_Fail_Times++;
	//	ANX74XX_DATA[0]=ANX74XX_EXIT;
	//	ANX74XX_DATA[1]=0x00;
	//	ANX74XX_DATA[2]=0x00;
	//	ANX74XX_DATA[3]=0x00;
	//	SET_MASK(u8SMBus3_Flag2,F_ANX74XX_OP1);
}