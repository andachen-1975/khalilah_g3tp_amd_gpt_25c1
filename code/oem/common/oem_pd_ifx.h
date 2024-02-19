

#ifndef _OEM_PD_IFX_H_
#define _OEM_PD_IFX_H_

#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE == IFX_PD))
typedef struct _T_PD_DATA_
{
	BYTE   Pd_TypeCStatus;				//offset (PD_MemBase0 + 0x20)
	BYTE   Status1;						//offset (PD_MemBase0 + 0x21)
	BYTE   Pd_SwapResult;				//offset (PD_MemBase0 + 0x22)
	BYTE   Status3;						//offset (PD_MemBase0 + 0x23)
	BYTE   PwrStat;						//offset (PD_MemBase0 + 0x24)
	BYTE   SVIDMsgID;					//offset (PD_MemBase0 + 0x25)
	BYTE   FAStat;					    //offset (PD_MemBase0 + 0x26)
	BYTE   PD_DP_Status;				//offset (PD_MemBase0 + 0x27)
	WORD   SVID;						//offset (PD_MemBase0 + 0x28)
	WORD   ContractCurrent;				//offset (PD_MemBase0 + 0x2A)
	WORD   ContractVolt;				//offset (PD_MemBase0 + 0x2C)
	WORD   ContractWatt;				//offset (PD_MemBase0 + 0x2E)
	BYTE   dly_get_pdo: 4;				//offset (PD_MemBase0 + 0x30)
	BYTE   reserved: 4;
	BYTE   bdbg1;						//offset (PD_MemBase0 + 0x31)
	BYTE   bdbg2;						//offset (PD_MemBase0 + 0x32)
	BYTE   bdbg3;						//offset (PD_MemBase0 + 0x33)
} xdata T_PD_DATA_, *P_PD_DATA_;



//Pd_TypeCStatus
//#define PdPortConnect			BIT0 		// 0 : Port not connected to partner  1: Port connected to partner
//#define PdCCPolarity			BIT1 		// 0 : CC1 	1: CC2
//#define PdRaStatus			BIT5 		// 1 : CCG detects Ra (only in DFP mode)
#define PdPortConnect			BIT0		// 0 : Port not connected to partner  1: Port connected to partner
#define PdCCPolarity			BIT1		// 0 : CC1 	1: CC2
#define PdCurDataRole			BIT2		// 0 : UFP ,	1: DFP
#define PdCurPowrRole			BIT3		// 0 : Source,	1: Sink
#define PdCurContract			BIT4		// 0 : No Contract exists, 1: Contract Exists
#define PdPowrConnect			BIT5		// 1 : connection present, 0: No connection


//Pd_PdStatus
#define PDCurContract			BIT0 		// real BIT10
#define PDCurPowrRole			BIT1 		// real BIT8 ; 0: Sink 1: Source
#define PDCurDataRole			BIT2 		// real BIT6 ; 0: UFP	1: DFP
//Status3
#define F_PD_PowerSource			BIT0		//	1 : Power From this Port
#define F_PD_PowerEnable			BIT1		//	1 : Power From this Port
#define PdPortEnableDone		BIT2		//	1 : Power From this Port done
#define PdPortFisrt 			BIT3		//	1 : Limit Port Power
#define PdPortPwrLimit			BIT4		//	1 : Limit Port Power
#define F_PD_PortEnable			BIT5		//	1 : Enable Port
#define PdPortLearn				BIT6		//	1 : Learning mode
#define PdPortSetDisable		BIT7

//PwrStat
#define PD_Enable				BIT0
#define PD_Hp					BIT1
#define PD_Ada					BIT2
#define PD_Dev					BIT3
#define PD_Limit				BIT4
#define PdPortNeedDisable		BIT7

//FAStat
#define F_PORT_PARTNER_CONN_STATUS	BIT0    // 0: Port not connected to partner 1: Port connected to partner
#define F_CC_POLARITY             	BIT1    // 0: CC1  1: CC2
#define F_DFP_ATTACHED            	BIT2    // 0: UFP  1: DFP
#define F_PWR_ATTACHED             	BIT3    // 0: source  1: sink

//PD_DP_Status
#define	Port_DP_HPD                	BIT0  	//1: HPD high @CH_C0xx
#endif

#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & IFX_PD))


//#define IFX_ADDR 				0x80		// D11 PRJ 0x10 for A-test.  [CCG5 only 0x08(7)/0x10(8) ; 0x40(7)/0x80(8) ; 0x42(7)/0x84(8)]
#define IFX_ADDR 				0x10			// G3K/L change to PD CCG6127 page 46.
#define IFX_SMBusCH 			SmPD_Ch
#define PD_SMBusCH				SmPD_Ch			// for keeping SMBus channel as ALT during Sx power state
/* ----------------------- */
/*  Fucntio macro          */
/* ----------------------- */
#define PD_CmdAddr_MSB(x)  (unsigned char)(x>>8)
#define PD_CmdAddr_LSB(x)  (unsigned char)(x)

/* --------------------------- */
/* State of u8PD_DoProc_Step [BGN] */
/* u8PD_DoProc_Step = {0:8} for    */
/* --------------------------- */
#define OEM_PD_EVENT_IDLE                   0xFF

#define OEM_Enable_PORTAll                  0x0E
#define OEM_Disable_PORTAll                 0x0F
#define OEM_EVENT_INIT                      0x10

#define OEM_CHECK_TYPEC_STATUS_PORT0        0x11
#define OEM_DR_SWAP_PORT0                   0x12
#define OEM_VDM_DISCOVER_SVIDS_PORT0        0x13
#define OEM_VDM_DISCOVER_IDENT_PORT0        0x14
#define OEM_RECEIVED_VDM_PORT0              0x15
#define OEM_CHECK_PD_STATUS_PORT0           0x16
#define OEM_PD_VERSION_PORT0                0x18
#define OEM_RECEIVED_SOURACE_CAP_PORT0      0x1A
#define OEM_RECEIVED_PD_CONTRACT_PORT0      0x1B
#define OEM_RECEIVED_ACCEPT_MESSAGE_PORT0   0x1C
#define OEM_RECEIVED_SINK_CAP_PORT0         0x1D
#define OEM_RECEIVED_DR_SWAP_MSG_PORT0      0x1E
#define OEM_GET_CURRENT_PDO_PORT0           0x1F

#define OEM_GET_ALT_MODE_CMD_PORT0          0x30
#define OEM_GET_PORT_INTR_STATUS_PORT0      0x31
#define OEM_OVP_TO_RESET_DEVICE_PORT0       0x32
#define OEM_GET_HP_ALT_MODE_STATUSPORT0     0x33
#define OEM_RECEIVED_SINK_PDO_PORT0     	0x34
#define OEM_Enable_PORT0                    0x35
#define OEM_Disable_PORT0                   0x36
#define OEM_GET_DP_STATUS_UPDATE_PORT0      0x37      //@@CH_350500-5
#define OEM_InfoPowerState_OS_PORT0         0x38


#define OEM_CHECK_TYPEC_STATUS_PORT1        0x21
#define OEM_DR_SWAP_PORT1                   0x22
#define OEM_VDM_DISCOVER_SVIDS_PORT1        0x23
#define OEM_VDM_DISCOVER_IDENT_PORT1        0x24
#define OEM_RECEIVED_VDM_PORT1              0x25
#define OEM_CHECK_PD_STATUS_PORT1           0x26
#define OEM_PD_VERSION_PORT1                0x28
#define OEM_RECEIVED_SOURACE_CAP_PORT1      0x2A
#define OEM_RECEIVED_PD_CONTRACT_PORT1      0x2B
#define OEM_RECEIVED_ACCEPT_MESSAGE_PORT1   0x2C
#define OEM_RECEIVED_SINK_CAP_PORT1         0x2D
#define OEM_RECEIVED_DR_SWAP_MSG_PORT1      0x2E
#define OEM_GET_CURRENT_PDO_PORT1           0x2F

#define ICL_CTRL_REG            0x0040 // 0x40 - 0x6F
#define ICL_STS_REG             0x0042 // 0x40 - 0x6F
#define ICL_B_RETIMER_CMD_REG           0x0046 //  update retimer bbr


#define OEM_GET_ALT_MODE_CMD_PORT1          0x40
#define OEM_GET_PORT_INTR_STATUS_PORT1      0x41
#define OEM_OVP_TO_RESET_DEVICE_PORT1       0x42
#define OEM_GET_HP_ALT_MODE_STATUSPORT1     0x43
#define OEM_RECEIVED_SINK_PDO_PORT1         0x44
#define OEM_Enable_PORT1                    0x45
#define OEM_Disable_PORT1                   0x46


//#define OEM_Enable_PORTAll                  0x65
#define OEM_Disable_PORT                    0x66

/* ----------------------- */
/* State of u8PD_DoProc_Step [END] */
/* ----------------------- */


/* ----------------------- */
/* IFX command register [BGN] */
/* (Refer Table 22)        */
/* ----------------------- */
#define CY_PD_REG_DEVICE_MODE_ADDR          0x0000
#define CY_PD_REG_BOOT_MODE_REASON          0x0001
#define CY_PD_REG_GET_SI_ID_ADDR            0x0002
#define CY_PD_REG_BOOT_LOADER_LAST_ROW      0x0004
#define CY_PD_REG_INTR_REG_ADDR             0x0006
#define CY_PD_JUMP_TO_BOOT_REG_ADDR         0x0007
#define CY_PD_REG_RESET_ADDR                0x0008
#define CY_PD_REG_ENTER_FLASH_MODE_ADDR     0x000A
#define CY_PD_REG_VALIDATE_FW_ADDR          0x000B
#define CY_PD_REG_FLASH_READ_WRITE_ADDR     0x000C  //FLASH_ROW_READ_WRITE Register
#define CY_PD_REG_READ_ALL_VERSION          0x0010
#define CY_PD_REG_READ_FW2_VERSION          0x0020
#define CY_PD_REG_FIRMWARE_BINARY_LOCATION  0x0028
#define CY_PD_REG_PDPORT_ENABLE             0x002C
#define CY_PD_REG_SLEEP_CTRL                0x002D
#define CY_PD_REG_BATTERY_STAT              0x002E
#define CY_PD_REG_UCSI_STATUS               0x0038
#define CY_PD_REG_UCSI_CONTROL              0x0039
#define CY_PD_REG_SYS_PWR_STATE             0x003B // 1 byte. Bit(1:0) b00 -> S0; b01 -> S3 ; b10 -> S4 ; b11 -> S5.
#define CY_PD_REG_VENDOR_SPECIFIC           0x0040 // 0x40 - 0x6F
#define CY_PD_REG_RESPONSE_REGISTER         0x007E

#define CY_PD_REG_U_VDM_CTRL_ADDR_P0        0x1000
#define CY_PD_REG_U_VDM_CTRL_ADDR_P1        0x2000
//#define CY_PD_REG_EFFECTIVE_SOURCE_PDO_MASK_P0 0x1002
//#define CY_PD_REG_EFFECTIVE_SOURCE_PDO_MASK_P1 0x2002
//#define CY_PD_REG_EFFECTIVE_SINK_PDO_MASK_P0   0x1003
//#define CY_PD_REG_EFFECTIVE_SINK_PDO_MASK_P1   0x2003
#define CY_PD_REG_EFFECTIVE_SINK_PDO_P0		0x1003
#define CY_PD_REG_EFFECTIVE_SINK_PDO_P1		0x2003

#define CY_PD_REG_SELECT_SOURCE_PDO_P0   	0x1004
#define CY_PD_REG_SELECT_SOURCE_PDO_P1   	0x2004

#define CY_PD_REG_SELECT_SINK_PDO_P0   		0x1005
#define CY_PD_REG_SELECT_SINK_PDO_P1   		0x2005



//#define CY_PD_REG_SELECT_SOURCE_PDO         0x00
//#define CY_PD_REG_SELECT_SINK_PDO           0x00
#define CY_PD_REG_PD_CONTROL_P0             0x1006
#define CY_PD_REG_PD_CONTROL_P1             0x2006

#define CY_PD_REG_PORT_INTR_STATUS_P0       0x1034
#define CY_PD_REG_PORT_INTR_STATUS_P1       0x2034

#define CY_PD_REG_PD_STATUS_P0              0x1008
#define CY_PD_REG_PD_STATUS_P1              0x2008
#define CY_PD_REG_TYPE_C_STATUS_P0          0x100C
#define CY_PD_REG_TYPE_C_STATUS_P1          0x200C
#define CY_PD_REG_CURRENT_PDO_P0            0x1010
#define CY_PD_REG_CURRENT_PDO_P1            0x2010
#define CY_PD_REG_CURRENT_RDO_P0            0x1014
#define CY_PD_REG_CURRENT_RDO_P1            0x2014
#define CY_PD_REG_CURRENT_CABLE_VDO_P0      0x1018
#define CY_PD_REG_CURRENT_CABLE_VDO_P1      0x2018
//#define CY_PD_REG_DISPLAY_PORT_STATUS       0x40
//#define CY_PD_REG_DISPLAY_PORT_CONFIG       0x44
//#define CY_PD_REG_ALTERNATE_MODE_MUX_SELECTION  0x45
#define CY_PD_REG_EVENT_MASK_P0             0x1024
#define CY_PD_REG_EVENT_MASK_P1             0x2024
#define CY_PD_REG_EC_DP_MUX_CONTROL_P0      0x104F // for Port0 with F10 Display Port high resolution configure.
#define CY_PD_REG_EC_DP_MUX_CONTROL_P1      0x204F // for Port1 with F10 Display Port high resolution configure.

#define CY_PD_REG_RESPONSE_ADDR_P0          0x1400
#define CY_PD_REG_RESPONSE_ADDR_P1          0x2400
#define CY_PD_REG_RESPONSE_ADDR_DEVICE		0x007E
//--------------------------------------------------
#define CY_PD_REG_BOOTDATA_MEMEORY_ADDR_P0  0x1404
#define CY_PD_REG_BOOTDATA_MEMEORY_ADDR_P1  0x2404
#define CY_PD_REG_FWDATA_MEMEORY_ADDR_P0    0x1800
#define CY_PD_REG_FWDATA_MEMEORY_ADDR_P1    0x2800

#define CY_PD_REG_ALT_MODE_CMD_P0           0x101C
#define CY_PD_REG_ALT_MODE_CMD_P1           0x201C


#define CY_PD_REG_ALT_MODE_STATUS_P0        0x102B
#define CY_PD_REG_ALT_MODE_STATUS_P1        0x202B


#define CY_PD_REG_CONSUMER_PATH_CTRL_P0		0x1032
#define CY_PD_REG_CONSUMER_PATH_CTRL_P1     0x2032



/* ----------------------- */
/* IFX command register [END] */
/* ----------------------- */



/* ----------------------- */
/* INTR_REG (Reg.0x0006)    */
/* ----------------------- */
typedef enum
{
	CY_PD_INTR_REG_DO_NOTHING = 0x00,   // 0x00
	CY_PD_INTR_REG_CLEAR_RQT,           // 0x01
	CY_PD_INTR_REG_CLEAR_PORT0,         // 0x02
	CY_PD_INTR_REG_CLEAR_PORT1 = 0x04,  // 0x04
	CY_PD_INTR_REG_CLEAR_UCSI  = 0x80,   // 0x80
} cy_pd_intr_reg_t;


/* ----------------------- */
/* VDM_CONTROL (Reg.0x1000/0x2000) */
/* ----------------------- */
typedef enum
{
	CY_PD_VDM_CTRL_MODE_SOP = 0,        // 0x00
	CY_PD_VDM_CTRL_MODE_SOP_PRIME,      // 0x01
	CY_PD_VDM_CTRL_MODE_SOP_PRIME_PRIME,// 0x02
} cy_pd_vdm_ctrl_m;


/* ----------------------- */
/* PD_CONTROL (Reg.0x1006/0x2006) */
/* ----------------------- */
typedef enum
{
	CY_PD_CTRL_SET_TYPE_C_DEFAULT_PROFILE = 0x00, // 0x00
	CY_PD_CTRL_SET_TYPE_C_1P5A_PROFILE,           // 0x01
	CY_PD_CTRL_SET_TYPE_C_3A_PROFILE,             // 0x02
	CY_PD_CTRL_TRIGGER_DATA_ROLE_SWAP = 0x05,     // 0x05
	CY_PD_CTRL_TRIGGER_POWER_ROLE_SWAP,           // 0x06
	CY_PD_CTRL_SWITCH_ON_VCONN,                   // 0x07
	CY_PD_CTRL_SWITCH_OFF_VCONN,                  // 0x08
	CY_PD_CTRL_TRIGGER_VCONN_ROLE_SWAP,           // 0x09
	CY_PD_CTRL_RETRIEVE_SOURCE_CAPABILITIES,      // 0x0A
	CY_PD_CTRL_RETRIEVE_SINK_CAPABILITIES,        // 0x0B
	CY_PD_CTRL_SEND_GOTOMIN_MESSAGE,              // 0x0C
	CY_PD_CTRL_SEND_HARD_RESET,                   // 0x0D
	CY_PD_CTRL_SEND_SOFT_RESET,                   // 0x0E
	CY_PD_CTRL_SEND_CABLE_RESET,                  // 0x0F
	CY_PD_CTRL_EC_INITIALIZATION_COMPLETE = 0x10, // 0x10
	CY_PD_CTRL_PORT_DISABLE,                      // 0x11
	CY_PD_CTRL_SEND_SOFT_RESET_SOP_PRIME,         // 0x12
	CY_PD_CTRL_SEND_SOFT_RESET_SOP_DPRIME,        // 0x13
	CY_PD_CTRL_CHANGE_PD_PORT_PARAMETERS,         // 0x14
	CY_PD_CTRL_ABORT_PENDING_PD_COMMAND,          // 0x15
	CY_PD_CTRL_READ_SRC_PDO = 0x20,               // 0x20
	CY_PD_CTRL_READ_SINK_PDO,                     // 0x21
} cy_pd_ctrl_t;


/* ----------------------- */
/*  Response Codes (Reg.0x1400) */
/* ----------------------- */
typedef enum
{
	/* Table 1 - Response Codes */
	CY_PD_RESP_NO_RESPONSE = 0x00,                // 0x00
	//CY_PD_RESP_BUSY,
	CY_PD_RESP_SUCCESS = 0x02,                    // 0x02
	CY_PD_RESP_FLASH_DATA_AVAILABLE = 0x03,
	//CY_PD_RESP_SILICON_ID_AVAILABLE,
	CY_PD_RESP_INVALID_COMMAND = 0x05,            // 0x05
	CY_PD_RESP_COLLISION_DETECTED = 0x06,         // 0x06
	CY_PD_RESP_FLASH_UPDATE_FAILED = 0x07,        // 0x07
	CY_PD_RESP_INVALID_FW = 0x08,                 // 0x08
	CY_PD_RESP_INVALID_ARGUMENTS = 0x09,          // 0x09
	CY_PD_RESP_NOT_SUPPORTED = 0x0A,              // 0x0A
	//CY_PD_RESP_INVALID_SIGNATURE,
	CY_PD_RESP_TRANSACTION_FAILED = 0x0C,         // 0x0C
	//CY_PD_RESP_PD_COMMAND_FAIL = 0x0D,          // 0x0D
	CY_PD_RESP_DEVICE_BUSY = 0x0D,                // 0x0D
	CY_PD_RESP_UNDEFINED = 0x0F,                  // 0x0F
	CY_PD_RESP_Read_PDO_Data,                     // 0x10
	CY_PD_RESP_CMD_Aborted,                       // 0x11
	CY_PD_RESP_Port_Busy,                         // 0x12

	/* Table 2 - Events and Asynchronous Message Codes */
	CY_PD_RESP_RESET_COMPLETE = 0x80,             // 0x80
	CY_PD_RESP_MESSAGE_QUEUE_OVERFLOW,            // 0x81

	/* Type C specific events */
	CY_PD_RESP_OVER_CURRENT_DETECTED,             // 0x82
	CY_PD_RESP_OVER_VOLTAGE_DETECTED,             // 0x83
	CY_PD_RESP_TYPC_C_CONNECTED,                  // 0x84
	CY_PD_RESP_TYPE_C_DISCONNECTED,               // 0x85

	/* PD Specific events and asynchronous messages */
	CY_PD_RESP_PD_CONTRACT_ESTABLISHED,           // 0x86
	CY_PD_RESP_DR_SWAP,                           // 0x87

	CY_PD_RESP_PS_RDY_MESSAGE = 0x8A,             // 0x8A
	CY_PD_RESP_GOTOMIN_MESSAGE,                   // 0x8B
	CY_PD_RESP_ACCEPT_MESSAGE,                    // 0x8C
	CY_PD_RESP_REJECT_MESSAGE,                    // 0x8D
	CY_PD_RESP_WAIT_MESSAGE,                      // 0x8E
	CY_PD_RESP_HARD_RESET,                        // 0x8F
	CY_PD_RESP_VDM_RECEIVED,                      // 0x90
	CY_PD_RESP_SOURCE_CAPABILITIES_MESSAGE,       // 0x91
	CY_PD_RESP_SINK_CAPABILITIES_MESSAGE,         // 0x92
	CY_PD_RESP_DP_ALTERNATE_MODE,                 // 0x93
	CY_PD_RESP_DP_DEVICE_CONNECTED,               // 0x94
	CY_PD_RESP_DP_DEVICE_NOT_CONNECTED,           // 0x95
	CY_PD_RESP_DP_SID_NOT_FOUND,                  // 0x96
	CY_PD_RESP_MULTIPLE_SVID_DISCOVERED,          // 0x97
	CY_PD_RESP_DP_FUNCTION_NOTSUPPORTED,          // 0x98
	CY_PD_RESP_DP_PORT_CONFIG_NOT_SUPPORTED,      // 0x99
	CY_PD_RESP_HARD_RESET_SENT_TO_PORT,           // 0x9A
	CY_PD_RESP_SOFT_RESET_SENT_TO_PORT,           // 0x9B
	CY_PD_RESP_CABLE_RESET_SENT_TO_EMCA,          // 0x9C
	CY_PD_RESP_SOURCE_DISABLE_STATE_ENTERED,      // 0x9D
	CY_PD_RESP_SENDER_RESPONSE_TIMER_TIMEOUT,     // 0x9E
	CY_PD_RESP_NO_VDM_RESPONSE_RECEIVED,          // 0x9F
	CY_PD_RESP_UNEXPECTED_VOLTAGE_VBUS,           // 0xA0
	CY_PD_RESP_TYPEC_ERROR_RECOVERY,              // 0xA1
	CY_PD_RESP_NOTSUPPORT_MSG_RECV = 0xA4,        // 0xA4
	CY_PD_RESP_EMCA_DETECTED = 0xA6,              // 0xA6
	CY_PD_RESP_Cable_Discovery_Failed,            // 0xA7
	CY_PD_RESP_RP_CHANGE_DETECTED = 0xAA,         // 0xAA
	CY_PD_RESP_Alternate_Mode_event = 0xB0,       // 0xB0
	CY_PD_RESP_Alternate_Mode_Hardware_event,     // 0xB1
	CY_PD_RESP_Hardware_error = 0xB8,             // 0xB8
	CY_PD_RESP_Sink_Standby = 0xBE,     // 0xBE
	CY_PD_INVALID_RESPONSE_CODE = 0xFF,           // 0xFF

} cy_pd_resp_t;


/* ----------------------- */
/*   VMD command list      */
/* ----------------------- */
typedef enum
{
	CY_PD_VDM_CMD_DISCOVER_IDENT 	= 0x01,
	CY_PD_VDM_CMD_DISCOVER_SVID	 	= 0x02,
	CY_PD_VDM_CMD_DISCOVER_MODES	= 0x03,
	CY_PD_VDM_CMD_ENTER_MODE	 	= 0x04,
	CY_PD_VDM_CMD_EXIT_MODE	 		= 0x05,
	CY_PD_VDM_CMD_ATTENTION		 	= 0x06,
	CY_PD_VDM_CMD_SETCONFIG		 	= 0x10,
	CY_PD_VDM_CMD_GETCONFIG			= 0x11,
	CY_PD_VDM_CMD_SETVWIRE			= 0x12,
	CY_PD_VDM_CMD_GETVWIRE			= 0x13,
	CY_PD_VDM_CMD_SETDATA			= 0x14,
	CY_PD_VDM_CMD_GETDATA			= 0x15,
} cy_pd_vdm_cmd_t;


typedef enum
{
	CY_PD_VDM_CMDTYPE_INITIATOR	= 0x00,
	CY_PD_VDM_CMDTYPE_ACK		= 0x01,
	CY_PD_VDM_CMDTYPE_NAK		= 0x02,
	CY_PD_VDM_CMDTYPE_BUSY		= 0x03,
} cy_pd_vdm_cmd_type_t;


/* ----------------------- */
/*  PD_INT servie step for PD_ReadRspCode_Step  */
/* ----------------------- */
typedef enum
{
	PD_READ_INTR_REG = 0x00,    // 0x00
	PD_READ_RspCode,            // 0x01
	PD_WRITE_INTR_REG_CLEAR,    // 0x02
	PD_ReadRspCode_Stall,       // 0x03
} cy_Read_Rspcmd_t;

typedef struct IFX_BYTE_CMD
{
	WORD addr;	// IFX Register Address
	BYTE value;	// Value of Addr
} sIFX_BYTE_CMD;


#define delay_get_pdo_time 	10		//  timer base 10 ms , max = 150 ms (4 bits)


//Total number of virtual wire registers maintained by host
#define HP_ALT_HOST_VWIRE_REG_COUNT 	5
//Total number of virtual wire registers maintained by connected devices
#define HP_ALT_DEVICE_VWIRE_REG_COUNT 2
// Hp Alt Mode version number
#define HPAM_V1  1  //Version 1.0


//Broadcast address for HP Alternate Mode VDMs
#define HP_ALT_MODE_BROADCAST_ADDR  0x3FFFF


//Different vWire operations
#define HP_ALT_VW_OP_RESERVED   0x00
#define HP_ALT_VW_OP_DEASSERT   0x01    //De-assert a signal
#define HP_ALT_VW_OP_ASSERT     0x02    //Assert a signal
#define HP_ALT_VW_OP_TOGGLE     0x03    //Toggle a signal
#define HP_ALT_VW_OP_SAMPLE     0x04    //Sample a signal
#define HP_ALT_VW_OP_ONESHOT    0x08    //Value active for this message only


//extern void PD_SetProcEvent(XBYTE evt, XBYTE len);
//extern void OemPd_Runtime_WatchDog(void);
//extern BYTE OemPd_ErrRecovry_PWRcheck(void);
//extern void OemPd_Main_Center(void);
//extern void OemPd_Intertupt_handle(void);
//extern void OemPd_ParamInit(void);





#define HPALT_AM1_ADDR  0x08    // The root HOOK address for PD1
#define HPALT_AM2_ADDR  0x09    // The root HOOK address for PD2
#define HPALT_BC_ADDR   0x3FFFF // Broadcast from host
#define HPALT_HOST_ADDR 0x00    // To the host


//Different vWire Indices
#define HP_ALT_VW_INDEX_05H                      0x05
#define HP_ALT_VW_SLP_S3                   BIT0
#define HP_ALT_VW_SLP_S4                   BIT1
#define HP_ALT_VW_SLP_S5                   BIT2
//#define HP_ALT_VW_RESET                    BIT3
//#define HP_ALT_VW_WOL_DISABLE              BIT4
//#define HP_ALT_VW_LPS                      BIT5
//#define HP_ALT_VW_DOCK_RESET               BIT6
//#define HP_ALT_VW_MODERN_STANDBY_V3        BIT8

#define HP_ALT_VW_INDEX_10H                      0x10
#define HP_ALT_VW_PWR_LED_ON               BIT4		//   LED on / off
#define HP_ALT_VW_PWR_LED_PATTERN_ON       BIT5		//  BREATH / BLINK on off
#define HP_ALT_VW_PWR_LED_PATTERN_SELECT   BIT6		//  1. BREATH  0:BLINK

#define HP_ALT_VW_INDEX_11H                      0x11
#define HP_ALT_VW_PWR_BTN_SUPPORT          BIT0
#define HP_ALT_VW_PWR_LED_SUPPORT          BIT1
//#define HP_ALT_VW_WOL_SUPPORT              BIT2
//#define HP_ALT_VW_OOB_HBMA_SUPPORT         BIT3
//#define HP_ALT_VW_NIC_DISABLE_SUPPORT      BIT4
//#define HP_ALT_VW_DP_SWITCH_SUPPORT        BIT5
//
#define HP_ALT_VW_INDEX_12H                      0x12
#define HP_ALT_VW_PWR_BTN_EVENT            		BIT0
//#define HP_ALT_VW_WOL_WAKE_EVENT           BIT1
//#define HP_ALT_VW_OOB_USB_WAKE_EVENT       BIT2

#define HP_ALT_CCG_BUFFERLEN			(4+4+20)		// HEADER + SUBHEADER + VDO_MAX*4







//extern BYTE PD_VDMCtrl_Px(BYTE port_num, BYTE PackageType, BYTE Lenght);
//extern void UsbcHpAltSetModeEnter(UINT8 port);
//extern void UsbcHpAltSetModeExit(UINT8 port);
//extern void HpAltHandleModeEntry(UINT8 port);
//extern void HpAltHandleModeExit(UINT8 port);
//extern void HpAltSendDiscoverModeVdm(UINT8 port);
//extern void HPAltSetConfig(UINT8 port);
//extern BYTE PD_HPAlt_GetVWire(UINT8 port);
//extern BYTE PD_HPAlt_SetVWire(UINT8 port , UINT8 OPCode , UINT8 INDEX , UINT8 DATA0, UINT8 DATA1);
//extern void PD_HPAlt_SyncLedStatus(BYTE port);
//extern void PD_HPAlt_SetPwrBtnEnable(UINT8 port);
//extern void PD_HPAlt_ChkVWMsg(BYTE port);
//extern void IfxPDHPALTModeHandler(BYTE port);
//extern void PD_Proc_VDMMsgReceive(BYTE port, BYTE MsgLen);
//extern void UsbcHpAltSetModeEnter(UINT8 port);
//extern void IfxSetPDAltModeHighResolutionMode(void);
//extern BYTE PD_Get_DeviceInfo(WORD WCMD, BYTE RLen, XBYTE *bVarRd);

extern void PD_InfoPowerState_S0(void);
extern void PD_InfoPowerState_S3(void);
extern void PD_InfoPowerState_S5(void);
extern void PD_InfoPowerState_OS(BYTE PortN);

extern void PD_Reset_CMD(void);


extern BYTE IfxPDGetPowerPath(BYTE Port_Num);
extern BYTE IfxPDSetPowerDisable(BYTE Port_Num);
extern BYTE IfxPDSetPowerEnable(BYTE Port_Num);
//extern BYTE PD_PowerPathCtrl(BYTE port_num, BYTE onoff);
extern void IfxPDHPALTModeHandler(BYTE port);


extern void IfxT1msTask(void);
extern void IfxT5msTask(void);
extern void IfxT10msTask(void);
extern void IfxT1000msTask(void);
extern void IfxT500msTask(void);
extern void IfxPDPowerOnInit(void);

#endif

#endif // _OEM_PD_IFX_H_

