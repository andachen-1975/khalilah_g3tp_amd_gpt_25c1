/**
 * @copyright Copyright (c) Quanta Computer Inc. OEM 8013
 * @file
 * @brief Header file for accessing IO expander functionalities.
 *
 * This header provides the necessary definitions, macros, and function
 * declarations required to interface with the IO expander hardware
 * used in Quanta OEM 8013 platforms. It abstracts low-level register
 * access and offers a set of APIs for configuring and controlling
 * the IO expander's input/output pins.
 *
 * Usage of this file is restricted to authorized personnel and
 * is subject to the terms and conditions specified by Quanta Computer Inc.
 */

#ifndef OEM_IO8013_H
#define OEM_IO8013_H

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

/*
   A0 | A1 | A2 | A3 | A4 | A5 | A6 | A7
   Q  |  W |  E |  R | 	A |  S |  D |  F
*/
extern void IOExtender_Service(void);

#endif

