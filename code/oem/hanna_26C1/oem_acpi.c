/*
 * TITLE: OEM_ACPI.C - ACPI EC I/O 62H/66H routine (HAL)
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
#define DEBUG_EC6266                FALSE
#define DEBUG_SCIEVT                FALSE
#define DEBUG_DISABLE_SCIEVT        FALSE

/* Command to detect the Vendor ID of the PMIC */
#define EC_C_GET_PMIC_VENDOR_ID     0x1B

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC6266)
	#define EC6266_RamDebug(x)          RamDebug(x)
#else
	#define EC6266_RamDebug(x)          {}
#endif

#if (DEBUG_SCIEVT)
	#define SCIEVT_RamDebug(x)          RamDebug(x)
#else
	#define SCIEVT_RamDebug(x)          {}
#endif

#ifdef UART_DEBUG
/*
 * UART Message : Q-Event value
 */
void TxMsg_QEvent(UINT8 sci_number)
{
	if (IS_MASK_SET(u8Uart_Msg_IO_Flag,Msg_QEvt))
	{
		static const char msgEvent[] = "QEvent 0x%x \n\r ";
		my_print2(0, msgEvent, (unsigned int)sci_number);
	}
}
#endif

void Hook_AA_MsUuidF34(void);

/**
 * @brief Hook function for handling ACPI commands.
 *
 * This function executes specific ACPI-related commands based on the
 * defined support macros. It provides hooks for SMBus and Selector
 * commands if the corresponding features are enabled.
 *
 * @note The behavior of this function depends on the following macros:
 *       - ACPI_SMBUS_SUPPORT: If defined, the function will call `OSSMbusCmd()`
 *         to handle ACPI SMBus commands.
 *       - ACPI_SMSELECTOR: If defined, the function will call `ECSelectorComd()`
 *         to handle ACPI Selector commands.
 */
void Hook_ACPICommand(void)
{
#if (ACPI_SMBUS_SUPPORT)
	OSSMbusCmd();      				/* ACPI SMBus command */
#endif
#if (ACPI_SMSELECTOR)
	ECSelectorComd();   			/* Selector command */
#endif
}

/**
 * @brief Generates an ACPI interrupt.
 *
 * This function triggers an ACPI interrupt by calling the ACPI_Gen_Int function
 * with the QEVENT_SCI event. It is typically used to signal system events to
 * the ACPI subsystem.
 *
 * @note Ensure that the ACPI subsystem is properly initialized before calling
 * this function to avoid unexpected behavior.
 */
void OEM_ACPI_Gen_Int(void)
{
	ACPI_Gen_Int(QEVENT_SCI);
}

/**
 * @brief Resets the SCI (System Control Interrupt) event indices and clears the SCI event status.
 *
 * This function resets the input and output indices for the SCI event queue to 0.
 * If ACPI_QEVENT_PEND is defined, it also resets the indices for the PD_SCI event queue.
 * Additionally, it clears the SCI event status bit in the PM1STS register and
 * resets the ECCheckBurstMode flag to 0.
 *
 * @note This function is typically used to reinitialize the SCI event handling mechanism.
 */
void ResetSCIEvent(void)
{
	uEC_QEvent.SCI_Event_In_Index = 0;
	uEC_QEvent.SCI_Event_Out_Index = 0;
#if (ACPI_QEVENT_PEND)
	uEC_QEvent.PD_SCI_Event_In_Index = 0;
	uEC_QEvent.PD_SCI_Event_Out_Index = 0;
#endif
	CLEAR_MASK(PM1STS, SCIEVT);
	ECCheckBurstMode = 0;
}

/**
 * @brief Resets the System Management Interrupt (SMI) event.
 *
 * This function is intended to handle the reset of any SMI-related events.
 * Currently, the implementation is empty and may need to be filled in
 * with the appropriate logic based on the system's requirements.
 *
 * @note Ensure that this function is updated with the necessary code
 *       to properly reset SMI events when integrating into the system.
 */
void ResetSMIEvent(void)
{
}

/**
 * @brief Handles the Embedded Controller (EC) Queue Event (QEvent) for ACPI.
 *
 * This function processes an EC QEvent based on the specified SCI number and mode.
 * It manages the event buffer, handles pending events, and generates ACPI interrupts.
 *
 * @param sci_number The SCI (System Control Interrupt) number associated with the event.
 * @param sci_mode The mode of the SCI event. Possible values include:
 *                 - SCIMODE_NORMAL: Normal mode for handling events.
 *                 - SCIMODE_PENDING: Pending mode for handling events.
 *                 - SCIMODE_FORCE: Force mode for handling events.
 *
 * @note The function behavior is controlled by the following compile-time macros:
 *       - ACPI_EC_QEVENT: Enables or disables EC QEvent handling.
 *       - ACPI_QEVENT_PEND: Enables or disables handling of pending QEvents.
 *       - UART_DEBUG: Enables debug message transmission via UART.
 *
 * @details
 * - If the SCI mode is not SCIMODE_FORCE and the ACPI OS flag is not set, the function exits early.
 * - For SCIMODE_NORMAL or SCIMODE_PENDING, the function checks for pending events and processes them.
 * - The SCI event is added to the event buffer, and the input index is updated unless the buffer is full.
 * - The SCIEVT flag in PM1STS is set to indicate an SCI event.
 * - If SCIMODE_FORCE is used, the function ensures the ACPI OS flag is set before proceeding.
 * - If UART_DEBUG is enabled, a debug message is transmitted for the event.
 * - Finally, an ACPI interrupt is generated for the QEvent.
 *
 * @return None.
 */
void ECQEvent(UINT8 sci_number, UINT8 sci_mode)
{
#if (ACPI_EC_QEVENT)

	if (sci_mode != SCIMODE_FORCE)
	{
		if (IS_MASK_CLEAR(u8SYS_MISC1,acpi_os))
		{
			return;
		}
	}

#endif
#if (ACPI_QEVENT_PEND)

	if ((sci_mode == SCIMODE_NORMAL)||(sci_mode == SCIMODE_PENDING))
	{
		if (sci_mode == SCIMODE_NORMAL)
		{
			if (uEC_QEvent.PD_SCI_Event_In_Index != uEC_QEvent.PD_SCI_Event_Out_Index)
			{
				PendingECQEvent(sci_number);
				return;
			}
		}

		if (IS_MASK_SET(PM1STS, P_IBF) || IS_MASK_SET(KBHISR, IBF))
		{
			if (sci_mode == SCIMODE_PENDING)
			{
				if (uEC_QEvent.PD_SCI_Event_Out_Index==0x00)
				{
					uEC_QEvent.PD_SCI_Event_Out_Index = PENDING_BUFFER-1;
				}
				else
				{
					uEC_QEvent.PD_SCI_Event_Out_Index--;
				}
			}
			else
			{
				PendingECQEvent(sci_number);
			}

			return;
		}
	}

#endif
	/* Get the input index. */
	ITempB05 = uEC_QEvent.SCI_Event_In_Index;
	/* Put the SCI number in the buffer. */
	uEC_QEvent.SCI_Event_Buffer[ITempB05] = sci_number;
	/* Increment the index. */
	ITempB05++;

	if (ITempB05 >= EVENT_BUFFER_SIZE)
	{
		ITempB05 = 0;
	}

	/* If the buffer is not full, update the input index. */
	if (ITempB05 != uEC_QEvent.SCI_Event_Out_Index)
	{
		uEC_QEvent.SCI_Event_In_Index = ITempB05;
	}

	SET_MASK(PM1STS,SCIEVT);
#if (ACPI_EC_QEVENT)

	if (sci_mode == SCIMODE_FORCE)
	{
		if (IS_MASK_CLEAR(u8SYS_MISC1,acpi_os))
		{
			return;
		}
	}

#endif
#ifdef UART_DEBUG
	TxMsg_QEvent(sci_number);
#endif
	ACPI_Gen_Int(QEVENT_SCI);
}

/**
 * @brief Handles the pending Embedded Controller (EC) SCI (System Control Interrupt) event.
 *
 * This function queues the given SCI number into a circular buffer for processing.
 * It ensures that the buffer does not overflow by checking the input and output indices.
 *
 * @param sci_number The SCI number to be queued in the buffer.
 *
 * @note This function is only compiled and executed if ACPI_QEVENT_PEND is defined.
 *
 * Buffer Behavior:
 * - The SCI number is stored at the current input index of the buffer.
 * - The input index is incremented and wraps around if it reaches the buffer's maximum size (PENDING_BUFFER).
 * - The input index is updated only if it does not match the output index, ensuring the buffer is not full.
 */
void PendingECQEvent(UINT8 sci_number)
{
#if (ACPI_QEVENT_PEND)
	UINT8 u8_index;
	/* Get the input u8_index. */
	u8_index = uEC_QEvent.PD_SCI_Event_In_Index;
	/* Put the SCI number in the buffer. */
	uEC_QEvent.PD_SCI_Event_Buffer[u8_index] = sci_number;
	/* Increment the u8_index. */
	u8_index++;

	if (u8_index >= PENDING_BUFFER)
	{
		u8_index = 0;
	}

	/* If the buffer is not full, update the input u8_index. */
	if (u8_index != uEC_QEvent.PD_SCI_Event_Out_Index)
	{
		uEC_QEvent.PD_SCI_Event_In_Index = u8_index;
	}

#endif
}

/**
 * @brief Retrieves and processes a pending EC (Embedded Controller) QEvent.
 *
 * This function checks if there is a pending SCI (System Control Interrupt) event
 * in the EC QEvent buffer. If a pending event is found, it retrieves the event,
 * updates the buffer index, and processes the event using the ECQEvent function.
 *
 * when host command 0x84 to access EC Q-event from event queue and send Q-event
 * to host.
 *
 * @note This function is only compiled and executed if the macro `ACPI_QEVENT_PEND` is defined.
 *
 * @details
 * - The function first checks if the `acpi_os` flag is set in `u8SYS_MISC1` and
 *   if there is a pending event in the EC QEvent buffer (i.e., the `Out_Index` is
 *   not equal to the `In_Index`).
 * - If a pending event exists:
 *   - The event is retrieved from the buffer using the `Out_Index`.
 *   - The `Out_Index` is incremented, and if it exceeds the buffer size (`PENDING_BUFFER`),
 *     it wraps around to 0.
 *   - The event is processed by calling the `ECQEvent` function with the event number
 *     and the `SCIMODE_PENDING` mode.
 *
 * @param None
 * @return None
 */
void Get_PendingECQEvent(void)
{
#if (ACPI_QEVENT_PEND)
	UINT8 sci_number;

	if (IS_MASK_SET(u8SYS_MISC1,acpi_os)
			&& (uEC_QEvent.PD_SCI_Event_Out_Index != uEC_QEvent.PD_SCI_Event_In_Index))
	{
		sci_number = uEC_QEvent.PD_SCI_Event_Buffer[uEC_QEvent.PD_SCI_Event_Out_Index];
		uEC_QEvent.PD_SCI_Event_Out_Index++;

		if (uEC_QEvent.PD_SCI_Event_Out_Index >= PENDING_BUFFER)
		{
			uEC_QEvent.PD_SCI_Event_Out_Index = 0;
		}

		ECQEvent(sci_number, SCIMODE_PENDING);
	}

#endif
}

/**
 * @brief Reads a value from the EC (Embedded Controller) RAM space at the specified map index.
 *
 * This function calculates the address in the EC RAM space by adding the given map index
 * to the base address (ECRAM). It optionally logs debug messages if the debug flag is set.
 *
 * @param MapIndex The index in the EC RAM space to read from.
 *
 * @return The value read from the EC RAM space at the specified map index.
 *
 * @note If the debug flag `u8Display_Debug_Message` has the `EC_62_66` bit set, the function
 *       logs the map index and the value read from the EC RAM space using the `Write_Message_Buffer` function.
 */
UINT8 Hook_ReadMapECSpace(UINT8 MapIndex)
{
	Tmp_XPntr=(UINT8 *)(ECRAM+MapIndex);

	if (IS_MASK_SET(u8Display_Debug_Message,EC_62_66))
	{
		Write_Message_Buffer(Read_ECRAM_I,MapIndex);
		Write_Message_Buffer(Read_ECRAM_D,*Tmp_XPntr);
	}

	return (*Tmp_XPntr);
}

/*
 * Do hook function when write EC ram Space
 */
const sECRamSS  asECRamSS[] =
{
	{&u8SYS_ERR_LED,            	Hook_6A_SystemErrorLEDPattern   },
	{&u8PEAKSHIFT_DATA_INDEX,  		Hook_DA_PeakShiftData          	},
	{&u8BIOS_CMD,             		Hook_E5_DisablePowerButton      },

#if (EC_HP_WMI07_SUPPORT && BAT_CHARGER_SUPPORT)
	{&u8BAT1_INFO_CMD,         		Hook_AB_Bat1Information         },
#endif

	{&u8KB_ID,                 		Hook_Setup_Scanner_Pntr         },
	{&u8SYS_MISC5,             		Hook_A1_CpuType                 },
	{&u8THERMAL_MODE,          		Hook_95_ThermalMode             },
	{&u8SYS_MISC4,           		Hook_A7_MultiSku               	},
	{&u8MCPP_WA,               		Hook_A8_McppWA               	},
	{&u8HP_WMI0,              		Hook_AA_MsUuidF34               },
	{&u8BIOS_OPTION_MODE,      		Hook_F9_BIOSMode               	},
	{&u8MISC_FLAG1,					Hook_EC_OGHFullFanMode          },
	{&u8SUITABLE_ADAPTER_ID,		Hook_EA_HpAdapterId             },
	{&u8DEVICE_FLAG1,          		Hook_F2_DeviceControl           },
	{&u8PLATFORM_MISC,        		Hook_50_PlatformControl         },
	{&u8SYS_MISC2,            		Hook_68_PDHiResMode             },
	{&u8SYS_MISC1,         			Hook_43_GPUControl              },
	{&u8DEVICE_FLAG2,         		Hook_4D_DevControl              },
	{&u8BIOS_KBLED_TIMEOUT,			Hook_AE_KBLEDTimeout            },
	{&u8CPU_ID,           			Hook_53_CPUId               	},
	{&u8GPU_ID,           			Hook_54_GPUId               	},
	{&u8FAN_FLAG,           		Hook_9F_AlertMsg                },
	{&u8HOST_CS_FLAG,           	Hook_CA_MsUuidF56               },
#if (NVIDIA_DB20_SUPPORT)
#if (PLATFORM_ID == AMD_PLATFORM)
	{&u8WMI_NV_SPL,           		Hook_29_PL1_SPL                 },
	{&u8WMI_NV_sPPT,           		Hook_2A_PL2_sPPT                },
	{&u8WMI_NV_fPPT,           		Hook_2B_PL4_fPPT                },
#else
	{&u8WMI_NV_PL1,           		Hook_29_PL1_SPL                 },
	{&u8WMI_NV_PL2,           		Hook_2A_PL2_sPPT                },
	{&u8WMI_NV_PL4,           		Hook_2B_PL4_fPPT                },
	{&u8NV_Status,					Hook_56_NV_Status				},
#endif
#endif
#if (HP_GAMING_MODEL)
#if (PLATFORM_ID == AMD_PLATFORM)
	{&u8WMI_OGH_SPL,           		Hook_37_PL1_SPL                 },
	{&u8WMI_OGH_sPPT,           	Hook_38_PL2_sPPT                },
	{&u8WMI_OGH_fPPT,           	Hook_39_PL4_fPPT                },
#else
	{&u8WMI_OGH_PL1,           		Hook_37_PL1_SPL                 },
	{&u8WMI_OGH_PL2,           		Hook_38_PL2_sPPT                },
	{&u8WMI_OGH_PL4,           		Hook_39_PL4_fPPT                },
#endif
#endif
	{&u8OGH_GPU_DX_STATE,			Hook_90_OGH_GPU_Dx				},
#if (HP_SW_FAN_SUPPORT)
	{&u8SET_FAN1_PWM,				Hook_34_CPUFanRPM				},
	{&u8SET_FAN2_PWM,				Hook_35_GPUFanRPM				},
#endif
#ifdef HP_LID_AUTO_WAKE_24C2
	{&u8SYSTEM_STATUS,           	Hook_5D_LidAutoResume           },
#endif
#if (HP_BAT_CARE_SUPPORT)
	{&u8OGH_STATUS,					Hook_51_HP_BHM					},
#endif
#if (SUPPORT_DDS_PANEL)
	{&u8DEVICE_FLAG,				Hook_F0_DDS_Mode				},
	{&u8BIOS_DDS_PWM,				Hook_B8_DDS_PWM 				},
#endif
#ifdef SUP_FA_LED_TEST_WA
	{&u8FACTORY_LED_TEST1,			Hook_C7_LED_TEST				},
#endif
};

/**
 * @brief Executes a special function associated with a specific EC RAM address.
 *
 * This function iterates through the `asECRamSS` array to find a matching
 * address with the provided pointer `xdptr`. If a match is found, the
 * corresponding hook function is executed. To protect ECRAM when host to access.
 *
 * @param xdptr Pointer to the EC RAM address to be checked.
 *
 * @note The `asECRamSS` array is expected to contain structures with an
 *       `addr` field (pointer to an EC RAM address) and a `hookfunc` field
 *       (function pointer to the associated special function).
 */
void WriteECRamSpecialFunc(UINT8 *xdptr)
{
	UINT8 u8_index;
	u8_index = 0x00;

	while (u8_index < (sizeof(asECRamSS) / sizeof(sECRamSS)))
	{
		if (xdptr == asECRamSS[u8_index].addr)
		{
			(asECRamSS[u8_index].hookfunc)();
			break;
		}

		u8_index++;
	}
}

/*
 * EC RAM protect list.
 * (1) 0x58			- "u8CPU_TEMP"
 * (2) 0x69 bit0	- "BAT_OTP"				BIT0	// 1: Battery over temperature 65'C
 *	   0x69 bit1	- "BAT_SHIP"			BIT1	// 1: BAT_SHIP command send done.
 *	   0x69 bit2	- "BAT_CSP_SCU_EN"		BIT2	// 1: Battery CSP mode enable flag (F10 SCU item - Adaptive Battery Optimizer)
 *	   0x69 bit3	- "BAT_LTemp"			BIT3	// 1: BATTERY LOW TEMPERATURE
 *	   0x69 bit4	- "BAT_CT_LABEL"		BIT4	// 1: HP CT_Level, 0: none HP
 *	   0x69 bit5	- "BAT_MANUFACTURE_NAME"BIT5	// 1: HP manufacture name 0: none HP
 *     0x69 bit6	- "BAT_TYPE_Valid		BIT6	// 1: for battery type valid"
 * (3) 0xFA~ 0xFF	- "EC_Ver_Ram_Buf"
 */
const UINT8 ECSpace_Write_Protect_Table[192]=
{
	/* 0    1    2    3    4    5    6    7    8    9    A    B    C    D    E    F */
	0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,	/* 0x40 */
	0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x00,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,	/* 0x50 */
	0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x80,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,	/* 0x60 */
	0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,	/* 0x70 */
	0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,	/* 0x80 */
	0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,	/* 0x90 */
	0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,	/* 0xA0 */
	0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,	/* 0xB0 */
	0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,	/* 0xC0 */
	0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,	/* 0xD0 */
	0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,	/* 0xE0 */
	0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x00,0x00,0x00,0x00,0x00,0x00,	/* 0xF0 */
};

/**
 * @brief Writes data to the EC (Embedded Controller) RAM space with optional write protection and hooks.
 *
 * This function writes a byte of data to a specified index in the EC RAM space. It considers write-protection
 * rules defined in the `ECSpace_Write_Protect_Table` for indices >= 0x40. If write protection is enabled for
 * the specified index, the function performs a bitwise operation to merge the new data with the existing data
 * according to the protection mask. Additionally, debug messages and special hooks can be triggered based on
 * configuration.
 *
 * @param MapIndex The index in the EC RAM space to write to. Indices >= 0x40 are subject to write protection.
 * @param data1 The data byte to write to the specified EC RAM index.
 *
 * @note
 * - If `MapIndex` is >= 0x40, the function checks the `ECSpace_Write_Protect_Table` to determine if the index
 *   is write-protected. If write-protected, only bits allowed by the protection mask are updated.
 * - Debug messages are written to the message buffer if the `u8Display_Debug_Message` flag is set for `EC_62_66`.
 * - If `EC_ACPI_WR_HOOK_SUPPORT` is enabled, a special function hook (`WriteECRamSpecialFunc`) is called after
 *   writing to the EC RAM.
 */
void Hook_WriteMapECSpace(UINT8 MapIndex, UINT8 data1)
{
	UINT8 u8_temp1;
	UINT8 u8_temp2;
	Tmp_XPntr=(UINT8 *)(ECRAM+MapIndex);

	if (MapIndex >= 0x40)
	{
		if (ECSpace_Write_Protect_Table[(MapIndex  -0x40)] == 0xff)
		{
			*Tmp_XPntr = data1;
		}
		else
		{
			u8_temp1 = (ECSpace_Write_Protect_Table[(MapIndex-0x40)] & (data1));
			u8_temp2 = (~ECSpace_Write_Protect_Table[(MapIndex-0x40)] & (*Tmp_XPntr));
			*Tmp_XPntr = (u8_temp1 | u8_temp2);
		}
	}
	else
	{
		*Tmp_XPntr = data1;
	}

	if (IS_MASK_SET(u8Display_Debug_Message,EC_62_66))
	{
		Write_Message_Buffer(Write_ECRAM_I, MapIndex);
		Write_Message_Buffer(Write_ECRAM_D, data1);
	}

#if (EC_ACPI_WR_HOOK_SUPPORT)
	WriteECRamSpecialFunc(Tmp_XPntr);
#endif
}

#if (ACPI_SMBUS_SUPPORT)
/**
 * @brief A dummy function that returns a fixed value.
 *
 * This function is a placeholder and always returns the value 0x01.
 *
 * @return UINT8 The fixed value 0x01.
 */
UINT8 DummyReadFunction(void)
{
	return 0x01;
}

/*
 * process ACPI SMBus command, ACPI response to writes to SMBus Protocol
 * register and EC send SMBus command to device and get reponse from
 * device. Alert event to APCI OS to get response.
 */
const FUNCT_PTR_B_V vOSSMbusComd_table[16] =
{
	/* the low nibble of SMB_PRTC  */
	DummyReadFunction,      	/* 0x00 */
	DummyReadFunction,      	/* 0x01 */
	DummyReadFunction,      	/* 0x02-Write Quick Command */
	DummyReadFunction,      	/* 0x03-Read Quick Command */
	vOSSMbusSByte,      		/* 0x04-Send Byte */
	vOSSMbusCByte,      		/* 0x05-Receive Byte */
	vOSSMbusWByte,      		/* 0x06-Write Byte */
	vOSSMbusRByte,      		/* 0x07-Read Byte */
	vOSSMbusWWord,      		/* 0x08-Write Word */
	vOSSMbusRWord,      		/* 0x09-Read Word */
	vOSSMbusWBlcok,     		/* 0x0A-Write Block */
	vOSSMbusRBlcok,     		/* 0x0B-Read Block */
	DummyReadFunction,      	/* 0x0C-Process Call */
	DummyReadFunction,      	/* 0x0D-Write Block-Read Block Process Call */
	DummyReadFunction,      	/* 0x0E */
	DummyReadFunction       	/* 0x0F */
};

/**
 * @brief Handles the SMBus command processing for the ACPI EC (Embedded Controller).
 *
 * This function processes SMBus commands based on the SMB_PRTC register value. It determines
 * the SMBus channel, clears the SMBus status, and executes the appropriate SMBus command
 * handler from the command table. The function supports both PCU utility mode and ACPI mode.
 *
 * @details
 * - If the SMB_PRTC register is non-zero, the function processes the SMBus command.
 * - In PCU utility mode:
 *   - Retries the SMBus command up to 5 times if it fails.
 *   - Updates the SMBus status and byte count upon success or failure.
 *   - Triggers a power management event if the SMBus channel is 0.
 * - In ACPI mode:
 *   - Executes the SMBus command once.
 *   - Updates the SMBus status and byte count upon success or failure.
 *   - Triggers a power management event if the SMBus channel is 0.
 * - Clears the SMB_PRTC register after processing the command.
 *
 * @note The function uses the `vOSSMbusComd_table` to look up and execute the appropriate
 *       SMBus command handler based on the SMB_PRTC value.
 *
 * @param None
 * @return None
 */
void OSSMbusCmd(void)
{
	UINT8 u8_retry;
	UINT8 u8_prtc;

	if (uACPI_EC_SMBus.SMB_PRTC != 0x00)
	{
		EC6266_RamDebug(uACPI_EC_SMBus.SMB_PRTC);
		EC6266_RamDebug(uACPI_EC_SMBus.SMB_STS);
		EC6266_RamDebug(uACPI_EC_SMBus.SMB_ADDR);
		EC6266_RamDebug(uACPI_EC_SMBus.SMB_CMD);
		u8_prtc = uACPI_EC_SMBus.SMB_PRTC;
		uACPI_EC_SMBus.SMB_Channel = u8_prtc >> 6;
		uACPI_EC_SMBus.SMB_STS = 0x00;
		uACPI_EC_SMBus.SMB_PRTC &= 0x0F;

		if (IS_MASK_CLEAR(u8SYS_MISC1,acpi_os))
		{
			/* For PCU utiltiy */
			for (u8_retry=0x00; u8_retry<5; u8_retry++)
			{
				/* Re-try 5 times */
				if ((vOSSMbusComd_table[uACPI_EC_SMBus.SMB_PRTC])())
				{
					uACPI_EC_SMBus.SMB_BCNT = u8SMbus_Byte_Count;
					uACPI_EC_SMBus.SMB_STS = 0x80;

					if (uACPI_EC_SMBus.SMB_Channel==0x00)
					{
						ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_FORCE);
					}

					break;
				}
				else
				{
					uACPI_EC_SMBus.SMB_STS = 0x5A;

					if (uACPI_EC_SMBus.SMB_Channel==0x00)
					{
						ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_FORCE);
					}
				}
			}

			uACPI_EC_SMBus.SMB_PRTC = 0x00;
		}
		else
		{
			/* For ACPI mode */
			if ((vOSSMbusComd_table[uACPI_EC_SMBus.SMB_PRTC])())
			{
				uACPI_EC_SMBus.SMB_BCNT = u8SMbus_Byte_Count;
				uACPI_EC_SMBus.SMB_STS = 0x80;
			}
			else
			{
				uACPI_EC_SMBus.SMB_STS = 0x5A;
			}

			uACPI_EC_SMBus.SMB_PRTC = 0x00;

			if (uACPI_EC_SMBus.SMB_Channel==0x00)
			{
				ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_ACPI_SMBUS);
			}
		}
	}
}

/**
 * @brief Writes a block of data to an SMBus device.
 *
 * This function utilizes the `bWSMBusBlock` function to perform a block write
 * operation on the SMBus. It uses the SMBus channel, address, command, data,
 * and byte count specified in the `uACPI_EC_SMBus` structure.
 *
 * @return UINT8
 *         Returns the result of the `bWSMBusBlock` function, which typically
 *         indicates success or failure of the SMBus operation.
 *
 * @note Ensure that the `uACPI_EC_SMBus` structure is properly initialized
 *       before calling this function.
 */
UINT8 vOSSMbusWBlcok(void)
{
	return (bWSMBusBlock(uACPI_EC_SMBus.SMB_Channel, SMbusWBK, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_CMD, uACPI_EC_SMBus.SMB_DATA, uACPI_EC_SMBus.SMB_BCNT, 0));
}

/**
 * @brief Performs an SMBus block read operation using the specified parameters.
 *
 * This function utilizes the `bRSMBusBlock` function to execute an SMBus block
 * read operation. It retrieves data from the SMBus device specified by the
 * `uACPI_EC_SMBus` structure.
 *
 * @return UINT8 Returns the result of the SMBus block read operation.
 *
 * The function uses the following parameters from the `uACPI_EC_SMBus` structure:
 * - `SMB_Channel`: The SMBus channel to be used for the operation.
 * - `SMB_ADDR`: The SMBus address of the target device.
 * - `SMB_CMD`: The command or register to be accessed on the target device.
 * - `SMB_DATA`: A buffer to store the data read from the SMBus device.
 * - The last parameter is set to 0, indicating no additional flags or options.
 */
UINT8 vOSSMbusRBlcok(void)
{
	return (bRSMBusBlock(uACPI_EC_SMBus.SMB_Channel, SMbusRBK, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_CMD, uACPI_EC_SMBus.SMB_DATA, 0));
}

/**
 * @brief Reads a single byte from the SMBus using the specified parameters.
 *
 * This function performs an SMBus read operation using the parameters defined
 * in the `uACPI_EC_SMBus` structure. It reads a single byte from the specified
 * SMBus channel, address, and command.
 *
 * @return The byte read from the SMBus.
 */
UINT8 vOSSMbusRByte(void)
{
	return (bRWSMBus(uACPI_EC_SMBus.SMB_Channel, SMbusRB, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_CMD, uACPI_EC_SMBus.SMB_DATA, 0));
}

/**
 * @brief Reads a word from the SMBus using the specified parameters.
 *
 * This function performs an SMBus read operation using the parameters
 * defined in the `uACPI_EC_SMBus` structure. It returns the result of
 * the read operation as an 8-bit unsigned integer.
 *
 * @return UINT8 The result of the SMBus read operation.
 */
UINT8 vOSSMbusRWord(void)
{
	return (bRWSMBus(uACPI_EC_SMBus.SMB_Channel, SMbusRW, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_CMD, uACPI_EC_SMBus.SMB_DATA, 0));
}

/**
 * @brief Writes a single byte to a device on the SMBus.
 *
 * This function performs an SMBus write operation using the specified
 * SMBus channel, address, command, and data. It utilizes the `bRWSMBus`
 * function to execute the write operation.
 *
 * @return UINT8
 * Returns the result of the SMBus write operation. Typically, this
 * indicates success or failure of the operation.
 *
 * @note The function relies on the `uACPI_EC_SMBus` structure to provide
 * the SMBus channel, address, command, and data for the operation.
 */
UINT8 vOSSMbusWByte(void)
{
	return (bRWSMBus(uACPI_EC_SMBus.SMB_Channel, SMbusWB, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_CMD, uACPI_EC_SMBus.SMB_DATA, 0));
}

/**
 * @brief Writes a word to the SMBus using the specified parameters.
 *
 * This function performs an SMBus write word operation using the parameters
 * defined in the `uACPI_EC_SMBus` structure. It utilizes the `bRWSMBus` function
 * to execute the operation.
 *
 * @return UINT8
 * Returns the result of the SMBus write word operation. The return value
 * typically indicates the success or failure of the operation.
 *
 * @note Ensure that the `uACPI_EC_SMBus` structure is properly initialized
 * before calling this function.
 */
UINT8 vOSSMbusWWord(void)
{
	return (bRWSMBus(uACPI_EC_SMBus.SMB_Channel, SMbusWW, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_CMD, uACPI_EC_SMBus.SMB_DATA, 0));
}

/**
 * @brief Sends a single byte over the SMBus using the specified channel, address, and data.
 *
 * This function utilizes the SMBus interface to send a single byte of data.
 * The SMBus channel, address, and data are specified in the `uACPI_EC_SMBus` structure.
 *
 * @return UINT8
 *         The result of the SMBus send operation, typically indicating success or failure.
 */
UINT8 vOSSMbusSByte(void)
{
	return (bSMBusSendByte(uACPI_EC_SMBus.SMB_Channel, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_DATA[0]));
}

/**
 * @brief Receives a single byte of data from the SMBus.
 *
 * This function utilizes the SMBus protocol to receive a single byte of data
 * from a specified SMBus channel, address, and data register. It wraps the
 * `bSMBusReceiveByte` function with predefined parameters from the
 * `uACPI_EC_SMBus` structure.
 *
 * @return UINT8 The byte of data received from the SMBus.
 */
UINT8 vOSSMbusCByte(void)
{
	return (bSMBusReceiveByte(uACPI_EC_SMBus.SMB_Channel, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_DATA));
}

/**
 * @brief A dummy function with no implementation.
 *
 * This function is a placeholder and does not perform any operations.
 * It can be used as a stub or for testing purposes.
 */
void DummyFunction(void)
{
}
#endif

#if (ACPI_SMSELECTOR)
/*
 * process ACPI smart selector command, ACPI OS get system power status in entry
 * ACPI OS and power source state changed.
 */
const FUNCT_PTR_V_V  ECSelectorComd_table[16] =
{
	/* the low nibble of SMB_PRTC */
	DummyFunction,          	/* 0x00 */
	DummyFunction,          	/* 0x01 */
	WritePCUCmd,            	/* 0x02 */
	ReadPCUCmd,             	/* 0x03 */
	WritePCUCmd,            	/* 0x04 */
	ReadPCUCmd,             	/* 0x05 */
	WritePCUCmd,            	/* 0x06 */
	ReadPCUCmd,             	/* 0x07 */
	WritePCUCmd,            	/* 0x08 */
	ReadPCUCmd,             	/* 0x09 */
	WritePCUCmd,            	/* 0x0A */
	ReadPCUCmd,             	/* 0x0B */
	WritePCUCmd,            	/* 0x0C */
	WritePCUCmd,            	/* 0x0D */
	DummyFunction,          	/* 0x0E */
	DummyFunction           	/* 0x0F */
};

/**
 * @brief Executes a command based on the SMBus protocol and updates the EC state.
 *
 * This function checks the SMBus protocol and address conditions, processes the
 * corresponding command from the ECSelectorComd_table, and updates the SMBus
 * status and protocol registers. It also triggers a power management event.
 *
 * @details
 * - The function first verifies that the SMBus protocol (SMB_PRTC) is non-zero
 *   and the SMBus address (SMB_ADDR) matches the expected value (0x14).
 * - If the conditions are met:
 *   - Clears the SMBus status (SMB_STS) register.
 *   - Masks the SMBus protocol (SMB_PRTC) register to retain only the lower 4 bits.
 *   - Executes the corresponding function from the ECSelectorComd_table based on
 *     the SMBus protocol value.
 *   - Sets the SMBus status (SMB_STS) register to indicate completion.
 *   - Resets the SMBus protocol (SMB_PRTC) register to 0.
 *   - Triggers a power management event using ECQEvent with the Q_POWER_MANAGEMENT
 *     event and SCIMODE_FORCE mode.
 *
 * @note This function assumes that the ECSelectorComd_table is properly initialized
 *       and that the SMBus protocol and address values are valid.
 */
void ECSelectorComd(void)
{
	if ((uACPI_EC_SMBus.SMB_PRTC != 0x00)&&(uACPI_EC_SMBus.SMB_ADDR == 0x14))
	{
		uACPI_EC_SMBus.SMB_STS &= 0x00;
		uACPI_EC_SMBus.SMB_PRTC &= 0x0F;
		(ECSelectorComd_table[uACPI_EC_SMBus.SMB_PRTC])();
		uACPI_EC_SMBus.SMB_STS |= 0x80;
		uACPI_EC_SMBus.SMB_PRTC = 0x00;
		ECQEvent(Q_POWER_MANAGEMENT, SCIMODE_FORCE);
	}
}

/*
 * Read command of ACPI Smart selector
 */
const FUNCT_PTR_V_V  ReadPCUComd_table[6] =
{
	DummyFunction,          	/* 0x00 */
	ReadPCUCmd01_GSSS,      	/* 0x01 get smart selector state */
	DummyFunction,          	/* 0x02 get selector preset data */
	DummyFunction,          	/* 0x03 */
	DummyFunction,          	/* 0x04 get selector information */
	DummyFunction,          	/* 0x05 */
};

/**
 * @brief Reads and executes a PCU command based on the SMBus command value.
 *
 * This function checks if the SMBus command value (`uACPI_EC_SMBus.SMB_CMD`)
 * is less than 0x06. If the condition is met, it retrieves and executes the
 * corresponding function from the `ReadPCUComd_table` array.
 *
 * @note Ensure that the `ReadPCUComd_table` array is properly initialized
 *       and contains valid function pointers for the expected command values.
 */
void ReadPCUCmd(void)
{
	if (uACPI_EC_SMBus.SMB_CMD<0x06)
	{
		(ReadPCUComd_table[uACPI_EC_SMBus.SMB_CMD])();
	}
}


/**
 * @brief Reads the PCU Command 01 for the GSSS (Generic Smart Selector State).
 *
 * This function is intended to acknowledge the status of the smart selector
 * to the host. The implementation appears to be commented out, but it would
 * typically involve retrieving the selector state and setting the appropriate
 * SMBus (System Management Bus) data registers.
 *
 * Note:
 * - The function currently contains commented-out code for retrieving the
 *   selector state and setting SMBus data registers.
 * - Ensure proper implementation if this function is to be used.
 */
void ReadPCUCmd01_GSSS(void)
{
	/* acknowledge the state of smart selector to host */
	//GetSelectorState();
	//SMB_BCNT = 0x02;
	//SMB_DATA = SELECTOR_STATE1;
	//SMB_DATA1 = SELECTOR_STATE2;
}


/**
 * @brief (command 22H) Resets the system by executing specific commands and setting flags.
 *
 * This function performs the following actions:
 * 1. Sends an acknowledgment for the selector command.
 * 2. Triggers a transition from S0 to S5 state with specific parameters.
 * 3. Updates a specific location in BRAM with a predefined value.
 * 4. Sets the watchdog timer reset flag.
 *
 * @note This function is specific to the OEM ACPI implementation and interacts
 *       with hardware-level components.
 */
void WPCmd22_Reset(void)
{
	AcknowledgeSmartSelectorWrite();
	Oem_RequestTriggerS0S5(SC_SelectorRSTCmd, TurnOffRVCC);
	BRAM[63]=0x55;
	u8EC_WDT_Reset = 1;
}

/**
 * @brief Handles the ACPI command 0x2E for enabling the learning mode of the main battery.
 *
 * This function processes the ACPI EC SMBus data and enables the learning mode
 * of the main battery based on the value of `SMB_DATA[0]`. It also acknowledges
 * the smart selector write operation after processing the command.
 *
 * @note The specific implementation for enabling the learning mode is not provided
 *       in this function and should be implemented where indicated.
 */
void WPCmd2E_AutoA(void)
{
	if (uACPI_EC_SMBus.SMB_DATA[0]==0x01)
	{
		/* enable learning mode of main battery */
	}
	else
	{
		/* enable learning mode of main battery */
	}

	AcknowledgeSmartSelectorWrite();
}


/**
 * @brief Handles the AutoB command (0x2F) for the second battery.
 *
 * This function processes the AutoB command by checking the value of the first byte
 * in the SMBus data buffer. Based on the value, it either enables or disables the
 * learning mode of the second battery. After processing the command, it acknowledges
 * the smart selector write operation.
 *
 * @note The function assumes that the SMBus data buffer is properly populated before
 *       this function is called.
 *
 * SMBus Data Interpretation:
 * - If `uACPI_EC_SMBus.SMB_DATA[0] == 0x01`: Enable learning mode of the second battery.
 * - Otherwise: Disable learning mode of the second battery.
 */
void WPCmd2F_AutoB(void)
{
	if (uACPI_EC_SMBus.SMB_DATA[0]==0x01)
	{
		/* enable learning mode of second battery */
	}
	else
	{
		/* disable learning mode of second battery */
	}

	AcknowledgeSmartSelectorWrite();
}

/*
 * Write command of smart selector. and most odm vendor add factory command
 * factory testing
 */
const FUNCT_PTR_V_V  WritePCUComd_table[16] =
{
	DummyFunction,         		/* 0x20 enter/exit STANDBY status */
	DummyFunction,         		/* 0x21	turn off host power */
	WPCmd22_Reset,     			/* 0x22 reset host */
	WritePCUCmd23_SMI,      	/* 0x23 enable/disable SMI */
	DummyFunction,         		/* 0x24 enable/disable deep discharge */
	DummyFunction,         		/* 0x25 */
	DummyFunction,          	/* 0x26 */
	DummyFunction,          	/* 0x27 enable/disable Ni-MH slow charge */
	DummyFunction,          	/* 0x28 */
	DummyFunction,          	/* 0x29 */
	DummyFunction,         		/* 0x2A set the threshold of S2RAM -> S2D */
	DummyFunction,         		/* 0x2B */
	DummyFunction,         		/* 0x2C */
	DummyFunction,         		/* 0x2D */
	WPCmd2E_AutoA,          	/* 0x2E do a learning cycle of main battery */
	WPCmd2F_AutoB           	/* 0x2F do a learning cycle of second battery */
};

/**
 * @brief Handles the execution of PCU (Platform Control Unit) commands based on the SMBus command value.
 *
 * This function checks the value of the SMB_CMD field in the uACPI_EC_SMBus structure and performs
 * the corresponding action:
 * - If the command is in the range 0x20 to 0x2F, it calls the appropriate function from the
 *   WritePCUComd_table array based on the command offset.
 * - If the command is 0x01, it calls the AcknowledgeSmartSelectorWrite function.
 * - If the command is 0x02, no action is performed (empty branch).
 *
 * @note The WritePCUComd_table array must be properly initialized with function pointers to handle
 *       commands in the range 0x20 to 0x2F.
 */
void WritePCUCmd(void)
{
	if ((0x20<=uACPI_EC_SMBus.SMB_CMD) &&(uACPI_EC_SMBus.SMB_CMD<=0x2F))
	{
		(WritePCUComd_table[(uACPI_EC_SMBus.SMB_CMD-0x20)])();
	}
	else if (uACPI_EC_SMBus.SMB_CMD==0x01)
	{
		AcknowledgeSmartSelectorWrite();
	}
	else if (uACPI_EC_SMBus.SMB_CMD==0x02)
	{
	}
}

/**
 * @brief Sends an SMI (System Management Interrupt) event to the host.
 *
 * This function triggers an SMI event to notify the host system. It also
 * acknowledges the smart selector write operation by calling the
 * AcknowledgeSmartSelectorWrite() function.
 *
 * @note Ensure that the system is prepared to handle the SMI event before
 *       invoking this function.
 */
void WritePCUCmd23_SMI(void)
{
	/* send SMI event to host */
	AcknowledgeSmartSelectorWrite();
}


/**
 * @brief Acknowledges a smart selector write operation by setting specific
 *        values in the ACPI EC SMBus structure.
 *
 * This function sets the following values in the uACPI_EC_SMBus structure:
 * - `SMB_DATA[0]` is set to 0xFA, indicating a specific acknowledgment value.
 * - `SMB_BCNT` is set to 0x01, specifying the byte count for the operation.
 * - `SMB_PRTC` is set to 0x00, indicating the protocol type.
 *
 * @note This function assumes that the uACPI_EC_SMBus structure is properly
 *       initialized and accessible.
 */
void AcknowledgeSmartSelectorWrite(void)
{
	uACPI_EC_SMBus.SMB_DATA[0] = 0xFA;
	uACPI_EC_SMBus.SMB_BCNT = 0x01;
	uACPI_EC_SMBus.SMB_PRTC = 0x00;
}
#endif


/**
 * @brief Executes the ACPI command 0x55.
 *
 * This function enables the scratch ROM by writing the value 0xFA to the PM1DO register.
 * It is typically used for ACPI-related operations in the system.
 *
 * @note Ensure that the PM1DO register is properly configured before calling this function.
 */
void ACPI_Cmd_55_EnableScratchRom(void)
{
	/* enable scratch rom */
	PM1DO=0xFA;
}

/**
 * @brief Handles the ACPI command for Out-Of-Box Experience (OOBE).
 *
 * This function sets the OOBE flag and manages the keyboard backlight behavior
 * during the OOBE process. Depending on the SKU ID and lighting control
 * configuration, it initializes the keyboard backlight and adjusts brightness
 * settings.
 *
 * @details
 * - Sets the OOBE-related flags (`oobe_kbled_status` and `oobe_status`).
 * - For HP Gaming Extended MCU keyboards, turns on the backlight if the SKU ID
 *   matches `PerKey`.
 * - For lighting control-enabled configurations:
 *   - Initializes the keyboard backlight for specific SKU IDs (`FourZone_RGB`
 *     or `OneZone_RGB`).
 *   - Sets the brightness level to 100 and updates related variables.
 * - Updates the keyboard LED status to full brightness and applies the PWM
 *   settings.
 *
 * @note This function is conditionally compiled based on the macros
 *       `LIGHTING_CONTROL`.
 */
void ACPI_Cmd_5B_OOBE(void)
{
	/*
	 * set OOBE flag when force on keyboard back light in OOBE!!
	 */
	SET_MASK(u8SYSTEM_FLAG1, oobe_kbled_status);
	SET_MASK(u8SYS_MODEL, oobe_status);
#ifdef SUP_FN_AUTO

	/* The Fn Key LED will be set to OFF when OOBE flag had been set. */
	if (IS_MASK_SET(u8SYS_MISC1, fn_switch_auto))
	{
#if (HP_GAMING_MODEL)
		CLEAR_MASK(u8SYS_MISC1, action_key_en);
#else
		SET_MASK(u8SYS_MISC1, action_key_en);
#endif
	}

#endif
#if ((LIGHTING_CONTROL) || (HP_4ZONE_ANIMATION_26C1))

	/* For OGH get KB brightness status */
	if ((u8SKU_ID == FourZone_RGB) || (u8SKU_ID == OneZone_RGB))
	{
		KBLedPowerInit();
		Set_Wmi_Brightness(100);
	}

#endif
	u8KBLed_Status = KBBL_FULL;
	u8KBLed_Status_Last = KBBL_FULL;
	Set_KBLED_PWM();
#if (HP_4ZONE_PWRON_ANIMATION) && (HP_25C2_RGB_KB_OOBE_ANIMATION)

	if (u8SKU_ID == FourZone_RGB)
	{
		if (IS_MASK_CLEAR(u8LEDSpecialMode, LedPwrOn_Animation))
		{
			u8LEDSpecialModeRunCnt = HP_4ZONE_PWRON_ANIMATION_TIMES;
			u8LEDSpecialMode = 0;
			SET_MASK(u8LEDSpecialMode, LedPwrOn_Animation);
		}

		u8LEDSpecialModeForce = TRUE;
	}

#endif
}

/*
 * Handle ACPI command 5X
 */
void Hook_Oem_5X_Command(UINT8 acpi_cmd)
{
	switch (acpi_cmd & 0x0F)
	{
	case 0x05 :
		ACPI_Cmd_55_EnableScratchRom();
		break;

	case 0x0B :
		ACPI_Cmd_5B_OOBE();
		break;
	}
}



void ACPI_Cmd_70_Enter_Lid_Debug(void)
{
	SET_MASK(u8SYS_MISC3, lid_factory_mode);
	/* Set LID_Conrol to input pin */
	LID_CONTROL_Open();
#ifdef SUP_LID_DISABLE
	LID_DISABLE_ON();
#endif

	if ((SystemIsS0) && (Read_LID()))
	{
		/* if in S0 and LID is close */
		/* Set the LID status is open */
		CLEAR_MASK(u8EVENT_STATUS, evt_lid);
		CLEAR_MASK(u8EVENT_STATUS, evt_lid_quick);
		ECQEvent(Q_LID_SWITCH_EVENT, SCIMODE_NORMAL);
		TS_EN_ON();
		SET_MASK(u8PLATFORM_MISC, touch_screen_en);
		/* enable TP wake */
		TP_DISABLE_OFF();
		/* 0: already send */
		CLEAR_MASK(u8KBTP_MISC1, tpd_send_ok);
#ifdef SUP_KB_LED_PWR
		KB_LED_PWR_ON();
#ifdef SUP_KB_LED_PWR_DEBUG
		RamDebug(0xCC);
		RamDebug(0x04);
#endif
#endif
	}
}

/**
 * @brief Handles the ACPI command 71 for exiting lid debug mode.
 *
 * This function manages the LID (Laptop Lid) state and performs necessary
 * actions based on the current system state and the LID's physical state.
 * It ensures proper notification to the operating system and adjusts
 * hardware components accordingly.
 *
 * @details
 * - Clears the lid factory mode flag.
 * - If the system is in S0 state and the LID is detected as closed:
 *   - Closes the LID control.
 *   - Updates the event status to indicate the LID is closed.
 *   - Powers off the touchscreen and disables the touchpad.
 *   - Updates the keyboard/touchpad status to indicate a disable scan was sent.
 *   - Optionally powers off the keyboard LED if supported.
 * - If the LID is detected as open:
 *   - Opens the LID control.
 *   - Updates the event status to indicate the LID is open.
 *   - Powers on the touchscreen and enables the touchpad wake functionality.
 *   - Updates the keyboard/touchpad status to indicate no disable scan was sent.
 *   - Optionally powers on the keyboard LED if supported.
 * - Sends a QEvent to notify the system of the LID switch event.
 *
 * @note This function is also used for factory LID testing purposes.
 */
void ACPI_Cmd_71_Exit_Lid_Debug(void)
{
	/* make sure if Enable LID function will send Qevent to notify O.S */
	CLEAR_MASK(u8SYS_MISC3, lid_factory_mode);
#ifdef SUP_LID_DISABLE
	LID_DISABLE_OFF();
#endif

	if ((SystemIsS0) && (Read_LID()))
	{
		/* if LID_EC is low state */
		LID_CONTROL_Close();
		/* Set the LID status is close. */
		SET_MASK(u8EVENT_STATUS, evt_lid);
		TS_EN_OFF();
		CLEAR_MASK(u8PLATFORM_MISC, touch_screen_en);
		/* disable TP */
		TP_DISABLE_ON();
		/* 1: already send disable scan */
		SET_MASK(u8KBTP_MISC1, tpd_send_ok);
#ifdef SUP_KB_LED_PWR
		KB_LED_PWR_OFF();
#ifdef SUP_KB_LED_PWR_DEBUG
		RamDebug(0xCB);
		RamDebug(0x05);
#endif
#endif
	}
	else
	{
		/* if LID_EC is high state */
		LID_CONTROL_Open();
		CLEAR_MASK(u8EVENT_STATUS, evt_lid);
		/* Set the LID status is open. */
		CLEAR_MASK(u8EVENT_STATUS, evt_lid_quick);
		TS_EN_ON();
		SET_MASK(u8PLATFORM_MISC, touch_screen_en);
		/* enable TP wake */
		TP_DISABLE_OFF();
		/* 0: already send */
		CLEAR_MASK(u8KBTP_MISC1, tpd_send_ok);
#ifdef SUP_KB_LED_PWR
		KB_LED_PWR_ON();
#ifdef SUP_KB_LED_PWR_DEBUG
		RamDebug(0xCC);
		RamDebug(0x05);
#endif
#endif
	}

	/*
	 * This purpose instead of gathering physical LID_EMU status.
	 * For factory lid test
	 */
	ECQEvent(Q_LID_SWITCH_EVENT, SCIMODE_NORMAL);
}

/**
 * @brief Handles the ACPI command 73 for battery ship capacity.
 *
 * This function sets the PM1Step variable to 0x01, which is likely used
 * to indicate the first step in a sequence related to battery ship capacity.
 */
void ACPI_Cmd_73_BatShipCap(void)
{
	PM1Step = 0x01;
}

/**
 * @brief Processes data for ACPI command 73.
 *
 * This function performs the following operations:
 * 1. If the `PM1Step` variable equals 1, it sends data from the ACPI space
 *    by calling `SendFromAcpi` with the result of `Hook_ReadMapECSpace(PM1Data)`.
 * 2. Extracts the lower 7 bits of `PM1Data` and assigns it to `u8Mfg_RSOC`,
 *    representing the setup for the ship battery capacity.
 * 3. Enables the ship battery capacity function by setting the most significant
 *    bit (MSB) of `u8Mfg_RSOC`.
 *
 * @note This function assumes that `PM1Step`, `PM1Data`, and `u8Mfg_RSOC` are
 *       defined and accessible in the current scope.
 */
void ACPI_Cmd_73Data(void)
{
	if (PM1Step == 1)
	{
		SendFromAcpi(Hook_ReadMapECSpace(PM1Data));
	}

	/* setup ship battery cap */
	u8Mfg_RSOC = (PM1Data & 0x7F);
	/* enable ship battery cap function */
	u8Mfg_RSOC |= 0x80;
}

/*
 * Handle ACPI command 7X
 */
void hook_oem_7x_command(UINT8 acpi_cmd)
{
	switch (acpi_cmd & 0x0F)
	{
	case 0x00 :
		ACPI_Cmd_70_Enter_Lid_Debug();
		break;

	case 0x01 :
		ACPI_Cmd_71_Exit_Lid_Debug();
		break;

	case 0x03 :
		ACPI_Cmd_73_BatShipCap();
		break;
	}
}

/**
 * @brief Disables the Intel Management Engine (ME) functionality.
 *
 * This function modifies the BRAM at index 62 to disable the Intel ME feature
 * by setting its value to 0x55.
 *
 * @note Ensure that this operation is performed with caution as disabling
 *       Intel ME may have significant implications on system functionality.
 */
void ACPI_Cmd_85_Disable_Intel_ME(void)
{
	BRAM[62] = 0x55;            /* Disable ME function */
}

/**
 * @brief Handles the ACPI command 0x86 to enter ACPI OS mode.
 *
 * This function performs various initialization and configuration tasks
 * required to transition the system into ACPI mode. It includes setting
 * system power states, initializing thermal tables, and handling platform-
 * specific configurations.
 *
 * @details
 * - Sends debug commands (0x66 and 0x86) to the EC for logging purposes.
 * - Resets the SCI (System Control Interrupt) event.
 * - Sets the ACPI operating system flag in the system miscellaneous register.
 * - Initializes thermal tables or HP OGH (Overclocking Gaming Hub) based on
 *   the platform configuration.
 * - Handles I2C transfer tunnel support if enabled.
 * - Sets the keyboard disable initialization count to 40.
 * - Configures system power states based on the platform (Intel or AMD).
 *   - For Intel platforms, calls `IntelSetSystemPowerState`.
 *   - For AMD platforms, calls `AmdSetSystemPowerState` and optionally
 *     configures APML (AMD Platform Management Link) and OCP (Over Current
 *     Protection) levels.
 * - Triggers GPU dynamic boost events if NVIDIA DBDC (Dynamic Boost Control)
 *   support is enabled.
 * - Clears the UEFI F2 HP diagnostic mode flag.
 * - Sets the HP OGH timer to the first run time value.
 *
 * @note This function contains platform-specific code and conditional
 *       compilation directives to handle different hardware configurations.
 */
void ACPI_Cmd_86_Enter_Acpi(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x86);
	ResetSCIEvent();
	SET_MASK(u8SYS_MISC1,acpi_os);
	u8BIOS_CMD = 0x00;
	/*
	 * u8HP_Sys_Flag@Dim_Recover=0;
	 * MaxPstate=CPU_Speed_Info >> 4;
	 */
#if (HP_GAMING_MODEL)
	HpOghInit();
#else
	InitThermalTable1();
	InitThermalTable2();
#endif
#if (I2C_TRANSFER_TUNNEL_SUPPORT)
	pd_fw_update_start_stop(FALSE);
#endif
	u8KBDisable_InitCount = 40;
#if (PLATFORM_ID==INTEL_PLATFORM)
	//TDP_DefaultSetting();
	IntelSetSystemPowerState(PState_Cmd_86H);
#else
	/* PLATFORM_ID == AMD_PLATFORM */
#ifdef AMD_STT_V20
	u8APML_Counter = 2;
#endif
	AmdSetSystemPowerState(PState_Cmd_86H);
	ApuOcpLevelMethod(DPLX_SET_POWER_STATE);
#endif
#if (nVidia_DBDC_SUPPORT)
	GpuDynamicBoostEvent();
#endif
	CLEAR_MASK(u8BIOS_OPTION_MODE, uefi_F2_HP_diag);
#ifdef HP_GAMING_EXT_MCU_KEYBOARD
	SET_MASK(u8MCUKB_MISC1, MCUKB_UpdateSysSts+MCUKB_UpdateControl+MCUKB_UpdateKBType);
#endif
	u8HP_OGH_TIMER = T_OGH_1ST_RUN_TIME;
	FnLock_LED_Control();
#ifdef SUP_BBR_DEBUG_WA

	if (IS_MASK_SET(u8SYS_MISC1,acpi_os))
	{
		if (IS_MASK_SET(RetimerFWUpdateStatus,TBT_UpdateStart))
		{
#if (RTK_PD_Port1_TBT==TRUE)
			SET_MASK(asPDDataS[PD_Port1].FlowVar[2],rtSet_Retimer_FW_mode);
#endif
#if (PD_PortAll >= 2)
#if (RTK_PD_Port2_TBT==TRUE)
			SET_MASK(asPDDataS[PD_Port2].FlowVar[2],rtSet_Retimer_FW_mode);
#endif
#endif
			CLEAR_MASK(RetimerFWUpdateStatus, TBT_UpdateStart);
			CLEAR_MASK(RetimerFWUpdateStatus, TBT_updateCmdFail);
			CLEAR_MASK(RetimerFWUpdateStatus, TBT_updateCmdDone);
		}
	}

#endif
}

/**
 * @brief Exits the ACPI mode by sending specific debug commands and clearing the ACPI OS flag.
 *
 * This function performs the following actions:
 * 1. Sends debug commands (0x66 and 0x87) to the EC for logging purposes.
 * 2. Clears the `acpi_os` flag in the `u8SYS_MISC1` register to exit ACPI mode.
 *
 * @note Ensure that the `u8SYS_MISC1` register and `acpi_os` flag are properly defined
 *       and accessible in the current context.
 */
void ACPI_Cmd_87_Exit_Acpi(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x87);
	CLEAR_MASK(u8SYS_MISC1,acpi_os);
#ifdef HP_GAMING_EXT_MCU_KEYBOARD
	SET_MASK(u8MCUKB_MISC1, MCUKB_UpdateSysSts+MCUKB_UpdateControl+MCUKB_UpdateKBType);
#endif
}


/**
 * @brief Handles the ACPI command 0x89 for enabling the software mirror functionality.
 *
 * This function performs the following actions:
 * - Sends debug information with the values 0x66 and 0x89 to the EC6266 RAM debug interface.
 * - Sets the EC_SW_Mirror flag in the u8EVT_Status1 variable to indicate that the software mirror is enabled.
 *
 * @note Ensure that the EC6266 debug interface and the u8EVT_Status1 variable are properly initialized
 *       before calling this function.
 */
void ACPI_Cmd_89_Soft_Mirror(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x89);
	SET_MASK(u8EVT_Status1,EC_SW_Mirror);
}

/**
 * @brief Executes the ACPI command 0x8A for a cold boot sequence.
 *
 * This function performs the following actions:
 * 1. Logs debug information using the EC6266_RamDebug function with specific codes (0x66 and 0x8A).
 * 2. Triggers the S0 to S5 transition using the Oem_TriggerS0S5 function with the SC_ACPICmd8A command and TurnOffRVCC parameter.
 * 3. Sets the `u8EC_Auto_Power_On` flag to 1, indicating that auto power-on is enabled.
 *
 * @note This function is specific to the ACPI cold boot process and interacts with embedded controller (EC) functionality.
 */
void ACPI_Cmd_8A_Coldboot(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x8A);
	Oem_TriggerS0S5(SC_ACPICmd8A, TurnOffRVCC);
	u8EC_Auto_Power_On = 1;
}

/**
 * @brief Executes the ACPI command 0x8B to initiate system shutdown.
 *
 * This function performs the following actions:
 * 1. Sends debug information to the EC (Embedded Controller) using `EC6266_RamDebug`.
 * 2. Sets the sleep type to S5 (soft off state).
 * 3. Triggers the transition from S0 (working state) to S5 using the `Oem_TriggerS0S5` function.
 *
 * @note This function is specific to the ACPI (Advanced Configuration and Power Interface)
 *       implementation and is used to power off the system.
 */
void ACPI_Cmd_8B_EC_Shutdown(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x8B);
	/* set sleep type is S5 */
	u8SLEEP_TYPE = 0x05;
	Oem_TriggerS0S5(SC_ACPICmd8B, TurnOffRVCC);
}

/**
 * @brief Handles the ACPI command 0x8C for triggering a watchdog reboot.
 *
 * This function performs the following actions:
 * - Logs debug information using the EC6266_RamDebug function.
 * - Sets specific values in the BRAM array to indicate the reboot process.
 * - Triggers a transition from S0 to S5 state using the Oem_TriggerS0S5 function.
 * - If HP battery safety support is enabled, sets an additional BRAM value.
 * - Sets the `u8EC_WDT_Reset` flag to indicate a watchdog reset.
 * - the command use after BIOS update and PD FW update to EC watchdog reset
 *   EC turn on system when BRAM[63] = 0x55.
 *
 * @note This function is specific to the ACPI command 0x8C and is used for
 *       handling system-level watchdog reboots.
 */
void ACPI_Cmd_8C_Watchdog_Reboot(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x8C);
	BRAM[63]=0x55;
	Oem_TriggerS0S5(SC_ACPICmd8C, TurnOffRVCC);
#if (HP_BAT_SAFETY_SUPPORT)
	BRAM[61]=0x55;
#endif
	u8EC_WDT_Reset = 1;
}

/**
 * @brief Handles the ACPI command 0x8D for sleep boot functionality.
 *
 * This function performs the following operations:
 * - Logs debug information using the EC6266_RamDebug function with specific codes (0x66 and 0x8D).
 * - Resets the BRAM[63] register to 0x00.
 * - Triggers the S0 to S5 transition using the Oem_TriggerS0S5 function with the SC_ACPICmd8D command and TurnOffRVCC action.
 * - Sets the u8EC_WDT_Reset flag to 1 to indicate a watchdog timer reset.
 *
 * @note This function is specific to the ACPI command handling for sleep boot scenarios.
 */
void ACPI_Cmd_8D_Sleepboot(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x8D);
	BRAM[63]=0x00;
	Oem_TriggerS0S5(SC_ACPICmd8D, TurnOffRVCC);
	u8EC_WDT_Reset = 1;
}

/**
 * @brief Executes the ACPI command for SMBus debugging.
 *
 * This function performs the following actions:
 * 1. Logs debug information using the EC6266_RamDebug function with specific codes (0x66 and 0x8E).
 * 2. Sets the SMBusDebug flag in the UtilityFlag to enable SMBus debugging.
 *
 * @note Ensure that the EC6266_RamDebug function and the UtilityFlag are properly
 *       configured before calling this function.
 */
void ACPI_Cmd_8E_Smbus_Debug(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x8E);
	SET_MASK(UtilityFlag, SMBusDebug);
}

/**
 * @brief Exits the SMBus debug mode by sending specific debug commands and clearing the debug flag.
 *
 * This function performs the following actions:
 * 1. Logs debug information using the EC6266_RamDebug function with specific codes (0x66 and 0x8F).
 * 2. Clears the SMBus debug flag from the UtilityFlag variable.
 *
 * @note This function is specific to the ACPI command handling for SMBus debugging.
 */
void ACPI_Cmd_8F_Exit_Smbus_Debug(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x8F);
	CLEAR_MASK(UtilityFlag, SMBusDebug);
}

void hook_oem_8x_command(UINT8 acpi_cmd)
{
	switch (acpi_cmd & 0x0F)
	{
	/*
	 * 0x80 - 0x84 : defined for acpi os ans oem can't use it.
	 */
	case 0x05 :
		ACPI_Cmd_85_Disable_Intel_ME();
		break;

	case 0x06 :
		ACPI_Cmd_86_Enter_Acpi();
		break;

	case 0x07 :
		ACPI_Cmd_87_Exit_Acpi();
		break;

	case 0x09 :
		ACPI_Cmd_89_Soft_Mirror();
		break;

	case 0x0A :
		ACPI_Cmd_8A_Coldboot();
		break;

	case 0x0B :
		ACPI_Cmd_8B_EC_Shutdown();
		break;

	case 0x0C :
		ACPI_Cmd_8C_Watchdog_Reboot();
		break;

	case 0x0D :
		ACPI_Cmd_8D_Sleepboot();
		break;

	case 0x0E :
		ACPI_Cmd_8E_Smbus_Debug();
		break;

	case 0x0F :
		ACPI_Cmd_8F_Exit_Smbus_Debug();
		break;
	}
}

/**
 * @brief Turns on all fans to full speed.
 *
 * This function sends debug commands to the EC (Embedded Controller)
 * and then activates both Fan1 and Fan2 to run at full speed.
 * It is typically used for testing or debugging purposes.
 *
 * Debug Commands:
 * - 0x66: Initial debug command.
 * - 0x94: Command to indicate full fan operation.
 *
 * Functions Called:
 * - Fan1FullOn(): Activates Fan1 to full speed.
 * - Fan2FullOn(): Activates Fan2 to full speed.
 */
void ACPI_Cmd_94_Turn_Full_Fans(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x94);
	Fan1FullOn();            // For flash
	Fan2FullOn();
}

/**
 * @brief Initializes the APU (Accelerated Processing Unit) as part of the ACPI command 95.
 *
 * This function performs the following actions:
 * - Sends debug codes 0x66 and 0x95 to the EC6266 RAM for debugging purposes.
 * - Sets the BIOS debug flag `BIOS_APU_INIT_Done` to indicate that the APU initialization is complete.
 *
 * @note Ensure that the necessary hardware and firmware dependencies are met before calling this function.
 */
void ACPI_Cmd_95_Apu_Init(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x95);
	SET_MASK(u8BIOS_Dbg_Flag,BIOS_APU_INIT_Done);
}


/**
 * @brief Handles the ACPI command 0x97.
 *
 * This function is triggered when the ACPI command 0x97 is received. It performs
 * debugging operations and initializes the PM1Step variable to indicate the next
 * step in the ACPI command handling process.
 *
 * @note This function sends debug information using the EC6266_RamDebug function.
 */
void ACPI_Cmd_97(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x97);
	PM1Step = 0x01;
}

/**
 * @brief Processes data associated with the ACPI command 0x97.
 *
 * This function handles the data received after the ACPI command 0x97 is issued.
 * It performs specific actions based on the value of the PM1Data variable, such as
 * controlling keyboard backlight events and timers.
 *
 * @note This function only processes data if PM1Step is set to 1.
 *
 * @details
 * - Case 0x01: No operation.
 * - Case 0x02: No operation.
 * - Case 0x03: No operation.
 * - Case 0x04: Enables the keyboard backlight and resets the backlight timer.
 * - Case 0x05: Disables the keyboard backlight.
 * - Default: No operation.
 *
 * @see SET_MASK, CLEAR_MASK
 */
void ACPI_Cmd_97Data(void)
{
	if (PM1Step == 1)
	{
		switch (PM1Data)
		{
		case 0x01:
			break;

		case 0x02:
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
}

/**
 * @brief Executes hardware protection commands for ACPI command 98.
 *
 * This function is responsible for invoking a series of hardware protection
 * mechanisms to ensure the system's write protection is properly configured.
 * It is only compiled and executed when the `HP_WRITE_PROTECT` macro is defined.
 *
 * The following actions are performed in sequence:
 * - Calls `HLPC_WriteProtect3()` to enable the third level of write protection.
 * - Calls `HLPC_WriteProtect2()` to enable the second level of write protection.
 * - Calls `HLPC_WriteProtect1()` to enable the first level of write protection.
 * - Calls `HLPC_WriteProtect0()` to enable the base level of write protection.
 * - Calls `HLPC_LockProtectRelatedRegisters()` to lock the related registers
 *   and prevent further modifications.
 *
 * @note Ensure that the `HP_WRITE_PROTECT` macro is defined to enable this
 *       functionality.
 */
void ACPI_Cmd_98_HW_Protect(void)
{
#ifdef HP_WRITE_PROTECT
	HLPC_WriteProtect3();
	HLPC_WriteProtect2();
	HLPC_WriteProtect1();
	HLPC_WriteProtect0();
	HLPC_LockProtectRelatedRegisters();
#endif
}

/**
 * @brief Enables the ship mode for the battery.
 *
 * This function sends specific debug commands to the EC (Embedded Controller)
 * to enable ship mode. If the `HP_BAT_SHIP_MODE` macro is defined, it also
 * activates ship mode for the battery and sets a status flag for SMBus errors.
 *
 * @note Ship mode is typically used to reduce power consumption when the
 *       system is powered off for extended periods.
 *
 * Debug Commands:
 * - 0x66: Initial command to the EC.
 * - 0x9A: Command to enable ship mode.
 *
 * Conditional Behavior:
 * - If `HP_BAT_SHIP_MODE` is defined:
 *   - Calls `ShipMode_On()` to activate ship mode for the battery.
 *   - Sets the `bat_shipmode_error` flag in `u8BAT1_STATUS` to indicate
 *     a ship mode error for SMBus.
 */
void ACPI_Cmd_9A_Enable_Ship_Mode(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x9A);
#ifdef HP_BAT_SHIP_MODE
	ShipMode_On();
	/* ship mode for SMBus error */
	SET_MASK(u8BAT1_STATUS,bat_shipmode_error);
#endif
}

/**
 * @brief Disables the ship mode for the battery.
 *
 * This function sends specific debug commands (0x66 and 0x9B) to the EC (Embedded Controller)
 * and, if the HP_BAT_SHIP_MODE macro is defined, it calls the ShipMode_Off() function
 * to turn off the ship mode.
 *
 * @note The behavior of this function depends on the HP_BAT_SHIP_MODE macro.
 */
void ACPI_Cmd_9B_Disable_Ship_Mode(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x9B);
#ifdef HP_BAT_SHIP_MODE
	ShipMode_Off();
#endif
}

/**
 * @brief Triggers the ACPI command to enter ship mode.
 *
 * This function sends specific debug commands to the Embedded Controller (EC)
 * to invoke the ship mode menu. Ship mode is typically used to reduce power
 * consumption during storage or shipping.
 *
 * @note The function uses the following debug commands:
 *       - 0x66: General debug command
 *       - 0x9C: Command to enter ship mode
 *
 * @note If the macro `HP_BAT_SHIP_MODE` is defined, the battery ship mode
 *       process is initiated by setting the `u8BAT1_SHIP_MODE_STEP` variable
 *       to `Bat_Ship_mode_Start`.
 *
 * @pre Ensure that the system is in a state where entering ship mode is safe.
 * @post The system will enter ship mode if the commands are successfully executed.
 */
void ACPI_Cmd_9C_Enter_Ship_Mode(void)
{
	/* CTRL + SHIFT + ALT + S in SCU to invoke enter ship mode menu */
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x9C);
#ifdef HP_BAT_SHIP_MODE
	u8BAT1_SHIP_MODE_STEP = Bat_Ship_mode_Start;
#endif
}

/*
 * oem command 0x9x :
 */
void hook_oem_9x_command(UINT8 acpi_cmd)
{
	switch (acpi_cmd & 0x0F)
	{
	case 0x02 : /* read EC external ram*/
		ACPI_Cmd_92();
		break;

	case 0x03 : /* write EC external ram*/
		ACPI_Cmd_93();
		break;

	case 0x04 :
		ACPI_Cmd_94_Turn_Full_Fans();
		break;

	case 0x05 :
		ACPI_Cmd_95_Apu_Init();
		break;

	case 0x07 :
		ACPI_Cmd_97();
		break;

	case 0x08 :
		ACPI_Cmd_98_HW_Protect();
		break;

	case 0x0A :
		ACPI_Cmd_9A_Enable_Ship_Mode();
		break;

	case 0x0B :
		ACPI_Cmd_9B_Disable_Ship_Mode();
		break;

	case 0x0C :
		ACPI_Cmd_9C_Enter_Ship_Mode();
		break;
	}
}

/*
 * Handle ACPI command Bx.
 */

#if (HP_BAT_SAFETY_SUPPORT)
/**
 * @brief Handles the ACPI command B4 for battery safety charge.
 *
 * This function performs the following actions:
 * - Logs debug information using the EC6266_RamDebug function.
 * - Clears specific safety charge lock flags in the battery status.
 * - Triggers a system reboot to clear the battery charge lock function.
 * - Sets the auto power-on flag to enable automatic power-on functionality.
 *
 * @note This function is specific to the ACPI command B4 and is used to manage
 *       battery safety charge-related operations.
 */

void ACPI_Cmd_B4_Bat_Safy_Charge(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0xB4);
	CLEAR_MASK(u8BAT1_Safty_Status,SafyChgLock);
	CLEAR_MASK(u8BAT1_Safty_Status,SaftChgLockatFirst);
	/* reboot system after clear battery charge lock function */
	Oem_TriggerS0S5(SC_ACPICmdB4, TurnOffRVCC);
	u8EC_Auto_Power_On = 1;
}
#endif

/**
 * @brief Executes the ACPI command B6 for PC beep functionality.
 *
 * This function sends debug commands to the EC (Embedded Controller) and,
 * if the HP_PC_BEEPSOUND_SUPPORT macro is enabled, activates the PC beep
 * sound using a PWM signal.
 *
 * @note The function relies on the EC6266_RamDebug function to send debug
 *       commands and the PC_Beep_PWM_ON function to generate the beep sound.
 *
 * Debug Commands:
 * - 0x66: Initial debug command.
 * - 0xB6: Specific ACPI command for PC beep.
 *
 * Conditional Compilation:
 * - If HP_PC_BEEPSOUND_SUPPORT is defined, the PC beep sound is activated
 *   with a PWM signal of 50% duty cycle.
 */
void ACPI_Cmd_B6_PC_Beep(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0xB6);
#if (HP_PC_BEEPSOUND_SUPPORT)
	PC_Beep_PWM_ON(50);
#endif //HP_PC_BEEPSOUND_SUPPORT
}

/*
 * oem command 0xBx
 */
void hook_oem_Bx_command(UINT8 acpi_cmd)
{
	switch (acpi_cmd & 0x0F)
	{
#if (HP_BAT_SAFETY_SUPPORT)

	case 0x04 :
		ACPI_Cmd_B4_Bat_Safy_Charge();
		break;
#endif /* (HP_BAT_SAFETY_SUPPORT) */

	case 0x06 :
		ACPI_Cmd_B6_PC_Beep();
		break;

	case 0x0B :
		ACPI_Cmd_BB();
		break;
	}
}

/**
 * @brief Handles the ACPI command D8 for BIOS update.
 *
 * This function performs the following actions:
 * - Logs debug information using the EC6266_RamDebug function.
 * - Activates both Fan1 and Fan2 to full speed.
 * - Initiates the BIOS update process by calling RamProgram with the appropriate parameters.
 * - the function use for BIOS enter ROM update mode
 *
 * @note Ensure that the FlashBIOS parameter is properly defined and that the
 *       system is in a safe state for a BIOS update before invoking this function.
 */
void ACPI_Cmd_D8_BIOS_Update(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0xD8);
	Fan1FullOn();
	Fan2FullOn();
	RamProgram(0X66, FlashBIOS);
}

/**
 * @brief Executes the ACPI command to update the BIOS ESCD (Extended System Configuration Data).
 *
 * This function performs the following actions:
 * - Sends debug codes (0x66 and 0xDD) to the EC6266 RAM for debugging purposes.
 * - Turns off the DNBSWON signal.
 * - Sets the power switch timer (`u16PSW_Timer`) to the predefined power-off duration (`T_PSWOFF`).
 * - Calls the `RamProgram` function to update the ESCD with the specified parameters.
 * - the function use for BIOS update variable in BIOS ROM
 *
 * @note Ensure that the required hardware and firmware dependencies are properly initialized
 *       before invoking this function.
 */
void ACPI_Cmd_DD_BIOS_ESCD_Update(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0xDD);
	DNBSWON_OFF();
	u16PSW_Timer = T_PSWOFF;
	RamProgram(0X66, UpdateESCD);
}

/**
 * @brief Disables the touch screen functionality.
 *
 * This function sends specific debug commands to the EC (Embedded Controller),
 * powers off the touch screen, and clears the touch screen enable flag in the
 * platform miscellaneous settings.
 *
 * @note The function interacts with hardware-specific components such as the
 *       EC and touch screen power control. Ensure proper hardware initialization
 *       before calling this function.
 */
void ACPI_Cmd_DE_Touch_Screen_Disable(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0xDE);
	TS_EN_OFF();
	CLEAR_MASK(u8PLATFORM_MISC, touch_screen_en);
}

/**
 * @brief Enables the touch screen by sending specific commands to the EC (Embedded Controller),
 *        powering on the touchpad, and setting the appropriate platform flag.
 *
 * This function performs the following steps:
 * 1. Sends the 0x66 and 0xDF debug commands to the EC for initialization.
 * 2. Powers on the touchpad hardware by calling TS_EN_ON().
 * 3. Sets the `touch_screen_en` flag in the `u8PLATFORM_MISC` variable to enable the touchpad.
 *
 * @note Ensure that the EC and platform-specific variables are properly initialized
 *       before calling this function.
 */
void ACPI_Cmd_DF_Touch_Screen_Enable(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0xDF);
	TS_EN_ON();
	SET_MASK(u8PLATFORM_MISC, touch_screen_en);
}

/*
 * oem command 0xDX :
 */
void hook_oem_Dx_command(UINT8 acpi_cmd)
{
	switch (acpi_cmd & 0x0F)
	{
	case 0x08 :
		ACPI_Cmd_D8_BIOS_Update();
		break;

	case 0x0C :
		/* ITE flash utility code in core */
		ACPI_Cmd_DC();
		break;

	case 0x0D :
		ACPI_Cmd_DD_BIOS_ESCD_Update();
		break;

	case 0x0E :
		ACPI_Cmd_DE_Touch_Screen_Disable();
		break;

	case 0x0F :
		ACPI_Cmd_DF_Touch_Screen_Enable();
		break;
	}
}

/*
 * oem command 0xFX :
 */
void hook_oem_Fx_command(UINT8 acpi_cmd)
{
	switch (acpi_cmd & 0x0F)
	{
	case 0x00 :
		/* ITE keyboard utility code in core */
		ACPI_Cmd_F0();
		break;
	}
}

/*
 * @subroutine - Hook_66Port
 * @function - The hook function of 66 port command.
 * @upstream - By call
 * @input    - p_PM1Cmd
 * @return   - None
 * @note     - For Intel BIOS
 */
void Hook_66Port(UINT8 p_PM1Cmd)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(p_PM1Cmd);
	//PM1DataCount = 0;

	switch (p_PM1Cmd & 0xF0)
	{
	case 0x50:
		Hook_Oem_5X_Command(p_PM1Cmd);
		break;

	case 0x70:
		hook_oem_7x_command(p_PM1Cmd);
		break;

	case 0x80:
		hook_oem_8x_command(p_PM1Cmd);
		break;

	case 0x90:
		hook_oem_9x_command(p_PM1Cmd);
		break;

	case 0xB0:
		hook_oem_Bx_command(p_PM1Cmd);
		break;

	case 0xC0:
		//hook_oem_Cx_command(p_PM1Cmd);
		break;

	case 0xD0:
		hook_oem_Dx_command(p_PM1Cmd);
		break;

	case 0xF0:
		hook_oem_Fx_command(p_PM1Cmd);
		break;
	}
}

/*
 * @subroutine - Hook_62Port
 * @function - The hook function of 62 port data
 * @upstream - By call
 * @input    - p_PM1Cmd
 * @return   - None
 * @note     - PM1Step != 0x00 is necessary.
 */
void Hook_62Port(UINT8 p_PM1Cmd)
{
	EC6266_RamDebug(0x62);
	EC6266_RamDebug(PM1Data);

	switch (p_PM1Cmd)
	{
	case 0x92:
		ACPI_Cmd_92Data();
		break;

	case 0x93:
		ACPI_Cmd_93Data();
		break;

	case 0x97:
		ACPI_Cmd_97Data();
		break;

	case 0x73 :
		ACPI_Cmd_73Data();
		break;
	}
}


/**
 * @brief Hook function to handle thermal mode initialization and configuration.
 *
 * This function performs platform-specific thermal mode setup, including setting
 * power states, initializing thermal tables, and handling thermistor support if enabled.
 * It also logs a debug message for thermal mode initialization.
 *
 * The thermal mode control by HP application (OGH)
 *
 * @note The behavior of this function depends on compile-time macros:
 *       - If `HP_GAMING_MODEL` is defined, it sets a flag indicating the HP gaming model is active.
 *       - If `PLATFORM_ID` is `AMD_PLATFORM`, AMD-specific power state and OCP level methods are invoked.
 *       - Otherwise, Intel-specific power state methods are invoked.
 *       - If `EC_THERMISTOR_SUPPORT` is defined, hardware thermistor initialization is performed.
 *
 * @dependencies
 * - The function relies on platform-specific methods such as `AmdSetSystemPowerState`,
 *   `ApuOcpLevelMethod`, and `IntelSetSystemPowerState`.
 * - It also depends on thermal table initialization functions `InitThermalTable1` and
 *   `InitThermalTable2`, as well as the `init_HW_VC` function for thermistor support.
 *
 * @debug
 * Logs a debug message with the code `0x95` using `EC6266_RamDebug`.
 */
void Hook_95_ThermalMode(void)
{
#if (HP_GAMING_MODEL)
	SET_MASK(u8HP_OGH_FLAG,HP_OGH_is_Touched);
#endif
#if (PLATFORM_ID == AMD_PLATFORM)
	AmdSetSystemPowerState(PState_WrECRAM_95H);
	ApuOcpLevelMethod(DPLX_SET_POWER_STATE);
#else
	IntelSetSystemPowerState(PState_WrECRAM_95H);
#endif
	InitThermalTable1();
	InitThermalTable2();
#if (EC_THERMISTOR_SUPPORT)
	init_HW_VC();
#endif
	EC6266_RamDebug(0x95);
}

/**
 * @brief Hook function to set up CPU maximum temperature based on ECRAM A1 bit[1:0].
 *
 * This function calls `CheckCPUTjmaxID()` to configure the CPU's maximum temperature
 * by interpreting specific bits in the ECRAM A1 register.
 *
 * @note Ensure that the ECRAM A1 register is properly initialized before calling this function.
 */
void Hook_A1_CpuType(void)
{
	/* setup CPU max temperature from ECRAM A1 bit[1:0] */
	CheckCPUTjmaxID();
}

/**
 * @brief Hook function for A7 Multi-SKU initialization.
 *
 * This function initializes various thermal tables and performs platform-specific
 * configurations based on compile-time flags and platform identifiers.
 *
 * Functionality includes:
 * - Initializing thermal tables.
 * - Setting panel DDS mode if NV_DDS_SUPPORT is enabled.
 * - Sending debug information to EC RAM with a specific identifier (0xA7).
 * - Initializing hardware voltage/current monitoring if EC_THERMISTOR_SUPPORT is enabled.
 * - Applying default TDP settings for Intel platforms if PLATFORM_ID is set to INTEL_PLATFORM.
 *
 * @note This function relies on several compile-time flags to include or exclude
 *       specific functionality:
 *       - NV_DDS_SUPPORT: Enables setting panel DDS mode.
 *       - EC_THERMISTOR_SUPPORT: Enables hardware voltage/current monitoring initialization.
 *       - PLATFORM_ID: Determines platform-specific configurations.
 */
void Hook_A7_MultiSku(void)
{
	EC6266_RamDebug(0xA7);
	InitThermalTable1();
	InitThermalTable2();
#if (EC_THERMISTOR_SUPPORT)
	init_HW_VC();
#endif
#if (PLATFORM_ID==INTEL_PLATFORM)
	TDP_DefaultSetting();
#endif
}

/**
 * @brief Hook function for handling A8 Mcpp Workaround (WA).
 *
 * This function checks if the `autopoweron_in_s5` flag is set in the `u8MCPP_WA` mask.
 * If the flag is set, it sets the reboot watchdog timeout time to 30 seconds.
 * Additionally, it logs the operation using the `EC6266_RamDebug` function with a debug code of 0xA8.
 *
 * @note This function is marked as [CHECKED].
 */
void Hook_A8_McppWA(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8MCPP_WA, autopoweron_in_s5))
	{
		u8Reboot_WDT_Timeout_Time = 30;
	}

	EC6266_RamDebug(0xA8);
}


/**
 * @brief Handles the Microsoft M.S UUID function #4/#3 for Display On/Off and
 * 		  related hardware configurations.
 *
 * This function is responsible for performing various hardware-related operations
 * when the display is turned on and off. It includes configuring LEDs, keyboard
 * backlight, touchpad LED, thermal tables, and other platform-specific settings.
 *
 * @details
 * - Checks if the system screen is on using the `u8HP_WMI0` flag.
 * - If the screen is on:
 *   1. Disables LED dimming mode and turns on the power LED.
 *   2. Restores the status of the CAPS LOCK LED.
 *   3. Turns on the keyboard backlight.
 *   4. Configures the Fn Lock LED based on the action key mode.
 *   5. Sets up the touchpad disable LED.
 *   6. Initializes thermal tables and performs platform-specific operations.
 *   7. Handles UCSI alerts for AMD platforms.
 *   8. Executes GPU dynamic boost events if NVIDIA DBDC support is enabled.
 * - If HP Connected Standby is enabled, manages LED states during CS mode transitions.
 * - Sets a timer for thermal factory mode if not in BIOS option mode.
 * - If the screen is off, it handles Microsoft UUID function #3 for Display Off (not implemented in this function).
 *
 * @note This function contains platform-specific code for AMD and NVIDIA platforms,
 *       as well as conditional compilation for features like TYPEC_PD_SUPPORT and HP_CONNECTEDSTANDBY.
 */
void Hook_AA_MsUuidF34(void)
{
	if (IS_MASK_SET(u8HP_WMI0,sys_screen_on))
	{
		/* MSFT MS UUID function #4 - Display On */
#if (PLATFORM_ID==AMD_PLATFORM)
#if (HP_4ZONE_ANIMATION_26C1)

		/* 0. Initialize keyboard backlight Driver IC */
		if (IS_MASK_SET(u8KBLed_Event,CS_Leave_LED))
		{
			/* KB LED initial wake on AMD M.S */
			LED_Init = 0;					/* Start LED Driver IC initial process */
			LED_Driver = 0;
			LED_Run_Mode = _Def_Mode_Init;
		}

#endif
		/*
		 * 1. Clear M.S LED flag and Turn on keyboard backlight
		 */
		CLEAR_MASK(u8KBLed_Event,CS_Leave_LED);

		if (IS_MASK_CLEAR(u8EVENT_STATUS, evt_lid))
		{
			/* 2. Change to normal power LED */
			LED_DimmingMode_Disable();
			PWRLED1_GPIO();
			PWRLED1_ON();
			/* 3. Restore CAPLED status		*/
			OEM_Write_Leds(Led_Data);
			/* 4. setup Fn Lock LED */
			FnLock_LED_Control();
			/* 5. setup touchpad disable led */
			SetupTouchpadLed();
			/* 6. add turn on panel backlight */
			//wait		IO_EC_BKOFF_ON();
#ifdef SUP_KB_LED_PWR
			KB_LED_PWR_ON();
#ifdef SUP_KB_LED_PWR_DEBUG
			RamDebug(0xCC);
			RamDebug(0x0A);
#endif
#endif
		}

#if (TYPEC_PD_SUPPORT)
		oem_pd_S3ToS0();
#endif
		InitThermalTable1();
		InitThermalTable2();
		ApuOcpLevelMethod(DPLX_SET_POWER_STATE);
#if (nVidia_DBDC_SUPPORT)
		GpuDynamicBoostEvent();
#endif
#if ((TYPEC_PD_TYPE & TI_PD) && HP_ALT_MODE_SUPPORT)
#ifdef AMD_MODERN_STANDBY_S3

		/*
		 * Fix UCSI message not update when PD power source change and system in M.S
		 * add notify UCSI message
		 */
		if (pPPM.pUCSI->unCCI.byte[3] || pPPM.pUCSI->unCCI.byte[0])
		{
			ucsi_opm_set_alert();
		}

#endif
#endif
#ifdef HP_GAMING_EXT_MCU_KEYBOARD
		/* Update system status to KB MCU after get RumMode */
		SET_MASK(u8MCUKB_MISC1, MCUKB_UpdateSysSts+MCUKB_UpdateControl+MCUKB_UpdateKBType);
		RamDebug(0x34);
#endif
#else	/* Intel Platform */
#ifdef HP_CONNECTEDSTANDBY

		if (u8Cs_Entry_LedOff && (!u8HOST_CS_FLAG))
		{
			/* Not in CS mode */
			u8Cs_Entry_LedOff = 0;
		}

		u16PanelOff_LEDOff_Time = 0;
		TS_EN_ON();
		SET_MASK(u8PLATFORM_MISC, touch_screen_en);
#endif /*HP_CONNECTEDSTANDBY*/
#endif

		if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE,thermal_factory_mode))
		{
			u8HP_OGH_TIMER = T_OGH_1ST_RUN_TIME;
		}
	}
	else
	{
#ifdef HP_CONNECTEDSTANDBY
		u16PanelOff_LEDOff_Time = 200;
		/* MSFT MS UUID function #3 - Display Off */
#endif
	}
}

void Hook_AE_KBLEDTimeout(void)
{
}

/**
 * @brief Handles the power state transitions and associated hardware configurations
 *        for the AMD platform based on the Micrsoft M.S UUID #5/#6
 *
 * This function performs various actions depending on the state of the `u8HOST_CS_FLAG`:
 * - If the flag is set, it enters the lowest power state and performs actions such as:
 *   - Turning off the keyboard LEDs (CAP_LK, NUM_LK).
 *   - Turning off the keyboard backlight.
 *   - Turning off the touchpad disable LED.
 *   - Configuring the thermal table and fan control if `HP_AMD_FAN_POLICY_25C1` is enabled.
 * - If the flag is not set, it restores the normal power LED state and reloads the IR thermal
 *   table after exiting deep sleep if `HP_AMD_FAN_POLICY_25C1` is enabled.
 *
 * @note This function is only applicable for AMD platforms (`PLATFORM_ID == AMD_PLATFORM`).
 *
 * @pre The function assumes that platform-specific macros and hardware control functions
 *      (e.g., `CAPLED_OFF`, `NUMLED_OFF`, `TP_LED_OFF`, etc.) are properly defined.
 *
 * @details
 * - When entering the lowest power state:
 *   - The thermal table is initialized with board sensor settings and balance mode.
 *   - Fan levels are adjusted based on the thermal table.
 * - When exiting deep sleep:
 *   - The IR thermal table is reloaded to restore thermal control.
 *
 * @warning Ensure that the platform-specific macros and hardware configurations are
 *          correctly implemented to avoid unexpected behavior.
 */
void Hook_CA_MsUuidF56(void)
{
#if (PLATFORM_ID==AMD_PLATFORM)

	if (u8HOST_CS_FLAG)
	{
		/* enter lowest power state entry */
		/* 2. Turn off KBC CAP_LK LED/MUM_LK LED */
		CAPLED_OFF();
		NUMLED_OFF();
		/* 3. Turn off keyboard backlight */
		SET_MASK(u8KBLed_Event,CS_Leave_LED);
		/* 4. Turn off Touchpad disable LED */
		TP_LED_OFF();
#if (HP_AMD_FAN_POLICY_25C1)
		/*
		 * Load EC default thermal table with board sensor to control fan in M.S
		 * func-5 enter deep sleep
		 */
		u8Thermal_Id = Use_Thermistor;	/* change to select board sensor */
		u8THERMAL_MODE = balance_mode;	/* change to balance mode */
		InitThermalTable1();
		InitThermalTable2();
		/* select fan level */
#endif
#ifdef HP_GAMING_EXT_MCU_KEYBOARD
		/* Update system status to KB MCU after get RumMode */
		SET_MASK(u8MCUKB_MISC1, MCUKB_UpdateSysSts+MCUKB_UpdateControl+MCUKB_UpdateKBType);
		RamDebug(0x56);
#endif
	}
	else
	{
		/* 1. Change to normal power LED */
		if (IS_MASK_CLEAR(u8EVENT_STATUS, evt_lid))
		{
			LED_DimmingMode_Disable();
			PWRLED1_GPIO();
			PWRLED1_ON();
		}
		else
		{
			PWRLED1_GPIO();
			PWRLED1_OFF();
		}

#if (HP_AMD_FAN_POLICY_25C1)
#if (IR_SENSOR_SUPPORT)
		/*
		 * Reload IR Thermal Table after M.S fn-6 (Exit deep sleep)
		 * The Thermal Table initialize at IR sensor initialize done not
		 * at this moment.
		 */
		Init_OST_IR_Sensor();
#endif
#endif
	}

#endif
#if (PLATFORM_ID==INTEL_PLATFORM)

	if (u8HOST_CS_FLAG == 0)
	{
#ifdef HP_GAMING_EXT_MCU_KEYBOARD
		/* Update system status to KB MCU after get RumMode */
		SET_MASK(u8MCUKB_MISC1, MCUKB_UpdateSysSts+MCUKB_UpdateControl+MCUKB_UpdateKBType);
#endif
	}

#endif
}

/**
 * @brief Hook function to handle CPU fan RPM debugging.
 *
 * This function is used to set the debug RPM value for the CPU fan based on
 * the current PWM setting. It is only executed when the HP_SW_FAN_SUPPORT
 * macro is set to FALSE.
 *
 * @note If the PWM value (u8SET_FAN1_PWM) is set to 0xFF, the debug RPM
 *       (u8Fan1_Dbg_RPM) is set to 0. Otherwise, the debug RPM is set to
 *       the current PWM value.
 */
void Hook_34_CPUFanRPM(void)
{
#if (HP_SW_FAN_SUPPORT == FALSE)

	if (u8SET_FAN1_PWM == 0xFF)
	{
		u8Fan1_Dbg_RPM = 0;
	}
	else
	{
		u8Fan1_Dbg_RPM = u8SET_FAN1_PWM ;
	}

#else
#if defined(SUPPORT_FAN_CLEAN) && defined(FAN_CLEAN_BY_OGH)

	if (u8SET_FAN1_PWM != 0xFF)
	{
		if (IS_MASK_SET(u8SET_FAN1_PWM, Fan_Clean_Creek_Enable))
		{
			SET_MASK(u8MISC_FLAG1, FAN_CLEAN);
			u8FanReverseCounter = 35;
			u8SET_FAN1_PWM &= 0x7F;		/* Save OGH fan1 RPM */

			if (IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN))
			{
				CLEAR_MASK(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN+FAN_FORCE_FULL_SPEED_EN_LAST);
				InitThermalTable1();
				InitThermalTable2();
			}
		}
		else
		{
			//CLEAR_MASK(u8MISC_FLAG1, FAN_CLEAN);
			u8FanReverseCounter = 0;

			/* W/A: OGH will send 0x7F value when fan clean complete in MAX fan mode */
			if (u8SET_FAN1_PWM == 0x7F)
			{
				u8SET_FAN1_PWM = 0x00;
			}
		}
	}

#endif
#endif
}

/**
 * @brief Hook function to handle GPU fan RPM debugging.
 *
 * This function is responsible for setting the debug RPM value for the GPU fan
 * (Fan 2) based on the value of `u8SET_FAN2_PWM`. If `u8SET_FAN2_PWM` is set to
 * 0xFF, the debug RPM value is set to 0. Otherwise, it is set to the value of
 * `u8SET_FAN2_PWM`.
 *
 * @note This function is only executed when `HP_SW_FAN_SUPPORT` is set to FALSE.
 */
void Hook_35_GPUFanRPM(void)
{
#if (HP_SW_FAN_SUPPORT == FALSE)

	if (u8SET_FAN2_PWM == 0xFF)
	{
		u8Fan2_Dbg_RPM = 0;
	}
	else
	{
		u8Fan2_Dbg_RPM = u8SET_FAN2_PWM;
	}

#else
#if defined(SUPPORT_FAN_CLEAN) && defined(FAN_CLEAN_BY_OGH)

	if (u8SET_FAN2_PWM != 0xFF)
	{
		if (IS_MASK_SET(u8SET_FAN2_PWM, Fan_Clean_Creek_Enable))
		{
			u8SET_FAN2_PWM &= 0x7F; 	/* Save OGH fan2 RPM */
		}
		else
		{
			/* W/A: OGH will send 0x7F value when fan clean complete in MAX fan mode */
			if (u8SET_FAN2_PWM == 0x7F)
			{
				u8SET_FAN2_PWM = 0x00;
			}
		}
	}

#endif
#endif
}

#if (PLATFORM_ID == AMD_PLATFORM)
/**
 * @brief Hook function to handle PL1(Power Limit 1) / SPL(Smart Power Limit) logic.
 *
 * This function checks the value of `u8DPLX` and, if it equals 0, sets the
 * `NV_DB20_SPL` mask in the `u8NV_DB20_Status` variable and updates the
 * `u8APML_Update_Time` to 2.
 *
 * @note This function appears to be part of the OEM ACPI (Advanced Configuration
 * and Power Interface) implementation and may be used for power management
 * or system-specific logic.
 */
void Hook_29_PL1_SPL(void)
{
	if (u8DPLX==0)
	{
		SET_MASK(u8NV_DB20_Status, NV_DB20_SPL);
		u8APML_Update_Time=2;
	}
}

/**
 * @brief Hook function to handle PL2(Power Limit 2) / sPPT (Skin Package Power Tracking) updates.
 *
 * This function checks the value of `u8DPLX` and, if it equals 0, sets the
 * `NV_DB20_sPPT` mask in `u8NV_DB20_Status` and updates the `u8APML_Update_Time`
 * to 2. It is likely used for managing power or performance-related settings.
 *
 * @note Ensure that `u8DPLX`, `u8NV_DB20_Status`, and `u8APML_Update_Time`
 * are properly initialized before calling this function.
 */
void Hook_2A_PL2_sPPT(void)
{
	if (u8DPLX==0)
	{
		SET_MASK(u8NV_DB20_Status, NV_DB20_sPPT);
		u8APML_Update_Time=2;
	}
}

/**
 * @brief Hook function to handle PL4 (Power Limit 4) / fPPT (Fast Package Power Tracking) updates.
 *
 * This function checks the value of `u8DPLX` and, if it is 0, sets the `NV_DB20_fPPT` mask in
 * `u8NV_DB20_Status` and updates the `u8APML_Update_Time` to 2.
 *
 * @note This function is specific to handling power management-related updates.
 */
void Hook_2B_PL4_fPPT(void)
{
	if (u8DPLX==0)
	{
		SET_MASK(u8NV_DB20_Status, NV_DB20_fPPT);
		u8APML_Update_Time=2;
	}
}
#else

/**
 * @brief Adjusts the PL1 (Power Limit 1) value for the system based on specific conditions.
 *
 * This function modifies the `PECI_WPL1_Buffer` array to set the appropriate PL1 value
 * depending on the state of the system and the configuration of the HP Gaming Model.
 *
 * @note This function is only compiled and executed if the `HP_GAMING_MODEL` macro is defined.
 *
 * Logic:
 * - If `u8WMI_NV_PL1` is non-zero, it sets the PL1 value based on this variable.
 * - If `u8WMI_NV_PL1` is zero:
 *   - Checks if the NVIDIA driver is enabled (`nv_driver_en` bit in `u8NV_Status`).
 *   - If enabled, sets the PL1 value using the `NV_DPL1_45WCPU_DC_TABLE`.
 *   - Otherwise, sets the PL1 value using the `DPL1_45WCPU_DC_TABLE`.
 *
 * @global PECI_WPL1_Buffer Array used to store PL1 values.
 * @global PECI_NV_Buffer_Index Index used to access the buffer.
 * @global u8WMI_NV_PL1 Variable indicating the NVIDIA PL1 value.
 * @global u8NV_Status Status variable containing the NVIDIA driver enable flag.
 * @global NV_DPL1_45WCPU_DC_TABLE Table containing PL1 values for NVIDIA configurations.
 * @global DPL1_45WCPU_DC_TABLE Table containing default PL1 values.
 */
void Hook_29_PL1_SPL(void)
{
#if (HP_GAMING_MODEL)

	if (u8WMI_NV_PL1 != 0)
	{
		PECI_WPL1_Buffer[PECI_NV_Buffer_Index]  = (u8WMI_NV_PL1 * 8);
	}
	else
	{
		if (IS_MASK_SET(u8NV_Status, nv_driver_en))
		{
			PECI_WPL1_Buffer[PECI_NV_Buffer_Index]  = (NV_DPL1_45WCPU_DC_TABLE[0] * 8);
		}
		else
		{
			PECI_WPL1_Buffer[PECI_NV_Buffer_Index]  = (DPL1_45WCPU_DC_TABLE[0] * 8);
		}
	}

#endif // (HP_GAMING_MODEL)
}

/**
 * @brief Updates the PECI_WPL2_Buffer with appropriate PL2 (Power Limit 2) values
 *        based on the system's configuration and status.
 *
 * This function is specifically designed for HP gaming models and modifies
 * the PECI_WPL2_Buffer at the index specified by PECI_NV_Buffer_Index.
 * The value is determined based on the following conditions:
 * - If `u8WMI_NV_PL2` is non-zero, it is multiplied by 8 and used.
 * - If `u8WMI_NV_PL2` is zero and the `nv_driver_en` flag in `u8NV_Status` is set,
 *   the first value from `NV_DPL2_45WCPU_DC_TABLE` is multiplied by 8 and used.
 * - Otherwise, the first value from `DPL2_45WCPU_DC_TABLE` is multiplied by 8 and used.
 *
 * @note This function is only compiled and executed when the macro `HP_GAMING_MODEL`
 *       is defined.
 */
void Hook_2A_PL2_sPPT(void)
{
#if (HP_GAMING_MODEL)

	if (u8WMI_NV_PL2 != 0)
	{
		PECI_WPL2_Buffer[PECI_NV_Buffer_Index]  = (u8WMI_NV_PL2 * 8);
	}
	else
	{
		if (IS_MASK_SET(u8NV_Status, nv_driver_en))
		{
			PECI_WPL2_Buffer[PECI_NV_Buffer_Index]  = (NV_DPL2_45WCPU_DC_TABLE[0] * 8);
		}
		else
		{
			PECI_WPL2_Buffer[PECI_NV_Buffer_Index]  = (DPL2_45WCPU_DC_TABLE[0] * 8);
		}
	}

#endif // (HP_GAMING_MODEL)
}

/**
 * @brief Hook function for handling PL4 (Power Limit 4) and fPPT (Fast Package Power Tracking).
 *
 * This function is intended to provide custom handling or modifications
 * related to PL4 and fPPT mechanisms in the system. It is typically used
 * in the context of ACPI (Advanced Configuration and Power Interface)
 * operations for power management.
 *
 * @note Ensure that this hook is properly integrated with the system's
 *       power management framework to avoid unintended behavior.
 */
void Hook_2B_PL4_fPPT(void)
{
#if (HP_GAMING_MODEL)

	if (u8WMI_NV_PL4 != 0)
	{
		PECI_WPL4_Buffer[PECI_NV_Buffer_Index]  = (u8WMI_NV_PL4 * 8);
	}
	else
	{
		if (IS_MASK_SET(u8NV_Status, nv_driver_en))
		{
			PECI_WPL4_Buffer[PECI_NV_Buffer_Index]  = (NV_DPL4_45WCPU_DC_TABLE[0] * 8);
		}
		else
		{
			PECI_WPL4_Buffer[PECI_NV_Buffer_Index]  = (DPL4_45WCPU_DC_TABLE[0] * 8);
		}
	}

#endif // (HP_GAMING_MODEL)
}

#endif

#if (PLATFORM_ID == AMD_PLATFORM)
#if (HP_GAMING_MODEL)
/**
 * @brief Configures the AMD SPL (System Power Limit) on ECRAM 37 and sets the update time.
 *
 * This function sets up the AMD SPL value on ECRAM 37 and initializes the update time
 * for the AMD SPL to a predefined value.
 *
 * @note The update time is currently hardcoded to 2.
 */
void Hook_37_PL1_SPL(void)
{
	/* setup AMD SPL on ECRAM 37H value */
	/* setup AMD SPL update time */
	u8APML_Update_Time=2;
}

/**
 * @brief Configures the AMD sPPT (Static Power Performance Target) settings.
 *
 * This function sets up the AMD sPPT value on the ECRAM 38H register and
 * initializes the update time for AMD sPPT.
 *
 * @note The update time is set to a default value of 2.
 */
void Hook_38_PL2_sPPT(void)
{
	/* setup AMD sPPT on ECRAM 38H value */
	/* setup AMD sPPT update time */
	u8APML_Update_Time=2;
}

/**
 * @brief Configures AMD fPPT (Firmware Power Package Tracking) settings.
 *
 * This function sets up the AMD fPPT value on the ECRAM 39H register and
 * configures the update time for AMD fPPT.
 *
 * @note The update time is set to a default value of 2.
 */
void Hook_39_PL4_fPPT(void)
{
	/* setup AMD fPPT on ECRAM 39H value */
	/* setup AMD fPPT update time */
	u8APML_Update_Time=2;
}
#endif 	/* end of HP_GAMING_MODEL (OGH Gamming) */
#else

#if (HP_GAMING_MODEL)

/**
 * @brief Hook function to set the PL1 (Power Limit 1) value in the PECI_WPL1_Buffer.
 *
 * This function determines the PL1 value to be used based on the value of `u8WMI_OGH_PL1`.
 * If `u8WMI_OGH_PL1` is non-zero, it calculates the PL1 value by multiplying `u8WMI_OGH_PL1` by 8
 * and stores it in the `PECI_WPL1_Buffer` at the index specified by `PECI_OGH_Buffer_Index`.
 * If `u8WMI_OGH_PL1` is zero, it uses the first value from the `DPL1_45WCPU_AC_TABLE` array,
 * multiplies it by 8, and stores the result in the same buffer.
 *
 * @note This function assumes that `PECI_WPL1_Buffer`, `PECI_OGH_Buffer_Index`,
 *       `u8WMI_OGH_PL1`, and `DPL1_45WCPU_AC_TABLE` are properly defined and initialized elsewhere.
 */
void Hook_37_PL1_SPL(void)
{
	if (u8WMI_OGH_PL1 != 0)
	{
		PECI_WPL1_Buffer[PECI_OGH_Buffer_Index]  = (u8WMI_OGH_PL1 * 8);
	}
	else
	{
		PECI_WPL1_Buffer[PECI_OGH_Buffer_Index]  = (DPL1_45WCPU_AC_TABLE[0] * 8);
	}
}

/**
 * @brief Updates the PECI_WPL2_Buffer with the appropriate PL2 value.
 *
 * This function checks the value of the global variable `u8WMI_OGH_PL2` to determine
 * the source of the PL2 value. If `u8WMI_OGH_PL2` is non-zero, it calculates the PL2
 * value by multiplying `u8WMI_OGH_PL2` by 8 and stores it in the `PECI_WPL2_Buffer`
 * at the index specified by `PECI_OGH_Buffer_Index`. If `u8WMI_OGH_PL2` is zero, it
 * uses the first entry of the `DPL2_45WCPU_AC_TABLE` array, multiplies it by 8, and
 * stores the result in the same buffer.
 *
 * @note This function assumes that `PECI_WPL2_Buffer`, `PECI_OGH_Buffer_Index`,
 *       `u8WMI_OGH_PL2`, and `DPL2_45WCPU_AC_TABLE` are properly defined and
 *       initialized elsewhere in the program.
 */
void Hook_38_PL2_sPPT(void)
{
	if (u8WMI_OGH_PL2 != 0)
	{
		PECI_WPL2_Buffer[PECI_OGH_Buffer_Index]  = (u8WMI_OGH_PL2 * 8);
	}
	else
	{
		PECI_WPL2_Buffer[PECI_OGH_Buffer_Index]  = (DPL2_45WCPU_AC_TABLE[0] * 8);
	}
}

/**
 * @brief Hook function to set the PL4 (Power Limit 4) value in the PECI_WPL4_Buffer.
 *
 * This function determines the PL4 value to be used based on the value of `u8WMI_OGH_PL4`.
 * If `u8WMI_OGH_PL4` is non-zero, it calculates the PL4 value by multiplying it by 8
 * and assigns it to the `PECI_WPL4_Buffer` at the index specified by `PECI_OGH_Buffer_Index`.
 * Otherwise, it uses the first entry of the `DPL4_45WCPU_AC_TABLE` array, multiplies it by 8,
 * and assigns the result to the same buffer index.
 *
 * @note This function assumes that `PECI_WPL4_Buffer`, `PECI_OGH_Buffer_Index`,
 *       `u8WMI_OGH_PL4`, and `DPL4_45WCPU_AC_TABLE` are properly defined and initialized
 *       elsewhere in the code.
 */
void Hook_39_PL4_fPPT(void)
{
	if (u8WMI_OGH_PL4 != 0)
	{
		PECI_WPL4_Buffer[PECI_OGH_Buffer_Index]  = (u8WMI_OGH_PL4 * 8);
	}
	else
	{
		PECI_WPL4_Buffer[PECI_OGH_Buffer_Index]  = (DPL4_45WCPU_AC_TABLE[0] * 8);
	}
}
#endif //(HP_GAMING_MODEL)
#endif

/**
 * @brief Hook function for GPU Dx state handling.
 *
 * This function is intended to manage the GPU Dx state for the HP OGH system.
 * The original implementation does not check the adapter type when setting up
 * the GPU Dx state. The control of the GPU Dx state based on the adapter type
 * has been moved to `oem_gpu.c`.
 *
 * Note: The code for updating the GPU Dx state is currently commented out.
 */
void Hook_90_OGH_GPU_Dx(void)
{
	/* The HP OGH not check adapter type to setup GPU Dx state, change to
	 * oem_gpu.c to control GPU Dx with adapter type.
	 */
	//	u8BIOS_OGH_GPU_DX_STATE = u8OGH_GPU_DX_STATE;
}

/**
 * @brief Hook function for platform control.
 *
 * This function performs platform-specific control operations. It checks
 * if the button driver is enabled by evaluating the `u8PLATFORM_MISC` flag
 * with `button_driver_en`. If the `NV_DDS_SUPPORT` macro is defined, it
 * also sets the panel DDS mode by calling `SetPanelDDSMode()`.
 *
 * @note The behavior of this function depends on the `NV_DDS_SUPPORT` macro
 *       and the state of the `u8PLATFORM_MISC` flag.
 */
void Hook_50_PlatformControl(void)
{
	if (IS_MASK_SET(u8PLATFORM_MISC,button_driver_en))
	{
	}
}

#if (HP_BAT_CARE_SUPPORT)
/**
 * @brief Hook function for HP BHM (Battery Health Management) feature.
 *
 * This function adjusts the battery charge limits based on the HP BHM enable status.
 * If the HP BHM feature is enabled, it sets the high and low charge limits for the
 * battery's Relative State of Charge (RSOC). Otherwise, it resets the charge limits
 * and clears the HP fully charged system flag.
 *
 * @details
 * - When `hp_bhm_en` is set in `u8OGH_STATUS`, the RSOC charge high and low limits
 *   are set to 80%.
 * - If `hp_bhm_en` is not set, the RSOC charge limits are reset to 0, and the
 *   `HP_FullyCharged` flag in `u8HP_Sys_Flag` is cleared.
 *
 * @note The low charge limit is explicitly set to 80% as per HP's request.
 */
void Hook_51_HP_BHM(void)
{
	if (IS_MASK_SET(u8OGH_STATUS, hp_bhm_en))
	{
		u8BAT1_RSOC_Chg_HiLimit = 80;
		//u8BAT1_RSOC_Chg_LoLimit = 76;
		u8BAT1_RSOC_Chg_LoLimit = 80;		// For HP request
		/*
				if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_pin))
				{
					CheckBatteryRSOC();
				}
				else
				{
					//	CLEAR_MASK(u8HP_Sys_Flag,HP_FullyCharged);
				}
		*/
	}
	else
	{
		u8BAT1_RSOC_Chg_HiLimit = 0;
		u8BAT1_RSOC_Chg_LoLimit = 0;
		CLEAR_MASK(u8HP_Sys_Flag, HP_FullyCharged);
	}
}
#endif

#ifdef HP_LID_AUTO_WAKE_24C2
/**
 * @brief Handles the logic for the Lid Auto Resume feature.
 *
 * This function manages the state of the Lid Auto Resume feature based on
 * system status flags. It ensures that the feature is properly enabled or
 * disabled depending on specific conditions, such as:
 * - The HPIC0014 is functioning correctly.
 * - The F10 setup option "Auto Resume" is toggled from disabled to enabled.
 * - An EC reset occurs (including battery storage/ship mode).
 *
 * Functionality:
 * 1. If the `LID_auto_Resume_Enable` flag is set:
 *    - Checks if the backup flag `LID_auto_Resume_Enable_BK` is clear.
 *    - If clear, sets the backup flag and clears the `HP_BCU_ignoreResume` flag.
 * 2. If the `LID_auto_Resume_Enable` flag is not set:
 *    - Clears the backup flag `LID_auto_Resume_Enable_BK`.
 * 3. If the `LID_auto_Resume_driver` flag is set:
 *    - Clears the `HP_BCU_ignoreResume` flag.
 *
 * Flags used:
 * - `u8SYSTEM_STATUS`: Contains system status flags.
 * - `u8SYSTEM_FLAG3`: Contains additional system flags.
 * - `LID_auto_Resume_Enable`: Indicates if Lid Auto Resume is enabled.
 * - `LID_auto_Resume_Enable_BK`: Backup flag for Lid Auto Resume state.
 * - `LID_auto_Resume_driver`: Indicates driver-level Lid Auto Resume state.
 * - `HP_BCU_ignoreResume`: Flag to ignore resume operations.
 */
void Hook_5D_LidAutoResume(void)
{
	// The state should be load default to 嚙踝蕭No嚙踝蕭 if the HPIC0014 is working properly
	// or the F10 setup option Auto Resume is changed from disabled to enabled
	// or EC reset (also includes battery storage/ship mode).
	if (IS_MASK_SET(u8SYSTEM_STATUS,LID_auto_Resume_Enable))
	{
		if (IS_MASK_CLEAR(u8SYSTEM_STATUS,LID_auto_Resume_Enable_BK))
		{
			SET_MASK(u8SYSTEM_STATUS,LID_auto_Resume_Enable_BK);
			CLEAR_MASK(u8SYSTEM_FLAG3,HP_BCU_ignoreResume);
		}
	}
	else
	{
		CLEAR_MASK(u8SYSTEM_STATUS,LID_auto_Resume_Enable_BK);
	}

	if (IS_MASK_SET(u8SYSTEM_STATUS,LID_auto_Resume_driver))
	{
		CLEAR_MASK(u8SYSTEM_FLAG3,HP_BCU_ignoreResume);
	}
}
#endif // HP_LID_AUTO_WAKE_24C2

/**
 * @brief Controls the GPU state based on system flags and conditions.
 *
 * This function checks the status of the `dgpu_en` flag in `u8SYS_MISC1` to determine
 * whether the GPU should be enabled or not. If the flag is set, it clears the GPU read
 * fail counter and resets the `gpu_smbus_fail` flag in `u8SYS_MISC3`. Additionally, it
 * contains commented-out code for handling GPU Dx state updates, which may be platform-specific.
 * If the `dgpu_en` flag is not set, the GPU enable workaround timer is reset to 0.
 *
 * @note The commented-out section for updating GPU Dx state is specific to AMD platforms
 *       and may need to be enabled for such configurations.
 */
void Hook_43_GPUControl(void)
{
	if (IS_MASK_SET(u8SYS_MISC1,dgpu_en))
	{
		ClearGPUReadFailCounter();
		CLEAR_MASK(u8SYS_MISC3,gpu_smbus_fail);
		/*
		 * NV thought the GPU caused a Dx immediately then back to D1 to
		 * protect the unit. Remove send Dx notify when GPU turn on.
		 */
		//#if (PLATFORM_ID == AMD_PLATFORM)
		//		GpuSetDeviceState();				/* update GPU Dx state */
		//#endif
	}
	else
	{
		u8GPU_Enable_WA_Timer=0;
	}
}

/**
 * @brief Controls the power state of NVMe SSD devices for AMD platforms.
 *
 * This function manages the power-on sequence for SSD1 and SSD2 devices
 * using the D3 Cold control method specific to AMD platforms. It checks
 * if the D3 Cold enable flag and the power-on flag are set for each SSD,
 * and if so, powers on the respective SSD device.
 *
 * The function is only compiled and executed on AMD platforms
 * (PLATFORM_ID == AMD_PLATFORM).
 *
 * Flags checked:
 *   - SSD1_D3Cold_en, SSD1_Pwr_on: For SSD1
 *   - SSD2_D3Cold_en, SSD2_Pwr_on: For SSD2
 *
 * Power-on actions:
 *   - Calls SSD1_PWR_ON() or SSD2_PWR_ON() as appropriate.
 *
 * Note: This function is intended to be called by BIOS ASL and the operating system.
 */
void Hook_4D_DevControl(void)
{
#if (PLATFORM_ID == AMD_PLATFORM)

	/*
	 * The AMD NVME D3 Cold control method
	 * SSD power turn on by BIOS ASL and Call by O.S
	 */
	if (IS_MASK_SET(u8DEVICE_FLAG2,SSD1_D3Cold_en))
	{
		if (IS_MASK_SET(u8DEVICE_FLAG2,SSD1_Pwr_on))
		{
			SSD1_PWR_ON();
		}
	}

	if (IS_MASK_SET(u8DEVICE_FLAG2,SSD2_D3Cold_en))
	{
		if (IS_MASK_SET(u8DEVICE_FLAG2,SSD2_Pwr_on))
		{
			SSD2_PWR_ON();
		}
	}

#endif
}

/**
 * @brief Configures the AE register for specific functionality.
 *
 * This function sets up the AE register, which includes initializing
 * or configuring specific hardware-related features. In this case,
 * it is used to set up the keyboard light timeout functionality.
 *
 * @note Ensure that the necessary hardware components are initialized
 *       before calling this function.
 */
void Hook_Setup_AE_reg(void)
{
	/* setup keyboard light on timeout */
}

/**
 * @brief Hook function to handle PD (Power Delivery) High-Resolution Mode.
 *
 * This function is responsible for setting the high-resolution mode for
 * different PD types (TI_PD, IFX_PD, RTK_PD) based on the system's PD type.
 * It uses conditional compilation to include or exclude code based on
 * the TYPEC_PD_SUPPORT and TYPEC_PD_TYPE macros.
 *
 * The 2 Lane for resolution mode and USB
 * The 4 Lane for high-resolution mode and no USB
 *
 * @note For IFX_PD, the functionality depends on PD firmware version 2.14 or later.
 *
 * @details
 * - For each supported PD type, the function sets a flag (`NeedSetPD_0x51Reg`)
 *   in the `u8PDHighResolutionStatus` variable to indicate that the high-resolution
 *   mode needs to be set.
 * - Debugging information is logged using `EC6266_RamDebug(0x68)`.
 *
 * @pre Ensure that TYPEC_PD_SUPPORT and TYPEC_PD_TYPE macros are defined and
 *      configured correctly.
 *
 * @post The `u8PDHighResolutionStatus` variable is updated to reflect the
 *       high-resolution mode status for the corresponding PD type.
 */
void Hook_68_PDHiResMode(void)
{
#if (TYPEC_PD_SUPPORT)

	switch (System_Pd_type)
	{
#if (TYPEC_PD_TYPE & TI_PD)

	case TI_PD:
		SET_MASK(u8PDHighResolutionStatus,NeedSetPD_0x51Reg);
		break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

	case IFX_PD:
		/*
		 * F10 HI_RES, wait PD FW-v2.14 or later then this fuction workable.
		 */
		SET_MASK(u8PDHighResolutionStatus,NeedSetPD_0x51Reg);
		//	IfxSetPDAltModeHighResolutionMode();
		break;
#endif
#if (TYPEC_PD_TYPE & RTK_PD)

	case RTK_PD:
		SET_MASK(u8PDHighResolutionStatus,NeedSetPD_0x51Reg);
		break;
#endif
	}

	EC6266_RamDebug(0x68);
#endif
}

/**
 * @brief Hook function to handle BIOS mode initialization and system power state settings.
 *
 * This function initializes hardware for voltage control and sets the system power state
 * to factory mode if specific conditions are met. The behavior is dependent on the platform
 * and model configurations.
 *
 * @note This function is conditionally compiled based on the platform and model macros.
 *
 * Platform-specific behavior:
 * - For Intel platforms (`PLATFORM_ID == INTEL_PLATFORM`):
 *   - If `HP_GAMING_MODEL` is defined:
 *     - Checks if the `thermal_factory_mode` bit is set in `u8BIOS_OPTION_MODE` and sets
 *       the system power state to `PState_Factory_Mode` using `IntelSetSystemPowerState`.
 *   - If `HP_GAMING_MODEL` is not defined but `SUP_FA_PLX_CHANGE` is defined:
 *     - Performs the same check and action as above.
 *
 * Dependencies:
 * - `init_HW_VC()`: Initializes hardware voltage control.
 * - `IntelSetSystemPowerState()`: Sets the system power state.
 * - Macros: `PLATFORM_ID`, `HP_GAMING_MODEL`, `SUP_FA_PLX_CHANGE`, `thermal_factory_mode`,
 *   `u8BIOS_OPTION_MODE`, `PState_Factory_Mode`.
 */
void Hook_F9_BIOSMode(void)
{
	init_HW_VC();
#if (PLATFORM_ID == INTEL_PLATFORM)
#if (HP_GAMING_MODEL)

	if (IS_MASK_SET(u8BIOS_OPTION_MODE, thermal_factory_mode))
	{
		IntelSetSystemPowerState(PState_Factory_Mode);
	}

#else
#ifdef SUP_FA_PLX_CHANGE

	if (IS_MASK_SET(u8BIOS_OPTION_MODE, thermal_factory_mode))
	{
		IntelSetSystemPowerState(PState_Factory_Mode);
	}

#endif
#endif
#endif
#ifdef HP_GAMING_EXT_MCU_KEYBOARD
	SET_MASK(u8MCUKB_MISC1, MCUKB_UpdateControl);
#endif
}

#ifdef SUP_FA_LED_TEST_WA
void Hook_C7_LED_TEST(void)
{
	if (IS_MASK_SET(u8FACTORY_LED_TEST1, factory_led_mode))
	{
#ifdef SUP_KB_LED_PWR
		KB_LED_PWR_ON();
#ifdef SUP_KB_LED_PWR_DEBUG
		RamDebug(0xCC);
		RamDebug(0x06);
#endif
#endif //def SUP_KB_LED_PWR
	}
	else
	{
		if ((SystemIsS0) && (Read_LID()))
		{
#ifdef SUP_KB_LED_PWR
			KB_LED_PWR_OFF();
#ifdef SUP_KB_LED_PWR_DEBUG
			RamDebug(0xCB);
			RamDebug(0x06);
#endif
#endif
		}
		else
		{
#ifdef SUP_KB_LED_PWR
			KB_LED_PWR_ON();
#ifdef SUP_KB_LED_PWR_DEBUG
			RamDebug(0xCC);
			RamDebug(0x07);
#endif
#endif
		}
	}
}
#endif
/**
 * @brief Sets up the C8 register by initializing thermal tables.
 *
 * This function is responsible for preparing the system by initializing
 * two thermal tables, which are likely used for thermal management
 * or power-saving features.
 *
 * It calls the following functions:
 * - InitThermalTable1(): Initializes the first thermal table.
 * - InitThermalTable2(): Initializes the second thermal table.
 *
 * Ensure that these functions are properly implemented and that any
 * required preconditions are met before calling this function.
 */
void Hook_Setup_C8_reg(void)
{
	InitThermalTable1();
	InitThermalTable2();
}

/**
 * @brief Hook function to handle the full fan mode for HP gaming models.
 *
 * This function initializes thermal tables and updates the fan mode flags
 * based on the current state of the `FAN_FORCE_FULL_SPEED_EN` flag. It is
 * only executed if the `HP_GAMING_MODEL` macro is defined.
 *
 * @note The function checks and updates the `FAN_FORCE_FULL_SPEED_EN_LAST`
 *       flag to reflect the current state of the `FAN_FORCE_FULL_SPEED_EN` flag.
 *
 * Functionality:
 * - Initializes thermal tables by calling `InitThermalTable1()` and `InitThermalTable2()`.
 * - Checks if the `FAN_FORCE_FULL_SPEED_EN` flag is set in `u8MISC_FLAG1`.
 *   - If set, it sets the `FAN_FORCE_FULL_SPEED_EN_LAST` flag.
 *   - If not set, it clears the `FAN_FORCE_FULL_SPEED_EN_LAST` flag.
 *
 * Preconditions:
 * - The macro `HP_GAMING_MODEL` must be defined for this function to execute.
 */
void Hook_EC_OGHFullFanMode(void)
{
#if (HP_GAMING_MODEL)
	//	if(	IS_MASK_SET(u8MISC_FLAG1,FAN_FORCE_FULL_SPEED_EN) !=
	//	 	IS_MASK_SET(u8MISC_FLAG1,FAN_FORCE_FULL_SPEED_EN_LAST))
	{
		InitThermalTable1();
		InitThermalTable2();

		if (IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN))
		{
			SET_MASK(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN_LAST);
		}
		else
		{
			CLEAR_MASK(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN_LAST);
		}

	}
#endif
#if defined(SUPPORT_FAN_CLEAN) && defined(FAN_CLEAN_BY_EC)

	if (IS_MASK_SET(u8MISC_FLAG1, FAN_AUTO_CLEAN_EN)
			!= IS_MASK_SET(u8MISC_FLAG1, FAN_AUTO_CLEAN_EN_LAST))
	{
		u8FanAutoCleanCnt = 0;

		if (IS_MASK_SET(u8MISC_FLAG1, FAN_AUTO_CLEAN_EN))
		{
			SET_MASK(u8MISC_FLAG1, FAN_AUTO_CLEAN_EN_LAST);
		}
		else
		{
			CLEAR_MASK(u8MISC_FLAG1, FAN_AUTO_CLEAN_EN_LAST);
		}
	}

	if (IS_MASK_SET(u8MISC_FLAG1, FAN_CLEAN) && IS_MASK_SET(u8MISC_FLAG1, FAN_CLEAN_SUPPORT))
	{
		if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in)
				/* TODO: Add system overheat condition */
		   )
		{
			u8FanReverseCounter = 0;
			//CLEAR_MASK(u8MISC_FLAG1, FAN_CLEAN);
			/* Send Q-event to notify OGH */
			ECQEvent(Q_FAN_CLEAN_OVER_TEMP, SCIMODE_NORMAL);
		}
		else
		{
			u8FanReverseCounter = 30;
		}
	}

#endif
}

/**
 * @brief Hook function for handling HP Adapter ID in the system.
 *
 * This function is intended to provide a hook for managing the HP Adapter ID
 * when a Type-C PD (Power Delivery) charger is used. The implementation is
 * currently wrapped in a preprocessor directive and commented out, indicating
 * that it may be a placeholder for future functionality or requires specific
 * conditions to be enabled.
 *
 * @note The functionality is conditional on the macro `TYPEC_PD_CHARGER` being
 *       defined. If not defined, this function will not perform any operations.
 *
 * @remarks The commented-out code suggests potential functionality such as:
 *          - Setting a suitable adapter ID.
 *          - Calculating a smart adapter ID.
 *          - Configuring PD adapter overcurrent protection mode.
 */
void Hook_EA_HpAdapterId(void)
{
#if (TYPEC_PD_CHARGER)
	//u8SUITABLE_ADAPTER_ID = X3x_DefaultSystemPower; //X38 90W
	//u8SMART_ADAPTER_ID=u8Adapter_Id + (u8SUITABLE_ADAPTER_ID << 4);
	//SetPDAdpOcpMode();
#endif
}

/**
 * @brief Hook function for F2 device control.
 *
 * This function is responsible for setting up the device flag
 * to control the behavior of the F2 device. The specific details
 * of the device flag setup should be implemented within this function.
 *
 * @note Ensure that the necessary preconditions for device control
 * are met before invoking this function.
 */
void Hook_F2_DeviceControl(void)
{
	/* setup device flag */
}

/**
 * @brief Hook function for GPU ID initialization.
 *
 * This function performs various initialization tasks related to GPU ID,
 * including setting up thermal tables, debugging, and platform-specific
 * configurations.
 *
 * The following tasks are performed:
 * - Initializes the first thermal table by calling `InitThermalTable1()`.
 * - Initializes the second thermal table by calling `InitThermalTable2()`.
 * - Sends a debug signal with the code 0x54 using `EC6266_RamDebug()`.
 * - If thermistor support is enabled (`EC_THERMISTOR_SUPPORT`), initializes
 *   hardware voltage control by calling `init_HW_VC()`.
 * - If the platform is Intel (`PLATFORM_ID == INTEL_PLATFORM`), applies
 *   default TDP (Thermal Design Power) settings by calling `TDP_DefaultSetting()`.
 */
void Hook_54_GPUId(void)
{
	InitThermalTable1();
	InitThermalTable2();
	EC6266_RamDebug(0x54);
#if (EC_THERMISTOR_SUPPORT)
	init_HW_VC();
#endif
#if (PLATFORM_ID==INTEL_PLATFORM)
	TDP_DefaultSetting();
#endif
}

/**
 * @brief Hook function for CPU ID handling and initialization.
 *
 * This function performs platform-specific and thermal table initializations,
 * as well as optional thermistor support and TDP default settings based on
 * the platform ID and configuration macros.
 *
 * @note This function includes conditional compilation blocks to handle
 *       platform-specific features and configurations.
 *
 * Functionality:
 * - If the platform is Intel (`PLATFORM_ID == INTEL_PLATFORM`):
 *   - Calls `WABoardIdOverWrite()` for board ID overwriting.
 *   - Calls `TDP_DefaultSetting()` for default TDP settings.
 * - Initializes thermal tables by calling `InitThermalTable1()` and `InitThermalTable2()`.
 * - Logs debug information using `EC6266_RamDebug(0x53)`.
 * - If thermistor support is enabled (`EC_THERMISTOR_SUPPORT`):
 *   - Calls `init_HW_VC()` for hardware voltage/current initialization.
 */
void Hook_53_CPUId(void)
{
#if (PLATFORM_ID == INTEL_PLATFORM)
	WABoardIdOverWrite();
#endif
	InitThermalTable1();
	InitThermalTable2();
	EC6266_RamDebug(0x53);
#if (EC_THERMISTOR_SUPPORT)
	init_HW_VC();
#endif
#if (PLATFORM_ID==INTEL_PLATFORM)
	TDP_DefaultSetting();
#endif
#if (PLATFORM_ID==AMD_PLATFORM)
#ifdef SUP_AMD_CPU_ID
	AmdSetSystemPowerState(PState_WrECRAM_53H);
	ApuOcpLevelMethod(DPLX_SET_POWER_STATE);
#endif
#endif
}

/**
 * @brief Hook function to handle changes in NV (NVIDIA) driver status.
 *
 * This function monitors and updates the NV driver status flags and triggers
 * a system power state change if necessary. It is only compiled and executed
 * on Intel platforms, as determined by the PLATFORM_ID macro.
 *
 * @note This function is guarded by a preprocessor directive to ensure it is
 *       only included for Intel platforms.
 *
 * Functionality:
 * - Compares the current NV driver enable status (`nv_driver_en`) with the
 *   last known status (`nv_driver_en_last`).
 * - Updates the `nv_driver_en_last` flag to match the current status.
 * - Calls `IntelSetSystemPowerState` with `PState_NV_Status` to adjust the
 *   system power state if there is a change in the NV driver enable status.
 *
 * Preprocessor Macros:
 * - PLATFORM_ID: Used to determine the platform type.
 * - IS_MASK_SET: Macro to check if a specific bit is set in a variable.
 * - SET_MASK: Macro to set a specific bit in a variable.
 * - CLEAR_MASK: Macro to clear a specific bit in a variable.
 *
 * External Dependencies:
 * - IntelSetSystemPowerState: Function to set the system power state.
 *
 * Variables:
 * - u8NV_Status: A variable containing the NV driver status flags.
 * - nv_driver_en: Bit flag indicating the current NV driver enable status.
 * - nv_driver_en_last: Bit flag indicating the last known NV driver enable status.
 * - PState_NV_Status: Power state associated with NV driver status changes.
 */
void Hook_56_NV_Status(void)
{
#if (PLATFORM_ID == INTEL_PLATFORM)

	if (IS_MASK_SET(u8NV_Status, nv_driver_en_last) != IS_MASK_SET(u8NV_Status, nv_driver_en))
	{
		if (IS_MASK_SET(u8NV_Status, nv_driver_en))
		{
			SET_MASK(u8NV_Status, nv_driver_en_last);
		}
		else
		{
			CLEAR_MASK(u8NV_Status, nv_driver_en_last);
		}

		IntelSetSystemPowerState(PState_NV_Status);
	}

#endif
}

#if (MMIO_ECRAM_SUPPORT)
/**
 * @brief Handles memory-mapped ECRAM read and write operations.
 *
 * This function processes commands to read from or write to the ECRAM
 * based on the value of the global variable `u8MM_CMD`. It performs the
 * following operations:
 * - Reads a byte from the ECRAM at the specified offset and stores it in
 *   `u8MM_RData` if the command is `MM_CMD_R`.
 * - Writes a byte to the ECRAM at the specified offset using the value in
 *   `u8MM_WData` if the command is `MM_CMD_W`.
 * - Resets the command (`u8MM_CMD`) to 0 after processing.
 *
 * @note Debug messages are sent via UART if `UART_DEBUG` is defined.
 *       - For read operations, `TxMsg_MMIO_ECRAM_Read` is called.
 *       - For write operations, `TxMsg_MMIO_ECRAM_Write` is called.
 *
 * @global u8MM_CMD
 *        Command to indicate the operation type (read or write).
 * @global u8MM_Offset
 *        Offset within the ECRAM for the operation.
 * @global u8MM_RData
 *        Variable to store the data read from ECRAM.
 * @global u8MM_WData
 *        Data to be written to ECRAM.
 * @global ECRAM
 *        Base address of the ECRAM.
 */
void Handle_MM_ECRAM(void)
{
	if (u8MM_CMD != 0)
	{
		switch (u8MM_CMD)
		{
		case MM_CMD_R:
			Tmp_XPntr = (UINT8 *)(ECRAM + u8MM_Offset);
			u8MM_RData = *Tmp_XPntr;
#ifdef UART_DEBUG
			TxMsg_MMIO_ECRAM_Read(u8MM_Offset,u8MM_RData);
#endif
			break;

		case MM_CMD_W:
			Tmp_XPntr=(UINT8 *)(ECRAM+u8MM_Offset);
			*Tmp_XPntr = u8MM_WData;
#ifdef UART_DEBUG
			TxMsg_MMIO_ECRAM_Write(u8MM_Offset,u8MM_WData);
#endif
			break;
		}

		u8MM_CMD = 0;
	}
}
#endif

/**
 * @brief Hook function to handle 9F Alert Message.
 *
 * This function is responsible for handling the 9F Alert Message by performing
 * the following actions:
 * - Clears the number of consecutive fan errors by resetting `u8Fan_Error_Time` to 0.
 * - Resets the count of fan speed error status by setting `u8FanSpeed_Error_Time` to 0.
 *
 * Note:
 * - The BIOS is required to read the fan flag status and then clear this ECRAM.
 */
void Hook_9F_AlertMsg(void)
{
	/* Need BIOS to read fan flag status and then write clear this ECRAM */
	/* Clear the number of consecutive errors */
	u8Fan_Error_Time = 0;
	/* Reset count of fan error speed status */
	u8FanSpeed_Error_Time = 0;
}


/**
 * @brief Handles the ACPI Error 13 workaround.
 *
 * This function checks specific conditions related to the ACPI (Advanced Configuration
 * and Power Interface) system and performs actions to handle an error scenario. It
 * increments a debug timer counter and generates an ACPI interrupt if certain conditions
 * are met. If the counter exceeds a threshold, it resets the timer and sets a timeout flag.
 *
 * From ITE capture eSPI waceform experience -
 * When ACPI Error #13 happen, the host enable burst mode, but not handle
 * I/O 62/66 task (interrupt but other task) and host not get data over 5 sec
 * EC workaround is add SCI to host to handle I/O 62/66 every 100ms
 *
 * @details
 * - The function is triggered when the `acpi_os` bit in `u8SYS_MISC1` is set and the
 *   system is in the S0 state.
 * - If the debug timer is active (`u8ACPI_DebugTime_Start` is non-zero), the function
 *   increments the debug timer counter (`u8ACPI_DebugTime_Count`) up to a maximum value
 *   of 40.
 * - While the counter is below the threshold, an ACPI interrupt is generated using
 *   `ACPI_Gen_Int(ACPI_CMD_SCI)`.
 * - Once the counter reaches the threshold, the function:
 *   - Increments the timeout flag (`u8ACPI_DebugTimeOut_Flag`).
 *   - Resets the debug timer start flag (`u8ACPI_DebugTime_Start`) and counter
 *     (`u8ACPI_DebugTime_Count`).
 *
 * @note The commented-out code sections suggest additional functionality (e.g.,
 *       `Hook_SCION`, `WNCKR` delays, `Hook_SCIOFF`) that is currently disabled.
 */
#if (EC_ACPI_ERR13_RETRY)
void Hook_Acpi_Error_13_WA(void)
{
	if (IS_MASK_SET(u8SYS_MISC1, acpi_os) && SystemIsS0)
	{
		if (u8ACPI_DebugTime_Start)
		{
			if (u8ACPI_DebugTime_Count < 40)
			{
				u8ACPI_DebugTime_Count++;
				//Hook_SCION();
				//WNCKR = 0x00; /* Delay 15.26 us */
				//WNCKR = 0x00; /* Delay 15.26 us */
				//Hook_SCIOFF();
				ACPI_Gen_Int(ACPI_CMD_SCI);
			}
			else
			{
				u8ACPI_DebugTimeOut_Flag++;
				u8ACPI_DebugTime_Start = 0;
				u8ACPI_DebugTime_Count = 0;
			}
		}
	}
}
#endif
/*-----------------------------------------------------------------------------
 * End of OEM_ACPI.C */
