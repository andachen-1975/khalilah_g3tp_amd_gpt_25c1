/*
 * ****************************************************************************
 * (2Exxh) Consumer Electronics Control (CEC)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{

	/* CEC Data Register */
	#define CECDR ECReg(EC_Register_Base_Address + 0x2E00)

	/* CEC FIFO Status Register */
	#define CECFSTS ECReg(EC_Register_Base_Address + 0x2E01)

	/* CEC Device Logical Address Register */
	#define CECDLA ECReg(EC_Register_Base_Address + 0x2E02)

	/* CEC Control Register */
	#define CECCTRL ECReg(EC_Register_Base_Address + 0x2E03)

	/* CEC Status Register */
	#define CECSTS ECReg(EC_Register_Base_Address + 0x2E04)

	/* CEC Interrupt Enable Register */
	#define CECIE ECReg(EC_Register_Base_Address + 0x2E05)

	/* CEC Operation Status Register */
	#define CECOPSTS ECReg(EC_Register_Base_Address + 0x2E06)

	/* CEC Received Header Register */
	#define CECCRH ECReg(EC_Register_Base_Address + 0x2E07)

#endif // } EC_Chip_IT513xx