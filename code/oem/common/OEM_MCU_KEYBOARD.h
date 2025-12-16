#ifndef _OEM_MCU_KEYBOARD_H_
#define _OEM_MCU_KEYBOARD_H_

#ifdef HP_GAMING_EXT_MCU_KEYBOARD
	#define MCUKB_ADDR 				0xA0
	#define MCUKB_SMBusCH 			SMbusCh3

	//----------------------------------------
	// MCU Keyboard Command Set
	//----------------------------------------
	#define MCUKB_RUN_MODE_reg		0x10		/* Read only */
	#define MCUKB_at_BootMode		0x11
	#define MCUKB_at_NormalMode		0x88

	#define MCUKBCMD_Status_Reg		0x10		/* Read only */
	#define KB_HOTKEY_RELEASE		0x00
	#define KB_TP_DISABLE			0x01
	#define KB_OMEN_KEY_ENABLE		0x02
	#define KB_WIN_KEY_ENABLE		0x03
	#define KB_WIN_KEY_DISABLE		0x13
	#define KB_BIOS_RECOVERY		0x04
	#define KB_STORAGE_MODE			0x05
	#define KB_BSOD_ENABLE			0x06
	#define KB_BIOS_RECOVERY1		0x07
	#define KB_CMOS_RESET			0x08
	#define KB_IME_UNLOCK			0x09
	#define KB_LEFT_FN				0x0A
	#define KB_PMODE_CHANGE			0x0B
	#define KB_SHIP_MODE			0x0C
	#define KB_ESC_PWRSW			0x0D
	#define KB_SYS_INFO				0x0E
	#define KB_VOL_MUTE				0x0F
	#define KB_KEY_LIGHT			0x10
	#define KB_FN_SPACE				0x20
	#define KB_FN_SHIFT				0x21
	#define KB_ANY_KEY				0xF0

	#define MCUKBCMD_SYSTEM_Reg		0x11
	#define Set_Host_CS_mode		BIT0
	#define Set_S4_S5_mode			BIT4

	#define MCUKBCMD_KBID_Reg		0x12

	#define MCUKBCMD_CONTROL_Reg	0x13
	#define Set_Action_key_mode		BIT0		/* 0: disable	1: enable */
	#define Set_KB_Enable_mode		BIT1		/* 0: disable	1: enable */
	#define Set_ACPI_mode			BIT4		/* 0: disable	1: enable */
	#define Set_F2_DIAG_mode		BIT5		/* 0: disable	1: enable */
	#define Set_WinKey_Lock_mode	BIT6		/* 0: disable	1: enable */
	#define Set_FactoryTest_mode	BIT7		/* 0: disable	1: enable */

	#define MCUKBCMD_FW_ver			0x80		/* MCU Firmware Version (Read) */

	extern void MCUKeyboard_main(void);
	extern void MCUKeyboard_FSM_handler(void);
	extern void MCUKBRepeat_event(void);
	extern UINT8 Hook_KBMCU_Boot_Key(void);
	extern void FWupdate_status(void);
	extern void Monitor_MCU_FW_Status(void);

#endif

#endif // _OEM_MCU_KEYBOARD_H_

