/*-----------------------------------------------------------------------------
 * TITLE: OEM_APML_H
 *
 * Author :
 *
 * Note : These functions are reference only.
 *        Please follow your project software specification to do some modification.
 *---------------------------------------------------------------------------*/
#ifndef OEM_APML_H
#define OEM_APML_H

#include "oem_project.h"

/*
 * APML (Advanced Platform Management Link) / SBI (Side Band Interface)
 */
/*
 * SB-TSI (Temperature Sensor Interface) : slave address 0x98
 */

/*
 * SB-RMI (Remote Management Interface) : slave address 0x78
 */
enum
{
	PCB_SENSOR_APU = 0,
	PCB_SENSOR_REMOTE = 1,
	PCB_SENSOR_GPU = 2
};

#define AMD_AMPL_Channel				SMbusCh2
#define AMD_APML_ADDR 					(0x78) /* I2C address of APML slave 0x3C(7 bit) */
#define NVDC_ON_CAP						40

#if (PROJECT_PLATFORM == OMEN_G3V)
	#define K_APML_STEP0_CAP			40
#else
	#define K_APML_STEP0_CAP			85
#endif
/*
 * SB-RMI Status Code
 */
#define SBRMI_STS_SUCESS				0x00
#define SBRMI_STS_ABORT					0x10
#define SBRMI_STS_TIMEOUT1				0x11
#define SBRMI_STS_TIMEOUT2				0x12
#define SBRMI_STS_BUSY					0x20
#define SBRMI_STS_UNKNOWN				0x40
#define SBRMI_STS_RD_INVALID			0x41
#define SBRMI_STS_EX_DATA_LEN			0x42
#define SBRMI_STS_CORE_INVALID			0x44
#define SBRMI_STS_UNSUPPORT				0x45

/*
 * Process Register
 * Read CPU Register : support SBI Modified Block Write-Block Read Process Call
 * Write CPU Register : support SBI Modified Block Write-Block Read Process Call
 * Read CPU ID :
 */
#define SBRMI_RD_REG					0x73
#define SBRMI_RD_REG_DATA				0x86
#define SBRMI_WR_REG					0x71
#define SBRMI_WR_REG_ADDR				0x81
#define SBRMI_WR_REG_DATA				0x87
#define SBRMI_RD_CPUID					0x73
#define SBRMI_RD_CPUID_DATA				0x91

/*
 * SB-RMI Register
 * 0x00-0x3F : support read/write byte
 * 0x10-0x3F : support block read/write
 */
#define SBRMI_00_REV					0x00
#define SBRMI_01_CONTROL				0x01
#define SBRMI_01_PECEn					BIT7
#define SBRMI_01_SWAlertMask			BIT4
#define SBRMI_01_BlkRdWrEn				BIT3
#define SBRMI_01_TimeoutDis				BIT2
#define SBRMI_01_ARADis					BIT1
#define SBRMI_01_AlertMask				BIT0

#define SBRMI_02_STATUS					0x02
#define SBRMI_02_SWAlertStatus			BIT1
#define SBRMI_02_AlertStatus			BIT0

#define SBRMI_03_ReadSize				0x03
#define SBRMI_04_Core0Enable			0x04
#define SBRMI_05_Core8Enable			0x05
#define SBRMI_06_Core0APICSpinLoop		0x06
#define SBRMI_07_Core8APICSpinLoop		0x07

#define SBRMI_10_Core0MCEStatus			0x10
#define SBRMI_11_Core1MCEStatus			0x11
#define SBRMI_12_Core2MCEStatus			0x12
#define SBRMI_13_Core3MCEStatus			0x13
#define SBRMI_14_Core4MCEStatus			0x14
#define SBRMI_15_Core5MCEStatus			0x15
#define SBRMI_16_Core6MCEStatus			0x16
#define SBRMI_17_Core7MCEStatus			0x17
#define SBRMI_18_Core8MCEStatus			0x18
#define SBRMI_19_Core9MCEStatus			0x19
#define SBRMI_1A_Core10MCEStatus		0x1A
#define SBRMI_1B_Core11MCEStatus		0x1B
#define SBRMI_1C_Core12MCEStatus		0x1C
#define SBRMI_1D_Core13MCEStatus		0x1D
#define SBRMI_1E_Core14MCEStatus		0x1E
#define SBRMI_1F_Core15MCEStatus		0x1F

#define SBRMI_20_Core0MCEAlertMask		0x20
#define SBRMI_21_Core1MCEAlertMask		0x21
#define SBRMI_22_Core2MCEAlertMask		0x22
#define SBRMI_23_Core3MCEAlertMask		0x23
#define SBRMI_24_Core4MCEAlertMask		0x24
#define SBRMI_25_Core5MCEAlertMask		0x25
#define SBRMI_26_Core6MCEAlertMask		0x26
#define SBRMI_27_Core7MCEAlertMask		0x27
#define SBRMI_28_Core8MCEAlertMask		0x28
#define SBRMI_29_Core9MCEAlertMask		0x29
#define SBRMI_2A_Core10MCEAlertMask		0x2A
#define SBRMI_2B_Core11MCEAlertMask		0x2B
#define SBRMI_2C_Core12MCEAlertMask		0x2C
#define SBRMI_2D_Core13MCEAlertMask		0x2D
#define SBRMI_2E_Core14MCEAlertMask		0x2E
#define SBRMI_2F_Core15MCEAlertMask		0x2F

#define SBRMI_30_OutBndMsg				0x30
#define SBRMI_38_InBndMsg				0x38

/*
 * SB-RMI In/Out Band Message
 * Register define for MailBox
 */
#define InBndMsg_38_Cmd					0x38
#define InBndMsg_39_Data0				0x39
#define InBndMsg_3A_Data1				0x3A
#define InBndMsg_3B_Data2				0x3B
#define InBndMsg_3C_Data4				0x3C
#define InBndMsg_3F_Status				0x3F

#define OutBndMsg_30_Cmd				0x30
#define OutBndMsg_31_Data0				0x31
#define OutBndMsg_32_Data1				0x32
#define OutBndMsg_33_Data2				0x33
#define OutBndMsg_34_Data3				0x34
#define OutBndMsg_37_Code				0x37

/*
 * SB-RMI In/Out Band Message
 * Command define
 */
#define WRITE_SPL_VALUE					0x30	/* Sustained Power Limit */
#define WRITE_fPPT_VALUE				0x31	/* Fast PPT Limit */
#define WRITE_sPPT_VALUE				0x32	/* Slow PPT Limit */
#define WRITE_sPPT_TIME_VALUE			0x33	/* Slow PPT Time Comstant - thermal throttling limit ('C) */
#define WRITE_THERMCTL_VALUE			0x34	/* Thermal Control Limit (mA) */
#define WRITE_VRM_VDD_TDC				0x35	/* VRM VDD Current Limit (mA) */
#define WRITE_VRM_VDD_EDC				0x36	/* VRM VDD Maximum Current Limit (mA) */
#define WRITE_VRM_SOC_TDC				0x37	/* VRM SOC Current Limit (mA) */
#define WRITE_VRM_SOC_EDC				0x38	/* VRM SOC Maximum Current Limit (mA) */
#define WRITE_P3T_VALUE					0x3C	/* Peak Package Power Limit */
#define WRITE_STT_SENSOR_VALUE 			0x3A	/* */

#define SBRMI_40_SWInterrupt			0x40
#define SBRMI_41_CoreNum				0x41

#define K_STT_ML_DC_P_MODE				45		/* STT Min Limit Value in DC performance mode */
#define K_STT_ML_DC_B_MODE				45		/* STT Min Limit Value in DC balance mode */
#define K_STT_ML_DC_Q_MODE				45		/* STT Min Limit Value in DC quick mode */
#define K_STT_ML_AC_Q_MODE				45		/* STT Min Limit Value in AC quick mode */


#if (PLATFORM_ID == AMD_PLATFORM)
#ifdef AMD_STT_V20
extern UINT8 apml_writeSttSensor(UINT8 slv, UINT8 sensorId, UINT16 u16data);
extern void AMD_STT_Manager(void);
extern void UpdateAPU2APU(void);
extern void UpdateRemote2APU(void);
extern void UpdateGPU2APU(void);
extern void apml_mailbox_runtime_service(void);
extern void apml_clear_param(void);
extern UINT8 apml_writeSttSensor_runtime(UINT8 slv, UINT8 sensorId, UINT16 u16data);
extern UINT8 apml_mailbox_service2(UINT8 slv, UINT8 cmd, UINT32 * pMsgIn, UINT32 * pMsgOut, UINT8 us_timeout);

extern UINT8 UpdateAPU_PackagePowerTb(UINT8 step);
extern void apml_mailbox_runtime_service(void);
extern void apml_power_table_ecram(UINT8 cmd, UINT32 msgIn);
extern void apmlPowerLimitUpdate(void);
extern void AmdSttMinLimit(void);

typedef struct AMD_power_manage_struct
{
	UINT8	cmd;
	UINT8	Var[8];	//total power step = 8 //0~7
} AMD_Pwr_table;

typedef struct _AMP_MIN_POWER_LIMIT
{
	UINT8    u8GPU_HiTemp;		/* GPU High Limit Temperature */
	UINT8    u8HiPower;			/* APU MPL in GPU High Limit Temp (unit=W) */
	UINT8    u8GPU_LoTemp;		/* GPU Lo Limit Temperature */
	UINT8    u8LoPower;			/* APU MPL in GPU Low Limit Temp (unit=W) */
} AMP_MIN_POWER_LIMIT;

#endif /* end of (AMD_STT_V20) */

#endif //(PLATFORM_ID == AMD_PLATFORM)
#endif // OEM_APML_H
