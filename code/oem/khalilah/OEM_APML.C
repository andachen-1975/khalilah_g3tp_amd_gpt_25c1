/*-----------------------------------------------------------------------------
 * TITLE: OEM_APML.C
 *
 * Author : Dino
 *
 * Note : These functions are reference only.
 *        Please follow your project software specification to do some modification.
 *---------------------------------------------------------------------------*/

#include "..\include.h"
#include "oem_include.h"

#if (PLATFORM_ID == AMD_PLATFORM)

#ifdef AMD_STT_V20
/*
 * When AMD STT disable, the APU power limit control by SPL/sPPT/fPPT/P3T
 * with constant time
 *
 * When AMD STT enable, the APU power limit control by STTMinLimit/sPPT/fPPT/P3T
 * fppt and P3T duration is constant time, the sPPT/SPL duration is control
 * by STT Min Limit temperature.
 */

/* G3TP/G3TR/G3TQ */
/* non-acpi power state table */
const AMD_Pwr_table AMD_PWR_TBL_AC_UefiMode[] =
{
	/* AMD R5/R7 CPU in AC adapter */
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_SPL_VALUE,		{60		,55		,45		,35		,25		,25		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{60		,55		,45		,35		,25		,25		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{71		,71		,45		,35		,25		,25		}},	// fPPT		(PPT FAST)
	{ 0x3B,					{71		,71		,45		,35		,25		,25		}},	// APU only	(PPT APU ONLY)
#ifdef APML_ACPI_DBG
	{ WRITE_VRM_VDD_TDC,	{65		,65		,65		,65		,65		,65		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{135	,135	,135	,135	,135	,135	}},	// EDC		(EDC)
	{ WRITE_P3T_VALUE,		{145	,145	,145	,145	,145	,145	}},	// P3T
#else
	{ WRITE_VRM_VDD_TDC,	{70		,70		,70		,70		,70		,70		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{140	,140	,140	,140	,140	,140	}},	// EDC		(EDC)
	{ WRITE_P3T_VALUE,		{150	,150	,150	,150	,150	,150	}},	// P3T
#endif
};


const AMD_Pwr_table AMD_PWR_TBL_DC_UefiMode[] =	// no level(step) 0 ~ 3, only step 4 ~ 5.
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_SPL_VALUE,		{60		,55		,45		,35		,25		,25		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{60		,55		,45		,35		,25		,25		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{71		,71		,45		,35		,25		,25		}},	// fPPT		(PPT FAST)
	{ 0x3B,					{71		,71		,45		,35		,25		,25		}},	// APU only	(PPT APU ONLY)
#ifdef APML_ACPI_DBG
	{ WRITE_VRM_VDD_TDC,	{45		,45		,45		,45		,45		,45		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{95		,95		,95		,95		,95		,95		}},	// EDC		(EDC)
	{ WRITE_P3T_VALUE,		{90		,90		,90		,90		,90		,90		}},	// P3T
#else
	{ WRITE_VRM_VDD_TDC,	{70		,70		,70		,70		,70		,70		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{140	,140	,140	,140	,140	,140	}},	// EDC		(EDC)
	{ WRITE_P3T_VALUE,		{95		,95		,95		,95		,95		,95		}},	// P3T
#endif
};

/* acpi power state table */
const AMD_Pwr_table AMD_PWR_TBL_AC_QuietMode[] =	// no level(step) 0 ~ 3, only step 4 ~ 5.
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_P3T_VALUE,		{150	,150	,150	,150	,150	,150	}},	// P3T
	{ WRITE_SPL_VALUE,		{25		,25		,25		,25		,25		,15		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{25		,25		,25		,25		,25		,15		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{25		,25		,25		,25		,25		,15		}},	// fPPT		(PPT FAST)
	{ WRITE_VRM_VDD_TDC,	{70		,70		,70		,70		,70		,70		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{140	,140	,140	,140	,140	,140	}},	// EDC		(EDC)
	{ 0x3B,					{25		,25		,25		,25		,25		,15		}},	// APU only	(PPT APU ONLY)
};

const AMD_Pwr_table AMD_PWR_TBL_AC_Light[] =	// no level(step) 0 ~ 2.
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_P3T_VALUE,		{150	,150	,150	,150	,150	,150	}},	// P3T
	{ WRITE_SPL_VALUE,		{25		,25		,25		,25		,25		,25		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{25		,25		,25		,25		,25		,25		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{25		,25		,25		,25		,25		,25		}},	// fPPT		(PPT FAST)
	{ WRITE_VRM_VDD_TDC,	{70		,70		,70		,70		,70		,70		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{140	,140	,140	,140	,140	,140	}},	// EDC		(EDC)
	{ 0x3B,					{25		,25		,25		,25		,25		,25		}},	// APU only	(PPT APU ONLY)
};


const AMD_Pwr_table AMD_PWR_TBL_AC_Light_PD_65W[] =	// no level(step) 0 ~ 2.
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_P3T_VALUE,		{70		,70		,70		,70		,70		,70		}},	// P3T
	{ WRITE_SPL_VALUE,		{25		,25		,25		,25		,20		,10		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{35		,35		,35		,35		,28		,10		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{60		,60		,60		,60		,48		,10		}},	// fPPT		(PPT FAST)
	{ WRITE_VRM_VDD_TDC,	{70		,70		,70		,70		,70		,70		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{140	,140	,140	,140	,140	,140	}},	// EDC		(EDC)
	{ 0x3B,					{60		,60		,60		,60		,48		,10		}},	// APU only	(PPT APU ONLY)
};

const AMD_Pwr_table AMD_PWR_TBL_AC_UMA[] =	// no level(step) 0 ~ 2.
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_P3T_VALUE,		{150	,150	,150	,150	,150	,150	}},	// P3T
	{ WRITE_SPL_VALUE,		{55		,55		,55		,55		,55		,55		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{55		,55		,55		,55		,55		,55		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{65		,65		,65		,65		,65		,65		}},	// fPPT		(PPT FAST)
	{ WRITE_VRM_VDD_TDC,	{70		,70		,70		,70		,70		,70		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{140	,140	,140	,140	,140	,140	}},	// EDC		(EDC)
	{ 0x3B,					{65		,65		,65		,65		,65		,65		}},	// APU only	(PPT APU ONLY)
};

const AMD_Pwr_table AMD_PWR_TBL_AC[] =
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_P3T_VALUE,		{150	,150	,150	,150	,150	,150	}},	// P3T
	{ WRITE_SPL_VALUE,		{60		,55		,45		,35		,25		,25		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{60		,55		,45		,35		,25		,25		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{71		,71		,45		,35		,25		,25		}},	// fPPT		(PPT FAST)
	{ WRITE_VRM_VDD_TDC,	{70		,70		,70		,70		,70		,70		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{140	,140	,140	,140	,140	,140	}},	// EDC		(EDC)
	{ 0x3B,					{71		,71		,45		,35		,25		,25		}},	// APU only	(PPT APU ONLY)
};

const AMD_Pwr_table AMD_PWR_TBL_DC_6CELL_TSP[] =			// BAT RSOC > 40 %
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_P3T_VALUE,		{95		,95		,95		,95		,95		,95		}},	// P3T
	{ WRITE_SPL_VALUE,		{25		,25		,25		,25		,25		,25		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{25		,25		,25		,25		,25		,25		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{25		,25		,25		,25		,25		,25		}},	// fPPT		(PPT FAST)
	{ WRITE_VRM_VDD_TDC,	{70		,70		,70		,70		,70		,70		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{140	,140	,140	,140	,140	,140	}},	// EDC		(EDC)
	{ 0x3B,					{25		,25		,25		,25		,25		,25		}},	// APU only	(PPT APU ONLY)
};

const AMD_Pwr_table AMD_PWR_TBL_DC_6CELL_less_40_TSP[] =	// BAT RSOC < 40 %
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_P3T_VALUE,		{95		,95		,95		,95		,95		,95		}},	// P3T
	{ WRITE_SPL_VALUE,		{25		,25		,25		,25		,25		,25		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{25		,25		,25		,25		,25		,25		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{25		,25		,25		,25		,25		,25		}},	// fPPT		(PPT FAST)
	{ WRITE_VRM_VDD_TDC,	{70		,70		,70		,70		,70		,70		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{140	,140	,140	,140	,140	,140	}},	// EDC		(EDC)
	{ 0x3B,					{25		,25		,25		,25		,25		,25		}},	// APU only	(PPT APU ONLY)
};

const AMD_Pwr_table AMD_PWR_TBL_DC_4CELL_TSP[] =			// BAT RSOC > 40 %
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_P3T_VALUE,		{80		,80		,80		,80		,80		,80		}},	// P3T
	{ WRITE_SPL_VALUE,		{25		,25		,25		,25		,25		,25		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{25		,25		,25		,25		,25		,25		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{25		,25		,25		,25		,25		,25		}},	// fPPT		(PPT FAST)
	{ WRITE_VRM_VDD_TDC,	{70		,70		,70		,70		,70		,70		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{140	,140	,140	,140	,140	,140	}},	// EDC		(EDC)
	{ 0x3B,					{25		,25		,25		,25		,25		,25		}},	// APU only	(PPT APU ONLY)
};

const AMD_Pwr_table AMD_PWR_TBL_DC_4CELL_less_40_TSP[] =	// BAT RSOC < 40 %
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_P3T_VALUE,		{80		,80		,80		,80		,80		,80		}},	// P3T
	{ WRITE_SPL_VALUE,		{25		,25		,25		,25		,25		,25		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{25		,25		,25		,25		,25		,25		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{25		,25		,25		,25		,25		,25		}},	// fPPT		(PPT FAST)
	{ WRITE_VRM_VDD_TDC,	{70		,70		,70		,70		,70		,70		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{140	,140	,140	,140	,140	,140	}},	// EDC		(EDC)
	{ 0x3B,					{25		,25		,25		,25		,25		,25		}},	// APU only	(PPT APU ONLY)
};

/* G3TQ / G3TR DC mode*/
const AMD_Pwr_table AMD_PWR_TBL_DC_6CELL[] =			// BAT RSOC > 40 %
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_P3T_VALUE,		{95		,95		,95		,95		,95		,95		}},	// P3T
	{ WRITE_SPL_VALUE,		{35		,30		,25		,25		,25		,10		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{45		,40		,35		,30		,30		,10		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{45		,40		,35		,30		,30		,10		}},	// fPPT		(PPT FAST)
	{ WRITE_VRM_VDD_TDC,	{70		,70		,70		,70		,70		,70		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{140	,140	,140	,140	,140	,140	}},	// EDC		(EDC)
	{ 0x3B,					{45		,40		,35		,30		,30		,10		}},	// APU only	(PPT APU ONLY)
};

const AMD_Pwr_table AMD_PWR_TBL_DC_6CELL_less_40[] =	// BAT RSOC < 40 %
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_P3T_VALUE,		{95		,95		,95		,95		,95		,95		}},	// P3T
	{ WRITE_SPL_VALUE,		{35		,30		,25		,25		,25		,10		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{45		,40		,35		,30		,30		,10		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{45		,40		,35		,30		,30		,10		}},	// fPPT		(PPT FAST)
	{ WRITE_VRM_VDD_TDC,	{70		,70		,70		,70		,70		,70		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{140	,140	,140	,140	,140	,140	}},	// EDC		(EDC)
	{ 0x3B,					{45		,40		,35		,30		,30		,10		}},	// APU only	(PPT APU ONLY)
};

const AMD_Pwr_table AMD_PWR_TBL_DC_4CELL[] =			// BAT RSOC > 40 %
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_P3T_VALUE,		{80		,80		,80		,80		,80		,80		}},	// P3T
	{ WRITE_SPL_VALUE,		{35		,30		,25		,25		,25		,10		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{45		,40		,35		,30		,30		,10		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{45		,40		,35		,30		,30		,10		}},	// fPPT		(PPT FAST)
	{ WRITE_VRM_VDD_TDC,	{70		,70		,70		,70		,70		,70		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{140	,140	,140	,140	,140	,140	}},	// EDC		(EDC)
	{ 0x3B,					{45		,40		,35		,30		,30		,10		}},	// APU only	(PPT APU ONLY)
};

const AMD_Pwr_table AMD_PWR_TBL_DC_4CELL_less_40[] =	// BAT RSOC < 40 %
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_P3T_VALUE,		{80		,80		,80		,80		,80		,80		}},	// P3T
	{ WRITE_SPL_VALUE,		{35		,30		,25		,25		,25		,10		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{45		,40		,35		,30		,30		,10		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{45		,40		,35		,30		,30		,10		}},	// fPPT		(PPT FAST)
	{ WRITE_VRM_VDD_TDC,	{70		,70		,70		,70		,70		,70		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{140	,140	,140	,140	,140	,140	}},	// EDC		(EDC)
	{ 0x3B,					{45		,40		,35		,30		,30		,10		}},	// APU only	(PPT APU ONLY)
};

#if (PROJECT_PLATFORM == OMEN_G3V)
/*
 * AMD Dragon Range without P3T and use VDD_TDC and VDD_EDC to limit system
 * power.
 */
const AMD_Pwr_table AMD_PWR_TBL_AC_UefiMode_G3V[] =	// no level(step) 0 ~ 3, only step 4 ~ 5.
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_SPL_VALUE,		{60		,55		,45		,35		,25		,25		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{60		,55		,45		,35		,25		,25		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{71		,71		,45		,35		,25		,25		}},	// fPPT		(PPT FAST)
	{ 0x3B,					{71		,71		,45		,35		,25		,25		}},	// APU only	(PPT APU ONLY)
#ifdef APML_ACPI_DBG
	{ WRITE_P3T_VALUE,		{170	,170	,170	,170	,170	,170	}},	// P3T
	{ WRITE_VRM_VDD_TDC,	{65		,65		,65		,65		,65		,65		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{135	,135	,135	,135	,135	,135	}},	// EDC		(EDC)
#else
	{ WRITE_P3T_VALUE,		{175	,175	,175	,175	,150	,150	}},	// P3T
	{ WRITE_VRM_VDD_TDC,	{108	,108	,108	,108	,108	,108	}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{160	,160	,160	,160	,160	,160	}},	// EDC		(EDC)
#endif
};

const AMD_Pwr_table AMD_PWR_TBL_DC_UefiMode_G3V[] =	// no level(step) 0 ~ 3, only step 4 ~ 5.
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_SPL_VALUE,		{60		,55		,45		,35		,25		,25		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{60		,55		,45		,35		,25		,25		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{71		,71		,45		,35		,25		,25		}},	// fPPT		(PPT FAST)
	{ 0x3B,					{71		,71		,45		,35		,25		,25		}},	// APU only	(PPT APU ONLY)
#ifdef APML_ACPI_DBG
	{ WRITE_P3T_VALUE,		{90		,90		,90		,90		,90		,90		}},	// P3T
	{ WRITE_VRM_VDD_TDC,	{45		,45		,45		,45		,45		,45		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{95		,95		,95		,95		,95		,95		}},	// EDC		(EDC)
#else
	{ WRITE_P3T_VALUE,		{95		,95		,95		,95		,95		,95		}},	// P3T
	{ WRITE_VRM_VDD_TDC,	{35		,35		,35		,35		,35		,35		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{70		,70		,70		,70		,70		,70		}},	// EDC		(EDC)
#endif
};

/* acpi power state table */
//const AMD_Pwr_table AMD_PWR_TBL_AC_Light_PD_65W_G3V[] =	// no level(step) 0 ~ 2.
//{
//	// (cmd)				level0	level1	level2	level3	level4	level5
//	{ WRITE_P3T_VALUE,		{70		,70		,70		,70		,70		,70		}},	// P3T
//	{ WRITE_SPL_VALUE,		{25		,25		,25		,25		,15		,10		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
//	{ WRITE_sPPT_VALUE,		{35		,35		,35		,35		,15		,10		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
//	{ WRITE_fPPT_VALUE,		{35		,35		,35		,35		,15		,10		}},	// fPPT		(PPT FAST)
//	{ WRITE_VRM_VDD_TDC,	{35		,35		,35		,35		,35		,35		}},	// TDC		(TDC)
//	{ WRITE_VRM_VDD_EDC,	{70		,70		,70		,70		,70		,70		}},	// EDC		(EDC)
//	{ 0x3B,					{35		,35		,35		,35		,25		,10		}},	// APU only	(PPT APU ONLY)
//};

const AMD_Pwr_table AMD_PWR_TBL_AC_Light_G3V[] =	// no level(step) 0 ~ 2.
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_P3T_VALUE,		{150	,150	,150	,150	,150	,150	}},	// P3T
	{ WRITE_SPL_VALUE,		{30		,30		,30		,30		,30		,30		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{30		,30		,30		,30		,30		,30		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{30		,30		,30		,30		,30		,30		}},	// fPPT		(PPT FAST)
	{ WRITE_VRM_VDD_TDC,	{108	,108	,108	,108	,108	,108	}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{160	,160	,160	,160	,160	,160	}},	// EDC		(EDC)
	{ 0x3B,					{30		,30		,30		,30		,30		,30		}},	// APU only	(PPT APU ONLY)
};

const AMD_Pwr_table AMD_PWR_TBL_AC_G3V[] =
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_P3T_VALUE,		{150	,150	,150	,150	,150	,150	}},	// P3T
	{ WRITE_SPL_VALUE,		{60		,55		,45		,35		,25		,15		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{60		,55		,45		,35		,25		,15		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{71		,71		,45		,35		,25		,15		}},	// fPPT		(PPT FAST)
	{ WRITE_VRM_VDD_TDC,	{108	,108	,108	,108	,108	,108	}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{160	,160	,160	,160	,160	,160	}},	// EDC		(EDC)
	{ 0x3B,					{71		,71		,45		,35		,25		,15		}},	// APU only	(PPT APU ONLY)
};

const AMD_Pwr_table AMD_PWR_TBL_DC_6CELL_G3V[] =			// BAT RSOC > 40 %
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_P3T_VALUE,		{95		,95		,95		,95		,95		,95		}},	// P3T
	{ WRITE_SPL_VALUE,		{35		,30		,25		,20		,20		,10		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{35		,30		,25		,20		,20		,10		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{35		,30		,25		,20		,20		,10		}},	// fPPT		(PPT FAST)
	{ WRITE_VRM_VDD_TDC,	{45		,35		,35		,35		,35		,35		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{70		,70		,70		,70		,70		,70		}},	// EDC		(EDC)
	{ 0x3B,					{35		,30		,25		,20		,20		,10		}},	// APU only	(PPT APU ONLY)
};

const AMD_Pwr_table AMD_PWR_TBL_DC_6CELL_less_40_G3V[] =	// BAT RSOC < 40 %
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_P3T_VALUE,		{95		,95		,95		,95		,95		,95		}},	// P3T
	{ WRITE_SPL_VALUE,		{30		,30		,25		,20		,20		,10		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{30		,30		,25		,20		,20		,10		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{30		,30		,25		,20		,20		,10		}},	// fPPT		(PPT FAST)
	{ WRITE_VRM_VDD_TDC,	{35		,35		,35		,35		,35		,35		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{70		,70		,70		,70		,70		,70		}},	// EDC		(EDC)
	{ 0x3B,					{30		,30		,25		,20		,20		,10		}},	// APU only	(PPT APU ONLY)
};

const AMD_Pwr_table AMD_PWR_TBL_DC_4CELL_G3V[] =			// BAT RSOC > 40 %
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_P3T_VALUE,		{80		,80		,80		,80		,80		,80		}},	// P3T
	{ WRITE_SPL_VALUE,		{35		,30		,25		,20		,20		,10		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{35		,30		,25		,20		,20		,10		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{35		,30		,25		,20		,20		,10		}},	// fPPT		(PPT FAST)
	{ WRITE_VRM_VDD_TDC,	{45		,35		,35		,35		,35		,35		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{70		,70		,70		,70		,70		,70		}},	// EDC		(EDC)
	{ 0x3B,					{35		,30		,25		,20		,20		,10		}},	// APU only	(PPT APU ONLY)
};

const AMD_Pwr_table AMD_PWR_TBL_DC_4CELL_less_40_G3V[] =	// BAT RSOC < 40 %
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_P3T_VALUE,		{80		,80		,80		,80		,80		,80		}},	// P3T
	{ WRITE_SPL_VALUE,		{30		,30		,25		,20		,20		,10		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{30		,30		,25		,20		,20		,10		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{30		,30		,25		,20		,20		,10		}},	// fPPT		(PPT FAST)
	{ WRITE_VRM_VDD_TDC,	{35		,35		,35		,35		,35		,35		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{70		,70		,70		,70		,70		,70		}},	// EDC		(EDC)
	{ 0x3B,					{30		,30		,25		,20		,20		,10		}},	// APU only	(PPT APU ONLY)
};
#endif

const AMD_Pwr_table AMD_PWR_TBL_DC_QuietMode[] =	// no level(step) 0 ~ 3, only step 4 ~ 5.
{
	// (cmd)				level0	level1	level2	level3	level4	level5
	{ WRITE_P3T_VALUE,		{95		,95		,95		,95		,95		,95		}},	// P3T
	{ WRITE_SPL_VALUE,		{25		,25		,25		,25		,25		,10		}},	// SPL		(STAPM(PL1),	WMI 20008h-29h(set) Byte1)
	{ WRITE_sPPT_VALUE,		{25		,25		,25		,25		,25		,10		}},	// sPPT		(PPT SLOW(PL2),	WMI 20008h-29h(set) Byte0)
	{ WRITE_fPPT_VALUE,		{25		,25		,25		,25		,25		,12		}},	// fPPT		(PPT FAST)
	{ WRITE_VRM_VDD_TDC,	{35		,35		,35		,35		,35		,35		}},	// TDC		(TDC)
	{ WRITE_VRM_VDD_EDC,	{50		,50		,50		,50		,50		,50		}},	// EDC		(EDC)
	{ 0x3B,					{25		,25		,25		,25		,25		,10		}},	// APU only	(PPT APU ONLY)
};

/*
 *
 */
UINT8 GetApmlIndex(void)
{
	UINT8 index = 0;

	if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
	{
		switch (u8PMIC_MPS_Id)
		{
#if (PROJECT_PLATFORM == OMEN_G3V)

		case K_BOARD_ID_G3V :
			index = 5;
			break;
#endif

		default:
			index = 6;
			break;
		}
	}
	else
	{
#ifdef APML_ACPI_DBG
		index = 6;
#else

		switch (u8PMIC_MPS_Id)
		{
#if (PROJECT_PLATFORM == OMEN_G3V)

		case K_BOARD_ID_G3V :
			index = 1;
			break;
#endif

		default:
			index = 0;
			break;
		}

#endif
	}

	return index;
}

/*
 * AMD STT (System Thermal Tracning) Manager
 * AMD STT driver will query APU thermal sensor temperature via APU SB-TSI
 * EC smbus. (Advanced Platform Management Link "APML")
 */
void AMD_STT_Manager(void)
{
	if (!ApuEspiSocInZx())
	{
		if (u8APML_Counter != 0)
		{
			u8APML_Counter--;

			if ((u8APML_Counter == 0) && IS_MASK_CLEAR(u8SYS_MISC1,acpi_os))
			{
				ApuOcpLevelMethod(DPLX_SET_POWER_STATE);
			}
		}

		if (u8APML_Counter == 0)
		{
			if (IS_MASK_SET(u8SYS_MISC1,acpi_os))
			{
				UpdateAPU2APU();
				UpdateRemote2APU();
				UpdateGPU2APU();
#ifdef AMD_STT_MIN_LIMIT
				AmdSttMinLimit();
#endif
			}
		}
	}
}

/*
 * APML update system power limit when HP OGH or NV write the SPL/sPPT/fPPT
 * value to EC.
 */
void apmlPowerLimitUpdate(void)
{
	if (SystemIsS0)
	{
		if (u8APML_Update_Time)
		{
			u8APML_Update_Time --;

			if (!u8APML_Update_Time)
			{
				SET_MASK(u8Apml_RunTime_Ctrl,apml_chg_lock);
			}
		}
	}
	else
	{
		u8APML_Update_Time = 0;
	}
}

/*
 * EC query APU temperature and update to APU via SB-TSI bus
 */
void UpdateAPU2APU(void)
{
	APML_PCB_SENSOR_APU = 0x00;
#if (THERMISTOR1_SUPPORT)
	/* default is board sensor #1 */
	APML_PCB_SENSOR_APU = u16Thermistor1_Temp;
#endif
#if (TEMP_SENSOR_1_SUPPORT)
	u16APU_Temp = (ThermalIC2_Int << 8) + ThermalIC2_Float;
	APML_PCB_SENSOR_APU = u16APU_Temp;
#endif

	//APU_Temp_Int = ThermalIC2_Int;
	//APU_Temp_Float = ThermalIC2_Float;
	//TM_APU_Temp_Int = Thermistor1_Int;
	//TM_APU_Temp_Float = Thermistor1_Float;

	//if (STT_Thermistor_exist) //get from adc	// 0x13BB
	//{
	//	APML_PCB_SENSOR_APU |= (TM_APU_Temp_Int << 8);
	//	APML_PCB_SENSOR_APU |= TM_APU_Temp_Float;
	//}
	//else
	//{
	//	APML_PCB_SENSOR_APU |= (APU_Temp_Int << 8);
	//	APML_PCB_SENSOR_APU |= APU_Temp_Float;
	//}

	if (APML_PCB_SENSOR_APU != 0x00)
	{
		apml_writeSttSensor_runtime(AMD_APML_ADDR, PCB_SENSOR_APU, APML_PCB_SENSOR_APU);
	}
}

/*
 * EC query local/remote sensor temperature and update to APU via SB-TSI bus
 */
void UpdateRemote2APU(void)
{
	APML_PCB_SENSOR_REMOTE = 0x00;
#if (THERMISTOR2_SUPPORT)
	/* default is board sensor #2 */
	APML_PCB_SENSOR_REMOTE = u16Thermistor2_Temp;
#endif
#if THERMISTOR3_SUPPORT && defined(AMD_STT_V20_TM4)
	APML_PCB_SENSOR_REMOTE = u16Thermistor3_Temp;
#endif
#if (TEMP_SENSOR_1_SUPPORT)
	u16Remote_Temp = (ThermalIC1_Int << 8) + ThermalIC1_Float;
	APML_PCB_SENSOR_REMOTE = u16Remote_Temp;
#endif

	//	Remote_Temp_Int = ThermalIC1_Int;
	//	Remote_Temp_Float = ThermalIC1_Float;
	//	TM_Remote_Temp_Int = Thermistor2_Int;
	//	TM_Remote_Temp_Float = Thermistor2_Float;

	//	if (STT_Thermistor_exist) //get from adc
	//	{
	//		APML_PCB_SENSOR_REMOTE |= (TM_Remote_Temp_Int << 8);
	//		APML_PCB_SENSOR_REMOTE |= TM_Remote_Temp_Float;
	//	}
	//	else
	//	{
	//		APML_PCB_SENSOR_REMOTE |= (Remote_Temp_Int << 8);
	//		APML_PCB_SENSOR_REMOTE |= Remote_Temp_Float;
	//	}

	if (APML_PCB_SENSOR_REMOTE != 0x00)
	{
		apml_writeSttSensor_runtime(AMD_APML_ADDR, PCB_SENSOR_REMOTE, APML_PCB_SENSOR_REMOTE);
	}
}

/*
 * EC query GPUU temperature and update to APU via SB-TSI bus
 */

void UpdateGPU2APU(void)
{
	APML_PCB_SENSOR_GPU = 0x00;
#if THERMISTOR3_SUPPORT && defined(AMD_STT_V20_TM4)
	/* default is board sensor #3 */
	APML_PCB_SENSOR_GPU = u16Thermistor3_Temp;
#endif
#if (IR_SENSOR_SUPPORT)
	APML_PCB_SENSOR_GPU = u16Thermistor4_Temp;
#endif
#if (TEMP_SENSOR_2_SUPPORT)
	u16GPU_Temp = (ThermalIC3_Int << 8) + ThermalIC3_Float;
	APML_PCB_SENSOR_GPU = u16GPU_Temp;
#endif

	//	GPU_Temp_Int = ThermalIC3_Int;
	//	GPU_Temp_Float = ThermalIC3_Float;
	//	TM_GPU_Temp_Int = Thermistor3_Int;
	//	TM_GPU_Temp_Float = Thermistor3_Float;

	//	if (STT_Thermistor_exist) //get from adc
	//	{
	//		APML_PCB_SENSOR_GPU |= (TM_GPU_Temp_Int << 8);
	//		APML_PCB_SENSOR_GPU |= TM_GPU_Temp_Float;
	//	}
	//	else
	//	{
	//		APML_PCB_SENSOR_GPU |= (GPU_Temp_Int << 8);
	//		APML_PCB_SENSOR_GPU |= GPU_Temp_Float;
	//	}

	if (APML_PCB_SENSOR_GPU != 0x00)	// 0x13B4 ~ B5
	{
		apml_writeSttSensor_runtime(AMD_APML_ADDR, PCB_SENSOR_GPU, APML_PCB_SENSOR_GPU);
	}
}



#if 0
UINT8 apml_writeSttSensor(UINT8 slv, UINT8 sensorId, UINT16 u16data)
{
	UINT32 msgIn = 0;

	if (IS_MASK_SET(u8Apml_RunTime_Ctrl,apml_chg_lock))
	{
		return FALSE;
	}

	msgIn |= (UINT32)u16data;
	msgIn |= ((UINT32)sensorId << 16);

	if (0 == apml_mailbox_service(slv, WRITE_STT_SENSOR_VALUE, &msgIn, 0, 10))
	{
		return TRUE;
	}

	return FALSE;
}
#endif // end of #if 0

void apml_clear_param(void)
{
	UINT32 i;
	apml_runtime_SensorID = 0;
	apml_runtime_SensorData = 0;

	for (i = 0 ; i < apml_sesorbuf_len ; i++)
	{
		apml_runtime_SensorWaitID[i] = 0;
		apml_runtime_SensorWaitData[i] = 0;
	}

	u8Apml_RunTime_Ctrl = 0;
}

/*
 * EC write temperature value to APU via SB-TSI
 */
UINT8 apml_writeSttSensor_runtime(UINT8 slv, UINT8 sensorId, UINT16 u16data)
{
	int i;

	if (IS_MASK_SET(u8Apml_RunTime_Ctrl,apml_chg_lock+apml_thermal_lock) || apml_runtime_SensorID)
	{
		for (i = 0 ; i < apml_sesorbuf_len ; i++)
		{
			if (!apml_runtime_SensorWaitID[i])
			{
				apml_runtime_SensorWaitID[i] = (sensorId |0x80);
				apml_runtime_SensorWaitData[i] = u16data;
				return TRUE;
			}
		}
	}
	else if (!apml_runtime_SensorID)
	{
		apml_runtime_SensorID = (sensorId |0x80);
		apml_runtime_SensorData = u16data;
		SET_MASK(u8Apml_RunTime_Ctrl,apml_thermal_lock);
		CLEAR_MASK(u8Apml_RunTime_Ctrl,apml_mbox_wait);
		return TRUE;
	}
	else
	{
	}

	return FALSE;
}

// From G3PR check as below.
// When EC write SPL/fPPT/sPPT to APU of msgIn data, via AMD SystemDeck tool we found the SPL value been
// override to fPPT due to STT is enabled.(This beahvior is SMU control.)
// (ex: EC write "SPL=45W, fPPT=65W, sPPT=54W", after EC done, and the SPL from 45W change to 65W(fPPT))
//
// When STT is enabled, "STAPM limit should match fPPT limit" ,
// STAPM limit will reduce once system is getting close to STT temp limit.
// It is Normal behavior.


UINT8 UpdateAPU_PackagePowerTb(UINT8 step)
{
	if (IS_MASK_SET(u8Apml_RunTime_Ctrl,apml_chg_lock+apml_thermal_lock))
	{
		apml_runtime_pwr_tbl_waitPS = step+1;

		if (IS_MASK_CLEAR(u8POWER_FLAG1,adapter_in))
		{
			apml_runtime_pwr_tbl_waitPS|=0x80;	//DC mode + 0x80 tag
		}
	}
	else
	{
		apml_runtime_pwr_tbl_currPS = step+1;

		if (IS_MASK_CLEAR(u8POWER_FLAG1,adapter_in))
		{
			apml_runtime_pwr_tbl_currPS|=0x80;	//DC mode + 0x80 tag
		}

		apml_runtime_pwr_tbl_cmd_step = GetApmlIndex();
		SET_MASK(u8Apml_RunTime_Ctrl,apml_chg_lock);
		CLEAR_MASK(u8Apml_RunTime_Ctrl,apml_mbox_wait);
	}

	return TRUE;
}

void SBRMI_WRITE(UINT8 slvAddr, UINT8 reg, UINT8 * pData)
{
	// I2C protocol
	// S [(slvAddr << 1) | 0] ACK; [reg] ACK; [Data] ACK; P
	bRWSMBus(AMD_AMPL_Channel, SMbusWB, slvAddr, reg, pData, 0);
}
void SBRMI_READ(UINT8 slvAddr, UINT8 reg, UINT8 * pData)
{
	// I2C protocol
	// S [(slvAddr << 1) | 0] ACK; [reg] ACK; Sr [(slvAddr << 1) | 1] ACK; [Data] ACK; P
	bRWSMBus(AMD_AMPL_Channel, SMbusRB, slvAddr, reg, pData, 0);
}

#if 0
UINT8 apml_mailbox_service(UINT8 slv, UINT8 cmd, UINT32 * pMsgIn, UINT32 * pMsgOut, UINT32 us_timeout)
{
	/*
	* The sequence is as follows:
	*  1. The initiator (BMC) indicates that command is to be serviced by firmware by writing 0x80 to
	*     SBRMI::InBndMsg_inst7 (SBRMI_x3F). This register must be set to 0x80 after reset.
	*  2. The initiator (BMC) writes the command to SBRMI::InBndMsg_inst0 (SBRMI_x38).
	*  3. For write operations or read operations which require additional addressing information as shown in the table
	*     above, the initiator (BMC) writes Command Data In[31:0] to SBRMI::InBndMsg_inst[4:1]
	*     {SBRMI_x3C(MSB):SBRMI_x39(LSB)}.
	*  4. The initiator (BMC) writes 0x01 to SBRMI::SoftwareInterrupt to notify firmware to perform the requested read or
	*     write command.
	*  5. Firmware reads the message and performs the defined action.
	*  6. Firmware writes the original command to outbound message register SBRMI::OutBndMsg_inst0 (SBRMI_x30).
	*  7. Firmware will write SBRMI::Status[SwAlertSts]=1 to generate an ALERT (if enabled) to initiator (BMC) to
	*     indicate completion of the requested command. Firmware must (if applicable) put the message data into the
	*     message registers SBRMI::OutBndMsg_inst[4:1] {SBRMI_x34(MSB):SBRMI_x31(LSB)}.
	*  8. For a read operation, the initiator (BMC) reads the firmware response Command Data Out[31:0] from
	*     SBRMI::OutBndMsg_inst[4:1] {SBRMI_x34(MSB):SBRMI_x31(LSB)}.
	*  9. Firmware clears the interrupt on SBRMI::SoftwareInterrupt.
	*  10.BMC must write 1'b1 to SBRMI::Status[SwAlertSts] to clear the ALERT to initiator (BMC).
	*     It is recommended to clear the ALERT upon completion of the current mailbox command.
	*/
	UINT8 ret = 0xFF;
	UINT8 tmp = 0;
	UINT8 isAlerted;
	/* Step 1, writing 0x80 to SBRMI::InBndMsg_inst7 (SBRMI_x3F) to indicate that command is to be serviced */
	tmp = 0x80;
	SBRMI_WRITE(slv, 0x3F, &tmp);
	/*         and to make sure SBRMIx40[Software Interrupt] is cleared */
	tmp = 0;
	SBRMI_WRITE(slv, 0x40, &tmp);
	/* Step 2, writes the command to SBRMI::InBndMsg_inst0 (SBRMI_x38) */
	SBRMI_WRITE(slv, 0x38, &cmd);

	/* Step 3, msgIn to {SBRMI_x3C(MSB):SBRMI_x39(LSB)} */
	if (pMsgIn)
	{
		tmp = *pMsgIn & 0xFF;
		SBRMI_WRITE(slv, 0x39, &tmp);
		tmp = (*pMsgIn >> 8) & 0xFF;
		SBRMI_WRITE(slv, 0x3A, &tmp);
		tmp = (*pMsgIn >> 16) & 0xFF;
		SBRMI_WRITE(slv, 0x3B, &tmp);
		tmp = (*pMsgIn >> 24) & 0xFF;
		SBRMI_WRITE(slv, 0x3C, &tmp);
	}

	/* Step 4, writes 0x01 to SBRMIx40[Software Interrupt] to notify firmware to start service */
	tmp = 1;
	SBRMI_WRITE(slv, 0x40, &tmp);
	/* Step 5, SoC do the service */
	/* Step 6, The original command will be copied to SBRMI::OutBndMsg_inst0 (SBRMI_x30) */
	/* Step 7, wait SBRMIx02[SwAlertSts] to 1 which indicate the completion of a mailbox operation */
	isAlerted = FALSE;

	if (us_timeout)
	{
		do
		{
			tmp = 0;
			SBRMI_READ(slv, 0x02, &tmp);

			if (tmp & 0x02)
			{
				isAlerted = TRUE;
				break;
			}
		}

		//while (!_isExpired_(&us_timeout)); // TODO: implement your timeout version
		while (--us_timeout); // TODO: implement your timeout version
	}
	else
	{
		//        do {
		//          tmp = 0;
		//          SBRMI_READ(slv, 0x02, &tmp);
		//        } while (0 == (tmp & 0x02));
		//
		//        isAlerted = TRUE;
	}

	if (!isAlerted)
	{
		/* clear SBRMIx40[Software Interrupt] and exit */
		//tmp = 0;
		//SBRMI_WRITE(slv, 0x40, &tmp);
		return ret;
	}

	/* Step 8, read msgOut from {SBRMI_x34(MSB):SBRMI_x31(LSB)} */
	if (pMsgOut)
	{
		*pMsgOut = 0;
		SBRMI_READ(slv, 0x31, &tmp);
		*pMsgOut |= (UINT32)tmp;
		SBRMI_READ(slv, 0x32, &tmp);
		*pMsgOut |= (UINT32)tmp << 8;
		SBRMI_READ(slv, 0x33, &tmp);
		*pMsgOut |= (UINT32)tmp << 16;
		SBRMI_READ(slv, 0x34, &tmp);
		*pMsgOut |= (UINT32)tmp << 24;
	}

	/* Step 9, clear SBRMIx40[Software Interrupt] */
	//tmp = 0;
	//SBRMI_WRITE(slv, 0x40, &tmp);
	/* Step 10, BMC must write 1'b1 to SBRMI::Status[SwAlertSts] to clear the ALERT
	 * to initiator (BMC). It is recommended to clear the ALERT upon completion of
	 * the current mailbox command.
	*/
	tmp = 0x02;
	SBRMI_WRITE(slv, 0x02, &tmp);
	/* Step 11, read the return code from OutBndMsg_inst7 (SBRMI_x37) */
	SBRMI_READ(slv, 0x37, &ret);
	return ret;
}
#endif // End of #if 0

enum apml_mailbox_service_ret_
{
	apml_mbox_ret_fail = 0x00,
	apml_mbox_ret_wait = 0x01,
	apml_mbox_ret_ok   = 0x02,
} ;

UINT8 apml_mailbox_service2(UINT8 slv, UINT8 cmd, UINT32 * pMsgIn, UINT32 * pMsgOut, UINT8 us_timeout)
{
	/*
	* The sequence is as follows:
	*  1. The initiator (BMC) indicates that command is to be serviced by firmware by writing 0x80 to
	*     SBRMI::InBndMsg_inst7 (SBRMI_x3F). This register must be set to 0x80 after reset.
	*  2. The initiator (BMC) writes the command to SBRMI::InBndMsg_inst0 (SBRMI_x38).
	*  3. For write operations or read operations which require additional addressing information as shown in the table
	*     above, the initiator (BMC) writes Command Data In[31:0] to SBRMI::InBndMsg_inst[4:1]
	*     {SBRMI_x3C(MSB):SBRMI_x39(LSB)}.
	*  4. The initiator (BMC) writes 0x01 to SBRMI::SoftwareInterrupt to notify firmware to perform the requested read or
	*     write command.
	*  5. Firmware reads the message and performs the defined action.
	*  6. Firmware writes the original command to outbound message register SBRMI::OutBndMsg_inst0 (SBRMI_x30).
	*  7. Firmware will write SBRMI::Status[SwAlertSts]=1 to generate an ALERT (if enabled) to initiator (BMC) to
	*     indicate completion of the requested command. Firmware must (if applicable) put the message data into the
	*     message registers SBRMI::OutBndMsg_inst[4:1] {SBRMI_x34(MSB):SBRMI_x31(LSB)}.
	*  8. For a read operation, the initiator (BMC) reads the firmware response Command Data Out[31:0] from
	*     SBRMI::OutBndMsg_inst[4:1] {SBRMI_x34(MSB):SBRMI_x31(LSB)}.
	*  9. Firmware clears the interrupt on SBRMI::SoftwareInterrupt.
	*  10.BMC must write 1'b1 to SBRMI::Status[SwAlertSts] to clear the ALERT to initiator (BMC).
	*     It is recommended to clear the ALERT upon completion of the current mailbox command.
	*/
	UINT8 ret = 0xFF;
	UINT8 tmp = 0;
	UINT8 isAlerted = FALSE;

	if (IS_MASK_CLEAR(u8Apml_RunTime_Ctrl,apml_mbox_wait))
	{
		/* Step 1, writing 0x80 to SBRMI::InBndMsg_inst7 (SBRMI_x3F) to indicate that command is to be serviced */
		tmp = 0x80;
		SBRMI_WRITE(slv, InBndMsg_3F_Status, &tmp);
		/*         and to make sure SBRMIx40[Software Interrupt] is cleared */
		tmp = 0;
		SBRMI_WRITE(slv, SBRMI_40_SWInterrupt, &tmp);
		/* Step 2, writes the command to SBRMI::InBndMsg_inst0 (SBRMI_x38) */
		SBRMI_WRITE(slv, InBndMsg_38_Cmd, &cmd);

		/* Step 3, msgIn to {SBRMI_x3C(MSB):SBRMI_x39(LSB)} */
		if (pMsgIn)
		{
			tmp = *pMsgIn & 0xFF;
			SBRMI_WRITE(slv, InBndMsg_39_Data0, &tmp);
			tmp = (*pMsgIn >> 8) & 0xFF;
			SBRMI_WRITE(slv, InBndMsg_3A_Data1, &tmp);
			tmp = (*pMsgIn >> 16) & 0xFF;
			SBRMI_WRITE(slv, InBndMsg_3B_Data2, &tmp);
			tmp = (*pMsgIn >> 24) & 0xFF;
			SBRMI_WRITE(slv, InBndMsg_3C_Data4, &tmp);
		}

		/* Step 4, writes 0x01 to SBRMIx40[Software Interrupt] to notify firmware to start service */
		tmp = 1;
		SBRMI_WRITE(slv, SBRMI_40_SWInterrupt, &tmp);
		SET_MASK(u8Apml_RunTime_Ctrl,apml_mbox_wait);
		apml_runtime_mbox_timeout = 0;
		return apml_mbox_ret_wait;
	}

	/* Step 5, SoC do the service */
	/* Step 6, The original command will be copied to SBRMI::OutBndMsg_inst0 (SBRMI_x30) */
	/* Step 7, wait SBRMIx02[SwAlertSts] to 1 which indicate the completion of a mailbox operation */
	isAlerted = FALSE;
	tmp = 0;
	SBRMI_READ(slv, SBRMI_02_STATUS, &tmp);

	if (tmp & SBRMI_02_SWAlertStatus)
	{
		isAlerted = TRUE;
		//break;
	}
	else
	{
		apml_runtime_mbox_timeout++;
	}

	if (!isAlerted)
	{
		if (apml_runtime_mbox_timeout>=us_timeout)
		{
			/* clear SBRMIx40[Software Interrupt] and exit */
			//tmp = 0;
			//SBRMI_WRITE(slv, 0x40, &tmp);
			CLEAR_MASK(u8Apml_RunTime_Ctrl,apml_mbox_wait);
			return apml_mbox_ret_fail;
		}

		return apml_mbox_ret_wait;
	}

	/* Step 8, read msgOut from {SBRMI_x34(MSB):SBRMI_x31(LSB)} */
	if (pMsgOut)
	{
		*pMsgOut = 0;
		SBRMI_READ(slv, OutBndMsg_31_Data0, &tmp);
		*pMsgOut |= (UINT32)tmp;
		SBRMI_READ(slv, OutBndMsg_32_Data1, &tmp);
		*pMsgOut |= (UINT32)tmp << 8;
		SBRMI_READ(slv, OutBndMsg_33_Data2, &tmp);
		*pMsgOut |= (UINT32)tmp << 16;
		SBRMI_READ(slv, OutBndMsg_34_Data3, &tmp);
		*pMsgOut |= (UINT32)tmp << 24;
	}

	/* Step 9, clear SBRMIx40[Software Interrupt] */
	//tmp = 0;
	//SBRMI_WRITE(slv, 0x40, &tmp);
	/* Step 10, BMC must write 1'b1 to SBRMI::Status[SwAlertSts] to clear the ALERT
	 * to initiator (BMC). It is recommended to clear the ALERT upon completion of
	 * the current mailbox command.
	*/
	tmp = SBRMI_02_SWAlertStatus;
	SBRMI_WRITE(slv, SBRMI_02_STATUS, &tmp);
	/* Step 11, read the return code from OutBndMsg_inst7 (SBRMI_x37) */
	SBRMI_READ(slv, OutBndMsg_37_Code, &ret);
	CLEAR_MASK(u8Apml_RunTime_Ctrl,apml_mbox_wait);
	return apml_mbox_ret_ok;
}

// Hook at 5ms loop routine
void apml_mailbox_runtime_service(void)
{
	UINT8 i;
	UINT8 ret;
	UINT8 step;
	UINT8 cmd;
	UINT32 msgIn = 0;

	if (SystemNotS0)
	{
		return;
	}

	if ((u8APML_Counter) || ApuEspiSocInZx())	// 0x13B6
	{
		return;
	}

	if (apml_runtime_service_dly)	// 0x17B6
	{
		apml_runtime_service_dly--;
		return;
	}

	if (IS_MASK_CLEAR(u8Apml_RunTime_Ctrl,apml_chg_lock+apml_thermal_lock))
	{
		if (apml_runtime_pwr_tbl_waitPS)
		{
			apml_runtime_pwr_tbl_currPS = apml_runtime_pwr_tbl_waitPS;
			apml_runtime_pwr_tbl_waitPS = 0;
			apml_runtime_pwr_tbl_cmd_step = GetApmlIndex();
			SET_MASK(u8Apml_RunTime_Ctrl,apml_chg_lock);
			CLEAR_MASK(u8Apml_RunTime_Ctrl,apml_mbox_wait);
		}
	}

	if (IS_MASK_SET(u8Apml_RunTime_Ctrl,apml_chg_lock))
	{
		if (apml_runtime_pwr_tbl_currPS&0x80)	// DC mode start
		{
			/* APML task in DC mode */
			step = (apml_runtime_pwr_tbl_currPS&0x7F)-1;
			i = apml_runtime_pwr_tbl_cmd_step;
			apml_runtime_pwr_tbl_No = 80;
			msgIn = 0;

			if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
			{
				//i=4;	/* for write P3T only */
				apml_runtime_pwr_tbl_cmd_step = i;

				switch (u8PMIC_MPS_Id)
				{
#if (PROJECT_PLATFORM == OMEN_G3V)

				case K_BOARD_ID_G3V : /* G3V */
					cmd = AMD_PWR_TBL_DC_UefiMode_G3V[i].cmd;
					msgIn = 0;
					msgIn = (UINT32)AMD_PWR_TBL_DC_UefiMode_G3V[i].Var[step] * 1000;	// Unit: mW
					break;
#endif

				default : /* G3TP / G3TR / G3TQ */
					cmd = AMD_PWR_TBL_DC_UefiMode[i].cmd;
					msgIn = 0;
					msgIn = (UINT32)AMD_PWR_TBL_DC_UefiMode[i].Var[step] * 1000;	// Unit: mW
					break;
				}

				apml_pwr_table_Index = 0x01;
				apml_power_table_ecram(cmd, msgIn);
			}
			else if ((u8THERMAL_MODE & 0x0F) == quiet_mode)
			{
				cmd = AMD_PWR_TBL_DC_QuietMode[i].cmd;
				msgIn = 0;
				msgIn = (UINT32)AMD_PWR_TBL_DC_QuietMode[i].Var[step] * 1000;	// Unit: mW
				apml_pwr_table_Index = 0x02;
				apml_power_table_ecram(cmd, msgIn);
			}
			else
			{
				if (u8BAT1_Cell == 3)
				{
					if (u8BAT1_RSOC < K_APML_STEP0_CAP)
					{
						switch (u8PMIC_MPS_Id)
						{
						case K_BOARD_ID_G3TP : /* G3TP with NV TSP function*/
							cmd = AMD_PWR_TBL_DC_6CELL_less_40_TSP[i].cmd;
							msgIn = 0;
							msgIn = (UINT32)AMD_PWR_TBL_DC_6CELL_less_40_TSP[i].Var[step] * 1000;	// Unit: mW
							break;

						case K_BOARD_ID_G3TQ : /* G3TQ_G3TR */
							cmd = AMD_PWR_TBL_DC_6CELL_less_40[i].cmd;
							msgIn = 0;
							msgIn = (UINT32)AMD_PWR_TBL_DC_6CELL_less_40[i].Var[step] * 1000;	// Unit: mW
							break;
#if (PROJECT_PLATFORM == OMEN_G3V)

						case K_BOARD_ID_G3V : /* G3V */
							cmd = AMD_PWR_TBL_DC_6CELL_less_40_G3V[i].cmd;
							msgIn = 0;
							msgIn = (UINT32)AMD_PWR_TBL_DC_6CELL_less_40_G3V[i].Var[step] * 1000;	// Unit: mW
							break;
#endif
						}

						apml_runtime_pwr_tbl_No = 60;
						apml_pwr_table_Index = 0x03;
						apml_power_table_ecram(cmd, msgIn);
					}
					else
					{
						switch (u8PMIC_MPS_Id)
						{
						case K_BOARD_ID_G3TP : /* G3TP with NV TSP function*/
							cmd = AMD_PWR_TBL_DC_6CELL_TSP[i].cmd;
							msgIn = 0;
							msgIn = (UINT32)AMD_PWR_TBL_DC_6CELL_TSP[i].Var[step] * 1000;			// Unit: mW
							break;

						case K_BOARD_ID_G3TQ : /* G3TQ_G3TR */
							cmd = AMD_PWR_TBL_DC_6CELL[i].cmd;
							msgIn = 0;
							msgIn = (UINT32)AMD_PWR_TBL_DC_6CELL[i].Var[step] * 1000;			// Unit: mW
							break;
#if (PROJECT_PLATFORM == OMEN_G3V)

						case K_BOARD_ID_G3V : /* G3V */
							cmd = AMD_PWR_TBL_DC_6CELL_G3V[i].cmd;
							msgIn = 0;
							msgIn = (UINT32)AMD_PWR_TBL_DC_6CELL_G3V[i].Var[step] * 1000;			// Unit: mW
							break;
#endif
						}

						apml_pwr_table_Index = 0x04;
						apml_power_table_ecram(cmd, msgIn);
					}
				}
				else
				{
					if (u8BAT1_RSOC < K_APML_STEP0_CAP)
					{
						switch (u8PMIC_MPS_Id)
						{
						case K_BOARD_ID_G3TP : /* G3TP with NV TSP function*/
							cmd = AMD_PWR_TBL_DC_4CELL_less_40_TSP[i].cmd;
							msgIn = 0;
							msgIn = (UINT32)AMD_PWR_TBL_DC_4CELL_less_40_TSP[i].Var[step] * 1000;	// Unit: mW
							break;

						case K_BOARD_ID_G3TQ : /* G3TQ_G3TR with NV TSP function */
							cmd = AMD_PWR_TBL_DC_4CELL_less_40[i].cmd;
							msgIn = 0;
							msgIn = (UINT32)AMD_PWR_TBL_DC_4CELL_less_40[i].Var[step] * 1000;	// Unit: mW
							break;
#if (PROJECT_PLATFORM == OMEN_G3V)

						case K_BOARD_ID_G3V : /* w/o NV TSP function */
							cmd = AMD_PWR_TBL_DC_4CELL_less_40_G3V[i].cmd;
							msgIn = 0;
							msgIn = (UINT32)AMD_PWR_TBL_DC_4CELL_less_40_G3V[i].Var[step] * 1000;	// Unit: mW
							break;
#endif
						}

						apml_runtime_pwr_tbl_No = 60;
						apml_pwr_table_Index = 0x05;
						apml_power_table_ecram(cmd, msgIn);
					}
					else
					{
						switch (u8PMIC_MPS_Id)
						{
						case K_BOARD_ID_G3TP : /* G3TP with NV TSP function*/
							cmd = AMD_PWR_TBL_DC_4CELL_TSP[i].cmd;
							msgIn = 0;
							msgIn = (UINT32)AMD_PWR_TBL_DC_4CELL_TSP[i].Var[step] * 1000;			// Unit: mW
							break;

						case K_BOARD_ID_G3TQ : /* G3TQ_G3TR */
							cmd = AMD_PWR_TBL_DC_4CELL[i].cmd;
							msgIn = 0;
							msgIn = (UINT32)AMD_PWR_TBL_DC_4CELL[i].Var[step] * 1000;			// Unit: mW
							break;
#if (PROJECT_PLATFORM == OMEN_G3V)

						case K_BOARD_ID_G3V : /* G3V */
							cmd = AMD_PWR_TBL_DC_4CELL_G3V[i].cmd;
							msgIn = 0;
							msgIn = (UINT32)AMD_PWR_TBL_DC_4CELL_G3V[i].Var[step] * 1000;			// Unit: mW
							break;
#endif
						}

						apml_pwr_table_Index = 0x06;
						apml_power_table_ecram(cmd, msgIn);
					}
				}
			}

#if (NVIDIA_DB20_SUPPORT)

			switch (cmd)
			{
			case WRITE_SPL_VALUE :
#if (HP_OMEN_OGH)
				if (u8WMI_OGH_SPL != 0)
				{
					msgIn = 0;
					msgIn = (UINT32)u8WMI_OGH_SPL * 1000;	// Unit: mW
					apml_power_table_ecram(cmd, msgIn);
				}
				else
#endif
				{
					if ((u8WMI_NV_SPL != 0) && (u8DPLX == 0))
					{
						msgIn = 0;
						msgIn = (UINT32)u8WMI_NV_SPL * 1000;	// Unit: mW
						apml_power_table_ecram(cmd, msgIn);
					}
				}

				break;

			case WRITE_sPPT_VALUE :
#if (HP_OMEN_OGH)
				if (u8WMI_OGH_sPPT != 0)
				{
					msgIn = 0;
					msgIn = (UINT32)u8WMI_OGH_sPPT * 1000;	// Unit: mW
					apml_power_table_ecram(cmd, msgIn);
				}
				else
#endif
				{
					if ((u8WMI_NV_sPPT != 0) && (u8DPLX == 0))
					{
						msgIn = 0;
						msgIn = (UINT32)u8WMI_NV_sPPT * 1000;	// Unit: mW
						apml_power_table_ecram(cmd, msgIn);
					}
				}

				break;

			case WRITE_fPPT_VALUE :
#if (HP_OMEN_OGH)
				if (u8WMI_OGH_fPPT != 0)
				{
					msgIn = 0;
					msgIn = (UINT32)u8WMI_OGH_fPPT * 1000;	// Unit: mW
					apml_power_table_ecram(cmd, msgIn);
				}
				else
#endif
					if ((u8WMI_NV_fPPT != 0) && (u8DPLX == 0))
					{
						msgIn = 0;
						msgIn = (UINT32)u8WMI_NV_fPPT * 1000;	// Unit: mW
						apml_power_table_ecram(cmd, msgIn);
					}

				break;
			}

#endif	/* end of  (NVIDIA_DB20_SUPPORT) */
			ret = apml_mailbox_service2(AMD_APML_ADDR, cmd, &msgIn, 0, 40);

			if (ret == apml_mbox_ret_ok)	// 0x02 is okay
			{
				i = i+1;

				if (i >=sizeof(AMD_PWR_TBL_DC_QuietMode)/sizeof(AMD_Pwr_table))
				{
					apml_runtime_pwr_tbl_cmd_step = GetApmlIndex();
					CLEAR_MASK(u8Apml_RunTime_Ctrl,apml_chg_lock);
					//apml_runtime_service_dly = 20;
				}
				else
				{
					apml_runtime_pwr_tbl_cmd_step += 1;
				}

				CLEAR_MASK(u8Apml_RunTime_Ctrl,apml_mbox_wait);
			}
			else if (ret == apml_mbox_ret_fail)
			{
				/* retry time is 1 sec */
				apml_runtime_service_dly = 200;
			}
		}		// DC mode end
		else
		{
			/* APML in AC mode start */
			if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE,thermal_factory_mode))
			{
				/* For Factory Mode - CPU Power lock by AMD System Deck
				 * EC not to access SPL/sPPT/fPPT/APU and P3T to keep
				 * CPU Power lock by system deck.
				 */
				step = (apml_runtime_pwr_tbl_currPS&0x7F)-1;
				i = apml_runtime_pwr_tbl_cmd_step;

				if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
				{
					//i=4;		/* for write P3T only */
					apml_runtime_pwr_tbl_cmd_step = i;

					switch (u8PMIC_MPS_Id)
					{
					case K_BOARD_ID_G3TP : /* G3TP with NV TSP function*/
					case K_BOARD_ID_G3TQ : /* G3TQ_G3TR with NV TSP function */
						cmd = AMD_PWR_TBL_AC_UefiMode[i].cmd;
						msgIn = 0;
						msgIn = (UINT32)AMD_PWR_TBL_AC_UefiMode[i].Var[step] * 1000;	// Unit: mW
						break;
#if (PROJECT_PLATFORM == OMEN_G3V)

					case K_BOARD_ID_G3V :
						cmd = AMD_PWR_TBL_AC_UefiMode_G3V[i].cmd;
						msgIn = 0;
						msgIn = (UINT32)AMD_PWR_TBL_AC_UefiMode_G3V[i].Var[step] * 1000;	// Unit: mW
						break;
#endif
					}

					apml_pwr_table_Index = 0x10;
					apml_power_table_ecram(cmd, msgIn);
				}
				else if ((u8THERMAL_MODE & 0x0F) == quiet_mode)
				{
					cmd = AMD_PWR_TBL_AC_QuietMode[i].cmd;
					msgIn = 0;
					msgIn = (UINT32)AMD_PWR_TBL_AC_QuietMode[i].Var[step] * 1000;	// Unit: mW
					apml_pwr_table_Index = 0x20;
					apml_power_table_ecram(cmd, msgIn);
				}
				else if (u8SMART_ADAPTER_STATUS == ADP_WMI_Light)
				{
					switch (u8PMIC_MPS_Id)
					{
					case K_BOARD_ID_G3TP : /* G3TP with NV TSP function*/
						cmd = AMD_PWR_TBL_AC_Light[i].cmd;
						msgIn = 0;
						msgIn = (UINT32)AMD_PWR_TBL_AC_Light[i].Var[step] * 1000;		// Unit: mW
						break;

					case K_BOARD_ID_G3TQ : /* G3TQ_G3TR with NV TSP function */
						if (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PortEnable))
						{
							if ((IS_MASK_SET(asPDDataS[PD_Port1].Status3, Pd_PortEnable)
									|| IS_MASK_SET(asPDDataS[PD_Port2].Status3, Pd_PortEnable)))
							{
								if ((u8SMART_ADAPTER_ID & 0x0F) == ADP_PD_65W)
								{
									cmd = AMD_PWR_TBL_AC_Light_PD_65W[i].cmd;
									msgIn = 0;
									msgIn = (UINT32)AMD_PWR_TBL_AC_Light_PD_65W[i].Var[step] * 1000;		// Unit: mW
								}
								else
								{
									cmd = AMD_PWR_TBL_AC_Light[i].cmd;
									msgIn = 0;
									msgIn = (UINT32)AMD_PWR_TBL_AC_Light[i].Var[step] * 1000;		// Unit: mW
								}
							}
						}
						else
						{
							cmd = AMD_PWR_TBL_AC_Light[i].cmd;
							msgIn = 0;
							msgIn = (UINT32)AMD_PWR_TBL_AC_Light[i].Var[step] * 1000;		// Unit: mW
						}

						break;
#if (PROJECT_PLATFORM == OMEN_G3V)

					case K_BOARD_ID_G3V :
						//						if (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PortEnable))
						//						{
						//							if ((IS_MASK_SET(asPDDataS[PD_Port1].Status3, Pd_PortEnable)
						//									|| IS_MASK_SET(asPDDataS[PD_Port2].Status3, Pd_PortEnable)))
						//							{
						//								if ((u8SMART_ADAPTER_ID & 0x0F) == ADP_PD_65W)
						//								{
						//									cmd = AMD_PWR_TBL_AC_Light_PD_65W_G3V[i].cmd;
						//									msgIn = 0;
						//									msgIn = (UINT32)AMD_PWR_TBL_AC_Light_PD_65W_G3V[i].Var[step] * 1000;		// Unit: mW
						//								}
						//								else
						//								{
						//									cmd = AMD_PWR_TBL_AC_Light_G3V[i].cmd;
						//									msgIn = 0;
						//									msgIn = (UINT32)AMD_PWR_TBL_AC_Light_G3V[i].Var[step] * 1000;		// Unit: mW
						//								}
						//							}
						//						}
						//						else
						//						{
						cmd = AMD_PWR_TBL_AC_Light_G3V[i].cmd;
						msgIn = 0;
						msgIn = (UINT32)AMD_PWR_TBL_AC_Light_G3V[i].Var[step] * 1000;		// Unit: mW
						//						}
						break;
#endif
					}

					apml_pwr_table_Index = 0x40;
					apml_power_table_ecram(cmd, msgIn);
				}
				else
				{
					switch (u8PMIC_MPS_Id)
					{
#if (PROJECT_PLATFORM == OMEN_G3V)

					case K_BOARD_ID_G3V :
						cmd = AMD_PWR_TBL_AC_G3V[i].cmd;
						msgIn = 0;
						msgIn = (UINT32)AMD_PWR_TBL_AC_G3V[i].Var[step] * 1000;				// Unit: mW
						break;
#endif

					case K_BOARD_ID_G3TP : /* G3TP with NV TSP function*/
					default :
						cmd = AMD_PWR_TBL_AC[i].cmd;
						msgIn = 0;
						msgIn = (UINT32)AMD_PWR_TBL_AC[i].Var[step] * 1000;				// Unit: mW
						break;
					}

					apml_pwr_table_Index = 0x50;
					apml_power_table_ecram(cmd, msgIn);
				}

				if (IS_MASK_SET(u8SYSTEM_FLAG1,uma_only_mode))
				{
					cmd = AMD_PWR_TBL_AC_UMA[i].cmd;
					msgIn = 0;
					msgIn = (UINT32)AMD_PWR_TBL_AC_UMA[i].Var[step] * 1000;		// Unit: mW
					apml_pwr_table_Index = 0x40;
					apml_power_table_ecram(cmd, msgIn);
				}

				/*
				 * SPL/sPPT/fPPT control by OGH in AC Mode if OGH write data to ECRAM
				 *
				 * HP BIOS weekly meeting 2026/02/26 (HP Jace) block GN22 DB-AC
				 * feature if no power / thermal requirement to enable it.
				 */
				switch (cmd)
				{
				case WRITE_SPL_VALUE :
#if (HP_OMEN_OGH)
					if ((u8WMI_OGH_SPL != 0) && (u8SMART_ADAPTER_STATUS == ADP_WMI_Regular))
					{
						msgIn = 0;
						msgIn = (UINT32)u8WMI_OGH_SPL * 1000;	// Unit: mW
						apml_power_table_ecram(cmd, msgIn);
					}

					//else
#endif	/* end of (HP_OMEN_OGH) */
					//{
					//	if ((u8WMI_NV_SPL != 0) && (u8DPLX < 2)
					//			&& IS_MASK_CLEAR(u8BIOS_OPTION_MODE,thermal_factory_mode))
					//	{
					//		msgIn = 0;
					//		msgIn = (UINT32)u8WMI_NV_SPL * 1000;	// Unit: mW
					//		apml_power_table_ecram(cmd, msgIn);
					//	}
					//}
					break;

				case WRITE_sPPT_VALUE :
#if (HP_OMEN_OGH)
					if ((u8WMI_OGH_sPPT != 0) && (u8SMART_ADAPTER_STATUS == ADP_WMI_Regular))
					{
						msgIn = 0;
						msgIn = (UINT32)u8WMI_OGH_sPPT * 1000;	// Unit: mW
						apml_power_table_ecram(cmd, msgIn);
					}

					//else
#endif	/* end of (HP_OMEN_OGH) */
					//{
					//	if ((u8WMI_NV_sPPT != 0) && (u8DPLX < 2)
					//			&& IS_MASK_CLEAR(u8BIOS_OPTION_MODE,thermal_factory_mode))
					//	{
					//		msgIn = 0;
					//		msgIn = (UINT32)u8WMI_NV_sPPT * 1000;	// Unit: mW
					//		apml_power_table_ecram(cmd, msgIn);
					//	}
					//}
					break;

				case WRITE_fPPT_VALUE :
#if (HP_OMEN_OGH)
					if ((u8WMI_OGH_fPPT != 0) && (u8SMART_ADAPTER_STATUS == ADP_WMI_Regular))
					{
						if ((u8WMI_OGH_fPPT != 0))
						{
							msgIn = 0;
							msgIn = (UINT32)u8WMI_OGH_fPPT * 1000;	// Unit: mW
							apml_power_table_ecram(cmd, msgIn);
						}
					}

					//else
#endif	/* end of (HP_OMEN_OGH) */
					//{
					//	if ((u8WMI_NV_fPPT != 0) && (u8DPLX < 2)
					//			&& IS_MASK_CLEAR(u8BIOS_OPTION_MODE,thermal_factory_mode))
					//	{
					//		msgIn = 0;
					//		msgIn = (UINT32)u8WMI_NV_fPPT * 1000;	// Unit: mW
					//		apml_power_table_ecram(cmd, msgIn);
					//	}
					//}
					break;

				case WRITE_P3T_VALUE :
					if (IS_MASK_SET(u8SYSTEM_FLAG2,amd_r9_apu)
							&& IS_MASK_CLEAR(u8SYSTEM_FLAG1,uma_only_mode)
							&& (u8SMART_ADAPTER_STATUS == ADP_WMI_Regular))
					{
						msgIn = 0;
						msgIn = (UINT32)(175 * 1000);	// Unit: mW
						apml_power_table_ecram(cmd, msgIn);
					}

					if (IS_MASK_CLEAR(u8Barrel_Status3, Adp_PortEnable)
							&& (IS_MASK_SET(asPDDataS[PD_Port1].Status3, Pd_PortEnable)
								|| IS_MASK_SET(asPDDataS[PD_Port2].Status3, Pd_PortEnable)))
					{
						switch (u8SMART_ADAPTER_ID & 0x0F)
						{
						case ADP_PD_100W :
							msgIn = 0;
							msgIn = (UINT32)(110 * 1000);	// Unit: mW
							apml_power_table_ecram(cmd, msgIn);
							break;

						case ADP_PD_90W :
							msgIn = 0;
							msgIn = (UINT32)(100 * 1000);	// Unit: mW
							apml_power_table_ecram(cmd, msgIn);
							break;

						case ADP_PD_65W :
							msgIn = 0;
							msgIn = (UINT32)(70 * 1000);	// Unit: mW
							apml_power_table_ecram(cmd, msgIn);
							break;
						}
					}

					break;
				}

				ret = apml_mailbox_service2(AMD_APML_ADDR, cmd, &msgIn, 0, 40);

				if (ret == apml_mbox_ret_ok)
				{
					CLEAR_MASK(u8Apml_RunTime_Ctrl, apml_mbox_fail);
					i = i+1;

					if (i >=sizeof(AMD_PWR_TBL_AC)/sizeof(AMD_Pwr_table))
					{
						apml_runtime_pwr_tbl_cmd_step = GetApmlIndex();
						CLEAR_MASK(u8Apml_RunTime_Ctrl,apml_chg_lock);
						//apml_runtime_service_dly = 20;
					}
					else
					{
						apml_runtime_pwr_tbl_cmd_step += 1;
					}

					CLEAR_MASK(u8Apml_RunTime_Ctrl,apml_mbox_wait);
				}
				else if (ret == apml_mbox_ret_fail)
				{
					SET_MASK(u8Apml_RunTime_Ctrl, apml_mbox_fail);	// 0x17B0 BIT4
					apml_runtime_service_dly = 200;
				}
			}
		}	/* AC mode end */

		return;
	}

	if (IS_MASK_CLEAR(u8Apml_RunTime_Ctrl,apml_thermal_lock))
	{
		for (i = 0 ; i < apml_sesorbuf_len ; i++)
		{
			if (apml_runtime_SensorWaitID[i]!=0)
			{
				apml_runtime_SensorID = apml_runtime_SensorWaitID[i];
				apml_runtime_SensorData= apml_runtime_SensorWaitData[i];
				apml_runtime_SensorWaitID[i] = 0;
				apml_runtime_SensorWaitData[i] = 0;
				SET_MASK(u8Apml_RunTime_Ctrl,apml_thermal_lock);
				CLEAR_MASK(u8Apml_RunTime_Ctrl,apml_mbox_wait);
				i = apml_sesorbuf_len;
			}
		}
	}

	if (IS_MASK_SET(u8Apml_RunTime_Ctrl,apml_thermal_lock))
	{
		msgIn |= (UINT32)apml_runtime_SensorData;
		msgIn |= ((UINT32)(apml_runtime_SensorID&0x7F) << 16);
		ret = apml_mailbox_service2(AMD_APML_ADDR, WRITE_STT_SENSOR_VALUE, &msgIn, 0, 40);

		if (ret==apml_mbox_ret_ok)
		{
			apml_runtime_SensorData = 0;
			apml_runtime_SensorID = 0;
			CLEAR_MASK(u8Apml_RunTime_Ctrl,apml_mbox_wait);
			CLEAR_MASK(u8Apml_RunTime_Ctrl,apml_thermal_lock);

			//apml_runtime_service_dly = 20;

			if (apml_runtime_pwr_tbl_waitPS)
			{
				apml_runtime_service_dly = 20;
			}
		}
		else if (ret==apml_mbox_ret_fail)
		{
			CLEAR_MASK(u8Apml_RunTime_Ctrl,apml_mbox_wait);
			CLEAR_MASK(u8Apml_RunTime_Ctrl,apml_thermal_lock);
			apml_runtime_service_dly = 20;
		}

		return;
	}
}

void apml_power_table_ecram(UINT8 cmd, UINT32 msgIn)
{
	switch (cmd)
	{
	case WRITE_SPL_VALUE:		// SPL   (PL1, STAPM,		WMI 20008h-29h(set) Byte1))
		apml_pwr_raw_data_Cmd30_SPL = msgIn;				// 0xAF C8 = 45000 mW = 45W.
		apml_pwr_data_Cmd30_SPL = (UINT8)(msgIn/1000);
		apml_pwr_table_Misc++;
		u16PECI_PL1TDP = (UINT16)(msgIn/1000);		// 0x0571~ 0x0572
		break;

	case WRITE_fPPT_VALUE:		// fPPT, PPT FAST
		apml_pwr_raw_data_Cmd31_fPPT = msgIn;
		apml_pwr_data_Cmd31_fPPT = (UINT8)(msgIn/1000);
		u16fPPT_Watt = (UINT16)(msgIn/1000);
		break;

	case WRITE_sPPT_VALUE:		// sPPT  (PL2, PPT SLOW,	WMI 20008h-29h(set) Byte0)
		apml_pwr_raw_data_Cmd32_sPPT = msgIn;
		apml_pwr_data_Cmd32_sPPT = (UINT8)(msgIn/1000);
		u16PECI_PL2Max = (UINT16)(msgIn/1000);		// 0x056B~ 0x056C
		break;

	case 0x3B:		// APU only
		apml_pwr_raw_data_Cmd3B_APU_Only = msgIn;
		apml_pwr_data_Cmd3B_APU_Only = (UINT8)(msgIn/1000);
		break;

	case WRITE_VRM_VDD_TDC:
		apml_pwr_raw_data_Cmd35_TDC = msgIn;
		apml_pwr_data_Cmd35_TDC = (UINT8)(msgIn/1000);
		break;

	case WRITE_VRM_VDD_EDC:
		apml_pwr_raw_data_Cmd36_EDC = msgIn;
		apml_pwr_data_Cmd36_EDC = (UINT8)(msgIn/1000);
		break;

	case WRITE_P3T_VALUE:
		apml_pwr_raw_data_Cmd3C_P3T=msgIn;
		apml_pwr_data_Cmd3C_P3T=(UINT8)(msgIn/1000);
		u16PECI_Max_PL4 = (UINT16)(msgIn/1000);
		break;

	default:
		break;
	}
}
#ifdef AMD_STT_MIN_LIMIT
/*
 * Dynamic STT Min Limit power setting function
 * The STT Min Limit Power value will dynamic change when gou termperature meet
 * thermal limit and send Q-event to notify BIOs to change STT Min Limit power
 * value.
 */
const AMP_MIN_POWER_LIMIT APU_MPL_Tbl[]=
{
	{68,	45,		62,		45},		/* Default Mode in GN20-S7-B SKU */
	{68,	45,		62,		45},		/* Performance Mode in GN20-S7-B SKU */
	{67,	45,		61,		45},		/* Default Mode in GN20-P0-R SKU */
	{67,	45,		61,		45},		/* Performance Mode in GN20-P0-R SKU */
	{68,	45,		62,		45},		/* Default Mode in GN21-X2/GN21-X4 SKU */
	{68,	45,		62,		45},		/* Performance Mode in GN21-X2/GN21-X4 SKU */
};
/*
 * Base on GPU type and temperature to control (Send Q-event) to BIOS to change
 * APU STT min power limit value.
 */
void AmdSttMinLimit(void)
{
	BYTE u8APU_Min_Power_Index=0;

	if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
	{
		switch (u8THERMAL_MODE & 0x0F)
		{
		case quiet_mode :
			/* Quiet Mode keep default value and no change */
			APU_MPL = K_STT_ML_AC_Q_MODE;
			u8MPL_Event = APU_MPL;
			break;

		case extreme_mode :
		case performance_mode :
		case balance_mode :

			/* System in AC mode */
			if (IS_MASK_SET(u8SYS_MISC1, dgpu_en))
			{
				u8APU_Min_Power_Index = GetStmLimitIndex();

				if (u8APU_Min_Power_Index > 0)
				{
					u8APU_Min_Power_Index --;

					if (IS_MASK_CLEAR(u8SYSTEM_FLAG3,F_APU_MPL))
					{
						if (u8GPU_TEMP > APU_MPL_Tbl[u8APU_Min_Power_Index].u8GPU_HiTemp)
						{
							SET_MASK(u8SYSTEM_FLAG3,F_APU_MPL);
							APU_MPL= APU_MPL_Tbl[u8APU_Min_Power_Index].u8HiPower;
						}
						else
						{
							APU_MPL= APU_MPL_Tbl[u8APU_Min_Power_Index].u8LoPower;
						}
					}
					else
					{
						if (u8GPU_TEMP < APU_MPL_Tbl[u8APU_Min_Power_Index].u8GPU_LoTemp)
						{
							CLEAR_MASK(u8SYSTEM_FLAG3,F_APU_MPL);
							APU_MPL= APU_MPL_Tbl[u8APU_Min_Power_Index].u8LoPower;
						}
					}
				}
			}
			else
			{
				/* GPU OFF */
				CLEAR_MASK(u8SYSTEM_FLAG3,F_APU_MPL);
				APU_MPL= APU_MPL_Tbl[u8APU_Min_Power_Index].u8LoPower;
			}

			if (u8MPL_Event != APU_MPL)
			{
				ECQEvent(Q_AMPL_SPL, SCIMODE_NORMAL);
				u8MPL_Event = APU_MPL;
			}

			break;
		}
	}
	else
	{
		/* DC mode */
		switch (u8THERMAL_MODE & 0x0F)
		{
		case extreme_mode :
		case performance_mode :
			APU_MPL = K_STT_ML_DC_P_MODE;
			u8MPL_Event = APU_MPL;
			break;

		case balance_mode :
			APU_MPL = K_STT_ML_DC_B_MODE;
			u8MPL_Event = APU_MPL;
			break;

		case quiet_mode :
			APU_MPL = K_STT_ML_DC_Q_MODE;
			u8MPL_Event = APU_MPL;
			break;
		}
	}
}
#endif 	/* end of (AMD_STT_MIN_LIMIT) */
#endif	/* end of (AMD_STT_V20) */
#endif /* end of (PLATFORM_ID == AMD_PLATFORM) */