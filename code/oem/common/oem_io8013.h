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

/*
   A0 | A1 | A2 | A3 | A4 | A5 | A6 | A7
   Q  |  W |  E |  R | 	A |  S |  D |  F
*/
extern void IOExtender_Service(void);
extern void IOExtender_IntEnable(void);
extern void IOExtender_IntDisable(void);

#endif
