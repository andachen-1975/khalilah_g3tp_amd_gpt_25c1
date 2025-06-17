//*****************************************************************************
// Filename: OEM_PD_CCG4.c  For Chipset: ITE.IT85XX
//
// Function: USB-C Power delivery chip function example
//
// Author: ITE
//
// Created on: 2017/xx/xx
//
// Copyright (c) 2009 - , ITE Tech. Inc. All Rights Reserved.
//*****************************************************************************
/* Include all header file */
#include "..\include.h"
#include "oem_include.h"

#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & IFX_PD))

static void PD_SetProcEvent(XBYTE evt, XBYTE len);
static BYTE PD_VDMCtrl_Px(BYTE port_num, BYTE PackageType, BYTE Lenght);
static void UsbcHpAltSetModeEnter(UINT8 port);
static void UsbcHpAltSetModeExit(UINT8 port);
static void HpAltHandleModeEntry(UINT8 port);
static void HpAltHandleModeExit(UINT8 port);
static void HpAltSendDiscoverModeVdm(UINT8 port);
static void HPAltSetConfig(UINT8 port);
static BYTE PD_HPAlt_GetVWire(UINT8 port);
static BYTE PD_HPAlt_SetVWire(UINT8 port, UINT8 OPCode, UINT8 INDEX, UINT8 DATA0, UINT8 DATA1);
static void PD_HPAlt_SyncLedStatus(BYTE port);
static void PD_HPAlt_SetPwrBtnEnable(UINT8 port);
static void PD_HPAlt_ChkVWMsg(BYTE port);
static void PD_Proc_VDMMsgReceive(BYTE port, BYTE MsgLen);
static void UsbcHpAltSetModeEnter(UINT8 port);
static BYTE PD_Get_DeviceInfo(WORD WCMD, BYTE RLen, XBYTE *bVarRd);
static void OemPd_Runtime_WatchDog(void);
static BYTE PD_PowerPathCtrl(BYTE port_num,BYTE onoff);
static void Oem_Pd_CheckPortPwr(void);



#define IS_PARTNER_SINK(x)     (((x&0x1C)==BIT2)? 1 : 0)
#define IS_PARTNER_SOURCE(x)   (((x&0x1C)==BIT3)? 1 : 0)
#define IS_PD_I2C_INT_Active()		IS_PD1_IRQ_ASSERT()


/**
 * @brief Retrieves device information via I2C communication.
 *
 * This function sends a command to the device using the provided command word (WCMD),
 * and reads back device information into the supplied buffer. The command is split into
 * LSB and MSB and placed into the I2C write buffer. The function then performs an I2C
 * write followed by a read operation to obtain the requested data.
 *
 * @param WCMD   The command word to send to the device (typically register address).
 * @param RLen   The number of bytes to read from the device.
 * @param bVarRd Pointer to the buffer where the read data will be stored.
 *
 * @return Status byte indicating the result of the I2C operation.
 *
 * @note Refer to the specification [Table 4 - DEVICE_MODE Register] for command details.
 */
static BYTE PD_Get_DeviceInfo(WORD WCMD,BYTE RLen,XBYTE *bVarRd)
{
	/**
		Refer spec [Table 4 - DEVICE_MODE Register]
	**/
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(WCMD);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(WCMD);
	return I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,2,PD_I2C_Write_Buffer,RLen,bVarRd);
}


/**
 * @brief Sets up and writes the EVENT_MASK register for the specified PD port.
 *
 * This function prepares a buffer to configure the EVENT_MASK register for a given
 * USB Power Delivery (PD) port (PortN). The register address is selected based on
 * the port number (0 or 1), and the buffer is filled with the appropriate command
 * and data bytes according to the PD controller specification (see Table 46 - EVENT_MASK Register).
 * The buffer is then sent via an I2C-compatible write operation.
 *
 * @param PortN The PD port number (0 for Port 0, non-zero for Port 1).
 * @return BYTE The result of the I2C-compatible write operation.
 */
static BYTE PD_EvtMask_Px(BYTE PortN)
{
	/**
		Refer spec [Table 46 - EVENT_MASK Register]
	**/
	WORD EVENT_MASK_REG = CY_PD_REG_EVENT_MASK_P0;

	if (PortN!=0)
	{
		EVENT_MASK_REG = CY_PD_REG_EVENT_MASK_P1;
	}

	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(EVENT_MASK_REG);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(EVENT_MASK_REG);
	PD_I2C_Write_Buffer[2] = 0xFE;
	PD_I2C_Write_Buffer[3] = 0x0F;
	PD_I2C_Write_Buffer[4] = 0x03;
	PD_I2C_Write_Buffer[5] = 0x00;
	return I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,6,PD_I2C_Write_Buffer,0,0);
}

/**
 * @brief Sets the Sink PDO (Power Data Objects) list for the specified port.
 *
 * This function prepares and writes a buffer containing the Sink PDO list to the
 * appropriate I2C address for the given port number. The buffer is constructed
 * according to the USB Power Delivery specification (section 5.3.2.2: Changing the Sink PDO List).
 * Each PDO entry is written in a specific format, and the function supports up to 7 PDOs.
 *
 * @param PortN The port number (0-based) for which the Sink PDO list should be set.
 * @return BYTE Result of the I2CCompatibleWrite2Read operation.
 *
 * @note The function assumes that PD_I2C_Write_Buffer and PD_I2C_Read_Buffer are
 *       properly defined and accessible. The address calculation is based on the
 *       CY_PD_REG_FWDATA_MEMEORY_ADDR_P0 macro and the port number.
 *       The buffer is filled with predefined PDO values.
 */
static BYTE PD_SetSINKPDO_Px(BYTE PortN)
{
	WORD CmdAddr_temp = 0;
	CmdAddr_temp = CY_PD_REG_FWDATA_MEMEORY_ADDR_P0 +(0x1000*PortN);
	/**
		Refer sepc [section 5.3.2.2  Changing the Sink PDO List ]
	**/
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
	//SNKP 0x50, 0x4B, 0x4E
	PD_I2C_Write_Buffer[2] = 0x50; //P
	PD_I2C_Write_Buffer[3] = 0x4B; //K
	PD_I2C_Write_Buffer[4] = 0x4E; //N
	PD_I2C_Write_Buffer[5] = 0x53; //S
	// PDO 0, 0x2C, 0x91, 0x01, 0x36
	PD_I2C_Write_Buffer[6] = 0x2C; //
	PD_I2C_Write_Buffer[7] = 0x91; //
	PD_I2C_Write_Buffer[8] = 0x01; //
	PD_I2C_Write_Buffer[9] = 0x36; //
	// PDO 1, 0xA6, 0xD0, 0x02, 0x00
	PD_I2C_Write_Buffer[10] = 0xA6; //
	PD_I2C_Write_Buffer[11] = 0xD0; //
	PD_I2C_Write_Buffer[12] = 0x02; //
	PD_I2C_Write_Buffer[13] = 0x00; //
	// PDO 2 0x96, 0x20, 0x03, 0x00
	PD_I2C_Write_Buffer[14] = 0x96; //
	PD_I2C_Write_Buffer[15] = 0x20; //
	PD_I2C_Write_Buffer[16] = 0x03; //
	PD_I2C_Write_Buffer[17] = 0x00; //
	// PDO 3, 0x7D, 0xC0, 0x03, 0x00
	PD_I2C_Write_Buffer[18] = 0x7D; //
	PD_I2C_Write_Buffer[19] = 0xC0; //
	PD_I2C_Write_Buffer[20] = 0x03; //
	PD_I2C_Write_Buffer[21] = 0x00; //
	// PDO 4, 0x64, 0xB0, 0x04, 0x00
	PD_I2C_Write_Buffer[22] = 0x64; //
	PD_I2C_Write_Buffer[23] = 0xB0; //
	PD_I2C_Write_Buffer[24] = 0x04; //
	PD_I2C_Write_Buffer[25] = 0x00; //
	// PDO 5, 0x4C, 0x18, 0x06, 0x00
	PD_I2C_Write_Buffer[26] = 0x4C; //
	PD_I2C_Write_Buffer[27] = 0x18; //
	PD_I2C_Write_Buffer[28] = 0x06; //
	PD_I2C_Write_Buffer[29] = 0x00; //
	// PDO 6, 0xF4, 0x41, 0x06, 0x00
	PD_I2C_Write_Buffer[30] = 0xF4; //
	PD_I2C_Write_Buffer[31] = 0x41; //
	PD_I2C_Write_Buffer[32] = 0x06; //
	PD_I2C_Write_Buffer[33] = 0x00; //
	return I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,34,PD_I2C_Write_Buffer,0,&PD_I2C_Read_Buffer);
}

/**
 * @brief Selects a Sink PDO (Power Data Object) for the specified port.
 *
 * This function writes the selected Sink PDO index to the appropriate register
 * for the given port number using I2C communication. It prepares the I2C write buffer
 * with the command address and the selected PDO, then performs the write-read operation.
 *
 * If the alternative code path (disabled by #if 1) is enabled, it first reads the effective
 * Sink PDO mask, then writes the selected PDO value combined with the mask.
 *
 * @param PortN      The port number to select the Sink PDO for.
 * @param selectpdo  The index of the Sink PDO to select.
 *
 * @return Returns the result of the I2C write-read operation, or 1 if the operation is successful
 *         in the alternative code path, or 0 otherwise.
 */
static BYTE PD_SELECT_SINK_PDO_Px(BYTE PortN, BYTE selectpdo)
{
	BYTE ret = 0;
	WORD CmdAddr_temp = 0;
#if 1
	ret = 1;
	CmdAddr_temp = CY_PD_REG_SELECT_SINK_PDO_P0 +(0x1000*PortN);
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[2] = selectpdo;
	return I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,3,PD_I2C_Write_Buffer,0,&PD_I2C_Read_Buffer);
#else
	CmdAddr_temp = CY_PD_REG_EFFECTIVE_SINK_PDO_MASK_P0 +(0x1000*PortN);
	/**
		Refer sepc [section 5.3.2.2  Changing the Sink PDO List ]
	**/
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);

	if (I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,2,PD_I2C_Write_Buffer,1,&PD_I2C_Read_Buffer))
	{
		ret = 1;
		CmdAddr_temp = CY_PD_REG_SELECT_SINK_PDO_P0 +(0x1000*PortN);
		PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
		PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
		PD_I2C_Write_Buffer[2] = (PD_I2C_Read_Buffer[0]&0x80) | selectpdo;
		return I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,3,PD_I2C_Write_Buffer,0,&PD_I2C_Read_Buffer);
	}

	return ret;
#endif
}

/**
 * @brief Selects and applies an effective Sink PDO (Power Data Object) for a specified port.
 *
 * This function communicates with a PD (Power Delivery) controller via I2C to select
 * and apply a specific Sink PDO for the given port. The function prepares the I2C write
 * buffer with the appropriate command address and PDO selection, then performs an I2C
 * write-read transaction to update the effective Sink PDO.
 *
 * @param PortN      The port number to which the Sink PDO selection should be applied.
 * @param selectpdo  The Sink PDO index or value to be selected for the specified port.
 *
 * @return Returns the result of the I2CCompatibleWrite2Read operation, which typically
 *         indicates success (non-zero) or failure (zero) of the I2C transaction.
 *
 * @note The function contains conditional compilation for two different methods of
 *       selecting the Sink PDO, controlled by the preprocessor directive.
 *       - The default method writes the selected PDO directly.
 *       - The alternative method (disabled by default) first reads the PDO mask,
 *         then writes the selected PDO with additional bit manipulation.
 *
 * @see Refer to the USB Power Delivery specification, section 5.3.2.2 "Changing the Sink PDO List"
 *      for more details on Sink PDO selection.
 */
static BYTE PD_EFFECTIVE_SINK_PDO_Px(BYTE PortN, BYTE selectpdo)
{
	BYTE ret = 0;
	WORD CmdAddr_temp = 0;
#if 1
	ret = 1;
	CmdAddr_temp = CY_PD_REG_EFFECTIVE_SINK_PDO_P0 +(0x1000*PortN);
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[2] = selectpdo;
	return I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,3,PD_I2C_Write_Buffer,0,&PD_I2C_Read_Buffer);
#else
	CmdAddr_temp = CY_PD_REG_EFFECTIVE_SINK_PDO_MASK_P0 +(0x1000*PortN);
	/**
		Refer sepc [section 5.3.2.2  Changing the Sink PDO List ]
	**/
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);

	if (I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,2,PD_I2C_Write_Buffer,1,&PD_I2C_Read_Buffer))
	{
		ret = 1;
		CmdAddr_temp = CY_PD_REG_SELECT_SINK_PDO_P0 +(0x1000*PortN);
		PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
		PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
		PD_I2C_Write_Buffer[2] = (PD_I2C_Read_Buffer[0]&0x80) | selectpdo;
		return I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,3,PD_I2C_Write_Buffer,0,&PD_I2C_Read_Buffer);
	}

	return ret;
#endif
}

/**
 * @brief Sends a command over I2C to retrieve the maximum sink current for a specified port.
 *
 * This function prepares a buffer with a specific command and address based on the given port number,
 * then performs an I2C-compatible write followed by a read operation to obtain the maximum sink current.
 *
 * @param PortN The port number for which to retrieve the maximum sink current.
 * @return BYTE The result of the I2C write-read operation, typically indicating success or failure.
 */
static BYTE PD_SINK_MAX_CUR_Px(BYTE PortN)
{
	WORD CmdAddr_temp = 0;
	CmdAddr_temp = CY_PD_REG_FWDATA_MEMEORY_ADDR_P0 +(0x1000*PortN);
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
	// 0x2C, 0x01, 0xA6, 0x00, 0x96, 0x00, 0x7D, 0x00, 0x64, 0x00, 0x4C, 0x00, 0xF4, 0x01
	PD_I2C_Write_Buffer[2] = 0x2C;
	PD_I2C_Write_Buffer[3] = 0x01;
	PD_I2C_Write_Buffer[4] = 0xA6;
	PD_I2C_Write_Buffer[5] = 0x00;
	PD_I2C_Write_Buffer[6] = 0x96; //
	PD_I2C_Write_Buffer[7] = 0x00; //
	PD_I2C_Write_Buffer[8] = 0x7D; //
	PD_I2C_Write_Buffer[9] = 0x00; //
	PD_I2C_Write_Buffer[10] = 0x64; //
	PD_I2C_Write_Buffer[11] = 0x00; //
	PD_I2C_Write_Buffer[12] = 0x4C; //
	PD_I2C_Write_Buffer[13] = 0x00; //
	PD_I2C_Write_Buffer[14] = 0xF4; //
	PD_I2C_Write_Buffer[15] = 0x01; //
	return I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,16,PD_I2C_Write_Buffer,0,&PD_I2C_Read_Buffer);
}

/**
 * @brief Sends an extended sink capability command over I2C for the specified port.
 *
 * This function prepares a buffer with a specific command sequence and writes it to the
 * I2C interface to communicate extended sink capabilities for a given port number.
 * The command address is calculated based on the port number, and the buffer is filled
 * with predefined values required by the protocol.
 *
 * @param PortN The port number (0-based) for which the extended sink capability command is sent.
 * @return BYTE The result of the I2CCompatibleWrite2Read operation.
 */
static BYTE PD_EXTEND_SINK_CAP_Px(BYTE PortN)
{
	WORD CmdAddr_temp = 0;
	CmdAddr_temp = CY_PD_REG_FWDATA_MEMEORY_ADDR_P0 +(0x1000*PortN);
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
	//0xF0, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0A, 0x05, 0x0F, 0x64, 0x00, 0x00, 0x00
	PD_I2C_Write_Buffer[2] = 0xF0;
	PD_I2C_Write_Buffer[3] = 0x03;
	PD_I2C_Write_Buffer[4] = 0x00;
	PD_I2C_Write_Buffer[5] = 0x00;
	PD_I2C_Write_Buffer[6] = 0x00; //
	PD_I2C_Write_Buffer[7] = 0x00; //
	PD_I2C_Write_Buffer[8] = 0x00; //
	PD_I2C_Write_Buffer[9] = 0x00; //
	PD_I2C_Write_Buffer[10] = 0x01; //
	PD_I2C_Write_Buffer[11] = 0x01; //
	PD_I2C_Write_Buffer[12] = 0x01; //
	PD_I2C_Write_Buffer[13] = 0x00; //
	PD_I2C_Write_Buffer[14] = 0x00; //
	PD_I2C_Write_Buffer[15] = 0x00; //
	PD_I2C_Write_Buffer[16] = 0x00; //
	PD_I2C_Write_Buffer[17] = 0x00; //
	PD_I2C_Write_Buffer[18] = 0x00; //
	PD_I2C_Write_Buffer[19] = 0x0A; //
	PD_I2C_Write_Buffer[20] = 0x05; //
	PD_I2C_Write_Buffer[21] = 0x0F; //
	PD_I2C_Write_Buffer[22] = 0x64; //
	PD_I2C_Write_Buffer[23] = 0x00; //
	PD_I2C_Write_Buffer[24] = 0x00; //
	PD_I2C_Write_Buffer[25] = 0x00; //
	return I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,26,PD_I2C_Write_Buffer,0,&PD_I2C_Read_Buffer);
}

/**
 * @brief Sends a control command to the specified PD (Power Delivery) port via I2C.
 *
 * This function constructs the appropriate command address for the given port,
 * prepares the I2C write buffer with the command, and performs an I2C-compatible
 * write operation to the PD controller.
 *
 * @param PortN The PD port number (0-based index).
 * @param Cmd   The control command to send.
 * @return BYTE The result of the I2C write operation.
 */
static BYTE PD_DoControl_Px(BYTE PortN,BYTE Cmd)
{
	WORD CmdAddr_temp = 0;
	CmdAddr_temp = CY_PD_REG_PD_CONTROL_P0 +(0x1000*PortN);
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[2] = Cmd;
	return I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,3,PD_I2C_Write_Buffer,0,0);
}

/**
 * @brief Enables or disables the PD (Power Delivery) port(s) via I2C communication.
 *
 * This function reads the current PD port enable register value, modifies the enable bits
 * according to the specified port and enable flag, and writes the updated value back.
 * It supports single or dual port configurations, and can enable/disable individual or both ports.
 * If disabling, it also exits the alternate mode for the affected port(s).
 *
 * @param PortN   The port number to enable/disable (0, 1, or both depending on PD_PortAll).
 * @param enable  Set to 1 to enable the port, 0 to disable.
 *
 * @note
 * - The function uses global variables and macros such as PD_PortAll, BIT0, BIT1, etc.
 * - Communication is performed via I2CCompatibleWrite2Read.
 * - If disabling, UsbcHpAltSetModeExit is called for the affected port(s).
 * - No action is taken if the I2C read/write fails.
 */
void PD_EnDisPort_Px(BYTE PortN,BYTE enable)
{
	BYTE ret;
	WORD CmdAddr_temp = 0;
	CmdAddr_temp = CY_PD_REG_PDPORT_ENABLE;	                // 0x2C CMD
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
	ret = I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,2,PD_I2C_Write_Buffer,1,&PD_I2C_Read_Buffer);

	//pdRamDebug(0x50);
	//pdRamDebug(PD_I2C_Read_Buffer[0]);
	//pdRamDebug(PortSwitch);
	if (!ret)
	{
		return;
	}

	if (PD_PortAll == 1)
	{
		if (enable)
		{
			PD_I2C_Write_Buffer[2] = (PD_I2C_Read_Buffer[0]|(BIT0));
		}
		else
		{
			PD_I2C_Write_Buffer[2] = (PD_I2C_Read_Buffer[0]&(~BIT0));
		}
	}
	else if (PD_PortAll == 2)
	{
		if (PortN == 0)
		{
			if (enable)
			{
				PD_I2C_Write_Buffer[2] = (PD_I2C_Read_Buffer[0]|(BIT0));
			}
			else
			{
				PD_I2C_Write_Buffer[2] = (PD_I2C_Read_Buffer[0]&(~BIT0));
			}
		}
		else if (PortN == 1)
		{
			if (enable)
			{
				PD_I2C_Write_Buffer[2] = (PD_I2C_Read_Buffer[0]|(BIT1));
			}
			else
			{
				PD_I2C_Write_Buffer[2] = (PD_I2C_Read_Buffer[0]&(~BIT1));
			}
		}
		else
		{
			if (enable)
			{
				PD_I2C_Write_Buffer[2] = (PD_I2C_Read_Buffer[0]|(BIT0+BIT1));
			}
			else
			{
				PD_I2C_Write_Buffer[2] = (PD_I2C_Read_Buffer[0]&(~(BIT0+BIT1)));
			}
		}
	}

	//pdRamDebug(0x51);
	//pdRamDebug(PD_I2C_Write_Buffer[0]);
	//pdRamDebug(PD_I2C_Write_Buffer[1]);
	//pdRamDebug(PD_I2C_Write_Buffer[2]);
	ret = I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,3,PD_I2C_Write_Buffer,0,0);

	if (!ret)
	{
		return;
	}

	if (!enable)
	{
		if (PD_PortAll == 1)
		{
			UsbcHpAltSetModeExit(0);
		}
		else if (PD_PortAll == 2)
		{
			if (PortN == 0)
			{
				UsbcHpAltSetModeExit(0);
			}
			else if (PortN == 1)
			{
				UsbcHpAltSetModeExit(1);
			}
			else
			{
				UsbcHpAltSetModeExit(0);
				UsbcHpAltSetModeExit(1);
			}
		}
	}

	//PD_SetProcEvent(OEM_PD_EVENT_IDLE,0);
}

/**
 * @brief Enforces the UFP (Upstream Facing Port) mode on the specified USB PD port.
 *
 * This function manages the process of switching the USB PD port role between UFP (Sink) and DRP (Dual Role Port)
 * based on the 'enable' parameter. It handles the necessary I2C communication to configure the port role, manages
 * state transitions, and handles retries in case of communication failures.
 *
 * The function operates as a state machine, using the global variable 'u8PD_DoProc_Step' to track the current step.
 * It performs the following key actions:
 *   - Disables the port before changing its role.
 *   - Waits for the required delay between disable and enable operations.
 *   - Configures the port role via I2C write operations.
 *   - Handles success and failure cases, including retry logic.
 *   - Re-enables the port and signals completion or failure events.
 *
 * @param PortN  The port number to configure (typically 0 or 1).
 * @param enable If non-zero, sets the port to UFP (Sink) mode; if zero, restores DRP (Dual Role Port) mode.
 *
 * @note This function relies on several global variables and macros for state management, I2C communication,
 *       and event signaling. It should be called as part of a larger USB PD port management process.
 */
void PD_EnForceUFP_Px(BYTE PortN,BYTE enable)
{
	BYTE ret;
	WORD CmdAddr_temp = 0;

	//Set port to UFP for disalbe 5V output request.
	switch (u8PD_DoProc_Step)
	{
	case 0://Set port disable.
		PD_EnDisPort_Px(PortN,0);
		u8PD_DoProc_Step = 1;
		break;

	// it's need waiting 100ms between disable and enable
	case 8://Send control byte to "Write data memory"
		CmdAddr_temp = CY_PD_REG_FWDATA_MEMEORY_ADDR_P0+(0x1000*PortN);
		/**
			Refer sepc [section 5.3.3 - Port Configuration Change ]
		**/
		PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
		PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);

		if (enable)
		{
			// Set to SINK (UFP) for turn off 5V
			PD_I2C_Write_Buffer[2] = 0x00; //Byte 0: Desired port role (0 = Sink, 1 = Source, 2 = Dual Role)
			PD_I2C_Write_Buffer[3] = 0x00; //Byte 1: Default port role in case of Dual Role (0 = Sink, 1 = Source)
			PD_I2C_Write_Buffer[4] = 0x00; // DRP toggle enable (in case of Dual Role port)
			PD_I2C_Write_Buffer[5] = 0x00; //Byte 3: Try.SRC / Try.SNK enable in case of Dual Role port (0 = DRP, 1 = Try.SRC DRP, 2 = Try.SNK DRP)
			//if (PortN)
			//{
			//	CLEAR_MASK(u8TypeC_Port_Enable, AlreadyDisableReq2);
			//}
			//else
			//{
			//	CLEAR_MASK(u8TypeC_Port_Enable, AlreadyDisableReq1);
			//}
		}
		else
		{
			// Set to DRP for return normal mode
			PD_I2C_Write_Buffer[2] = 0x02; //Byte 0: Desired port role (0 = Sink, 1 = Source, 2 = Dual Role)
			PD_I2C_Write_Buffer[3] = 0x00; //Byte 1: Default port role in case of Dual Role (0 = Sink, 1 = Source)
			PD_I2C_Write_Buffer[4] = 0x01; // DRP toggle enable (in case of Dual Role port)
			PD_I2C_Write_Buffer[5] = 0x00; //Byte 3: Try.SRC / Try.SNK enable in case of Dual Role port (0 = DRP, 1 = Try.SRC DRP, 2 = Try.SNK DRP)
			//if (PortN)
			//{
			//	CLEAR_MASK(u8TypeC_Port_Enable, AlreadyEnableReq2);
			//}
			//else
			//{
			//	CLEAR_MASK(u8TypeC_Port_Enable, AlreadyEnableReq1);
			//}
		}

		ret = I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,6,PD_I2C_Write_Buffer,0,&PD_I2C_Read_Buffer);

		if (ret)
		{
			if (enable)
			{
				if (PortN)
				{
					UsbcHpAltSetModeExit(1);
					CLEAR_MASK(u8TypeC_Port_Enable, AlreadyDisableReq2);
				}
				else
				{
					UsbcHpAltSetModeExit(0);
					CLEAR_MASK(u8TypeC_Port_Enable, AlreadyDisableReq1);
				}
			}
			else
			{
				if (PortN)
				{
					CLEAR_MASK(u8TypeC_Port_Enable, AlreadyEnableReq2);
				}
				else
				{
					CLEAR_MASK(u8TypeC_Port_Enable, AlreadyEnableReq1);
				}
			}

			u8PD_DoProc_Step = 9;
		}
		else
		{
			if (PDRetryCount < 10)
			{
				PDRetryCount++;
				u8PD_PortEnable_Count = 1;                // if fail 50 ms retry as PD vender request.
			}

			u8PD_DoProc_Step = 30;
		}

		break;

	case 9:// 0x14, Change PD Port Parameters
		if (PD_DoControl_Px(PortN,CY_PD_CTRL_CHANGE_PD_PORT_PARAMETERS))
		{
			u8PD_DoProc_Step = 10;
			//u8PD_WaitResponse = 0x00;
		}

		break;

	// It's wait INT and received event code between case 9 and case 14.

	case 14://Set port enable
		PD_EnDisPort_Px(PortN,1);
		// As cypress define, when port set enable, it's need 20ms delay
		u8PD_DoProc_Step=15;
		break;

	case 20:
		// done
		PD_SetProcEvent(OEM_PD_EVENT_IDLE,0);
		break;

	case 30:
		u8PD_DoProc_Step=31;
		break;

	case 38:
		// fail done
		PD_EnDisPort_Px(PortN,1);
		PD_SetProcEvent(OEM_PD_EVENT_IDLE,0);
		break;

	default:
		u8PD_DoProc_Step++;
		break;
	}
}

/**
 * @brief Reads firmware version information from the device.
 *
 * This function reads version information for the specified firmware number (FW_Num)
 * from the device using I2C communication. The address is calculated based on the
 * firmware number, and the number of bytes to read is determined accordingly.
 *
 * The data read from the device corresponds to the following:
 *   - Bit[7:0]   : Boot loader version
 *   - Bit[15:8]  : FW1 Version
 *   (Refer to Table 16 - READ_ALL_VERSION Register)
 *
 * @param FW_Num The firmware number to read version information for.
 * @return BYTE  The result of the I2C read operation.
 */
static BYTE PD_ReadAllVer_FwX(BYTE FW_Num)
{
	BYTE ret;
	WORD CmdAddr_temp = 0;
	BYTE rlen = 0;
	CmdAddr_temp = CY_PD_REG_READ_ALL_VERSION+(0x10*FW_Num);
	rlen = 16-(8*FW_Num);
	/**
	/**
		Refer to [Table 16 - READ_ALL_VERSION Register]
		Bit[7:0] :  Boot loader version
		Bit[15:8] : FW1 Version
	**/
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
	ret = I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,2,PD_I2C_Write_Buffer,rlen,&PD_I2C_Read_Buffer);
	return ret;
}

/**
 * @brief Retrieves the current Power Data Object (PDO) for the specified port.
 *
 * This function calculates the register address for the current PDO based on the port number,
 * prepares the I2C write buffer with the address, and performs an I2C-compatible write-read
 * operation to fetch the PDO data from the hardware. The function returns the result of the
 * I2C operation.
 *
 * @param port_num The port number for which to retrieve the current PDO.
 * @return BYTE Result of the I2C-compatible write-read operation.
 *
 * @note
 *   - The register address is calculated as CY_PD_REG_CURRENT_PDO_P0 + (0x1000 * port_num).
 *   - The CURRENT_PDO register format is described in Table 37, where Byte[3:0] indicates the active PDO.
 */
static BYTE PD_GetCurrentPDO_Px(BYTE port_num)
{
	BYTE ret;
	WORD CmdAddr_temp = 0;
	CmdAddr_temp = CY_PD_REG_CURRENT_PDO_P0+(0x1000*port_num);
	/**
		Refer to [Table 37 CURRENT_PDO Register]
		Byte[3:0] : Active PDO
	**/
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
	//PDRWsmbus(CYPRESS_IFX_I2C_ADDR,PD_I2C_Write_Buffer,PD_I2C_Read_Buffer,2,4);
	ret = I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,2,PD_I2C_Write_Buffer,4,&PD_I2C_Read_Buffer);
	return ret;
}

/**
 * @brief Initiates a Discover SVID (Standard or Vendor ID) VDM command over I2C for the specified port.
 *
 * This function prepares and sends a Discover SVID command according to the USB Power Delivery specification
 * (refer to section 4.3.2 - VDM Handling). It constructs the command buffer, writes it via I2C, and if successful,
 * triggers further VDM control handling.
 *
 * @param port_num The port number to which the Discover SVID command should be sent.
 * @return BYTE Returns the result of the I2C write/read operation or the result of the VDM control function.
 */
static BYTE PD_DiscoverSvid_Px(BYTE port_num)
{
	BYTE ret;
	WORD CmdAddr_temp = 0;
	CmdAddr_temp = CY_PD_REG_FWDATA_MEMEORY_ADDR_P0+(0x1000*port_num);
	/**
		Refer sepc [section 4.3.2 - VDM Handling]
	**/
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[2] = CY_PD_VDM_CMD_DISCOVER_SVID & 0x0f;
	PD_I2C_Write_Buffer[3] = 0x80;
	PD_I2C_Write_Buffer[4] = USB_SID_PD;
	PD_I2C_Write_Buffer[5] = USB_SID_PD >> 8;
	//PDRWsmbus(CYPRESS_IFX_I2C_ADDR,PD_I2C_Write_Buffer,NULL,6,0);
	ret = I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,6,PD_I2C_Write_Buffer,0,&PD_I2C_Read_Buffer);

	if (ret)
	{
		ret = PD_VDMCtrl_Px(port_num,CY_PD_VDM_CTRL_MODE_SOP,4);
	}

	return ret;
}

/**
 * @brief Sends a Discover Identity VDM command over I2C for the specified port.
 *
 * This function constructs and sends a Discover Identity (Discover Ident) Vendor Defined Message (VDM)
 * command to the USB Power Delivery (PD) controller for the given port number. It prepares the command
 * buffer according to the PD specification (see section 4.3.2 - VDM Handling) and initiates the I2C
 * transaction. If the I2C write/read operation is successful, it further controls the VDM process.
 *
 * @param port_num The port number (0-based) to which the Discover Identity command should be sent.
 * @return BYTE Returns the result of the operation. Non-zero indicates success, zero indicates failure.
 */
static BYTE PD_DiscoverIdent_Px(BYTE port_num)
{
	BYTE ret;
	WORD CmdAddr_temp = 0;
	CmdAddr_temp = CY_PD_REG_FWDATA_MEMEORY_ADDR_P0+(0x1000*port_num);
	/**
		Refer sepc [section 4.3.2 - VDM Handling]
	**/
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[2] = CY_PD_VDM_CMD_DISCOVER_IDENT & 0x0f;
	PD_I2C_Write_Buffer[3] = 0x80;
	PD_I2C_Write_Buffer[4] = USB_SID_PD;
	PD_I2C_Write_Buffer[5] = USB_SID_PD >> 8;
	//PDRWsmbus(CYPRESS_IFX_I2C_ADDR,PD_I2C_Write_Buffer,NULL,6,0);
	ret = I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,6,PD_I2C_Write_Buffer,0,&PD_I2C_Read_Buffer);

	if (ret)
	{
		ret = PD_VDMCtrl_Px(port_num,CY_PD_VDM_CTRL_MODE_SOP,4);
	}

	return ret;
}

/**
 * @brief Sends a VDM (Vendor Defined Message) control command to the specified port.
 *
 * This function constructs and sends a VDM control command over I2C to the PD controller
 * for the given port number. It writes the VDM mode and length to the appropriate register
 * address based on the port number.
 *
 * @param port_num     The port number to which the command is sent (0-based).
 * @param PackageType  The VDM mode or package type to be set (Byte[0] of the register).
 * @param Lenght       The length of the VDM package (Byte[1] of the register).
 *
 * @return Returns the result of the I2C write operation.
 *
 * @note The function sets a delay flag (PD_ALTCmdDelay) for the specified port after sending the command.
 * @note The register address is calculated based on the port number and the base address.
 * @note Refer to the specification [Table 29 - VDM_CONTROL Register] for register details.
 */
static BYTE PD_VDMCtrl_Px(BYTE port_num,BYTE PackageType,BYTE Lenght)
{
	BYTE ret;
	WORD CmdAddr_temp = 0;
	CmdAddr_temp = CY_PD_REG_U_VDM_CTRL_ADDR_P0+(0x1000*port_num);
	/**
		Refer sepc [Table 29 - VDM_CONTROL Register]
		Byte[0]: VDM Mode
		Byte[1]: Legth
	**/
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[2] = PackageType;
	PD_I2C_Write_Buffer[3] = Lenght;
	// For test only
	//PDRWsmbus(CYPRESS_IFX_I2C_ADDR,PD_I2C_Write_Buffer,NULL,4,0);
	ret = I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,4,PD_I2C_Write_Buffer,0,&PD_I2C_Read_Buffer);
	//if (ret)
	{
		PD_ALTCmdDelay[port_num] = 1;
	}
	return ret;
}

/**
 * @brief Receives a Power Delivery (PD) message for the specified port.
 *
 * This function reads a PD message from the hardware for the given port number.
 * It determines the correct memory address based on the port, limits the message
 * length to a maximum of 32 bytes, and performs an I2C-compatible read operation
 * to retrieve the message data.
 *
 * @param port_num The PD port number to receive the message from.
 * @param MsgLen   The length of the message to receive (requested length).
 *
 * @return BYTE Returns 0 on success, or a non-zero value on failure.
 */
static BYTE PD_ReceiveMsg_Px(BYTE port_num,BYTE MsgLen)
{
	BYTE ret = 1;
	BYTE bytecnt;
	WORD CmdAddr_temp = 0;
	//PORT_BYTE_PNTR PD_RspCode_Pntr;
	CmdAddr_temp = CY_PD_REG_BOOTDATA_MEMEORY_ADDR_P0+(0x1000*port_num);

	if (MsgLen > 32)        // Port0 Length, Table 23
	{
		bytecnt = 32;
	}
	else
	{
		bytecnt = MsgLen ; // Port0 Length, Table 23
	}

	if (bytecnt)
	{
		PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
		PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
		//PDRWsmbus(CYPRESS_IFX_I2C_ADDR,PD_I2C_Write_Buffer,PD_I2C_Read_Buffer,2,bytecnt);
		ret = I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,2,PD_I2C_Write_Buffer,bytecnt,&PD_I2C_Read_Buffer);
	}

	//*PD_RspCode_Pntr = 0;
	return ret;
}

#if 0
/**
 * @brief Processes Power Delivery (PD) messages for the specified port.
 *
 * This function handles various PD-related commands (CMD) for the given port number (port_num).
 * It updates the PD process state or triggers further PD events based on the received command and
 * the current PD swap result. The function supports handling of contract, DR_SWAP, VDM, and source
 * capability messages for multiple ports.
 *
 * @param port_num The PD port number (typically 0 or 1).
 * @param CMD      The command/message identifier to process.
 *
 * Command handling includes:
 * - OEM_RECEIVED_PD_CONTRACT_PORTx: Triggers a check of PD status.
 * - OEM_RECEIVED_DR_SWAP_MSG_PORTx: Handles DR_SWAP results and may trigger VDM discovery or other swaps.
 * - OEM_RECEIVED_VDM_PORTx: Placeholder for VDM message handling.
 * - OEM_RECEIVED_SOURACE_CAP_PORTx: Triggers retrieval of current PDO.
 *
 * The function uses port-specific result pointers and event triggers to manage PD state transitions.
 */
static void PD_ProcessMsg_Px(BYTE port_num,BYTE CMD)
{
	PORT_BYTE_PNTR Pd_SwapResult_Pntr;
	Pd_SwapResult_Pntr = &Pd_SwapResultP0;

	if (port_num != 0)
	{
		Pd_SwapResult_Pntr = &Pd_SwapResultP1;
	}

	if (CMD == (OEM_RECEIVED_PD_CONTRACT_PORT0+0x10*port_num))
	{
		//If CCG is UFP, EC triggers a DR_SWAP to configure CCG as DFP
		//u8PD_DoProc = OEM_CHECK_PD_STATUS_PORT0;
		PD_SetProcEvent(OEM_CHECK_PD_STATUS_PORT0+0x10*port_num,0);
	}
	else if (CMD == (OEM_RECEIVED_DR_SWAP_MSG_PORT0+0x10*port_num))
	{
		if ((*Pd_SwapResult_Pntr&0x0F) == 0x00)
		{
			//DR SWAP
			if ((*Pd_SwapResult_Pntr&0xF0) == 0x00)
			{
				//DR SWAP OK
				//u8PD_DoProc = OEM_VDM_DISCOVER_SVIDS_PORT1;
				PD_SetProcEvent(OEM_VDM_DISCOVER_SVIDS_PORT0+0x10*port_num,0);
			}
			else if ((*Pd_SwapResult_Pntr&0xF0) == 0x20)
			{
				//#if (SUPPORT_DP_DRP)
				//u8PD_DoProc = OEM_DR_SWAP_PORT1;
				//#endif
			}
		}
	}
	else if (CMD == (OEM_RECEIVED_VDM_PORT0+0x10*port_num))
	{
	}
	else if (CMD == (OEM_RECEIVED_SOURACE_CAP_PORT0+0x10*port_num))
	{
		//u8PD_DoProc = OEM_GET_CURRENT_PDO_PORT1;
		PD_SetProcEvent(OEM_GET_CURRENT_PDO_PORT0+0x10*port_num,0);
	}
}
#endif

/**
 * @brief Initializes and manages the PD (Power Delivery) event mask and related state machine.
 *
 * This function implements a step-based state machine to initialize the PD controller(s),
 * configure event masks, retrieve device and firmware information, and set up power delivery
 * sink capabilities for one or more Type-C ports. It is intended to be called periodically
 * (e.g., from a main loop or timer interrupt) and progresses through various steps based on
 * the current state and responses from the PD controller(s).
 *
 * The main steps include:
 *   - Resetting and initializing the PD chip and interrupt masks.
 *   - Querying device mode and boot mode reason.
 *   - Setting event masks for each PD port.
 *   - Signaling EC (Embedded Controller) initialization completion.
 *   - Reading firmware version information for each PD port.
 *   - Setting and selecting SINK PDOs (Power Data Objects) for power negotiation.
 *   - Querying and setting maximum sink current and extended sink capabilities.
 *   - Updating system power state information (S0/S5).
 *   - Posting events to the PD event handler upon completion or failure.
 *
 * The function uses several global/static variables to track the current step, wait for
 * responses, and store retrieved information. It also supports multi-port configurations
 * via conditional compilation.
 *
 * Note:
 *   - The function relies on several helper functions (e.g., PD_Get_DeviceInfo, PD_EvtMask_Px,
 *     PD_DoControl_Px, PD_ReadAllVer_FwX, etc.) to interact with the PD controller hardware.
 *   - The state machine can be reset or advanced externally by modifying the step variable.
 *   - Proper synchronization with hardware and event posting is required for correct operation.
 */
static void PD_SetEvtMask(void)
{
	//Chip init
	//Interrupt mask init
	//Get All port status (For EC reset, PD not reset with ec)
	BYTE i;
	u8PD_StableCount = 30;	// To wait PD stable after reset

	if (u8PD_WaitResponse)
	{
		u8PD_WaitResponse--;
		return;
	}

	switch (u8PD_DoProc_Step)
	{
	case 0://Get mode
		PDRSTCnt = 0;

		if (PD_Get_DeviceInfo(CY_PD_REG_DEVICE_MODE_ADDR,1,&u8PD_DevMode))
		{
			u8PD_DoProc_Step = 1;
			u8PD_WaitResponse = 3;
		}

		break;

	case 1://Chk mode,Set Mask
		if (IS_MASK_CLEAR(u8PD_DevMode,BIT0+BIT1))
		{
			// Boot Mode , not correct
			if (PD_Get_DeviceInfo(CY_PD_REG_BOOT_MODE_REASON,1,&u8PD_BootModeReason))
			{
				u8PD_DoProc_Step = 30;
				u8PD_WaitResponse = 3;
			}
		}
		else
		{
			if (PD_EvtMask_Px(0))
			{
				u8PD_DoProc_Step = 2;
				u8PD_WaitResponse = 3;
			}
		}

		break;

	case 2://Set Mask
#if (PD_PortAll>1)
		if (PD_EvtMask_Px(1))
#endif
		{
			u8PD_DoProc_Step = 3;
			u8PD_WaitResponse = 3;
		}

		break;

	case 3:// Set EC init
		if (PD_DoControl_Px(0,CY_PD_CTRL_EC_INITIALIZATION_COMPLETE))
		{
			u8PD_DoProc_Step = 4;
			u8PD_WaitResponse = 3;
			//u8PD_WaitResponse = 0x00;
		}

		break;

	case 4:
		// Set EC init
#if (PD_PortAll>1)
		if (PD_DoControl_Px(1,CY_PD_CTRL_EC_INITIALIZATION_COMPLETE))
#endif
		{
			u8PD_DoProc_Step = 5;
			u8PD_WaitResponse = 3;
			//u8PD_WaitResponse = 0x00;
		}

		break;

	case 5:

		//Get PD Fw1 version.
		if (PD_ReadAllVer_FwX(0))
		{
			u8PD_FwVersion0 = PD_I2C_Read_Buffer[15];

			for (i = 0; i < 16 ; i++)
			{
				CCGx_PD_BL_FW1_Version[i] = PD_I2C_Read_Buffer[i];
			}

			//u8IfxPD_FW1_Ver0 = (PD_I2C_Read_Buffer[15] + 0x30); // trans ASCII
			u8IfxPD_FW1_Ver0 = (PD_I2C_Read_Buffer[15]); // update PD FW1 Version_0 to EC RAM 0x0CB8.
			u8IfxPD_FW1_Comma = 0x2E;
			//u8IfxPD_FW1_Ver1 = (PD_I2C_Read_Buffer[14] + 0x30); // // trans ASCII
			u8IfxPD_FW1_Ver1 = (PD_I2C_Read_Buffer[14]); // update PD FW1 Version_1 to EC RAM 0x0CBA.
			u8PD_DoProc_Step = 6;
			u8PD_WaitResponse = 3;
		}

		break;

	case 6:
		//Get PD Fw2 version.
#if (PD_PortAll>1)
		if (PD_ReadAllVer_FwX(1))
		{
			u8PD_FwVersion1 = PD_I2C_Read_Buffer[7];

			for (i = 0; i < 8 ; i++)
			{
				CCGx_PD_FW2_Version[i] = PD_I2C_Read_Buffer[i];
			}

			u8PD_DoProc_Step = 7;
			u8PD_WaitResponse = 3;
		}

#else
		u8PD_DoProc_Step = 7;
#endif

		//PD_InfoPowerState_S0();
		if (SystemIsS5)
		{
			PD_InfoPowerState_S5();
			// Assume type-c port default enable.
			//SET_MASK(u8TypeC_Port_Enable, AlreadyEnable);
		}
		else
		{
			PD_InfoPowerState_S0();
			// Assume type-c port default disable.
			//CLEAR_MASK(u8TypeC_Port_Enable, AlreadyEnable);
		}

		SET_MASK(u8TypeC_Port_Enable,SyncAgain_flag+SyncAgain_flag2);
		break;

	case 7:
		if (PD_SetSINKPDO_Px(0))
		{
			u8PD_DoProc_Step = 8;
			u8PD_WaitResponse = 1;
		}

		break;

	case 8:
		if (PD_SELECT_SINK_PDO_Px(0,0x40))
		{
			u8PD_DoProc_Step = 9;
			u8PD_WaitResponse = 3;
		}

		break;

	case 9:
		if (PD_EFFECTIVE_SINK_PDO_Px(0,0x40))
		{
			u8PD_DoProc_Step = 10;
			u8PD_WaitResponse = 3;
		}

		break;

	case 10:
		if (PD_SetSINKPDO_Px(1))
		{
			u8PD_DoProc_Step = 11;
			u8PD_WaitResponse = 1;
		}

		break;

	case 11:
		if (PD_SELECT_SINK_PDO_Px(1,0x40))
		{
			u8PD_DoProc_Step = 14;
			u8PD_WaitResponse = 3;
		}

		break;

	case 14:
		if (PD_EFFECTIVE_SINK_PDO_Px(1,0x40))
		{
			u8PD_DoProc_Step = 15;
			u8PD_WaitResponse = 3;
		}

		break;

	case 15:
		if (PD_SINK_MAX_CUR_Px(0))
		{
			u8PD_DoProc_Step = 16;
			u8PD_WaitResponse = 1;
		}

		break;

	case 16:
		if (PD_DoControl_Px(0,0x23))
		{
			u8PD_DoProc_Step = 17;
			u8PD_WaitResponse = 3;
		}

		break;

	case 17:
		if (PD_SINK_MAX_CUR_Px(1))
		{
			u8PD_DoProc_Step = 18;
			u8PD_WaitResponse = 1;
		}

		break;

	case 18:
		if (PD_DoControl_Px(1,0x23))
		{
			u8PD_DoProc_Step = 19;
			u8PD_WaitResponse = 3;
		}

		break;

	case 19:
		if (PD_EXTEND_SINK_CAP_Px(0))
		{
			u8PD_DoProc_Step = 20;
			u8PD_WaitResponse = 1;
		}

		break;

	case 20:
		if (PD_DoControl_Px(0,0x27))
		{
			u8PD_DoProc_Step = 21;
			u8PD_WaitResponse = 3;
		}

		break;

	case 21:
		if (PD_EXTEND_SINK_CAP_Px(1))
		{
			u8PD_DoProc_Step = 22;
			u8PD_WaitResponse = 1;
		}

		break;

	case 22:
		if (PD_DoControl_Px(1,0x27))
		{
			u8PD_DoProc_Step = 23;
			u8PD_WaitResponse = 3;
		}

		break;

	case 23:
		// done
		PD_SetProcEvent(OEM_PD_EVENT_IDLE,0);
		PD_SetProcEvent(OEM_CHECK_PD_STATUS_PORT0,0);
#if (PD_PortAll>1)
		PD_SetProcEvent(OEM_CHECK_PD_STATUS_PORT1,0);
#endif
		//u8PD_DoProc = OEM_CHECK_PD_STATUS_PORT0;
		//u8PD_DoProc_Step = 0x00;
		break;

	case 30:
		// fail done
		PD_SetProcEvent(OEM_PD_EVENT_IDLE,0);
		break;

	default:
		u8PD_DoProc_Step = 0x00;
		break;
	}
}


static BYTE PD_ChkTypeCStatus(BYTE PortN)
{
	BYTE ret;
	WORD CmdAddr_temp = 0;
	//PORT_BYTE_PNTR PD_TypeCStatus_pntr;
	CmdAddr_temp = CY_PD_REG_TYPE_C_STATUS_P0+(0x1000*PortN);
	//if (PortN == 0)
	//{
	//	PD_TypeCStatus_pntr = &Pd_TypeCStatusP0;
	//}
	//else
	//{
	//	PD_TypeCStatus_pntr = &Pd_TypeCStatusP1;
	//}
	/**
		Refer spec [Table 36 - TYPE_C_STATUS Register]
	**/
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
	//PDRWsmbus(CYPRESS_IFX_I2C_ADDR,PD_I2C_Write_Buffer,PD_TypeCStatus_pntr,2,1);	// read byte
	//*PD_TypeCStatus_pntr = 0;
	asPDDataS[PortN].Pd_TypeCStatus = 0x00;
	ret = I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,2,PD_I2C_Write_Buffer,1,&PD_I2C_Read_Buffer);

	if (ret)
	{
		//*PD_TypeCStatus_pntr = PD_I2C_Read_Buffer[0];
		asPDDataS[PortN].Pd_TypeCStatus = PD_I2C_Read_Buffer[0];
		CLEAR_MASK(asPDDataS[PortN].Status1, PdPortConnect+PdCCPolarity);

		if (IS_MASK_SET(asPDDataS[PortN].Pd_TypeCStatus,BIT0))	// b0: 0: Port not connected to partner, 1: Port connected to partner
		{
			SET_MASK(asPDDataS[PortN].Status1,PdPortConnect);
		}

		if (IS_MASK_SET(asPDDataS[PortN].Pd_TypeCStatus,BIT1))	// b1: 0: CC1, 1: CC2
		{
			SET_MASK(asPDDataS[PortN].Status1,PdCCPolarity);
		}
	}

	return ret;
}


/**
 * @brief Checks the PD (Power Delivery) status for the specified port.
 *
 * This function reads the PD_STATUS register for the given port number via I2C,
 * parses the status bits, and updates the corresponding status fields in the
 * asPDDataS structure. It also manages factory tool status flags and controls
 * power if required by the configuration.
 *
 * The function performs the following:
 * - Constructs the PD_STATUS register address for the specified port.
 * - Initiates an I2C read to fetch the PD status.
 * - Updates contract, power role, and data role status bits.
 * - Sets or clears factory tool attachment flags based on the PD status.
 * - Optionally controls GPIO power if enabled by configuration.
 * - Updates global FAStatus variables for each port.
 *
 * @param PortN The port number to check PD status for.
 * @return BYTE Returns non-zero if the I2C read was successful, zero otherwise.
 */
static BYTE PD_ChkPdStatus(BYTE PortN)
{
	BYTE ret;
	WORD CmdAddr_temp = 0;
	//PORT_BYTE_PNTR PD_CurStatus_pntr;
	CmdAddr_temp = CY_PD_REG_PD_STATUS_P0+(0x1000*PortN);
	/**
		Refer spec [Table 35 - PD_STATUS Register]
	**/
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
	//PDRWsmbus(CYPRESS_IFX_I2C_ADDR,PD_I2C_Write_Buffer,PD_CurStatus_pntr,2,2);	// read word
	//*PD_CurStatus_pntr = 0x00;
	//asPDDataS[PortN].Status1 = 0x00;
	CLEAR_MASK(asPDDataS[PortN].Status1,PdCurContract+PdCurPowrRole+PdCurDataRole);
	ret = I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,2,PD_I2C_Write_Buffer,4,&PD_I2C_Read_Buffer);

	if (ret)
	{
		if (IS_MASK_SET(PD_I2C_Read_Buffer[1],BIT2))		//BIT10
		{
			SET_MASK(asPDDataS[PortN].Status1,PdCurContract);
		}

		if (IS_MASK_SET(PD_I2C_Read_Buffer[1],BIT0))		//BIT8
		{
			SET_MASK(asPDDataS[PortN].Status1,PdCurPowrRole);
			CLEAR_MASK(asPDDataS[PortN].FAStat,PWR_ATTACHED);   // for factory tool use!!
			SET_MASK(asPDDataS[PortN].FAStat,DFP_ATTACHED);     // for factory tool use!!
#if ((TYPEC_PD_PORT_POWER_CONTROL) && (TYPEC_PD_TYPE & IFX_PD))
			cyp_PD_GpioPowerCtrl(PortN,0);
#endif
		}
		else
		{
			SET_MASK(asPDDataS[PortN].FAStat,PWR_ATTACHED);     // for factory tool use!!
			CLEAR_MASK(asPDDataS[PortN].FAStat,DFP_ATTACHED);   // for factory tool use!!
		}

		// As CY spec define, when PD not contract, the BIT8 is invalid.
		if (IS_MASK_CLEAR(asPDDataS[PortN].Status1,PdCurContract))
		{
			CLEAR_MASK(asPDDataS[PortN].FAStat,PWR_ATTACHED);
			SET_MASK(asPDDataS[PortN].FAStat,DFP_ATTACHED);     // for factory tool use!!

			if (asPDDataS[PortN].Pd_TypeCStatus == 0)
			{
				CLEAR_MASK(asPDDataS[PortN].FAStat,DFP_ATTACHED);
			}
		}

		if (IS_MASK_SET(PD_I2C_Read_Buffer[0],BIT6))		//BIT6
		{
			SET_MASK(asPDDataS[PortN].Status1,PdCurDataRole);	//DRP
		}

		PD1_FAStatus=asPDDataS[0].FAStat;
#if (PD_PortAll >= 2)
		PD2_FAStatus=asPDDataS[1].FAStat;
#endif
	}

	return ret;
}


/**
 * @brief Handles the Data Role Swap (DR_SWAP) process for the specified PD port.
 *
 * This function initiates a Data Role Swap operation on the given port. It first sets the PD event to idle.
 * If the port's PD status is valid and a current contract exists, it checks the current data role:
 *   - If the port is a Downstream Facing Port (DFP), it triggers a VDM Discover Identity command.
 *   - If the port is not a DFP, it attempts to trigger a Data Role Swap control command.
 * In all cases, the PD event is set to idle at the end.
 *
 * @param PortN The PD port number to perform the DR_SWAP operation on.
 */
static void PD_DoDR_SWAP(BYTE PortN)
{
	//PORT_BYTE_PNTR PD_PdStatus_pntr;
	PD_SetProcEvent(OEM_PD_EVENT_IDLE,0);
	return;

	if (PD_ChkPdStatus(PortN))
	{
		if (IS_MASK_SET(asPDDataS[PortN].Status1,PdCurContract))
		{
			if (IS_MASK_SET(asPDDataS[PortN].Status1,PdCurDataRole))
			{
				//DFP
				// Get SVID
				PD_SetProcEvent(OEM_PD_EVENT_IDLE,0);
				PD_SetProcEvent(OEM_VDM_DISCOVER_IDENT_PORT0+PortN*0x10,0);
			}
			else
			{
				if (!PD_DoControl_Px(PortN,CY_PD_CTRL_TRIGGER_DATA_ROLE_SWAP))
				{
					return;
				}
			}
		}

		PD_SetProcEvent(OEM_PD_EVENT_IDLE,0);
	}
}


/**
 * @brief Handles the USB Power Delivery (PD) Vendor Defined Message (VDM) Discover SVID process for a given port.
 *
 * This function manages the state machine for discovering Standard or Vendor IDs (SVIDs) on a specified PD port.
 * It performs the following steps:
 *   1. Checks the current power role and, if appropriate, reads the current PDO (Power Data Object) to update
 *      contract current, voltage, and wattage for the port.
 *   2. Initiates the SVID discovery process.
 *   3. Sets the PD process event to idle upon completion.
 *   4. Resets the process step if an unexpected state is encountered.
 *
 * @param PortN The PD port number to perform the SVID discovery on.
 */
static void PD_VDM_DISCOVER_SVID(BYTE PortN)
{
	BYTE PD_PWR_ROLE;
	PD_SetProcEvent(OEM_PD_EVENT_IDLE,0);
	return;

	if (u8PD_DoProc_Step==0)
	{
		PD_PWR_ROLE = IS_MASK_CLEAR(asPDDataS[PortN].Status1,PdCurPowrRole);

		if (PD_PWR_ROLE)
		{
			if (PD_GetCurrentPDO_Px(PortN))
			{
				/**
					Refer spec [Table 37 - CURRENT_PDO Register]
					Byte[3:0] : Active PDO
				**/
				asPDDataS[PortN].ContractCurrent = ((PD_I2C_Read_Buffer[0]) + ((PD_I2C_Read_Buffer[1]&0x03)<<8));			//*10
				asPDDataS[PortN].ContractVolt = (((PD_I2C_Read_Buffer[2]&0x0F)<<8) + (PD_I2C_Read_Buffer[1]&0xFC))>>2;	//*50
				asPDDataS[PortN].ContractWatt = ((((asPDDataS[PortN].ContractVolt)/10) * ((asPDDataS[PortN].ContractCurrent/10)))/10); //0.5W
			}
		}

		u8PD_DoProc_Step = 1;
	}
	else if (u8PD_DoProc_Step == 1)
	{
		if (PD_DiscoverSvid_Px(PortN))
		{
			u8PD_DoProc_Step = 2;
		}
	}
	else if (u8PD_DoProc_Step == 2)
	{
		PD_SetProcEvent(OEM_PD_EVENT_IDLE,0);
	}
	else
	{
		u8PD_DoProc_Step = 0;
	}
}


/**
 * @brief Handles the USB Power Delivery (PD) Vendor Defined Message (VDM) Discover Identity process for a given port.
 *
 * This function manages the state machine for the Discover Identity command as part of the PD protocol.
 * It performs the following steps:
 *   1. Initializes the process and sets the PD event to idle.
 *   2. If the current step is 0, checks the power role and retrieves the current PDO (Power Data Object) information,
 *      including contract current, voltage, and wattage, from the PD controller via I2C.
 *   3. Advances the process step to 1.
 *   4. If the current step is 1, attempts to perform the Discover Identity command for the specified port.
 *      If successful, advances the process step to 2.
 *   5. If the current step is 2, sets the PD event to idle.
 *   6. For any other step, resets the process step to 0.
 *
 * @param PortN The PD port number to process.
 */
static void PD_VDM_DISCOVER_IDENT(BYTE PortN)
{
	BYTE PD_PWR_ROLE;
	PD_SetProcEvent(OEM_PD_EVENT_IDLE,0);
	return;

	if (u8PD_DoProc_Step==0)
	{
		PD_PWR_ROLE = IS_MASK_CLEAR(asPDDataS[PortN].Status1,PdCurPowrRole);

		if (PD_PWR_ROLE)
		{
			if (PD_GetCurrentPDO_Px(PortN))
			{
				/**
					Refer spec [Table 37 - CURRENT_PDO Register]
					Byte[3:0] : Active PDO
				**/
				asPDDataS[PortN].ContractCurrent= ((PD_I2C_Read_Buffer[0]) + ((PD_I2C_Read_Buffer[1]&0x03)<<8));			//*10
				asPDDataS[PortN].ContractVolt = (((PD_I2C_Read_Buffer[2]&0x0F)<<8) + (PD_I2C_Read_Buffer[1]&0xFC))>>2;	//*50
				asPDDataS[PortN].ContractWatt = ((((asPDDataS[PortN].ContractVolt)/10) * ((asPDDataS[PortN].ContractCurrent/10)))/10); //0.5W
			}
		}

		u8PD_DoProc_Step = 1;
	}
	else if (u8PD_DoProc_Step == 1)
	{
		if (PD_DiscoverIdent_Px(PortN))
		{
			u8PD_DoProc_Step = 2;
		}
	}
	else if (u8PD_DoProc_Step == 2)
	{
		PD_SetProcEvent(OEM_PD_EVENT_IDLE,0);
	}
	else
	{
		u8PD_DoProc_Step = 0;
	}
}

/**
 * @brief Checks and updates the status of a specified USB Power Delivery (PD) port.
 *
 * This function evaluates the Type-C and PD status of the given port, updates internal
 * status structures, manages power and alternate mode state, and triggers relevant events
 * based on the connection and contract state. It handles both connection and disconnection
 * scenarios, including resetting status fields and controlling power paths as needed.
 *
 * @param PortN The index of the PD port to check and update.
 *
 * Functionality overview:
 * - Checks if the Type-C connection is present on the specified port.
 * - If connected:
 *   - Updates message ID timer and evaluates partner role (source/sink).
 *   - Handles CC polarity and updates status accordingly.
 * - If disconnected:
 *   - Clears power flags and resets all PD-related status fields for the port.
 *   - Manages alternate mode exit and power path control if configured.
 * - Updates FAStat to reflect the current connection and polarity status.
 * - If a valid PD contract is present, triggers events for further PD processing,
 *   such as getting current PDO or performing data role swap.
 *
 */
static void PD_ChkPdPortStatus(BYTE PortN)
{
	//Get Type C status
	if (PD_ChkTypeCStatus(PortN))
	{
		//Set Event
		if (IS_MASK_SET(asPDDataS[PortN].Status1,PdPortConnect))
		{
			u8PdAdp_MSGID_Time = 5;

			//SET_MASK(u8Sys_Ctrl3,USBPD_CONNECT);
			if (IS_PARTNER_SOURCE(asPDDataS[PortN].Pd_TypeCStatus))
			{
			}
			else if (IS_PARTNER_SINK(asPDDataS[PortN].Pd_TypeCStatus))
			{
			}
			else
			{
				//other
			}

			if (IS_MASK_SET(asPDDataS[PortN].Status1,PdCCPolarity))  // PD CC Polarity ;  0:CC1 ;1:CC2.
			{
			}
			else	// Here is CC1 side.
			{
			}
		}
		else
		{
			if (((asPDDataS[PortN].ContractVolt* 5)/100)< 20)
			{
				CLEAR_MASK(u8POWER_FLAG1, pdadp_lower20V);
			}

			asPDDataS[PortN].Pd_TypeCStatus = 0;
			asPDDataS[PortN].Status1 = 0;
			asPDDataS[PortN].Status3 = 0;
			asPDDataS[PortN].SVID = 0;
			asPDDataS[PortN].ContractCurrent = 0;
			asPDDataS[PortN].ContractVolt = 0;
			asPDDataS[PortN].ContractWatt = 0;
			asPDDataS[PortN].PwrStat = 0;
			asPDDataS[PortN].SVIDMsgID = 0;
			asPDDataS[PortN].Pd_SwapResult = 0;
			asPDDataS[PortN].dly_get_pdo = 0;
			asPDDataS[PortN].PD_DP_Status = 0;
			//asPDDataS[PortN].SvidRetry = 0;
			PDRetryCount = 0;
#if (HP_ALT_MODE_SUPPORT)
			UsbcHpAltSetModeExit(PortN);
#endif
#if (TYPEC_PD_CHARGER)
#if (!TYPEC_PD_PORT_POWER_CONTROL)
			PD_PowerPathCtrl(PortN,0xff);
			//IfxPDSetPowerDisable(PortN);
#else   //Support_CYPD_PortPwrGPIOCtrl
#if ((TYPEC_PD_PORT_POWER_CONTROL) && (TYPEC_PD_TYPE & IFX_PD))
			cyp_PD_GpioPowerCtrl(PortN,0);
#endif
#endif
#endif
		}

		if (asPDDataS[PortN].Pd_TypeCStatus != 0)
		{
			//SET_MASK(PD_STATUS, PD_Port0_Plug);
			if (IS_MASK_SET(asPDDataS[PortN].Status1,PdCCPolarity)) // PD CC Polarity ;  0:CC1 ;1:CC2.
			{
				//SET_MASK(PD_STATUS, PD_Port0_CC2);
				//PD1_FAStatus = PORT_PARTNER_CONN_STATUS | CC_POLARITY | DFP_ATTACHED;
				asPDDataS[PortN].FAStat = PORT_PARTNER_CONN_STATUS | CC_POLARITY | DFP_ATTACHED;
			}
			else
			{
				//SET_MASK(PD_STATUS, PD_Port0_CC1);
				//PD1_FAStatus = PORT_PARTNER_CONN_STATUS | DFP_ATTACHED;
				asPDDataS[PortN].FAStat = PORT_PARTNER_CONN_STATUS | DFP_ATTACHED;
			}
		}
		else
		{
			//CLEAR_MASK(PD_STATUS, PD_Port0_CC1);
			//CLEAR_MASK(PD_STATUS, PD_Port0_CC2);
			//CLEAR_MASK(PD_STATUS, PD_Port0_Plug);
			//PD1_FAStatus = 0x00;
			//asPDDataS[PortN].FAStat = 0;
			CLEAR_MASK(asPDDataS[PortN].FAStat, PORT_PARTNER_CONN_STATUS+CC_POLARITY);
		}

		if (PD_ChkPdStatus(PortN))
		{
			//Set Event
			PD_SetProcEvent(OEM_PD_EVENT_IDLE,0);

			if (IS_MASK_SET(asPDDataS[PortN].Status1,PdCurContract))
			{
				if (IS_MASK_CLEAR(asPDDataS[PortN].Status1,PdCurPowrRole))
				{
					//PD_SetProcEvent(OEM_GET_CURRENT_PDO_PORT0+PortN*0x10,0);
					asPDDataS[PortN].dly_get_pdo = delay_get_pdo_time;
				}

				if (IS_MASK_SET(asPDDataS[PortN].Status1,PdCurDataRole))
				{
					//DFP
					// Get SVID
					PD_SetProcEvent(OEM_VDM_DISCOVER_IDENT_PORT0+PortN*0x10,0);
				}
				else
				{
					//UFP
					//#if (SUPPORT_DP_DRP)
					// Do SWAP
					//u8PD_DoProc = OEM_DR_SWAP_PORT1;
					//PD_SetProcEvent(OEM_DR_SWAP_PORT0+PortN*0x10,0);
					//#endif
					PD_SetProcEvent(OEM_DR_SWAP_PORT0+PortN*0x10,0);
				}
			}
		}
	}
}

/**
 * @brief Retrieves the PD (Power Delivery) version information for the specified port.
 *
 * This function reads all version information related to the PD firmware for the given port
 * and then sets the PD process event to idle.
 *
 * @param PortN The port number for which to retrieve the PD version information.
 */
static void PD_VersionGet(BYTE PortN)
{
	PD_ReadAllVer_FwX(PortN);
	PD_SetProcEvent(OEM_PD_EVENT_IDLE,0);
}

#if (HP_ALT_MODE_SUPPORT)
//Bit positions for different alt modes in TYPE_OF_ALT_MODE_ENTERED register
#define CCG5_HP_ALT_MODE_POS    (1 << 2)
/**
 * @brief Retrieves the Alternate Mode (Alt Mode) status for the specified USB PD port.
 *
 * This function reads the Alt Mode status register for the given port number and determines
 * whether the HP (High Priority) Alt Mode is active. If HP Alt Mode is active, it triggers
 * an event to notify the core EC that the port partner has entered HP Alt Mode. Otherwise,
 * it notifies that the port partner has exited HP Alt Mode. After processing, it sets the
 * PD process event to idle.
 *
 * @param PortN The port number to query for Alt Mode status.
 */
static void PD_GetALTModeStatus(BYTE PortN)
{
	WORD CmdAddr_temp = 0;
	CmdAddr_temp = CY_PD_REG_ALT_MODE_STATUS_P0+(0x1000*PortN);
	/**
		Refer spec [Table 35 - PD_STATUS Register]
	**/
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);

	if (I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,2,PD_I2C_Write_Buffer,1,&PD_I2C_Read_Buffer))
	{
		if (PD_I2C_Read_Buffer[0] & CCG5_HP_ALT_MODE_POS)
		{
			//HP Alt Mode is active on this port
			//Generate an event to core EC to indicate port partner has entered HP Alt Mode
			UsbcHpAltSetModeEnter(PortN);
		}
		else
		{
			//HP Alt Mode is not active
			//Generate an event to core EC to indicate that port partner has exited
			//HP Alt Mode
			UsbcHpAltSetModeExit(PortN);
		}

		PD_SetProcEvent(OEM_PD_EVENT_IDLE,0);
	}
}
#endif

/**
 * @brief Retrieves and processes the current Power Data Object (PDO) for the specified port.
 *
 * This function reads the current PDO values from the hardware for the given port number,
 * extracts the contract current, voltage, and calculates the contract wattage.
 * It uses the PD_GetCurrentPDO_Px function to check if the PDO is available,
 * then parses the I2C read buffer according to the USB Power Delivery specification
 * (refer to Table 37 - CURRENT_PDO Register).
 *
 * - ContractCurrent: Extracted from PD_I2C_Read_Buffer[0] and bits [1:0] of PD_I2C_Read_Buffer[1], multiplied by 10.
 * - ContractVolt: Extracted from bits [3:0] of PD_I2C_Read_Buffer[2] and bits [7:2] of PD_I2C_Read_Buffer[1], multiplied by 50.
 * - ContractWatt: Calculated as (ContractVolt / 10) * (ContractCurrent / 10) / 10, representing 0.5W units.
 *
 * If a valid contract voltage is present, the function attempts to read the sink PDO.
 * If successful, it sets the OEM_PD_EVENT_IDLE event.
 *
 * @param PortN The port number for which to retrieve the current PDO.
 */
static void PD_Get_Current_PDO(BYTE PortN)
{
	if (PD_GetCurrentPDO_Px(PortN))
	{
		/**
			Refer spec [Table 37 - CURRENT_PDO Register]
			Byte[3:0] : Active PDO
		**/
		asPDDataS[PortN].ContractCurrent= ((PD_I2C_Read_Buffer[0]) + ((PD_I2C_Read_Buffer[1]&0x03)<<8));			//*10
		asPDDataS[PortN].ContractVolt= (((PD_I2C_Read_Buffer[2]&0x0F)<<8) + (PD_I2C_Read_Buffer[1]&0xFC))>>2;	//*50
		asPDDataS[PortN].ContractWatt = ((((asPDDataS[PortN].ContractVolt)/10) * ((asPDDataS[PortN].ContractCurrent/10)))/10); //0.5W

		if (asPDDataS[PortN].ContractVolt)
		{
			if (PD_DoControl_Px(PortN, CY_PD_CTRL_READ_SINK_PDO))
			{
				PD_SetProcEvent(OEM_PD_EVENT_IDLE,0);
			}
		}
	}
}


/**
 * @brief Handles a received Power Delivery (PD) message for the specified port and processing state.
 *
 * This function processes incoming PD messages by checking the current processing state and
 * performing the appropriate actions, such as handling VDM messages, swap messages, alternate mode
 * events, PD contract events, and source capability events. It updates relevant data structures and
 * triggers further processing events as needed.
 *
 * @param PortN      The PD port number (0-based index).
 * @param ProcState  The current processing state indicating the type of PD message received.
 * @param MsgLen     The length of the received PD message.
 *
 * @details
 * - If a message is received, the function checks the processing state and:
 *   - Handles VDM messages if the state matches OEM_RECEIVED_VDM_PORTx.
 *   - Handles swap messages (DR_SWAP, PR_SWAP, VCONN_SWAP) and updates swap result.
 *   - Handles alternate mode events and triggers events for mode entry/exit.
 *   - Handles PD contract events and triggers status checks.
 *   - Handles source capability events and sets delay for PDO retrieval.
 * - Updates internal state and triggers further PD processing events as required.
 */
static void PD_ReceivedMsg(BYTE PortN,BYTE ProcState,BYTE MsgLen)
{
	//pdRamDebug(0xD2);
	//pdRamDebug(ProcState);

	//ReceiveMsg
	if (PD_ReceiveMsg_Px(PortN,MsgLen))
	{
		if (ProcState == (OEM_RECEIVED_VDM_PORT0+0x10*PortN))
		{
#if (HP_ALT_MODE_SUPPORT || TYPEC_PD_GET_DP_STATUS)
			PD_Proc_VDMMsgReceive(PortN,MsgLen);
#endif
		}
		else if (ProcState == (OEM_RECEIVED_DR_SWAP_MSG_PORT0+0x10*PortN))
		{
			// Refer sepc [Table 25 - SWAP_STATUS]
			// Bit[3:0] : Type of SWAP
			// 0b0000: DR_SWAP
			// 0b0001: PR_SWAP
			// 0b0010: VCONN_SWAP
			// Bit[7:4] : Response to SWAP command
			// 0b0000: ACCEPT
			// 0b0001: REJECT
			// 0b0010: WAIT
			// 0b0011: NO  RESPONSE
			// 0b0100: HARD_RESET Sent
			asPDDataS[PortN].Pd_SwapResult  = PD_I2C_Read_Buffer[0];
		}
		else if (ProcState == (OEM_GET_ALT_MODE_CMD_PORT0+0x10*PortN))
		{
			// Refer spec Alternate Mode Event

			//BYTE[0]
			//b0: CCG Data Role
			//	0    UFP
			//	1    DFP
			//b7-1: Generic event type codes that are applicable to all alternate modes.
			//0x01    UFP does not support any Alt. Modes
			//0x02    Alt Mode Entered. Refer to bytes 3:1 for details of mode.
			//0x03    Alt Mode Exited. Refer to bytes 3:1 for details of mode.
			//0x04    Mode discovery completed. Allows EC to trigger enter mode
			//0x05    UFP reports SVID not supported by CCG. Refer to bytes 3:1 for details of SVID.
			//0x06    UFP reports SVID supported by CCG. Refer to bytes 3:1 for details of SVID

			//0x07    CCG supports Alt. mode reported by UFP. Refer to bytes 3:1 for details of mode.
			//0x08    UFP failed to respond to VDM.
			//0x09    Cable failed to respond to VDM.
			//0x0A    Cable does not support Alt. Mode
			//0x0B    Mismatch between CCG and port partner capabilities (e.g. DP pin configuration)
			//0x0C    Alt. Mode specific event. More information in bytes 7:4 of event data.
			//        Other values are reserved
			if ((PD_I2C_Read_Buffer[2]== 0xF0) && (PD_I2C_Read_Buffer[3]== 0x03))
			{
				if (((PD_I2C_Read_Buffer[0]&0x7F)>>1) == 0x02)
				{
					//Alt mode enter
					PD_SetProcEvent(OEM_GET_HP_ALT_MODE_STATUSPORT0+0x10*PortN,0);
				}
				else if (((PD_I2C_Read_Buffer[0]&0x7F)>>1) == 0x03)
				{
					//Alt mode exit
					PD_SetProcEvent(OEM_GET_HP_ALT_MODE_STATUSPORT0+0x10*PortN,0);
				}
			}
		}
		else if (ProcState == (OEM_RECEIVED_PD_CONTRACT_PORT0+0x10*PortN))
		{
			//If CCG is UFP, EC triggers a DR_SWAP to configure CCG as DFP
			//u8PD_DoProc = OEM_CHECK_PD_STATUS_PORT0;
			PD_SetProcEvent(OEM_CHECK_PD_STATUS_PORT0+0x10*PortN,0);
		}
		else if (ProcState == (OEM_RECEIVED_DR_SWAP_MSG_PORT0+0x10*PortN))
		{
			if ((asPDDataS[PortN].Pd_SwapResult &0x0F) == 0x00)
			{
				//DR SWAP
				if ((asPDDataS[PortN].Pd_SwapResult &0xF0) == 0x00)
				{
					//DR SWAP OK
					//u8PD_DoProc = OEM_VDM_DISCOVER_SVIDS_PORT1;
					PD_SetProcEvent(OEM_VDM_DISCOVER_SVIDS_PORT0+0x10*PortN,0);
				}
				else if ((asPDDataS[PortN].Pd_SwapResult &0xF0) == 0x20)
				{
					//#if (SUPPORT_DP_DRP)
					//u8PD_DoProc = OEM_DR_SWAP_PORT1;
					//#endif
				}
			}
		}
		else if (ProcState == (OEM_RECEIVED_SOURACE_CAP_PORT0+0x10*PortN))
		{
			//u8PD_DoProc = OEM_GET_CURRENT_PDO_PORT1;
			//PD_SetProcEvent(OEM_GET_CURRENT_PDO_PORT0+0x10*PortN,0);
			asPDDataS[PortN].dly_get_pdo = delay_get_pdo_time;
		}

		//else if(u8PD_DoProc == (OEM_RECEIVED_ACCEPT_MESSAGE_PORT0+0x10*PortN))
		//else if(u8PD_DoProc == (OEM_RECEIVED_SINK_CAP_PORT0+0x10*PortN))
		//u8PD_LastProc = ProcState;
	}
}

/**
 * @brief Processes the response code received from the PD (Power Delivery) controller for a given port.
 *
 * This function interprets the response code for the specified port and takes appropriate actions
 * based on the response. It handles various PD events such as reset completion, device busy, PDO data read,
 * Type-C connection/disconnection, PD contract establishment, DR swap, VDM received, source/sink capabilities,
 * alternate mode events, hardware errors, and over-voltage detection.
 *
 * @param Port_Num The port number to process the response for.
 *                 - 0: Port 0
 *                 - 1: Port 1
 *                 - 0xFF: Special case to process device-level response code
 *
 * The function clears the response code and response length after processing.
 *
 * Response codes handled include (but are not limited to):
 *   - CY_PD_RESP_SUCCESS
 *   - CY_PD_RESP_DEVICE_BUSY
 *   - CY_PD_RESP_RESET_COMPLETE
 *   - CY_PD_RESP_Read_PDO_Data
 *   - CY_PD_RESP_Port_Busy
 *   - CY_PD_RESP_TYPC_C_CONNECTED
 *   - CY_PD_RESP_TYPE_C_DISCONNECTED
 *   - CY_PD_RESP_PD_CONTRACT_ESTABLISHED
 *   - CY_PD_RESP_DR_SWAP
 *   - CY_PD_RESP_ACCEPT_MESSAGE
 *   - CY_PD_RESP_REJECT_MESSAGE
 *   - CY_PD_RESP_VDM_RECEIVED
 *   - CY_PD_RESP_SOURCE_CAPABILITIES_MESSAGE
 *   - CY_PD_RESP_SINK_CAPABILITIES_MESSAGE
 *   - CY_PD_RESP_Alternate_Mode_event
 *   - CY_PD_RESP_Hardware_error
 *   - CY_PD_RESP_OVER_VOLTAGE_DETECTED
 *   - CY_PD_INVALID_RESPONSE_CODE
 *
 * Side effects:
 *   - May trigger events or message processing functions depending on the response code.
 *   - Resets the response code and length for the processed port.
 */
static void PD_Proc_RspCode(BYTE Port_Num)
{
	BYTE *RspCode;
	BYTE *RspLen;

	//for test : disable all HPI EC function.
	//if (PD_RspCode_Dev[0]!=CY_PD_RESP_RESET_COMPLETE)
	//	return;

	if (Port_Num == 0xFF)
	{
		if (PD_RspCode_Dev[0])
		{
			if (PD_RspCode_Dev[0] == CY_PD_RESP_RESET_COMPLETE)	// 0x80
			{
				PD_SetProcEvent(OEM_EVENT_INIT,0);
			}

			PD_RspCode_Dev[0] = 0;
		}

		return;
	}

	if (Port_Num == 0)
	{
		RspCode = &PD_RspCode_P0[0];
		RspLen =  &PD_RspCode_P0[1];
		//pdRamDebug(0xC0);
		//pdRamDebug(PD_RspCode_P0[0]);
		//pdRamDebug(PD_RspCode_P0[1]);
	}
	else
	{
		RspCode = &PD_RspCode_P1[0];
		RspLen =  &PD_RspCode_P1[1];
		//pdRamDebug(0xC1);
		//pdRamDebug(PD_RspCode_P1[0]);
		//pdRamDebug(PD_RspCode_P1[1]);
	}

	switch (*RspCode)
	{
	case CY_PD_RESP_SUCCESS:				// 0x02
		//if(IS_MASK_SETS(PD_User_AltMode_Info[Port_Num],PD_hpAlt_GetVWWaitOK+PD_Type_Of_AltMode+PD_hpAlt_Enter))
	{
		CLEAR_MASK(PD_User_AltMode_Info[Port_Num],PD_hpAlt_GetVWWaitOK);
	}
	break;

	case CY_PD_RESP_DEVICE_BUSY:				// 0x0D
		if ((u8PD_DoProc!=OEM_EVENT_INIT)
				&& (u8PD_LastProc!=OEM_PD_EVENT_IDLE))
		{
			PD_SetProcEvent(u8PD_LastProc,0);
			u8PD_LastProc = OEM_PD_EVENT_IDLE;
		}

		break;

	case CY_PD_RESP_RESET_COMPLETE:				// 0x80
		//_IOControl(PoutCCG_C_CTRL+IOCOPC_SET);
		//		TYPEC_CCG_VBUS_C_CTRL_EC_On();
		// Refer spec 6.1
		//u8PD_DoProc = OEM_EVENT_INIT;
		//u8PD_DoProc_Step = 0x00;
		PD_SetProcEvent(OEM_EVENT_INIT,0);
		break;

	case CY_PD_RESP_Read_PDO_Data:				// 0x10
		//The message will contain the SOURCE PDO(0x20) data if the PD_CONTROL command is READ_SRC_PDO
		//The message will contain the SINK PDO(0x21) data if the PD_CONTROL command is READ_SINK_PDO.
		PD_ReceivedMsg(Port_Num,(OEM_RECEIVED_SINK_PDO_PORT0+0x10*Port_Num),(*RspLen));
		break;

	case CY_PD_RESP_Port_Busy:
		if (IS_MASK_SETS(PD_User_AltMode_Info[Port_Num],PD_hpAlt_GetVWWaitOK+PD_Type_Of_AltMode+PD_hpAlt_Enter))
		{
			SET_MASK(PD_User_AltMode_Info[Port_Num],PD_hpAlt_GetVW);
			CLEAR_MASK(PD_User_AltMode_Info[Port_Num],PD_hpAlt_GetVWWaitOK);
		}

		break;

	case CY_PD_RESP_TYPC_C_CONNECTED:			// 0x84
		//u8PD_DoProc = OEM_CHECK_TYPEC_STATUS_PORT0;
		//u8PD_DoProc_Step = 0x00;
		PD_SetProcEvent(OEM_CHECK_TYPEC_STATUS_PORT0+0x10*Port_Num,*RspLen);
		break;

	case CY_PD_RESP_TYPE_C_DISCONNECTED:		// 0x85
		//u8PD_DoProc = OEM_CHECK_TYPEC_STATUS_PORT0;
		//u8PD_DoProc_Step = 0x00;
		PD_SetProcEvent(OEM_CHECK_TYPEC_STATUS_PORT0+0x10*Port_Num,*RspLen);
		break;

	case CY_PD_RESP_PD_CONTRACT_ESTABLISHED:	// 0x86
		//u8PD_DoProc = OEM_RECEIVED_PD_CONTRACT_PORT0;
		//u8PD_DoProc_Step = 0x00;
		//PD_SetProcEvent(OEM_RECEIVED_PD_CONTRACT_PORT0+0x10*Port_Num,*RspLen);
		PD_ReceivedMsg(Port_Num,(OEM_RECEIVED_PD_CONTRACT_PORT0+0x10*Port_Num),(*RspLen));
		break;

	case CY_PD_RESP_DR_SWAP:					// 0x87
		//u8PD_DoProc = OEM_RECEIVED_DR_SWAP_MSG_PORT0;
		//u8PD_DoProc_Step = 0x00;
		//PD_SetProcEvent(OEM_RECEIVED_DR_SWAP_MSG_PORT0+0x10*Port_Num,*RspLen);
		PD_ReceivedMsg(Port_Num,(OEM_RECEIVED_DR_SWAP_MSG_PORT0+0x10*Port_Num),(*RspLen));
		break;

	case CY_PD_RESP_ACCEPT_MESSAGE:				// 0x8C
		//u8PD_DoProc = OEM_RECEIVED_ACCEPT_MESSAGE_PORT0;
		//u8PD_DoProc_Step = 0x00;
		//PD_SetProcEvent(OEM_RECEIVED_ACCEPT_MESSAGE_PORT0+0x10*Port_Num,*RspLen);
		PD_ReceivedMsg(Port_Num,(OEM_RECEIVED_ACCEPT_MESSAGE_PORT0+0x10*Port_Num),(*RspLen));
		break;

	case CY_PD_RESP_REJECT_MESSAGE:	            // 0x8D
		u8PD_DoProc_Step = 0x00;
		break;

	case CY_PD_RESP_VDM_RECEIVED:				// 0x90
		//u8PD_DoProc = OEM_RECEIVED_VDM_PORT0;
		//u8PD_DoProc_Step = 0x00;
		//PD_SetProcEvent(OEM_RECEIVED_VDM_PORT0+0x10*Port_Num,*RspLen);
		PD_ReceivedMsg(Port_Num,(OEM_RECEIVED_VDM_PORT0+0x10*Port_Num),(*RspLen));
		break;

	case CY_PD_RESP_SOURCE_CAPABILITIES_MESSAGE:// 0x91
		//u8PD_DoProc = OEM_RECEIVED_SOURACE_CAP_PORT0;
		//u8PD_DoProc_Step = 0x00;
		//PD_SetProcEvent(OEM_RECEIVED_SOURACE_CAP_PORT0+0x10*Port_Num,*RspLen);
		PD_ReceivedMsg(Port_Num,(OEM_RECEIVED_SOURACE_CAP_PORT0+0x10*Port_Num),(*RspLen));
		break;

	case CY_PD_RESP_SINK_CAPABILITIES_MESSAGE:	// 0x92
		//u8PD_DoProc = OEM_RECEIVED_SINK_CAP_PORT0;
		//u8PD_DoProc_Step = 0x00;
		//PD_SetProcEvent(OEM_RECEIVED_SINK_CAP_PORT0+0x10*Port_Num,*RspLen);
		PD_ReceivedMsg(Port_Num,(OEM_RECEIVED_SINK_CAP_PORT0+0x10*Port_Num),(*RspLen));
		break;

	case CY_PD_RESP_Alternate_Mode_event:	// 0xB0 (Alternate Mode Related Events :0xB0)
		/* Refer Table 27: Alternate Mode Event Definition */
		//u8PD_DoProc = OEM_GET_ALT_MODE_CMD_PORT0;
		//u8PD_DoProc_Step = 0x00;
		//PD_SetProcEvent(OEM_GET_ALT_MODE_CMD_PORT0+0x10*Port_Num,*RspLen);
		PD_ReceivedMsg(Port_Num,(OEM_GET_ALT_MODE_CMD_PORT0+0x10*Port_Num),(*RspLen));
		break;

	case CY_PD_RESP_Hardware_error:         // 0xB8: Hardware Error
		PD_ReceivedMsg(Port_Num,(CY_PD_REG_BOOTDATA_MEMEORY_ADDR_P0+0x10*Port_Num),(*RspLen));
		break;

	case CY_PD_RESP_OVER_VOLTAGE_DETECTED: //   Over Voltage Detected
		//u8PD_DoProc = OEM_GET_PORT_INTR_STATUS_PORT0;
		//u8PD_DoProc_Step = 0x00;
		//PD_SetProcEvent(OEM_GET_PORT_INTR_STATUS_PORT0+0x10*Port_Num,*RspLen);
		break;

	case CY_PD_INVALID_RESPONSE_CODE:
		break;

	default:
		//Set_PD_Ctrl_Function(PD_func_idle);
		break;
	}

	// uPD_RspCode[0] = 0 , PD_RspCode_P1[0] = 0
	*RspCode = 0x00;
	*RspLen = 0x00;
}

/**
 * @brief Sets or queues a PD (Power Delivery) process event.
 *
 * This function manages the current PD process event and its associated message length.
 * If the event is OEM_PD_EVENT_IDLE, it resets the process state and message length.
 * If the same event is already being processed, it does nothing.
 * If the process is idle, it starts processing the new event.
 * Otherwise, it queues the event and its length in the PdPendingEvt array for later processing.
 *
 * @param evt The PD event to process or queue.
 * @param len The length of the message associated with the event.
 */
static void PD_SetProcEvent(XBYTE evt,XBYTE len)
{
	BYTE i;

	if (evt == OEM_PD_EVENT_IDLE)
	{
		u8PD_DoProc = evt;
		u8PD_ProcMsg_Length = 0x00;
		u8PD_DoProc_Step = 0x00;
		return;
	}

	if (u8PD_DoProc == evt)	// init reset
	{
		return;
	}

	if (u8PD_DoProc == OEM_PD_EVENT_IDLE)
	{
		u8PD_DoProc = evt;
		u8PD_ProcMsg_Length = len;
		u8PD_DoProc_Step = 0x00;
	}
	else
	{
		for (i = 0 ; i < PD_EVENT_LENGTH ; i++)
		{
			if (PdPendingEvt[i][0] == OEM_PD_EVENT_IDLE)
			{
				PdPendingEvt[i][0] = evt;
				PdPendingEvt[i][1] = len;

				if (asPDDataS[0].bdbg1 < i)
				{
					//Pd_Debug1 = i;
					//Pd_Debug3++; HJcheck_RTK
					asPDDataS[0].bdbg1 = i;
				}

				return;
			}
		}
	}
}

/**
 * @brief Processes the next pending PD (Power Delivery) event.
 *
 * Iterates through the PdPendingEvt array to find the first event that is not idle.
 * If such an event is found, it sets the global variables u8PD_DoProc and
 * u8PD_ProcMsg_Length to the event's type and length, respectively. The processed
 * event is then marked as idle, and the processing step variable u8PD_DoProc_Step
 * is reset to 0. The function returns immediately after processing the first
 * pending event.
 *
 * Globals Modified:
 *   - u8PD_DoProc: Set to the event type of the processed event.
 *   - u8PD_ProcMsg_Length: Set to the message length of the processed event.
 *   - PdPendingEvt[i][0]: Set to OEM_PD_EVENT_IDLE after processing.
 *   - u8PD_DoProc_Step: Reset to 0.
 *
 * Note: If no pending event is found, the function does nothing.
 */
static void PD_GetProcEvent(void)
{
	BYTE i;

	for (i = 0 ; i < PD_EVENT_LENGTH ; i++)
	{
		if (PdPendingEvt[i][0] != OEM_PD_EVENT_IDLE)
		{
			u8PD_DoProc = PdPendingEvt[i][0];
			u8PD_ProcMsg_Length = PdPendingEvt[i][1];
			PdPendingEvt[i][0] = OEM_PD_EVENT_IDLE;
			u8PD_DoProc_Step = 0x00;
			return;
		}
	}
}

/**
 * @brief Initializes the PD (Power Delivery) parameters and event queue.
 *
 * This function resets the PD processing state by initializing related variables:
 * - Sets the PD processing event to OEM_EVENT_INIT.
 * - Resets the PD message length and processing step to 0.
 * - Iterates through the PD event queue (PdPendingEvt) and sets each entry to idle state (OEM_PD_EVENT_IDLE)
 *   with a default value of 0.
 *
 * This function should be called during system or PD stack initialization to ensure
 * all PD-related parameters and event buffers are in a known state.
 */
static void OemPd_ParamInit(void)
{
	BYTE i;
	u8PD_DoProc = OEM_EVENT_INIT;
	u8PD_ProcMsg_Length = 0x00;
	u8PD_DoProc_Step = 0x00;

	for (i = 0 ; i < PD_EVENT_LENGTH ; i++)
	{
		PdPendingEvt[i][0] = OEM_PD_EVENT_IDLE;
		PdPendingEvt[i][1] = 0x00;
	}
}


#if (0)	//(UCSI_SUPPORT)

/**
 * @brief Waits for a specific UCSI (USB Type-C Connector System Software Interface) register status.
 *
 * This function checks the UCSI status register by calling UPDATE_UCSI_STATUS().
 * If the update is successful, it verifies whether the UCSI start bit (B0_UCSI_START)
 * and either the command-in-process (B1_CMD_IN_PROCESS) or event-pending (B2_EVENT_PENDING)
 * bits are set in the status register. If these conditions are met, it triggers a debug
 * event (0xA3) and returns 1. Otherwise, it returns 0. If the status update fails,
 * it triggers a different debug event (0xA4) and returns 1.
 *
 * @return BYTE Returns 1 if the required status bits are set or if the status update fails; otherwise, returns 0.
 */
BYTE OemPd_Wait_0038_REG(void)
{
	if (UPDATE_UCSI_STATUS())
	{
		if (IS_MASK_SET(u8UCSI_Status_Reg,B0_UCSI_START)
				&& IS_MASK_SET(u8UCSI_Status_Reg,B1_CMD_IN_PROCESS|B2_EVENT_PENDING))
		{
			UCSI_TUNNEL_DEBUG(0xA3);
			return 1;
		}
		else
		{
			return 0;
		}
	}
	else
	{
		UCSI_TUNNEL_DEBUG(0xA4);
		return 1;
	}
}
#endif

/**
 * @brief Handles PD (Power Delivery) interrupt events for the OEM platform.
 *
 * This function manages the interrupt handling process for the PD controller via I2C communication.
 * It checks for various interrupt sources, reads interrupt status and response codes, processes them,
 * and clears the corresponding interrupt flags. The function also handles special cases such as
 * flash progress, UCSI (USB Type-C Connector System Software Interface) support, and device-specific
 * interrupts. If no PD interrupt is active, it triggers a runtime watchdog function.
 *
 * Interrupt handling flow:
 *  - Returns immediately if flash operations are in progress.
 *  - Checks if a PD I2C interrupt is active.
 *  - Reads the interrupt event register and processes the interrupt if present.
 *  - Handles response codes for different interrupt sources (Port 0, Port 1, Device, UCSI).
 *  - Clears the interrupt flags after processing.
 *  - Supports conditional compilation for UCSI-related features.
 *  - If no interrupt is detected, calls the runtime watchdog.
 *
 * @note Uses several global variables and macros for interrupt status, I2C communication, and
 *       conditional features (e.g., UCSI_SUPPORT).
 * @note The function is designed to be called in an interrupt context or polling loop.
 */
static void OemPd_Intertupt_handle(void)
{
	//if (IS_MASK_SET(PD_select_flag1,PD_Flash|PD_NeedService|PD_UCSI_handle))	return;	// Flash progress
	BYTE ret=0;
	BYTE int_id;

	if (IS_MASK_SET(PD_select_flag1,PD_Flash|PD_Flash_done))	{ return; }	// Flash progress

	//OemPd_Test();
#if 0 // (UCSI_SUPPORT)

	if (IS_MASK_SET(u8UCSI_Int_Status,UCSI_Read_Interrupt)) { return; }

	if (u8UCSI_Tunnel_Proc >= TUNNEL_LPM_SERVICE) { return; }

#endif
	//if (u8PD_DoProc != OEM_PD_EVENT_IDLE)
	//{
	//	return;
	//}

	if (IS_PD_I2C_INT_Active()) // INT active
	{
		if (u8PD_Int_Process == F_PD_Int_Idle)
		{
			/* Read interrupt EVENT ,save to PD_INTR_REG*/
			PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_INTR_REG_ADDR);
			PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_INTR_REG_ADDR);

			if (I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,2,PD_I2C_Write_Buffer,1,&u8PD_Intr_Reg))
			{
				// To avoid u8PD_Intr_Reg is zero.
				if (u8PD_Intr_Reg)
				{
					u8PD_Int_Process = F_PD_Int_GetResp;
				}
				else
				{
					//Pd_Debug3++; HJcheck_RTK
					asPDDataS[0].bdbg2++;
				}
			}
		}

		//20220503	else if (u8PD_Int_Process == F_PD_Int_GetResp)
		if (u8PD_Int_Process == F_PD_Int_GetResp)
		{
			ret = 0;
#if (UCSI_SUPPORT)
			//if (OemPd_Wait_0038_REG())
			//{
			//	SET_MASK(u8UCSI_OPM_Read_Done,HPI_Need_CHK_UCSI);
			//	u8PD_Int_Process = F_PD_Int_WaitClr;
			//	return;
			//}
			//CLEAR_MASK(u8UCSI_OPM_Read_Done,HPI_Need_CHK_UCSI);
#endif

			//if (IS_MASK_SET(u8PD_Intr_Reg,UCSI_INTR))
			//{
			//	ret = 1;
			//	int_id = 0xFE;
			//}
			//else
			if (IS_MASK_SET(u8PD_Intr_Reg,PORT0_INTR))
			{
				PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_RESPONSE_ADDR_P0);
				PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_RESPONSE_ADDR_P0);
				int_id = 0; // Port 0
				ret = I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,2,PD_I2C_Write_Buffer,4,PD_RspCode_P0);
			}
			else if (IS_MASK_SET(u8PD_Intr_Reg,PORT1_INTR))
			{
				PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_RESPONSE_ADDR_P1);
				PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_RESPONSE_ADDR_P1);
				int_id = 1; // Port 1
				ret = I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,2,PD_I2C_Write_Buffer,4,PD_RspCode_P1);
			}
			else if (IS_MASK_SET(u8PD_Intr_Reg,DEV_INTR))
			{
				PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_RESPONSE_REGISTER);
				PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_RESPONSE_REGISTER);
				int_id = 0xff; // Dev
				ret = I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,2,PD_I2C_Write_Buffer,2,PD_RspCode_Dev);
			}
			else if (IS_MASK_SET(u8PD_Intr_Reg,UCSI_INTR))
			{
				ret = 1;
				int_id = 0xFE;
			}

			if (ret)
			{
				if (int_id!=0xfe)
				{
					PD_Proc_RspCode(int_id);
				}

				u8PD_Int_Process = F_PD_Int_WaitClr;
			}
		}

		// else if ((u8PD_Int_Process == F_PD_Int_WaitClr)&&(u8PD_DoProc == OEM_PD_EVENT_IDLE))
		if ((u8PD_Int_Process == F_PD_Int_WaitClr))
		{
			/** Release CYPRE_INT **/
			PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_INTR_REG_ADDR);
			PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_INTR_REG_ADDR);
			PD_I2C_Write_Buffer[2] = 0x00;
			int_id = 0xfe;
			/* UCSI Interrupt  */
#if (0) //  (UCSI_SUPPORT)

			if (IS_MASK_SET(u8PD_Intr_Reg,UCSI_INTR))
			{
				if (SystemIsS0)
				{
					SET_MASK(u8UCSI_Int_Status,UCSI_Read_Interrupt);
					UCSI_TUNNEL_DEBUG(0xA1);

					if (IS_MASK_CLEAR(u8PD_Intr_Reg,PORT0_INTR+PORT1_INTR+DEV_INTR))
					{
						ret = 1;
					}//return;
				}
				else
				{
					CLEAR_MASK(u8PD_Intr_Reg,UCSI_INTR);
					CLEAR_MASK(u8UCSI_Int_Status,UCSI_Read_Interrupt);
					PD_I2C_Write_Buffer[2] = CY_PD_INTR_REG_CLEAR_UCSI;
				}

				int_id = UCSI_INTR;
			}

			//else
			//else if (IS_MASK_SET(u8UCSI_OPM_Read_Done,HPI_Need_CHK_UCSI))
			//{
			//	return;
			//}else
#endif
#if (UCSI_SUPPORT)

			if (IS_MASK_SET(u8PD_Intr_Reg,UCSI_INTR))
			{
				if (SystemIsS0)
				{
					UCSI_TUNNEL_DEBUG(0xA1);
					SET_MASK(u8UCSI_Int_Status,UCSI_Read_Interrupt);
				}
			}

#endif

			//if (ret)
			//{
			//}
			//else
			/* PD_PORT0 */
			if (IS_MASK_SET(u8PD_Intr_Reg,PORT0_INTR))
			{
				CLEAR_MASK(u8PD_Intr_Reg,PORT0_INTR);
				PD_I2C_Write_Buffer[2] = CY_PD_INTR_REG_CLEAR_PORT0;
				int_id = PORT0_INTR;	// Port 0
			}
			/* PD_PORT1 */
			else if (IS_MASK_SET(u8PD_Intr_Reg,PORT1_INTR))
			{
				CLEAR_MASK(u8PD_Intr_Reg,PORT1_INTR);
				PD_I2C_Write_Buffer[2] = CY_PD_INTR_REG_CLEAR_PORT1;
				int_id = PORT1_INTR; // Port 1
			}
			/*  Device */
			else if (IS_MASK_SET(u8PD_Intr_Reg,DEV_INTR))
			{
				CLEAR_MASK(u8PD_Intr_Reg,DEV_INTR);
				PD_I2C_Write_Buffer[2] = CY_PD_INTR_REG_CLEAR_RQT;
				int_id = DEV_INTR; // Dev
			}
			else if (IS_MASK_SET(u8PD_Intr_Reg,UCSI_INTR))
			{
				if (SystemIsS0)
				{
					ret = 1;
					int_id = 0xfe;
				}
				else
				{
					CLEAR_MASK(u8PD_Intr_Reg,UCSI_INTR);
					CLEAR_MASK(u8UCSI_Int_Status,UCSI_Read_Interrupt);
					PD_I2C_Write_Buffer[2] = CY_PD_INTR_REG_CLEAR_UCSI;
					int_id = UCSI_INTR;
				}
			}

			if (int_id!=0xFE)
			{
				ret = I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,3,PD_I2C_Write_Buffer,0,0);
			}

			if (ret)
			{
				//if(int_id!=0xfe)
				//	PD_Proc_RspCode(int_id);
				u8PD_Int_Process = F_PD_Int_DeocdeResp;
			}
			else
			{
				SET_MASK(u8PD_Intr_Reg,int_id);
			}
		}

		if (u8PD_Int_Process == F_PD_Int_DeocdeResp)
		{
			u8PD_Int_Process = F_PD_Int_Idle;
		}
	}
	else
	{
		OemPd_Runtime_WatchDog();
	}
}

/**
 * @brief Checks for power-related error recovery conditions for PD (Power Delivery).
 *
 * This function evaluates several battery and adapter status flags to determine if
 * error recovery is needed due to power issues. It checks for the following conditions:
 * - Battery is not present (`bat_in` is clear in `u8BAT1_STATUS`)
 * - Battery is destroyed (`bat_destroy` is set in `u8BAT1_STATUS`)
 * - Battery is not valid (`bat1_valid` is clear in `u8BAT1_MISC3`)
 * - Any battery cell voltage (`wBatCell1V`, `wBatCell2V`, `wBatCell3V`) is less than or equal to 3100 mV
 * - Adapter port is not enabled (`Adp_PortEnable` is clear in `u8Barrel_Status3`)
 *
 * If any of the above conditions are met and the adapter port is not enabled,
 * the function returns 1 to indicate an error recovery condition.
 * Otherwise, it returns 0.
 *
 * @return BYTE 1 if error recovery is needed, 0 otherwise.
 */
static BYTE OemPd_ErrRecovry_PWRcheck(void)
{
	if ((IS_MASK_CLEAR(u8BAT1_STATUS,bat_in)
			//|| (IS_MASK_SET(u8POWER_FLAG1, adapter_in))//AC only PD cann't charg for USB device
			|| IS_MASK_SET(u8BAT1_STATUS,bat_destroy)
			|| IS_MASK_CLEAR(u8BAT1_MISC3,bat1_valid)
			|| wBatCell1V <= 3100
			|| wBatCell2V <= 3100
			|| wBatCell3V <= 3100)  // 3cell Refer to NLH project to use cell voltage (project use 3 cells and 4 cells)
			//|| (MBAT_RMCHi==0x00&&MBAT_RMCLo<20))    //avoid battery discharging to empty
			&& IS_MASK_CLEAR(u8Barrel_Status3,Adp_PortEnable))
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

/**
 * @brief Main control center for OEM Power Delivery (PD) event processing.
 *
 * This function acts as the central state machine for handling PD-related events and requests.
 * It manages the initialization, event dispatch, and state transitions for PD operations,
 * including enabling/disabling Type-C ports, handling power state changes, and processing
 * various PD protocol commands for one or more ports.
 *
 * The function performs the following key operations:
 * - Checks for ongoing flash operations and returns early if in progress.
 * - Handles PD parameter initialization after flash completion.
 * - Logs changes in PD process state for debugging.
 * - Handles I2C interrupt activity and returns early if necessary.
 * - Processes requests to enable/disable Type-C ports or update power state, ensuring
 *   proper sequencing and avoiding unnecessary toggling that could affect system power.
 * - Dispatches PD events and commands based on the current PD process state, including:
 *   - Enabling/disabling all ports or individual ports.
 *   - Performing data role swaps (DR_SWAP).
 *   - Discovering SVIDs and identities via VDM.
 *   - Checking Type-C/PD status.
 *   - Retrieving PD version and current PDO.
 *   - Handling alternate mode and power state information.
 * - Supports multiple ports and alternate mode features via conditional compilation.
 * - Updates the last processed PD event for tracking.
 *
 * @note This function relies on several global variables and macros for state management,
 *       event signaling, and hardware abstraction. It is designed to be called periodically
 *       or from a main event loop.
 */
static void OemPd_Main_Center(void)
{
	static BYTE log_PdDoProc = 0x55;
	static BYTE log_PdDoProcStep = 0x55;

	if (IS_MASK_SET(PD_select_flag1,PD_Flash))
	{
		return;	// Flash progress
	}

	if (IS_MASK_SET(PD_select_flag1,PD_Flash_done))
	{
		OemPd_ParamInit();
		CLEAR_MASK(PD_select_flag1,PD_Flash_done);
		return;
	}

	//#if (UCSI_SUPPORT)
	//	if (IS_MASK_SET(u8UCSI_Int_Status,UCSI_Read_Interrupt)) { return; }
	//	if (u8UCSI_Tunnel_Proc >= TUNNEL_LPM_SERVICE) { return; }
	//#endif

	if (log_PdDoProc != u8PD_DoProc)
	{
		log_PdDoProc = u8PD_DoProc;
		//pdRamDebug(0xD0);
		//pdRamDebug(log_PdDoProc);
	}

	if (log_PdDoProcStep != u8PD_DoProc_Step)
	{
		log_PdDoProcStep = u8PD_DoProc_Step;
		//pdRamDebug(0xD1);
		//pdRamDebug(log_PdDoProcStep);
	}

	if (IS_PD_I2C_INT_Active())
	{
		if (u8PD_DoProc==OEM_EVENT_INIT)
		{
		}
		//else if (IS_MASK_SET(u8UCSI_Int_Status,UCSI_Read_Interrupt))
		//{
		//}
		else //if (u8PD_DoProc!=OEM_EVENT_INIT)
		{
			return;
		}
	}

#if 1

	if ((u8PD_DoProc == OEM_PD_EVENT_IDLE)
			&& !u8PD_StableCount)	// wait PD stable
	{
		if (OemPd_ErrRecovry_PWRcheck()
				|| u8System_Pwr_State == SYSTEM_S5_S0  // Let 003B finish setting, then do below control
				|| u8System_Pwr_State == SYSTEM_S0_S5)
		{
			// Do nothing
			// To avoid set up type-c port disable for AlreadyDisableReq1, AlreadyDisableReq2, AlreadyEnableReq1 and AlreadyEnableReq2.
			// It'll cause system power drop (type-c AC only)
		}
		else if (IS_MASK_SET(u8TypeC_Port_Enable, AlreadyDisableReq1))
		{
			PD_SetProcEvent(OEM_Disable_PORT0,0);
			//u8PD_DoProc = OEM_Disable_PORT0;
			//CLEAR_MASK(u8TypeC_Port_Enable, AlreadyDisableReq1);
		}
		else if (IS_MASK_SET(u8TypeC_Port_Enable, AlreadyEnableReq1))
		{
			PD_SetProcEvent(OEM_Enable_PORT0,0);
			//u8PD_DoProc = OEM_Enable_PORT0;
			//CLEAR_MASK(u8TypeC_Port_Enable, AlreadyEnableReq1);
		}
		else if (IS_MASK_SET(u8IFX_Pwr_Request, IFX_Is_OS_Req1))
		{
			CLEAR_MASK(u8IFX_Pwr_Request, IFX_Is_OS_Req1);
			SET_MASK(u8Ifx_Pwr_State,IFX_Is_OS_mode);
			PD_SetProcEvent(OEM_InfoPowerState_OS_PORT0,0);

			if (!u8PD_StableCount
					&& IS_MASK_SET(u8IFX_Pwr_Request, IFX_Is_OS_Req2))
			{
				u8PD_StableCount = 5;
			}
		}

#if (PD_PortAll>1)
		else if (IS_MASK_SET(u8IFX_Pwr_Request, IFX_Is_OS_Req2))
		{
			CLEAR_MASK(u8IFX_Pwr_Request, IFX_Is_OS_Req2);
			SET_MASK(u8Ifx_Pwr_State,IFX_Is_OS_mode);
			PD_SetProcEvent(OEM_InfoPowerState_OS_PORT1,0);
		}

#endif
#if (PD_PortAll>1)
		else if (IS_MASK_SET(u8TypeC_Port_Enable, AlreadyDisableReq2))
		{
			PD_SetProcEvent(OEM_Disable_PORT1,0);
			//u8PD_DoProc = OEM_Disable_PORT1;
			//CLEAR_MASK(u8TypeC_Port_Enable, AlreadyDisableReq1);
		}
		else if (IS_MASK_SET(u8TypeC_Port_Enable, AlreadyEnableReq2))
		{
			PD_SetProcEvent(OEM_Enable_PORT1,0);
			//u8PD_DoProc = OEM_Enable_PORT1;
			//CLEAR_MASK(u8TypeC_Port_Enable, AlreadyEnableReq1);
		}

#endif
	}

#endif

	if (u8PD_DoProc == OEM_PD_EVENT_IDLE)
	{
		PD_GetProcEvent();
	}

	switch (u8PD_DoProc)
	{
	case OEM_Enable_PORTAll:			        // 0x0E
		PD_EnDisPort_Px(PD_PortAll,1);
		DelayXms(100);
		PD_SetProcEvent(OEM_PD_EVENT_IDLE,0);
		u8PD_LastProc = OEM_Enable_PORTAll;
		break;

	case OEM_Disable_PORTAll:					// 0x0F
		//PD_EnDisPort_Px(PD_PortAll,0);                // don't turn off pd cause
		DelayXms(100);
		PD_SetProcEvent(OEM_PD_EVENT_IDLE,0);
		u8PD_LastProc = OEM_Disable_PORTAll;
		break;

	case OEM_EVENT_INIT:
		PD_SetEvtMask();
		u8PD_LastProc = OEM_EVENT_INIT;
		break;

	//case OEM_CHECK_TYPEC_STATUS_PORT0:
	//	PD_ChkPdPortStatus(0);
	//	u8PD_LastProc = OEM_CHECK_TYPEC_STATUS_PORT0;
	//	break;
	case OEM_DR_SWAP_PORT0:
		PD_DoDR_SWAP(0);
		u8PD_LastProc = OEM_DR_SWAP_PORT0;
		break;

	case OEM_VDM_DISCOVER_SVIDS_PORT0:
		PD_VDM_DISCOVER_SVID(0);
		u8PD_LastProc = OEM_VDM_DISCOVER_SVIDS_PORT0;
		break;

	case OEM_VDM_DISCOVER_IDENT_PORT0:
		PD_VDM_DISCOVER_IDENT(0);
		u8PD_LastProc = OEM_VDM_DISCOVER_IDENT_PORT0;
		break;

	case OEM_CHECK_TYPEC_STATUS_PORT0:
	case OEM_CHECK_PD_STATUS_PORT0:
		PD_ChkPdPortStatus(0);
		u8PD_LastProc = OEM_CHECK_PD_STATUS_PORT0;
		break;

	case OEM_PD_VERSION_PORT0:
		PD_VersionGet(0);
		u8PD_LastProc = OEM_PD_VERSION_PORT0;
		break;
#if (HP_ALT_MODE_SUPPORT)

	case OEM_GET_HP_ALT_MODE_STATUSPORT0:
		PD_GetALTModeStatus(0);
		u8PD_LastProc = OEM_GET_HP_ALT_MODE_STATUSPORT0;
		break;
#endif

	case OEM_GET_CURRENT_PDO_PORT0:
		//if (PD_PDOCnt==10)  // Avoid mistakenly identifying other brands.
		//{
		PD_Get_Current_PDO(0);
		u8PD_LastProc = OEM_GET_CURRENT_PDO_PORT0;
		//	PD_PDOCnt = 0;
		//}
		break;

	case OEM_GET_ALT_MODE_CMD_PORT0:
		//PD_GetHpAltModeEntryExit(0);
		u8PD_LastProc = u8PD_DoProc;
		break;

	//	case OEM_RECEIVED_VDM_PORT0:
	//	case OEM_RECEIVED_ACCEPT_MESSAGE_PORT0:
	//	case OEM_RECEIVED_PD_CONTRACT_PORT0:
	//	case OEM_RECEIVED_SOURACE_CAP_PORT0:
	//	case OEM_RECEIVED_SINK_CAP_PORT0:
	//	case OEM_RECEIVED_DR_SWAP_MSG_PORT0:
	//		PD_ReceivedMsg(0,u8PD_DoProc,u8PD_ProcMsg_Length);
	//		u8PD_LastProc = u8PD_DoProc;
	//		break;
	case OEM_Enable_PORT0:						//0x34
		//PD_EnDisPort_Px(0,1);
		PD_EnForceUFP_Px(0,0);
		u8PD_LastProc = OEM_Enable_PORT0;
		break;

	case OEM_Disable_PORT0:					   //0x35
		//PD_EnDisPort_Px(0,0);
		PD_EnForceUFP_Px(0,1);
		u8PD_LastProc = OEM_Disable_PORT0;
		break;

	case OEM_InfoPowerState_OS_PORT0:
		PD_InfoPowerState_OS(0);
		u8PD_LastProc = OEM_InfoPowerState_OS_PORT0;
		break;
#if (PD_PortAll>1)							//#if (PD_PortAll >= 2)

	//case OEM_CHECK_TYPEC_STATUS_PORT1:
	//	PD_ChkPdPortStatus(1);
	//	u8PD_LastProc = OEM_CHECK_TYPEC_STATUS_PORT1;
	//	break;
	case OEM_DR_SWAP_PORT1:
		PD_DoDR_SWAP(1);
		u8PD_LastProc = OEM_DR_SWAP_PORT1;
		break;

	case OEM_VDM_DISCOVER_SVIDS_PORT1:
		PD_VDM_DISCOVER_SVID(1);
		u8PD_LastProc = OEM_VDM_DISCOVER_SVIDS_PORT1;
		break;

	case OEM_VDM_DISCOVER_IDENT_PORT1:
		PD_VDM_DISCOVER_IDENT(1);
		u8PD_LastProc = OEM_VDM_DISCOVER_IDENT_PORT1;
		break;

	case OEM_CHECK_TYPEC_STATUS_PORT1:
	case OEM_CHECK_PD_STATUS_PORT1:
		PD_ChkPdPortStatus(1);
		u8PD_LastProc = OEM_CHECK_PD_STATUS_PORT1;
		break;

	case OEM_PD_VERSION_PORT1:
		PD_VersionGet(1);
		u8PD_LastProc = OEM_PD_VERSION_PORT1;
		break;

	case OEM_GET_CURRENT_PDO_PORT1:
		PD_Get_Current_PDO(1);
		u8PD_LastProc = OEM_GET_CURRENT_PDO_PORT1;
		break;

	case OEM_GET_ALT_MODE_CMD_PORT1:
		//PD_GetHpAltModeEntryExit(1);
		u8PD_LastProc = u8PD_DoProc;
		break;
#if (HP_ALT_MODE_SUPPORT)

	case OEM_GET_HP_ALT_MODE_STATUSPORT1:
		PD_GetALTModeStatus(1);
		u8PD_LastProc = OEM_GET_HP_ALT_MODE_STATUSPORT1;
		break;
#endif

	//	case OEM_RECEIVED_VDM_PORT1:
	//	case OEM_RECEIVED_ACCEPT_MESSAGE_PORT1:
	//	case OEM_RECEIVED_PD_CONTRACT_PORT1:
	//	case OEM_RECEIVED_SOURACE_CAP_PORT1:
	//	case OEM_RECEIVED_SINK_CAP_PORT1:
	//	case OEM_RECEIVED_DR_SWAP_MSG_PORT1:
	//		PD_ReceivedMsg(1,u8PD_DoProc,u8PD_ProcMsg_Length);
	//		u8PD_LastProc = u8PD_DoProc;
	//		break;

	case OEM_Enable_PORT1:						// 0x44
		//PD_EnDisPort_Px(1,1);
		PD_EnForceUFP_Px(1,0);
		u8PD_LastProc = OEM_Enable_PORT1;
		break;

	case OEM_Disable_PORT1: 					// 0x45
		//PD_EnDisPort_Px(1,0);
		PD_EnForceUFP_Px(1,1);
		u8PD_LastProc = OEM_Disable_PORT1;
		break;

	case OEM_InfoPowerState_OS_PORT1:
		PD_InfoPowerState_OS(1);
		u8PD_LastProc = OEM_InfoPowerState_OS_PORT1;
		break;
#endif

	default:
		u8PD_LastProc = OEM_PD_EVENT_IDLE;
		break;
	}
}


/**
 * @brief Monitors and manages the PD (Power Delivery) runtime watchdog timer.
 *
 * This function checks if the PD reset counter (`PDRSTCnt`) is active. If so, it decrements the counter
 * and, upon reaching zero, reinitializes PD parameters by calling `OemPd_ParamInit()`.
 * The watchdog ensures that the PD controller is alive and can recover from certain error conditions,
 * such as EC reset or AC mode initialization failure.
 *
 * Optionally, there is a section (currently disabled) for handling a workaround timer (`PDWorkaroundTimer`),
 * which, when enabled, would trigger a PD status check event upon timer expiration.
 */
static void OemPd_Runtime_WatchDog(void)
{
	//Check Ic still alive.
	// AC in , No interrupt
	//occur when EC Reset or AC mode init fail.
	if (PDRSTCnt)
	{
		PDRSTCnt--;

		//if (!PdManualMode && IS_ADAPTER_IN())
		//{
		//	PD_SetProcEvent(OEM_CHECK_PD_STATUS_PORT0,0);
		//}
		if (!PDRSTCnt)
		{
			OemPd_ParamInit();
		}
	}

#if 0

	if (PDWorkaroundTimer)
	{
		PDWorkaroundTimer --;

		if (!PDWorkaroundTimer)
		{
			PD_SetProcEvent(OEM_CHECK_PD_STATUS_PORT0,0);
		}
	}

#endif
}

#if (HP_ALT_MODE_SUPPORT)
/**
 * @brief Processes a received Vendor Defined Message (VDM) on the specified port.
 *
 * This function parses the received VDM message from the PD_I2C_Read_Buffer and handles
 * various VDM commands such as Discover Identity, Discover SVIDs, Enter Mode, Attention,
 * Get VWire, Discover Modes, and Set Config. It updates internal state and triggers events
 * based on the command, command type, and SVID.
 *
 * @param port    The port number on which the VDM message was received.
 * @param MsgLen  The length of the received message.
 *
 * Message Format (PD_I2C_Read_Buffer):
 *   - Bytes 0-1: Message header
 *   - Byte 2: SOP type
 *   - Byte 3: Reserved
 *   - Bytes 4-7: VDM header (includes command and command type)
 *   - Bytes 8-11: VDO 0
 *   - Bytes 12-15: VDO 1
 *   - ...
 *
 * VDM Command Codes (Byte 4, bits 0-4):
 *   - 1: Discover Identity
 *   - 2: Discover SVIDs
 *   - 3: Discover Modes
 *   - 4: Enter Mode
 *   - 5: Exit Mode
 *   - 6: Attention
 *   - 16: Set_config
 *   - 17: Get_config
 *   - 18: Set_vwire
 *   - 19: Get_vwire
 *   - 20: Set_data
 *   - 21: Get_data
 *
 * VDM Command Types (Byte 4, bits 6-7):
 *   - 0b00: Initiator
 *   - 0b01: Responder ACK
 *   - 0b10: Responder NAK
 *   - 0b11: Responder BUSY
 *
 * Actions:
 *   - Updates SVID and triggers events for HP alternate mode if applicable.
 *   - Handles DisplayPort (DP) SVID for HPD (Hot Plug Detect) status.
 *   - Sets or clears flags in PD_User_AltMode_Info and asPDDataS structures.
 *   - Calls helper functions for further processing (e.g., PD_HPAlt_ChkVWMsg, UsbcHpAltSetModeEnter).
 *
 * @note This function is dependent on compile-time flags such as HP_ALT_MODE_SUPPORT and TYPEC_PD_GET_DP_STATUS.
 */
static void PD_Proc_VDMMsgReceive(BYTE port,BYTE MsgLen)
{
	WORD SVID;
	BYTE VDMCmd;
	BYTE VDMCmdType;
	//1) Bytes 1-0:Message header.
	//2) Byte 2: SOP type  SOP (0), SOP (1), SOP (2).
	//3) Byte 3: Reserved

	//4) Byte 4-7: VDM header
	//5) Byte 4 B0:B4 = command
	//	0 = Reserved, Shall Not be used
	//	1 = Discover Identity
	//	2 = Discover SVIDs
	//	3 = Discover Modes
	//	4 = Enter Mode
	//	5 = Exit Mode
	//	6 = Attention
	//	7-15 = Reserved, shall not be used
	//	16 = Set_config
	//	17 = Get_config
	//	18 = Set_vwire
	//	19 = Get_vwire
	//	20 = Set_data
	//	21 = Get_data
	// Byte 4 B6:B7 = Command Type
	//	00b = Initiator
	//	01b = Responder ACK
	//	10b = Responder NAK
	//	11b = Responder BUSY

	//6) Byte 8-11: VDO 0
	//7) Byte12-15: VDO 1
	//8) ...
	if ((PD_I2C_Read_Buffer[0]&0x1F) != 0x0F)
	{
		// From VDM
		return;
	}

	VDMCmd = (PD_I2C_Read_Buffer[4]&0x1F);
	VDMCmdType = (PD_I2C_Read_Buffer[4]&0xC0)>>6;
	//HP_ALT_MSG_CMDCODE_DBG = VDMCmd;
	//HP_ALT_MSG_CMDTYPE_DBG = VDMCmdType;

	//Discover Identity,Discover SVIDs
	if ((VDMCmd == CY_PD_VDM_CMD_DISCOVER_IDENT)||(VDMCmd == CY_PD_VDM_CMD_DISCOVER_SVID))
	{
		if ((VDMCmdType==CY_PD_VDM_CMDTYPE_ACK)&& (MsgLen>8))	// Response ack
		{
			SVID = PD_I2C_Read_Buffer[9]<<8;
			SVID+= PD_I2C_Read_Buffer[8];
			asPDDataS[port].SVID = SVID;

			if (SVID == HP_SVID)
			{
				PD_SetProcEvent(OEM_GET_HP_ALT_MODE_STATUSPORT0+0x10*port,0);
			}
		}
	}
	else if (VDMCmd == CY_PD_VDM_CMD_ENTER_MODE)
	{
		if ((VDMCmdType==CY_PD_VDM_CMDTYPE_ACK)&& (MsgLen>6))	// Response ack
		{
			SVID = PD_I2C_Read_Buffer[7]<<8;
			SVID+= PD_I2C_Read_Buffer[6];

			if (SVID == HP_SVID)
			{
				PD_SetProcEvent(OEM_GET_HP_ALT_MODE_STATUSPORT0+0x10*port,0);
			}
		}
	}
	else
	{
		//Attention
		SVID = (PD_I2C_Read_Buffer[7]<<8);
		SVID += PD_I2C_Read_Buffer[6];
		//HP_ALT_MSG_SVID_DBG = SVID;
#if (HP_ALT_MODE_SUPPORT)

		if (SVID == HP_SVID)
		{
			if (VDMCmd == CY_PD_VDM_CMD_ATTENTION)
			{
				if (((PD_I2C_Read_Buffer[5]&0x81) == 0x81))
				{
					// Send Get VWire
					//PD_HPAlt_GetVWire(port);
					SET_MASK(PD_User_AltMode_Info[port],PD_hpAlt_GetVW);
					CLEAR_MASK(PD_User_AltMode_Info[port],PD_hpAlt_GetVWWaitOK);
				}
			}
			else if (VDMCmd == CY_PD_VDM_CMD_GETVWIRE)
			{
				if ((VDMCmdType==CY_PD_VDM_CMDTYPE_BUSY))
				{
					// Send Get VWire
					//PD_HPAlt_GetVWire(port);
					SET_MASK(PD_User_AltMode_Info[port],PD_hpAlt_GetVW);
					CLEAR_MASK(PD_User_AltMode_Info[port],PD_hpAlt_GetVWWaitOK);
				}
				else if ((VDMCmdType==CY_PD_VDM_CMDTYPE_ACK))
				{
					// Chk VDM VWire Msg
					PD_HPAlt_ChkVWMsg(port);
				}
			}
			else if (VDMCmd == CY_PD_VDM_CMD_DISCOVER_MODES)
			{
				if ((VDMCmdType==CY_PD_VDM_CMDTYPE_ACK))
				{
					UsbcHpAltSetModeEnter(port);
					SET_MASK(PD_User_AltMode_Info[port],PD_hpAlt_DiscoverOk);
				}
			}
			else if (VDMCmd == CY_PD_VDM_CMD_SETCONFIG)
			{
				if ((VDMCmdType==CY_PD_VDM_CMDTYPE_ACK))
				{
					SET_MASK(PD_User_AltMode_Info[port],PD_hpAlt_SetConfigOk);
				}
			}
		}

#endif //(HP_ALT_MODE_SUPPORT)
#if TYPEC_PD_GET_DP_STATUS	//@CH_C0xx

		if (SVID == DP_SVID)
		{
			if (VDMCmd == CY_PD_VDM_CMD_ATTENTION)
			{
				//CH_Debug3++;
				//CH_Debug4 = PD_I2C_Read_Buffer[8];
				// Heck HPD high
				if (((PD_I2C_Read_Buffer[8]&0x80) == 0x80))
				{
					SET_MASK(asPDDataS[port].PD_DP_Status,Port_DP_HPD);
				}
				else
				{
					CLEAR_MASK(asPDDataS[port].PD_DP_Status,Port_DP_HPD);
				}
			}
		}

#endif  // TYPEC_PD_GET_DP_STATUS	//@CH_C0xx
	}
}

/**
 * @brief Enters the USB-C High Priority Alternate Mode for the specified port.
 *
 * This function checks if the Alternate Mode is already set for the given port.
 * If not, it handles the mode entry and sets the corresponding flag to indicate
 * that the Alternate Mode is now active.
 *
 * Set a flag to indicate that device connected to a port has entered HP Alt Mode.
 * This function initiates sending of any required HP Alt Mode VDMs.
 *
 * @param port The USB-C port index to enter Alternate Mode on.
 */
static void UsbcHpAltSetModeEnter(UINT8 port)
{
	if (IS_MASK_SET(PD_User_AltMode_Info[port],PD_Type_Of_AltMode))
	{
		return;
	}

	HpAltHandleModeEntry(port);
	SET_MASK(PD_User_AltMode_Info[port],PD_Type_Of_AltMode);
}

/**
 * @brief Exits the USB-C HP Alternate Mode for the specified port.
 *
 * This function checks if the HP Alternate Mode is currently active for the given port.
 * If not active, it returns immediately. Otherwise, it clears the corresponding mode
 * flags and calls the handler to perform the mode exit operations.
 *
 * Clear HP Alt Mode entry state for a port. This function is invoked when a device connected
 * to a port is disconnected or has exited HP Alt Mode.
 *
 * @param port The USB-C port index to exit HP Alternate Mode on.
 */
static void UsbcHpAltSetModeExit(UINT8 port)
{
	if (IS_MASK_CLEAR(PD_User_AltMode_Info[port],PD_Type_Of_AltMode))
	{
		return;
	}

	CLEAR_MASK(PD_User_AltMode_Info[port],PD_Type_Of_AltMode+PD_hpAlt_Enter);
	HpAltHandleModeExit(port);
}

/**
 * @brief Handles the entry process for HP Alternate Mode on the specified port.
 *
 * This function initializes the alternate mode state for the given port by:
 * - Resetting the user alternate mode information.
 * - Setting a command delay for alternate mode operations.
 * - Resetting the power state for HP alternate mode.
 * - Setting the flag indicating entry into HP alternate mode.
 *
 * Take necessary actions after discovering that a port has entered HP Alt mode. Initialize all
 * relevant variables and re-send Discover Modes VDM. The response to this VDM would indicate the
 * version of HP Alt Mode supported by connected device.
 *
 * @param port The port index for which to handle HP Alternate Mode entry.
 */
static void HpAltHandleModeEntry(UINT8 port)
{
	PD_User_AltMode_Info[port] = 0;
	PD_ALTCmdDelay[port] = 150;
	HP_ALT_PWRState[port] = 0;
	SET_MASK(PD_User_AltMode_Info[port],PD_hpAlt_Enter);
}

/**
 * @brief Handles the exit process for Alternate Mode on the specified port.
 *
 * This function resets the Alternate Mode related state and delay variables
 * for the given port, effectively cleaning up any state associated with
 * Alternate Mode operation.
 *
 * Invoked when a port is no longer in HP Alt Mode. This functions is called whenever a port is
 * disconnected or when HP Alt Mode exit is detected. The function cleans up the VDM queue and
 * other intenal data
 *
 * @param port The port index for which to handle Alternate Mode exit.
 */
static void HpAltHandleModeExit(UINT8 port)
{
	PD_User_AltMode_Info[port] = 0;
	PD_ALTCmdDelay[port] = 0;
	HP_ALT_PWRState[port] = 0;
}

/**
 * @brief Sends a Discover Modes VDM (Vendor Defined Message) command over I2C for HP Alternate Mode.
 *
 * This function prepares and sends a Discover Modes VDM command to the specified port using the I2C interface.
 * It constructs the command buffer, writes it to the appropriate address, and triggers the VDM control if the
 * write is successful. If the VDM control is also successful, it clears the DiscoverOk flag and sets a delay
 * for the next Alternate Mode command.
 *
 * @param port The port number to which the Discover Modes VDM command should be sent.
 */
static void HpAltSendDiscoverModeVdm(UINT8 port)
{
	BYTE ret = 0;
	WORD CmdAddr_temp = 0;
	std_memset(PD_I2C_Write_Buffer,0,32);
	PD_I2C_Write_Buffer[2] = CY_PD_VDM_CMD_DISCOVER_MODES;
	PD_I2C_Write_Buffer[3] = 0x80;
	PD_I2C_Write_Buffer[4] = (HP_SVID&0xff);
	PD_I2C_Write_Buffer[5] = (HP_SVID>>8);
	CmdAddr_temp = CY_PD_REG_FWDATA_MEMEORY_ADDR_P0+(0x1000*port);
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
	//PDRWsmbus(CYPRESS_IFX_I2C_ADDR,PD_I2C_Write_Buffer,PD_I2C_Read_Buffer,2,bytecnt);
	ret = I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,HP_ALT_CCG_BUFFERLEN,PD_I2C_Write_Buffer,0,&PD_I2C_Read_Buffer);

	if (ret)
	{
		ret = PD_VDMCtrl_Px(port,CY_PD_VDM_CTRL_MODE_SOP,0x04);
	}

	if (ret)
	{
		CLEAR_MASK(PD_User_AltMode_Info[port],PD_hpAlt_DiscoverOk);
		PD_ALTCmdDelay[port] = 10;
	}
}

/**
 * @brief Sets the configuration for HP Alternate Mode on the specified port.
 *
 * This function prepares and sends a configuration command over I2C to set up
 * HP Alternate Mode for the given port. It constructs the command buffer with
 * the appropriate SVID and address values depending on the port, writes the
 * command to the device, and if successful, triggers a VDM control command.
 * If the operation is successful, it clears the SetConfigOk flag and sets a
 * delay for the next alternate mode command.
 *
 * @param port The port number (0 or 1) to configure HP Alternate Mode for.
 */
static void HPAltSetConfig(UINT8 port)
{
	BYTE ret = 0;
	WORD CmdAddr_temp = 0;
	std_memset(PD_I2C_Write_Buffer,0,32);
	PD_I2C_Write_Buffer[2] = CY_PD_VDM_CMD_SETCONFIG;
	PD_I2C_Write_Buffer[3] = 0x81;
	PD_I2C_Write_Buffer[4] = (HP_SVID&0xff);
	PD_I2C_Write_Buffer[5] = (HP_SVID>>8);

	if (port == 0)
	{
		PD_I2C_Write_Buffer[6] = (HPALT_AM1_ADDR & 0xFF);		// Addr
		PD_I2C_Write_Buffer[7] = ((HPALT_AM1_ADDR & 0xFF00) >> 8);
		PD_I2C_Write_Buffer[8] = (0x00 + ((HPALT_AM1_ADDR & 0x030000) >> 16));
	}
	else
	{
		PD_I2C_Write_Buffer[6] = (HPALT_AM2_ADDR & 0xFF);		// Addr
		PD_I2C_Write_Buffer[7] = ((HPALT_AM2_ADDR & 0xFF00) >> 8);
		PD_I2C_Write_Buffer[8] = (0x00 + ((HPALT_AM2_ADDR & 0x030000) >> 16));
	}

	PD_I2C_Write_Buffer[9] = 0x00;
	CmdAddr_temp = CY_PD_REG_FWDATA_MEMEORY_ADDR_P0+(0x1000*port);
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
	//PDRWsmbus(CYPRESS_IFX_I2C_ADDR,PD_I2C_Write_Buffer,PD_I2C_Read_Buffer,2,bytecnt);
	ret = I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,HP_ALT_CCG_BUFFERLEN,PD_I2C_Write_Buffer,0,&PD_I2C_Read_Buffer);

	if (ret)
	{
		ret = PD_VDMCtrl_Px(port,CY_PD_VDM_CTRL_MODE_SOP,(4+4));
	}

	if (ret)
	{
		CLEAR_MASK(PD_User_AltMode_Info[port],PD_hpAlt_SetConfigOk);
		PD_ALTCmdDelay[port] = 10;	// 100ms
	}
}


/**
 * @brief Retrieves the VWire status from the HP Alternate device via I2C for the specified port.
 *
 * This function prepares and sends an I2C command to the HP Alternate device (AM1 or AM2 depending on the port)
 * to request the VWire status. It constructs the command buffer, sets the appropriate device address,
 * and issues the command using the I2CCompatibleWrite2Read function. If the I2C transaction is successful,
 * it triggers a VDM control operation for the specified port.
 *
 * @param port The port index (0 for AM1, non-zero for AM2).
 * @return BYTE Returns the result of the I2C transaction or the VDM control operation.
 */
static BYTE PD_HPAlt_GetVWire(UINT8 port)
{
	// SYNC STATUS
	BYTE ret = 0;
	BYTE i = 0;
	BYTE vdoCnt = 0;
	WORD CmdAddr_temp = 0;
	WORD DevAddr = 0;
	std_memset(PD_I2C_Write_Buffer,0,32);
	DevAddr = HPALT_AM1_ADDR;

	if (port)
	{
		DevAddr = HPALT_AM2_ADDR;
	}

	PD_I2C_Write_Buffer[2] = CY_PD_VDM_CMD_GETVWIRE;
	PD_I2C_Write_Buffer[3] = 0x81;
	PD_I2C_Write_Buffer[4] = (HP_SVID&0xff);
	PD_I2C_Write_Buffer[5] = (HP_SVID>>8);
	PD_I2C_Write_Buffer[6] = (DevAddr & 0xFF);		// Addr
	PD_I2C_Write_Buffer[7] = ((DevAddr & 0xFF00) >> 8);
	PD_I2C_Write_Buffer[8] = ((DevAddr & 0x030000) >> 16);
	PD_I2C_Write_Buffer[8] |= ((vdoCnt&0x07)<<4);	//	BIT 20 ~ BIT 22
	PD_I2C_Write_Buffer[9] = 0x00; 				// Reserved
	CmdAddr_temp = CY_PD_REG_FWDATA_MEMEORY_ADDR_P0+(0x1000*port);
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
	//PDRWsmbus(CYPRESS_IFX_I2C_ADDR,PD_I2C_Write_Buffer,PD_I2C_Read_Buffer,2,bytecnt);
	ret = I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,HP_ALT_CCG_BUFFERLEN,PD_I2C_Write_Buffer,0,&PD_I2C_Read_Buffer);

	if (ret)
	{
		ret = PD_VDMCtrl_Px(port,CY_PD_VDM_CTRL_MODE_SOP,(8+4*vdoCnt));
	}

	return ret;
}

/**
 * @brief Sets a VWire (Virtual Wire) value for HP Alternate Mode via I2C communication.
 *
 * This function prepares and sends a command to set a VWire value using the specified parameters.
 * It constructs the I2C write buffer with the appropriate command and data, then performs an I2C
 * write-read operation to the target device. If the operation is successful, it triggers a VDM
 * control command for the specified port.
 *
 * @param port   The port number to which the command is sent.
 * @param OPCode The operation code specifying the VWire operation.
 * @param INDEX  The index value for the VWire command.
 * @param DATA0  The first data byte to be sent.
 * @param DATA1  The second data byte to be sent.
 *
 * @return Returns 0 on failure, or a non-zero value on success.
 */
static BYTE PD_HPAlt_SetVWire(UINT8 port, UINT8 OPCode,UINT8 INDEX, UINT8 DATA0, UINT8 DATA1)
{
	// SYNC STATUS
	BYTE ret = 0;
	BYTE i = 0;
	BYTE vdoCnt = 1;
	WORD CmdAddr_temp = 0;
	std_memset(PD_I2C_Write_Buffer,0,32);
	PD_I2C_Write_Buffer[2] = CY_PD_VDM_CMD_SETVWIRE; //0x12
	PD_I2C_Write_Buffer[3] = 0x81;
	PD_I2C_Write_Buffer[4] = (HP_SVID&0xff);
	PD_I2C_Write_Buffer[5] = (HP_SVID>>8);
	PD_I2C_Write_Buffer[6] = (HPALT_BC_ADDR & 0xFF);		// Addr
	PD_I2C_Write_Buffer[7] = ((HPALT_BC_ADDR & 0xFF00) >> 8);
	PD_I2C_Write_Buffer[8] = (0x00 + ((HPALT_BC_ADDR & 0x030000) >> 16));
	PD_I2C_Write_Buffer[8] |= ((vdoCnt&0x07)<<4);	//	BIT 20 ~ BIT 22
	PD_I2C_Write_Buffer[9] = 0x00; 				// Reserved
	PD_I2C_Write_Buffer[10] = OPCode;
	PD_I2C_Write_Buffer[11] = INDEX;
	PD_I2C_Write_Buffer[12] = DATA0;
	PD_I2C_Write_Buffer[13] = DATA1;
	CmdAddr_temp = CY_PD_REG_FWDATA_MEMEORY_ADDR_P0+(0x1000*port);
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
	//PDRWsmbus(CYPRESS_IFX_I2C_ADDR,PD_I2C_Write_Buffer,PD_I2C_Read_Buffer,2,bytecnt);
	ret = I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,HP_ALT_CCG_BUFFERLEN,PD_I2C_Write_Buffer,0,&PD_I2C_Read_Buffer);

	if (ret)
	{
		ret = PD_VDMCtrl_Px(port,CY_PD_VDM_CTRL_MODE_SOP,(8+4*vdoCnt));
	}

	return ret;
}

/**
 * @brief Synchronizes the LED status for HP Alternate mode based on the system power state.
 *
 * This function updates the LED status for the specified port according to the current system power state.
 * It checks if the system is in S0, S3, or S5 states and updates the LED step and power state accordingly.
 * The LED can be set to ON, OFF, or BLINK depending on the system state and internal step logic.
 *
 * @param port The port index for which the LED status should be synchronized.
 *
 * @note The function uses global variables HP_ALT_PWRState, HP_ALT_LEDSTEP, and u8System_Pwr_State.
 *       It also relies on macros or functions such as SystemNotS0, SystemNotS3, SystemNotS5, SystemIsS0, SystemIsS3,
 *       and PD_HPAlt_SetVWire to determine system state and control the LED.
 */
static void PD_HPAlt_SyncLedStatus(BYTE port)
{
	BYTE ret;
	BYTE update = 0;

	if (SystemNotS0 && SystemNotS3 && SystemNotS5)
	{
		return ;
	}

	// SYNC STATUS
	if (HP_ALT_PWRState[port]!=u8System_Pwr_State)
	{
		update = 1;

		if (!HP_ALT_LEDSTEP[port])
		{
			HP_ALT_LEDSTEP[port] = 1;
		}
	}

	if (!update)
	{
		return ;
	}

	if (HP_ALT_LEDSTEP[port])
	{
		if (HP_ALT_LEDSTEP[port] == 1)
		{
			//PD_ALTCmdDelay[port] = 2;
			//all off
			PD_HPAlt_SetVWire(port,HP_ALT_VW_OP_DEASSERT,HP_ALT_VW_INDEX_10H,(HP_ALT_VW_PWR_LED_ON|HP_ALT_VW_PWR_LED_PATTERN_ON|HP_ALT_VW_PWR_LED_PATTERN_SELECT),0x00);

			if (SystemIsS0)
			{
				HP_ALT_LEDSTEP[port] = 3;
			}
			else if (SystemIsS3)
			{
				HP_ALT_LEDSTEP[port] = 2;
			}
			else
			{
				HP_ALT_LEDSTEP[port] = 4;
			}
		}
		else if (HP_ALT_LEDSTEP[port] == 2)
		{
			// blink
			PD_HPAlt_SetVWire(port,HP_ALT_VW_OP_ASSERT,HP_ALT_VW_INDEX_10H,(HP_ALT_VW_PWR_LED_ON|HP_ALT_VW_PWR_LED_PATTERN_ON|HP_ALT_VW_PWR_LED_PATTERN_SELECT),0x00);
			HP_ALT_PWRState[port] = u8System_Pwr_State;
			HP_ALT_LEDSTEP[port] = 0;
		}
		else if (HP_ALT_LEDSTEP[port] == 3)
		{
			//ON
			PD_HPAlt_SetVWire(port,HP_ALT_VW_OP_ASSERT,HP_ALT_VW_INDEX_10H,(HP_ALT_VW_PWR_LED_ON),0x00);
			HP_ALT_PWRState[port] = u8System_Pwr_State;
			HP_ALT_LEDSTEP[port] = 0;
		}
		else if (HP_ALT_LEDSTEP[port] == 4)
		{
			//OFF
			//all off
			//PD_HPAlt_SetVWire(port,HP_ALT_VW_OP_DEASSERT,HP_ALT_VW_INDEX_10H,(HP_ALT_VW_PWR_LED_ON|HP_ALT_VW_PWR_LED_PATTERN_ON|HP_ALT_VW_PWR_LED_PATTERN_SELECT),0x00);
			HP_ALT_PWRState[port] = u8System_Pwr_State;
			HP_ALT_LEDSTEP[port] = 0;
		}
	}

#if 0
	//all off
	ret = PD_HPAlt_SetVWire(port,HP_ALT_VW_OP_DEASSERT,HP_ALT_VW_INDEX_10H,(HP_ALT_VW_PWR_LED_ON|HP_ALT_VW_PWR_LED_PATTERN_ON|HP_ALT_VW_PWR_LED_PATTERN_SELECT),0x00);

	if (!ret)
	{
		return;
	}

	if (SystemIsS5)
	{
	}
	else if (SystemIsS3)
	{
		//if breath
		ret = PD_HPAlt_SetVWire(port,HP_ALT_VW_OP_ASSERT,HP_ALT_VW_INDEX_10H,(HP_ALT_VW_PWR_LED_ON|HP_ALT_VW_PWR_LED_PATTERN_ON|HP_ALT_VW_PWR_LED_PATTERN_SELECT),0x00);
		//if blink
		//PD_HPAlt_SetVWire(port,HP_ALT_VW_OP_ASSERT,HP_ALT_VW_INDEX_10H,(HP_ALT_VW_PWR_LED_ON|HP_ALT_VW_PWR_LED_PATTERN_ON),0x00);
	}
	else if (SystemIsS0)
	{
		ret = PD_HPAlt_SetVWire(port,HP_ALT_VW_OP_ASSERT,HP_ALT_VW_INDEX_10H,(HP_ALT_VW_PWR_LED_ON),0x00);
	}

	if (ret)
	{
		HP_ALT_PWRState[port] = u8System_Pwr_State;
	}

#endif
}

/**
 * @brief Enables the power button event via HP Alternate mode for the specified port.
 *
 * This function sends a one-shot VWire command to enable the power button event
 * (HP_ALT_VW_PWR_BTN_EVENT) on the given port using the HP Alternate mode.
 * If the command is successful, it sets the PD_hpAlt_SendSetPBtn flag in the
 * PD_User_AltMode_Info structure for the specified port.
 *
 * @param port The port number to enable the power button event on.
 */
static void PD_HPAlt_SetPwrBtnEnable(UINT8 port)
{
	BYTE ret;
	ret = PD_HPAlt_SetVWire(port, HP_ALT_VW_OP_ONESHOT,HP_ALT_VW_INDEX_12H,HP_ALT_VW_PWR_BTN_EVENT,0x00);

	if (ret)
	{
		SET_MASK(PD_User_AltMode_Info[port],PD_hpAlt_SendSetPBtn);
	}
}

/**
 * @brief Checks and handles Virtual Wire (VW) messages related to the HP Alternate Mode power button event.
 *
 * This function inspects the PD_I2C_Read_Buffer for a specific virtual wire message indicating a power button event
 * for the given port. It verifies the device address for the port, checks if the message corresponds to the power button
 * virtual wire index, and then sets or clears the power button trigger flag in PD_User_AltMode_Info based on the operation code.
 *
 * @param port The port index (0 or 1) to check for the VW message.
 *
 * Message Format (PD_rdVWire_MSG):
 *   [08]: Device Address (low byte)
 *   [09]: Device Address (high byte)
 *   [10]: Device Address (bits 16-17)
 *   [11]: VDO count (bits 20-22)
 *   [12]: Operation (0x01: released, 0x02: pressed)
 *   [13]: Virtual wire index (should be HP_ALT_VW_INDEX_12H for power button)
 *   [14]: Data low byte (bit 0: Power Button event)
 *   [15]: Data high byte
 *
 * Behavior:
 *   - If the device address does not match the expected address for the port, the function returns.
 *   - If the message is for the power button virtual wire index and the power button event bit is set,
 *     the function updates the PD_User_AltMode_Info[port] flag accordingly.
 */
static void PD_HPAlt_ChkVWMsg(BYTE port)
{
	/**
	PD_rdVWire_MSG[08]: DevAddr & 0xFF);		// Addr
	PD_rdVWire_MSG[09]: (DevAddr & 0xFF00) >> 8);
	PD_rdVWire_MSG[10]: (DevAddr & 0x030000) >> 16);
	PD_rdVWire_MSG[11]: ((vdoCnt&0x07)<<4);	//	BIT 20 ~ BIT 22
	PD_rdVWire_MSG[12]: b[3:0]: Operation
	PD_rdVWire_MSG[13]: Virual wire index
	PD_rdVWire_MSG[14]: Low byte of Data
	PD_rdVWire_MSG[15]: High byte of Data
	**/
	/**
	b[0]: Power Button
	**/
	if ((port==0)&&(PD_I2C_Read_Buffer[8]!=HPALT_AM1_ADDR))	{ return; }

	if ((port==1)&&(PD_I2C_Read_Buffer[8]!=HPALT_AM2_ADDR))	{ return; }

	if ((PD_I2C_Read_Buffer[13]==HP_ALT_VW_INDEX_12H) && IS_MASK_SET(PD_I2C_Read_Buffer[14], HP_ALT_VW_PWR_BTN_EVENT))
	{
		switch (PD_I2C_Read_Buffer[12])
		{
		case 0x01: //Power button is released
			CLEAR_MASK(PD_User_AltMode_Info[port],PD_hpAlt_PBtnTrig);
			break;

		case 0x02: // Power button pressed
			SET_MASK(PD_User_AltMode_Info[port],PD_hpAlt_PBtnTrig);
			break;
		}
	}
}


/**
 * @brief Handles the periodic (100ms) Alternate Mode (Alt Mode) state machine for a specified PD port.
 *
 * This function manages the sequence of operations required for USB Power Delivery (PD) Alternate Mode negotiation
 * and maintenance. It checks for interrupt conflicts, command delays, and the current state of Alt Mode negotiation,
 * and triggers the appropriate actions such as sending Discover Mode VDMs, setting configuration, retrieving VDM VWire,
 * and synchronizing LED status. The function is designed to be called periodically (every 100ms).
 *
 * @param port The PD port index to handle Alt Mode operations for.
 *
 * @note
 * - The function is guarded against running during PD I2C interrupts or when PD interrupt processing is active.
 * - It respects command delays to avoid command collisions.
 * - It checks and updates various Alt Mode state flags to ensure correct sequencing.
 * - Some operations are only performed if the system is in S0, S3, or S5 power states.
 * - UCSI support is conditionally compiled and may affect early returns.
 */
void IfxPDHPALTModeHandlerT100ms(BYTE port)
{
#if (UCSI_SUPPORT)
	//@CH_C0xx 			if (IS_MASK_SET(u8UCSI_Int_Status,UCSI_Read_Interrupt)) { return; }
	//@CH_C0xx 			if (u8UCSI_Tunnel_Proc >= TUNNEL_LPM_SERVICE) { return; }
#endif

	// To avoid conflict with PD INT and handle IRQ process
	if (IS_PD_I2C_INT_Active()||(u8PD_Int_Process != F_PD_Int_Idle))
	{
		return;
	}

	if (PD_ALTCmdDelay[port])
	{
		return;
	}

	// RESET SEND DISCOVER MODE
	if (IS_MASK_CLEAR(PD_User_AltMode_Info[port],PD_hpAlt_Enter))
	{
		return;
	}

	if (IS_MASK_CLEAR(PD_User_AltMode_Info[port],PD_hpAlt_DiscoverOk))
	{
		if (!PD_ALTCmdDelay[port])
		{
			HpAltSendDiscoverModeVdm(port);
		}

		return;
	}

	if (IS_MASK_CLEAR(PD_User_AltMode_Info[port],PD_hpAlt_SetConfigOk))
	{
		if (!PD_ALTCmdDelay[port])
		{
			HPAltSetConfig(port);
		}

		return;
	}

	if (IS_MASK_SET(PD_User_AltMode_Info[port],PD_hpAlt_GetVW)&&(!IS_PD_I2C_INT_Active()))
	{
		PD_HPAlt_GetVWire(port);
		CLEAR_MASK(PD_User_AltMode_Info[port],PD_hpAlt_GetVW);
		SET_MASK(PD_User_AltMode_Info[port],PD_hpAlt_GetVWWaitOK);
		return;
	}//@352775-6

	if (SystemIsS0 || SystemIsS3 || SystemIsS5)
	{
		PD_HPAlt_SyncLedStatus(port);
	}

	if (PD_ALTCmdDelay[port])
	{
		return;
	}

	if (IS_MASK_CLEAR(PD_User_AltMode_Info[port],PD_hpAlt_SendSetPBtn))
	{
		PD_HPAlt_SetPwrBtnEnable(port);
	}
}
#endif

/**
 * @brief Sets or clears the high resolution mode for PD (Power Delivery) Alternate Mode with a 500ms interval.
 *
 * This function checks the system and PD high resolution status flags to determine whether to enable or disable
 * the high resolution mode for all PD ports. If enabling, it writes 0x01 to the PD register (0x104F/0x204F) for each port.
 * If disabling, it writes 0x00 to the same register. The function uses I2C communication to read and write the register values.
 * After a successful write, it clears the status flag indicating the need to set the PD register.
 *
 * Preconditions:
 * - The global variables and macros such as u8SYS_MISC1, u8PDHighResolutionStatus, PD_PortAll, PD_I2C_Read_Buffer,
 *   PD_I2C_Write_Buffer, IFX_SMBusCH, IFX_ADDR, CY_PD_REG_EC_DP_MUX_CONTROL_P0, HighResolutionMode, NeedSetPD_0x51Reg,
 *   IS_MASK_SET, CLEAR_MASK, PD_Get_DeviceInfo, DelayXms, PD_CmdAddr_LSB, PD_CmdAddr_MSB, and I2CCompatibleWrite2Read
 *   must be defined and properly initialized elsewhere in the codebase.
 *
 * 1: Enable HI_RES(High Resolution):
 *    Enable USB Type-C port DP Hi Res (DP 4-lane + USB2.0), CC log DisplayPort configure to Pin Assignment D (0x806)
 *
 * 0: Disable HI_RES(High Resolution):
 *    Disable USB Type-C port DP Hi Res(DP 2-lane + USB3.0), CC log DisplayPort configure to Pin Assignment C (0x406)
 *
 * Notes:
 * - The function iterates over all PD ports and performs the necessary I2C operations.
 * - A delay of 20ms is introduced after reading the device info before writing.
 * - The function is intended to be called periodically or when a change in high resolution mode is required.
 * [CCG6127SF: Reg 0x104F byte 0]
 */
void IfxSetPDAltModeHighResolutionModeT500ms(void)
{
	BYTE Port_Num = 0;
	//	WORD CmdAddr_temp = 0;
	//	CmdAddr_temp = CY_PD_REG_EC_DP_MUX_CONTROL_P0 + (0x1000 * Port_Num);

	if (IS_MASK_SET(u8SYS_MISC1, HighResolutionMode))					// F10 setting.
	{
		if (IS_MASK_SET(u8PDHighResolutionStatus, NeedSetPD_0x51Reg))	// Need to set PD register 0x104F/0x204F to 0x01 to enable high resolution
		{
			for (Port_Num = 0; Port_Num < PD_PortAll; Port_Num++)
			{
				if (PD_Get_DeviceInfo(CY_PD_REG_EC_DP_MUX_CONTROL_P0, 1, PD_I2C_Read_Buffer))
				{
					DelayXms(20);

					if ((PD_I2C_Read_Buffer[0] != 0x01) || IS_MASK_SET(u8PDHighResolutionStatus, NeedSetPD_0x51Reg))
					{
						PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_EC_DP_MUX_CONTROL_P0);
						PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_EC_DP_MUX_CONTROL_P0);
						PD_I2C_Write_Buffer[2] = 0x01;

						if (I2CCompatibleWrite2Read(IFX_SMBusCH, IFX_ADDR, 3, PD_I2C_Write_Buffer,0,0))
						{
							//RamDebug(0x45);
							CLEAR_MASK(u8PDHighResolutionStatus, NeedSetPD_0x51Reg);
						}
					}
				}
			}
		}
	}
	else
	{
		if (IS_MASK_SET(u8PDHighResolutionStatus, NeedSetPD_0x51Reg))		// Need to set PD register 0x104F/0x204F to 0x00 if disable high resolution
		{
			for (Port_Num = 0; Port_Num < PD_PortAll; Port_Num++)
			{
				if (PD_Get_DeviceInfo(CY_PD_REG_EC_DP_MUX_CONTROL_P0, 1, PD_I2C_Read_Buffer))
				{
					DelayXms(20);

					if ((PD_I2C_Read_Buffer[0] != 0x00) || IS_MASK_SET(u8PDHighResolutionStatus, NeedSetPD_0x51Reg))
					{
						PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_EC_DP_MUX_CONTROL_P0);
						PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_EC_DP_MUX_CONTROL_P0);
						PD_I2C_Write_Buffer[2] = 0x00;

						if (I2CCompatibleWrite2Read(IFX_SMBusCH, IFX_ADDR, 3, PD_I2C_Write_Buffer,0,0))
						{
							//RamDebug(0x46);
							CLEAR_MASK(u8PDHighResolutionStatus, NeedSetPD_0x51Reg);
						}
					}
				}
			}
		}
	}
}

/**
 * @brief Handles the power state information for a specified PD port.
 *
 * This function manages the power state transitions for a given port number (PortN)
 * in the context of IFX_PD type systems. If the system PD type is not IFX_PD, the function returns immediately.
 * The function uses a step-based state machine (u8PD_DoProc_Step) to control the process:
 *   - Step 0: Sets the port to UFP (Upstream Facing Port) to disable 5V output request and advances to the next step.
 *   - Step 3: Sets the PD process event to idle.
 *   - Default: Increments the process step.
 *
 * bit 1:0 : b00 (val = 0) -> S0 state.
 *         : b01 (val = 1) -> S3 state.
 *         : b10 (val = 2) -> S4 state.
 *         : b11 (val = 3) -> S5 state.
 *
 * @param PortN The port number to process.
 */
void PD_InfoPowerState_OS(BYTE PortN)
{
	if (System_Pd_type != IFX_PD)
	{
		return;
	}

	//Set port to UFP for disalbe 5V output request.
	switch (u8PD_DoProc_Step)
	{
	case 0:
		PD_DoControl_Px(PortN,0x46);
		u8PD_DoProc_Step = 1;
		break;

	case 3:
		PD_SetProcEvent(OEM_PD_EVENT_IDLE,0);
		break;

	default:
		u8PD_DoProc_Step++;
		break;
	}
}

/**
 * @brief Sets the PD (Power Delivery) controller to S0 (working) power state.
 *
 * This function communicates with the PD controller via I2C to notify it that the system
 * has entered the S0 power state. It updates the internal power state flags accordingly.
 * If the I2C communication fails, the power state is set to unknown.
 *
 * The function also manages stability counters and alternate mode command delays for
 * each PD port if required.
 *
 * Note:
 * - The section of code that checks for power sufficiency and notifies the PD to stop
 *   error recovery is currently disabled as per vendor suggestion.
 * - The function only operates if the system PD type matches IFX_PD.
 */
void PD_InfoPowerState_S0(void)
{
	if (System_Pd_type != IFX_PD)
	{
		return;
	}

#if 0	// PD FW not support, as vendor suggestion to mask it.

	// When system power is not enough, notify PD stop do error_Recovery.
	if (OemPd_ErrRecovry_PWRcheck()
			// To avoid command conflict for power status notify and USB charging en/disable
			// Due to it's need to setup port disable/enable both power status notify and USBcharging.
			|| (IS_MASK_SET(SYS_MODEL, EC_USB_CHARGER_En)&&IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in)&& u8BAT1_RSOC <= USBMode_OFF_RSOC)
			|| IS_MASK_CLEAR(SYS_MODEL, EC_USB_CHARGER_En))
	{
		PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_SYS_PWR_STATE);
		PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_SYS_PWR_STATE);
		PD_I2C_Write_Buffer[2] = 0xC0;  // power is not enough, stop do error_Recovery
		I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,3,PD_I2C_Write_Buffer,0,0);
	}
	else
	{
		PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_SYS_PWR_STATE);
		PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_SYS_PWR_STATE);
		PD_I2C_Write_Buffer[2] = 0xC1;  // power is enough, do error_Recovery
		I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,3,PD_I2C_Write_Buffer,0,0);
	}

#endif
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_SYS_PWR_STATE);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_SYS_PWR_STATE);
	PD_I2C_Write_Buffer[2] = 0x00;  // S0 state

	if (!I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,3,PD_I2C_Write_Buffer,0,0))
	{
		SET_MASK(u8Ifx_Pwr_State, IFX_Is_Unknow_mode);
	}
	else
	{
		CLEAR_MASK(u8Ifx_Pwr_State, IFX_Is_Unknow_mode);
		CLEAR_MASK(u8Ifx_Pwr_State, IFX_Is_S5_mode);
		CLEAR_MASK(u8Ifx_Pwr_State, IFX_Is_S3_mode);
		CLEAR_MASK(u8Ifx_Pwr_State, IFX_Is_OS_mode);
		SET_MASK(u8Ifx_Pwr_State, IFX_Is_S0_mode);

		// wait 003B stable
		if (!u8PD_StableCount)  // equal to zero
		{
			u8PD_StableCount = 2;
		}

		if (IS_MASK_SET(PD_User_AltMode_Info[PD_Port1],PD_hpAlt_Enter))
		{
			PD_ALTCmdDelay[PD_Port1] = 200;
		}

		if (IS_MASK_SET(PD_User_AltMode_Info[PD_Port2],PD_hpAlt_Enter))
		{
			PD_ALTCmdDelay[PD_Port2] = 200;
		}
	}
}

/**
 * @brief Sets the PD (Power Delivery) power state to S3 for IFX_PD type systems.
 *
 * This function configures the power state of the PD controller to S3 (Sleep) mode.
 * It first checks if the system PD type is IFX_PD; if not, the function returns immediately.
 * The function then prepares an I2C write buffer to set the power state register to S3.
 * If the I2C write operation fails, it sets the unknown mode flag in the power state variable.
 * If the operation succeeds, it clears the unknown, S5, S0, and OS mode flags, and sets the S3 mode flag.
 * Additionally, it ensures the PD stable count is set to 2 if it was previously zero, to wait for stability.
 *
 * @note The code block for error recovery based on power check is currently disabled (masked out).
 */
void PD_InfoPowerState_S3(void)
{
	if (System_Pd_type != IFX_PD)
	{
		return;
	}

#if 0	// PD FW not support, as vendor suggestion to mask it.

	if (OemPd_ErrRecovry_PWRcheck())
	{
		PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_SYS_PWR_STATE);
		PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_SYS_PWR_STATE);
		PD_I2C_Write_Buffer[2] = 0xC0;  // power is not enough, stop do error_Recovery
		I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,3,PD_I2C_Write_Buffer,0,0);
	}
	else
	{
		PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_SYS_PWR_STATE);
		PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_SYS_PWR_STATE);
		PD_I2C_Write_Buffer[2] = 0xC1;  // power is enough, do error_Recovery
		I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,3,PD_I2C_Write_Buffer,0,0);
	}

#endif
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_SYS_PWR_STATE);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_SYS_PWR_STATE);
	PD_I2C_Write_Buffer[2] = 0x01;  // S3 state

	if (!I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,3,PD_I2C_Write_Buffer,0,0))
	{
		SET_MASK(u8Ifx_Pwr_State, IFX_Is_Unknow_mode);
	}
	else
	{
		CLEAR_MASK(u8Ifx_Pwr_State, IFX_Is_Unknow_mode);
		CLEAR_MASK(u8Ifx_Pwr_State, IFX_Is_S5_mode);
		CLEAR_MASK(u8Ifx_Pwr_State, IFX_Is_S0_mode);
		CLEAR_MASK(u8Ifx_Pwr_State, IFX_Is_OS_mode);
		SET_MASK(u8Ifx_Pwr_State, IFX_Is_S3_mode);

		// wait 003B stable
		if (!u8PD_StableCount)  // equal to zero
		{
			u8PD_StableCount = 2;
		}
	}
}

/**
 * @brief Sets the PD (Power Delivery) power state to S5 for IFX_PD type systems.
 *
 * This function checks if the current PD type is IFX_PD. If not, it returns immediately.
 * Otherwise, it sends a command over I2C to set the system power state to S5 (0x03).
 * If the I2C write fails, it sets the IFX_Is_Unknow_mode flag in u8Ifx_Pwr_State.
 * If the I2C write succeeds, it clears the S3, S0, OS, and Unknow mode flags,
 * and sets the S5 mode flag in u8Ifx_Pwr_State. Additionally, if u8PD_StableCount is zero,
 * it is set to 2 to ensure stability in the S5 state.
 *
 * @note There is a section of code (currently disabled with #if 0) that handles error recovery
 *       based on power check, as per vendor suggestion.
 */
void PD_InfoPowerState_S5(void)
{
	if (System_Pd_type != IFX_PD)
	{
		return;
	}

#if 0	// PD FW not support, as vendor suggestion to mask it.

	if (OemPd_ErrRecovry_PWRcheck())
	{
		PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_SYS_PWR_STATE);
		PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_SYS_PWR_STATE);
		PD_I2C_Write_Buffer[2] = 0xC0;  // power is not enough, stop do error_Recovery
		I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,3,PD_I2C_Write_Buffer,0,0);
	}
	else
	{
		PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_SYS_PWR_STATE);
		PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_SYS_PWR_STATE);
		PD_I2C_Write_Buffer[2] = 0xC1;  // power is enough, do error_Recovery
		I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,3,PD_I2C_Write_Buffer,0,0);
	}

#endif
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_SYS_PWR_STATE);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_SYS_PWR_STATE);
	PD_I2C_Write_Buffer[2] = 0x03;  //S5 state

	if (!I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,3,PD_I2C_Write_Buffer,0,0))
	{
		SET_MASK(u8Ifx_Pwr_State, IFX_Is_Unknow_mode);
	}
	else
	{
		CLEAR_MASK(u8Ifx_Pwr_State, IFX_Is_Unknow_mode);
		CLEAR_MASK(u8Ifx_Pwr_State, IFX_Is_S3_mode);
		CLEAR_MASK(u8Ifx_Pwr_State, IFX_Is_S0_mode);
		CLEAR_MASK(u8Ifx_Pwr_State, IFX_Is_OS_mode);
		SET_MASK(u8Ifx_Pwr_State, IFX_Is_S5_mode);

		// wait 003B stable
		if (!u8PD_StableCount)  // equal to zero
		{
			u8PD_StableCount = 2;
		}
	}
}

/**
 * @brief Sends a reset command to the PD (Power Delivery) controller via I2C.
 *
 * This function prepares a 4-byte buffer with the reset command and writes it to the PD controller
 * using the I2C-compatible write-to-read function. It then logs the result of the operation using
 * the pdRamDebug function.
 *
 * The buffer is constructed as follows:
 *   - Byte 0: LSB of the reset register address.
 *   - Byte 1: MSB of the reset register address.
 *   - Byte 2: ASCII character 'R' indicating a reset command.
 *   - Byte 3: Value 0x01 to trigger the reset.
 *
 * If the I2C write is successful, pdRamDebug is called with 0x08 and 0xFF.
 * If the I2C write fails, pdRamDebug is called with 0x08 and 0xEE.
 */
void PD_Reset_CMD(void)
{
	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CY_PD_REG_RESET_ADDR);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CY_PD_REG_RESET_ADDR);
	PD_I2C_Write_Buffer[2] = 'R';
	PD_I2C_Write_Buffer[3] = 0x01;

	if (I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,4,PD_I2C_Write_Buffer,0,0))
	{
		pdRamDebug(0x08);
		pdRamDebug(0xFF);
	}
	else
	{
		pdRamDebug(0x08);
		pdRamDebug(0xEE);
	}
}


#if (TYPEC_PD_CHARGER)


#define CTRL_EN BIT0
#define CFET_ON BIT1

/**
 * @brief Checks if the consumer power path is enabled for the specified port.
 *
 * This function reads the control register for the consumer power path (for port 0 or port 1)
 * via I2C and determines if both the CTRL_EN (enable control) and CFET_ON (consumer FET on)
 * bits are set, indicating that the consumer power path is enabled.
 *
 * @param port_num The port number to check (0 for port 0, non-zero for port 1).
 * @return BYTE Returns 1 if the consumer power path is enabled, 0 otherwise.
 */
static BYTE PD_GetPowerPathOn(BYTE port_num)
{
	//	CTRL_EN: Setting 1 to enable the function of consumer path on/off.
	//	CFET_ON: Setting 1 to turn on the consumer path, otherwise, turn off the consumer path.
	//	*: other bits are not used and should be set to 0.
	BYTE ret;
	WORD CmdAddr_temp = 0;
	CmdAddr_temp = CY_PD_REG_CONSUMER_PATH_CTRL_P0;
	//return 0;

	if (port_num)
	{
		CmdAddr_temp = CY_PD_REG_CONSUMER_PATH_CTRL_P1;
	}

	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
	PD_I2C_Read_Buffer[0] = 0x00;
	ret = I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,3,PD_I2C_Write_Buffer,1,&PD_I2C_Read_Buffer);

	if ((ret)&&IS_MASK_SETS(PD_I2C_Read_Buffer[0],CTRL_EN+CFET_ON))
	{
		return 1;
	}

	return 0;
}

/**
 * @brief Controls the power path (consumer path) for a specified PD port.
 *
 * This function enables or disables the consumer power path for the given port number.
 * It configures the control register via I2C communication to either turn on, turn off,
 * or disable the consumer path based on the 'onoff' parameter.
 *
 * @param port_num The port number to control (0 for port 0, non-zero for port 1).
 * @param onoff Control flag:
 *        - 0xFF: Disable the consumer path (CTRL_EN = 0, CFET_ON = 0).
 *        - 1: Enable and turn on the consumer path (CTRL_EN = 1, CFET_ON = 1).
 *        - Any other value: Enable but turn off the consumer path (CTRL_EN = 1, CFET_ON = 0).
 *
 * @return BYTE Result of the I2C write operation.
 */
static BYTE PD_PowerPathCtrl(BYTE port_num,BYTE onoff)
{
	//	CTRL_EN: Setting 1 to enable the function of consumer path on/off.
	//	CFET_ON: Setting 1 to turn on the consumer path, otherwise, turn off the consumer path.
	//	*: other bits are not used and should be set to 0.
	WORD CmdAddr_temp = 0;
	CmdAddr_temp = CY_PD_REG_CONSUMER_PATH_CTRL_P0;
	//return 0;

	if (port_num)
	{
		CmdAddr_temp = CY_PD_REG_CONSUMER_PATH_CTRL_P1;
	}

	PD_I2C_Write_Buffer[0] = PD_CmdAddr_LSB(CmdAddr_temp);
	PD_I2C_Write_Buffer[1] = PD_CmdAddr_MSB(CmdAddr_temp);
	PD_I2C_Read_Buffer[0] = 0;

	if (onoff == 0xFF)
	{
		PD_I2C_Write_Buffer[2] = 0x00;	 	//CTRL_EN = 0, CFET_ON = 0
		CLEAR_MASK(asPDDataS[port_num].Status3,PdPortSetDisable);
	}
	else if (onoff== 1)
	{
		PD_I2C_Write_Buffer[2] = 0x03;	 	//CTRL_EN = 1, CFET_ON = 1
		CLEAR_MASK(asPDDataS[port_num].Status3,PdPortSetDisable);
	}
	else
	{
		PD_I2C_Write_Buffer[2] = 0x01;    	//CTRL_EN = 1, CFET_ON = 0
		SET_MASK(asPDDataS[port_num].Status3,PdPortSetDisable);
	}

	return I2CCompatibleWrite2Read(IFX_SMBusCH,IFX_ADDR,3,PD_I2C_Write_Buffer,0,0);
}


#if ((TYPEC_PD_PORT_POWER_CONTROL) && (TYPEC_PD_TYPE & IFX_PD))
/**
 * @brief Controls the power to the GPIO for the specified PD port.
 *
 * This function enables or disables the power to the GPIO associated with the
 * specified Power Delivery (PD) port. It checks if the provided port number is
 * valid, and then sets or clears the enable signal for the corresponding port.
 *
 * @param Port_Num The PD port number to control (e.g., PD_Port1 or PD_Port2).
 * @param enable   Set to non-zero to enable power, or zero to disable power.
 *
 * @return TRUE if the operation was successful, FALSE if the port number is invalid.
 */
BYTE cyp_PD_GpioPowerCtrl(BYTE Port_Num,BYTE enable)
{
	if (Port_Num>=PD_PortAll)	{ return FALSE; }

	if (Port_Num == PD_Port1)
	{
		if (enable)
		{
			SET_EC_P1_ENABLE()
		}
		else
		{
			SET_EC_P1_DISABLE();
		}
	}
	else
	{
		if (enable)
		{
			SET_EC_P2_ENABLE()
		}
		else
		{
			SET_EC_P2_DISABLE();
		}
	}

	return TRUE;
}
#endif

/**
 * @brief Determines and updates the power path status for a specified PD port.
 *
 * This function checks if the specified port number is valid and then determines
 * whether the power path is enabled for the given port. Depending on the configuration
 * macro TYPEC_PD_PORT_POWER_CONTROL, it uses different mechanisms to check the power status:
 *   - If TYPEC_PD_PORT_POWER_CONTROL is enabled, it checks the EC (Embedded Controller) status
 *     for the corresponding port.
 *   - Otherwise, it checks the Pd_PowerEnable mask in the port's status structure.
 *
 * If the power path is enabled (Temp_Status == 3), it sets the PdPortEnableDone mask
 * in the port's status structure; otherwise, it clears the mask.
 *
 * @param Port_Num The PD port number to check.
 * @return TRUE if the operation was performed (regardless of power path status),
 *         FALSE if the port number is invalid.
 */
BYTE IfxPDGetPowerPath(BYTE Port_Num)
{
	BYTE Temp_Status = 0x00;

	if (Port_Num>=PD_PortAll)	{ return FALSE; }

#if (TYPEC_PD_PORT_POWER_CONTROL)

	if (Port_Num == PD_Port1)
	{
		if (IS_EC_P1_ON())
		{
			Temp_Status = 3;
		}
	}
	else
	{
		if (IS_EC_P2_ON())
		{
			Temp_Status = 3;
		}
	}

#else

	//if (PD_GetPowerPathOn(Port_Num))
	//{
	//	Temp_Status = 3;
	//}
	if (IS_MASK_SET(asPDDataS[Port_Num].Status3,Pd_PowerEnable))
	{
		Temp_Status = 3;
	}

#endif

	if (Temp_Status == 3)
	{
		SET_MASK(asPDDataS[Port_Num].Status3,PdPortEnableDone);
	}
	else
	{
		CLEAR_MASK(asPDDataS[Port_Num].Status3,PdPortEnableDone);
	}

	return TRUE;
}


/**
 * @brief Disables power for the specified PD (Power Delivery) port.
 *
 * This function disables the power path for the given PD port number.
 * If the port number is invalid (greater than or equal to PD_PortAll), the function returns FALSE.
 * Otherwise, it waits for the PD to stabilize, then disables the power for the specified port.
 * The actual method of disabling power depends on the TYPEC_PD_PORT_POWER_CONTROL macro:
 *   - If enabled, it calls the appropriate macro to disable power for Port 1 or Port 2.
 *   - If disabled, it calls PD_PowerPathCtrl with the port number and a disable flag.
 *
 * @param Port_Num The PD port number to disable.
 * @return TRUE if the operation was successful, FALSE otherwise.
 */
BYTE IfxPDSetPowerDisable(BYTE Port_Num)
{
	if (Port_Num>=PD_PortAll)	{ return FALSE; }

	u8PD_StableCount = 30;	// To wait PD stable
#if (TYPEC_PD_PORT_POWER_CONTROL)

	if (Port_Num==PD_Port1)
	{
		SET_EC_P1_DISABLE();
	}
	else
	{
		SET_EC_P2_DISABLE();
	}

	return TRUE;
#else
	return PD_PowerPathCtrl(Port_Num,0);
#endif
}

/**
 * @brief Enables power for the specified PD (Power Delivery) port.
 *
 * This function enables the power path for the given PD port number.
 * It first checks if the provided port number is valid. If not, it returns FALSE.
 * If the port number is valid, it sets a delay counter to wait for PD stability.
 * Depending on the configuration (TYPEC_PD_PORT_POWER_CONTROL), it either directly
 * enables the power for the specified port or calls a control function to do so.
 *
 * @param Port_Num The PD port number to enable power for.
 * @return TRUE if the power was enabled successfully, FALSE otherwise.
 */
BYTE IfxPDSetPowerEnable(BYTE Port_Num)
{
	if (Port_Num>=PD_PortAll)	{ return FALSE; }

	u8PD_StableCount = 30;	// To wait PD stable
#if (TYPEC_PD_PORT_POWER_CONTROL)

	if (Port_Num==PD_Port1)
	{
		SET_EC_P1_ENABLE();
	}
	else
	{
		SET_EC_P2_ENABLE();
	}

	return TRUE;
#else
	return PD_PowerPathCtrl(Port_Num,1);
#endif
}

/**
 * @brief Checks and manages the status of a smart Power Delivery (PD) adapter for the specified port.
 *
 * This function evaluates the connection and contract status of a PD adapter on the given port.
 * It calculates the adapter's voltage, current, and wattage, and updates system flags and status
 * registers accordingly. The function also enforces platform-specific power management policies,
 * such as disabling charging in Modern Standby mode if the adapter's power is insufficient,
 * and sets appropriate flags for system power states (S0, S3, S4, S5, DS5).
 *
 * Adapter suitability is determined based on predefined system requirements (e.g., 200W, 280W).
 * The function updates SVID message IDs for WMI communication and manages flags indicating
 * adapter presence, enable/disable status, and voltage thresholds.
 *
 * @param Port The PD port index to check and manage.
 *
 * @note This function is platform-dependent and includes conditional compilation for AMD platforms
 *       and Modern Standby support.
 * @note Relies on global structures and macros for PD data, system state, and flag manipulation.
 */
static void PD_Check_Smart_Ada(BYTE Port)
{
#if 1

	if (IS_MASK_SET(asPDDataS[Port].PwrStat,PD_Ada))
	{
		SET_MASK(asPDDataS[Port].PwrStat,PD_Enable);
		SET_MASK(asPDDataS[Port].Status3,Pd_PowerEnable);

		//-----------------------------
		// calculate PD1 adapter watt!!
		//-----------------------------
		//if (*PD_ContractVolt && *PD_ContractCurrent)
		if (asPDDataS[Port].ContractVolt&& asPDDataS[Port].ContractCurrent)
		{
			ECWTemp1 = asPDDataS[Port].ContractVolt;
			ECWTemp2 = asPDDataS[Port].ContractCurrent;
		}
		else
		{
			// Not Contract
			ECWTemp1 = 100;
			//ECWTemp2 = asPDDataS[Port].BC12Current;
			ECWTemp2 = 90;
		}

		u32PDAdp_Volt = ECWTemp1;
		u32PDAdp_Curr = ECWTemp2;
		//u32Adp_Watt = (ECWTemp1 * ECWTemp2 )/1000; //the unit is 0.5W
		u32Adp_Watt = (u32PDAdp_Volt * u32PDAdp_Curr)/1000;  //the unit is 0.5W

		//----------------------------
		// check PD1 adapter message!!
		//----------------------------
		// According HP spec "HP_Consumer_USB_Type-C_PD_Adapter_Power_Management_Specification Rev_0.5(official)"
		// 3.3. Too Small PD Adapter Source
		// Modern Standby mode will not be allowed to be charging at this too small PD adapter source range.
		if (SystemIsS0
#if (PLATFORM_ID == AMD_PLATFORM)
#ifdef AMD_MODERN_STANDBY_S3
				||SystemIsS3
#endif
#endif
		   )
		{
			switch (u8SUITABLE_ADAPTER_ID)
			{
			case (System_200W):
				if (u32Adp_Watt >= (100*2))
				{
					(asPDDataS[Port].SVIDMsgID)=0x1;  // ID for WMI
					CLEAR_MASK(asPDDataS[Port].PwrStat,PdPortNeedDisable);
				}
				else
				{
					if (u32Adp_Watt < (100*2))
					{
						if (u32Adp_Watt!=0)
						{
							(asPDDataS[Port].SVIDMsgID)=0x7;    // ID for WMI

							if (((u32PDAdp_Volt * 5)/100)< 20)
							{
								SET_MASK(u8POWER_FLAG1, pdadp_lower20V);
							}
							else
							{
								CLEAR_MASK(u8POWER_FLAG1, pdadp_lower20V);
							}
						}
					}
					else
					{
						(asPDDataS[Port].SVIDMsgID)=0x1;  		// ID for WMI
					}

					CLEAR_MASK(asPDDataS[Port].PwrStat,PD_Enable);
					CLEAR_MASK(asPDDataS[Port].Status3,Pd_PowerEnable);
					SET_MASK(asPDDataS[Port].PwrStat,PdPortNeedDisable);
				}

				break;

			case (System_280W):
				if (u32Adp_Watt >= (100*2))
				{
					(asPDDataS[Port].SVIDMsgID)=0x1;  			// ID for WMI
					CLEAR_MASK(asPDDataS[Port].PwrStat,PdPortNeedDisable);
				}
				else
				{
					if (u32Adp_Watt < (100*2))
					{
						if (u32Adp_Watt!=0)
						{
							(asPDDataS[Port].SVIDMsgID)=0x7;    // ID for WMI

							if (((u32PDAdp_Volt * 5)/100)< 20)
							{
								SET_MASK(u8POWER_FLAG1, pdadp_lower20V);
							}
							else
							{
								CLEAR_MASK(u8POWER_FLAG1, pdadp_lower20V);
							}
						}
					}
					else
					{
						(asPDDataS[Port].SVIDMsgID)=0x1;  		// ID for WMI
					}

					CLEAR_MASK(asPDDataS[Port].PwrStat,PD_Enable);
					CLEAR_MASK(asPDDataS[Port].Status3,Pd_PowerEnable);
					SET_MASK(asPDDataS[Port].PwrStat,PdPortNeedDisable);
				}

				break;

			default:
				break;
			}
		}
		else if (SystemIsS4||SystemIsS5|| SystemIsDS5
#if (PLATFORM_ID == AMD_PLATFORM)
#ifndef AMD_MODERN_STANDBY_S3
				 ||SystemIsS3
#endif
#endif
				)
		{
			if (u32Adp_Watt && (ECWTemp1 >=100))
			{
				CLEAR_MASK(asPDDataS[Port].PwrStat,PdPortNeedDisable);
			}
			else
			{
				CLEAR_MASK(asPDDataS[Port].Status3,Pd_PowerEnable);
				CLEAR_MASK(asPDDataS[Port].PwrStat,PD_Enable);
				SET_MASK(asPDDataS[Port].PwrStat,PdPortNeedDisable);
			}
		}
	}

	//if (IS_MASK_SET(asPDDataS[0].PwrStat,PD_Ada) || IS_MASK_SET(asPDDataS[1].PwrStat,PD_Ada))
	if (IS_MASK_CLEAR(u8Barrel_Status3,Adp_PortEnable)
			&& (IS_MASK_SET(asPDDataS[0].PwrStat,PD_Ada) || IS_MASK_SET(asPDDataS[1].PwrStat,PD_Ada)))
	{
		SET_MASK(u8POWER_FLAG1, pdadp_plugin);
		//RamDebug(0x22);
	}
	else
	{
		CLEAR_MASK(u8POWER_FLAG1, pdadp_plugin);
		//RamDebug(0x33);
	}

#endif
}

/**
 * @brief Checks and updates the PD (Power Delivery) and BC 1.2 (Battery Charging) status for the specified port.
 *
 * This function evaluates the current power and data role status of the specified USB Type-C port,
 * determines if the port is acting as a power source (PD or BC 1.2), and updates the corresponding
 * status flags. It also manages synchronization flags and enables/disables port features based on
 * battery state-of-charge, system power state, and port connection status.
 *
 * @param Port The index of the USB Type-C port to check (e.g., PD_Port1 or PD_Port2).
 *
 * @details
 * - Sets or clears PD_Ada and PD_Enable flags in the port's power status based on contract voltage/current.
 * - Handles synchronization flags (SyncAgain_flag, SyncAgain_flag2) for each port, enabling or disabling
 *   features depending on the system's power state (e.g., S5) and port connection/data role.
 * - Considers battery RSOC (Relative State Of Charge) and system power state (SystemNotS0) to determine
 *   whether to proceed with certain actions.
 */
static void IfxCheck_PD_BC12(BYTE Port)
{
	bit ada = 0;

	if (IS_MASK_CLEAR(asPDDataS[Port].Status1,PdCurPowrRole)&&IS_MASK_SET(asPDDataS[Port].Status1,PdCurContract))
	{
		if ((asPDDataS[Port].ContractVolt!= 0) && (asPDDataS[Port].ContractCurrent!= 0))
		{
			ada = 1;
		}
	}

	if (ada == 1)
	{
		// make sure power source is PD or BC 1.2
		SET_MASK(asPDDataS[Port].PwrStat,PD_Ada);
		SET_MASK(asPDDataS[Port].PwrStat,PD_Enable);
	}
	else
	{
		CLEAR_MASK(asPDDataS[Port].PwrStat,PD_Ada);
		CLEAR_MASK(asPDDataS[Port].PwrStat,PD_Enable);
	}

	if ((u8BAT1_RSOC <= USBMode_OFF_RSOC)&&(IS_MASK_SET(asPDDataS[PD_Port1].Status3,Pd_PowerSource))&&(SystemNotS0))
	{
	}
	else if (IS_MASK_SET(u8TypeC_Port_Enable,SyncAgain_flag)
			 && ((IS_MASK_CLEAR(asPDDataS[PD_Port1].Status1,PdCurDataRole)    //UFP
				  && IS_MASK_SET(asPDDataS[PD_Port1].Status1,PdPortConnect))
				 || IS_MASK_CLEAR(asPDDataS[PD_Port1].Status1,PdPortConnect)
				)
			)
	{
		CLEAR_MASK(u8TypeC_Port_Enable,SyncAgain_flag);

		if (SystemIsS5)
		{
			SET_MASK(u8TypeC_Port_Enable, AlreadyEnable);
		}
		else
		{
			CLEAR_MASK(u8TypeC_Port_Enable, AlreadyEnable);
		}
	}

	if ((u8BAT1_RSOC <= USBMode_OFF_RSOC)&&(IS_MASK_SET(asPDDataS[PD_Port2].Status3,Pd_PowerSource))&&(SystemNotS0))
	{
	}
	else if (IS_MASK_SET(u8TypeC_Port_Enable,SyncAgain_flag2)
			 && ((IS_MASK_CLEAR(asPDDataS[PD_Port2].Status1,PdCurDataRole)    //UFP
				  && IS_MASK_SET(asPDDataS[PD_Port2].Status1,PdPortConnect))
				 || IS_MASK_CLEAR(asPDDataS[PD_Port2].Status1,PdPortConnect)
				)
			)
	{
		CLEAR_MASK(u8TypeC_Port_Enable,SyncAgain_flag2);

		if (SystemIsS5)
		{
			SET_MASK(u8TypeC_Port_Enable, AlreadyEnable2);
		}
		else
		{
			CLEAR_MASK(u8TypeC_Port_Enable, AlreadyEnable2);
		}
	}
}

/**
 * @brief Checks the power status of all PD (Power Delivery) ports and updates system power parameters.
 *
 * This function performs the following operations:
 * 1. Iterates through all PD ports to check for flash or reset conditions and returns early if any are active.
 * 2. Checks for active PD I2C interrupts or ongoing PD events and returns early if any are detected.
 * 3. Resets the power status for each PD port and sets specific flags if the port matches certain SVIDs (e.g., HP_SVID).
 * 4. Calls helper functions to check BC1.2 and smart adapter status for each port.
 * 5. Determines which port is currently acting as the power source by comparing contract wattage and voltage.
 * 6. Updates the system's power parameters (voltage, current, wattage) if a new power source is detected.
 * 7. Clears or sets various status flags related to power enablement and power source for each port.
 * 8. Handles PD message ID logic for adapter identification and event triggering, including retry logic for SVID reads.
 * 9. Resets the PD message ID if no ports are connected.
 *
 * The function relies on several global variables and macros for status checking and flag manipulation.
 * It is intended to be called periodically to ensure the system's power delivery state is up-to-date.
 */
static void Oem_Pd_CheckPortPwr(void)
{
	BYTE i,j;
	BYTE PortPowerWatt = 0;
	WORD PortPowerVolt = 0;
	WORD PortPowerCurrent = 0;
	BYTE PortNum = 0;

	for (i = 0 ; i<PD_PortAll ; i++)
	{
		if (IS_MASK_SET(PD_select_flag1,PD_Flash|PD_Flash_done)||PDRSTCnt)
		{
			return;
		}

		if ((IS_PD_I2C_INT_Active())||(u8PD_DoProc != OEM_PD_EVENT_IDLE))
		{
			return;
		}
	}

	for (i = 0 ; i<PD_PortAll ; i++)
	{
		asPDDataS[i].PwrStat = 0; // RESET STATUS.

		//asPDDataS[i].PwrStat &= PD_Dev; // RESET STATUS.
		if (asPDDataS[i].SVID == HP_SVID)
		{
			SET_MASK(asPDDataS[i].PwrStat,PD_Hp);
		}

		IfxCheck_PD_BC12(i);
		PD_Check_Smart_Ada(i);
	}

	//------------------------------//
	// check who is power source!!	//
	//------------------------------//
	PortNum = 0xff;
	ECWTemp0 = 0;
	ECWTemp1 = 0;
	ECWTemp2 = 0;

	for (i = 0 ; i < PD_PortAll ; i++)
	{
		if (IS_MASK_SETS(asPDDataS[i].PwrStat,PD_Ada+PD_Enable))
		{
			if (asPDDataS[i].ContractWatt)
			{
				//contract
				ECWTemp0 = asPDDataS[i].ContractCurrent;
				ECWTemp1 = asPDDataS[i].ContractWatt;
				ECWTemp2 = asPDDataS[i].ContractVolt;
			}
			else
			{
				//BC12
				//ECWTemp0 = (asPDDataS[i].BC12Current);
				//ECWTemp1 = ((asPDDataS[i].BC12Current)/10);  //the unit is 0.5W
				//ECWTemp2 = 100;
				ECWTemp0 = 90;
				ECWTemp1 = (90/10);  //the unit is 0.5W
				ECWTemp2 = 100;
			}

			if ((ECWTemp1>PortPowerWatt)||((ECWTemp1 == PortPowerWatt)&&(ECWTemp2 > PortPowerVolt)))
			{
				PortNum = i;
				PortPowerWatt = ECWTemp1;
				PortPowerVolt = ECWTemp2;
				PortPowerCurrent = ECWTemp0;
			}
		}
	}

	for (i = 0 ; i < PD_PortAll ; i++)
	{
		if (IS_MASK_SETS(asPDDataS[i].PwrStat,PD_Enable)&&(i==PortNum))
		{
			SET_MASK(asPDDataS[i].Status3,Pd_PowerSource);
		}
		else
		{
			CLEAR_MASK(asPDDataS[i].PwrStat,PD_Enable);
			CLEAR_MASK(asPDDataS[i].Status3,Pd_PowerSource);
			CLEAR_MASK(asPDDataS[i].Status3,Pd_PowerEnable);
		}
	}

	if ((PortPowerVolt !=u16PD_SysVoltage)||(PortPowerCurrent !=u16PD_SysCurrent))
	{
		u16PD_SysVoltage = PortPowerVolt;
		u16PD_SysCurrent = PortPowerCurrent;
		u32PDAdp_Volt = PortPowerVolt;
		u32PDAdp_Curr = PortPowerCurrent;
		u16PD_SysWatt = ((u32PDAdp_Volt * u32PDAdp_Curr)/1000);  //the unit is 0.5W	;
		//Reset Adapter parms.
		CLEAR_MASK(u8BAT1_MISC, bat1_force_dischg); 		//clear force discharge flag
		SET_MASK(u8POWER_FLAG2, smart_adp_error);
	}

	//------------------//
	// Show PD message! //
	//------------------//
#if 1	// Jake's code, HJcheck

	if (u8PdAdp_MSGID_Time)
	{
		u8PdAdp_MSGID_Time--;
	}

	for (i = 0 ; i < PD_PortAll ; i++)
	{
		if (IS_MASK_SET(asPDDataS[i].PwrStat,PD_Ada))
		{
			//if (IS_MASK_CLEAR(u8Barrel_Status3,Adp_PowerSource)&&IS_MASK_SET(asPDDataS[i].Status3,Pd_PowerSource))
			if (IS_MASK_CLEAR(u8Barrel_Status3,Adp_PowerSource))
			{
				if (asPDDataS[0].ContractWatt>asPDDataS[1].ContractWatt)
				{
					if (u8PD_MESSAGE_ID != (asPDDataS[0].SVIDMsgID)
							&& u8PdAdp_MSGID_Time == 0)
					{
						u8PD_MESSAGE_ID = (asPDDataS[0].SVIDMsgID);
						ECQEvent(Q_PD_MESSAGE, SCIMODE_NORMAL);
					}
				}
				else
				{
					if (u8PD_MESSAGE_ID != (asPDDataS[1].SVIDMsgID)
							&& u8PdAdp_MSGID_Time == 0)
					{
						u8PD_MESSAGE_ID = (asPDDataS[1].SVIDMsgID);
						ECQEvent(Q_PD_MESSAGE, SCIMODE_NORMAL);
					}
				}
			}
		}
		else
		{
			(asPDDataS[i].SVIDMsgID) = 0;
		}
	}

#else

	if (u8PdAdp_MSGID_Time)
	{
		u8PdAdp_MSGID_Time--;
	}

	for (i = 0 ; i < PD_PortAll ; i++)
	{
		if (IS_MASK_SET(asPDDataS[i].PwrStat,PD_Ada))
		{
#if 0

			if (asPDDataS[i].Pd_Svid== 0x0000)
			{
				//try to read again.
				if (asPDDataS[i].SvidRetry<=2)
				{
					PD_GetSVID(i);
					asPDDataS[i].SvidRetry ++;
					asPDDataS[i].SVIDMsgID = u8PD_MESSAGE_ID;	// do nothing
					//SET_MASK(u8SMBus2_Flag3,GetPD1IdentSop);
					//PD1SvidReset ++;
					//bPD1_Message_ID_New = u8PD_MESSAGE_ID;	// do nothing
				}
			}
			else
			{
				asPDDataS[i].SvidRetry = 0;
			}

#endif

			if (IS_MASK_CLEAR(u8Barrel_Status3,Adp_PowerSource)&&IS_MASK_SET(asPDDataS[i].Status3,Pd_PowerSource))
			{
				if (u8PD_MESSAGE_ID != (asPDDataS[i].SVIDMsgID)
						&& u8PdAdp_MSGID_Time == 0)
				{
					u8PD_MESSAGE_ID = (asPDDataS[i].SVIDMsgID);
					ECQEvent(Q_PD_MESSAGE, SCIMODE_NORMAL);
				}
			}
		}
		else
		{
			(asPDDataS[i].SVIDMsgID) = 0;
		}
	}

#endif

	if (IS_MASK_CLEAR(asPDDataS[PD_Port1].Status1,PdPortConnect)
			&& IS_MASK_CLEAR(asPDDataS[PD_Port2].Status1,PdPortConnect))
	{
		u8PD_MESSAGE_ID = 0;
	}
}

#endif

/**
 * @brief Periodic task function for 1 millisecond timer.
 *
 * This function is intended to be called every 1 millisecond as part of a periodic task scheduler.
 * Implement time-based operations or periodic checks within this function as needed.
 */
void IfxT1msTask(void)
{
}

/**
 * @brief Periodic 5ms task handler.
 *
 * This function is intended to be called every 5 milliseconds to perform
 * periodic tasks required by the system. The implementation should be
 * provided to handle time-based operations.
 */
void IfxT5msTask(void)
{
}


/**
 * @brief Periodic 10ms task handler for PD (Power Delivery) operations.
 *
 * This function is intended to be called every 10ms. It performs the following actions:
 * - Calls the main PD center handler and interrupt handler functions.
 * - Iterates through all PD ports and:
 *   - Decrements the delay counter for getting PDO (Power Data Object) if set,
 *     and triggers a process event when the delay expires.
 *   - Decrements the alternate command delay counter if set.
 *
 * Note:
 * - The function assumes the existence of global arrays `asPDDataS` and `PD_ALTCmdDelay`,
 *   as well as the macro `PD_PortAll` indicating the number of PD ports.
 * - The function also assumes the existence of the functions `OemPd_Main_Center()`,
 *   `OemPd_Intertupt_handle()`, and `PD_SetProcEvent()`.
 */
void IfxT10msTask(void)
{
	BYTE i = 0;
	//#if (TYPEC_PD_TYPE == IFX_PD)
	//if(SystemIsS0||SystemIsS3)
	{
		OemPd_Main_Center();
		OemPd_Intertupt_handle();
	}

	//#endif
	for (i = 0 ; i < PD_PortAll ; i++)
	{
		if (asPDDataS[i].dly_get_pdo)
		{
			asPDDataS[i].dly_get_pdo--;

			if (!asPDDataS[i].dly_get_pdo)
			{
				PD_SetProcEvent(OEM_GET_CURRENT_PDO_PORT0+i*0x10,0);
			}
		}

		if (PD_ALTCmdDelay[i])
		{
			PD_ALTCmdDelay[i]--;
		}
	}
}

/**
 * @brief Periodic 1000ms task handler for PD (Power Delivery) management.
 *
 * This function is intended to be called every 1000ms. It performs the following actions:
 * - Decrements the PD stable counter (`u8PD_StableCount`) if it is non-zero.
 * - Decrements the PD OS notify counter (`u8PD_OSNotify_Count`) if it is non-zero.
 *   - When `u8PD_OSNotify_Count` reaches zero, iterates through all PD ports (`PD_PortAll`).
 *     - For each port, if the port is connected (`PdPortConnect` flag is set in `asPDDataS[i].Status1`),
 *       sets the corresponding power request bit in `u8IFX_Pwr_Request`.
 *
 * @note The function contains commented-out code for incrementing `PD_PDOCnt` and an alternative power request mask.
 * @note Assumes global variables and macros such as `u8PD_StableCount`, `u8PD_OSNotify_Count`, `PD_PortAll`,
 *       `asPDDataS`, `PdPortConnect`, `SET_MASK`, and `IFX_Is_OS_Req1` are defined elsewhere.
 */
void IfxT1000msTask(void)
{
	BYTE i = 0;

	//if (u8PD_DoProc==OEM_GET_CURRENT_PDO_PORT0)
	//{
	//	PD_PDOCnt++;
	//}
	if (u8PD_StableCount)
	{
		u8PD_StableCount--;
	}

	if (u8PD_OSNotify_Count)
	{
		u8PD_OSNotify_Count--;

		if (!u8PD_OSNotify_Count)
		{
			for (i = 0 ; i < PD_PortAll ; i++)
			{
				if (IS_MASK_SET(asPDDataS[i].Status1,PdPortConnect))
				{
					SET_MASK(u8IFX_Pwr_Request, (IFX_Is_OS_Req1<<i));
					//SET_MASK(u8IFX_Pwr_Request, (IFX_Is_OS_Req2<<i));
				}
			}
		}
	}
}

/**
 * @brief Periodic 500ms task handler for Type-C PD charger functionality.
 *
 * This function is intended to be called every 500ms. If the TYPEC_PD_CHARGER
 * macro is defined, it checks the power status of the PD port by calling
 * Oem_Pd_CheckPortPwr().
 */
void IfxT500msTask(void)
{
#if (TYPEC_PD_CHARGER)
	Oem_Pd_CheckPortPwr();
#endif
}

/**
 * @brief Initializes the Power Delivery (PD) power-on sequence.
 *
 * This function sets the PD initialization timer to 20 units,
 * preparing the system for the PD power-on process.
 *
 * @note Ensure that this function is called during the system startup
 *       or PD initialization phase.
 */
void IfxPDPowerOnInit(void)
{
	u8PD_Init_Timer = 20;
}

#endif


