/**
 * @copyright Copyright (c) Quanta Computer Inc.
 *
 * @brief
 * This function implements the OEM 5V standby (STB) control for low power design.
 * It is responsible for managing the 5V standby power rail, ensuring efficient power
 * consumption in standby mode. The function is designed to minimize power usage
 * by enabling or disabling the 5V STB supply based on system requirements.
 *
 * @details
 * - Controls the 5V standby power rail according to OEM specifications.
 * - Integrates with system power management to reduce overall power consumption.
 * - Ensures reliable transition between active and standby states.
 * - Intended for use in embedded systems requiring low power standby operation.
 * - All rights reserved by Quanta Computer Inc.
 */

//*****************************************************************************
// Include all header file
#include "..\include.h"
#include "oem_include.h"

#ifdef SUP_5VSTB_RST

/**
 * @brief Controls the 5V standby (STB) power based on shutdown cause.
 *
 * This function follows the X3D design. As confirmed with HP HW Ward,
 * it handles the long press Watchdog Timer (WDT) reset condition.
 * If the shutdown cause indicates a power switch timeout (SC_ECPWRSWTimeOut),
 * the function resets the 5V STB power by turning it off, waiting for 30 ms,
 * and then turning it back on.
 */
void OEM_5VSTB_CTRL(void)
{
	// follow up X3D design.
	// As confirm with HP HW Ward, it's do with long press WDT reset condition.
	if ((u8SHUTDOWN_CAUSE == SC_ECPWRSWTimeOut)
#ifdef SUP_BBR_DEBUG_WA
			|| (u8SHUTDOWN_CAUSE == SC_ExtWatchDog)
#endif
	   )
	{
		// Reset 5V STB power.
		P_5VSTB_OFF();
		DelayXms(30);
		P_5VSTB_ON();
#ifdef RTK_PD_RECONNECT_WA
		SET_MASK(asPDDataS[PD_Port1].FlowVar[1],rtSet_reconnector);
		SET_MASK(asPDDataS[PD_Port2].FlowVar[1],rtSet_reconnector);
#endif
	}
}
#endif //SUP_5VSTB_RST
