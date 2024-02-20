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


void Uart_Center(void)
{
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
}

/*
 *
 */
void UartMsgInit(void)
{
	CLEAR_MASK(AUTOCG,BIT6);    // Clr clock gating auto
	CLEAR_MASK(GCR1,BIT0+BIT1);
	SET_MASK(GCR1,BIT0);		// ENABLE SIN0/SOUT0
	//CLEAR_MASK(GCR8,BIT3+BIT2);
	//SET_MASK(GCR8,BIT2);		// ENABLE SIN1/SOUT1
	CLEAR_MASK(GCR3,BIT4);		// NO TURN OFF UART1 related pin when VCC Power-Down
	CLEAR_MASK(GCR6,BIT0+BIT1);
	SET_MASK(GCR6,BIT1);		// ENABLE SOUT0
	RSTDMMC|=BIT3;				// UART1 belong to EC control
	//1. Set baudrate
	UART1_LCR = 0x80;			// DLAB = 1
	UART1_IER = 0x00;			// Enable read/write Baud Rate
	UART1_RBR = 0x01;			// Set baud rate = 115200
	//UART1_DLL = 0x0C;			// Set baud rate = 9600
	//UART1_DLL = 0x03;			// Set baud rate = 38400
	//2. Set Bufferlength
	UART1_LCR = 0x03;			// DLAB = 0, Word length = 8 bit
	UART1_MCR = BIT2;       	// Enable OUT1
	GPCRE6 = ALT;
	SET_MASK(GCR15,BIT7);		// TXDPSEL , GPE6 select TXD as its alt function.

	u8Uart_Head = 0;
	u8Uart_Tail = 0;
}

//==============================================================================
// Name:        UartSendData
// Descript:    Send data from THR register
//==============================================================================
UINT8 UartSendData(UINT8 bTxData)
{
	if (!(UART1_LSR&0x20))
	{
		return 0;    // Wait
	}

	UART1_RBR = bTxData;
	//WNCKR = 0x00;               // Delay 15.26 us
	return 1;
}

static void wait_empty(void)
{
	WORD cnt = 0;

	cnt = 0;

	do
	{
		cnt++;
	}
	while ((cnt<5000)&&(!(UART1_LSR&0x20)));
}

UINT8 putBuf(UINT8 a)
{
	WORD cnt = 0;

	if (IS_MASK_SET(u8Uart_Status,UartOneShotFlg))
	{
		if (!(UART1_LSR&0x20))
		{
			return 0;    // Wait
		}

		UART1_RBR = a;

		do
		{
			cnt++;
		}
		while ((cnt<5000)&&(!(UART1_LSR&0x20)));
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
//Base : 10,16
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


void my_print2(UINT8 OneShot, char *formt,...)
{

	UINT8 i;
	va_list ap;

	if (IS_MASK_CLEAR(u8Uart_Status,UartInitDone))
	{
		return;
	}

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


#if 0
void my_print(char *formt, ...)
{
	UINT8 temp;
	va_list arg;
	va_start(arg, formt);

	//const char *start=formt;
	while (*formt!= '\0')
	{
		if (*formt =='%')
		{
			formt++;

			switch (*formt)
			{
			case 'd':
			case 'D':
				//putInt(va_arg(arg, int),10);
				//temp = va_arg(arg, int);
				UartTstd = va_arg(arg,unsigned int);
				putInt(UartTstd,10);
				break;

			case 'c':
			case 'C':
				putBuf(va_arg(arg, char));
				break;

			case 's':
			case 'S':
			{
				/*puts(va_arg(arg, char*));*/
				char *ch = va_arg(arg, char*);

				while (*ch)
				{
					putBuf(*ch);
					ch++;
				}
			}
			break;

			case 'x':
			case 'X':
				//putInt(va_arg(arg, int),16);
				//temp = va_arg(arg, int);
				UartTstd = va_arg(arg,unsigned int);
				putInt(UartTstd,16);
				break;

			//case 'f':{
			//    float a=(float)va_arg(arg,double);
			//    printf("%f",a);
			//}
			//break;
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

	va_end(arg);
}
#endif
#endif

