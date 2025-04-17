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
#include "oem_project.h"

const UINT8 PD_SmartAdapterTab[][2] =
{
	// 0        1
	//ID,   WMI_STA
	//====================================
	// 65W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type (It is set by BIOS to u8SUITABLE_ADAPTER_ID via Hook_EA_HpAdapterId())
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
#if (HP_GAMING_MODEL)
#if (SUPPORT_ADP_120W)
	//====================================
	// 120W  platform
	//====================================
	{ ((ADP_BARL_120W << 4) + No_ADP),			ADP_WMI_Null  		},
	{ ((ADP_BARL_120W << 4) + ADP_PD_45W),		ADP_WMI_Small		},
	{ ((ADP_BARL_120W << 4) + ADP_PD_65W),		ADP_WMI_Small		},
	{ ((ADP_BARL_120W << 4) + ADP_PD_90W),		ADP_WMI_Small		},
	{ ((ADP_BARL_120W << 4) + ADP_PD_100W),		ADP_WMI_Light		},
	{ ((ADP_BARL_120W << 4) + ADP_PD_140W),		ADP_WMI_Light		},
	{ ((ADP_BARL_120W << 4) + No_ADP1),			ADP_WMI_Unknow		},
	{ ((ADP_BARL_120W << 4) + ADP_Oths1),		ADP_WMI_Unknow		},
#endif
#if (SUPPORT_ADP_135W)
	//====================================
	// 135W  platform
	//====================================
	{ ((ADP_BARL_135W << 4) + No_ADP),			ADP_WMI_Null  		},
	{ ((ADP_BARL_135W << 4) + ADP_PD_45W),		ADP_WMI_Small		},
	{ ((ADP_BARL_135W << 4) + ADP_PD_65W),		ADP_WMI_Small		},
	{ ((ADP_BARL_135W << 4) + ADP_PD_90W),		ADP_WMI_Light		},
	{ ((ADP_BARL_135W << 4) + ADP_PD_100W),		ADP_WMI_Light		},
	{ ((ADP_BARL_135W << 4) + ADP_PD_140W),		ADP_WMI_Light		},
	{ ((ADP_BARL_135W << 4) + No_ADP1),			ADP_WMI_Unknow		},
	{ ((ADP_BARL_135W << 4) + ADP_Oths1),		ADP_WMI_Unknow		},
#endif
#if (SUPPORT_ADP_150W)
	//====================================
	// 150W  platform
	//====================================
	{ ((ADP_BARL_150W << 4) + No_ADP),			ADP_WMI_Null  		},
	{ ((ADP_BARL_150W << 4) + ADP_PD_45W),		ADP_WMI_Small		},
#if ((PROJECT_PLATFORM == G3T_G3TB_G3U_ARL) || (PROJECT_PLATFORM == G3TA_RPL_HR) || (PROJECT_PLATFORM == G3TC_RPL_HXR))
	{ ((ADP_BARL_150W << 4) + ADP_PD_65W),		ADP_WMI_Light		},
	{ ((ADP_BARL_150W << 4) + ADP_PD_90W),		ADP_WMI_Light		},
#else
	{ ((ADP_BARL_150W << 4) + ADP_PD_65W),		ADP_WMI_Small		},
	{ ((ADP_BARL_150W << 4) + ADP_PD_90W),		ADP_WMI_Small		},
#endif
	{ ((ADP_BARL_150W << 4) + ADP_PD_100W),		ADP_WMI_Light		},
	{ ((ADP_BARL_150W << 4) + ADP_PD_140W),		ADP_WMI_Light		},
	{ ((ADP_BARL_150W << 4) + No_ADP1),			ADP_WMI_Unknow		},
	{ ((ADP_BARL_150W << 4) + ADP_Oths1),		ADP_WMI_Unknow		},
#endif
#if (SUPPORT_ADP_180W)
	//====================================
	// 180W  platform
	//====================================
	{ ((ADP_BARL_180W << 4) + No_ADP),			ADP_WMI_Null  		},
	{ ((ADP_BARL_180W << 4) + ADP_PD_45W),		ADP_WMI_Small		},
	{ ((ADP_BARL_180W << 4) + ADP_PD_65W),		ADP_WMI_Small		},
	{ ((ADP_BARL_180W << 4) + ADP_PD_90W),		ADP_WMI_Small		},
	{ ((ADP_BARL_180W << 4) + ADP_PD_100W),		ADP_WMI_Light		},
	{ ((ADP_BARL_180W << 4) + ADP_PD_140W),		ADP_WMI_Light		},
	{ ((ADP_BARL_180W << 4) + No_ADP1),			ADP_WMI_Unknow		},
	{ ((ADP_BARL_180W << 4) + ADP_Oths1),		ADP_WMI_Unknow		},
#endif
#if (SUPPORT_ADP_200W)
	//====================================
	// 200W  platform
	//====================================
	{ ((ADP_BARL_200W << 4) + No_ADP),			ADP_WMI_Null  		},
	{ ((ADP_BARL_200W << 4) + ADP_PD_45W),		ADP_WMI_Small		},
	{ ((ADP_BARL_200W << 4) + ADP_PD_65W),		ADP_WMI_Small		},
	{ ((ADP_BARL_200W << 4) + ADP_PD_90W),		ADP_WMI_Small		},
	{ ((ADP_BARL_200W << 4) + ADP_PD_100W),		ADP_WMI_Light		},
	{ ((ADP_BARL_200W << 4) + ADP_PD_140W),		ADP_WMI_Light		},
	{ ((ADP_BARL_200W << 4) + No_ADP1),			ADP_WMI_Unknow		},
	{ ((ADP_BARL_200W << 4) + ADP_Oths1),		ADP_WMI_Unknow		},
#endif
#if (SUPPORT_ADP_230W)
	//====================================
	// 230W  platform
	//====================================
	{ ((ADP_BARL_230W << 4) + No_ADP),			ADP_WMI_Null  		},
	{ ((ADP_BARL_230W << 4) + ADP_PD_45W),		ADP_WMI_Small		},
#if (PROJECT_PLATFORM == OMEN_G3V)
	{ ((ADP_BARL_230W << 4) + ADP_PD_65W),		ADP_WMI_Small		},
#else
	{ ((ADP_BARL_230W << 4) + ADP_PD_65W),		ADP_WMI_Light		},
#endif
	{ ((ADP_BARL_230W << 4) + ADP_PD_90W),		ADP_WMI_Light		},
	{ ((ADP_BARL_230W << 4) + ADP_PD_100W),		ADP_WMI_Light		},
	{ ((ADP_BARL_230W << 4) + ADP_PD_140W),		ADP_WMI_Light		},
	{ ((ADP_BARL_230W << 4) + No_ADP1),			ADP_WMI_Unknow		},
	{ ((ADP_BARL_230W << 4) + ADP_Oths1),		ADP_WMI_Unknow		},
#endif
#if (SUPPORT_ADP_280W)
	//====================================
	// 230W  platform
	//====================================
	{ ((ADP_BARL_280W << 4) + No_ADP),			ADP_WMI_Null  		},
	{ ((ADP_BARL_280W << 4) + ADP_PD_45W),		ADP_WMI_Small		},
	{ ((ADP_BARL_280W << 4) + ADP_PD_65W),		ADP_WMI_Small		},
	{ ((ADP_BARL_280W << 4) + ADP_PD_90W),		ADP_WMI_Small		},
	{ ((ADP_BARL_280W << 4) + ADP_PD_100W),		ADP_WMI_Light		},
	{ ((ADP_BARL_280W << 4) + ADP_PD_140W),		ADP_WMI_Light		},
	{ ((ADP_BARL_280W << 4) + No_ADP1),			ADP_WMI_Unknow		},
	{ ((ADP_BARL_280W << 4) + ADP_Oths1),		ADP_WMI_Unknow		},
#endif
#if (SUPPORT_ADP_330W)
	//====================================
	// 330W  platform
	//====================================
	{ ((ADP_BARL_330W << 4) + No_ADP),			ADP_WMI_Null  		},
	{ ((ADP_BARL_330W << 4) + ADP_PD_45W),		ADP_WMI_Small		},
	{ ((ADP_BARL_330W << 4) + ADP_PD_65W),		ADP_WMI_Small		},
	{ ((ADP_BARL_330W << 4) + ADP_PD_90W),		ADP_WMI_Small		},
	{ ((ADP_BARL_330W << 4) + ADP_PD_100W),		ADP_WMI_Light		},
	{ ((ADP_BARL_330W << 4) + ADP_PD_140W),		ADP_WMI_Light		},
	{ ((ADP_BARL_330W << 4) + No_ADP1),			ADP_WMI_Unknow		},
	{ ((ADP_BARL_330W << 4) + ADP_Oths1),		ADP_WMI_Unknow		},
#endif
#else
	//====================================
	// 45W  platform
	//====================================
	{ ((System_45W << 4) + No_ADP),   			ADP_WMI_Null		},
	{ ((System_45W << 4) + ADP_PD_Under5W),		ADP_WMI_Null		},
	{ ((System_45W << 4) + ADP_PD_Under15W),	ADP_WMI_Null		},
#ifdef SUP_25C1_PD_MSG_25W
	{ ((System_45W << 4) + ADP_PD_25W),   		ADP_WMI_Light		},
#else
	{ ((System_45W << 4) + ADP_PD_30W),   		ADP_WMI_Light		},
#endif
	{ ((System_45W << 4) + ADP_PD_45W),   		ADP_WMI_Regular		},
	{ ((System_45W << 4) + ADP_PD_65W),	   		ADP_WMI_Regular		},
	{ ((System_45W << 4) + ADP_PD_90W),   		ADP_WMI_Regular		},
	{ ((System_45W << 4) + ADP_PD_100W),		ADP_WMI_Regular		},
	{ ((System_45W << 4) + ADP_PD_140W),		ADP_WMI_Regular		},
	{ ((System_45W << 4) + No_ADP1), 			ADP_WMI_Null,		},
	{ ((System_45W << 4) + ADP_Oths1),   		ADP_WMI_Null,		},

	//====================================
	// 65W  platform
	//====================================
	{ ((System_65W << 4) + No_ADP),   			ADP_WMI_Null		},
	{ ((System_65W << 4) + ADP_PD_Under5W),		ADP_WMI_Null		},
	{ ((System_65W << 4) + ADP_PD_Under15W),	ADP_WMI_Null		},
#ifdef SUP_25C1_PD_MSG_25W
	{ ((System_65W << 4) + ADP_PD_25W),   		ADP_WMI_Small		},
#else
	{ ((System_65W << 4) + ADP_PD_30W),   		ADP_WMI_Small		},
#endif
	{ ((System_65W << 4) + ADP_PD_45W),   		ADP_WMI_Light		},
	{ ((System_65W << 4) + ADP_PD_65W),	   		ADP_WMI_Regular		},
	{ ((System_65W << 4) + ADP_PD_90W),   		ADP_WMI_Regular		},
	{ ((System_65W << 4) + ADP_PD_100W),		ADP_WMI_Regular		},
	{ ((System_65W << 4) + ADP_PD_140W),		ADP_WMI_Regular		},
	{ ((System_65W << 4) + No_ADP1), 			ADP_WMI_Null		},
	{ ((System_65W << 4) + ADP_Oths1),   		ADP_WMI_Null		},
	//====================================
	// 90W  platform
	//====================================
	{ ((System_90W << 4) + No_ADP),   			ADP_WMI_Null		},
	{ ((System_90W << 4) + ADP_PD_Under5W),   	ADP_WMI_Null		},
	{ ((System_90W << 4) + ADP_PD_Under15W),	ADP_WMI_Null		},
#ifdef SUP_25C1_PD_MSG_25W
	{ ((System_90W << 4) + ADP_PD_25W),   		ADP_WMI_Small		},
#else
	{ ((System_90W << 4) + ADP_PD_30W),   		ADP_WMI_Small		},
#endif
	{ ((System_90W << 4) + ADP_PD_45W),			ADP_WMI_Small		},
	{ ((System_90W << 4) + ADP_PD_65W),			ADP_WMI_Light		},
	{ ((System_90W << 4) + ADP_PD_90W),			ADP_WMI_Regular		},
	{ ((System_90W << 4) + ADP_PD_100W),		ADP_WMI_Regular		},
	{ ((System_90W << 4) + ADP_PD_140W), 		ADP_WMI_Regular		},
	{ ((System_90W << 4) + No_ADP1),			ADP_WMI_Null		},
	{ ((System_90W << 4) + ADP_Oths1),			ADP_WMI_Null		},
	//====================================
	// 100W  platform
	//====================================
	{ ((System_100W << 4) + No_ADP),   			ADP_WMI_Null		},
	{ ((System_100W << 4) + ADP_PD_Under5W),   	ADP_WMI_Null		},
	{ ((System_100W << 4) + ADP_PD_Under15W),	ADP_WMI_Null		},
#ifdef SUP_25C1_PD_MSG_25W
	{ ((System_100W << 4) + ADP_PD_25W),   		ADP_WMI_Small		},
#else
	{ ((System_100W << 4) + ADP_PD_30W),   		ADP_WMI_Small		},
#endif
	{ ((System_100W << 4) + ADP_PD_45W),		ADP_WMI_Small		},
	{ ((System_100W << 4) + ADP_PD_65W),		ADP_WMI_Light		},
	{ ((System_100W << 4) + ADP_PD_90W),		ADP_WMI_Regular		},
	{ ((System_100W << 4) + ADP_PD_100W),		ADP_WMI_Regular		},
	{ ((System_100W << 4) + ADP_PD_140W), 		ADP_WMI_Regular		},
	{ ((System_100W << 4) + No_ADP1),			ADP_WMI_Null		},
	{ ((System_100W << 4) + ADP_Oths1),			ADP_WMI_Null		},
	//====================================
	// 140W  platform
	//====================================
	{ ((System_140W << 4) + No_ADP),   			ADP_WMI_Null		},
	{ ((System_140W << 4) + ADP_PD_Under5W),   	ADP_WMI_Null		},
	{ ((System_140W << 4) + ADP_PD_Under15W),	ADP_WMI_Null		},
#ifdef SUP_25C1_PD_MSG_25W
	{ ((System_140W << 4) + ADP_PD_25W),		ADP_WMI_Small		},
#else
	{ ((System_140W << 4) + ADP_PD_30W),		ADP_WMI_Small		},
#endif
	{ ((System_140W << 4) + ADP_PD_45W),		ADP_WMI_Small		},
	{ ((System_140W << 4) + ADP_PD_65W),		ADP_WMI_Light		},
	{ ((System_140W << 4) + ADP_PD_90W),		ADP_WMI_Regular		},
	{ ((System_140W << 4) + ADP_PD_100W),		ADP_WMI_Regular		},
	{ ((System_140W << 4) + ADP_PD_140W), 		ADP_WMI_Regular		},
	{ ((System_140W << 4) + No_ADP1),			ADP_WMI_Null		},
	{ ((System_140W << 4) + ADP_Oths1),			ADP_WMI_Null		},

	//====================================
#endif
	{ 0x80,   0		},
	{ 0xFF, 0xFF	},
};


