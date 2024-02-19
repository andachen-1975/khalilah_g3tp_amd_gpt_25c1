/*
 * ****************************************************************************
 * (18xxh) PWM & SmartAuto Fan Control (PWM)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{


/* Channel 0 Clock Prescaler Register */
#define C0CPRS ECReg(EC_Register_Base_Address + 0x1800)

/* Cycle Time 0 */
#define CTR ECReg(EC_Register_Base_Address + 0x1801)
#define CTR0 CTR

/* Cycle Time Register 0 High Byte*/
#define CTR0HB ECReg(EC_Register_Base_Address + 0x1860)

/* Cycle Time 1 */
#define CTR1 ECReg(EC_Register_Base_Address + 0x1841)

/* Cycle Time 1 MSB */
#define CTR1M ECReg(EC_Register_Base_Address + 0x185B)
#define CTR1HB CTR1M

/* Cycle Time 2 */
#define CTR2 ECReg(EC_Register_Base_Address + 0x1842)

/* Cycle Time Register 2 High Byte*/
#define CTR2HB ECReg(EC_Register_Base_Address + 0x1862)

/* Cycle Time 3 */
#define CTR3 ECReg(EC_Register_Base_Address + 0x1843)

/* Cycle Time Register 3 High Byte*/
#define CTR3HB ECReg(EC_Register_Base_Address + 0x1863)
//----------------------------------------------------------------------------
//n : 0,1,2,3 , _Cycle_Time : [9:0] (10bits)
//Ex:  CTR2 = 0x34;  CTR2HB = 0x01;  ==> PWM_CTR(2,0x134)
#define PWM_CTR(n,_Cycle_Time)   CTR##n =(BYTE)_Cycle_Time;  CTR##n##HB =(BYTE)((_Cycle_Time>>8)&0x03)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Channel 0 PWM Duty Cycle */
#define DCR0 ECReg(EC_Register_Base_Address + 0x1802)

/* Channel 0 PWM Duty Cycle High Byte */
#define DCR0HB ECReg(EC_Register_Base_Address + 0x1864)

/* Channel 1 PWM Duty Cycle */
#define DCR1 ECReg(EC_Register_Base_Address + 0x1803)

/* Channel 1 PWM Duty Cycle High Byte */
#define DCR1HB ECReg(EC_Register_Base_Address + 0x1865)

/* Channel 2 PWM Duty Cycle */
#define DCR2 ECReg(EC_Register_Base_Address + 0x1804)

/* Channel 2 PWM Duty Cycle MSB */
#define DCR2M ECReg(EC_Register_Base_Address + 0x185C)
#define DCR2HB DCR2M

/* Channel 3 PWM Duty Cycle */
#define DCR3 ECReg(EC_Register_Base_Address + 0x1805)

/* Channel 3 PWM Duty Cycle MSB */
#define DCR3M ECReg(EC_Register_Base_Address + 0x185D)
#define DCR3HB DCR3M

/* Channel 4 PWM Duty Cycle */
#define DCR4 ECReg(EC_Register_Base_Address + 0x1806)

/* Channel 4 PWM Duty Cycle High Byte */
#define DCR4HB ECReg(EC_Register_Base_Address + 0x1868)

/* Channel 5 PWM Duty Cycle */
#define DCR5 ECReg(EC_Register_Base_Address + 0x1807)

/* Channel 5 PWM Duty Cycle High Byte */
#define DCR5HB ECReg(EC_Register_Base_Address + 0x1869)

/* Channel 6 PWM Duty Cycle */
#define DCR6 ECReg(EC_Register_Base_Address + 0x1808)

/* Channel 6 PWM Duty Cycle High Byte */
#define DCR6HB ECReg(EC_Register_Base_Address + 0x186A)

/* Channel 7 PWM Duty Cycle */
#define DCR7 ECReg(EC_Register_Base_Address + 0x1809)

/* Channel 7 PWM Duty Cycle High Byte */
#define DCR7HB ECReg(EC_Register_Base_Address + 0x186B)
//----------------------------------------------------------------------------
//n : 0,1,2,3,4,5,6,7  , _Duty_Time : [9:0] (10bits)
//Ex:  DCR4 = 0x34;  DCR4HB = 0x01;  ==> PWM_DCR(4,0x134)
#define PWM_DCR(n,_Duty_Time)   DCR##n =(BYTE)_Duty_Time;  DCR##n##HB =(BYTE)((_Duty_Time>>8)&0x03)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* PWM Polarity */
#define PWMPOL ECReg(EC_Register_Base_Address + 0x180A)
//----------------------------------------------------------------------------
#define PWMPOL_PWM7_Inverse  BIT(7) /*(R/W) Inverse PWM7 Output */
#define PWMPOL_PWM6_Inverse  BIT(6) /*(R/W) Inverse PWM6 Output */
#define PWMPOL_PWM5_Inverse  BIT(5) /*(R/W) Inverse PWM5 Output */
#define PWMPOL_PWM4_Inverse  BIT(4) /*(R/W) Inverse PWM4 Output */
#define PWMPOL_PWM3_Inverse  BIT(3) /*(R/W) Inverse PWM3 Output */
#define PWMPOL_PWM2_Inverse  BIT(2) /*(R/W) Inverse PWM2 Output */
#define PWMPOL_PWM1_Inverse  BIT(1) /*(R/W) Inverse PWM1 Output */
#define PWMPOL_PWM0_Inverse  BIT(0) /*(R/W) Inverse PWM0 Output */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Prescaler Clock Frequency Select Register */
#define PCFSR ECReg(EC_Register_Base_Address + 0x180B)

/* PWM Clock 6MHz Select Register */
#define CLK6MSEL ECReg(EC_Register_Base_Address + 0x1840)
//----------------------------------------------------------------------------
#define CLK6MSEL_CTRMode BIT(4) /*(R) Cycle Time Reg. Mode 0b:1 cycle time mode (CTR0 only) 1b:4 cycle time mode(CTR0~3) */

enum _PWM_PCFSR_enum {  
   CnstPWM_PCFSR_32Khz = 0x00, //0x00
   CnstPWM_PCFSR_FreqEC,       //0x01 (FreqEC = 9.2Mhz)
   CnstPWM_PCFSR_6Mhz,         //0x02  
	}; 
//Ex : SET_PWM_Prescaler_Clock_Select(2, CnstPWM_PCFSR_FreqEC) 
// n : 0,1,2,3
#define SET_PWM_Prescaler_Clock_Select(n, _Freq_Select)     \
	do{                                                  \
		if(IS_MASK_SET(_Freq_Select,BIT(0))){ SET_MASK(PCFSR, BIT(n));     \
		}else{   CLEAR_MASK(PCFSR, BIT(n)); }                              \
                                                                           \
	    if(IS_MASK_SET(_Freq_Select,BIT(1))){ SET_MASK(CLK6MSEL, BIT(n));  \
		}else{  CLEAR_MASK(CLK6MSEL, BIT(n)); }                            \
	}while(0)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Prescaler Clock Source Select Group Low */
#define PCSSGL ECReg(EC_Register_Base_Address + 0x180C)

/* Prescaler Clock Source Select Group High */
#define PCSSGH ECReg(EC_Register_Base_Address + 0x180D)
//----------------------------------------------------------------------------
//[Example]    
// Prescaler_Clock_Source_Select_PWM(1,CnstPWM_PCSSG_C4CPRS) 

enum _PWM_PCSSG_enum {  
   CnstPWM_PCSSG_C0CPRS  = 0x00, //0x00
   CnstPWM_PCSSG_C4CPRS,    //0x01
   CnstPWM_PCSSG_C6CPRS,   //0x02
   CnstPWM_PCSSG_C7CPRS,   //0x03  
	}; 

typedef volatile union _PWM_PCSSG_ {
	unsigned short word;
	struct {
        unsigned char PCSSG_PCS0 : 2;   /*(R/W) PCSSGL[1:0] */ 
        unsigned char PCSSG_PCS1 : 2;   /*(R/W) PCSSGL[3:2] */ 
        unsigned char PCSSG_PCS2 : 2;   /*(R/W) PCSSGL[5:4] */ 
        unsigned char PCSSG_PCS3 : 2;   /*(R/W) PCSSGL[7:6] */ 
        unsigned char PCSSG_PCS4 : 2;   /*(R/W) PCSSGH[1:0] */ 
        unsigned char PCSSG_PCS5 : 2;   /*(R/W) PCSSGH[3:2] */ 
        unsigned char PCSSG_PCS6 : 2;   /*(R/W) PCSSGH[5:3] */ 
        unsigned char PCSSG_PCS7 : 2;   /*(R/W) PCSSGH[7:6] */ 
	} field;
}_sPWM_PCSSG_;

#define Reg_PCSSG (*((_sPWM_PCSSG_ *)(EC_Register_Base_Address + 0x180C)))

//n: 0,1,2,3,4,5,6,7
#define Prescaler_Clock_Source_Select_PWM(n,_Clock_Sel_)  Reg_PCSSG.field.PCSSG_PCS##n = _Clock_Sel_ 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Prescaler Clock Source Gating Register */
#define PCSGR ECReg(EC_Register_Base_Address + 0x180F)
//----------------------------------------------------------------------------
#define PCSGR_PWM7_CLK_Gating  BIT(7) /*(R/W) PWM7 Prescaler Clock Souece Gating */
#define PCSGR_PWM6_CLK_Gating  BIT(6) /*(R/W) PWM6 Prescaler Clock Souece Gating */
#define PCSGR_PWM5_CLK_Gating  BIT(5) /*(R/W) PWM5 Prescaler Clock Souece Gating */
#define PCSGR_PWM4_CLK_Gating  BIT(4) /*(R/W) PWM4 Prescaler Clock Souece Gating */
#define PCSGR_PWM3_CLK_Gating  BIT(3) /*(R/W) PWM3 Prescaler Clock Souece Gating */
#define PCSGR_PWM2_CLK_Gating  BIT(2) /*(R/W) PWM2 Prescaler Clock Souece Gating */
#define PCSGR_PWM1_CLK_Gating  BIT(1) /*(R/W) PWM1 Prescaler Clock Souece Gating */
#define PCSGR_PWM0_CLK_Gating  BIT(0) /*(R/W) PWM0 Prescaler Clock Souece Gating */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Fan 1 Tachometer LSB Reading */
#define F1TLRR ECReg(EC_Register_Base_Address + 0x181E)

/* Fan 1 Tachometer MSB Reading */
#define F1TMRR ECReg(EC_Register_Base_Address + 0x181F)

/* Fan 2 Tachometer LSB Reading */
#define F2TLRR ECReg(EC_Register_Base_Address + 0x1820)

/* Fan 2 Tachometer MSB Reading */
#define F2TMRR ECReg(EC_Register_Base_Address + 0x1821)

/* Fan 3 Tachometer LSB Reading  */ //When BME (PWM5TOCTRL.bit4) == 0 
#define F3TLRR ECReg(EC_Register_Base_Address + 0x1845)

/* Fan 3 Tachometer MSB Reading*/ //When BME (PWM5TOCTRL.bit4) == 0 
#define F3TMRR ECReg(EC_Register_Base_Address + 0x1846)
//----------------------------------------------------------------------------
//Ex : ITempW01 = GET_PWM_Fan_Tachometer(1);
// n: 1,2,3
#define GET_PWM_Fan_Tachometer(n)  (F##n##TMRR*0x100)+F##n##TLRR  /*(R)  Fan  Tachometer Reading*/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Zone Interrupt Status Control */
#define ZINTSCR ECReg(EC_Register_Base_Address + 0x1822)
//----------------------------------------------------------------------------
#define T0DIE BIT(5) /* Enable Tach0A/Tach0B Interrupt */
#define T0DIC BIT(4) /* Tach0A/Tach0B Interrupt Clear */
#define T0DIS BIT(3) /* Tach0A/Tach0B Interrupt Status */
#define T1DIE BIT(2) /* Enable Tach1A/Tach1B Interrupt */
#define T1DIC BIT(1) /* Tach1A/Tach1B Interrupt Clear */
#define T1DIS BIT(0) /* Tach1A/Tach1B Interrupt Status */
//----------------------------------------------------------------------------
//#define   BIT(7) /*(R/W) PWM7 Prescaler Clock Souece Gating */
//#define   BIT(6) /*(R/W) PWM6 Prescaler Clock Souece Gating */
#define ZINTSCR_T0DIE  BIT(5) /*(R/W) TACH0A/TACH0B Data-valid Interrupt Enable */
#define ZINTSCR_T0DIC  BIT(4) /*(R/WC) TACH0A/TACH0B Data-valid Interrupt Clear */
#define ZINTSCR_T0DIS  BIT(3) /*(R)   TACH0A/TACH0B Data-valid Interrupt Status */
#define ZINTSCR_T1DIE  BIT(2) /*(R/W) TACH1A/TACH1B Data-valid Interrupt Enable */
#define ZINTSCR_T1DIC  BIT(1) /*(R/WC) TACH1A/TACH1B Data-valid Interrupt Clear */
#define ZINTSCR_T1DIS  BIT(0) /*(R)   TACH1A/TACH1B Data-valid Interrupt Status */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* PWM Clock Control Register */
#define ZTIER ECReg(EC_Register_Base_Address + 0x1823)
//----------------------------------------------------------------------------
#define ZTIER_PCCE   BIT(1) /*(R/W) PWM Clock Counter Enable */
#define ZTIER_PWMTM  BIT(0) /*(R/W) PWM Test Mode */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Channel 4 Clock Prescaler Register */
#define C4CPRS ECReg(EC_Register_Base_Address + 0x1827)

/* Channel 4 Clock Prescaler MSB Register */
#define C4MCPRS ECReg(EC_Register_Base_Address + 0x1828)

/* Channel 6 Clock Prescaler Register */
#define C6CPRS ECReg(EC_Register_Base_Address + 0x182B)

/* Channel 6 Clock Prescaler MSB Register */
#define C6MCPRS ECReg(EC_Register_Base_Address + 0x182C)

/* Channel 7 Clock Prescaler Register */
#define C7CPRS ECReg(EC_Register_Base_Address + 0x182D)

/* Channel 7 Clock Prescaler MSB Register */
#define C7MCPRS ECReg(EC_Register_Base_Address + 0x182E)
//----------------------------------------------------------------------------
//Ex : SET_PWM_Clock_Prescaler(4,(word)xxxxh);
// n: 4,6,7
#define SET_PWM_Clock_Prescaler(n,_Clock_Prescaler_Value_)  C##n##CPRS =(BYTE)_Clock_Prescaler_Value_;  C##n##MCPRS =(BYTE)(_Clock_Prescaler_Value_>>8)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* PWM5 Timeout Control Register */
#define PWM5TOCTRL ECReg(EC_Register_Base_Address + 0x1844)
//----------------------------------------------------------------------------
#define PWM5TOCTRL_T2BDE  BIT(6) /*(R/W) TACH2 Backlight Debounce Enable */
#define PWM5TOCTRL_BME    BIT(4) /*(R/W) Tachometer 2 Backlight Mode Enable 0b: rpm mode 1b: backlight mode */

enum _PWM_PWM5TOSEL_enum {  
   CnstPWM5TOSEL_Disable = 0x00,
   CnstPWM5TOSEL_1000ms,   //0x01
   CnstPWM5TOSEL_1500ms,   //0x02
   CnstPWM5TOSEL_2000ms,   //0x03
   CnstPWM5TOSEL_2500ms,   //0x04
   CnstPWM5TOSEL_3000ms,   //0x05
   CnstPWM5TOSEL_3500ms,   //0x06
   CnstPWM5TOSEL_4000ms,   //0x07  
	}; 
#define CnstPWM5TOSEL_Mask 0x07	
#define PWM5TOCTRL_PWM5TOSEL(_x_)  PWM5TOCTRL = ((PWM5TOCTRL & ~(CnstPWM5TOSEL_Mask))|(_x_))     /*(R/W) [2:0] PWM5 Timeout Period Selection */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Color Frequency LSB Register */ //When BME (PWM5TOCTRL.bit4) == 1 
#define CFLRR F3TLRR

/* Color Frequency MSB Register */ //When BME (PWM5TOCTRL.bit4) == 1 
#define CFMRR F3TMRR
//----------------------------------------------------------------------------
//Ex : ITempW01 = GET_PWM_Color_Frequency();
 #define GET_PWM_Color_Frequency()  (CFMRR*0x100)+CFLRR
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Zone Interrupt Status Control 2 */
#define ZINTSCR2 ECReg(EC_Register_Base_Address + 0x1847)
//----------------------------------------------------------------------------
#define ZINTSCR2_T2BTS  BIT(6) /*(R/W1C) TACH2 Backlight Timeout Status */
#define ZINTSCR2_T2DIE  BIT(2) /*(R/W)  TACH2 Data-valid Interrupt Enable */
#define ZINTSCR2_T2DIC  BIT(1) /*(R/WC) TACH2 Data-valid Interrupt Clear */
#define ZINTSCR2_T2DIS  BIT(0) /*(R)    TACH2 Data-valid Interrupt Status */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Tachometer Switch Control Register */
#define TSWCTLR ECReg(EC_Register_Base_Address + 0x1848)
//----------------------------------------------------------------------------
#define TSWCTLR_T0DVS   BIT(3) /*(R/WC) TACH0 Data-valid Status */
#define TSWCTLR_T0CHSEL BIT(2) /*(R/W) TACH0A/TACH0B Channel Selection 0b:TACH0A 1b:TACH0B*/
#define TSWCTLR_T1DVS   BIT(1) /*(R/WC) TACH1 Data-valid Status */
#define TSWCTLR_T1CHSEL BIT(0) /*(R/W) TACH1A/TACH1B Channel Selection 0b:TACH1A 1b:TACH1B*/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* PWM Output Open-Drain Enable Register */
#define PWMODENR ECReg(EC_Register_Base_Address + 0x1849)
//----------------------------------------------------------------------------
#define PWMODENR_PWM7ODEN  BIT(7) /*(R/W) PWM7 Prescaler Clock Souece Gating */
#define PWMODENR_PWM6ODEN  BIT(6) /*(R/W) PWM6 Prescaler Clock Souece Gating */
#define PWMODENR_PWM5ODEN  BIT(5) /*(R/W) PWM5 Prescaler Clock Souece Gating */
#define PWMODENR_PWM4ODEN  BIT(4) /*(R/W) PWM4 Prescaler Clock Souece Gating */
#define PWMODENR_PWM3ODEN  BIT(3) /*(R/W) PWM3 Prescaler Clock Souece Gating */
#define PWMODENR_PWM2ODEN  BIT(2) /*(R/W) PWM2 Prescaler Clock Souece Gating */
#define PWMODENR_PWM1ODEN  BIT(1) /*(R/W) PWM1 Prescaler Clock Souece Gating */
#define PWMODENR_PWM0ODEN  BIT(0) /*(R/W) PWM0 Prescaler Clock Souece Gating */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/*(R) Backlight Duty Register (TACH2)*/
#define BLDR ECReg(EC_Register_Base_Address + 0x184C)
//----------------------------------------------------------------------------
#define TACH2_Backlight_Duty  (BLDR*100)/256 // Duty cycle = BLDR /256 * 100% 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Tachometer Switch Control Register 2 */
#define TSWCTLR2 ECReg(EC_Register_Base_Address + 0x184F)
//----------------------------------------------------------------------------
#define TSWCTLR2_T2BTIE  BIT(6) /*(R/W) TACH2 Backlight Timeout Interrupt Enable */
#define TSWCTLR2_T2DVS   BIT(1) /*(R/WC) TACH2 Data-valid Status */
#define TSWCTLR2_T2CHSEL BIT(0) /*(R/W) TACH2A/TACH2B Channel Selection 0b:TACH2A 1b:TACH2B*/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

// PWM0 LED Dimming enable register
#define PWM0LHE  ECReg(EC_Register_Base_Address + 0x1850) 

// PWM0 LED Dimming control register1
#define PWM0LCR1 ECReg(EC_Register_Base_Address + 0x1851) 

// PWM0 LED Dimming control register2
#define PWM0LCR2 ECReg(EC_Register_Base_Address + 0x1852) 

/* PWM1 LED Dimming enable register */
#define PWM1LHE ECReg(EC_Register_Base_Address + 0x1853)

/* PWM1 LED Dimming control register1 */
#define PWM1LCR1 ECReg(EC_Register_Base_Address + 0x1854)

/* PWM1 LED Dimming control register2 */
#define PWM1LCR2 ECReg(EC_Register_Base_Address + 0x1855)

/* PWM7 LED Dimming enable register */
#define PWM7LHE ECReg(EC_Register_Base_Address + 0x1870)

/* PWM7 LED Dimming control register1 */
#define PWM7LCR1 ECReg(EC_Register_Base_Address + 0x1871)

/* PWM7 LED Dimming control register2 */
#define PWM7LCR2 ECReg(EC_Register_Base_Address + 0x1872)
//----------------------------------------------------------------------------
//Ex : 
// n: 0,1,7
#define PWM_LED_Dimming_Enable(n)   SET_MASK(PWM##n##LHE,BIT(0))  /*(R/W) PWM Dimming Enable (PWNxHE)*/
#define PWM_LED_Dimming_Disable(n)  CLEAR_MASK(PWM##n##LHE,BIT(0))
//----------------------------------------------------------------------------

enum _PWM_LED_Dimming_Contorl_enum {  
   CnstPWM_LED_Dimming_Inc_1h = 0x00, // [1:0] 00b
   CnstPWM_LED_Dimming_Inc_2h = 0x01, // [1:0] 01b
   CnstPWM_LED_Dimming_Inc_4h = 0x02, // [1:0] 10b
   CnstPWM_LED_Dimming_Inc_8h = 0x03, // [1:0] 11b
   CnstPWM_LED_Dimming_Dec_1h = 0x00, // [3:2] 00b
   CnstPWM_LED_Dimming_Dec_2h = 0x04, // [3:2] 01b
   CnstPWM_LED_Dimming_Dec_4h = 0x08, // [3:2] 10b
   CnstPWM_LED_Dimming_Dec_8h = 0x0C, // [3:2] 11b
   CnstPWM_LED_Dimming_Max_DutyCycle_40h = 0x00, // [5:4] 00b (25%)
   CnstPWM_LED_Dimming_Max_DutyCycle_80h = 0x10, // [5:4] 01b (50%)
   CnstPWM_LED_Dimming_Max_DutyCycle_C0h = 0x20, // [5:4] 10b (75%)
   CnstPWM_LED_Dimming_Max_DutyCycle_FFh = 0x30, // [5:4] 11b (100%)
   };

//Ex : PWM_LED_Dimming_Control(1,CnstPWM_LED_Dimming_Inc_1h+CnstPWM_LED_Dimming_Dec_2h+CnstPWM_LED_Dimming_Max_DutyCycle_80h)
// n: 0,1,7   
#define PWM_LED_Dimming_Control(n,_Setting_)  PWM##n##LCR1 = _Setting_
//----------------------------------------------------------------------------

enum _PWM_LED_Dimming_MaxDelay_enum {  // [7:4] PxHMXDD PWM Dimming Maximum Duty Cycle Delay Period
   CnstPWM_LED_Dimming_Max_Delay_15ms = 0x00,        // 0 : 1/64 sec
   CnstPWM_LED_Dimming_Max_Delay_125ms = 0x10,       // 1 : 1/8 sec
   CnstPWM_LED_Dimming_Max_Delay_250ms = 0x20,       // 2 : 1/4 sec
   CnstPWM_LED_Dimming_Max_Delay_500ms = 0x30,       // 3 : 1/2 sec
   CnstPWM_LED_Dimming_Max_Delay_1sec = 0x40,        // 4 : 1 sec
   CnstPWM_LED_Dimming_Max_Delay_2sec = 0x50,        // 5 : 2 sec
   CnstPWM_LED_Dimming_Max_Delay_4sec = 0x60,        // 6 : 4 sec
   CnstPWM_LED_Dimming_Max_Delay_none = 0x70,        // 7  
   CnstPWM_LED_Dimming_Max_Delay_3sec = 0x80,        // 8 : 3 sec
   CnstPWM_LED_Dimming_Max_Delay_5sec = 0x90,        // 9 : 5 sec
   CnstPWM_LED_Dimming_Max_Delay_6sec = 0xA0,        // A : 6 sec
   CnstPWM_LED_Dimming_Max_Delay_7sec = 0xB0,        // B : 7 sec
   CnstPWM_LED_Dimming_Max_Delay_8sec = 0xC0,        // C : 8 sec
   CnstPWM_LED_Dimming_Max_Delay_9sec = 0xD0,        // D : 9 sec
   CnstPWM_LED_Dimming_Max_Delay_10sec = 0xE0,       // E : 10 sec
   };
 enum _PWM_LED_Dimming_ZeroDelay_enum {   // [3:0] PxHMXDD PWM Dimming Zero Duty Cycle Delay Period
   CnstPWM_LED_Dimming_Zero_Delay_15ms = 0x00, // 0 : 1/64 sec
   CnstPWM_LED_Dimming_Zero_Delay_125ms,       // 1 : 1/8 sec
   CnstPWM_LED_Dimming_Zero_Delay_250ms,       // 2 : 1/4 sec
   CnstPWM_LED_Dimming_Zero_Delay_500ms,       // 3 : 1/2 sec
   CnstPWM_LED_Dimming_Zero_Delay_1sec,        // 4 : 1 sec
   CnstPWM_LED_Dimming_Zero_Delay_2sec,        // 5 : 2 sec
   CnstPWM_LED_Dimming_Zero_Delay_4sec,        // 6 : 4 sec
   CnstPWM_LED_Dimming_Zero_Delay_none,        // 7  
   CnstPWM_LED_Dimming_Zero_Delay_3sec,        // 8 : 3 sec
   CnstPWM_LED_Dimming_Zero_Delay_5sec,        // 9 : 5 sec
   CnstPWM_LED_Dimming_Zero_Delay_6sec,        // A : 6 sec
   CnstPWM_LED_Dimming_Zero_Delay_7sec,        // B : 7 sec
   CnstPWM_LED_Dimming_Zero_Delay_8sec,        // C : 8 sec
   CnstPWM_LED_Dimming_Zero_Delay_9sec,        // D : 9 sec
   CnstPWM_LED_Dimming_Zero_Delay_10sec,       // E : 10 sec
   };  
//Ex : PWM_LED_Dimming_Max_Zero_Delay(1,CnstPWM_LED_Dimming_Max_Delay_2sec+CnstPWM_LED_Dimming_Zero_Delay_1sec)
// n: 0,1,7   
 #define PWM_LED_Dimming_Max_Zero_Delay(n,_Setting_)  PWM##n##LCR2 = _Setting_  
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* PWM Load Counter Control Register */
#define PWMLCCR ECReg(EC_Register_Base_Address + 0x185A)
//----------------------------------------------------------------------------
#define PWMLCCR_PWM7LC  BIT(7) /*(R/W) PWM7 Load Control */
#define PWMLCCR_PWM6LC  BIT(6) /*(R/W) PWM6 Load Control*/
#define PWMLCCR_PWM5LC  BIT(5) /*(R/W) PWM5 Load Control */
#define PWMLCCR_PWM4LC  BIT(4) /*(R/W) PWM4 Load Control */
#define PWMLCCR_PWM3LC  BIT(3) /*(R/W) PWM3 Load Control */
#define PWMLCCR_PWM2LC  BIT(2) /*(R/W) PWM2 Load Control */
#define PWMLCCR_PWM1LC  BIT(1) /*(R/W) PWM1 Load Control */
#define PWMLCCR_PWM0LC  BIT(0) /*(R/W) PWM0 Load Control */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */



#endif // } EC_Chip_IT513xx