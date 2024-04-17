/*
 * ****************************************************************************
 * (11xxh) Interrupt controller (INTC)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{

	/* Interrupt Status Register 0 */
	#define ISR0 ECReg(EC_Register_Base_Address + 0x1100)

	/* Interrupt Status Register 1 */
	#define ISR1 ECReg(EC_Register_Base_Address + 0x1101)

	/* Interrupt Status Register 2 */
	#define ISR2 ECReg(EC_Register_Base_Address + 0x1102)

	/* Interrupt Status Register 3 */
	#define ISR3 ECReg(EC_Register_Base_Address + 0x1103)

	/* Interrupt Status Register 4 */
	#define ISR4 ECReg(EC_Register_Base_Address + 0x1114)

	/* Interrupt Status Register 5 */
	#define ISR5 ECReg(EC_Register_Base_Address + 0x1118)

	/* Interrupt Status Register 6 */
	#define ISR6 ECReg(EC_Register_Base_Address + 0x111C)

	/* Interrupt Status Register 7 */
	#define ISR7 ECReg(EC_Register_Base_Address + 0x1120)

	/* Interrupt Status Register 8 */
	#define ISR8 ECReg(EC_Register_Base_Address + 0x1124)

	/* Interrupt Status Register 9 */
	#define ISR9 ECReg(EC_Register_Base_Address + 0x1128)

	/* Interrupt Status Register 10 */
	#define ISR10 ECReg(EC_Register_Base_Address + 0x112C)

	/* Interrupt Status Register 11 */
	#define ISR11 ECReg(EC_Register_Base_Address + 0x1130)

	/* Interrupt Status Register 12 */
	#define ISR12 ECReg(EC_Register_Base_Address + 0x1134)

	/* Interrupt Status Register 13 */
	#define ISR13 ECReg(EC_Register_Base_Address + 0x1138)

	/* Interrupt Status Register 14 */
	#define ISR14 ECReg(EC_Register_Base_Address + 0x113C)

	/* Interrupt Status Register 15 */
	#define ISR15 ECReg(EC_Register_Base_Address + 0x1140)

	/* Interrupt Status Register 16 */
	#define ISR16 ECReg(EC_Register_Base_Address + 0x1144)

	/* Interrupt Status Register 17 */
	#define ISR17 ECReg(EC_Register_Base_Address + 0x1148)

	/* Interrupt Status Register 18 */
	#define ISR18 ECReg(EC_Register_Base_Address + 0x114C)

	/* Interrupt Status Register 19 */
	#define ISR19 ECReg(EC_Register_Base_Address + 0x1150)

	/* Interrupt Status Register 20 */
	#define ISR20 ECReg(EC_Register_Base_Address + 0x1154)

	/* Interrupt Status Register 21 */
	#define ISR21 ECReg(EC_Register_Base_Address + 0x1158)

	/* Interrupt Status Register 22 */
	#define ISR22 ECReg(EC_Register_Base_Address + 0x115C)

	/* Interrupt Status Register 23 */
	#define ISR23 ECReg(EC_Register_Base_Address + 0x1160)

	/* Interrupt Status Register 24 */
	#define ISR24 ECReg(EC_Register_Base_Address + 0x1164)

	/* Interrupt Status Register 25 */
	#define ISR25 ECReg(EC_Register_Base_Address + 0x1168)


	/* Interrupt Enable Register 0 */
	#define IER0 ECReg(EC_Register_Base_Address + 0x1104)

	/* Interrupt Enable Register 1 */
	#define IER1 ECReg(EC_Register_Base_Address + 0x1105)

	/* Interrupt Enable Register 2 */
	#define IER2 ECReg(EC_Register_Base_Address + 0x1106)

	/* Interrupt Enable Register 3 */
	#define IER3 ECReg(EC_Register_Base_Address + 0x1107)

	/* Interrupt Enable Register 4 */
	#define IER4 ECReg(EC_Register_Base_Address + 0x1115)

	/* Interrupt Enable Register 5 */
	#define IER5 ECReg(EC_Register_Base_Address + 0x1119)

	/* Interrupt Enable Register 6 */
	#define IER6 ECReg(EC_Register_Base_Address + 0x111D)

	/* Interrupt Enable Register 7 */
	#define IER7 ECReg(EC_Register_Base_Address + 0x1121)

	/* Interrupt Enable Register 8 */
	#define IER8 ECReg(EC_Register_Base_Address + 0x1125)

	/* Interrupt Enable Register 9 */
	#define IER9 ECReg(EC_Register_Base_Address + 0x1129)

	/* Interrupt Enable Register 10 */
	#define IER10 ECReg(EC_Register_Base_Address + 0x112D)

	/* Interrupt Enable Register 11 */
	#define IER11 ECReg(EC_Register_Base_Address + 0x1131)

	/* Interrupt Enable Register 12 */
	#define IER12 ECReg(EC_Register_Base_Address + 0x1135)

	/* Interrupt Enable Register 13 */
	#define IER13 ECReg(EC_Register_Base_Address + 0x1139)

	/* Interrupt Enable Register 14 */
	#define IER14 ECReg(EC_Register_Base_Address + 0x113D)

	/* Interrupt Enable Register 15 */
	#define IER15 ECReg(EC_Register_Base_Address + 0x1141)

	/* Interrupt Enable Register 16 */
	#define IER16 ECReg(EC_Register_Base_Address + 0x1145)

	/* Interrupt Enable Register 17 */
	#define IER17 ECReg(EC_Register_Base_Address + 0x1149)

	/* Interrupt Enable Register 18 */
	#define IER18 ECReg(EC_Register_Base_Address + 0x114D)

	/* Interrupt Enable Register 19 */
	#define IER19 ECReg(EC_Register_Base_Address + 0x1151)

	/* Interrupt Enable Register 20 */
	#define IER20 ECReg(EC_Register_Base_Address + 0x1155)

	/* Interrupt Enable Register 21 */
	#define IER21 ECReg(EC_Register_Base_Address + 0x1159)

	/* Interrupt Enable Register 22 */
	#define IER22 ECReg(EC_Register_Base_Address + 0x115D)

	/* Interrupt Enable Register 23 */
	#define IER23 ECReg(EC_Register_Base_Address + 0x1161)

	/* Interrupt Enable Register 24 */
	#define IER24 ECReg(EC_Register_Base_Address + 0x1165)

	/* Interrupt Enable Register 25 */
	#define IER25 ECReg(EC_Register_Base_Address + 0x1169)


	/* Interrupt Edge/Level-Triggered Mode Register 0 */
	#define IELMR0 ECReg(EC_Register_Base_Address + 0x1108)

	/* Interrupt Edge/Level-Triggered Mode Register 1 */
	#define IELMR1 ECReg(EC_Register_Base_Address + 0x1109)

	/* Interrupt Edge/Level-Triggered Mode Register 2 */
	#define IELMR2 ECReg(EC_Register_Base_Address + 0x110A)

	/* Interrupt Edge/Level-Triggered Mode Register 3 */
	#define IELMR3 ECReg(EC_Register_Base_Address + 0x110B)

	/* Interrupt Edge/Level-Triggered Mode Register 4 */
	#define IELMR4 ECReg(EC_Register_Base_Address + 0x1116)

	/* Interrupt Edge/Level-Triggered Mode Register 5 */
	#define IELMR5 ECReg(EC_Register_Base_Address + 0x111A)

	/* Interrupt Edge/Level-Triggered Mode Register 6 */
	#define IELMR6 ECReg(EC_Register_Base_Address + 0x111E)

	/* Interrupt Edge/Level-Triggered Mode Register 7 */
	#define IELMR7 ECReg(EC_Register_Base_Address + 0x1122)

	/* Interrupt Edge/Level-Triggered Mode Register 8 */
	#define IELMR8 ECReg(EC_Register_Base_Address + 0x1126)

	/* Interrupt Edge/Level-Triggered Mode Register 9 */
	#define IELMR9 ECReg(EC_Register_Base_Address + 0x112A)

	/* Interrupt Edge/Level-Triggered Mode Register 10 */
	#define IELMR10 ECReg(EC_Register_Base_Address + 0x112E)

	/* Interrupt Edge/Level-Triggered Mode Register 11 */
	#define IELMR11 ECReg(EC_Register_Base_Address + 0x1132)

	/* Interrupt Edge/Level-Triggered Mode Register 12 */
	#define IELMR12 ECReg(EC_Register_Base_Address + 0x1136)

	/* Interrupt Edge/Level-Triggered Mode Register 13 */
	#define IELMR13 ECReg(EC_Register_Base_Address + 0x113A)

	/* Interrupt Edge/Level-Triggered Mode Register 14 */
	#define IELMR14 ECReg(EC_Register_Base_Address + 0x113E)

	/* Interrupt Edge/Level-Triggered Mode Register 15 */
	#define IELMR15 ECReg(EC_Register_Base_Address + 0x1142)

	/* Interrupt Edge/Level-Triggered Mode Register 16 */
	#define IELMR16 ECReg(EC_Register_Base_Address + 0x1146)

	/* Interrupt Edge/Level-Triggered Mode Register 17 */
	#define IELMR17 ECReg(EC_Register_Base_Address + 0x114A)

	/* Interrupt Edge/Level-Triggered Mode Register 18 */
	#define IELMR18 ECReg(EC_Register_Base_Address + 0x114E)

	/* Interrupt Edge/Level-Triggered Mode Register 19 */
	#define IELMR19 ECReg(EC_Register_Base_Address + 0x1152)

	/* Interrupt Edge/Level-Triggered Mode Register 20 */
	#define IELMR20 ECReg(EC_Register_Base_Address + 0x1156)

	/* Interrupt Edge/Level-Triggered Mode Register 21 */
	#define IELMR21 ECReg(EC_Register_Base_Address + 0x115A)

	/* Interrupt Edge/Level-Triggered Mode Register 22 */
	#define IELMR22 ECReg(EC_Register_Base_Address + 0x115E)

	/* Interrupt Edge/Level-Triggered Mode Register 23 */
	#define IELMR23 ECReg(EC_Register_Base_Address + 0x1162)

	/* Interrupt Edge/Level-Triggered Mode Register 24 */
	#define IELMR24 ECReg(EC_Register_Base_Address + 0x1166)

	/* Interrupt Edge/Level-Triggered Mode Register 25 */
	#define IELMR25 ECReg(EC_Register_Base_Address + 0x116A)


	/* Interrupt Polarity Register 0 */
	#define IPOLR0 ECReg(EC_Register_Base_Address + 0x110C)

	/* Interrupt Polarity Register 1 */
	#define IPOLR1 ECReg(EC_Register_Base_Address + 0x110D)

	/* Interrupt Polarity Register 2 */
	#define IPOLR2 ECReg(EC_Register_Base_Address + 0x110E)

	/* Interrupt Polarity Register 3 */
	#define IPOLR3 ECReg(EC_Register_Base_Address + 0x110F)

	/* Interrupt Polarity Register 4 */
	#define IPOLR4 ECReg(EC_Register_Base_Address + 0x1117)

	/* Interrupt Polarity Register 5 */
	#define IPOLR5 ECReg(EC_Register_Base_Address + 0x111B)

	/* Interrupt Polarity Register 6 */
	#define IPOLR6 ECReg(EC_Register_Base_Address + 0x111F)

	/* Interrupt Polarity Register 7 */
	#define IPOLR7 ECReg(EC_Register_Base_Address + 0x1123)

	/* Interrupt Polarity Register 8 */
	#define IPOLR8 ECReg(EC_Register_Base_Address + 0x1127)

	/* Interrupt Polarity Register 9 */
	#define IPOLR9 ECReg(EC_Register_Base_Address + 0x112B)

	/* Interrupt Polarity Register 10 */
	#define IPOLR10 ECReg(EC_Register_Base_Address + 0x112F)

	/* Interrupt Polarity Register 11 */
	#define IPOLR11 ECReg(EC_Register_Base_Address + 0x1133)

	/* Interrupt Polarity Register 12 */
	#define IPOLR12 ECReg(EC_Register_Base_Address + 0x1137)

	/* Interrupt Polarity Register 13 */
	#define IPOLR13 ECReg(EC_Register_Base_Address + 0x113B)

	/* Interrupt Polarity Register 14 */
	#define IPOLR14 ECReg(EC_Register_Base_Address + 0x113F)

	/* Interrupt Polarity Register 15 */
	#define IPOLR15 ECReg(EC_Register_Base_Address + 0x1143)

	/* Interrupt Polarity Register 16 */
	#define IPOLR16 ECReg(EC_Register_Base_Address + 0x1147)

	/* Interrupt Polarity Register 17 */
	#define IPOLR17 ECReg(EC_Register_Base_Address + 0x114B)

	/* Interrupt Polarity Register 18 */
	#define IPOLR18 ECReg(EC_Register_Base_Address + 0x114F)

	/* Interrupt Polarity Register 19 */
	#define IPOLR19 ECReg(EC_Register_Base_Address + 0x1153)

	/* Interrupt Polarity Register 20 */
	#define IPOLR20 ECReg(EC_Register_Base_Address + 0x1157)

	/* Interrupt Polarity Register 21 */
	#define IPOLR21 ECReg(EC_Register_Base_Address + 0x115B)

	/* Interrupt Polarity Register 22 */
	#define IPOLR22 ECReg(EC_Register_Base_Address + 0x115F)

	/* Interrupt Polarity Register 23 */
	#define IPOLR23 ECReg(EC_Register_Base_Address + 0x1163)

	/* Interrupt Polarity Register 24 */
	#define IPOLR24 ECReg(EC_Register_Base_Address + 0x1167)

	/* Interrupt Polarity Register 25 */
	#define IPOLR25 ECReg(EC_Register_Base_Address + 0x116B)


	/* Interrupt Vector Register */
	#define IVECT ECReg(EC_Register_Base_Address + 0x1110)


	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	// [Group]                      [Interrupt] [ Description ]
	//
	// IER0
	//      -               BIT(0)  // INT0     // -
	#define Int_WKO20       BIT(1)  // INT1     // WKO[20]
	#define Int_KBCOBFE     BIT(2)  // INT2     // KBC Output Buffer Empty Interrupt
	#define Int_PMCOBFE     BIT(3)  // INT3     // PMC Output Buffer Empty Interrupt
	#define Int_SMBUS3      BIT(4)  // INT4     // SMBUS D Interrupt
	#define Int_WKINTAD     BIT(5)  // INT5     // WKINTAD (WKINTA or WKINTD)
	#define Int_WKO23       BIT(6)  // INT6     // WKO[23]
	#define Int_PWM         BIT(7)  // INT7     // PWM Interrupt

	// IER1
	#define Int_ADC         BIT(0)  // INT8     // ADC Interrupt
	#define Int_SMBUS0      BIT(1)  // INT9     // SMBUS A Interrupt
	#define Int_SMBUS1      BIT(2)  // INT10    // SMBUS B Interrupt
	#define Int_KB          BIT(3)  // INT11    // KB Matrix Scan Interrupt
	#define Int_WKO26       BIT(4)  // INT12    // WKO[26]
	#define Int_WKINTC      BIT(5)  // INT13    // WKINTC
	#define Int_WKO25       BIT(6)  // INT14    // WKO[25]
	#define Int_CIR         BIT(7)  // INT15    // CIR Interrupt

	// IER2
	#define Int_SMBUS2      BIT(0)  // INT16    // SMBUS C Interrupt
	#define Int_WKO24       BIT(1)  // INT17    // WKO[24]
	//      -               BIT(2)  // INT18    // -
	//      -               BIT(3)  // INT19    // -
	#define Int_PS2_0       BIT(4)  // INT20    // PS/2 Interrupt 0
	#define Int_WKO22       BIT(5)  // INT21    // WKO[22]
	#define SMFIS           BIT(6)  // INT22    // SMFI Semaphore Interrupt
	//      -               BIT(7)  // INT23    // -

	// IER3
	#define Int_KBCIBF      BIT(0)  // INT24    // KBC Input Buffer Full Interrupt
	#define Int_PMCIBF      BIT(1)  // INT25    // PMC Input Buffer Full Interrupt
	#define Int_PMC2OBE     BIT(2)  // INT26    // PMC2 Output Buffer Empty Intr.
	#define Int_PMC2IBF     BIT(3)  // INT27    // PMC2 Input Buffer Full Intr.
	#define Int_GINT        BIT(4)  // INT28    // GINT from function 1 of GPD5
	//      -               BIT(5)  // INT29    // -
	#define Int_EXTimer     BIT(6)  // INT30    // External Timer Interrupt
	#define Int_WKO21       BIT(7)  // INT31    // WKO[21]

	// IER4
	#define Int_GPINT0      BIT(0)  // INT32    // GPINT0
	#define Int_GPINT1      BIT(1)  // INT33    // GPINT1
	#define Int_GPINT2      BIT(2)  // INT34    // GPINT2
	#define Int_GPINT3      BIT(3)  // INT35    // GPINT3
	#define Int_CIRGPINT    BIT(4)  // INT36    // CIR GPINT
	#define Int_SSPI        BIT(5)  // INT37    // SSPI Interrupt
	#define Int_UART1       BIT(6)  // INT38    // UART1 Interrupt
	#define Int_UART2       BIT(7)  // INT39    // UART2 Interrupt

	// IER5
	#define Int_WKO50       BIT(0)  // INT40    // WKO[50]
	#define Int_WKO51       BIT(1)  // INT41    // WKO[51]
	#define Int_WKO52       BIT(2)  // INT42    // WKO[52]
	#define Int_WKO53       BIT(3)  // INT43    // WKO[53]
	#define Int_WKO54       BIT(4)  // INT44    // WKO[54]
	#define Int_WKO55       BIT(5)  // INT45    // WKO[55]
	#define Int_WKO56       BIT(6)  // INT46    // WKO[56]
	#define Int_WKO57       BIT(7)  // INT47    // WKO[57]

	// IER6
	#define Int_WKO60       BIT(0)  // INT48    // WKO[60]
	#define Int_WKO61       BIT(1)  // INT49    // WKO[61]
	#define Int_WKO62       BIT(2)  // INT50    // WKO[62]
	#define Int_WKO63       BIT(3)  // INT51    // WKO[63]
	#define Int_WKO64       BIT(4)  // INT52    // WKO[64]
	#define Int_WKO65       BIT(5)  // INT53    // WKO[65]
	#define Int_WKO66       BIT(6)  // INT54    // WKO[66]
	#define Int_WKO67       BIT(7)  // INT55    // WKO[67]

	// IER7
	#define Int_RTCTAlarm1  BIT(0)  // INT56    // RTCT Alarm 1
	#define Int_RTCTAlarm2  BIT(1)  // INT57    // RTCT Alarm 2
	#define Int_ET2Intr     BIT(2)  // INT58    // External Timer 2 Interrupt
	#define Int_DeferredSPIInstruction  BIT(3)  // INT59    // Deferred SPI Instruction
	//      -               BIT(4)  // INT60    // -
	//      -               BIT(5)  // INT61    // -
	//      -               BIT(6)  // INT62    // -
	//      -               BIT(7)  // INT63    // -

	// IER8
	#define Int_PMC2EXOBE   BIT(0)  // INT64    // PMC2EX Output Buffer Empty Intr.
	#define Int_PMC2EXIBF   BIT(1)  // INT65    // PMC2EX Input Buffer Full Intr.
	#define Int_PMC3OBE     BIT(2)  // INT66    // PMC3 Output Buffer Empty Intr.
	#define Int_PMC3IBF     BIT(3)  // INT67    // PMC3 Input Buffer Full Interrupt
	#define Int_PMC4OBE     BIT(4)  // INT68    // PMC4 Output Buffer Empty Intr.
	#define Int_PMC4IBF     BIT(5)  // INT69    // PMC4 Input Buffer Full Intr.
	//      -               BIT(6)  // INT70    // -
	#define Int_I2BRAM      BIT(7)  // INT71    // I2BRAM Interrupt

	// IER9
	#define Int_WKO70       BIT(0)  // INT72    // WKO[70]
	#define Int_WKO71       BIT(1)  // INT73    // WKO[71]
	#define Int_WKO72       BIT(2)  // INT74    // WKO[72]
	#define Int_WKO73       BIT(3)  // INT75    // WKO[73]
	#define Int_WKO74       BIT(4)  // INT76    // WKO[74]
	#define Int_WKO75       BIT(5)  // INT77    // WKO[75]
	#define Int_WKO76       BIT(6)  // INT78    // WKO[76]
	#define Int_WKO77       BIT(7)  // INT79    // WKO[77]

	// IER10
	//      -               BIT(0)  // INT80    // -
	#define Int_SMbusCHIner BIT(1)  // INT81    // SMbus Clock Held intr.
	#define Int_CEC         BIT(2)  // INT82    // CEC Interrupt
	#define Int_H2RAMLPC    BIT(3)  // INT83    // H2RAM LPC Trigger
	#define Int_KBSDVIntr   BIT(4)  // INT84    // KB Scan Data Valid Interrupt
	#define Int_WKO88       BIT(5)  // INT85    // WKO[88]
	#define Int_WKO89       BIT(6)  // INT86    // WKO[89]
	#define Int_WKO90       BIT(7)  // INT87    // WKO[90]

	// IER11
	#define Int_WKO80       BIT(0)  // INT88    // WKO[80]
	#define Int_WKO81       BIT(1)  // INT89    // WKO[81]
	#define Int_WKO82       BIT(2)  // INT90    // WKO[82]
	#define Int_WKO83       BIT(3)  // INT91    // WKO[83]
	#define Int_WKO84       BIT(4)  // INT92    // WKO[84]
	#define Int_WKO85       BIT(5)  // INT93    // WKO[85]
	#define Int_WKO86       BIT(6)  // INT94    // WKO[86]
	#define Int_WKO87       BIT(7)  // INT95    // WKO[87]

	// IER12
	#define Int_WKO91       BIT(0)  // INT96    // WKO[91]
	#define Int_WKO92       BIT(1)  // INT97    // WKO[92]
	#define Int_WKO93       BIT(2)  // INT98    // WKO[93]
	#define Int_WKO94       BIT(3)  // INT99    // WKO[94]
	#define Int_WKO95       BIT(4)  // INT100   // WKO[95]
	#define Int_WKO96       BIT(5)  // INT101   // WKO[96]
	#define Int_WKO97       BIT(6)  // INT102   // WKO[97]
	#define Int_WKO98       BIT(7)  // INT103   // WKO[98]

	// IER13
	#define Int_WKO99       BIT(0)  // INT104   // WKO[99]
	#define Int_WKO100      BIT(1)  // INT105   // WKO[100]
	#define Int_WKO101      BIT(2)  // INT106   // WKO[101]
	#define Int_WKO102      BIT(3)  // INT107   // WKO[102]
	#define Int_WKO103      BIT(4)  // INT108   // WKO[103]
	#define Int_WKO104      BIT(5)  // INT109   // WKO[104]
	#define Int_WKO105      BIT(6)  // INT110   // WKO[105]
	#define Int_WKO106      BIT(7)  // INT111   // WKO[106]

	// IER14
	#define Int_WKO107      BIT(0)  // INT112   // WKO[107]
	#define Int_WKO108      BIT(1)  // INT113   // WKO[108]
	#define Int_WKO109      BIT(2)  // INT114   // WKO[109]
	#define Int_WKO110      BIT(3)  // INT115   // WKO[110]
	#define Int_WKO111      BIT(4)  // INT116   // WKO[111]
	#define Int_WKO112      BIT(5)  // INT117   // WKO[112]
	#define Int_WKO113      BIT(6)  // INT118   // WKO[113]
	#define Int_WKO114      BIT(7)  // INT119   // WKO[114]

	// IER15
	#define Int_WKO115      BIT(0)  // INT120   // WKO[115]
	#define Int_WKO116      BIT(1)  // INT121   // WKO[116]
	#define Int_WKO117      BIT(2)  // INT122   // WKO[117]
	#define Int_WKO118      BIT(3)  // INT123   // WKO[118]
	#define Int_WKO119      BIT(4)  // INT124   // WKO[119]
	#define Int_WKO120      BIT(5)  // INT125   // WKO[120]
	#define Int_WKO121      BIT(6)  // INT126   // WKO[121]
	#define Int_WKO122      BIT(7)  // INT127   // WKO[122]

	// IER16
	#define Int_WKO128      BIT(0)  // INT128   // WKO[128]
	#define Int_WKO129      BIT(1)  // INT129   // WKO[129]
	#define Int_WKO130      BIT(2)  // INT130   // WKO[130]
	#define Int_WKO131      BIT(3)  // INT131   // WKO[131]
	#define Int_WKO132      BIT(4)  // INT132   // WKO[132]
	#define Int_WKO133      BIT(5)  // INT133   // WKO[133]
	#define Int_WKO134      BIT(6)  // INT134   // WKO[134]
	#define Int_WKO135      BIT(7)  // INT135   // WKO[135]

	// IER17
	#define Int_WKO136      BIT(0)  // INT136   // WKO[136]
	#define Int_WKO137      BIT(1)  // INT137   // WKO[137]
	#define Int_WKO138      BIT(2)  // INT138   // WKO[138]
	#define Int_WKO139      BIT(3)  // INT139   // WKO[139]
	#define Int_WKO140      BIT(4)  // INT140   // WKO[140]
	#define Int_WKO141      BIT(5)  // INT141   // WKO[141]
	#define Int_WKO142      BIT(6)  // INT142   // WKO[142]
	//      -               BIT(7)  // INT143   // -

	// IER18
	#define Int_WKO123      BIT(0)  // INT144   // WKO[123]
	#define Int_WKO124      BIT(1)  // INT145   // WKO[124]
	#define Int_WKO125      BIT(2)  // INT146   // WKO[125]
	#define Int_WKO126      BIT(3)  // INT147   // WKO[126]
	#define Int_WKO127      BIT(4)  // INT148   // WKO[127]
	#define Int_PMC5OBE     BIT(5)  // INT149   // PMC5 Output Buffer Empty Intr.
	#define Int_PMC5IBE     BIT(6)  // INT150   // PMC5 Input Buffer Full Intr.
	#define Int_VCI         BIT(7)  // INT151   // Voltage Compare Interrupt

	// IER19
	#define Int_PECI        BIT(0)  // INT152   // PECI Interrupt
	#define Int_eSPI        BIT(1)  // INT153   // eSPI Interrupt
	#define Int_eSPIVW      BIT(2)  // INT154   // eSPI VW Interrupt
	#define Int_Port80      BIT(3)  // INT155   // Port 80h/81h Interrupt
	//      -               BIT(4)  // INT156   // -
	#define Int_ET3Intr     BIT(5)  // INT157   // External Timer 3 Interrupt
	#define Int_SWIntr      BIT(6)  // INT158   // Software Interrupt
	#define Int_PLLIntr     BIT(7)  // INT159   // PLL Change Interrupt

	// IER20
	#define Int_SMBUS4      BIT(0)  // INT160   // SMBUS E Interrupt
	#define Int_SMBUS5      BIT(1)  // INT161   // SMBUS F Interrupt
	#define	Int_Crypto      BIT(2)  // INT162   // Crypto
	#define Int_WKO40       BIT(3)  // INT163   // WKO[40]
	//      -               BIT(4)  // INT164   // -
	//      -               BIT(5)  // INT165   // -
	#define Int_WKO45       BIT(6)  // INT166   // WKO[45]
	//      -               BIT(7)  // INT167   // -

	// IER21
	#define Int_WKO46       BIT(0)  // INT168   // WKO[46]
	//      -               BIT(1)  // INT169   // -
	#define Int_WKO144      BIT(2)  // INT170   // WKO[144]
	#define Int_WKO145      BIT(3)  // INT171   // WKO[145]
	#define Int_WKO146      BIT(4)  // INT172   // WKO[146]
	#define Int_WKO147      BIT(5)  // INT173   // WKO[147]
	#define Int_DbgUART     BIT(6)  // INT174   // Debug UART Interrupt
	#define Int_ET4Intr     BIT(7)  // INT175   // External Timer 4 Interrupt

	// IER22
	#define Int_WKO148      BIT(0)  // INT176   // WKO[148]
	#define Int_WKO149      BIT(1)  // INT177   // WKO[149]
	#define Int_WKO150      BIT(2)  // INT178   // WKO[150]
	#define Int_WKO151      BIT(3)  // INT179   // WKO[151]
	#define Int_I3C_Master1 BIT(4)  // INT180   // I3C Master 1
	#define Int_I3C_Master2 BIT(5)  // INT181   // I3C Master 2
	#define Int_I3C_Slave1  BIT(6)  // INT182   // I3C Slave 1
	#define Int_I3C_Slave2  BIT(7)  // INT183   // I3C Slave 2

	// IER23
	#define Int_USB         BIT(0)  // INT184   // USB
	#define Int_USB_WDT     BIT(1)  // INT185   // USB WDT
	#define Int_WKO152      BIT(2)  // INT186   // WKO[152]
	#define Int_WKO153      BIT(3)  // INT187   // WKO[153]
	#define Int_WKO154      BIT(4)  // INT188   // WKO[154]
	#define Int_WKO155      BIT(5)  // INT189   // WKO[155]
	#define Int_WKO156      BIT(6)  // INT190   // WKO[156]
	#define Int_WKO157      BIT(7)  // INT191   // WKO[157]

	// IER24
	#define Int_WKO158      BIT(0)  // INT192   // WKO[158]
	#define Int_WKO159      BIT(1)  // INT193   // WKO[159]
	#define Int_WKO160      BIT(2)  // INT194   // WKO[160]
	#define Int_WKO161      BIT(3)  // INT195   // WKO[161]
	//      -               BIT(4)  // INT196   // -
	//      -               BIT(5)  // INT197   // -
	//      -               BIT(6)  // INT198   // -
	//      -               BIT(7)  // INT199   // -

	// IER25
	//      -               BIT(0)  // INT200   // -
	//      -               BIT(1)  // INT201   // -
	#define Int_PMU_Calibration BIT(2)  // INT202   // PMU Calibration
	#define Int_SMB_SlaveC  BIT(3)  // INT203   // SMB_SlaveC
	#define Int_SMB_SlaveB  BIT(4)  // INT204   // SMB_SlaveB
	#define Int_SMB_SlaveA  BIT(5)  // INT205   // SMB_SlaveA
	//      -               BIT(6)  // INT206   // -
	//      -               BIT(7)  // INT207   // -

	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

#endif // } EC_Chip_IT513xx