/*
 * Copyright (c) 2022 â€“ 2023 Texas Instruments Incorporated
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
 * include this software, other than combinations with devices manufactured by or for TI ("TI Devices").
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
 * THIS SOFTWARE IS PROVIDED BY TI AND TI'S LICENSORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING,
 * BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL TI AND TI'S LICENSORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA,
 * OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

/* TPS6699x Example code
 *
 * tfu.c: TPS6699x Firmware Update protocol implementation of host code
 */

//#include "stddef.h"

//#include "../inc/tfu.h"
#include "..\include.h"
#include "oem_include.h"
#include "ti_config.h"
#include "ti_tps6699x.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define TFU_FULL_UPDATE			0

#if (SUPPORT_TI_6699x_TFU_APPCONFIG)

// Debug Strings
#if 0
uint8_t pTFUStateStr[][50] =
{
	"TFU_START",
	"TFU_INIT",
	"TFU_STREAM_HEADERBLOCK",
	"TFU_DOWNLOAD",
	"TFU_STREAM_DATABLOCK",
	"TFU_APPCONFIG",
	"TFU_STREAM_APPCONFIGBLOCK",
	"TFU_COMPLETE",
	"TFU_APPCONFIG_COMPLETE",
	"TFU_QUERY",
	"TFU_ERROR"
};

// Detailed status information
uint8_t pTFUQDetailedStatusStr[][50] =
{
	"TFU_SUCCESS",
	"TFU_INVALID_TFU_STATE",
	"TFU_INVALID_HEADER_SIZE",
	"TFU_INVALID_DATA_BLOCK",
	"TFU_INVALID_DATA_SIZE",
	"TFU_INVALID_SLAVE_ADDRESS",
	"TFU_INVALID_TIMEOUT",
	"TFU_MAX_APP_CONFIG_UPDATE",
	"TFU_HEADER_RX_IN_PROGRESS",
	"TFU_HEADER_VALID_AND_AUTHENTIC",
	"TFU_HEADER_NOT_VALID",
	"TFU_HEADER_KEY_NOT_VALID",
	"TFU_HEADER_ROOT_AUTH_FAILURE",
	"TFU_HEADER_FWHEADER_AUTH_FAILURE",
	"TFU_DATA_RX_IN_PROGRESS",
	"TFU_DATA_VALID_AND_AUTHENTIC",
	"TFU_DATA_VALID_BUT_REPEATED",
	"TFU_DATA_NOT_VALID",
	"TFU_DATA_INVALID_ID",
	"TFU_DATA_AUTH_FAILURE",
	"TFU_F911_ID_NOT_VALID",
	"TFU_F911_DATA_NOT_VALID",
	"TFU_F911_AUTH_FAILURE",
	"TFU_IMAGE_DOWNLOAD_TIMEOUT",
	"TFU_BLOCK_DOWNLOAD_TIMEOUT",
	"TFU_BLOCK_WRITE_FAILED",
	"TFU_SPECIAL_CMD_FAILED",
};
/**
 * @brief  Prints the Response for TFUq 4CC Command
 * @note
 * @param  tfuqResponse: Pointer to TFUq response structure
 * @retval None
 */
void printTFUqResponse(tTFUQueryReturn* tfuqResponse)
{
	uint8_t i;
	platformUartPrint("LOG_INFO:TFUq Response:\n\n");
	platformUartPrint("LOG_INFO:\tactiveHost = 0x%02x\n", tfuqResponse->activeHost);
	platformUartPrint("LOG_INFO:\tcurrentState = 0x%02x\n", tfuqResponse->reserved1);
	platformUartPrint("LOG_INFO:\tblockStatus:\n\n");
	platformUartPrint("LOG_INFO:\twholeImageWrtnToFlsh = 0x%02x\n", tfuqResponse->blockStatus[0]);
	platformUartPrint("LOG_INFO:\timgBlkWrtnToFlsh = 0x%04x\n", (tfuqResponse->blockStatus[1] \
					  | (tfuqResponse->blockStatus[2] >> 8)));

	for (i = 3; i < 16; i++)
	{
		platformUartPrint("LOG_INFO:\t\tBlock %d Status = %s [0x%02x]\n", i-3, \
						  pTFUQDetailedStatusStr[tfuqResponse->blockStatus[i]],
						  tfuqResponse->blockStatus[i]);
	}

	platformUartPrint("LOG_INFO:\tnumOfHeaderBytesReceived = 0x%08x\n", tfuqResponse->numOfHeaderBytesReceived);
	platformUartPrint("LOG_INFO:\tnumOfDataBytesReceived = 0x%08x\n", tfuqResponse->numOfDataBytesReceived);
	platformUartPrint("LOG_INFO:\tnumOfAppConfigUpdates = 0x%04x\n", tfuqResponse->numOfAppConfigUpdates);
}
#endif




/**************************************************/
/*              Global Variables                  */
/**************************************************/
/*
* @note This global variable will hold all the global
*       variables needed for TFU Process
*/

//uint8_t gPDIndex  = 0;
//uint8_t gPDMaxPDController = MAX_PD_CONTROLLERS;
#define gPDMaxPDController	MAX_PD_CONTROLLERS

//uint8_t gDataPayload[DATA_BLOCK_SIZE];
//uint32_t gTFUBufferMaxSize = TFU_RAM_BUFFER_SIZE;
tTFUHandle gTFUHandle[MAX_PD_CONTROLLERS];

#define gDataPayload 			u8_buf
#define gTFUBufferMaxSize 		TFU_RAM_BUFFER_SIZE

#define platformWaitInMilliseconds(x)		Delay1MS(x)
/**************************************************/
/*              External Variables                */
/**************************************************/

//const uint8_t appCode[TFU_IMAGE_MAX_FILE_SIZE];
const OEM_TFU_RODATA uint8_t appConfig[APP_CONFIG_MAX_FILE_SIZE];


//extern const uint8_t appCode[];
//extern const uint8_t appConfig[];

/**************************************************/
/*              Local Helper Functions            */
/*      Helper functions for TFU 4CC Commands     */
/**************************************************/


static t4CCTaskResult tfuSendTFUe(uint8_t pdIndex)
{
	tCmdInOut inOut;
	t4CCTaskResult retStatus;
	uint32_t cmd = CONV_4CC_TO_WORD('T','F','U','e');
	inOut.cmd = cmd;
	inOut.noCmdCheck = false;
	inOut.cmdArgsLen = 0;
	inOut.cmdWaitTimeus = 2000;
	inOut.cmdArgs = NULL;
	inOut.cmdResp = NULL;
	retStatus = Execute4CC((int)gTFUHandle[pdIndex].portI2CAddress, (tI2cHost)gTFUHandle[pdIndex].ecOnI2c, inOut);
	return retStatus;
}

/**
 * @brief  Send TFU Start Command
 * @note   This Command will put the PD Controller from APPx Mode to F211 Mode (ready for FW update)
 * @param pdIndex: Index to the List of PD Controllers Target Address
 * @retval TASK_RESULT_SUCCESS(0) if 4cc command is successful else > 0 value
 */
static t4CCTaskResult tfuSendTFUs(uint8_t pdIndex)
{
	tCmdInOut inOut;
	t4CCTaskResult retStatus;
	uint32_t cmd = CONV_4CC_TO_WORD('T','F','U','s');
	inOut.cmd = cmd;
	inOut.noCmdCheck = true;
	inOut.cmdArgsLen = 0;
	inOut.cmdArgs = NULL;
	inOut.cmdResp = NULL;
	retStatus = Execute4CC(gTFUHandle[pdIndex].portI2CAddress, gTFUHandle[pdIndex].ecOnI2c, inOut);
	return retStatus;
}


#if 0             //(TFU_FULL_UPDATE)
/**
 * @brief  Send the TFUi 4CC Command
 * @note   This command initiates the TFU sequence and prepares the PD Controller to receive the
 *         Header Block with contains the Authenication data of the Firmware Image.
 * @param pdIndex: Index to the List of PD Controllers Target Address
 * @retval TASK_RESULT_SUCCESS(0) if 4cc command is successful else > 0 value
 */
static t4CCTaskResult tfuSendTFUi(uint8_t pdIndex)
{
	tCmdInOut inOut;
	tTFUiInput tfuiCmdArgs;
	t4CCTaskResult retStatus;
	uint8_t data[PD_DATA1_LENGTH-1];
	uint32_t cmd = CONV_4CC_TO_WORD('T','F','U','i');
	memset(&data[0],0,PD_DATA1_LENGTH-1);

	if (gTFUHandle[pdIndex].blockByBlock)
	{
		gTFUHandle[pdIndex].bufferredBlockSize = 0;
		// Meta Data is already in DataPayload.
		// It is updated by the platformGetTFUiMetaData function
	}
	else
	{
		memcpy((uint8_t*)&gDataPayload[0],
			   (uint8_t*)&appCode[HB_ROOT_HEADER_METADATA_OFFSET],
			   HB_ROOT_HEADER_METADATA_LENGTH);
	}

	memcpy((uint8_t*)&tfuiCmdArgs, (uint8_t*) &gDataPayload[0], HB_ROOT_HEADER_METADATA_LENGTH);
	gTFUHandle[pdIndex].numDataBlock = tfuiCmdArgs.NumOfBlock;
	gTFUHandle[pdIndex].streamingI2CAddress = tfuiCmdArgs.SlaveAddr;
	inOut.cmd = cmd;
	inOut.noCmdCheck = false;
	inOut.cmdArgsLen = sizeof(tTFUiInput);
	inOut.cmdWaitTimeus = 1500;
	inOut.cmdArgs = (uint8_t*)&tfuiCmdArgs;
	inOut.cmdResp = &data[0];
	retStatus = Execute4CC(gTFUHandle[pdIndex].portI2CAddress,  gTFUHandle[pdIndex].ecOnI2c, inOut);

	if (TASK_RESULT_SUCCESS != retStatus)
	{
		//platformUartPrint("LOG_ERROR:Error executing TFUi Command\n\n");
	}

	return retStatus;
}
/**
 * @brief  Streams the Header Block of Data
 * @note   This function sends the 2K of Header Data to PD Controller in one shot.
 *         It is recommended to send TFUq command after this transmission.
 * @param pdIndex: Index to the List of PD Controllers Target Address
 * @retval > 0 if any error during transmission else 0 on successful transmission
 */
static tTFUErrorCode tfuStreamHeaderBlock(uint8_t pdIndex)
{
	int32_t retVal;
	uint32_t lengthCheck;
	tTFUErrorCode retCode = TFU_ERROR_CODE_NONE;

	if (gTFUHandle[pdIndex].blockByBlock)
	{
		// Data is already in DataPayload.
		// It is updated by the platformGetTFUiData function
		retVal = streamTFUdata(gTFUHandle[pdIndex].streamingI2CAddress,
							   gTFUBufferMaxSize,
							   &gDataPayload[0]);
		gTFUHandle[pdIndex].bufferredBlockSize+=gTFUBufferMaxSize;
		lengthCheck = gTFUBufferMaxSize;
	}
	else
	{
		memcpy((uint8_t*)&gDataPayload[0],
			   (uint8_t*)&appCode[HB_ROOT_HEADER_HASH_OFFSET],
			   HB_ROOT_HEADER_LENGTH);
		memcpy((uint8_t*)&gTFUHandle[pdIndex].FirmwareImageSize,
			   &appCode[HB_ROOT_HEADER_FIRMIMAGE_SIZE_OFFSET],
			   sizeof(uint32_t));
		retVal = streamTFUdata(gTFUHandle[pdIndex].streamingI2CAddress,
							   HB_ROOT_HEADER_LENGTH,
							   &gDataPayload[0]);
		lengthCheck = HB_ROOT_HEADER_LENGTH;
	}

	if (retVal != lengthCheck)
	{
		retCode = TFU_ERROR_TFUI_STREAM_FAILED;
	}

	return retCode;
}
#endif
/**
 * @brief  Sends TFUq (Query 4CC Command) 4CC Command
 * @note   Used this function to send TFUq command when every
 *         status of the Topgun Firmware Upgrade Sequence
 *         is in process. This function provides the overall
 *         health of the TFU process.
 * @param pdIndex: Index to the List of PD Controllers Target Address
 * @retval TASK_RESULT_SUCCESS(0) if 4cc command is successful else > 0 value
*/
static t4CCTaskResult tfuSendTFUq(uint8_t pdIndex)
{
	tCmdInOut inOut;
	tTFUqInput tfuqCmdArgs;
	t4CCTaskResult retStatus;
	//tTFUQueryReturn tfuqResponse;
	uint8_t data[PD_DATA1_LENGTH-1];
	memset(&data[0],0,PD_DATA1_LENGTH-1);
	tfuqCmdArgs.regionNum = TFU_IN_PROGRESS_STATUS;
	tfuqCmdArgs.commandType = TFU_QUERY_TFU_STATUS;
	inOut.cmd = CONV_4CC_TO_WORD('T','F','U','q');;
	inOut.noCmdCheck = false;
	inOut.cmdWaitTimeus = 200;
	inOut.cmdArgsLen = sizeof(tTFUqInput);
	inOut.cmdArgs = (uint8_t*)&tfuqCmdArgs;
	inOut.cmdResp = &data[0];
	retStatus = Execute4CC(gTFUHandle[pdIndex].portI2CAddress,  gTFUHandle[pdIndex].ecOnI2c, inOut);

	if (TASK_RESULT_SUCCESS == retStatus)
	{
		//memcpy((uint8_t*)&tfuqResponse, &data[0], sizeof(tTFUQueryReturn));
		if (!inOut.noCmdCheck)
		{
			//printTFUqResponse(&tfuqResponse);
			return retStatus;
		}
	}
	else
	{
		//platformUartPrint("LOG_ERROR:Error executing TFUq Command\n\n");
	}

	return retStatus;
}

/**
 * @brief  Sends TFUd (Download Data Block) 4CC Command
 * @note   Use this function to send the Firmware Image and
 *         App configuration Image to the PD Device.
 *         This function allows to update the App Configuration
 *         only without changing the base firmware image.
 *         Refer TRM document for this process.
 *
 * @param pdIndex: Index to the List of PD Controllers Target Address
 * @param  blockNum: Block Number that needs to be transmitted
 * @retval TASK_RESULT_SUCCESS(0) if 4cc command is successful else > 0 value
*/
static t4CCTaskResult tfuSendTFUd(uint8_t pdIndex, uint8_t blockNum)
{
	tCmdInOut inOut;
	tTFUdInput tfudCmdArgs;
	t4CCTaskResult retStatus;
	uint8_t data[PD_DATA1_LENGTH-1];
	//uint32_t offset;
	uint32_t length, cmd = CONV_4CC_TO_WORD('T','F','U','d');
	memset(&data[0],0,PD_DATA1_LENGTH-1);

	if (gTFUHandle[pdIndex].blockByBlock)
	{
		gTFUHandle[pdIndex].bufferredBlockSize = 0;
		length = DB_APP_CONFIG_METADATA_LENGTH;
		// Meta Data is already in DataPayload.
		// It is updated by the platformGetTFUdMetaData function
	}
	else
	{
#if 0             //(TFU_FULL_UPDATE)

		if (MAX_DATA_BLOCKS == blockNum)
		{
			if (gTFUHandle[pdIndex].AppConfigOnly)
			{
				length = DB_APP_CONFIG_METADATA_LENGTH;
				memcpy((uint8_t*)&gDataPayload[0],
					   (uint8_t*) &appConfig[FW_IMAGE_ID_LENGTH],
					   DB_APP_CONFIG_METADATA_LENGTH);
			}
			else
			{
				// The Application Configuration is stored at the following offset
				// FirmwareImageSize (Which excludes Header and App Config) + 0x800 (Header Block Size)
				// + (8 (Meta Data for Each Block including Header block) * Number of Data block + 1)
				// + 4 (File Identifier)
				offset = gTFUHandle[pdIndex].FirmwareImageSize + HEADER_BLOCK_SIZE \
						 + (DB_FIRMARE_IMAGE_METADATA_LENGTH * (gTFUHandle[pdIndex].numDataBlock + 1)) \
						 + FW_IMAGE_ID_LENGTH;
				length = DB_APP_CONFIG_METADATA_LENGTH;
				memcpy((uint8_t*)&gDataPayload[0],
					   (uint8_t*)&appCode[offset],
					   DB_APP_CONFIG_METADATA_LENGTH);
			}
		}
		else
		{
			length = DB_FIRMARE_IMAGE_METADATA_LENGTH;
			memcpy((uint8_t*)&gDataPayload[0],
				   (uint8_t*)&appCode[DB_FIRMARE_IMAGE_METADATA_OFFSET(blockNum)],
				   DB_FIRMARE_IMAGE_METADATA_LENGTH);
		}

#else

		if ((gTFUHandle[pdIndex].AppConfigOnly)&&(MAX_DATA_BLOCKS == blockNum))
		{
			length = DB_APP_CONFIG_METADATA_LENGTH;
			memcpy((uint8_t*)&gDataPayload[0],
				   (uint8_t*) &appConfig[FW_IMAGE_ID_LENGTH],
				   DB_APP_CONFIG_METADATA_LENGTH);
		}
		else
		{
			retStatus = TASK_RESULT_ERROR;
			return retStatus;
		}

#endif
	}

	memcpy((uint8_t*)&tfudCmdArgs, (uint8_t*) &gDataPayload[0], length);
	//tfudCmdArgs.SlaveAddr is 7 bits
	gTFUHandle[pdIndex].streamingI2CAddress = (tfudCmdArgs.SlaveAddr<<1);
	//tfudCmdArgs.BlockSize is update size
	gTFUHandle[pdIndex].CurrentBlockSize = tfudCmdArgs.BlockSize;
	inOut.cmd = cmd;
	inOut.noCmdCheck = false;
	inOut.cmdArgsLen = sizeof(tTFUdInput);
	inOut.cmdWaitTimeus = 7000;
	inOut.cmdArgs = (uint8_t*)&tfudCmdArgs;
	inOut.cmdResp = &data[0];
	retStatus = Execute4CC(gTFUHandle[pdIndex].portI2CAddress,  gTFUHandle[pdIndex].ecOnI2c, inOut);

	if (TASK_RESULT_SUCCESS != retStatus)
	{
		//platformUartPrint("LOG_ERROR:Error executing TFUd Command\n\n");
	}

	return retStatus;
}

/**
 * @brief  Streams the Data Block of Data
 * @note   This function sends the 16K of Header Data to PD Controller in one shot.
 *         It is optional to send TFUq command after this transmission. To check
 *         if the streaming was successful and data was written to Flash successfully
 *         In case of any failure in transmission or flash write the TFUd sequence
 *         for the failed block can be reattempted at this instant only or after
 *         all the blocks are transmitted
 * @param pdIndex: Index to the List of PD Controllers Target Address
 * @param  blockNum: Block Number that needs to be transmitted
 * @retval > 0 if any error during transmission else 0 on successful transmission
*/
static tTFUErrorCode tfuStreamDataBlock(uint8_t pdIndex, uint8_t blockNum)
{
	int32_t retVal;
	uint32_t offset = 0;
	uint32_t sendcount = 0;
	uint16_t send = 0;
	tTFUErrorCode retCode = TFU_ERROR_CODE_NONE;

	if (gTFUHandle[pdIndex].blockByBlock)
	{
		retVal = streamTFUdata(gTFUHandle[pdIndex].streamingI2CAddress,
							   gTFUBufferMaxSize,
							   &gDataPayload[0]);
		gTFUHandle[pdIndex].bufferredBlockSize += gTFUBufferMaxSize;

		if (retVal != gTFUBufferMaxSize)
		{
			//platformUartPrint("LOG_ERROR: Error TFU Data Streaming Failed\n\n");
			retCode = TFU_ERROR_TFUD_STREAM_FAILED;
		}
	}
	else
	{
#if 0             //(TFU_FULL_UPDATE)

		if (MAX_DATA_BLOCKS == blockNum)
		{
			if (gTFUHandle[pdIndex].AppConfigOnly)
			{
				offset = DB_FIRMARE_IMAGE_METADATA_LENGTH + FW_IMAGE_ID_LENGTH;
				memcpy((uint8_t*)&gDataPayload[0],
					   (uint8_t*)&appConfig[offset],
					   gTFUHandle[pdIndex].CurrentBlockSize);
			}
			else
			{
				// The Application Configuration is stored at the following offset
				// FirmwareImageSize (Which excludes Header and App Config) + 0x800 (Header Block Size)
				// + (8 (Meta Data for Each Block including Header block) * Number of Data block + 1)
				// + 4 (File Identifier) + 8 (Application Configuration Metadata)
				offset = gTFUHandle[pdIndex].FirmwareImageSize + HEADER_BLOCK_SIZE \
						 + (DB_FIRMARE_IMAGE_METADATA_LENGTH * (gTFUHandle[pdIndex].numDataBlock + 1)) \
						 + FW_IMAGE_ID_LENGTH + DB_APP_CONFIG_METADATA_LENGTH;
				memcpy((uint8_t*)&gDataPayload[0],
					   (uint8_t*)&appCode[offset],
					   gTFUHandle[pdIndex].CurrentBlockSize);
			}
		}
		else
		{
			memcpy((uint8_t*)&gDataPayload[0],
				   (uint8_t*)&appCode[DB_FIRMARE_IMAGE_OFFSET(blockNum)],
				   gTFUHandle[pdIndex].CurrentBlockSize);
		}

		retVal = streamTFUdata(gTFUHandle[pdIndex].streamingI2CAddress,
							   gTFUHandle[pdIndex].CurrentBlockSize,
							   &gDataPayload[0]);
		u8Steven_Testw1|=retVal;
		u8Steven_Testw2|=gTFUHandle[pdIndex].CurrentBlockSize;

		if (retVal != gTFUHandle[pdIndex].CurrentBlockSize)
		{
			//platformUartPrint("LOG_ERROR: Error TFU Data Streaming Failed\n\n");
			retCode = TFU_ERROR_TFUD_STREAM_FAILED;
		}

#else
		offset = DB_FIRMARE_IMAGE_METADATA_LENGTH + FW_IMAGE_ID_LENGTH;

		if ((MAX_DATA_BLOCKS == blockNum)&&(gTFUHandle[pdIndex].AppConfigOnly))
		{
			if (gTFUHandle[pdIndex].CurrentBlockSize>TFU_RAM_BUFFER_SIZE)
			{
				sendcount = 0;

				do
				{
					memcpy((uint8_t*)&gDataPayload[0],
						   (uint8_t*)&appConfig[offset+sendcount],
						   TFU_RAM_BUFFER_SIZE);

					if ((gTFUHandle[pdIndex].CurrentBlockSize-sendcount)>=TFU_RAM_BUFFER_SIZE)
					{
						send = TFU_RAM_BUFFER_SIZE;
					}
					else
					{
						send = (gTFUHandle[pdIndex].CurrentBlockSize-sendcount);
					}

					retVal = streamTFUdata(gTFUHandle[pdIndex].streamingI2CAddress,
										   send, &gDataPayload[0]);

					if (retVal != send)
					{
						return TFU_ERROR_TFUD_STREAM_FAILED;
					}

					sendcount += send;
					platformWaitInMilliseconds(3);
				}
				while (sendcount!=gTFUHandle[pdIndex].CurrentBlockSize);

				return TFU_ERROR_CODE_NONE;
			}
		}
		else
		{
			retCode = TFU_ERROR_TFUD_PARM_NOTMATCH;
			return retCode;
		}

#endif
	}

	return retCode;
}

/**
 * @brief  Sends TFUc (Complete) 4CC Command
 * @note   This function can automatically resets (With in few ms) the PD Controller to
 *         boot from flash if the command is successful.
 *         Any failure in TFUi and TFUd command will result in this
 *         command being rejected. Hence it is recommended to send
 *         TFUq command before sending this command.
 * @param pdIndex: Index to the List of PD Controllers Target Address
 * @param  switchBank: 1 - Active Bank is swapped with backup bank else do nothing
 * @param  copyBank: 1 - Copies Valid Active Bank Data to  Backup Bank else do nothing
 * @retval TASK_RESULT_SUCCESS(0) if 4cc command is successful else > 0 value
*/
static t4CCTaskResult tfuSendTFUc(uint8_t pdIndex, bool switchBank, bool copyBank, bool donotreset)
{
	tCmdInOut inOut;
	tTFUcInput tfucCmdArgs;
	t4CCTaskResult retStatus;
	uint8_t data[PD_DATA1_LENGTH-1];
	uint32_t cmd = CONV_4CC_TO_WORD('T','F','U','c');
	memset(&data[0],0,PD_DATA1_LENGTH-1);
	tfucCmdArgs.switchBank = (switchBank) ? TFUC_MAGIC_KEY : 0;
	tfucCmdArgs.copyActiveToBackup = (copyBank) ? TFUC_MAGIC_KEY : 0;
	tfucCmdArgs.donotresetfirmware = (donotreset) ? TFUC_MAGIC_KEY : 0;
	inOut.cmd = cmd;
	inOut.noCmdCheck = false;
	inOut.cmdArgsLen = sizeof(tTFUcInput);
	inOut.cmdWaitTimeus = 5000;
	inOut.cmdArgs = (uint8_t*)&tfucCmdArgs;
	inOut.cmdResp =  &data[0];
	retStatus = Execute4CC(gTFUHandle[pdIndex].portI2CAddress,  gTFUHandle[pdIndex].ecOnI2c, inOut);

	if (TASK_RESULT_SUCCESS != retStatus)
	{
		//platformUartPrint("LOG_ERROR:Error executing TFUc Command\n");
	}

	return retStatus;
}

/**
 * @brief  Implements the Topgun Firmware Update Programming Sequence through a State Machine
 *         The states, transition Events and response from the PD Controller is tabulated below
 * |----------------------------|--------------------------|---------------------------|-----------------|--------------------------------------------------|----------------|
 * |                                                       TFU State Transition Table                                                                                        |
 * |----------------------------|--------------------------|---------------------------|-----------------|--------------------------------------------------|----------------|
 * | States                     | Transition Event         | 4CC_CMD_SUCCESS           | 4CC_CMD_FAILURE | STREAM_SUCCESS                                   | STREAM_FAILURE |
 * |----------------------------|--------------------------|---------------------------|-----------------|--------------------------------------------------|----------------|
 * | TFU_START                  | Send TFUs                | TFU_INIT                  | TFU_START       | x                                                | x              |
 * |----------------------------|--------------------------|---------------------------|-----------------|--------------------------------------------------|----------------|
 * | TFU_INIT                   | Send TFUi                | TFU_DOWNLOAD              | TFU_START       | x                                                | x              |
 * |----------------------------|--------------------------|---------------------------|-----------------|--------------------------------------------------|----------------|
 * | TFU_STREAM_HEADERBLOCK     | Stream Header Block      | x                         | x               | TFU_DOWNLOAD                                     | TFU_START      |
 * |----------------------------|--------------------------|---------------------------|-----------------|--------------------------------------------------|----------------|
 * | TFU_DOWNLOAD               | Send TFUd                | TFU_STREAM_DATABLOCK      | TFU_START       | x                                                | x              |
 * |----------------------------|--------------------------|---------------------------|-----------------|--------------------------------------------------|----------------|
 * | TFU_STREAM_DATABLOCK       | Stream Data Block        | x                         | x               | BLOCK_COUNTER < TOTAL NUM BLOCK -> TFU_DOWNLOAD  | TFU_START      |
 * |----------------------------|--------------------------|---------------------------|-----------------|--------------------------------------------------|----------------|
 * |                            |                          |                           |                 | BLOCK_COUNTER = TOTAL NUM BLOCK -> TFU_APPCONIG  |                |
 * |----------------------------|--------------------------|---------------------------|-----------------|--------------------------------------------------|----------------|
 * | TFU_APPCONFIG              | Send TFUd for App Config | TFU_STREAM_APPCONFIGBLOCK |                 |                                                  |                |
 * |----------------------------|--------------------------|---------------------------|-----------------|--------------------------------------------------|----------------|
 * | TFU_STREAM_APPCONFIGBLOCK  | Stream App Config        | x                         | x               | TFU_COMPLETE                                     | TFU_START      |
 * |----------------------------|--------------------------|---------------------------|-----------------|--------------------------------------------------|----------------|
 * | TFU_COMPLETE               | Send TFUc                | TFU_START                 | TFU_START       | x                                                | x              |
 * |----------------------------|--------------------------|---------------------------|-----------------|--------------------------------------------------|----------------|
 * @retval None
*/
void tfuStateMachine(void)
{
	uint32_t deviceMode = 0;
	uint8_t localPDIndex = 0;
#ifdef TI_PD_PORT_ADDR_SWAP
	gTFUHandle[localPDIndex].portI2CAddress = TI_PD2_SMB_ADDR;
#else
	gTFUHandle[localPDIndex].portI2CAddress = TI_PD1_SMB_ADDR;
#endif
	gTFUHandle[localPDIndex].ecOnI2c = I2C1_HOST;
	gTFUHandle[localPDIndex].TFUStateMachine = TFU_START;
	gTFUHandle[localPDIndex].RunTFUStateMachine = true;
	u8_TFUProcRetry = 0;

	while (gTFUHandle[localPDIndex].RunTFUStateMachine)
	{
		u8_TFUStateMachine[localPDIndex] = gTFUHandle[localPDIndex].TFUStateMachine;
		u8_TFUdebug0 +=1;
		//for (localPDIndex = 0; localPDIndex < gPDMaxPDController; localPDIndex++)
		{
			if (false == gTFUHandle[localPDIndex].RunTFUStateMachine)
			{
				break;
			}

			//DelayXms(1000);
			gTFUHandle[localPDIndex].RunTFUStateMachine = false;

			switch (gTFUHandle[localPDIndex].TFUStateMachine)
			{
			case TFU_START:
			{
				gTFUHandle[localPDIndex].blockIncrementer = 0;
				gTFUHandle[localPDIndex].AppConfigOnly = false;
				platformWaitInMilliseconds(3000);

				if (TASK_RESULT_SUCCESS == tfuSendTFUs(localPDIndex))
				{
					// Wait for 500ms for the device to restart to TFU Mode
					platformWaitInMilliseconds(500);
					getMode(gTFUHandle[localPDIndex].portI2CAddress, (uint8_t*) &deviceMode);

					if (F211 == deviceMode)
					{
						//gTFUHandle[localPDIndex].TFUStateMachine = TFU_INIT;
						/*test update*/
						gTFUHandle[localPDIndex].AppConfigOnly = true;
						gTFUHandle[localPDIndex].TFUStateMachine = TFU_APPCONFIG;
						gTFUHandle[localPDIndex].RunTFUStateMachine = true;
						gTFUHandle[localPDIndex].blockByBlock = false;
						/*test update*/
					}
				}

				break;
			}

#if 0             //(TFU_FULL_UPDATE)

			case TFU_INIT:
			{
				gTFUHandle[localPDIndex].blockIncrementer = 0;
				gTFUHandle[localPDIndex].AppConfigOnly = false;

				if (TASK_RESULT_SUCCESS == tfuSendTFUi(localPDIndex))
				{
					gTFUHandle[localPDIndex].TFUStateMachine = TFU_STREAM_HEADERBLOCK;
					gTFUHandle[localPDIndex].RunTFUStateMachine = gTFUHandle[localPDIndex].blockByBlock?false:true;
				}
				else
				{
					//platformUartPrint("LOG_ERROR: Error during TFU Sequence : 0x%02X",gTFUHandle[localPDIndex].TFUStateMachine);
					tfuSendTFUe(localPDIndex);
					gTFUHandle[localPDIndex].TFUStateMachine = TFU_START;
				}

				break;
			}

			case TFU_STREAM_HEADERBLOCK:
			{
				if (localPDIndex > 0)
				{
					gTFUHandle[localPDIndex].FirmwareImageSize = gTFUHandle[0].FirmwareImageSize;
					gTFUHandle[localPDIndex].bufferredBlockSize = gTFUHandle[0].bufferredBlockSize;
					gTFUHandle[localPDIndex].RunTFUStateMachine = gTFUHandle[localPDIndex].blockByBlock?false:true;

					if ((gTFUHandle[localPDIndex].blockByBlock == false)
							|| ((gTFUHandle[localPDIndex].blockByBlock == true)
								&& (gTFUHandle[localPDIndex].bufferredBlockSize >= HB_ROOT_HEADER_LENGTH)))
					{
						platformWaitInMilliseconds(200);
						tfuSendTFUq(localPDIndex);
						gTFUHandle[localPDIndex].TFUStateMachine = TFU_DOWNLOAD;
					}
				}
				else
				{
					if (TFU_ERROR_CODE_NONE == tfuStreamHeaderBlock(localPDIndex))
					{
						if ((gTFUHandle[localPDIndex].blockByBlock == false)
								|| ((gTFUHandle[localPDIndex].blockByBlock == true)
									&& (gTFUHandle[localPDIndex].bufferredBlockSize >= HB_ROOT_HEADER_LENGTH)))
						{
							platformWaitInMilliseconds(200);
							tfuSendTFUq(localPDIndex);
							gTFUHandle[localPDIndex].TFUStateMachine = TFU_DOWNLOAD;
						}

						gTFUHandle[localPDIndex].RunTFUStateMachine = gTFUHandle[localPDIndex].blockByBlock?false:true;
					}
					else
					{
						//platformUartPrint("LOG_ERROR: Error during TFU Sequence : 0x%02X",gTFUHandle[localPDIndex].TFUStateMachine);
						tfuSendTFUe(localPDIndex);
						gTFUHandle[localPDIndex].TFUStateMachine = TFU_START;
					}
				}

				break;
			}

			case TFU_DOWNLOAD:
			{
				if (gTFUHandle[localPDIndex].blockIncrementer < gTFUHandle[localPDIndex].numDataBlock)
				{
					if (TASK_RESULT_SUCCESS == tfuSendTFUd(localPDIndex, gTFUHandle[localPDIndex].blockIncrementer))
					{
						gTFUHandle[localPDIndex].TFUStateMachine = TFU_STREAM_DATABLOCK;
						gTFUHandle[localPDIndex].RunTFUStateMachine = gTFUHandle[localPDIndex].blockByBlock?false:true;
					}
					else
					{
						//platformUartPrint("LOG_ERROR: Error during TFU Sequence : 0x%02X",gTFUHandle[localPDIndex].TFUStateMachine);
						tfuSendTFUe(localPDIndex);
						gTFUHandle[localPDIndex].TFUStateMachine = TFU_START;
					}
				}
				else
				{
					gTFUHandle[localPDIndex].TFUStateMachine = TFU_APPCONFIG;
					gTFUHandle[localPDIndex].RunTFUStateMachine = gTFUHandle[localPDIndex].blockByBlock?false:true;
				}

				break;
			}

			case TFU_STREAM_DATABLOCK:
			{
				if (localPDIndex > 0)
				{
					gTFUHandle[localPDIndex].bufferredBlockSize = gTFUHandle[0].bufferredBlockSize;
					gTFUHandle[localPDIndex].RunTFUStateMachine = gTFUHandle[localPDIndex].blockByBlock?false:true;

					if ((gTFUHandle[localPDIndex].blockByBlock == false)
							|| ((gTFUHandle[localPDIndex].blockByBlock == true)
								&& (gTFUHandle[localPDIndex].bufferredBlockSize >= gTFUHandle[localPDIndex].CurrentBlockSize)))
					{
						platformWaitInMilliseconds(150);
						gTFUHandle[localPDIndex].blockIncrementer++;
						gTFUHandle[localPDIndex].TFUStateMachine = TFU_DOWNLOAD;
					}
				}
				else
				{
					if (TFU_ERROR_CODE_NONE == tfuStreamDataBlock(localPDIndex, gTFUHandle[localPDIndex].blockIncrementer))
					{
						if ((gTFUHandle[localPDIndex].blockByBlock == false)
								|| ((gTFUHandle[localPDIndex].blockByBlock == true)
									&& (gTFUHandle[localPDIndex].bufferredBlockSize
										>= gTFUHandle[localPDIndex].CurrentBlockSize)))
						{
							platformWaitInMilliseconds(150);
							gTFUHandle[localPDIndex].blockIncrementer++;
							gTFUHandle[localPDIndex].TFUStateMachine = TFU_DOWNLOAD;
						}

						gTFUHandle[localPDIndex].RunTFUStateMachine = gTFUHandle[localPDIndex].blockByBlock?false:true;
					}
					else
					{
						//platformUartPrint("LOG_ERROR: Error during TFU Sequence : 0x%02X",gTFUHandle[localPDIndex].TFUStateMachine);
						tfuSendTFUe(localPDIndex);
						gTFUHandle[localPDIndex].TFUStateMachine = TFU_START;
					}
				}

				break;
			}

#endif

			case TFU_APPCONFIG:
			{
				// Send Appconfiguration Block which is Block Number as 12
				if (TASK_RESULT_SUCCESS == tfuSendTFUd(localPDIndex, MAX_DATA_BLOCKS))
				{
					//here !!
					gTFUHandle[localPDIndex].TFUStateMachine = TFU_STREAM_APPCONFIGBLOCK;
					gTFUHandle[localPDIndex].RunTFUStateMachine = gTFUHandle[localPDIndex].blockByBlock?false:true;
				}
				else
				{
					//platformUartPrint("LOG_ERROR: Error during TFU Sequence : 0x%02X",gTFUHandle[localPDIndex].TFUStateMachine);
					tfuSendTFUe(localPDIndex);
					gTFUHandle[localPDIndex].TFUStateMachine = TFU_START;

					if (u8_TFUProcRetry <= MAX_TFUUPDATE_RETRY)
					{
						u8_TFUProcRetry+=1;
						gTFUHandle[localPDIndex].RunTFUStateMachine = true;
					}
				}

				break;
			}

			case TFU_STREAM_APPCONFIGBLOCK:
			{
#if 0             //(TFU_FULL_UPDATE)

				if (localPDIndex > 0)
				{
					gTFUHandle[localPDIndex].bufferredBlockSize = gTFUHandle[0].bufferredBlockSize;
					gTFUHandle[localPDIndex].RunTFUStateMachine = gTFUHandle[localPDIndex].blockByBlock?false:true;

					if ((gTFUHandle[localPDIndex].blockByBlock == false) ||
							((gTFUHandle[localPDIndex].blockByBlock == true) &&
							 (gTFUHandle[localPDIndex].bufferredBlockSize >= HEADER_BLOCK_SIZE)))
					{
						tfuSendTFUq(localPDIndex);
						gTFUHandle[localPDIndex].TFUStateMachine = \
							gTFUHandle[localPDIndex].AppConfigOnly ? TFU_APPCONFIG_COMPLETE : TFU_COMPLETE;
					}
				}
				else
#endif
				{
					//here !!
					if (TFU_ERROR_CODE_NONE == tfuStreamDataBlock(localPDIndex, MAX_DATA_BLOCKS))
					{
						//here !!
						platformWaitInMilliseconds(100);

						if ((gTFUHandle[localPDIndex].blockByBlock == false) ||
								((gTFUHandle[localPDIndex].blockByBlock == true) &&
								 (gTFUHandle[localPDIndex].bufferredBlockSize >= HEADER_BLOCK_SIZE)))
						{
							tfuSendTFUq(localPDIndex);
							gTFUHandle[localPDIndex].TFUStateMachine = \
								gTFUHandle[localPDIndex].AppConfigOnly ? TFU_APPCONFIG_COMPLETE : TFU_COMPLETE;
						}

						gTFUHandle[localPDIndex].RunTFUStateMachine = gTFUHandle[localPDIndex].blockByBlock?false:true;
					}
					else
					{
						//platformUartPrint("LOG_ERROR: Error during TFU Sequence : 0x%02X",gTFUHandle[localPDIndex].TFUStateMachine);
						tfuSendTFUe(localPDIndex);
						gTFUHandle[localPDIndex].TFUStateMachine = TFU_START;

						if (u8_TFUProcRetry <= MAX_TFUUPDATE_RETRY)
						{
							u8_TFUProcRetry+=1;
							gTFUHandle[localPDIndex].RunTFUStateMachine = true;
						}
					}
				}

				break;
			}

#if 0             //(TFU_FULL_UPDATE)

			case TFU_COMPLETE:
			{
				if (TASK_RESULT_SUCCESS == tfuSendTFUc(localPDIndex, false, true))
				{
					gTFUHandle[localPDIndex].TFUStateMachine = TFU_START;
					platformWaitInMilliseconds(600);
					getMode(gTFUHandle[localPDIndex].portI2CAddress, (uint8_t*) &deviceMode);
					//platformUartPrint("LOG_INFO:TFU Image Download Successful\n");
				}
				else
				{
					//platformUartPrint("LOG_INFO:TFU Image Download Failed\n");
					tfuSendTFUq(localPDIndex);
					tfuSendTFUe(localPDIndex);
					gTFUHandle[localPDIndex].TFUStateMachine = TFU_START;
				}

				break;
			}

#endif

			case TFU_APPCONFIG_COMPLETE:
			{
#if 1

				if (TASK_RESULT_SUCCESS == tfuSendTFUc(localPDIndex, false, true, false))
				{
					//gTFUHandle[localPDIndex].TFUStateMachine = TFU_START;
					platformWaitInMilliseconds(600);
					getMode(gTFUHandle[localPDIndex].portI2CAddress, (uint8_t*) &deviceMode);
					//platformUartPrint("LOG_INFO:TFU Image Download Successful\n");
				}
				else
				{
					gTFUHandle[localPDIndex].TFUStateMachine = TFU_START;

					if (u8_TFUProcRetry <= MAX_TFUUPDATE_RETRY)
					{
						u8_TFUProcRetry+=1;
						gTFUHandle[localPDIndex].RunTFUStateMachine = true;
					}
				}

				break;
#else
				// jump out
				//gTFUHandle[localPDIndex].TFUStateMachine = TFU_START;
				sendSystemReset(gTFUHandle[localPDIndex].portI2CAddress, gTFUHandle[localPDIndex].ecOnI2c, true, false);
				platformWaitInMilliseconds(1500);
				sendSystemReset(gTFUHandle[localPDIndex].portI2CAddress, gTFUHandle[localPDIndex].ecOnI2c, false, true);
				platformWaitInMilliseconds(3500);
				getMode(gTFUHandle[localPDIndex].portI2CAddress, (uint8_t*) &deviceMode);

				//platformUartPrint("LOG_INFO:TFU App Config Only Download Successful\n");

				if (TI_PD_Push_AppConfig_Check())
				{
					gTFUHandle[localPDIndex].TFUStateMachine = TFU_START;

					if (u8_TFUProcRetry <= MAX_TFUUPDATE_RETRY)
					{
						u8_TFUProcRetry+=1;
						gTFUHandle[localPDIndex].RunTFUStateMachine = true;
					}
				}

				break;
#endif
			}

			default:
				break;
			}
		}
	}

	u8_TFUStateMachine[0] = gTFUHandle[0].TFUStateMachine;
}

UINT8 TI_PD_TFU_AppConfig(void)
{
	UINT8 u8DoAppConfig = FALSE;

	if (TI_PD_Push_AppConfig_Check())
	{
#if (EC_EXTWD_SUPPORT)
		DisableExternalWDT();
#endif
		tfuStateMachine();
#if (EC_EXTWD_SUPPORT)
		EnableExternalWDT();
#endif
		u8DoAppConfig = TRUE;
	}

	return u8DoAppConfig;
}

UINT8 TI_PD_Push_AppConfig_Check(void)
{
	UINT8 i, u8NeedPush2KB = FALSE;
	UINT8 u8Port;
	UINT8 u8BINVersion[8] = {0};
#ifdef TI_PD_PORT_ADDR_SWAP
	u8Port = PD_Port2;
#else
	u8Port = PD_Port1;
#endif
	memcpy((uint8_t*)&u8BINVersion[0],
		   (uint8_t*)&appConfig[FW_CUSTOMERUSE_OFFSET],
		   FW_CUSTOMERUSE_LENGTH);

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[u8Port].address, TPS65988_REG_CUSTUSE, PD_I2C_Read_Buffer, 0))
	{
		for (i = 0; i < 8; i++)
		{
			if (PD_I2C_Read_Buffer[i] != u8BINVersion[i])
			{
				u8NeedPush2KB = TRUE;
				break;
			}
		}
	}

	return u8NeedPush2KB;
}
#endif
