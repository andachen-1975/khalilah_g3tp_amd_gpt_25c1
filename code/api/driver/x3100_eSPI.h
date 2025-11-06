/*
 * ****************************************************************************
 * (31xxh) Enhanced Serial Peripheral Interface (eSPI)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{

	#define REG_3104        		ECReg(EC_Register_Base_Address + 0x3104)
	#define ALERT_MODE				BIT4		// 0 : IO1  1 : ALERT pin

	#define REG_3105        		ECReg(EC_Register_Base_Address + 0x3105)
	#define _eSPI_MAX_FREQ_20MHZ    0x00
	#define _eSPI_MAX_FREQ_25MHZ    0x01
	#define _eSPI_MAX_FREQ_33MHZ    0x02
	#define _eSPI_MAX_FREQ_50MHZ    0x03
	#define _eSPI_MAX_FREQ_66MHZ    0x04
	#define _eSPI_OP_FREQ_20MHZ     0x00
	#define _eSPI_OP_FREQ_25MHZ     0x10
	#define _eSPI_OP_FREQ_33MHZ     0x20
	#define _eSPI_OP_FREQ_50MHZ     0x30
	#define _eSPI_OP_FREQ_66MHZ     0x40


	#define EC310F 					ECReg(EC_Register_Base_Address + 0x310F)
	#define F_VW_CHN_READY 			BIT1
	#define F_VW_CHN_ENABLE 		BIT0

	#define EC3113 					ECReg(EC_Register_Base_Address + 0x3113)
	#define F_OOB_CHN_READY 		BIT1
	#define F_OOB_CHN_ENABLE 		BIT0

	#define EC3117 					ECReg(EC_Register_Base_Address + 0x3117)

	#define ESPCTRL0 				ECReg(EC_Register_Base_Address + 0x3190) // eSPI PC Control 0 (ESPCTRL0) 90h
	#define PUT_PC_STATUS           BIT7
	#define ESPCTRL1 				ECReg(EC_Register_Base_Address + 0x3191) // eSPI PC Control 1 (ESPCTRL1) 91h
	#define ESPCTRL2 				ECReg(EC_Register_Base_Address + 0x3192) // eSPI PC Control 2 (ESPCTRL2) 92h
	#define ESPCTRL3 				ECReg(EC_Register_Base_Address + 0x3193) // eSPI PC Control 3 (ESPCTRL3) 93h
	#define ESPCTRL4 				ECReg(EC_Register_Base_Address + 0x3194) // eSPI PC Control 4 (ESPCTRL4) 94h
	#define ESPCTRL5 				ECReg(EC_Register_Base_Address + 0x3195) // eSPI PC Control 5 (ESPCTRL5) 95h
	#define ESPCTRL6 				ECReg(EC_Register_Base_Address + 0x3196) // eSPI PC Control 6 (ESPCTRL6) 96h
	#define ESPCTRL7 				ECReg(EC_Register_Base_Address + 0x3197) // eSPI PC Control 7 (ESPCTRL7) 97h
	#define ESPCTRL8 				ECReg(EC_Register_Base_Address + 0x3198) // eSPI PC Control 8 (ESPCTRL8) 98h
	#define ESPCTRL9 				ECReg(EC_Register_Base_Address + 0x3199) // eSPI PC Control 9 (ESPCTRL9) 99h
	#define ESGCTRL0                ECReg(EC_Register_Base_Address + 0x31A0) // eSPI General Control 0 (ESGCTRL0) A0h
	#define ESGCTRL1                ECReg(EC_Register_Base_Address + 0x31A1) // eSPI General Control 1 (ESGCTRL1) A1h
	#define F_eSPI_Interrupt_Enable BIT7

	#define ESGCTRL2                ECReg(EC_Register_Base_Address + 0x31A2) // eSPI General Control 2 (ESGCTRL2) A2h
	#define F_eSPI_Queue_Clock_Switch_Enable BIT7
	#define ESPIIPG		   			BIT6
	#define F_eSPI_To_WUC_Enable 	BIT4

	#define ESUCTRL0                ECReg(EC_Register_Base_Address + 0x31B0) // eSPI Upstream Control 0 (ESUCTRL0) B0h
	#define Upstream_EN 			0x80
	#define Upstream_GO 			0x40
	#define Upstream_INT_EN 		0x20
	#define Upstream_Channe_Disable 0x04
	#define Upstream_Done 			0x02
	#define Upstream_Busy 			0x01

	#define ESUCTRL1                ECReg(EC_Register_Base_Address + 0x31B1) // eSPI Upstream Control 1 (ESUCTRL1) B1h
	// Upstream cycle Type
	#define OOB_Message 			0x07
	#define Flash_Read 				0x08
	#define Flash_Write 			0x09
	#define Flash_Erase 			0x0A

	#define ESUCTRL2                ECReg(EC_Register_Base_Address + 0x31B2) // eSPI Upstream Control 2 (ESUCTRL2) B2h
	#define ESUCTRL3                ECReg(EC_Register_Base_Address + 0x31B3) // eSPI Upstream Control 3 (ESUCTRL3) B3h
	#define ESUCTRL4                ECReg(EC_Register_Base_Address + 0x31B4) // eSPI Upstream Control 4 (ESUCTRL4) B4h
	#define ESUCTRL5                ECReg(EC_Register_Base_Address + 0x31B5) // eSPI Upstream Control 5 (ESUCTRL5) B5h
	#define ESUCTRL6                ECReg(EC_Register_Base_Address + 0x31B6) // eSPI Upstream Control 6 (ESUCTRL6) B6h
	// PUT_FLASH_C cycle Type
	#define Successful_Completion_Without_Data 0x0
	#define Successful_Completion_With_Data_the_only_Completion 0x4
	#define Unsuccessful_Completion_Without_Data_the_last_Completion 0x5
	#define Unsuccessful_Completion_Without_Data_the_only_Completion 0x6
	#define Invalid_Cycle_Type 		0x0F

	#define ESUCTRL7                ECReg(EC_Register_Base_Address + 0x31B7) // eSPI Upstream Control 7 (ESUCTRL7) B7h
	#define ESUCTRL8                ECReg(EC_Register_Base_Address + 0x31B8) // eSPI Upstream Control 8 (ESUCTRL8) B8h
	/* ESUCTRL8 BIT6:0 PUT_FLASH_C Length */

	#define ESOCTRL0                ECReg(EC_Register_Base_Address + 0x31C0) // eSPI OOB Control 0 (ESOCTRL0) C0h
	#define PUT_OOB_Status          BIT7
	#define PUT_OOB_STATUS          BIT7
	#define eRPMCSTS                BIT4

	#define ESOCTRL1                ECReg(EC_Register_Base_Address + 0x31C1) // eSPI OOB Control 1 (ESOCTRL1) C1h
	#define ESOCTRL2                ECReg(EC_Register_Base_Address + 0x31C2) // eSPI OOB Control 2 (ESOCTRL2) C2h
	#define ESOCTRL3                ECReg(EC_Register_Base_Address + 0x31C3) // eSPI OOB Control 3 (ESOCTRL3) C3h
	#define ESOCTRL4                ECReg(EC_Register_Base_Address + 0x31C4) // eSPI OOB Control 4 (ESOCTRL4) C4h
	#define ESOCTRL5                ECReg(EC_Register_Base_Address + 0x31C5) // eSPI OOB Control 5 (ESOCTRL5) C5h
	#define ESOCTRL6                ECReg(EC_Register_Base_Address + 0x31C6) // eSPI OOB Control 6 (ESOCTRL6) C6h
	#define ESOCTRL7                ECReg(EC_Register_Base_Address + 0x31C7) // eSPI OOB Control 7 (ESOCTRL7) C7h

	#define ESPI_STATUS1            ECReg(EC_Register_Base_Address + 0x31E0)
	#define FLASH_C_FREE		BIT0

	#define ESPI_STATUS0            ECReg(EC_Register_Base_Address + 0x31E1)
	#define PC_FREE                 BIT0
	#define NP_FREE                 BIT1
	#define VW_FREE                 BIT2
	#define OOB_FREE                BIT3
	#define PC_AVAIL                BIT4
	#define NP_AVAIL                BIT5
	#define VW_AVAIL                BIT6
	#define OOB_AVAIL               BIT7
#endif // } EC_Chip_IT513xx
///////////////////////////////////////////////////////////////////////////////
