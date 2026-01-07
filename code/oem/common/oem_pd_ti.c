/*
 * TITLE: OEM_PD_TI.C - TI TYPEC PD function code
 *
 * Copyright (c) 2023- , Quanta Computer Inc. All Rights Reserved.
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
#define DEBUG_TIPDFW            FALSE
//#define DEBUG_PPA_ENABLE

/*
 * Depends on parameter definition
 */
#if (DEBUG_TIPDFW)
	#define TIPD_RamDebug(x)        RamDebug(x)
#else
	#define TIPD_RamDebug(x)        {}
#endif

#if (TYPEC_PD_SUPPORT)
#if (TYPEC_PD_TYPE & TI_PD)

static void Oem_Pd_CheckPortPwr(void);

const sPDIntrS asPDIntrS[] =
{
	{&u8PD1_IRQ_Debounce,is_pd1_Int,Hook_SMBPdGetIntEvtOk},
#if (PD_PortAll>=2)
	{&u8PD2_IRQ_Debounce,is_pd2_Int,Hook_SMBPdGetIntEvtOk},
#endif

};

const sTiPDConfigS asTiPDConfigS[] =
{
	{SmPD_Ch,TI_PD1_SMB_ADDR},
#if (PD_PortAll>=2)
	{SmPD_Ch,TI_PD2_SMB_ADDR},
#endif
};

const sRPDOPFuncStruct asRPDOPFuncStruct[] =
{
	/** ------------------------------------------------------- **/
	/** [IMPORTANT]                                             **/
	/** It is highly recommend to manipulate READ PD operations **/
	/** to avlid write buffer collision issues                  **/
	/** ------------------------------------------------------- **/
	/* PD1_OPFlow[0] */
	/* 0*/		{tiGet_PDO,         PD_GetPDO			},
	/* 1*/		{tiGet_RDO,         PD_GetActiveRDO	    },
	/* 2*/		{tiGet_SVID,        PD_GetSVID		    },
	/* 3*/		{tiGet_Status,      PD_GetStatus		},
	/* 4*/		{tiGet_PdStatus,    PD_GetPdStatus	    },
	/* 5*/		{tiGet_DataStatus,  PD_GetDataStatus	},
	/* 6*/		{tiGet_PwrStatus,   PD_GetPowerStatus	},
	/* 7*/		{tiGet_Version,     PD_GetVersion		},

	/* PD1_OPFlow[1] */
	/* 8 */		{tiGet_OTP_Config,  PD_GetOTPConfig	    },
	/* 9 */		{tiGet_CusVer,      PD_GetCusVerion	    },
	/* 10*/		{tiClr_DeadBat,     PD_ClrDeadBattery	},
	/* 11*/ 	{tiGet_ActivePDO,   PD_GetActivePDO     },
	/* 12*/ 	{tiGet_VIDStatus,   PD_GetVID_STATUS    },
#if 0 /* To reserve read PD data command and function pointer */
	/* 11*/		{BIT3,              Hook_dummy	        },
	/* 12*/		{BIT4,              Hook_dummy	        },
	/* 13*/		{BIT5,              Hook_dummy	        },
	/* 14*/		{BIT6,              Hook_dummy	        },
	/* 15*/		{BIT7,              Hook_dummy	        },

	/* PD1_OPFlow[2] */
	/* 16*/		{BIT0,              Hook_dummy	        },
	/* 17*/		{BIT1,              Hook_dummy	        },
	/* 18*/		{BIT2,              Hook_dummy	        },
	/* 19*/		{BIT3,              Hook_dummy	        },
	/* 20*/		{BIT4,              Hook_dummy	        },
	/* 21*/		{BIT5,              Hook_dummy	        },
	/* 22*/		{BIT6,              Hook_dummy	        },
	/* 23*/		{BIT7,              Hook_dummy	        },
#endif
};

/* Get infomation use! */

/**
 * @brief Checks if a PD1 (Power Delivery 1) interrupt has occurred.
 *
 * This function determines whether an interrupt related to PD1 has been triggered.
 *
 * @return UINT8 Returns a non-zero value if a PD1 interrupt is detected, otherwise returns 0.
 */
UINT8 is_pd1_Int(void)		// [CHECKED]
{
	return IS_PD1_IRQ_ASSERT();
}

/**
 * @brief Checks if PD2 interrupt has occurred.
 *
 * This function determines whether the PD2 (Power Delivery 2) interrupt
 * event has been triggered. It returns a value indicating the interrupt status.
 *
 * @return UINT8 Returns non-zero if the PD2 interrupt has occurred, zero otherwise.
 */
UINT8 is_pd2_Int(void)		// [CHECKED]
{
	return IS_PD2_IRQ_ASSERT();
}

/**
 * @brief Hook function called when SMBUS access success event occurs.
 *
 * This function is intended to be used as a callback or hook that is triggered
 * upon a successful condition of SMBUS access . The specific actions performed by this
 * function depend on the implementation details.
 *
 * @note [CHECKED] indicates that this function has been reviewed.
 */
void Hook_Ok(void)		// [CHECKED]
{
}

/**
 * @brief   Handles failure conditions by executing necessary failure routines.
 *
 * This function is called when a failure is detected in the system.
 * It should contain the logic to safely handle or report the failure,
 * such as logging the error, resetting hardware, or entering a safe state.
 *
 * @note    The specific actions performed by this hook depend on the
 *          application requirements and system design.
 */
void Hook_Fail(void)		// [CHECKED]
{
}

/**
 * @brief Initializes the power-on sequence for the Texas Instruments Power Delivery (PD) controller.
 *
 * This function performs the necessary initialization steps required to power on
 * the TI PD controller. It should be called during system startup or when the PD
 * controller needs to be re-initialized after a reset or power cycle.
 *
 * @note Review and verification of the initialization steps may be required (see comment "NEED TO CHECK 0613").
 */
void TiPDPowerOnInit(void)	// NEED TO CHECK 0613
{
#if (TYPEC_PD_ROMLESS)
	UINT8 i, Port_Num;
#if (PD_ONE_CHIP_ONE_PORT)
	Port_Num = PD_PortAll;
#else
	Port_Num = 1;
#endif

	for (i = 0; i < Port_Num; i++)
	{
		u8PDMode_status = 0x11;
		CLEAR_MASK(u8PD_RomLess_Proc, (PD_HasSPI << i));
		PD_GetPDFlashStatus(i);

		if (BRAM[46] == 0x01)
		{
			u8PD_Init_Timer = 1;
			u8PD_Init_DelayTimer = 0;
#ifdef LOCK_PWRSW_DISCONNECT_MODE
			/* W/A: Block power button to avoid system black screen during PD patch load code */
			u16LOCK_PSW_TIMER = 250;
#endif
		}
		else
		{
			if (u8PDMode_status == 0xFF)		/* with PD flash part */
			{
				u8PD_Init_DelayTimer = 30;		/* change 20 to 30 */
			}
			else if (u8PDMode_status == 0xEE)	/* without PD flash */
			{
				u8PD_Init_DelayTimer = 1;
				SET_MASK(u8PD_RomLess_Proc, (PD_Patching << i));
			}
		}

		PD_PatchLoadCode(i);
	}

#else
#if (SUPPORT_M1_EC)
#if (SUPPORT_TI_6699x_TFU_APPCONFIG)

	if (!TI_PD_TFU_AppConfig())
	{
		u8PD_Init_DelayTimer = 30;
	}

#else
	/* MOD ID */
	PD_I2C_Write_Buffer[0] = TPS65988_REG_CUSTUSE;

	if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[0].address, 1, PD_I2C_Write_Buffer, 9, PD_I2C_Read_Buffer))
	{
		PD_I2C_Write_Buffer[0] = TPS65988_REG_DATA1;
		PD_I2C_Write_Buffer[1] = 2;
		PD_I2C_Write_Buffer[2] = 0x01;
		PD_I2C_Write_Buffer[3] = 0x0E;

		if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[0].address, 4, PD_I2C_Write_Buffer,0, PD_I2C_Read_Buffer))
		{
			PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
			PD_I2C_Write_Buffer[1] = 4;
			PD_I2C_Write_Buffer[2] = 0x43; /* C */
			PD_I2C_Write_Buffer[3] = 0x46; /* F */
			PD_I2C_Write_Buffer[4] = 0x47; /* G */
			PD_I2C_Write_Buffer[5] = 0x69; /* i */

			if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[0].address, 6, PD_I2C_Write_Buffer,0, PD_I2C_Read_Buffer))
			{
				DelayXms(10);

				if (Chk_4CC_CMD_Empty(0, TPS65988_REG_CMD1))
				{
					PD_I2C_Write_Buffer[0] = TPS65988_REG_DATA1;

					if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[0].address, 1, PD_I2C_Write_Buffer, 65, PD_I2C_Read_Buffer))
					{
						PD_I2C_Write_Buffer[0] = TPS65988_REG_CUSTUSE;

						if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[0].address, 1, PD_I2C_Write_Buffer, 9, PD_I2C_Read_Buffer))
						{
						}
					}
				}
			}
		}
	}

	//u8PD_Init_DelayTimer = 20;
	u8PD_Init_DelayTimer = 30;
#endif	/* end of SUPPORT_TI_6699x_TFU_APPCONFIG */
#else
	//u8PD_Init_DelayTimer = 20;
	u8PD_Init_DelayTimer = 30;
#endif	/* end of SUPPORT_M1_EC */
#endif	/* end of TYPEC_PD_ROMLESS */
}

#if (PD_MUX_ERROR_HANDLING)
/**
 * @brief Retrieves the DisplayPort (DP) SID (Standard ID) status for the specified port.
 *
 * This function queries the status of the DisplayPort SID for a given port number.
 *
 * @param PortN The port number for which to retrieve the DP SID status.
 * @return UINT8 The status of the DP SID for the specified port.
 */
UINT8 Ti_PD_GetDP_SIDStatus(UINT8 PortN)
{
	if (PortN >= PD_PortAll)
	{
		return FALSE;
	}

	if (IS_MASK_SET(asPDDataS[PortN].FAStat, Mux_Err_Handle_Done)
#if (PLATFORM_ID == AMD_PLATFORM)
			|| IS_MASK_CLEAR(u8BIOS_Dbg_Flag, BIOS_APU_INIT_Done)
#endif
	   )
	{
		return FALSE;
	}

	if (IS_MASK_CLEAR(asPDDataS[PortN].Status1, PdPortConnect))
	{
		SET_MASK(asPDDataS[PortN].FAStat, Mux_Err_Handle_Done);
		return FALSE;
	}

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[PortN].address, TPS65988_REG_DP_SID_STATUS, PD_I2C_Read_Buffer, 32))
	{
		if (IS_MASK_SET(asPDDataS[PortN].FAStat, Mux_Err_Handle_AltReEntry))
		{
			/*
			 * 0x58 DP SID
			 * Status Register UINT8 1, bit 1 (DPModeActive bit)
			 */
			if (IS_MASK_CLEAR(PD_I2C_Read_Buffer[0], BIT1))
			{
				if (Ti_PD_AltModeEntry(PortN))
				{
					CLEAR_MASK(asPDDataS[PortN].FAStat, Mux_Err_Handle_AltReEntry);
					SET_MASK(asPDDataS[PortN].FAStat, Mux_Err_Handle_Done);
				}
				else
				{
					u8MUX_Reset_Deffered_Timer = 10;
				}
			}
			else
			{
				u8MUX_Reset_Deffered_Timer = 10;
			}
		}
		else
		{
			/*
			 * 0x58 DP SID
			 * Status Register UINT8 1, bit 1 (DPModeActive bit)
			 * Not set, need reset Mux
			 */
			if (IS_MASK_CLEAR(PD_I2C_Read_Buffer[0], BIT1))
			{
				u8MUX_Reset_Deffered_Timer = 3;
				SET_MASK(asPDDataS[PortN].FAStat, Mux_Err_Handle_MuxR);
				CLEAR_MASK(asPDDataS[PortN].FAStat, Mux_Err_Handle_AltReEntry);
				TIPD_RamDebug(0xD1);
				TIPD_RamDebug(PortN);
				TIPD_RamDebug(0x23);
			}
			else
			{
				/* DP mode, need Exit then Enter */
				//#if (PLATFORM_ID == INTEL_PLATFORM)
				//				u8MUX_Reset_Deffered_Timer = 70;
				//#else
				u8MUX_Reset_Deffered_Timer = 1;
				//#endif
				CLEAR_MASK(asPDDataS[PortN].FAStat, Mux_Err_Handle_MuxR);
				SET_MASK(asPDDataS[PortN].FAStat, Mux_Err_Handle_AltExit);
				TIPD_RamDebug(0xD1);
				TIPD_RamDebug(PortN);
				TIPD_RamDebug(0x24);
			}
		}

		return TRUE;
	}

	return FALSE;
}

/**
 * @brief Resets the USB Power Delivery (PD) multiplexer for the specified port.
 *
 * This function performs a reset operation on the PD multiplexer hardware
 * associated with the given port number. It is typically used to reinitialize
 * the PD mux in case of errors or during reconfiguration.
 *
 * @param PortN The port number for which the PD mux reset should be performed.
 * @return UINT8 Status code indicating the result of the reset operation.
 *         Typically, 0 for success, non-zero for failure.
 */
UINT8 Ti_PD_MuxReset(UINT8 PortN)
{
	if (PortN >= PD_PortAll)
	{
		return FALSE;
	}

	if (IS_MASK_CLEAR(asPDDataS[PortN].Status1, PdPortConnect))
	{
		return FALSE;
	}

	PD_I2C_Write_Buffer[0] = TPS65988_REG_DATA1;
	PD_I2C_Write_Buffer[1] = 2;
#if (PLATFORM_ID == INTEL_PLATFORM)
	PD_I2C_Write_Buffer[2] = 0x01;     /* 0x0001 */
	PD_I2C_Write_Buffer[3] = 0x00;
#else
	PD_I2C_Write_Buffer[2] = 0x00;     /* 0x0200 */
	PD_I2C_Write_Buffer[3] = 0x02;     /* Set Bit9 for USB3RetryOnAMDRenoirMux */
#endif

	if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[PortN].address, 4, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
	{
		PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
		PD_I2C_Write_Buffer[1] = 4;
		PD_I2C_Write_Buffer[2] = 0x4D; /* M */
		PD_I2C_Write_Buffer[3] = 0x75; /* u */
		PD_I2C_Write_Buffer[4] = 0x78; /* x */
		PD_I2C_Write_Buffer[5] = 0x52; /* R */

		if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[PortN].address, 6, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
		{
			return TRUE;
		}
	}

	return FALSE;
}

/**
 * @brief Handles the exit procedure for Alternate Mode on the specified port.
 *
 * This function is responsible for performing the necessary operations to exit
 * Alternate Mode for the given port number. It may include hardware de-initialization,
 * state cleanup, or protocol-specific actions required to safely leave Alternate Mode.
 *
 * @param PortN The port number for which Alternate Mode exit is to be performed.
 * @return UINT8 Status code indicating the result of the operation.
 *         Typically, 0 indicates success, while non-zero values indicate errors.
 */
UINT8 Ti_PD_AltModeExit(UINT8 PortN)
{
	if (PortN >= PD_PortAll)
	{
		return FALSE;
	}

	if (IS_MASK_CLEAR(asPDDataS[PortN].Status1, PdPortConnect))
	{
		return FALSE;
	}

	PD_I2C_Write_Buffer[0] = TPS65988_REG_DATA1;
	PD_I2C_Write_Buffer[1] = 3;
	PD_I2C_Write_Buffer[2] = 0x20; /* 001b of bit7~5 */
	PD_I2C_Write_Buffer[3] = 0x01; /* For DP mode 0xFF01 */
	PD_I2C_Write_Buffer[4] = 0xFF;

	if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[PortN].address, 5, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
	{
		PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
		PD_I2C_Write_Buffer[1] = 4;
		PD_I2C_Write_Buffer[2] = 0x41; /* A */
		PD_I2C_Write_Buffer[3] = 0x4D; /* M */
		PD_I2C_Write_Buffer[4] = 0x45; /* E */
		PD_I2C_Write_Buffer[5] = 0x78; /* x */

		if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[PortN].address, 6, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
		{
			if (IS_MASK_SET(asPDDataS[PortN].FAStat, Mux_Err_Handle_AltExit))
			{
				CLEAR_MASK(asPDDataS[PortN].FAStat, Mux_Err_Handle_AltExit);
				SET_MASK(asPDDataS[PortN].FAStat, Mux_Err_Handle_AltReEntry);
#if (PLATFORM_ID == INTEL_PLATFORM)
				//u8MUX_Reset_Deffered_Timer = 20;
				u8MUX_Reset_Deffered_Timer = 4;
#else
				u8MUX_Reset_Deffered_Timer = MUX_RESET_DEFERRED_TIME;
#endif
			}

			return TRUE;
		}
	}

	return FALSE;
}

/**
 * @brief Handles the entry process for Alternate Mode on the specified port.
 *
 * This function is responsible for initiating and managing the entry into
 * Alternate Mode for the given port number. It typically interacts with
 * hardware or protocol layers to configure the port for Alternate Mode
 * operation as per the USB Power Delivery (PD) specification.
 *
 * @param PortN The port number for which Alternate Mode entry is to be performed.
 * @return UINT8 Status code indicating the result of the operation.
 *         Typically, 0 indicates success, while non-zero values indicate errors.
 */
UINT8 Ti_PD_AltModeEntry(UINT8 PortN)
{
	if (PortN >= PD_PortAll)
	{
		return FALSE;
	}

	if (IS_MASK_CLEAR(asPDDataS[PortN].Status1, PdPortConnect))
	{
		return FALSE;
	}

	PD_I2C_Write_Buffer[0] = TPS65988_REG_DATA1;
	PD_I2C_Write_Buffer[1] = 3;
	PD_I2C_Write_Buffer[2] = 0x20; /* 001b of bit7~5 */
	PD_I2C_Write_Buffer[3] = 0x01; /* For DP mode 0xFF01 */
	PD_I2C_Write_Buffer[4] = 0xFF;

	if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[PortN].address, 5, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
	{
		PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
		PD_I2C_Write_Buffer[1] = 4;
		PD_I2C_Write_Buffer[2] = 0x41; /* A */
		PD_I2C_Write_Buffer[3] = 0x4D; /* M */
		PD_I2C_Write_Buffer[4] = 0x45; /* E */
		PD_I2C_Write_Buffer[5] = 0x6E; /* n */

		if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[PortN].address, 6, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
		{
			return TRUE;
		}
	}

	return FALSE;
}

/**
 * @brief Handles AMD error checking and processing.
 *
 * This function is responsible for detecting and managing errors related to AMD components.
 * It performs necessary checks and executes appropriate error handling routines.
 *
 * @note Ensure that this function is called whenever AMD error status needs to be verified.
 */
void CHK_AMD_Error_Handle()
{
	UINT8 u8_pd_port;

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		if (IS_MASK_SET(asPDDataS[u8_pd_port].FAStat, Mux_Err_Handle_MuxR+Mux_Err_Handle_AltReEntry))
		{
			u8MUX_Reset_Deffered_Timer = MUX_RESET_DEFERRED_TIME;
		}
	}
}

/**
 * @brief Resets the error handling flags related to the multiplexer (Mux).
 *
 * This function clears or resets any internal flags used for tracking
 * Mux-related errors, ensuring the system is in a known good state
 * before further Mux operations are performed.
 *
 * Typical use cases include error recovery routines or system reinitialization
 * where previous Mux error states must be cleared.
 */
void Reset_Mux_Error_Handle_Flags()
{
	UINT8 u8_pd_port;

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		CLEAR_MASK(asPDDataS[u8_pd_port].FAStat, Mux_Err_Handle_Done);
	}

	//u8MUX_Reset_Deffered_Timer = MUX_RESET_DEFERRED_TIME;
	u8MUX_Reset_Deffered_Timer = 15;
	CLEAR_MASK(u8BIOS_Dbg_Flag, BIOS_APU_INIT_Done);
#if (PLATFORM_ID == INTEL_PLATFORM)
	CLEAR_MASK(u8BIOS_Dbg_Flag, BIOS_HRS_Done);
#endif
}


/**
 * @brief Checks and handles the reset condition for the MUX (Multiplexer).
 *
 * This function monitors the state of the MUX and performs necessary actions
 * if a reset condition is detected. The exact behavior depends on the hardware
 * and system requirements. It is typically called periodically or in response
 * to specific events to ensure the MUX remains in a valid state.
 *
 * @note Ensure that any hardware-specific dependencies are properly initialized
 * before calling this function.
 */
void Check_Mux_Reset()		// [CHECKED]
{
	UINT8 u8_pd_port;
	u8_pd_port = AMD_APU_PORT;

	if (u8MUX_Reset_Deffered_Timer > 0)
	{
		if (IS_MASK_SET(u8POWER_FLAG1, power_on))
		{
			u8MUX_Reset_Deffered_Timer--;

			if (IS_MASK_SET(u8BIOS_Dbg_Flag, BIOS_APU_INIT_Done)
					&& IS_MASK_CLEAR(asPDDataS[u8_pd_port].FAStat,(Mux_Err_Handle_MuxR + Mux_Err_Handle_AltExit + Mux_Err_Handle_AltReEntry))
			   )
			{
				u8MUX_Reset_Deffered_Timer = 0;
			}

#if (PLATFORM_ID == INTEL_PLATFORM)

			if (IS_MASK_SET(u8BIOS_Dbg_Flag, BIOS_HRS_Done)
					&& IS_MASK_CLEAR(asPDDataS[u8_pd_port].FAStat,(Mux_Err_Handle_MuxR + Mux_Err_Handle_AltExit + Mux_Err_Handle_AltReEntry))
			   )
			{
				u8MUX_Reset_Deffered_Timer = 0;
			}

#endif
		}

		if ((u8MUX_Reset_Deffered_Timer == 0) && IS_MASK_SET(u8POWER_FLAG1, power_on))
		{
			for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
			{
				if (u8_pd_port != AMD_APU_PORT)
				{
					continue;
				}

				if (IS_MASK_SET(asPDDataS[u8_pd_port].FAStat, Mux_Err_Handle_MuxR))
				{
					TIPD_RamDebug(0xD1);
					TIPD_RamDebug(u8_pd_port);
					TIPD_RamDebug(0x01);

					if (Ti_PD_MuxReset(u8_pd_port))
					{
						CLEAR_MASK(asPDDataS[u8_pd_port].FAStat, Mux_Err_Handle_MuxR);
						SET_MASK(asPDDataS[u8_pd_port].FAStat, Mux_Err_Handle_Done);
					}
				}
				else if (IS_MASK_SET(asPDDataS[u8_pd_port].FAStat, Mux_Err_Handle_AltExit))
				{
					TIPD_RamDebug(0xD1);
					TIPD_RamDebug(u8_pd_port);
					TIPD_RamDebug(0x02);
					Ti_PD_AltModeExit(u8_pd_port);
				}
				else if (IS_MASK_SET(asPDDataS[u8_pd_port].FAStat, Mux_Err_Handle_AltReEntry))
				{
					TIPD_RamDebug(0xD1);
					TIPD_RamDebug(u8_pd_port);
					TIPD_RamDebug(0x04);
					Ti_PD_GetDP_SIDStatus(u8_pd_port);
				}
				else if (IS_MASK_CLEAR(asPDDataS[u8_pd_port].FAStat, Mux_Err_Handle_Done))
				{
					TIPD_RamDebug(0xD1);
					TIPD_RamDebug(u8_pd_port);
					TIPD_RamDebug(0x03);
					Ti_PD_GetDP_SIDStatus(u8_pd_port);
				}
			}
		}
	}
}
#endif /* PD_MUX_ERROR_HANDLING */

/**
 * @brief Sets the event mask for the specified USB Power Delivery (USB PD) port.
 *
 * This function configures the event mask for the given USB PD port, enabling or disabling
 * specific events as required by the application.
 *
 * @param Port_Num The number of the USB PD port to configure.
 * @return UINT8 Status code indicating the result of the operation.
 */
UINT8 USBPD_SetEvtMask(UINT8 Port_Num)		// [CHECKED]
{
	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	PD_I2C_Write_Buffer[0] = TPS65988_REG_INTMASK1;
#if (HP_ALT_MODE_SUPPORT)
	PD_I2C_Write_Buffer[1] = 8;		/* byte count = 8 */
#else
	PD_I2C_Write_Buffer[1] = 7;		/* byte count = 7 */
#endif
#if ((PD_MUX_ERROR_HANDLING) && (PLATFORM_ID == AMD_PLATFORM))
	PD_I2C_Write_Buffer[1] = 10;	/* byte count = 10 */
#endif
	/*
	 * BIT(7) : Reserved
	 * BIT(6) : FRSwapComplete
	 * BIT(5) : DRSwapComplete
	 * BIT(4) : PRSwapComplete
	 * BIT(3) : PlugInsertOrRemoval
	 * BIT(2) : Reserved
	 * BIT(1) : HardReset
	 * BIT(0) : Reserved
	 */
	PD_I2C_Write_Buffer[2] = 0x18;
	/*
	 * BIT(15): Reserved
	 * BIT(14): SourceCapMsgReady
	 * BIT(13): NewContractAsProv
	 * BIT(12): NewContractAsCons
	 * BIT(11): VDMReceived
	 * BIT(10): AttentionReceived
	 * BIT(9) : Overcurrent
	 * BIT(8) : Reserved(6699x)/SinkReady(6599x)
	 */
#if (SUPPORT_SINK_READY)
	PD_I2C_Write_Buffer[3] = 0x79;
#else
	PD_I2C_Write_Buffer[3] = 0x78;
#endif
	/*
	 * BIT(23): PPswitchChanged
	 * BIT(22): Reserved
	 * BIT(21): UsbHostPresentNoLonger
	 * BIT(20): UsbHostPresent
	 * BIT(19): Reserved
	 * BIT(18): DataSwapRequested
	 * BIT(17): PowerSwapRequested
	 * BIT(16): Reserved
	 */
	PD_I2C_Write_Buffer[4] = 0x00;
	/*
	 * BIT(31): Cmd2Complete
	 * BIT(30): Cmd1Complete
	 * BIT(29): Reserved
	 * BIT(28): Reserved
	 * BIT(27): PDStatusUpdate
	 * BIT(26): StatusUpdate
	 * BIT(25): DataStatusUpdate
	 * BIT(24): PowerStatusUpdate
	 */
#if (HP_ALT_MODE_SUPPORT)
	PD_I2C_Write_Buffer[5] = 0xCF;
#else
	PD_I2C_Write_Buffer[5] = 0x4F;
#endif
	/*
	 * BIT(39): Error_MessageData
	 * BIT(38): Error_ProtocolError
	 * BIT(37): Reserved
	 * BIT(36): Error MissingGetCapMsg
	 * BIT(35): Error PowerEventOccurred
	 * BIT(34): Error ProvideVoltOrCurLater
	 * BIT(33): Error CannotProvideVoltOrCur
	 * BIT(32): Error DeviceIncompatible
	 */
	PD_I2C_Write_Buffer[6] = 0x00;
	/*
	 * BIT(47): Reserved
	 * BIT(46): Error_UnableToSource
	 * BIT(45): Reserved
	 * BIT(44): ProchotNotification
	 * BIT(43): PlugEarlyNotification
	 * BIT(42): SnkTransitionCompleted
	 * BIT(41): Error_DischargeFailed
	 * BIT(40): Reserved
	 */
	PD_I2C_Write_Buffer[7] = 0x00;
	/*
	 * BIT(55): ConnectionManagerUpdate
	 * BIT(54): USBStatusUpdate
	 * BIT(53): DataResetStart
	 * BIT(52): ExitModeComplete
	 * BIT(51): DiscoverModesComplete
	 * BIT(50): VDMMessageSent
	 * BIT(49): AMEntered
	 * BIT(48): AMEntryFail
	 */
#if ((PD_MUX_ERROR_HANDLING) && (PLATFORM_ID == AMD_PLATFORM))
	PD_I2C_Write_Buffer[8] = 0x10;
#else
	PD_I2C_Write_Buffer[8] = 0x00;
#endif /* PD_MUX_ERROR_HANDLING */
	/*
	 * BIT(63): Intel_VID_StatusUpdate
	 * BIT(62): DP_SID_StatusUpdate
	 * BIT(61): ExternalDCDCEventReceived
	 * BIT(60): Reserved
	 * BIT(59): UserVIDAltModeOtherVDM
	 * BIT(58): UserVIDAlrModeAttnVDM
	 * BIT(57): UserVIDAltModeExited
	 * BIT(56): UserVIDAltModeEntered
	 */
#if (HP_ALT_MODE_SUPPORT)
	PD_I2C_Write_Buffer[9] = 0x0F;
#else
	PD_I2C_Write_Buffer[9] = 0x00;
#endif
#if ((PD_MUX_ERROR_HANDLING) && (PLATFORM_ID == AMD_PLATFORM))
	/*
	 * BIT(71): NotSupportedReceived
	 * BIT(70): EventSOCAck_Timeout
	 * BIT(69): Reserved(6966x)/CustomerDVDMSent(6599x)
	 * BIT(68): VDMEnteredMode
	 * BIT(67): Reserved
	 * BIT(66): MBRdBufferReady
	 * BIT(65): TXMemBufferEmpty
	 * BIT(64): PD3StatusUpdate
	 */
	PD_I2C_Write_Buffer[10] = 0x00;
	/*
	 * BIT(79): AlertMessageReceived
	 * BIT(78): ChunkRequestReceived
	 * BIT(77): ChunkResponseReceived
	 * BIT(76): FRSsignalReceived
	 * BIT(75): ExternalDCDCStatusChange
	 * BIT(74): I2CCommunicationErrorWithExternPP
	 * BIT(73): Reserved(6699x)/MailboxUpdated(6599x)
	 * BIT(72): Reserved(6699x)/CrossbarError(6599x)
	 */
	PD_I2C_Write_Buffer[11] = 0x01; //Set bit 8 of UINT8 9~10
#endif
#if ((PD_MUX_ERROR_HANDLING) && (PLATFORM_ID == AMD_PLATFORM))
	return I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[Port_Num].address, 12, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer);
#else
#if (HP_ALT_MODE_SUPPORT)
	return I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[Port_Num].address, 10, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer);
#else
	return I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[Port_Num].address, 9, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer);
#endif
#endif
}

/**
 * @brief Retrieves the Standard or Structured Vendor ID (SVID) for the specified port.
 *
 * This function returns the SVID associated with the given port number.
 *
 * @param Port_Num The port number for which to retrieve the SVID.
 * @return UINT8 The SVID corresponding to the specified port.
 */
UINT8 PD_GetSVID(UINT8 Port_Num)		// [CHECKED]
{
	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_RX_IDENT_SOP, PD_I2C_Read_Buffer, 0))
	{
		asPDDataS[Port_Num].SVID = (*(UINT16*)(&PD_I2C_Read_Buffer[1]));
		asPDDataS[Port_Num].SVID_Lo = PD_I2C_Read_Buffer[1];
		asPDDataS[Port_Num].SVID_Hi = PD_I2C_Read_Buffer[2];
		return TRUE;
	}

	return FALSE;
}

/**
 * @brief Retrieves the currently active Power Data Object (PDO) for the specified port.
 *
 * This function returns the index or identifier of the active PDO for the given port number.
 *
 * @param Port_Num The number of the port for which to get the active PDO.
 * @return UINT8 The active PDO index or identifier for the specified port.
 */
UINT8 PD_GetActivePDO(UINT8 Port_Num)		// [CHECKED]
{
	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_ACTIVE_CONTRACT_PDO, PD_I2C_Read_Buffer, 0))
	{
#if (UCSI_SUPPORT)
		asPDDataS[Port_Num].PDO[0] = PD_I2C_Read_Buffer[0];
		asPDDataS[Port_Num].PDO[1] = PD_I2C_Read_Buffer[1];
		asPDDataS[Port_Num].PDO[2] = PD_I2C_Read_Buffer[2];
		asPDDataS[Port_Num].PDO[3] = PD_I2C_Read_Buffer[3];
#endif
		Hook_SMBPdGetActivePDOOk(Port_Num);
		TIPD_RamDebug(0xA1);
		TIPD_RamDebug(TPS65988_REG_ACTIVE_CONTRACT_PDO);

		for (DebugTest = 0; DebugTest < 6; DebugTest++)
		{
			TIPD_RamDebug(PD_I2C_Read_Buffer[DebugTest]);
		}

		return TRUE;
	}

	return FALSE;
}

/**
 * @brief Retrieves the currently active Request Data Object (RDO) for the specified port.
 *
 * This function returns the active RDO index or value for the given port number.
 *
 * @param Port_Num The port number for which to get the active RDO.
 * @return UINT8 The active RDO associated with the specified port.
 */
UINT8 PD_GetActiveRDO(UINT8 Port_Num)		// [CHECKED]
{
	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_ACTIVE_CONTRACT_RDO, PD_I2C_Read_Buffer, 4))
	{
		asPDDataS[Port_Num].RDO[0] = PD_I2C_Read_Buffer[0];
		asPDDataS[Port_Num].RDO[1] = PD_I2C_Read_Buffer[1];
		asPDDataS[Port_Num].RDO[2] = PD_I2C_Read_Buffer[2];
		asPDDataS[Port_Num].RDO[3] = PD_I2C_Read_Buffer[3];
		TIPD_RamDebug(0xA1);
		TIPD_RamDebug(TPS65988_REG_ACTIVE_CONTRACT_RDO);

		for (DebugTest = 0; DebugTest < 4; DebugTest++)
		{
			TIPD_RamDebug(asPDDataS[Port_Num].RDO[DebugTest]);
		}

		return TRUE;
	}

	return FALSE;
}

/**
 * @brief Retrieves the Power Delivery (PD) version for the specified port.
 *
 * This function returns the PD version associated with the given port number.
 *
 * @param Port_Num The number of the port for which to get the PD version.
 * @return UINT8 The PD version of the specified port.
 */
UINT8 PD_GetVersion(UINT8 Port_Num)		// [CHECKED]
{
	UINT8 k;

	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_VERSION, PD_I2C_Read_Buffer, 0))
	{
		u8PD_Chip_Version = 0;

		if ((PD_I2C_Read_Buffer[3] == 0xF6)			/* CG */
				|| (PD_I2C_Read_Buffer[3] == 0xF7))	/* DH */
		{
			/* CG */
			u8PD_Chip_Version = 1;
		}

		for (k = 0; k < 4; k++)
		{
			PD_Data_Buf[k] = PD_I2C_Read_Buffer[k];
		}

		return TRUE;
	}

	return FALSE;
}

/**
 * @brief Retrieves the OTP (One-Time Programmable) configuration for the specified port.
 *
 * This function accesses and returns the OTP configuration value associated with the given port number.
 *
 * @param Port_Num The port number for which the OTP configuration is requested.
 * @return UINT8 The OTP configuration value for the specified port.
 */
UINT8 PD_GetOTPConfig(UINT8 Port_Num)		// [CHECKED]
{
	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_OTP_CONFIG, PD_I2C_Read_Buffer, 0))
	{
#if (SUPPORT_TI_6699x)

		if (PD_I2C_Read_Buffer[16] & 0x01)		/* bit128 */
		{
			if (PD_ClrDeadBattery(Port_Num))
			{
				return TRUE;
			}
		}

#else

		if (PD_I2C_Read_Buffer[0] & 0x04)		/* bit2 */
		{
			if (PD_ClrDeadBattery(Port_Num))
			{
				return TRUE;
			}
		}

		if (PD_I2C_Read_Buffer[1] & 0x04)		/* PatchDownloadErr */
		{
			/* if bit10 is high */
			PD_RESET_ON_X(10);
		}

#endif
		return TRUE;
	}

	return FALSE;
}

/**
 * @brief Sets the port role for the Texas Instruments Power Delivery (PD) controller.
 *
 * This function configures the port role (such as source, sink, or dual-role) for the
 * TI PD controller. The specific implementation details and parameters may depend on
 * the hardware and application requirements.
 *
 * @note The implementation of this function needs to be checked or updated (see comment "NEED TO CHECK 0528").
 */
void TiPDSetPortRole(void)		// NEED TO CHECK 0528
{
	UINT8 u8_pd_port;

	if ((System_Pd_type == TI_PD)
			&& (SystemIsDS5 || SystemIsS5)
			&& IS_MASK_SET(u8EVENT_STATUS, evt_lid))
	{
		if (!Check_HDMI_IN())
		{
			for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
			{
				if (asPDDataS[u8_pd_port].BC12_Status.field.SetPortRole == PD_PORT_SINK)
				{
					asPDDataS[u8_pd_port].BC12_Status.field.SetPortRole = PD_PORT_DRP;
					TiCheck_PD_BC12(u8_pd_port);
				}
			}
		}
	}
}

/**
 * @brief Sets the current limit for the specified port.
 *
 * This function configures the current (in units defined by implementation)
 * for a given port number on the TI Power Delivery (PD) controller.
 * Setting TYPE-C port current when system loading change
 *
 * @param port_num      The port number to configure.
 * @param port_current  The current limit to set for the specified port.
 */
void TiPdSetPortCurrent(UINT8 port_num, UINT8 port_current)
{
	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[port_num].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 0))
	{
		/* setup Type-C Current */
		PD_I2C_Read_Buffer[0] &= 0xFC;
		PD_I2C_Read_Buffer[0] |= port_current;

		if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[port_num].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 1, 0))
		{
		}
	}
}

/**
 * @brief Clears the dead battery condition for the specified port.
 *
 * This function is used to clear or reset the dead battery status on the given port.
 * It is typically called when the system detects that the port is no longer in a dead battery state.
 *
 * @param Port_Num The port number for which to clear the dead battery condition.
 * @return UINT8 Status code indicating success or failure of the operation.
 */
UINT8 PD_ClrDeadBattery(UINT8 Port_Num)		// [CHECKED]
{
	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	Chk_4CC_CMD_Empty(Port_Num, TPS65988_REG_CMD1);
	/*
	 * if the TPS65982 booted in the Dead Battery condition, clears the dead battery flag, set TPS65982 poewr source to VIN_3V3,
	 * and disable power switch used for system charging.
	 */
	PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
	PD_I2C_Write_Buffer[1] = 4;
	/* DBfg */
	PD_I2C_Write_Buffer[2] = 0x44; /* D */
	PD_I2C_Write_Buffer[3] = 0x42; /* B */
	PD_I2C_Write_Buffer[4] = 0x66; /* f */
	PD_I2C_Write_Buffer[5] = 0x67; /* g */

	if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[Port_Num].address, 6, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
	{
		return TRUE;
	}

	return FALSE;
}

/**
 * @brief Retrieves the custom version for the specified port.
 *
 * This function returns the custom version information associated with the given port number.
 *
 * @param Port_Num The port number for which to retrieve the custom version.
 * @return UINT8 The custom version value for the specified port.
 */
UINT8 PD_GetCusVerion(UINT8 Port_Num)		// [CHECKED]
{
	UINT8 i;

	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_CUSTUSE, PD_I2C_Read_Buffer, 0))
	{
		for (i = 0; i < 8; i++)
		{
			PDVerRam[i] = PD_I2C_Read_Buffer[i];
#if (DEVIE_INFO_GATHERING_SUPPORT)
			uDevice_Info[0].PD_INFO[Port_Num].PDversion[i] = PD_I2C_Read_Buffer[i];
#endif
		}

		return TRUE;
	}

	return FALSE;
}

/*
 * Status register (0x1A) change. get plug in / out
 */
/**
 * @brief Retrieves the status of the specified Power Delivery (PD) port.
 *
 * This function returns the current status of the PD port identified by the given port number.
 *
 *
 * @param Port_Num The number of the PD port to query.
 * @return UINT8 The status of the specified PD port.
 */
UINT8 PD_GetStatus(UINT8 Port_Num)		// [CHECKED]
{
	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_STAUS, PD_I2C_Read_Buffer, 0))
	{
		Hook_SMBPdGetStatusOk(Port_Num);
		TIPD_RamDebug(0xA1);
		TIPD_RamDebug(TPS65988_REG_STAUS);

		for (DebugTest = 0; DebugTest < 6; DebugTest++)
		{
			TIPD_RamDebug(PD_I2C_Read_Buffer[DebugTest]);
		}

		return TRUE;
	}

	return FALSE;
}

/**
 * @brief Retrieves the Power Data Object (PDO) for the specified port.
 *
 * This function returns the PDO value associated with the given port number.
 * It may require additional checks for EPR PDO as indicated by the comment.
 *
 * @param Port_Num The port number for which to retrieve the PDO.
 * @return UINT8 The PDO value for the specified port.
 */
UINT8 PD_GetPDO(UINT8 Port_Num)		// NEED TO CHECK 0523 CHECK EPR PDO
{
	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	std_memset(&UCSI_PDOs_Buffer[0], 0x00, 32);

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_RX_SOURCE_CAP, &UCSI_PDOs_Buffer[0], 29))
	{
		TIPD_RamDebug(0xA1);
		TIPD_RamDebug(TPS65988_REG_RX_SOURCE_CAP);

		for (DebugTest = 0; DebugTest < 29; DebugTest++)
		{
			TIPD_RamDebug(UCSI_PDOs_Buffer[DebugTest]);
		}

#if 0
		bPD_Msg_EPR = UCSI_PDOs_Buffer[3] & 0x80;  //check 0x30[31]=1 EPR
#endif
		return TRUE;
	}

	return FALSE;
}

/*
 * PD Status register (0x40) change
 */
/**
 * @brief Retrieves the Power Delivery (PD) status for the specified port.
 *
 * This function checks and returns the current PD status of the given port number.
 * The returned value indicates the status as defined by the PD specification or
 * implementation details.
 *
 * @param Port_Num The port number for which to retrieve the PD status.
 * @return UINT8 The PD status of the specified port.
 *
 * @note NEED TO CHECK 0523: Review the implementation or usage as indicated by the comment.
 */
UINT8 PD_GetPdStatus(UINT8 Port_Num)		// NEED TO CHECK 0523
{
	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_PD_STATUS, PD_I2C_Read_Buffer, 0))
	{
#if (SUPPORT_TI_6699x)		// NEED TO CHECK 0613 6699x
		Hook_SMBPdGetPdStatusOk(Port_Num);
#endif
		TIPD_RamDebug(0xA1);
		TIPD_RamDebug(TPS65988_REG_PD_STATUS);

		for (DebugTest = 0; DebugTest < 4; DebugTest++)
		{
			TIPD_RamDebug(PD_I2C_Read_Buffer[DebugTest]);
		}

		return TRUE;
	}

	return FALSE;
}

/*
 * Data Status register (0x5F) change
 */
/**
 * @brief Retrieves the data status for the specified port.
 *
 * This function checks and returns the data status associated with the given port number.
 *
 * @param Port_Num The port number for which the data status is to be retrieved.
 * @return UINT8 The data status of the specified port.
 */
UINT8 PD_GetDataStatus(UINT8 Port_Num)		// [CHECKED]
{
	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_DATA_STATUS, PD_I2C_Read_Buffer, 0))
	{
		Hook_SMBPdGetDataStatusOk(Port_Num);
		TIPD_RamDebug(0xA1);
		TIPD_RamDebug(TPS65988_REG_DATA_STATUS);

		for (DebugTest = 0; DebugTest < 4; DebugTest++)
		{
			TIPD_RamDebug(PD_I2C_Read_Buffer[DebugTest]);
		}

		return TRUE;
	}

	return FALSE;
}

/*
 * Power Status register (0x3F) change.
 */
/**
 * @brief Retrieves the power status of the specified port.
 *
 * This function checks and returns the current power status for the given port number.
 *
 * @param Port_Num The port number for which to retrieve the power status.
 * @return UINT8 The power status of the specified port.
 */
UINT8 PD_GetPowerStatus(UINT8 Port_Num)		// [CHECKED]
{
#if (SUPPORT_TI_6699x)
	return TRUE;
#else

	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_POWER_STATUS, PD_I2C_Read_Buffer, 0))
	{
		Hook_SMBPdGetPwrStatusOk(Port_Num);
		TIPD_RamDebug(0xA1);
		TIPD_RamDebug(TPS65988_REG_POWER_STATUS);

		for (DebugTest = 0; DebugTest < 2; DebugTest++)
		{
			TIPD_RamDebug(PD_I2C_Read_Buffer[DebugTest]);
		}

		return TRUE;
	}

	return FALSE;
#endif
}

/**
 * @brief Retrieves the power path status for the specified port.
 *
 * This function returns the current power path configuration or status
 * for the given port number. The returned value indicates the active
 * power path or related status as defined by the system.
 *
 * @param Port_Num The port number for which to get the power path status.
 * @return UINT8 The power path status or configuration for the specified port.
 */
UINT8 TiPDGetPowerPath(UINT8 Port_Num)		// [CHECKED]
{
	UINT8 Temp_Status = 0x00;

	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

#if (TYPEC_PD_PORT_POWER_CONTROL)

	if (Port_Num == PD_Port1)
	{
		if (IS_EC_PA_ON())
		{
			Temp_Status = 3;
		}
	}
	else
	{
		if (IS_EC_PB_ON())
		{
			Temp_Status = 3;
		}
	}

	if (Temp_Status == 3)
	{
		SET_MASK(asPDDataS[Port_Num].Status3, PdPortEnableDone);
	}
	else
	{
		CLEAR_MASK(asPDDataS[Port_Num].Status3, PdPortEnableDone);
	}

	return TRUE;
#else

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_PWR_PATH, PD_I2C_Read_Buffer, 0))
	{
		if (Port_Num == PD_Port1)
		{
#if (PD_ONE_CHIP_ONE_PORT)
			/* check PP3switch status Bits(14:12) */
			Temp_Status = (PD_I2C_Read_Buffer[1] & 0x70) >> 4;
#else
#ifdef TI_PD_PORT_ADDR_SWAP
			/* check PP4switch status Bits(17:15) */
			Temp_Status = ((PD_I2C_Read_Buffer[2] & 0x03) << 1) + ((PD_I2C_Read_Buffer[1] & 0x80) >> 7);
#else
			/* check PP3switch status Bits(14:12) */
			Temp_Status = (PD_I2C_Read_Buffer[1] & 0x70) >> 4;
#endif
#endif
		}
		else if (Port_Num == PD_Port2)
		{
#if (PD_ONE_CHIP_ONE_PORT)
			/* check PP3switch status Bits(14:12) */
			Temp_Status = (PD_I2C_Read_Buffer[1] & 0x70) >> 4;
#else
#ifdef TI_PD_PORT_ADDR_SWAP
			/* check PP3switch status Bits(14:12) */
			Temp_Status = (PD_I2C_Read_Buffer[1] & 0x70) >> 4;
#else
			/* check PP4switch status Bits(17:15) */
			Temp_Status = ((PD_I2C_Read_Buffer[2] & 0x03) << 1) + ((PD_I2C_Read_Buffer[1] & 0x80) >> 7);
#endif
#endif
		}

		if (Temp_Status == 0x03)
		{
			SET_MASK(asPDDataS[Port_Num].Status3, PdPortEnableDone);
		}
		else
		{
			CLEAR_MASK(asPDDataS[Port_Num].Status3, PdPortEnableDone);
		}

		TIPD_RamDebug(0xA1);
		TIPD_RamDebug(TPS65988_REG_PWR_PATH);

		for (DebugTest = 0; DebugTest < 6; DebugTest++)
		{
			TIPD_RamDebug(PD_I2C_Read_Buffer[DebugTest]);
		}

		return TRUE;
	}

	return FALSE;
#endif
}

/**
 * @brief Disables power on the specified port for the TI Power Delivery (PD) controller.
 *
 * This function is intended to disable the power output for a given port number
 * on the TI PD controller. The implementation details may vary depending on the
 * hardware and firmware requirements.
 *
 * @param Port_Num The port number for which power should be disabled.
 * @return UINT8 Status code indicating success or failure of the operation.
 *
 * @note NEED TO CHECK 0523: Review the implementation for correctness as of May 2023.
 */
UINT8 TiPDSetPowerDisable(UINT8 Port_Num)		// NEED TO CHECK 0523
{
	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

#if (TYPEC_PD_PORT_POWER_CONTROL)
	return PD_GpioPowerCtrl(Port_Num, 0);
#else

	if (!Chk_4CC_CMD_Empty_noWait(Port_Num, TPS65988_REG_CMD1))
	{
		return FALSE;
	}

	PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
	PD_I2C_Write_Buffer[1] = 4;
	PD_I2C_Write_Buffer[2] = 0x53; /* S */
	PD_I2C_Write_Buffer[3] = 0x52; /* R */
	PD_I2C_Write_Buffer[4] = 0x59; /* Y */
	PD_I2C_Write_Buffer[5] = 0x52; /* R */

	if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[Port_Num].address, 6, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
	{
		return TRUE;
	}

	TIPD_RamDebug(0xA2);
	TIPD_RamDebug(0x01);
	return FALSE;
#endif
}

/**
 * @brief Enables power on the specified port for the TI PD controller.
 *
 * This function sets the power enable state for the given port number.
 *
 * @param Port_Num The port number for which to enable power.
 * @return UINT8 Status code indicating success or failure of the operation.
 */
UINT8 TiPDSetPowerEnable(UINT8 Port_Num)
{
#if (SUPPORT_SRDY_RETRY)
	UINT8 ret = FALSE;
	TI_SetPwrRdy_Dbg[Port_Num] = 0;
#endif

	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

#if (TYPEC_PD_PORT_POWER_CONTROL)
	return PD_GpioPowerCtrl(Port_Num, 1);
#else
#if (SUPPORT_SRDY_RETRY)

	//if (IS_MASK_SET(asPDDataS[Port_Num].RSP_STATUS, PD_4CC_SRDY_Busy))
	if (TI_SRDY_Retry_Delay[Port_Num] != 0)
	{
		TI_SRDY_Retry_Delay[Port_Num]--;
		TI_SetPwrRdy_Dbg[Port_Num] = 0x01;
		return FALSE;
	}

	if (!TI_SRDY_Retry_Cnt[Port_Num])
	{
		TI_SetPwrRdy_Dbg[Port_Num] = 0x02;
		return FALSE;
	}

	if (TI_SetPwrRdy_WA[Port_Num] > TI_ReConnect_Retry)
	{
		TI_SetPwrRdy_Dbg[Port_Num] = 0x03;
		return FALSE;
	}

#endif
#if (SUPPORT_SINK_READY)

	if (TiPDGetPowerPath(Port_Num))
	{
		if (IS_MASK_SET(asPDDataS[Port_Num].Status3, PdPortEnableDone))
		{
			SET_MASK(asPDDataS[Port_Num].Status1, PdSnkReady);
			return TRUE;
		}
	}
	else
	{
		TI_SetPwrRdy_Dbg[Port_Num] = 0x04;
		return FALSE;
	}

	/* wait Pd Snk Ready status. */
	if (IS_MASK_CLEAR(asPDDataS[Port_Num].Status1, PdSnkReady))
	{
		TI_SetPwrRdy_Dbg[Port_Num] = 0x05;
		return FALSE;
	}

	if (TI_PS_Rdy_En_Dly[Port_Num])
	{
		TI_SetPwrRdy_Dbg[Port_Num] = 0x06;
		return FALSE;
	}

	/***********************************************************************/

	//Port 1 need learning mode setting,avoid PD internal MOS damage.
	//port 2 is EPR port,no need
	if (Port_Num == PD_Port1)
	{
		/*
			if (!wa_check_learning())
			{
				TI_SetPwrRdy_Dbg[Port_Num] = 0x07;
				return FALSE;
			}
		*/
	}

#endif

	/**********************************************************************/
	//Chk_4CC_CMD_Empty(Port_Num,TPS65988_REG_CMD1);
	//PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
	//
	//if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[Port_Num].address, 1, PD_I2C_Write_Buffer, 5, PD_I2C_Read_Buffer))
	//{
	//	if (PD_I2C_Read_Buffer[1]
	//			|| PD_I2C_Read_Buffer[2]
	//			|| PD_I2C_Read_Buffer[3]
	//			|| PD_I2C_Read_Buffer[4])
	//	{
	//		TI_SetPwrRdy_Dbg[Port_Num] = 0x08;
	//		return FALSE;
	//	}
	//}

	if (!Chk_4CC_CMD_Empty_noWait(Port_Num, TPS65988_REG_CMD1))
	{
		TI_SetPwrRdy_Dbg[Port_Num] = 0x08;
		return FALSE;
	}

	/**********************************************************************/
#ifdef DEBUG_PPA_ENABLE
	/*
	 * The issue is PPA Enable Fail, TI request add read 0x27 PPA status to debug
	 * The root cause is disable statud from sink(input) to sink but wait for 'SRDY'
	 */
	bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_SYS_CONFIG, PD_I2C_Read_Buffer, 0);
#endif

	if (Port_Num == PD_Port1)
	{
		PD_I2C_Write_Buffer[0] = TPS65988_REG_DATA1;
		PD_I2C_Write_Buffer[1] = 1;
#if (PD_ONE_CHIP_ONE_PORT)
		PD_I2C_Write_Buffer[2] = 0x02;		/* enable PP3 */
#else
#ifdef TI_PD_PORT_ADDR_SWAP
		PD_I2C_Write_Buffer[2] = 0x03;		/* enable PP4 */
#else
		PD_I2C_Write_Buffer[2] = 0x02;		/* enable PP3 */
#endif
#endif
	}
	else if (Port_Num == PD_Port2)
	{
		PD_I2C_Write_Buffer[0] = TPS65988_REG_DATA1;
		PD_I2C_Write_Buffer[1] = 1;
#if (PD_ONE_CHIP_ONE_PORT)
		PD_I2C_Write_Buffer[2] = 0x02;		/* enable PP3 */
#else
#ifdef TI_PD_PORT_ADDR_SWAP
		PD_I2C_Write_Buffer[2] = 0x02;		/* enable PP3 */
#else
		PD_I2C_Write_Buffer[2] = 0x03;		/* enable PP4 */
#endif
#endif
	}

	if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[Port_Num].address, 3, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
	{
		//Chk_4CC_CMD_Empty(Port_Num,TPS65988_REG_CMD1);
		PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
		PD_I2C_Write_Buffer[1] = 4;
		// SRDY
		PD_I2C_Write_Buffer[2] = 0x53; /* S */
		PD_I2C_Write_Buffer[3] = 0x52; /* R */
		PD_I2C_Write_Buffer[4] = 0x44; /* D */
		PD_I2C_Write_Buffer[5] = 0x59; /* Y */

		if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[Port_Num].address, 6, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
		{
#if (SUPPORT_SRDY_RETRY)
			ret = Wait_4CC_CMD_ret(Port_Num);

			if (ret == 1)
			{
				TI_SRDY_Retry_Cnt[Port_Num] = Default_SDRY_Retry_Cnt;
				TI_SetPwrRdy_WA[Port_Num] = 0;
				return TRUE;
			}
			else
			{
				//PD_SRDY_Wa_Trig_Cnt2[Port_Num]++;
				if (TI_SRDY_Retry_Cnt[Port_Num])
				{
					//SET_MASK(asPDDataS[Port_Num].RSP_STATUS, PD_4CC_SRDY_Busy);
					TI_SRDY_Retry_Cnt[Port_Num]--;
					TI_SRDY_Retry_Delay[Port_Num] = 10;		/* wait 100ms */

					if (TI_SRDY_Retry_Cnt[Port_Num] == 0)
					{
						if (TI_SetPwrRdy_WA[Port_Num] < TI_ReConnect_Retry)
						{
							//PD_SRDY_Wa_Trig_Cnt[Port_Num]++;
							Ti_Port_Reconnect(Port_Num);
							TI_SRDY_Retry_Cnt[Port_Num] = Default_SDRY_Retry_Cnt;
						}

						TI_SetPwrRdy_WA[Port_Num]++;
					}
				}
			}

#else
			return TRUE;
#endif
		}

		TIPD_RamDebug(0xA2);
		TIPD_RamDebug(0x02);
	}

	TI_SetPwrRdy_Dbg[Port_Num] = 0x09;
	return FALSE;
#endif
}

/**
 * @brief Retrieves the current boot mode for the specified port.
 *
 * This function returns the boot mode status for the given port number.
 *
 * @param Port_Num The port number for which to get the boot mode.
 * @return UINT8 The boot mode value for the specified port.
 */
UINT8 PD_GetBootMode(UINT8 Port_Num)		// [CHECKED]
{
#if (TYPEC_PD_ROMLESS)

	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_MODE, PD_I2C_Read_Buffer, 0))
	{
		if ((PD_I2C_Read_Buffer[0] == 0x41)				/* A */	/* APP */
				&& (PD_I2C_Read_Buffer[1] == 0x50)		/* P */
				&& (PD_I2C_Read_Buffer[2] == 0x50))		/* P */
		{
			return ti_pd_get_mode_status_app;
		}
		else if ((PD_I2C_Read_Buffer[0] == 0x42)		/* B */	/* BOOT */
				 && (PD_I2C_Read_Buffer[1] == 0x4F)		/* O */
				 && (PD_I2C_Read_Buffer[2] == 0x4F)		/* O */
				 && (PD_I2C_Read_Buffer[3] == 0x54))	/* T */
		{
			return ti_pd_get_mode_status_boot;
		}
		else if ((PD_I2C_Read_Buffer[0] == 0x50)		/* P */	/* PTCH */
				 && (PD_I2C_Read_Buffer[1] == 0x54)		/* T */
				 && (PD_I2C_Read_Buffer[2] == 0x43)		/* C */
				 && (PD_I2C_Read_Buffer[3] == 0x48))	/* H */
		{
			return ti_pd_get_mode_status_patch;
		}
		else
		{
			// no define
		}
	}

	return ti_pd_get_mode_status_unknow;
#else

	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_MODE, PD_I2C_Read_Buffer, 0))
	{
		if ((PD_I2C_Read_Buffer[0] == 0x41)			/* A */	/* APP */
				&& (PD_I2C_Read_Buffer[1] == 0x50)	/* P */
				&& (PD_I2C_Read_Buffer[2] == 0x50))	/* P */
		{
			return TRUE;
		}
		else if ((PD_I2C_Read_Buffer[0] == 0x42)	/* B */	/* BOOT */
				 && (PD_I2C_Read_Buffer[1] == 0x4F)	/* O */
				 && (PD_I2C_Read_Buffer[2] == 0x4F)	/* O */
				 && (PD_I2C_Read_Buffer[3] == 0x54))/* T */
		{
		}
		else if ((PD_I2C_Read_Buffer[0] == 0x50)	/* P */	/* PTCH */
				 && (PD_I2C_Read_Buffer[1] == 0x54)	/* T */
				 && (PD_I2C_Read_Buffer[2] == 0x43)	/* C */
				 && (PD_I2C_Read_Buffer[3] == 0x48))/* H */
		{
			// PD in PATCH mode (65988)
			// Do Other init Process?
		}
		else
		{
			// no define
		}
	}

	return FALSE;
#endif
}

#if (TYPEC_PD_PORT_POWER_CONTROL)
/**
 * @brief Controls the power to the GPIO for a specified port.
 *
 * This function enables or disables the power to the GPIO associated with the given port number.
 *
 * @param Port_Num The port number for which the GPIO power control is to be applied.
 * @param enable Set to 1 to enable power, or 0 to disable power.
 * @return UINT8 Returns 0 on success, or an error code on failure.
 */
UINT8 PD_GpioPowerCtrl(UINT8 Port_Num, UINT8 enable)		// [CHECKED]
{
	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	if (Port_Num == PD_Port1)
	{
		if (enable)
		{
			EC_PA_PPEXT_OFF_OFF();
		}
		else
		{
			EC_PA_PPEXT_OFF_ON();
		}
	}
	else
	{
		if (enable)
		{
			EC_PB_PPEXT_OFF_OFF();
		}
		else
		{
			EC_PB_PPEXT_OFF_ON();
		}
	}

	return TRUE;
}
#endif

#if (HP_ALT_MODE_SUPPORT)
/**
 * @brief Retrieves the Vendor ID (VID) status for the specified port.
 *
 * This function returns the VID status associated with the given port number.
 *
 * @param Port_Num The port number for which to get the VID status.
 * @return UINT8 The VID status of the specified port.
 */
UINT8 PD_GetVID_STATUS(UINT8 Port_Num)		// [CHECKED]
{
	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_USER_VID_STATUS, PD_I2C_Read_Buffer, 0))
	{
		if (IS_MASK_SET(PD_I2C_Read_Buffer[1], BIT1+BIT2+BIT3))			/* Check whether it is manipulate at mode 1 ?? */
		{
			// UserMode1Status (It is reserved for HP ALT Mode Detection)
			asHPALTDataS[Port_Num].PD_HP_ALT_STATUS.field.HPALTMode = 1;				/* HP ALT Mode device is attached */
			asHPALTDataS[Port_Num].PD_HP_ALT_STATUS.field.UserVIDAltModeEntered = 1;	/* To keep VDM attention sta */
			asHPALTDataS[Port_Num].PD_HP_ALT_MODE.field.HAM_FSM = HPALT_DETECTED;
			asHPALTDataS[Port_Num].WaitState = HPALT_WaitStateTime;
		}

		TIPD_RamDebug(0xA1);
		TIPD_RamDebug(TPS65988_REG_USER_VID_STATUS);

		for (DebugTest = 0; DebugTest < 2; DebugTest++)
		{
			TIPD_RamDebug(PD_I2C_Read_Buffer[DebugTest]);
		}

		return TRUE;
	}

	return FALSE;
}

/**
 * @brief Retrieves the Vendor ID (VID) from an Attention (ATT) Vendor Defined Message (VDM) for the specified port.
 *
 * This function processes the Attention VDM received on the given port and extracts the Vendor ID (VID)
 * associated with the message. It is typically used in USB Power Delivery (PD) communication to identify
 * the vendor of the device sending the Attention message.
 *
 * @param Port_Num The port number from which to retrieve the VID from the Attention VDM.
 * @return UINT8 The extracted Vendor ID (VID) from the Attention VDM.
 */
UINT8 PD_GetVID_ATT_VDM(UINT8 Port_Num)		// [CHECKED]
{
	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_RX_USER_VID_ATT_VDM, PD_I2C_Read_Buffer, 0))
	{
		TIPD_RamDebug(0xA1);
		TIPD_RamDebug(TPS65988_REG_RX_USER_VID_ATT_VDM);

		for (DebugTest = 0; DebugTest < 29; DebugTest++)
		{
			TIPD_RamDebug(PD_I2C_Read_Buffer[DebugTest]);
		}

		PD_HPALT_VWireDataParser(Port_Num);
		return TRUE;
	}

	return FALSE;
}

/**
 * @brief Retrieves the Vendor ID (VID) for other Vendor Defined Messages (VDM) on the specified port.
 *
 * This function is used to obtain the VID associated with non-standard or other VDMs
 * for a given port number in the Power Delivery (PD) protocol context.
 *
 * @param Port_Num The port number for which the VID is to be retrieved.
 * @return UINT8 The Vendor ID corresponding to the specified port's other VDMs.
 */
UINT8 PD_GetVID_OTHER_VDM(UINT8 Port_Num)		// [CHECKED]
{
	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_RX_USER_VID_OTHER_VDM, PD_I2C_Read_Buffer, 0))
	{
		TIPD_RamDebug(0xA1);
		TIPD_RamDebug(TPS65988_REG_RX_USER_VID_OTHER_VDM);

		for (DebugTest = 0; DebugTest < 29; DebugTest++)
		{
			TIPD_RamDebug(PD_I2C_Read_Buffer[DebugTest]);
		}

		PD_HPALT_VWireDataParser(Port_Num);
		return TRUE;
	}

	return FALSE;
}
#endif

/**
 * @brief Periodic operation command handler for PD (Power Delivery) center.
 *
 * This function is called every 5 milliseconds to handle periodic tasks
 * related to the PD operation command center. It manages time-sensitive
 * operations, state updates, and communication required for PD functionality.
 *
 * Typical responsibilities may include:
 * - Monitoring PD status and events
 * - Executing scheduled PD commands
 * - Updating internal state machines
 * - Handling timeouts and retries
 *
 * Ensure this function is invoked at a consistent 5ms interval for correct operation.
 */
void Oem_Pd_OpCmdCenterT5ms(void)
{
	UINT8 u8_pd_port, j, k;

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		if (IS_MASK_SET(asPDDataS[u8_pd_port].Status0, PdRunInNormal) && IS_MASK_CLEAR(asPDDataS[u8_pd_port].Status0, PdStopService))
		{
			for (k = 0; k < PD_FLOWSIZE; k++)
			{
				if (asPDDataS[u8_pd_port].FlowVar[k])
				{
					for (j = 0; j < 8; j++)
					{
						if (IS_MASK_SET(asPDDataS[u8_pd_port].FlowVar[k], BIT(j)))
						{
							if ((sizeof(asRPDOPFuncStruct)/sizeof(sRPDOPFuncStruct)) > (k*8 + j))
							{
								asRPDOPFuncStruct[(k*8 + j)].hookFunc(u8_pd_port);
								//return;
							}

							CLEAR_MASK(asPDDataS[u8_pd_port].FlowVar[k], BIT(j));
						}
					}
				}
			}
		}
		else
		{
		}
	}
}

/**
 * @brief Handles the event when SMBus PD data status is OK for a given port.
 *
 * This function is called to process or handle the scenario where the SMBus Power Delivery
 * (PD) data status is reported as OK for the specified port number.
 *
 * @param Port_Num The port number (UINT8) for which the data status is OK.
 */
void Hook_SMBPdGetDataStatusOk(UINT8 Port_Num)		// [CHECKED]
{
	UINT8 u8_pd_port;

	if (IS_MASK_SET(PD_I2C_Read_Buffer[0], BIT1))
	{
		SET_MASK(asPDDataS[Port_Num].Status1, PdCCPolarity);
		SET_MASK(asPDDataS[Port_Num].FAStat, CC_POLARITY);		/* for factory tool use!! */
	}
	else
	{
		CLEAR_MASK(asPDDataS[Port_Num].Status1, PdCCPolarity);
		CLEAR_MASK(asPDDataS[Port_Num].FAStat, CC_POLARITY);	/* for factory tool use!! */
	}

	asPDDataS[Port_Num].DataStat = 0;
#ifdef AMD_BOOTTIME_TYPEC_DISK
	CLEAR_MASK(u8EVENT_PENDING,evt_usbdisk);
#endif

	if (IS_MASK_SET(PD_I2C_Read_Buffer[0], BIT4))
	{
		/* USB2 */
		SET_MASK(asPDDataS[Port_Num].DataStat, PdData_USB2);
#ifdef AMD_BOOTTIME_TYPEC_DISK
		SET_MASK(u8EVENT_PENDING,evt_usbdisk);
#endif
	}

	if (IS_MASK_SET(PD_I2C_Read_Buffer[0], BIT5))
	{
		/* USB3 */
		SET_MASK(asPDDataS[Port_Num].DataStat, PdData_USB3);
#ifdef AMD_BOOTTIME_TYPEC_DISK
		SET_MASK(u8EVENT_PENDING,evt_usbdisk);
#endif
	}

	if (IS_MASK_SET(PD_I2C_Read_Buffer[1], BIT0))
	{
		/* DP */
		SET_MASK(asPDDataS[Port_Num].DataStat, PdData_DP);
	}

	if (IS_MASK_SET(PD_I2C_Read_Buffer[1], BIT7))
	{
		/* HPD status */
		SET_MASK(asPDDataS[Port_Num].DataStat, PdData_HPD);
#if (EC_ELPM_SUPPORT)

		if (IS_MASK_SET(u8PowerSeq_Flag, eLPM_PWRBTN) && IS_MASK_SET(u8EVENT_STATUS, evt_lid))
		{
			/* LID close */
			SET_MASK(u8EC_PSW, ec_automation);
			u8AUTOMATION_RESUME = 2;
		}

#endif /* EC_ELPM_SUPPORT */
	}

	if (IS_MASK_SET(PD_I2C_Read_Buffer[2], BIT0))
	{
		/* TBT */
		SET_MASK(asPDDataS[Port_Num].DataStat, PdData_TBT);
	}

	if (IS_MASK_SET(PD_I2C_Read_Buffer[2], BIT7))
	{
		/* USB4 */
		SET_MASK(asPDDataS[Port_Num].DataStat, PdData_USB4);
	}

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		PD_FAStatus[u8_pd_port] = asPDDataS[u8_pd_port].FAStat;
	}
}

/**
 * @brief Retrieves and processes the SMBus PD (Power Delivery) status for the specified port.
 *
 * This function checks and updates the status of the SMBus Power Delivery for the given port number.
 * It may perform hardware or protocol-specific operations to determine if the status is OK.
 *
 * @param Port_Num The port number (UINT8) for which the PD status is to be checked.
 *
 * @note The implementation may require verification or further checks (see comment "NEED TO CHECK 0523").
 */
void Hook_SMBPdGetStatusOk(UINT8 Port_Num)		// NEED TO CHECK 0523
{
#if (SUPPORT_TI_6699x)
	UINT8 u8_pd_port, bTemp;
#else
	UINT8 u8_pd_port;
#endif

	if (IS_MASK_SET(PD_I2C_Read_Buffer[0], BIT0)) // check if need enhance for UCSI?
	{
		S55V_ON();	/* Set up S55V for TI PD PP1_CABLE and PD PP2_CABLE */
		SET_MASK(asPDDataS[Port_Num].Status1, PdPortConnect);
		SET_MASK(asPDDataS[Port_Num].FAStat, PORT_PARTNER_CONN_STATUS);	/* for factory tool use!! */
		u8PDAdp_MsgID_Cnt = 4;	/* 4 * 0.5Sec = 2Sec */

		if (IS_MASK_SET(PD_I2C_Read_Buffer[0], BIT6))
		{
			SET_MASK(asPDDataS[Port_Num].Status1, PdCurDataRole);
			//SET_MASK(asPDDataS[Port_Num].FAStat,DFP_ATTACHED);		/* for factory tool use!! */
		}
		else
		{
			CLEAR_MASK(asPDDataS[Port_Num].Status1, PdCurDataRole);
			//CLEAR_MASK(asPDDataS[Port_Num].FAStat,DFP_ATTACHED);		/* for factory tool use!! */
		}

#if (UCSI_SUPPORT)
		asPDDataS[Port_Num].Status4 = (PD_I2C_Read_Buffer[0] & 0x0E) >> 1;	/* Bit1~3 Connection State */
#endif
#if (SUPPORT_TI_6699x)

		if (asPDDataS[Port_Num].Status4 >= ti_1a_status_connstate_part_conn_rd_no_ra)
		{
			SET_MASK(asPDDataS[Port_Num].Status1, PdPowrConnect);
			SET_MASK(asPDDataS[Port_Num].Status2, PdPwrConnect);
		}
		else
		{
			CLEAR_MASK(asPDDataS[Port_Num].Status1, PdPowrConnect);
			CLEAR_MASK(asPDDataS[Port_Num].Status2, PdPwrConnect);
		}

		if (IS_MASK_CLEAR(PD_I2C_Read_Buffer[0], BIT5))
		{
			CLEAR_MASK(asPDDataS[Port_Num].Status1, PdCurPowrRole);
			SET_MASK(asPDDataS[Port_Num].FAStat, PWR_ATTACHED); 	/* for factory tool use!! */
			CLEAR_MASK(asPDDataS[Port_Num].FAStat, DFP_ATTACHED);	/* for factory tool use!! */
			SET_MASK(asPDDataS[Port_Num].Status2, PdSink);
		}
		else
		{
#if (TYPEC_PD_PORT_POWER_CONTROL)
			PD_GpioPowerCtrl(Port_Num,0);
#endif
			SET_MASK(asPDDataS[Port_Num].Status1, PdCurPowrRole);
			CLEAR_MASK(asPDDataS[Port_Num].FAStat, PWR_ATTACHED);	/* for factory tool use!! */
			SET_MASK(asPDDataS[Port_Num].FAStat, DFP_ATTACHED); 	/* for factory tool use!! */
			CLEAR_MASK(asPDDataS[Port_Num].Status2, PdSink);
		}

		CLEAR_MASK(asPDDataS[Port_Num].Status2, PdTypeCCurrent0+PdTypeCCurrent1);

		if (IS_MASK_CLEAR(asPDDataS[Port_Num].Status2, PdSink))
		{
			PD_GetActiveRDO(Port_Num);

			if ((asPDDataS[Port_Num].RDO[0] != 0)
					|| (asPDDataS[Port_Num].RDO[1] != 0)
					|| (asPDDataS[Port_Num].RDO[2] != 0)
					|| (asPDDataS[Port_Num].RDO[3] != 0))
			{
				SET_MASK(asPDDataS[Port_Num].Status1, PdCurContract);
				SET_MASK(asPDDataS[Port_Num].Status2, PdTypeCCurrent0+PdTypeCCurrent1);
				PD_GetActivePDO(Port_Num);
			}
			else
			{
				CLEAR_MASK(asPDDataS[Port_Num].Status1, PdCurContract);
				CLEAR_MASK(asPDDataS[Port_Num].Status2, PdTypeCCurrent0+PdTypeCCurrent1);

				if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 0))
				{
					asPDDataS[Port_Num].Status2 |= (PD_I2C_Read_Buffer[0] & 0x03) << 2;
				}
			}
		}
		else
		{
			PD_GetActivePDO(Port_Num);

			if ((asPDDataS[Port_Num].PDO[0] != 0)
					|| (asPDDataS[Port_Num].PDO[1] != 0)
					|| (asPDDataS[Port_Num].PDO[2] != 0)
					|| (asPDDataS[Port_Num].PDO[3] != 0))
			{
				SET_MASK(asPDDataS[Port_Num].Status1, PdCurContract);
				SET_MASK(asPDDataS[Port_Num].Status2, PdTypeCCurrent0+PdTypeCCurrent1);
				PD_GetActiveRDO(Port_Num);
			}
			else
			{
				CLEAR_MASK(asPDDataS[Port_Num].Status1, PdCurContract);
				CLEAR_MASK(asPDDataS[Port_Num].Status2, PdTypeCCurrent0+PdTypeCCurrent1);

				if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_PD_STATUS, PD_I2C_Read_Buffer, 0))
				{
					TIPD_RamDebug(0xFF);
					TIPD_RamDebug(asPDDataS[Port_Num].Status2);
					TIPD_RamDebug(PD_I2C_Read_Buffer[0]);
					bTemp = (PD_I2C_Read_Buffer[0] & 0x0C) >> 2;
					TIPD_RamDebug(bTemp);

					if (bTemp != 0)
					{
						bTemp -= 1;
					}

					asPDDataS[Port_Num].Status2 |= (bTemp << 2);
					TIPD_RamDebug(asPDDataS[Port_Num].Status2);
				}
			}
		}

#endif
	}
	else
	{
#if (Support_PD_pwr_switch_Delay)

		if (IS_MASK_SET(asPDDataS[Port_Num].Status3,PdPortEnable))
		{
			PwrSourceDebounce = T_MultPowerSwap_DEBOUNCE; // times base 10ms
		}

#endif
		PD_Init_Var(Port_Num, 0);
#if (TYPEC_PD_PORT_POWER_CONTROL)
		PD_GpioPowerCtrl(Port_Num,0);
#endif
		CLEAR_MASK(asPDDataS[Port_Num].Status0, PdUSBInit_OK);
		std_memset(&asPDDataS[Port_Num].PDO[0], 0x00, 4);
		std_memset(&asPDDataS[Port_Num].RDO[0], 0x00, 4);
		asPDCntS[Port_Num].SvidRetry = 0;
#if (UCSI_SUPPORT)
		Change_PD_PR_Rule(Port_Num, PD_RULE_Accept);
#endif
	}

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		PD_FAStatus[u8_pd_port] = asPDDataS[u8_pd_port].FAStat;
	}
}

/**
 * @brief Handles the event when the PD (Power Delivery) status is OK for the specified port.
 *
 * This function is called to process or respond to the PD status OK event for a given port number.
 *
 * @param Port_Num The port number (UINT8) for which the PD status is OK.
 */
void Hook_SMBPdGetPdStatusOk(UINT8 Port_Num)
{
	UINT8 bTemp;

	if (IS_MASK_SET(asPDDataS[Port_Num].Status1, PdPortConnect))
	{
		if (IS_MASK_SET(asPDDataS[Port_Num].Status2, PdSink))
		{
			if (IS_MASK_CLEAR(asPDDataS[Port_Num].Status1, PdCurContract))
			{
				TIPD_RamDebug(0xFF);
				TIPD_RamDebug(asPDDataS[Port_Num].Status2);
				TIPD_RamDebug(PD_I2C_Read_Buffer[0]);
				bTemp = (PD_I2C_Read_Buffer[0] & 0x0C) >> 2;
				TIPD_RamDebug(bTemp);

				if (bTemp != 0)
				{
					bTemp -= 1;
				}

				asPDDataS[Port_Num].Status2 |= (bTemp << 2);
				TIPD_RamDebug(asPDDataS[Port_Num].Status2);
			}
		}
	}

#if 0
	UINT8 u8_pd_port;

	if (IS_MASK_CLEAR(PD_I2C_Read_Buffer[0], BIT6))
	{
		CLEAR_MASK(asPDDataS[Port_Num].Status1, PdCurPowrRole);
		SET_MASK(asPDDataS[Port_Num].FAStat, PWR_ATTACHED);		/* for factory tool use!! */
		CLEAR_MASK(asPDDataS[Port_Num].FAStat, DFP_ATTACHED);	/* for factory tool use!! */
		SET_MASK(asPDDataS[Port_Num].Status2, PdSink);
	}
	else
	{
#if (TYPEC_PD_PORT_POWER_CONTROL)
		PD_GpioPowerCtrl(Port_Num,0);
#endif
		SET_MASK(asPDDataS[Port_Num].Status1, PdCurPowrRole);
		CLEAR_MASK(asPDDataS[Port_Num].FAStat, PWR_ATTACHED);	/* for factory tool use!! */
		SET_MASK(asPDDataS[Port_Num].FAStat, DFP_ATTACHED);		/* for factory tool use!! */
		CLEAR_MASK(asPDDataS[Port_Num].Status2, PdSink);
	}

#endif
	//	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	//	{
	//
	//		PD_FAStatus[u8_pd_port] = asPDDataS[u8_pd_port].FAStat;
	//	}
}

/**
 * @brief Retrieves the power status OK signal for the specified SMBus PD port.
 *
 * This function checks and returns the power status (OK or not) for the given
 * port number on the SMBus Power Delivery (PD) interface.
 *
 * @param Port_Num The port number for which to retrieve the power status.
 *
 * @note Ensure that Port_Num is within the valid range for the hardware.
 */
void Hook_SMBPdGetPwrStatusOk(UINT8 Port_Num)		// [CHECKED]
{
	UINT8 u8_pd_port;

	if (IS_MASK_SET(PD_I2C_Read_Buffer[0], BIT0))
	{
		SET_MASK(asPDDataS[Port_Num].Status1, PdPowrConnect);
	}
	else
	{
		CLEAR_MASK(asPDDataS[Port_Num].Status1, PdPowrConnect);
	}

	if (IS_MASK_SET(PD_I2C_Read_Buffer[0], BIT1))
	{
		CLEAR_MASK(asPDDataS[Port_Num].Status1, PdCurPowrRole);
		SET_MASK(asPDDataS[Port_Num].FAStat, PWR_ATTACHED);			/* for factory tool use!! */
		CLEAR_MASK(asPDDataS[Port_Num].FAStat, DFP_ATTACHED);		/* for factory tool use!! */
	}
	else
	{
#if (TYPEC_PD_PORT_POWER_CONTROL)
		PD_GpioPowerCtrl(Port_Num, 0);
#endif
		SET_MASK(asPDDataS[Port_Num].Status1, PdCurPowrRole);
		CLEAR_MASK(asPDDataS[Port_Num].FAStat, PWR_ATTACHED);		/* for factory tool use!! */
		SET_MASK(asPDDataS[Port_Num].FAStat, DFP_ATTACHED);			/* for factory tool use!! */
	}

	CLEAR_MASK(asPDDataS[Port_Num].Status2, PdTypeCCurrent0+PdTypeCCurrent1);
	asPDDataS[Port_Num].Status2 = PD_I2C_Read_Buffer[0];

	if (IS_PD_CONTRACT(PD_I2C_Read_Buffer[0]))
	{
		SET_MASK(asPDDataS[Port_Num].Status1, PdCurContract);
		PD_GetActiveRDO(Port_Num);
		PD_GetActivePDO(Port_Num);
	}
	else
	{
		CLEAR_MASK(asPDDataS[Port_Num].Status1, PdCurContract);
	}

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		PD_FAStatus[u8_pd_port] = asPDDataS[u8_pd_port].FAStat;
	}
}

/**
 * @brief Handles the event when the active Power Data Object (PDO) is successfully retrieved for a specific port.
 *
 * This function is called when the system has successfully obtained the active PDO for the specified port number.
 * It may perform actions such as updating internal state, notifying other modules, or triggering further processing
 * based on the active PDO information.
 *
 * @param Port_Num The port number for which the active PDO retrieval was successful.
 *
 * @note This function may require further verification or modification as indicated by the comment "NEED TO CHECK 0528".
 */
void Hook_SMBPdGetActivePDOOk(UINT8 Port_Num)		// NEED TO CHECK 0528
{
	UINT8 *u8PDO_RetryCnt;
	UINT8 *u8PDO_RetryDly;
#ifdef SUP_TI_PD_LEVEL_CHNAGE
	UINT16	Last_ContractWatt = 0;
#endif

	if (Port_Num == 0)
	{
		u8PDO_RetryCnt = &u8PDO1_Retry_Time;
		u8PDO_RetryDly = &u8PDO1_Retry_Delay;
	}
	else
	{
		u8PDO_RetryCnt = &u8PDO2_Retry_Time;
		u8PDO_RetryDly = &u8PDO2_Retry_Delay;
	}

#ifdef SUP_TI_PD_LEVEL_CHNAGE

	if (asPDDataS[Port_Num].ContractWatt && IS_MASK_SET(asPDDataS[Port_Num].Status3, Pd_PortEnable))
	{
		Last_ContractWatt = asPDDataS[Port_Num].ContractWatt;
	}

#endif
	asPDDataS[Port_Num].ContractCurrent = ((UINT16)((PD_I2C_Read_Buffer[1] & 0x03) << 8) + PD_I2C_Read_Buffer[0]);
	asPDDataS[Port_Num].ContractCurrent_Lo = (UINT8)(asPDDataS[Port_Num].ContractCurrent);
	asPDDataS[Port_Num].ContractCurrent_Hi = (UINT8)(asPDDataS[Port_Num].ContractCurrent >> 8);
	asPDDataS[Port_Num].ContractVolt = ((UINT16)((PD_I2C_Read_Buffer[2] & 0x0F) << 8) + PD_I2C_Read_Buffer[1]);
	asPDDataS[Port_Num].ContractVolt = (asPDDataS[Port_Num].ContractVolt >> 2);
	asPDDataS[Port_Num].ContractVolt_Lo = (UINT8)(asPDDataS[Port_Num].ContractVolt);
	asPDDataS[Port_Num].ContractVolt_Hi = (UINT8)(asPDDataS[Port_Num].ContractVolt >> 8);
	u32PDAdp_Volt = asPDDataS[Port_Num].ContractVolt;
	u32PDAdp_Curr = asPDDataS[Port_Num].ContractCurrent;
	asPDDataS[Port_Num].ContractWatt= ((u32PDAdp_Volt * u32PDAdp_Curr)/1000);	/* the unit is 0.5W */
	asPDDataS[Port_Num].ContractWatt_Lo = (UINT8)(asPDDataS[Port_Num].ContractWatt);
	asPDDataS[Port_Num].ContractWatt_Hi = (UINT8)(asPDDataS[Port_Num].ContractWatt >> 8);
#if 0
	/* if PDO watt is 0 or 15W(5V/3A) then do retry function!! */
	//if(IS_MASK_SET(PD1Status1,PdCurContract))
	{
		if ((asPDDataS[Port_Num].ContractWatt == 0)
				|| ((asPDDataS[Port_Num].ContractVolt == 100) && (asPDDataS[Port_Num].ContractCurrent == 300)))
		{
			if (*u8PDO_RetryCnt != 3)
			{
				(*u8PDO_RetryCnt)++;
				*u8PDO_RetryDly = 3;
				asPDDataS[Port_Num].ContractCurrent= 0;
				asPDDataS[Port_Num].ContractCurrent_Lo = 0;
				asPDDataS[Port_Num].ContractCurrent_Hi = 0;
				asPDDataS[Port_Num].ContractVolt = 0;
				asPDDataS[Port_Num].ContractVolt_Lo = 0;
				asPDDataS[Port_Num].ContractVolt_Hi = 0;
				asPDDataS[Port_Num].ContractWatt = 0;
				asPDDataS[Port_Num].ContractWatt_Lo = 0;
				asPDDataS[Port_Num].ContractWatt_Hi = 0;
			}
		}
	}
#endif
#ifdef SUP_TI_PD_LEVEL_CHNAGE

	if (asPDDataS[Port_Num].ContractWatt && Last_ContractWatt && (Last_ContractWatt!=asPDDataS[Port_Num].ContractWatt))
	{
		CLEAR_MASK(asPDDataS[Port_Num].Status3, PdPortEnableDone|Pd_PortEnable);
	}

#endif
}

/**
 * @brief Checks the currently active Power Data Object (PDO).
 *
 * This function is responsible for verifying the status of the active PDO.
 * It may be used to ensure that the correct PDO is selected and active,
 * and to perform any necessary actions or checks related to power delivery.
 *
 * @note The implementation details should be reviewed and updated as needed.
 */
void Hook_CheckActivePDO(void)		// NEED TO CHECK 0528
{
#if 0
	UINT8 Port_Num = 0;
	UINT8 *u8PDO_RetryDly;

	if (u8PD_Init_Timer)
	{
		return;
	}

	for (Port_Num = 0; Port_Num < PD_PortAll; Port_Num++)
	{
		if (IS_MASK_SET(asPDDataS[Port_Num].Status0, PdStopService))
		{
			//port stop or waiting.
			return;
		}

		if (IS_MASK_CLEAR(asPDDataS[Port_Num].Status0, PdRunInNormal))
		{
			return;
		}

		if (IS_MASK_SETS(asPDDataS[Port_Num].Status1, PdPortConnect|PdCurContract)
				&& IS_MASK_SET(asPDDataS[Port_Num].Status2, PdSink))
		{
			if (Port_Num == 0)
			{
				u8PDO_RetryDly = &u8PDO1_Retry_Delay;
			}
			else
			{
				u8PDO_RetryDly = &u8PDO2_Retry_Delay;
			}

			if ((*u8PDO_RetryDly))
			{
				(*u8PDO_RetryDly)--;

				if ((*u8PDO_RetryDly)==0)
				{
					SET_MASK(asPDDataS[Port_Num].FlowVar[1], tiGet_ActivePDO);
				}
			}
		}
	}

#endif
}

/**
 * @brief Initializes Power Delivery (PD) variables for the specified port.
 *
 * This function sets up or resets the PD-related variables for a given port.
 * The initialization behavior may depend on the value of the 'all' parameter.
 *
 * @param PortN The port number to initialize.
 * @param all If non-zero, initializes variables for all ports; otherwise, only for the specified port.
 *
 * @note Function implementation needs to be checked as of 05/07.
 */
void PD_Init_Var(UINT8 PortN, UINT8 all)		// NEED TO CHECK 0507
{
	if (all)
	{
		asPDDataS[PortN].Status0 = 0x00;
		asPDDataS[PortN].PwrStat= 0x00;
		asPDDataS[PortN].SVIDMsgID = 0x00;
	}

	if (((asPDDataS[PortN].ContractVolt*5)/100) < 20)
	{
		CLEAR_MASK(u8POWER_FLAG1, pdadp_lower20V);
	}

	asPDDataS[PortN].Status1 = 0x00;
	asPDDataS[PortN].Status2 = 0x00;
	asPDDataS[PortN].Status3 = 0x00;
	CLEAR_MASK(u8PD_Source_Port, (source_pd_port1 << PortN));
	asPDDataS[PortN].Status4 = 0x00;
	asPDDataS[PortN].DataStat = 0x00;
	asPDDataS[PortN].SVID = 0x00;
	asPDDataS[PortN].SVID_Lo = 0x00;
	asPDDataS[PortN].SVID_Hi = 0x00;
	asPDDataS[PortN].ContractVolt = 0x00;
	asPDDataS[PortN].ContractVolt_Lo = 0x00;
	asPDDataS[PortN].ContractVolt_Hi = 0x00;
	asPDDataS[PortN].ContractCurrent = 0x00;
	asPDDataS[PortN].ContractCurrent_Lo = 0x00;
	asPDDataS[PortN].ContractCurrent_Hi = 0x00;
	asPDDataS[PortN].ContractWatt = 0x00;
	asPDDataS[PortN].ContractWatt_Lo = 0x00;
	asPDDataS[PortN].ContractWatt_Hi = 0x00;
	asPDDataS[PortN].BC12Current = 0x00;
	asPDDataS[PortN].FAStat = 0x00;
	u8PD_WDT_Timer = 10;
#if (HP_PD_UCSI_MSG_SUPPORT)
	pd_battery_update_done.U8_update_done[0] = 0;
	PdBattery.Ucsi.raw[0].DelayCount = 0;
#if (PD_PortAll >= 2)
	pd_battery_update_done.U8_update_done[1] = 0;
	PdBattery.Ucsi.raw[1].DelayCount = 0;
#endif
#endif
#if (Support_HP_ADP_PDO_SELECT)
	CLEAR_MASK(hp_pd_adp_selcet[PortN],get_pdo_list+get_active_pdo+get_svid_flg+allow_send_SRDY+check_complete_flg);
#endif
	CLEAR_MASK(asPDDataS[PortN].RSP_STATUS, PD_4CC_SRDY_Busy);

	if (PortN == PD_Port1)
	{
		PD1_FAStatus = 0;
	}
	else
	{
		PD2_FAStatus = 0;
	}
}
#if 0
void PD_Init_Var(UINT8 PortN,UINT8 all)
{
	if (all)
	{
		asPDDataS[PortN].Status0 = 0x00;
		asPDDataS[PortN].PwrStat= 0x00;
		asPDDataS[PortN].SVIDMsgID = 0x00;
	}

	asPDDataS[PortN].Status1 = 0x00;
	asPDDataS[PortN].Status2 = 0x00;
	asPDDataS[PortN].Status3 = 0x00;
	asPDDataS[PortN].Status4 = 0x00;
	asPDDataS[PortN].DataStat = 0x00;
	asPDDataS[PortN].SVID = 0x00;
	asPDDataS[PortN].ContractVolt = 0x00;
	asPDDataS[PortN].ContractCurrent = 0x00;
	asPDDataS[PortN].ContractWatt = 0x00;
	asPDDataS[PortN].BC12Current = 0x00;
	asPDDataS[PortN].FAStat = 0x00;
	u8PD_WDT_Timer = 10;
	PD_FAStatus[PortN] = 0;
}
#endif

/**
 * @brief Checks if the 4CC (Four-Character Code) command queue is empty for the specified port.
 *
 * This function determines whether there are any pending 4CC commands for the given port number.
 *
 * @param Port_Num The port number to check for pending 4CC commands.
 * @return UINT8 Returns a non-zero value if the 4CC command queue is empty, zero otherwise.
 */
UINT8 PD_Chk4ccCmdEmpty(UINT8 Port_Num)		// NEED TO CHECK 0528
{
	UINT16 count = 0;

	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	if (PD_IntRBuf[3] & 0x80)
	{
		PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD2;
	}
	else
	{
		PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
	}

	do
	{
		count++;

		if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[Port_Num].address, 1,PD_I2C_Write_Buffer, 5,PD_I2C_Read_Buffer))
		{
			if (PD_I2C_Read_Buffer[1]
					|| PD_I2C_Read_Buffer[2]
					|| PD_I2C_Read_Buffer[3]
					|| PD_I2C_Read_Buffer[4])
			{
			}
			else
			{
				return 1;
			}
		}

		Delay1MS(10);
	}
	while (count < 30);

	//i2C_OneShotWrBuf[0] = TPS65988_REG_CMD1;
	PD_I2C_Write_Buffer[1] = 4;
	PD_I2C_Write_Buffer[2] = 'A'; //A
	PD_I2C_Write_Buffer[3] = 'B'; //B
	PD_I2C_Write_Buffer[4] = 'R'; //R
	PD_I2C_Write_Buffer[5] = 'T'; //T
	I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[Port_Num].address, 6, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer);
	return 0;
}
/*
 * Data Status register (0x5F) change
 */
/**
* @brief Retrieves the 4CC (Four-Character Code) command return value for the specified port.
*
* This function is used to obtain the result of a 4CC command operation for a given port number.
* The exact nature of the 4CC command and its return value may depend on the implementation details.
*
* @param Port_Num The port number for which to retrieve the 4CC command return value.
* @return UINT8 The return value of the 4CC command for the specified port.
*/
UINT8 PD_Get4ccCmdRet(UINT8 Port_Num)		// NEED TO CHECK 0528
{
	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	if (!PD_Chk4ccCmdEmpty(Port_Num))
	{
		return FALSE;
	}

	//if (IS_MASK_SET(TI_4CC_Cmd_Wait[Port_Num],ucsi_cmd_wait))
	{
		//CLEAR_MASK(TI_4CC_Cmd_Wait[Port_Num],ucsi_cmd_wait);
		if (PD_IntRBuf[3] & 0x80)
		{
			PD_I2C_Write_Buffer[0] = TPS65988_REG_DATA2;
		}
		else
		{
			PD_I2C_Write_Buffer[0] = TPS65988_REG_DATA1;
		}

		if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[Port_Num].address, 1, PD_I2C_Write_Buffer, 2, PD_I2C_Read_Buffer))
		{
			//if (PD_I2C_Read_Buffer[1]==0x00)
			//{
			//	SET_MASK(TI_4CC_Cmd_Wait[Port_Num], cmd_ok);
			//}
			//else
			//{
			//	SET_MASK(TI_4CC_Cmd_Wait[Port_Num], cmd_fail);
			//}
		}
	}
	return TRUE;
}

/**
 * @brief Handles the SMBus PD (Power Delivery) interrupt event for the specified port.
 *
 * This function is called when an interrupt event related to SMBus Power Delivery
 * occurs on the given port. It processes the interrupt and performs any necessary
 * actions to handle the event.
 *
 * @param PortN The port number (UINT8) for which the interrupt event occurred.
 */
void Hook_SMBPdGetIntEvtOk(UINT8 PortN)
{
	if (IS_MASK_SET(PD_IntRBuf[0], BIT3) || IS_MASK_SET(PD_IntRBuf[3], BIT2)) // Plug in / out , Status register (0x1A) change.
	{
		//Status register (0x1A) change. get plug in / out
		PD_GetStatus(PortN);
	}

	if (IS_MASK_SET(PD_IntRBuf[0], BIT4)) // PRSwapComplete
	{
		SET_MASK(asPDDataS[PortN].RSP_STATUS, PD_PRSwapComplete);
		TIPD_RamDebug(0x30);
	}

	if (IS_MASK_SET(PD_IntRBuf[3], BIT6))
	{
		SET_MASK(asPDDataS[PortN].RSP_STATUS, PD_Cmd1Complete);
		TIPD_RamDebug(0x31);
	}

#if (SUPPORT_SINK_READY)

	if (IS_MASK_SET(PD_IntRBuf[1], BIT0))
	{
		SET_MASK(asPDDataS[PortN].Status1, PdSnkReady);
		TI_PS_Rdy_En_Dly[PortN] = TI_PS_Rdy_To_Set_Path_Dly;	/* Delay 50ms to enable path */
	}

#endif

	if (IS_MASK_SET(PD_IntRBuf[1], BIT3))
	{
		//Get SVID
		PD_GetSVID(PortN);
	}

	if (IS_MASK_SET(PD_IntRBuf[1], BIT4))          // NewContractAsCons
	{
		SET_MASK(asPDDataS[PortN].RSP_STATUS, PD_NewContractAsCons);
		//SET_MASK(u8SMBus2_Flag4,GetPD1ActivePDO);
		PD_GetActivePDO(PortN);
		TIPD_RamDebug(0x34);
	}

	if (IS_MASK_SET(PD_IntRBuf[1], BIT5))          // NewContractAsProv
	{
		SET_MASK(asPDDataS[PortN].RSP_STATUS, PD_NewContractAsProv);
		TIPD_RamDebug(0x35);
	}

	if (IS_MASK_SET(PD_IntRBuf[1], BIT6))          // SourceCapMsgReady
	{
		SET_MASK(asPDDataS[PortN].RSP_STATUS, PD_SourceCapMsgReady);
		//SET_MASK(SMBus4Flag3,Get_PD1_30h_cmd);
		PD_GetPDO(PortN);
		TIPD_RamDebug(0x36);
	}

	if (IS_MASK_SET(PD_IntRBuf[3], BIT3))
	{
		//PD Status register (0x40) change
		//SET_MASK(u8SMBus2_Flag3,GetPD1PdStatus);
		PD_GetPdStatus(PortN);
	}

	if (IS_MASK_SET(PD_IntRBuf[3], BIT1))
	{
		//Data Status register (0x5F) change
		//SET_MASK(u8SMBus2_Flag3,GetPD1DataStatus);
		PD_GetDataStatus(PortN);
	}

#if (!SUPPORT_TI_6699x)

	if (IS_MASK_SET(PD_IntRBuf[3], BIT0))
	{
		//Power Status register (0x3F) change.
		//SET_MASK(u8SMBus2_Flag4,GetPD1PwrStatus);
		PD_GetPowerStatus(PortN);
	}

#endif

	if (PD_IntRBuf[3] & 0xC0)
	{
		PD_Get4ccCmdRet(PortN);
	}

#if (HP_ALT_MODE_SUPPORT)

	if (IS_MASK_SET(PD_IntRBuf[7], BIT0))
	{
		//UserVIDAltModeEntered.
		asHPALTDataS[PortN].PD_HP_ALT_STATUS.field.UserVIDAltModeEntered = 1;
		asHPALTDataS[PortN].PD_HP_ALT_STATUS.field.UserVIDAltModeExited = 0;
		PD_GetVID_STATUS(PortN);
	}

	if (IS_MASK_SET(PD_IntRBuf[7], BIT3))
	{
		//UserVIDAltModeOtherVDM
		asHPALTDataS[PortN].PD_HP_ALT_STATUS.field.UserVIDAltModeOtherVDM = 1;
		asHPALTDataS[PortN].PD_HP_ALT_STATUS.field.UserVIDAltModeAttnVDM = 0;

		if (asHPALTDataS[PortN].PD_HP_ALT_STATUS.field.UserVIDAltModeEntered)
		{
			PD_GetVID_OTHER_VDM(PortN);
			HPALT_VDMCmdTrig[PortN] = 0;
		}
	}
	//else if (IS_MASK_SET(PD_IntRBuf[3], BIT7))	//for TPS65988_REG_CMD2
	else if (IS_MASK_SET(PD_IntRBuf[3], BIT6))	//for TPS65988_REG_CMD1
	{
		if (HPALT_VDMCmdTrig[PortN])
		{
			HPALT_VDMCmdWait[PortN] = 5;
		}
	}

	if (IS_MASK_SET(PD_IntRBuf[7], BIT2))
	{
		//UserVIDAltModeAttnVDM
		asHPALTDataS[PortN].PD_HP_ALT_STATUS.field.UserVIDAltModeAttnVDM = 1;
		asHPALTDataS[PortN].PD_HP_ALT_STATUS.field.UserVIDAltModeOtherVDM = 0;
		PD_GetVID_ATT_VDM(PortN);

		if (!asHPALTDataS[PortN].PD_HP_ALT_STATUS.field.UserVIDAltModeEntered)
		{
			PD_GetVID_STATUS(PortN);
		}
	}

	if (IS_MASK_SET(PD_IntRBuf[7], BIT1))
	{
		PD_ClearHPALTVariables(PortN);
		//UserVIDAltModeExited.
		asHPALTDataS[PortN].PD_HP_ALT_STATUS.field.UserVIDAltModeExited = 1;
		// HP ALT Mode device is deattached
		asHPALTDataS[PortN].PD_HP_ALT_STATUS.field.UserVIDAltModeEntered = 0;
		asHPALTDataS[PortN].PD_HP_ALT_STATUS.field.GetVWireAttention_Done = 0;
		asHPALTDataS[PortN].PD_HP_ALT_STATUS.field.HPALTMode = 0;
	}

#endif //HP_ALT_MODE_SUPPORT
#if ((PD_MUX_ERROR_HANDLING) && (PLATFORM_ID == AMD_PLATFORM))

	if (IS_MASK_SET(PD_IntRBuf[9], BIT0))
	{
		if (PortN == AMD_APU_PORT)
		{
			TIPD_RamDebug(0xD1);
			TIPD_RamDebug(PortN);
			TIPD_RamDebug(0xFA);
			CLEAR_MASK(asPDDataS[PortN].FAStat, Mux_Err_Handle_Done+Mux_Err_Handle_AltReEntry+Mux_Err_Handle_MuxR);
			u8MUX_Reset_Deffered_Timer = MUX_RESET_DEFERRED_TIME;
			Ti_PD_GetDP_SIDStatus(PortN);
		}
	}

	if (IS_MASK_SET(PD_IntRBuf[6], BIT4))
	{
		TIPD_RamDebug(0xD1);
		TIPD_RamDebug(PortN);
		TIPD_RamDebug(0xFB);
		Ti_PD_GetDP_SIDStatus(PortN);
	}

#endif
}

/**
 * @brief Initializes the Power Delivery (PD) port.
 *
 * This function performs the necessary initialization for the specified PD port.
 *
 * @param Port_Num The number of the PD port to initialize.
 */
void PD_Port_Init(UINT8 Port_Num)
{
	// if in main() start,  PD still in boot mode. can't get 'APP'
	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_MODE, PD_I2C_Read_Buffer, 0))
	{
		if ((PD_I2C_Read_Buffer[0] == 0x41) && (PD_I2C_Read_Buffer[1] == 0x50) && (PD_I2C_Read_Buffer[2] == 0x50))		/* 'APP' */
		{
#if (TYPEC_PD_ROMLESS)
#if 0

			if (BRAM[46]==0xAA) // Call from 0x89 CMD (0x66 port and 0x6C port)
			{
				ASM_WriteDoubleMappingReg(&BRAM[46], 0x00); 		// Clear BRAM[46] to 0
				ECAutoPowerOn = 1;
			}

#endif
			SET_MASK(u8PD_RomLess_Proc, (PD_PatchOk << Port_Num));
			CLEAR_MASK(u8PD_RomLess_Proc, (PD_Patching << Port_Num));
			PD_UpdateTimeout = 0;
#if (PD_PortAll > 1)

			if ((Port_Num == PD_Port2) && (asPDDataS[PD_Port1].Status0, PdRunInNormal+PdRunInit))
#else
			if (1)
#endif
			{
				if (IS_MASK_SET(u8POWER_FLAG3, pd_fw_update))
				{
#if (EC_ROM_LOG_SUPPORT)
					Oem_ReadECRomLog();
					SPIBuffer[ECLOG_PD_IC_UPDATE] = 0x00;
					Oem_SaveECRomLog();
#endif
					CLEAR_MASK(u8POWER_FLAG3, pd_fw_update);
					BRAM[46] = 0x00;
					u8EC_Auto_Power_On = 1;
				}
			}

			PDRomLess_WACnt = 0;
#if 0

			if (BRAM[45]==0xBB)
			{
				ASM_WriteDoubleMappingReg(&BRAM[45], 0x00); 	// Clear BRAM[45] to 0
				ASM_WriteDoubleMappingReg(&BRAM[44], 0xCC); 	// Set BRAM[44] for check
				ASM_WriteDoubleMappingReg(&BRAM[43], 0xDD); 	// Set BRAM[43] for check
				SET_MASK(ECRAM7F, TBTUpdate);
				ResetPDStep = PDStep_HResetOff;

				if (SystemIsS0)
				{
					Oem_TriggerS0S5(SC_PDWA_RESET_B5, TurnOffRVCC);
				}
			}

#endif
#endif
#if 0

			if (IS_MASK_SET(u8POWER_FLAG3,pd_fw_update))
			{
				BRAM[53]=0x00;			// BRAM[53] = 0, EC power down before
#if (EC_ROM_LOG_SUPPORT)
				Oem_ReadECRomLog();
				SPIBuffer[ECLOG_PD_IC_UPDATE] = 0x00;
				Oem_SaveECRomLog();
#endif
				CLEAR_MASK(u8POWER_FLAG3,pd_fw_update);
				u8EC_Auto_Power_On = 1;
			}

#endif

			if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 0))
			{
#if (SUPPORT_PD_BC12)
				PD_I2C_Read_Buffer[3] &= 0x23;
				// 31 ~ 30  11b :  BC1.2 and proprietary detection enabled
				// 28 ~ 26  010b:  Charger advertise disabled
				PD_I2C_Read_Buffer[3] |= 0xC0;
#endif
				// Type-C Current advertisement 3A
				PD_I2C_Read_Buffer[0] &= 0xFC;
				PD_I2C_Read_Buffer[0] |= 0x02;
#if 0	// NEED TO CHECK 0527
				/* clear reg 0x29 bit19. */
				PD_I2C_Read_Buffer[2] &= 0xF7;
#endif

				if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 4, 0))
				{
#if (SUPPORT_PD_BC12)
					// Default set disable status
					asPDDataS[Port_Num].BC12_Status.field.SetAction = BC12_Disable;
					asPDDataS[Port_Num].BC12_Status.field.SetBackup = BC12_Disable;
#endif
				}

				/* Sync. PortRole status */
				if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_PORT_CONFIG, PD_I2C_Read_Buffer, 0))
				{
					asPDDataS[Port_Num].BC12_Status.field.SetPortRole = (PD_I2C_Read_Buffer[0] & 0x03);
					asPDDataS[Port_Num].BC12_Status.field.SetPortRoleBackup = (PD_I2C_Read_Buffer[0] & 0x03);
				}

				/* Set event mask */
				if (USBPD_SetEvtMask(Port_Num))
				{
					//USBPD_SetEvtMask1(PD_Port2);    //WA for Port B use TBT by TI Antony's suggestion.
#if (TYPEC_PD_SLEEP_MODE)
					PD_I2C_Read_Buffer[0] = TPS65988_REG_SLEEP_CONFIG;
					PD_I2C_Read_Buffer[1] = 1;
					PD_I2C_Read_Buffer[2] = 0x05; // Wait 1000ms to sleep
					I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[Port_Num].address, 3, PD_I2C_Read_Buffer, 0, PD_I2C_Read_Buffer);
#endif
					//GET PORT CONNECT STATUS.
					bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_STAUS, PD_I2C_Read_Buffer, 0);
					SET_MASK(asPDDataS[Port_Num].FlowVar[0],tiGet_Version);
					SET_MASK(asPDDataS[Port_Num].FlowVar[1],tiGet_OTP_Config);
					SET_MASK(asPDDataS[Port_Num].FlowVar[1],tiGet_CusVer);
#if (HP_ALT_MODE_SUPPORT)
					PD_ClearHPALTVariables(Port_Num);
					asHPALTDataS[Port_Num].PD_HP_ALT_STATUS.byte = 0;
#endif

					if (IS_MASK_SET(PD_I2C_Read_Buffer[0], BIT0))
					{
#if (SUPPORT_TI_6699x)
						SET_MASK(asPDDataS[Port_Num].FlowVar[0],tiGet_PDO+tiGet_RDO+tiGet_SVID+tiGet_Status+tiGet_PdStatus+tiGet_DataStatus);
						SET_MASK(asPDDataS[Port_Num].FlowVar[1],tiGet_ActivePDO);
#else
						SET_MASK(asPDDataS[Port_Num].FlowVar[0],tiGet_PDO+tiGet_RDO+tiGet_SVID+tiGet_Status+tiGet_PdStatus+tiGet_DataStatus+tiGet_PwrStatus);
#endif
#if (HP_ALT_MODE_SUPPORT)
						SET_MASK(asPDDataS[Port_Num].FlowVar[1],tiGet_VIDStatus);
#endif
#if (SUPPORT_SINK_READY)
						SET_MASK(asPDDataS[Port_Num].Status1, PdSnkReady);
#endif
					}
					else
					{
						// Port un-plug
						// init done.
#if (TYPEC_PD_PORT_POWER_CONTROL)
						PD_GpioPowerCtrl(Port_Num, 0);
#endif
					}

					SET_MASK(asPDDataS[Port_Num].Status0, PdRunInNormal+PdRunInit);
					asPDCntS[Port_Num].InitRetry = 0;
#if (SUPPORT_EPR_CHANGE)
					SET_MASK(PD_MISC2, PD_Set_Sup_EPR);	// Init SPR - EPR.
					SET_MASK(PD_MISC2, PD_Set_Sup_EPR2);
#endif
					return;
				}
			}
		}
		else if ((PD_I2C_Read_Buffer[0] == 'B')
				 && (PD_I2C_Read_Buffer[1] == 'O')
				 && (PD_I2C_Read_Buffer[2] == 'O')
				 && (PD_I2C_Read_Buffer[3] == 'T'))
		{
			// PD_Mode_Status = 0xE1; // for debug, check  PD in BOOT mode.
			// PD in dead battery mode (65988)
			// Do Other init Process?
		}
		else if ((PD_I2C_Read_Buffer[0] == 'P')
				 && (PD_I2C_Read_Buffer[1] == 'T')
				 && (PD_I2C_Read_Buffer[2] == 'C')
				 && (PD_I2C_Read_Buffer[3] == 'H'))
		{
			// PD_Mode_Status = 0xE2; // for debug, check PD in PTCH mode.
#if 0 //(TYPEC_PD_ROMLESS)
			// CLEAR_MASK(u8PD_RomLess_Proc,PD_HasSPI);
			// PD_GetPDFlashStatus(0);
			DelayXms(100);
			PD_PatchLoadCode();
			u8PD_Init_DelayTimer = 20;
#endif
#if (TYPEC_PD_ROMLESS)
			CLEAR_MASK(u8PD_RomLess_Proc, (PD_HasSPI << Port_Num));
			//DelayXms(100);

			//if ((PDMode_status == 0xEE) || (BRAM[xx] == 0xxx))	// For bios update trigger.
			if ((PD_UpdateTimeout < 2))
			{
				//DelayXms(100);
				PD_UpdateTimeout++;
				//PD_PatchLoadCode();
				PD_PatchLoadCode(Port_Num);
				// load PD1 & PD2
				// As check ac only status, the PD_IcInitDelayCnt = 20 cause 2 sec waiting time after finish PD FW ROMLESS
				// Not sure it's ok or not, just impact detect AC status.
				u8PD_Init_DelayTimer = 10;
			}

#endif
			// PD in PATCH mode (65988)
			// Do Other init Process?
		}
		else
		{
			// PD_Mode_Status = 0xFF; // for debug, check PD in unknow mode.
			// no define
		}
	}
	else
	{
		if (asPDCntS[Port_Num].InitRetry <= 10)
		{
			asPDCntS[Port_Num].InitRetry++;
			PD_RESET_ON_X(10);
#if (PD_PortAll > 1) && (PD_ONE_CHIP_ONE_PORT)
			PD_Init_Var(Port_Num, 1);
#else
			PD_Init_Var(0, 1);
			PD_Init_Var(1, 1);
#endif
			return;
		}
		else
		{
			SET_MASK(asPDDataS[Port_Num].Status0, PdAbnormal);
			return;
		}
	}
}

/**
 * @brief Initializes the OEM Power Delivery (PD) interface.
 *
 * This function sets up and configures the necessary hardware and software
 * components required for Power Delivery operations in the OEM context.
 * It should be called during system initialization before any PD-related
 * functionality is used.
 *
 * @note This function is platform-specific and may interact with TI PD controllers.
 */
void Oem_Pd_Init(void)
{
	UINT8 u8_pd_port, Port_Num;

	if (u8PD_Init_Timer)
	{
		u8PD_Init_Timer--;

		switch (u8PD_Init_Timer)
		{
		case 8 :
			PD_RESET_ON();
			break;

		case 5 :
			PD_RESET_OFF();
			break;

		case 0 :
#if (PD_ONE_CHIP_ONE_PORT)
			Port_Num = PD_PortAll;
#else
			Port_Num = 1;
#endif

			for (u8_pd_port = 0; u8_pd_port < Port_Num; u8_pd_port++)
			{
				Chk_4CC_CMD_Empty(u8_pd_port, TPS65988_REG_CMD1);
				/* for TBT */
				//SMBInfoBuff[0] = 'G';
				//SMBInfoBuff[1] = 'a';
				//SMBInfoBuff[2] = 'i';
				//SMBInfoBuff[3] = 'd';
				/* for non-TBT */
				PD_I2C_Write_Buffer[0] = 'G';   /* GAID */
				PD_I2C_Write_Buffer[1] = 'A';
				PD_I2C_Write_Buffer[2] = 'I';
				PD_I2C_Write_Buffer[3] = 'D';

				if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[u8_pd_port].address, TPS65988_REG_CMD1, PD_I2C_Write_Buffer, 4, 0))
				{
				}
			}

			u8PD_Init_DelayTimer = 30;		/* change 20 to 30 */
#if (TYPEC_PD_ROMLESS)
			PD_UpdateTimeout=0;
			PDPatchModeReadyCnt = 2;
#endif
			PD_Init_Var(0,1);
			PD_Init_Var(1,1);
			break;
		}

		return;
	}

	if (u8PD_Init_DelayTimer)
	{
		/* delay power on status */
		u8PD_Init_DelayTimer--;
#if (TYPEC_PD_ROMLESS)

		/* G3TA/G3TC W/A to reduce init delay time (by project) */
		if (asPDIntrS[PD_Port1].IsPDIntTrig() && (PDPatchModeReadyCnt != 0))
		{
			if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[PD_Port1].address, TPS65988_REG_INTEVT1, PD_I2C_Read_Buffer, 0))
			{
				if (IS_MASK_SET(PD_I2C_Read_Buffer[10], BIT1))	/* BIT1: Ready for Patch */
				{
					PDPatchModeReadyCnt--;

					if (PDPatchModeReadyCnt == 0)
					{
						u8PD_Init_DelayTimer = 0;
					}
				}
			}
		}

#endif

		if (u8PD_Init_DelayTimer != 0)
		{
			return;
		}
	}

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		if (IS_MASK_CLEAR(asPDDataS[u8_pd_port].Status0, PdRunInit+PdAbnormal))
		{
			PD_Port_Init(u8_pd_port);
		}
	}
}

#if (SUP_PD_Mode_Check)
/**
 * @brief Checks the current Power Delivery (PD) mode and performs necessary actions.
 *
 * This function evaluates the current PD mode status and executes any required
 * operations or state transitions based on the mode. It is typically called
 * periodically or in response to PD-related events to ensure the system remains
 * in the correct operating mode.
 *
 * @note The specific actions performed depend on the implementation and the
 *       supported PD modes.
 */
void PD_Mode_Check(void)
{
	BYTE ret=0;
	BYTE i;

	if (SystemIsS5)
	{
		if (IS_MASK_SET(PD_Misc, PD_Misc_Recheck))
		{
			PD_Misc = 0;

			for (i = 0 ; i<PD_PortAll ; i++)
			{
				ret = PD_GetBootMode(i);

				if (ret == ti_pd_get_mode_status_app)
				{
					SET_MASK(PD_Misc, PD_mode_app);
				}
				else if (ret == ti_pd_get_mode_status_patch)
				{
					SET_MASK(PD_Misc, PD_mode_patch);
					PD_Init_Var(i,1);
				}
				else //if(ret == ti_pd_get_mode_status_patch)
				{
					SET_MASK(PD_Misc, PD_mode_other);
				}
			}
		}
	}
}
#endif

/**
 * @brief Handles the interrupt service routine for the OEM Power Delivery (PD) module.
 *
 * This function is called when a PD-related interrupt occurs. It processes
 * the interrupt and performs necessary actions to handle PD events.
 *
 * @note Ensure this function is executed with minimal latency to maintain
 *       proper PD communication and event handling.
 */
void Oem_Pd_InterruptService(void)		// [CHECKED]
{
	UINT8 u8_pd_port, j;

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		if (IS_MASK_SET(asPDDataS[u8_pd_port].Status0, PdRunInNormal) && IS_MASK_CLEAR(asPDDataS[u8_pd_port].Status0, PdStopService))
		{
			if (asPDIntrS[u8_pd_port].IsPDIntTrig())
			{
				u8PD_SrvDone_Time = 3;

				if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[u8_pd_port].address, TPS65988_REG_INTEVT1, PD_I2C_Read_Buffer, 0))
				{
					*asPDIntrS[u8_pd_port].Delay = 0;
					TIPD_RamDebug(0xA1);
					TIPD_RamDebug(TPS65988_REG_INTEVT1);

					for (DebugTest = 0; DebugTest < 11; DebugTest++)
					{
						TIPD_RamDebug(PD_I2C_Read_Buffer[DebugTest]);
					}

					for (j = 0; j < 11; j++)
					{
						if (PD_I2C_Read_Buffer[j] != 0x00)
						{
							if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[u8_pd_port].address, TPS65988_REG_INTCLR1, PD_I2C_Read_Buffer, 11, 0))
							{
								TIPD_RamDebug(0xA1);
								TIPD_RamDebug(TPS65988_REG_INTCLR1);

								for (DebugTest = 0; DebugTest < 11; DebugTest++)
								{
									TIPD_RamDebug(PD_I2C_Read_Buffer[DebugTest]);
								}

								std_memcpy(&PD_IntRBuf[0], PD_I2C_Read_Buffer, 11);
								asPDIntrS[u8_pd_port].hookGetfunc(u8_pd_port);
							}

							/** Using "break" to instead of "return" to avoid duplicating to execute hookGetFunc
							 ** for the same port and scan other channel.
							 ** Allow other ports to continue/succeed processing **/
							break;
						}
					}

					// for indicate UART debug message!!
					if (IS_MASK_SET(u8Uart_Msg_Device, Msg_PD))
					{
#ifdef UART_DEBUG
						my_print2(0,"PD_INT: ");
#endif
						TIPD_RamDebug(0xA1);

						for (j = 0 ; j < 11 ; j++)
						{
#ifdef UART_DEBUG
							my_print2(0,"0x%b, ", PD_IntRBuf[j]);
#endif
							TIPD_RamDebug(PD_IntRBuf[j]);
						}

#ifdef UART_DEBUG
						my_print2(0,"\n");
#endif
					}
				}
			}
		}
	}
}

/**
 * @brief Monitors the Watchdog Timer (WDT) status for the OEM Power Delivery (PD) module.
 *
 * This function is responsible for checking and handling the Watchdog Timer (WDT)
 * within the OEM PD context. It may perform actions such as resetting the WDT,
 * logging WDT events, or taking corrective measures if a WDT timeout is detected.
 *
 * @note Review required: Function implementation needs to be checked as of 0528.
 */
void Oem_Pd_WdtMonitor(void)		// NEED TO CHECK 0528
{
	UINT8 reinit = 0;
	UINT8 busy_nochk = 0;
	UINT8 u8_pd_port;

	if (u8PD_WDT_Timer)
	{
		u8PD_WDT_Timer--;
		return;
	}

	if (u8PD_Init_Timer)
	{
		return;
	}

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		if (IS_MASK_CLEAR(asPDDataS[u8_pd_port].Status0, PdRunInNormal) || (asPDIntrS[u8_pd_port].IsPDIntTrig()))
		{
			busy_nochk = 1;
		}
	}

	if (busy_nochk)
	{
		return;
	}

	if (!Read_ACIN())
	{
		for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
		{
			if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3, Pd_PowerSource)			/* Power source from PD, but no AC in. */
					&& IS_MASK_CLEAR(asPDDataS[u8_pd_port].Status3, PdPortLearn))	/* And not in learning mode            */
			{
				reinit = 1;
			}
		}
	}
	else
	{
		reinit = 0;
	}

	if (reinit)
	{
		u8PD_Mos_FailCount++;
	}
	else
	{
		u8PD_Mos_FailCount = 0;
	}

	if (reinit && (u8PD_Mos_FailCount >= 40))		/* 500ms * 40 = 20sec. */
	{
		u8PD_Mos_FailCount = 0;

		for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
		{
			PD_I2C_Write_Buffer[0] = TPS65988_REG_VERSION;

			if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[u8_pd_port].address, 1, PD_I2C_Write_Buffer, 5, PD_I2C_Read_Buffer))
			{
				PD_Init_Var(u8_pd_port, 1);
				TI_SetPwrRdy_WA[u8_pd_port] = 0;
			}
		}

		u16PD_SysVoltage = 0;
		u16PD_SysCurrent = 0;
		u32PDAdp_Volt = 0;
		u32PDAdp_Curr = 0;
	}
}

/**
 * @brief Reconnects the specified TI port.
 *
 * This function handles the reconnection process for the given port.
 *
 * @param Port The port number (of type UINT8) to be reconnected.
 */
void Ti_Port_Reconnect(UINT8 Port)		// [CHECKED]
{
	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port].address, TPS65988_REG_PORT_CONFIG, PD_I2C_Read_Buffer, 0))
	{
		if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[Port].address, TPS65988_REG_PORT_CONFIG, PD_I2C_Read_Buffer, u8SMbus_Byte_Count, 0))
		{
			//force reconnect
		}

		Delay1MS(10);	/* wait for TI PD setup port setting */
	}
}

/**
 * @brief Checks the BC1.2 (Battery Charging Specification Revision 1.2) status for the specified port.
 *
 * This function performs necessary checks or operations related to BC1.2 compliance
 * on the given port. The implementation details may include detection of charging
 * capabilities, current limits, or other BC1.2 related features.
 *
 * @param Port The port number (UINT8) to check for BC1.2 status.
 *
 * @note Review and verification may be required (see comment "NEED TO CHECK 0528").
 */
void TiCheck_PD_BC12(UINT8 Port)		// NEED TO CHECK 0528
{
	UINT8 ada = 0;
	UINT8 pdredetect = 0;

	if (IS_MASK_CLEAR(asPDDataS[Port].Status0, PdRunInNormal+PdRunInit))
	{
		return;
	}

	// Debounce time for waiting status changed stable.
	if (asPDDataS[Port].Debounce)
	{
		asPDDataS[Port].Debounce--;
		return;
	}

	if (((asPDDataS[Port].Status1)&(PdPortConnect+PdCurPowrRole)) == PdPortConnect)
	{
		if ((asPDDataS[Port].ContractVolt != 0) && (asPDDataS[Port].ContractCurrent != 0))
		{
			ada = 1;
		}
		// When PD is SINK status, it's means plug in device belong to 5V AC
		else if ((asPDDataS[Port].Status2&0x0C) == 0x08)
		{
			//3A
			ada = 1;
			asPDDataS[Port].BC12Current = 300;
		}
		else if ((asPDDataS[Port].Status2&0x0C) == 0x04)
		{
			//1.5A
			ada = 1;
			asPDDataS[Port].BC12Current = 150;
		}
		else
		{
			// CG
			if ((asPDDataS[Port].Status2&0xF0) == 0x30)
			{
				//SDP
				ada = 1;
				asPDDataS[Port].BC12Current = 90;	//
				//ECWTemp2 = 50;	// 500ma
			}
			else if ((asPDDataS[Port].Status2&0xF0) == 0x40)
			{
				//CDP
				ada = 1;
				asPDDataS[Port].BC12Current = 300;
			}
			else if ((asPDDataS[Port].Status2&0xF0) == 0x50)
			{
				//DCP
				ada = 1;
				asPDDataS[Port].BC12Current = 150;
			}
		}

		if (ada == 1)
		{
			// make sure power source is PD or BC 1.2
			SET_MASK(asPDDataS[Port].PwrStat, PD_Ada);
			SET_MASK(asPDDataS[Port].PwrStat, PD_Enable);
		}

#if (SUPPORT_PD_BC12)
		asPDDataS[Port].BC12_Status.field.SetAction = BC12_Disable;
#endif
	}

#if (SUPPORT_PD_BC12)
	else if (IS_MASK_CLEAR((asPDDataS[Port].Status1), PdPortConnect) && SystemNotS0)
	{
		asPDDataS[Port].BC12_Status.field.SetAction = BC12_Disable;
	}
	else
	{
		if (asPDDataS[Port].BC12_Status.field.SetPortRole == PD_PORT_DRP)
		{
			if (SystemIsS0) // if OS in S0
			{
				asPDDataS[Port].BC12_Status.field.SetAction = BC12_CDP;
			}
			else if (SystemIsS3)             // if OS enter S3
			{
				asPDDataS[Port].BC12_Status.field.SetAction = BC12_DCP;
			}
			else if (SystemIsS4 || SystemIsS5 || SystemIsDS5)
			{
				// OS enter S4/S5
				asPDDataS[Port].BC12_Status.field.SetAction = BC12_DCP;
			}

			// When status changed need re-write TPS65988_REG_PORT_CONFIG again
			if ((asPDDataS[Port].BC12_Status.field.SetAction != asPDDataS[Port].BC12_Status.field.SetBackup))
			{
				// Set re-detect
				pdredetect = 1;

				// When other status to DCP, device re-detect again, the TPS65988_REG_PORT_CTRL should not changed at this time.
				if (asPDDataS[Port].BC12_Status.field.SetAction == BC12_DCP)
				{
					asPDDataS[Port].Debounce = 6;    //3 sec debounce.
				}
			}
		}
		else
		{
			asPDDataS[Port].BC12_Status.field.SetAction = BC12_Disable;
		}
	}

	if ((asPDDataS[Port].BC12_Status.field.SetAction != asPDDataS[Port].BC12_Status.field.SetBackup)
			|| (asPDDataS[Port].BC12_Status.field.SetPortRole != asPDDataS[Port].BC12_Status.field.SetPortRoleBackup)
			|| pdredetect
	   )
	{
		Set_PD_BC12(Port, pdredetect);
	}

#else

	if (asPDDataS[Port].BC12_Status.field.SetPortRole != asPDDataS[Port].BC12_Status.field.SetPortRoleBackup)
	{
		Set_PD_BC12(Port, pdredetect);
	}

#endif //Support_PD_BC12
}

/**
 * @brief Sets the Power Delivery (PD) BC1.2 configuration for a specified port.
 *
 * This function configures the PD BC1.2 (Battery Charging Specification Revision 1.2)
 * settings for the given port using the provided configuration value.
 *
 * @param Port The port number to configure.
 * @param wrPdConfig The PD BC1.2 configuration value to write.
 */
void Set_PD_BC12(UINT8 Port, UINT8 wrPdConfig)		// [CHECKED]
{
	UINT8 bSuccess = 0;

	if ((IS_MASK_CLEAR(u8BAT1_STATUS, bat_in)
			|| IS_MASK_SET(u8BAT1_STATUS, bat_destroy)
			|| IS_MASK_CLEAR(u8BAT1_MISC3, bat1_valid)
			|| (u16BAT1_RmCap < 20))		/* avoid battery discharging to empty */
			&& IS_MASK_CLEAR(u8Barrel_Status3, Adp_PortEnable)
	   )
	{
		return;
	}

	if ((SystemIsS0 && (asPDDataS[Port].BC12_Status.field.SetPortRoleBackup != PD_PORT_DRP))
			&& IS_MASK_CLEAR(asPDDataS[Port].Status3, Pd_PortEnable))
	{
		/*
		 * For USB charging feataure disable form sink in Sx to S0
		 * The PD need change to DRP mode for device
		 */
	}
	else if (((asPDDataS[Port].Status1)&(PdPortConnect+PdCurPowrRole)) == PdPortConnect)
	{
		/*
		 * The Microsoft WHQL test for Power Role Swap to Source
		 */
		return;
	}

#if (SUPPORT_PD_BC12)

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 0))
	{
		switch (asPDDataS[Port].BC12_Status.field.SetAction)
		{
		case BC12_Disable:
			PD_I2C_Read_Buffer[3] &=  0x23;
			/* 31 ~ 30  11b :  BC1.2 and proprietary detection enabled */
			/* 28 ~ 26  000b:  Charger advertise disabled              */
			PD_I2C_Read_Buffer[3] |=  0xC0;
			break;

		case BC12_DCP:
			PD_I2C_Read_Buffer[3] &=  0x23;
			/* 31 ~ 30  11b :  BC1.2 and proprietary detection enabled */
			/* 28 ~ 26  010b:  BC 1.2 DCP advertisement only           */
			PD_I2C_Read_Buffer[3] |=  0xC8;
			break;

		case BC12_CDP:
			PD_I2C_Read_Buffer[3] &=  0x23;
			/* 31 ~ 30  11b :  BC1.2 and proprietary detection enabled */
			/* 28 ~ 26  001b:  BC 1.2 CDP advertisement only           */
			PD_I2C_Read_Buffer[3] |=  0xC4;
			break;
		}

		if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[Port].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 4, 0))
		{
			bSuccess++;
		}
	}

	/* To avoid write TPS65988_REG_PORT_CONFIG, if TPS65988_REG_PORT_CTRL not complete */
	if (!bSuccess)
	{
		return;
	}

#else
	bSuccess++;
#endif

	if ((asPDDataS[Port].BC12_Status.field.SetPortRoleBackup != asPDDataS[Port].BC12_Status.field.SetPortRole)
			|| wrPdConfig)
	{
		if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port].address, TPS65988_REG_PORT_CONFIG, PD_I2C_Read_Buffer, 0))
		{
			switch (asPDDataS[Port].BC12_Status.field.SetPortRole)
			{
			case PD_PORT_SINK:
				PD_I2C_Read_Buffer[0] &=  0xFC;
				PD_I2C_Read_Buffer[0] |=  0x00;		/* 1:0  00b : SINK state machine selected. */
				break;

			case PD_PORT_DRP:
				PD_I2C_Read_Buffer[0] &=  0xFC;
				PD_I2C_Read_Buffer[0] |=  0x02;		/* 1:0  10b : DRP state machine selected. */
				break;
			}

			PD_I2C_Read_Buffer[1] = PD_I2C_Read_Buffer[0] ;
			PD_I2C_Read_Buffer[0] = 1;

			/* Write TPS65988_REG_PORT_CONFIG for re-detect PD port */
			if (bRWSMBus(SmPD_Ch, SMbusWW, asTiPDConfigS[Port].address, TPS65988_REG_PORT_CONFIG, PD_I2C_Read_Buffer, 0))
			{
				bSuccess++;
			}
		}
	}
	else
	{
		bSuccess++;
	}

	if (bSuccess >= 2)
	{
		asPDDataS[Port].BC12_Status.field.SetBackup = asPDDataS[Port].BC12_Status.field.SetAction;
		asPDDataS[Port].BC12_Status.field.SetPortRoleBackup = asPDDataS[Port].BC12_Status.field.SetPortRole;
	}
}

/**
 * @brief Checks the status or configuration of a Smart Adapter on the specified port.
 *
 * This function performs necessary checks or validations related to a Smart Adapter
 * connected to the given port. The specific checks performed should be detailed in the
 * implementation. This function may be used to ensure compatibility, safety, or
 * correct operation of the Smart Adapter.
 *
 * @param Port The port number (of type UINT8) to check for a Smart Adapter.
 */
static void PD_Check_Smart_Ada(UINT8 Port)		// NEED TO CHECK
{
#ifndef HYBRID_CHARGER_VOLT_LIMIT
	UINT16	System_Port_Enable_Watt = 0;
#endif

	if (IS_MASK_SET(asPDDataS[Port].PwrStat, PD_Ada))
	{
		SET_MASK(asPDDataS[Port].PwrStat, PD_Enable);
		SET_MASK(asPDDataS[Port].Status3, Pd_PowerEnable);

		//-----------------------------
		// calculate PD1 adapter watt!!
		//-----------------------------
		//if (*PD_ContractVolt && *PD_ContractCurrent)
		if (asPDDataS[Port].ContractVolt && asPDDataS[Port].ContractCurrent)
		{
			ECWTemp1 = asPDDataS[Port].ContractVolt;
			ECWTemp2 = asPDDataS[Port].ContractCurrent;
		}
		else
		{
			/* Not Contract */
			ECWTemp1 = 100;			/* default set 5V */
			ECWTemp2 = asPDDataS[Port].BC12Current;
		}

		u32PDAdp_Volt = ECWTemp1;
		u32PDAdp_Curr = ECWTemp2;
		//u32Adp_Watt = (ECWTemp1 * ECWTemp2 )/1000; //the unit is 0.5W
		u32Adp_Watt = (u32PDAdp_Volt * u32PDAdp_Curr)/1000;		/* the unit is 0.5W */

		//----------------------------
		// check PD1 adapter message!!
		//----------------------------
		// NEED TO CHECK 0528 +
#ifdef AMD_MODERN_STANDBY_S3
    if ((SystemIsS0 || SystemIsS3) && (asPDDataS[Port].SVID != SuperMUTT_SVID))
#else
    if ((SystemIsS0) && (asPDDataS[Port].SVID != SuperMUTT_SVID))
#endif
		{
			switch (u8SUITABLE_ADAPTER_ID)
			{
			case System_100W:
#ifdef PRJ_DEFINE_WATT_100W
				if (u32Adp_Watt >= (Prj_NotChargeWatt_100W*2))
#else
#ifdef HYBRID_CHARGER_VOLT_LIMIT
				if ((u32PDAdp_Volt >= 300) && (u32Adp_Watt >= (65*2)))
#else
				if (u32Adp_Watt >= (65*2))
#endif
#endif //PRJ_DEFINE_WATT_100W
				{
					if (IS_MASK_CLEAR(asPDDataS[Port].PwrStat,PD_Hp))
					{
						(asPDDataS[Port].SVIDMsgID)=0x9;  // ID for WMI
					}
				}
				else
				{
					if (u32Adp_Watt < (6*2))
					{
						if (u32Adp_Watt!=0)
						{
							(asPDDataS[Port].SVIDMsgID)=0x7;    // ID for WMI
						}
					}
					else
					{
						(asPDDataS[Port].SVIDMsgID)=0x1;  // ID for WMI
					}

					CLEAR_MASK(asPDDataS[Port].PwrStat,PD_Enable);
				}

				break;

			case System_65W:
#ifdef HYBRID_CHARGER_VOLT_LIMIT
				if ((u32PDAdp_Volt >= 300) && (u32Adp_Watt >= (45*2)))
#else
				if (u32Adp_Watt >= (45*2))
#endif
				{
					if (IS_MASK_CLEAR(asPDDataS[Port].PwrStat,PD_Hp))
					{
						(asPDDataS[Port].SVIDMsgID)=0x9;  // ID for WMI
					}
				}
				else
				{
					if (u32Adp_Watt < (6*2))
					{
						if (u32Adp_Watt!=0)
						{
							(asPDDataS[Port].SVIDMsgID)=0x7;    // ID for WMI
						}
					}
					else
					{
						(asPDDataS[Port].SVIDMsgID)=0x1;  // ID for WMI
					}

					CLEAR_MASK(asPDDataS[Port].PwrStat,PD_Enable);
				}

				break;

			case System_45W:
#ifdef HYBRID_CHARGER_VOLT_LIMIT
				if ((u32PDAdp_Volt >= 300) && (u32Adp_Watt >= (30*2)))
#else
				if (u32Adp_Watt >= (30*2))
#endif
				{
					if (IS_MASK_CLEAR(asPDDataS[Port].PwrStat,PD_Hp))
					{
						(asPDDataS[Port].SVIDMsgID)=0x9;  // ID for WMI
					}
				}
				else
				{
					if (u32Adp_Watt < (6*2))
					{
						if (u32Adp_Watt!=0)
						{
							(asPDDataS[Port].SVIDMsgID)=0x7;    // ID for WMI
						}
					}
					else
					{
						(asPDDataS[Port].SVIDMsgID)=0x1;  // ID for WMI
					}

					CLEAR_MASK(asPDDataS[Port].PwrStat,PD_Enable);
				}

				break;

			case System_150W:
				if (u32Adp_Watt >= (65*2))
				{
					(asPDDataS[Port].SVIDMsgID) = 0x1;			/* ID for WMI */
					//CLEAR_MASK(asPDDataS[Port].PwrStat,PdPortNeedDisable);
				}
				else
				{
					if (u32Adp_Watt < (65*2))
					{
						if (u32Adp_Watt != 0)
						{
							(asPDDataS[Port].SVIDMsgID) = 0x7;	/* ID for WMI */
#if 0	// Check LED behavior

							if (((u32PDAdp_Volt*5)/100) < 20)
							{
								SET_MASK(u8POWER_FLAG1, pdadp_lower20V);
							}
							else
							{
								CLEAR_MASK(u8POWER_FLAG1, pdadp_lower20V);
							}

#endif
						}
					}
					else
					{
						(asPDDataS[Port].SVIDMsgID) = 0x1;		/* ID for WMI */
					}

					CLEAR_MASK(asPDDataS[Port].PwrStat, PD_Enable);
					CLEAR_MASK(asPDDataS[Port].Status3, Pd_PowerEnable);
					//SET_MASK(asPDDataS[Port].PwrStat,PdPortNeedDisable);
				}

				break;

			case System_200W:
				if (u32Adp_Watt >= (65*2))
				{
					(asPDDataS[Port].SVIDMsgID) = 0x1;			/* ID for WMI */
					//CLEAR_MASK(asPDDataS[Port].PwrStat,PdPortNeedDisable);
				}
				else
				{
					if (u32Adp_Watt < (65*2))
					{
						if (u32Adp_Watt != 0)
						{
							(asPDDataS[Port].SVIDMsgID) = 0x7;	/* ID for WMI */
#if 0	// Check LED behavior

							if (((u32PDAdp_Volt*5)/100) < 20)
							{
								SET_MASK(u8POWER_FLAG1, pdadp_lower20V);
							}
							else
							{
								CLEAR_MASK(u8POWER_FLAG1, pdadp_lower20V);
							}

#endif
						}
					}
					else
					{
						(asPDDataS[Port].SVIDMsgID) = 0x1;		/* ID for WMI */
					}

					CLEAR_MASK(asPDDataS[Port].PwrStat, PD_Enable);
					CLEAR_MASK(asPDDataS[Port].Status3, Pd_PowerEnable);
					//SET_MASK(asPDDataS[Port].PwrStat,PdPortNeedDisable);
				}

				break;

			case System_230W:
				if (u32Adp_Watt >= K_TYPEC_ADAPTER_MIN)
				{
					(asPDDataS[Port].SVIDMsgID) = 0x1;			/* ID for WMI */
					//CLEAR_MASK(asPDDataS[Port].PwrStat,PdPortNeedDisable);
				}
				else
				{
					if (u32Adp_Watt < K_TYPEC_ADAPTER_MIN)
					{
						if (u32Adp_Watt != 0)
						{
							(asPDDataS[Port].SVIDMsgID) = 0x7;	/* ID for WMI */
#if 0	// Check LED behavior

							if (((u32PDAdp_Volt*5)/100) < 20)
							{
								SET_MASK(u8POWER_FLAG1, pdadp_lower20V);
							}
							else
							{
								CLEAR_MASK(u8POWER_FLAG1, pdadp_lower20V);
							}

#endif
						}
					}
					else
					{
						(asPDDataS[Port].SVIDMsgID) = 0x1;		/* ID for WMI */
					}

					CLEAR_MASK(asPDDataS[Port].PwrStat, PD_Enable);
					CLEAR_MASK(asPDDataS[Port].Status3, Pd_PowerEnable);
					//SET_MASK(asPDDataS[Port].PwrStat,PdPortNeedDisable);
				}

				break;

			case System_280W:
				if (u32Adp_Watt >= (90*2))
				{
					(asPDDataS[Port].SVIDMsgID) = 0x1;			/* ID for WMI */
					//CLEAR_MASK(asPDDataS[Port].PwrStat,PdPortNeedDisable);
				}
				else
				{
					if (u32Adp_Watt < (90*2))
					{
						if (u32Adp_Watt != 0)
						{
							(asPDDataS[Port].SVIDMsgID) = 0x7;	/* ID for WMI */
#if 0	// Check LED behavior

							if (((u32PDAdp_Volt*5)/100) < 20)
							{
								SET_MASK(u8POWER_FLAG1, pdadp_lower20V);
							}
							else
							{
								CLEAR_MASK(u8POWER_FLAG1, pdadp_lower20V);
							}

#endif
						}
					}
					else
					{
						(asPDDataS[Port].SVIDMsgID) = 0x1;		/* ID for WMI */
					}

					CLEAR_MASK(asPDDataS[Port].PwrStat, PD_Enable);
					CLEAR_MASK(asPDDataS[Port].Status3, Pd_PowerEnable);
					//SET_MASK(asPDDataS[Port].PwrStat,PdPortNeedDisable);
				}

				break;

			default:
				break;
			}
		}
#ifdef AMD_MODERN_STANDBY_S3
    else if (SystemIsS4 || SystemIsS5 || SystemIsDS5)
#else
    else if (SystemIsS3 || SystemIsS4 || SystemIsS5 || SystemIsDS5)    // Chris.Cheng, 15 months ago
#endif
		{
			//			if (u32Adp_Watt && (ECWTemp1 >= 100))
#ifdef HYBRID_CHARGER_VOLT_LIMIT
			if ((u32PDAdp_Volt >= 300) && (u32Adp_Watt != 0))
#else
			switch (u8SUITABLE_ADAPTER_ID)
			{
			case System_45W:
				System_Port_Enable_Watt = (30*2);
				break;

			case System_65W:
				System_Port_Enable_Watt = (45*2);
				break;

			case System_100W:
#ifdef PRJ_DEFINE_WATT_100W
				System_Port_Enable_Watt = (Prj_System_Port_Enable_Watt_S5*2);
#else
				System_Port_Enable_Watt = (45*2);
#endif	// PRJ_DEFINE_WATT_100W	
				break;

			default:
				System_Port_Enable_Watt = (15*2);
				break;
			}

			if (u32Adp_Watt >= (System_Port_Enable_Watt))
#endif
			{
				/* The power source > 15W */
			}
			else
			{
				CLEAR_MASK(asPDDataS[Port].Status3, Pd_PowerEnable);
				CLEAR_MASK(asPDDataS[Port].PwrStat, PD_Enable);
			}
		}

		// NEED TO CHECK 0528 -
	}

	if (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PortEnable)
			&& (IS_MASK_SET(asPDDataS[0].PwrStat, PD_Ada) || IS_MASK_SET(asPDDataS[1].PwrStat, PD_Ada)))
	{
		SET_MASK(u8POWER_FLAG1, pdadp_plugin);
	}
	else
	{
		CLEAR_MASK(u8POWER_FLAG1, pdadp_plugin);
	}
}

/**
 * @brief Checks the power status of the PD (Power Delivery) port.
 *
 * This static function is responsible for verifying the current power state
 * of the PD port and taking appropriate actions based on the status.
 * It is intended for internal use within this source file.
 *
 * @note This function does not take any parameters and does not return a value.
 */
static void Oem_Pd_CheckPortPwr(void)
{
	UINT8 u8_pd_port;
	UINT8 PortNum = 0;
	UINT16 PortPowerWatt = 0;
	UINT16 PortPowerVolt = 0;
	UINT16 PortPowerCurrent = 0;
#if (PD_PortAll == 2)
	UINT8 pd_dev;
#if (Spport_Set_PD_UPbit_2)
	UINT8 SetPortNum = 0;
#endif
#endif

	if (u8PD_Init_Timer)
	{
		return;
	}

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		if (IS_MASK_SET(asPDDataS[u8_pd_port].Status0, PdStopService))
		{
			/* port stop or waiting. */
			return;
		}
		else if (IS_MASK_SET(asPDDataS[u8_pd_port].Status0, PdRunInNormal))
		{
			if ((!asPDIntrS[u8_pd_port].IsPDIntTrig()))
			{
				/* When device in, it need wait 0x3F ready for sink/ source status, then start set up parameter */
				if (IS_MASK_SET(asPDDataS[u8_pd_port].Status2, PdPwrConnect)
						|| IS_MASK_CLEAR(asPDDataS[u8_pd_port].Status1, PdPortConnect))
				{
					asPDDataS[u8_pd_port].PwrStat = 0;		/* RESET STATUS.*/

					if (asPDDataS[u8_pd_port].SVID == HP_SVID)
					{
						SET_MASK(asPDDataS[u8_pd_port].PwrStat, PD_Hp);
					}

					TiCheck_PD_BC12(u8_pd_port);
					PD_Check_Smart_Ada(u8_pd_port);
				}
			}
			else
			{
#if (PD_PortAll == 2)

				/* Wait All stable. */
				for (pd_dev = 0; pd_dev < PD_PortAll; pd_dev++)
				{
					if ((IS_MASK_SET(asPDDataS[pd_dev].Status0, PdRunInNormal)) && (pd_dev != u8_pd_port))
					{
						return;
					}
				}

#elif (PD_PortAll == 1)
				return;
#elif (PD_PortAll == 3)
				/* wait add */
#endif
			}
		}
		else
		{
			/* Port abnormal or not init done. */
			asPDDataS[u8_pd_port].PwrStat = 0;		/* RESET STATUS. */
		}
	}

	//------------------------------//
	// check who is power source!!	//
	//------------------------------//
	PortNum = 0xff;
	ECWTemp0 = 0;
	ECWTemp1 = 0;
	ECWTemp2 = 0;

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		if (IS_MASK_SETS(asPDDataS[u8_pd_port].PwrStat, PD_Ada+PD_Enable))
		{
			if (asPDDataS[u8_pd_port].ContractWatt)
			{
				/* contract */
				ECWTemp0 = asPDDataS[u8_pd_port].ContractCurrent;
				ECWTemp1 = asPDDataS[u8_pd_port].ContractWatt;
				ECWTemp2 = asPDDataS[u8_pd_port].ContractVolt;
			}
			else
			{
				/* BC12 */
				ECWTemp0 = (asPDDataS[u8_pd_port].BC12Current);
				//ECWTemp1 = ((100*(asPDDataS[i].BC12Current))/1000);  //the unit is 0.5W
				ECWTemp1 = ((asPDDataS[u8_pd_port].BC12Current)/10);  //the unit is 0.5W
				ECWTemp2 = 100;
			}

			if ((ECWTemp1 > PortPowerWatt) || ((ECWTemp1 == PortPowerWatt) && (ECWTemp2 > PortPowerVolt)))
			{
				PortNum = u8_pd_port;
				PortPowerWatt = ECWTemp1;
				PortPowerVolt = ECWTemp2;
				PortPowerCurrent = ECWTemp0;
			}
		}
	}

#if (Spport_Set_PD_UPbit_2)
#if (PD_PortAll == 2)

	if (IS_MASK_SET(asPDDataS[0].Status0, PdRunInNormal)		/* wait initial finish */
			&& IS_MASK_SET(asPDDataS[1].Status0, PdRunInNormal)	/* wait initial finish */
	   )
	{
		if (PortPowerWatt >= 0x81 && ((SystemIsS5 && IS_MASK_SET(u8SYS_MODEL, usb_charge_en)) || SystemIsS0))  // 64.9W (15V4.33A)
		{
			if (PortNum == 0)
			{
				SetPortNum = 0;
			}
			else
			{
				SetPortNum = 1;
			}

			//[0] 0-7			// [4] 32~39
			//[1] 8-15			// [5] 40~47
			//[2] 16-23
			//[3] 24-31

			/* plug in Port-0 */
			if ((SetPortNum == 0)
					&& IS_MASK_SETS(asPDDataS[0].PwrStat, PD_Ada+PD_Enable)
					&& IS_MASK_CLEAR(u8TIUnConsPWRStatus, SETP0)
			   )
			{
				CLEAR_MASK(u8TIUnConsPWRStatus, SETP1);

				/* Step-l Set Plug port of UP bit is 0. */
				/* TI PD Reg 0x29 READ */
				if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[SetPortNum].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 0))
				{
					/* Clear register 0x29(Port Control) of bit-19. */
					CLEAR_MASK(PD_I2C_Read_Buffer[2], BIT3);

					/* TI PD Reg 0x29 WRITE */
					if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[SetPortNum].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 4, 0))
					{
						;
					}
				}

				/* Step-2 Check device of UP bit. */
				/* TI PD Reg 0x30 READ */
				if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[SetPortNum].address, TPS65988_REG_RX_SOURCE_CAP, PD_I2C_Read_Buffer, 0))
				{
					/* check the 1st PDO in source capability register 0x30. Bit35=1 is the UP bit. */
					if (IS_MASK_SET(PD_I2C_Read_Buffer[4], BIT3))
					{
						/* Step-3 EC set UP bit for another port (register 29, bit 19) */
						/* TI PD Reg 0x29 READ */
						if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[(SetPortNum + 1)].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 0))
						{
							/* Set register 0x29(Port Control) of bit-19. */
							SET_MASK(PD_I2C_Read_Buffer[2], BIT3);

							/* TI PD Reg 0x29 WRITE */
							if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[(SetPortNum + 1)].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 4, 0))
							{
								TIPD_RamDebug(0x43);
								PD_I2C_Read_Buffer[0] = 'A';	//ALRT	// 0x41
								PD_I2C_Read_Buffer[1] = 'L';			// 0x4C
								PD_I2C_Read_Buffer[2] = 'R';			// 0x52
								PD_I2C_Read_Buffer[3] = 'T';			// 0x54

								if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[(SetPortNum + 1)].address, TPS65988_REG_CMD1, PD_I2C_Read_Buffer, 4, 0))
								{
									TIPD_RamDebug(0x44);
									SET_MASK(u8TIUnConsPWRStatus, SETP0);
								}
							}
						}
					}
				}
			}

			/* plug in Port-1 */
			if ((SetPortNum == 1)
					&& IS_MASK_SETS(asPDDataS[1].PwrStat, PD_Ada+PD_Enable)
					&& IS_MASK_CLEAR(u8TIUnConsPWRStatus, SETP1)
			   )
			{
				CLEAR_MASK(u8TIUnConsPWRStatus, SETP0);

				/* Step-l Set Plug port of UP bit is 0. */
				/* TI PD Reg 0x29 READ */
				if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[SetPortNum].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 0))
				{
					/* Clear register 0x29(Port Control) of bit-19. */
					CLEAR_MASK(PD_I2C_Read_Buffer[2], BIT3);

					/* TI PD Reg 0x29 WRITE */
					if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[SetPortNum].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 4, 0))
					{
						;
					}
				}

				/* Step-2 Check device of UP bit.*/
				/* TI PD Reg 0x30 READ */
				if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[SetPortNum].address, TPS65988_REG_RX_SOURCE_CAP, PD_I2C_Read_Buffer, 0))
				{
					/* check the 1st PDO in source capability register 0x30. Bit35=1 is the UP bit. */
					if (IS_MASK_SET(PD_I2C_Read_Buffer[4], BIT3))
					{
						/* Step-3 EC set UP bit for another port (register 29, bit 19)*/
						/* TI PD Reg 0x29 READ */
						if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[(SetPortNum-1)].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 0))
						{
							/* Set register 0x29(Port Control) of bit-19. */
							SET_MASK(PD_I2C_Read_Buffer[2], BIT3);

							/* TI PD Reg 0x29 WRITE */
							if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[(SetPortNum-1)].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 4, 0))
							{
								TIPD_RamDebug(0x45);
								PD_I2C_Read_Buffer[0] = 'A';	//ALRT	// 0x41
								PD_I2C_Read_Buffer[1] = 'L';			// 0x4C
								PD_I2C_Read_Buffer[2] = 'R';			// 0x52
								PD_I2C_Read_Buffer[3] = 'T';			// 0x54

								if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[(SetPortNum-1)].address, TPS65988_REG_CMD1, PD_I2C_Read_Buffer, 4, 0))
								{
									TIPD_RamDebug(0x46);
									SET_MASK(u8TIUnConsPWRStatus, SETP1);
								}
							}
						}
					}
				}
			}
		}
		else if (!PortPowerWatt || (SystemIsS5 && IS_MASK_CLEAR(u8SYS_MODEL, usb_charge_en)))
		{
			if ((IS_MASK_CLEAR(asPDDataS[0].PwrStat, PD_Ada+PD_Enable)
					&& IS_MASK_CLEAR(asPDDataS[1].PwrStat, PD_Ada+PD_Enable))
					|| (SystemIsS5 && IS_MASK_CLEAR(u8SYS_MODEL, usb_charge_en))
			   )
			{
				if (IS_MASK_SET(u8TIUnConsPWRStatus, SETP0) || IS_MASK_SET(u8TIUnConsPWRStatus, SETP1))
				{
					TIPD_RamDebug(0x4B);

					/* EC clear UP bit for another port (register 29, bit 19)
					 * When UP 1>0, please also send 4CC command SSrC to this port */
					/* TI PD Reg 0x29 READ */
					if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[0].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 0))
					{
						CLEAR_MASK(PD_I2C_Read_Buffer[2], BIT3);

						/* TI PD Reg 0x29 WRITE */
						if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[0].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 4, 0))
						{
							TIPD_RamDebug(0x4C);
							PD_I2C_Read_Buffer[0] = 'S';	//SSrC
							PD_I2C_Read_Buffer[1] = 'S';
							PD_I2C_Read_Buffer[2] = 'r';
							PD_I2C_Read_Buffer[3] = 'C';

							if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[0].address, TPS65988_REG_CMD1, PD_I2C_Read_Buffer, 4, 0))
							{
								TIPD_RamDebug(0x4D);
								CLEAR_MASK(u8TIUnConsPWRStatus, SETP0);
							}
						}
					}

					/* TI PD Reg 0x29 READ */
					if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[1].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 0))
					{
						CLEAR_MASK(PD_I2C_Read_Buffer[2], BIT3);

						/* TI PD Reg 0x29 WRITE */
						if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[1].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 4, 0))
						{
							TIPD_RamDebug(0x4E);
							PD_I2C_Read_Buffer[0] = 'S';	//SSrC
							PD_I2C_Read_Buffer[1] = 'S';
							PD_I2C_Read_Buffer[2] = 'r';
							PD_I2C_Read_Buffer[3] = 'C';

							if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[1].address, TPS65988_REG_CMD1, PD_I2C_Read_Buffer, 4, 0))
							{
								TIPD_RamDebug(0x4F);
								CLEAR_MASK(u8TIUnConsPWRStatus, SETP1);
							}
						}
					}
				}
			}
		}
	}

#endif // #if (PD_PortAll == 2)
#endif // #if Spport_Set_PD_UPbit

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		if (IS_MASK_SETS(asPDDataS[u8_pd_port].PwrStat, PD_Enable) && (u8_pd_port == PortNum))
		{
			SET_MASK(asPDDataS[u8_pd_port].Status3, Pd_PowerSource);
		}
		else
		{
			CLEAR_MASK(asPDDataS[u8_pd_port].PwrStat, PD_Enable);
			CLEAR_MASK(asPDDataS[u8_pd_port].Status3, Pd_PowerSource);
			CLEAR_MASK(asPDDataS[u8_pd_port].Status3, Pd_PowerEnable);
		}
	}

	if ((PortPowerVolt != u16PD_SysVoltage) || (PortPowerCurrent != u16PD_SysCurrent))
	{
		u16PD_SysVoltage = PortPowerVolt;
		u16PD_SysCurrent = PortPowerCurrent;
		u32PDAdp_Volt = PortPowerVolt;
		u32PDAdp_Curr = PortPowerCurrent;
		u16PD_SysWatt = ((u32PDAdp_Volt * u32PDAdp_Curr)/1000);		/* the unit is 0.5W */
		/* Reset Adapter parms. */
		CLEAR_MASK(u8BAT1_MISC, bat1_force_dischg);				/* clear force discharge flag */
		SET_MASK(u8POWER_FLAG2, smart_adp_error);
	}

	//------------------//
	// Show PD message! //
	//------------------//
	if (u8PDAdp_MsgID_Cnt)
	{
		u8PDAdp_MsgID_Cnt--;
	}

#if (!HP_PD_UCSI_MSG_SUPPORT)

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		if (IS_MASK_SET(asPDDataS[u8_pd_port].PwrStat, PD_Ada))
		{
			if (asPDDataS[u8_pd_port].SVID == 0x0000)
			{
				/* try to read again. */
				if (asPDCntS[u8_pd_port].SvidRetry <= 2)
				{
					PD_GetSVID(u8_pd_port);
					asPDCntS[u8_pd_port].SvidRetry++;
					asPDDataS[u8_pd_port].SVIDMsgID = u8PD_MESSAGE_ID;	/* do nothing */
				}
			}
			else
			{
				asPDCntS[u8_pd_port].SvidRetry = 0;
			}

			if (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PowerSource))
			{
				if (asPDDataS[0].ContractWatt > asPDDataS[1].ContractWatt)
				{
					if (u8PD_Msg_ID[0] != (asPDDataS[0].SVIDMsgID)
							&& u8PDAdp_MsgID_Cnt == 0)
					{
						u8PD_MESSAGE_ID = u8PD_Msg_ID[0] = (asPDDataS[0].SVIDMsgID);
						ECQEvent(Q_PD_MESSAGE, SCIMODE_NORMAL);
					}
				}
				else if (asPDDataS[0].ContractWatt < asPDDataS[1].ContractWatt)
				{
					if (u8PD_Msg_ID[1] != (asPDDataS[1].SVIDMsgID)
							&& u8PDAdp_MsgID_Cnt == 0)
					{
						u8PD_MESSAGE_ID = u8PD_Msg_ID[1] = (asPDDataS[1].SVIDMsgID);
						ECQEvent(Q_PD_MESSAGE, SCIMODE_NORMAL);
					}
				}
				else if (asPDDataS[u8_pd_port].SVIDMsgID != 0)
				{
					if (u8PD_Msg_ID[u8_pd_port] != (asPDDataS[u8_pd_port].SVIDMsgID)
							&& u8PDAdp_MsgID_Cnt == 0)
					{
						u8PD_MESSAGE_ID = u8PD_Msg_ID[u8_pd_port] = (asPDDataS[u8_pd_port].SVIDMsgID);
						ECQEvent(Q_PD_MESSAGE, SCIMODE_NORMAL);
					}
				}
				else //if(asPDDataS[0].ContractWatt == asPDDataS[1].ContractWatt)
				{
					// Don't need to show.
				}
			}
		}
		else
		{
			u8PD_Msg_ID[u8_pd_port] = 0;
			asPDDataS[u8_pd_port].SVIDMsgID = 0;
			asPDCntS[u8_pd_port].SvidRetry = 0;
		}
	}

#endif

	if (IS_MASK_CLEAR(asPDDataS[PD_Port1].Status1, PdPortConnect)
#if (PD_PortAll >= 2)
			&& IS_MASK_CLEAR(asPDDataS[PD_Port2].Status1, PdPortConnect)
#endif
	   )
	{
		u8PD_MESSAGE_ID = 0;
	}
}

/**
 * @brief Checks if the current PD (Power Delivery) port usage exceeds predefined limits.
 *
 * This static function is responsible for verifying whether the number of active
 * PD ports or their usage parameters remain within the allowed boundaries.
 * It is typically used to enforce hardware or software constraints on the
 * number of simultaneously active PD ports, preventing overuse or conflicts.
 *
 * Note: As a static function, it is intended for internal use within this source file.
 */
static void Oem_Pd_CheckPortLimit(void)
{
	UINT8 pd_pindex, u8_pd_port;
	UINT8 DevCnt = 0;
	UINT8 PortXFirst = 0;

	if (u8PD_Init_Timer)
	{
		return;
	}

	PortXFirst = 0xff;

	// Search which Port plug in first.
	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3, PdPortFisrt))
		{
			PortXFirst = u8_pd_port;
		}
	}

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		/* default set no limit */
		CLEAR_MASK(asPDDataS[u8_pd_port].PwrStat, PD_Dev);
		CLEAR_MASK(asPDDataS[u8_pd_port].PwrStat, PD_Limit);

		if (IS_MASK_SET(asPDDataS[u8_pd_port].Status1, PdPortConnect))
		{
			if (PortXFirst == 0xff)
			{
				SET_MASK(asPDDataS[u8_pd_port].Status3, PdPortFisrt);
				PortXFirst = u8_pd_port;
			}
		}

		if (IS_MASK_SETS(asPDDataS[u8_pd_port].Status1, PdPortConnect+PdCurPowrRole))
		{
			/* PD is device. */
			SET_MASK(asPDDataS[u8_pd_port].PwrStat, PD_Dev);
			DevCnt ++;
		}
	}

	//Condition 1 : 0 device , 0 ada
	//Condition 2 : 0 device , 2 ada
	//Condition 3 : 1 device , 1 ada
	// PD_Limit clear

	//Condition 4 : 2 device , 0 ada
	if (DevCnt > 1)
	{
		for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
		{
			if (IS_MASK_SET(asPDDataS[u8_pd_port].Status3, PdPortFisrt))
			{
				for (pd_pindex = 0; pd_pindex < PD_PortAll; pd_pindex++)
				{
					if ((pd_pindex != u8_pd_port) && IS_MASK_SET(asPDDataS[pd_pindex].PwrStat, PD_Dev))
					{
						SET_MASK(asPDDataS[pd_pindex].PwrStat, PD_Limit);
					}
				}
			}
		}
	}
}

/**
 * @brief Sets the power delivery (PD) port limit for the specified port.
 *
 * This function configures or restricts the PD capabilities for the given port.
 *
 * @param port The PD port number to set the limit for.
 */
void Oem_Pd_SetPortLimit(UINT8 port)
{
#if (TYPEC_PD_POWER_LIMIT)
	UINT8 Count;
#endif

	if (u8PD_Init_Timer)
	{
		return;
	}

#if (TYPEC_PD_POWER_LIMIT)

	if (IS_MASK_CLEAR(asPDDataS[port].Status0, PdRunInNormal))
	{
		return;
	}

	if (IS_MASK_SET(asPDDataS[port].Status0, PdStopService))
	{
		return;
	}

	if (asPDIntrS[port].IsPDIntTrig())
	{
		return;
	}

	if ((IS_MASK_SET(asPDDataS[port].Status3, PdPortPwrLimit) != IS_MASK_SET(asPDDataS[port].PwrStat, PD_Limit))
			|| (IS_MASK_CLEAR(asPDDataS[port].Status0, PdUSBInit_OK) && IS_MASK_SET(asPDDataS[port].PwrStat, PD_Dev)))
	{
		if (!Chk_4CC_CMD_Empty_noWait(port,TPS65988_REG_CMD1))
		{
			return ;
		}

		/* change
		 * Read Back First is Byte Count */
		PD_I2C_Write_Buffer[0] = TPS65988_REG_PORT_CTRL;

		if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[port].address, 1, PD_I2C_Write_Buffer, 5, PD_I2C_Read_Buffer))
		{
			if (IS_MASK_SET(asPDDataS[port].PwrStat, PD_Limit))
			{
				PD_I2C_Read_Buffer[1] &= 0xFC;
				PD_I2C_Read_Buffer[1] |= 0x01;	/* 1.5A */
			}
			else
			{
				PD_I2C_Read_Buffer[1] &= 0xFC;
				PD_I2C_Read_Buffer[1] |= 0x02;	/* 3A */
			}

			PD_I2C_Write_Buffer[0] = TPS65988_REG_PORT_CTRL;
			PD_I2C_Write_Buffer[1] = 4;
			PD_I2C_Write_Buffer[2] = PD_I2C_Read_Buffer[1];
			PD_I2C_Write_Buffer[3] = PD_I2C_Read_Buffer[2];
			PD_I2C_Write_Buffer[4] = PD_I2C_Read_Buffer[3];
			PD_I2C_Write_Buffer[5] = PD_I2C_Read_Buffer[4];

			if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[port].address, 6, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
			{
				PD_I2C_Write_Buffer[0] = TPS65988_REG_TX_SOURCE_CAP;

				if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[port].address, 1, PD_I2C_Write_Buffer, 65, PD_I2C_Read_Buffer))
				{
					if (IS_MASK_SET(asPDDataS[port].PwrStat, PD_Limit))
					{
						PD_I2C_Read_Buffer[9] = 0x96;		/* 150 (1.5A), unit is 10mA */
						PD_I2C_Read_Buffer[10] &= 0xFE;
					}
					else
					{
						PD_I2C_Read_Buffer[9] = 0x2C;		/* 300 (3A) */
						PD_I2C_Read_Buffer[10] |= 0x01;
					}

					PD_I2C_Write_Buffer[0] = TPS65988_REG_TX_SOURCE_CAP;
					PD_I2C_Write_Buffer[1] = 64;

					for (Count = 0; Count < 64; Count++)
					{
						PD_I2C_Write_Buffer[2 + Count] = PD_I2C_Read_Buffer[1 + Count];
					}

					if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[port].address, 66, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
					{
						Chk_4CC_CMD_Empty(port,TPS65988_REG_CMD1);
						PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
						PD_I2C_Write_Buffer[1] = 4;
						PD_I2C_Write_Buffer[2] = 'S';  //SSrC
						PD_I2C_Write_Buffer[3] = 'S';
						PD_I2C_Write_Buffer[4] = 'r';
						PD_I2C_Write_Buffer[5] = 'C';

						if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[port].address, 6, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
						{
							if (IS_MASK_SET(asPDDataS[port].PwrStat, PD_Limit))
							{
								SET_MASK(asPDDataS[port].Status3, PdPortPwrLimit);
							}
							else
							{
								CLEAR_MASK(asPDDataS[port].Status3, PdPortPwrLimit);
							}
						}
					}
				}
			}
		}

		SET_MASK(asPDDataS[port].Status0, PdUSBInit_OK);
	}

#endif
}

/**
 * @brief Determines if the specified port is currently processing a TI PD (Texas Instruments Power Delivery) event.
 *
 * @param portID The identifier of the port to check.
 * @return UINT8 Returns a non-zero value if the port is processing a TI PD event, otherwise returns 0.
 */
UINT8 is_ti_pd_process(UINT8 portID)
{
	UINT8 u8_pd_port, k;

	if (portID == PD_PortAll)
	{
		for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
		{
			for (k = 0; k < PD_FLOWSIZE; k++)
			{
				if (asPDDataS[u8_pd_port].FlowVar[k])
				{
					return TRUE;
				}
			}
		}
	}
	else if (portID < PD_PortAll)
	{
		for (k = 0; k < PD_FLOWSIZE; k++)
		{
			if (asPDDataS[portID].FlowVar[k])
			{
				return TRUE;
			}
		}
	}

	return FALSE;
}

/**
 * @brief Returns the 4CC (Four-Character Code) return code for a given port and command number.
 *
 * This function retrieves the return code associated with a specific 4CC command
 * for the specified port.
 *
 * @param port The port number to query.
 * @param CmdNum The command number (4CC) to retrieve the return code for.
 * @return BYTE The return code corresponding to the specified port and command.
 */
BYTE PD_4CC_ReturnCode(BYTE port, BYTE CmdNum)
{
	//	BYTE PD_Cmd;
	if (CmdNum == 0)
	{
		Chk_4CC_CMD_Empty(port,TPS65988_REG_CMD1);
		PD_I2C_Write_Buffer[0] = TPS65988_REG_DATA1;
	}
	else
	{
		Chk_4CC_CMD_Empty(port,TPS65988_REG_CMD2);
		PD_I2C_Write_Buffer[0] = TPS65988_REG_DATA2;
	}

	if (I2CCompatibleWrite2Read(SmPD_Ch,asTiPDConfigS[port].address,1,&PD_I2C_Write_Buffer[0],2,&PD_I2C_Read_Buffer[0]))
	{
		return PD_I2C_Read_Buffer[1];
	}

	return 0xFF;
}

/**
 * @brief Waits for a 4CC (Four Character Code) command response on the specified port.
 *
 * This function waits for a response to a 4CC command sent to the device connected
 * to the given port. It returns a status code indicating the result of the wait operation.
 *
 * @param Port The port number to wait for the 4CC command response.
 * @return UINT8 Status code indicating the result of the wait operation.
 */
UINT8 Wait_4CC_CMD_ret(UINT8 Port)	// [CHECKED]
{
	UINT16 u16Count = 0;

	while (1)
	{
		if (asPDIntrS[Port].IsPDIntTrig())
		{
			if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port].address, TPS65988_REG_INTEVT1, PD_I2C_Read_Buffer, 0))
			{
				if (PD_I2C_Read_Buffer[3] & 0xC0)
				{
					if (PD_I2C_Read_Buffer[3] & 0x80)
					{
						PD_I2C_Write_Buffer[0] = TPS65988_REG_DATA2;
					}
					else	/* if(PD_I2C_Read_Buffer[3] & 0x40) */
					{
						PD_I2C_Write_Buffer[0] = TPS65988_REG_DATA1;
					}

					if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[Port].address, 1, PD_I2C_Write_Buffer, 2, PD_I2C_Read_Buffer))
					{
						if (PD_I2C_Read_Buffer[1] == 0x00)
						{
							/*
							0x0 Task completed successfully.
							0x1 Task timed-out or aborted by 'ABRT' Request.
							0x2 Reserved.
							0x3 Task rejected.
							0x4 Task rejected because the Rx Buffer was locked. This is for Tasks that can require
							the PD controller to use the Rx Buffer.
							0x5-0xF Reserved for standard Tasks. May be used by certain Tasks for Task-specific error
							codes. Treated as an error when encountered.
							*/
							return 1;
						}
						else
						{
							return 0;
						}
					}
				}
			}
		}

		Delay1MS(1);
		u16Count++;

		if (u16Count >= 200)
		{
			return 0;
		}
	}

	return 0;
}

/**
 * @brief Checks if the specified 4CC (Four Character Code) command buffer is empty for a given port.
 *
 * This function determines whether the command buffer associated with the specified
 * port and command is empty. It is typically used to verify if a new command can be issued
 * or if the buffer is ready for processing.
 *
 * @param Port The port number to check.
 * @param cmd The 4CC command identifier to check for emptiness.
 * @return UINT8 Returns a non-zero value if the command buffer is empty, zero otherwise.
 */
UINT8 Chk_4CC_CMD_Empty(UINT8 Port, UINT8 cmd)		// NEED TO CHECK 0528
{
	UINT8 bSUCCESS = 0;
	PD_I2C_Write_Buffer[0] = cmd;

	while (1)
	{
		if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[Port].address, 1, PD_I2C_Write_Buffer, 5, PD_I2C_Read_Buffer))
		{
			if ((PD_I2C_Read_Buffer[1] == 0)
					&& (PD_I2C_Read_Buffer[2] == 0)
					&& (PD_I2C_Read_Buffer[3] == 0)
					&& (PD_I2C_Read_Buffer[4] == 0))
			{
				return 1;
			}
		}

		Delay1MS(10);
		bSUCCESS++;

		if (bSUCCESS >= 30)
		{
			return 0;
		}
	}

	return 0;
}

/**
 * @brief Checks if the specified 4CC command queue is empty for a given port without waiting.
 *
 * This function checks whether the command queue associated with the specified
 * port and command (cmd) is empty. It performs the check immediately and does not wait
 * for the queue to become empty.
 *
 * @param Port The port number to check.
 * @param cmd The 4CC command identifier to check for emptiness.
 * @return UINT8 Returns a non-zero value if the command queue is empty, zero otherwise.
 */
UINT8 Chk_4CC_CMD_Empty_noWait(UINT8 Port, UINT8 cmd)
{
	PD_I2C_Write_Buffer[0] = cmd;

	if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[Port].address, 1, PD_I2C_Write_Buffer, 5, PD_I2C_Read_Buffer))
	{
		if ((PD_I2C_Read_Buffer[1] == 0)
				&& (PD_I2C_Read_Buffer[2] == 0)
				&& (PD_I2C_Read_Buffer[3] == 0)
				&& (PD_I2C_Read_Buffer[4] == 0))
		{
			return 1;
		}
	}

	return 0;
}

#if (TYPEC_PD_ROMLESS)
#define PD1_PatchAddr	0x28
#define PD2_PatchAddr	0x38

/**
 * @brief Retrieves the flash status of the Power Delivery (PD) controller for the specified port.
 *
 * This function checks and returns the current flash status of the PD controller
 * associated with the given port number.
 *
 * @param Port_Num The port number for which to get the PD flash status.
 * @return UINT8 The flash status of the PD controller for the specified port.
 */
UINT8 PD_GetPDFlashStatus(UINT8 Port_Num)		// [CHECKED]
{
	if (Port_Num >= PD_PortAll)
	{
		return FALSE;
	}

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_OTP_CONFIG, PD_I2C_Read_Buffer, 0))
	{
		if (PD_I2C_Read_Buffer[0] & 0x08)	/* check PD Reg 0x2D of bit3. I2C EEPROM Present. */
		{
			u8PDMode_status = 0xFF;			/* with PD flash part */
			SET_MASK(u8PD_RomLess_Proc, PD_HasSPI << Port_Num);
			SET_MASK(u8SYS_MISC2, pd_rom_exist << Port_Num);
		}
		else
		{
			u8PDMode_status = 0xEE;			/* without PD flash */
			CLEAR_MASK(u8PD_RomLess_Proc, PD_HasSPI << Port_Num);
			CLEAR_MASK(u8SYS_MISC2, pd_rom_exist << Port_Num);
		}

		return TRUE;
	}

	return FALSE;
}

/**
 * @brief Handles the return of a patch command for the specified port.
 *
 * This function processes the completion or return of a patch command
 * for the given port number. The specific behavior and actions taken
 * within this function may depend on the implementation details and
 * requirements of the patch command protocol.
 *
 * @param Port_Num The port number (UINT8) for which the patch command return is being handled.
 *
 * @note Review required as indicated by the comment "NEED TO CHECK 0524".
 */
void PD_PatchCmdReturn(UINT8 Port_Num)	// NEED TO CHECK 0524
{
	/* get cmd status */
	PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
	std_memset(PD_I2C_Read_Buffer, 0xFF, (0x04+1));
	I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[0].address, 1, PD_I2C_Write_Buffer, (0x04+1), PD_I2C_Read_Buffer);
	/* get data status */
	PD_I2C_Write_Buffer[0] = TPS65988_REG_DATA1;
	std_memset(PD_I2C_Read_Buffer, 0xFF, (0x04+1));
	I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[0].address, 1, PD_I2C_Write_Buffer, 0x04, PD_I2C_Read_Buffer);
}

#define PatchModeIntInit        0xC0
#define PatchModeIntEnCmd       0xC1
#define PatchModeIntDisCmd      0xC2

/**
 * @brief Patches or updates the interrupt settings for a specified port.
 *
 * This function modifies the interrupt configuration for the given port number
 * based on the provided mode. It is typically used to adjust hardware or
 * protocol-specific interrupt behaviors at runtime.
 *
 * @param Port_Num The port number whose interrupt settings are to be patched.
 * @param mode The mode or configuration value to apply to the interrupt settings.
 */
void PD_PatchIntSetting(UINT8 Port_Num, UINT8 mode)
{
	UINT8 u8_pd_port;
	PD_I2C_Write_Buffer[0] = TPS65988_REG_INTMASK1;
	PD_I2C_Write_Buffer[1] = 0x0B;
	std_memset(&PD_I2C_Write_Buffer[2], 0x00, 0x0B);

	if (mode == PatchModeIntInit)
	{
		/* disable all interrupt */
	}
	else if (mode == PatchModeIntEnCmd)
	{
		PD_I2C_Write_Buffer[5] = 0x40;		/* Bit30 CMD1 complete interrupt */
		PD_I2C_Write_Buffer[12] = 0x02;		/* Bit81 Ready for Patch */
	}
	else if (mode == PatchModeIntDisCmd)
	{
		PD_I2C_Write_Buffer[12] = 0x02;		/* Bit81 Ready for Patch */ // NEED TO CHECK 0524
	}

#if (PD_ONE_CHIP_ONE_PORT)
	u8_pd_port = Port_Num;
	I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[u8_pd_port].address, (0x0B+2), PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer);
#else

	for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
	{
		I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[u8_pd_port].address, (0x0B+2), PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer);
	}

#endif

	if (mode == PatchModeIntInit)
	{
		PD_I2C_Write_Buffer[0] = TPS65988_REG_INTCLR1;
		PD_I2C_Write_Buffer[1] = 0x0B;
		std_memset(&PD_I2C_Write_Buffer[2], 0xFF, 0x0B);
#if (PD_ONE_CHIP_ONE_PORT)
		u8_pd_port = Port_Num;
		I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[u8_pd_port].address, (0x0B+2), PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer);
#else

		for (u8_pd_port = 0; u8_pd_port < PD_PortAll; u8_pd_port++)
		{
			I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[u8_pd_port].address, (0x0B+2), PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer);
		}

#endif
	}
}

#define PatchModeReady	BIT0
#define PatchModeCmdOk	BIT1

/**
 * @brief Handles the Patch Interrupt Service for the specified port.
 *
 * This function processes the interrupt service routine related to the PD (Power Delivery)
 * patch for the given port number. It is typically called in response to an interrupt event
 * and performs necessary actions to handle the event.
 *
 * @param Port_Num The port number for which the interrupt service is to be handled.
 * @return Status code indicating the result of the interrupt service handling.
 *         Typically, 0 indicates success, while other values indicate errors.
 */
UINT8 PD_PatchIntService(UINT8 Port_Num)
{
	UINT8 ret = 0x00;
	/* get interrupt */
	PD_I2C_Write_Buffer[0] = TPS65988_REG_INTEVT1;
	std_memset(PD_I2C_Read_Buffer, 0x00, (0x0B+1));
	I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[0].address, 1, PD_I2C_Write_Buffer, (0x0B+1), PD_I2C_Read_Buffer);

	if (PD_I2C_Read_Buffer[0x0B] & 0x02)
	{
		/* ReadyForPatch */
		SET_MASK(ret, PatchModeReady);
	}

	if (PD_I2C_Read_Buffer[0x04] & 0x40)
	{
		/* Cmd ok */
		SET_MASK(ret, PatchModeCmdOk);
	}

	/* Clear interrupt */
	PD_I2C_Write_Buffer[0] = TPS65988_REG_INTCLR1;
	PD_I2C_Write_Buffer[1] = 0x0B;
	std_memcpy(&PD_I2C_Write_Buffer[2], &PD_I2C_Read_Buffer[1], 0x0B);
	I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[0].address, (0x0B+2), PD_I2C_Write_Buffer, 0x00, PD_I2C_Read_Buffer);
	return ret;
}

/**
 * @brief Retrieves the current Power Delivery (PD) mode for the specified port.
 *
 * This function returns the PD mode associated with the given port number.
 *
 * @param Port_Num The port number for which to retrieve the PD mode.
 * @return UINT8 The current PD mode of the specified port.
 */
UINT8 PD_PatchGetMode(UINT8 Port_Num)
{
	UINT8 mode = ti_pd_get_mode_status_unknow;
	mode = PD_GetBootMode(Port_Num);
	PD_GetVersion(Port_Num);
	return mode;
}

#define Fix_PDROM_Address		0x007A8080
#define Fix_PDROM_Size			0x00003100

/**
 * @brief Writes patch data to the specified port.
 *
 * This function handles the process of writing patch data for a given port number.
 *
 * @param Port_Num The port number to which the patch data will be written.
 * @return UINT8 Status code indicating the result of the write operation.
 */
UINT8 PD_PatchWriteData(UINT8 Port_Num)
{
	UINT8 ret = 0;
	UINT8 i;
	UINT8 u8PatchAddr = PD1_PatchAddr;
	UINT32 u32ROM_Addr = 0;
	UINT32 u32ROM_Block = 0;
	UINT32 u32ROM_Size = 0;
	Mirror_SPILink();
	DelayXms(200);
	Do_SPI_Read_ID();
#if (SUPPORT_PD_HEADER)
	u32ROM_Addr = u32PDROM_Addr;
	u32ROM_Size = u32PDROM_Size;
	u32ROM_Block = (u32PDROM_Size >> 8);		/* EC read SPI ROM 1 block = 256 bytes, size/256 = xxx block */
#else
	u32ROM_Addr = Fix_PDROM_Address;
	u32ROM_Size = Fix_PDROM_Size;
	u32ROM_Block = (Fix_PDROM_Size >> 8);		/* EC read SPI ROM 1 block = 256 bytes, size/256 = xxx block */
#endif

	if (Port_Num != 0)
	{
		u8PatchAddr = PD2_PatchAddr;
	}

	for (i = 0 ; i < u32ROM_Block; i++)
	{
		Do_SPI_Read_256Bytes(SPIBuffer, u32ROM_Addr);
		I2CCompatibleWrite2Read(SmPD_Ch, (u8PatchAddr << 1), 256, SPIBuffer, 0, PD_I2C_Read_Buffer);
		u32ROM_Addr += 0x100;
	}

	if (u32ROM_Size & 0x000000FF)		/* Read remain data */
	{
		Do_SPI_Read_256Bytes(SPIBuffer, u32ROM_Addr);
		I2CCompatibleWrite2Read(SmPD_Ch, (u8PatchAddr << 1), (u32ROM_Size & 0x000000FF), SPIBuffer, 0, PD_I2C_Read_Buffer);
	}

	Mirror_SPITriState();
	return ret;
}

/**
 * @brief Loads the PD (Power Delivery) patch code for the specified port.
 *
 * This function is responsible for loading or applying the necessary patch code
 * for Power Delivery operations on the given port.
 *
 * @param port The port number (of type UINT8) for which the PD patch code should be loaded.
 */
void PD_PatchLoadCode(UINT8 port)
{
	UINT8 j = 0;
	UINT8 Port_Num = 0;
	UINT8 mode = ti_pd_get_mode_status_unknow;
#if (EC_EXTWD_SUPPORT)
	DisableExternalWDT();
#endif
#if (PD_ONE_CHIP_ONE_PORT)
	Port_Num = port;
#else
	Port_Num = 0;
#endif
#if (SUPPORT_PD_HEADER)
	Oem_Search_PD_Header(Port_Num);
#endif
	//  need disable pwr btn reset?
	mode = PD_PatchGetMode(Port_Num);

	/* When PD return APP mode, then EC leave patch process. */
	if (mode == ti_pd_get_mode_status_app)
	{
		return;
	}

#if 0	// NEED TO CHECK 0527
	CheckPowerButtonPress();

	if (IS_MASK_CLEAR(ECInitPWRStatus, PWRBtnPressed))
	{
		SET_MASK(ECInitPWRStatus, PSWBtnChkInPatch);
		Enable_WakeFromPwrBtn();
	}

#endif
	PD_GetOTPConfig(Port_Num);
	PD_PatchIntSetting(Port_Num, PatchModeIntInit);
	PD_PatchIntSetting(Port_Num, PatchModeIntEnCmd);
	DelayXms(100);
	PD_PatchCmdReturn(Port_Num);
	CLEAR_MASK(u8PD_RomLess_Proc, PD_PatchFail << Port_Num);
	CLEAR_MASK(u8PD_RomLess_Proc, PD_PatchOk << Port_Num);

	do
	{
		mode = PD_PatchGetMode(Port_Num);
		//Disable all interrupt
		//clear all interrupt
		//PD_PatchIntSetting(PatchModeIntInit);
		TIPD_RamDebug(0xC8);
		TIPD_RamDebug(mode);

		if (mode == ti_pd_get_mode_status_patch)
		{
			/* Set interrupt mask enable cmd */
			PD_PatchIntSetting(Port_Num, PatchModeIntEnCmd);
			PD_I2C_Write_Buffer[0] = TPS65988_REG_DATA1;
			PD_I2C_Write_Buffer[1] = 0x06;
#if (SUPPORT_PD_HEADER)
			PD_I2C_Write_Buffer[2] = (UINT8)(u32PDROM_Size & 0xFF);		/* u32PDROM_Size - byte0 */
			PD_I2C_Write_Buffer[3] = (UINT8)(u32PDROM_Size >> 8);		/* u32PDROM_Size - byte1 */
#else
			PD_I2C_Write_Buffer[2] = (UINT8)(Fix_PDROM_Size & 0xFF);	/* Fix_PDROM_Size - byte0 */
			PD_I2C_Write_Buffer[3] = (UINT8)(Fix_PDROM_Size >> 8);		/* Fix_PDROM_Size - byte1 */
#endif
			PD_I2C_Write_Buffer[4] = 0x00;
			PD_I2C_Write_Buffer[5] = 0x00;

			if (Port_Num == 0)
			{
				PD_I2C_Write_Buffer[6] = PD1_PatchAddr;		/* PD1 patch address */
			}
			else
			{
				PD_I2C_Write_Buffer[6] = PD2_PatchAddr;		/* PD2 patch address */
			}

			PD_I2C_Write_Buffer[7] = 0x32;					/* Time out setting */
			I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[Port_Num].address, (0x06+2), PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer);
			PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
			PD_I2C_Write_Buffer[1] = 0x04;
			/* PBMs */
			PD_I2C_Write_Buffer[2] = 0x50;	/* P */
			PD_I2C_Write_Buffer[3] = 0x42;	/* B */
			PD_I2C_Write_Buffer[4] = 0x4D;	/* M */
			PD_I2C_Write_Buffer[5] = 0x73;	/* s */
			I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[Port_Num].address, (0x04+2), PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer);

			/* wait command ok interrupt. */
			for (j = 0 ; j < 100 ; j++)
			{
				if (asPDIntrS[Port_Num].IsPDIntTrig())
				{
					j = 101;
				}

				DelayXms(10);
			}

			PD_PatchIntService(Port_Num);
			PD_PatchCmdReturn(Port_Num);
			/* Set interrupt mask disable cmd */
			PD_PatchIntSetting(Port_Num, PatchModeIntDisCmd);
			/* write data */
			PD_PatchWriteData(Port_Num);
			/* Set interrupt mask enable cmd */
			PD_PatchIntSetting(Port_Num, PatchModeIntEnCmd);
			PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
			PD_I2C_Write_Buffer[1] = 0x04;
			/* PBMc */
			PD_I2C_Write_Buffer[2] = 0x50;	/* P */
			PD_I2C_Write_Buffer[3] = 0x42;	/* B */
			PD_I2C_Write_Buffer[4] = 0x4D;	/* M */
			PD_I2C_Write_Buffer[5] = 0x63;	/* c */
			I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[Port_Num].address, (0x04+2), PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer);
			DelayXms(50);

			/* wait interrupt */
			for (j = 0 ; j < 200 ; j++)
			{
				if (asPDIntrS[Port_Num].IsPDIntTrig())
				{
					j = 201;
				}

				DelayXms(1);
			}

			PD_PatchIntService(Port_Num);
			PD_PatchCmdReturn(Port_Num);
			//wait ?? interrupt.
			DelayXms(200);		/* For initial time */
			//PD_PatchIntService();
			mode = PD_PatchGetMode(Port_Num);

			if (mode == ti_pd_get_mode_status_app)
			{
				SET_MASK(u8PD_RomLess_Proc, (PD_PatchOk << Port_Num));
				CLEAR_MASK(u8PD_RomLess_Proc, (PD_Patching << Port_Num));
				break;
			}
			else
			{
				//need retry and break?
				//SET_MASK(PDRomLessProc,PD_PatchFail);
				//break;
				if (PDRomLess_WACnt <= 6)
				{
					PDRomLess_WACnt++;
					u8PD_Init_Timer = 2;
					TIPD_RamDebug(0xB4);
					TIPD_RamDebug(0xB4);
					u8PD_Init_DelayTimer = 0;
					SET_MASK(u8PD_RomLess_Proc, (PD_PatchFail << Port_Num));
					CLEAR_MASK(u8PD_RomLess_Proc, (PD_Patching << Port_Num));
				}

				break;
			}
		}
		else
		{
			//if (BRAM[60] != 0x99)
			//{
			//	break;
			//}
			if (PDRomLess_WACnt <= 3)
			{
				PDRomLess_WACnt++;
				u8PD_Init_Timer = 1;
				TIPD_RamDebug(0xB5);
				TIPD_RamDebug(0xB5);
				u8PD_Init_DelayTimer = 0;
			}

			break;
		}

		/*
				PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
				PD_I2C_Write_Buffer[1] = 0x04;
				PD_I2C_Write_Buffer[2] = 'G';	// (0x47)  // GO2P
				PD_I2C_Write_Buffer[3] = 'O';	// (0x4F)
				PD_I2C_Write_Buffer[4] = '2';	// (0x32)
				PD_I2C_Write_Buffer[5] = 'P';	// (0x50)
				I2CCompatibleWrite2Read(SmPD_Ch,asTiPDConfigS[0].address,(0x04+2), PD_I2C_Write_Buffer,0, PD_I2C_Read_Buffer);

				//wait command ok interrupt.
				for (j = 0 ; j < 100 ; j++)
				{
					if (is_pd1_Int())
					{
						j = 101;
					}

					DelayXms(10);
				}

				PD_PatchIntService();
				PD_PatchCmdReturn();
		*/
	}
	while (1);

#if (EC_EXTWD_SUPPORT)
	EnableExternalWDT();
#endif
}
#endif // TYPEC_PD_ROMLESS

/**
 * @brief Sets the PD (Power Delivery) Alternate Mode to High Resolution mode with a 500ms timing.
 *
 * This function configures the system to operate in High Resolution mode for PD Alternate Mode,
 * applying a delay or timing of 500 milliseconds as required by the protocol or hardware specification.
 *
 * 1: Enable HI_RES(High Resolution):
 *    Enable USB Type-C port DP Hi Res (DP 4-lane + USB2.0), CC log DisplayPort configure to Pin Assignment C (0x406)
 *
 * 0: Disable HI_RES(High Resolution): (F10 default of HI_RES is disable)
 *    Disable USB Type-C port DP Hi Res(DP 2-lane + USB3.0), CC log DisplayPort configure to Pin Assignment D (0x806)
 *
 * [TI-TPS65994: Reg:0x51(DP_SID_CONFIG) byte2 (bit19)]
 *
 * @note The exact behavior and side effects depend on the implementation details and hardware context.
 */
void TiSetPDAltModeHighResolutionModeT500ms(void)
{
	UINT8 Port_Num = 0;

	if (IS_MASK_SET(u8SYS_MISC2, high_resolution_mode))
	{
		/* Need to set PD register 0x51 byte2 to 0x14 if enable high resolution */
		if (IS_MASK_SET(u8PDHighResolutionStatus, NeedSetPD_0x51Reg))
		{
			for (Port_Num = 0; Port_Num < PD_PortAll; Port_Num++)
			{
				if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_DP_SID_CONFIG, PD_I2C_Read_Buffer, 0))
				{
					if (PD_I2C_Read_Buffer[2] != 0x14)
					{
						// #if (PLATFORM_ID==INTEL_PLATFORM)						/* AMD GPT platform test Pass */
						PD_I2C_Read_Buffer[2] = 0x14;		/* enable high resolution mode – 4lane */
						PD_I2C_Read_Buffer[4] &= 0xFE;		/* disable multi function preferred */

						if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_DP_SID_CONFIG, PD_I2C_Read_Buffer, 5, 0))
						{
							TIPD_RamDebug(0x45);
							CLEAR_MASK(u8PDHighResolutionStatus,NeedSetPD_0x51Reg);
						}

						// #else
						// 						PD_I2C_Read_Buffer[2] = 0x14;		/* enable high resolution mode – 4lane */
						// 						if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_DP_SID_CONFIG, PD_I2C_Read_Buffer, 4, 0))
						// 						{
						// 							TIPD_RamDebug(0x45);
						// 							Ti_Port_Reconnect(Port_Num);	/* (WA) reconnect device to re-train */
						// 							CLEAR_MASK(u8PDHighResolutionStatus, NeedSetPD_0x51Reg);
						// 						}
						// #endif
					}
					else
					{
						CLEAR_MASK(u8PDHighResolutionStatus, NeedSetPD_0x51Reg);
					}

#if ((PD_MUX_ERROR_HANDLING) && (PLATFORM_ID == INTEL_PLATFORM))
					SET_MASK(u8BIOS_Dbg_Flag, BIOS_HRS_Done);
#endif
				}
			}
		}
	}
	else
	{
		/* Need to set PD register 0x51 byte2 to 0x1C if enable high resolution*/
		if (IS_MASK_SET(u8PDHighResolutionStatus, NeedSetPD_0x51Reg))
		{
			for (Port_Num = 0; Port_Num < PD_PortAll; Port_Num++)
			{
				if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_DP_SID_CONFIG, PD_I2C_Read_Buffer, 0))
				{
					if (PD_I2C_Read_Buffer[2] != 0x1C)
					{
						// #if (PLATFORM_ID==INTEL_PLATFORM)						/* AMD GPT platform test Pass */
						PD_I2C_Read_Buffer[2] = 0x1C;		/* disable high resolution mode – 2Lane+USB3.2 */
						PD_I2C_Read_Buffer[4] |= 0x01;		/* enable multi function preferred */

						if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_DP_SID_CONFIG, PD_I2C_Read_Buffer, 5, 0))
						{
							TIPD_RamDebug(0x46);
							CLEAR_MASK(u8PDHighResolutionStatus, NeedSetPD_0x51Reg);
						}

						// #else
						// 						PD_I2C_Read_Buffer[2] = 0x1C;
						// 						if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[Port_Num].address, TPS65988_REG_DP_SID_CONFIG, PD_I2C_Read_Buffer, 4, 0))
						// 						{
						// 							TIPD_RamDebug(0x46);
						// 							Ti_Port_Reconnect(Port_Num);	/* (WA) reconnect device to re-train */
						// 							CLEAR_MASK(u8PDHighResolutionStatus, NeedSetPD_0x51Reg);
						// 						}
						// #endif
					}
					else
					{
						CLEAR_MASK(u8PDHighResolutionStatus, NeedSetPD_0x51Reg);
					}

#if ((PD_MUX_ERROR_HANDLING) && (PLATFORM_ID == INTEL_PLATFORM))
					SET_MASK(u8BIOS_Dbg_Flag, BIOS_HRS_Done);
#endif
				}
			}
		}
	}
}

/**
 * @brief Sets the system status to Power Delivery (PD) mode for TI platform.
 *
 * This function updates the system status to indicate that the device is operating
 * in Power Delivery (PD) mode. It is specific to the Texas Instruments (TI) platform
 * implementation.
 *
 * @note The exact behavior and side effects depend on the underlying hardware and
 *       system requirements.
 */
void TiSetSystemStatusToPD(void)
{
	UINT8 i;

	if (SystemIsS4 || SystemIsS5)
	{
		for (i = 0; i < PD_PortAll; i++)
		{
			PD_I2C_Write_Buffer[0] = TPS65988_REG_SYS_PWR_STATE;
			PD_I2C_Write_Buffer[1] = 1;
			PD_I2C_Write_Buffer[2] = 3;		/* Set pwr State S5 */
			I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[i].address, 3, PD_I2C_Write_Buffer, 0, PD_I2C_Write_Buffer);
		}
	}
	else if (SystemIsS0)
	{
		for (i = 0; i < PD_PortAll; i++)
		{
			PD_I2C_Write_Buffer[0] = TPS65988_REG_SYS_PWR_STATE;
			PD_I2C_Write_Buffer[1] = 1;
			PD_I2C_Write_Buffer[2] = 0;		/* Set pwr State S0 */
			I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[i].address, 3, PD_I2C_Write_Buffer, 0, PD_I2C_Write_Buffer);
		}
	}
	else if (SystemIsS3)
	{
#ifndef AMD_MODERN_STANDBY_S3

		for (i = 0; i < PD_PortAll; i++)
		{
			PD_I2C_Write_Buffer[0] = TPS65988_REG_SYS_PWR_STATE;
			PD_I2C_Write_Buffer[1] = 1;
			PD_I2C_Write_Buffer[2] = 1;		/* Set pwr State S3 */
			I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[i].address, 3, PD_I2C_Write_Buffer, 0, PD_I2C_Write_Buffer);
		}

#endif
	}

#if 0	// Chris check it

	if (IS_MASK_SET(ECInitPWRStatus, PSWBtnChkInPatch))
	{
		CLEAR_MASK(ECInitPWRStatus, PSWBtnChkInPatch);
		Disable_WakeFromPwrBtn();
	}

#endif
}

#if (SUPPORT_EPR_CHANGE)
/**
 * @brief Sets the EPR (Extended Power Range) validity status for the specified port.
 *
 * This function updates the EPR valid flag for the given port based on the control value provided.
 *
 * @param Port_x The port number to set the EPR validity for.
 * @param bCtrl  Control value indicating whether to enable or disable EPR validity.
 *               (Typically, non-zero to enable, zero to disable.)
 * @return UINT8 Returns a status code indicating success or failure of the operation.
 */
UINT8 Ti_Set_EPR_Valid(UINT8 Port_x, UINT8 bCtrl)
{
	UINT8 ret=0;
#if 0

	if ((IS_MASK_SET(MBAT_STATUS, bat_in))
			&&(IS_MASK_CLEAR(MBAT_STATUS, bat_destroy))
			&&(IS_MASK_SET(u8BAT1_MISC3,bat1_valid))
	   )
#endif
	{
		if (!Chk_4CC_CMD_Empty_noWait(Port_x,TPS65988_REG_CMD1))
		{
			return FALSE;
		}

		if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port_x].address, TPS65988_REG_TX_SINK_CAP, PD_I2C_Read_Buffer, 0))
		{
			if (bCtrl)
			{
				CLEAR_MASK(PD_I2C_Read_Buffer[0], BIT5);			/* Set EPR VALID */
				CLEAR_MASK(PD_I2C_Read_Buffer[0], BIT4);			/* Set EPR VALID */
				SET_MASK(PD_I2C_Read_Buffer[0], BIT3);				/* Set EPR VALID */
				CLEAR_MASK(PD_MISC2, (PD_SPR_Status << Port_x));	/* Clear SPR Flag is EPR.*/
			}
			else
			{
				CLEAR_MASK(PD_I2C_Read_Buffer[0], BIT5);			/* Set EPR INVALID */
				CLEAR_MASK(PD_I2C_Read_Buffer[0], BIT4);			/* Set EPR INVALID */
				CLEAR_MASK(PD_I2C_Read_Buffer[0], BIT3);			/* Set EPR INVALID */
				SET_MASK(PD_MISC2, (PD_SPR_Status << Port_x));		/* Set SPR Flag. */
			}

			if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[Port_x].address, TPS65988_REG_TX_SINK_CAP, PD_I2C_Read_Buffer, 2, 0))
			{
				Chk_4CC_CMD_Empty(Port_x, TPS65988_REG_CMD1);
				PD_I2C_Write_Buffer[0] = TPS65988_REG_CMD1;
				PD_I2C_Write_Buffer[1] = 4;
				PD_I2C_Write_Buffer[2] = 0x41; //A  // ANeg
				PD_I2C_Write_Buffer[3] = 0x4E; //N
				PD_I2C_Write_Buffer[4] = 0x65; //e
				PD_I2C_Write_Buffer[5] = 0x67; //g

				if (I2CCompatibleWrite2Read(SmPD_Ch, asTiPDConfigS[Port_x].address, 6, PD_I2C_Write_Buffer, 0, PD_I2C_Read_Buffer))
				{
					ret = 1;
				}
			}
		}
	}

	return ret;
}

/**
 * @brief Monitors and handles changes to the EPR (Extended Power Range) state for the specified port.
 *
 * This function is called when there is a change in the EPR status on the given port.
 * It performs necessary monitoring and handling procedures to ensure proper EPR operation.
 *
 * @param Port_x The identifier of the port (UINT8) for which the EPR change is being monitored.
 */
void Ti_Monitor_CHANGE_EPR(UINT8 Port_x)
{
	if (IS_MASK_CLEAR(asPDDataS[PD_Port1].Status0, PdRunInNormal+PdRunInit)
			|| IS_MASK_CLEAR(asPDDataS[PD_Port2].Status0, PdRunInNormal+PdRunInit))
	{
		return;
	}

	if (IS_MASK_SETS(PD_MISC2, (PD_Set_Sup_EPR << Port_x)))
	{
		if (SystemIsS0 || SystemIsS5S0)
		{
			if (Ti_Set_EPR_Valid(Port_x, 1))
			{
				CLEAR_MASK(PD_MISC2, (PD_Set_Sup_EPR << Port_x));
			}
		}
		else if (SystemIsS5)
		{
			if (Ti_Set_EPR_Valid(Port_x, 0))
			{
				CLEAR_MASK(PD_MISC2, (PD_Set_Sup_EPR << Port_x));
			}
		}
	}
}
#endif

#if (Spport_Set_PD_UPbit_2)
#if (PD_PortAll == 1)
/**
 * @brief Sets the Power Delivery (PD) unconstrained power configuration for a specified port.
 *
 * This function configures the PD unconstrained power setting for the given port.
 *
 * @param Port The PD port number to configure.
 * @param wrPDUPConfig The configuration value to set for unconstrained power.
 */
void ti_Set_PD_UnconstrainedPower(BYTE Port, BYTE wrPDUPConfig)
{
	BYTE bSuccess = 0;
	CLEAR_MASK(u8PD_UPCtrlMISC, PD_UP_BIT_Done);
	CLEAR_MASK(u8PD_UPCtrlMISC, PD_UP_4CC_Done);

	if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 0))
	{
		if (wrPDUPConfig)
		{
			PD_I2C_Read_Buffer[2] |= 0x08; // Unconstrain power is set, bit 19
		}
		else
		{
			PD_I2C_Read_Buffer[2] &= 0xF7; // Unconstrain power is clear, bit 19
		}

		if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[Port].address, TPS65988_REG_PORT_CTRL, PD_I2C_Read_Buffer, 4, 0))
		{
			bSuccess++;
			SET_MASK(u8PD_UPCtrlMISC, PD_UP_BIT_Done);
		}
	}

	// To avoid write TPS65988_REG_PORT_CONFIG, if TPS65988_REG_PORT_CTRL not complete
	if (!bSuccess)
	{
		return;
	}

	if (IS_MASK_SET(PD1_FAStatus, PORT_PARTNER_CONN_STATUS))
	{
		// If device is attached then send 4CC command
		bSuccess = 0;
#if (SUPPORT_TI_6699x)
		Chk_4CC_CMD_Empty(PD_Port1, TPS65988_REG_CMD1);

		if (wrPDUPConfig)
		{
			PD_I2C_Write_Buffer[0] = 'A';	// ALTR when UP = 0 --> 1
			PD_I2C_Write_Buffer[1] = 'L';
			PD_I2C_Write_Buffer[2] = 'R';
			PD_I2C_Write_Buffer[3] = 'T';
		}
		else
		{
			PD_I2C_Write_Buffer[0] = 'S';	// SSrC when UP = 1 --> 0
			PD_I2C_Write_Buffer[1] = 'S';
			PD_I2C_Write_Buffer[2] = 'r';
			PD_I2C_Write_Buffer[3] = 'C';
		}

		if (bWSMBusBlock(SmPD_Ch, SMbusWBK, TI_PD1_SMB_ADDR, TPS65988_REG_CMD1, PD_I2C_Write_Buffer, 4, 0))
		{
			bSuccess++;
			SET_MASK(u8PD_UPCtrlMISC, PD_UP_4CC_Done);
		}

#else

		if (wrPDUPConfig)
		{
			/* Set 0x79 byte_1 = 0x06 when UP = 0 --> 1 for 6599x W/A */
			if (bRSMBusBlock(SmPD_Ch, SMbusRBK, asTiPDConfigS[Port].address, TPS65988_REG_TX_SDB, PD_I2C_Read_Buffer, 0))
			{
				PD_I2C_Read_Buffer[1] = 0x06;

				if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[Port].address, TPS65988_REG_TX_SDB, PD_I2C_Read_Buffer, 2, 0))
				{
					bSuccess++;
				}
			}
		}
		else
		{
			Chk_4CC_CMD_Empty(PD_Port1, TPS65988_REG_CMD1);
			PD_I2C_Write_Buffer[0] = 'S';	// SSrC when UP = 1 --> 0
			PD_I2C_Write_Buffer[1] = 'S';
			PD_I2C_Write_Buffer[2] = 'r';
			PD_I2C_Write_Buffer[3] = 'C';

			if (bWSMBusBlock(SmPD_Ch, SMbusWBK, asTiPDConfigS[Port].address, TPS65988_REG_CMD1, PD_I2C_Write_Buffer, 4, 0))
			{
				bSuccess++;
			}
		}

		if (bSuccess)
		{
			SET_MASK(u8PD_UPCtrlMISC, PD_UP_4CC_Done);
		}

#endif
	}

	// To avoid write TPS65988_REG_PORT_CONFIG, if TPS65988_REG_PORT_CTRL not complete
	if (!bSuccess)
	{
		return;
	}

	if (IS_MASK_SET(u8PD_UPCtrlMISC, PD_UP_Status))
	{
		SET_MASK(u8PD_UPCtrlMISC, PD_UP_Status_Last);
	}
	else
	{
		CLEAR_MASK(u8PD_UPCtrlMISC, PD_UP_Status_Last);
	}
}

/**
 * @brief Checks if the Power Delivery (PD) is operating in unconstrained power mode.
 *
 * This function evaluates the current PD state to determine whether the system
 * is in an unconstrained power condition, which may affect power management or
 * safety features. The specific actions and checks performed within this function
 * depend on the implementation details and system requirements.
 *
 * @note Ensure that this function is called at appropriate times in the PD state
 *       machine to maintain correct power management behavior.
 */
void ti_Check_PD_UnconstrainedPower(void)
{
	if (IS_MASK_SET(asPDDataS[PD_Port1].Status0, PdRunInNormal)
			&& (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PortEnable)
				|| (IS_MASK_SET(u8Barrel_Status3, Adp_PortEnable) && (u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
				|| (SystemIsS5 && IS_MASK_CLEAR(u8SYS_MODEL, usb_charge_en)))
	   )
	{
		CLEAR_MASK(u8PD_UPCtrlMISC, PD_UP_Status);
	}
	else
	{
		SET_MASK(u8PD_UPCtrlMISC, PD_UP_Status);
	}

	if (IS_MASK_SET(u8PD_UPCtrlMISC, PD_UP_Status) != IS_MASK_SET(u8PD_UPCtrlMISC, PD_UP_Status_Last))
	{
		ti_Set_PD_UnconstrainedPower(PD_Port1, IS_MASK_SET(u8PD_UPCtrlMISC, PD_UP_Status));
	}
}
#endif
#endif

/**
 * @brief Periodic 1ms task handler for TI platform.
 *
 * This function is intended to be called every 1 millisecond.
 * It performs periodic operations required by the TI platform.
 *
 * @note Ensure this function is invoked at a 1ms interval for correct operation.
 */
void TiT1msTask(void)
{
}

/**
 * @brief Periodic 5ms task handler for TI PD operations.
 *
 * This function is called every 5ms to perform periodic tasks related to
 * Power Delivery (PD) operations. It executes the following actions:
 * - Handles PD interrupt service routines.
 * - Processes PD operation commands for the 5ms interval.
 * - Optionally checks for unconstrained power on the PD port if the
 *   Spport_Set_PD_UPbit_2 macro is enabled and PD_PortAll is set to 1.
 */
void TiT5msTask(void)
{
	Oem_Pd_InterruptService();
	Oem_Pd_OpCmdCenterT5ms();
#if (Spport_Set_PD_UPbit_2)
#if (PD_PortAll == 1)
	ti_Check_PD_UnconstrainedPower();
#endif
#endif
}

/**
 * @brief Periodic 10ms task handler for TI PD (Power Delivery) operations.
 *
 * This function is called every 10ms to handle various TI-specific PD tasks, such as:
 * - Managing the delay for enabling PS_RDY (Power Supply Ready) signal for each PD port.
 * - Monitoring and handling EPR (Extended Power Range) changes if supported.
 *
 * Conditional compilation is used to include/exclude features based on configuration macros:
 * - SUPPORT_SINK_READY: Enables sink readiness and PS_RDY delay management.
 * - SUPPORT_EPR_CHANGE: Enables monitoring of EPR changes.
 * - PD_PortAll: Determines the number of PD ports to manage.
 *
 * The function decrements the PS_RDY enable delay counters for each port if they are non-zero,
 * and calls monitoring functions for EPR changes as required.
 */
void TiT10msTask(void)
{
#if (SUPPORT_SINK_READY)
#if 0

	if ((learn_mode_status&(pd_chger_start_learn_cnt|pd_chger_start_learn_done))==pd_chger_start_learn_cnt)
	{
		learn_mode_cnt++;

		if (learn_mode_cnt > 20)  // TI suggest 120mS delay when PSRDY 20230901 kevin add 200mS
		{
			SET_MASK(learn_mode_status, pd_chger_start_learn_done);
			learn_mode_cnt=0;
			EnableConfigSmartCharger();
		}
	}

#endif

	if (TI_PS_Rdy_En_Dly[PD_Port1])
	{
		TI_PS_Rdy_En_Dly[PD_Port1]--;
	}

#if (PD_PortAll >= 2)

	if (TI_PS_Rdy_En_Dly[PD_Port2])
	{
		TI_PS_Rdy_En_Dly[PD_Port2] --;
	}

#endif
#endif
#if (SUPPORT_EPR_CHANGE)
	Ti_Monitor_CHANGE_EPR(PD_Port1);
#if (PD_PortAll >= 2)
	Ti_Monitor_CHANGE_EPR(PD_Port2);
#endif
#endif
}

/**
 * @brief Periodic 100ms task for TI platform.
 *
 * This function is called every 100ms and is responsible for initializing
 * the OEM Power Delivery (PD) module by invoking the Oem_Pd_Init() function.
 * It may be used to ensure that the PD module is regularly re-initialized
 * or checked as part of the system's periodic tasks.
 */
void TiT100msTask(void)
{
	Oem_Pd_Init();
}

/**
 * @brief Periodic 500ms task for Type-C PD (Power Delivery) management.
 *
 * This function is called every 500ms to perform various Power Delivery related checks and actions:
 * - If TYPEC_PD_CHARGER is enabled, monitors the PD watchdog timer.
 * - Checks the power status of the PD ports.
 * - Checks the power limit status of the PD ports.
 * - Sets the power limit for PD_Port1 and PD_Port2 (e.g., 3A/0.9A).
 */
void TiT500msTask(void)
{
#if (TYPEC_PD_CHARGER)
	Oem_Pd_WdtMonitor();
#endif
	Oem_Pd_CheckPortPwr();
	Oem_Pd_CheckPortLimit();
	Oem_Pd_SetPortLimit(PD_Port1);//limit Port Power 3A/0.9A
	Oem_Pd_SetPortLimit(PD_Port2);//limit Port Power 3A/0.9A
}
#else
const CBYTE TiPD[]  = "NotTiPD";
#endif  /* TYPEC_PD_TYPE & TI_PD */
#else
const CBYTE TiPD[]  = "NoPD";
#endif  /* TYPEC_PD_SUPPORT */
