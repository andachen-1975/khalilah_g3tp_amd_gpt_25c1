/*
 * TITLE: OEM_PROJECT.H -
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */
#ifndef OEM_Project_H
#define OEM_Project_H

#include "../core/core_config.h"

/*
 * Project Setting
 */

//-----------------------------------------------------------
#define ENVY_HPT_GPT			1	// G7KP HPT/GPT
#define ENVY_HPT				1	// G7KP HPT
#define ENVY_GPT				2	// G7KP GPT


#define Platform_Sel			1	// HPT & GPT

#if (Platform_Sel == 1)
	#define PROJECT_PLATFORM			ENVY_HPT_GPT
#else// (Platform_Sel == 2)
	#define PROJECT_PLATFORM			ENVY_GPT
#endif

//-----------------------------------------------------------
#define AMD_PLATFORM        		0
#define INTEL_PLATFORM      		1
#define ANOTHER_PLATFORM    		2

//#define FORCE_BOARD		// For Pre-DB test

#define SUPPORT_M1_EC				FALSE

#if (SUPPORT_M1_EC)
	#define SUPPORT_ADAPTER_IN_AUTO_POWER_ON	TRUE
	#define SUP_DELAY_ADP_AUTO_ON
	#define SUP_DELAY_ADP_LIMIT					15		//15 * 100ms
	#define SUPPORT_TI_6699x_TFU_APPCONFIG		TRUE
#else
	#define SUPPORT_ADAPTER_IN_AUTO_POWER_ON	FALSE
	#define HP_25C1_BATTERY_CHANGED
	#define SUPPORT_TI_6699x_TFU_APPCONFIG		FALSE
#endif

/****************************************************************************
 *  PROJECT Special function (Setting) define
*****************************************************************************/
// G7J, G7JA, G7JB
#define SUP_5VSTB_RST
#define SUP_KB_LED_PWR
#define SUP_KB_LED_PWR_DEBUG
#define SUP_LID_DISABLE			// ("LID_Disable" substitute "EMU_LID")
#define SUP_FN_AUTO
#define SEPARATE_POWER_LIMIT
#define SUP_HW_VC_CH
#define SUP_CPUT_AVG_CHANGE		// For HP & Thermal define > to 16s/8s (Rising/Falling).

//------PD Power Switch--------------------
#define SUP_PD_PWR_SWITCH_DELAY
#define T_MultPowerSwap_DEBOUNCE    50     // 1500 ms  (timebase: 10 ms)   // (Support_PD_pwr_switch_Delay)

//------ OCP limit by prj setting----------
#if (PROJECT_PLATFORM == ENVY_HPT_GPT)
	#define BAT_OCP_times			60
	#define BAT_OCP_Peak_times		12
	#define BAT_OCP_R_times			200
	#define AC_OCP_times			64
	#define AC_OCP_Peak_times		16
	#define AC_OCP_R_times			800
#else // if (PROJECT_PLATFORM == ENVY_GPT)
	#define BAT_OCP_times			60
	#define BAT_OCP_Peak_times		12
	#define BAT_OCP_R_times			200
	#define AC_OCP_times			64
	#define AC_OCP_Peak_times		16
	#define AC_OCP_R_times			800
#endif // (PROJECT_PLATFORM

//------ Fnswitch Fn lED-------------------
#define SUP_FN_MAJOR_HOTKEY


//------ HDMI retimer update --------------
//#define HDMI_Retimer_FW_UPDATE


#define SUP_FA_PLX_CHANGE		// INTEL_PLATFORM
#define SUP_BIOS_FLASH_NOT_FULL

//------ MODS Set PLx --------------
//#define SUP_MODS_PLX

//------ Auto BBR for EE test --------------
//#define SUP_RTK_AUTO_BBR


//------ 25C1 PD MSG 25W -------------------
#define SUP_25C1_PD_MSG_25W


//------ BQ25728 Calc current  --------------
#define BQ25728_Current_Calc


//------ SUP LIMIT ADP MAX  --------------
#define SUP_LIMIT_ADP_MAX


//------ for non-ACPI reload PLx setting  --------------
#define SUP_Reload_PLx_LPCRST	// INTEL_PLATFORM	


//------ for 100W define Prj limit  --------------
#define PRJ_DEFINE_WATT_100W		// 

#ifdef PRJ_DEFINE_WATT_100W
	#define Prj_SlowChargeWatt_100W			100	// 100W
	#define Prj_NotChargeWatt_100W			45	// 45W
	#define Prj_System_Port_Enable_Watt_S5	15  // 15W
#endif

//------ SUP VCC1_RST Shutdown  --------------
#define SUP_VCC1_RST

//------ SUP_TP_DISABLE_WA  --------------
#define SUP_TP_DISABLE_ID

//------ ANX7212 SI PATCH WA  --------------
#define ANX7212_SI_PATCH_WA

//------ SUP_FA_LED_TEST_WA  --------------
#define SUP_FA_LED_TEST_WA

//------ SUP_AMD_CPU_ID  --------------
#define SUP_AMD_CPU_ID

//------ SUP_TI_PD_LEVEL_CHNAGE  --------------
#define SUP_TI_PD_LEVEL_CHNAGE

//------ SUP_AMD_SST_UEFI  --------------
#define SUP_AMD_SST_UEFI_AC
//#define SUP_AMD_SST_UEFI_DC

//------ SUP_MV_R_SENSE  --------------
#define SUP_MV_R_SENSE

//------ SUP_CHG_PTM_DIS  --------------
#define SUP_CHG_PTM_DIS
//#define SUP_CHG_PTM_DIS_DEBUG

//------ SUP_HYBRID_OCP  --------------
#define SUP_HYBRID_OCP

//------ SUP_CHINA_SKU  --------------
#define SUP_CHINA_SKU
#define bSKU_china			BIT7	//u8SYS_MISC4  ECMEM_U8(ECRAM+0xA7)

/****************************************************************************
 *
 *
 *  PROJECT CONFIG
 *
 *
*****************************************************************************/

//#define EC_FORMAL_RELEASE

#define PLATFORM_ID					AMD_PLATFORM
#define HP_X360_MODEL				FALSE 	/* Ture: for G-sensor polling during S3 or disable KB */
//#define HP_CONNECTEDSTANDBY				/* Define : Support intel Connected Standby */
#define DISABLE_PWRBTNRST_BY_LID	TRUE
#define PWRSW_8S_HWRST_SUPPORT		5		/* Define : Support Power button hold 8 sec EC HW reset */


#define HP_GAMING_MODEL				FALSE//TRUE
#define HP_GAMING_PKEY				FALSE	//TRUE
#define HP_OMEN_OGH					FALSE	/* True : OGH control SPL/sPPT/fPPT by WMI */
#define HP_SW_FAN_SUPPORT			TRUE

#define CONFIG_ESPI_INTERFACE

/****************************************************************************
 *
 *
 *  EC SMBUS
 *
 *
*****************************************************************************/
/*
this project setting.
SMBUS	CONTROLLER				<===============> SMBUS PINTOUT
SMb ctrl reg chn A	=> SMbusCh1 <===============> PINTOUT 0 => GPF2/GPF3  =>
SMb ctrl reg chn B	=> SMbusCh2 <===============> PINTOUT 1 => GPC1/GPC2  =>
SMb ctrl reg chn C	=> SMbusCh3 <===============> PINTOUT 2 => GPF6/GPF7  =>
SMb ctrl reg chn D	=> SMbusCh4 <===============> PINTOUT 3 => GPH1/GPH2  =>
SMb ctrl reg chn E	=> SMbusCh5 <===============> PINTOUT 4 => GPE0/GPE7  =>
SMb ctrl reg chn F	=> SMbusCh6 <===============> PINTOUT 5 => GPA4/GPA5  =>
*/

#define SMBUS_CENTER_SUPPORT				/* Define : for SMBus service center */
//#define SMBUS_TOOL_SUPPORT				/* Define : for support SMBus utility*/
//#define SMCLK2_PIN_SEL_SUPPORT			/* Define : SMCLK2-GPC7; undefine : SMCLK2-GPF6 */


//SMBUS [PINOUT] ENABLE  (345678 need enable gcr)
/* Define : Support SMBUS CLK0/DAT0  GPF2/GPF3 */
/* Define : Support SMBUS CLK1/DAT1  GPC1/GPC2 */
/* Define : Support SMBUS CLK2/DAT2  GPF6/GPF7 */
#define SMB_PIN3_SUPPORT					/* Define : Support SMBUS CLK3/DAT3  GPH1/GPH2 */
#define SMB_PIN4_SUPPORT					/* Define : Support SMBUS CLK4/DAT4  GPE0/GPE7 */
//#define SMB_PIN5_SUPPORT					/* Define : Support SMBUS CLK5/DAT5  GPA4/GPA5 */
//#define SMB_PIN6_SUPPORT					/* Define : Support SMBUS CLK6/DAT6  GPD0/GPD1 */
//#define SMB_PIN7_SUPPORT					/* Define : Support SMBUS CLK7/DAT7  GPB2/GPH0 */
//#define SMB_PIN8_SUPPORT					/* Define : Support SMBUS CLK8/DAT8  GPB5/GPE6 */

//SMBUS [HOST] CONTROLLER ENABLE
#define SMBUS1_SUPPORT						/* Define : Support SMBUS channel A */
#define SMBUS2_SUPPORT						/* Define : Support SMBUS channel B */
#define SMBUS3_SUPPORT						/* Define : Support SMBUS channel C */
#define SMBUS4_SUPPORT						/* Define : Support SMBUS channel D */
#define SMBUS5_SUPPORT						/* Define : Support SMBUS channel E */
//#define SMBUS6_SUPPORT					/* Define : Support SMBUS channel F */

#define smb_pinout_select_0			1		/* Define : Support SMBUS CLK0/DAT0  GPF2/GPF3 */
#define smb_pinout_select_1			2		/* Define : Support SMBUS CLK1/DAT1  GPC1/GPC2 */
#define smb_pinout_select_2			3		/* Define : Support SMBUS CLK2/DAT2  GPF6/GPF7 */
#define smb_pinout_select_3			4		/* Define : Support SMBUS CLK3/DAT3  GPH1/GPH2 */
#define smb_pinout_select_4			5		/* Define : Support SMBUS CLK4/DAT4  GPE0/GPE7 */
#define smb_pinout_select_5			6		/* Define : Support SMBUS CLK5/DAT5  GPA4/GPA5 */
#define smb_pinout_select_6			7		/* Define : Support SMBUS CLK6/DAT6  GPD0/GPD1 */
#define smb_pinout_select_7			8		/* Define : Support SMBUS CLK7/DAT7  GPB2/GPH0 */
#define smb_pinout_select_8			9		/* Define : Support SMBUS CLK8/DAT8  GPB5/GPE6 */

//SMBUS HOST CONTROLLER PIN SELECT
#define SMB1_PIN_SEL				smb_pinout_select_0		/*slave in this project*/
#define SMB2_PIN_SEL				smb_pinout_select_1
#define SMB3_PIN_SEL				smb_pinout_select_2
#define SMB4_PIN_SEL				smb_pinout_select_3
#define SMB5_PIN_SEL				smb_pinout_select_4
#define SMB6_PIN_SEL				smb_pinout_select_5

//#define SUPPORT_SLAVE_SMB_A
//#define SUPPORT_SLAVE_SMB_B

//#define SMBSA_PIN_SEL 			smb_pinout_select_0
//#define SMBSB_PIN_SEL 			smb_pinout_select_1

/*	 NOTE !!!!!!
 *
 *	if change default smbus controller pin maaping , need update smbus reset table
 *		 "default SMBUSA mapping to smclk0/smdat0
 *		 "default SMBUSB mapping to smclk1/smdat1
 *		 "default SMBUSC mapping to smclk2/smdat2
 *		 "default SMBUSD mapping to smclk3/smdat3
 *		 "default SMBUSE mapping to smclk4/smdat4
 *		 "default SMBUSF mapping to smclk5/smdat5
 *
 */

//#define DEF_CUSTOM_SMBUS_RESET_TABLE

#define FORCE_SEARCH_NEXT					/* Define : Force search next SMBus device */
/****************************************************************************
 *
 *
 *  EC basic function support ,amost no change
 *
 *
*****************************************************************************/
#define GPIO_VOLT_SEL_SUPPORT				/* Select GPIO voltage 1.8V or 3.3V */

/*
 * Base address select 0x00:2E/2F 0x01:4E/4F 0x02:User define
 */
/*
 * HOST PNPCFG Base Address Select
 * 0b00 : 2E/2F
 * 0b01 : 4E/4F
 * 0b10 : User define SWCBALR | SWCBAHR
 */

#define INIT_BADR           		0x02    /* Base address select */
#define INIT_SWCBAHR        		0x00    /* I/O Port High Byte */
#define INIT_SWCBALR        		0x2E    /* I/O Port Low  Byte */

#ifdef EC_FORMAL_RELEASE
	#define INIT_I2EC				0x02    /* Enable I2EC R */
#else
	#define INIT_I2EC    			0x03   	/* Enable I2EC R/W */
#endif /*EC_FORMAL_RELEASE*/

/* The ITE 51366 DW version need change software mirro flow. Before DW, EC
 * software mirror after EC watchdog reset. After DW, EC need do software
 * morror before EC watchdog reset.
 */
#define EC_51366_DW

/****************************************************************************
 *
 *
 *  EC Firmware OEM Version
 *
 *
*****************************************************************************/

#define _BUILD_ECVER0   			'0'
#define _BUILD_ECVER1   			'.'
#define _BUILD_ECVER2   			'0'
#define _BUILD_ECVER3   			'A'
#define _BUILD_ECVER4   			'.'
#define _BUILD_ECVER5   			'T'
#define _BUILD_ECVER6   			'0'
#define _BUILD_ECVER7   			'1'

/* Values */
#define _EC_MAIN_VER    			0x00	/* = MAIN Version 	*/
#define _EC_SUB_VER     			0x0A    /* = SUB Version	*/
#define _EC_TEST_VER    			0x01    /* = TEST Version	*/
#define _EC_CODING_VER  			0x00    /* = CODING Version	*/

/****************************************************************************
 *
 *
 * ec pll setting
 *
 *
*****************************************************************************/

#define PLLFreqSetting01        	0x01    // 18 MHZ PLL frequency
#define PLLFreqSetting03        	0x03    // 32.3 MHZ PLL frequency
#define PLLFreqSetting07        	0x07    // 64.5 MHZ PLL frequency
#define PLLFreqSetting09        	0x09    // 48Mhz MHZ PLL frequency


#define ProjectPLLSetting			PLLFreqSetting03


/****************************************************************************
 *
 *
 * EC eflash /mirror /signatural setting
 *
 *
*****************************************************************************/

#define MIRROR_CODE_SUPPORT             	/* Define : Support iTE mirror code : download from BIOS flash*/
#define BBK_CHECKSUM_SUPPORT
//#define BBK_PROTECT_SUPPORT
//#define MIRROR_WRITEONCE_SUPPORT

#define EC_128KB					0
#define EC_256KB					1
#define EC_CODE_SIZE				EC_256KB

#define IS_EFLASH_256()				1		// (EC_CODE_SIZE == EC_256KB)
//#define IS_EFLASH_128()					// (EC_CODE_SIZE == EC_128KB)


#ifdef MIRROR_WRITEONCE_SUPPORT
	#define BBkMirrorSize           0x00  	/* Mirror Size (0x7F = 128 KB) */
#else

	#if (EC_CODE_SIZE == EC_128KB)
		#define BBkMirrorSize    	0x7D	/* Mirror Size (126 KB) */
	#elif (EC_CODE_SIZE == EC_256KB)
		//#define BBkMirrorSize 	0xFC	/* Mirror Size (252 KB) */ /*** For 256KB eFlash ***/
		#define BBkMirrorSize		0xF8	/* Mirror Size (252 KB) */ /*** For 512KB eFlash only use 256KB ***/
	#endif

#endif /*MIRROR_WRITEONCE_SUPPORT*/


#ifdef CONFIG_ESPI_INTERFACE
	#define EC_Signature_7th 		0xA4	/* eSPI */
#else
	#define EC_Signature_7th 		0xA5	/* LPC */
#endif
#ifdef MIRROR_CODE_SUPPORT
	#define EC_Signature_Flag       0x95	/* Mirror Enable */
	#define EC_Signature_Addr       BBkMirrorSize
#else
	#define EC_Signature_Flag 		0xB5	/* Mirror Disable */
	#define EC_Signature_Addr 		0xAA
#endif

#define EC_INDIRECT_FOLLOW					/* not defined : M1K  , defined : EC indirect read/write */


/****************************************************************************
 *
 *
 * INTEL / AMD PLATFORM SETTING
 *
 *
*****************************************************************************/

/* CPU Platform Setting */
#if (PLATFORM_ID == INTEL_PLATFORM)
	#define PECI_SUPPORT                   	/* Define : support PECI function */
	#define PM3_SUPPORT                    	/* Define : For intel PECI stress tool and other OEM command via PMC3 */
	#define PM4_SUPPORT
	//#define AMD_GPU_POWER_CONTROL

	#ifdef CONFIG_ESPI_INTERFACE
		#define ESPI_INTERFACE_SUPPORT  TRUE
		#define VW_SCI_SMI_SUPPORT		TRUE
		#define VW_PLTRST_SUPPORT		TRUE
		#define PECI_OVER_ESPI_SUPPORT
	#else
		#define ESPI_INTERFACE_SUPPORT  FALSE
		#define VW_SCI_SMI_SUPPORT		FALSE
		#define VW_PLTRST_SUPPORT		FALSE
	#endif

	#define SUPPORT_BIOS_ROM_32MB		FALSE
#else	/* AMD_PLATFORM */
	#define AMD_MODERN_STANDBY_S3
	#define AMD_STT_V20
	//#define AMD_STT_MIN_LIMIT
	#define WIN11_24H2_WAKE_EVENT
	// #define APML_ACPI_DBG
	#ifdef CONFIG_ESPI_INTERFACE
		#define ESPI_INTERFACE_SUPPORT	TRUE
		#define VW_SCI_SMI_SUPPORT		FALSE
		#define VW_PLTRST_SUPPORT		TRUE
	#else
		#define ESPI_INTERFACE_SUPPORT	FALSE
		#define VW_SCI_SMI_SUPPORT		FALSE
		#define VW_PLTRST_SUPPORT		FALSE
	#endif
	#define SUP_NV_SPL_fPPT_sPPT
	//#define AMD_FW18_WA
	//#define APU_Z8_SUPPORT
#endif /*(PLATFORM_ID == INTEL_PLATFORM)*/

/* GPU Platform Setting */
#define AMD_THERMAL_SUPPORT 	    FALSE   /* TRUE : Support AMD VGA thermal sensor */
#define NVIDIA_DB20_SUPPORT			TRUE

/* 0/1:Start address only active [31:12] */
#define MMIO_BIOS_MEMORY_ADDR		0xFE700000	// follow up OPP costa_GRG

/****************************************************************************
 *
 *
 * PS2 interface
 *
 *
*****************************************************************************/
#define PS2_interface				FALSE
#define TouchPad_only       	    TRUE    /* TRUE : Only touch pad device in this project */
/*
 * Note : If TouchPad_only is set, remeber to call
 * PowerOffClearTPPendingData() function in power off sequnce include (S3, S4, and S5)
 */

#if (TouchPad_only)
	#define MultiplexedModes    	FALSE   /* 1 : Support multiplexed modes. */
	#define PS2IFHotPlugHotSwap     0       /* 1 : Support PS2 interface hot-plug, hot-swap */
#else
	#define MultiplexedModes    	TRUE    /* 1 : Support multiplexed modes. */
	#define PS2IFHotPlugHotSwap     0       /* 1 : Support PS2 interface hot-plug, hot-swap */
#endif

//#define ITPD_DRIVER_ACK_SUPPORT        	/* Define : EC will respond to mouse driver */
#if (PS2_interface)
	#define Hook_Func_DisablePS2			/* hook function to oem check touch pad disable*/
	#define Hook_Func_CheckPS2Wake			/* hook function to oem check check s3 tp wake*/
#endif

/****************************************************************************
 *
 *
 * Keyboard scan
 *
 *
 ****************************************************************************/
//#define KB_FnStickKey           	0      	/* TRUE : for Fn stick key function */
#define KB_HW_KeyScan                       /* To support hardward keyscan */

#ifdef KB_HW_KeyScan
	#define KB_CLICK_TWICE_DEBOUNCE	35		/* ignore same key in 35 ms */
#else
	#define GPO_EXT_MATRIX     		FALSE 	/* TRUE : for sw scan ,using GPO Pin scan keyboard */
	#if (GPO_EXT_MATRIX)
		#define GPOKeyPin1H		    SET_MASK(GPDRF,BIT(0))	// For extend GPIO scan keys
		#define GPOKeyPin1L		    CLEAR_MASK(GPDRF,BIT(0))
		#define GPOKeyPin1Ctl	    GPCRF0  // GPCRF0
	#endif
#endif
#define KSO1617_FORCE_GPIO    		0		/* 1: KSO16,KSO17 force output low when enter ec sleep */


/*delay get keyboard buf when os init/disable/enable kb (AD/AE) */
#define KB_OS_INIT_DELAY			TRUE	/* TRUE : Key occur in AD/AE command */
#if 0
	#define KB_SKIP_FIND_PATH_LINE	11
#endif

//OEM_IN_KERNAL
//#define OEMCheckInKernal

#define SERVICE_SCAN_EXTEND_KEYBOARD_SUPPORT	FALSE	/* kernal keyboard scan extend io source */
#define EXTEND_KEYBOARD_FROM_GPIO				FALSE	/* TRUE : from ec gpio pin , FALSE : from io extender */

/****************************************************************************
 *
 *
 * extend io support
 *
 *
 ****************************************************************************/

#define IO8013_SUPPORT       		FALSE 	// TRUE : Enable IO expander 8013 IC function
#define IO830x_SUPPORT       		FALSE 	// TRUE : Enable IO expander 8300/8308 IC function ,select ic in io8300.c
#if (IO830x_SUPPORT + IO8013_SUPPORT  >= 2)
	#error "no support IO8013 + IO830x_SUPPORT both!!"
#endif


/****************************************************************************
 *
 *
 * OEM support function selection
 *
 *
 ****************************************************************************/
#define SUPPORT_LPC_PMIO_CONTROL    TRUE
#define SUPPORT_PWRBTN_SCANCODE     FALSE
#define SUPPORT_PWRBTN_OVR_MODE     FALSE


/*
 * HP feature
 */
//#define SUPPORT_LEDDRV_TLC59116
//#define SUPPORT_LEDDRV_NXP9955B
//#define SUPPORT_LEDDRV_NCT7362

#define LIGHTING_CONTROL			FALSE	/* TRUE: For gaming model of lighting control */
#define HP_4ZONE_ANIMATION_26C1		FALSE

#if (LIGHTING_CONTROL)
	#define HP_4ZONE_PWRON_ANIMATION		TRUE
	#define HP_4ZONE_PWRON_ANIMATION_TIMES	(3-1)
	#define HP_4ZONE_OGH_RGB_PATCH			TRUE
	#define HP_4ZONE_DIAG_WAVE_TEST 		TRUE
	#define HP_25C2_RGB_KB_OOBE_ANIMATION 	FALSE
#else
	#define HP_4ZONE_PWRON_ANIMATION		FALSE
	#define HP_4ZONE_OGH_RGB_PATCH			FALSE
	#define HP_4ZONE_DIAG_WAVE_TEST 		FALSE
	#define HP_25C2_RGB_KB_OOBE_ANIMATION 	FALSE
#endif

#define HP_ACTION_KEY                       /* Define for HP action key function */
#define HP_FN_STICK_KEY           	TRUE    /* Define for HP Fn stick key function */
#define HP_SYSTEM_ERROR_LED                 /* Define for System error led function */

#ifdef HP_SYSTEM_ERROR_LED
	#define HP_SYSTEM_ERROR_CAPSLK_LED		/* Define for system error led == caps lock led */
#endif
//#define HP_GSENSOR                        /* Define for HP Mobile mode or desktop mode */

#define HP_WRITE_PROTECT                  	/* Define for HP BIOS BBK and EC space write protection */
#define HP_THERMAL_POLICY                   /* Define support CPU thermal policy for cool sense. */
#define HP_BSOD_HOTKEY             			/* Define EC generate NMI 0x80 BSOD by hotkey */
#define HP_BAT_SHIP_MODE                  	/* Ship mode doesn't support of volks 20121120 doesn't support */
#define HP_BAT_STORAGE_MODE                 /* Battery Storage mode control. */
#define HP_BAT_SHIP_MODE_23C1		TRUE	/* Since 23C1 project change from storage mode to ship mode */
#define ENTER_BAT_STORAGE_MODE		0
#define ENTER_BAT_SHIP_MODE			1
#define HP_BAT_CRITICAL_MODE		ENTER_BAT_SHIP_MODE
#define HP_LID_BAT_STORAGE_MODE		FALSE
#define HP_BAT_SHIP_MODE_25C2		TRUE	/* Removes the battery capacity limitation control from BIOS/EC for battery ship/storage mode */
#define HP_NEW_ACIN_FLOW			TRUE
#define HP_TWO_RTC_TIMER			FALSE	// For Win11 two RTC timer
#define HP_TWO_STEPS_RESET_TIMER	FALSE
#define HP_PWRBTN_RESET_RTC			TRUE
#define SUP_26C1_SHUTDOWN_MODE
//#define HP_LidCloseDisableIKB             // When Lid close, EC need disable internal keyboard.
//new spec #define HP_ECIdleBlinkLED    	// blinking CapsLED during EC in idle
#define HP_BLT_SUPPORT				TRUE
#define HP_BLTE_BEHAVIOR			TRUE    // Battery Low Temperature environment behaviors (in 21C2 Common Spec.)
//#define HP_BLT_LCAP_DEBUG					/* When define, HP battery Low Temp/Low Cap Testing */
#define MMIO_ECRAM_SUPPORT			FALSE	// True : enable use MMIO interface to read/write EC RAM! FALES: use 62/66 port interface to read/write EC RAM!
#define SUPER_KB_SUPPORT			TRUE    // True : The power button and LED are located inside the keyboard
//#define HP_US3_KB_SUPPORT			TRUE    // True : Support HP Brazil (US3) KB
#define HP_PLN_SUPPORT				FALSE
#define HP_PC_BEEPSOUND_SUPPORT		FALSE	// For INTEL ARL beep sound
#define HP_6U_ACIN_PWRON			FALSE	/* Support HP 6U SKU - AC in power on feature */
#define HP_LID_AUTO_WAKE_24C2
//#define HP_INTEL_FAN_POLICY_25C1	TRUE
#define HP_AMD_FAN_POLICY_25C1		TRUE
#define HP_INTEL_FAN_POLICY_25C1	FALSE
#define HP_KB_BL_HOTKEY_25C1		TRUE
#define HP_KB_BL_HOTKEY_26C1		TRUE
#define SUPPORT_CAMERA_WP			TRUE	// True : Support camera write protect

#define HP_PD_UCSI_MSG_SUPPORT		TRUE	/* True : support 25C1 UCSI message of PD adapter */
#define SUP_FN_AUTO				// Default set FnSwitch auto
/*
 * Control ACPI
 */
#define ACPI_SMBUS_SUPPORT          TRUE    // True : for ACPI Smbus function
#define ACPI_SMSELECTOR             TRUE    // True : for Q 62/66 PCU only
#define ACPI_EC_QEVENT          	TRUE    // True : BIOS need to set acpi_os flag for EC, when system in ACPI mode
#define ACPI_QEVENT_PEND          	TRUE    // True : EC will pending q-event, if 62/66 IBF

/*
 * Power sequence
 */
#define EC_SLEEP_SUPPORT          	TRUE   // True : support EC sleep mode
#define POWER_SEQUENCE_ONLY         FALSE   // True : only support 1ms function

#ifdef CONFIG_ESPI_INTERFACE
	#if (VW_PLTRST_SUPPORT)
		#define LPCRST_WUI4_Support		FALSE   // True : LPC  PLT reset to WUI 4 (GPD2 = PLATFORM RESET)
		#define PLTRST_WUI63_Support    FALSE   // True : ESPI PLT reset to WUI 4 (GPD4 = PLATFORM RESET) , False :  PLT RESET in ESPI VW
	#else
		#define LPCRST_WUI4_Support 	TRUE	// True : LPC  PLT reset to WUI 4 (GPD2 = PLATFORM RESET)
		#define PLTRST_WUI63_Support	FALSE	// True : ESPI PLT reset to WUI 4 (GPD4 = PLATFORM RESET) , False :  PLT RESET in ESPI VW
	#endif
#else
	#define LPCRST_WUI4_Support		TRUE   	// True : LPC  PLT reset to WUI 4 (GPD2 = PLATFORM RESET)
	#define PLTRST_WUI63_Support    FALSE   // True : ESPI PLT reset to WUI 4 (GPD4 = PLATFORM RESET) , False :  PLT RESET in ESPI VW
#endif

#define EXT3_WAKE_SUPPORT           TRUE    // True : Using external timer 1 to wake up EC from deep sleep mode
#define EC_EXTWD_SUPPORT       		FALSE   // True : Real time watch dog 2
#define EC_DISABLE_SHUTDOWN         FALSE   // True : EC will check ICT_TEST pin to enable/disable software shutdown
#define Note_BIOS_Batlow            FALSE   // True : issue Q2E per percentage after battery low

#if (HP_FN_STICK_KEY)
	#undef KB_FnStickKey
	#define KB_FnStickKey			TRUE
#endif

#define nVidia_PPAB_Support 		TRUE
#define nVidia_DBDC_SUPPORT			FALSE	/* nVidia Dynamic Boost by battery capacity */


//-----------------------------------------------------------------------------
// Fan & Thermal
//-----------------------------------------------------------------------------
#define HP_FAN_RUN_TIME_CHECK		TRUE	// true : run time check fan rpm function
#define SUPPORT_FAN_90A				FALSE
#define SUPPORT_FAN_ERROR_LOG		TRUE	// true : log fan error
#define DISABLE_FAN_ERRORS			FALSE	// True : Disable Fan error in DB SMT.
#define VGA_TEMP_SENSOR_SUPPORT     FALSE    // True : Support VGA thermal sensor Nvidia

#define TEMP_SENSOR_1_SUPPORT      	FALSE   // True : Support thermal sensor 1
#define TEMP_SENSOR_2_SUPPORT      	FALSE   // True : Support thermal sensor 2
#define IR_SENSOR_SUPPORT			FALSE	// True : Support IR sensor, if support then check what IR sensor vendor is? TI or OST
#define IR_SENSOR_SLEEP_SUPPORT		FALSE	// True : Support IR sensor sleep mode
#define IEC62368_SUPPORT			FALSE//TRUE	// True : Support thermal 62368 criteria
#define IEC62368_S4_SUPPORT			TRUE
#define BARREL_RTL_DX_SUPPORT		FALSE
#define FAN_NOISE_SIGNAL_SUPPORT	TRUE	// True: Support HP Fan Noise Signal Implement
#define THERMISTER_S4_SUPPORT   	TRUE
#define FanStallToS4                TRUE
//#define SUP_CPUT_AVG_CHANGE						/* For HP & Thermal define > to 16s/8s (Rising/Falling).	*/
//#define WA_CPU_TEMP_ABNORMAL
//-----------------------------------------------------------------------------
// Battery
//-----------------------------------------------------------------------------

//#define CHARGER_NVDC_SUPPORT		TRUE	// Move to OEM_ChargerCtrl.H
#define BAT_CHARGER_SUPPORT         TRUE    // True : Battery function enable
#define BAT_LOW_SHUTDOWN_SUPPORT  	FALSE   // Battery RSOC = 0 and RM < 20 mAh EC shutdown system.
#define BAT_OTP_PSTATE_SUPPORT		FALSE	/* Battery OTP to change P-State */
#define SUPPORT_S0_0p7C_LIMIT		FALSE

//-----------------------------------------------------------------------------
// PECI
//-----------------------------------------------------------------------------
#ifdef PECI_SUPPORT
	#define PECI_RD_CPU_TEMP		TRUE	// 1 : Getting CPU temperature via PECI interface
	#define PECI_RD_DRAM_TEMP		FALSE
	#define PECI_RD_PKG_TEMP		FALSE
	#define AC_TURBO_ALGORITHM		TRUE
	#define DYNAMIC_PL1_SUPPORT		FALSE	// True : support Dynamic PL1 function.
	#define OCP_DPL1_SUPPORT        TRUE    // Ture : support OCP DPL1 function
	#define PECIPL1_Enable          TRUE    // True : Enables PECI power limit 1.
	#define PECIPL2_Enable          TRUE    // True : Enables PECI power limit 2.
	//#define PECIPL3_Enable        TRUE    // True : Enables PECI power limit 3.
	#define PECIPL4_Enable          TRUE    // True : Enables PECI power limit 4.
	#define PECI_PKG_POWER_SUPPORT	FALSE
#else
	#define PECI_RD_CPU_TEMP		FALSE	// 1 : Getting CPU temperature via PECI interface
	#define PECI_RD_DRAM_TEMP		FALSE
	#define AC_TURBO_ALGORITHM		FALSE
	#define DYNAMIC_PL1_SUPPORT		FALSE	// True : support Dynamic PL1 function.
	#define OCP_DPL1_SUPPORT        FALSE	// Ture : support OCP DPL1 function
	#define PECIPL1_Enable          FALSE   // True : Enables PECI power limit 1.
	#define PECIPL2_Enable          FALSE   // True : Enables PECI power limit 2.
	//#define PECIPL3_Enable        FALSE   // True : Enables PECI power limit 3.
	#define PECIPL4_Enable          FALSE   // True : Enables PECI power limit 4.
#endif

//-----------------------------------------------------------------------------
// DPTF
//-----------------------------------------------------------------------------
#if (PLATFORM_ID == INTEL_PLATFORM)
	#define INTEL_DPTF_SUPPORT      	TRUE    // True : Dynamic Platform and Thermal Framework
#else // AMD_PLATFORM
	#define INTEL_DPTF_SUPPORT      	FALSE    // True : Dynamic Platform and Thermal Framework
#endif

//#define SUP_DDT_NOTIFY


//-----------------------------------------------------------------------------
// Mailbox (back door)
//-----------------------------------------------------------------------------
#define MAILBOX_RW_ECRAM           	TRUE    // True : Host can read/write ec ram via mailbox
#define MAILBOX_RD_ECRAM            TRUE    // True : Host can read ec ram via mailbox
#define MAILBOX_WR_ECRAM           	TRUE    // True : Host can write ec ram via mailbox
#define MAILBOX_HOOK_SUPPORT        TRUE    // True : Hook function For mailbox write EC space




/****************************************************************************
*
*
* USB C /PD Support
*
*
****************************************************************************/
#define TYPEC_PD_SUPPORT			TRUE	// True : support TI PD Controller
//--------------------------
#define NONE_PD						0
#define TI_PD						BIT0
#define IFX_PD						BIT1
#define RTK_PD						BIT2	// if enable RTK , UCSI must be true.
#define MULTI_PD					(BIT7|TI_PD)			//Or TI only 1 port

#if (TYPEC_PD_SUPPORT)
	#define TYPEC_PD_TYPE			MULTI_PD//RTK_PD	// Select supported PD vendor
#else
	#define TYPEC_PD_TYPE			NONE_PD
#endif

#if (TYPEC_PD_SUPPORT)
	#define TYPEC_PD_CHARGER				TRUE	// True : support PD charger/adapter/power role
	#define TYPEC_PD_PORT_POWER_CONTROL		FALSE	// True : support disable PD port power by EC gpio , FALSE : support disable PD port power by PD IC
	#define I2C_TRANSFER_TUNNEL_SUPPORT		TRUE	// True : support I2C data transfer
	//	#define DREAM_COLOR_TUNNEL_SUPPORT	FALSE	// True : support dream color I2C data transfer
	#define UCSI_SUPPORT                	TRUE    // True : support UCSI function
	#define HP_ALT_MODE_SUPPORT				TRUE	// True : Support Hook Dock via HP ALT Mode only power led is valided

	#if (TYPEC_PD_TYPE & IFX_PD)
		#define TYPEC_PD_GET_DP_STATUS		TRUE
	#else
		#define TYPEC_PD_GET_DP_STATUS		FALSE
	#endif

	#if (HP_ALT_MODE_SUPPORT)
		#define S3_PWRLED_BREATH_SUPPORT	TRUE	// True : HOOK S3 power led as Breathing, False: Blinking

		#ifdef HP_CONNECTEDSTANDBY
			#define HP_S3_PWRLED_DIM		FALSE	// Ture: Support S3 power led for Hook Dock via HP ALT Mode
		#else
			#define HP_S3_PWRLED_DIM		TRUE	//
		#endif
	#else
		#define S3_PWRLED_BREATH_SUPPORT	FALSE	// True : HOOK S3 power led as Breathing, False: Blinking
		#define HP_S3_PWRLED_DIM			FALSE	// Ture: Support S3 power led for Hook Dock via HP ALT Mode
	#endif

	#if (TYPEC_PD_TYPE & RTK_PD)
		#define RTK_PD_GETVDO_WA			TRUE
	#else
		#define RTK_PD_GETVDO_WA			FALSE
	#endif

#else
	#define TYPEC_PD_CHARGER				FALSE	// True : support PD charger/adapter/power role
	#define TYPEC_PD_PORT_MOS_CTRL			FALSE	// True : support disable PD port power
	#define TYPEC_PD_PORT_POWER_CTRL		FALSE	// True : support disable PD port power
	//#define TYPEC_PD_POWER_LIMIT			FALSE	// True : support limit  PD port loading
	//#define TYPEC_PD_SLEEP_MODE			FALSE	// True : support PD Sleep mode
	#define I2C_TRANSFER_TUNNEL_SUPPORT		FALSE	// True : support I2C data transfer
	//	#define DREAM_COLOR_TUNNEL_SUPPORT	FALSE	// True : support dream color I2C data transfer
	#define UCSI_SUPPORT                	FALSE   // True : support UCSI function
	#define HP_ALT_MODE_SUPPORT				FALSE	// True : Support Hook Dock via HP ALT Mode only power led is valided
	#define HP_S3_PWRLED_DIM				FALSE	// Ture : Support S3 power led for Hook Dock via HP ALT Mode
	#define S3_PWRLED_BREATH_SUPPORT		FALSE	// True : HOOK S3 power led as Breathing, False: Blinking
#endif

#if(TYPEC_PD_TYPE & TI_PD)
	#define TYPEC_PD_POWER_LIMIT		FALSE		// True : support limit  PD port loading
	#define TYPEC_PD_SLEEP_MODE			TRUE		// True : support PD Sleep mode
	#define TYPEC_PD_ROMLESS		    FALSE   	// True : Support PD flash-less process.
	#define SUPPORT_PD_HEADER			FALSE
	#define SUPPORT_PD_BC12				FALSE
	#define TI_65988_SET_PDR_WA         TRUE    	//
	#define SUPPORT_SINK_READY			FALSE
	#define SUPPORT_SRDY_RETRY			FALSE
	#define SUPPORT_EPR_CHANGE			FALSE		// True : Support change EPR to SPR on S5, for reduce power.
	#define Spport_Set_PD_UPbit_2       TRUE    	// True : PD UP Bit.
	#define SUPPORT_TI_6699x			TRUE
	#define PD_ONE_CHIP_ONE_PORT		FALSE
	#define PD_MUX_ERROR_HANDLING 		FALSE
#elif (TYPEC_PD_TYPE & RTK_PD)
	#define TYPEC_PD_POWER_LIMIT		FALSE		// True : support limit  PD port loading
	#define TYPEC_PD_SLEEP_MODE			FALSE		// True : support PD Sleep mode
	#define TYPEC_PD_ROMLESS			FALSE   	// True : Support PD flash-less process.
	#define SUPPORT_PD_HEADER			FALSE
	#define SUPPORT_PD_BC12				FALSE
	#define TI_65988_SET_PDR_WA         FALSE    	//
	#define SUPPORT_SINK_READY			FALSE
	#define SUPPORT_SRDY_RETRY			FALSE
	#define SUPPORT_EPR_CHANGE			FALSE		// True : Support change EPR to SPR on S5, for reduce power.
	#define Spport_Set_PD_UPbit_2       FALSE    	// True : PD UP Bit.
	#define SUPPORT_TI_6699x			FALSE
	#define PD_ONE_CHIP_ONE_PORT		FALSE
	#define PD_MUX_ERROR_HANDLING 		FALSE
	#define RTK_Unify_Mod_ID
	#define SUPPORT_REIMER_UPDATE 		TRUE
	#define RTK_PD_Port1_TBT			TRUE
	#define RTK_PD_Port2_TBT			FALSE
	#define Support_PD_UPCtrl
	//#define SUP_RTK_UCSI_MSG
	#define Disable_HP_PD_MSG
	#define SUP_UCSI_CON_RESET_WA		TRUE

	#if (PROJECT_PLATFORM==ENVY_HPT_GPT)
		#define Prj_Unify_mod_id			0x0C		// mod id depends on prj pd conncet device.
		#define Prj_Redriver_Type			0x01
		#define Prj_Auxmux_Auto_Port1		0x01		// 0:Auto Flip AUXMUX, 1:Bypass Signal
		#define Prj_Auxmux_Auto_Port2		0x00		// 0:Auto Flip AUXMUX, 1:Bypass Signal
	#endif

	#if (PROJECT_PLATFORM==ENVY_HPT_GPT)
		#define Prj_Unify_Palt				0x02		// RPL / ADL
	#endif

	//#define RTK_VOLT_LIMIT
#else
	#define TYPEC_PD_POWER_LIMIT		FALSE		// True : support limit  PD port loading
	#define TYPEC_PD_SLEEP_MODE			FALSE		// True : support PD Sleep mode
	#define TYPEC_PD_ROMLESS			FALSE   	// True : Support PD flash-less process.
	#define SUPPORT_PD_HEADER			FALSE
	#define SUPPORT_PD_BC12				FALSE
	#define TI_65988_SET_PDR_WA         FALSE
	#define SUPPORT_SINK_READY			FALSE
	#define SUPPORT_SRDY_RETRY			FALSE
	#define SUPPORT_EPR_CHANGE			FALSE		// True : Support change EPR to SPR on S5, for reduce power.
	#define Spport_Set_PD_UPbit_2       FALSE    	// True : PD UP Bit.
	#define SUPPORT_TI_6699x			FALSE
	#define PD_ONE_CHIP_ONE_PORT		FALSE
	#define PD_MUX_ERROR_HANDLING 		FALSE

#endif

#if (TYPEC_PD_TYPE & IFX_PD)
	#define RTL_UPDATE_SUPPORT			TRUE
#else
	#define RTL_UPDATE_SUPPORT			FALSE
#endif

#if (TYPEC_PD_CHARGER && (TYPEC_PD_TYPE & RTK_PD))
	#define BARREL_PRIORITY_SUPPORT		TRUE
#else
	#define BARREL_PRIORITY_SUPPORT		FALSE
#endif

#define CC_LOGIC_SUPPORT				FALSE		// Ture : support CC logic (TPS25810, TypeC DFT controller)

//-----------------------------------------------------------------------------
// Barrel Adapter
//-----------------------------------------------------------------------------
#define SUPPORT_ADP_45W				TRUE	// Platform support 45W adapter
#define SUPPORT_ADP_65W				TRUE	// Platform support 65W adapter
#define SUPPORT_ADP_90W				FALSE	// Platform support 90W adapter
#define SUPPORT_ADP_120W			FALSE	// Platform support 120W adapter
#define SUPPORT_ADP_135W			FALSE	// Platform support 135W adapter
#define SUPPORT_ADP_150W			FALSE	// Platform support 150W adapter
#define SUPPORT_ADP_180W			FALSE	// Platform support 180W adapter
#define SUPPORT_ADP_200W			FALSE	// Platform support 200W adapter
#define SUPPORT_ADP_230W    		FALSE	// Platform support 230W adapter
#define SUPPORT_ADP_280W    		FALSE	// Platform support 280W adapter
#define SUPPORT_ADP_330W			FALSE	// Platform support 330W adapter

#define SATColNum					5		// The Column Number of SmartAdapterTab
//#define SUPPORT_AC_IN_LEARN					/* Define : KBC setting table requirment */
//#define PLATFORM_OCP_SUPPORT				/* Define : redefine platform power after battery in */
//#define SUP_FN_MAJOR_HOTKEY
//#define SUPPORT_ACOK_INT					/* Use ACOK(GPE4) INT to reduce AC to DC PROCHOT active time */
//
//-----------------------------------------------------------------------------
// Other
//-----------------------------------------------------------------------------
#define EC_ADC_SUPPORT              	TRUE    // True : support ADC function
#define EC_LED_SUPPORT              	TRUE    // True : support LED control function
#define EC_ACPI_WR_HOOK_SUPPORT        	TRUE    // True : Hook function For ACPI command 0x81 write EC space
#define EC_S3_KBD_WAKE_SUPPORT          TRUE    // True : support S3 wake up from internal keyboard
#define EC_S3_ITPD_WAKE_SUPPORT         FALSE   // True : support S3 wake up from internal touchpad
#define INSYDE_BIOS_SUPPORT             TRUE    // True : BIOS code base is used Insyde BIOS
#define EC_S5_KEYSCAN_OFF_SUPPORT       FALSE   // True : EC doesn't scan keyboard in S5 S4
//#define EC_S5_ADC_OFF_SUPPORT         FALSE   // True : EC Disable DAC module in S5 S4
#define EC_DC_CRISIS_HOTKEY_SUPPORT     TRUE    // True : Support DC mode crisis hotkey checking.
#define EC_RTC_TIMER_SUPPORT           	TRUE    // True : Support EC external timer2 emulates RTC function.
#define EC_RTC_TIMER_CAL_SUPPORT        TRUE    // True : To add/sub offset time of EC RTC time in S5,S4,and S3.
#define EC_THERMISTOR_SUPPORT       	TRUE    //
#define THERMISTOR1_SUPPORT				TRUE	// True : Read TM6 thermistor
#define THERMISTOR2_SUPPORT				TRUE	// True : Read TM5 thermistor
#define THERMISTOR3_SUPPORT				TRUE	// True : Read TM4 thermistor
#if (THERMISTOR3_SUPPORT)
	#define AMD_STT_V20_TM4						/* Define : Enable TM4 to STT temperature */
#endif

#define EC_ADAPTER_RECHECK      		TRUE    //
#define EC_USB_CHARGER                  TRUE  	// True : Support USB Charge //Ex: Vine:TRUE, Napa:FALSE
#define EC_USBD_DYNAMIC_CHARGE			FALSE	// True: Support USB dynamic charge with ILIM_SEL pin (CDP and SDP2 switch on S0)
#define EC_USB_PORT_LOW_ACTIVE			FALSE	// True: USBC port control from active high to low due to eLPM support and avoid leakage current
#define EC_ACPI_ERR13_RETRY             TRUE   	// ACPI Error (13) workaround select, TRUE : 80/81/82 SCI retry.  FALSE : 82 SCI retry
#define EC_H2RAM_SUPPORT             	TRUE
#define EC_HP_WMI07_SUPPORT             TRUE
#define EC_ELPM_SUPPORT                	FALSE   // True: Support low power mode to cut off EC power.
#define EC_LPM_RTC_TIMER_SUPPORT        FALSE   // True: enable RTC timer (PCF8563) for wake up LPM.
#define EC_PWM_PROCHOT_SUPPORT        	FALSE	// True: set prochot pin to PWM  False: set prochot pin to GPIO
#define DEVIE_INFO_GATHERING_SUPPORT	TRUE

//-----------------------------------------------------------------------------
// WORK AROUND
//-----------------------------------------------------------------------------
#define EC_EXT2_WA               	TRUE    //
#define HOST_OBF_WA           		TRUE   	// OBF
#define SUPPORT_SHUTTERCAM			FALSE
//-----------------------------------------------------------------------------
// Project work run
//-----------------------------------------------------------------------------
#define BAT_CSP_SUPPORT  			TRUE	// Battery CSP (Cell Swelling Prevention) mode

#define HP_BAT_SAFETY_SUPPORT		FALSE
#define HP_BAT_COUNTERFEIT_SUPPORT	TRUE	// enable
#define HP_BAT_CARE_SUPPORT			TRUE

/*
TRUE: HP_BAT_CARE_SUPPORT (aka Swelling WA)
** Battery Care Function (100%): The battery charge stops at 91~100%.
** Battery Care Function (80%): The battery charge stops at 76~80%.
** Battery Care Function (50%): The battery charge stops at 46~50%.
*/
#define LID_OFF_PWRON_HDMI_SUPPORT	FALSE

//-----------------------------------------------------------------------------
// OEM Save Data to EC Flash
//-----------------------------------------------------------------------------
#define EC_ROM_LOG_SUPPORT				TRUE
#if (!EC_ROM_LOG_SUPPORT)
	#define EC_ROM_LOG_SHUTDOWN_CODE	FALSE
#else
	#define EC_ROM_LOG_SHUTDOWN_CODE	TRUE
#endif


/****************************************************************************

* Debug function

****************************************************************************/

//#define UART_DEBUG

#ifdef UART_DEBUG
	#define UART_SMBUS_DEBUG	        FALSE
#else
	#define UART_SMBUS_DEBUG	        FALSE
#endif



/****************************************************************************

* PMIC FW UPDATE

****************************************************************************/

#define PMIC_FW_UPDATE						TRUE
#if (PMIC_FW_UPDATE)
	#define PMIC_FW_UPDATE_MPS_CPU		 	TRUE
	#define PMIC_FW_UPDATE_MPS_GPU		 	FALSE
	#define PMIC_FW_UPDATE_UPI              FALSE
	#define PMIC_FW_UPDATE_RICHTEK			FALSE
	#define PMIC_FW_UPDATE_AOS				FALSE
#else
	#define PMIC_FW_UPDATE_MPS_CPU		 	FALSE
	#define PMIC_FW_UPDATE_MPS_GPU		 	FALSE
	#define PMIC_FW_UPDATE_UPI              FALSE
	#define PMIC_FW_UPDATE_RICHTEK			FALSE
	#define PMIC_FW_UPDATE_AOS				FALSE
#endif

#if (PMIC_FW_UPDATE_MPS_CPU)
	/* default is MSP_2900 */
	#define PMIC_MPS_2825				/* define for MPS_2825 */
#endif

#if (PMIC_FW_UPDATE_RICHTEK)
	#define CONFIG_RICHTEK_DEFAULT		FALSE
	#define CONFIG_RICHTEK_RT3700		FALSE
	#define CONFIG_RICHTEK_RT3645		FALSE
	#define CONFIG_RICHTEK_RT3674		FALSE//TRUE
#endif

//-----------------------------------------------------------------------------
// OEM Debug selection
// Note : All default should be disable
//-----------------------------------------------------------------------------
#define EC_S3_FASTBOOT_SUPPORT      FALSE	// True : EC wakes up system from S3 automatic
#define EC_S3_FASTBOOT_TIME         3000	// Time base is 1ms
#define EC_S4S5_FASTBOOT_SUPPORT    FALSE	// True : EC wakes up system from S4 or S5 automatic
#define EC_S4S5_FASTBOOT_TIME       3000	// Time base is 1ms
#define EC_CPU_85_SUPPORT           FALSE	// True : the cpu temperature always 85.
#define EC_FAN_ALWAYS_ON_SUPPORT    FALSE	// True : Fan always on for DB SMT or debug used.
#define EC_QEVENT_DEBUG             FALSE	// True : Write Q-Event number to u8QEvent_Debug (0x4F7)
#define EC_PORT_80H_DEBUG           TRUE	// for db debug
#define EC_PORT_80H_DEBUG_MAXIM6958	TRUE	// for used with MAXIM IC - MAX6958/MAX6959.
#define CATERR_DETECTION			FALSE	//

#if (EC_PORT_80H_DEBUG_MAXIM6958)
	#define EC_PORT_80H_DEBUG_GPIO  FALSE	// ENABLE for DB debug send 80 port data to gpio
#else
	#define EC_PORT_80H_DEBUG_GPIO  TRUE	// ENABLE for DB debug send 80 port data to gpio
#endif

#define EC_ITPD_WAKE_DEBUG          FALSE
#define EC_ACPI_DEBUG               FALSE
#define DEBUG_DISABLE_ALL_PROTECT	FALSE	/* True: For Thermal team evaluate thermal, CPU max performance and disable thermistor HW shutdown */

//-----------------------------------------------------------------------------
// Smart Thermal protection define
//-----------------------------------------------------------------------------
#define HP_DTT_RSOC_25          25              // uint: %
#define HP_DTT_RSOC_20          20              // uint: %

/*
* Battery Charger IC
*/

#if (PROJECT_PLATFORM == ENVY_HPT_GPT)
	#define	BQ25728
	#define RT9478CF		// second source, Pin to Pin BOM to BOM compatible with BQ25728

	#define SUP_CV_NOT_ZERO
	//------ 2 Cell Battery -------------------
	#define SUP_2S_Battery
#else // (PROJECT_PLATFORM == ENVY_GPT)
	#define	BQ25728
	#define RT9478CF		// second source, Pin to Pin BOM to BOM compatible with BQ25728

	#define SUP_CV_NOT_ZERO
	//------ 2 Cell Battery -------------------
	#define SUP_2S_Battery
#endif

//------------------------------------------------------------
// Debug Message function
//------------------------------------------------------------



//-----------------------------------------------------------------------------
#endif  //OEM_Project_H
/*-----------------------------------------------------------------------------
 * End of OEM_Project.H */

