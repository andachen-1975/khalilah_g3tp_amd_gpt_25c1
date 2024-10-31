/*
 * TITLE: OEM_6064.H - OEM_6064.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_6064_H
#define OEM_6064_H

#define T_AD_AE_DELAY_TIME			150
#define T_AD_AE_S3_DELAY_TIME		10


extern void Hook_60PortDebug(void);
extern void Hook_64PortDebug(void);
extern void Hook_60Port(UINT8 KBCData);
extern void Hook_64Port(UINT8 KBCCmd);

#if (HOST_OBF_WA)                   		// OBF
	extern void ResetKBCModule(void);
	extern void MonitorHostOBF(void);
#endif

extern void Hook_Keyboard_Cmd(BYTE kbcmd);
extern void Hook_Keyboard_Cmd_Parameter(BYTE kbcmdp);


#endif  /* OEM_6064_H */

