/*-----------------------------------------------------------------------------
 * TITLE: OEM_MAX6958.C
 *
 * Author :
 *
 * Description :
 * 	The file use to initialize MAX6958 and send PORT 80H value to debug card
 *
 *---------------------------------------------------------------------------*/
/* Include all header file */
#include "..\include.h"
#include "oem_include.h"

/*-----------------------------------------------------------------------------
 * Local Parameter Process Definition
 *---------------------------------------------------------------------------*/
#define DEBUG_MAX6958                	FALSE

/*-----------------------------------------------------------------------------
 * Depends on parameter definition
 *---------------------------------------------------------------------------*/
#if (DEBUG_MAX6958)
	#define P80RamDebug(x)          RamDebug(x)
#else
	#define P80RamDebug(x)          {}
#endif

#if (EC_PORT_80H_DEBUG_MAXIM6958)
/*
 *
 */
void MAX6958_init(void)
{
	ECBTemp1 = 0x00;                  // Set "Shutdown mode"

	if (bRWSMBus(MAX6958_Channel, SMbusWB, MAX6958_ADDR, MAX6958_CMD_CONFIG, &ECBTemp1, SMBus_NoPEC))
	{
	}

	CLEAR_MASK(u8MAX6958_Flag, (p80_init_sta1 + p80_init_sta2 + p80_init_sta1_err + p80_init_sta2_err));
}

void EC80PortDebugSendByte_MAX6958(UINT8 byte)
{
	UINT8 num;
	num = byte;

	if (IS_MASK_CLEAR(u8MAX6958_Flag, (p80_init_sta1 + p80_init_sta1_err)))
	{
		ECBTemp1 = 0x03;                            //Decode mode Digit0-Digit1 only.

		if (bRWSMBus(MAX6958_Channel, SMbusWB, MAX6958_ADDR, MAX6958_CMD_DECODE, &ECBTemp1, SMBus_NoPEC))
		{
			SET_MASK(u8MAX6958_Flag, p80_init_sta1);
		}
		else
		{
			SET_MASK(u8MAX6958_Flag, p80_init_sta1_err);
		}
	}

	if (IS_MASK_SET(u8MAX6958_Flag, p80_init_sta1)
			&& IS_MASK_CLEAR(u8MAX6958_Flag, (p80_init_sta2 + p80_init_sta2_err)))
	{
		ECBTemp1 = 0x01;                               // Set Normal Operation

		if (bRWSMBus(MAX6958_Channel, SMbusWB, MAX6958_ADDR, MAX6958_CMD_CONFIG, &ECBTemp1, SMBus_NoPEC))
		{
			SET_MASK(u8MAX6958_Flag, p80_init_sta2);
		}
		else
		{
			SET_MASK(u8MAX6958_Flag, p80_init_sta2_err);
		}
	}

	if (IS_MASK_SETS(u8MAX6958_Flag, (p80_init_sta1 + p80_init_sta2)))
	{
		ECBTemp1 = (num >> 4);

		if (bRWSMBus(MAX6958_Channel, SMbusWB, MAX6958_ADDR, MAX6958_CMD_DIGIT_0, &ECBTemp1, SMBus_NoPEC))
		{
		}

		ECBTemp1 = (num & 0x0F);

		if (bRWSMBus(MAX6958_Channel, SMbusWB, MAX6958_ADDR, MAX6958_CMD_DIGIT_1, &ECBTemp1, SMBus_NoPEC))
		{
		}
	}
}
#endif
