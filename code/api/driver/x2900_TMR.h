/*
 * ****************************************************************************
 * (29xxh) 8 Bit Timer (TMR)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{

	/* TMR Prescaler Register */
	#define PRSC ECReg(EC_Register_Base_Address + 0x2900)

	/* Group Clock Source and Mode Select Register */
	#define GCSMS ECReg(EC_Register_Base_Address + 0x2901)

	/* A0 Cycle Time Register */
	#define CTR_A0 ECReg(EC_Register_Base_Address + 0x2902)

	/* A1 Cycle Time Register */
	#define CTR_A1 ECReg(EC_Register_Base_Address + 0x2903)

	/* B0 Cycle Time Register */
	#define CTR_B0 ECReg(EC_Register_Base_Address + 0x2904)

	/* B1 Cycle Time Register */
	#define CTR_B1 ECReg(EC_Register_Base_Address + 0x2905)

	/* A0 Duty Time Register */
	#define DCR_A0 ECReg(EC_Register_Base_Address + 0x2906)

	/* A1 Duty Time Register */
	#define DCR_A1 ECReg(EC_Register_Base_Address + 0x2907)

	/* B0 Duty Time Register */
	#define DCR_B0 ECReg(EC_Register_Base_Address + 0x2908)

	/* B1 Duty Time Register */
	#define DCR_B1 ECReg(EC_Register_Base_Address + 0x2909)

	/* Channel Clock Group Select Register */
	#define CCGSR ECReg(EC_Register_Base_Address + 0x290A)

	/* TMR Clock Enable Register */
	#define TMRCE ECReg(EC_Register_Base_Address + 0x290B)

	/* TMR Interrupt Enable Register */
	#define TMEIE ECReg(EC_Register_Base_Address + 0x290C)


#endif // } EC_Chip_IT513xx
