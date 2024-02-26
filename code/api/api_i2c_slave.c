/*
 * ****************************************************************************
 * api_i2c_slave.c
 * Version, 1.00
 * Note, To link [api_xxx.o] if related api function be used.
 * ****************************************************************************
 */

/*
 * ****************************************************************************
 * Include all header file
 * ****************************************************************************
 */
#include "..\include.h"
#define CONFIG_HID_KEYBOARD_PIN_SWITCH
/********************************************************************************************************************/

extern BYTE HID_KB_Data, HID_WriteIndexW, HID_RegIndexW;

/*
 * ****************************************************************************
 * global variables for I2C slave api
 * ****************************************************************************
 */
DWORD g_i2c_slave_a_byte_write_index;
DWORD g_i2c_slave_b_byte_write_index;
DWORD g_i2c_slave_c_byte_write_index;
DWORD g_i2c_slave_a_byte_read_index;
DWORD g_i2c_slave_b_byte_read_index;
DWORD g_i2c_slave_c_byte_read_index;

BYTE *g_i2c_slave_a_byte_write_buffer_pointer;
BYTE *g_i2c_slave_b_byte_write_buffer_pointer;
BYTE *g_i2c_slave_c_byte_write_buffer_pointer;

BYTE *g_i2c_slave_a_byte_read_buffer_pointer;
BYTE *g_i2c_slave_b_byte_read_buffer_pointer;
BYTE *g_i2c_slave_c_byte_read_buffer_pointer;

FUNCT_PTR_V_V g_i2c_slave_a_stop_condition_hook_func;
FUNCT_PTR_V_V g_i2c_slave_b_stop_condition_hook_func;
FUNCT_PTR_V_V g_i2c_slave_c_stop_condition_hook_func;
FUNCT_PTR_V_V g_i2c_slave_a_stop_condition_hook_func_addr2;
FUNCT_PTR_V_V g_i2c_slave_b_stop_condition_hook_func_addr2;
FUNCT_PTR_V_V g_i2c_slave_c_stop_condition_hook_func_addr2;
FUNCT_PTR_V_V g_i2c_slave_a_timeout_hook_func;
FUNCT_PTR_V_V g_i2c_slave_b_timeout_hook_func;
FUNCT_PTR_V_V g_i2c_slave_c_timeout_hook_func;

/*
 * ****************************************************************************
 * example for I2C slave api
 * ****************************************************************************
 */
/*
 * Initialization :
 * I2C_Slave_A_OEM_Init(
 *     (BYTE *)0x80800, (BYTE *)0x80840, func1, func2, func3 );
 * I2C_Slave_B_OEM_Init(
 *     (BYTE *)0x80880, (BYTE *)0x808C0, func4, func5, func6 );
 * I2C_Slave_Initialization(
 *     _I2C_Slave_at_Channel_A, _I2C_Slave_at_Channel_NULL, 0x52,
 *     0x00, 0x00, 0x00);
 *
 * ISR :
 * I2C_Slave_A_ISR in Hook_IRQ_INT9_SMBusA
 * I2C_Slave_B_ISR in Hook_IRQ_INT10_SMBusB
 *
 * Note :
 * remeber re-Initialization function I2C_Slave_A_OEM_Init and
 * I2C_Slave_B_OEM_Init
 * and call I2C_Slave_x_Variables_Reset to reset buffer index
 * after upgrade EC firmware
 */

/*
 * ****************************************************************************
 * config table for I2C slave api
 * ****************************************************************************
 */
const sI2CSlaveConfig asI2CSlaveConfig[] =
{
	//    #ifdef __IT8386__ELPM__
	{ &GPCRF2, &GPCRF3 }, /* SMCLK0/SMDAT0 */
	//    #else
	//	{ &GPCRB3, &GPCRB4  },  /* SMCLK0/SMDAT0 */
	//    #endif
	{ &GPCRC1, &GPCRC2 }, /* SMCLK1/SMDAT1 */
#ifdef CONFIG_HID_KEYBOARD_PIN_SWITCH
	{ &GPCRC7, &GPCRF7 }, /* SMCLK2/SMDAT2 */
#else
	{ &GPCRF6, &GPCRF7 }, /* SMCLK2/SMDAT2 */
#endif /* CONFIG_HID_KEYBOARD_PIN_SWITCH */
	{ &GPCRH1, &GPCRH2 }, /* SMCLK3/SMDAT3 */
};

/**
 * ****************************************************************************
 * To reset r/w index for slave a.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void I2C_Slave_A_Variables_Reset(void)
{
	/* reset byte write index for slave a. */
	g_i2c_slave_a_byte_write_index = 0x00;
	/* reset byte read index for slave a. */
	g_i2c_slave_a_byte_read_index = 0x00;
}

/**
 * ****************************************************************************
 * To reset r/w index for slave b.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void I2C_Slave_B_Variables_Reset(void)
{
	/* reset byte write index for slave b. */
	g_i2c_slave_b_byte_write_index = 0x00;
	/* reset byte read index for slave b. */
	g_i2c_slave_b_byte_read_index = 0x00;
}

/**
 * ****************************************************************************
 * To reset r/w index for slave c.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void I2C_Slave_C_Variables_Reset(void)
{
	/* reset byte write index for slave c. */
	g_i2c_slave_c_byte_write_index = 0x00;
	/* reset byte read index for slave c. */
	g_i2c_slave_c_byte_read_index = 0x00;
}

/**
 * ****************************************************************************
 * oem init function for I2C slave A.
 *
 * @return
 *
 * @parameter
 * p_byte_write_buffer, pointer for write buffer
 * p_byte_read_buffer, pointer for read buffer
 * p_stop_condition_func, function pointer for stop condition
 * p_stop_condition_func_addr2, function pointer for stop condition
 *     (address 2 match)
 * p_timeout_func, function pointer for timeout condition
 *
 * @note,
 * 1. To ready all pointer before enable slave channel.
 * 2. all hook function are executed in isr,
 *    please consider the content of oem hook function.
 *
 * ****************************************************************************
 */
void I2C_Slave_A_OEM_Init(BYTE *p_byte_write_buffer, BYTE *p_byte_read_buffer,
						  FUNCT_PTR_V_V p_stop_condition_func,
						  FUNCT_PTR_V_V p_stop_condition_func_addr2,
						  FUNCT_PTR_V_V p_timeout_func)
{
	/* to store the address of oem byte write buffer */
	g_i2c_slave_a_byte_write_buffer_pointer = p_byte_write_buffer;
	/* to store the address of oem byte read buffer */
	g_i2c_slave_a_byte_read_buffer_pointer = p_byte_read_buffer;
	/* to store the address of oem hook function for stop condition occurs */
	g_i2c_slave_a_stop_condition_hook_func = p_stop_condition_func;
	/*
	 * to store the address of oem hook function for stop condition occurs
	 * (address 2 match)
	 */
	g_i2c_slave_a_stop_condition_hook_func_addr2 = p_stop_condition_func_addr2;
	/* to store the address of oem hook function for timeout occurs */
	g_i2c_slave_a_timeout_hook_func = p_timeout_func;
}

/**
 * ****************************************************************************
 * oem init function for I2C slave B.
 *
 * @return
 *
 * @parameter
 * p_byte_write_buffer, pointer for write buffer
 * p_byte_read_buffer, pointer for read buffer
 * p_stop_condition_func, function pointer for stop condition
 * p_stop_condition_func_addr2, function pointer for stop condition
 *     (address 2 match)
 * p_timeout_func, function pointer for timeout condition
 *
 * @note,
 * 1. To ready all pointer before enable slave channel.
 * 2. all hook function are executed in isr,
 *    please consider the content of oem hook function.
 *
 * ****************************************************************************
 */
void I2C_Slave_B_OEM_Init(BYTE *p_byte_write_buffer, BYTE *p_byte_read_buffer,
						  FUNCT_PTR_V_V p_stop_condition_func,
						  FUNCT_PTR_V_V p_stop_condition_func_addr2,
						  FUNCT_PTR_V_V p_timeout_func)
{
	/* to store the address of oem byte write buffer */
	g_i2c_slave_b_byte_write_buffer_pointer = p_byte_write_buffer;
	/* to store the address of oem byte read buffer */
	g_i2c_slave_b_byte_read_buffer_pointer = p_byte_read_buffer;
	/* to store the address of oem hook function for stop condition occurs */
	g_i2c_slave_b_stop_condition_hook_func = p_stop_condition_func;
	/*
	 * to store the address of oem hook function for stop condition occurs
	 * (address 2 match)
	 */
	g_i2c_slave_b_stop_condition_hook_func_addr2 = p_stop_condition_func_addr2;
	/* to store the address of oem hook function for timeout occurs */
	g_i2c_slave_b_timeout_hook_func = p_timeout_func;
}

/**
 * ****************************************************************************
 * oem init function for I2C slave C.
 *
 * @return
 *
 * @parameter
 * p_byte_write_buffer, pointer for write buffer
 * p_byte_read_buffer, pointer for read buffer
 * p_stop_condition_func, function pointer for stop condition
 * p_stop_condition_func_addr2, function pointer for stop condition
 *     (address 2 match)
 * p_timeout_func, function pointer for timeout condition
 *
 * @note,
 * 1. To ready all pointer before enable slave channel.
 * 2. all hook function are executed in isr,
 *    please consider the content of oem hook function.
 *
 * ****************************************************************************
 */
void I2C_Slave_C_OEM_Init(BYTE *p_byte_write_buffer, BYTE *p_byte_read_buffer,
						  FUNCT_PTR_V_V p_stop_condition_func,
						  FUNCT_PTR_V_V p_stop_condition_func_addr2,
						  FUNCT_PTR_V_V p_timeout_func)
{
	/* to store the address of oem byte write buffer */
	g_i2c_slave_c_byte_write_buffer_pointer = p_byte_write_buffer;
	/* to store the address of oem byte read buffer */
	g_i2c_slave_c_byte_read_buffer_pointer = p_byte_read_buffer;
	/* to store the address of oem hook function for stop condition occurs */
	g_i2c_slave_c_stop_condition_hook_func = p_stop_condition_func;
	/*
	 * to store the address of oem hook function for stop condition occurs
	 * (address 2 match)
	 */
	g_i2c_slave_c_stop_condition_hook_func_addr2 = p_stop_condition_func_addr2;
	/* to store the address of oem hook function for timeout occurs */
	g_i2c_slave_c_timeout_hook_func = p_timeout_func;
}
/**
 * ****************************************************************************
 * Initialization for SMBus slave x.
 *
 * @return
 *
 * @parameter
 * p_slave_a_at_channel,
 * p_slave_b_at_channel,
 * _I2C_Slave_at_Channel_A
 * _I2C_Slave_at_Channel_B
 * _I2C_Slave_at_Channel_C
 * _I2C_Slave_at_Channel_NULL
 * p_slave_a_addr, 7 bit address for slave A
 * p_slave_a_addr2, 7 bit address for salve A (address 2)
 * p_slave_b_addr, 7 bit address for slave B
 * p_slave_b_addr2, 7 bit address for salve B (address 2)
 *
 * ****************************************************************************
 */
void I2C_Slave_Initialization(BYTE p_slave_a_at_channel,
							  BYTE p_slave_b_at_channel,
							  BYTE p_slave_c_at_channel, BYTE p_slave_a_addr,
							  BYTE p_slave_a_addr2, BYTE p_slave_b_addr,
							  BYTE p_slave_b_addr2, BYTE p_slave_c_addr,
							  BYTE p_slave_c_addr2)
{
	/* SMBus slave A is located at SMCLKx/SMDATx */
	I2C_Slave_Interface_Select(_I2C_Slave_A, p_slave_a_at_channel);
	/* SMBus slave B is located at SMCLKx/SMDATx */
	I2C_Slave_Interface_Select(_I2C_Slave_B, p_slave_b_at_channel);
	/* SMBus slave C is located at SMCLKx/SMDATx */
	I2C_Slave_Interface_Select(_I2C_Slave_C, p_slave_c_at_channel);

	/* to enable slave A */
	if (p_slave_a_at_channel <= _I2C_Slave_at_Channel_C)
	{
		I2C_Slave_A_Enable(p_slave_a_addr, p_slave_a_addr2);
	}

	/* to enable slave B */
	if (p_slave_b_at_channel <= _I2C_Slave_at_Channel_C)
	{
		I2C_Slave_B_Enable(p_slave_b_addr, p_slave_b_addr2);
	}

	/* to enable slave C */
	if (p_slave_b_at_channel <= _I2C_Slave_at_Channel_C)
	{
		I2C_Slave_C_Enable(p_slave_c_addr, p_slave_c_addr2);
	}

	/* slave global setting for 100K */
	SMB25MS_SA = 0x19;
	SMB25MS_SB = 0x19;
	SMB25MS_SC = 0x19;
}

/**
 * ****************************************************************************
 * To decide which interface the slave A or B is located at.
 *
 * @return
 *
 * @parameter
 * p_slave_module, _I2C_Slave_A || _I2C_Slave_B
 * p_local_channel,
 * _I2C_Slave_at_Channel_A --> slave interface is located at SMCLK0/SMDAT0
 * _I2C_Slave_at_Channel_B --> slave interface is located at SMCLK1/SMDAT1
 * _I2C_Slave_at_Channel_C --> slave interface is located at SMCLK2/SMDAT2
 *
 * ****************************************************************************
 */
void I2C_Slave_Interface_Select(BYTE p_slave_module, BYTE p_local_channel)
{
	/* selection for slave A */
	if (p_slave_module == _I2C_Slave_A)
	{
		/* the parameter is valided. */
		if (p_local_channel <= _I2C_Slave_at_Channel_D)
		{
			/* SMBus slave A enable */
			SET_MASK(HOCTL2_A, HOCTL2_SLVEN);
			/* default slave A interface is located at SMCLK0/SMDAT0 */
			CLEAR_MASK(SDSIC, (BIT2 + BIT1 + BIT0));
			/*
			 * slave interface is located at SMCLK[p_local_channel] /
			 * SMDAT[p_local_channel]
			 */
			SDSIC |= (p_local_channel + 1);
			/* clock and data pin to alt function. */
			*asI2CSlaveConfig[p_local_channel].SMBusPin0 = ALT;
			*asI2CSlaveConfig[p_local_channel].SMBusPin1 = ALT;
			/* W/C isr[x] */
			ISR1 = Int_SMBUS0;
			/* enable ier[x] */
			IER1 |= Int_SMBUS0;
		}
	}

	/* selection for slave B */
	if (p_slave_module == _I2C_Slave_B)
	{
		/* the parameter is valided. */
		if (p_local_channel <= _I2C_Slave_at_Channel_D)
		{
			/* SMBus slave B enable */
			SET_MASK(HOCTL2_B, HOCTL2_SLVEN);
			/* default slave B interface is located at SMCLK1/SMDAT1 */
			CLEAR_MASK(SDSIC, (BIT6 + BIT5 + BIT4));
			/*
			 * slave interface is located at SMCLK[p_local_channel] /
			 * SMDAT[p_local_channel]
			 */
			SDSIC |= ((p_local_channel + 1) << 4);
			/* clock and data pin to alt function. */
			*asI2CSlaveConfig[p_local_channel].SMBusPin0 = ALT;
			*asI2CSlaveConfig[p_local_channel].SMBusPin1 = ALT;
			/* W/C isr[x] */
			ISR1 = Int_SMBUS1;
			/* enable ier[x] */
			IER1 |= Int_SMBUS1;
		}
	}

	/* selection for slave C */
	if (p_slave_module == _I2C_Slave_C)
	{
		/* the parameter is valided. */
		if (p_local_channel <= _I2C_Slave_at_Channel_D)
		{
			/* SMBus slave C enable */
			SET_MASK(HOCTL2_C, HOCTL2_SLVEN);
			/* default slave C interface is located at SMCLK2/SMDAT2 */
			CLEAR_MASK(SDSIC2, (BIT2 + BIT1 + BIT0));
			/*
			 * slave interface is located at SMCLK[p_local_channel] /
			 * SMDAT[p_local_channel]
			 */
			SDSIC2 |= (p_local_channel + 1);
			/* clock and data pin to alt function. */
			*asI2CSlaveConfig[p_local_channel].SMBusPin0 = ALT;
			*asI2CSlaveConfig[p_local_channel].SMBusPin1 = ALT;
			/* W/C isr[x] */
			ISR2 = Int_SMBUS2;
			/* enable ier[x] */
			IER2 |= Int_SMBUS2;
		}
	}
}

/**
 * ****************************************************************************
 * To enable slave A module.
 *
 * @return
 *
 * @parameter
 * p_slave_address_1, 7bit I2C slave address
 * p_slave_address_2, 7bit I2C slave address 2
 *
 * ****************************************************************************
 */
void I2C_Slave_A_Enable(BYTE p_slave_address_1, BYTE p_slave_address_2)
{
	/* bit5 : SMBus slave A enable. */
	HOCTL2_A = HOCTL2_SLVEN;
	/*
	 * bit0 : host notify interrupt enable.
	 * bit1 : slave interrupt enable.
	 * bit2 : SMCLK/SMDAT will be released if timeout.
	 * bit3 : slave detect STOP condition interrupt enable.
	 */
	SICR_A = (SICR_HONOIN + SICR_SITEN + SICR_SDLTOEN + SICR_SDSEN);
	/* slave address 1 */
	RESLADR_A = p_slave_address_1;

	/*
	 * slave address 2
	 * bit7 : SADR2 field is valided.
	 */
	if (p_slave_address_2 != 0)
	{
		RESLADR_2_A = (p_slave_address_2 + RESLADR_2_Enable);
	}

	/*
	 * Kill the current host transaction.
	 * This bit once set, has to be cleared by software to allow the SMBus
	 * Host controller to function normally.
	 */
	HOCTL_A = HOCTL_KILL;
	HOCTL_A = 0x00;
	/* W/C all master status */
	HOSTA_A = CnstHOSTA_WClear_Reg;
	/* W/C all slave status */
	SLSTA_A = 0xFF;
}

/**
 * ****************************************************************************
 * To enable slave B module.
 *
 * @return
 *
 * @parameter
 * p_slave_address_1, 7bit I2C slave address
 * p_slave_address_2, 7bit I2C slave address 2
 *
 * ****************************************************************************
 */
void I2C_Slave_B_Enable(BYTE p_slave_address_1, BYTE p_slave_address_2)
{
	/* bit5 : SMBus slave B enable. */
	HOCTL2_B = HOCTL2_SLVEN;
	/*
	 * bit0 : host notify interrupt enable.
	 * bit1 : slave interrupt enable.
	 * bit2 : SMCLK/SMDAT will be released if timeout.
	 * bit3 : slave detect STOP condition interrupt enable.
	 */
	SICR_B = (SICR_HONOIN + SICR_SITEN + SICR_SDLTOEN + SICR_SDSEN);
	/* slave address 1 */
	RESLADR_B = p_slave_address_1;

	/*
	 * slave address 2
	 * bit7 : SADR2 field is valided.
	 */
	if (p_slave_address_2 != 0)
	{
		RESLADR_2_B = (p_slave_address_2 + RESLADR_2_Enable);
	}

	/*
	 * Kill the current host transaction.
	 * This bit once set, has to be cleared by software to allow the SMBus
	 * Host controller to function normally.
	 */
	HOCTL_B = HOCTL_KILL;
	HOCTL_B = 0x00;
	/* W/C all master status */
	HOSTA_B = CnstHOSTA_WClear_Reg;
	/* W/C all slave status */
	SLSTA_B = 0xFF;
}

/**
 * ****************************************************************************
 * To enable slave C module.
 *
 * @return
 *
 * @parameter
 * p_slave_address_1, 7bit I2C slave address
 * p_slave_address_2, 7bit I2C slave address 2
 *
 * ****************************************************************************
 */
void I2C_Slave_C_Enable(BYTE p_slave_address_1, BYTE p_slave_address_2)
{
	/* bit5 : SMBus slave C enable. */
	SET_MASK(HOCTL2_C, HOCTL2_SLVEN);
	/*
	 * bit0 : host notify interrupt enable.
	 * bit1 : slave interrupt enable.
	 * bit2 : SMCLK/SMDAT will be released if timeout.
	 * bit3 : slave detect STOP condition interrupt enable.
	 */
	SICR_C = (SICR_HONOIN + SICR_SITEN + SICR_SDLTOEN + SICR_SDSEN);
	/* slave address 1 */
	RESLADR_C = p_slave_address_1;

	/*
	 * slave address 2
	 * bit7 : SADR2 field is valided.
	 */
	if (p_slave_address_2 != 0)
	{
		RESLADR_2_C = (p_slave_address_2 + RESLADR_2_Enable);
	}

	/*
	 * Kill the current host transaction.
	 * This bit once set, has to be cleared by software to allow the SMBus
	 * Host controller to function normally.
	 */
	HOCTL_C = HOCTL_KILL;
	HOCTL_C = 0x00;
	/* W/C all master status */
	HOSTA_C = CnstHOSTA_WClear_Reg;
	/* W/C all slave status */
	SLSTA_C = 0xFF;
}

/**
 * ****************************************************************************
 * The ISR for slave A module
 *
 * @return
 *
 * @parameter
 * p_match_slave_address, _I2C_Match_Slave_Address1 _I2C_Match_Slave_Address2
 *
 * ****************************************************************************
 */
void I2C_Slave_A_ISR_Address_x(BYTE p_match_slave_address)
{
	BYTE l_buffer;

	/* Stop condition, indicate stop condition detected. */
	if (IS_MASK_SET(SLSTA_A, SLSTA_SPDS))
	{
		/* W/C stop condition */
		SLSTA_A = SLSTA_SPDS;

		if (p_match_slave_address == _I2C_Match_Slave_Address2)
		{
			/* hook function for oem if address 2 match */
			g_i2c_slave_a_stop_condition_hook_func_addr2();
		}
		else
		{
			/* hook function for oem if address match */
			g_i2c_slave_a_stop_condition_hook_func();
		}

		/* reset w/r buffer index */
		I2C_Slave_A_Variables_Reset();
	}

	/* slave data status, slave data register is waiting for read or write. */
	if (IS_MASK_SET(SLSTA_A, SLSTA_SDS))
	{
		if (IS_MASK_SET(SLSTA_A, SLSTA_RCS))
		{
			/* Master byte read */
			/* return buffer data to master */
			SLDA_A =
				g_i2c_slave_a_byte_read_buffer_pointer[g_i2c_slave_a_byte_read_index];
			/* W/C slave data status */
			SLSTA_A = SLSTA_SDS;
			/* to release clock pin */
			SLDA_A = 0x00;
			/* index to next byte of byte read buffer. */
			g_i2c_slave_a_byte_read_index++;
		}
		else
		{
			/* Master byte write */
			/* get data from master to buffer. */
			g_i2c_slave_a_byte_write_buffer_pointer[g_i2c_slave_a_byte_write_index] =
				SLDA_A;
			/* W/C slave data status */
			SLSTA_A = SLSTA_SDS;
			/* to release clock pin */
			l_buffer = SLDA_A;
			/* index to next byte of byte write buffer. */
			g_i2c_slave_a_byte_write_index++;
		}
	}
	/* slave time status, timeout status occurs. */
	else if (IS_MASK_SET(SLSTA_A, SLSTA_STS))
	{
		/* W/C timeout status */
		SLSTA_A = SLSTA_STS;
		/* hook function for oem if timeout */
		g_i2c_slave_a_timeout_hook_func();
		/* reset w/r buffer index */
		I2C_Slave_A_Variables_Reset();
	}
	else
	{
	}
}

/**
 * ****************************************************************************
 * The ISR for slave A module.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void I2C_Slave_A_ISR(void)
{
	/* W/C isr[x] */
	ISR1 = Int_SMBUS0;

	/* match slave address 2. */
	if (IS_MASK_SET(SLSTA_A,SLSTA_MSLA2))
	{
		/* slave address 2. */
		I2C_Slave_A_ISR_Address_x(_I2C_Match_Slave_Address2);
	}
	else
	{
		/* slave address 1. */
		I2C_Slave_A_ISR_Address_x(_I2C_Match_Slave_Address1);
	}
}

/**
 * ****************************************************************************
 * The ISR for slave B module
 *
 * @return
 *
 * @parameter
 * p_match_slave_address, _I2C_Match_Slave_Address1 _I2C_Match_Slave_Address2
 *
 * ****************************************************************************
 */
void I2C_Slave_B_ISR_Address_x(BYTE p_match_slave_address)
{
	BYTE l_buffer;

	/* Stop condition, indicate stop condition detected. */
	if (IS_MASK_SET(SLSTA_B, SLSTA_SPDS))
	{
		/* W/C stop condition */
		SLSTA_B = SLSTA_SPDS;

		if (p_match_slave_address == _I2C_Match_Slave_Address2)
		{
			/* hook function for oem if address 2 match */
			g_i2c_slave_b_stop_condition_hook_func_addr2();
		}
		else
		{
			/* hook function for oem if address match */
			g_i2c_slave_b_stop_condition_hook_func();
		}

		/* reset w/r buffer index */
		I2C_Slave_B_Variables_Reset();
	}

	/* slave time status, timeout status occurs. */
	if (IS_MASK_SET(SLSTA_B, SLSTA_STS))
	{
		/* W/C timeout status */
		SLSTA_B = SLSTA_STS;
		/* hook function for oem if timeout */
		g_i2c_slave_b_timeout_hook_func();
		/* reset w/r buffer index */
		I2C_Slave_B_Variables_Reset();
#ifdef CONFIG_HID_DIAL
		set_hid_int_high();
		clear_hid_kb_data();
#endif /* CONFIG_HID_DIAL */
	}

	/* slave data status, slave data register is waiting for read or write. */
	if (IS_MASK_SET(SLSTA_B, SLSTA_SDS))
	{
		if (IS_MASK_SET(SLSTA_B, SLSTA_RCS))
		{
			/* Master byte read */
			/* return buffer data to master */
			// SLDA_B = g_i2c_slave_b_byte_read_buffer_pointer[
			//		 g_i2c_slave_b_byte_read_index];
#ifdef CONFIG_HID_DIAL
#ifndef CONFIG_HID_DIAL_SLAVE_2
			SLDA_B = get_hid_report_data_dial(g_i2c_slave_b_byte_read_index);
#endif /* CONFIG_HID_DIAL_SLAVE_2 */
#endif /* CONFIG_HID_DIAL */
			/* index to next byte of byte read buffer. */
			g_i2c_slave_b_byte_read_index++;
			/* W/C slave data status */
			SLSTA_B = SLSTA_SDS;
			/* to release clock pin */
			SLDA_B = 0x00;
		}
		else
		{
			/* Master byte write */
			/* get data from master to buffer. */
			g_i2c_slave_b_byte_write_buffer_pointer[g_i2c_slave_b_byte_write_index] =
				SLDA_B;
			/* index to next byte of byte write buffer. */
			g_i2c_slave_b_byte_write_index++;

			if (g_i2c_slave_b_byte_write_index > 0x01)
			{
#ifdef CONFIG_HID_DIAL
#ifndef CONFIG_HID_DIAL_SLAVE_2
				process_hid_register_dial(g_i2c_slave_b_byte_write_index);
#endif /* CONFIG_HID_DIAL_SLAVE_2 */
#endif /* CONFIG_HID_DIAL */
			}

			/* W/C slave data status */
			SLSTA_B = SLSTA_SDS;
			/* to release clock pin */
			l_buffer = SLDA_B;
		}
	}
	else
	{
	}
}

/**
 * ****************************************************************************
 * The ISR for slave B module.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void I2C_Slave_B_ISR(void)
{
	/* W/C isr[x] */
	ISR1 = Int_SMBUS1;

	/* match slave address 2. */
	if (IS_MASK_SET(SLSTA_B, SLSTA_MSLA2))
	{
		/* slave address 2. */
		I2C_Slave_B_ISR_Address_x(_I2C_Match_Slave_Address2);
	}
	else
	{
		/* slave address 1. */
		I2C_Slave_B_ISR_Address_x(_I2C_Match_Slave_Address1);
	}
}

/**
 * ****************************************************************************
 * The ISR for slave C module
 *
 * @return
 *
 * @parameter
 * p_match_slave_address, _I2C_Match_Slave_Address1 _I2C_Match_Slave_Address2
 *
 * ****************************************************************************
 */
void I2C_Slave_C_ISR_Address_x(BYTE p_match_slave_address)
{
	BYTE l_buffer;

	/* Stop condition, indicate stop condition detected. */
	if (IS_MASK_SET(SLSTA_C, SLSTA_SPDS))
	{
		/* W/C stop condition */
		SLSTA_C = SLSTA_SPDS;

		if (p_match_slave_address == _I2C_Match_Slave_Address2)
		{
			/* hook function for oem if address 2 match */
			g_i2c_slave_c_stop_condition_hook_func_addr2();
		}
		else
		{
			/* hook function for oem if address match */
			g_i2c_slave_c_stop_condition_hook_func();
		}

		/* reset w/r buffer index */
		I2C_Slave_C_Variables_Reset();
	}

	/* slave data status, slave data register is waiting for read or write. */
	if (IS_MASK_SET(SLSTA_C, SLSTA_SDS))
	{
		if (IS_MASK_SET(SLSTA_C, SLSTA_RCS))
		{
			/* Master byte read */
			/* return buffer data to master */
#ifdef CONFIG_HID_KEYBOARD
			SLDA_C = get_hid_report_data_keyboard(g_i2c_slave_c_byte_read_index);
#elif defined CONFIG_HID_DIAL_SLAVE_2
			SLDA_C = get_hid_report_data_dial(g_i2c_slave_c_byte_read_index);
#endif
			/* W/C slave data status */
			SLSTA_C = SLSTA_SDS;
			/* to release clock pin */
			SLDA_C = 0x00;
			/* index to next byte of byte read buffer. */
			g_i2c_slave_c_byte_read_index++;
		}
		else
		{
			/* Master byte write */
			/* get data from master to buffer. */
			g_i2c_slave_c_byte_write_buffer_pointer[g_i2c_slave_c_byte_write_index] =
				SLDA_C;
			// RamDebug(g_i2c_slave_c_byte_write_buffer_pointer[g_i2c_slave_c_byte_write_index]
			// );
			/* W/C slave data status */
			SLSTA_C = SLSTA_SDS;
			/* to release clock pin */
			l_buffer = SLDA_C;
			/* index to next byte of byte write buffer. */
			g_i2c_slave_c_byte_write_index++;

			if (g_i2c_slave_c_byte_write_index > 0x01)
			{
#ifdef CONFIG_HID_KEYBOARD
				process_hid_register_keyboard(g_i2c_slave_c_byte_write_index);
#elif defined CONFIG_HID_DIAL_SLAVE_2
				process_hid_register_dial(g_i2c_slave_c_byte_write_index);
#endif
			}
		}
	}
	/* slave time status, timeout status occurs. */
	else if (IS_MASK_SET(SLSTA_C, SLSTA_STS))
	{
		/* W/C timeout status */
		SLSTA_C = SLSTA_STS;
		/* hook function for oem if timeout */
		g_i2c_slave_c_timeout_hook_func();
		/* reset w/r buffer index */
		I2C_Slave_C_Variables_Reset();
#ifdef CONFIG_HID_DIAL
		set_hid_int_high();
		clear_hid_kb_data();
#endif /* CONFIG_HID_DIAL */
	}
	else
	{
	}
}

/**
 * ****************************************************************************
 * The ISR for slave C module.
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
void I2C_Slave_C_ISR(void)
{
	/* W/C isr[x] */
	ISR2 = Int_SMBUS2;

	/* match slave address 2. */
	if (IS_MASK_SET(SLSTA_C, SLSTA_MSLA2))
	{
		/* slave address 2. */
		I2C_Slave_C_ISR_Address_x(_I2C_Match_Slave_Address2);
	}
	else
	{
		/* slave address 1. */
		I2C_Slave_C_ISR_Address_x(_I2C_Match_Slave_Address1);
	}
}