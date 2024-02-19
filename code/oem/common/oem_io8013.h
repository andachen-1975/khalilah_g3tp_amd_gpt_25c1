/*
 * TITLE: OEM_ASM.H - OEM_ASM.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_IO8013_H
#define OEM_IO8013_H

#define IOExtenderAddr      0x40
#define IOExtenderChannel   SMbusCh4

//control Register
#define I2CGPIOCR           0x05    // I2C GPIO Control Register

//Register Map
#define IO_GPIODIR          0x00    // GPIO Direction Register
#define IO_GPIOREVIRER      0x01    // GPIO Reverse Input Register Enable Register
#define IO_GPIOINTER        0x02    // GPIO Interrupt Enable Register
#define IO_GPIOCR           0x03    // GPIO Compare Register
#define IO_GPIOINTSSR       0x04    // GPIO Interrupt Source Selection Register
#define IO_I2CGPIOCR        0x05    // I2C GPIO Control Registr
#define IO_GPIOPUER         0x06    // GPIO Pull-Up Enable Register
#define IO_GPIOINTSR        0x07    // GPIO Interrupt Status Register
#define IO_GPIOINTPVR       0x08    // GPIO Interrupt Pin Value Register
#define IO_GPIOIR           0x09    // GPIO Input Register
#define IO_GPIOSOV          0x0A    // GPIO Set Output Value

#if 0
	//Memory.h
	#if (IO8013_SUPPORT)
		extern XBYTE u8IO_Status0;                  //_at_ OEMRAM11+0x40;
		#define IO_InitOK       BIT0
		#define IO_InitFail     BIT1
		#define IO_Stop         BIT7

		extern XBYTE u8IO_KeyRead;                    //_at_ OEMRAM11+0x41;
		extern XBYTE u8IO_Key_Status2;              //_at_ OEMRAM11+0x42;
		extern XBYTE u8IO_GPIO_Get_Reg0;                //_at_ OEMRAM11+0x43;
		//#define IO_IAP_BOOT_STATUS_ON   BIT0
		//#define IO_ISP_BOOT_CTRL_ON     BIT3

		extern XBYTE u8IO_GPIO_Get_Reg1;                //_at_ OEMRAM11+0x44;
		//#define IO_TP_LED_ON        BIT0
		//#define IO_PWM_OUT_EN    BIT2
		//#define IO_PANEL_RESET_ON   BIT3
		//#define IO_KB_GPO1_ON       BIT4
		//#define IO_MCU_RESET_ON     BIT5

		extern XBYTE IO_GPIOCTrl0Wr;              //_at_ OEMRAM11+0x45;
		//#define IO_IAP_BOOT_STATUS_ON  BIT0
		//#define IO_ISP_BOOT_CTRL_ON    BIT3

		extern XBYTE u8IO_GPIO_Set_Reg1;              //_at_ OEMRAM11+0x46;
		//#define IO_TP_LED_ON          BIT0
		//#define IO_PWM_OUT_EN      BIT2
		//#define IO_PANEL_RESET_ON     BIT3
		//#define IO_KB_GPO1_ON         BIT4
		//#define IO_MCU_RESET_ON       BIT5

		extern XBYTE u8IO_delayTimer0;              //_at_ OEMRAM11+0x47;
		extern XWORD u8IO_delayTimer1;              //_at_ OEMRAM11+0x48;
		extern	XBYTE u8GPI_Pin_Status;             //_at_ OEMRAM11+0x4A;
		#define GPI5_DISABLE_KB	BIT5
		#define GPI0_WWAN_DET	BIT0

		extern	XBYTE u8GPO_Pin_Status;             //_at_ OEMRAM11+0x4B;
		#define GPO7_TS_RST			BIT7
		#define GPO6_TS_OFF			BIT6
		#define GPO4_CAPSLED		BIT4
		#define GPO3_TP_DISABLE		BIT3
		#define GPO2_ISH_PWR_OFF	BIT2
		#define GPO1_WWAN_PWR_OFF	BIT1

		extern	XBYTE u8GPO_Pin_Status_Mirror;      //_at_ OEMRAM11+0x4C;
		extern	XBYTE u8IO_DBG;                     //_at_ OEMRAM11+0x4D;


	#endif // IO8013_SUPPORT

	//gpio.h
	//#if (IO8013_SUPPORT)
	#define Read_IO8013Alert()          IS_MASK_CLEAR(GPDRH,BIT(6))  //IO_INT#

	#define IO_RstOn()                  {GPCRH0 = OUTPUT ;CLEAR_MASK(GPDRH,BIT(0));}  // IO_WRST# ; IO_RST.
	#define IO_RstOff()                 {GPCRH0 = INPUT ;}                            // IO_WRST# ; IO_RST.

	#define IOExtender_LANPwr_On()      SET_MASK(u8IO_GPIO_Get_Reg1,BIT6);
	#define IOExtender_LANPwr_Off()     CLEAR_MASK(u8IO_GPIO_Get_Reg1,BIT6);

	#define IOExtender_McuRst_On()      CLEAR_MASK(u8IO_GPIO_Get_Reg1,BIT5);
	#define IOExtender_McuRst_Off()     SET_MASK(u8IO_GPIO_Get_Reg1,BIT5);

	#define IOExtender_PanelRst_On()    SET_MASK(u8IO_GPIO_Get_Reg1,BIT3);
	#define IOExtender_PanelRst_Off()   CLEAR_MASK(u8IO_GPIO_Get_Reg1,BIT3);

	#define IOExtender_PwmOutputEn_On()     SET_MASK(u8IO_GPIO_Get_Reg1,BIT2);
	#define IOExtender_PwmOutputEn_Off()    CLEAR_MASK(u8IO_GPIO_Get_Reg1,BIT2);

	#define IOExtender_TPLED_On()       CLEAR_MASK(u8IO_GPIO_Get_Reg1,BIT0);
	#define IOExtender_TPLED_Off()      SET_MASK(u8IO_GPIO_Get_Reg1,BIT0);

#endif



/*
   A0 | A1 | A2 | A3 | A4 | A5 | A6 | A7
   Q  |  W |  E |  R | 	A |  S |  D |  F
*/
extern void IOExtender_Service(void);
extern void IOExtender_IntEnable(void);
extern void IOExtender_IntDisable(void);

#endif
