#ifndef OEM_LEDDRV_NXP9955B_H
#define OEM_LEDDRV_NXP9955B_H
#include "oem_project.h"

#ifdef SUPPORT_LEDDRV_NXP9955B
	#define SmLed_Ch            SMbusCh5
	#define NXP_SMB_ADDR        0x02 //Voodoo and X-RAY R/G/B

	#define NXP9955B_MODE1      0x00
	#define NXP9955B_MODE2      0x01
	#define NXP9955B_LEDOUT0    0x02
	#define NXP9955B_LEDOUT1    0x03
	#define NXP9955B_LEDOUT2    0x04
	#define NXP9955B_LEDOUT3    0x05
	#define NXP9955B_LEDOUT4    0x06
	#define NXP9955B_LEDOUT5    0x07

	#define NXP9955B_GRPPWM     0x08
	#define NXP9955B_GRPFREQ    0x09
	#define NXP9955B_PWM0       0x0A
	#define NXP9955B_PWM1       0x0B
	#define NXP9955B_PWM2       0x0C
	#define NXP9955B_PWM3       0x0D
	#define NXP9955B_PWM4       0x0E
	#define NXP9955B_PWM5       0x0F
	#define NXP9955B_PWM6       0x10
	#define NXP9955B_PWM7       0x11
	#define NXP9955B_PWM8       0x12
	#define NXP9955B_PWM9       0x13
	#define NXP9955B_PWM10      0x14
	#define NXP9955B_PWM11      0x15
	#define NXP9955B_PWM12      0x16
	#define NXP9955B_PWM13      0x17
	#define NXP9955B_PWM14      0x18
	#define NXP9955B_PWM15      0x19

	#define NXP9955B_IREFALL    0x40

	#define Mode0               0x00
	#define Mode1               0x01
	#define Mode2               0x02

	#define Mode4               0x04
	#define XLIGHT_MAX_NUM      22
	#define WSLIGHT_MAX_NUM     37

	#define StayLow             0x00
	#define Low_High            0x01
	#define StayHigh            0x02
	#define High_Low            0x03

	extern UINT8 NXP9955B_RGB_LedPatternWrite(UINT8 brightness_percent);
	extern void NXP9955B_OGH_Led_Task_Reload(void);
	extern void NXP9955B_Initial_Data(void);
	extern void NXP9955B_OGH_Led_Task_4ZoneKBLighting(void);
	extern void NXP9955B_Led_Init(void);
	extern void NXP9955B_Led_On_Off(UINT8 led0, UINT8 led1, UINT8 led2, UINT8 led3, UINT8 led4, UINT8 led5, UINT8 iref);
	//	extern void NXP9955B_LedWmiMode4Pattern(void);
	extern void NXP9955B_LedWmiMode4Pattern(UINT8 percent);
	//	extern void NXP9955B_LedWmiMode1Pattern(UINT8 Red, UINT8 Green, UINT8 Blue);
	extern void NXP9955B_LedWmiModeReset(void);
	//	extern void NXP9955B_LedWmiMode1Pattern_S3(void);
	extern void NXP9955B_LedenterS3(void);
	//	extern void NXP9955B_LedResumeS3(void);
	extern void NXP9955B_ClearAllLedBuffer(void);
	extern void NXP9955B_Factory_4Zone_Lighting_Control(UINT8 Red, UINT8 Green, UINT8 Blue);

	extern void NXP9955B_New_Factory_4Zone_Control(void);
	extern void NXP9955B_Get_4Zone_KBBL_RGB(UINT8 ColorMode, UINT8 *RedValue, UINT8 *GreenValue, UINT8 *BlueValue);
	extern void NXP9955B_LedPwrOnAnimationColorSet(void);
#endif
#endif