/*
 * TITLE: OEM_OMEN_LED.H - OEM_OMEN_LED_H.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */
#ifndef OEM_OMEN_LED_H
#define OEM_OMEN_LED_H

#include "oem_project.h"
/*-----------------------------------------------------------------------------
 * Parameter & Label Process Definition
 *---------------------------------------------------------------------------*/

#define _WAVE_Interval      1

#define _WAVE_to_Right      1
#define _WAVE_to_Left       2
#define _WAVE_to_FadeOut    3
#define _WAVE_to_FadeIn     4
#define _WAVE_to_Up         5
#define _WAVE_to_Down       6

#define _WAVE_SPEED_SLOW    2
#define _WAVE_SPEED_Mid     4
#define _WAVE_SPEED_Fast    6

/*-----------------------------------------------------------------------------
 * Data Structure Prototype
 *---------------------------------------------------------------------------*/
typedef struct _LED_ZONE
{
	UINT8	bRed;				// 0
	UINT8	bGreen; 			// 1
	UINT8	bBlue;				// 2
} sLED_ZONE;

typedef struct _4ZONE
{
	sLED_ZONE	Left;
	sLED_ZONE	Middle;
	sLED_ZONE	Right;
	sLED_ZONE	ASDW;
} s4ZONE;

typedef struct _LED_BREATH
{
	sLED_ZONE   KeepC;          // 0-2	/* 0x200D ~ 0x200F */
	sLED_ZONE   Color;          // 3-5	/* 0x2010 ~ 0x2012 */
	BYTE        Speed;          // 6	/* 0x2013 */
	BYTE        Theme;          // 7	/* 0x2014 */
	BYTE        ColSel;         // 8	/* 0x2015 */
	BYTE        Cnt;            // 9	/* 0x2016 */
	BYTE        Stage;          // 10	/* 0x2017 */
} sLED_Breath;

typedef struct _LED_EFFECT
{
	sLED_ZONE   Color;          // 0-2
	BYTE        Speed;          // 3
	BYTE        Step;           // 4
	BYTE        Duration;       // 5
	BYTE        PattLen;        // 6
	BYTE        Direct;         // 7
} sLED_Effect;

typedef struct _LED_WAVE
{
	sLED_ZONE   Color;          // 0-2
	BYTE        Speed;          // 3
	BYTE        Step;           // 4
	BYTE        Duration;       // 5
	BYTE        Theme;          // 6
	BYTE        Direct;         // 7
} sLED_Wave;

typedef union _STAR_VAR
{
	BYTE byte;
	struct
	{
		FIELD Count:        7;  // bit[0:6]
		FIELD Dir:          1;  // bit[5]  0: up , 1: down
	} field;
} strStarVar;

typedef struct _OGH_Static_18_Color
{
	sLED_ZONE OGH;
	sLED_ZONE PATCH;
} OGH_Static_18_Color;

typedef struct _LED_TEMPLATE
{
	UINT8		AnimationCfg;   //
	UINT8		Brightness;     //
	UINT8		ColorCount;     //
	sLED_ZONE   Color[];        //
} sLED_Template;

typedef struct _EFFECT_MODE
{
	UINT8	Next_Mode_EC;
	UINT8	Next_Mode_OGH;
} sEFFECT_MODE;

/*-----------------------------------------------------------------------------
 * Extern Resources
 *---------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------
 * External Calling Prototype
 *---------------------------------------------------------------------------*/
extern void WithPerkeySync_Service();
#ifdef HP_OGH_STATIC_ONOFF_WA
	extern void Static_BL_ON_OFF_WA(void);
#endif


//-----------------------------------------------------------------------------
#endif  //OEM_OMEN_LED_H
/*-----------------------------------------------------------------------------
 * End of OEM_OMEN_LED.H */
