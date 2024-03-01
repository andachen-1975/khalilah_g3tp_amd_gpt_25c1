/*
 * ****************************************************************************
 * (14xxh) System Wake-Up Control (SWUC)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{

	/* SWUC Control Status 1 Register */
	#define SWCTL1 ECReg(EC_Register_Base_Address + 0x1400)
	//----------------------------------------------------------------------------
	#define SWCTL1_KRSTGA20R BIT(7) /*(R/W) KB Reset/GA20 Routing */
	//#define   BIT(6) /*(R/W)   */
	#define SWCTL1_HSECE BIT(5) /*(R/W) Host Software Event Clear Mode */
	#define SWCTL1_HCAL  BIT(4) /*(R/W) Host Configuraion Address Lock */
	#define SWCTL1_HCAV  BIT(3) /*(R/WC) Host Configuration Address Valid */
	#define SWCTL1_LPCRST BIT(2) /*(R) LPC Reset Active */
	#define SWCTL1_VCCPO BIT(1) /*(R) VCC Power on */
	#define SWCTL1_HRST  BIT(0) /*(R/W) Host Reset Active */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* SWUC Control Status 2 Register */
	#define SWCTL2 ECReg(EC_Register_Base_Address + 0x1402)
	//----------------------------------------------------------------------------
	#define SWCTL2_SCRDPSO  BIT(7) /*(R/WC) Supio I/O configuration SIOPWR Power Supply Off */
	#define SWCTL2_SCRDPBM  BIT(6) /*(R/WC) Supio I/O configuration SIOPWR Power Button Mode */
	#define SWCTL2_ACPIRS5  BIT(5) /*(R/WC) ACPI request S5 */
	#define SWCTL2_ACPIRS4  BIT(4) /*(R/WC) ACPI request S4 */
	#define SWCTL2_ACPIRS3  BIT(3) /*(R/WC) ACPI request S3 */
	#define SWCTL2_ACPIRS2  BIT(2) /*(R/WC) ACPI request S2*/
	#define SWCTL2_ACPIRS1  BIT(1) /*(R/WC) ACPI request S1 */
	#define SWCTL2_ACPIRS0  BIT(0) /*(R/WC) ACPI request S0 */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* SWUC Control Status 3 Register */
	#define SWCTL3 ECReg(EC_Register_Base_Address + 0x1404)
	//----------------------------------------------------------------------------
	#define SWCTL3_RTCTAL  BIT(2) /*(R/WC) RTCT Alarm Active */
	#define SWCTL3_LPCPF  BIT(1) /*(R/W) LPC Power Fail Turn Off KBRST# and GA20 */
	#define SWCTL3_HRSTA  BIT(0) /*(R/W) Host Reset Active During VSTBY Power-up */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* SWUC Host Configuration Base Address Low Byte Register */
	#define SWCBALR ECReg(EC_Register_Base_Address + 0x1408)

	/* SWUC Host Configuration Base Address High Byte Register */
	#define SWCBAHR ECReg(EC_Register_Base_Address + 0x140A)

	/* SWUC Interrupt Enable Register */
	#define SWCIER ECReg(EC_Register_Base_Address + 0x140C)
	//----------------------------------------------------------------------------
	#define SWCIER_EISCRDPSO  BIT(7) /*(R/W) Enable Interrupt from Supio I/O configuration SIOPWR Power Supply Off */
	#define SWCIER_EISCRDPBM  BIT(6) /*(R/W) Enable Interrupt from Supio I/O configuration SIOPWR Power Button Mode */
	#define SWCIER_EIACPIRS5  BIT(5) /*(R/W) Enable Interrupt from ACPI request S5 */
	#define SWCIER_EIACPIRS4  BIT(4) /*(R/W) Enable Interrupt from ACPI request S4 */
	#define SWCIER_EIACPIRS3  BIT(3) /*(R/W) Enable Interrupt from ACPI request S3 */
	#define SWCIER_EIACPIRS2  BIT(2) /*(R/W) Enable Interrupt from ACPI request S2*/
	#define SWCIER_EIACPIRS1  BIT(1) /*(R/W) Enable Interrupt from ACPI request S1 */
	#define SWCIER_EIRTCTA    BIT(0) /*(R/W) Enable Interrupt from RTCT Alarm Active */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* SWUC Host Event Status Register */
	#define SWCHSTR ECReg(EC_Register_Base_Address + 0x140E)
	//----------------------------------------------------------------------------
	#define SWCHSTR_MIRQS  BIT(7) /*(R/WC) Module IRQ Event Status */
	#define SWCHSTR_SIRQS  BIT(6) /*(R/WC) Software IRQ Event Staus */
	#define SWCHSTR_RI2S  BIT(1) /*(R/WC) RI2# Event Status */
	#define SWCHSTR_RI1S  BIT(0) /*(R/WC) RI1# Event Status */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* SWUC Host Event Interrupt Enable Register */
	#define SWCHIER ECReg(EC_Register_Base_Address + 0x1410)
	//----------------------------------------------------------------------------
	#define SWCHIER_MIRQEE  BIT(7) /*(R/WC) Module IRQ Event Enable */
	#define SWCHIER_SIRQEE  BIT(6) /*(R/WC) Software IRQ Event Enable */
	#define SWCHIER_RI2EE  BIT(1) /*(R/WC) RI2# Event Enable */
	#define SWCHIER_RI1EE  BIT(0) /*(R/WC) RI1# Event Enable */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

#endif // } EC_Chip_IT513xx