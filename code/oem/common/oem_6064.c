/*
 * TITLE: OEM_6064.C - OEM command service on KBC channel (PORT 60/64)
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

/* Include all header file */
#include "..\include.h"
#include "oem_include.h"

/*
 * Local Parameter Process Definition
 */
#define DEBUG_KB6064            FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_KB6064)
	#define KB6064_RamDebug(x)      RamDebug(x)
#else
	#define KB6064_RamDebug(x)      {}
#endif

/*
 * Capture I/O Port 60H data for debug
 */
void Hook_60PortDebug(void)
{
	KB6064_RamDebug(0x60);
	KB6064_RamDebug(KBHIData);
#ifdef UART_DEBUG
	UartMsg_IO(0x60,KBHIData);
#endif
}

/*
 * Capture I/O Port 64H command for debug
 */
void Hook_64PortDebug(void)
{
	KB6064_RamDebug(0x64);
	KB6064_RamDebug(KBHICmd);
#ifdef UART_DEBUG
	UartMsg_IO(0x64,KBHICmd);
#endif
#if (EC_ITPD_WAKE_DEBUG)

	/* TPD lose function test ++> */
	if (TPACKCounter!=0)
	{
		KB6064_RamDebug(0xA5);   	/* just for hint */
		KB6064_RamDebug(0xA5);     	/* just for hint */
		KB6064_RamDebug(KBHICmd); 	/* get new cmd when TP still has data not return */
	}

	/* TPD lose function test <++ */
#endif
}

// 55h FAh ++>
/*
 * Handle oem command 55 - Enable ITE Scatch ROM ????
 */
void Hook_Cmd_55(void)
{
	KB6064_RamDebug(0x60);
	KB6064_RamDebug(0x55);
	//CLEAR_MASK(FBCFG,SSMC);      	/* enable scatch ROM */
	Data_To_Host(0xFA);
}

/*
 * Handle oem command 94 - AMI BIOS Flash Utility
 */
void Hook_Cmd_94(void)
{
	KB6064_RamDebug(0x60);
	KB6064_RamDebug(0x94);
	RamProgram(0x64, FlashBIOS);	/* For AMI BISO flash utility */
}

/*
 * Handle oem command 97 - Control Touchpad LED on/off LED
 */
void Hook_Cmd_97(void)
{
	SetHandleCmdData(1);
}

/*
 * Handle oem command B4 - Phoenix BIOS flash utility
 */
void Hook_Cmd_B4(void)
{
	KB6064_RamDebug(0x60);
	KB6064_RamDebug(0xB4);
	RamProgram(0x64, FlashBIOS);
}

/*
 * Handle oem command D8 - Phoenix BIOS flash utility
 */
void Hook_Cmd_D8(void)
{
	KB6064_RamDebug(0x60);
	KB6064_RamDebug(0xD8);
	Fan1FullOn();
	Fan2FullOn();
	RamProgram(0x64, FlashBIOS);
}

/*
 * Handle oem command DD - Phoenix ESCD flash utility
 */
void Hook_Cmd_DD(void)
{
	KB6064_RamDebug(0x60);
	KB6064_RamDebug(0xDD);
	DNBSWON_OFF();
	u16PSW_Timer = T_PSWOFF;
	RamProgram(0x64, UpdateESCD);
}

/*
 * Handle oem command E3 - Get AC/Battery status
 */
void Hook_Cmd_E3(void)
{
	ResponseKBData(GetBat1Status());
}

/*
 * Handle oem command E8 - Audio active
 */
void Hook_Cmd_E8(void)
{
	KB6064_RamDebug(0x64);
	KB6064_RamDebug(0xE8);
	VOLMUTE_OFF();
}

/*
 * Handle oem command E9 - Audio shutdown
 */
void Hook_Cmd_E9(void)
{
	VOLMUTE_ON();
}

/*
 * Handle oem command EA -
 */
void Hook_Cmd_EA(void)
{
}

/*
 * Process command data 97 - touchpad on/off LED
 */
void Hook_Cmd_97Data(void)
{
	switch (KBHIData)
	{
	case 0x01:	/* Disable TPD */
#if 0
		SET_MASK(u8Power_Flag3,touchpad_disable);
		TP_LED_ON();              		/* Touchpad is disabled */
		KB6064_RamDebug(0x60);
		KB6064_RamDebug(0x97);
		KB6064_RamDebug(0x11);
#endif
		break;

	case 0x02:	/* Enable TPD */
#if 0
		CLEAR_MASK(u8Power_Flag3,touchpad_disable);
		TP_LED_OFF();               	/* Touchpad is enabled */
		KB6064_RamDebug(0x60);
		KB6064_RamDebug(0x97);
		KB6064_RamDebug(0x22);
#endif
		break;

	case 0x03:
		break;

	case 0x04:
		SET_MASK(u8KBLed_Event,TP_work_onoff);
		CLEAR_MASK(u8KBLed_Event,KB_BL_OFF_BY_Timeout);
		u8KBLed_Timer = 0;
		break;

	case 0x05:
		CLEAR_MASK(u8KBLed_Event,TP_work_onoff);
		break;

	default:
		break;
	}
}

/*
 * The function of processing 60 port
 * KBHIStep !=0x00 is necssary
 */
void Hook_60Port(UINT8 KBCData)
{
	switch (KBCData)
	{
	case 0x97:
		Hook_Cmd_97Data();
		break;

	default:
		break;
	}
}

/*
 * The function of processing 64 port
 */
void Hook_64Port(BYTE KBCCmd)
{
	switch (KBCCmd)
	{
	case 0x55:
		Hook_Cmd_55();
		break;

	case 0x94:
		Hook_Cmd_94();
		break;

	case 0x97:
		Hook_Cmd_97();
		break;

	case 0xB4:
		Hook_Cmd_B4();
		break;

	case 0xD8:
		Hook_Cmd_D8();
		break;

	case 0xDD:
		Hook_Cmd_DD();
		break;

	case 0xE3:
		Hook_Cmd_E3();
		break;

	case 0xE8:
		Hook_Cmd_E8();
		break;

	case 0xE9:
		Hook_Cmd_E9();
		break;

	case 0xEA:
		Hook_Cmd_EA();
		break;

	default:
		break;
	}
}

#if (HOST_OBF_WA)
/*
 * (OBF WA) when HOST hang not to access OBF data or KBC module not
 * clear OBF after HOST access. EC will reset KBC module and peripherial
 */
void ResetKBCModule(void)
{
	RSTC1 = BIT4;
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	/* Disable KBC IRQ */
	KBIRQR = 0x00;
	KBHICR = (BIT3+BIT6);
	HostOBFResetTime++;
}

/*
 * 100ms time based
 */
void MonitorHostOBF(void)		// NEED TO CHECK
{
	if ((SystemIsS0) && IS_MASK_SET(u8Sys_Ctrl1,acpi_os))
	{
		/* system in S0 and ACPI mode */
		if (IS_MASK_SET(KBHISR,OBF) && IS_MASK_CLEAR(KBHISR,P_IBF))
		{
			/* OBF and IBE */
			if (++HostOBFCheckTimer > 100)
			{
				/* 10 seconds, 100ms time based */
				HostOBFCheckTimer = 0x00;

				if (HostOBFResetTime<50)
				{
					/* Re-try 50 time */
					ResetKBCModule();

					if (Ccb42_SYS_FLAG)
					{
						/* Put system flag bit in Status Reg. */
						SET_MASK(KBHISR, SYSF);
					}
					else
					{
						CLEAR_MASK(KBHISR, SYSF);
					}

					if (IS_MASK_SET(KBHISR, KEYL))
					{
						/* Keyboard data */
						if ((Ccb42_DISAB_KEY==0) && (Ccb42_INTR_KEY))
						{
							SET_MASK(KBHICR, OBFKIE);
							SET_MASK(KBHISR, KEYL);
							GENIRQ=1;
						}
					}
					else
					{
						/* Mouse data */
						if ((MouseDriverIn == 1)
								&& (Ccb42_DISAB_AUX == 0)
								&& (Ccb42_INTR_AUX))
						{
							ResetMSPendingData();
							/* Reset command */
							Send2Port((Main_MOUSE_CHN - 1), 0xFF, SendCmdToMS);
						}
					}
				}
			}
		}
		else
		{
			HostOBFCheckTimer = 0x00;
		}
	}
}

#endif

/**
 * ****************************************************************************
 * hook function for keyboard command
 *
 * @return
 *
 * @parameter
 * kbcmd : keyboard command from 0x60 port
 *
 * @note
 *
 * ****************************************************************************
 */
void Hook_Keyboard_Cmd(BYTE kbcmd)
{
}

/**
 * ****************************************************************************
 * Parameter of keyboard command
 *
 * @return
 *
 * @parameter
 * kbcmdp : keyboard command parameter from 0x60 port
 * for example keyboard command (0xED, 0xF0, 0xF3)
 *
 * @note
 *
 * ****************************************************************************
 */
void Hook_Keyboard_Cmd_Parameter(BYTE kbcmdp)
{
}

