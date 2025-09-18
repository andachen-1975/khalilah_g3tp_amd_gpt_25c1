/*
 * TITLE: OEM_IRQ.H - OEM_IRQ.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_IRQ_H
#define OEM_IRQ_H

extern void EnableBatteryWakeEvent(void);
extern void DisableBatteryWakeEvent(void);
extern void EnableSLP_SUSWakeEvent(void);
extern void DisableSLP_SUSWakeEvent(void);
extern void EnableITPDWakeEvent(void);
extern void DisableITPDWakeEvent(void);
extern void Monitor_S3_WakeSource(void);
extern void EnableIKBWakeEvent(void);
extern void DisableIKBWakeEvent(void);
extern void EnableHWPGWakeEvent(void);
extern void DisableHWPGWakeEvent(void);
extern void EnableSLP_S4WakeEvent(void);
extern void DisableSLP_S4WakeEvent(void);
extern void EnableSLP_S3WakeEvent(void);
extern void DisableSLP_S3WakeEvent(void);
#if (HP_X360_MODEL)
	extern void Enable_WakeFromDisableKB(void);
	extern void Disable_WakeFromDisableKB(void);
#endif
extern void EnablePowerButtonWakeEvent(void);
extern void DisablePowerButtonWakeEvent(void);
extern void EnableACINWakeEvent(void);
extern void DisableACINWakeEvent(void);
extern void EnableADPINWakeEvent(void);
extern void DisableADPINWakeEvent(void);
extern void EnableLidWakeEvent(void);
extern void DisableLidWakeEvent(void);
extern void EnableITPIntWakeEvent(void);
extern void DisableITPIntWakeEvent(void);
#if (TYPEC_PD_SUPPORT)
	extern void EnablePD1AlertWakeEvent(void);
	extern void DisablePD1AlertWakeEvent(void);
#endif
extern void Enable_HostAccess_Wake(void);
extern void Disable_HostAccess_Wake(void);
extern void EnableIOExtenderWakeEevnt(void);
extern void DisableIOExtenderWakeEevnt(void);

extern void ClearAllWUIStatus(void);


extern void Hook_IRQ_INT1_WKO20(void);
extern void Hook_IRQ_INT2_KBCOBE(void);
extern void Hook_IRQ_INT3_PMCPMC1OBE(void);
extern void Hook_IRQ_INT4_SMBusD(void);
extern void Hook_IRQ_INT5_WKINTAD(void);
extern void Hook_IRQ_INT6_WKO23(void);
extern void Hook_IRQ_INT7_PWM(void);
extern void Hook_IRQ_INT8_ADC(void);
extern void Hook_IRQ_INT9_SMBusA(void);
extern void Hook_IRQ_INT10_SMBusB(void);
extern void Hook_IRQ_INT11_KBMatrixScan(void);
extern void Hook_IRQ_INT12_WKO26(void);
extern void Hook_IRQ_INT13_WKINTC(void);
extern void Hook_IRQ_INT14_WKO25(void);
extern void Hook_IRQ_INT15_CIR(void);
extern void Hook_IRQ_INT16_SMBusC(void);
extern void Hook_IRQ_INT17_WKO24(void);
extern void Hook_IRQ_INT18_Null(void);
extern void Hook_IRQ_INT19_Null(void);
extern void Hook_IRQ_INT20_PS2Interrupt0(void);
extern void Hook_IRQ_INT21_WKO22(void);
extern void Hook_IRQ_INT22_SMFISemaphore(void);
extern void Hook_IRQ_INT23_Null(void);
extern void Hook_IRQ_INT24_KBCIBF(void);
extern void Hook_IRQ_INT25_PMCPMC1IBF(void);
extern void Hook_IRQ_INT26_PMC2OBE(void);
extern void Hook_IRQ_INT27_PMC2IBF(void);
extern void Hook_IRQ_INT28_GINTofGPD5(void);
extern void Hook_IRQ_INT29_Null(void);
extern void Hook_IRQ_INT30_ET1(void);
extern void Hook_IRQ_INT31_WKO21(void);
extern void Hook_IRQ_INT32_GPINT0(void);
extern void Hook_IRQ_INT33_GPINT1(void);
extern void Hook_IRQ_INT34_GPINT2(void);
extern void Hook_IRQ_INT35_GPINT3(void);
extern void Hook_IRQ_INT36_CIRGPINT(void);
extern void Hook_IRQ_INT37_SSPI(void);
extern void Hook_IRQ_INT38_UART1(void);
extern void Hook_IRQ_INT39_UART2(void);
extern void Hook_IRQ_INT40_WKO50(void);
extern void Hook_IRQ_INT41_WKO51(void);
extern void Hook_IRQ_INT42_WKO52(void);
extern void Hook_IRQ_INT43_WKO53(void);
extern void Hook_IRQ_INT44_WKO54(void);
extern void Hook_IRQ_INT45_WKO55(void);
extern void Hook_IRQ_INT46_WKO56(void);
extern void Hook_IRQ_INT47_WKO57(void);
extern void Hook_IRQ_INT48_WKO60(void);
extern void Hook_IRQ_INT49_WKO61(void);
extern void Hook_IRQ_INT50_WKO62(void);
extern void Hook_IRQ_INT51_WKO63(void);
extern void Hook_IRQ_INT52_WKO64(void);
extern void Hook_IRQ_INT53_WKO65(void);
extern void Hook_IRQ_INT54_WKO66(void);
extern void Hook_IRQ_INT55_WKO67(void);
extern void Hook_IRQ_INT56_RTCTAlarm1(void);
extern void Hook_IRQ_INT57_RTCTAlarm2(void);
extern void Hook_IRQ_INT58_ET2(void);
extern void Hook_IRQ_INT59_DeferredSPIInstruction(void);
extern void Hook_IRQ_INT60_Null(void);
extern void Hook_IRQ_INT61_Null(void);
extern void Hook_IRQ_INT62_Null(void);
extern void Hook_IRQ_INT63_Null(void);
extern void Hook_IRQ_INT64_PMC2EXOBE(void);
extern void Hook_IRQ_INT65_PMC2EXIBF(void);
extern void Hook_IRQ_INT66_PMC3OBE(void);
extern void Hook_IRQ_INT67_PMC3IBF(void);
extern void Hook_IRQ_INT68_PMC4OBE(void);
extern void Hook_IRQ_INT69_PMC4IBF(void);
extern void Hook_IRQ_INT70_Null(void);
extern void Hook_IRQ_INT71_I2BRAM(void);
extern void Hook_IRQ_INT72_WKO70(void);
extern void Hook_IRQ_INT73_WKO71(void);
extern void Hook_IRQ_INT74_WKO72(void);
extern void Hook_IRQ_INT75_WKO73(void);
extern void Hook_IRQ_INT76_WKO74(void);
extern void Hook_IRQ_INT77_WKO75(void);
extern void Hook_IRQ_INT78_WKO76(void);
extern void Hook_IRQ_INT79_WKO77(void);
extern void Hook_EnableInterrupt(void);
extern void Hook_IRQ_INT80_Null(void);
extern void Hook_IRQ_INT81_SMBusClockHeld(void);
extern void Hook_IRQ_INT82_CEC(void);
extern void Hook_IRQ_INT83_H2RAMLPC(void);
extern void Hook_IRQ_INT84_KB_Valid(void);
extern void Hook_IRQ_INT85_WKO88(void);
extern void Hook_IRQ_INT86_WKO89(void);
extern void Hook_IRQ_INT87_WKO90(void);
extern void Hook_IRQ_INT88_WKO80(void);
extern void Hook_IRQ_INT89_WKO81(void);
extern void Hook_IRQ_INT90_WKO82(void);
extern void Hook_IRQ_INT91_WKO83(void);
extern void Hook_IRQ_INT92_WKO84(void);
extern void Hook_IRQ_INT93_WKO85(void);
extern void Hook_IRQ_INT94_WKO86(void);
extern void Hook_IRQ_INT95_WKO87(void);
extern void Hook_IRQ_INT96_WKO91(void);
extern void Hook_IRQ_INT97_WKO92(void);
extern void Hook_IRQ_INT98_WKO93(void);
extern void Hook_IRQ_INT99_WKO94(void);
extern void Hook_IRQ_INT100_WKO95(void);
extern void Hook_IRQ_INT101_WKO96(void);
extern void Hook_IRQ_INT102_WKO97(void);
extern void Hook_IRQ_INT103_WKO98(void);
extern void Hook_IRQ_INT104_WKO99(void);
extern void Hook_IRQ_INT105_WKO100(void);
extern void Hook_IRQ_INT106_WKO101(void);
extern void Hook_IRQ_INT107_WKO102(void);
extern void Hook_IRQ_INT108_WKO103(void);
extern void Hook_IRQ_INT109_WKO104(void);
extern void Hook_IRQ_INT110_WKO105(void);
extern void Hook_IRQ_INT111_WKO106(void);
extern void Hook_IRQ_INT112_WKO107(void);
extern void Hook_IRQ_INT113_WKO108(void);
extern void Hook_IRQ_INT114_WKO109(void);
extern void Hook_IRQ_INT115_WKO110(void);
extern void Hook_IRQ_INT116_WKO111(void);
extern void Hook_IRQ_INT117_WKO112(void);
extern void Hook_IRQ_INT118_WKO113(void);
extern void Hook_IRQ_INT119_WKO114(void);
extern void Hook_IRQ_INT120_WKO115(void);
extern void Hook_IRQ_INT121_WKO116(void);
extern void Hook_IRQ_INT122_WKO117(void);
extern void Hook_IRQ_INT123_WKO118(void);
extern void Hook_IRQ_INT124_WKO119(void);
extern void Hook_IRQ_INT125_WKO120(void);
extern void Hook_IRQ_INT126_WKO121(void);
extern void Hook_IRQ_INT127_WKO122(void);
extern void Hook_IRQ_INT128_WKO128(void);
extern void Hook_IRQ_INT129_WKO129(void);
extern void Hook_IRQ_INT130_WKO130(void);
extern void Hook_IRQ_INT131_WKO131(void);
extern void Hook_IRQ_INT132_WKO132(void);
extern void Hook_IRQ_INT133_WKO133(void);
extern void Hook_IRQ_INT134_WKO134(void);
extern void Hook_IRQ_INT135_WKO135(void);
extern void Hook_IRQ_INT136_WKO136(void);
extern void Hook_IRQ_INT137_WKO137(void);
extern void Hook_IRQ_INT138_WKO138(void);
extern void Hook_IRQ_INT139_WKO139(void);
extern void Hook_IRQ_INT140_WKO140(void);
extern void Hook_IRQ_INT141_WKO141(void);
extern void Hook_IRQ_INT142_WKO142(void);
extern void Hook_IRQ_INT143_Null(void);
extern void Hook_IRQ_INT144_WKO123(void);
extern void Hook_IRQ_INT145_WKO124(void);
extern void Hook_IRQ_INT146_WKO125(void);
extern void Hook_IRQ_INT147_WKO126(void);
extern void Hook_IRQ_INT148_WKO127(void);
extern void Hook_IRQ_INT149_PMC5OBE(void);
extern void Hook_IRQ_INT150_PMC5IBF(void);
extern void Hook_IRQ_INT151_VCI(void);
extern void Hook_IRQ_INT152_PECI(void);
extern void Hook_IRQ_INT153_eSPI(void);
extern void Hook_IRQ_INT154_eSPIVW(void);
extern void Hook_IRQ_INT155_P80P81(void);
extern void Hook_IRQ_INT156_Null(void);
extern void Hook_IRQ_INT157_ET3(void);
extern void Hook_IRQ_INT158_SW(void);
extern void Hook_IRQ_INT159_PLL(void);
extern void Hook_IRQ_INT175_ET4(void);
extern void Hook_IRQ_INT176_WKO148(void);
extern void Hook_IRQ_INT177_WKO149(void);
extern void Hook_IRQ_INT178_WKO150(void);
extern void Hook_IRQ_INT179_WKO151(void);
extern void Hook_IRQ_INT180_I3C_Master1(void);
extern void Hook_IRQ_INT181_I3C_Master2(void);
extern void Hook_IRQ_INT182_I3C_Slave1(void);
extern void Hook_IRQ_INT183_I3C_Slave2(void);
extern void Hook_IRQ_INT184_USB(void);
extern void Hook_IRQ_INT185_USB_WDT(void);
extern void Hook_IRQ_INT186_WKO152(void);
extern void Hook_IRQ_INT187_WKO153(void);
extern void Hook_IRQ_INT188_WKO154(void);
extern void Hook_IRQ_INT189_WKO155(void);
extern void Hook_IRQ_INT190_WKO156(void);
extern void Hook_IRQ_INT191_WKO157(void);
extern void Hook_IRQ_INT192_WKO158(void);
extern void Hook_IRQ_INT193_WKO159(void);
extern void Hook_IRQ_INT194_WKO160(void);
extern void Hook_IRQ_INT195_WKO161(void);
extern void Hook_IRQ_INT196_Null(void);
extern void Hook_IRQ_INT197_Null(void);
extern void Hook_IRQ_INT198_Null(void);
extern void Hook_IRQ_INT199_Null(void);
extern void Hook_IRQ_INT200_Null(void);
extern void Hook_IRQ_INT201_Null(void);
extern void Hook_IRQ_INT202_PMU_Calibration(void);
extern void Hook_IRQ_INT203_SMB_SlaveC(void);
extern void Hook_IRQ_INT204_SMB_SlaveB(void);
extern void Hook_IRQ_INT205_SMB_SlaveA(void);
extern void Hook_IRQ_INT206_Null(void);
extern void Hook_IRQ_INT207_Null(void);
extern void Hook_Isr_Int1(void);

//#if (LPCRST_WUI4_Support)
extern void Disable_WUI4(void);
extern void Enable_WUI4(void);
//#endif

//#if (PLTRST_WUI63_Support)
extern void Enable_WUI63(void);
extern void Disable_WUI63(void);
//#endif

#ifdef HP_GAMING_EXT_MCU_KEYBOARD
	extern void EnableKBMCUWakeEvent(void);
	extern void DisableKBMCUWakeEvent(void);
#endif

#endif

