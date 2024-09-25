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
 * tps6699x.h: Device specific definitions
 *
 */

#ifndef _TI_TPS6699x_H__
#define _TI_TPS6699x_H__

#if 1
#include <stdint.h>
#include <stdbool.h>

// 4CC task result status
typedef enum
{
	TASK_RESULT_SUCCESS  = 0,
	TASK_RESULT_ABORT    = 1,
	TASK_RESULT_RESERVED = 2,
	TASK_RESULT_REJECT   = 3,
	TASK_RESULT_TIMEDOUT = 0xFE,
	TASK_RESULT_ERROR    = 0xFF
} t4CCTaskResult;

// 4CC command parameters
typedef struct
{
	uint32_t    cmd;            // Anant: add comments to all parameters here for user to understand
	bool        noCmdCheck;
	uint8_t     cmdArgsLen;
	uint16_t    cmdWaitTimeus;
	uint8_t     *cmdArgs;
	uint8_t     *cmdResp;
} tCmdInOut;

// I2C Connections where the Host Can get Connected to.
typedef enum
{
	I2C1_HOST = 0,
	I2C2_HOST,
	I2C4_HOST
} tI2cHost;

// PD controller Host Interface Registers

#define PD_VENDORID_REG         (0x0)
#define PD_VENDORID_LENGTH      (4)

#define PD_DEVICEID_REG         (0x1)
#define PD_DEVICEID_LENGTH      (4)

#define PD_MODE_REG             (0x3)
#define PD_MODE_LENGTH          (4)

#define PD_UUID_REG             (0x5)
#define PD_UUID_LENGTH          (16)

#define PD_CUSTOMERUSE_REG      (0x6)
#define PD_CUSTOMERUSE_LENGTH   (8)

#define PD_VERSION_REG          (0xF)
#define PD_VERSION_LENGTH       (4)

#define PD_BOOTFLAGS_REG        (0x2D)
#define PD_BOOTFLAGS_LENGTH     (52)

#define PD_BUILD_REG            (0x2E)
#define PD_BUILD_LENGTH         (64)

#define PD_DEVINFO_REG          (0x2F)
#define PD_DEVINFO_LENGTH       (64)

/**
 * @note: CMD1 Register is associated with the I2C1 of TPS6699x.
 *        TPS6699x asserts the I2C1_IRQ on completion of 4CC CMD
 *        by setting cmd_complete event in the I2C_EVENT1 register.
*/
#define PD_CMD1_REG             (0x08)
#define PD_CMD1_LENGTH          (4)

/**
 * @note: DATA1 Register is associated with the I2C1 of TPS6699x.
 *        TPS6699x uses the contents of DATA1 register as the command
 *        arguments for the 4CC CMD in CMD1 Register. This Register
 *        is also used for storing the output of the 4CC CMD.
*/
#define PD_DATA1_REG            (0x09)
#define PD_DATA1_LENGTH         (64)

/**
 * @note: CMD2 Register is associated with the I2C2 of TPS6699x.
 *        TPS6699x asserts the I2C2_IRQ on completion of 4CC CMD
 *        by setting cmd_complete event in the I2C_EVENT2 register.
*/
#define PD_CMD2_REG             (0x10)
#define PD_CMD2_LENGTH          (4)

/**
 * @note: DATA2 Register is associated with the I2C2 of TPS6699x.
 *        TPS6699x uses the contents of DATA2 register as the command
 *        arguments for the 4CC CMD in CMD2 Register. This Register
 *        is also used for storing the output of the 4CC CMD.
*/
#define PD_DATA2_REG            (0x11)
#define PD_DATA2_LENGTH         (64)

/**
 * @note: CMD3 Register is associated with the I2C4 of TPS6699x.
 *        TPS6699x does not have any I2C IRQ associated with it.
*/
#define PD_CMD3_REG             (0x12)
#define PD_CMD3_LENGTH          (4)

/**
 * @note: DATA3 Register is associated with the I2C4 of TPS6699x.
 *        TPS6699x uses the contents of DATA3 register as the command
 *        arguments for the 4CC CMD in CMD3 Register. This Register
 *        is also used for storing the output of the 4CC CMD.
*/
#define PD_DATA3_REG            (0x13)
#define PD_DATA3_LENGTH         (64)


/**
 * @note : Interrupt event bit field for I2C_EC_IRQ (I2C1_IRQ).
 *         If any bit in this register is 1, then the I2C_EC_IRQ
 *         (I2C1_IRQ) pin is pulled low.Bytes 1 to 10 of this
 *         register are port-specific, but Byte 11( Bits 80-87)
 *         is common to all ports in the TPS6699x
*/
#define PD_INTEVENT1_REG        (0x14)
#define PD_INTEVENT1_LENGTH     (11)

/**
 * @note : Interrupt event bit field for I2C2_IRQ.
 *         If any bit in this register is 1, then the I2C2_IRQ
 *         pin is pulled low.Bytes 1 to 10 of this
 *         register are port-specific, but Byte 11( Bits 80-87)
 *         is common to all ports in the TPS6699x
*/
#define PD_INTEVENT2_REG        (0x15)
#define PD_INTEVENT2_LENGTH     (11)

/**
 * @note : Interrupt clear bit fields for INT_EVENT1.
*/
#define PD_INTCLEAR1_REG        (0x18)
#define PD_INTCLEAR1_LENGTH     (11)

/**
 * @note : Interrupt clear bit fields for INT_EVENT2.
*/
#define PD_INTCLEAR2_REG        (0x19)
#define PD_INTCLEAR2_LENGTH     (11)

#define CONV_4CC_TO_WORD(_A_, _B_, _C_, _D_) ((_D_ << 24) | (_C_ << 16) | (_B_ << 8) | _A_)

// TPS6699x i2c communication information
typedef struct __attribute__((packed))
{
	uint8_t systemRegI2cAddr;
	uint8_t portRegI2cAddr;
	uint8_t portInGoose;
} tPortPPCommInfo;

// TPS6699x Boot status information - helpful to know flash bank image status or errors
typedef struct  __attribute__((packed))
{
	// Bytes 1 to 4 for BOOT Code Stage and Errors
	uint8_t            bootStage            : 4;
	uint8_t            bootError            : 4;
	uint8_t            socConfigError       : 4;
	uint8_t            timeOutError         : 4;
	uint8_t            blError              : 4;
	uint8_t            userConfigError      : 4;
	uint8_t            flashError           : 4;
	uint8_t            authError            : 4;
	// Bytes 5 to 8 for Reset Reason
	uint32_t           resetReason;
	// Bytes 9 to 16 for Power Path Info
	uint8_t            totalNumPPs          : 2;
	uint8_t            isExtPPPresent       : 1;
	uint8_t            portACommError       : 1;
	uint8_t            portBCommError       : 1;
	uint8_t                                 : 3;
	uint8_t            reserved1;
	tPortPPCommInfo    portAInfo;
	tPortPPCommInfo    portBInfo;
	// Bytes 17 to 20 for Dead Battery Details
	uint8_t            deadBatteryFlag      : 1;
	uint8_t            dbPortBPowerProvider : 1;
	uint8_t            dbPortAPowerProvider : 1;
	uint8_t            portASinkSwitch      : 1;
	uint8_t            portBSinkSwitch      : 1;
	uint8_t                                 : 3;
	uint8_t            commErrorRegAddrPortA;
	uint8_t            commErrorRegAddrPortB;
	uint8_t            reserved4;
	// Byte 21 to 28  I2C Target Address Decoded
	uint8_t            portAI2c1TrgtAddr;
	uint8_t            portBI2c1TrgtAddr;
	uint8_t            portAI2c2TrgtAddr;
	uint8_t            portBI2c2TrgtAddr;
	uint8_t            portAI2c4TrgtAddr;
	uint8_t            portBI2c4TrgtAddr;
	uint8_t            reserved5;
	uint8_t            reserved6;
	// Byte 29 to 32 Flash Bank Details
	uint8_t            activeBank           : 2;
	uint8_t            bank0Valid           : 1;
	uint8_t            bank1Valid           : 1;
	uint8_t                                 : 4;
	uint8_t            rootKeyIndex         : 4;
	uint8_t            fwKeyIndex           : 4;
	uint8_t            reserved7;
	uint8_t            reserved8;
	// Byte 33 to 40 Flash Bank Image Version Details
	uint32_t            bank0FWVersion;
	uint32_t            bank1FWVersion;
	// Byte 41 to 44 Add Index Values
	uint16_t           adcInValue;
	uint16_t           adcInIndex;
	// Byte 45 to 52 Dead Battery CC ADC Value
	uint16_t          portADbCCValue[2];
	uint16_t          portBDbCCValue[2];
} tBootStatus;  // Exposed to HI as is from this location in both ROM and APP

// TPS6699x interrupt events
typedef struct __attribute__((packed))
{
	uint8_t Reserved1;
	uint8_t Reserved2;
	uint8_t Reserved3;
	uint8_t                                       : 1;  //24
	uint8_t                                       : 1;  //25
	uint8_t                                       : 1;  //26
	uint8_t                                       : 1;  //27
	uint8_t                                       : 1;  //28
	uint8_t                                       : 1;  //29
	uint8_t Cmd1Complete                          : 1;  //30
	uint8_t Cmd2Complete                          : 1;  //31
	uint8_t Reserved4;
	uint8_t Reserved5;
	uint8_t Reserved6;
	uint8_t Reserved7;
	uint8_t Reserved8;
	uint8_t Reserved9;
	uint8_t AppLoaded            : 1  ;      //
	uint8_t ReadyForF211Image    : 1  ;      //
	uint8_t                      : 1  ;      //
	uint8_t ReadyForF911Image    : 1  ;      //
	uint8_t bootError            : 1  ;      //
	uint8_t ReadyForTFUd         : 1  ;      //
	uint8_t                      : 2  ;      //
} tIntEvent;



#define F211 CONV_4CC_TO_WORD('F','2','1','1')

//  external interfaces
// read all major PD registers
extern void printAllRegisters(int pdI2cAddress);

// Read VendorID, DeviceID & UUID register from PD controller
extern void getID(int pdI2cAddress);

// Read FW Version, Build / Device Information & Customer Use register from PD controller
extern void printVersion(int pdI2cAddress);

// Read Mode register from PD controller
extern void getMode(int pdI2cAddress, uint8_t* mode);
extern void printMode(int address);

// Read Boot Status;
extern void getBootStatus(int pdI2cAddress, tBootStatus* bootFlag);

// Read Int Event Register
extern void getIntEvent(int pdI2cAddress, int eventReg, tIntEvent* intEvent);
// Clear Interrupt Events by writting to Clear Int Event Register
extern void clearIntEvent(int pdI2cAddress, uint8_t intClearReg, tIntEvent intEvent);
// Clear all Interrupt Events
extern void clearAllIntEvents(int pdI2cAddress, uint8_t intClearReg);

// Send reset command to PD Controller
extern void sendSystemReset(int address, tI2cHost host, bool switchBank, bool copyBank);

// Send Stream of TFU Data
extern int streamTFUdata(int address, int length, unsigned char *data);

// Execute a 4CC command on the TPS6699x device
extern t4CCTaskResult Execute4CC(uint8_t pdI2cAddress, tI2cHost host, tCmdInOut cmdInOut);

// Read Data Register for Command Response
extern void getCmdResp(int pdI2cAddress, int dataReg, uint8_t* resp);
#endif
#endif // __TPS6699x_H__
