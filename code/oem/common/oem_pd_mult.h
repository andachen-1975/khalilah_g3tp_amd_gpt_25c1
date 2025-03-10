#ifndef _OEM_PD_MULTI_H_
#define _OEM_PD_MULTI_H_

#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE == MULTI_PD))
#define PD_FLOWSIZE 3

typedef struct _T_PD_DATA_
{
	//RTK Base
	UINT8   Status0;					// Offset : 0x50
	UINT8   Status1;					// Offset : 0x51
	UINT8   Status3;					// Offset : 0x52
	UINT8   PwrStat;					// Offset : 0x53
	UINT8   SVIDMsgID;					// Offset : 0x54
	UINT8   PwrSwitch;					// Offset : 0x55
	UINT8  	SVID_Hi;					// Offset : 0x56
	UINT8  	SVID_Lo;					// Offset : 0x57
	UINT8  	ContractCurrent_Hi;			// Offset : 0x58
	UINT8  	ContractCurrent_Lo;			// Offset : 0x59
	UINT8  	ContractVolt_Hi;			// Offset : 0x5A
	UINT8  	ContractVolt_Lo;			// Offset : 0x5B
	UINT8  	ContractWatt_Hi;			// Offset : 0x5C
	UINT8  	ContractWatt_Lo;			// Offset : 0x5D
	UINT8   FlowVarIndex;				// Offset : 0x5E
	UINT8   FlowVar[PD_FLOWSIZE];		// Offset : 0x5F~0x61
	UINT8   get_svid_dly;				// Offset : 0x62
	UINT8   UnConsPWRStatus;			// Offset : 0x63
	UINT8   bdbg1;						// Offset : 0x64
	UINT8   bdbg2;						// Offset : 0x65
	UINT16  SVID;						// Offset : 0x66~0x67
	UINT16  ContractCurrent;			// Offset : 0x68~0x69
	UINT16  ContractVolt;				// Offset : 0x6A~0x6B
	UINT16  ContractWatt;				// Offset : 0x6C~0x6D
#if (TYPEC_PD_TYPE & IFX_PD)
	UINT8   Pd_TypeCStatus;				// Offset : 0x6E
	UINT8   Pd_PdStatus;				// Offset : 0x6F
	UINT8   Pd_SwapResult;				// Offset : 0x70
#else
	UINT8   Status2;					// Offset : 0x6E
	UINT8   DataStat;					// Offset : 0x6F
	UINT8   FAStat;						// Offset : 0x70
#endif
	union
	{
		UINT8 byte;
		struct
		{
			FIELD SetAction:			2; /* bit[0:1] */
			FIELD SetBackup:			2; /* bit[2:3] */
			FIELD SetPortRole:			2; /* bit[4:5] */
			FIELD SetPortRoleBackup:	2; /* bit[6:7] */
		} field;
	} BC12_Status;						// Offset : 0x71

	UINT16  BC12Current;				// Offset : 0x72~0x73
	UINT8   PD_DP_Status;				// Offset : 0x74
	/* UCSI USE */
	UINT8   RDO[4];						// Offset : 0x75~0x78
	UINT8   PDO[4];						// Offset : 0x79~0x7C
	UINT8   Status4;					// Offset : 0x7D
	UINT8   RSP_STATUS;					// Offset : 0x7E
	UINT8   Debounce;					// Offset : 0x7F
} T_PD_DATA_, *P_PD_DATA_;

/* [0x50] - Status0 */
#define PdRunInNormal				BIT0	// 1: run main code  0:  run BBL
#define PdRunInit					BIT1	// 1: init interrupt mask .
#define PdAbnormal					BIT2	// 1: init fail ....
#define PdPwrStateS0				BIT3	// 1: in S0
#define PdUSBInit_OK				BIT4	// 1:
#define PdProcEvent					BIT5	// 1:
#define PdWaitIntClr				BIT6	// 1: Wait Clr interrupt
#define PdStopService				BIT7	// 1: stop all pd service

/* [0x51] - Status1 */
#define PdPortConnect				BIT0	// 0: Port not connected to partner  1: Port connected to partner
#define PdCCPolarity				BIT1	// 0: CC1  1: CC2
#define PdCurDataRole				BIT2	// 0: UFP  1: DFP
#define PdCurPowrRole				BIT3	// 0: Source  1: Sink
#define PdCurContract				BIT4	// 0: No Contract exists  1: Contract Exists
#define PdPowrConnect				BIT5	// 1: connection present  0: No connection
#define PdSnkReady					BIT6	// 1 : Ti PS_RDY has been received.
#define PdunconstrPwr				BIT7	// 

/* [0x52] - Status3 */
#define Pd_PowerSource				BIT0	// 1: Power From this Port
#define Pd_PowerEnable				BIT1	// 1: Power From this Port
#define PdPortEnableDone			BIT2	// 1: Power From this Port done
#define PdPortFisrt					BIT3	// 1: Limit Port Power
#define PdPortPwrLimit				BIT4	// 1: Limit Port Power
#define Pd_PortEnable				BIT5	// 1: Enable Port
#define PdPortLearn					BIT6	// 1: Enable Port
#define PdPortSetDisable			BIT7

/* [0x53] - PwrStat */
#define PD_Enable					BIT0
#define PD_Hp						BIT1
#define PD_Ada						BIT2
#define PD_Dev						BIT3
#define PD_Limit					BIT4
#define PdPortNeedDisable			BIT7

/* [0x55] - PwrSwitch */
#define PD_WaitPwrChg				BIT0
#define PD_SetEnable				BIT1
#define PD_GetPwrStatusWait			BIT2
#define PD_PwrStatusConfirm			BIT3
#define PD_PwrEnable				BIT6
#define PD_PwrConfirm				BIT7

/* [0x6E] - Status2 */
#define PdPwrConnect				BIT0	// 1 : Connection present  0: No connection
#define PdSink						BIT1	// 0 : Source  1: Sink
#define PdTypeCCurrent0 			BIT2	// 00: USB default
#define PdTypeCCurrent1 			BIT3	// 01: 1.5A  11: contract define , need read 0x34, 0x35 to get PDO RDO
// [7:4], Charger Detect Status
// 0011b, Charger detection complete, BC 1.2 SDP detected
// 0100b, Charger detection complete, BC 1.2 CDP detected
// 0101b, Charger detection complete, BC 1.2 DCP detected

/* [0x6F] DataStat */
#define PdData_USB2 				BIT0
#define PdData_USB3 				BIT1
#define PdData_DP					BIT2
#define PdData_TBT					BIT3
#define PdData_HPD					BIT4
#define PdData_USB4					BIT5

/* [0x70] FAStat */
#define PORT_PARTNER_CONN_STATUS    BIT0    // 0: Port not connected to partner  1: Port connected to partner
#define CC_POLARITY                 BIT1    // 0: CC1  1: CC2
#define DFP_ATTACHED                BIT2    // 0: UFP  1: DFP
#define PWR_ATTACHED                BIT3    // 0: source  1: sink

/* [0x74] PD_DP_Status */
#define Port_DP_HPD         		BIT0   	// 1: HPD high

/* [0x7E] RSP_STATUS */
#define PD_PRSwapComplete 			BIT0
#define PD_Cmd1Complete   			BIT1
#define PD_NewContractAsCons   		BIT4
#define PD_NewContractAsProv   		BIT5
#define PD_SourceCapMsgReady   		BIT6
#define PD_4CC_SRDY_Busy        	BIT7



/*
 * RTK FlowVar[PD_FLOWSIZE] ; Offset : 0x5F~0x61
 */
#define rtSet_INIT				BIT0
#define rtGet_IC_STS			BIT1
#define rtGet_PDO				BIT2
#define rtSet_PORT_PWR			BIT3
#define rtGet_VDM				BIT4
#define rtSet_VDM				BIT5
#define rtGet_VDO				BIT6
#define rtSet_TPC_CSD_OpMode	BIT7

#define rtSet_Mux_reset			BIT0
#define	rtSet_SYS_PWR_STATE		BIT1
#define rtSet_reconnector		BIT2
#define rtSet_SrcPDO			BIT3
#define rtSet_DP_CFG_VDO		BIT4
#define rtSet_BBR_en			BIT5
#define rtSet_SnkPDO			BIT6
#define rtSet_PRSwap			BIT7

#define rtSet_Alert				BIT0
#define rtSet_Mod_ID			BIT1	// for Unify PD FW, set mode Id by project device.
#define rtGet_Mod_ID			BIT2	// for Unify PD FW, Get mode Id by project device.
#define rtGet_PORT_PWR			BIT3
#define rtSet_Pd_Reset			BIT4
#define rtSet_AuxMux_Auto		BIT5
#define rtSet_Retimer_FW_mode   BIT6

/*
 * TI FlowVar[PD_FLOWSIZE] ; Offset : 0x5F-0x61
 */
#define tiGet_PDO 			BIT0
#define tiGet_RDO 			BIT1
#define tiGet_SVID			BIT2
#define tiGet_Status		BIT3
#define tiGet_PdStatus		BIT4
#define tiGet_DataStatus	BIT5
#define tiGet_PwrStatus		BIT6
#define tiGet_Version 		BIT7

#define tiGet_OTP_Config	BIT0
#define tiGet_CusVer		BIT1
#define tiClr_DeadBat 		BIT2
#define tiGet_ActivePDO     BIT3
#define tiGet_VIDStatus     BIT4

#endif /* ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE == MULTI_PD)) */



#endif

