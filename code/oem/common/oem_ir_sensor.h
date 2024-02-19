/*
 * TITLE: OEM_MMB.H - OEM_MMB.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_MMB_H
#define OEM_MMB_H

typedef struct ThermalInitTablt
{
	UINT8    	cmd;       	/* thermal init. command */
	UINT16   	value;      /* value of command */
	UINT8    	R_Or_W;     /* 0: read byte, 1: write byte */
} sThermalInitTablt;

extern UINT8 InitThermalChip_TI_TMP007(void);
extern UINT8 ReadIRThermalID(void);
extern UINT8 InitThermalChip(void);

#endif

