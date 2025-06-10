/*-----------------------------------------------------------------------------
 * TITLE: OEM_ANX74XX.C
 *
 * Author :
 *
 * The file allows to insert assembly code.
 *---------------------------------------------------------------------------*/
/* Include all header file */
#include "..\include.h"
#include "oem_include.h"

/*-----------------------------------------------------------------------------
 * Local Parameter Process Definition
 *---------------------------------------------------------------------------*/
#define DEBUG_ADAPTER                	FALSE

/*-----------------------------------------------------------------------------
 * Depends on parameter definition
 *---------------------------------------------------------------------------*/
#if (DEBUG_ADAPTER)
	#define AdpRamDebug(x)          	RamDebug(x)
#else
	#define AdpRamDebug(x)          	{}
#endif

/*
 * Reduce power consumption when power adapter plug out
 */
void SystemPowerInACPlugOut(void)		// [CHECKED]
{
	if (u8DC_Prochot_Time != 0)
	{
		/* AC Adapter Plug-out*/
		u8DC_Prochot_Time--;

		if (u8DC_Prochot_Time == 0)
		{
			CLEAR_MASK(u8CPU_Prochot_Cause, AC_DC_Event);
			CLEAR_MASK(u8GPU_Prochot_Cause, GPU_AC_TO_DC);
#ifdef ACOut_NoProchot
			u8OCP_DPLX = 3;
			u8SYS_DPLX = 0;
			u8SYS_DPLX_MIN = 0;
#endif
		}
	}
}

/*
 * The normal loading of adapter out protection
 */
void AdapterOutProtectMethod(void)
{
	u8DC_Prochot_Time = K_AC_DC_PROCHOT_TIME;
#ifdef ACOut_NoProchot
	u8SYS_DPLX = 3;
	u8SYS_DPLX_MIN = 3;
#else
	SET_MASK(u8CPU_Prochot_Cause, AC_DC_Event);

	if (IS_MASK_SET(u8SYS_MISC1, dgpu_en))
	{
		SET_MASK(u8GPU_Prochot_Cause,GPU_AC_TO_DC);
	}

#endif
}

/*
 * The normal loading of adapter out protection
 */
void HeavyLoadAdapterOutProtectMethod(void)
{
	u8DC_Prochot_Time = K_AC_DC_PROCHOT_TIME;
	PCH_PROCHOT_ON();
	SET_MASK(u8CPU_Prochot_Cause, AC_DC_Event);

	if (IS_MASK_SET(u8SYS_MISC1, dgpu_en))
	{
		GPU_PROCHOT_ON();
		SET_MASK(u8GPU_Prochot_Cause,GPU_AC_TO_DC);
	}
}


/*
 * The AC adapter plug-out protection
 */
void HookAdapterOutProtection(void)
{
	if (SystemIsS0)
	{
		AdapterOutProtectMethod();
	}
}

/*
 * The PD adapter plug-in protection
 */
void HookPdAdapterInProtection(void)
{
	if (SystemIsS0)
	{
	}
}

/*
 * The AC adapter plug-out protection
 */
void HookBarrelOutProtection(void)
{
	if (SystemIsS0)
	{
	}
}
