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
const unsigned char PD_SmartAdapterTab[][2] =
{
	// 0        1
	//ID,   WMI_STA
	//====================================
	// 65W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type (It is set by BIOS to u8Suitable_Adapter_Id via Hook_EC_HpAdapterId())
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((System_45W << 4) + No_ADP),   			ADP_WMI_Null	},
	{ ((System_45W << 4) + ADP_PD_Under5W),		ADP_WMI_Null	},
	{ ((System_45W << 4) + ADP_PD_Under15W),	ADP_WMI_Null	},
	{ ((System_45W << 4) + ADP_PD_30W),   		ADP_WMI_Null	},
	{ ((System_45W << 4) + ADP_PD_45W),   		ADP_WMI_Null	},
	{ ((System_45W << 4) + ADP_PD_65W),	   		ADP_WMI_Regular	},//65W
	{ ((System_45W << 4) + ADP_PD_90W),   		ADP_WMI_Regular	},//90W
	{ ((System_45W << 4) + ADP_Oths),  			ADP_WMI_Null	},
	{ ((System_45W << 4) + No_ADP1), 			ADP_WMI_Null	},
	{ ((System_45W << 4) + OthsADP_PD_Under5W),	ADP_WMI_Null	},
	{ ((System_45W << 4) + OthsADP_PD_Under15W), ADP_WMI_Null	},
	{ ((System_45W << 4) + OthsADP_PD_30W),   	ADP_WMI_Null	},
	{ ((System_45W << 4) + OthsADP_PD_45W),   	ADP_WMI_Null	},
	{ ((System_45W << 4) + OthsADP_PD_65W),   	ADP_WMI_Null	},
	{ ((System_45W << 4) + OthsADP_PD_90W),   	ADP_WMI_Null	},
	{ ((System_45W << 4) + ADP_Oths1),   		ADP_WMI_Null	},

	//====================================
	// 65W  platform
	// ID = H-Nibble + L-Nibble
	//      H-Nibble = Suitable Adapter Type (It is set by BIOS to u8Suitable_Adapter_Id via Hook_EC_HpAdapterId())
	//		L-Nibble = Actual Adapter in Type
	// WMI_STA refer to "eAdapter_WMI"
	//====================================
	{ ((System_65W << 4) + No_ADP),   			ADP_WMI_Null	},
	{ ((System_65W << 4) + ADP_PD_Under5W),		ADP_WMI_Null	},
	{ ((System_65W << 4) + ADP_PD_Under15W),	ADP_WMI_Null	},
	{ ((System_65W << 4) + ADP_PD_30W),   		ADP_WMI_Null	},
	{ ((System_65W << 4) + ADP_PD_45W),   		ADP_WMI_Null	},
	{ ((System_65W << 4) + ADP_PD_65W),	   		ADP_WMI_Regular	},//65W
	{ ((System_65W << 4) + ADP_PD_90W),   		ADP_WMI_Regular	},//90W
	{ ((System_65W << 4) + ADP_Oths),  			ADP_WMI_Null	},
	{ ((System_65W << 4) + No_ADP1), 			ADP_WMI_Null	},
	{ ((System_65W << 4) + OthsADP_PD_Under5W),	ADP_WMI_Null	},
	{ ((System_65W << 4) + OthsADP_PD_Under15W), ADP_WMI_Null	},
	{ ((System_65W << 4) + OthsADP_PD_30W),   	ADP_WMI_Null	},
	{ ((System_65W << 4) + OthsADP_PD_45W),   	ADP_WMI_Null	},
	{ ((System_65W << 4) + OthsADP_PD_65W),   	ADP_WMI_Null	},
	{ ((System_65W << 4) + OthsADP_PD_90W),   	ADP_WMI_Null	},
	{ ((System_65W << 4) + ADP_Oths1),   		ADP_WMI_Null	},
	//====================================
	// 90W  platform
	//====================================
	{ ((System_90W << 4) + No_ADP),   			ADP_WMI_Null	},
	{ ((System_90W << 4) + ADP_PD_Under5W),   	ADP_WMI_Null	},
	{ ((System_90W << 4) + ADP_PD_Under15W),	ADP_WMI_Null	},
	{ ((System_90W << 4) + ADP_PD_30W),			ADP_WMI_Null	},
	{ ((System_90W << 4) + ADP_PD_45W),			ADP_WMI_Null	},
	{ ((System_90W << 4) + ADP_PD_65W),			ADP_WMI_Null	},
	{ ((System_90W << 4) + ADP_PD_90W),			ADP_WMI_Regular	},//90W
	{ ((System_90W << 4) + ADP_Oths),			ADP_WMI_Null	},
	{ ((System_90W << 4) + No_ADP1),			ADP_WMI_Null	},
	{ ((System_90W << 4) + OthsADP_PD_Under5W),	ADP_WMI_Null	},
	{ ((System_90W << 4) + OthsADP_PD_Under15W), ADP_WMI_Null	},
	{ ((System_90W << 4) + OthsADP_PD_30W),		ADP_WMI_Null	},
	{ ((System_90W << 4) + OthsADP_PD_45W),		ADP_WMI_Null	},
	{ ((System_90W << 4) + OthsADP_PD_65W),		ADP_WMI_Null	},
	{ ((System_90W << 4) + OthsADP_PD_90W),		ADP_WMI_Null	},
	{ ((System_90W << 4) + ADP_Oths1),			ADP_WMI_Null	},
	//====================================
	// 120W  platform
	//====================================
	{ ((System_135W << 4) + No_ADP),   			ADP_WMI_Null	},
	{ ((System_135W << 4) + ADP_PD_Under5W),	ADP_WMI_Null	},
	{ ((System_135W << 4) + ADP_PD_Under15W),	ADP_WMI_Null	},
	{ ((System_135W << 4) + ADP_PD_30W),		ADP_WMI_Null	},
	{ ((System_135W << 4) + ADP_PD_45W),  		ADP_WMI_Null	},
	{ ((System_135W << 4) + ADP_PD_65W),		ADP_WMI_Null	},
	{ ((System_135W << 4) + ADP_PD_90W),		ADP_WMI_Null	},
	{ ((System_135W << 4) + ADP_Oths),			ADP_WMI_Null	},
	{ ((System_135W << 4) + No_ADP1),			ADP_WMI_Null	},
	{ ((System_135W << 4) + OthsADP_PD_Under5W), ADP_WMI_Null	},
	{ ((System_135W << 4) + OthsADP_PD_Under15W), ADP_WMI_Null	},
	{ ((System_135W << 4) + OthsADP_PD_30W),	ADP_WMI_Null	},
	{ ((System_135W << 4) + OthsADP_PD_45W),	ADP_WMI_Null	},
	{ ((System_135W << 4) + OthsADP_PD_65W),	ADP_WMI_Null	},
	{ ((System_135W << 4) + OthsADP_PD_90W),	ADP_WMI_Null	},
	{ ((System_135W << 4) + ADP_Oths1),			ADP_WMI_Null	},
	//====================================
	{ 0x80,   0		},
	{ 0xFF, 0xFF	},
};


