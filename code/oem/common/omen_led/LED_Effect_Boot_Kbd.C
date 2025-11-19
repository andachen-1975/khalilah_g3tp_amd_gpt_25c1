#include "..\include.h"

#if (HP_OMEN_KB_BL_ANIMATION)
#define     Boot_Kbd_Round              xbBIOS_Direct            // 0x0147 

#define     Boot_4ZoneKBD_LOOP_TIMES    3                       // 3 round

// =========================================================
// @subroutine - BIOS_POST_Kbd_Init
// @function - BIOS_POST_Kbd_Init
// @Upstream - Service_Led_Main_Func
// @input    - 4 zone KBD animation init
// @return   -
// @note     - Zone1 for Right, Zone2 for Middle, Zone3 for Left, Zone for ASWD
// =========================================================
void BIOS_POST_Kbd_Init(void)       // 10ms     // 21
{
	xwBIOS_Step = 0;                                        // 4zone kbd animation step begin from 0
	Boot_Kbd_Round = 0;                                     // need 3 loop , 1oop 4S, 3loop = 12S
	// Led_Max_Brightness = 0xFF;                              // full brighenss
	LED_Mode_Flag = _Def_Mode_POST_4Zone_Kbd;               // to service 4zone boot animation
}

// =========================================================
// @subroutine - BIOS_POST_Kbd_Service
// @function - BIOS_POST_Kbd_Service
// @Upstream - Service_Led_Main_Func
// @input    - 4zone KBD animation process
// @return   -
// @note     - 4Z-Kbd(Right) z1 as LB Z4, 4Z-Kbd(Middle) z2 as LB Z3, 4Z-Kbd(Left) z3 as LB Z2, 4Z-Kbd(ASWD) z4 as LB Z1,
// =========================================================
void BIOS_POST_Kbd_Service(void)    // 10ms     // 21
{
	BYTE *pSrc;

	if (Led_Main_TimeBase % 4)	                    // only 40ms
	{
		return;
	}

	Led_Main_TimeBase = 0;

	// if(bBootDelay)        // boot delay time about LED_Command_ESPI*40ms.
	// {
	//     bBootDelay--;
	//     return;
	// }

	if (xwBIOS_Step>=sizeof(Boot_Kbd_code)/sizeof(s4ZONE))
	{
		xwBIOS_Step = 0;                                    // re-run again
		Boot_Kbd_Round++;                                   // loop counter incremnet by 1,

		if (Boot_Kbd_Round >= Boot_4ZoneKBD_LOOP_TIMES)     // is it arrive 3 round ?
		{
			Boot_Kbd_Round = 0;
			LED_Mode_Flag = 0;                              // clear animation behave
#if first_start_up

			if (FgEC_FirstSU)                           // EC power lost then first poewr on to turn off the LED when boot animation finish
			{
				//                LED_Run_Mode = _Def_Mode_Dark;
				LED_Run_Mode = _Def_Mode_White;
				FgEC_FirstSU = 0;

				if (IS_MASK_SET(KBC_FLAG03, bOobeSetted))
				{
					Fg_4ZoneOobeRebootOff = 1; // disabled 4zone backlit after reboot boot animation
					Fg_4ZoneOobeOffIgnore = 1; // ignored ogh off command during oobe
				}
			}
			else
			{
				LED_Run_Mode = _Def_Mode6_Static;                 // default white light change to 4 color set for every zone.

				if (Fg_4ZoneOobeRebootOff == 1)
				{
					Fg_4ZoneOobeRebootOff = 0;
					CLEAR_MASK(GamingCtrlFlag0, Keyboard_Backlight_ON); // 4zone keyboard and lightbar off
					//KBBL_LEVEL_SET = vbacklit2C18_0p;  // forced keyboard & lightbar off
				}
			}

#else
			LED_Run_Mode = _Def_Mode6_Static;                 // default white light change to 4 color set for every zone.
#endif
			return;
		}
	}

	pSrc = (BYTE*)&Boot_Kbd_code[xwBIOS_Step++];
	SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][0]] = *pSrc++; // Z1 - R
	SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][1]] = *pSrc++; // Z1 - G
	SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][2]] = *pSrc++; // Z1 - B
	SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][0]] = *pSrc++; // Z2 - R
	SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][1]] = *pSrc++; // Z2 - G
	SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][2]] = *pSrc++; // Z2 - B
	SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][0]] = *pSrc++; // Z3 - R
	SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][1]] = *pSrc++; // Z3 - G
	SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][2]] = *pSrc++; // Z3 - B
	SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][0]] = *pSrc++; // Z4 - R
	SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][1]] = *pSrc++; // Z4 - G
	SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][2]] = *pSrc;   // Z4 - B
	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef     Boot_Kbd_Round               // xbBIOS_Direct            // 0x0147     
#endif
