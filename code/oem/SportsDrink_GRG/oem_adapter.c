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
	u8DC_Prochot_Time = K_AC_DC_PROCHOT_TIME;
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
		if (u8Board_Id == APU_KRK_STX_TI_PD_GN22)
		{
			if (IS_MASK_CLEAR(u8EVENT_PENDING,evt_ac_dc_change))
			{
				HeavyLoadAdapterOutProtectMethod();
			}
		}
		else
		{
			AdapterOutProtectMethod();
		}
	}
}

/*
 * The PD adapter plug-in protection
 */
void HookPdAdapterInProtection(void)
{
	if (SystemIsS0)
	{
		if (u8Board_Id == APU_KRK_STX_TI_PD_GN22)
		{
			HeavyLoadAdapterOutProtectMethod();
		}
	}
}

/*
 * The AC adapter plug-out protection
 */
void HookBarrelOutProtection(void)
{
	UINT16 chargecurrent = 0;

	if (SystemIsS0)
	{
		if (u8Board_Id == APU_KRK_STX_TI_PD_GN22)
		{
			u8OCP_DPLX = (u8DPLX_MAX - 1);
			SET_MASK(u8EVENT_PENDING,evt_ac_dc_change);
			HeavyLoadAdapterOutProtectMethod();
		}

		/* [SIO2377024]
		 * When barrel plug out, battery charger input current and charging current
		 * setting keep as barrel power. if battery cap < 50% and charging current
		 * up to 1C (8A), the PD adapter will over current protect.
		 *
		 * Set charging current = 0, after barrel plug-out to reduce power of charger
		 * EC will redetect system power and configure charger for PD adapter.
		 */
		bRWSMBus(Charger_SMBusCh, SMbusWW, Charger_Addr, SBC_C_CHG_I, (UINT8 *) &chargecurrent, 0);
	}
}
