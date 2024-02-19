/*
 * ****************************************************************************
 * (28xxh) Extern Serial Port (UART2)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{


#define REG_UART2_BASE (EC_Register_Base_Address + 0x2800) 

/* Receiver Buffer Register */ // (R) : UART1_LCR.bit7(DLAB) = 0
#define UART2_RBR ECReg(EC_Register_Base_Address + 0x2800)
/* Transmitter Holding Register */ // (W) UART1_LCR.bit7(DLAB) = 0
#define UART2_THR ECReg(EC_Register_Base_Address + 0x2800)

/* Interrupt Enable Register */ // UART1_LCR.bit7(DLAB) = 0
#define UART2_IER ECReg(EC_Register_Base_Address + 0x2801)
//----------------------------------------------------------------------------
#define UART2IER_EMSI    BIT(3) /*(R/W) Enable Modem Status Interrupt */
#define UART2IER_ERLSI   BIT(2) /*(R/W) Enable Received Line Status Interrupt */
#define UART2IER_ETHREI  BIT(1) /*(R/W) Enable Transmitter Holding Register Empty Interrupt */
#define UART2IER_ERDVI   BIT(0) /*(R/W) Enable Received Data Available Interrupt */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Divisor setting could reference Table7-39, Baud Rate */
/* Divisor Latch LSB Register */ // (R/W) UART1_LCR.bit7(DLAB) = 1
#define UART2_DLL ECReg(EC_Register_Base_Address + 0x2800)

/* Divisor Latch MSB Register */ // (R/W) UART1_LCR.bit7(DLAB) = 1
#define UART2_DLM ECReg(EC_Register_Base_Address + 0x2801)


/* Interrupt Identification Register */ // (R) 
#define UART2_IIR ECReg(EC_Register_Base_Address + 0x2802)
//----------------------------------------------------------------------------
#define UART2IIR_IIR7    BIT(7) /*(R) These bit are set when FCR[0] is equal to 1 */
#define UART2IIR_IIR6    BIT(6) /*(R) These bit are set when FCR[0] is equal to 1 */
#define UART2IIR_IIR5    BIT(5) /*(R) Always logic 0 */
#define UART2IIR_IIR4    BIT(4) /*(R) Always logic 0 */
/* Bit 3:0 , it could check Table7-38 Interrupt Control Functions */
#define UART2IIR_IIR3    BIT(3) /*(R) Non-FIFO mode Always logic 0 ,FIFO mode :IIR3 & IIR2 logic 1 when a time-out interrupt is pending */
#define UART2IIR_IIR2    BIT(2) /*(R) the identify the highest priority pending interrupt */
#define UART2IIR_IIR1    BIT(1) /*(R) the identify the highest priority pending interrupt  */
#define UART2IIR_IIR0    BIT(0) /*(R) logic 0 : indicate a pending interrupt in either a hard-wired prioritized or a polled environment. */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* FIFO Control Register */ // (W) 
#define UART2_FCR ECReg(EC_Register_Base_Address + 0x2802)
//----------------------------------------------------------------------------
#define UART2FCR_FCR7    BIT(7) /*(W) FIFO Control Reg */
#define UART2FCR_FCR6    BIT(6) /*(W) FIFO Control Reg */
enum _UART2_FCR_enum {    //FCR[7:6] 
   CnstUART2_FIFO_Trigger_Level_1B = 0x00, //0
   CnstUART2_FIFO_Trigger_Level_4B = 0x40, //1
   CnstUART2_FIFO_Trigger_Level_8B = 0x80, //2
   CnstUART2_FIFO_Trigger_Level_16B= 0xC0, //3
	}; 
#define UART2FCR_5       BIT(5) /*(W) Reserved */
#define UART2FCR_4       BIT(4) /*(W) Reserved */
#define UART2FCR_3       BIT(3) /*(W) Reserved */
#define UART2FCR_xFRST   BIT(2) /*(W) the identify the highest priority pending interrupt */
#define UART2FCR_RFRST   BIT(1) /*(W) the identify the highest priority pending interrupt  */
#define UART2FCR_FEN     BIT(0) /*(W) logic 0 : indicate a pending interrupt in either a hard-wired prioritized or a polled environment. */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Line Control Register */
#define UART2_LCR ECReg(EC_Register_Base_Address + 0x2803)
//----------------------------------------------------------------------------
#define UART2LCR_DLAB    BIT(7) /*(R/W) Divisor Latch Access Bit */
#define UART2LCR_BREAK   BIT(6) /*(R/W) Break Control */
#define UART2LCR_SP      BIT(5) /*(R/W) Stick Parity Bit */
#define UART2LCR_EPS     BIT(4) /*(R/W) Even Parity Select */
#define UART2LCR_PEN     BIT(3) /*(R/W) Parity Enable */
#define UART2LCR_STB     BIT(2) /*(R/W) Stop Bit Select */
#define UART2LCR_WLS1    BIT(1) /*(R/W) Word Length Select Bit1 */
#define UART2LCR_WLS2    BIT(0) /*(R/W) Word Length Select Bit0 */
enum _UART2_LCR_enum {   //LCR[2:0]
   CnstUART2_Length5bit_stop1bit = 0x00, //0
   CnstUART2_Length6bit_stop1bit,        //1
   CnstUART2_Length7bit_stop1bit,        //2
   CnstUART2_Length8bit_stop1bit,        //3
   CnstUART2_Length5bit_stop1_5bit,      //4
   CnstUART2_Length6bit_stop2bit,        //5
   CnstUART2_Length7bit_stop2bit,        //6
   CnstUART2_Length8bit_stop2bit,        //7
	}; 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Modem Control Register */
#define UART2_MCR ECReg(EC_Register_Base_Address + 0x2804)
//----------------------------------------------------------------------------
#define UART2MCR_7       BIT(7) /*(R) Reserved */
#define UART2MCR_6       BIT(6) /*(R) Reserved */
#define UART2MCR_5       BIT(5) /*(R) Reserved */
#define UART2MCR_Loop    BIT(4) /*(R/W) This bit provides a loopback feature for the diagnostic test of the serial channel when it is set high */
#define UART2MCR_Out2    BIT(3) /*(R/W) 1 : The enable the serial port interrupt output */
#define UART2MCR_Out1    BIT(2) /*(-)  This bit does not have an output pin and can not R/W by the processor */
#define UART2MCR_RTS     BIT(1) /*(R/W) Request To Send */
#define UART2MCR_DTR     BIT(0) /*(R/W) Data Terminal Ready */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Line Status Register */
#define UART2_LSR ECReg(EC_Register_Base_Address + 0x2805)
//----------------------------------------------------------------------------
#define UART2LSR_ERF    BIT(7) /*(R/W) Error In RCVR FIFO */
#define UART2LSR_TEMT   BIT(6) /*(R  ) Transmitter Empty */
#define UART2LSR_THRE   BIT(5) /*(R  ) Transmitter Holding Reg Empty */
#define UART2LSR_BI     BIT(4) /*(R/W) Break Interrupt */
#define UART2LSR_FE     BIT(3) /*(RC)  Framing Error */
#define UART2LSR_PE     BIT(2) /*(RC)  Parity Error */
#define UART2LSR_OE     BIT(1) /*(RC)  Overrun Error */
#define UART2LSR_DR     BIT(0) /*(R/W) Data Ready */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Modem Status Register */
#define UART2_MSR ECReg(EC_Register_Base_Address + 0x2806)
//----------------------------------------------------------------------------
#define UART2MSR_DCD    BIT(7) /*(R  ) DCD# : Data Carrier Detect */
#define UART2MSR_RI     BIT(6) /*(R  ) RI#  : Ring Indicator */
#define UART2MSR_DSR    BIT(5) /*(R  ) DSR# : Data Set Ready */
#define UART2MSR_CTS    BIT(4) /*(R  ) CTS# : Clear to Send  */
#define UART2MSR_DDCD   BIT(3) /*(R/W) Delta Data Carrier Detect */
#define UART2MSR_TERI   BIT(2) /*(R/W) Trailing Edge of Ring Indicator */
#define UART2MSR_DDSR   BIT(1) /*(R/W) Delta Data Set Ready */
#define UART2MSR_DCTS   BIT(0) /*(R/W) Delta Clear to Send  */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Scratch Pad Register */ // (R/W) 
#define UART2_SCR ECReg(EC_Register_Base_Address + 0x2807)

/* EC Serial Port Mode Register */
#define UART2_ECSPMR ECReg(EC_Register_Base_Address + 0x2808)
//----------------------------------------------------------------------------
#define UART2ECSPMR_ECHS   BIT(1) /*(R/W) EC High Speed Select */
#define UART2ECSPMR_STBM   BIT(0) /*(R/W) Start Bit Mode  */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

#endif // } EC_Chip_IT513xx