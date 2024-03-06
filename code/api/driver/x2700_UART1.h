/*
 * ****************************************************************************
 * (27xxh) Extern Serial Port (UART1)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{

#define REG_UART1_BASE (EC_Register_Base_Address + 0x2700)

/* Receiver Buffer Register */ // (R) : UART1_LCR.bit7(DLAB) = 0
#define UART1_RBR ECReg(EC_Register_Base_Address + 0x2700)
/* Transmitter Holding Register */ // (W) UART1_LCR.bit7(DLAB) = 0
#define UART1_THR ECReg(EC_Register_Base_Address + 0x2700)

/* Interrupt Enable Register */ // UART1_LCR.bit7(DLAB) = 0
#define UART1_IER ECReg(EC_Register_Base_Address + 0x2701)
//----------------------------------------------------------------------------
#define UART1IER_EMSI    BIT(3) /*(R/W) Enable Modem Status Interrupt */
#define UART1IER_ERLSI   BIT(2) /*(R/W) Enable Received Line Status Interrupt */
#define UART1IER_ETHREI  BIT(1) /*(R/W) Enable Transmitter Holding Register Empty Interrupt */
#define UART1IER_ERDVI   BIT(0) /*(R/W) Enable Received Data Available Interrupt */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Divisor setting could reference Table7-39, Baud Rate */
/* Divisor Latch LSB Register */ // (R/W) UART1_LCR.bit7(DLAB) = 1
#define UART1_DLL ECReg(EC_Register_Base_Address + 0x2700)

/* Divisor Latch MSB Register */ // (R/W) UART1_LCR.bit7(DLAB) = 1
#define UART1_DLM ECReg(EC_Register_Base_Address + 0x2701)


/* Interrupt Identification Register */ // (R)
#define UART1_IIR ECReg(EC_Register_Base_Address + 0x2702)
//----------------------------------------------------------------------------
#define UART1IIR_IIR7    BIT(7) /*(R) These bit are set when FCR[0] is equal to 1 */
#define UART1IIR_IIR6    BIT(6) /*(R) These bit are set when FCR[0] is equal to 1 */
#define UART1IIR_IIR5    BIT(5) /*(R) Always logic 0 */
#define UART1IIR_IIR4    BIT(4) /*(R) Always logic 0 */
/* Bit 3:0 , it could check Table7-38 Interrupt Control Functions */
#define UART1IIR_IIR3    BIT(3) /*(R) Non-FIFO mode Always logic 0 ,FIFO mode :IIR3 & IIR2 logic 1 when a time-out interrupt is pending */
#define UART1IIR_IIR2    BIT(2) /*(R) the identify the highest priority pending interrupt */
#define UART1IIR_IIR1    BIT(1) /*(R) the identify the highest priority pending interrupt  */
#define UART1IIR_IIR0    BIT(0) /*(R) logic 0 : indicate a pending interrupt in either a hard-wired prioritized or a polled environment. */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* FIFO Control Register */ // (W)
#define UART1_FCR ECReg(EC_Register_Base_Address + 0x2702)
//----------------------------------------------------------------------------
#define UART1FCR_FCR7    BIT(7) /*(W) FIFO Control Reg */
#define UART1FCR_FCR6    BIT(6) /*(W) FIFO Control Reg */
enum _UART1_FCR_enum      //FCR[7:6]
{
	CnstUART1_FIFO_Trigger_Level_1B = 0x00, //0
	CnstUART1_FIFO_Trigger_Level_4B = 0x40, //1
	CnstUART1_FIFO_Trigger_Level_8B = 0x80, //2
	CnstUART1_FIFO_Trigger_Level_16B = 0xC0, //3
};
#define UART1FCR_5       BIT(5) /*(W) Reserved */
#define UART1FCR_4       BIT(4) /*(W) Reserved */
#define UART1FCR_3       BIT(3) /*(W) Reserved */
#define UART1FCR_xFRST   BIT(2) /*(W) the identify the highest priority pending interrupt */
#define UART1FCR_RFRST   BIT(1) /*(W) the identify the highest priority pending interrupt  */
#define UART1FCR_FEN     BIT(0) /*(W) logic 0 : indicate a pending interrupt in either a hard-wired prioritized or a polled environment. */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Line Control Register */
#define UART1_LCR ECReg(EC_Register_Base_Address + 0x2703)
//----------------------------------------------------------------------------
#define UART1LCR_DLAB    BIT(7) /*(R/W) Divisor Latch Access Bit */
#define UART1LCR_BREAK   BIT(6) /*(R/W) Break Control */
#define UART1LCR_SP      BIT(5) /*(R/W) Stick Parity Bit */
#define UART1LCR_EPS     BIT(4) /*(R/W) Even Parity Select */
#define UART1LCR_PEN     BIT(3) /*(R/W) Parity Enable */
#define UART1LCR_STB     BIT(2) /*(R/W) Stop Bit Select */
#define UART1LCR_WLS1    BIT(1) /*(R/W) Word Length Select Bit1 */
#define UART1LCR_WLS2    BIT(0) /*(R/W) Word Length Select Bit0 */
enum _UART1_LCR_enum     //LCR[2:0]
{
	CnstUART1_Length5bit_stop1bit = 0x00, //0
	CnstUART1_Length6bit_stop1bit,        //1
	CnstUART1_Length7bit_stop1bit,        //2
	CnstUART1_Length8bit_stop1bit,        //3
	CnstUART1_Length5bit_stop1_5bit,      //4
	CnstUART1_Length6bit_stop2bit,        //5
	CnstUART1_Length7bit_stop2bit,        //6
	CnstUART1_Length8bit_stop2bit,        //7
};
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Modem Control Register */
#define UART1_MCR ECReg(EC_Register_Base_Address + 0x2704)
//----------------------------------------------------------------------------
#define UART1MCR_7       BIT(7) /*(R) Reserved */
#define UART1MCR_6       BIT(6) /*(R) Reserved */
#define UART1MCR_5       BIT(5) /*(R) Reserved */
#define UART1MCR_Loop    BIT(4) /*(R/W) This bit provides a loopback feature for the diagnostic test of the serial channel when it is set high */
#define UART1MCR_Out2    BIT(3) /*(R/W) 1 : The enable the serial port interrupt output */
#define UART1MCR_Out1    BIT(2) /*(-)  This bit does not have an output pin and can not R/W by the processor */
#define UART1MCR_RTS     BIT(1) /*(R/W) Request To Send */
#define UART1MCR_DTR     BIT(0) /*(R/W) Data Terminal Ready */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Line Status Register */
#define UART1_LSR ECReg(EC_Register_Base_Address + 0x2705)
//----------------------------------------------------------------------------
#define UART1LSR_ERF    BIT(7) /*(R/W) Error In RCVR FIFO */
#define UART1LSR_TEMT   BIT(6) /*(R  ) Transmitter Empty */
#define UART1LSR_THRE   BIT(5) /*(R  ) Transmitter Holding Reg Empty */
#define UART1LSR_BI     BIT(4) /*(R/W) Break Interrupt */
#define UART1LSR_FE     BIT(3) /*(RC)  Framing Error */
#define UART1LSR_PE     BIT(2) /*(RC)  Parity Error */
#define UART1LSR_OE     BIT(1) /*(RC)  Overrun Error */
#define UART1LSR_DR     BIT(0) /*(R/W) Data Ready */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Modem Status Register */
#define UART1_MSR ECReg(EC_Register_Base_Address + 0x2706)
//----------------------------------------------------------------------------
#define UART1MSR_DCD    BIT(7) /*(R  ) DCD# : Data Carrier Detect */
#define UART1MSR_RI     BIT(6) /*(R  ) RI#  : Ring Indicator */
#define UART1MSR_DSR    BIT(5) /*(R  ) DSR# : Data Set Ready */
#define UART1MSR_CTS    BIT(4) /*(R  ) CTS# : Clear to Send  */
#define UART1MSR_DDCD   BIT(3) /*(R/W) Delta Data Carrier Detect */
#define UART1MSR_TERI   BIT(2) /*(R/W) Trailing Edge of Ring Indicator */
#define UART1MSR_DDSR   BIT(1) /*(R/W) Delta Data Set Ready */
#define UART1MSR_DCTS   BIT(0) /*(R/W) Delta Clear to Send  */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Scratch Pad Register */ // (R/W)
#define UART1_SCR ECReg(EC_Register_Base_Address + 0x2707)

/* EC Serial Port Mode Register */
#define UART1_ECSPMR ECReg(EC_Register_Base_Address + 0x2708)
//----------------------------------------------------------------------------
#define UART1ECSPMR_ECHS   BIT(1) /*(R/W) EC High Speed Select */
#define UART1ECSPMR_STBM   BIT(0) /*(R/W) Start Bit Mode  */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

									#define DBG_UART_SCON	ECReg(EC_Register_Base_Address + 0x3701)
#define DBG_UART_TH1R 	ECReg(EC_Register_Base_Address + 0x3702)
#define DBG_UART_TL1R 	ECReg(EC_Register_Base_Address + 0x3703)
#define DBG_UART_SBUFR 	ECReg(EC_Register_Base_Address + 0x3704)
#define DBG_UART_SCTRL 	ECReg(EC_Register_Base_Address + 0x3705)
#define DBG_UART_TMOD 	ECReg(EC_Register_Base_Address + 0x3706)
#define DBG_UART_TCON	ECReg(EC_Register_Base_Address + 0x3707)
#define DBG_UART_CKCON	ECReg(EC_Register_Base_Address + 0x3708)
#endif // } EC_Chip_IT513xx