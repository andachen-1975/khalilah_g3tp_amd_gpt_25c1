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

#if (PROJECT_PLATFORM==ENVY_ARL_DIS)
	#define ANX_SMBusCh				SMbusCh3	// same GPU
#elif ((PROJECT_PLATFORM==ENVY_ARL_UMA) || (PROJECT_PLATFORM==ENVY_RPL))
	#define ANX_SMBusCh				SMbusCh5	// SMCLK4
#else // ((PROJECT_PLATFORM==ENVY_ARL_UMA_14) || (PROJECT_PLATFORM==ENVY_RPL_14))
	#define ANX_SMBusCh				SMbusCh5	// SMCLK4
#endif
// check data


#if (PROJECT_PLATFORM == ENVY_ARL_DIS)
	#define ANX_DATA_DONE			(BIT0|BIT1|BIT2)
#elif (PROJECT_PLATFORM == ENVY_ARL_UMA)

#elif (PROJECT_PLATFORM == ENVY_RPL)

#elif (PROJECT_PLATFORM == ENVY_ARL_UMA_14)
	#define ANX_DATA_DONE			(BIT0|BIT1)
#else // (PROJECT_PLATFORM == ENVY_RPL_14)
	#define ANX_DATA_DONE			(BIT0)
#endif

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
