/*
 * ****************************************************************************
 * (16XXh) General Purpose I/O Control Register
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{

	/* General Control Register */
	#define GCR ECReg(EC_Register_Base_Address + 0x1600)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	#define GFLE           BIT(7) /*(R/W) GPB5 Follow LPCRST# Enable */
	//#define               BIT(6)	    /* - */
	//#define               BIT(5)	    /* - */
	//#define               BIT(4)	    /* - */
	//#define               BIT(3)	    /* - */
	#define LPCRSTEN_GPB7 BIT(2) /*(R/W) LPC Reset is enabled on GPB7 */
	#define LPCRSTEN_GPD2 BIT(1) /*(R/W) LPC Reset is enabled on GPD2 */
	#define GFLES0        BIT(0) /*(R/W) GFLE Set _ GPB5 transition from WUI4  */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 1 Register */
	#define GCR1 ECReg(EC_Register_Base_Address + 0x16F0)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define               BIT(7)	    /* - */
	#define SSSPIBP      BIT(6) /*(R/W) Support SSPI BUSY Pin */
	#define SPICTRL_1    BIT(5) /*(R/W) SPI interface control */
	#define SPICTRL_0    BIT(4)
	#define UART2CTRL_1  BIT(3) /*(R/W) UART2 interface control 00:disable 01:2Pin 10:7Pin 11b:8Pin*/
	#define UART2CTRL_0  BIT(2)
	#define UART1CTRL_1  BIT(1) /*(R/W) UART1 interface control 00:disable 01:2Pin 10:7Pin 11b:8Pin*/
	#define UART1CTRL_0  BIT(0)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 2 Register */
	#define GCR2 ECReg(EC_Register_Base_Address + 0x16F1)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	#define TACH2AEN BIT(7) /*(R/W) TACH2A Enable */
	#define SMB3E    BIT(5) /*(R/W) SMBus Channel 3 Enable */
	#define PECIE    BIT(4) /*(R/W) PECI Enable */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 3 Register */
	#define GCR3 ECReg(EC_Register_Base_Address + 0x16F2)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define               BIT(7)	    /* - */
	#define PECIPDG      BIT(6) /*(R/W) PECI VCC Power-down Gating */
	#define UART2PDG     BIT(5) /*(R/W) UART2 VCC Power-down Gating */
	#define UART1PDG     BIT(4) /*(R/W) UART1 VCC Power-down Gating */
	#define SSPIPDG      BIT(3) /*(R/W) SSPI VCC Power-down Gating */
	//#define               BIT(2)	    /* - */
	#define EEPDG        BIT(1) /*(R/W) ECSMI#ECSCI# VCC Power-down Gating */
	#define CGKPDG       BIT(0) /*(R/W) CLKRUN#/GA20/KBRST# VCC Power-down Gating */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 4 Register */
	#define GCR4 ECReg(EC_Register_Base_Address + 0x16F3)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	/* GCR4[2-0] :  HWBPE ：(R/W) Hardware Bypass Enable  */
	#define HWBPE_Disable 0x00      /*Disable*/
	#define HWBPE_I6BAO   0x01      /*GPI6 input bypassed to BAO*/
	#define HWBPE_I7BBO   0x02      /*GPI7 input bypassed to BBO*/
	#define HWBPE_I6BAO_I7BBO 0x03  /*GPI6 input bypassed to BAO and GPI7 input bypassed to BBO */
	#define HWBPE_I6BAO_I6BBO 0x04  /*GPI6 input bypassed to BAO and BBO*/
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 5 Register */
	#define GCR5 ECReg(EC_Register_Base_Address + 0x16F4)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define               BIT(7)
	//GCR5[6-4] : PLR2DLY :(R/W) Power Good Watch Delay Time
	#define PLR2DLY_100ms()  GCR5 &= ~(BIT4 + BIT5 + BIT6)
	#define PLR2DLY_500ms()  GCR5 = ((GCR5 & ~(BIT4 + BIT5 + BIT6))|(BIT4))
	#define PLR2DLY_1000ms() GCR5 = ((GCR5 & ~(BIT4 + BIT5 + BIT6))|(BIT5))
	#define PLR2DLY_1500ms() GCR5 = ((GCR5 & ~(BIT4 + BIT5 + BIT6))|(BIT4 + BIT5))
	#define PLR2DLY_2000ms() GCR5 = ((GCR5 & ~(BIT4 + BIT5 + BIT6))|(BIT6))
	#define PLR2DLY_2500ms() GCR5 = ((GCR5 & ~(BIT4 + BIT5 + BIT6))|(BIT4 + BIT6))
	#define PLR2DLY_3000ms() GCR5 = ((GCR5 & ~(BIT4 + BIT5 + BIT6))|(BIT5 + BIT6))
	#define PLR2DLY_4000ms() GCR5 |= (BIT4 + BIT5 + BIT6)
	#define PGDRPSEL BIT(3)    /*(R/W) Power Good Drop Pin Select */
	#define PGOODEN  BIT(2)    /*(R/W) Power Good Watch Enable */
	#define TACH1BEN BIT(1)    /*(R/W) TACH 1B Enable (GPJ6)*/
	#define TACH0BEN BIT(0)    /*(R/W) TACH 0B Enable (GPC6)*/
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 6 Register */
	#define GCR6 ECReg(EC_Register_Base_Address + 0x16F5)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	#define CEC1EN    BIT(7)  /*(R/W) CEC1 Enable */
	//#define   BIT(6)
	#define PGWPSEL   BIT(5)  /*(R/W) Power Good Watch Pin Select 0:GPH4_1:GPE0*/
	//#define   BIT(4)
	#define SOUT1EN   BIT(3)  /*(R/W) UART SOUT1 Enable */
	#define SIN1N     BIT(2)  /*(R/W) UART SIN1 Enable */
	#define SOUT0EN   BIT(1)  /*(R/W) UART SOUT0 Enable */
	#define SIN0N     BIT(0)  /*(R/W) UART SIN0 Enable */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 7 Register */
	#define GCR7 ECReg(EC_Register_Base_Address + 0x16F6)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	#define SMCLK2PS BIT(7)   /*(R/W) SMCLK2 Pin Switch 0:GPF6_1:GPC7 */
	//#define  BIT(6) /* */
	//#define  BIT(5) /* */
	//#define  BIT(4) /* */
	//#define  BIT(3) /* */
	//#define  BIT(2) /* */
	//#define  BIT(1) /* */
	//#define  BIT(0) /* */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 8 Register */
	#define GCR8 ECReg(EC_Register_Base_Address + 0x16F7)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7) /* */
	//#define  BIT(6) /* */
	#define CEC0EN        BIT(5) /*(R/W) CEC0 Enable */
	#define PWSW2EN1      BIT(4) /*(R/W) PWRSW WDT 2 Enable 1 */
	#define UART2CTRL2_1  BIT(3) /*(R/W) UART2 interface control 2  00:disable 01:3Pin 10:4Pin 11b:6Pin*/
	#define UART2CTRL2_0  BIT(2)
	#define UART1CTRL2_1  BIT(1) /*(R/W) UART1 interface control 2  00:disable 01:3Pin 10:4Pin 11b:6Pin*/
	#define UART1CTRL2_0  BIT(0)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 9 Register */
	#define GCR9 ECReg(EC_Register_Base_Address + 0x16F8)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7) /* */
	#define PWSW2RPP     BIT(6) /*(R/W) PWRSW WDT2 Output Reset Pulse Polarity */
	//#define  BIT(5) /* */
	//#define  BIT(4) /* */
	#define PWSWDT2GPEN  BIT(3) /*(R/W) PWRSW WDT 2 GPO Output Enable */
	#define PWSW1EN2     BIT(2) /*(R/W) PWRSW WDT 1 Enable 2 */
	#define PWSW1EN1     BIT(1) /*(R/W) PWRSW WDT 1 Enable 1 */
	#define CHKPWRSW     BIT(0) /*(R/W) Check PWRSW */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 10 Register */
	#define GCR10 ECReg(EC_Register_Base_Address + 0x16F9)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//PWSW2RPW[7-5] :(R/W) PWRSW WDT 2 Output Reset Pulse Width
	#define PWSW2RPW_20us()  GCR10 &= ~(BIT5 + BIT6 + BIT7)
	#define PWSW2RPW_200ms() GCR10 = ((GCR10 & ~(BIT5 + BIT6 + BIT7))|(BIT5))
	#define PWSW2RPW_3sec()  GCR10 = ((GCR10 & ~(BIT5 + BIT6 + BIT7))|(BIT6))
	//#define  BIT(4) /* */
	//#define  BIT(3) /* */
	//PWDT2CNTR[0-2] :(R/W) PWRSW WDT 2 Counter Byte
	#define PWDT2CNTR_10sec()  GCR10 &= ~(BIT0 + BIT1 + BIT2)
	#define PWDT2CNTR_8sec()   GCR10 = ((GCR10 & ~(BIT0 + BIT1 + BIT2))|(BIT0))
	#define PWDT2CNTR_12sec()  GCR10 = ((GCR10 & ~(BIT0 + BIT1 + BIT2))|(BIT1))
	#define PWDT2CNTR_7sec()   GCR10 = ((GCR10 & ~(BIT0 + BIT1 + BIT2))|(BIT2))
	#define PWDT2CNTR_15sec()  GCR10 |= (BIT0 + BIT1 + BIT2)
	#define PWDT2CNTR_22sec()  GCR10 = ((GCR10 & ~(BIT0 + BIT1 + BIT2))|(BIT0 + BIT2))
	#define PWDT2CNTR_35sec()  GCR10 = ((GCR10 & ~(BIT0 + BIT1 + BIT2))|(BIT1 + BIT2))
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 11 Register */
	#define GCR11 ECReg(EC_Register_Base_Address + 0x16FA)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7) /* */
	//#define  BIT(6) /* */
	//#define  BIT(5) /* */
	//#define  BIT(4) /* */
	//PWDT1CNTR[0-2] :(R/W) PWRSW WDT 1 Counter Byte
	#define PWDT1CNTR_4sec()  GCR11 &= ~(BIT0 + BIT1 + BIT2+ BIT3)
	#define PWDT1CNTR_5sec()  GCR11 = ((GCR11 & ~(BIT0 + BIT1 + BIT2+ BIT3))|(BIT0))
	#define PWDT1CNTR_6sec()  GCR11 = ((GCR11 & ~(BIT0 + BIT1 + BIT2+ BIT3))|(BIT1))
	#define PWDT1CNTR_7sec()  GCR11 = ((GCR11 & ~(BIT0 + BIT1 + BIT2+ BIT3))|(BIT0 + BIT1))
	#define PWDT1CNTR_8sec()  GCR11 = ((GCR11 & ~(BIT0 + BIT1 + BIT2+ BIT3))|(BIT2))
	#define PWDT1CNTR_9sec()  GCR11 = ((GCR11 & ~(BIT0 + BIT1 + BIT2+ BIT3))|(BIT0 + BIT2))
	#define PWDT1CNTR_10sec()  GCR11 = ((GCR11 & ~(BIT0 + BIT1 + BIT2+ BIT3))|(BIT1 + BIT2))
	#define PWDT1CNTR_11sec()  GCR11 = ((GCR11 & ~(BIT0 + BIT1 + BIT2+ BIT3))|(BIT0 + BIT1 + BIT2))
	#define PWDT1CNTR_12sec()  GCR11 = ((GCR11 & ~(BIT0 + BIT1 + BIT2+ BIT3))|(BIT3))
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 12 Register */
	#define GCR12 ECReg(EC_Register_Base_Address + 0x16FB)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	/* GCR12 :(R/W) GPIO Lock Authentication Data 00h:lock state is off , 01h:lock sate is on*/
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 13 Register */
	#define GCR13 ECReg(EC_Register_Base_Address + 0x16FC)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7) /* */
	//#define  BIT(6) /* */
	//#define  BIT(5) /* */
	//#define  BIT(4) /* */
	//#define  BIT(3) /* */
	#define GPJ0LE BIT(2) /*(R/W) GPJ0 Lock Enable */
	#define GPD7LE BIT(1) /*(R/W) GPD7 Lock Enable */
	#define GPD6LE BIT(0) /*(R/W) GPD6 Lock Enable */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 14 Register */
	#define GCR14 ECReg(EC_Register_Base_Address + 0x16FD)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7) /* */
	//#define  BIT(6) /* */
	//#define  BIT(5) /* */
	//#define  BIT(4) /* */
	#define EUIDIE BIT(3) /*(R/W) WUI Debounce independent Enable */
	//WUIDS[0-2] :(R/W) WUI Debounce Select for WUI0 ,WUI2 ,WUI3 ,WUI5 and PWRSW
	#define WUIDS_Disable()  GCR14 &= ~(BIT0 + BIT1 + BIT2)
	#define WUIDS_16ms()     GCR14 = ((GCR14 & ~(BIT0 + BIT1 + BIT2))|(BIT0))
	#define WUIDS_64ms()     GCR14 = ((GCR14 & ~(BIT0 + BIT1 + BIT2))|(BIT1))
	#define WUIDS_1sec()     GCR14 = ((GCR14 & ~(BIT0 + BIT1 + BIT2))|(BIT0 + BIT1))
	#define WUIDS_2sec()     GCR14 = ((GCR14 & ~(BIT0 + BIT1 + BIT2))|(BIT2))
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 15 Register */
	#define GCR15 ECReg(EC_Register_Base_Address + 0x16FE)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	#define TXDPSEL  BIT(7) /*(R/W) TXD Pin Select 1:GPE6 will be TXD */
	#define RXDPSEL  BIT(6) /*(R/W) RXD Pin Select 1:GPC7 will be RXD */
	#define SMB5EN   BIT(5) /*(R/W) SMBus Channel 5 Enable */
	#define SMB4EN   BIT(4) /*(R/W) SMBus Channel 4 Enable */
	#define TACH2BEN BIT(3) /*(R/W) TACH2B Enable 1:GPJ1 will be TACH2B*/
	#define CMP2GPEN BIT(2) /*(R/W) Comparetor 2 GPIO Enable : Comparetor2 Out to GPD7 */
	#define CMP1GPEN BIT(1) /*(R/W) Comparetor 1 GPIO Enable : Comparetor1 Out to GPH4 */
	#define CMP0GPEN BIT(0) /*(R/W) Comparetor 0 GPIO Enable : Comparetor0 Out to GPH3 */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 16 Register */
	#define GCR16 ECReg(EC_Register_Base_Address + 0x16E0)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7) /* */
	//WUI1DS[4-6] :(R/W) WUI Debounce Select for WUI1
	#define WUI1DS_Disable()  GCR16 &= ~(BIT4 + BIT5 + BIT6)
	#define WUI1DS_16ms()     GCR16 = ((GCR16 & ~(BIT4 + BIT5 + BIT6))|(BIT4))
	#define WUI1DS_64ms()     GCR16 = ((GCR16 & ~(BIT4 + BIT5 + BIT6))|(BIT5))
	#define WUI1DS_1sec()     GCR16 = ((GCR16 & ~(BIT4 + BIT5 + BIT6))|(BIT4 + BIT5))
	#define WUI1DS_2sec()     GCR16 = ((GCR16 & ~(BIT4 + BIT5 + BIT6))|(BIT6))
	//#define  BIT(3) /* */
	//WUI0DS[0-2] :(R/W) WUI Debounce Select for WUI0
	#define WUI0DS_Disable()  GCR16 &= ~(BIT0 + BIT1 + BIT2)
	#define WUI0DS_16ms()     GCR16 = ((GCR16 & ~(BIT0 + BIT1 + BIT2))|(BIT0))
	#define WUI0DS_64ms()     GCR16 = ((GCR16 & ~(BIT0 + BIT1 + BIT2))|(BIT1))
	#define WUI0DS_1sec()     GCR16 = ((GCR16 & ~(BIT0 + BIT1 + BIT2))|(BIT0 + BIT1))
	#define WUI0DS_2sec()     GCR16 = ((GCR16 & ~(BIT0 + BIT1 + BIT2))|(BIT2))
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 17 Register */
	#define GCR17 ECReg(EC_Register_Base_Address + 0x16E1)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7) /* */
	//WUI3DS[4-6] :(R/W) WUI Debounce Select for WUI3
	#define WUI3DS_Disable()  GCR17 &= ~(BIT4 + BIT5 + BIT6)
	#define WUI3DS_16ms()     GCR17 = ((GCR17 & ~(BIT4 + BIT5 + BIT6))|(BIT4))
	#define WUI3DS_64ms()     GCR17 = ((GCR17 & ~(BIT4 + BIT5 + BIT6))|(BIT5))
	#define WUI3DS_1sec()     GCR17 = ((GCR17 & ~(BIT4 + BIT5 + BIT6))|(BIT4 + BIT5))
	#define WUI3DS_2sec()     GCR17 = ((GCR17 & ~(BIT4 + BIT5 + BIT6))|(BIT6))
	//#define  BIT(3) /* */
	//WUI2DS[0-2] :(R/W) WUI Debounce Select for WUI2
	#define WUI2DS_Disable()  GCR17 &= ~(BIT0 + BIT1 + BIT2)
	#define WUI2DS_16ms()     GCR17 = ((GCR17 & ~(BIT0 + BIT1 + BIT2))|(BIT0))
	#define WUI2DS_64ms()     GCR17 = ((GCR17 & ~(BIT0 + BIT1 + BIT2))|(BIT1))
	#define WUI2DS_1sec()     GCR17 = ((GCR17 & ~(BIT0 + BIT1 + BIT2))|(BIT0 + BIT1))
	#define WUI2DS_2sec()     GCR17 = ((GCR17 & ~(BIT0 + BIT1 + BIT2))|(BIT2))
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 18 Register */
	#define GCR18 ECReg(EC_Register_Base_Address + 0x16E2)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7) /* */
	//WUI5DS[4-6] :(R/W) WUI Debounce Select for WUI5
	#define WUI5DS_Disable()  GCR18 &= ~(BIT4 + BIT5 + BIT6)
	#define WUI5DS_16ms()     GCR18 = ((GCR18 & ~(BIT4 + BIT5 + BIT6))|(BIT4))
	#define WUI5DS_64ms()     GCR18 = ((GCR18 & ~(BIT4 + BIT5 + BIT6))|(BIT5))
	#define WUI5DS_1sec()     GCR18 = ((GCR18 & ~(BIT4 + BIT5 + BIT6))|(BIT4 + BIT5))
	#define WUI5DS_2sec()     GCR18 = ((GCR18 & ~(BIT4 + BIT5 + BIT6))|(BIT6))
	//#define  BIT(3) /* */
	//PWRSWDS[0-2] :(R/W) WUI Debounce Select for WUI2
	#define PWRSWDS_Disable()  GCR18 &= ~(BIT0 + BIT1 + BIT2)
	#define PWRSWDS_16ms()     GCR18 = ((GCR18 & ~(BIT0 + BIT1 + BIT2))|(BIT0))
	#define PWRSWDS_64ms()     GCR18 = ((GCR18 & ~(BIT0 + BIT1 + BIT2))|(BIT1))
	#define PWRSWDS_1sec()     GCR18 = ((GCR18 & ~(BIT0 + BIT1 + BIT2))|(BIT0 + BIT1))
	#define PWRSWDS_2sec()     GCR18 = ((GCR18 & ~(BIT0 + BIT1 + BIT2))|(BIT2))
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* ELPM Register */
	#define ELPMCTL ECReg(EC_Register_Base_Address + 0x16E3)

	/* General Control 19 Register */
	#define GCR19 ECReg(EC_Register_Base_Address + 0x16E4)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	#define GPB5VS BIT(7) /*(R/W) 0:3.3V  1:1.8V */
	#define GPB6VS BIT(6) /*(R/W) 0:3.3V  1:1.8V */
	#define GPC1VS BIT(5) /*(R/W) 0:3.3V  1:1.8V */
	#define GPC2VS BIT(4) /*(R/W) 0:3.3V  1:1.8V */
	#define GPC7VS BIT(3) /*(R/W) 0:3.3V  1:1.8V */
	#define GPD0VS BIT(2) /*(R/W) 0:3.3V  1:1.8V */
	#define GPD1VS BIT(1) /*(R/W) 0:3.3V  1:1.8V */
	#define GPD2VS BIT(0) /*(R/W) 0:3.3V  1:1.8V */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 20 Register */
	#define GCR20 ECReg(EC_Register_Base_Address + 0x16E5)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	#define GPD3VS BIT(7) /*(R/W) 0:3.3V  1:1.8V */
	#define GPD4VS BIT(6) /*(R/W) 0:3.3V  1:1.8V */
	#define GPE0VS BIT(5) /*(R/W) 0:3.3V  1:1.8V */
	#define GPE6VS BIT(4) /*(R/W) 0:3.3V  1:1.8V */
	#define GPE7VS BIT(3) /*(R/W) 0:3.3V  1:1.8V */
	#define GPF2VS BIT(2) /*(R/W) 0:3.3V  1:1.8V */
	#define GPF3VS BIT(1) /*(R/W) 0:3.3V  1:1.8V */
	#define GPF4VS BIT(0) /*(R/W) 0:3.3V  1:1.8V */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 21 Register */
	#define GCR21 ECReg(EC_Register_Base_Address + 0x16E6)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	#define GPF5VS BIT(7) /*(R/W) 0:3.3V  1:1.8V */
	#define GPF6VS BIT(6) /*(R/W) 0:3.3V  1:1.8V */
	#define GPF7VS BIT(5) /*(R/W) 0:3.3V  1:1.8V */
	#define GPG1VS BIT(4) /*(R/W) 0:3.3V  1:1.8V */
	#define GPG6VS BIT(3) /*(R/W) 0:3.3V  1:1.8V */
	#define GPH0VS BIT(2) /*(R/W) 0:3.3V  1:1.8V */
	#define GPH1VS BIT(1) /*(R/W) 0:3.3V  1:1.8V */
	#define GPH2VS BIT(0) /*(R/W) 0:3.3V  1:1.8V */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 22 Register */
	#define GCR22 ECReg(EC_Register_Base_Address + 0x16E7)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//VCCPDS[5-7] :(R/W) VCC Power Domain Select
	#define VCCPDS_LPC33V()  GCR22 &= ~(BIT5 + BIT6 + BIT7)
	#define VCCPDS_LPC18V_Ron0()     GCR22 = ((GCR22 & ~(BIT5 + BIT6 + BIT7))|(BIT7))
	#define VCCPDS_LPC18V_Ron5()     GCR22 = ((GCR22 & ~(BIT5 + BIT6 + BIT7))|(BIT7+BIT5))
	#define VCCPDS_LPC18V_Ron10()    GCR22 = ((GCR22 & ~(BIT5 + BIT6 + BIT7))|(BIT7+BIT6))

	//#define  BIT(4)
	#define GPA4VS BIT(3) /*(R/W) 0:3.3V  1:1.8V */
	#define GPA5VS BIT(2) /*(R/W) 0:3.3V  1:1.8V */
	//#define  BIT(1)
	//#define  BIT(0)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 24 Register */
	#define GCR24 ECReg(EC_Register_Base_Address + 0x16E9)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	#define GPA7mA BIT(7) /*(R/W) 0: default 1:2mA */
	#define GPA6mA BIT(6) /*(R/W) 0: default 1:2mA */
	#define GPA5mA BIT(5) /*(R/W) 0: default 1:2mA */
	#define GPA4mA BIT(4) /*(R/W) 0: default 1:2mA */
	#define GPA3mA BIT(3) /*(R/W) 0: default 1:2mA */
	#define GPA2mA BIT(2) /*(R/W) 0: default 1:2mA */
	#define GPA1mA BIT(1) /*(R/W) 0: default 1:2mA */
	#define GPA0mA BIT(0) /*(R/W) 0: default 1:2mA */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 25 Register */
	#define GCR25 ECReg(EC_Register_Base_Address + 0x16EA)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	#define GPF0mA BIT(7) /*(R/W) 0: default 1:2mA */
	#define GPE3mA BIT(6) /*(R/W) 0: default 1:2mA */
	#define GPE2mA BIT(5) /*(R/W) 0: default 1:2mA */
	#define GPE1mA BIT(4) /*(R/W) 0: default 1:2mA */
	#define GPD5mA BIT(3) /*(R/W) 0: default 1:2mA */
	#define GPC5mA BIT(2) /*(R/W) 0: default 1:2mA */
	#define GPC3mA BIT(1) /*(R/W) 0: default 1:2mA */
	#define GPB2mA BIT(0) /*(R/W) 0: default 1:2mA */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 26 Register */
	#define GCR26 ECReg(EC_Register_Base_Address + 0x16EB)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7)
	//#define  BIT(6)
	//#define  BIT(5)
	//#define  BIT(4)
	//#define  BIT(3)
	#define GPH4mA BIT(2) /*(R/W) 0: default 1:2mA */
	#define GPH3mA BIT(1) /*(R/W) 0: default 1:2mA */
	#define GPF1mA BIT(0) /*(R/W) 0: default 1:2mA */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 28 Register */
	#define GCR28 ECReg(EC_Register_Base_Address + 0x16ED)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7)
	//#define  BIT(6)
	//#define  BIT(5)
	//#define  BIT(4)
	#define SMBCH8E BIT(3) /*(R/W) SMBus Channel 8 Enable */
	#define SMBCH7E BIT(2) /*(R/W) SMBus Channel 7 Enable */
	#define SMBCH6E BIT(1) /*(R/W) SMBus Channel 6 Enable */
	//#define               BIT(0)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 31 Register */
	#define GCR31 ECReg(EC_Register_Base_Address + 0x16D0)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	#define OTHWBPG1 BIT(7) /*(R/W) Output Type of Hardware Bypass for GPG1 0:Push-pull 1:Open-drain */
	#define OTHWBPJ1 BIT(6) /*(R/W) Output Type of Hardware Bypass for GPJ1 0:Push-pull 1:Open-drain */
	#define OTHWBPD4 BIT(5) /*(R/W) Output Type of Hardware Bypass for GPD4 0:Push-pull 1:Open-drain */
	#define OTHWBPA7 BIT(4) /*(R/W) Output Type of Hardware Bypass for GPA7 0:Push-pull 1:Open-drain */
	#define HWBPEG1  BIT(3) /*(R/W) Hardware Bypass Enable GPD1 -> GPG1 */
	#define HWBPEJ1  BIT(2) /*(R/W) Hardware Bypass Enable GPD0 -> GPJ1 */
	#define HWBPED4  BIT(1) /*(R/W) Hardware Bypass Enable GPD0 -> GPD4 */
	#define HWBPEA7  BIT(0) /*(R/W) Hardware Bypass Enable GPD0 -> GPA7 */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 32 Register */
	#define GCR32 ECReg(EC_Register_Base_Address + 0x16D1)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7)
	//#define  BIT(6)
	//#define  BIT(5)
	//#define  BIT(4)
	#define ALERTPSEL BIT(3) /*(R/W) ALERT# pin Select  0:GPM6 1:GPJ7*/
	//#define  BIT(2)
	//#define  BIT(1)
	//#define  BIT(0)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* General Control 34 Register */
	#define GCR34 ECReg(EC_Register_Base_Address + 0x16D3)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7)
	#define CHKPWRSW3   BIT(6) /*(W) Check PWRSW 3 */
	#define UARTTXDKSI5 BIT(5) /*(R/W) Debug UART TXD on KSI5 Enable */
	#define CHKPWRSW2   BIT(4) /*(R/W) Check PWRSW 2 */
	//#define  BIT(3)
	//#define  BIT(2)
	//#define  BIT(1)
	#define SSPIQUADEN  BIT(0) /*(R/W) SSPI Quad Enable  */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* GPA Voltage Selection Register */
	#define GPAVSR ECReg(EC_Register_Base_Address + 0x16D4)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	#define GPA7VS BIT(7) /*(R/W) 0:3.3V  1:1.8V */
	#define GPA6VS BIT(6) /*(R/W) 0:3.3V  1:1.8V */
	//#define  BIT(5)
	//#define  BIT(4)
	#define GPA3VS BIT(3) /*(R/W) 0:3.3V  1:1.8V */
	#define GPA2VS BIT(2) /*(R/W) 0:3.3V  1:1.8V */
	#define GPA1VS BIT(1) /*(R/W) 0:3.3V  1:1.8V */
	#define GPA0VS BIT(0) /*(R/W) 0:3.3V  1:1.8V */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* GPB Voltage Selection Register */
	#define GPBVSR ECReg(EC_Register_Base_Address + 0x16D5)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7)
	//#define  BIT(6)
	//#define  BIT(5)
	//#define  BIT(4)
	//#define  BIT(3)
	#define GPB2VS BIT(2) /*(R/W) 0:3.3V  1:1.8V */
	//#define  BIT(1)
	//#define  BIT(0)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* GPC Voltage Selection Register */
	#define GPCVSR ECReg(EC_Register_Base_Address + 0x16D6)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7)
	#define GPC6VS BIT(6) /*(R/W) 0:3.3V  1:1.8V */
	#define GPC5VS BIT(5) /*(R/W) 0:3.3V  1:1.8V */
	#define GPC4VS BIT(4) /*(R/W) 0:3.3V  1:1.8V */
	#define GPC3VS BIT(3) /*(R/W) 0:3.3V  1:1.8V */
	//#define  BIT(2)
	//#define  BIT(1)
	#define GPC0VS BIT(0) /*(R/W) 0:3.3V  1:1.8V */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* GPD Voltage Selection Register */
	#define GPDVSR ECReg(EC_Register_Base_Address + 0x16D7)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	#define GPD7VS BIT(7) /*(R/W) 0:3.3V  1:1.8V */
	#define GPD6VS BIT(6) /*(R/W) 0:3.3V  1:1.8V */
	#define GPD5VS BIT(5) /*(R/W) 0:3.3V  1:1.8V */
	//#define  BIT(4)
	//#define  BIT(3)
	//#define  BIT(2)
	//#define  BIT(1)
	//#define  BIT(0)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* GPE Voltage Selection Register */
	#define GPEVSR ECReg(EC_Register_Base_Address + 0x16D8)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7)
	//#define  BIT(6)
	#define GPE5VS BIT(5) /*(R/W) 0:3.3V  1:1.8V */
	//#define  BIT(4)
	#define GPE3VS BIT(3) /*(R/W) 0:3.3V  1:1.8V */
	#define GPE2VS BIT(2) /*(R/W) 0:3.3V  1:1.8V */
	#define GPE1VS BIT(1) /*(R/W) 0:3.3V  1:1.8V */
	//#define  BIT(0)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* GPF Voltage Selection Register */
	#define GPFVSR ECReg(EC_Register_Base_Address + 0x16D9)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7)
	//#define  BIT(6)
	//#define  BIT(5)
	//#define  BIT(4)
	//#define  BIT(3)
	//#define  BIT(2)
	#define GPF1VS BIT(1) /*(R/W) 0:3.3V  1:1.8V */
	#define GPF0VS BIT(0) /*(R/W) 0:3.3V  1:1.8V */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* GPG Voltage Selection Register */
	#define GPGVSR ECReg(EC_Register_Base_Address + 0x16DA)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7)
	//#define  BIT(6)
	//#define  BIT(5)
	//#define  BIT(4)
	//#define  BIT(3)
	#define GPG2VS BIT(2) /*(R/W) 0:3.3V  1:1.8V */
	//#define  BIT(1)
	#define GPG0VS BIT(0) /*(R/W) 0:3.3V  1:1.8V */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* GPH Voltage Selection Register */
	#define GPHVSR ECReg(EC_Register_Base_Address + 0x16DB)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	#define GPH7VS BIT(7) /*(R/W) 0:3.3V  1:1.8V */
	#define GPH6VS BIT(6) /*(R/W) 0:3.3V  1:1.8V */
	#define GPH5VS BIT(5) /*(R/W) 0:3.3V  1:1.8V */
	#define GPH4VS BIT(4) /*(R/W) 0:3.3V  1:1.8V */
	#define GPH3VS BIT(3) /*(R/W) 0:3.3V  1:1.8V */
	//#define  BIT(2)
	//#define  BIT(1)
	//#define  BIT(0)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* GPI Voltage Selection Register */
	#define GPIVSR ECReg(EC_Register_Base_Address + 0x16DC)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	#define GPI7VS BIT(7) /*(R/W) 0:3.3V  1:1.8V */
	#define GPI6VS BIT(6) /*(R/W) 0:3.3V  1:1.8V */
	#define GPI5VS BIT(5) /*(R/W) 0:3.3V  1:1.8V */
	#define GPI4VS BIT(4) /*(R/W) 0:3.3V  1:1.8V */
	#define GPI3VS BIT(3) /*(R/W) 0:3.3V  1:1.8V */
	#define GPI2VS BIT(2) /*(R/W) 0:3.3V  1:1.8V */
	#define GPI1VS BIT(1) /*(R/W) 0:3.3V  1:1.8V */
	#define GPI0VS BIT(0) /*(R/W) 0:3.3V  1:1.8V */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* GPJ Voltage Selection Register */
	#define GPJVSR ECReg(EC_Register_Base_Address + 0x16DD)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	#define GPJ7VS BIT(7) /*(R/W) 0:3.3V  1:1.8V */
	#define GPJ6VS BIT(6) /*(R/W) 0:3.3V  1:1.8V */
	#define GPJ5VS BIT(5) /*(R/W) 0:3.3V  1:1.8V */
	#define GPJ4VS BIT(4) /*(R/W) 0:3.3V  1:1.8V */
	#define GPJ3VS BIT(3) /*(R/W) 0:3.3V  1:1.8V */
	//#define  BIT(2)
	#define GPJ1VS BIT(1) /*(R/W) 0:3.3V  1:1.8V */
	#define GPJ0VS BIT(0) /*(R/W) 0:3.3V  1:1.8V */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* GP I3C Contorl Register */
	#define GPI3CCR ECReg(EC_Register_Base_Address + 0x16DE)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	//#define  BIT(7)
	//#define  BIT(6)
	//#define  BIT(5)
	//#define  BIT(4)
	//#define  BIT(3)
	//#define  BIT(2)
	#define GPI3CS1E BIT(1) /*(R/W) GP I3C Slave 1 Enable */
	#define GPI3CS0E BIT(0) /*(R/W) GP I3C Slave 0 Enable */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* Power Good Watch Control Register */
	#define PGWCR ECReg(EC_Register_Base_Address + 0x16FF)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	#define PGWM1EN BIT(7) /*(R/W) Power Good Watch Mode 1 Enable */
	#define PGWFS   BIT(6) /*(R/WC) Power Good Watch Flag Status */
	//#define  BIT(5)
	//#define  BIT(4)
	#define PWSW2DLEN BIT(3) /*(R/W) PWRSW WDT 2 to Drop Low Enable  */
	#define PWDT2TDLF BIT(2) /*(R/WC) PWRSW WDT 2 to Drop Flag*/
	//#define  BIT(1)
	//#define  BIT(0)
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* Port A Data Register */
	#define GPDRA ECReg(EC_Register_Base_Address + 0x1601)

	/* Port B Data Register */
	#define GPDRB ECReg(EC_Register_Base_Address + 0x1602)

	/* Port C Data Register */
	#define GPDRC ECReg(EC_Register_Base_Address + 0x1603)

	/* Port D Data Register */
	#define GPDRD ECReg(EC_Register_Base_Address + 0x1604)

	/* Port E Data Register */
	#define GPDRE ECReg(EC_Register_Base_Address + 0x1605)

	/* Port F Data Register */
	#define GPDRF ECReg(EC_Register_Base_Address + 0x1606)

	/* Port G Data Register */
	#define GPDRG ECReg(EC_Register_Base_Address + 0x1607)

	/* Port H Data Register */
	#define GPDRH ECReg(EC_Register_Base_Address + 0x1608)

	/* Port I Data Register */
	#define GPDRI ECReg(EC_Register_Base_Address + 0x1609)

	/* Port J Data Register */
	#define GPDRJ ECReg(EC_Register_Base_Address + 0x160A)

	/* Port K Data Register */
	#define GPDRK ECReg(EC_Register_Base_Address + 0x160B)

	/* Port L Data Register */
	#define GPDRL ECReg(EC_Register_Base_Address + 0x160C)

	/* Port M Data Register */
	#define GPDRM ECReg(EC_Register_Base_Address + 0x160D)

	/* Port N Data Register */
	#define GPDRN ECReg(EC_Register_Base_Address + 0x160E)

	/* GPIO control register */
	/* Port Control A0 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRA0 ECReg(EC_Register_Base_Address + 0x1610)

	/* Port Control A1 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRA1 ECReg(EC_Register_Base_Address + 0x1611)

	/* Port Control A3 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRA2 ECReg(EC_Register_Base_Address + 0x1612)

	/* Port Control A3 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRA3 ECReg(EC_Register_Base_Address + 0x1613)

	/* Port Control A4 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRA4 ECReg(EC_Register_Base_Address + 0x1614)

	/* Port Control A5 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRA5 ECReg(EC_Register_Base_Address + 0x1615)

	/* Port Control A6 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRA6 ECReg(EC_Register_Base_Address + 0x1616)

	/* Port Control A7 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRA7 ECReg(EC_Register_Base_Address + 0x1617)

	/* Port Control B0 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRB0 ECReg(EC_Register_Base_Address + 0x1618)

	/* Port Control B1 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRB1 ECReg(EC_Register_Base_Address + 0x1619)

	/* Port Control B2 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRB2 ECReg(EC_Register_Base_Address + 0x161A)

	/* Port Control B3 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRB3 ECReg(EC_Register_Base_Address + 0x161B)

	/* Port Control B4 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRB4 ECReg(EC_Register_Base_Address + 0x161C)

	/* Port Control B5 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRB5 ECReg(EC_Register_Base_Address + 0x161D)

	/* Port Control B6 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRB6 ECReg(EC_Register_Base_Address + 0x161E)

	/* Port Control B7 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRB7 ECReg(EC_Register_Base_Address + 0x161F)

	/* Port Control C0 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRC0 ECReg(EC_Register_Base_Address + 0x1620)

	/* Port Control C1 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRC1 ECReg(EC_Register_Base_Address + 0x1621)

	/* Port Control C2 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRC2 ECReg(EC_Register_Base_Address + 0x1622)

	/* Port Control C3 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRC3 ECReg(EC_Register_Base_Address + 0x1623)

	/* Port Control C4 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRC4 ECReg(EC_Register_Base_Address + 0x1624)

	/* Port Control C5 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRC5 ECReg(EC_Register_Base_Address + 0x1625)

	/* Port Control C6 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRC6 ECReg(EC_Register_Base_Address + 0x1626)

	/* Port Control C7 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRC7 ECReg(EC_Register_Base_Address + 0x1627)

	/* Port Control D0 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRD0 ECReg(EC_Register_Base_Address + 0x1628)

	/* Port Control D1 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRD1 ECReg(EC_Register_Base_Address + 0x1629)

	/* Port Control D2 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRD2 ECReg(EC_Register_Base_Address + 0x162A)

	/* Port Control D3 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRD3 ECReg(EC_Register_Base_Address + 0x162B)

	/* Port Control D4 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRD4 ECReg(EC_Register_Base_Address + 0x162C)

	/* Port Control D5 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRD5 ECReg(EC_Register_Base_Address + 0x162D)

	/* Port Control D6 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRD6 ECReg(EC_Register_Base_Address + 0x162E)

	/* Port Control D7 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRD7 ECReg(EC_Register_Base_Address + 0x162F)

	/* Port Control E0 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRE0 ECReg(EC_Register_Base_Address + 0x1630)

	/* Port Control E1 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRE1 ECReg(EC_Register_Base_Address + 0x1631)

	/* Port Control E2 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRE2 ECReg(EC_Register_Base_Address + 0x1632)

	/* Port Control E3 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRE3 ECReg(EC_Register_Base_Address + 0x1633)

	/* Port Control E4 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRE4 ECReg(EC_Register_Base_Address + 0x1634)

	/* Port Control E5 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRE5 ECReg(EC_Register_Base_Address + 0x1635)

	/* Port Control E6 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRE6 ECReg(EC_Register_Base_Address + 0x1636)

	/* Port Control E7 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRE7 ECReg(EC_Register_Base_Address + 0x1637)

	/* Port Control F0 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRF0 ECReg(EC_Register_Base_Address + 0x1638)

	/* Port Control F1 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRF1 ECReg(EC_Register_Base_Address + 0x1639)

	/* Port Control F2 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRF2 ECReg(EC_Register_Base_Address + 0x163A)

	/* Port Control F3 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRF3 ECReg(EC_Register_Base_Address + 0x163B)

	/* Port Control F4 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRF4 ECReg(EC_Register_Base_Address + 0x163C)

	/* Port Control F5 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRF5 ECReg(EC_Register_Base_Address + 0x163D)

	/* Port Control F6 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRF6 ECReg(EC_Register_Base_Address + 0x163E)

	/* Port Control F7 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRF7 ECReg(EC_Register_Base_Address + 0x163F)

	/* Port Control G0 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRG0 ECReg(EC_Register_Base_Address + 0x1640)

	/* Port Control G1 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRG1 ECReg(EC_Register_Base_Address + 0x1641)

	/* Port Control G2 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRG2 ECReg(EC_Register_Base_Address + 0x1642)

	/* Port Control G3 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRG3 ECReg(EC_Register_Base_Address + 0x1643)

	/* Port Control G4 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRG4 ECReg(EC_Register_Base_Address + 0x1644)

	/* Port Control G5 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRG5 ECReg(EC_Register_Base_Address + 0x1645)

	/* Port Control G6 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRG6 ECReg(EC_Register_Base_Address + 0x1646)

	/* Port Control G7 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRG7 ECReg(EC_Register_Base_Address + 0x1647)

	/* Port Control H0 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRH0 ECReg(EC_Register_Base_Address + 0x1648)

	/* Port Control H1 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRH1 ECReg(EC_Register_Base_Address + 0x1649)

	/* Port Control H2 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRH2 ECReg(EC_Register_Base_Address + 0x164A)

	/* Port Control H3 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRH3 ECReg(EC_Register_Base_Address + 0x164B)

	/* Port Control H4 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRH4 ECReg(EC_Register_Base_Address + 0x164C)

	/* Port Control H5 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRH5 ECReg(EC_Register_Base_Address + 0x164D)

	/* Port Control H6 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRH6 ECReg(EC_Register_Base_Address + 0x164E)

	/* Port Control H7 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRH7 ECReg(EC_Register_Base_Address + 0x164F)

	/* Port Control I0 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRI0 ECReg(EC_Register_Base_Address + 0x1650)

	/* Port Control I1 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRI1 ECReg(EC_Register_Base_Address + 0x1651)

	/* Port Control I2 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRI2 ECReg(EC_Register_Base_Address + 0x1652)

	/* Port Control I3 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRI3 ECReg(EC_Register_Base_Address + 0x1653)

	/* Port Control I4 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRI4 ECReg(EC_Register_Base_Address + 0x1654)

	/* Port Control I5 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRI5 ECReg(EC_Register_Base_Address + 0x1655)

	/* Port Control I6 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRI6 ECReg(EC_Register_Base_Address + 0x1656)

	/* Port Control I7 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRI7 ECReg(EC_Register_Base_Address + 0x1657)

	/* Port Control J0 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRJ0 ECReg(EC_Register_Base_Address + 0x1658)

	/* Port Control J1 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRJ1 ECReg(EC_Register_Base_Address + 0x1659)

	/* Port Control J2 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRJ2 ECReg(EC_Register_Base_Address + 0x165A)

	/* Port Control J3 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRJ3 ECReg(EC_Register_Base_Address + 0x165B)

	/* Port Control J4 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRJ4 ECReg(EC_Register_Base_Address + 0x165C)

	/* Port Control J5 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRJ5 ECReg(EC_Register_Base_Address + 0x165D)

	/* Port Control J6 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRJ6 ECReg(EC_Register_Base_Address + 0x165E)

	/* Port Control J7 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRJ7 ECReg(EC_Register_Base_Address + 0x165F)

	/* Port Control K0 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRK0 ECReg(EC_Register_Base_Address + 0x1690)

	/* Port Control K1 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRK1 ECReg(EC_Register_Base_Address + 0x1691)

	/* Port Control K2 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRK2 ECReg(EC_Register_Base_Address + 0x1692)

	/* Port Control K3 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRK3 ECReg(EC_Register_Base_Address + 0x1693)

	/* Port Control K4 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRK4 ECReg(EC_Register_Base_Address + 0x1694)

	/* Port Control K5 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRK5 ECReg(EC_Register_Base_Address + 0x1695)

	/* Port Control K6 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRK6 ECReg(EC_Register_Base_Address + 0x1696)

	/* Port Control K7 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRK7 ECReg(EC_Register_Base_Address + 0x1697)

	/* Port Control L0 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRL0 ECReg(EC_Register_Base_Address + 0x1698)

	/* Port Control L1 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRL1 ECReg(EC_Register_Base_Address + 0x1699)

	/* Port Control L2 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRL2 ECReg(EC_Register_Base_Address + 0x169A)

	/* Port Control L3 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRL3 ECReg(EC_Register_Base_Address + 0x169B)

	/* Port Control L4 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRL4 ECReg(EC_Register_Base_Address + 0x169C)

	/* Port Control L5 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRL5 ECReg(EC_Register_Base_Address + 0x169D)

	/* Port Control L6 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRL6 ECReg(EC_Register_Base_Address + 0x169E)

	/* Port Control L7 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRL7 ECReg(EC_Register_Base_Address + 0x169F)

	/* Port Control M0 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRM0 ECReg(EC_Register_Base_Address + 0x16A0)

	/* Port Control M1 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRM1 ECReg(EC_Register_Base_Address + 0x16A1)

	/* Port Control M2 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRM2 ECReg(EC_Register_Base_Address + 0x16A2)

	/* Port Control M3 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRM3 ECReg(EC_Register_Base_Address + 0x16A3)

	/* Port Control M4 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRM4 ECReg(EC_Register_Base_Address + 0x16A4)

	/* Port Control M5 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRM5 ECReg(EC_Register_Base_Address + 0x16A5)

	/* Port Control M6 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRM6 ECReg(EC_Register_Base_Address + 0x16A6)

	/* Port Control N0 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRN0 ECReg(EC_Register_Base_Address + 0x16A8)

	/* Port Control N1 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRN1 ECReg(EC_Register_Base_Address + 0x16A9)

	/* Port Control N2 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRN2 ECReg(EC_Register_Base_Address + 0x16AA)

	/* Port Control N3 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRN3 ECReg(EC_Register_Base_Address + 0x16AB)

	/* Port Control N4 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRN4 ECReg(EC_Register_Base_Address + 0x16AC)

	/* Port Control N5 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRN5 ECReg(EC_Register_Base_Address + 0x16AD)

	/* Port Control N6 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRN6 ECReg(EC_Register_Base_Address + 0x16AE)

	/* Port Control N7 Registers */
	/* ALT:0x00  INPUT:0x80 OUTPUT:0x40 PULL_UP:0x04 PULL_DW:0x02 */
	#define GPCRN7 ECReg(EC_Register_Base_Address + 0x16AF)

	/* Port Data Mirror Register */
	/* Port A Data Mirror Register */
	#define GPDMRA ECReg(EC_Register_Base_Address + 0x1661)

	/* Port B Data Mirror Register */
	#define GPDMRB ECReg(EC_Register_Base_Address + 0x1662)

	/* Port C Data Mirror Register */
	#define GPDMRC ECReg(EC_Register_Base_Address + 0x1663)

	/* Port D Data Mirror Register */
	#define GPDMRD ECReg(EC_Register_Base_Address + 0x1664)

	/* Port E Data Mirror Register */
	#define GPDMRE ECReg(EC_Register_Base_Address + 0x1665)

	/* Port F Data Mirror Register */
	#define GPDMRF ECReg(EC_Register_Base_Address + 0x1666)

	/* Port G Data Mirror Register */
	#define GPDMRG ECReg(EC_Register_Base_Address + 0x1667)

	/* Port H Data Mirror Register */
	#define GPDMRH ECReg(EC_Register_Base_Address + 0x1668)

	/* Port I Data Mirror Register */
	#define GPDMRI ECReg(EC_Register_Base_Address + 0x1669)

	/* Port J Data Mirror Register */
	#define GPDMRJ ECReg(EC_Register_Base_Address + 0x166A)

	/* Port K Data Mirror Register */
	#define GPDMRK ECReg(EC_Register_Base_Address + 0x166B)

	/* Port L Data Mirror Register */
	#define GPDMRL ECReg(EC_Register_Base_Address + 0x166C)

	/* Port M Data Mirror Register */
	#define GPDMRM ECReg(EC_Register_Base_Address + 0x166D)
	#define ESPI_CS_PIN     BIT(5)

	/* Port N Data Mirror Register */
	#define GPDMRN ECReg(EC_Register_Base_Address + 0x166E)

	/* Output Type A Register */
	/* 0:Push-Pull Output  1:Open-drain Output  */
	#define GPOTA ECReg(EC_Register_Base_Address + 0x1671)

	/* Output Type B Register */
	/* 0:Push-Pull Output  1:Open-drain Output  */
	#define GPOTB ECReg(EC_Register_Base_Address + 0x1672)

	/* Output Type C Register */
	/* 0:Push-Pull Output  1:Open-drain Output  */
	#define GPOTC ECReg(EC_Register_Base_Address + 0x1673)

	/* Output Type D Register */
	/* 0:Push-Pull Output  1:Open-drain Output  */
	#define GPOTD ECReg(EC_Register_Base_Address + 0x1674)

	/* Output Type E Register */
	/* 0:Push-Pull Output  1:Open-drain Output  */
	#define GPOTE ECReg(EC_Register_Base_Address + 0x1675)

	/* Output Type F Register */
	/* 0:Push-Pull Output  1:Open-drain Output  */
	#define GPOTF ECReg(EC_Register_Base_Address + 0x1676)

	/* Output Type G Register */
	/* 0:Push-Pull Output  1:Open-drain Output  */
	#define GPOTG ECReg(EC_Register_Base_Address + 0x1677)

	/* Output Type H Register */
	/* 0:Push-Pull Output  1:Open-drain Output  */
	#define GPOTH ECReg(EC_Register_Base_Address + 0x1678)

	/* Output Type I Register */
	/* 0:Push-Pull Output  1:Open-drain Output  */
	#define GPOTI ECReg(EC_Register_Base_Address + 0x1679)

	/* Output Type J Register */
	/* 0:Push-Pull Output  1:Open-drain Output  */
	#define GPOTJ ECReg(EC_Register_Base_Address + 0x167A)





#endif // } EC_Chip_IT513xx