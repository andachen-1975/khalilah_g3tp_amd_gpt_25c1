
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
#define DPL1_StepUp             0x01
#define DPL1_StepDn             0x02
#define DPL1_StepRST            0x03
#define DPL1_SettErr            0x04
#define DPL1_SetDone            0x05
#define DPL1_LOWEST             0x06
#define DPL1_Fixed              0x07
#define DPL1_UpdateCurrPS       0x08
#define DPL1_MAX_PSTATE			0x05


extern void SetBatOCPLimit(void);
extern void AverageSystemCurrent(UINT16 u16_sys_i);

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

extern void ClearCurrentBuffer(void);
extern void SendOvpOffEvent(void);
extern void ECCheckOCPSendQevent(void);

/* AMD Platform Power Control Method */
extern void AmdSystemPowerStateManager(void);
extern void AmdOcpLevelService(UINT8 now_state);
extern void EnableAPUPowerStateUp(void);
extern void EnableAPUPowerStateDown(void);
extern void AmdSetSystemPowerState(UINT8 table_id);
extern void AmdLoadDPL1PState(UINT8 pwr_state);


#endif

