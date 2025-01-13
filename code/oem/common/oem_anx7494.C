/*
 * TITLE: OEMANX7494.C - HDMI ic control routine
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
#include "oem_anx7494.h"


#define MPS_RamDebug(x)			RamDebug(x)

#ifdef HDMI_Retimer_FW_UPDATE
const ANX7494_update ANX7974_G7J[] =
{
	//Reg,	Value,	ef_addr		  default
#if (PROJECT_PLATFORM == OMEN_G3V)
	{0xAE,	0x63,	0x14},		// 0x66
#elif (PROJECT_PLATFORM == OMEN_G3TP)
	{0xAE,	0x62,	0x14},		// 0x66
#else
#if 1
	{0xAE,	0x63,	0x14},		// 0x66
	{0x63,	0xB8,	0x15},		// 0x00
	{0x64,	0xBF,	0x16},		// 0x80
#else
	{0x00,	0x00,	0x14},		// 0x66
	{0x00,	0x00,	0x15},		// 0x00
	{0x00,	0x00,	0x16},		// 0x80
	//{0xAE,	0x66,	0x14},		// 0x66
	//{0x63,	0x00,	0x15},		// 0x00
	//{0x64,	0x80,	0x16},		// 0x80
#endif
#endif
};

const ANX7494_update_key ANX7974_KEY_G7J[] =
{
	{0xEE,	0xC6},		// Key3
	{0xEF,	0x7E},		// key2
	{0xF0,	0xA2},		// key1
};

const ANX7494_update_key ANX7974_DATA_G7J[] =
{
	{0xEA,	0x00},		// efuse high byte, load as register offset addr
	{0xE9,	0x00},		// efuse low  byte, load as register value
	{0xED,	0x00},		// config efuse address
};

const ANX7494_update_key ANX7974_EFUSE_EN_G7J[] =
{
	{0xE8,	0x74},		// clear flag, HW_EF_TMRF = 0b01.
	{0xE8,	0x05},		// enable efuse program
};

const ANX7494_update_key ANX7974_EFUSE_RD_G7J[] =
{
	{0xE8,	0x74},		// clear flag, HW_EF_TMRF = 0b01.
	{0xE8,	0x06},		// enable efuse Read
};


UINT8 ANX_Verfiy_Data(BYTE vReg, BYTE vDat)
{
	UINT8 u8Temp=0;
	UINT8 i=0;
	u8ANX_Err_Cnt = 0;

	for (i=0; i<5; i++)
	{
		if (bRWSMBus(ANX_SMBusCh, SMbusRB, ANX7494_Addr, vReg, &u8Temp, SMBus_NoPEC))
		{
			if (vDat == u8Temp)
			{
				u8ANX_STA = ANX_STA_init;
				return 1;
			}
			else
			{
				u8ANX_STA = ANX_WR_DATA_Fail;
				return 0;
			}
		}
		else
		{
			if (++u8ANX_Err_Cnt >= 3)
			{
				u8ANX_STA = ANX_SMBUS_Fail;
				return 0;
			}
		}
	}

	return 0;
}


void ANX_Init(void)
{
	u8ANX_STA = ANX_STA_init;
	u8ANX_DATA_STA = 0;
	u8ANX_Delay = 0;
	u8ANX_Step = ANX_PWR_ON_STEP;
}

void ANX_Update_Function(void)
{
	UINT8 BTemp=0;
	UINT8 DataSize;
	UINT8 DataSize_2;
	//UINT8 i=0;
#if 0

	if (u8ANX_Delay)
	{
		u8ANX_Delay--;
		return;
	}

#endif

	while ((u8ANX_Step != ANX_PASS_STEP) && (u8ANX_Step != ANX_FAIL_STEP))
	{
		switch (u8ANX_Step)
		{
		case ANX_PWR_ON_STEP: // PWR to Read write
			HDMI_PWR_ON();
			//u8ANX_Delay = 40; // 30ms
			DelayXms(35);
			u8ANX_Step=ANX_READ_STEP;
			u8ANX_STA=ANX_STA_init;
			MPS_RamDebug(0XC1);
			break;

		case ANX_READ_STEP: // Read data to check
			DataSize = sizeof(ANX7974_G7J)/sizeof(ANX7494_update);
			u8ANX_Cnt = 0;
			u8ANX_Err_Cnt = 0;

			while (u8ANX_Cnt < DataSize) // Confirm the update is complete
			{
				if (ANX_Verfiy_Data(ANX7974_G7J[u8ANX_Cnt].Reg, ANX7974_G7J[u8ANX_Cnt].Value))
				{
					SET_MASK(u8ANX_DATA_STA, BIT(u8ANX_Cnt));
				}
				else
				{
					if (u8ANX_STA == ANX_SMBUS_Fail)
					{
						break;
					}
				}

				u8ANX_Cnt++;
			}

			// check date
			if (u8ANX_STA == ANX_SMBUS_Fail)
			{
				MPS_RamDebug(0XCA);
				u8ANX_Step = ANX_PWR_OFF_STEP;
			}
			else
			{
				if (u8ANX_DATA_STA == ANX_DATA_DONE)
				{
					MPS_RamDebug(0XC2);
					u8ANX_STA = ANX_STA_Ready;
					u8ANX_Step = ANX_PWR_OFF_STEP;
				}
				else
				{
					MPS_RamDebug(0XC3);
					MPS_RamDebug(u8ANX_DATA_STA);
					u8ANX_Step = ANX_UPDATE_INIT;
				}
			}

			break;

		case ANX_UPDATE_INIT:
			MPS_RamDebug(0XC4);
			u8ANX_Step=ANX_UPDATE_STEP;
			u8ANX_STA=ANX_STA_init;
			DataSize = sizeof(ANX7974_G7J)/sizeof(ANX7494_update);
			u8ANX_Cnt = 0;
			break;

		case ANX_UPDATE_STEP:	// Update date
			while (u8ANX_Cnt < DataSize) // Confirm the update is complete
			{
				// Set Key for Update
				DataSize_2 = sizeof(ANX7974_KEY_G7J)/sizeof(ANX7494_update_key);

				for (u8ANX_Cnt2=0; u8ANX_Cnt2 < DataSize_2; u8ANX_Cnt2++) // Confirm the update is complete
				{
					BTemp = ANX7974_KEY_G7J[u8ANX_Cnt2].Value;
					bRWSMBus(ANX_SMBusCh, SMbusWB, ANX7494_Addr, ANX7974_KEY_G7J[u8ANX_Cnt2].Reg, &BTemp, SMBus_NoPEC);
				}

				// Write Update data
				BTemp = ANX7974_G7J[u8ANX_Cnt].Reg;
				bRWSMBus(ANX_SMBusCh, SMbusWB, ANX7494_Addr, ANX7974_DATA_G7J[0].Reg, &BTemp, SMBus_NoPEC);
				BTemp = ANX7974_G7J[u8ANX_Cnt].Value;
				bRWSMBus(ANX_SMBusCh, SMbusWB, ANX7494_Addr, ANX7974_DATA_G7J[1].Reg, &BTemp, SMBus_NoPEC);
				BTemp = ANX7974_G7J[u8ANX_Cnt].ef_Addr;
				bRWSMBus(ANX_SMBusCh, SMbusWB, ANX7494_Addr, ANX7974_DATA_G7J[2].Reg, &BTemp, SMBus_NoPEC);
				// verify Key
				DataSize_2 = sizeof(ANX7974_KEY_G7J)/sizeof(ANX7494_update_key);
				u8ANX_Err_Cnt = 0;

				for (u8ANX_Cnt2=0; u8ANX_Cnt2 < DataSize_2; u8ANX_Cnt2++) // Confirm the update is complete
				{
					if (ANX_Verfiy_Data(ANX7974_KEY_G7J[u8ANX_Cnt2].Reg, ANX7974_KEY_G7J[u8ANX_Cnt2].Value))
					{
					}
				}

				// verify data

				if (ANX_Verfiy_Data(ANX7974_DATA_G7J[0].Reg, ANX7974_G7J[u8ANX_Cnt].Reg))
				{
					if (ANX_Verfiy_Data(ANX7974_DATA_G7J[1].Reg, ANX7974_G7J[u8ANX_Cnt].Value))
					{
						if (ANX_Verfiy_Data(ANX7974_DATA_G7J[2].Reg, ANX7974_G7J[u8ANX_Cnt].ef_Addr))
						{
						}
					}
				}

				// Check SMBUS
				if (u8ANX_STA == ANX_SMBUS_Fail)
				{
					MPS_RamDebug(0XCB);
					u8ANX_Step = ANX_FAIL_STEP;
					break;
				}

				if (u8ANX_STA == ANX_WR_DATA_Fail)
				{
					if (++u8ANX_Err_Cnt2 >= 3)
					{
						MPS_RamDebug(0XCC);
						u8ANX_Step = ANX_FAIL_STEP;
						break;
					}
				}
				else
				{
					u8ANX_Err_Cnt2=0;
					// enable efuse program
					DataSize_2 = sizeof(ANX7974_EFUSE_EN_G7J)/sizeof(ANX7494_update_key);

					for (u8ANX_Cnt2=0; u8ANX_Cnt2 < DataSize_2; u8ANX_Cnt2++) // Confirm the update is complete
					{
						MPS_RamDebug(0XC5);
						BTemp=ANX7974_EFUSE_EN_G7J[u8ANX_Cnt2].Value;
						bRWSMBus(ANX_SMBusCh, SMbusWB, ANX7494_Addr, ANX7974_EFUSE_EN_G7J[u8ANX_Cnt2].Reg, &BTemp, SMBus_NoPEC);
					}

					if (++u8ANX_Cnt >= DataSize)
					{
						u8ANX_Step=ANX_VERIFY_INIT;
					}
				}
			}

			break;

		case ANX_VERIFY_INIT:
			MPS_RamDebug(0XC6);
			u8ANX_Step=ANX_VERIFY_STEP;
			u8ANX_STA=ANX_STA_init;
			DataSize = sizeof(ANX7974_G7J)/sizeof(ANX7494_update);
			u8ANX_Cnt = 0;
			break;

		case ANX_VERIFY_STEP:	// Verify date
			while (u8ANX_Cnt < DataSize) // Confirm the update is complete
			{
				// Set Key for Update
				DataSize_2 = sizeof(ANX7974_KEY_G7J)/sizeof(ANX7494_update_key);

				for (u8ANX_Cnt2=0; u8ANX_Cnt2 < DataSize_2; u8ANX_Cnt2++) // Confirm the update is complete
				{
					BTemp=ANX7974_KEY_G7J[u8ANX_Cnt2].Value;
					bRWSMBus(ANX_SMBusCh, SMbusWB, ANX7494_Addr, ANX7974_KEY_G7J[u8ANX_Cnt2].Reg, &BTemp, SMBus_NoPEC);
				}

				// config efuse address
				BTemp=ANX7974_G7J[u8ANX_Cnt].ef_Addr;
				bRWSMBus(ANX_SMBusCh, SMbusWB, ANX7494_Addr, ANX7974_DATA_G7J[2].Reg, &BTemp, SMBus_NoPEC);
				// enable efuse read
				DataSize_2 = sizeof(ANX7974_EFUSE_RD_G7J)/sizeof(ANX7494_update_key);

				for (u8ANX_Cnt2=0; u8ANX_Cnt2 < DataSize_2; u8ANX_Cnt2++)
				{
					BTemp=ANX7974_EFUSE_RD_G7J[u8ANX_Cnt2].Value;
					bRWSMBus(ANX_SMBusCh, SMbusWB, ANX7494_Addr, ANX7974_EFUSE_RD_G7J[u8ANX_Cnt2].Reg, &BTemp, SMBus_NoPEC);
				}

				// wait some time or polling efuse read done flag
				DelayXms(10);

				// verify read back
				if (ANX_Verfiy_Data(0xF4, ANX7974_G7J[u8ANX_Cnt].Reg))
				{
					if (ANX_Verfiy_Data(0xF3, ANX7974_G7J[u8ANX_Cnt].Value))
					{
						SET_MASK(u8ANX_DATA_STA, BIT(u8ANX_Cnt));
						MPS_RamDebug(0XC7);
					}
				}

				if (u8ANX_STA == ANX_SMBUS_Fail)
				{
					MPS_RamDebug(0XCD);
					u8ANX_Step = ANX_FAIL_STEP;
					break;
				}

				if (u8ANX_STA == ANX_WR_DATA_Fail)
				{
					if (++u8ANX_Err_Cnt2 >= 3)
					{
						MPS_RamDebug(0XCE);
						u8ANX_Step = ANX_FAIL_STEP;
						break;
					}
				}
				else
				{
					u8ANX_Err_Cnt2=0;

					if (u8ANX_DATA_STA == ANX_DATA_DONE)
					{
						u8ANX_STA = ANX_STA_Pass;
					}

					if (++u8ANX_Cnt >= DataSize)
					{
						u8ANX_Step = ANX_PWR_OFF_STEP;
					}
				}
			}

			break;

		case ANX_PWR_OFF_STEP: // Done to PWR Off
			HDMI_PWR_OFF();

			if ((u8ANX_STA == ANX_STA_Pass)
					|| (u8ANX_STA == ANX_STA_Ready)
			   )
			{
				u8ANX_Step = ANX_PASS_STEP;
			}
			else
			{
				u8ANX_Step = ANX_FAIL_STEP;
			}

			break;

		case ANX_PASS_STEP: // Pass
			break;

		case ANX_FAIL_STEP: // Fail
			break;
		}
	}
}

#endif
