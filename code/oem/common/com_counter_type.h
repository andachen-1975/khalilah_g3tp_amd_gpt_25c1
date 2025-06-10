/**
 * @file
 * @copyright Copyright (c) Quanta Computer Inc. All rights reserved.
 * 
 * @brief
 * This header file defines the OEM counter types for eRPMC (Enhanced Remote Power Management Controller).
 * It provides enumerations, macros, and data structures necessary for tracking and managing various
 * hardware counters specific to Quanta OEM implementations.
 *
 * @details
 * The OEM counter types specified in this file are used for monitoring, diagnostics, and telemetry
 * purposes within the eRPMC firmware and associated management tools. These definitions are intended
 * for integration with Quanta's proprietary hardware and software solutions, and may not be compatible
 * with third-party systems.
 *
 * @note
 * Redistribution or modification of this file is prohibited without explicit permission from Quanta Computer Inc.
 */

#ifndef OEM_COUNTER_TYPE_H
#define OEM_COUNTER_TYPE_H


//*****************************************************************************
typedef volatile struct sPAGE_INFO
{
	BYTE Select; // 1, counter page select
	BYTE Control; // 1, counter page need erase flag
	// WORD Pattern; // 2, data
	BYTE Pattern; // 1, data
	DWORD Address; // 4
} tsPAGE_INFO;

//*****************************************************************************
#endif
