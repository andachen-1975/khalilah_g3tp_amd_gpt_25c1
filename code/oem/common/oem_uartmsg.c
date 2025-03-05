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

void TxMsg_NewLine(void)
{
	static const char msgLine[] = "\n\r";
	my_print2(0, msgLine);
}

/*
 * CPU_Temp & u8THERMISTORx_TEMP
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

void TxMsg_IR_Temp(UINT8 Value)
{
	static const char msgIR[] = "IR_T:%d \n\r ";
	my_print2(0, msgIR, Value);
}

void TxMsg_Thermistor_Temp(UINT8 Value1, UINT8 Value2, UINT8 Value3)
{
	static const char msgTM[] = "TM6_T:%d, TM5_T:%d, TM4_T:%d \n\r ";
	my_print2(0, msgTM, Value1, Value2, Value3);
}

/*
 *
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

/*
 * Battery Information
 */
void TxMsg_Bat_RSOC(UINT8 Value)
{
	static const char msgRSOC[] = "BAT1_RSOC:%d \n\r ";
	my_print2(0, msgRSOC, Value);
}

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

/*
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

/*
 *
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


/*
 * Show smart charger information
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

/*
 * Fan Information
 */
void TxMsg_Fan1_Duty(UINT16 Value)
{
	static const char msgFan1[] = "Fan1 Duty: %d, ";
	my_print2(0, msgFan1, Value);
}

void TxMsg_Fan2_Duty(UINT16 Value)
{
	static const char msgFan2[] = "Fan2 Duty: %d, ";
	my_print2(0, msgFan2, Value);
}

/*
 * Power workload
 */
void TxMsg_SYS_I(UINT16 Value)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_Power))
	{
		static const char msgSYSI[] = "Sys_W:%d \n\r ";
		my_print2(0, msgSYSI, Value);
	}
}

/*
 *
 */
void TxMsg_Adatper_Change(void)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_Adapter))
	{
		static const char msgAC[] = "Adapter is: 0x%x \n\r ";
		my_print2(0, msgAC, (UINT16)u8SMART_ADAPTER_ID);
	}
}

/*
 *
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

/*
 *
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


/*
 * MMIO Message
 */
#if(MMIO_ECRAM_Support)
void TxMsg_MMIO_ECRAM_Read(UINT8 address, UINT8 value)
{
	static const char msgMMR[] = "MMR ECRAM:0x%xH is %x \n\r ";
	my_print2(0, msgMMR, address, value);
}

void TxMsg_MMIO_ECRAM_Write(UINT8 address, UINT8 value)
{
	static const char msgMMW[] = "MMW ECRAM:0x%xH is %x \n\r ";
	my_print2(0, msgMMW, address, value);
}

#endif

#else	/* UART_DEBUG not enable */

const UINT8 uart_tag = 'u';

#endif
