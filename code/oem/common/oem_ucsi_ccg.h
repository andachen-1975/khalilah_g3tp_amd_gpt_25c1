//*****************************************************************************
//
//  oem_ucsi_cyp_ccg4.h
//
//  Copyright (c) 2012-
//
//  Created on: 2012/11/21
//
//      Author:
//
//*****************************************************************************

#ifndef OEM_UCSI_CYP_IFX_H
#define OEM_UCSI_CYP_IFX_H

#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & IFX_PD))
#define UCSI_TUNNEL_DEBUG(X)     //RamDebug(X)

/* ----------------------- */
/*  IFX TUNNEL HW Setting */
/* ----------------------- */
#define UCSI_PD_channel         PD_SMBusCH
#define CYPRESS_IFX_UCSI_ADDR  IFX_ADDR
#define IS_UCSI_TUNNEL_INT()    IS_PD1_IRQ_ASSERT()


/* ----------------------- */
/*  IFX TUNNEL SW Setting */
/* ----------------------- */
//#define UCSI_TUNNEL_VERSION     0x0100 //  V1.0


/* ----------------------- */
/*   UCSI region Offset  */
/* ----------------------- */
enum _CYP_UCSI_REGION_OFFSET_
{
	CYP_UCSI_Version = 0xF000,
	CYP_UCSI_Reserved = 0xF002,
	CYP_UCSI_CCI = 0xF004,
	CYP_UCSI_CONTROL = 0xF008,
	CYP_UCSI_MessageIn = 0xF010,
	CYP_UCSI_MessageOut = 0xF020
};

/* ----------------------- */
/*   UCSI region SIZE  */
/* ----------------------- */
enum _CYP_UCSI_REGION_SIZE_
{
	CYP_UCSI_Version_SIZE = 2,
	CYP_UCSI_Reserved_SIZE = 2,
	CYP_UCSI_CCI_SIZE = 4,
	CYP_UCSI_CONTROL_SIZE = 8,
	CYP_UCSI_MessageIn_SIZE = 16,
	CYP_UCSI_MessageOut_SIZE = 16
};


/* ----------------------- */
/*   u8UCSI_Tunnel_Proc       */
/* ----------------------- */
enum _UCSI_TUNNEL_Proc_
{
	TUNNEL_WAIT_INIT = 0,
	TUNNEL_SERVICE,
	TUNNEL_LPM_SERVICE,
	TUNNEL_OPM_SERVICE
};


/* ----------------------- */
/*   Function Extern       */
/* ----------------------- */
#if (UCSI_SUPPORT)
	extern XBYTE IfxUcsiInit(XBYTE *pBuffer);
	extern XBYTE IfxUcsiRunT10ms(void);
	extern void IfxUcsiReset(void);
	//extern BYTE IFX_UCSI_Reg_Read(WORD Cmd_Region, BYTE *R_data_buffer, BYTE R_Length);
	//extern BYTE IFX_UCSI_Reg_Write(WORD Cmd_Region, BYTE *W_data_buffer, BYTE W_Length);
#endif
//extern BYTE UPDATE_UCSI_STATUS(void);
//extern void CCG_TEST_PULSE(BYTE proc_step);
#endif
#endif
