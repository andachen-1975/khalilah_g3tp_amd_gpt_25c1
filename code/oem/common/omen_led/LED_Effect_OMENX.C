#include "..\include.h"

#if (HP_OMEN_KB_BL_ANIMATION)
extern const BYTE omem_custom[4][3];
extern const BYTE Dojo_Color_code[3][3][3];
extern const BYTE LED_Array_Table[8][3];


extern BYTE B_Count;
extern BYTE G_Color;
extern BYTE B_Color;
extern BYTE R_Color;
extern BYTE Sel_i;
extern BYTE Sel_test;

#define LED_OmenX               LED_Zoom            // share with zoom variables
#define LightZone               LED_OmenX.Direct

void OmenX_Init()
{
	BYTE x;
	LED_OmenX.Speed = 5;
	LightZone = 0;
	G_Color = 104;
	B_Color= 8;
	B_Count = 0;

	for (x=0; x<_ALL_LEDs; x++)						//PWM0 ~ PWM14
	{
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][0]] = 0xFF; //R
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][1]] = 0xFF; //G
		SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][2]] = 0xFF; //B
	}

	// Led_Max_Brightness = 0xAF;
	LED_Mode_Flag = _Def_Mode_OmenX;
}

void OmenX_Service()
{
	BYTE x;

	if (Led_Main_TimeBase < LED_OmenX.Speed)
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

	// if(G_Color == 50 || B_Color == 0){
	//     SMB_LedD_WrDATA[LED_Array_Table[LightZone+LedIcType][0]] = 0x00; // R
	//     SMB_LedD_WrDATA[LED_Array_Table[LightZone+LedIcType][1]] = 0x00; // G
	//     SMB_LedD_WrDATA[LED_Array_Table[LightZone+LedIcType][2]] = 0x00; // B
	//     LED_Mode_Flag = 0xFF;
	// }
	//ColorSerial_Selection(TL0%3);
	ColorSerial_Selection(TIMER_1MS_TICKS%3);
	B_Count += 1;

	if (B_Count == 3)
	{
		B_Count = 0;
		// LED_Mode_Flag = 0xFF;
	}

	switch (LightZone)
	{
	case 0x00:
		SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][0]] = R_Color;       // R
		SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][1]] = G_Color ; // G
		SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][2]] = B_Color;  // B
		break;

	case 0x01:
		SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][0]] = R_Color;       // R
		SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][1]] = G_Color ; // G
		SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][2]] = B_Color;  // B
		SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][0]] = R_Color;       // R
		SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][1]] = G_Color ; // G
		SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][2]] = B_Color;  // B
		break;

	case 0x02:
		SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][0]] = R_Color;       // R
		SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][1]] = G_Color ; // G
		SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][2]] = B_Color;  // B
		SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][0]] = R_Color;       // R
		SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][1]] = G_Color ; // G
		SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][2]] = B_Color;  // B
		break;

	case 0x03:
		SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][0]] = R_Color;       // R
		SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][1]] = G_Color ; // G
		SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][2]] = B_Color;  // B
		break;
	}

	PreLaunchLedDriver();               // Load Driver IC Data here.
}

#undef  LED_OmenX               // LED_Zoom            // share with zoom variables
#undef  LightZone               // LED_OmenX.Direct

#endif
