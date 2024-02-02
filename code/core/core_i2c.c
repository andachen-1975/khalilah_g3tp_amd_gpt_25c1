/*
 * ****************************************************************************
 * Copyright (c) ITE INC. All rights reserved.
 * core_i2c.c
 * Created on: 2017/5/2
 * ****************************************************************************
 */

/*
 * ****************************************************************************
 * Include all header file
 * ****************************************************************************
 */
#include "..\include.h"

void I2CEn_ExTime_TimeOut_26ms(void)
{
	/* enable 26ms time-out */
	Enable_External_Timer_x(ExternalTimer_2, 26); // 26ms
	SET_MASK(IELMR7, Int_ET2Intr);
	ISR7 = Int_ET2Intr;
	/* i2c timeout timer */
	// SET_MASK(IER7, Int_ET2Intr);
}

void I2CDis_ExTime_TimeOut_26ms(void)
{
	Disable_External_Timer_x(ExternalTimer_2);
}

BYTE ChkI2C_ExTime_TimeOut(void)
{
	if ((ISR7 & Int_ET2Intr) == Int_ET2Intr)
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}

	return FALSE;
}

void I2CReset_ExTime_TimeOut_26ms(void)
{
	/* Reset 26ms time-out */
	ETWCTRL |= ET2RST; // ExternalTimer_2
	// Hank 20201201 +
	//Delay10us(10);
	WNCKR = 0x00; /* Delay 15.26 us */
	// Hank 20201201 -
}

/**
 * ****************************************************************************
 * I2C channel init
 *
 * @return
 *
 * @parameter
 * p_channel, 0, 1, or 2
 * b_400K, >0 i2c channel is 400k. 0, 100k
 *
 * ****************************************************************************
 */
void i2c_drv_init(BYTE p_channel, BOOL b_400K)
{
	//
	// 100K
	//
	// SMB4P7USL = 0x28;
	// SMB4P0USH = 0x25;
	// //SMB300NS = 0x03;
	// SMB250NS = 0x02;
	// SMB25MS = 0x19;
	// SMB45P3USL = 0xA5;
	// //SMBS4P3USH = 0x01;
	// SMB4P7A4P0H = 0x00;
	switch (p_channel)
	{
	case I2C_A:
		HOCTL2_A = HOCTL2_SMD_TO_EN+HOCTL2_SMHEN;
		HOCTL_A = HOCTL_KILL+HOCTL_INTREN;
		HOCTL_A = HOCTL_INTREN;
		HOSTA_A = CnstHOSTA_WClear_Reg;
		SCLKTS_A = 0x00;

		if (b_400K)
		{
			SCLKTS_SCLKS_400KHz(SCLKTS_A);
		}
		else
		{
			SCLKTS_SCLKS_100KHz(SCLKTS_A);
		}

		*asResetSMBusS[I2C_A].SMBusPin0 = ALT;
		*asResetSMBusS[I2C_A].SMBusPin1 = ALT;
		break;

	case I2C_B:
		HOCTL2_B = HOCTL2_SMD_TO_EN+HOCTL2_SMHEN;
		HOCTL_B = HOCTL_KILL+HOCTL_INTREN;
		HOCTL_B = HOCTL_INTREN;
		HOSTA_B = CnstHOSTA_WClear_Reg;
		SCLKTS_B = 0x00;

		if (b_400K)
		{
			SCLKTS_SCLKS_400KHz(SCLKTS_B);
		}
		else
		{
			SCLKTS_SCLKS_100KHz(SCLKTS_B);
		}

		*asResetSMBusS[I2C_B].SMBusPin0 = ALT;
		*asResetSMBusS[I2C_B].SMBusPin1 = ALT;
		break;

	case I2C_C:
		HOCTL2_C = HOCTL2_SMD_TO_EN+HOCTL2_SMHEN;
		HOCTL_C = HOCTL_KILL+HOCTL_INTREN;
		HOCTL_C = HOCTL_INTREN;
		HOSTA_C = CnstHOSTA_WClear_Reg;
		SCLKTS_C = 0x00;

		if (b_400K)
		{
			SCLKTS_SCLKS_400KHz(SCLKTS_C);
		}
		else
		{
			SCLKTS_SCLKS_100KHz(SCLKTS_C);
		}

		*asResetSMBusS[I2C_C].SMBusPin0 = ALT;
		*asResetSMBusS[I2C_C].SMBusPin1 = ALT;
		break;

	case I2C_D:
		HOCTL2_D = HOCTL2_SMD_TO_EN+HOCTL2_SMHEN;
		HOCTL_D = HOCTL_KILL+HOCTL_INTREN;;
		HOCTL_D = HOCTL_INTREN;;
		HOSTA_D = CnstHOSTA_WClear_Reg;
		SCLKTS_D = 0x00;

		if (b_400K)
		{
			SCLKTS_SCLKS_400KHz(SCLKTS_D);
		}
		else
		{
			SCLKTS_SCLKS_100KHz(SCLKTS_D);
		}

		*asResetSMBusS[I2C_D].SMBusPin0 = ALT;
		*asResetSMBusS[I2C_D].SMBusPin1 = ALT;
		break;
	}
}

/**
 * ****************************************************************************
 * I2C-compatible read command
 *
 * @return
 * 0, fail
 * 1, OK
 *
 * @parameter
 * p_channel, i2c channel selection        0 ~ 3
 * p_address, device address with r/w bit
 * p_length, read length
 * *p_data_buffer, data buffer address
 * P_first_word_is_read_length
 *
 * ****************************************************************************
 */
// Hank 20201201 +
BYTE I2C_Read(BYTE p_channel, BYTE p_address, WORD p_length,
			  BYTE *p_data_buffer, BYTE P_first_word_is_read_length)
{
	BYTE status;
	BYTE ack;
	BYTE l_read_length[2];
	BYTE l_read_length_index;
	/* pre-set fail. */
	ack = FALSE;

	if (P_first_word_is_read_length)
	{
		l_read_length_index = 0x02;
	}

	/* illegal parameter */
	if (p_length == 0x00)
	{
		ack = FALSE;
	}
	else
	{
		/* to check interface can be used or not */
		if (CheckSMBusInterfaceCanbeUse(p_channel, SMBus_AccessType_Fucn) ==
				SMBus_CanNotUse)
		{
			/* SMBus interface can't be used. */
			ack = FALSE;
		}
		else
		{
			/* I2C enable */
			*asResetSMBusS[p_channel].SMBusCTL2 = 0x13;
			/* block read address */
			*asSMBus[p_channel].SMBusADR = (p_address | TRASLA_Read);

			/* only read one byte */
			if (p_length == 0x01)
			{
				/* i2c read, Set last byte flag ,Start transaction */
				HOCTL_SMC_Extend(*asSMBus[p_channel].SMBusCTL)|HOCTL_SRT|HOCTL_LABY;
			}
			else
			{
				/* i2c read, Start transaction */
				HOCTL_SMC_Extend(*asSMBus[p_channel].SMBusCTL)|HOCTL_SRT;
			}

			/* To enable 26ms time-out timer */
			Enable_ETimer_T(26);

			while (1)
			{
				if (Check_ETimer_T_Overflow() == ExTimerNoOverflow)
				{
					/* Read SMBus Host Status */
					status = *asSMBus[p_channel].SMBusSTA;

					/* any status bit */
					if (IS_MASK_SET(status,
									(HOSTA_BDS + HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
									 HOSTA_NACK + HOSTA_TMOE + HOSTA_FINTR)))
					{
						/* any error bit */
						if (IS_MASK_SET(status, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
												 HOSTA_NACK + HOSTA_TMOE)))
						{
							/* bus fail or error */
							if (IS_MASK_SET(status, (HOSTA_BSER + HOSTA_FAIL)))
							{
								ResetSMBus(p_channel);
							}

							break;
						}
						/* Byte Done or finish Status bit is set */
						else
						{
							if (IS_MASK_SET(status, HOSTA_BDS))
							{
								/* read data */
								if (p_length)
								{
									*p_data_buffer = *asSMBus[p_channel].SMBusBData;
									p_data_buffer++;
									p_length--;

									if (P_first_word_is_read_length)
									{
										if (l_read_length_index)
										{
											l_read_length_index--;
											l_read_length[l_read_length_index] = *(p_data_buffer - 1);

											if (l_read_length_index == 0)
											{
												p_length = l_read_length[1] + (l_read_length[0] * 256);

												if (p_length > 2)
												{
													p_length -= 2;
												}
											}
										}
									}
								}

								/* next cycle is last byte */
								if (p_length == 0x01)
								{
									/* set last byte flag */
									SET_MASK(*asSMBus[p_channel].SMBusCTL, HOCTL_LABY);
								}

								/* clear status bits for next byte */
								*asSMBus[p_channel].SMBusSTA = CnstHOSTA_WClear_STA;
								/* reset timer */
								Enable_ETimer_T(26);
							}
							/* finish */
							else
							{
								if (p_length == 0)
								{
									/* i2c read success */
									ack = TRUE;
								}

								break;
							}
						}
					}
				}
				else
				{
					/* 26ms time-out and no any status bit is set. */
					ResetSMBus(p_channel);
					break;
				}
			}

			/* disable I2C mode */
			*asResetSMBusS[p_channel].SMBusCTL2 = 0x11;
			/* w/c status */
			*asSMBus[p_channel].SMBusSTA = CnstHOSTA_WClear_Reg;
			/* timer  stop */
			Stop_ETimer_T();
		}
	}

	return (ack);
}
// Hank 20201201 -
/**
 * ****************************************************************************
 * I2C-compatible write command
 *
 * @return
 * 0, fail
 * 1, OK
 *
 * @parameter
 * p_channel, i2c channel selection        0 ~ 3
 * p_address, device address with r/w bit
 * p_length, write length
 * *p_data_buffer, data buffer address
 *
 * ****************************************************************************
 */
// Hank 20201201 +
BYTE I2C_Write(BYTE p_channel, BYTE p_address, BYTE p_length,
			   BYTE *p_data_buffer)
{
	BYTE status;
	BYTE ack;
	/* pre-set fail. */
	ack = FALSE;

	/* illegal parameter */
	if (p_length == 0x00)
	{
		ack = FALSE;
	}
	else
	{
		/* to check interface can be used or not */
		if (CheckSMBusInterfaceCanbeUse(p_channel, SMBus_AccessType_Fucn) ==
				SMBus_CanNotUse)
		{
			/* SMBus interface can't be used. */
			ack = FALSE;
		}
		else
		{
			/* I2C enable */
			*asResetSMBusS[p_channel].SMBusCTL2 = 0x13;
			/* device address */
			*asSMBus[p_channel].SMBusADR = p_address;
			/* first byte */
			*asSMBus[p_channel].SMBusBData = *p_data_buffer;
			/* Start transaction */
			HOCTL_SMC_Extend(*asSMBus[p_channel].SMBusCTL)|HOCTL_SRT;
			/* To enable 26ms time-out timer */
			Enable_ETimer_T(26);

			while (1)
			{
				if (Check_ETimer_T_Overflow() == ExTimerNoOverflow)
				{
					/* Read SMBus Host Status */
					status = *asSMBus[p_channel].SMBusSTA;

					/* any status bit */
					if (IS_MASK_SET(status,
									(HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL + HOSTA_NACK +
									 HOSTA_TMOE + HOSTA_BDS + HOSTA_FINTR)))
					{
						/* any error bit */
						if (IS_MASK_SET(status, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
												 HOSTA_NACK + HOSTA_TMOE)))
						{
							/* bus fail or error */
							if (IS_MASK_SET(status, (HOSTA_BSER + HOSTA_FAIL)))
							{
								ResetSMBus(p_channel);
							}

							ack = FALSE;
							break;
						}
						/* Finish or Byte Done bit is set. */
						else
						{
							/* finish bit */
							if (IS_MASK_SET(status, HOSTA_FINTR))
							{
								if (p_length == 0)
								{
									/* i2c write success */
									ack = TRUE;
								}

								break;
							}
							/* Byte Done */
							else
							{
								if (p_length)
								{
									p_length--;

									if (p_length)
									{
										/* to send next byte */
										p_data_buffer++;
										*asSMBus[p_channel].SMBusBData = *p_data_buffer;
									}
									else
									{
										/* i2c write success and wait finish bit */
										/* disable I2C mode */
										*asResetSMBusS[p_channel].SMBusCTL2 = 0x11;
									}

									*asSMBus[p_channel].SMBusSTA = CnstHOSTA_WClear_STA;
								}

								/* reset timer */
								Enable_ETimer_T(26);
							}
						}
					}
				}
				else
				{
					/* 26ms time-out and no any status bit is set. */
					ResetSMBus(p_channel);
					break;
				}
			}

			/* disable I2C mode */
			*asResetSMBusS[p_channel].SMBusCTL2 = 0x11;
			/* w/c status */
			*asSMBus[p_channel].SMBusSTA = CnstHOSTA_WClear_Reg;
			/* timer  stop */
			Stop_ETimer_T();
		}
	}

	return (ack);
}
// Hank 20201201 -
/**
 * ****************************************************************************
 * I2C-compatible write to read command
 *
 * @return
 * 0, fail
 * 1, OK
 *
 * @parameter
 * p_channel, i2c channel selection        0 ~ 3
 * p_address, device addres
 * p_wlength, write length
 * *p_wdata_buffer, data buffer address for write
 * p_rlength, read length
 * *p_rdata_buffer, data buffer address for read
 *
 * ****************************************************************************
 */
// Hank 20201201 +
BYTE I2C_Write_to_Read(BYTE p_channel, BYTE p_address, BYTE p_wlength,
					   BYTE *p_wdata_buffer, WORD p_rlength,
					   BYTE *p_rdata_buffer, BYTE P_first_word_is_read_length)
{
	BYTE status;
	BYTE ack;
	BYTE l_read_length[2];
	BYTE l_read_length_index;

	if (P_first_word_is_read_length)
	{
		l_read_length_index = 0x02;
	}

	/* pre-set fail. */
	ack = FALSE;

	/* illegal parameter */
	if (p_wlength == 0x00)
	{
		ack = FALSE;
	}
	else
	{
		/* to check interface can be used or not */
		if (CheckSMBusInterfaceCanbeUse(p_channel, SMBus_AccessType_Fucn) ==
				SMBus_CanNotUse)
		{
			/* SMBus interface can't be used. */
			ack = FALSE;
		}
		else
		{
			/* I2C enable */
			*asResetSMBusS[p_channel].SMBusCTL2 = 0x13;
			/* device address (write) */
			*asSMBus[p_channel].SMBusADR = (p_address & TRASLA_Write);
			/* first byte */
			*asSMBus[p_channel].SMBusBData = *p_wdata_buffer;
			/* Start transaction */
			HOCTL_SMC_Extend(*asSMBus[p_channel].SMBusCTL)|HOCTL_SRT;
			/* To enable 26ms time-out timer */
			Enable_ETimer_T(26);

			while (1)
			{
				if (Check_ETimer_T_Overflow() == ExTimerNoOverflow)
				{
					/* Read SMBus Host Status */
					status = *asSMBus[p_channel].SMBusSTA;

					/* any status bit */
					if (IS_MASK_SET(status, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
											 HOSTA_NACK + HOSTA_TMOE + HOSTA_BDS)))
					{
						/* any error bit */
						if (IS_MASK_SET(status, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
												 HOSTA_NACK + HOSTA_TMOE)))
						{
							/* bus fail or error */
							if (IS_MASK_SET(status, (HOSTA_BSER + HOSTA_FAIL)))
							{
								ResetSMBus(p_channel);
							}

							ack = FALSE;
							break;
						}
						/* Byte Done or finish bit is set. */
						else
						{
							/* finish bit */
							if (IS_MASK_SET(status, HOSTA_FINTR))
							{
								/* disable timer */
								Stop_ETimer_T();
								/* i2c write success */
								ack = FALSE;
							}
							else
							{
								if (p_wlength)
								{
									p_wlength--;

									if (p_wlength != 0x00)
									{
										/* to send next byte */
										p_wdata_buffer++;
										*asSMBus[p_channel].SMBusBData = *p_wdata_buffer;
										/* clear status bits for next byte */
										*asSMBus[p_channel].SMBusSTA = CnstHOSTA_WClear_STA;
									}
									/* change direction. */
									else
									{
										/* to set I2C_SW_EN and I2C_SW_WAIT */
										*asResetSMBusS[p_channel].SMBusCTL2 |= (BIT2 + BIT3);
										/* clear status bits */
										*asSMBus[p_channel].SMBusSTA = CnstHOSTA_WClear_STA;

										if (p_rlength == 0x01)
										{
											/* set last byte flag */
											SET_MASK(*asSMBus[p_channel].SMBusCTL, HOCTL_LABY);
										}

										/* to clear I2C_SW_WAIT */
										*asResetSMBusS[p_channel].SMBusCTL2 &= ~(BIT2);
										ack = TRUE;
										break;
									}

									/* reset timer  */
									Enable_ETimer_T(26);
								}
							}
						}
					}
				}
				else
				{
					/* 26ms time-out and no any status bit is set. */
					ResetSMBus(p_channel);
					break;
				}
			}

			if (ack == TRUE)
			{
				/* pre-set fail. */
				ack = FALSE;
				/* reset timer  */
				Enable_ETimer_T(26);

				while (1)
				{
					if (Check_ETimer_T_Overflow() == ExTimerNoOverflow)
					{
						/* Read SMBus Host Status */
						status = *asSMBus[p_channel].SMBusSTA;

						/* any status bit */
						if (IS_MASK_SET(status,
										(HOSTA_BDS + HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
										 HOSTA_NACK + HOSTA_TMOE + HOSTA_FINTR)))
						{
							/* any error bit */
							if (IS_MASK_SET(status, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
													 HOSTA_NACK + HOSTA_TMOE)))
							{
								/* bus fail or error */
								if (IS_MASK_SET(status, (HOSTA_BSER + HOSTA_FAIL)))
								{
									ResetSMBus(p_channel);
								}

								break;
							}
							/* Only Byte Done Status bit is set (successful) */
							else
							{
								if (IS_MASK_SET(status, HOSTA_BDS))
								{
									/* read data */
									if (p_rlength)
									{
										*p_rdata_buffer = *asSMBus[p_channel].SMBusBData;
										p_rdata_buffer++;
										p_rlength--;

										if (P_first_word_is_read_length)
										{
											if (l_read_length_index)
											{
												l_read_length_index--;
												l_read_length[l_read_length_index] =
													*(p_rdata_buffer - 1);

												if (l_read_length_index == 0)
												{
													p_rlength =
														l_read_length[1] + (l_read_length[0] * 256);

													if (p_rlength > 2)
													{
														p_rlength -= 2;
													}
												}
											}
										}
									}

									/* next cycle is last byte */
									if (p_rlength == 0x01)
									{
										/* set last byte flag */
										SET_MASK(*asSMBus[p_channel].SMBusCTL, HOCTL_LABY);
									}

									/* clear status bits for next byte */
									*asSMBus[p_channel].SMBusSTA = CnstHOSTA_WClear_STA;
									/* reset timer */
									Enable_ETimer_T(26);
								}
								/* finish */
								else
								{
									if (p_rlength == 0)
									{
										/* i2c write success */
										ack = TRUE;
									}

									break;
								}
							}
						}
					}
					else
					{
						/* 26ms time-out and no any status bit is set. */
						ResetSMBus(p_channel);
						break;
					}
				}
			}

			/* w/c status */
			*asSMBus[p_channel].SMBusSTA =CnstHOSTA_WClear_Reg;
			/* disable I2C mode */
			*asResetSMBusS[p_channel].SMBusCTL2 = 0x11;
			/* timer stop */
			Stop_ETimer_T();
		}
	}

	return (ack);
}
// Hank 20201201 -

#ifdef DEF_INPUT_REPORT_FIFO_MODE
/**
 * ****************************************************************************
 * I2C-compatible read command FIFO mode
 *
 * @return
 * 0, fail
 * 1, OK
 *
 * @parameter
 * p_channel, i2c channel selection        0 ~ 3
 * p_address, device address with r bit
 * p_length, read length
 * *p_data_buffer, data buffer address
 *
 * @note, support 32 bytes only.
 *
 * ****************************************************************************
 */
BYTE i2c_read_fifo_mode(BYTE p_channel, BYTE p_address, BYTE p_length,
						BYTE *p_data_buffer)
{
	BYTE ack;
	/* pre-set fail */
	ack = FALSE;

	if (p_channel == I2C_A)
	{
		/* read channel a */
		ack = i2c_read_fifo_mode_channel_a(p_address, p_length, p_data_buffer);
	}
	else if (p_channel == I2C_B)
	{
		/* read channel b */
		ack = i2c_read_fifo_mode_channel_b(p_address, p_length, p_data_buffer);
	}
	else if (p_channel == I2C_C)
	{
		/* read channel c */
		ack = i2c_read_fifo_mode_channel_c(p_address, p_length, p_data_buffer);
	}
	else if (p_channel == I2C_D)
	{
		/* read channel d */
		ack = i2c_read_fifo_mode_channel_d(p_address, p_length, p_data_buffer);
	}

	/* return result */
	return (ack);
}

/**
 * ****************************************************************************
 * I2C-compatible read command FIFO mode for channel A
 *
 * @return
 * 0, fail
 * 1, OK
 *
 * @parameter
 * p_address, device address with r bit
 * p_length, read length
 * *p_data_buffer, data buffer address
 *
 * @note, support 32 bytes only.
 *
 * ****************************************************************************
 */
#pragma ot(8, speed)
BYTE i2c_read_fifo_mode_channel_a(BYTE p_address, BYTE p_length,
								  BYTE *p_data_buffer)
{
	BYTE ack;
	BYTE l_read_length_index;
	/* pre-set fail. */
	ack = FALSE;

	/* illegal parameter */
	if (p_length == 0x00)
	{
		ack = FALSE;
	}
	else
	{
		/* to check interface can be used or not */
		if (CheckSMBusInterfaceCanbeUse(I2C_A, SMBus_AccessType_Fucn) ==
				SMBus_CanNotUse)
		{
			/* SMBus interface can't be used. */
			ack = FALSE;
		}
		else
		{
			/* maximum 32 byte */
			if (p_length > 32)
			{
				p_length = 32;
			}

			/* I2C, timeout, and smbus host enable */
			HOCTL2_A = HOCTL2_SMD_TO_EN+HOCTL2_I2C_EN+HOCTL2_SMHEN;
			/* enable fifo mode */
			SET_MASK(SMBFFCTRL1, SMBFFCTRL1_FF1EN);
			/* set byte count */
			D0REG_A = p_length;
			/* set address */
			TRASLA_A = (p_address | TRASLA_Read);
			/* i2c read, Start transaction, no interrupt */
			HOCTL_SMC_Extend(HOCTL_A)|HOCTL_SRT;
			/* To enable 26ms time-out timer */
			// Hank 20201201 +
			Enable_ETimer_T(26);
			// Hank 20201201 -
			/* pre-set read index equal to 0 */
			l_read_length_index = 0x00;

			// Hank 20201201 +
			/* no time out */
			while (1)
			{
				if (Check_ETimer_T_Overflow() == ExTimerNoOverflow)
				{
					/* any status bit */
					if (IS_MASK_SET(HOSTA_A, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
											  HOSTA_NACK + HOSTA_TMOE + HOSTA_FINTR)))
					{
						/* any error bit */
						if (IS_MASK_SET(HOSTA_A, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
												  HOSTA_NACK + HOSTA_TMOE)))
						{
							/* bus fail or error */
							if (IS_MASK_SET(HOSTA_A, (HOSTA_BSER + HOSTA_FAIL)))
							{
								ResetSMBus(I2C_A);
							}

							break;
						}
						/* finish Status bit is set */
						else
						{
							/* data ready and reading from fifo */
							if ((SMBFFSTS1 & SMBFFSTS_ByteCount_Mask) == p_length)
							{
								/* data ready and reading from fifo */
								for (; l_read_length_index < p_length; l_read_length_index++)
								{
									/* get data from fifo */
									*p_data_buffer = HOBDB_A;
									/* buffer index ++ */
									p_data_buffer++;
								}

								ack = TRUE;
							}
							else
							{
								ack = FALSE;
							}

							break;
						}
					}
				}
				else
				{
					/* 26ms time-out and no any status bit is set. */
					ResetSMBus(I2C_A);
					break;
				}
			}

			// Hank 20201201 -
			/* disable I2C mode */
			HOCTL2_A = HOCTL2_SMD_TO_EN+HOCTL2_SMHEN;
			/* disable fifo mode */
			CLEAR_MASK(SMBFFCTRL1, SMBFFCTRL1_FF1EN);
			/* w/c status */
			HOSTA_A = CnstHOSTA_WClear_Reg;
			/* timer 1 stop */
			// Hank 20201201 +
			Stop_ETimer_T();
			// Hank 20201201 -
		}
	}

	return (ack);
}

/**
 * ****************************************************************************
 * I2C-compatible read command FIFO mode for channel B
 *
 * @return
 * 0, fail
 * 1, OK
 *
 * @parameter
 * p_address, device address with r bit
 * p_length, read length
 * *p_data_buffer, data buffer address
 *
 * @note, support 32 bytes only.
 *
 * ****************************************************************************
 */
#pragma ot(8, speed)
BYTE i2c_read_fifo_mode_channel_b(BYTE p_address, BYTE p_length,
								  BYTE *p_data_buffer)
{
	BYTE ack;
	BYTE l_read_length_index;
	/* pre-set fail. */
	ack = FALSE;

	/* illegal parameter */
	if (p_length == 0x00)
	{
		ack = FALSE;
	}
	else
	{
		/* to check interface can be used or not */
		if (CheckSMBusInterfaceCanbeUse(I2C_B, SMBus_AccessType_Fucn) ==
				SMBus_CanNotUse)
		{
			/* SMBus interface can't be used. */
			ack = FALSE;
		}
		else
		{
			/* maximum 32 byte */
			if (p_length > 32)
			{
				p_length = 32;
			}

			/* I2C, timeout, and smbus host enable */
			HOCTL2_B = HOCTL2_SMD_TO_EN+HOCTL2_I2C_EN+HOCTL2_SMHEN;
			/* enable fifo mode */
			SET_MASK(SMBFFCTRL2, SMBFFCTRL2_FFEN2);
			/* set byte count */
			D0REG_B = p_length;
			/* set address */
			TRASLA_B = (p_address | TRASLA_Read);
			/* i2c read, Start transaction, no interrupt */
			HOCTL_SMC_Extend(HOCTL_B)|HOCTL_SRT;
			// Hank 20201201 +
			Enable_ETimer_T(26);
			// Hank 20201201 -
			/* pre-set read index equal to 0 */
			l_read_length_index = 0x00;

			// Hank 20201201 +
			/* no time out */
			while (1)
			{
				if (Check_ETimer_T_Overflow() == ExTimerNoOverflow)
				{
					/* any status bit */
					if (IS_MASK_SET(HOSTA_B, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
											  HOSTA_NACK + HOSTA_TMOE + HOSTA_FINTR)))
					{
						/* any error bit */
						if (IS_MASK_SET(HOSTA_B, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
												  HOSTA_NACK + HOSTA_TMOE)))
						{
							/* bus fail or error */
							if (IS_MASK_SET(HOSTA_B, (HOSTA_BSER + HOSTA_FAIL)))
							{
								ResetSMBus(I2C_B);
							}

							break;
						}
						/* finish Status bit is set */
						else
						{
							/* data ready and reading from fifo */
							if ((SMBFFSTS2 & SMBFFSTS_ByteCount_Mask) == p_length)
							{
								for (; l_read_length_index < p_length; l_read_length_index++)
								{
									/* get data from fifo */
									*p_data_buffer = HOBDB_B;
									/* buffer index ++ */
									p_data_buffer++;
								}

								ack = TRUE;
							}
							else
							{
								ack = FALSE;
							}

							break;
						}
					}
				}
				else
				{
					/* 26ms time-out and no any status bit is set. */
					ResetSMBus(I2C_B);
					break;
				}
			}

			// Hank 20201201 -
			/* disable I2C mode */
			HOCTL2_B = HOCTL2_SMD_TO_EN+HOCTL2_SMHEN;
			/* disable fifo mode */
			CLEAR_MASK(SMBFFCTRL2, SMBFFCTRL2_FFEN2);
			/* w/c status */
			HOSTA_B = CnstHOSTA_WClear_Reg;
			/* timer 1 stop */
			// Hank 20201201 +
			Stop_ETimer_T();
			// Hank 20201201 -
		}
	}

	return (ack);
}

/**
 * ****************************************************************************
 * I2C-compatible read command FIFO mode for channel C
 *
 * @return
 * 0, fail
 * 1, OK
 *
 * @parameter
 * p_address, device address with r bit
 * p_length, read length
 * *p_data_buffer, data buffer address
 *
 * @note, support 32 bytes only.
 *
 * ****************************************************************************
 */
BYTE i2c_read_fifo_mode_channel_c(BYTE p_address, BYTE p_length,
								  BYTE *p_data_buffer)
{
	BYTE ack;
	BYTE l_read_length_index;
	/* pre-set fail. */
	ack = FALSE;

	/* illegal parameter */
	if (p_length == 0x00)
	{
		ack = FALSE;
	}
	else
	{
		/* to check interface can be used or not */
		if (CheckSMBusInterfaceCanbeUse(I2C_C, SMBus_AccessType_Fucn) ==
				SMBus_CanNotUse)
		{
			/* SMBus interface can't be used. */
			ack = FALSE;
		}
		else
		{
			/* maximum 32 byte */
			if (p_length > 32)
			{
				p_length = 32;
			}

			/* I2C, timeout, and smbus host enable */
			HOCTL2_C = HOCTL2_SMD_TO_EN+HOCTL2_I2C_EN+HOCTL2_SMHEN;
			/* enable fifo mode */
			//SET_MASK(SMBFFCTRL2, BIT3 + BIT0);
			SMBFFCTRL2_Design_C()|SMBFFCTRL2_FFEN2;
			/* set byte count */
			D0REG_C = p_length;
			/* set address */
			TRASLA_C = (p_address | TRASLA_Read);
			/* i2c read, Start transaction, no interrupt */
			HOCTL_SMC_Extend(HOCTL_C)|HOCTL_SRT;
			// Hank 20201201 +
			Enable_ETimer_T(26);
			// Hank 20201201 -
			/* pre-set read index equal to 0 */
			l_read_length_index = 0x00;

			// Hank 20201201 +
			/* no time out */
			while (1)
			{
				if (Check_ETimer_T_Overflow() == ExTimerNoOverflow)
				{
					/* any status bit */
					if (IS_MASK_SET(HOSTA_C, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
											  HOSTA_NACK + HOSTA_TMOE + HOSTA_FINTR)))
					{
						/* any error bit */
						if (IS_MASK_SET(HOSTA_C, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
												  HOSTA_NACK + HOSTA_TMOE)))
						{
							/* bus fail or error */
							if (IS_MASK_SET(HOSTA_C, (HOSTA_BSER + HOSTA_FAIL)))
							{
								ResetSMBus(I2C_C);
							}

							break;
						}
						/* finish Status bit is set */
						else
						{
							/* data ready and reading from fifo */
							if ((SMBFFSTS2 & SMBFFSTS_ByteCount_Mask) == p_length)
							{
								/* data ready and reading from fifo */
								for (; l_read_length_index < p_length; l_read_length_index++)
								{
									/* get data from fifo */
									*p_data_buffer = HOBDB_C;
									/* buffer index ++ */
									p_data_buffer++;
								}

								ack = TRUE;
							}
							else
							{
								ack = FALSE;
							}

							break;
						}
					}
				}
				else
				{
					/* 26ms time-out and no any status bit is set. */
					ResetSMBus(I2C_C);
					break;
				}
			}

			// Hank 20201201 -
			/* disable I2C mode */
			HOCTL2_C = HOCTL2_SMD_TO_EN+HOCTL2_SMHEN;
			/* disable fifo mode */
			SMBFFCTRL2 &= ~(SMBFFCTRL2_FFEN2);
			/* w/c status */
			HOSTA_C = CnstHOSTA_WClear_Reg;
			/* timer 1 stop */
			// Hank 20201201 +
			Stop_ETimer_T();
			// Hank 20201201 -
		}
	}

	return (ack);
}

/**
 * ****************************************************************************
 * I2C-compatible read command FIFO mode for channel D
 *
 * @return
 * 0, fail
 * 1, OK
 *
 * @parameter
 * p_address, device address with r bit
 * p_length, read length
 * *p_data_buffer, data buffer address
 *
 * @note, support 32 bytes only.
 *
 * ****************************************************************************
 */
BYTE i2c_read_fifo_mode_channel_d(BYTE p_address, BYTE p_length,
								  BYTE *p_data_buffer)
{
	BYTE ack;
	BYTE l_read_length_index;
	/* pre-set fail. */
	ack = FALSE;

	/* illegal parameter */
	if (p_length == 0x00)
	{
		ack = FALSE;
	}
	else
	{
		/* to check interface can be used or not */
		if (CheckSMBusInterfaceCanbeUse(I2C_D, SMBus_AccessType_Fucn) ==
				SMBus_CanNotUse)
		{
			/* SMBus interface can't be used. */
			ack = FALSE;
		}
		else
		{
			/* maximum 32 byte */
			if (p_length > 32)
			{
				p_length = 32;
			}

			/* I2C, timeout, and smbus host enable */
			HOCTL2_D = HOCTL2_SMD_TO_EN+HOCTL2_I2C_EN+HOCTL2_SMHEN;
			/* enable fifo mode */
			SMBFFCTRL2_Design_D()|SMBFFCTRL2_FFEN2;
			/* set byte count */
			D0REG_D = p_length;
			/* set address */
			TRASLA_D = (p_address | TRASLA_Read);
			/* i2c read, Start transaction, no interrupt */
			HOCTL_SMC_Extend(HOCTL_D)|HOCTL_SRT;
			// Hank 20201201 +
			Enable_ETimer_T(26);
			// Hank 20201201 -
			/* pre-set read index equal to 0 */
			l_read_length_index = 0x00;

			// Hank 20201201 +
			/* no time out */
			while (1)
			{
				/* no time out */
				if (Check_ETimer_T_Overflow() == ExTimerNoOverflow)
				{
					/* any status bit */
					if (IS_MASK_SET(HOSTA_D, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
											  HOSTA_NACK + HOSTA_TMOE + HOSTA_FINTR)))
					{
						/* any error bit */
						if (IS_MASK_SET(HOSTA_D, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
												  HOSTA_NACK + HOSTA_TMOE)))
						{
							/* bus fail or error */
							if (IS_MASK_SET(HOSTA_D, (HOSTA_BSER + HOSTA_FAIL)))
							{
								ResetSMBus(I2C_D);
							}

							break;
						}
						/* finish Status bit is set */
						else
						{
							/* data ready and reading from fifo */
							if ((SMBFFSTS2 & SMBFFSTS_ByteCount_Mask) == p_length)
							{
								/* data ready and reading from fifo */
								for (; l_read_length_index < p_length; l_read_length_index++)
								{
									/* get data from fifo */
									*p_data_buffer = HOBDB_D;
									/* buffer index ++ */
									p_data_buffer++;
								}

								ack = TRUE;
							}
							else
							{
								ack = FALSE;
							}

							break;
						}
					}
				}
				else
				{
					/* 26ms time-out and no any status bit is set. */
					ResetSMBus(I2C_D);
					break;
				}
			}

			// Hank 20201201 -
			/* disable I2C mode */
			HOCTL2_D = HOCTL2_SMD_TO_EN+HOCTL2_SMHEN;
			/* disable fifo mode */
			SMBFFCTRL2 &= ~(SMBFFCTRL2_FFEN2);
			/* w/c status */
			HOSTA_D = CnstHOSTA_WClear_Reg;
			/* timer 1 stop */
			// Hank 20201201 +
			Stop_ETimer_T();
			// Hank 20201201 -
		}
	}

	return (ack);
}
#endif /* DEF_INPUT_REPORT_FIFO_MODE */

// Hank 20170515 +
//----------------------------------------------------------------------------
// The function of I2C Write command (FIFO MODE) max write 255 bytes
//----------------------------------------------------------------------------
BYTE I2C_FIFO_Write(BYTE Channel, BYTE SlaveAddr, BYTE *Var, BYTE Bcnt)
{
	BYTE counter;
	BYTE status;
	BYTE resutl;
	BYTE FIFO_status;
	BYTE i = 0, cnt32 = 0;

	if (Bcnt == 0)
	{
		resutl = FALSE;
	}
	else
	{
		if (CheckSMBusInterfaceCanbeUse(Channel, SMBus_AccessType_Fucn) ==
				SMBus_CanNotUse)
		{
			// SMBus interface can't be used.
			resutl = FALSE;
			SMBSTS4ACPI = HOSTA_HOBY;
		}
		else
		{
			// Pre-set result is fail
			resutl = FALSE;
			// I2C Enable
			*asResetSMBusS[Channel].SMBusCTL2 |= BIT1;

			switch (Channel)
			{
			case I2C_A:
				// Enable SMBus channel A in FIFO mode
				SMBFFCTRL1 |= SMBFFCTRL1_FF1EN;
				// Disable FIFO 2
				SMBFFCTRL2 &= ~(SMBFFCTRL2_FFEN2);
				// Clear Byte done
				SMBFFCTRL1 |= SMBFFCTRL1_BLKDS1;
				break;

			case I2C_B:
				// Disable SMBus channel A in FIFO mode
				SMBFFCTRL1 &= ~(SMBFFCTRL1_FF1EN);
				// Switch FIFO to channel B
				SMBFFCTRL2_Design_B();
				// Enable FIFO 2
				SMBFFCTRL2 |= SMBFFCTRL2_FFEN2;
				// Clear Byte done
				SMBFFCTRL2 |= SMBFFCTRL2_BLKDS2;
				break;

			case I2C_C:
				// Disable SMBus channel A in FIFO mode
				SMBFFCTRL1 &= ~(SMBFFCTRL1_FF1EN);
				// Switch FIFO to channel C
				SMBFFCTRL2_Design_C();
				// Enable FIFO 2
				SMBFFCTRL2 |= SMBFFCTRL2_FFEN2;
				// Clear Byte done
				SMBFFCTRL2 |= SMBFFCTRL2_BLKDS2;
				break;

			case I2C_D:
				// Disable SMBus channel A in FIFO mode
				SMBFFCTRL1 &= ~(SMBFFCTRL1_FF1EN);
				// Switch FIFO to channel D
				SMBFFCTRL2_Design_D();
				// Enable FIFO 2
				SMBFFCTRL2 |= SMBFFCTRL2_FFEN2;
				// Clear Byte done
				SMBFFCTRL2 |= SMBFFCTRL2_BLKDS2;
				break;

			case I2C_E:
				// Disable SMBus channel A in FIFO mode
				SMBFFCTRL1 &= ~(SMBFFCTRL1_FF1EN);
				// Switch FIFO to channel D
				SMBFFCTRL2_Design_E();
				// Enable FIFO 2
				SMBFFCTRL2 |= SMBFFCTRL2_FFEN2;
				// Clear Byte done
				SMBFFCTRL2 |= SMBFFCTRL2_BLKDS2;
				break;

			case I2C_F:
				// Disable SMBus channel A in FIFO mode
				SMBFFCTRL1 &= ~(SMBFFCTRL1_FF1EN);
				// Switch FIFO to channel D
				SMBFFCTRL2_Design_F();
				// Enable FIFO 2
				SMBFFCTRL2 |= SMBFFCTRL2_FFEN2;
				// Clear Byte done
				SMBFFCTRL2 |= SMBFFCTRL2_BLKDS2;
				break;

			default:
				break;
			}

			// Set Address With R/W bit
			*asSMBus[Channel].SMBusADR = SlaveAddr & TRASLA_Write;
			*asSMBus[Channel].SMBusData0 = Bcnt;
			counter = Bcnt;

			if (counter <= 32)
			{
				for (i = 0; i < (counter - 1); i++)
				{
					*asSMBus[Channel].SMBusBData = *(Var + i);
				}
			}
			else
			{
				for (i = 0; i < 32; i++)
				{
					*asSMBus[Channel].SMBusBData = *(Var + i);
				}

				counter = counter - 32;
			}

			// Clear host status
			*asSMBus[Channel].SMBusSTA = CnstHOSTA_WClear_Reg;
			// Start transaction
			HOCTL_SMC_Extend(*asSMBus[Channel].SMBusCTL)|HOCTL_SRT;

			while (1)
			{
				// Check SMBus Host Status
				status = *asSMBus[Channel].SMBusSTA;

				if (IS_MASK_SET(status, (HOSTA_FINTR + HOSTA_DVER + HOSTA_BSER +
										 HOSTA_FAIL + HOSTA_NACK + HOSTA_TMOE)))
				{
					break;
				}

				if (Channel == I2C_A)
				{
					FIFO_status = SMBFFCTRL1;
				}
				else
				{
					FIFO_status = SMBFFCTRL2;
				}

				// Block Done Status
				if (IS_MASK_SET(FIFO_status, BIT(4)))
				{
					cnt32++;

					if (counter <= 32)
					{
						for (i = 0; i < counter; i++)
						{
							*asSMBus[Channel].SMBusBData = *(Var + (cnt32 * 32) - 1 + i);
						}
					}
					else
					{
						for (i = 0; i < 32; i++)
						{
							*asSMBus[Channel].SMBusBData = *(Var + (cnt32 * 32) - 1 + i);
						}

						counter = counter - 32;
					}

					if (Channel == I2C_A)
						// Clear Byte done
					{
						SMBFFCTRL1 |= SMBFFCTRL1_BLKDS1;
					}
					else
						// Clear Byte done
					{
						SMBFFCTRL2 |= SMBFFCTRL2_BLKDS2;
					}
				}
			}

			SMBSTS4ACPI = status;

			if (IS_MASK_SET(status, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
									 HOSTA_NACK + HOSTA_TMOE)))
			{
				if (IS_MASK_SET(status, (HOSTA_BSER + HOSTA_FAIL)))
				{
					ResetSMBus(Channel);
				}

				resutl = FALSE;
			}
			else
			{
				// Only Finish Interrupt bit set.
				resutl = TRUE;
			}

			// Clear host status
			*asSMBus[Channel].SMBusSTA = CnstHOSTA_WClear_Reg;

			if (Channel == I2C_A)
			{
				// Disable SMBus channel A in FIFO mode
				SMBFFCTRL1 &= ~(SMBFFCTRL1_FF1EN);
			}
			else
			{
				// Disable FIFO 2
				SMBFFCTRL2 &= ~(SMBFFCTRL2_FFEN2);
			}

			// I2C Disable
			*asResetSMBusS[Channel].SMBusCTL2 &= ~BIT1;
		}
	}

	return (resutl);
}

//----------------------------------------------------------------------------
// The function of I2C Read command (FIFO MODE) max read 255 bytes
//----------------------------------------------------------------------------
BYTE I2C_FIFO_Read(BYTE Channel, BYTE SlaveAddr, BYTE *Var, BYTE Bcnt)
{
	BYTE counter;
	BYTE status;
	BYTE resutl;
	BYTE FIFO_status;
	BYTE i = 0, cnt32 = 0;

	if (Bcnt == 0)
	{
		resutl = FALSE;
	}
	else
	{
		if (CheckSMBusInterfaceCanbeUse(Channel, SMBus_AccessType_Fucn) ==
				SMBus_CanNotUse)
		{
			// SMBus interface can't be used.
			resutl = FALSE;
			SMBSTS4ACPI = HOSTA_HOBY;
		}
		else
		{
			// Pre-set result is fail
			resutl = FALSE;
			// I2C Enable
			*asResetSMBusS[Channel].SMBusCTL2 |= BIT1;

			switch (Channel)
			{
			case I2C_A:
				// Enable SMBus channel A in FIFO mode
				SMBFFCTRL1 |= SMBFFCTRL1_FF1EN;
				// Disable FIFO 2
				SMBFFCTRL2 &= ~(SMBFFCTRL2_FFEN2);
				// Clear Byte done
				SMBFFCTRL1 |= SMBFFCTRL1_BLKDS1;
				break;

			case I2C_B:
				// Disable SMBus channel A in FIFO mode
				SMBFFCTRL1 &= ~(SMBFFCTRL1_FF1EN);
				// Switch FIFO to channel B
				SMBFFCTRL2_Design_B();
				// Enable FIFO 2
				SMBFFCTRL2 |= SMBFFCTRL2_FFEN2;
				// Clear Byte done
				SMBFFCTRL2 |= SMBFFCTRL2_BLKDS2;
				break;

			case I2C_C:
				// Disable SMBus channel A in FIFO mode
				SMBFFCTRL1 &= ~(SMBFFCTRL1_FF1EN);
				// Switch FIFO to channel C
				SMBFFCTRL2_Design_C();
				// Enable FIFO 2
				SMBFFCTRL2 |= SMBFFCTRL2_FFEN2;
				// Clear Byte done
				SMBFFCTRL2 |= SMBFFCTRL2_BLKDS2;
				break;

			case I2C_D:
				// Disable SMBus channel A in FIFO mode
				SMBFFCTRL1 &= ~(SMBFFCTRL1_FF1EN);
				// Switch FIFO to channel D
				SMBFFCTRL2_Design_D();
				// Enable FIFO 2
				SMBFFCTRL2 |= SMBFFCTRL2_FFEN2;
				// Clear Byte done
				SMBFFCTRL2 |= SMBFFCTRL2_BLKDS2;
				break;

			case I2C_E:
				// Disable SMBus channel A in FIFO mode
				SMBFFCTRL1 &= ~(SMBFFCTRL1_FF1EN);
				// Switch FIFO to channel D
				SMBFFCTRL2_Design_E();
				// Enable FIFO 2
				SMBFFCTRL2 |= SMBFFCTRL2_FFEN2;
				// Clear Byte done
				SMBFFCTRL2 |= SMBFFCTRL2_BLKDS2;
				break;

			case I2C_F:
				// Disable SMBus channel A in FIFO mode
				SMBFFCTRL1 &= ~(SMBFFCTRL1_FF1EN);
				// Switch FIFO to channel D
				SMBFFCTRL2_Design_F();
				// Enable FIFO 2
				SMBFFCTRL2 |= SMBFFCTRL2_FFEN2;
				// Clear Byte done
				SMBFFCTRL2 |= SMBFFCTRL2_BLKDS2;
				break;

			default:
				break;
			}

			// Read function
			// Set Address With R/W bit
			*asSMBus[Channel].SMBusADR = SlaveAddr | TRASLA_Read;
			*asSMBus[Channel].SMBusData0 = Bcnt;
			counter = Bcnt;
			// Clear host status
			*asSMBus[Channel].SMBusSTA = CnstHOSTA_WClear_Reg;
			// Start transaction
			HOCTL_SMC_Extend(*asSMBus[Channel].SMBusCTL)|HOCTL_SRT;

			while (1)
			{
				// Check SMBus Host Status
				status = *asSMBus[Channel].SMBusSTA;

				if (IS_MASK_SET(status, (HOSTA_FINTR + HOSTA_DVER + HOSTA_BSER +
										 HOSTA_FAIL + HOSTA_NACK + HOSTA_TMOE)))
				{
					// Read FIFO finish
					if (IS_MASK_SET(status, HOSTA_FINTR))
					{
						for (i = 0; i < counter; i++)
						{
							*(Var + (cnt32 * 32) + i) = *asSMBus[Channel].SMBusBData;
						}
					}

					break;
				}

				if (Channel == I2C_A)
				{
					FIFO_status = SMBFFCTRL1;
				}
				else
				{
					FIFO_status = SMBFFCTRL2;
				}

				// Block Done Status
				if (IS_MASK_SET(FIFO_status, BIT(4)))
				{
					for (i = 0; i < 32; i++)
					{
						*(Var + (cnt32 * 32) + i) = *asSMBus[Channel].SMBusBData;
					}

					counter = counter - 32;
					cnt32++;

					if (Channel == I2C_A)
						// Clear Byte done
					{
						SMBFFCTRL1 |= SMBFFCTRL1_BLKDS1;
					}
					else
						// Clear Byte done
					{
						SMBFFCTRL2 |= SMBFFCTRL2_BLKDS2;
					}
				}
			}

			SMBSTS4ACPI = status;

			if (IS_MASK_SET(status, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
									 HOSTA_NACK + HOSTA_TMOE)))
			{
				if (IS_MASK_SET(status, (HOSTA_BSER + HOSTA_FAIL)))
				{
					ResetSMBus(Channel);
				}

				resutl = FALSE;
			}
			else
			{
				// Only Finish Interrupt bit is set.
				resutl = TRUE;
			}

			// Clear host status
			*asSMBus[Channel].SMBusSTA = CnstHOSTA_WClear_Reg;

			if (Channel == I2C_A)
			{
				// Disable SMBus channel A in FIFO mode
				SMBFFCTRL1 &= ~(SMBFFCTRL1_FF1EN);
			}
			else
			{
				// Disable FIFO 2
				SMBFFCTRL2 &= ~(SMBFFCTRL2_FFEN2);
			}

			// I2C Disable
			*asResetSMBusS[Channel].SMBusCTL2 &= ~BIT1;
		}
	}

	return (resutl);
}

//----------------------------------------------------------------------------
// The function of I2C Write to Read
//----------------------------------------------------------------------------
BYTE I2C_FIFO_WtoR(BYTE Channel, BYTE SlaveAddr, BYTE *Wdata, BYTE WdCnt,
				   BYTE *Rdata, BYTE RdCnt)
{
	WORD counter;
	BYTE status;
	BYTE resutl;
	BYTE i = 0, cnt32 = 0;

	if ((WdCnt == 0) || (RdCnt == 0))
	{
		resutl = FALSE;
	}
	else
	{
		if (CheckSMBusInterfaceCanbeUse(Channel, SMBus_AccessType_Fucn) ==
				SMBus_CanNotUse)
		{
			// SMBus interface can't be used.
			resutl = FALSE;
			SMBSTS4ACPI = HOSTA_HOBY;
		}
		else
		{
			// Pre-set result is fail
			resutl = FALSE;
			// I2C Enable
			*asResetSMBusS[Channel].SMBusCTL2 |= BIT1;

			switch (Channel)
			{
			case I2C_A:
				// Enable SMBus channel A in FIFO mode
				SMBFFCTRL1 |= SMBFFCTRL1_FF1EN;
				// Disable FIFO 2
				SMBFFCTRL2 &= ~(SMBFFCTRL2_FFEN2);
				// Enabld Channel A I2C WtoR FIFO function + FIFO Interrupt
				I2CW2RF |= I2CW2RF_MAIF + I2CW2RF_MAIFI;
				break;

			case I2C_B:
				// Disable SMBus channel A in FIFO mode
				SMBFFCTRL1 &= ~(SMBFFCTRL1_FF1EN);
				// Switch FIFO to channel B
				SMBFFCTRL2_Design_B();
				// Enable FIFO 2
				SMBFFCTRL2 |= SMBFFCTRL2_FFEN2;
				// Enabld Channel B I2C WtoR FIFO function +  FIFO Interrupt
				I2CW2RF |= I2CW2RF_MBCDEFIF + I2CW2RF_MBIFI;
				break;

			case I2C_C:
				// Disable SMBus channel A in FIFO mode
				SMBFFCTRL1 &= ~(SMBFFCTRL1_FF1EN);
				// Switch FIFO to channel C
				SMBFFCTRL2_Design_C();
				// Enable FIFO 2
				SMBFFCTRL2 |= SMBFFCTRL2_FFEN2;
				// Enabld Channel C I2C WtoR FIFO function + FIFO Interrupt
				I2CW2RF |= I2CW2RF_MBCDEFIF + I2CW2RF_MCIFI;
				break;

			case I2C_D:
				// Disable SMBus channel A in FIFO mode
				SMBFFCTRL1 &= ~(SMBFFCTRL1_FF1EN);
				// Switch FIFO to channel D
				SMBFFCTRL2_Design_D();
				// Enable FIFO 2
				SMBFFCTRL2 |= SMBFFCTRL2_FFEN2;
				// Enabld Channel D I2C WtoR FIFO function + FIFO Interrupt
				I2CW2RF |= I2CW2RF_MBCDEFIF + I2CW2RF_MDIFI;
				break;

			default:
				break;
			}

			// Set Address With R/W bit
			*asSMBus[Channel].SMBusADR = SlaveAddr & TRASLA_Write;
			*asSMBus[Channel].SMBusData0 = WdCnt;
			counter = WdCnt;

			if (counter <= 32)
			{
				for (i = 0; i < (counter - 1); i++)
				{
					*asSMBus[Channel].SMBusBData = *(Wdata + i);
				}

				counter = 0;
			}
			else
			{
				for (i = 0; i < 32; i++)
				{
					*asSMBus[Channel].SMBusBData = *(Wdata + i);
				}

				counter = counter - 32;
			}

			// Clear I2C FIFO Block Done
			IWRFISTA |= BIT0 + BIT1 + BIT2 + BIT3;
			// Clear host status
			*asSMBus[Channel].SMBusSTA = CnstHOSTA_WClear_Reg;
			// Start transaction
			HOCTL_SMC_Extend(*asSMBus[Channel].SMBusCTL)|HOCTL_SRT;

			while (1)
			{
				// Check SMBus Host Status
				status = *asSMBus[Channel].SMBusSTA;

				if (IS_MASK_SET(status, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
										 HOSTA_NACK + HOSTA_TMOE)))
				{
					return resutl;
				}
				else
				{
					// Check I2C FIFO Block Done
					status = IWRFISTA & (0x01 << Channel);

					if (status)
					{
						if (counter != 0)
						{
							cnt32++;

							if (counter <= 32)
							{
								for (i = 0; i < counter; i++)
								{
									*asSMBus[Channel].SMBusBData =
										*(Wdata + (cnt32 * 32) - 1 + i);
								}

								counter = 0;
							}
							else
							{
								for (i = 0; i < 32; i++)
								{
									*asSMBus[Channel].SMBusBData =
										*(Wdata + (cnt32 * 32) - 1 + i);
								}

								counter = counter - 32;
							}

							// Clear I2C FIFO Block Done
							IWRFISTA |= 0x01 << Channel;
						}
						else
						{
							// Clear I2C FIFO Block Done
							IWRFISTA |= 0x01 << Channel;
							break;
						}
					}
				}
			}

			// I2C Switch Direction Enable
			*asResetSMBusS[Channel].SMBusCTL2 |= BIT3;
			// I2C Switch Direction Wait Enable
			*asResetSMBusS[Channel].SMBusCTL2 |= BIT2;
			// I2C Switch Direction Wait Disable
			*asResetSMBusS[Channel].SMBusCTL2 &= ~BIT2;
			*asSMBus[Channel].SMBusData0 = RdCnt;
			counter = RdCnt;
			// Clear I2C FIFO Block Done
			IWRFISTA |= BIT0 + BIT1 + BIT2 + BIT3;

			while (1)
			{
				// Check SMBus Host Status
				status = *asSMBus[Channel].SMBusSTA;

				if (IS_MASK_SET(status, (HOSTA_FINTR + HOSTA_DVER + HOSTA_BSER +
										 HOSTA_FAIL + HOSTA_NACK + HOSTA_TMOE)))
				{
					// Read FIFO finish
					if (IS_MASK_SET(status, HOSTA_FINTR))
					{
						for (i = 0; i < counter; i++)
						{
							*(Rdata + (cnt32 * 32) + i) = *asSMBus[Channel].SMBusBData;
						}
					}

					break;
				}
				else
				{
					// Check I2C FIFO Block Done
					status = IWRFISTA & (0x01 << Channel);

					if (status)
					{
						for (i = 0; i < 32; i++)
						{
							*(Rdata + (cnt32 * 32) + i) = *asSMBus[Channel].SMBusBData;
						}

						counter = counter - 32;
						cnt32++;
						// Clear I2C FIFO Block Done
						IWRFISTA |= 0x01 << Channel;
					}
				}
			}

			SMBSTS4ACPI = status;

			if (IS_MASK_SET(status, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
									 HOSTA_NACK + HOSTA_TMOE)))
			{
				if (IS_MASK_SET(status, (HOSTA_BSER + HOSTA_FAIL)))
				{
					ResetSMBus(Channel);
				}

				resutl = FALSE;
			}
			else
			{
				// Only Finish Interrupt bit set.
				resutl = TRUE;
			}

			// Clear Data0 Register
			*asSMBus[Channel].SMBusData0 = 0;
			// Clear host status
			*asSMBus[Channel].SMBusSTA = CnstHOSTA_WClear_Reg;
			// Clear I2C FIFO Block Done
			IWRFISTA |= 0x01 << Channel;

			if (Channel == I2C_A)
			{
				// Disable Channel A I2C WtoR FIFO function
				I2CW2RF &= ~I2CW2RF_MAIF;
				// Disable SMBus channel A in FIFO mode
				SMBFFCTRL1 &= ~SMBFFCTRL1_FF1EN;
			}
			else
			{
				// Disable WtoR FIFO function
				I2CW2RF &= ~I2CW2RF_MBCDEFIF;
				// Disable FIFO 2
				SMBFFCTRL2 &= ~SMBFFCTRL2_FFEN2;
			}

			// I2C Disable
			*asResetSMBusS[Channel].SMBusCTL2 &= ~BIT1;
		}
	}

	return (resutl);
}
// Hank 20170515 -

BYTE I2C_WriteGroup(BYTE p_channel, BYTE p_address, BYTE p_length[],
					BYTE *p_data_buffer[], BYTE totalGroup)
{
	BYTE status;
	BYTE ack = FALSE;
	BYTE group = 0;
	BYTE *ptr = p_data_buffer[0];
	BYTE len = p_length[0];
	BYTE done = FALSE;

	if (CheckSMBusInterfaceCanbeUse(p_channel, SMBus_AccessType_Fucn) ==
			SMBus_CanNotUse)
	{
		ack = FALSE;
	}
	else
	{
		*asResetSMBusS[p_channel].SMBusCTL2 = 0x13;
		*asSMBus[p_channel].SMBusADR = p_address;
		/* first byte */
		*asSMBus[p_channel].SMBusBData = *ptr;
		/* Start transaction */
		HOCTL_SMC_Extend(*asSMBus[p_channel].SMBusCTL)|HOCTL_SRT;
		/* enable 26ms time-out */
		Enable_ETimer_T(26);

		while (1)
		{
			/* no time out */
			if (Check_ETimer_T_Overflow() == ExTimerNoOverflow)
			{
				/* Read SMBus Host Status */
				status = *asSMBus[p_channel].SMBusSTA;

				/* any status bit */
				if (IS_MASK_SET(status,
								(HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL + HOSTA_NACK +
								 HOSTA_TMOE + HOSTA_BDS + HOSTA_FINTR)))
				{
					/* any error bit */
					if (IS_MASK_SET(status, (HOSTA_DVER + HOSTA_BSER + HOSTA_FAIL +
											 HOSTA_NACK + HOSTA_TMOE)))
					{
						/* bus fail or error */
						if (IS_MASK_SET(status, (HOSTA_BSER + HOSTA_FAIL)))
						{
							ResetSMBus(p_channel);
						}

						ack = FALSE;
						break;
					}
					/* Finish or Byte Done bit is set. */
					else
					{
						/* finish bit */
						if (IS_MASK_SET(status, HOSTA_FINTR))
						{
							ack = done;
							break;
						}
						/* Byte Done */
						else
						{
							if (len)
							{
								len--;

								if (len)
								{
									/* to send next byte */
									ptr++;
									*asSMBus[p_channel].SMBusBData = *ptr;
								}
								else
								{
									if (++group == totalGroup)
									{
										/* i2c write success and wait finish bit */
										/* disable I2C mode */
										*asResetSMBusS[p_channel].SMBusCTL2 = 0x11;
										done = TRUE;
									}
									else
									{
										ptr = p_data_buffer[group];
										len = p_length[group];
										*asSMBus[p_channel].SMBusBData = *ptr;
									}
								}

								*asSMBus[p_channel].SMBusSTA = CnstHOSTA_WClear_STA;
							}

							/* reset timer */
							Enable_ETimer_T(26);
						}
					}
				}
			}
			else
			{
				/* 26ms time-out and no any status bit is set. */
				ResetSMBus(p_channel);
				break;
			}
		}

		/* disable I2C mode */
		*asResetSMBusS[p_channel].SMBusCTL2 = 0x11;
		/* w/c status */
		*asSMBus[p_channel].SMBusSTA = CnstHOSTA_WClear_Reg;
		/* disable timer  */
		Stop_ETimer_T();
	}

	return ack;
}

