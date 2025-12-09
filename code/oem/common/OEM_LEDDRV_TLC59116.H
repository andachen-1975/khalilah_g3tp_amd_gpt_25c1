#ifndef OEM_LEDDRV_TLC59116_H
#define OEM_LEDDRV_TLC59116_H
#include "oem_project.h"

#ifdef SUPPORT_LEDDRV_TLC59116
	#define SmLed_Ch            SMbusCh5
	//#define TLC_SMB_ADDR        0xC2 //Voodoo and X BARA/BARB
	//#define TLC_SMB_ADDR1       0xC4 //X-BARC/BARD
	//#define TLC_SMB_ADDR2       0xC0 //power bottom/rear/TOP
	#define TLC_SMB_ADDR        0xC0 //Voodoo and X-RAY R/G/B

	#define TLC59116_MODE1      0x00	/* Mode 1 */
	#define TLC59116_MODE2      0x01	/* Mode 2 */
	#define TLC59116_PWM0       0x02	/* Brightness control LED0 */
	#define TLC59116_PWM1       0x03	/* Brightness control LED1 */
	#define TLC59116_PWM2       0x04	/* Brightness control LED2 */
	#define TLC59116_PWM3       0x05	/* Brightness control LED3 */
	#define TLC59116_PWM4       0x06	/* Brightness control LED4 */
	#define TLC59116_PWM5       0x07	/* Brightness control LED5 */
	#define TLC59116_PWM6       0x08	/* Brightness control LED6 */
	#define TLC59116_PWM7       0x09	/* Brightness control LED7 */
	#define TLC59116_PWM8       0x0A	/* Brightness control LED8 */
	#define TLC59116_PWM9       0x0B	/* Brightness control LED9 */
	#define TLC59116_PWM10      0x0C	/* Brightness control LED10 */
	#define TLC59116_PWM11      0x0D	/* Brightness control LED11 */
	#define TLC59116_PWM12      0x0E	/* Brightness control LED12 */
	#define TLC59116_PWM13      0x0F	/* Brightness control LED13 */
	#define TLC59116_PWM14      0x10	/* Brightness control LED14 */
	#define TLC59116_PWM15      0x11	/* Brightness control LED15 */
	#define TLC59116_GRPPWM     0x12	/* Group duty cycle control */
	#define TLC59116_GRPFREQ    0x13	/* Group frequency */
	#define TLC59116_LEDOUT0    0x14	/* LED output state 0 */
	#define TLC59116_LEDOUT1    0x15	/* LED output state 1 */
	#define TLC59116_LEDOUT2    0x16	/* LED output state 2 */
	#define TLC59116_LEDOUT3    0x17	/* LED output state 3 */
	#define TLC59116_SUBADR1    0x18	/* I2C Subaddress 1 */
	#define TLC59116_SUBADR2    0x19	/* I2C Subaddress 2 */
	#define TLC59116_SUBADR3    0x1A	/* I2C Subaddress 3 */
	#define TLC59116_ALLCALLADR 0x1B	/* LED All Call I2C Bus Address */
	#define TLC59116_IREF       0x1C	/* IREF configuration */
	#define TLC59116_EFLAG1     0x1D	/* Error Flag 1 */
	#define TLC59116_EFLAG2     0x1E	/* Error Flag 2 */

	#define Mode0               0x00
	#define Mode1               0x01
	#define Mode2               0x02
	#define Mode3               0x03
	#define Mode4               0x04
	#define XLIGHT_MAX_NUM      22
	#define WSLIGHT_MAX_NUM     37
	//TLC59108 for power bottom use
	#define TLC_SMB_ADDR1       0x80

	#define StayLow             0x00
	#define Low_High            0x01
	#define StayHigh            0x02
	#define High_Low            0x03

	extern UINT8 TLC59116_RGB_LedPatternWrite(UINT8 brightness_percent);
	extern void TLC59116_OGH_Led_Task_Reload(void);
	extern void TLC59116_Initial_Data(void);
	extern void TLC59116_OGH_Led_Task_4ZoneKBLighting(void);
	extern void TLC59116_Led_Init(void);
	extern void TLC59116_Led_On_Off(UINT8 led0, UINT8 led1, UINT8 led2, UINT8 led3);
	//	extern void LedWmiMode1Pattern(UINT8 Red, UINT8 Green, UINT8 Blue);
	extern void TLC59116_LedWmiMode4Pattern(UINT8 percent);		// define at OEM_LED.h
	extern void TLC59116_LedWmiModeReset(void);
	//	extern void LedWmiMode1Pattern_S3(void);
	extern void TLC59116_LedenterS3(void);
	//	extern void LedResumeS3(void);
	extern void TLC59116_ClearAllLedBuffer(void);
	extern void TLC59116_Factory_4Zone_Lighting_Control(UINT8 Red, UINT8 Green, UINT8 Blue);
	extern void TLC59116_New_Factory_4Zone_Control(void);
	extern void TLC59116_Get_4Zone_KBBL_RGB(UINT8 ColorMode, UINT8 *RedValue, UINT8 *GreenValue, UINT8 *BlueValue);
	extern void TLC59116_LedPwrOnAnimationColorSet(void);

#endif
#endif