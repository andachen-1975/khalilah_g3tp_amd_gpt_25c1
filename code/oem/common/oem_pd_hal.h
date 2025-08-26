/*
 * TITLE: OEM_PD_HAL.H - OEM_PD_HAL.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_PD_HAL_H
#define OEM_PD_HAL_H

#if (TYPEC_PD_SUPPORT)

	#define b0PORT_CURRENT_0A9			0x00
	#define b0PORT_CURRENT_1A5			0x01
	#define b0PORT_CURRENT_3A			0x02

	#if (TYPEC_PD_CHARGER)
		extern UINT8 PD_GetPowerPath(UINT8 Port_Num);
		extern UINT8 PD_SetPowerDisable(UINT8 Port_Num);
		extern UINT8 PD_SetPowerEnable(UINT8 Port_Num);
	#endif

	#if (HP_ALT_MODE_SUPPORT)
		extern void PDHPAltModeHandlerT100ms(UINT8 port);
	#endif

	#if (UCSI_SUPPORT)
		extern void UcsiReset(void);
		extern UINT8 UcsiInit(UINT8 *pBuffer);
		extern void UcsiRunT10ms(void);
	#endif

	extern void oem_pd_1ms(void);
	extern void oem_pd_5ms(void);
	extern void oem_pd_10ms_A(void);
	extern void oem_pd_10ms_B(void);
	extern void oem_pd_100ms_A(void);
	extern void oem_pd_100ms_B(void);
	extern void oem_pd_500ms_A(void);
	extern void oem_pd_500ms_B(void);
	extern void oem_pd_500ms_C(void);
	extern void oem_pd_1Sec_A(void);
	extern void oem_pd_1Sec_B(void);
	//extern UINT8 IS_USBPD_Procing(UINT8 portID);
	extern UINT8 Is_Pd_Processing(UINT8 portID);
	extern UINT8 Is_Pd_Int_Active(void);
	extern UINT8 Is_Pd_Port_Enable(void);
	extern UINT8 Is_Pd_Port_PowerSource(void);
	extern void oem_pd_S5ToS0(void);
	extern void oem_pd_S3ToS0(void);
	extern void oem_pd_S0ToS5(void);
	extern void oem_pd_S0ToS3(void);
	extern void oem_pd_S0iXToS0(void);
	extern void oem_pd_S0ToS0iX(void);
	extern void oem_pd_SXToS0(void);
	extern void oem_pd_S0ToSX(void);
	extern void oem_pd_power_on_init(void);
	extern void PdSetPortCurrent(UINT8 port_num, UINT8 port_current);
	#ifdef SUPPORT_PD_DP_DEVICE_NOTIFY
		extern void PD_DP_DEVICE_NOTIFY(void);
	#endif
#endif

#endif  /* OEM_PD_HAL_H */
