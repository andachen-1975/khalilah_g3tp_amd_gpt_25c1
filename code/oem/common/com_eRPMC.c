/**
 * @file
 * @copyright Copyright (c) Quanta Computer Inc. All rights reserved.
 *
 * @brief
 * This file is part of the OEM eRPMC (Embedded Remote Power Management Controller) software package.
 * It contains proprietary source code and confidential information belonging to Quanta Computer Inc.
 * Unauthorized copying, distribution, or disclosure of this file, in whole or in part, is strictly prohibited.
 * Use of this file is governed by the terms and conditions set forth in the applicable license agreement.
 *
 * @details
 * The code in this file implements core functionalities and interfaces for the eRPMC system,
 * enabling remote power management and monitoring capabilities for OEM hardware platforms.
 * It is designed to ensure secure, reliable, and efficient control of power-related operations
 * in embedded environments. All modifications or derivative works must retain this copyright
 * notice and comply with Quanta's licensing requirements.
 */

/*
 * ****************************************************************************
 * Include all header file
 * ****************************************************************************
 */
#include <include.h>
#include <string.h>
#ifdef Support_eRPMC

/**
 * @brief Initializes the eRPMC (Embedded Root of Platform Management Controller) module.
 *
 * This function performs the following initialization steps:
 * - Enables the eRPMC by setting the appropriate control register.
 * - Configures the SPCTRL8 register as part of hardware-specific setup.
 * - Initializes root key and counter parameters by calling Init_Counter().
 * - Enables the eSPI PUT_OOB interrupt and sets up related interrupt registers.
 * - Optionally protects the eFlash area if ERPMC_PROTECT is defined.
 *
 * This function should be called during system startup to ensure the eRPMC
 * and related security features are properly configured.
 */
void eRPMC_init(void)
{
	// eRPMC Enable
	RPMCC3R = erpmc_enable;
	//Jay - IT513XX_20240903_pw123 update <<++
	//ECReg(EC_Register_Base_Address+0x2046)=0x10;  // 2046h write X, assign to DLM (800000h+X*400h)
	//+Jay20241117
	SPCTRL8 = 0x10;
	//-Jay20241117
	//Jay - IT513XX_20240903_pw123 update ++>>
	// Rootkey / Counter parameters initialize
	Init_Counter();
	/* Enable eSPI PUT_OOB interrupt */
	SET_MASK(ESOCTRL1, PUT_OOB_STATUS);
	SET_MASK(IER19, Int_eSPI);
	ISR19 = Int_eSPI; // W/C interrupt status
#ifdef ERPMC_PROTECT
	eRPMC_Protect_Eflash_Area();
#endif
}

//=============================================================================
// 3.4.1 Write Root Key Register
//
// This command is used to initialize the Root Key Register corresponding to the received
// Counter Address with the received Root Key. It is expected to be used in an OEM
// manufacturing environment.
//
//=============================================================================
BYTE eRPMC_WriteRootKey(BYTE CounterAddr)
{
	BYTE i;

	// 1. RPMC message payload size is correct (including OP1 is 64 bytes)
	if (eRPMC_In_Message_Cnt != 64)
	{
		eRPMC_RamDebug(0x01);
		return eRPMC_Incorrect_payload_size;
	}

	// 2. Counter Address falls within the range of supported counters
	if (CounterAddr > Num_Counter - 1)
	{
		eRPMC_RamDebug(0x02);
		return eRPMC_00_CounterAddr_Error;
	}

	// 3. The Root Key Register corresponding to the requested Counter Address was
	//    previously uninitialized or initialized using a test/temporary key
	if (Get_Init_State(CounterAddr, Root_Key_Reg) == erpmc_Initialized)
	{
		eRPMC_RamDebug(0x03);
		return eRPMC_RootKey_Overwrite;
	}

	// 4. Truncated signature field is the same as least significant 224 bits of
	//    HMAC-SHA-256 based signature computed based on received input parameters
	if (HMAC_SHA_256(SHA_CMP,
					 (BYTE*)(eRPMC_In_Message + 4), 32,
					 (BYTE*)(eRPMC_In_Message + 0), 4,
					 (BYTE*)(eRPMC_In_Message + 36), eRPMC_TruncatedSignature_Length) != TRUE)
	{
		eRPMC_RamDebug(0x04);
		return eRPMC_Turncated_Signature_Error;
	}

	// a. MC_Init_State is checked. If MC_Init_State is uninitialized, the monotonic counter
	//    is initialized and MC_Init_State[Counter_Address] is set to Initialized State.
	if (Get_Init_State(CounterAddr, MC) == erpmc_Uninitialized)
	{
		Reset_Counter(CounterAddr);
		Set_Init_State(CounterAddr, MC, erpmc_Initialized);
	}

	// b. Root Key = 256'HFF.FF is checked. If Root Key != 256'HFF..FF then permanent root
	//    key is written to the root key register and
	//    Root_Key_Reg_Init_State[Counter_address] is set to Initialized State.
	for (i = 0; i < eRPMC_RootKey_Length; i++)
	{
		if (eRPMC_In_Message[4 + i] != 0xFF)
		{
			Write_RootKey(CounterAddr, (BYTE*)(eRPMC_In_Message + 4));
			Set_Init_State(CounterAddr, Root_Key_Reg, erpmc_Initialized);
			break;
		}
	}

	// c. HMAC_Key_Reg_Init_State[Counter_Address] is reset to uninitialized state
	//Set_Init_State(CounterAddr, HMAC_Key_Reg, erpmc_Uninitialized);
	Init_Counter();
	return eRPMC_Successful_Completion;
}

//=============================================================================
// 3.4.2 Update HMAC Key Register
//
// This command is used to update the HMAC-Key register corresponding to the received
// Counter Address with a new HMAC key calculated based on received input.
//
// This command is issued on every power cycle event. This HMAC key is stored in
// volatile memory.
//
//=============================================================================
BYTE eRPMC_UpdateHMACKey(BYTE CounterAddr)
{
	// 1. RPMC message payload size is correct (including OP1 = 40 bytes)
	if (eRPMC_In_Message_Cnt != 40)
	{
		eRPMC_RamDebug(0x11);
		return eRPMC_Incorrect_payload_size;
	}

	// 2. Counter Address falls within the range of supported counters
	if (CounterAddr > Num_Counter - 1)
	{
		eRPMC_RamDebug(0x12);
		return eRPMC_CounterAddr_Error;
	}

	// 3. The Monotonic Counter corresponding to the requested Counter Address was
	//    previously initialized
	if (Get_Init_State(CounterAddr, MC) == erpmc_Uninitialized)
	{
		eRPMC_RamDebug(0x13);
		return eRPMC_01_Counter_Uninitialized;
	}

	// 4. Signature matches the HMAC-SHA-256 based signature computed based on
	//    received input parameters.

	if (Update_HMACkey(CounterAddr) == FALSE)
	{
		eRPMC_RamDebug(0x14);
		return eRPMC_Signature_Error;
	}

#define Initialized		BIT7
	Set_Init_State(CounterAddr, HMAC_Key_Reg, Initialized);
	return eRPMC_Successful_Completion;
}

//=============================================================================
// 3.4.3 Increment Monotonic Counter
//
// This command is used to increment the Monotonic counter by 1.
//
//=============================================================================
BYTE eRPMC_IncreaseCounter(BYTE CounterAddr)
{
	BYTE counter[eRPMC_CounterData_Length];

	// 1. RPMC message payload size is correct. (Including OP1 = 40 bytes)
	if (eRPMC_In_Message_Cnt != 40)
	{
		eRPMC_RamDebug(0x21);
		return eRPMC_Incorrect_payload_size;
	}

	// 2. Counter Address falls within the range of supported counters
	if (CounterAddr > Num_Counter - 1)
	{
		eRPMC_RamDebug(0x22);
		return eRPMC_CounterAddr_Error;
	}

	// 3. The Monotonic Counter corresponding to the requested Counter Address was
	//    previously initialized
	if (Get_Init_State(CounterAddr, MC) == erpmc_Uninitialized)
	{
		eRPMC_RamDebug(0x23);
		return eRPMC_Counter_Uninitialized;
	}

	// 4. The HMAC Key Register corresponding to the requested Counter Address was
	//    previously initialized.
	if (Get_Init_State(CounterAddr, HMAC_Key_Reg) == erpmc_Uninitialized)
	{
		eRPMC_RamDebug(0x24);
		return eRPMC_HMACKey_Uninitialized;
	}

	// 5. The requested Signature matches the HMAC-SHA-256 based signature computed
	//    based on received input parameters.
	if (HMAC(SHA_CMP,
			 CounterAddr,
			 (BYTE*)(eRPMC_In_Message + 0), 8,
			 (BYTE*)(eRPMC_In_Message + 8), eRPMC_Signature_Length) != TRUE)
	{
		eRPMC_RamDebug(0x25);
		return eRPMC_Signature_Error;
	}

	// 6. The received Counter Data matches the current value of the counter read
	//    from the device.
	Read_Counter(CounterAddr, counter);

	if (memcmp((BYTE*)(eRPMC_In_Message + 4), counter, eRPMC_CounterData_Length) != 0)
	{
		eRPMC_RamDebug(0x26);
		return eRPMC_CounterData_Error;
	}

	Increment_Counter(CounterAddr);
	eRPMC_DebugCnt_Inc(CounterAddr); //
	return eRPMC_Successful_Completion;
}

//=============================================================================
// 3.4.4 Request Monotonic Counter
//
// This command is used to request the Monotonic counter value.
//
//=============================================================================
BYTE eRPMC_RequestCounter(BYTE CounterAddr)
{
	BYTE counter[eRPMC_CounterData_Length];

	// 1. RPMC message payload size is correct. (Including OP1 = 48 bytes)
	if (eRPMC_In_Message_Cnt != 48)
	{
		eRPMC_RamDebug(0x31);
		return eRPMC_Incorrect_payload_size;
	}

	// 2. Counter Address falls within the range of supported counters
	if (CounterAddr > Num_Counter - 1)
	{
		eRPMC_RamDebug(0x32);
		return eRPMC_CounterAddr_Error;
	}

	// 3. The Monotonic Counter corresponding to the requested Counter Address was
	//    previously initialized
	if (Get_Init_State(CounterAddr, MC) == erpmc_Uninitialized)
	{
		eRPMC_RamDebug(0x33);
		return eRPMC_Counter_Uninitialized;
	}

	// 4. The HMAC Key Register corresponding to the requested Counter Address was
	//    previously initialized
	if (Get_Init_State(CounterAddr, HMAC_Key_Reg) == erpmc_Uninitialized)
	{
		eRPMC_RamDebug(0x34);
		return eRPMC_HMACKey_Uninitialized;
	}

	// 5. The requested Signature matches the HMAC-SHA-256 based signature computed
	//    based on received input parameters
	if (HMAC(SHA_CMP,
			 CounterAddr,
			 (BYTE*)(eRPMC_In_Message + 0), 16,
			 (BYTE*)(eRPMC_In_Message + 16), eRPMC_Signature_Length) != TRUE)
	{
		eRPMC_RamDebug(0x35);
		return eRPMC_Signature_Error;
	}

	// In response to this command, the device reads the monotonic counter addressed
	// by counter address
	Read_Counter(CounterAddr, counter);
	ExRamDebug(counter[0]);
	ExRamDebug(counter[1]);
	ExRamDebug(counter[2]);
	ExRamDebug(counter[3]);
	// It calculates HMAC-SHA-256 signatures the second time, based on following
	// parameters
	// It loads the outgoing response buffer[383:0] with the resulting signature
	// 1. Outgoing response buffer[383: 288] = Tag[95:0]
	memcpy((BYTE*)(eRPMC_Out_Message + 3), (BYTE*)(eRPMC_In_Message + 4), eRPMC_Tag_Length);
	// 2. Outgoing response buffer[287:256] = Counter_Data[31:0]
	memcpy((BYTE*)(eRPMC_Out_Message + 15), counter, eRPMC_CounterData_Length);
	// 3. Outgoing response buffer[255:0] = Signature[255:0]
	HMAC(SHA_CPY,
		 CounterAddr,
		 (BYTE*)(eRPMC_Out_Message + 3), 16,
		 (BYTE*)(eRPMC_Out_Message + 19), eRPMC_Signature_Length); //
	return eRPMC_Successful_Completion;
}

//=============================================================================
// 3.4.5 Read RPMC Parameters
//
// This command is used to read RPMC parameters values.
//
//=============================================================================
BYTE eRPMC_ReadParameters(void)
{
	// Payload size is correct
	if (eRPMC_In_Message_Cnt != 1)
	{
		eRPMC_RamDebug(0x51);
		return eRPMC_9F_Incorrect_payload_size;
	}

	return eRPMC_Successful_Completion;
}

//=============================================================================
// 3.4 RPMC Commands
//
//  9Bh / 00h - Write Root Key Register
//  9Bh / 01h - Update HMAC Key Register
//  9Bh / 02h - Increment Monotonic Counter
//  9Bh / 03h - Request Monotonic Counter
//  9Fh / NA  - Read RPMC Parameters
//
//=============================================================================
void Process_eRPMC_OOB_Command(void)
{
	eRPMC_OpCode = eRPMC_In_Message[0];
	ExRamDebug(eRPMC_OpCode);

	// eRPMC OP1 CMD
	if (eRPMC_OpCode == 0x9B)
	{
		eRPMC_CmdType = eRPMC_In_Message[1];
		eRPMC_CounterAddr = eRPMC_In_Message[2];
		ExRamDebug(eRPMC_CmdType);
		ExRamDebug(eRPMC_CounterAddr);

		switch (eRPMC_CmdType)
		{
		// 9B/00 RPMC Write Root Key Register OOB Command
		case eRPMC_CmdType_WriteRootKey:
			// eRPMC_RamDebug(0x00); // start write root key
			eRPMC_ExtendedStatus = eRPMC_WriteRootKey(eRPMC_CounterAddr);
			// eRPMC_RamDebug(0x0F); // end write root key
			break; // end write root key

		// 9B/01 RPMC Update HMAC Key Register OOB Command
		case eRPMC_CmdType_UpdateHMACKey:
			// eRPMC_RamDebug(0x10); // start update HMAC key
			eRPMC_ExtendedStatus = eRPMC_UpdateHMACKey(eRPMC_CounterAddr);
			// eRPMC_RamDebug(0x1F); // end update HMAC key
			break; // end update HMAC key

		// 9B/02 RPMC Increment Monotonic Counter OOB Command
		case eRPMC_CmdType_IncreaseCounter:
			// eRPMC_RamDebug(0x20); // start increament counter
			eRPMC_ExtendedStatus = eRPMC_IncreaseCounter(eRPMC_CounterAddr);
			// eRPMC_RamDebug(0x2F); // end increament counter
			break; // end increament counter

		// 9B/03 RPMC Request Monotonic Counter OOB Command
		case eRPMC_CmdType_RequestCounter:
			// eRPMC_RamDebug(0x30); // start request counter
			eRPMC_ExtendedStatus = eRPMC_RequestCounter(eRPMC_CounterAddr);
			// eRPMC_RamDebug(0x3F); // end request counter
			break; // end request counter

		default:
			// not support CmdType
			eRPMC_RamDebug(0x40);
			eRPMC_ExtendedStatus = eRPMC_CmdType_Error;
			break;
		} // end switch case
	} // end eRPMC_OpCode = 0x9B
	// 9F Read RPMC Parameters Command
	else if (eRPMC_OpCode == 0x9F)
	{
		// eRPMC_RamDebug(0x50); // start read parameters
		eRPMC_ExtendedStatus = eRPMC_ReadParameters();
		// eRPMC_RamDebug(0x5F); // end read parameters
	} // end eRPMC_OpCode = 0x9F
	// not support eRPMC_OpCode
	else
	{
		eRPMC_RamDebug(0x60);
		eRPMC_ExtendedStatus = eRPMC_Fatal_Error;
	}

	ExRamDebug(eRPMC_ExtendedStatus);
}

/**
 * @brief Processes the Out-of-Band (OOB) response for eRPMC commands.
 *
 * This function constructs the appropriate OOB response message based on the current eRPMC_OpCode and command type.
 * It supports handling of the Read RPMC Parameters Command (0x9F) and various Write/Update/Increment/Request commands (0x9B and others).
 * The response message is populated with status and parameter information, and then the message is written to
 * the UPSTREAM_DATA buffer for transmission.
 *
 * Operation:
 * - For OpCode 0x9F: Constructs a 9-byte response containing extended status and parameter data.
 * - For OpCode 0x9B: Constructs a 3-byte response with device, counter address, and status.
 *   - If the command type is a "Request Counter", extends the response to 51 bytes.
 * - Populates ESUCTRL and UPSTREAM_DATA registers with formatted message and header information.
 */
void Process_eRPMC_OOB_Response(void)
{
	BYTE i;

	if (eRPMC_OpCode == 0x9F)
	{
		// 9F Read RPMC Parameters Command
		eRPMC_Out_Message_Cnt = 9; // Byte#2: Length[7:0] = 12h, Byte#5: Byte Count = 0Fh
		eRPMC_Out_Message[0] = eRPMC_ExtendedStatus; // Extended Status
		eRPMC_Out_Message[1] = eRPMC_Parmeter_31_24; // Parmeter table
		eRPMC_Out_Message[2] = eRPMC_Parmeter_23_16;
		eRPMC_Out_Message[3] = eRPMC_Parmeter_15_8;
		eRPMC_Out_Message[4] = eRPMC_Parmeter_7_0;
		eRPMC_Out_Message[5] = eRPMC_Parmeter_DEVICE0_31_24; // Parmeter Device 0
		eRPMC_Out_Message[6] = eRPMC_Parmeter_DEVICE0_23_16;
		eRPMC_Out_Message[7] = eRPMC_Parmeter_DEVICE0_15_8;
		eRPMC_Out_Message[8] = eRPMC_Parmeter_DEVICE0_7_0;
	}
	else
	{
		// eRPMC_OpCode = 0x9B & others
		eRPMC_Out_Message_Cnt = 3; // Byte#2: Length[7:0] = 0Ch,  Byte#5: Byte Count = 09h
		eRPMC_Out_Message[0] = eRPMC_Device; // Byte#12: eRPMC_Device
		eRPMC_Out_Message[1] = eRPMC_CounterAddr; // Byte#13: eRPMC_CounterAddr
		eRPMC_Out_Message[2] = eRPMC_ExtendedStatus; // Byte#14: eRPMC_ExtendedStatus

		if (eRPMC_OpCode == 0x9B)
		{
			// 9B/00 RPMC Write Root Key Register OOB Command
			// 9B/01 RPMC Update HMAC Key Register OOB Command
			// 9B/02 RPMC Increment Monotonic Counter OOB Command
			if (eRPMC_CmdType == eRPMC_CmdType_RequestCounter)
			{
				// 9B/03 RPMC Request Monotonic Counter OOB Command
				eRPMC_Out_Message_Cnt = (3 + 48); // Byte#2: Length[7:0] = 3Ch,  Byte#5: Byte Count = 39h
			}
		}
	} // end eRPMC_OpCode = 0x9B

	ESUCTRL1 = OOB_Message; // Byte#0: OOB message = 0x21
	ESUCTRL2 = 0x00; // Byte#1: tag[3:0] = 0, length[11:8] = 0,
	ESUCTRL3 = 9 + eRPMC_Out_Message_Cnt; // Byte#2: Length[7:0]
	UPSTREAM_DATA[0] = eRPMC_Dest_PCH; // Byte#3: Dest Slave Addr [7:1] 08h (PCH), Bit0:0
	UPSTREAM_DATA[1] = eRPMC_MCTP_SMB_CMD; // Byte#4: Command Code = 0Fh,
	UPSTREAM_DATA[2] = 6 + eRPMC_Out_Message_Cnt; // Byte#5: Byte Count
	UPSTREAM_DATA[3] = eRPMC_Src_EC; // Byte#6: Source Slave Address[7:1] = 07h(EC), Bit0:1
	UPSTREAM_DATA[4] = eRPMC_MCTP_HeadVer; // Byte#7: MCTP Reserved = 0, Header Version = 0x01
	UPSTREAM_DATA[5] = eRPMC_EID_ME; // Byte#8: Dest Endpoint ID = 0x50 (CSME = 0x50, EC = 0x40)
	UPSTREAM_DATA[6] = eRPMC_EID_EC; // Byte#9: Source Endpoint ID = 0x40
	UPSTREAM_DATA[7] = (MCTP_SOM + MCTP_EOM); // Byte#10: SOM = 1 (1:first cycle), EOM = 1 (1:last cycle),
	// Packet seq = 00/01
	// TO = 0, 1:request, 0:response
	// Message Tag = 0  (need check waveform)
	UPSTREAM_DATA[8] = (MCTP_IC + MCTP_MsgType); // Byte#11: IC = 0, Message Type = 0x7D

	for (i = 0; i < eRPMC_Out_Message_Cnt; i++)
	{
		UPSTREAM_DATA[9 + i] = eRPMC_Out_Message[i]; // Byte#12+
	}
}

/**
 * @brief Records an error event for eRPMC operations.
 *
 * This function prepares a data buffer containing error information based on the current
 * eRPMC operation code (`eRPMC_OpCode`). Depending on the opcode, it fills the buffer
 * with relevant details such as command type, counter address, and debug message.
 * The buffer is then written to persistent storage (e.g., eflash) using the `Write_Log` function.
 *
 * - If `eRPMC_OpCode` is 0x9B, the buffer includes the opcode, command type, counter address,
 *   and debug message.
 * - If `eRPMC_OpCode` is 0x9F, the buffer includes the opcode and debug message only.
 *
 * No action is taken if the opcode does not match the above cases.
 */
void eRPMC_Error_Record(void)
{
	BYTE data_buffer[4];
	BYTE length = 0;
	data_buffer[0] = eRPMC_OpCode;

	if (eRPMC_OpCode == 0x9B)
	{
		data_buffer[1] = eRPMC_CmdType;
		data_buffer[2] = eRPMC_CounterAddr;
		data_buffer[3] = eRPMC_DBG_Message; // eRPMC_ExtendedStatus;
		length = 4;
	}
	else if (eRPMC_OpCode == 0x9F)
	{
		data_buffer[1] = eRPMC_DBG_Message; // eRPMC_ExtendedStatus;
		length = 2;
	}

	// save log to eflash
	if (length != 0)
	{
		Write_Log(data_buffer, length);
	}
}
#endif // Support_eRPMC
//=============================================================================
