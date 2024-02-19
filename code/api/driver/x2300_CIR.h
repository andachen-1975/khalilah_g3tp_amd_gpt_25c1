/*
 * ****************************************************************************
 * (23xxh) Consumer IR (CIR)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{

/* CIR Data Register */ // (R/W)
#define C0DR ECReg(EC_Register_Base_Address + 0x2300)

/* CIR Master Control Register */
#define C0MSTCR ECReg(EC_Register_Base_Address + 0x2301)
//----------------------------------------------------------------------------
#define CIR_CTXSEL  BIT(7) /*(R/W) CTX Channel Select 0:CTX0  1:CTX1 */
#define CIR_CRXSEL  BIT(6) /*(R/W) CRX Channel Select 0:CRX0  1:CRX1 */
#define CIR_ILSEL   BIT(5) /*(R/W) Internal Loopback Select */
#define CIR_ILE     BIT(4) /*(R/W) Internal Loopback Enable */
#define CIR_FIFOTL1 BIT(3) /*(R/W) FIFO Threshold Level */
#define CIR_FIFOTL0 BIT(2) /*(R/W) FIFO Threshold Level */
//C0MSTCR[3:2] CIR_FIFOTLx // (R/W) FIFO Threshold Level
enum _CIR_FIFOThreshold_enum {  
   CIR_FIFOTL_1  = 0x00,  //0   
   CIR_FIFOTL_7  = 0x04,  //1 
   CIR_FIFOTL_17 = 0x08,  //2
   CIR_FIFOTL_25 = 0x0C,  //3
   }; 
#define CIR_FIFOCLR BIT(1) /*(R/W) FIFO Clear */
#define CIR_RESET   BIT(0) /*(R/W) RESET */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* CIR Interrupt Enable Register */
#define C0IER ECReg(EC_Register_Base_Address + 0x2302)
//----------------------------------------------------------------------------
#define CIR_IEC    BIT(7) /*(R/W) Interrupt Enable Function Control */
#define CIR_WCIT   BIT(6) /*(R/W) Wakeup-Code Interrupt Type */
#define CIR_RFOIE  BIT(2) /*(R/W) Receiver FIFO OVerrun Interrupt Enable */
#define CIR_RDAIE  BIT(1) /*(R/W) Receiver Data Available Interrupt Enable */
#define CIR_TLDLIE BIT(0) /*(R/W) Transmitter Low Data Level Interrupt Enable */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* CIR Interrupt Identification Register */
#define C0IIR ECReg(EC_Register_Base_Address + 0x2303)
//----------------------------------------------------------------------------
#define CIR_NIP     BIT(7) /*(R) No Interrupt Pending */
#define CIR_RXCPLEI BIT(3) /*(R) Receiver Carreir Period Learning Error Interrupt Status*/
#define CIR_RFOI    BIT(2) /*(R) Receiver FIFO OVerrun Interrupt Status */
#define CIR_RDAI    BIT(1) /*(R) Receiver Data Available Interrupt Status */
#define CIR_TLDLI   BIT(0) /*(R) Transmitter Low Data Level Interrupt Status */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* CIR Carrier Frequency Register */
#define C0CFR ECReg(EC_Register_Base_Address + 0x2304)
//----------------------------------------------------------------------------
#define CIR_HCFS BIT(5) /*(R/W) High-Speed Carrier Frequency Select */
//C0CFR[4:0] CFQ // (R/W) Carrier Frequency /default CIR_CFQ_38khz
enum _CIR_CFQ_enum {  
   CIR_CFQ_27khz  = 0x00,  //00(0x00)
   CIR_CFQ_28khz,          //01(0x01)   
   CIR_CFQ_29khz,          //02(0x02)  
   CIR_CFQ_30khz,          //03(0x03) // if HCFS = 1 -> 400kHz   
   CIR_CFQ_31khz,          //04(0x04)   
   CIR_CFQ_32khz,          //05(0x05)   
   CIR_CFQ_33khz,          //06(0x06)   
   CIR_CFQ_34khz,          //07(0x07)   
   CIR_CFQ_35khz,          //08(0x08) // if HCFS = 1 -> 450kHz     
   CIR_CFQ_36khz,          //09(0x09)   
   CIR_CFQ_37khz,          //10(0x0A)   
   CIR_CFQ_38khz,          //11(0x0B) // if HCFS = 1 -> 480kHz    
   CIR_CFQ_39khz,          //12(0x0C)  
   CIR_CFQ_40khz,          //13(0x0D) // if HCFS = 1 -> 500kHz     
   CIR_CFQ_41khz,          //14(0x0E)   
   CIR_CFQ_42khz,          //15(0x0F)   
   CIR_CFQ_43khz,          //16(0x10)   
   CIR_CFQ_44khz,          //17(0x11)  
   CIR_CFQ_45khz,          //18(0x12)   
   CIR_CFQ_46khz,          //19(0x13)   
   CIR_CFQ_47khz,          //20(0x14)   
   CIR_CFQ_48khz,          //21(0x15)   
   CIR_CFQ_49khz,          //22(0x16)   
   CIR_CFQ_50khz,          //23(0x17)   
   CIR_CFQ_51khz,          //24(0x18)   
   CIR_CFQ_52khz,          //25(0x19)   
   CIR_CFQ_53khz,          //26(0x1A)   
   CIR_CFQ_54khz,          //27(0x1B)   
   CIR_CFQ_55khz,          //28(0x1C)   
   CIR_CFQ_56khz,          //29(0x1D)   
   CIR_CFQ_57khz,          //30(0x1E)   
   CIR_CFQ_58khz,          //31(0x1F) 
   }; 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* CIR Receive Control Register */
#define C0RCR ECReg(EC_Register_Base_Address + 0x2305)
//----------------------------------------------------------------------------
#define CIR_RXEN   BIT(7) /*(R/W) Receiver Enable */
#define	CIR_RXCPLE BIT(6) /*(R/W) Receiver Carrier Period Learning Enable */
#define CIR_RDWOS  BIT(5) /*(R/W) Receiver Data Without Sync. */
#define CIR_RXEND  BIT(4) /*(R/W) Receiver Demodulation Enable */
#define CIR_RXACT  BIT(3) /*(R/WC) Receiver Active */
#define CIR_RXDCR2 BIT(2) /*(R/W) Receiver Demodulation Carrier Range[2] */
#define CIR_RXDCR1 BIT(1) /*(R/W) Receiver Demodulation Carrier Range[1] */
#define CIR_RXDCR0 BIT(0) /*(R/W) Receiver Demodulation Carrier Range[0] */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* CIR Transmitter Register */
#define C0TCR ECReg(EC_Register_Base_Address + 0x2306)
//----------------------------------------------------------------------------
#define	CIR_TXRLE  BIT(6) /*(R/W) Transmitter Run Length Enable */
#define CIR_TXENDF BIT(5) /*(R/W) Transmitter Deferral */
#define CIR_TXMPM1 BIT(4) /*(R/W) Transmiter Modulation Pulse Mode[1] */
#define CIR_TXMPM0 BIT(3) /*(R/W) Transmiter Modulation Pulse Mode[0] */
#define CIR_TXMPW2 BIT(2) /*(R/W) Transmiter Modulation Pulse Width[2] */
#define CIR_TXMPW1 BIT(1) /*(R/W) Transmiter Modulation Pulse Width[1] */
#define CIR_TXMPW0 BIT(0) /*(R/W) Transmiter Modulation Pulse Width[0] */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* CIR for sleep mode */
#define C0SCK ECReg(EC_Register_Base_Address + 0x2307)
//----------------------------------------------------------------------------
#define CIR_DLLOCK BIT(7) /*(R) DLL Lock */
#define CIR_BRCM2  BIT(6) /*(R/W) Baud Rate Count Mode */
#define CIR_BRCM1  BIT(5) /*(R/W) Baud Rate Count Mode */
#define CIR_BRCM0  BIT(4) /*(R/W) Baud Rate Count Mode */
//C0SCK[6:4] BRCM // (R/W) Baud Rate Count Mode
enum _CIR_BRCM_enum {  
   CIR_BRCM_16  = 0x00,  //00 (488us)
   CIR_BRCM_14  = 0x10,  //01 (427us)   
   CIR_BRCM_15  = 0x20,  //02 (457us)   
   CIR_BRCM_18  = 0x30 , //03 (549us)  
   };
#define CIR_DLLTE   BIT(3) /*(R/W) DLL Test Enable */
#define CIR_DLL1P8E BIT(2) /*(R/W) DLL 1.8432M Enable */
#define CIR_TXDCKG  BIT(1) /*(R/WC) TXD Clock Gating */
#define CIR_SCKS    BIT(0) /*(R/W) Slow Clock Select */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* CIR Baud Rate Divisor Low Byte Register */ // (R/W)
#define C0BDLR ECReg(EC_Register_Base_Address + 0x2308)

/* CIR Baud Rate Divisor High Byte Register */ // (R/W)
#define C0BDHR ECReg(EC_Register_Base_Address + 0x2309)

/* CIR Transmitter FIFO Status Register */
#define C0TFSR ECReg(EC_Register_Base_Address + 0x230A)
//----------------------------------------------------------------------------
#define CIR_TXFIFOCLR  BIT(6) /*(R/W) Transmitter FIFO Clear */
#define CIR_TXFBC_Mask 0x3F   /*(R) C0TFSR[5:0] : TXFBC : Transmitter FIFO Byte Count */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* CIR Receiver FIFO Status Register */
#define C0RFSR ECReg(EC_Register_Base_Address + 0x230B)
//----------------------------------------------------------------------------
#define CIR_RXFTO      BIT(7) /*(R) Receiver FIFO Time-out Monitor */
#define CIR_RXFIFOCLR  BIT(6) /*(R/W) Receiver FIFO Clear */
#define CIR_RXFBC_Mask 0x3F   /*(R) C0RFSR[5:0] : RXFBC : Receiver FIFO Byte Count */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* CIR Wakeup Code Set Select Register */
#define C0WCSSR ECReg(EC_Register_Base_Address + 0x230C) // (R/W)
//----------------------------------------------------------------------------
//C0WCSSR[7:5] WUCSI // (R/W) Wake-Up Code Select Index 
//Select the 1~5 Wakeup code set and length to be programmed from C0WCR,C0WCL,C0WpS
enum _CIR_WUCSI_enum {  
   CIR_WUCSI_1  = 0x00,  //00  Select the 1st Wakeup code setting
   CIR_WUCSI_2  = 0x20,  //01  Select the 2nd Wakeup code setting
   CIR_WUCSI_3  = 0x40,  //02  Select the 3th Wakeup code setting
   CIR_WUCSI_4  = 0x60 , //03  Select the 4th Wakeup code setting
   CIR_WUCSI_5  = 0x80 , //04  Select the 5th Wakeup code setting
   };
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* CIR Wakeup Code Length Register */
#define C0WCL ECReg(EC_Register_Base_Address + 0x230D) // (R/W)
//----------------------------------------------------------------------------
//C0WCL[5:0] WCL // (R/W)  WCL[5:0] CIR Wakeup Code Length
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* CIR Wakeup Code Read/Write Register */ // (R/W)
#define C0WCR ECReg(EC_Register_Base_Address + 0x230E)

/* CIR Wakeup Code Power Control/Status Register */
#define C0WPS ECReg(EC_Register_Base_Address + 0x230F)
//----------------------------------------------------------------------------
#define CIR_WCRST    BIT(5) /*(R/W) CIR Wakeup Code Writing Counter Resetting Bit */
#define CIR_RCRST    BIT(4) /*(R/W) CIR Wakeup Code Reading Counter Resetting Bit */
#define CIR_CIRPOII  BIT(2) /*(R/W) CIR Power On/Off Interrupt Identification */
#define CIR_CIRPOIS  BIT(1) /*(R  ) CIR Power On/Off Interrupt Status */
#define CIR_CIRPOSIE BIT(0) /*(R/W) CIR Power On/Off Interrupt Enable */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* CIR Scratch Register */
#define CSCRR ECReg(EC_Register_Base_Address + 0x2310)
//----------------------------------------------------------------------------
#define CIR_PageMode  BIT(7) /*(R/W) Page Mode 0:2-page selected , 1:3-page selected  */
//CSCRR[5:0] SCRB // (R/W) Scratch Bit
//Reading returns the value that was previously written
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

#endif // } EC_Chip_IT513xx