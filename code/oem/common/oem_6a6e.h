/*
 * TITLE: OEM_6A6E.H - OEM_PM3.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_PMC3_H
#define OEM_PMC3_H

extern void service_pm3(void);
extern void PMC3Output(UINT8 value);
extern void PMC3SetDataCounter(UINT8 cunt);

extern void PMC3_Cmd_60(void);
extern void PMC3_Cmd_61(void);
extern void PMC3_Cmd_62(void);
extern void PMC3_Cmd_63(void);
extern void PMC3_Cmd_64(void);
extern void PMC3_Cmd_65(void);
extern void PMC3_Cmd_66(void);
extern void PMC3_Cmd_67(void);
extern void PMC3_Cmd_68(void);
extern void PMC3_Cmd_69(void);
extern void PMC3_Cmd_6A(void);
extern void PMC3_Cmd_6B(void);
extern void PMC3_Cmd_6C(void);
extern void PMC3_Cmd_6D(void);
extern void PMC3_Cmd_6E(void);
extern void PMC3_Cmd_6F(void);

extern void PMC3_Data_60(void);
extern void PMC3_Data_61(void);
extern void PMC3_Data_62(void);
extern void PMC3_Data_63(void);
extern void PMC3_Data_64(void);
extern void PMC3_Data_65(void);
extern void PMC3_Data_66(void);
extern void PMC3_Data_67(void);
extern void PMC3_Data_68(void);
extern void PMC3_Data_69(void);
extern void PMC3_Data_6A(void);
extern void PMC3_Data_6B(void);
extern void PMC3_Data_6C(void);
extern void PMC3_Data_6D(void);
extern void PMC3_Data_6E(void);
extern void PMC3_Data_6F(void);

extern void EnablePMC4IBFInt(void);
extern void service_pm4(void);

#endif
