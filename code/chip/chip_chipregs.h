/*
 * ****************************************************************************
 * chip_chipregs.h
 * ****************************************************************************
 */

#ifndef CHIP_CHIPREGS_H
#define CHIP_CHIPREGS_H

#include "../core/core_config.h"

#define EC_Register_Base_Address 0x00F00000

#ifndef REG_BASE_ADDR
	#define REG_BASE_ADDR EC_Register_Base_Address
#endif

#define EC_Chip_IT513xx 1

#include "../api/driver/x1000_SMFI.h"
#include "../api/driver/x1100_INTC.h"
#include "../api/driver/x1200_EC2I.h"
#include "../api/driver/x1300_KBC.h"
#include "../api/driver/x1400_SWUC.h"
#include "../api/driver/x1500_PMC.h"
#include "../api/driver/x1600_GPIO.h"
#include "../api/driver/x1700_ps2.h"
#include "../api/driver/x1800_PWM.h"
#include "../api/driver/x1900_ADC.h"
#include "../api/driver/x1A00_DAC.h"
#include "../api/driver/x1B00_WUC.h"
#include "../api/driver/x1C00_SMB.h"
#include "../api/driver/x1D00_KBS.h"
#include "../api/driver/x1E00_ECPM.h"
#include "../api/driver/x1F00_ETWD.h"
#include "../api/driver/x2000_GCTRL.h"
#include "../api/driver/x2100_EGPC.h"
#include "../api/driver/x2200_BRAM.h"
#include "../api/driver/x2300_CIR.h"
#include "../api/driver/x2500_DBGR.h"
#include "../api/driver/x2600_SSPI.h"
#include "../api/driver/x2700_UART1.h"
#include "../api/driver/x2800_UART2.h"
#include "../api/driver/x2900_TMR.h"
#include "../api/driver/x2D00_I2C-JTAG.h"
#include "../api/driver/x2E00_CEC.h"
#include "../api/driver/x2F00_USB.h"
#include "../api/driver/x3000_PECI.h"
#include "../api/driver/x3100_eSPI.h"
#include "../api/driver/x3200_Espi_Slave.h"
#include "../api/driver/x3300_PUT_OOB.h"
#include "../api/driver/x3400_Upsteam.h"



#endif /* CHIP_CHIPREGS_H */