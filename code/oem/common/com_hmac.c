/**
 * @copyright Copyright (c) Quanta Computer Inc.
 * @brief      OEM HMAC function for eRPMC in C files.
 *
 * This function implements the OEM-specific HMAC (Hash-based Message Authentication Code)
 * algorithm as required by the eRPMC (Embedded Remote Platform Management Controller) specification.
 * It is designed to ensure data integrity and authenticity by generating a cryptographic hash
 * using a secret key. The implementation follows Quanta's proprietary requirements for secure
 * communication between system components.
 *
 * @note This function is intended for use within Quanta OEM firmware and should not be
 * redistributed or used outside of authorized projects.
 */

/*
 * ****************************************************************************
 * Include all header file
 * ****************************************************************************
 */
#include <include.h>
#include <string.h>

#ifdef Support_eRPMC
//=============================================================================
void erpmc_check_done_status(void)
{
	// polling
	while (!(RPMCSR & erpmc_done_status))
		;

	// write 1 clear status
	RPMCSR = erpmc_done_status;
}

//=============================================================================
void erpmc_load_efuse(void)
{
	// write 1 load efuse
	RPMCC0R = erpmc_load_efuse_req;
	erpmc_check_done_status();
}

//=============================================================================
void erpmc_load_hmackey(BYTE index)
{
	// Select HMAC key #
	RPMCC3R = (index & erpmc_hmac_rkey_select);
	// write 1 start load (temp key -> hmac key)
	RPMCC0R = erpmc_load_hkey_req;
	erpmc_check_done_status();
}

//=============================================================================
void erpmc_load_rootkey(BYTE index)
{
	// Select root key #
	RPMCC3R = (index & erpmc_hmac_rkey_select);
	// write 1 start load root key
	RPMCC0R = erpmc_load_rkey_req;
	erpmc_check_done_status();
}

//=============================================================================
void erpmc_aes_decrypt(void)
{
	// write 1 start AES-256 decrypt.
	RPMCC1R = erpmc_aes_decrypto_req;
	erpmc_check_done_status();
}

//=============================================================================
void erpmc_aes_encrypt(void)
{
	// write 1 start AES-256 encrypt.
	RPMCC1R = erpmc_aes_encrypto_req;
	erpmc_check_done_status();
}

//=============================================================================
void erpmc_aes_inverse(void)
{
	// write 1 start AES-256 key inverse
	RPMCC1R = erpmc_aes_req;
	erpmc_check_done_status();
}

//=============================================================================
void erpmc_hmac(BYTE index, BYTE key_sel, BYTE *Message, BYTE Message_Len)
{
	DWORD size = 512 + (Message_Len * 8); // (i_key_pad | message)
	// Select RootKey / HMACkey #
	RPMCC3R = (index & erpmc_hmac_rkey_select);
	// 1. Fill the Message into eRPMC input buffer
	// init append_meg buffer to 0
	memset(erpmc_input_buffer, 0x00, 64);
	// copy last block data to append_meg buffer
	memcpy(erpmc_input_buffer, Message, Message_Len);
	// set 0x80 to indicate the last data byte
	erpmc_input_buffer[Message_Len] = 0x80;
	// indicate input data size (unit bits)
	erpmc_input_buffer[60] = (size >> 24) & 0xFF;
	erpmc_input_buffer[61] = (size >> 16) & 0xFF;
	erpmc_input_buffer[62] = (size >> 8) & 0xFF;
	erpmc_input_buffer[63] = size & 0xFF;
	// 2. Execute HMAC
	RPMCC2R = key_sel; // rkey / tkey / hkey
	erpmc_check_done_status();
}

//=============================================================================
//=============================================================================
BOOL Write_RootKey(BYTE index, BYTE *rootkey)
{
	DWORD base;
	// A1. Fill the root key into eRPMC input buffer
	memcpy(erpmc_input_buffer, rootkey, eRPMC_RootKey_Length);
	// A2. load efuse data to eRPMC key buffer
	erpmc_load_efuse();
	// A3. Root key encrypt
	erpmc_aes_encrypt();
	// Get the encrypted root key from eRPMC output buffer
	base = eRPMC_Rootkey_Base(index);
	flash_write(base, erpmc_output_buffer, eRPMC_RootKey_Length);
	return TRUE;
}

//=============================================================================
//=============================================================================
BOOL Load_RootKey(BYTE index)
{
	DWORD base;
	BYTE i;
	BOOL result = FALSE; // temporary
	// Root Key = 256'HFF.FF is checked.
	base = eRPMC_Rootkey_Base(index);
	M1K_READ(DIR_EFLH, base, (DWORD)M1K_Buffer, eRPMC_RootKey_Length);

	for (i = 0; i < eRPMC_RootKey_Length; i++)
	{
		if (M1K_Buffer[i] != 0xFF)
		{
			result = TRUE;
			break;
		}
	}

	// encrypt 256'HFF.FF temporary key
	if (i == eRPMC_RootKey_Length)
	{
		// A1. Fill the temporary key into eRPMC input buffer
		memset(erpmc_input_buffer, 0xFF, eRPMC_RootKey_Length);
		// A2. load efuse data to eRPMC key buffer
		erpmc_load_efuse();
		// A3. Root key encrypt
		erpmc_aes_encrypt();
		// Get the encrypted root key from eRPMC output buffer
		base = (DWORD)erpmc_output_buffer;
	}

	// B1. Fill the encrypted root key into eRPMC input buffer
	memcpy(erpmc_input_buffer, (BYTE *)base, eRPMC_RootKey_Length);
	// B2. load efuse data to eRPMC key buffer
	// erpmc_load_efuse();
	// B3. Store the encrypted root key in Rootkey_Register[]
	erpmc_load_rootkey(index);
	// B*. Inverse efuse data
	// erpmc_aes_inverse();
	// B4. Decrypt the encrypted root key
	// erpmc_aes_decrypt();
	return result;
}

//=============================================================================
void Load_RootKey_Cont(void)
{
	// B2. load efuse data to eRPMC key buffer
	erpmc_load_efuse();
	// B*. Inverse efuse data
	erpmc_aes_inverse();
	// B4. Decrypt the encrypted root key
	erpmc_aes_decrypt();
}

//=============================================================================
//=============================================================================
BOOL Update_HMACkey(BYTE index)
{
	// C1. Fill the operation 1 message into eRPMC input buffer
	// C2. Execute HMAC with root key to get temp key
	erpmc_hmac(index, erpmc_hmac_use_rkey, (BYTE*)(eRPMC_In_Message + 4), 4);
	// C3. Fill the operation 2 message into eRPMC input buffer
	// C4. Execute HMAC with temp key to get signature
	erpmc_hmac(index, erpmc_hmac_use_tkey, (BYTE*)(eRPMC_In_Message + 0), 8);

	// C5. Get signature from eRPMC output buffer
	// C6. Compare signature values
	if (memcmp(erpmc_output_buffer, (BYTE*)(eRPMC_In_Message + 8), eRPMC_Signature_Length) != 0)
	{
		return FALSE;
	}

	// Store the temp key in HMACKey_Register[]
	erpmc_load_hmackey(index);
	return TRUE;
}

//=============================================================================
//=============================================================================
BOOL HMAC(BYTE mode, BYTE index, BYTE *Message, BYTE Message_Len, BYTE *Signature, BYTE Sig_Len)
{
	// C7. Fill message into eRPMC input buffer
	// C8. Execute HMAC with hmac key to get signature
	erpmc_hmac(index, erpmc_hmac_use_hkey, Message, Message_Len);

	// C9. Get signature from eRPMC output buffer
	// C10. Compare signature values
	switch (mode)
	{
	case SHA_CMP:
		if (memcmp(Signature, erpmc_output_buffer, Sig_Len) != 0)
		{
			return FALSE;
		}

		break;

	case SHA_CPY:
		memcpy(Signature, erpmc_output_buffer, Sig_Len);
		break;
	}

	return TRUE;
}

//=============================================================================
#endif	// Support_eRPMC
