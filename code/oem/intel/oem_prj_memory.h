/*
 * TITLE: OEM_MEMORY.H - OEM_MEMORY.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

/*
 * [Kernel Memory Range] 0x00080000 ~ 0x000801FF 512 bytes
 *
 * 0x00080000-0x000800FF   Kernel code RAM 0
 * 0x00080100-0x000801FF   Kernel code RAM 1
 *
 * [OEM Memory Range] 0x00080200 ~ 0x00080FFF 3.5K bytes
 *
 * 0x00080200-0x000802FF   OEM RAM 2
 * 0x00080300-0x000803FF   OEM RAM 3
 * 0x00080400-0x000804FF   OEM RAM 4
 * 0x00080500-0x000805FF   OEM RAM 5
 *
 * 0x00080800-0x000808FF   OEM RAM 8
 * 0x00080900-0x000809FF   OEM RAM 9
 * 0x00080A00-0x00080AFF   OEM RAM A
 * 0x00080B00-0x00080BFF   OEM RAM B
 * 0x00080C00-0x00080CFF   OEM RAM C
 * 0x00080D00-0x00080DFF   OEM RAM D
 * 0x00080E00-0x00080EFF   OEM RAM E
 * 0x00080F00-0x00080FFF   OEM RAM F
 * 0x00081000-0x000810FF   OEM RAM 10
 * 0x00081100-0x000811FF   OEM RAM 11
 * 0x00081200-0x000812FF   OEM RAM 12
 * 0x00081300-0x000813FF   OEM RAM 13
 * 0x00081400-0x000814FF   OEM RAM 14
 * 0x00081500-0x000815FF   OEM RAM 15
 * 0x00081600-0x000816FF   OEM RAM 16
 * 0x00081700-0x000817FF   OEM RAM 17
 * 0x00081800-0x000818FF   OEM RAM 18
 * 0x00081900-0x000819FF   OEM RAM 19
 * 0x00081A00-0x00081AFF   OEM RAM 1A
 * 0x00081B00-0x00081BFF   OEM RAM 1B
 * 0x00081C00-0x00081CFF   OEM RAM 1C
 * 0x00081D00-0x00081DFF   OEM RAM 1D
 * 0x00081E00-0x00081EFF   OEM RAM 1E
 * 0x00081F00-0x00081FFF   OEM RAM 1F
 *
 * [OEM Memory Range] 0x00080600 ~ 0x000807FF 3.5K bytes
 *
 * 0x00080600-0x000806FF   OEM RAM 6
 * 0x00080700-0x000807FF   OEM RAM 7
 *
 *---------------------------------------------------------------------------*/
#ifndef OEM_PRJ_MEMORY_H
#define OEM_PRJ_MEMORY_H

#define OEMRAM6                 EC_RAMBase+0x0600   // EC_RAMBase+0x0600
#define OEMRAM7                 EC_RAMBase+0x0700   // EC_RAMBase+0x0700

#if (IO8013_SUPPORT)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
	#define u8IO_Status0            ECMEM_U8(OEMRAM7+0xF0)
	#define IO_InitOK               BIT0
	#define IO_InitFail             BIT1
	#define IO_Stop                 BIT7
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

	#define u8IO_KeyRead            ECMEM_U8(OEMRAM7+0xF1)
	#define u8IO_Key_Status2        ECMEM_U8(OEMRAM7+0xF2)

	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
	#define u8IO_GPIO_Get_Reg0      ECMEM_U8(OEMRAM7+0xF3)
	//#define IO_IAP_BOOT_STATUS_ON   BIT0
	//#define IO_ISP_BOOT_CTRL_ON     BIT3
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
	#define u8IO_GPIO_Get_Reg1      ECMEM_U8(OEMRAM7+0xF4)
	//#define IO_TP_LED_ON            BIT0
	//#define IO_PWM_OUT_EN           BIT2
	//#define IO_PANEL_RST_ON         BIT3
	//#define IO_KB_GPO1_ON           BIT4
	//#define IO_MCU_RST_ON           BIT5
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
	#define u8IO_GPIO_Set_Reg0      ECMEM_U8(OEMRAM7+0xF5)
	#define IO_IAP_BOOT_STATUS_ON   BIT0
	#define IO_ISP_BOOT_CTRL_ON     BIT3
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
	#define u8IO_GPIO_Set_Reg1      ECMEM_U8(OEMRAM7+0xF6)
	#define IO_TP_LED_ON            BIT0
	#define IO_PWM_OUT_EN           BIT2
	#define IO_PANEL_RST_ON         BIT3
	#define IO_KB_GPO1_ON           BIT4
	#define IO_MCU_RST_ON           BIT5
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

	#define u8IO_delayTimer0        ECMEM_U8(OEMRAM7+0xF7)
	#define u8IO_delayTimer1        ECMEM_U16(OEMRAM7+0xF8)

	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
	#define u8GPI_Pin_Status        ECMEM_U8(OEMRAM7+0xFA)
	#define GPI0_WWAN_DET           BIT0
	#define GPI5_DISABLE_KB         BIT5
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
	#define u8GPO_Pin_Status        ECMEM_U8(OEMRAM7+0xFB)
	#define GPO1_WWAN_PWR_OFF       BIT1
	#define GPO2_ISH_PWR_OFF        BIT2
	#define GPO3_TP_DISABLE         BIT3
	#define GPO4_CAPSLED            BIT4
	#define GPO6_TS_OFF             BIT6
	#define GPO7_TS_RST             BIT7
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

	#define u8GPO_Pin_Status_Mirror ECMEM_U8(OEMRAM7+0xFC)
	#define u8IO_DBG                ECMEM_U8(OEMRAM7+0xFD)
#endif // IO8013_SUPPORT



//*******************************************************************************
//-------------------------------------------------------------------------------
//  STEVEN SET MEMORY FOR BUILD PASS
//-------------------------------------------------------------------------------
//*******************************************************************************

#define nVidia_data				ECMEM_U8(OEMRAM1F+0x00)


#define IO_DebounceCnt		SD_Ptr_uchar_8(OEMRAM1F+0x00)	// 16 bytes
#define IO_STATUS0				ECMEM_U8(OEMRAM1F+0x00)
#define IO_InitOK	BIT0
#define IO_InitFail	BIT1
#define IO_Stop		BIT7
#define IO_KeyRd				ECMEM_U8(OEMRAM1F+0x00)
#define IO_GPDRB				ECMEM_U8(OEMRAM1F+0x00)
#define IO_GPDRC				ECMEM_U8(OEMRAM1F+0x00)
#define IO_IAP_BOOT_STATUS_ON		BIT0
#define IO_MUX_CNTL_BIOS_ON			BIT1
#define IO_EC_BKOFF_EN				BIT2
#define IO_ISP_BOOT_CTRL_ON			BIT3
#define IO_GPDRD				ECMEM_U8(OEMRAM1F+0x00)
#define IO_GPDRE				ECMEM_U8(OEMRAM1F+0x00)
#define IO_TP_LED_ON				BIT0
#define IO_PWM_Output_EN			BIT2
#define IO_PANEL_RESET_ON			BIT3
#define IO_KB_GPO1_ON				BIT4
#define IO_MCU_RESET_ON				BIT5

#define IO_GPDRB_BACKUP			ECMEM_U8(OEMRAM1F+0x00)
#define IO_GPDRC_BACKUP			ECMEM_U8(OEMRAM1F+0x00)
//#define IO_IAP_BOOT_STATUS_ON		BIT0
//#define IO_MUX_CNTL_BIOS_ON		BIT1
//#define IO_EC_BKOFF_EN			BIT2
//#define IO_ISP_BOOT_CTRL_ON		BIT3
#define IO_GPDRD_BACKUP			ECMEM_U8(OEMRAM1F+0x00)
#define IO_GPDRE_BACKUP			ECMEM_U8(OEMRAM1F+0x00)
//#define IO_TP_LED_ON				BIT0
//#define IO_PWM_Output_EN			BIT2
//#define IO_PANEL_RESET_ON			BIT3
//#define IO_KB_GPO1_ON				BIT4
//#define IO_MCU_RESET_ON			BIT5

#define IO_InitFailCnt		ECMEM_U16(OEMRAM1F+0x00)
#define IO_InitDelayCnt		ECMEM_U16(OEMRAM1F+0x00)
#define IO_KeyRdTemp		ECMEM_U16(OEMRAM1F+0x00)


//-----------------------------------------------------------------------------
#endif  //OEM_PRJ_MEMORY_H
/*-----------------------------------------------------------------------------
 * End of OEM_PRJ_MEMORY_H */

