/*
 * ****************************************************************************
 * core_asm.h
 * ****************************************************************************
 */

#ifndef CORE_ASM_H
#define CORE_ASM_H

/**
 * ****************************************************************************
 * insert nop instruction
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
static inline void _nop_(void)
{
	__asm__ volatile("nop");
}

/**
 * ****************************************************************************
 * reset stack pointer
 *
 * @return
 *
 * @parameter
 *
 * ****************************************************************************
 */
static inline void _init_sp_(void)
{
	__asm__ volatile(
		/* ec only */
		"la	sp, _stack_ec");
}

static inline void _cpu_sleep_inst_(void)
{
	__asm__ volatile(
		/* wfi : Wait For Interrupt */
		"wfi");
}

static inline void _cpu_cache_fence_(void)
{
	/*
	Fence.i :  the FENCE.I instruction that provides explicit synchronization
		       between writes to instruction memory and instruction fetches on the same hart

	The FENCE.I instruction is used to synchronize the instruction and data streams.
	*/
	__asm__ volatile(
		"fence.i":::"memory");
}

#endif