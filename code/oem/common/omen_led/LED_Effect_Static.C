#include "..\include.h"

#if (HP_OMEN_KB_BL_ANIMATION)

void Static_Init(void)
{
	LED_Mode_Flag = _Def_Mode6_Static;
}

void Static_Service(void)
{
	BYTE i;
#if 0

	if (RGB_KB_DET_ID == KBD_IS_4Zone && GamingF2DiagMode == 0x00
			&& IS_MASK_SET(LightBarPreStFlag, Et_F2_KB_BL_Color))
	{
		std_memcpy(&LedZone[0].bRed, &F2_BLightTs_Pre_Color[0].bRed, 4*3);
		CLEAR_MASK(LightBarPreStFlag, Et_F2_KB_BL_Color);
	}

#endif

	for (i=0; i<4; i++)
	{
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = LedZone[i].bRed;   //R
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = LedZone[i].bGreen; //G
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = LedZone[i].bBlue;  //B
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#endif
