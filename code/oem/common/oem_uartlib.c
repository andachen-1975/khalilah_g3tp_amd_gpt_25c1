/*-----------------------------------------------------------------------------
 * TITLE: Oem_UartLib.C
 *
 * Author :
 *
 * Note : These functions are reference only.
 *        Please follow your project software specification to do some modification.
 *---------------------------------------------------------------------------*/

#include "..\include.h"
#include "oem_include.h"
#include <stdarg.h>
#include <stdio.h>

/*
 * Local Parameter Process Definition
 */

#define UART_FROM_KSI5

#ifndef UART_FROM_KSI5
	/*Baudrate is 460800 bps, not support in ksi5 */
	#define UART_HIGH_SPEED_MODE
#else
	/*Baudrate is 115200 bps, switch KSI5/GPE6 */
#endif

//#define FORCE_ONESHOT_UART_TXD
#define FORCE_ONEBYTE_UART_TXD




#ifdef UART_DEBUG

/**************************************************
u8Uart_Status = 0x02  => uart initdone
u8Uart_Status = 0x1A  => set tx from ksi5 => 0x12
u8Uart_Status = 0x2A  => set tx from txd  => 0x22
****************************************************/


/**
 * @brief Handles UART data transmission and output channel switching.
 *
 * This function manages the UART transmission buffer by sending data if available.
 * It checks if the UART head and tail pointers are different, indicating data is ready to be sent.
 * If data is sent successfully, the head pointer is incremented and wrapped around if necessary.
 *
 * When compiled with UART_FROM_KSI5 defined, the function also manages UART output channel selection.
 * It checks and updates status flags to switch the UART output between different hardware channels,
 * such as KSI5 and GPE6, by setting or clearing specific control register bits.
 *
 * The function ensures that the UART output is correctly routed based on the current status flags,
 * and that the transmission buffer is processed efficiently.
 */
void Uart_Center(void)
{
	//..... delay....20 ms timer base.
	if (u8Uart_Head!=u8Uart_Tail)
	{
		if (UartSendData(PrintBuf[u8Uart_Head]))
		{
			u8Uart_Head++;
		}

		if (u8Uart_Head>=Print_Buf_Len)
		{
			u8Uart_Head = 0;
		}
	}

#ifdef UART_FROM_KSI5

	if (IS_MASK_CLEAR(u8Uart_Status,UartOutputChg))
	{
		return;
	}

	CLEAR_MASK(u8Uart_Status,UartOutputChg);

	if (IS_MASK_SET(u8Uart_Status,UartOutFromKSI))
	{
		if (IS_MASK_CLEAR(GCR34,UARTTXDKSI5))
		{
			SET_MASK(GCR34,UARTTXDKSI5);
		}
	}
	else
	{
		if (IS_MASK_SET(GCR34,UARTTXDKSI5))
		{
			CLEAR_MASK(GCR34,UARTTXDKSI5);
		}
	}

	if (IS_MASK_SET(u8Uart_Status,UartOutFromGPE6))
	{
		if (IS_MASK_CLEAR(GCR15,TXDPSEL))
		{
			GPCRE6=ALT;
			SET_MASK(GCR15,TXDPSEL);//TXDPSEL , GPE6 select TXD as its alt function.
		}
	}
	else
	{
		if (IS_MASK_SET(GCR15,TXDPSEL))
		{
			GPCRE6=PORTE6_CTRL;
			CLEAR_MASK(GCR15,TXDPSEL);
		}
	}

#endif	/* END OF (UART_FROM_KSI5) */
}

/**
 * @brief Initializes the UART message interface.
 *
 * This function configures the UART hardware and related registers for message communication.
 * The initialization process depends on whether UART_FROM_KSI5 is defined:
 * - If UART_FROM_KSI5 is defined, it sets up the UART using KSI5-specific registers and settings.
 * - Otherwise, it configures the standard UART1 interface, with optional high-speed mode if UART_HIGH_SPEED_MODE is defined.
 *
 * The function performs the following actions:
 * - Configures clock gating and pin multiplexing for UART operation.
 * - Sets baud rate and buffer length.
 * - Initializes UART control registers for transmission and reception.
 * - Resets UART message buffer head and tail pointers.
 * - Sets the UART message status to polling mode.
 *
 * @note This function uses several hardware-specific macros and register definitions.
 *       Ensure that the appropriate macros (e.g., SET_MASK, CLEAR_MASK) and register
 *       definitions are available in the project.
 */
void UartMsgInit(void)
{
#ifdef UART_FROM_KSI5
	//run time switch
	//GPCRE6=ALT;
	//SET_MASK(GCR15,TXDPSEL);//TXDPSEL , GPE6 select TXD as its alt function.
	//SET_MASK(GCR34,UARTTXDKSI5);
	RSTDMMC|=BIT2;			// UART1 belong to EC control
	CLEAR_MASK(AUTOCG,BIT5);	//Clr clock gating auto
	CLEAR_MASK(GCR3,BIT5);	// NO TURN OFF UART1 related pin when VCC Power-Down
	//DBG_UART_SCON = 0x52;
	DBG_UART_SCON = 0x40;
	DBG_UART_TMOD = 0x20;
	DBG_UART_SCTRL = 0x80;
	DBG_UART_CKCON = 0x04;
	DBG_UART_TH1R = 0xFF;
	DBG_UART_TCON = 0x40;
	u8Uart_Head = 0;
	u8Uart_Tail = 0;
#else
	CLEAR_MASK(AUTOCG,BIT6);    // Clr clock gating auto
	CLEAR_MASK(GCR1,BIT0+BIT1);
	SET_MASK(GCR1,BIT0);		// ENABLE SIN0/SOUT0
	//CLEAR_MASK(GCR8,BIT3+BIT2);
	//SET_MASK(GCR8,BIT2);		// ENABLE SIN1/SOUT1
	CLEAR_MASK(GCR3,BIT4);		// NO TURN OFF UART1 related pin when VCC Power-Down
	CLEAR_MASK(GCR6,BIT0+BIT1);
	SET_MASK(GCR6,BIT1);		// ENABLE SOUT0
	RSTDMMC|=BIT3;				// UART1 belong to EC control
#ifdef UART_HIGH_SPEED_MODE
	SET_MASK(UART1_ECSPMR,UART1ECSPMR_ECHS);
	UART1_LCR = 0x80;			// DLAB = 1
	UART1_DLM = 0x80;			// Enable read/write Baud Rate
	UART1_DLL = 0x01;			// Enable read/write Baud Rate
#else
	//1. Set baudrate
	UART1_LCR = 0x80;			// DLAB = 1
	UART1_DLM = 0x00;			// Enable read/write Baud Rate
	UART1_DLL = 0x01;			// Set baud rate = 115200
	//UART1_DLL = 0x0C;			// Set baud rate = 9600
	//UART1_DLL = 0x03;			// Set baud rate = 38400
#endif
	//2. Set Bufferlength
	UART1_LCR = 0x03;			// DLAB = 0, Word length = 8 bit
	UART1_MCR = BIT2;       	// Enable OUT1
	GPCRE6 = ALT;
	SET_MASK(GCR15,TXDPSEL);		// TXDPSEL , GPE6 select TXD as its alt function.
	u8Uart_Head = 0;
	u8Uart_Tail = 0;
#endif	/* END OF (UART_FROM_KSI5) */
	SET_MASK(u8Uart_Msg_Status,Msg_Sts_Polling);
}

/**
 * @brief Sends a single byte of data over the UART interface.
 *
 * This function transmits the specified byte via UART. The implementation
 * depends on the UART source configuration (UART_FROM_KSI5 macro).
 * It checks if the UART transmit buffer is ready before sending the data.
 *
 * @param bTxData The byte of data to be transmitted.
 * @return UINT8 Returns 1 if the data was sent successfully or if the UART is ready.
 *               Returns 0 if the UART transmit buffer is not ready (in the non-KSI5 case).
 */
UINT8 UartSendData(UINT8 bTxData)
{
#ifdef UART_FROM_KSI5

	if (IS_MASK_CLEAR(GCR34,UARTTXDKSI5))
	{
		return 1;
	}

	DBG_UART_SCON = 0x40;
	DBG_UART_SBUFR = bTxData;
#else

	if (IS_MASK_CLEAR(GCR15,TXDPSEL)||(GPCRE6 != ALT))	// TXDPSEL , GPE6 select TXD as its alt function.
	{
		return 1;
	}

	if (!(UART1_LSR&0x20))
	{
		return 0;    // Wait
	}

	UART1_RBR = bTxData;
	//WNCKR = 0x00;               // Delay 15.26 us
#endif
	return 1;
}

/**
 * @brief Waits until the UART transmit buffer is empty.
 *
 * This function checks if the UART transmit buffer is ready for new data to be sent.
 * Depending on the configuration (UART_FROM_KSI5 defined or not), it selects the appropriate
 * hardware registers and conditions to determine if the UART is ready. If the UART is not
 * configured or not selected as the alternate function, the function returns immediately.
 * Otherwise, it waits for a short period (approximately 15.26 microseconds per iteration)
 * until the transmit buffer is empty or a timeout (66 iterations) occurs.
 *
 * @note The function uses hardware-specific registers and macros, and may include a short delay
 *       loop to allow the hardware to update its status.
 */
static void wait_empty(void)
{
	WORD cnt = 0;
#ifdef UART_FROM_KSI5

	if (IS_MASK_CLEAR(GCR34,UARTTXDKSI5))
	{
		return;
	}

	//DelayXms(1);
	do
	{
		/* Delay 15.26 us */
		WNCKR = 0x00;
	}
	while (((cnt++)<66) && (!(DBG_UART_SCON&BIT1)));

#else

	if (IS_MASK_CLEAR(GCR15,TXDPSEL)||(GPCRE6 != ALT))	// TXDPSEL , GPE6 select TXD as its alt function.
	{
		return;
	}

	do
	{
		/* Delay 15.26 us */
		WNCKR = 0x00;
	}
	while (((cnt++)<66)&&(!(UART1_LSR&0x20)));

#endif
}

/**
 * @brief Sends a byte to the UART transmit buffer or directly via UART, depending on configuration.
 *
 * This function handles UART transmission by either sending the byte immediately (one-shot mode)
 * or buffering it for transmission. The behavior is controlled by the UartOneShotFlg flag,
 * which can be set or cleared by compile-time macros FORCE_ONESHOT_UART_TXD and FORCE_ONEBYTE_UART_TXD.
 *
 * - In one-shot mode, the function waits for the UART to be empty and sends the byte directly.
 * - In buffered mode, the byte is added to a circular buffer. If the buffer is full,
 *   it waits for the UART to be empty, sends the oldest byte, and updates the buffer pointers.
 *
 * @param a The byte to be sent or buffered for UART transmission.
 * @return Always returns 0.
 */
UINT8 putBuf(UINT8 a)
{
	//WORD cnt = 0;
#ifdef FORCE_ONESHOT_UART_TXD
	SET_MASK(u8Uart_Status,UartOneShotFlg);
#endif
#ifdef FORCE_ONEBYTE_UART_TXD
	CLEAR_MASK(u8Uart_Status,UartOneShotFlg);
#endif

	if (IS_MASK_SET(u8Uart_Status,UartOneShotFlg))
	{
		wait_empty();
		UartSendData(a);
	}
	else
	{
		PrintBuf[u8Uart_Tail++]=a;

		if (u8Uart_Tail>=Print_Buf_Len)
		{
			u8Uart_Tail = 0;
		}

		if (u8Uart_Tail == u8Uart_Head)
		{
			wait_empty();

			if (UartSendData(PrintBuf[u8Uart_Head]))
			{
				u8Uart_Head++;
			}

			if (u8Uart_Head>=Print_Buf_Len)
			{
				u8Uart_Head = 0;
			}

			wait_empty();
		}
	}

	return 0;
}

/**
 * @brief Converts an unsigned integer to a string representation in the specified base and outputs it.
 *
 * This function takes an unsigned integer value and converts it to its string representation
 * in the given base (e.g., 10 for decimal, 16 for hexadecimal). The resulting characters are
 * sent to the output buffer in the correct order using the putBuf function.
 *
 * @param num  The unsigned integer to be converted and output.
 * @param base The base for conversion (e.g., 10 for decimal, 16 for hexadecimal).
 */
void putInt(unsigned int num,unsigned char base)
{
	UINT8 len;
	UINT8 tmp[8];
	const CBYTE digits[16] = "0123456789ABCDEF";
	len = 0;

	if (num == 0)
	{
		tmp[len++] = '0';
	}
	else
	{
		while (num != 0)
		{
			//tmp[len++] = digits[(((unsigned long) num) % (unsigned) base)];
			tmp[len++] = digits[(num%base)];
			num = num / base;
		}
	}

	while (len-- > 0)
	{
		putBuf(tmp[len]);
	}
}


/**
 * @brief Prints formatted output to UART with optional "one-shot" buffer handling.
 *
 * This function provides a printf-like interface for sending formatted strings
 * over UART. It supports format specifiers for integers (decimal and hexadecimal),
 * characters, and strings. If the "OneShot" parameter is set, it will first flush
 * any pending data in the UART print buffer before printing the new message.
 *
 * Supported format specifiers:
 *   - %d, %D : unsigned integer (decimal)
 *   - %x, %X : unsigned integer (hexadecimal)
 *   - %b, %B : unsigned integer (hexadecimal, same as %x)
 *   - %c, %C : character
 *   - %s, %S : string
 *
 * @param OneShot If non-zero, flushes the UART print buffer before printing.
 * @param formt   Format string (similar to printf).
 * @param ...     Additional arguments corresponding to the format string.
 *
 * @note
 * - If UART is not initialized (UartInitDone not set), the function returns immediately.
 * - If FORCE_ONEBYTE_UART_TXD is defined, OneShot is forced to 0.
 * - The function uses a circular buffer for UART output.
 * - Internal buffer and status variables (u8Uart_Status, u8Uart_Head, u8Uart_Tail, PrintBuf, Print_Buf_Len)
 *   must be defined elsewhere.
 */
void my_print2(UINT8 OneShot, const char *formt,...)
{
	UINT8 i;
	va_list ap;

	if (IS_MASK_CLEAR(u8Uart_Status,UartInitDone))
	{
		return;
	}

#ifdef FORCE_ONEBYTE_UART_TXD
	OneShot = 0;
#endif

	if (OneShot)
	{
		SET_MASK(u8Uart_Status,UartOneShotFlg);

		if (u8Uart_Head!=u8Uart_Tail)
		{
			for (i = u8Uart_Head ; i!=u8Uart_Tail ; i++)
			{
				putBuf(PrintBuf[u8Uart_Head]);
				u8Uart_Head++;

				if (u8Uart_Head>=Print_Buf_Len)
				{
					u8Uart_Head = 0;
				}
			}
		}
	}

	va_start(ap, formt);

	while (*formt!= '\0')
	{
		if (*formt =='%')
		{
			formt++;

			switch (*formt)
			{
			case 'd':
			case 'D':
				putInt(va_arg(ap,unsigned int),10);
				break;

			case 'c':
			case 'C':
				putBuf(va_arg(ap, int));
				break;

			case 's':
			case 'S':
			{
				char *ch = va_arg(ap, char*);

				while (*ch)
				{
					putBuf(*ch);
					ch++;
				}
			}
			break;

			case 'x':
			case 'X':
				putInt(va_arg(ap,unsigned int),16);
				break;

			case 'b':
			case 'B':
				putInt(va_arg(ap,unsigned int),16);
				break;

			default :
				break;
			}
		}
		else
		{
			putBuf(*formt) ;
		}

		formt++;
	}

	va_end(ap);

	if (OneShot)
	{
		CLEAR_MASK(u8Uart_Status,UartOneShotFlg);
	}
}

#else
#ifdef SUPPORT_PNP_UART1
/**
 * @brief Initializes UART1 for message communication.
 *
 * This function configures the necessary registers to enable UART1 functionality,
 * including setting alternate functions for the relevant pins, enabling UART1,
 * disabling power-down gating, enabling UART1 SOUT0/SIN0, and configuring the TXD pin.
 * It also disables automatic clock gating for UART1, asserts EC side control,
 * resets UART1, and initializes the UART1 controller with a baud rate of 115200.
 *
 * Registers and actions involved:
 * - Sets GPCRE6 to ALT function for UART1.
 * - Enables UART1 via GCR1.
 * - Disables UART1 VCC power-down gating via GCR3.
 * - Enables UART1 SOUT0/SIN0 via GCR6.
 * - Enables UART1 SOUT0/SIN0/RTS0 via GCR8.
 * - Enables UART1 TXD pin via GCR15.
 * - Disables automatic clock gating for UART1 via AUTOCG.
 * - Asserts EC side control via RSTDMMC.
 * - Resets UART1 via RSTC4.
 * - Initializes UART1 with 115200 baud rate using NS16550_init.
 */
void UartMsgInit(void)
{
	/* UART1 ALT Funcntion Enable */
	/* Enable by test tool or manual
	  GPCRE6 = ALT;
	  GPCRC7 = ALT;
	  */
	GPCRE6 = ALT;
	/* Uart 1 Enable, EC Side control */
	GCR1 |= 0x01;
	GCR3 &= ~(1 << 4); 	/* UART1 VCC power down gating disable */
	GCR6 &= 0xFC;
	GCR6 |= 0x02; 		/* UART1 SOUT0 enable */
	GCR8 |= 0x01; 		/* UART1 enable SOUT0/SIN0/RTS0 */
	GCR15 |= TXDPSEL; 	/* UART1 TXD pin enable */
	CLEAR_MASK(AUTOCG, BIT6);
	/* EC Side control */
	SET_MASK(RSTDMMC, BIT3);
	/* reset uart1 */
	RSTC4 = 0x02;
	NS16550_init(0, 115200);
}
#endif	/* END OF (SUPPORT_PNP_UART1) */
#endif	/* END OF (UART_DEBUG) */

