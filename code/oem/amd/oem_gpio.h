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
	#define GCR_INIT            0x06    /* ERST# (aka ESPI_RESET#) */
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

#define GCR2_INIT			0x00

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
 */

#define PORTA_INIT      0x00                // PORT DATA
#define GPOTA_INIT      0x00                // PORT GPO TYPE

#define PORTA0_CTRL     OUTPUT              // PWR_LED#
#define PORTA1_CTRL     OUTPUT              // MBATLED0#
#define PORTA2_CTRL     OUTPUT              // AC_LED_ON#
#define PORTA3_CTRL     ALT                 // KB_LED_EN#
#define PORTA4_CTRL     ALT                 // FAN1_PWM
#define PORTA5_CTRL     INPUT+PULL_DW       // FAN2_PWM (N.C)
#define PORTA6_CTRL     OUTPUT              // H_PROCHOT#_EC
#define PORTA7_CTRL     INPUT               // CAPSLED#

/*-----------------------------------------------------------------------------
 * GPIO Port B Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 */

#define PORTB_INIT      0x00                // PORT DATA
#define GPOTB_INIT      0x00                // PORT GPO TYPE

#define PORTB0_CTRL     INPUT               // (N.C)GPB0
#define PORTB1_CTRL     INPUT               // LID_EC#
#define PORTB2_CTRL     OUTPUT              // EC_TYPEC_CHG
#define PORTB3_CTRL     INPUT               // NBSWON1#
//#define PortB4_Ctrl   ALT                 /**  XLP_OUT (EC only can contorl this pin as LOW for eLPM purpose, it's don't need to initial)
//                                          /**  NOTE: It cann't be initialized to avoid XLP_OUT drop **/
#define PORTB5_CTRL     INPUT               // BAT_DISABLE_ODL  // modify
#define PORTB6_CTRL     INPUT               // (N.C)EC_RCIN#
//#define PortB7_Ctrl   INPUT               // N/A (No use on ITE5570/ITE5571/ITE5120)

/*-----------------------------------------------------------------------------
 * GPIO Port C Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 */

#define PORTC_INIT      0x00                // PORT Data
#define GPOTC_INIT      0x00                // PORT GPO TYPE

#define PORTC0_CTRL     INPUT               // ID2 (non PD)/PDEC_I2EC_IRQ# (PD)
#define PORTC1_CTRL     ALT                 // MCLK1  (for AMD APU thermal sensor and 80 port debug card)
#define PORTC2_CTRL     ALT                 // MDATA1 (for AMD APU thermal sensor and 80 port debug card)
#define PORTC3_CTRL     ALT                 // MY16
#define PORTC4_CTRL     INPUT               // TEMP_MBAT
#define PORTC5_CTRL     ALT                 // MY17
#define PORTC6_CTRL     INPUT               // KB_BL_DET#
#define PORTC7_CTRL     OUTPUT              // BATSHIP

/*-----------------------------------------------------------------------------
 * GPIO Port D Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 */

#define PORTD_INIT      0x00                // PORT DATA
#define GPOTD_INIT      0x02                // PORT GPO TYPE

#define PORTD0_CTRL     INPUT               // SUSC#/SLP_S5#
#define PORTD1_CTRL     INPUT               // DNBSWON#
#define PORTD2_CTRL     INPUT               // EC_ERST#/LPC_RST#
#define PORTD3_CTRL     INPUT               // SIO_EXT_SCI#
#define PORTD4_CTRL     OUTPUT              // GPU_FW_EC
#define PORTD5_CTRL     OUTPUT              // MAINON
#define PORTD6_CTRL     ALT                 // FAN1SIG
#define PORTD7_CTRL     INPUT               // PCI_SERR#

/*-----------------------------------------------------------------------------
 * GPIO Port E Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 */

#define PORTE_INIT      0x00                // PORT DATA
#define GPOTE_INIT      0x00                // PORT GPO TYPE

#define PORTE0_CTRL     INPUT+PULL_DW       // AC_PRESENT_EC
#define PORTE1_CTRL     OUTPUT              // APU_S5_ON
#define PORTE2_CTRL     OUTPUT              // VRON
#define PORTE3_CTRL     INPUT               // SLP_S3#
#define PORTE4_CTRL     INPUT               // ACIN
#define PORTE5_CTRL     OUTPUT              // SUSON
#define PORTE6_CTRL     OUTPUT              // MBATLED0#_TPC
#define PORTE7_CTRL     OUTPUT              // EC_PWROK

/*-----------------------------------------------------------------------------
 * GPIO Port F Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 */

#define PORTF_INIT      0x00                // PORT Data
#define GPOTF_INIT      0x00                // PORT GPO TYPE

#define PORTF0_CTRL     ALT                 // TPCLK
#define PORTF1_CTRL     ALT                 // TPDATA
#define PORTF2_CTRL     ALT                 // MBCLK
#define PORTF3_CTRL     ALT                 // MBDATA
#define PORTF4_CTRL     INPUT               // EXT_SEL (non PD)/ADP_IN (PD)
#define PORTF5_CTRL     OUTPUT              // TS_ON
#define PORTF6_CTRL     OUTPUT              // SSD_PW
#define PORTF7_CTRL     OUTPUT              // 5VS5_ON

/*-----------------------------------------------------------------------------
 * GPIO Port G Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 */

#define PORTG_INIT      0x00                // PORT Data
#define GPOTG_INIT      0x00                // PORT GPO TYPE

#define PORTG0_CTRL     OUTPUT              // VOLMUTE#
#define PORTG1_CTRL     OUTPUT              // WLAN_PW
#define PORTG2_CTRL     OUTPUT              // S5_ON
//#define PortG3_Ctrl   INPUT               // N/A (No use on ITE5570/ITE5571/ITE5120)
//#define PortG4_Ctrl   INPUT               // N/A (No use on ITE5570/ITE5571/ITE5120)
//#define PortG5_Ctrl   INPUT               // N/A (No use on ITE5570/ITE5571/ITE5120)
#define PORTG6_CTRL	    OUTPUT			    // RSMRST#
//#define PortG7_Ctrl   INPUT               // N/A (No use on ITE5570/ITE5571/ITE5120)

/*-----------------------------------------------------------------------------
 * GPIO Port H Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 */

#define PORTH_INIT      0x80                // PORT DATA
#define GPOTH_INIT      0x00                // PORT GPO TYPE

#define PORTH0_CTRL     ALT                 // CLKRUN#
#define PORTH1_CTRL     ALT                 // N.C (non PD)/PDEC_I2C_SCL (PD)
#define PORTH2_CTRL     ALT                 // N.C (non PD)/PDEC_I2C_SDA (PD)
#define PORTH3_CTRL     OUTPUT              // AC_LED_ON#_TDC
#define PORTH4_CTRL     INPUT               // TP_INTH#_EC
#define PORTH5_CTRL     INPUT               // HWPG
#define PORTH6_CTRL     INPUT               // ADP_EN
#define PORTH7_CTRL     OUTPUT              // WLAN_RST#

/*-----------------------------------------------------------------------------
 * GPIO Port I Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 */

#define PORTI_INIT      0x00                // PORT Data
#define GPOTI_INIT      0x00                // PORT GPO TYPE

#define PORTI0_CTRL     OUTPUT              // TP_EN
#define PORTI1_CTRL     ALT                 // AD_TYPE
#define PORTI2_CTRL     ALT                 // ADAPTER_SEL_EC
#define PORTI3_CTRL     ALT                 // BAT_I
#define PORTI4_CTRL     ALT                 // THERMISTOR_Ambient   (ADC4)
#define PORTI5_CTRL     ALT                 // THERMISTOR           (ADC5)
#define PORTI6_CTRL     ALT                 // THERMISTOR_SHDN      (ADC6)
#define PORTI7_CTRL     ALT                 // SYS_I

/*-----------------------------------------------------------------------------
 * GPIO Port J Registers define
 *----------------------------------------------------------------------------*/
/* Name Function        GPIO        PU/PD       DATA(GPO)	PP/OD(GPO)
 * --------------------------------------------------------------------------
 */

#define PORTJ_INIT      0x12                // PORT Data
#define GPOTJ_INIT      0x00                // PORT GPO TYPE

#define PORTJ0_CTRL     OUTPUT              // EC_RTC_RST
#define PORTJ1_CTRL     OUTPUT+PULL_UP      // MUTE_LED_CNTL_EC
#define PORTJ2_CTRL     OUTPUT              // EC_TYPEC_CHG_HI
#if SSD_PowerLostNotify_Support
	#define PORTJ3_CTRL	INPUT               // SSD_PLN#
#else
	#define PORTJ3_CTRL INPUT+PULL_DW       // (N.C) FAN2SIG#
#endif
#define PORTJ4_CTRL     OUTPUT              // THRM_ALERT_HW#1 (Ref. Init_HW_VC())
#define PORTJ5_CTRL     INPUT               // EMU_LID
#define PORTJ6_CTRL     INPUT               // FAN_SEL_EC
#define PORTJ7_CTRL     OUTPUT              // USBPW_ON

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
	#define EC_SCI_LO()    		GPCRD3 = OUTPUT; CLEAR_MASK(GPDRD,BIT(3))	// SIO_EXT_SCI#
	#define EC_SCI_HI()         GPCRD3 = INPUT								// SIO_EXT_SCI#

	#define EC_SMI_LO()														// SIO_EXT_SMI#
	#define EC_SMI_HI()														// SIO_EXT_SMI#

	#define KBRST_LO()          CLEAR_MASK(GPDRB,BIT(6))		// EC_RCIN#
	#define KBRST_HI()          SET_MASK(GPDRB,BIT(6))			// EC_RCIN#
#endif

#define GATEA20_ON()
#define GATEA20_OFF()

#define IS_UMA_SKU()			IS_MASK_SET(GPDRJ,BIT(6))		// FAN_SEL_EC
#define IS_DIS_SKU()			IS_MASK_CLEAR(GPDRJ,BIT(6))		// FAN_SEL_EC

//------------------------------------------------------------------------------
// Power sequnce
//------------------------------------------------------------------------------
#define DNBSWON_ON()            GPCRD1 = OUTPUT; CLEAR_MASK(GPDRD,BIT(1))   // DNBSWON#
#define DNBSWON_OFF()           GPCRD1 = INPUT                              // DNBSWON#

#define RSMRST_ON()             CLEAR_MASK(GPDRG,BIT(6))                    // RSMRST#
#define RSMRST_OFF()            SET_MASK(GPDRG,BIT(6))                      // RSMRST#
#define RSMRST_CTRL             GPCRG6                                      // RSMRST#
#define IS_RSMRST_HI()          IS_MASK_SET(GPDRG,BIT(6))                   // RSMRST#

#define S5_ON()                 SET_MASK(GPDRG,BIT(2));      	// S5_ON
#define S5_OFF()                CLEAR_MASK(GPDRG,BIT(2));   	// S5_ON
#define S5_ON_CTRL              GPCRG2                                                              // S5_ON

#define APU_S5_ON()             SET_MASK(GPDRE,BIT(1));                     // APU_S5_ON
#define APU_S5_OFF()            CLEAR_MASK(GPDRE,BIT(1));                   // APU_S5_ON

#define MAINON_ON()             SET_MASK(GPDRD,BIT(5))                      // MAINON
#define MAINON_OFF()            CLEAR_MASK(GPDRD,BIT(5))                    // MAINON

#define S55V_ON()               SET_MASK(GPDRF,BIT(7))                      // 5VS5_ON
#define S55V_OFF()              CLEAR_MASK(GPDRF,BIT(7))                    // 5VS5_ON
#define TPM_S0I3_ON()  			/* TPM_S0I3 LO	*/
#define TPM_S0I3_OFF()         	/* TPM_S0I3 HI	*/

#define EN_5VDDR_USM_ON()		/* EN_5VDDR_USM HI	*/
#define EN_5VDDR_USM_OFF()		/* EN_5VDDR_USM LO	*/

#define USB_Chrg5V_On()
#define USB_Chrg5V_Off()

#define ACPRESENT_ON()          SET_MASK(GPDRE,BIT(0))                      // AC_PRESENT_EC
#define ACPRESENT_OFF()         CLEAR_MASK(GPDRE,BIT(0))                    // AC_PRESENT_EC

#define PCH_PROCHOT_ON()
#define PCH_PROCHOT_OFF()
#define PCH_PROCHOT_ON_SC()     SET_MASK(GPDRA,BIT(6))	    // H_PROCHOT#_EC for small core CPU
#define PCH_PROCHOT_OFF_SC()    CLEAR_MASK(GPDRA,BIT(6))	// H_PROCHOT#_EC for small core CPU

#define SUSON_ON()              SET_MASK(GPDRE,BIT(5))                      // SUSON
#define SUSON_OFF()             CLEAR_MASK(GPDRE,BIT(5))                    // SUSON

#define VRON_ON()               SET_MASK(GPDRE,BIT(2))                      // VRON
#define VRON_OFF()              CLEAR_MASK(GPDRE,BIT(2))                    // VRON

#define ECPWROK_ON()            SET_MASK(GPDRE,BIT(7))                      // ECPWROK
#define ECPWROK_OFF()           CLEAR_MASK(GPDRE,BIT(7))                    // ECPWROK

#define DPWROK_EC_ON()
#define DPWROK_EC_OFF()

#define HDMI_PWR_ON()           /* HDMI_PWR HI	*/
#define HDMI_PWR_OFF()          /* HDMI_PWR LO	*/

#define SLP_SUSON_ON()
#define SLP_SUSON_OFF()

#define SSD1_PWR_ON()        		SET_MASK(GPDRF,BIT(6))                      // SSD_PW
#define SSD1_PWR_OFF()        		CLEAR_MASK(GPDRF,BIT(6))                    // SSD_PW

#define SSD2_PWR_ON()        	  	// SSD_PW
#define SSD2_PWR_OFF()             // SSD_PW

#define WLAN_PW_ON()            SET_MASK(GPDRG,BIT(1))                      // WLAN_PW
#define WLAN_PW_OFF()           CLEAR_MASK(GPDRG,BIT(1))                    // WLAN_PW
#define GC6_MS_EN_ON()
#define GC6_MS_EN_OFF()

//-----------------------------------------------------------------------------
// DGPU
//-----------------------------------------------------------------------------
#define GPU_PROCHOT_ON()
#define GPU_PROCHOT_OFF()

//-----------------------------------------------------------------------------
// Define LED control
//-----------------------------------------------------------------------------
#define NUMLED_ON()
#define NUMLED_OFF()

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


#define CAPLED_ON()             GPCRA7 = OUTPUT; CLEAR_MASK(GPDRA,BIT(7))   // CAPSLED#
#define CAPLED_OFF()            GPCRA7 = OUTPUT; SET_MASK(GPDRA,BIT(7))     // CAPSLED#
#define CAPLED_INVERSE()        INVERSE_REG(GPDRA,BIT(7))                   // CAPSLED#

#define PWRLED1_ON()            SET_MASK(GPDRA,BIT(0))                      // PWR_LED#
#define PWRLED1_OFF()           CLEAR_MASK(GPDRA,BIT(0))                    // PWR_LED#
#define PWRLED1_PWM()           GPCRA0 = ALT; DCR0 = 0x64                   // PWR_LED#
#define PWRLED1_GPIO()          GPCRA0 = OUTPUT; DCR0 = 0x00                // PWR_LED#
#define PWRLED_INVERSE()        INVERSE_REG(GPDRA,BIT(0))                   // PWR_LED#

#define BATLED1_ON()            SET_MASK(GPDRA,BIT(1))                      // MBATLED0# (Amber)
#define BATLED1_OFF()           CLEAR_MASK(GPDRA,BIT(1))                    // MBATLED0# (Amber)

#define AC_LED_ON()             SET_MASK(GPDRA,BIT(2))                      // AC_LED_ON# (White)
#define AC_LED_OFF()            CLEAR_MASK(GPDRA,BIT(2))                    // AC_LED_ON# (White)
#define AC_LED_INVERSE()        INVERSE_REG(GPDRA,BIT(2))                   // AC_LED_ON# (White)

#define SystemErrorLED_ON()   	CAPLED_ON()
#define SystemErrorLED_OFF()  	CAPLED_OFF()

#define Read_KB_BL_DET()        IS_MASK_CLEAR(GPDRC,BIT(6))                 // KB_BL_DET#

#define	MUTE_LED_CNTL_EC_ON()   SET_MASK(GPDRJ,BIT(1))                      // MUTE_LED_CNTL_EC
#define	MUTE_LED_CNTL_EC_OFF()  CLEAR_MASK(GPDRJ,BIT(1))                    // MUTE_LED_CNTL_EC
//-----------------------------------------------------------------------------
// Define IO control
//-----------------------------------------------------------------------------
#define VOLMUTE_ON()		    CLEAR_MASK(GPDRG,BIT(0));                   // VOLMUTE#
#define VOLMUTE_OFF()		    SET_MASK(GPDRG,BIT(0))                      // VOLMUTE#

#define USB_PWR_ON()	     	SET_MASK(GPDRJ,BIT(7));	        			// USBPW_ON
#define USB_PWR_OFF()		    CLEAR_MASK(GPDRJ,BIT(7));					// USBPW_ON

#define LAN_POWER_ON()
#define LAN_POWER_OFF()

#define LID_CONTROL_Close()     GPCRJ5=OUTPUT; CLEAR_MASK(GPDRJ,BIT(5))     // EMU_LID
#define LID_CONTROL_Open()      GPCRJ5=PORTJ5_CTRL                          // EMU_LID
#define IS_BackLight_On()       IS_MASK_SET(GPDRJ,BIT(5))                   // EMU_LID

#define PCI_SERR_ON()           GPCRD7=OUTPUT; CLEAR_MASK(GPDRD,BIT(7))     // PCI_SERR#
#define PCI_SERR_OFF()          GPCRD7=INPUT;                               // PCI_SERR#
#define PCI_SERR_Ctrl()         GPCRD7                                      // PCI_SERR#

#define TS_PWR_ON()              SET_MASK(GPDRF,BIT(5))                      // TS_ON
#define TS_PWR_OFF()             CLEAR_MASK(GPDRF,BIT(5))                    // TS_ON

#define TP_LED_OFF()
#define TP_LED_ON()

#define TP_DISABLE_OFF()
#define TP_DISABLE_ON()

#define ShipMode_On()           SET_MASK(GPDRC,BIT(7))                      // BATSHHIP
#define ShipMode_Off()          CLEAR_MASK(GPDRC,BIT(7))                    // BATSHHIP

#define Adp150_OUT()
#define Adp150_IN()

#define PLN_ON_Hi()
#define PLN_ON_Lo()

#define Read_Caterr()           0

#define Read_BAT1_In()          IS_MASK_SET(GPDRC,BIT(4))                   // TEMP_MBAT

#define Read_Barrel_In()       IS_MASK_SET(GPDRF,BIT(4))                   // ADP_IN

#define Read_WWAN_DET()         0
#define Read_HDMI_In()          0

#define TYPE_C_AOU_ON()
#define TYPE_C_AOU_OFF()

#define PRIVACY_ON()
#define PRIVACY_OFF()

#define LTE_POWER_ON()
#define LTE_POWER_OFF()

#define OVDD_EN_ON()
#define OVDD_EN_OFF()

#define WLAN_POWER_ON()
#define WLAN_POWER_OFF()

#define HUB_PWR_ON()
#define HUB_PWR_OFF()



#define EC_TYPEC_CHG_ON()		//SET_MASK(GPDRH, BIT(6))		// EC_TYPEC_CHG		//51366
#define EC_TYPEC_CHG_OFF()		//CLEAR_MASK(GPDRH, BIT(6))		// EC_TYPEC_CHG		//51366
#define EC_TYPEC_CHG_HI_ON()	//SET_MASK(GPDRI, BIT(4))		// EC_TYPEC_CHG_HI		//51366
#define EC_TYPEC_CHG_HI_OFF()	//CLEAR_MASK(GPDRI, BIT(4))	// EC_TYPEC_CHG_HI		//51366

#if (TYPEC_PD_SUPPORT)
	#define IS_PD1_IRQ_ASSERT() IS_MASK_CLEAR(GPDRC,BIT(0))                 // PDEC_I2C_IRQ#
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

#define RTC_Reset_ON()          SET_MASK(GPDRJ,BIT(0))                      // EC_RTC_RST
#define RTC_Reset_OFF()         CLEAR_MASK(GPDRJ,BIT(0))                    // EC_RTC_RST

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
#define TYPEC_CHG_ON() 		    SET_MASK(GPDRB,BIT(2))
#define TYPEC_CHG_OFF()	        CLEAR_MASK(GPDRB,BIT(2))

#define TYPEC_CHG_HI_ON()	    //SET_MASK(GPDRJ,BIT(2))					// EC_USB_CTRL_3 (aka TYPEC_CHG_HI)
#define TYPEC_CHG_HI_OFF()	    //CLEAR_MASK(GPDRJ,BIT(2))				// EC_USB_CTRL_3 (aka TYPEC_CHG_HI)

#define TYPEA_CHG_ON()
#define TYPEA_CHG_OFF()

#define TYPEA_CHG_HI_ON()
#define TYPEA_CHG_HI_OFF()

#define USBCTRL2_ON()
#define USBCTRL2_OFF()



#define READ_TP_INT()           IS_MASK_CLEAR(GPDRH,BIT4)                   // TP_INTH#_EC

#if (HP_FAN_RUN_TIME_CHECK)
	#define IS_SUPPORT_FAN2()		FALSE// TRUE: Dual fan/FALSE: Single fan (Can use GPIO or board ID to select)
#endif

#if SSD_PowerLostNotify_Support
	#define SSD_PLN_ON()        GPCRJ3=OUTPUT; CLEAR_MASK(GPDRJ,BIT(3))     // SSD_PLN
	#define SSD_PLN_OFF()       GPCRJ3=INPUT                                // SSD_PLN
#endif

#if (EC_PORT_80H_DEBUG_GPIO)
	#define P80_CLK_HI()
	#define P80_CLK_LO()
	#define P80_CLK_Ctrl()

	#define P80_DATA_HI()
	#define P80_DATA_LO()
	#define P80_DATA_Ctrl()
#endif

//-----------------------------------------------------------------------------
// PWM output
//-----------------------------------------------------------------------------
#define PWM_KB_LED              DCR3                                        // KB_LED_EN# (PWM3)
#define PWM_KB_Lv0              CTR3                                        // 0%
#define PWM_KB_Lv1              0                                           // 100%
#define PWM_KB_Lv2              (CTR3 >> 1)                                 // 50%

#define Fan1_PWM                DCR4                                        // FAN1_PWM (PWM4)
#define Fan2_PWM                DCR5                                      	// FAN2_PWM (PWM5)
#define Fan1_PWM_TYPE 	       	GPCRA4
#define Fan2_PWM_TYPE 	       	GPCRA5

//-----------------------------------------------------------------------------
// DAC output
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// H.W. input
//-----------------------------------------------------------------------------
#define Read_ACIN()             IS_MASK_SET(GPDRE,BIT(4))                   // ACIN

#define Read_LID()              IS_MASK_CLEAR(GPDRB,BIT(1))                 // LID_EC#
#define Read_S5_ON()    	    IS_MASK_SET(u8PowerSeq_Flag,PCH_Power_On)

#if (ESPI_INTERFACE_SUPPORT)
	#if (PLATFORM_ID == AMD_PLATFORM)
		#define Read_SUSB()     IS_MASK_SET(GPDRE,BIT3)                     // SLP_S3#_R (aka SUSB#)
		#define Read_SUSC()     IS_MASK_SET(GPDRD,BIT0)                     // SLP_S5# (aka SUSC#)
	#else
		#define Read_SUSB()     IS_MASK_SET(VWIDX2, F_IDX2_SLP_S3)
		#define Read_SUSC()     IS_MASK_SET(VWIDX2, F_IDX2_SLP_S4)
	#endif
#else
	#define Read_SUSB()         IS_MASK_SET(GPDRE,BIT3)                     // SLP_S3#_R (aka SUSB#)
	#define Read_SUSC()         IS_MASK_SET(GPDRD,BIT0)                     // SLP_S5# (aka SUSC#)
#endif


#if (ESPI_INTERFACE_SUPPORT)
	#define Read_eSPIRST()      IS_MASK_CLEAR(GPDRD,BIT(2))                 // ERST# (aka ESPI_RESET#)
#else
	#define Read_PLTRST()       IS_MASK_CLEAR(GPDRD,BIT(2))                 // ERST# (aka PLTRST#_EC or PLTRST#)
#endif

#define Read_HWPG()             IS_MASK_SET(GPDRH,BIT(5))                   // HWPG

#define Read_NBSW()             IS_MASK_CLEAR(GPDRB,BIT(3))                 // NBSWON1#

#if (Support_CC_LOGIC)
	#if defined(Bolton)
		//moMo [Add] 20171012_1+
		#define Read_VBUS_EN()		IS_MASK_SET(GPDRC,BIT(0))
		#define Read_25810_POL()    IS_MASK_SET(GPDRF,BIT(4))

		//Jake [Add] 2018/06/25
		#define DIS_C2_ON()   		{GPCRJ1=OUTPUT;SET_MASK(GPDRJ, BIT(1));}
		#define DIS_C2_OFF()  		{GPCRJ1=INPUT+PULL_DW;CLEAR_MASK(GPDRJ, BIT(1));}
		//Jake [Add] 2018/06/25

		//moMo [Add] 20171012_1+
		#define VBUS_EN_EC_ON()	    //SET_MASK(GPDRC,BIT(6))
		#define VBUS_EN_EC_OFF()	//CLEAR_MASK(GPDRC,BIT(6))
		//moMo [Add] 20171012_1-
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
	#endif
	#define Read_ID2()
	#define Read_EXT_SEL()
#endif

#define Barrel_enable()			GPCRH6=INPUT; SET_MASK(GPDRH,BIT(6))
#define Barrel_disable()        GPCRH6=OUTPUT; CLEAR_MASK(GPDRH,BIT(6))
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
#define Read_SSD_DET()  		1

#define GetCAPLedOn()			0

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

