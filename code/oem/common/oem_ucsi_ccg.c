//*****************************************************************************
//
//  oem_ucsi_opm_ppm.c
//
//  Copyright (c) 2012-
//
//  Created on: 2012/11/21
//
//      Author:
//
//*****************************************************************************
/* Include all header file */
#include "..\include.h"
#include "oem_include.h"

#if ((TYPEC_PD_TYPE & IFX_PD) && (UCSI_SUPPORT))

#if 0
void CCG_TEST_PULSE(BYTE proc_step)
{
	BYTE cnt;

	if ((GPCRE6!=OUTPUT)||IS_MASK_SET(GPDRE,BIT6))
	{
		GPCRE6 = OUTPUT;
		CLEAR_MASK(GPDRE,BIT6);
		WNCKR = 0x00;               // Delay 15.26 us
		WNCKR = 0x00;               // Delay 15.26 us
	}

	for (cnt = 0 ; cnt<proc_step; cnt++)
	{
		SET_MASK(GPDRE,BIT6);
		WNCKR = 0x00;               // Delay 15.26 us
		WNCKR = 0x00;               // Delay 15.26 us
		CLEAR_MASK(GPDRE,BIT6);
		WNCKR = 0x00;               // Delay 15.26 us
		WNCKR = 0x00;               // Delay 15.26 us
	}
}
#endif
static BYTE IFX_UPDATE_UCSI_STATUS(void)
{
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_UCSI_STATUS);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_UCSI_STATUS);

	if (I2CCompatibleWrite2Read(UCSI_PD_channel,CYPRESS_IFX_UCSI_ADDR,2,&PD_I2C_Write_Buffer,1,&u8UCSI_Status_Reg))
	{
		return TRUE;
	}

	return FALSE;
}

static BYTE IFX_UCSI_Reg_Read(WORD Cmd_Region,BYTE *R_data_buffer,BYTE R_Length)
{
	UCSI_TUNNEL_Buffer[0] = PD_CmdAddr_LSB(Cmd_Region);
	UCSI_TUNNEL_Buffer[1] = PD_CmdAddr_MSB(Cmd_Region);

	if (I2CCompatibleWrite2Read(UCSI_PD_channel,CYPRESS_IFX_UCSI_ADDR,2,&UCSI_TUNNEL_Buffer,R_Length,R_data_buffer))
	{
		return TRUE;
	}

	return FALSE;
}

static BYTE IFX_UCSI_Reg_Write(WORD Cmd_Region,BYTE *W_data_buffer,BYTE W_Length)
{
	BYTE i;
	UCSI_TUNNEL_Buffer[0] = PD_CmdAddr_LSB(Cmd_Region);
	UCSI_TUNNEL_Buffer[1] = PD_CmdAddr_MSB(Cmd_Region);

	for (i = 0; i < W_Length ; i++)
	{
		UCSI_TUNNEL_Buffer[i+2] = *W_data_buffer;
		W_data_buffer++;
	}

	if (I2CCompatibleWrite2Read(UCSI_PD_channel,CYPRESS_IFX_UCSI_ADDR,(W_Length+2),&UCSI_TUNNEL_Buffer,0,0))
	{
		return TRUE;
	}

	return FALSE;
}


void IfxUcsiReset(void)
{
	P_UCSI_DATA p = pPPM.pUCSI;
	std_memset(&pPPM,0x00,sizeof(T_PPM_HANDLE));
	pPPM.pUCSI = p;
}

BYTE IfxUcsiInit(XBYTE *pBuffer)
{
	if (pBuffer)
	{
		std_memset(pBuffer,0x00,sizeof(T_UCSI_DATA));
		pPPM.pUCSI = (P_UCSI_DATA)pBuffer;
		IfxUcsiReset();
	}

	u8UCSI_Tunnel_Proc = TUNNEL_WAIT_INIT;
	u8UCSI_Tunnel_Step = 0;
	//Init_PD_INT_Wakeup();
	return sizeof(T_UCSI_DATA);
}

void IFX_Tunnel_Proc_Change(BYTE proc_step)
{
	/* Proc Change Debug */
	UCSI_TUNNEL_DEBUG(0xC0+proc_step);
	u8UCSI_Tunnel_Step = 0;
	u8UCSI_Tunnel_Proc = proc_step;
}

BYTE IFX_Tunnel_Release_Interrupt(BYTE INTR)
{
	XBYTE result = FALSE;
	/* Release the IFX_INT# pin to high */
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_INTR_REG_ADDR);  // INTR_REG (0x0006)
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_INTR_REG_ADDR);
	PD_I2C_Write_Buffer[2] = INTR;  // Write one to clear for BIT3 (Release the INT# pin)

	if (I2CCompatibleWrite2Read(UCSI_PD_channel,CYPRESS_IFX_UCSI_ADDR,3,&PD_I2C_Write_Buffer,0,0))
	{
		CLEAR_MASK(u8UCSI_Int_Status,UCSI_Read_Interrupt);
		CLEAR_MASK(u8PD_Intr_Reg,UCSI_INTR);
		UCSI_TUNNEL_DEBUG(0xA2);
		result = TRUE;
	}

	return result;
}


void IFX_tunnel_set_alert(void)
{
	if (pPPM.u16NotifyMask & BIT0)
	{
		UCSI_TUNNEL_DEBUG(0xC5);
		SET_MASK(u8UCSI_OPM_Read_Done,OPM_Read_Done_Flag);
		//ECQEvent(QUCSI_Data_Ready, SCIMODE_NORMAL);
		//CCG_TEST_PULSE(2);
		ECQEvent(0x81,SCIMODE_FORCE);
	}
	else
	{
		UCSI_TUNNEL_DEBUG(0xC6);
	}
}

#if 0
BYTE IFX_Read_Interrupt_status(void)
{
	XBYTE result = FALSE;
	/* Read status*/
	PD_I2C_Write_Buffer[0] = 0x06;
	PD_I2C_Write_Buffer[1] = 0x00;
	u8UCSI_Int_Status = 0x00;

	if (I2CCompatibleWrite2Read(UCSI_PD_channel,CYPRESS_IFX_I2C_ADDR,2,&PD_I2C_Write_Buffer,1,&PD_I2C_Read_Buffer))
	{
		u8UCSI_Int_Status = PD_I2C_Read_Buffer[0];
		result = TRUE;
		return TRUE;
	}

	return result;
}
#endif

/**
 ** The main process of handling UCSI
 **
 **/

BYTE IfxUcsiRun(void)
{
	if (IS_MASK_SET(PD_select_flag1,PD_Flash))
	{
		if (u8UCSI_Tunnel_Proc != 0)
		{
			UCSI_TUNNEL_DEBUG(0xB2);
			u8UCSI_Tunnel_Proc = 0;
			u8UCSI_Tunnel_Step = 0;
			/* Stop the UCSI interface when Firmware Update */
			PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_UCSI_CONTROL);
			PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_UCSI_CONTROL);
			PD_I2C_Write_Buffer[2] = 0x02;  // 0x02 = Stop UCSI
			I2CCompatibleWrite2Read(UCSI_PD_channel,CYPRESS_IFX_UCSI_ADDR,3,&PD_I2C_Write_Buffer,0,0);
		}

		return 0;
	}

	//if (IS_MASK_CLEAR(PowerSeqFlag1, PCH_Power_On))
	//{
	//	return 0;	   //add for S5 OFF PD POWER OFF stop PD handle
	//}

	if (u8PD_DoProc != OEM_PD_EVENT_IDLE)	{ return 0; }

	switch (u8UCSI_Tunnel_Proc)
	{
	/* -------------------------------------------------------------------------------------- */
	/* 0. USCI TUNNEL Ready check */
	/* -------------------------------------------------------------------------------------- */
	case TUNNEL_WAIT_INIT:
		/* TUNNEL Initial Debug */
		UCSI_TUNNEL_DEBUG(0xA0);
		UCSI_TUNNEL_DEBUG(u8UCSI_Tunnel_Step);

		switch (u8UCSI_Tunnel_Step)
		{
		case 0:
			if (IFX_UPDATE_UCSI_STATUS())
			{
				if (IS_MASK_SET(u8UCSI_Status_Reg,B0_UCSI_START))
				{
					u8UCSI_Tunnel_Step = 5;
				}
				else
				{
					u8UCSI_Tunnel_Step = 1;
				}
			}

			break;

		case 1:
			PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_UCSI_CONTROL);
			PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_UCSI_CONTROL);
			PD_I2C_Write_Buffer[2] = 0x01;  // 0x01 = Start UCSI

			if (I2CCompatibleWrite2Read(UCSI_PD_channel,CYPRESS_IFX_UCSI_ADDR,3,&PD_I2C_Write_Buffer,0,0))
			{
				u8UCSI_Tunnel_Step = 2;
			}

			break;

		case 2:
			if (IFX_UCSI_Reg_Read(CYP_UCSI_Version,&pPPM.pUCSI->ucsiversion[0], CYP_UCSI_Version_SIZE))
			{
				//SET_MASK(PD_select_flag1,PD_UCSI_handle);
				if ((pPPM.pUCSI->ucsiversion[0] != 0x00)||(pPPM.pUCSI->ucsiversion[1] != 0x00)) // non-zero IFX-Version
				{
					u8UCSI_Tunnel_Step = 5;
				}
			}
			else
			{
				u8UCSI_Tunnel_Step = 4;
			}

			break;

		case 3:

			//if (IFX_UCSI_Reg_Read(CYP_UCSI_CCI,&pPPM.pUCSI->unCCI0, UCSI_CCI_SIZE))
			if (IFX_UCSI_Reg_Read(CYP_UCSI_CCI,&pPPM.pUCSI->unCCI.byte[0], CYP_UCSI_CCI_SIZE))
			{
				// if(pPPM.pUCSI->unCCI3.field.b1IdrResetCompleted)
				{
					//std_memset(&pPPM.pUCSI->unCCI0,0x00,UCSI_CCI_SIZE);
					std_memset(&pPPM.pUCSI->unCCI.byte[0],0x00,CYP_UCSI_CCI_SIZE);
					std_memset(&pPPM.pUCSI->pMsgIn,0x00,CYP_UCSI_MessageIn_SIZE);
					IFX_Tunnel_Proc_Change(TUNNEL_SERVICE);
				}
			}
			else
			{
				u8UCSI_Tunnel_Step = 4;
			}

			break;

		case 4:
			if (IS_UCSI_TUNNEL_INT())
			{
				u8UCSI_Tunnel_Step = 2;
			}

			break;

		case 5:

			//if (IFX_Read_Interrupt_status())
			if (IS_MASK_SET(u8UCSI_Int_Status,UCSI_Read_Interrupt))
			{
				u8UCSI_Tunnel_Step = 6;
			}
			else
			{
				u8UCSI_Tunnel_Step = 3;
			}

			break;

		case 6:
			if (IFX_Tunnel_Release_Interrupt(u8UCSI_Int_Status))
			{
				u8UCSI_Tunnel_Step = 3;
			}

			break;
		}

		break;

	/* -------------------------------------------------------------------------------------- */
	/* 1. USCI TUNNEL service check */
	/* -------------------------------------------------------------------------------------- */
	case TUNNEL_SERVICE:
		if (IS_MASK_SET(u8UCSI_Int_Status,UCSI_Read_Interrupt)
				&& IS_MASK_CLEAR(u8UCSI_OPM_Read_Done,OPM_Read_Done_Flag))
		{
			UCSI_TUNNEL_DEBUG(0xB1);
			//PDTMP +=1;
			IFX_Tunnel_Proc_Change(TUNNEL_LPM_SERVICE);
			break;
		}

		if (pPPM.E0cmd)
		{
			pPPM.E0cmd = 0;
			/* OPM Command Debug */
			UCSI_TUNNEL_DEBUG(0xB0);
			UCSI_TUNNEL_DEBUG(pPPM.pUCSI->stControl.u8Cmd);
			/* Clear CCI & Message In buffer */
			//std_memset(&pPPM.pUCSI->unCCI0,0x00,CYP_UCSI_CCI_SIZE);
			std_memset(&pPPM.pUCSI->unCCI.byte[0],0x00,CYP_UCSI_CCI_SIZE);
			std_memset(&pPPM.pUCSI->pMsgIn,0x00,CYP_UCSI_MessageIn_SIZE);
			/* Back Cmd used u8State */
			pPPM.u8State  = pPPM.pUCSI->stControl.u8Cmd;

			if (pPPM.pUCSI->stControl.u8Cmd != CMD_PPM_RESET)
			{
				pPPM.u32CmdTimeout = 10; // 1sec = 10 x100ms base
			}

			/* PPM RESET */
			if (pPPM.pUCSI->stControl.u8Cmd == CMD_PPM_RESET)
			{
				IfxUcsiReset();
				//for RS3 new UCSI driver
				//std_memset(&pPPM.pUCSI->unCCI0,0x00,UCSI_CCI_SIZE);
				std_memset(&pPPM.pUCSI->unCCI.byte[0],0x00,CYP_UCSI_CCI_SIZE);
				std_memset(&pPPM.pUCSI->pMsgIn,0x00,CYP_UCSI_MessageIn_SIZE);
			}
			/* SET NOTIFICATION */
			else if (pPPM.pUCSI->stControl.u8Cmd == CMD_SET_NOTIFICATION_ENABLE)
			{
				pPPM.u16NotifyMask = (pPPM.pUCSI->stControl.pCmdSpec[0]) |
									 (pPPM.pUCSI->stControl.pCmdSpec[1] << 8);

				if (pPPM.u16NotifyMask == 0)
				{
					IfxUcsiReset();
					//std_memset(&pPPM.pUCSI->unCCI0,0x00,UCSI_CCI_SIZE);
					std_memset(&pPPM.pUCSI->unCCI.byte[0],0x00,CYP_UCSI_CCI_SIZE);
					std_memset(&pPPM.pUCSI->pMsgIn,0x00,CYP_UCSI_MessageIn_SIZE);
				}
			}

			IFX_Tunnel_Proc_Change(TUNNEL_OPM_SERVICE);
			break;
		}

		break;

	/* -------------------------------------------------------------------------------------- */
	/*  2. LPM -> PPM -> OPM Service   */
	/* -------------------------------------------------------------------------------------- */
	case TUNNEL_LPM_SERVICE:
		if (IS_MASK_SET(u8UCSI_Int_Status,UCSI_Read_Interrupt))
		{
			if (IFX_UCSI_Reg_Read(CYP_UCSI_MessageIn,&pPPM.pUCSI->pMsgIn, CYP_UCSI_MessageIn_SIZE))
			{
				u8UCSI_Tunnel_Step = 1;

				//if (IFX_UCSI_Reg_Read(CYP_UCSI_CCI,&pPPM.pUCSI->unCCI0, CYP_UCSI_CCI_SIZE))
				if (IFX_UCSI_Reg_Read(CYP_UCSI_CCI,&pPPM.pUCSI->unCCI.byte[0], CYP_UCSI_CCI_SIZE))
				{
					u8UCSI_Tunnel_Step = 2;

					if (IFX_Tunnel_Release_Interrupt(u8UCSI_Int_Status))
					{
						CLEAR_MASK(PD_select_flag1,PD_UCSI_handle);  // Debug
						IFX_Tunnel_Proc_Change(TUNNEL_SERVICE);

						//if(pPPM.pUCSI->unCCI3.field.b1IdrResetCompleted == 0)
						if (pPPM.pUCSI->stControl.u8Cmd != CMD_PPM_RESET)
						{
							IFX_tunnel_set_alert();
						}
					}
				}
			}
		}
		else
		{
			UCSI_TUNNEL_DEBUG(0xC7);
			UCSI_TUNNEL_DEBUG(u8UCSI_Int_Status);

			if (IFX_Tunnel_Release_Interrupt(u8UCSI_Int_Status))
			{
				UCSI_TUNNEL_DEBUG(0xC8);
				IFX_Tunnel_Proc_Change(TUNNEL_SERVICE);
			}
		}

		break;

	/* -------------------------------------------------------------------------------------- */
	/*  3.  OPM -> PPM ->LPM Service    */
	/* -------------------------------------------------------------------------------------- */
	case TUNNEL_OPM_SERVICE:
		if (IFX_UCSI_Reg_Write(CYP_UCSI_MessageOut,&pPPM.pUCSI->pMsgOut,CYP_UCSI_MessageOut_SIZE))
		{
			u8UCSI_Tunnel_Step = 1;

			if (IFX_UCSI_Reg_Write(CYP_UCSI_CONTROL,&pPPM.pUCSI->stControl,CYP_UCSI_CONTROL_SIZE))
			{
				IFX_Tunnel_Proc_Change(TUNNEL_SERVICE);
			}
		}

		break;
	}

	return 0;
}
#endif


