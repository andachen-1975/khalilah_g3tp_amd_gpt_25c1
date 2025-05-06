/**
 * @file oem_anx74xx.c
 * @brief Implementation of OEM-specific functionality for the ANX74xx chipset.
 *
 * This file contains the code necessary to interface with and manage the
 * ANX74xx chipset in an OEM-specific context. It includes functions for
 * initialization, configuration, and communication with the chipset.
 *
 * Copyright (c) 2024 Quanta Computer Corp. All rights reserved.
 *
 * This software is provided "as is," without warranty of any kind, express or
 * implied, including but not limited to the warranties of merchantability,
 * fitness for a particular purpose, and noninfringement. In no event shall the
 * authors or copyright holders be liable for any claim, damages, or other
 * liability, whether in an action of contract, tort, or otherwise, arising
 * from, out of, or in connection with the software or the use or other
 * dealings in the software.
 */

/* Include all header file */
#include "..\include.h"
#include "oem_include.h"

/*-----------------------------------------------------------------------------
 * Local Parameter Process Definition
 *---------------------------------------------------------------------------*/
#define DEBUG_ANX74XX                	FALSE

/*-----------------------------------------------------------------------------
 * Depends on parameter definition
 *---------------------------------------------------------------------------*/
#if (DEBUG_ANX74XX)
	#define Anx74xxRamDebug(x)          RamDebug(x)
#else
	#define Anx74xxRamDebug(x)          {}
#endif

const ANX74XX_FW Anx74XX_Reg_Tbl[] =
{
	{ANX74XX_ENTER,   	0xA2,   0x7E,   0xC6},
	{0x01,      		0x1C,   0x15,	0x00},
	{0x02,      		0x1D,   0x01,	0x00},
	{0x03,      		0x1E,   0x20,	0x00},
	{0x04,      		0x1F,   0x93,	0x00},
	{0x05,      		0x20,   0x34,	0x00},
	{0x06,      		0x21,   0x63,	0x00},
	{0x07,      		0x22,   0x48,	0x00},
	{0x08,      		0x23,   0x93,	0x00},
	{0x09,      		0x24,   0x5C,	0x00},
	{0x0A,      		0x25,   0x93,	0x00},
	{0x0B,      		0x26,   0x22,	0x00},
	{0x0c,      		0x27,   0xFE,	0x00},
	{0x0D,      		0x28,   0x36,	0x00},
	{0x0E,      		0x29,   0xFE,	0x00},
	{0x0F,      		0x2A,   0x4A,	0x00},
	{0x10,      		0x2B,   0xFE,	0x00},
	{0x11,      		0x2C,   0x5E,	0x00},
	{0x12,      		0x2D,   0xFE,	0x00},
	{0x13,      		0x2E,   0x24,	0x00},
	{0x14,      		0x2F,   0x50,	0x00},
	{0x15,      		0x30,   0x38,	0x00},
	{0x16,      		0x31,   0x50,	0x00},
	{0x17,      		0x32,   0x4C,	0x00},
	{0x18,      		0x33,   0x50,	0x00},
	{0x19,      		0x34,   0x60,	0x00},
	{0x1A,      		0x35,   0x50,	0x00},
	{0x1B,      		0x36,   0x21,	0x00},
	{0x1C,      		0x37,   0x2E,	0x00},
	{0x1D,      		0x38,   0x35,	0x00},
	{0x1E,      		0x39,   0x2E,	0x00},
	{0x1F,      		0x3A,   0x49,	0x00},
	{0x20,      		0x3B,   0x2E,	0x00},
	{0x21,      		0x3C,   0x5D,	0x00},
	{0x22,      		0x3D,   0x2E,	0x00},
	{ANX74XX_EXIT,      0x00,   0x00,   0x00},
};

/**
 * @brief Manages the ANX74XX device by handling read and write events.
 *
 * This function checks the event status flags for read and write operations
 * related to the ANX74XX device. If a read event is detected, it clears the
 * corresponding flag and invokes the function to read the EQ settings. Similarly,
 * if a write event is detected, it clears the corresponding flag and invokes the
 * function to write the EQ settings.
 *
 * @note Ensure that the event status flags (`u8EVENT_STATUS`) and the associated
 * bit masks (`bit_anx74xx_rd` and `bit_anx74xx_wr`) are properly defined and
 * updated elsewhere in the code.
 */
void Anx74xxManager(void)		// NEED TO CHECK
{
	if (IS_MASK_SET(u8EVENT_STATUS,bit_anx74xx_rd))
	{
		CLEAR_MASK(u8EVENT_STATUS,bit_anx74xx_rd);
		Anx74xxReadEqSetting();
	}

	if (IS_MASK_SET(u8EVENT_STATUS,bit_anx74xx_wr))
	{
		CLEAR_MASK(u8EVENT_STATUS,bit_anx74xx_wr);
		Anx74xxWriteEqSetting();
	}
}

/**
 * @brief Reads the EQ (Equalizer) settings from the ANX74XX device.
 *
 * This function initializes the necessary command and data for reading
 * the EQ settings from the ANX74XX device. It sets up the command, address,
 * and data values from the `Anx74XX_Reg_Tbl` table and triggers the operation
 * by setting the appropriate flag. Debugging information is also logged
 * using the `Anx74xxRamDebug` function.
 *
 * @note The function assumes that the `Anx74XX_Reg_Tbl` table and other
 *       required variables (e.g., `u8Anx74xx_Cmd`, `u8Amx7484_Index`, etc.)
 *       are properly defined and initialized elsewhere in the code.
 *
 * @global u8Anx74xx_Cmd       Command variable for ANX74XX operations.
 * @global u8Amx7484_Index     Index for accessing the `Anx74XX_Reg_Tbl` table.
 * @global u8Anx74xx_Fail_Times Counter for tracking operation failures.
 * @global ANX74XX_DATA[]      Array for storing command, address, and data values.
 * @global u8SMBus3_Flag2      Flag variable for SMBus operations.
 * @global F_ANX74XX_OP1       Mask for triggering ANX74XX operation.
 *
 * @param None
 * @return None
 */
void Anx74xxReadEqSetting(void)
{
	//	IO_ANX748XX_I2C_ON();
	u8Anx74xx_Cmd=ANX74XX_CMD_READ;
	u8Amx7484_Index=0;
	u8Anx74xx_Fail_Times=0;
	ANX74XX_DATA[0] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_cmd;
	ANX74XX_DATA[1] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_addr;
	ANX74XX_DATA[2] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data0;
	ANX74XX_DATA[3] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data1;
	SET_MASK(u8SMBus3_Flag2,F_ANX74XX_OP1);
	Anx74xxRamDebug(0x50);
}

/**
 * @brief Writes EQ (Equalizer) settings to the ANX74XX device.
 *
 * This function initializes the necessary parameters and data for writing
 * EQ settings to the ANX74XX device. It prepares the command, address, and
 * data values from the `Anx74XX_Reg_Tbl` table and sets the appropriate
 * flags for the SMBus operation. Additionally, it invokes a debugging
 * function for RAM debugging.
 *
 * @note The function assumes that the `Anx74XX_Reg_Tbl` table and other
 *       required variables (e.g., `u8Anx74xx_Cmd`, `u8Anx74xx_Fail_Times`,
 *       `u8Amx7484_Index`, `ANX74XX_DATA`, `u8SMBus3_Flag2`) are defined
 *       and initialized elsewhere in the code.
 *
 * @pre Ensure that the ANX74XX device is properly initialized and ready
 *      for communication.
 *
 * @post The EQ settings are written to the ANX74XX device, and the
 *       debugging function is called with a fixed parameter (0x58).
 *
 * @param None
 *
 * @return None
 */
void Anx74xxWriteEqSetting(void)
{
	//	IO_ANX748XX_I2C_ON();
	u8Anx74xx_Cmd=ANX74XX_CMD_WRITE;
	u8Anx74xx_Fail_Times=0;
	u8Amx7484_Index=0;
	ANX74XX_DATA[0] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_cmd;
	ANX74XX_DATA[1] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_addr;
	ANX74XX_DATA[2] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data0;
	ANX74XX_DATA[3] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data1;
	SET_MASK(u8SMBus3_Flag2,F_ANX74XX_OP1);
	Anx74xxRamDebug(0x58);
}

/**
 * @brief Sets the operation mode 1 flag for the ANX74XX device and performs a RAM debug operation.
 *
 * This function sets the F_ANX74XX_OP2 flag in the u8SMBus3_Flag2 register to indicate
 * that operation mode 1 is active. It then calls the Anx74xxRamDebug function with a
 * specific parameter (0x51) to perform a RAM debug operation.
 *
 * @note Ensure that the SMBus and ANX74XX device are properly initialized before calling this function.
 */
void Anx74xxOpMode1_OK(void)
{
	SET_MASK(u8SMBus3_Flag2,F_ANX74XX_OP2);
	Anx74xxRamDebug(0x51);
}

/**
 * @brief Sets the ANX74XX operation mode to mode 2 and performs a RAM debug operation.
 *
 * This function sets a specific flag in the SMBus3 flag register to indicate
 * that the ANX74XX operation mode 3 is active. It then calls the
 * `Anx74xxRamDebug` function with a predefined parameter to perform a RAM
 * debug operation.
 *
 * @note Ensure that the SMBus3 flag register and the `Anx74xxRamDebug`
 *       function are properly initialized before calling this function.
 */
void Anx74xxOpMode2_OK(void)
{
	SET_MASK(u8SMBus3_Flag2,F_ANX74XX_OP3);
	Anx74xxRamDebug(0x52);
}

/**
 * @brief Handles the operation mode 3 for the ANX74XX device.
 *
 * This function processes the ANX74XX operation mode 3 based on the current
 * state of the ANX74XX_DATA array and performs the necessary actions for
 * entering or exiting the mode. It also handles read and write commands
 * for the ANX74XX device.
 *
 * @details
 * - If the mode is ANX74XX_ENTER:
 *   - Increments the `u8Amx7484_Index`.
 *   - Checks if the current index matches the mode command in the
 *     `Anx74XX_Reg_Tbl` table.
 *   - Depending on the value of `u8Anx74xx_Cmd`, performs the following:
 *     - For `ANX74XX_CMD_READ`:
 *       - Sets the read address and command in `ANX74XX_DATA`.
 *       - Sets the `F_ANX74XX_RD1` flag in `u8SMBus3_Flag3`.
 *       - Calls `Anx74xxRamDebug` with a debug code of 0x53.
 *     - For `ANX74XX_CMD_WRITE`:
 *       - Sets the write data, address, and command in `ANX74XX_DATA`.
 *       - Sets the `F_ANX74XX_WR1` flag in `u8SMBus3_Flag2`.
 *       - Calls `Anx74xxRamDebug` with a debug code of 0x54.
 * - If the mode is ANX74XX_EXIT:
 *   - Resets the mode in `ANX74XX_DATA[0]` to `ANX74XX_IDLE`.
 *   - Optionally turns off the ANX74XX I2C interface (commented out).
 *
 * @note This function relies on global variables and external dependencies
 * such as `Anx74XX_Reg_Tbl`, `u8SMBus3_Flag2`, `u8SMBus3_Flag3`, and
 * `Anx74xxRamDebug`.
 */
void Anx74xxOpMode3_OK(void)
{
	switch (ANX74XX_DATA[0])
	{
	case ANX74XX_ENTER :
		u8Amx7484_Index++;

		if (u8Amx7484_Index == Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_cmd)
		{
			switch (u8Anx74xx_Cmd)
			{
			case ANX74XX_CMD_READ :
				ANX74XX_DATA[1] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_addr;
				ANX74XX_DATA[2] = ANX74XX_CMD_READ;
				SET_MASK(u8SMBus3_Flag3,F_ANX74XX_RD1);
				Anx74xxRamDebug(0x53);
				break;

			case ANX74XX_CMD_WRITE :
				ANX74XX_DATA[1] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data0;
				ANX74XX_DATA[2] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_addr;
				ANX74XX_DATA[3] = ANX74XX_CMD_WRITE;
				SET_MASK(u8SMBus3_Flag2,F_ANX74XX_WR1);
				Anx74xxRamDebug(0x54);
				break;
			}
		}

		break;

	case ANX74XX_EXIT :
		ANX74XX_DATA[0]=ANX74XX_IDLE;
		//IO_ANX74XX_I2C_OFF();
		break;
	}
}

/**
 * @brief Writes Mode 1 OK status to the ANX74XX device.
 *
 * This function sets the F_ANX74XX_WR2 flag in the SMBus3_Flag2 register
 * and performs a debug operation by writing a specific value (0x55)
 * to the ANX74XX device's RAM for debugging purposes.
 *
 * @note Ensure that the SMBus3_Flag2 and Anx74xxRamDebug are properly
 *       initialized and configured before calling this function.
 */
void Anx74xxWriteMode1_OK(void)
{
	SET_MASK(u8SMBus3_Flag2,F_ANX74XX_WR2);
	Anx74xxRamDebug(0x55);
}

/**
 * @brief Writes a specific mode to the ANX74XX device and performs debugging.
 *
 * This function sets a flag to indicate a write operation to the ANX74XX device
 * and calls a debugging function with a predefined parameter.
 *
 * @note Ensure that the SMBus3 flag and debugging mechanisms are properly initialized
 *       before calling this function.
 */
void Anx74xxWriteMode2_OK(void)
{
	SET_MASK(u8SMBus3_Flag2,F_ANX74XX_WR3);
	Anx74xxRamDebug(0x56);
}

/**
 * @brief Updates the ANX74XX device configuration based on the current mode and index.
 *
 * This function increments the `u8Amx7484_Index` and updates the `ANX74XX_DATA` array
 * with the corresponding mode command, address, and data from the `Anx74XX_Reg_Tbl`.
 * Depending on the mode command, it performs specific actions:
 *
 * - Default case:
 *   - If the current index matches the mode command, it sets the mode data, address,
 *     and write command in `ANX74XX_DATA`.
 *   - Sets the `F_ANX74XX_WR1` flag in `u8SMBus3_Flag2`.
 *   - Calls `Anx74xxRamDebug` with a debug code of `0x57`.
 *
 * - `ANX74XX_EXIT` case:
 *   - Sets the mode address, data0, and data1 in `ANX74XX_DATA`.
 *   - Sets the `F_ANX74XX_OP1` flag in `u8SMBus3_Flag2`.
 *   - Calls `Anx74xxRamDebug` with a debug code of `0x5F`.
 *
 * @note This function assumes that `u8Amx7484_Index` and `ANX74XX_DATA` are properly
 *       initialized and that `Anx74XX_Reg_Tbl` contains valid data for the current index.
 */
void Anx74xxWriteMode3_OK(void)
{
	u8Amx7484_Index++;
	ANX74XX_DATA[0] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_cmd;

	switch (ANX74XX_DATA[0])
	{
	default:
		if (u8Amx7484_Index == ANX74XX_DATA[0])
		{
			ANX74XX_DATA[1] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data0;
			ANX74XX_DATA[2] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_addr;
			ANX74XX_DATA[3] = ANX74XX_CMD_WRITE;
			SET_MASK(u8SMBus3_Flag2,F_ANX74XX_WR1);
			Anx74xxRamDebug(0x57);
		}

		break;

	case ANX74XX_EXIT:
		ANX74XX_DATA[1] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_addr;
		ANX74XX_DATA[2] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data0;
		ANX74XX_DATA[3] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data1;
		SET_MASK(u8SMBus3_Flag2,F_ANX74XX_OP1);
		Anx74xxRamDebug(0x5F);
		break;
	}
}

/**
 * @brief Reads the Mode 1 status of the ANX74XX device and performs debugging.
 *
 * This function sets a specific flag in the SMBus3 flag register to indicate
 * that the ANX74XX Mode 1 read operation is in progress. It then calls the
 * debugging function `Anx74xxRamDebug` with a predefined parameter.
 *
 * @note Ensure that the SMBus3 flag register and the debugging function are
 * properly initialized before calling this function.
 */
void Anx74xxReadMode1_OK(void)
{
	SET_MASK(u8SMBus3_Flag3,F_ANX74XX_RD2);
	Anx74xxRamDebug(0x59);
}

/**
 * @brief Reads the mode 2 status of the ANX74XX device and performs debugging.
 *
 * This function sets a specific flag in the SMBus3 flag register to indicate
 * that the ANX74XX mode 2 read operation is in progress. It also calls the
 * debugging function `Anx74xxRamDebug` with a predefined value for further
 * processing or logging.
 *
 * @note Ensure that the SMBus3 flag register and the debugging function are
 * properly initialized before calling this function.
 */
void Anx74xxReadMode2_OK(void)
{
	SET_MASK(u8SMBus3_Flag3,F_ANX74XX_RD3);
	Anx74xxRamDebug(0x5A);
}

/**
 * @brief Reads and processes data for the ANX74XX device in Mode 3.
 *
 * This function performs a series of operations to read and validate data
 * from the ANX74XX device. It updates internal state variables and sets
 * appropriate flags for further processing.
 *
 * @details
 * - Compares the current mode data with the expected value from the ANX74XX
 *   register table. If they do not match, increments the failure counter.
 * - Advances the index to the next register in the table.
 * - Prepares the ANX74XX_DATA array with the appropriate command, address,
 *   and data values based on the current mode.
 * - Sets specific flags to indicate the type of operation to be performed.
 * - Calls debugging functions to log the operation for diagnostic purposes.
 *
 * @note
 * - The function uses a switch-case structure to handle different commands
 *   and operations.
 * - The `ANX74XX_EXIT` case prepares data for exiting the current mode.
 * - The default case handles read operations and validates the index.
 *
 * @param None
 * @return None
 */
void Anx74xxReadMode3_OK(void)
{
	if (Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data0!=ANX74XX_DATA[3])
	{
		u8Anx74xx_Fail_Times++;
	}

	u8Amx7484_Index++;
	ANX74XX_DATA[0] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_cmd;

	switch (ANX74XX_DATA[0])
	{
	default:
		if (ANX74XX_DATA[0] == u8Amx7484_Index)
		{
			ANX74XX_DATA[1] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_addr;
			ANX74XX_DATA[2] = ANX74XX_CMD_READ;
			SET_MASK(u8SMBus3_Flag3,F_ANX74XX_RD1);
			Anx74xxRamDebug(0x5B);
		}

		break;

	case ANX74XX_EXIT:
		ANX74XX_DATA[1] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_addr;
		ANX74XX_DATA[2] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data0;
		ANX74XX_DATA[3] = Anx74XX_Reg_Tbl[u8Amx7484_Index].mode_data1;
		SET_MASK(u8SMBus3_Flag2,F_ANX74XX_OP1);
		Anx74xxRamDebug(0x5F);
		break;
	}
}

/**
 * @brief Handles the failure operation mode for the ANX74XX device.
 *
 * This function is called when the ANX74XX device enters a failure mode.
 * It performs debugging by writing a specific value (0x5C) to the ANX74XX
 * RAM for diagnostic purposes and increments the failure counter.
 *
 * @note Ensure that the failure counter `u8Anx74xx_Fail_Times` is properly
 * initialized before calling this function.
 */
void Anx74xxOpMode_Fail(void)
{
	Anx74xxRamDebug(0x5C);
	u8Anx74xx_Fail_Times++;
}

/**
 * @brief Handles the failure mode for the ANX74XX device.
 *
 * This function is called when the ANX74XX device enters a failure mode.
 * It performs debugging by calling `Anx74xxRamDebug` with a specific code
 * and increments the failure counter `u8Anx74xx_Fail_Times`.
 *
 * Note: Some commented-out code suggests additional operations or data
 * handling that might be relevant for future implementations or debugging.
 */
void Anx74xxWriteMode_Fail(void)
{
	Anx74xxRamDebug(0x5D);
	u8Anx74xx_Fail_Times++;
}

/**
 * @brief Handles the failure mode for the Anx74xx device.
 *
 * This function is called when the Anx74xx device enters a failure mode.
 * It performs debugging by calling the `Anx74xxRamDebug` function with a
 * specific debug code (0x5E) and increments the failure counter
 * (`u8Anx74xx_Fail_Times`).
 *
 * @note Ensure that the failure counter `u8Anx74xx_Fail_Times` is properly
 *       initialized before calling this function.
 */
void Anx74xxReadMode_Fail(void)
{
	Anx74xxRamDebug(0x5E);
	u8Anx74xx_Fail_Times++;
}