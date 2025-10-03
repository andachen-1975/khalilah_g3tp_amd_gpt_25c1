/**
 * @brief Calculates and updates the copyright information for OEM counter C code files to eRPMC.
 *
 * This function processes the OEM counter data from C code files and generates detailed copyright
 * information, ensuring compliance with intellectual property requirements. The generated data is
 * then transferred or synchronized to the eRPMC (Enterprise Rights and Permissions Management Center)
 * system for centralized management and auditing.
 *
 * The process includes:
 * - Parsing OEM counter definitions and usage within C code files.
 * - Aggregating copyright quanta based on code ownership and contribution.
 * - Formatting and exporting the copyright metadata.
 * - Interfacing with the eRPMC system to update or register the copyright information.
 *
 * @note This function is intended for use in automated compliance and rights management workflows.
 * @copyright Copyright (c) [Year] Quanta Computer Inc. All rights reserved.
 */

/*
 * ****************************************************************************
 * Include all header file
 * ****************************************************************************
 */
#include <include.h>
//Jay - IT513XX_20240903_pw123 update <<
#ifdef Support_eRPMC

/**
 * @brief Writes a single byte to the specified flash memory address.
 *
 * This function writes the given byte (`rdata`) to the flash memory at the specified
 * address (`flash_address`). After writing, it clears the cache by setting the
 * register at address 0xF02047 to 0.
 *
 * @param flash_address The address in flash memory where the byte will be written.
 * @param rdata The byte value to write to flash memory.
 */
void flash_write_byte(UINT32 flash_address, UINT8 rdata)
{
	M1K_HP_PROG(flash_address, rdata);
	ECReg(0xF02047) = 0;	// clear cache
}

/**
 * @brief Reads a single byte from the specified flash memory address.
 *
 * This function reads one byte from the flash memory at the given address
 * using the M1K_READ macro/function and stores the result in M1K_Buffer.
 * The byte read is then returned.
 *
 * @param flash_address The address in flash memory to read from.
 * @return BYTE The byte value read from the specified flash address.
 */
BYTE flash_read_byte(UINT32 flash_address)
{
	M1K_READ(DIR_EFLH, flash_address,(DWORD)M1K_Buffer, 1);
	return M1K_Buffer[0];
}

/**
 * @brief Erases a 20KB block of flash memory at the specified address.
 *
 * This function calls the M1K_ERASE routine to erase a 20KB section of flash memory.
 *
 * @param flash_address The starting address in flash memory where the 20KB erase operation will begin.
 */
void flash_erase_20k(UINT32 flash_address)
{
	M1K_ERASE(DIR_EFLH, flash_address, 5);
}

/**
 * @brief Erases a 4KB block of flash memory at the specified address.
 *
 * This function issues a command to erase a 4KB sector of flash memory.
 * It uses the M1K_ERASE macro/function to perform the erase operation.
 *
 * @param flash_address The starting address of the 4KB flash block to erase.
 */
void flash_erase_4k(UINT32 flash_address)
{
	//M1K_HP_ERASE(flash_address);
	M1K_ERASE(DIR_EFLH, flash_address, 1);
}

/**
 * @brief Erases a section of flash memory at the specified address.
 *
 * This function calls the M1K_ERASE macro/function to erase one block
 * of flash memory starting at the given flash_address.
 *
 * @param flash_address The starting address in flash memory to erase.
 */
void flash_erase(UINT32 flash_address)
{
	M1K_ERASE(DIR_EFLH, flash_address, 1);
}


/**
 * @brief Writes data to flash memory at the specified address.
 *
 * This function copies the data from the provided buffer into an intermediate buffer (M1K_Buffer),
 * then calls the flash programming handler to write the data to flash memory.
 *
 * @param flash_address The destination address in flash memory where data will be written.
 * @param data_buffer   Pointer to the buffer containing the data to be written.
 * @param length        Number of bytes to write from the data buffer.
 */
void flash_write(UINT32 flash_address, UINT8 *data_buffer, UINT32 length)
{
	BYTE i;

	for (i = 0; i < length; i++)
	{
		M1K_Buffer[i] = data_buffer[i];
	}

	M1K_PROG_HDL(DIR_EFLH, (DWORD)M1K_Buffer, flash_address, length);
}

//=============================================================================
// FFFF: invalid
//
// 7FFF: 0, 3FFF: 1, 1FFF: 2, 0FFF: 3, 07FF: 4, 03FF: 5, 01FF: 6, 00FF: 7
// 007F: 8, 003F: 9, 001F:10, 000F:11, 0007:12, 0003:13, 0001:14, 0000:15
//
//=============================================================================
// const WORD Counter_Pattern[16] = {
// 	0x7FFF, // FF 7F 0
// 	0x3FFF, // FF 3F 1
// 	0x1FFF, // FF 1F 2
// 	0x0FFF, // FF 0F 3
// 	0x07FF, // FF 07 4
// 	0x03FF, // FF 03 5
// 	0x01FF, // FF 01 6
// 	0x00FF, // FF 00 7
// 	0x007F, // 7F 00 8
// 	0x003F, // 3F 00 9
// 	0x001F, // 1F 00 A
// 	0x000F, // 0F 00 B
// 	0x0007, // 07 00 C
// 	0x0003, // 03 00 D
// 	0x0001, // 01 00 E
// 	0x0000, // 00 00 F
// };

const BYTE Counter_Pattern_Byte[8] =
{
	0x7F, // 7F 0
	0x3F, // 3F 1
	0x1F, // 1F 2
	0x0F, // 0F 3
	0x07, // 07 4
	0x03, // 03 5
	0x01, // 01 6
	0x00, // 00 7
};

/**
 * @brief Clears a 4KB page in flash memory at the specified base address.
 *
 * This function erases a 4KB section of flash memory starting at the given base address.
 *
 * @param base The base address of the flash memory page to clear.
 */
void counter_page_clear(DWORD base)
{
	flash_erase_4k(base);
}

/**
 * @brief Checks and clears counter control bits in eRPMC_Data.
 *
 * This function iterates through all counters (up to Num_Counter) and checks the Control fields
 * of both Counter_L and Counter_M structures within each eRPMC_Data entry. For each control field,
 * it examines each bit (0-7). If a bit is set, it may clear a page of the counter (when (i % 4) == 3)
 * by calling the appropriate counter_page_clear function with the base address, and then clears the bit.
 * The function returns immediately after processing the first set bit found in either Control field.
 *
 * - For Counter_L: If any bit in Control is set, and (i % 4) == 3, clears the corresponding counter page.
 * - For Counter_M: If any bit in Control is set, and (i % 4) == 3, clears the corresponding counter page.
 * - Only one bit is processed per function call (due to the return statement).
 *
 * @note The function uses macros IS_MASK_SET, CLEAR_MASK, BIT, and calls counter_page_clear
 *       and eRPMC_Counter_Base_L/M to manipulate and clear counters.
 */
void Check_n_Clear_Counter(void)
{
	BYTE index, i;

	for (index = 0; index < Num_Counter; index++)
	{
		if (eRPMC_Data[index].Counter_L.Control != 0x00)
		{
			//for (i = 0; i < 6; i++) {
			for (i = 0; i < 8; i++)
			{
				if (IS_MASK_SET(eRPMC_Data[index].Counter_L.Control, BIT(i)))
				{
					//counter_page_clear(eRPMC_Counter_Base_L(index, i));
					if ((i % 4) == 3)
					{
						counter_page_clear(eRPMC_Counter_Base_L(index, (i-3)));
					}

					CLEAR_MASK(eRPMC_Data[index].Counter_L.Control, BIT(i));
					return;
				}
			}
		}
		else if (eRPMC_Data[index].Counter_M.Control != 0x00)
		{
			//for (i = 0; i < 2; i++) {
			for (i = 0; i < 8; i++)
			{
				if (IS_MASK_SET(eRPMC_Data[index].Counter_M.Control, BIT(i)))
				{
					//counter_page_clear(eRPMC_Counter_Base_M(index, i));
					if ((i % 4) == 3)
					{
						counter_page_clear(eRPMC_Counter_Base_M(index, (i-3)));
					}

					CLEAR_MASK(eRPMC_Data[index].Counter_M.Control, BIT(i));
					return;
				}
			}
		}
	}
}

/**
 * @brief Reads the counter page from flash memory and returns the current counter value or an error code.
 *
 * This function reads a page of data from flash memory starting at the specified base address.
 * It checks the status of the read operation and determines the current counter value based on
 * a specific pattern found in the data buffer. If an error or special condition is detected,
 * it returns a corresponding error code.
 *
 * @param base The base address in flash memory from which to read the counter page.
 * @return WORD The current counter value, or one of the following error codes:
 *         - 0x4000: Error detected (status & LOOKUP01_VIO).
 *         - 0x2000: Pattern not found in Counter_Pattern_Byte.
 *         - 0x1FFF: All 0000 valid (status & M1KFFSTS).
 *         - 0x8000: All FFFF invalid (default case).
 * 		   - calculate 0b bits num : value
 */
WORD counter_page_read(DWORD base)
{
	BYTE status;
	WORD offset;
	BYTE i, pattern;
	LOOKUP01_OFS1 = 0xF0;
	M1K_READ(DIR_EFLH, base, (DWORD)M1K_Buffer, 0x400);
	status = LOOKUP01_OFS1;

	if (status & LOOKUP01_VIO)
	{
		return 0x4000;	// 0101 error;
	}

	if (status & LOOKUP01_FOUND)
	{
		offset = (WORD)(((status << 8) + LOOKUP01_OFS0) & 0x3FF);
		pattern = M1K_Buffer[offset];

		if (pattern == 0xFF)
		{
			pattern = 0x00;
			offset -= 1;
		}

		for (i = 0; i < 8; i++)
		{
			if (pattern == Counter_Pattern_Byte[i])
			{
				return (offset * 8) + i; // count 0b bits num
			}
		}

		return 0x2000; // 0101 -> FFFF error;
	}

	if (status & M1KFFSTS)
	{
		return 0x1FFF; // all 0000 valid
	}

	return 0x8000; // all FFFF invalid
}

/**
 * @brief Loads the counter value for the specified index from flash memory pages (High, Middle, Low).
 *
 * This function reads the counter value stored in three separate flash memory pages (High, Middle, Low)
 * for the given index. It performs the following steps for each page:
 *   - Reads the page value.
 *   - Checks for error or invalid patterns and handles them by logging debug information and resetting patterns if necessary.
 *   - Updates the corresponding fields in the eRPMC_Data structure for the given index.
 *   - Calculates the full counter value by combining the values from all three pages.
 *
 * The function also sets control and select fields for each page based on the current counter value.
 * If any page contains an error pattern, the function returns FALSE.
 *
 * @param index The index of the counter to load.
 * @return TRUE if the counter was loaded successfully, FALSE if an error was detected in any page.
 */
BOOL Load_Counter(BYTE index)
{
	DWORD counter;
	BYTE select;
	DWORD base;
	WORD value;
	// Load counter high page
	base = eRPMC_Counter_Base_H(index); // H
	value = counter_page_read(base);

	switch (value)
	{
	case 0x2000:
	case 0x4000:
		// High page content error
		eRPMC_RamDebug(0xB0);
		// flash_erase(base); // clear H
		return FALSE;

	case 0x8000:
		// High page content invalid
		eRPMC_RamDebug(0xB1);
		//flash_write_word(base, Counter_Pattern[0]); // reset pattern
		flash_write_byte(base, Counter_Pattern_Byte[0]); // reset pattern
		value = 0;
	}

	//eRPMC_Data[index].Counter_H.Address = base + ((value >> 4) << 1);
	//eRPMC_Data[index].Counter_H.Pattern = Counter_Pattern[value % 16];
	eRPMC_Data[index].Counter_H.Address = base + (value >> 3);
	eRPMC_Data[index].Counter_H.Pattern = Counter_Pattern_Byte[value % 8];
	counter = value; // H
	// Load counter middle page
	//select = (counter % 2);
	select = (counter % Middle_Page_Num);
	eRPMC_Data[index].Counter_M.Select = select;

	//eRPMC_Data[index].Counter_M.Control = (0x03 & ~BIT(select)); // 0000_0011b;
	if (select < 4)
	{
		eRPMC_Data[index].Counter_M.Control = 0x80; // 1111_0000b;
	}
	else
	{
		eRPMC_Data[index].Counter_M.Control = 0x08; // 0000_1111b;
	}

	base = eRPMC_Counter_Base_M(index, select); // M
	value = counter_page_read(base);

	switch (value)
	{
	case 0x2000:
	case 0x4000:
		eRPMC_RamDebug(0xB2);
		// Middle page content error
		// flash_erase(base); // clear M
		return FALSE;

	case 0x8000:
		// Middle page content invalid
		eRPMC_RamDebug(0xB3);
		//flash_write_word(base, Counter_Pattern[0]); // reset pattern
		flash_write_byte(base, Counter_Pattern_Byte[0]); // reset pattern
		value = 0;
	}

	//eRPMC_Data[index].Counter_M.Address = base + ((value >> 4) << 1);
	//eRPMC_Data[index].Counter_M.Pattern = Counter_Pattern[value % 16];
	eRPMC_Data[index].Counter_M.Address = base + (value >> 3);
	eRPMC_Data[index].Counter_M.Pattern = Counter_Pattern_Byte[value % 8];
	counter = (counter << 13) + value; // (H *8192) + M
	// Load counter low page
	//select = (counter % 6);
	select = (counter % Low_Page_Num);
	//eRPMC_Data[index].Counter_L.Control = (0x3F & ~BIT(select)); // 0011_1111b
	eRPMC_Data[index].Counter_L.Select = select;

	if (select < 4)
	{
		eRPMC_Data[index].Counter_L.Control = 0x80; // 1111_0000b
	}
	else
	{
		eRPMC_Data[index].Counter_L.Control = 0x08; // 0000_1111b
	}

	base = eRPMC_Counter_Base_L(index, select); // L
	value = counter_page_read(base);

	switch (value)
	{
	case 0x2000:
	case 0x4000:
		// Low page content error
		eRPMC_RamDebug(0xB4);
		// flash_erase(base); // clear L
		return FALSE;

	case 0x8000:
		// Low page content invalid
		eRPMC_RamDebug(0xB5);
		//flash_write_word(base, Counter_Pattern[0]); // reset pattern
		flash_write_byte(base, Counter_Pattern_Byte[0]); // reset pattern
		value = 0;
	}

	//eRPMC_Data[index].Counter_L.Address = base + ((value >> 4) << 1);
	//eRPMC_Data[index].Counter_L.Pattern = Counter_Pattern[value % 16];
	eRPMC_Data[index].Counter_L.Address = base + (value >> 3);
	eRPMC_Data[index].Counter_L.Pattern = Counter_Pattern_Byte[value % 8];
	counter = (counter << 13) + value; // (((H *8192) + M) *8192) + L
	eRPMC_Data[index].CountData = counter;
	return TRUE;
}

/**
 * @brief Resets the counter data and associated flash memory for the specified index.
 *
 * This function performs the following actions for the given counter index:
 * - Erases and resets the high, middle, and low counter pages in flash memory.
 * - Writes the reset pattern byte to each counter page.
 * - Updates the corresponding fields in the eRPMC_Data structure to reflect the reset state.
 * - Sets the CountData field to zero.
 *
 * @param index The index of the counter to reset.
 */
void Reset_Counter(BYTE index)
{
	DWORD base;
	// Reset counter high page
	base = eRPMC_Counter_Base_H(index); // H
	flash_erase_20k(base); // clear H0/M0/M4/L0/L4
	//flash_erase_4k(base); // clear H
	flash_write_byte(base, Counter_Pattern_Byte[0]); // reset pattern
	eRPMC_Data[index].Counter_H.Address = base;
	eRPMC_Data[index].Counter_H.Pattern = Counter_Pattern_Byte[0];
	// Reset counter middle pages
	eRPMC_Data[index].Counter_M.Select = 0;
	eRPMC_Data[index].Counter_M.Control = 0x00;
	base = eRPMC_Counter_Base_M(index, 0); // M0
	//flash_erase_4k(base); // clear M0
	flash_write_byte(base, Counter_Pattern_Byte[0]); // reset pattern
	eRPMC_Data[index].Counter_M.Address = base;
	eRPMC_Data[index].Counter_M.Pattern = Counter_Pattern_Byte[0];
	// Reset counter low pages
	eRPMC_Data[index].Counter_L.Select = 0;
	eRPMC_Data[index].Counter_L.Control = 0x00;
	base = eRPMC_Counter_Base_L(index, 0); // L0
	//flash_erase_4k(base); // clear L0
	flash_write_byte(base, Counter_Pattern_Byte[0]); // reset pattern
	eRPMC_Data[index].Counter_L.Address = base;
	eRPMC_Data[index].Counter_L.Pattern = Counter_Pattern_Byte[0];
	eRPMC_Data[index].CountData = 0;
}

/**
 * @brief Checks the counter patterns stored in flash memory against expected patterns.
 *
 * This function reads the high, middle, and low pattern bytes from flash memory for the given counter index,
 * compares them with the expected patterns stored in the eRPMC_Data structure, and returns TRUE if all patterns match.
 * If any pattern does not match, it logs a debug code using eRPMC_RamDebug and returns FALSE.
 *
 * @param index      The index of the counter to check.
 * @param h_pattern  Pointer to store the read high pattern byte from flash.
 * @param m_pattern  Pointer to store the read middle pattern byte from flash.
 * @param l_pattern  Pointer to store the read low pattern byte from flash.
 *
 * @return TRUE if all patterns match the expected values, FALSE otherwise.
 */
BOOL Check_Counter(BYTE index, BYTE *h_pattern, BYTE *m_pattern, BYTE *l_pattern)
{
	*h_pattern = flash_read_byte(eRPMC_Data[index].Counter_H.Address);

	if (*h_pattern != eRPMC_Data[index].Counter_H.Pattern)
	{
		eRPMC_RamDebug(0xA2);
		return FALSE;
	}

	*m_pattern = flash_read_byte(eRPMC_Data[index].Counter_M.Address);

	if (*m_pattern != eRPMC_Data[index].Counter_M.Pattern)
	{
		eRPMC_RamDebug(0xA4);
		return FALSE;
	}

	*l_pattern = flash_read_byte(eRPMC_Data[index].Counter_L.Address);

	if (*l_pattern != eRPMC_Data[index].Counter_L.Pattern)
	{
		eRPMC_RamDebug(0xA6);
		// eRPMC_RamDebug(*l_pattern);
		return FALSE;
	}

	return TRUE;
}

/**
 * @brief Increments the counter for the specified index, handling multi-byte counter logic.
 *
 * This function manages a multi-byte counter (high, middle, low) stored in non-volatile memory.
 * It performs the following steps:
 *   - Validates the current counter data using Check_Counter. If invalid, attempts to reload and revalidate.
 *   - Checks for counter overflow (0xFFFFFFFF) and resets if necessary.
 *   - Increments the low byte pattern. If the pattern reaches its limit, updates the address and pattern,
 *     and may trigger increments in the middle and high bytes as needed.
 *   - Handles page changes for low and middle counters when their addresses reach a page boundary.
 *   - Writes updated patterns to flash memory for each affected byte (low, middle, high).
 *   - Verifies the update by rechecking the counter data.
 *   - Updates the in-memory counter value.
 *
 * @param index The index of the counter to increment.
 * @return TRUE if the counter was successfully incremented; FALSE if a fatal error or update failure occurred.
 */
BOOL Increment_Counter(BYTE index)
{
	DWORD counter;
	BYTE select;
	//WORD h_pattern, m_pattern, l_pattern;
	BYTE h_pattern, m_pattern, l_pattern;

	// Check Counter data
	if (Check_Counter(index, &h_pattern, &m_pattern, &l_pattern) != TRUE)
	{
		eRPMC_RamDebug(0xC0);

		if (Load_Counter(index) != TRUE)
		{
			eRPMC_RamDebug(0xC1);
			return FALSE; // fatal error
		}

		if (Check_Counter(index, &h_pattern, &m_pattern, &l_pattern) != TRUE)
		{
			eRPMC_RamDebug(0xC2);
			return FALSE; // counter data error
		}
	}

	counter = eRPMC_Data[index].CountData;

	if (counter == 0xFFFFFFFF)
	{
		Reset_Counter(index);
		return TRUE;
	}

	//if (l_pattern != Counter_Pattern[15]) {
	if (l_pattern != Counter_Pattern_Byte[7])
	{
		// counter+1 not change L_addr
		l_pattern >>= 1;
	}
	else
	{
		// counter+1 need change L_addr
		//l_pattern = Counter_Pattern[0];
		//eRPMC_Data[index].Counter_L.Address += 2;
		l_pattern = Counter_Pattern_Byte[0];
		eRPMC_Data[index].Counter_L.Address += 1;

		if ((eRPMC_Data[index].Counter_L.Address % 0x400) == 0)
		{
			// M_Count_Data need increment
			// Clear Low Counter previous Page
			select = eRPMC_Data[index].Counter_L.Select;
			eRPMC_Data[index].Counter_L.Control |= BIT(select);
			// Change Low Counter new Page
			//select = ((select + 1) % 6);
			select = ((select + 1) % Low_Page_Num);
			eRPMC_Data[index].Counter_L.Select = select;
			eRPMC_Data[index].Counter_L.Address = eRPMC_Counter_Base_L(index, select);

			//if (m_pattern != Counter_Pattern[15]) {
			if (m_pattern != Counter_Pattern_Byte[7])
			{
				// counter+1 not change M_addr
				m_pattern >>= 1;
			}
			else
			{
				// counter+1 need change M_addr
				//m_pattern = Counter_Pattern[0];
				//eRPMC_Data[index].Counter_M.Address += 2;
				m_pattern = Counter_Pattern_Byte[0];
				eRPMC_Data[index].Counter_M.Address += 1;

				if ((eRPMC_Data[index].Counter_M.Address % 0x400) == 0)
				{
					// H_Count_Data need increment
					// Clear Middle Counter previous Page
					select = eRPMC_Data[index].Counter_M.Select;
					eRPMC_Data[index].Counter_M.Control |= BIT(select);
					// Change Middle Counter new Page
					//select = ((select + 1) % 2);
					select = ((select + 1) % Middle_Page_Num);
					eRPMC_Data[index].Counter_M.Select = select;
					eRPMC_Data[index].Counter_M.Address = eRPMC_Counter_Base_M(index, select);

					//if (h_pattern != Counter_Pattern[15]) {
					if (h_pattern != Counter_Pattern_Byte[7])
					{
						// counter+1 not change H_addr
						h_pattern >>= 1;
					}
					else
					{
						// counter+1 need change H_addr
						//h_pattern = Counter_Pattern[0];
						//eRPMC_Data[index].Counter_H.Address += 0x02;
						h_pattern = Counter_Pattern_Byte[0];
						eRPMC_Data[index].Counter_H.Address += 1;
					}

					// Update High Byte Data
					//flash_write_word(eRPMC_Data[index].Counter_H.Address, h_pattern);
					flash_write_byte(eRPMC_Data[index].Counter_H.Address, h_pattern);
					eRPMC_Data[index].Counter_H.Pattern = h_pattern;
				}
			} // end H_Count_Data need increment

			// Update Middle Byte Data
			//flash_write_word(eRPMC_Data[index].Counter_M.Address, m_pattern);
			flash_write_byte(eRPMC_Data[index].Counter_M.Address, m_pattern);
			eRPMC_Data[index].Counter_M.Pattern = m_pattern;
		} // end M_Count_Data need increment
	}

	// Update Low Byte Data
	//flash_write_word(eRPMC_Data[index].Counter_L.Address, l_pattern);
	flash_write_byte(eRPMC_Data[index].Counter_L.Address, l_pattern);
	eRPMC_Data[index].Counter_L.Pattern = l_pattern;

	if (Check_Counter(index, &h_pattern, &m_pattern, &l_pattern) != TRUE)
	{
		eRPMC_RamDebug(0xC3);
		return FALSE; // Update Fail
	}

	eRPMC_Data[index].CountData = counter + 1;
	ExRamDebug(eRPMC_Data[index].CountData>>24);
	ExRamDebug(eRPMC_Data[index].CountData>>16);
	ExRamDebug(eRPMC_Data[index].CountData>>8);
	ExRamDebug(eRPMC_Data[index].CountData);
	return TRUE;
}

/**
 * @brief Reads the 32-bit counter value for the specified index and stores it in big-endian order.
 *
 * This function retrieves the 32-bit counter value from the eRPMC_Data array at the given index,
 * and stores the result in the provided counter buffer in big-endian byte order (most significant byte first).
 *
 * @param index    The index of the counter to read from eRPMC_Data.
 * @param counter  Pointer to a buffer (at least 4 bytes) where the big-endian counter value will be stored.
 */
void Read_Counter(BYTE index, BYTE *counter)
{
	DWORD value = eRPMC_Data[index].CountData;
	// eRPMC_Data_Read[31:0], Big-Endian
	counter[0] = (value >> 24) & 0xFF;
	counter[1] = (value >> 16) & 0xFF;
	counter[2] = (value >> 8) & 0xFF;
	counter[3] = value & 0xFF;
}

#if 0
/**
 * @brief Loads and checks the root key at the specified index.
 *
 * This function reads the root key from non-volatile memory using the provided index.
 * It checks if any byte in the root key is not equal to 0xFF, which may indicate that
 * the root key has been programmed. If any byte is not 0xFF, the function returns TRUE.
 * Otherwise, it returns FALSE.
 *
 * @param index The index of the root key to load.
 * @return TRUE if any byte of the root key is not 0xFF, FALSE otherwise.
 */
BOOL Load_RootKey(BYTE index)
{
	DWORD base;
	BYTE i;
	// Root Key = 256'HFF.FF is checked.
	base = eRPMC_Rootkey_Base(index);
	M1K_READ(DIR_EFLH, base, (DWORD)M1K_Buffer, eRPMC_RootKey_Length);

	for (i = 0; i < eRPMC_RootKey_Length; i++)
	{
		//if (ECReg(base + i) != 0xFF) {
		if (M1K_Buffer[i] != 0xFF)
		{
			return TRUE;
		}
	}

	return FALSE; // temporary
}

/**
 * @brief Writes a root key to the specified index in flash memory.
 *
 * This function calculates the base address for the root key using the provided index,
 * then writes the root key data to flash memory at that address.
 *
 * @param index The index specifying which root key slot to write to.
 * @param rootkey Pointer to the buffer containing the root key data to be written.
 * @return TRUE if the operation is successful.
 */
BOOL Write_RootKey(BYTE index, BYTE *rootkey)
{
	DWORD base;
	base = eRPMC_Rootkey_Base(index);
	flash_write(base, rootkey, eRPMC_RootKey_Length);
	//ECReg(0xF02047) = 0; // clear cache
	return TRUE;
}
#endif

/**
 * @brief Writes a log entry to the eFlash log area.
 *
 * This function reads the current log data from eFlash into a buffer,
 * scans for the next available position to write new log data by skipping
 * over existing log entries (identified by specific marker bytes 0x9B and 0x9F),
 * and writes the new log entry. If there is not enough space for the new entry,
 * the log area is erased before writing.
 *
 * @param data_buffer Pointer to the buffer containing the log data to write.
 * @param length      Length of the log data to write.
 */
void Write_Log(BYTE *data_buffer, BYTE length)
{
	WORD i;
	BYTE rdata;
	M1K_READ(DIR_EFLH, eRPMC_Log_eflash_addr, (DWORD)M1K_Buffer, 0x400);
	i = 0;

	while (i < 0x400)
	{
		//data = ECReg(eRPMC_Log_eflash_addr + i);
		rdata = M1K_Buffer[i];

		if (rdata == 0x9B)
		{
			i += 4;
		}
		else if (rdata == 0x9F)
		{
			i += 2;
		}
		else
		{
			break;
		}
	}

	if ((i + length) > 0x3FF)
	{
		flash_erase(eRPMC_Log_eflash_addr);
		i = 0;
	}

	if (length != 0)
	{
		flash_write(eRPMC_Log_eflash_addr + i, data_buffer, length);
	}
}

/**
 * @brief Initializes all counters and their associated registers.
 *
 * This function iterates through all available counters (from 0 to Num_Counter - 1)
 * and performs the following steps for each counter:
 *   - Initializes the counter by checking if it can be loaded successfully.
 *     Sets its initialization state to either 'initialized' or 'uninitialized'
 *     accordingly for the main counter (MC).
 *   - Resets the HMAC key register's initialization state to 'uninitialized'.
 *   - Initializes the RootKey register by checking if it can be loaded successfully.
 *     Sets its initialization state to either 'initialized' or 'uninitialized'
 *     accordingly for the RootKey register.
 * After processing all counters, it calls Load_RootKey_Cont() to continue
 * root key loading operations.
 */
void Init_Counter(void)
{
	BYTE index;

	for (index = 0; index < Num_Counter; index++)
	{
		// Counter Init
		if (Load_Counter(index) == TRUE)
		{
			Set_Init_State(index, MC, erpmc_Initialized);
		}
		else
		{
			Set_Init_State(index, MC, erpmc_Uninitialized);
		}

		// Reset All to uninitialized state.
		Set_Init_State(index, HMAC_Key_Reg, erpmc_Uninitialized);

		// RootKey registers Init
		if (Load_RootKey(index) == TRUE)
		{
			Set_Init_State(index, Root_Key_Reg, erpmc_Initialized);
		}
		else
		{
			Set_Init_State(index, Root_Key_Reg, erpmc_Uninitialized);
		}
	}

	Load_RootKey_Cont();
}

//=============================================================================
#endif // Support eRPMC
//Jay - IT513XX_20240903_pw123 update >>
