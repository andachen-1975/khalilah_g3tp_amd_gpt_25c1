/*******************************************************************************
* Copyright (C) 2016 ITE Tech. Inc. All rights reserved.
* FileName: ucsi.h
* Author  : Shawn Wang (ite01347)
* Version :
* Date    : 2016-3-22
* Brief   :
*******************************************************************************/
#ifndef _PD_COMMON_DEF_H_
#define _PD_COMMON_DEF_H_

#if (TYPEC_PD_SUPPORT)


	//Common define

	#define SmPD_Ch 			SMbusCh4
	#define PD_Port1            0	// Port 1 of PD
	#define PD_Port2            1	// Port 2 of PD
	#define PD_PortAll          1	// Number of PD ports for HP ALT mode support ,
	#define AMD_APU_PORT		0
	//#define PD_PortAll			2	// Number of PD ports for HP ALT mode support ,




	//I2C_TRANSFER_TUNNEL_SUPPORT
	#define PDStep_UpdateDone		0x01
	#define PDStep_HReset			0x02
	#define PDStep_HResetOff		0x03
	#define PDStep_GAID 			0x04
	#define PDStep_CheckStatus		0x05
	#define PDStep_ECWDT			0x06
	//I2C_TRANSFER_TUNNEL_SUPPORT


	/* ----------------------- */
	/*  Device SVID            */
	/* ----------------------- */
	#define USB_SID_PD                  0xFF00 /* power delivery PD SID */
	#define CYPRESS_SVID                0x04B4 /* Cypress SVID */
	#define HP_SVID                     0x03F0 /* HP SVID */
	#define LENOVO_SVID                 0x1E7F /* Lenovo SVID */
	#define SuperMUTT_SVID              0x045E /* Super MUTT SVID */
	#define AKITO_SVID                  0x8087 /* TBT3 Thunder3 Duo Pro SVID, AKITIO */
	#define Plugable_SVID               0x0451 /* Plugable USBc Docking Station SVID */
	#define Apple_29Watt_SVID           0x0000 /*  */
	#define DP_SVID                     0xFF01 /* For Display port*/
#endif


#endif

