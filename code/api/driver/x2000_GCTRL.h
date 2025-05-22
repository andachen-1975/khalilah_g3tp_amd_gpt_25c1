/*
 * ****************************************************************************
 * (20xxh) General Control (GCTRL)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{

#define ELPMSCSR 				ECReg(EC_Register_Base_Address + 0x2080)
#define ADAPTINES       BIT7    /* 1: This bit is set when adapter in (AC_IN# 1 -> 0) event occurs. */
#define LIDOES          BIT6    /* 1: This bit is set when LID open (LID_SW# 0 -> 1) event occurs. */
#define PWRBPWLES       BIT5    /* 1: 1: This bit is set when Power button is pressed with LID open (PWRSW# = 0 & LID_SW# = 1). */
#define PORACTES        BIT4    /* 1: This bit is set when POR is active. (XLP_OUT high) */
#define BTNBPES         BIT3    /* 1: This bit is set when the BTN button is pressed. */
//#define ...       BIT2    /* reserved */
//#define ...       BIT1    /* reserved */
#define PWRBPES         BIT0    /* 1: This bit is set when the power button is pressed (PWRSW# = 1 -> 0). */


/* Chip ID Byte 1 */ // (R)_05h
#define ECHIPID1 ECReg(EC_Register_Base_Address + 0x2085)

/* Chip ID Byte 2 */ // (R)_13h
#define ECHIPID2 ECReg(EC_Register_Base_Address + 0x2086)

/* Chip ID Byte 3 */ // (R)_85h
#define ECHIPID3 ECReg(EC_Register_Base_Address + 0x2087)

/* Chip Version */   // (R)
#define ECHIPVER ECReg(EC_Register_Base_Address + 0x2002)

#define CHIPVER_IT513xx_DW 0x03

/* Identify Input Register */ // (R)
#define IDR ECReg(EC_Register_Base_Address + 0x2004)

/* Reset Status */
#define RSTS ECReg(EC_Register_Base_Address + 0x2006)
//----------------------------------------------------------------------------
//RSTS[7:6] VCCDO      //(R/W) VCC Detector Option
enum _GCTRL_RSTS_VCCDO_enum
{
	RSTS_VCCDO_off  = 0x00,  //0
	RSTS_VCCDO_on   = 0x40,
	RSTS_VCCDO_Mask = 0xC0
};

#define VFSPIPG BIT(5) /*(R/W) VFSPI Power Goood */
//#define --            BIT(4)  /* Reserved */
#define HGRST BIT(3)  /*(R/W) Host Global Reset  */
#define GRST  BIT(2)  /*(R/W) Global Reset 0:only CPU 1:EC Domain */

//RSTS[1:0] LRS      //(R/WC) Last Reset Source
enum _GCTRL_RSTS_LRS_enum
{
	RSTS_LRS_POR_Warm_ResetA   = 0x00,  //0
	RSTS_LRS_POR_Warm_ResetB   = 0x01,  //1
	RSTS_LRS_In_WatchDog_Reset = 0x02,  //2
	RSTS_LRS_Ex_WatchDog_Reset = 0x03   //3
};
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Reset Control 1 */
#define RSTC1 ECReg(EC_Register_Base_Address + 0x2007)
//----------------------------------------------------------------------------
#define RSMFI BIT(7) /*(W) Reset SMFI */
#define RINTC BIT(6) /*(W) Reset INTC */
#define REC2I BIT(5) /*(W) Reset EC2I */
#define RKBC  BIT(4) /*(W) Reset KBC */
#define RSWUC BIT(3) /*(W) Reset SWUC */
#define RPMC  BIT(2) /*(W) Reset PMC */
#define RGPIO BIT(1) /*(W) Reset GPIO */
#define RPWM  BIT(0) /*(W) Reset PWM */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Reset Control 2 */
#define RSTC2 ECReg(EC_Register_Base_Address + 0x2008)
//----------------------------------------------------------------------------
#define RADC  BIT(7) /*(W) Reset ADC */
#define RDAC  BIT(6) /*(W) Reset DAC */
#define RWUC  BIT(5) /*(W) Reset WUC */
#define RKBS  BIT(4) /*(W) Reset KBS */
//#define --            BIT(3)  /* Reserved */
//#define --            BIT(2)  /* Reserved */
#define RCIR  BIT(1) /*(W) Reset CIR */
//#define --            BIT(0)  /* Reserved */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Reset Control 3 */
#define RSTC3 ECReg(EC_Register_Base_Address + 0x2009)
//----------------------------------------------------------------------------
//#define --            BIT(7)  /* Reserved */
//#define --            BIT(6)  /* Reserved */
//#define --            BIT(5)  /* Reserved */
#define RPS21 BIT(4) /*(W) Reset PS/2 Channel 1 */
/*
 * To reset the logic of PS/2 shared with
 * all channels, write 1111b to bit 7-4 at the
 * same time and writing 0111b is reserved.
 */

#define RSMBD BIT(3) /*(W) Reset SMBus Channel D */
#define RSMBC BIT(2) /*(W) Reset SMBus Channel C */
#define RSMBB BIT(1) /*(W) Reset SMBus Channel B */
#define RSMBA BIT(0) /*(W) Reset SMBus Channel A */
/*
 * To reset the logic of SMBus shared with
 * all channels, write 1111b to bit 3-0 at
 * the same time and writing 0111b is reserved.
 */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Reset Control 4 */
#define RSTC4 ECReg(EC_Register_Base_Address + 0x2011)
//----------------------------------------------------------------------------
#define RCEC0 BIT(7) /*(W) Reset CEC0*/
//#define --            BIT(6)  /* Reserved*/
//#define --            BIT(5)  /* Reserved*/
#define RPECI BIT(4) /*(W) Reset PECI*/
//#define --            BIT(3)  /* Reserved*/
#define RUART BIT(2) /*(W) Reset UART*/
//#define --            BIT(1)  /* Reserved*/
#define RSPI  BIT(0) /*(W) Reset SPI*/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Reset Control 5 */
#define RSTC5 ECReg(EC_Register_Base_Address + 0x2020)
//----------------------------------------------------------------------------
//#define --            BIT(7)  /* Reserved */
//#define --            BIT(6)  /* Reserved */
//#define --            BIT(5)  /* Reserved */
#define RCRYPTO BIT(4) /*(W) Reset Cryptogrephic Engine */
#define RSMBSA  BIT(3) /*(W) Reset SMBus Channel Slave A */
#define RSMBSB  BIT(2) /*(W) Reset SMBus Channel Slave B */
#define RSMBSC  BIT(1) /*(W) Reset SMBus Channel Slave C */
//#define --            BIT(0)  /* Reserved */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Reset Control 6 */
#define RSTC6 ECReg(EC_Register_Base_Address + 0x2029)
//----------------------------------------------------------------------------
//#define --            BIT(7)  /* Reserved */
//#define --            BIT(6)  /* Reserved */
//#define --            BIT(5)  /* Reserved */
//#define --            BIT(4)  /* Reserved */
//#define --            BIT(3)  /* Reserved */
#define RCEC1  BIT(2) /*(W) Reset CEC1 */
#define RSMBF  BIT(1) /*(W) Reset SMBus Channel F */
#define RSMBE  BIT(0) /*(W) Reset SMBus Channel E */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Reset Control DMMC */
#define RSTDMMC ECReg(EC_Register_Base_Address + 0x2010)
//----------------------------------------------------------------------------
// 0: Feature belongs to the EC side. For its Clock, refer AUTOCG(auto clock gating)
// 1: Feature belongs to the Host side. It will be reset during Host Domain reset.
//    Its clock is off if VCC is off.
//#define --            BIT(7)  /* Reserved */
//#define --            BIT(6)  /* Reserved */
//#define --            BIT(5)  /* Reserved */
#define PECISD  BIT(4) /*(R/W) PECI Side (0) */
#define UART1SD BIT(3) /*(R/W) UART1 Side (0) */
#define UART2SD BIT(2) /*(R/W) UART2 Side (0) */
#define SSPISD  BIT(1) /*(R/W) SSPI Side (1) */
#define CIRSD   BIT(0) /*(R/W) CIR Side (1) */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Reset Control Host Side */
#define RSTCH ECReg(EC_Register_Base_Address + 0x200E)
//----------------------------------------------------------------------------
#define RSTPNP  BIT(2) /*(W) Reset PNPCFG */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Base Address Select */
#define BADRSEL ECReg(EC_Register_Base_Address + 0x200A)
//----------------------------------------------------------------------------
//BADRSEL[1:0] BADDR1-0 // (R/W) Base Address
enum _GCTRL_BADSEL_enum
{
	GCTRL_PNPCFG_2E_2F = 0x00,  //0
	GCTRL_PNPCFG_4E_4F,         //1
	GCTRL_PNPCFG_SWCBA,         //2 Determined by EC domain reg SWCBALR and SWCBAHR
	GCTRL_PNPCFG_nop,           //3 Reserved
};
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Wait Next Clock Rising */ // (W)
#define WNCKR ECReg(EC_Register_Base_Address + 0x200B)
//----------------------------------------------------------------------------
// Writing 00h to this reg and the CPU PC(program counter) will be paused
// until the next low to high transition of 65.536khz clock.
// 01h~ FFh : reserved.
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Special Control 1 */
#define SPCTRL1 ECReg(EC_Register_Base_Address + 0x200D)
//----------------------------------------------------------------------------
#define P80LEN	BIT(7) /*(R/W) P80 Enable */
#define ACP80	BIT(6) /*(R/W) Accept Port 80h cycle */
#define ACP81	BIT(3) /*(R/W) Accept Port 81h cycle */

//SPCTRL1[1:0] I2ECCTRL // (R/W) I2EC Control
enum _GCTRL_I2ECCTRLL_enum
{
	GCTRL_I2EC_Disable = 0x00,  //0
	GCTRL_I2EC_nop,             //1 Reserved
	GCTRL_I2EC_ReadOnly,        //2
	GCTRL_I2EC_Read_Write,      //3
};
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Special Control 2 */
#define SPCTRL2 ECReg(EC_Register_Base_Address + 0x2012)
//----------------------------------------------------------------------------
#define PI2ECEN  BIT(0) /*(R/W) Port I2EC enable */
// 1: Decode I2EC cycles via address I2EC_XADDR.
// 0: Otherwise.
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Special Control 3 */
#define SPCTRL3 ECReg(EC_Register_Base_Address + 0x2016)
//----------------------------------------------------------------------------
#define ESPIP80CM  BIT(5) /*(R/W) eSPI Port80 Catch Mode */
// 1: It is capaable of catching the data of eSPI IO write cycle with address 80h.
// 0: Disable.
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Special Control 4 */
#define SPCTRL4 ECReg(EC_Register_Base_Address + 0x201C)
//----------------------------------------------------------------------------
#define LRSIPDR     BIT(3) /*(R/WC) Last Reset Source is Pre-defined Reset */
#define LRSIWR      BIT(2) /*(R/WC) Last Reset Source is Warm Reset */
#define LRSIPWRSWTR BIT(1) /*(R/WC) Last Reset Source is PWRSW Timeout Reset */
#define LRSIPGWR    BIT(0) /*(R/WC) Last Reset Source is Power Good Watch Reset */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Special Control 5 */
#define SPCTRL5 ECReg(EC_Register_Base_Address + 0x200C)
//----------------------------------------------------------------------------
#define ECRTCRAM  BIT(4) /*(R/W)ECRTCT RAM Only */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Special Control 6 */
#define SPCTRL6  ECReg(EC_Register_Base_Address + 0x2050)

/* Special Control 7 */
#define SPCTRL7  ECReg(EC_Register_Base_Address + 0x205B)

/* Generate IRQ */
#define GENIRQ ECReg(EC_Register_Base_Address + 0x200F)
//----------------------------------------------------------------------------
//GENIRQ[3:0] GENIRQNUM // (W)  Generate IRQNumber
// Writeing to this field will generate SERIRQ with a Specified number.
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Port I2EC High-Byte Register */ // (R/W)
#define PI2ECH ECReg(EC_Register_Base_Address + 0x2014)

/* Port I2EC Low-Byte Register */ // (R/W)
#define PI2ECL ECReg(EC_Register_Base_Address + 0x2015)


/* BRAM Interrupt Address 0 Register */ // (R/W)
#define BINTADDR0R ECReg(EC_Register_Base_Address + 0x2019)

/* BRAM Interrupt Address 1 Register */ // (R/W)
#define BINTADDR1R ECReg(EC_Register_Base_Address + 0x201A)

/* BRAM Interrupt Control Register */
#define BINTCTRLR ECReg(EC_Register_Base_Address + 0x201B)
//----------------------------------------------------------------------------
#define BINTA1MSTS  BIT(5) /*(R/WC) BRAM Interrupt Address 1 Match Status */
#define BINTA0MSTS  BIT(4) /*(R/WC) BRAM Interrupt Address 0 Match Status */
#define BINTA1EN    BIT(1) /*(R/W) BRAM Interrupt Address 1 Enable */
#define BINTA0EN    BIT(0) /*(R/W) BRAM Interrupt Address 0 Enable */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Port 80h/81h Status Register */
#define P80H81HSR ECReg(EC_Register_Base_Address + 0x2030)
//----------------------------------------------------------------------------
#define UDP1RS     BIT(3) /*(R/WC) User-Defined Port 1 Receive Status */
#define UDP0RS     BIT(2) /*(R/WC) User-Defined Port 0 Receive Status */
#define P80H81HP82H83HRS    BIT(1) /*(R/WC) Port 80h/81h or 82h/83h Receive Status */
#define P80H81HRS  BIT(0) /*(R/WC) Port 80h/81h Receive Status */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Port 80h Data Register */ // (R)
#define P80HDR ECReg(EC_Register_Base_Address + 0x2031)

/* Port 81h Data Register */ // (R)
#define P81HDR ECReg(EC_Register_Base_Address + 0x2032)

/* Port 82h Data Register */ // (R)
#define P82HDR ECReg(EC_Register_Base_Address + 0x2051)

/* Port 83h Data Register */ // (R)
#define P83HDR ECReg(EC_Register_Base_Address + 0x2052)

/* User-Defined Port 0 Data Register */ // (R)
#define UDP0DR ECReg(EC_Register_Base_Address + 0x2053)

/* User-Defined Port 1 Data Register */ // (R)
#define UDP1DR ECReg(EC_Register_Base_Address + 0x2054)

/* User-Defined Port 0 Base Address Bits[7:0] */ // (R/W)
#define UDP0BALR  ECReg(EC_Register_Base_Address + 0x2055)

/* User-Defined Port 0 Base Address Bits[15:8] */ // (R/W)
#define UDP0BAHR  ECReg(EC_Register_Base_Address + 0x2056)

/* User-Defined Port 1 Base Address Bits[7:0] */ // (R/W)
#define UDP1BALR  ECReg(EC_Register_Base_Address + 0x2057)

/* User-Defined Port 1 Base Address Bits[15:8] */ // (R/W)
#define UDP1BAHR  ECReg(EC_Register_Base_Address + 0x2058)

/* E-Flash Write Protection Non-EC path Register */
#define EFNECWP  ECReg(EC_Register_Base_Address + 0x204B)
//----------------------------------------------------------------------------
#define EFNECWP7  BIT(7) /*(R/W) 8th 1K-byte block / 4K-byte block */
#define EFNECWP6  BIT(6) /*(R/W) 7th 1K-byte block / 4K-byte block */
#define EFNECWP5  BIT(5) /*(R/W) 6th 1K-byte block / 4K-byte block */
#define EFNECWP4  BIT(4) /*(R/W) 5th 1K-byte block / 4K-byte block */
#define EFNECWP3  BIT(3) /*(R/W) 4th 1K-byte block / 4K-byte block */
#define EFNECWP2  BIT(2) /*(R/W) 3rd 1K-byte block / 4K-byte block */
#define EFNECWP1  BIT(1) /*(R/W) 2nd 1K-byte block / 4K-byte block */
#define EFNECWP0  BIT(0) /*(R/W) Eflash <= 256K : The User code topmost 1st 1K-byte block is Write-Protected */
/*      Eflash >= 256K : The User code topmost 1st 4K-byte block is Write-Protected */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* E-Flash Read Protection Non-EC path Register */
#define EFNECRP  ECReg(EC_Register_Base_Address + 0x204C)
//----------------------------------------------------------------------------
#define EFNECRP7  BIT(7) /*(R/W) 8th 1K-byte block / 4K-byte block */
#define EFNECRP6  BIT(6) /*(R/W) 7th 1K-byte block / 4K-byte block */
#define EFNECRP5  BIT(5) /*(R/W) 6th 1K-byte block / 4K-byte block */
#define EFNECRP4  BIT(4) /*(R/W) 5th 1K-byte block / 4K-byte block */
#define EFNECRP3  BIT(3) /*(R/W) 4th 1K-byte block / 4K-byte block */
#define EFNECRP2  BIT(2) /*(R/W) 3rd 1K-byte block / 4K-byte block */
#define EFNECRP1  BIT(1) /*(R/W) 2nd 1K-byte block / 4K-byte block */
#define EFNECRP0  BIT(0) /*(R/W) Eflash <= 256K : The User code topmost 1st 1K-byte block is Read-Protected */
/*      Eflash >= 256K : The User code topmost 1st 4K-byte block is Read-Protected */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Port1 I2EC High-Byte Port1_I2EC[15:8] */ // (R/W)
#define P1I2ECH  ECReg(EC_Register_Base_Address + 0x2059)

/* Port1 I2EC Low-Byte Port1_I2EC[7:0] */ // (R/W)
#define P1I2ECL  ECReg(EC_Register_Base_Address + 0x205A)

#define SPCTRL8  ECReg(EC_Register_Base_Address + 0x2046)
#define SCR0BAR  ECReg(EC_Register_Base_Address + 0x2047)

#endif // } EC_Chip_IT513xx