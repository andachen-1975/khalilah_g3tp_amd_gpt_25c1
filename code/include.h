/*
 * ****************************************************************************
 * include.h
 * ****************************************************************************
 */

#ifndef INCLUDE_H_
#define INCLUDE_H_

/*
 * ****************************************************************************
 * To include EC configuration file.
 * ****************************************************************************
 */
#include "riscv/include/config.h"

/*
 * ****************************************************************************
 * To include chip header files.
 * ****************************************************************************
 */
#include "chip/chip_chipregs.h"
#include "chip/chip_type.h"
#include "oem/oem_project.h"

/*
 * ****************************************************************************
 * To include core header files.
 * ****************************************************************************
 */
#include "core/core_acpi.h"
#include "core/core_asm.h"
#include "core/core_config.h"
#include "core/core_flash.h"
#include "core/core_gpio.h"
#include "core/core_hostif.h"
#include "core/core_i2c.h"
#include "core/core_init.h"
#include "core/core_irq.h"
#include "core/core_main.h"
#include "core/core_memory.h"
#include "core/core_port6064.h"
#include "core/core_power.h"
#include "core/core_ps2.h"
#include "core/core_scan.h"
#include "core/core_smbus.h"
#include "core/core_timer.h"
#include "core/core_xlt.h"

/*
 * ****************************************************************************
 * To include api header files.
 * ****************************************************************************
 */
#include "api/api_pwm.h"
#include "api/api_adc.h"
#include "api/api_dac.h"
#include "api/api_etwd.h"
#include "api/api_gpio.h"
#include "api/api_i2c_slave.h"
#include "api/api_intc.h"
#include "api/api_m1k.h"
#include "api/api_ow.h"
#include "api/api_peci.h"
#include "api/api_pwm.h"
#include "api/api_sha1.h"
#include "api/api_sspi.h"
#include "api/api_wuc.h"
#include "api/debug/debug_ns16550.h"
#include "api/debug/debug_print.h"
#include "api/direct_map/direct_map.h"


/*
 * ****************************************************************************
 * To include oem header files.
 * ****************************************************************************
 */
#include "oem/oem_include.h"

/*
 * ****************************************************************************
 * To include riscv header files.
 * ****************************************************************************
 */
#include "riscv/include/encoding.h"
#include "riscv/include/const.h"
#include "riscv/include/csr.h"
#include "riscv/include/rom.h"
#include "riscv/include/mem_layout.h"

#ifdef PECI_OVER_ESPI_INTERRUPT_MODE
	#include "com_espi.h"
#endif

#ifdef Support_eRPMC
	#include "com_counter.h"
	#include "com_eRPMC.h"
	#include "com_hmac.h"
	#include "com_sha.h"
#endif

#endif /* INCLUDE_H_ */
