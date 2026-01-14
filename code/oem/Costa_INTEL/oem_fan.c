/*
 * TITLE: OEM_FAN.C - Fan Device Manager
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


/*
 * Local Parameter Process Definition
 */
#define DEBUG_EC_FAN			FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_FAN)
	#define ECFAN_RamDebug(x)		RamDebug(x)
#else
	#define ECFAN_RamDebug(x)   	{}
#endif


#define NUM_FAN_FAIL_CHECK			15

const UINT8 GSTemp_CoolerTb[5]= {5,5,5,5,5};
const UINT8 GSTemp_CoolerTb_Y63[5]= {3,3,3,3,3};
const UINT8 GSTemp_QuieterTb[5]= {10,10,7,4,1};

#if (PROJECT_PLATFORM == OB3_PTL)
//===========================================================================
//              Fan table 1
//===========================================================================
/*
 * PTL-H 15W 16"
 */
const thermal ThermalTable1_PTL_15W_16Inch[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,  99,   0,   0,  43,   0,  24,  00  }, // Level 0
	{   0,  99,   0,   0,  47,  38,  26,  00  }, // Level 1
	{   0,  99,   0,   0,  49,  40,  29,  00  }, // Level 2
	{   0,  99,   0,   0,  51,  42,  31,  00  }, // Level 3
	{  58,  48,   0,   0,  53,  45,  33,  00  }, // Level 4
	{  80,  52,   0,   0,  72,  48,  37,  00  }, // Level 5
	{  90,  74,   0,   0,  75,  60,  40,  00  }, // Level 6
	{ 127,  80,   0,   0, 127,  65,  42,  00  }, // Level 7
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 8
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 9
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 10
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 11
};
/*
 * PTL-H 15W 17"
 */
const thermal ThermalTable1_PTL_15W_17Inch[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,  99,   0,   0,  44,   0,  23,  00  }, // Level 0
	{   0,  99,   0,   0,  46,  42,  23,  00  }, // Level 1
	{   0,  99,   0,   0,  48,  44,  25,  00  }, // Level 2
	{  	0,  99,   0,   0,  50,  46,  27,  00  }, // Level 3
	{   0,  99,   0,   0,  52,  48,  30,  00  }, // Level 4
	{  65,  50,   0,   0,  54,  50,  33,  00  }, // Level 5
	{  67,  63,   0,   0,  56,  52,  36,  00  }, // Level 6
	{  80,  65,   0,   0,  62,  54,  40,  00  }, // Level 7
	{ 127,  74,   0,   0, 127,  60,  43,  00  }, // Level 8
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 9
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 10
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 11
};
#endif

#if (PROJECT_PLATFORM == OB3_RPL)
//===========================================================================
//              Fan table 1
//===========================================================================
/*
 * RPL-U 15W 16"
 */
const thermal ThermalTable1_RPL_15W_16Inch[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,  99,   0,   0,  44,   0,  24,  00  }, // Level 0
	{   0,  99,   0,   0,  47,  38,  26,  00  }, // Level 1
	{   0,  99,   0,   0,  49,  40,  29,  00  }, // Level 2
	{  	0,  99,   0,   0,  51,  42,  31,  00  }, // Level 3
	{  58,  48,   0,   0,  53,  45,  33,  00  }, // Level 4
	{  75,  52,   0,   0,  72,  48,  37,  00  }, // Level 5
	{  85,  65,   0,   0,  75,  60,  40,  00  }, // Level 6
	{ 127,  75,   0,   0, 127,  65,  42,  00  }, // Level 7
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 8
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 9
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 10
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 11
};

/*
 * RPL-U 15W 17"
 */
const thermal ThermalTable1_RPL_15W_17Inch[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,  99,   0,   0,  44,   0,  23,  00  }, // Level 0
	{   0,  99,   0,   0,  46,  42,  23,  00  }, // Level 1
	{   0,  99,   0,   0,  47,  44,  25,  00  }, // Level 2
	{  	0,  99,   0,   0,  50,  45,  27,  00  }, // Level 3
	{   0,  99,   0,   0,  53,  48,  30,  00  }, // Level 4
	{  65,  59,   0,   0,  54,  51,  33,  00  }, // Level 5
	{  68,  62,   0,   0,  57,  52,  36,  00  }, // Level 6
	{  90,  65,   0,   0,  71,  55,  40,  00  }, // Level 7
	{ 127,  85,   0,   0, 127,  69,  43,  00  }, // Level 8
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 9
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 10
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 11
};

/*
 * RPL-H 45W
 */
const thermal ThermalTable1_RPL_45W[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,  99,   0,   0,  47,   0,  29,  0  }, // Level 0
	{   0,  99,   0,   0,  49,  43,  29,  0  }, // Level 1
	{   0,  99,   0,   0,  51,  45,  29,  31  }, // Level 2
	{  	0,  99,   0,   0,  53,  47,  31,  33  }, // Level 3
	{  65,  55,   0,   0,  55,  49,  33,  36  }, // Level 4
	{  70,  60,   0,   0,  57,  51,  36,  40  }, // Level 5
	{  75,  65,   0,   0,  59,  53,  41,  44  }, // Level 6
	{  80,  70,   0,   0,  61,  55,  44,  48  }, // Level 7
	{ 127,  75,   0,   0, 127,  57,  48,  52  }, // Level 8
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 9
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 10
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 11
};
#endif

#if (PROJECT_PLATFORM == OB3_TWL)
//===========================================================================
//              Fan table 1
//===========================================================================
/*
 * TWL-N 9W 16"
 */
const thermal ThermalTable1_TWL_9W_16Inch[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,  99,   0,   0,  47,   0,  24,  00  }, // Level 0
	{   0,  99,   0,   0,  53,  44,  26,  00  }, // Level 1
	{   0,  99,   0,   0,  57,  47,  29,  00  }, // Level 2
	{  	0,  99,   0,   0,  59,  51,  31,  00  }, // Level 3
	{  58,  48,   0,   0,  61,  54,  33,  00  }, // Level 4
	{  75,  52,   0,   0,  72,  57,  37,  00  }, // Level 5
	{  85,  65,   0,   0,  75,  60,  40,  00  }, // Level 6
	{ 127,  75,   0,   0, 127,  65,  42,  00  }, // Level 7
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 8
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 9
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 10
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 11
};

/*
 * TWL-N 15W 16"
 */
const thermal ThermalTable1_TWL_15W_16Inch[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,  99,   0,   0,  47,   0,  24,  00  }, // Level 0
	{   0,  99,   0,   0,  53,  44,  26,  00  }, // Level 1
	{   0,  99,   0,   0,  57,  47,  29,  00  }, // Level 2
	{  	0,  99,   0,   0,  59,  51,  31,  00  }, // Level 3
	{  58,  48,   0,   0,  61,  54,  33,  00  }, // Level 4
	{  75,  52,   0,   0,  72,  57,  37,  00  }, // Level 5
	{  85,  65,   0,   0,  75,  60,  40,  00  }, // Level 6
	{ 127,  75,   0,   0, 127,  65,  42,  00  }, // Level 7
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 8
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 9
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 10
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 11
};

/*
 * TWL-N 9W 17"
 */
const thermal ThermalTable1_TWL_9W_17Inch[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,  99,   0,   0,  44,   0,  23,  00  }, // Level 0
	{   0,  99,   0,   0,  46,  42,  23,  00  }, // Level 1
	{   0,  99,   0,   0,  48,  44,  25,  00  }, // Level 2
	{  	0,  99,   0,   0,  50,  46,  27,  00  }, // Level 3
	{   0,  99,   0,   0,  52,  48,  30,  00  }, // Level 4
	{  55,  51,   0,   0,  54,  50,  33,  00  }, // Level 5
	{  76,  53,   0,   0,  66,  52,  36,  00  }, // Level 6
	{ 127,  74,   0,   0, 127,  64,  40,  00  }, // Level 7
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 8
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 9
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 10
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 11
};

/*
 * TWL-N 15W 17"
 */
const thermal ThermalTable1_TWL_15W_17Inch[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,  99,   0,   0,  50,   0,  23,  00  }, // Level 0
	{   0,  99,   0,   0,  54,  48,  23,  00  }, // Level 1
	{   0,  99,   0,   0,  56,  52,  25,  00  }, // Level 2
	{  	0,  99,   0,   0,  58,  54,  27,  00  }, // Level 3
	{   0,  99,   0,   0,  60,  56,  30,  00  }, // Level 4
	{  66,  58,   0,   0,  62,  58,  33,  00  }, // Level 5
	{  71,  63,   0,   0,  64,  60,  36,  00  }, // Level 6
	{  76,  68,   0,   0,  71,  62,  40,  00  }, // Level 7
	{ 127,  73,   0,   0, 127,  67,  43,  00  }, // Level 8
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 9
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 10
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 11
};
#endif

#if (PROJECT_PLATFORM == OB3_ARL)
//===========================================================================
//              Fan table 1
//===========================================================================
/*
 * ARL-H 15W 16"
 */
const thermal ThermalTable1_ARL_15W_16Inch[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,  99,   0,   0,  44,   0,  24,  00  }, // Level 0
	{   0,  99,   0,   0,  47,  38,  26,  00  }, // Level 1
	{   0,  99,   0,   0,  49,  40,  29,  00  }, // Level 2
	{  	0,  99,   0,   0,  51,  42,  31,  00  }, // Level 3
	{  58,  48,   0,   0,  53,  45,  33,  00  }, // Level 4
	{  75,  52,   0,   0,  72,  48,  37,  00  }, // Level 5
	{  85,  65,   0,   0,  75,  60,  40,  00  }, // Level 6
	{ 127,  75,   0,   0, 127,  65,  42,  00  }, // Level 7
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 8
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 9
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 10
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 11
};
/*
 * ARL-H 15W 17"
 */
const thermal ThermalTable1_ARL_15W_17Inch[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,  99,   0,   0,  44,   0,  23,  00  }, // Level 0
	{   0,  99,   0,   0,  46,  42,  23,  00  }, // Level 1
	{   0,  99,   0,   0,  47,  44,  25,  00  }, // Level 2
	{  	0,  99,   0,   0,  50,  45,  27,  00  }, // Level 3
	{   0,  99,   0,   0,  53,  48,  30,  00  }, // Level 4
	{  65,  59,   0,   0,  54,  51,  33,  00  }, // Level 5
	{  67,  62,   0,   0,  57,  52,  36,  00  }, // Level 6
	{  90,  65,   0,   0,  71,  55,  40,  00  }, // Level 7
	{ 127,  85,   0,   0, 127,  69,  43,  00  }, // Level 8
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 9
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 10
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 11
};
/*
 * ARL-H 45W
 */
const thermal ThermalTable1_ARL_45W[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,  99,   0,   0,  47,   0,  29,  00  }, // Level 0
	{   0,  99,   0,   0,  49,  41,  29,  00  }, // Level 1
	{   0,  99,   0,   0,  51,  43,  29,  31  }, // Level 2
	{  	0,  99,   0,   0,  53,  45,  31,  33  }, // Level 3
	{  65,  55,   0,   0,  55,  47,  33,  36  }, // Level 4
	{  70,  60,   0,   0,  57,  49,  36,  40  }, // Level 5
	{  75,  65,   0,   0,  59,  51,  41,  44  }, // Level 6
	{  80,  70,   0,   0,  61,  53,  44,  48  }, // Level 7
	{ 127,  75,   0,   0, 127,  55,  48,  52  }, // Level 8
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 9
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 10
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 11
};
#endif

#if (PROJECT_PLATFORM == OB3_WCL)
//===========================================================================
//              Fan table 1
//===========================================================================
/*
 * WCL-H 15W 16"
 */
const thermal ThermalTable1_WCL_15W_16Inch[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,  99,   0,   0,  44,   0,  24,  00  }, // Level 0
	{   0,  99,   0,   0,  47,  38,  26,  00  }, // Level 1
	{   0,  99,   0,   0,  49,  40,  29,  00  }, // Level 2
	{  	0,  99,   0,   0,  51,  42,  31,  00  }, // Level 3
	{  58,  48,   0,   0,  53,  45,  33,  00  }, // Level 4
	{  75,  52,   0,   0,  72,  48,  37,  00  }, // Level 5
	{  85,  65,   0,   0,  75,  60,  40,  00  }, // Level 6
	{ 127,  75,   0,   0, 127,  65,  42,  00  }, // Level 7
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 8
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 9
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 10
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 11
};
/*
 * WCL-H 15W 17"
 */
const thermal ThermalTable1_WCL_15W_17Inch[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,  99,   0,   0,  45,   0,  23,  00  }, // Level 0
	{   0,  99,   0,   0,  47,  43,  23,  00  }, // Level 1
	{   0,  99,   0,   0,  49,  45,  25,  00  }, // Level 2
	{  	0,  99,   0,   0,  51,  47,  27,  00  }, // Level 3
	{   0,  99,   0,   0,  53,  49,  30,  00  }, // Level 4
	{  69,  60,   0,   0,  55,  51,  33,  00  }, // Level 5
	{  75,  67,   0,   0,  59,  53,  36,  00  }, // Level 6
	{  86,  73,   0,   0,  69,  57,  40,  00  }, // Level 7
	{ 127,  84,   0,   0, 127,  67,  43,  00  }, // Level 8
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 9
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 10
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 11
};
#endif
//===========================================================================
//              Fan table 1
//===========================================================================
/*
 * For Fan1 full speed
 */
const thermal ThermalTable1_FullSpeed[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,   0,   0,   0,   0,   0,  48,  51  }, // Level 0
	{   0,   0,   0,   0,   0,   0,  48,  51  }, // Level 1
	{   0,   0,   0,   0,   0,   0,  48,  51  }, // Level 2
	{   0,   0,   0,   0,   0,   0,  48,  51  }, // Level 3
	{ 127,   0, 127,   0, 127,   0,  48,  51  }, // Level 4
	{ 127, 127, 127, 127, 127, 127,  48,  51  }, // Level 5
	{ 127, 127, 127, 127, 127, 127,  48,  51  }, // Level 6
	{ 127, 127, 127, 127, 127, 127,  48,  51  }, // Level 7
	{ 127, 127, 127, 127, 127, 127,  48,  51  }, // Level 8
	{ 127, 127, 127, 127, 127, 127,  48,  51  }, // Level 9
	{ 127, 127, 127, 127, 127, 127,  48,  51  }, // Level 10
	{ 127, 127, 127, 127, 127, 127,  48,  51  }, // Level 11
};

//===========================================================================
//              Fan table 2
//===========================================================================
/*
 * For UMA only SKU
 */
const thermal ThermalTable2_UMA_Only[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 0
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 1
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 2
	{  	0,   0,   0,   0,   0,   0,  00,  00  }, // Level 3
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 4
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 5
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 6
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 7
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 8
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 9
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 10
	{   0,   0,   0,   0,   0,   0,  00,  00  }, // Level 11
};

/*
 * For Fan2 full speed
 */
const thermal ThermalTable2_FullSpeed[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,   0,   0,   0,   0,   0,  48,  51  }, // Level 0
	{   0,   0,   0,   0,   0,   0,  48,  51  }, // Level 1
	{   0,   0,   0,   0,   0,   0,  48,  51  }, // Level 2
	{   0,   0,   0,   0,   0,   0,  48,  51  }, // Level 3
	{ 127,   0, 127,   0, 127,   0,  48,  51  }, // Level 4
	{ 127, 127, 127, 127, 127, 127,  48,  51  }, // Level 5
	{ 127, 127, 127, 127, 127, 127,  48,  51  }, // Level 6
	{ 127, 127, 127, 127, 127, 127,  48,  51  }, // Level 7
	{ 127, 127, 127, 127, 127, 127,  48,  51  }, // Level 8
	{ 127, 127, 127, 127, 127, 127,  48,  51  }, // Level 9
	{ 127, 127, 127, 127, 127, 127,  48,  51  }, // Level 10
	{ 127, 127, 127, 127, 127, 127,  48,  51  }, // Level 11
};

/*
 * Smart Fan control table setting
 */
const sthermalVars asthermalVarsTable01[]=
{
	{ &u8CPUTbl_Fan1On_Step1,  &u8CPUTbl_Fan1Off_Step1, &u8VGATbl_Fan1On_Step1, &u8VGATbl_Fan1Off_Step1, &u8CPUTbl_Fan1RPM_Step1, &u8VGATbl_Fan1RPM_Step1   },  // Level 0
	{ &u8CPUTbl_Fan1On_Step2,  &u8CPUTbl_Fan1Off_Step2, &u8VGATbl_Fan1On_Step2, &u8VGATbl_Fan1Off_Step2, &u8CPUTbl_Fan1RPM_Step2, &u8VGATbl_Fan1RPM_Step2   },  // Level 1
	{ &u8CPUTbl_Fan1On_Step3,  &u8CPUTbl_Fan1Off_Step3, &u8VGATbl_Fan1On_Step3, &u8VGATbl_Fan1Off_Step3, &u8CPUTbl_Fan1RPM_Step3, &u8VGATbl_Fan1RPM_Step3   },  // Level 2
	{ &u8CPUTbl_Fan1On_Step4,  &u8CPUTbl_Fan1Off_Step4, &u8VGATbl_Fan1On_Step4, &u8VGATbl_Fan1Off_Step4, &u8CPUTbl_Fan1RPM_Step4, &u8VGATbl_Fan1RPM_Step4   },  // Level 3
	{ &u8CPUTbl_Fan1On_Step5,  &u8CPUTbl_Fan1Off_Step5, &u8VGATbl_Fan1On_Step5, &u8VGATbl_Fan1Off_Step5, &u8CPUTbl_Fan1RPM_Step5, &u8VGATbl_Fan1RPM_Step5   },  // Level 4
	{ &u8CPUTbl_Fan1On_Step6,  &u8CPUTbl_Fan1Off_Step6, &u8VGATbl_Fan1On_Step6, &u8VGATbl_Fan1Off_Step6, &u8CPUTbl_Fan1RPM_Step6, &u8VGATbl_Fan1RPM_Step6   },  // Level 5
	{ &u8CPUTbl_Fan1On_Step7,  &u8CPUTbl_Fan1Off_Step7, &u8VGATbl_Fan1On_Step7, &u8VGATbl_Fan1Off_Step7, &u8CPUTbl_Fan1RPM_Step7, &u8VGATbl_Fan1RPM_Step7   },  // Level 6
	{ &u8CPUTbl_Fan1On_Step8,  &u8CPUTbl_Fan1Off_Step8, &u8VGATbl_Fan1On_Step8, &u8VGATbl_Fan1Off_Step8, &u8CPUTbl_Fan1RPM_Step8, &u8VGATbl_Fan1RPM_Step8   },  // Level 7
	{ &u8CPUTbl_Fan1On_Step9,  &u8CPUTbl_Fan1Off_Step9, &u8VGATbl_Fan1On_Step9, &u8VGATbl_Fan1Off_Step9, &u8CPUTbl_Fan1RPM_Step9, &u8VGATbl_Fan1RPM_Step9   },  // Level 8
	{ &u8CPUTbl_Fan1On_Step10, &u8CPUTbl_Fan1Off_Step10,&u8VGATbl_Fan1On_Step10,&u8VGATbl_Fan1Off_Step10,&u8CPUTbl_Fan1RPM_Step10,&u8VGATbl_Fan1RPM_Step10  },  // Level 9
	{ &u8CPUTbl_Fan1On_Step11, &u8CPUTbl_Fan1Off_Step11,&u8VGATbl_Fan1On_Step11,&u8VGATbl_Fan1Off_Step11,&u8CPUTbl_Fan1RPM_Step11,&u8VGATbl_Fan1RPM_Step11  },  // Level 10
	{ &u8CPUTbl_Fan1On_Step12, &u8CPUTbl_Fan1Off_Step12,&u8VGATbl_Fan1On_Step12,&u8VGATbl_Fan1Off_Step12,&u8CPUTbl_Fan1RPM_Step12,&u8VGATbl_Fan1RPM_Step12  },  // Level 11
};

const sthermalVars asthermalVarsTable02[]=
{
	{ &u8CPUTbl_Fan2On_Step1,  &u8CPUTbl_Fan2Off_Step1, &u8VGATbl_Fan2On_Step1,  &u8VGATbl_Fan2Off_Step1, &u8CPUTbl_Fan2RPM_Step1, &u8VGATbl_Fan2RPM_Step1   },  // Level 0
	{ &u8CPUTbl_Fan2On_Step2,  &u8CPUTbl_Fan2Off_Step2, &u8VGATbl_Fan2On_Step2,  &u8VGATbl_Fan2Off_Step2, &u8CPUTbl_Fan2RPM_Step2, &u8VGATbl_Fan2RPM_Step2   },  // Level 1
	{ &u8CPUTbl_Fan2On_Step3,  &u8CPUTbl_Fan2Off_Step3, &u8VGATbl_Fan2On_Step3,  &u8VGATbl_Fan2Off_Step3, &u8CPUTbl_Fan2RPM_Step3, &u8VGATbl_Fan2RPM_Step3   },  // Level 2
	{ &u8CPUTbl_Fan2On_Step4,  &u8CPUTbl_Fan2Off_Step4, &u8VGATbl_Fan2On_Step4,  &u8VGATbl_Fan2Off_Step4, &u8CPUTbl_Fan2RPM_Step4, &u8VGATbl_Fan2RPM_Step4   },  // Level 3
	{ &u8CPUTbl_Fan2On_Step5,  &u8CPUTbl_Fan2Off_Step5, &u8VGATbl_Fan2On_Step5,  &u8VGATbl_Fan2Off_Step5, &u8CPUTbl_Fan2RPM_Step5, &u8VGATbl_Fan2RPM_Step5   },  // Level 4
	{ &u8CPUTbl_Fan2On_Step6,  &u8CPUTbl_Fan2Off_Step6, &u8VGATbl_Fan2On_Step6,  &u8VGATbl_Fan2Off_Step6, &u8CPUTbl_Fan2RPM_Step6, &u8VGATbl_Fan2RPM_Step6   },  // Level 5
	{ &u8CPUTbl_Fan2On_Step7,  &u8CPUTbl_Fan2Off_Step7, &u8VGATbl_Fan2On_Step7,  &u8VGATbl_Fan2Off_Step7, &u8CPUTbl_Fan2RPM_Step7, &u8VGATbl_Fan2RPM_Step7   },  // Level 6
	{ &u8CPUTbl_Fan2On_Step8,  &u8CPUTbl_Fan2Off_Step8, &u8VGATbl_Fan2On_Step8,  &u8VGATbl_Fan2Off_Step8, &u8CPUTbl_Fan2RPM_Step8, &u8VGATbl_Fan2RPM_Step8   },  // Level 7
	{ &u8CPUTbl_Fan2On_Step9,  &u8CPUTbl_Fan2Off_Step9, &u8VGATbl_Fan2On_Step9,  &u8VGATbl_Fan2Off_Step9, &u8CPUTbl_Fan2RPM_Step9, &u8VGATbl_Fan2RPM_Step9   },  // Level 8
	{ &u8CPUTbl_Fan2On_Step10, &u8CPUTbl_Fan2Off_Step10,&u8VGATbl_Fan2On_Step10, &u8VGATbl_Fan2Off_Step10,&u8CPUTbl_Fan2RPM_Step10,&u8VGATbl_Fan2RPM_Step10  },  // Level 9
	{ &u8CPUTbl_Fan2On_Step11, &u8CPUTbl_Fan2Off_Step11,&u8VGATbl_Fan2On_Step11, &u8VGATbl_Fan2Off_Step11,&u8CPUTbl_Fan2RPM_Step11,&u8VGATbl_Fan2RPM_Step11  },  // Level 10
	{ &u8CPUTbl_Fan2On_Step12, &u8CPUTbl_Fan2Off_Step12,&u8VGATbl_Fan2On_Step12, &u8VGATbl_Fan2Off_Step12,&u8CPUTbl_Fan2RPM_Step12,&u8VGATbl_Fan2RPM_Step12  },  // Level 11
};

#ifdef UART_DEBUG
/*
 * UART Message : Fan1 Speed
 */
void TxMsg_Fan1_RPM(UINT16 Value)		// [CHECKED]
{
	if ((IS_MASK_SET(u8Uart_Msg_Device, Msg_Fan)) && (SystemNotS5))
	{
		static const char msgFAN1_rpm[] = "Fan1 RPM:%d \n\r ";
		my_print2(0, msgFAN1_rpm, Value);
	}
}

/*
 * UART Message : Fan2 Speed
 */
void TxMsg_Fan2_RPM(UINT16 Value)		// [CHECKED]
{
	if ((IS_MASK_SET(u8Uart_Msg_Device, Msg_Fan)) && (SystemNotS5))
	{
		static const char msgFAN2_rpm[] = "Fan2 RPM:%d \n\r ";
		my_print2(0, msgFAN2_rpm, Value);
	}
}
#endif

/**
 * @brief Sets the PWM value for Fan 1.
 *
 * This function assigns the specified PWM value to both the internal variable
 * `u8Fan1_Value` and the hardware-related variable `PWM_Fan1Value`, effectively
 * updating the speed control for Fan 1.
 *
 * @param fan_pwm The PWM value to set for Fan 1 (range: 0-255).
 */
void SetFan1Value(UINT8 fan_pwm)		// [CHECKED]
{
	u8Fan1_Value = fan_pwm;
	PWM_Fan1Value = fan_pwm;
}

/**
 * @brief Sets the PWM value for Fan 2.
 *
 * This function assigns the specified PWM value to both the internal variable
 * `u8Fan2_Value` and the hardware control variable `PWM_Fan2Value` for Fan 2.
 *
 * @param fan_pwm The PWM value to set for Fan 2 (range: 0-255).
 */
void SetFan2Value(UINT8 fan_pwm)		// [CHECKED]
{
	u8Fan2_Value = fan_pwm;
	PWM_Fan2Value = fan_pwm;
}

/**
 * @brief Sets the speed of Fan 1.
 *
 * This function updates the global variables related to Fan 1's RPM (Revolutions Per Minute)
 * by assigning the provided speed value. It also splits the 16-bit speed value into
 * low and high 8-bit parts for further processing or hardware interfacing.
 *
 * @param fan1_speed The desired speed for Fan 1, represented as a 16-bit unsigned integer.
 */
void SetFan1Speed(UINT16 fan1_speed)		// [CHECKED]
{
	u16FAN1_RPM = fan1_speed;
	u8Fan1RPM_L = (UINT8)(fan1_speed);
	u8Fan1RPM_H = (UINT8)(fan1_speed >> 8);
}

/**
 * @brief Sets the speed of Fan 2.
 *
 * This function updates the global variables related to Fan 2's speed and its
 * corresponding low and high byte values.
 *
 * @param fan2_speed The desired speed of Fan 2, represented as a 16-bit unsigned integer (UINT16).
 */
void SetFan2Speed(UINT16 fan2_speed)		// [CHECKED]
{
	u16FAN2_RPM = fan2_speed;
	u8Fan2RPM_L = (UINT8)(fan2_speed);
	u8Fan2RPM_H = (UINT8)(fan2_speed >> 8);
}

#if (FAN_NOISE_SIGNAL_SUPPORT)
/**
 * @brief Initializes variables related to fan noise signal processing.
 *
 * This function resets or initializes the relevant variables used for
 * fan noise signal calculations, such as expected speed time and last
 * expected speed. Some variables are commented out and not currently
 * initialized.
 */
void FanNoiseSignal_Init(void)
{
	u8Fan1_ExpSpeed_Time = 0;
	u16Fan1_ExpSpeed_Last = 0;
}

/**
 * @brief Handles the fan noise signal event.
 *
 * This function checks if the fan speed has been stable for a specified duration
 * and if certain system conditions are met (such as system power state and ACPI/host flags).
 * When these conditions are satisfied, it records the current target fan RPM,
 * sends a Q-event to notify the BIOS that the fan speed is stable, and resets the timer.
 *
 * Platform-specific conditions are applied based on the PLATFORM_ID macro.
 *
 * Note: The impact score calculation is currently commented out.
 */
void FanNoiseSignal_Handler(void)
{
#if (PLATFORM_ID == AMD_PLATFORM)

	if ((u8Fan1_ExpSpeed_Time == EXP_SPEED_CHECK_MAX_TIME)
			&& SystemIsS0
			&& IS_MASK_SET(u8SYS_MISC1,acpi_os)
			&& IS_MASK_CLEAR(u8KBLed_Event,CS_Leave_LED))
#else
	if ((u8Fan1_ExpSpeed_Time == EXP_SPEED_CHECK_MAX_TIME)
			&& SystemIsS0
			&& IS_MASK_SET(u8SYS_MISC1,acpi_os)
			&& (u8HOST_CS_FLAG == 0))
#endif
	{
		/* EC send Q-event to notify BIOS when fan speed stable
		 * BIOS will base on fan speed to
		 */
		u16Fan1_ExpSpeed_Last = u16Target_RPM1;
		ECQEvent(Q_FAN_NOISE_SIGNAL, SCIMODE_NORMAL);
		u8Fan1_ExpSpeed_Time = 0xFF;
	}
}
#endif

/**
 * @brief Manages the thermal control logic for Fan 1 based on CPU and sensor temperatures.
 *
 * This function determines the appropriate fan level and target RPM for Fan 1 (and Fan 2)
 * by evaluating the current CPU temperature, optional debug or diagnostic temperatures,
 * and the temperature from either an IR sensor or a thermistor. It uses a thermal table
 * to decide when to increase or decrease the fan level, and sets the fan RPM accordingly.
 *
 * The function performs the following steps:
 * 1. Retrieves the current CPU temperature, with overrides for debug or diagnostic values if present.
 * 2. Selects the sensor temperature source (IR sensor or thermistor) based on configuration.
 * 3. Determines whether to increase or decrease the fan level by comparing temperatures
 *    against thresholds defined in the thermal table.
 * 4. Handles exception levels for special fan control cases.
 * 5. Sets the target RPM for Fan 1 (and Fan 2) based on the determined fan level and system state.
 *
 * @note The function relies on several global variables and configuration macros, such as
 *       IR_SENSOR_SUPPORT, as well as external thermal tables and sensor readings.
 */
void Fan1ThermalManager(void)		// [CHECKED] NEED TO ADD IR TEMP
{
	UINT8 fan_level_t = u8Fan1_Level;		/* 0x536 */
	/*
	 * Get temperature of CPU !!
	 */
	u8Fan1_Temp = u8CPU_TEMP;

	if (u8CPU_Dbg_Temp != 0)				/* 0x53A */
	{
		u8Fan1_Temp = u8CPU_Dbg_Temp;
	}
	else if (u8FAN1_PWM_DIAG != 0) 		/* 0x3F4 */
	{
		u8Fan1_Temp = u8FAN1_PWM_DIAG;
	}

	/*
	 * Get temperature from IR Sensor or thermistor1 !!
	 */
#if (IR_SENSOR_SUPPORT)

	if (u8Thermal_Id == Use_IR_Sensor)
	{
		u8Fan1_Sensor_Temp = u8IR_SENSOR_TEMP;
	}
	else
#endif
	{
		u8Fan1_Sensor_Temp = u8THERMISTOR1_TEMP;
	}

	/*
	 * Determine the fan level according to the CPU & thermistor temperature
	 */
	if (fan_level_t < ((sizeof(ThermalTable1_FullSpeed)/sizeof(thermal)) - 1))
	{
		/*
		 * check if both CPU Temperature & thermistor1 temperature reach
		 * the upward threshold !!
		 */
		if ((u8Fan1_Temp > *asthermalVarsTable01[fan_level_t].Fan_On) &&
				(u8Fan1_Sensor_Temp > *asthermalVarsTable01[fan_level_t].Fan_Snsr_On))
		{
			fan_level_t += 1;
		}
		else
		{
			/*
			 * Check if both CPU temperature & thermistor1 temperature
			 * acheive the exception trig point !!
			 */
			if (u8Fan1_ExcepLv != 0)
			{
				if ((u8Fan1_Temp > *asthermalVarsTable01[u8Fan1_ExcepLv].Fan_On)
						&& (*asthermalVarsTable01[fan_level_t].Fan_Off == 99))
				{
					fan_level_t = u8Fan1_ExcepLv + 1;
				}
			}
		}
	}

	if (fan_level_t > 0)
	{
		/*
		 * Check if both CPU temperature & thermistor1 temperature acheive
		 * the downward threshold !!
		 */
		if ((u8Fan1_Temp < *asthermalVarsTable01[fan_level_t].Fan_Off) &&
				(u8Fan1_Sensor_Temp < *asthermalVarsTable01[fan_level_t].Fan_Snsr_Off))
		{
			fan_level_t -= 1;
		}
	}

	u8Fan1_Level = fan_level_t;

	/*
	 * Determine the target RPM of fan according to the fan level.
	 */
	if (fan_level_t == 0)
	{
		if IS_MASK_SET(u8RTM_EVENT, fan_not_always_on)
		{
			u8Fan1_CPUTbl_RPM = 0x00;
			u8Fan2_CPUTbl_RPM = 0x00;    /* for 2nd fan; */
		}

#if (HP_INTEL_FAN_POLICY_25C1)
		else if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in) && u8HOST_CS_FLAG)
		{
			/*
			 * The Fan stop when battery only and fan always on enable in M.S
			 */
			u8Fan1_CPUTbl_RPM = 0x00;
			u8Fan2_CPUTbl_RPM = 0x00;
		}

#endif
		else
		{
			u8Fan1_CPUTbl_RPM = *asthermalVarsTable01[fan_level_t].Fan1_Tar_RPM;
			u8Fan2_CPUTbl_RPM = *asthermalVarsTable01[fan_level_t].Fan2_Tar_RPM;
		}
	}
	else
	{
		u8Fan1_CPUTbl_RPM = *asthermalVarsTable01[fan_level_t].Fan1_Tar_RPM;
		u8Fan2_CPUTbl_RPM = *asthermalVarsTable01[fan_level_t].Fan2_Tar_RPM;
	}

	if (IS_MASK_SETS(u8BIOS_OPTION_MODE, (thermal_factory_mode + bios_fan_fullon)))
	{
		u8Fan1_CPUTbl_RPM = K_FAN1_BIOS_FLASH_SPEED;
		u8Fan2_CPUTbl_RPM = K_FAN2_BIOS_FLASH_SPEED;
	}

	if (IS_MASK_SET(u8SYS_MISC6, fan_override))
	{
		u8Fan1_CPUTbl_RPM = u8Fan1_Max_Speed;
		u8Fan2_CPUTbl_RPM = u8Fan2_Max_Speed;
	}
}

/**
 * @brief Manages the thermal control logic for Fan 2 based on GPU and sensor temperatures.
 *
 * This function determines the appropriate fan level and target RPM for Fan 2 by evaluating
 * the current GPU temperature, debug temperature, diagnostic values, and sensor readings
 * (either from an IR sensor or a thermistor, depending on configuration). It uses a thermal
 * table to decide when to increase or decrease the fan level, and sets the target RPMs for
 * both Fan 1 and Fan 2 accordingly.
 *
 * The logic includes:
 * - Selecting the temperature source for Fan 2 (GPU, debug, or diagnostic).
 * - Selecting the sensor temperature (IR sensor or thermistor).
 * - Determining if the fan level should be increased or decreased based on threshold values.
 * - Handling exception levels for rapid fan escalation.
 * - Setting the target RPMs for both fans based on the current fan level and system state.
 *
 * @note The function supports optional IR sensor input, controlled by the `IR_SENSOR_SUPPORT` macro.
 */
void Fan2ThermalManager(void)		// [CHECKED] NEED TO ADD IR TEMP
{
	UINT8 fan_level_t = u8Fan2_Level;		/* 0x537 */
	/*
	 * Get temperature of VGA !!
	 */
	u8Fan2_Temp = u8GPU_TEMP;

	if (u8GPU_Dbg_Temp != 0)				/* 0x53B */
	{
		u8Fan2_Temp = u8GPU_Dbg_Temp;
	}
	else if (u8FAN1_PWM_DIAG != 0) 		/* 0x3F4 */
	{
		u8Fan2_Temp = u8FAN1_PWM_DIAG;
	}

	/*
	 * Get temperature from IR sensor or thermistor1 !!
	 */
#if (IR_SENSOR_SUPPORT)

	if (u8Thermal_Id == Use_IR_Sensor)
	{
		u8Fan2_Sensor_Temp = u8IR_SENSOR_TEMP;
	}
	else
#endif
	{
		u8Fan2_Sensor_Temp = u8THERMISTOR1_TEMP;
	}

	/*
	 * Determine the fan level according to the GPU & thermistor temperature
	 */

	if (fan_level_t < ((sizeof(ThermalTable2_FullSpeed)/sizeof(thermal)) - 1))
	{
		/*
		 * check if both GPU Temperature & thermistor temperature acheive
		 * the upward threshold !!
		 */
		if ((u8Fan2_Temp > *asthermalVarsTable02[fan_level_t].Fan_On)
				&& (u8Fan2_Sensor_Temp > *asthermalVarsTable02[fan_level_t].Fan_Snsr_On))
		{
			fan_level_t += 1;
		}
		else
		{
			/*
			 * check if both GPU Temperature & thermistor temperature acheive
			 * the exception trig point !!
			 */
			if (u8Fan2_ExcepLv != 0)
			{
				if ((u8Fan2_Temp > *asthermalVarsTable02[u8Fan2_ExcepLv].Fan_On)
						&& (*asthermalVarsTable02[fan_level_t].Fan_Off == 99))
				{
					fan_level_t = u8Fan2_ExcepLv + 1;
				}
			}
		}
	}

	if (fan_level_t > 0)
	{
		/*
		 * check if both GPU Temperature & thermistor temperature acheive
		 * the downward threshold !!
		 */
		if ((u8Fan2_Temp < *asthermalVarsTable02[fan_level_t].Fan_Off)
				&& (u8Fan2_Sensor_Temp < *asthermalVarsTable02[fan_level_t].Fan_Snsr_Off))
		{
			fan_level_t -= 1;
		}
	}

	u8Fan2_Level = fan_level_t;

	/*
	 * Determine the target RPM of fan according to the fan level
	 */
	if (fan_level_t == 0)
	{
		if IS_MASK_SET(u8RTM_EVENT, fan_not_always_on)
		{
			u8Fan1_VGATbl_RPM = 0x00;
			u8Fan2_VGATbl_RPM = 0x00;
		}

#if (HP_INTEL_FAN_POLICY_25C1)
		else if (IS_MASK_CLEAR(u8POWER_FLAG1, adapter_in) && u8HOST_CS_FLAG)
		{
			/*
			 * The Fan stop when battery only and fan always on enable in M.S
			 */
			u8Fan1_VGATbl_RPM = 0x00;
			u8Fan2_VGATbl_RPM = 0x00;
		}

#endif
		else
		{
			u8Fan1_VGATbl_RPM = *asthermalVarsTable02[fan_level_t].Fan1_Tar_RPM;
			u8Fan2_VGATbl_RPM = *asthermalVarsTable02[fan_level_t].Fan2_Tar_RPM;
		}
	}
	else
	{
		u8Fan1_VGATbl_RPM = *asthermalVarsTable02[fan_level_t].Fan1_Tar_RPM;
		u8Fan2_VGATbl_RPM = *asthermalVarsTable02[fan_level_t].Fan2_Tar_RPM;
	}

	if (IS_MASK_SETS(u8BIOS_OPTION_MODE, (thermal_factory_mode + bios_fan_fullon)))
	{
		u8Fan1_VGATbl_RPM = K_FAN1_BIOS_FLASH_SPEED;
		u8Fan2_VGATbl_RPM = K_FAN2_BIOS_FLASH_SPEED;
	}

	if (IS_MASK_SET(u8SYS_MISC6, fan_override))
	{
		u8Fan1_VGATbl_RPM = u8Fan1_Max_Speed;
		u8Fan2_VGATbl_RPM = u8Fan2_Max_Speed;
	}
}

/**
 * @brief Controls the main operation of Fan 1 based on CPU and VGA RPM requirements.
 *
 * This function determines the target RPM for Fan 1 by selecting the higher value between
 * the CPU and VGA RPM tables. It then adjusts the fan speed accordingly by increasing or
 * decreasing the fan value to reach the target RPM. Special handling is included for
 * systems in Connected Standby (CS) mode, where the fan is turned off. Additional logic
 * is present if FAN_NOISE_SIGNAL_SUPPORT is enabled, allowing for tolerance in RPM
 * adjustments and tracking of expected speed time.
 *
 * @note
 * - If the system is in Connected Standby mode (when HP_CONNECTEDSTANDBY is defined),
 *   the fan is turned off and the function returns immediately.
 * - The fan speed is increased or decreased based on the difference between the current
 *   speed and the target RPM, within an acceptable range (RPMACC) if FAN_NOISE_SIGNAL_SUPPORT
 *   is enabled.
 * - The function ensures the fan value stays within defined minimum and maximum limits.
 * - When FAN_NOISE_SIGNAL_SUPPORT is enabled, the expected speed time counter is managed
 *   to track how long the fan speed remains within the acceptable range.
 */
void Fan1MainControl(void)		// [CHECKED]
{
	UINT8 fan_rpm_temp;
#if (HP_INTEL_FAN_POLICY_25C1 == FALSE)
#ifdef HP_CONNECTEDSTANDBY		// NEED TO CHECK HP NEW COMMON SPEC.

	if (u8HOST_CS_FLAG || u8CS_INTERNAL_FLAG)
	{
		/* system in CS mode */
		SetFan1Value(0x00);
		return;
	}

#endif	/* (HP_CONNECTEDSTANDBY) */
#endif
	/* Select larger one between u8Fan1_CPUTbl_RPM & u8Fan1_VGATbl_RPM */
	fan_rpm_temp = (u8Fan1_CPUTbl_RPM > u8Fan1_VGATbl_RPM) ? u8Fan1_CPUTbl_RPM : u8Fan1_VGATbl_RPM;
	u16Target_RPM1 = fan_rpm_temp * 100;
#if (FAN_NOISE_SIGNAL_SUPPORT)

	if ((u16Target_RPM1 - RPMACC) > u16Fan1_Speed)
#else
	if (u16Target_RPM1 > u16Fan1_Speed)
#endif
	{
		if (u8Fan1_Value < u8Fan_Max_Value)
		{
			if (u16Fan1_Speed == 0x0000)
			{
				SetFan1Value(u8Fan_Init_Value);
			}
			else
			{
				SetFan1Value(++u8Fan1_Value);
			}
		}

#if (FAN_NOISE_SIGNAL_SUPPORT)
		u8Fan1_ExpSpeed_Time = 0;
#endif
	}
	else if ((u16Target_RPM1 + RPMACC) < u16Fan1_Speed)
	{
		if (u8Fan1_Value > u8Fan_Min_Value)
		{
			SetFan1Value(--u8Fan1_Value);
		}

#if (FAN_NOISE_SIGNAL_SUPPORT)
		u8Fan1_ExpSpeed_Time = 0;
#endif
	}

#if (FAN_NOISE_SIGNAL_SUPPORT)
	else
	{
		if (u8Fan1_ExpSpeed_Time < EXP_SPEED_CHECK_MAX_TIME)
		{
			u8Fan1_ExpSpeed_Time++;
		}
	}

#endif
}

/**
 * @brief Controls the speed of Fan 2 based on CPU and VGA RPM tables.
 *
 * This function determines the target RPM for Fan 2 by selecting the higher value
 * between the CPU and VGA RPM lookup tables, then multiplies it by 100 to get the
 * target RPM. It adjusts the fan speed by incrementing or decrementing the fan
 * value within allowed limits, depending on whether the current speed is below or
 * above the target. If the system is in Connected Standby mode (when
 * HP_CONNECTEDSTANDBY is defined and either u8HOST_CS_FLAG or u8CS_INTERNAL_FLAG is set),
 * the fan is turned off.
 *
 * @note The function ensures the fan value stays within the minimum and maximum
 * allowed values, and handles fan initialization when the fan speed is zero.
 */
void Fan2MainControl(void)		// [CHECKED]
{
	UINT8 fan_rpm_temp;
#if (HP_INTEL_FAN_POLICY_25C1 == FALSE)
#ifdef HP_CONNECTEDSTANDBY		// NEED TO CHECK HP NEW COMMON SPEC.

	if (u8HOST_CS_FLAG || u8CS_INTERNAL_FLAG)
	{
		/* system in CS mode */
		SetFan2Value(0x00);
		return;
	}

#endif	/* (HP_CONNECTEDSTANDBY) */
#endif
	/* Select larger one between u8Fan2_CPUTbl_RPM & u8Fan2_CPUTbl_RPM */
	fan_rpm_temp = (u8Fan2_CPUTbl_RPM > u8Fan2_VGATbl_RPM) ? u8Fan2_CPUTbl_RPM : u8Fan2_VGATbl_RPM;
	u16Target_RPM2 = fan_rpm_temp * 100;

	if (u16Target_RPM2 > u16Fan2_Speed)
	{
		if (u8Fan2_Value < u8Fan_Max_Value)
		{
			if (u16Fan2_Speed == 0x0000)
			{
				SetFan2Value(u8Fan_Init_Value);
			}
			else
			{
				SetFan2Value(++u8Fan2_Value);
			}
		}
	}
	else if ((u16Target_RPM2 + RPMACC) < u16Fan2_Speed)
	{
		if (u8Fan2_Value > u8Fan_Min_Value)
		{
			SetFan2Value(--u8Fan2_Value);
		}
	}
}

/**
 * @brief Initializes the thermal table and fan control parameters.
 *
 * This function sets up the thermal management parameters and fan speed tables
 * based on the system configuration, such as whether the HP Gaming Model is enabled
 * or not. It configures maximum fan speeds, temperature thresholds, and populates
 * the fan control tables with appropriate values for each thermal level.
 *
 * - If the HP_GAMING_MODEL is enabled and either FAN_FORCE_FULL_SPEED_EN or FAN_FORCE_MAX_SPEED_EN
 *   is set, the function loads the full speed thermal table (ThermalTable1_FullSpeed) and sets
 *   related fan/thermal variables for maximum cooling performance.
 * - Otherwise, it loads the default thermal table (ThermalTable1_ARL_H_GN21) and sets fan/thermal
 *   variables accordingly.
 * - For each entry in the selected thermal table, the function updates the corresponding
 *   asthermalVarsTable01 structure with on/off thresholds and target RPMs.
 * - If IR_SENSOR_SUPPORT is enabled and the thermal ID indicates use of an IR sensor, the function
 *   uses IR-specific thresholds; otherwise, it uses NTC (thermistor) thresholds.
 * - Sets platform-level flags such as dual fan activation where appropriate.
 *
 * Global variables affected include fan speed limits, temperature thresholds, and
 * the asthermalVarsTable01 control structures.
 */
void InitThermalTable1(void)
{
	UINT8 index;
	index = 0x00;

	switch (u8Board_Id)
	{
#if (PROJECT_PLATFORM == OB3_PTL)

	case PTL_H_15W_TI_UMA:
	case PTL_H_15W_RTK_UMA:
	default:
		if (IS_MASK_SET(u8SYS_MISC4, ace_17))
		{
			u8Fan1_ExcepLv = 0;
			u8Fan1_Max_Speed = K_FAN1_MAX_SPEED_PTL_15W_17Inch;	/* set Fan 1 Max RPM = 43 * 100 = 4300 */
			u8Fan2_Max_Speed = K_FAN2_MAX_SPEED_PTL_15W_17Inch;	/* set Fan 2 Max RPM = 0 * 100 = 0 */
			/* if DIS sku!!
			* N17 did NOT service D-Notify
			*/
			u8T_FAN_OVERRIDE_ON_TEMP = T_FAN_OVERRIDE_ON_TEMP_PTL_15W_17Inch;
			u8T_FAN_OVERRIDE_OFF_TEMP = T_FAN_OVERRIDE_OFF_TEMP_PTL_15W_17Inch;
			u8Thm_Dx_Threshold_H = 0;
			u8Thm_Dx_Threshold_L = 0;
			u8Local_Hot_Temp = TLOCAL_HOT_S4_PTL_15W_17Inch;
			u8Thmister_Hot_Time = TIME_LOCAL_HOT_S4_PTL_15W_17Inch;
			/* If set to 0, it's mean disable LID close Prochot/disable LID close shutdown (without HDMI) */
			u8Thm_Lid_Prochot_On = TLOCAL_PROCHOT_ON_PTL_15W_17Inch;
			u8Thm_Lid_Prochot_Off = TLOCAL_PROCHOT_OFF_PTL_15W_17Inch;
			u8Thm_Lid_Shutdown_Temp = TLOCAL_LID_CLOSE_SHUTDOWN_PTL_15W_17Inch;
			u16Thm_Lid_Shutdown_Time = TIME_LOCAL_SHUTDOWN_PTL_15W_17Inch;
			u8Thm_Lid_S4_Temp =	TLOCAL_LID_CLOSE_S4_PTL_15W_17Inch;
			u16Thm_Lid_S4_Time = TIME_LOCAL_S4_PTL_15W_17Inch;
			u8FanLockTripTemp =	Fanlock_S4_Temp_PTL_15W_17Inch;
			u16FanLock_Time = Fanlock_S4_Time_PTL_15W_17Inch;
			CLEAR_MASK(u8PLATFORM_MISC, dual_fan_active);
#if (HP_GAMING_MODEL)

			if (IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN)
					|| IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_MAX_SPEED_EN))
			{
				while (index<(sizeof(ThermalTable1_FullSpeed)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_FullSpeed[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_FullSpeed[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_FullSpeed[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_FullSpeed[index].CFan2_Tar_RPM;
					index++;
				}

				u8Fan1_Level = 1;
				u8Fan1_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan1_Tar_RPM;
				u8Fan2_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan2_Tar_RPM;
			}
			else
#endif
			{
				while (index<(sizeof(ThermalTable1_PTL_15W_17Inch)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_PTL_15W_17Inch[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_PTL_15W_17Inch[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_PTL_15W_17Inch[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_PTL_15W_17Inch[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_PTL_15W_17Inch[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_PTL_15W_17Inch[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_PTL_15W_17Inch[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_PTL_15W_17Inch[index].CFan2_Tar_RPM;
					index++;
				}
			}
		}
		else
		{
			u8Fan1_ExcepLv = 0;
			u8Fan1_Max_Speed = K_FAN1_MAX_SPEED_PTL_15W_16Inch;	/* set Fan 1 Max RPM = 42 * 100 = 4200 */
			u8Fan2_Max_Speed = K_FAN2_MAX_SPEED_PTL_15W_16Inch;	/* set Fan 2 Max RPM = 0 * 100 = 0 */
			/* if DIS sku!!
			* N17 did NOT service D-Notify
			*/
			u8T_FAN_OVERRIDE_ON_TEMP = T_FAN_OVERRIDE_ON_TEMP_PTL_15W_16Inch;
			u8T_FAN_OVERRIDE_OFF_TEMP = T_FAN_OVERRIDE_OFF_TEMP_PTL_15W_16Inch;
			u8Thm_Dx_Threshold_H = 0;
			u8Thm_Dx_Threshold_L = 0;
			u8Local_Hot_Temp = TLOCAL_HOT_S4_PTL_15W_16Inch;
			u8Thmister_Hot_Time = TIME_LOCAL_HOT_S4_PTL_15W_16Inch;
			/* If set to 0, it's mean disable LID close Prochot/disable LID close shutdown (without HDMI) */
			u8Thm_Lid_Prochot_On = TLOCAL_PROCHOT_ON_PTL_15W_16Inch;
			u8Thm_Lid_Prochot_Off = TLOCAL_PROCHOT_OFF_PTL_15W_16Inch;
			u8Thm_Lid_Shutdown_Temp = TLOCAL_LID_CLOSE_SHUTDOWN_PTL_15W_16Inch;
			u16Thm_Lid_Shutdown_Time = TIME_LOCAL_SHUTDOWN_PTL_15W_16Inch;
			u8Thm_Lid_S4_Temp =	TLOCAL_LID_CLOSE_S4_PTL_15W_16Inch;
			u16Thm_Lid_S4_Time = TIME_LOCAL_S4_PTL_15W_16Inch;
			u8FanLockTripTemp =	Fanlock_S4_Temp_PTL_15W_16Inch;
			u16FanLock_Time = Fanlock_S4_Time_PTL_15W_16Inch;
			CLEAR_MASK(u8PLATFORM_MISC, dual_fan_active);
#if (HP_GAMING_MODEL)

			if (IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN)
					|| IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_MAX_SPEED_EN))
			{
				while (index<(sizeof(ThermalTable1_FullSpeed)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_FullSpeed[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_FullSpeed[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_FullSpeed[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_FullSpeed[index].CFan2_Tar_RPM;
					index++;
				}

				u8Fan1_Level = 1;
				u8Fan1_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan1_Tar_RPM;
				u8Fan2_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan2_Tar_RPM;
			}
			else
#endif
			{
				while (index<(sizeof(ThermalTable1_PTL_15W_16Inch)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_PTL_15W_16Inch[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_PTL_15W_16Inch[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_PTL_15W_16Inch[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_PTL_15W_16Inch[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_PTL_15W_16Inch[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_PTL_15W_16Inch[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_PTL_15W_16Inch[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_PTL_15W_16Inch[index].CFan2_Tar_RPM;
					index++;
				}
			}
		}

		break;
#endif
#if (PROJECT_PLATFORM == OB3_RPL)

	case RPL_U_15W_TI_UMA:
	case RPL_U_15W_RTK_UMA:
	default:
		if (IS_MASK_SET(u8SYS_MISC4, ace_17))
		{
			/* 17" LCD */
			u8Fan1_ExcepLv = 0;
			u8Fan1_Max_Speed = K_FAN1_MAX_SPEED_RPL_15W_17Inch;	/* set Fan 1 Max RPM = 43 * 100 = 4300 */
			u8Fan2_Max_Speed = K_FAN2_MAX_SPEED_RPL_15W_17Inch;	/* set Fan 2 Max RPM = 0 * 100 = 0 */
			/* if DIS sku!!
			* N17 did NOT service D-Notify
			*/
			u8T_FAN_OVERRIDE_ON_TEMP = T_FAN_OVERRIDE_ON_TEMP_RPL_15W_17Inch;
			u8T_FAN_OVERRIDE_OFF_TEMP = T_FAN_OVERRIDE_OFF_TEMP_RPL_15W_17Inch;
			u8Thm_Dx_Threshold_H = 0;
			u8Thm_Dx_Threshold_L = 0;
			u8Local_Hot_Temp = TLOCAL_HOT_S4_RPL_15W_17Inch;
			u8Thmister_Hot_Time = TIME_LOCAL_HOT_S4_RPL_15W_17Inch;
			/* If set to 0, it's mean disable LID close Prochot/disable LID close shutdown (without HDMI) */
			u8Thm_Lid_Prochot_On = TLOCAL_PROCHOT_ON_RPL_15W_17Inch;
			u8Thm_Lid_Prochot_Off = TLOCAL_PROCHOT_OFF_RPL_15W_17Inch;
			u8Thm_Lid_Shutdown_Temp = TLOCAL_LID_CLOSE_SHUTDOWN_RPL_15W_17Inch;
			u16Thm_Lid_Shutdown_Time = TIME_LOCAL_SHUTDOWN_RPL_15W_17Inch;
			u8Thm_Lid_S4_Temp =	TLOCAL_LID_CLOSE_S4_RPL_15W_17Inch;
			u16Thm_Lid_S4_Time = TIME_LOCAL_S4_RPL_15W_17Inch;
			u8FanLockTripTemp =	Fanlock_S4_Temp_RPL_15W_17Inch;
			u16FanLock_Time = Fanlock_S4_Time_RPL_15W_17Inch;
			CLEAR_MASK(u8PLATFORM_MISC, dual_fan_active);
#if (HP_GAMING_MODEL)

			if (IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN)
					|| IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_MAX_SPEED_EN))
			{
				while (index<(sizeof(ThermalTable1_FullSpeed)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_FullSpeed[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_FullSpeed[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_FullSpeed[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_FullSpeed[index].CFan2_Tar_RPM;
					index++;
				}

				u8Fan1_Level = 1;
				u8Fan1_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan1_Tar_RPM;
				u8Fan2_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan2_Tar_RPM;
			}
			else
#endif
			{
				while (index<(sizeof(ThermalTable1_RPL_15W_17Inch)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_RPL_15W_17Inch[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_RPL_15W_17Inch[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_RPL_15W_17Inch[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_RPL_15W_17Inch[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_RPL_15W_17Inch[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_RPL_15W_17Inch[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_RPL_15W_17Inch[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_RPL_15W_17Inch[index].CFan2_Tar_RPM;
					index++;
				}
			}
		}
		else
		{
			/* 16" LCD */
			u8Fan1_ExcepLv = 0;
			u8Fan1_Max_Speed = K_FAN1_MAX_SPEED_RPL_15W_16Inch;	/* set Fan 1 Max RPM = 42 * 100 = 4200 */
			u8Fan2_Max_Speed = K_FAN2_MAX_SPEED_RPL_15W_16Inch;	/* set Fan 2 Max RPM = 0 * 100 = 0 */
			/* if DIS sku!!
			* N17 did NOT service D-Notify
			*/
			u8T_FAN_OVERRIDE_ON_TEMP = T_FAN_OVERRIDE_ON_TEMP_RPL_15W_16Inch;
			u8T_FAN_OVERRIDE_OFF_TEMP = T_FAN_OVERRIDE_OFF_TEMP_RPL_15W_16Inch;
			u8Thm_Dx_Threshold_H = 0;
			u8Thm_Dx_Threshold_L = 0;
			u8Local_Hot_Temp = TLOCAL_HOT_S4_RPL_15W_16Inch;
			u8Thmister_Hot_Time = TIME_LOCAL_HOT_S4_RPL_15W_16Inch;
			/* If set to 0, it's mean disable LID close Prochot/disable LID close shutdown (without HDMI) */
			u8Thm_Lid_Prochot_On = TLOCAL_PROCHOT_ON_RPL_15W_16Inch;
			u8Thm_Lid_Prochot_Off = TLOCAL_PROCHOT_OFF_RPL_15W_16Inch;
			u8Thm_Lid_Shutdown_Temp = TLOCAL_LID_CLOSE_SHUTDOWN_RPL_15W_16Inch;
			u16Thm_Lid_Shutdown_Time = TIME_LOCAL_SHUTDOWN_RPL_15W_16Inch;
			u8Thm_Lid_S4_Temp =	TLOCAL_LID_CLOSE_S4_RPL_15W_16Inch;
			u16Thm_Lid_S4_Time = TIME_LOCAL_S4_RPL_15W_16Inch;
			u8FanLockTripTemp =	Fanlock_S4_Temp_RPL_15W_16Inch;
			u16FanLock_Time = Fanlock_S4_Time_RPL_15W_16Inch;
			CLEAR_MASK(u8PLATFORM_MISC, dual_fan_active);
#if (HP_GAMING_MODEL)

			if (IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN)
					|| IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_MAX_SPEED_EN))
			{
				while (index<(sizeof(ThermalTable1_FullSpeed)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_FullSpeed[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_FullSpeed[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_FullSpeed[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_FullSpeed[index].CFan2_Tar_RPM;
					index++;
				}

				u8Fan1_Level = 1;
				u8Fan1_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan1_Tar_RPM;
				u8Fan2_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan2_Tar_RPM;
			}
			else
#endif
			{
				while (index<(sizeof(ThermalTable1_RPL_15W_16Inch)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_RPL_15W_16Inch[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_RPL_15W_16Inch[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_RPL_15W_16Inch[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_RPL_15W_16Inch[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_RPL_15W_16Inch[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_RPL_15W_16Inch[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_RPL_15W_16Inch[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_RPL_15W_16Inch[index].CFan2_Tar_RPM;
					index++;
				}
			}
		}

		break;

	case RPL_H_45W_TI_UMA:
	case RPL_H_45W_RTK_UMA:
		u8Fan1_ExcepLv = 0;
		u8Fan1_Max_Speed = K_FAN1_MAX_SPEED_RPL_45W;	/* set Fan 1 Max RPM = 48 * 100 = 4800 */
		u8Fan2_Max_Speed = K_FAN2_MAX_SPEED_RPL_45W;	/* set Fan 2 Max RPM = 52 * 100 = 5200 */
		/* if DIS sku!!
		* N17 did NOT service D-Notify
		*/
		u8T_FAN_OVERRIDE_ON_TEMP = T_FAN_OVERRIDE_ON_TEMP_RPL_45W_16Inch;
		u8T_FAN_OVERRIDE_OFF_TEMP = T_FAN_OVERRIDE_OFF_TEMP_RPL_45W_16Inch;
		u8Thm_Dx_Threshold_H = 0;
		u8Thm_Dx_Threshold_L = 0;
		u8Local_Hot_Temp = TLOCAL_HOT_S4_RPL_45W;
		u8Thmister_Hot_Time = TIME_LOCAL_HOT_S4_RPL_45W;
		/* If set to 0, it's mean disable LID close Prochot/disable LID close shutdown (without HDMI) */
		u8Thm_Lid_Prochot_On = TLOCAL_PROCHOT_ON_RPL_45W;
		u8Thm_Lid_Prochot_Off = TLOCAL_PROCHOT_OFF_RPL_45W;
		u8Thm_Lid_Shutdown_Temp = TLOCAL_LID_CLOSE_SHUTDOWN_RPL_45W;
		u16Thm_Lid_Shutdown_Time = TIME_LOCAL_SHUTDOWN_RPL_45W;
		u8Thm_Lid_S4_Temp =	TLOCAL_LID_CLOSE_S4_RPL_45W;
		u16Thm_Lid_S4_Time = TIME_LOCAL_S4_RPL_45W;
		u8FanLockTripTemp =	Fanlock_S4_Temp_RPL_45W;
		u16FanLock_Time = Fanlock_S4_Time_RPL_45W;
		SET_MASK(u8PLATFORM_MISC, dual_fan_active);
#if (HP_GAMING_MODEL)

		if (IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN)
				|| IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_MAX_SPEED_EN))
		{
			while (index<(sizeof(ThermalTable1_FullSpeed)/sizeof(thermal)))
			{
				*asthermalVarsTable01[index].Fan_On=ThermalTable1_FullSpeed[index].CFan_On;
				*asthermalVarsTable01[index].Fan_Off=ThermalTable1_FullSpeed[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

				if (u8Thermal_Id == Use_IR_Sensor)
				{
					*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_IR_On;
					*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_IR_Off;
				}
				else
#endif
				{
					*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_NTC_On;
					*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_NTC_Off;
				}

				*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_FullSpeed[index].CFan1_Tar_RPM;
				*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_FullSpeed[index].CFan2_Tar_RPM;
				index++;
			}

			u8Fan1_Level = 1;
			u8Fan1_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan1_Tar_RPM;
			u8Fan2_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan2_Tar_RPM;
		}
		else
#endif
		{
			while (index<(sizeof(ThermalTable1_RPL_45W)/sizeof(thermal)))
			{
				*asthermalVarsTable01[index].Fan_On=ThermalTable1_RPL_45W[index].CFan_On;
				*asthermalVarsTable01[index].Fan_Off=ThermalTable1_RPL_45W[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

				if (u8Thermal_Id == Use_IR_Sensor)
				{
					*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_RPL_45W[index].CFan_IR_On;
					*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_RPL_45W[index].CFan_IR_Off;
				}
				else
#endif
				{
					*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_RPL_45W[index].CFan_NTC_On;
					*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_RPL_45W[index].CFan_NTC_Off;
				}

				*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_RPL_45W[index].CFan1_Tar_RPM;
				*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_RPL_45W[index].CFan2_Tar_RPM;
				index++;
			}
		}

		break;
#endif
#if (PROJECT_PLATFORM == OB3_TWL)

	case TWL_N_9W_TI_UMA:
	case TWL_N_9W_RTK_UMA:
	default:
		if (IS_MASK_SET(u8SYS_MISC4, ace_17))
		{
			/* 17" LCD */
			u8Fan1_ExcepLv = 0;
			u8Fan1_Max_Speed = K_FAN1_MAX_SPEED_TWL_9W_17Inch;	/* set Fan 1 Max RPM = 40 * 100 = 4000 */
			u8Fan2_Max_Speed = K_FAN2_MAX_SPEED_TWL_9W_17Inch;	/* set Fan 2 Max RPM = 0 * 100 = 0 */
			/* if DIS sku!!
			* N17 did NOT service D-Notify
			*/
			u8T_FAN_OVERRIDE_ON_TEMP = T_FAN_OVERRIDE_ON_TEMP_TWL_9W_17Inch;
			u8T_FAN_OVERRIDE_OFF_TEMP = T_FAN_OVERRIDE_OFF_TEMP_TWL_9W_17Inch;
			u8Thm_Dx_Threshold_H = 0;
			u8Thm_Dx_Threshold_L = 0;
			u8Local_Hot_Temp = TLOCAL_HOT_S4_TWL_9W_17Inch;
			u8Thmister_Hot_Time = TIME_LOCAL_HOT_S4_TWL_9W_17Inch;
			/* If set to 0, it's mean disable LID close Prochot/disable LID close shutdown (without HDMI) */
			u8Thm_Lid_Prochot_On = TLOCAL_PROCHOT_ON_TWL_9W_17Inch;
			u8Thm_Lid_Prochot_Off = TLOCAL_PROCHOT_OFF_TWL_9W_17Inch;
			u8Thm_Lid_Shutdown_Temp = TLOCAL_LID_CLOSE_SHUTDOWN_TWL_9W_17Inch;
			u16Thm_Lid_Shutdown_Time = TIME_LOCAL_SHUTDOWN_TWL_9W_17Inch;
			u8Thm_Lid_S4_Temp =	TLOCAL_LID_CLOSE_S4_TWL_9W_17Inch;
			u16Thm_Lid_S4_Time = TIME_LOCAL_S4_TWL_9W_17Inch;
			u8FanLockTripTemp =	Fanlock_S4_Temp_TWL_9W_17Inch;
			u16FanLock_Time = Fanlock_S4_Time_TWL_9W_17Inch;
			CLEAR_MASK(u8PLATFORM_MISC, dual_fan_active);
#if (HP_GAMING_MODEL)

			if (IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN)
					|| IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_MAX_SPEED_EN))
			{
				while (index<(sizeof(ThermalTable1_FullSpeed)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_FullSpeed[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_FullSpeed[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_FullSpeed[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_FullSpeed[index].CFan2_Tar_RPM;
					index++;
				}

				u8Fan1_Level = 1;
				u8Fan1_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan1_Tar_RPM;
				u8Fan2_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan2_Tar_RPM;
			}
			else
#endif
			{
				while (index<(sizeof(ThermalTable1_TWL_9W_17Inch)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_TWL_9W_17Inch[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_TWL_9W_17Inch[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_TWL_9W_17Inch[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_TWL_9W_17Inch[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_TWL_9W_17Inch[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_TWL_9W_17Inch[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_TWL_9W_17Inch[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_TWL_9W_17Inch[index].CFan2_Tar_RPM;
					index++;
				}
			}
		}
		else
		{
			/* 16" LCD */
			u8Fan1_ExcepLv = 0;
			u8Fan1_Max_Speed = K_FAN1_MAX_SPEED_TWL_9W_16Inch;	/* set Fan 1 Max RPM = 42 * 100 = 4200 */
			u8Fan2_Max_Speed = K_FAN2_MAX_SPEED_TWL_9W_16Inch;	/* set Fan 2 Max RPM = 0 * 100 = 0 */
			/* if DIS sku!!
			* N17 did NOT service D-Notify
			*/
			u8T_FAN_OVERRIDE_ON_TEMP = T_FAN_OVERRIDE_ON_TEMP_TWL_9W_16Inch;
			u8T_FAN_OVERRIDE_OFF_TEMP = T_FAN_OVERRIDE_OFF_TEMP_TWL_9W_16Inch;
			u8Thm_Dx_Threshold_H = 0;
			u8Thm_Dx_Threshold_L = 0;
			u8Local_Hot_Temp = TLOCAL_HOT_S4_TWL_9W_16Inch;
			u8Thmister_Hot_Time = TIME_LOCAL_HOT_S4_TWL_9W_16Inch;
			/* If set to 0, it's mean disable LID close Prochot/disable LID close shutdown (without HDMI) */
			u8Thm_Lid_Prochot_On = TLOCAL_PROCHOT_ON_TWL_9W_16Inch;
			u8Thm_Lid_Prochot_Off = TLOCAL_PROCHOT_OFF_TWL_9W_16Inch;
			u8Thm_Lid_Shutdown_Temp = TLOCAL_LID_CLOSE_SHUTDOWN_TWL_9W_16Inch;
			u16Thm_Lid_Shutdown_Time = TIME_LOCAL_SHUTDOWN_TWL_9W_16Inch;
			u8Thm_Lid_S4_Temp =	TLOCAL_LID_CLOSE_S4_TWL_9W_16Inch;
			u16Thm_Lid_S4_Time = TIME_LOCAL_S4_TWL_9W_16Inch;
			u8FanLockTripTemp =	Fanlock_S4_Temp_TWL_9W_16Inch;
			u16FanLock_Time = Fanlock_S4_Time_TWL_9W_16Inch;
			CLEAR_MASK(u8PLATFORM_MISC, dual_fan_active);
#if (HP_GAMING_MODEL)

			if (IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN)
					|| IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_MAX_SPEED_EN))
			{
				while (index<(sizeof(ThermalTable1_FullSpeed)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_FullSpeed[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_FullSpeed[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_FullSpeed[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_FullSpeed[index].CFan2_Tar_RPM;
					index++;
				}

				u8Fan1_Level = 1;
				u8Fan1_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan1_Tar_RPM;
				u8Fan2_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan2_Tar_RPM;
			}
			else
#endif
			{
				while (index<(sizeof(ThermalTable1_TWL_9W_16Inch)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_TWL_9W_16Inch[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_TWL_9W_16Inch[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_TWL_9W_16Inch[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_TWL_9W_16Inch[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_TWL_9W_16Inch[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_TWL_9W_16Inch[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_TWL_9W_16Inch[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_TWL_9W_16Inch[index].CFan2_Tar_RPM;
					index++;
				}
			}
		}

		break;

	case TWL_N_15W_TI_UMA:
	case TWL_N_15W_RTK_UMA:
		if (IS_MASK_SET(u8SYS_MISC4, ace_17))
		{
			/* 17" LCD */
			u8Fan1_ExcepLv = 0;
			u8Fan1_Max_Speed = K_FAN1_MAX_SPEED_TWL_15W_17Inch;	/* set Fan 1 Max RPM = 43 * 100 = 4300 */
			u8Fan2_Max_Speed = K_FAN2_MAX_SPEED_TWL_15W_17Inch;	/* set Fan 2 Max RPM = 0 * 100 = 0 */
			/* if DIS sku!!
			* N17 did NOT service D-Notify
			*/
			u8T_FAN_OVERRIDE_ON_TEMP = T_FAN_OVERRIDE_ON_TEMP_TWL_15W_17Inch;
			u8T_FAN_OVERRIDE_OFF_TEMP = T_FAN_OVERRIDE_OFF_TEMP_TWL_15W_17Inch;
			u8Thm_Dx_Threshold_H = 0;
			u8Thm_Dx_Threshold_L = 0;
			u8Local_Hot_Temp = TLOCAL_HOT_S4_TWL_15W_17Inch;
			u8Thmister_Hot_Time = TIME_LOCAL_HOT_S4_TWL_15W_17Inch;
			/* If set to 0, it's mean disable LID close Prochot/disable LID close shutdown (without HDMI) */
			u8Thm_Lid_Prochot_On = TLOCAL_PROCHOT_ON_TWL_15W_17Inch;
			u8Thm_Lid_Prochot_Off = TLOCAL_PROCHOT_OFF_TWL_15W_17Inch;
			u8Thm_Lid_Shutdown_Temp = TLOCAL_LID_CLOSE_SHUTDOWN_TWL_15W_17Inch;
			u16Thm_Lid_Shutdown_Time = TIME_LOCAL_SHUTDOWN_TWL_15W_17Inch;
			u8Thm_Lid_S4_Temp =	TLOCAL_LID_CLOSE_S4_TWL_15W_17Inch;
			u16Thm_Lid_S4_Time = TIME_LOCAL_S4_TWL_15W_17Inch;
			u8FanLockTripTemp =	Fanlock_S4_Temp_TWL_15W_17Inch;
			u16FanLock_Time = Fanlock_S4_Time_TWL_15W_17Inch;
			CLEAR_MASK(u8PLATFORM_MISC, dual_fan_active);
#if (HP_GAMING_MODEL)

			if (IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN)
					|| IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_MAX_SPEED_EN))
			{
				while (index<(sizeof(ThermalTable1_FullSpeed)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_FullSpeed[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_FullSpeed[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_FullSpeed[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_FullSpeed[index].CFan2_Tar_RPM;
					index++;
				}

				u8Fan1_Level = 1;
				u8Fan1_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan1_Tar_RPM;
				u8Fan2_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan2_Tar_RPM;
			}
			else
#endif
			{
				while (index<(sizeof(ThermalTable1_TWL_15W_17Inch)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_TWL_15W_17Inch[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_TWL_15W_17Inch[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_TWL_15W_17Inch[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_TWL_15W_17Inch[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_TWL_15W_17Inch[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_TWL_15W_17Inch[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_TWL_15W_17Inch[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_TWL_15W_17Inch[index].CFan2_Tar_RPM;
					index++;
				}
			}
		}
		else
		{
			/* 16" LCD */
			u8Fan1_ExcepLv = 0;
			u8Fan1_Max_Speed = K_FAN1_MAX_SPEED_TWL_15W_16Inch; /* set Fan 1 Max RPM = 42 * 100 = 4200 */
			u8Fan2_Max_Speed = K_FAN2_MAX_SPEED_TWL_15W_16Inch; /* set Fan 2 Max RPM = 0 * 100 = 0 */
			/* if DIS sku!!
			* N17 did NOT service D-Notify
			*/
			u8T_FAN_OVERRIDE_ON_TEMP = T_FAN_OVERRIDE_ON_TEMP_TWL_15W_16Inch;
			u8T_FAN_OVERRIDE_OFF_TEMP = T_FAN_OVERRIDE_OFF_TEMP_TWL_15W_16Inch;
			u8Thm_Dx_Threshold_H = 0;
			u8Thm_Dx_Threshold_L = 0;
			u8Local_Hot_Temp = TLOCAL_HOT_S4_TWL_15W_16Inch;
			u8Thmister_Hot_Time = TIME_LOCAL_HOT_S4_TWL_15W_16Inch;
			/* If set to 0, it's mean disable LID close Prochot/disable LID close shutdown (without HDMI) */
			u8Thm_Lid_Prochot_On = TLOCAL_PROCHOT_ON_TWL_15W_16Inch;
			u8Thm_Lid_Prochot_Off = TLOCAL_PROCHOT_OFF_TWL_15W_16Inch;
			u8Thm_Lid_Shutdown_Temp = TLOCAL_LID_CLOSE_SHUTDOWN_TWL_15W_16Inch;
			u16Thm_Lid_Shutdown_Time = TIME_LOCAL_SHUTDOWN_TWL_15W_16Inch;
			u8Thm_Lid_S4_Temp =	TLOCAL_LID_CLOSE_S4_TWL_15W_16Inch;
			u16Thm_Lid_S4_Time = TIME_LOCAL_S4_TWL_15W_16Inch;
			u8FanLockTripTemp =	Fanlock_S4_Temp_TWL_15W_16Inch;
			u16FanLock_Time = Fanlock_S4_Time_TWL_15W_16Inch;
			CLEAR_MASK(u8PLATFORM_MISC, dual_fan_active);
#if (HP_GAMING_MODEL)

			if (IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN)
					|| IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_MAX_SPEED_EN))
			{
				while (index<(sizeof(ThermalTable1_FullSpeed)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_FullSpeed[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_FullSpeed[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_FullSpeed[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_FullSpeed[index].CFan2_Tar_RPM;
					index++;
				}

				u8Fan1_Level = 1;
				u8Fan1_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan1_Tar_RPM;
				u8Fan2_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan2_Tar_RPM;
			}
			else
#endif
			{
				while (index<(sizeof(ThermalTable1_TWL_15W_16Inch)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_TWL_15W_16Inch[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_TWL_15W_16Inch[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_TWL_15W_16Inch[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_TWL_15W_16Inch[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_TWL_15W_16Inch[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_TWL_15W_16Inch[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_TWL_15W_16Inch[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_TWL_15W_16Inch[index].CFan2_Tar_RPM;
					index++;
				}
			}
		}

		break;
#endif
#if (PROJECT_PLATFORM == OB3_ARL)

	case ARL_U_15W_TI_UMA:
	case ARL_U_15W_RTK_UMA:
	default:
		if (IS_MASK_SET(u8SYS_MISC4, ace_17))
		{
			u8Fan1_ExcepLv = 0;
			u8Fan1_Max_Speed = K_FAN1_MAX_SPEED_ARL_15W_17Inch;	/* set Fan 1 Max RPM = 43 * 100 = 4300 */
			u8Fan2_Max_Speed = K_FAN2_MAX_SPEED_ARL_15W_17Inch;	/* set Fan 2 Max RPM = 0 * 100 = 0 */
			/* if DIS sku!!
			* N17 did NOT service D-Notify
			*/
			u8T_FAN_OVERRIDE_ON_TEMP = T_FAN_OVERRIDE_ON_TEMP_ARL_15W_17Inch;
			u8T_FAN_OVERRIDE_OFF_TEMP = T_FAN_OVERRIDE_OFF_TEMP_ARL_15W_17Inch;
			u8Thm_Dx_Threshold_H = 0;
			u8Thm_Dx_Threshold_L = 0;
			u8Local_Hot_Temp = TLOCAL_HOT_S4_ARL_15W_17Inch;
			u8Thmister_Hot_Time = TIME_LOCAL_HOT_S4_ARL_15W_17Inch;
			/* If set to 0, it's mean disable LID close Prochot/disable LID close shutdown (without HDMI) */
			u8Thm_Lid_Prochot_On = TLOCAL_PROCHOT_ON_ARL_15W_17Inch;
			u8Thm_Lid_Prochot_Off = TLOCAL_PROCHOT_OFF_ARL_15W_17Inch;
			u8Thm_Lid_Shutdown_Temp = TLOCAL_LID_CLOSE_SHUTDOWN_ARL_15W_17Inch;
			u16Thm_Lid_Shutdown_Time = TIME_LOCAL_SHUTDOWN_ARL_15W_17Inch;
			u8Thm_Lid_S4_Temp =	TLOCAL_LID_CLOSE_S4_ARL_15W;
			u16Thm_Lid_S4_Time = TIME_LOCAL_S4_ARL_15W;
			u8FanLockTripTemp =	Fanlock_S4_Temp_ARL_15W;
			u16FanLock_Time = Fanlock_S4_Time_ARL_15W;
			CLEAR_MASK(u8PLATFORM_MISC, dual_fan_active);
#if (HP_GAMING_MODEL)

			if (IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN)
					|| IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_MAX_SPEED_EN))
			{
				while (index<(sizeof(ThermalTable1_FullSpeed)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_FullSpeed[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_FullSpeed[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_FullSpeed[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_FullSpeed[index].CFan2_Tar_RPM;
					index++;
				}

				u8Fan1_Level = 1;
				u8Fan1_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan1_Tar_RPM;
				u8Fan2_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan2_Tar_RPM;
			}
			else
#endif
			{
				while (index<(sizeof(ThermalTable1_ARL_15W_17Inch)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_ARL_15W_17Inch[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_ARL_15W_17Inch[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_ARL_15W_17Inch[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_ARL_15W_17Inch[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_ARL_15W_17Inch[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_ARL_15W_17Inch[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_ARL_15W_17Inch[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_ARL_15W_17Inch[index].CFan2_Tar_RPM;
					index++;
				}
			}
		}
		else
		{
			u8Fan1_ExcepLv = 0;
			u8Fan1_Max_Speed = K_FAN1_MAX_SPEED_ARL_15W_16Inch;	/* set Fan 1 Max RPM = 42 * 100 = 4200 */
			u8Fan2_Max_Speed = K_FAN2_MAX_SPEED_ARL_15W_16Inch;	/* set Fan 2 Max RPM = 0 * 100 = 0 */
			/* if DIS sku!!
			* N17 did NOT service D-Notify
			*/
			u8T_FAN_OVERRIDE_ON_TEMP = T_FAN_OVERRIDE_ON_TEMP_ARL_15W_16Inch;
			u8T_FAN_OVERRIDE_OFF_TEMP = T_FAN_OVERRIDE_OFF_TEMP_ARL_15W_16Inch;
			u8Thm_Dx_Threshold_H = 0;
			u8Thm_Dx_Threshold_L = 0;
			u8Local_Hot_Temp = TLOCAL_HOT_S4_ARL_15W_16Inch;
			u8Thmister_Hot_Time = TIME_LOCAL_HOT_S4_ARL_15W_16Inch;
			/* If set to 0, it's mean disable LID close Prochot/disable LID close shutdown (without HDMI) */
			u8Thm_Lid_Prochot_On = TLOCAL_PROCHOT_ON_ARL_15W_16Inch;
			u8Thm_Lid_Prochot_Off = TLOCAL_PROCHOT_OFF_ARL_15W_16Inch;
			u8Thm_Lid_Shutdown_Temp = TLOCAL_LID_CLOSE_SHUTDOWN_ARL_15W_16Inch;
			u16Thm_Lid_Shutdown_Time = TIME_LOCAL_SHUTDOWN_ARL_15W_16Inch;
			u8Thm_Lid_S4_Temp =	TLOCAL_LID_CLOSE_S4_ARL_15W;
			u16Thm_Lid_S4_Time = TIME_LOCAL_S4_ARL_15W;
			u8FanLockTripTemp =	Fanlock_S4_Temp_ARL_15W;
			u16FanLock_Time = Fanlock_S4_Time_ARL_15W;
			CLEAR_MASK(u8PLATFORM_MISC, dual_fan_active);
#if (HP_GAMING_MODEL)

			if (IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN)
					|| IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_MAX_SPEED_EN))
			{
				while (index<(sizeof(ThermalTable1_FullSpeed)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_FullSpeed[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_FullSpeed[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_FullSpeed[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_FullSpeed[index].CFan2_Tar_RPM;
					index++;
				}

				u8Fan1_Level = 1;
				u8Fan1_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan1_Tar_RPM;
				u8Fan2_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan2_Tar_RPM;
			}
			else
#endif
			{
				while (index<(sizeof(ThermalTable1_ARL_15W_16Inch)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_ARL_15W_16Inch[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_ARL_15W_16Inch[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_ARL_15W_16Inch[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_ARL_15W_16Inch[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_ARL_15W_16Inch[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_ARL_15W_16Inch[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_ARL_15W_16Inch[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_ARL_15W_16Inch[index].CFan2_Tar_RPM;
					index++;
				}
			}
		}

		break;

	case ARL_H_45W_TI_UMA:
	case ARL_H_45W_RTK_UMA:
		u8Fan1_ExcepLv = 0;
		u8Fan1_Max_Speed = K_FAN1_MAX_SPEED_ARL_45W;	/* set Fan 1 Max RPM = 48 * 100 = 4800 */
		u8Fan2_Max_Speed = K_FAN2_MAX_SPEED_ARL_45W;	/* set Fan 2 Max RPM = 52 * 100 = 5200 */
		/* if DIS sku!!
		* N17 did NOT service D-Notify
		*/
		u8T_FAN_OVERRIDE_ON_TEMP = T_FAN_OVERRIDE_ON_TEMP_ARL_45W_16Inch;
		u8T_FAN_OVERRIDE_OFF_TEMP = T_FAN_OVERRIDE_OFF_TEMP_ARL_45W_16Inch;
		u8Thm_Dx_Threshold_H = 0;
		u8Thm_Dx_Threshold_L = 0;
		u8Local_Hot_Temp = TLOCAL_HOT_S4_ARL_45W;
		u8Thmister_Hot_Time = TIME_LOCAL_HOT_S4_ARL_45W;
		/* If set to 0, it's mean disable LID close Prochot/disable LID close shutdown (without HDMI) */
		u8Thm_Lid_Prochot_On = TLOCAL_PROCHOT_ON_ARL_45W;
		u8Thm_Lid_Prochot_Off = TLOCAL_PROCHOT_OFF_ARL_45W;
		u8Thm_Lid_Shutdown_Temp = TLOCAL_LID_CLOSE_SHUTDOWN_ARL_45W;
		u16Thm_Lid_Shutdown_Time = TIME_LOCAL_SHUTDOWN_ARL_45W;
		u8Thm_Lid_S4_Temp =	TLOCAL_LID_CLOSE_S4_ARL_45W;
		u16Thm_Lid_S4_Time = TIME_LOCAL_S4_ARL_45W;
		u8FanLockTripTemp =	Fanlock_S4_Temp_ARL_45W;
		u16FanLock_Time = Fanlock_S4_Time_ARL_45W;
		SET_MASK(u8PLATFORM_MISC, dual_fan_active);
#if (HP_GAMING_MODEL)

		if (IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN)
				|| IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_MAX_SPEED_EN))
		{
			while (index<(sizeof(ThermalTable1_FullSpeed)/sizeof(thermal)))
			{
				*asthermalVarsTable01[index].Fan_On=ThermalTable1_FullSpeed[index].CFan_On;
				*asthermalVarsTable01[index].Fan_Off=ThermalTable1_FullSpeed[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

				if (u8Thermal_Id == Use_IR_Sensor)
				{
					*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_IR_On;
					*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_IR_Off;
				}
				else
#endif
				{
					*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_NTC_On;
					*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_NTC_Off;
				}

				*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_FullSpeed[index].CFan1_Tar_RPM;
				*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_FullSpeed[index].CFan2_Tar_RPM;
				index++;
			}

			u8Fan1_Level = 1;
			u8Fan1_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan1_Tar_RPM;
			u8Fan2_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan2_Tar_RPM;
		}
		else
#endif
		{
			while (index<(sizeof(ThermalTable1_ARL_45W)/sizeof(thermal)))
			{
				*asthermalVarsTable01[index].Fan_On=ThermalTable1_ARL_45W[index].CFan_On;
				*asthermalVarsTable01[index].Fan_Off=ThermalTable1_ARL_45W[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

				if (u8Thermal_Id == Use_IR_Sensor)
				{
					*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_ARL_45W[index].CFan_IR_On;
					*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_ARL_45W[index].CFan_IR_Off;
				}
				else
#endif
				{
					*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_ARL_45W[index].CFan_NTC_On;
					*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_ARL_45W[index].CFan_NTC_Off;
				}

				*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_ARL_45W[index].CFan1_Tar_RPM;
				*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_ARL_45W[index].CFan2_Tar_RPM;
				index++;
			}
		}

		break;
#endif
#if (PROJECT_PLATFORM == OB3_WCL)

	case WCL_U_15W_TI_UMA:
	case WCL_U_15W_RTK_UMA:
	default:
		if (IS_MASK_SET(u8SYS_MISC4, ace_17))
		{
			u8Fan1_ExcepLv = 0;
			u8Fan1_Max_Speed = K_FAN1_MAX_SPEED_WCL_15W_17Inch;	/* set Fan 1 Max RPM = 43 * 100 = 4300 */
			u8Fan2_Max_Speed = K_FAN2_MAX_SPEED_WCL_15W_17Inch;	/* set Fan 2 Max RPM = 0 * 100 = 0 */
			/* if DIS sku!!
			* N17 did NOT service D-Notify
			*/
			u8T_FAN_OVERRIDE_ON_TEMP = T_FAN_OVERRIDE_ON_TEMP_WCL_15W_17Inch;
			u8T_FAN_OVERRIDE_OFF_TEMP = T_FAN_OVERRIDE_OFF_TEMP_WCL_15W_17Inch;
			u8Thm_Dx_Threshold_H = 0;
			u8Thm_Dx_Threshold_L = 0;
			u8Local_Hot_Temp = TLOCAL_HOT_S4_WCL_15W_17Inch;
			u8Thmister_Hot_Time = TIME_LOCAL_HOT_S4_WCL_15W_17Inch;
			/* If set to 0, it's mean disable LID close Prochot/disable LID close shutdown (without HDMI) */
			u8Thm_Lid_Prochot_On = TLOCAL_PROCHOT_ON_WCL_15W_17Inch;
			u8Thm_Lid_Prochot_Off = TLOCAL_PROCHOT_OFF_WCL_15W_17Inch;
			u8Thm_Lid_Shutdown_Temp = TLOCAL_LID_CLOSE_SHUTDOWN_WCL_15W_17Inch;
			u16Thm_Lid_Shutdown_Time = TIME_LOCAL_SHUTDOWN_WCL_15W_17Inch;
			u8Thm_Lid_S4_Temp =	TLOCAL_LID_CLOSE_S4_WCL_15W_17Inch;
			u16Thm_Lid_S4_Time = TIME_LOCAL_S4_WCL_15W_17Inch;
			u8FanLockTripTemp =	Fanlock_S4_Temp_WCL_15W_17Inch;
			u16FanLock_Time = Fanlock_S4_Time_WCL_15W_17Inch;
			CLEAR_MASK(u8PLATFORM_MISC, dual_fan_active);
#if (HP_GAMING_MODEL)

			if (IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN)
					|| IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_MAX_SPEED_EN))
			{
				while (index<(sizeof(ThermalTable1_FullSpeed)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_FullSpeed[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_FullSpeed[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_FullSpeed[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_FullSpeed[index].CFan2_Tar_RPM;
					index++;
				}

				u8Fan1_Level = 1;
				u8Fan1_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan1_Tar_RPM;
				u8Fan2_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan2_Tar_RPM;
			}
			else
#endif
			{
				while (index<(sizeof(ThermalTable1_WCL_15W_17Inch)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_WCL_15W_17Inch[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_WCL_15W_17Inch[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_WCL_15W_17Inch[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_WCL_15W_17Inch[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_WCL_15W_17Inch[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_WCL_15W_17Inch[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_WCL_15W_17Inch[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_WCL_15W_17Inch[index].CFan2_Tar_RPM;
					index++;
				}
			}
		}
		else
		{
			u8Fan1_ExcepLv = 0;
			u8Fan1_Max_Speed = K_FAN1_MAX_SPEED_WCL_15W_16Inch;	/* set Fan 1 Max RPM = 43 * 100 = 4300 */
			u8Fan2_Max_Speed = K_FAN2_MAX_SPEED_WCL_15W_16Inch;	/* set Fan 2 Max RPM = 0 * 100 = 0 */
			/* if DIS sku!!
			* N17 did NOT service D-Notify
			*/
			u8T_FAN_OVERRIDE_ON_TEMP = T_FAN_OVERRIDE_ON_TEMP_WCL_15W_16Inch;
			u8T_FAN_OVERRIDE_OFF_TEMP = T_FAN_OVERRIDE_OFF_TEMP_WCL_15W_16Inch;
			u8Thm_Dx_Threshold_H = 0;
			u8Thm_Dx_Threshold_L = 0;
			u8Local_Hot_Temp = TLOCAL_HOT_S4_WCL_15W_16Inch;
			u8Thmister_Hot_Time = TIME_LOCAL_HOT_S4_WCL_15W_16Inch;
			/* If set to 0, it's mean disable LID close Prochot/disable LID close shutdown (without HDMI) */
			u8Thm_Lid_Prochot_On = TLOCAL_PROCHOT_ON_WCL_15W_16Inch;
			u8Thm_Lid_Prochot_Off = TLOCAL_PROCHOT_OFF_WCL_15W_16Inch;
			u8Thm_Lid_Shutdown_Temp = TLOCAL_LID_CLOSE_SHUTDOWN_WCL_15W_16Inch;
			u16Thm_Lid_Shutdown_Time = TIME_LOCAL_SHUTDOWN_WCL_15W_16Inch;
			u8Thm_Lid_S4_Temp =	TLOCAL_LID_CLOSE_S4_WCL_15W_16Inch;
			u16Thm_Lid_S4_Time = TIME_LOCAL_S4_WCL_15W_16Inch;
			u8FanLockTripTemp =	Fanlock_S4_Temp_WCL_15W_16Inch;
			u16FanLock_Time = Fanlock_S4_Time_WCL_15W_16Inch;
			CLEAR_MASK(u8PLATFORM_MISC, dual_fan_active);
#if (HP_GAMING_MODEL)

			if (IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN)
					|| IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_MAX_SPEED_EN))
			{
				while (index<(sizeof(ThermalTable1_FullSpeed)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_FullSpeed[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_FullSpeed[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_FullSpeed[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_FullSpeed[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_FullSpeed[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_FullSpeed[index].CFan2_Tar_RPM;
					index++;
				}

				u8Fan1_Level = 1;
				u8Fan1_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan1_Tar_RPM;
				u8Fan2_CPUTbl_RPM = *asthermalVarsTable01[u8Fan1_Level].Fan2_Tar_RPM;
			}
			else
#endif
			{
				while (index<(sizeof(ThermalTable1_WCL_15W_16Inch)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_WCL_15W_16Inch[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_WCL_15W_16Inch[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_WCL_15W_16Inch[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_WCL_15W_16Inch[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_WCL_15W_16Inch[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_WCL_15W_16Inch[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_WCL_15W_16Inch[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_WCL_15W_16Inch[index].CFan2_Tar_RPM;
					index++;
				}
			}
		}

		break;
#endif
	}
}

/*
 * Init. thermal table 2
 */
void InitThermalTable2(void)
{
	UINT8 index;
	index = 0x00;

	switch (u8Board_Id)
	{
	default:
		u8Fan2_ExcepLv = 0;
#if (HP_GAMING_MODEL)

		if (IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN)
				|| IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_MAX_SPEED_EN))
		{
			while (index<(sizeof(ThermalTable2_FullSpeed)/sizeof(thermal)))
			{
				*asthermalVarsTable02[index].Fan_On=ThermalTable2_FullSpeed[index].CFan_On;
				*asthermalVarsTable02[index].Fan_Off=ThermalTable2_FullSpeed[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

				if (u8Thermal_Id == Use_IR_Sensor)
				{
					*asthermalVarsTable02[index].Fan_Snsr_On=ThermalTable2_FullSpeed[index].CFan_IR_On;
					*asthermalVarsTable02[index].Fan_Snsr_Off=ThermalTable2_FullSpeed[index].CFan_IR_Off;
				}
				else
#endif
				{
					*asthermalVarsTable02[index].Fan_Snsr_On=ThermalTable2_FullSpeed[index].CFan_NTC_On;
					*asthermalVarsTable02[index].Fan_Snsr_Off=ThermalTable2_FullSpeed[index].CFan_NTC_Off;
				}

				*asthermalVarsTable02[index].Fan1_Tar_RPM=ThermalTable2_FullSpeed[index].CFan1_Tar_RPM;
				*asthermalVarsTable02[index].Fan2_Tar_RPM=ThermalTable2_FullSpeed[index].CFan2_Tar_RPM;
				index++;
			}

			u8Fan2_Level = 1;
			u8Fan1_VGATbl_RPM = *asthermalVarsTable02[u8Fan2_Level].Fan1_Tar_RPM;
			u8Fan2_VGATbl_RPM = *asthermalVarsTable02[u8Fan2_Level].Fan2_Tar_RPM;
		}
		else
#endif
		{
			while (index<(sizeof(ThermalTable2_UMA_Only)/sizeof(thermal)))
			{
				*asthermalVarsTable02[index].Fan_On=ThermalTable2_UMA_Only[index].CFan_On;
				*asthermalVarsTable02[index].Fan_Off=ThermalTable2_UMA_Only[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

				if (u8Thermal_Id == Use_IR_Sensor)
				{
					*asthermalVarsTable02[index].Fan_Snsr_On=ThermalTable2_UMA_Only[index].CFan_IR_On;
					*asthermalVarsTable02[index].Fan_Snsr_Off=ThermalTable2_UMA_Only[index].CFan_IR_Off;
				}
				else
#endif
				{
					*asthermalVarsTable02[index].Fan_Snsr_On=ThermalTable2_UMA_Only[index].CFan_NTC_On;
					*asthermalVarsTable02[index].Fan_Snsr_Off=ThermalTable2_UMA_Only[index].CFan_NTC_Off;
				}

				*asthermalVarsTable02[index].Fan1_Tar_RPM=ThermalTable2_UMA_Only[index].CFan1_Tar_RPM;
				*asthermalVarsTable02[index].Fan2_Tar_RPM=ThermalTable2_UMA_Only[index].CFan2_Tar_RPM;
				index++;
			}
		}

		break;
	}
}

/**
 * @brief Turns Fan 1 to full power and sets the full-on timer.
 *
 * This function sets Fan 1 to its maximum value by calling SetFan1Value
 * with u8Fan_Max_Value, and initializes the full-on time counter
 * (u8Fan1_FullOn_Time) to FullOnCounter.
 */
void Fan1FullOn(void)		// [CHECKED]
{
	SetFan1Value(u8Fan_Max_Value);
	u8Fan1_FullOn_Time = FullOnCounter;
}

/**
 * @brief Turns Fan 2 to full power and resets the full-on timer.
 *
 * This function sets Fan 2 to its maximum value by calling SetFan2Value with
 * u8Fan_Max_Value. It also resets the full-on timer by assigning FullOnCounter
 * to u8Fan2_FullOn_Time.
 */
void Fan2FullOn(void)		// [CHECKED]
{
	SetFan2Value(u8Fan_Max_Value);
	u8Fan2_FullOn_Time = FullOnCounter;
}

/**
 * @brief Turns Fan 1 completely off.
 *
 * This function sets the target RPM and current speed of Fan 1 to zero,
 * updates the fan speed accordingly, and sets the fan control value to 0.
 * It ensures that Fan 1 is fully stopped.
 */
void Fan1FullOff(void)		// [CHECKED]
{
	u16Target_RPM1 = 0x0000;
	u16Fan1_Speed = 0x0000;
	SetFan1Speed(u16Fan1_Speed);
	SetFan1Value(0x00);
}

/**
 * @brief Turns Fan 2 completely off.
 *
 * This function sets the target RPM and speed of Fan 2 to zero,
 * then updates the hardware registers to ensure the fan is fully stopped.
 * It calls SetFan2Speed() to set the speed and SetFan2Value() to set the control value.
 */
void Fan2FullOff(void)		// [CHECKED]
{
	u16Target_RPM2 = 0x0000;
	u16Fan2_Speed = 0x0000;
	SetFan2Speed(u16Fan2_Speed);
	SetFan2Value(0x00);
}

/**
 * @brief Initializes the fan control system and related temperature variables.
 *
 * This function sets up the initial values for the PWM fan, temperature counters,
 * and temperature readings for CPU and GPU (if supported). It also handles the
 * fan output based on the AMD_MODERN_STANDBY_S3 flag and the host control status.
 * Additionally, it initializes variables for dual-core thermal sensors if enabled,
 * and resets various counters and flags related to fan and temperature monitoring.
 *
 * Key operations:
 * - Sets initial and maximum PWM values for the fan.
 * - Controls fan output depending on system standby state and host control flag.
 * - Initializes CPU and GPU temperature variables and indices.
 * - Handles dual-core temperature sensor initialization if enabled.
 * - Resets counters and flags related to temperature and fan monitoring.
 */
void FanInitOn(void)
{
	/*
	 * PWM fan
	 */
	u8Fan_Init_Value = PWM_FanInitValue;
	u8Fan_Max_Value = PWM_MaxOutValue;
#ifdef AMD_MODERN_STANDBY_S3

	if (!u8HOST_CS_FLAG)
	{
		SetFan1Value(u8Fan_Init_Value);
		SetFan2Value(u8Fan_Init_Value);
	}
	else
	{
		SetFan1Value(0x00);
		SetFan2Value(0x00);
	}

#else
	SetFan1Value(0x00);
	SetFan2Value(0x00);
#endif
	u8thm_Skip_Time = SkipCPUTempCnt;
	u8CPU_TEMP = INIT_CPU_TEMP;
	u8CPU_8S_Temp = INIT_CPU_TEMP;
	uCPU_Temp_Data.bCPU_16S_Temp = INIT_CPU_TEMP;
	uCPU_Temp_Data.bCPU_32S_Temp = INIT_CPU_TEMP;
	uCPU_Temp_Data.bCPU_64S_Temp = INIT_CPU_TEMP;
	u8CPU_8S_Temp_Index = 0x00;
	uCPU_Temp_Data.CPU_Temp_32s_Index = 0x00;
	uCPU_Temp_Data.CPU_Temp_64s_Index = 0x00;
#if (VGA_TEMP_SENSOR_SUPPORT)
	u8GPU_TEMP = InitVGATemp;
	u8GPU_Avg_Temp = InitVGATemp;
	u8CPU_Temp_Index = 0x00;
#endif

	if (IS_MASK_SET(u8Thermal_Flag,DaulCoreThermalSensor))
	{
		/*
		 * The ram for CPU core #2 Temperature
		 */
		u8CORE2_TEMP = INIT_CPU_TEMP;
		u8Core2_Avg_Temp = INIT_CPU_TEMP;
		u8Core2_Temp_Index = 0x00;
	}

	CpuReadPassTask();
	ClearGPUReadFailCounter();
	// CLEAR_MASK(u8RTM_EVENT,fan_not_always_on);
	u8GPU_OTP_S4_Time = 0x00;
	u16GPU_OTP_S5_Time = 0x00;
	//FanTestCnt=0;
}

/**
 * @brief Initializes all fan-related variables and hardware to the "off" state.
 *
 * This function resets all target RPMs, error counters, temperature readings, and fan control variables to zero.
 * It also clears relevant status and error flags, ensuring the fan system is in a known, safe "off" state.
 * If supported, it initializes the fan noise signal subsystem.
 *
 * Actions performed:
 * - Sets all target fan RPMs and intermediate RPM variables to zero.
 * - Resets quick start status, error counters, and fan speed error counters.
 * - Sets fan hardware outputs to zero (fans off).
 * - Resets all fan level and temperature tracking variables.
 * - Clears thermal and system event flags.
 * - Initializes fan noise signal subsystem if supported.
 *
 * This function is typically called during system initialization or when the fan system needs to be safely shut down.
 */
void FanInitOff(void)
{
	u16Target_RPM1 = 0x0000;
	u16Target_RPM2 = 0x0000;
	u16Target_0P8_RPM1 = 0x0000;
	u16Target_0P8_RPM2 = 0x0000;
	u8Fan_QuickStart_Status = 0;
	/* Clear the number of consecutive errors */
	u8Fan_Error_Time = 0;
	/* Reset count of fan error speed status */
	u8FanSpeed_Error_Time = 0;
	SetFan1Value(0x00);
	SetFan2Value(0x00);
	u8Fan1_Level=0x00;
	u8Fan2_Level=0x00;
	u8Fan1_CPUTbl_RPM=0x00;
	u8Fan1_VGATbl_RPM=0x00;
	u8Fan2_CPUTbl_RPM=0x00;
	u8Fan2_VGATbl_RPM=0x00;
	u8CPU_TEMP=0x00;
	u8CORE2_TEMP=0x00;
	u8CPU_8S_Temp = 0x00;
	u8Core2_Avg_Temp = 0x00;
#if (VGA_TEMP_SENSOR_SUPPORT)
	u8GPU_TEMP = 0x00;
	u8GPU_Avg_Temp = 0x00;
#endif
	u8CPU_Temp_Last=0x00;
	u8SYSTEM_TEMP=0x00;
	u8CPU_TjMax = 0x00;
	u8CPU_TjMax_Read_Time = 0x00;
	CLEAR_MASK(u8Thermal_Flag,IRSensorInitOK+ThmSensor1InitOK+ThmSensor1InitOK);
	CLEAR_MASK(u8Thermal_Flag,ReadCPUError);
	CLEAR_MASK(u8Thermal_Flag,DaulCoreThermalSensor);
	CLEAR_MASK(u8RTM_EVENT,cpu_hot_to_s4);
	CLEAR_MASK(u8RTM_EVENT,gpu_hot_to_s4);
	CLEAR_MASK(u8RTM_EVENT, fan_lock_hot_to_s4);
	// u8RTM_EVENT,Gpu2HotThrot=0;
	CLEAR_MASK(u8SYS_MISC3,gpu_smbus_fail);
	CLEAR_MASK(u8SYS_MISC3,local_sensor_fail);
#if (FAN_NOISE_SIGNAL_SUPPORT)
	FanNoiseSignal_Init();
#endif
}

/**
 * @brief Retrieves and calculates the current speed (RPM) of Fan 1.
 *
 * This function reads the tachometer high and low byte registers for Fan 1,
 * calculates the fan speed in RPM, and applies necessary corrections:
 * - If the fan is set to ALT PWM type and the PWM value is 0, the speed is forced to 0.
 * - If the tachometer registers are non-zero, the speed is calculated using the formula:
 *   RPM = 4312500 / TACH1P / ((tach_H * 256) + tach_L)
 * - The calculated speed is capped at RPM1Max.
 * - If the PWM value is 0, the speed is set to 0 regardless of tachometer values.
 * The function may also send the RPM value via UART for debugging and updates the system
 * with the new fan speed.
 */
void GetFan1Speed(void)		// [CHECKED]
{
	UINT8 tach_H;
	UINT8 tach_L;
	tach_H = F1TMRR;
	tach_L = F1TLRR;

	if ((Fan1_PWM_TYPE == ALT) && (u8Fan1_Value == 0))
	{
		/*
		 * Avoid the Fan tach from keeping non correct (ex: 54xx RPM)
		 * when PWM duty is 0.
		 */
		u16Fan1_Speed = 0;
	}
	else if ((tach_H != 0x00) || (tach_L != 0x00))
	{
		u16Fan1_Speed = (4312500/TACH1P/((tach_H*256) + tach_L));

		if (u16Fan1_Speed > RPM1Max)
		{
			u16Fan1_Speed = RPM1Max;
		}
	}
	else
	{
		u16Fan1_Speed = 0;
	}

	if (u8Fan1_Value == 0)
	{
		u16Fan1_Speed = 0;
	}

#ifdef UART_DEBUG
	TxMsg_Fan1_RPM(u16Fan1_Speed);
#endif
	SetFan1Speed(u16Fan1_Speed);
}

/**
 * @brief Retrieves and calculates the current speed (RPM) of Fan 2.
 *
 * This function reads the tachometer high and low byte registers for Fan 2,
 * calculates the fan speed in RPM, and handles special cases such as when the
 * PWM duty cycle is zero or when the tachometer registers are zero. The result
 * is clamped to a maximum RPM value if necessary. The calculated speed is then
 * optionally sent via UART for debugging and set using SetFan2Speed().
 *
 * Special handling is included to avoid reporting incorrect RPM values when
 * the fan PWM is set to zero.
 *
 * @note The calculation uses the formula: RPM = 4312500 / TACH1P / ((tach_H * 256) + tach_L)
 *       where TACH1P is a constant representing the number of pulses per revolution.
 *
 * @see SetFan2Speed
 * @see TxMsg_Fan2_RPM
 */
void GetFan2Speed(void)		// [CHECKED]
{
	UINT8 tach_H;
	UINT8 tach_L;
	tach_H = F2TMRR;
	tach_L = F2TLRR;

	if ((Fan2_PWM_TYPE == ALT) && (u8Fan2_Value == 0))
	{
		/*
		 * Avoid the Fan tach from keeping non correct (ex: 54xx RPM)
		 * when PWM duty is 0.
		 */
		u16Fan2_Speed = 0;
	}
	else if ((tach_H != 0x00) || (tach_L != 0x00))
	{
		u16Fan2_Speed = (4312500/TACH1P/((tach_H*256) + tach_L));

		if (u16Fan2_Speed > RPM1Max)
		{
			u16Fan2_Speed = RPM1Max;
		}
	}
	else
	{
		u16Fan2_Speed = 0;
	}

	if (u8Fan2_Value == 0)
	{
		u16Fan2_Speed = 0;
	}

#ifdef UART_DEBUG
	TxMsg_Fan2_RPM(u16Fan2_Speed);
#endif
	SetFan2Speed(u16Fan2_Speed);
}

/**
 * @brief Controls the operation of Fan 1 based on various control modes and input parameters.
 *
 * This function manages the speed and state of Fan 1 according to several possible control modes:
 * - Percentage-based control (u8SET_FAN1_PERCENT)
 * - RPM debug mode (u8Fan1_Dbg_RPM)
 * - HPCC (High Performance Cooling Control) mode (u8SET_FAN1_PWM)
 * - Normal/automatic control mode
 *
 * The function determines the appropriate control owner, calculates the target RPM, and adjusts the fan value accordingly.
 * It also includes support for fan noise signal handling if enabled via FAN_NOISE_SIGNAL_SUPPORT.
 *
 * Control Modes:
 * 1. Percentage-based control: Sets fan speed based on a percentage value, ensuring it does not exceed 100%.
 * 2. RPM debug mode: Directly sets fan speed based on a debug RPM value for testing or calibration.
 * 3. HPCC mode: Controls the fan using PWM values under specific system conditions.
 * 4. Normal/automatic mode: Uses temperature tables or diagnostic flags to determine fan operation, including full off.
 *
 * Additional Features:
 * - Handles special cases such as fan initialization, full off, and speed ramping.
 * - Maintains and updates fan control status and speed percentage.
 * - Optionally manages fan noise signal timing and expected speed tracking.
 *
 * @note The function uses several global variables and hardware-specific macros for fan control and system state.
 * @note Some features are conditionally compiled based on preprocessor directives.
 */
void process_fan1(void)		// [CHECKED]
{
	/* for fan1 control method! */
	if (u8SET_FAN1_PERCENT != 0xFF)
	{
		u8FAN_CTRL_OWNER = 0x01;

		if (u8SET_FAN1_PERCENT > 100)
		{
			/* great then 100% */
			u8SET_FAN1_PERCENT = 100;
		}

		u16Target_RPM1 = u8SET_FAN1_PERCENT * u8Fan1_Max_Speed;

		if ((u16Fan1_Speed == 0) && (u16Target_RPM1 != 0))
		{
			SetFan1Value(u8Fan_Init_Value);
		}
		else
		{
			if (u16Target_RPM1 == 0)
			{
				SetFan1Value(0x00);
			}
			else if (u16Target_RPM1 > u16Fan1_Speed)
			{
				if (u8Fan1_Value < u8Fan_Max_Value)
				{
					SetFan1Value(++u8Fan1_Value);
				}
			}
			else if (u16Target_RPM1 < u16Fan1_Speed)
			{
				if (u8Fan1_Value > u8Fan_Min_Value)
				{
					SetFan1Value(--u8Fan1_Value);
				}
			}
		}
	}
	else if (u8Fan1_Dbg_RPM != 0x00)
	{
		/* In RPM debug mode */
		u8FAN_CTRL_OWNER = 0x02;
		u16Target_RPM1 = u8Fan1_Dbg_RPM * 100;

		if (u16Fan1_Speed == 0)
		{
			SetFan1Value(u8Fan_Init_Value);
		}
		else
		{
#if (FAN_NOISE_SIGNAL_SUPPORT)

			if ((u16Target_RPM1 - RPMACC) > u16Fan1_Speed)
#else
			if (u16Target_RPM1 > u16Fan1_Speed)
#endif
			{
				if (u8Fan1_Value < u8Fan_Max_Value)
				{
					SetFan1Value(++u8Fan1_Value);
				}

#if (FAN_NOISE_SIGNAL_SUPPORT)
				u8Fan1_ExpSpeed_Time = 0;
#endif
			}
			else if ((u16Target_RPM1 + RPMACC) < u16Fan1_Speed)
			{
				if (u8Fan1_Value > u8Fan_Min_Value)
				{
					SetFan1Value(--u8Fan1_Value);
				}

#if (FAN_NOISE_SIGNAL_SUPPORT)
				u8Fan1_ExpSpeed_Time = 0;
#endif
			}

#if (FAN_NOISE_SIGNAL_SUPPORT)
			else
			{
				if (u8Fan1_ExpSpeed_Time < EXP_SPEED_CHECK_MAX_TIME)
				{
					u8Fan1_ExpSpeed_Time++;
				}
			}

#endif
		}
	}

#if (HP_SW_FAN_SUPPORT)
	else if ((u8SET_FAN1_PWM != 0xFF) 	// In HPCC control mode
			 && IS_MASK_SET(u8HP_OGH_FLAG, HP_OGH_is_Existed)
#if 0 //(HPCC_Ctrl_AC)
			 &&(IS_MASK_SET(POWER_FLAG1, adapter_in))
#endif // (HPCC_Ctrl_AC)
			 && IS_MASK_CLEAR(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN)
			 && IS_MASK_CLEAR(u8OGH_STATUS, fan_automode_ogh_en)
			 && IS_MASK_CLEAR(u8SYS_MISC6, fan_override)
#if 0 //(IEC62368_SUPPORT)
			 && IS_MASK_CLEAR(Safety_Function, Fan_Override)
			 && IS_MASK_CLEAR(Safety_Function, Fan_Override_62368)
			 && IS_MASK_CLEAR(SpecialFanControl, TempOvertrigger)
#endif
			)
	{
		u8FAN_CTRL_OWNER = 0x03;

		if (IS_MASK_CLEAR(u8RTM_EVENT, fan_not_always_on)
				&& (u8SET_FAN1_PWM == 0)
				&& (u8SET_FAN2_PWM == 0)
		   )
		{
			u16Target_RPM1 = Fan1AlwaysOnSpeed;
		}
		else
		{
			u16Target_RPM1 = u8SET_FAN1_PWM * 100;
		}

		if ((u16Fan1_Speed == 0) && (u16Target_RPM1 != 0))
		{
			SetFan1Value(u8Fan_Init_Value);
		}
		else
		{
			if (u16Target_RPM1 == 0)
			{
				SetFan1Value(0x00);
#if (FAN_NOISE_SIGNAL_SUPPORT)

				if (u16Fan1_ExpSpeed_Last != 0)
				{
					u8Fan1_ExpSpeed_Time = 0;
					u16Fan1_ExpSpeed_Last = 0;
				}
				else if (u8Fan1_ExpSpeed_Time < EXP_SPEED_CHECK_MAX_TIME)
				{
					u8Fan1_ExpSpeed_Time++;
				}

#endif
			}

#if (FAN_NOISE_SIGNAL_SUPPORT)
			else if ((u16Target_RPM1 - RPMACC) > u16Fan1_Speed)
#else
			else if (u16Target_RPM1 > u16Fan1_Speed)
#endif
			{
				if (u8Fan1_Value < u8Fan_Max_Value)
				{
					SetFan1Value(++u8Fan1_Value);
				}

#if (FAN_NOISE_SIGNAL_SUPPORT)
				u8Fan1_ExpSpeed_Time = 0;
#endif
			}
			else if ((u16Target_RPM1 + RPMACC) < u16Fan1_Speed)
			{
				if (u8Fan1_Value > u8Fan_Min_Value)
				{
					SetFan1Value(--u8Fan1_Value);
				}

#if (FAN_NOISE_SIGNAL_SUPPORT)
				u8Fan1_ExpSpeed_Time = 0;
#endif
			}

#if (FAN_NOISE_SIGNAL_SUPPORT)
			else
			{
				if (u8Fan1_ExpSpeed_Time < EXP_SPEED_CHECK_MAX_TIME)
				{
					u8Fan1_ExpSpeed_Time++;
				}
			}

#endif
		}
	}

#endif
	else
	{
		/* In normal control mode */
		u8FAN_CTRL_OWNER = 0x04;

		if ((u8CPU_Dbg_Temp > 0) && (u8CPU_Dbg_Temp < 10))
		{
			if (u8Fan1_Value != 0x00)
			{
				Fan1FullOff();
			}
		}
		else if ((u8FAN1_PWM_DIAG > 0) && (u8FAN1_PWM_DIAG < 10))
		{
			if (u8Fan1_Value != 0x00)
			{
				Fan1FullOff();
			}
		}
		else
		{
			if ((u8Fan1_CPUTbl_RPM != 0x00) || (u8Fan1_VGATbl_RPM != 0x00))
			{
				Fan1MainControl();
			}
			else
			{
				if (u8Fan1_Value != 0x00)
				{
					Fan1FullOff();
				}

#if (FAN_NOISE_SIGNAL_SUPPORT)

				if (u16Fan1_ExpSpeed_Last != 0)
				{
					u8Fan1_ExpSpeed_Time = 0;
					u16Fan1_ExpSpeed_Last = 0;
				}
				else if (u8Fan1_ExpSpeed_Time < EXP_SPEED_CHECK_MAX_TIME)
				{
					u8Fan1_ExpSpeed_Time++;
				}

#endif
			}
		}
	}

	u8GET_FAN1_PERCENT = u16Fan1_Speed / u8Fan1_Max_Speed;

	if (u8GET_FAN1_PERCENT > 100)
	{
		u8GET_FAN1_PERCENT = 100;    /* max. 100% */
	}
}

/**
 * @brief Controls the operation of Fan 2 based on various control modes and input parameters.
 *
 * This function manages Fan 2 speed and state according to several control methods:
 * - Manual percentage control via u8SET_FAN2_PERCENT.
 * - RPM debug mode via u8Fan2_Dbg_RPM.
 * - HPCC (High Performance Cooling Control) mode if HP_SW_FAN_SUPPORT is enabled.
 * - Normal/automatic control mode otherwise.
 *
 * The function adjusts the fan's target RPM and sets the fan value accordingly,
 * ensuring the fan operates within defined limits and responds to system states.
 * It also updates the fan control owner flags and calculates the current fan speed percentage.
 *
 * Control flow:
 * 1. If u8SET_FAN2_PERCENT is set (not 0xFF), use it to determine target speed.
 * 2. Else, if in RPM debug mode, use u8Fan2_Dbg_RPM for target speed.
 * 3. Else, if HPCC mode is active (and HP_SW_FAN_SUPPORT is enabled), use u8SET_FAN2_PWM.
 * 4. Else, use normal/automatic control based on temperature tables or diagnostic values.
 *
 * After control logic, updates u8GET_FAN2_PERCENT to reflect the current fan speed as a percentage.
 *
 * Note: Relies on several global variables and macros for configuration and state.
 */
void process_fan2(void)		// [CHECKED]
{
	/* for fan2 control method! */
	if (u8SET_FAN2_PERCENT != 0xFF)
	{
		u8FAN_CTRL_OWNER |= 0x10;

		if (u8SET_FAN2_PERCENT > 100)
		{
			/* great then 100% */
			u8SET_FAN2_PERCENT = 100;
		}

		u16Target_RPM2 = u8SET_FAN2_PERCENT * u8Fan2_Max_Speed;

		if ((u16Fan2_Speed == 0) && (u16Target_RPM2 != 0))
		{
			SetFan2Value(u8Fan_Init_Value);
		}
		else
		{
			if (u16Target_RPM2 == 0)
			{
				SetFan2Value(0x00);
			}
			else if (u16Target_RPM2 > u16Fan2_Speed)
			{
				if (u8Fan2_Value < u8Fan_Max_Value)
				{
					SetFan2Value(++u8Fan2_Value);
				}
			}
			else if (u16Target_RPM2 < u16Fan2_Speed)
			{
				if (u8Fan2_Value > u8Fan_Min_Value)
				{
					SetFan2Value(--u8Fan2_Value);
				}
			}
		}
	}
	else if (u8Fan2_Dbg_RPM != 0x00)
	{
		/* In RPM debug mode */
		u8FAN_CTRL_OWNER |= 0x20;
		u16Target_RPM2 = u8Fan2_Dbg_RPM * 100;

		if (u16Fan2_Speed == 0x0000)
		{
			SetFan2Value(u8Fan_Init_Value);
		}
		else
		{
			if (u16Target_RPM2 > u16Fan2_Speed)
			{
				if (u8Fan2_Value < u8Fan_Max_Value)
				{
					SetFan2Value(++u8Fan2_Value);
				}
			}
			else if ((u16Target_RPM2 + RPMACC) < u16Fan2_Speed)
			{
				if (u8Fan2_Value > u8Fan_Min_Value)
				{
					SetFan2Value(--u8Fan2_Value);
				}
			}
		}
	}

#if (HP_SW_FAN_SUPPORT)
	else if ((u8SET_FAN2_PWM != 0xFF)	// In HPCC control mode
			 && IS_MASK_SET(u8HP_OGH_FLAG, HP_OGH_is_Existed)
#if 0 //(HPCC_Ctrl_AC)
			 &&(IS_MASK_SET(POWER_FLAG1, adapter_in))
#endif // (HPCC_Ctrl_AC)
			 && IS_MASK_CLEAR(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN)
			 && IS_MASK_CLEAR(u8OGH_STATUS, fan_automode_ogh_en)
			 && IS_MASK_CLEAR(u8SYS_MISC6, fan_override)
#if 0 //(IEC62368_SUPPORT)
			 && IS_MASK_CLEAR(Safety_Function, Fan_Override)
			 && IS_MASK_CLEAR(Safety_Function, Fan_Override_62368)
			 && IS_MASK_CLEAR(SpecialFanControl, TempOvertrigger)
#endif
			)
	{
		u8FAN_CTRL_OWNER |= 0x30;

		if (IS_MASK_CLEAR(u8RTM_EVENT, fan_not_always_on)
				&& (u8SET_FAN1_PWM == 0)
				&& (u8SET_FAN2_PWM == 0)
		   )
		{
			u16Target_RPM2 = Fan2AlwaysOnSpeed;
		}
		else
		{
			u16Target_RPM2 = u8SET_FAN2_PWM * 100;
		}

		if ((u16Fan2_Speed == 0) && (u16Target_RPM2 != 0))
		{
			SetFan2Value(u8Fan_Init_Value);
		}
		else
		{
			if (u16Target_RPM2 == 0)
			{
				SetFan2Value(0x00);
			}
			else if (u16Target_RPM2 > u16Fan2_Speed)
			{
				if (u8Fan2_Value < u8Fan_Max_Value)
				{
					SetFan2Value(++u8Fan2_Value);
				}
			}
			else if ((u16Target_RPM2 + RPMACC) < u16Fan2_Speed)
			{
				if (u8Fan2_Value > u8Fan_Min_Value)
				{
					SetFan2Value(--u8Fan2_Value);
				}
			}
		}
	}

#endif
	else
	{
		/* In normal control mode */
		u8FAN_CTRL_OWNER |= 0x40;

		if ((u8GPU_Dbg_Temp > 0) && (u8GPU_Dbg_Temp < 10))
		{
			if (u8Fan2_Value != 0x00)
			{
				Fan2FullOff();
			}
		}
		else if ((u8FAN1_PWM_DIAG > 0) && (u8FAN1_PWM_DIAG < 10))
		{
			if (u8Fan2_Value != 0x00)
			{
				Fan2FullOff();
			}
		}
		else
		{
			if ((u8Fan2_CPUTbl_RPM != 0x00) || (u8Fan2_VGATbl_RPM != 0x00))
			{
				Fan2MainControl();
			}
			else
			{
				if (u8Fan2_Value != 0x00)
				{
					Fan2FullOff();
				}
			}
		}
	}

	u8GET_FAN2_PERCENT = u16Fan2_Speed / u8Fan2_Max_Speed;

	if (u8GET_FAN2_PERCENT > 100)
	{
		u8GET_FAN2_PERCENT = 100;    /* max. 100% */
	}
}


/**
 * @brief Manages the state and operation of system fans.
 *
 * The FanManager function checks and controls the operation of two fans (Fan1 and Fan2)
 * based on various conditions and configuration macros.
 *
 * - Retrieves current fan speeds.
 * - If `EC_FAN_ALWAYS_ON_SUPPORT` is enabled, both fans are forced to full on if not already at maximum value.
 * - Otherwise, if the BIOS option indicates "thermal factory mode" or "full fan on" mode, both fans are forced to full on if not already at maximum value.
 * - If not in full-on mode:
 *   - Decrements full-on timers for each fan if set; when timers expire, normal fan processing is resumed.
 *   - Optionally handles fan noise signals if `FAN_NOISE_SIGNAL_SUPPORT` is enabled.
 *
 * This function ensures robust control of the fan system for thermal management and supports special modes for testing or forced cooling.
 */
void FanManager(void)		// [CHECKED]
{
	GetFan1Speed();
	GetFan2Speed();
#if (EC_FAN_ALWAYS_ON_SUPPORT)

	if (u8Fan1_Value != u8Fan_Max_Value)
	{
		/* fan1 one full on */
		Fan1FullOn();
	}

	if (u8Fan2_Value != u8Fan_Max_Value)
	{
		/* fan2 one full on */
		Fan2FullOn();
	}

	return;
#else
#if 0

	if (IS_MASK_SETS(u8BIOS_OPTION_MODE, (thermal_factory_mode + bios_fan_fullon)))
	{
		if (u8Fan1_Value != u8Fan_Max_Value)
		{
			/* fan1 one full on */
			Fan1FullOn();
		}

		if (u8Fan2_Value != u8Fan_Max_Value)
		{
			/* fan2 one full on */
			Fan2FullOn();
		}
	}
	else
#endif
	{
		if (u8Fan1_FullOn_Time != 0x00)
		{
			u8Fan1_FullOn_Time--;
		}
		else
		{
			process_fan1();
		}

		if (u8Fan2_FullOn_Time != 0x00)
		{
			u8Fan2_FullOn_Time--;
		}
		else
		{
			process_fan2();
		}

#if (FAN_NOISE_SIGNAL_SUPPORT)
		FanNoiseSignal_Handler();
#endif
	}

#endif
}

#if (HP_FAN_RUN_TIME_CHECK)
/**
 * @brief Checks the status of the system fans and updates error flags accordingly.
 *
 * This function monitors the operational status of up to two fans, checking for stall conditions
 * and whether the fans have reached their target speeds. It updates status and error flags,
 * maintains error logs, and manages error counters for diagnostic purposes.
 *
 * The function supports different fan configurations and error logging mechanisms, controlled
 * by compile-time macros such as SUPPORT_FAN_90A, SUPPORT_FAN_ERROR_LOG, and DISABLE_FAN_ERRORS.
 *
 * Behavior:
 * - For each fan, if the target RPM is zero, clears stall and not-reach-target-speed flags.
 * - If the fan speed is zero while a target is set, sets the stall flag.
 * - If the fan speed is below 80% of the target (when SUPPORT_FAN_90A is enabled), sets the not-reach-target-speed flag.
 * - Maintains error counters and logs when errors are detected.
 * - If errors persist for more than a defined threshold (NUM_FAN_FAIL_CHECK), sets diagnostic flags.
 * - Supports a quick start mechanism if a stall persists for multiple checks.
 * - Resets error counters and logs when fans return to normal operation.
 *
 * Note: This function relies on several global variables and macros for status tracking, error logging,
 * and hardware abstraction.
 */
void CheckFanError(void)		// [CHECKED]
{
#if (SUPPORT_FAN_90A)
	UINT16 Temp_RPM;
	Temp_RPM = u16Target_RPM1;
	u16Target_0P8_RPM1 = ((Temp_RPM * 80) / 100);
#endif

	if (u16Target_RPM1 == 0)
	{
		CLEAR_MASK(u8Fan_Status, Fan1_Stall);
		CLEAR_MASK(u8Fan_Status, Fan1_Not_Reach_Target_Speed);
	}
	else
	{
		if (u16Fan1_Speed == 0)
		{
			SET_MASK(u8Fan_Status, Fan1_Stall);
			CLEAR_MASK(u8Fan_Status, Fan1_Not_Reach_Target_Speed);
		}
		else
		{
			CLEAR_MASK(u8Fan_Status, Fan1_Stall);
#if (SUPPORT_FAN_90A)

			if (u16Fan1_Speed < u16Target_0P8_RPM1)
			{
				SET_MASK(u8Fan_Status, Fan1_Not_Reach_Target_Speed);
			}
			else
			{
				CLEAR_MASK(u8Fan_Status, Fan1_Not_Reach_Target_Speed);
			}

#else
			CLEAR_MASK(u8Fan_Status, Fan1_Not_Reach_Target_Speed);
#endif
		}
	}

	if (IS_SUPPORT_FAN2())
	{
#if (SUPPORT_FAN_90A)
		Temp_RPM = u16Target_RPM2;
		u16Target_0P8_RPM2 = ((Temp_RPM * 80)/100);
#endif

		if (u16Target_RPM2 == 0)
		{
			CLEAR_MASK(u8Fan_Status, Fan2_Stall);
			CLEAR_MASK(u8Fan_Status, Fan2_Not_Reach_Target_Speed);
		}
		else
		{
			if (u16Fan2_Speed == 0)
			{
				SET_MASK(u8Fan_Status, Fan2_Stall);
				CLEAR_MASK(u8Fan_Status, Fan2_Not_Reach_Target_Speed);
			}
			else
			{
				CLEAR_MASK(u8Fan_Status, Fan2_Stall);
#if (SUPPORT_FAN_90A)

				if (u16Fan2_Speed < u16Target_0P8_RPM2)
				{
					SET_MASK(u8Fan_Status, Fan2_Not_Reach_Target_Speed);
				}
				else
				{
					CLEAR_MASK(u8Fan_Status, Fan2_Not_Reach_Target_Speed);
				}

#else
				CLEAR_MASK(u8Fan_Status, Fan2_Not_Reach_Target_Speed);
#endif
			}
		}
	}
	else
	{
		CLEAR_MASK(u8Fan_Status, Fan2_Stall);
		CLEAR_MASK(u8Fan_Status, Fan2_Not_Reach_Target_Speed);
	}

	/* Check if fan is supposed to be running but has stalled */
	if (((u16Target_RPM1 != 0) || (u16Target_RPM2 != 0)) && (u8Fan_Status != 0))
	{
#if (SUPPORT_FAN_90A)

		/*
		 * Add Fan speed error counts is current error status indicates not
		 * reach target speed
		 */
		if (IS_MASK_SET(u8Fan_Status, Fan1_Not_Reach_Target_Speed)
				|| IS_MASK_SET(u8Fan_Status, Fan2_Not_Reach_Target_Speed))
		{
			u8FanSpeed_Error_Time++;
		}

#endif
#if (SUPPORT_FAN_ERROR_LOG)

		if ((u8Fan_Error_Time < NUM_FAN_FAIL_CHECK) && (!u8Fan_LogLock))
		{
			/*Store real time Fan_status register value*/
			FanStatusLog[u8Fan_Error_Time] = u8Fan_Status;
			Fan1TachSet[u8Fan_Error_Time] = u16Target_RPM1;
			Fan1TachRead[u8Fan_Error_Time] = u16Fan1_Speed;

			if (IS_SUPPORT_FAN2())
			{
				Fan2TachSet[u8Fan_Error_Time] = u16Target_RPM2;
				Fan2TachRead[u8Fan_Error_Time] = u16Fan2_Speed;
			}
		}

#endif

		/* If more than 15 consecutive errors, set flag to indicate fan error */
		if ((++u8Fan_Error_Time) > NUM_FAN_FAIL_CHECK)
		{
#if (SUPPORT_FAN_ERROR_LOG)

			if (!u8Fan_LogLock)
			{
				u8Fan_LogLock = TRUE;
			}

#endif
#if (DISABLE_FAN_ERRORS)
			CLEAR_MASK(u8FAN_FLAG, fan_msg_90a);
			CLEAR_MASK(u8FAN_FLAG, fan_msg_90b);
#else

			if (IS_MASK_CLEAR(u8BIOS_OPTION_MODE, thermal_factory_mode))
			{
				/* Set diagnostic flag in status byte */
				SET_MASK(u8FAN_FLAG, fan_msg_90b);
			}
			else
			{
				/* Clear diagnostic flag in status byte */
				CLEAR_MASK(u8FAN_FLAG, fan_msg_90b);
			}

#if (SUPPORT_FAN_90A)

			/* If over half error stuat indicate Fan not reach target speed */
			if (u8FanSpeed_Error_Time > (NUM_FAN_FAIL_CHECK/2))
			{
				/* Set diagnostic flag to notify BIOS */
				SET_MASK(u8FAN_FLAG, fan_msg_90a);
			}

#else
			/* Clear diagnostic flag in status byte */
			CLEAR_MASK(u8FAN_FLAG, fan_msg_90a);
#endif
#endif	/* (DISABLE_FAN_ERRORS) */
			u8Fan_Error_Time = 0;		/* Reset count of consecutive errors */
			u8FanSpeed_Error_Time = 0;	/* Reset count of fan error speed status */
		}
		else
		{
			/* Fan already stall over 3 seconds */
			if ((u8Fan_Error_Time != 0)
					&& (u8Fan_Error_Time % 3 == 0)
					&& (IS_MASK_SET(u8Fan_Status,Fan1_Stall) || IS_MASK_SET(u8Fan_Status,Fan2_Stall)))
			{
				/* Suppose Fan in lock mode, try enable FanQuickStart function */
				//u8Fan_QuickStart_Status = 0;
				//SET_MASK(u8Fan_QuickStart_Status, Fan_QuickStart_Enable);
				u8Fan_QuickStart_Status = Fan_QuickStart_Enable;
			}
		}
	}
	else
	{
		/* Clear the number of consecutive errors */
		u8Fan_Error_Time = 0;
		/* Reset count of fan error speed status */
		u8FanSpeed_Error_Time = 0;

		if ((u16Target_RPM1 != 0) || (u16Target_RPM2 != 0))
		{
			/* Ensure Fan speed error bit is clear as thermal team request */
			CLEAR_MASK(u8FAN_FLAG, fan_msg_90a);
			/* Ensure 90B bit is clear as thermal team request */
			CLEAR_MASK(u8FAN_FLAG, fan_msg_90b);
#if (SUPPORT_FAN_ERROR_LOG)

			if (!u8Fan_LogLock)
			{
				/* And Clean up current fan error logs for next logging */
				ResetFanErrorLog();
			}

#endif
		}
	}
}

#if (SUPPORT_FAN_ERROR_LOG)
/**
 * @brief Resets the fan error log and related status data.
 *
 * This function clears all stored fan error logs, resets tachometer readings
 * and set values for both Fan 1 and Fan 2 (if supported), and resets the error
 * counters and log lock flag. It is typically called to clear error history
 * before starting new fan monitoring or after handling errors.
 */
void ResetFanErrorLog(void)		// [CHECKED]
{
	UINT8 i;
	/* Clean up flags */
	u8Fan_LogLock = FALSE;

	/* Clean up stored log data */
	for (i = 0; i < NUM_FAN_FAIL_CHECK; i++)
	{
		FanStatusLog[i] = 0;
		Fan1TachSet[i] = 0;
		Fan1TachRead[i] = 0;

		if (IS_SUPPORT_FAN2())
		{
			Fan2TachSet[i] = 0;
			Fan2TachRead[i] = 0;
		}
	}

	/* Reset count of consecutive errors */
	u8Fan_Error_Time = 0;
	/* Reset count of fan error speed status */
	u8FanSpeed_Error_Time = 0;
}
#endif

/**
 * @brief Performs a quick start sequence for the fan(s) if enabled.
 *
 * This function checks if the quick start feature for the fan(s) is enabled via the
 * u8Fan_QuickStart_Status flag. If enabled, it performs a two-step process:
 *   1. On the first call (when lower 7 bits of u8Fan_QuickStart_Status are 0), if any fan is stalled,
 *      it sets the corresponding fan value to 0.
 *   2. On subsequent call(s), if any fan is still stalled, it sets the fan value to the initial value
 *      (u8Fan_Init_Value), and resets the quick start status.
 *
 * The function supports systems with one or two fans, depending on the IS_SUPPORT_FAN2() macro.
 *
 * Preconditions:
 * - The macros IS_MASK_SET, IS_SUPPORT_FAN2, SetFan1Value, SetFan2Value, and the variables
 *   u8Fan_QuickStart_Status, u8Fan_Status, u8Fan_Init_Value, Fan_QuickStart_Enable,
 *   Fan1_Stall, and Fan2_Stall must be defined elsewhere.
 */
void FanQuickStart(void)		// [CHECKED]
{
	if (IS_MASK_SET(u8Fan_QuickStart_Status, Fan_QuickStart_Enable))
	{
		if ((u8Fan_QuickStart_Status & 0x7F) == 0)
		{
			if (IS_MASK_SET(u8Fan_Status, Fan1_Stall))
			{
				SetFan1Value(0);
			}

			if (IS_SUPPORT_FAN2())
			{
				if (IS_MASK_SET(u8Fan_Status, Fan2_Stall))
				{
					SetFan2Value(0);
				}
			}

			u8Fan_QuickStart_Status++;
		}
		else
		{
			if (IS_MASK_SET(u8Fan_Status, Fan1_Stall))
			{
				SetFan1Value(u8Fan_Init_Value);
			}

			if (IS_SUPPORT_FAN2())
			{
				if (IS_MASK_SET(u8Fan_Status, Fan2_Stall))
				{
					SetFan2Value(u8Fan_Init_Value);
				}
			}

			u8Fan_QuickStart_Status = 0;
		}
	}
}
#endif

/**
 * @brief Monitors the local system temperature and triggers a system hot event if necessary.
 *
 * This function checks if the system temperature (`u8SYSTEM_TEMP`) exceeds a predefined threshold (`SysTooHot`).
 * If the temperature remains above the threshold for a duration longer than `SysTooHotTimer` (incremented by `u16Sys_Hot_Time`),
 * it triggers a system hot event by calling `Oem_RequestTriggerS0S5` with the appropriate parameters and resets the timer.
 * If the temperature drops below the threshold, the timer is reset.
 *
 * @note This function is currently not used.
 */
void MonitorLocalTemprature(void)		// [CHECKED] NOT USED
{
	if (u8SYSTEM_TEMP >= SysTooHot)
	{
		if (++u16Sys_Hot_Time > SysTooHotTimer)
		{
			/* 40sec */
			/* Reset counter */
			u16Sys_Hot_Time = 0x00;
			Oem_RequestTriggerS0S5(SC_SystemHot, TurnOffRVCC);
		}
	}
	else
	{
		/* Reset counter */
		u16Sys_Hot_Time = 0x00;
	}
}

/**
 * @brief Monitors the CPU temperature and handles over-temperature conditions.
 *
 * This function reads the current CPU temperature from hardware registers or debug values,
 * determines the highest temperature in dual-core systems, and monitors for over-temperature
 * conditions. If the CPU temperature exceeds the defined threshold (`u8CPU_TjMax - 1`), it
 * increments a timer. Depending on how long the CPU remains too hot, it may:
 *   - Notify the system to enter S4 (hibernate) state if the hot timer threshold is reached,
 *     and sets the appropriate event flag and shutdown cause.
 *   - Trigger a system shutdown (S0 to S5 transition) if the timer exceeds a critical value,
 *     and resets the timer.
 * If the temperature is not critical, the timer and event flag are reset.
 *
 * Global variables affected:
 *   - u8CPU_TEMP: May be updated to indicate Tj_max.
 *   - u16CPU_Hot_Time: Hot timer counter is incremented or reset.
 *   - u8RTM_EVENT: Event flags may be set or cleared.
 *
 * Called by: System monitoring routines.
 */
void MonitorCPUTemprature(void)		// [CHECKED]
{
	UINT8 CPUTemperature;
	CPUTemperature = u8CPU_TEMP;

	if (IS_MASK_SET(u8Thermal_Flag, DaulCoreThermalSensor))
	{
		CPUTemperature = (u8CPU_TEMP > u8CORE2_TEMP) ? u8CPU_TEMP : u8CORE2_TEMP;
	}

	if (u8CPU_Dbg_Temp)
	{
		/* debug temp */
		CPUTemperature = u8CPU_Dbg_Temp;
	}

	if ((CPUTemperature >= (u8CPU_TjMax - 1)) && (u8CPU_TjMax != 0))
	{
		u16CPU_Hot_Time++;

		if (u16CPU_Hot_Time >= CpuTooHotTimer_LID)
		{
			/* Reset counter */
			u16CPU_Hot_Time = 0x00;
			Oem_RequestTriggerS0S5(SC_CPUHOT, TurnOffRVCC);
		}
		else if (u16CPU_Hot_Time >= CPUTooHotTimer_HOT)
		{
			if (IS_MASK_SET(u8SYS_MISC1,acpi_os))
			{
				/*Set CPU temperature to Tj_max to notify system into S4*/
				u8CPU_TEMP = u8CPU_TjMax;
				SET_MASK(u8RTM_EVENT, cpu_hot_to_s4);
				ShutdownCauseFIFO(S4_CPU_HOT_TO_S4);
			}
		}
	}
	else
	{
		/* Reset counter */
		u16CPU_Hot_Time = 0x00;
		CLEAR_MASK(u8RTM_EVENT, cpu_hot_to_s4);
	}
}

/**
 * @brief Handles CPU temperature change events and triggers corresponding actions.
 *
 * This function monitors the CPU temperature and determines if a significant change
 * has occurred since the last recorded value. It uses different thresholds for
 * temperature changes based on the current temperature range:
 *   - If the temperature is below TemperatureHP, an event is triggered if the temperature
 *     changes by 4 degrees or more.
 *   - If the temperature is between TemperatureHP and TemperatureTP, an event is triggered
 *     if the temperature changes by 2 degrees or more.
 *   - If the temperature is above TemperatureTP but below u8CPU_TjMax, an event is triggered
 *     if the temperature changes by 1 degree or more.
 *   - If the temperature reaches or exceeds u8CPU_TjMax, an event is always triggered.
 *
 * The function also supports dual-core thermal sensors, using the higher of the two
 * core temperatures if the DaulCoreThermalSensor flag is set.
 *
 * On the first call (when u8CPU_Temp_Last is 0), it initializes the last temperature value.
 *
 * @note
 * - Triggers the ECQEvent(Q_TEMPERATURE_CHANGE, SCIMODE_NORMAL) when a significant temperature
 *   change is detected.
 * - Updates u8CPU_Temp_Last to the current temperature after an event is triggered.
 */
void TemperaturChangeQevent(void)		// [CHECKED]
{
	UINT8 CPUTemperature;
	CPUTemperature = u8CPU_TEMP;

	if (IS_MASK_SET(u8Thermal_Flag, DaulCoreThermalSensor))
	{
		CPUTemperature = (u8CPU_TEMP > u8CORE2_TEMP) ? u8CPU_TEMP : u8CORE2_TEMP;
	}

	if (u8CPU_Temp_Last == 0x00)
	{
		u8CPU_Temp_Last = CPUTemperature;
	}
	else
	{
		if (CPUTemperature < TemperatureHP)
		{
			/* if Cpu temperature < 75'C */
			if ((CPUTemperature >= (u8CPU_Temp_Last + 4)) || (CPUTemperature <= (u8CPU_Temp_Last - 4)))
			{
				ECQEvent(Q_TEMPERATURE_CHANGE, SCIMODE_NORMAL);
				u8CPU_Temp_Last = CPUTemperature;
			}
		}
		else if (CPUTemperature >= u8CPU_TjMax)
		{
			/* if Cpu temperature >= Tjmax'C */
			ECQEvent(Q_TEMPERATURE_CHANGE, SCIMODE_NORMAL);
		}
		else if (CPUTemperature >= TemperatureTP)
		{
			/* if Cpu temperature > 85'C */
			if ((CPUTemperature >= (u8CPU_Temp_Last + 1)) || (CPUTemperature <= (u8CPU_Temp_Last - 1)))
			{
				ECQEvent(Q_TEMPERATURE_CHANGE, SCIMODE_NORMAL);
				u8CPU_Temp_Last = CPUTemperature;
			}
		}
		else
		{
			/* if Cpu temperature >= 75'C and Cpu temperature < 85'C */
			if ((CPUTemperature >= (u8CPU_Temp_Last + 2)) || (CPUTemperature <= (u8CPU_Temp_Last - 2)))
			{
				ECQEvent(Q_TEMPERATURE_CHANGE, SCIMODE_NORMAL);
				u8CPU_Temp_Last = CPUTemperature;
			}
		}
	}
}

/**
 * @brief Reads the status of thermal IC sensors and sets polling flags accordingly.
 *
 * This function checks if the thermal service is not stopped by evaluating the ThermStopService flag.
 * If the service is active, it checks the initialization status of supported temperature sensors.
 * For each initialized sensor, it sets the corresponding polling flags in u8SMBus3_Flag1 to trigger
 * temperature data polling from the respective sensors.
 *
 * Conditional compilation is used to support multiple sensor types:
 * - TEMP_SENSOR_1_SUPPORT: Handles polling for NCT7719 sensor channels if ThmSensor1InitOK is set.
 * - TEMP_SENSOR_2_SUPPORT: Handles polling for G788 sensor channels if ThmSensor2InitOK is set.
 *
 */
void ReadThermalIC(void)		// [CHECKED]
{
	if (IS_MASK_CLEAR(u8Thermal_Flag, ThermStopService))
	{
#if (TEMP_SENSOR_1_SUPPORT)

		if (IS_MASK_SET(u8Thermal_Flag, ThmSensor1InitOK))
		{
			SET_MASK(u8SMBus3_Flag1, (F_Poll_NCT7719_Local | F_Poll_NCT7719_Remote1 | F_Poll_NCT7719_Remote1_L | F_Poll_NCT7719_Remote2 | F_Poll_NCT7719_Remote2_L));
		}

#endif
#if (TEMP_SENSOR_2_SUPPORT)

		if (IS_MASK_SET(u8Thermal_Flag, ThmSensor2InitOK))
		{
			SET_MASK(u8SMBus3_Flag1, (F_Poll_G788_Remote | F_Poll_G788_Remote_L));
		}

#endif
	}
}

/**
 * @brief Calculates and updates the CPU temperature averages over multiple time intervals.
 *
 * This function processes the latest CPU temperature reading and maintains running averages
 * over 8s, 16s, 32s, and 64s intervals using circular buffers. The function updates global
 * or static variables with the computed averages, which can be used for thermal management.
 *
 * The averaging logic is as follows:
 * - Every call stores the latest temperature in an 8-entry buffer.
 * - Every 8 calls (8 seconds), computes the 8s average, resets the index, and stores the result.
 * - Every 16 seconds (on odd 32s buffer index), computes the 16s average from the last two 8s averages.
 * - Every 32 seconds, computes the 32s average from the last four 8s averages.
 * - Every 64 seconds, computes the 64s average from the last two 32s averages.
 *
 * Conditional compilation is used to support platform-specific logic and optional features.
 *
 * @param u8cpu_temp The latest CPU temperature reading (in degrees Celsius or raw units).
 */
void CPUTemperatureAverage(UINT8 u8cpu_temp)
{
	UINT8 i;
	CPU_8S_Temp_Data_Buf[u8CPU_8S_Temp_Index & 0x07] = u8cpu_temp;
	u8CPU_8S_Temp_Index ++;

	if (u8CPU_8S_Temp_Index >= 0x08)
	{
		/* The 8 second CPU average temperature */
		wTemp1=0;
		u8CPU_8S_Temp_Index = 0;

		for (i = 0; i <= 0x07; i++)
		{
			wTemp1 += CPU_8S_Temp_Data_Buf[i];
		}

		u8CPU_8S_Temp=(UINT8)((wTemp1 >> 0x03));
#ifndef	SUP_CPUT_AVG_CHANGE
		u8CPU_TEMP=u8CPU_8S_Temp;
#endif
		uCPU_Temp_Data.CPU_32S_TempBuf[uCPU_Temp_Data.CPU_Temp_32s_Index & 0x03] = u8CPU_8S_Temp;

		if (uCPU_Temp_Data.CPU_Temp_32s_Index & 0x01)
		{
			/*
			 * 16s average of cpu temperature
			 */
			wTemp1=0;
			wTemp1 = uCPU_Temp_Data.CPU_32S_TempBuf[uCPU_Temp_Data.CPU_Temp_32s_Index] + uCPU_Temp_Data.CPU_32S_TempBuf[uCPU_Temp_Data.CPU_Temp_32s_Index-1];
			uCPU_Temp_Data.bCPU_16S_Temp=(UINT8)((wTemp1 >> 1));
		}

#ifdef SUP_CPUT_AVG_CHANGE	// For HP & Thermal define
#if (PLATFORM_ID == INTEL_PLATFORM)
		/* compare 16s/8s average temperature!! */
		u8CPU_TEMP = ((u8CPU_8S_Temp >= uCPU_Temp_Data.bCPU_16S_Temp)  ? u8CPU_8S_Temp : uCPU_Temp_Data.bCPU_16S_Temp);
#endif
#endif
		uCPU_Temp_Data.CPU_Temp_32s_Index++;

		if (uCPU_Temp_Data.CPU_Temp_32s_Index >= 4)
		{
			uCPU_Temp_Data.CPU_Temp_32s_Index=0;
			wTemp1=0;

			for (i = 0; i <= 0x03; i++)
			{
				wTemp1+=uCPU_Temp_Data.CPU_32S_TempBuf[i];
			}

			uCPU_Temp_Data.bCPU_32S_Temp=(UINT8)((wTemp1 >> 2));
			uCPU_Temp_Data.CPU_64S_TempBuf[uCPU_Temp_Data.CPU_Temp_64s_Index & 0x01] = uCPU_Temp_Data.bCPU_32S_Temp;
			uCPU_Temp_Data.CPU_Temp_64s_Index++;

			if (uCPU_Temp_Data.CPU_Temp_64s_Index >=2)
			{
				uCPU_Temp_Data.CPU_Temp_64s_Index=0;
				wTemp1=0;
				wTemp1 = uCPU_Temp_Data.CPU_64S_TempBuf[0] + uCPU_Temp_Data.CPU_64S_TempBuf[1];
				uCPU_Temp_Data.bCPU_64S_Temp = (UINT8)(wTemp1 >> 1);
			}
		}

#ifdef SUP_CPUT_AVG_CHANGE	// For HP & Thermal define
#if (PLATFORM_ID == AMD_PLATFORM)
		/* compare 32s/8s average temperature!! */
		u8CPU_TEMP = ((u8CPU_8S_Temp >= uCPU_Temp_Data.bCPU_32S_Temp) ? u8CPU_8S_Temp : uCPU_Temp_Data.bCPU_32S_Temp);
#endif
#endif
	}

	/* process every 1s!! FA mode mark in function */
#if (DYNAMIC_PL1_SUPPORT)
	PeciDynamicPL1Function();
#endif
}

/**
 * @brief Checks the CPU Tjmax ID and sets the corresponding CPU Tjmax value.
 *
 * This function reads the CPU Tjmax ID from the system miscellaneous register (u8SYS_MISC5),
 * extracts the relevant bits, and sets the global variable u8CPU_TjMax to the appropriate
 * Tjmax value based on the CPU's power rating (85W, 90W, 100W, or 105W).
 * If the ID does not match any known value, it defaults to 100W.
 *
 */
void CheckCPUTjmaxID(void)		// [CHECKED]
{
#if 0	/* Fixed Intel TWL CPU Tjmax incorrect issue (105->100) */
	UINT8 CPUTjmaxID;
	CPUTjmaxID = u8SYS_MISC5 >> 1;
	CPUTjmaxID &= 0x03;

	switch ((CPUTjmaxID))
	{
	case CPU_Tjmax_ID_85W:
		u8CPU_TjMax = CPU_Tjmax_85W;
		break;

	case CPU_Tjmax_ID_90W:
		u8CPU_TjMax = CPU_Tjmax_90W;
		break;

	case CPU_Tjmax_ID_100W:
		u8CPU_TjMax = CPU_Tjmax_100W;
		break;

	case CPU_Tjmax_ID_105W:
		u8CPU_TjMax = CPU_Tjmax_105W;
		break;

	default:
		u8CPU_TjMax = CPU_Tjmax_100W;
		break;
	}

#endif
}

#if (PECI_RD_CPU_TEMP)
/**
 * @brief Sets the CPU and CORE2 temperature values for debug mode.
 *
 * This function assigns debug or diagnostic temperature values to the CPU and CORE2 temperature
 * variables based on the current debug and diagnostic settings. If a debug temperature is set
 * (u8CPU_Dbg_Temp != 0), it is used for both CPU and CORE2 (if dual core thermal sensor is enabled).
 * Otherwise, if a diagnostic PWM value is set (u8FAN1_PWM_DIAG != 0), it is used similarly.
 *
 * If EC_CPU_85_SUPPORT is enabled, the CPU and CORE2 temperature values are forcibly set to
 * FAIL_CPU_TEMP, indicating a failure or test condition.
 *
 * @note The function checks for the DaulCoreThermalSensor flag in u8Thermal_Flag to determine
 *       if CORE2 temperature should also be set.
 */
void SetDebugModeCPUTemperature(void)	// [CHECKED]
{
	if (u8CPU_Dbg_Temp != 0x00)
	{
		u8CPU_TEMP = u8CPU_Dbg_Temp;

		if (IS_MASK_SET(u8Thermal_Flag, DaulCoreThermalSensor))
		{
			u8CORE2_TEMP = u8CPU_Dbg_Temp;
		}
	}
	else if (u8FAN1_PWM_DIAG != 0x00)
	{
		u8CPU_TEMP = u8FAN1_PWM_DIAG;

		if (IS_MASK_SET(u8Thermal_Flag, DaulCoreThermalSensor))
		{
			u8CORE2_TEMP = u8FAN1_PWM_DIAG;
		}
	}

#if (EC_CPU_85_SUPPORT)
	u8CPU_TEMP = FAIL_CPU_TEMP;

	if (IS_MASK_SET(u8Thermal_Flag, DaulCoreThermalSensor))
	{
		u8CORE2_TEMP = FAIL_CPU_TEMP;
	}

#endif
}
#endif

/**
 * @brief Resets all debug temperature and fan-related variables to their default values.
 *
 * This function sets all debug variables related to CPU, GPU, thermistor temperatures,
 * fan RPMs, fan PWM diagnostics, and battery temperature to zero or their respective
 * default values. It is typically used to clear or reinitialize debug state before
 * starting a new debug session or after a reset event.
 */
void ResetDebugTemperatureVariable(void)
{
	u8CPU_Dbg_Temp = 0x00;
	u8GPU_Dbg_Temp = 0x00;
	u8THERMISTOR1_DBG_TEMP = 0x00;

	if (IS_MASK_CLEAR(u8Factory_MODS, MODS_ON))
	{
		u8Fan1_Dbg_RPM = 0x00;
		u8Fan2_Dbg_RPM = 0x00;
	}

	u8FAN1_PWM_DIAG = 0x00;
	u8FAN2_PWM_DIAG = 0x00;
	u8SET_FAN1_PERCENT = 0xFF;
	u8SET_FAN2_PERCENT = 0xFF;
	u8SET_FAN1_PWM = 0xFF;
	u8SET_FAN2_PWM = 0xFF;
	u16BAT1_DbgTemp = 0;
}


#if (INTEL_DPTF_SUPPORT)
/**
 * @brief Checks the status of the DPTF (Dynamic Platform and Thermal Framework) driver and updates related flags.
 *
 * This function monitors the system's DPTF driver status by checking relevant system states and flag bits.
 * If the system is in S0 state and the ACPI OS flag is set, it further checks the DPTF readiness flag.
 * - If the DPTF is not ready, it increments a timer, and if the timer exceeds 5 minutes (300 cycles), it sets the
 *   `dptf_off_mode` flag to indicate that the DPTF driver is considered dead.
 * - If the DPTF is ready, it clears the `dptf_ready` and `dptf_off_mode` flags, sets the `dptf_driver_en` flag,
 *   and resets the timer.
 * If the system is not in S0 state or the ACPI OS flag is not set, it clears the DPTF status flags and resets the timer.
 *
 * Check DPTF driver is workable, BIOS will set dptf_ready every 5 mins,
 * EC will inform BIOS into static PL1 mode if DPTF driver is dead.
 * Hook into 1 sec loop.
 */
void CheckDPTFdriver(void)		// [CHECKED] CHECK X3D NEW NOFITY METHOD
{
	if (SystemIsS0 && IS_MASK_SET(u8SYS_MISC1, acpi_os))
	{
		if (IS_MASK_CLEAR(u8PLATFORM_MISC, dptf_ready))
		{
			u16DPT_Off_Time += 1;

			/* We have 5 mins to clean up dptf_off_mode indicate DPTF driver dead */
			if ((u16DPT_Off_Time > 300) && IS_MASK_CLEAR(u8PLATFORM_MISC, dptf_off_mode))
			{
				//	ECQEvent(Q_DPTF_CHECK, SCIMODE_NORMAL); 	 /* Q87 */
				SET_MASK(u8PLATFORM_MISC, dptf_off_mode);
			}
		}
		else
		{
			CLEAR_MASK(u8PLATFORM_MISC, dptf_ready);
			CLEAR_MASK(u8PLATFORM_MISC, dptf_off_mode);
			SET_MASK(u8PLATFORM_MISC, dptf_driver_en);
			u16DPT_Off_Time = 0;
		}
	}
	else
	{
		CLEAR_MASK(u8PLATFORM_MISC, dptf_ready);
		CLEAR_MASK(u8PLATFORM_MISC, dptf_off_mode);
		u16DPT_Off_Time = 0;
	}
}

/**
 * @brief Handles DPTF (Dynamic Platform and Thermal Framework) interrupt events.
 *
 * This function checks various platform and system flags to determine if DPTF-related
 * events should be triggered. It monitors sensor temperatures and generates appropriate
 * events if temperature thresholds are crossed. Additionally, it periodically triggers
 * a DPTF alive event to indicate the DPTF subsystem is active.
 *
 * Operation details:
 * - Only executes if DPTF driver and ACPI OS are enabled, and the host control flag is not set.
 * - If IR sensor support is enabled, checks if the IR sensor temperature exceeds upper or lower
 *   thresholds (if thresholds are set), and triggers a sensor event if so.
 * - Checks the charger thermistor temperature against its thresholds and triggers a sensor event if needed.
 * - Periodically (every 60 cycles) triggers a DPTF alive event if DPTF off mode is not set.
 *
 * Note: Uses macros and global variables for flag and temperature management.
 */
void DoDptfIntEvent(void)		// [CHECKED]
{
	/*    Intel sample code :
	 *    If ( (temp>PAT1) || (temp<PAT0) )
	 *    {
	 *         Send interrupt;
	 *    }
	 */
	if (IS_MASK_SET(u8PLATFORM_MISC, dptf_driver_en)
			&& IS_MASK_SET(u8SYS_MISC1, acpi_os)
			&& (!u8HOST_CS_FLAG)
	   )
	{
#if (IR_SENSOR_SUPPORT)

		if (((u8IR_SENSOR_TEMP > u8SENSOR1_PSV_TRIP1) && (u8SENSOR1_PSV_TRIP1 != 0))
				|| ((u8IR_SENSOR_TEMP < u8SENSOR1_PSV_TRIP0) && (u8SENSOR1_PSV_TRIP0 != 0)))
		{
			SET_MASK(u8HP_WMI0, sensor_act1);
			ECQEvent(Q_DPTF_EVENT, SCIMODE_NORMAL);
		}

#endif

		/* Sensor 2 for Charger */
		if (((u8THERMISTOR1_TEMP > u8SENSOR2_PSV_TRIP1) && (u8SENSOR2_PSV_TRIP1 != 0))
				|| ((u8THERMISTOR1_TEMP < u8SENSOR2_PSV_TRIP0) && (u8SENSOR2_PSV_TRIP0 != 0)))
		{
			SET_MASK(u8HP_WMI0, sensor_act2);
			ECQEvent(Q_DPTF_EVENT, SCIMODE_NORMAL);
		}

#if 1 // Polling DPTF alive status

		if (IS_MASK_CLEAR(u8PLATFORM_MISC, dptf_off_mode))
		{
			u8DFTP_AliveTimer++;

			if (u8DFTP_AliveTimer >= 60)
			{
				u8DFTP_AliveTimer = 0;
				ECQEvent(Q_DPTF_Alive_event, SCIMODE_NORMAL); // QF3
			}
		}

#endif
	}
}
#endif

/*
 * End
 */
