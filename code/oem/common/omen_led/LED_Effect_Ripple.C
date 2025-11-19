#include "..\include.h"

#if (HP_OMEN_KB_BL_ANIMATION)


#define LED_Ripple              LED_Breath            // share with Breathing variables
#define LightZone_Up            LED_Ripple.Theme        // 0x017D+7 = 0x0184
#define LightZone_Down          LED_Ripple.Cnt          // 0x017D+9 = 0x0186
#define LightZone               LED_Ripple.Stage        // 0x017D+10= 0x0187
#define LastZone                LED_Ripple.ColSel       // 0x017D+8 = 0x0185

void Ripple_Init()
{
	BYTE x;
	LED_Ripple.Speed = 5;
	//LightZone = TL0 % 4;            // generator a new key
	LightZone = TIMER_1MS_TICKS % 4;            // generator a new key
	LightZone_Up = 0;
	LightZone_Down = 0;

	for (x=0; x<_ALL_LEDs; x++)						//PWM0 ~ PWM14
	{
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][0]] = 0xFF; //R
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][1]] = 0xFF; //G
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][2]] = 0xFF; //B
	}

	// Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode_Ripple;
	// Ripple_Flag = 0x00;
}

void Ripple_Service()
{
	BYTE x, y;
	int d;

	if (Led_Main_TimeBase < LED_Ripple.Speed)
	{
		return;
	}

	Led_Main_TimeBase = 0;

	for (x=0; x<_ALL_LEDs; x++)						//PWM0 ~ PWM14
	{
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][0]] = 0x00; //R
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][1]] = 0x00; //G
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][2]] = 0x00; //B
	}

	if (Sel_i == 0)
	{
		//LightZone = TL0 % 4;            // generator a new key
		LightZone = TIMER_1MS_TICKS % 4;            // generator a new key
		LightZone_Down = LightZone;
		LightZone_Up = LightZone;
	}

	// ---------------------------------------------------------------
	//ColorSerial_Selection(TL0 % 3);
	ColorSerial_Selection(TIMER_1MS_TICKS % 3);
	B_Count += 1;

	if (B_Count >= 3)
	{
		B_Count = 0;
	}

	// ---------------------------------------------------------------
	switch (LightZone)
	{
	case 0x00:
		if (LightZone_Up >= 4)
		{
			Sel_test = 0;
			Sel_i = 0;
			R_Color = 0;
			G_Color = 0;
			B_Color = 0;
		}

		for (y = 0; y < LightZone_Up+1; y++)
		{
			SMB_LedD_WrDATA[LED_Array_Table[y+LedIcType][0]] = R_Color; //R
			SMB_LedD_WrDATA[LED_Array_Table[y+LedIcType][1]] = G_Color; //G
			SMB_LedD_WrDATA[LED_Array_Table[y+LedIcType][2]] = B_Color; //B
		}

		break;

	case 0x01:
		if (LightZone_Up >= 4)
		{
			Sel_test = 0;
			Sel_i = 0;
			R_Color = 0;
			G_Color = 0;
			B_Color = 0;
		}
		else if (LightZone_Down < 0)
		{
			LightZone_Down = 0;
		}

		for (d = 1; d >= LightZone_Down; d--)
		{
			SMB_LedD_WrDATA[LED_Array_Table[d+LedIcType][0]] = R_Color; //R
			SMB_LedD_WrDATA[LED_Array_Table[d+LedIcType][1]] = G_Color; //G
			SMB_LedD_WrDATA[LED_Array_Table[d+LedIcType][2]] = B_Color; //B
		}

		for (y = 1; y < LightZone_Up+1; y++)
		{
			SMB_LedD_WrDATA[LED_Array_Table[y+LedIcType][0]] = R_Color; //R
			SMB_LedD_WrDATA[LED_Array_Table[y+LedIcType][1]] = G_Color; //G
			SMB_LedD_WrDATA[LED_Array_Table[y+LedIcType][2]] = B_Color; //B
		}

		break;

	case 0x02:
		if (LightZone_Down < 0)
		{
			Sel_test = 0;
			Sel_i = 0;
			R_Color = 0;
			G_Color = 0;
			B_Color = 0;
		}
		else if (LightZone_Up == 4)
		{
			LightZone_Up = 3;
		}

		for (d = 2; d >= LightZone_Down; d--)
		{
			SMB_LedD_WrDATA[LED_Array_Table[d+LedIcType][0]] = R_Color; //R
			SMB_LedD_WrDATA[LED_Array_Table[d+LedIcType][1]] = G_Color; //G
			SMB_LedD_WrDATA[LED_Array_Table[d+LedIcType][2]] = B_Color; //B
		}

		for (y = 2; y < LightZone_Up+1; y++)
		{
			SMB_LedD_WrDATA[LED_Array_Table[y+LedIcType][0]] = R_Color; //R
			SMB_LedD_WrDATA[LED_Array_Table[y+LedIcType][1]] = G_Color; //G
			SMB_LedD_WrDATA[LED_Array_Table[y+LedIcType][2]] = B_Color; //B
		}

		break;

	case 0x03:
		if (LightZone_Down < 0)
		{
			Sel_test = 0;
			Sel_i = 0;
			R_Color = 0;
			G_Color = 0;
			B_Color = 0;
		}

		for (d = 3; d >= LightZone_Down; d--)
		{
			SMB_LedD_WrDATA[LED_Array_Table[d+LedIcType][0]] = R_Color; //R
			SMB_LedD_WrDATA[LED_Array_Table[d+LedIcType][1]] = G_Color; //G
			SMB_LedD_WrDATA[LED_Array_Table[d+LedIcType][2]] = B_Color; //B
		}

		break;
	}

	if (Sel_test%3 == 0 && Sel_test != 0)
	{
		LightZone_Up += 1;
		LightZone_Down -= 1;
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef  LED_Ripple              // LED_Breath            // share with Breathing variables
#undef  LightZone_Up            // LED_Ripple.Theme        // 0x017D+7 = 0x0184
#undef  LightZone_Down          // LED_Ripple.Cnt          // 0x017D+9 = 0x0186
#undef  LightZone               // LED_Ripple.Stage        // 0x017D+10= 0x0187

#endif
