/*
 * TITLE: OEM_ACPI.H - OEM_ACPI.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_ACPI_H
#define OEM_ACPI_H

/*-----------------------------------------------------------------------------
 * Parameter & Label Process Definition
 *---------------------------------------------------------------------------*/
#define ACPI_CMD_SCI        0x00
#define QEVENT_SCI          0x01

#define SCIMODE_NORMAL      0x00
#define SCIMODE_PENDING     0x01
#define SCIMODE_FORCE       0x02
#define SCIMODE_ACPI_SMBUS  0x03

//-----------------------------------------------------------------------------
// OEM SCI Q-event , Q event , SCI ID
//-----------------------------------------------------------------------------
#define Q_ROTATE_UP                 0x01        /* Landscape */
#define Q_ROTATE_LEFT               0x02        /* Portrait */
#define Q_ROTATE_DOWN               0x03        /* Landscape flipped */
#define Q_ROTATE_RIGHT              0x04        /* Portrait flipped */

#define Q_DLY_TIMER_EVENT           0x09        /* System Delay Timer Event, [u16SYS_DELAY_TIMER, 0x3E0] */
#define Q_HIBERNATION               0x0C        /* Hibernation Q-event */
#define Q_DISPLAY_TOGGLE            0x0D        /* Display toggle */

#define Q_BRIGHTNESS_DOWN           0x10        /* Brightness Down Event */
#define Q_BRIGHTNESS_UP             0x11        /* Brightness Up Event */
#define Q_WIRELESS_ON_OFF           0x15        /* Wrieless On/Off */
#define Q_HOST_KBC_OBF				0x19		/* Notify BIOS read OBF */

#define Q_POWER_MANAGEMENT          0x20        /* Power management event */
#define Q_BAT_COUNTERFEIT           0x21        /* BATTERY is Counterfeit */
#define Q_S3WAKE_DLY_EVENT          0x22        /* S3 battery low wake up delay into s4 event */
#define Q_SCI_WAKE 	                0x28        /* PowerButton for S3 wake up */

#define Q_UPDATE_FCC                0x2A        /* Update FCC */
#define Q_BATTERY_LOW               0x2E        /* Note OS battery low */
#define Q_ChangeDTT                 0x2F

#define Q_BT_ON                     0x30        /* Bluetooth on/off qevent */
#define Q_WLAN_ON                   0x31        /* WLAN on/off qevent */
#define Q_WWAN_ON                   0x32        /* WWAN on/off qevent ;3G */
#define Q_UPDATE_RTC                0x33        /* Syncup system time */
#define Q_NOTIFY_BIOS               0x34        /* Notify BIOS to update OS is hangup or not */
#ifdef SUP_26C1_SHUTDOWN_MODE
	#define Q_PWR_BTN_PRESS             0x35        /* Notify BIOS power button is press */
	#define Q_PWR_BTN_RELEASE           0x36        /* Notify BIOS power button is release */
#endif
#define Q_MUTE_ON                   0x37        /* Mute on/off qevent */
#define Q_VOL_UP                    0x38        /* Volume up qevent */
#define Q_VOL_DOWN                  0x39        /* Volume down qevent */
#define Q_TABLET                    0x40        /* For Wisky project used only. */
#define Q_CONVERTIBLE_MODE          0x46        /* For Napa clamshell/Convertible mode change notify BIOS. */
#define Q_CAMERA_STATUS_CHANGE      0x47

#define Q_PRIVACY_EVT               0x49        /* For PRIVACY Screen used only. */
#define Q_SMART_ON                  0x4C        /* Smart On button qevent */
#define Q_PD_MESSAGE                0x4D
#define Q_PD_DP_DEVICE				0x4F

#define Q_GPU_POWER_DOWN            0x50
#define Q_GPU_POWER_UP              0x51
#define Q_GPU_GPS_TARGET            0x52

#define Q_BEZEL                     0x60        /* Bezel button / virtual button */
#define Q_FN_ESC                    0x61
#define Q_OMCC                      0x62
#define Q_KB_BRIGHTNESS_STATUS      0x63
#define Q_HP_HUB					0x64		/* HP Hub hotkey */
#define Q_FN_P						0x65		/* OGH Performance mode switch */
#define Q_FN_SHIFT					0x66		/* HP Action hotkey for OSD use */
#define Q_OSD                       0x69
#define Q_LG_WMI_HANDLE             0x6E        /* issue LGE WMI Qevent */
#define Q_HP_KBBL					0x6F		/* HP keyboard backlight hotkey */

#define Q_QUICK_LID_CLOSE_EVENT     0x70        /* LID switch Event */
#define Q_QUICK_LID_OPEN_EVENT      0x71        /* LID switch Event */

#define Q_GPU_AND_IR_OVER_TEMP_EVENT  0x75        /* if ir temp over 40 and GPU temp over 80 send Q to notify bios */
#define Q_GPU_UNDER_TEMP_EVENT        0x76        /* if GPU temp under 70 */
#define Q_DBDC_Disable				0x79		/* Dynamic Boost on DC mode ON */
#define Q_DBDC_Enable				0x7A		/* Dynamic Boost on DC mode OFF */
#define Q_FAN_CLEAN_OVER_TEMP       0x7F        /* trigger when DC mode or temperature reaches threshold */

#define Q_TEMPERATURE_CHANGE        0x80

#if (UCSI_SUPPORT)
	#define Q_UCSI_CMD_COMPLETE     0x81
#endif
#define Q_THERMISTOR_OVT_LIDO       0x83        // thermistor over temperature with LID open status
#define Q_THERMISTOR_OVT_LIDC       0x84        // thermistor over temperature with LID close status
#define	Q_OGH_VGA_DSTATE 			0x85

#if (FAN_NOISE_SIGNAL_SUPPORT)
	#define Q_FAN_NOISE_SIGNAL      0x86
#endif

#define Q_DPTF_CHECK                0x89        //for DPTF dead or been remove, EC used Q89 to notify change to fix PL1 mode
#define Q_LID_SWITCH_EVENT          0x8A        // LID switch Event

#define Q_OCP_VGA_DSTATE        	0x8D	    //BIOS CHECK ECRAM CE value
#define Q_SYS_OVP_ON                0x8E
#define Q_SYS_OVP_OFF               0x8F
#define Q_AMPL_SPL					0x98		/* Notift APU MPL(SPL) update and define by thermal table */
#define Q_HD_SPIN_DN                0x99        // HDD spin down
#define Q_OCPOTP_OCCUR				0x9A		// OCP or OTP occur notify BIOS read EC ram 0xB4
#define Q_HP_OGH_NEXT_KBAM			0x9D		/* HP OGH next keyboard backlight animation mode */
#define Q_OMCC_TIMEOUT              0x9E        // OMCC(OGH) timeout and notify BIOS restore to default mode setting.(GPU cTGP/DB2.0/TPP/STT)


#if (HP_NEW_ACIN_FLOW)
	#define Q_SMART_ADP_UNKNOWN_MSG	 0x9F
#endif

#define Q_HID_PWRBTN_L              0xA0        // Send power button Lo event to HOST */
#define Q_MS_PWRBTN_L               0xA1        // Send power button Lo event to HOST */
#define Q_HID_PWRBTN_H              0xA8        // Send power button Hi event to HOST */
#define Q_SLEEP_EVENT               0xE2        // Sleep event
#define Q_EC_REQUEST_S5             0xE3        // S5 Event

#define Q_DPTF_EVENT             	0xF1        // DPTF trip point up event
#define Q_BTP_EVENT                 0xF2        // BTP notify BIOS
#define Q_DPTF_Alive_event			0xF3		// DPTF(DTT) alive event
#ifdef SUP_DPTF_DP_INBAG
	#define Q_DPTF_InBag_DP_event		0xF4		// DPTF(DTT) alive event
#endif

extern void Hook_62PortDebug(void);
extern void Hook_66PortDebug(void);
extern void Hook_62Port(UINT8 p_PM1Cmd);
extern void Hook_66Port(UINT8 p_PM1Cmd);
extern void Hook_ACPICommand(void);
extern void ECQEvent(UINT8 sci_number, UINT8 sci_mode);
extern void PendingECQEvent(UINT8 sci_number);
extern void Get_PendingECQEvent(void);
extern UINT8 Hook_ReadMapECSpace(UINT8 MapIndex);
extern void Hook_WriteMapECSpace(UINT8 MapIndex, UINT8 data1);
extern void OEM_ACPI_Gen_Int(void);
extern void ResetSCIEvent(void);
extern void CheckPostponeEvent(void);

extern void OSSMbusCmd(void);
extern UINT8 vOSSMbusWBlcok(void);
extern UINT8 vOSSMbusRBlcok(void);
extern UINT8 vOSSMbusRByte(void);
extern UINT8 vOSSMbusRWord(void);
extern UINT8 vOSSMbusWByte(void);
extern UINT8 vOSSMbusWWord(void);
extern void DummyFunction(void);
extern UINT8 vOSSMbusSByte(void);
extern UINT8 vOSSMbusCByte(void);

extern void ECSelectorComd(void);
extern void WritePCUCmd(void);
extern void ReadPCUCmd(void);
extern void ReadPCUCmd01_GSSS(void);
extern void AcknowledgeSmartSelectorWrite(void);
extern void WritePCUCmd23_SMI(void);

extern void ResetSCIEvent(void);
extern void ResetSMIEvent(void);
extern void Hook_Setup_81_reg(void);
extern void Hook_Setup_AE_reg(void);
extern void Hook_Setup_C8_reg(void);
extern void Hook_29_PL1_SPL(void);
extern void Hook_2A_PL2_sPPT(void);
extern void Hook_2B_PL4_fPPT(void);
extern void Hook_37_PL1_SPL(void);
extern void Hook_38_PL2_sPPT(void);
extern void Hook_39_PL4_fPPT(void);
extern void Hook_34_CPUFanRPM(void);
extern void Hook_35_GPUFanRPM(void);
extern void Hook_43_GPUControl(void);
extern void Hook_4D_DevControl(void);
extern void Hook_50_PlatformControl(void);
extern void Hook_51_HP_BHM(void);
extern void Hook_53_CPUId(void);
extern void Hook_54_GPUId(void);
extern void Hook_5D_LidAutoResume(void);
extern void Hook_68_PDHiResMode(void);
extern void Hook_90_OGH_GPU_Dx(void);
extern void Hook_95_ThermalMode(void);
extern void Hook_9F_AlertMsg(void);
extern void Hook_A1_CpuType(void);
extern void Hook_A7_MultiSku(void);
extern void Hook_A8_McppWA(void);
#ifdef SUP_FA_LED_TEST_WA
	extern void Hook_C7_LED_TEST(void);
#endif
extern void Hook_CA_MsUuidF56(void);
extern void Hook_EA_HpAdapterId(void);
extern void Hook_EC_OGHFullFanMode(void);
extern void Hook_F2_DeviceControl(void);
extern void Hook_F9_BIOSMode(void);
extern void Hook_56_NV_Status(void);
extern void Hook_AE_KBLEDTimeout(void);

#if (EC_ACPI_ERR13_RETRY)
	extern void Hook_Acpi_Error_13_WA(void);
#endif

#if (MMIO_ECRAM_SUPPORT)
	extern void Handle_MM_ECRAM(void);
#endif

typedef struct ECRamSS
{
	UINT8   *addr;
	FUNCT_PTR_V_V   hookfunc;
} sECRamSS;


//-----------------------------------------------------------------------------
#endif  //OEM_ACPI_H
/*-----------------------------------------------------------------------------
 * End of OEM_ACPI.H */
