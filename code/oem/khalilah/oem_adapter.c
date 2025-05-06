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
		}
	}
}


/*
 * The normal loading of adapter out protection
 */
void AdapterOutProtectMethod(void)
{
#if (PROJECT_PLATFORM == OMEN_G3V)
	u8DC_Prochot_Time = K_AC_DC_PROCHOT_TIME_G3V;
#else
	u8DC_Prochot_Time = K_AC_DC_PROCHOT_TIME;
#endif
	SET_MASK(u8CPU_Prochot_Cause, AC_DC_Event);

	if (IS_MASK_SET(u8SYS_MISC1, dgpu_en))
	{
		SET_MASK(u8GPU_Prochot_Cause,GPU_AC_TO_DC);
	}
}

/*
 * The normal loading of adapter out protection
 */
void HeavyLoadAdapterOutProtectMethod(void)
{
#if (PROJECT_PLATFORM == OMEN_G3V)
	u8DC_Prochot_Time = K_AC_DC_PROCHOT_TIME_G3V;
#else
	u8DC_Prochot_Time = K_AC_DC_PROCHOT_TIME;
#endif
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
#if (PROJECT_PLATFORM == OMEN_G3V)
		HeavyLoadAdapterOutProtectMethod();
#else

		if (u8Board_Id == KRK_STX_CPU_TI_PD_GN22)
		{
			HeavyLoadAdapterOutProtectMethod();
		}
		else
		{
			AdapterOutProtectMethod();
		}

#endif
	}
}

/*
 * The PD adapter plug-in protection
 */
void HookPdAdapterInProtection(void)
{
	if (SystemIsS0)
	{
#if (PROJECT_PLATFORM == OMEN_G3V)
		u8OCP_DPLX = (u8DPLX_MAX - 1);
		HeavyLoadAdapterOutProtectMethod();
#else

		if (u8Board_Id == KRK_STX_CPU_TI_PD_GN22)
		{
			HeavyLoadAdapterOutProtectMethod();
		}

#endif
	}
}

/*
 * The AC adapter plug-out protection
 */
void HookBarrelOutProtection(void)
{
	if (SystemIsS0)
	{
#if (PROJECT_PLATFORM == OMEN_G3V)
		u8OCP_DPLX = (u8DPLX_MAX - 1);
		SET_MASK(u8EVENT_PENDING,evt_ac_dc_change);
		HeavyLoadAdapterOutProtectMethod();
#else

		if (u8Board_Id == KRK_STX_CPU_TI_PD_GN22)
		{
			HeavyLoadAdapterOutProtectMethod();
		}

#endif
	}
}
