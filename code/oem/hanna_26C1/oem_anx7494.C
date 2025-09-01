/*
 * TITLE: OEMANX7494.C - HDMI IC Control Routine
 *
 * DESCRIPTION:
 * This file contains the implementation of the HDMI IC control routines for the ANX7494 chip.
 * It includes functions for initialization, firmware updates, and verification of the HDMI IC.
 * The code handles SMBus communication, power management, and efuse programming for the ANX7494 chip.
 *
 * COPYRIGHT:
 * Copyright (c) 2023-, Quanta Computer Inc. All Rights Reserved.
 *
 * RESTRICTIONS:
 * You may not reproduce, distribute, publish, display, perform, modify, adapt, transmit, broadcast,
 * present, recite, release, license, or otherwise exploit any part of this publication in any form,
 * by any means, without the prior written permission of Quanta Computer Inc.
 *
 * NOTES:
 * - Ensure proper SMBus communication setup before using these routines.
 * - This code is intended for use with the ANX7494 HDMI IC and may not be compatible with other devices.
 */

/* Include all header file */
#include "..\include.h"
#include "oem_include.h"
#include "oem_anx7494.h"
#include "oem_anx7494_reg.h"

#define ANX7494_RamDebug(x)			RamDebug(x)

#ifdef HDMI_Retimer_FW_UPDATE
const ANX7494_update_key ANX7974_KEY[] =
{
	{0xEE,	0xC6},		// Key3
	{0xEF,	0x7E},		// key2
	{0xF0,	0xA2},		// key1
};

const ANX7494_update_key ANX7974_DATA[] =
{
	{0xEA,	0x00},		// efuse high byte, load as register offset addr
	{0xE9,	0x00},		// efuse low  byte, load as register value
	{0xED,	0x00},		// config efuse address
};

const ANX7494_update_key ANX7974_EFUSE_EN[] =
{
	{0xE8,	0x74},		// clear flag, HW_EF_TMRF = 0b01.
	{0xE8,	0x05},		// enable efuse program
};

const ANX7494_update_key ANX7974_EFUSE_RD[] =
{
	{0xE8,	0x74},		// clear flag, HW_EF_TMRF = 0b01.
	{0xE8,	0x06},		// enable efuse Read
};


/**
 * @brief Verifies the data read from a specific register of the ANX7494 device.
 *
 * This function attempts to read a value from the specified register of the ANX7494
 * device up to 5 times. If the read operation is successful and the value matches
 * the expected data, the function returns success. If the read operation fails
 * multiple times or the value does not match, the function returns failure.
 *
 * @param vReg The register address to read from.
 * @param vDat The expected data value to verify against.
 * @return UINT8 Returns 1 if the data matches the expected value, otherwise 0.
 *
 * @note The function updates the global status variable `u8ANX_STA` to indicate
 *       the result of the operation:
 *       - `ANX_STA_init` if the data matches the expected value.
 *       - `ANX_WR_DATA_Fail` if the data does not match.
 *       - `ANX_SMBUS_Fail` if the SMBus read operation fails multiple times.
 *
 * @note The function also increments the global error counter `u8ANX_Err_Cnt` for
 *       each failed SMBus read operation. If the error counter reaches 3, the
 *       function considers the SMBus operation as failed.
 */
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


/**
 * @brief Initializes the ANX module by setting its state, data state, delay,
 *        and step to their default values.
 *
 * This function sets the following:
 * - `u8ANX_STA` to `ANX_STA_init` to initialize the ANX state.
 * - `u8ANX_DATA_STA` to 0 to reset the data state.
 * - `u8ANX_Delay` to 0 to clear any delay.
 * - `u8ANX_Step` to `ANX_PWR_ON_STEP` to set the initial power-on step.
 *
 * It is typically called during the initialization phase of the ANX module.
 */
void ANX_Init(void)
{
	u8ANX_STA = ANX_STA_init;
	u8ANX_DATA_STA = 0;
	u8ANX_Delay = 0;
	u8ANX_Step = ANX_PWR_ON_STEP;
}

/**
 * @brief Handles the update process for the ANX7494 device, including power management,
 *        data verification, update, and error handling.
 *
 * This function implements a state machine to manage the update process for the ANX7494
 * device. The process includes powering on the device, reading and verifying data,
 * updating data, verifying the update, and powering off the device. It also handles
 * error conditions and retries where applicable.
 *
 * @details
 * The function operates in the following steps:
 * - ANX_PWR_ON_STEP: Powers on the device and transitions to the read step.
 * - ANX_READ_STEP: Reads and verifies data to check the current state of the device.
 * - ANX_UPDATE_INIT: Prepares for the update process.
 * - ANX_UPDATE_STEP: Updates the device data and verifies the update.
 * - ANX_VERIFY_INIT: Prepares for the verification process.
 * - ANX_VERIFY_STEP: Verifies the updated data to ensure correctness.
 * - ANX_PWR_OFF_STEP: Powers off the device after completing the update process.
 * - ANX_PASS_STEP: Indicates a successful update process.
 * - ANX_FAIL_STEP: Indicates a failure in the update process.
 *
 * The function uses SMBus communication to interact with the ANX7494 device and
 * performs various checks to ensure data integrity and proper operation.
 *
 * @note The function includes debug logging using `MPS_RamDebug` to provide
 *       information about the current state and any errors encountered.
 *
 * @warning Ensure that the SMBus communication channel and device addresses are
 *          correctly configured before calling this function.
 */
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

	if ((u8Board_Id == NULL_BOARDID)
			|| (u8Board_Id == ARL_H_GN21_145W_4PHASE)
			|| (u8Board_Id == ARL_H_GN21_145W_5PHASE)
	   )
	{
		ANX7494_RamDebug(0xE0);
		return;		/* Not support */
	}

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
			ANX7494_RamDebug(0xC1);
			break;

		case ANX_READ_STEP: // Read data to check
#if (PROJECT_PLATFORM == G3T_G3TB_G3U_ARL)
			if (u8Board_Id == ARL_H_GN22_100W)
			{
				DataSize = sizeof(ANX7974_G3U)/sizeof(ANX7494_update);
				u8ANX_Cnt = 0;
				u8ANX_Err_Cnt = 0;

				while (u8ANX_Cnt < DataSize) // Confirm the update is complete
				{
					if (ANX_Verfiy_Data(ANX7974_G3U[u8ANX_Cnt].Reg, ANX7974_G3U[u8ANX_Cnt].Value))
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
			}
			else
#endif
			{
				DataSize = sizeof(ANX7974_G3T)/sizeof(ANX7494_update);
				u8ANX_Cnt = 0;
				u8ANX_Err_Cnt = 0;

				while (u8ANX_Cnt < DataSize) // Confirm the update is complete
				{
					if (ANX_Verfiy_Data(ANX7974_G3T[u8ANX_Cnt].Reg, ANX7974_G3T[u8ANX_Cnt].Value))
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
			}

			// check date
			if (u8ANX_STA == ANX_SMBUS_Fail)
			{
				ANX7494_RamDebug(0xCA);
				u8ANX_Step = ANX_PWR_OFF_STEP;
			}
			else
			{
#if (PROJECT_PLATFORM == G3T_G3TB_G3U_ARL)

				if (u8Board_Id == ARL_H_GN22_100W)
				{
					if (u8ANX_DATA_STA == ANX_DATA_DONE_G3U)
					{
						ANX7494_RamDebug(0xC2);
						u8ANX_STA = ANX_STA_Ready;
						u8ANX_Step = ANX_PWR_OFF_STEP;
					}
					else
					{
						ANX7494_RamDebug(0xC3);
						ANX7494_RamDebug(u8ANX_DATA_STA);
						u8ANX_Step = ANX_UPDATE_INIT;
					}
				}
				else
#endif
				{
					if (u8ANX_DATA_STA == ANX_DATA_DONE)
					{
						ANX7494_RamDebug(0xC2);
						u8ANX_STA = ANX_STA_Ready;
						u8ANX_Step = ANX_PWR_OFF_STEP;
					}
					else
					{
						ANX7494_RamDebug(0xC3);
						ANX7494_RamDebug(u8ANX_DATA_STA);
						u8ANX_Step = ANX_UPDATE_INIT;
					}
				}
			}

			break;

		case ANX_UPDATE_INIT:
			ANX7494_RamDebug(0xC4);
			u8ANX_Step=ANX_UPDATE_STEP;
			u8ANX_STA=ANX_STA_init;
#if (PROJECT_PLATFORM == G3T_G3TB_G3U_ARL)

			if (u8Board_Id == ARL_H_GN22_100W)
			{
				DataSize = sizeof(ANX7974_G3U)/sizeof(ANX7494_update);
			}
			else
#endif
			{
				DataSize = sizeof(ANX7974_G3T)/sizeof(ANX7494_update);
			}

			u8ANX_Cnt = 0;
			break;

		case ANX_UPDATE_STEP:	// Update date
			while (u8ANX_Cnt < DataSize) // Confirm the update is complete
			{
				// Set Key for Update
				DataSize_2 = sizeof(ANX7974_KEY)/sizeof(ANX7494_update_key);

				for (u8ANX_Cnt2=0; u8ANX_Cnt2 < DataSize_2; u8ANX_Cnt2++) // Confirm the update is complete
				{
					BTemp = ANX7974_KEY[u8ANX_Cnt2].Value;
					bRWSMBus(ANX_SMBusCh, SMbusWB, ANX7494_Addr, ANX7974_KEY[u8ANX_Cnt2].Reg, &BTemp, SMBus_NoPEC);
				}

#if (PROJECT_PLATFORM == G3T_G3TB_G3U_ARL)

				if (u8Board_Id == ARL_H_GN22_100W)
				{
					// Write Update data
					BTemp = ANX7974_G3U[u8ANX_Cnt].Reg;
					bRWSMBus(ANX_SMBusCh, SMbusWB, ANX7494_Addr, ANX7974_DATA[0].Reg, &BTemp, SMBus_NoPEC);
					BTemp = ANX7974_G3U[u8ANX_Cnt].Value;
					bRWSMBus(ANX_SMBusCh, SMbusWB, ANX7494_Addr, ANX7974_DATA[1].Reg, &BTemp, SMBus_NoPEC);
					BTemp = ANX7974_G3U[u8ANX_Cnt].ef_Addr;
					bRWSMBus(ANX_SMBusCh, SMbusWB, ANX7494_Addr, ANX7974_DATA[2].Reg, &BTemp, SMBus_NoPEC);
				}
				else
#endif
				{
					// Write Update data
					BTemp = ANX7974_G3T[u8ANX_Cnt].Reg;
					bRWSMBus(ANX_SMBusCh, SMbusWB, ANX7494_Addr, ANX7974_DATA[0].Reg, &BTemp, SMBus_NoPEC);
					BTemp = ANX7974_G3T[u8ANX_Cnt].Value;
					bRWSMBus(ANX_SMBusCh, SMbusWB, ANX7494_Addr, ANX7974_DATA[1].Reg, &BTemp, SMBus_NoPEC);
					BTemp = ANX7974_G3T[u8ANX_Cnt].ef_Addr;
					bRWSMBus(ANX_SMBusCh, SMbusWB, ANX7494_Addr, ANX7974_DATA[2].Reg, &BTemp, SMBus_NoPEC);
				}

				// verify Key
				DataSize_2 = sizeof(ANX7974_KEY)/sizeof(ANX7494_update_key);
				u8ANX_Err_Cnt = 0;

				for (u8ANX_Cnt2=0; u8ANX_Cnt2 < DataSize_2; u8ANX_Cnt2++) // Confirm the update is complete
				{
					if (ANX_Verfiy_Data(ANX7974_KEY[u8ANX_Cnt2].Reg, ANX7974_KEY[u8ANX_Cnt2].Value))
					{
					}
				}

				// verify data
#if (PROJECT_PLATFORM == G3T_G3TB_G3U_ARL)

				if (u8Board_Id == ARL_H_GN22_100W)
				{
					if (ANX_Verfiy_Data(ANX7974_DATA[0].Reg, ANX7974_G3U[u8ANX_Cnt].Reg))
					{
						if (ANX_Verfiy_Data(ANX7974_DATA[1].Reg, ANX7974_G3U[u8ANX_Cnt].Value))
						{
							if (ANX_Verfiy_Data(ANX7974_DATA[2].Reg, ANX7974_G3U[u8ANX_Cnt].ef_Addr))
							{
							}
						}
					}
				}
				else
#endif
				{
					if (ANX_Verfiy_Data(ANX7974_DATA[0].Reg, ANX7974_G3T[u8ANX_Cnt].Reg))
					{
						if (ANX_Verfiy_Data(ANX7974_DATA[1].Reg, ANX7974_G3T[u8ANX_Cnt].Value))
						{
							if (ANX_Verfiy_Data(ANX7974_DATA[2].Reg, ANX7974_G3T[u8ANX_Cnt].ef_Addr))
							{
							}
						}
					}
				}

				// Check SMBUS
				if (u8ANX_STA == ANX_SMBUS_Fail)
				{
					ANX7494_RamDebug(0xCB);
					u8ANX_Step = ANX_PWR_OFF_STEP;
					break;
				}

				if (u8ANX_STA == ANX_WR_DATA_Fail)
				{
					if (++u8ANX_Err_Cnt2 >= 3)
					{
						ANX7494_RamDebug(0xCC);
						u8ANX_Step = ANX_PWR_OFF_STEP;
						break;
					}
				}
				else
				{
					u8ANX_Err_Cnt2=0;
					// enable efuse program
					DataSize_2 = sizeof(ANX7974_EFUSE_EN)/sizeof(ANX7494_update_key);

					for (u8ANX_Cnt2=0; u8ANX_Cnt2 < DataSize_2; u8ANX_Cnt2++) // Confirm the update is complete
					{
						ANX7494_RamDebug(0xC5);
						BTemp=ANX7974_EFUSE_EN[u8ANX_Cnt2].Value;
						bRWSMBus(ANX_SMBusCh, SMbusWB, ANX7494_Addr, ANX7974_EFUSE_EN[u8ANX_Cnt2].Reg, &BTemp, SMBus_NoPEC);
					}

					if (++u8ANX_Cnt >= DataSize)
					{
						u8ANX_Step=ANX_VERIFY_INIT;
					}
				}
			}

			break;

		case ANX_VERIFY_INIT:
			ANX7494_RamDebug(0xC6);
			u8ANX_Step=ANX_VERIFY_STEP;
			u8ANX_STA=ANX_STA_init;
#if (PROJECT_PLATFORM == G3T_G3TB_G3U_ARL)

			if (u8Board_Id == ARL_H_GN22_100W)
			{
				DataSize = sizeof(ANX7974_G3U)/sizeof(ANX7494_update);
			}
			else
#endif
			{
				DataSize = sizeof(ANX7974_G3T)/sizeof(ANX7494_update);
			}

			u8ANX_Cnt = 0;
			break;

		case ANX_VERIFY_STEP:	// Verify date
			while (u8ANX_Cnt < DataSize) // Confirm the update is complete
			{
				// Set Key for Update
				DataSize_2 = sizeof(ANX7974_KEY)/sizeof(ANX7494_update_key);

				for (u8ANX_Cnt2=0; u8ANX_Cnt2 < DataSize_2; u8ANX_Cnt2++) // Confirm the update is complete
				{
					BTemp=ANX7974_KEY[u8ANX_Cnt2].Value;
					bRWSMBus(ANX_SMBusCh, SMbusWB, ANX7494_Addr, ANX7974_KEY[u8ANX_Cnt2].Reg, &BTemp, SMBus_NoPEC);
				}

#if (PROJECT_PLATFORM == G3T_G3TB_G3U_ARL)

				if (u8Board_Id == ARL_H_GN22_100W)
				{
					// config efuse address
					BTemp=ANX7974_G3U[u8ANX_Cnt].ef_Addr;
					bRWSMBus(ANX_SMBusCh, SMbusWB, ANX7494_Addr, ANX7974_DATA[2].Reg, &BTemp, SMBus_NoPEC);
				}
				else
#endif
				{
					// config efuse address
					BTemp=ANX7974_G3T[u8ANX_Cnt].ef_Addr;
					bRWSMBus(ANX_SMBusCh, SMbusWB, ANX7494_Addr, ANX7974_DATA[2].Reg, &BTemp, SMBus_NoPEC);
				}

				// enable efuse read
				DataSize_2 = sizeof(ANX7974_EFUSE_RD)/sizeof(ANX7494_update_key);

				for (u8ANX_Cnt2=0; u8ANX_Cnt2 < DataSize_2; u8ANX_Cnt2++)
				{
					BTemp=ANX7974_EFUSE_RD[u8ANX_Cnt2].Value;
					bRWSMBus(ANX_SMBusCh, SMbusWB, ANX7494_Addr, ANX7974_EFUSE_RD[u8ANX_Cnt2].Reg, &BTemp, SMBus_NoPEC);
				}

				// wait some time or polling efuse read done flag
				DelayXms(10);
#if (PROJECT_PLATFORM == G3T_G3TB_G3U_ARL)

				if (u8Board_Id == ARL_H_GN22_100W)
				{
					// verify read back
					if (ANX_Verfiy_Data(0xF4, ANX7974_G3U[u8ANX_Cnt].Reg))
					{
						if (ANX_Verfiy_Data(0xF3, ANX7974_G3U[u8ANX_Cnt].Value))
						{
							SET_MASK(u8ANX_DATA_STA, BIT(u8ANX_Cnt));
							ANX7494_RamDebug(0xC7);
						}
					}
				}
				else
#endif
				{
					// verify read back
					if (ANX_Verfiy_Data(0xF4, ANX7974_G3T[u8ANX_Cnt].Reg))
					{
						if (ANX_Verfiy_Data(0xF3, ANX7974_G3T[u8ANX_Cnt].Value))
						{
							SET_MASK(u8ANX_DATA_STA, BIT(u8ANX_Cnt));
							ANX7494_RamDebug(0xC7);
						}
					}
				}

				if (u8ANX_STA == ANX_SMBUS_Fail)
				{
					ANX7494_RamDebug(0xCD);
					u8ANX_Step = ANX_PWR_OFF_STEP;
					break;
				}

				if (u8ANX_STA == ANX_WR_DATA_Fail)
				{
					if (++u8ANX_Err_Cnt2 >= 3)
					{
						ANX7494_RamDebug(0xCE);
						u8ANX_Step = ANX_PWR_OFF_STEP;
						break;
					}
				}
				else
				{
					u8ANX_Err_Cnt2=0;
#if (PROJECT_PLATFORM == G3T_G3TB_G3U_ARL)

					if (u8Board_Id == ARL_H_GN22_100W)
					{
						if (u8ANX_DATA_STA == ANX_DATA_DONE_G3U)
						{
							u8ANX_STA = ANX_STA_Pass;
						}
					}
					else
#endif
					{
						if (u8ANX_DATA_STA == ANX_DATA_DONE)
						{
							u8ANX_STA = ANX_STA_Pass;
						}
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
