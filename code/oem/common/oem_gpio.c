/*
 * TITLE: OEM_GPIO.C - gpio control access function code
 *
 * Copyright (c) 2023- , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

/* Include all header file */
#include "..\include.h"
#include "oem_include.h"

/*
 * Local Parameter Process Definition
 */
#define DEBUG_EC_GPIO			FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_GPIO)
	#define ECGPIO_RamDebug(x)		RamDebug(x)
#else
	#define ECGPIO_RamDebug(x)   	{}
#endif

/*
 * Platfrom GPIO Initial Table
 */
const sInitGPIOReg asInitGPIOReg[] =
{
	{ &GCR,     GCR_INIT        },
	{ &GCR2,    GCR2_INIT       },
#ifdef GPIO_VOLT_SEL_SUPPORT
	{ &GCR19,   GCR19_INIT      },
	{ &GCR20,   GCR20_INIT      },
	{ &GCR21,   GCR21_INIT      },
	{ &GCR22,   GCR22_INIT      },
	{ &GPAVSR,  GPAVSR_INIT     },
	{ &GPBVSR,  GPBVSR_INIT     },
	{ &GPCVSR,  GPCVSR_INIT     },
	{ &GPDVSR,  GPDVSR_INIT     },
	{ &GPEVSR,  GPEVSR_INIT     },
	{ &GPFVSR,  GPFVSR_INIT     },
	{ &GPGVSR,  GPGVSR_INIT     },
	{ &GPHVSR,  GPHVSR_INIT     },
	{ &GPIVSR,  GPIVSR_INIT     },
	{ &GPJVSR,  GPJVSR_INIT     },
#endif

	{ &GPDRA,   PORTA_INIT      },  /* Port A Data port Init */
	{ &GPDRB,   PORTB_INIT      },  /* Port B Data port Init */
	{ &GPDRC,   PORTC_INIT      },  /* Port C Data port Init */
	{ &GPDRD,   PORTD_INIT      },  /* Port D Data port Init */
	{ &GPDRE,   PORTE_INIT      },  /* Port E Data port Init */
	{ &GPDRF,   PORTF_INIT      },  /* Port F Data port Init */
	{ &GPDRG,   PORTG_INIT      },  /* Port G Data port Init */
	{ &GPDRH,   PORTH_INIT      },  /* Port H Data port Init */
	{ &GPDRI,   PORTI_INIT      },  /* Port I Data port Init */
	{ &GPDRJ,   PORTJ_INIT      },  /* Port J Data port Init */

	{ &GPOTA,   GPOTA_INIT      },
	{ &GPOTB,   GPOTB_INIT      },
	{ &GPOTC,   GPOTC_INIT      },
	{ &GPOTD,   GPOTD_INIT      },
	{ &GPOTE,   GPOTE_INIT      },
	{ &GPOTF,   GPOTF_INIT      },
	{ &GPOTG,   GPOTG_INIT      },
	{ &GPOTH,   GPOTH_INIT      },
	{ &GPOTI,   GPOTI_INIT      },
	{ &GPOTJ,   GPOTJ_INIT      },

	{ &GPCRA0,  PORTA0_CTRL     },
	{ &GPCRA1,  PORTA1_CTRL     },
	{ &GPCRA2,  PORTA2_CTRL     },
	{ &GPCRA3,  PORTA3_CTRL     },
	{ &GPCRA4,  PORTA4_CTRL     },
	{ &GPCRA5,  PORTA5_CTRL     },
	{ &GPCRA6,  PORTA6_CTRL     },
	{ &GPCRA7,  PORTA7_CTRL     },

	{ &GPCRB0,  PORTB0_CTRL     },
	{ &GPCRB1,  PORTB1_CTRL     },
	{ &GPCRB2,  PORTB2_CTRL     },
	{ &GPCRB3,  PORTB3_CTRL     },
	//{ &GPCRB4,  PORTB4_CTRL     },
	{ &GPCRB5,  PORTB5_CTRL     },
	{ &GPCRB6,  PORTB6_CTRL     },
	//{ &GPCRB7,  PORTB7_CTRL     },

	{ &GPCRC0,  PORTC0_CTRL     },
	{ &GPCRC1,  PORTC1_CTRL     },
	{ &GPCRC2,  PORTC2_CTRL     },
	{ &GPCRC3,  PORTC3_CTRL     },
	{ &GPCRC4,  PORTC4_CTRL     },
	{ &GPCRC5,  PORTC5_CTRL     },
	{ &GPCRC6,  PORTC6_CTRL     },
	{ &GPCRC7,  PORTC7_CTRL     },

	{ &GPCRD0,  PORTD0_CTRL     },
	{ &GPCRD1,  PORTD1_CTRL     },
	{ &GPCRD2,  PORTD2_CTRL     },
	{ &GPCRD3,  PORTD3_CTRL     },
	{ &GPCRD4,  PORTD4_CTRL     },
	{ &GPCRD5,  PORTD5_CTRL     },
	{ &GPCRD6,  PORTD6_CTRL     },
	{ &GPCRD7,  PORTD7_CTRL     },

	{ &GPCRE0,  PORTE0_CTRL     },
	{ &GPCRE1,  PORTE1_CTRL     },
	{ &GPCRE2,  PORTE2_CTRL     },
	{ &GPCRE3,  PORTE3_CTRL     },
	{ &GPCRE4,  PORTE4_CTRL     },
	{ &GPCRE5,  PORTE5_CTRL     },
	{ &GPCRE6,  PORTE6_CTRL     },
	{ &GPCRE7,  PORTE7_CTRL     },

	{ &GPCRF0,  PORTF0_CTRL     },
	{ &GPCRF1,  PORTF1_CTRL     },
	{ &GPCRF2,  PORTF2_CTRL     },
	{ &GPCRF3,  PORTF3_CTRL     },
	{ &GPCRF4,  PORTF4_CTRL     },
	{ &GPCRF5,  PORTF5_CTRL     },
	{ &GPCRF6,  PORTF6_CTRL     },
	{ &GPCRF7,  PORTF7_CTRL     },

	{ &GPCRG0,  PORTG0_CTRL     },
	{ &GPCRG1,  PORTG1_CTRL     },
	{ &GPCRG2,  PORTG2_CTRL     },
	//{ &GPCRG3,  PORTG3_CTRL     },
	//{ &GPCRG4,  PORTG4_CTRL     },
	//{ &GPCRG5,  PORTG5_CTRL     },
	{ &GPCRG6,  PORTG6_CTRL     },
	//{ &GPCRG7,  PORTG7_CTRL     },

	{ &GPCRH0,  PORTH0_CTRL     },
	{ &GPCRH1,  PORTH1_CTRL     },
	{ &GPCRH2,  PORTH2_CTRL     },
	{ &GPCRH3,  PORTH3_CTRL     },
	{ &GPCRH4,  PORTH4_CTRL     },
	{ &GPCRH5,  PORTH5_CTRL     },
	{ &GPCRH6,  PORTH6_CTRL     },
	{ &GPCRH7,  PORTH7_CTRL     },

	{ &GPCRI0,  PORTI0_CTRL     },
	{ &GPCRI1,  PORTI1_CTRL     },
	{ &GPCRI2,  PORTI2_CTRL     },
	{ &GPCRI3,  PORTI3_CTRL     },
	{ &GPCRI4,  PORTI4_CTRL     },
	{ &GPCRI5,  PORTI5_CTRL     },
	{ &GPCRI6,  PORTI6_CTRL     },
	{ &GPCRI7,  PORTI7_CTRL     },

	{ &GPCRJ0,  PORTJ0_CTRL     },
	{ &GPCRJ1,  PORTJ1_CTRL     },
	//{ &GPCRJ2,  PORTJ2_CTRL     },
	{ &GPCRJ3,  PORTJ3_CTRL     },
	{ &GPCRJ4,  PORTJ4_CTRL     },
	{ &GPCRJ5,  PORTJ5_CTRL     },
	{ &GPCRJ6,  PORTJ6_CTRL     },
	{ &GPCRJ7,  PORTJ7_CTRL     },

	//{ &GPDRM,   PORTM_INIT      },
	//{ &GPCRM0,  PORTM0_CTRL     },
	//{ &GPCRM1,  PORTM1_CTRL     },
	//{ &GPCRM2,  PORTM2_CTRL     },
	//{ &GPCRM3,  PORTM3_CTRL     },
	//{ &GPCRM4,  PORTM4_CTRL     },
	//{ &GPCRM5,  PORTM5_CTRL     },
	{ &GPCRM6,  PORTM6_CTRL     },

#ifdef DEF_NO_INTERNAL_KEY_SCAN_FUNC
	{ &KSIFSELR, KSI_GPIO_MODE  },
	{ &KSOLFSELR,KSOL_GPIO_MODE },
	{ &KSOHFSELR,KSOH_GPIO_MODE },

	{ &GPDRK,   PORTK_INIT      },	/* Port K Data port Init */
	{ &GPDRL,   PORTL_INIT      },	/* Port L Data port Init */
	{ &GPDRN,   PORTN_INIT      },	/* Port N Data port Init */

	{ &GPCRK0,  PORTK0_CTRL     },
	{ &GPCRK1,  PORTK1_CTRL     },
	{ &GPCRK2,  PORTK2_CTRL     },
	{ &GPCRK3,  PORTK3_CTRL     },
	{ &GPCRK4,  PORTK4_CTRL     },
	{ &GPCRK5,  PORTK5_CTRL     },
	{ &GPCRK6,  PORTK6_CTRL     },
	{ &GPCRK7,  PORTK7_CTRL     },

	{ &GPCRL0,  PORTL0_CTRL     },
	{ &GPCRL1,  PORTL1_CTRL     },
	{ &GPCRL2,  PORTL2_CTRL     },
	{ &GPCRL3,  PORTL3_CTRL     },
	{ &GPCRL4,  PORTL4_CTRL     },
	{ &GPCRL5,  PORTL5_CTRL     },
	{ &GPCRL6,  PORTL6_CTRL     },
	{ &GPCRL7,  PORTL7_CTRL     },

	{ &GPCRN0,  PORTN0_CTRL     },
	{ &GPCRN1,  PORTN1_CTRL     },
	{ &GPCRN2,  PORTN2_CTRL     },
	{ &GPCRN3,  PORTN3_CTRL     },
	{ &GPCRN4,  PORTN4_CTRL     },
	//{ &GPCRN5,  PORTN5_CTRL     },	/* MX5 keep KBS mode for debug use */
	//{ &GPCRN6,  PORTN6_CTRL     },	/* MX6 keep KBS mode for debug use */
	//{ &GPCRN7,  PORTN7_CTRL     },	/* MX7 keep KBS mode for debug use */
#endif
};

/**
 * @brief Initializes the General Purpose Input/Output (GPIO) registers and configures
 *        platform-specific hardware interfaces such as eSPI, SMCLK2, and SMBus.
 *
 * This function iterates through the asInitGPIOReg array to set initial values for
 * GPIO registers. It also configures eSPI interface registers if ESPI_INTERFACE_SUPPORT
 * is enabled, with additional platform-specific settings for AMD platforms. Optional
 * support for SMCLK2 and additional SMBus channels is included, controlled by
 * compile-time macros.
 *
 * Conditional compilation is used to enable or disable features based on platform
 * and hardware support macros.
 */
void Init_GPIO(void)
{
	BYTE    index;
	index = 0;

	while (index < (sizeof(asInitGPIOReg) / sizeof(sInitGPIOReg)))
	{
		*asInitGPIOReg[index].reg = asInitGPIOReg[index].value;
		index++;
	}

#if (ESPI_INTERFACE_SUPPORT)
	/*
	 * Configuration eSPI interface register
	 */
	GPCRM0 = 0x06;
	GPCRM1 = 0x06;
	GPCRM2 = 0x06;
	GPCRM3 = 0x06;
	GPCRM4 = 0x06;              /* CLK */
	GPCRM5 = 0x00;              /* CS */
#if (PLATFORM_ID == AMD_PLATFORM)
	GPCRM6 = 0x00;				/* ALERT */
	RSTS &= 0x3F;
	DelayXms(1);
	RSTS |= 0x44;
	SET_MASK(ESGCTRL2,ESPIIPG);
	//DPWROK_EC_OFF();
	ESGCTRL1 |= 0x80;	 /* BIT7: eSPI Interrupt Enable */
	//ESGCTRL1 |= 0x8A;	 /* BIT7: eSPI Interrupt Enable  and BIT3 and BIT1 for no limit of WAIT_STATE*/ //@F7A_CH023
	ESGCTRL2 |= 0x10;	 /* BIT4: eSPI To WUC Enable */
	VW_SMTSVWI = 0x33;
#else
	SET_MASK(ESGCTRL2,ESPIIPG);
	CLEAR_MASK(VWCTRL2,F_SW_DSW_PWROK);
	WNCKR = 0x00;               /* Delay 15.26 us */
	WNCKR = 0x00;               /* Delay 15.26 us */
	SET_MASK(VWCTRL2,F_SW_DSW_PWROK);
	ESGCTRL1 |= 0x80;           /* BIT7: eSPI Interrupt Enable */
	ESGCTRL2 |= 0x10;           /* BIT4: eSPI To WUC Enable */
	SET_MASK(VWCTRL2,F_DSW_PWROK_SOURCE);
#endif
#endif
#ifdef SMCLK2_PIN_SEL_SUPPORT
	GCR7 |= SMCLK2PS;
#endif
#ifdef SMB_PIN3_SUPPORT
	GCR2 |= SMB3E;
#endif
#ifdef SMB_PIN4_SUPPORT
	GCR15 |= SMB4EN;
#endif
#ifdef SMB_PIN5_SUPPORT
	GCR15 |= SMB5EN;
#endif
#ifdef SMB_PIN6_SUPPORT
	GCR28 |= SMBCH6E;
#endif
#ifdef SMB_PIN7_SUPPORT
	GCR28 |= SMBCH7E;
#endif
#ifdef SMB_PIN8_SUPPORT
	GCR28 |= SMBCH8E;
#endif
	//#if (PLATFORM_ID==AMD_PLATFORM)
	//	VW_SMTSVWI = 0x33;
	//#endif
}

#if (IT8300_SUPPORT)
/**
 * @brief Initializes the IT8300 device with ID0 via SMBus.
 *
 * This function configures the necessary GPIO and SMBus settings to initialize
 * the IT8300 device. It sets up the required alternate functions for the GPIO pins,
 * enables the SMBus channel, and writes configuration values to specific device registers
 * using the SMBus write buffer.
 *
 * Steps performed:
 * 1. Enables SMBus channel 4 by setting the SMB4EN bit in GCR15.
 * 2. Configures GPCRE0 and GPCRE7 pins to alternate function mode.
 * 3. Sets the output mode for specific device registers (0x19 and 0x1B) via SMBus.
 * 4. Writes a specific value (0x0A) to register 0x02 of the device.
 *
 * Note: Uses the global I2C_WR_BUFFER for SMBus write operations.
 */
void Init_IT8300_ID0(void)
{
	GCR15 |= SMB4EN;
	GPCRE0 = ALT;
	GPCRE7 = ALT;
	I2C_WR_BUFFER[0] = OUTPUT;
	bRWSMBus(SMbusCh5, SMbusWB, 0x40, 0x19, &I2C_WR_BUFFER[0], 0);
	I2C_WR_BUFFER[0] = OUTPUT;
	bRWSMBus(SMbusCh5, SMbusWB, 0x40, 0x1B, &I2C_WR_BUFFER[0], 0);
	I2C_WR_BUFFER[0] = 0x0A;
	bRWSMBus(SMbusCh5, SMbusWB, 0x40, 0x02, &I2C_WR_BUFFER[0], 0);
}

void Init_IT8300_ID1(void)
{
}
#endif

/**
 * @brief Handles the System Control Interrupt On (SCION) event.
 *
 * This function manages the SCION signal based on the VW_SCI_SMI_SUPPORT macro.
 * If VW_SCI_SMI_SUPPORT is enabled, it sets the SCI valid flag and clears the SCI flag
 * in the VWIDX6 register, typically for eSPI SCI# signaling.
 * Otherwise, it drives the EC_SCI line low.
 */
void Hook_SCION(void)		// [CHECKED]
{
#if (VW_SCI_SMI_SUPPORT)
	SET_MASK(VWIDX6, F_IDX6_SCI_VALID);
	CLEAR_MASK(VWIDX6, F_IDX6_SCI);     /* eSPI SCI# */
#else
	EC_SCI_LO();
#endif
}

/**
 * @brief Handles the SCI (System Control Interrupt) off event.
 *
 * This function sets appropriate flags or signals to indicate that the SCI event has occurred.
 * If VW_SCI_SMI_SUPPORT is enabled, it sets the SCI valid and SCI flags in the VWIDX6 register,
 * specifically for eSPI SCI# signaling. Otherwise, it triggers the EC_SCI_HI() function to handle
 * the SCI event in a different manner.
 *
 * @note The implementation depends on the VW_SCI_SMI_SUPPORT compile-time flag.
 */
void Hook_SCIOFF(void)		// [CHECKED]
{
#if (VW_SCI_SMI_SUPPORT)
	SET_MASK(VWIDX6, F_IDX6_SCI_VALID);
	SET_MASK(VWIDX6, F_IDX6_SCI);       /* eSPI SCI# */
#else
	EC_SCI_HI();
#endif
}

/**
 * @brief Handles the SMI (System Management Interrupt) signal based on configuration.
 *
 * This function sets or clears the SMI signal depending on whether VW_SCI_SMI_SUPPORT
 * is enabled. If enabled, it sets the SMI valid flag and clears the SMI flag for eSPI SMI#.
 * Otherwise, it drives the EC_SMI line low.
 *
 * @note The behavior is controlled by the VW_SCI_SMI_SUPPORT macro.
 */
void Hook_SMION(void)
{
#if (VW_SCI_SMI_SUPPORT)
	SET_MASK(VWIDX6, F_IDX6_SMI_VALID);
	CLEAR_MASK(VWIDX6, F_IDX6_SMI);     /* eSPI SMI# */
#else
	EC_SMI_LO();
#endif
}

/**
 * @brief Handles the SMI (System Management Interrupt) signal based on VW_SCI_SMI_SUPPORT configuration.
 *
 * If VW_SCI_SMI_SUPPORT is enabled, sets the SMI valid and SMI flags in the VWIDX6 register,
 * typically for eSPI SMI# signaling. Otherwise, triggers the EC_SMI_HI() function to handle SMI.
 *
 * This function abstracts the platform-specific handling of SMI events.
 */
void Hook_SMIOFF(void)
{
#if (VW_SCI_SMI_SUPPORT)
	SET_MASK(VWIDX6, F_IDX6_SMI_VALID);
	SET_MASK(VWIDX6, F_IDX6_SMI);       /* eSPI SMI# */
#else
	EC_SMI_HI();
#endif
}

/**
 * @brief Enables the A20 gate line.
 *
 * This function enables the A20 gate, which allows access to memory above 1MB.
 * If ESPI_INTERFACE_SUPPORT is enabled, the function does nothing.
 * Otherwise, it calls GATEA20_ON() to enable the A20 line.
 */
void Hook_A20ON(void)
{
#if (ESPI_INTERFACE_SUPPORT)
#else
	GATEA20_ON();
#endif
}

/**
 * @brief Disables the A20 address line (A20 gate) if the eSPI interface is not supported.
 *
 * This function checks if the ESPI_INTERFACE_SUPPORT macro is defined. If it is not,
 * it calls the GATEA20_OFF() macro or function to disable the A20 line, which is
 * typically used to limit addressable memory to 1MB for legacy compatibility.
 * If ESPI_INTERFACE_SUPPORT is enabled, the function does nothing.
 */
void Hook_A20OFF(void)
{
#if (ESPI_INTERFACE_SUPPORT)
#else
	GATEA20_OFF();
#endif
}

/**
 * @brief Handles the keyboard reset (KBRST) signal based on interface support.
 *
 * This function asserts the keyboard reset signal by calling KBRST_LO() if the
 * ESPI interface is not supported. If ESPI_INTERFACE_SUPPORT is enabled, the function
 * does nothing.
 *
 * @note The behavior of this function depends on the ESPI_INTERFACE_SUPPORT macro.
 */
void Hook_KBRSTON(void)
{
#if (ESPI_INTERFACE_SUPPORT)
#else
	KBRST_LO();
#endif  /* (ESPI_INTERFACE_SUPPORT) */
}

/**
 * @brief Handles the keyboard reset off (KBRSTOFF) hook.
 *
 * This function manages the behavior when the keyboard reset is turned off.
 * If eSPI interface support is enabled, it sets the appropriate bits in VWIDX6
 * to indicate valid and active eSPI signals (SCI#, SMI#, RCIN#).
 * Otherwise, it calls KBRST_HI() to set the keyboard reset line high.
 */
void Hook_KBRSTOFF(void)
{
#if (ESPI_INTERFACE_SUPPORT)
	/* eSPI SCI#, SMI#, RCIN# */
	VWIDX6 |= (F_IDX6_RCIN_VALID +
			   F_IDX6_SMI_VALID +
			   F_IDX6_SCI_VALID +
			   F_IDX6_RCIN +
			   F_IDX6_SMI +
			   F_IDX6_SCI);
#else
	KBRST_HI();
#endif /* (ESPI_INTERFACE_SUPPORT) */
}

/**
 * @brief Handles the main ON/OFF GPIO logic for the EC (Embedded Controller).
 *
 * This function performs the following actions:
 * - If the PS2 interface is enabled:
 *   - Calls PS2DeviceInactive() to address touchpad issues.
 *   - If EC_S3_ITPD_WAKE_SUPPORT is not enabled:
 *     - Sets GPCRF0 and GPCRF1 as input for PS2 interface.
 * - Clears variables related to SMBus2 communication.
 */
void EC_MAINON_OFF_GPIO(void)
{
#if (PS2_interface)
	PS2DeviceInactive();    // For touchpad issue
#if (!EC_S3_ITPD_WAKE_SUPPORT)
	GPCRF0 = INPUT;         // PS2 interface
	GPCRF1 = INPUT;
#endif
#endif
	ClearSMBus2Variables();
}

/**
 * @brief Configures the GPIOs related to hardware power good (HWPG) signal.
 *
 * This function handles the initialization and configuration of GPIOs for the hardware
 * power good signal, specifically for systems using a PS2 interface. If the PS2 interface
 * is enabled, it deactivates the PS2 device (commonly for touchpad issues). If EC_S3_ITPD_WAKE_SUPPORT
 * is not enabled, it sets the GPCRF0 and GPCRF1 pins to their alternate functions for the PS2 interface.
 *
 * Conditional compilation is used to ensure that the relevant code is only included when
 * the corresponding macros are defined.
 */
void EC_HWPG_ON_GPIO(void)
{
#if (PS2_interface)
	PS2DeviceInactive();    // For touchpad issue
#if (!EC_S3_ITPD_WAKE_SUPPORT)
	GPCRF0 = ALT;           // PS2 interface
	GPCRF1 = ALT;
#endif	/* end of (!EC_S3_ITPD_WAKE_SUPPORT) */
#endif	/* end of (PS2_interface) */
}

/**
 * @brief Checks and handles the hold-power-button reset sequence.
 *
 * This function manages the power button reset timing logic depending on
 * compile-time feature flags. If PWRSW_8S_HWRST_SUPPORT is enabled, it supports
 * two-step reset timing (if HP_TWO_STEPS_RESET_TIMER is defined), allowing for
 * different actions based on how long the power button is held:
 *   - Holding the power button for >10s (normal shutdown) or >15s (slide to shutdown)
 *     triggers a special reset sequence similar to Win+V, which resets the KBC,
 *     clears CMOS and EFI variables, but preserves security data such as passwords,
 *     UEFI authenticated variables, OA 3.0 keys, and DMI data.
 *   - The function sets the appropriate Watchdog Timer (WDT) counter values
 *     depending on the state flags and power button status.
 *   - If HP_TWO_STEPS_RESET_TIMER is not enabled, sets the WDT counter to a default value.
 *   - Always enables PWSW1EN2 by setting BIT2 in GCR9.
 *
 * This function should be called periodically to ensure correct power button
 * reset handling according to the platform's requirements.
 */
void CheckHoldPowerButtonReset(void)
{
#ifdef PWRSW_8S_HWRST_SUPPORT
#if (HP_TWO_STEPS_RESET_TIMER)

	/*
	 * Pressing power button > 10 sec (Normal Power button Shutdown design)
	 * or pressing power button > 15 sec (Slide to Shutdown design)
	 * Action same as Win + V as followings,
	 * KBC reset and RTCRST# clear CMOS and clear EFI variables
	 * but keeps security related data such as password,
	 * UEFI authenticated variables, OA 3.0 key and DMI data.
	 */
	if (IS_MASK_SET(u8HP_2nd_Reset_Time_Flag,FIRST_RESET_TIMER_SET) && Read_NBSW())
	{
		// EC assume power button has continuously pressed.
		GCR11 = SECOND_SEGMENT_RESET_WDT_TIME;	// set WDT 1 reset counter 6s
		CLEAR_MASK(u8HP_2nd_Reset_Time_Flag,FIRST_RESET_TIMER_SET);
		SET_MASK(u8HP_2nd_Reset_Time_Flag,FIRST_RESET_TIMER_SET_DONE);
	}
	else
	{
		GCR11 = DEFAULT_RESET_WDT_TIME; 	   // set WDT 1 reset counter 10s
	}

#else
	//GCR11 = 0x00;			// set WDT 1 reset counter 4s
	//GCR11 = 0x01;			// set WDT 1 reset counter 5s
#ifdef SUP_26C1_SHUTDOWN_MODE
	GCR11 = DEFAULT_RESET_WDT_TIME;			// set WDT 1 reset counter 11s
#else
	GCR11 = 0x02;			// set WDT 1 reset counter 6s
#endif
	//GCR11 = 0x03;			// set WDT 1 reset counter 7s
	//GCR11 = 0x04;			// set WDT 1 reset counter 8s
	//GCR11 = 0x05;			// set WDT 1 reset counter 9s
	//GCR11 = 0x06;			// set WDT 1 reset counter 10s
	//GCR11 = 0x07;			// set WDT 1 reset counter 11s
	//GCR11 = 0x08;			// set WDT 1 reset counter 12s
#endif /* (HP_TWO_STEPS_RESET_TIMER) */
	SET_MASK(GCR9, BIT2);	// enable PWSW1EN2
#endif /* (PWRSW_8S_HWRST_SUPPORT) */
}

/**
 * @brief Configures the EC SMBus 0 interface pins based on the specified command.
 *
 * This function sets the mode of the SMBus interface 0 pins (SMCLK0 and SMDAT0)
 * according to the provided command. The supported commands allow configuring
 * the pins as alternate function (SMBus), or as output (driven low).
 *
 * @param Cmd The command specifying the desired pin configuration.
 *            Possible values:
 *              - Set_SMBUS2ALT:         Set pins to alternate function (SMBus).
 *              - Set_SMBUS2OUTPUT_LOW:  Set pins as output and drive low.
 *
 * @note The function uses the following macros for pin configuration:
 *       ALT, INPUT, OUTPUT, PULL_UP, PULL_DW.
 *       The actual values of these macros should be defined elsewhere.
 */
void Set_EC_SMBUS0(BYTE Cmd)
{
	switch (Cmd)
	{
	/*
	 *  #define ALT                     0x00
	 *  #define INPUT                   0x80
	 *  #define OUTPUT                  0x40
	 *  #define PULL_UP                 0x04
	 *  #define PULL_DW                 0x02
	 */
	case Set_SMBUS2ALT:                 /* 0x01 */
		GPCRF2 = ALT;                   /* SMBus interface 0 - SMCLK0, */
		GPCRF3 = ALT;                   /* SMBus interface 0 - SMDAT0, */
		break;

	case Set_SMBUS2OUTPUT_LOW:          /* 0x02 */
		GPCRF2 = OUTPUT;                /* SMBus interface 0 - SMCLK0, */
		GPCRF3 = OUTPUT;                /* SMBus interface 0 - SMDAT0, */
		GPDRF &= ~0x0C;
		break;

	default:
		break;
	}
}
