/*
 * ****************************************************************************
 * (22xxh) Battery-Backed SRAM (BRAM)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{

	#define En_flash_access     	ECReg(EC_Register_Base_Address+0x2230)
	#define En_flash_access1    	ECReg(EC_Register_Base_Address+0x2231)

	#define BRAM0					ECReg_Ptr(EC_Register_Base_Address+0x2240)
	/*
	* BRAM0[07:00] (0x2240) : shutdown code backup
	* BRAM0[1F:10] (0x2250) : USBCHG
	* BRAM0[2F:20] (0x2260) :
	* BRAM0[3F:30] (0x2270) :
	*/
	#define SHUTDOWM_BASE		0x00
	#define BRAM_USBCHG_EN_IDX	0x10


	#define BSRAM			ECReg_Ptr(EC_Register_Base_Address+0x2270)
	#define	BSRAM80			ECReg(EC_Register_Base_Address+0x2280)
	#define	BSRAM81			ECReg(EC_Register_Base_Address+0x2281)
	#define	BSRAM82			ECReg(EC_Register_Base_Address+0x2282)
	#define	BSRAM83			ECReg(EC_Register_Base_Address+0x2283)
	#define	BSRAM84			ECReg(EC_Register_Base_Address+0x2284)

	#define	BSRAM90			ECReg(EC_Register_Base_Address+0x2290)
	#define	BSRAM94			ECReg(EC_Register_Base_Address+0x2294)

	#define	BSRAMA0			ECReg(EC_Register_Base_Address+0x22A0)
	#define	BSRAMA1			ECReg(EC_Register_Base_Address+0x22A1)
	#define	BSRAMA2			ECReg(EC_Register_Base_Address+0x22A2)
	#define	BSRAMA3			ECReg(EC_Register_Base_Address+0x22A3)
	#define	BSRAMA4			ECReg(EC_Register_Base_Address+0x22A4)
	#define	BSRAMB0			ECReg(EC_Register_Base_Address+0x22B0)

	#define BRAM  				ECReg_Ptr(EC_Register_Base_Address+0x2280)

#endif // } EC_Chip_IT513xx