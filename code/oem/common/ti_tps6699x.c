/*
 * Copyright (c) 2022 – 2023 Texas Instruments Incorporated
 *
 * All rights reserved not granted herein.
 * Limited License.
 *
 * Texas Instruments Incorporated grants a world-wide, royalty-free,
 * non-exclusive license under copyrights and patents it now or hereafter
 * owns or controls to make, have made, use, import, offer to sell and sell ("Utilize")
 * this software subject to the terms herein.  With respect to the foregoing patent
 * license, such license is granted  solely to the extent that any such patent is necessary
 * to Utilize the software alone.  The patent license shall not apply to any combinations which
 * include this software, other than combinations with devices manufactured by or for TI (“TI Devices”).
 * No hardware patent is licensed hereunder.
 *
 * Redistributions must preserve existing copyright notices and reproduce this license (including the
 * above copyright notice and the disclaimer and (if applicable) source code license limitations below)
 * in the documentation and/or other materials provided with the distribution
 *
 * Redistribution and use in binary form, without modification, are permitted provided that the following
 * conditions are met:
 *
 *   * No reverse engineering, decompilation, or disassembly of this software is permitted with respect to any
 *     software provided in binary form.
 *   * any redistribution and use are licensed by TI for use only with TI Devices.
 *   * Nothing shall obligate TI to provide you with source code for the software licensed and provided to you in object code.
 *
 * If software source code is provided to you, modification and redistribution of the source code are permitted
 * provided that the following conditions are met:
 *
 *   * any redistribution and use of the source code, including any resulting derivative works, are licensed by
 *     TI for use only with TI Devices.
 *   * any redistribution and use of any object code compiled from the source code and any resulting derivative
 *     works, are licensed by TI for use only with TI Devices.
 *
 * Neither the name of Texas Instruments Incorporated nor the names of its suppliers may be used to endorse or
 * promote products derived from this software without specific prior written permission.
 *
 * DISCLAIMER.
 *
 * THIS SOFTWARE IS PROVIDED BY TI AND TI’S LICENSORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING,
 * BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL TI AND TI’S LICENSORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA,
 * OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

/* TPS6699x Example code
 *
 * tps6699x.c: This file contains host code to read/write and execute commands on TPS6699x device
 */


#include "..\include.h"
#include "oem_include.h"
#include "ti_config.h"
#include "ti_tps6699x.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if (SUPPORT_TI_6699x_TFU_APPCONFIG)

#define platformWaitInMicroseconds(x)		DelayXms(x)


/**
 * @brief  Implement PICO specific I2C read command
 * @note   Read format
 *         [start] [address] [regNum] [repeat start] [length] [data_1]...[data_n][stop]
 * @param  pdI2cAddress: i2c address of PD device
 * @param  regNum: PD device Host Interface register number
 * @param  length: number of bytes to read from PD register - no error check done on this parameter
 * @param  *data: pointer to the array for storing read register bytes
 * @retval number of bytes read if successful including the register length,
 *         or < 0 for parameter error or i2c error
*/
int platformReadPDregister(int pdI2cAddress, int regNum, int length,uint8_t *data)
{
#if 0

	// i2c write operation to write the HI register number (1 byte) - need repeated start for next transaction
	if (i2c_write_blocking(PICO_I2C_PORT, pdI2cAddress, (uint8_t *) &regNum, 1, true) < 0)
	{
		//if (i2c_write_timeout_per_char_us(PICO_I2C_PORT, pdI2cAddress, (uint8_t *) &regNum, 1, true, I2C_TIMEOUT) < 0) {
		return PICO_ERROR_GENERIC;
	}
	else
	{
		return i2c_read_blocking(PICO_I2C_PORT, pdI2cAddress, data, length, false);
		//return i2c_read_timeout_per_char_us(PICO_I2C_PORT, pdI2cAddress, data, length, false, I2C_TIMEOUT);
	}

#else
	int ret;
	PD_I2C_Write_Buffer[0] = regNum;
	ret =  I2CCompatibleWrite2Read(SmPD_Ch,pdI2cAddress,1,&PD_I2C_Write_Buffer[0],length,data);

	if (ret)
	{
		return length;
	}

	return ret;
#endif
}

/**
 * @brief  Implement PICO specific I2C write command
 * @note   Write format
 *         [start] [address] [regNum] [length] [data_1]...[data_n][stop]
 * @param  pdI2cAddress: i2c address of PD device
 * @param  regNum: PD device Host Interface register number
 * @param  length: number of bytes to write to PD register - no error check done on this parameter
 * @param  *data: pointer to the array for sending register bytes
 * @retval -1 if error or > 0 for number of bytes written to PD register including the length byte
*/
int platformWritePDregister(int pdI2cAddress, int regNum, int length, uint8_t *data)
{
#if 0
	int dataSent = 0;
	char dataToWrite[MAX_I2C_BUFFER_LEN + 1];
	dataToWrite[0] = regNum;
	dataToWrite[1] = length;
	memcpy(&dataToWrite[2], data, length);
	// dataSent = i2c_write_blocking(PICO_I2C_PORT, pdI2cAddress, dataToWrite, (length + 2), false);
	dataSent = i2c_write_timeout_per_char_us(PICO_I2C_PORT, pdI2cAddress, dataToWrite, (length + 2), false, I2C_TIMEOUT);

	if (dataSent < 0)
	{
		return PICO_ERROR_GENERIC;
	}
	else
	{
		// Remove the regNum accounted for before sending
		return (dataSent - 1);
	}

#endif
	BYTE ret;
	PD_I2C_Write_Buffer[0] = regNum;
	PD_I2C_Write_Buffer[1] = length;
	memcpy(&PD_I2C_Write_Buffer[2], data, length);
	ret =  I2CCompatibleWrite2Read(SmPD_Ch,pdI2cAddress,(length + 2),&PD_I2C_Write_Buffer[0],0,0);

	if (ret)
	{
		return (length + 1);
	}

	return (-1);
}

/**
 * @brief  Implements PICO specific for Write Stream
 * @note   Streamig format
 *         [start] [address] [data_1]...[data_n] [stop]
 * @param  pdI2cAddress: i2c address of PD device
 * @param  length:  number of bytes to stream - no error check done on this parameter
 * @param  *data: pointer to the array for streaming data
 * @retval -1 if error or >0 for number of bytes written
*/
int platformStreamTFUdata(int pdI2cAddress, int length, uint8_t *data)
{
#if 0
	int retValue;
	retValue = i2c_write_blocking(PICO_I2C_PORT, pdI2cAddress, data, length, false);
	return retValue;
#else
	BYTE ret;
	memcpy(&PD_I2C_Write_Buffer[0], data, length);
	ret =  I2CCompatibleWrite2Read(SmPD_Ch,pdI2cAddress,length,&PD_I2C_Write_Buffer[0],0,0);

	if (ret)
	{
		return length;
	}

	return -1;
#endif
}











/*************************************************************************
                      Generic I2C Functions for PD Communications
**************************************************************************/
/**
 * @brief  Read from PD Device Register
 * @note   Read format of the register is
 *         [start] [address] [regNum] [repeat start] [length] [data_1]...[data_n][stop]
 * @param  pdI2cAddress: i2c address of PD device
 * @param  regNum: PD device Host Interface register number
 * @param  length: number of bytes to read from PD register - no error check done on this parameter
 * @param  *data: pointer to the array for storing read register bytes
 * @retval number of bytes read if successful including the register length,
 *         or -1 for parameter error or i2c error
*/
static int readPDregister(int pdI2cAddress, int regNum, int length, unsigned char *data)
{
	return platformReadPDregister(pdI2cAddress, regNum, length, data);
}

/**
 * @brief  Write to PD Device Register
 * @note   Write format of the register is
 *         [start] [address] [regNum] [length] [data_1]...[data_n][stop]
 * @param  pdI2cAddress: i2c address of PD device
 * @param  regNum: PD device Host Interface register number
 * @param  length: number of bytes to write to PD register - no error check done on this parameter
 * @param  *data: pointer to the array for sending register bytes
 * @retval -1 if error or >0 for number of bytes written to PD register including the length byte
*/
static int writePDregister(int pdI2cAddress, int regNum, int length, unsigned char *data)
{
	return platformWritePDregister(pdI2cAddress, regNum, length, data);
}

/**
 * @brief  Write Stream of Data
 * @note   Streamig format for the device
 *         [start] [address] [data_1]...[data_n] [stop]
 * @param  pdI2cAddress: i2c address of PD device
 * @param  length:  number of bytes to stream - no error check done on this parameter
 * @param  *data: pointer to the array for streaming data
 * @retval -1 if error or >0 for number of bytes written
*/
int streamTFUdata(int pdI2cAddress, int length, unsigned char *data)
{
	return platformStreamTFUdata(pdI2cAddress, length, data);
}

/**
 * @brief  Execute 4CC Command on the PD Device
 * @note   This function implements both blocking and non blocking 4CC Commands. If the input
 *         parameter has No Command Check enabled then the function will not wait for
 *         the command regsiter to clear to 0 or !CMD value. The function will return
 *         TASK_RESULT_SUCCESS for No Command Check if there is no I2C Communication Failure.
 * @param  pdI2cAddress: i2c address of PD device
 * @param  host:    i2c port on which ec is connected
 * @param  inOut: structure holds the cmd, noCmdCheck,
 *                cmdarglen, cmdarg pointer and cmd response
 * @retval 0 if 4cc command is successful else >0 value
*/
t4CCTaskResult Execute4CC(uint8_t pdI2cAddress, tI2cHost host,
						  tCmdInOut inOut)
{
	uint8_t cmdReg = 0, dataReg = 0;
	volatile uint32_t cmdRegReadBack = 0;
	uint8_t dataRegContents[PD_DATA1_LENGTH+1];
	memset(&dataRegContents[0], 0, (PD_DATA1_LENGTH+1));

	if (I2C4_HOST == host)
	{
		cmdReg = PD_CMD3_REG;
		dataReg = PD_DATA3_REG;
	}
	else if (I2C2_HOST == host)
	{
		cmdReg = PD_CMD2_REG;
		dataReg = PD_DATA2_REG;
	}
	else
	{
		cmdReg = PD_CMD1_REG;
		dataReg = PD_DATA1_REG;
	}

	if (NULL != inOut.cmdArgs)
	{
		if ((inOut.cmdArgsLen+1) != writePDregister(pdI2cAddress, dataReg, inOut.cmdArgsLen, inOut.cmdArgs))
		{
			//platformUartPrint("LOG_ERROR:Error Writing PD datax register\n");
			return TASK_RESULT_ERROR;
		}
	}

	if ((PD_CMD1_LENGTH+1) != writePDregister(pdI2cAddress, cmdReg, PD_CMD1_LENGTH, (uint8_t*)&inOut.cmd))
	{
		//platformUartPrint("LOG_ERROR:Error Writing PD cmdx register\n");
		return TASK_RESULT_ERROR;
	}

	if (!inOut.noCmdCheck)
	{
		do
		{
			//platformWaitInMicroseconds((inOut.cmdWaitTimeus?inOut.cmdWaitTimeus:200));
			platformWaitInMicroseconds((inOut.cmdWaitTimeus/1000)+1);

			if ((PD_CMD1_LENGTH+1) != readPDregister(pdI2cAddress, cmdReg, PD_CMD1_LENGTH+1, (uint8_t*)&dataRegContents))
			{
				//platformUartPrint("LOG_ERROR:Error reading PD cmdx register\n");
				return TASK_RESULT_ERROR;
			}

			memcpy((uint8_t*)&cmdRegReadBack, (uint8_t*)&dataRegContents[1], PD_CMD1_LENGTH);
		}
		while ((cmdRegReadBack != 0) &&
				(cmdRegReadBack != (CONV_4CC_TO_WORD('!','C','M','D'))));

		if ((PD_DATA1_LENGTH+1) != readPDregister(pdI2cAddress, dataReg, PD_DATA1_LENGTH+1, (uint8_t*)&dataRegContents))
		{
			//platformUartPrint("LOG_ERROR:Error reading PD datax register\n");
			return TASK_RESULT_ERROR;
		}

		if (TASK_RESULT_SUCCESS == (t4CCTaskResult)dataRegContents[1])
		{
			//SUCCESS_CNT ++;
			if (NULL != inOut.cmdResp)
			{
				memcpy(inOut.cmdResp, &dataRegContents[2], PD_DATA1_LENGTH-2);
			}
		}
	}
	else
	{
		dataRegContents[1] = TASK_RESULT_SUCCESS;
	}

	return (t4CCTaskResult) dataRegContents[1];
}


#if 0
/*************************************************************************
                       PD Controller Abstracted Functions
**************************************************************************/
/**
 * @brief  Read VendorID, DeviceID & UUID register from PD controller
 * @param  pdI2cAddress: i2c address of PD device
 * @retval None
*/
void printID(int pdI2cAddress)
{
	unsigned char id[MAX_I2C_BUFFER_LEN]; // ength of max HI register + 1
	int cnt;

	if ((PD_VENDORID_LENGTH+1) != readPDregister(pdI2cAddress, PD_VENDORID_REG, PD_VENDORID_LENGTH+1, &id[0]))
	{
		platformUartPrint("LOG_ERROR:Error reading PD vendor ID register\n");
	}
	else
	{
		platformUartPrint("LOG_INFO:PD VendorID: %02X.%02X.%02X.%02X\n", id[4],id[3],id[2],id[1]);
	}

	if ((PD_DEVICEID_LENGTH+1) != readPDregister(pdI2cAddress, PD_DEVICEID_REG, PD_DEVICEID_LENGTH+1, &id[0]))
	{
		platformUartPrint("LOG_ERROR:Error reading PD device ID register\n");
	}
	else
	{
		platformUartPrint("LOG_INFO:PD DeviceID: %02X.%02X.%02X.%02X\n", id[4],id[3],id[2],id[1]);
	}

	if ((PD_UUID_LENGTH+1) != readPDregister(pdI2cAddress, PD_UUID_REG, PD_UUID_LENGTH+1, &id[0]))
	{
		platformUartPrint("LOG_ERROR:Error reading PD UUID register\n");
	}
	else
	{
		platformUartPrint("LOG_INFO:PD UUID: ");

		for (cnt=1; cnt <= PD_UUID_LENGTH; cnt++)
		{
			platformUartPrint("%02X", id[cnt]);
		}

		platformUartPrint("\n");
	}
}

/**
 * @brief  Read FW Version, Build / Device Information & Customer Use register from PD controller
 * @param  pdI2cAddress: i2c address of PD device
 * @retval None
*/
void printVersion(int pdI2cAddress)
{
	char i = 0;
	unsigned char version[MAX_I2C_BUFFER_LEN]; // max length of HI register + 1

	if ((PD_VERSION_LENGTH+1) != readPDregister(pdI2cAddress, PD_VERSION_REG, PD_VERSION_LENGTH+1, &version[0]))
	{
		platformUartPrint("LOG_ERROR:Error reading PD version register\n");
	}
	else
	{
		platformUartPrint("LOG_INFO:PD version: %02X.%02X.%02X.%02X\n", version[4],version[3],version[2],version[1]);
	}

	if ((PD_CUSTOMERUSE_LENGTH+1) != readPDregister(pdI2cAddress, PD_CUSTOMERUSE_REG, PD_CUSTOMERUSE_LENGTH+1, &version[0]))
	{
		platformUartPrint("LOG_ERROR:Error reading PD customer use register\n");
	}
	else
	{
		platformUartPrint("\nLOG_INFO:CustUse Version: %02X%02X%02X%02X, %02X%02X%02X%02X\n",
						  version[8],version[7],version[6],version[5], version[4],version[3],version[2],version[1]);
	}

	if ((PD_DEVINFO_LENGTH+1) != readPDregister(pdI2cAddress, PD_DEVINFO_REG, PD_DEVINFO_LENGTH+1, &version[0]))
	{
		platformUartPrint("LOG_ERROR:Error reading DeviceInfo register\n");
	}
	else
	{
		platformUartPrint("\nLOG_INFO:PD DeviceInfo: ");

		for (i = 0; i < PD_DEVINFO_LENGTH; i++)
		{
			platformUartPrint("%c",version[i+1]);
		}

		platformUartPrint("\n");
	}

	if ((PD_BUILD_LENGTH+1) != readPDregister(pdI2cAddress, PD_BUILD_REG, PD_BUILD_LENGTH+1, &version[0]))
	{
		platformUartPrint("LOG_ERROR:Error reading Build register register\n");
	}
	else
	{
		platformUartPrint("\nLOG_INFO:PD Build Info: ");

		for (i = 0; i < PD_BUILD_LENGTH; i++)
		{
			platformUartPrint("%c",version[i+1]);
		}

		platformUartPrint("\n");
	}
}

/**
 * @brief  Read Mode register from PD controller
 * @param  pdI2cAddress: i2c address of PD device
 * @retval None
*/
void printMode(int pdI2cAddress)
{
	unsigned char mode[PD_MODE_LENGTH+1];

	if ((PD_MODE_LENGTH+1) != readPDregister(pdI2cAddress, PD_MODE_REG, PD_MODE_LENGTH+1, &mode[0]))
	{
		platformUartPrint("LOG_ERROR:Error reading PD mode register\n");
	}
	else
	{
		platformUartPrint("LOG_INFO:PD mode: %c%c%c%c\n", mode[1],mode[2],mode[3],mode[4]);
	}
}
#endif


/**
 * @brief  Read Mode register from PD controller and populate the Mode Pointer
 * @param  pdI2cAddress: i2c address of PD device
 * @param  mode: Pointer to hold the Mode Register Contents
 * @retval None
*/
void getMode(int pdI2cAddress, uint8_t* mode)
{
	uint8_t readMode[PD_MODE_LENGTH+1];

	if ((PD_MODE_LENGTH+1) != readPDregister(pdI2cAddress, PD_MODE_REG, PD_MODE_LENGTH+1, &readMode[0]))
	{
		//platformUartPrint("LOG_ERROR:Error reading PD mode register\n");
	}
	else
	{
		//platformUartPrint("LOG_INFO:PD mode: %c%c%c%c\n", readMode[1], readMode[2], readMode[3], readMode[4]);
		//if (NULL != mode)
		{
			memcpy(mode, &readMode[1], PD_MODE_LENGTH);
		}
	}
}

#if 0
/**
 * @brief  Read Boot Status register from PD controller and populate the Mode Pointer
 * @note
 * @param  pdI2cAddress: i2c address of PD device
 * @param  bootFlag: Pointer to hold Boot Status
 * @retval None
*/

void getBootStatus(int pdI2cAddress, tBootStatus* bootFlag)
{
	uint8_t bootStatus[PD_BOOTFLAGS_LENGTH+1];

	if ((PD_BOOTFLAGS_LENGTH+1) != readPDregister(pdI2cAddress, PD_BOOTFLAGS_REG, PD_BOOTFLAGS_LENGTH+1, &bootStatus[0]))
	{
		//platformUartPrint("LOG_ERROR:Error reading PD BootStatus register\n");
	}
	else
	{
		if (bootFlag != NULL)
		{
			memcpy((uint8_t*)bootFlag, &bootStatus[1], PD_BOOTFLAGS_LENGTH);
		}

		//platformUartPrint("LOG_INFO:Boot Status:\n");
		//platformUartPrint("LOG_INFO:\t bootStage = 0x%x\n",((tBootStatus*)&bootStatus[1])->bootStage);
		//platformUartPrint("LOG_INFO:\t bootError = 0x%x\n",((tBootStatus*)&bootStatus[1])->bootError);
		//platformUartPrint("LOG_INFO:\t socConfigError = 0x%x\n",((tBootStatus*)&bootStatus[1])->socConfigError);
		//platformUartPrint("LOG_INFO:\t timeOutError = 0x%x\n",((tBootStatus*)&bootStatus[1])->timeOutError);
		//platformUartPrint("LOG_INFO:\t blError  = 0x%x\n",((tBootStatus*)&bootStatus[1])->blError);
		//platformUartPrint("LOG_INFO:\t userConfigError = 0x%x\n",((tBootStatus*)&bootStatus[1])->userConfigError);
		//platformUartPrint("LOG_INFO:\t flashError = 0x%x\n",((tBootStatus*)&bootStatus[1])->flashError);
		//platformUartPrint("LOG_INFO:\t authError = 0x%x\n",((tBootStatus*)&bootStatus[1])->authError);
		//platformUartPrint("LOG_INFO:\t resetReason = 0x%x\n",((tBootStatus*)&bootStatus[1])->resetReason);
		//platformUartPrint("LOG_INFO:\t totalNumPPs = 0x%x\n",((tBootStatus*)&bootStatus[1])->totalNumPPs);
		//platformUartPrint("LOG_INFO:\t isExtPPPresent = 0x%x\n", ((tBootStatus*)&bootStatus[1])->isExtPPPresent);
		//platformUartPrint("LOG_INFO:\t portACommError = 0x%x\n", ((tBootStatus*)&bootStatus[1])->portACommError);
		//platformUartPrint("LOG_INFO:\t portBCommError = 0x%x\n", ((tBootStatus*)&bootStatus[1])->portBCommError);
		//platformUartPrint("LOG_INFO:\t portAInfo:\n");
		//platformUartPrint("LOG_INFO:\t\t systemRegI2cAddr = 0x%x\n",((tBootStatus*)&bootStatus[1])->portAInfo.systemRegI2cAddr);
		//platformUartPrint("LOG_INFO:\t\t portRegI2cAddr = 0x%x\n",((tBootStatus*)&bootStatus[1])->portAInfo.portRegI2cAddr);
		//platformUartPrint("LOG_INFO:\t\t portInGoose = 0x%x\n",((tBootStatus*)&bootStatus[1])->portAInfo.portInGoose);
		//platformUartPrint("LOG_INFO:\t portBInfo:\n");
		//platformUartPrint("LOG_INFO:\t\t systemRegI2cAddr = 0x%x\n",((tBootStatus*)&bootStatus[1])->portBInfo.systemRegI2cAddr);
		//platformUartPrint("LOG_INFO:\t\t portRegI2cAddr = 0x%x\n",((tBootStatus*)&bootStatus[1])->portBInfo.portRegI2cAddr);
		//platformUartPrint("LOG_INFO:\t\t portInGoose = 0x%x\n",((tBootStatus*)&bootStatus[1])->portBInfo.portInGoose);
		//platformUartPrint("LOG_INFO:\t deadBatteryFlag = 0x%x\n",((tBootStatus*)&bootStatus[1])->deadBatteryFlag);
		//platformUartPrint("LOG_INFO:\t dbPortBPowerProvider = 0x%x\n",((tBootStatus*)&bootStatus[1])->dbPortBPowerProvider);
		//platformUartPrint("LOG_INFO:\t dbPortAPowerProvider = 0x%x\n",((tBootStatus*)&bootStatus[1])->dbPortAPowerProvider);
		//platformUartPrint("LOG_INFO:\t portASinkSwitch = 0x%x\n",((tBootStatus*)&bootStatus[1])->portASinkSwitch);
		//platformUartPrint("LOG_INFO:\t portBSinkSwitch = 0x%x\n",((tBootStatus*)&bootStatus[1])->portBSinkSwitch);
		//platformUartPrint("LOG_INFO:\t commErrorRegAddrPortA = 0x%x\n",((tBootStatus*)&bootStatus[1])->commErrorRegAddrPortA);
		//platformUartPrint("LOG_INFO:\t commErrorRegAddrPortB = 0x%x\n",((tBootStatus*)&bootStatus[1])->commErrorRegAddrPortB);
		//platformUartPrint("LOG_INFO:\t portAI2c1TrgtAddr = 0x%x\n",((tBootStatus*)&bootStatus[1])->portAI2c1TrgtAddr);
		//platformUartPrint("LOG_INFO:\t portBI2c1TrgtAddr = 0x%x\n",((tBootStatus*)&bootStatus[1])->portBI2c1TrgtAddr);
		//platformUartPrint("LOG_INFO:\t portAI2c2TrgtAddr = 0x%x\n",((tBootStatus*)&bootStatus[1])->portAI2c2TrgtAddr);
		//platformUartPrint("LOG_INFO:\t portBI2c2TrgtAddr = 0x%x\n",((tBootStatus*)&bootStatus[1])->portBI2c2TrgtAddr);
		//platformUartPrint("LOG_INFO:\t portAI2c4TrgtAddr = 0x%x\n",((tBootStatus*)&bootStatus[1])->portAI2c4TrgtAddr);
		//platformUartPrint("LOG_INFO:\t portBI2c4TrgtAddr = 0x%x\n",((tBootStatus*)&bootStatus[1])->portBI2c4TrgtAddr);
		//platformUartPrint("LOG_INFO:\t activeBank = 0x%x\n",((tBootStatus*)&bootStatus[1])->activeBank);
		//platformUartPrint("LOG_INFO:\t bank0Valid = 0x%x\n",((tBootStatus*)&bootStatus[1])->bank0Valid);
		//platformUartPrint("LOG_INFO:\t bank1Valid = 0x%x\n",((tBootStatus*)&bootStatus[1])->bank1Valid);
		//platformUartPrint("LOG_INFO:\t rootKeyIndex = 0x%x\n",((tBootStatus*)&bootStatus[1])->rootKeyIndex);
		//platformUartPrint("LOG_INFO:\t fwKeyIndex = 0x%x\n",((tBootStatus*)&bootStatus[1])->fwKeyIndex);
		//platformUartPrint("LOG_INFO:\t bank0FWVersion = 0x%x\n",((tBootStatus*)&bootStatus[1])->bank0FWVersion);
		//platformUartPrint("LOG_INFO:\t bank1FWVersion = 0x%x\n",((tBootStatus*)&bootStatus[1])->bank1FWVersion);
		//platformUartPrint("LOG_INFO:\t adcInValue = 0x%x\n",((tBootStatus*)&bootStatus[1])->adcInValue);
		//platformUartPrint("LOG_INFO:\t adcInIndex = 0x%x\n",((tBootStatus*)&bootStatus[1])->adcInIndex);
		//platformUartPrint("LOG_INFO:\t portADbCCValue[0] = 0x%x\n",((tBootStatus*)&bootStatus[1])->portADbCCValue[0]);
		//platformUartPrint("LOG_INFO:\t portADbCCValue[1] = 0x%x\n",((tBootStatus*)&bootStatus[1])->portADbCCValue[1]);
		//platformUartPrint("LOG_INFO:\t portBDbCCValue[0] = 0x%x\n",((tBootStatus*)&bootStatus[1])->portBDbCCValue[0]);
		//platformUartPrint("LOG_INFO:\t portBDbCCValue[1] = 0x%x\n",((tBootStatus*)&bootStatus[1])->portBDbCCValue[1]);
	}
}

/**
 * @brief  Read the IntEvent Register and store it in the given pointer
 * @param  pdI2cAddress:  i2c address of PD device
 * @param  eventReg: Interrupt Event Register (INT_EVENT1 or INT_EVENT2)
 * @param  intEvent: Pointer to hold the Interrupt Events
 * @retval None
*/
void getIntEvent(int pdI2cAddress, int eventReg, tIntEvent* intEvent)
{
	uint8_t intEventData[PD_INTEVENT1_LENGTH+1];

	if ((PD_INTEVENT1_LENGTH+1) != readPDregister(pdI2cAddress, eventReg, PD_INTEVENT1_LENGTH+1, &intEventData[0]))
	{
		//platformUartPrint("LOG_ERROR:Error reading PD Int Event register\n");
	}
	else
	{
		if (intEvent != NULL)
		{
			memcpy((uint8_t*)intEvent, &intEventData[1], PD_INTEVENT1_LENGTH);
		}

		//platformUartPrint("LOG_INFO:Int Event:\n");
		//platformUartPrint("LOG_INFO:\t Command1 Complete = 0x%x\n",((tIntEvent*)&intEventData[1])->Cmd1Complete);
		//platformUartPrint("LOG_INFO:\t Command2 Complete = 0x%x\n",((tIntEvent*)&intEventData[1])->Cmd2Complete);
		//platformUartPrint("LOG_INFO:\t APP Loaded = 0x%x\n",((tIntEvent*)&intEventData[1])->AppLoaded);
		//platformUartPrint("LOG_INFO:\t Ready for F211 Image = 0x%x\n",((tIntEvent*)&intEventData[1])->ReadyForF211Image);
		//platformUartPrint("LOG_INFO:\t Ready for F911 Image = 0x%x\n",((tIntEvent*)&intEventData[1])->ReadyForF911Image);
		//platformUartPrint("LOG_INFO:\t Boot Error = 0x%x\n",((tIntEvent*)&intEventData[1])->bootError);
		//platformUartPrint("LOG_INFO:\t Ready For Next TFUd = 0x%x\n",((tIntEvent*)&intEventData[1])->ReadyForTFUd);
	}
}

/**
 * @brief  Read ID, Mode and Version Registers
 * @param  pdI2cAddress: i2c address of PD device
 * @retval None
*/
void printAllRegisters(int pdI2cAddress)
{
	printID(pdI2cAddress);
	printMode(pdI2cAddress);
	printVersion(pdI2cAddress);
}

/**
 * @brief  Clear the Interrupt Event by writting to Clear IntEventx Register
 * @param  pdI2cAddress: i2c address of PD device
 * @param  intClearReg: Interrupt Event Register (INT_CLEAR1 (I2C1_IRQ) or INT_EVENT2 (I2C2_IRQ))
 * @param  intEvent: Events that needs to be cleared
 * @retval None
*/
void clearIntEvent(int pdI2cAddress, uint8_t intClearReg, tIntEvent intEvent)
{
	if ((PD_INTCLEAR1_LENGTH+1) != writePDregister(pdI2cAddress, intClearReg, PD_INTCLEAR1_LENGTH, (uint8_t*)&intEvent))
	{
		//platformUartPrint("LOG_ERROR:Error Writing PD Int Clear Register register\n");
	}
}

/**
 * @brief  Clear all the Interrupt Event by writting 1 to Clear IntEventx Register
 * @param  pdI2cAddress: i2c address of PD device
 * @param  intClearReg: Interrupt Event Register (INT_CLEAR1 (I2C1_IRQ) or INT_EVENT2 (I2C2_IRQ))
 * @retval None
*/
void clearAllIntEvents(int pdI2cAddress, uint8_t intClearReg)
{
	uint8_t clearAllEvents[PD_INTCLEAR1_LENGTH];
	memset((uint8_t*)&clearAllEvents[0], 0xFF, PD_INTCLEAR1_LENGTH);

	if ((PD_INTCLEAR1_LENGTH+1) != writePDregister(pdI2cAddress, intClearReg, PD_INTCLEAR1_LENGTH, (uint8_t*)&clearAllEvents[0]))
	{
		//platformUartPrint("LOG_ERROR:Error Writing PD Int Clear Register register\n");
	}
}

/**
 * @brief  Read the 4CC Command Response from Datax Register
 * @note   The funciton reads DATA1 register for I2C1, DATA2 register for I2C2 and DATA3 register
 *         for I2C4
 * @param  pdI2cAddress: i2c address of PD device
 * @param  host:    i2c port on which ec is connected
 * @param  dataReg: i2c Datax Register of PD Device
 * @param  resp: Pointer that stores Command Response
 * @retval None
*/
void getCmdResp(int pdI2cAddress, int host, uint8_t* resp)
{
	int dataReg = PD_DATA1_REG;
	uint8_t dataRegContents[PD_DATA1_LENGTH + 1];

	if (host == I2C2_HOST)
	{
		dataReg = PD_DATA2_REG;
	}
	else if (host == I2C4_HOST)
	{
		dataReg = PD_DATA3_REG;
	}
	else
	{
		dataReg = PD_DATA1_REG;
	}

	if ((PD_DATA1_LENGTH+1) != readPDregister(pdI2cAddress, dataReg, PD_DATA1_LENGTH+1, (uint8_t*)&dataRegContents))
	{
		//platformUartPrint("LOG_ERROR:Error reading PD datax register\n");
	}
	else
	{
		if (NULL != resp)
		{
			memcpy(resp, &dataRegContents[1], PD_DATA1_LENGTH);
		}
	}
}
#endif
/**
 * @brief  Send System Reset (GAID) 4CC Command
 * @param  pdI2cAddress: i2c address of PD device
 * @param  host:    i2c port on which ec is connected
 * @param  switchBank: True - Swap the Active bank to Backup bank
 *                     False - No Swap of Banks
 * @param  copyBank: True - Copy the contents of Active Bank to Backup Bank
 *                   False - No Copy of Banks
 * @retval None
*/
void sendSystemReset(int pdI2cAddress, tI2cHost host, bool switchBank, bool copyBank)
{
	tCmdInOut inOut;
	uint8_t cmdArgs[2];
	t4CCTaskResult retStatus;
	cmdArgs[0] = switchBank?0xAC:0;
	cmdArgs[1] = copyBank?0xAC:0;
	inOut.cmd = CONV_4CC_TO_WORD('G', 'A', 'I', 'D');
	inOut.noCmdCheck = true;
	inOut.cmdArgsLen = 2;
	inOut.cmdArgs = (uint8_t*)&cmdArgs[0];
	inOut.cmdResp = NULL;
	retStatus = Execute4CC(pdI2cAddress, host, inOut);

	if (TASK_RESULT_SUCCESS != retStatus)
	{
		//platformUartPrint("LOG_ERROR:Error executing GAID Command\n");
	}
}
#endif
