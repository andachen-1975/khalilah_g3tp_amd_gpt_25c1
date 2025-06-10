/*
 * Copyright (c) Quanta Computer Inc. All rights reserved.
 *
 * @file com_hmac.h
 * @brief OEM HMAC function definitions and register mappings for eRPMC (Embedded Root of Platform Measurement Controller).
 *
 * This header file provides macro definitions for memory buffers, control and status registers,
 * and function prototypes related to HMAC and key management operations using the eRPMC hardware module.
 * The macros map to specific hardware addresses and control bits for managing eFuse, HMAC, AES, and root key operations.
 * 
 * Functions declared in this file allow for writing and loading root keys, updating HMAC keys, and performing HMAC operations
 * with selectable key sources and cryptographic modes. These are intended for secure key management and message authentication
 * in OEM firmware environments.
 *
 * Usage of this file and its contents is restricted to authorized Quanta OEM firmware projects.
 */
#ifndef CEM_HMAC_H
#define CEM_HMAC_H

//=============================================================================
#define erpmc_input_buffer SD_Ptr_uchar_8(EC_RAMBase + 0x7F00) // 1024-bit
#define erpmc_output_buffer SD_Ptr_uchar_8(EC_RAMBase + 0x7F80) // 512-bit

//=============================================================================
#define RPMCC0R ECReg(EC_Register_Base_Address + 0x3BE0) // eRPMC Control 0 Register
#define erpmc_load_efuse_req 0x01 // eRPMC load eFuse request
#define erpmc_load_hkey_req 0x02 // eRPMC load HMAC key request
#define erpmc_load_rkey_req 0x08 // eRPMC load root key request

#define RPMCC1R ECReg(EC_Register_Base_Address + 0x3BE1) // eRPMC Control 1 Register
#define erpmc_aes_req 0x01 // eRPMC AES request
#define erpmc_aes_encrypto_req 0x02 // eRPMC AES encrypting request
#define erpmc_aes_decrypto_req 0x04 // eRPMC AES decrypting request

#define RPMCC2R ECReg(EC_Register_Base_Address + 0x3BE2) // eRPMC Control 2 Register
#define erpmc_hmac_use_rkey 0x01 // eRPMC HMAC use root key
#define erpmc_hmac_use_tkey 0x02 // eRPMC HMAC use temporart key
#define erpmc_hmac_use_hkey 0x04 // eRPMC HMAC use HMAC key

#define RPMCC3R ECReg(EC_Register_Base_Address + 0x3BE3) // eRPMC Control 3 Register
#define erpmc_enable BIT7 // eRPMC Enable
#define erpmc_sha384_enable BIT6 // eRPMC SHA-384
#define erpmc_hmac_rkey_select 0x0F // eRPMC key Setection

#define RPMCSR ECReg(EC_Register_Base_Address + 0x3BE4) // eRPMC Status Register
#define erpmc_done_status BIT1 // eRPMC done

//=============================================================================
BOOL Write_RootKey(BYTE index, BYTE *rootkey);
BOOL Load_RootKey(BYTE index);
void Load_RootKey_Cont(void);
BOOL Update_HMACkey(BYTE index);
BOOL HMAC(BYTE mode, BYTE index, BYTE *Message, BYTE Message_Len, BYTE *Signature, BYTE Sig_Len);

//=============================================================================
#endif
