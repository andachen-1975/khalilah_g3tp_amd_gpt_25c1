#ifndef OEM_ESPI_IF_H
#define OEM_ESPI_IF_H

extern void OOB_Wait_PUT_OOB(void);
extern void Get_OOB_RTC_Time(void);
extern void Get_OOB_PCH_Temperature(void);
extern UINT8 OOB_PECI_GetTemp(UINT8 addr, UINT8 *ReadData, UINT8 Domain, UINT8 ReadLen, UINT8 WriteLen);
extern UINT8 OOB_PECI_RdPkgConfig(UINT8 addr, UINT8 *ReadData,
								  UINT8 Domain, UINT8 Retry, UINT8 Index,
								  UINT8 LSB, UINT8 MSB, UINT8 ReadLen, UINT8 WriteLen);
extern UINT8 OOB_PECI_WrPkgConfig(UINT8 addr, UINT8 *WriteData,
								  UINT8 Domain, UINT8 Retry, UINT8 Index,
								  UINT8 LSB, UINT8 MSB, UINT8 ReadLen, UINT8 WriteLen);

#if (ESPI_INTERFACE_SUPPORT)
	extern BYTE PF_INIT_PMIO(void);
	extern void EC_ACK_eSPI_Reset(void);
	//extern void EC_ACK_eSPI_SUS_WARN(void);
	//extern BYTE EC_Chk_eSPI_BootLoad(void);
	extern void EC_Chk_eSPI_Pltrst(void);
#endif

#endif

