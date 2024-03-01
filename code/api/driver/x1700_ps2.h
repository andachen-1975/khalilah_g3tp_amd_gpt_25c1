/*
 * ****************************************************************************
 * (17XXh) PS/2 Interface Register
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{

	/* PS/2 Control Register 1 */
	#define PSCTL1 ECReg(EC_Register_Base_Address + 0x1700)
	//----------------------------------------------------------------------------
	#define PSCTL1_DCEN BIT(4) /*(R/W) Debounce Circuit Enable */
	#define PSCTL1_TRMS BIT(3) /*(R/W) Transmit/Receive Mode Selection */
	#define PSCTL1_PSHE BIT(2) /*(R/W) PS/2 Hardware Enable */
	#define PSCTL1_CCLK BIT(1) /*(R/W) Control CLK Line 0b: Held low  1b: pulled high */
	#define PSCTL1_CDAT BIT(0) /*(R/W) Control DATA Line 0b: Held low  1b: pulled high */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* PS/2 Control Register 2 */
	//[51300_ps2] #define PSCTL2 ECReg(EC_Register_Base_Address + 0x1701)

	/* PS/2 Control Register 3 */
	//[51300_ps2] #define PSCTL3 ECReg(EC_Register_Base_Address + 0x1702)

	/* PS/2 Interrupt Control Register 1 */
	#define PSINT1 ECReg(EC_Register_Base_Address + 0x1704)
	//----------------------------------------------------------------------------
	#define PSINT1_TOIE BIT(3) /*(R/W) TimeOut Interrupt Enable */
	#define PSINT1_TDIE BIT(2) /*(R/W) Transaction Done Interrupt Enable */
	#define PSINT1_SIE  BIT(1) /*(R/W) Start Interrupt Enable */
	#define PSINT1_SMIE BIT(0) /*(R/W) Software Mode Interrupt Enable */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* PS/2 Interrupt Control Register 2 */
	//[51300_ps2] #define PSINT2 ECReg(EC_Register_Base_Address + 0x1705)

	/* PS/2 Interrupt Control Register 3 */
	//[51300_ps2] #define PSINT3 ECReg(EC_Register_Base_Address + 0x1706)

	/* PS/2 Status Register 1 */
	#define PSSTS1 ECReg(EC_Register_Base_Address + 0x1708)
	//----------------------------------------------------------------------------
	#define PSSTS1_TOER BIT(6) /*(R/WC) Frame Error */
	#define PSSTS1_FER BIT(5) /*(R) Frame Error */
	#define PSSTS1_PER BIT(4) /*(R) Parity Error */
	#define PSSTS1_TDS BIT(3) /*(R) Transaction Done Status */
	#define PSSTS1_SS  BIT(2) /*(R) Start Status */
	#define PSSTS1_CLS BIT(1) /*(R) CLK Line Status */
	#define PSSTS1_DLS BIT(0) /*(R) DATA Line Status */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* PS/2 Status Register 2 */
	//[51300_ps2] #define PSSTS2 ECReg(EC_Register_Base_Address + 0x1709)

	/* PS/2 Status Register 3 */
	//[51300_ps2] #define PSSTS3 ECReg(EC_Register_Base_Address + 0x170A)

	/* PS/2 Data Register 1 */
	#define PSDAT1 ECReg(EC_Register_Base_Address + 0x170C)

	/* PS/2 Data Register 2 */
	//[51300_ps2] #define PSDAT2 ECReg(EC_Register_Base_Address + 0x170D)

	/* PS/2 Data Register 3 */
	//[51300_ps2] #define PSDAT3 ECReg(EC_Register_Base_Address + 0x170E)

	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	/* PS/2 Control Register */
	#define DCEN BIT(4) /* Debounce Circuit Enable */
	#define TRMS BIT(3) /* Transmit,Receive Mode Selection */
	#define PSHE BIT(2) /* PS/2 Hardware Enable */
	#define CCLK BIT(1) /* Control CLK Line */
	#define CDAT BIT(0) /* Control DATA Line */

	/* PS/2 Interrupt Control Register */
	#define TDIE BIT(2) /* Transaction Done Interrupt Enable */
	#define SIE BIT(1) /* Start Interrupt Enable */
	#define SMIE BIT(0) /* Software Mode Interrupt Enable */

	/* PS/2 Status Register */
	#define FER BIT(5) /* Frame Error */
	#define PER BIT(4) /* Parity Error */
	#define TDS BIT(3) /* Transaction Done Status */
	#define SS BIT(2) /* Start Status */
	#define CLS BIT(1) /* CLK Line Status */
	#define DLS BIT(0) /* DATA Line Status */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

#endif // } EC_Chip_IT513xx