/*
 * ****************************************************************************
 * os_cpu.h
 * ****************************************************************************
 */

#ifndef OS_CPU_H
#define OS_CPU_H

//#include "n12_def.h"

#ifndef __ASSEMBLY__
	/*
	* ****************************************************************************
	* DATA TYPES
	* (Compiler Specific)
	* ****************************************************************************
	*/
	typedef unsigned char BOOLEAN;
	typedef unsigned char INT8U; /* Unsigned  8 bit quantity */
	typedef signed char INT8S; /* Signed    8 bit quantity */
	typedef unsigned short INT16U; /* Unsigned 16 bit quantity */
	typedef signed short INT16S; /* Signed   16 bit quantity */
	typedef unsigned int INT32U; /* Unsigned 32 bit quantity */
	typedef signed int INT32S; /* Signed   32 bit quantity */
	typedef float FP32; /* Single precision floating point */
	typedef double FP64; /* Double precision floating point */

	typedef unsigned long OS_STK; /* Each stack entry is 32-bit wide */

	/* Define size of CPU status register (PSR = 32 bits) */
	typedef unsigned long OS_CPU_SR;

	/*
	* ****************************************************************************
	* External Function
	* ****************************************************************************
	*/
	// extern void _code_start(void);
	// extern void OSCtxSw(void);
	// extern void CtxSave(void);
	// extern void CtxRestore(void);

#else



#endif /* __ASSEMBLY__ */

#endif /* OS_CPU_H */
