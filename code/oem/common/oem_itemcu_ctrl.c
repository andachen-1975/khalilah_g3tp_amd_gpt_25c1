
/*----------------------------------------------------------------------------
 * Filename: OEM_ADC.C  For Chipset: ITE.IT85XX
 *
 * Function: ADC channel scan function
 *
 * Author  : Dino
 *
 * Copyright (c) 2009 - , ITE Tech. Inc. All Rights Reserved.
 *
 * You may not present,reproduce,distribute,publish,display,modify,adapt,
 * perform,transmit,broadcast,recite,release,license or otherwise exploit
 * any part of this publication in any form,by any means,without the prior
 * written permission of ITE Tech. Inc.
 *---------------------------------------------------------------------------*/
#include <CORE_INCLUDE.H>
#include <OEM_INCLUDE.H>

#if (ITEMCU_UPDATE_SUPPORT)

#define iTEMCUSmbCh 		SMbusCh4
#define iTEMCUOemAddr 		0xEC
#define iTEMCUFlashAddr		(0x5B<<1)


sSpi PARTTBL[] =
{
	//Part ID			Erase	EraseSize		Write	Read
	//	{MXIC			,0x20	,0x04		,0x02	,0x0B},//MIXC
	//	{Winbond		,0x20	,0x04		,0x02	,0x0B},//Winbond
	//	{GIGAD			,0x20	,0x04		,0x02	,0x0B},//GIGA Device
	{ITE			,0xD7	,0x01		,0xAD	,0x0B},
};






#define BASE_FLASH_BUF_SIZE		256			// (byte)
#define BASE_FLASH_TOTAL_SIZE	56			//( K byte)


#define FLASHRTYTIME   			10
#define FW_CODE_FLASH_BUF_LIMIT			31
#define RTYT 3






BYTE i2ec_writebyte(WORD address,BYTE data1)
{
	//BYTE Status;
	BYTE rty_cnt;

	for (rty_cnt = 0; rty_cnt < RTYT ; rty_cnt++)
	{
		/* I2EC Read RAM */
		ECBLKTemp[0] = 0x10;
		ECBLKTemp[1] = (address >> 8) & 0xFF; //addr[15:8]
		ECBLKTemp[2] = (address) & 0xFF; //addr[7:0]

		if (!I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,3,&ECBLKTemp[0],0,&ECBLKTemp[0]))
		{
			continue;
		}

		ECBLKTemp[0] = 0x11;
		ECBLKTemp[1] = data1;

		if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,2,&ECBLKTemp[0],0,&ECBLKTemp[0]))
		{
			return 1;
		}
	}

	return 0;
}

BYTE i2ec_readbyte(WORD address,BYTE *data1)
{
	//BYTE Status;
	BYTE rty_cnt;

	for (rty_cnt = 0; rty_cnt < RTYT ; rty_cnt++)
	{
		/* I2EC Read RAM */
		ECBLKTemp[0] = 0x10;
		ECBLKTemp[1] = (address >> 8) & 0xFF; //addr[15:8]
		ECBLKTemp[2] = (address) & 0xFF; //addr[7:0]

		if (!I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,3,&ECBLKTemp[0],0,&ECBLKTemp[0]))
		{
			continue;
		}

		ECBLKTemp[0] = 0x11;

		if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,1,&ECBLKTemp[0],1,data1))
		{
			return 1;
		}
	}

	return 0;
}




BYTE FSPIEnterFollow()
{
	BYTE	cnt;
	BYTE	rty_cnt2;
	BYTE	Status;
	BYTE	rty_cnt;
	BYTE	ChangeMode;

	for (rty_cnt = 0; rty_cnt < RTYT ; rty_cnt++)
	{
		ECBLKTemp[0] = 0xB4;
		Status = I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUOemAddr,1,&ECBLKTemp[0],0,&ECBLKTemp[0]);

		if (!Status)
		{
			continue;
		}

		break;
	}

	for (cnt = 0 ; cnt < 2 ; cnt++)
	{
		DelayXms(100);
	}

	ChangeMode = 0;

	for (rty_cnt = 0; rty_cnt < RTYT ; rty_cnt++)
	{
		if (i2ec_readbyte(0x1C5E,&ChangeMode))
		{
			if (ChangeMode & 0x0A)	{ return 1; }

			ChangeMode|=0x0A;
			i2ec_writebyte(0x1C5E,ChangeMode);
		}
	}

	return 0;
}




BYTE FSPIWaitFree(void)
{
	BYTE rty_cnt;

	for (rty_cnt = 0; rty_cnt < 10 ; rty_cnt++)
	{
		//1. CS
		ECBLKTemp[0] = 0x17;

		if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,1,&ECBLKTemp[0],0,&ECBLKTemp[0]))
		{
			//2. SET CMD
			ECBLKTemp[0] = 0x18;
			ECBLKTemp[1] = Read_Status_Register;

			if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,2,&ECBLKTemp[0],0,&ECBLKTemp[0]))
			{
				//3. GET RETURN
				if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,0,&ECBLKTemp[0],1,&ECBLKTemp[0]))
				{
					if (!(ECBLKTemp[0] & Status_Write_busy))	{ return 1; }

					DelayXms(5);
					continue;
				}
			}
		}
	}

	return 0;
}



BYTE FSPICheckWEnable(void)
{
	BYTE rty_cnt;

	for (rty_cnt = 0; rty_cnt < RTYT ; rty_cnt++)
	{
		//1. CS
		ECBLKTemp[0] = 0x17;

		if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,1,&ECBLKTemp[0],0,&ECBLKTemp[0]))
		{
			//2. SET CMD
			ECBLKTemp[0] = 0x18;
			ECBLKTemp[1] = Read_Status_Register;

			if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,2,&ECBLKTemp[0],0,&ECBLKTemp[0]))
			{
				//3. GET RETURN
				if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,0,&ECBLKTemp[0],1,&ECBLKTemp[0]))
				{
					if (ECBLKTemp[0] & Status_Write_en)	{ return 1; }
				}
			}
		}
	}

	return 0;
}


BYTE FSPICheckWDisable(void)
{
	BYTE rty_cnt;

	for (rty_cnt = 0; rty_cnt < RTYT ; rty_cnt++)
	{
		//1. CS
		ECBLKTemp[0] = 0x17;

		if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,1,&ECBLKTemp[0],0,&ECBLKTemp[0]))
		{
			//2. SET CMD
			ECBLKTemp[0] = 0x18;
			ECBLKTemp[1] = Read_Status_Register;

			if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,2,&ECBLKTemp[0],0,&ECBLKTemp[0]))
			{
				//3. GET RETURN
				if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,0,&ECBLKTemp[0],1,&ECBLKTemp[0]))
				{
					if (!(ECBLKTemp[0] & Status_Write_en))	{ return 1; }
				}
			}
		}
	}

	return 0;
}


BYTE FSPISetWEnable(void)
{
	BYTE rty_cnt;

	for (rty_cnt = 0; rty_cnt < RTYT ; rty_cnt++)
	{
		//1. CS
		ECBLKTemp[0] = 0x17;

		if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,1,&ECBLKTemp[0],0,&ECBLKTemp[0]))
		{
			//2. SET CMD
			ECBLKTemp[0] = 0x18;
			ECBLKTemp[1] = Write_en;

			if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,2,&ECBLKTemp[0],0,&ECBLKTemp[0]))
			{
				return 1;
			}
		}
	}

	return 0;
}


BYTE FSPIWriteEnable(void)
{
	BYTE rty_cnt;

	for (rty_cnt = 0; rty_cnt<RTYT; rty_cnt ++)
	{
		if (!FSPISetWEnable()) { continue; }

		if (!FSPICheckWEnable())	{ continue; }

		return 1;
	}

	return 0;
}

BYTE FSPISetWDisable(void)
{
	BYTE rty_cnt;

	for (rty_cnt = 0; rty_cnt < RTYT ; rty_cnt++)
	{
		//1. CS
		ECBLKTemp[0] = 0x17;

		if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,1,&ECBLKTemp[0],0,&ECBLKTemp[0]))
		{
			//2. SET CMD
			ECBLKTemp[0] = 0x18;
			ECBLKTemp[1] = Write_Disable;

			if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,2,&ECBLKTemp[0],0,&ECBLKTemp[0]))
			{
				return 1;
			}
		}
	}

	return 0;
}


BYTE FSPIWriteDisable(void)
{
	BYTE rty_cnt;

	for (rty_cnt = 0; rty_cnt<RTYT; rty_cnt ++)
	{
		if (!FSPISetWDisable()) { continue; }

		if (!FSPICheckWDisable()) { continue; }

		return 1;
	}

	return 0;
}


BYTE FSPIReadID(void)
{
	BYTE tmp;
	BYTE rty_cnt = 0;

	for (rty_cnt = 0; rty_cnt < RTYT ; rty_cnt++)
	{
		//1. CS
		ECBLKTemp[0] = 0x17;

		if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,1,&ECBLKTemp[0],0,&ECBLKTemp[0]))
		{
			//2. SET CMD
			ECBLKTemp[0] = 0x18;
			ECBLKTemp[1] = ReadID;

			if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,2,&ECBLKTemp[0],0,&ECBLKTemp[0]))
			{
				//3. GET RETURN
				if (!I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,0,&ECBLKTemp[0],3,&ECBLKTemp[0]))	{ continue; }

				FLASH_PART_ID = ECBLKTemp[0];
				FLASH_WRITE_CMD = 0x02;
				FLASH_READ_CMD	= 0x0B;
				FLASH_ERASE_CMD = 0x20;
				FLASH_ERASE_SIZE = 0x04*1024;

				for (tmp=0; tmp<(sizeof(PARTTBL)/sizeof(sSpi)); tmp++)
				{
					if (FLASH_PART_ID == PARTTBL[tmp].PartID)
					{
						FLASH_WRITE_CMD = PARTTBL[tmp].Program;
						FLASH_READ_CMD = PARTTBL[tmp].FastRead;
						FLASH_ERASE_CMD = PARTTBL[tmp].Erase;
						FLASH_ERASE_SIZE = PARTTBL[tmp].EraseSize*1024;
						return 1;
					}
				}
			}
		}
	}

	return 0;
}




BYTE vSector_erase(WORD sector_index)
{
	BYTE rty_cnt;
	BYTE erase_ok;
	erase_ok = 0;

	for (rty_cnt = 0; rty_cnt<RTYT; rty_cnt ++)
	{
		if (!FSPIWaitFree())	{ continue; }

		if (!FSPIWriteEnable())	{ continue; }

		if (!FSPIWaitFree())	{ continue; }

		ECBLKTemp[0] = 0x17;
		ECWTemp0 = sector_index*(FLASH_ERASE_SIZE/BASE_FLASH_BUF_SIZE);

		if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,1,&ECBLKTemp[0],0,&ECBLKTemp[0]))
		{
			ECBLKTemp[0] = 0x18;
			ECBLKTemp[1] = FLASH_ERASE_CMD;
			ECBLKTemp[2] = (ECWTemp0>>8)&0xFF;
			ECBLKTemp[3] = (ECWTemp0&0xFF);
			ECBLKTemp[4] = 0;

			if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,5,&ECBLKTemp[0],0,&ECBLKTemp[0]))
			{
				erase_ok = 1;
				rty_cnt = RTYT;
			}
		}
	}

	for (rty_cnt = 0; rty_cnt<RTYT; rty_cnt ++)
	{
		if (!FSPIWaitFree()) { continue; }

		rty_cnt = RTYT;
	}

	return erase_ok;
}

BYTE vReadSpiToBuf(WORD sector_index,BYTE index2)
{
#if 1
	BYTE ret = 0;
	WORD tmp = (FLASH_ERASE_SIZE/256);

	if (IS_MASK_SET(MCU_DBG0,FORCE_ROM_CLR))
	{
		return 0;
	}

	if (sector_index == (FLASH_TOTAL_BLOCK-1)) // R0 position
	{
		if (IS_MASK_SET(MCU_DBG0,FORCE_R0_CLR))
		{
			return 0;
		}

		if (index2 == 0)
		{
			for (ECWTemp0 = 0 ; ECWTemp0 < 256 ; ECWTemp0++)
			{
				SPIBuffer[ECWTemp0] = BIOSR0Data[ECWTemp0];

				if (SPIBuffer[ECWTemp0]!=0xFF)
				{
					ret = 1;
				}
			}

			return ret;
		}
		else
		{
			return 0;
		}
	}

	ECWTemp0 = (sector_index*tmp) + index2;
	ECBTemp1 =  BASEFW_SPI_BASE_ADDRESSH + ((ECWTemp0>>8)&0xFF)	;
	ECBTemp2 =  BASEFW_SPI_BASE_ADDRESSM + (ECWTemp0&0xFF)	;
	ECBTemp3 =  BASEFW_SPI_BASE_ADDRESSL	;
	Do_SPI_Read_256Bytes(&SPIBuffer,ECBTemp1,ECBTemp2,ECBTemp3);

	for (ECWTemp0 = 0 ; ECWTemp0 < 256 ; ECWTemp0++)
	{
		if (SPIBuffer[ECWTemp0]!=0xFF)
		{
			return 1;
		}
	}

	return 0;
#else

	//for test , flash all
	for (ECWTemp0 = 0 ; ECWTemp0 < 256 ; ECWTemp0++)
	{
		SPIBuffer[ECWTemp0] = ECWTemp0;
	}

	return 1;
#endif
}


BYTE vWriteBufToAAIFlash(WORD sector_index,BYTE index2)
{
	WORD sectornum;
	WORD Buf_index;
	BYTE rty_cnt;
	BYTE dis_rty;
	BYTE program_err = 0;
	sectornum = 0;
	Buf_index = 0;

	for (rty_cnt = 0; rty_cnt < RTYT ; rty_cnt++)
	{
		Buf_index = sectornum;
		ECWTemp1 = sector_index*(FLASH_ERASE_SIZE/BASE_FLASH_BUF_SIZE)+index2;

		if (!FSPIWaitFree())	{ continue; }

		if (!FSPIWriteEnable())	{ continue; }

		ECBLKTemp[0] = 0x17;

		if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,1,&ECBLKTemp[0],0,&ECBLKTemp[0]))
		{
			ECBLKTemp[0] = 0x18;
			ECBLKTemp[1] = FLASH_WRITE_CMD;
			ECBLKTemp[2] = ((ECWTemp1>>8) & 0xFF);
			ECBLKTemp[3] = (ECWTemp1&0xFF);
			ECBLKTemp[4] = 0;
			ECBLKTemp[5] = SPIBuffer[0];
			ECBLKTemp[6] = SPIBuffer[1];

			if (!I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,7,&ECBLKTemp[0],0,&ECBLKTemp[0])) { continue; }

			if (!FSPIWaitFree()) { continue; }

			SPIBuffer[1] = FLASH_WRITE_CMD;

			if (!I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,255,&SPIBuffer[1],0,&ECBLKTemp[0])) { continue; }

			SPIBuffer[1] = ECBLKTemp[6];
		}

		for (dis_rty = 0 ; dis_rty < RTYT ; dis_rty++)
		{
			if (!FSPIWriteDisable())	{ continue; }

			dis_rty = RTYT;
		}

		if (program_err)	{ continue; }

		return 1;
	}

	//if( rty_cnt >= 10 )	return 0;
	return 0;
}


void vReadFromEFlash(WORD sector_index,BYTE index2)
{
	WORD sectornum;
	//BYTE rty_cnt;
	BYTE rty_cnt2;
	sectornum = 0;

	while (sectornum < BASE_FLASH_BUF_SIZE)
	{
		MBOXI2CTEMP[sectornum] = 0x55;
		sectornum+=1;
	};

	sectornum = 0;

	rty_cnt2 = 0;

	//for (rty_cnt=0; rty_cnt <RTYT ; rty_cnt ++)
	{
		while ((sectornum < BASE_FLASH_BUF_SIZE)&&(rty_cnt2<RTYT))
		{
			ECBLKTemp[0] = 0x17;
			rty_cnt2++;

			if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,1,&ECBLKTemp[0],0,&ECBLKTemp[0]))
			{
				ECBLKTemp[0] = 0x18;
				ECWTemp1 = sector_index*(FLASH_ERASE_SIZE/BASE_FLASH_BUF_SIZE)+index2;
				ECBLKTemp[1] = FLASH_READ_CMD;
				ECBLKTemp[2] = (ECWTemp1>>8)&0xFF;
				ECBLKTemp[3] = ECWTemp1&0xFF;
				ECBLKTemp[4] = 0;
				ECBLKTemp[5] = 0;	//Dummy

				if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,6,&ECBLKTemp[0],0,&ECBLKTemp[0]))
				{
					if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUFlashAddr,0,&ECBLKTemp[0],256,&MBOXI2CTEMP[0]))
					{
						sectornum += 256;
						rty_cnt2--;
					}
				}
			}
		}
	}
}

BYTE VerifyWriteError()
{
	WORD sectornum;

	for (sectornum=0; sectornum<BASE_FLASH_BUF_SIZE; sectornum++)
	{
		if (MBOXI2CTEMP[sectornum]!=SPIBuffer[sectornum])
		{
			return 1;
		}
	}

	return 0;
}

BYTE FSPIExitFollow(void)
{
	BYTE rty_cnt;
	//BYTE Status;
	MCU_RESET_ON();
	DelayXms(10);
	MCU_RESET_OFF();
#if 0

	if (FLASH_PART_ID != ITE)
	{
		// SET MIRROR
		for (rty_cnt = 0 ; rty_cnt<RTYT; rty_cnt++)
		{
			if (i2ec_writebyte(0x1063,0x08))	{ break; }
		}

		for (rty_cnt = 0 ; rty_cnt<RTYT; rty_cnt++)
		{
			if (i2ec_writebyte(0x1063,0x18)) { break; }
		}
	}

	// SET EWDT NOW
	for (rty_cnt = 0 ; rty_cnt<RTYT; rty_cnt++)
	{
		if (i2ec_writebyte(0x1F09,0x00))	{ break; }
	}

	for (rty_cnt = 0 ; rty_cnt<RTYT; rty_cnt++)
	{
		if (i2ec_writebyte(0x1F06,0x01))	{ break; }
	}

	for (rty_cnt = 0 ; rty_cnt<RTYT; rty_cnt++)
	{
		if (i2ec_writebyte(0x1F01,0x20))	{ break; }
	}

	for (rty_cnt = 0 ; rty_cnt<RTYT; rty_cnt++)
	{
		if (i2ec_writebyte(0x1F07,0x5D))	{ break; }
	}

#endif
	return 1;
}
//#define FLASH_LED_BLINK		0


BYTE Flash_Mcu_Process(BYTE mode)
{
	WORD cnt2 = 0;
	WORD current_index = 0;
	WORD TEMP = 0;
	BYTE Flash_rty = 0;
	BYTE need_update_bbk = 0;
	BYTE follow = 0;
	//BYTE GPIO_STATUS = 0;
	BYTE flash_done = FALSE;
#if ECRealTimeExternalWDT
	DisableExternalWDT();
#endif

	for (cnt2 = 0 ; cnt2 < RTYT; cnt2++)
	{
		follow = FSPIEnterFollow();

		if (follow)
		{
			break;
		}
	}

	if (follow)
	{
		if (!FSPIReadID())
		{
			follow = 0;
		}
	}

	if (follow)
	{
		//FSPIReadID();
		//Mirror_SPILink();
		Do_SPI_Read_ID();
		FLASH_TOTAL_BLOCK = (BASE_FLASH_TOTAL_SIZE/(FLASH_ERASE_SIZE/1024));
		//FLASH_TOTAL_BLOCK = 256;
		current_index = 0;
		TEMP = (FLASH_ERASE_SIZE/((WORD)BASE_FLASH_BUF_SIZE));
		//#if FLASH_LED_BLINK
		//i2ec_writebyte(0x1610,0x40);	//Led
		//i2ec_readbyte(0x1601,&GPIO_STATUS);
		//#endif
		need_update_bbk = 0;

		if (mode == MCU_UPDATE_ALL)
		{
			for (cnt2 = 0 ; cnt2 < TEMP ; cnt2++)
			{
				vReadSpiToBuf(0,cnt2);
				vReadFromEFlash(0,cnt2);

				if (VerifyWriteError())
				{
					need_update_bbk = 1;
					cnt2 = TEMP+1;
				}
			}

			if (need_update_bbk)
			{
				current_index = 0;
			}
			else
			{
				current_index = 1;
			}
		}

		if (mode == MCU_UPDATE_R0DATA)
		{
			current_index = (FLASH_TOTAL_BLOCK-1);
		}

		// ++ for erase 0K
		if (current_index==0x00)
		{
			vSector_erase(current_index);
			current_index = 1;
		}

		while (current_index < FLASH_TOTAL_BLOCK)
		{
			//#if FLASH_LED_BLINK
			//((GPIO_STATUS)^=(BIT0));
			//i2ec_writebyte(0x1601,GPIO_STATUS);	//Led
			//#endif
			vSector_erase(current_index);

			for (cnt2 = 0 ; cnt2 < TEMP ; cnt2++)
			{
				if (vReadSpiToBuf(current_index,cnt2))
				{
					if (!vWriteBufToAAIFlash(current_index,cnt2))
					{
						cnt2 = TEMP;
						Flash_rty+=1;
					}
					else
					{
						vReadFromEFlash(current_index,cnt2);

						if (VerifyWriteError())
						{
							cnt2 = TEMP;
							Flash_rty+=1;
						}
					}
				}

				if (cnt2 == (TEMP-1))
				{
					Flash_rty = 0;
					current_index+=1;

					if (current_index == (FLASH_TOTAL_BLOCK))
					{
						if (mode == MCU_UPDATE_ALL)
						{
							current_index = 0x00;
						}
						else
						{
							flash_done = TRUE;
							break;
						}

						//break;
					}
					else if (current_index == (0x01))
					{
						flash_done = TRUE;
						break;
					}

					//if (current_index == (FLASH_TOTAL_BLOCK))
					//{
					//	flash_done = TRUE;
					//	break;
					//}
				}
			}

			if ((Flash_rty > FLASHRTYTIME)||flash_done)
			{
				break;
			}
		}

		//Mirror_SPITriState();
		FSPIExitFollow();
	}
	else
	{
		FSPIExitFollow();
	}

	//RamDebug(0xFA);
	//RamDebug(flash_done);
#if ECRealTimeExternalWDT
	EnableExternalWDT();
#endif
	return flash_done;
}


void iTEMCU_GetRomVersion(void)
{
	BYTE i ;
	//Mirror_SPILink();
	Do_SPI_Read_ID();
	ECBTemp1 =  BASEFW_VER_SPI_BASE_ADDRESSH;
	ECBTemp2 =  BASEFW_VER_SPI_BASE_ADDRESSM;
	ECBTemp3 =  BASEFW_VER_SPI_BASE_ADDRESSL;
	Do_SPI_Read_256Bytes(&SPIBuffer,ECBTemp1,ECBTemp2,ECBTemp3);

	for (i = 0 ; i < 6 ; i++)
	{
		MCU_Fw_Rom_Ver[i] = SPIBuffer[i+6] ;
	}

	//Mirror_SPITriState();
}

void iTEMCU_GetRomR0(void)
{
	BYTE i ;
	CLEAR_MASK(MCU_CTRL1,BiosHasR0);
	Mirror_SPILink();
	Do_SPI_Read_ID();
	ECBTemp1 =  AMPR0_ADDRESSH;
	ECBTemp2 =  AMPR0_ADDRESSM;
	ECBTemp3 =  AMPR0_ADDRESSL;
	Do_SPI_Read_256Bytes(&BIOSR0Data,ECBTemp1,ECBTemp2,ECBTemp3);
	Mirror_SPITriState();
	i = BIOSR0Data[0] ;

	if ((BIOSR0Data[i]==0xDD)&&(BIOSR0Data[i-1]==0xCC))
	{
		//Get R0
		SET_MASK(MCU_CTRL1,BiosHasR0);
		BIOSR0Len = (BIOSR0Data[2]<<8) + BIOSR0Data[1];
		BIOSR0ChkSum = BIOSR0Data[3+BIOSR0Len];
	}
}



BYTE iTEMCU_GetFwVersion(void)
{
	BYTE i;
	BYTE SEND[6];
	SEND[0] = _ACPI_WMI_CMD_RBLK;
	SEND[2] = 0x0D;
	SEND[1] = 0xF0;

	if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUOemAddr,3,&SEND[0],0,&ECBLKTemp[0]))
	{
		SEND[0] = _ACPI_WMI_CMD_RBLK_RET;

		if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUOemAddr,1,&SEND[0],6,&ECBLKTemp[0]))
		{
			for (i = 0 ; i < 6 ; i ++)
			{
				MCU_Fw_Ver[i] = ECBLKTemp[i];
			}

			return TRUE;
		}
	}
	else
	{
	}

	return FALSE;
}


//------------------------------------------------------------
// Hook 500ms loop
//------------------------------------------------------------
void Oem_iTEMCU_CtrlCenter(void)
{
	BYTE ret;
	BYTE i;
	BYTE mode = 0;

	if (MCU_Wait_Dbc)
	{
		MCU_Wait_Dbc--;
		return;
	}

	if (IS_MASK_SET(MCU_DBG0,FORCE_Triger_Flash_Cmd))
	{
		CLEAR_MASK(MCU_DBG0,FORCE_Triger_Flash_Cmd);
		CLEAR_MASK(SYS_FLAG,McuNeedupdate+McuupdateDone+McuupdateFail);
		MCU_CTRL0 = 0;
		SET_MASK(MCU_CTRL0,MCU_UPDATE);
		return;
	}

	if (MCU_DBG3==0x80)
	{
		i2ec_readbyte(MCU_DBG4,&MCU_DBG5);
		MCU_DBG3=0;
	}
	else if (MCU_DBG3==0x81)
	{
		i2ec_writebyte(MCU_DBG4,MCU_DBG5);
		MCU_DBG3=0;
	}

	if (IS_MASK_SET(MCU_CTRL0,MCU_UPDATE+MCU_UPDATE_R0))
		//if (IS_MASK_SET(MCU_CTRL0,MCU_UPDATE)&&SystemIsS5)
	{
		CLEAR_MASK(MCU_CTRL0,MCU_ROM_VER+MCU_FW_VER+MCU_INIT_DONE+MCU_GETR0_DONE);
		MCU_SYS_MISC4 = 0;
		MCU_PWRSTATUS = 0;
		MCU_SYS_MISC3 = 0;
		MCU_AMPID = 0;
		MCU_SETAMPSTEP = 0;
		MCU_GPIOStat = 0;
		McuR0Len = 0;
		McuR0ChkSum = 0;

		for (i = 0; i < 6 ; i++)
		{
			MCU_Fw_Ver[i] = 0x00;
		}

		if (IS_MASK_SET(MCU_CTRL0,MCU_UPDATE_R0))
		{
			mode = MCU_UPDATE_R0DATA;
		}
		else
		{
			mode = MCU_UPDATE_ALL;
		}

		ret = Flash_Mcu_Process(mode);
		SET_MASK(SYS_FLAG,McuupdateDone);

		if (ret)
		{
			CLEAR_MASK(MCU_CTRL0,MCU_UPDATE);
			CLEAR_MASK(MCU_CTRL0,MCU_UPDATE_R0);
			CLEAR_MASK(SYS_FLAG,McuupdateFail);
#if (Support_PD_Ctrl)

			if (PD_IcInitDelayCnt)
			{
				PD_IcInitDelayCnt = 0;
			}

#endif
			MCU_Wait_Dbc = 5;
		}
		else
		{
			if (SystemIsS0)
			{
				CLEAR_MASK(MCU_CTRL0,MCU_UPDATE);
				SET_MASK(SYS_FLAG,McuNeedupdate);
				SET_MASK(SYS_FLAG,McuupdateFail);
			}
			else
			{
				// update again.
				CLEAR_MASK(SYS_FLAG,McuupdateDone);

				if (MCU_Retry_Cnt < 3)
				{
					MCU_Retry_Cnt++;

					if (MCU_Retry_Cnt==3)
					{
						SET_MASK(MCU_CTRL0,MCU_INIT_FAIL);
						CLEAR_MASK(MCU_CTRL0,MCU_UPDATE);
						SET_MASK(SYS_FLAG,McuupdateFail);
						SET_MASK(SYS_FLAG,McuNeedupdate);
					}
				}
				else
				{
					MCU_RESET();
				}
			}
		}

		return;
	}

	if (IS_MASK_SET(SYS_FLAG,McuupdateFail)
			|| IS_MASK_SET(MCU_CTRL0,MCU_INIT_FAIL))
	{
		//McuupdateFail Clear when " S0 to Sx " or "LPC reset "
		return;
	}

	if (IS_MASK_CLEAR(MCU_CTRL0,MCU_INIT_DONE)) // if MCU not init ok
	{
		Oem_iTEMCU_init();

		if (IS_MASK_CLEAR(MCU_CTRL0,MCU_INIT_DONE))
		{
			return;
		}

		//		MCU_SYNC_Dbc = 20;
		wMCU_SYNC_Dbc_2 = 398; // for Wikus/X3C
	}

	if (IS_MASK_CLEAR(MCU_CTRL0,MCU_GETR0_DONE))
	{
		Oem_iTEMCU_SyncR0();

		if (IS_MASK_CLEAR(MCU_CTRL0,MCU_GETR0_DONE))
		{
			return;
		}
	}

	if (IS_MASK_CLEAR(MCU_CTRL0,MCU_INIT_FAIL))
	{
		//MCU_SYNC_Dbc++;
		wMCU_SYNC_Dbc_2++; // for Wikus/X3C

		//		if ((MCU_SYNC_Dbc>20)||IS_MCU_IntTrigger()) // 500ms * 20 = 10sec. (5sec on, 5sc off)
		//	if ((MCU_SYNC_Dbc>20))	//winflash test

		if ((wMCU_SYNC_Dbc_2 > 400)||IS_MCU_IntTrigger()) // 500ms * 400 = 200sec. (100sec on, 100sec off)
		{
			if (Oem_iTEMCU_SyncAll())
			{
				//MCU_SYNC_Dbc = 0;
				wMCU_SYNC_Dbc_2 = 0; // for Wikus/X3C
			}
		}
	}

#if 0

	if ((MCU_PWRSTATUS!=SysPowState)&&(SystemIsS0||SystemIsS3||SystemIsS5))
	{
		Oem_iTEMCU_WritePwrStatus();
	}

	if (IS_MASK_SET(SYS_MISC3,AmpVerbTBOk)!=IS_MASK_SET(MCU_SYS_MISC3,AmpVerbTBOk))
	{
		Oem_iTEMCU_WriteAmpVerbStatus();
	}

#endif
}


void Oem_iTEMCU_init(void)
{
	BYTE ret;
	BYTE i;
	BYTE temp;

	// 1. Get Version
	if (IS_MASK_CLEAR(MCU_CTRL0,MCU_ROM_VER))
	{
		iTEMCU_GetRomVersion();
		SET_MASK(MCU_CTRL0,MCU_ROM_VER);
	}

	// 2. Get Amp Version
	if (IS_MASK_CLEAR(MCU_CTRL0,MCU_INIT_DONE))
	{
		ret = iTEMCU_GetFwVersion();

		if (ret)
		{
			SET_MASK(MCU_CTRL0,MCU_FW_VER);
		}
		else
		{
			if (i2ec_readbyte(0x1612,&temp))	//MCU PortA2_Ctrl = INPUT PULLDN
			{
				if (temp!=(INPUT+PULL_DW))
				{
					SET_MASK(MCU_CTRL0,MCU_UPDATE);
				}
			}
			else
			{
				SET_MASK(MCU_CTRL0,MCU_UPDATE);
			}
		}
	}

	// 3. Get Amp Init Status
	if (ret)
	{
		for (i = 0 ; i < 6 ; i++)
		{
			if (MCU_Fw_Ver[i]!=MCU_Fw_Rom_Ver[i])
			{
				// SET FLASH FLAG.
				SET_MASK(SYS_FLAG,McuNeedupdate);
				SET_MASK(MCU_CTRL0,MCU_INIT_DONE);
				//SET_MASK(MCU_CTRL0,MCU_UPDATE);
				//CLEAR_MASK(MCU_CTRL0,MCU_ROM_VER+MCU_FW_VER);
			}
			else
			{
				SET_MASK(MCU_CTRL0,MCU_INIT_DONE);
			}
		}
	}
}

void Oem_iTEMCU_SyncR0(void)
{
	BYTE i;
	BYTE SEND[6];
	BYTE ret;
	SEND[0] = _ACPI_WMI_CMD_RBLK;
	SEND[2] = 0x0B;
	SEND[1] = 0x04;
	ret = 0;
	CLEAR_MASK(MCU_CTRL0,MCU_GETR0_DONE);

	if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUOemAddr,3,&SEND[0],0,&ECBLKTemp[0]))
	{
		SEND[0] = _ACPI_WMI_CMD_RBLK_RET;

		if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUOemAddr,1,&SEND[0],4,&ECBLKTemp[0]))
		{
			MCU_SYS_MISC4	= ECBLKTemp[0];
			McuR0Len	= (ECBLKTemp[1]<<8);
			McuR0Len	+= ECBLKTemp[2];
			McuR0ChkSum	= ECBLKTemp[3];
			SET_MASK(MCU_CTRL0,MCU_GETR0_DONE);
		}
	}

	if (IS_MASK_SET(MCU_CTRL0,MCU_GETR0_DONE))
	{
		//if((McuR0ChkSum!=BIOSR0ChkSum) ||(McuR0Len!=BIOSR0Len)|| (IS_MASK_SET(MCU_SYS_MISC4,McuHasWrongR0)))
		//if (BIOSR0Len&& ((McuR0ChkSum!=BIOSR0ChkSum) ||(McuR0Len!=BIOSR0Len)))
		if ((McuR0ChkSum!=BIOSR0ChkSum) ||(McuR0Len!=BIOSR0Len))
		{
			SET_MASK(MCU_CTRL0,MCU_UPDATE_R0);
			//SET_MASK(MCU_CTRL2,MCU_UPDATE_R0); //FOR TEST
		}
	}
}



void Oem_iTEMCU_RstInit(void) // call from CORE_MAIN.C
{
	BYTE i;
	BYTE SEND[6];
	iTEMCU_GetRomR0();
	CLEAR_MASK(MCU_CTRL0,MCU_ROM_VER+MCU_FW_VER+MCU_INIT_FAIL);
	MCU_Retry_Cnt = 0;

	if (IS_MCU_Busy())
	{
		// MCU Load Fw
		// Wait a while and then get other info
		MCU_Wait_Dbc = 6;
	}
	else
	{
		SEND[0] = _ACPI_WMI_CMD_RBYTE;
		SEND[2] = 0x0B;
		SEND[1] = 0xFD;

		if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUOemAddr,3,&SEND[0],0,&ECBLKTemp[0]))
		{
			SEND[0] = _ACPI_WMI_CMD_RBYTE;

			if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUOemAddr,1,&SEND[0],1,&ECBLKTemp[0]))
			{
				MCU_GPIOStat	= ECBLKTemp[0];

				if (IS_MASK_SET(MCU_GPIOStat,GPIO_Valid))
				{
					if (IS_MASK_CLEAR(MCU_GPIOStat,GPIO_5vS5))
					{
						MCU_Wait_Dbc = 10;
						return;
					}
				}
				else
				{
#if (HP_TWO_STEPS_RESET_TIMER)

					if ((ShutDnCause == SC_ExtWatchDog_by_PWR_BTN)
							|| (ShutDnCause == SC_ExtWatchDog))
#else
					if (ShutDnCause == SC_ExtWatchDog)
#endif
					{
						MCU_Wait_Dbc = 0;
						return;
					}
				}
			}
		}

		// To avoid update MCU, due to MCU should be ready at last time.
		if (ShutDnCause == SC_ECPWRSWTimeOut)
		{
			MCU_Wait_Dbc = 10;
			// re-check version again.
			CLEAR_MASK(MCU_CTRL0,MCU_ROM_VER+MCU_FW_VER+MCU_INIT_DONE+MCU_GETR0_DONE);
			return;
		}

		SET_MASK(MCU_CTRL0,MCU_UPDATE);
		//SET_MASK(MCU_CTRL0,BIT5);
		CLEAR_MASK(MCU_CTRL0,MCU_ROM_VER+MCU_FW_VER);
	}

	//Get SPI R0
}



BYTE Oem_iTEMCU_SyncAll(void)
{
	BYTE i;
	BYTE SEND[6];
	BYTE ret;
	SEND[0] = _ACPI_WMI_CMD_RBLK;
	SEND[2] = 0x0B;
	SEND[1] = 0x00;
	ret = 0;

	if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUOemAddr,3,&SEND[0],0,&ECBLKTemp[0]))
	{
		SEND[0] = _ACPI_WMI_CMD_RBLK_RET;

		if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUOemAddr,1,&SEND[0],4,&ECBLKTemp[0]))
			//if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUOemAddr,1,&SEND[0],8,&ECBLKTemp[0]))
		{
			MCU_PWRSTATUS	= ECBLKTemp[0];
			MCU_SYS_MISC3	= ECBLKTemp[1];
			MCU_AMPID		= ECBLKTemp[2];
			MCU_SETAMPSTEP	= ECBLKTemp[3];
			//MCU_SYS_MISC4	= ECBLKTemp[4];
			//McuR0Len	= (ECBLKTemp[5]<<8);
			//McuR0Len	+= ECBLKTemp[6];
			//McuR0ChkSum	= ECBLKTemp[7];
			ret = 1;
		}
	}

	SEND[0] = _ACPI_WMI_CMD_RBYTE;
	SEND[2] = 0x0B;
	SEND[1] = 0xFD;

	if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUOemAddr,3,&SEND[0],0,&ECBLKTemp[0]))
	{
		SEND[0] = _ACPI_WMI_CMD_RBYTE;

		if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUOemAddr,1,&SEND[0],1,&ECBLKTemp[0]))
		{
			MCU_GPIOStat	= ECBLKTemp[0];
			ret = 2;
		}
	}

	if (ret==2)
	{
		return TRUE;
	}

	return FALSE;
}

void codedelay(BYTE xMs)
{
	BYTE i,j;

	for (j = 0 ; j < xMs ; j++)
		for (i = 0 ; i < 66; i++)
		{
			WNCKR = 0x00;    // Delay 15.26 us
		}
}

BYTE Oem_iTEMCU_acpi_smbus_transfer(BYTE mode)
{
	BYTE i ;
	BYTE wr_len = 0;
	BYTE rd_len = 0;
	MBOXI2CTEMP[0] = _ACPI_WMI_CMD_WPAGE;
	MBOXI2CTEMP[2] = 0x0A;
	MBOXI2CTEMP[1] = 0x00;
	MBOXI2CTEMP[3] = MBox_Cmd_RW_SMBus;	//0xA00
	MBOXI2CTEMP[3+5] = 0x00;	//0xA05		//MBox_SMB_BCNT

	if (mode == SMbusWB)
	{
		MBOXI2CTEMP[3+1] = MBox_SMB_PRTC_WriteByte;	//0xA01	MBox_SMB_PRTC
		MBOXI2CTEMP[3+7] = SMB_DATA;		//0xA07 MBox_SMB_DATA_BaseAddr
		wr_len = 11;
		rd_len = 3;
	}
	else if (mode == SMbusRB)
	{
		MBOXI2CTEMP[3+1] = MBox_SMB_PRTC_ReadByte;	//0xA01
		wr_len = 10;
		rd_len = 8;
	}
	else if (mode == SMbusWW)
	{
		MBOXI2CTEMP[3+1] = MBox_SMB_PRTC_WriteWord;	//0xA01
		MBOXI2CTEMP[3+7] = SMB_DATA;			//0xA07 MBox_SMB_DATA_BaseAddr
		MBOXI2CTEMP[3+8] = SMB_DATA1[0];		//0xA08 MBox_SMB_DATA_BaseAddr
		wr_len = 12;
		rd_len = 3;
	}
	else if (mode == SMbusRW)
	{
		MBOXI2CTEMP[3+1] = MBox_SMB_PRTC_ReadWord;	//0xA01
		wr_len = 10;
		rd_len = 9;
	}
	else if (mode == SMbusWBK)
	{
		MBOXI2CTEMP[3+1] = MBox_SMB_PRTC_WriteBlock;	//0xA01
		MBOXI2CTEMP[3+5] = SMB_BCNT;	//0xA05		//MBox_SMB_BCNT
		MBOXI2CTEMP[3+7] = SMB_DATA;

		if (SMB_BCNT>32)
		{
			return 0;
		}

		for (i = 0 ; i < (SMB_BCNT-1) ; i++)
		{
			MBOXI2CTEMP[3+8+i] = SMB_DATA1[i];
		}

		wr_len = 10+SMB_BCNT;
		rd_len = 3;
	}
	else if (mode == SMbusRBK)
	{
		MBOXI2CTEMP[3+1] = MBox_SMB_PRTC_ReadBlock;	//0xA01
		wr_len = 10;
		rd_len = 6;
	}
	else
	{
		return 0;
	}

	MBOXI2CTEMP[3+2] = MBox_SMB_STS_Fail;		//0xA02	//MBox_SMB_STS
	MBOXI2CTEMP[3+3] = SMB_ADDR;	//0xA03		//MBox_SMB_ADDR
	MBOXI2CTEMP[3+4] = SMB_CMD;	//0xA04		//MBox_SMB_CMD
	MBOXI2CTEMP[3+6] = 0x02;	//0xA06		//MBox_SMB_Channel		5211 MCU to AMP channel

	if (!I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUOemAddr,wr_len,&MBOXI2CTEMP[0],0,&ECBLKTemp[0]))
	{
		return 0;
	}

	codedelay(20);
	MBOXI2CTEMP[0] = _ACPI_WMI_CMD_RBLK;
	MBOXI2CTEMP[2] = 0x0A;
	MBOXI2CTEMP[1] = 0x00;

	if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUOemAddr,3,&MBOXI2CTEMP,0,&MBOXI2CTEMP[0]))
	{
		MBOXI2CTEMP[0] = _ACPI_WMI_CMD_RBLK_RET;

		if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUOemAddr,1,&MBOXI2CTEMP[0],rd_len,&MBOXI2CTEMP[0]))
		{
			if (MBOXI2CTEMP[2] != MBox_SMB_STS_OK)
			{
				return 0;
			}

			if (rd_len<=3) //write command
			{
				return 1;
			}
			else if (mode == SMbusRB)
			{
				SMB_DATA = MBOXI2CTEMP[7];
				return 1;
			}
			else if (mode == SMbusRW)
			{
				SMB_DATA = MBOXI2CTEMP[7];
				SMB_DATA1[0] = MBOXI2CTEMP[8];
				return 1;
			}
			else if (mode == SMbusRBK)	// get byte cnt
			{
				SMBusBCunt_BackUp = MBOXI2CTEMP[5];
				rd_len = SMBusBCunt_BackUp;
				MBOXI2CTEMP[0] = _ACPI_WMI_CMD_RBLK;
				MBOXI2CTEMP[2] = 0x0A;
				MBOXI2CTEMP[1] = 0x07;

				if (rd_len>32)
				{
					rd_len = 32;
				}

				if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUOemAddr,3,&MBOXI2CTEMP,0,&MBOXI2CTEMP[0]))
				{
					MBOXI2CTEMP[0] = _ACPI_WMI_CMD_RBLK_RET;

					if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUOemAddr,1,&MBOXI2CTEMP[0],rd_len,&SMB_DATA))
					{
						return 1;
					}
				}
			}
		}
	}

	return 0;
}

#if 0
BYTE Oem_iTEMCU_WritePwrStatus(void)
{
	BYTE i;
	BYTE SEND[6];
	SEND[0] = _ACPI_WMI_CMD_WBYTE;
	SEND[2] = 0x0B;
	SEND[1] = 0x00;
	SEND[3] = SysPowState;

	if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUOemAddr,4,&SEND[0],0,&ECBLKTemp[0]))
	{
		MCU_PWRSTATUS	= SysPowState;
		return TRUE;
	}

	return FALSE;
}

BYTE Oem_iTEMCU_WriteAmpVerbStatus(void)
{
	BYTE i;
	BYTE SEND[6];
	SEND[0] = 0x30;

	if (IS_MASK_SET(SYS_MISC3,AmpVerbTBOk))
	{
		SEND[1] = 0x80;
	}
	else
	{
		SEND[1] = 0x00;
	}

	if (I2CCompatibleWrite2Read(iTEMCUSmbCh,iTEMCUOemAddr,2,&SEND[0],0,&ECBLKTemp[0]))
	{
		if (IS_MASK_SET(SYS_MISC3,AmpVerbTBOk))
		{
			SET_MASK(MCU_SYS_MISC3,AmpVerbTBOk);
		}
		else
		{
			CLEAR_MASK(MCU_SYS_MISC3,AmpVerbTBOk);
		}

		return TRUE;
	}

	return FALSE;
}
#endif


#endif



