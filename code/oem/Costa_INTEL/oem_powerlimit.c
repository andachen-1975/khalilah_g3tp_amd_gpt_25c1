/*
 * TITLE: OEM_POWRRLIMIT.C - intel PECI control function code
 *
 * Copyright (c) 2023- , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

/* Include all header file */
#include "..\include.h"
#include "oem_include.h"


#ifdef SEPARATE_POWER_LIMIT
/*
 * RPL-H UMA 45W
 */
const UINT8 DPL1_RPL_45WCPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	50,  45,  40,  35,  30,  20,  10,
};
const UINT8 DPL2_RPL_45WCPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	75,  75,  60,  45,  30,  20,  10,
};
const UINT8 DPL4_RPL_45WCPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	100, 100, 90,  80,  50,  30,  10,
};

const UINT8 DPL1_RPL_45WCPU_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	45,  40,  35,  30,  25,  20,  10,
};
const UINT8 DPL2_RPL_45WCPU_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	57,  50,  44,  38,  31,  20,  10,
};
const UINT8 DPL4_RPL_45WCPU_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	100, 100,  80,  60,  40,  20,  10,
};

const UINT8 DPL1_RPL_45WCPU_DC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	35,  30,  25,  20,  15,  15,  10,
};
const UINT8 DPL2_RPL_45WCPU_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	40,  40,  35,  30,  25,  20,  10,
};
const UINT8 DPL4_RPL_45WCPU_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	75,  65,  55,  45,  35,  20,  10,
};

/*
 * RPL-U UMA 15W
 */
const UINT8 DPL1_RPL_15WCPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	25,  22,  19,  16,  13,  10,  9,
};
const UINT8 DPL2_RPL_15WCPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	41,  35,  30,  25,  21,  18,  10,
};
const UINT8 DPL4_RPL_15WCPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	87,  74,  63,  53,  45,  39,  20,
};

const UINT8 DPL1_RPL_15WCPU_BAT_68W_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	25,  22,  19,  16,  13,  10,  10,
};
const UINT8 DPL2_RPL_15WCPU_BAT_68W_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	41,  35,  30,  25,  21,  18,  10,
};
const UINT8 DPL4_RPL_15WCPU_BAT_68W_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	65,  55,  47,  40,  34,  29,  20,
};

const UINT8 DPL1_RPL_15WCPU_BAT_41W_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	25,  22,  19,  16,  13,  10,  10,
};
const UINT8 DPL2_RPL_15WCPU_BAT_41W_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	30,  26,  22,  18,  16,  13,  10,
};
const UINT8 DPL4_RPL_15WCPU_BAT_41W_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	45,  38,  33,  28,  23,  20,  20,
};

const UINT8 DPL1_RPL_15WCPU_BAT_68W_DC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	15,  14,  13,  12,  11,  10,   9,
};
const UINT8 DPL2_RPL_15WCPU_BAT_68W_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	23,  20,  17,  14,  12,  10,  10,
};
const UINT8 DPL4_RPL_15WCPU_BAT_68W_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	75,  64,  54,  46,  39,  33,  20,
};

const UINT8 DPL1_RPL_15WCPU_BAT_41W_DC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	15,  14,  13,  12,  11,  10,  9,
};
const UINT8 DPL2_RPL_15WCPU_BAT_41W_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	23,  20,  17,  14,  12,  10,  10,
};
const UINT8 DPL4_RPL_15WCPU_BAT_41W_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	50,  43,  36,  31,  26,  22,  20,
};

/*
 * TWL-N UMA 15W
 */
const UINT8 DPL1_TWL_15WCPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	25,  22,  19,  16,  13,  10,   9,
};
const UINT8 DPL2_TWL_15WCPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	35,  30,  25,  21,  18,  16,  10,
};
const UINT8 DPL4_TWL_15WCPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	83,  71,  60,  51,  43,  37,  20,
};

const UINT8 DPL1_TWL_15WCPU_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	25,  22,  19,  16,  13,  10,   9,
};
const UINT8 DPL2_TWL_15WCPU_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	33,  28,  24,  20,  17,  15,  10,
};
const UINT8 DPL4_TWL_15WCPU_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	45,  38,  33,  28,  23,  20,  20,
};

const UINT8 DPL1_TWL_15WCPU_DC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	15,  14,  13,  12,  11,  10,   9,
};
const UINT8 DPL2_TWL_15WCPU_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	33,  28,  24,  20,  17,  15,  10,
};
const UINT8 DPL4_TWL_15WCPU_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	50,  43,  36,  31,  26,  22,  20,
};

/*
 * TWL-N UMA 9W
 */
const UINT8 DPL1_TWL_9WCPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	15,  14,  13,  12,  11,  10,   9,
};
const UINT8 DPL2_TWL_9WCPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	25,  22,  19,  16,  14,  12,  10,
};
const UINT8 DPL4_TWL_9WCPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	78,  66,  56,  48,  41,  35,  25,
};

const UINT8 DPL1_TWL_9WCPU_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	15,  14,  13,  12,  11,  10,   9,
};
const UINT8 DPL2_TWL_9WCPU_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	25,  21,  18,  16,  14,  12,  10,
};
const UINT8 DPL4_TWL_9WCPU_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	45,  38,  33,  28,  23,  20,  20,
};

const UINT8 DPL1_TWL_9WCPU_DC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	9,   8,   7,   6,   5,   4,   3,
};
const UINT8 DPL2_TWL_9WCPU_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	25,  21,  18,  15,  13,  11,   8,
};
const UINT8 DPL4_TWL_9WCPU_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	50,  43,  36,  31,  26,  22,  20,
};

/*
 * PTL H404 UMA
 */
const UINT8 DPL1_PTL_H404CPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	25,  23,  20,  17,  14,  12,  10,
};
const UINT8 DPL2_PTL_H404CPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	55,  45,  35,  25,  20,  15,  10,
};
const UINT8 DPL4_PTL_H404CPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	100, 90,  70,  50,	30,  20,  10,
};

const UINT8 DPL1_PTL_H404CPU_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	25,  23,  20,  17,  14,  12,  10,
};
const UINT8 DPL2_PTL_H404CPU_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	43,  38,  33,  28,  20,  15,  10,
};
const UINT8 DPL4_PTL_H404CPU_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	65,  60,  55,  45,  30,  20,  10,
};

const UINT8 DPL1_PTL_H404CPU_DC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	25,  23,  20,  17,  14,  12,  10,
};
const UINT8 DPL2_PTL_H404CPU_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	45,  40,  35,  25,  20,  15,  10,
};
const UINT8 DPL4_PTL_H404CPU_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	75,  65,  55,  45,  30,  20,  10,
};

/*
 * PTL H204 UMA
 */

const UINT8 DPL1_PTL_H204CPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	25,  23,  20,  17,  14,  12,  10,
};
const UINT8 DPL2_PTL_H204CPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	55,  45,  35,  25,  20,  15,  10,
};
const UINT8 DPL4_PTL_H204CPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	100, 90,  70,  50,	30,  20,  10,
};

const UINT8 DPL1_PTL_H204CPU_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	25,  23,  20,  17,  14,  12,  10,
};
const UINT8 DPL2_PTL_H204CPU_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	43,  38,  33,  28,  20,  15,  10,
};
const UINT8 DPL4_PTL_H204CPU_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	65,  60,  55,  45,  30,  20,  10,
};

const UINT8 DPL1_PTL_H204CPU_DC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	25,  23,  20,  17,  14,  12,  10,
};
const UINT8 DPL2_PTL_H204CPU_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	45,  40,  35,  25,  20,  15,  10,
};
const UINT8 DPL4_PTL_H204CPU_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	75,  65,  55,  45,  30,  20,  10,
};


//==========================================================
//					ARL-U UMA 15W
//==========================================================
/*
 * ARL-U UMA 15W
 */
const UINT8 DPL1_ARL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	25,  23,  20,  18,  16,  14,  10,
};
const UINT8 DPL2_ARL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	40,  35,  30,  25,  20,  20,  10,
};
const UINT8 DPL4_ARL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	80,  70,  60,  50,  40,  30,  10,
};
const UINT8 DPL1_ARL_15WCPU_BAT_41W_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	25,  23,  20,  18,  16,  14,  10,
};
const UINT8 DPL2_ARL_15WCPU_BAT_41W_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	40,  35,  30,  25,  20,  18,  10,
};
const UINT8 DPL4_ARL_15WCPU_BAT_41W_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	60,  55,  45,  40,  35,  30,  10,
};
const UINT8 DPL1_ARL_15WCPU_BAT_68W_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	25,  23,  20,  18,  16,  14,  10,
};
const UINT8 DPL2_ARL_15WCPU_BAT_68W_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	40,  35,  30,  25,  20,  20,  10,
};
const UINT8 DPL4_ARL_15WCPU_BAT_68W_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	65,  55,  45,  40,  35,  30,  10,
};

const UINT8 DPL1_ARL_15WCPU_BAT_41W_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	20,  19,  18,  17,  14,  12,  10,
};
const UINT8 DPL2_ARL_15WCPU_BAT_41W_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	30,  28,  25,  21,  18,  15,  10,
};
const UINT8 DPL4_ARL_15WCPU_BAT_41W_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	45,  42,  38,  32,  27,  23,  10,
};

const UINT8 DPL1_ARL_15WCPU_BAT_68W_DC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	15,  14,  13,  12,  11,  11,  10,
};
const UINT8 DPL2_ARL_15WCPU_BAT_68W_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	23,  20,  18,  16,  14,  12,  10,
};
const UINT8 DPL4_ARL_15WCPU_BAT_68W_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	75,  65,  55,  45,  35,  25,  10,
};

const UINT8 DPL1_ARL_15WCPU_BAT_41W_DC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	15,  14,  13,  12,  11,  11,  10,
};
const UINT8 DPL2_ARL_15WCPU_BAT_41W_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	23,  20,  18,  16,  14,  12,  10,
};
const UINT8 DPL4_ARL_15WCPU_BAT_41W_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	50,  45,  40,  35,  30,  25,  10,
};
//==========================================================
//					ARL-H UMA 45W
//==========================================================
/*
 * ARL-H UMA 45W
 */
const UINT8 DPL1_ARL_45WCPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	50,  40,  35,  30,  25,  20,  10,
};
const UINT8 DPL2_ARL_45WCPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	77,  70,  55,  40,  30,  20,  10,
};
const UINT8 DPL4_ARL_45WCPU_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	100, 100, 90,  80,  50,  30,  10,
};

const UINT8 DPL1_ARL_45WCPU_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	45,  40,  35,  30,  25,  20,  10,
};
const UINT8 DPL2_ARL_45WCPU_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	57,  50,  44,  38,  31,  20,  10,
};
const UINT8 DPL4_ARL_45WCPU_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	100, 100,  80,  60,  40,  20,  10,
};

const UINT8 DPL1_ARL_45WCPU_DC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	35,  30,  25,  20,  15,  15,  10,
};
const UINT8 DPL2_ARL_45WCPU_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	40,  35,  30,  25,  20,  15,  10,
};
const UINT8 DPL4_ARL_45WCPU_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	75,  65,  55,  45,  35,  20,  10,
};

//==========================================================
//					WCL UMA 15W
//==========================================================
/*
 * WCL UMA 15W
 */
const UINT8 DPL1_WCL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	25,  22,  19,  16,  13,  10,   9,
};
const UINT8 DPL2_WCL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	35,  30,  25,  21,  18,  16,  10,
};
const UINT8 DPL4_WCL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	93,  90,  70,  50,  30,  20,  20,
};
const UINT8 DPL1_WCL_15WCPU_BAT_41W_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	25,  22,  19,  16,  13,  10,   9,
};
const UINT8 DPL2_WCL_15WCPU_BAT_41W_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	35,  30,  25,  21,  18,  16,  10,
};
const UINT8 DPL4_WCL_15WCPU_BAT_41W_Hybrid_ON_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	93,  90,  70,  50,  30,  20,  20,
};
const UINT8 DPL1_WCL_15WCPU_BAT_68W_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	25,  22,  19,  16,  13,  10,   9,
};
const UINT8 DPL2_WCL_15WCPU_BAT_68W_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	35,  30,  25,  21,  18,  16,  10,
};
const UINT8 DPL4_WCL_15WCPU_BAT_68W_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	65,  55,  47,  40,  34,  29,  20,
};

const UINT8 DPL1_WCL_15WCPU_BAT_41W_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	25,  22,  19,  16,  13,  10,   9,
};
const UINT8 DPL2_WCL_15WCPU_BAT_41W_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	33,  28,  24,  20,  17,  15,  10,
};
const UINT8 DPL4_WCL_15WCPU_BAT_41W_Hybrid_OFF_AC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	45,  38,  33,  28,  23,  20,  20,
};

const UINT8 DPL1_WCL_15WCPU_BAT_68W_DC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	15,  14,  13,  12,  11,  10,   9,
};
const UINT8 DPL2_WCL_15WCPU_BAT_68W_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	33,  28,  24,  20,  17,  15,  10,
};
const UINT8 DPL4_WCL_15WCPU_BAT_68W_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	68,  58,  49,  42,  35,  30,  20,
};

const UINT8 DPL1_WCL_15WCPU_BAT_41W_DC_TABLE[] =
{
	/*
	00   01   02   03   04   05   06
	*/
	15,  14,  13,  12,  11,  10,   9,
};
const UINT8 DPL2_WCL_15WCPU_BAT_41W_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	33,  28,  24,  20,  17,  15,  10,
};
const UINT8 DPL4_WCL_15WCPU_BAT_41W_DC_TABLE[] =
{
	/*
	00	 01   02   03	04	 05   06
	*/
	50,  43,  36,  31,  26,  22,  20,
};




void TDP_DefaultSetting(void)
{
	// Initial power limit 1/2/4
	BYTE Index;

	// if in Non-ACPI Mode!!
	if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			/* DC Mode */
			switch (u8Board_Id)
			{
			case PTL_H_15W_TI_UMA:
			case PTL_H_15W_RTK_UMA:
				PowerLimit1TDP = (25 * 8);
				PowerLimit2Max = (25 * 8);
				PowerLimit4Max = (25 * 8);
				break;

			case RPL_U_15W_TI_UMA:
			case RPL_U_15W_RTK_UMA:
			default:
				PowerLimit1TDP = (15 * 8);
				PowerLimit2Max = (23 * 8);
				PowerLimit4Max = (25 * 8);
				break;

			case RPL_H_45W_TI_UMA:
			case RPL_H_45W_RTK_UMA:
				PowerLimit1TDP = (35 * 8);
				PowerLimit2Max = (40 * 8);
				PowerLimit4Max = (45 * 8);
				break;

			case TWL_N_9W_TI_UMA:
			case TWL_N_9W_RTK_UMA:
				PowerLimit1TDP = (15 * 8);
				PowerLimit2Max = (25 * 8);
				PowerLimit4Max = (25 * 8);
				break;

			case TWL_N_15W_TI_UMA:
			case TWL_N_15W_RTK_UMA:
				PowerLimit1TDP = (25 * 8);
				PowerLimit2Max = (25 * 8);
				PowerLimit4Max = (25 * 8);
				break;

			case ARL_U_15W_TI_UMA:
			case ARL_U_15W_RTK_UMA:
				PowerLimit1TDP = (15 * 8);
				PowerLimit2Max = (15 * 8);
				PowerLimit4Max = (15 * 8);
				break;

			case ARL_H_45W_TI_UMA:
			case ARL_H_45W_RTK_UMA:
				PowerLimit1TDP = (35 * 8);
				PowerLimit2Max = (45 * 8);
				PowerLimit4Max = (45 * 8);
				break;

			case WCL_U_15W_TI_UMA:
			case WCL_U_15W_RTK_UMA:
				PowerLimit1TDP = (15 * 8);
				PowerLimit2Max = (15 * 8);
				PowerLimit4Max = (15 * 8);
				break;
			}
		}
		else
		{
			/* AC Mode */
			switch (u8Board_Id)
			{
			case PTL_H_15W_TI_UMA:
			case PTL_H_15W_RTK_UMA:
				PowerLimit1TDP = (25 * 8);
				PowerLimit2Max = (25 * 8);
				PowerLimit4Max = (25 * 8);
				break;

			case RPL_U_15W_TI_UMA:
			case RPL_U_15W_RTK_UMA:
			default:
				PowerLimit1TDP = (25 * 8);
				PowerLimit2Max = (25 * 8);
				PowerLimit4Max = (25 * 8);
				break;

			case RPL_H_45W_TI_UMA:
			case RPL_H_45W_RTK_UMA:
				PowerLimit1TDP = (50 * 8);
				PowerLimit2Max = (50 * 8);
				PowerLimit4Max = (50 * 8);
				break;

			case TWL_N_9W_TI_UMA:
			case TWL_N_9W_RTK_UMA:
				PowerLimit1TDP = (15 * 8);
				PowerLimit2Max = (25 * 8);
				PowerLimit4Max = (25 * 8);
				break;

			case TWL_N_15W_TI_UMA:
			case TWL_N_15W_RTK_UMA:
				PowerLimit1TDP = (25 * 8);
				PowerLimit2Max = (25 * 8);
				PowerLimit4Max = (25 * 8);
				break;

			case ARL_U_15W_TI_UMA:
			case ARL_U_15W_RTK_UMA:
				PowerLimit1TDP = (15 * 8);
				PowerLimit2Max = (15 * 8);
				PowerLimit4Max = (15 * 8);
				break;

			case ARL_H_45W_TI_UMA:
			case ARL_H_45W_RTK_UMA:
				PowerLimit1TDP = (50 * 8);
				PowerLimit2Max = (50 * 8);
				PowerLimit4Max = (50 * 8);
				break;

			case WCL_U_15W_TI_UMA:
			case WCL_U_15W_RTK_UMA:
				PowerLimit1TDP = (15 * 8);
				PowerLimit2Max = (15 * 8);
				PowerLimit4Max = (15 * 8);
				break;
			}
		}
	}
	else
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in)) || (u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			/* DC Mode */
			switch (u8Board_Id)
			{
			case PTL_H_15W_TI_UMA:
			case PTL_H_15W_RTK_UMA:
				if (u8CPU_ID == PTL_CPU_H404)
				{
					PowerLimit1TDP = (DPL1_PTL_H404CPU_DC_TABLE[0] * 8);
					PowerLimit2Max = (DPL2_PTL_H404CPU_DC_TABLE[0] * 8);
					PowerLimit4Max = (DPL4_PTL_H404CPU_DC_TABLE[0] * 8);
				}
				else if (u8CPU_ID == PTL_CPU_H204)
				{
					PowerLimit1TDP = (DPL1_PTL_H204CPU_DC_TABLE[0] * 8);
					PowerLimit2Max = (DPL2_PTL_H204CPU_DC_TABLE[0] * 8);
					PowerLimit4Max = (DPL4_PTL_H204CPU_DC_TABLE[0] * 8);
				}
				else
				{
					PowerLimit1TDP = (DPL1_PTL_H404CPU_DC_TABLE[0] * 8);
					PowerLimit2Max = (DPL2_PTL_H404CPU_DC_TABLE[0] * 8);
					PowerLimit4Max = (DPL4_PTL_H404CPU_DC_TABLE[0] * 8);
				}

				break;

			case RPL_U_15W_TI_UMA:
			case RPL_U_15W_RTK_UMA:
			default:
				if (u8SUITABLE_ADAPTER_ID == System_65W)
				{
					PowerLimit1TDP = (DPL1_RPL_15WCPU_BAT_68W_DC_TABLE[0] * 8);
					PowerLimit2Max = (DPL2_RPL_15WCPU_BAT_68W_DC_TABLE[0] * 8);
					PowerLimit4Max = (DPL4_RPL_15WCPU_BAT_68W_DC_TABLE[0] * 8);
				}
				else
				{
					PowerLimit1TDP = (DPL1_RPL_15WCPU_BAT_41W_DC_TABLE[0] * 8);
					PowerLimit2Max = (DPL2_RPL_15WCPU_BAT_41W_DC_TABLE[0] * 8);
					PowerLimit4Max = (DPL4_RPL_15WCPU_BAT_41W_DC_TABLE[0] * 8);
				}

				break;

			case RPL_H_45W_TI_UMA:
			case RPL_H_45W_RTK_UMA:
				PowerLimit1TDP = (DPL1_RPL_45WCPU_DC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_RPL_45WCPU_DC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_RPL_45WCPU_DC_TABLE[0] * 8);
				break;

			case TWL_N_9W_TI_UMA:
			case TWL_N_9W_RTK_UMA:
				PowerLimit1TDP = (DPL1_TWL_9WCPU_DC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_TWL_9WCPU_DC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_TWL_9WCPU_DC_TABLE[0] * 8);
				break;

			case TWL_N_15W_TI_UMA:
			case TWL_N_15W_RTK_UMA:
				PowerLimit1TDP = (DPL1_TWL_15WCPU_DC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_TWL_15WCPU_DC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_TWL_15WCPU_DC_TABLE[0] * 8);
				break;

			case ARL_U_15W_TI_UMA:
			case ARL_U_15W_RTK_UMA:
				if (u8SUITABLE_ADAPTER_ID == System_65W)
				{
					PowerLimit1TDP = (DPL1_ARL_15WCPU_BAT_68W_DC_TABLE[0] * 8);
					PowerLimit2Max = (DPL2_ARL_15WCPU_BAT_68W_DC_TABLE[0] * 8);
					PowerLimit4Max = (DPL4_ARL_15WCPU_BAT_68W_DC_TABLE[0] * 8);
				}
				else
				{
					PowerLimit1TDP = (DPL1_ARL_15WCPU_BAT_41W_DC_TABLE[0] * 8);
					PowerLimit2Max = (DPL2_ARL_15WCPU_BAT_41W_DC_TABLE[0] * 8);
					PowerLimit4Max = (DPL4_ARL_15WCPU_BAT_41W_DC_TABLE[0] * 8);
				}

				break;

			case ARL_H_45W_TI_UMA:
			case ARL_H_45W_RTK_UMA:
				PowerLimit1TDP = (DPL1_ARL_45WCPU_DC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_ARL_45WCPU_DC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_ARL_45WCPU_DC_TABLE[0] * 8);
				break;

			case WCL_U_15W_TI_UMA:
			case WCL_U_15W_RTK_UMA:
				if (u8SUITABLE_ADAPTER_ID == System_65W)
				{
					PowerLimit1TDP = (DPL1_WCL_15WCPU_BAT_68W_DC_TABLE[0] * 8);
					PowerLimit2Max = (DPL2_WCL_15WCPU_BAT_68W_DC_TABLE[0] * 8);
					PowerLimit4Max = (DPL4_WCL_15WCPU_BAT_68W_DC_TABLE[0] * 8);
				}
				else
				{
					PowerLimit1TDP = (DPL1_WCL_15WCPU_BAT_41W_DC_TABLE[0] * 8);
					PowerLimit2Max = (DPL2_WCL_15WCPU_BAT_41W_DC_TABLE[0] * 8);
					PowerLimit4Max = (DPL4_WCL_15WCPU_BAT_41W_DC_TABLE[0] * 8);
				}

				break;
			}
		}
		else
		{
			/* AC Mode */
			switch (u8Board_Id)
			{
			case PTL_H_15W_TI_UMA:
			case PTL_H_15W_RTK_UMA:
				if (u8CPU_ID == PTL_CPU_H404)
				{
					PowerLimit1TDP = (DPL1_PTL_H404CPU_Hybrid_ON_AC_TABLE[0] * 8);
					PowerLimit2Max = (DPL2_PTL_H404CPU_Hybrid_ON_AC_TABLE[0] * 8);
					PowerLimit4Max = (DPL4_PTL_H404CPU_Hybrid_ON_AC_TABLE[0] * 8);
				}
				else if (u8CPU_ID == PTL_CPU_H204)
				{
					PowerLimit1TDP = (DPL1_PTL_H204CPU_Hybrid_ON_AC_TABLE[0] * 8);
					PowerLimit2Max = (DPL2_PTL_H204CPU_Hybrid_ON_AC_TABLE[0] * 8);
					PowerLimit4Max = (DPL4_PTL_H204CPU_Hybrid_ON_AC_TABLE[0] * 8);
				}
				else
				{
					PowerLimit1TDP = (DPL1_PTL_H404CPU_Hybrid_ON_AC_TABLE[0] * 8);
					PowerLimit2Max = (DPL2_PTL_H404CPU_Hybrid_ON_AC_TABLE[0] * 8);
					PowerLimit4Max = (DPL4_PTL_H404CPU_Hybrid_ON_AC_TABLE[0] * 8);
				}

				break;

			case RPL_U_15W_TI_UMA:
			case RPL_U_15W_RTK_UMA:
			default:
				PowerLimit1TDP = (DPL1_RPL_15WCPU_Hybrid_ON_AC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_RPL_15WCPU_Hybrid_ON_AC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_RPL_15WCPU_Hybrid_ON_AC_TABLE[0] * 8);
				break;

			case RPL_H_45W_TI_UMA:
			case RPL_H_45W_RTK_UMA:
				PowerLimit1TDP = (DPL1_RPL_45WCPU_Hybrid_ON_AC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_RPL_45WCPU_Hybrid_ON_AC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_RPL_45WCPU_Hybrid_ON_AC_TABLE[0] * 8);
				break;

			case TWL_N_9W_TI_UMA:
			case TWL_N_9W_RTK_UMA:
				PowerLimit1TDP = (DPL1_TWL_9WCPU_Hybrid_ON_AC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_TWL_9WCPU_Hybrid_ON_AC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_TWL_9WCPU_Hybrid_ON_AC_TABLE[0] * 8);
				break;

			case TWL_N_15W_TI_UMA:
			case TWL_N_15W_RTK_UMA:
				PowerLimit1TDP = (DPL1_TWL_15WCPU_Hybrid_ON_AC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_TWL_15WCPU_Hybrid_ON_AC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_TWL_15WCPU_Hybrid_ON_AC_TABLE[0] * 8);
				break;

			case ARL_U_15W_TI_UMA:
			case ARL_U_15W_RTK_UMA:
				PowerLimit1TDP = (DPL1_ARL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_ARL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_ARL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[0] * 8);
				break;

			case ARL_H_45W_TI_UMA:
			case ARL_H_45W_RTK_UMA:
				PowerLimit1TDP = (DPL1_ARL_45WCPU_Hybrid_ON_AC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_ARL_45WCPU_Hybrid_ON_AC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_ARL_45WCPU_Hybrid_ON_AC_TABLE[0] * 8);
				break;

			case WCL_U_15W_TI_UMA:
			case WCL_U_15W_RTK_UMA:
				PowerLimit1TDP = (DPL1_WCL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[0] * 8);
				PowerLimit2Max = (DPL2_WCL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[0] * 8);
				PowerLimit4Max = (DPL4_WCL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[0] * 8);
				break;
			}
		}
	}

	u16PECI_PL1Watts = PowerLimit1TDP;
	u16PECI_PL2Watts = PowerLimit2Max;
	u16PECI_PL4Watts = PowerLimit4Max;

	for (Index=0; Index<4; Index++)
	{
		PECI_WPL1_Buffer[Index] = PowerLimit1TDP;
		PECI_WPL2_Buffer[Index] = PowerLimit2Max;
		PECI_WPL4_Buffer[Index] = PowerLimit4Max;
	}
}


void Set_PLx_OCP_Buff(void)
{
	// if in Non-ACPI Mode!!
	if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			/* DC Mode */
			switch (u8Board_Id)
			{
			case PTL_H_15W_TI_UMA:
			case PTL_H_15W_RTK_UMA:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (25 * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (25 * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (25 * 8);
				break;

			case RPL_U_15W_TI_UMA:
			case RPL_U_15W_RTK_UMA:
			default:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (15 * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (23 * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (25 * 8);
				break;

			case RPL_H_45W_TI_UMA:
			case RPL_H_45W_RTK_UMA:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (35 * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (40 * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (45 * 8);
				break;

			case TWL_N_9W_TI_UMA:
			case TWL_N_9W_RTK_UMA:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (15 * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (25 * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (25 * 8);
				break;

			case TWL_N_15W_TI_UMA:
			case TWL_N_15W_RTK_UMA:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (25 * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (25 * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (25 * 8);
				break;

			case ARL_U_15W_TI_UMA:
			case ARL_U_15W_RTK_UMA:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (15 * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (15 * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (15 * 8);
				break;

			case ARL_H_45W_TI_UMA:
			case ARL_H_45W_RTK_UMA:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (35 * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (45 * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (45 * 8);
				break;

			case WCL_U_15W_TI_UMA:
			case WCL_U_15W_RTK_UMA:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (15 * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (15 * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (15 * 8);
				break;
			}
		}
		else
		{
			/* AC Mode */
			switch (u8Board_Id)
			{
			case PTL_H_15W_TI_UMA:
			case PTL_H_15W_RTK_UMA:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (25 * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (25 * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (25 * 8);
				break;

			case RPL_U_15W_TI_UMA:
			case RPL_U_15W_RTK_UMA:
			default:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (25 * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (25 * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (25 * 8);
				break;

			case RPL_H_45W_TI_UMA:
			case RPL_H_45W_RTK_UMA:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (50 * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (50 * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (50 * 8);
				break;

			case TWL_N_9W_TI_UMA:
			case TWL_N_9W_RTK_UMA:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (15 * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (25 * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (25 * 8);
				break;

			case TWL_N_15W_TI_UMA:
			case TWL_N_15W_RTK_UMA:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (25 * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (25 * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (25 * 8);
				break;

			case ARL_U_15W_TI_UMA:
			case ARL_U_15W_RTK_UMA:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (15 * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (15 * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (15 * 8);
				break;

			case ARL_H_45W_TI_UMA:
			case ARL_H_45W_RTK_UMA:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (50 * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (50 * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (50 * 8);
				break;

			case WCL_U_15W_TI_UMA:
			case WCL_U_15W_RTK_UMA:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (15 * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (15 * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (15 * 8);
				break;
			}
		}
	}
	else
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			/* DC Mode */
			switch (u8Board_Id)
			{
			case PTL_H_15W_TI_UMA:
			case PTL_H_15W_RTK_UMA:
				if (u8CPU_ID == PTL_CPU_H404)
				{
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_PTL_H404CPU_DC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_PTL_H404CPU_DC_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_PTL_H404CPU_DC_TABLE[u8DPLX] * 8);
				}
				else if (u8CPU_ID == PTL_CPU_H204)
				{
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_PTL_H204CPU_DC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_PTL_H204CPU_DC_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_PTL_H204CPU_DC_TABLE[u8DPLX] * 8);
				}
				else
				{
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_PTL_H404CPU_DC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_PTL_H404CPU_DC_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_PTL_H404CPU_DC_TABLE[u8DPLX] * 8);
				}

				break;

			case RPL_U_15W_TI_UMA:
			case RPL_U_15W_RTK_UMA:
			default:
				if (u8SUITABLE_ADAPTER_ID == System_65W)
				{
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_RPL_15WCPU_BAT_68W_DC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_RPL_15WCPU_BAT_68W_DC_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_RPL_15WCPU_BAT_68W_DC_TABLE[u8DPLX] * 8);
				}
				else
				{
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_RPL_15WCPU_BAT_41W_DC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_RPL_15WCPU_BAT_41W_DC_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_RPL_15WCPU_BAT_41W_DC_TABLE[u8DPLX] * 8);
				}

				break;

			case RPL_H_45W_TI_UMA:
			case RPL_H_45W_RTK_UMA:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_RPL_45WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_RPL_45WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_RPL_45WCPU_DC_TABLE[u8DPLX] * 8);
				break;

			case TWL_N_9W_TI_UMA:
			case TWL_N_9W_RTK_UMA:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_TWL_9WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_TWL_9WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_TWL_9WCPU_DC_TABLE[u8DPLX] * 8);
				break;

			case TWL_N_15W_TI_UMA:
			case TWL_N_15W_RTK_UMA:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_TWL_15WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_TWL_15WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_TWL_15WCPU_DC_TABLE[u8DPLX] * 8);
				break;

			case ARL_U_15W_TI_UMA:
			case ARL_U_15W_RTK_UMA:
				if (u8SUITABLE_ADAPTER_ID == System_65W)
				{
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_ARL_15WCPU_BAT_68W_DC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_ARL_15WCPU_BAT_68W_DC_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_ARL_15WCPU_BAT_68W_DC_TABLE[u8DPLX] * 8);
				}
				else
				{
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_ARL_15WCPU_BAT_41W_DC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_ARL_15WCPU_BAT_41W_DC_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_ARL_15WCPU_BAT_41W_DC_TABLE[u8DPLX] * 8);
				}

				break;

			case ARL_H_45W_TI_UMA:
			case ARL_H_45W_RTK_UMA:
				PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_ARL_45WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_ARL_45WCPU_DC_TABLE[u8DPLX] * 8);
				PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_ARL_45WCPU_DC_TABLE[u8DPLX] * 8);
				break;

			case WCL_U_15W_TI_UMA:
			case WCL_U_15W_RTK_UMA:
				if (u8SUITABLE_ADAPTER_ID == System_65W)
				{
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_WCL_15WCPU_BAT_68W_DC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_WCL_15WCPU_BAT_68W_DC_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_WCL_15WCPU_BAT_68W_DC_TABLE[u8DPLX] * 8);
				}
				else
				{
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_WCL_15WCPU_BAT_41W_DC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_WCL_15WCPU_BAT_41W_DC_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_WCL_15WCPU_BAT_41W_DC_TABLE[u8DPLX] * 8);
				}

				break;
			}
		}
		else
		{
			/* AC Mode */
			if (IS_MASK_CLEAR(u8SYSTEM_STATUS, HybridBoostOff))
			{
				switch (u8Board_Id)
				{
				case PTL_H_15W_TI_UMA:
				case PTL_H_15W_RTK_UMA:
					if (u8CPU_ID == PTL_CPU_H404)
					{
						PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_PTL_H404CPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
						PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_PTL_H404CPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
						PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_PTL_H404CPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					}
					else if (u8CPU_ID == PTL_CPU_H204)
					{
						PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_PTL_H204CPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
						PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_PTL_H204CPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
						PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_PTL_H204CPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					}
					else
					{
						PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_PTL_H404CPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
						PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_PTL_H404CPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
						PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_PTL_H404CPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					}

					break;

				case RPL_U_15W_TI_UMA:
				case RPL_U_15W_RTK_UMA:
				default:
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_RPL_15WCPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_RPL_15WCPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_RPL_15WCPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					break;

				case RPL_H_45W_TI_UMA:
				case RPL_H_45W_RTK_UMA:
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_RPL_45WCPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_RPL_45WCPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_RPL_45WCPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					break;

				case TWL_N_9W_TI_UMA:
				case TWL_N_9W_RTK_UMA:
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_TWL_9WCPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_TWL_9WCPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_TWL_9WCPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					break;

				case TWL_N_15W_TI_UMA:
				case TWL_N_15W_RTK_UMA:
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_TWL_15WCPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_TWL_15WCPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_TWL_15WCPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					break;

				case ARL_U_15W_TI_UMA:
				case ARL_U_15W_RTK_UMA:
					if (u8SUITABLE_ADAPTER_ID == System_65W)
					{
						PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_ARL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
						PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_ARL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
						PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_ARL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					}
					else
					{
						PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_ARL_15WCPU_BAT_41W_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
						PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_ARL_15WCPU_BAT_41W_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
						PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_ARL_15WCPU_BAT_41W_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					}

					break;

				case ARL_H_45W_TI_UMA:
				case ARL_H_45W_RTK_UMA:
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_ARL_45WCPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_ARL_45WCPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_ARL_45WCPU_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					break;

				case WCL_U_15W_TI_UMA:
				case WCL_U_15W_RTK_UMA:
					if (u8SUITABLE_ADAPTER_ID == System_65W)
					{
						PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_WCL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
						PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_WCL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
						PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_WCL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					}
					else
					{
						PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_WCL_15WCPU_BAT_41W_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
						PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_WCL_15WCPU_BAT_41W_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
						PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_WCL_15WCPU_BAT_41W_Hybrid_ON_AC_TABLE[u8DPLX] * 8);
					}

					break;
				}
			}
			else
			{
				switch (u8Board_Id)
				{
				case PTL_H_15W_TI_UMA:
				case PTL_H_15W_RTK_UMA:
					if (u8CPU_ID == PTL_CPU_H404)
					{
						PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_PTL_H404CPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
						PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_PTL_H404CPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
						PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_PTL_H404CPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					}
					else if (u8CPU_ID == PTL_CPU_H204)
					{
						PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_PTL_H204CPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
						PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_PTL_H204CPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
						PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_PTL_H204CPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					}
					else
					{
						PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_PTL_H404CPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
						PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_PTL_H404CPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
						PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_PTL_H404CPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					}

					break;

				case RPL_U_15W_TI_UMA:
				case RPL_U_15W_RTK_UMA:
				default:
					if (u8SUITABLE_ADAPTER_ID == System_65W)
					{
						PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_RPL_15WCPU_BAT_68W_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
						PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_RPL_15WCPU_BAT_68W_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
						PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_RPL_15WCPU_BAT_68W_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					}
					else
					{
						PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_RPL_15WCPU_BAT_41W_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
						PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_RPL_15WCPU_BAT_41W_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
						PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_RPL_15WCPU_BAT_41W_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					}

					break;

				case RPL_H_45W_TI_UMA:
				case RPL_H_45W_RTK_UMA:
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_RPL_45WCPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_RPL_45WCPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_RPL_45WCPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					break;

				case TWL_N_9W_TI_UMA:
				case TWL_N_9W_RTK_UMA:
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_TWL_9WCPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_TWL_9WCPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_TWL_9WCPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					break;

				case TWL_N_15W_TI_UMA:
				case TWL_N_15W_RTK_UMA:
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_TWL_15WCPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_TWL_15WCPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_TWL_15WCPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					break;

				case ARL_U_15W_TI_UMA:
				case ARL_U_15W_RTK_UMA:
					if (u8SUITABLE_ADAPTER_ID == System_65W)
					{
						PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_ARL_15WCPU_BAT_68W_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
						PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_ARL_15WCPU_BAT_68W_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
						PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_ARL_15WCPU_BAT_68W_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					}
					else
					{
						PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_ARL_15WCPU_BAT_41W_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
						PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_ARL_15WCPU_BAT_41W_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
						PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_ARL_15WCPU_BAT_41W_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					}

					break;

				case ARL_H_45W_TI_UMA:
				case ARL_H_45W_RTK_UMA:
					PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_ARL_45WCPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_ARL_45WCPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_ARL_45WCPU_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					break;

				case WCL_U_15W_TI_UMA:
				case WCL_U_15W_RTK_UMA:
					if (u8SUITABLE_ADAPTER_ID == System_65W)
					{
						PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_WCL_15WCPU_BAT_68W_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
						PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_WCL_15WCPU_BAT_68W_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
						PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_WCL_15WCPU_BAT_68W_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					}
					else
					{
						PECI_WPL1_Buffer[PECI_OCP_Buffer_Index] = (DPL1_WCL_15WCPU_BAT_41W_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
						PECI_WPL2_Buffer[PECI_OCP_Buffer_Index] = (DPL2_WCL_15WCPU_BAT_41W_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
						PECI_WPL4_Buffer[PECI_OCP_Buffer_Index] = (DPL4_WCL_15WCPU_BAT_41W_Hybrid_OFF_AC_TABLE[u8DPLX] * 8);
					}

					break;
				}
			}
		}
	}
}

void SetCPUPLxSetting(void)
{
	UINT8 Index;

	// if in Non-ACPI Mode!!
	if (IS_MASK_CLEAR(u8SYS_MISC1, acpi_os))
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			/* DC Mode */
			switch (u8Board_Id)
			{
			case PTL_H_15W_TI_UMA:
			case PTL_H_15W_RTK_UMA:
				PowerLimit1TDP = (25 * 8);
				PowerLimit2Max = (25 * 8);
				PowerLimit4Max = (25 * 8);
				break;

			case RPL_U_15W_TI_UMA:
			case RPL_U_15W_RTK_UMA:
			default:
				PowerLimit1TDP = (15 * 8);
				PowerLimit2Max = (23 * 8);
				PowerLimit4Max = (25 * 8);
				break;

			case RPL_H_45W_TI_UMA:
			case RPL_H_45W_RTK_UMA:
				PowerLimit1TDP = (35 * 8);
				PowerLimit2Max = (40 * 8);
				PowerLimit4Max = (45 * 8);
				break;

			case TWL_N_9W_TI_UMA:
			case TWL_N_9W_RTK_UMA:
				PowerLimit1TDP = (15 * 8);
				PowerLimit2Max = (25 * 8);
				PowerLimit4Max = (25 * 8);
				break;

			case TWL_N_15W_TI_UMA:
			case TWL_N_15W_RTK_UMA:
				PowerLimit1TDP = (25 * 8);
				PowerLimit2Max = (25 * 8);
				PowerLimit4Max = (25 * 8);
				break;

			case ARL_U_15W_TI_UMA:
			case ARL_U_15W_RTK_UMA:
				PowerLimit1TDP = (15 * 8);
				PowerLimit2Max = (15 * 8);
				PowerLimit4Max = (15 * 8);
				break;

			case ARL_H_45W_TI_UMA:
			case ARL_H_45W_RTK_UMA:
				PowerLimit1TDP = (35 * 8);
				PowerLimit2Max = (45 * 8);
				PowerLimit4Max = (45 * 8);
				break;

			case WCL_U_15W_TI_UMA:
			case WCL_U_15W_RTK_UMA:
				PowerLimit1TDP = (15 * 8);
				PowerLimit2Max = (15 * 8);
				PowerLimit4Max = (15 * 8);
				break;
			}
		}
		else
		{
			/* AC Mode */
			switch (u8Board_Id)
			{
			case PTL_H_15W_TI_UMA:
			case PTL_H_15W_RTK_UMA:
				PowerLimit1TDP = (25 * 8);
				PowerLimit2Max = (25 * 8);
				PowerLimit4Max = (25 * 8);
				break;

			case RPL_U_15W_TI_UMA:
			case RPL_U_15W_RTK_UMA:
			default:
				PowerLimit1TDP = (25 * 8);
				PowerLimit2Max = (25 * 8);
				PowerLimit4Max = (25 * 8);
				break;

			case RPL_H_45W_TI_UMA:
			case RPL_H_45W_RTK_UMA:
				PowerLimit1TDP = (50 * 8);
				PowerLimit2Max = (50 * 8);
				PowerLimit4Max = (50 * 8);
				break;

			case TWL_N_9W_TI_UMA:
			case TWL_N_9W_RTK_UMA:
				PowerLimit1TDP = (15 * 8);
				PowerLimit2Max = (25 * 8);
				PowerLimit4Max = (25 * 8);
				break;

			case TWL_N_15W_TI_UMA:
			case TWL_N_15W_RTK_UMA:
				PowerLimit1TDP = (25 * 8);
				PowerLimit2Max = (25 * 8);
				PowerLimit4Max = (25 * 8);
				break;

			case ARL_U_15W_TI_UMA:
			case ARL_U_15W_RTK_UMA:
				PowerLimit1TDP = (15 * 8);
				PowerLimit2Max = (15 * 8);
				PowerLimit4Max = (15 * 8);
				break;

			case ARL_H_45W_TI_UMA:
			case ARL_H_45W_RTK_UMA:
				PowerLimit1TDP = (25 * 8);
				PowerLimit2Max = (25 * 8);
				PowerLimit4Max = (25 * 8);
				break;

			case WCL_U_15W_TI_UMA:
			case WCL_U_15W_RTK_UMA:
				PowerLimit1TDP = (15 * 8);
				PowerLimit2Max = (15 * 8);
				PowerLimit4Max = (15 * 8);
				break;
			}
		}
	}
	else
	{
		if ((IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in))||(u8SMART_ADAPTER_STATUS >= ADP_WMI_Small))
		{
			/* DC Mode */
			switch (u8Board_Id)
			{
			case PTL_H_15W_TI_UMA:
			case PTL_H_15W_RTK_UMA:
				if (u8CPU_ID == PTL_CPU_H404)
				{
					PowerLimit1TDP = (DPL1_PTL_H404CPU_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_PTL_H404CPU_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_PTL_H404CPU_DC_TABLE[u8DPLX_MIN] * 8);
				}
				else if (u8CPU_ID == PTL_CPU_H204)
				{
					PowerLimit1TDP = (DPL1_PTL_H204CPU_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_PTL_H204CPU_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_PTL_H204CPU_DC_TABLE[u8DPLX_MIN] * 8);
				}
				else
				{
					PowerLimit1TDP = (DPL1_PTL_H404CPU_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_PTL_H404CPU_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_PTL_H404CPU_DC_TABLE[u8DPLX_MIN] * 8);
				}

				break;

			case RPL_U_15W_TI_UMA:
			case RPL_U_15W_RTK_UMA:
			default:
				if (u8SUITABLE_ADAPTER_ID == System_65W)
				{
					PowerLimit1TDP = (DPL1_RPL_15WCPU_BAT_68W_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_RPL_15WCPU_BAT_68W_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_RPL_15WCPU_BAT_68W_DC_TABLE[u8DPLX_MIN] * 8);
				}
				else
				{
					PowerLimit1TDP = (DPL1_RPL_15WCPU_BAT_41W_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_RPL_15WCPU_BAT_41W_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_RPL_15WCPU_BAT_41W_DC_TABLE[u8DPLX_MIN] * 8);
				}

				break;

			case RPL_H_45W_TI_UMA:
			case RPL_H_45W_RTK_UMA:
				PowerLimit1TDP = (DPL1_RPL_45WCPU_DC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_RPL_45WCPU_DC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_RPL_45WCPU_DC_TABLE[u8DPLX_MIN] * 8);
				break;

			case TWL_N_9W_TI_UMA:
			case TWL_N_9W_RTK_UMA:
				PowerLimit1TDP = (DPL1_TWL_9WCPU_DC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_TWL_9WCPU_DC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_TWL_9WCPU_DC_TABLE[u8DPLX_MIN] * 8);
				break;

			case TWL_N_15W_TI_UMA:
			case TWL_N_15W_RTK_UMA:
				PowerLimit1TDP = (DPL1_TWL_15WCPU_DC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_TWL_15WCPU_DC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_TWL_15WCPU_DC_TABLE[u8DPLX_MIN] * 8);
				break;

			case ARL_U_15W_TI_UMA:
			case ARL_U_15W_RTK_UMA:
				if (u8SUITABLE_ADAPTER_ID == System_65W)
				{
					PowerLimit1TDP = (DPL1_ARL_15WCPU_BAT_68W_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_ARL_15WCPU_BAT_68W_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_ARL_15WCPU_BAT_68W_DC_TABLE[u8DPLX_MIN] * 8);
				}
				else
				{
					PowerLimit1TDP = (DPL1_ARL_15WCPU_BAT_41W_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_ARL_15WCPU_BAT_41W_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_ARL_15WCPU_BAT_41W_DC_TABLE[u8DPLX_MIN] * 8);
				}

				break;

			case ARL_H_45W_TI_UMA:
			case ARL_H_45W_RTK_UMA:
				PowerLimit1TDP = (DPL1_ARL_45WCPU_DC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_ARL_45WCPU_DC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_ARL_45WCPU_DC_TABLE[u8DPLX_MIN] * 8);
				break;

			case WCL_U_15W_TI_UMA:
			case WCL_U_15W_RTK_UMA:
				if (u8SUITABLE_ADAPTER_ID == System_65W)
				{
					PowerLimit1TDP = (DPL1_WCL_15WCPU_BAT_68W_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_WCL_15WCPU_BAT_68W_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_WCL_15WCPU_BAT_68W_DC_TABLE[u8DPLX_MIN] * 8);
				}
				else
				{
					PowerLimit1TDP = (DPL1_WCL_15WCPU_BAT_41W_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_WCL_15WCPU_BAT_41W_DC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_WCL_15WCPU_BAT_41W_DC_TABLE[u8DPLX_MIN] * 8);
				}

				break;
			}
		}
		else
		{
			/* AC Mode */
			switch (u8Board_Id)
			{
			case PTL_H_15W_TI_UMA:
			case PTL_H_15W_RTK_UMA:
				if (u8CPU_ID == PTL_CPU_H404)
				{
					PowerLimit1TDP = (DPL1_PTL_H404CPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_PTL_H404CPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_PTL_H404CPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				}
				else if (u8CPU_ID == PTL_CPU_H204)
				{
					PowerLimit1TDP = (DPL1_PTL_H204CPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_PTL_H204CPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_PTL_H204CPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				}
				else
				{
					PowerLimit1TDP = (DPL1_PTL_H404CPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_PTL_H404CPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_PTL_H404CPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				}

				break;

			case RPL_U_15W_TI_UMA:
			case RPL_U_15W_RTK_UMA:
			default:
				PowerLimit1TDP = (DPL1_RPL_15WCPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_RPL_15WCPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_RPL_15WCPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				break;

			case RPL_H_45W_TI_UMA:
			case RPL_H_45W_RTK_UMA:
				PowerLimit1TDP = (DPL1_RPL_45WCPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_RPL_45WCPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_RPL_45WCPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				break;

			case TWL_N_9W_TI_UMA:
			case TWL_N_9W_RTK_UMA:
				PowerLimit1TDP = (DPL1_TWL_9WCPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_TWL_9WCPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_TWL_9WCPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				break;

			case TWL_N_15W_TI_UMA:
			case TWL_N_15W_RTK_UMA:
				PowerLimit1TDP = (DPL1_TWL_15WCPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_TWL_15WCPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_TWL_15WCPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				break;

			case ARL_U_15W_TI_UMA:
			case ARL_U_15W_RTK_UMA:
				if (u8SUITABLE_ADAPTER_ID == System_65W)
				{
					PowerLimit1TDP = (DPL1_ARL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_ARL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_ARL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				}
				else
				{
					PowerLimit1TDP = (DPL1_ARL_15WCPU_BAT_41W_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_ARL_15WCPU_BAT_41W_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_ARL_15WCPU_BAT_41W_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				}

				break;

			case ARL_H_45W_TI_UMA:
			case ARL_H_45W_RTK_UMA:
				PowerLimit1TDP = (DPL1_ARL_45WCPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit2Max = (DPL2_ARL_45WCPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				PowerLimit4Max = (DPL4_ARL_45WCPU_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				break;

			case WCL_U_15W_TI_UMA:
			case WCL_U_15W_RTK_UMA:
				if (u8SUITABLE_ADAPTER_ID == System_65W)
				{
					PowerLimit1TDP = (DPL1_WCL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_WCL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_WCL_15WCPU_BAT_68W_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				}
				else
				{
					PowerLimit1TDP = (DPL1_WCL_15WCPU_BAT_41W_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit2Max = (DPL2_WCL_15WCPU_BAT_41W_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
					PowerLimit4Max = (DPL4_WCL_15WCPU_BAT_41W_Hybrid_ON_AC_TABLE[u8DPLX_MIN] * 8);
				}

				break;
			}
		}
	}

	u16PECI_PL1Watts = PowerLimit1TDP;
	u16PECI_PL2Watts = PowerLimit2Max;
	u16PECI_PL4Watts = PowerLimit4Max;

	for (Index = 0; Index < 4; Index++)
	{
		PECI_WPL1_Buffer[Index] = PowerLimit1TDP;
		PECI_WPL2_Buffer[Index] = PowerLimit2Max;
		PECI_WPL4_Buffer[Index] = PowerLimit4Max;
	}
}


/*
 * Setup GPU D-stae
 */
#if (PLATFORM_ID==INTEL_PLATFORM)
void SetupGPUDxState(void)
{
	switch (u8DPLX)
	{
	case 0:
		if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD1;
		}
		else
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD2;
		}

		break;

	case 1:
		if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD1;
		}
		else
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD2;
		}

		break;

	case 2:
		if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD1;
		}
		else
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD2;
		}

		break;

	case 3:
		if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD2;
		}
		else
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD3;
		}

		break;

	case 4:
		if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD2;
		}
		else
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD4;
		}

		break;

	case 5:
		if (IS_MASK_SET(u8POWER_FLAG1,adapter_in))
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD5;
		}
		else
		{
			GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD5;
		}

		break;

	case 6:
		GPU_Dx_Data_Buf[F_PECI_OCP_Index] = 0xD5;
		SET_MASK(u8SYS_MISC2,gpu_ocp_protect);
		break;

	default:
		break;
	}

	//gpu_set_dx_buffer();
}

void IntelSetSystemPowerState(UINT8 table_id)
{
#if (PLATFORM_ID == INTEL_PLATFORM)
	u8PState_Table_Id = table_id;

	if (IS_MASK_SET(u8BIOS_OPTION_MODE, thermal_factory_mode))
	{
		u8DPLX_MIN = DPLX_PERFORMANCE;
	}
	else
	{
		if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))
		{
			switch (u8SMART_ADAPTER_STATUS)
			{
			case ADP_WMI_Light:
				u8DPLX_MIN = DPLX_AC_LIGHT;
				break;

			case ADP_WMI_Small :	/* DC Mode */
			case ADP_WMI_Unknow :
				u8DPLX_MIN = DPLX_DC_MODE;
				break;

			case ADP_WMI_Regular:
			default:
#if (HP_GAMING_MODEL)
				if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE, thermal_factory_mode))
				{
					if (IS_MASK_CLEAR(u8HP_OGH_FLAG, HP_OGH_is_Existed))
					{
						/* ADP_WMI_Regular Adapter and control by default */
						u8DPLX_MIN = DPLX_NO_OGH_HPCC;
					}
					else
					{
						/* ADP_WMI_Regular Adapter and control by OGH */
						switch (u8THERMAL_MODE & 0x0F)
						{
						case balance_mode :
							u8DPLX_MIN = DPLX_BALANCE;
							break;

						case performance_mode :
						case extreme_mode :
							u8DPLX_MIN = DPLX_PERFORMANCE;
							break;

						default:
							u8DPLX_MIN = DPLX_NO_OGH_HPCC;
							break;
						}
					}
				}
				else
				{
					u8DPLX_MIN = DPLX_PERFORMANCE;
				}

#else
				u8DPLX_MIN = DPLX_INITIAL;
#endif
				break;
			}
		}
		else
		{
			/* DC mode. */
			u8DPLX_MIN = DPLX_DC_MODE;
		}
	}

	//RamDebug(0xFA);
	//RamDebug(u8PState_Table_Id);
	//RamDebug(u8DPLX_MIN);
	SetCPUPLxSetting();
#endif
}

#endif	/* end of (PLATFORM_ID==INTEL_PLATFORM) */

void PECI_Dynamic_Set(void)
{
	switch (u8Board_Id)
	{
	case TWL_N_9W_TI_UMA:
	case TWL_N_9W_RTK_UMA:
	default:
		u16PL1_HiLimit_Watt = (15*8);
		u16PL1_LoLimit_Watt = (9*8);
		u8Thermistor_Temp_HiLimit = 72;
		u8Thermistor_Temp_LoLimit = 53;
		break;

	case TWL_N_15W_TI_UMA:
	case TWL_N_15W_RTK_UMA:
		u16PL1_HiLimit_Watt = (25*8);
		u16PL1_LoLimit_Watt = (15*8);
		u8Thermistor_Temp_HiLimit = 72;
		u8Thermistor_Temp_LoLimit = 53;
		break;

	case RPL_U_15W_TI_UMA:
	case RPL_U_15W_RTK_UMA:
		u16PL1_HiLimit_Watt = (25*8);
		u16PL1_LoLimit_Watt = (15*8);
		u8Thermistor_Temp_HiLimit = 72;
		u8Thermistor_Temp_LoLimit = 53;
		break;

	case RPL_H_45W_TI_UMA:
	case RPL_H_45W_RTK_UMA:
		u16PL1_HiLimit_Watt = (45*8);
		u16PL1_LoLimit_Watt = (35*8);
		u8Thermistor_Temp_HiLimit = 75;
		u8Thermistor_Temp_LoLimit = 53;
		break;

	case PTL_H_15W_TI_UMA:
	case PTL_H_15W_RTK_UMA:
		u16PL1_HiLimit_Watt = (25*8);
		u16PL1_LoLimit_Watt = (15*8);
		u8Thermistor_Temp_HiLimit = 72;
		u8Thermistor_Temp_LoLimit = 53;
		break;

	case ARL_U_15W_TI_UMA:
	case ARL_U_15W_RTK_UMA:
		u16PL1_HiLimit_Watt = (25*8);
		u16PL1_LoLimit_Watt = (15*8);
		u8Thermistor_Temp_HiLimit = 72;
		u8Thermistor_Temp_LoLimit = 53;
		break;

	case ARL_H_45W_TI_UMA:
	case ARL_H_45W_RTK_UMA:
		u16PL1_HiLimit_Watt = (45*8);
		u16PL1_LoLimit_Watt = (35*8);
		u8Thermistor_Temp_HiLimit = 75;
		u8Thermistor_Temp_LoLimit = 53;
		break;

	case WCL_U_15W_TI_UMA:
	case WCL_U_15W_RTK_UMA:
		u16PL1_HiLimit_Watt = (25*8);
		u16PL1_LoLimit_Watt = (15*8);
		u8Thermistor_Temp_HiLimit = 72;
		u8Thermistor_Temp_LoLimit = 53;
		break;
	}
}

UINT8 PECI_Dynamic_Temp(void)
{
	return u8THERMISTOR1_TEMP;	//TM6
}


#endif // (SEPARATE_POWER_LIMIT)
