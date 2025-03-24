
/* Include all header file */
#include "..\include.h"
#include "oem_include.h"


/*
 * Return : 0xFF --> Send_Key function will be break; (no any scan code to host)
 */
BYTE OEM_Hook_Skip_Send_Key(BYTE table_entry, BYTE event)
{
	if (IS_MASK_SET(u8KBTP_MISC2, kb_disable_by_sensor) && (event != BREAK_EVENT))
	{
		return 0xFF;
	}

	if (SystemNotS0)
	{
		return 0xFF;
	}

	if (u8KB_S3_On_Time != 0)
	{
		/* wait 3 sec for OS ready to recieve key code */
		return 0xFF;
	}

	if (u8BIOS_CMD == 0x5E)
	{
		return 0xFF;
	}

	/*
	 * Pressed key -> LID close already -> key released -> Lid open  ==> EC action is
	 * just let break key send out. when no any key is pressed, then seal keyboard(do not send make/break both)
	 */
	if (IS_MASK_SET(u8EVENT_STATUS, evt_lid) && (event != BREAK_EVENT))
	{
		return 0xFF;
	}

	/* For shift stick issue */
	if (table_entry == Right_Shift_key)
	{
		if (event == MAKE_EVENT)
		{
			if ((FnStickKey || temp_scanner_state.field.tFN))
			{
				FnRShiftFlg = 1;
			}
			else
			{
				FnRShiftFlg = 0;
			}
		}
	}

	/* For Fn+F12 win key disable */
	if (IS_MASK_SET(u8POWER_FLAG3, win_key_lock)
			&& !(IS_MASK_CLEAR(u8SYS_MISC1, acpi_os) && IS_MASK_SET(u8BIOS_OPTION_MODE, uefi_F2_HP_diag)))
	{
		/*
		 * From HP customer issue, the win key no function in windows and HP F2
		 * Diag. The HP new require , disable winkey lock in HP F2 Diag.
		 */
		if (table_entry == LWin_Key)
		{
			return 0xFF;
		}
	}

	/* For Narrator */
	if (ActionMode_AnyHotkeyMake == 0x01)					/* Make */
	{
		if ((table_entry < 0xAD) || (table_entry > 0xB8))	/* Not F1 ~ F12 */
		{
			if (Action_Key_Delay_BreakWin != 0x00)
			{
				Action_Key_Delay_BreakWin = 0x00;
				e0_prefix_code(0x1F, BREAK_EVENT);			/* win key */
			}
		}
	}
	else													/* Break */
	{
		if (Action_Key_Delay_BreakWin != 0x00)
		{
			if (event == MAKE_EVENT)
			{
				//if (table_entry != 0xB0)					/* F4 */
				if (table_entry != 0xAD)					/* F1 (Display switch, need to modify by project) */
				{
					Action_Key_Delay_BreakWin = 0x00;
					e0_prefix_code(0x1F, BREAK_EVENT);		/* win key */
				}
			}
		}
	}

#ifdef HP_ACTION_KEY

	if (table_entry == LWin_Key || table_entry == RWin_Key)	/* Left/Right win key */
	{
		if (event == MAKE_EVENT)
		{
			WindowsKey = 1;
		}
		else if (event == BREAK_EVENT)
		{
			WindowsKey = 0;
		}
	}

#endif
	return 0;
}


//
//----------------------------------------------------------------------------
// Return : 0xFF --> Send_Key function will be break; (no any scan code to host)
//----------------------------------------------------------------------------
BYTE OEM_Hook_Skip_Scan(BYTE event)
{
	//OEM_IN_KERNAL
	if (IS_MASK_SET(u8KBTP_MISC2, kb_disable_by_sensor)&&(event!=BREAK_EVENT))
	{
		return (0xFF);
	}
	else if (Read_LID_TABLET())
	{
		return (0xFF);
	}
	else
	{
		return (0x00);
	}

	//OEM_IN_KERNAL
	return 0xff;
}

UINT8 check_keyscan_buffer_enough(void)
{
	UINT8 pending_size = 0;
	UINT8 result;
	result = 0x00;

	if (scan.kbf_head > scan.kbf_tail)
	{
		pending_size = (scan.kbf_tail + KBF_SIZE) - scan.kbf_head;
	}
	else
	{
		pending_size = scan.kbf_tail - scan.kbf_head;
	}

	if ((KBF_SIZE-pending_size) > 11)
	{
		result = 0x01;
	}

	return (result);
}

#if (EXTEND_KEYBOARD_FROM_GPIO)

#define Read_IOKey0()		0		// if use move to gpio.h


//KB_DEBUOUNCE_TEST
//timer base 1ms
#define IOdebounce	9	//ms
void IOKey_SwDebounce(void)
{
	UINT8 i;

	for (i = 0 ; i < 8 ; i++)
	{
		if (IS_MASK_SET(u8IO_KeyRdTemp,BIT(i)) != IS_MASK_SET(u8IO_KeyRd,BIT(i)))
		{
			IO_DebounceCnt[i]++;

			if (IO_DebounceCnt[i] >= IOdebounce)
			{
				F_Service_KEY = 1;
				IO_DebounceCnt[i] = 0;
				CLEAR_MASK(u8IO_KeyRd, BIT(i));

				if (IS_MASK_SET(u8IO_KeyRdTemp, BIT(i)))
				{
					SET_MASK(u8IO_KeyRd, BIT(i));
				}
			}
		}
		else
		{
			IO_DebounceCnt[i] = 0;
		}
	}
}


void IOKey_Service(void)
{
	if (IS_MASK_CLEAR(u8PowerSeq_Flag, PCH_Power_On))
	{
		u8IO_KeyRd = 0xFF;
		u8IO_KeyRdTemp = u8IO_KeyRd;
		return;
	}

	IOKey_SwDebounce();
	u8IO_KeyRdTemp = 0xff;

	if (Read_IOKey0())
	{
		CLEAR_MASK(u8IO_KeyRdTemp, BIT0);
		//#if (SUPPORT_ENE_SHUTTERCAM)
		//
		//		if (xEC_HostCSFlg)
		//		{
		//			SET_MASK(ShutterCtrl,CamKeep);
		//		}
		//#endif
	}
}

#endif





