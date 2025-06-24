/*-----------------------------------------------------------------------------
 * TITLE: Oem_UartMsg.C
 *
 * Author :
 *
 * Note : These functions are reference only.
 *        Please follow your project software specification to do some modification.
 *---------------------------------------------------------------------------*/

#include "..\include.h"
#include "oem_include.h"

/*
 * Local Parameter Process Definition
 */
#define DEBUG_EC_UART			FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_UART)
	#define UART_RamDebug(x)		RamDebug(x)
#else
	#define UART_RamDebug(x)   		{}
#endif

#ifdef UART_DEBUG

/**
 * @brief Sends a newline sequence over UART.
 *
 * This function transmits a newline and carriage return ("\n\r")
 * using the my_print2 function on UART channel 0.
 */
void TxMsg_NewLine(void)
{
	static const char msgLine[] = "\n\r";
	my_print2(0, msgLine);
}

/**
 * @brief Sends a formatted message containing CPU and GPU temperature values over UART.
 *
 * This function formats the provided CPU and GPU temperature values into a predefined
 * message string and sends it using the my_print2 function. The format string is stored
 * as a static constant to optimize memory usage and performance.
 *
 * @param Value1 The temperature value of the CPU.
 * @param Value2 The temperature value of the GPU.
 */
void TxMsg_CPU_GPU_Temp(UINT8 Value1, UINT8 Value2)
{
	/*
	 * This change ensures that the format string is stored in a single
	 * location in memory, which can help reduce memory usage and improve
	 * performance.
	 */
	static const char msgCPU[] = "CPU_T:%d, GPU_T:%d \n\r ";
	my_print2(0, msgCPU, Value1, Value2);
}

/**
 * @brief Sends an infrared temperature value over UART.
 *
 * This function formats the given temperature value and transmits it
 * using the UART interface. The message is sent in the format "IR_T:%d \n\r ".
 *
 * @param Value The infrared temperature value to be transmitted.
 */
void TxMsg_IR_Temp(UINT8 Value)
{
	static const char msgIR[] = "IR_T:%d \n\r ";
	my_print2(0, msgIR, Value);
}

/**
 * @brief Sends a formatted UART message with thermistor temperature values.
 *
 * This function formats and transmits a message containing the temperature readings
 * from three thermistors (TM6, TM5, TM4) over UART. The values are provided as
 * unsigned 8-bit integers.
 *
 * @param Value1 Temperature value for TM6 thermistor.
 * @param Value2 Temperature value for TM5 thermistor.
 * @param Value3 Temperature value for TM4 thermistor.
 */
void TxMsg_Thermistor_Temp(UINT8 Value1, UINT8 Value2, UINT8 Value3)
{
	static const char msgTM[] = "TM6_T:%d, TM5_T:%d, TM4_T:%d \n\r ";
	my_print2(0, msgTM, Value1, Value2, Value3);
}

/**
 * @brief Transmits temperature information messages over UART.
 *
 * This function checks if the temperature message flag is set in the UART message device mask.
 * If set, and the system is in S0 state, it transmits CPU and GPU temperature information,
 * and, if IR sensor support is enabled, also transmits IR sensor temperature.
 * Additionally, if the system is not in S5 state, it transmits thermistor temperature readings.
 *
 * Dependencies:
 * - IS_MASK_SET(u8Uart_Msg_Device, Msg_Temperature): Checks if temperature message should be sent.
 * - SystemIsS0: Indicates if the system is in S0 state.
 * - SystemNotS5: Indicates if the system is not in S5 state.
 * - TxMsg_CPU_GPU_Temp(), TxMsg_IR_Temp(), TxMsg_Thermistor_Temp(): Functions to transmit temperature data.
 * - IR_SENSOR_SUPPORT: Compile-time flag for IR sensor support.
 *
 * No parameters.
 * No return value.
 */
void TxMsg_TempInformation(void)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_Temperature))
	{
		if (SystemIsS0)
		{
			/* CPU and GPU temperature */
			TxMsg_CPU_GPU_Temp(u8CPU_TEMP,u8GPU_TEMP);
#if (IR_SENSOR_SUPPORT)
			/* IR temperature */
			TxMsg_IR_Temp(u8IR_SENSOR_TEMP);
#endif
		}

		if (SystemNotS5)
		{
			TxMsg_Thermistor_Temp(u8THERMISTOR1_TEMP,u8THERMISTOR2_TEMP,u8THERMISTOR3_TEMP);
		}
	}
}

/**
 * @brief Sends the battery RSOC (Relative State of Charge) value over UART.
 *
 * This function formats and transmits the RSOC value of battery 1 using a predefined
 * message format via UART. The message is sent using the my_print2 function.
 *
 * @param Value The RSOC value (as UINT8) to be transmitted.
 */
void TxMsg_Bat_RSOC(UINT8 Value)
{
	static const char msgRSOC[] = "BAT1_RSOC:%d \n\r ";
	my_print2(0, msgRSOC, Value);
}

/**
 * @brief Transmits a formatted battery current and voltage message.
 *
 * This function formats and sends a message containing battery current (I) and voltage (V)
 * values. If the current value (Value1) is negative (signaled by the highest bit set),
 * it is converted to its absolute value and a negative sign is included in the message.
 * The message is sent using the my_print2 function.
 *
 * @param Value1 Battery current value (signed 16-bit, in mA; negative if MSB is set).
 * @param Value2 Battery voltage value (unsigned 16-bit, in mV).
 */
void TxMsg_Bat_IV(UINT16 Value1, UINT16 Value2)
{
	if ((Value1 & 0x8000)==0x8000)
	{
		Value1 = (UINT16)(Value1 ^ 0xFFFF) + 1;
		static const char msgBATI_[] = "BAT1_I:-%d mA, BAT1_V:%d mV \n\r ";
		my_print2(0, msgBATI_, Value1, Value2);
	}
	else
	{
		static const char msgBATI[] = "BAT1_I:%d mA, BAT1_V:%d mV \n\r ";
		my_print2(0, msgBATI, Value1, Value2);
	}
}

/**
 * @brief Transmits battery information messages over UART.
 *
 * This function checks if the battery message flag is set in the UART message device mask.
 * If set, it sends the battery's Relative State of Charge (RSOC), current, and voltage
 * information using the respective transmission functions.
 *
 * Functions called:
 * - TxMsg_Bat_RSOC(uint8_t rsoc): Sends the battery RSOC value.
 * - TxMsg_Bat_IV(uint16_t current, uint16_t voltage): Sends the battery current and voltage values.
 *
 * Preconditions:
 * - The variables u8Uart_Msg_Device, Msg_Battery, u8BAT1_RSOC, u16BAT1_Rate, and u16BAT1_Volt
 *   must be properly initialized.
 *
 */
void TxMsg_BatteryInformation(void)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_Battery))
	{
		/* RSOC */
		TxMsg_Bat_RSOC(u8BAT1_RSOC);
		/* Battery Current and Voltage */
		TxMsg_Bat_IV(u16BAT1_Rate, u16BAT1_Volt);
	}
}

/**
 * @brief Sends a formatted UART message to register a charger value.
 *
 * This function checks if the charger message flag is set in the UART message device variable.
 * If set, it prints the register address and value in a specific format over UART.
 *
 * @param reg   The register address to be sent (8-bit unsigned integer).
 * @param Value The value to be written to the register (16-bit unsigned integer).
 */
void TxMsg_Charger_Register(UINT8 reg, UINT16 Value)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_Charger))
	{
		static const char msgSBC_r[] = "SBC_0x%x";
		my_print2(0, msgSBC_r, reg);
		static const char msgSBC_v[] = ": 0x%x \n\r ";
		my_print2(0, msgSBC_v, Value);
	}
}


/**
 * @brief Sends charger information messages over UART if the charger device and battery charging state are active.
 *
 * This function checks if the charger message flag is set in the UART message device mask and if the battery is currently charging.
 * Depending on the charger IC defined at compile time (ISL95522 or BQ24800), it sends a series of charger register values
 * using the TxMsg_Charger_Register function. The specific registers sent depend on the charger IC.
 *
 * @note The function uses conditional compilation to support different charger ICs.
 *
 * @see TxMsg_Charger_Register
 */
void TxMsg_ChargerInformation(void)
{
	if (IS_MASK_SET(u8Uart_Msg_Device, Msg_Charger))
	{
		if (IS_MASK_SET(u8BAT1_STATE, bat_charging))
		{
#ifdef ISL95522
			TxMsg_Charger_Register(SBC_C_CHG_I,u16SBC_R_Charge_Current);
			TxMsg_Charger_Register(SBC_C_CHG_V,u16SBC_R_Charge_Voltage);
			TxMsg_Charger_Register(SBC_C_INPUT_CURR,u16SBC_R_Input_Current);
			TxMsg_Charger_Register(SBC_C_CTRL2,u16SBC_R_Control2);
			TxMsg_Charger_Register(SBC_C_CTRL1,u16SBC_R_Control1);
			TxMsg_Charger_Register(SBC_C_AC_PHOT,u16SBC_R_AC_Prochot);
			TxMsg_Charger_Register(SBC_C_DC_PHOT,u16SBC_R_DC_Prochot);
#endif
#ifdef BQ24800
			TxMsg_Charger_Register(SBC_C_CHG_I,u16SBC_R_Charge_Current);
			TxMsg_Charger_Register(SBC_C_CHG_V,u16SBC_R_Charge_Voltage);
			TxMsg_Charger_Register(SBC_C_INPUT_CURR,u16SBC_R_Input_Current);
			TxMsg_Charger_Register(SBC_C_OPTION0,u16SBC_CHG_OPTION0);
			TxMsg_Charger_Register(SBC_C_OPTION1,u16SBC_CHG_OPTION1);
			TxMsg_Charger_Register(SBC_C_OPTION2,u16SBC_CHG_OPTION2);
			TxMsg_Charger_Register(SBC_C_OPTION3,u16SBC_CHG_OPTION3);
			TxMsg_Charger_Register(SBC_C_PROCHOT0,u16SBC_PHOT_OPTION0);
			TxMsg_Charger_Register(SBC_C_PROCHOT1,u16SBC_PHOT_OPTION1);
#endif
		}
	}
}

/**
 * @brief Sends a formatted UART message indicating the duty cycle value for Fan1.
 *
 * This function formats and transmits a message containing the duty cycle value
 * of Fan1 over UART using the my_print2 function. The message format is:
 * "Fan1 Duty: <Value>, "
 *
 * @param Value The duty cycle value of Fan1 to be included in the message.
 */
void TxMsg_Fan1_Duty(UINT16 Value)
{
	static const char msgFan1[] = "Fan1 Duty: %d, ";
	my_print2(0, msgFan1, Value);
}

/**
 * @brief Sends a formatted UART message indicating the duty cycle value for Fan2.
 *
 * This function formats and transmits a message over UART containing the current
 * duty cycle value of Fan2. The message is formatted as "Fan2 Duty: <Value>, ".
 *
 * @param Value The duty cycle value of Fan2 to be included in the message.
 */
void TxMsg_Fan2_Duty(UINT16 Value)
{
	static const char msgFan2[] = "Fan2 Duty: %d, ";
	my_print2(0, msgFan2, Value);
}

/**
 * @brief Sends a system information message over UART with the given value.
 *
 * This function checks if the Msg_Power mask is set in the u8Uart_Msg_Device variable.
 * If the mask is set, it formats and sends a message "Sys_W:%d \n\r " with the provided
 * Value using the my_print2 function.
 *
 * @param Value The 16-bit unsigned integer value to include in the system message.
 */
void TxMsg_SYS_I(UINT16 Value)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_Power))
	{
		static const char msgSYSI[] = "Sys_W:%d \n\r ";
		my_print2(0, msgSYSI, Value);
	}
}

/**
 * @brief Checks if the UART message device is set to Adapter and prints the current adapter ID.
 *
 * This function verifies if the Msg_Adapter bit is set in the u8Uart_Msg_Device variable.
 * If the bit is set, it prints the current SMART adapter ID using the my_print2 function.
 *
 * @note The message is printed in the format "Adapter is: 0x%x \n\r ".
 */
void TxMsg_Adatper_Change(void)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_Adapter))
	{
		static const char msgAC[] = "Adapter is: 0x%x \n\r ";
		my_print2(0, msgAC, (UINT16)u8SMART_ADAPTER_ID);
	}
}

/**
 * @brief Handles and logs changes in the PS (Power State or Protocol State).
 *
 * This function checks if the PS change message flag is set. If the current PS value
 * (u8DPLX) differs from the last recorded value, it updates the last value and logs
 * the change using my_print2. The log includes the new PS value and the cause of the change.
 *
 * @param cause The reason or cause code for the PS change.
 */
void TxMsg_PS_Change(UINT8 cause)
{
	UINT8 show = 0;
	static UINT8 last_ps = 0xff;

	if (IS_MASK_SET(u8Uart_Msg_IO_Flag,Msg_PS_Chg))
	{
		if (last_ps != u8DPLX)
		{
			last_ps =u8DPLX;
			show = 1;
		}
	}

	if (show)
	{
		static const char msgPS[] = "ps chg = 0x%x (0x%x )";
		my_print2(0, msgPS, (unsigned int)u8DPLX,(unsigned int)cause);
	}
}

/**
 * @brief Sends periodic UART messages every 1000 milliseconds (1 second).
 *
 * This function checks if the UART message status is set to polling mode.
 * If so, it sends a "1 second" marker message via UART. It then transmits
 * battery, temperature, and charger information messages.
 *
 * Functions called:
 * - my_print2(): Sends a formatted string via UART.
 * - TxMsg_BatteryInformation(): Sends battery information message.
 * - TxMsg_TempInformation(): Sends temperature information message.
 * - TxMsg_ChargerInformation(): Sends charger information message.
 *
 * Preconditions:
 * - The UART message status variable (u8Uart_Msg_Status) must be properly maintained.
 *
 * Note:
 * - This function is intended to be called every 1000ms (1 second).
 */
void TxMsg_1000mS(void)
{
	if (IS_MASK_SET(u8Uart_Msg_Status,Msg_Sts_Polling))
	{
		static const char msgTime[] = "--- 1_sec --- \n\r ";
		my_print2(0, msgTime);
	}

	TxMsg_BatteryInformation();
	TxMsg_TempInformation();
	TxMsg_ChargerInformation();
}

/**
 * @brief Transmits a UART debug message for specific I/O port writes.
 *
 * This function checks if the specified I/O port and corresponding message flag are enabled.
 * If so, it prints a formatted debug message indicating the port and value written.
 *
 * @param port The I/O port address being written to.
 * @param val  The value being written to the I/O port.
 *
 * The function supports the following port groups and their respective flags:
 *   - 0x62 or 0x66: uses Msg_IO_6266 flag
 *   - 0x68 or 0x6C: uses Msg_IO_686C flag
 *   - 0x60 or 0x64: uses Msg_IO_6064 flag
 *
 * The message is printed only if the corresponding flag in u8Uart_Msg_IO_Flag is set.
 */
void TxMsg_IO(UINT8 port, UINT8 val)
{
	UINT8 show = 0;

	if (port==0x62||port==0x66)
	{
		if (IS_MASK_SET(u8Uart_Msg_IO_Flag,Msg_IO_6266))
		{
			show = 1;
		}
	}
	else if (port==0x68||port==0x6C)
	{
		if (IS_MASK_SET(u8Uart_Msg_IO_Flag,Msg_IO_686C))
		{
			show = 1;
		}
	}
	else if (port==0x60||port==0x64)
	{
		if (IS_MASK_SET(u8Uart_Msg_IO_Flag,Msg_IO_6064))
		{
			show = 1;
		}
	}

	if (show)
	{
		static const char msgIO[] = "IO_W %xH:0x%x \n\r ";
		my_print2(0, msgIO, (unsigned int)port,(unsigned int)val);
	}
}

/**
 * @brief Transmits a message buffer over UART for PD interrupt messages.
 *
 * This function checks if the PD (Power Delivery) message device mask is set.
 * If set, it prints a "PD_INT:" header followed by the contents of the provided buffer
 * in hexadecimal format, separated by commas, and ends with a newline.
 *
 * @param buf Pointer to the buffer containing the message data to transmit.
 * @param len Length of the buffer to transmit.
 */
void TxMsg_Pd_int(UINT8 *buf, UINT8 len)
{
	UINT8 i ;

	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_PD))
	{
		static const char msgPDInt[] = "0x%b, ";
		my_print2(0,"PD_INT: ");

		for (i = 0 ; i < len ; i++)
		{
			my_print2(0, msgPDInt, buf[i]);
		}

		my_print2(0," \n\r ");
	}
}


#if(MMIO_ECRAM_Support)
/**
 * @brief Sends a formatted message indicating the value read from an ECRAM address via UART.
 *
 * This function formats and transmits a message containing the specified ECRAM address and its corresponding value.
 *
 * @param address The ECRAM address that was read.
 * @param value The value read from the specified ECRAM address.
 */
void TxMsg_MMIO_ECRAM_Read(UINT8 address, UINT8 value)
{
	static const char msgMMR[] = "MMR ECRAM:0x%xH is %x \n\r ";
	my_print2(0, msgMMR, address, value);
}

/**
 * @brief Sends a formatted message indicating a write operation to the ECRAM via MMIO.
 *
 * This function prints a message containing the ECRAM address and value being written,
 * using a predefined message format. The message is sent using the `my_print2` function.
 *
 * @param address The ECRAM address to which the value is being written.
 * @param value The value to write to the specified ECRAM address.
 */
void TxMsg_MMIO_ECRAM_Write(UINT8 address, UINT8 value)
{
	static const char msgMMW[] = "MMW ECRAM:0x%xH is %x \n\r ";
	my_print2(0, msgMMW, address, value);
}

#endif

#else	/* UART_DEBUG not enable */

const UINT8 uart_tag = 'u';

#endif
