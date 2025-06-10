/**
 * @file eRPMC.h
 * @copyright Copyright (c) Quanta Computer Inc. All rights reserved.
 * 
 * @brief OEM eRPMC (Embedded Root Power Management Controller) header file.
 *
 * This header file provides the interface definitions, data structures, and function
 * prototypes for the eRPMC module, which is an OEM-specific implementation by Quanta.
 * The eRPMC module is responsible for managing power, monitoring system states, and
 * providing control mechanisms for embedded systems. All usage, modification, and
 * distribution of this file are subject to Quanta's licensing terms and conditions.
 */

#ifndef COM_ERPMC_H
#define COM_ERPMC_H
#include <COM_ERPMC_TYPE.H>

//*****************************************************************************
#define Num_RPMC 1 // Num_RPMC: Number of supported RPMC Devices
#define Num_Counter 4 // Num_Counter: Number of supported Monotonic Counters

//*****************************************************************************
#define DEBUG_eRPMC_MESSAGE TRUE

#if DEBUG_eRPMC_MESSAGE
#define eRPMC_RamDebug(x) 	\
	RamDebug(x);     		\
	eRPMC_DBG_Message = (x);
#define eRPMC_DebugCnt_Inc(x) \
	eRPMC_DBG_Counter[x]++;
#else
#define eRPMC_RamDebug(x)
#define eRPMC_DebugCnt_Inc(x)
#endif

//*****************************************************************************
#define RootKey_Storage(x) (void *)(eRPMC_Rootkey_Base(x))
#define HMAC_Storage(x) eRPMC_Data[x].HMAC_Key

//*****************************************************************************
#define erpmc_Uninitialized 0xFF
#define erpmc_Initialized 0x00

//*****************************************************************************
#define Set_Init_State(idx, sel, sta) eRPMC_Data[idx].sel##_Init_State = sta
#define Get_Init_State(idx, sel) eRPMC_Data[idx].sel##_Init_State

//*****************************************************************************
#define eRPMC_RootKey_Length (32)
#define eRPMC_TruncatedSignature_Length (28)
#define eRPMC_HMACKey_Length (32)
#define eRPMC_Signature_Length (32)
#define eRPMC_KeyData_Length (4)
#define eRPMC_CounterData_Length (4)
#define eRPMC_Tag_Length (12)

//*****************************************************************************
// MCTP Header
//*****************************************************************************
// Intel ME OOB MCTP Handler address[7:0]
#define eRPMC_Dest_PCH ((0x08 << 1) + 0) // 10h(Dest)
#define eRPMC_Src_PCH ((0x08 << 1) + 1) // 11h(Src)
// eSPI/EC Address[7:0]
#define eRPMC_Dest_EC ((0x07 << 1) + 0) // 0Eh(Dest)
#define eRPMC_Src_EC ((0x07 << 1) + 1) // 0Fh(Src)
#define eRPMC_MCTP_SMB_CMD 0x0F // 0Fh for MCTP over SMBus messages
#define eRPMC_MCTP_HeadVer 0x01
#define eRPMC_EID_ME 0x50
#define eRPMC_EID_EC 0x40
#define MCTP_SOM BIT(7) // Start of Message flag
#define MCTP_EOM BIT(6) // End of Message flag
#define MCTP_IC (0 << 7)
#define MCTP_MsgType 0x7D

//*****************************************************************************
// Cmd Type
//*****************************************************************************
#define eRPMC_CmdType_WriteRootKey 0x00
#define eRPMC_CmdType_UpdateHMACKey 0x01
#define eRPMC_CmdType_IncreaseCounter 0x02
#define eRPMC_CmdType_RequestCounter 0x03

//*****************************************************************************
// Extended Status - INTEL DOC. #739180, #328802-001EN
//*****************************************************************************
// OpCode = 9Bh
//=============================================================================
// This status must be set on successful completion (no errors) of OP1 command.
// cmdtype = 00, 01, 02, 03
#define eRPMC_Successful_Completion BIT(7) // Successful Completion

//-----------------------------------------------------------------------------
// This bit is set only when the correct payload size is
// received. When cmdtype = 0, this error bit must be set
// on Root Key Register Overwrite or Counter Address out
// of range or Truncated Signature mis-match error.
// For remaining cmdtype = 1 this bit is set when the
// corresponding monotonic counter is uninitialized
//-----------------------------------------------------------------------------
// cmdtype = 0
#define eRPMC_RootKey_Overwrite BIT(1) // Root Key Register Overwrite
#define eRPMC_00_CounterAddr_Error BIT(1) // Counter Address out of range
#define eRPMC_Turncated_Signature_Error BIT(1) // Truncated Signature mis-match error

// cmdtype = 1
#define eRPMC_01_Counter_Uninitialized BIT(1) // Monotonic counter is uninitialized

//-----------------------------------------------------------------------------
// This bit must be set on Signature Mismatch, Counter
// Address out of range when correct payload size is
// received; or Cmdtype is out of range; or incorrect
// payload size is received.
//-----------------------------------------------------------------------------
// cmdtype = 01, 02, 03
#define eRPMC_Signature_Error BIT(2) // Signature mismatch

// cmdtype = 00, 01, 02, 03
#define eRPMC_CounterAddr_Error BIT(2) // Counter Address out of range
#define eRPMC_CmdType_Error BIT(2) // CmdType out of range
#define eRPMC_Incorrect_payload_size BIT(2) // Incorrect payload size

//-----------------------------------------------------------------------------
// This bit must be set on HMAC Key Register (or Root Key
// register) uninitialized on previous OP1 command when
// correct payload size is received
//-----------------------------------------------------------------------------
// cmdtype = 02, 03
#define eRPMC_HMACKey_Uninitialized BIT(3) // HMAC Key Register Uninitialized
#define eRPMC_Counter_Uninitialized BIT(3) // Monotonic Counter Uninitialized

//-----------------------------------------------------------------------------
// This bit must be set on Counter Data Mismatch on
// previous increment when correct payload size is
// received
//-----------------------------------------------------------------------------
// cmdtype = 02
#define eRPMC_CounterData_Error BIT(4) // Monotonic Counter Data Mismatch

//-----------------------------------------------------------------------------
// Fatal Error, e.g. program fail, no valid counter found
// after initialization. This can be set at the discretion of
// the flash vendor
//-----------------------------------------------------------------------------
//  -
#define eRPMC_Fatal_Error BIT(5) // Fatal Error

//=============================================================================
// OpCode = 9Fh (read parameters)
//=============================================================================
// This bit is only set when incorrect payload size is received.
//-----------------------------------------------------------------------------
#define eRPMC_9F_Incorrect_payload_size BIT(1) // Incorrect payload size

//*****************************************************************************
// Table Parmeter support
// 31:8      Reserved                        000000h
// 7:4       Document Version. Default=0.    0h
// 3:2       Reserved                        00b
// 1:0       Num_RPMC: Number of supported RPMC Devices    01b
//*****************************************************************************
#define eRPMC_Parmeter_31_24 0x00
#define eRPMC_Parmeter_23_16 0x00
#define eRPMC_Parmeter_15_8 0x00
#define eRPMC_Parmeter_7_0 Num_RPMC //

//*****************************************************************************
// RPMC Parameters, RPMC Device 0:
// Bits      Description                     Value
// 31:28     Update_Rate                     0h
// 27:26     RPMC Device                     00b
// 25        MC_Size                         0b
// 24        SHA_Size: 0=SHA-256, 1=SHA-384. Default = 0. (0b)
// 23:16     Reserved                        00h
// 15:8      OP1: OP1 Opcode for RPMC Devices. Default = 9Bh (9Bh)
// 7:0       Num_Counter-1: Number of supported Monotonic Counters-1 (0-FFh)
//*****************************************************************************
#define eRPMC_Parmeter_DEVICE0_31_24 0x00
#define eRPMC_Parmeter_DEVICE0_23_16 0x00
#define eRPMC_Parmeter_DEVICE0_15_8 0x9B
#define eRPMC_Parmeter_DEVICE0_7_0 (Num_Counter - 1) //

//*****************************************************************************
//Jay-20241225 change eRPMC_Log_eflash_addr from 0x78000 to 0x69000 <<++
#define MAX_EFLH_SIZE 0x80000 // 512K
#define Middle_Page_Num 8 // 8K
#define Low_Page_Num 8 // 8K

//*****************************************************************************
#define eRPMC_RootKey_eflash_addr 0x7E000 // (MAX_EFLH_SIZE - 0x2000) = 504th 8KB (0x7E000 ~ 0x7FFFF)
#define eRPMC_Rootkey_Base(x) eRPMC_RootKey_eflash_addr + (x * eRPMC_RootKey_Length)
//*****************************************************************************
#define eRPMC_Count_L0_eflash_addr 0x7C000        // 496th - 504th (0x7C000 ~ 0x7DFFF) 8KB (0x2000) - 7C0, 7C4, 7C8, 7CC, 7D0, 7D4, 7D8, 7DC
// 476th - 484th (0x77000 ~ 0x78FFF) 8KB (0x2000) - 770, 774, 778, 77C, 780, 784, 788, 78C
// 456th - 464th (0x72000 ~ 0x73FFF) 8KB (0x2000) - 720, 724, 728, 72C, 730, 734, 738, 73C
// 436th - 444th (0x6D000 ~ 0x6EFFF) 8KB (0x2000) - 6D0, 6D4, 6D8, 6DC, 6E0, 6E4, 6E8, 6EC

#define eRPMC_Count_M0_eflash_addr 0x7A000       // 488th - 496th (0x7A000 ~ 0x7BFFF) 8KB (0x2000) - 7A0, 7A4, 7A8, 7AC, 7B0, 7B4, 7B8, 7BC
// 468th - 476th (0x75000 ~ 0x76FFF) 8KB (0x2000) - 750, 754, 758, 75C, 760, 764, 768, 76C
// 448th - 456th (0x70000 ~ 0x71FFF) 8KB (0x2000) - 700, 704, 708, 70C, 710, 714, 718, 71C
// 428th - 436th (0x6B000 ~ 0x6CFFF) 8KB (0x2000) - 6B0, 6B4, 6B8, 6BC, 6C0, 6C4, 6C8, 6CC

#define eRPMC_Count_H0_eflash_addr 0x79000 // 484th - 488th (0x79000 ~ 0x79FFF) 4KB (0x1000) - 790
// 464th - 468th (0x74000 ~ 0x74FFF) 4KB (0x1000) - 740
// 444Th - 448th (0x6F000 ~ 0x6FFFF) 4KB (0x1000) - 6F0
// 424th - 428th (0x6A000 ~ 0x6AFFF) 4KB (0x1000) - 6A0

#define eRPMC_Counter_Base_L(x, y) (eRPMC_Count_L0_eflash_addr - (0x5000 * x) + (0x0400 * y))
#define eRPMC_Counter_Base_M(x, y) (eRPMC_Count_M0_eflash_addr - (0x5000 * x) + (0x0400 * y))
#define eRPMC_Counter_Base_H(x) (eRPMC_Count_H0_eflash_addr - (0x5000 * x))

//*****************************************************************************
//#define eRPMC_Log_eflash_addr 0x78000 // 456th 4KB
#define eRPMC_Log_eflash_addr 0x69000 // 420th - 424th (0x69000 ~ 0x69FFF) 4KB (0x1000)
//Jay-20241225 change eRPMC_Log_eflash_addr from 0x78000 to 0x69000 ++>>

//*****************************************************************************
void eRPMC_init(void);
extern void check_erpmc_oob_commands(void);
extern void Process_eRPMC_OOB_Command(void);
extern void Process_eRPMC_OOB_Response(void);
extern void eRPMC_Error_Record(void);
extern void check_erpmc_oob_commands(void);
//*****************************************************************************
#endif
