

#ifndef _OEM_PD_RTK_H_
#define _OEM_PD_RTK_H_

#include "oem_project.h"
typedef enum
{
	rt_hpalt_lpm_cmd_null = 0,
	rt_hpalt_lpm_send_discover_mode,
	rt_hpalt_lpm_send_set_config,
	rt_hpalt_lpm_send_set_pwrbtn,
	rt_hpalt_lpm_send_set_vwire,
	rt_hpalt_lpm_send_get_vwire,

} _rt_hpalt_lpm_send_cmd_no_;

#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE & RTK_PD))
/*
 *	RTK PD pin "ADDR_CFG(pin26/ ADDR_CFG/MGPIO17)"
 *
 *	Slave Addr		Ra(5%)	Rb(5%)	  	Volatge
 *		0xCC		NC		10K			< 0.2V
 *		0xCE		75K		10K			>=0.2V && <0.6V
 *		0xD0		33K		10K			>=0.6V && <1.0V
 *		0xD2		10K		10K			>= 1.0V
 */

#define RT_PD_CH					SmPD_Ch
#define RT_PD_SLAVEADDR				0xCC
#define RT_PD2_SLAVEADDR			0xCE
#define RT_ALT_PD_SLAVEADDR			0x18
#define RT_ALT_PD2_SLAVEADDR		0x18
#define RT_PD_PORT0_ACCESS_PORTNUM	0			/* port 0 */
#define RT_PD_PORT1_ACCESS_PORTNUM	1			/* port 1 */

typedef struct _T_PD_HP_VDM_DATABUF_
{
	UINT8   u8_wr_len;
	UINT8   u8_wr_buf[15];
} T_PD_HP_VDM_DATABUF_, *P_PD_HP_VDM_DATABUF_;

typedef struct RtkPDConfigS
{
	UINT8    channel;
	UINT8    pd_addr;
	UINT8    alt_addr;		//alert
	//FUNCT_PTR_B_V   IsPDIntTrig;
} sRtkPDConfigS;

/*
Command								CMD			SUB_CMD		RetDataLen
VENDOR_CMD_ENABLE					0x01		0xDA		0
TCPM_RESET							0x08		0x00		0
SET_NOTIFICATION_ENABLE				0x08		0x01		0
SET_PDO								0x08		0x03		0
SET_RDO								0x08		0x04		0
AUTO_SET_RDO						0x08		0x44		0
SET_TPC_RP							0x08		0x05		0
SEND_VDM							0x08		0x19		0
SET_VDO								0x08		0x1A		0
SET_DP_STATUS_VDO_of_SELF			0x08		0x1A		0
SET_DP_CAPABILITIES_VDO_of_SELF		0x08		0x1A		0
SET_DP_CFG_VDO_of_SELF				0x08		0x1A		0
SET_TPC_CSD_OPERATION_MODE			0x08		0x1D		0
SET_TPC_RECONNECT					0x08		0x1F		0
INIT_PD_AMS							0x08		0x20		0
FORCE_SET_POWER_SWITCH				0x08		0x21		0
SET_TPC_DISCONNECT					0x08		0x23		0
ACK_POWER_CTRL_REQ					0x08		0x24		0
SET_BYPASS_SVID						0x08		0x26		0
SET_BBR_CTS							0x08		0x27		0	Add by 3.3.26
SET_BC12							0x08		0x28		0	Del by 3.3.26
SET_SMBUS_DISABLE					0x08		0x29		0   Del by 3.3.26
SET_SYS_PWR_STATE					0x08		0x2B		0
SET_SYS_PID							0x08		0x2C		0
SET_TBT_MODE_ENABLE					0x08		0x2D		0
SET_DP_ALT_MODE_ENABLE				0x08		0x2E		0
SEND_GET_STATUS						0x08		0xB1		0
SET_SOURCE_CAPABILITIES_EXT_MSG		0x08		0x30		0
SET_SINK_CAPABILITIES_EXT_MSG		0x08		0x31		0
SET_BATTERY_CAPABILITY				0x08		0x32		0
SET_BATTERY_STAUTS					0x08		0x33		0
SET_ALERT							0x08		0x35		0
NOT_SUPPORT							0x08		0x36		0
SET_POWER_PRESENCE					0x08		0x37		0
SET_MOD_ID							0x08		0x38		0
SET_SYS_FUNCTION					0x08		0x39		0
DATA_RESET							0x08		0xDD		0
GET_PDO								0x08		0x83		1 + 4*N (N = PDO NUM)
GET_RDO								0x08		0x84		5
GET_TPC_RP							0x08		0x85		2
GET_VDM								0x08		0x99		1 + 1 + 4*N	(N = VDO NUM)
GET_VDO								0x08		0x9A		1 + 4*N	(N = VDO NUM)
READ_DP_STATUS_VDO_of_SELF			0x08		0x9A		5
READ_DP_CAPABILITIES_VDO_of_SELF	0x08		0x9A		5
READ_DP_CAPABILITIES_VDO_of_PARTNER	0x08		0x9A		5
READ_DP_CFG_VDO_of_PARTNER			0x08		0x9A		5
READ_DP_CFG_VDO_of_SELF				0x08		0x9A		5
GET_TPC_CSD_OPERATION_MODE			0x08		0x9D		5
GET_AMS_STATUS						0x08		0xA2		3
GET_CSD								0x08		0xF0		2
GET_BYPASS_SVID						0x08		0xA6		1 + N*2	(N = SVID NUM)
GET_CURRENT_PARTNER_SRC_PDO			0x08		0xA7		5
GET_BATTERY_CAP						0x08		0xB2		5
GET_BATTERY_STATUS					0x08		0xB3		10
GET_ALERT							0x08		0xB5		4
GET_IDENTITY_SVDM					0x08		0xB6		VDO NUM *4
GET_SVID_SVDM						0x08		0xB7		SVID VDO NUM
GET_POWER_SWITCH_STATE				0x08		0xB8		2
GET_MOD_ID							0x08		0xB9		1
GET_SYS_FUNCTION					0x08		0xBA		1

GET_STATUS							0x09		NONE		16
ACK_CC_CI							0x0A		NONE		0
PPM_RESET							0x0E		0x01		0
CONNECTOR_RESET						0x0E		0x03		0
GET_CAPABILITY						0x0E		0x06		17
GET_CONNECTOR_CAPABILITY			0x0E		0x07		3
SET_UOM								0x0E		0x08		0
SET_UOR								0x0E		0x09		0
SET_PDM								0x0E		0x0A		0
SET_PDR								0x0E		0x0B		0
GET_ALTERNATE_MODE					0x0E		0x0C		1 + N*6(N = SVID NUM + MODE NUM)
GET_CONNECTOR_ALT_MODE_SUPPORTED	0x0E		0x0D		2
GET_CURRENT_CONNECTOR_ALT_MODE		0x0E		0x0E		2
SET_NEW_CONNECTOR_ALTERNATE_MODE	0x0E		0x0F		0
UCSI_GET_PDO						0x0E		0x10		1 + 4*N (N = PDO NUM)
GET_CABLE_PROPERTY					0x0E		0x11		6
UCSI_GET_CONNECTOR_STATUS			0x0E		0x12		10
UCSI_GET_ERROR_STATUS				0x0E		0x13		2
SET_FTS_STATUS						0x12		0x01		0
GET_FTS_STATUS						0x12		0x02		4
BBR_UPDATE							0x20		0x00		1
GET_IC_STATUS						0x3A					32
Command								CMD			SUB_CMD		RetDataLen
*/

// Table 5-2 DisplayPort Capabilities, DFP_D pin assignments support.
#define RTK_PD_DESELECT_PIN_ASSIGNMENT	0x00;		// De-Select Pin Assignment
#define RTK_PD_PIN_ASSIGNMENT_C			0x04;		// Select Pin Assignment C (Support 4Lane DP only)
#define RTK_PD_PIN_ASSIGNMENT_D			0x08;		// Select Pin Assignment D (Support 2Lane DP only)

#define lpm_oem_func_notfinish	0x00
#define lpm_oem_func_finish		0x01
#define lpm_oem_func_fail		0x02
#define lpm_oem_func_int_break	0x03

#define rt_i2c_command_success			0x01
#define rt_i2c_command_finish_success 	0x01
#define rt_i2c_command_finish_error   	0x03
//+ modify_ucsi>>
//#define SET_UOR_DELAY_TIME	50
//#define SET_PDR_DELAY_TIME	50
//#define SET_UOM_DELAY_TIME	50
//#define SET_PDM_DELAY_TIME	50
#define RT_PPM_LPM_CONNECTOR_RESET_DELAY_TIME	1000
// modify_ucsi_and_oem_process>>
//#define RT_PPM_LPM_NOTIFICATION_DELAY_TIME 500
//#define SET_UOR_DELAY_TIME	500
//#define SET_PDR_DELAY_TIME	500
//#define SET_UOM_DELAY_TIME	500
//#define SET_PDM_DELAY_TIME	500
//#define RT_PPM_LPM_NOTIFICATION_DELAY_TIME 100
#define RT_PPM_LPM_NOTIFICATION_DELAY_TIME		1500
#define SET_UOR_DELAY_TIME	100
#define SET_PDR_DELAY_TIME	100
#define SET_UOM_DELAY_TIME	100
#define SET_PDM_DELAY_TIME	100

//UnConsPWRStatus:
#define ext_power_default			BIT0		//reset		
#define ext_power_enable			BIT1
#define ext_power_snk_enable		BIT2
#define ext_power_set_snk_done		BIT3
#define ext_power_src_enable		BIT4
#define ext_power_set_src_done		BIT5
#define ext_power_set2				BIT6
#define ext_power_set_state_done	BIT7

typedef struct _sel_pd_oem_func_no_
{
	UINT8 portnum_on_vendor_pd;		/* vendor pd port num */
	FUNCT_PTR_B_BS *driver;
} sel_pd_oem_func;


typedef volatile union _rt_ping_status_
{
	UINT8 byte;
	struct
	{
		FIELD cmd_sts: 2;
		FIELD length: 6;
	} fbit;
} rt_ping_s;


enum _rt_ucsi_lpm_read_event_step_no_
{
	rt_ucsi_lpm_read_event,
	rt_ucsi_lpm_read_event_1,
	rt_ucsi_lpm_read_event_2,
	rt_ucsi_lpm_read_event_3,
	rt_ucsi_lpm_read_event_4,
	rt_ucsi_lpm_read_event_5,
	//		rt_ucsi_lpm_read_event_6,
	//		rt_ucsi_lpm_read_event_port_pdo,
	//		rt_ucsi_lpm_read_event_port_pdo_pin,
	//		rt_ucsi_lpm_read_event_port_pdo_get,
	//		rt_ucsi_lpm_read_event_finsish,
};

enum _rt_ucsi_ppm_reset_step_no_
{
	rt_ucsi_ppm_reset,
	rt_ucsi_ppm_reset_1,
};

enum _rt_lpm_con_reset_no_
{
	rt_lpm_con_reset_init,
	rt_lpm_con_reset_stp1,
	rt_lpm_con_reset_stp2,
	rt_lpm_con_reset_success,
	rt_lpm_con_reset_fail,
};

enum _rt_lpm_ack_cc_ci_no_
{
	rt_lpm_ack_cc_ci_init,
	rt_lpm_ack_cc_ci_stp1,
};

enum _rt_ucsi_set_notification_enable_step_no_
{
	rt_ucsi_set_notification_enable,
	rt_ucsi_set_notification_enable_1,
	rt_ucsi_set_notification_enable_2,
	rt_ucsi_set_notification_enable_3,
	rt_ucsi_set_notification_enable_4,
	rt_ucsi_set_notification_enable_5,
	rt_ucsi_set_notification_enable_6,
	rt_ucsi_set_notification_enable_fail,
	rt_ucsi_set_notification_finish,
};

enum _rt_lpm_get_capability_no_
{
	rt_lpm_get_capability_init,
	rt_lpm_get_capability_stp1,
	rt_lpm_get_capability_stp2,
	rt_lpm_get_capability_stp3,
};

enum _rt_lpm_get_connector_capability_no_
{
	rt_lpm_get_connector_capability_init,
	rt_lpm_get_connector_capability_stp1,
	rt_lpm_get_connector_capability_stp2,
	rt_lpm_get_connector_capability_fail,
};

enum _rt_lpm_set_uom_no_
{
	rt_lpm_set_uom_init,
	rt_lpm_set_uom_stp1,
	rt_lpm_set_uom_fail,
	rt_lpm_set_uom_fail1,
	rt_lpm_set_uom_fail2,
};

enum _rt_lpm_set_pdm_no_
{
	rt_lpm_set_pdm_init,
	rt_lpm_set_pdm_stp1,
	rt_lpm_set_pdm_stp2,
	rt_lpm_set_pdm_fail,
	rt_lpm_set_pdm_fail1,
	rt_lpm_set_pdm_fail2,
};

enum _rt_lpm_set_pdr_no_
{
	rt_lpm_set_pdr_init,
	rt_lpm_set_pdr_stp1,
	rt_lpm_set_pdr_fail,
	rt_lpm_set_pdr_fail1,
	rt_lpm_set_pdr_fail2,
};

enum _rt_lpm_set_uor_no_
{
	rt_lpm_set_uor_init,
	rt_lpm_set_uor_stp1,
	rt_lpm_set_uor_fail,
	rt_lpm_set_uor_fail1,
	rt_lpm_set_uor_fail2,
};

enum _rt_lpm_get_alternate_mode_no_
{
	rt_lpm_get_alternate_mode_init,
	rt_lpm_get_alternate_mode_stp1,
	rt_lpm_get_alternate_mode_stp2,
	rt_lpm_get_alternate_mode_fail,
};

enum _lpm_get_cam_supported_no_
{
	rt_lpm_get_cam_supported_init,
	rt_lpm_get_cam_supported_stp1,
	rt_lpm_get_cam_supported_stp2,
	rt_lpm_get_cam_supported_fail,
};

enum _lpm_get_current_cam_no_
{
	rt_lpm_get_current_cam_init,
	rt_lpm_get_current_cam_stp1,
	rt_lpm_get_current_cam_stp2,
	rt_lpm_get_current_cam_fail,
};

enum _lpm_set_new_cam_no_
{
	rt_lpm_set_new_cam_init,
	rt_lpm_set_new_cam_stp1,
	rt_lpm_set_new_cam_fail,
};

enum _rt_lpm_get_pdos_no_
{
	rt_lpm_get_pdos_init,
	rt_lpm_get_pdos_stp1,
	rt_lpm_get_pdos_stp2,
	rt_lpm_get_pdos_stp3,
	rt_lpm_get_pdos_fail,
};

enum _rt_lpm_get_cable_property_no_
{
	rt_lpm_get_cable_property_init,
	rt_lpm_get_cable_property_stp1,
	rt_lpm_get_cable_property_stp2,
	rt_lpm_get_cable_property_fail,
};

enum _rt_lpm_get_connector_status_no_
{
	rt_lpm_get_connector_status_init,
	rt_lpm_get_connector_status_stp1,
	rt_lpm_get_connector_status_stp2,
	rt_lpm_get_connector_status_rd_event,
	rt_lpm_get_connector_status_rd_event_1,
	rt_lpm_get_connector_status_rd_event_2,
	rt_lpm_get_connector_status_rd_event_3,
	rt_lpm_get_connector_status_rd_event_4,
	rt_lpm_get_connector_status_rd_event_5,
	rt_lpm_get_connector_status_ok,
	rt_lpm_get_connector_status_fail,
};

typedef struct _rt_lpm_set_vdo_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 vdo_misc;
	UINT8 vdo_type;
	UINT8 vdo1_data[4];
} _rt_lpm_set_vdo_s;

typedef struct _rt_lpm_set_bbr_cts_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 data8;
} rt_lpm_set_bbr_cts_s;

typedef struct _rt_lpm_set_retimer_FW_
{
	BYTE cmd;
	BYTE wr_data_len;
	BYTE sub_cmd;
	BYTE port_num;
	BYTE data8;
} _rt_lpm_set_retimer_FW_s;

typedef struct _rt_lpm_set_sys_pwr_state_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 data8;
} rt_lpm_set_sys_pwr_state_s;

enum _rt_oem_lpm_init_step_no_
{
	/*
	 * 1st Step, the PPM should send VENDOR_COMMAND_ENABLE to enable the
	 * SMBus function of TCPM first
	 */
	rt_pd_init_smbus_en,
	rt_pd_init_smbus_en_trans_done,

	/*
	 * 2nd Step SET_NOTIFICATION is enable SMBUS Alert# function when event
	 * list occurred
	 **/
	rt_pd_init_notify,
	rt_pd_init_notify_trans_done,

	/*
	 * 3rd Step Set battery charging watt
	 * variable.
	 */
#ifdef SUP_RTK_UCSI_MSG
	rt_pd_init_bat_chg_watt,
	rt_pd_init_bat_chg_watt_trans_done,
#endif // (SUP_RTK_UCSI_MSG)
	/*
	 * 4th Step is PPM_RESET, the main propose is to reset all UCSI standard
	 * variable.
	 */
	rt_pd_init_read_connector_status,
	rt_pd_init_read_connector_status_ping,
	rt_pd_init_read_connector_status_ready,
};

enum _rt_oem_lpm_get_ic_status_step_no_
{
	rt_pd_get_ic_status_reset,
	rt_pd_get_ic_status_wait_ping_success,
	rt_pd_get_ic_status_get,
};

enum _rt_oem_lpm_set_tpc_csd_operation_mode_
{
	rt_pd_set_tpc_csd_operation_mode,
	rt_pd_set_tpc_csd_operation_mode_wait_ping_success,
	rt_pd_set_tpc_csd_operation_mode_done,
};

enum _rt_oem_lpm_get_pdo_step_no_
{
	rt_pd_getpdo_reset,
	rt_pd_getpdo_wait_ping_success,
	rt_pd_getpdo_get,
};

enum _rt_oem_lpm_reconnector_no_
{
	rt_oem_lpm_reconnect,
	rt_oem_lpm_reconnect_wait_ping_success,
};

enum _rt_oem_lpm_mux_reset_no_
{
	rt_oem_lpm_mux_reset,
	rt_oem_lpm_mux_reset_wait_ping_success,
};

enum _rt_oem_lpm_get_vdm_
{
	rt_pd_get_vdm_init,
	rt_pd_get_vdm_wait_ping_suscess,
	rt_pd_get_vdm_done,
};

enum _rt_oem_lpm_set_power_power_
{
	rt_pd_set_port_power,
	rt_pd_set_port_power_wait_ping_suscess,
};

enum _rt_oem_lpm_set_pwr_state_cts_
{
	rt_pd_set_pwr_state_cmd,
	rt_pd_set_pwr_state_cmd_wait,
	rt_pd_set_pwr_state_cmd_done,
};

enum _rt_oem_lpm_set_dp_cfg_vdo_
{
	rt_pd_set_dp_cfg_vdo_cmd,
	rt_pd_set_dp_cfg_vdo_cmd_wait,
	rt_pd_set_dp_cfg_vdo_cmd_done,
};

enum _rt_oem_lpm_set_pdo_
{
	rt_pd_set_pdo_cmd,
	rt_pd_set_pdo_cmd_wait,
	rt_pd_set_pdo_cmd_done,
};

enum _rt_oem_lpm_set_snk_pdo_
{
	rt_pd_get_snk_pdo_cmd,
	rt_pd_get_snk_pdo_cmd_wait,
	rt_pd_get_snk_pdo_cmd_get,
	rt_pd_set_snk_pdo_cmd_wait,
	rt_pd_set_snk_pdo_cmd_done,
};

enum _rt_oem_lpm_send_vdm_
{
	rt_pd_send_vdm_init,
	rt_pd_send_vdm_wait_ping_suscess,
	rt_pd_send_vdm_done,
};


enum _rt_oem_lpm_get_vdo_
{
	rt_pd_get_vdo_cmd,
	rt_pd_get_vdo_wait_ping_success,
	rt_pd_get_vdo_done,
};

enum _rt_oem_lpm_set_bbr_cts_
{
	rt_pd_set_bbr_cmd,
	rt_pd_set_bbr_cmd_wait,
	rt_pd_set_bbr_cmd_done,
};

enum _rt_oem_lpm_set_retimer_fw_update_mode
{
	rt_pd_set_retimer_update_cmd,
	rt_pd_set_retimer_update_cmd_wait,
	rt_pd_set_retimer_update_cmd_done,
};
enum _rt_oem_lpm_set_pr_swap_
{
	rt_pd_set_pr_swap_init,
	rt_pd_set_pr_swap_wait_ping_suscess,
};

enum _rt_oem_lpm_set_alert_
{
	rt_pd_set_alert_init,
	rt_pd_set_alert_wait_ping_suscess,
};

enum _rt_oem_lpm_set_mod_id_
{
	rt_pd_set_mod_id_init,
	rt_pd_set_mod_id_wait_ping_suscess,
};

enum _rt_oem_lpm_get_mod_id_
{
	rt_pd_get_mod_id_cmd,
	rt_pd_get_mod_id_wait_ping_success,
	rt_pd_get_mod_id_done,
};

enum _rt_oem_lpm_pd_reset_
{
	rt_pd_set_pd_reset_init,
	rt_pd_set_pd_reset_wait_ping_suscess,
};


enum _rt_lpm_get_pwr_state_
{
	rt_pd_get_port_power,
	rt_pd_get_port_power_wait_ping_suscess,
	rt_pd_get_port_power_done,
};

enum _rt_oem_lpm_set_auxmux_auto_
{
	rt_pd_set_auxmux_auto_init,
	rt_pd_set_auxmux_auto_wait_ping_suscess,
};

typedef struct _decode_typec_vdm_data_
{
	union
	{
		UINT8 byte[4];
		struct
		{
			FIELD Command: 5;			//BYTE0 b0~4 Command 1
			// 0 = Reserved, Shall Not be used
			// 1 = Discover Identity
			// 2 = Discover SVIDs
			// 3 = Discover Modes
			// 4 = Enter Mode
			// 5 = Exit Mode
			// 6 = Attention
			// 7-15 = Reserved, Shall Not be used
			// 16!K31 = SVID Specific Commands
			// 16 = Set_config
			// 17 = Get_config
			// 18 = Set_vwire
			// 19 = Get_vwire
			// 20 = Set_data
			// 21 = Get_data

			FIELD b5Reserve: 1;			//BYTE0 b5   Reserve
			FIELD Command_type: 2;		//BYTE0 b6-7
			// 00b = REQ (Request from Initiator Port)
			// 01b = ACK (Acknowledge Response from Responder Port)
			// 10b = NAK (Negative Acknowledge Response from Responder Port)
			// 11b = BUSY (Busy Response from Responder Port)
			FIELD OBJ_position: 3;		//BYTE1 b8-10
			// (Requests/Responses):
			// 000b = Reserved and Shall Not be used.
			// 001b!K110b = Index into the list of VDOs to identify the desired Mode VDO
			// 111b = Exit all Active Modes (equivalent of a power on reset).  Shall only be
			//        used with the Exit Mode Command.
			// Commands 0!K3, 7!K15:
			// 000b
			// 001b!K111b = Reserved and Shall Not be used.
			FIELD b11b12Reserve: 2;		//BYTE1 b11-12
			FIELD Structversion: 2;		//BYTE1 b13-14
			// Version 1.0 = 00b (Shall Not be used)
			// Version 2.0 = 01b
			// Values 2-3 are Reserved and Shall Not be used
			FIELD vdmtype: 1;			//BYTE1 b15
			// 1 = Structured VDM
			unsigned int svid: 16;		//BYTE2 BYTE3

		} fb;
	} typec_vdm;
} decode_typec_vdm_data_s, *pdecode_typec_vdm_data_s;


#if 0	//(Support_VOL_P2P_MODE)
enum _rt_oem_lpm_send_vdm_p2p_status_
{
	rt_oem_lpm_send_vdm_p2p_status_init,
	rt_oem_lpm_send_vdm_p2p_status_wait_ping_suscess,
	rt_oem_lpm_send_vdm_p2p_status_done,
};
// add_p2p_function>>
enum _rt_oem_lpm_send_sink_ctrl_vdm_
{
	rt_oem_lpm_send_vdm_sink_ctl_vdm_init,
	rt_oem_lpm_send_vdm_sink_ctl_vdm_wait_ping_suscess,
};
// add_p2p_function<<
enum _rt_oem_PD_sink_ctl_
{
	rt_oem_PD_sink_ctl_init,
	rt_oem_PD_sink_ctl_wait_ping_suscess,
	rt_oem_PD_sink_ctl_done,
};


enum _rt_oem_PD_PR_SWAP_
{
	rt_oem_PD_PR_SWAP_init,
	rt_oem_PD_PR_SWAP_wait_ping_suscess,
	rt_oem_PD_PR_SWAP_done,
};


enum _rt_PD_INIT_AMS_
{
	rt_pd_ams_null,
	rt_pd_ams_PR_SWAP,   //0x01
	rt_pd_ams_DR_SWAP,
	rt_pd_ams_Vconn_SWAP,
	rt_pd_ams_SourcCap,
	rt_pd_ams_Request,
	rt_pd_ams_Soft_Reset,
	rt_pd_ams_Hard_Reset,
	rt_pd_ams_GotoMin,
	rt_pd_ams_GetSNKCap,
	rt_pd_ams_GetSRCCap,
	rt_pd_ams_BIST1,
	rt_pd_ams_BIST2,
	rt_pd_ams_AltProcess,
	rt_pd_ams_Exitmode,
	rt_pd_ams_Attention,
	rt_pd_ams_Cable_detection,
	rt_pd_ams_Cable_Reset,
	rt_pd_ams_GetSourceCapExtend,
	rt_pd_ams_Get_Status,
	rt_pd_ams_GetBatteryCap,
	rt_pd_ams_GetBatteryStatus,
	rt_pd_ams_GetMFinfo,
	rt_pd_ams_SecurityRequest,
	rt_pd_ams_FirmwareUpdate,
};


#endif /* (Support_VOL_P2P_MODE) */

/*
 * struct definitation
 */
typedef struct _rt_ppm_smbusen_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 cmd1;
	UINT8 cmd2;
} rt_ppm_smbusen_s;

typedef struct _rt_ppm_notify_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 DATA_32[4];
} rt_ppm_notify_s;

typedef struct _rt_ppm_reset_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
} rt_ppm_reset_s;

typedef struct _rt_lpm_con_reset_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 hard_reset;
} rt_lpm_con_reset_s;

typedef struct _rt_ack_cc_ci_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 reserve;
	UINT8 port_num;
	UINT8 DATA_32[4];
	UINT8 command_complete_ack: 1;
	UINT8 cmd_reserve: 7;
} rt_ack_cc_ci_s;

typedef struct _rt_lpm_error_status_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;

} rt_lpm_error_status_s;

typedef struct _rt_lpm_set_notification_enable_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 DATA_32[4];
} rt_lpm_set_notification_enable_s;

typedef struct rt_lpm_set_bat_chg_watt_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 DATA_24[3];
} rt_lpm_set_bat_chg_watt_s;


typedef struct _rt_lpm_get_capability_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
} rt_lpm_get_capability_s;

typedef struct _rt_lpm_get_connector_capability_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
} rt_lpm_get_connector_capability_s;

typedef struct _rt_lpm_set_uom_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 usb_opt_mode;
} rt_lpm_set_uom_s;

typedef struct _rt_lpm_set_uor_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 usb_opt_role;
} rt_lpm_set_uor_s;

typedef struct _rt_lpm_set_pdm_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 power_dir_mode;
} rt_lpm_set_pdm_s;

typedef struct _rt_lpm_set_pdr_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 power_dir_role;
} rt_lpm_set_pdr_s;

typedef struct _rt_lpm_get_alternate_mode_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 Recipient;
	UINT8 Alternate_Mode_offset;
	UINT8 Number_of_Alt_Mode;
} rt_lpm_get_alternate_mode_s;

typedef struct _rt_lpm_get_cam_supported_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
} rt_lpm_get_cam_supported_s;

typedef struct _rt_lpm_get_current_cam_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
} rt_lpm_get_current_cam_s;

typedef struct _rt_lpm_set_new_cam_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	union
	{
		UINT8 byte;
		struct
		{
			FIELD enterorexit: 1;
			FIELD reserve: 3;
		} field;
	} param1;
	union
	{
		UINT8 byte;
		struct
		{
			FIELD newcam: 8;
		} field;
	} param2;

	union
	{
		UINT8 byte[4];
		struct
		{
			FIELD selectconfiguration: 2;
			FIELD displayportprotocol: 3;
			FIELD reserve: 2;
			FIELD UFP_Upinassign: 8;
			FIELD reserve1: 8;
			FIELD reserve2: 8;
		} field;
	} amspecific;
} rt_lpm_set_new_cam_s;

typedef struct _rt_lpm_get_pdos_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 pdo_type: 1;
	UINT8 pdo: 1;
	UINT8 pdos_offset: 3;
	UINT8 num_of_pdos: 3;
} rt_lpm_get_pdos_s;

typedef struct _rt_lpm_get_pdos_data_
{
	UINT8 pdo[8][4];
} rt_lpm_get_pdos_data_s;

typedef struct _rt_lpm_get_connector_reset_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 hard_reset;
} rt_lpm_get_connector_reset_s;

typedef struct _T_GET_PDO_
{
	union
	{
		UINT8 byte;
		struct
		{
			FIELD pdotype: 1;
			FIELD pdo: 1;
			FIELD pdo_offset: 3;
			FIELD numofpdo: 3;
		} field;
	} PDO_T;
} T_GET_PDO_S;

typedef struct _rt_lpm_get_sink_pdo_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	T_GET_PDO_S PDO_S;
} rt_lpm_get_sink_pdo_s;

typedef struct _rt_lpm_mux_reset_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 reserve;
	UINT8 port_num;
	UINT8 mux;
} rt_lpm_mux_reset;

typedef struct _rt_lpm_get_cable_property_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
} rt_lpm_get_cable_property_s;

typedef struct _rt_lpm_get_cable_property_data_
{
	UINT8 datalength;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 pdo_type: 1;
	UINT8 pdo: 1;
	UINT8 pdos_offset: 3;
	UINT8 num_of_pdos: 3;
} rt_lpm_get_cable_property_data_s;

typedef struct _rt_lpm_get_connector_status_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
} rt_lpm_get_connector_status_s;

typedef struct _rt_lpm_init_pd_ams_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 pd_cmd;
}  rt_lpm_init_pd_ams_s;

typedef struct _rt_lpm_set_alert_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 ADO[4];
}  rt_lpm_set_alert_s;

typedef struct _rt_lpm_set_mod_id_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 mod_id;
	UINT8 intel_palt;
	UINT8 redriver_type;
}  rt_lpm_set_mod_id_s;

typedef struct _rt_lpm_get_mod_id_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
} rt_lpm_get_mod_id_s;

typedef struct _rt_pd_set_pd_reset_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 sw_reset;
} rt_pd_set_pd_reset_s;

typedef struct _rt_lpm_set_auxmux_auto_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 auxmux;
} rt_lpm_set_auxmux_auto_s;

/*
 * Realtek_Smbus_Slave_Control_Interface_release_V3.2.1_20180413
 * Page 39 Get_Status
 */
typedef union _T_rt_status_change_event_L_
{
	UINT8 byte;
	struct
	{
		FIELD command_complete: 1;						// BIT0
		FIELD external_supply_change: 1;				// BIT1
		FIELD power_operation_mode_change: 1;			// BIT2
		FIELD reserve_b3: 1;							// BIT3
		FIELD reserve_b4: 1;							// BIT4
		FIELD supported_provider_capbilities_change: 1;	// BIT5
		FIELD negotiated_power_level_change: 1;			// BIT6
		FIELD pd_reset_complete: 1;						// BIT7
	} fbit;
} rt_status_change_event_l;

typedef union _T_rt_status_change_event_H_
{
	UINT8 byte;
	struct
	{
		FIELD supported_cam_change: 1;					// BIT0
		FIELD battery_charging_status_change: 1;		// BIT1
		FIELD reserve_b10: 1;							// BIT2
		FIELD connector_partner_change: 1;				// BIT3
		FIELD power_direction_change: 1;				// BIT4
		FIELD reserve_b13: 1;							// BIT5
		FIELD connector_change: 1;						// BIT6
		FIELD error: 1;									// BIT7
	} fbit;
} rt_status_change_event_h;

typedef union _T_rt_status_change_event_UL_
{
	UINT8 byte;
	struct
	{
		FIELD reserve_b16: 1;							// BIT0
		FIELD soft_reset_completed: 1;					// BIT1
		FIELD reserve_b18: 1;							// BIT2
		FIELD reserve_b19: 1;							// BIT3
		FIELD alternate_flow_change: 1;					// BIT4
		FIELD dp_status_change: 1;						// BIT5
		FIELD power_switch_status_change: 1;			// BIT6
		FIELD port_operation_mode_change: 1;			// BIT7
	} fbit;
} rt_status_change_event_ul;

typedef union _T_rt_status_change_event_UH_
{
	UINT8 byte;
	struct
	{
		FIELD power_control_request: 1;					// BIT0
		FIELD vdm_received: 1;							// BIT1
		FIELD reserve_b26_b30: 5;						// BIT2~6
		FIELD pd_ams_change: 1;							// BIT7
	} fbit;
} rt_status_change_event_uh;

typedef struct _rt_lpm_get_connector_status_data_
{
	//UINT8 datalength;
	//WORD statuschange;
	rt_status_change_event_l statuschangeL;
	rt_status_change_event_h statuschangeH;
	UINT8 port_opt_mode: 3;
	UINT8 connect_status: 1;
	UINT8 power_dir: 1;
	UINT8 port_partner_flag: 3;
	UINT8 port_partner_flag_reserve: 5;
	UINT8 port_partner_type: 3;
	UINT8 pdo[4];
	UINT8 battery_chg_status: 2;
	UINT8 provider_cable_limit_reason: 4;
} rt_lpm_get_connector_status_data_s;

typedef struct _rt_lpm_get_status_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 offset;
	UINT8 port_num;
	UINT8 sts_len;
} rt_lpm_get_status_s;

/*
 * Realtek_Smbus_Slave_Control_Interface_release_V3.2.1_20180413
 * Page 39 Get_Status
 */

typedef struct _rt_lpm_get_status_status_data_
{
	rt_status_change_event_l statuschangeL;				// UINT8 1
	rt_status_change_event_h statuschangeH;				// UINT8 2
	rt_status_change_event_ul statuschangeUL;			// UINT8 3
	rt_status_change_event_uh statuschangeUH;			// UINT8 4
	UINT8 supply: 1;									// UINT8 5,Bit0
	UINT8 port_opt_mode: 3;								// UINT8 5,Bit1:3
	UINT8 insert_det: 1;								// UINT8 5,Bit4
	UINT8 pd_capable_cable: 1;							// UINT8 5,Bit5
	UINT8 power_dir: 1;									// UINT8 5,Bit6
	UINT8 connect_status: 1;							// UINT8 5,Bit7
	UINT8 port_partner_usb: 1;							// UINT8 6,Bit0
	UINT8 port_partner_alternate_mode: 1;				// UINT8 6,Bit1
	UINT8 port_partner_reserved0: 1;					// UINT8 6,Bit2
	UINT8 port_partner_hp_alt_mode_enter: 1;			// UINT8 6,Bit3
	UINT8 port_partner_tbt_alt_mode_enter: 1;			// UINT8 6,Bit4
	UINT8 port_partner_reserved1: 3;					// UINT8 6,Bit5:7
	UINT8 pdo[4];						// bit 48~79	// UINT8 7,8,9.10
	UINT8 port_partner_type: 3;			// bit 80~82	// UINT8 11,Bit0:2
	UINT8 Reserve2: 2;					// bit 83~84	// UINT8 11,Bit3:4
	UINT8 pd_sourcing_vconn: 1;			// bit 85		// UINT8 11,Bit5
	UINT8 pd_responsible_for_vconn: 1;	// bit 86		// UINT8 11,Bit6
	UINT8 pd_ams_inprogress: 1;			// bit 87		// UINT8 11,Bit7
	UINT8 last_or_current_pd_ams: 4;	// bit 88~91	// UINT8 12,Bit0:3
	UINT8 port_partner_not_support_pd: 1;// bit 92		// UINT8 12,Bit4
	UINT8 plug_direction: 1;			// bit 93		// UINT8 12,Bit5
	UINT8 dp_role: 1;					// bit 94		// UINT8 12,Bit6
	UINT8 pd_connected: 1;				// bit 95		// UINT8 12,Bit7
	UINT8 vbsin_en_switch_status: 2;    // bit 96~97 	// UINT8 13,Bit0:1
	UINT8 lp_en_switch_status: 2;    	// bit 98~99	// UINT8 13,Bit2:3
	UINT8 cable_spec_ver: 2;    		// bit 100~101	// UINT8 13,Bit4:5
	UINT8 pd_partner_spec_ver: 2;    	// bit 102~103	// UINT8 13,Bit6:7
	UINT8 alt_mode_relate_status: 3;    // bit 104~106	// UINT8 14,Bit0:2
	UINT8 dp_lane_swap_setting: 1;    	// bit 107		// UINT8 14,Bit3
	UINT8 contract_valid: 1;    		// bit 108		// UINT8 14,Bit4
} rt_lpm_get_status_status_data_s;

typedef struct _rt_lpm_get_sink_pdos_data_
{
	UINT32 pdo[7];
} rt_lpm_get_sink_pdos_data_s;

typedef struct _decode_typec_pdos_data_
{
	union
	{
		UINT8 byte[4];
		struct
		{
			FIELD cap_max_cur: 8;				// UINT8 0 	B9~0	Maximum Current in 10mA units
			FIELD cap_max_curh: 2;				// UINT8 1
			FIELD cap_volt: 6;					//		 	B19~10	Voltage in 50mV units
			FIELD cap_volth: 4;					// UINT8 2
			FIELD cap_pk_current: 2;			//			B21~20	Peak Current
			FIELD cap_reserve: 2;				//			B23~22	reserve shall be zero
			FIELD cap_unchunk_support: 1; 		// UINT8 3	B24 	Unchunked Extended Messages Supported
			FIELD cap_dual_role_data: 1;		//			B25 	Dual-Role Data
			FIELD cap_usb_commu_cap: 1;			//			B26 	USB Communications Capable
			FIELD cap_unconstr_Power: 1;		//			B27 	Unconstrained Power
			FIELD cap_usb_sus_support: 1; 		//			B28 	USB Suspend Supported
			FIELD cap_dual_role_power: 1; 		//			B29 	Dual-Role Power
			FIELD cap_fix_supply: 2;			//			B31~30	Fixed supply
		} fb;
	} typec_pdos;
} decode_typec_pdos_data_s;

#define PD_SRC_CAP_OFFSET_TYPE          30
#define PD_SRC_CAP_OFFSET_DUAL_PW       29
#define PD_SRC_CAP_OFFSET_USB_SUSP      28
#define PD_SRC_CAP_OFFSET_EXT_PW        27
#define PD_SRC_CAP_OFFSET_USB_COMM      26
#define PD_SRC_CAP_OFFSET_DUAL_DR       25
#define PD_SRC_CAP_OFFSET_CUR_LIMIT_CB  22
#define PD_SRC_CAP_OFFSET_PICK_CUR      20
#define PD_SRC_CAP_OFFSET_MAX_VOLT      20
#define PD_SRC_CAP_OFFSET_VOLT          10
#define PD_SRC_CAP_OFFSET_MAX_CUR       0
#define PD_SRC_CAP_GET_TYPE(x)          (((x) >> PD_SRC_CAP_OFFSET_TYPE) & 0x3)
#define PD_SRC_CAP_GET_DUAL_PW(x)       (((x) >> PD_SRC_CAP_OFFSET_DUAL_PW) & 0x1)
#define PD_SRC_CAP_GET_USB_SUSP(x)      (((x) >> PD_SRC_CAP_OFFSET_USB_SUSP) & 0x1)
#define PD_SRC_CAP_GET_EXT_PW(x)        (((x) >> PD_SRC_CAP_OFFSET_EXT_PW) & 0x1)
#define PD_SRC_CAP_GET_USB_COMM(x)      (((x) >> PD_SRC_CAP_OFFSET_USB_COMM) & 0x1)
#define PD_SRC_CAP_GET_DUAL_DR(x)       (((x) >> PD_SRC_CAP_OFFSET_DUAL_DR) & 0x1)
#define PD_SRC_CAP_GET_CUR_LIMIT_CB(x)  (((x) >> PD_SRC_CAP_OFFSET_CUR_LIMIT_CB) & 0x1)
#define PD_SRC_CAP_GET_PICK_CUR(x)      (((x) >> PD_SRC_CAP_OFFSET_PICK_CUR) & 0x1)
#define PD_SRC_CAP_GET_VOLT(x)          (((x) >> PD_SRC_CAP_OFFSET_VOLT) & 0x3FF)
#define PD_SRC_CAP_GET_MAX_CUR(x)       ((x) & 0x3FF)
#define NT_VDM_RECEIVED					BIT1

/*
 * Table 4- 53 Command Format of GET_VDM
 */
typedef struct _rt_lpm_get_vdm_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
} rt_lpm_get_vdm_s;

typedef struct _rt_lpm_get_vdm_data_
{
	UINT8 origin: 2;
	UINT8 reserveb10_b15: 6;
	UINT8 vdm_head[4];
	UINT8 vdo1[4];
	UINT8 vdo2[4];
} rt_lpm_get_vdm_data_s;

/*
 * Table 4- 16 Command Format of SEND_VDM
 */
typedef struct _rt_lpm_send_vdm_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 vdm_head[4];
	UINT8 vdo1[4];
	UINT8 vdo2[4];
} rt_lpm_send_vdm_s;

typedef struct _rt_lpm_force_set_power_switch_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 vbsin_en: 2;
	UINT8 lp_en: 2;
	UINT8 reserved: 2;
	UINT8 vbsin_en_ctrl: 1;
	UINT8 lp_en_ctrl: 1;
} rt_lpm_force_set_power_switch_s;

typedef struct _rt_lpm_get_power_switch_state_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
} rt_lpm_get_power_switch_state_s;


//VDO
typedef struct _rt_lpm_get_vdo_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 Num_of_vdo: 3;
	UINT8 VDO_Origin: 1;
	UINT8 Reserved: 4;
	UINT8 VDO1_Type;
} _rt_lpm_get_vdo_s;

//ic status
typedef struct _rt_lpm_get_ic_status_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 offset;
	UINT8 Reserved;
	UINT8 datalen ;
} _rt_lpm_get_ic_status_s;


typedef struct _rt_lpm_set_tpc_csd_operation_mode_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 CSD_Mode: 2;
	UINT8 Accessory_Support: 1;
	UINT8 DRP_Mode: 1;
	UINT8 Reserved: 4;
} _rt_lpm_set_tpc_csd_operation_mode_s;

typedef struct _rt_lpm_set_pdo_
{
	UINT8 cmd;
	UINT8 wr_data_len;
	UINT8 sub_cmd;
	UINT8 port_num;
	UINT8 pdo_num: 3;
	UINT8 pdo_type: 1;
	UINT8 reserved: 4;
	UINT8 pdo0[4];
} _rt_lpm_set_pdo_s;


/*
 * Reserved						0
 * ID HEADER VDO				1
 * Cert Stat VDO				2
 * Product VDO					3
 * Cable VDO					4
 * Alternate Mode Adapter VDO	5
 * SVID Response VDO1			6
 * SVID Response VDO2			7
 * SVID Response VDO3			8
 * SVID Response VDO4			9
 * SVID Response VDO5			0x0A
 * SVID Response VDO6			0x0B
 * Vendor defined				0x10~0x1F
 */
enum _rt_vdo_type_definition_
{
	rt_pd_id_header_vdo 		= 0x01,
	rt_pd_cert_stat_vdo 		= 0x02,
	rt_pd_product_vdo 			= 0x03,
	rt_pd_cable_vdo 			= 0x04,
	rt_pd_altmode_adapter_vdo 	= 0x05,
	rt_pd_svid_resp_vdo1 		= 0x06,
	rt_pd_svid_resp_vdo2 		= 0x07,
	rt_pd_svid_resp_vdo3 		= 0x08,
	rt_pd_svid_resp_vdo4 		= 0x09,
	rt_pd_svid_resp_vdo5 		= 0x0A,
	rt_pd_svid_resp_vdo6 		= 0x0B,
};

enum _vdm_cmd_definition_
{
	pd_vdm_cmd_discover_ident 	= 0x01,
	pd_vdm_cmd_discover_svid	= 0x02,
	pd_vdm_cmd_discover_modes	= 0x03,
	pd_vdm_cmd_enter_mode	 	= 0x04,
	pd_vdm_cmd_exit_mode	 	= 0x05,
	pd_vdm_cmd_attention		= 0x06,
	pd_vdm_cmd_set_config		= 0x10,
	pd_vdm_cmd_get_config		= 0x11,
	pd_vdm_cmd_set_vwire		= 0x12,
	pd_vdm_cmd_get_vwire		= 0x13,
	pd_vdm_cmd_set_data			= 0x14,
	pd_vdm_cmd_get_data			= 0x15,
} ;

enum _vdm_cmd_return_status_
{
	pd_vdm_cmd_type_initiator	= 0x00,
	pd_vdm_cmd_type_ack			= 0x01,
	pd_vdm_cmd_type_nak			= 0x02,
	pd_vdm_cmd_type_busy		= 0x03,
} ;

#define HPALT_AM1_ADDR  		0x08    // The root HOOK address for PD1
#define HPALT_AM2_ADDR  		0x09    // The root HOOK address for PD2
#define HPALT_BC_ADDR   		0x3FFFF // Broadcast from host
#define HPALT_HOST_ADDR 		0x00    // To the host
//Different vWire operations
#define HP_ALT_VW_OP_RESERVED   0x00
#define HP_ALT_VW_OP_DEASSERT   0x01    // De-assert a signal
#define HP_ALT_VW_OP_ASSERT     0x02    // Assert a signal
#define HP_ALT_VW_OP_TOGGLE     0x03    // Toggle a signal
#define HP_ALT_VW_OP_SAMPLE     0x04    // Sample a signal
#define HP_ALT_VW_OP_ONESHOT    0x08    // Value active for this message only

//Different vWire Indices
#define HP_ALT_VW_INDEX_05H      0x05
#define HP_ALT_VW_SLP_S3         BIT0
#define HP_ALT_VW_SLP_S4         BIT1
#define HP_ALT_VW_SLP_S5         BIT2
#define HP_ALT_VW_Modern_Standby BIT0 //B8

#define HP_ALT_VW_INDEX_10H                 0x10
#define HP_ALT_VW_PWR_LED_ON                BIT4	// LED on / off
#define HP_ALT_VW_PWR_LED_PATTERN_ON        BIT5	// BREATH / BLINK on off
#define HP_ALT_VW_PWR_LED_PATTERN_SELECT    BIT6	// 1. BREATH  0:BLINK

#define HP_ALT_VW_INDEX_11H                 0x11
#define HP_ALT_VW_PWR_BTN_SUPPORT           BIT0
#define HP_ALT_VW_PWR_LED_SUPPORT           BIT1

#define HP_ALT_VW_INDEX_12H                 0x12
#define HP_ALT_VW_PWR_BTN_EVENT             BIT0

/* UCSI battery charging message setting */
#define K_UCSI_BC_NOT_CHARGE_140			(65*2)
#define K_UCSI_BC_SLOW_CHARGE_140        	(140*2)

#ifdef SUP_20W_PD_ADP
	#define K_UCSI_BC_NOT_CHARGE_100      	(20*2)
#else
	#define K_UCSI_BC_NOT_CHARGE_100      	(45*2)
#endif
#define K_UCSI_BC_SLOW_CHARGE_100      		(100*2)

#define K_UCSI_BC_NOT_CHARGE_90      		(45*2)
#define K_UCSI_BC_SLOW_CHARGE_90       		(90*2)

#define K_UCSI_BC_NOT_CHARGE_65      		(25*2)
#define K_UCSI_BC_SLOW_CHARGE_65       		(65*2)

#define K_UCSI_BC_NOT_CHARGE_45      		(25*2)
#define K_UCSI_BC_SLOW_CHARGE_45       		(45*2)


extern const FUNCT_PTR_V_B rt_lpm_driver[];
extern const FUNCT_PTR_V_B rt_lpm_driver[];
extern const FUNCT_PTR_B_BS realtek_pd_oem_driver[];

extern void RtkT1msTask(void);
extern void RtkT5msTask(void);
extern void RtkT10msTask(void);
extern void RtkT100msTask(void);
extern void RtkT500msTask(void);

extern void realtek_Oem_Pd_Init(void);
extern void realtek_Oem_Pd_Reset(void);
extern void RtkPDPowerOnInit(void);
extern void RtkSetPDAltModeHighResolutionModeT500ms(void);
extern void Test_host_Pd_tunnel(void);
extern void Oem_Pd_usb_port_power_ctrl(UINT8 portNum);
extern void rt_Oem_Pd_OpCmdCenter(void);
extern void rt_Oem_Pd_OpCmddelayT10ms(void);
extern UINT8 read_rt_lpm_event(UINT8 portnum_on_vendor_pd, UINT8 portnum_in_total_pd);
extern UINT8 i2c_rt_get_ping_status(UINT8 portnum_on_vendor_pd);
extern UINT8 i2c_rt_lpm_ext_get_MESSAGEOUT(UINT8 portnum_on_vendor_pd);
extern UINT8 RtkPDSetPowerDisable(UINT8 Port_Num);
extern UINT8 RtkPDSetPowerEnable(UINT8 Port_Num);
extern UINT8 RtkPDGetPowerPath(UINT8 Port_Num);
extern UINT8 RtkPDGetPowerButtonPressed(void);
extern UINT8 is_rt_pd_process(UINT8 portID);
extern void RtkChgPwrPath_Hook(UINT8 Port_Num); // EDWU20250206

#endif

#endif

