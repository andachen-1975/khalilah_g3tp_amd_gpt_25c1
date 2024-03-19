/*-----------------------------------------------------------------------------
 * TITLE: oem_pmic_update.h
 *
 * MP2888A v0.0.0.1
 *
 * Copyright (c) 1983-2019, Quanta Computer Corporation. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Insyde Software Corporation.
 *---------------------------------------------------------------------------*/

#ifndef OEM_PMIC_UPI_H
#define OEM_PMIC_UPI_H

typedef struct UPI_updatestruct
{
	BYTE	Protocol;
	BYTE	cmd;
	WORD	Var;
} UPI_update;

//--------------------------------------------------------------------------------+
//            |           |          SMBus Device Address (Unit: k£[)              |
// ADDR/FSW = | Operation |----------+----------+----------+----------+-----------+
// % of 5VCC  | Frequency |   0x48   |   0x4A   |   0x4C   |   0x4E   |   0x40    |
//            |   (Hz)    |----------+----------+----------+----------+-----------+
//            |           |  Rup/Rdn |  Rup/Rdn |  Rup/Rdn |  Rup/Rdn |  Rup/Rdn  |
//------------+-----------+----------+----------+----------+----------+-----------+
//   40.63%   |   200k    |   4.92/  |   24.61/ |   44.3/  |   73.84/ |  147.67/  |
//            |           |   3.37   |   16.84  |   30.32  |   50.53  |  101.06   |
//------------+-----------+----------+----------+----------+----------+-----------+
//   53.13%   |   400k    |   3.76/  |   18.82/ |   33.88/ |   56.47/ |  112.93/  |
//            |           |   4.27   |   21.34  |   38.4   |   64.01  |  128.01   |
//--------------------------------------------------------------------------------+

#define UPI_I2C_Addr			0x48	// Operation Frequency = 400KHz; Ra(up)=3.76 K£[, Rb(dn)=4.27 K£[. (G3MC of Ra(up)=3.74 K£[, Rb(dn)=4.3 K£[)

//=======================================
// For UPI FW update
//=======================================
//extern void UPI_Update_Function(void);
//extern BYTE UPI_Update_Write(void);
//extern BYTE UPI_Update_Read(void);
//extern void UPI_Manual_Compare(void);
//extern void UPI_Unlock_SMBUS(void);
//extern void UPI_Lock_SMBUS(void);
extern void UPI_Handler(void);
extern void UPI_Sx_to_S0_init(void);

//========================================

#endif /* OEM_PMIC_UPI_H */
