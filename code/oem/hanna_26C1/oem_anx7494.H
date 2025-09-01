/**
 * @file oem_anx7494.h
 * @brief Header file for ANX7494 update and key update structures, constants,
 * 		  and function declarations.
 *
 * This file defines the data structures, constants, and function prototypes used for managing
 * the ANX7494 device. It includes definitions for update steps, status codes, and memory mappings.
 *
 * @copyright Copyright (c) 2025. All rights reserved.
 * Unauthorized copying of this file, via any medium, is strictly prohibited.
 * Proprietary and confidential.
 */

#ifndef OEM_ANX7494_H
#define OEM_ANX7494_H

typedef struct ANX7494_updatestruct
{
	UINT8	Reg;
	UINT8	Value;
	UINT8	ef_Addr;
} ANX7494_update;

typedef struct ANX7494_key_updatestruct
{
	UINT8	Reg;
	UINT8	Value;
} ANX7494_update_key;

#define ANX7494_Addr				0x12

#define ANX_SMBusCh				SMbusCh3

// check data
#if (PROJECT_PLATFORM == G3T_G3TB_G3U_ARL)
	#define ANX_DATA_DONE		(BIT0)
	#define ANX_DATA_DONE_G3U	(BIT0)
#elif (PROJECT_PLATFORM == G3TA_RPL_HR)
	#define ANX_DATA_DONE		(BIT0)
#elif (PROJECT_PLATFORM == G3TC_RPL_HXR)
	#define ANX_DATA_DONE		(BIT0)
#else // (PROJECT_PLATFORM == G3TE_RPL_HXR_GN22_BD1)
	#define ANX_DATA_DONE		(BIT0)
#endif // PROJECT_PLATFORM

//Setp define
#define ANX_PWR_ON_STEP 		0
#define ANX_READ_STEP			1
#define ANX_UPDATE_INIT			2
#define ANX_UPDATE_STEP			3
#define ANX_VERIFY_INIT			4
#define ANX_VERIFY_STEP			5
#define ANX_PWR_OFF_STEP		6
#define ANX_PASS_STEP			7
#define ANX_FAIL_STEP			8

//memory
//u8ANX_Step					(OEMRAM8+0x70)
//u8ANX_Delay                   (OEMRAM8+0x71)
//u8ANX_Cnt                     (OEMRAM8+0x72)
//u8ANX_Cnt2                    (OEMRAM8+0x73)
//u8ANX_Err_Cnt                 (OEMRAM8+0x74)
//u8ANX_Err_Cnt2                (OEMRAM8+0x75)
//u8ANX_STA                     (OEMRAM8+0x76)
//u8ANX_DATA_STA                (OEMRAM8+0x77)


// ANX STA
#define ANX_STA_init			0
#define ANX_SMBUS_Fail			1
#define ANX_Non_Update			2
#define ANX_WR_DATA_Fail		3
#define ANX_WR_DATA_Retry		4

#define ANX_STA_Ready			5
#define ANX_STA_Pass			6
#define ANX_STA_Fail			7

extern void ANX_Init(void);
extern void ANX_Update_Function(void);

#endif /* OEM_ANX7494_H */
