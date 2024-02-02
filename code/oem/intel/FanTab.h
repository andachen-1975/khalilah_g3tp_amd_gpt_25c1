/*-----------------------------------------------------------------------------
 * TITLE: FanTab.h
 *
 * Author : Charles Yu
 *
 * Note :
 *        (1) Thermal table by individual project requirements
 *---------------------------------------------------------------------------*/
#ifndef FANTAB_H
#define FANTAB_H
//===========================================================================
//              Fan table 1
//===========================================================================



const thermal ThermalTable1_RPL_15W_UMA[] = // RPL 15W UMA
{
	{  0, 99,  46,  0, 25,  0  }, // Level 0
	{  0, 99,  50, 44, 27,  0  }, // Level 1
	{  0, 99,  54, 48, 30,  0  }, // Level 2
	{  0, 99,  57, 52, 34,  0  }, // Level 3
	{ 70, 64,  68, 55, 38,  0  }, // Level 4
	{ 80, 68,  70, 63, 42,  0  }, // Level 5
	{ 86, 76,  74, 64, 46,  0  }, // Level 6
	{127, 82, 127, 72, 48,  0  }, // Level 7
	{  0,  0,   0,  0,  0,  0  }, // Level 8
	{  0,  0,   0,  0,  0,  0  }, // Level 9
	{  0,  0,   0,  0,  0,  0  }, // Level 10
	{  0,  0,   0,  0,  0,  0  }, // Level 11
};

const thermal ThermalTable1_RPL_15W_UMA_Backlit[] = // RPL 15W UMA with KB backlit //check
{
	{  0, 99,  46,  0, 25,  0  }, // Level 0
	{  0, 99,  50, 44, 27,  0  }, // Level 1
	{  0, 99,  54, 48, 30,  0  }, // Level 2
	{  0, 99,  57, 52, 34,  0  }, // Level 3
	{ 70, 64,  68, 55, 38,  0  }, // Level 4
	{ 80, 68,  70, 63, 42,  0  }, // Level 5
	{ 86, 76,  74, 64, 46,  0  }, // Level 6
	{127, 82, 127, 72, 48,  0  }, // Level 7
	{  0,  0,   0,  0,  0,  0  }, // Level 8
	{  0,  0,   0,  0,  0,  0  }, // Level 9
	{  0,  0,   0,  0,  0,  0  }, // Level 10
	{  0,  0,   0,  0,  0,  0  }, // Level 11
};

const thermal ThermalTable1_RPL_28W_UMA[] = // RPL 28W UMA //check
{
	{  0, 99,  46,  0, 25, 34  }, // Level 0
	{  0, 99,  50, 44, 25, 34  }, // Level 1
	{  0, 99,  54, 48, 25, 37  }, // Level 2
	{  0, 99,  56, 52, 25, 41  }, // Level 3
	{ 65, 61,  58, 54, 38, 42  }, // Level 4
	{ 70, 63,  60, 56, 40, 46  }, // Level 5
	{ 72, 68,  62, 58, 49, 46  }, // Level 6
	{ 74, 70,  64, 60, 55, 51  }, // Level 7
	{ 76, 72,  66, 62, 59, 55  }, // Level 8
	{127, 74, 127, 64, 64, 60  }, // Level 9
	{  0,  0,   0,  0,  0,  0  }, // Level 10
	{  0,  0,   0,  0,  0,  0  }, // Level 11
};

const thermal cThermalTable1_RPL_28W_UMA_Backlit[] = // RPL 28W UMA with KB backlit //check
{
	{  0, 99,  46,  0, 25,  0  }, // Level 0
	{  0, 99,  50, 44, 27,  0  }, // Level 1
	{  0, 99,  54, 48, 30,  0  }, // Level 2
	{  0, 99,  57, 52, 34,  0  }, // Level 3
	{ 70, 64,  68, 55, 38,  0  }, // Level 4
	{ 80, 68,  70, 63, 42,  0  }, // Level 5
	{ 86, 76,  74, 64, 46,  0  }, // Level 6
	{127, 82, 127, 72, 48,  0  }, // Level 7
	{  0,  0,   0,  0,  0,  0  }, // Level 8
	{  0,  0,   0,  0,  0,  0  }, // Level 9
	{  0,  0,   0,  0,  0,  0  }, // Level 10
	{  0,  0,   0,  0,  0,  0  }, // Level 11
};

const thermal ThermalTable1_RPL_15W_DIS[] = // RPL 15W DIS //check
{
	{  0, 99,  46,  0, 30, 28  }, // Level 0
	{  0, 99,  50, 44, 30, 28  }, // Level 1
	{  0, 99,  54, 48, 33, 28  }, // Level 2
	{  0, 99,  56, 52, 36, 34  }, // Level 3
	{ 65, 61,  58, 54, 37, 39  }, // Level 4
	{ 70, 63,  60, 56, 40, 42  }, // Level 5
	{ 72, 68,  62, 58, 44, 41  }, // Level 6
	{ 74, 70,  64, 60, 50, 48  }, // Level 7
	{ 76, 72,  66, 62, 56, 53  }, // Level 8
	{127, 74, 127, 64, 60, 57  }, // Level 9
	{  0,  0,   0,  0,  0,  0  }, // Level 10
	{  0,  0,   0,  0,  0,  0  }, // Level 11
};

const thermal ThermalTable1_RPL_15W_DIS_Backlit[] = // RPL 15W DIS with KB backlit //check
{
	{  0, 99,  46,  0, 30, 28  }, // Level 0
	{  0, 99,  50, 44, 30, 28  }, // Level 1
	{  0, 99,  54, 48, 33, 28  }, // Level 2
	{  0, 99,  56, 52, 36, 34  }, // Level 3
	{ 65, 61,  58, 54, 37, 39  }, // Level 4
	{ 70, 63,  60, 56, 40, 42  }, // Level 5
	{ 72, 68,  62, 58, 44, 41  }, // Level 6
	{ 74, 70,  64, 60, 50, 48  }, // Level 7
	{ 76, 72,  66, 62, 56, 53  }, // Level 8
	{127, 74, 127, 64, 60, 57  }, // Level 9
	{  0,  0,   0,  0,  0,  0  }, // Level 10
	{  0,  0,   0,  0,  0,  0  }, // Level 11
};

const thermal ThermalTable1_ADL_N_6W_UMA[] = // ADL-N 6W UMA //check
{
	{  0, 99,  52,  0, 25,  0  }, // Level 0
	{  0, 99,  54, 48, 29,  0  }, // Level 1
	{  0, 99,  56, 53, 33,  0  }, // Level 2
	{  0, 99,  58, 55, 35,  0  }, // Level 3
	{ 66, 64,  60, 57, 37,  0  }, // Level 4
	{ 80, 68,  62, 59, 40,  0  }, // Level 5
	{ 86, 76,  64, 61, 42,  0  }, // Level 6
	{127, 82, 127, 63, 43,  0  }, // Level 7
	{  0,  0,   0,  0,  0,  0  }, // Level 8
	{  0,  0,   0,  0,  0,  0  }, // Level 9
	{  0,  0,   0,  0,  0,  0  }, // Level 10
	{  0,  0,   0,  0,  0,  0  }, // Level 11
};

const thermal ThermalTable1_ADL_N_6W_UMA_Backlit[] = // ADL-N 6W UMA with KB backlit //check
{
	{  0, 99,  46,  0, 25,  0  }, // Level 0
	{  0, 99,  50, 44, 27,  0  }, // Level 1
	{  0, 99,  54, 48, 30,  0  }, // Level 2
	{  0, 99,  57, 52, 34,  0  }, // Level 3
	{ 70, 64,  68, 55, 38,  0  }, // Level 4
	{ 80, 68,  70, 63, 42,  0  }, // Level 5
	{ 86, 76,  74, 64, 46,  0  }, // Level 6
	{127, 82, 127, 72, 48,  0  }, // Level 7
	{  0,  0,   0,  0,  0,  0  }, // Level 8
	{  0,  0,   0,  0,  0,  0  }, // Level 9
	{  0,  0,   0,  0,  0,  0  }, // Level 10
	{  0,  0,   0,  0,  0,  0  }, // Level 11
};

const thermal ThermalTable1_ADL_N_15W_UMA[] = // ADL-N 15W UMA //check
{
	{  0, 99,  52,  0, 25,  0  }, // Level 0
	{  0, 99,  54, 48, 29,  0  }, // Level 1
	{  0, 99,  56, 53, 33,  0  }, // Level 2
	{  0, 99,  58, 55, 35,  0  }, // Level 3
	{ 66, 64,  60, 57, 37,  0  }, // Level 4
	{ 80, 68,  72, 59, 40,  0  }, // Level 5
	{ 86, 76,  76, 66, 42,  0  }, // Level 6
	{127, 82, 127, 72, 43,  0  }, // Level 7
	{  0,  0,   0,  0,  0,  0  }, // Level 8
	{  0,  0,   0,  0,  0,  0  }, // Level 9
	{  0,  0,   0,  0,  0,  0  }, // Level 10
	{  0,  0,   0,  0,  0,  0  }, // Level 11
};

const thermal ThermalTable1_ADL_N_15W_UMA_Backlit[] = // ADL-N 15W UMA with KB backlit //check
{
	{  0, 99,  46,  0, 25,  0  }, // Level 0
	{  0, 99,  50, 44, 27,  0  }, // Level 1
	{  0, 99,  54, 48, 30,  0  }, // Level 2
	{  0, 99,  57, 52, 34,  0  }, // Level 3
	{ 70, 64,  68, 55, 38,  0  }, // Level 4
	{ 80, 68,  70, 63, 42,  0  }, // Level 5
	{ 86, 76,  74, 64, 46,  0  }, // Level 6
	{127, 82, 127, 72, 48,  0  }, // Level 7
	{  0,  0,   0,  0,  0,  0  }, // Level 8
	{  0,  0,   0,  0,  0,  0  }, // Level 9
	{  0,  0,   0,  0,  0,  0  }, // Level 10
	{  0,  0,   0,  0,  0,  0  }, // Level 11
};

//===========================================================================
//              Fan table 2
//===========================================================================
const thermal ThermalTable2_RPL_15W_UMA[] = // RPL 15W UMA //check
{
	{  0,  0,   0,  0,  0,  0  }, // Level 0
	{  0,  0,   0,  0,  0,  0  }, // Level 1
	{  0,  0,   0,  0,  0,  0  }, // Level 2
	{  0,  0,   0,  0,  0,  0  }, // Level 3
	{  0,  0,   0,  0,  0,  0  }, // Level 4
	{  0,  0,   0,  0,  0,  0  }, // Level 5
	{  0,  0,   0,  0,  0,  0  }, // Level 6
	{  0,  0,   0,  0,  0,  0  }, // Level 7
	{  0,  0,   0,  0,  0,  0  }, // Level 8
	{  0,  0,   0,  0,  0,  0  }, // Level 9
	{  0,  0,   0,  0,  0,  0  }, // Level 10
	{  0,  0,   0,  0,  0,  0  }, // Level 11
};

const thermal ThermalTable2_RPL_15W_UMA_Backlit[] = // RPL 15W UMA with KB backlit //check
{
	{  0,  0,   0,  0,  0,  0  }, // Level 0
	{  0,  0,   0,  0,  0,  0  }, // Level 1
	{  0,  0,   0,  0,  0,  0  }, // Level 2
	{  0,  0,   0,  0,  0,  0  }, // Level 3
	{  0,  0,   0,  0,  0,  0  }, // Level 4
	{  0,  0,   0,  0,  0,  0  }, // Level 5
	{  0,  0,   0,  0,  0,  0  }, // Level 6
	{  0,  0,   0,  0,  0,  0  }, // Level 7
	{  0,  0,   0,  0,  0,  0  }, // Level 8
	{  0,  0,   0,  0,  0,  0  }, // Level 9
	{  0,  0,   0,  0,  0,  0  }, // Level 10
	{  0,  0,   0,  0,  0,  0  }, // Level 11
};

const thermal ThermalTable2_RPL_28W_UMA[] = // RPL 28W UMA //check
{
	{  0,  0,   0,  0,  0,  0  }, // Level 0
	{  0,  0,   0,  0,  0,  0  }, // Level 1
	{  0,  0,   0,  0,  0,  0  }, // Level 2
	{  0,  0,   0,  0,  0,  0  }, // Level 3
	{  0,  0,   0,  0,  0,  0  }, // Level 4
	{  0,  0,   0,  0,  0,  0  }, // Level 5
	{  0,  0,   0,  0,  0,  0  }, // Level 6
	{  0,  0,   0,  0,  0,  0  }, // Level 7
	{  0,  0,   0,  0,  0,  0  }, // Level 8
	{  0,  0,   0,  0,  0,  0  }, // Level 9
	{  0,  0,   0,  0,  0,  0  }, // Level 10
	{  0,  0,   0,  0,  0,  0  }, // Level 11
};

const thermal ThermalTable2_RPL_28W_UMA_Backlit[] = // RPL 28W UMA with KB backlit //check
{
	{  0,  0,   0,  0,  0,  0  }, // Level 0
	{  0,  0,   0,  0,  0,  0  }, // Level 1
	{  0,  0,   0,  0,  0,  0  }, // Level 2
	{  0,  0,   0,  0,  0,  0  }, // Level 3
	{  0,  0,   0,  0,  0,  0  }, // Level 4
	{  0,  0,   0,  0,  0,  0  }, // Level 5
	{  0,  0,   0,  0,  0,  0  }, // Level 6
	{  0,  0,   0,  0,  0,  0  }, // Level 7
	{  0,  0,   0,  0,  0,  0  }, // Level 8
	{  0,  0,   0,  0,  0,  0  }, // Level 9
	{  0,  0,   0,  0,  0,  0  }, // Level 10
	{  0,  0,   0,  0,  0,  0  }, // Level 11
};

const thermal ThermalTable2_RPL_15W_DIS[] = // RPL 15W DIS //check
{
	{ 62, 99,   0, 99, 44, 41  }, // Level 0
	{ 64, 58,   0, 99, 50, 48  }, // Level 1
	{ 66, 60,   0, 99, 56, 53  }, // Level 2
	{ 90, 62,   0, 99, 60, 57  }, // Level 3
	{  0,  0,   0,  0,  0,  0  }, // Level 4
	{  0,  0,   0,  0,  0,  0  }, // Level 5
	{  0,  0,   0,  0,  0,  0  }, // Level 6
	{  0,  0,   0,  0,  0,  0  }, // Level 7
	{  0,  0,   0,  0,  0,  0  }, // Level 8
	{  0,  0,   0,  0,  0,  0  }, // Level 9
	{  0,  0,   0,  0,  0,  0  }, // Level 10
	{  0,  0,   0,  0,  0,  0  }, // Level 11
};

const thermal ThermalTable2_RPL_15W_DIS_Backlit[] = // RPL 15W DIS with KB backlit //check
{
	{ 62, 99,   0, 99, 44, 41  }, // Level 0
	{ 64, 58,   0, 99, 50, 48  }, // Level 1
	{ 66, 60,   0, 99, 56, 53  }, // Level 2
	{ 90, 62,   0, 99, 60, 57  }, // Level 3
	{  0,  0,   0,  0,  0,  0  }, // Level 4
	{  0,  0,   0,  0,  0,  0  }, // Level 5
	{  0,  0,   0,  0,  0,  0  }, // Level 6
	{  0,  0,   0,  0,  0,  0  }, // Level 7
	{  0,  0,   0,  0,  0,  0  }, // Level 8
	{  0,  0,   0,  0,  0,  0  }, // Level 9
	{  0,  0,   0,  0,  0,  0  }, // Level 10
	{  0,  0,   0,  0,  0,  0  }, // Level 11
};

const thermal ThermalTable2_ADL_N_6W_UMA[] = // ADL-N 6W UMA //check
{
	{  0,  0,   0,  0,  0,  0  }, // Level 0
	{  0,  0,   0,  0,  0,  0  }, // Level 1
	{  0,  0,   0,  0,  0,  0  }, // Level 2
	{  0,  0,   0,  0,  0,  0  }, // Level 3
	{  0,  0,   0,  0,  0,  0  }, // Level 4
	{  0,  0,   0,  0,  0,  0  }, // Level 5
	{  0,  0,   0,  0,  0,  0  }, // Level 6
	{  0,  0,   0,  0,  0,  0  }, // Level 7
	{  0,  0,   0,  0,  0,  0  }, // Level 8
	{  0,  0,   0,  0,  0,  0  }, // Level 9
	{  0,  0,   0,  0,  0,  0  }, // Level 10
	{  0,  0,   0,  0,  0,  0  }, // Level 11
};

const thermal ThermalTable2_ADL_N_6W_UMA_Backlit[] = // ADL-N 6W UMA with KB backlit //check
{
	{  0,  0,   0,  0,  0,  0  }, // Level 0
	{  0,  0,   0,  0,  0,  0  }, // Level 1
	{  0,  0,   0,  0,  0,  0  }, // Level 2
	{  0,  0,   0,  0,  0,  0  }, // Level 3
	{  0,  0,   0,  0,  0,  0  }, // Level 4
	{  0,  0,   0,  0,  0,  0  }, // Level 5
	{  0,  0,   0,  0,  0,  0  }, // Level 6
	{  0,  0,   0,  0,  0,  0  }, // Level 7
	{  0,  0,   0,  0,  0,  0  }, // Level 8
	{  0,  0,   0,  0,  0,  0  }, // Level 9
	{  0,  0,   0,  0,  0,  0  }, // Level 10
	{  0,  0,   0,  0,  0,  0  }, // Level 11
};

const thermal ThermalTable2_ADL_N_15W_UMA[] = // ADL-N 15W UMA //check
{
	{  0,  0,   0,  0,  0,  0  }, // Level 0
	{  0,  0,   0,  0,  0,  0  }, // Level 1
	{  0,  0,   0,  0,  0,  0  }, // Level 2
	{  0,  0,   0,  0,  0,  0  }, // Level 3
	{  0,  0,   0,  0,  0,  0  }, // Level 4
	{  0,  0,   0,  0,  0,  0  }, // Level 5
	{  0,  0,   0,  0,  0,  0  }, // Level 6
	{  0,  0,   0,  0,  0,  0  }, // Level 7
	{  0,  0,   0,  0,  0,  0  }, // Level 8
	{  0,  0,   0,  0,  0,  0  }, // Level 9
	{  0,  0,   0,  0,  0,  0  }, // Level 10
	{  0,  0,   0,  0,  0,  0  }, // Level 11
};

const thermal ThermalTable2_ADL_N_15W_UMA_Backlit[] = // ADL-N 15W UMA with KB backlit //check
{
	{  0,  0,   0,  0,  0,  0  }, // Level 0
	{  0,  0,   0,  0,  0,  0  }, // Level 1
	{  0,  0,   0,  0,  0,  0  }, // Level 2
	{  0,  0,   0,  0,  0,  0  }, // Level 3
	{  0,  0,   0,  0,  0,  0  }, // Level 4
	{  0,  0,   0,  0,  0,  0  }, // Level 5
	{  0,  0,   0,  0,  0,  0  }, // Level 6
	{  0,  0,   0,  0,  0,  0  }, // Level 7
	{  0,  0,   0,  0,  0,  0  }, // Level 8
	{  0,  0,   0,  0,  0,  0  }, // Level 9
	{  0,  0,   0,  0,  0,  0  }, // Level 10
	{  0,  0,   0,  0,  0,  0  }, // Level 11
};

#endif

