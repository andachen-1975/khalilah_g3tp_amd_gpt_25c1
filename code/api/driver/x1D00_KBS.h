/*
 * ****************************************************************************
 * (1Dxxh) Keyboard Matrix Scan control (KBS)
 * ****************************************************************************
 */

#if EC_Chip_IT513xx //{

	/* Keyboard Scan Out */
	#define KSOL ECReg(EC_Register_Base_Address + 0x1D00)

	/* Keyboard Scan Out */
	#define KSOH1 ECReg(EC_Register_Base_Address + 0x1D01)

	/* Keyboard Scan Out Control */
	#define KSOCTRL ECReg(EC_Register_Base_Address + 0x1D02)
	/* Keyboard Scan Out Control Register */
	#define KSOPU BIT(2) /* KSO Pull Up */
	#define KSOOD BIT(0) /* KSO Open Drain */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* Keyboard Scan Out */
	#define KSOH2 ECReg(EC_Register_Base_Address + 0x1D03)

	/* Keyboard Scan In */
	#define KSI ECReg(EC_Register_Base_Address + 0x1D04)

	/* Keyboard Scan In Control */
	#define KSICTRL ECReg(EC_Register_Base_Address + 0x1D05)
	/* Keyboard Scan In Control Register */
	#define OVRPPK BIT(4) /* Override PP from KBS */
	#define KSIPU BIT(2) /* KSI Pull Up */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* Keyboard Scan In [7:0] GPIO Control */
	#define KSIGCTRL ECReg(EC_Register_Base_Address + 0x1D06)

	/* Keyboard Scan In [7:0] GPIO Output Enable */
	#define KSIGOEN ECReg(EC_Register_Base_Address + 0x1D07)

	/* Keyboard Scan In [7:0] GPIO DATA */
	#define KSIGDAT ECReg(EC_Register_Base_Address + 0x1D08)

	/* Keyboard Scan In [7:0] GPIO DATA Mirror */
	#define KSIGDMRR ECReg(EC_Register_Base_Address + 0x1D09)

	/* Keyboard Scan Out [15:8] GPIO Control */
	#define KSOHGCTRL ECReg(EC_Register_Base_Address + 0x1D0A)

	/* Keyboard Scan Out [15:8] GPIO Output Enable */
	#define KSOHGOEN ECReg(EC_Register_Base_Address + 0x1D0B)

	/* Keyboard Scan Out [15:8] GPIO DATA Mirror */
	#define KSOHGDMRR ECReg(EC_Register_Base_Address + 0x1D0C)

	/* Keyboard Scan Out [7:0] GPIO Control */
	#define KSOLGCTRL ECReg(EC_Register_Base_Address + 0x1D0D)

	/* Keyboard Scan Out [7:0] GPIO Output Enable */
	#define KSOLGOEN ECReg(EC_Register_Base_Address + 0x1D0E)

	/* Keyboard Scan Out [7:0] GPIO DATA Mirror */
	#define KSOLGDMRR ECReg(EC_Register_Base_Address + 0x1D0F)

	/* KSO 0 Low Scan Data Register */
	#define KSO0LSDR ECReg(EC_Register_Base_Address + 0x1D10)

	/* KSO 1 Low Scan Data Register */
	#define KSO1LSDR ECReg(EC_Register_Base_Address + 0x1D11)

	/* KSO 2 Low Scan Data Register */
	#define KSO2LSDR ECReg(EC_Register_Base_Address + 0x1D12)

	/* KSO 3 Low Scan Data Register */
	#define KSO3LSDR ECReg(EC_Register_Base_Address + 0x1D13)

	/* KSO 4 Low Scan Data Register */
	#define KSO4LSDR ECReg(EC_Register_Base_Address + 0x1D14)

	/* KSO 5 Low Scan Data Register */
	#define KSO5LSDR ECReg(EC_Register_Base_Address + 0x1D15)

	/* KSO 6 Low Scan Data Register */
	#define KSO6LSDR ECReg(EC_Register_Base_Address + 0x1D16)

	/* KSO 7 Low Scan Data Register */
	#define KSO7LSDR ECReg(EC_Register_Base_Address + 0x1D17)

	/* KSO 8 Low Scan Data Register */
	#define KSO8LSDR ECReg(EC_Register_Base_Address + 0x1D18)

	/* KSO 9 Low Scan Data Register */
	#define KSO9LSDR ECReg(EC_Register_Base_Address + 0x1D19)

	/* KSO 10 Low Scan Data Register */
	#define KSO10LSDR ECReg(EC_Register_Base_Address + 0x1D1A)

	/* KSO 11 Low Scan Data Register */
	#define KSO11LSDR ECReg(EC_Register_Base_Address + 0x1D1B)

	/* KSO 12 Low Scan Data Register */
	#define KSO12LSDR ECReg(EC_Register_Base_Address + 0x1D1C)

	/* KSO 13 Low Scan Data Register */
	#define KSO13LSDR ECReg(EC_Register_Base_Address + 0x1D1D)

	/* KSO 14 Low Scan Data Register */
	#define KSO14LSDR ECReg(EC_Register_Base_Address + 0x1D1E)

	/* KSO 15 Low Scan Data Register */
	#define KSO15LSDR ECReg(EC_Register_Base_Address + 0x1D1F)

	/* KSO 16 Low Scan Data Register */
	#define KSO16LSDR ECReg(EC_Register_Base_Address + 0x1D20)

	/* KSO 17 Low Scan Data Register */
	#define KSO17LSDR ECReg(EC_Register_Base_Address + 0x1D21)

	/* Scan Data Control 1 Register */
	#define SDC1R ECReg(EC_Register_Base_Address + 0x1D22)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	#define SDEN BIT7 /* Scan data enable */
	//#define --            BIT6    /* Reserved */
	#define INTSDVEN BIT5 /* Interrupt from scan data valid enable */
	//#define --            BIT4    /* Reserved */
	//#define --            BIT3    /* Reserved */
	/* --------------------------------- */
	/* BIT2 ~ BIT0  Scan loop select */
	#define SLS_00_Round 0x00
	#define SLS_02_Round 0x01
	#define SLS_03_Round 0x02
	#define SLS_04_Round 0x03
	#define SLS_05_Round 0x04
	#define SLS_06_Round 0x05
	#define SLS_07_Round 0x06
	#define SLS_08_Round 0x07
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* Scan Data Control 2 Register */
	#define SDC2R ECReg(EC_Register_Base_Address + 0x1D23)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	#define KSOPCS1 BIT7 /* KSO pin count select */
	#define KSOPCS0 BIT6 /* KSO pin count select */
	//#define --            BIT5    /* Reserved */
	//#define --            BIT4    /* Reserved */
	/* --------------------------------- */
	/* BIT3 ~ BIT0  Wait KSO high delay */
	#define WKSOHDLY_23us 0x00
	#define WKSOHDLY_31us 0x01
	#define WKSOHDLY_39us 0x02
	#define WKSOHDLY_47us 0x03
	#define WKSOHDLY_55us 0x04
	#define WKSOHDLY_63us 0x05
	#define WKSOHDLY_71us 0x06
	#define WKSOHDLY_79us 0x07
	#define WKSOHDLY_87us 0x08
	#define WKSOHDLY_95us 0x09
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* Scan Data Control 3 Register */
	#define SDC3R ECReg(EC_Register_Base_Address + 0x1D24)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	/* --------------------------------- */
	/* BIT7 ~ BIT4  Wait KSO low delay */
	#define WKSOLDLY_11us (0x00 << 4)
	#define WKSOLDLY_13us (0x01 << 4)
	#define WKSOLDLY_15us (0x02 << 4)
	#define WKSOLDLY_17us (0x03 << 4)
	#define WKSOLDLY_19us (0x04 << 4)
	#define WKSOLDLY_21us (0x05 << 4)
	#define WKSOLDLY_23us (0x06 << 4)
	#define WKSOLDLY_25us (0x07 << 4)
	#define WKSOLDLY_27us (0x08 << 4)
	#define WKSOLDLY_29us (0x09 << 4)
	/* --------------------------------- */
	/* BIT3 ~ BIT0  Spacing delay between rounds */
	#define SDLYBR_00ms 0x00
	#define SDLYBR_01ms 0x01
	#define SDLYBR_02ms 0x02
	#define SDLYBR_03ms 0x03
	#define SDLYBR_04ms 0x04
	#define SDLYBR_05ms 0x05
	#define SDLYBR_06ms 0x06
	#define SDLYBR_07ms 0x07
	#define SDLYBR_08ms 0x08
	#define SDLYBR_09ms 0x09
	#define SDLYBR_10ms 0x0A
	#define SDLYBR_11ms 0x0B
	#define SDLYBR_12ms 0x0C
	#define SDLYBR_13ms 0x0D
	#define SDLYBR_14ms 0x0E
	#define SDLYBR_15ms 0x0F
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* Scan Data Control 4 Register */
	#define SDSR ECReg(EC_Register_Base_Address + 0x1D25)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define --            BIT7    /* Reserved */
	//#define --            BIT6    /* Reserved */
	//#define --            BIT5    /* Reserved */
	//#define --            BIT4    /* Reserved */
	//#define --            BIT3    /* Reserved */
	//#define --            BIT2    /* Reserved */
	#define IKSIS  BIT1    /* Internal KSI State_R*/
	#define SDV    BIT0    /* Scan data valid_R-WC */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */


	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	/* KSI[7:0] GPIO Open-drain Register */
	#define KSIGPODR ECReg(EC_Register_Base_Address + 0x1D26)

	/* KSO[15:8] GPIO Open-drain Register */
	#define KSOHGPODR ECReg(EC_Register_Base_Address + 0x1D27)

	/* KSO[7:0] GPIO Open-drain Register */
	#define KSOLGPODR ECReg(EC_Register_Base_Address + 0x1D28)

	/* Specified Key for PWRSW control Register 1 */
	#define SKPCR1 ECReg(EC_Register_Base_Address + 0x1D2A)

	/* Specified Key for PWRSW control Register 2 */
	#define SKPCR2 ECReg(EC_Register_Base_Address + 0x1D2B)

	/* KSI[7:0] GPIO/KBS Function Selection Register */
	#define KSIFSELR ECReg(EC_Register_Base_Address + 0x1D2C)

	/* KSO[7:0] GPIO/KBS Function Selection Register */
	#define KSOLFSELR ECReg(EC_Register_Base_Address + 0x1D2D)

	/* KSO[15:8] GPIO/KBS Function Selection Register */
	#define KSOHFSELR ECReg(EC_Register_Base_Address + 0x1D2E)

#endif // } EC_Chip_IT513xx