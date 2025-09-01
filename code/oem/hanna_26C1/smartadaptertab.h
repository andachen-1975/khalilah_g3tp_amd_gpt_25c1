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
	{ ((System_45W << 4) + No_ADP),				ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak 	},
	{ ((System_45W << 4) + ADP_BARL_45W),		ADP_WMI_Regular,	SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak 	},
	{ ((System_45W << 4) + ADP_BARL_65W),		ADP_WMI_Regular,	SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak 	},
	{ ((System_45W << 4) + ADP_BARL_90W),		ADP_WMI_Regular,	SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak 	},
	{ ((System_45W << 4) + ADP_BARL_120W),		ADP_WMI_Regular,	SC_AC65_UPLIMIT, 	SC_AC65_RELEASE, 	SC_AC65_Peak 	},
	{ ((System_45W << 4) + ADP_BARL_135W),		ADP_WMI_Regular,	SC_AC65_UPLIMIT, 	SC_AC65_RELEASE, 	SC_AC65_Peak 	},
	{ ((System_45W << 4) + ADP_BARL_150W),		ADP_WMI_Regular,	SC_AC65_UPLIMIT,	SC_AC65_RELEASE, 	SC_AC65_Peak 	},
	{ ((System_45W << 4) + ADP_BARL_180W),		ADP_WMI_Regular,	SC_AC65_UPLIMIT,	SC_AC65_RELEASE, 	SC_AC65_Peak 	},
	{ ((System_45W << 4) + ADP_BARL_200W),		ADP_WMI_Regular,	SC_AC65_UPLIMIT,	SC_AC65_RELEASE, 	SC_AC65_Peak 	},
	{ ((System_45W << 4) + ADP_BARL_230W),		ADP_WMI_Regular,	SC_AC65_UPLIMIT,	SC_AC65_RELEASE, 	SC_AC65_Peak 	},
	{ ((System_45W << 4) + ADP_BARL_280W),		ADP_WMI_Regular,	SC_AC65_UPLIMIT,	SC_AC65_RELEASE,	SC_AC65_Peak	},
	{ ((System_45W << 4) + ADP_BARL_330W),		ADP_WMI_Regular,	SC_AC65_UPLIMIT, 	SC_AC65_RELEASE, 	SC_AC65_Peak 	},
	{ ((System_45W << 4) + ADP_BARL_Oths),		ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak 	},
	{ ((System_45W << 4) + ADP_BARL_Oths1),		ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak 	},
#endif
#if (SUPPORT_ADP_65W)
	//====================================
	// 65W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((System_65W << 4) + No_ADP),				ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_65W << 4) + ADP_BARL_45W),		ADP_WMI_Light,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_65W << 4) + ADP_BARL_65W),		ADP_WMI_Regular,	SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak	},
	{ ((System_65W << 4) + ADP_BARL_90W),		ADP_WMI_Regular,	SC_AC90_UPLIMIT,  	SC_AC90_RELEASE,  	SC_AC90_Peak	},
	{ ((System_65W << 4) + ADP_BARL_120W),		ADP_WMI_Regular,	SC_AC90_UPLIMIT, 	SC_AC90_RELEASE, 	SC_AC90_Peak	},
	{ ((System_65W << 4) + ADP_BARL_135W),		ADP_WMI_Regular,	SC_AC90_UPLIMIT, 	SC_AC90_RELEASE, 	SC_AC90_Peak	},
	{ ((System_65W << 4) + ADP_BARL_150W),		ADP_WMI_Regular,	SC_AC90_UPLIMIT,	SC_AC90_RELEASE, 	SC_AC90_Peak	},
	{ ((System_65W << 4) + ADP_BARL_180W),		ADP_WMI_Regular,	SC_AC90_UPLIMIT,	SC_AC90_RELEASE, 	SC_AC90_Peak	},
	{ ((System_65W << 4) + ADP_BARL_200W),		ADP_WMI_Regular,	SC_AC90_UPLIMIT,	SC_AC90_RELEASE, 	SC_AC90_Peak	},
	{ ((System_65W << 4) + ADP_BARL_230W),		ADP_WMI_Regular,	SC_AC90_UPLIMIT,	SC_AC90_RELEASE, 	SC_AC90_Peak	},
	{ ((System_65W << 4) + ADP_BARL_280W),		ADP_WMI_Regular,	SC_AC90_UPLIMIT,	SC_AC90_RELEASE,	SC_AC90_Peak	},
	{ ((System_65W << 4) + ADP_BARL_330W),		ADP_WMI_Regular,	SC_AC90_UPLIMIT, 	SC_AC90_RELEASE, 	SC_AC90_Peak	},
	{ ((System_65W << 4) + ADP_BARL_Oths),		ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_65W << 4) + ADP_BARL_Oths1),		ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
#endif
#if (SUPPORT_ADP_90W)
	//====================================
	// 90W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((System_90W << 4) + No_ADP),				ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_90W << 4) + ADP_BARL_45W),		ADP_WMI_Small,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_90W << 4) + ADP_BARL_65W),		ADP_WMI_Light,		SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak	},
	{ ((System_90W << 4) + ADP_BARL_90W),		ADP_WMI_Regular,	SC_AC90_UPLIMIT,  	SC_AC90_RELEASE,  	SC_AC90_Peak	},
	{ ((System_90W << 4) + ADP_BARL_120W),		ADP_WMI_Regular,	SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak	},
	{ ((System_90W << 4) + ADP_BARL_135W),		ADP_WMI_Regular,	SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak	},
	{ ((System_90W << 4) + ADP_BARL_150W),		ADP_WMI_Regular,	SC_AC120_UPLIMIT,	SC_AC120_RELEASE, 	SC_AC120_Peak	},
	{ ((System_90W << 4) + ADP_BARL_180W),		ADP_WMI_Regular,	SC_AC120_UPLIMIT,	SC_AC120_RELEASE, 	SC_AC120_Peak	},
	{ ((System_90W << 4) + ADP_BARL_200W),		ADP_WMI_Regular,	SC_AC120_UPLIMIT,	SC_AC120_RELEASE, 	SC_AC120_Peak	},
	{ ((System_90W << 4) + ADP_BARL_230W),		ADP_WMI_Regular,	SC_AC120_UPLIMIT,	SC_AC120_RELEASE, 	SC_AC120_Peak	},
	{ ((System_90W << 4) + ADP_BARL_280W),		ADP_WMI_Regular,	SC_AC120_UPLIMIT,	SC_AC120_RELEASE,	SC_AC120_Peak	},
	{ ((System_90W << 4) + ADP_BARL_330W),		ADP_WMI_Regular,	SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak	},
	{ ((System_90W << 4) + ADP_BARL_Oths),		ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_90W << 4) + ADP_BARL_Oths1),		ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
#endif
#if (SUPPORT_ADP_120W)
	//====================================
	// 90W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((System_120W << 4) + No_ADP),			ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_120W << 4) + ADP_BARL_45W),		ADP_WMI_Small,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_120W << 4) + ADP_BARL_65W),		ADP_WMI_Light,		SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak	},
	{ ((System_120W << 4) + ADP_BARL_90W),		ADP_WMI_Light,		SC_AC90_UPLIMIT,  	SC_AC90_RELEASE,  	SC_AC90_Peak	},
	{ ((System_120W << 4) + ADP_BARL_120W),		ADP_WMI_Regular,	SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak	},
	{ ((System_120W << 4) + ADP_BARL_135W),		ADP_WMI_Regular,	SC_AC135_UPLIMIT, 	SC_AC135_RELEASE, 	SC_AC135_Peak	},
	{ ((System_120W << 4) + ADP_BARL_150W),		ADP_WMI_Regular,	SC_AC135_UPLIMIT,	SC_AC135_RELEASE, 	SC_AC135_Peak	},
	{ ((System_120W << 4) + ADP_BARL_180W),		ADP_WMI_Regular,	SC_AC135_UPLIMIT,	SC_AC135_RELEASE, 	SC_AC135_Peak	},
	{ ((System_120W << 4) + ADP_BARL_200W),		ADP_WMI_Regular,	SC_AC135_UPLIMIT,	SC_AC135_RELEASE, 	SC_AC135_Peak	},
	{ ((System_120W << 4) + ADP_BARL_230W),		ADP_WMI_Regular,	SC_AC135_UPLIMIT,	SC_AC135_RELEASE, 	SC_AC135_Peak	},
	{ ((System_120W << 4) + ADP_BARL_280W),		ADP_WMI_Regular,	SC_AC135_UPLIMIT,	SC_AC135_RELEASE,	SC_AC135_Peak	},
	{ ((System_120W << 4) + ADP_BARL_330W),		ADP_WMI_Regular,	SC_AC135_UPLIMIT, 	SC_AC135_RELEASE, 	SC_AC135_Peak	},
	{ ((System_120W << 4) + ADP_BARL_Oths),		ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_120W << 4) + ADP_BARL_Oths1),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
#endif
#if (SUPPORT_ADP_135W)
	//====================================
	// 90W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((System_135W << 4) + No_ADP),			ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_135W << 4) + ADP_BARL_45W),		ADP_WMI_Small,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_135W << 4) + ADP_BARL_65W),		ADP_WMI_Light,		SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak	},
	{ ((System_135W << 4) + ADP_BARL_90W),		ADP_WMI_Light,		SC_AC90_UPLIMIT,  	SC_AC90_RELEASE,  	SC_AC90_Peak	},
	{ ((System_135W << 4) + ADP_BARL_120W),		ADP_WMI_Light,		SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak	},
	{ ((System_135W << 4) + ADP_BARL_135W),		ADP_WMI_Regular,	SC_AC135_UPLIMIT, 	SC_AC135_RELEASE, 	SC_AC135_Peak	},
	{ ((System_135W << 4) + ADP_BARL_150W),		ADP_WMI_Regular,	SC_AC150_UPLIMIT,	SC_AC150_RELEASE, 	SC_AC150_Peak	},
	{ ((System_135W << 4) + ADP_BARL_180W),		ADP_WMI_Regular,	SC_AC150_UPLIMIT,	SC_AC150_RELEASE, 	SC_AC150_Peak	},
	{ ((System_135W << 4) + ADP_BARL_200W),		ADP_WMI_Regular,	SC_AC150_UPLIMIT,	SC_AC150_RELEASE, 	SC_AC150_Peak	},
	{ ((System_135W << 4) + ADP_BARL_230W),		ADP_WMI_Regular,	SC_AC150_UPLIMIT,	SC_AC150_RELEASE, 	SC_AC150_Peak	},
	{ ((System_135W << 4) + ADP_BARL_280W),		ADP_WMI_Regular,	SC_AC150_UPLIMIT,	SC_AC150_RELEASE,	SC_AC150_Peak	},
	{ ((System_135W << 4) + ADP_BARL_330W),		ADP_WMI_Regular,	SC_AC150_UPLIMIT, 	SC_AC150_RELEASE, 	SC_AC150_Peak	},
	{ ((System_135W << 4) + ADP_BARL_Oths),		ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_135W << 4) + ADP_BARL_Oths1),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
#endif
#if (SUPPORT_ADP_150W)
	//====================================
	// 150W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((System_150W << 4) + No_ADP),			ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_150W << 4) + ADP_BARL_45W),		ADP_WMI_Small,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_150W << 4) + ADP_BARL_65W),		ADP_WMI_Light,		SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak	},
	{ ((System_150W << 4) + ADP_BARL_90W),		ADP_WMI_Light,		SC_AC90_UPLIMIT,  	SC_AC90_RELEASE,  	SC_AC90_Peak	},
	{ ((System_150W << 4) + ADP_BARL_120W),		ADP_WMI_Light,		SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak	},
	{ ((System_150W << 4) + ADP_BARL_135W),		ADP_WMI_Light,		SC_AC135_UPLIMIT, 	SC_AC135_RELEASE, 	SC_AC135_Peak	},
	{ ((System_150W << 4) + ADP_BARL_150W),		ADP_WMI_Regular,	SC_AC150_UPLIMIT,	SC_AC150_RELEASE, 	SC_AC150_Peak	},
	{ ((System_150W << 4) + ADP_BARL_180W),		ADP_WMI_Regular,	SC_AC180_UPLIMIT,	SC_AC180_RELEASE, 	SC_AC180_Peak	},
	{ ((System_150W << 4) + ADP_BARL_200W),		ADP_WMI_Regular,	SC_AC180_UPLIMIT,	SC_AC180_RELEASE, 	SC_AC180_Peak	},
	{ ((System_150W << 4) + ADP_BARL_230W),		ADP_WMI_Regular,	SC_AC180_UPLIMIT,	SC_AC180_RELEASE, 	SC_AC180_Peak	},
	{ ((System_150W << 4) + ADP_BARL_280W),		ADP_WMI_Regular,	SC_AC180_UPLIMIT,	SC_AC180_RELEASE,	SC_AC180_Peak	},
	{ ((System_150W << 4) + ADP_BARL_330W),		ADP_WMI_Regular,	SC_AC180_UPLIMIT, 	SC_AC180_RELEASE, 	SC_AC180_Peak	},
	{ ((System_150W << 4) + ADP_BARL_Oths),		ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_150W << 4) + ADP_BARL_Oths1),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
#endif
#if (SUPPORT_ADP_180W)
	//====================================
	// 90W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((System_180W << 4) + No_ADP),			ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_180W << 4) + ADP_BARL_45W),		ADP_WMI_Small,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_180W << 4) + ADP_BARL_65W),		ADP_WMI_Small,		SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak	},
	{ ((System_180W << 4) + ADP_BARL_90W),		ADP_WMI_Light,		SC_AC90_UPLIMIT,  	SC_AC90_RELEASE,  	SC_AC90_Peak	},
	{ ((System_180W << 4) + ADP_BARL_120W),		ADP_WMI_Light,		SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak	},
	{ ((System_180W << 4) + ADP_BARL_135W),		ADP_WMI_Light,		SC_AC135_UPLIMIT, 	SC_AC135_RELEASE, 	SC_AC135_Peak	},
	{ ((System_180W << 4) + ADP_BARL_150W),		ADP_WMI_Light,		SC_AC150_UPLIMIT,	SC_AC150_RELEASE, 	SC_AC150_Peak	},
	{ ((System_180W << 4) + ADP_BARL_180W),		ADP_WMI_Regular,	SC_AC180_UPLIMIT,	SC_AC180_RELEASE, 	SC_AC180_Peak	},
	{ ((System_180W << 4) + ADP_BARL_200W),		ADP_WMI_Regular,	SC_AC200_UPLIMIT,	SC_AC200_RELEASE, 	SC_AC200_Peak	},
	{ ((System_180W << 4) + ADP_BARL_230W),		ADP_WMI_Regular,	SC_AC200_UPLIMIT,	SC_AC200_RELEASE, 	SC_AC200_Peak	},
	{ ((System_180W << 4) + ADP_BARL_280W),		ADP_WMI_Regular,	SC_AC200_UPLIMIT,	SC_AC200_RELEASE,	SC_AC200_Peak	},
	{ ((System_180W << 4) + ADP_BARL_330W),		ADP_WMI_Regular,	SC_AC200_UPLIMIT, 	SC_AC200_RELEASE, 	SC_AC200_Peak	},
	{ ((System_180W << 4) + ADP_BARL_Oths),		ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_180W << 4) + ADP_BARL_Oths1),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
#endif
#if (SUPPORT_ADP_200W)
	//====================================
	// 200W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((System_200W << 4) + No_ADP),			ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_200W << 4) + ADP_BARL_45W),		ADP_WMI_Small,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_200W << 4) + ADP_BARL_65W),		ADP_WMI_Small,		SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak	},
	{ ((System_200W << 4) + ADP_BARL_90W),		ADP_WMI_Small,		SC_AC90_UPLIMIT,  	SC_AC90_RELEASE,  	SC_AC90_Peak	},
	{ ((System_200W << 4) + ADP_BARL_120W),		ADP_WMI_Light,		SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak	},
	{ ((System_200W << 4) + ADP_BARL_135W),		ADP_WMI_Light,		SC_AC135_UPLIMIT, 	SC_AC135_RELEASE, 	SC_AC135_Peak	},
	{ ((System_200W << 4) + ADP_BARL_150W),		ADP_WMI_Light,		SC_AC150_UPLIMIT,	SC_AC150_RELEASE, 	SC_AC150_Peak	},
	{ ((System_200W << 4) + ADP_BARL_180W),		ADP_WMI_Light,		SC_AC180_UPLIMIT,	SC_AC180_RELEASE, 	SC_AC180_Peak	},
	{ ((System_200W << 4) + ADP_BARL_200W),		ADP_WMI_Regular,	SC_AC200_UPLIMIT,	SC_AC200_RELEASE, 	SC_AC200_Peak	},
	{ ((System_200W << 4) + ADP_BARL_230W),		ADP_WMI_Regular,	SC_AC230_UPLIMIT,	SC_AC230_RELEASE, 	SC_AC230_Peak	},
	{ ((System_200W << 4) + ADP_BARL_280W),		ADP_WMI_Regular,	SC_AC230_UPLIMIT,	SC_AC230_RELEASE,	SC_AC230_Peak	},
	{ ((System_200W << 4) + ADP_BARL_330W),		ADP_WMI_Regular,	SC_AC230_UPLIMIT, 	SC_AC230_RELEASE, 	SC_AC230_Peak	},
	{ ((System_200W << 4) + ADP_BARL_Oths),		ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_200W << 4) + ADP_BARL_Oths1),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
#endif
#if (SUPPORT_ADP_230W)
	//====================================
	// 230W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((System_230W << 4) + No_ADP),			ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_230W << 4) + ADP_BARL_45W),		ADP_WMI_Small,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_230W << 4) + ADP_BARL_65W),		ADP_WMI_Small,		SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak	},
	{ ((System_230W << 4) + ADP_BARL_90W),		ADP_WMI_Small,		SC_AC90_UPLIMIT,  	SC_AC90_RELEASE,  	SC_AC90_Peak	},
	{ ((System_230W << 4) + ADP_BARL_120W),		ADP_WMI_Small,		SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak	},
	{ ((System_230W << 4) + ADP_BARL_135W),		ADP_WMI_Light,		SC_AC135_UPLIMIT, 	SC_AC135_RELEASE, 	SC_AC135_Peak	},
	{ ((System_230W << 4) + ADP_BARL_150W),		ADP_WMI_Light,		SC_AC150_UPLIMIT,	SC_AC150_RELEASE, 	SC_AC150_Peak	},
	{ ((System_230W << 4) + ADP_BARL_180W),		ADP_WMI_Light,		SC_AC180_UPLIMIT,	SC_AC180_RELEASE, 	SC_AC180_Peak	},
	{ ((System_230W << 4) + ADP_BARL_200W),		ADP_WMI_Light,		SC_AC200_UPLIMIT,	SC_AC200_RELEASE, 	SC_AC200_Peak	},
	{ ((System_230W << 4) + ADP_BARL_230W),		ADP_WMI_Regular,	SC_AC230_UPLIMIT,	SC_AC230_RELEASE, 	SC_AC230_Peak	},
	{ ((System_230W << 4) + ADP_BARL_280W),		ADP_WMI_Regular,	SC_AC280_UPLIMIT,	SC_AC280_RELEASE,	SC_AC280_Peak	},
	{ ((System_230W << 4) + ADP_BARL_330W),		ADP_WMI_Regular,	SC_AC280_UPLIMIT, 	SC_AC280_RELEASE, 	SC_AC280_Peak	},
	{ ((System_230W << 4) + ADP_BARL_Oths),		ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	//{ ((System_230W << 4) + ADP_BARL_Oths1),		ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	/* Workaround */
	{ ((System_230W << 4) + ADP_BARL_Oths1),	ADP_WMI_Unknow, 	SC_AC230_UPLIMIT,	SC_AC230_RELEASE,	SC_AC230_Peak	},
#endif
#if (SUPPORT_ADP_280W)
	//====================================
	// 280W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((System_280W << 4) + No_ADP),			ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_280W << 4) + ADP_BARL_45W),		ADP_WMI_Small,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_280W << 4) + ADP_BARL_65W),		ADP_WMI_Small,		SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak	},
	{ ((System_280W << 4) + ADP_BARL_90W),		ADP_WMI_Small,		SC_AC90_UPLIMIT,  	SC_AC90_RELEASE,  	SC_AC90_Peak	},
	{ ((System_280W << 4) + ADP_BARL_120W),		ADP_WMI_Small,		SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak	},
	{ ((System_280W << 4) + ADP_BARL_135W),		ADP_WMI_Small,		SC_AC135_UPLIMIT, 	SC_AC135_RELEASE, 	SC_AC135_Peak	},
	{ ((System_280W << 4) + ADP_BARL_150W),		ADP_WMI_Light,		SC_AC150_UPLIMIT,	SC_AC150_RELEASE, 	SC_AC150_Peak	},
	{ ((System_280W << 4) + ADP_BARL_180W),		ADP_WMI_Light,		SC_AC180_UPLIMIT,	SC_AC180_RELEASE, 	SC_AC180_Peak	},
	{ ((System_280W << 4) + ADP_BARL_200W),		ADP_WMI_Light,		SC_AC200_UPLIMIT,	SC_AC200_RELEASE, 	SC_AC200_Peak	},
	{ ((System_280W << 4) + ADP_BARL_230W),		ADP_WMI_Light,		SC_AC230_UPLIMIT,	SC_AC230_RELEASE, 	SC_AC230_Peak	},
	{ ((System_280W << 4) + ADP_BARL_280W),		ADP_WMI_Regular,	SC_AC280_UPLIMIT,	SC_AC280_RELEASE,	SC_AC280_Peak	},
	{ ((System_280W << 4) + ADP_BARL_330W),		ADP_WMI_Regular,	SC_AC330_UPLIMIT,	SC_AC330_RELEASE,	SC_AC330_Peak	},
	{ ((System_280W << 4) + ADP_BARL_Oths),		ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	//{ ((System_280W << 4) + ADP_BARL_Oths1),		ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	/* Workaround */
	{ ((System_280W << 4) + ADP_BARL_Oths1),	ADP_WMI_Unknow,		SC_AC280_UPLIMIT,  	SC_AC280_RELEASE,  	SC_AC280_Peak	},
#endif
#if (SUPPORT_ADP_330W)
	//====================================
	// 330W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((System_330W << 4) + No_ADP),			ADP_WMI_Null,  		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_330W << 4) + ADP_BARL_45W),		ADP_WMI_Small,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_330W << 4) + ADP_BARL_65W),		ADP_WMI_Small,		SC_AC65_UPLIMIT,  	SC_AC65_RELEASE,  	SC_AC65_Peak	},
	{ ((System_330W << 4) + ADP_BARL_90W),		ADP_WMI_Small,		SC_AC90_UPLIMIT,  	SC_AC90_RELEASE,  	SC_AC90_Peak	},
	{ ((System_330W << 4) + ADP_BARL_120W),		ADP_WMI_Small,		SC_AC120_UPLIMIT, 	SC_AC120_RELEASE, 	SC_AC120_Peak	},
	{ ((System_330W << 4) + ADP_BARL_135W),		ADP_WMI_Small,		SC_AC135_UPLIMIT, 	SC_AC135_RELEASE, 	SC_AC135_Peak	},
	{ ((System_330W << 4) + ADP_BARL_150W),		ADP_WMI_Small,		SC_AC150_UPLIMIT,	SC_AC150_RELEASE, 	SC_AC150_Peak	},
	{ ((System_330W << 4) + ADP_BARL_180W),		ADP_WMI_Light,		SC_AC180_UPLIMIT,	SC_AC180_RELEASE, 	SC_AC180_Peak	},
	{ ((System_330W << 4) + ADP_BARL_200W),		ADP_WMI_Light,		SC_AC200_UPLIMIT,	SC_AC200_RELEASE, 	SC_AC200_Peak	},
	{ ((System_330W << 4) + ADP_BARL_230W),		ADP_WMI_Light,		SC_AC230_UPLIMIT,	SC_AC230_RELEASE, 	SC_AC230_Peak	},
	{ ((System_330W << 4) + ADP_BARL_280W),		ADP_WMI_Light,		SC_AC280_UPLIMIT,	SC_AC280_RELEASE,	SC_AC280_Peak	},
	{ ((System_330W << 4) + ADP_BARL_330W),		ADP_WMI_Regular,	SC_AC330_UPLIMIT, 	SC_AC330_RELEASE, 	SC_AC330_Peak	},
	{ ((System_330W << 4) + ADP_BARL_Oths),		ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
	{ ((System_330W << 4) + ADP_BARL_Oths1),	ADP_WMI_Unknow,		SC_AC45_UPLIMIT,  	SC_AC45_RELEASE,  	SC_AC45_Peak	},
#endif
	//====================================
	{ 0xFF, ADP_WMI_Unknow, SC_AC45_UPLIMIT, SC_AC45_RELEASE, SC_AC45_Peak},
};


