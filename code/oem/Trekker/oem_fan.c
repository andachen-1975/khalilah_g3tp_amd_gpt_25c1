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


#define NUM_FAN_FAIL_CHECK 			15

#define K_FAN1_MAX_SPEED			46
#define K_FAN2_MAX_SPEED			49


const UINT8 GSTemp_CoolerTb[5]= {5,5,5,5,5};
const UINT8 GSTemp_CoolerTb_Y63[5]= {3,3,3,3,3};
const UINT8 GSTemp_QuieterTb[5]= {10,10,7,4,1};

//===========================================================================
//              Fan table 1
//===========================================================================
#if (PROJECT_PLATFORM == ENVY_ARL_DIS)
const thermal ThermalTable1_Envy[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{  50,   0,   0,  99,  47,   0,  21,   0  }, // Level 0
	{  52,  48,   0,  99,  49,  45,  21,  17  }, // Level 1
	{  55,  50,   0,  99,  51,  47,  25,  21  }, // Level 2
	{  58,  53,   0,  99,  53,  49,  28,  23  }, // Level 3
	{  61,  56,   0,  99,  56,  51,  30,  25  }, // Level 4
	{  65,  59,   0,  99,  59,  54,  33,  29  }, // Level 5
	{  70,  63,   0,  99,  62,  57,  36,  32  }, // Level 6
	{  80,  68,   0,  99,  66,  60,  41,  35  }, // Level 7
	{ 127,  78,   0,  99, 127,  64,  46,  41  }, // Level 8
	{ 127, 127,   0,  99, 127, 127,  46,  41  }, // Level 9
	{ 127, 127,   0,  99, 127, 127,  46,  41  }, // Level 10
	{ 127, 127,   0,  99, 127, 127,  46,  41  }, // Level 11
};

const thermal ThermalTable1_Envy_Power_Saving[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{  50,   0,   0,  99,  47,   0,  21,   0  }, // Level 0
	{  52,  48,   0,  99,  49,  45,  21,  17  }, // Level 1
	{  55,  50,   0,  99,  51,  47,  25,  21  }, // Level 2
	{  58,  53,   0,  99,  53,  49,  28,  23  }, // Level 3
	{  60,  55,   0,  99,  56,  51,  30,  25  }, // Level 4
	{  63,  58,   0,  99,  59,  54,  33,  29  }, // Level 5
	{  66,  61,   0,  99,  62,  57,  36,  32  }, // Level 6
	{  72,  64,   0,  99,  68,  60,  41,  35  }, // Level 7
	{ 127,  70,   0,  99, 127,  66,  46,  41  }, // Level 8
	{ 127, 127,   0,  99, 127, 127,  46,  41  }, // Level 9
	{ 127, 127,   0,  99, 127, 127,  46,  41  }, // Level 10
	{ 127, 127,   0,  99, 127, 127,  46,  41  }, // Level 11
};
const thermal ThermalTable1_FullSpeed[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,   0,   0,   0,   0,   0,  51,  47 }, // Level 0
	{   0,   0,   0,   0,   0,   0,  51,  47 }, // Level 1
	{   0,   0,   0,   0,   0,   0,  51,  47 }, // Level 2
	{   0,   0,   0,   0,   0,   0,  51,  47 }, // Level 3
	{ 127,   0, 127,   0, 127,   0,  51,  47 }, // Level 4
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 5
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 6
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 7
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 8
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 9
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 10
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 11
};

#elif((PROJECT_PLATFORM==ENVY_ARL_UMA) || (PROJECT_PLATFORM==ENVY_RPL))

const thermal ThermalTable1_Envy[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0, 109,   0,  99,  42,   0,  21,   0  }, // Level 0
	{   0, 109,   0,  99,  45,  40,  21,  17  }, // Level 1
	{   0, 109,   0,  99,  48,  43,  25,  21  }, // Level 2
	{   0, 109,   0,  99,  50,  46,  28,  23  }, // Level 3
	{  68,  62,   0,  99,  52,  48,  30,  26  }, // Level 4
	{  72,  66,   0,  99,  54,  50,  34,  30  }, // Level 5
	{  76,  70,   0,  99,  56,  52,  36,  32  }, // Level 6
	{ 100,  74,   0,  99,  62,  54,  41,  35  }, // Level 7
	{ 127,  95,   0,  99, 127,  60,  46,  41  }, // Level 8
	{ 127, 127,   0,  99, 127, 127,  46,  41  }, // Level 9
	{ 127, 127,   0,  99, 127, 127,  46,  41  }, // Level 10
	{ 127, 127,   0,  99, 127, 127,  46,  41  }, // Level 11
};

const thermal ThermalTable1_Envy_Perf[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0, 109,   0,  99,  42,   0,  21,   0  }, // Level 0
	{   0, 109,   0,  99,  45,  40,  21,  17  }, // Level 1
	{   0, 109,   0,  99,  48,  43,  25,  21  }, // Level 2
	{   0, 109,   0,  99,  49,  46,  28,  23  }, // Level 3
	{  68,  62,   0,  99,  51,  48,  30,  26  }, // Level 4
	{  72,  66,   0,  99,  53,  50,  34,  30  }, // Level 5
	{  76,  70,   0,  99,  55,  52,  36,  32  }, // Level 6
	{  80,  74,   0,  99,  57,  54,  41,  35  }, // Level 7
	{  84,  78,   0,  99,  59,  56,  46,  41  }, // Level 8
	{  88,  82,   0,  99,  64,  58,  49,  44  }, // Level 9
	{ 100,  86,   0,  99,  72,  60,  53,  50  }, // Level 10
	{ 127,  95,   0,  99, 127,  70,  55,  54  }, // Level 11
};
const thermal ThermalTable1_Envy_Power_Saving[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0, 109,   0,  99,  41,   0,  21,   0  }, // Level 0
	{   0, 109,   0,  99,  44,  39,  21,  17  }, // Level 1
	{   0, 109,   0,  99,  47,  42,  25,  21  }, // Level 2
	{   0, 109,   0,  99,  49,  45,  28,  23  }, // Level 3
	{  67,  61,   0,  99,  51,  47,  30,  26  }, // Level 4
	{  71,  65,   0,  99,  53,  49,  34,  30  }, // Level 5
	{  75,  69,   0,  99,  55,  51,  36,  32  }, // Level 6
	{ 100,  73,   0,  99,  61,  53,  41,  35  }, // Level 7
	{ 127,  95,   0,  99, 127,  59,  46,  41  }, // Level 8
	{ 127, 127,   0,  99, 127, 127,  46,  41  }, // Level 9
	{ 127, 127,   0,  99, 127, 127,  46,  41  }, // Level 10
	{ 127, 127,   0,  99, 127, 127,  46,  41  }, // Level 11
};
const thermal ThermalTable1_FullSpeed[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,   0,   0,   0,   0,   0,  55,  54 }, // Level 0
	{   0,   0,   0,   0,   0,   0,  55,  54 }, // Level 1
	{   0,   0,   0,   0,   0,   0,  55,  54 }, // Level 2
	{   0,   0,   0,   0,   0,   0,  55,  54 }, // Level 3
	{ 127,   0, 127,   0, 127,   0,  55,  54 }, // Level 4
	{ 127, 127, 127, 127, 127, 127,  55,  54 }, // Level 5
	{ 127, 127, 127, 127, 127, 127,  55,  54 }, // Level 6
	{ 127, 127, 127, 127, 127, 127,  55,  54 }, // Level 7
	{ 127, 127, 127, 127, 127, 127,  55,  54 }, // Level 8
	{ 127, 127, 127, 127, 127, 127,  55,  54 }, // Level 9
	{ 127, 127, 127, 127, 127, 127,  55,  54 }, // Level 10
	{ 127, 127, 127, 127, 127, 127,  55,  54 }, // Level 11
};
/*
#elif (PROJECT_PLATFORM==ENVY_RPL_14)
const thermal ThermalTable1_Envy[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0, 109,   0,  99,  44,   0,  23,   0  }, // Level 0
	{   0, 109,   0,  99,  47,  39,  27,  24  }, // Level 1
	{   0, 109,   0,  99,  50,  44,  32,  29  }, // Level 2
	{   0, 109,   0,  99,  53,  47,  36,  31  }, // Level 3
	{  64,  56,   0,  99,  55,  50,  41,  33  }, // Level 4
	{  68,  60,   0,  99,  57,  53,  46,  35  }, // Level 5
	{  72,  64,   0,  99,  60,  55,  49,  46  }, // Level 6
	{  99,  68,   0,  99,  99,  57,  52,  50  }, // Level 7
	{ 127,  99,   0,  99, 127,  99,  56,  54  }, // Level 8
	{ 127, 127,   0,  99, 127, 127,  56,  54  }, // Level 9
	{ 127, 127,   0,  99, 127, 127,  56,  54  }, // Level 10
	{ 127, 127,   0,  99, 127, 127,  56,  54  }, // Level 11
};

const thermal ThermalTable1_Envy_Perf[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0, 109,   0,  99,  44,   0,  23,   0  }, // Level 0
	{   0, 109,   0,  99,  47,  39,  27,  24  }, // Level 1
	{   0, 109,   0,  99,  50,  44,  32,  29  }, // Level 2
	{   0, 109,   0,  99,  53,  47,  36,  31  }, // Level 3
	{  64,  56,   0,  99,  55,  50,  41,  33  }, // Level 4
	{  68,  60,   0,  99,  57,  53,  46,  35  }, // Level 5
	{  72,  64,   0,  99,  60,  55,  49,  46  }, // Level 6
	{  78,  68,   0,  99,  63,  57,  52,  50  }, // Level 7
	{ 127,  72,   0,  99, 127,  60,  61,  58  }, // Level 8
	{ 127, 127,   0,  99, 127, 127,  61,  58  }, // Level 9
	{ 127, 127,   0,  99, 127, 127,  61,  58  }, // Level 10
	{ 127, 127,   0,  99, 127, 127,  61,  58  }, // Level 11
};

const thermal ThermalTable1_FullSpeed[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,   0,   0,   0,   0,   0,  61,  59 }, // Level 0
	{   0,   0,   0,   0,   0,   0,  61,  59 }, // Level 1
	{   0,   0,   0,   0,   0,   0,  61,  59 }, // Level 2
	{   0,   0,   0,   0,   0,   0,  61,  59 }, // Level 3
	{ 127,   0, 127,   0, 127,   0,  61,  59 }, // Level 4
	{ 127, 127, 127, 127, 127, 127,  61,  59 }, // Level 5
	{ 127, 127, 127, 127, 127, 127,  61,  59 }, // Level 6
	{ 127, 127, 127, 127, 127, 127,  61,  59 }, // Level 7
	{ 127, 127, 127, 127, 127, 127,  61,  59 }, // Level 8
	{ 127, 127, 127, 127, 127, 127,  61,  59 }, // Level 9
	{ 127, 127, 127, 127, 127, 127,  61,  59 }, // Level 10
	{ 127, 127, 127, 127, 127, 127,  61,  59 }, // Level 11
};

*/
#else //(PROJECT_PLATFORM==ENVY_ARL_UMA_14) || (PROJECT_PLATFORM==ENVY_RPL_14)
// For ARL-H CPU 45W
const thermal ThermalTable1_Envy[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0, 109,   0,  99,  44,   0,  23,   0  }, // Level 0
	{   0, 109,   0,  99,  47,  39,  27,  24  }, // Level 1
	{   0, 109,   0,  99,  50,  44,  32,  29  }, // Level 2
	{   0, 109,   0,  99,  53,  47,  36,  31  }, // Level 3
	{  64,  56,   0,  99,  55,  50,  41,  33  }, // Level 4
	{  68,  60,   0,  99,  57,  53,  46,  35  }, // Level 5
	{  72,  64,   0,  99,  59,  55,  49,  46  }, // Level 6
	{ 127,  68,   0,  99, 127,  57,  52,  50  }, // Level 7
	{ 127, 127,   0,  99, 127, 127,  52,  50  }, // Level 8
	{ 127, 127,   0,  99, 127, 127,  52,  50  }, // Level 9
	{ 127, 127,   0,  99, 127, 127,  52,  50  }, // Level 10
	{ 127, 127,   0,  99, 127, 127,  52,  50  }, // Level 11
};

const thermal ThermalTable1_Envy_Perf[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0, 109,   0,  99,  44,   0,  23,   0  }, // Level 0
	{   0, 109,   0,  99,  47,  39,  27,  24  }, // Level 1
	{   0, 109,   0,  99,  50,  44,  32,  29  }, // Level 2
	{   0, 109,   0,  99,  53,  47,  36,  31  }, // Level 3
	{  64,  56,   0,  99,  55,  50,  41,  33  }, // Level 4
	{  68,  60,   0,  99,  57,  53,  46,  35  }, // Level 5
	{  72,  64,   0,  99,  59,  55,  49,  46  }, // Level 6
	{  78,  68,   0,  99,  61,  57,  52,  50  }, // Level 7
	{ 127,  72,   0,  99, 127,  59,  61,  58  }, // Level 8
	{ 127, 127,   0,  99, 127, 127,  61,  58  }, // Level 9
	{ 127, 127,   0,  99, 127, 127,  61,  58  }, // Level 10
	{ 127, 127,   0,  99, 127, 127,  61,  58  }, // Level 11
};

const thermal ThermalTable1_Envy_Power_Saving[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0, 109,   0,  99,  44,   0,  23,   0  }, // Level 0
	{   0, 109,   0,  99,  47,  39,  27,  24  }, // Level 1
	{   0, 109,   0,  99,  50,  44,  32,  29  }, // Level 2
	{   0, 109,   0,  99,  53,  47,  36,  31  }, // Level 3
	{  64,  56,   0,  99,  55,  50,  41,  33  }, // Level 4
	{  68,  60,   0,  99,  57,  53,  46,  35  }, // Level 5
	{  72,  64,   0,  99,  59,  55,  49,  46  }, // Level 6
	{ 127,  68,   0,  99, 127,  57,  52,  50  }, // Level 7
	{ 127, 127,   0,  99, 127, 127,  52,  50  }, // Level 8
	{ 127, 127,   0,  99, 127, 127,  52,  50  }, // Level 9
	{ 127, 127,   0,  99, 127, 127,  52,  50  }, // Level 10
	{ 127, 127,   0,  99, 127, 127,  52,  50  }, // Level 11
};

// For ARL-U CPU 15W
const thermal ThermalTable1_Envy_U[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0, 109,   0,  99,  44,   0,  23,   0  }, // Level 0
	{   0, 109,   0,  99,  47,  39,  27,   0  }, // Level 1
	{   0, 109,   0,  99,  49,  43,  30,   0  }, // Level 2
	{   0, 109,   0,  99,  51,  45,  32,   0  }, // Level 3
	{  56,  48,   0,  99,  53,  47,  36,   0  }, // Level 4
	{  60,  52,   0,  99,  55,  49,  39,   0  }, // Level 5
	{ 127,  56,   0,  99, 127,  51,  45,   0  }, // Level 6
	{ 127, 127,   0,  99, 127, 127,  45,   0  }, // Level 7
	{ 127, 127,   0,  99, 127, 127,  45,   0  }, // Level 8
	{ 127, 127,   0,  99, 127, 127,  45,   0  }, // Level 9
	{ 127, 127,   0,  99, 127, 127,  45,   0  }, // Level 10
	{ 127, 127,   0,  99, 127, 127,  45,   0  }, // Level 11
};

const thermal ThermalTable1_Envy_U_Power_Saving[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0, 109,   0,  99,  44,   0,  23,   0  }, // Level 0
	{   0, 109,   0,  99,  47,  39,  27,   0  }, // Level 1
	{   0, 109,   0,  99,  49,  43,  30,   0  }, // Level 2
	{   0, 109,   0,  99,  51,  45,  32,   0  }, // Level 3
	{  56,  48,   0,  99,  53,  47,  36,   0  }, // Level 4
	{  60,  52,   0,  99,  55,  49,  39,   0  }, // Level 5
	{ 127,  56,   0,  99, 127,  51,  45,   0  }, // Level 6
	{ 127, 127,   0,  99, 127, 127,  45,   0  }, // Level 7
	{ 127, 127,   0,  99, 127, 127,  45,   0  }, // Level 8
	{ 127, 127,   0,  99, 127, 127,  45,   0  }, // Level 9
	{ 127, 127,   0,  99, 127, 127,  45,   0  }, // Level 10
	{ 127, 127,   0,  99, 127, 127,  45,   0  }, // Level 11
};

const thermal ThermalTable1_FullSpeed[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,   0,   0,   0,   0,   0,  61,  59 }, // Level 0
	{   0,   0,   0,   0,   0,   0,  61,  59 }, // Level 1
	{   0,   0,   0,   0,   0,   0,  61,  59 }, // Level 2
	{   0,   0,   0,   0,   0,   0,  61,  59 }, // Level 3
	{ 127,   0, 127,   0, 127,   0,  61,  59 }, // Level 4
	{ 127, 127, 127, 127, 127, 127,  61,  59 }, // Level 5
	{ 127, 127, 127, 127, 127, 127,  61,  59 }, // Level 6
	{ 127, 127, 127, 127, 127, 127,  61,  59 }, // Level 7
	{ 127, 127, 127, 127, 127, 127,  61,  59 }, // Level 8
	{ 127, 127, 127, 127, 127, 127,  61,  59 }, // Level 9
	{ 127, 127, 127, 127, 127, 127,  61,  59 }, // Level 10
	{ 127, 127, 127, 127, 127, 127,  61,  59 }, // Level 11
};
#endif
//===========================================================================
//              Fan table 2
//===========================================================================
#if ((PROJECT_PLATFORM == ENVY_ARL_DIS) || (PROJECT_PLATFORM==ENVY_ARL_UMA) || (PROJECT_PLATFORM==ENVY_RPL))
const thermal ThermalTable2_Envy[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{  50,   0,   0,  99,  47,   0,  21,   0  }, // Level 0
	{  53,  48,   0,  99,  49,  45,  21,  17  }, // Level 1
	{  56,  51,   0,  99,  51,  47,  25,  21  }, // Level 2
	{  59,  54,   0,  99,  53,  49,  28,  23  }, // Level 3
	{  62,  57,   0,  99,  56,  51,  30,  25  }, // Level 4
	{  65,  60,   0,  99,  59,  54,  33,  29  }, // Level 5
	{  68,  63,   0,  99,  62,  57,  36,  32  }, // Level 6
	{  80,  66,   0,  99,  68,  60,  41,  35  }, // Level 7
	{ 127,  78,   0,  99, 127,  66,  46,  41  }, // Level 8
	{ 127, 127,   0,  99, 127, 127,  46,  41  }, // Level 9
	{ 127, 127,   0,  99, 127, 127,  46,  41  }, // Level 10
	{ 127, 127,   0,  99, 127, 127,  46,  41  }, // Level 11
};
const thermal ThermalTable2_Envy_Power_Saving[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{  50,   0,   0,  99,  45,   0,  21,   0  }, // Level 0
	{  53,  48,   0,  99,  47,  43,  21,  17  }, // Level 1
	{  56,  51,   0,  99,  50,  45,  25,  21  }, // Level 2
	{  59,  54,   0,  99,  53,  48,  28,  23  }, // Level 3
	{  62,  57,   0,  99,  56,  51,  30,  25  }, // Level 4
	{  65,  60,   0,  99,  59,  54,  33,  29  }, // Level 5
	{  68,  63,   0,  99,  62,  57,  36,  32  }, // Level 6
	{  75,  66,   0,  99,  68,  60,  41,  35  }, // Level 7
	{ 127,  73,   0,  99, 127,  66,  46,  41  }, // Level 8
	{ 127, 127,   0,  99, 127, 127,  46,  41  }, // Level 9
	{ 127, 127,   0,  99, 127, 127,  46,  41  }, // Level 10
	{ 127, 127,   0,  99, 127, 127,  46,  41  }, // Level 11
};
const thermal ThermalTable2_FullSpeed[] =
{
	//GPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,   0,   0,   0,   0,   0,  51,  47 }, // Level 0
	{   0,   0,   0,   0,   0,   0,  51,  47 }, // Level 1
	{   0,   0,   0,   0,   0,   0,  51,  47 }, // Level 2
	{   0,   0,   0,   0,   0,   0,  51,  47 }, // Level 3
	{ 127,   0, 127,   0, 127,   0,  51,  47 }, // Level 4
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 5
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 6
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 7
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 8
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 9
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 10
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 11
};
#else //(PROJECT_PLATFORM==ENVY_ARL_UMA_14) || (PROJECT_PLATFORM==ENVY_RPL_14)
const thermal ThermalTable2_Envy[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0, 127,   0,  99,  65,   0,  23,   0  }, // Level 0
	{   0, 127,   0,  99,  65,  55,  27,  24  }, // Level 1
	{   0, 127,   0,  99, 127,  55,  27,  24  }, // Level 2
	{   0, 127,   0,  99, 127, 127,  27,  24  }, // Level 3
	{   0, 127,   0,  99, 127, 127,  27,  24  }, // Level 4
	{   0, 127,   0,  99, 127, 127,  27,  24  }, // Level 5
	{   0, 127,   0,  99, 127, 127,  27,  24  }, // Level 6
	{   0, 127,   0,  99, 127, 127,  27,  24  }, // Level 7
	{   0, 127,   0,  99, 127, 127,  27,  24  }, // Level 8
	{   0, 127,   0,  99, 127, 127,  27,  24  }, // Level 9
	{   0, 127,   0,  99, 127, 127,  27,  24  }, // Level 10
	{   0, 127,   0,  99, 127, 127,  27,  24  }, // Level 11
};
const thermal ThermalTable2_Envy_U[] =
{
	//CPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0, 127,   0,  99,  65,   0,  23,   0  }, // Level 0
	{   0, 127,   0,  99,  65,  55,  27,   0  }, // Level 1
	{   0, 127,   0,  99, 127,  55,  27,   0  }, // Level 2
	{   0, 127,   0,  99, 127, 127,  27,   0  }, // Level 3
	{   0, 127,   0,  99, 127, 127,  27,   0  }, // Level 4
	{   0, 127,   0,  99, 127, 127,  27,   0  }, // Level 5
	{   0, 127,   0,  99, 127, 127,  27,   0  }, // Level 6
	{   0, 127,   0,  99, 127, 127,  27,   0  }, // Level 7
	{   0, 127,   0,  99, 127, 127,  27,   0  }, // Level 8
	{   0, 127,   0,  99, 127, 127,  27,   0  }, // Level 9
	{   0, 127,   0,  99, 127, 127,  27,   0  }, // Level 10
	{   0, 127,   0,  99, 127, 127,  27,   0  }, // Level 11
};
const thermal ThermalTable2_FullSpeed[] =
{
	//GPU_Trip| IR_Trip | NCT_Tri |    RPM    |
	{   0,   0,   0,   0,   0,   0,  51,  47 }, // Level 0
	{   0,   0,   0,   0,   0,   0,  51,  47 }, // Level 1
	{   0,   0,   0,   0,   0,   0,  51,  47 }, // Level 2
	{   0,   0,   0,   0,   0,   0,  51,  47 }, // Level 3
	{ 127,   0, 127,   0, 127,   0,  51,  47 }, // Level 4
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 5
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 6
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 7
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 8
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 9
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 10
	{ 127, 127, 127, 127, 127, 127,  51,  47 }, // Level 11
};

#endif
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
void UartMsg_Fan1_RPM(WORD Value)		// [CHECKED]
{
	if ((IS_MASK_SET(u8Uart_Msg_Device, Msg_Fan)) && (SystemNotS5))
	{
		my_print2(0, "Fan1_RPM:  %d \n\r ", Value);
	}
}

/*
 * UART Message : Fan2 Speed
 */
void UartMsg_Fan2_RPM(WORD Value)		// [CHECKED]
{
	if ((IS_MASK_SET(u8Uart_Msg_Device, Msg_Fan)) && (SystemNotS5))
	{
		my_print2(0, "Fan2_RPM:  %d \n\r ", Value);
	}
}
#endif

/*
 * Ajust the PWM output of Fan1 value according to the argument fan_pwm
 */
void SetFan1Value(UINT8 fan_pwm)		// [CHECKED]
{
	u8Fan1_Value = fan_pwm;
	PWM_Fan1Value = fan_pwm;
}

/*
 * Ajust the PWM output of Fan2 value according to the argument fan_pwm
 */
void SetFan2Value(UINT8 fan_pwm)		// [CHECKED]
{
	u8Fan2_Value = fan_pwm;
	PWM_Fan2Value = fan_pwm;
}

/*
 * Setup Fan speed to backward support application and bios
 */
void SetFan1Speed(UINT16 fan1_speed)		// [CHECKED]
{
	u16FAN1_RPM = fan1_speed;
	u8Fan1RPM_L = (UINT8)(fan1_speed);
	u8Fan1RPM_H = (UINT8)(fan1_speed >> 8);
}

/*
 * Setup Fan2 speed to backward support application and bios
 */
void SetFan2Speed(UINT16 fan2_speed)		// [CHECKED]
{
	u16FAN2_RPM = fan2_speed;
	u8Fan2RPM_L = (UINT8)(fan2_speed);
	u8Fan2RPM_H = (UINT8)(fan2_speed >> 8);
}

#if (FAN_NOISE_SIGNAL_SUPPORT)
/*
 *
 */
void FanNoiseSignal_Init(void)
{
	//u8FanLevel_Last = 0xFF;
	//u8Fan1_ImpactScore = 0xFF;
	//u8Fan1_ImpactScore_Last = 0xFF;
	u8Fan1_ExpSpeed_Time = 0;
	//u16Fan1_ExpSpeed = 0;
	u16Fan1_ExpSpeed_Last = 0;
}

/*
 *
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
		//		if (u16Target_RPM1 == 0)
		//		{
		//			u8Fan1_ImpactScore = 0xFF;
		//		}
		//		else if (u16Target_RPM1 <= 2700)
		//		{
		//			u8Fan1_ImpactScore = 0x00;
		//		}
		//		else if (u16Target_RPM1 <= 3300)
		//		{
		//			u8Fan1_ImpactScore = 0x01;
		//		}
		//		else if (u16Target_RPM1 <= 3900)
		//		{
		//			u8Fan1_ImpactScore = 0x02;
		//		}
		//		else
		//		{
		//			u8Fan1_ImpactScore = 0x03;
		//		}
		/* EC send Q-event to notify BIOS when fan speed stable
		 * BIOS will base on fan speed to
		 */
		u16Fan1_ExpSpeed_Last = u16Target_RPM1;
		//		u8Fan1_ImpactScore_Last = u8Fan1_ImpactScore;
		ECQEvent(Q_FAN_NOISE_SIGNAL, SCIMODE_NORMAL);
		u8Fan1_ExpSpeed_Time = 0xFF;
	}
}
#endif

/*
 * The function to decide Fan1 rpm according to the Fan_level of thermal table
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
	if (fan_level_t < ((sizeof(ThermalTable1_Envy)/sizeof(thermal)) - 1))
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
}

/*
 * The function to decide Fan2 rpm according to the Fan_level of thermal table
 */
void Fan2ThermalManager(void)		// [CHECKED] NEED TO ADD IR TEMP
{
	UINT8 fan_level_t = u8Fan2_Level;		/* 0x537 */
	/*
	 * Get temperature of VGA !!
	 */
#if ((PROJECT_PLATFORM==ENVY_ARL_UMA_14) || (PROJECT_PLATFORM==ENVY_RPL_14))
	u8Fan2_Temp = 1;	// start table value
#else
	u8Fan2_Temp = u8GPU_TEMP;
#endif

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
#if ((PROJECT_PLATFORM==ENVY_ARL_UMA_14) || (PROJECT_PLATFORM==ENVY_RPL_14))
		u8Fan2_Sensor_Temp = u8THERMISTOR2_TEMP;
#else
		u8Fan2_Sensor_Temp = u8THERMISTOR1_TEMP;
#endif
	}

	/*
	 * Determine the fan level according to the GPU & thermistor temperature
	 */

	if (fan_level_t < ((sizeof(ThermalTable2_Envy)/sizeof(thermal)) - 1))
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

	if (IS_MASK_SET(u8BIOS_OPTION_MODE,bios_fan_fullon))
	{
#if (PROJECT_PLATFORM==ENVY_ARL_DIS)
		u8Fan1_VGATbl_RPM = Fan_FlashBIOS_RPM1_DIS;
		u8Fan2_VGATbl_RPM = Fan_FlashBIOS_RPM2_DIS;
#elif (PROJECT_PLATFORM==ENVY_ARL_UMA)
		u8Fan1_VGATbl_RPM = Fan_FlashBIOS_RPM1_UMA;
		u8Fan2_VGATbl_RPM = Fan_FlashBIOS_RPM2_UMA;
#elif (PROJECT_PLATFORM==ENVY_RPL)
		u8Fan1_VGATbl_RPM = Fan_FlashBIOS_RPM1_UMA;
		u8Fan2_VGATbl_RPM = Fan_FlashBIOS_RPM2_UMA;
#elif (PROJECT_PLATFORM==ENVY_ARL_UMA_14)

		if (u8Board_Id == ARL_U_UMA)
		{
			u8Fan1_VGATbl_RPM = Fan_FlashBIOS_RPM1_UMA_U;
			u8Fan2_VGATbl_RPM = Fan_FlashBIOS_RPM2_UMA_U;
		}
		else
		{
			u8Fan1_VGATbl_RPM = Fan_FlashBIOS_RPM1_UMA;
			u8Fan2_VGATbl_RPM = Fan_FlashBIOS_RPM2_UMA;
		}

#else //(PROJECT_PLATFORM==ENVY_RPL_14)
		u8Fan1_VGATbl_RPM = Fan_FlashBIOS_RPM1_UMA;
		u8Fan2_VGATbl_RPM = Fan_FlashBIOS_RPM2_UMA;
#endif
		return;
	}
}

/*
 * For 1st fan contorl
 */

void Fan1MainControl(void)		// [CHECKED]
{
	UINT8 fan_rpm_temp;
#ifdef HP_CONNECTEDSTANDBY		// NEED TO CHECK HP NEW COMMON SPEC.

	if (u8HOST_CS_FLAG || u8CS_INTERNAL_FLAG)
	{
		/* system in CS mode */
		SetFan1Value(0x00);
		return;
	}

#endif	/* (HP_CONNECTEDSTANDBY) */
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

/*
 * For 2nd fan contorl
 */

void Fan2MainControl(void)		// [CHECKED]
{
	UINT8 fan_rpm_temp;
#ifdef HP_CONNECTEDSTANDBY		// NEED TO CHECK HP NEW COMMON SPEC.

	if (u8HOST_CS_FLAG || u8CS_INTERNAL_FLAG)
	{
		/* system in CS mode */
		SetFan2Value(0x00);
		return;
	}

#endif	/* (HP_CONNECTEDSTANDBY) */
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

/*
 * Init. thermal table 1
 */

void InitThermalTable1(void)
{
	UINT8 index;
	index = 0x00;
#if (HP_GAMING_MODEL)

	if (IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN) ||
			IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_MAX_SPEED_EN))
	{
		u8Fan1_ExcepLv = 0;
		u8Fan1_Max_Speed = K_FAN1_MAX_SPEED;	/* set Fan 1 Max RPM = 46 * 100 = 4600 */
		u8Fan2_Max_Speed = K_FAN2_MAX_SPEED;	/* set Fan 1 Max RPM = 49 * 100 = 4900 */
		/* if DIS sku!!
		 * N17 did NOT service D-Notify
		 */
		u8Thm_Dx_Threshold_H = 0;
		u8Thm_Dx_Threshold_L = 0;
		u8Local_Hot_Temp = TLOCAL_HOT_S4;
		u8Thmister_Hot_Time = TIME_LOCAL_HOT_S4;
		/* If set to 0, it's mean disable LID close Prochot/disable LID close shutdown (without HDMI) */
		u8Thm_Lid_Prochot_On = TLOCAL_PROCHOT_ON;
		u8Thm_Lid_Prochot_Off = TLOCAL_PROCHOT_OFF;
#if (PROJECT_PLATFORM == ENVY_ARL_UMA)||(PROJECT_PLATFORM == ENVY_RPL)
		u8Thm_Shutdown_Temp = Local_HOT_Shutdown;
		u16Thm_Lid_Shutdown_Time = TIME_LOCAL_SHUTDOWN;
#endif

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
#endif	/* end of HP_GAMING_MODEL */
	{
		switch (u8Board_Id)
		{
		default:
			u8Fan1_ExcepLv = 0;
			u8Fan1_Max_Speed = K_FAN1_MAX_SPEED;	/* set Fan 1 Max RPM = 46 * 100 = 4600 */
			u8Fan2_Max_Speed = K_FAN2_MAX_SPEED;			/* set Fan 1 Max RPM = 49 * 100 = 4900 */
			/* if DIS sku!!
			 * N17 did NOT service D-Notify
			 */
			u8Thm_Dx_Threshold_H = 0;
			u8Thm_Dx_Threshold_L = 0;
			u8Local_Hot_Temp = TLOCAL_HOT_S4;
			u8Thmister_Hot_Time = TIME_LOCAL_HOT_S4;
			/* If set to 0, it's mean disable LID close Prochot/disable LID close shutdown (without HDMI) */
			u8Thm_Lid_Prochot_On = TLOCAL_PROCHOT_ON;
			u8Thm_Lid_Prochot_Off = TLOCAL_PROCHOT_OFF;
			u8Thm_Lid_Shutdown_Temp = TLOCAL_LID_CLOSE_SHUTDOWN;
			u16Thm_Lid_Shutdown_Time = TIME_LOCAL_SHUTDOWN;
#if (PROJECT_PLATFORM == ENVY_ARL_UMA)||(PROJECT_PLATFORM == ENVY_RPL)
			u8Thm_Shutdown_Temp = Local_HOT_Shutdown;
			u16Thm_Lid_Shutdown_Time = TIME_LOCAL_SHUTDOWN;
#endif
#if (PROJECT_PLATFORM==ENVY_ARL_UMA_14)

			if (u8Board_Id == ARL_H_UMA)
			{
				if (u8THERMAL_MODE == performance_mode)
				{
					while (index<(sizeof(ThermalTable1_Envy)/sizeof(thermal)))
					{
						*asthermalVarsTable01[index].Fan_On=ThermalTable1_Envy_Perf[index].CFan_On;
						*asthermalVarsTable01[index].Fan_Off=ThermalTable1_Envy_Perf[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

						if (u8Thermal_Id == Use_IR_Sensor)
						{
							*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_Envy_Perf[index].CFan_IR_On;
							*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_Envy_Perf[index].CFan_IR_Off;
						}
						else
#endif
						{
							*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_Envy_Perf[index].CFan_NTC_On;
							*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_Envy_Perf[index].CFan_NTC_Off;
						}

						*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_Envy_Perf[index].CFan1_Tar_RPM;
						*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_Envy_Perf[index].CFan2_Tar_RPM;
						index++;
					}
				}
				else if (u8THERMAL_MODE == power_saving_mode)
				{
					while (index<(sizeof(ThermalTable1_Envy_Power_Saving)/sizeof(thermal)))
					{
						*asthermalVarsTable01[index].Fan_On=ThermalTable1_Envy_Power_Saving[index].CFan_On;
						*asthermalVarsTable01[index].Fan_Off=ThermalTable1_Envy_Power_Saving[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

						if (u8Thermal_Id == Use_IR_Sensor)
						{
							*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_Envy_Power_Saving[index].CFan_IR_On;
							*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_Envy_Power_Saving[index].CFan_IR_Off;
						}
						else
#endif
						{
							*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_Envy_Power_Saving[index].CFan_NTC_On;
							*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_Envy_Power_Saving[index].CFan_NTC_Off;
						}

						*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_Envy_Power_Saving[index].CFan1_Tar_RPM;
						*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_Envy_Power_Saving[index].CFan2_Tar_RPM;
						index++;
					}
				}
				else  //if (u8THERMAL_MODE == balance_mode)
				{
					while (index<(sizeof(ThermalTable1_Envy)/sizeof(thermal)))
					{
						*asthermalVarsTable01[index].Fan_On=ThermalTable1_Envy[index].CFan_On;
						*asthermalVarsTable01[index].Fan_Off=ThermalTable1_Envy[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

						if (u8Thermal_Id == Use_IR_Sensor)
						{
							*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_Envy[index].CFan_IR_On;
							*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_Envy[index].CFan_IR_Off;
						}
						else
#endif
						{
							*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_Envy[index].CFan_NTC_On;
							*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_Envy[index].CFan_NTC_Off;
						}

						*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_Envy[index].CFan1_Tar_RPM;
						*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_Envy[index].CFan2_Tar_RPM;
						index++;
					}
				}

				SET_MASK(u8PLATFORM_MISC, dual_fan_active);
			}
			else // (u8Board_Id == ARL_U_UMA)
			{
				if (u8THERMAL_MODE == power_saving_mode)
				{
					while (index<(sizeof(ThermalTable1_Envy_U_Power_Saving)/sizeof(thermal)))
					{
						*asthermalVarsTable01[index].Fan_On=ThermalTable1_Envy_U_Power_Saving[index].CFan_On;
						*asthermalVarsTable01[index].Fan_Off=ThermalTable1_Envy_U_Power_Saving[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

						if (u8Thermal_Id == Use_IR_Sensor)
						{
							*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_Envy_U_Power_Saving[index].CFan_IR_On;
							*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_Envy_U_Power_Saving[index].CFan_IR_Off;
						}
						else
#endif
						{
							*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_Envy_U_Power_Saving[index].CFan_NTC_On;
							*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_Envy_U_Power_Saving[index].CFan_NTC_Off;
						}

						*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_Envy_U_Power_Saving[index].CFan1_Tar_RPM;
						*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_Envy_U_Power_Saving[index].CFan2_Tar_RPM;
						index++;
					}
				}
				else //if (u8THERMAL_MODE == balance_mode)
				{
					while (index<(sizeof(ThermalTable1_Envy_U)/sizeof(thermal)))
					{
						*asthermalVarsTable01[index].Fan_On=ThermalTable1_Envy_U[index].CFan_On;
						*asthermalVarsTable01[index].Fan_Off=ThermalTable1_Envy_U[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

						if (u8Thermal_Id == Use_IR_Sensor)
						{
							*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_Envy_U[index].CFan_IR_On;
							*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_Envy_U[index].CFan_IR_Off;
						}
						else
#endif
						{
							*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_Envy_U[index].CFan_NTC_On;
							*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_Envy_U[index].CFan_NTC_Off;
						}

						*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_Envy_U[index].CFan1_Tar_RPM;
						*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_Envy_U[index].CFan2_Tar_RPM;
						index++;
					}
				}

				CLEAR_MASK(u8PLATFORM_MISC, dual_fan_active);
			}

			break;
#else	// if(PROJECT_PLATFORM==ENVY_RPL_14)
#if (PROJECT_PLATFORM!=ENVY_ARL_DIS) // ENVY_ARL_UMA, ENVY_RPL, ENVY_RPL_14

			if (u8THERMAL_MODE == performance_mode)
			{
				while (index<(sizeof(ThermalTable1_Envy)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_Envy_Perf[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_Envy_Perf[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_Envy_Perf[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_Envy_Perf[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_Envy_Perf[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_Envy_Perf[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_Envy_Perf[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_Envy_Perf[index].CFan2_Tar_RPM;
					index++;
				}
			}

#if 1 //
			else if (u8THERMAL_MODE == power_saving_mode)
			{
				while (index<(sizeof(ThermalTable1_Envy)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_Envy_Power_Saving[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_Envy_Power_Saving[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_Envy_Power_Saving[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_Envy_Power_Saving[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_Envy_Power_Saving[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_Envy_Power_Saving[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_Envy_Power_Saving[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_Envy_Power_Saving[index].CFan2_Tar_RPM;
					index++;
				}
			}

#endif // end of ENVY_RPL_14 don't have power_saving_mode
			else //if (u8THERMAL_MODE == balance_mode)
			{
				while (index<(sizeof(ThermalTable1_Envy)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_Envy[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_Envy[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_Envy[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_Envy[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_Envy[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_Envy[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_Envy[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_Envy[index].CFan2_Tar_RPM;
					index++;
				}
			}

			SET_MASK(u8PLATFORM_MISC, dual_fan_active);
			break;
#else //(PROJECT_PLATFORM==ENVY_ARL_DIS)

			if (u8THERMAL_MODE == power_saving_mode)
			{
				while (index<(sizeof(ThermalTable1_Envy)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_Envy_Power_Saving[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_Envy_Power_Saving[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_Envy_Power_Saving[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_Envy_Power_Saving[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_Envy_Power_Saving[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_Envy_Power_Saving[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_Envy_Power_Saving[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_Envy_Power_Saving[index].CFan2_Tar_RPM;
					index++;
				}
			}
			else //if (u8THERMAL_MODE == balance_mode)
			{
				while (index<(sizeof(ThermalTable1_Envy)/sizeof(thermal)))
				{
					*asthermalVarsTable01[index].Fan_On=ThermalTable1_Envy[index].CFan_On;
					*asthermalVarsTable01[index].Fan_Off=ThermalTable1_Envy[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_Envy[index].CFan_IR_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_Envy[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable01[index].Fan_Snsr_On=ThermalTable1_Envy[index].CFan_NTC_On;
						*asthermalVarsTable01[index].Fan_Snsr_Off=ThermalTable1_Envy[index].CFan_NTC_Off;
					}

					*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_Envy[index].CFan1_Tar_RPM;
					*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_Envy[index].CFan2_Tar_RPM;
					index++;
				}
			}

			SET_MASK(u8PLATFORM_MISC, dual_fan_active);
			break;
#endif // (PROJECT_PLATFORM==ENVY_ARL_DIS)
#endif // (PROJECT_PLATFORM==ENVY_ARL_UMA_14)
		}
	}
}

/*
 * Init. thermal table 2
 */
void InitThermalTable2(void)
{
	UINT8 index;
	index = 0x00;
	u8Fan2_ExcepLv = 0;
#if (HP_GAMING_MODEL)

	if (IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_FULL_SPEED_EN) ||
			IS_MASK_SET(u8MISC_FLAG1, FAN_FORCE_MAX_SPEED_EN))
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
#endif	/* end of HP_GAMING_MODEL */
	{
		switch (u8Board_Id)
		{
		default:
#if(PROJECT_PLATFORM==ENVY_ARL_DIS)
			if (u8THERMAL_MODE == power_saving_mode)
			{
				while (index<(sizeof(ThermalTable2_Envy)/sizeof(thermal)))
				{
					*asthermalVarsTable02[index].Fan_On=ThermalTable2_Envy_Power_Saving[index].CFan_On;
					*asthermalVarsTable02[index].Fan_Off=ThermalTable2_Envy_Power_Saving[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable02[index].Fan_Snsr_On=ThermalTable2_Envy_Power_Saving[index].CFan_IR_On;
						*asthermalVarsTable02[index].Fan_Snsr_Off=ThermalTable2_Envy_Power_Saving[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable02[index].Fan_Snsr_On=ThermalTable2_Envy_Power_Saving[index].CFan_NTC_On;
						*asthermalVarsTable02[index].Fan_Snsr_Off=ThermalTable2_Envy_Power_Saving[index].CFan_NTC_Off;
					}

					*asthermalVarsTable02[index].Fan1_Tar_RPM=ThermalTable2_Envy_Power_Saving[index].CFan1_Tar_RPM;
					*asthermalVarsTable02[index].Fan2_Tar_RPM=ThermalTable2_Envy_Power_Saving[index].CFan2_Tar_RPM;
					index++;
				}
			}
			else //if (u8THERMAL_MODE == balance_mode)
			{
				while (index<(sizeof(ThermalTable2_Envy)/sizeof(thermal)))
				{
					*asthermalVarsTable02[index].Fan_On=ThermalTable2_Envy[index].CFan_On;
					*asthermalVarsTable02[index].Fan_Off=ThermalTable2_Envy[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable02[index].Fan_Snsr_On=ThermalTable2_Envy[index].CFan_IR_On;
						*asthermalVarsTable02[index].Fan_Snsr_Off=ThermalTable2_Envy[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable02[index].Fan_Snsr_On=ThermalTable2_Envy[index].CFan_NTC_On;
						*asthermalVarsTable02[index].Fan_Snsr_Off=ThermalTable2_Envy[index].CFan_NTC_Off;
					}

					*asthermalVarsTable02[index].Fan1_Tar_RPM=ThermalTable2_Envy[index].CFan1_Tar_RPM;
					*asthermalVarsTable02[index].Fan2_Tar_RPM=ThermalTable2_Envy[index].CFan2_Tar_RPM;
					index++;
				}
			}

#else	// (PROJECT_PLATFORM==ENVY_ARL_DIS)
#if (PROJECT_PLATFORM==ENVY_ARL_UMA_14)

			if (u8Board_Id == ARL_U_UMA)
			{
				while (index<(sizeof(ThermalTable2_Envy_U)/sizeof(thermal)))
				{
					*asthermalVarsTable02[index].Fan_On=ThermalTable2_Envy_U[index].CFan_On;
					*asthermalVarsTable02[index].Fan_Off=ThermalTable2_Envy_U[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable02[index].Fan_Snsr_On=ThermalTable2_Envy_U[index].CFan_IR_On;
						*asthermalVarsTable02[index].Fan_Snsr_Off=ThermalTable2_Envy_U[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable02[index].Fan_Snsr_On=ThermalTable2_Envy_U[index].CFan_NTC_On;
						*asthermalVarsTable02[index].Fan_Snsr_Off=ThermalTable2_Envy_U[index].CFan_NTC_Off;
					}

					*asthermalVarsTable02[index].Fan1_Tar_RPM=ThermalTable2_Envy_U[index].CFan1_Tar_RPM;
					*asthermalVarsTable02[index].Fan2_Tar_RPM=ThermalTable2_Envy_U[index].CFan2_Tar_RPM;
					index++;
				}
			}
			else
#endif
			{
				while (index<(sizeof(ThermalTable2_Envy)/sizeof(thermal)))
				{
					*asthermalVarsTable02[index].Fan_On=ThermalTable2_Envy[index].CFan_On;
					*asthermalVarsTable02[index].Fan_Off=ThermalTable2_Envy[index].CFan_Off;
#if (IR_SENSOR_SUPPORT)

					if (u8Thermal_Id == Use_IR_Sensor)
					{
						*asthermalVarsTable02[index].Fan_Snsr_On=ThermalTable2_Envy[index].CFan_IR_On;
						*asthermalVarsTable02[index].Fan_Snsr_Off=ThermalTable2_Envy[index].CFan_IR_Off;
					}
					else
#endif
					{
						*asthermalVarsTable02[index].Fan_Snsr_On=ThermalTable2_Envy[index].CFan_NTC_On;
						*asthermalVarsTable02[index].Fan_Snsr_Off=ThermalTable2_Envy[index].CFan_NTC_Off;
					}

					*asthermalVarsTable02[index].Fan1_Tar_RPM=ThermalTable2_Envy[index].CFan1_Tar_RPM;
					*asthermalVarsTable02[index].Fan2_Tar_RPM=ThermalTable2_Envy[index].CFan2_Tar_RPM;
					index++;
				}
			}

#endif // (PROJECT_PLATFORM==ENVY_ARL_DIS)
			break;
		}
	}
}
/*
 * Fan full on control
 */
void Fan1FullOn(void)		// [CHECKED]
{
	SetFan1Value(u8Fan_Max_Value);
	u8Fan1_FullOn_Time = FullOnCounter;
}
void Fan2FullOn(void)		// [CHECKED]
{
	SetFan2Value(u8Fan_Max_Value);
	u8Fan2_FullOn_Time = FullOnCounter;
}
/*
 * Fan full off control
 */
void Fan1FullOff(void)		// [CHECKED]
{
	u16Target_RPM1 = 0x0000;
	u16Fan1_Speed = 0x0000;
	SetFan1Speed(u16Fan1_Speed);
	SetFan1Value(0x00);
}
void Fan2FullOff(void)		// [CHECKED]
{
	u16Target_RPM2 = 0x0000;
	u16Fan2_Speed = 0x0000;
	SetFan2Speed(u16Fan2_Speed);
	SetFan2Value(0x00);
}
/*
 * Fan Init on control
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
	u8CPU_8S_Temp_Index = 0x00;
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
/*
 * Fan Init off control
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
	// u8RTM_EVENT,Gpu2HotThrot=0;
	CLEAR_MASK(u8SYS_MISC3,gpu_smbus_fail);
	CLEAR_MASK(u8SYS_MISC3,local_sensor_fail);
#if (FAN_NOISE_SIGNAL_SUPPORT)
	FanNoiseSignal_Init();
#endif
}
/*
 * The function of get fan RPM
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
	UartMsg_Fan1_RPM(u16Fan1_Speed);
#endif
	SetFan1Speed(u16Fan1_Speed);
}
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
	UartMsg_Fan2_RPM(u16Fan2_Speed);
#endif
	SetFan2Speed(u16Fan2_Speed);
}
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
/*
 * The function of Fan Manager
 * 1. Get fan speed
 * 2. Check if the fan speed sync with the thermal table
 * 3. Adjust fan speed to meet thermal requirement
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
#ifndef SUP_BIOS_FLASH_NOT_FULL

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
/*
 * The function of CheckFanError
 * 1. Check if any wrong fan behavior appears.
 * 2. When wrong behavior happened, record the Fan status, target RPM, real RPM.
 */
#if (HP_FAN_RUN_TIME_CHECK)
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

#if (PROJECT_PLATFORM == ENVY_ARL_UMA_14)

	if (u8Board_Id == ARL_U_UMA)
	{
		CLEAR_MASK(u8Fan_Status, Fan2_Stall);
		CLEAR_MASK(u8Fan_Status, Fan2_Not_Reach_Target_Speed);
	}

#endif //(PROJECT_PLATFORM == ENVY_ARL_UMA_14)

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
/*
 * Clear reset fan error log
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
/*
 *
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
/*
 * Monitor local temperature of thermal sensor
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
/*
 * Monitor CPU temperature of thermal sensor (per 1 second)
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
		//if ((CPUTemperature >= (u8CPU_TjMax - 2)) && (u8CPU_TjMax != 0))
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
			/*Set CPU temperature to Tj_max to notify system into S4*/
			u8CPU_TEMP = u8CPU_TjMax;
			SET_MASK(u8RTM_EVENT, cpu_hot_to_s4);
			ShutdownCauseFIFO(S4_CPU_HOT_TO_S4);
		}
	}
	else
	{
		/* Reset counter */
		u16CPU_Hot_Time = 0x00;
		CLEAR_MASK(u8RTM_EVENT, cpu_hot_to_s4);
	}
}
/*
 * Thermal temperature change Q-event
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
/*
 * Read thermal IC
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
/*
 * Calculature CPU average Temperature for thermal control
 */
void CPUTemperatureAverage(UINT8 u8cpu_temp)
{
	UINT8 i;
	CPU_8S_Temp_Data_Buf[u8CPU_8S_Temp_Index & 0x07] = u8cpu_temp;
	u8CPU_8S_Temp_Index = (u8CPU_8S_Temp_Index >= 0x0F)?0x08:(u8CPU_8S_Temp_Index+1);

	if (u8CPU_8S_Temp_Index >= 0x08)
	{
		/* > 8 second */
		wTemp1=0;

		for (i = 0; i <= 0x07; i++)
		{
			wTemp1 += CPU_8S_Temp_Data_Buf[i];
		}

		/* The 8 second CPU average temperature */
		u8CPU_8S_Temp=(UINT8)((wTemp1 >> 0x03));
#ifndef	SUP_CPUT_AVG_CHANGE
		u8CPU_TEMP=u8CPU_8S_Temp;
#endif

		if ((u8CPU_8S_Temp_Index % 8) == 0)
		{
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
			u8CPU_TEMP = ((u8CPU_8S_Temp >= uCPU_Temp_Data.bCPU_16S_Temp) ? uCPU_Temp_Data.bCPU_16S_Temp : u8CPU_8S_Temp);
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
			u8CPU_TEMP = ((u8CPU_8S_Temp >= uCPU_Temp_Data.bCPU_32S_Temp) ? uCPU_Temp_Data.bCPU_32S_Temp : u8CPU_8S_Temp);
#endif
#endif
		}
	}
	else
	{
		u8CPU_8S_Temp=u8cpu_temp;
#ifndef	SUP_CPUT_AVG_CHANGE
		u8CPU_TEMP=u8cpu_temp;
#endif
	}

	/* process every 1s!! FA mode mark in function */
#if (DYNAMIC_PL1_SUPPORT)
	PeciDynamicPL1Function();
#endif
}
/*
 * Hook at 1 sec routine + SystemIsS0
 */
void CheckCPUTjmaxID(void)		// [CHECKED]
{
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
}
#if (PECI_RD_CPU_TEMP)
/*
 * 1. Debug use
 * 2. Give dummy value to temperature of CPU & thermistor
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
/*
 * Clear debug flag of temperature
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
}
/*
 * Get status of NeVida GC6
 */
void Check_GC6_Status(void)
{
	if (IS_MASK_SET(u8SYS_MISC3,nv_gc6_request))
	{
		/* BIOS request into GC6 status!! */
		if (IS_MASK_SET(u8SYS_MISC3,nv_gc6_ack))
		{
			/* EC ready into GC6 status!! */
			;
		}
		else
		{
			if (IS_MASK_SET(u8SMBus3_Flag1, F_Poll_GPU))
			{
				/* EC not ready into GC6 */
				;
			}
			else
			{
				/* EC ready into GC6 */
				SET_MASK(u8SYS_MISC3,nv_gc6_ack);
			}
		}
	}
	else
	{
		/* BIOS request leave GC6 status!! */
		if (IS_MASK_SET(u8SYS_MISC3,nv_gc6_ack))
		{
			/* EC in GC6 status!! */
			if (IS_MASK_SET(u8SMBus3_Flag1, F_Poll_GPU))
			{
				/* EC not ready leave GC6 */
			}
			else
			{
				/* EC ready leave GC6 */
				CLEAR_MASK(u8SYS_MISC3,nv_gc6_ack);
			}
		}
		else
		{
			/* EC ready leave GC6 status!! */
			;
		}
	}
}
#if (INTEL_DPTF_SUPPORT)
/*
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
				//	ECQEvent(Q_DPTF_CHECK, SCIMODE_NORMAL);      /* Q87 */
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
/*
 * DPTF Interrupt Service Routine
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
#if (PROJECT_PLATFORM == ENVY_ARL_DIS) // For GPU Sku. TM4

		if (((u8THERMISTOR3_TEMP > u8SENSOR1_PSV_TRIP1) && (u8SENSOR1_PSV_TRIP1 != 0))
				|| ((u8THERMISTOR3_TEMP < u8SENSOR1_PSV_TRIP0) && (u8SENSOR1_PSV_TRIP0 != 0)))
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

#if (PROJECT_PLATFORM == ENVY_ARL_DIS) // For GPU Sku.

		/* Sensor 3 for GPU */
		if ((u8GPU_TEMP > u8SENSOR3_PSV_TRIP1 && u8SENSOR3_PSV_TRIP1 != 0)
				|| (u8GPU_TEMP < u8SENSOR3_PSV_TRIP0 && u8SENSOR3_PSV_TRIP0 != 0))
		{
			SET_MASK(u8HP_WMI0, sensor_act3);
			ECQEvent(Q_DPTF_EVENT, SCIMODE_NORMAL); // QF1
		}

#endif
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

void ECNotifyDTT(void)
{
	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in) && (u8SMART_ADAPTER_STATUS != ADP_WMI_Regular))
	{
		SET_MASK(u8DTTStatus, DTT_AdaterSmallThan65W);
	}
	else
	{
		CLEAR_MASK(u8DTTStatus, DTT_AdaterSmallThan65W);
	}

	if (IS_MASK_SET(u8POWER_FLAG1, adapter_in))	// AC plug in
	{
		if ((u8THERMAL_MODE & 0x0F) == performance_mode)
		{
			if (u8BAT1_RSOC < HP_DTT_RSOC_20)
			{
				// u8DTTStatus = 13;		// bit0 set
				SET_MASK(u8DTTStatus, HP_DTT_RSOC_Small_20);
			}
			else if (u8BAT1_RSOC > HP_DTT_RSOC_25)
			{
				// u8DTTStatus = 12;		// bit0 clear
				CLEAR_MASK(u8DTTStatus, HP_DTT_RSOC_Small_20);
			}
			else
			{
			}
		}
	}
	else										// DC mode
	{
		if (u8BAT1_RSOC < HP_DTT_RSOC_20)
		{
			// u8DTTStatus = 13;
			SET_MASK(u8DTTStatus, HP_DTT_RSOC_Small_20);
		}
		else if (u8BAT1_RSOC > HP_DTT_RSOC_25)
		{
			// u8DTTStatus = 12;
			CLEAR_MASK(u8DTTStatus, HP_DTT_RSOC_Small_20);
		}
		else
		{
		}
	}

	if (u8DTTStatus != u8DTTStatusBack)
	{
		u8DTTStatusBack = u8DTTStatus;
		ECQEvent(Q_ChangeDTT, SCIMODE_NORMAL);
	}
}

#endif
/*
 * End
 */