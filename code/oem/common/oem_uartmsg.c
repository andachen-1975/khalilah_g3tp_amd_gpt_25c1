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
/*
 * CPU_Temp & u8THERMISTORx_TEMP
 */
void UartMsg_CPU_Temp(UINT16 Value)
{
	my_print2(0,"CPU_T:%d \n\r ",Value);
}

void UartMsg_Thermistor1_Temp(UINT16 Value)
{
	my_print2(0,"Thrm1_T:%d \n\r ",Value);
}

void UartMsg_Thermistor2_Temp(UINT16 Value)
{
	my_print2(0,"Thrm2_T:%d \n\r ",Value);
}

/*
 *
 */
void UartMsg_TempInformation()
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_Temperature))
	{
		if (SystemNotS5)
		{
			UartMsg_CPU_Temp(u8CPU_TEMP);						//u8CPU_TEMP
			UartMsg_Thermistor1_Temp(u8THERMISTOR1_TEMP);		//Thermistor_Temp
			UartMsg_Thermistor2_Temp(u8THERMISTOR2_TEMP);		//u8THERMISTOR1_TEMP
		}
	}
}

/*
 * Battery Information
 */
void UartMsg_Bat_RSOC(UINT8 Value)
{
	ECWTemp0 = 0;
	ECWTemp0 = 	Value;
	my_print2(0,"RSOC:%d \n\r ",ECWTemp0);
}

void UartMsg_Bat_Current(UINT16 Value)
{
	if ((Value&0x8000)==0x8000)
	{
		my_print2(0,"B_Curr:-%d mA \n\r ",(((~Value)+1)));
	}
	else
	{
		my_print2(0,"B_Curr:%d mA \n\r ",Value);
	}
}

void UartMsg_Bat_Volt(UINT16 Value)
{
	my_print2(0,"B_Volt:%d mV \n\r ",Value);
}

/*
 *
 */
void UartMsg_BatteryInformation(void)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_Battery))
	{
		UartMsg_Bat_RSOC(u8BAT1_Rsoc);			/* RSOC */
		UartMsg_Bat_Current(u16BAT1_Rate);	/* Battery Current */
		UartMsg_Bat_Volt(u16BAT1_Volt);			/* Battery Volt */
	}
}

/*
 *
 */
void UartMsg_Charger_Register(UINT8 reg, UINT16 Value)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_Charger))
	{
		my_print2(0,"C_0x%x",reg);
		my_print2(0,": 0x%x \n\r ", Value);
	}
}


/*
 * Show smart charger information
 */
void UartMsg_ChargerInformation()
{
	if (IS_MASK_SET(u8Uart_Msg_Device, Msg_Charger))
	{
		if (IS_MASK_SET(u8BAT1_State, bat_charging))
		{
#ifdef ISL95522
			UartMsg_Charger_Register(SBC_C_CHG_I,u16SBC_R_Charge_Current);
			UartMsg_Charger_Register(SBC_C_CHG_V,u16SBC_R_Charge_Voltage);
			UartMsg_Charger_Register(SBC_C_INPUT_CURR,u16SBC_R_Input_Current);
			UartMsg_Charger_Register(SBC_C_CTRL2,u16SBC_R_Control2);
			UartMsg_Charger_Register(SBC_C_CTRL1,u16SBC_R_Control1);
			UartMsg_Charger_Register(SBC_C_AC_PHOT,u16SBC_R_AC_Prochot);
			UartMsg_Charger_Register(SBC_C_DC_PHOT,u16SBC_R_DC_Prochot);
#endif
#ifdef BQ24800
			UartMsg_Charger_Register(SBC_C_CHG_I,u16SBC_R_Charge_Current);
			UartMsg_Charger_Register(SBC_C_CHG_V,u16SBC_R_Charge_Voltage);
			UartMsg_Charger_Register(SBC_C_INPUT_CURR,u16SBC_R_Input_Current);
			UartMsg_Charger_Register(SBC_C_OPTION0,u16SBC_CHG_OPTION0);
			UartMsg_Charger_Register(SBC_C_OPTION1,u16SBC_CHG_OPTION1);
			UartMsg_Charger_Register(SBC_C_OPTION2,u16SBC_CHG_OPTION2);
			UartMsg_Charger_Register(SBC_C_OPTION3,u16SBC_CHG_OPTION3);
			UartMsg_Charger_Register(SBC_C_PROCHOT0,u16SBC_PHOT_OPTION0);
			UartMsg_Charger_Register(SBC_C_PROCHOT1,u16SBC_PHOT_OPTION1);
#endif
		}
	}
}

/*
 * Fan Information
 */
void UartMsg_Fan1_Duty(UINT16 Value)
{
#ifdef UART_DEBUG
	//my_print2(0,"MsgOut_Fan1_Duty:  %d \n ",Value);
#endif
}

void UartMsg_Fan2_Duty(UINT16 Value)
{
#ifdef UART_DEBUG
	//my_print2(0,"MsgOut_Fan2_Duty:  %d \n ",Value);
#endif
}

/*
 * Power workload
 */
void UartMsg_SYS_I_AVERAGE(UINT16 Value)
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_Power))
	{
		my_print2(0,"Sys_W:%d \n\r ",Value);
	}
}

/*
 *
 */
void MsgOutAdatperChg()
{
	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_Adapter))
	{
		my_print2(0,"Adapter is: 0x%x \n\r ",(UINT16)u8Smart_Adapter_Id);
	}
}

/*
 *
 */
void UartMsg_PS_Chg(UINT8 cause)
{
	UINT8 show = 0;
	static UINT8 last_ps = 0xff;

	if (IS_MASK_SET(u8Uart_Msg_IO_Flag,Msg_PS_Chg))
	{
		if (last_ps != u8PowerState_Now)
		{
			last_ps =u8PowerState_Now;
			show = 1;
		}
	}

	if (show)
	{
		my_print2(0,"ps chg = 0x%x (0x%x )",(unsigned int)u8PowerState_Now,(unsigned int)cause);
	}
}

/*
 *
 */
void UartMsg_1000mS(void)
{
	if (IS_MASK_SET(u8Uart_Msg_Status,Msg_Sts_Polling))
	{
		my_print2(0,"1 Sec\n\r ");
	}

	UartMsg_BatteryInformation();
	UartMsg_TempInformation();
	UartMsg_ChargerInformation();
}

void UartMsg_IO(UINT8 port, UINT8 val)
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
		my_print2(0,"P%x i : 0x%x \n\r ",(unsigned int)port,(unsigned int)val);
	}
}

void UartMsg_Pd_int(UINT8 *buf, UINT8 len)
{
	UINT8 i ;

	if (IS_MASK_SET(u8Uart_Msg_Device,Msg_PD))
	{
		my_print2(0,"PD_INT: ");

		for (i = 0 ; i < len ; i++)
		{
			my_print2(0,"0x%b, ", buf[i]);
		}

		my_print2(0," \n\r ");
	}
}


/*
 * MMIO Message
 */
#if(MMIO_ECRAM_Support)
void UartMsg_MMIO_ECRAM_Read(UINT16 Value)
{
#ifdef UART_DEBUG
	my_print2(0,"Read: %x \n\r ",(Value));
#endif
}

void UartMsg_MMIO_ECRAM_Read_Place(UINT16 Value)
{
#ifdef UART_DEBUG
	my_print2(0,"R_place:0x %x \t",(Value));
#endif
}

void UartMsg_MMIO_ECRAM_Write(UINT16 Value)
{
#ifdef UART_DEBUG
	my_print2(0,"Write: %x \n\r ",(Value));
#endif
}

void UartMsg_MMIO_ECRAM_Write_Place(UINT16 Value)
{
#ifdef UART_DEBUG
	my_print2(0,"W_place:0x %x \t",(Value));
#endif
}
#endif

#else

const UINT8 uart_tag = 'u';

#endif
