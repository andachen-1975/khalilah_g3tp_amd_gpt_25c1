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
void MsgOut_QEvent(UINT8 sci_number)
{
	if (IS_MASK_SET(u8Uart_Msg_IO_Flag,Msg_QEvt))
	{
		my_print2(0,"-QEvt 0x%x \n\r ",(unsigned int)sci_number);
	}
}
#endif

void Hook_Setup_AA_reg(void);
void Hook_Setup_CA_reg(void);
void Hook_Setup_29_reg(void);
void Hook_Setup_2A_reg(void);
void Hook_Setup_2B_reg(void);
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
	OSSMbusCmd();      	/* ACPI SMBus command */
#endif
#if (ACPI_SMSELECTOR)
	ECSelectorComd();   	/* Selector command */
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
		if (IS_MASK_CLEAR(u8Sys_Ctrl1,acpi_os))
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
		if (IS_MASK_CLEAR(u8Sys_Ctrl1,acpi_os))
		{
			return;
		}
	}

#endif
#ifdef UART_DEBUG
	MsgOut_QEvent(sci_number);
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
	UINT8 sci_number;
#if (ACPI_QEVENT_PEND)

	if (IS_MASK_SET(u8Sys_Ctrl1,acpi_os)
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
	{&u8Sys_Err_Led,            Cmd81_6A_SetSystemErrorLEDPattern   },
	{&u8PsTime_DataIndex,  		SetPeakShiftData                    },
	{&u8BIOS_Cmd,             	DisablePowerButton                  },
#if (EC_HP_WMI07_SUPPORT && BAT_CHARGER_SUPPORT)
	{&u8BAT1_Info_Cmd,         	Bat1Information                     },
#endif
	{&u8KB_Id,                 	Hook_Setup_Scanner_Pntr             },
	{&u8Sys_Ctrl5,             	Hook_Setup_A1_reg                   },
	{&u8Thermal_Mode,          	Hook_Setup_95_reg                   },
	{&u8Multiple_Sku,           Hook_Setup_A7_reg                   },
	{&u8Mcpp_Wa,               	Hook_Setup_A8_reg                   },
	{&u8HP_WMI0,              	Hook_Setup_AA_reg                   },
	{&u8Bios_Option_Mode,      	Hook_Setup_F9_reg                   },
	{&u8Suitable_Adapter_Id,	Hook_Setup_EC_reg                   },
	{&u8Device_Flag1,          	Hook_Setup_F2_reg                   },
	{&u8Platform_Ctrl,        	Hook_Setup_50_reg                   },
	{&u8Sys_Ctrl1,            	Hook_Setup_68_reg                   },
	{&u8Sys_Ctrl1,         		Hook_Setup_43_reg                   },
	/* {&CPU_Family,    			Hook_Setup_AE_reg              		}, */
	{&u8CPU_ID,           		Hook_Setup_53_reg                  	},
	{&u8GPU_ID,           		Hook_Setup_54_reg                  	},
	{&u8Fan_AlertMsg,           Hook_Setup_9F_reg                  	},
	{&u8Host_CS_Flag,           Hook_Setup_CA_reg                  	},
#if (PLATFORM_ID == AMD_PLATFORM)
	{&u8WMI_NV_SPL,           	Hook_Setup_29_reg                  	},
	{&u8WMI_NV_sPPT,           	Hook_Setup_2A_reg                  	},
	{&u8WMI_NV_fPPT,           	Hook_Setup_2B_reg                  	},
#else
	{&u8WMI_NV_PL1,           	Hook_Setup_29_reg                  	},
	{&u8WMI_NV_PL2,           	Hook_Setup_2A_reg                  	},
	{&u8WMI_NV_PL4,           	Hook_Setup_2B_reg                  	},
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
 * (1) 0x58			- "u8CPU_temp"
 * (2) 0x69 bit6	- "bat_valid			BIT6	// 1: for battery type valid"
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
	0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x00,0xFF,0xFF,0xFF,	/* 0xE0 */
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

		if (IS_MASK_CLEAR(u8Sys_Ctrl1,acpi_os))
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
#if (ITEMCU_UPDATE_SUPPORT)

	if ((uACPI_EC_SMBus.SMB_Channel == 0x03)&&((uACPI_EC_SMBus.SMB_ADDR==0x98)||(uACPI_EC_SMBus.SMB_ADDR==0x9A)))
	{
		return (Oem_iTEMCU_acpi_smbus_transfer(SMbusWBK));
	}
	else
#endif
	{
		return (bWSMBusBlock(uACPI_EC_SMBus.SMB_Channel, SMbusWBK, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_CMD, uACPI_EC_SMBus.SMB_DATA, uACPI_EC_SMBus.SMB_BCNT, 0));
	}
}

/*
 * ACPI SMBUS block read event
 */
UINT8 vOSSMbusRBlcok(void)
{
#if (ITEMCU_UPDATE_SUPPORT)

	if ((uACPI_EC_SMBus.SMB_Channel == 0x03)&&((uACPI_EC_SMBus.SMB_ADDR==0x98)||(uACPI_EC_SMBus.SMB_ADDR==0x9A)))
	{
		return (Oem_iTEMCU_acpi_smbus_transfer(SMbusRBK));
	}
	else
#endif
	{
		return (bRSMBusBlock(uACPI_EC_SMBus.SMB_Channel, SMbusRBK, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_CMD, uACPI_EC_SMBus.SMB_DATA, 0));
	}
}

/*
 * ACPI SMBUS read UINT8 event
 */
UINT8 vOSSMbusRByte(void)
{
#if (ITEMCU_UPDATE_SUPPORT)

	if ((uACPI_EC_SMBus.SMB_Channel == 0x03)&&((uACPI_EC_SMBus.SMB_ADDR==0x98)||(uACPI_EC_SMBus.SMB_ADDR==0x9A)))
	{
		return (Oem_iTEMCU_acpi_smbus_transfer(SMbusRB));
	}
	else
#endif
	{
		return (bRWSMBus(uACPI_EC_SMBus.SMB_Channel, SMbusRB, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_CMD, uACPI_EC_SMBus.SMB_DATA, 0));
	}
}

/*
 * ACPI SMBUS read word event
 */
UINT8 vOSSMbusRWord(void)
{
#if (ITEMCU_UPDATE_SUPPORT)

	if ((uACPI_EC_SMBus.SMB_Channel == 0x03)&&((uACPI_EC_SMBus.SMB_ADDR==0x98)||(uACPI_EC_SMBus.SMB_ADDR==0x9A)))
	{
		return (Oem_iTEMCU_acpi_smbus_transfer(SMbusRW));
	}
	else
#endif
	{
		return (bRWSMBus(uACPI_EC_SMBus.SMB_Channel, SMbusRW, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_CMD, uACPI_EC_SMBus.SMB_DATA, 0));
	}
}

/*
 * ACPI SMBUS write UINT8 event
 */
UINT8 vOSSMbusWByte(void)
{
#if (ITEMCU_UPDATE_SUPPORT)

	if ((uACPI_EC_SMBus.SMB_Channel == 0x03)&&((uACPI_EC_SMBus.SMB_ADDR==0x98)||(uACPI_EC_SMBus.SMB_ADDR==0x9A)))
	{
		return (Oem_iTEMCU_acpi_smbus_transfer(SMbusWB));
	}
	else
#endif
	{
		return (bRWSMBus(uACPI_EC_SMBus.SMB_Channel, SMbusWB, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_CMD, uACPI_EC_SMBus.SMB_DATA, 0));
	}
}

/*
 * ACPI SMBUS write word event
 */
UINT8 vOSSMbusWWord(void)
{
#if (ITEMCU_UPDATE_SUPPORT)

	if ((uACPI_EC_SMBus.SMB_Channel == 0x03)&&((uACPI_EC_SMBus.SMB_ADDR==0x98)||(uACPI_EC_SMBus.SMB_ADDR==0x9A)))
	{
		return (Oem_iTEMCU_acpi_smbus_transfer(SMbusWW));
	}
	else
#endif
	{
		return (bRWSMBus(uACPI_EC_SMBus.SMB_Channel, SMbusWW, uACPI_EC_SMBus.SMB_ADDR, uACPI_EC_SMBus.SMB_CMD, uACPI_EC_SMBus.SMB_DATA, 0));
	}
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
 * Read EC RAM command
 */
void Hook_Acpi_Cmd73_Data(void)
//void oem_acpi_cmd_73_read_ec_ram(void)
{
	if (PM1Step == 1)
	{
		SendFromAcpi(Hook_ReadMapECSpace(PM1Data));
	}

	u8Mfg_RSOC = (PM1Data & 0x7F);
	u8Mfg_RSOC |= 0x80;
}

void Hook_Acpi_Cmd97_Data(void)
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
		Hook_Acpi_Cmd97_Data();
		break;

	case 0x73 :
		Hook_Acpi_Cmd73_Data();
		//oem_acpi_cmd_73_read_ec_ram();
		break;
	}
}

/*
 * Handle ACPI command 55 -
 */
void Hook_Acpi_Cmd55(void)
{
	PM1DO=0xFA;
}

/*
 * Handle ACPI command 5B - In OOBE state
 */
void Hook_Acpi_Cmd5B_OOBE(void)
{
	/*
	 * set OOBE flag when force on keyboard back light in OOBE!!
	 */
	SET_MASK(u8System_Flag1,oobe_kbled_status);
	CLEAR_MASK(u8Sys_Model,oobe_status);;
	u8KBLed_Status = KBBL_OFF;
	u8KBLed_Status_Last = KBBL_OFF;
}

/*
 * Handle ACPI command 5X
 */
void Hook_Oem_5X_Command(UINT8 acpi_cmd)
{
	switch (acpi_cmd & 0x0F)
	{
	case 0x05 :
		Hook_Acpi_Cmd55();
		break;

	case 0x0B :
		Hook_Acpi_Cmd5B_OOBE();
		break;
	}
}

/*
 * Handle ACPI command 70 - Enter Lid Debug Mode
 */
void Hook_Acpi_Cmd70_Enter_Lid_Debug(void)
{
	SET_MASK(u8Uni_Status,lid_mpm_mode);
	/* Set LID_Conrol to input pin */
	LID_CONTROL_Open();

	if ((SystemIsS0) && (Read_LID()))
	{
		/* if in S0 and LID is close */
		/* Set the LID status is open */
		CLEAR_MASK(u8Event_Status,evt_lid);
		CLEAR_MASK(u8Event_Status,evt_lid_quick);
		ECQEvent(Q_LID_SWITCH_EVENT, SCIMODE_NORMAL);
		TS_ON_ON();
		SET_MASK(u8Platform_Ctrl,touch_screem_en);
		/* enable TP wake */
		TP_EN_OFF_High();
		/* 0: already send */
		CLEAR_MASK(u8KBTPD_Ctrl1,tpd_send_ok);
	}
}

/*
 * Handle ACPI command 71 - Exit Lid Debug mode and configure by lid status
 */
void Hook_Acpi_Cmd71_Exit_Lid_Debug(void)
{
	/* make sure if Enable LID function will send Qevent to notify O.S */
	CLEAR_MASK(u8Uni_Status,lid_mpm_mode);

	if ((SystemIsS0) && (Read_LID()))
	{
		/* if LID_EC is low state */
		LID_CONTROL_Close();
		/* Set the LID status is close. */
		SET_MASK(u8Event_Status,evt_lid);
		TS_ON_OFF();
		CLEAR_MASK(u8Platform_Ctrl,touch_screem_en);
		/* disable TP */
		TP_EN_OFF_Low();
		/* 1: already send disable scan */
		SET_MASK(u8KBTPD_Ctrl1,tpd_send_ok);
	}
	else
	{
		/* if LID_EC is high state */
		LID_CONTROL_Open();
		CLEAR_MASK(u8Event_Status,evt_lid);
		/* Set the LID status is open. */
		CLEAR_MASK(u8Event_Status,evt_lid_quick);
		TS_ON_ON();
		SET_MASK(u8Platform_Ctrl,touch_screem_en);
		/* enable TP wake */
		TP_EN_OFF_High();
		/* 0: already send */
		CLEAR_MASK(u8KBTPD_Ctrl1,tpd_send_ok);
	}

	ECQEvent(Q_LID_SWITCH_EVENT, SCIMODE_NORMAL);
}

/*
 * Handle ACPI command 7X
 */
void hook_oem_7x_command(UINT8 acpi_cmd)
{
	switch (acpi_cmd & 0x0F)
	{
	case 0x00 :
		Hook_Acpi_Cmd70_Enter_Lid_Debug();
		break;

	case 0x01 :
		Hook_Acpi_Cmd71_Exit_Lid_Debug();
		break;
	}
}

/*
 * Handle ACPI command 84
 */
void Hook_Acpi_Cmd84(void)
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
 * Handle ACPI command 85 : Disable intel ME
 */
void Hook_Acpi_Cmd85_Disable_Intel_ME(void)
{
	BRAM[62] = 0x55;            /* Disable ME function */
}

/*
 * Hook oem command 0x86 - enter ACPI OS mode
 */
void Hook_Acpi_Cmd86_Enter_Acpi(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x86);
	ResetSCIEvent();
	SET_MASK(u8Sys_Ctrl1,acpi_os);
	/*
	 * u8HP_Sys_Flag@Dim_Recover=0;
	 * MaxPstate=CPU_Speed_Info >> 4;
	 */
#if (I2C_TRANSFER_TUNNEL_SUPPORT)
	pd_fw_update_start_stop(FALSE);
#endif
	u8KBDisable_InitCount = 40;
#if (PLATFORM_ID==INTEL_PLATFORM)
	TDP_DefaultSetting();
#endif
#if ((PROJECT_PLATFORM == OPP_ADLN) || (PROJECT_PLATFORM == OPP_JSL))
	/* Add "MUTE_LED_CNTL_EC" control as HW requested (Reserved) */
	MUTE_LED_CNTL_EC_ON();
#endif
	GpuDynamicBoostEvent();
}

/*
 * Hook oem command 0x87 - exit ACPI OS mode
 */
void Hook_Acpi_Cmd87_Exit_Acpi(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x87);
	CLEAR_MASK(u8Sys_Ctrl1,acpi_os);
#if ((PROJECT_PLATFORM == OPP_ADLN) || (PROJECT_PLATFORM == OPP_JSL))
	/* Add "MUTE_LED_CNTL_EC" control as HW requested (Reserved) */
	MUTE_LED_CNTL_EC_OFF();
#endif
}

/*
 * Hook oem command 0x89 - EC Software Mirror
 */
void Hook_Acpi_Cmd89_Soft_Mirror(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x89);
	SET_MASK(u8EVT_Status1,EC_SW_Mirror);
}

/*
 * Hook oem command 0x8A - EC cold start test
 */
void Hook_Acpi_Cmd8A_Coldboot(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x8A);
	Oem_TriggerS0S5(SC_ACPICmd8A, TurnOffRVCC);
	u8EC_Auto_Power_On = 1;
}

/*
 * Hook oem command 0x8A - EC normal shutdowm test
 */
void Hook_Acpi_Cmd8B_EC_Shutdown(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x8B);
	/* set sleep type is S5 */
	u8Sleep_Type = 0x05;
	Oem_TriggerS0S5(SC_ACPICmd8B, TurnOffRVCC);
}

/*
 * Hook oem command 0x8C - EC watchdog reboot test
 * Flow : S0 -> S5 -> watchdog -> restart (S0)
 */
void Hook_Acpi_Cmd8C_Watchdog_Reboot(void)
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
 * Hook oem command 0x8D - EC watchdog shutdowm test
 * Flow : S0 -> S5 -> watchdog
 */
void Hook_Acpi_Cmd8D_Sleepboot(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x8D);
	BRAM[63]=0x00;
	Oem_TriggerS0S5(SC_ACPICmd8D, TurnOffRVCC);
	u8EC_WDT_Reset = 1;
}

/*
 * Hook oem command 0x8E - Enable SMBUS debug mode
 */
void Hook_Acpu_Cmd8E_Smbus_Debug(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x8E);
	SET_MASK(UtilityFlag, SMBusDebug);
}

/*
 * Hook oem command 0x8E - Disable SMBUS debug mode
 */
void Hook_Acpi_Cmd8F_Exit_Smbus_Debug(void)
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
		Hook_Acpi_Cmd84();
		break;

	case 0x05 :
		Hook_Acpi_Cmd85_Disable_Intel_ME();
		break;

	case 0x06 :
		Hook_Acpi_Cmd86_Enter_Acpi();
		break;

	case 0x07 :
		Hook_Acpi_Cmd87_Exit_Acpi();
		break;

	case 0x09 :
		Hook_Acpi_Cmd89_Soft_Mirror();
		break;

	case 0x0A :
		Hook_Acpi_Cmd8A_Coldboot();
		break;

	case 0x0B :
		Hook_Acpi_Cmd8B_EC_Shutdown();
		break;

	case 0x0C :
		Hook_Acpi_Cmd8C_Watchdog_Reboot();
		break;

	case 0x0D :
		Hook_Acpi_Cmd8D_Sleepboot();
		break;

	case 0x0E :
		Hook_Acpu_Cmd8E_Smbus_Debug();
		break;

	case 0x0F :
		Hook_Acpi_Cmd8F_Exit_Smbus_Debug();
		break;
	}
}

/*
 * oem command 0x94 : Turn Fan Full on
 */
void Hook_Acpi_Cmd94_Turn_Full_Fans(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x94);
	Fan1FullOn();            // For flash
	Fan2FullOn();
}

/*
 * oem command 0x95 : APU initialize done (AMD platform)
 */
void Hook_Acpi_Cmd95_Apu_Init(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x95);
	SET_MASK(u8BIOS_Dbg_Flag,BIOS_APU_INIT_Done);
}

/*
 * oem command 0x97 :
 */
void Hook_Acpi_Cmd97(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x97);
	PM1Step = 0x01;
}

/*
 * oem command 0x98 : write HW protection of
 */
void Hook_Acpi_Cmd98_HW_Protect(void)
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
 * oem command 0x9A : enable ship mode
 */
void Hook_Acpi_Cmd9A_Enable_Ship_Mode(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x9A);
#ifdef HP_BAT_SHIP_MODE
	ShipMode_On();
	/* ship mode for SMBus error */
	SET_MASK(u8BAT1_Status,bat_shipmode_error);
#endif
}

/*
 * oem command 0x9B : battery disable ship mode
 */
void Hook_Acpi_Cmd9B_Disable_Ship_Mode(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x9B);
#ifdef HP_BAT_SHIP_MODE
	ShipMode_Off();
#endif
}

/*
 * oem command 0x9C : battery enter ship mode
 */
void Hook_Acpi_Cmd9C_Enter_Ship_Mode(void)
{
	/* CTRL + SHIFT + ALT + S in SCU to invoke enter ship mode menu */
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0x9C);
#ifdef HP_BAT_SHIP_MODE
	u8Bat_Ship_Step = Bat_Ship_mode_Start;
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
		Hook_Acpi_Cmd94_Turn_Full_Fans();
		break;

	case 0x05 :
		Hook_Acpi_Cmd95_Apu_Init();
		break;

	case 0x07 :
		Hook_Acpi_Cmd97();
		break;

	case 0x08 :
		Hook_Acpi_Cmd98_HW_Protect();
		break;

	case 0x0A :
		Hook_Acpi_Cmd9A_Enable_Ship_Mode();
		break;

	case 0x0B :
		Hook_Acpi_Cmd9B_Disable_Ship_Mode();
		break;

	case 0x0C :
		Hook_Acpi_Cmd9C_Enter_Ship_Mode();
		break;
	}
}

/*
 * Handle ACPI command Bx.
 */

#if (HP_BAT_SAFETY_SUPPORT)
/*
 * oem command 0xB4 : battery safy charging lock function
 */
void Hook_Acpi_CmdB4_Bat_Safy_Charge(void)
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
 * oem command 0xBx
 */
void hook_oem_Bx_command(UINT8 acpi_cmd)
{
	switch (acpi_cmd & 0x0F)
	{
#if (HP_BAT_SAFETY_SUPPORT)

	case 0x04 :
		Hook_Acpi_CmdB4_Bat_Safy_Charge();
		break;
#endif /* (HP_BAT_SAFETY_SUPPORT) */

	case 0x0B :
		ACPI_Cmd_BB();
		break;
	}
}

/*
 * oem command 0xC0 : MCU update
 */
void oem_acpi_cmd_C0_mcu_update(void)
{
#if (ITEMCU_UPDATE_SUPPORT)
	//if(IS_MASK_SET(u8System_Flag1,mcu_fw_update)
	{
		EC6266_RamDebug(0x66);
		EC6266_RamDebug(0xC0);
		CLEAR_MASK(u8System_Flag1,mcu_fw_update);
		CLEAR_MASK(u8System_Flag1,mcu_update_done);
		CLEAR_MASK(u8System_Flag1,mcu_update_fail);
		SET_MASK(u8MCU_CTRL0,MCU_UPDATE);
		CLEAR_MASK(u8MCU_CTRL0,MCU_ROM_VER);
		CLEAR_MASK(u8MCU_CTRL0,MCU_FW_VER);
		CLEAR_MASK(u8MCU_CTRL0,MCU_INIT_FAIL);
		u8MCU_RetryCount = 0;
	}
#endif
}

/*
 * oem command 0xCx
 */
void hook_oem_Cx_command(UINT8 acpi_cmd)
{
	switch (acpi_cmd & 0x0F)
	{
	case 0x00 :
		oem_acpi_cmd_C0_mcu_update();
		break;
	}
}

/*
 * oem command 0xD8 : BIOS flash update
 */
void Hook_Acpi_CmdD8_BIOS_Update(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0xD8);
	Fan1FullOn();
	Fan2FullOn();
	RamProgram(0X66, FlashBIOS);
}

/*
 * oem command 0xDD : BIOS ESCD flash update
 */
void Hook_Acpi_CmdDD_BIOS_ESCD_Update(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0xDD);
	DNBSWON_OFF();
	u16PSW_Timer = T_PSWOFF;
	RamProgram(0X66, UpdateESCD);
}

/*
 * oem command 0xDE : Turn off Touch screen module power
 */
void Hook_Acpi_CmdDE_Touchpad_Disable(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0xDE);
	TS_ON_OFF();
	CLEAR_MASK(u8Platform_Ctrl,touch_screem_en);
}

/*
 * oem command 0xDF : Turn on Touch screen module power
 */
void Hook_Acpi_CmdDF_Touchpad_Enable(void)
{
	EC6266_RamDebug(0x66);
	EC6266_RamDebug(0xDF);
	TS_ON_ON();
	SET_MASK(u8Platform_Ctrl,touch_screem_en);
}

/*
 * oem command 0xDX :
 */
void hook_oem_Dx_command(UINT8 acpi_cmd)
{
	switch (acpi_cmd & 0x0F)
	{
	case 0x08 :
		Hook_Acpi_CmdD8_BIOS_Update();
		break;

	case 0x0C :
		ACPI_Cmd_DC();
		break;

	case 0x0D :
		Hook_Acpi_CmdDD_BIOS_ESCD_Update();
		break;

	case 0x0E :
		Hook_Acpi_CmdDE_Touchpad_Disable();
		break;

	case 0x0F :
		Hook_Acpi_CmdDF_Touchpad_Enable();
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
 * System shutdown  FIFO, to store 8 shutdown for debugging
 */
void ShutdownCauseFIFO(unsigned char ShutDnID)
{
	UINT8 i;

	/* Shutdown FIFO shift */
	for (i = 7; i > 0; i--)
	{
		ShutDnArray[i] = ShutDnArray[i-1];
	}

	ShutDnArray[0] = ShutDnID;
	u8ShutDown_Cause = ShutDnID;
	u8ShutDown_Cause1 = ShutDnID;
}

/*
 * ACPI Write ECRAM 0x95 to reload Thermal table
 */
void Hook_Setup_95_reg(void)
{
	InitThermalTable1();
	InitThermalTable2();
	EC6266_RamDebug(0x95);
}

/*
 * ACPI Write ECRAM 0xA1 to confirm CPU Tjmax
 */
void Hook_Setup_A1_reg(void)
{
	CheckCPUTjmaxID();
}

/*
 * ACPI Write ECRAM 0xA7 to reload thermal table and HW shotdown protect
 */
void Hook_Setup_A7_reg(void)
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
void Hook_Setup_A8_reg(void)
{
	if (IS_MASK_SET(u8Mcpp_Wa,autopoweron_in_s5))
	{
		u8Reboot_WDT_Timeout_Time = 30;
	}

	EC6266_RamDebug(0xA8);
}

/*
 * The ECRAM 0xAA use to display on/off for M.S UUID Function #3 (display off)
 * and Function #4 (display on)
 */
void Hook_Setup_AA_reg(void)
{
	if (IS_MASK_SET(u8HP_WMI0,sys_screen_on))
	{
#if (PLATFORM_ID==AMD_PLATFORM)
		/* 1. Change to normal power LED */
		LED_DimmingMode_Disable();
		PWRLED1_GPIO();
		PWRLED1_ON();
		/* 2. Restore CAPLED status		*/
		OEM_Write_Leds(Led_Data);
		/* 3. Turn on keyboard backlight */
#ifdef HP_CONNECTEDSTANDBY
		CLEAR_MASK(u8KBLed_Event,CS_Leave_LED);
#endif

		/* 4. setup Fn Lock LED */
		if (IS_MASK_CLEAR(u8Sys_Ctrl1, action_key_en))
		{
			/* Action mode is disable, FN Lock is turn on */
			//wait			FNLK_LED_OFF();
		}
		else
		{
			//wait			FNLK_LED_ON();
		}

		/* 5. setup touchpad disable led */
		if (IS_MASK_CLEAR(u8Power_Flag3,touchpad_disable))
		{
			//wait			TP_OFF_LED_OFF();	    //resume TP status
			TP_EN_OFF_High();
		}
		else
		{
			//wait			TP_OFF_LED_ON();	    //resume TP status
			TP_EN_OFF_Low();
		}

		/* 6. add turn on panel backlight */
		//wait		IO_EC_BKOFF_ON();
		InitThermalTable1();
		InitThermalTable2();
		OcpLevelService(DPL1_UpdateCurrPS);
		GpuDynamicBoostEvent();
#else
#ifdef HP_CONNECTEDSTANDBY

		if (u8Cs_Entry_LedOff && (!u8Host_CS_Flag))
		{
			/* Not in CS mode */
			u8Cs_Entry_LedOff = 0;
		}

		u16PanelOff_LEDOff_Time = 200;
		TS_ON_ON();
#endif /*HP_CONNECTEDSTANDBY*/
#endif
	}
	else
	{
	}
}

/*
 * The ECRAM 0xCA use to display on/off for M.S UUID Function #5 (lowest power
  * state entry) and Function #6 (lowest power state exit)
 */
void Hook_Setup_CA_reg(void)
{
#if (PLATFORM_ID==AMD_PLATFORM)

	if (u8Host_CS_Flag)
	{
		/* enter lowest power state entry */
		//Keep_KBBL_OFF_KBLED_Status();
		//if (IS_MASK_CLEAR(MS_DBG_Flag, MS_DBG_1))
		//{
		LED_DimmingMode_Enable();
		//}
		/* 2. Turn off KBC CAP_LK LED/MUM_LK LED */
		CAPLED_OFF();
		//wait		NUMLK_LED_OFF();
		/* 3. Turn off keyboard backlight */
#ifdef HP_CONNECTEDSTANDBY
		SET_MASK(u8KBLed_Event,CS_Leave_LED);
#endif
		/* 4. Turn off Touchpad disable LED */
		//wait		TP_OFF_LED_OFF();
	}
	else
	{
		if (IS_MASK_SET(u8PowerSeq_Flag,slps3_on))
		{
			/* 1. Change to normal power LED */
			LED_DimmingMode_Disable();
			PWRLED1_GPIO();
			PWRLED1_ON();
		}
	}

#endif
}

void Hook_Setup_29_reg(void)
{
#if (PLATFORM_ID == AMD_PLATFORM)
	//	if(u8PowerState_Now==0)
	{
		SET_MASK(u8NV_DB20_Status, NV_DB20_SPL);
		apml_WACnt1=2;
	}
#else
#endif
}

void Hook_Setup_2A_reg(void)
{
#if (PLATFORM_ID == AMD_PLATFORM)
	//	if(u8PowerState_Now==0)
	{
		SET_MASK(u8NV_DB20_Status, NV_DB20_sPPT);
		apml_WACnt1=2;
	}
#else
#endif
}

void Hook_Setup_2B_reg(void)
{
#if (PLATFORM_ID == AMD_PLATFORM)
	//	if(u8PowerState_Now==0)
	{
		SET_MASK(u8NV_DB20_Status, NV_DB20_fPPT);
		apml_WACnt1=2;
	}
#else
#endif
}


/*
 * ACPI Write ECRAM 0x50 to ????
 */
void Hook_Setup_50_reg(void)
{
	if (IS_MASK_SET(u8Platform_Ctrl,button_driver_en))
	{
	}
}

/*
 * ACPI Write ECRAM 0x43 to clear GPU temperature read Error
 */
void Hook_Setup_43_reg(void)
{
	if (IS_MASK_SET(u8Sys_Ctrl1,dgpu_en))
	{
		ClearGPUReadFailCounter();
		CLEAR_MASK(u8Uni_Status,gpu_smbus_fail);
	}
	else
	{
		u8VGA_WA_Count=0;
	}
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
void Hook_Setup_68_reg(void)
{
#if (TYPEC_PD_SUPPORT)

	switch (System_Pd_type)
	{
#if (TYPEC_PD_TYPE & TI_PD)

	case TI_PD:
		TiSetPDAltModeHighResolutionMode();
		break;
#endif
#if (TYPEC_PD_TYPE & IFX_PD)

	case IFX_PD:
		/*
		 * F10 HI_RES, wait PD FW-v2.14 or later then this fuction workable.
		 */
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
void Hook_Setup_F9_reg(void)
{
	if (IS_MASK_CLEAR(u8Bios_Option_Mode,bios_thm_mpm_mode))
	{
		init_HW_VC();
	}
	else
	{
		/* Factory mode thermal thermister setting!! */
		init_HW_VC_factory_mode();
	}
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
 * ACPI Write ECRAM 0xC8 to setup Smart Adapter ID
 */
void Hook_Setup_EC_reg(void)
{
#if (TYPEC_PD_CHARGER)
	//u8Suitable_Adapter_Id = X3x_DefaultSystemPower; //X38 90W
	//u8Smart_Adapter_Id=u8Adapter_Id + (u8Suitable_Adapter_Id << 4);
	//SetPDAdpOcpMode();
#endif
}

/*
 * ACPI Write ECRAM 0xF2 to
 */
void Hook_Setup_F2_reg(void)
{
}

/*
 * ACPI Write ECRAM 0x54 to reload thermal table, HW protect and TDP
 */
void Hook_Setup_54_reg(void)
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
void Hook_Setup_53_reg(void)
{
	/*
	 * Added W/A to correct suitable smart adapter ID for RPL-U 15W as RPL-P/U use the same board ID.
	 */
	if (((u8Board_Id == RPL_CPU_RTK_PD_UMA) || (u8Board_Id == RPL_CPU_CC_LOGIC_UMA)) && (u8CPU_ID == 0x01))
	{
		if (u8Suitable_Adapter_Id != ADP_BARL_45W)
		{
			u8Suitable_Adapter_Id = ADP_BARL_45W;

			if (IS_MASK_SET(u8Power_Flag1,adapter_in))
			{
				u8Smart_Adapter_Id = u8Adapter_Id + (u8Suitable_Adapter_Id << 4);
				SetBarrelAdpOCP();
			}
		}
	}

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
			UartMsg_MMIO_ECRAM_Read_place(ECRAM|u8MM_Offset);
			UartMsg_MMIO_ECRAM_Read(u8MM_RData);
#endif
			break;

		case MM_CMD_W:
			Tmp_XPntr=(UINT8 *)(ECRAM+u8MM_Offset);
			*Tmp_XPntr = u8MM_WData;
#ifdef UART_DEBUG
			UartMsg_MMIO_ECRAM_Write_Place(ECRAM | u8MM_Offset);
			UartMsg_MMIO_ECRAM_Write(u8MM_WData);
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
void Hook_Setup_9F_reg(void)
{
	/* Need BIOS to read u8Fan_AlertMsg status and then write clear this ECRAM */
	/* Clear the number of consecutive errors */
	u8Fan_Error_Time = 0;
	/* Reset count of fan error speed status */
	u8FanSpeed_Error_Time = 0;
}

#if (EC_ACPI_ERR12_RETRY)
/*
 *
 */
void oem_acpi_err12_debug_task(void)
{
	if (IS_MASK_SET(u8Sys_Ctrl1,acpi_os) && (SystemIsS0))
	{
		if (u8ACPI_DebugTime_Start)
		{
			if (u8ACPI_DebugTime_Count<40)
			{
				u8ACPI_DebugTime_Count++;
				Hook_SCION();
				WNCKR = 0x00;    	/* Delay 15.26 us */
				WNCKR = 0x00;       /* Delay 15.26 us */
				Hook_SCIOFF();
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
#endif /*(EC_ACPI_ERR12_RETRY)*/

/*-----------------------------------------------------------------------------
 * End of OEM_ACPI.C */
