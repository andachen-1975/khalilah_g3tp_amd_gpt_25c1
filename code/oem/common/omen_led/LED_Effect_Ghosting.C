#include "..\include.h"

#if (HP_OMEN_KB_BL_ANIMATION)

#define LED_Ghosting            LED_Zoom            // share with zoom variables
#define LightZone               LED_Ghosting.Direct

BYTE B_Count;
BYTE G_Color;
BYTE B_Color;
BYTE R_Color;
BYTE Sel_i;
BYTE Sel_test;

const BYTE PerkeyColor_Array[5][3] =
{
	{0x35, 0x98, 0xCE}, // Volcano
	{0x36, 0xF9, 0xA0}, {0xC8, 0xF9, 0xBE}, // Jungle
	{0x0F, 0x0F, 0x84}, {0xF9, 0xF9, 0x0F}  // Ocean
};

void ColorSerial_Selection(BYTE PerkeyColor_Sel)
{
	if (Sel_i == 0)         // generator a new patter
	{
		Sel_i = 1;
		Sel_test = 0;

		switch (PerkeyColor_Sel)
		{
		case 0x00:
			R_Color = 0xF9; // R
			G_Color = PerkeyColor_Array[PerkeyColor_Sel][B_Count]; // G
			B_Color = 0x0F; // B
			break;

		case 0x01:
			R_Color = PerkeyColor_Array[PerkeyColor_Sel][B_Count]; // R
			G_Color = PerkeyColor_Array[PerkeyColor_Sel+1][B_Count]; // G
			B_Color = 0x0F; // B
			break;

		case 0x02:
			R_Color = PerkeyColor_Array[PerkeyColor_Sel+1][B_Count]; // R
			G_Color = PerkeyColor_Array[PerkeyColor_Sel+2][B_Count]; // G
			B_Color = 0xF9; // B
			break;
		}
	}
	else if (Sel_i == 1)    // do pattern darken
	{
		R_Color = R_Color - (Sel_test*R_Color/50);
		G_Color = G_Color - (Sel_test*G_Color/50);
		B_Color = B_Color - (Sel_test*B_Color/50);

		if (R_Color <= 0) { R_Color = 0; }

		if (G_Color <= 0) { G_Color = 0; }

		if (B_Color <= 0) { B_Color = 0; }

		if (Sel_test > 50)
		{
			Sel_i = 0;
			Sel_test =0;
		}
		else
		{
			Sel_test += 1;
		}
	}
}

void Ghosting_Init()
{
	BYTE x;
	LED_Ghosting.Speed = 5;
	LightZone = 0;

	for (x=0; x<_ALL_LEDs; x++)						//PWM0 ~ PWM14
	{
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][0]] = 0xFF; //R
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][1]] = 0xFF; //G
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][2]] = 0xFF; //B
	}

	// Led_Max_Brightness = 0xAF;
	LED_Mode_Flag = _Def_Mode_Ghosting;
}

void Ghosting_Service()
{
	BYTE x;

	if (Led_Main_TimeBase < LED_Ghosting.Speed)
	{
		return;
	}

	Led_Main_TimeBase = 0;

	if (Sel_i == 0)                 // generator a new key
	{
		//LightZone = TL0 % 4;
		LightZone = TIMER_1MS_TICKS % 4;
	}

	for (x=0; x<_ALL_LEDs; x++)						//PWM0 ~ PWM14
	{
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][0]] = 0x00; //R
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][1]] = 0x00; //G
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][2]] = 0x00; //B
	}

	//ColorSerial_Selection(TL0 % 3);
	ColorSerial_Selection(TIMER_1MS_TICKS % 3);
	B_Count += 1;

	if (B_Count == 3)
	{
		B_Count = 0;
	}

	SMB_LedD_WrDATA[LED_Array_Table[LightZone+LedIcType][0]] = R_Color; // R
	SMB_LedD_WrDATA[LED_Array_Table[LightZone+LedIcType][1]] = G_Color; // G
	SMB_LedD_WrDATA[LED_Array_Table[LightZone+LedIcType][2]] = B_Color; // B
	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef          LED_Ghosting            // LED_Zoom            // share with zoom variables
#undef          LightZone               // LED_Ghosting.Direct

#endif
