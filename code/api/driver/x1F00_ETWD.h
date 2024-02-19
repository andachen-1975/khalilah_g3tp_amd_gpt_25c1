/*
 * ****************************************************************************
 * (1Fxxh) External Timer & External Watchdog (ETWD)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{
/* External Timer/WDT Configuration Register */
#define ETWCFG2 ECReg(EC_Register_Base_Address + 0x1F00)
//----------------------------------------------------------------------------
#define TCRCDIS BIT(0) /*(R/W) Terminal Count Read Clear Disabled */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* External Timer/WDT Configuration Register */
#define ETWCFG ECReg(EC_Register_Base_Address + 0x1F01)
//----------------------------------------------------------------------------
#define EWDKEYEN BIT(5) /*(R/W) External WDT Key Enabled */
#define EWDSRC   BIT(4) /*(R/W) External WDT Clock Source */
#define LEWDCNTL BIT(3) /*(R/W) Lock EWDCNTLx Register */
#define LET1CNTL BIT(2) /*(R/W) Lock ET1CNTLx Registers */
#define LET1PS   BIT(1) /*(R/W) Lock ET1PS Register */
#define LETWCFG  BIT(0) /*(R/W) Lock ETWCFG Register */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* External 1 Timer Prescaler Register */
#define ET1PSR ECReg(EC_Register_Base_Address + 0x1F02)
/* External 1 Timer Counter High Byte */
#define ET1CNTLHR ECReg(EC_Register_Base_Address + 0x1F03)
/* External 1 Timer Counter Low Byte */
#define ET1CNTLLR ECReg(EC_Register_Base_Address + 0x1F04)

/* External Timer 2 Prescaler Register */
#define ET2PSR ECReg(EC_Register_Base_Address + 0x1F0A)
/* External Timer 2 Counter High Byte */
#define ET2CNTLHR ECReg(EC_Register_Base_Address + 0x1F0B)
/* External Timer 2 Counter Low Byte */
#define ET2CNTLLR ECReg(EC_Register_Base_Address + 0x1F0C)
/* External Timer 2 Counter High Byte 2 */
#define ET2CNTLH2R ECReg(EC_Register_Base_Address + 0x1F0E)

/* External Timer 3 Prescaler Register */
#define ET3PSR ECReg(EC_Register_Base_Address + 0x1F10)
/* External Timer 3 Counter High Byte */
#define ET3CNTLHR ECReg(EC_Register_Base_Address + 0x1F11)
/* External Timer 3 Counter Low Byte */
#define ET3CNTLLR ECReg(EC_Register_Base_Address + 0x1F12)
/* External Timer 3 Counter High Byte 2 */
#define ET3CNTLH2R ECReg(EC_Register_Base_Address + 0x1F13)

/* External Timer 4 Prescaler Register */
#define ET4PSR ECReg(EC_Register_Base_Address + 0x1F14)
/* External Timer 4 Counter Low Byte */
#define ET4CNTLLR ECReg(EC_Register_Base_Address + 0x1F16)

//----------------------------------------------------------------------------
//ETxPSR[1:0] ETxPS // External Timer 1~4 Prescaler Register
enum _ETWD_Freq_enum {  
   ETPS_32_768_KHz = 0x00, //0
   ETPS_1_024_KHz,         //1
   ETPS_32_Hz,             //2
   ETPS_8_MHz,             //3  /* only for external timer 2 ~ 8 */
	}; 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* External Timer/WDT Control Register */
#define ETWCTRL ECReg(EC_Register_Base_Address + 0x1F05)
//----------------------------------------------------------------------------
#define ET3TC   BIT(7) /*(R/W)  Read : External Timer 3 Terminal Count */
                       /*       Write: External Timer 3 Reset */
#define ET4TC   BIT(6) /*(R/W)  Read : External Timer 4 Terminal Count */
                       /*       Write: External Timer 4 Reset */
#define EWDSCEN BIT(5) /*(R/W) External WDT Stop Count Enable,*/
	                   /*      This bit cannot be set until EWDSCMS bit is set to 1.*/
#define EWDSCMS BIT(4) /*(R/W) External WDT Stop Count Mode Select */
#define ET2TC   BIT(3) /*(R) External Timer 2 Terminal Count */
#define ET2RST  BIT(2) /*(W) External Timer 2 Reset */
#define ET1TC   BIT(1) /*(R) External Timer 1 Terminal Count */
#define ET1RST  BIT(0) /*(W) External Timer 1 Reset */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* External WDT Counter Low Byte */
#define EWDCNTLR ECReg(EC_Register_Base_Address + 0x1F06)

/* External WDT Key Register */
#define EWDKEYR ECReg(EC_Register_Base_Address + 0x1F07)

/* External WDT Counter High Byte */
#define EWDCNTHR ECReg(EC_Register_Base_Address + 0x1F09)

/* External Timer Terminal Count Write Clear Register */
#define ETTMLCNTWCR ECReg(EC_Register_Base_Address + 0x1F21)
//----------------------------------------------------------------------------
#define ET4TCWC  BIT(3) /*(R/WC) External Timer 4 Terminal Count Write Clear */
#define ET3TCWC  BIT(2) /*(R/WC) External Timer 3 Terminal Count Write Clear */
#define ET2TCWC  BIT(1) /*(R/WC) External Timer 2 Terminal Count Write Clear */
#define ET1TCWC  BIT(0) /*(R/WC) External Timer 1 Terminal Count Write Clear */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

#endif // } EC_Chip_IT513xx