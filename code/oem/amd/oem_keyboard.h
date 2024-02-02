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

#define Right_Shift_key 0xB9        // 2013042401 for shift stick issue


BYTE OEM_Hook_Skip_Send_Key(BYTE table_entry, BYTE event);

#endif