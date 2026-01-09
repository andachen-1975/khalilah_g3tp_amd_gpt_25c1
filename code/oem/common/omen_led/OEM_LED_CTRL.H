//*****************************************************************************
//
// Copyright (c) Quanta Computer Inc. All rights reserved.
//
// File Name: OEM_LED_CTRL.H
//
// Description:
//   Keyboard backlight LED control header file
//   Defines registers, constants, and function prototypes for LED driver ICs
//   (NXP9955B and TI59116) used in keyboard backlight control
//
//*****************************************************************************

#ifndef OEM_LED_CTRL_H
#define OEM_LED_CTRL_H

#define LED_NXP9955B        0x81
#define LED_TI59116         0x82

#define LED_DRIVER_USED     LED_NXP9955B

//*****************************************************************************
// ITE EC Function define
//*****************************************************************************
//#define SMBusServiceCenterFunc          // Define : for SMBus service center
//#define TI59116_Support			TRUE	// for TI LED driver
#define LogTest(x)      (*(uchar_8 *)(x))
#define wLogTest(x)      (*(uint_16 *)(x))


//*****************************************************************************
#define perkey_sync			0
#if 0	//TI59116_Support
	#define SMbusChA    		0x00    // SMbus channel A index
	#define SMbusChB    		0x01    // SMbus channel B index
	#define SMbusChC    		0x02    // SMbus channel C index
	#define SMbusChD    		0x03    // SMbus channel D index

	#define SMBusCh_LED_DRIVER_IC	SMbusChD
	#define LKB_I2C_Read(_Addr, _Cmd, _pDate)           (bRWSMBus(SMBusCh_LED_DRIVER_IC,SMbusRB,(_Addr),(_Cmd),(_pDate),SMBus_NoPEC))
	#define LKB_I2C_Write(_Addr, _Cmd, _pDate)          (bRWSMBus(SMBusCh_LED_DRIVER_IC,SMbusWB,(_Addr),(_Cmd),(_pDate),SMBus_NoPEC))
	// LED driver IC NXP9955x
	#define NXP_Address_LED_DEIVER_IC	0xE0	//ALL Call I2C Bus Address
#endif
#define AUTO_INC_REG00_27   0xC0            // bit6,5 = 10 for register 0x00 t0 0x27
#define AUTO_INC_REG06_17   0xE0            // bit6,5 = 11 for register 0x06 to 0x17
#define NXP_LEDMODE1				0x00
#define NXP_LEDMODE2				0x01
#define CLR_ERROR               BIT4
#define NXP_LEDOUT0					0x02
#define NXP_LEDOUT1					0x03
#define NXP_LEDOUT2					0x04
#define NXP_LEDOUT3					0x05
#define NXP_LEDGRPPWM				0x06
#define NXP_LEDGRPFREQ				0x07
#define NXP_LEDPWM0					0x08
#define NXP_LEDPWM1					0x09
#define NXP_LEDPWM2					0x0A
#define NXP_LEDPWM3					0x0B
#define NXP_LEDPWM4					0x0C
#define NXP_LEDPWM5					0x0D
#define NXP_LEDPWM6					0x0E
#define NXP_LEDPWM7					0x0F
#define NXP_LEDPWM8					0x10
#define NXP_LEDPWM9					0x11
#define NXP_LEDPWM10				0x12
#define NXP_LEDPWM11				0x13
#define NXP_LEDPWM12				0x14
#define NXP_LEDPWM13				0x15
#define NXP_LEDPWM14				0x16
#define NXP_LEDPWM15				0x17
#define NXP_LEDIREF0				0x18
#define NXP_LEDIREF1				0x19
#define NXP_LEDIREF2				0x1A
#define NXP_LEDIREF3				0x1B
#define NXP_LEDIREF4				0x1C
#define NXP_LEDIREF5				0x1D
#define NXP_LEDIREF6				0x1E
#define NXP_LEDIREF7				0x1F
#define NXP_LEDIREF8				0x20
#define NXP_LEDIREF9				0x21
#define NXP_LEDIREF10				0x22
#define NXP_LEDIREF11				0x23
#define NXP_LEDIREF12				0x24
#define NXP_LEDIREF13				0x25
#define NXP_LEDIREF14				0x26
#define NXP_LEDIREF15				0x27
#define NXP_SUBADR1					0x3B
#define NXP_SUBADR2					0x3C
#define NXP_SUBADR3					0x3D
#define NXP_ALLCALLADR				0x3E
#define LEDPWMALL				    0x44
#define LEDIREFALL				    0x45
#define NXP_InitLenght              0x08+1   		    //Auto-Increment + reg0 ~reg0x27
#define NXP_InitRegSize             (NXP_InitLenght - 1)   //

#define NXP_Zone4_B02               NXP_LEDPWM2
#define NXP_Zone4_G01               NXP_LEDPWM1
#define NXP_Zone4_R00               NXP_LEDPWM0

#define NXP_Zone3_B05               NXP_LEDPWM5
#define NXP_Zone3_G04               NXP_LEDPWM4
#define NXP_Zone3_R03               NXP_LEDPWM3

#define NXP_Zone2_B08               NXP_LEDPWM8
#define NXP_Zone2_G07               NXP_LEDPWM7
#define NXP_Zone2_R06               NXP_LEDPWM6

#define NXP_Zone1_B11               NXP_LEDPWM11
#define NXP_Zone1_G10               NXP_LEDPWM10
#define NXP_Zone1_R09               NXP_LEDPWM9

// LED driver IC TI TLC59116
#define TI_Address_LED_DEIVER_IC    0xD0	//ALL Call I2C Bus Address
#define LEDMODE1                    0x00
#define LEDMODE2                    0x01
#define LEDPWM0                     0x02
#define LEDPWM1                     0x03
#define LEDPWM2                 	0x04
#define LEDPWM3                 	0x05
#define LEDPWM4                 	0x06
#define LEDPWM5                 	0x07
#define LEDPWM6                 	0x08
#define LEDPWM7                 	0x09
#define LEDPWM8                 	0x0A
#define LEDPWM9                 	0x0B
#define LEDPWM10				    0x0C
#define LEDPWM11				    0x0D
#define LEDPWM12				    0x0E
#define LEDPWM13				    0x0F
#define LEDPWM14				    0x10
#define LEDPWM15				    0x11
#define LEDGRPPWM				    0x12
#define LEDGRPFREQ				    0x13
#define LEDOUT0                     0x14
#define LEDOUT1                     0x15
#define LEDOUT2                     0x16
#define LEDOUT3                     0x17
#define SUBADR1                     0x18
#define SUBADR2                     0x19
#define SUBADR3                     0x1A
#define ALLCALLADR				    0x1B
#define _InitLenght                 0x1B            //Auto-Increment + reg0 ~reg0x17
#define _InitRegSize                ((sizeof(InitLedTable)/sizeof(wInitLedDriverStruct)) + 1)   //

#define TLC_Zone1_R00				LEDPWM0
#define TLC_Zone1_G01				LEDPWM1
#define TLC_Zone1_B02				LEDPWM2

#define TLC_Zone2_R03				LEDPWM3
#define TLC_Zone2_G04				LEDPWM4
#define TLC_Zone2_B05				LEDPWM5

#define TLC_Zone3_R06				LEDPWM6
#define TLC_Zone3_G07				LEDPWM7
#define TLC_Zone3_B08				LEDPWM8

#define TLC_Zone4_R09				LEDPWM9
#define TLC_Zone4_G10				LEDPWM10
#define TLC_Zone4_B11				LEDPWM11


#define Zone4_B02                   LEDPWM2
#define Zone4_G01                   LEDPWM1
#define Zone4_R00                   LEDPWM0

#define Zone3_B05                   LEDPWM5
#define Zone3_G04                   LEDPWM4
#define Zone3_R03                   LEDPWM3

#define Zone2_B08                   LEDPWM8
#define Zone2_G07                   LEDPWM7
#define Zone2_R06                   LEDPWM6

#define Zone1_B11                   LEDPWM11
#define Zone1_G10                   LEDPWM10
#define Zone1_R09                   LEDPWM9


#define NCT_Zone1_R00				0x00
#define NCT_Zone1_G01				0x01
#define NCT_Zone1_B02				0x02

#define NCT_Zone2_R03				0x03
#define NCT_Zone2_G04				0x04
#define NCT_Zone2_B05				0x05

#define NCT_Zone3_R06				0x06
#define NCT_Zone3_G07				0x07
#define NCT_Zone3_B08				0x08

#define NCT_Zone4_R09				0x09
#define NCT_Zone4_G10				0x0A
#define NCT_Zone4_B11				0x0B

//==============================================================================
//#define _ALL_LEDs	5
//#define _TotalPWM	15
#define _ALL_LEDs	            4
#define _PWMControlLength       18	//Auto-Increment + PWM0 ~ PWM15 + LEDGRPPWM
#define _OneRegControlLenght    2  //RegIndex + data
#define _TotalPWM	            15


#define I2C_Compatible_Write_FIFO_Stop	0x00
#define I2C_Compatible_Write_FIFO_Start	0x01
#define I2C_Compatible_Write_FIFO_wait	0x02
#define I2C_Compatible_Write_FIFO_Done	0x03

#if 1
/* Keyboard default color */
#define KB_Default_Red_Color	0
#define KB_Default_Green_Color	155		//0x9B
#define KB_Default_Blue_Color	240		//0xF0

#define KBL_Default_Red_Color	245	                // 4 zone KBD left block
#define KBL_Default_Green_Color	35		//0x9B
#define KBL_Default_Blue_Color	35		//0xF0
#define KBM_Default_Red_Color	245	                // 4 zone KBD middle block
#define KBM_Default_Green_Color	85		//0x9B
#define KBM_Default_Blue_Color	35		//0xF0
#define KBR_Default_Red_Color	245	                // 4 zone KBD right block
#define KBR_Default_Green_Color	122		//0x9B
#define KBR_Default_Blue_Color	35		//0xF0
#define KBW_Default_Red_Color	245	                // 4 zone KBD ASWD block
#define KBW_Default_Green_Color	35		//0x9B
#define KBW_Default_Blue_Color	122		//0xF0

/* Keyboard Back Light Auto off function. */
#define	KB_BL_AUTO_OFF

#ifdef KB_BL_AUTO_OFF
	#define KB_BL_TURN_ON			0x01
	#define KB_BL_TURN_OFF			0x02
	#define Delay_30s				60		// 500ms x 60 = 30 sec
#endif

//-----------------------------------------------------------------------------
// OMem Theme
//-----------------------------------------------------------------------------
#define Theme_Volcano       2           //
#define Theme_Forest        3
#define Theme_Ocean         4
#define Theme_Starry        5
#define Color_Custom1       6
#define Color_Custom2       7
#define Color_Custom3       8
#define Color_Custom4       9
#define Custom_Advance      55
#define Custom_Theme        66

#define IsThemeVolcano(effectType)      ( effectType.Theme == Theme_Volcano )
#define IsThemeForest(effectType)       ( effectType.Theme == Theme_Forest )
#define IsThemeOcean(effectType)        ( effectType.Theme == Theme_Ocean )
#define IsThemeStarry(effectType)       ( effectType.Theme == Theme_Starry )

#define IsColorCustom1(effectType)      ( effectType.Theme == Color_Custom1 )
#define IsColorCustom2(effectType)      ( effectType.Theme == Color_Custom2 )
#define IsColorCustom3(effectType)      ( effectType.Theme == Color_Custom3 )
#define IsColorCustom4(effectType)      ( effectType.Theme == Color_Custom4 )
#define IsCustomTheme(effectType)       ( effectType.Theme == Custom_Theme )
#define IsCustomAdvance(effectType)     ((effectType.Theme == Custom_Advance) || IsCustomTheme(effectType))
#define IsColorCustom(x)    			(IsColorCustom1(x)\
											|| IsColorCustom2(x)\
											|| IsColorCustom3(x)\
											|| IsColorCustom4(x)\
											|| IsCustomAdvance(x)\
											|| IsCustomTheme(x))

#define IsWmiZoneXsetZero(color)        ( color.bRed == 0 && color.bGreen == 0 && color.bBlue == 0 )

#define OGH_Speed_Slow      0
#define OGH_Speed_Medium    1
#define OGH_Speed_Fast      2

#define _R                  0
#define _G                  1
#define _B                  2
#endif
extern void SetupOGH_CustomColor(void);
extern void Set_LightBar_Animation_200009_0B(void);
extern BYTE IsOGH_BehaviorChange(void);


#if 0
//-----------------------------------------------------------------------------
// Function prototype
//-----------------------------------------------------------------------------
extern void Init_TI59116(void);
extern void Service_Led_Main_Func(void);
extern void SMBusAHousekeeper(void);
extern void FactoryAllLED(XBYTE Color);
extern void Set_LightBar_Animation(void);           // OGH
extern void GetLightZoneColor(BYTE *ptr);           // OGH
extern void HookAinmationProcess(BYTE bZone);       // OGH
extern void GetKbd_ID(void);
extern void LED_Driver_IC_Detect(void);
extern void OGH_Static_WMI_Test(void);
extern void LightBarBrightnessControl(void);
extern void SetupOGH_CustomColor(void);
extern void Set_LightBar_Animation_200009_0B(void);
extern BYTE IsOGH_BehaviorChange(void);
extern void Breathing_1_Init(void);
extern void Wave_3_Init(void);
extern void Color_Cycle_2_Init(void);
extern void Shift_4_Init(BYTE Pattern_No);
extern void ProcessOGH_4ZoneColor(void);
extern void Get_4ZoneColorRGB(void);
extern void OOBE_PerkeyInit(XBYTE oobe_sts);

//-----------------------------
typedef struct _OGH_Static_18_Color
{
	sLED_ZONE OGH;
	sLED_ZONE IEC;
	sLED_ZONE IEC_4Z;
} OGH_Static_18_Color;

//-----------------------------
typedef struct wInitLedDriverStruct
{
	BYTE wLedControlReg;
	BYTE wLedata;

} wInitLedDriverStruct;



#endif /* TI59116_Support */

enum _LED_Mode_
{
	_Def_Mode_None = 0,             // 0 no mode
	_Def_Mode1_Breathing = 1,       // 1
	_Def_Mode2_ColorCycle,          // 2    color cycle
	_Def_Mode3_Wave,                // 3
	_Def_Mode4_Swipe,               // 4    swipe
	_Def_Mode5_Zoom,                // 5
	_Def_Mode6_Static,              // 6
	_Def_Mode7_Star,                // 7
	_Def_Mode8_Wave,                // 8
	_Def_Mode_Init,                 // 9
	_Def_Mode_BIOS_POST,            // 10
	_Def_Mode_Dark,                 // 11
	_Def_Mode_Sun,                  // 12
	_Def_Mode13_Sync,               // 13
	_Def_Mode_Confetti,             // 14
	_Def_Mode_Audio,                // 15
	_Def_Mode_Ghosting,             // 16
	_Def_Mode_OmenX,                // 17
	_Def_Mode_Ripple,               // 18
	_Def_Mode_Raining,              // 19
	_Def_Mode20_AnimationOn,        // 20
	_Def_Mode_POST_4Zone_Kbd,       // 21
	_Def_Mode_White,                // 22
	_Def_Mode_Diag_Wave,            // 23
};


extern const BYTE omen_color_code[3][3][3];
extern const BYTE omem_custom[4][3];
extern const BYTE Dojo_Color_code[3][3][3];
extern const BYTE LED_Array_Table[12][3];
extern const s4ZONE Boot_Kbd_code[100];
extern const OGH_Static_18_Color Static_18_Color[18];

extern BYTE B_Count;
extern BYTE G_Color;
extern BYTE B_Color;
extern BYTE R_Color;
extern BYTE Sel_i;
extern BYTE Sel_test;

extern void Keyboard_Effects_Change(void);
extern void PreLaunchLedDriver(void);
extern void ColorSerial_Selection(BYTE PerkeyColor_Sel);
extern void Breathing_1_Init(void);
extern void Color_Cycle_2_Init(void);
extern void Wave_3_Init(void);
extern void Shift_4_Init(BYTE Pattern_No);
extern void Zoom_5_Init(BYTE Pattern_No);
extern void Static_Init(void);
extern void Star_Init(void);
extern void BIOS_POST_Init(void) ;
extern void BIOS_POST_Kbd_Init(void) ;
extern void DarkAllLED();
extern void Sun_Init();
extern void WithPerkeySync_Init();
extern void Confetti_Init();
extern void Audio_Init();
extern void Ghosting_Init();
extern void OmenX_Init();
extern void Ripple_Init();
extern void Raining_Init();
extern void WarmUp_Init();
extern void DiagWaveInit(void);
extern void LightingStaticWhite_Init();
extern void Breathing_Service();
extern void Color_Cycle_2_Service();
extern void Wave_3_Service();
extern void Shift_4_Service(BYTE Pattern_No);
extern void Zoom_Service(BYTE Pattern_No);
extern void Static_Service();
extern void Star_Service();
extern void BIOS_POST_Service();
extern void BIOS_POST_Kbd_Service();
extern void Sun_Service();
extern void WithPerkeySync_Service();
extern void Confetti_Service();
extern void Audio_Service();
extern void Ghosting_Service();
extern void OmenX_Service();
extern void Ripple_Service();
extern void Raining_Service();
extern void WarmUp_Service();
extern void LightingStaticWhite_Service();
extern void DiagWaveService(void);
extern void Service_Led_Main_Func(void)  ;
extern void GamingMain();
extern void OGH_LedSetting_LoadDefault();
extern void OGH_LedSetting_Recovery(sLED_Template * SettingSrc, UINT8 EffectMode);
extern void OGH_RGB_Conversion(void);

#endif



