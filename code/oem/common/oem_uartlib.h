/*-----------------------------------------------------------------------------
 * TITLE: OEM_BANK3_Func.H
 *
 * Author : Dino
 *
 * Note : These functions are reference only.
 *        Please follow your project software specification to do some modification.
 *---------------------------------------------------------------------------*/
#ifndef OEM_UARTLIB_H
#define OEM_UARTLIB_H


#ifdef UART_DEBUG
	void UartMsgInit(void);
	void Uart_Center(void);
	UINT8 UartSendData(UINT8 bTxData);
#endif
void my_print2(UINT8 OneShot, char *formt, ...);

#endif