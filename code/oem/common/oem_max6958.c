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
/**
 * @brief Initializes the MAX6958 device by configuring it into shutdown mode.
 *
 * This function sets the MAX6958 device to shutdown mode by writing 0x00 to its configuration register
 * via SMBus. It then clears specific initialization and error status flags.
 *
 * Steps performed:
 * 1. Sets the configuration byte to 0x00 to enable shutdown mode.
 * 2. Writes the configuration to the MAX6958 device using the SMBus write byte protocol.
 * 3. Clears the initialization and error status flags for the MAX6958.
 *
 * Dependencies:
 * - Uses global variables: ECBTemp1, u8MAX6958_Flag.
 * - Relies on external functions/macros: bRWSMBus(), CLEAR_MASK().
 * - Uses constants/macros: MAX6958_Channel, SMbusWB, MAX6958_ADDR, MAX6958_CMD_CONFIG, SMBus_NoPEC,
 *   p80_init_sta1, p80_init_sta2, p80_init_sta1_err, p80_init_sta2_err.
 */
void MAX6958_init(void)
{
	ECBTemp1 = 0x00;                  // Set "Shutdown mode"

	if (bRWSMBus(MAX6958_Channel, SMbusWB, MAX6958_ADDR, MAX6958_CMD_CONFIG, &ECBTemp1, SMBus_NoPEC))
	{
	}

	CLEAR_MASK(u8MAX6958_Flag, (p80_init_sta1 + p80_init_sta2 + p80_init_sta1_err + p80_init_sta2_err));
}

/**
 * @brief Sends a debug byte to the MAX6958 display via SMBus.
 *
 * This function initializes the MAX6958 display if necessary and sends a single byte
 * for debug purposes. The byte is split into two nibbles and sent to the corresponding
 * digit registers of the MAX6958. Initialization is performed only once, and status
 * flags are used to track the initialization state and errors.
 *
 * @param byte The 8-bit value to send to the MAX6958 display.
 *
 * The function performs the following steps:
 * 1. Checks if the MAX6958 decode mode is initialized; if not, attempts to initialize it.
 * 2. Checks if the MAX6958 is set to normal operation mode; if not, attempts to set it.
 * 3. If initialization is successful, sends the high nibble to Digit 0 and the low nibble to Digit 1.
 *
 * Status flags (u8MAX6958_Flag) are used to track initialization and error states.
 * Communication with the MAX6958 is performed via the bRWSMBus function.
 */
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
