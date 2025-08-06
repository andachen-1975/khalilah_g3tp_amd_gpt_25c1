/*
 * TITLE: OEM_686C.H - OEM_PM2.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_686C_H
#define OEM_686C_H

#define GET_PD_FW_RAM_START                 0xF0
#define GET_PD_FW_RAM_LENGTH                0xF1
#define READ_PD_DUAL_FW                     0x01
#define READ_PD_NEED_ENTER_STORAGE_MODE     0x02
#define PD_DUMP_TOOL_START                  0x03
#define PD_DUMP_TOOL_STOP                   0x04
#define PD_FW_UPDATE_START		            0x5A
#define PD_FW_UPDATE_STOP		            0xA5



extern void service_pm2(void);
extern void Hook_68Port(UINT8 pPM2Cmd);
extern void Hook_6CPort(UINT8 pPM2Cmd);
extern void PM2_Cmd_B1(void);
extern void PM2_Cmd_B0(void);

#endif
