/*-----------------------------------------------------------------------------
 * TITLE: OEM_BANK3_Func.H
 *
 * Author : Dino
 *
 * Note : These functions are reference only.
 *        Please follow your project software specification to do some modification.
 *---------------------------------------------------------------------------*/
#ifndef OEM_UARTMSG_H
#define OEM_UARTMSG_H

extern void UartMsg_1000mS(void);

/////////MMIO Message/////////
#if (MMIO_ECRAM_Support)
	void UartMsg_MMIO_ECRAM_Read(WORD Value);
	void UartMsg_MMIO_ECRAM_Read_Place(WORD Value);
	void UartMsg_MMIO_ECRAM_Write(WORD Value);
	void UartMsg_MMIO_ECRAM_Write_Place(WORD Value);
#endif


void UartMsg_Fan1_Duty(WORD Value);
void UartMsg_Fan2_Duty(WORD Value);
void UartMsg_SYS_I_AVERAGE(WORD Value);
void MsgOut_CPU_Temp(WORD Value);
void MsgOut_Thermistor1_Temp(WORD Value);
void MsgOut_Thermistor2_Temp(WORD Value);
void MsgOutAdatperChg();
void MsgOut_Smbus_data(UINT8 *buf, WORD len);
void UartMsg_PS_Chg(UINT8 cause);
void UartMsg_IO(UINT8 port, UINT8 val);
void MsgOut_Pwrbtn(UINT8 press);
void UartMsg_Pd_int(UINT8 *buf, UINT8 len);

#endif
