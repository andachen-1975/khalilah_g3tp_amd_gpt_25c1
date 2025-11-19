#include "..\include.h"

#if (HP_OMEN_KB_BL_ANIMATION)


#define LED_Swipe           LED_Shift               // 0x0118 ~ 0x011F
// sLED_ZONE   Color;          // 0-2   , 0x0118~0x011A
// BYTE        Speed;          // 3     , 0x0011B
// BYTE        Step;           // 4     , 0x0011C
// BYTE        Duration;       // 5     , 0x0011D
// BYTE        Theme;          // 6     , 0x0011E
// BYTE        Direct;         // 7     , 0x0011F
#define SwipeBackGround     LedPattern[0]           // 0x0180 ~ 0x0182
#define SwipeOldDir         Duration                // 0x011D = 0x0118 + 5
#define SwipeLen            xbBIOS_Direct           // 0x0147

#define _ShiftTable_Max	10

// FW 19
// #define CSwipeSpeedSlow             180-1
// #define CSwipeSpeedMedium           120-1
// #define CSwipeSpeedFast             60-1
// FW 20
// #define CSwipeSpeedSlow             141
// #define CSwipeSpeedMedium           97
// #define CSwipeSpeedFast             52
// FW 21
#define CSwipeSpeedSlow             145//150
#define CSwipeSpeedMedium           102//105
#define CSwipeSpeedFast             58//55

const BYTE Shift_ShiftPattern[][4]=
{
	// LED1,LED2,LED3,LED4
	{ 01,  01,  01,  00},
	{ 01,  01,  01,  01},
	{ 00,  01,  01,  01},
	{ 00,  00,  01,  01},
	{ 00,  00,  00,  01},
	{ 00,  00,  00,  00},
	{ 01,  00,  00,  00},
	{ 01,  01,  00,  00},
};

const BYTE Shift_FadePattern4Zone[][4]=
{
	/* for 4zone keyboard used only */
	// LED1,LED2,LED3,LED4
	{ 00,  00,  00,  00},
	{ 01,  00,  01,  01},
	{ 01,  01,  01,  01},
	{ 01,  01,  01,  01},
	{ 00,  01,  00,  00},
	{ 00,  00,  00,  00}
};

const BYTE Shift_FadePattern[][4]=
{
	/* for 4zone keyboard used only */
	// LED1,LED2,LED3,LED4
	{ 00,  00,  00,  00},
	{ 01,  00,  00,  01},
	{ 01,  01,  01,  01},
	{ 01,  01,  01,  01},
	{ 00,  01,  01,  00},
	{ 00,  00,  00,  00}
};

const BYTE SwipePattern[7][2][3] =
{
	// Color1(Background)   Color2(foreground)
	{ {0xFE, 0x00, 0x00}, {0xFE, 0xFE, 0xFE} },     //
	{ {0xEB, 0x00, 0xDB}, {0x00, 0xEB, 0x17} },     //
	{ {0xFA, 0x0F, 0xD3}, {0x36, 0xFA, 0x0F} },      //
	{ {0xEA, 0x00, 0x2A}, {0x0F, 0x36, 0xFA} },     //
	{ {0xFA, 0xAC, 0x0F}, {0xFA, 0x0F, 0xE7} },     //
	{ {0xBF, 0x0F, 0xFA}, {0x84, 0xFA, 0x0F} },      //
	{ {0x0F, 0xFA, 0xD3}, {0x0F, 0x36, 0xFA} }      //
};

// =========================================================
// @subroutine - Init_Swipe_Pattern
// @function - Init_Swipe_Pattern
// @Upstream - Shift_4_Init
// @input    -
// @return   -
// @note     - init the pattern
// =========================================================
void Init_Swipe_Pattern(void)
{
	BYTE    i;
	BYTE   *desPtr, *pSrc;

	if (IsCustomAdvance(LED_Swipe))
	{
		desPtr = &LedZone[0].bRed;
		pSrc = &WmiLightZone[0].bRed;

		for (i = 0; i<4*3; i++)
		{
			*(desPtr+i) = *(pSrc+i);
		}
	}
	else
	{
		if (LED_Swipe.Theme > 6)
		{
			LED_Swipe.Theme = 0;
		}

		Led_Pntr = &SwipePattern[LED_Swipe.Theme][0][0];
		desPtr = (BYTE*)&LedZone[0];                               // get Led_Zone pattern buffer address

		for (i=0; i<4*3; i++)                               // only two set color(foreground/background)
		{
			if (i < 2*3)
			{
				*desPtr++ = *Led_Pntr++;    // only two set color(foreground/background)
			}
			else
			{
				*desPtr++ = 0;    //
			}
		}
	}
}

// =========================================================
// @subroutine - Setup_Swipe_Speed
// @function - Setup_Swipe_Speed
// @Upstream - Shift_4_Init
// @input    -
// @return   -
// @note     - init the speed for OGH/AP set (only 0: slow, 1: middle, 2: quick)
// =========================================================
void Setup_Swipe_Speed(void)
{
	switch (LED_Shift.Speed)
	{
	case OGH_Speed_Slow:        // 0: slow speed
		LED_Shift.Speed = CSwipeSpeedSlow;
		break;

	case OGH_Speed_Medium:      // 1: middle speed
		LED_Shift.Speed = CSwipeSpeedMedium;
		break;

	case OGH_Speed_Fast:        // 2: slow speed
		LED_Shift.Speed = CSwipeSpeedFast;
		break;

	default:
		LED_Shift.Speed = CSwipeSpeedMedium;    // other for middle speed
	}

	bEffect_Speed = LED_Shift.Speed;
}


// =========================================================
// @subroutine - SwipeDirectionChangeInit
// @function - SwipeDirectionChangeInit
// @Upstream - Shift_4_Service
// @input    -
// @return   -
// @note     -
// =========================================================
void SwipeDirectionChangeInit(void)
{
	switch (LED_Shift.Direct)               // new direction
	{
	case _Shift_To_Right:
		SwipeLen = sizeof(Shift_ShiftPattern)/4;
		LED_Shift.Step = 0;
		break;

	case _Shift_To_Left:
		SwipeLen = sizeof(Shift_ShiftPattern)/4;
		LED_Shift.Step = SwipeLen;
		break;

	case _Shift_FadeIn:
		SwipeLen = sizeof(Shift_FadePattern)/4;
		LED_Shift.Step = 0;
		break;

	case _Shift_FadeOut:
		SwipeLen = sizeof(Shift_FadePattern)/4;
		LED_Shift.Step = SwipeLen;
		break;

	case _Shift_Up:
		break;

	case _Shift_Down:
		break;

	default:
		break;
	}
}

void CorrectoinSwipeSpeed()
{
	bLoopCnt++;

	switch (LED_Shift.Speed)
	{
	case CSwipeSpeedSlow:        // slow speed
		if (bLoopCnt % 3) { bEffect_Speed += 3; }//5;
		else { bEffect_Speed += 2; } //6;         // FW 20 for Correction 20ms per loop

		break;

	case CSwipeSpeedMedium:      // middle speed
		if (bLoopCnt % 3) { bEffect_Speed -= 2; }//1;
		else { bEffect_Speed -= 4; } //2;         // FW 20 for Correction 20ms per loop

		break;

	case CSwipeSpeedFast:        // fast speed
		if (bLoopCnt % 3) { bEffect_Speed += 4; }//2;
		else { bEffect_Speed += 5; } //1;         // FW 20 for Correction 20ms per loop

		break;
	}
}

// =========================================================
// @subroutine - SwipeStepControl
// @function - SwipeStepControl
// @Upstream - Shift_4_Service
// @input    -
// @return   -
// @note     -
// =========================================================
void SwipeStepControl(void)
{
	bEffect_Speed = LED_Shift.Speed;

	switch (LED_Shift.Direct)               // new direction
	{
	case _Shift_To_Right:
	case _Shift_FadeIn:
		LED_Shift.Step++;

		if (LED_Shift.Step >= SwipeLen)
		{
			CorrectoinSwipeSpeed();     // for Correction 40ms per loop
			LED_Shift.Step = 0;
		}

		break;

	case _Shift_To_Left:
	case _Shift_FadeOut:
		if (LED_Shift.Step == 0)
		{
			LED_Shift.Step = SwipeLen-1;
			CorrectoinSwipeSpeed();     // for Correction 40ms per loop
		}
		else
		{
			LED_Shift.Step--;
		}

		break;

	case _Shift_Up:
		break;

	case _Shift_Down:
		break;

	default:
		break;
	}
}

// =========================================================
// @subroutine - GetSwipePattern
// @function - GetSwipePattern
// @Upstream - Shift_4_Service
// @input    -
// @return   -
// @note     -
// =========================================================
BYTE GetSwipePattern(BYTE bZone)
{
	switch (LED_Shift.Direct)               // new direction
	{
	case _Shift_To_Right:
	case _Shift_To_Left:
		return Shift_ShiftPattern[LED_Shift.Step][bZone];

	case _Shift_FadeIn:
	case _Shift_FadeOut:
#if perkey_sync
		if (RGB_KB_DET_ID == KBD_IS_4Zone)
		{
			return Shift_FadePattern4Zone[LED_Shift.Step][bZone];    // 4zone keyboard
		}
		else
		{
			return Shift_FadePattern[LED_Shift.Step][bZone];    // lightbar
		}

#else
		return Shift_FadePattern4Zone[LED_Shift.Step][bZone];    // 4zone keyboard
#endif

	case _Shift_Up:
		break;

	case _Shift_Down:
		break;

	//        case _Shift_Center_Out:
	//            return Shift_CenterPattern[LED_Shift.Step][bZone];
	//            break;
	//        case _Shift_Out_Center:
	//            return Shift_OutPattern[LED_Shift.Step][bZone];
	//            break;
	default:
		break;
	}

	return 0;
}

// ==================================================================
//  @subroutine - SwipeModeMonitorWithPerkey
//  @function - SwipeModeMonitorWithPerkey
//  @Upstream - UnSyncSwipeRunInLine7
//  @input    -
//  @return   -
//  @note     -
// ==================================================================
void SwipeModeMonitorWithPerkey(void)
{
	FgUnSyncMatch = FALSE;

	// step 1: effect mode check
	if (OGH_LightingEffect == Perkey_Swipe)  // perkey animation mode
	{
		// step 2: Speed check
		if (OGH_Speed == UnSyncSpeed)           // perkey speed compare with LBar speed
		{
			// step 3: direction check
			switch (OGH_Direction)              // prekey direction mode
			{
			case Perkey_Direct_Right:           // about 3, Left to right
				if (LED_Shift.Direct == _Shift_To_Right)     // 1
				{
					FgUnSyncMatch = TRUE;
				}

				break;

			case Perkey_Direct_Left:            // about 2, right to left
				if (LED_Shift.Direct == _Shift_To_Left)      // 2
				{
					FgUnSyncMatch = TRUE;
				}

				break;

			default:
				break;
			}

			// Step 4: check two pattern color is the same or not
			if (FgUnSyncMatch)  // all config is the same to check perkey backgorund and foreground RGB
			{
				if (OGH_Color_1[0] == OGH_Color_2[0] &&     // check Perkey color1 and color2 of red
						OGH_Color_1[1] == OGH_Color_2[1] &&     // check Perkey color1 and color2 of Green
						OGH_Color_1[2] == OGH_Color_2[2])       // check Perkey color1 and color2 of Blue
				{
					FgUnSyncMatch = FALSE;                  // both color are the same, don't sync
				}
			}
		}
	}
}

// ==================================================================
//  @subroutine - UnSyncSwipeRunInLine7
//  @function - UnSyncSwipeRunInLine7
//  @Upstream - Shift_4_Service
//  @input    -
//  @return   -
//  @note     -
// ==================================================================
BYTE UnSyncSwipeRunInLine7(void)
{
	BYTE i;
	SwipeModeMonitorWithPerkey();       // compare Perkey and LBar mode state

	if (FgUnSyncMatch)                  // at unsync mode equal perkey mode?
	{
		FgUnSyncMatchRun = 1;           // unsync running line 7

		if (Led_Main_TimeBase % 4)
		{
			return TRUE;    // 40ms update once,other time return.
		}

#if perkey_sync
		Perkey_GetVirtualKey7Row();
#endif

		for (i=0; i<4; i++)
		{
			if (OGH_Color_1[0] == LedZone[i].bRed   &&      // check Perkey color1 of red
					OGH_Color_1[1] == LedZone[i].bGreen &&      // check Perkey color1 of Green
					OGH_Color_1[2] == LedZone[i].bBlue)        // check Perkey color1 of Blue
			{
				// color 1, background
				SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = LED_Shift.Color.bRed; //R
				SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = LED_Shift.Color.bGreen; //G
				SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = LED_Shift.Color.bBlue; //B
			}
			else
			{
				// color 2, foreground
				SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = SwipeBackGround.bRed;
				SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = SwipeBackGround.bGreen;
				SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = SwipeBackGround.bBlue;
			}
		}

		PreLaunchLedDriver();               // Load Driver IC Data here.
		return TRUE;                    // runing line 7 control mode
	}
	else if (FgUnSyncMatchRun)
	{
		LED_Shift.Speed = UnSyncSpeed;  // recovery the OGH speed config
		Shift_4_Init(_Shift_Shift);     // unsync running EC strategy
	}

	return FALSE;                       // running EC control mode
}

// =========================================================
// @subroutine - Shift_4_Init
// @function - Shift_4_Init
// @Upstream - Service_Led_Main_Func
// @input    -
// @return   -
// @note     -
// =========================================================
void Shift_4_Init(BYTE Pattern_No)      // 10ms / 4
{
	FgUnSyncMatchRun = 0;                   // unsync running EC strategy
	UnSyncSpeed = LED_Shift.Speed;          // to record speed
	SwipeModeMonitorWithPerkey();           //
	Init_Swipe_Pattern();                               // Temporarily replaces WMI
	Setup_Swipe_Speed();                                // speed setup by OGH / App
	LED_Shift.Color.bRed = LedZone[0].bRed;             // for foreground of red
	LED_Shift.Color.bGreen = LedZone[0].bGreen;		    // for foreground of Green
	LED_Shift.Color.bBlue = LedZone[0].bBlue;           // for foreground of Blue
	SwipeBackGround.bRed = LedZone[1].bRed;             // for background of red
	SwipeBackGround.bGreen = LedZone[1].bGreen;         // for background of Green
	SwipeBackGround.bBlue = LedZone[1].bBlue;           // for background of Blue
	LED_Shift.SwipeOldDir = 99;
	bLoopCnt = 0;
	SwipeLen = sizeof(Shift_ShiftPattern)/4;

	if (LED_Shift.Direct == _Shift_To_Right)
	{
		LED_Shift.Step = 0;
	}
	else
	{
		if (LED_Shift.Direct == 0) { LED_Shift.Direct = _Shift_To_Left; }

		LED_Shift.Step = SwipeLen;
	}

	Led_Main_TimeBase = bEffect_Speed - 2;              // Acceleration starts displaying time
	// Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode4_Swipe;
}

// =========================================================
// @subroutine - Shift_4_Service
// @function - Shift_4_Service
// @Upstream - Service_Led_Main_Func
// @input    -
// @return   -
// @note     -
// =========================================================
void Shift_4_Service(BYTE Pattern_No)       // swipe        // 10ms / 4
{
	BYTE i,j;
	//WORD Calculate_BR;

	if (UnSyncSwipeRunInLine7()) { return; }    // if need display at line7 mode, return;

	if (Led_Main_TimeBase % bEffect_Speed)
	{
		return;
	}

	Led_Main_TimeBase = 0;

	if (LED_Shift.Direct != LED_Shift.SwipeOldDir)          // direction change?
	{
		LED_Shift.SwipeOldDir = LED_Shift.Direct;           // backup last direction
		SwipeDirectionChangeInit();
		Led_Main_TimeBase = bEffect_Speed - 2;              // Acceleration starts displaying time
		return;
	}

	SwipeStepControl();

	for (i=0; i<_ALL_LEDs; i++)					//PWM0 ~ PWM14
	{
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = 0x00; //R
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = 0x00; //G
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = 0x00; //B
		j = GetSwipePattern(i);
		//if (RGB_KB_DET_ID == KBD_IS_4Zone)
		{
			// overwrite zone number for 4zone
			if (i == (_ALL_LEDs-1))
				//((LED_Shift.Direct == _Shift_To_Left) || (LED_Shift.Direct == _Shift_To_Right)))
			{
				j = GetSwipePattern(2);
			}
		}

		if (j)
		{
			// color 1, background
			SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = LED_Shift.Color.bRed; //R
			SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = LED_Shift.Color.bGreen; //G
			SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = LED_Shift.Color.bBlue; //B
		}
		else
		{
			// color 2, foreground
			SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = SwipeBackGround.bRed;
			SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = SwipeBackGround.bGreen;
			SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = SwipeBackGround.bBlue;
		}
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef LED_Swipe            // LED_Shift               // 0x0118 ~ 0x011F
#undef SwipeBackGround      // LedPattern[0]           // 0x0180 ~ 0x0182
#undef SwipeOldDir          // Duration                // 0x011D = 0x0118 + 5
#undef SwipeLen             // xbBIOS_Direct           // 0x0147

#endif
