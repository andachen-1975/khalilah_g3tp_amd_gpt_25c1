/*
 * TITLE: OEM_PS2.H - OEM_PS2.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_PS2_H
#define OEM_PS2_H

#define InternalTB_Disable  0x01
#define InternalTB_Enable   0x00
extern BYTE Hook_DisableInternalTB(void);

#ifdef ITPD_DRIVER_ACK_SUPPORT
	extern void Hook_ECRespondtoMouseDriver(void);
#endif

extern void Hook_service_ps2(BYTE ps2_channel, BYTE ps2_data);
extern void Hook_DisablePS2Port_0(void);
//extern void Hook_DisablePS2Port_1(void);
//extern void Hook_DisablePS2Port_2(void);
extern void Hook_EnablePS2Port_0(void);
//extern void Hook_EnablePS2Port_1(void);
//extern void Hook_EnablePS2Port_2(void);
extern void Hook_TPOnlyLowLevelFunc(void);
extern void ECControlTP(void);
extern void CheckTPOnOff(void);
extern void TPOffCheck(void);
extern void ChkTouchpadVendor(void);
BYTE oem_check_ps2_in_Sx(BYTE channel);



#endif
