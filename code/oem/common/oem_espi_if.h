#ifndef OEM_ESPI_IF_H
#define OEM_ESPI_IF_H

#define T_CPUT_READ_FAIL_COUNTER    60      // Re-try 60 times

#if (ESPI_INTERFACE_SUPPORT)
	extern BYTE PF_INIT_PMIO(void);
	extern void EC_ACK_eSPI_Reset(void);
	//extern void EC_ACK_eSPI_SUS_WARN(void);
	//extern BYTE EC_Chk_eSPI_BootLoad(void);
	extern void EC_Chk_eSPI_Pltrst(void);
#endif

extern void CpuReadPassTask(void);
extern void CpuReadFailTask(void);
#endif

