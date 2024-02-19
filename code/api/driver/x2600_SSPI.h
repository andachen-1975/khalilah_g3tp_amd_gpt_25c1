/*
 * ****************************************************************************
 * (26xxh) Serial Peripheral Interface (SSPI)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{

/* SPI Data Register */ // (R/W) 
#define SPIDATA ECReg(EC_Register_Base_Address + 0x2600)

/* SPI Control 1 Register */
#define SPICTRL1 ECReg(EC_Register_Base_Address + 0x2601)
//----------------------------------------------------------------------------
#define CHPOL BIT(7) /*(R/W)  Chip Select Polarity  0:Active Low ,1:Active High */
#define CLPOL BIT(6) /*(R/W) Clock Polarity  0: idle mode is SSCK low    , 1: is SSCK High */
#define CLPHS BIT(5) /*(R/W) Clock Phase  0: Latch Data on 1st SSCK edge , 1: on 2nd SSCK edge */
enum _SPI_ModeSetting_enum {  
   SPI_Mode_0  = 0x00,  //00  SSCK Low -> Idle mode , Latch Rising edge
   SPI_Mode_1  = 0x20,  //01  SSCK Low -> Idle mode , Latch Falling edge
   SPI_Mode_2  = 0x40,  //02  SSCK High -> Idle mode , Latch Rising edge
   SPI_Mode_3  = 0x60 , //03  SSCK High -> Idle mode , Latch Falling edge
   };

#define SCKFREQ2 BIT(4)
#define SCKFREQ1 BIT(3)
#define SCKFREQ0 BIT(2) /*(R/W) SSCK Frequency */
enum _SPI_SSCKFrequency_enum {  
   SPI_Freq_Div2  = 0x00,  //00  1/2(FreqEC or FreqPLL)
   SPI_Freq_Div4  = 0x04,  //01  1/4(FreqEC or FreqPLL)
   SPI_Freq_Div6  = 0x08,  //02  1/6(FreqEC or FreqPLL)
   SPI_Freq_Div8  = 0x0C,  //03  1/8(FreqEC or FreqPLL)
   SPI_Freq_Div10  = 0x10,  //04  1/10(FreqEC or FreqPLL)
   SPI_Freq_Div12  = 0x14,  //05  1/12(FreqEC or FreqPLL)
   SPI_Freq_Div14  = 0x18,  //06  1/14(FreqEC or FreqPLL)
   SPI_Freq_Div16  = 0x1C,  //07  1/16 FreqEC or directly FreqPLL
   };

#define NTREN    BIT(1) /*(R/W) Interrupt Enable */
#define WIRECH0  BIT(0) /*(R/W) Device0 3-Wire Mode, 0: 4-wire, 1: 3-wire */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* SPI Control 2 Register */
#define SPICTRL2 ECReg(EC_Register_Base_Address + 0x2602)
//----------------------------------------------------------------------------
#define HBANK      BIT(7) /*(R/W) Host Side Bank */
#define DEVBUSYPOL BIT(6) /*(R/W) Device Busy Polarity */
#define BYTEWIDTH2 BIT(5)  
#define BYTEWIDTH1 BIT(4)  
#define BYTEWIDTH0 BIT(3) /*(R/W) Byte Width */
enum _SPI_ByteWidth_enum {  
   SPI_ByteWidth_8bit  = 0x00,  //00  1/2(FreqEC or FreqPLL)
   SPI_ByteWidth_1bit  = 0x08,  //01  1/4(FreqEC or FreqPLL)
   SPI_ByteWidth_2bit  = 0x10,  //02  1/6(FreqEC or FreqPLL)
   SPI_ByteWidth_3bit  = 0x18,  //03  1/8(FreqEC or FreqPLL)
   SPI_ByteWidth_4bit  = 0x20,  //04  1/10(FreqEC or FreqPLL)
   SPI_ByteWidth_5bit  = 0x28,  //05  1/12(FreqEC or FreqPLL)
   SPI_ByteWidth_6bit  = 0x30,  //06  1/14(FreqEC or FreqPLL)
   SPI_ByteWidth_7bit  = 0x38,  //07  1/16 FreqEC or directly FreqPLL
   };
#define CHRW       BIT(2) /*(R/W) Channel 1:Read/0:Write Cycle */
#define BLKSEL     BIT(1) /*(R/W) Block Select 0:Non-blocking ,1:blocking */
#define WIRECH1    BIT(0) /*(R/W) Device1 3-Wire Mode, 0: 4-wire, 1: 3-wire */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* SPI Control 3 Register */
#define SPICTRL3 ECReg(EC_Register_Base_Address + 0x2604)
//----------------------------------------------------------------------------
#define SPIINTMOD   BIT(6) /*(R/W) SPI Interrupt Mode 0:Edge-triggered ,1:Level-triggered */
#define BYTEDONEIS  BIT(4) /*(R/WC) Byte Done Interrupt Status */
#define CSPOLSEL    BIT(2) /*(R/W) Chip Select Polarity Select  0:Device1/0 the same , 1:different */
#define CHPOL1      BIT(1) /*(R/W) Chip Select Polarity 1  0:Active Low ,1:Active High */
#define BUSYNOCLK   BIT(0) /*(R/W) No BUSY Clock */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* SPI Control 4 Register */
#define SPICTRL4 ECReg(EC_Register_Base_Address + 0x260E)
//----------------------------------------------------------------------------
#define SPIFIFOFULLIE BIT(5) /*(R/W) FIFO Full Interrupt Enable */
#define SPIFIFOFULLIS BIT(4) /*(R/WC) FIFO Full Interrupt Status */
#define SPIQDUEN1     BIT(1) /*(R/W) Quad/Dual Mode Enable */
#define SPIQDUEN0     BIT(0) /*(R/W) Quad/Dual Mode Enable */
enum _SPI_QuadDualMode_enum {  
   SPI_Mode_Single  = 0x00,  //00 SPI Single mode
   SPI_Mode_Dual,            //01 SPI Dual mode
   SPI_Mode_Quad,            //02 SPI Quad mode
   SPI_Mode_Non,             //03 Reserved
   };
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* SPI Status Register */
#define SPISTS ECReg(EC_Register_Base_Address + 0x2603)
//----------------------------------------------------------------------------
#define WAITBUSYSTART BIT(7) /*(R/WC) Wait Busy Start Signal */
#define DEVBUSY       BIT(6) /*(R  )  Device Busy Signal */
#define TRANEND       BIT(5) /*(R/WC) SPI Transmission End */
#define CH0START      BIT(4) /*(R/WC) Channel 0 Start Signal */
#define CH1START      BIT(3) /*(R/WC) Channel 1 Start Signal */
#define TRANIP        BIT(2) /*(R  )  Transfer In Progress 0: not in progress ,1:progress*/
#define TRANENDIF     BIT(1) /*(R/WC) Transfer End Flag */
#define SPIBUSY       BIT(0) /*(R  )  SPI Busy 0:SPI idle , 1:SPI Busy*/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Chain Control Register */
#define LECC ECReg(EC_Register_Base_Address + 0x2605)
//----------------------------------------------------------------------------
#define CLKSEL     BIT(6) /*(R/W)  Clock Source Selection 0:FreqEC, 1:FreqPLL */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Page Size Register */ //(R/W) 
#define LEPS ECReg(EC_Register_Base_Address + 0x2606)
//----------------------------------------------------------------------------
//LEPS[7:0] PGSZUB[10:3] // (R/W) Page Coutent Size
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* FIFO Base Address Register */ //(R/W) 
#define LEFBA ECReg(EC_Register_Base_Address + 0x2609)
//----------------------------------------------------------------------------
#define BEE       BIT(7) /*(R/W)  Big Endian Enable  0:Little endian , 1:big endian */
//LEFBA[6:0] SFBADDR[14:8] // (R/W) Shared FIFO Base Address
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* FIFO Base Address 2 Register */ //(R/W) 
#define LEFBA2 ECReg(EC_Register_Base_Address + 0x260F)
//----------------------------------------------------------------------------
//LEFBA2[2:0] SFBADDR[17:15] // (R/W) Shared FIFO Base Address
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* FIFO Control Register */
#define LEFC ECReg(EC_Register_Base_Address + 0x260B)
//----------------------------------------------------------------------------
#define GSIIS     BIT(3) /*(R/WC) GSCLK Interrupt Status */
#define TRXBUSY   BIT(2) /*(R  ) FIFO Tx/Rx Status 1: Tx/Rx is progress */
#define W1TTX     BIT(1) /*(R/W) Write 1 to Terminate Tx/Rx FIFO */
#define W1STXF    BIT(0) /*(W  ) Write 1 to Start Tx/Rx FIFO */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* I2GSCLK Middle Point Hook Method A Register */
#define GSMDHKA ECReg(EC_Register_Base_Address + 0x2624)
//----------------------------------------------------------------------------
#define GSEDHKIE  BIT(7) /*(R/W) GSCLK End Point Interrupt Enable */
#define GSEDHK2   BIT(6) /*(R/W) GSCLK End Point Hook Method */
#define GSEDHK1   BIT(5) /*(R/W) GSCLK End Point Hook Method */
#define GSEDHK0   BIT(4) /*(R/W) GSCLK End Point Hook Method */
//GSMDHKA[6:4] GSEDHK[2:0] // (R/W) GSCLK End Point Hook Method
enum _SPI_GSEDHK_enum {  
   SPI_GSEDHK_Disable = 0x00,  //00  
   SPI_GSEDHK_Enable  = 0x40,  //01  
   SPI_GSEDHK_mask    = 0x70,  //02 
   };
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

#endif // } EC_Chip_IT513xx