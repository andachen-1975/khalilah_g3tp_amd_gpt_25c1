/*-----------------------------------------------------------------------------
 * TITLE: PD_SmartAdapterTab.h
 *
 * Author : Charles Yu
 *
 * Note :
 *        (1) Refer to HP Smart AC Adapter & System Power Definition for Consumer NB
 *        (2) Some item shall also refer mini spec by individual project requirements
 *---------------------------------------------------------------------------*/
#include "oem_barrel.h"
#include "oem_battery.h"

/**
 ** Note:
 ** Enabling SUPPORT_ADP_xxW is relied on platform demand
**/
#define SUPPORT_ADP_45W		TRUE	// Platform support 45W adapter
#define SUPPORT_ADP_65W		TRUE	// Platform support 65W adapter
#define SUPPORT_ADP_90W		FALSE	// Platform support 90W adapter
#define SUPPORT_ADP_120W	FALSE	// Platform support 120W adapter
#define SUPPORT_ADP_135W	FALSE	// Platform support 135W adapter
#define SUPPORT_ADP_150W	FALSE	// Platform support 150W adapter
#define SUPPORT_ADP_180W	FALSE	// Platform support 180W adapter
#define SUPPORT_ADP_200W	FALSE	// Platform support 200W adapter
#define SUPPORT_ADP_230W    FALSE	// Platform support 230W adapter
#define SUPPORT_ADP_330W	FALSE	// Platform support 330W adapter

#define SATColNum			9	// The Column Number of SmartAdapterTab
const UINT8 SmartAdapterTab[][SATColNum] =
{
	//0        1       	  2           3     	4
	//ID,	WMI_STA,	UpLim,		LoLim  	OCP_Peak
#if (SUPPORT_ADP_45W)
	//====================================
	// 45W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((ADP_BARL_45W << 4) + No_ADP),			ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_45W << 4) + ADP_BARL_45W),		ADP_WMI_Regular,	SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_45W << 4) + ADP_BARL_65W),		ADP_WMI_Regular,	SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak,	SC_AC65_Prochot_L,	SC_AC65_Prochot_H,	SC_AC65_Limit2_L,	SC_AC65_Limit2_H},
	{ ((ADP_BARL_45W << 4) + ADP_BARL_90W),		ADP_WMI_Regular,	SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak,	SC_AC65_Prochot_L,	SC_AC65_Prochot_H,	SC_AC65_Limit2_L,	SC_AC65_Limit2_H},
	{ ((ADP_BARL_45W << 4) + ADP_BARL_120W),	ADP_WMI_Regular,	SC_AC65_UPLIMIT, 	SC_AC65_RELEASE, 	SC_AC65_Peak,	SC_AC65_Prochot_L,	SC_AC65_Prochot_H,	SC_AC65_Limit2_L,	SC_AC65_Limit2_H},
	{ ((ADP_BARL_45W << 4) + ADP_BARL_135W),	ADP_WMI_Regular,	SC_AC65_UPLIMIT, 	SC_AC65_RELEASE, 	SC_AC65_Peak,	SC_AC65_Prochot_L,	SC_AC65_Prochot_H,	SC_AC65_Limit2_L,	SC_AC65_Limit2_H},
	{ ((ADP_BARL_45W << 4) + ADP_BARL_150W),	ADP_WMI_Regular,	SC_AC65_UPLIMIT,	SC_AC65_RELEASE, 	SC_AC65_Peak,	SC_AC65_Prochot_L,	SC_AC65_Prochot_H,	SC_AC65_Limit2_L,	SC_AC65_Limit2_H},
	{ ((ADP_BARL_45W << 4) + ADP_BARL_180W),	ADP_WMI_Regular,	SC_AC65_UPLIMIT,	SC_AC65_RELEASE, 	SC_AC65_Peak,	SC_AC65_Prochot_L,	SC_AC65_Prochot_H,	SC_AC65_Limit2_L,	SC_AC65_Limit2_H},
	{ ((ADP_BARL_45W << 4) + ADP_BARL_200W),	ADP_WMI_Regular,	SC_AC65_UPLIMIT,	SC_AC65_RELEASE, 	SC_AC65_Peak,	SC_AC65_Prochot_L,	SC_AC65_Prochot_H,	SC_AC65_Limit2_L,	SC_AC65_Limit2_H},
	{ ((ADP_BARL_45W << 4) + ADP_BARL_230W),	ADP_WMI_Regular,	SC_AC65_UPLIMIT,	SC_AC65_RELEASE, 	SC_AC65_Peak,	SC_AC65_Prochot_L,	SC_AC65_Prochot_H,	SC_AC65_Limit2_L,	SC_AC65_Limit2_H},
	{ ((ADP_BARL_45W << 4) + ADP_BARL_330W),	ADP_WMI_Regular,	SC_AC65_UPLIMIT, 	SC_AC65_RELEASE, 	SC_AC65_Peak,	SC_AC65_Prochot_L,	SC_AC65_Prochot_H,	SC_AC65_Limit2_L,	SC_AC65_Limit2_H},
	{ ((ADP_BARL_45W << 4) + ADP_BARL_Oths),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_45W << 4) + ADP_BARL_Oths1),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
#endif
#if (SUPPORT_ADP_65W)
	//====================================
	// 65W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((ADP_BARL_65W << 4) + No_ADP),			ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_65W << 4) + ADP_BARL_45W),		ADP_WMI_Light,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_65W << 4) + ADP_BARL_65W),		ADP_WMI_Regular,	SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak,	SC_AC65_Prochot_L,	SC_AC65_Prochot_H,	SC_AC65_Limit2_L,	SC_AC65_Limit2_H},
	{ ((ADP_BARL_65W << 4) + ADP_BARL_90W),		ADP_WMI_Regular,	SC_AC90_UPLIMIT,  	SC_AC90_RELEASE,  	SC_AC90_Peak,	SC_AC90_Prochot_L,	SC_AC90_Prochot_H,	SC_AC90_Limit2_L,	SC_AC90_Limit2_H},
	{ ((ADP_BARL_65W << 4) + ADP_BARL_120W),	ADP_WMI_Regular,	SC_AC90_UPLIMIT, 	SC_AC90_RELEASE, 	SC_AC90_Peak,	SC_AC90_Prochot_L,	SC_AC90_Prochot_H,	SC_AC90_Limit2_L,	SC_AC90_Limit2_H},
	{ ((ADP_BARL_65W << 4) + ADP_BARL_135W),	ADP_WMI_Regular,	SC_AC90_UPLIMIT, 	SC_AC90_RELEASE, 	SC_AC90_Peak,	SC_AC90_Prochot_L,	SC_AC90_Prochot_H,	SC_AC90_Limit2_L,	SC_AC90_Limit2_H},
	{ ((ADP_BARL_65W << 4) + ADP_BARL_150W),	ADP_WMI_Regular,	SC_AC90_UPLIMIT,	SC_AC90_RELEASE, 	SC_AC90_Peak,	SC_AC90_Prochot_L,	SC_AC90_Prochot_H,	SC_AC90_Limit2_L,	SC_AC90_Limit2_H},
	{ ((ADP_BARL_65W << 4) + ADP_BARL_180W),	ADP_WMI_Regular,	SC_AC90_UPLIMIT,	SC_AC90_RELEASE, 	SC_AC90_Peak,	SC_AC90_Prochot_L,	SC_AC90_Prochot_H,	SC_AC90_Limit2_L,	SC_AC90_Limit2_H},
	{ ((ADP_BARL_65W << 4) + ADP_BARL_200W),	ADP_WMI_Regular,	SC_AC90_UPLIMIT,	SC_AC90_RELEASE, 	SC_AC90_Peak,	SC_AC90_Prochot_L,	SC_AC90_Prochot_H,	SC_AC90_Limit2_L,	SC_AC90_Limit2_H},
	{ ((ADP_BARL_65W << 4) + ADP_BARL_230W),	ADP_WMI_Regular,	SC_AC90_UPLIMIT,	SC_AC90_RELEASE, 	SC_AC90_Peak,	SC_AC90_Prochot_L,	SC_AC90_Prochot_H,	SC_AC90_Limit2_L,	SC_AC90_Limit2_H},
	{ ((ADP_BARL_65W << 4) + ADP_BARL_330W),	ADP_WMI_Regular,	SC_AC90_UPLIMIT, 	SC_AC90_RELEASE, 	SC_AC90_Peak,	SC_AC90_Prochot_L,	SC_AC90_Prochot_H,	SC_AC90_Limit2_L,	SC_AC90_Limit2_H},
	{ ((ADP_BARL_65W << 4) + ADP_BARL_Oths),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_65W << 4) + ADP_BARL_Oths1),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
#endif
#if (SUPPORT_ADP_90W)
	//====================================
	// 90W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((ADP_BARL_90W << 4) + No_ADP),			ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_90W << 4) + ADP_BARL_45W),		ADP_WMI_Small,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_90W << 4) + ADP_BARL_65W),		ADP_WMI_Light,		SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak,	SC_AC65_Prochot_L,	SC_AC65_Prochot_H,	SC_AC65_Limit2_L,	SC_AC65_Limit2_H},
	{ ((ADP_BARL_90W << 4) + ADP_BARL_90W),		ADP_WMI_Regular,	SC_AC90_UPLIMIT,  	SC_AC90_RELEASE,  	SC_AC90_Peak,	SC_AC90_Prochot_L,	SC_AC90_Prochot_H,	SC_AC90_Limit2_L,	SC_AC90_Limit2_H},
	{ ((ADP_BARL_90W << 4) + ADP_BARL_120W),	ADP_WMI_Regular,	SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak,	SC_AC120_Prochot_L,	SC_AC120_Prochot_H,	SC_AC120_Limit2_L,	SC_AC120_Limit2_H},
	{ ((ADP_BARL_90W << 4) + ADP_BARL_135W),	ADP_WMI_Regular,	SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak,	SC_AC120_Prochot_L,	SC_AC120_Prochot_H,	SC_AC120_Limit2_L,	SC_AC120_Limit2_H},
	{ ((ADP_BARL_90W << 4) + ADP_BARL_150W),	ADP_WMI_Regular,	SC_AC120_UPLIMIT,	SC_AC120_RELEASE, 	SC_AC120_Peak,	SC_AC120_Prochot_L,	SC_AC120_Prochot_H,	SC_AC120_Limit2_L,	SC_AC120_Limit2_H},
	{ ((ADP_BARL_90W << 4) + ADP_BARL_180W),	ADP_WMI_Regular,	SC_AC120_UPLIMIT,	SC_AC120_RELEASE, 	SC_AC120_Peak,	SC_AC120_Prochot_L,	SC_AC120_Prochot_H,	SC_AC120_Limit2_L,	SC_AC120_Limit2_H},
	{ ((ADP_BARL_90W << 4) + ADP_BARL_200W),	ADP_WMI_Regular,	SC_AC120_UPLIMIT,	SC_AC120_RELEASE, 	SC_AC120_Peak,	SC_AC120_Prochot_L,	SC_AC120_Prochot_H,	SC_AC120_Limit2_L,	SC_AC120_Limit2_H},
	{ ((ADP_BARL_90W << 4) + ADP_BARL_230W),	ADP_WMI_Regular,	SC_AC120_UPLIMIT,	SC_AC120_RELEASE, 	SC_AC120_Peak,	SC_AC120_Prochot_L,	SC_AC120_Prochot_H,	SC_AC120_Limit2_L,	SC_AC120_Limit2_H},
	{ ((ADP_BARL_90W << 4) + ADP_BARL_330W),	ADP_WMI_Regular,	SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak,	SC_AC120_Prochot_L,	SC_AC120_Prochot_H,	SC_AC120_Limit2_L,	SC_AC120_Limit2_H},
	{ ((ADP_BARL_90W << 4) + ADP_BARL_Oths),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_90W << 4) + ADP_BARL_Oths1),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
#endif
#if (SUPPORT_ADP_120W)
	//====================================
	// 90W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((ADP_BARL_120W << 4) + No_ADP),			ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_120W << 4) + ADP_BARL_45W),	ADP_WMI_Small,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_120W << 4) + ADP_BARL_65W),	ADP_WMI_Light,		SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak,	SC_AC65_Prochot_L,	SC_AC65_Prochot_H,	SC_AC65_Limit2_L,	SC_AC65_Limit2_H},
	{ ((ADP_BARL_120W << 4) + ADP_BARL_90W),	ADP_WMI_Light,		SC_AC90_UPLIMIT,  	SC_AC90_RELEASE,  	SC_AC90_Peak,	SC_AC90_Prochot_L,	SC_AC90_Prochot_H,	SC_AC90_Limit2_L,	SC_AC90_Limit2_H},
	{ ((ADP_BARL_120W << 4) + ADP_BARL_120W),	ADP_WMI_Regular,	SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak,	SC_AC120_Prochot_L,	SC_AC120_Prochot_H,	SC_AC120_Limit2_L,	SC_AC120_Limit2_H},
	{ ((ADP_BARL_120W << 4) + ADP_BARL_135W),	ADP_WMI_Regular,	SC_AC135_UPLIMIT, 	SC_AC135_RELEASE, 	SC_AC135_Peak,	SC_AC135_Prochot_L,	SC_AC135_Prochot_H,	SC_AC135_Limit2_L,	SC_AC135_Limit2_H},
	{ ((ADP_BARL_120W << 4) + ADP_BARL_150W),	ADP_WMI_Regular,	SC_AC135_UPLIMIT,	SC_AC135_RELEASE, 	SC_AC135_Peak,	SC_AC135_Prochot_L,	SC_AC135_Prochot_H,	SC_AC135_Limit2_L,	SC_AC135_Limit2_H},
	{ ((ADP_BARL_120W << 4) + ADP_BARL_180W),	ADP_WMI_Regular,	SC_AC135_UPLIMIT,	SC_AC135_RELEASE, 	SC_AC135_Peak,	SC_AC135_Prochot_L,	SC_AC135_Prochot_H,	SC_AC135_Limit2_L,	SC_AC135_Limit2_H},
	{ ((ADP_BARL_120W << 4) + ADP_BARL_200W),	ADP_WMI_Regular,	SC_AC135_UPLIMIT,	SC_AC135_RELEASE, 	SC_AC135_Peak,	SC_AC135_Prochot_L,	SC_AC135_Prochot_H,	SC_AC135_Limit2_L,	SC_AC135_Limit2_H},
	{ ((ADP_BARL_120W << 4) + ADP_BARL_230W),	ADP_WMI_Regular,	SC_AC135_UPLIMIT,	SC_AC135_RELEASE, 	SC_AC135_Peak,	SC_AC135_Prochot_L,	SC_AC135_Prochot_H,	SC_AC135_Limit2_L,	SC_AC135_Limit2_H},
	{ ((ADP_BARL_120W << 4) + ADP_BARL_330W),	ADP_WMI_Regular,	SC_AC135_UPLIMIT, 	SC_AC135_RELEASE, 	SC_AC135_Peak,	SC_AC135_Prochot_L,	SC_AC135_Prochot_H,	SC_AC135_Limit2_L,	SC_AC135_Limit2_H},
	{ ((ADP_BARL_120W << 4) + ADP_BARL_Oths),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_120W << 4) + ADP_BARL_Oths1),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
#endif
#if (SUPPORT_ADP_135W)
	//====================================
	// 90W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((ADP_BARL_135W << 4) + No_ADP),			ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_135W << 4) + ADP_BARL_45W),	ADP_WMI_Small,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_135W << 4) + ADP_BARL_65W),	ADP_WMI_Light,		SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak,	SC_AC65_Prochot_L,	SC_AC65_Prochot_H,	SC_AC65_Limit2_L,	SC_AC65_Limit2_H},
	{ ((ADP_BARL_135W << 4) + ADP_BARL_90W),	ADP_WMI_Light,		SC_AC90_UPLIMIT,  	SC_AC90_RELEASE,  	SC_AC90_Peak,	SC_AC90_Prochot_L,	SC_AC90_Prochot_H,	SC_AC90_Limit2_L,	SC_AC90_Limit2_H},
	{ ((ADP_BARL_135W << 4) + ADP_BARL_120W),	ADP_WMI_Light,		SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak,	SC_AC120_Prochot_L,	SC_AC120_Prochot_H,	SC_AC120_Limit2_L,	SC_AC120_Limit2_H},
	{ ((ADP_BARL_135W << 4) + ADP_BARL_135W),	ADP_WMI_Regular,	SC_AC135_UPLIMIT, 	SC_AC135_RELEASE, 	SC_AC135_Peak,	SC_AC135_Prochot_L,	SC_AC135_Prochot_H,	SC_AC135_Limit2_L,	SC_AC135_Limit2_H},
	{ ((ADP_BARL_135W << 4) + ADP_BARL_150W),	ADP_WMI_Regular,	SC_AC150_UPLIMIT,	SC_AC150_RELEASE, 	SC_AC150_Peak,	SC_AC150_Prochot_L,	SC_AC150_Prochot_H,	SC_AC150_Limit2_L,	SC_AC150_Limit2_H},
	{ ((ADP_BARL_135W << 4) + ADP_BARL_180W),	ADP_WMI_Regular,	SC_AC150_UPLIMIT,	SC_AC150_RELEASE, 	SC_AC150_Peak,	SC_AC150_Prochot_L,	SC_AC150_Prochot_H,	SC_AC150_Limit2_L,	SC_AC150_Limit2_H},
	{ ((ADP_BARL_135W << 4) + ADP_BARL_200W),	ADP_WMI_Regular,	SC_AC150_UPLIMIT,	SC_AC150_RELEASE, 	SC_AC150_Peak,	SC_AC150_Prochot_L,	SC_AC150_Prochot_H,	SC_AC150_Limit2_L,	SC_AC150_Limit2_H},
	{ ((ADP_BARL_135W << 4) + ADP_BARL_230W),	ADP_WMI_Regular,	SC_AC150_UPLIMIT,	SC_AC150_RELEASE, 	SC_AC150_Peak,	SC_AC150_Prochot_L,	SC_AC150_Prochot_H,	SC_AC150_Limit2_L,	SC_AC150_Limit2_H},
	{ ((ADP_BARL_135W << 4) + ADP_BARL_330W),	ADP_WMI_Regular,	SC_AC150_UPLIMIT, 	SC_AC150_RELEASE, 	SC_AC150_Peak,	SC_AC150_Prochot_L,	SC_AC150_Prochot_H,	SC_AC150_Limit2_L,	SC_AC150_Limit2_H},
	{ ((ADP_BARL_135W << 4) + ADP_BARL_Oths),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_135W << 4) + ADP_BARL_Oths1),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
#endif
#if (SUPPORT_ADP_150W)
	//====================================
	// 150W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((ADP_BARL_150W << 4) + No_ADP),			ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_150W << 4) + ADP_BARL_45W),	ADP_WMI_Small,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_150W << 4) + ADP_BARL_65W),	ADP_WMI_Light,		SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak,	SC_AC65_Prochot_L,	SC_AC65_Prochot_H,	SC_AC65_Limit2_L,	SC_AC65_Limit2_H},
	{ ((ADP_BARL_150W << 4) + ADP_BARL_90W),	ADP_WMI_Light,		SC_AC90_UPLIMIT,  	SC_AC90_RELEASE,  	SC_AC90_Peak,	SC_AC90_Prochot_L,	SC_AC90_Prochot_H,	SC_AC90_Limit2_L,	SC_AC90_Limit2_H},
	{ ((ADP_BARL_150W << 4) + ADP_BARL_120W),	ADP_WMI_Light,		SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak,	SC_AC120_Prochot_L,	SC_AC120_Prochot_H,	SC_AC120_Limit2_L,	SC_AC120_Limit2_H},
	{ ((ADP_BARL_150W << 4) + ADP_BARL_135W),	ADP_WMI_Light,		SC_AC135_UPLIMIT, 	SC_AC135_RELEASE, 	SC_AC135_Peak,	SC_AC135_Prochot_L,	SC_AC135_Prochot_H,	SC_AC135_Limit2_L,	SC_AC135_Limit2_H},
	{ ((ADP_BARL_150W << 4) + ADP_BARL_150W),	ADP_WMI_Regular,	SC_AC150_UPLIMIT,	SC_AC150_RELEASE, 	SC_AC150_Peak,	SC_AC150_Prochot_L,	SC_AC150_Prochot_H,	SC_AC150_Limit2_L,	SC_AC150_Limit2_H},
	{ ((ADP_BARL_150W << 4) + ADP_BARL_180W),	ADP_WMI_Regular,	SC_AC180_UPLIMIT,	SC_AC180_RELEASE, 	SC_AC180_Peak,	SC_AC180_Prochot_L,	SC_AC180_Prochot_H,	SC_AC180_Limit2_L,	SC_AC180_Limit2_H},
	{ ((ADP_BARL_150W << 4) + ADP_BARL_200W),	ADP_WMI_Regular,	SC_AC180_UPLIMIT,	SC_AC180_RELEASE, 	SC_AC180_Peak,	SC_AC180_Prochot_L,	SC_AC180_Prochot_H,	SC_AC180_Limit2_L,	SC_AC180_Limit2_H},
	{ ((ADP_BARL_150W << 4) + ADP_BARL_230W),	ADP_WMI_Regular,	SC_AC180_UPLIMIT,	SC_AC180_RELEASE, 	SC_AC180_Peak,	SC_AC180_Prochot_L,	SC_AC180_Prochot_H,	SC_AC180_Limit2_L,	SC_AC180_Limit2_H},
	{ ((ADP_BARL_150W << 4) + ADP_BARL_330W),	ADP_WMI_Regular,	SC_AC180_UPLIMIT, 	SC_AC180_RELEASE, 	SC_AC180_Peak,	SC_AC180_Prochot_L,	SC_AC180_Prochot_H,	SC_AC180_Limit2_L,	SC_AC180_Limit2_H},
	{ ((ADP_BARL_150W << 4) + ADP_BARL_Oths),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_150W << 4) + ADP_BARL_Oths1),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
#endif
#if (SUPPORT_ADP_180W)
	//====================================
	// 90W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((ADP_BARL_180W << 4) + No_ADP),			ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_180W << 4) + ADP_BARL_45W),	ADP_WMI_Small,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_180W << 4) + ADP_BARL_65W),	ADP_WMI_Small,		SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak,	SC_AC65_Prochot_L,	SC_AC65_Prochot_H,	SC_AC65_Limit2_L,	SC_AC65_Limit2_H},
	{ ((ADP_BARL_180W << 4) + ADP_BARL_90W),	ADP_WMI_Light,		SC_AC90_UPLIMIT,  	SC_AC90_RELEASE,  	SC_AC90_Peak,	SC_AC90_Prochot_L,	SC_AC90_Prochot_H,	SC_AC90_Limit2_L,	SC_AC90_Limit2_H},
	{ ((ADP_BARL_180W << 4) + ADP_BARL_120W),	ADP_WMI_Light,		SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak,	SC_AC120_Prochot_L,	SC_AC120_Prochot_H,	SC_AC120_Limit2_L,	SC_AC120_Limit2_H},
	{ ((ADP_BARL_180W << 4) + ADP_BARL_135W),	ADP_WMI_Light,		SC_AC135_UPLIMIT, 	SC_AC135_RELEASE, 	SC_AC135_Peak,	SC_AC135_Prochot_L,	SC_AC135_Prochot_H,	SC_AC135_Limit2_L,	SC_AC135_Limit2_H},
	{ ((ADP_BARL_180W << 4) + ADP_BARL_150W),	ADP_WMI_Light,		SC_AC150_UPLIMIT,	SC_AC150_RELEASE, 	SC_AC150_Peak,	SC_AC150_Prochot_L,	SC_AC150_Prochot_H,	SC_AC150_Limit2_L,	SC_AC150_Limit2_H},
	{ ((ADP_BARL_180W << 4) + ADP_BARL_180W),	ADP_WMI_Regular,	SC_AC180_UPLIMIT,	SC_AC180_RELEASE, 	SC_AC180_Peak,	SC_AC180_Prochot_L,	SC_AC180_Prochot_H,	SC_AC180_Limit2_L,	SC_AC180_Limit2_H},
	{ ((ADP_BARL_180W << 4) + ADP_BARL_200W),	ADP_WMI_Regular,	SC_AC200_UPLIMIT,	SC_AC200_RELEASE, 	SC_AC200_Peak,	SC_AC200_Prochot_L,	SC_AC200_Prochot_H,	SC_AC200_Limit2_L,	SC_AC200_Limit2_H},
	{ ((ADP_BARL_180W << 4) + ADP_BARL_230W),	ADP_WMI_Regular,	SC_AC200_UPLIMIT,	SC_AC200_RELEASE, 	SC_AC200_Peak,	SC_AC200_Prochot_L,	SC_AC200_Prochot_H,	SC_AC200_Limit2_L,	SC_AC200_Limit2_H},
	{ ((ADP_BARL_180W << 4) + ADP_BARL_330W),	ADP_WMI_Regular,	SC_AC200_UPLIMIT, 	SC_AC200_RELEASE, 	SC_AC200_Peak,	SC_AC200_Prochot_L,	SC_AC200_Prochot_H,	SC_AC200_Limit2_L,	SC_AC200_Limit2_H},
	{ ((ADP_BARL_180W << 4) + ADP_BARL_Oths),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_180W << 4) + ADP_BARL_Oths1),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
#endif
#if (SUPPORT_ADP_200W)
	//====================================
	// 200W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((ADP_BARL_200W << 4) + No_ADP),			ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_200W << 4) + ADP_BARL_45W),	ADP_WMI_Small,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_200W << 4) + ADP_BARL_65W),	ADP_WMI_Small,		SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak,	SC_AC65_Prochot_L,	SC_AC65_Prochot_H,	SC_AC65_Limit2_L,	SC_AC65_Limit2_H},
	{ ((ADP_BARL_200W << 4) + ADP_BARL_90W),	ADP_WMI_Small,		SC_AC90_UPLIMIT,  	SC_AC90_RELEASE,  	SC_AC90_Peak,	SC_AC90_Prochot_L,	SC_AC90_Prochot_H,	SC_AC90_Limit2_L,	SC_AC90_Limit2_H},
	{ ((ADP_BARL_200W << 4) + ADP_BARL_120W),	ADP_WMI_Light,		SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak,	SC_AC120_Prochot_L,	SC_AC120_Prochot_H,	SC_AC120_Limit2_L,	SC_AC120_Limit2_H},
	{ ((ADP_BARL_200W << 4) + ADP_BARL_135W),	ADP_WMI_Light,		SC_AC135_UPLIMIT, 	SC_AC135_RELEASE, 	SC_AC135_Peak,	SC_AC135_Prochot_L,	SC_AC135_Prochot_H,	SC_AC135_Limit2_L,	SC_AC135_Limit2_H},
	{ ((ADP_BARL_200W << 4) + ADP_BARL_150W),	ADP_WMI_Light,		SC_AC150_UPLIMIT,	SC_AC150_RELEASE, 	SC_AC150_Peak,	SC_AC150_Prochot_L,	SC_AC150_Prochot_H,	SC_AC150_Limit2_L,	SC_AC150_Limit2_H},
	{ ((ADP_BARL_200W << 4) + ADP_BARL_180W),	ADP_WMI_Light,		SC_AC180_UPLIMIT,	SC_AC180_RELEASE, 	SC_AC180_Peak,	SC_AC180_Prochot_L,	SC_AC180_Prochot_H,	SC_AC180_Limit2_L,	SC_AC180_Limit2_H},
	{ ((ADP_BARL_200W << 4) + ADP_BARL_200W),	ADP_WMI_Regular,	SC_AC200_UPLIMIT,	SC_AC200_RELEASE, 	SC_AC200_Peak,	SC_AC200_Prochot_L,	SC_AC200_Prochot_H,	SC_AC200_Limit2_L,	SC_AC200_Limit2_H},
	{ ((ADP_BARL_200W << 4) + ADP_BARL_230W),	ADP_WMI_Regular,	SC_AC230_UPLIMIT,	SC_AC230_RELEASE, 	SC_AC230_Peak,	SC_AC230_Prochot_L,	SC_AC230_Prochot_H,	SC_AC230_Limit2_L,	SC_AC230_Limit2_H},
	{ ((ADP_BARL_200W << 4) + ADP_BARL_330W),	ADP_WMI_Regular,	SC_AC230_UPLIMIT, 	SC_AC230_RELEASE, 	SC_AC230_Peak,	SC_AC230_Prochot_L,	SC_AC230_Prochot_H,	SC_AC230_Limit2_L,	SC_AC230_Limit2_H},
	{ ((ADP_BARL_200W << 4) + ADP_BARL_Oths),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_90W << 4) + ADP_BARL_Oths1),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
#endif
#if (SUPPORT_ADP_230W)
	//====================================
	// 230W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((ADP_BARL_230W << 4) + No_ADP),			ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_230W << 4) + ADP_BARL_45W),	ADP_WMI_Small,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_230W << 4) + ADP_BARL_65W),	ADP_WMI_Small,		SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak,	SC_AC65_Prochot_L,	SC_AC65_Prochot_H,	SC_AC65_Limit2_L,	SC_AC65_Limit2_H},
	{ ((ADP_BARL_230W << 4) + ADP_BARL_90W),	ADP_WMI_Small,		SC_AC90_UPLIMIT,  	SC_AC90_RELEASE,  	SC_AC90_Peak,	SC_AC90_Prochot_L,	SC_AC90_Prochot_H,	SC_AC90_Limit2_L,	SC_AC90_Limit2_H},
	{ ((ADP_BARL_230W << 4) + ADP_BARL_120W),	ADP_WMI_Small,		SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak,	SC_AC120_Prochot_L,	SC_AC120_Prochot_H,	SC_AC120_Limit2_L,	SC_AC120_Limit2_H},
	{ ((ADP_BARL_230W << 4) + ADP_BARL_135W),	ADP_WMI_Light,		SC_AC135_UPLIMIT, 	SC_AC135_RELEASE, 	SC_AC135_Peak,	SC_AC135_Prochot_L,	SC_AC135_Prochot_H,	SC_AC135_Limit2_L,	SC_AC135_Limit2_H},
	{ ((ADP_BARL_230W << 4) + ADP_BARL_150W),	ADP_WMI_Light,		SC_AC150_UPLIMIT,	SC_AC150_RELEASE, 	SC_AC150_Peak,	SC_AC150_Prochot_L,	SC_AC150_Prochot_H,	SC_AC150_Limit2_L,	SC_AC150_Limit2_H},
	{ ((ADP_BARL_230W << 4) + ADP_BARL_180W),	ADP_WMI_Light,		SC_AC180_UPLIMIT,	SC_AC180_RELEASE, 	SC_AC180_Peak,	SC_AC180_Prochot_L,	SC_AC180_Prochot_H,	SC_AC180_Limit2_L,	SC_AC180_Limit2_H},
	{ ((ADP_BARL_230W << 4) + ADP_BARL_200W),	ADP_WMI_Light,		SC_AC200_UPLIMIT,	SC_AC200_RELEASE, 	SC_AC200_Peak,	SC_AC200_Prochot_L,	SC_AC200_Prochot_H,	SC_AC200_Limit2_L,	SC_AC200_Limit2_H},
	{ ((ADP_BARL_230W << 4) + ADP_BARL_230W),	ADP_WMI_Regular,	SC_AC230_UPLIMIT,	SC_AC230_RELEASE, 	SC_AC230_Peak,	SC_AC230_Prochot_L,	SC_AC230_Prochot_H,	SC_AC230_Limit2_L,	SC_AC230_Limit2_H},
	{ ((ADP_BARL_230W << 4) + ADP_BARL_330W),	ADP_WMI_Regular,	SC_AC330_UPLIMIT, 	SC_AC330_RELEASE, 	SC_AC330_Peak,	SC_AC330_Prochot_L,	SC_AC330_Prochot_H,	SC_AC330_Limit2_L,	SC_AC330_Limit2_H},
	{ ((ADP_BARL_230W << 4) + ADP_BARL_Oths),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_230W << 4) + ADP_BARL_Oths1),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
#endif
#if (SUPPORT_ADP_330W)
	//====================================
	// 330W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((ADP_BARL_330W << 4) + No_ADP),			ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_330W << 4) + ADP_BARL_45W),	ADP_WMI_Small,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_330W << 4) + ADP_BARL_65W),	ADP_WMI_Small,		SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak,	SC_AC65_Prochot_L,	SC_AC65_Prochot_H,	SC_AC65_Limit2_L,	SC_AC65_Limit2_H},
	{ ((ADP_BARL_330W << 4) + ADP_BARL_90W),	ADP_WMI_Small,		SC_AC90_UPLIMIT,  	SC_AC90_RELEASE,  	SC_AC90_Peak,	SC_AC90_Prochot_L,	SC_AC90_Prochot_H,	SC_AC90_Limit2_L,	SC_AC90_Limit2_H},
	{ ((ADP_BARL_330W << 4) + ADP_BARL_120W),	ADP_WMI_Small,		SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak,	SC_AC120_Prochot_L,	SC_AC120_Prochot_H,	SC_AC120_Limit2_L,	SC_AC120_Limit2_H},
	{ ((ADP_BARL_330W << 4) + ADP_BARL_135W),	ADP_WMI_Small,		SC_AC135_UPLIMIT, 	SC_AC135_RELEASE, 	SC_AC135_Peak,	SC_AC135_Prochot_L,	SC_AC135_Prochot_H,	SC_AC135_Limit2_L,	SC_AC135_Limit2_H},
	{ ((ADP_BARL_330W << 4) + ADP_BARL_150W),	ADP_WMI_Small,		SC_AC150_UPLIMIT,	SC_AC150_RELEASE, 	SC_AC150_Peak,	SC_AC150_Prochot_L,	SC_AC150_Prochot_H,	SC_AC150_Limit2_L,	SC_AC150_Limit2_H},
	{ ((ADP_BARL_330W << 4) + ADP_BARL_180W),	ADP_WMI_Small,		SC_AC180_UPLIMIT,	SC_AC180_RELEASE, 	SC_AC180_Peak,	SC_AC180_Prochot_L,	SC_AC180_Prochot_H,	SC_AC180_Limit2_L,	SC_AC180_Limit2_H},
	{ ((ADP_BARL_330W << 4) + ADP_BARL_200W),	ADP_WMI_Small,		SC_AC200_UPLIMIT,	SC_AC200_RELEASE, 	SC_AC200_Peak,	SC_AC200_Prochot_L,	SC_AC200_Prochot_H,	SC_AC200_Limit2_L,	SC_AC200_Limit2_H},
	{ ((ADP_BARL_330W << 4) + ADP_BARL_230W),	ADP_WMI_Small,		SC_AC230_UPLIMIT,	SC_AC230_RELEASE, 	SC_AC230_Peak,	SC_AC230_Prochot_L,	SC_AC230_Prochot_H,	SC_AC230_Limit2_L,	SC_AC230_Limit2_H},
	{ ((ADP_BARL_330W << 4) + ADP_BARL_330W),	ADP_WMI_Regular,	SC_AC330_UPLIMIT, 	SC_AC330_RELEASE, 	SC_AC330_Peak,	SC_AC330_Prochot_L,	SC_AC330_Prochot_H,	SC_AC330_Limit2_L,	SC_AC330_Limit2_H},
	{ ((ADP_BARL_330W << 4) + ADP_BARL_Oths),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
	{ ((ADP_BARL_330W << 4) + ADP_BARL_Oths1),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak,	SC_AC45_Prochot_L,	SC_AC45_Prochot_H,	SC_AC45_Limit2_L,	SC_AC45_Limit2_H},
#endif
	//====================================
	{ 0xFF, ADP_WMI_Unknow, SC_AC45_UPLIMIT, SC_AC45_RELEASE, SC_AC45_Peak},
};


