//-----------------------------------------------------------------------------
// (32xxh) eSPI slave Interface ()
//-----------------------------------------------------------------------------

#if EC_Chip_IT513xx //{

	#define VWIDX0 ECReg(EC_Register_Base_Address + 0x3200) // eSPI VW Index 0

	#define VWIDX2 ECReg(EC_Register_Base_Address + 0x3202) // eSPI VW Index 2
	/* System Event Virtual Wires for Index=2
	Virtual Wire Group: System Event
	Reset: eSPI Reset#
	Direction: Master to Slave
	*/
	#define F_IDX2_BIT7_RESERVED BIT7
	#define F_IDX2_SLP_S5_VALID BIT6
	#define F_IDX2_SLP_S4_VALID BIT5
	#define F_IDX2_SLP_S3_VALID BIT4
	#define F_IDX2_BIT3_RESERVED BIT3
	#define F_IDX2_SLP_S5 BIT2
	#define F_IDX2_SLP_S4 BIT1
	#define F_IDX2_SLP_S3 BIT0

	#define VWIDX3 ECReg(EC_Register_Base_Address + 0x3203) // eSPI VW Index 3
	/* System Event Virtual Wires for Index=3
	Virtual Wire Group: System Event
	Reset: eSPI Reset#
	Direction: Master to Slave
	*/
	#define F_IDX3_BIT7_RESERVED BIT7
	#define F_IDX3_OOB_RST_WARN_VALID BIT6
	#define F_IDX3_PLTRST_VALID BIT5
	#define F_IDX3_SUS_STAT_VALID BIT4
	#define F_IDX3_BIT3_RESERVED BIT3
	#define F_IDX3_OOB_RST_WARN BIT2
	#define F_IDX3_PLTRST BIT1
	#define F_IDX3_SUS_STAT BIT0

	#define VWIDX4 ECReg(EC_Register_Base_Address + 0x3204) // eSPI VW Index 4
	/* System Event Virtual Wires for Index=4
	Virtual Wire Group: System Event
	Reset: eSPI Reset#
	Direction: Slave to Master
	*/
	#define F_IDX4_PME_VALID BIT7
	#define F_IDX4_WAKE_VALID BIT6
	#define F_IDX4_BIT5_RESERVED BIT5
	#define F_IDX4_OOB_RST_ACK_VALID BIT4
	#define F_IDX4_PME BIT3
	#define F_IDX4_WAKE BIT2
	#define F_IDX4_BIT1_RESERVED BIT1
	#define F_IDX4_OOB_RST_ACK BIT0

	#define VWIDX5 ECReg(EC_Register_Base_Address + 0x3205) // eSPI VW Index 5
	/* System Event Virtual Wires for Index=5
	Virtual Wire Group: System Event
	Reset: eSPI Reset#
	Direction: Slave to Master
	*/
	#define F_IDX5_SLAVE_BOOT_LOAD_STATUS_VALID BIT7
	#define F_IDX5_ERROR_NONFATAL_VALID BIT6
	#define F_IDX5_ERROR_FATAL_VALID BIT5
	#define F_IDX5_SLAVE_BOOT_LOAD_DONE_VALID BIT4
	#define F_IDX5_SLAVE_BOOT_LOAD_STATUS BIT3
	#define F_IDX5_ERROR_NONFATAL BIT2
	#define F_IDX5_ERROR_FATAL BIT1
	#define F_IDX5_SLAVE_BOOT_LOAD_DONE BIT0

	#define VWIDX6 ECReg(EC_Register_Base_Address + 0x3206) // eSPI VW Index 6
	/* System Event Virtual Wires for Index=6
	Virtual Wire Group: System Event
	Reset: PLTRST#
	Direction: Slave to Master
	*/
	#define F_IDX6_HOST_RST_ACK_VALID BIT7
	#define F_IDX6_RCIN_VALID BIT6
	#define F_IDX6_SMI_VALID BIT5
	#define F_IDX6_SCI_VALID BIT4
	#define F_IDX6_HOST_RST_ACK BIT3
	#define F_IDX6_RCIN BIT2
	#define F_IDX6_SMI BIT1
	#define F_IDX6_SCI BIT0

	#define VWIDX7 ECReg(EC_Register_Base_Address + 0x3207) // eSPI VW Index 7
	/* System Event Virtual Wires for Index=7
	Virtual Wire Group: System Event
	Reset: PLTRST#
	Direction: Master to Slave
	*/
	#define F_IDX7_BIT7_RESERVED BIT7
	#define F_IDX7_NMIOUT_VALID BIT6
	#define F_IDX7_SMIOUT_VALID BIT5
	#define F_IDX7_HOST_RST_WARN_VALID BIT4
	#define F_IDX7_BIT3_RESERVED BIT3
	#define F_IDX7_NMIOUT BIT2
	#define F_IDX7_SMIOUT BIT1
	#define F_IDX7_HOST_RST_WARN BIT0

	#define VWIDX40 ECReg(EC_Register_Base_Address + 0x3240) // eSPI VW Index 40
	#define F_IDX40_SUSACK BIT0
	#define F_IDX40_VALID BIT4

	#define VWIDX41 ECReg(EC_Register_Base_Address + 0x3241) // eSPI VW Index 41
	#define F_IDX41_SUS_WARN BIT0
	#define F_IDX41_PRIMPWRDNACK BIT1
	#define F_IDX41_VALID BIT4
	#define F_IDX41_PRIMPWRDNACK_VALID	BIT5

	#define VWIDX42 ECReg(EC_Register_Base_Address + 0x3242) // eSPI VW Index 42
	#define VWIDX43 ECReg(EC_Register_Base_Address + 0x3243) // eSPI VW Index 43
	#define VWIDX44 ECReg(EC_Register_Base_Address + 0x3244) // eSPI VW Index 44
	#define VWIDX45 ECReg(EC_Register_Base_Address + 0x3245) // eSPI VW Index 45
	#define VWIDX46 ECReg(EC_Register_Base_Address + 0x3246) // eSPI VW Index 46
	#define VWIDX47 ECReg(EC_Register_Base_Address + 0x3247) // eSPI VW Index 47

	#define VW_SMTSVWI ECReg(EC_Register_Base_Address + 0x3280) /* eSPI VW software master to slave vw index */
	#define VW_SMTSVWD ECReg(EC_Register_Base_Address + 0x3281) /* eSPI VW software master to slave vw data */
	#define F_VWIDX33_SLP_MSC		 	BIT0     /* AMD PHX/HPT bit */
	#define F_VWIDX33_Z8		        BIT1     /* AMD PHX/HPT Z8 bit */
	#define F_VWIDX33_Z9		        BIT2     /* AMD PHX/HPT Z9 bit */
	#define F_VWIDX33_Z10		        BIT3     /* AMD PHX/HPT Z10 bit */
	#define F_VWIDX33_SLP_MSC_VAILID	BIT4     /* AMD PHX/HPT bit valid */
	#define F_VWIDX33_Z8_VAILID		   	BIT5     /* AMD PHX/HPT Z8 bit valid */
	#define F_VWIDX33_Z9_VAILID		   	BIT6     /* AMD PHX/HPT Z9 bit valid */
	#define F_VWIDX33_Z10_VAILID		BIT7     /* AMD PHX/HPT Z10 bit valid */


	#define VWCTRL0 ECReg(EC_Register_Base_Address + 0x3290) // eSPI VW Contrl 0
	#define F_VW_INT_ENABLE BIT7

	#define VWCTRL1 ECReg(EC_Register_Base_Address + 0x3291) // eSPI VW Contrl 1
	#define F_VWIDX47_UPDATED BIT7
	#define F_VWIDX44_UPDATED BIT6
	#define F_VWIDX43_UPDATED BIT5
	#define F_VWIDX42_UPDATED BIT4
	#define F_VWIDX41_UPDATED BIT3
	#define F_VWIDX7_UPDATED BIT2
	#define F_VWIDX3_UPDATED BIT1
	#define F_VWIDX2_UPDATED BIT0

	#define VWCTRL2 ECReg(EC_Register_Base_Address + 0x3292) // eSPI VW Contrl 2
	#define F_DSW_PWROK_SOURCE BIT7
	#define F_SW_DSW_PWROK BIT6
	#define F_PLATFORM_RESET_CONTROL BIT5

	#define VWCTRL3 ECReg(EC_Register_Base_Address + 0x3293) // eSPI VW Contrl 3
	#define F_VW_INDEX_46_RESEND BIT5
	#define F_VW_INDEX_45_RESEND BIT4
	#define F_VW_INDEX_40_RESEND BIT3
	#define F_VW_INDEX_6_RESEND BIT2
	#define F_VW_INDEX_5_RESEND BIT1
	#define F_VW_INDEX_4_RESEND BIT0


	#define VWCTRL5 ECReg(EC_Register_Base_Address + 0x3295) // eSPI VW Contrl 5


	#define REG_32A6 ECReg(EC_Register_Base_Address + 0x32A6) // eSPI REG_32A6


#endif // } EC_Chip_IT513xx
///////////////////////////////////////////////////////////////////////////////