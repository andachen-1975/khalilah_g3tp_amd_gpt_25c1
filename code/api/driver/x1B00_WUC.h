/*
 * ****************************************************************************
 * (1Bxxh) Wack-Up control (WUC)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{

	/* Wake-Up Edge Mode Register 1 */
	#define WUEMR1 ECReg(EC_Register_Base_Address + 0x1B00)

	/* Wake-Up Edge Mode Register 2 */
	#define WUEMR2 ECReg(EC_Register_Base_Address + 0x1B01)

	/* Wake-Up Edge Mode Register 3 */
	#define WUEMR3 ECReg(EC_Register_Base_Address + 0x1B02)

	/* Wake-Up Edge Mode Register 4 */
	#define WUEMR4 ECReg(EC_Register_Base_Address + 0x1B03)

	/* Wake-Up Edge Mode Register 6 */
	#define WUEMR6 ECReg(EC_Register_Base_Address + 0x1B10)

	/* Wake-Up Edge Mode Register 7 */
	#define WUEMR7 ECReg(EC_Register_Base_Address + 0x1B14)

	/* Wake-Up Edge Mode Register 8 */
	#define WUEMR8 ECReg(EC_Register_Base_Address + 0x1B18)

	/* Wake-Up Edge Mode Register 9 */
	#define WUEMR9 ECReg(EC_Register_Base_Address + 0x1B1C)

	/* Wake-Up Edge Mode Register 10 */
	#define WUEMR10 ECReg(EC_Register_Base_Address + 0x1B20)

	/* Wake-Up Edge Mode Register 11 */
	#define WUEMR11 ECReg(EC_Register_Base_Address + 0x1B24)

	/* Wake-Up Edge Mode Register 12 */
	#define WUEMR12 ECReg(EC_Register_Base_Address + 0x1B28)

	/* Wake-Up Edge Mode Register 13 */
	#define WUEMR13 ECReg(EC_Register_Base_Address + 0x1B2C)

	/* Wake-Up Edge Mode Register 14 */
	#define WUEMR14 ECReg(EC_Register_Base_Address + 0x1B30)

	/* Wake-Up Edge Mode Register 15 */
	#define WUEMR15 ECReg(EC_Register_Base_Address + 0x1B34)

	/* Wake-Up Edge Mode Register 16 */
	#define WUEMR16 ECReg(EC_Register_Base_Address + 0x1B38)

	/* Wake-Up Edge Mode Register 17 */
	#define WUEMR17 ECReg(EC_Register_Base_Address + 0x1B40)

	/* Wake-Up Edge Mode Register 18 */
	#define WUEMR18 ECReg(EC_Register_Base_Address + 0x1B44)


	/* Wake-Up Edge Sense Register 1 */
	#define WUESR1 ECReg(EC_Register_Base_Address + 0x1B04)

	/* Wake-Up Edge Sense Register 2 */
	#define WUESR2 ECReg(EC_Register_Base_Address + 0x1B05)

	/* Wake-Up Edge Sense Register 3 */
	#define WUESR3 ECReg(EC_Register_Base_Address + 0x1B06)

	/* Wake-Up Edge Sense Register 4 */
	#define WUESR4 ECReg(EC_Register_Base_Address + 0x1B07)

	/* Wake-Up Edge Sense Register 6 */
	#define WUESR6 ECReg(EC_Register_Base_Address + 0x1B11)

	/* Wake-Up Edge Sense Register 7 */
	#define WUESR7 ECReg(EC_Register_Base_Address + 0x1B15)

	/* Wake-Up Edge Sense Register 8 */
	#define WUESR8 ECReg(EC_Register_Base_Address + 0x1B19)

	/* Wake-Up Edge Sense Register 9 */
	#define WUESR9 ECReg(EC_Register_Base_Address + 0x1B1D)

	/* Wake-Up Edge Sense Register 10 */
	#define WUESR10 ECReg(EC_Register_Base_Address + 0x1B21)

	/* Wake-Up Edge Sense Register 11 */
	#define WUESR11 ECReg(EC_Register_Base_Address + 0x1B25)

	/* Wake-Up Edge Sense Register 12 */
	#define WUESR12 ECReg(EC_Register_Base_Address + 0x1B29)

	/* Wake-Up Edge Sense Register 13 */
	#define WUESR13 ECReg(EC_Register_Base_Address + 0x1B2D)

	/* Wake-Up Edge Sense Register 14 */
	#define WUESR14 ECReg(EC_Register_Base_Address + 0x1B31)

	/* Wake-Up Edge Sense Register 15 */
	#define WUESR15 ECReg(EC_Register_Base_Address + 0x1B35)

	/* Wake-Up Edge Sense Register 16 */
	#define WUESR16 ECReg(EC_Register_Base_Address + 0x1B39)

	/* Wake-Up Edge Sense Register 17 */
	#define WUESR17 ECReg(EC_Register_Base_Address + 0x1B41)

	/* Wake-Up Edge Sense Register 18 */
	#define WUESR18 ECReg(EC_Register_Base_Address + 0x1B45)


	/* Wake-Up Enable Register 1 */
	#define WUENR1 ECReg(EC_Register_Base_Address + 0x1B08)

	/* Wake-Up Enable Register 3 */
	#define WUENR3 ECReg(EC_Register_Base_Address + 0x1B0A)

	/* Wake-Up Enable Register 4 */
	#define WUENR4 ECReg(EC_Register_Base_Address + 0x1B0B)


	/* Wake-Up Level or Edge Register 1 */
	#define WULER1 ECReg(EC_Register_Base_Address + 0x1B3C)

	/* Wake-Up Level or Edge Register 2 */
	#define WULER2 ECReg(EC_Register_Base_Address + 0x1B3D)

	/* Wake-Up Level or Edge Register 3 */
	#define WULER3 ECReg(EC_Register_Base_Address + 0x1B3E)

	/* Wake-Up Level or Edge Register 4 */
	#define WULER4 ECReg(EC_Register_Base_Address + 0x1B3F)

	/* Wake-Up Level or Edge Register 6 */
	#define WULER6 ECReg(EC_Register_Base_Address + 0x1B13)

	/* Wake-Up Level or Edge Register 7 */
	#define WULER7 ECReg(EC_Register_Base_Address + 0x1B17)

	/* Wake-Up Level or Edge Register 8 */
	#define WULER8 ECReg(EC_Register_Base_Address + 0x1B1B)

	/* Wake-Up Level or Edge Register 9 */
	#define WULER9 ECReg(EC_Register_Base_Address + 0x1B1F)

	/* Wake-Up Level or Edge Register 10 */
	#define WULER10 ECReg(EC_Register_Base_Address + 0x1B23)

	/* Wake-Up Level or Edge Register 11 */
	#define WULER11 ECReg(EC_Register_Base_Address + 0x1B27)

	/* Wake-Up Level or Edge Register 12 */
	#define WULER12 ECReg(EC_Register_Base_Address + 0x1B2B)

	/* Wake-Up Level or Edge Register 13 */
	#define WULER13 ECReg(EC_Register_Base_Address + 0x1B2F)

	/* Wake-Up Level or Edge Register 14 */
	#define WULER14 ECReg(EC_Register_Base_Address + 0x1B33)

	/* Wake-Up Level or Edge Register 15 */
	#define WULER15 ECReg(EC_Register_Base_Address + 0x1B37)

	/* Wake-Up Level or Edge Register 16 */
	#define WULER16 ECReg(EC_Register_Base_Address + 0x1B3B)

	/* Wake-Up Level or Edge Register 17 */
	#define WULER17 ECReg(EC_Register_Base_Address + 0x1B43)

	/* Wake-Up Level or Edge Register 18 */
	#define WULER18 ECReg(EC_Register_Base_Address + 0x1B47)


#endif // } EC_Chip_IT513xx