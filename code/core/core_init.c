/*
 * ****************************************************************************
 * core_init.c
 * ****************************************************************************
 */

/*
 * ****************************************************************************
 * Include all header file
 * ****************************************************************************
 */
#include "..\include.h"

/**
 * ****************************************************************************
 * Initialization for kernel when power goes on
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void cold_reset(void)
{
	Ext_Cb2.byte = EXT_CB2_INIT; /* Update Ext_Cb3 a little further down */
	Save_Typematic = SAVE_TYPEMATIC_INIT;
	Save_Kbd_State = (SAVE_KBD_STATE_INIT & ~maskLEDS) | (0 & maskLEDS);
	Led_Ctrl = LED_CTRL_INIT;
	Led_Data = 0;
	Gen_Info = 0; /* Clear general control. */
	Int_Var.Ticker_10 = 10;
	Flag.PASS_READY = 0; /* Password not loaded. */
	Int_Var.Ticker_100 = 50;
	Flag.SCAN_INH = 1; /* Scanner transmission inhibited. */
	Flag.VALID_SCAN = 0;
	Flag.NEW_PRI_K = 0;
	Flag.NEW_PRI_M = 0;
	Flag.LED_ON = 1;
	Ccb42 = CCB42_INIT;
	Pass_On = 0; /* Password enable send code. */
	Pass_Off = 0; /* Password disable send code. */
	Pass_Make1 = 0; /* Reject make code 1. */
	Pass_Make2 = 0; /* Reject make code 2. */
	MULPX = 0;
}

/**
 * ****************************************************************************
 * Initialize things common to both Cold reset.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void common_reset(void)
{
	/* Clear all service requests */
	F_Service_0 = 0x00;
	F_Service_1 = 0x00;
	F_Service_2 = 0x00;
	F_Service_3 = 0x00;
	F_Service_4 = 0x00;
	F_Service_5 = 0x00;
	F_Service_6 = 0x00;
	F_Service_7 = 0x00;
	Kbd_Response = 0; /* Clear response codes */
	Timer_A.byte = 0; /* Clear Timer A events */
	Timer_B.byte = 0; /* Clear Timer B events */
	Scanner_State = 0; /* Clear scanner state */
	u8Sys_Ctrl_Key = 0;
}

/**
 * ****************************************************************************
 * Initialize the Intelligent mouse variables.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Init_Mouse(void)
{
}

/**
 * ****************************************************************************
 * Initialization for kernel
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Core_Initialization(void)
{
	// gpio_fw_default_voltage_selection();
	Init_Kbd();
	cold_reset();
	common_reset();
#if PS2_interface
	Init_Mouse();
#endif
	Init_Timers();
#ifdef Support_eRPMC
	M1K_Initialization();
#endif
	CheckResetSource();
	Core_Init_Regs();
	Core_Init_SMBus();
	SPCTRL1 +=  P80LEN + ACP80 + ACP81;
	//    Direct_Map_Core_Flash();
#if PS2_interface
#if !TouchPad_only
	/* delay 600 ms for scaning aux devices */
	SetPS2SkipScanTime(60);
#endif
#endif
	/* Default internal eflash */
	Init_EC_Indirect_Selection(SPI_selection_internal);
#ifdef __UART_DEBUG__
	InitDebugPrint();
#endif
#ifdef Support_eRPMC
	eRPMC_init();
#endif
}

/*
 * ****************************************************************************
 * table for Core_Init_Regs function
 * ****************************************************************************
 */
const sREG_INIT Core_reg_init_table[] =
{
	{ &RSTS,0x47               	},
	{ &SPCTRL4,0x07            },      /* Reset From PWRSW8S */

};

/**
 * ****************************************************************************
 * The function of init. registers of kernel code
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Core_Init_Regs(void)
{
	uchar_8 *Tmp_XPntr;
	BYTE index = 0x00;

	while (index < (sizeof(Core_reg_init_table) / sizeof(sREG_INIT)))
	{
		Tmp_XPntr = Core_reg_init_table[index].address;
		*Tmp_XPntr = Core_reg_init_table[index].initdata;
		index++;
	}

	//20240402 add for eflash program write
	if ((FLHCTRL5R&FLHCTRL5R_FS_Mask)>CnstFLHCTRL5R_EFlash_Size_256K)
	{
		SET_MASK(FLHCTRL6R,FLHCTRL6R_ECINDPP);
	}
}
