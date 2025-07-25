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

/*
 * @subroutine - Hook_ACPICommand
 * @function - Hook function of ACPI command
 * @upstream - By call
 * @input    - None
 * @return   - None
 * @note     - None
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

/*
 * @subroutine - OEM_ACPI_Gen_Int
 * @function - ResetSCIEvent
 * @upstream - By call
 * @input    - None
 * @return   - None
 * @note     - parameter "QEVENT_SCI" only, For a pulsed SCI
 */
void OEM_ACPI_Gen_Int(void)
{
	ACPI_Gen_Int(QEVENT_SCI);
}

/*
 * @subroutine - ResetSCIEvent
 * @function - ResetSCIEvent
 * @upstream - By call
 * @input    - None
 * @return   - None
 * @note     - None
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

/*
 * Reset SMI Event state machine
 */
void ResetSMIEvent(void)
{
}

/*
 * FUNCTION: ECQEvent - Setup cause flag for an SCI and start the ACPI_Timer.
 *
 * sci_number = 1 through 255.  The Host uses this number to determine the
 * cause of the SCI.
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

/*
 * When ACPI EC event occured, EC put the Q event to EC Event Buffer
 * and the event is pending and wait for Host access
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

/*
 * When Host (CMD 0x84) to access EC Q event, the function will get the Q event
 * from event buffer and send Q event to Host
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

/*
 * Read EC ram Space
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
	/* {&CPU_Family,    			Hook_Setup_AE_reg              	}, */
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
};

/*
 * Write EC ram space to trigger oem function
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
 * 0PDx EC RAM protect list.
 * (1) 0x58			- "u8CPU_TEMP"
 * (2) 0x69 bit6	- "bat1_valid			BIT6	// 1: for battery type valid"
 * (4) 0xFA~ 0xFF	- "EC_Ver_Ram_Buf"
 * (7) 0xBD			- "PD_IC_Type_BoardID".
 * (8) 0xBE/0xBF	- "PD_IC_Version1/2".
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

/*
 * Write EC ram Space with protect function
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

/*
 * Check SMI or SCI pending events if HOST not to query EC event
 */
void CheckPostponeEvent(void)
{
}

#if (ACPI_SMBUS_SUPPORT)
/*
 * Dummy function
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

/*
 * ACPI SMBus command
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

/*
 * ACPI SMBUS block write event
 */
UINT8 vOSSMbusWBlcok(void)
{
	return (bWSMBusBlock(uACPI_EC_SMBus.SMB_Channel, SMbusWBK, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_CMD, uACPI_EC_SMBus.SMB_DATA, uACPI_EC_SMBus.SMB_BCNT, 0));
}

/*
 * ACPI SMBUS block read event
 */
UINT8 vOSSMbusRBlcok(void)
{
	return (bRSMBusBlock(uACPI_EC_SMBus.SMB_Channel, SMbusRBK, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_CMD, uACPI_EC_SMBus.SMB_DATA, 0));
}

/*
 * ACPI SMBUS read UINT8 event
 */
UINT8 vOSSMbusRByte(void)
{
	return (bRWSMBus(uACPI_EC_SMBus.SMB_Channel, SMbusRB, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_CMD, uACPI_EC_SMBus.SMB_DATA, 0));
}

/*
 * ACPI SMBUS read word event
 */
UINT8 vOSSMbusRWord(void)
{
	return (bRWSMBus(uACPI_EC_SMBus.SMB_Channel, SMbusRW, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_CMD, uACPI_EC_SMBus.SMB_DATA, 0));
}

/*
 * ACPI SMBUS write UINT8 event
 */
UINT8 vOSSMbusWByte(void)
{
	return (bRWSMBus(uACPI_EC_SMBus.SMB_Channel, SMbusWB, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_CMD, uACPI_EC_SMBus.SMB_DATA, 0));
}

/*
 * ACPI SMBUS write word event
 */
UINT8 vOSSMbusWWord(void)
{
	return (bRWSMBus(uACPI_EC_SMBus.SMB_Channel, SMbusWW, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_CMD, uACPI_EC_SMBus.SMB_DATA, 0));
}

/*
 * ACPI SMBUS send UINT8 event
 */
UINT8 vOSSMbusSByte(void)
{
	return (bSMBusSendByte(uACPI_EC_SMBus.SMB_Channel, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_DATA[0]));
}

/*
 * ACPI SMBUS receive UINT8 event
 */
UINT8 vOSSMbusCByte(void)
{
	return (bSMBusReceiveByte(uACPI_EC_SMBus.SMB_Channel, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_DATA));
}

/*
 * Dummy function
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

/*
 * ACPI Smart selectot command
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

/*
 * PCU read command
 */
void ReadPCUCmd(void)
{
	if (uACPI_EC_SMBus.SMB_CMD<0x06)
	{
		(ReadPCUComd_table[uACPI_EC_SMBus.SMB_CMD])();
	}
}

/*
 * PCU read smart slector command 0x01
 */
void ReadPCUCmd01_GSSS(void)
{
	//GetSelectorState();
	//SMB_BCNT = 0x02;
	//SMB_DATA = SELECTOR_STATE1;
	//SMB_DATA1 = SELECTOR_STATE2;
}

/*
 * PCU write smart slector command 0x22 : reboot
 */
void WPCmd22_Reset(void)
{
	RetWSelectorACK();
	Oem_RequestTriggerS0S5(SC_SelectorRSTCmd, TurnOffRVCC);
	BRAM[63]=0x55;
	u8EC_WDT_Reset = 1;
}

/*
 * PCU write smart slector command 0x2E : bat1 learning
 */
void WPCmd2E_AutoA(void)
{
	if (uACPI_EC_SMBus.SMB_DATA[0]==0x01)
	{
	}
	else
	{
	}

	RetWSelectorACK();
}

/*
 * PCU write smart slector command 0x2E : bat2 learning
 */
void WPCmd2F_AutoB(void)
{
	if (uACPI_EC_SMBus.SMB_DATA[0]==0x01)
	{
	}
	else
	{
	}

	RetWSelectorACK();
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
	WPCmd2E_AutoA,          	/* 0x2E do a learning cycle of ABAT */
	WPCmd2F_AutoB           	/* 0x2F do a learning cycle of BBAT */
};

/*
 * PCU write smart slector command
 */
void WritePCUCmd(void)
{
	if ((0x20<=uACPI_EC_SMBus.SMB_CMD) &&(uACPI_EC_SMBus.SMB_CMD<=0x2F))
	{
		(WritePCUComd_table[(uACPI_EC_SMBus.SMB_CMD-0x20)])();
	}
	else if (uACPI_EC_SMBus.SMB_CMD==0x01)
	{
		RetWSelectorACK();
	}
	else if (uACPI_EC_SMBus.SMB_CMD==0x02)
	{
	}
}

/*
 * ODM command to enable/disable, no use
 */
void WritePCUCmd23_SMI(void)
{
	RetWSelectorACK();
}

/*
 * Acknowledge for smart selector write command
 */
void RetWSelectorACK(void)
{
	uACPI_EC_SMBus.SMB_DATA[0] = 0xFA;
	uACPI_EC_SMBus.SMB_BCNT = 0x01;
	uACPI_EC_SMBus.SMB_PRTC = 0x00;
}
#endif


/*
 * Command 55H :
 */
void ACPI_Cmd_55(void)
{
	PM1DO=0xFA;
}

/*
 * Command 5BH : In OOBE state
 */
void ACPI_Cmd_5B_OOBE(void)
{
	/*
	 * set OOBE flag when force on keyboard back light in OOBE!!
	 */
	SET_MASK(u8SYSTEM_FLAG1, oobe_kbled_status);
	SET_MASK(u8SYS_MODEL, oobe_status);;
#if (HP_GAMING_EXT_MCU_KEYBOARD)

	if (u8SKU_ID == PerKey)
	{
		MCUKB_backlihgtOn();
	}
	else
#endif
	{
#if (LIGHTING_CONTROL)

		/* For OGH get KB brightness status */
		if ((u8SKU_ID == FourZone_RGB) || (u8SKU_ID == OneZone_RGB))
		{
			KBLedPowerInit();
			u8Wmi_Brightness = 100;
			u8Wmi_Brightness_ON_OFF = (OMCC_ON_OFF + u8Wmi_Brightness);
			u8Wmi_Brightness_ON_OFF_back= (OMCC_ON_OFF + u8Wmi_Brightness);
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
}

/*
 * Handle ACPI command 5X
 */
void Hook_Oem_5X_Command(UINT8 acpi_cmd)
{
	switch (acpi_cmd & 0x0F)
	{
	case 0x05 :
		ACPI_Cmd_55();
		break;

	case 0x0B :
		ACPI_Cmd_5B_OOBE();
		break;
	}
}

/*
 * Command 70H : Enter Lid Debug Mode
 */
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
		TS_PWR_ON();
		SET_MASK(u8PLATFORM_MISC, touch_screen_en);
		/* enable TP wake */
		TP_DISABLE_OFF();
		/* 0: already send */
		CLEAR_MASK(u8KBTP_MISC1, tpd_send_ok);
#ifdef SUP_KB_LED_PWR
		KB_LED_PWR_ON();
#endif
	}
}

/*
 * Command 71H : Exit Lid Debug mode and configure by lid status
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
		TS_PWR_OFF();
		CLEAR_MASK(u8PLATFORM_MISC, touch_screen_en);
		/* disable TP */
		TP_DISABLE_ON();
		/* 1: already send disable scan */
		SET_MASK(u8KBTP_MISC1, tpd_send_ok);
#ifdef SUP_KB_LED_PWR
		KB_LED_PWR_OFF();
#endif
	}
	else
	{
		/* if LID_EC is high state */
		LID_CONTROL_Open();
		CLEAR_MASK(u8EVENT_STATUS, evt_lid);
		/* Set the LID status is open. */
		CLEAR_MASK(u8EVENT_STATUS, evt_lid_quick);
		TS_PWR_ON();
		SET_MASK(u8PLATFORM_MISC, touch_screen_en);
		/* enable TP wake */
		TP_DISABLE_OFF();
		/* 0: already send */
		CLEAR_MASK(u8KBTP_MISC1, tpd_send_ok);
#ifdef SUP_KB_LED_PWR
		KB_LED_PWR_ON();
#endif
	}

	/*
	 * This purpose instead of gathering physical LID_EMU status.
	 * For factory lid test
	 */
	ECQEvent(Q_LID_SWITCH_EVENT, SCIMODE_NORMAL);
}

/*
 * Command 73H : setup battery capacity of factory test
 */
void ACPI_Cmd_73(void)
{
	PM1Step = 0x01;
}

void ACPI_Cmd_73Data(void)
{
	if (PM1Step == 1)
	{
		SendFromAcpi(Hook_ReadMapECSpace(PM1Data));
	}

	u8Mfg_RSOC = (PM1Data & 0x7F);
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
		ACPI_Cmd_73();
		break;
	}
}

/*
 * Command 84H :
 */
void ACPI_Oem_Cmd_84(void)
{
	/*
	MRESET_OFF();
	DelayXms(50);
	MRESET_ON();

	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x84);
	*/
}

/*
 * Command 85H : Disable intel ME
 */
void ACPI_Cmd_85_Disable_Intel_ME(void)
{
	BRAM[62] = 0x55;            /* Disable ME function */
}

/*
 * Command 86H - enter ACPI OS mode
 */
void ACPI_Cmd_86_Enter_Acpi(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x86);
	ResetSCIEvent();
	SET_MASK(u8SYS_MISC1,acpi_os);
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
	u8HP_OGH_TIMER = T_OGH_1ST_RUN_TIME;
}

/*
 * Command 87H - exit ACPI OS mode
 */
void ACPI_Cmd_87_Exit_Acpi(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x87);
	CLEAR_MASK(u8SYS_MISC1,acpi_os);
}

/*
 * Command 89H - EC Software Mirror
 */
void ACPI_Cmd_89_Soft_Mirror(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x89);
	SET_MASK(u8EVT_Status1,EC_SW_Mirror);
}

/*
 * Command 8AH - EC cold start test
 */
void ACPI_Cmd_8A_Coldboot(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x8A);
	Oem_TriggerS0S5(SC_ACPICmd8A, TurnOffRVCC);
	u8EC_Auto_Power_On = 1;
}

/*
 * Command 8BH - EC normal shutdowm test
 */
void ACPI_Cmd_8B_EC_Shutdown(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x8B);
	/* set sleep type is S5 */
	u8SLEEP_TYPE = 0x05;
	Oem_TriggerS0S5(SC_ACPICmd8B, TurnOffRVCC);
}

/*
 * Command 8CH - EC watchdog reboot test
 * Flow : S0 -> S5 -> watchdog -> restart (S0)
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

/*
 * Command 8DH - EC watchdog shutdowm test
 * Flow : S0 -> S5 -> watchdog
 */
void ACPI_Cmd_8D_Sleepboot(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x8D);
	BRAM[63]=0x00;
	Oem_TriggerS0S5(SC_ACPICmd8D, TurnOffRVCC);
	u8EC_WDT_Reset = 1;
}

/*
 * Command 8EH - Enable SMBUS debug mode
 */
void ACPI_Cmd_8E_Smbus_Debug(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x8E);
	SET_MASK(UtilityFlag, SMBusDebug);
}

/*
 * Command 8FH - Disable SMBUS debug mode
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
	case 0x04 :
		ACPI_Oem_Cmd_84();
		break;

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

/*
 * Command 94H : Turn Fan Full on
 */
void ACPI_Cmd_94_Turn_Full_Fans(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x94);
	Fan1FullOn();            // For flash
	Fan2FullOn();
}

/*
 * Command 95H : APU initialize done (AMD platform)
 */
void ACPI_Cmd_95_Apu_Init(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x95);
	SET_MASK(u8BIOS_Dbg_Flag,BIOS_APU_INIT_Done);
}

/*
 * Command 97H : Enable/Disable Touchpad function
 */
void ACPI_Cmd_97(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x97);
	PM1Step = 0x01;
}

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


/*
 * Command 98H : write HW protection of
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

/*
 * Command 9AH : enable ship mode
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

/*
 * Command 9BH : battery disable ship mode
 */
void ACPI_Cmd_9B_Disable_Ship_Mode(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x9B);
#ifdef HP_BAT_SHIP_MODE
	ShipMode_Off();
#endif
}

/*
 * Command 9CH : battery enter ship mode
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
/*
 * Command B4H : battery safy charging lock function
 */
void ACPI_Cmd_B4_Bat_Safy_Charge(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0xB4);
	CLEAR_MASK(u8BAT1_Safty_Status,SafyChgLock);
	CLEAR_MASK(u8BAT1_Safty_Status,SaftChgLockatFirst);
	Oem_TriggerS0S5(SC_ACPICmdB4, TurnOffRVCC);
	u8EC_Auto_Power_On = 1;
}
#endif

/*
 * Command B6H :  For HP PC Beep Sound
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

/*
 * Command C0H : MCU update
 */
void ACPI_Cmd_C0_mcu_update(void)
{
}

/*
 * oem command 0xCx
 */
void hook_oem_Cx_command(UINT8 acpi_cmd)
{
	switch (acpi_cmd & 0x0F)
	{
	case 0x00 :
		ACPI_Cmd_C0_mcu_update();
		break;
	}
}

/*
 * Command D8H : BIOS flash update
 */
void ACPI_Cmd_D8_BIOS_Update(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0xD8);
	Fan1FullOn();
	Fan2FullOn();
	RamProgram(0X66, FlashBIOS);
}

/*
 * Command DDH : BIOS ESCD flash update
 */
void ACPI_Cmd_DD_BIOS_ESCD_Update(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0xDD);
	DNBSWON_OFF();
	u16PSW_Timer = T_PSWOFF;
	RamProgram(0X66, UpdateESCD);
}

/*
 * Command DEH : Turn off Touch screen module power
 */
void ACPI_Cmd_DE_Touchpad_Disable(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0xDE);
	TS_PWR_OFF();
	CLEAR_MASK(u8PLATFORM_MISC, touch_screen_en);
}

/*
 * Command DFH : Turn on Touch screen module power
 */
void ACPI_Cmd_DF_Touchpad_Enable(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0xDF);
	TS_PWR_ON();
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
		ACPI_Cmd_DC();
		break;

	case 0x0D :
		ACPI_Cmd_DD_BIOS_ESCD_Update();
		break;

	case 0x0E :
		ACPI_Cmd_DE_Touchpad_Disable();
		break;

	case 0x0F :
		ACPI_Cmd_DF_Touchpad_Enable();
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
		hook_oem_Cx_command(p_PM1Cmd);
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


/*
 * System shutdown  FIFO, to store 8 shutdown for debugging
 */
void ShutdownCauseFIFO(unsigned char ShutDnID)		// [CHECKED]
{
	UINT8 i;

	/* Shutdown FIFO shift */
	for (i = 7; i > 0; i--)
	{
		ShutDnArray[i] = ShutDnArray[i-1];
		/* update shutdown code to RTC RAM */
		BRAM0[SHUTDOWM_BASE+i] = BRAM0[SHUTDOWM_BASE+i-1];
	}

	ShutDnArray[0] = ShutDnID;
	u8SHUTDOWN_CAUSE = ShutDnID;
	u8ShutDown_Cause1 = ShutDnID;
	/* update shutdown code to RTC RAM */
	BRAM0[SHUTDOWM_BASE] = ShutDnID;
}

/*
 * ACPI Write ECRAM 0x95 to reload Thermal table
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

/*
 * ACPI Write ECRAM 0xA1 to confirm CPU Tjmax
 */
void Hook_A1_CpuType(void)
{
	CheckCPUTjmaxID();
}

/*
 * ACPI Write ECRAM 0xA7 to reload thermal table and HW shotdown protect
 */
void Hook_A7_MultiSku(void)
{
	InitThermalTable1();
	InitThermalTable2();
	EC6266_RamDebug(0xA7);
#if (EC_THERMISTOR_SUPPORT)
	init_HW_VC();
#endif
#if (PLATFORM_ID==INTEL_PLATFORM)
	TDP_DefaultSetting();
#endif
}

/*
 * ACPI Write ECRAM 0xA8 to ????
 */
void Hook_A8_McppWA(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8MCPP_WA, autopoweron_in_s5))
	{
		u8Reboot_WDT_Timeout_Time = 30;
	}

	EC6266_RamDebug(0xA8);
}

/*
 * The ECRAM 0xAA use to display on/off for M.S UUID Function #3 (display off)
 * and Function #4 (display on)
 */
void Hook_AA_MsUuidF34(void)
{
	if (IS_MASK_SET(u8HP_WMI0,sys_screen_on))
	{
		/* MSFT MS UUID function #4 - Display On */
#if (PLATFORM_ID==AMD_PLATFORM)
		/* 1. Change to normal power LED */
		LED_DimmingMode_Disable();
		PWRLED1_GPIO();
		PWRLED1_ON();
		/* 2. Restore CAPLED status		*/
		OEM_Write_Leds(Led_Data);
		/* 3. Turn on keyboard backlight */
		CLEAR_MASK(u8KBLed_Event,CS_Leave_LED);
#ifdef SUP_FN_MAJOR_HOTKEY

		if (IS_MASK_CLEAR(u8SYS_MISC1,action_key_en))
		{
			/* Action mode is disable, FN Lock is turn on */
			FNLK_LED_ON();
		}
		else
		{
			FNLK_LED_OFF();
		}

#else

		/* 4. setup Fn Lock LED */
		if (IS_MASK_CLEAR(u8SYS_MISC1, action_key_en))
		{
			/* Action mode is disable, FN Lock is turn on */
			FNLK_LED_OFF();
		}
		else
		{
			FNLK_LED_ON();
		}

#if (TYPEC_PD_SUPPORT)
		oem_pd_S3ToS0();
#endif
#endif
		/* 5. setup touchpad disable led */
		SetupTouchpadLed();
		/* 6. add turn on panel backlight */
		//wait		IO_EC_BKOFF_ON();
		InitThermalTable1();
		InitThermalTable2();
		ApuOcpLevelMethod(DPLX_SET_POWER_STATE);
#if (nVidia_DBDC_SUPPORT)
		GpuDynamicBoostEvent();
#endif
#if (PLATFORM_ID==AMD_PLATFORM)

		if (pPPM.pUCSI->unCCI.byte[3] || pPPM.pUCSI->unCCI.byte[0])
		{
			ucsi_opm_set_alert();
		}

#endif
#else
#ifdef HP_CONNECTEDSTANDBY

		if (u8Cs_Entry_LedOff && (!u8HOST_CS_FLAG))
		{
			/* Not in CS mode */
			u8Cs_Entry_LedOff = 0;
		}

		u16PanelOff_LEDOff_Time = 200;
		TS_PWR_ON();
#endif /*HP_CONNECTEDSTANDBY*/
#endif

		if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE,thermal_factory_mode))
		{
			u8HP_OGH_TIMER = T_OGH_1ST_RUN_TIME;
		}
	}
	else
	{
		/* MSFT MS UUID function #3 - Display Off */
	}
}

/*
 * The ECRAM 0xCA use to display on/off for M.S UUID Function #5 (lowest power
  * state entry) and Function #6 (lowest power state exit)
 */
void Hook_CA_MsUuidF56(void)
{
#if (PLATFORM_ID==AMD_PLATFORM)

	if (u8HOST_CS_FLAG)
	{
		/* enter lowest power state entry */
		/* 1. Start Dimming power LED */
		if (IS_MASK_CLEAR(u8EVENT_STATUS, evt_lid))
		{
			LED_DimmingMode_Enable();
		}

		/* 2. Turn off KBC CAP_LK LED/MUM_LK LED */
		CAPLED_OFF();
		NUMLED_OFF();
		/* 3. Turn off keyboard backlight */
		SET_MASK(u8KBLed_Event,CS_Leave_LED);
		/* 4. Turn off Touchpad disable LED */
		TP_LED_OFF();
#ifdef AMD_MODERN_STANDBY_S3
#if (TYPEC_PD_TYPE)
		/* Khalilah Projects need follow common spec blink in MS function #5 */
		oem_pd_S0ToS3();
#endif
#endif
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
		/*
		 * Reload IR Thermal Table after M.S fn-6 (Exit deep sleep)
		 * The Thermal Table initialize at IR sensor initialize done not
		 * at this moment.
		 */
		Init_OST_IR_Sensor();
#endif
	}

#endif
}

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

#endif
}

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

#endif
}

#if (PLATFORM_ID == AMD_PLATFORM)
void Hook_29_PL1_SPL(void)
{
	if (u8DPLX==0)
	{
		SET_MASK(u8NV_DB20_Status, NV_DB20_SPL);
		u8APML_Update_Time=2;
	}
}

void Hook_2A_PL2_sPPT(void)
{
	if (u8DPLX==0)
	{
		SET_MASK(u8NV_DB20_Status, NV_DB20_sPPT);
		u8APML_Update_Time=2;
	}
}

void Hook_2B_PL4_fPPT(void)
{
	if (u8DPLX==0)
	{
		SET_MASK(u8NV_DB20_Status, NV_DB20_fPPT);
		u8APML_Update_Time=2;
	}
}
#else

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
void Hook_37_PL1_SPL(void)
{
	u8APML_Update_Time=2;
}

void Hook_38_PL2_sPPT(void)
{
	u8APML_Update_Time=2;
}

void Hook_39_PL4_fPPT(void)
{
	u8APML_Update_Time=2;
}
#endif 	/* end of HP_GAMING_MODEL (OGH Gamming) */
#else

#if (HP_GAMING_MODEL)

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



/*
 * ACPI Write ECRAM 0x50 to ????
 */
void Hook_50_PlatformControl(void)
{
	if (IS_MASK_SET(u8PLATFORM_MISC,button_driver_en))
	{
	}
}

#if (HP_BAT_CARE_SUPPORT)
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
void Hook_5D_LidAutoResume(void)
{
	// The state should be load default to ��No�� if the HPIC0014 is working properly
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


/*
 * ACPI Write ECRAM 0x43 to clear GPU temperature read Error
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

/*
 * ACPI Write ECRAM 0x4D to control device state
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
#if HP_PLN_SUPPORT
			NVMe_SSD_PLN_Mode(pln_Mode_ssd1_on);
#else
			SSD1_PWR_ON();
#endif
		}
	}

	if (IS_MASK_SET(u8DEVICE_FLAG2,SSD2_D3Cold_en))
	{
		if (IS_MASK_SET(u8DEVICE_FLAG2,SSD2_Pwr_on))
		{
#if HP_PLN_SUPPORT
			NVMe_SSD_PLN_Mode(pln_Mode_ssd2_on);
#else
			SSD2_PWR_ON();
#endif
		}
	}

#endif
}


/*
 * ACPI Write ECRAM 0xAE to
 */
void Hook_Setup_AE_reg(void)
{
}

/*
 * ACPI Write ECRAM 0x68 to setup PD 2/4 Lane Hi-Resolution mode in PD
 */
void Hook_68_PDHiResMode(void)
{
#if (TYPEC_PD_SUPPORT)

	switch (System_Pd_type)
	{
#if (TYPEC_PD_TYPE & TI_PD)

	case TI_PD:
		SET_MASK(u8PDHighResolutionStatus,NeedSetPD_0x51Reg);
		//TiSetPDAltModeHighResolutionMode();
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

/*
 * ACPI Write ECRAM 0xF9 to setup HW thermal protect mode in Normal/factory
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
}

/*
 * ACPI Write ECRAM 0xC8 to setup Thermal table
 */
void Hook_Setup_C8_reg(void)
{
	InitThermalTable1();
	InitThermalTable2();
}

/*
 * ACPI Write ECRAM 0xEC to setup OGH Fan Full Mode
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
}

/*
 * ACPI Write ECRAM 0xEA to setup Smart Adapter ID
 */
void Hook_EA_HpAdapterId(void)
{
#if (TYPEC_PD_CHARGER)
	//u8SUITABLE_ADAPTER_ID = X3x_DefaultSystemPower; //X38 90W
	//u8SMART_ADAPTER_ID=u8Adapter_Id + (u8SUITABLE_ADAPTER_ID << 4);
	//SetPDAdpOcpMode();
#endif
}

/*
 * ACPI Write ECRAM 0xF2 to
 */
void Hook_F2_DeviceControl(void)
{
}

/*
 * ACPI Write ECRAM 0x54 to reload thermal table, HW protect and TDP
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

/*
 * ACPI Write ECRAM 0x53 to reload thermal table, HW protect and TDP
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
}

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
/*
 * ACPI ECRAM access function via memory map ram space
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

/*
 * ACPI Write ECRAM 0x9F to Clear Fan Error Count
 */
void Hook_9F_AlertMsg(void)
{
	/* Need BIOS to read fan flag status and then write clear this ECRAM */
	/* Clear the number of consecutive errors */
	u8Fan_Error_Time = 0;
	/* Reset count of fan error speed status */
	u8FanSpeed_Error_Time = 0;
}

/*
 * From ITE capture eSPI waceform experience -
 * When ACPI Error #13 happen, the host enable burst mode, but not handle
 * I/O 62/66 task (interrupt but other task) and host not get data over 5 sec
 * EC workaround is add SCI to host to handle I/O 62/66 every 100ms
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
