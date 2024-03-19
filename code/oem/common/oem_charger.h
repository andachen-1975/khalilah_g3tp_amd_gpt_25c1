/*-----------------------------------------------------------------------------
 * TITLE: OEM_Charger.H
 *
 * ISL9238C v0.0.0.1
 *
 * Copyright (c) 1983-2019, Quanta Computer Corporation. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Insyde Software Corporation.
 *---------------------------------------------------------------------------*/

#ifndef OEM_CHARGER_H
#define OEM_CHARGER_H

/*
 * Define SMBus device address
 */
#define Charger_Addr                0x12        /* charger address */
#define Charger_SMBusCh             SMbusCh1    /* smart charger smbus channel */

/*
 * OTP setting , battery temperature definition
 */
#define T_SMB_ZeroConst             2732
#define T_SMB_N10                   T_SMB_ZeroConst-100
#define T_SMB_N5                    T_SMB_ZeroConst-50
#define T_SMB_0                     T_SMB_ZeroConst
#define T_SMB_5                     T_SMB_ZeroConst+50
#define T_SMB_10                    T_SMB_ZeroConst+100
#define T_SMB_15                    T_SMB_ZeroConst+150
#define T_SMB_40                    T_SMB_ZeroConst+400
#define T_SMB_44                    T_SMB_ZeroConst+440
#define T_SMB_45                    T_SMB_ZeroConst+450
#define T_SMB_46                    T_SMB_ZeroConst+460
#define T_SMB_48                    T_SMB_ZeroConst+480
#define T_SMB_49                    T_SMB_ZeroConst+490
#define T_SMB_495                   T_SMB_ZeroConst+495
#define T_SMB_50                    T_SMB_ZeroConst+500
#define T_SMB_51                    T_SMB_ZeroConst+510
#define T_SMB_52                    T_SMB_ZeroConst+520
#define T_SMB_53                    T_SMB_ZeroConst+530
#define T_SMB_535                   T_SMB_ZeroConst+535
#define T_SMB_54                    T_SMB_ZeroConst+540
#define T_SMB_55                    T_SMB_ZeroConst+550
#define T_SMB_56                    T_SMB_ZeroConst+560
#define T_SMB_57                    T_SMB_ZeroConst+570
#define T_SMB_58                    T_SMB_ZeroConst+580
#define T_SMB_59                    T_SMB_ZeroConst+590
#define T_SMB_594                   T_SMB_ZeroConst+594
#define T_SMB_60                    T_SMB_ZeroConst+600
#define T_SMB_605                   T_SMB_ZeroConst+605
#define T_SMB_61                    T_SMB_ZeroConst+610
#define T_SMB_615                   T_SMB_ZeroConst+615
#define T_SMB_62                    T_SMB_ZeroConst+620
#define T_SMB_63                    T_SMB_ZeroConst+630
#define T_SMB_65                    T_SMB_ZeroConst+650
#define T_SMB_66                    T_SMB_ZeroConst+660
#define T_SMB_67                    T_SMB_ZeroConst+670
#define T_SMB_68                    T_SMB_ZeroConst+680

/*
 * Battery Cell Selections for charging
 */
// [TODO]: 3 cells (0x3390, 13.2V) or 4 cells (0x44C0, 17.6V)
#define BatteryChargeVoltage_for_3Cell			0x3390		// Using 3-cell battery (13.2V)
#define BatteryChargeVoltage_for_4Cell			0x44C0		// Using 4-cell battery	(17.6V)
#define BatteryChargeVoltage_for_3Cell_FULL		0x32F8		// Using 3-cell battery (13.048V)

//#define DefaultSupportedBattery	BatteryChargeVoltage_for_3Cell	// [TODO] It is relied on battery cell choose
#define DefaultSupportedBattery	BatteryChargeVoltage_for_3Cell	// [TODO] It is relied on battery cell choose


extern void CheckFastChrgVoltage(void);
extern void SetChargerFlowState(UINT8 charge_step);
extern void CheckTimerProtect(void);
extern void WakeUpChargeBattery(void);
extern void ChargerManager(void);
#endif /* OEM_CHARGER_H */
