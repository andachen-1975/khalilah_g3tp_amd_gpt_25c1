/*
 * TITLE: OEM_KEYBOARD.H - OEM_KEYBOARD.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */
#ifndef _OEM_KEYBOARD_H
#define _OEM_KEYBOARD_H

#define K_KEY_FN            0x8E    /* Fn*/
#define K_KEY_MUTE          0xAF    /* Fn + F3 */
#define K_KEY_VOLUME_DOWN   0xB0    /* Fn + F4 */
#define K_KEY_VOLUME_UP     0xB1    /* Fn + F5 */

extern BYTE OEM_Hook_Skip_Scan(BYTE event);
extern BYTE OEM_Hook_Skip_Send_Key(BYTE table_entry, BYTE event);
extern UINT8 check_keyscan_buffer_enough(void);
extern void IOKey_Service(void);
extern void EnableKeyboard(void);
#endif
