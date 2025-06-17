/*
 * TITLE: OEM_ASM.H - OEM_PD_RTK_HP_ALT_MODE.H Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_PD_RTK_HP_ALT_MODE_H
#define OEM_PD_RTK_HP_ALT_MODE_H

#if ((TYPEC_PD_TYPE & RTK_PD) && HP_ALT_MODE_SUPPORT)
	extern void RtkPDHPAltModeHandlerT100ms(UINT8 port);
	extern void UsbcHpAltSetModeEnter(UINT8 port);
	extern void UsbcHpAltSetModeExit(UINT8 port);
	extern void PD_Proc_VDMMsgReceive(UINT8 port, UINT8 vdm_msg_len, UINT8 *vdm_msg);
	extern void rt_pd_send_vdm_cmd_success(UINT8 port);
	extern void rt_pd_send_vdm_cmd_error_chk(UINT8 port);
	extern void rt_pd_get_vdm_cmd_error_chk(UINT8 port);
	extern void PD_HPAlt_SyncLedStatus(UINT8 port);

	extern void HPAltSetConfig(UINT8 port);
	extern void PD_HPAlt_SetPwrBtnEnable(UINT8 port);
	extern void HpAltHandleModeEntry(UINT8 port);
	extern void HpAltHandleModeExit(UINT8 port);
	extern void PD_HPAlt_ChkVWMsg(UINT8 port, UINT8 *vw_msg);
#endif /* ((TYPEC_PD_TYPE & RTK_PD) && HP_ALT_MODE_SUPPORT) */
#endif /* OEM_PD_RTK_HP_ALT_MODE_H */
