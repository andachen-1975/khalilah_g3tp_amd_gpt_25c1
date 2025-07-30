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
 * tfu.h: Firmware update protocol header for TPS6699x PD controller
 *
 */

#ifndef _TI_TFU_H__
#define _TI_TFU_H__

#include "ti_config.h"

#if 1
//#include <stdint.h>
//#include <stdbool.h>

//#include "../inc/tps6699x.h"

#define HASH_MATCH                  (0x00)
#define HASH_MISMATCH               (0x01)
#define HASH_LENGTH                 (32) // SHA-256 hash length

#define APPCONFIG_DATA_BLOCK        (12)
#define MAX_DATA_BLOCKS             (12)
#define TFUC_MAGIC_KEY              (0xAC)

// Anant: only keep those that you use in C file - others should be deleted
#define BLOCK_ID_APPCONFIG_ONLY     0xACEA0003  // indicates a block or file from AppConfig data
#define BLOCK_ID_FW_IMAGE_ONLY      0xACEB0003  // indicates TI FW (flash image) Binary
#define BLOCK_ID_REVOCATION         0xACEC0003  // reserved for Key revoCation block
#define BLOCK_ID_ROOT_HEADER        0xACED0003  // indicates a Root Header block 
#define BLOCK_ID_FIRMWARE_HEADER    0xACEE0003  // indicates a FW Header block
#define BLOCK_ID_FULL_FLASH_BUNDLE  0xACEF0003  // indicates a full flash binary file (that includes AppConfig data)

#define HEADER_BLOCK_SIZE           (0x800)     // (2K)
#define DATA_BLOCK_SIZE             256	//(0x4000)    // 16K
#define DATA_BLOCK_CHUNK            (0x800)     // (2K)
#define APP_CONFIG_BLOCK_SIZE       (0x800)     // (2K)
#define TRIM_CONFIG_SIZE            (0x400)     // (1K)
#define SIGNATURE_LENGTH            (384)

#define TFU_MAX_TIMEOUT             (2000)      // Max Timeout Value (33 Mins)
#define TFUD_MAX_TIMEOUT            (150)       // Max Timeout Value (2.5 Mins)

#define HEADER_BLOCK_STATUS_SIZE    (13)        // TBD_APK: Using 13 instead of 12, and not allocating space for tfuiAuthStatus
// as defined in Section 13.5 of TFU's UG
// Check w/ Systems if this is OK - New definition in tTFUiBlockStatus

#define FW_IMAGE_ID_OFFSET          (0x000)
#define FW_IMAGE_ID_LENGTH          (0x004)

#define HB_ROOT_HEADER_METADATA_OFFSET  (FW_IMAGE_ID_OFFSET + FW_IMAGE_ID_LENGTH)
#define HB_ROOT_HEADER_METADATA_LENGTH  (8)

#define HB_ROOT_HEADER_HASH_OFFSET      (HB_ROOT_HEADER_METADATA_OFFSET + HB_ROOT_HEADER_METADATA_LENGTH)
#define HB_ROOT_HEADER_LENGTH           (HEADER_BLOCK_SIZE)

#define DB_FIRMARE_IMAGE_METADATA_LENGTH            (8)
#define DB_FIRMARE_IMAGE_METADATA_OFFSET(blockNum)  ((HB_ROOT_HEADER_HASH_OFFSET + \
                                                        HB_ROOT_HEADER_LENGTH) + \
                                                        ((DATA_BLOCK_SIZE + \
                                                        DB_FIRMARE_IMAGE_METADATA_LENGTH) * \
                                                        blockNum))

#define DB_FIRMARE_IMAGE_OFFSET(blockNum)   (DB_FIRMARE_IMAGE_METADATA_OFFSET(blockNum) + \
                                                DB_FIRMARE_IMAGE_METADATA_LENGTH)

#define DB_APP_CONFIG_METADATA_LENGTH   (8)
#define FW_CUSTOMERUSE_OFFSET		(0x004E)
#define FW_CUSTOMERUSE_LENGTH		(8)


#define HB_ROOT_HEADER_FIRMIMAGE_SIZE_OFFSET    (0x4F8) // Firmware Image Size is stored at this offset of TFU Bundle
// This size excludes App Configuration and Header Block
// TPS6699X Firmware update protocol states
typedef enum
{
	TFU_START,
	TFU_INIT,
	TFU_STREAM_HEADERBLOCK,
	TFU_DOWNLOAD,
	TFU_STREAM_DATABLOCK,
	TFU_APPCONFIG,
	TFU_STREAM_APPCONFIGBLOCK,
	TFU_COMPLETE,
	TFU_APPCONFIG_COMPLETE,
	TFU_QUERY,
	TFU_ERROR
} tTFUState;

// TPS6699X Firmware update error states
typedef enum
{
	TFU_ERROR_CODE_NONE,
	TFU_ERROR_TFUI_STREAM_FAILED,           // Failed to Stream Header Block
	TFU_ERROR_TFUD_STREAM_FAILED,           // Failed to Stream Data Block
	TFU_ERROR_TFUD_PARM_NOTMATCH,           // Failed to Stream Data Block
} tTFUErrorCode;

// TPS6699X Firmware update protocol book-keeping variables
typedef struct
{
	uint8_t     numDataBlock;
	uint8_t     blockIncrementer;
	uint8_t     streamingI2CAddress;
	uint8_t     portI2CAddress;

	//	uint8_t     i2cSpeed;
	uint8_t     tfuMode;
	uint8_t     ecOnI2c;
	uint8_t     blockByBlock;

	volatile tTFUState   TFUStateMachine;
	volatile bool        RunTFUStateMachine;
	volatile bool        AppConfigOnly;
	volatile bool        interruptActive;

	uint32_t    CurrentBlockSize;
	uint32_t    FirmwareImageSize;
	uint32_t    bufferredBlockSize;
} tTFUHandle;

//extern uint8_t gDataPayload[DATA_BLOCK_SIZE];

// TPS6699X Firmware update protocol block input parameters
typedef struct
{
	uint16_t NumOfBlock;                // Total number of data blocks,
	// excluding the Header and AppConfig blocks
	uint16_t BlockSize;                 // Header block size (Fixed, Max 2kB)
	uint16_t TimeoutInSecs;             // Timeout for the entire firmware update
	// including the Header and AppConfig blocks
	// LSB is 1000ms - This shall be reflected in TFU_TIMEOUT_RESOLUTION_MS
	uint16_t SlaveAddr;                 // Slave address for the burst data
} tTFUiInput;

// TPS6699X Firmware update protocol block output parameters
typedef struct
{
	uint8_t result;                     // Result
} tTFUiOutput;

// TPS6699X Firmware update protocol block output parameters
typedef struct
{
	uint8_t result;                     // Result
} tTFUdOutput;

// TPS6699X Firmware update protocol block output parameters
typedef struct
{
	uint16_t BlockNum;                  // Data block number
	uint16_t BlockSize;                 // Header block size (Variable, Max 16kB)
	uint16_t TimeoutInSecs;             // Timeout for Rx/authentication of block
	// LSB is 1000ms - This shall be reflected in TFU_TIMEOUT_RESOLUTION_MS
	uint16_t SlaveAddr;                 // Slave address for the burst data
} tTFUdInput;

// TPS6699X Firmware update protocol query status
typedef enum
{
	TFU_QUERY_TFU_STATUS = 0,
} tTFUqCommandType;

// TPS6699X Firmware update protocol state machine status
typedef enum
{
	TFU_DEFAULT_STATUS          = 0,
	TFU_IN_PROGRESS_STATUS      = 1,
	TFU_STORE_BANK0_STATUS      = 2,
	TFU_STORE_BANK1_STATUS      = 3,
} tTFUqRegionNum;

// TPS6699X Firmware update protocol TFUq input parameters
typedef struct
{
	//tTFUqRegionNum regionNum;                  // 0 & 1= Status of TFU under process
	uint8_t regionNum;                  // 0 & 1= Status of TFU under process
	// 2 = Status of Stored Bank 0 Status
	// 3 = Status of Stored Bank 1 Status
	//tTFUqCommandType commandType;              // 0 = Query, >0 = TBD
	uint8_t commandType;              // 0 = Query, >0 = TBD
} tTFUqInput;

// TPS6699X Firmware update protocol TFUc inputparameters
typedef struct
{
	uint8_t switchBank;
	uint8_t copyActiveToBackup;
	uint8_t donotresetfirmware;
} tTFUcInput;

// TPS6699X Firmware update protocol TFUq output parameters
//typedef struct __attribute__((packed))
//{
//	uint8_t activeHost;
//	uint8_t reserved1;
//	uint16_t reserved2;
//	uint8_t blockStatus[16];
//	uint32_t numOfHeaderBytesReceived;
//	uint32_t reserved3;
//	uint32_t numOfDataBytesReceived;
//	uint32_t reserved4;
//	uint16_t numOfAppConfigUpdates;
//	uint16_t reserved5;
//} tTFUQueryReturn;
//
extern void tfuStateMachine(void);
extern UINT8 TI_PD_TFU_AppConfig(void);
extern UINT8 TI_PD_Push_AppConfig_Check(void);
//extern void printTFUqResponse(tTFUQueryReturn* tfuqResponse);
#endif
#endif // __TFU_H__
