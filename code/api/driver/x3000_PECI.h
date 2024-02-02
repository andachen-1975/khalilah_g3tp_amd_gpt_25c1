/*
 * ****************************************************************************
 * (30xxh) Platform Environment Control Interface (PECI)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{

/* Host Status Register */
#define HOSTAR ECReg(EC_Register_Base_Address + 0x3000)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
#define TEMPERR BIT(7) /* PECI Get Temperature Error */
#define BUSERR BIT(6) /* PECI Bus Abnormal/Contention Error */
#define EXTERR                                          \
	BIT(5) /*                                       \
		* PECI Slave Message Phase t-bit Extend \
		* over Error                            \
		*/
#define WR_FCS_ERR BIT(3) /* Write_FCS Error */
#define RD_FCS_ERR BIT(2) /* Read_FCS Error */
#define FINISH BIT(1) /* Finish */
#define HOBY BIT(0) /* Host Busy */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Control Register */
#define HOCTLR ECReg(EC_Register_Base_Address + 0x3001)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
#define FIFOCLR BIT(5) /* Data FIFO Pointer Clear */
#define FCSERR_ABT BIT(4) /* PECI Host Auto-abort at FCS_Error */
#define PECIHEN BIT(3) /* PECI Host Enable */
#define CONCTRL BIT(2) /* PECI Contention Control */
#define AWFCS_EN BIT(1) /* Assured Write FCS Enable */
#define START BIT(0) /* Start */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Command Register */
#define HOCMDR ECReg(EC_Register_Base_Address + 0x3002)

/* Host Target Address Register */
#define HOTRADDR ECReg(EC_Register_Base_Address + 0x3003)

/* Host Write Length Register */
#define HOWRLR ECReg(EC_Register_Base_Address + 0x3004)

/* Host Read Length Register */
#define HORDLR ECReg(EC_Register_Base_Address + 0x3005)

/* Host Write Data Register */
#define HOWRDR ECReg(EC_Register_Base_Address + 0x3006)

/* Host Read Data Register */
#define HORDDR ECReg(EC_Register_Base_Address + 0x3007)

/* Host Control 2 Register */
#define HOCTL2R ECReg(EC_Register_Base_Address + 0x3008)

/* Received Write FCS Value */
#define RWFCSV ECReg(EC_Register_Base_Address + 0x3009)

/* Received Read FCS Value */
#define RRFCSV ECReg(EC_Register_Base_Address + 0x300A)

/* Write FCS Value */
#define WFCSV ECReg(EC_Register_Base_Address + 0x300B)

/* Read FCS Falue */
#define RFCSV ECReg(EC_Register_Base_Address + 0x300C)

/* Assured Write FCS Value */
#define AWFCSV ECReg(EC_Register_Base_Address + 0x300D)

/* Pad Control Register */
#define PADCTLR ECReg(EC_Register_Base_Address + 0x300E)


#endif // } EC_Chip_IT513xx