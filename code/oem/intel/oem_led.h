/*
 * TITLE: OEM_LED.H - OEM_LED.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */
#ifndef OEM_LED_H
#define OEM_LED_H

/*-----------------------------------------------------------------------------
 * Parameter & Label Process Definition
 *---------------------------------------------------------------------------*/
#define KeyboardBacklightOffTimer   30
#define KBBL_OFF        0   // OFF
#define KBBL_FULL       1   // 100%
#define KBBL_HALF       2   // 50%
#if (EC_PORT_80H_MAXIM6958_DEBUG)
	#define MAX6958_Channel             SMbusCh2
	#define MAX6958_ADDR                0x70  // MAX6958A address is 0x70; MAX6958B address is 0x72.
	#define MAX6958_CMD_DECODE          0x01
	#define MAX6958_CMD_CONFIG          0x04
	#define MAX6958_CMD_DIGIT_0         0x20
	#define MAX6958_CMD_DIGIT_1         0x21
#endif

/*-----------------------------------------------------------------------------
 * Data Structure Prototype
 *---------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------
 * Extern Resources
 *---------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------
 * External Calling Prototype
 *---------------------------------------------------------------------------*/
extern void OEM_Write_Leds(UINT8 data_byte);
extern void SystemLedManager(void);
extern void Hook_Factory_LED_control(UINT8 Index);
extern void SetKBLedTimeoutState(void);
extern void Hook_Save_LED_status(void);
extern void Hook_Restore_LED_status(void);
extern void Restore_2C18_KBLED_Status(void);
extern void EnterKBLedOffState(void);
extern void EnterKBLedFullOnState(void);
extern void set_kbled_pwm(void);
extern void Check_2C18_KBLED_Status(void);
extern void SetLedOverrideCtrl(void);
extern void ProcessShipStorageModeLED(void);
extern void TurnOnAllLED(void);
extern void TurnOffAllLED(void);
extern void BatteryLowWakeLed(void);
extern void ProcessSystemErrorLED(void);
#define high_nible_on       1
#define high_nible_off      2
#define interval_time_4     3
#define low_nible_on        4
#define low_nible_off       5
#define interval_time_20    6
extern void SetSystemErrorLEDPattern(UINT8 pattern);
extern void Cmd81_6A_SetSystemErrorLEDPattern(void);
extern void S0_SXTurnOffLED(void);
extern void LED_DimmingMode_Enable(void);
extern void LED_DimmingMode_Disable(void);
extern void InitKBLed(void);
extern void KB_LED_ON(void);
extern void KB_LED_OFF(void);
extern void KBLedManager(void);
//-----------------------------------------------------------------------------
#endif  //OEM_LED_H
/*-----------------------------------------------------------------------------
 * End of OEM_LED.H */
