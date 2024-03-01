/*
 * ****************************************************************************
 * (1Exxh) EC Clock and Power Management controller (ECPM)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{

	/* Clock Gating Control 1 */
	#define CGCTRL1R ECReg(EC_Register_Base_Address + 0x1E01)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7)
	//#define  BIT(6)
	//#define  BIT(5)
	//#define  BIT(4)
	//#define  BIT(3)
	//#define  BIT(2)
	//#define  BIT(1)
	//#define  BIT(0)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* Clock Gating Control 2 */
	#define CGCTRL2R ECReg(EC_Register_Base_Address + 0x1E02)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7)
	//#define  BIT(6)
	#define CIRCG BIT(5) /* CIR Clock Gating */
	#define SWUCCG BIT(4) /* SWUC Clock Gating */
	//#define  BIT(3)
	//#define  BIT(2)
	//#define  BIT(1)
	//#define  BIT(0)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* Clock Gating Control 3 */
	#define CGCTRL3R ECReg(EC_Register_Base_Address + 0x1E05)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7)
	//#define  BIT(6)  /* Always write 1 to this bit */
	//#define  BIT(5)
	//#define  BIT(4)
	#define PECICG  BIT(3)  /* PECI Clock Gating */
	#define UART12CG BIT(2) /* UART Clock Gating */
	#define SSPICG BIT(1)   /* SSPI Clock Gating */
	#define DBGRCG BIT(0)   /* DBGR Clock Gating */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* PLL Control */
	#define PLLCTRL ECReg(EC_Register_Base_Address + 0x1E03)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7)
	//#define  BIT(6)
	//#define  BIT(5)
	//#define  BIT(4)
	//#define  BIT(3)
	//#define  BIT(2)
	#define DDMC BIT(1)   /* Deep Doze Mode Control */
	#define PPDC BIT(0)   /* PLL Power Down Control */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* Auto Clock Gating */
	#define AUTOCG ECReg(EC_Register_Base_Address + 0x1E04)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7)
	#define AUART1CG BIT(6)   /* Auto UART1 Clock Gating */
	#define AUART2CG BIT(5)   /* Auto UART2 Clock Gating */
	#define ASSPICG BIT(4)   /* Auto SSPI Clock Gating */
	//#define  BIT(3)
	#define ACIRCG BIT(2)   /* Auto CIR Clock Gating */
	//#define  BIT(1)
	//#define  BIT(0)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* PLL Frequency */
	#define PLLFREQR ECReg(EC_Register_Base_Address + 0x1E06)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define PLLFREQR_18_4Mhz()  PLLFREQR=0x01      /* PLL Freq. 18.4Mhz */
	//#define PLLFREQR_32_3Mhz()  PLLFREQR=0x03      /* PLL Freq. 32.3Mhz */
	//#define PLLFREQR_64_5Mhz()  PLLFREQR=0x07      /* PLL Freq. 64.5Mhz */
	//#define PLLFREQR_96Mhz()    PLLFREQR=0x08      /* PLL Freq. 96Mhz */
	//#define PLLFREQR_48Mhz()    PLLFREQR=0x09      /* PLL Freq. 48Mhz */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define PLL_18M			1
	//#define PLL_32M			3
	//#define PLL_64M			7

	/* PLL Frequency */
	#define PLLSSCR ECReg(EC_Register_Base_Address + 0x1E07)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	#define DDGME BIT(7) /* Deep Doze Gating Mode Enable */
	//#define  BIT(6)
	//#define  BIT(5)
	//#define  BIT(4)
	//#define  BIT(3)
	//#define  BIT(2)
	//#define  BIT(1)
	//#define  BIT(0)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* Clock Gating Control 4 Register */
	#define CGCTRL4R ECReg(EC_Register_Base_Address + 0x1E09)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7)
	//#define  BIT(6)
	//#define  BIT(5)
	//#define  BIT(4)
	//#define  BIT(3)
	//#define  BIT(2)
	#define CEC1CG BIT(1)   /* CEC1 Clock Gating */
	#define CEC0CG BIT(0)   /* CEC0 Clock Gating */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

#endif // } EC_Chip_IT513xx