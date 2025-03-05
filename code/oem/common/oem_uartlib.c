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

#endif
}

/*
 *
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
#endif
	SET_MASK(u8Uart_Msg_Status,Msg_Sts_Polling);
}

//==============================================================================
// Name:        UartSendData
// Descript:    Send data from THR register
//==============================================================================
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
#else
/*
 *
 */
#ifdef SUPPORT_PNP_UART1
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
	GCR6 |= 0x03; 		/* UART1 SOUT0/SIN0 enable */
	GCR8 |= 0x01; 		/* UART1 enable SOUT0/SIN0/RTS0 */
	GCR15 |= TXDPSEL; 	/* UART1 TXD pin enable */
	CLEAR_MASK(AUTOCG, BIT6);
	/* EC Side control */
	SET_MASK(RSTDMMC, BIT3);
	/* reset uart1 */
	RSTC4 = 0x02;
	NS16550_init(0, 115200);
}
#endif
#endif

