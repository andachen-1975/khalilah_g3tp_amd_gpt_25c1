/*
 * ****************************************************************************
 * com_counter.c
 * ****************************************************************************
 */

/*
 * ****************************************************************************
 * Include all header file
 * ****************************************************************************
 */
#include <include.h>
//Jay - IT513XX_20240903_pw123 update <<
#ifdef Support_eRPMC

void flash_write_byte(UINT32 flash_address, UINT8 rdata)
{
	M1K_HP_PROG(flash_address, rdata);
	ECReg(0xF02047) = 0;	// clear cache
}

BYTE flash_read_byte(UINT32 flash_address)
{
	M1K_READ(DIR_EFLH, flash_address,(DWORD)M1K_Buffer, 1);
	return M1K_Buffer[0];
}

void flash_erase_20k(UINT32 flash_address)
{
	M1K_ERASE(DIR_EFLH, flash_address, 5);
}

void flash_erase_4k(UINT32 flash_address)
{
	//M1K_HP_ERASE(flash_address);
	M1K_ERASE(DIR_EFLH, flash_address, 1);
}

void flash_erase(UINT32 flash_address)
{
	M1K_ERASE(DIR_EFLH, flash_address, 1);
}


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

//=============================================================================
void counter_page_clear(DWORD base)
{
	flash_erase_4k(base);
}

//=============================================================================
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

//=============================================================================
// Invalid:
//  all FFFF     = 0x8000
//
// Error:
//  0101         = 0x4000
//  0101 -> FFFF = 0x2000
//
// Valid:
//  all 0000     = 0x1FFF (8191)
//  value        = calculate 0b bits num
//
//=============================================================================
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

//=============================================================================
// Load Counter data from eflash
//=============================================================================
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

//=============================================================================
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

//=============================================================================
//BOOL Check_Counter(BYTE index, WORD *h_pattern, WORD *m_pattern, WORD *l_pattern)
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

//=============================================================================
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
	return TRUE;
}

//=============================================================================
void Read_Counter(BYTE index, BYTE *counter)
{
	DWORD value = eRPMC_Data[index].CountData;
	// eRPMC_Data_Read[31:0], Big-Endian
	counter[0] = (value >> 24) & 0xFF;
	counter[1] = (value >> 16) & 0xFF;
	counter[2] = (value >> 8) & 0xFF;
	counter[3] = value & 0xFF;
}

//=============================================================================
#if 0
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

//=============================================================================
BOOL Write_RootKey(BYTE index, BYTE *rootkey)
{
	DWORD base;
	base = eRPMC_Rootkey_Base(index);
	flash_write(base, rootkey, eRPMC_RootKey_Length);
	//ECReg(0xF02047) = 0; // clear cache
	return TRUE;
}
#endif

//=============================================================================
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

//=============================================================================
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
