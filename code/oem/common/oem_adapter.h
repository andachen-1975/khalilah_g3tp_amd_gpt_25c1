/******************************************************************************
 * Copyright (c) 2024 Quanta Computer Inc. All rights reserved.
 * 
 * TITLE: OEM_ADAPTER.H
 * Description : define ADAPTER register and function
 * Author :
 *
 ******************************************************************************/

#ifndef OEM_ADAPTER_H
#define OEM_ADAPTER_H

extern void HookAdapterOutProtection(void);
extern void HookPdAdapterInProtection(void);
extern void HookBarrelOutProtection(void);

#endif