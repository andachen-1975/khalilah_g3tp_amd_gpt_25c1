/*
 * ****************************************************************************
 * core_smbus.c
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
 * SMBus registers table
 * ****************************************************************************
 */
const sSMBus asSMBus[] =
{
	{
		&HOCTL_A, &TRASLA_A, &HOCMD_A, &HOSTA_A, &D0REG_A, &D1REG_A, &HOBDB_A,
		&IER1, &ISR1, Int_SMBUS0, &PECERC_A
	},
	{
		&HOCTL_B, &TRASLA_B, &HOCMD_B, &HOSTA_B, &D0REG_B, &D1REG_B, &HOBDB_B,
		&IER1, &ISR1, Int_SMBUS1, &PECERC_B
	},
	{
		&HOCTL_C, &TRASLA_C, &HOCMD_C, &HOSTA_C, &D0REG_C, &D1REG_C, &HOBDB_C,
		&IER2, &ISR2, Int_SMBUS2, &PECERC_C
	},
	{
		&HOCTL_D, &TRASLA_D, &HOCMD_D, &HOSTA_D, &D0REG_D, &D1REG_D, &HOBDB_D,
		&IER0, &ISR0, Int_SMBUS3, &PECERC_D
	},
	//#ifdef SMBUS4_SUPPORT
	{
		&HOCTL_E, &TRASLA_E, &HOCMD_E, &HOSTA_E, &D0REG_E, &D1REG_E, &HOBDB_E,
		&IER20, &ISR20, Int_SMBUS4, &PECERC_E
	},
	//#endif
	//#ifdef SMBUS5_SUPPORT
	{
		&HOCTL_F, &TRASLA_F, &HOCMD_F, &HOSTA_F, &D0REG_F, &D1REG_F, &HOBDB_F,
		&IER20, &ISR20, Int_SMBUS5, &PECERC_E
	},
	//#endif

};

#ifndef DEF_CUSTOM_SMBUS_RESET_TABLE
const sResetSMBusS asResetSMBusS[] =
{

	{
		&HOSTA_A, &HOCTL2_A, &SMBPCTL_A, &GPCRF2, &GPCRF3, &GPDRF, (BIT2 + BIT3),
		&SMBus1RecoverCunt
	},
	{
		&HOSTA_B, &HOCTL2_B, &SMBPCTL_B, &GPCRC1, &GPCRC2, &GPDRC, (BIT1 + BIT2),
		&SMBus2RecoverCunt
	},
	{
		&HOSTA_C, &HOCTL2_C, &SMBPCTL_C, &GPCRF6, &GPCRF7, &GPDRF, (BIT6 + BIT7),
		&SMBus3RecoverCunt
	},
	//#ifdef SMBUS4_SUPPORT
	{
		&HOSTA_D, &HOCTL2_D, &SMBPCTL_D, &GPCRH1, &GPCRH2, &GPDRH, (BIT1 + BIT2),
		&SMBus4RecoverCunt
	},
	//#endif
	//#ifdef SMBUS5_SUPPORT
	{
		&HOSTA_E, &HOCTL2_E, &SMBPCTL_E, &GPCRE0, &GPCRE7, &GPDRE, (BIT1 + BIT7),
		&SMBus5RecoverCunt
	},
	//#endif
};
#endif

/**
 * ****************************************************************************
 * short delay for smbus reset
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void DelayInact(void)
{
	BYTE index;
	BYTE counter;

	for (index = 0; index < 200; index++)
	{
		counter++;
	}
}

/**
 * ****************************************************************************
 * The function of reseting SMbus
 *
 * @return
 *
 * @parameter
 * Channel, 0, 1, 2, or 3
 *
 * ****************************************************************************
 */
void ResetSMBus(BYTE Channel)
{
#ifndef SMBUS4_SUPPORT

	if (Channel==SMbusCh4)
	{
		return;
	}

#endif
#ifndef SMBUS5_SUPPORT

	if (Channel==SMbusCh5)
	{
		return;
	}

#endif
	SET_MASK(*asSMBus[Channel].SMBusCTL, HOCTL_KILL);
	CLEAR_MASK(*asSMBus[Channel].SMBusCTL, HOCTL_KILL);
	/* clear bits */
	*asResetSMBusS[Channel].SMBusSTA = CnstHOSTA_WClear_Reg;

	/* SMCLK2 is located on GPC7 */
	if (CheckSMCLK2PinSwitch(Channel) == 0x01)
	{
		GPCRC7 = OUTPUT;
	}
	else
		/* SMCLK2 is located on GPF6 */
	{
		*asResetSMBusS[Channel].SMBusPin0 = OUTPUT;
	}

	*asResetSMBusS[Channel].SMBusPin1 = OUTPUT;
	DelayInact();

	/* SMCLK2 is located on GPC7 */
	if (CheckSMCLK2PinSwitch(Channel) == 0x01)
	{
		SET_MASK(GPDRC, BIT7); /* clock pin */
		SET_MASK(GPDRF, BIT7); /* data pin */
	}
	else
		/* SMCLK2 is located on GPF6 */
	{
		*asResetSMBusS[Channel].GPIOReg |= asResetSMBusS[Channel].GPIOData;
	}

	DelayInact();

	/* SMCLK2 is located on GPC7 */
	if (CheckSMCLK2PinSwitch(Channel) == 0x01)
	{
		GPCRC7 = ALT;
	}
	/* SMCLK2 is located on GPF6 */
	else
	{
		*asResetSMBusS[Channel].SMBusPin0 = ALT;
	}

	*asResetSMBusS[Channel].SMBusPin1 = ALT;
	*asResetSMBusS[Channel].SMBusCTL2 = 0x02;
	*asResetSMBusS[Channel].SMBusPinCTL = 0x03;
	DelayInact();
	*asResetSMBusS[Channel].SMBusPinCTL = 0x07;
	*asResetSMBusS[Channel].SMBusCTL2 = 0x11;
}

/**
 * ****************************************************************************
 * SMbus read byte/word and write byte/word function
 *
 * @return
 * 1, OK. 0, fail.
 *
 * @parameter
 * Channel, 0, 1, 2, or 3
 * Protocol
 * Addr
 * Comd
 * *Var
 * PECSupport
 *
 * ****************************************************************************
 */
BYTE bRWSMBus(BYTE Channel, BYTE Protocol, BYTE Addr, BYTE Comd, BYTE *Var,
			  BYTE PECSupport)
{
	BYTE error;
	BYTE status;
	BYTE resutl;

	if (CheckSMBusInterfaceCanbeUse(Channel, SMBus_AccessType_Fucn) ==
			SMBus_CanNotUse)
	{
		/* SMBus interface can't be used. */
		resutl = FALSE;
	}
	else
	{
		/* Pre-set error */
		error = 0xEE;
		/* Pre-set result is fail */
		resutl = FALSE;
		/* Clear CRC variable */
		SMBCRC8_A = 0x00;

		/* Write byte function */
		if (Protocol & 0x80)
		{
			if (PECSupport)
			{
				/* To calculate crc8 */
				CalcCRC8(Addr);
			}

			/* set address with writing bit */
			*asSMBus[Channel].SMBusADR = Addr;

			if (PECSupport)
			{
				/* To calculate crc8 */
				CalcCRC8(Comd);
			}

			/* Set command */
			*asSMBus[Channel].SMBusCMD = Comd;
			Protocol &= (~0x80);

			if (PECSupport)
			{
				/* To calculate crc8 */
				CalcCRC8(*Var);
			}

			/* set data1 */
			*asSMBus[Channel].SMBusData0 = *Var;

			/* write word function */
			if (Protocol == SMbusRW)
			{
				if (PECSupport)
				{
					/* To calculate crc8 */
					CalcCRC8(*(Var + 0x01));
				}

				/* set data2 */
				*asSMBus[Channel].SMBusData1 = *(Var + 0x01);
			}
		}
		/* Read function */
		else
		{
			/* set address with reading bit */
			*asSMBus[Channel].SMBusADR = Addr | TRASLA_Read;
			/* Set command */
			*asSMBus[Channel].SMBusCMD = Comd;
		}

		/* clear bits */
		*asSMBus[Channel].SMBusSTA = CnstHOSTA_WClear_Reg;

		if (PECSupport)
		{
			*asSMBus[Channel].SMBusPEC = SMBCRC8_A;
			/* Start transaction */
			*asSMBus[Channel].SMBusCTL = (Protocol | HOCTL_SRT | HOCTL_PEC_EN);
		}
		else
		{
			/* Start transaction */
			*asSMBus[Channel].SMBusCTL = (Protocol | HOCTL_SRT);
		}

		/* To enable 26ms time-out timer */
		Enable_ETimer_T(26);

		while (1)
		{
			if (Check_ETimer_T_Overflow() == ExTimerNoOverflow)
			{
				/* Read SMBus Host Status */
				status = *asSMBus[Channel].SMBusSTA;

				if (IS_MASK_SET(status, (HOSTA_FINTR + HOSTA_DVER + HOSTA_BSER +
										 HOSTA_FAIL + HOSTA_NACK + HOSTA_TMOE)))
				{
					if (IS_MASK_SET(status, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
											 HOSTA_NACK + HOSTA_TMOE)))
					{
						if (IS_MASK_SET(status, (HOSTA_BSER + HOSTA_FAIL)))
						{
							ResetSMBus(Channel);
						}

						error = 0xEE;
					}
					else
					{
						/* Only Finish Interrupt bit is set. */
						error = 0x00;
					}

					break;
				}
			}
			else
			{
				ResetSMBus(Channel);
				error = 0xEE;
				break;
			}
		}

		Stop_ETimer_T();
		// Hank 20170515 +
		SMBSTS4ACPI = status;
		// Hank 20170515 -

		/* Fail */
		if (error == 0xEE)
		{
			resutl = FALSE;
		}
		/* OK */
		else
		{
			if (((*asSMBus[Channel].SMBusADR & TRASLA_Read) != 0x00))
			{
				/* read data1 */
				*Var = *asSMBus[Channel].SMBusData0;

				if (Protocol == SMbusRW)
				{
					/* read data2 */
					*(Var + 0x01) = *asSMBus[Channel].SMBusData1;
				}
			}

			resutl = TRUE;
		}

		/* clear bits */
		*asSMBus[Channel].SMBusSTA = CnstHOSTA_WClear_Reg;
	}

	return (resutl);
}

/**
 * ****************************************************************************
 * Read SMbus block function
 *
 * @return
 * 1, OK. 0, fail.
 *
 * @parameter
 * Channel, 0, 1, 2, or 3
 * Protocol
 * Addr
 * Comd
 * *Var
 *
 * ****************************************************************************
 */
BYTE bRSMBusBlock(BYTE Channel, BYTE Protocol, BYTE Addr, BYTE Comd,
				  BYTE *Var, BYTE ForceBCNT)
{
	BYTE ack;
	BYTE bcount;
	BYTE status;
#if UART_SMBUS_DEBUG
	UartMsg_Smbus_data(Channel, Addr, Protocol, Comd);
#endif /*UART_SMBUS_DEBUG*/

	if (CheckSMBusInterfaceCanbeUse(Channel, SMBus_AccessType_Fucn) ==
			SMBus_CanNotUse)
	{
		/* SMBus interface can't be used. */
		ack = FALSE;
	}
	else
	{
		/* pr-set flag */
		ack = FALSE;
		/* clear byte counter */
		bcount = 0x00;
		/* set address with reading bit */
		*asSMBus[Channel].SMBusADR = Addr | TRASLA_Read;
		/* Set command */
		*asSMBus[Channel].SMBusCMD = Comd;
		/* clear bits */
		*asSMBus[Channel].SMBusSTA = CnstHOSTA_WClear_Reg;
		/* Start transaction */
		*asSMBus[Channel].SMBusCTL = (Protocol | HOCTL_SRT);
		/* To enable 26ms time-out timer */
		Enable_ETimer_T(26);

		while (1)
		{
			if (Check_ETimer_T_Overflow() == ExTimerNoOverflow)
			{
				/* Read SMBus Host Status */
				status = *asSMBus[Channel].SMBusSTA;

				if (IS_MASK_SET(status,
								(HOSTA_BDS + HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
								 HOSTA_NACK + HOSTA_TMOE + HOSTA_FINTR)))
				{
					if (IS_MASK_SET(status, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
											 HOSTA_NACK + HOSTA_TMOE)))
					{
						if (IS_MASK_SET(status, (HOSTA_BSER + HOSTA_FAIL)))
						{
							ResetSMBus(Channel);
						}

						ack = FALSE;
						break;
					}
					/* Byte Done Status bit or finish flag is set. */
					else
					{
						/* Byte Done Status bit is set. */
						if (IS_MASK_SET(status, HOSTA_BDS))
						{
							/* get first data */
							*Var = *asSMBus[Channel].SMBusBData;

							if (bcount == 0x00)
							{
								/* get the data of byte count */
								bcount = *asSMBus[Channel].SMBusData0;

								if (ForceBCNT!=0x00)
								{
									if (bcount>ForceBCNT)
									{
										bcount = ForceBCNT;
									}
								}

								if (bcount > 32)
								{
									bcount = 32;
								}

								Hook_GetSMBusReadBlockByteCount(bcount);
							}

							bcount--;
							Var++;

							if (bcount == 0x01)
							{
								/* set last byte flag */
								SET_MASK(*asSMBus[Channel].SMBusCTL, HOCTL_LABY);
							}

							if (bcount == 0x00)
							{
							}

							/* clear bits for next byte */
							*asSMBus[Channel].SMBusSTA = CnstHOSTA_WClear_STA;
						}
						else
						{
							/* finish */
							ack = TRUE;
							/* SMBus read block done. */
							break;
						}
					}
				}
			}
			else
			{
				ResetSMBus(Channel);
				ack = FALSE;
				break;
			}
		}

		Stop_ETimer_T();
		// Hank 20170515 +
		SMBSTS4ACPI = status;
		// Hank 20170515 -
		/* clear last byte flag */
		CLEAR_MASK(*asSMBus[Channel].SMBusCTL, HOCTL_LABY);
		/* clear bits */
		*asSMBus[Channel].SMBusSTA = CnstHOSTA_WClear_Reg;
	}

#if UART_SMBUS_DEBUG

	if (ack)
	{
		TxMsg_Smbus_Data_Buf(Var,u8SMbus_Byte_Count);
	}

	UartMsg_Smbus_Result(ack);
#endif /*UART_SMBUS_DEBUG*/
	return (ack);
}

/**
 * ****************************************************************************
 * Write SMbus block function
 *
 * @return
 * 1, OK. 0, fail.
 *
 * @parameter
 * Channel, 0, 1, 2, or 3
 * Protocol
 * Addr
 * Comd
 * *Var
 * ByteCont
 * PECsupport
 *
 * ****************************************************************************
 */
BYTE bWSMBusBlock(BYTE Channel, BYTE Protocol, BYTE Addr, BYTE Comd, BYTE *Var,
				  BYTE ByteCont, BYTE PECsupport)
{
	BYTE ack;
	BYTE BCTemp;
	BYTE status;

	if (CheckSMBusInterfaceCanbeUse(Channel, SMBus_AccessType_Fucn) ==
			SMBus_CanNotUse)
	{
		/* SMBus interface can't be used. */
		ack = FALSE;
	}
	else
	{
		/* pre-set flag */
		ack = FALSE;
		/* clear byte count */
		BCTemp = 0x00;

		if (PECsupport)
		{
			SMBCRC8_A = 0x00;
			CalcCRC8(Addr);
			CalcCRC8(Comd);
			CalcCRC8(ByteCont);
			CalcCRC8(*Var);
		}

		Protocol &= (~0x80);
		/* set address with writing flag */
		*asSMBus[Channel].SMBusADR = Addr;
		/* Set command */
		*asSMBus[Channel].SMBusCMD = Comd;
		/* set byte count */
		*asSMBus[Channel].SMBusData0 = ByteCont;
		/* sync byte count */
		BCTemp = ByteCont;
		/* set first data */
		*asSMBus[Channel].SMBusBData = *Var;
		/* clear bits */
		*asSMBus[Channel].SMBusSTA = CnstHOSTA_WClear_Reg;

		if (PECsupport)
		{
			/* Start transaction */
			*asSMBus[Channel].SMBusCTL = (Protocol | HOCTL_SRT | HOCTL_PEC_EN);
		}
		else
		{
			/* Start transaction */
			*asSMBus[Channel].SMBusCTL = (Protocol | HOCTL_SRT);
		}

		/* To enable 26ms time-out timer */
		Enable_ETimer_T(26);

		while (1)
		{
			if (Check_ETimer_T_Overflow() == ExTimerNoOverflow)
			{
				/* Read SMBus Host Status */
				status = *asSMBus[Channel].SMBusSTA;

				if (IS_MASK_SET(status,
								(HOSTA_BDS + HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
								 HOSTA_NACK + HOSTA_TMOE + HOSTA_FINTR)))
				{
					if (IS_MASK_SET(status, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
											 HOSTA_NACK + HOSTA_TMOE)))
					{
						if (IS_MASK_SET(status, (HOSTA_BSER + HOSTA_FAIL)))
						{
							ResetSMBus(Channel);
						}

						ack = FALSE;
						break;
					}
					/* Byte Done Status bit or finish flag is set. */
					else
					{
						/* byte done */
						if (IS_MASK_SET(status, HOSTA_BDS))
						{
							BCTemp--;
							/* point to next address of variable */
							Var++;

							if (BCTemp != 0x00)
							{
								if (PECsupport)
								{
									*asSMBus[Channel].SMBusBData = *Var;
									CalcCRC8(*Var);

									/* last byte of byte count */
									if (BCTemp == 0x01)
									{
										*asSMBus[Channel].SMBusPEC = SMBCRC8_A;
									}
								}
								else
								{
									*asSMBus[Channel].SMBusBData = *Var;
								}
							}
							/* write block transaction done */
							else
							{
							}

							/* clear bits for next byte */
							*asSMBus[Channel].SMBusSTA = CnstHOSTA_WClear_STA;
						}
						else
						{
							/* finish */
							ack = TRUE;
							break;
						}
					}
				}
			}
			else
			{
				ResetSMBus(Channel);
				ack = FALSE;
				break;
			}
		}

		Stop_ETimer_T();
		// Hank 20170515 +
		SMBSTS4ACPI = status;
		// Hank 20170515 -
		/* clear bits */
		*asSMBus[Channel].SMBusSTA = CnstHOSTA_WClear_Reg;
	}

	return (ack);
}

/**
 * ****************************************************************************
 * The function of SMbus send byte
 *
 * @return
 * 1, OK. 0, fail.
 *
 * @parameter
 * Channel, 0, 1, 2, or 3
 * Addr
 * SData
 *
 * ****************************************************************************
 */
BYTE bSMBusSendByte(BYTE Channel, BYTE Addr, BYTE SData)
{
	BYTE error;
	BYTE result;
	BYTE status;

	if (CheckSMBusInterfaceCanbeUse(Channel, SMBus_AccessType_Fucn) ==
			SMBus_CanNotUse)
	{
		/* SMBus interface can't be used. */
		result = FALSE;
	}
	else
	{
		/* Pre-set error */
		error = 0xEE;
		/* Pre-set result is fail */
		result = FALSE;
		/* set address with writing bit */
		*asSMBus[Channel].SMBusADR = Addr;
		/* Set command */
		*asSMBus[Channel].SMBusCMD = SData;
		/* clear bits */
		*asSMBus[Channel].SMBusSTA = CnstHOSTA_WClear_Reg;
		/* Start transaction */
		HOCTL_SMC_SendByte(*asSMBus[Channel].SMBusCTL)| HOCTL_SRT;
		/* To enable 26ms time-out timer */
		Enable_ETimer_T(26);

		while (1)
		{
			if (Check_ETimer_T_Overflow() == ExTimerNoOverflow)
			{
				/* Read SMBus Host Status */
				status = *asSMBus[Channel].SMBusSTA;

				if (IS_MASK_SET(status, (HOSTA_FINTR + HOSTA_DVER + HOSTA_BSER +
										 HOSTA_FAIL + HOSTA_NACK + HOSTA_TMOE)))
				{
					if (IS_MASK_SET(status, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
											 HOSTA_NACK + HOSTA_TMOE)))
					{
						if (IS_MASK_SET(status, (HOSTA_BSER + HOSTA_FAIL)))
						{
							ResetSMBus(Channel);
						}

						error = 0xEE;
					}
					/* Only Finish Interrupt bit is set. */
					else
					{
						error = 0x00;
					}

					break;
				}
			}
			/* time-out */
			else
			{
				ResetSMBus(Channel);
				error = 0xEE;
				break;
			}
		}

		Stop_ETimer_T();
		// Hank 20170515 +
		SMBSTS4ACPI = status;
		// Hank 20170515 -

		if (error == 0xEE)
		{
			result = FALSE;
		}
		else
		{
			result = TRUE;
		}

		/* clear bits */
		*asSMBus[Channel].SMBusSTA = CnstHOSTA_WClear_Reg;
	}

	return (result);
}

/**
 * ****************************************************************************
 * The function of SMbus receive byte
 *
 * @return
 * 1, OK. 0, fail.
 *
 * @parameter
 * Channel, 0, 1, 2, or 3
 * Addr
 * *Var
 *
 * ****************************************************************************
 */
BYTE bSMBusReceiveByte(BYTE Channel, BYTE Addr, BYTE *Var)
{
	BYTE error;
	BYTE result;
	BYTE status;

	if (CheckSMBusInterfaceCanbeUse(Channel, SMBus_AccessType_Fucn) ==
			SMBus_CanNotUse)
	{
		/* SMBus interface can't be used. */
		result = FALSE;
	}
	else
	{
		/* Pre-set error */
		error = 0xEE;
		/* Pre-set result is fail */
		result = FALSE;
		/* set address with writing bit */
		*asSMBus[Channel].SMBusADR = (Addr | TRASLA_Read);
		/* clear bits */
		*asSMBus[Channel].SMBusSTA = CnstHOSTA_WClear_Reg;
		/* Start transaction */
		HOCTL_SMC_SendByte(*asSMBus[Channel].SMBusCTL)| HOCTL_SRT;
		/* To enable 26ms time-out timer */
		Enable_ETimer_T(26);

		while (1)
		{
			if (Check_ETimer_T_Overflow() == ExTimerNoOverflow)
			{
				/* Read SMBus Host Status */
				status = *asSMBus[Channel].SMBusSTA;

				if (IS_MASK_SET(status, (HOSTA_FINTR + HOSTA_DVER + HOSTA_BSER +
										 HOSTA_FAIL + HOSTA_NACK + HOSTA_TMOE)))
				{
					if (IS_MASK_SET(status, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
											 HOSTA_NACK + HOSTA_TMOE)))
					{
						if (IS_MASK_SET(status, (HOSTA_BSER + HOSTA_FAIL)))
						{
							ResetSMBus(Channel);
						}

						error = 0xEE;
					}
					/* Only Finish Interrupt bit is set. */
					else
					{
						error = 0x00;
					}

					break;
				}
			}
			/* time-out */
			else
			{
				ResetSMBus(Channel);
				error = 0xEE;
				break;
			}
		}

		Stop_ETimer_T();
		// Hank 20170515 +
		SMBSTS4ACPI = status;
		// Hank 20170515 -

		if (error == 0xEE)
		{
			result = FALSE;
		}
		else
		{
			/* read data */
			*Var = *asSMBus[Channel].SMBusData0;
			result = TRUE;
		}

		/* clear bits */
		*asSMBus[Channel].SMBusSTA = CnstHOSTA_WClear_Reg;
	}

	return (result);
}

/**
 * ****************************************************************************
 *
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void CalcCRC8(BYTE sourcebyte)
{
	BYTE temp;
	SMBCRC8_A ^= sourcebyte;
	temp = SMBCRC8_A;

	if (IS_MASK_CLEAR(temp, BIT7))
	{
		temp = temp << 1;
		SMBCRC8_A ^= temp;
	}
	else
	{
		temp = temp << 1;
		SMBCRC8_A ^= 0x09;
		SMBCRC8_A ^= temp;
	}

	if (IS_MASK_CLEAR(temp, BIT7))
	{
		temp = temp << 1;
		SMBCRC8_A ^= temp;
	}
	else
	{
		temp = temp << 1;
		SMBCRC8_A ^= 0x07;
		SMBCRC8_A ^= temp;
	}
}

/**
 * ****************************************************************************
 * The function of Checking SMbus clock and data pins are both high
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
BYTE CheckSMBusFree(BYTE channel)
{
	BYTE pinstatus;
	pinstatus = *asResetSMBusS[channel].SMBusPinCTL;

	/* Check BIT0 and BIT1 */
	if ((pinstatus & (SMBPCTL_HSMBCS+SMBPCTL_HSMBDCS)) == (SMBPCTL_HSMBCS+SMBPCTL_HSMBDCS))
	{
		return (SMBus_Free);
	}
	else
	{
		return (SMBus_Busy);
	}
}

/**
 * ****************************************************************************
 * The function of Checking SMbus pins are all alt
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
BYTE CheckSMBusInterfaceIsALT(BYTE channel)
{
	/* SMCLK2 is located on GPC7 */
	if (CheckSMCLK2PinSwitch(channel) == 0x01)
	{
		if (((GPCRC7 & 0xFB) != 0x00) || ((GPCRF7 & 0xFB) != 0x00))
		{
			return (SMBusPin_GPIO);
		}
		else
		{
			return (SMBusPin_ALT);
		}
	}
	else
	{
		if (((*asResetSMBusS[channel].SMBusPin0 & 0xFB) != 0x00) ||
				((*asResetSMBusS[channel].SMBusPin1 & 0xFB) != 0x00))
		{
			return (SMBusPin_GPIO);
		}
		else
		{
			return (SMBusPin_ALT);
		}
	}
}

/**
 * ****************************************************************************
 * The function of Checking SMbus pins are all alt
 *
 * @return
 * SMBus_CanUse or SMBus_CanNotUse
 *
 * @parameter
 * channel
 * accesstype
 *
 * ****************************************************************************
 */
BYTE CheckSMBusInterfaceCanbeUse(BYTE channel, BYTE accesstype)
{
	BYTE checksmbus;
	/* Pre-set smbus interface can be used */
	checksmbus = SMBus_CanUse;
#if (PLATFORM_ID == AMD_PLATFORM)

	if (AMD_AMPL_Channel==channel)
	{
		if (SystemIsS0 && IS_MASK_SET(u8SYSTEM_FLAG3, F_AmdInZ8) && (!u8HOST_CS_FLAG))
		{
			checksmbus = SMBus_CanNotUse;			// Interface can't be used
			return (checksmbus);					// return result
		}
	}

#endif
#ifndef SMBUS4_SUPPORT

	if (channel==SMbusCh4)
	{
		checksmbus = SMBus_CanNotUse;			// Interface can't be used
		return (checksmbus);					// return result
	}

#endif
#ifndef SMBUS5_SUPPORT

	if (channel==SMbusCh5)
	{
		checksmbus = SMBus_CanNotUse;			// Interface can't be used
		return (checksmbus);					// return result
	}

#endif

	/* SMBus interface is GPIO function */
	if (CheckSMBusInterfaceIsALT(channel) == SMBusPin_GPIO)
	{
		/* Interface can't be used */
		checksmbus = SMBus_CanNotUse;
	}
	/* SMBus interface is ALT function */
	else
	{
		if (accesstype == SMBus_AccessType_Fucn)
		{
#ifdef SMBUS_CENTER_SUPPORT	//SMBusServiceCenterFunc
			/* Check smbus is in used or not. */
			WaitSMBusCHxFree(channel);
#endif
		}

		if (CheckSMBusFree(channel) == SMBus_Busy)
		{
			/* Interface can't be used */
			checksmbus = SMBus_CanNotUse;

			if ((*asResetSMBusS[channel].recoverCunt)++ > SMBus_BusyRecover)
			{
				ResetSMBus(channel);
			}
		}
		else
		{
			*asResetSMBusS[channel].recoverCunt = 0x00;
			/* smbus interface can be used */
			checksmbus = SMBus_CanUse;
		}
	}

#ifdef DEF_HOOK_FUNC_SMBUS_CAN_NOT_USE

	if (checksmbus == SMBus_CanNotUse)
	{
		hook_func_smbus_can_not_use(channel);
	}

#endif
	/* return result */
	return (checksmbus);
}

/**
 * ****************************************************************************
 * To init. SMBus setting
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void Core_Init_SMBus(void)
{
	/*
	 * Reset SMBus interface if bus clock pin or data pin is low greater than
	 * SMBus_BusyRecover times.
	 */
	InitSMBus();
	SMBus_BusyRecover = 20;
}

/**
 * ****************************************************************************
 * To check SMCLK2 pin switch
 *
 * @return
 * 00h, SMCLK2 is located on GPF6.
 * 01h, SMCLK2 is located on GPC7.
 *
 * @parameter
 * p_channel, SMBus channel 0, 1, 2
 *
 * ****************************************************************************
 */
BYTE CheckSMCLK2PinSwitch(BYTE p_channel)
{
	BYTE status;
	/* pre-set SMCLK2 is located on GPF6. */
	status = 0x00;

	/* SMCLK2 Pin Switch (SMCLK2PS) */
	if (IS_MASK_SET(GCR7, BIT7) && (p_channel == 0x02))
	{
		/* SMCLK2 is located on GPC7 */
		status = 0x01;
	}
	else
	{
		/* SMCLK2 is located on GPF6 */
		status = 0x00;
	}

	return (status);
}

#define _SMbusEXT       0x1C    /* Extend command */
/*
 * Name: I2CCompatibleWrite2Read
 * Input:   bSMBusCh = 0~2
 *          addr = Slave address
 *          bDataLength = Max 0xFF
 *          *bVar = Data buffer
 * Return: 0 = Fail, 1 = Correct Pass
 */
//#pragma ot(8, SPEED)
BYTE I2CCompatibleWrite2Read(BYTE bSMBusCh, BYTE addr, WORD bWrLength, UINT8 *bVarWr, WORD bRdLength, UINT8 *bVarRd)
{
	BYTE result;
	BYTE status;
	result = FALSE;

	if (bSMBusCh==0xFF)
	{
		return (FALSE);         /* no support device or device busy */
	}

	if (CheckSMBusInterfaceCanbeUse(bSMBusCh,SMBus_AccessType_Fucn)==SMBus_CanNotUse)
	{
		return (FALSE);         /* no support device or device busy */
	}

	if (bWrLength)
	{
#if UART_SMBUS_DEBUG
		UartMsg_Smbus_data(bSMBusCh, addr, SMbusUserW, 0x00);
		TxMsg_Smbus_Data_Buf(bVarWr,bWrLength);
#endif /*UART_SMBUS_DEBUG*/
		*asResetSMBusS[bSMBusCh].SMBusCTL2 |= 0x03;     // Enable SMBus and compatible I2C
		*asResetSMBusS[bSMBusCh].SMBusCTL2 &= 0xEF;     // Disable SMBus Data Time out Enable
		*asSMBus[bSMBusCh].SMBusADR = addr;             // Set device address
		*asSMBus[bSMBusCh].SMBusSTA |= 0xFE;            // Clear error flag
		/* ================== WRITE ================== */
		*asSMBus[bSMBusCh].SMBusBData = *bVarWr;        //Set data to host block data byte reg
		*asSMBus[bSMBusCh].SMBusCTL = 0x5C;             // Start send (None interrupt)
		Enable_ETimer_T(26);

		while (Check_ETimer_T_Overflow()==ExTimerNoOverflow)    // Not time out
		{
			status = *asSMBus[bSMBusCh].SMBusSTA;       // Read SMBus Host Status

			if (IS_MASK_SET(status, (HOSTA_BDS + HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL + HOSTA_NACK + HOSTA_TMOE)))
			{
				if (IS_MASK_SET(status, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL + HOSTA_NACK + HOSTA_TMOE)))
				{
					if (IS_MASK_SET(status, (HOSTA_BSER + HOSTA_FAIL)))
					{
						ResetSMBus(bSMBusCh);
					}

					result = FALSE;
					break;
				}
				else                            // Only Byte Done Status bit is set.
				{
					bWrLength--;
					bVarWr++;                   // point to next address of variable

					if (bWrLength != 0x00)
					{
						*asSMBus[bSMBusCh].SMBusBData = *bVarWr;
						*asSMBus[bSMBusCh].SMBusSTA = HOSTA_BDS; // clear bits
					}
					else                        // write block transaction done
					{
						Enable_ETimer_T(26);

						if (bRdLength==0)
						{
							*asResetSMBusS[bSMBusCh].SMBusCTL2 &= 0xFD;     // Disable I2C_EN
							*asSMBus[bSMBusCh].SMBusSTA = HOSTA_BDS; // clear bits
						}
						else
						{
							result = TRUE;
							break;
						}
					}
				}
			}
			else
			{
				if (IS_MASK_SET(status, HOSTA_FINTR))
				{
					if (bRdLength || bWrLength)	// if need read , it fail.
					{
						// if not write finish, it fail
						result = FALSE;
					}
					else
					{
						result = TRUE;
					}

					break;
				}
			}
		}

		Stop_ETimer_T();

		if (!result)
		{
			ResetSMBus(bSMBusCh);
#if UART_SMBUS_DEBUG
			UartMsg_Smbus_Result(result);
#endif /*UART_SMBUS_DEBUG*/
			return result;
		}

		if (!bRdLength)
		{
			*asResetSMBusS[bSMBusCh].SMBusCTL2 &= 0xFD;     // Disable I2C_EN
			*asResetSMBusS[bSMBusCh].SMBusCTL2 |= 0x10;                         // Enable SMBus Data Time out Enable
			*asSMBus[bSMBusCh].SMBusSTA = 0xFE;     // clear bits
#if UART_SMBUS_DEBUG
			UartMsg_Smbus_Result(result);
#endif /*UART_SMBUS_DEBUG*/
			return result;
		}

		*asResetSMBusS[bSMBusCh].SMBusCTL2 |= 0x0C;     // Set I2C_SW_EN = 1, Set I2C_SW_WAIT = 1;

		if (bRdLength == 1)
		{
			SET_MASK(*asSMBus[bSMBusCh].SMBusCTL, HOCTL_LABY);
		}

		*asSMBus[bSMBusCh].SMBusSTA |= 0x80;        // Clear byte done
		*asResetSMBusS[bSMBusCh].SMBusCTL2 &= 0xFB;     // CLEAR I2C_SW_WAIT
	}
	else
	{
		*asResetSMBusS[bSMBusCh].SMBusCTL2 |= 0x03;
		*asResetSMBusS[bSMBusCh].SMBusCTL2 &= 0xEF;                         // Disable SMBus Data Time out Enable
		*asSMBus[bSMBusCh].SMBusSTA = 0xFE;
		*asSMBus[bSMBusCh].SMBusADR = (addr | 0x01);

		if (bRdLength == 1)
		{
			*asSMBus[bSMBusCh].SMBusCTL = (_SMbusEXT | HOCTL_SRT | HOCTL_LABY);
		}
		else
		{
			*asSMBus[bSMBusCh].SMBusCTL = (_SMbusEXT | HOCTL_SRT);
		}
	}

	/* ================== READ ================== */
#if UART_SMBUS_DEBUG
	UartMsg_Smbus_data(bSMBusCh, addr, SMbusUserR, 0x00);
#endif /*UART_SMBUS_DEBUG*/
	Enable_ETimer_T(85);
	result = FALSE;

	while (Check_ETimer_T_Overflow()==ExTimerNoOverflow)    // Not time out
	{
		status = *asSMBus[bSMBusCh].SMBusSTA;   // Read SMBus Host Status

		if (IS_MASK_SET(status, (HOSTA_BDS + HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL + HOSTA_NACK + HOSTA_TMOE)))
		{
			if (IS_MASK_SET(status, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL + HOSTA_NACK + HOSTA_TMOE)))
			{
				if (IS_MASK_SET(status, (HOSTA_BSER + HOSTA_FAIL)))
				{
					ResetSMBus(bSMBusCh);
				}

				result = FALSE;
				break;
			}
			else                            // Only Byte Done Status bit is set.
			{
				if (bRdLength)
				{
					*bVarRd = *asSMBus[bSMBusCh].SMBusBData;
					bRdLength--;
					bVarRd++;                       // point to next address of variable
					Enable_ETimer_T(85);
				}

				if (bRdLength == 1)
				{
					SET_MASK(*asSMBus[bSMBusCh].SMBusCTL, HOCTL_LABY);
				}
				else if (bRdLength == 0)                    // write block transaction done
				{
					// mark for host stop i2c function too quick, lead to no finish status .
					//*asResetSMBusS[bSMBusCh].SMBusCTL2 &= 0xFD;     // Disable I2C_EN
				}

				*asSMBus[bSMBusCh].SMBusSTA = HOSTA_BDS; // clear bits
			}
		}
		else
		{
			if (IS_MASK_SET(status, HOSTA_FINTR))
			{
				if (bRdLength)
				{
					CLEAR_MASK(*asSMBus[bSMBusCh].SMBusCTL, HOCTL_LABY);
					result = FALSE;
				}
				else
				{
					result = TRUE;
				}

				break;
			}
		}
	}

	Stop_ETimer_T();

	if (!result)
	{
		ResetSMBus(bSMBusCh);
#if UART_SMBUS_DEBUG
		UartMsg_Smbus_Result(result);
#endif /*UART_SMBUS_DEBUG*/
		return result;
	}

	*asResetSMBusS[bSMBusCh].SMBusCTL2 &= 0xF5;     // Disable I2C_EN & I2C_SW_EN
	*asResetSMBusS[bSMBusCh].SMBusCTL2 |= 0x10;                         // Enable SMBus Data Time out Enable
	*asSMBus[bSMBusCh].SMBusSTA = 0xFE;     // clear bits
#if UART_SMBUS_DEBUG
	TxMsg_Smbus_Data_Buf(bVarRd,bRdLength);
	UartMsg_Smbus_Result(result);
#endif /*UART_SMBUS_DEBUG*/
	return result;
}



