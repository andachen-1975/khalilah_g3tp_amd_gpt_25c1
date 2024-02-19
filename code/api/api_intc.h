/*
 * ****************************************************************************
 * api_intc.h
 * Version, 1.00
 * Note, To link [api_xxx.o] if related api function be used.
 * ****************************************************************************
 */

#ifndef API_INTC_H
#define API_INTC_H

/*
 * ****************************************************************************
 * INTC Interrupt Assignments
 * ****************************************************************************
 */

/*
 * ****************************************************************************
 *      [Group 0]           [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT0 0 // --
#define Interrupt_INT1 1 // WKO[20]
#define Interrupt_INT2 2 // KBC Output Buffer Empty Interrupt
#define Interrupt_INT3 3 // PMC Output Buffer Empty Interrupt
#define Interrupt_INT4 4 // SMBUS D Interrupt
#define Interrupt_INT5 5 // WKINTAD (WKINTA or WKINTD)
#define Interrupt_INT6 6 // WKO[23]
#define Interrupt_INT7 7 // PWM Interrupt

/*
 * ****************************************************************************
 *      [Group 1]           [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT8 8 // ADC Interrupt
#define Interrupt_INT9 9 // SMBUS A Interrupt
#define Interrupt_INT10 10 // SMBUS B Interrupt
#define Interrupt_INT11 11 // KB Matrix Scan Interrupt
#define Interrupt_INT12 12 // WKO[26]
#define Interrupt_INT13 13 // WKINTC
#define Interrupt_INT14 14 // WKO[25]
#define Interrupt_INT15 15 // CIR Interrupt

/*
 * ****************************************************************************
 *      [Group 2]           [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT16 16 // SMBUS C Interrupt
#define Interrupt_INT17 17 // WKO[24]
#define Interrupt_INT18 18 // --
#define Interrupt_INT19 19 // --
#define Interrupt_INT20 20 // PS/2 Interrupt 0
#define Interrupt_INT21 21 // WKO[22]
#define Interrupt_INT22 22 // SMFI Semaphore Interrupt
#define Interrupt_INT23 23 // --

/*
 * ****************************************************************************
 *      [Group 3]           [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT24 24 // KBC Input Buffer Full Interrupt
#define Interrupt_INT25 25 // PMC Input Buffer Full Interrupt
#define Interrupt_INT26 26 // PMC2 Output Buffer Empty Intr.
#define Interrupt_INT27 27 // PMC2 Input Buffer Full Intr.
#define Interrupt_INT28 28 // GINT from function 1 of GPD5
#define Interrupt_INT29 29 // --
#define Interrupt_INT30 30 // External Timer Interrupt
#define Interrupt_INT31 31 // WKO[21]

/*
 * ****************************************************************************
 *      [Group 4]           [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT32 32 // GPINT0
#define Interrupt_INT33 33 // GPINT1
#define Interrupt_INT34 34 // GPINT2
#define Interrupt_INT35 35 // GPINT3
#define Interrupt_INT36 36 // CIR GPINT
#define Interrupt_INT37 37 // SSPI Interrupt
#define Interrupt_INT38 38 // UART1 Interrupt
#define Interrupt_INT39 39 // UART2 Interrupt

/*
 * ****************************************************************************
 *      [Group 5]           [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT40 40 // WKO[50]
#define Interrupt_INT41 41 // WKO[51]
#define Interrupt_INT42 42 // WKO[52]
#define Interrupt_INT43 43 // WKO[53]
#define Interrupt_INT44 44 // WKO[54]
#define Interrupt_INT45 45 // WKO[55]
#define Interrupt_INT46 46 // WKO[56]
#define Interrupt_INT47 47 // WKO[57]

/*
 * ****************************************************************************
 *      [Group 6]           [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT48 48 // WKO[60]
#define Interrupt_INT49 49 // WKO[61]
#define Interrupt_INT50 50 // WKO[62]
#define Interrupt_INT51 51 // WKO[63]
#define Interrupt_INT52 52 // WKO[64]
#define Interrupt_INT53 53 // WKO[65]
#define Interrupt_INT54 54 // WKO[66]
#define Interrupt_INT55 55 // WKO[67]

/*
 * ****************************************************************************
 *      [Group 7]           [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT56 56 // RTCT Alarm 1
#define Interrupt_INT57 57 // RTCT Alarm 2
#define Interrupt_INT58 58 // External Timer 2 Interrupt
#define Interrupt_INT59 59 // Deferred SPI Instruction
#define Interrupt_INT60 60 // --
#define Interrupt_INT61 61 // --
#define Interrupt_INT62 62 // --
#define Interrupt_INT63 63 // --

/*
 * ****************************************************************************
 *      [Group 8]           [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT64 64 // PMC2EX Output Buffer Empty Intr.
#define Interrupt_INT65 65 // PMC2EX Input Buffer Full Intr.
#define Interrupt_INT66 66 // PMC3 Output Buffer Empty Intr.
#define Interrupt_INT67 67 // PMC3 Input Buffer Full Interrupt
#define Interrupt_INT68 68 // PMC4 Output Buffer Empty Intr.
#define Interrupt_INT69 69 // PMC4 Input Buffer Full Intr.
#define Interrupt_INT70 70 // --
#define Interrupt_INT71 71 // I2BRAM Interrupt

/*
 * ****************************************************************************
 *      [Group 9]           [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT72 72 // WKO[70]
#define Interrupt_INT73 73 // WKO[71]
#define Interrupt_INT74 74 // WKO[72]
#define Interrupt_INT75 75 // WKO[73]
#define Interrupt_INT76 76 // WKO[74]
#define Interrupt_INT77 77 // WKO[75]
#define Interrupt_INT78 78 // WKO[76]
#define Interrupt_INT79 79 // WKO[77]

/*
 * ****************************************************************************
 *      [Group 10]          [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT80 80 // --
#define Interrupt_INT81 81 // SMbus Clock Held intr
#define Interrupt_INT82 82 // CEC Interrupt
#define Interrupt_INT83 83 // H2RAM LPC Trigger
#define Interrupt_INT84 84 // KB Scan Data Valid Interrupt
#define Interrupt_INT85 85 // WKO[88]
#define Interrupt_INT86 86 // WKO[89]
#define Interrupt_INT87 87 // WKO[90]

/*
 * ****************************************************************************
 *      [Group 11]          [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT88 88 // WKO[80]
#define Interrupt_INT89 89 // WKO[81]
#define Interrupt_INT90 90 // WKO[82]
#define Interrupt_INT91 91 // WKO[83]
#define Interrupt_INT92 92 // WKO[84]
#define Interrupt_INT93 93 // WKO[85]
#define Interrupt_INT94 94 // WKO[86]
#define Interrupt_INT95 95 // WKO[87]

/*
 * ****************************************************************************
 *      [Group 12]          [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT96 96 // WKO[91]
#define Interrupt_INT97 97 // WKO[92]
#define Interrupt_INT98 98 // WKO[93]
#define Interrupt_INT99 99 // WKO[94]
#define Interrupt_INT100 100 // WKO[95]
#define Interrupt_INT101 101 // WKO[96]
#define Interrupt_INT102 102 // WKO[97]
#define Interrupt_INT103 103 // WKO[98]

/*
 * ****************************************************************************
 *      [Group 13]          [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT104 104 // WKO[99]
#define Interrupt_INT105 105 // WKO[100]
#define Interrupt_INT106 106 // WKO[101]
#define Interrupt_INT107 107 // WKO[102]
#define Interrupt_INT108 108 // WKO[103]
#define Interrupt_INT109 109 // WKO[104]
#define Interrupt_INT110 110 // WKO[105]
#define Interrupt_INT111 111 // WKO[106]

/*
 * ****************************************************************************
 *      [Group 14]          [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT112 112 // WKO[107]
#define Interrupt_INT113 113 // WKO[108]
#define Interrupt_INT114 114 // WKO[109]
#define Interrupt_INT115 115 // WKO[110]
#define Interrupt_INT116 116 // WKO[111]
#define Interrupt_INT117 117 // WKO[112]
#define Interrupt_INT118 118 // WKO[113]
#define Interrupt_INT119 119 // WKO[114]

/*
 * ****************************************************************************
 *      [Group 15]          [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT120 120 // WKO[115]
#define Interrupt_INT121 121 // WKO[116]
#define Interrupt_INT122 122 // WKO[117]
#define Interrupt_INT123 123 // WKO[118]
#define Interrupt_INT124 124 // WKO[119]
#define Interrupt_INT125 125 // WKO[120]
#define Interrupt_INT126 126 // WKO[121]
#define Interrupt_INT127 127 // WKO[122]

/*
 * ****************************************************************************
 *      [Group 16]          [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT128 128 // WKO[128]
#define Interrupt_INT129 129 // WKO[129]
#define Interrupt_INT130 130 // WKO[130]
#define Interrupt_INT131 131 // WKO[131]
#define Interrupt_INT132 132 // WKO[132]
#define Interrupt_INT133 133 // WKO[133]
#define Interrupt_INT134 134 // WKO[134]
#define Interrupt_INT135 135 // WKO[135]

/*
 * ****************************************************************************
 *      [Group 17]          [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT136 136 // WKO[136]
#define Interrupt_INT137 137 // WKO[137]
#define Interrupt_INT138 138 // WKO[138]
#define Interrupt_INT139 139 // WKO[139]
#define Interrupt_INT140 140 // WKO[140]
#define Interrupt_INT141 141 // WKO[141]
#define Interrupt_INT142 142 // WKO[142]
#define Interrupt_INT143 143 // --

/*
 * ****************************************************************************
 *      [Group 18]          [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT144 144 // WKO[123]
#define Interrupt_INT145 145 // WKO[124]
#define Interrupt_INT146 146 // WKO[125]
#define Interrupt_INT147 147 // WKO[126]
#define Interrupt_INT148 148 // WKO[127]
#define Interrupt_INT149 149 // PMC5 Output Buffer Empty Intr.
#define Interrupt_INT150 150 // PMC5 Input Buffer Full Intr.
#define Interrupt_INT151 151 // Voltage Compare Interrupt

/*
 * ****************************************************************************
 *      [Group 19]          [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT152 152 // PECI Interrupt
#define Interrupt_INT153 153 // eSPI Interrupt
#define Interrupt_INT154 154 // eSPI VW Interrupt
#define Interrupt_INT155 155 // Port 80h/81h Interrupt
#define Interrupt_INT156 156 // --
#define Interrupt_INT157 157 // External Timer 3 Interrupt
#define Interrupt_INT158 158 // Software Interrupt
#define Interrupt_INT159 159 // PLL Frequency Change Event Interrupt

/*
 * ****************************************************************************
 *      [Group 20]          [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT160 160 // SMBUS E Interrupt 
#define Interrupt_INT161 161 // SMBUS F Interrupt  
#define Interrupt_INT162 162 // Crypto  
#define Interrupt_INT163 163 // WKO[40] 
#define Interrupt_INT164 164 // -- 
#define Interrupt_INT165 165 // --
#define Interrupt_INT166 166 // WKO[45] 
#define Interrupt_INT167 167 // -- 
	
/*
 * ****************************************************************************
 *      [Group 21]          [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT168 168 // WKO[46] 
#define Interrupt_INT169 169 // -- 
#define Interrupt_INT170 170 // WKO[144]
#define Interrupt_INT171 171 // WKO[145] 
#define Interrupt_INT172 172 // WKO[146]  
#define Interrupt_INT173 173 // WKO[147] 
#define Interrupt_INT174 174 // Debug UART  
#define Interrupt_INT175 175 // External Timer 4 Interrupt 
   
/*
 * ****************************************************************************
 *      [Group 22]          [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT176 176 // WKO[148]
#define Interrupt_INT177 177 // WKO[149]
#define Interrupt_INT178 178 // WKO[150]
#define Interrupt_INT179 179 // WKO[151]
#define Interrupt_INT180 180 // I3C Master 1 
#define Interrupt_INT181 181 // I3C Master 2 
#define Interrupt_INT182 182 // I3C Slave 1 
#define Interrupt_INT183 183 // I3C Slave 2
   
/*
 * ****************************************************************************
 *      [Group 23]          [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT184 184 // USB
#define Interrupt_INT185 185 // USB WDT
#define Interrupt_INT186 186 // WKO[152]
#define Interrupt_INT187 187 // WKO[153]
#define Interrupt_INT188 188 // WKO[154]
#define Interrupt_INT189 189 // WKO[155]
#define Interrupt_INT190 190 // WKO[156]
#define Interrupt_INT191 191 // WKO[157]
    
/*
 * ****************************************************************************
 *      [Group 24]          [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT192 192 // WKO[158]
#define Interrupt_INT193 193 // WKO[159]
#define Interrupt_INT194 194 // WKO[160]
#define Interrupt_INT195 195 // WKO[161]
#define Interrupt_INT196 196 // --
#define Interrupt_INT197 197 // --
#define Interrupt_INT198 198 // --
#define Interrupt_INT199 199 // --

/*
 * ****************************************************************************
 *      [Group 25]          [Interrupt] [Description]
 * ****************************************************************************
 */
#define Interrupt_INT200 200 // --
#define Interrupt_INT201 201 // --
#define Interrupt_INT202 202 // PMU Calibration
#define Interrupt_INT203 203 // SMB_SlaveC
#define Interrupt_INT204 204 // SMB_SlaveB
#define Interrupt_INT205 205 // SMB_SlaveA
#define Interrupt_INT206 206 // --
#define Interrupt_INT207 207 // --


/*
 * BIT7:0 level trigger, BIT7:1 edge trigger
 * BIT0:0 level-high-triggered or rising-edge-triggered,
 * BIT0:1 level-low-triggered or falling-edge-triggered
 */
#define INT_Level_Trigger 0x00
#define INT_Edge_Trigger BIT7
#define INT_Polarity0 0x00
#define INT_Polarity1 BIT0

#define INT_Trigger_Mode_Set_LevelHigh (INT_Level_Trigger + INT_Polarity0)
#define INT_Trigger_Mode_Set_LevelLow (INT_Level_Trigger + INT_Polarity1)
#define INT_Trigger_Mode_Set_RisingEdge (INT_Edge_Trigger + INT_Polarity0)
#define INT_Trigger_Mode_Set_FallingEdge (INT_Edge_Trigger + INT_Polarity1)

/*
 * ****************************************************************************
 * function prototype
 * ****************************************************************************
 */
extern void INTC_Enable_INTx(BYTE interrup_index, BYTE interrupt_trigger_mode);
extern void INTC_Disable_INTx(BYTE interrup_index);
extern void INTC_Clear_ISRx(BYTE interrup_index);
extern void INTC_Disable_IERx(BYTE interrup_index);

/*
 * ****************************************************************************
 * INTC registers struct
 * ****************************************************************************
 */
typedef struct INTC_Reg {
	/*
	 * Each bit determines whether its corresponding interrupt channel (INT7-0)
	 * is masked or enabled.
	 */
	uchar_8 *INTC_IERx;

	/* Interrupt input status of INTx. */
	uchar_8 *INTC_ISRx;

	/*
	 * It determines whether its corresponding interrupt channel is
	 * level-triggered or edge-triggered.
	 * 0: level-triggered, 1: edge-triggered.
	 */
	uchar_8 *INTC_IELMRx;

	/*
	 * Each bit determines the active high/low of the corresponding interrupt
	 * channel (INT7-0).
	 * 0: level-high-triggered or rising-edge-triggered
	 * 1: level-low-triggered or falling-edge-triggered
	 */
	uchar_8 *INTC_IPOLRx;
} sINTC_Reg;

#endif
