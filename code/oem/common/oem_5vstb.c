//*****************************************************************************
//
//  com_5vstb.c
//
//  Copyright (c) 2012-
//
//  Created on: 2012/11/21
//
//      Author:
//
//		Due to the 5VSTB power IC latch issue, it can't recover on its own.
//		Therefore, the EC will reset the power IC via the 5VSTB_RST pin if the power button is pressed for more than 12 seconds."
//
//*****************************************************************************

//*****************************************************************************
// Include all header file
#include "..\include.h"
#include "oem_include.h"

#ifdef SUP_5VSTB_RST

//*****************************************************************************
void OEM_5VSTB_CTRL(void)
{
	// follow up X3D design.
	// As confirm with HP HW Ward, it's do with long press WDT reset condition.
	if (u8SHUTDOWN_CAUSE == SC_ECPWRSWTimeOut)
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
