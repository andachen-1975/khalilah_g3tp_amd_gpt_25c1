/*-----------------------------------------------------------------------------
 * TITLE: OEM_MAX6958.H
 * Description : define MAX 6958 register and function header
 * Author :
 *
 *---------------------------------------------------------------------------*/

#ifndef OEM_MAX6958_H
#define OEM_MAX6958_H

#if (EC_PORT_80H_DEBUG_MAXIM6958)
	#define MAX6958_Channel         SMbusCh2
	#define MAX6958_ADDR            0x70  // MAX6958A address is 0x70; MAX6958B address is 0x72.
	#define MAX6958_CMD_DECODE      0x01
	#define MAX6958_CMD_CONFIG      0x04
	#define MAX6958_CMD_DIGIT_0     0x20
	#define MAX6958_CMD_DIGIT_1     0x21

	extern void MAX6958_init(void);
	extern void EC80PortDebugSendByte_MAX6958(UINT8 byte);

#endif

#endif