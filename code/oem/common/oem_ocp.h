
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

/*
 * Ex: _Peak, 20ms*3= 60msec then trigger OCP.
 * normal is 20ms *16=320msec then trigger.
 */
#define DC3648_Peak         169
#define DC3648              117
#define DC3648_R            111
#define DC3648_DIS_Peak     169
#define DC3648_DIS          137
#define DC3648_DIS_R        131
#define DC5100_NM1_Peak     116
#define DC5100_NM1          110
#define DC5100_NM1_R        106
#define DC2550_NM1_Peak     62
#define DC2550_NM1          60
#define DC2550_NM1_R        (DC2550_NM1-BatOCP_ReleaseConstant)
#define DC2800_Peak         62
#define DC2800              64
#define DC2800_R            (DC2800-BatOCP_ReleaseConstant)
#define DC2900_Peak         74
#define DC2900              67
#define DC2900_R            (DC2900-BatOCP_ReleaseConstant)
#define DC3635_Peak         38
#define DC3635              31
#define DC3635_R            (DC3635-6)
#define DC3620_Peak         38
#define DC3620              31
#define DC3620_R            (DC3620-6)
#define DC3615_Peak         38
#define DC3615              31
#define DC3615_R            (DC3615-6)
#define DC4400_Peak         85      //
#define DC4400              77      //
#define DC4400_R            (DC4400-BatOCP_ReleaseConstant)
#define DC5100_Peak         119
#define DC5100              109
#define DC5100_R            (DC5100-BatOCP_ReleaseConstant)
#define DC5600_Peak         131
#define DC5600              119
#define DC5600_R            (DC5600-BatOCP_ReleaseConstant)
#define DC8400_Peak         103
#define DC8400              131
#define DC8400_R            119
#define Y0MDC5680_Peak      85
#define Y0MDC5680           79
#define Y0MDC5680_R         (Y0MDC5680-BatOCP_ReleaseConstant)
#define DC6860_Peak         55
#define DC6860              47
#define DC6860_R            (DC6860-BatOCP_ReleaseConstant)
#define DC7280_Peak         68
#define DC7280              56
#define DC7280_R            (DC7280-BatOCP_ReleaseConstant)
#define DC3750_Peak         46
#define DC3750              32
#define DC3750_R            (DC3750-BatOCP_ReleaseConstant)
#define DC3454_Peak         56
#define DC3454              41
#define DC3454_R            (DC3454-BatOCP_ReleaseConstant)
#define DC3990_Peak         74
#define DC3990              48
#define DC3990_R            (DC3990-BatOCP_ReleaseConstant)
#define DC5040_Peak         164
#define DC5040              103
#define DC5040_R            (DC5040-BatOCP_ReleaseConstant)
#define DC4960_Peak         68
#define DC4960              61
#define DC4960_R            (DC4960-BatOCP_ReleaseConstant)

typedef struct OCP_DATA
{
	UINT16	u16Dcap_ocp;
	UINT8 	u8Peak_ocp;
	UINT8 	u8Up_ocp;
	UINT8 	u8Low_ocp;
} pOCP_DATA;

extern void SetBatOcpMode(void);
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

