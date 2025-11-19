
#include "..\include.h"

#if (HP_OMEN_KB_BL_ANIMATION)

#define LED_Audio               LED_Breath              // 11, 0x010D ~ 0x0117 share with LED_Breath variables
// sLED_ZONE   KeepC;          // 0-2
// sLED_ZONE   Color;          // 3-5
// BYTE        Speed;          // 6
// BYTE        Theme;          // 7                 // 0x0114
// BYTE        ColSel;         // 8
// BYTE        Cnt;            // 9
// BYTE        Stage;          // 10
#define Audio_step              LED_Audio.Stage         // 0x0113
#define Audio_Count             LED_Audio.Cnt           // 0x0112
#define Audio_Base              LED_Audio.KeepC         // 0x010D ~ 0x010F sound of base
#define Audio_Treble            LED_Audio.Color         // 0x0110 ~ 0x0112 sound of treble
#define Base_Intensity          LedZone[0]              // 0x0130 ~ 0x0132 base of intensity
#define Treble_Intensity        LedZone[1]              // 0x0133 ~ 0x0135 Treble of intensity

const BYTE Audio_Base_code[] =
{
	0x00, 0x4b, 0x1f, 0x1c, 0x1e, 0x11, 0x13, 0x0b, 0x10, 0x10,
	0x1c, 0x1e, 0x18, 0x13, 0x0f, 0x0b, 0x0f, 0x10, 0x07, 0x07,
	0x0a, 0x0e, 0x10, 0x34, 0x25, 0x26, 0x39, 0x2d, 0x15, 0x16,
	0x18, 0x0e, 0x29, 0x33, 0x1b, 0x26, 0x18, 0x13, 0x10, 0x08,
	0x0f, 0x09, 0x12, 0x31, 0x3a, 0x10, 0x13, 0x19, 0x13, 0x16,
	0x17, 0x11, 0x0f, 0x1d, 0x29, 0x2d, 0x3e, 0x4d, 0x4d, 0x59,
	0x64, 0x64, 0x34, 0x2a, 0x56, 0x5f, 0x2a, 0x2d, 0x28, 0x64,
	0x36, 0x3a, 0x2e, 0x24, 0x5b, 0x5f, 0x34, 0x4f, 0x3b, 0x1e,
	0x1d, 0x29, 0x16, 0x28, 0x1b, 0x2c, 0x3a, 0x64, 0x64, 0x50,
	0x50, 0x4c, 0x4e, 0x5c, 0x4f, 0x30, 0x64, 0x35, 0x4d, 0x4e,
	0x3b, 0x00, 0x00
};

const BYTE Audio_Treble_code[] =
{
	0x00, 0x12, 0x09, 0x13, 0x06, 0x07, 0x07, 0x08, 0x08, 0x04,
	0x08, 0x25, 0x0e, 0x0b, 0x09, 0x05, 0x04, 0x07, 0x03, 0x04,
	0x04, 0x05, 0x04, 0x1b, 0x17, 0x09, 0x16, 0x0b, 0x06, 0x13,
	0x0a, 0x0a, 0x25, 0x18, 0x14, 0x08, 0x07, 0x0a, 0x03, 0x09,
	0x0e, 0x09, 0x08, 0x2f, 0x1f, 0x19, 0x18, 0x11, 0x17, 0x0e,
	0x07, 0x0a, 0x07, 0x0a, 0x0a, 0x1f, 0x24, 0x14, 0x48, 0x4e,
	0x3c, 0x09, 0x15, 0x10, 0x4b, 0x64, 0x40, 0x21, 0x2f, 0x24,
	0x2b, 0x21, 0x26, 0x1e, 0x50, 0x64, 0x48, 0x34, 0x1c, 0x20,
	0x22, 0x16, 0x16, 0x07, 0x1f, 0x0f, 0x32, 0x4c, 0x3a, 0x59,
	0x14, 0x64, 0x1d, 0x2f, 0x24, 0x22, 0x4f, 0x3d, 0x3f, 0x0d,
	0x2d, 0x00, 0x00
};

const BYTE AudioPattern[7][2][3] =
{
	// Color1(foreground)   Color2(Background)
	{ {0xFA, 0x0F, 0x0F}, {0x0F, 0x0F, 0xFA} },         //
	{ {0xFA, 0x0F, 0x0F}, {0x0F, 0xFA, 0x0F} },         //
	{ {0xFA, 0x0F, 0xFA}, {0x0F, 0xFA, 0xFA} },         //
	{ {0x0F, 0xFA, 0x0F}, {0x0F, 0x0F, 0xFA} },         //
	{ {0xFA, 0xFA, 0x0F}, {0x0F, 0xFA, 0xFA} },         //
	{ {0x0F, 0xFA, 0xFA}, {0xFA, 0x0F, 0xFA} },         //
	{ {0x7F, 0x0F, 0x0F}, {0xFA, 0xFA, 0xFA} }          //
};

void Init_Audio_Pattern(void)
{
	BYTE    i;
	uchar_8   *desPtr, *pSrc;

	if (IsCustomAdvance(LED_Audio))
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
#if SUPPORT_WTF

		if (LED_Audio.Theme > 6)
		{
			LED_Audio.Theme = 0;
		}

		Led_Pntr = &AudioPattern[LED_Audio.Theme][0][0];
		desPtr = &LedZone[0];                               // get Led_Zone pattern buffer address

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

#endif
	}
}

void Audio_Init()
{
	Init_Audio_Pattern();
	LED_Audio.Speed = 20;           // as 20*10m = 200ms
	Audio_step = 0;                 // start step 0
	Audio_Count = 0;                //
	//     // clear buffer.
	// for(x=0; x<_ALL_LEDs; x++ )						//PWM0 ~ PWM14
	// {
	//     SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][0]] = 0x00; //R
	//     SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][1]] = 0x00; //G
	//     SMB_LedD_WrDATA[LED_Array_Table[x+LedIcType][2]] = 0x00; //B
	// }
	// Led_Max_Brightness = 0xFF;
	LED_Mode_Flag = _Def_Mode_Audio;
}

void Audio_Service()
{
	if (Led_Main_TimeBase < LED_Audio.Speed)	// about 20*10=200ms
	{
		return;
	}

	Led_Main_TimeBase = 0;
	// if(Audio_step >= sizeof(Audio_Base_code)) Audio_step = 0;
	// Audio_Base.bRed = Base_Intensity.bRed * Audio_Base_code[Audio_step] / 100;
	// Audio_Base.bGreen = Base_Intensity.bGreen * Audio_Base_code[Audio_step] / 100;
	// Audio_Base.bBlue = Base_Intensity.bBlue * Audio_Base_code[Audio_step] / 100;
	// Audio_Treble.bRed = Treble_Intensity.bRed * Audio_Treble_code[Audio_step] / 100;
	// Audio_Treble.bGreen = Treble_Intensity.bGreen * Audio_Treble_code[Audio_step] / 100;
	// Audio_Treble.bBlue = Treble_Intensity.bBlue * Audio_Treble_code[Audio_step] / 100;
	// Audio_step++;
	Audio_Base.bRed = Base_Intensity.bRed * AudioBase09_0B / 100;
	Audio_Base.bGreen = Base_Intensity.bGreen * AudioBase09_0B / 100;
	Audio_Base.bBlue = Base_Intensity.bBlue * AudioBase09_0B / 100;
	Audio_Treble.bRed = Treble_Intensity.bRed * AudioTreble09_0B / 100;
	Audio_Treble.bGreen = Treble_Intensity.bGreen * AudioTreble09_0B / 100;
	Audio_Treble.bBlue = Treble_Intensity.bBlue * AudioTreble09_0B / 100;
	SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][0]] = Audio_Treble.bRed;     // Z1-R
	SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][1]] = Audio_Treble.bGreen;   // Z1-G
	SMB_LedD_WrDATA[LED_Array_Table[0+LedIcType][2]] = Audio_Treble.bBlue;    // Z1-B
	SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][0]] = Audio_Base.bRed;       // Z2-R
	SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][1]] = Audio_Base.bGreen;     // Z2-G
	SMB_LedD_WrDATA[LED_Array_Table[1+LedIcType][2]] = Audio_Base.bBlue;      // Z2-B
	SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][0]] = Audio_Base.bRed;       // Z3-R
	SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][1]] = Audio_Base.bGreen;     // Z3-G
	SMB_LedD_WrDATA[LED_Array_Table[2+LedIcType][2]] = Audio_Base.bBlue;      // Z3-B
	SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][0]] = Audio_Treble.bRed;     // Z4-R
	SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][1]] = Audio_Treble.bGreen;   // Z4-G
	SMB_LedD_WrDATA[LED_Array_Table[3+LedIcType][2]] = Audio_Treble.bBlue;    // Z4-B
	PreLaunchLedDriver();               // Load Driver IC Data here.
}


#undef LED_Audio                // LED_Zoom                // share with LED_Zoom variables
#undef Audio_step               // LED_Audio.Step
#undef Audio_Count              // LED_Audio.Duration
#undef Audio_Color1             // LED_Audio.PattLen           // red
#undef Audio_Color2             // LED_Audio.Direct            // blue

#endif
