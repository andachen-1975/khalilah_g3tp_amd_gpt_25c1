/**
 * @copyright Copyright (c) Quanta Computer Inc. All rights reserved.
 *
 * @file oem830x_ioexp.h
 * @brief Header file for accessing I/O expanders on Quanta OEM 830x platforms.
 *
 * This header provides function declarations, macros, and data structures
 * necessary for interfacing with I/O expander devices used in Quanta OEM 830x systems.
 * It abstracts low-level hardware access, enabling software components to
 * configure and control I/O expanders efficiently and safely.
 *
 * Usage of this file is subject to the terms and conditions defined by Quanta.
 */
#ifndef OEM_IO830x_H
#define OEM_IO830x_H


#if (IO830x_SUPPORT)
	/* Register Map */
	#define IO_GISR			0x00
	/* Port Data Register */
	#define IO_PDRGA		0x01
	#define IO_PDRGB		0x02	// Only for IT8300
	#define IO_PDRGC		0x03
	#define IO_PDRGD		0x04	// Only for IT8300
	#define IO_PDRGE		0x05

	/* Interrupt Status Register */
	#define IO_ISRA			0x06
	#define IO_ISRB			0x07	// Only for IT8300
	#define IO_ISRC			0x28
	#define IO_ISRD			0x2E	// Only for IT8300
	#define IO_ISRE			0x2F

	/* GPIO Port Control Register Group A */
	#define IO_GPCRA0		0x10
	#define IO_GPCRA1		0x11
	#define IO_GPCRA2		0x12
	#define IO_GPCRA3		0x13
	#define IO_GPCRA4		0x14
	#define IO_GPCRA5		0x15
	#define IO_GPCRA6		0x16
	#define IO_GPCRA7		0x17

	/* GPIO Port Control Register Group B */
	#define IO_GPCRB0		0x18	// Only for IT8300
	#define IO_GPCRB1		0x19	// Only for IT8300
	#define IO_GPCRB2		0x1A	// Only for IT8300
	#define IO_GPCRB3		0x1B	// Only for IT8300
	#define IO_GPCRB4		0x1C	// Only for IT8300
	#define IO_GPCRB5		0x1D	// Only for IT8300
	#define IO_GPCRB6		0x1E	// Only for IT8300

	/* GPIO Port Control Register Group C */
	#define IO_GPCRC0		0x20
	#define IO_GPCRC1		0x21
	#define IO_GPCRC2		0x22
	#define IO_GPCRC3		0x23
	#define IO_GPCRC4		0x24	// Only for IT8300
	#define IO_GPCRC5		0x25	// Only for IT8300
	#define IO_GPCRC6		0x26	// Only for IT8300

	/* GPIO Port Control Register Group D */
	#define IO_GPCRD0		0x08	// Only for IT8300
	#define IO_GPCRD1		0x09	// Only for IT8300
	#define IO_GPCRD2		0x0A	// Only for IT8300
	#define IO_GPCRD3		0x0B	// Only for IT8300
	#define IO_GPCRD4		0x0C	// Only for IT8300
	#define IO_GPCRD5		0x0D	// Only for IT8300

	/* GPIO Port Control Register Group E */
	#define IO_GPCRE0		0x32
	#define IO_GPCRE2		0x34
	#define IO_GPCRE3		0x35
	#define IO_GPCRE4		0x36
	#define IO_GPCRE5		0x37
	#define IO_GPCRE6		0x38

	/* Port Data Mirror Register */
	#define IO_PDMRA		0x29
	#define IO_PDMRB		0x2A	// Only for IT8300
	#define IO_PDMRC		0x2B
	#define IO_PDMRD		0x2C	// Only for IT8300
	#define IO_PDMRE		0x2D

	/* EXGPIO Clear Alert */
	#define IO_ECA			0x30

	/* EXGPIO Alert Enable */
	#define IO_EAE			0x31

	/* Output Open-Drain Enable Register */
	#define IO_OODERA		0x39
	#define IO_OODERB		0x3A	// Only for IT8300
	#define IO_OODERC		0x3B
	#define IO_OODERD		0x3C	// Only for IT8300
	#define IO_OODERE		0x3D

	/*
	A0 | A1 | A2 | A3 | A4 | A5 | A6 | A7
	Q  |  W |  E |  R | 	A |  S |  D |  F
	*/
	extern void IOExtender_Service(void);
	extern void IOExtender_SwDebounce(void);

#endif
#endif

