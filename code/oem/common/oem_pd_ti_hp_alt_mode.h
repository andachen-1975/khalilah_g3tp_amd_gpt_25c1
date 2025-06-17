/*
 * TITLE: OEM_PDTI_HP_ALT_MODE.H - OEM_PDTI_HP_ALT_MODE.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_PD_HP_ALT_MODE_H
#define OEM_PD_HP_ALT_MODE_H

#if ((TYPEC_PD_TYPE & TI_PD) && HP_ALT_MODE_SUPPORT)
	extern void PD_HPALT_VWireDataParser(UINT8 portID);
	extern void TiPDHPAltModeHandlerT100ms(UINT8 portID);
	extern void PD_HPAltPwrBtnHandler(UINT8 portID);

	extern UINT8 PD_HPALT_SetVDMsBuf(UINT8 portID, UINT8 *MSG, UINT8 bSize);
	extern void PD_ClearHPALTVariables(UINT8 portID);
	extern void Hook_SyncPWRLED_Status(UINT8 portID, UINT8 pwr_state);
	extern void PD_SetHOOKPWRConfig(UINT8 portID, UINT8 pwr_state);
	extern UINT8 TiPDGetPowerButtonPressed(void);
	extern void TiPDSetPowerButtonRelease(void);

#endif //HP_ALT_MODE_SUPPORT

#endif
