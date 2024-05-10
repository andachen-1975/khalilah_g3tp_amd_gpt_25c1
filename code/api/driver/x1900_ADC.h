/*
 * ****************************************************************************
 * (19xxh) Analog to Digital converter (ADC)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{

/* ADC Status */
#define ADCSTS ECReg(EC_Register_Base_Address + 0x1900)
//----------------------------------------------------------------------------
/* ADC Status Register (ADCSTS)[offset:00h] */
#define ADCCTS1 BIT(7) // ADC conversion Time Select1 
#define SDIVSRC BIT(5) // Clock Source Select 0:FreqEC 1:FreqPLL 
#define AINITB BIT(3) // Analog Accuracy Initialization Bit 
#define ADCPS BIT(2) // ADC Power Statement 
#define DOVE BIT(1) // Data Overflow Event 
#define EOCE BIT(0) // End-of-Cycle Event 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* ADC Configuration */
#define ADCCFG ECReg(EC_Register_Base_Address + 0x1901)
//----------------------------------------------------------------------------
/* ADC Configuration Register (ADCCFG)[offset:01h] */
#define ADCCTS0 BIT(5) // ADC Conversion Time Select 0 
#define INTECEN BIT(2) // Interrupt from End-of-Cycle Event Enable 
#define ADCEN BIT(0) // ADC Module Enable
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* ADC Clock Control */
#define ADCCTL ECReg(EC_Register_Base_Address + 0x1902)

/* ADC General Control Register */
#define ADCGCR ECReg(EC_Register_Base_Address + 0x1903)
//----------------------------------------------------------------------------
/* ADC General Control Register (ADCGCR)[offset:03h] */
#define ADCDBKEN BIT(7) // ADC Data Buffer Keep Enable
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Calibration Data Control Register */
#define KDCTL ECReg(EC_Register_Base_Address + 0x1905)
//----------------------------------------------------------------------------
/* Calibration Data Control Register (KDCTL)[offset:05h] */
#define AHCE BIT(7) // Automatic Hardware Calibration Enable 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Voltage Channel 0 Channel Control */
#define VCH0CTL ECReg(EC_Register_Base_Address + 0x1904)
/* Voltage Channel 0 Data Buffer LSB */
#define VCH0DATL ECReg(EC_Register_Base_Address + 0x1918)
/* Voltage Channel 0 Data Buffer MSB */
#define VCH0DATM ECReg(EC_Register_Base_Address + 0x1919)

/* Voltage Channel 1 Control */
#define VCH1CTL ECReg(EC_Register_Base_Address + 0x1906)
/* Voltage Channel 1 Data Buffer LSB */
#define VCH1DATL ECReg(EC_Register_Base_Address + 0x1907)
/* Voltage Channel 1 Data Buffer MSB */
#define VCH1DATM ECReg(EC_Register_Base_Address + 0x1908)

/* Voltage Channel 2 Control */
#define VCH2CTL ECReg(EC_Register_Base_Address + 0x1909)
/* Voltage Channel 2 Data Buffer LSB */
#define VCH2DATL ECReg(EC_Register_Base_Address + 0x190A)
/* Voltage Channel 2 Data Buffer MSB */
#define VCH2DATM ECReg(EC_Register_Base_Address + 0x190B)

/* Voltage Channel 3 Control */
#define VCH3CTL ECReg(EC_Register_Base_Address + 0x190C)
/* Voltage Channel 3 Data Buffer LSB */
#define VCH3DATL ECReg(EC_Register_Base_Address + 0x190D)
/* Voltage Channel 3 Data Buffer MSB */
#define VCH3DATM ECReg(EC_Register_Base_Address + 0x190E)

/* Voltage Channel 4 Control Register */
#define VCH4CTL ECReg(EC_Register_Base_Address + 0x1938)
/* Volt Channel 4 Data Buffer MSB */
#define VCH4DATM ECReg(EC_Register_Base_Address + 0x1939)
/* Volt Channel 4 Data Buffer LSB */
#define VCH4DATL ECReg(EC_Register_Base_Address + 0x193A)

/* Voltage Channel 5 Control Register */
#define VCH5CTL ECReg(EC_Register_Base_Address + 0x193B)
/* Volt Channel 5 Data Buffer MSB */
#define VCH5DATM ECReg(EC_Register_Base_Address + 0x193C)
/* Volt Channel 5 Data Buffer LSB */
#define VCH5DATL ECReg(EC_Register_Base_Address + 0x193D)

/* Voltage Channel 6 Control Register */
#define VCH6CTL ECReg(EC_Register_Base_Address + 0x193E)
/* Volt Channel 6 Data Buffer MSB */
#define VCH6DATM ECReg(EC_Register_Base_Address + 0x193F)
/* Volt Channel 6 Data Buffer LSB */
#define VCH6DATL ECReg(EC_Register_Base_Address + 0x1940)

/* Voltage Channel 7 Control Register */
#define VCH7CTL ECReg(EC_Register_Base_Address + 0x1941)
/* Volt Channel 7 Data Buffer MSB */
#define VCH7DATM ECReg(EC_Register_Base_Address + 0x1942)
/* Volt Channel 7 Data Buffer LSB */
#define VCH7DATL ECReg(EC_Register_Base_Address + 0x1943)

//----------------------------------------------------------------------------
/* Voltage Channel Control Register (VCHxCTL) */
#define DATVAL BIT(7) // Data Valid 
#define INTDVEN BIT(5) // Interrupt from Data Valid Enable 
//VCHxCTL[4:0] SELIN // Selected Input
enum _ADC_SelectInput_enum
{
	ADC_Ch0 = 0x00,  //0
	ADC_Ch1,         //1
	ADC_Ch2,         //2
	ADC_Ch3,         //3
	ADC_Ch4,         //4
	ADC_Ch5,         //5
	ADC_Ch6,         //6
	ADC_Ch7,         //7
	ADC_Ch8,         //8
	ADC_Ch9,         //9
	ADC_Ch10,        //10
	ADC_Ch11,        //11
	ADC_Ch12,        //12
	ADC_Ch_Didable = 0x1F, //Default
};
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Voltage Compare Scan Period */
#define VCMPSCP ECReg(EC_Register_Base_Address + 0x1937)
//----------------------------------------------------------------------------
/* ADC Voltage Comparator Scan Period Register (VCMPSCP)[offset:37h] */
//VCMPSCP[7:4] CMPSNP // Comparator 0/1/2 Scan Period
enum _ADC_CMPSNP_enum
{
	ADC_ScanPeriod_100us = 0x01,  //1
	ADC_ScanPeriod_200us,         //2
	ADC_ScanPeriod_400us,         //3
	ADC_ScanPeriod_600us,         //4
	ADC_ScanPeriod_800us,         //5
	ADC_ScanPeriod_1000us,        //6 (default)
	ADC_ScanPeriod_1500us,        //7
	ADC_ScanPeriod_2000us,        //8
	ADC_ScanPeriod_2500us,        //9
	ADC_ScanPeriod_3000us,        //10
	ADC_ScanPeriod_4000us,        //11
	ADC_ScanPeriod_5000us,        //12
};
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* ADC Data Vaild Status */
#define ADCDVSTS ECReg(EC_Register_Base_Address + 0x1944)
//----------------------------------------------------------------------------
/* ADC Data Valid Register (ADCDVSTS)[offset:44h] */
#define DAT7VAL BIT(7) //(R/WC) Data Valid of Channel 7 
#define DAT6VAL BIT(6) //(R/WC) Data Valid of Channel 6 
#define DAT5VAL BIT(5) //(R/WC) Data Valid of Channel 5 
#define DAT4VAL BIT(4) //(R/WC) Data Valid of Channel 4 
#define DAT3VAL BIT(3) //(R/WC) Data Valid of Channel 3 
#define DAT2VAL BIT(2) //(R/WC) Data Valid of Channel 2 
#define DAT1VAL BIT(1) //(R/WC) Data Valid of Channel 1 
#define DAT0VAL BIT(0) //(R/WC) Data Valid of Channel 0 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Voltage Compare Status */
#define VCMPSTS ECReg(EC_Register_Base_Address + 0x1945)
//----------------------------------------------------------------------------
/* ADC Voltage Comparator Status Register (VCMPSTS)[offset:45h] */
#define CMP2RTS BIT(6) //(R/WC) Comparator 2 Reach Threshold Status */
#define CMP1RTS BIT(5) //(R/WC) Comparator 1 Reach Threshold Status */
#define CMP0RTS BIT(4) //(R/WC) Comparator 0 Reach Threshold Status */
#define CMP2RTIS BIT(2) //(R/WC) Comparator 2 Reach Threshold Interrupt Status */
#define CMP1RTIS BIT(1) //(R/WC) Comparator 1 Reach Threshold Interrupt Status */
#define CMP0RTIS BIT(0) //(R/WC) Comparator 0 Reach Threshold Interrupt Status */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Voltage Compare Channel 0 Control Register */
#define VCMP0CTL ECReg(EC_Register_Base_Address + 0x1946)
/* Voltage Compare 0 Threshold Data Buffer MSB */
#define CMP0THRDATM ECReg(EC_Register_Base_Address + 0x1947)
/* Voltage Compare 0 Threshold Data Buffer LSB */
#define CMP0THRDATL ECReg(EC_Register_Base_Address + 0x1948)

/* Voltage Compare Channel 1 Control Register */
#define VCMP1CTL ECReg(EC_Register_Base_Address + 0x1949)
/* Voltage Compare Channel 1 Control Register */
#define CMP1EN          BIT(7)
#define CMP1INTEN       BIT(6)
#define CMP1TMOD        BIT(5)
#define CMP1ELSM        BIT(4)
#define CMP1GPOL        BIT(3)
#define CMP1CSEL2       BIT(2)
#define CMP1CSEL1       BIT(1)
#define CMP1CSEL0       BIT(0)




/* Voltage Compare 1 Threshold Data Buffer MSB */
#define CMP1THRDATM ECReg(EC_Register_Base_Address + 0x194A)
/* Voltage Compare 1 Threshold Data Buffer LSB */
#define CMP1THRDATL ECReg(EC_Register_Base_Address + 0x194B)

/* Voltage Compare Channel 2 Control Register */
#define VCMP2CTL ECReg(EC_Register_Base_Address + 0x194C)
#define CMP2EN          BIT(7)
#define CMP2INTEN       BIT(6)
#define CMP2TMOD        BIT(5)
#define CMP2ELSM        BIT(4)
#define CMP2GPOL        BIT(3)
#define CMP2CSEL2       BIT(2)
#define CMP2CSEL1       BIT(1)
#define CMP2CSEL0       BIT(0)

/* Voltage Compare 2 Threshold Data Buffer MSB */
#define CMP2THRDATM ECReg(EC_Register_Base_Address + 0x194D)
/* Voltage Compare 2 Threshold Data Buffer LSB */
#define CMP2THRDATL ECReg(EC_Register_Base_Address + 0x194E)

//----------------------------------------------------------------------------
/* ADC Voltage Comparator Contorl Register (VCMPxCTL)*/
#define CMPxEN BIT(7)    //(R/W) Comparator (0-2) enable */
#define CMPxINTEN BIT(6) //(R/W) Comparator (0-2) interrupt enable */
#define CMPxTMOD BIT(5)  //(R/W) Comparator (0-2) Trigger MOde */
#define CMPxELSM BIT(4)  //(R/W) Comparator (0-2) Edge/Level Sense Mode*/
#define CMPxGPOL BIT(3)  //(R/W) Comparator (0-2) GPIO Polarity*/
//VCMPxCTL[4:0] CMPxCSEL // Comparator x Channel Select
enum _ADC_CMPxCSEL_enum
{
	ADC_Cmp_Ch0 = 0x00,  //0
	ADC_Cmp_Ch1,         //1
	ADC_Cmp_Ch2,         //2
	ADC_Cmp_Ch3,         //3
	ADC_Cmp_Ch4,         //4
	ADC_Cmp_Ch5,         //5
	ADC_Cmp_Ch6,         //6
	ADC_Cmp_Ch7,         //7
};
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Voltage Compare Output Type Register */
#define VCMPOTR ECReg(EC_Register_Base_Address + 0x194F)
//----------------------------------------------------------------------------
/* ADC Voltage Comparator Output Type Register (VCMPOTR)[offset:4Fh] */
#define CMP0HYSEN BIT(4) //(R/W) Comparator 0 Hysteresis Enable */
#define CMP2OT BIT(2) //(R/W) Comparator 2 Output Type 0:Push-pull 1:Open-drain */
#define CMP1OT BIT(1) //(R/W) Comparator 1 Output Type 0:Push-pull 1:Open-drain */
#define CMP0OT BIT(0) //(R/W) Comparator 0 Output Type 0:Push-pull 1:Open-drain */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Voltage Compare 0 Hysteresis Data Buffer MSB */
#define VCMP0HYDATM ECReg(EC_Register_Base_Address + 0x1950)

/* Voltage Compare 0 Hysteresis Data Buffer LSB */
#define VCMP0HYDATL ECReg(EC_Register_Base_Address + 0x1951)

/* Voltage Compare Lock Register */
#define VCMPLR ECReg(EC_Register_Base_Address + 0x1952)
//----------------------------------------------------------------------------
/* ADC Voltage Comparator Lock Register (VCMPLR)[offset:52h] */
#define CMP2LE BIT(2) //(R/W) Comparator 2 Lock Enable */
#define CMP1LE BIT(1) //(R/W) Comparator 1 Lock Enable */
#define CMP0LE BIT(0) //(R/W) Comparator 0 Lock Enable */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* ADC Input Voltage Mapping Full-Scale Code Selection - default : 0x00 convert
 * 0v ~ 3.0v to 0h ~ 3FFh */
#define ADCIVMFSCS1 ECReg(EC_Register_Base_Address + 0x1955)
//----------------------------------------------------------------------------
/* ADC Input Voltage Mapping Full-Scale Code Selection Register (ADCIVMFSCS1)[offset:55h] */
// 0: ADC input Voltage 0V ~ AVCC/1.1 ==> 0h~ 3FFh , While AVCC is 3.3V
// 1: ADC input Voltage 0V ~ AVCC     ==> 0h~ 3FFh
#define C7SFSC BIT(7) //(R/W) Channel 7 Select Full-Scale Code */
#define C6SFSC BIT(6) //(R/W) Channel 6 Select Full-Scale Code */
#define C5SFSC BIT(5) //(R/W) Channel 5 Select Full-Scale Code */
#define C4SFSC BIT(4) //(R/W) Channel 4 Select Full-Scale Code */
#define C3SFSC BIT(3) //(R/W) Channel 3 Select Full-Scale Code */
#define C2SFSC BIT(2) //(R/W) Channel 2 Select Full-Scale Code */
#define C1SFSC BIT(1) //(R/W) Channel 1 Select Full-Scale Code */
#define C0SFSC BIT(0) //(R/W) Channel 0 Select Full-Scale Code */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* ADC Input Voltage Mapping Full-Scale Code Selection 2 */
#define ADCIVMFSCS2 ECReg(EC_Register_Base_Address + 0x1956)
//----------------------------------------------------------------------------
/* ADC Input Voltage Mapping Full-Scale Code Selection Register (ADCIVMFSCS2)[offset:56h] */
// 0: ADC input Voltage 0V ~ AVCC/1.1 ==> 0h~ 3FFh , While AVCC is 3.3V
// 1: ADC input Voltage 0V ~ AVCC     ==> 0h~ 3FFh
#define C10SFSC BIT(2) //(R/W) Channel 10 Select Full-Scale Code */
#define C9SFSC  BIT(1) //(R/W) Channel 9 Select Full-Scale Code */
#define C8SFSC  BIT(0) //(R/W) Channel 8 Select Full-Scale Code */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */


#endif // } EC_Chip_IT513xx
