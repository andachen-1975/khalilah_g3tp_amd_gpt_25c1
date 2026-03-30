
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
#define ps_adp_light			3	// 65W
#define ps_balance				4
#define ps_perf					5
#define ps_adp_light_45W		6	// 45W
#define ps_power_saving 		7
#define ps_hybrid_off			8
#define ps_perf_90W				9
#define ps_power_saving_DC 		10
#define ps_power_saving_AC_only	11
#define ps_balance_DC			12
#define ps_balance_AC_only		13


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

#if (PROJECT_PLATFORM == ENVY_HPT_GPT)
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
#else	//if(PROJECT_PLATFORM == ENVY_GPT_GPT)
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
	#define DPLX_MAX_PSTATE					0x06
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

