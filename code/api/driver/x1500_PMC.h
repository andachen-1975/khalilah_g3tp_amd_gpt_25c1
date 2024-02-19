/*
 * ****************************************************************************
 * (15xxh) Power Management Channel (PMC)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{

/* PM1 */
/* Host Interface PM Channel 1 Status */
#define PM1STS ECReg(EC_Register_Base_Address + 0x1500)
//----------------------------------------------------------------------------
#define PM1STS_STS7 BIT(7) /*(R/W) Status Register */
#define PM1STS_STS6 BIT(6) /*(R/W) Status Register */
#define PM1STS_STS5 BIT(5) /*(R/W) Status Register */
#define PM1STS_STS4 BIT(4) /*(R/W) Status Register */
#define PM1STS_A2   BIT(3) /*(R) A2  0b: Data  1b:Command */
#define PM1STS_GPF  BIT(2) /*(R/W) General Purpose Flag */
#define PM1STS_IBF  BIT(1) /*(R) Input Buffer Full */
#define PM1STS_OBF  BIT(0) /*(R) Output Buffer Full */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Interface PM Channel 1 Data Out Port */
#define PM1DO ECReg(EC_Register_Base_Address + 0x1501)

/* Host Interface PM Channel 1 Data Out Port with SCI */
#define PM1DOSCI ECReg(EC_Register_Base_Address + 0x1502)

/* Host Interface PM Channel 1 Data Out Port with SMI */
#define PM1DOSMI ECReg(EC_Register_Base_Address + 0x1503)

/* Host Interface PM Channel 1 Data In Port */
#define PM1DI ECReg(EC_Register_Base_Address + 0x1504)

/* Host Interface PM Channel 1 Data In Port with SCI */
#define PM1DISCI ECReg(EC_Register_Base_Address + 0x1505)

/* Host Interface PM Channel 1 Control */
#define PM1CTL ECReg(EC_Register_Base_Address + 0x1506)
//----------------------------------------------------------------------------
#define PM1CTL_APM   BIT(7) /*(R/W) Enhance PM Mode */
#define PM1CTL_SCINP BIT(6) /*(R/W) SCI# Negative Polarity */
#define PM1CTL_OBFIE BIT(1) /*(R/W) Output Buffer Full Interrupt Enable */
#define PM1CTL_IBFIE BIT(0) /*(R/W) Input Buffer Full Interrupt Enable */

#define CnstPM1CTL_SCIPM_Mask 0x38  /*(R/W) [5:3] SCI# Pulse Mode */
enum _PMC_PM1CTL_SCIPM_enum {  
     CnstPM1CTL_SCIPM_LeveL_Trig = 0x00,        // 000b  Level-Triggered mode
     CnstPM1CTL_SCIPM_Edge_Trig_1cycle = 0x08,  // 001b  Edge-Triggered mode with 1-cycle pulse width
     CnstPM1CTL_SCIPM_Edge_Trig_2cycle = 0x10,  // 010b  Edge-Triggered mode with 2-cycle pulse width
     CnstPM1CTL_SCIPM_Edge_Trig_3cycle = 0x18,  // 011b  Edge-Triggered mode with 4-cycle pulse width
     CnstPM1CTL_SCIPM_Edge_Trig_8cycle = 0x20,  // 100b  Edge-Triggered mode with 8-cycle pulse width
     CnstPM1CTL_SCIPM_Edge_Trig_16cycle = 0x28, // 101b  Edge-Triggered mode with 16-cycle pulse width
	}; 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Interface PM Channel 1 Interrupt Control */
#define PM1IC ECReg(EC_Register_Base_Address + 0x1507)
//----------------------------------------------------------------------------
#define PM1IC_SMINP BIT(6) /*(R/W) SMI# Negative Polarity */
#define PM1IC_SCIB  BIT(2) /*(R/W) Host SCI# Control Bit */
#define PM1IC_SMIB  BIT(1) /*(R/W) Host SMI# Control Bit */
#define PM1IC_IRQB  BIT(0) /*(R/W) Host IRQ Control Bit */

#define CnstPM1IC_SMIPM_Mask 0x38  /*(R/W) [5:3] SMI# Pulse Mode */
enum _PMC_PM1IC_SMIPM_enum {  
     CnstPM1IC_SMIPM_LeveL_Trig = 0x00,        // 000b  Level-Triggered mode
     CnstPM1IC_SMIPM_Edge_Trig_1cycle = 0x08,  // 001b  Edge-Triggered mode with 1-cycle pulse width
     CnstPM1IC_SMIPM_Edge_Trig_2cycle = 0x10,  // 010b  Edge-Triggered mode with 2-cycle pulse width
     CnstPM1IC_SMIPM_Edge_Trig_3cycle = 0x18,  // 011b  Edge-Triggered mode with 4-cycle pulse width
     CnstPM1IC_SMIPM_Edge_Trig_8cycle = 0x20,  // 100b  Edge-Triggered mode with 8-cycle pulse width
     CnstPM1IC_SMIPM_Edge_Trig_16cycle = 0x28, // 101b  Edge-Triggered mode with 16-cycle pulse width
	}; 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Interface PM Channel 1 Interrupt Enable */
#define PM1IE ECReg(EC_Register_Base_Address + 0x1508)
//----------------------------------------------------------------------------
#define PM1IE_CIBF    BIT(7) /*(W) Clear Input Buffer Full */
#define PM1IE_COBF    BIT(6) /*(W) Clear Output Buffer Full */
#define PM1IE_HWSMIEN BIT(5) /*(R/W) Hardware SMI# Enable */
#define PM1IE_HWSCIEN BIT(4) /*(R/W) Hardware SCI# Enable */
#define PM1IE_HWIRQEN BIT(3) /*(R/W) Hardware IRQ Enable */
#define PM1IE_SMIEN   BIT(2) /*(R/W) SMI# Enable */
#define PM1IE_SCIEN   BIT(1) /*(R/W) SCI# Enable */
#define PM1IE_IRQEN   BIT(0) /*(R/W) IRQ Enable */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* PM2 */
/* Host Interface PM Channel 2 Status */
#define PM2STS ECReg(EC_Register_Base_Address + 0x1510)
//----------------------------------------------------------------------------
#define PM2STS_STS7 BIT(7) /*(R/W) Status Register */
#define PM2STS_STS6 BIT(6) /*(R/W) Status Register */
#define PM2STS_STS5 BIT(5) /*(R/W) Status Register */
#define PM2STS_STS4 BIT(4) /*(R/W) Status Register */
#define PM2STS_A2   BIT(3) /*(R) A2 0b: Data  1b:Command */
#define PM2STS_GPF  BIT(2) /*(R/W) General Purpose Flag */
#define PM2STS_IBF  BIT(1) /*(R) Input Buffer Full */
#define PM2STS_OBF  BIT(0) /*(R) Output Buffer Full */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Interface PM Channel 2 Data Out Port */
#define PM2DO ECReg(EC_Register_Base_Address + 0x1511)

/* Host Interface PM Channel 2 Data Out Port with SCI */
#define PM2DOSCI ECReg(EC_Register_Base_Address + 0x1512)

/* Host Interface PM Channel 2 Data Out Port with SMI */
#define PM2DOSMI ECReg(EC_Register_Base_Address + 0x1513)

/* Host Interface PM Channel 2 Data In Port */
#define PM2DI ECReg(EC_Register_Base_Address + 0x1514)

/* Host Interface PM Channel 2 Data In Port with SCI */
#define PM2DISCI ECReg(EC_Register_Base_Address + 0x1515)

/* Host Interface PM Channel 2 Control */
#define PM2CTL ECReg(EC_Register_Base_Address + 0x1516)
//----------------------------------------------------------------------------
#define PM2CTL_APM   BIT(7) /*(R/W) Enhance PM Mode */
#define PM2CTL_SCINP BIT(6) /*(R/W) SCI# Negative Polarity */
#define PM2CTL_OBFIE BIT(1) /*(R/W) Output Buffer Full Interrupt Enable */
#define PM2CTL_IBFIE BIT(0) /*(R/W) Input Buffer Full Interrupt Enable */

#define CnstPM2CTL_SCIPM_Mask 0x38  /*(R/W) [5:3] SCI# Pulse Mode */
enum _PMC_PM2CTL_SCIPM_enum {  
     CnstPM2CTL_SCIPM_LeveL_Trig = 0x00,        // 000b  Level-Triggered mode
     CnstPM2CTL_SCIPM_Edge_Trig_1cycle = 0x08,  // 001b  Edge-Triggered mode with 1-cycle pulse width
     CnstPM2CTL_SCIPM_Edge_Trig_2cycle = 0x10,  // 010b  Edge-Triggered mode with 2-cycle pulse width
     CnstPM2CTL_SCIPM_Edge_Trig_3cycle = 0x18,  // 011b  Edge-Triggered mode with 4-cycle pulse width
     CnstPM2CTL_SCIPM_Edge_Trig_8cycle = 0x20,  // 100b  Edge-Triggered mode with 8-cycle pulse width
     CnstPM2CTL_SCIPM_Edge_Trig_16cycle = 0x28, // 101b  Edge-Triggered mode with 16-cycle pulse width
	}; 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Interface PM Channel 2 Interrupt Control */
#define PM2IC ECReg(EC_Register_Base_Address + 0x1517)
//----------------------------------------------------------------------------
#define PM2IC_SMINP BIT(6) /*(R/W) SMI# Negative Polarity */
#define PM2IC_SCIB  BIT(2) /*(R/W) Host SCI# Control Bit */
#define PM2IC_SMIB  BIT(1) /*(R/W) Host SMI# Control Bit */
#define PM2IC_IRQB  BIT(0) /*(R/W) Host IRQ Control Bit */

#define CnstPM2IC_SMIPM_Mask 0x38  /*(R/W) [5:3] SMI# Pulse Mode */
enum _PMC_PM2IC_SMIPM_enum {  
     CnstPM2IC_SMIPM_LeveL_Trig = 0x00,        // 000b  Level-Triggered mode
     CnstPM2IC_SMIPM_Edge_Trig_1cycle = 0x08,  // 001b  Edge-Triggered mode with 1-cycle pulse width
     CnstPM2IC_SMIPM_Edge_Trig_2cycle = 0x10,  // 010b  Edge-Triggered mode with 2-cycle pulse width
     CnstPM2IC_SMIPM_Edge_Trig_3cycle = 0x18,  // 011b  Edge-Triggered mode with 4-cycle pulse width
     CnstPM2IC_SMIPM_Edge_Trig_8cycle = 0x20,  // 100b  Edge-Triggered mode with 8-cycle pulse width
     CnstPM2IC_SMIPM_Edge_Trig_16cycle = 0x28, // 101b  Edge-Triggered mode with 16-cycle pulse width
	}; 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Interface PM Channel 2 Interrupt Enable */
#define PM2IE ECReg(EC_Register_Base_Address + 0x1518)
//----------------------------------------------------------------------------
#define PM2IE_CIBF    BIT(7) /*(W) Clear Input Buffer Full */
#define PM2IE_COBF    BIT(6) /*(W) Clear Output Buffer Full */
#define PM2IE_HWSMIEN BIT(5) /*(R/W) Hardware SMI# Enable */
#define PM2IE_HWSCIEN BIT(4) /*(R/W) Hardware SCI# Enable */
#define PM2IE_HWIRQEN BIT(3) /*(R/W) Hardware IRQ Enable */
#define PM2IE_SMIEN   BIT(2) /*(R/W) SMI# Enable */
#define PM2IE_SCIEN   BIT(1) /*(R/W) SCI# Enable */
#define PM2IE_IRQEN   BIT(0) /*(R/W) IRQ Enable */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Mailbox */
/* Mailbox Control */
#define MBXCTRL ECReg(EC_Register_Base_Address + 0x1519)
//----------------------------------------------------------------------------
#define MBXCTRL_MBXEN BIT(7) /*(R/W) MailBox Enable */
#define MBXCTRL_DINT BIT(5) /*(R/W) Dedicated Interrupt 0b:INT3_PMC/25_PMC  1b:INT3_PMC1/25_PMC1/26_PMC2/27_PMC2 */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* 16-byte PMC2EX Mailbox 0 ~ Mailbox 15 */
/* 16-byte PMC2EX Mailbox 0 */
#define MBXEC_00 ECReg(EC_Register_Base_Address + 0x15F0)

/* 16-byte PMC2EX Mailbox 1 */
#define MBXEC_01 ECReg(EC_Register_Base_Address + 0x15F1)

/* 16-byte PMC2EX Mailbox 2 */
#define MBXEC_02 ECReg(EC_Register_Base_Address + 0x15F2)

/* 16-byte PMC2EX Mailbox 3 */
#define MBXEC_03 ECReg(EC_Register_Base_Address + 0x15F3)

/* 16-byte PMC2EX Mailbox 4 */
#define MBXEC_04 ECReg(EC_Register_Base_Address + 0x15F4)

/* 16-byte PMC2EX Mailbox 5 */
#define MBXEC_05 ECReg(EC_Register_Base_Address + 0x15F5)

/* 16-byte PMC2EX Mailbox 6 */
#define MBXEC_06 ECReg(EC_Register_Base_Address + 0x15F6)

/* 16-byte PMC2EX Mailbox 7 */
#define MBXEC_07 ECReg(EC_Register_Base_Address + 0x15F7)

/* 16-byte PMC2EX Mailbox 8 */
#define MBXEC_08 ECReg(EC_Register_Base_Address + 0x15F8)

/* 16-byte PMC2EX Mailbox 9 */
#define MBXEC_09 ECReg(EC_Register_Base_Address + 0x15F9)

/* 16-byte PMC2EX Mailbox 10 */
#define MBXEC_10 ECReg(EC_Register_Base_Address + 0x15FA)

/* 16-byte PMC2EX Mailbox 11 */
#define MBXEC_11 ECReg(EC_Register_Base_Address + 0x15FB)

/* 16-byte PMC2EX Mailbox 12 */
#define MBXEC_12 ECReg(EC_Register_Base_Address + 0x15FC)

/* 16-byte PMC2EX Mailbox 13 */
#define MBXEC_13 ECReg(EC_Register_Base_Address + 0x15FD)

/* 16-byte PMC2EX Mailbox 14 */
#define MBXEC_14 ECReg(EC_Register_Base_Address + 0x15FE)

/* 16-byte PMC2EX Mailbox 15 */
#define MBXEC_15 ECReg(EC_Register_Base_Address + 0x15FF)

/* Host Interface PM Channel 3 Status */
#define PM3STS ECReg(EC_Register_Base_Address + 0x1520)
//----------------------------------------------------------------------------
#define PM3STS_STS7 BIT(7) /*(R/W) Status Register */
#define PM3STS_STS6 BIT(6) /*(R/W) Status Register */
#define PM3STS_STS5 BIT(5) /*(R/W) Status Register */
#define PM3STS_STS4 BIT(4) /*(R/W) Status Register */
#define PM3STS_A2   BIT(3) /*(R) A2 0b: Data  1b:Command */
#define PM3STS_GPF  BIT(2) /*(R/W) General Purpose Flag */
#define PM3STS_IBF  BIT(1) /*(R) Input Buffer Full */
#define PM3STS_OBF  BIT(0) /*(R) Output Buffer Full */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Interface PM Channel 3 Data Out Port */
#define PM3DO ECReg(EC_Register_Base_Address + 0x1521)

/* Host Interface PM Channel 3 Data In Port */
#define PM3DI ECReg(EC_Register_Base_Address + 0x1522)

/* Host Interface PM Channel 3 Control */
#define PM3CTL ECReg(EC_Register_Base_Address + 0x1523)
//----------------------------------------------------------------------------
#define PM3CTL_OBFIE BIT(1) /*(R/W) Output Buffer Full Interrupt Enable */
#define PM3CTL_IBFIE BIT(0) /*(R/W) Input Buffer Full Interrupt Enable */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Interface PM Channel 3 Interrupt Control */
#define PM3IC ECReg(EC_Register_Base_Address + 0x1524)
//----------------------------------------------------------------------------
#define PM3IC_IRQB  BIT(0) /*(R/W) Host IRQ Control Bit */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Interface PM Channel 3 Interrupt Enable */
#define PM3IE ECReg(EC_Register_Base_Address + 0x1525)
//----------------------------------------------------------------------------
#define PM3IE_CIBF    BIT(7) /*(W) Clear Input Buffer Full */
#define PM3IE_COBF    BIT(6) /*(W) Clear Output Buffer Full */
#define PM3IE_HWIRQEN BIT(3) /*(R/W) Hardware IRQ Enable */
#define PM3IE_IRQEN   BIT(0) /*(R/W) IRQ Enable */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Interface PM Channel 4 Status */
#define PM4STS ECReg(EC_Register_Base_Address + 0x1530)
//----------------------------------------------------------------------------
#define PM4STS_STS7 BIT(7) /*(R/W) Status Register */
#define PM4STS_STS6 BIT(6) /*(R/W) Status Register */
#define PM4STS_STS5 BIT(5) /*(R/W) Status Register */
#define PM4STS_STS4 BIT(4) /*(R/W) Status Register */
#define PM4STS_A2   BIT(3) /*(R) A2 0b: Data  1b:Command */
#define PM4STS_GPF  BIT(2) /*(R/W) General Purpose Flag */
#define PM4STS_IBF  BIT(1) /*(R) Input Buffer Full */
#define PM4STS_OBF  BIT(0) /*(R) Output Buffer Full */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Interface PM Channel 4 Data Out Port */
#define PM4DO ECReg(EC_Register_Base_Address + 0x1531)

/* Host Interface PM Channel 4 Data In Port */
#define PM4DI ECReg(EC_Register_Base_Address + 0x1532)

/* Host Interface PM Channel 4 Control */
#define PM4CTL ECReg(EC_Register_Base_Address + 0x1533)
//----------------------------------------------------------------------------
#define PM4CTL_OBFIE BIT(1) /*(R/W) Output Buffer Full Interrupt Enable */
#define PM4CTL_IBFIE BIT(0) /*(R/W) Input Buffer Full Interrupt Enable */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Interface PM Channel 4 Interrupt Control */
#define PM4IC ECReg(EC_Register_Base_Address + 0x1534)
//----------------------------------------------------------------------------
#define PM4IC_IRQB  BIT(0) /*(R/W) Host IRQ Control Bit */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Interface PM Channel 4 Interrupt Enable */
#define PM4IE ECReg(EC_Register_Base_Address + 0x1535)
//----------------------------------------------------------------------------
#define PM4IE_CIBF    BIT(7) /*(W) Clear Input Buffer Full */
#define PM4IE_COBF    BIT(6) /*(W) Clear Output Buffer Full */
#define PM4IE_HWIRQEN BIT(3) /*(R/W) Hardware IRQ Enable */
#define PM4IE_IRQEN   BIT(0) /*(R/W) IRQ Enable */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* PMC4 DLM Contorl */
#define PM4DLMC ECReg(EC_Register_Base_Address + 0x1536)
//----------------------------------------------------------------------------
#define PM4DLMC_PMC4HDLME    BIT(7) /*(W) PMC4 Host to DLM Enable */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* PMC4 DLM Base Address */
#define PM4DLMBA ECReg(EC_Register_Base_Address + 0x1537)

/* Host Interface PM Channel 5 Status */
#define PM5STS ECReg(EC_Register_Base_Address + 0x1540)
//----------------------------------------------------------------------------
#define PM5STS_STS7 BIT(7) /*(R/W) Status Register */
#define PM5STS_STS6 BIT(6) /*(R/W) Status Register */
#define PM5STS_STS5 BIT(5) /*(R/W) Status Register */
#define PM5STS_STS4 BIT(4) /*(R/W) Status Register */
#define PM5STS_A2   BIT(3) /*(R) A2 0b: Data  1b:Command */
#define PM5STS_GPF  BIT(2) /*(R/W) General Purpose Flag */
#define PM5STS_IBF  BIT(1) /*(R) Input Buffer Full */
#define PM5STS_OBF  BIT(0) /*(R) Output Buffer Full */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Interface PM Channel 5 Data Out Port */
#define PM5DO ECReg(EC_Register_Base_Address + 0x1541)

/* Host Interface PM Channel 5 Data In Port */
#define PM5DI ECReg(EC_Register_Base_Address + 0x1542)

/* Host Interface PM Channel 5 Control */
#define PM5CTL ECReg(EC_Register_Base_Address + 0x1543)
//----------------------------------------------------------------------------
#define PM5CTL_OBFIE BIT(1) /*(R/W) Output Buffer Full Interrupt Enable */
#define PM5CTL_IBFIE BIT(0) /*(R/W) Input Buffer Full Interrupt Enable */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Interface PM Channel 5 Interrupt Control */
#define PM5IC ECReg(EC_Register_Base_Address + 0x1544)
//----------------------------------------------------------------------------
#define PM5IC_IRQB  BIT(0) /*(R/W) Host IRQ Control Bit */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Interface PM Channel 5 Interrupt Enable */
#define PM5IE ECReg(EC_Register_Base_Address + 0x1545)
//----------------------------------------------------------------------------
#define PM5IE_CIBF    BIT(7) /*(W) Clear Input Buffer Full */
#define PM5IE_COBF    BIT(6) /*(W) Clear Output Buffer Full */
#define PM5IE_HWIRQEN BIT(3) /*(R/W) Hardware IRQ Enable */
#define PM5IE_IRQEN   BIT(0) /*(R/W) IRQ Enable */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* PM Status Register */
#define SMIEVT BIT(6)
#define SCIEVT BIT(5)
#define BURST BIT(4)
#define P_C_D BIT(3) /* Command or data port */
#define P_IBF BIT(1) /* Input Buffer Full */
#define P_OBF BIT(0) /* Output Buffer Full */

/* PM Control */
#define APM BIT(7) /* Enhance PM Mode */
#define SCINP BIT(6) /* SCI Negative Polarity */
#define OBEIE BIT(1) /* Output Buffer Empty Interrupt Enable */
#define IBFIE BIT(0) /* Input Buffer Full Interrupt Enable */

/* PM Interrupt Control */
#define SMINP BIT(6) /* SMI Negative Polarity */
#define SCIB BIT(2) /* Host SCI Control Bit */
#define SMIB BIT(1) /* Host SMI Control Bit */
#define IRQB BIT(0) /* Host IRQ Control Bit */

/* PM Interrupt Enable */
#define HWSMIEN BIT(5) /* Hardware SMI Enable */
#define HWSCIEN BIT(4) /* Hardware SCI Enable */
#define HWIRQEN BIT(3) /* Hardware IRQ Enable */
#define SMIEN BIT(2) /* SMI Enable */
#define SCIEN BIT(1) /* SCI Enable */
#define IRQEN BIT(0) /* IRQ Enable */

/* PM Interrupt Enable */
#define MBXEN BIT(7) /* Mailbox Enable */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */


#endif // } EC_Chip_IT513xx