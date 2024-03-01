/*
 * ****************************************************************************
 * (1Axxh) Digital to Analog Converter (DAC)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{
	/* DAC Power Down Register */
	#define DACPDREG ECReg(EC_Register_Base_Address + 0x1A01)
	//----------------------------------------------------------------------------
	/* DAC Power Down Register (DACPDREG)[offset:01h] */
	#define POWDN1 BIT(1) // DAC Channel 1 Power Down 0: NOt_Power_Down 1: Power_Done
	#define POWDN0 BIT(0) // DAC Channel 0 Power Down 0: NOt_Power_Down 1: Power_Done
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* DAC Data Channel 0 */
	#define DACDAT0 ECReg(EC_Register_Base_Address + 0x1A02)

	/* DAC Data Channel 1 */
	#define DACDAT1 ECReg(EC_Register_Base_Address + 0x1A03)


#endif // } EC_Chip_IT513xx