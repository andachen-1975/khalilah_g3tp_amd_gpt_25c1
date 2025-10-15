
#ifndef OEM_OCP_H
#define OEM_OCP_H
/*
 * battery OCP setting
 * for X360 NB
 */
#define BatOCP_ReleaseConstant  4

#define	ps_init					0
#define ps_reload				1
#define ps_clear				2
#define ps_adp_light			3
#define ps_balance				4

/*
 * Define Dynamic_PL1 setting
 */

/*
 * OCP Dynamic PL1 fucntion
 */
#define DPLX_STEP_UP             		0x01
#define DPLX_STEP_DOWN             		0x02
#define DPLX_SET_RESET            		0x03
#define DPLX_SET_ERROR            		0x04
#define DPLX_SET_DONE            		0x05
#define DPLX_SET_LOWEST             	0x06
#define DPLX_SET_FIXED              	0x07
#define DPLX_SET_POWER_STATE       		0x08

#if (PROJECT_PLATFORM == ENVY_ARL_DIS)
	#define DPLX_INITIAL					0x00	// 100W/90W (Balanced)
	#define DPLX_PERFORMANCE				0x00	// 100W/90W (Perforance)
	#define DPLX_DC_MODE					0x00
	#define DPLX_BALANCE					0x00
	#define DPLX_NO_OGH_HPCC				0x02
	#define DPLX_AC_LIGHT					0x02
	#define DPLX_AC_SAFETY					0x03
	#ifdef SUP_PROT_NVDC
		#define DPLX_PROT_NVDC				0x02
	#endif
#elif (PROJECT_PLATFORM == ENVY_ARL_UMA_14)
	//--- 45W ----
	#define DPLX_INITIAL					0x00	// 100W/90W (Balanced)
	#define DPLX_PERFORMANCE				0x00	// 100W/90W (Perforance)
	#define DPLX_DC_MODE					0x00
	#define DPLX_BALANCE					0x00
	#define DPLX_NO_OGH_HPCC				0x02
	#define DPLX_AC_LIGHT					0x03
	#define DPLX_AC_LIGHT_65W				0x02
	#define DPLX_AC_SAFETY					0x03
	#ifdef SUP_PROT_NVDC
		#define DPLX_PROT_NVDC				0x01
	#endif
	//--- 15W ----
	#define DPLX_INITIAL_15W				0x00	// 100W/90W (Balanced)
	#define DPLX_PERFORMANCE_15W			0x00	// 100W/90W (Perforance)
	#define DPLX_AC_LIGHT_15W				0x00
#elif (PROJECT_PLATFORM == ENVY_RPL_14)
	#define DPLX_INITIAL					0x00	// 100W/90W (Balanced)
	#define DPLX_PERFORMANCE				0x00	// 100W/90W (Perforance)
	#define DPLX_DC_MODE					0x00
	#define DPLX_BALANCE					0x00
	#define DPLX_NO_OGH_HPCC				0x02
	#define DPLX_AC_LIGHT					0x03
	#define DPLX_AC_LIGHT_65W				0x02
	#define DPLX_AC_SAFETY					0x03
	#ifdef SUP_PROT_NVDC
		#define DPLX_PROT_NVDC				0x01
	#endif
#else //(PROJECT_PLATFORM == ENVY_ARL_UMA) (PROJECT_PLATFORM == ENVY_RPL)
	#define DPLX_INITIAL					0x00	// 100W/90W (Balanced)
	#define DPLX_PERFORMANCE				0x00	// 100W/90W (Perforance)
	#define DPLX_DC_MODE					0x00
	#define DPLX_BALANCE					0x00
	#define DPLX_NO_OGH_HPCC				0x02
	#define DPLX_AC_LIGHT					0x03
	#define DPLX_AC_LIGHT_65W				0x02
	#define DPLX_AC_SAFETY					0x03
	#ifdef SUP_PROT_NVDC
		#define DPLX_PROT_NVDC				0x01
	#endif
#endif

#define DPLX_DC_LOWER_40				0x03
#define DPLX_DC_LOW_TEMP				0x04
#ifndef SEPARATE_POWER_LIMIT
	#define DPLX_MAX_PSTATE					0x05
#endif

#ifdef SUP_Low_Power_OCP
	#define AC_BAT_OCP_LOW_STEP			30	// 30%
	#define AC_BAT_OCP_LOW_R_STEP		40	// 40%
#endif

extern void SetBatOCPLimit(void);
extern void AverageSystemPower(UINT16 sys_w, UINT8 sys_i);

#if (TYPEC_PD_CHARGER)
	extern void SetPDAdpOcpMode(void);
#endif

extern void SystemPowerManager(void);
extern void HandleAdapterModePower(void);
extern void HandleBatteryModePower(void);
extern void EnableSysProtect(void);
extern void DisableSysProtect(void);

extern void EnableACAPUProcHot(void);
extern void DisableACAPUProcHot(void);
extern void EnableDCAPUProcHot(void);
extern void DisableDCAPUProcHot(void);
extern void CPU_Prochot_Check(void);

#if (OCP_DPL1_SUPPORT)
	extern void ConfigDCmodeOCPlevel(void);
#endif

//extern void ClearCurrentBuffer(void);
extern void SendOvpOffEvent(void);
extern void ECCheckOCPSendQevent(void);

/* AMD Platform Power Control Method */
extern void AmdSystemPowerStateManager(void);
extern void ApuOcpLevelMethod(UINT8 now_state);
extern void EnableAPUPowerStateUp(void);
extern void EnableAPUPowerStateDown(void);
extern void AmdSetSystemPowerState(UINT8 table_id);
extern void ApuSetPowerState(UINT8 pwr_state);
extern void IntelSetSystemPowerState(UINT8 table_id);
extern void ExitOcpDebugMode(void);

#endif

