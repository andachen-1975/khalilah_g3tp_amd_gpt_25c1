/*
 * TITLE: OEM_MAILBOX.C - mailboc debug function code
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
#define DEBUG_EC_MBX		FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_MBX)
	#define ECMBX_RamDebug(x)	RamDebug(x)
#else
	#define ECMBX_RamDebug(x)   {}
#endif

#if (MAILBOX_RW_ECRAM)

const sECRamSS asMAILBOX_WR_ECRAMFunc[] =
{
	{&u8SYS_ERR_LED,    Hook_6A_SystemErrorLEDPattern    },
};

/**
 * @brief Executes a hook function associated with a specific ECRAM command address.
 *
 * This function iterates through the asMAILBOX_WR_ECRAMFunc array to find an entry
 * whose 'addr' matches the provided pointer 'xptr'. When a match is found, the
 * corresponding hook function ('hookfunc') is called. The search stops after the
 * first match.
 *
 * @param xptr Pointer to the ECRAM command address to be matched.
 */
void Hook_MBoxWriteECRamCmd(UINT8 *xptr)
{
	UINT8 index;
	index=0x00;

	while (index<(sizeof(asMAILBOX_WR_ECRAMFunc)/sizeof(sECRamSS)))
	{
		if (xptr == asMAILBOX_WR_ECRAMFunc[index].addr)
		{
			(asMAILBOX_WR_ECRAMFunc[index].hookfunc)();
			break;
		}

		index++;
	}
}

/**
 * @brief Sets the EC chip name in the mailbox buffer.
 *
 * This function assigns predefined values to the mailbox buffer variables
 * `MBox_EC_Chip_Buffer_0` and `MBox_EC_Chip_Buffer_1` to represent the
 * EC (Embedded Controller) chip name or identifier.
 *
 * The specific values written to the buffers are:
 *   - 0x51 to `MBox_EC_Chip_Buffer_0`
 *   - 0x20 to `MBox_EC_Chip_Buffer_1`
 *
 * These values may correspond to a particular EC chip model or version.
 */
void MBox_GetECChipName(void)
{
	MBox_EC_Chip_Buffer_0 = 0x51;
	MBox_EC_Chip_Buffer_1 = 0x20;
}

/**
 * @brief Handles SMBus read and write operations via the mailbox interface.
 *
 * This function performs various SMBus protocol operations (Send Byte, Receive Byte,
 * Write Byte, Read Byte, Write Word, Read Word, Write Block, Read Block, and User Defined)
 * based on the protocol type specified in the mailbox registers. It supports retry mechanisms
 * for robustness and handles data transfer between mailbox registers and SMBus/I2C devices.
 *
 * The function uses local copies of mailbox parameters, manages data buffers, and updates
 * mailbox status registers upon completion or failure of operations. For block operations,
 * it transfers data between the mailbox data buffer and a BRAM region.
 *
 * Supported protocols:
 *   - MBox_SMB_PRTC_SendByte:    Send a single byte (not implemented in this function).
 *   - MBox_SMB_PRTC_ReceiveByte: Receive a single byte (not implemented in this function).
 *   - MBox_SMB_PRTC_WriteByte:   Write a single byte to the SMBus device.
 *   - MBox_SMB_PRTC_ReadByte:    Read a single byte from the SMBus device.
 *   - MBox_SMB_PRTC_WriteWord:   Write a word (2 bytes) to the SMBus device.
 *   - MBox_SMB_PRTC_ReadWord:    Read a word (2 bytes) from the SMBus device.
 *   - MBox_SMB_PRTC_WriteBlock:  Write a block of data to the SMBus device.
 *   - MBox_SMB_PRTC_ReadBlock:   Read a block of data from the SMBus device.
 *   - MBox_I2C_PRTC_UserDefine:  Perform a user-defined I2C-compatible write/read operation.
 *
 * The function attempts each operation up to 5 times for reliability. Upon success,
 * it updates the mailbox status to indicate success and stores any received data
 * in the appropriate mailbox registers or memory locations.
 *
 * Note:
 *   - The function relies on several external/global variables and functions,
 *     such as mailbox registers, BRAM, and SMBus/I2C transaction functions.
 *   - Some protocol cases (SendByte, ReceiveByte) are placeholders and not implemented.
 */
void MBox_ReadWriteSMBus(void)
{
	UINT8 retry_cunt;
	UINT8 MBX_SMB_PRTC;
	UINT8 MBX_SMB_Channel;
	UINT8 MBX_SMB_ADDR;
	UINT8 MBX_SMB_CMD;
	UINT8 MBX_SMB_BCNT;
	UINT8 MBX_SMB_DATA[32];
	MBox_SMB_STS = MBox_SMB_STS_Fail;
	MBX_SMB_Channel = MBox_SMB_Channel;
	MBX_SMB_ADDR =  MBox_SMB_ADDR;
	MBX_SMB_CMD = MBox_SMB_CMD;
	MBX_SMB_BCNT = MBox_SMB_BCNT;
	MBX_SMB_PRTC = MBox_SMB_PRTC;
	MBX_SMB_PRTC &= 0x0F;
	MBox_SMB_PRTC = MBX_SMB_PRTC;

	switch (MBX_SMB_PRTC)
	{
	case MBox_SMB_PRTC_SendByte:
		break;

	case MBox_SMB_PRTC_ReceiveByte:
		break;

	case MBox_SMB_PRTC_WriteByte:
		MBX_SMB_DATA[0] = MBox_SMB_DATA0;

		for (retry_cunt = 0x00; retry_cunt<5; retry_cunt++)      // re-try three times
		{
			if (bRWSMBus(MBX_SMB_Channel, SMbusWB, MBX_SMB_ADDR, MBX_SMB_CMD, &MBX_SMB_DATA[0], 0))
			{
				MBox_SMB_STS = MBox_SMB_STS_OK;
				break;
			}
		}

		break;

	case MBox_SMB_PRTC_ReadByte:
		for (retry_cunt = 0x00; retry_cunt<5; retry_cunt++)      // re-try three times
		{
			if (bRWSMBus(MBX_SMB_Channel, SMbusRB, MBX_SMB_ADDR, MBX_SMB_CMD, &MBX_SMB_DATA[0], 0))
			{
				MBox_SMB_DATA0 = MBX_SMB_DATA[0];
				MBox_SMB_STS = MBox_SMB_STS_OK;
				break;
			}
		}

		break;

	case MBox_SMB_PRTC_WriteWord:
		MBX_SMB_DATA[0] = MBox_SMB_DATA0;
		MBX_SMB_DATA[1] = MBox_SMB_DATA1;

		for (retry_cunt = 0x00; retry_cunt<5; retry_cunt++)      // re-try three times
		{
			if (bRWSMBus(MBX_SMB_Channel, SMbusWW, MBX_SMB_ADDR, MBX_SMB_CMD, &MBX_SMB_DATA[0], 0))
			{
				MBox_SMB_STS = MBox_SMB_STS_OK;
				break;
			}
		}

		break;

	case MBox_SMB_PRTC_ReadWord:
		for (retry_cunt = 0x00; retry_cunt<5; retry_cunt++)      // re-try three times
		{
			if (bRWSMBus(MBX_SMB_Channel, SMbusRW, MBX_SMB_ADDR, MBX_SMB_CMD, &MBX_SMB_DATA[0], 0))
			{
				MBox_SMB_DATA0 = MBX_SMB_DATA[0];
				MBox_SMB_DATA1 = MBX_SMB_DATA[1];
				MBox_SMB_STS = MBox_SMB_STS_OK;
				break;
			}
		}

		break;

	case MBox_SMB_PRTC_WriteBlock:

		// for double mapping
		for (retry_cunt = 0 ; retry_cunt < MBX_SMB_BCNT ; retry_cunt++)
		{
			MBX_SMB_DATA[retry_cunt] = BRAM[MBox_SMB_DATA_BaseAddr+retry_cunt];
		}

		for (retry_cunt = 0x00; retry_cunt<5; retry_cunt++)      // re-try three times
		{
			if (bWSMBusBlock(MBX_SMB_Channel, SMbusWBK, MBX_SMB_ADDR, MBX_SMB_CMD, &MBX_SMB_DATA[0], MBX_SMB_BCNT, 0))
			{
				MBox_SMB_STS = MBox_SMB_STS_OK;
				break;
			}
		}

		break;

	case MBox_SMB_PRTC_ReadBlock:
		for (retry_cunt = 0x00; retry_cunt<5; retry_cunt++)      // re-try three times
		{
			if (bRSMBusBlock(MBX_SMB_Channel, SMbusRBK, MBX_SMB_ADDR, MBX_SMB_CMD, &MBX_SMB_DATA[0],0))
			{
				for (retry_cunt = 0 ; retry_cunt < u8SMbus_Byte_Count ; retry_cunt++)
				{
					BRAM[MBox_SMB_DATA_BaseAddr+retry_cunt] = MBX_SMB_DATA[retry_cunt];
				}

				MBox_SMB_STS = MBox_SMB_STS_OK;
				MBox_SMB_BCNT = u8SMbus_Byte_Count;
				break;
			}
		}

		break;

	case MBox_I2C_PRTC_UserDefine:
		for (retry_cunt = 0x00; retry_cunt<5; retry_cunt++)      // re-try three times
		{
			ECBTemp3 = MBox_I2C_WR_LLEN;
			ECBTemp4 = MBox_I2C_RD_LLEN;
			Tmp_XPntr = (UINT8*)(EC_RAMBase+(MBox_I2C_WR_HADR<<8)+MBox_I2C_WR_LADR);
			Tmp_XPntr1 = (UINT8*)(EC_RAMBase+(MBox_I2C_RD_HADR<<8)+MBox_I2C_RD_LADR);

			if (I2CCompatibleWrite2Read(MBX_SMB_Channel, MBX_SMB_ADDR, (WORD)ECBTemp3, Tmp_XPntr, ECBTemp4, Tmp_XPntr1))
			{
				MBox_SMB_STS = MBox_SMB_STS_OK;
				break;
			}
		}

	default:
		break;
	}
}

/**
 * @brief Handles mailbox selector commands and triggers appropriate actions.
 *
 * This function processes the current value of `MBox_Selector_Cmd` and performs
 * actions based on the command received. It supports the following commands:
 *   - `MBox_S5_Reboot`: Triggers a system S0 to S5 transition with a reboot request,
 *     sets BRAM[63] to 0x55, and requests an EC watchdog timer reset.
 *   - `MBox_S5_Coldboot`: Triggers a system S0 to S5 transition with a cold boot request,
 *     sets BRAM[63] to 0x00, and requests an EC watchdog timer reset.
 *
 * The function uses helper functions and modifies global variables as part of its operation.
 */
void MBox_SelectorCmd(void)
{
	switch (MBox_Selector_Cmd)
	{
	case MBox_S5_Reboot:
		Oem_RequestTriggerS0S5(SC_MBoxCtrl_21, TurnOffRVCC);
		BRAM[63]=0x55;
		u8EC_WDT_Reset = 1;
		break;

	case MBox_S5_Coldboot:
		Oem_RequestTriggerS0S5(SC_MBoxCtrl_22, TurnOffRVCC);
		BRAM[63]=0x00;
		u8EC_WDT_Reset = 1;
		break;
	}
}

/**
 * @brief Executes an SMBus command via the mailbox interface.
 *
 * This function handles various SMBus protocol commands (write byte, read byte, write word,
 * read word, write block, read block) by preparing the necessary data and invoking the appropriate
 * SMBus transaction functions. It supports retrying failed transactions up to five times for
 * increased reliability.
 *
 * The function uses global variables for command parameters and status, and interacts with
 * a shared memory buffer (BRAM) for data exchange.
 *
 * Supported protocols:
 *   - MBOX_WByte: Write a single byte to the SMBus device.
 *   - MBOX_RByte: Read a single byte from the SMBus device.
 *   - MBOX_WWord: Write a word (2 bytes) to the SMBus device.
 *   - MBOX_RWord: Read a word (2 bytes) from the SMBus device.
 *   - MBOX_WBlock: Write a block of bytes to the SMBus device.
 *   - MBOX_RBlock: Read a block of bytes from the SMBus device.
 *
 * The function updates the ISMB_STS variable to indicate success (MBox_SMB_STS_OK) or failure
 * (MBox_SMB_STS_Fail) of the operation. For read operations, the received data is stored in BRAM.
 *
 * @return None.
 */
void MBox_ISMBusCmd(void)
{
	UINT8 retry_cunt;
	UINT8 MBX_SMB_PRTC;
	UINT8 MBX_SMB_Channel;
	UINT8 MBX_SMB_ADDR;
	UINT8 MBX_SMB_CMD;
	UINT8 MBX_SMB_BCNT;
	UINT8 MBX_SMB_DATA[32];
	MBX_SMB_Channel = SMB_HomekeyChannel;
	MBX_SMB_ADDR = ISMB_Address;
	MBX_SMB_CMD = ISMB_Command;
	MBX_SMB_BCNT = ISMB_length;
	MBX_SMB_PRTC = ISMB_Protocol;
	ISMB_STS=MBox_SMB_STS_Fail;

	switch (MBX_SMB_PRTC)
	{
	case MBOX_WByte:
		MBX_SMB_DATA[0] = BRAM[ISMB_Bufferidx+0];

		for (retry_cunt = 0x00; retry_cunt<5; retry_cunt++)      // re-try three times
		{
			if (bRWSMBus(MBX_SMB_Channel, SMbusWB, MBX_SMB_ADDR, MBX_SMB_CMD, &MBX_SMB_DATA[0], 0))
			{
				ISMB_STS = MBox_SMB_STS_OK;
				break;
			}
		}

		break;

	case MBOX_RByte:
		for (retry_cunt = 0x00; retry_cunt<5; retry_cunt++)      // re-try three times
		{
			if (bRWSMBus(MBX_SMB_Channel, SMbusRB, MBX_SMB_ADDR, MBX_SMB_CMD, &MBX_SMB_DATA[0], 0))
			{
				BRAM[ISMB_Bufferidx_Ret+0] = MBX_SMB_DATA[0];
				ISMB_STS = MBox_SMB_STS_OK;
				break;
			}
		}

		break;

	case MBOX_WWord:
		MBX_SMB_DATA[0] = BRAM[ISMB_Bufferidx_Ret+0];
		MBX_SMB_DATA[1] = BRAM[ISMB_Bufferidx_Ret+1];

		for (retry_cunt = 0x00; retry_cunt<5; retry_cunt++)      // re-try three times
		{
			if (bRWSMBus(MBX_SMB_Channel, SMbusWW, MBX_SMB_ADDR, MBX_SMB_CMD, &MBX_SMB_DATA[0], 0))
			{
				ISMB_STS = MBox_SMB_STS_OK;
				break;
			}
		}

		break;

	case MBOX_RWord:
		for (retry_cunt = 0x00; retry_cunt<5; retry_cunt++)      // re-try three times
		{
			if (bRWSMBus(MBX_SMB_Channel, SMbusRW, MBX_SMB_ADDR, MBX_SMB_CMD, &MBX_SMB_DATA[0], 0))
			{
				BRAM[ISMB_Bufferidx_Ret+0] = MBX_SMB_DATA[0];
				BRAM[ISMB_Bufferidx_Ret+1] = MBX_SMB_DATA[1];
				ISMB_STS = MBox_SMB_STS_OK;
				break;
			}
		}

		break;

	case MBOX_WBlock:
		for (retry_cunt = 0 ; retry_cunt < MBX_SMB_BCNT ; retry_cunt++)
		{
			MBX_SMB_DATA[retry_cunt] = BRAM[ISMB_Bufferidx_Ret+retry_cunt];
		}

		for (retry_cunt = 0x00; retry_cunt<5; retry_cunt++)      // re-try three times
		{
			if (bWSMBusBlock(MBX_SMB_Channel, SMbusWBK, MBX_SMB_ADDR, MBX_SMB_CMD, &MBX_SMB_DATA[0], MBX_SMB_BCNT, 0))
			{
				ISMB_STS = MBox_SMB_STS_OK;
				break;
			}
		}

		break;

	case MBOX_RBlock:
		for (retry_cunt = 0x00; retry_cunt<5; retry_cunt++)      // re-try three times
		{
			if (bRSMBusBlock(MBX_SMB_Channel, SMbusRBK, MBX_SMB_ADDR, MBX_SMB_CMD, &MBX_SMB_DATA[0],0))
			{
				for (retry_cunt = 0 ; retry_cunt < u8SMbus_Byte_Count ; retry_cunt++)
				{
					BRAM[ISMB_Bufferidx_Ret+retry_cunt] = MBX_SMB_DATA[retry_cunt];
				}

				ISMB_STS = MBox_SMB_STS_OK;
				ISMB_length = u8SMbus_Byte_Count;
				break;
			}
		}

		break;

	default:
		break;
	}
}

/**
 * @brief Handles mailbox commands and performs corresponding actions.
 *
 * This function processes the current mailbox command (`MBox_Cmd`) if the system is in the S0 state.
 * It resets the mailbox handshake, checks for valid commands, and executes the appropriate action
 * based on the command type. Supported commands include reading/writing block data, reading/writing
 * bytes to EC RAM, retrieving EC chip information, and handling SMBus/PCU/ISMBus commands.
 *
 * The function ensures that only allowed EC RAM addresses are accessed for block operations,
 * and limits the block data length to a maximum of 32 bytes. It also supports optional hooks
 * and feature flags for extended mailbox functionality.
 *
 * After processing, the mailbox command and handshake are cleared.
 */
void HandleMailBox_1ms(void)
{
	UINT8 i;

	if (SystemNotS0)
	{
		return;
	}

	if (MBox_Handshake != 0x00)
	{
		MBox_Handshake=0x00;
	}

	if (MBox_Cmd == 0x00)
	{
		return;
	}

	switch (MBox_Cmd)
	{
	case MBox_Cmd12_WrBlkData:
		if ((bMBox_ECRam_HAddr==0x0F)||(bMBox_ECRam_HAddr==0x48))
		{
			MBox_SMBus_BCount = (MBox_ECRdWrLen > 32)? 32 : MBox_ECRdWrLen;

			for (i = 0 ; i < MBox_SMBus_BCount ; i++)
			{
				MBox_SMBus_Data[i] = BRAM[MBox_ECRdWr_DATA_Base+i];
			}
		}

		break;

	case MBox_Cmd11_RdBlkData:
		if ((bMBox_ECRam_HAddr==0x0F)||(bMBox_ECRam_HAddr==0x48))
		{
			MBox_SMBus_BCount = (MBox_ECRdWrLen > 32)? 32 : MBox_ECRdWrLen;

			for (i = 0 ; i < MBox_SMBus_BCount ; i++)
			{
				BRAM[MBox_ECRdWr_DATA_Base+i]=MBox_SMBus_Data[i];
			}
		}

		break;

	case MBox_Cmd80_RdByte:
#if (MAILBOX_RD_ECRAM)
		Tmp_XPntr = (UINT8*)(EC_RAMBase+(bMBox_ECRam_HAddr<<8)+bMBox_ECRam_LAddr);
		bMBox_ECRam_Data1 = *Tmp_XPntr;
#endif
		break;

	case MBox_Cmd81_WrByte:
#if (MAILBOX_WR_ECRAM)
		if ((bMBox_ECRam_HAddr == 0x03) || IS_MASK_SET(u8SYS_MISC6,mailbox_ram_write_en))
		{
			Tmp_XPntr=(UINT8 *)(EC_RAMBase+(bMBox_ECRam_HAddr<<8)+bMBox_ECRam_LAddr);
			*Tmp_XPntr=bMBox_ECRam_Data1;
		}

#if (MAILBOX_HOOK_SUPPORT)

		if (bMBox_ECRam_HAddr == 0x03)
		{
			/* only support EC space 0x300 */
			Hook_MBoxWriteECRamCmd(Tmp_XPntr);
		}

#endif
#endif
		break;

	case MBox_Cmd08_GetECChip:
		MBox_GetECChipName();
		break;

	case MBox_Cmd10_RW_SMBus:
		MBox_ReadWriteSMBus();
		break;

	case MBox_Cmd20_PCU_Cmd:
		MBox_SelectorCmd();
		break;

	case MBox_Cmd21_ISMBusCmd:
		MBox_ISMBusCmd();
		break;

	default:
		break;
	}

	MBox_Cmd = 0;
	MBox_Handshake = 0;
}

/**
 * @brief Clears the mailbox buffer by setting all its elements to zero.
 *
 * This function iterates through the entire mailbox buffer (BRAM) and sets each
 * element to 0, effectively clearing any previous data. The size of the buffer
 * is determined by the constant MBoxBufferSize.
 *
 * @note Assumes that BRAM is an array of at least MBoxBufferSize elements.
 */
void ClearMBoxBuffer(void)
{
	UINT8 index;

	for (index=0x00; index<MBoxBufferSize; index++)
	{
		BRAM[index]=0;
	}
}
#endif

