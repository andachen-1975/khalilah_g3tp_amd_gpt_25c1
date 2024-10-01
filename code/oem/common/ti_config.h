/*
 * Copyright (c) 2022 – 2023 Texas Instruments Incorporated
 *
 * All rights reserved not granted herein.
 * Limited License.
 *
 * Texas Instruments Incorporated grants a world-wide, royalty-free,
 * non-exclusive license under copyrights and patents it now or hereafter
 * owns or controls to make, have made, use, import, offer to sell and sell ("Utilize")
 * this software subject to the terms herein.  With respect to the foregoing patent
 * license, such license is granted  solely to the extent that any such patent is necessary
 * to Utilize the software alone.  The patent license shall not apply to any combinations which
 * include this software, other than combinations with devices manufactured by or for TI (“TI Devices”).
 * No hardware patent is licensed hereunder.
 *
 * Redistributions must preserve existing copyright notices and reproduce this license (including the
 * above copyright notice and the disclaimer and (if applicable) source code license limitations below)
 * in the documentation and/or other materials provided with the distribution
 *
 * Redistribution and use in binary form, without modification, are permitted provided that the following
 * conditions are met:
 *
 *   * No reverse engineering, decompilation, or disassembly of this software is permitted with respect to any
 *     software provided in binary form.
 *   * any redistribution and use are licensed by TI for use only with TI Devices.
 *   * Nothing shall obligate TI to provide you with source code for the software licensed and provided to you in object code.
 *
 * If software source code is provided to you, modification and redistribution of the source code are permitted
 * provided that the following conditions are met:
 *
 *   * any redistribution and use of the source code, including any resulting derivative works, are licensed by
 *     TI for use only with TI Devices.
 *   * any redistribution and use of any object code compiled from the source code and any resulting derivative
 *     works, are licensed by TI for use only with TI Devices.
 *
 * Neither the name of Texas Instruments Incorporated nor the names of its suppliers may be used to endorse or
 * promote products derived from this software without specific prior written permission.
 *
 * DISCLAIMER.
 *
 * THIS SOFTWARE IS PROVIDED BY TI AND TI’S LICENSORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING,
 * BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL TI AND TI’S LICENSORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA,
 * OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

/* TPS6699x Example code
 *
 * config.h This file provides the user with configuration parameters that may be needed to be changed to use
 * in a given use case with TI TPS6699x PD controller
 *
 */

#ifndef _TI_CONFIG_H__
#define _TI_CONFIG_H__

#include <stdarg.h>
#include <stdio.h>

typedef unsigned char bool;


#if 1
	//#include <stdio.h>
	//#include <stdlib.h>
	//#include <string.h>

	// Use these defines for your config

	// Select i2c parameters
	//#define I2C_FREQUENCY           400000  // 400KHz default used

	// select the PD controller i2c address - Temporary - decide if this should be taken from user (probably should)
	//#define PD_I2C_ADDRESS          0x20
	//#define MAX_I2C_BUFFER_LEN      65

	// select your UART-USB console parameters
	//#define MAX_COMMAND_PARAMETERS  10
	//#define MAX_CONSOLE_BUFFER_SIZE 300
	//#define CONSOLE_TIMEOUT_USEC    2000

	#define MAX_PD_CONTROLLERS                 	1 			//(4)
	#define TFU_RAM_BUFFER_SIZE                 64		//(0x200)
	#define APP_CONFIG_MAX_FILE_SIZE            (0x82C)
	#define TFU_IMAGE_MAX_FILE_SIZE             (0x2C100)

	//#if (USE_EC_PLATFORM == 0)
	//	#include "platform_pico.h"
	//	#define GPIO_I2C0_IRQ PICO_GPIO_I2C0_IRQ
	//	#define GPIO_I2C1_IRQ PICO_GPIO_I2C1_IRQ
	//#elif (USE_EC_PLATFORM == 1)
	//	#include "platform_tiva.h"
	//	#define GPIO_PORT_BASE GPIO_PORTB_BASE
	//	#define GPIO_I2C0_IRQ (1 << TIVA_GPIO_I2C0_IRQ)
	//	#define GPIO_I2C1_IRQ (1 << TIVA_GPIO_I2C1_IRQ)
	//#else
	//	#error "Choose the correct platform for EC"
	//#endif //USE_EC_PLATFORM

#endif

#endif // __CONFIG_H__
