/*
 * ****************************************************************************
 * core_irq.h
 * ****************************************************************************
 */

#ifndef CORE_IRQ_H
#define CORE_IRQ_H

/*
 * ****************************************************************************
 * definition
 * ****************************************************************************
 */
#define HAL_DISABLE_INTERRUPTS (0)
#define HAL_ENABLE_INTERRUPTS (1)
/*
 * ****************************************************************************
 * section for LDS
 * ****************************************************************************
 */
#define Section_General_Exception __attribute__((section("._General_Exception")))
#define Section_Interrupt_HW0 __attribute__((section("._Interrupt_HW0")))
#define Section_Interrupt_HW1 __attribute__((section("._Interrupt_HW1")))
#define Section_Isr_Int1 __attribute__((section("._Isr_Int1")))
#define ISR_RODATA __attribute__((section("._ISR_RODATA")))
#define ISR_CODE __attribute__((section("._ISR_CODE")))
#define ISR_CODE_OEM __attribute__((section("._ISR_CODE_OEM")))

/*
 * ****************************************************************************
 * function prototype
 * ****************************************************************************
 */
extern void DisableAllInterrupt(void);
extern void InitDisableInterrupt(void);
extern void EnableAllInterrupt(void);
extern void EnableKBCIBFInt(void);
extern void EnablePMCIBFInt(void);
extern void EnablePMC3IBFInt(void);
extern void IRQ_INT18_Null(void);
extern void IRQ_INT19_Null(void);
extern void IRQ_INT20_PS2Interrupt0(void);
extern void InitEnableInterrupt(void);
extern void EnableModuleInterrupt(void);
extern void EnableGlobalInt(void);
extern void DisableGlobalInt(void);
extern void EnableExternalInt(void);
extern void General_Exception(void);
extern void hal_Get_MIE(void);
extern void hal_reStore_MIE(void);
#endif
