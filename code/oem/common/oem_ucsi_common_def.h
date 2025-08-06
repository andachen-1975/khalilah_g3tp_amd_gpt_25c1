/*******************************************************************************
* Copyright (C) 2016 ITE Tech. Inc. All rights reserved.
* FileName: ucsi.h
* Author  : Shawn Wang (ite01347)
* Version :
* Date    : 2016-3-22
* Brief   :
*******************************************************************************/
#ifndef _UCSI_COMMON_DEF_H_
#define _UCSI_COMMON_DEF_H_

#include "oem_pd_common_def.h"

#if (UCSI_SUPPORT)
#if (PD_PortAll > 1)
	#define PPM_NUM_CONNECTORS		PD_PortAll
#else
	#define PPM_NUM_CONNECTORS		1
#endif

// Data structure
// Table 3-1, 3-2, 3-3
typedef struct _T_UCSI_DATA_
{
	/* BCD version of the UCSI Spec.(PPM->OPM) */
	//WORD u16Version;			// 0x00 - 0x01
	BYTE ucsiversion[2];		// 0x00 - 0x01
	WORD u16Reserved;			// 0x02 - 0x03

	/* USB Type-C Command Status & Connector Change Indication(PPM->OPM) */
	union
	{
		BYTE byte[4];
		struct
		{
			FIELD b1Reserved: 1;			//00: Reserved(1)
			FIELD b7CCI: 7;					//01: Connector Change Indicator(7)
			FIELD b8DataLen: 8;				//08: Data Length(8)
			FIELD b8Reserved: 8;			//16: Reserved(8)
			FIELD b24Reserved: 1;			//24: Reserved(1)
			FIELD b1IdrNotSupported: 1;		//25: Not Supported Indicator(1)
			FIELD b1IdrCancelCompleted: 1;	//26: Cancel Completed Indicator(1)
			FIELD b1IdrResetCompleted: 1;	//27: Reset Completed Indicator(1)
			FIELD b1IdrBusy: 1;				//28: Busy Indicator(1)
			FIELD b1IdrAckCmd: 1;			//29: Ack Cmd Indicator(1)
			FIELD b1IdrError: 1;			//30: Error Indicator(1)
			FIELD b1IdrCmdCompleted: 1;		//31: Cmd Completed Indicator(1)
		} field;
	} unCCI;

	/* USB Type-C Control(OPM->PPM) */
	struct
	{
		BYTE u8Cmd;			//Command
		BYTE u8DataLen;		//Data Length
		BYTE pCmdSpec[6];	//Command Specific
	} stControl;

	/* USB Type-C Message In(PPM->OPM) */
	BYTE pMsgIn[16];

	/* USB Type-C Message Out(OPM->PPM) */
	BYTE pMsgOut[16];
} T_UCSI_DATA, *P_UCSI_DATA;

// Capability data
// Table 4-13
typedef struct _T_CAPABILITY_DATA_
{
	BYTE bmAttributes[4];
	BYTE bNumConnectors;		//bit0~bit6, bit7: reserved
	BYTE bmOptionalFeatures[3];
	BYTE bNumAltModes;
	BYTE u8Reserved;
	BYTE bcdBCVersion[2];
	BYTE bcdPDVersion[2];
	BYTE bcdUSBTypeCVersion[2];
} T_CAPABILITY_DATA, *P_CAPABILITY_DATA;

// Table 4-42
typedef struct _T_CABLE_PROPERTY_
{
	BYTE u16SpeedSupported[2];
	BYTE u8CurrentCapability;
	BYTE b1VBUSInCable: 1;
	BYTE b1CableType: 1;
	BYTE b1Directionality: 1;
	BYTE b2PlugEndType: 2;
	BYTE b1ModeSupport: 1;
	BYTE b2Reserved: 2;
	BYTE b4Latency: 4;
	BYTE b4Reserved: 4;
} T_CABLE_PROPERTY, *P_CABLE_PROPERTY;

// Table 4-45
typedef struct T_CONNECTOR_STATUS
{
	//WORD u16StatusChange;		// 0x00 - 0x01
	BYTE u16statusChangeL;
	BYTE u16statusChangeH;
	union
	{
		//BYTE status_byte[2];
		WORD word;
		struct
		{
			FIELD b3PowerOpMode: 3;
			FIELD b1ConStatus: 1;
			FIELD b1PowerDir: 1;
			FIELD b8PartnerFlag_B123: 3;
			FIELD b8PartnerFlag_Reserve: 5;
			FIELD b3PartnerType: 3;
		} field;
	} MessageIn_2;				// 0x02 - 0x03

	BYTE u8RequestDataObj0;		// 0x04
	BYTE u8RequestDataObj1;		// 0x05
	BYTE u8RequestDataObj2;		// 0x06
	BYTE u8RequestDataObj3;		// 0x07

	union
	{
		BYTE byte;
		struct
		{
			FIELD b2BCStatus: 2;
			FIELD b4PvdrCapLimitReason: 4;
			FIELD b2Reserved: 2;
		} field;
	} MessageIn_7;				// 0x08

} T_CONNECTOR_STATUS, *P_CONNECTOR_STATUS;

typedef struct T_GET_PDOS
{
	BYTE cmd;
	BYTE datalength;
	BYTE connectornum: 7;
	BYTE PartPDO: 1;
	BYTE PDOoffset: 8;
	BYTE num_of_pdos: 2;
	BYTE SourceOrSinkPDOS: 1;
	BYTE SourceCapType: 2;
} T_GET_PDOS, *P_GET_PDOS;

typedef struct T_GET_PDOS_STATUS
{
	BYTE PDO[4];
	BYTE PDO1[4];
	BYTE PDO2[4];
	BYTE PDO3[4];
} T_GET_PDOS_STATUS, *P_GET_PDOS_STATUS;

enum PPM_STATE
{
	PPM_IDLE_0,		// Notification disabled
	PPM_IDLE_1,		// Notification enabled
	PPM_RESET_STATE,
	PPM_BUSY,
	PPM_PROCESS_CMD,
	PPM_SET_NOTIFY_EVENT,
	PPM_READ_LPM_EVENT,
	PPM_WAIT_CMD_ACK,
	// add_p2p_function>>
	PPM_WAIT_ASYNC_EV_ACK,
	// add_p2p_function<<
	PPM_PROCESS_OEM_CMD,
	PPM_STATE_MAX
};

#if (TYPEC_PD_TYPE & RTK_PD)

typedef union _typec_port_status_
{
	//WORD word;
	BYTE status_data[7];						/* [0x0D47:0x0D41]	*/ /* [0x0D49:0x0D43]/[0x0D50:0x0D4A]	*/
	struct
	{
		FIELD b3PowerOpMode: 3;
		FIELD b1ConStatus: 1;
		FIELD b1PowerDir: 1;

		//FIELD b8PartnerFlag_B123: 3;
		//FIELD b8PartnerFlag_Reserve: 5;
		//FIELD b3PartnerType: 3;

		FIELD b3PartnerType: 3;					/* [0x0D41]	*/ /* [0x0D43]/[0x0D4A]	*/
		FIELD b8PartnerFlag: 8;					/* [0x0D42]	*/ /* [0x0D44]/[0x0D4B]	*/

		FIELD RDO0: 8;							/* [0x0D43]	*/ /* [0x0D45]/[0x0D4C]	*/
		FIELD RDO1: 8;							/* [0x0D44]	*/ /* [0x0D46]/[0x0D4D]	*/
		FIELD RDO2: 8;							/* [0x0D45]	*/ /* [0x0D47]/[0x0D4E]	*/
		FIELD RDO3: 8;							/* [0x0D46]	*/ /* [0x0D48]/[0x0D4F]	*/
		FIELD batterychargingstatus: 2;
		FIELD providecaplimitreason: 4;
		FIELD reserve: 2;						/* [0x0D47]	*/ /* [0x0D49]/[0x0D50]	*/
	} field;
} typec_port_status_data;
#endif

typedef struct _UCSI_Data
{
	UINT8   u8Ver_Buf[2];			/* [D1:D0] - */
	UINT8   u8Rev_Buf[2];			/* [D3:D2] - */
	UINT8   u8CCI_Buf[4];			/* [D7:D4] - */
	UINT8   u8CTRL_Buf[8];			/* [DF:D8] - */
	UINT8   u8MGI_Buf[16];     		/* [EF:E0] - (It shall be fixed at this address for BIOS/PPM access) */
	UINT8   u8MGO_Buf[16];     		/* [FF:F0] - (It shall be fixed at this address for BIOS/PPM access) */
} U_UCSI_Data;

//#pragma pack(1)
typedef struct _T_PPM_HANDLE_
{
	P_UCSI_DATA pUCSI;							/* [0x0D33:0x0D30]	*/
	BYTE con_num;								/* [0x0D34] 		*/
	WORD u32CmdTimeout;							/* [0x0D36:0x0D35]	*/
	BYTE E0cmd;									/* [0x0D37]			*/
	WORD u16NotifyMask;							/* [0x0D39:0x0D38]	*/
	WORD u16ErrorInfo;							/* [0x0D3B:0x0D3A]	*/
	BYTE u8State;								/* [0x0D3C]			*/
	BYTE u8finistateCmd;						/* [0x0D3D]			*/
	BYTE u8finistate_step;						/* [0x0D3E]			*/
	WORD u16Event[PPM_NUM_CONNECTORS];			/* [0x0D40:0x0D3F]	*/ /* [0x0D40:0x0D3F]/[0x0D42:0x0D41]	*/

#if (TYPEC_PD_TYPE & RTK_PD)
	typec_port_status_data uECevent_Port[PPM_NUM_CONNECTORS];	/* [0x0D47:0x0D41]	*/ /* [0x0D49:0x0D43]/[0x0D50:0x0D4A]	*/
	WORD delay;									/* [0x0D49:0x0D48]	*/ /* [0x0D52:0x0D51]					*/
	WORD pollingbatterychargingstatus_time;		/* [0x0D4B:0x0D4A]	*/ /* [0x0D54:0x0D53]					*/
	BYTE detect_battcharging;					/* [0x0D4C]			*/ /* [0x0D55]							*/
	BYTE totalconnum;							/* [0x0D4D]			*/ /* [0x0D56]							*/
	WORD notruntime;							/* [0x0D4F:0x0D4E]	*/ /* [0x0D58:0x0D57]					*/
	BYTE do_oem_ctrl_port;						/* [0x0D50]			*/ /* [0x0D59]							*/
	BYTE q_ack_time;							/* [0x0D51]			*/ /* [0x0D5A]							*/
	WORD power_on_delay;						/* [0x0D53:0x0D52]	*/ /* [0x0D5C:0x0D5B]					*/
#endif

#if (TYPEC_PD_TYPE & TI_PD)
	BYTE u8ProcessCmd;							/* [0x0D41]			*/ /* [0x0D43]							*/
	BYTE u8ProcessCmd_step;						/* [0x0D42]			*/ /* [0x0D44]							*/
	union
	{
		WORD word;
		struct
		{
			FIELD b3PowerOpMode: 3;
			FIELD b1ConStatus: 1;
			FIELD b1PowerDir: 1;
			FIELD b8PartnerFlag_B123: 3;
			FIELD b8PartnerFlag_Reserve: 5;
			FIELD b3PartnerType: 3;
		} field;
	} u16ECevent_Port[PPM_NUM_CONNECTORS];		/* [0x0D44:0x0D43]	*/ /* [0x0D46:0x0D45]/[0x0D48:0x0D47]	*/

	union
	{
		BYTE byte;
		struct
		{
			FIELD external_supply: 1;
			FIELD cam_mode_change: 1;
			FIELD b2BatteryChargingStatus: 2;
		} field;
	} u8ECevent1_Port[PPM_NUM_CONNECTORS];		/* [0x0D45]			*/ /* [0x0D49]/[0x0D4A]					*/

	union
	{
		WORD word;
		struct
		{
			FIELD b3PowerOpMode: 3;
			FIELD b1ConStatus: 1;
			FIELD b1PowerDir: 1;
			FIELD b8PartnerFlag_B123: 3;
			FIELD b8PartnerFlag_Reserve: 5;
			FIELD b3PartnerType: 3;
		} field;
	} u16ECevent_Port_last[PPM_NUM_CONNECTORS]; /* [0x0D47:0x0D46]	*/ /* [0x0D4C:0x0D4B]/[0x0D4E:0x0D4D]	*/

	union
	{
		BYTE byte;
		struct
		{
			FIELD external_supply: 1;
			FIELD cam_mode_change: 1;
			FIELD b2BatteryChargingStatus: 2;
		} field;
	} u8ECevent1_Port_last[PPM_NUM_CONNECTORS];	/* [0x0D48]			*/ /* [0x0D4F]/[0x0D50]					*/

	struct
	{
		BYTE Notify_PDO[4];  // 4 bytes - PDO	/* [0x0D4C:0x0D49]	*/ /* [0x0D54:0x0D51]/[0x0D5C:0x0D59]	*/
		BYTE Notify_RDO[4];  // 4 bytes - RDO	/* [0x0D50:0x0D4D]	*/ /* [0x0D58:0x0D55]/[0x0D60:0x0D5D]	*/
	} u16EC_P_RDO[PPM_NUM_CONNECTORS];
#endif

	//} T_PPM_HANDLE, *P_PPM_HANDLE;
} T_PPM_HANDLE;

typedef struct TI_PdBattery
{
	union
	{
		UINT16 Raw;
		struct
		{
			UINT16 DelayCount: 15;		//	A2:bit0 - A3:bit6	A4:bit0 - A5:bit6
			UINT16 ReDetectFlag: 1;		//	A3:bit7	、 A5:bit7
		} raw[2];
	} Ucsi;

} U_TI_PdBattery;

#define NORMAL_CHARGE_REDET_NEED 1
#define NORMAL_CHARGE_REDET_DONE 0

#define Sys45W_Slow_Massage	 		45

#define Sys65W_Slow_Massage	 		65
#define Sys65W_Not_Charge_Massage	45
#define Sys100W_Slow_Massage 		100
#define Sys100W_Not_Charge_Massage 	65


enum _POWER_OPERATION_MODE_
{
	PWR_NO_CONSUMER = 0,
	PWR_USB_TYPEC_DEFAULT,
	PWR_BC,
	PWR_PD,
	PWR_TYPEC_1_5A,
	PWR_TYPEC_3A,
	PWR_TYPEC_HP_3A
};

enum _USB_OPERATION_MODE_ROLE_
{
	USB_OP_DFP = 0,
	USB_OP_UFP,
	USB_OP_SWAP
};

enum _POWER_DIRECTION_MODE_ROLE_
{
	POWER_DIR_PROVIDER = 0,
	POWER_DIR_CONSUMER,
	POWER_DIR_SWAP
};

enum _RECIPIENT_NUM_
{
	RECIPIENT_CONN = 0,
	RECIPIENT_SOP,
	RECIPIENT_SOP_P,
	RECIPIENT_SOP_PP
};

enum _CONNECTOR_PARTNER_TYPE_
{
	TYPE_DFP = 1,
	TYPE_UFP,
	TYPE_PWR_CABLE_NO_UFP,
	TYPE_PWR_CABLE_UFP,
	TYPE_DEBUG_ACCESSORY,
	TYPE_AUDIO_ADAPTER_ACCESSORY
};

enum _typec_power_operation_value_
{
	typec_power_operation_no_consumer,
	typec_power_operation_usb_default_current,
	typec_power_operation_bc,
	typec_power_operation_pd,
	typec_power_operation_1p5A_current,
	typec_power_operation_3A_current
};

enum _typec_connector_partner_flag_
{
	typec_connector_partner_flag_usb,
	typec_connector_partner_flag_alt
};

enum _typec_power_direction_value_
{
	typec_connector_op_consumer,
	typec_connector_op_provider
};

enum _type_connecotr_status_flag_
{
	typec_connector_out,
	typec_connector_in
};
enum _type_connector_partner_type_
{
	typec_connector_partner_type_reserve,
	typec_connector_partner_type_dfp_att,
	typec_connector_partner_type_ufp_att,
	typec_connector_partner_type_power_cable_no_ufp,
	typec_connector_partner_type_power_cable_ufp,
	typec_connector_partner_type_debug_access,
	typec_connector_partner_type_audio_access
};

enum _typec_battery_charging_status_
{
	typec_battery_charging_status_not_charging,			//typec_battery_charging_status_no_charging
	typec_battery_charging_status_normal_charging,
	typec_battery_charging_status_slow_charging,
	typec_battery_charging_status_trickle_charging		//typec_battery_charging_status_very_slow_charging
};




#define UCSI_GET_ERROR_STATUS_DATA_LENGTH	0x10




// Command: Table A-1
enum _ucsi_cmd_
{
	CMD_RESERVED,					// 0x00
	CMD_PPM_RESET,                  // 0x01 //Required
	CMD_CANCEL,                     // 0x02 //R
	CMD_CONNECTOR_RESET,            // 0x03 //R
	CMD_ACK_CC_CI,                  // 0x04 //R
	CMD_SET_NOTIFICATION_ENABLE,    // 0x05 //R
	CMD_GET_CAPABILITY,             // 0x06 //R
	CMD_GET_CONNECTOR_CAPABILITY,   // 0x07 //R
	CMD_SET_UOM,                    // 0x08 //Optional
	CMD_SET_UOR,                    // 0x09 //R
	CMD_SET_PDM,                    // 0x0A //O
	CMD_SET_PDR,                    // 0x0B //R
	CMD_GET_ALTERNATE_MODES,        // 0x0C //O
	CMD_GET_CAM_SUPPORTED,          // 0x0D //O
	CMD_GET_CURRENT_CAM,            // 0x0E //O
	CMD_SET_NEW_CAM,                // 0x0F //O
	CMD_GET_PDOS,                   // 0x10 //O
	CMD_GET_CABLE_PROPERTY,         // 0x11 //O
	CMD_GET_CONNECTOR_STATUS,       // 0x12 //R
	CMD_GET_ERROR_STATUS,           // 0x13 //R
	CMD_MAX_IDX                     // 0x14
};

// Parameter values: Table A-2
#define UCSI_VERSION				        0x0100 //v1.0
#define UCSI_MAX_DATA_LENGTH			    0x10
#define UCSI_MAX_NUM_ALT_MODE			    0x80
#define UCSI_MIN_TIME_TO_RESPOND_WITH_BUSY	0x0A
#define UCSI_GET_ERROR_STATUS_DATA_LENGTH	0x10

// Indicator: Table 3-2
#define IDR_NOT_SUPPORTED                   BIT1
#define IDR_CANCEL_COMPLETED                BIT2
#define IDR_RESET_COMPLETED                 BIT3
#define IDR_BUSY                            BIT4
#define IDR_ACK_CMD                         BIT5
#define IDR_ERROR                           BIT6
#define IDR_CMD_COMPLETED                   BIT7

// Notification: Table 4-9
#define NT_CMD_COMPLETED                    BIT0  //Required
#define NT_EXT_SUPPLY_CHANGE                BIT1  //Optional
#define NT_POWER_OP_MODE_CHANGE             BIT2  //R
#define NT_SUPPORTED_PROVIDER_CAP_CHANGE    BIT5  //O
#define NT_NEGOTIATED_POWER_LV_CHANGE       BIT6  //O
#define NT_PD_RESET_COMPLETE                BIT7  //O

#define NT_SUPPORTED_CAM_CHANGE             (1<<(8))  //O
#define NT_BATTERY_CHARGING_STATUS_CHANGE   (1<<(9))  //R
#define NT_CONNECTOR_PARTNER_CHANGE         (1<<(11)) //R
#define NT_POWER_DIRECTION_CHANGE           (1<<(12)) //R
#define NT_CONNECT_CHANGE                   (1<<(14)) //R
#define NT_ERROR                            (1<<(15)) //R

// Capability attributes: Table 4-14
#define CAP_ATTR_DISABLED_STATE_SUPPORT     BIT0
#define CAP_ATTR_BATTERY_CHARGING           BIT1
#define CAP_ATTR_USB_POWER_DELIVERY         BIT2
#define CAP_ATTR_USB_TYPE_C_CURRENT         BIT6

#define CAP_ATTR_POWER_SOURCE_AC            BIT0
#define CAP_ATTR_POWER_SOURCE_OTHER         BIT2
#define CAP_ATTR_POWER_SOURCE_VBUS          BIT6

// Capability optional features: Table 4-50
#define CAP_OPT_SET_UOM                     BIT0
#define CAP_OPT_SET_PDM                     BIT1
#define CAP_OPT_ALT_MODE_DETAILS            BIT2
#define CAP_OPT_ALT_MODE_OVERRIDE           BIT3
#define CAP_OPT_PDO_DETAIL                  BIT4
#define CAP_OPT_CABLE_DETAILS               BIT5
#define CAP_OPT_EXT_SUPPLY_NOTIFICATION     BIT6
#define CAP_OPT_PD_RESET_NOTIFICATION       BIT7

// Connector capability: Table 4-17
#define CON_CAP_DFP_ONLY                    BIT0
#define CON_CAP_UFP_ONLY                    BIT1
#define CON_CAP_DRP                         BIT2
#define CON_CAP_ANALOG_AUDIO_ACCESSORY_MODE BIT3
#define CON_CAP_DEBUG_ACCESSORY_MODE        BIT4
#define CON_CAP_USB_2                       BIT5
#define CON_CAP_USB_3                       BIT6
#define CON_CAP_ALT_MODE                    BIT7

#define CON_CAP_Provider                    BIT0
#define CON_CAP_Consumer                    BIT1

// Connector status change field: Table 4-46
#define CON_ST_CHG_EXTERNAL_SUPPLY          BIT1
#define CON_ST_CHG_POWER_OP_MODE            BIT2
#define CON_ST_CHG_SUPPORTED_PROVIDER_CAP   BIT5
#define CON_ST_CHG_NEGOTIATED_POWER_LV      BIT6
#define CON_ST_CHG_PD_RESET_COMPLETE        BIT7
#define CON_ST_CHG_SUPPORTED_CAM            1<<(8)
#define CON_ST_CHG_BC_STATUS                1<<(9)
#define CON_ST_CHG_CONNECTOR_PARTNER        1<<(11)
#define CON_ST_CHG_POWER_DIR                1<<(12)
#define CON_ST_CHG_CONNECT                  1<<(14)
#define CON_ST_CHG_ERROR                    1<<(15)

// Error status: Table 4-49
#define ERR_UNRECOGNIZED_CMD                BIT0
#define ERR_NON_EXIST_CON_NUM               BIT1
#define ERR_INVALID_CMD_SPEC_PARAMETER      BIT2
#define ERR_INCOMPATIBLE_CON_PARTNER        BIT3
#define ERR_CC_COMMUNICATION_ERROR          BIT4
#define ERR_CMD_FAIL_DUE_TO_DEAD_BAT        BIT5
#define ERR_CONTRACT_NEGOTIATION_FAIL       BIT6

// Structure configuration
#define _ENABLE_DEFAULT_UCSI_STRUCT_        0


#endif
#endif

