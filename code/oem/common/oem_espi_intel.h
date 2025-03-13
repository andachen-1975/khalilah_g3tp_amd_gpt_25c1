#ifndef OEM_ESPI_INTEL_H
#define OEM_ESPI_INTEL_H



//#if (PLATFORM_ID == INTEL_PLATFORM)
//#if (ESPI_INTERFACE_SUPPORT)
#ifdef PECI_OVER_ESPI_SUPPORT

#define OOB_MESSAGE_TAG			(0x02<<4)

extern void OOB_Wait_PUT_OOB(void);
extern UINT8 OOB_Get_RTC_Time(void);
extern UINT8 OOB_Get_PCH_Temperature(void);
extern UINT8 OOB_PECI_GetTemp(UINT8 addr, UINT8 *ReadData, UINT8 Domain, UINT8 ReadLen, UINT8 WriteLen);
extern UINT8 OOB_PECI_RdPkgConfig(UINT8 addr, UINT8 *ReadData,
								  UINT8 Domain, UINT8 Retry, UINT8 Index,
								  UINT8 LSB, UINT8 MSB, UINT8 ReadLen, UINT8 WriteLen);
extern UINT8 OOB_PECI_WrPkgConfig(UINT8 addr, UINT8 *WriteData,
								  UINT8 Domain, UINT8 Retry, UINT8 Index,
								  UINT8 LSB, UINT8 MSB, UINT8 ReadLen, UINT8 WriteLen);

extern BYTE OOB_Check_Upstream_Busy(void);
extern BYTE OOB_Check_Upstream_Done(void);


#endif
//#endif
//#endif

#endif

