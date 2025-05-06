/**
 * @file oem_anx74xx.h
 * @brief Header file for OEM-specific implementation of the ANX74XX driver.
 *
 * This file contains the declarations and definitions required for the
 * integration and customization of the ANX74XX driver in an OEM-specific
 * environment. It provides interfaces for configuring and managing the
 * ANX74XX chip, which is typically used for USB Type-C and DisplayPort
 * functionalities.
 *
 * Copyright (c) 2025 Quanta Computer Corp. All rights reserved.
 *
 * This software is the proprietary information of Quanta Computer Corp.
 * Use of this file is governed by the terms and conditions of the license
 * agreement under which this file has been supplied or made available.
 */
#ifndef OEM_ANX74XX_H
#define OEM_ANX74XX_H

#define ANX74XX_ADDR                    0x7C

#define ANX74XX_OP_CMD1                 0xE5
#define ANX74XX_OP_CMD2                 0xE6
#define ANX74XX_OP_CMD3                 0xE7
#define ANX74XX_REG_ADDR                0xEA
#define ANX74XX_OP_RD_WR                0xE8
#define ANX74XX_WR_DATA                 0xE9
#define AMX74XX_RD_DATA                 0xE1

#define ANX74XX_IDLE					0x00
#define ANX74XX_ENTER                   0x80
#define ANX74XX_CMD_WRITE				0x01
#define ANX74XX_CMD_READ				0x02
#define ANX74XX_EXIT                    0xF0

typedef struct _ANX74XX_FW
{
	UINT8	mode_cmd;					/* command index */
	UINT8	mode_addr;					/* address of register */
	UINT8	mode_data0;					/* data 0 of register */
	UINT8	mode_data1;					/* reserved data 1 of register for another GPU */
} ANX74XX_FW;

extern void Anx74xxManager(void);
extern void Anx74xxWriteEqSetting(void);
extern void Anx74xxReadEqSetting(void);
extern void Anx74xxOpMode1_OK(void);
extern void Anx74xxOpMode2_OK(void);
extern void Anx74xxOpMode3_OK(void);
extern void Anx74xxWriteMode1_OK(void);
extern void Anx74xxWriteMode2_OK(void);
extern void Anx74xxWriteMode3_OK(void);
extern void Anx74xxReadMode1_OK(void);
extern void Anx74xxReadMode2_OK(void);
extern void Anx74xxReadMode3_OK(void);
extern void Anx74xxOpMode_Fail(void);
extern void Anx74xxWriteMode_Fail(void);
extern void Anx74xxReadMode_Fail(void);

#endif