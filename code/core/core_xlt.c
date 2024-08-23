/*
 * ****************************************************************************
 * core_xlt.c
 * ****************************************************************************
 */

/*
 * ****************************************************************************
 * Include all header file
 * ****************************************************************************
 */
#include "..\include.h"

/*
 * ****************************************************************************
 * FUNCTION: Send_Scan2
 *
 * Input: key   = Row/Column number
 *                key.field.output = 0 - 15
 *                key.field.input  = 0 - 7
 *
 *        event = Contact event (MAKE_EVENT, BREAK_EVENT, or REPEAT_EVENT)
 *
 *        Scanner_State byte
 *
 *        Ext_Cb3_OVL_STATE
 *
 * On return, Scanner_State byte and Ext_Cb3_OVL_STATE are updated.
 *
 * Combination flag for each row/column
 *     0 = Software key number 2 in Row/Column Table
 *     1 = index for control_ptr_table in Row/Column Table
 *
 * Software Key Number 2
 *     01-7F = Same as Scan Code, Set 2
 *     80-FF = E0-prefix, cursor, printscreen, pause/break, special key
 * ****************************************************************************
 */
void Send_Scan2(uKEY key, BYTE event)
{
	if (IS_MASK_SET(UtilityFlag, KBDebug))
	{
		if (KeyScanACK == KU_ACK_Start)
		{
			if (event == MAKE_EVENT)
			{
				KeyScanKSI = key.field.input;
				KeyScanKSO = key.field.output;
				/* Firmware scan keyboard */
#ifndef KB_HW_KeyScan
				KeyScanACK = KU_ACK_Keyboard;
				/* Hardware scan keyboard */
#else

				if (KB_HW_ExtendKeyIndex == 0x00)
				{
					/* KSO0 ~ KSO15 */
					KeyScanACK = KU_ACK_Keyboard;
				}
				else
				{
					/* KSO16, KSO17 */
					KeyScanACK = KU_ACK_FullKeyboard;
				}

				/* KB_HW_KeyScan */
#endif
			}
		}
	}
	else
	{
		/* Firmware scan keyboard */
#ifndef KB_HW_KeyScan
		ITempB04 = (key.field.input << 4) | key.field.output;
		ITempB03 = *(Scanner_Table_Pntr + ITempB04);
		/* Hardware scan keyboard */
#else

		/* KSO0 ~ KSO15 */
		if (KB_HW_ExtendKeyIndex == 0x00)
		{
			ITempB04 = (key.field.input << 4) | key.field.output;
			ITempB03 = *(Scanner_Table_Pntr + ITempB04);
		}
		/* KSO16, KSO17 */
		else
		{
			ITempB04 = (key.field.input * 3) + key.field.output;
			ITempB03 = *(Extendkey_Table_Pntr + ITempB04);
		}

		/* KB_HW_KeyScan */
#endif
		/* Move to keyboard scanner service */
		//Hook_keyboard(key.field.input, key.field.output);

		// MSC wake workaround //
		//OEM_IN_KERNAL
		if (u8HOST_CS_FLAG)
		{
			Send_Key(0x1A, MAKE_EVENT);
		}
		else
		{
			Send_Key(ITempB03, event);
		}

		//OEM_IN_KERNAL
	}
}

/**
 * ****************************************************************************
 * The function for clearing Fn key bundled flag.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void ClearFnKeyBundledFlag(void)
{
	BYTE index;

	for (index = 0x00; index < 16; index++)
	{
		FnKeyBundledFlag[index] = 0x00;
	}
}

/**
 * ****************************************************************************
 * The function for checking Fn key bundled flag.
 *
 * @return
 * 0, no fn key status
 * 1, with fn key status
 *
 * @parameter
 * p_table_entry, the value of Rc_ROM_Tables.
 * p_event, MAKE_EVENT or BREAK_EVENT or REPEAT_EVENT
 *
 * ****************************************************************************
 */
BYTE CheckFnKeyBundledFlag(BYTE p_table_entry, BYTE p_event)
{
	BYTE l_Fn_bundled;
	BYTE l_buffer_index;
	BYTE l_buffer_mask;
	/* pre-set no bundled fn key */
	l_Fn_bundled = 0x00;

	if (p_table_entry >= SSKEY2_SPE_CODE)
	{
		l_buffer_index = ((p_table_entry-0x90)/8);  // index of buffer "FnKeyBundledFlag"
		l_buffer_mask = ((p_table_entry-0x90)%8);   // mask of buffer "FnKeyBundledFlag"

		if (p_event==BREAK_EVENT)                   // Key break
		{
			if (IS_MASK_CLEAR(FnKeyBundledFlag[l_buffer_index], BIT(l_buffer_mask))) //with fn key but no bundled fn key flag.
			{
				l_Fn_bundled = 0x00;            // with fn key but on bundled fn key flag.
			}
			else
			{
				l_Fn_bundled = 0x01;            // with fn key and bundled fn key flag.
			}

			CLEAR_MASK(FnKeyBundledFlag[l_buffer_index], BIT(l_buffer_mask));
		}
		else                                        // Key make or repeat
		{
			if ((temp_scanner_state.field.tFN)
#ifdef HP_ACTION_KEY	//OEM_IN_KERNAL
					||((scan_action_key_status&(hotkey_disable|combinekey_check))==combinekey_check)
#endif
#if (KB_FnStickKey)
					||FnStickKey
#endif
					||((p_table_entry == Right_Shift_key)&&FnRShiftFlg)
			   )
			{
				if (p_event==MAKE_EVENT)            // Key make
				{
					SET_MASK(FnKeyBundledFlag[l_buffer_index], BIT(l_buffer_mask));
				}
				else                                // Key repeat
				{
				}
			}
			else                                    // No Fn key
			{
			}

			if (IS_MASK_SET(FnKeyBundledFlag[l_buffer_index], BIT(l_buffer_mask)))
			{
				l_Fn_bundled = 0x01;                // with fn key or bundled fn key flag.
			}
		}
	}

	return (l_Fn_bundled);
}

void set_comb_index_flg(BYTE table_entry, BYTE offset)
{
	UINT8 i = 0;

	if (offset==0)
	{
		return;
	}

	for (i = 0 ; i < SSKEY_A2_COMBIND_BUF_SIZE ; i++)
	{
		//if(CombKey_table_entry[i]==table_entry)
		//{
		//
		//}
		if (CombKey_table_entry[i] == 0x00)
		{
			CombKey_table_entry[i] = table_entry;
			CombKey_offset[i] = offset;
		}
	}
}
BYTE get_comb_index_flg(BYTE table_entry)
{
	UINT8 i = 0;

	for (i = 0 ; i < SSKEY_A2_COMBIND_BUF_SIZE ; i++)
	{
		if (CombKey_table_entry[i] == table_entry)
		{
			return CombKey_offset[i];
		}
	}

	return 0;
}


void clr_comb_index_flg(BYTE table_entry, BYTE clrall)
{
	UINT8 i = 0;

	if (clrall)
	{
		for (i = 0 ; i < SSKEY_A2_COMBIND_BUF_SIZE ; i++)
		{
			CombKey_table_entry[i] = 0;
			CombKey_offset[i] = 0;
		}

		return;
	}

	for (i = 0 ; i < SSKEY_A2_COMBIND_BUF_SIZE ; i++)
	{
		if (table_entry==CombKey_table_entry[i])
		{
			CombKey_table_entry[i] = 0;
			CombKey_offset[i] = 0;
		}
	}
}

/**
 * ****************************************************************************
 * Send_Key
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Send_Key(BYTE table_entry, BYTE event)
{
	BYTE temp;
	const CBYTE *pntr;
	BYTE temp_table_entry;
	OEM_Hook_Send_Key(table_entry, event);

	if (OEM_Hook_Skip_Send_Key(table_entry,event))
	{
		return;
	}

	temp_table_entry = table_entry;
	Buffer_Mark();									// Mark Buffer in case of overrun.
	temp_scanner_state.byte = Scanner_State;

	if (table_entry >= SSKEY2_OVL_CODE)				// Fn key + any key.
	{
		temp = (table_entry - SSKEY2_OVL_CODE);
		temp = temp << 1;// Multiply 2 because each entry takes 2 bytes

		//OEM_IN_KERNAL
		if (sskey2_overlay_table[temp] != sskey2_overlay_table[temp+1])
			//OEM_IN_KERNAL
		{
			if (CheckFnKeyBundledFlag(temp_table_entry, event)==0x01)
			{
				temp++; // Increment index to get the odd byte of table entry
			}
		}

		table_entry = sskey2_overlay_table[temp];
	}
	else if (table_entry >= SSKEY2_SPE_CODE)		// Combination Key
	{
		temp = (table_entry - SSKEY2_SPE_CODE); 	// Get index into table.
		table_entry = sskey2_A2_table[temp].comb;	// table_entry contains the combination table entry.
		pntr = sskey2_A2_table[temp].pntr;			// pntr points to the first key byte.
		//pntr += calc_index_comb(table_entry);		// Check combination.  Point to the correct byte.
		pntr += calc_index_comb(table_entry,temp_table_entry,event);
		table_entry = *pntr;    				// Get a sskey2.
	}

	/* Generate scan code, set 2. */
	sskey3_proc(table_entry, event);
	/* Update scanner state. */
	Scanner_State = temp_scanner_state.byte;
#if KB_FnStickKey

	if (FnStickKey)
	{
		if (event == BREAK_EVENT)
		{
			/* Fn key */
			//if ((temp_table_entry==0x8E)||(temp_table_entry==0x90)) // Fn-R key
			if ((temp_table_entry==Fn_Key)||(temp_table_entry==Fn_RKey)) // Fn-R key
			{
				//FnStickKey=1;
			}
			else
			{
				FnStickKey=0;
			}
		}
	}

#endif
	//OEM_IN_KERNAL
	Hook_SendKey_update(event);
}



/*
 * ****************************************************************************
 * Clear_Fn_Keys
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Clear_Fn_Keys(void)
{
	// Fn_Make_Key1 = 0;
}

/**
 * ****************************************************************************
 * FUNCTION: sskey3_proc
 *
 * @return
 *
 * @parameter
 * sskey2, Software Key 2
 * event, Contact event (MAKE_EVENT, BREAK_EVENT, or REPEAT_EVENT)
 *
 * ****************************************************************************
 */
/* Key Code Process Table. */
const FUNCT_PTR_V_BS kcp_vector_table[] =
{
	/* index 00h DO_SIMPLE_CODE IBM key number 83,84 */
	simple_code,

	/* index 01h DO_E0_PREFIX_CODE */
	e0_prefix_code,

	/* index 02h DO_CURSOR_SHIFT */
	cursor_shift,

	/* index 03h DO_CURSOR_NUMLOCK */
	cursor_numlock,

	/* index 04h DO_SPECIAL_CODE IBM key number 126 */
	special_code,

	/* index 05h DO_CONTROL_EFFECT Shift, Ctrl, Alt, Numlock */
	control_effect,

	/* index 06h DO_CONTROL_EFFECT_E0 Ctrl, Alt */
	control_effect_e0,

	/* index 07h DO_COSTOMER_FUNCTION costomer function key */
	costomer_function
};

void sskey3_proc(BYTE sskey2, BYTE event)
{
	BYTE code_byte;
	BYTE index;

	/* Null code */
	if (sskey2 == 0)
	{
		;
	}
	else if ((sskey2 & 0x80) == 0)
	{
		//OEM_IN_KERNAL
#if (HP_GAMING_MODEL &&  HP_GAMING_PKEY)
		CheckCtrlKey(0,0,1);
#endif							//OEM_IN_KERNAL
		/* 01h through 7Fh = scan code. */
		simple_code(sskey2, event);
	}
	/* 80h through FFh. */
	else
	{
		sskey2 &= 0x7F;
		sskey2 = sskey2 << 1;
		code_byte = sskey3_80_table[sskey2 + 0];
		index = sskey3_80_table[sskey2 + 1];
		//OEM_IN_KERNAL
#if (HP_GAMING_MODEL &&  HP_GAMING_PKEY)
		CheckCtrlKey(code_byte,index,0);
#endif					//OEM_IN_KERNAL
		/* Do procedure */
		(kcp_vector_table[index])(code_byte, event);
	}
}

/**
 * ****************************************************************************
 * FUNCTION: calc_index_comb
 *
 * @return, offset.
 *
 * @parameter, combination setting
 *             Bit   Meaning
 *             ---   --------
 *             7     reserved
 *             6     HP_Fn
 *             5     Fn
 *             4     Num Lock
 *             3     Ctrl
 *             2     Alt
 *             1     Shift
 *             0     reserved
 *       temp_scanner_state
 *
 * ****************************************************************************
 */
BYTE calc_index_comb(BYTE comb, BYTE table_entry, BYTE event)
{
	BYTE offset;
	BYTE bit_num;
	offset = 0;
	bit_num = 0;

	if (event!=MAKE_EVENT)
	{
		offset = get_comb_index_flg(table_entry);
		//if (offset)
		{
			if (event==BREAK_EVENT)
			{
				CheckFnKeyBundledFlag(table_entry, event);
				clr_comb_index_flg(table_entry,0);

				if (comb & BIT(7))
				{
					Hook_calc_index_comb_BIT7(table_entry,event);
				}
			}
		}
		return (offset);
	}

	if (comb & BIT(1))
	{
		/* Combination has Shift. */
		if (temp_scanner_state.field.tLEFT | temp_scanner_state.field.tRIGHT)
		{
			/* Either left or right shift is pressed. */
			offset |= Byte_Mask(bit_num);
		}

		/* Increment bit position. */
		bit_num++;
	}

	if (comb & BIT(2))
	{
		/* Combination has Alt. */
		if (temp_scanner_state.field.tALT)
		{
			/* Alt is pressed. */
			offset |= Byte_Mask(bit_num);
		}

		/* Increment bit position. */
		bit_num++;
	}

	if (comb & BIT(3))
	{
		/* Combination has Ctrl. */
		if (temp_scanner_state.field.tCONTROL)
		{
			/* Ctrl is pressed. */
			offset |= Byte_Mask(bit_num);
		}

		/* Increment bit position. */
		bit_num++;
	}

	if (comb & BIT(4))
	{
		/* Combination has Num Lock. */
		if (temp_scanner_state.field.tNUM_LOCK)
		{
			/* NumLock has been pressed. */
			offset |= Byte_Mask(bit_num);
		}

		/* Increment bit position. */
		bit_num++;
	}

#ifdef HP_FnLockToggling		//OEM_IN_KERNAL

	if (((comb & BIT(6))&&(comb & BIT(5))))
	{
		SET_MASK(scan_action_key_status,combinekey_check);

		if (event==MAKE_EVENT)
		{
			if (IS_MASK_SET(scan_action_key_status,hotkey_disable))
			{
			}
			else if (CheckFnKeyBundledFlag(table_entry, event)==0x01)
			{
				offset |= Byte_Mask(bit_num);
			}
		}
		else
		{
			if (CheckFnKeyBundledFlag(table_entry, event)==0x01)
			{
				offset |= Byte_Mask(bit_num);
			}
		}

		CLEAR_MASK(scan_action_key_status,combinekey_check);
		return (offset);
	}

#endif				//OEM_IN_KERNAL

	if (comb & BIT(5))
	{
		/* Combination has Fn. */
		if (CheckFnKeyBundledFlag(table_entry, event)==0x01)
		{
			offset |= Byte_Mask(bit_num);
		}

#if KB_FnStickKey

		if (FnStickKey)
		{
			// Fn is pressed.
			offset |= Byte_Mask(bit_num);
			//FnStickKey = 0;
		}

#endif

		//OEM_IN_KERNAL

		if (table_entry == Right_Shift_key)
		{
			if (!FnRShiftFlg)
			{
				offset &= ~(Byte_Mask(bit_num));
			}
			else
			{
				offset |= Byte_Mask(bit_num);
			}
		}

		//OEM_IN_KERNAL
		/* Increment bit position. */
		bit_num++;
	}

	if (comb & BIT(6))
	{
		/* Combination has Hook_calc_index_comb_BIT6 */
		//OEM_IN_KERNAL
		if (Hook_calc_index_comb_BIT6() == 0xFF)
		{
			offset |= Byte_Mask(bit_num);
		}

		/* Increment bit position. */
		bit_num++;
	}

	if (comb & BIT(7))
	{
		/* Combination has Hook_calc_index_comb_BIT7 */
		if (Hook_calc_index_comb_BIT7(table_entry,event) == 0xFF)
		{
			offset |= Byte_Mask(bit_num);
		}

		/* Increment bit position. */
		bit_num++;
	}

	set_comb_index_flg(table_entry,offset);
	return (offset);
}

/**
 * ****************************************************************************
 * FUNCTION: simple_code
 *
 * @return
 *
 * @parameter
 * scan_code, Set 2
 * event, Contact event (MAKE_EVENT, BREAK_EVENT, or REPEAT_EVENT)
 *
 * ****************************************************************************
 */
void simple_code(BYTE scan_code, BYTE event)
{
	if (event == BREAK_EVENT)
	{
		Buffer_Key(0xF0);   // Buffer break prefix for break contact. F0h is break prefix.
	}

	Buffer_Key(scan_code);  // Buffer base code.
#if 0

	/* ps2 scan code to usb hid no repeat code */
	if ((PS2_Scan_Code_To_USB_HID() != 0x00) && (event == REPEAT_EVENT))
	{
	}
	else
	{
		if (event == BREAK_EVENT)
		{
			/* Buffer break prefix for break contact. F0h is break prefix. */
			Buffer_Key(0xF0);
		}

		/* Buffer base code. */
		Buffer_Key(scan_code);
	}

#endif
}

/**
 * ****************************************************************************
 * FUNCTION: simple_code
 *
 * @return
 * 0x00, not additional key
 * 0x01, additional key [group]
 * 0x02, additional key [Numeric / on US keyboards]
 *
 * @parameter
 * scan_code_a, scan_code, Set 2
 *
 * ****************************************************************************
 */
BYTE CheckAdditionalConditionKey(BYTE scan_code_a)
{
	if (PS2_Scan_Code_To_USB_HID() == 0x00)
	{
		/* PS2 scan code mode */

		/* Insert */
		if (scan_code_a == 0x70
				/* Delete */
				|| scan_code_a == 0x71
				/* Left Arrow */
				|| scan_code_a == 0x6B
				/* Home */
				|| scan_code_a == 0x6C
				/* End */
				|| scan_code_a == 0x69
				/* Up Arrow */
				|| scan_code_a == 0x75
				/* Dn Arrow */
				|| scan_code_a == 0x72
				/* Page Up */
				|| scan_code_a == 0x7D
				/* Page Down */
				|| scan_code_a == 0x7A
				/* Right Arrow */
				|| scan_code_a == 0x74)
		{
			return (0x01);
		}
		/* Numeric / on US keyboards */
		else if (scan_code_a == 0x4A)
		{
			return (0x02);
		}
		else
		{
			return (0x00);
		}
	}
	else
	{
		/* PS2 scan code to usb hid */
		return (0x00);
	}
}

/**
 * ****************************************************************************
 * FUNCTION: e0_prefix_code
 *
 * @return
 * 0x00, not additional key
 * 0x01, additional key [group]
 * 0x02, additional key [Numeric / on US keyboards]
 *
 * @parameter
 * scan_code, Set 2
 * event, Contact event (MAKE_EVENT, BREAK_EVENT, or REPEAT_EVENT)
 *
 * ****************************************************************************
 */
void e0_prefix_code(BYTE scan_code, BYTE event)
{
	Buffer_Key(0xE0);       // Buffer E0h prefix.

	if (event == BREAK_EVENT)
	{
		// Buffer break prefix for break contact. F0h is break prefix.
		Buffer_Key(0xF0);
	}

	Buffer_Key(scan_code);  // Buffer base code.
#if 0
	BYTE additional_key;
	additional_key = CheckAdditionalConditionKey(scan_code);

	/* To check make and repeat */
	if (event != BREAK_EVENT)
	{
		/* ps2 scan code to usb hid no repeat code */
		if ((PS2_Scan_Code_To_USB_HID() != 0x00) && (event == REPEAT_EVENT))
		{
		}
		else
		{
			if (additional_key == 0x01)
			{
				/* Num Lock ON */
				if (Scanner_State_NUM_LOCK)
				{
					/* LShift || Rshift */
					if (Scanner_State_LEFT || Scanner_State_RIGHT)
					{
						/* NULL */
					}
					else
					{
						/* Precede Base Make code with (E0 2A) */
						Buffer_Key(0xE0);
						Buffer_Key(0x12);
					}
				}
				/* Num Lock OFF */
				else
				{
					if (Scanner_State_LEFT && Scanner_State_RIGHT)
					{
						/* Precede Base Make code with (E0 AA) */
						Buffer_Key(0xE0);
						Buffer_Key(0xF0);
						Buffer_Key(0x12);
						/* Precede Base Make code with (E0 B6) */
						Buffer_Key(0xE0);
						Buffer_Key(0xF0);
						Buffer_Key(0x59);
					}
					else if (Scanner_State_LEFT)
					{
						/* Precede Base Make code with (E0 AA) */
						Buffer_Key(0xE0);
						Buffer_Key(0xF0);
						Buffer_Key(0x12);
					}
					else if (Scanner_State_RIGHT)
					{
						/* Precede Base Make code with (E0 B6) */
						Buffer_Key(0xE0);
						Buffer_Key(0xF0);
						Buffer_Key(0x59);
					}
					else
					{
						/* NULL */
					}
				}
			}
			else if (additional_key == 0x02)
			{
				if (Scanner_State_LEFT && Scanner_State_RIGHT)
				{
					/* Precede Base Make code with (E0 AA) */
					Buffer_Key(0xE0);
					Buffer_Key(0xF0);
					Buffer_Key(0x12);
					/* Precede Base Make code with (E0 B6) */
					Buffer_Key(0xE0);
					Buffer_Key(0xF0);
					Buffer_Key(0x59);
				}
				else if (Scanner_State_LEFT)
				{
					/* Precede Base Make code with (E0 AA) */
					Buffer_Key(0xE0);
					Buffer_Key(0xF0);
					Buffer_Key(0x12);
				}
				else if (Scanner_State_RIGHT)
				{
					/* Precede Base Make code with (E0 B6) */
					Buffer_Key(0xE0);
					Buffer_Key(0xF0);
					Buffer_Key(0x59);
				}
			}
		}
	}

	/* ps2 scan code to usb hid no repeat code */
	if ((PS2_Scan_Code_To_USB_HID() != 0x00) && (event == REPEAT_EVENT))
	{
	}
	else
	{
		/* Buffer E0h prefix. */
		Buffer_Key(0xE0);

		if (event == BREAK_EVENT)
		{
			/* Buffer break prefix for break contact. F0h is break prefix. */
			Buffer_Key(0xF0);
		}

		/* Buffer base code. */
		Buffer_Key(scan_code);
	}

	/* To check break */
	if (event == BREAK_EVENT)
	{
		if (additional_key == 0x01)
		{
			/* Num Lock ON */
			if (Scanner_State_NUM_LOCK)
			{
				/* LShift || Rshift */
				if (Scanner_State_LEFT || Scanner_State_RIGHT)
				{
					/* NULL */
				}
				else
				{
					/* follow Base Break code with (E0 AA) */
					Buffer_Key(0xE0);
					Buffer_Key(0xF0);
					Buffer_Key(0x12);
				}
			}
			/* Num Lock OFF */
			else
			{
				if (Scanner_State_LEFT && Scanner_State_RIGHT)
				{
					/* follow Base Break code with (E0 36) */
					Buffer_Key(0xE0);
					Buffer_Key(0x59);
					/* follow Base Break code with (E0 2A) */
					Buffer_Key(0xE0);
					Buffer_Key(0x12);
				}
				else if (Scanner_State_LEFT)
				{
					/* follow Base Break code with (E0 2A) */
					Buffer_Key(0xE0);
					Buffer_Key(0x12);
				}
				else if (Scanner_State_RIGHT)
				{
					/* follow Base Break code with (E0 36) */
					Buffer_Key(0xE0);
					Buffer_Key(0x59);
				}
				else
				{
					/* NULL */
				}
			}
		}
		else if (additional_key == 0x02)
		{
			if (Scanner_State_LEFT && Scanner_State_RIGHT)
			{
				/* follow Base Break code with (E0 36) */
				Buffer_Key(0xE0);
				Buffer_Key(0x59);
				/* follow Base Break code with (E0 2A) */
				Buffer_Key(0xE0);
				Buffer_Key(0x12);
			}
			else if (Scanner_State_LEFT)
			{
				/* follow Base Break code with (E0 2A) */
				Buffer_Key(0xE0);
				Buffer_Key(0x12);
			}
			else if (Scanner_State_RIGHT)
			{
				/* follow Base Break code with (E0 36) */
				Buffer_Key(0xE0);
				Buffer_Key(0x59);
			}
		}
	}

#endif
}

/**
 * ****************************************************************************
 * FUNCTION: cursor_shift
 *
 * @return
 *
 * @parameter
 * scan_code, Set 2
 * event, Contact event (MAKE_EVENT, BREAK_EVENT, or REPEAT_EVENT)
 * temp_scanner_state
 *
 * ****************************************************************************
 */
/* BREAK_EVENT key string for cursor_shift and cursor_numlock. */
const CBYTE csr_brk1[] = { 0xE0, 0xF0, 0x00 };

void cursor_shift(BYTE scan_code, BYTE event)
{
	const CBYTE csr_sftl_mk[] = { 0xE0, 0xF0, 0x12, 0x00 };
	const CBYTE csr_sftr_mk[] = { 0xE0, 0xF0, 0x59, 0x00 };
	const CBYTE csr_sftl_brk2[] = { 0xE0, 0x12, 0x00 };
	const CBYTE csr_sftr_brk2[] = { 0xE0, 0x59, 0x00 };

	if (event == BREAK_EVENT)
	{
		/* Key has just been released. This is a "break event". */
		/* Buffer pre-string. */
		Buffer_String(csr_brk1);
		/* Buffer base code. */
		Buffer_Key(scan_code);

		if (temp_scanner_state.field.tLEFT)
		{
			/* Left shift has been pressed. */
			/* Buffer tail-string. */
			Buffer_String(csr_sftl_brk2);
		}

		if (temp_scanner_state.field.tRIGHT)
		{
			/* Right shift has been pressed. */
			/* Buffer tail-string. */
			Buffer_String(csr_sftr_brk2);
		}
	}
	else if (event == MAKE_EVENT)
	{
		/* Key is pressed for the first time, a "make event". */

		/* Left and/or Right SHIFT is pressed. */
		if (temp_scanner_state.field.tLEFT)
		{
			/* Left SHIFT is pressed. */
			/* Buffer pre-string. */
			Buffer_String(csr_sftl_mk);
		}

		if (temp_scanner_state.field.tRIGHT)
		{
			/* Right SHIFT is pressed. */
			/* Buffer pre-string. */
			Buffer_String(csr_sftr_mk);
		}

		/* Buffer end of pre-string. */
		Buffer_Key(0xE0);
		/* Buffer base code. */
		Buffer_Key(scan_code);
	}
	else
	{
		/* Key is being held pressed for a length of time, a "repeat event". */
		/* Buffer E0h prefix */
		Buffer_Key(0xE0);
		/* Buffer base code */
		Buffer_Key(scan_code);
	}
}

/**
 * ****************************************************************************
 * FUNCTION: cursor_numlock
 *
 * @return
 *
 * @parameter
 * scan_code, Set 2
 * event, Contact event (MAKE_EVENT, BREAK_EVENT, or REPEAT_EVENT)
 *
 * ****************************************************************************
 */
void cursor_numlock(BYTE scan_code, BYTE event)
{
	const CBYTE csr_numlock_mk[] = { 0xE0, 0x12, 0xE0, 0x00 };
	const CBYTE csr_numlock_brk2[] = { 0xE0, 0xF0, 0x12, 0x00 };

	if (event == BREAK_EVENT)
	{
		/* Buffer pre-string. */
		Buffer_String(csr_brk1);
		/* Buffer base code. */
		Buffer_Key(scan_code);
		/* Buffer tail-string. */
		Buffer_String(csr_numlock_brk2);
	}
	else if (event == MAKE_EVENT)
	{
		/* The Num Lock key is pressed. */
		/* Buffer pre-string. */
		Buffer_String(csr_numlock_mk);
		/* Buffer base code. */
		Buffer_Key(scan_code);
	}
	else
	{
		/* Buffer E0h prefix. */
		Buffer_Key(0xE0);
		/* Buffer base code. */
		Buffer_Key(scan_code);
	}
}

/**
 * ****************************************************************************
 * FUNCTION: special_code
 *
 * @return
 *
 * @parameter
 * code_byte
 * event, Contact event (MAKE_EVENT, BREAK_EVENT, or REPEAT_EVENT)
 *
 * ****************************************************************************
 */
void special_code(BYTE code_byte, BYTE event)
{
	const CBYTE key126_normal_mk[] = {0xE1,0x14,0x77,0xE1,0xF0,0x14,0xF0,0x77,0x00};
	const CBYTE key126_ctrl_mk[]   = {0xE0,0x7E,0xE0,0xF0,0x7E,0x00};
	#if (HP_US3_KB_SUPPORT)
	const CBYTE Special_BZ_Key_mk[]= {0x59,0x61,0xF0,0x61,0xF0,0x59,0x00};		/* LSHFIT + Key45 */
	const CBYTE R_ALT_Break_Key[]  = {0xE0,0xF0,0x11,0x00};
	const CBYTE R_ALT_Make_Key[]   = {0xE0,0x11,0x00};
	#endif

	/* Print Scr */
	if (code_byte == 3)
	{
#if (HP_US3_KB_SUPPORT)

		if ((event == MAKE_EVENT) || (event == REPEAT_EVENT))
		{
			if (check_keyscan_buffer_enough())
			{
				Buffer_String(R_ALT_Break_Key);
				/* Shift(Make) + Key45(Make) + Key45(Break) + Shift(Break) */
				Buffer_String(Special_BZ_Key_mk);
				/* workaround */
				Buffer_String(R_ALT_Make_Key);
			}
		}

#endif
	}
	else if (code_byte == 2)
	{
		/* PS2 scan code mode */
		if (PS2_Scan_Code_To_USB_HID() == 0x00)
		{
			/* + ALT */
			if (Scanner_State_ALT)
			{
				simple_code(0x84, event);
			}
			/* + Ctrl || LShift || Rshift */
			else if (Scanner_State_CONTROL || Scanner_State_LEFT ||
					 Scanner_State_RIGHT)
			{
				e0_prefix_code(0x7C, event);
			}
			else
			{
				/* Break */
				if (event == BREAK_EVENT)
				{
					e0_prefix_code(0x7C, event);
					e0_prefix_code(0x12, event);
				}
				/* Make or repeat */
				else
				{
					e0_prefix_code(0x12, event);
					e0_prefix_code(0x7C, event);
				}
			}
		}
		else
		{
			/* PS2 scan code to usb hid */
			e0_prefix_code(0x7C, event);
		}
	}
	else
	{
		/* Function is 0x00:"Pause" or 0x01:"Break" */
		if (event == MAKE_EVENT)
		{
			/* Buffer Ctrl case string. */
			if (Scanner_State_CONTROL)
			{
				Buffer_String(key126_ctrl_mk);
			}
			else
			{
				if (code_byte == 1)
				{
					/* Function is "Break" */
					Buffer_String(key126_ctrl_mk);
				}
				else
				{
					/* Function is "Pause" */
					/* Buffer normal code string. */
					Buffer_String(key126_normal_mk);
				}
			}
		}
	}
}

/**
 * ****************************************************************************
 * FUNCTION: costomer_function
 * The function of hotkey Fn + Fx
 *
 * @return
 *
 * @parameter
 * code_byte
 * event, Contact event (MAKE_EVENT, BREAK_EVENT, or REPEAT_EVENT)
 *
 * ****************************************************************************
 */
void costomer_function(BYTE code_byte, BYTE event)
{
	(HotKey_Fn_Fx[code_byte])(event);

	if (scan.kbf_head != scan.kbf_tail)
	{
		SetServiceSendFlag();
	}

	Hook_costomer_function(code_byte,event);
}

/**
 * ****************************************************************************
 * FUNCTION: control_effect
 *
 * Generate scan code set 2 and update scanner status.
 *
 * @return, Updated temp_scanner_state
 *
 * @parameter, state flags
 *        event = Contact event (MAKE_EVENT, BREAK_EVENT, or REPEAT_EVENT)
 *        temp_scanner_state
 *
 *  The following bits are defined for state flags and temp_scanner_state:
 *       NUM_LOCK
 *       LEFT
 *       RIGHT
 *       ALT
 *       CONTROL
 *       OVERLAY
 *       FN
 *
 * ****************************************************************************
 */
void control_effect(BYTE state, BYTE event)
{
	if ((event == MAKE_EVENT)||(event == BREAK_EVENT))
	{
		/* First generate scan code set 2. */
		if (state & LShift)
		{
			simple_code(0x12, event);
		}
		else if (state & LAlt)
		{
			simple_code(0x11, event);

			if (event == MAKE_EVENT)
			{
				SET_MASK(u8Sys_Ctrl_Key,LALT_MAKE);
			}
			else
			{
				CLEAR_MASK(u8Sys_Ctrl_Key,LALT_MAKE);
			}
		}
		else if (state & LCtrl)
		{
			simple_code(0x14, event);
		}
		else if (state & RShift)
		{
			simple_code(0x59, event);
		}

		//else if (state & FN)
		//{
		//	e0_prefix_code(0x63, event);
		//}
	}

	/* Then update scanner state. */
	if (event == MAKE_EVENT)
	{
		/* Key is pressed for the first time. This is a "make event". */
		/* Set scanner state for SHIFT, Alt, Ctrl, or Fn. */
		temp_scanner_state.byte |= state;

		if (state & FN)
		{
			//Hook_Fn_Key_Make();
#if KB_FnStickKey
			FnStickKey = 1;
#endif
		}

		//OEM_IN_KERNAL
		Hook_Control_Effect_KeyMake(state);
	}
	else if (event == BREAK_EVENT)
	{
		//OEM_IN_KERNAL
		Hook_Control_Effect_KeyBreak(state);
		temp_scanner_state.byte &= ~state;
	}
	else
	{
		/* Do nothing for repeat event. */
		;
	}
}


/**
 * ****************************************************************************
 * FUNCTION: control_effect_e0
 *
 * Generate scan code set 2 and update scanner status.
 * Only for Alt-Right and Ctrl-Right.
 *
 * @return, Updated temp_scanner_state
 *
 * @parameter, state flags
 *        event = Contact event (MAKE_EVENT, BREAK_EVENT, or REPEAT_EVENT)
 *        temp_scanner_state
 *
 * The following bits are defined for state_flags and temp_scanner_state:
 *       NUM_LOCK
 *       LEFT
 *       RIGHT
 *       ALT
 *       CONTROL
 *       OVERLAY
 *       FN
 *
 * ****************************************************************************
 */
void control_effect_e0(BYTE state, BYTE event)
{
	/* This is only called for Alt-Right and Ctrl-Right. */
	if ((event == MAKE_EVENT)||(event == BREAK_EVENT))
	{
		/* First setup to generate scan code set 2. */
		if (state & RAlt)
		{
			e0_prefix_code(0x11, event);
#if (HP_US3_KB_SUPPORT)

			if (event == MAKE_EVENT)
			{
				if (IS_MASK_CLEAR(uControl_Flag, (RALT_7_Make+RALT_8_Make)))
				{
					SET_MASK(uControl_Flag, CTRLB_RALT);
				}
			}
			else if (event == BREAK_EVENT)
			{
				CLEAR_MASK(uControl_Flag, CTRLB_RALT);
			}

#endif

			if (event == MAKE_EVENT)
			{
				SET_MASK(u8Sys_Ctrl_Key, RALT_MAKE);
			}
			else
			{
				CLEAR_MASK(u8Sys_Ctrl_Key, RALT_MAKE);
			}
		}

		if (state & RCtrl)
		{
			e0_prefix_code(0x14, event);
		}
	}

	if (event == MAKE_EVENT)
	{
		/* Key is pressed for the first time. This is a "make event". */
		/* Set one flag in scanner state flags. */
		temp_scanner_state.byte |= state;
		//OEM_IN_KERNAL
		Hook_Control_Effect_E0_KeyMake(state);
	}
	else if (event == BREAK_EVENT)
	{
		/* Key has just been released. This is a "break event". */
		/* Clear one flag in scanner state flags. */
		//OEM_IN_KERNAL
		Hook_Control_Effect_E0_KeyBreak(state);
		temp_scanner_state.byte &= ~state;
	}
	else
	{
		/* Do nothing for repeat event. */
		;
	}
}
