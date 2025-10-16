/*
 * TITLE: OEM_GPIO.H - OEM_GPIO.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */
#ifndef OEM_GPIO_H
#define OEM_GPIO_H

/*----------------------------------------------------------------------------
 * GPIO control
 *---------------------------------------------------------------------------*/

/* #define ALT             	0x00
 * #define INPUT           	0x80
 * #define OUTPUT          	0x40
 * #define PULL_UP         	0x04
 * #define PULL_DW         	0x02
 * #define MaxD            	0x38
 */

#define HighActive      	0x1
#define LowActive       	0x0
#define PushPull			0x0
#define OpenDrain			0x1

//-----------------------------------------------------------------
//  MISC
//-----------------------------------------------------------------
#define Set_SMBUS2ALT           0x01
#define Set_SMBUS2OUTPUT_LOW    0x02

/*-----------------------------------------------------------------------------
 * eSPI Virtual Wire Registers Definition
 *---------------------------------------------------------------------------*/

#define IS_eSPI_SLP_S5_HI()     IS_MASK_SET(VWIDX2, F_IDX2_SLP_S5)
#define IS_eSPI_SLP_S5_LO()     IS_MASK_CLEAR(VWIDX2, F_IDX2_SLP_S5)

#define IS_eSPI_SLP_S4_HI()     IS_MASK_SET(VWIDX2, F_IDX2_SLP_S4)
#define IS_eSPI_SLP_S4_LO()     IS_MASK_CLEAR(VWIDX2, F_IDX2_SLP_S4)

#define IS_eSPI_SLP_S3_HI()     IS_MASK_SET(VWIDX2, F_IDX2_SLP_S3)
#define IS_eSPI_SLP_S3_LO()     IS_MASK_CLEAR(VWIDX2, F_IDX2_SLP_S3)


/*-----------------------------------------------------------------------------
 * Platform GPIO Registers Definition
 *---------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------
 * General Control Register (GCR)
 * BIT7     - GPIOB5 HIGH Follow LPCRST# HIGH-to-LOW
 * BIT6     - WUI7 Enabled
 * BIT5     - WUI6 Enabled
 * BIT[2:1] - [01] LPCRST# in GPIOB7
 *            [10] LPCRST# in GPIOD2
 *            [11] LPCRST# is disabled
 *---------------------------------------------------------------------------*/

#if (ESPI_INTERFACE_SUPPORT)
	#define GCR_INIT            0x04    /* ERST# (aka ESPI_RESET#) */
	#define SUPPORT_VCC_1V8		TRUE	/* For 5570 CX setting. */
#else
	#define GCR_INIT            0x04    /* ERST# (aka PLTRST#_EC or PLTRST# @ GPD2) */
	#define SUPPORT_VCC_1V8		FALSE	/* For 5570 CX setting. */
#endif /* ESPI_INTERFACE_SUPPORT */

/*---------------------------------------------------------------------------*/
/* General Control 2 Register (GCR2)
 * BIT7     - TACH2 Enable (TACH2E)
 * BIT6     - CK32 Out Enable (CK32OE)
 * BIT5     - SMBus Channel 3 Enabled
 *---------------------------------------------------------------------------*/
#ifdef CLOCK_OUT_SUPPORT
	#define GCR2_INIT           0x20
#else
	#define GCR2_INIT           0x00
#endif  /* CLOCK_OUT_SUPPORT */

#ifdef GPIO_VOLT_SEL_SUPPORT
	/* General Control 19 Register (GCR19)
	* GPIO Volt Select , 0 : 3.3V , 1 : 1.8V
	* BIT7     - GPB5 Input Voltage Selection
	* BIT6     - GPB6 Input Voltage Selection
	* BIT5     - GPC1 Input Voltage Selection
	* BIT4     - GPC2 Input Voltage Selection
	* BIT3     - GPC7 Input Voltage Selection
	* BIT2     - GPD0 Input Voltage Selection
	* BIT1     - GPD1 Input Voltage Selection
	* BIT0     - GPD2 Input Voltage Selection
	*/

	#if (ESPI_INTERFACE_SUPPORT)
		// In eSPI mode the LPCRST pin is support 1.8v only
		#define GCR19_INIT          (0x00|GPD0VS|GPD1VS|GPD2VS|GPB6VS)
	#else
		// In LPC mode the LPCRST pin is support 3.3v only
		#define GCR19_INIT          0x00
	#endif /* ESPI_INTERFACE_SUPPORT */

	/* General Control 20 Register (GCR20)
	* GPIO Volt Select , 0 : 3.3V , 1 : 1.8V
	* BIT7     - GPD3 Input Voltage Selection
	* BIT6     - GPD4 Input Voltage Selection
	* BIT5     - GPE0 Input Voltage Selection
	* BIT4     - GPE6 Input Voltage Selection
	* BIT3     - GPE7 Input Voltage Selection
	* BIT2     - GPF2 Input Voltage Selection
	* BIT1     - GPF3 Input Voltage Selection
	* BIT0     - GPF4 Input Voltage Selection
	*/
	#define GCR20_INIT              0x00

	/* General Control 21 Register (GCR21)
	* GPIO Volt Select , 0 : 3.3V , 1 : 1.8V
	* BIT7     - GPF5 Input Voltage Selection
	* BIT6     - GPF6 Input Voltage Selection
	* BIT5     - GPF7 Input Voltage Selection
	* BIT4     - GPG1 Input Voltage Selection
	* BIT3     - GPG6 Input Voltage Selection
	* BIT2     - GPH0 Input Voltage Selection
	* BIT1     - GPH1 Input Voltage Selection
	* BIT0     - GPH2 Input Voltage Selection
	*/
	#define GCR21_INIT              0x00

	/* General Control 22 Register (GCR22)
	* GPIO Volt Select , 0 : 3.3V , 1 : 1.8V
	* BIT7     - VCC Power Domain Select
	* BIT3     - GPA4 Input Voltage Selection
	* BIT2     - GPA5 Input Voltage Selection
	*/

	#if (SUPPORT_VCC_1V8)
		#define GCR22_INIT          (0x00|0x80)
	#else
		#define GCR22_INIT          (0x00|0x00)
	#endif /* SUPPORT_VCC_1V8 */

	/* GPA Voltage Selection Register (GPAVSR)
	* GPIO Volt Select , 0 : 3.3V , 1 : 1.8V
	* BIT7     - GPA7 Input Voltage Selection
	* BIT6     - GPA6 Input Voltage Selection
	* BIT5     - Reserved
	* BIT4     - Reserved
	* BIT3     - GPA3 Input Voltage Selection
	* BIT2     - GPA2 Input Voltage Selection
	* BIT1     - GPA1 Input Voltage Selection
	* BIT0     - GPA0 Input Voltage Selection
	*/
	#define GPAVSR_INIT				0x00

	/* GPB Voltage Selection Register (GPBVSR)
	* GPIO Volt Select , 0 : 3.3V , 1 : 1.8V
	* BIT7     - Reserved
	* BIT6     - Reserved
	* BIT5     - Reserved
	* BIT4     - Reserved
	* BIT3     - Reserved
	* BIT2     - GPB2 Input Voltage Selection
	* BIT1     - Reserved
	* BIT0     - Reserved
	*/
	#define GPBVSR_INIT				(0x00|GPB2VS)

	/* GPC Voltage Selection Register (GPCVSR)
	* GPIO Volt Select , 0 : 3.3V , 1 : 1.8V
	* BIT7     - Reserved
	* BIT6     - GPC6 Input Voltage Selection
	* BIT5     - GPC5 Input Voltage Selection
	* BIT4     - GPC4 Input Voltage Selection
	* BIT3     - GPC3 Input Voltage Selection
	* BIT2     - Reserved
	* BIT1     - Reserved
	* BIT0     - GPC0 Input Voltage Selection
	*/
	#define GPCVSR_INIT				0x00

	/* GPD Voltage Selection Register (GPDVSR)
	* GPIO Volt Select , 0 : 3.3V , 1 : 1.8V
	* BIT7     - GPD7 Input Voltage Selection
	* BIT6     - GPD6 Input Voltage Selection
	* BIT5     - GPD5 Input Voltage Selection
	* BIT4     - Reserved
	* BIT3     - Reserved
	* BIT2     - Reserved
	* BIT1     - Reserved
	* BIT0     - Reserved
	*/
	#define GPDVSR_INIT				0x00

	/* GPE Voltage Selection Register (GPEVSR)
	* GPIO Volt Select , 0 : 3.3V , 1 : 1.8V
	* BIT7     - Reserved
	* BIT6     - Reserved
	* BIT5     - GPE5 Input Voltage Selection
	* BIT4     - Reserved
	* BIT3     - GPE3 Input Voltage Selection
	* BIT2     - GPE2 Input Voltage Selection
	* BIT1     - GPE1 Input Voltage Selection
	* BIT0     - Reserved
	*/
	#define GPEVSR_INIT				(0x00)

	/* GPF Voltage Selection Register (GPFVSR)
	* GPIO Volt Select , 0 : 3.3V , 1 : 1.8V
	* BIT7     - Reserved
	* BIT6     - Reserved
	* BIT5     - Reserved
	* BIT4     - Reserved
	* BIT3     - Reserved
	* BIT2     - Reserved
	* BIT1     - GPF1 Input Voltage Selection
	* BIT0     - GPF0 Input Voltage Selection
	*/
	#define GPFVSR_INIT				0x00

	/* GPG Voltage Selection Register (GPGVSR)
	* GPIO Volt Select , 0 : 3.3V , 1 : 1.8V
	* BIT7     - Reserved
	* BIT6     - Reserved
	* BIT5     - Reserved
	* BIT4     - Reserved
	* BIT3     - Reserved
	* BIT2     - GPG2 Input Voltage Selection
	* BIT1     - Reserved
	* BIT0     - GPG0 Input Voltage Selection
	*/
	#define GPGVSR_INIT				0x00

	/* GPH Voltage Selection Register (GPHVSR)
	* GPIO Volt Select , 0 : 3.3V , 1 : 1.8V
	* BIT7     - GPH7 Input Voltage Selection
	* BIT6     - GPH6 Input Voltage Selection
	* BIT5     - GPH5 Input Voltage Selection
	* BIT4     - GPH4 Input Voltage Selection
	* BIT3     - GPH3 Input Voltage Selection
	* BIT2     - Reserved
	* BIT1     - Reserved
	* BIT0     - Reserved
	*/
	#define GPHVSR_INIT				(0x00|GPH6VS|GPH5VS)

	/* GPI Voltage Selection Register (GPIVSR)
	* GPIO Volt Select , 0 : 3.3V , 1 : 1.8V
	* BIT7     - GPI7 Input Voltage Selection
	* BIT6     - GPI6 Input Voltage Selection
	* BIT5     - GPI5 Input Voltage Selection
	* BIT4     - GPI4 Input Voltage Selection
	* BIT3     - GPI3 Input Voltage Selection
	* BIT2     - GPI2 Input Voltage Selection
	* BIT1     - GPI1 Input Voltage Selection
	* BIT0     - GPI0 Input Voltage Selection
	*/
	#define GPIVSR_INIT				0x00

	/* GPJ Voltage Selection Register (GPJVSR)
	* GPIO Volt Select , 0 : 3.3V , 1 : 1.8V
	* BIT7     - GPJ7 Input Voltage Selection
	* BIT6     - GPJ6 Input Voltage Selection
	* BIT5     - GPJ5 Input Voltage Selection
	* BIT4     - GPJ4 Input Voltage Selection
	* BIT3     - GPJ3 Input Voltage Selection
	* BIT2     - GPJ2 Input Voltage Selection
	* BIT1     - GPJ1 Input Voltage Selection
	* BIT0     - GPJ0 Input Voltage Selection
	*/
	#define GPJVSR_INIT				(0x00)
#endif /* GPIO_VOLT_SEL_SUPPORT */

/*-----------------------------------------------------------------------------
 * GPIO Port A Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPA0(PWR_LED)		GPO			0			0			0
 * GPA1(BAT1_LED)		GPO			0			0			0
 * GPA2(AC_LED)			GPO			0			0			0
 * GPA3(EC_KB_LED_PWM)	PWM			0			0			0
 * GPA4(FAN1_PWM)		PWM			0			0			0
 * GPA5(FAN2_PWM)		PWM			0			0			0
 * GPA6(TOP_SWAP_EC)	GPO			0			0			0
 * GPA7(HDMI_PWR_ON)	GPO			0			0			0
 */

#define PORTA_INIT      0x00            /* PORT DATA			*/
#define GPOTA_INIT		0x00        	/* PORT GPO TYPE		*/

#define PORTA0_CTRL     OUTPUT          /* PWR_LED				*/
#define PORTA1_CTRL     OUTPUT          /* MBATLED0				*/
#define PORTA2_CTRL     OUTPUT          /* AC_LED_ON			*/
#define PORTA3_CTRL     ALT             /* EC_KB_LED_PWM		*/
#define PORTA4_CTRL     ALT             /* FAN1_PWM				*/
#define PORTA5_CTRL     ALT           	/* FAN2_PWM				*/
#define PORTA6_CTRL     OUTPUT         	/* TOP_SWAP_EC (PC Beep)*/
#define PORTA7_CTRL     OUTPUT          /* HDMI_POWER_ON*/

/*-----------------------------------------------------------------------------
 * GPIO Port B Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPB0(N/A)			GPI			0			0			0
 * GPB1(LID_EC#)		GPI			0			0			0
 * GPB2(TS_RST#_EC)		GPO			0			0			0
 * GPB3(NBSWON#_EC)		GPI			0			0			0
 * GPB4(N/A)
 * GPB5(SLP_SUS_ON(RPL))GPI			0			0			0
 * GPB6(H_PROCHOT#_EC)	GPO			0			0			0
 * GPB7(N/A)
 */

#define PORTB_INIT      0x10            /* PORT DATA			*/
#define GPOTB_INIT		0x44            /* PORT GPO TYPE		*/

#define PORTB0_CTRL     INPUT           /* 				*/
#define PORTB1_CTRL     INPUT           /* LID_EC#				*/
#define PORTB2_CTRL     OUTPUT          /* TS_RST#_EC			*/
#define PORTB3_CTRL     INPUT           /* NBSWON1#_EC			*/
//#define PortB4_Ctrl   ALT             /**  XLP_OUT (EC only can contorl this pin as LOW for eLPM purpose, it's don't need to initial)
//                                      /**  NOTE: It cann't be initialized to avoid XLP_OUT drop **/
#if (PROJECT_PLATFORM == ENVY_PTL_DIS) || (PROJECT_PLATFORM == Agusta_PTL_UMA)
	#define PORTB5_CTRL     INPUT           /* RSVD		*/
#else
	#define PORTB5_CTRL     OUTPUT          /* FPR_OS_STATE		*/
#endif
#define PORTB6_CTRL     OUTPUT          /* H_PROCHOT#_EC		*/
//#define PORTB7_CTRL   INPUT           /* N/A (No use on ITE5570/ITE5571/ITE5120/51366)	*/

/*-----------------------------------------------------------------------------
 * GPIO Port C Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPC0(EC_PRIM_EN)		GPO			0			0			0
 * GPC1(MBCLK1)			ALT			0			0			0
 * GPC2(MBDAT1)			ALT			0			0			0
 * GPC3(MY16)			ALT			0			0			0
 * GPC4(TEMP_MBAT)		GPI			0			0			0
 * GPC5(MY17)			ALT			0			0			0
 * GPC6(EC_PWROK)		GPO			0			0			0
 * GPC7(VDDQ_PG)		GPI			0			0			0
 */

#define PORTC_INIT      0x00            /* PORT DATA 			*/
#define GPOTC_INIT		0x00        	/* PORT GPO TYPE 		*/

#define PORTC0_CTRL     OUTPUT          /* EC_PRIM_EN			*/
#define PORTC1_CTRL     OUTPUT          /* CAM_WP#  			*/
#define PORTC2_CTRL     INPUT           /* RSVD (For GPIO Expender/80 Port Debug Card)	*/
#if (PROJECT_PLATFORM == Agusta_PTL_UMA)
	#define PORTC3_CTRL     INPUT             /* RSVD 				*/
#else
	#define PORTC3_CTRL     ALT             /* MY16 				*/
#endif
#define PORTC4_CTRL     INPUT           /* TEMP_MBAT 			*/
#if (PROJECT_PLATFORM == Agusta_PTL_UMA)
	#define PORTC5_CTRL     INPUT             /* RSVD 				*/
#else
	#define PORTC5_CTRL     ALT             /* MY17 				*/
#endif
#define PORTC6_CTRL		OUTPUT          /* EC_PWROK 			*/
#if (PROJECT_PLATFORM == ENVY_PTL_DIS)
	#define PORTC7_CTRL     INPUT           /* DDR_PWR_GOOD 				*/
#else
	#define PORTC7_CTRL     INPUT           /* VDDQ_PG (HWPG)				*/
#endif
/*-----------------------------------------------------------------------------
 * GPIO Port D Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPD0(SLP_S4#)		GPI			0			0			0
 * GPD1(DNBSWON#)		GPO			0			1			1
 * GPD2(ESPI_RESET#)	GPI			0			0			0
 * GPD3(IMVP_PWRGD)		GPI			0			0			0
 * GPD4(EC_ME_UNLOCK)	GPO			0			0			0
 * GPD5(CAPSLED_EC)		GPO			0			0			0
 * GPD6(FAN1_TACH)		ALT			0			0			0
 * GPD7(THRM_ALERT_HW#)	ALT			0			0			0
 */
#define PORTD_INIT      0x80            /* PORT DATA 			*/
#define GPOTD_INIT		0x02            /* PORT GPO TYPE 		*/


#define PORTD0_CTRL     INPUT           /* SUSC#/SLP_S4# (1.8V INPUT)	*/
#define PORTD1_CTRL     INPUT           /* DNBSWON# (1.8V/OD) 	*/
#define PORTD2_CTRL     INPUT           /* ESPI_RESET# (It is necessary to check GCR_Init set to GPD2 if LPC is supported) */
#define PORTD3_CTRL     INPUT           /* IMVP_PWRGD			*/
#define PORTD4_CTRL     OUTPUT          /* EC_ME_UNLOCK			*/
#define PORTD5_CTRL     OUTPUT          /* CAPSLED_EC			*/
#define PORTD6_CTRL     ALT             /* FAN1_TACH			*/
#define PORTD7_CTRL     OUTPUT          /* THRM_ALERT_HW#1 (Ref. Init_HW_VC())	*/

/*-----------------------------------------------------------------------------
 * GPIO Port E Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPE0(MBCLK4)			ALT			0			0			0
 * GPE1(I2C_INT#_EC_PD)	GPI			0			0			0
 * GPE2(VRON_EC)		GPO			0			0			0
 * GPE3(5V_DDR_EN)		GPI			0			0			0
 * GPE4(ACIN)			GPI			0			0			0
 * GPE5(SUSON)			GPO			0			0			0
 * GPE6(5VSTB_RST_EC)	GPO			0			0			0
 * GPE7(MBDATA4)		ALT			0			0			0
 */

#define PORTE_INIT      0x40            /* PORT DATA			*/
#define GPOTE_INIT		0x40            /* PORT GPO TYPE		*/

#if (PROJECT_PLATFORM == ENVY_PTL_DIS)
	#define PORTE0_CTRL     INPUT           /* RSVD	*/
#else
	#define PORTE0_CTRL     ALT             /* MBCLK4  (For LED Driver IC)	*/
#endif
#define PORTE1_CTRL     INPUT           /* I2C_INT#_EC_PD		*/
#define PORTE2_CTRL     OUTPUT          /* VRON_EC				*/
#define PORTE3_CTRL     INPUT           /* TrekkerX_ID					*/
#define PORTE4_CTRL     INPUT           /* ACIN					*/
#define PORTE5_CTRL     OUTPUT          /* SUSON				*/
#define PORTE6_CTRL     INPUT          /* 5VSTB_RST_EC			*/
#if (PROJECT_PLATFORM == ENVY_PTL_DIS)
	#define PORTE7_CTRL     INPUT           /* RSVD	*/
#else
	#define PORTE7_CTRL     ALT             /* MBDATA4 (For LED Driver IC)	*/
#endif
/*-----------------------------------------------------------------------------
 * GPIO Port F Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPF0(EC_HRST)		GPO			0			0			0
 * GPF1(EN_5VDDR_USM)	GPO			0			0			0
 * GPF2(MBCLK)			ALT			0			0			0
 * GPF3(MBDATA)			ALT			0			0			0
 * GPF4(GPU_PROCHOT)	GPO			0			0			0
 * GPF5(GPU_FW_EC)		GPO			0			0			0
 * GPF6(GPUT_CLK)		ALT			0			0			0
 * GPF7(GPUT_DATA)		ALT			0			0			0
 */

#define PORTF_INIT      0x00            /* PORT DATA			*/
#define GPOTF_INIT		0x00            /* PORT GPO TYPE		*/

#define PORTF0_CTRL     OUTPUT          /* EC_HRST				*/
#define PORTF1_CTRL     INPUT           /* 5VSTB_PG				*/
#define PORTF2_CTRL     ALT             /* MBCLK  (For Battery/Charger/CPU VCore/GPU VCore)	*/
#define PORTF3_CTRL     ALT             /* MBDATA (For Battery/Charger/CPU VCore/GPU VCore)	*/
#if (PROJECT_PLATFORM == ENVY_PTL_DIS)
	#define PORTF4_CTRL     INPUT           /* DGPU_PROCHOT_EC#		*/
#else
	#define PORTF4_CTRL     INPUT           /* RSVD //DGPU_PROCHOT_EC#		*/
#endif
#define PORTF5_CTRL     OUTPUT          /* GPU_FW_EC			*/
#define PORTF6_CTRL     ALT             /* GPUT_CLK  (For GPU/IR Sensor/eDP MUX/HDMI Re-driver)	*/
#define PORTF7_CTRL     ALT             /* GPUT_DATA (For GPU/IR Sensor/eDP MUX/HDMI Re-driver)	*/

/*-----------------------------------------------------------------------------
 * GPIO Port G Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPG0( )		GPO			0			0			0
 * GPG1(FN_LOCK_LED_EC)	GPO			0			0			0
 * GPG2(S5_ON)			GPO			0			0			0
 * GPG3(FSCE#)
 * GPG4(FMOSI)
 * GPG5(FMISO)
 * GPG6(RSMRST#)		GPO			0			0			0
 * GPG7(FSCK)
 */

#define PORTG_INIT      0x00            /* PORT DATA			*/
#define GPOTG_INIT		0x00        	/* PORT GPO TYPE		*/

#define PORTG0_CTRL     INPUT          	/* RSVD			*/
#define PORTG1_CTRL     OUTPUT          /* FN_LOCK_LED_EC		*/
#define PORTG2_CTRL     OUTPUT          /* GPG2 				*/
//#define PORTG3_CTRL   INPUT           /* N/A					*/
//#define PORTG4_CTRL   INPUT           /* N/A					*/
//#define PORTG5_CTRL   INPUT           /* N/A					*/
#define PORTG6_CTRL     OUTPUT          /* RSMRST#				*/
//#define PORTG7_CTRL   INPUT           /* N/A					*/

/*-----------------------------------------------------------------------------
 * GPIO Port H Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPH0(NUM_LOCK_LED_E#)GPO			0			0			0
 * GPH1(MBCLK3)			ALT			0			0			0
 * GPH2(MBDAT3)			ALT			0			0			0
 * GPH3(S05V_ON)		GPO			0			0			0
 * GPH4(NC)				GPI			0			0			0
 * GPH5(PCI_SERR#)		GPO			0			0			0
 * GPH6(AC_PRESENT_EC)	GPO			0			0			0
 * GPH7(SSD_PLN#)		GPO			0			0			0
 */

#define PORTH_INIT      0x00            /* PORT DATA			*/
#define GPOTH_INIT		0x20        	/* PORT GPO TYPE		*/

#if (PROJECT_PLATFORM == Agusta_PTL_UMA)
	#define PORTH0_CTRL     INPUT             /* RSVD 				*/
#else
	#define PORTH0_CTRL     OUTPUT          /* NUM_LOCK_LED_EC		*/
#endif
#define PORTH1_CTRL     ALT             /* MBCLK3  (For PD)		*/
#define PORTH2_CTRL     ALT             /* MBDATA3 (For PD)		*/
#define PORTH3_CTRL     OUTPUT          /* 5V_ON 				*/
#if (PROJECT_PLATFORM == ENVY_PTL_DIS)||(PROJECT_PLATFORM == Agusta_PTL_UMA)
	#define PORTH4_CTRL     INPUT           /* RSVD		*/
#else
	#define PORTH4_CTRL     INPUT          	/* PM_PWRDN#_R		*/
#endif
#define PORTH5_CTRL     INPUT           /* PCI_SERR# (1.8V/OD)	*/
#define PORTH6_CTRL     OUTPUT          /* AC_PRESENT_EC (1.8V/PP)	*/
#define PORTH7_CTRL     INPUT           /* SSD_PLN#				*/

/*-----------------------------------------------------------------------------
 * GPIO Port I Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPI0(KB4Z_ID)		GPI			0			0			0
 * GPI1( )				ALT			0			0			0
 * GPI2(ADAPTER_SEL_EC)	ALT			0			0			0
 * GPI3(BAT_I)			ALT			0			0			0
 * GPI4(TM_ADC4)		ALT			0			0			0
 * GPI5(TM_ADC5)		ALT			0			0			0
 * GPI6(TM_ADC6)		ALT			0			0			0
 * GPI7(SYS_I)			ALT			0			0			0
 */


#define PORTI_INIT      0x00            /* PORT DATA			*/
#define GPOTI_INIT		0x00        	/* PORT GPO TYPE		*/

#define PORTI0_CTRL     OUTPUT          /* (ADC0) KB_LED_EN		*/
#define PORTI1_CTRL     ALT             /* (ADC1) EC Board ID 2	*/
#define PORTI2_CTRL     ALT             /* (ADC2) ADAPTER_SEL_EC (aka EC Board ID)	*/
#if (PROJECT_PLATFORM == Agusta_PTL_UMA)
	#define PORTI3_CTRL     ALT         /* (ADC3) BAT_I			*/
#else
	#define PORTI3_CTRL     INPUT       /*  RSVD (ADC3) BAT_I			*/
#endif
#if (PROJECT_PLATFORM == ENVY_PTL_DIS)
	#define PORTI4_CTRL     ALT             /* (ADC4) TM_ADC4 */
#else
	#define PORTI4_CTRL     INPUT           /*  RSVD (ADC4) TM_ADC4 */
#endif
#define PORTI5_CTRL     ALT             /* (ADC5) TM_ADC5		*/
#define PORTI6_CTRL     ALT             /* (ADC6) TM_ADC6		*/
#define PORTI7_CTRL     ALT             /* (ADC7) SYS_I			*/

/*-----------------------------------------------------------------------------
 * GPIO Port J Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPJ0(EC_RTC_RST)		GPO			0			0			0
 * GPJ1(80CLK)			GPO			0			0			0
 * GPJ2(N/A)
 * GPJ3(80DAT)			GPO			0			0			0
 * GPJ4(TP_DISABLE#)	GPO			0			0			0
 * GPJ5(LID_Disable)	GPO			0			1			1
 * GPJ6(FAN2_TACH)		ALT			0			0			0
 * GPJ7(USBPW_ON)		GPO			0			0			0
 */

#define PORTJ_INIT      0x20            /* PORT DATA			*/
#define GPOTJ_INIT		0x10            /* PORT GPO TYPE		*/

#define PORTJ0_CTRL     OUTPUT          /* EC_RTC_RST			*/
#define PORTJ1_CTRL     OUTPUT          /* 80CLK				*/
//#define PORTJ2_CTRL   INPUT           /* V3318 (No use on 51366)	*/
#define PORTJ3_CTRL     OUTPUT          /* 80DAT				*/
#define PORTJ4_CTRL     OUTPUT          /* TP_DISABLE#			*/
#define PORTJ5_CTRL     OUTPUT          /* LID_Disable				*/
#define PORTJ6_CTRL    	ALT             /* FAN2_TACH			*/
#define PORTJ7_CTRL     OUTPUT          /* USBPW_ON				*/

/*-----------------------------------------------------------------------------
 * GPIO Port M Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPM6(HDMI_HPD#_PCH)	GPI			0			0			0
 */

#define PORTM6_CTRL    	INPUT           /* HDMI_HPD#_PCH		*/

#ifdef DEF_NO_INTERNAL_KEY_SCAN_FUNC
	/*-----------------------------------------------------------------------------
	* GPIO Port K Registers define
	*----------------------------------------------------------------------------*/
	/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
	* --------------------------------------------------------------------------
	* GPK0()				GPO			0			0			0
	* GPK1()				GPO			0			0			0
	* GPK2()				GPO			0			0			0
	* GPK3()				GPO			0			0			0
	* GPK4()				GPO			0			0			0
	* GPK5()				GPO			0			0			0
	* GPK6()				GPO			0			0			0
	* GPK7()				GPO			0			0			0
	*/
	#define PORTK_INIT      0x00            /* PORT DATA			*/

	#define PORTK0_CTRL     INPUT+PULL_DW	/* N.C.					*/
	#define PORTK1_CTRL     INPUT+PULL_DW	/* N.C.					*/
	#define PORTK2_CTRL     INPUT+PULL_DW	/* N.C.					*/
	#define PORTK3_CTRL     INPUT+PULL_DW	/* N.C.					*/
	#define PORTK4_CTRL     INPUT+PULL_DW	/* N.C.					*/
	#define PORTK5_CTRL     INPUT+PULL_DW	/* N.C.					*/
	#define PORTK6_CTRL     INPUT+PULL_DW	/* N.C.					*/
	#define PORTK7_CTRL     INPUT+PULL_DW	/* N.C.					*/

	/*-----------------------------------------------------------------------------
	* GPIO Port L Registers define
	*----------------------------------------------------------------------------*/
	/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
	* --------------------------------------------------------------------------
	* GPL0()				GPO			0			0			0
	* GPL1()				GPO			0			0			0
	* GPL2()				GPO			0			0			0
	* GPL3()				GPO			0			0			0
	* GPL4()				GPO			0			0			0
	* GPL5()				GPO			0			0			0
	* GPL6()				GPO			0			0			0
	* GPL7()				GPO			0			0			0
	*/
	#define PORTL_INIT      0x00            /* PORT DATA			*/

	#define PORTL0_CTRL     INPUT+PULL_DW	/* N.C.					*/
	#define PORTL1_CTRL     INPUT+PULL_DW	/* N.C.					*/
	#define PORTL2_CTRL     INPUT+PULL_DW	/* N.C.					*/
	#define PORTL3_CTRL     INPUT+PULL_DW	/* N.C.					*/
	#define PORTL4_CTRL     INPUT+PULL_DW	/* N.C.					*/
	#define PORTL5_CTRL     INPUT+PULL_DW	/* N.C.					*/
	#define PORTL6_CTRL     INPUT+PULL_DW	/* N.C.					*/
	#define PORTL7_CTRL     INPUT+PULL_DW	/* N.C.					*/

	/*-----------------------------------------------------------------------------
	* GPIO Port N Registers define
	*----------------------------------------------------------------------------*/
	/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
	* --------------------------------------------------------------------------
	* GPN0()				GPI			0			0			0
	* GPN1()				GPI			0			0			0
	* GPN2()			 	GPI			0			0			0
	* GPN3()				GPI			0			0			0
	* GPN4()				GPI			0			0			0
	* GPN5()				GPI			0			0			0
	* GPN6()				GPI			0			0			0
	* GPN7()				GPI			0			0			0
	*/
	#define PORTN_INIT      0x00            /* PORT DATA			*/

	#define PORTN0_CTRL     INPUT+PULL_DW	/* N.C.					*/
	#define PORTN1_CTRL     INPUT+PULL_DW	/* N.C.					*/
	#define PORTN2_CTRL     INPUT+PULL_DW	/* N.C.					*/
	#define PORTN3_CTRL     INPUT+PULL_DW	/* N.C.					*/
	#define PORTN4_CTRL     INPUT+PULL_DW	/* N.C.					*/
	#define PORTN5_CTRL     INPUT+PULL_DW	/* N.C.					*/
	//#define PORTN6_CTRL     INPUT+PULL_DW	/* MX6 Keep KBS mode for debug use	*/
	//#define PORTN7_CTRL     INPUT+PULL_DW	/* MX7 Keep KBS mode for debug use	*/
#endif

/*-----------------------------------------------------------------------------
 * GPIO define for Reserved
 *---------------------------------------------------------------------------*/

#define SUSACK_HI()
#define SUSACK_LO()

#define EC_PWR_LATCH_HI()
#define EC_PWR_LATCH_LO()

#define EC_SYS_PWROK_HI()
#define EC_SYS_PWROK_LO()

//------------------------------------------------------------------------------
// S.B.
//------------------------------------------------------------------------------
#if (!VW_SCI_SMI_SUPPORT)
	#define EC_SCI_LO()    		CLEAR_MASK(GPDRD,BIT(3))	/* SIO_EXT_SCI# LO	*/
	#define EC_SCI_HI()         SET_MASK(GPDRD,BIT(3))		/* SIO_EXT_SCI# HI	*/

	#define EC_SMI_LO()			/* SIO_EXT_SMI# LO */
	#define EC_SMI_HI()			/* SIO_EXT_SMI# HI */

	#define KBRST_LO()          /* EC_RCIN# LO	*/
	#define KBRST_HI()          /* EC_RCIN# HI	*/
#endif

#define GATEA20_ON()			/**/
#define GATEA20_OFF()			/**/

#define IS_UMA_SKU()			/* FAN_SEL_EC is LO	*/
#define IS_DIS_SKU()			/* FAN_SEL_EC is HI	*/

//------------------------------------------------------------------------------
// Power sequnce
//------------------------------------------------------------------------------
#define DNBSWON_ON()            GPCRD1=OUTPUT; CLEAR_MASK(GPDRD,BIT(1))     /* DNBSWON#	LO	*/
#define DNBSWON_OFF()           GPCRD1=INPUT                                /* DNBSWON# HI	*/

#define RSMRST_ON()             CLEAR_MASK(GPDRG,BIT(6)) 	/* RSMRST# LO	*/
#define RSMRST_OFF()            SET_MASK(GPDRG,BIT(6))      /* RSMRST# HI	*/
#define RSMRST_CTRL             GPCRG6                      /* RSMRST# GPIO	*/
#define IS_RSMRST_HI()          IS_MASK_SET(GPDRG,BIT(6))   /* RSMRST# is HI 	*/

#define S5_ON()                 SET_MASK(GPDRC,BIT(0)); SET_MASK(u8PowerSeq_Flag, PCH_Power_On);    /* EC_PRIM_EN	*/
#define S5_OFF()                CLEAR_MASK(GPDRC,BIT(0));CLEAR_MASK(u8PowerSeq_Flag, PCH_Power_On);    /* EC_PRIM_EN	*/
#define S5_ON_CTRL              GPCRC0                      /* EC_PRIM_EN GPIO	*/

#define DSW_ON_EN()
#define DSW_ON_DIS()

#define APU_S5_ON()             /* APU_S5_ON HI		*/
#define APU_S5_OFF()            /* APU_S5_ON LO		*/

#define MAINON_ON()             	/* MAINON HI	*/
#define MAINON_OFF()                /* MAINON LO	*/

#define S55V_ON()               //SET_MASK(GPDRJ,BIT(3))      /* 5VS5_ON HI	*/
#define S55V_OFF()              //CLEAR_MASK(GPDRJ,BIT(3))    /* 5VS5_ON LO	*/
#define Read_S55V()             0//IS_MASK_SET(GPDRJ,BIT(3))	/* 5VS5_ON GPIO	*/

#define S05V_ON()               SET_MASK(GPDRH,BIT(3))      /* 5VS0_ON HI	*/
#define S05V_OFF()              CLEAR_MASK(GPDRH,BIT(3))    /* 5VS0_ON LO	*/

#define TPM_S0I3_ON()  			/* TPM_S0I3 LO	*/
#define TPM_S0I3_OFF()         	/* TPM_S0I3 HI	*/

#define EN_5V_DDR_ON()			SET_MASK(GPDRE,BIT(3))		/* 5V_DDR_EN_ON HI	*/
#define EN_5V_DDR_OFF()			CLEAR_MASK(GPDRE,BIT(3))	/* 5V_DDR_EN_ON LO	*/

#define EN_5VDDR_USM_ON()		SET_MASK(GPDRF,BIT(1))		/* EN_5VDDR_USM HI	*/
#define EN_5VDDR_USM_OFF()		CLEAR_MASK(GPDRF,BIT(1))	/* EN_5VDDR_USM LO	*/

#define ACPRESENT_ON()          SET_MASK(GPDRH,BIT(6))      /* AC_PRESENT_EC HI	*/
#define ACPRESENT_OFF()         CLEAR_MASK(GPDRH,BIT(6))    /* AC_PRESENT_EC LO	*/

#if (DEBUG_DISABLE_ALL_PROTECT)
	#define PCH_PROCHOT_ON()    CLEAR_MASK(GPDRB,BIT(6))    /* H_PROCHOT#_EC LO	*/
	#define PCH_PROCHOT_OFF()   CLEAR_MASK(GPDRB,BIT(6))    /* H_PROCHOT#_EC LO	*/
	#define IS_PCH_PROHOT_ON()  0                           /* H_PROCHOT#_EC */
#else
	#define PCH_PROCHOT_ON()    CLEAR_MASK(GPDRB,BIT(6))    /* H_PROCHOT#_EC HI	*/
	#define PCH_PROCHOT_OFF()   SET_MASK(GPDRB,BIT(6))      /* H_PROCHOT#_EC LO	*/
	#define IS_PCH_PROHOT_ON()  IS_MASK_SET(GPDRB,BIT(6))   /* H_PROCHOT#_EC */
#endif

#define SUSON_ON()              SET_MASK(GPDRE,BIT(5))		/* SUSON HI		*/
#define SUSON_OFF()             CLEAR_MASK(GPDRE,BIT(5))    /* SUSON LO		*/

#define VRON_ON()               SET_MASK(GPDRE,BIT(2))		/* VRON HI		*/
#define VRON_OFF()              CLEAR_MASK(GPDRE,BIT(2))    /* VRON LO		*/

#define ECPWROK_ON()            SET_MASK(GPDRC,BIT(6)) 		/* EC_PWROK HI	*/
#define ECPWROK_OFF()           CLEAR_MASK(GPDRC,BIT(6))    /* EC_PWROK LO	*/

#define HDMI_PWR_ON()           SET_MASK(GPDRA,BIT(7)) 		/* HDMI_PWR HI	*/
#define HDMI_PWR_OFF()          CLEAR_MASK(GPDRA,BIT(7))    /* HDMI_PWR LO	*/

#define DPWROK_EC_ON()		/* */
#define DPWROK_EC_OFF()		/* */

#define SLP_SUSON_ON()		/* */
#define SLP_SUSON_OFF()		/* */

#define SSD1_PWR_ON()        	/* SSD1_PWR_ON HI	*/
#define SSD1_PWR_OFF()        	/* SSD1_PWR_ON LO	*/

#define SSD2_PWR_ON()        	/* SSD2_PWR_ON HI	*/
#define SSD2_PWR_OFF()          /* SSD2_PWR_ON LO	*/

#define LAN_RST_ON()            /**/
#define LAN_RST_OFF()           /**/

#define GC6_MS_EN_ON()        	/**/
#define GC6_MS_EN_OFF()         /**/

#define PECI_ON()        	    /**/
#define PECI_OFF()        	    /**/

/*
 * GPPC_R2_EC_R (aka GPIO33, ME functional strap pin)
 */
#define ME_UNLOCK()             SET_MASK(GPDRD,BIT(4))      /* EC_ME_UNLOCK	HI	*/
#define ME_LOCK()               CLEAR_MASK(GPDRD,BIT(4))    /* EC_ME_UNLOCK	LO	*/
#define ME_UNLOCK_PinType       GPCRD4                      /* EC_ME_UNLOCK		*/

/*
 * ACZ_SPKR (aka TopSwap, topswap functional strap pin)
 */
#define TOP_SWAP_ON()           SET_MASK(GPDRA,BIT(6))      /* TOP_SWAP_EC HI	*/
#define TOP_SWAP_OFF()          CLEAR_MASK(GPDRA,BIT(6))    /* TOP_SWAP_EC LO	*/

#define BAT_LOW_LOW()
#define BAT_LOW_HIGH()

#define P_5VSTB_ON()			GPCRE6=INPUT;      			/* 5VSTB_RST_EC */
#define P_5VSTB_OFF()			GPCRE6=OUTPUT; CLEAR_MASK(GPDRE,BIT(6))    /* 5VSTB_RST_EC	*/

#define IS_5VSTB_PG_HI()		 IS_MASK_SET(GPDRF,BIT(1))   /* 5VSTB_PG is HI 	*/

#if (PROJECT_PLATFORM == ENVY_PTL_DIS) || (PROJECT_PLATFORM == Agusta_PTL_UMA)
	#define FPR_OS_STATE_ON()       //SET_MASK(GPDRB,BIT(5))  // FPR_OS_STATE (aka FPR_OS_STATE and PD# of audio)
	#define FPR_OS_STATE_OFF()      //CLEAR_MASK(GPDRB,BIT(5))// FPR_OS_STATE
#else
	#define FPR_OS_STATE_ON()       SET_MASK(GPDRB,BIT(5))  // FPR_OS_STATE (aka FPR_OS_STATE and PD# of audio)
	#define FPR_OS_STATE_OFF()      CLEAR_MASK(GPDRB,BIT(5))// FPR_OS_STATE
#endif

#if (PROJECT_PLATFORM == ENVY_PTL_DIS) || (PROJECT_PLATFORM == Agusta_PTL_UMA)
	#define PM_PWRDN_ON()       	//CLEAR_MASK(GPDRH,BIT(4))
	#define PM_PWRDN_OFF()      	//SET_MASK(GPDRH,BIT(4))
#else
	#define PM_PWRDN_ON()       	GPCRH4=OUTPUT; CLEAR_MASK(GPDRH,BIT(4))
	#define PM_PWRDN_OFF()      	GPCRH4=INPUT;
#endif

//-----------------------------------------------------------------------------
// DGPU
//-----------------------------------------------------------------------------

#if (DEBUG_DISABLE_ALL_PROTECT)
	#define GPU_PROCHOT_ON()    GPCRF4=INPUT                                /* DGPU_PROCHOT_EC# HI	*/
	#define GPU_PROCHOT_OFF()   GPCRF4=INPUT                                /* DGPU_PROCHOT_EC# HI	*/
#else
	#define GPU_PROCHOT_ON()    GPCRF4=OUTPUT; CLEAR_MASK(GPDRF,BIT(4))     /* DGPU_PROCHOT_EC# LO	*/
	#define GPU_PROCHOT_OFF()   GPCRF4=INPUT                                /* DGPU_PROCHOT_EC# HI	*/
#endif

#define GPU_FW_ON()				SET_MASK(GPDRF,BIT(5))      /* GPU_FW_ON HI	*/
#define GPU_FW_OFF()			CLEAR_MASK(GPDRF,BIT(5))    /* GPU_FW_ON LO	*/

//-----------------------------------------------------------------------------
// Define LED control
//-----------------------------------------------------------------------------
#if (PROJECT_PLATFORM == Agusta_PTL_UMA)
	#define NUMLED_ON()				//SET_MASK(GPDRH,BIT(0))
	#define NUMLED_OFF()			//CLEAR_MASK(GPDRH,BIT(0))
#else
	#define NUMLED_ON()				SET_MASK(GPDRH,BIT(0))
	#define NUMLED_OFF()			CLEAR_MASK(GPDRH,BIT(0))
#endif
#if 0
#define LED_BUG(X)			while(X){\
	SET_MASK(GPDRA,BIT(7));	\
	WNCKR = 0x00;           \
	WNCKR = 0x00;           \
	CLEAR_MASK(GPDRA,BIT(7));\
	WNCKR = 0x00;           \
	WNCKR = 0x00;           \
	X--;\
}
#endif

#define CAPLED_ON()             SET_MASK(GPDRD,BIT(5))			/* CAPS_LED_ON		*/
#define CAPLED_OFF()            CLEAR_MASK(GPDRD,BIT(5))		/* CAPS_LED_OFF		*/
#define CAPLED_INVERSE()        INVERSE_MASK(GPDRD,BIT(5))		/* CAPS_LED_INVERSE	*/

#define TP_LED_ON()				/* IO_TP_LED_ON 	*/
#define TP_LED_OFF()			/* IO_TP_LED_OFF 	*/

// For Envy majoy is hotkey, BIOS set reverse and EC change LED
#define FNLK_LED_ON()			SET_MASK(GPDRG,BIT(1))			/* FN_LOCK_LED_ON		*/
#define FNLK_LED_OFF()          CLEAR_MASK(GPDRG,BIT(1))		/* FN_LOCK_LED_OFF		*/

#ifdef SUP_WA_LEARN_DEBUG // For Verify WA Learn mode
	#define LearnLED_Hi()			SET_MASK(GPDRA,BIT(0))
	#define LearnLED_Lo()			CLEAR_MASK(GPDRA,BIT(0))
	#define PWRLED1_ON()            //SET_MASK(GPDRA,BIT(0))    		/* PWR_LED HI		*/
	#define PWRLED1_OFF()           //CLEAR_MASK(GPDRA,BIT(0))    	/* PWR_LED LO		*/
#else
	#define PWRLED1_ON()            SET_MASK(GPDRA,BIT(0))    		/* PWR_LED HI		*/
	#define PWRLED1_OFF()           CLEAR_MASK(GPDRA,BIT(0))    	/* PWR_LED LO		*/
#endif
#define PWRLED1_PWM()           GPCRA0 = ALT; DCR0 = 0x64   	/* PWR_LED DIM ON	*/
#define PWRLED1_GPIO()          GPCRA0 = OUTPUT; DCR0 = 0x00    /* PWR_LED DIM OFF	*/
#define PWRLED_INVERSE()        INVERSE_MASK(GPDRA,BIT(0))  	/* PWR_LED TOGGLE	*/

#define BATLED1_ON()            SET_MASK(GPDRA,BIT(1))       	/* MBATLED0 (Amber) HI */
#define BATLED1_OFF()           CLEAR_MASK(GPDRA,BIT(1))        /* MBATLED0 (Amber) LO	*/

#define AC_LED_ON()             SET_MASK(GPDRA,BIT(2))          /* AC_LED_ON (White) HI	*/
#define AC_LED_OFF()            CLEAR_MASK(GPDRA,BIT(2))        /* AC_LED_ON (White) LO	*/
#define AC_LED_INVERSE()        INVERSE_MASK(GPDRA,BIT(2))  /* AC_LED_ON (White) TOGGLE	*/

#define SystemErrorLED_ON()   	CAPLED_ON()
#define SystemErrorLED_OFF()  	CAPLED_OFF()

#define Read_KB_BL_DET()        0	/* KB_BL_DET# xxoo */

#define	MUTE_LED_CNTL_EC_ON()   /* MUTE_LED_CNTL_EC HI move to APU */
#define	MUTE_LED_CNTL_EC_OFF()  /* MUTE_LED_CNTL_EC LO move to APU */

#define KB_LED_PWR_ON()			SET_MASK(GPDRI,BIT(0))          /* KB_LED_ON ON aka	KB_LED_PWR */
#define KB_LED_PWR_OFF()        CLEAR_MASK(GPDRI,BIT(0))        /* KB_LED_ON OFF aka KB_LED_PWR	*/

//-----------------------------------------------------------------------------
// Define IO control
//-----------------------------------------------------------------------------
#define VOLMUTE_ON()		     		/* VOLMUTE# LO 	*/
#define VOLMUTE_OFF()		            /* VOLMUTE# HI	*/

#define USB_PWR_ON()	     	SET_MASK(GPDRJ,BIT(7))			/* USBPW_ON HI 	*/
#define USB_PWR_OFF()		    CLEAR_MASK(GPDRJ,BIT(7))		/* USBPW_ON LO	*/

#define LAN_POWER_ON()
#define LAN_POWER_OFF()

#ifdef SUP_LID_DISABLE
	#define LID_CONTROL_Close()     //GPCRJ5=OUTPUT; CLEAR_MASK(GPDRJ,BIT(5))     /* LID_Disable LO	*/
	#define LID_CONTROL_Open()      //GPCRJ5=PORTJ5_CTRL                          /* LID_Disable HI	*/

	#define LID_DISABLE_ON()		CLEAR_MASK(GPDRJ,BIT5)
	#define LID_DISABLE_OFF()		SET_MASK(GPDRJ,BIT5)
#else
	#define LID_CONTROL_Close()     GPCRJ5=OUTPUT; CLEAR_MASK(GPDRJ,BIT(5))     /* EMU_LID LO	*/
	#define LID_CONTROL_Open()      GPCRJ5=PORTJ5_CTRL                          /* EMU_LID HI	*/

#endif

#define PCI_SERR_ON()           CLEAR_MASK(GPDRH,BIT(5))     	/* PCI_SERR#	*/
#define PCI_SERR_OFF()          SET_MASK(GPDRH,BIT(5))          /* PCI_SERR#	*/
#define PCI_SERR_Ctrl()         GPCRH5                          /* PCI_SERR#	*/

#define TS_EN_ON()             /* TS_EN_ON HI		*/
#define TS_EN_OFF()            /* TS_EN_OFF LO	*/

#define TS_RST_ON()             CLEAR_MASK(GPDRB,BIT(2))    /* TS_RST_ON LO	*/
#define TS_RST_OFF()            SET_MASK(GPDRB,BIT(2))		/* TS_RST_ON HI		*/

#define TP_DISABLE_ON()			GPCRJ4=OUTPUT; CLEAR_MASK(GPDRJ,BIT(4))		/* TP DISABLE LO	*/
#define TP_DISABLE_OFF()		GPCRJ4=INPUT; SET_MASK(GPDRJ,BIT(4))        /* TP DISABLE HI	*/
#define TP_EN_CTRL				GPCRJ4

#define ShipMode_On()           		/* BATSHHIP HI	*/
#define ShipMode_Off()                  /* BATSHHIP LO	*/

#define Adp150_OUT()
#define Adp150_IN()

#define Barrel_enable()			       /* BARREL_EN HI */
#define Barrel_disable()               /* BARREL_EN LO */

#define PLN_ON_Hi()
#define PLN_ON_Lo()

#define Read_WWAN_DET()         0
#define Read_HDMI_In()          IS_MASK_CLEAR(GPDRM,BIT(6))     /* HDMI_HPD#_PCH*/

#define TYPE_C_AOU_ON()			/**/
#define TYPE_C_AOU_OFF()		/**/

#define PRIVACY_ON()			/**/
#define PRIVACY_OFF()			/**/

#define LTE_POWER_ON()			/**/
#define LTE_POWER_OFF()			/**/

#define OVDD_EN_ON()			/**/
#define OVDD_EN_OFF()			/**/

#define WLAN_POWER_ON()			/**/
#define WLAN_POWER_OFF()		/**/

#define HUB_PWR_ON()			/**/
#define HUB_PWR_OFF()			/**/

#define MRESET_ON()             /**/
#define MRESET_OFF()            /**/

#if (SUPPORT_CAMERA_WP)
	#define CAMERA_WP_ON()		CLEAR_MASK(GPDRC,BIT(1))		/* CAM_WP# LO (Write Protect Enable)	*/
	#define CAMERA_WP_OFF()		SET_MASK(GPDRC,BIT(1))		/* CAM_WP# HI (Write Protect Disable)	*/
#endif

#if (TYPEC_PD_SUPPORT)
	#define IS_PD1_IRQ_ASSERT() IS_MASK_CLEAR(GPDRE,BIT(1)) 	/* PDEC_I2C_IRQ#	*/
	#define IS_PD2_IRQ_ASSERT() 0

	#define PD_RESET_ON_X(x)
	#define PD_RESET_ON()
	#define PD_RESET_OFF()
	#define PD_RESET_CTRL

	#define IS_EC_P1_ON()       1
	#define IS_EC_P2_ON()       0
	#define SET_EC_P1_ENABLE()
	#define SET_EC_P2_ENABLE()
	#define SET_EC_P1_DISABLE()
	#define SET_EC_P2_DISABLE()
#endif

#define RTC_Reset_ON()          SET_MASK(GPDRJ,BIT(0))    		/* EC_RTC_RST HI	*/
#define RTC_Reset_OFF()         CLEAR_MASK(GPDRJ,BIT(0))        /* EC_RTC_RST LO	*/

/**
	+------+--------+-------------
	| CHG  | CHG_HI	|  MODE
	+------+--------+-------------
	|  0   |   0    |  STD
	+------+--------+-------------
	|  0   |   1    |  STD
	+------+--------+-------------
	|  1   |   0    |  1.5A (CDP)
	+------+--------+-------------
	|  1   |   1    |  3.0A (DCP)
	+------+--------+-------------
**/
#define TYPEC_CHG_ON()
#define TYPEC_CHG_OFF()

#define TYPEC_CHG_HI_ON()
#define TYPEC_CHG_HI_OFF()

#define TYPEA_CHG_ON() 	                /* USB_BC_ON HI	*/
#define TYPEA_CHG_OFF()	                /* USB_BC_ON LO	*/

#define TYPEA_CHG_HI_ON()               /* ILIM_SET HI	*/
#define TYPEA_CHG_HI_OFF()              /* ILIM_SET LO	*/

#define USBCTRL2_ON()                   /* USB_CTRL2 HI	*/
#define USBCTRL2_OFF()                  /* USB_CTRL2 LO	*/

#if (HP_FAN_RUN_TIME_CHECK)
	/* TRUE: Dual fan/FALSE: Single fan (Can use GPIO or board ID to select)	*/
	#define IS_SUPPORT_FAN2()	IS_MASK_SET(u8PLATFORM_MISC, dual_fan_active)
#endif

#if HP_PLN_SUPPORT
	#define SSD_PLN_ON()        GPCRH7=OUTPUT; CLEAR_MASK(GPDRH,BIT(7))     /* SSD_PLN	*/
	#define SSD_PLN_OFF()       GPCRH7=INPUT                                /* SSD_PLN	*/
#endif

#if (PMIC_FW_UPDATE_RICHTEK)
	#define RTK_VR_FW_ON()		SET_MASK(GPDRF,BIT(5))			/* unLock	*/
	#define RTK_VR_FW_OFF()		CLEAR_MASK(GPDRF,BIT(5))        /* Lock		*/
#endif

#if (EC_PORT_80H_DEBUG_GPIO)
	#define P80_CLK_HI()		SET_MASK(GPDRJ,BIT(1))			/* 80CLK HI	*/
	#define P80_CLK_LO()        CLEAR_MASK(GPDRJ,BIT(1))        /* 80CLK LO	*/
	#define P80_CLK_Ctrl()      GPCRJ1

	#define P80_DATA_HI()		SET_MASK(GPDRJ,BIT(3))			/* 80DAT HI	*/
	#define P80_DATA_LO()       CLEAR_MASK(GPDRJ,BIT(3))        /* 80DAT LO	*/
	#define P80_DATA_Ctrl()     GPCRJ3
#endif

#if (IO8013_SUPPORT)
	#define Read_IOAlert()            //IO_INT#
	#define IO_RstOn()                // IO_WRST# ; IO_RST.
	#define IO_RstOff()               // IO_WRST# ; IO_RST.

	#define IO_LAN_PWR_ON()
	#define IO_LAN_PWR_OFF()

	#define IO_WLAN_PWR_ON()            /* WLAN_PWR_ON HI	*/
	#define IO_WLAN_PWR_OFF()           /* WLAN_PWR_ON LO	*/


	#define IO_MCU_RST_ON() 		CLEAR_MASK(u8IO_GPIO_Get_Reg1,BIT(5));
	#define IO_MCU_RST_OFF()		SET_MASK(u8IO_GPIO_Get_Reg1,BIT(5));

	#define IO_PANEL_RST_ON()		SET_MASK(u8IO_GPIO_Get_Reg1,BIT(3));
	#define IO_PANEL_RST_OFF()		CLEAR_MASK(u8IO_GPIO_Get_Reg1,BIT(3));

	#define IO_PWM_OUT_ON() 		SET_MASK(u8IO_GPIO_Get_Reg1,BIT(2));
	#define IO_PWM_OUT_OFF()		CLEAR_MASK(u8IO_GPIO_Get_Reg1,BIT(2));

	#define IO_TP_LED_ON()			CLEAR_MASK(u8IO_GPIO_Get_Reg1,BIT(0));
	#define IO_TP_LED_OFF() 		SET_MASK(u8IO_GPIO_Get_Reg1,BIT(0));

#endif

#if (IO830x_SUPPORT)
	#define Read_IOAlert()              /* IO_INT#			*/

	#define IO_RstOn()              GPCRH0=OUTPUT; CLEAR_MASK(GPDRH,BIT(0))     /* IO_RST#	*/
	#define IO_RstOff()             GPCRH0=INPUT                                /* IO_RST#	*/

	/* Group C */
	#define IO_SYSRSTB_ON()         SET_MASK(u8IO_GPDRC,BIT(0))     /* SYSRSTB_R HI		*/
	#define IO_SYSRSTB_OFF()        CLEAR_MASK(u8IO_GPDRC,BIT(0))   /* SYSRSTB_R LO		*/

	#define IO_ULL_EN_ON()          SET_MASK(u8IO_GPDRC,BIT(1))     /* ULL_EN HI		*/
	#define IO_ULL_EN_OFF()         CLEAR_MASK(u8IO_GPDRC,BIT(1))   /* ULL_EN LO		*/

	#define IO_LCD_OD_ON()          SET_MASK(u8IO_GPDRC,BIT(2))     /* LCD_OD HI		*/
	#define IO_LCD_OD_OFF()         CLEAR_MASK(u8IO_GPDRC,BIT(2))   /* LCD_OD LO		*/

	#define IO_EN_PWM_MUX_ON()      SET_MASK(u8IO_GPDRC,BIT(3))     /* EN_PWM_MUX HI	*/
	#define IO_EN_PWM_MUX_OFF()     CLEAR_MASK(u8IO_GPDRC,BIT(3))   /* EN_PWM_MUX LO	*/

	/* Group E */
	#define IO_EC_BKOFF_ON()        SET_MASK(u8IO_GPDRE,BIT(0))     /* EC_BKOFF HI		*/
	#define IO_EC_BKOFF_OFF()       CLEAR_MASK(u8IO_GPDRE,BIT(0))   /* EC_BKOFF LO		*/

	#define IO_MUX_CNTL_BIOS_ON()   SET_MASK(u8IO_GPDRE,BIT(2))     /* MUX_CNTL_EC HI	*/
	#define IO_MUX_CNTL_BIOS_OFF()  CLEAR_MASK(u8IO_GPDRE,BIT(2))   /* MUX_CNTL_EC LO	*/

	#define IO_PANEL_RESET_ON()     CLEAR_MASK(u8IO_GPDRE,BIT(3))   /* PANEL_RESET LO	*/
	#define IO_PANEL_RESET_OFF()    SET_MASK(u8IO_GPDRE,BIT(3))     /* PANEL_RESET OFF	*/

	#define IO_CAPS_LED_ON()        CLEAR_MASK(u8IO_GPDRE,BIT(4))         /* CAPS_LOCK_LED# LO		*/
	#define IO_CAPS_LED_OFF()       SET_MASK(u8IO_GPDRE,BIT(4))           /* CAPS_LOCK_LED# HI		*/
	#define IO_CAPS_LED_INVERSE()   INVERSE_MASK(u8IO_GPDRE,BIT(4))   	/* CAPS_LOCK_LED# TOGGLE	*/
	#define IS_IO_CAPS_LED_ON()     IS_MASK_CLEAR(u8IO_GPDRE,BIT(4))

	#define IO_FNLOCK_LED_ON()
	#define IO_FNLOCK_LED_OFF()

	#define IO_TP_LED_ON()          CLEAR_MASK(u8IO_GPDRE,BIT(5))   /* TPLED# LO		*/
	#define IO_TP_LED_OFF()         SET_MASK(u8IO_GPDRE,BIT(5))     /* TPLED# HI		*/

	#define IO_LAN_PWR_ON()         SET_MASK(u8IO_GPDRE,BIT(6))     /* LAN_POWER HI		*/
	#define IO_LAN_PWR_OFF()        CLEAR_MASK(u8IO_GPDRE,BIT(6))   /* LAN_POWER LO		*/
#endif

//-----------------------------------------------------------------------------
// PWM output
//-----------------------------------------------------------------------------
#define PWM_KB_LED                  DCR3			/* KB_LED_EN# (PWM3)	*/
#define PWM_KB_Lv0                  0	            /* 0%					*/
#define PWM_KB_Lv1                  CTR3           	/* 100%					*/
#define PWM_KB_Lv2                  (CTR3 >> 1)     /* 50%					*/

#define Fan1_PWM                    DCR4            /* FAN1_PWM (PWM4)		*/
#define Fan2_PWM                    DCR5            /* FAN2_PWM (PWM5)		*/
#define Fan1_PWM_TYPE               GPCRA4
#define Fan2_PWM_TYPE               GPCRA5

#if (HP_PC_BEEPSOUND_SUPPORT)
	#define PC_Beep_PWM				DCR6            /* TOP_SWAP_EC (PWM6)	*/
	#define PC_Beep_PWM_Lv1         (CTR3 >> 1)     /* 50%					*/
	#define PC_Beep_PWM_ON(x)		GPCRA6=ALT; PC_Beep_PWM=PC_Beep_PWM_Lv1; PC_Beep_Duration = x;
	#define PC_Beep_PWM_OFF()		GPCRA6=OUTPUT; CLEAR_MASK(GPDRA,BIT(6));
#endif	//HP_PC_BEEPSOUND_SUPPORT

//-----------------------------------------------------------------------------
// DAC output
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// H.W. input
//-----------------------------------------------------------------------------
#define Read_ACIN()             IS_MASK_SET(GPDRE,BIT(4))   /* ACIN (From Charger)	*/
#define Read_Barrel_In()       	0   /* ADP_IN		*/
#define Read_BAT1_In()          IS_MASK_SET(GPDRC,BIT(4))   /* TEMP_MBAT	*/

#define Read_LID()              IS_MASK_CLEAR(GPDRB,BIT(1)) /* LID_EC#		*/
#define Read_S5_ON()    	    IS_MASK_SET(u8PowerSeq_Flag,PCH_Power_On)

#if (ESPI_INTERFACE_SUPPORT)
	#if (PLATFORM_ID == AMD_PLATFORM)
		#define Read_SUSB()     //IS_MASK_SET(GPDRE,BIT3)   	/* SLP_S3#_R (aka SUSB#)	*/
		#define Read_SUSC()     IS_MASK_SET(GPDRD,BIT0)     /* SLP_S5# (aka SUSC#)		*/
	#else
		#define Read_SUSB()     IS_MASK_SET(VWIDX2,F_IDX2_SLP_S3)
		#define Read_SUSC()     IS_MASK_SET(VWIDX2,F_IDX2_SLP_S4)
	#endif
#else
	#define Read_SUSB()         //IS_MASK_SET(GPDRE,BIT3)     /* SLP_S3#_R (aka SUSB#)	*/
	#define Read_SUSC()         IS_MASK_SET(GPDRD,BIT0)     /* SLP_S5# (aka SUSC#)		*/
#endif

#if (ESPI_INTERFACE_SUPPORT)
	#define Read_eSPIRST()      IS_MASK_CLEAR(GPDRD,BIT(2))	/* ERST# (aka ESPI_RESET#)	*/
#else
	#define Read_PLTRST()       IS_MASK_CLEAR(GPDRD,BIT(2))	/* ERST# (aka PLTRST#_EC or PLTRST#)	*/
#endif

#define Read_HWPG()             IS_MASK_SET(GPDRC,BIT(7))   /* HWPG (VDDQ_PG) */
#define Read_1_5PWRGD()         1
#define Read_IMVP_PWRGD()       IS_MASK_SET(GPDRD,BIT(3))   /* IMVP_PWRGD_R */

#define Read_NBSW()             IS_MASK_CLEAR(GPDRB,BIT(3)) /* NBSWON1#		*/

#if (CC_LOGIC_SUPPORT)
	#define Read_ID2()
	#define Read_EXT_SEL()
#endif

#if (CATERR_DETECTION)
	#define Read_Caterr()        /* H_CATERR#_EC */
#endif

#define READ_TP_INT()           0		/* TP_INT to wakeup move to APU 	*/
#ifdef SUP_TREKKER_CHECK_X_7
	#define Read_Trekker_X()        	IS_MASK_SET(GPDRE,BIT(3)) /* Read_Trekker_X		*/
#endif
//------------------------
// For Deep S4, S5 (DSY)
//------------------------
#define Read_SLP_SUS()          0

#define Read_EC_PCIE_WAKE()	    0
//-----------------------------------------------------------------------------
// ADC input
//-----------------------------------------------------------------------------

//------------------------
// For MS mode
//------------------------
#define Read_SLP_S0()           1   /* SLP_S0#	*/

#define Read_SSD_DET()  		1

#define GetCAPLedOn()			IS_MASK_SET(GPDRD,BIT(5))

#if (HP_X360_MODEL)
	#define Read_LID_TABLET()	0
#else
	#define Read_LID_TABLET()	0
#endif
//*****************************************************************************
/*-----------------------------------------------------------------------------
 * Parameter & Label Process Definition
 *---------------------------------------------------------------------------*/
//*****************************************************************************







//*****************************************************************************
/*-----------------------------------------------------------------------------
 * Data Structure Prototype
 *---------------------------------------------------------------------------*/
//*****************************************************************************
typedef struct InitGPIOReg
{
	uchar_8 *reg;
	CBYTE   value;
} sInitGPIOReg;


//*****************************************************************************
/*-----------------------------------------------------------------------------
 * External Calling Prototype
 *---------------------------------------------------------------------------*/
//*****************************************************************************
extern void Hook_SCION(void);
extern void Hook_SCIOFF(void);
extern void Hook_SMION(void);
extern void Hook_SMIOFF(void);
extern void Hook_A20ON(void);
extern void Hook_A20OFF(void);
extern void Hook_KBRSTON(void);
extern void Hook_KBRSTOFF(void);
extern void Hook_NUMLED_ON(void);
extern void Hook_NUMLED_OFF(void);
extern void Hook_CAPLED_ON(void);
extern void Hook_CAPLED_OFF(void);

extern void Init_GPIO(void);
extern void Init_MS_DeepDozeGPIO(void);
extern void EC_MAINON_OFF_GPIO(void);
extern void EC_HWPG_ON_GPIO(void);
extern void CheckHoldPowerButtonReset(void);

#if (IT8300_SUPPORT)
	extern void Init_IT8300_ID0(void);
	extern void Init_IT8300_ID1(void);
#endif /* (IT8300_SUPPORT) */
//*****************************************************************************
#endif  //OEM_GPIO_H
//*****************************************************************************
/* End of OEM_GPIO.H */

