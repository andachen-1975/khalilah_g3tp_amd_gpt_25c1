/*-----------------------------------------------------------------------------
 * TITLE: OEM_ADAPTER.C
 *
 * Copyright (c) 2025 Quanta Computer Inc. All rights reserved.
 *
 * This file is part of the OEM Adapter module.
 * Unauthorized copying or distribution of this file, via any medium, is strictly prohibited.
 * Proprietary and confidential.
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

/**
 * @brief Handles the system behavior when the AC adapter is unplugged.
 *
 * This function is called when the AC adapter is unplugged from the system.
 * It decrements the AC/DC PROCHOT timer (`u8DC_Prochot_Time`) if it is not zero.
 * When the timer reaches zero, it clears the corresponding PROCHOT cause flags
 * for both CPU and GPU, indicating that the AC/DC event and GPU AC to DC event
 * have ended. If the `ACOut_NoProchot` macro is defined, it also sets or resets
 * related system variables (`u8OCP_DPLX`, `u8SYS_DPLX`, `u8SYS_DPLX_MIN`)
 * to manage system power limits or protections after AC plug-out.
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


/**
 * @brief Handles the adapter output protection method.
 *
 * This function sets the protection timer and manages system duplex mode and
 * PROCHOT (processor hot) causes based on whether AC output protection is enabled.
 * - If ACOut_NoProchot is defined, sets system duplex mode to 3.
 * - Otherwise, sets the CPU PROCHOT cause for AC/DC events.
 *   If the discrete GPU is enabled, also sets the GPU PROCHOT cause for AC to DC events.
 * 
 * The function use for light loading system when AC adapter remove
 *
 * Global Variables Modified:
 * - u8DC_Prochot_Time: Set to K_AC_DC_PROCHOT_TIME.
 * - u8SYS_DPLX, u8SYS_DPLX_MIN: Set to 3 if ACOut_NoProchot is defined.
 * - u8CPU_Prochot_Cause: AC_DC_Event mask set if ACOut_NoProchot is not defined.
 * - u8GPU_Prochot_Cause: GPU_AC_TO_DC mask set if discrete GPU is enabled.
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

/**
 * @brief Activates protection mechanisms when a heavy load is detected during AC to DC transition.
 *
 * This function sets the AC/DC PROCHOT timer, triggers the PCH PROCHOT signal,
 * and records the AC/DC event as the cause for CPU PROCHOT. If the discrete GPU
 * is enabled, it also triggers the GPU PROCHOT signal and records the GPU AC to DC
 * event as the cause for GPU PROCHOT.
 * 
 * The function use in harvy loading system whne adapter plug out protection
 *
 * Global Variables Modified:
 * - u8DC_Prochot_Time: Set to K_AC_DC_PROCHOT_TIME.
 * - u8CPU_Prochot_Cause: AC_DC_Event mask is set.
 * - u8GPU_Prochot_Cause: GPU_AC_TO_DC mask is set (if dGPU enabled).
 *
 * Side Effects:
 * - May assert PROCHOT signals to CPU and GPU.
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


/**
 * @brief Invokes the adapter output protection method if the system is in S0 state.
 *
 * This function checks if the system is currently in the S0 power state (fully powered on).
 * If so, it calls the AdapterOutProtectMethod() to apply output protection to the adapter.
 *
 * @note The function relies on the external variable or macro 'SystemIsS0' to determine the system state.
 */
void HookAdapterOutProtection(void)
{
	if (SystemIsS0)
	{
#if (PROJECT_PLATFORM == OMEN_G3V)

		if (IS_MASK_CLEAR(u8EVENT_PENDING,evt_ac_dc_change))
		{
			HeavyLoadAdapterOutProtectMethod();
		}

#else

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

#endif
	}
}

/**
 * @brief Hook function for PD adapter input protection.
 *
 * This function is intended to handle protection mechanisms when the system is in the S0 power state.
 * Currently, the implementation is empty and serves as a placeholder for future logic.
 *
 * @note The function checks if the system is in the S0 state using the SystemIsS0 condition.
 */
void HookPdAdapterInProtection(void)
{
	if (SystemIsS0)
	{
#if (PROJECT_PLATFORM == OMEN_G3V)
		u8OCP_DPLX = (u8DPLX_MAX - 1);
		HeavyLoadAdapterOutProtectMethod();
#else

		if (u8Board_Id == APU_KRK_STX_TI_PD_GN22)
		{
			HeavyLoadAdapterOutProtectMethod();
		}

#endif
	}
}

/**
 * @brief Hook function for Barrel Out Protection.
 *
 * This function is intended to be called to handle or hook into the barrel out protection mechanism.
 * Currently, it checks if the system is in S0 state (SystemIsS0) and provides a placeholder for
 * further implementation when this condition is met.
 *
 * @note The function body is currently empty and should be implemented as needed.
 */
void HookBarrelOutProtection(void)
{
	UINT16 chargecurrent = 0;

	if (SystemIsS0)
	{
#if (PROJECT_PLATFORM == OMEN_G3V)
		u8OCP_DPLX = (u8DPLX_MAX - 1);
		SET_MASK(u8EVENT_PENDING,evt_ac_dc_change);
		HeavyLoadAdapterOutProtectMethod();
#else

		if (u8Board_Id == APU_KRK_STX_TI_PD_GN22)
		{
			u8OCP_DPLX = (u8DPLX_MAX - 1);
			SET_MASK(u8EVENT_PENDING,evt_ac_dc_change);
			HeavyLoadAdapterOutProtectMethod();
		}

#endif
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
