/*-----------------------------------------------------------------------------
 * TITLE: OEM_ASM.H
 *
 * Author : Dino
 *
 *---------------------------------------------------------------------------*/

#ifndef OEM_LEDDRV_HAL_H
#define OEM_LEDDRV_HAL_H

extern void KB_BL_4ZoneAddrScan(void);

typedef struct Led_4Zonestruct
{
	BYTE	Address;
	BYTE	ACK;
	FUNCT_PTR_V_V   Init;
} BL_Addr;

#define MinValue    				100
#define CountValue   				1
#define Increment_individual		0xA0

extern void ClearLEDBuffer(void);
extern void KBLedPowerInit(void);
extern void LedWmiMode4Pattern(UINT8 percent);
extern void NewFactoryFourZoneControl(void);
extern void FactoryFourZoneLightingControl(UINT8 Red, UINT8 Green, UINT8 Blue);
extern void KBLedDrvManager(void);
extern void ExitFactoryFourZoneControl(void);

#endif