#ifndef OEM_ESPI_INTEL_H
#define OEM_ESPI_INTEL_H



//#if (PLATFORM_ID == INTEL_PLATFORM)
//#if (ESPI_INTERFACE_SUPPORT)
#ifdef PECI_OVER_ESPI_SUPPORT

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

#endif
//#endif
//#endif

#endif

