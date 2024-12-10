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

/*
 * Hook function for wirte data to special address of ec ram via mailbox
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

/*
 * MailBox for read/write SMBus
 */
void MBox_GetECChipName(void)
{
	MBox_EC_Chip_Buffer_0 = 0x51;
	MBox_EC_Chip_Buffer_1 = 0x20;
}

/*
 * MailBox read/write SMBus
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

/*
 * MailBox Smart Selector Command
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

/*
 * MailBox Power sequence control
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

/*
 * Process mailbox command
 */
void HandleMailBox(void)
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

/*
 * Clear mailbox buffer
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

