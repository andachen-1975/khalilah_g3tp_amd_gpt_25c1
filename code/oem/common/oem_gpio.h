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
#include "oem_project.h"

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
	* BIT7 	- GPB5 Input Voltage Selection
	* BIT6 	- GPB6 Input Voltage Selection
	* BIT5 	- GPC1 Input Voltage Selection
	* BIT4 	- GPC2 Input Voltage Selection
	* BIT3 	- GPC7 Input Voltage Selection
	* BIT2 	- GPD0 Input Voltage Selection
	* BIT1 	- GPD1 Input Voltage Selection
	* BIT0 	- GPD2 Input Voltage Selection
	*/

	#if (ESPI_INTERFACE_SUPPORT)
		// In eSPI mode the LPCRST pin is support 1.8v only
		#define GCR19_INIT          0x01
	#else
		// In LPC mode the LPCRST pin is support 3.3v only
		#define GCR19_INIT          0x00
	#endif /* ESPI_INTERFACE_SUPPORT */

	/* General Control 20 Register (GCR20)
	* GPIO Volt Select , 0 : 3.3V , 1 : 1.8V
	* BIT7 	- GPD3 Input Voltage Selection
	* BIT6 	- GPD4 Input Voltage Selection
	* BIT5 	- GPE0 Input Voltage Selection
	* BIT4 	- GPE6 Input Voltage Selection
	* BIT3 	- GPE7 Input Voltage Selection
	* BIT2 	- GPF2 Input Voltage Selection
	* BIT1 	- GPF3 Input Voltage Selection
	* BIT0 	- GPF4 Input Voltage Selection
	*/
	#define GCR20_INIT              0x00

	/* General Control 21 Register (GCR21)
	* GPIO Volt Select , 0 : 3.3V , 1 : 1.8V
	* BIT7 	- GPF5 Input Voltage Selection
	* BIT6 	- GPF6 Input Voltage Selection
	* BIT5 	- GPF7 Input Voltage Selection
	* BIT4 	- GPG1 Input Voltage Selection
	* BIT3 	- GPG6 Input Voltage Selection
	* BIT2 	- GPH0 Input Voltage Selection
	* BIT1 	- GPH1 Input Voltage Selection
	* BIT0 	- GPH2 Input Voltage Selection
	*/
	#define GCR21_INIT              0x00

	/* General Control 22 Register (GCR22)
	* GPIO Volt Select , 0 : 3.3V , 1 : 1.8V
	* BIT7 	- VCC Power Domain Select
	* BIT3 	- GPA4 Input Voltage Selection
	* BIT2 	- GPA5 Input Voltage Selection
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
	#define GPBVSR_INIT				0x00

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
	#define GPEVSR_INIT				0x00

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
	#define GPHVSR_INIT				0x00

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
	#define GPJVSR_INIT				0x00
#endif /* GPIO_VOLT_SEL_SUPPORT */

/*-----------------------------------------------------------------------------
 * GPIO Port A Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPA7 CAPSLED#        GPI         0           0			X
 * GPA6 H_PROCHOT#      GPO         0           0			X
 * GPA5 FAN2_PWM        ALT         0           0			X
 * GPA4 FAN1_PWM        ALT         0           0			X
 * GPA3 KBLED_PWM       ALT         0           0			PP
 * GPA2 AC_LED_ON#      GPO         0           0			PP
 * GPA1 MBATLED0#       GPO         0           0			PP
 * GPA0 PWRLED          GPO         0           0			PP
 */

#define PORTA_INIT      0x80            /* PORT DATA */
#define GPOTA_INIT		0x00        	/* PORT GPO TYPE */

#define PORTA0_CTRL     OUTPUT          /* PWR_LED */
#define PORTA1_CTRL     OUTPUT          /* MBATLED0# (Amber) */
#define PORTA2_CTRL     OUTPUT          /* AC_LED_ON# (White) */
#define PORTA3_CTRL     ALT				/* KB_LED_EN# (To use PWM control KBBL level) */
#define PORTA4_CTRL     ALT             /* FAN1_PWM */
#define PORTA5_CTRL     ALT           	/* FAN2_PWM */
#define PORTA6_CTRL     OUTPUT         	/* H_PROCHOT#_EC */
#define PORTA7_CTRL     OUTPUT           /* CAPSLED# */

/*-----------------------------------------------------------------------------
 * GPIO Port B Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPB7 N/A             0           0           0			X
 * GPB6 H_CATERR#_EC    GPI         0           0			PP
 * GPB5 ACZ_SPKR        GPI         0           0			PP
 * GPB4 NC              0           0           0 			PP
 * GPB3 NBSWON1#        GPI         0           0			X
 * GPB2 ADP_EN          GPI         0           0			PP
 * GPB1 LID_EC#         GPI         0           0			X
 * GPB0 PD_ADP_DIS1     GPI         0           0			X
 */

#define PORTB_INIT      0x14            /* PORT DATA */
#define GPOTB_INIT		0x00        	/* PORT GPO TYPE */

#define PORTB0_CTRL     INPUT           /* PD_ADP_DIS1 */
#define PORTB1_CTRL     INPUT           /* LID_EC# */
#define PORTB2_CTRL     INPUT           /* ADP_EN */
/*[GPB2] Setup to GPI or GPO with pull high when adapter-only mode*/
#define PORTB3_CTRL     INPUT           /* NBSWON1# */
/* #define PORTB4_CTRL ALT */
#define PORTB5_CTRL     INPUT           /* ACZ_SPKR_R/GP_C01 (aka TopSwap) */
#define PORTB6_CTRL     INPUT          	/* H_CATERR#_EC */
//#define PortB7_Ctrl   INPUT			/* N/A (No use on ITE5570/ITE5571/ITE5120) */

/*-----------------------------------------------------------------------------
 * GPIO Port C Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPC7 PDEC_I2C_SCL    ALT         0           0			X
 * GPC6 DGPU_PROCHOT#   GPI         0           0			X
 * GPC5 NC              0           0           0			X
 * GPC4 TEMP_MBAT       GPI         0           0 			X
 * GPC3 NC              0           0           0			X
 * GPC2 MDATA1          ALT         0           0			X
 * GPC1 MCLK1           ALT         0           0			X
 * GPC0 PDEC_I2C_IRQ#   GPI         0           0			X
 */

#define PORTC_INIT      0x00            // PORT Data
#define GPOTC_INIT      0x00            /* PORT GPO TYPE */

#define PORTC0_CTRL     INPUT          	// PDEC_I2C_IRQ#
#define PORTC1_CTRL     ALT           	// MCLK1 (GPUT_CLK)
#define PORTC2_CTRL     ALT           	// MDATA1 (CPUT_DATA)
#define PORTC3_CTRL     INPUT+PULL_DW   // NC
#define PORTC4_CTRL     INPUT           // TEMP_MBAT
#define PORTC5_CTRL     INPUT+PULL_DW   // NC
#define PORTC6_CTRL     INPUT     	    // NC
#define PORTC7_CTRL     ALT          	// PDEC_I2C_SCL

/*-----------------------------------------------------------------------------
 * GPIO Port D Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPD7 PCI_SERR#       GPI         0           0			PP
 * GPD6 FAN1SIG         ALT         0           0			PP
 * GPD5 MAINON          GPO         0           0			PP
 * GPD4 ADP_IN          GPI         0           0 			PP
 * GPD3 IMVP_PWRGD      GPI         0           0			PP
 * GPD2 ESPI_RESET#     GPI         0           0			PP
 * GPD1 DNBSWON#        GPI         0           0			OD
 * GPD0 SLP_S4#         GPI         0           0			PP
 */
#define PORTD_INIT      0x00            /* PORT DATA */
#define GPOTD_INIT		0x02        	/* PORT GPO TYPE */

#define PORTD0_CTRL     INPUT           // SLP_S4#_R (aka SUSC#)
#define PORTD1_CTRL     INPUT           // DNBSWON#
#define PORTD2_CTRL     INPUT           // ESPI_RESET# (It is necessary to check GCR_Init set to GPD2 if LPC is supported)
#define PORTD3_CTRL     INPUT           // IMVP_PWRGD
#define PORTD4_CTRL     INPUT          	// ADP_IN
#define PORTD5_CTRL     OUTPUT          // MAINON
#define PORTD6_CTRL     ALT             // FAN1SIG
#define PORTD7_CTRL     INPUT           // PCI_SERR#

/*-----------------------------------------------------------------------------
 * GPIO Port E Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPE7 EC_PWROK        GPO         0           0			PP
 * GPE6 SOUT            GPO         0           0			PP
 * GPE5 SUSON           GPO         0           0			PP
 * GPE4 ACIN            GPI         0           0 			PP
 * GPE3 SLP_S3#         GPI         0           0			PP
 * GPE2 VRON_EC         GPO         0           0			PP
 * GPE1 DPWROK_EC       GPO         0           0			PP
 * GPE0 AC_PRESENT_EC   GPO         0           0			PP
 */

#define PORTE_INIT      0x40            /* PORT DATA */
#define GPOTE_INIT		0x00        	/* PORT GPO TYPE */

#define PORTE0_CTRL     OUTPUT          // AC_PRESENT_EC
#define PORTE1_CTRL     OUTPUT          // DPWROK_EC
#define PORTE2_CTRL     OUTPUT          // VRON_EC
#define PORTE3_CTRL     INPUT           // SLP_S3#_R (aka SUSB#)
#define PORTE4_CTRL     INPUT           // ACIN
#define PORTE5_CTRL     OUTPUT          // SUSON

#if (EC_PORT_80H_DEBUG_GPIO)
	#define PORTE6_CTRL     OUTPUT     		// 80DAT
#else
	#define PORTE6_CTRL     OUTPUT     		// SOUT
#endif

#define PORTE7_CTRL     OUTPUT          // EC_PWROK

/*-----------------------------------------------------------------------------
 * GPIO Port F Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPF7 PDEC_I2C_SDA    ALT         0           0			PP
 * GPF6 EC_PECI_R       GPI         0           0			PP
 * GPF5 SLP_SUS#_EC     GPI         0           0			PP
 * GPF4 NC              0           0           0 			PP
 * GPF3 MBDATA          ALT         0           0			PP
 * GPF2 MBCLK           ALT         0           0			PP
 * GPF1 TPDATA          ALT         0           0			PP
 * GPF0 TPCLK           ALT         0           0			PP
 */

#define PORTF_INIT      0x00            /* PORT Data */
#define GPOTF_INIT		0x00        	/* PORT GPO TYPE */

#define PORTF0_CTRL     ALT             // TPCLK
#define PORTF1_CTRL     ALT             // TPDATA
#define PORTF2_CTRL     ALT          	// MBCLK (for Battery charge/charger ISL95522A)
#define PORTF3_CTRL     ALT           	// MBDATA (for Battery charge/charger ISL95522A)
#define PORTF4_CTRL     INPUT+PULL_DW   // NC
#define PORTF5_CTRL     INPUT           // SLP_SUS#_EC
#define PORTF6_CTRL     INPUT           // EC_PECI_R
#define PORTF7_CTRL     ALT          	// PDEC_I2C_SDA

/*-----------------------------------------------------------------------------
 * GPIO Port G Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPG7 N/A             0           0           0           X (Not support)
 * GPG6 RSMRST#         GPO         0           0           X
 * GPG5 N/A             0           0           0           X
 * GPG4 N/A             0           0           0           X
 * GPG3 N/A             0           0           0           X
 * GPG2 S5_ON           GPO         0           0           X
 * GPG1 GPPC_R2_EC_R    GPI         0           0           X
 * GPG0 VOLMUTE#        GPO         0           0           X
 */

#define PORTG_INIT      0x00            // PORT Data
#define GPOTG_INIT      0x00            /* PORT GPO TYPE */

#define PORTG0_CTRL     OUTPUT          // VOLMUTE#
#define PORTG1_CTRL     INPUT           // GPPC_R2_EC_R (aka GPIO33, ME functional strap pin)
#define PORTG2_CTRL     OUTPUT          // S5_ON
//#define PORTG3_CTRL     INPUT			// N/A (No use on ITE5570/ITE5571/ITE5120)
//#define PORTG4_CTRL     INPUT			// N/A (No use on ITE5570/ITE5571/ITE5120)
//#define PORTG5_CTRL     INPUT			// N/A (No use on ITE5570/ITE5571/ITE5120)
#define PORTG6_CTRL     OUTPUT          // RSMRST#
//#define PORTG7_CTRL     INPUT         // N/A (No use on ITE5570/ITE5571/5120)

/*-----------------------------------------------------------------------------
 * GPIO Port H Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPH7 SLP_S0#         GPI         0           0			PP
 * GPH6 EC_TYPEC_CHG    GPO         0           0			PP
 * GPH5 HWPG            GPI         0           0			PP
 * GPH4 TP_INTH#_L_EC   GPI         0           0 			PP
 * GPH3 80CLK           GPI         0           0			PP
 * GPH2 MBDATA3         ALT         0           0			PP
 * GPH1 MBCLK3          ALT         0           0			PP
 * GPH0 5VS5_ON         GPO         0           0			PP
 */

#define PORTH_INIT      0x00            /* PORT DATA */
#define GPOTH_INIT		0x00        	/* PORT GPO TYPE */

#define PORTH0_CTRL     OUTPUT          // 5VS5_ON
#define PORTH1_CTRL     ALT             // MBCLK3
#define PORTH2_CTRL     ALT 			// MBDATA3
#if (EC_PORT_80H_DEBUG_GPIO)
	#define PORTH3_CTRL     INPUT     		// 80CLK
#else
	#define PORTH3_CTRL		OUTPUT     		// DEBUG : 1ms Toggle
#endif
#define PORTH4_CTRL     INPUT          	// TP_INTH#_L_EC
#define PORTH5_CTRL     INPUT           // HWPG
#define PORTH6_CTRL     INPUT          	// EC_TYPEC_CHG		//51366  SLP_S0
#define PORTH7_CTRL     INPUT           // SLP_S0#

/*-----------------------------------------------------------------------------
 * GPIO Port I Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPI7 SYS_I           ALT         0           0           PP
 * GPI6 THERMISTOR_SHDN ALT         0           0           PP
 * GPI5 THERMISTOR      ALT         0           0           PP
 * GPI4 EC_TYPEC_CHG_HI GPO         0           0           PP
 * GPI3 KB_BL_DET#      GPI         0           0           PP
 * GPI2 ADAPTER_SEL_EC  ALT         0           0           PP
 * GPI1 AD_TYPE         ALT         0           0           PP
 * GPI0 TP_EN           GPI         0           1           PP
 */


#define PORTI_INIT      0x01            // PORT Data
#define GPOTI_INIT      0x00            /* PORT GPO TYPE */

#define PORTI0_CTRL     INPUT    	    // TP_EN
#define PORTI1_CTRL     ALT           	// AD_TYPE (ADC1) (aka Smart Adapter ID)
#define PORTI2_CTRL     ALT				// ADAPTER_SEL_EC/BOARD_ID_EC (ADC2)(aka EC Board ID) set to u8Board_Id
#define PORTI3_CTRL     INPUT           // KB_BL_DET#
#define PORTI4_CTRL     OUTPUT          // EC_TYPEC_CHG_HI		51366
#define PORTI5_CTRL     ALT             // THERMISTOR (ADC5)
#define PORTI6_CTRL     ALT             // THERMISTOR_SHDN (ADC6)
#define PORTI7_CTRL     ALT             // SYS_I (ADC7)

/*-----------------------------------------------------------------------------
 * GPIO Port J Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 * GPJ7 USBPW_ON        GPO         0           0			PP
 * GPJ6 FAN_SEL_EC      GPI         0           0			PP
 * GPJ5 EMU_LID         GPI         0           0			PP
 * GPJ4 THRM_ALERT_HW#1 GPO         0           1 			PP
 * GPJ3 FAN2SIG         ALT         0           0			PP
 * GPJ2 SLP_SUS_ON      GPO         0           0			PP
 * GPJ1 OVDD_EN#        GPO         0           1			PP
 * GPJ0 EC_RTC_RST      GPI         0           0			PP
 */

#define PORTJ_INIT      0x12            /* PORT Data */
#define GPOTJ_INIT		0x00        	/* PORT GPO TYPE */

#define PORTJ0_CTRL     INPUT            // EC_RTC_RST
#define PORTJ1_CTRL     OUTPUT           // OVDD_EN#
#define PORTJ2_CTRL     OUTPUT           // SLP_SUS_ON
#define PORTJ3_CTRL     ALT       	     // FAN2SIG
#define PORTJ4_CTRL     OUTPUT           // THRM_ALERT_HW#1 (Ref. Init_HW_VC())
#define PORTJ5_CTRL     INPUT            // EMU_LID
#define PORTJ6_CTRL    	INPUT + PULL_DW  // FAN_SEL_EC
#define PORTJ7_CTRL     OUTPUT           // USBPW_ON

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
	#define EC_SCI_LO()    		GPCRD3=OUTPUT;CLEAR_MASK(GPDRD,BIT(3))	// SIO_EXT_SCI#
	#define EC_SCI_HI()         GPCRD3=INPUT							// SIO_EXT_SCI#

	#define EC_SMI_LO()														// SIO_EXT_SMI#
	#define EC_SMI_HI()														// SIO_EXT_SMI#

	#define KBRST_LO()          CLEAR_MASK(GPDRB,BIT(6))	// EC_RCIN#
	#define KBRST_HI()          SET_MASK(GPDRB,BIT(6))		// EC_RCIN#
#endif

#define GATEA20_ON()
#define GATEA20_OFF()


//------------------------------------------------------------------------------
// Power sequnce
//------------------------------------------------------------------------------
#define DNBSWON_ON()            GPCRD1=OUTPUT;CLEAR_MASK(GPDRD,BIT(1))	// DNBSWON#
#define DNBSWON_OFF()           GPCRD1=INPUT							// DNBSWON#

#define RSMRST_ON()             CLEAR_MASK(GPDRG,BIT(6))	// RSMRST#
#define RSMRST_OFF()            SET_MASK(GPDRG,BIT(6))		// RSMRST#
#define IS_RSMRST_HI()			IS_MASK_SET(GPDRG,BIT(6))	// RSMRST#

#define RSMRST_CTRL             GPCRG6

#define S5_ON()                 SET_MASK(GPDRG,BIT(2)); SET_MASK(u8PowerSeq_Flag, PCH_Power_On);        // S5_ON
#define S5_OFF()                CLEAR_MASK(GPDRG,BIT(2)); CLEAR_MASK(u8PowerSeq_Flag, PCH_Power_On);    // S5_ON
#define S5_ON_CTRL              GPCRG2

#define DSW_ON_EN()
#define DSW_ON_DIS()

// For AMD chipset only
#define APU_S5_ON()
#define APU_S5_OFF()
#define APU_S5_ON_CTRL


#define TYPE_C_AOU_ON()
#define TYPE_C_AOU_OFF()

#if (TYPEC_PD_TYPE & RTK_PD)
	#define S55V_ON()           SET_MASK(GPDRH,BIT(0)); TYPE_C_AOU_ON(); // 5VS5_ON#
	#define S55V_OFF()          TYPE_C_AOU_OFF(); CLEAR_MASK(GPDRH,BIT(0))	// 5VS5_ON#
#else
	#define S55V_ON()           SET_MASK(GPDRH,BIT(0))		// 5VS5_ON#
	#define S55V_OFF()          CLEAR_MASK(GPDRH,BIT(0))	// 5VS5_ON#
#endif

#define Read_S55V()             IS_MASK_SET(GPDRH,BIT(0))	// 5VS5_ON#
#define S55V_ON_CTRL            GPCRH0

#define OVDD_EN_ON()            GPCRJ1=OUTPUT; CLEAR_MASK(GPDRJ,BIT(1));
#define OVDD_EN_OFF()           GPCRJ1=INPUT

#define PECI_ON()				GPCRF6=ALT
#define PECI_OFF()				GPCRF6=INPUT

#define Adp150_IN()			 //also for USB Power share on
#define Adp150_OUT()


#define ACPRESENT_ON()          SET_MASK(GPDRE,BIT(0))		// AC_PRESENT_EC
#define ACPRESENT_OFF()         CLEAR_MASK(GPDRE,BIT(0))	// AC_PRESENT_EC

#if (DEBUG_DISABLE_ALL_PROTECT)
	#define PCH_PROCHOT_ON()        CLEAR_MASK(GPDRA,BIT(6))// H_PROCHOT#_EC
	#define PCH_PROCHOT_OFF()       CLEAR_MASK(GPDRA,BIT(6))// H_PROCHOT#_EC
#else
	#define PCH_PROCHOT_ON()									// H_PROCHOT#_EC
	#define PCH_PROCHOT_OFF()									// H_PROCHOT#_EC
#endif

#define SUSON_ON()              SET_MASK(GPDRE,BIT(5))	// SUSON
#define SUSON_OFF()             CLEAR_MASK(GPDRE,BIT(5))// SUSON

#define MAINON_ON()             SET_MASK(GPDRD,BIT(5))	// MAINON
#define MAINON_OFF()            CLEAR_MASK(GPDRD,BIT(5))// MAINON

#define VRON_ON()               SET_MASK(GPDRE,BIT(2))	// VRON
#define VRON_OFF()              CLEAR_MASK(GPDRE,BIT(2))// VRON

#define ECPWROK_ON()            SET_MASK(GPDRE,BIT(7))	// EC_PWROK
#define ECPWROK_OFF()           CLEAR_MASK(GPDRE,BIT(7))// EC_PWROK

/*
 * GPPC_R2_EC_R (aka GPIO33, ME functional strap pin)
 */
#define ME_UNLOCK()             SET_MASK(GPDRG,BIT(1))
#define ME_LOCK()               CLEAR_MASK(GPDRG,BIT(1))
#define ME_UNLOCK_PinType       GPCRG1

/*
 * ACZ_SPKR (aka TopSwap, topswap functional strap pin)
 */
#define TOP_SWAP_ON()            GPCRB5=OUTPUT; SET_MASK(GPDRB,BIT(5))
#define TOP_SWAP_OFF()           GPCRB5=INPUT; CLEAR_MASK(GPDRB,BIT(5))





#define BAT_LOW_LOW()
#define BAT_LOW_HIGH()


//-----------------------------------------------------------------------------
// DGPU
//-----------------------------------------------------------------------------

#if (DEBUG_DISABLE_ALL_PROTECT)
	#define GPU_PROCHOT_ON()        //GPCRC6=OUTPUT;SET_MASK(GPDRC,BIT(6));
	#define GPU_PROCHOT_OFF()       //GPCRC6=INPUT;
#else
	#define GPU_PROCHOT_ON()        GPCRC6=OUTPUT;SET_MASK(GPDRC,BIT(6));
	#define GPU_PROCHOT_OFF()       GPCRC6=INPUT;
#endif

//------------------------------------------------
//WWAN
//------------------------------------------------

#define Read_WWAN_DET()         0
#define LTE_POWER_ON()
#define LTE_POWER_OFF()
//-----------------------------------------------------------------------------
// Define LED control
//-----------------------------------------------------------------------------
#define NUMLED_ON()
#define NUMLED_OFF()

#define CAPLED_ON()             GPCRA7 = OUTPUT ; CLEAR_MASK(GPDRA,BIT(7))
#define CAPLED_OFF()            GPCRA7 = OUTPUT ; SET_MASK(GPDRA,BIT(7))
#define CAPLED_INVERSE()        INVERSE_MASK(GPDRA,BIT(7))
#define GetCAPLedOn()			IS_MASK_CLEAR(GPDRA,BIT(7))


#define FNLK_LED_ON()
#define FNLK_LED_OFF()

#define PWRLED1_ON()            SET_MASK(GPDRA,BIT(0))
#define PWRLED1_OFF()           CLEAR_MASK(GPDRA,BIT(0))
#define PWRLED1_PWM()           GPCRA0 = ALT    ; DCR0 = 0x64;
#define PWRLED1_GPIO()          GPCRA0 = OUTPUT ; DCR0 = 0x00;
#define PWRLED_INVERSE()        INVERSE_MASK(GPDRA,BIT(0))

// GPA1 is Amber, GPA2 is white
#define BATLED1_ON()            CLEAR_MASK(GPDRA,BIT(1));     // MBATLED0# (Amber)
#define BATLED1_OFF()           SET_MASK(GPDRA,BIT(1));   	  // MBATLED0# (Amber)

#define BATLED2_ON()
#define BATLED2_OFF()
#define TP_LED_ON()
#define TP_LED_OFF()

#define AC_LED_ON()             CLEAR_MASK(GPDRA,BIT(2))		// AC_LED_ON# (White)
#define AC_LED_OFF()            SET_MASK(GPDRA,BIT(2))		 	// AC_LED_ON# (White)
#define AC_LED_INVERSE()        INVERSE_MASK(GPDRA,BIT(2))		// AC_LED_ON# (White)


#define SystemErrorLED_ON()     CAPLED_ON()
#define SystemErrorLED_OFF()    CAPLED_OFF()


//-----------------------------------------------------------------------------
// Define IO control
//-----------------------------------------------------------------------------

#define VOLMUTE_ON()            CLEAR_MASK(GPDRG,BIT0)	// VOLMUTE#
#define VOLMUTE_OFF()           SET_MASK(GPDRG,BIT0)	// VOLMUTE#

#define LAN_POWER_ON()
#define LAN_POWER_OFF()

#define WLAN_POWER_ON()
#define WLAN_POWER_OFF()

#define LID_CONTROL_Close()     GPCRJ5=OUTPUT; CLEAR_MASK(GPDRJ,BIT(5));// EMU_LID
#define LID_CONTROL_Open()      GPCRJ5=PORTJ5_CTRL;						// EMU_LID

#define Board_ID0_High()        0
#define Board_ID1_High()        0

#define PCI_SERR_ON()       	CLEAR_MASK(GPDRD,BIT(7))// PCI_SERR#
#define PCI_SERR_OFF()      	SET_MASK(GPDRD,BIT(7))	// PCI_SERR#
#define PCI_SERR_Ctrl()     	GPCRD7					// PCI_SERR#

// Reserve for battery ship mode use!!
//#ifdef HP_BAT_SHIP_MODE
#define ShipMode_On()
#define ShipMode_Off()
//#endif

#define TS_EN_ON()
#define TS_EN_OFF()

#define TS_RST_ON()             CLEAR_MASK(GPDRB,BIT(2))		/* EC_TS_RST_ON LOW	*/
#define TS_RST_OFF()            SET_MASK(GPDRB,BIT(2))			/* EC_TS_RST_OFF HI	*/

#define HUB_PWR_ON()	// HUB_PWR (X33 to turn on sensor hub and sensor powewr)
#define HUB_PWR_OFF()	// HUB_PWR (X33 to turn off sensor hub and sensor powewr)


#define LDO3V_OFF_ON()
#define LDO3V_OFF_OFF()
#define IS_LDO3V_LO()
#define LDO3V_PinType

#define RTC_Reset_ON()          GPCRJ0 = OUTPUT; SET_MASK(GPDRJ,BIT0);  // EC_RTC_RST
#define RTC_Reset_OFF()         GPCRJ0 = OUTPUT; CLEAR_MASK(GPDRJ,BIT0);// EC_RTC_RST


#define PCH_PCIE_WAKE_On()
#define PCH_PCIE_WAKE_Off()

#if (CATERR_DETECTION)
	#define Read_Caterr()            IS_MASK_CLEAR(GPDRB,BIT6)	// H_CATERR#_EC
#endif

#define PRIVACY_ON()	//20180320 remove from EC side, add to PCH side //20180322 need check
#define PRIVACY_OFF()


#define MRESET_ON()             // TP_INTH#_EC#
#define MRESET_OFF()            // TP_INTH#_EC#

#define TP_DISABLE_OFF()        GPCRI0=INPUT; SET_MASK(GPDRI,BIT(0));	// TP_EN
#define TP_DISABLE_ON()         GPCRI0=OUTPUT; CLEAR_MASK(GPDRI,BIT(0));// TP_EN
#define TP_EN_CTRL				GPCRI0

// support Barrel + PD adapter
#define ADP_EN_High()        		SET_MASK(GPDRB,BIT(2));		// ADP_EN
#define ADP_EN_Low()         		CLEAR_MASK(GPDRB,BIT(2));	// ADP_EN
#define LDO3V_OFF_High()        	//SET_MASK(GPDRH,BIT(6));		// LDO3V_OFF	51366
#define LDO3V_OFF_Low()         	//CLEAR_MASK(GPDRH,BIT(6));		// LDO3V_OFF	51366

#if (SUPPORT_CAMERA_WP)
	#define CAMERA_WP_ON()			//CLEAR_MASK(GPDRB,BIT(2))		/* CAM_WP# LO (Write Protect Enable)	*/
	#define CAMERA_WP_OFF()			//SET_MASK(GPDRB,BIT(2))		/* CAM_WP# HI (Write Protect Disable)	*/
#endif

#if (EC_PORT_80H_DEBUG_GPIO)
	#define P80_CLK_HI()            SET_MASK(GPDRH,BIT3)	// 80CLK
	#define P80_CLK_LO()            CLEAR_MASK(GPDRH,BIT3)	// 80CLK
	#define P80_CLK_Ctrl()          GPCRH3

	#define P80_DATA_HI()           SET_MASK(GPDRE,BIT6)	// 80DAT
	#define P80_DATA_LO()           CLEAR_MASK(GPDRE,BIT6)	// 80DAT
	#define P80_DATA_Ctrl()         GPCRE6
#endif
//-----------------------------------------------------------------------------
// Debug
//-----------------------------------------------------------------------------
#if (EC_DISABLE_SHUTDOWN)
	//#define Read_ICT_TEST()       IS_MASK_CLEAR(GPDRI,BIT(1))    // Default Input LOW, If input is HI, EC disable all of shutdown protection
#endif

//-----------------------------------------------------------------------------
// PWM output
//-----------------------------------------------------------------------------

#define PWM_KB_LED              DCR3			// KB_LED_EN (@ PWM3) 20180612 add
#define PWM_KB_Lv0              CTR3       		//   0%
#define PWM_KB_Lv1              0	     		// 100%
#define PWM_KB_Lv2              (CTR3 >> 1) 	//  50%

#define Fan1_PWM                DCR4	// FAN1_PWM (@ PWM4)
#define Fan2_PWM                DCR5	// FAN2_PWM (@ PWM5)
#define PWRLED_PWM              DCR0	// PWR_LED (@ PWM0)
#define Prochot_PWM             DCR6	// Prochot_PWM (@ PWM6)
#define Fan1_PWM_TYPE 	       	GPCRA4
#define Fan2_PWM_TYPE 	       	GPCRA5


#if (HP_FAN_RUN_TIME_CHECK)
	#define IS_SUPPORT_FAN2()		TRUE
	/* TURE: Dual fan
	* FALSE: Single fan (Can use GPIO or board ID to select)
	*/
#endif

//-----------------------------------------------------------------------------
// DAC output
//-----------------------------------------------------------------------------
#define Charge_CC
#define Charge_CV

/*
 * H.W. input
 */
/* smart charger AC adapter power OK */
#define Read_ACIN()             IS_MASK_SET(GPDRE,BIT4)		// ACIN
#define Read_LID()              IS_MASK_CLEAR(GPDRB,BIT1)	// LID_EC#

#if (ESPI_INTERFACE_SUPPORT)
	#define Read_SUSB()         	IS_MASK_SET(VWIDX2, F_IDX2_SLP_S3)
	#define Read_SUSC()         	IS_MASK_SET(VWIDX2, F_IDX2_SLP_S4)
#else
	#define Read_SUSB()             IS_MASK_SET(GPDRE,BIT(3))	// SLP_S3#_R (aka SUSB#)
	#define Read_SUSC()             IS_MASK_SET(GPDRD,BIT(0))	// SLP_S4#_R (aka SUSC#)
#endif

#if (ESPI_INTERFACE_SUPPORT)
	#define Read_eSPIRST()			IS_MASK_CLEAR(GPDRD,BIT(2))	// ERST# (aka ESPI_RESET#)
#else
	#define Read_PLTRST()			IS_MASK_CLEAR(GPDRD,BIT(2))	// ERST# (aka PLTRST#_EC or PLTRST#)
#endif

#define Read_HWPG()             IS_MASK_SET(GPDRH,BIT(5))		// HWPG
#define Read_NBSW()             IS_MASK_CLEAR(GPDRB,BIT(3))	// NBSWON1#


#define Read_GATEA20_ON()       1
#define Read_EC_PCIE_WAKE()     1
#define Read_BAT1_In()         IS_MASK_SET(GPDRC,BIT(4))	// TEMP_MBAT


#if (HP_X360_MODEL)
	#define Read_DISABLEKB()        0 // DISABLE_KB (High active)
#endif
#if (CC_LOGIC_SUPPORT)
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
	#define TYPEC_CHG_ON()		SET_MASK(GPDRB, BIT(2))		// EC_TYPE_CHG
	#define TYPEC_CHG_OFF()		CLEAR_MASK(GPDRB, BIT(2))	// EC_TYPE_CHG
	#define TYPEC_CHG_HI_ON()	SET_MASK(GPDRG, BIT(1))		// EC_TYPE_CHG_HI
	#define TYPEC_CHG_HI_OFF()	CLEAR_MASK(GPDRG, BIT(1))	// EC_TYPE_CHG_HI
	/**
	+------+--------+-------------
	| ID2  | EXT_SEL|  MODE
	+------+--------+-------------
	|  0   |   0    |  CC1
	+------+--------+-------------
	|  0   |   1    |  CC2
	+------+--------+-------------
	|  1   |   0    |  Unpluged
	+------+--------+-------------
	|  1   |   1    |  Unpluged
	+------+--------+-------------

	**/
	#define Read_ID2()				IS_MASK_CLEAR(GPDRC, BIT(0))	// ID2
	#define Read_EXT_SEL()			IS_MASK_SET(GPDRF, BIT(4))	// EXT_SEL

#endif

#define Read_Barrel_In()       IS_MASK_SET(GPDRD,BIT(4))
#define Barrel_enable()
#define Barrel_disable()

#define Read_HDMI_In()          0
//  HPD_EVENT, If HDMI in and allow pwoer on whenever LID is closed
//  HPD_EVENT only for EC level detetion

#define Read_1_5PWRGD()         1 							// +1.05V_EXT_PWRGD

#define Read_IMVP_PWRGD()       IS_MASK_SET(GPDRD, BIT(3))	// IMVP_PWRGD_R

#if (EC_ELPM_SUPPORT)
	/*-------------------------------------------------------------------------
	* For eLPM feature
	* Note:
	* There are three sources for eLPM wake
	* (1) LPM_WAKE_EC# (ACIN/ USB et al) @ GPB0
	* (2) LID_SW (LID_EC#) @ GPB1
	* (3) Power button (NBSWON1#)@ GPB3
	* When eLPM is enabled and eLPM source be reached then XLP_OUT (@ GPB4) goes high
	* EC only can set GPB4 as LOW
	*------------------------------------------------------------------------*/
	#define IS_LPM_WAKE_EC_ON()		1 	// LPM_WAKE_EC#
	#define IS_LPM_WAKE_EC_OFF()	1   // LPM_WAKE_EC#

	#define XLP_OUT_ENABLE()			// XLP_OUT
#endif

#define READ_TP_INT()             	IS_MASK_CLEAR(GPDRH,BIT4)		// TP_INTH#
//------------------------
// For vPro feature
//------------------------


//------------------------
// For Deep S4, S5 (DSY)
//------------------------
#define SLP_SUSON_ON()         SET_MASK(GPDRI,BIT(4))//SET_MASK(GPDRJ,BIT(2))			// SLP_SUS_ON			51366
#define SLP_SUSON_OFF()        CLEAR_MASK(GPDRI,BIT(4))	//CLEAR_MASK(GPDRJ,BIT(2))		// SLP_SUS_ON				51366
#define SLP_SUS_ON_CTRL        GPCRI4 //GPCRJ2							// SLP_SUS_ON			51366

#if (ESPI_INTERFACE_SUPPORT)
	#define DPWROK_EC_ON()          SET_MASK(GPDRE,BIT(1))			// DPWROK_EC
	#define DPWROK_EC_OFF()         {CLEAR_MASK(GPDRE,BIT(1)); }	// DPWROK_EC
#else
	#define DPWROK_EC_ON()	    	SET_MASK(GPDRE,BIT(1))			// DPWROK_EC
	#define DPWROK_EC_OFF()     	CLEAR_MASK(GPDRE,BIT(1))		// DPWROK_EC
#endif
#define Read_SLP_SUS()          IS_MASK_CLEAR(GPDRF,BIT(5))			// PCH_SLP_SUS#


//------------------------
// For Connect Standby (CS)
//------------------------
#define Read_SLP_S0()           IS_MASK_SET(GPDRH,BIT(6))	//IS_MASK_SET(GPDRH,BIT(7))		//51366

//------------------------
// For USB Charge Functin
//------------------------

#if (EC_USB_PORT_LOW_ACTIVE)
	#define USB_PWR_ON()           CLEAR_MASK(GPDRJ,BIT(7))	// USBPW_ON
	#define USB_PWR_OFF()           SET_MASK(GPDRJ,BIT(7))		// USBPW_ON
#else
	#define USB_PWR_ON()           SET_MASK(GPDRJ,BIT(7))		// USBPW_ON
	#define USB_PWR_OFF()           CLEAR_MASK(GPDRJ,BIT(7))	// USBPW_ON
#endif

#if (EC_USBD_DYNAMIC_CHARGE)
	#define TYPEA_SEL_HI()			SET_MASK(GPDRI,BIT(2))		// TYPEA_SEL# (aka ILIM_SEL)
	#define TYPEA_SEL_LO()			CLEAR_MASK(GPDRI,BIT(2))	// TYPEA_SEL# (aka ILIM_SEL)
#else
	#define TYPEA_SEL_HI()										// TYPEA_SEL# (aka ILIM_SEL)
	#define TYPEA_SEL_LO()										// TYPEA_SEL# (aka ILIM_SEL)
#endif

#if (EC_USB_PORT_LOW_ACTIVE)
	#define USB_CTRL2_HI()          // USB_CTRL2
	#define USB_CTRL2_LO()          // USB_CTRL2
#else
	#define USB_CTRL2_HI()          // USB_CTRL2
	#define USB_CTRL2_LO()          // USB_CTRL2
#endif


#define BAT_DISABLE_ODL_HI()		// BAT_DISABLE_ODL
#define BAT_DISABLE_ODL_LO()		// BAT_DISABLE_ODL

#if (TYPEC_PD_SUPPORT)
	#define IS_PD1_IRQ_ASSERT()     IS_MASK_CLEAR(GPDRC,BIT(0))	// PDEC_I2C_IRQ#
	#define IS_PD2_IRQ_ASSERT()     IS_MASK_CLEAR(GPDRC,BIT(0))	// PDEC_I2C_IRQ#
	#if (TYPEC_PD_TYPE & TI_PD)
		#define PD_RESET_ON_X(x)        {GPCRF4 = OUTPUT ; SET_MASK(GPDRF,BIT(4));u8PD_Init_Timer = x;}	// EC_HRST
		#define PD_RESET_ON()           {GPCRF4 = OUTPUT ; SET_MASK(GPDRF,BIT(4));u8PD_Init_Timer = 5;}	// EC_HRST
		#define PD_RESET_OFF()          {GPCRF4 = OUTPUT ; CLEAR_MASK(GPDRF,BIT(4));}				// EC_HRST
		#define PD_RESET_CTRL           GPCRF4													// EC_HRST
	#else
		#define PD_RESET_ON_X(x)        // EC_HRST
		#define PD_RESET_ON()           // EC_HRST
		#define PD_RESET_OFF()          // EC_HRST
		#define PD_RESET_CTRL           // EC_HRST

		#define IS_EC_P1_ON()		1
		#define IS_EC_P2_ON()		0
		#define SET_EC_P1_ENABLE()
		#define SET_EC_P2_ENABLE()
		#define SET_EC_P1_DISABLE()
		#define SET_EC_P2_DISABLE()
	#endif
#endif


#define Read_KB_BL_DET()        	IS_MASK_CLEAR(GPDRI,BIT(3))
/*
 * Detect pin is:
 * High -> non backlight module
 * Low  -> support backlight module
 */
#define Read_Is_PD_SEL_EC()			0   	//PD_SEL_EC 1: RTK PD, 0: CC logic



#if (IO8013_SUPPORT)
	#define Read_IOAlert()          IS_MASK_CLEAR(GPDRH,BIT(6))  //IO_INT#
	#define IO_RstOn()              {GPCRH0 = OUTPUT ;CLEAR_MASK(GPDRH,BIT(0));}  // IO_WRST# ; IO_RST.
	#define IO_RstOff()             {GPCRH0 = INPUT ;}							  // IO_WRST# ; IO_RST.

	#define IO_LAN_PWR_ON()
	#define IO_LAN_PWR_OFF()

	#define IO_MCU_RST_ON()      	CLEAR_MASK(u8IO_GPIO_Get_Reg1,BIT(5));
	#define IO_MCU_RST_OFF()     	SET_MASK(u8IO_GPIO_Get_Reg1,BIT(5));

	#define IO_PANEL_RST_ON()    	SET_MASK(u8IO_GPIO_Get_Reg1,BIT(3));
	#define IO_PANEL_RST_OFF()   	CLEAR_MASK(u8IO_GPIO_Get_Reg1,BIT(3));

	#define IO_PWM_OUT_ON()         SET_MASK(u8IO_GPIO_Get_Reg1,BIT(2));
	#define IO_PWM_OUT_OFF()        CLEAR_MASK(u8IO_GPIO_Get_Reg1,BIT(2));

	#define IO_TP_LED_ON()       	CLEAR_MASK(u8IO_GPIO_Get_Reg1,BIT(0));
	#define IO_TP_LED_OFF()      	SET_MASK(u8IO_GPIO_Get_Reg1,BIT(0));

#endif

#if (IO830x_SUPPORT)
	#define Read_IOAlert()          IS_MASK_CLEAR(GPDRB,BIT(0))                 // IO_INT#

	#define IO_RstOn()				GPCRH7=OUTPUT; CLEAR_MASK(GPDRH,BIT(7));	// IO_RST#
	#define IO_RstOff() 			GPCRH7=INPUT;								// IO_RST#

	/* Group C */
	#define IO_SYSRSTB_ON()			SET_MASK(u8IO_GPDRC,BIT(0));
	#define IO_SYSRSTB_OFF() 		CLEAR_MASK(u8IO_GPDRC,BIT(0));

	#define IO_ULL_GPIO1_ON()		SET_MASK(u8IO_GPDRC,BIT(1));
	#define IO_ULL_GPIO1_OFF()		CLEAR_MASK(u8IO_GPDRC,BIT(1));

	#define IO_ULL_GPIO2_ON()		SET_MASK(u8IO_GPDRC,BIT(2));
	#define IO_ULL_GPIO2_OFF()		CLEAR_MASK(u8IO_GPDRC,BIT(2));

	#define IO_ULL_EN_ON()			SET_MASK(u8IO_GPDRC,BIT(3));
	#define IO_ULL_EN_OFF()			CLEAR_MASK(u8IO_GPDRC,BIT(3));

	#define IO_LAN_PWR_ON()			//SET_MASK(u8IO_GPDRC,BIT(4));
	#define IO_LAN_PWR_OFF()		//CLEAR_MASK(u8IO_GPDRC,BIT(4));

	#define IO_USBPW_ON() 			//SET_MASK(u8IO_GPDRC,BIT(5));
	#define IO_USBPW_OFF() 			//CLEAR_MASK(u8IO_GPDRC,BIT(5));

	#define IO_CAPS_LED_ON()		//CLEAR_MASK(u8IO_GPDRC,BIT(6));
	#define IO_CAPS_LED_OFF() 		//SET_MASK(u8IO_GPDRC,BIT(6));
	#define IO_CAPS_LED_INVERSE()	//INVERSE_MASK(u8IO_GPDRC,BIT(6));
	#define IS_IO_CAPS_LED_ON()		//IS_MASK_CLEAR(u8IO_GPDRC,BIT(6));

	/* Group D*/
	#define IO_MUX_CNTL_BIOS_ON()	//SET_MASK(u8IO_GPDRD,BIT(0));
	#define IO_MUX_CNTL_BIOS_OFF()	//CLEAR_MASK(u8IO_GPDRD,BIT(0));

	#define IO_EC_BKOFF_ON() 		//SET_MASK(u8IO_GPDRD,BIT(1));
	#define IO_EC_BKOFF_OFF()		//CLEAR_MASK(u8IO_GPDRD,BIT(1));

	#define IO_PWM_OUTPUT_EN_ON()	//SET_MASK(u8IO_GPDRD,BIT(2));
	#define IO_PWM_OUTPUT_EN_OFF()	//CLEAR_MASK(u8IO_GPDRD,BIT(2));

	#define IO_PANEL_RESET_ON()		//CLEAR_MASK(u8IO_GPDRD,BIT(3));
	#define IO_PANEL_RESET_OFF() 	//SET_MASK(u8IO_GPDRD,BIT(3));

	#define IO_MCU_RESET_ON()		//CLEAR_MASK(u8IO_GPDRD,BIT(4));
	#define IO_MCU_RESET_OFF()		//SET_MASK(u8IO_GPDRD,BIT(4));

	#define IOExtender_KbGpo1_Off() //SET_MASK(u8IO_GPDRE,BIT4);
	#define IOExtender_KbGpo1_On()	//CLEAR_MASK(u8IO_GPDRE,BIT4);

	/* Group E */
	#define IO_TCON_OD_ON()			//SET_MASK(u8IO_GPDRE,BIT(5));
	#define IO_TCON_OD_OFF() 		//CLEAR_MASK(u8IO_GPDRE,BIT(5));

	#define IO_FNLOCK_LED_ON()		CLEAR_MASK(u8IO_GPDRE,BIT(4));
	#define IO_FNLOCK_LED_OFF()		SET_MASK(u8IO_GPDRE,BIT(4));

	#define IO_TP_LED_ON()			CLEAR_MASK(u8IO_GPDRE,BIT(6));
	#define IO_TP_LED_OFF()			SET_MASK(u8IO_GPDRE,BIT(6));

#endif




#if (HP_X360_MODEL)
	#define Read_LID_TABLET()			0
#else
	#define Read_LID_TABLET()			0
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

