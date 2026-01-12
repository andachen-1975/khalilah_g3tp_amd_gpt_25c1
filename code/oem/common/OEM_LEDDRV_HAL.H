/*-----------------------------------------------------------------------------
 * @file OEM_LEDDRV_HAL.H
 *
 * @brief 4 Zone Keyboard Backlight HAL Header File
 *
 * @copyright Copyright (c) Quanta Computer Inc. All rights reserved.
 *
 * This header file provides the hardware abstraction layer interface for
 * 4-zone keyboard backlight control.
 *
 *---------------------------------------------------------------------------*/

#ifndef OEM_LEDDRV_HAL_H
#define OEM_LEDDRV_HAL_H

extern void KB_BL_4ZoneAddrScanT50ms(void);
extern void Set_Wmi_Brightness(UINT8 value);

typedef struct Led_4Zonestruct
{
	BYTE	Address;
	BYTE	ACK;
	FUNCT_PTR_V_V   Init;
} BL_Addr;

#define MinValue    				100
#define CountValue   				1
#define Increment_individual		0xA0

typedef struct Led_RGB_S
{
	UINT8 Red;
	UINT8 Green;
	UINT8 Blue;
} Led_RGB;

extern void KBLedPowerInit(void);
extern void ClearLEDBuffer(void);
extern void LedWmiModeReset(void);
extern void LedWmiMode4Pattern(UINT8 percent);
extern void NewFactoryFourZoneControl(void);
extern void FactoryFourZoneLightingControl(UINT8 Red, UINT8 Green, UINT8 Blue);
extern void KBLedDrvManagerT100ms(void);
extern void ExitFactoryFourZoneControl(void);
#if (HP_4ZONE_PWRON_ANIMATION)
	extern void LedPwrOnAnimationColorSet(void);
	extern void FourZoneLed_SpecialCtrlT10ms(void);
#endif

#if (HP_4ZONE_DIAG_WAVE_TEST)
	extern void ClearHPDiagKBLedTestMode(void);
	extern void HPDiagKBLedTestMode(void);
	extern void ProcessTestModeLed(void);
#endif

extern void FourZoneLed_OGH_RGB_Patch(UINT8 *OGH_Org, UINT8 *OGH_Patch);
#endif