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

extern void TxMsg_1000mS(void);

/////////MMIO Message/////////
#if (MMIO_ECRAM_Support)
	void TxMsg_MMIO_ECRAM_Read(UINT8 address, UINT8 value);
	void TxMsg_MMIO_ECRAM_Write(UINT8 address, UINT8 value);
#endif


void TxMsg_Fan1_Duty(UINT16 Value);
void TxMsg_Fan2_Duty(UINT16 Value);
void TxMsg_SYS_I(UINT16 Value);
void TxMsg_Adatper_Change(void);
void TxMsg_Smbus_Data_Buf(UINT8 *buf, WORD len);
void TxMsg_PS_Change(UINT8 cause);
void TxMsg_IO(UINT8 port, UINT8 val);
void TxMsg_Pd_int(UINT8 *buf, UINT8 len);
void TxMsg_NewLine(void);

#endif
