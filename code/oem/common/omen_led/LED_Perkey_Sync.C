#include "..\include.h"

#if (HP_OMEN_KB_BL_ANIMATION)

void WithPerkeySync_Init()
{
	Led_Sync_Speed = 2;                 // about 4*10ms = 40ms as 25fps, 2: 20ms as 50fps
	LED_Mode_Flag = _Def_Mode13_Sync;
}

void WithPerkeySync_Service()
{
	BYTE i;

	if (Led_Main_TimeBase < Led_Sync_Speed)
	{
		return;
	}

	Led_Main_TimeBase = 0;
#if perkey_sync
	Perkey_GetBrightness();					// sync mode, get perkey brightness
	Perkey_GetVirtualKey7Row();
#endif

	for (i=0; i<4; i++)
	{
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][0]] = LedZone[i].bRed;
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][1]] = LedZone[i].bGreen;
		SMB_LedD_WrDATA[LED_Array_Table[i+LedIcType][2]] = LedZone[i].bBlue;
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#endif