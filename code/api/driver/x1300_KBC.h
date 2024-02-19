/*
 * ****************************************************************************
 * (13xxh) Keyboard Controller (KBC)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{

/* KBC Host Interface Control Register */
#define KBHICR ECReg(EC_Register_Base_Address + 0x1300)
//----------------------------------------------------------------------------
#define KBHICR_CIBF  BIT(7) /*(W) Clear Input Buffer Full */
#define KBHICR_COBF BIT(6)  /*(W) Clear Output Buffer Full */
#define KBHICR_IBFOBFCME BIT(5) /*(R/W) IBF/OBF Clear Mode Enable */
#define KBHICR_PM1HIE BIT(4) /*(R/W) PM Channel 1 Host Interface Interrupt Enable */
#define KBHICR_IBFCIE BIT(3) /*(R/W) Input Buffer Full CPU Interrupt Enable */
#define KBHICR_OBECIE BIT(2) /*(R/W) Output Buffer Empty CPU Interrupt Enable */
#define KBHICR_OBFMIE BIT(1) /*(R/W) Output Buffer Full Mouse Interrupt Enable */
#define KBHICR_OBFKIE BIT(0) /*(R/W) Output Buffer Full Keyboard Interrupt Enable */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* KBC Interrupt Control Register */
#define KBIRQR ECReg(EC_Register_Base_Address + 0x1302)
//----------------------------------------------------------------------------
#define KBIRQR_IRQNP BIT(6) /*(R/W) Interrupt Negative Polarity */
#define KBIRQR_IRQ11B BIT(2) /*(R/W) IRQ11 Control Bit */
#define KBIRQR_IRQ12B BIT(1) /*(R/W) IRQ12 Control Bit */
#define KBIRQR_IRQ1B BIT(0) /*(R/W) IRQ1 Control Bit */

#define CnstKBIRQR_IRQM_Mask 0x38  /*(R/W) [5:3] Interrupt Mode */
enum _KBC_KBIRQR_IRQM_enum {  
     CnstKBIRQR_IRQM_LeveL_Trig = 0x00,        // 000b  Level-Triggered mode
     CnstKBIRQR_IRQM_Edge_Trig_1cycle = 0x08,  // 001b  Edge-Triggered mode with 1-cycle pulse width
     CnstKBIRQR_IRQM_Edge_Trig_2cycle = 0x10,  // 010b  Edge-Triggered mode with 2-cycle pulse width
     CnstKBIRQR_IRQM_Edge_Trig_3cycle = 0x18,  // 011b  Edge-Triggered mode with 4-cycle pulse width
     CnstKBIRQR_IRQM_Edge_Trig_8cycle = 0x20,  // 100b  Edge-Triggered mode with 8-cycle pulse width
     CnstKBIRQR_IRQM_Edge_Trig_16cycle = 0x28, // 101b  Edge-Triggered mode with 16-cycle pulse width
	}; 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* KBC Host Interface Keyboard/Mouse Status Register */
#define KBHISR ECReg(EC_Register_Base_Address + 0x1304)
//----------------------------------------------------------------------------
#define KBHISR_PARE BIT(7) /*(R/W) Programming Data */
#define KBHISR_GTIM BIT(6) /*(R/W) Programming Data */
#define KBHISR_AOBF BIT(5) /*(R/W) Programming Data */
#define KBHISR_KEYL BIT(4) /*(R/W) Programming Data */
#define KBHISR_A2   BIT(3) /*(R) A2 0b: Data  1b:Command */
#define KBHISR_SYSF BIT(2) /*(R/W) Programming Data (System flag) */
#define KBHISR_IBF  BIT(1) /*(R) Input Buffer Full */
#define KBHISR_OBF  BIT(0) /*(R) Output Buffer Full */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* KBC Host Interface Keyboard Data Output Register */
#define KBHIKDOR ECReg(EC_Register_Base_Address + 0x1306)

/* KBC Host Interface Mouse Data Output Register */
#define KBHIMDOR ECReg(EC_Register_Base_Address + 0x1308)

/* KBC Host Interface Keyboard/Mouse Data Input Register */
#define KBHIDIR ECReg(EC_Register_Base_Address + 0x130A)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* KBC Host Interface Control Register */
/* PM Channel 1 Input Buffer Full 8032 Interrupt Enable */
#define PM1ICIE BIT(6)
/* PM Channel 1 Output Buffer Empty 8032 Interrupt Enable */
#define PM1OCIE BIT(5)
/* PM Channel 1 Host Interface Interrupt Enable */
#define PM1HIE BIT(4)
/* Input Buffer Full 8032 Interrupt Enable */
#define IBFCIE BIT(3)
/* Output Buffer Empty 8032 Interrupt Enable */
#define OBECIE BIT(2)
/* Output Buffer Full Mouse Interrupt Enable */
#define OBFMIE BIT(1)
/* Output Buffer Full Keyboard Interrupt Enable */
#define OBFKIE BIT(0)

/* KBC Interrupt Control Register */
#define IRQNP BIT(6) /* Interrupt Negative Polarity */
#define IRQ11B BIT(2) /* IRQ11 Control Bit */
#define IRQ12B BIT(1) /* IRQ12 Control Bit */
#define IRQ1B BIT(0) /* IRQ1 Control Bit */

/* KBC Host Interface Keyboard/Mouse Status Register */
#define PARE BIT(7) /* Programming Data */
#define GTIM BIT(6) /* Programming Data */
#define AOBF BIT(5) /* Programming Data */
#define KEYL BIT(4) /* Programming Data */
#define C_D BIT(3) /* Command or data port */
#define SYSF BIT(2) /* Programming Data (System flag) */
#define IBF BIT(1) /* Input Buffer Full */
#define OBF BIT(0) /* Output Buffer Full */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

#endif // } EC_Chip_IT513xx