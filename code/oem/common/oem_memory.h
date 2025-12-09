/*
 * TITLE: OEM_MEMORY.H - OEM_MEMORY.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

/*
 * [Kernel Memory Range] 0x00080000 ~ 0x000801FF 512 bytes
 *
 * 0x00080000-0x000800FF   Kernel code RAM 0
 * 0x00080100-0x000801FF   Kernel code RAM 1
 *
 * [OEM Memory Range] 0x00080200 ~ 0x00081FFF 7K bytes
 *
 * 0x00080200-0x000802FF   OEM RAM 2
 * 0x00080300-0x000803FF   OEM RAM 3
 * 0x00080400-0x000804FF   OEM RAM 4
 * 0x00080500-0x000805FF   OEM RAM 5
 * 0x00080780-0x000807FF   OEM RAM 7
 * 0x00080800-0x000808FF   OEM RAM 8
 * 0x00080900-0x000809FF   OEM RAM 9
 * 0x00080A00-0x00080AFF   OEM RAM A
 * 0x00080B00-0x00080BFF   OEM RAM B
 * 0x00080C00-0x00080CFF   OEM RAM C
 * 0x00080D00-0x00080DFF   OEM RAM D
 * 0x00080E00-0x00080EFF   OEM RAM E
 * 0x00080F00-0x00080FFF   OEM RAM F
 * 0x00081000-0x000810FF   OEM RAM 10
 * 0x00081100-0x000811FF   OEM RAM 11
 * 0x00081200-0x000812FF   OEM RAM 12
 * 0x00081300-0x000813FF   OEM RAM 13
 * 0x00081400-0x000814FF   OEM RAM 14
 * 0x00081500-0x000815FF   OEM RAM 15
 * 0x00081600-0x000816FF   OEM RAM 16
 * 0x00081700-0x000817FF   OEM RAM 17
 * 0x00081800-0x000818FF   OEM RAM 18
 * 0x00081900-0x000819FF   OEM RAM 19
 * 0x00081A00-0x00081AFF   OEM RAM 1A
 * 0x00081B00-0x00081BFF   OEM RAM 1B
 * 0x00081C00-0x00081CFF   OEM RAM 1C
 * 0x00081D00-0x00081DFF   OEM RAM 1D
 * 0x00081E00-0x00081EFF   OEM RAM 1E
 * 0x00081F00-0x00081FFF   OEM RAM 1F
 *
 * [Project Memory Range] 0x00080600 ~ 0x000806FF 256 bytes
 *
 * 0x00080600-0x000806FF   OEM RAM 6
 *
 *---------------------------------------------------------------------------*/
#ifndef OEM_MEMORY_H
#define OEM_MEMORY_H

#include "oem_project.h"
#include "com_erpmc_type.h"

//#define EC_RAMBase              0x00080000
#define EC_RAMBase 					SRAM_DATA_CORE_BASE_ADDR

#define ECRAM						EC_RAMBase+0x0300
#define OEMRAM2                 	EC_RAMBase+0x0200   // EC_RAMBase+0x0200
#define OEMRAM3                 	EC_RAMBase+0x0300   // EC_RAMBase+0x0300
#define OEMRAM4                 	EC_RAMBase+0x0400   // EC_RAMBase+0x0400
#define OEMRAM5                 	EC_RAMBase+0x0500   // EC_RAMBase+0x0500
#define OEMRAM7                 	EC_RAMBase+0x0700   // EC_RAMBase+0x0700

#define OEMRAM8                 	EC_RAMBase+0x0800   // EC_RAMBase+0x0800
#define OEMRAM9                 	EC_RAMBase+0x0900   // EC_RAMBase+0x0900
#define OEMRAMA                 	EC_RAMBase+0x0A00   // EC_RAMBase+0x0A00
#define OEMRAMB                 	EC_RAMBase+0x0B00   // EC_RAMBase+0x0B00
#define OEMRAMC                 	EC_RAMBase+0x0C00   // EC_RAMBase+0x0C00
#define OEMRAMD                 	EC_RAMBase+0x0D00   // EC_RAMBase+0x0D00
#define OEMRAME                 	EC_RAMBase+0x0E00   // EC_RAMBase+0x0E00
#define OEMRAMF                 	EC_RAMBase+0x0F00   // EC_RAMBase+0x0F00

#define OEMRAM10			    	EC_RAMBase+0x1000	// EC_RAMBase+0x1000
#define OEMRAM11			    	EC_RAMBase+0x1100	// EC_RAMBase+0x1100
#define OEMRAM12			    	EC_RAMBase+0x1200	// EC_RAMBase+0x1200
#define OEMRAM13			    	EC_RAMBase+0x1300	// EC_RAMBase+0x1300
#define OEMRAM14			    	EC_RAMBase+0x1400	// EC_RAMBase+0x1400
#define OEMRAM15			    	EC_RAMBase+0x1500	// EC_RAMBase+0x1500
#define OEMRAM16			    	EC_RAMBase+0x1600	// EC_RAMBase+0x1600
#define OEMRAM17			    	EC_RAMBase+0x1700	// EC_RAMBase+0x1700

#define OEMRAM18			    	EC_RAMBase+0x1800	// EC_RAMBase+0x1800
#define OEMRAM19			    	EC_RAMBase+0x1900	// EC_RAMBase+0x1900
#define OEMRAM1A			    	EC_RAMBase+0x1A00	// EC_RAMBase+0x1A00
#define OEMRAM1B			    	EC_RAMBase+0x1B00	// EC_RAMBase+0x1B00
#define OEMRAM1C			    	EC_RAMBase+0x1C00	// EC_RAMBase+0x1C00
#define OEMRAM1D			    	EC_RAMBase+0x1D00	// EC_RAMBase+0x1D00
#define OEMRAM1E			    	EC_RAMBase+0x1E00	// EC_RAMBase+0x1E00
#define OEMRAM1F			    	EC_RAMBase+0x1F00	// EC_RAMBase+0x1F00
#define OEMRAM20			    	EC_RAMBase+0x2000	// EC_RAMBase+0x2000
#define OEMRAM21			    	EC_RAMBase+0x2100	// EC_RAMBase+0x2100
#define OEMRAM22			    	EC_RAMBase+0x2200	// EC_RAMBase+0x2200
#define OEMRAM23			    	EC_RAMBase+0x2300	// EC_RAMBase+0x2300
#define OEMRAM24			    	EC_RAMBase+0x2400	// EC_RAMBase+0x2400
#define OEMRAM25			    	EC_RAMBase+0x2500	// EC_RAMBase+0x2500
#define OEMRAM26			    	EC_RAMBase+0x2600	// EC_RAMBase+0x2600
#define OEMRAM27			    	EC_RAMBase+0x2700	// EC_RAMBase+0x2700
#define OEMRAM5C			    	EC_RAMBase+0x5C00	// EC_RAMBase+0x5C00

#define OEMRAM60					EC_RAMBase+0x6000	// EC_RAMBase+0x6000
#define OEMRAM64					EC_RAMBase+0x6400	// EC_RAMBase+0x6400
#define OEMRAM65					EC_RAMBase+0x6500	// EC_RAMBase+0x6400
/* ### Define CPU Type ###
 * Supported CPU type for Fan/OCP/cTDP control, etc.
 */
typedef enum
{
	/*  */
	RPL_U = 1,
	RPL_P = 2,						/* 28W */
	RPL_H = 3,						/* 45W */
} eCPU_ID;

/* ### Define GPU Type ###
 * Supported GPU type for Fan/OCP control, etc.
 */
typedef enum
{
	UMA = 						0,	/* UMA always set to "0" */
	/* Nvidia GPUs: 0x01 ~ 0x3F */
	NV_GN20 = 					0x04,
	NV_GN20_S7_B = 				0x05,
	NV_GN20_P0_R_K2 = 			0x06,
	NV_GN21 = 					0x08,
	NV_GN21_X2 = 				0x09,
	NV_GN21_X4 = 				0x0A,
	NV_GN21_X6 = 				0x0B,
	NV_GN22 = 					0x10,
	NV_GN22_X2 = 				0x11,
	NV_GN22_X4 = 				0x12,
	NV_GN22_X6 = 				0x13,

	/* AMD GPUs: 0x40 ~ 0x7F */
	AMD_R17M_P1_70_40W = 		0x80,		/* AMD GPUs: 0x01 ~ 0x0F */
	AMD_R17M_E1_90_85W = 		0x81,
} eGPU_ID;

//*****************************************************************************
extern UINT8 *Tmp_XPntr;
extern UINT8 *Tmp_XPntr1;

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 2 (0008:0200 ~ 0008:02FF)                                         */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
/* ### 0x0200 ~ 0x022F ###
 * Power Sequence variable location
 */
#define u8System_Pwr_State      	ECMEM_U8(OEMRAM2+0x00)
#define u8Power_Seq_Step        	ECMEM_U8(OEMRAM2+0x01)
#define u8Delay_Slp_Time        	ECMEM_U8(OEMRAM2+0x02)
#define u8EC_WDT_Reset          	ECMEM_U8(OEMRAM2+0x03)
#define u16Delay_Sys_State      	ECMEM_U16(OEMRAM2+0x04)
#define u8System_Sta_Step       	ECMEM_U8(OEMRAM2+0x06)
#define u8EC_Auto_Power_On      	ECMEM_U8(OEMRAM2+0x07)
#define u16Delay_PwrSeq         	ECMEM_U16(OEMRAM2+0x08)
#define u8CS_BAT1_Info_Step      	ECMEM_U8(OEMRAM2+0x0A)
#define u8Power_State_Timer     	ECMEM_U8(OEMRAM2+0x0B)
#define u16PSW_Timer            	ECMEM_U16(OEMRAM2+0x0C)
#define u16HWPG_Timer           	ECMEM_U16(OEMRAM2+0x0E)

#define u8PowerSeq_Flag             ECMEM_U8(OEMRAM2+0x10)
#define PCH_Power_On                BIT0    /* 1 : PCH Powr on */
#define slps3_on                	BIT1    /* 1 : On SLP_S3 Status */
#define slps5_on                	BIT2    /* 1 : On SLP_S5 Status */
#define EC_Request_S0S5             BIT3    /* 1 : EC request system do s0 to s5 */
#define Turn_Off_PCH_Power          BIT4    /* 1 : EC turn off PCH power in power off sequence */
#define First_Press_PWBut           BIT5    /* 1 : Press Power button */
#define eLPM_PWRBTN                 BIT6    /* 1 : eLPM PWRBTN wake up */
#define DS3_PWRBTN_TRIG             BIT7    /* 1 : DS3  Powr btn trigger */
#define u8System_Sta_Last       	ECMEM_U8(OEMRAM2+0x11)
#define u16EC_S0_To_S5_WDT      	ECMEM_U16(OEMRAM2+0x12)
#define u16Do_PwrSeq_Dbg        	ECMEM_U16(OEMRAM2+0x14)
#define u16Dealy_Prime_Off      	ECMEM_U16(OEMRAM2+0x16)
#define u8EC_S0_To_S5_Retry     	ECMEM_U8(OEMRAM2+0x18)
#define u8Thermistor_Val_Last   	ECMEM_U8(OEMRAM2+0x19)
#define u8EC_Wake_DS3_Flag      	ECMEM_U8(OEMRAM2+0x1A)
#define u8ESPI_Status               ECMEM_U8(OEMRAM2+0x1B)
#define VM_BOOT_DONE              	BIT0    /* 1 : BIOS boot complete */
#define VM_SUSACK_DONE            	BIT1    /* 1 : SUS_ACK communication complete */
#define VM_PLTRST_LOW             	BIT2    /* 1 : Platform reset become low */
#define u8PwrBtn_Rel_Time       	ECMEM_U8(OEMRAM2+0x1C)
#define u8Reboot_WDT_Timeout_Time	ECMEM_U8(OEMRAM2+0x1D)
#define u8Reboot_WDT_Time       	ECMEM_U8(OEMRAM2+0x1E)
#define u8TP_WAKE_STATUS           	ECMEM_U8(OEMRAM2+0x1F)

#define u8TP_WAKE_STATUS2           ECMEM_U8(OEMRAM2+0x20)
#define u8SLEEP_WAIT_FLAG			ECMEM_U8(OEMRAM2+0x21)
#ifdef SUP_VCC1_RST
	#define u16VCC1_RST_Timer			ECMEM_U16(OEMRAM2+0x22)
#endif
/* Free 0x0222 ~ 0x0227 */
#define u16BIOS_WD_TIMER			ECMEM_U16(OEMRAM2+0x28)
#define u16LOCK_PSW_TIMER			ECMEM_U16(OEMRAM2+0x2A)
/* Free 0x022C ~ 0x022F */

/* ### 0x0230 ~ 0x023F ###
 * ADC variable location
 */
#define u16Fix_Avg_ADC0         	ECMEM_U16(OEMRAM2+0x30)
#define u16Fix_Avg_ADC1         	ECMEM_U16(OEMRAM2+0x32)
#define u16Fix_Avg_ADC2         	ECMEM_U16(OEMRAM2+0x34)
#define u16Fix_Avg_ADC3         	ECMEM_U16(OEMRAM2+0x36)
#define u16Fix_Avg_ADC4         	ECMEM_U16(OEMRAM2+0x38)
#define u16Fix_Avg_ADC5         	ECMEM_U16(OEMRAM2+0x3A)
#define u16Fix_Avg_ADC6         	ECMEM_U16(OEMRAM2+0x3C)
#define u16Fix_Avg_ADC7         	ECMEM_U16(OEMRAM2+0x3E)

/* ### 0x0240 ~ 0x0263 ###
 * SMBUS Control Flag variable location
 */
/* SMBUS ch #1 control flag */
#define u8SMBus1_Flag2          	ECMEM_U8(OEMRAM2+0x40)
#define F_BAT1_Max_Error         	BIT0
#define F_BAT1_Date			    	BIT1
#define F_BAT1_Spec              	BIT2    /* Specification */
#define F_BAT1_Chem              	BIT3    /* Chemistry */
#define F_BAT1_Dev_Name          	BIT4
#define F_BAT1_CT_Label         	BIT5
#define F_BAT1_Mfg_Name          	BIT6
#define F_BAT1_SN          			BIT7

#define u8SMBus1_Flag3          	ECMEM_U8(OEMRAM2+0x41)
#define F_BAT1_Curr	            	BIT0    /* Current */
#define F_BAT1_Volt		        	BIT1    /* Voltage */
#define F_BAT1_Temp	            	BIT2    /* Termperature */
#define F_BAT1_Status	        	BIT3
#define F_BAT1_Chg_Curr		    	BIT4
#define F_BAT1_Chg_Volt		    	BIT5
#define F_BAT1_Dsg_Cap		    	BIT6
#define F_BAT1_Dsg_Volt		    	BIT7

#define u8SMBus1_Flag4          	ECMEM_U8(OEMRAM2+0x42)
#define F_BAT1_Full_Cap          	BIT0
#define F_BAT1_RSOC	            	BIT1
#define F_BAT1_Rem_Cap	        	BIT2    /* Remaining Capacity */
#define F_BAT1_Cycle_Count	    	BIT3
#define F_BAT1_Cell1_Volt	    	BIT4
#define F_BAT1_Cell2_Volt	    	BIT5
#define F_BAT1_Cell3_Volt	    	BIT6
#define F_BAT1_Cell4_Volt	    	BIT7

#define u8SMBus1_Flag5          	ECMEM_U8(OEMRAM2+0x43)
#define F_I2C_Test0             	BIT0
#define F_I2C_Test1             	BIT1
#define F_I2C_Test2             	BIT2
#define F_I2C_Test3	            	BIT3
#define F_I2C_Test4             	BIT4
#define F_I2C_Test5             	BIT5
#define F_I2C_Test6             	BIT6
#define F_I2C_Test7	            	BIT7

#ifdef ISL9241
	#define u8SMBus1_Flag6          ECMEM_U8(OEMRAM2+0x44)
	#define F_Set_Input_Curr        BIT0
	#define F_Set_Chg_Volt          BIT1
	#define F_Set_Chg_Curr	        BIT2
	//#define F_Set_Prochot_Dbc       BIT3
	//#define F_Set_Prochot_Dur       BIT4
	#define F_Set_Opt0              BIT4
	#define F_Set_Opt2              BIT5
	#define F_Set_Opt1              BIT6

	#define u8SMBus1_Flag7          ECMEM_U8(OEMRAM2+0x45)
	#define F_Set_AC_Prochot        BIT0
	#define F_Set_DC_Prochot        BIT1
	#define F_Set_Opt3              BIT2
	#define F_Set_Opt4              BIT3
	#define F_Set_Opt7              BIT4
	#define F_Set_ACok              BIT5
	#define F_Set_Min_Sys_Volt      BIT6

	#define u8SMBus1_Flag8          ECMEM_U8(OEMRAM2+0x46)
	#define F_Get_Input_Curr		BIT0
	#define F_Get_Chg_Volt         	BIT1
	#define F_Get_Chg_Curr			BIT2
	//#define F_Get_Prochot_Dbc       BIT3
	//#define F_Get_Prochot_Dur       BIT4
	#define F_Get_Opt0              BIT4
	#define F_Get_Opt2              BIT5
	#define F_Get_Opt1              BIT6


	#define u8SMBus1_Flag9			ECMEM_U8(OEMRAM2+0x47)
	#define F_Get_AC_Prochot        BIT0
	#define F_Get_DC_Prochot        BIT1
	#define F_Get_Opt3              BIT2
	#define F_Get_Opt4              BIT3
	#define F_Get_Opt7              BIT4
	#define F_Get_ACok              BIT5
	#define F_Get_Min_Sys_Volt      BIT6
#endif

#ifdef ISL9238
	#define u8SMBus1_Flag6          ECMEM_U8(OEMRAM2+0x44)
	#define F_Set_Input_Curr        BIT0
	#define F_Set_Chg_Volt          BIT1
	#define F_Set_Chg_Curr	        BIT2
	//#define F_Set_Prochot_Dbc       BIT3
	//#define F_Set_Prochot_Dur       BIT4
	#define F_Set_Opt0              BIT4
	#define F_Set_Opt2              BIT5
	#define F_Set_Opt1              BIT6

	#define u8SMBus1_Flag7          ECMEM_U8(OEMRAM2+0x45)
	#define F_Set_AC_Prochot        BIT0
	#define F_Set_DC_Prochot        BIT1
	#define F_Set_Opt3              BIT2
	#define F_Set_Opt4              BIT3
	#define F_Set_Opt7              BIT4
	#define F_Set_ACok              BIT5
	#define F_Set_Min_Sys_Volt      BIT6

	#define u8SMBus1_Flag8          ECMEM_U8(OEMRAM2+0x46)
	#define F_Get_Input_Curr		BIT0
	#define F_Get_Chg_Volt         	BIT1
	#define F_Get_Chg_Curr			BIT2
	//#define F_Get_Prochot_Dbc       BIT3
	//#define F_Get_Prochot_Dur       BIT4
	#define F_Get_Opt0              BIT4
	#define F_Get_Opt2              BIT5
	#define F_Get_Opt1              BIT6


	#define u8SMBus1_Flag9			ECMEM_U8(OEMRAM2+0x47)
	#define F_Get_AC_Prochot        BIT0
	#define F_Get_DC_Prochot        BIT1
	#define F_Get_Opt3              BIT2
	#define F_Get_Opt4              BIT3
	#define F_Get_Opt7              BIT4
	#define F_Get_ACok              BIT5
	#define F_Get_Min_Sys_Volt      BIT6
#endif

#ifdef BQ25728
	#define u8SMBus1_Flag6          	ECMEM_U8(OEMRAM2+0x44)
	#define F_Set_Input_Curr        	BIT0
	#define F_Set_Chg_Volt          	BIT1
	#define F_Set_Chg_Curr	        	BIT2
	#define F_Set_Charge_OP0			BIT3
	#define F_Set_Charge_OP1			BIT4
	#define F_Set_Charge_OP2        	BIT5
	#define F_Set_Charge_OP3        	BIT6
	#define F_Set_Charge_OP4        	BIT7

	#define u8SMBus1_Flag7				ECMEM_U8(OEMRAM2+0x45)
	#define F_Set_Prochot_OP0       	BIT0
	#define F_Set_Prochot_OP1       	BIT1
	#define F_Set_Min_Sys_Volt			BIT2
	#define F_Set_Prochot_STA			BIT3
	#define F_Set_Charger_STA			BIT4
	#define F_Set_Input_Curr_H			BIT5
	#define F_Set_Input_Volt			BIT6

	#define u8SMBus1_Flag8          	ECMEM_U8(OEMRAM2+0x46)
	#define F_Get_Input_Curr            BIT0
	#define F_Get_Chg_Volt              BIT1
	#define F_Get_Chg_Curr              BIT2
	#define F_Get_Charge_OP0        	BIT3
	#define F_Get_Charge_OP1        	BIT4
	#define F_Get_Charge_OP2        	BIT5
	#define F_Get_Charge_OP3        	BIT6
	#define F_Get_Charge_OP4        	BIT7

	#define u8SMBus1_Flag9          	ECMEM_U8(OEMRAM2+0x47)
	#define F_Get_Prochot_OP0       	BIT0
	#define F_Get_Prochot_OP1       	BIT1
	#define F_Get_Min_Sys_Volt			BIT2
	#define F_Get_Prochot_STA			BIT3
	#define F_Get_Charger_STA			BIT4
	#define F_Get_Input_Curr_H			BIT5
	#define F_Get_Input_Volt			BIT6

#endif

#ifdef ISL95522
	#define u8SMBus1_Flag6          	ECMEM_U8(OEMRAM2+0x44)
	#define F_Set_Input_Curr        	BIT0
	#define F_Set_Chg_Volt          	BIT1
	#define F_Set_Chg_Curr	        	BIT2
	#define F_Set_Prochot_Dbc       	BIT3
	#define F_Set_Prochot_Dur       	BIT4
	#define F_Set_Opt2              	BIT5
	#define F_Set_Opt1              	BIT6
	#define F_Set_AC_LIM2        		BIT7

	#define u8SMBus1_Flag7          	ECMEM_U8(OEMRAM2+0x45)
	#define F_Set_AC_Prochot        	BIT0
	#define F_Set_DC_Prochot        	BIT1

	#define u8SMBus1_Flag8          	ECMEM_U8(OEMRAM2+0x46)
	#define F_Get_Input_Curr            BIT0
	#define F_Get_Chg_Volt              BIT1
	#define F_Get_Chg_Curr              BIT2
	#define F_Get_Prochot_Dbc       	BIT3
	#define F_Get_Prochot_Dur       	BIT4
	#define F_Get_Opt2              	BIT5
	#define F_Get_Opt1              	BIT6

	#define u8SMBus1_Flag9          	ECMEM_U8(OEMRAM2+0x47)
	#define F_Get_AC_Prochot        	BIT0
	#define F_Get_DC_Prochot        	BIT1
#endif

#ifdef BQ24800
	#define u8SMBus1_Flag6          	ECMEM_U8(OEMRAM2+0x44)
	#define F_Set_Input_Curr        	BIT0
	#define F_Set_Chg_Volt          	BIT1
	#define F_Set_Chg_Curr	        	BIT2

	#define F_Set_Charge_OT0			BIT3
	#define F_Set_Charge_OT1			BIT4
	#define F_Set_Charge_OT2        	BIT5
	#define F_Set_Charge_OT3        	BIT6

	#define u8SMBus1_Flag7				ECMEM_U8(OEMRAM2+0x45)
	#define F_Set_Prochot_OP0       	BIT0
	#define F_Set_Prochot_OP1       	BIT1
	#define F_Set_Min_Sys_Volt			BIT2

	#define u8SMBus1_Flag8          	ECMEM_U8(OEMRAM2+0x46)
	#define F_Get_Input_Curr            BIT0
	#define F_Get_Chg_Volt              BIT1
	#define F_Get_Chg_Curr              BIT2
	#define F_Get_Charge_OT0        	BIT3
	#define F_Get_Charge_OT1        	BIT4
	#define F_Get_Charge_OT2        	BIT5
	#define F_Get_Charge_OT3        	BIT6

	#define u8SMBus1_Flag9          	ECMEM_U8(OEMRAM2+0x47)
	#define F_Get_Prochot_OP0       	BIT0
	#define F_Get_Prochot_OP1       	BIT1
	#define F_Get_Min_Sys_Volt			BIT2
#endif

/* SMBUS ch #2 control flag */
#define u8SMBus2_Flag1          	ECMEM_U8(OEMRAM2+0x48)
#define F_Poll_CPU					BIT0
#define F_Poll_Thermal_IC1			BIT1
//#define							BIT2
//#define							BIT3
#define F_Poll_GSensor_X        	BIT4
#define F_Poll_GSensor_Y        	BIT5
#define F_Poll_GSensor_Z        	BIT6
#define F_Poll_GSensor_Int      	BIT7

#define u8SMBus2_Flag2          	ECMEM_U8(OEMRAM2+0x49)
#define F_Poll_Thermal_IC2      	BIT7

#define u8SMBus2_Flag3          	ECMEM_U8(OEMRAM2+0x4A)

#define u8SMBus2_Flag4          	ECMEM_U8(OEMRAM2+0x4B)

/* SMBUS ch #3 control flag */
#define u8SMBus3_Flag1              ECMEM_U8(OEMRAM2+0x4C)
#define F_Poll_NCT7719_Local		BIT0
#define F_Poll_NCT7719_Remote1		BIT1
#define F_Poll_NCT7719_Remote1_L	BIT2
#define F_Poll_NCT7719_Remote2		BIT3
#define F_Poll_NCT7719_Remote2_L	BIT4
#define F_Poll_G788_Remote			BIT5
#define F_Poll_G788_Remote_L		BIT6
#define F_Poll_GPU					BIT7	/* For GPU temprature */

#define u8SMBus3_Flag2           	ECMEM_U8(OEMRAM2+0x4D)
#define F_ANX74XX_OP1       		BIT0
#define F_ANX74XX_OP2       		BIT1
#define F_ANX74XX_OP3       		BIT2
#define F_ANX74XX_WR1       		BIT4
#define F_ANX74XX_WR2       		BIT5
#define F_ANX74XX_WR3       		BIT6


#define u8SMBus3_Flag3           	ECMEM_U8(OEMRAM2+0x4E)
#define F_ANX74XX_RD1				BIT0
#define F_ANX74XX_RD2				BIT1
#define F_ANX74XX_RD3				BIT2

//#define u8SMBus3_Flag4			ECMEM_U8(OEMRAM2+0x4F)

/* SMBUS ch #4 control flag */
//#define u8SMBus4_Flag1			ECMEM_U8(OEMRAM2+0x50)
//#define u8SMBus4_Flag2			ECMEM_U8(OEMRAM2+0x51)
//#define u8SMBus4_Flag3			ECMEM_U8(OEMRAM2+0x52)
//#define u8SMBus4_Flag4			ECMEM_U8(OEMRAM2+0x53)

/* SMBUS ch #5 control flag */
//#define u8SMBus5_Flag1			ECMEM_U8(OEMRAM2+0x54)
//#define u8SMBus5_Flag2			ECMEM_U8(OEMRAM2+0x55)
//#define u8SMBus5_Flag3			ECMEM_U8(OEMRAM2+0x56)
//#define u8SMBus5_Flag4			ECMEM_U8(OEMRAM2+0x57)

/* SMBUS ch #6 control flag */
//#define u8SMBus6_Flag1			ECMEM_U8(OEMRAM2+0x58)
//#define u8SMBus6_Flag2			ECMEM_U8(OEMRAM2+0x59)
//#define u8SMBus6_Flag3			ECMEM_U8(OEMRAM2+0x5A)
//#define u8SMBus6_Flag4			ECMEM_U8(OEMRAM2+0x5B)

/* SMBUS ch #7 control flag */
//#define u8SMBus7_Flag1			ECMEM_U8(OEMRAM2+0x5C)
//#define u8SMBus7_Flag2			ECMEM_U8(OEMRAM2+0x5D)
//#define u8SMBus7_Flag3			ECMEM_U8(OEMRAM2+0x5E)
//#define u8SMBus7_Flag4			ECMEM_U8(OEMRAM2+0x5F)

/* SMBUS ch #8 control flag */
//#define u8SMBus8_Flag1			ECMEM_U8(OEMRAM2+0x60)
//#define u8SMBus8_Flag2			ECMEM_U8(OEMRAM2+0x61)
//#define u8SMBus8_Flag3			ECMEM_U8(OEMRAM2+0x62)
//#define u8SMBus8_Flag4			ECMEM_U8(OEMRAM2+0x63)

#define uIVectIdx					ECMEM_U8(OEMRAM2+0x4F)

typedef struct _IVT_DBG
{
	UINT8 u8Data_Buf[16];			/* 0x0250~0x025F - Interrupt Vector Debug  */
} U_IVT_DBG;
#define uIVT_DBG					(*((U_IVT_DBG *)(OEMRAM2+0x50)))
#define uIVectDbg					uIVT_DBG.u8Data_Buf

/* Free 0x0260 ~ 0x0263 */

/* ### 0x0264 ~ 0x0277 ###
 * Keyboard Controller variable location
 */
#define uControl_Flag               ECMEM_U8(OEMRAM2+0x64)
#define CTRLB_RALT                	BIT0	/* 1: */
#define RALT_7_Make               	BIT1	/* 1: */
#define RALT_8_Make               	BIT2	/* 1: */
#define RALT_BZ_En                	BIT4	/* 1: */
#define US_KB_Support_BR          	BIT7	/* 1: */
#define u8FACTORY_MODE      	  	ECMEM_U8(OEMRAM2+0x65)
#define FnKeyScanCode               BIT0    /* 1: enable test 0: disable test */
#define FACTORY_FAN_CLEAN			BIT1	/* 1: enable test 0: disable test*/
#define u8Hotkey_Delay_Time 		ECMEM_U8(OEMRAM2+0x66)
#define u8Disable_ME_Hotkey         ECMEM_U8(OEMRAM2+0x67)
#define DME_Hotkey1                 BIT0	/* 1: */
#define DME_Hotkey2                 BIT1	/* 1: */
#define DME_Hotkey3                 BIT2	/* 1: */
#define u8BSOD_Hotkey               ECMEM_U8(OEMRAM2+0x68)
#define BSOD_Hotkey1          	    BIT0    /* 1: */
#define BSOD_Hotkey2                BIT1	/* 1: */
#define BSOD_Hotkey3                BIT2	/* 1: */
#define BSOD_Hotkey4                BIT3	/* 1: */
#define u8BIOS_Menu_HotKey			ECMEM_U8(OEMRAM2+0x69)
#define	u8CrisisKey_Status_Step		ECMEM_U8(OEMRAM2+0x6A)
#define	u8KB_S3_On_Time				ECMEM_U8(OEMRAM2+0x6B)
#define	u8KB_Wake_entry				ECMEM_U8(OEMRAM2+0x6C)
/* Free 0x026D ~ 0x026F */

#define u8TPD_Vendor			    ECMEM_U8(OEMRAM2+0x70)
#define u8TPD_Mode              	ECMEM_U8(OEMRAM2+0x71)
#define F_TP_Enable       			0x00
#define F_TP_Disable      			0x01
//#define F_TP_AutoDisable  		0x02
#define u8Notify_OGH_Delay_Time		ECMEM_U8(OEMRAM2+0x72)
#define u8Touchpad_Mode_Last    	ECMEM_U8(OEMRAM2+0x73)
#define u8Sys_Ctrl_Key				ECMEM_U8(OEMRAM2+0x74)
#define RALT_MAKE					BIT0	/* 1: */
#define LALT_MAKE					BIT1	/* 1: */
#define RCTL_MAKE					BIT2	/* 1: */
#define LCTL_MAKE					BIT3	/* 1: */
#define RSHIFT_MAKE					BIT4	/* 1: */
#define LSHIFT_MAKE					BIT5	/* 1: */
#define u8Fn_P_Timer				ECMEM_U8(OEMRAM2+0x75)
/* Free 0x0276 ~ 0x0277 */

/* ### 0x0278 ~ 0x0297 ###
 * Thermal Temperature Variable Location
 */
#define u8CPU_8S_Temp           	ECMEM_U8(OEMRAM2+0x78)
#define u8Core2_Avg_Temp        	ECMEM_U8(OEMRAM2+0x79)
#define u8CPU_Temp_Last		    	ECMEM_U8(OEMRAM2+0x7A)
#define u8GPU_Avg_Temp          	ECMEM_U8(OEMRAM2+0x7B)
#define u8GPU_Rtl_Temp             	ECMEM_U8(OEMRAM2+0x7C)
#define	u8GPU_Offset_Temp			ECMEM_U8(OEMRAM2+0x7D)
#define u8Fan2_Sensor_Temp      	ECMEM_U8(OEMRAM2+0x7E)
/* Free 0x027F ~ 0x0282 */
#define u8Fan1_Sensor_Temp         	ECMEM_U8(OEMRAM2+0x83)
#define u8Fan_Init_Value        	ECMEM_U8(OEMRAM2+0x84)
#define u8Fan1_Value         		ECMEM_U8(OEMRAM2+0x85)
#define u8Fan_Max_Value         	ECMEM_U8(OEMRAM2+0x86)
#define u8Fan_Min_Value         	ECMEM_U8(OEMRAM2+0x87)
#define u8Fan2_Value         		ECMEM_U8(OEMRAM2+0x88)
#define	u8Thm_Dx_Threshold_H		ECMEM_U8(OEMRAM2+0x89)
#define	u8Thm_Dx_Threshold_L		ECMEM_U8(OEMRAM2+0x8A)
#define u8GPU_Dx_Status        		ECMEM_U8(OEMRAM2+0x8B)
#define	u8Thermistor_Temp_HiLimit	ECMEM_U8(OEMRAM2+0x8C)
#define	u8Thermistor_Temp_LoLimit	ECMEM_U8(OEMRAM2+0x8D)
#define	u8Local_Hot_Temp			ECMEM_U8(OEMRAM2+0x8E)
#define	u8Local_Prochot_Temp 		ECMEM_U8(OEMRAM2+0x8F)

#define u8GPU_Event	    			ECMEM_U8(OEMRAM2+0x90)
#define need_send_Q46       		BIT2  	/* 1: */
#define hp_ogh_gpu_dx				BIT4	/* 1: HP OGH write GPU DX to EC */

#define u8FanLockTripTemp			ECMEM_U8(OEMRAM2+0x91)	/*For TMS6 FanLock*/
/* Free 0x0292 ~ 0x0297 */


/* ### 0x0298 ~ 0x02B7 ###
 * ACPI-EC Notify Variable Location
 */
typedef struct _SCI_EVT_BUF
{
	UINT8   PD_SCI_Event_In_Index;      /* 0x298 */
	UINT8   PD_SCI_Event_Out_Index;     /* 0x299 */
	UINT8   SCI_Event_In_Index;         /* 0x29A */
	UINT8   SCI_Event_Out_Index;        /* 0x29B */
	UINT8   SCI_Event;                  /* 0x29C */
	UINT8   SCI_Event_Buffer[9];        /* 0x29D-0x2A5 */
	UINT8   PD_SCI_Event_Buffer[8];     /* 0x2A6-0x2AD */
} U_SCI_EVT_BUF;
#define uEC_QEvent              	(*((U_SCI_EVT_BUF *)(OEMRAM2+0x98)))
/* uEC_QEvent from 0x298-0x2AD */
#if (EC_QEVENT_DEBUG)
	#define u8QEvent_Debug     			ECMEM_U8(OEMRAM2+0xAE)
#endif
/* Free 0x02AF */

#define	u16AutoMode_OnTimer			ECMEM_U16(OEMRAM2+0xB0)
#define	u16AutoMode_OffTimer		ECMEM_U16(OEMRAM2+0xB2)
#define	u8AutoMode_Run				ECMEM_U8(OEMRAM2+0xB4)
#define u8AutoMode_Status			ECMEM_U8(OEMRAM2+0xB5)
#define lid_auto_state				BIT0	/* 1: */
#define acdc_auto_state				BIT1	/* 1: */
#define u8BOOT_Debug				ECMEM_U8(OEMRAM2+0xB6)
#define b0SLP_S3_Issue				BIT0
#define u8APU_FW18_WDT				ECMEM_U8(OEMRAM2+0xB7)

/* ### 0x02B8 ~ 0x02FF ###
 * Smart Battery Charger Register Variable
 */
#define u16SBC_Input_Current    	ECMEM_U16(OEMRAM2+0xB8)		/* 0x3F */
#define u16SBC_Charge_Current   	ECMEM_U16(OEMRAM2+0xBA)		/* 0x14 */
#define u16SBC_Charge_Voltage   	ECMEM_U16(OEMRAM2+0xBC)		/* 0x15 */
#define u16SBC_Chg_Curr_Last    	ECMEM_U16(OEMRAM2+0xBE)

#ifdef ISL9241
	/* Free 0x02C0 ~ 0x02C3 */
	#define u16SBC_Control0         ECMEM_U16(OEMRAM2+0xC4)		/* 0x39 */
	/* Free 0x02C6 ~ 0x02C7 */
	#define u16SBC_Control1         ECMEM_U16(OEMRAM2+0xC8)		/* 0x3C */
	#define u16SBC_Control2         ECMEM_U16(OEMRAM2+0xCA)     /* 0x3D */
	#define u16SBC_Min_Chg_Volt  	ECMEM_U16(OEMRAM2+0xCC)		/* 0x3E */
	#define u16SBC_AC_Prochot       ECMEM_U16(OEMRAM2+0xCE)     /* 0x47 */
	#define u16SBC_DC_Prochot       ECMEM_U16(OEMRAM2+0xD0)		/* 0x48 */
	#define u16SBC_Control3         ECMEM_U16(OEMRAM2+0xD2)		/* 0x4C */
	#define u16SBC_Control4         ECMEM_U16(OEMRAM2+0xD4)     /* 0x4E */
	#define u16SBC_Control7  		ECMEM_U16(OEMRAM2+0xD6)		/* 0x38 */
	#define u16SBC_ACOK       		ECMEM_U16(OEMRAM2+0xD8)     /* 0x40 */
	/* Free 0x02DA ~ 0x02DF */
#endif

#ifdef ISL9238
	/* Free 0x02C0 ~ 0x02C3 */
	#define u16SBC_Control0         ECMEM_U16(OEMRAM2+0xC4)		/* 0x39 */
	#define u16SBC_Info_Reg  		ECMEM_U16(OEMRAM2+0xC6)		/* 0x3A */
	#define u16SBC_Control1         ECMEM_U16(OEMRAM2+0xC8)		/* 0x3C */
	#define u16SBC_Control2         ECMEM_U16(OEMRAM2+0xCA)     /* 0x3D */
	#define u16SBC_Min_Chg_Volt  	ECMEM_U16(OEMRAM2+0xCC)		/* 0x3E */
	#define u16SBC_AC_Prochot       ECMEM_U16(OEMRAM2+0xCE)     /* 0x47 */
	#define u16SBC_DC_Prochot       ECMEM_U16(OEMRAM2+0xD0)		/* 0x48 */
	#define u16SBC_Control3         ECMEM_U16(OEMRAM2+0xD2)		/* 0x4C */
	#define u16SBC_Control4         ECMEM_U16(OEMRAM2+0xD4)     /* 0x4E */
	#define u16SBC_Control7  		ECMEM_U16(OEMRAM2+0xD6)		/* 0x38 */
	#define u16SBC_ACOK       		ECMEM_U16(OEMRAM2+0xD8)     /* 0x40 */
	/* Free 0x02DA ~ 0x02DF */
#endif

#ifdef BQ25728
	#define u16SBC_CHG_OPTION0      ECMEM_U16(OEMRAM2+0xC0)		/* 0x12 */
	#define u16SBC_CHG_OPTION1      ECMEM_U16(OEMRAM2+0xC2)		/* 0x30 */
	#define u16SBC_CHG_OPTION2      ECMEM_U16(OEMRAM2+0xC4)		/* 0x31 */
	#define u16SBC_CHG_OPTION3      ECMEM_U16(OEMRAM2+0xC6)		/* 0x32 */
	#define u16SBC_CHG_OPTION4      ECMEM_U16(OEMRAM2+0xC8)		/* 0x36 */
	#define u16SBC_PHOT_STATUS      ECMEM_U16(OEMRAM2+0xCA)		/* 0x21 */
	/* Free 0x02CC ~ 0x02CF */
	#define u16SBC_PHOT_OPTION0     ECMEM_U16(OEMRAM2+0xD0)		/* 0x33 */
	#define u16SBC_PHOT_OPTION1     ECMEM_U16(OEMRAM2+0xD2)		/* 0x34 */
	#define u16SBC_MIN_SYS_VOLT     ECMEM_U16(OEMRAM2+0xD4)		/* 0x3E */
	#define u16SBC_CHG_STA     		ECMEM_U16(OEMRAM2+0xD6)		/* 0x20 */
	#define u16SBC_INPUT_VOLT     	ECMEM_U16(OEMRAM2+0xD8)		/* 0x3D */
	/* Free 0x02DA ~ 0x02DF */
#endif

#ifdef ISL95522
	#define u16SBC_T1               ECMEM_U16(OEMRAM2+0xC0)
	#define u16SBC_T2               ECMEM_U16(OEMRAM2+0xC2)
	#define u16SBC_Prochot_Dbc      ECMEM_U16(OEMRAM2+0xC4)
	#define u16SBC_Prochot_Dur      ECMEM_U16(OEMRAM2+0xC6)
	#define u16SBC_Control2         ECMEM_U16(OEMRAM2+0xC8)
	#define u16SBC_Control1         ECMEM_U16(OEMRAM2+0xCA)
	#define u16SBC_Min_Chg_Voltage  ECMEM_U16(OEMRAM2+0xCC)
	#define u16SBC_AC_Prochot       ECMEM_U16(OEMRAM2+0xCE)
	#define u16SBC_DC_Prochot       ECMEM_U16(OEMRAM2+0xD0)
	/* Free 0x02D2 ~ 0x02DF */
#endif

#ifdef BQ24800
	#define u16SBC_CHG_OPTION0      ECMEM_U16(OEMRAM2+0xC0)		/* 0x12 */
	#define u16SBC_CHG_OPTION1      ECMEM_U16(OEMRAM2+0xC2)		/* 0x3B */
	#define u16SBC_CHG_OPTION2      ECMEM_U16(OEMRAM2+0xC4)		/* 0x38 */
	#define u16SBC_CHG_OPTION3      ECMEM_U16(OEMRAM2+0xC6)		/* 0x37 */
	#define u16SBC_PHOT_OPTION0     ECMEM_U16(OEMRAM2+0xC8)		/* 0x3C */
	#define u16SBC_PHOT_OPTION1     ECMEM_U16(OEMRAM2+0xCA)		/* 0x3D */
	#define u16SBC_DISCHG_I         ECMEM_U16(OEMRAM2+0xCC)		/* 0x39 */
	#define u16SBC_MIN_SYS_VOLT     ECMEM_U16(OEMRAM2+0xCE)		/* 0x3E */
	/* Free 0x02D0 ~ 0x02DF */
#endif

#define u16SBC_R_Input_Current      ECMEM_U16(OEMRAM2+0xE0)		/* 0x3F */
#define u16SBC_R_Charge_Current     ECMEM_U16(OEMRAM2+0xE2)		/* 0x14 */
#define u16SBC_R_Charge_Voltage     ECMEM_U16(OEMRAM2+0xE4)		/* 0x15 */

#ifdef ISL9241
	#define u16SBC_R_Control0		ECMEM_U16(OEMRAM2+0xE6)
	#define u16SBC_R_Control1		ECMEM_U16(OEMRAM2+0xE8)
	#define u16SBC_R_Control2		ECMEM_U16(OEMRAM2+0xEA)
	#define u16SBC_R_Min_Chg_Volt	ECMEM_U16(OEMRAM2+0xEC)
	#define u16SBC_R_AC_Prochot		ECMEM_U16(OEMRAM2+0xEE)
	#define u16SBC_R_DC_Prochot		ECMEM_U16(OEMRAM2+0xF0)
	#define u16SBC_R_Control3		ECMEM_U16(OEMRAM2+0xF2)		/* 0x4C */
	#define u16SBC_R_Control4		ECMEM_U16(OEMRAM2+0xF4)     /* 0x4E */
	/* Free 0x02F6 ~ 0x02F7 */
	#define u16SBC_R_Control7		ECMEM_U16(OEMRAM2+0xF8)		/* 0x38 */
	#define u16SBC_R_ACOK			ECMEM_U16(OEMRAM2+0xFA)     /* 0x40 */
	/* Free 0x02FC ~ 0x02FF */
#endif

#ifdef ISL9238
	#define u16SBC_R_Control0		ECMEM_U16(OEMRAM2+0xE6)
	#define u16SBC_R_Control1		ECMEM_U16(OEMRAM2+0xE8)
	#define u16SBC_R_Control2		ECMEM_U16(OEMRAM2+0xEA)
	#define u16SBC_R_Min_Chg_Volt	ECMEM_U16(OEMRAM2+0xEC)
	#define u16SBC_R_AC_Prochot		ECMEM_U16(OEMRAM2+0xEE)
	#define u16SBC_R_DC_Prochot		ECMEM_U16(OEMRAM2+0xF0)
	#define u16SBC_R_Control3		ECMEM_U16(OEMRAM2+0xF2)		/* 0x4C */
	#define u16SBC_R_Control4		ECMEM_U16(OEMRAM2+0xF4)     /* 0x4E */
	/* Free 0x02F6 ~ 0x02F7 */
	#define u16SBC_R_Control7		ECMEM_U16(OEMRAM2+0xF8)		/* 0x38 */
	#define u16SBC_R_ACOK			ECMEM_U16(OEMRAM2+0xFA)     /* 0x40 */
	/* Free 0x02FC ~ 0x02FF */
#endif

#ifdef BQ25728
	#define u16SBC_R_CHG_OPTION0	ECMEM_U16(OEMRAM2+0xE6)		/* 0x12 */
	#define u16SBC_R_CHG_OPTION1	ECMEM_U16(OEMRAM2+0xE8)		/* 0x30 */
	#define u16SBC_R_CHG_OPTION2	ECMEM_U16(OEMRAM2+0xEA)		/* 0x31 */
	#define u16SBC_R_CHG_OPTION3	ECMEM_U16(OEMRAM2+0xEC)		/* 0x32 */
	#define u16SBC_R_CHG_OPTION4	ECMEM_U16(OEMRAM2+0xEE)		/* 0x36 */
	#define u16SBC_R_PHOT_STATUS	ECMEM_U16(OEMRAM2+0xF0)		/* 0x21 */
	#define u16SBC_R_PHOT_OPTION0	ECMEM_U16(OEMRAM2+0xF2)		/* 0x33 */
	#define u16SBC_R_PHOT_OPTION1	ECMEM_U16(OEMRAM2+0xF4)		/* 0x34 */
	#define u16SBC_R_MIN_SYS_VOLT	ECMEM_U16(OEMRAM2+0xF6)		/* 0x3E */
	#define u16SBC_R_CHG_STA		ECMEM_U16(OEMRAM2+0xF8)		/* 0x20 */
	#define u16SBC_R_INPUT_VOLT		ECMEM_U16(OEMRAM2+0xFA)		/* 0x3D */
	/* Free 0x02FC ~ 0x02FF */
#endif

#ifdef ISL95522
	#define u16SBC_R_T1				ECMEM_U16(OEMRAM2+0xE6)
	#define u16SBC_R_T2				ECMEM_U16(OEMRAM2+0xE8)
	#define u16SBC_R_Prochot_Dbc	ECMEM_U16(OEMRAM2+0xEA)
	#define u16SBC_R_Prochot_Dur	ECMEM_U16(OEMRAM2+0xEC)
	#define u16SBC_R_Control2		ECMEM_U16(OEMRAM2+0xEE)
	#define u16SBC_R_Control1		ECMEM_U16(OEMRAM2+0xF0)
	#define u15SBC_R_Min_Chg_Voltage	ECMEM_U16(OEMRAM2+0xF2)
	#define u16SBC_R_AC_Prochot		ECMEM_U16(OEMRAM2+0xF4)
	#define u16SBC_R_DC_Prochot		ECMEM_U16(OEMRAM2+0xF6)
	/* Free 0x02F8 ~ 0x02FF */
#endif
#ifdef BQ24800
	#define u16SBC_R_CHG_OPTION0	ECMEM_U16(OEMRAM2+0xE6)		/* 0x12 */
	#define u16SBC_R_CHG_OPTION1	ECMEM_U16(OEMRAM2+0xE8)		/* 0x3B */
	#define u16SBC_R_CHG_OPTION2	ECMEM_U16(OEMRAM2+0xEA)		/* 0x38 */
	#define u16SBC_R_CHG_OPTION3	ECMEM_U16(OEMRAM2+0xEC)		/* 0x37 */
	#define u16SBC_R_PHOT_OPTION0	ECMEM_U16(OEMRAM2+0xEE)		/* 0x3C */
	#define u16SBC_R_PHOT_OPTION1	ECMEM_U16(OEMRAM2+0xF0)		/* 0x3D */
	#define u16SBC_R_DISCHG_I		ECMEM_U16(OEMRAM2+0xF2)		/* 0x39 */
	#define u16SBC_R_MIN_SYS_VOLT	ECMEM_U16(OEMRAM2+0xF4)		/* 0x3E */
	#define u16SBC_R_DC_PHOT_STA	ECMEM_U16(OEMRAM2+0xF6)
	/* Free 0x02F8 ~ 0x02FF */
#endif

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 3 (0008:0300 ~ 0008:03FF ACPI EC-RAM)                             */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
typedef struct _ACPI_EC_SMBUS
{
	UINT8   SMB_PRTC;               /* 0x00 - ACPI EC SMBUS Protocol register */
	UINT8   SMB_STS;                /* 0x01 - ACPI EC SMBUS Status register */
	UINT8   SMB_ADDR;               /* 0x02 - ACPI EC SMBUS Address register */
	UINT8   SMB_CMD;                /* 0x03 - ACPI EC SMBUS Command register */
	UINT8   SMB_DATA[32];           /* 0x23:0x04 - ACPI EC SMBUS Data register array (32 bytes) */
	UINT8   SMB_BCNT;               /* 0x24 - ACPI EC SMBUS Block Count register */
	UINT8   SMB_ALRA;               /* 0x25 - ACPI EC SMBUS Alarm Address register */
	UINT8   SMB_ALRD[2];            /* 0x27:0x26 - ACPI EC SMBUS Alarm Data register */
	UINT8   SMB_Channel;			/* 0x28 - ACPI EC SMBUS Access Channel */
} U_ACPI_EC_SMBUS;
#define uACPI_EC_SMBus          	(*((U_ACPI_EC_SMBUS *)(ECRAM+0x00)))
/* ECRAM for ACPI EC SMBus interface*/

#if (PLATFORM_ID == AMD_PLATFORM)
	#define u8WMI_NV_SPL			ECMEM_U8(ECRAM+0x29)	/* for NV DBDC/BIOS modify PL1 via WMI */
	#define u8WMI_NV_sPPT			ECMEM_U8(ECRAM+0x2A)	/* for NV DBDC/BIOS modify PL1 via WMI */
	#define u8WMI_NV_fPPT			ECMEM_U8(ECRAM+0x2B)	/* for NV DBDC/BIOS modify PL4 via WMI */
#else
	#define u8WMI_NV_PL1			ECMEM_U8(ECRAM+0x29)	/* for NV DBDC/BIOS modify PL1 via WMI */
	#define u8WMI_NV_PL2			ECMEM_U8(ECRAM+0x2A)	/* for NV DBDC/BIOS modify PL1 via WMI */
	#define u8WMI_NV_PL4			ECMEM_U8(ECRAM+0x2B)	/* for NV DBDC/BIOS modify PL4 via WMI */
#endif
#define u8SET_FAN1_PERCENT       	ECMEM_U8(ECRAM+0x2C)  	/* Set Fan #1 RPM percentage */
#define u8SET_FAN2_PERCENT       	ECMEM_U8(ECRAM+0x2D)  	/* Set Fan #2 RPM percentage */
#define u8GET_FAN1_PERCENT   		ECMEM_U8(ECRAM+0x2E)  	/* Get Fan #1 RPM percentage */
#define u8GET_FAN2_PERCENT   		ECMEM_U8(ECRAM+0x2F)  	/* Get Fan #2 RPM percentage */

#define u16BAT_TRIP_POINT_Lo      	ECMEM_U8(ECRAM+0x30) 	/* Battery Trip Point */
#define u16BAT_TRIP_POINT_Hi      	ECMEM_U8(ECRAM+0x31) 	/* Battery Trip Point */
#define u16BAT1_CYCLE     			ECMEM_U16(ECRAM+0x32) 	/* Battery cycle count */
#define u8SET_FAN1_PWM				ECMEM_U8(ECRAM+0x34)	/* Set Fan #1 PWM */
#define u8SET_FAN2_PWM				ECMEM_U8(ECRAM+0x35)  	/* Set Fan #2 PWM */
#define u8FAN_CTRL_OWNER			ECMEM_U8(ECRAM+0x36)	/* Fan contol mode */
#if (PLATFORM_ID == AMD_PLATFORM)
	#define u8WMI_OGH_SPL			ECMEM_U8(ECRAM+0x37) 	/* OGH modify PL1 via WMI */
	#define u8WMI_OGH_sPPT			ECMEM_U8(ECRAM+0x38) 	/* OGH modify PL2 via WMI */
	#define u8WMI_OGH_fPPT			ECMEM_U8(ECRAM+0x39) 	/* OGH modify PL4 via WMI */
#else
	#define u8WMI_OGH_PL1			ECMEM_U8(ECRAM+0x37) 	/* OGH modify PL1 via WMI */
	#define u8WMI_OGH_PL2			ECMEM_U8(ECRAM+0x38) 	/* OGH modify PL2 via WMI */
	#define u8WMI_OGH_PL4			ECMEM_U8(ECRAM+0x39) 	/* OGH modify PL4 via WMI */
#endif
#define u8WMI_PL1_R					ECMEM_U8(ECRAM+0x3A)	/* */
#define u8WMI_PL2_R					ECMEM_U8(ECRAM+0x3B) 	/* */
#define u8WMI_PL4_R					ECMEM_U8(ECRAM+0x3C)	/* */
#define u8BIOS_WD_TIMES				ECMEM_U8(ECRAM+0x3D)	/* The counter of BIOS watchdog */
#define u8SYS_USB_MODE				ECMEM_U8(ECRAM+0x3E)	/* USB Charger Mode from SETUP Menu */
#define u8SYS_MISC6					ECMEM_U8(ECRAM+0x3F)	/* */
#define Thrm_S4_hot_evt				BIT0	/* */
#define RVCC_Emergency				BIT1	/* */
#define EC_RTC_Reset_CNT			BIT2	/* EC RTC(EC_RTC_RST) reset by ResetRTC_CNT >= 4.5sec(TGL-H), 2.5sec(TGL-U) */
#define EC_RTC_Reset_HotKey			BIT3	/* EC RTC(EC_RTC_RST) reset by Hotkey (Win + V key) */
#define PD_Pwr_Path_Disable			BIT4	/* 0: PD CCGx power path is enable ; 1: PD CCGx power path is disable. */
#define thm_iec_62368               BIT5    /* 1: thermal temp over 62368 trig point!! */
#define fan_override				BIT6	/* 1: thermal 62368 protect level #1 */
#define mailbox_ram_write_en		BIT7	/* 1: enable write ec gloabl memory */

#define u8POWER_FLAG1               ECMEM_U8(ECRAM+0x40)
#define adapter_in                	BIT0    /* 1: AC adapter exist */
#define power_on                  	BIT1    /* 1: system power on */
#define enter_sus                 	BIT2    /* 1: host enter suspend to RAM mode */
#define adapter_pin               	BIT3    /* 1: ACIN Pin status is High */
#define thm_passive_mode           	BIT4    /* 1: Thermal Passive Mode Enable  0:Thermal Active Mode */
#if (HP_NEW_ACIN_FLOW)
	#define adpid_unknown           BIT5    /* 1: Smart Adpater ID is unknown */
#endif
#define pdadp_lower20V            	BIT6    /* 1: PD adapter volt is lower 20v by "gaming project" need */
#define pdadp_plugin              	BIT7    /* 1: To nodify BIOS PD adapter plug in to skip smart adapter WMI MSG. */

#define u8POWER_FLAG2               ECMEM_U8(ECRAM+0x41)
#define win7_os                    	BIT0    /* 1: Windows 7 OS */
#define quickweb_mode              	BIT1    /* 1: BIOS boot to QW mode */
#define suse_os                    	BIT3    /* 1: SUSE OS & uBuntuOS */
#define linux_os                   	BIT4    /* 1: Linux OS */
#define batlow_led                 	BIT5    /* 1: turn on/off battery LED */
#define smart_adp_error             BIT7    /* 1: Smart Adapter ID pin error */

#define u8SYSTEM_FLAG1              ECMEM_U8(ECRAM+0x42)
#define number_key					BIT0	/* Number key sku */
#define camera_status             	BIT1    /* 1 : CAM OFF	 , 0 : CAM ON */
#define sys_i_ok                    BIT2    /* 1: System I averager OK */
#define uma_only_mode               BIT3	/* 1: NV dGPU GC6 power off event */
#define kbled_status                BIT4    /* 1: keyboard LED status */
#define oobe_kbled_status           BIT5    /* 1: F5 not toggle in OOBE */
#define mcu_update_done             BIT6    /* update done = 1 , update fail = 0 => update success */
#define mcu_update_fail             BIT7    /* update done = 1 , update fail = 1 => update fail */

#define u8SYS_MISC1			        ECMEM_U8(ECRAM+0x43)
#define amd_gpu_init                BIT0
#define amd_gpu_ready               BIT1
#define acpi_os                   	BIT2    /* 1: system in ACPI environment */
#define action_key_en               BIT3    /* 1: Apple mode */
#define dgpu_en                     BIT4    /* 1: nVidia 0:UMA */
#define fn_switch_auto				BIT5	/* 1: FnSwitch Auto enable, it's allow Fn+SHIFT to switch Fn lock status.*/
#define dpl1_wr_fail                BIT6    /* 1: DPL1 Write FAIL 0: DPL Write PASS */
#define local_hot_to_s4          	BIT7    /* 1: Thermister temperature over heart  0: Normal */

#define u8RTM_EVENT			        ECMEM_U8(ECRAM+0x44)
#define thrm_table                	BIT0    /* 1: change to CPU fan table, 0: board sensor fan table */
#define bat_hot_to_s4               BIT1    /* 1: Battery for S4 */
#define fan_not_always_on           BIT2    /* 1: Fan don't support fan-always-on */
#define gpu_hot_to_s4               BIT3    /* 1: GPU for S4 */
#define cpu_hot_to_s4               BIT4    /* 1: CPU for S4 */
#define gpu_hot_to_d_state          BIT5    /* 1: GPU too hot t0 throttling */
#define fan_lock_hot_to_s4          BIT6    /* 1: Fan lock to S4 */
#define stop_smbus                 	BIT7    /* 1:Stop read SM-bus */

#define u8SYS_MODEL			        ECMEM_U8(ECRAM+0x45)	/* machine model ID */
#define oobe_status                 BIT0
#define fnf2_1st_make               BIT3	/* */
#define usb_charge_en         		BIT4    /* 1: enable USB charge 0: disable USB charge */
#define easter_eggs_en				BIT5	/* 1: enable EasterEggs function ,BIOS will notify OGH */
#define bbk_wait_unlock            	BIT6
#define bbk_lock_en               	BIT7

#define u8AMD_INIT_INDEX			ECMEM_U8(ECRAM+0x46)	/* */
#define u8G753_SENSOR_TEMP         	ECMEM_U8(ECRAM+0x47)	/* G752 thermal IC temp */
#define u8IR_SENSOR_TEMP        	ECMEM_U8(ECRAM+0x48)	/* IR sensor temp for tool log data */
#define u8THERMISTOR2_TEMP      	ECMEM_U8(ECRAM+0x49)	/* GPI5 thermistor temp, TM5 */
#define u8THERMISTOR3_TEMP      	ECMEM_U8(ECRAM+0x4A)	/* GPI4 thermistor temp, TM4 */
#ifdef THERMISTOR4_SUPPORT
	#define u8THERMISTOR4_TEMP      	ECMEM_U8(ECRAM+0x4B)  	/* GPI6 (TM6) Thermistor Temp */
#else
	#define u8G781_SENSOR_TEMP         	ECMEM_U8(ECRAM+0x4B) 	/* G781 thermal IC temp */
#endif
#define u8BAT1_STORAGE_MODE_STEP    ECMEM_U8(ECRAM+0x4C) 	/* battery storage mode control used, tool write this byte. */
#define u8DEVICE_FLAG2              ECMEM_U8(ECRAM+0x4D)
#define wwan_plugin               	BIT0    /* 1: wwan plug in */
#define wwan_plugout              	BIT1    /* 1: wwan plug out */
#define wwan_Re_plugin            	BIT2    /* 1: wwan plug out and plug in again */
#define SSD1_D3Cold_en				BIT4	/* 1: BIOS SSD1 support D3Cold feature */
#define SSD2_D3Cold_en				BIT5	/* 1: BIOS SSD2 support D3Cold feature */
#define SSD1_Pwr_on					BIT6	/* 1: BIOS turn on SSD1 power */
#define SSD2_Pwr_on					BIT7	/* 1: BIOS turn on SSD2 power */

#define u8EVENT_PENDING             ECMEM_U8(ECRAM+0x4E)	/* event pending(Legacy mode) */
#define evt_lid_change            	BIT0    /* 1: lid switch is changed */
#define evt_ac_dc_change			BIT1
#define evt_bat_read_fail			BIT2
#ifdef AcDc_AutoMode
	#define acdc_auto_mode_en		BIT6
#endif
#ifdef	Lid_AutoMode
	#define lid_auto_mode_en		BIT6
#endif
#ifdef AMD_BOOTTIME_TYPEC_DISK
	#define evt_usbdisk				BIT7	/* 1 : USB Disk attached */
#endif

#define u8PD_MESSAGE_ID         	ECMEM_U8(ECRAM+0x4F)	/* HP System Event Utility Massage Id */

#define u8PLATFORM_MISC             ECMEM_U8(ECRAM+0x50)
#define dual_fan_active           	BIT0    /* 1: System has dual fan */
#define touch_screen_en             BIT1    /* 1: TS is ON, TS is OFF. */
#define dptf_driver_en              BIT3    /* 1: DPTF driver has installed. */
#define critical_action_in_s3       BIT4    /* 1: EC set to BIOS reference */
#define dptf_ready                  BIT5    /* 1: BIOS every 5 minutes will write 1 */
/* if over 5 min + 30 sec, then EC issue SCI to notify BIOS need change to fixed PL1 mode.*/
#define button_driver_en            BIT6    /* 1: Intel HID Event Filter driver has installed. */
#define dptf_off_mode               BIT7    /* 0: DPTF mode, 1: EC dynamic mode */

#define u8OGH_STATUS             	ECMEM_U8(ECRAM+0x51)	/* 1A command Set BIOS auto fan.  0: Disable  1: Enable */
#define fan_automode_ogh_en			BIT0    /* BIOS auto fan.  0: Disable  1: Enable */
#define hp_bhm_en					BIT1

#define u8EVENT_STATUS             	ECMEM_U8(ECRAM+0x52)
#define evt_lid                   	BIT0    /* 1: lid switch real status */
#define evt_lid_quick               BIT1    /* 1: lid switch real status for quickly */
#define adapter_pin_quick           BIT2    /* 1: AC adaptor pin QK */
#define evt_kbc_disable             BIT3    /* 1: BIOS notify EC disable KB */
#define bit_anx74xx_rd  			BIT4
#define bit_anx74xx_wr  			BIT5
#define evt_wwan               		BIT7    /* 1: this is wwan in event. */

#define u8CPU_ID                	ECMEM_U8(ECRAM+0x53)	/* CPU ID */
#define u8GPU_ID                	ECMEM_U8(ECRAM+0x54)	/* GPU ID */
#define u8SLEEP_TYPE            	ECMEM_U8(ECRAM+0x55)	/* System Sleep Type */
#define u8NV_Status					ECMEM_U8(ECRAM+0x56)	/* Status Of NV VGA Driver */
#define nv_driver_en				BIT0	/* */
#define nv_driver_en_last			BIT4
#define u8CPU_RTL_TEMP             	ECMEM_U8(ECRAM+0x57)  	/* Real-time CPU Temperature */
#define u8CPU_TEMP              	ECMEM_U8(ECRAM+0x58)  	/* CPU Temperature */
#define u8THERMISTOR1_TEMP      	ECMEM_U8(ECRAM+0x59)  	/* GPI6 (TM6) Thermistor Temp */
/* Free 0x035A */
#ifdef SUP_CPU_BOARD_ID
	#define u8CPU_Board_ID                	ECMEM_U8(ECRAM+0x5B)	/* CPU Board ID */
#else
	/* Free 0x035B */
#endif
#define u8CORE2_TEMP            	ECMEM_U8(ECRAM+0x5C)  	/* CPU Core #2 Temperature */
#define u8SYSTEM_STATUS   	        ECMEM_U8(ECRAM+0x5D)
#ifdef HP_LID_AUTO_WAKE_24C2
	#define LID_auto_Resume_driver 	BIT0	/* HPIC0014 driver */
	#define LID_auto_Resume_Notify 	BIT1	/* 1: driver notify is S4 */
	#define LID_auto_Resume_Enable 	BIT2	/* 1: Support LID open resume S4 enable (F10 menus) */
#else
	#define SysTurboOff				BIT0
	#define AC_Prochot				BIT2
#endif
#define HybridBoostOff              BIT3
#define ECRestPD                    BIT4
#define TBTUpdate                   BIT5    /* 1 : TBT update flag */
#define KBLED_Support               BIT6    /* 1 : backlit module, Low: non backlit module */
//#define GS_DebugLED               BIT6
#ifdef HP_LID_AUTO_WAKE_24C2
	#define LID_auto_Resume_Enable_BK	BIT7
#else
	#define GS_Stats_Flag           BIT7
#endif

#define u8SYSTEM_TEMP            	ECMEM_U8(ECRAM+0x5E)	/* System Temperature for Fan Control */
#define u8POWER_FLAG3               ECMEM_U8(ECRAM+0x5F)
#define quick_web_en            	BIT0    /* 1: 1 Power on via quick button*/
#define pd_fw_update              	BIT1    /* 1: PD IC need to update */
#define bios_topswap_en           	BIT2    /* 1: BIOS inform Enable TOP SWAP pin */
#define touchpad_disable        	BIT3    /* 1: touchpad off, 0: touchpad on (default) */
#define win_key_lock				BIT4	/* 1: win key lock */
#define wake_on_s3                 	BIT5    /* 1: resume from S3 */
#define save_rom_flag              	BIT6    /* 1: SAVE ROM flag */
#define topswap_pin               	BIT7    /* 1: Enable TOP SWAP pin */

#define u8AUTOMATION_RESUME      	ECMEM_U8(ECRAM+0x60)
#define u8BAT1_SHIP_MODE_STEP       ECMEM_U8(ECRAM+0x61)	/* The Status of Battery Ship Mode */
#define u8HP_OGH_FLAG              	ECMEM_U8(ECRAM+0x62)
#define HP_OGH_is_Touched           BIT0	/* It is set by BIOS if OGH has periodically polling WMI */
#define HP_OGH_is_Existed           BIT1
#define HP_OGH_is_Existed_Last      BIT2
#define u8HP_OGH_TIMER             	ECMEM_U8(ECRAM+0x63)
/* Free 0x0364 */
#define u8SENSOR3_PSV_TRIP0			ECMEM_U8(ECRAM+0x65)
#define u8SENSOR3_PSV_TRIP1			ECMEM_U8(ECRAM+0x66)
#define u8SYS_MISC3                	ECMEM_U8(ECRAM+0x67)
#define lid_factory_mode            BIT0    /* 1: LID SW debug mode enable */
#define pcie_ssd                  	BIT1    /* 1: PCIE SSD 0: SATA SSD */
#define nv_gc6_ack                  BIT2    /* 1: notify OS EC ready to enter GC6 0: EC is non-GC6 status */
#define nv_gc6_request              BIT3    /* 1: BIOS request EC enter GC6       0: BIOS is non-GC6 status */
#define gpu_smbus_fail              BIT4    /* 1: VGA read fail, doesn't read */
#define local_sensor_fail           BIT5    /* 1: Local senser fail, doesn't read again */
#define privacy_status            	BIT6    /* 1: PRIVACY screen on 0:PRIVACY screen off */
#define privacy_sku               	BIT7    /* 0: Normal Panel 	1: Privicy Panel */

#define u8SYS_MISC2                 ECMEM_U8(ECRAM+0x68)
#define pd_rom_exist				BIT0	/* 1: PD chip with ROM part, 0: PD chip without ROM part */
#define pd1_rom_exit				BIT1	/* 1: PD chip with ROM part, 0: PD chip without ROM part */
#define gpu_ocp_protect           	BIT2   	/* 1: GPU over current protect */
#define poll_g_sensor               BIT3   	/* 1: Need to polling G-sensor */
#define force_shutdown             	BIT4   	/* 1: 4 sec force shutdow flag for assert RSMRST */
#define cpu_prochot               	BIT5   	/* 1: H_Procehot enable */
#define high_resolution_mode        BIT7   	/* 1: DP alt mode is high resolution mode */

#define u8BAT1_MISC3                ECMEM_U8(ECRAM+0x69)
#define bat1_otp                   	BIT0	/* 1: battery over temperature 65'C */
#define bat1_shipmode             	BIT1	/* 1: batttery ship mode error */
#define bat1_csp_en            		BIT2	/* 1: battery CSP mode enable flag */
#define bat1_low_temp               BIT3	/* 1: battery low temperature */
#define bat1_hp_ct_label            BIT4	/* 1: HP CT_Level, 0: none HP */
#define bat1_manufactor_name      	BIT5	/* 1: HP manufacture name 0: none HP */
#define bat1_valid            		BIT6	/* 1: battery data valid */
#define scu_mode                  	BIT7	/* 1: F10 bios setup menu. */

#define u8SYS_ERR_LED           	ECMEM_U8(ECRAM+0x6A)	/* warning led for system boot fail */
#define u8BAT_BOOT_CAP         		ECMEM_U8(ECRAM+0x6B)  	/* battery capability to block system power on */
#define u8PD_Source_Port			ECMEM_U8(ECRAM+0x6C)	/* the power source of PD port */
#define source_pd_port1				BIT0
#define source_pd_port2				BIT1
#define source_barrel				BIT7
#define u8BAT_WARN_CAP         		ECMEM_U8(ECRAM+0x6D)  	/* battery low threshold(S0~S3) (%) (also pulse batt led) */
#define u8BAT_LOW_CAP          		ECMEM_U8(ECRAM+0x6E)  	/* battery low threshold(S4) (%) */
#define u8BAT1_FAIL_ID       		ECMEM_U8(ECRAM+0x6F)  	/* battery fail cause ID */
/*
 * Fail ID
 * F1: Wake Charge TMO
 * F2: Pre-Cahrge TMO
 * F3: Pre-Charge OV
 * F4: Fast Charge OV
 * F5: Fast Charge UV
 * F6: Fast Charge TMO
 * F8: battery SMBUS polling data error over 100 times
 * FE: SM-Bus Fail
 */
#define u16BAT1_DCAP            	ECMEM_U16(ECRAM+0x70) 	/* battery design capacity */
#define u16BAT1_FCC          		ECMEM_U16(ECRAM+0x72) 	/* battery last full charge capacity */
#define u16BAT1_DVOLT           	ECMEM_U16(ECRAM+0x74) 	/* battery design voltage(word) */
#define u8WMI_CHARGE_MODE       	ECMEM_U8(ECRAM+0x76)  	/* WMI control mode for battery charge/discharge */
typedef struct _BAT_Type_Data
{
	UINT8   u8Data_Buf[11];     	/* [0x81:0x77] - MBAT_TYPE[11] (11 bytes) manufacturer name */
} U_BAT_Type_Data;
#define uBAT_Type_Data         		(*((U_BAT_Type_Data *)(ECRAM+0x77)))
#define BAT1_TYPE           		uBAT_Type_Data.u8Data_Buf

#define u8BAT1_STATE            	ECMEM_U8(ECRAM+0x82)	/* _BST ASL */
#define bat_discharging           	BIT0	/* 1: indicates battery is in discharging */
#define bat_charging              	BIT1	/* 1: indicates battery is in charging */
#define bat_critical              	BIT2	/* 1: indicates battery is in the critical energy state */
#define bhm_smart_chg				BIT3	/* 1: indicates Battery Health Manage */

#define u8BAT1_RATE_L         		ECMEM_U8(ECRAM+0x83) 	/* battery present rate (Current) Low Byte */
#define u8BAT1_RATE_H         		ECMEM_U8(ECRAM+0x84) 	/* battery present rate (Current) High Byte */
#define u8BAT1_RMCAP_L        		ECMEM_U8(ECRAM+0x85) 	/* battery remaining capacity Low Byte */
#define u8BAT1_RMCAP_H        		ECMEM_U8(ECRAM+0x86) 	/* battery remaining capacity High Byte */
#define u8BAT1_VOLT_L          		ECMEM_U8(ECRAM+0x87) 	/* battery present voltage Low Byte */
#define u8BAT1_VOLT_H          		ECMEM_U8(ECRAM+0x88) 	/* battery present voltage High Byte */
/* Free 0x0389 */
#define u8BIOS_WATCHDOG				ECMEM_U8(ECRAM+0x8A)	/* BIOS Watchdog in M1 */
/* Free 0x038B */
#define u8BAT1_PSR           		ECMEM_U8(ECRAM+0x8C)  	/* _PSR */
/* 0: Off-line
 * 1: On-line */
#define u8BAT1_STA_L        		ECMEM_U8(ECRAM+0x8D)  	/* _STA */
#define sta_fully_discharge         BIT4	/* 1: */
#define sta_fully_charge            BIT5	/* 1: */
#define sta_discharging             BIT6	/* 1: */
#define sta_initialized             BIT7	/* 1: */

#define u8BAT1_STA_H            	ECMEM_U8(ECRAM+0x8E)  	/* _STA */
#define sta_remTime_alarm           BIT0

#define u8BAT1_FCC_DELAY_TIME     	ECMEM_U8(ECRAM+0x8F)

#define u8OGH_GPU_DX_STATE			ECMEM_U8(ECRAM+0x90)
#define u8BIOS_OGH_GPU_DX_STATE		ECMEM_U8(ECRAM+0x91)
#define u16BAT1_FCC_LAST        	ECMEM_U16(ECRAM+0x92)  	/* FCC update by Battery */
#define u8GSENSOR_STATUS            ECMEM_U8(ECRAM+0x94)
#define gs_support                  BIT0    /* 1: Platform support G-sensor */
#define gs_motion_state             BIT1    /* 1: moving */
#define cool_sense_support          BIT2    /* 1: CoolSense 2.0 Supported */
#define sys_hot_status             	BIT3    /* 1: System Hot Status (1= system hot) */
#define gs_ok                       BIT4    /* 1: F_Poll_GSensor_Y average ok */
#define gs_init_okay				BIT5	/* */

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
/* Avid 24C1 - Redefine thermal mode bit */
/* WMI Command 20008H (Consumer Gaming Input Control Related Command)
   WMI Command 20008H 28H Byte 3 = 0x00 */
/*
	bit-0 to 3 : thermal mode
	0: Mode 0 - Default (Balance)
	1: Mode 1 - Turbo (Performance)
	2: Mode 2 - cooler

	bit-4 to 7 : manual mode
	0 : not manual mode
	1: Mode 1
	2: Mode 2
	3. Mode 3
	4: Mode 4
	5: Mode 5
	6: Mode 6
	7: Mode 7
*/
#define u8THERMAL_MODE			    ECMEM_U8(ECRAM+0x95)
#define balance_mode               	0x00	/* HP OGH thermal mode in normal mode */
#define performance_mode            0x01	/* HP OGH thermal mode in Performance mode */
#define cooler_mode                 0x02	/* HP OGH thermal mode in cooler mode */
#define quiet_mode                	0x03	/* HP OGH thermal mode in quiet mode */
#define extreme_mode                0x04	/* HP OGH thermal mode in extreme mode(Unleash Mode) */
#define power_saving_mode           0x05	/* HP OGH thermal mode in power saving mode */

#define u8BAT1_RSOC 				ECMEM_U8(ECRAM+0x96)
#define u8BAT1_CC_L    				ECMEM_U8(ECRAM+0x97)	/* Battery Charging Current Low Byte */
#define u8BAT1_CC_H    				ECMEM_U8(ECRAM+0x98)	/* Battery Charging Current High Byte */
#define u8BAT1_CV_L					ECMEM_U8(ECRAM+0x99)	/* Battery Charging Voltage Low Byte */
#define u8BAT1_CV_H					ECMEM_U8(ECRAM+0x9A)	/* Battery Charging Voltage High Byte */
/* Free 0x039B ~ 0x39C */
#define u8BAT1_TEMP_L 				ECMEM_U8(ECRAM+0x9D)	/* Battery Temperature Low Byte */
#define u8BAT1_TEMP_H 				ECMEM_U8(ECRAM+0x9E)	/* Battery Temperature High Byte */
#define u8FAN_FLAG 			    	ECMEM_U8(ECRAM+0x9F) 	/* FAN self test */
#define fan_msg_90a         		BIT6	/* 1 : fan speed not reach speed (90A)  */
#define fan_msg_90b                 BIT7	/* 1 : fan is fail (no speed) (90B) */

/* [0xA7:0xA0] - HP QLB WMI ECRAM  */
#define u8KBC_HOTKEY				ECMEM_U8(ECRAM+0xA0)	/* KBC hotkey function query */
#define u8SYS_MISC5              	ECMEM_U8(ECRAM+0xA1)
#define F_CPU_Type                  BIT1	/*  */
#ifdef SUP_PROT_NVDC
	#define EC_Prot_NVDC			BIT5	/* 1: limit PL1 to protect NVDC dischg */
#endif
#define acin_auto_poweron           BIT6    /* 1: Enable 0: Disable (Power on when AC detected for 6U SKU) */
#define full_keys_mode              BIT7	/* 1 : 17" keyboard */

#define u8WMI_HOTKEY 				ECMEM_U8(ECRAM+0xA2)
/* Below items are only for OMEN API */
/* Q-event 60 */
#define WMI_MIC_MUTE_event			0x08
#define WMI_ACTION_MODE				0x25	/* Action mode event*/
#define WMI_TP_En_event				0x40	/* Touchpad Enable event */
#define WMI_TP_Dis_event			0x41 	/* Touchpad Disable event */
#define WMI_WinKey_En_event			0x42 	/* Window key Enable event */
#define WMI_WinKey_Dis_event		0x43 	/* Window key Disable event */
#define WMI_VoodooKey_event			0x44 	/* Voodoo key event */
#define WMI_HPCC_event		    	0x45 	/* HPCC key event */
#define WMI_FNESC_event		        0x46 	/* FN+ESC key event */

/* Q-event 61 */
#define WMI_MIPIAPPSwitch_event		0x00 	/* MIPI APP switch key event */
#define WMI_Disbrightness_event		0x01 	/* 2nd Display Brightness key event */
#define WMI_PwrOnoff_event			0x02 	/* 2nd Display Power On/Off */
#define WMI_MIPINubPad_event		0x03 	/* MIPI number pad key event */
#define WMI_Touchstat_event			0x04 	/* MIPI number pad key event */
#define WMI_IRthermalON_event		0x05 	/* Alert of system thermal ON */
#define WMI_IRthermalOFF_event		0x06 	/* Alert of system thermal OFF */
#define WMI_MIPIAPPSwitch_event_LongPress	0x10 	/* MIPI APP switch key event */

/* Q-event 64 */
#define WMI_HP_HUB_ShortPress		0x00 	/* HP_Hub short press */
#define WMI_HP_HUB_LongPress		0x01 	/* HP_Hub long press */

/* Q-event 6F */
#define WMI_HP_KBBL_ShortPress		0x00	/* keyboard backlight short press */
#define WMI_HP_KBBL_LongPress		0x01	/* keyboard backlight long press */

#define u8SMART_ADAPTER_ID 			ECMEM_U8(ECRAM+0xA3)	/* smart adapter ID */
#define u8BAT1_STATUS 				ECMEM_U8(ECRAM+0xA4)
#define bat_in                    	BIT0	/* 1: first battery exist */
#define bat_destroy               	BIT2	/* 1: first battery mulfunction */
#define bat_hotkey_shipmode       	BIT3	/* 1: press hotkey let battery enter ship mode in setupmenu */
#define bat_low                   	BIT5	/* 1: battery low */
#define bat_shipmode_error          BIT6	/* 1: ship mode for SMBus error(F8) */
#define bat_critical_in_s3          BIT7	/* 1: first battery fully discharged */

#define u8BAT1_CHARGE_STATUS 		ECMEM_U8(ECRAM+0xA5)
#define bat_block_charge 		    BIT0	/* 1: Block Main battery charge */
#define bat_wake_shipmode	  		BIT1 	/* 1: Battery Wake From Ship mode, 0 : battery storage mode or non set */
#define bat_overtemp  		    	BIT2	/* 1: first battery over heat */
#define bat_fastcharge 	            BIT3 	/* 1: first battery in fast charge */
#define bat_wakeup		        	BIT4	/* 1: battery gauge working */
#define bat_incharge	  		    BIT5	/* 1: battery in any charge phase */
#define bat_wakeCharge              BIT6	/* 1: battery in wakeup charge phase */
#define bat_recharge  		    	BIT7	/* 1: re-Charge */

#define u8BAT1_MISC 	            ECMEM_U8(ECRAM+0xA6)
#define bat1_force_dischg  		    BIT1 	/* 1: discharge first battery by host request */
#define bat1_factory_stop_charge  	BIT2	/* 1: Mfg utility Stop battery charge */
#define pcu_mode_enter 	        	BIT3 	/* 1: enter charge/discharge debug mode (from PCU command) */
#define pcu_mode_run		        BIT4	/* 1: Run debug mode after get PCU command */
#define bat1_low_wake_on_s3  		BIT5	/* 1: Had sent out S3 wake event */
#if (BARREL_RTL_DX_SUPPORT)
	#define bat_dx_notify_change    BIT6	/* 1: Dx notify change */
#endif

#define u8SYS_MISC4 	           	ECMEM_U8(ECRAM+0xA7)
#ifdef SUP_TREKKER_CHECK_X_7
	#define Trekker_G7JY				BIT0 	/* 1 : Trekker X UMA G7JY */
	#define Trekker_G7JZ  		        BIT1	/* 1 : Trekker X DIS G7JZ */
#endif
#define sku_metal					BIT2 	/* 1 : Metal SKU */
#define ace_14  		            BIT3	/* 1 : 14" LCD */
#define ace_15 	                	BIT4 	/* 1 : 15" LCD */
#define ace_17			            BIT5	/* 1 : 17" LCD / 0 : 16" LCD */
#define sku_6u  		            BIT7	/* 1 : 6U SKU / 0 : non-6U SKU */

#define u8MCPP_WA 					ECMEM_U8(ECRAM+0xA8)
#define mcpp_en  		            BIT0 	/* 1: For SWPE enable this bit. */
#define mcpp_bios_write  	        BIT1	/* 1: For BIOS write */
#define mcpp_lan_boot 	            BIT2 	/* 1: For BIOS write if in LAN boot condition */
#define autopoweron_in_s5	        BIT3	/* 1: S5 auto power on enable 0:disable */

#define u8SHUTDOWN_CAUSE			ECMEM_U8(ECRAM+0xA9)	/* */
#define u8HP_WMI0 					ECMEM_U8(ECRAM+0xAA)
#define sensor_act3      			BIT1    /* 1 : Intel DPTF thermal sensor status register, sensor 3 (GPU) */
#define sensor_act1                	BIT2	/* 1 : Intel DPTF thermal sensor status register, sensor 1 (IR)  */
#define sensor_act2                	BIT3	/* 1 : Intel DPTF thermal sensor status register, sensor 2 (TM6) */
#define sys_screen_on               BIT4	/* 0 : backlight OFF  1: backlight ON notify EC CS or not */

#define	u8BAT1_INFO_CMD 		    ECMEM_U8(ECRAM+0xAB)
//#define DiscretePower   			BIT0	// 1: discrete power
//#define SB_VGA_SIGNAL   			BIT1	// 1: SB signal
//#define VGA_PWR_OK      			BIT2	// 1:
//#define VGA_PWR_Init    			BIT3	// 1: update new select
//#define EC_VGAPower     			BIT4	// 1: record discrete power
//#define EC_VGAOutput    			BIT5	// 1: recocrd select discrete output
//#define EC_VGAResetOk   			BIT6	// 1: reset ok
//#define EC_M93_STRP     			BIT7	// 0: M93

#define u8DTTStatus					ECMEM_U8(ECRAM+0xAC)
#if ((PROJECT_PLATFORM == ENVY_PTL_DIS) || (PROJECT_PLATFORM == ENVY_PTL_UMA))
	#define HP_DTT_AC_PERF				BIT0
	#define HP_DTT_DC_PERF				BIT1
	#define HP_DTT_BALANCE				BIT2
#else
	#define HP_DTT_RSOC_Small_20		BIT0
	#define DTT_AdaterSmallThan65W		BIT7
#endif
#define u8SMART_ADAPTER_STATUS  	ECMEM_U8(ECRAM+0xAD)
#define u8BIOS_KBLED_TIMEOUT 		ECMEM_U8(ECRAM+0xAE)
#define u8GPU_TYPE              	ECMEM_U8(ECRAM+0xAF)	/* VGA type */
#define F_VGA_UMA					0x00	/* for UMA type */
#define F_VGA_nVidia				0x20	/* GPU type is NVIDIA N16S-GT(25W) */
#define F_VGA_AMD     				0x10	/* AMD Meso XT S3 (25W) */

#define u16FAN1_RPM             	ECMEM_U16(ECRAM+0xB0)
#define u16FAN2_RPM             	ECMEM_U16(ECRAM+0xB2)
//#define CPU_Speed_Info 			ECMEM_U8(ECRAM+0xB4)	/* write by BIOS */
#define u8OCP_OTP_STATUS			ECMEM_U8(ECRAM+0xB4)
#define ocp_occur					BIT0
#define otp_occur					BIT1
#define ocp_throttle_qevent			BIT6
#define otp_throttle_qevent			BIT7

#define u8BAT1_SN_L					ECMEM_U8(ECRAM+0xB5)	/* battery Serial Number Low Byte */
#define u8BAT1_SN_H					ECMEM_U8(ECRAM+0xB6)	/* battery Serial Number High Byte */
#define u8GPU_TEMP 					ECMEM_U8(ECRAM+0xB7)
#define u8BIOS_DDS_PWM				ECMEM_U8(ECRAM+0xB8)
/* Free 0x03B9 */
#define u8DPLX 						ECMEM_U8(ECRAM+0xBA)
#define u8DPLX_MAX 					ECMEM_U8(ECRAM+0xBB)	/* ir is relied on individual project requirements */
#define u8PD_Status					ECMEM_U8(ECRAM+0xBC)	/* */
#define PD_Port0_Plug   			BIT0	/* 1: PD port0 plug in(PD-ADP or device). */
#define PD_Port0_CC1    			BIT1	/* 1: PD Port0 of CC Polarity is CC1. */
#define PD_Port0_CC2    			BIT2	/* 1: PD Port0 of CC Polarity is CC2. */
#define PD_Port1_Plug   			BIT4	/* 1: PD port1 plug in(PD-ADP or device). */
#define PD_Port1_CC1    			BIT5	/* 1: PD Port1 of CC Polarity is CC1. */
#define PD_Port1_CC2    			BIT6	/* 1: PD Port1 of CC Polarity is CC2. */

#define u8PD_IC_TYPE				ECMEM_U8(ECRAM+0xBD)	/* */
/* Sync with OEM_Project.h */
#define None_PD         			0
#define TI_PD           			BIT0
#define CYPRESS_PD      			BIT1
#define RTK_PD          			BIT2	/* if enable RTK , UCSI must be true. */
#define OOXX_PD         			BIT3

/* Free 0x03BE */
#define u8PD_DEVICE					ECMEM_U8(ECRAM+0xBF)
#define PD_Port_1_DP				BIT0	/* 1: Port 1 DP/TBT/USB4/HD */
#define PD_Port_2_DP				BIT1	/* 1: Port 2 DP/TBT/USB4/HD */

#define u8KB_ID 					ECMEM_U8(ECRAM+0xC0)	/* Keyboard BIOS ID */
#define KB_Non_Jap_Keyboard			0		/* for US/UK keyboard */
#define KB_Jap_Keyboard				2		/* Japanese Keyboard */
#define KB_US2_EMEA_UK				3		/* UK need check , . < > with R-Alt */
#define KB_UK2_BRZL					4		/* no use */
#define KB_US3_BRZL					5		/* Brazil need check keypad + */
#define KB_US4_LA					6		/* UK need check , . < > with R-Alt */
#define KB_US5_Europe				7		/* Normal UK */
#define KB_US6_Korea				8		/* Korea check R-Alt/L-Alt */
#define KB_US7_Brazil				9		/* Brazil */

#define u8DPLX_MIN 					ECMEM_U8(ECRAM+0xC1)
#define u8SENSOR_ID					ECMEM_U8(ECRAM+0xC2)	/* Thermal Sensor Chip Id */
#define u8THERMISTOR1_DBG_TEMP 		ECMEM_U8(ECRAM+0xC3)
#define u8IR_DBG_TEMP				ECMEM_U8(ECRAM+0xC4)
#if (BAT_CSP_SUPPORT)               /* Cell Swelling Prevention */
	#define u8BAT1_CSP_STA          ECMEM_U8(ECRAM+0xC5)	/* for BIOS get battery CSP status */
	#define BCU_BAT_CSP_ACTIVED     BIT7    /* 1: Active   0: not Active */
#endif

#define u8KBTP_MISC2 	            ECMEM_U8(ECRAM+0xC6)
#define kb_disable_by_lid     	    BIT0    /* 1: for Lid close, then EC disable KB. */
#define kb_disable_by_sensor  	    BIT1    /* 1: for EC get Sensor fusion notify EC. */
#define tp_disable          	    BIT4    /* 1: for Lid_EC close then disable TP. */

#define u8FACTORY_LED_TEST1 	  	ECMEM_U8(ECRAM+0xC7)
#define factory_pwrled            	BIT0	/* 1 : Power Led for factory test */
#define factory_acled             	BIT1	/* 1 : AC Led for factory test */
#define factory_chgled            	BIT2	/* 1 : Charger Led for factory test */
#define factory_capled           	BIT3	/* 1 : Caps Lock Led for factory test */
#define factory_kbled             	BIT4	/* 1 : Keyboard Backlight Led for factory test */
#define factory_tpled				BIT5	/* 1 : Touchpad disable Led for factory test */
#define factory_fnled				BIT6	/* 1 : Fn Led for factory test */
#define factory_led_mode            BIT7    /* 1 : enter factory led mode */

#define u8FACTORY_LED_TEST2 	    ECMEM_U8(ECRAM+0xC8)
#define factory_numled            	BIT0	/* 1 : Num Lock Led for factory test */

#define u8FACTORY_LIGHT_LED_TEST  	ECMEM_U8(ECRAM+0xC9)
#define factory_kb_led_red          0x81
#define factory_kb_led_green        0x82
#define factory_kb_led_blue         0x84
#define factory_kb_led_all_off    	0x85
#define factory_kb_led_all_on       0x86
#define factory_kb_led_custom		0x8E

#define u8HOST_CS_FLAG 				ECMEM_U8(ECRAM+0xCA)
#define u8CS_INTERNAL_FLAG 			ECMEM_U8(ECRAM+0xCB)
#define u16EC_CS_WAKE_SOURCE 		ECMEM_U16(ECRAM+0xCC)     /* Tablet Win Btn */
#define evt_adp_chg					BIT0 	/* 1 : */
#define evt_ac_chg  		        BIT1 	/* 1 : */
#define evt_IOExt_int	            BIT2	/* 1 : */
#define evt_anykey	 	            BIT3 	/* 1 : */
#define evt_Lid_Chg		        	BIT4	/* 1 : */
#define evt_espi_cmd 		        BIT5	/* 1 : */
#define evt_pwr_button		        BIT6	/* 1 : */
#define evt_KBMCU_int		        BIT7	/* 1 : */
#define evt_touchpad	            BIT8	/* 1 : */
#define evt_vol_up  		        BIT9 	/* 1 : Tablet VolUp Btn */
#define evt_vol_Down                BIT10	/* 1 : Tablet VolDn Btn */
#define evt_kb_disable	            BIT11 	/* 1 : wakeup from Disable KB pin */
#define evt_pd1_Chg		        	BIT12	/* 1 : */
#define evt_pd2_Chg 		        BIT13	/* 1 : */
#define evt_abnormal		        BIT14	/* 1 : */
#define evt_ext_Timer		        BIT15	/* 1 : */

#define	u8CS_ABSENT_STATUS			ECMEM_U8(ECRAM+0xCE)
#define u8KBTP_MISC1 	            ECMEM_U8(ECRAM+0xCF)
#define tpd_send_ok                 BIT0	/* 1 : TP Disable(Pin / Disable Scan code) Send OK */
#define kb_disable_unknown_angle    BIT2	/* 1 : */

#define u8BAT1_RSOC_L 				ECMEM_U8(ECRAM+0xD0)
#define u8BAT1_RSOC_H 				ECMEM_U8(ECRAM+0xD1)
#define u8SENSOR1_PSV_TRIP1			ECMEM_U8(ECRAM+0xD2) 	/* Thermal Sensor PSV trip point for CPU thermal sensor */
#define u8SENSOR2_PSV_TRIP1			ECMEM_U8(ECRAM+0xD3) 	/* Thermal Sensor PSV trip point for Charger thermal sensor */
#define u16PEAKSHIFT_DATA			ECMEM_U16(ECRAM+0xD4)	/* PeakShift Data */
#define u8NV_DB20_Status			ECMEM_U8(ECRAM+0xD6)
#define NV_DB20_SPL    				BIT0
#define NV_DB20_sPPT   				BIT1
#define NV_DB20_fPPT   				BIT2
#define NV_DBDC_Otp					BIT6	/* 1: DBDC in Bat OTP  */
#define NV_DBDC_Disable				BIT7	/* 1: DBDC Enable/disable */

#define u8WMI_SHIP_STORAGE_STATUS	ECMEM_U8(ECRAM+0xD7)	/* It is read by BIOS self */
//(bit 0-3 for Primary battery)
//00h = Ship mode
//01h = Storage mode
//02h = Lid power up storage mode
//(bit 4-7 for Secondary battery)
//10h = Ship mode
//20h = Storage mode
//30h = Lid power up storage mode
#define u8BAT1_HP_RSOC_L 			ECMEM_U8(ECRAM+0xD8)	/* for SM-Bus Spec */
#define u8BAT1_HP_RSOC_H 			ECMEM_U8(ECRAM+0xD9)	/* for SM-Bus Spec */
#define u8PEAKSHIFT_DATA_INDEX 	    ECMEM_U8(ECRAM+0xDA)	/* PeakShift Index */

/* Power Sources which are able to Wakeup system */
#define u8EC_PSW 	    			ECMEM_U8(ECRAM+0xDB)	/* _EC_PSW */
#define ec_anykey_wake		        BIT0	/* 1: enable 0: disable */
#define ec_tpd_wake  		        BIT1 	/* 1: enable 0: disable */
#if (HP_TWO_RTC_TIMER)
	#define ec_rtc_wake_in_ac	    BIT2	/* 1: enable 0: disable */
#else
	#define ec_batlow_wake	        BIT2	/* 1: enable 0: disable */
#endif
#define ec_lan_wake 	            BIT3 	/* 1: enable 0: disable */
#define ec_rtc_wake		            BIT4	/* 1: enable 0: disable */
#define ec_bt_wake	  		        BIT5	/* 1: enable 0: disable */
#define ec_automation		        BIT6	/* 1: enable 0: disable for auto mation protocol */
#define ec_intel_debug		        BIT7	/*  */

#define u8SENSOR1_PSV_TRIP0  		ECMEM_U8(ECRAM+0xDC) 	/* Thermal Sensor PSV trip point for CPU thermal sensor */
#define u8SENSOR2_PSV_TRIP0  		ECMEM_U8(ECRAM+0xDD) 	/* Thermal Sensor PSV trip point for Charger thermal sensor */
#define u8EC_GPU_DX_STATE 			ECMEM_U8(ECRAM+0xDE)
#define u8BIOS_GPU_DX_STATE 		ECMEM_U8(ECRAM+0xDF)

#define u16SYS_DELAY_TIMER 			ECMEM_U16(ECRAM+0xE0)
/* HP WMI 2BH return KB Type in Omen WMI (2023/12/07)
 */
#define u8SKU_ID					ECMEM_U8(ECRAM+0xE2)
#define OneZone_White				0x00
#define FourZone_RGB				0x01
#define PerKey						0x02
#define OneZone_RGB					0x03

#define u8SYSTEM_FLAG2				ECMEM_U8(ECRAM+0xE3)
#define GPU_VCore_IC_Type       	BIT1  	/* 0: MPS288x IC; 1: UPI-uP9512R. */
#define amd_r9_apu					BIT7	/* 1 : AMD R9 APU */

#define u8GPU_BIOS_PWR_STEP 	    ECMEM_U8(ECRAM+0xE4)
#define u8BIOS_CMD 					ECMEM_U8(ECRAM+0xE5)
#define u8RECHARGE_TIMER 			ECMEM_U8(ECRAM+0xE6)
#define u8SYS_WAKE_SOURCE 		    ECMEM_U8(ECRAM+0xE7)
#define lid_wake		            BIT0	/* 1 : system wake up source is LID event! */
#define pwrbtn_wake  	            BIT1 	/* 1 : system wake up source is Power button event! */
#define tpd_wake	                BIT2	/* 1 : system wake up source is touchpad  event! */
#define kbd_wake 	                BIT3 	/* 1 : system wake up source is keyboard event! */
#define wlan_wake		            BIT4	/* 1 : system wake up source is Wlan event! */
#define acin_wake  		            BIT5	/* 1 : system wake up source is AC event! */
#define bat_wake		            BIT6	/* 1 : system wake up source is Battery event! */
#ifdef AMD_MODERN_STANDBY_S3
	#define ec_automation_wake			BIT7	/* 1 : system wake up */
#endif
#ifdef SUPPORT_RTC_WAKEUP_BY_EC
	#define rtc_wake					BIT7	/* 1 : rtc wake up */
#endif

#define u8CRISIS_KEY_STATUS 		ECMEM_U8(ECRAM+0xE8) 	/* Crisis support in matrix */
#define u8REPORT_VALUE 				ECMEM_U8(ECRAM+0xE9) 	/* automation protocol */
#define u8SUITABLE_ADAPTER_ID	    ECMEM_U8(ECRAM+0xEA)
/* Free 0x03EB */
#define u8MISC_FLAG1     			ECMEM_U8(ECRAM+0xEC)
#define FAN_AUTO_CLEAN_EN			BIT0
#define FAN_AUTO_CLEAN_EN_LAST		BIT1
//#define FAN_COOL_MODE_EN			BIT0 	/* comfort mode = cooler mode */
//#define FAN_COOL_MODE_EN_LAST		BIT1
#define FAN_FORCE_FULL_SPEED_EN		BIT2 	/* 100%duty */
#define FAN_FORCE_FULL_SPEED_EN_LAST	BIT3
#define FAN_FORCE_MAX_SPEED_EN      BIT4 	/* 50dB PWM */
#define FAN_FORCE_MAX_SPEED_EN_LAST BIT5 	/* 50dB PWM */
#define FAN_CLEAN					BIT6	// Fan Cleaner (1 = enable)
#define FAN_CLEAN_SUPPORT			BIT7	// Fan Cleaner supported (1 = supported)

#define u8BAT1_OCP_PEAK 			ECMEM_U8(ECRAM+0xED)
#define u8WDT_100MS 				ECMEM_U8(ECRAM+0xEE)
/* Free 0x03EF */

#define u8DEVICE_FLAG 			    ECMEM_U8(ECRAM+0xF0)
#define bios_panel_reset			BIT0	/* 1: Panel reset on in NV DDS mode */
//#define auto_brightness		    BIT0	/* 1: auto switch brightness */
//#define brightness_down_count     BIT1 	/* 1: decrease brightness count */
#define wwan_status	            	BIT2	/* 1: Record WWAN power */
#define bios_wwan_en 	            BIT3 	/* 1: Sync with BIOS command */
#define bios_dds_mode				BIT4	/* 1: NV DDS mode enable */
//#define resume_from_s3	        BIT4	/* 1: Resume from S3 for fan self test */
//#define wlan_status	  		    BIT5	/* 1: Record WLAN power */
//#define bios_wlan_en		        BIT6	/* 1: Sync with BIOS command */
//#define thmhot_to_s4		        BIT7	/* 1: Notify thermal process hot to BIOS to do S4 */
#define bios_mux_control			BIT7

#define u8BAT1_LOW_TIMER 			ECMEM_U8(ECRAM+0xF1) 	/* battery low delay */
#define u8DEVICE_FLAG1 				ECMEM_U8(ECRAM+0xF2)
#define bios_pln_en					BIT0	/* 1: SSD PLN enable */
//#define bios_mefw_update 	        BIT2 	/* 1: BIOS Update ME FW */
//#define fw_update_statue          BIT3	/* 1: BIOS Update ME FW Sta */
#define bios_wwan_led		        BIT5	/* 1: WWAN Signal Enable */
#define thermister_pl1		    	BIT6	/* 1: thermister temperature over dynamic PL1 point */
#define hdmi_plug_in		        BIT7	/* */
/* Free 0x03F3 */

#define u8FAN1_PWM_DIAG 		    ECMEM_U8(ECRAM+0xF4)	/* (ECRAM+0xF4) CPU Fan PWM control buffer Diagnostic mode */
#define u8FAN2_PWM_DIAG 		    ECMEM_U8(ECRAM+0xF5)	/* (ECRAM+0xF5) GPU Fan PWM control buffer Diagnostic mode */
#if (HP_BLT_SUPPORT)
	#define u8BAT1_ALERT_MSG 		ECMEM_U8(ECRAM+0xF6)
	#define bat_msg_601 	        BIT0	/* 1: */
	#define bat_msg_607  	        BIT4	/* 1: */
	#define bat1_msg_changed		BIT7	/* 1: battery had changed */
#endif /* (HP_BLT_SUPPORT) */

#define APU_MPL 					ECMEM_U8(ECRAM+0xF7)
#define u8SYSTEM_FLAG3				ECMEM_U8(ECRAM+0xF8)
//#define NV_VGA_FORCE_NOTIFY_WA	BIT0	/* 1: Notify when NV GPU ready from BIOS notify then do Q_OCPVGADstate() */
#define gpu_Dx_ready				BIT0	/* 1: GPU driver ready Dx EVENT */
#define MODS_Running				BIT1	/* 1: MODS_Running */
#define MODS_Error_CHK				BIT2	/* 1: MODS_Error_CHK */
#define HP_BCU_ignoreResume 		BIT3	/* 1: BCU notify ignore LID auto resume */
#if (PLATFORM_ID == AMD_PLATFORM)
	#define F_APU_MPL				BIT4
	#define F_AmdInZ8				BIT5	/* 1: AMD in Z8 */
	#define bWarm_Boot				BIT6
	#define bCold_Boot				BIT7
#endif

#define u8BIOS_OPTION_MODE 			ECMEM_U8(ECRAM+0xF9)
#define bios_factory_mode 	       	BIT0	/* 1: BIOS factory mode maintain by BIOS */
#define uefi_F2_HP_diag				BIT1	/* 1: Enter (F2) HP BIOS Diag */
#define bios_recovery_mode  	    BIT2	/* 1: BIOS recovery mode */
#define bios_power_esc_mode		    BIT3	/* 1: Power+ESC to enter Startup Menu mode */
#define bios_win_v 	           		BIT4	/* 1: notify BIOS preess Win+V to cleas BIOS variable */
#define bios_advance_mode  	        BIT5 	/* 1: when press Ctrl+F10 then set this flag to notify BIOS enter advance mode!! */
#define bios_fan_fullon  	        BIT6	/* 1: thermal Fan full on mode */
#define thermal_factory_mode		BIT7	/* 1: thermal Factory mode */

typedef struct _EC_FW_Ver
{
	UINT8 u8Data_Buf[6];        	/* [0xFF:0xFA] - EC_Ver_Ram_Buf[6] */
} U_EC_FW_Ver;
#define uEC_FW_Ver              	(*((U_EC_FW_Ver *)(ECRAM+0xFA)))
#define	EC_Ver_Ram_Buf				uEC_FW_Ver.u8Data_Buf

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 4 (0008:0400 ~ 0008:04FF)                                         */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
/* ### 0x0400 - 0x0407 ###
 * Write EC RAM Protocol for ASL code in Memory Map
 */
#define u8MM_CMD                	ECMEM_U8(OEMRAM4+0x00)
#define MM_CMD_R        		    BIT0
#define MM_CMD_W        		    BIT4

#define u8MM_Offset             	ECMEM_U8(OEMRAM4+0x01)
#define u8MM_RData              	ECMEM_U8(OEMRAM4+0x02)
#define u8MM_WData              	ECMEM_U8(OEMRAM4+0x03)
/* Free 0x0404 ~ 0x0407 */

#define u8Adapter_Id        		ECMEM_U8(OEMRAM4+0x08)
#define	u8Adapter_Id_Last			ECMEM_U8(OEMRAM4+0x09)

/* ### 0x040A ~ 0x0417 ###
 * LED Control Variable Location
 */
#define u16PWR_LED_Flash_Time    	ECMEM_U16(OEMRAM4+0x0A)
#define u16BAT_LED_Flash_Time    	ECMEM_U16(OEMRAM4+0x0C)
#define u8LED_Task_Time       		ECMEM_U8(OEMRAM4+0x0E)
#define u8BAT_LED_Index             ECMEM_U8(OEMRAM4+0x0F)

#define u8PWR_LED_Index             ECMEM_U8(OEMRAM4+0x10)
#define u8SKIP_LED_GPIO             ECMEM_U8(OEMRAM4+0x11)
#define u8SYS_ERR_LED_Step   		ECMEM_U8(OEMRAM4+0x12)
#define u8SYS_ERR_LED_Step_Time		ECMEM_U8(OEMRAM4+0x13)
#define u8SYS_ERR_LED_Time			ECMEM_U8(OEMRAM4+0x14)
#define	u8BAT_LOW_LED_Time       	ECMEM_U8(OEMRAM4+0x15)
#define	u8FACTORY_LED_Store  		ECMEM_U8(OEMRAM4+0x16)
#define u8BIOS_SerrLED		    	ECMEM_U8(OEMRAM4+0x17)

/* ### 0x0418 ~ 0x0437 ###
 * System Current Variable Location
 */
#define u8Board_Id              	ECMEM_U8(OEMRAM4+0x18)
#define	u8SYSW_Index			    ECMEM_U8(OEMRAM4+0x19)
#define	u8SYSW_Debug        		ECMEM_U8(OEMRAM4+0x1A)
/* Free 0x041B ~ 0x041D */
#define u16SYSW_Average				ECMEM_U16(OEMRAM4+0x1E)

#define u16SYSI_Average				ECMEM_U16(OEMRAM4+0x20)	/* (app) SYS_I Average Current  */
/* Free 0x0422 */
#define	u8ShutDown_Cause1	   		ECMEM_U8(OEMRAM4+0x23)	/* (app) EC Shutdown Code */
#define u16SYSI_Debug				ECMEM_U16(OEMRAM4+0x24)	/* (app) SYS_I Debug */
#define u8BAT_OCP_HiLimitTime		ECMEM_U8(OEMRAM4+0x26)
#define u16BAT_OCP_LoLimitTime		ECMEM_U16(OEMRAM4+0x27)
#define u8Phase_Id              	ECMEM_U8(OEMRAM4+0x29)
/* Free 0x0430 ~ 0x0437 */

/* ### 0x0438 ~ 0x04AF ###
 * Smart Battery Charger Control Variable Location
 */
#define u8SBC_Get_Step          	ECMEM_U8(OEMRAM4+0x38)
#define u8SBC_Set_Step          	ECMEM_U8(OEMRAM4+0x39)
#define u8SBC_Retry_Count       	ECMEM_U8(OEMRAM4+0x3A)
#define u8SBC_Step_Delay        	ECMEM_U8(OEMRAM4+0x3B)
#define	u8SBC_Step_Last		    	ECMEM_U8(OEMRAM4+0x3C)
/* Free 0x043D ~ 0x0440 */

#define	u8SBC_ReWrTimer	        	ECMEM_U8(OEMRAM4+0x41)
#define	u8Charge_Proc_Step			ECMEM_U8(OEMRAM4+0x42)	/* (app) Charger Process Step  */
#define	u8BAT1_CSP_Status_L			ECMEM_U8(OEMRAM4+0x43)
#define bat_csp_enable              BIT0
#define bat_csp_actived             BIT6					/* 1: Active   0: not Active */

#define	u8BAT1_CSP_Status_H			ECMEM_U8(OEMRAM4+0x44)
#define	u8BAT1_CSP_Flag		        ECMEM_U8(OEMRAM4+0x45)
#define GET_CSP_EXT_INFO_EN         BIT0
#define GET_CSP_EXT_INFO_DONE       BIT1

#define	u8BAT1_CSP_Debug		    ECMEM_U8(OEMRAM4+0x46)
#define SET_CSP_ENABLE_FAIL         BIT0
#define SET_CSP_DISABLE_FAIL        BIT1
#define GET_CSP_STATUS_FAIL         BIT2
#define SET_CSP_EXT_INFO_FAIL       BIT3
#define GET_CSP_EXT_INFO_FAIL       BIT4

#define	u8BAT1_CSP_Data_Status		ECMEM_U8(OEMRAM4+0x47)
#define READ_CSP_DATA_IDLE			0x00
#define READ_CSP_DATA_RUNNING		0xA1
#define READ_CSP_DATA_DONE			0xA5
#define READ_CSP_DATA_FAIL			0xAE

/* ### 0x0448 ~ 0x04AF ###
 * Smart Battery Control Variable Location
 */
#define u16PreCharge_Threshold		ECMEM_U16(OEMRAM4+0x48)
#define u16BAT1_Curr_Value 	    	ECMEM_U16(OEMRAM4+0x4A)
#define u16BAT1_Status          	ECMEM_U16(OEMRAM4+0x4C)
#define u16BAT1_RmCap				ECMEM_U16(OEMRAM4+0x4E)
#define u16Charge_Time				ECMEM_U16(OEMRAM4+0x50)	/* (app) battery charging time */
#define u16BAT1_OVP			    	ECMEM_U16(OEMRAM4+0x52)
#define u16BAT1_UVP			    	ECMEM_U16(OEMRAM4+0x54)
#define	u8BAT1_OVP_Time		    	ECMEM_U8(OEMRAM4+0x56)
#define	u8BAT1_Full_Time			ECMEM_U8(OEMRAM4+0x57)
#define u8BAT1_Id_Read_Step         ECMEM_U8(OEMRAM4+0x58)
#define BAT_ID_GET_VALID			0
#define BAT_ID_SET_READ         	1
#define BAT_ID_READ_COMPLETE    	2
#define BAT_ID_READ_VALID       	3
#define BAT_ID_READ_DONE        	4

/*
 * The u8BAT1_Id_Task_Flag value
 * 0xFF : Start ID Polling
 * 0xEE : Read battery ID error
 * 0xDD : Read battery ID pass and complete
 */
#define	u8BAT1_Id_Task_Flag			ECMEM_U8(OEMRAM4+0x59)
#define	u8BAT1_OTP_On_Time		    ECMEM_U8(OEMRAM4+0x5A)
#define	u8BAT1_OTP_Off_Time	    	ECMEM_U8(OEMRAM4+0x5B)
#define	u8BAT1_UVP_Time		    	ECMEM_U8(OEMRAM4+0x5C)
#define	u8BAT1_OTP_S5_Time	    	ECMEM_U8(OEMRAM4+0x5D)
#define	u16BAT1_OTP					ECMEM_U16(OEMRAM4+0x5E)

#define	u16BAT1_CC					ECMEM_U16(OEMRAM4+0x60)
#define	u16BAT1_CV					ECMEM_U16(OEMRAM4+0x62)
#define	u16BAT1_Rate		    	ECMEM_U16(OEMRAM4+0x64)
#define	u16BAT1_Volt		    	ECMEM_U16(OEMRAM4+0x66)
#define u16BAT1_SN					ECMEM_U16(OEMRAM4+0x68)
#define u16BAT1_DbgTemp				ECMEM_U16(OEMRAM4+0x6A)
#define	u16BAT1_Fail_Count       	ECMEM_U16(OEMRAM4+0x6C)
#define	u16BAT1_Temp		    	ECMEM_U16(OEMRAM4+0x6E)	/* (app) battery temperature */

/* Free 0x0470 */
#define u8HP_Sys_Flag			    ECMEM_U8(OEMRAM4+0x71)
#define HP_FullyCharged             BIT0    /* 1: false RSOC stop charge//swelling issue */
#define Dim_Recover                 BIT7

#if (HP_BLTE_BEHAVIOR)
	#define	u8BAT1_MISC5	        ECMEM_U8(OEMRAM4+0x72)
	#define BAT_LowTempEnv          BIT0    /* 1: Battery Low Temperature environment behaviors */
#endif

#if (HP_BAT_SAFETY_SUPPORT)
	#define u8BAT1_Safty_Status     ECMEM_U8(OEMRAM4+0x73)
	#define SafyChgLock             BIT0
	#define SaftChgLockatFirst      BIT7
#endif

#define	u8Mfg_Charge_Flow			ECMEM_U8(OEMRAM4+0x74)
#define	u8Mfg_RSOC					ECMEM_U8(OEMRAM4+0x75)	/* (app) bat cap setting of factory */
#define	u8BAT1_Id_Time    	    	ECMEM_U8(OEMRAM4+0x76)
#define u8BAT1_Dead_Time    		ECMEM_U8(OEMRAM4+0x77)
#define u8BAT1_Id_Data_Index        ECMEM_U8(OEMRAM4+0x78)
#define u8BAT1_S3Wake_Delay_Time 	ECMEM_U8(OEMRAM4+0x79)
#define	u16BAT1_Chg_Current			ECMEM_U16(OEMRAM4+0x7A)
#if (HP_BLT_SUPPORT)
	#define u16LTB_Point			ECMEM_U16(OEMRAM4+0x7C)
#endif
/* Free 0x047E ~ 0x047F */

typedef struct _SYS_AVG_W
{
	UINT16 u16Data_Buf[16];   		/* [0x9F:0x80] - u16SYSI_Avg_Buf[16] : 16 words */
} U_SYS_AVG_W;
#define uSYSW_Avg               	(*((U_SYS_AVG_W *)(OEMRAM4+0x80)))
#define	u16SYSW_Avg_Buf				uSYSW_Avg.u16Data_Buf

#ifdef SUP_PROT_NVDC
	#define PROT_NVDC_Timer			ECMEM_U8(OEMRAM4+0xA0)
#endif
#define u8BAT1_Data_Ready_Time      ECMEM_U8(OEMRAM4+0xA1)
#define u8BAT_S3WAKE_CAP      		ECMEM_U8(OEMRAM4+0xA2)
#define u8BAT1_S3WAKE_Time   		ECMEM_U8(OEMRAM4+0xA3)
#define	u8BAT1_ROSC_Low				ECMEM_U8(OEMRAM4+0xA4)
#if (HP_BAT_CARE_SUPPORT)
	#define	u8BAT1_RSOC_Chg_HiLimit	ECMEM_U8(OEMRAM4+0xA5)	/* swelling issue */
	#define	u8BAT1_RSOC_Chg_LoLimit	ECMEM_U8(OEMRAM4+0xA6)	/* swelling issue */
#endif
#define u8BAT1_Critical_Time	    ECMEM_U8(OEMRAM4+0xA7)
#define u8BAT1_Critical_Action	    ECMEM_U8(OEMRAM4+0xA8)
#define Reach_low_0                 BIT0
#define Reach_low_1                 BIT1
#define Reach_low_2                 BIT2

/* Free 0x04A9 */
#define u16CPU_Present_Count     	ECMEM_U16(OEMRAM4+0xAA)


/* Free 0x04AC ~ 0x04AF */

/* ### 0x04B0 ~ 0x04B7 ###
 * NVDC Smart Battery Charger Comtrol Variable
 */
#define u8Charger_Status            ECMEM_U8(OEMRAM4+0xB0)
//#define ChargerSwModeInprocess    BIT0
//#define ChargerIsBypassMode       BIT1
//#define TrigerModeChange          BIT2
#define NVDC_Disable_Charger        BIT6
//#define Ada135W_In                BIT7

#define u8NVDC_DisCharge_Time   	ECMEM_U8(OEMRAM4+0xB1)
#define u8NVDC_EnCharger_Time   	ECMEM_U8(OEMRAM4+0xB2)
#define u8NVDC_Step             	ECMEM_U8(OEMRAM4+0xB3)
#define u8HPSysFlag					ECMEM_U8(OEMRAM4+0xB4)
#define FullyCharge     			BIT0	/* 1: false RSOC stop charge//swelling issue */
#define SysOVPTYP1      			BIT1	/* 1: CPU over 99'C */
#define SysOVPTYP2      			BIT2	/* 1: thermistor1 over temperature (LID open) */
#define SysOVPTYP3      			BIT3	/* 1: thermistor1 over temperature (LID close) */
#define SysVeryHot1     			BIT5	/* 1: Set CPU LFM */
#define SysVeryHot2     			BIT6	/* 1: Platform enter S4, 90D? */
#ifdef SUP_Low_Power_OCP
	#define	BatOCPStep				ECMEM_U8(OEMRAM4+0xB5)
	#define AcBatOCPStep			BIT0	// RSOC > 30%
#endif

/* Free 0x04B6 ~ 0x04B7 */

/* ### 0x04B8 ~ 0x04BF ###
 * Thermal Control Variable
 */
#define u16Fake_VCMP1DAT       		ECMEM_U16(OEMRAM4+0xB8)
#ifdef HP_FPS_SUPPORT
	#define u16FPS_PwrLED_Timeout		ECMEM_U16(OEMRAM4+0xBA)
	#define u8FPS_Status				ECMEM_U8(OEMRAM4+0xBC)
	#define FPS_LED_Status     			BIT0		/* 1: PWRLED 100%         0: PWRLES 30%	*/
	#define FPS_LED_TimeOut    			BIT1		/* 30s timeout							*/
	#define FPS_LED_Changed    			BIT2		/* 										*/
	#define u8FPS_PwrBtn_Debounce		ECMEM_U8(OEMRAM4+0xBD)
	#define FPS_PwrBtn_Debounce1s		10
	#define u8FPS_OSstate_Debounce		ECMEM_U8(OEMRAM4+0xBE)
#else
	/* Free 0x04BA ~ 0x04BE */
#endif
#define	u8Thermal_Flag    	        ECMEM_U8(OEMRAM4+0xBF)	/* (app) Thermal Flag */
#define IRSensorInitOK              BIT0
#define ReadCPUError                BIT1
#define ThrmPassiveModeBK           BIT2
#define DaulCoreThermalSensor       BIT3
#define ThermStopService            BIT5
#define ThmSensor1InitOK            BIT6
#define ThmSensor2InitOK            BIT7

/* ### 0x04C0 ~ 0x04CF ###
 * Device Event Debounce Variable
 */
typedef struct _EVT_DEB_Data
{
	UINT8 u8EVT_PSW;            	/* 0x4C0 : Power Button */
	UINT8 u8EVT_ADP;            	/* 0x4C1 : AC Power Source */
	UINT8 u8EVT_BAT1;           	/* 0x4C2 : Battery 1*/
	UINT8 u8EVT_GSensor;        	/* 0x4C3 : G-Sensor */
	UINT8 u8EVT_Lid;            	/* 0x4C4 : Lid Switch */
	UINT8 u8EVT_BAR;            	/* 0x4C5 : Barrel */
	UINT8 u8EVT_Task6;          	/* 0x4C6 : None */
	UINT8 u8EVT_CHGOK;          	/* 0x4C7 : Charger ACOK */
	UINT8 u8EVT_RFD;            	/* 0x4C8 : WiFi Devices */
	UINT8 u8EVT_HDMI;           	/* 0x4C9 : HDMI Display */
	UINT8 u8EVT_Res1;           	/* 0x4CA : */
	UINT8 u8EVT_Res2;           	/* 0x4CB : */
	UINT8 u8EVT_PDIRQ;          	/* 0x4CC : TYPE-C PD IRQ */
	UINT8 u8EVT_SHIP_LED;        	/* 0x4CD : BAT BSM LED mode */
	UINT8 u8EVT_SHIP_AC;         	/* 0x4CE : AC debounce in BSM */
	UINT8 u8EVT_SHIP_PSW;        	/* 0x4CF : Power Button debonce in BSM */
} U_EVT_DEB_Data;
#define uEvt_Debounce           	(*((U_EVT_DEB_Data *)(OEMRAM4+0xC0)))
#define	PSW_DEBOUNCE				uEvt_Debounce.u8EVT_PSW
#define	ADP_DEBOUNCE				uEvt_Debounce.u8EVT_ADP
#define	BAT1_DEBOUNCE				uEvt_Debounce.u8EVT_BAT1
#define	GS_DEBOUNCE					uEvt_Debounce.u8EVT_GSensor
#define EVT3_DEBOUNCE				uEvt_Debounce.u8EVT_GSensor
#define	LID_DEBOUNCE				uEvt_Debounce.u8EVT_Lid
#define	BAR_DEBOUNCE				uEvt_Debounce.u8EVT_BAR
#define	EVT6_DEBOUNCE				uEvt_Debounce.u8EVT_Task6
#define	ADPOK_DEBOUNCE				uEvt_Debounce.u8EVT_CHGOK
#define	RFD_DEBOUNE					uEvt_Debounce.u8EVT_RFD
#define	HDMI_DEBOUNCE				uEvt_Debounce.u8EVT_HDMI
#define	DEBOUNCE_CONT11				uEvt_Debounce.u8EVT_Res1
#define	DEBOUNCE_CONT12				uEvt_Debounce.u8EVT_Res2
#define	PD_IRQ_DEBOUNCE				uEvt_Debounce.u8EVT_PDIRQ
#define	u8SHIP_LED_Mode	        	uEvt_Debounce.u8EVT_SHIP_LED
#define	u8SHIP_AC_DEBOUNCE			uEvt_Debounce.u8EVT_SHIP_AC
#define	u8SHIP_PSW_DEBOUNCE			uEvt_Debounce.u8EVT_SHIP_PSW

/* ### 0x04D0 ~ 0x04DB ###
 * CPU Control Variable
 */
#define	u8CPU_TjMax_Read_Time   	ECMEM_U8(OEMRAM4+0xD0)
#define	u8CPU_TjMax			    	ECMEM_U8(OEMRAM4+0xD1)	/* (app) CPU Tj Max Value */
#define	u8CPU_Watt_Div				ECMEM_U8(OEMRAM4+0xD2)
#define	u8Prochot_Duty				ECMEM_U8(OEMRAM4+0xD3)
#define u8Thermal_Id                ECMEM_U8(OEMRAM4+0xD4)
#define Use_IR_Sensor				0x5A					/* 0x5A = 90 */
#define Use_Thermistor				0x37					/* 0x37 = 55 */

#define u8ThmSensorInitIndex_1		ECMEM_U8(OEMRAM4+0xD5)
#define u8ThmSensorInitIndex_2		ECMEM_U8(OEMRAM4+0xD6)
#define u8Thermal_Id_Last           ECMEM_U8(OEMRAM4+0xD7)
#define u8Thm_Shutdown_Cnt			ECMEM_U8(OEMRAM4+0xD8)
#define u8Thm_Shutdown_Temp			ECMEM_U8(OEMRAM4+0xD9)
#define u16SBC_InCurr    	    	ECMEM_U16(OEMRAM4+0xDA)	/* (app) Charger Input Current */

/* ### 0x04DC ~ 0x04EF ###
 * Device Control Variable
 */
#define u8Brightness 			    ECMEM_U8(OEMRAM4+0xDC)	/* brightness */
#define u8Brightness_Adj 		    ECMEM_U8(OEMRAM4+0xDD)	/* brightness adjust buffer */
#define u16SSD_PLN_PSW_Timer        ECMEM_U16(OEMRAM4+0xDE)

/* Free 0x04E0 */
#if (HP_TWO_STEPS_RESET_TIMER)
	#define u8PwrBtn_ReleaseTimer	ECMEM_U8(OEMRAM4+0xE1)
	#define PWR_BTN_RELEASE_TIME	50		/* timebase: 10ms */

	#define u8HP_2nd_Reset_Time_Flag	ECMEM_U8(OEMRAM4+0xE2)
	#define FIRST_RESET_TIMER_SET 		BIT0	/* 1: */
	#define FIRST_RESET_TIMER_SET_DONE  BIT1 	/* 1: */
	#define SECOND_RESET_TIMER_SET  	BIT2	/* 1: */
	#define SECOND_RESET_TIMER_SET_DONE BIT3 	/* 1: */

	#define HP_TWO_STEPS_RESET_TIMER_BRAM_ADDR	54
	#define DEFAULT_RESET_WDT_TIME				0x07	/* set WDT 1 reset counter as 11-second */
	#define SECOND_SEGMENT_RESET_WDT_TIME		0x02	/* set WDT 1 reset counter as 6-second */
	#define BRAM_SET_SIGNATURE					0x55
	#define BRAM_CLR_SIGNATURE					0x00
#else
	/* Free 0x04E1 */
	#define u8HP_2nd_Reset_Time_Flag	ECMEM_U8(OEMRAM4+0xE2)
	#define FIRST_RESET_TIMER_SET 		BIT0	/* 1: */
	#define FIRST_RESET_TIMER_SET_DONE  BIT1 	/* 1: */
	#define SECOND_RESET_TIMER_SET  	BIT2	/* 1: */
	#define SECOND_RESET_TIMER_SET_DONE BIT3 	/* 1: */

	#define HP_TWO_STEPS_RESET_TIMER_BRAM_ADDR	54
	#define DEFAULT_RESET_WDT_TIME				0x07	/* set WDT 1 reset counter as 11-second */
	#define SECOND_SEGMENT_RESET_WDT_TIME		0x00	/* set WDT 1 reset counter as 4-second */
	#define BRAM_SET_SIGNATURE					0x55
	#define BRAM_CLR_SIGNATURE					0x00
#endif /* (HP_TWO_STEPS_RESET_TIMER) */
/* Free 0x04E3 */
#define u16DisPwrBtn_Time       	ECMEM_U16(OEMRAM4+0xE4)
#define	u8Thm_Lid_Prochot_On	    ECMEM_U8(OEMRAM4+0xE6)
#define u8Thm_Lid_Prochot_Off  	    ECMEM_U8(OEMRAM4+0xE7)

typedef struct _ANX_74xx_CTL
{
	UINT8   Anx74xx_Fail;           /* 0x00 - ACPI EC SMBUS Protocol register */	/*[0x04E8]*/
	UINT8   Anx74xx_Cmd;            /* 0x01 - ACPI EC SMBUS Status register */		/*[0x04E9]*/
	UINT8   Anx74xx_Index;          /* 0x02 - ACPI EC SMBUS Address register */		/*[0x04EA]*/
	UINT8   Anx74xx_Data[4];        /* 0x03 - ACPI EC SMBUS Command register */		/*[0x04EE:0x04EB]*/
} U_ANX_74xx_CTL;
#define uANX_74xx_CTL          		(*((U_ANX_74xx_CTL *)(OEMRAM4+0xE8)))
#define u8Anx74xx_Fail_Times		uANX_74xx_CTL.Anx74xx_Fail
#define u8Anx74xx_Cmd				uANX_74xx_CTL.Anx74xx_Cmd
#define u8Amx7484_Index				uANX_74xx_CTL.Anx74xx_Index
#define ANX74XX_DATA				uANX_74xx_CTL.Anx74xx_Data

/* Free 0x04EF */

/* ### 0x04F0 ~ 0x04FF ###
 * Keybaord Back-Light Control Variable
 */
#define u8FourZoneKBBLMode1         ECMEM_U8(OEMRAM4+0xF0)
#define u8FourZoneKBBLMode2         ECMEM_U8(OEMRAM4+0xF1)
#define Backlight_Off               0x00
#define Backlight_Red               0x01
#define Backlight_Green             0x02
#define Backlight_Blue              0x03
#define Backlight_White             0x04

#define u8FourZoneKBBLTestMode      ECMEM_U8(OEMRAM4+0xF2)
#define u8MAX6958_Flag              ECMEM_U8(OEMRAM4+0xF3)
#define p80_init_sta1             	BIT0
#define p80_init_sta2             	BIT1
#define p80_init_sta1_err         	BIT2
#define p80_init_sta2_err         	BIT3

#define u16Thm_Lid_Shutdown_Time	ECMEM_U16(OEMRAM4+0xF4)
#define u16Thm_Lid_Shutdown_Cnt		ECMEM_U16(OEMRAM4+0xF6)
#define u8Thm_Lid_Shutdown_Temp		ECMEM_U8(OEMRAM4+0xF8)

#ifdef HWPM_DEFINE_DPL2
	#define u8Dynamic_PL2_Cnt		ECMEM_U8(OEMRAM4+0xF9)
#else
	/* Free 0x04F9 */
#endif
#define	u8LidDly_Ctrl_TS			ECMEM_U8(OEMRAM4+0xFA)
#define	u8LidDly_Ctrl_TP			ECMEM_U8(OEMRAM4+0xFB)
#define u8EVT_Status1         		ECMEM_U8(OEMRAM4+0xFC)
#define LPCReset           	        BIT0
#define HDMI_In            	        BIT1
#define Wait_PSW_Off       	        BIT2
#define Barrel_In       	        BIT3
#define EC_SW_Mirror       	        BIT4
//#define LID_QkDet       	        BIT5
#if (HP_NEW_ACIN_FLOW)
	#define GetBarrel_ID			BIT6
#else
	//#define LID_Qevent      	    BIT6
#endif
#define DummyFlag        		    BIT7

#define u8SIT_Value 				ECMEM_U8(OEMRAM4+0xFD) 	/* for Automation protocol */
#define	u8Shutter_Control	    	ECMEM_U8(OEMRAM4+0xFE)
#define cam_off                 	BIT0
#define cam_resend              	BIT1

#define	u8Shutter_Gatting_Time		ECMEM_U8(OEMRAM4+0xFF)

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 5 (0008:0500 ~ 0008:05FF)                                         */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
/*
 * 0x0500:0x053F - CPU Fan (Fan #1) and GPU Fan (Fan #2) Thermal Table Variable
 */
#define	u8CPUTbl_Fan1On_Step1   	ECMEM_U8(OEMRAM5+0x00)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1On_Step2   	ECMEM_U8(OEMRAM5+0x01)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1On_Step3   	ECMEM_U8(OEMRAM5+0x02)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1On_Step4  		ECMEM_U8(OEMRAM5+0x03)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1On_Step5   	ECMEM_U8(OEMRAM5+0x04)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1On_Step6   	ECMEM_U8(OEMRAM5+0x05)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1On_Step7   	ECMEM_U8(OEMRAM5+0x06)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1On_Step8   	ECMEM_U8(OEMRAM5+0x07)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2On_Step1 		ECMEM_U8(OEMRAM5+0x08)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2On_Step2 		ECMEM_U8(OEMRAM5+0x09)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2On_Step3 		ECMEM_U8(OEMRAM5+0x0A)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2On_Step4 		ECMEM_U8(OEMRAM5+0x0B)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2On_Step5 		ECMEM_U8(OEMRAM5+0x0C)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2On_Step6 		ECMEM_U8(OEMRAM5+0x0D)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2On_Step7 		ECMEM_U8(OEMRAM5+0x0E)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2On_Step8 		ECMEM_U8(OEMRAM5+0x0F)	/* (app) Thermal Table */

#define	u8CPUTbl_Fan1Off_Step1  	ECMEM_U8(OEMRAM5+0x10)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1Off_Step2  	ECMEM_U8(OEMRAM5+0x11)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1Off_Step3  	ECMEM_U8(OEMRAM5+0x12)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1Off_Step4  	ECMEM_U8(OEMRAM5+0x13)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1Off_Step5  	ECMEM_U8(OEMRAM5+0x14)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1Off_Step6  	ECMEM_U8(OEMRAM5+0x15)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1Off_Step7  	ECMEM_U8(OEMRAM5+0x16)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1Off_Step8  	ECMEM_U8(OEMRAM5+0x17)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2Off_Step1 		ECMEM_U8(OEMRAM5+0x18)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2Off_Step2 		ECMEM_U8(OEMRAM5+0x19)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2Off_Step3 		ECMEM_U8(OEMRAM5+0x1A)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2Off_Step4 		ECMEM_U8(OEMRAM5+0x1B)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2Off_Step5		ECMEM_U8(OEMRAM5+0x1C)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2Off_Step6 		ECMEM_U8(OEMRAM5+0x1D)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2Off_Step7 		ECMEM_U8(OEMRAM5+0x1E)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2Off_Step8		ECMEM_U8(OEMRAM5+0x1F)	/* (app) Thermal Table */

#define	u8CPUTbl_Fan1RPM_Step1 		ECMEM_U8(OEMRAM5+0x20)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1RPM_Step2 		ECMEM_U8(OEMRAM5+0x21)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1RPM_Step3 		ECMEM_U8(OEMRAM5+0x22)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1RPM_Step4 		ECMEM_U8(OEMRAM5+0x23)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1RPM_Step5 		ECMEM_U8(OEMRAM5+0x24)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1RPM_Step6 		ECMEM_U8(OEMRAM5+0x25)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1RPM_Step7 		ECMEM_U8(OEMRAM5+0x26)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan1RPM_Step8 		ECMEM_U8(OEMRAM5+0x27)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2RPM_Step1 		ECMEM_U8(OEMRAM5+0x28)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2RPM_Step2 		ECMEM_U8(OEMRAM5+0x29)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2RPM_Step3 		ECMEM_U8(OEMRAM5+0x2A)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2RPM_Step4 		ECMEM_U8(OEMRAM5+0x2B)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2RPM_Step5 		ECMEM_U8(OEMRAM5+0x2C)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2RPM_Step6 		ECMEM_U8(OEMRAM5+0x2D)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2RPM_Step7 		ECMEM_U8(OEMRAM5+0x2E)	/* (app) Thermal Table */
#define	u8CPUTbl_Fan2RPM_Step8 		ECMEM_U8(OEMRAM5+0x2F)	/* (app) Thermal Table */

#define	u8Fan1RPM_H 		    	ECMEM_U8(OEMRAM5+0x30)	/* (app) Fan1 Speed */
#define	u8Fan1RPM_L 		    	ECMEM_U8(OEMRAM5+0x31)	/* (app) Fan1 Speed */
#define	u8Fan2RPM_H					ECMEM_U8(OEMRAM5+0x32)	/* (app) Fan2 Speed */
#define	u8Fan2RPM_L					ECMEM_U8(OEMRAM5+0x33)	/* (app) Fan2 Speed */
#define	u8Fan1_CPUTbl_RPM			ECMEM_U8(OEMRAM5+0x34)
#define	u8Fan1_VGATbl_RPM			ECMEM_U8(OEMRAM5+0x35)
#define	u8Fan1_Level				ECMEM_U8(OEMRAM5+0x36)
#define	u8Fan2_Level				ECMEM_U8(OEMRAM5+0x37)
#define	u8Fan1_Temp	        		ECMEM_U8(OEMRAM5+0x38)
#define	u8Fan2_Temp	        		ECMEM_U8(OEMRAM5+0x39)
#define	u8CPU_Dbg_Temp	        	ECMEM_U8(OEMRAM5+0x3A)	/* (app) CPU Debug Temperature */
#define	u8GPU_Dbg_Temp	        	ECMEM_U8(OEMRAM5+0x3B)	/* (app) GPU Debug Temperature */
#define	u8Fan1_FullOn_Time			ECMEM_U8(OEMRAM5+0x3C)
#define	u8Fan2_FullOn_Time			ECMEM_U8(OEMRAM5+0x3D)
#define	u8Thermistor2_Dbg_Temp		ECMEM_U8(OEMRAM5+0x3E)	/* (app) Local Sensor #2 Debug Temperature */
#define	u8Fan1_Dbg_RPM				ECMEM_U8(OEMRAM5+0x3F)	/* (app) Fan #1 Debug RPM */

/* ### 0x0540 ~ 0x057F ###
 * PECI Control Falg Variable
 */
typedef struct _PECI_Data
{
	UINT8 u8Read_Buf[16];       	/* [0x4F:0x40] - PECI_ReadBuffer[16] */
	UINT8 u8Write_Buf[16];      	/* [0x5F:0x50] - PECI_WriteBuffer[16] */
	UINT8 u8Byte_CRC;				/* 0x60 - PECI CRC */
	UINT8 u8byte_CC;				/* 0x61 - PECI CC */
	UINT8 u8Addr_Buf[4];         	/* [0x65:0x62] - PECI_PNPCFG_Addr[4] */
} U_PECI_Data;
#define uPECI_Data              	(*((U_PECI_Data *)(OEMRAM5+0x40)))
#define PECI_ReadBuffer      		uPECI_Data.u8Read_Buf
#define PECI_WriteBuffer     		uPECI_Data.u8Write_Buf
#define PECI_Crc8               	uPECI_Data.u8Byte_CRC
#define PECI_CompleteCode       	uPECI_Data.u8byte_CC
#define PECI_PNPCFG_Addr   	    	uPECI_Data.u8Addr_Buf

#define u16PECI_RDPL1           	ECMEM_U16(OEMRAM5+0x66)	/* (app) Intel PL1 / AMD SPL */
#define u8PECI_RDPL1_Tau        	ECMEM_U8(OEMRAM5+0x68)
/* Free 0x0569 */
#define u16PECI_RDPL2           	ECMEM_U16(OEMRAM5+0x6A)	/* (app) Intel PL2 / AMD sPPT */
#define u16PECI_WRPL2_Watt      	ECMEM_U16(OEMRAM5+0x6C)
#define u16PECI_PL2Max          	ECMEM_U16(OEMRAM5+0x6E)
#define u16PECI_PL1TDP          	ECMEM_U16(OEMRAM5+0x70)
#define u8PECI_PowerUnit        	ECMEM_U8(OEMRAM5+0x72)
#define u8PECI_EnergyUnit       	ECMEM_U8(OEMRAM5+0x73)
#define u8PECI_TimeUnit         	ECMEM_U8(OEMRAM5+0x74)
#define u8PECI_PL1Time          	ECMEM_U8(OEMRAM5+0x75)
/* Free 0x0576 ~ 0x057A */
#define u8PECI_Cal_EnergyTime   	ECMEM_U8(OEMRAM5+0x7B)
#define u32PECI_Error_Count     	ECMEM_U32(OEMRAM5+0x7C)

typedef struct _PECI_Stress
{
	UINT8 u8Data_Buf[32];       	/* PECI_Stress_Buf[32] 0x80-0x9F */
} U_PECI_Stress;
#define uPECI_Stress           	 	(*((U_PECI_Stress *)(OEMRAM5+0x80)))
#define PECI_Stress_Buf		    	uPECI_Stress.u8Data_Buf
#define F_PSB_REP_CYCLE0        	0
#define F_PSB_REP_CYCLE1        	1
#define F_PSB_REP_CYCLE2        	2
#define F_PSB_REP_CYCLE3        	3
#define F_PSB_REP_INTERVAL      	4	/* 10ms timer base */
#define F_PSB_STOP_ON_ERROR     	5
#define F_PSB_CLIENT_ADDR       	6
#define F_PSB_WRITE_LEN         	7
#define F_PSB_READ_LEN          	8
#define F_PSB_CMD_SPEC_DATA     	9
#define F_PSB_CmdCode           	F_PSB_CMD_SPEC_DATA

#define u8PSB_Timer             	ECMEM_U8(OEMRAM5+0xA0)
#define u8PSB_Cmd_Status            ECMEM_U8(OEMRAM5+0xA1)
#define SrvPECIStress               BIT0	/* 1:IR init OK */

#define u16PECI_Task_Time  	    	ECMEM_U16(OEMRAM5+0xA2)
#define u32PSB_Repeat_Cycle   		ECMEM_U32(OEMRAM5+0xA4)
#define u8PSB_Rep_Interval_Time		ECMEM_U8(OEMRAM5+0xA8)
#define u8PSB_RDBuf_Index	    	ECMEM_U8(OEMRAM5+0xA9)
#define u16Dynamic_Watts 			ECMEM_I16(OEMRAM5+0xAA)
#define u8PECI_Error_Time	    	ECMEM_U8(OEMRAM5+0xAC)
#define u8PECI_Power_Step			ECMEM_U8(OEMRAM5+0xAD)	/* (app) PECI power control step */

#define u8T_FAN_OVERRIDE_ON_TEMP	ECMEM_U8(OEMRAM5+0xAE)
#define u8T_FAN_OVERRIDE_OFF_TEMP	ECMEM_U8(OEMRAM5+0xAF)

/* ### 0x05B0 ~ 0x05BF ###
 * shutdown cause array
 */
typedef struct _Shutdown_Code
{
	UINT8 u8Data_Buf[8];        	/* [0xB7:0xB0] - shutdown code array */
	UINT8 u8Rtc_Data_Buf[8];       	/* [0xBF:0xB8] - RTC shutdown code array */
} U_Shutdown_Code;
#define uShutdown_Code          	(*((U_Shutdown_Code *)(OEMRAM5+0xB0)))	/* (app) shutdown code */
#define	ShutDnArray					uShutdown_Code.u8Data_Buf
#define RTC_Shutdown_Code			uShutdown_Code.u8Rtc_Data_Buf
#define ShutdownArraySize			8

/* ### 0x05C0 - 0x05CF ###
 * For 90A & 90B Debug Message
 */
#define u16Target_RPM1				ECMEM_U16(OEMRAM5+0xC0)
#define u16Target_RPM2				ECMEM_U16(OEMRAM5+0xC2)
#define u16Target_0P8_RPM1	    	ECMEM_U16(OEMRAM5+0xC4)	/* 80% of target rpm */
#define u16Target_0P8_RPM2	    	ECMEM_U16(OEMRAM5+0xC6) /* 80% of target rpm */
#define u8Fan_Error_Time			ECMEM_U8(OEMRAM5+0xC8)
#define u8FanSpeed_Error_Time		ECMEM_U8(OEMRAM5+0xC9)
#define u8Fan_QuickStart_Status     ECMEM_U8(OEMRAM5+0xCA)
#define Fan_QuickStart_Enable       BIT7

#define u8Fan_Status                ECMEM_U8(OEMRAM5+0xCB)
#define Fan1_Stall                  BIT0
#define Fan1_Not_Reach_Target_Speed BIT1
#define Fan2_Stall                  BIT4
#define Fan2_Not_Reach_Target_Speed BIT5

#define u8Fan_LogLock				ECMEM_U8(OEMRAM5+0xCC)
#define u8Fan1_Max_Speed          	ECMEM_U8(OEMRAM5+0xCD)
#define u8Fan2_Max_Speed          	ECMEM_U8(OEMRAM5+0xCE)
#define u8APU_Z_State				ECMEM_U8(OEMRAM5+0xCF)

#define u8T_FAN_OVERRIDE_ON_TEMP_Lidon	ECMEM_U8(OEMRAM5+0xD0)
#define u8T_FAN_OVERRIDE_OFF_TEMP_Lidon	ECMEM_U8(OEMRAM5+0xD1)

/* ### 0x05D2 ~ 0x05DF ###
 * G-sensor Control Variables
 */
#ifdef HP_GSENSOR
	/* OEMRAM5 Offset 0xD0 ~ 0xDF For OEM G-Sensor function */
	#define u8GS_OutX  				ECMEM_I8(OEMRAM5+0xD0)	/* (app) G-sensor X */
	#define u8GS_OutY  				ECMEM_I8(OEMRAM5+0xD1)	/* (app) G-sensor Y */
	#define u8GS_OutZ  				ECMEM_I8(OEMRAM5+0xD2)	/* (app) G-sensor Z */
	#define u8GS_Move1Dbc           ECMEM_U8(OEMRAM5+0xD3)	/* (app) G-sensor Move 1 */
	#define u8GS_Move2Dbc           ECMEM_U8(OEMRAM5+0xD4)	/* (app) G-sensor Move 2 */
	#define u8GS_OffsetIndex        ECMEM_U8(OEMRAM5+0xD5)
	#define u8GS_Bx_Threshold       ECMEM_U8(OEMRAM5+0xD6)	/* (app) G-sensor Bx Threshold */
	#define u8GS_INT2_SRC           ECMEM_U8(OEMRAM5+0xD7)	/* (app) G-sensor Interrupt #2 Source */
	#define u8GS_IntDbc             ECMEM_U8(OEMRAM5+0xD8)	/* (app) G-sensor Interrupt Debounce */
	#define u8GS_Mobile_Time        ECMEM_U8(OEMRAM5+0xD9)
	#define u8GS_Mobile2Desktop_Time    ECMEM_U8(OEMRAM5+0xDA)
	#define u8GS_ColBack2Norm_Time  ECMEM_U8(OEMRAM5+0xDB)	/* (app) G-sensor Col Black to Normal Time */
	#define u8GS_QuiBack2Norm_Time  ECMEM_U8(OEMRAM5+0xDC)
	#define u8GS_Col_PSV            ECMEM_U8(OEMRAM5+0xDD)
	#define u8GS_Sys_PSV            ECMEM_U8(OEMRAM5+0xDE)
	#define u8GS_10M_Avg_Temp       ECMEM_U8(OEMRAM5+0xDF)
#else
	/* Free 0x05D0 ~ 0x05DF */
#endif

/* ### 0x05E0 ~ 0x05F7 ###
 * OEM GPU thermal function
 */
#if (AMD_THERMAL_SUPPORT)
#define u16GPU_Process_Time     	ECMEM_U16(OEMRAM5+0xE0)
#define u16GPU_HWPG_Fail_Time   	ECMEM_U16(OEMRAM5+0xE2)

typedef struct _AMD_GPU_Data
{
	UINT8 u8Data_Buf[4];        	/* [0xE7:0xE4] - GPU temperature average */
} U_AMD_GPU_Data;
#define uAMD_GPU_Data           	(*((U_AMD_GPU_Data *)(OEMRAM5+0xE4)))
#define AMD_GPU_Temp_Buf			uAMD_GPU_Data.u8Data_Buf
#endif

#if (FAN_NOISE_SIGNAL_SUPPORT)
	#define EXP_SPEED_CHECK_MAX_TIME	20 	/* Timebase: 100ms */

	#define u8FanLevel_Last			ECMEM_U8(OEMRAM5+0xE8)
	#define u8Fan1_ImpactScore		ECMEM_U8(OEMRAM5+0xE9)
	#define u8Fan1_ImpactScore_Last	ECMEM_U8(OEMRAM5+0xEA)
	#define u8Fan1_ExpSpeed_Time 	ECMEM_U8(OEMRAM5+0xEB)
	#define u16Fan1_ExpSpeed		ECMEM_U16(OEMRAM5+0xEC)
	#define u16Fan1_ExpSpeed_Last	ECMEM_U16(OEMRAM5+0xEE)
#endif

#define u8Thermistor3_Dbg_Temp		ECMEM_U8(OEMRAM5+0xF0)
#define Thermal62368Status			ECMEM_U8(OEMRAM5+0xF1)
#define Trigger62368SetWatt     	BIT0
#define u8Thermistor4_Dbg_Temp		ECMEM_U8(OEMRAM5+0xF2)

#define u8Thm_Lid_S4_Temp				ECMEM_U8(OEMRAM5+0xF3)
#define u16Thm_Lid_S4_Time				ECMEM_U16(OEMRAM5+0xF4)
#define u16Thm_Lid_S4_Cnt				ECMEM_U16(OEMRAM5+0xF6)

/* ### 0x05F8 ~ 0x05FF ###
 * OEM G-Sensor function
*/
#ifdef HP_GSENSOR // NEED TO CHECK
	#define GS_OutX_Buf				ECMEM_PI8(OEMRAM5+0xF8)	/*GS_OutX_Buf[10] : G-sensor data*/
	//#define GS_CalX				ECMEM_I8(OEMRAM5+0xF9)
	/* Free 0x05EA ~ 0x05 */
	#define u8GS_Min_X				ECMEM_I8(OEMRAM5+0xFB)
	#define u8GS_Max_X				ECMEM_I8(OEMRAM5+0xFC)
	#define u8GS_Avg_X				ECMEM_I8(OEMRAM5+0xFD)	/* (app) G-sensor Average X */
	#define	u8GS_X_Time  			ECMEM_U8(OEMRAM5+0xFE)
	//#define 	u8GS_Debug				ECMEM_U8(OEMRAM5+0xFF)
#endif

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 6 (0008:0600 ~ 0008:06FF) : by project use                        */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/


/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 7 (0008:0700 ~ 0008:07FF)                                         */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
//#ifdef HP_GAMING_EXT_MCU_KEYBOARD
typedef enum
{
	MCUKB_FSM_Idle = 0x00,				/* 0x00 */
	MCUKB_FSM_rd_Status,				/* 0x01 */
	MCUKB_FSM_wr_SystemStatus,			/* 0x02 */
	MCUKB_FSM_rd_SystemStatus,			/* 0x03 */
	MCUKB_FSM_wr_KeyboardType,			/* 0x04 */
	MCUKB_FSM_rd_KeyboardType,			/* 0x05 */
	MCUKB_FSM_wr_Control,				/* 0x06 */
	MCUKB_FSM_rd_Control,				/* 0x07 */
} eMCUKB_FSM;

#define u8MCUKB_FSM					ECMEM_U8(OEMRAM7+0x00)
#define u8MCUKB_RunMode				ECMEM_U8(OEMRAM7+0x01)
#define u8MCUKB_Status				ECMEM_U8(OEMRAM7+0x02)
#define u8BKMCUKB_Status			ECMEM_U8(OEMRAM7+0x03)
#define u8MCUSys_Status				ECMEM_U8(OEMRAM7+0x04)
#define b0MS_State					BIT0
#define b1S4_S5_State				BIT4
#define u8RdMCUSys_Status			ECMEM_U8(OEMRAM7+0x05)
#define u8MCUKB_Type				ECMEM_U8(OEMRAM7+0x06)
#define u8RdMCUKB_Type				ECMEM_U8(OEMRAM7+0x07)
#define u8MCUControl_Status			ECMEM_U8(OEMRAM7+0x08)
#define b0Action_Key_Mode			BIT0
#define b1KB_Scan_Enable			BIT1
#define b4ACPI_Mode_Enable			BIT4
#define b5HP_Diag_Mode				BIT5
#define b6Win_Lock_Enable			BIT6
#define b7Factory_Mode				BIT7

#define u8RdMCUControl_Status		ECMEM_U8(OEMRAM7+0x09)

#define u8MCUKB_MISC1				ECMEM_U8(OEMRAM7+0x0A)
#define MCUKB_UpdateSysSts			BIT0
#define MCUKB_UpdateControl			BIT1
#define MCUKB_UpdateKBType			BIT2

#define MCUKB_Reset					BIT7
#define u8MCUKB_RepeatCnt			ECMEM_U8(OEMRAM7+0x0B)

#define u8MCUKB_ResetCnt			ECMEM_U8(OEMRAM7+0x0C)

typedef struct _USB_KBC
{
	UINT8 uKBMFW_Ver[4];    		/* [0x710:0x713] - MCU FW version  */
	UINT8 uKBWR_DATA[2];    		/* [0x714:0x715] - MCU Write Buffer */
	UINT8 uKBRD_DATA[2];			/* [0x716:0x717] - MCU Read Buffer */
} U_USB_KBC;
#define uUSB_KBC          			(*((U_USB_KBC *)(OEMRAM7+0x10)))
#define KBMFW_Ver          			uUSB_KBC.uKBMFW_Ver
#define KBWR_DATA          			uUSB_KBC.uKBWR_DATA
#define KBRD_DATA          			uUSB_KBC.uKBRD_DATA

#define u8MCU_FW_RST_counter		ECMEM_U8(OEMRAM7 + 0x18)
#define u8MCU_FW_counter			ECMEM_U8(OEMRAM7 + 0x19)
#define u8MCU_FW_counter1			ECMEM_U8(OEMRAM7 + 0x1A)
#define u8MCU_FW_counter2			ECMEM_U8(OEMRAM7 + 0x1B)
#define u8MCU_Any_keyexist			ECMEM_U8(OEMRAM7 + 0x1C)
//#endif	/* end of (HP_GAMING_EXT_MCU_KEYBOARD) */

/* Free 0x0720 ~ 0x077F */

#ifdef HP_25C1_BATTERY_CHANGED
typedef struct _BAT_DATA_LAST
{
	UINT8 u8Data_Buf[48];
	/* [008F:0080] - Battery CT Label */
	/* [00AF:0090] - Battery Manufactor */
} uBAT_DATA_LAST;
#define uBAT_DATA_LAST          	(*((uBAT_DATA_LAST *)(OEMRAM7+0x80)))
#define	u8HP_BAT1_DATA				uBAT_DATA_LAST.u8Data_Buf
#define u8HP_BAT1_INDEX				ECMEM_U8(OEMRAM7+0xB0)
#define u8BAT1_CHD_ID0				ECMEM_U8(OEMRAM7+0xB1)
#define u8BAT1_CHD_ID1				ECMEM_U8(OEMRAM7+0xB2)
#define u8BAT1_CHD_ID2				ECMEM_U8(OEMRAM7+0xB3)
#endif
/* Free 0x07B4 ~ 0x07B7 */

#if (HOST_OBF_WA)
	#define u8HOST_OBF_CHK_TIMER	ECMEM_U8(OEMRAM7+0xB8)
	#define u8HOST_OBF_RST_TIMER	ECMEM_U8(OEMRAM7+0xB9)
#endif
#define u8LID_WAKE_Debug			ECMEM_U8(OEMRAM7+0xBA)
#define lid_wake_enable				BIT0
#define lid_wake_driver				BIT1
#define lid_wake_on					BIT2
#define lid_wake_auto				BIT3
#define lid_wake_close				BIT4
#define lid_wake_bat_lo				BIT5
#define lid_wake_pwrsw				BIT6
#define lid_wake_pwrseq				BIT7
#define u8GPU_D_Cause				ECMEM_U8(OEMRAM7+0xBB)
#define u8PD_DP_Notify_Delay		ECMEM_U8(OEMRAM7+0xBC)
/* Free 0x07BD ~ 0x07BF */

/* EC Monitor v3 support read SPL/sPPt/fPPT/P3T */
#define apml_pwr_data_Cmd30_SPL		ECMEM_U8(OEMRAM7+0xC0)
#define apml_pwr_data_Cmd31_fPPT	ECMEM_U8(OEMRAM7+0xC1)
#define apml_pwr_data_Cmd32_sPPT	ECMEM_U8(OEMRAM7+0xC2)
#define apml_pwr_data_Cmd3B_APU_Only	ECMEM_U8(OEMRAM7+0xC3)
#define apml_pwr_data_Cmd3C_P3T			ECMEM_U8(OEMRAM7+0xC4)
#define apml_pwr_data_Cmd35_TDC			ECMEM_U8(OEMRAM7+0xC5)
#define apml_pwr_data_Cmd36_EDC			ECMEM_U8(OEMRAM7+0xC6)
/* Free 0x07C7 */
#define u8PMIC_MPS_Id				ECMEM_U8(OEMRAM7+0xC8)
/* Free 0x07C9 ~ 0x07CC */
//#define u8PLN_Off_Timer				ECMEM_U8(OEMRAM7+0xCD)
//#define u8SSD1_On_Timer				ECMEM_U8(OEMRAM7+0xCE)
//#define u8SSD2_On_Timer				ECMEM_U8(OEMRAM7+0xCF)

/*
 */
typedef struct _SYS_AVG_I
{
	UINT8 u8Data_Buf[16];   		/* [0xDF:0xD0] - u8SYSI_Avg_Buf[16] : 16 bytes */
} U_SYS_AVG_I;
#define uSYSI_Avg               	(*((U_SYS_AVG_I *)(OEMRAM7+0xD0)))
#define	u8SYSI_Avg_Buf				uSYSI_Avg.u8Data_Buf

/* [FF:F0] - Backward Compatibile to IT5570 */
#define	u16Fan1_Speed    			ECMEM_U16(OEMRAM7+0xF0)
#define u16Fan2_Speed           	ECMEM_U16(OEMRAM7+0xF2)
#define u16Barrel_Volt				ECMEM_U16(OEMRAM7+0xF4)
#define u16Barrel_Curr				ECMEM_U16(OEMRAM7+0xF6)
#define u16Barrel_Watt				ECMEM_U16(OEMRAM7+0xF8)
#define u16fPPT_Watt				ECMEM_U16(OEMRAM7+0xFA)
#define u16BAT1_FCC_DEBUG			ECMEM_U16(OEMRAM7+0xFC)	/* Add debug ram HP_BLT_LCAP_DEBUG to battery low temp and cap testing */
/* Free 0x07FE ~ 0x07FF */

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 8 (0008:0800 ~ 0008:08FF)                                         */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
/* Free 0x0800 */
#define Test_RAM1       			ECMEM_U8(OEMRAM8+0x01)
#define Test_RAM2       			ECMEM_U8(OEMRAM8+0x02)
#define Test_RAM3       			ECMEM_U8(OEMRAM8+0x03)
#define Test_RAM4       			ECMEM_U8(OEMRAM8+0x04)
#define Test_RAM5       			ECMEM_U8(OEMRAM8+0x05)
#define Test_RAM6       			ECMEM_U8(OEMRAM8+0x06)
#define Test_RAM7       			ECMEM_U8(OEMRAM8+0x07)
#define Test_RAM8       			ECMEM_U8(OEMRAM8+0x08)
#define Test_RAM9       			ECMEM_U8(OEMRAM8+0x09)
#define Test_RAMA       			ECMEM_U8(OEMRAM8+0x0A)
#define Test_RAMB       			ECMEM_U8(OEMRAM8+0x0B)
#define Test_RAMC       			ECMEM_U16(OEMRAM8+0x0C)
#define Test_RAME       			ECMEM_U16(OEMRAM8+0x0E)

/* ### 0x0810 ~ 0x081F ###
 * AMD Over Power/Current/Temperature Limit Step Control Variable Location
 */
#define u8OCP_Peak_Time				ECMEM_U8(OEMRAM8+0x10)
#define u8Throttle_Cause  			ECMEM_U8(OEMRAM8+0x11)	/* (app) Throttle Cause */
/* Q-Event for system throttle */
#define throttle_bat_otp_on			0x01
#define throttle_ac_ocp_on      	0x02
#define throttle_bat_ocp_on     	0x03
#define throttle_bat_ocp_peak_on   	0x04
#define throttle_ac_ocp_peak_on    	0x06
#define throttle_bat_otp_off       	0x10
#define throttle_ac_ocp_off       	0x20
#define throttle_bat_ocp_off      	0x30

#define u16OCP_Peak_Value			ECMEM_U16(OEMRAM8+0x12)	/* (app) Peak Value of Over Current Protect */
#define u16AC_Ocp_Peak				ECMEM_U16(OEMRAM8+0x14)
#define u8OCP_Thm_Off_Time			ECMEM_U8(OEMRAM8+0x16)
#define u8OCP_Thm_On_Time			ECMEM_U8(OEMRAM8+0x17)
#define u8OCP_Thm_Abnormal_Time		ECMEM_U8(OEMRAM8+0x18)
#define u8CPU_Prochot_Cause         ECMEM_U8(OEMRAM8+0x19)	/* (app) CPU PROCHOT Cause  */
#define CPU_OCP_Peak               	BIT0
#define GPU_OCP_On               	BIT1
#define CPU_Temp_On           		BIT2
#define Thermistor_On        		BIT3
//#define PL1_Wr_Fail               BIT4
//#define PL2_Write                 BIT5
#define AC_DC_Event                 BIT6
#define Safety_62368                BIT7

/* Free 0x081A */
#define u8OCP_DPLX					ECMEM_U8(OEMRAM8+0x1B)
#define u8OCP_DPLX_MIN				ECMEM_U8(OEMRAM8+0x1C)
/* Free 0x081D */
#define u8OTP_DPLX					ECMEM_U8(OEMRAM8+0x1E)
#define u8OTP_DPLX_MIN				ECMEM_U8(OEMRAM8+0x1F)

/* Free 0x0820 */
#define u8SYS_DPLX					ECMEM_U8(OEMRAM8+0x21)
#define u8SYS_DPLX_MIN				ECMEM_U8(OEMRAM8+0x22)
/* Free 0x0823 */
#define u8BATLT_DPLX				ECMEM_U8(OEMRAM8+0x24)
#define u8BATLT_DPLX_MIN			ECMEM_U8(OEMRAM8+0x25)
#define u16ELT_Watt					ECMEM_U16(OEMRAM8+0x26)
#define u8GPU_Prochot_Cause			ECMEM_U8(OEMRAM8+0x28)
#define GPU_AC_TO_DC				BIT0
#define GPU_Over_Temp				BIT1
#define GPU_OCP_Peak				BIT2
//#define GPU_Thermistor_On			BIT3
#define GPU_Safety_62368_On			BIT4
//#define GPU_OCP_On				BIT5
#define GPU_BAT_OTP_ON				BIT7

#define u8PState_Table_Id			ECMEM_U8(OEMRAM8+0x29)
#define PState_Cmd_86H				0x00
#define PState_WrECRAM_95H			0x01
#define PState_ACIn					0x02
#define PState_ACOut				0x03
#define PState_ACId					0x04
#define PState_OGHChange			0x05
#define PState_SxS0					0x06
#define PState_S0S5					0x07
#define PState_Reboot				0x08
#define PState_PECI_Init			0x09
#define PState_NV_Status			0x0A
#define PState_Factory_Mode			0x0B
#define PState_LPCRST				0x0C
#ifdef SUP_AMD_CPU_ID
	#define PState_WrECRAM_53H		0x0D
#endif
#if (PLATFORM_ID == AMD_PLATFORM)
	#define PState_BATIn			0x0E
	#define PState_BATOut			0x0F
#endif

#ifdef SUP_PROT_NVDC
	#define PState_Prot_NVDC_En		0xA0
	#define PState_Prot_NVDC_Dis	0xA1
#endif
#ifdef PLATFORM_OCP_SUPPORT
	#define PState_BatChange		0xB0
#endif
#ifdef SUP_Reload_PLx_Delay_AC
	#define PState_ACIn_Delay		0xB0
#endif
#ifdef SUP_Low_Power_OCP
	#define PState_ACDC_30			0xB1
	#define PState_ACDC_40			0xB2
#endif


#define u8DPLX_LAST					ECMEM_U8(OEMRAM8+0x2A)
/* Free 0x082B ~ 0x082F */

/* ### 0x0830 ~ 0x084F ###
 * AC Adapter Control Variable
 */
#define u32AC_Limit_Boost_On		ECMEM_U32(OEMRAM8+0x30)
#define u32ACLimit_BoostOff     	ECMEM_U32(OEMRAM8+0x34)
#define u32ACLimit_S5           	ECMEM_U32(OEMRAM8+0x38)
#if (HP_NEW_ACIN_FLOW)
	#define	u16Barrel_detect_Time 	ECMEM_U16(OEMRAM8+0x3C)
	#define	u8Redetect_Adp_Id		ECMEM_U8(OEMRAM8+0x3E)
#endif
/* Free 0x083F */

/* Free 0x0840 */
#define	u8ACIn_Delay				ECMEM_U8(OEMRAM8+0x41)	/* add de-bounce time 2.5 second */
#define u8PdAdp_MSGID_Time			ECMEM_U8(OEMRAM8+0x42)
#define u8Factory_MODS				ECMEM_U8(OEMRAM8+0x43)
#define MODS_ON						BIT0

#define u32PDAdp_Volt       		ECMEM_U32(OEMRAM8+0x44)
#define u32PDAdp_Curr	    		ECMEM_U32(OEMRAM8+0x48)
#define u8Auto_BBR_Delay			ECMEM_U8(OEMRAM8+0x4C)
#define	u8PD_BBR_Ctrl				ECMEM_U8(OEMRAM8+0x4D)
#define	u8TIUnConsPWRStatus			ECMEM_U8(OEMRAM8+0x4E)
#define SETP0	BIT0				// val =1
#define SETP1	BIT1				// val =2
/* Free 0x084F -  */

/*
 * 0x7F:0x50 : Battery Ship/Storage Mode Variable
 */
#define u8BSHP_WaitFinish			ECMEM_U8(OEMRAM8+0x50)
#define u8BSHP_WaitStopChg_Time		ECMEM_U8(OEMRAM8+0x51)
#define u8BSHP_StopChg_Time			ECMEM_U8(OEMRAM8+0x52)
#define u8BSHP_Wait_Time			ECMEM_U8(OEMRAM8+0x53)
#define u16BSHP_Complete_Time   	ECMEM_U16(OEMRAM8+0x54)
#define u16BSHP_LED_Time			ECMEM_U16(OEMRAM8+0x56)
#define u16SHIP_LED_Behavior 		ECMEM_U16(OEMRAM8+0x58)
#define u8SHIP_Nack_Time			ECMEM_U8(OEMRAM8+0x5A)
#define	u8STORAGE_MISC				ECMEM_U8(OEMRAM8+0x5B)
#define ModeByBatLow                BIT0
#define ModeByBatS0                 BIT1
#define ModeByBatS3Enter            BIT2
#define ModeByBatS3                 BIT3
#define Po66Cmd9E                   BIT4
#define Po68Cmd9E                   BIT5

#define u8SHIP_Index				ECMEM_U8(OEMRAM8+0x5C)
#define u8SHIP_HotKey				ECMEM_U8(OEMRAM8+0x5D)
#if (HP_LID_BAT_STORAGE_MODE)
	#define u16WakeSet_AutoStorage 	ECMEM_U16(OEMRAM8+0x5E)
	#define u8AutoStorage_Wake  	ECMEM_U8(OEMRAM8+0x60)
	#define u8SKU_ID_From_SPI 		ECMEM_U8(OEMRAM8+0x61)
#endif
#define	u8STORAGE_ReEnter		    ECMEM_U8(OEMRAM8+0x62)
#define u8BSHP_WakeS3_Time      	ECMEM_U8(OEMRAM8+0x63)  /* battery wake from S3 when battery will enter ship mode */
#define u8SHIP_EnterS3_Time     	ECMEM_U8(OEMRAM8+0x64)  /* Low battery to S3 when battery will enter ship mode */
#define u8BSHP_Start_Time       	ECMEM_U8(OEMRAM8+0x65)  /* battery ready to enter ship mode */
#define u8STORAGE_WakeS3_Time     	ECMEM_U8(OEMRAM8+0x66)  /* battery wake from S3 when battery will enter storage mode */
#define u8STORAGE_EnterS3_Time     	ECMEM_U8(OEMRAM8+0x67)  /* low battery to S3 when battery will enter storage mode */
#define u8STORAGE_Start_Time       	ECMEM_U8(OEMRAM8+0x68)  /* battery ready to enter storage mode */
#define u8SHP_Control_Hotkey 		ECMEM_U8(OEMRAM8+0x69)
#define u8SHIP_T12HR_Time	    	ECMEM_U8(OEMRAM8+0x6A)
/* Free 0x086B  */
#define u16SHIP_T5min_Time	    	ECMEM_U16(OEMRAM8+0x6C)
/* Free 0x086E ~ 0x086F  */

#ifdef HDMI_Retimer_FW_UPDATE
	#define	u8ANX_Step				ECMEM_U8(OEMRAM8+0x70)
	#define u8ANX_Delay				ECMEM_U8(OEMRAM8+0x71)
	#define u8ANX_Cnt				ECMEM_U8(OEMRAM8+0x72)
	#define u8ANX_Cnt2              ECMEM_U8(OEMRAM8+0x73)
	#define u8ANX_Err_Cnt           ECMEM_U8(OEMRAM8+0x74)
	#define u8ANX_Err_Cnt2          ECMEM_U8(OEMRAM8+0x75)
	#define u8ANX_STA               ECMEM_U8(OEMRAM8+0x76)
	#define u8ANX_DATA_STA          ECMEM_U8(OEMRAM8+0x77)
#endif
/* Free 0x0878 ~ 0x0879  */
#define	u8IR_Fail_Time				ECMEM_U8(OEMRAM8+0x7A)	/* (app) IR Read Fail Time */
#ifdef SUPPORT_ADAPTER_IN_AUTO_POWER_ON
	#define	u8DelayAutoPowerCnt		ECMEM_U8(OEMRAM8+0x7B)
#endif
/* Free 0x087C ~ 0x087F  */

/* ### 0x0880 ~ 0x088F ###
 * HP Connected Standby Control Variable
 */
#ifdef HP_CONNECTEDSTANDBY
	#define	u8Cs_Entry_LedOff               ECMEM_U8(OEMRAM8+0x80)
	#define	u8Cs_Exit_SyncRTC               ECMEM_U8(OEMRAM8+0x81)
	#define u16PanelOff_LEDOff_Time         ECMEM_U16(OEMRAM8+0x82)
	#define u8ECPowerDown_CurrentMode       ECMEM_U8(OEMRAM8+0x84)
	#define u8KernelDelay_PowerDownMode     ECMEM_U8(OEMRAM8+0x85)
	#define u8ECPowerDown_PeriodWakeUpTime  ECMEM_U8(OEMRAM8+0x86)
	#define u8EC_CSEntry_Delay              ECMEM_U8(OEMRAM8+0x87)
	#define u8OEMDelay_PowerDownMode        ECMEM_U16(OEMRAM8+0x88)
	#define u16CS_Wait_Thermal_Ready		ECMEM_U16(OEMRAM8+0x8A)
	/* Free 0x088C ~ 0x088F  */
#endif /* end of (HP_CONNECTEDSTANDBY) */

/* Free 0x0890 ~ 0x089F  */

/* ### 0x08A0 ~ 0x08C7 ###
 * PD Control Variable
 */
typedef struct _PD_Data
{
	UINT8 u8Data_Buf[4];        	/* [0xA3:0xA0] - PD_Data_Buf[4] : PD Temp buffer */
} U_PD_Data;
#define uPD_Data                	(*((U_PD_Data *)(OEMRAM8+0xA0)))
#define	PD_Data_Buf         		uPD_Data.u8Data_Buf

#define	u16AC_SYSI_HiLimit	    	ECMEM_U16(OEMRAM8+0xA4)	/* (app) SYS_I High Limit of AC */
#define	u16AC_SYSI_LoLimit	    	ECMEM_U16(OEMRAM8+0xA6)	/* (app) SYS_I Low Limit of AC */
#define	u16BAT1_OCP_HiLimit	    	ECMEM_U16(OEMRAM8+0xA8)	/* (app) SYS_I High Limit of DC */
#define	u16BAT1_OCP_LoLimit	    	ECMEM_U16(OEMRAM8+0xAA)	/* (app) SYS_I Low Limit of DC */
#define u8PDSwitch_LED_DelayTimer   ECMEM_U8(OEMRAM8+0xAC)
#define u8PDHighResolutionStatus    ECMEM_U8(OEMRAM8+0xAD)
#define NeedSetPD_0x51Reg           BIT0

#define	u8PD_Reset_Step		    	ECMEM_U8(OEMRAM8+0xAE)
#define u8PDO1_Retry_Time			ECMEM_U8(OEMRAM8+0xAF)

#define u8PDO2_Retry_Time			ECMEM_U8(OEMRAM8+0xB0)
#define u8PDO1_Retry_Delay			ECMEM_U8(OEMRAM8+0xB1)
#define u8PDO2_Retry_Delay			ECMEM_U8(OEMRAM8+0xB2)
#define	u8PD_TBT_Update_RST_Time	ECMEM_U8(OEMRAM8+0xB3)
#define	u8PD_SrvDone_Time       	ECMEM_U8(OEMRAM8+0xB4)
#define	u8Non_Send_BATCHG_Status    ECMEM_U8(OEMRAM8+0xB5)
#define PORT1_ADP                   BIT0
#define PORT2_ADP                   BIT1

/* Free 0x08B6~0x08B7  */
#define u8PD1_IRQ_Debounce     		ECMEM_U8(OEMRAM8+0xB8)
#define u8PD2_IRQ_Debounce      	ECMEM_U8(OEMRAM8+0xB9)
#define u8PL1_SPL_Change        	ECMEM_U8(OEMRAM8+0xBA)
#define u8PDMode_status         	ECMEM_U8(OEMRAM8+0xBB)
#define u8Host_PD_Ctrl_Debug 		ECMEM_U8(OEMRAM8+0xBC)
#define	u8PD_RomLess_Proc		    ECMEM_U8(OEMRAM8+0xBD)
#define PD_HasSPI					BIT0
#define PD2_HasSPI					BIT1
#define PD_Patching					BIT2
#define PD2_Patching				BIT3
#define PD_PatchOk					BIT4
#define PD2_PatchOk					BIT5
#define PD_PatchFail				BIT6
#define PD2_PatchFail				BIT7

#define PdAdp_error_cnt1			ECMEM_U8(OEMRAM8+0xBE)
#define PdAdp_error_cnt2			ECMEM_U8(OEMRAM8+0xBF)

#define u8PD_UPCtrlMISC				ECMEM_U8(OEMRAM8+0xC0)
#define PD_UP_BIT_Done				BIT0
#define PD_UP_4CC_Done				BIT1
#define PD_UP_Status				BIT4
#define PD_UP_Status_Last			BIT5

#define u8PDAdp_MsgID_Cnt			ECMEM_U8(OEMRAM8+0xC1)
#define u8PD_Msg_ID					ECMEM_PU8(OEMRAM8+0xC2)
#define u8PD_Msg_ID_1				u8PD_Msg_ID[0]	/* 0xC2 */
#define u8PD_Msg_ID_2				u8PD_Msg_ID[1]	/* 0xC3 */

#define PD_FAStatus             	ECMEM_PU8(OEMRAM8+0xC4)
#define PD1_FAStatus            	PD_FAStatus[0]	/* 0xC4 */
#define PD2_FAStatus           		PD_FAStatus[1]	/* 0xC5 */
#define PORT_PARTNER_CONN_STATUS    BIT0    /* 0: Port not connected to partner 1: Port connected to partner */
#define CC_POLARITY                 BIT1    /* 0: CC1  1: CC2 */
#define DFP_ATTACHED                BIT2    /* 0: UFP  1: DFP */
#define PWR_ATTACHED                BIT3    /* 0: source  1: sink */
#if (TYPEC_PD_TYPE & TI_PD)
	#define Mux_Err_Handle_MuxR			BIT4	/* 1: Need Error Handle do MuxR */
	#define Mux_Err_Handle_AltExit		BIT5	/* 1: Need Error Handle Exit Alt mode */
	#define Mux_Err_Handle_AltReEntry	BIT6	/* 1: Need Error Handle Re entry Alt mode */
	#define Mux_Err_Handle_Done         BIT7	/* 1: Error Handle done */
#endif

#define	u8Auto_Power_On_Status		ECMEM_U8(OEMRAM8+0xC6)
#define	AC_IN_Trigger				BIT0	/*1:AC detected*/
#define u8PD_ErrStatus             	ECMEM_U8(OEMRAM8+0xC7)
#define	AuxMux_Auto_Error			BIT0	/*1:AuxMux_Auto Error*/
/* Free 0x08C8 ~ 0x08CB  */

/* ### 0x08CC ~ 0x08EF ###
 * for second fan table use!!
 */
#define	u8Fan2_Dbg_RPM 		    	ECMEM_U8(OEMRAM8+0xCC)	/* (app) Fan2 Debug RPM */
/* Free 0x08CD */
#define	u8Fan2_CPUTbl_RPM 			ECMEM_U8(OEMRAM8+0xCE)
#define	u8Fan2_VGATbl_RPM 			ECMEM_U8(OEMRAM8+0xCF)

#define	u8FanReverseCounter	    	ECMEM_U8(OEMRAM8+0xD0)	/* Fan Reverse counter */
#define u8FanAutoCleanCnt			ECMEM_U8(OEMRAM8+0xD1)	/* Auto Fan Clean Count */
/* Free 0x08D2 - 0x08DF */

/* Free 0x08D0 - 0x08DF */

#define	u8VGATbl_Fan1RPM_Step1 		ECMEM_U8(OEMRAM8+0xE0)	/* (app) Thermal Table */
#define	u8VGATbl_Fan1RPM_Step2 		ECMEM_U8(OEMRAM8+0xE1)	/* (app) Thermal Table */
#define	u8VGATbl_Fan1RPM_Step3 		ECMEM_U8(OEMRAM8+0xE2)	/* (app) Thermal Table */
#define	u8VGATbl_Fan1RPM_Step4 		ECMEM_U8(OEMRAM8+0xE3)	/* (app) Thermal Table */
#define	u8VGATbl_Fan1RPM_Step5 		ECMEM_U8(OEMRAM8+0xE4)	/* (app) Thermal Table */
#define	u8VGATbl_Fan1RPM_Step6 		ECMEM_U8(OEMRAM8+0xE5)	/* (app) Thermal Table */
#define	u8VGATbl_Fan1RPM_Step7 		ECMEM_U8(OEMRAM8+0xE6)	/* (app) Thermal Table */
#define	u8VGATbl_Fan1RPM_Step8 		ECMEM_U8(OEMRAM8+0xE7)	/* (app) Thermal Table */
#define	u8VGATbl_Fan2RPM_Step1 		ECMEM_U8(OEMRAM8+0xE8)	/* (app) Thermal Table */
#define	u8VGATbl_Fan2RPM_Step2 		ECMEM_U8(OEMRAM8+0xE9)	/* (app) Thermal Table */
#define	u8VGATbl_Fan2RPM_Step3 		ECMEM_U8(OEMRAM8+0xEA)	/* (app) Thermal Table */
#define	u8VGATbl_Fan2RPM_Step4 		ECMEM_U8(OEMRAM8+0XEB)	/* (app) Thermal Table */
#define	u8VGATbl_Fan2RPM_Step5 		ECMEM_U8(OEMRAM8+0xEC)	/* (app) Thermal Table */
#define	u8VGATbl_Fan2RPM_Step6 		ECMEM_U8(OEMRAM8+0xED)	/* (app) Thermal Table */
#define	u8VGATbl_Fan2RPM_Step7 		ECMEM_U8(OEMRAM8+0xEE)	/* (app) Thermal Table */
#define	u8VGATbl_Fan2RPM_Step8 		ECMEM_U8(OEMRAM8+0xEF)	/* (app) Thermal Table */

/* ### 0x08F0 ~ 0x08FF ###
 * Keyboard BackLight Control Variable
 */
#define u8Led4ZoneWaveTestCmd		ECMEM_U8(OEMRAM8+0xF0)
#define TestMode_Enable				0x01
#define TestMode_Disable			0xFF
#define u8Led4ZoneWaveMode			ECMEM_U8(OEMRAM8+0xF1)
#define u8Led4ZoneTestRed			ECMEM_U8(OEMRAM8+0xF2)
#define u8Led4ZoneTestGreen			ECMEM_U8(OEMRAM8+0xF3)
#define u8Led4ZoneTestBlue			ECMEM_U8(OEMRAM8+0xF4)
/* Free 0x08F5 ~ 0x08FA  */
#ifdef SUP_Reload_PLx_Delay_AC
	#define DPLx_AC_Delay_Cnt		ECMEM_U8(OEMRAM8+0xF5)
#endif
/* Keep ECRAM 0x08FB~0x8FF for Keyboard backlight test of F2 diagnostic */
#define u8KBLed_Timer           	ECMEM_U8(OEMRAM8+0xFB)
#define u8KBLed_Event               ECMEM_U8(OEMRAM8+0xFC)
#define BL_OFF_flag                 BIT0
#define BL_ON_flag                  BIT1
#define KB_BL_OFF_BY_Lid            BIT2
#define Tablet_Leave_LED            BIT3
#define KB_Press                    BIT4
#define TP_work_onoff               BIT5
#define KB_BL_OFF_BY_Timeout        BIT6
#define CS_Leave_LED                BIT7
/* Free 0x08FD */
#define u8KBLed_Status              ECMEM_U8(OEMRAM8+0xFE)	/* original BL status */
#define u8KBLed_Status_Last         ECMEM_U8(OEMRAM8+0xFF)	/* save BL status */

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 9 (0008:0900 ~ 0008:09FF)                                         */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
/*
 * Peak Shift Data : u16PeakShift_Data[7][4]
 * u16PeakShift_Data[7] : Monday to Sunday
 * u16PeakShift_Data[day][0]
 */
typedef struct _PeakShift_Hal
{
	UINT16 u16PeakShit_Start;
	UINT16 u16PeakShit_End;
	UINT16 u16Charge_Start;
	UINT16 u16Charge_End;
} U_PeakShift_Hal;

typedef struct _PeakShift_Cmd
{
	U_PeakShift_Hal Hal_buf[7]; 	/* [0x37:0x00] - total 56 bytes */
} U_PeakShift_Cmd;
#define u16PeakShift_Data    		ECMEM_PU16(OEMRAM9+0x00)
#define uPeakShift_Cmd          	(*((U_PeakShift_Cmd *)(OEMRAM9+0x00)))
#define PeakShift_Day           	uPeakShift_Cmd.Hal_buf

#define u16PsTime_MinuteOfDay   	ECMEM_U16(OEMRAM9+0x38)
#define u8PsTime_Second         	ECMEM_U8(OEMRAM9+0x3A)
#define u8PsTime_Minute         	ECMEM_U8(OEMRAM9+0x3B)
#define u8PsTime_Hour           	ECMEM_U8(OEMRAM9+0x3C)
#define u8PsTime_DayOfWeek      	ECMEM_U8(OEMRAM9+0x3D)
#define	u8PsTime_Status             ECMEM_U8(OEMRAM9+0x3E)	/* (app) Peak Shift State */
#define PS_GlobalEnable             BIT0	/* 1: if Peak Power Shift Feature is enabled */
#define PS_DisableAdapter           BIT1	/* 1: if Peak Shift (AC dhould be disabled) */
#define PS_DisableCharging          BIT2	/* 1: if charging should be disabled (if battery has capacity) */
#define PS_PowerLoss          	    BIT3    /* 1: if EC Peak Power Shift data erased due to EC reset */
#define PS_DisableTimeOfDay         BIT4	/* 1: indicates that time should not be updated since it is in the process of being set */
#define PS_sync_time_event			BIT7

#define	u8PsTime_BatCapLimit    	ECMEM_U8(OEMRAM9+0x3F)

/* ### 0x0940 ~ 0x098F ###
 * The GPU Thermal Table Variable
 */
#define u8VGATbl_Fan1On_Step1   	ECMEM_U8(OEMRAM9+0x40)	/* (app) Thermal Table */
#define u8VGATbl_Fan1On_Step2   	ECMEM_U8(OEMRAM9+0x41)	/* (app) Thermal Table */
#define u8VGATbl_Fan1On_Step3   	ECMEM_U8(OEMRAM9+0x42)	/* (app) Thermal Table */
#define u8VGATbl_Fan1On_Step4   	ECMEM_U8(OEMRAM9+0x43)	/* (app) Thermal Table */
#define u8VGATbl_Fan1On_Step5   	ECMEM_U8(OEMRAM9+0x44)	/* (app) Thermal Table */
#define u8VGATbl_Fan1On_Step6   	ECMEM_U8(OEMRAM9+0x45)	/* (app) Thermal Table */
#define u8VGATbl_Fan1On_Step7   	ECMEM_U8(OEMRAM9+0x46)	/* (app) Thermal Table */
#define u8VGATbl_Fan1On_Step8   	ECMEM_U8(OEMRAM9+0x47)	/* (app) Thermal Table */
#define u8VGATbl_Fan2On_Step1   	ECMEM_U8(OEMRAM9+0x48)	/* (app) Thermal Table */
#define u8VGATbl_Fan2On_Step2   	ECMEM_U8(OEMRAM9+0x49)	/* (app) Thermal Table */
#define u8VGATbl_Fan2On_Step3   	ECMEM_U8(OEMRAM9+0x4A)	/* (app) Thermal Table */
#define u8VGATbl_Fan2On_Step4   	ECMEM_U8(OEMRAM9+0x4B)	/* (app) Thermal Table */
#define u8VGATbl_Fan2On_Step5   	ECMEM_U8(OEMRAM9+0x4C)	/* (app) Thermal Table */
#define u8VGATbl_Fan2On_Step6   	ECMEM_U8(OEMRAM9+0x4D)	/* (app) Thermal Table */
#define u8VGATbl_Fan2On_Step7   	ECMEM_U8(OEMRAM9+0x4E)	/* (app) Thermal Table */
#define u8VGATbl_Fan2On_Step8   	ECMEM_U8(OEMRAM9+0x4F)	/* (app) Thermal Table */

#define u8VGATbl_Fan1Off_Step1  	ECMEM_U8(OEMRAM9+0x50)	/* (app) Thermal Table */
#define u8VGATbl_Fan1Off_Step2  	ECMEM_U8(OEMRAM9+0x51)	/* (app) Thermal Table */
#define u8VGATbl_Fan1Off_Step3  	ECMEM_U8(OEMRAM9+0x52)	/* (app) Thermal Table */
#define u8VGATbl_Fan1Off_Step4  	ECMEM_U8(OEMRAM9+0x53)	/* (app) Thermal Table */
#define u8VGATbl_Fan1Off_Step5  	ECMEM_U8(OEMRAM9+0x54)	/* (app) Thermal Table */
#define u8VGATbl_Fan1Off_Step6  	ECMEM_U8(OEMRAM9+0x55)	/* (app) Thermal Table */
#define u8VGATbl_Fan1Off_Step7  	ECMEM_U8(OEMRAM9+0x56)	/* (app) Thermal Table */
#define u8VGATbl_Fan1Off_Step8  	ECMEM_U8(OEMRAM9+0x57)	/* (app) Thermal Table */
#define u8VGATbl_Fan2Off_Step1  	ECMEM_U8(OEMRAM9+0x58)	/* (app) Thermal Table */
#define u8VGATbl_Fan2Off_Step2  	ECMEM_U8(OEMRAM9+0x59)	/* (app) Thermal Table */
#define u8VGATbl_Fan2Off_Step3  	ECMEM_U8(OEMRAM9+0x5A)	/* (app) Thermal Table */
#define u8VGATbl_Fan2Off_Step4  	ECMEM_U8(OEMRAM9+0x5B)	/* (app) Thermal Table */
#define u8VGATbl_Fan2Off_Step5  	ECMEM_U8(OEMRAM9+0x5C)	/* (app) Thermal Table */
#define u8VGATbl_Fan2Off_Step6  	ECMEM_U8(OEMRAM9+0x5D)	/* (app) Thermal Table */
#define u8VGATbl_Fan2Off_Step7  	ECMEM_U8(OEMRAM9+0x5E)	/* (app) Thermal Table */
#define u8VGATbl_Fan2Off_Step8  	ECMEM_U8(OEMRAM9+0x5F)	/* (app) Thermal Table */

#define u8CPUTbl_Fan1On_Step9   	ECMEM_U8(OEMRAM9+0x60)	/* (app) Thermal Table */
#define u8CPUTbl_Fan2On_Step9   	ECMEM_U8(OEMRAM9+0x61)	/* (app) Thermal Table */
#define u8VGATbl_Fan1On_Step9   	ECMEM_U8(OEMRAM9+0x62)	/* (app) Thermal Table */
#define u8VGATbl_Fan2On_Step9   	ECMEM_U8(OEMRAM9+0x63)	/* (app) Thermal Table */
#define u8CPUTbl_Fan1On_Step10  	ECMEM_U8(OEMRAM9+0x64)	/* (app) Thermal Table */
#define u8CPUTbl_Fan2On_Step10  	ECMEM_U8(OEMRAM9+0x65)	/* (app) Thermal Table */
#define u8VGATbl_Fan1On_Step10  	ECMEM_U8(OEMRAM9+0x66)	/* (app) Thermal Table */
#define u8VGATbl_Fan2On_Step10  	ECMEM_U8(OEMRAM9+0x67)	/* (app) Thermal Table */
#define u8CPUTbl_Fan1On_Step11  	ECMEM_U8(OEMRAM9+0x68)	/* (app) Thermal Table */
#define u8CPUTbl_Fan2On_Step11  	ECMEM_U8(OEMRAM9+0x69)	/* (app) Thermal Table */
#define u8VGATbl_Fan1On_Step11  	ECMEM_U8(OEMRAM9+0x6A)	/* (app) Thermal Table */
#define u8VGATbl_Fan2On_Step11  	ECMEM_U8(OEMRAM9+0x6B)	/* (app) Thermal Table */
#define u8CPUTbl_Fan1On_Step12  	ECMEM_U8(OEMRAM9+0x6C)	/* (app) Thermal Table */
#define u8CPUTbl_Fan2On_Step12  	ECMEM_U8(OEMRAM9+0x6D)	/* (app) Thermal Table */
#define u8VGATbl_Fan1On_Step12  	ECMEM_U8(OEMRAM9+0x6E)	/* (app) Thermal Table */
#define u8VGATbl_Fan2On_Step12  	ECMEM_U8(OEMRAM9+0x6F)	/* (app) Thermal Table */

#define u8CPUTbl_Fan1Off_Step9  	ECMEM_U8(OEMRAM9+0x70)	/* (app) Thermal Table */
#define u8CPUTbl_Fan2Off_Step9  	ECMEM_U8(OEMRAM9+0x71)	/* (app) Thermal Table */
#define u8VGATbl_Fan1Off_Step9  	ECMEM_U8(OEMRAM9+0x72)	/* (app) Thermal Table */
#define u8VGATbl_Fan2Off_Step9  	ECMEM_U8(OEMRAM9+0x73)	/* (app) Thermal Table */
#define u8CPUTbl_Fan1Off_Step10 	ECMEM_U8(OEMRAM9+0x74)	/* (app) Thermal Table */
#define u8CPUTbl_Fan2Off_Step10 	ECMEM_U8(OEMRAM9+0x75)	/* (app) Thermal Table */
#define u8VGATbl_Fan1Off_Step10 	ECMEM_U8(OEMRAM9+0x76)	/* (app) Thermal Table */
#define u8VGATbl_Fan2Off_Step10 	ECMEM_U8(OEMRAM9+0x77)	/* (app) Thermal Table */
#define u8CPUTbl_Fan1Off_Step11 	ECMEM_U8(OEMRAM9+0x78)	/* (app) Thermal Table */
#define u8CPUTbl_Fan2Off_Step11 	ECMEM_U8(OEMRAM9+0x79)	/* (app) Thermal Table */
#define u8VGATbl_Fan1Off_Step11 	ECMEM_U8(OEMRAM9+0x7A)	/* (app) Thermal Table */
#define u8VGATbl_Fan2Off_Step11 	ECMEM_U8(OEMRAM9+0x7B)	/* (app) Thermal Table */
#define u8CPUTbl_Fan1Off_Step12 	ECMEM_U8(OEMRAM9+0x7C)	/* (app) Thermal Table */
#define u8CPUTbl_Fan2Off_Step12 	ECMEM_U8(OEMRAM9+0x7D)	/* (app) Thermal Table */
#define u8VGATbl_Fan1Off_Step12 	ECMEM_U8(OEMRAM9+0x7E)	/* (app) Thermal Table */
#define u8VGATbl_Fan2Off_Step12 	ECMEM_U8(OEMRAM9+0x7F)	/* (app) Thermal Table */

#define u8CPUTbl_Fan1RPM_Step9  	ECMEM_U8(OEMRAM9+0x80)	/* (app) Thermal Table */
#define u8VGATbl_Fan1RPM_Step9  	ECMEM_U8(OEMRAM9+0x81)	/* (app) Thermal Table */
#define u8CPUTbl_Fan2RPM_Step9  	ECMEM_U8(OEMRAM9+0x82)	/* (app) Thermal Table */
#define u8VGATbl_Fan2RPM_Step9  	ECMEM_U8(OEMRAM9+0x83)	/* (app) Thermal Table */
#define u8CPUTbl_Fan1RPM_Step10 	ECMEM_U8(OEMRAM9+0x84)	/* (app) Thermal Table */
#define u8VGATbl_Fan1RPM_Step10 	ECMEM_U8(OEMRAM9+0x85)	/* (app) Thermal Table */
#define u8CPUTbl_Fan2RPM_Step10 	ECMEM_U8(OEMRAM9+0x86)	/* (app) Thermal Table */
#define u8VGATbl_Fan2RPM_Step10 	ECMEM_U8(OEMRAM9+0x87)	/* (app) Thermal Table */
#define u8CPUTbl_Fan1RPM_Step11 	ECMEM_U8(OEMRAM9+0x88)	/* (app) Thermal Table */
#define u8VGATbl_Fan1RPM_Step11 	ECMEM_U8(OEMRAM9+0x89)	/* (app) Thermal Table */
#define u8CPUTbl_Fan2RPM_Step11 	ECMEM_U8(OEMRAM9+0x8A)	/* (app) Thermal Table */
#define u8VGATbl_Fan2RPM_Step11 	ECMEM_U8(OEMRAM9+0x8B)	/* (app) Thermal Table */
#define u8CPUTbl_Fan1RPM_Step12 	ECMEM_U8(OEMRAM9+0x8C)	/* (app) Thermal Table */
#define u8VGATbl_Fan1RPM_Step12 	ECMEM_U8(OEMRAM9+0x8D)	/* (app) Thermal Table */
#define u8CPUTbl_Fan2RPM_Step12 	ECMEM_U8(OEMRAM9+0x8E)	/* (app) Thermal Table */
#define u8VGATbl_Fan2RPM_Step12 	ECMEM_U8(OEMRAM9+0x8F)	/* (app) Thermal Table */

/* ### 0x0990 ~ 0x09A5 ###
 * PD Device Information
 */
#if (DEVIE_INFO_GATHERING_SUPPORT)
typedef struct _T_PD_DEVICE_INFO
{
	BYTE PDvendor;					/* 0x00 */
	BYTE PDversion[8];				/* 0x01 - 0x08 */
} T_PD_DEVICE_INFO;

typedef struct _T_MPS_DEVICE_INFO
{
	BYTE MPSversion[2];				/* 0x00 - 0x01 */
} T_MPS_DEVICE_INFO;

typedef struct _T_DEVICE_INFO
{
	T_PD_DEVICE_INFO 	PD_INFO[2]; 	/* [0]: 0x00 ~ 0x08, [1]: 0x09 ~ 0x11 */
	T_MPS_DEVICE_INFO 	MPS_INFO[2];	/* GPU: 0x12 ~ 0x13, CPU: 0x14 ~ 0x15 */
} T_DEVICE_INFO;
#define uDevice_Info				((T_DEVICE_INFO*)(OEMRAM9+0x90))	/* (app) PD Version */
#endif

/* Free 0x09A6 ~ 0x09A7  */

/* ### 0x09A8 ~ 0x09AF ###
 * Peak Shift Control Variable
 */
#define u8PS_Week               	ECMEM_U8(OEMRAM9+0xA8)
#define u8PS_Day                	ECMEM_U8(OEMRAM9+0xA9)
#ifdef SUPPORT_RTC_WAKEUP_BY_EC
	#define	u8BIOS_Rtc_Write		ECMEM_U8(OEMRAM9+0xAA)
	#define	u8BIOS_Rtc_Ctrl			ECMEM_U8(OEMRAM9+0xAB)
	#define RTC_Start				BIT0
	#define RTC_Auto_Power_On		BIT7
	#define	u8BIOS_Rtc_Counter		ECMEM_U32(OEMRAM9+0xAC)	 /*OEMRAM9+0xAC ~ xAF*/
#else
	/* Free 0x09AA ~ 0x09AF  */
#endif
/* ### 0x09B0 ~ 0x09BF ###
 * 0xBF:0xB0 : Smart Amp Control Variable
 */
#define u8AMP_State                 ECMEM_U8(OEMRAM9+0xB0)
#define AMP1_KAlreadyInit           BIT0	/* 1: MCLK on and 1K setting already set. */
#define AMP_StartupMono             BIT1	/* 1: AMP already set startup Mono */

#define u8EC_PwrBtn_Init_Status     ECMEM_U8(OEMRAM9+0xB1)
#define PWRbuttonPressed            BIT0    /* 1: power button pressed during EC init AMP */

#define PC_Beep_Duration			ECMEM_U8(OEMRAM9+0xB2)
/* Free 0x09B3 ~ 0x09BF  */

/* ### 0x09C0 ~ 0x09EF ###
 * For OEM EC RTC (OEM_ECRTC)
 */
#define u8Mins_Calibration   		ECMEM_U8(OEMRAM9+0xC0)
//#define u8RTC_Sec          		ECMEM_U8(OEMRAM9+0xC1)
//#define u8RTC_Min          		ECMEM_U8(OEMRAM9+0xC2)
//#define u8RTC_Hour         		ECMEM_U8(OEMRAM9+0xC3)
//#define u8RTC_Day          		ECMEM_U8(OEMRAM9+0xC4)
//#define u8RTC_Month        		ECMEM_U8(OEMRAM9+0xC5)
//#define u8RTC_Year         		ECMEM_U8(OEMRAM9+0xC6)
//#define u8RTC_Cent         		ECMEM_U8(OEMRAM9+0xC7)
//#define u8Month_day        		ECMEM_U8(OEMRAM9+0xC8)
//#define u8Week_day         		ECMEM_U8(OEMRAM9+0xC9)
#define u8ET2_Reg_H					ECMEM_U8(OEMRAM9+0xCA)
#define u8ET2_Reg_L					ECMEM_U8(OEMRAM9+0xCB)
#define u8RTC_Misc                  ECMEM_U8(OEMRAM9+0xCC)
#define EC_RTC_Calibrated           BIT0    /* 1: EC RTC was calibrated. */
#define EC_RTC_Calibrating          BIT1	/* 1: EC RTC is calibrating. */
#define EC_RTC_QEventUpdate         BIT2	/* 1: EC QEvent to sync RTC */
#define EC_RTC_Add                  BIT3	/* */
#define EC_RTC_Sub                  BIT4	/* */

#define u8RTC_Sec_Calibration   	ECMEM_U8(OEMRAM9+0xCD)
#define u8RTC_Min_Calibration   	ECMEM_U8(OEMRAM9+0xCE)
#define u8RTC_Hours_Calibration 	ECMEM_U8(OEMRAM9+0xCF)

#define u32Calibration_Time     	ECMEM_U32(OEMRAM9+0xD0)	/* unit sec */
#define u32ExtTimer_Setting   		ECMEM_U32(OEMRAM9+0xD4)
#define u32Reference_Time       	ECMEM_U32(OEMRAM9+0xD8) /* unit sec */
#define u8Hours_Calibration    		ECMEM_U8(OEMRAM9+0xDC)
#define u8RTC_Start_Sec_Calibration     ECMEM_U8(OEMRAM9+0xDD)
#define u8RTC_Start_Min_Calibration     ECMEM_U8(OEMRAM9+0xDE)
#define u8RTC_Start_Hours_Calibration   ECMEM_U8(OEMRAM9+0xDF)

#define u8RTC_Cal_Offset        	ECMEM_U8(OEMRAM9+0xE0)
#define u8RTC_Cal_Delay_Offset  	ECMEM_U8(OEMRAM9+0xE1)
#define u16RTC_Reset_Time			ECMEM_U16(OEMRAM9+0xE2)
#define	u8RTC_30Sec_H2R	       		ECMEM_U8(OEMRAM9+0xE4)
#define	u8RTC_30Sec_HR	       		ECMEM_U8(OEMRAM9+0xE5)
#define	u8RTC_30Sec_LR	        	ECMEM_U8(OEMRAM9+0xE6)
#define u8RTC_TimeBase_Changed  	ECMEM_U8(OEMRAM9+0xE7)
/* Free 0x09E8 ~ 0x09EF  */

/* ### 0x09F0 ~ 0x09FF ###
 * For EC Debug
 */
#define ECBTemp1					ECMEM_U8(OEMRAM9+0xF0)
#define ECBTemp2					ECMEM_U8(OEMRAM9+0xF1)
#define ECBTemp3					ECMEM_U8(OEMRAM9+0xF2)
#define ECBTemp4					ECMEM_U8(OEMRAM9+0xF3)
#define ECBTemp5					ECMEM_U8(OEMRAM9+0xF4)
#define ECBTemp6					ECMEM_U8(OEMRAM9+0xF5)
#define ECWTemp0					ECMEM_U16(OEMRAM9+0xF6)
#define ECLTemp0					ECMEM_U32(OEMRAM9+0xF8)
#define ECWTemp1					ECMEM_U16(OEMRAM9+0xFC)
#define ECWTemp2					ECMEM_U16(OEMRAM9+0xFE)

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM A (0008:0A00 ~ 0008:0AFF)                                         */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
/* ### 0x0A00 ~ 0x0A1F ###
 * Cell voltage variable
 */
#define	U16Cell1_Volt				ECMEM_U16(OEMRAMA+0x00)	/* (app) Cell1 Voltage */
#define	u16Cell2_Volt				ECMEM_U16(OEMRAMA+0x02)	/* (app) Cell2 Voltage */
#define	u16Cell3_Volt				ECMEM_U16(OEMRAMA+0x04)	/* (app) Cell3 Voltage */
#define	u16Cell4_Volt				ECMEM_U16(OEMRAMA+0x06)	/* (app) Cell4 Voltage */
#define u16Cell_Max_Volt			ECMEM_U16(OEMRAMA+0x08)
#define	u8Cell_Count				ECMEM_U8(OEMRAMA+0x0A)
#define	u8BAT1_Cell					ECMEM_U8(OEMRAMA+0x0B)
/* Free 0x0A0C ~ 0x0A16 */
#define	u8Fan1_ExcepLv				ECMEM_U8(OEMRAMA+0x17)	/* (app) Fan #1 Expect Level */
#define	u8Fan2_ExcepLv				ECMEM_U8(OEMRAMA+0x18)	/* (app) Fan #2 Expect Level */
/* Free 0x0A19 ~ 0x0A1F */

/* ### 0x0A20 ~ 0x0A7F ###
 * Battery information : 96 bytes for battery information
 */
typedef struct _BAT_Info_Data_Buffer
{
	UINT8 u8BAT_MaxErr[2];			/* 0x21:0x20 */
	UINT8 u8BAT_Cycle_Count[2];		/* 0x23:0x22 */
	UINT8 u8BAT_Reserved[2];		/* 0x25:0x24 */
	UINT8 u8BAT_Date[2];			/* 0x27:0x26 */
	UINT8 u8BAT_Spec[2];			/* 0x29:0x28 */
	UINT8 u8BAT_Chem[22];			/* 0x3F:0x2A */
	UINT8 u8BAT_Device_Name[16];	/* 0x4F:0x40 */
	UINT8 u8BAT_Label[16];			/* 0x5F:0x50 */
	UINT8 u8BAT_Manu_Name[32];		/* 0x7F:0x60 */
} U_BAT_Info_Data_Buffer;
#define uBAT_Info_Data          	(*((U_BAT_Info_Data_Buffer *)(OEMRAMA+0x20)))
#define BAT1_MAXERR                 uBAT_Info_Data.u8BAT_MaxErr
#define BAT1_CYCLE_COUNT        	uBAT_Info_Data.u8BAT_Cycle_Count
#define BAT1_DATE                   uBAT_Info_Data.u8BAT_Date
#define BAT1_SPEC                   uBAT_Info_Data.u8BAT_Spec
#define BAT1_CHEM                   uBAT_Info_Data.u8BAT_Chem
#define BAT1_DNAME                  uBAT_Info_Data.u8BAT_Device_Name
#define BAT1_CT_LABEL               uBAT_Info_Data.u8BAT_Label
#define BAT1_MNAME                  uBAT_Info_Data.u8BAT_Manu_Name
#define	SMBInfoBuff					ECMEM_PU8(OEMRAMA+0x20)	/* SMBInfoBuff[96] */

/* Free 0x0A80 ~ 0x0A8F */

/* ### 0x0A90 ~ 0x0A9F ###
 * OEM EC Feature Parameter
 */
#define	u8PsByte0					ECMEM_U8(OEMRAMA+0x90)
#define	u8PsByte1					ECMEM_U8(OEMRAMA+0x91)	/* (app) */
#define	u8PsByte2					ECMEM_U8(OEMRAMA+0x92)	/* (app) */
/* Free 0x0A93 ~ 0x0A95 */
#define	u8Feature_Flag	            ECMEM_U8(OEMRAMA+0x96)	/* (app) */
#define DisOCP                      BIT0    /* 1: Disable OCP */
#define DisTurboBoost               BIT1	/* 1: Disable Turbo boost On/Off */
/* Free 0x0A97 ~ 0x0A9F */

/* ### 0x0AA0 ~ 0x0ABF ###
 * EC ROM log data
 */
typedef struct _EC_Rom_Data
{
	UINT8 u8Log_Buf[32];        	/* [BF:A0] EC_BatRomLog[32]*/
} U_EC_Rom_Data;
#define uEC_Rom_Data            	(*((U_EC_Rom_Data *)(OEMRAMA+0xA0)))
#define EC_BatRomLog				uEC_Rom_Data.u8Log_Buf

/* ### 0x0AC0 - 0x0FF7 ###
 * EC Control Variable
 */
#define u8BBKVersion				ECMEM_U8(OEMRAMA+0xC0)
#if (EC_ACPI_ERR13_RETRY)
	#define u8ACPI_DebugTime_Count	ECMEM_U8(OEMRAMA+0xC1)
	#define u8ACPI_DebugTime_Start	ECMEM_U8(OEMRAMA+0xC2)
	#define u8ACPI_DebugTimeOut_Flag    ECMEM_U8(OEMRAMA+0xC3)
#endif /* (EC_ACPI_ERR13_RETRY) */
#if (CATERR_DETECTION)
	#define u8CatErr_Assert 		ECMEM_U8(OEMRAMA+0xC4)
#endif /* (CATERR_DETECTION) */
#define u8MUX_Reset_Deffered_Timer	ECMEM_U8(OEMRAMA+0xC5)
#define MUX_RESET_DEFERRED_TIME		40		// Timebase: 100ms

#define u8BIOS_Dbg_Flag				ECMEM_U8(OEMRAMA+0xC6)
#define BIOS_APU_INIT_Done      	BIT4
#define BIOS_HRS_Done				BIT7

#define u8ESCD_Timer				ECMEM_U8(OEMRAMA+0xC7)
/* Free 0x0AC8 ~ 0x0ACF */

#define u8learn_mode_status			ECMEM_U8(OEMRAMA+0xD0)
#define pd_chger_start_learn_cnt 	BIT1
#define pd_chger_set_learn_done		BIT2
#define pd_chger_set_learn			BIT3
#define pd_chger_set_force_cmd		BIT4
#define u8learn_mode_cnt			ECMEM_U8(OEMRAMA+0xD1)
#define u8learn_mode_DEBUG			ECMEM_U8(OEMRAMA+0xD2)
#define u8learn_mode_DEBUG2			ECMEM_U8(OEMRAMA+0xD3)
#define u8learn_mode2_cnt			ECMEM_U8(OEMRAMA+0xD4)
/* Free 0x0AD5 ~ 0x0ADF */

#define RTVCore_VER_before_ID1		ECMEM_U8(OEMRAMA+0xE0)
#define RTVCore_VER_before_ID2		ECMEM_U8(OEMRAMA+0xE1)
#define RTVCore_Ver_after_Project	ECMEM_U8(OEMRAMA+0xE2)
#define RTVCore_Ver_after_Table		ECMEM_U8(OEMRAMA+0xE3)
#define RTVCore_CMD					ECMEM_U8(OEMRAMA+0xE4)
#define RTVCore_Retry				ECMEM_U8(OEMRAMA+0xE5)
#define RTVCore_DATA        		ECMEM_PU8(OEMRAMA+0xE6) /* [0xE6:0xE7] - RTVCore_DATA[2] */
#define RTVCore_STEP				ECMEM_U8(OEMRAMA+0xE8)
#define RTVCore_Fail_Cnt			ECMEM_U8(OEMRAMA+0xE9)
#define RTVcore_SMBusAddr			ECMEM_U8(OEMRAMA+0xEA)
#define RTVcore_ProduceID			ECMEM_U8(OEMRAMA+0xEB)
#define RTVcore_RevisionID			ECMEM_U8(OEMRAMA+0xEC)
#define RTVcore_I2CFWVersion		ECMEM_U8(OEMRAMA+0xED)
#define RTVcore_NVM_Status_RegEC	ECMEM_U8(OEMRAMA+0xEE)
#define RTVCode_MISC1				ECMEM_U8(OEMRAMA+0xEF)
#define REVCore_Match 				BIT0
#define REVCore_Update_Done			BIT1
#define REVCore_Update_Failed		BIT2
#define REVCore_Verify_Request		BIT3
#define REVCore_I2C_Error			BIT4
#define REVCore_CheckVer			BIT5
#define REVCore_Update_Force		BIT6
#define REVCore_Update_Start		BIT7

/* Free 0x0AF0 ~ 0x0AF7 */

/* ### 0x0AF8 ~ 0x0AFF ###
 * Display Debug Control Variable
 */
#define	u8Display_Debug_Message	    ECMEM_U8(OEMRAMA+0xF8)
#define IKB_60_64                   BIT0
#define EC_62_66                    BIT1
#define PS2_DATA                    BIT2
#define PD_Debug                    BIT3
#define SB_68_6C                    BIT4

/* Free 0x0AF9 */
#define u16Message_R_Point			ECMEM_U16(OEMRAMA+0xFA)
#define u16Message_R_Temp			ECMEM_U16(OEMRAMA+0xFC)
/* Free 0x0AFE ~ 0x0AFF */

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM B (0008:0B00 ~ 0008:0BFF)                                         */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
/* ### 0x0B00:0x0B1F ###
 * Battery CSP external information (DO NOT move to other address)
 */
typedef struct _BAT_CSP_ExtInfo
{
	UINT8   u8Data_Buf[28];			/* [0x00:0x1C] */
} U_BAT_CSP_ExtInfo;
#define uBAT_CSP_ExtInfo        	(*((U_BAT_CSP_ExtInfo * )(OEMRAMB+0x00)))
#define	BAT1_CSP_ExtInfo			uBAT_CSP_ExtInfo.u8Data_Buf

/* Free 0x0B1D ~ 0x0B1F */

/* ### 0x0B20 ~ 0xB2FF ###
 * The Tx Debug Control Flag
 */
#define u8Uart_Head 				ECMEM_U8(OEMRAMB+0x20)
#define u8Uart_Tail 				ECMEM_U8(OEMRAMB+0x21)
#define u8Uart_Status 			    ECMEM_U8(OEMRAMB+0x22)
//#define UartOutEn                 BIT0
#define UartInitDone                BIT1
#define UartOutputChg				BIT3
#define UartOutFromKSI				BIT4
#define UartOutFromGPE6				BIT5
#define UartSmbPrntFlg              BIT6
#define UartOneShotFlg              BIT7

/* Free 0x0B23 ~ 0x0B27 */

#define u8Uart_Msg_Status           ECMEM_U8(OEMRAMB+0x28)
#define Msg_Sts_EC                  BIT0
#define Msg_Sts_Seq                 BIT1
#define Msg_Sts_Polling             BIT2

#define u8Uart_Msg_IO_Flag          ECMEM_U8(OEMRAMB+0x29)
#define Msg_IO_6064                 BIT0
#define Msg_IO_6266                 BIT1
#define Msg_IO_686C                 BIT2
#define Msg_IO_MBOX                 BIT3
#define Msg_PS_Chg                  BIT4
#define Msg_QEvt                    BIT7

#define u8Uart_Msg_SMBus            ECMEM_U8(OEMRAMB+0x2A)
#define Msg_Smb0                    BIT0
#define Msg_Smb1                    BIT1
#define Msg_Smb2                    BIT2
#define Msg_Smb3                    BIT3
#define Msg_Smb4                    BIT4
#define Msg_Smb5                    BIT5
#define Msg_SmbSupportAddr          BIT6    /* 1: only UartSupportAddrList show msg */
#define Msg_SmbAll                  BIT7    /* 1: all channel show msg */

#define u8Uart_Msg_Device           ECMEM_U8(OEMRAMB+0x2B)
#define Msg_Charger                 BIT0
#define Msg_PD                      BIT1
#define Msg_Temperature             BIT2
#define Msg_Battery                 BIT3
#define Msg_Power                   BIT4
#define Msg_Fan                     BIT5
#define Msg_ECInputEvent            BIT6
#define Msg_Adapter                 BIT7

/* Free 0x0B2C ~ 0x0B2F */

/* ### 0x0B30 ~ 0x0B5F
 * For PD dump tool used (DO NOT move to other address)
 */
#define u8PDT_FW_Tunnel_Status      ECMEM_U8(OEMRAMB+0x30)
#define PDT_BUSY                	BIT0
#define PDT_ERROR               	BIT1

#define	u8PDT_I2C_Channel			ECMEM_U8(OEMRAMB+0x31)
#define	u8PDT_FW_Tunnel_Misc		ECMEM_U8(OEMRAMB+0x32)
#define PDT_WIP                 	BIT0

#define	u8PDT_I2C_Addr		    	ECMEM_U8(OEMRAMB+0x33)
#define PDT_I2C_Is_Read         	BIT0    /* 1: I2C read, 0: I2C write */

typedef struct _PDT_Data
{
	UINT8   u8Cmd_Buf[2];			/* [0x35:0x34] - */
	UINT8   u8Byte_Count;			/* [0x36] - */
	UINT8   u8Byte_CRC;				/* [0x37] - */
	UINT8   u8DummyByte[8];			/* [0x3F:0x38] - */
	UINT8   u8Data_Buf[32];			/* [0x5F:0x40] - */
} U_PDT_Data;
#define uPDT_Data               	(*((U_PDT_Data *)(OEMRAMB+0x34)))
#define	PDT_I2C_CMD					uPDT_Data.u8Cmd_Buf
#define	PDT_I2C_Byte_Count			uPDT_Data.u8Byte_Count
#define	PDT_I2C_CRC_Check_Byte		uPDT_Data.u8Byte_CRC
#define PDT_I2C_DATA				uPDT_Data.u8Data_Buf
#define PDT_I2C_DATA_SIZE			32

/* Free 0x0B60 ~ 0x0BEF */

#define u32PDROM_Addr				ECMEM_U32(OEMRAMB+0xF0)
#define u32PDROM_Size				ECMEM_U32(OEMRAMB+0xF4)
#define u8PwrSourceDebounce			ECMEM_U8(OEMRAMB+0xF8)
/* Free 0x0BF9 ~ 0x0BFF */

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM C (0008:0C00 ~ 0008:0CFF)                                         */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
#define u8Barrel_Volt_H				ECMEM_U8(OEMRAMC+0x49)  /* (app) Barrel Voltage (unit is 50mV) */
#define u8Barrel_Volt_L				ECMEM_U8(OEMRAMC+0x4A)
#define u8Barrel_Curr_H				ECMEM_U8(OEMRAMC+0x4B)  /* (app) Barrel Current (unit is 10mA) */
#define u8Barrel_Curr_L				ECMEM_U8(OEMRAMC+0x4C)
#define u8Barrel_Watt_H				ECMEM_U8(OEMRAMC+0x4D)  /* (app) Barrel Watt (unit is 0.5W) */
#define u8Barrel_Watt_L				ECMEM_U8(OEMRAMC+0x4E)

#if (!TYPEC_PD_SUPPORT)
/*
 * 0xC00-0xC7B is reserve for Type-c PD use!!
 */
/* asPDDataS[2] */
#define	asPDDataS					((T_PD_DATA_*)(OEMRAMC+0x00))

/* asPDCntS[2] */
#define asPDCntS					((T_PD_RETRY_*)(OEMRAMC+0x40))

typedef struct _PD_Version
{
	UINT8 u8Data_Buf[8];        	/* PDVerRam[8] */
} U_PD_Version;
#define PD_Version              	(*((U_PD_Version *)(OEMRAMC+0x48)))
#define PDVerRam					PD_Version.u8Data_Buf

#define u8PD_Chip_Version			ECMEM_U8(OEMRAMC+0x50)
#define u8Barrel_Status3			ECMEM_U8(OEMRAMC+0x51)
#define Adp_PowerSource		    	BIT0	/*	1 : Power From this Port */
#define Adp_PowerEnable		    	BIT1	/*	1 : Power From this Port */
#define Adp_PortEnable				BIT5	/*	1 : Enable Port */
//#define u16Barrel_Volt			ECMEM_U16(OEMRAMC+0x5C)
//#define u16Barrel_Curr			ECMEM_U16(OEMRAMC+0x5E)
//#define u16Barrel_Watt			ECMEM_U16(OEMRAMC+0x60)

#elif ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE == MULTI_PD))
#if (TYPEC_PD_TYPE & RTK_PD)
/* ### 0x0C00 ~ 0x0C0F
 * RTK PD Control Flag
 */
#define u8RtkPD_FW_MainVersion		ECMEM_U8(OEMRAMC+0x00)
#define u8RtkPD_FW_SubVersion0		ECMEM_U8(OEMRAMC+0x01)
#define u8RtkPD_FW_SubVersion1		ECMEM_U8(OEMRAMC+0x02)
#define u8RtkPD_FW_Ready			ECMEM_U8(OEMRAMC+0x03)
#define u8RtkPD_Port_Cfg			ECMEM_U8(OEMRAMC+0x04)
#define Rtk_Set_Port_Sink			BIT0
#define rt_set_port2_sink			BIT1	/* for port 2 */
#define Rtk_Set_Port_New_Sink		BIT4
#define rt_set_port2_now_sink		BIT5	/* for port 2 */

#define u8RtkPD_Port_cfg_Dbg_USB_Mode    ECMEM_U8(OEMRAMC+0x05)

typedef struct _PD_INT_STS
{
	UINT8 u8Data_Buf[4];        	/* [0x09:0x06] - RT_INT_STATUS_MASK[4] */
} U_PD_INT_STS;
#define uPD_Int_Sts             	(*((U_PD_INT_STS *)(OEMRAMC+0x06)))
#define RT_INT_STATUS_MASK			uPD_Int_Sts.u8Data_Buf

#define u8RtkPDO_Index				ECMEM_PU8(OEMRAMC+0x0A)	/* [0x0B:0x0A] */
#define u8RtkPD_Message_Len			ECMEM_U8(OEMRAMC+0x0C)
#define u8RtkPD_Port_Int			ECMEM_U8(OEMRAMC+0x0D)
//#define F_Rtk_Int_P0	        	BIT0
//#define F_Rtk_Int_P1	        	BIT1
#define u8RtkPD_PWRSTATE_DlyCNT 	ECMEM_U8(OEMRAMC+0x0E)
#define PWRSTATE_DlyMAXCNT			30	// timebase: 10ms

#if SUPPORT_REIMER_UPDATE
	#define RetimerFWUpdateStatus	ECMEM_U8(OEMRAMC+0x0F)
	#define	TBT_UpdateStart		BIT0
	#define TBT_updateCmdFail	BIT1
	#define TBT_updateCmdDone	BIT2
	#define TBT_updateBBR_Sta	BIT3		// send BBR start cmd success.
	#ifdef SUP_BBR_DEBUG_FLAG
		#define TBT_StartCmdSet		BIT4
	#endif
#else
	/* Free 0x0C0F */
#endif
#endif /* end of (TYPEC_PD_TYPE & RTK_PD) */

#if (TYPEC_PD_TYPE & IFX_PD)
	/* ### 0x0C10 ~ 0x0C1F
	* CCG PD Control Flag
	*/
	#define u8IfxPD_FW1_Ver0		ECMEM_U8(OEMRAMC+0x10)
	#define u8IfxPD_FW1_Comma		ECMEM_U8(OEMRAMC+0x11)
	#define u8IfxPD_FW1_Ver1		ECMEM_U8(OEMRAMC+0x12)
	#define IfxPD_Mem_Reserved1		ECMEM_PU8(OEMRAMC+0x13)	/* [0x1F:0x13] - IfxPD_Mem_Reserved1[13] */
#endif /* end of (TYPEC_PD_TYPE & IFX_PD) */

#if (HP_ALT_MODE_SUPPORT)
/* ### 0x0C20 ~ 0x0C3F
 * CCG/RTK/TI PD Alt Mode Control Flag
 */
#if (TYPEC_PD_TYPE & (RTK_PD | IFX_PD))
	#define PD_User_AltMode_Info	ECMEM_PU8(OEMRAMC+0x20)	/* [0x21:0x20] - PD_User_AltMode_Info[2] */
	#define PD_Type_Of_AltMode	    BIT0
	#define PD_hpAlt_Enter	        BIT1
	#define PD_hpAlt_DiscoverOk	    BIT2
	#define PD_hpAlt_SetConfigOk	BIT3
	#define PD_hpAlt_SendSetPBtn	BIT4
	#define PD_hpAlt_GetVW		    BIT5
	#define PD_hpAlt_GetVWWaitOK	BIT6
	#define PD_hpAlt_PBtnTrig		BIT7

	#define PD_ALTCmdDelay			ECMEM_PU8(OEMRAMC+0x22)	/* [0x23:0x22] - PD_ALTCmdDelay[2] */
	#define HP_ALT_PWRState			ECMEM_PU8(OEMRAMC+0x24) /* [0x25:0x24] - HP_ALT_PWRState[2] */
	#define HP_ALT_LEDSTEP			ECMEM_PU8(OEMRAMC+0x26) /* [0x27:0x26] - HP_ALT_LEDSTEP[2] */
#endif /* end of (TYPEC_PD_TYPE & (RTK_PD | IFX_PD)) */

#if (TYPEC_PD_TYPE & RTK_PD)
	#define RT_HP_ALT_CmdNo			ECMEM_PU8(OEMRAMC+0x28)	/* [0x29:0x28] - RT_HP_ALT_CmdNo[2] */
	#define RT_HP_ALT_DebugLed		ECMEM_PU8(OEMRAMC+0x2A)	/* [0x2B:0x2A] - RT_HP_ALT_DebugLed[2] */
#endif /* end of (TYPEC_PD_TYPE & RTK_PD) */

#if (TYPEC_PD_TYPE & TI_PD)
#define HPALT_VDMCmdTrig			ECMEM_PU8(OEMRAMC+0x2C)	/* [0x2D:0x2C] - HPALT_VDMCmdTrig[2] */
#define HPALT_VDMCmdWait			ECMEM_PU8(OEMRAMC+0x2E)	/* [0x2F:0x2E] - HPALT_VDMCmdWait[2] */

typedef struct _T_HP_ALT_DATA_
{
	union
	{
		UINT8 byte;
		struct
		{
			FIELD UserVIDAltModeExited:     1; /* bit[0] */
			FIELD UserVIDAltModeEntered:    1; /* bit[1] */
			FIELD UserVIDAltModeOtherVDM:   1; /* bit[2] */
			FIELD UserVIDAltModeAttnVDM:    1; /* bit[3] */
			FIELD GetVWireAttention_Done:   1; /* bit[4] */
			FIELD HPALTMode:                1; /* bit[5] */
			FIELD RESERVE:                  2; /* bit[6:7] */
		} field;
	} PD_HP_ALT_STATUS; 		/* BYTE 0x00 */

	union
	{
		UINT8 byte;
		struct
		{
			FIELD HAM_FSM:              4; /* bit[0:3] */
			FIELD HAM_DETECTED:         1; /* bit[4] */
			FIELD HAM_SETTING_CONFIG:   1; /* bit[5] */
			FIELD HAM_VWIRE_ENABLED:    1; /* bit[6] */
			FIELD HAM_VMD_FAILED:       1; /* bit[7] */
		} field;
	} PD_HP_ALT_MODE;			/* BYTE 0x01 */

	UINT8 WaitState;			/* BYTE 0x02 */

	union
	{
		UINT8 byte;
		struct
		{
			FIELD PWR:                  2; /* bit[0:1] */
			FIELD PWR_LAST:             2; /* bit[2:3] */
			FIELD PWRLED:               2; /* bit[4:5] */
			FIELD PWRLED_LAST:          2; /* bit[6:7] */
		} field;
	} PD_HP_HOOK_STATE;			/* BYTE 0x03 */

	union
	{
		UINT8 byte;
		struct
		{
			FIELD PWRBTN_DEASSERT:      1; /* bit[0] */
			FIELD PWRBTN_ASSERT:        1; /* bit[1] */
			FIELD PWRBTN_TOGGLE:        1; /* bit[2] */
			FIELD PWRBTN_SAMPLE:        1; /* bit[3] */
			FIELD PWRBTN_ONESHOT:       1; /* bit[4] */
			FIELD LED_VDO_CNT:          3; /* bit[5:7] */
		} field;
	} PD_HP_HOOK_STATUS;		/* BYTE 0x04 */

	union
	{
		UINT8 byte;
		struct
		{
			FIELD DURATION:             7; /* bit[0:6] */
			FIELD Enable:               1; /* bit[7] */
		} field;
	} PD_HP_HOOK_PWRBTN_ASSERT_DURATION;	/* BYTE 0x05 */

	union
	{
		UINT8 byte;
		struct
		{
			FIELD HOOK_POWER_BUTTON_CNT:    4; /* bit[0:3] */
			FIELD TI_HAM_PWRBTN_Pressed:    1; /* bit[4] */
			FIELD RESERVE:                  3; /* bit[5:7] */
		} field;
	} TI_HP_ALT_MODE_MISC_PD; 	/* BYTE 0x06 */

} T_HP_ALT_DATA_, *P_HP_ALT_DATA_;

/* [0x36:0x30] - asHPALTDataS[0] */
/* [0x3D:0x37] - asHPALTDataS[1] */
#define asHPALTDataS				((T_HP_ALT_DATA_*)(OEMRAMC+0x30))
#define PD_MemReserved2				ECMEM_PU8(OEMRAMC+0x3E)	/* [0x3F:0x3E] - PD_MemReserved2[2] */
#endif /* end of (TYPEC_PD_TYPE & TI_PD) */
#endif	/* end of (HP_ALT_MODE_SUPPORT) */

/* ### 0x0C40 ~ 0x0C3F
 * CCG/RTK/TI PD Common Control Flag
 */
#define u8Barrel_Status3			ECMEM_U8(OEMRAMC+0x40)	/* (app) Barrel Status #3 */
#define Adp_PowerSource		    	BIT0	/*	1 : Power From this Port */
#define Adp_PowerEnable		    	BIT1	/*	1 : Power From this Port */
#define Adp_PortEnable				BIT5	/*	1 : Enable Port */

#define u8AdpSource_Status			ECMEM_U8(OEMRAMC+0x41)
#define u16PD_SysVoltage			ECMEM_U16(OEMRAMC+0x42) /* unit is 50mV. */
#define u16PD_SysCurrent			ECMEM_U16(OEMRAMC+0x44) /* unit is 10mA. */
#define u16PD_SysWatt				ECMEM_U16(OEMRAMC+0x46) /* unit is 0.5W. */
#define u8AdpSource_Status_Last		ECMEM_U8(OEMRAMC+0x48)
/* 0x0C49 - 0x0C4E define in top of OEMRAMC */
#define u8PD_Init_Timer				ECMEM_U8(OEMRAMC+0x4F)

#define asPDDataS					((T_PD_DATA_ *)(OEMRAMC+0x50))
/* [7F:50] asPDDataS[0] */
/* [AF:80] asPDDataS[1] */
/*
 * [0x50] - asPDDataS[0].Status0			(app) PD Status #0
 * [0x51] - asPDDataS[0].Status1            (app) PD Status #1
 * [0x52] - asPDDataS[0].Status3            (app) PD Status #3
 * [0x53] - asPDDataS[0].PwrStat            (app) PD Power State
 * [0x54] - asPDDataS[0].SVIDMsgID
 * [0x55] - asPDDataS[0].PwrSwitch
 * [0x57:0x56] - asPDDataS[0].SVID[Hi:Lo]   (app) PD SVID
 * [0x59:0x58] - asPDDataS[0].ContractCurrent[Hi:Lo]      	(app) PD Contact Current
 * [0x5B:0x5A] - asPDDataS[0].ContractVolt[Hi:Lo]         	(app) PD Contact Voltage
 * [0x5D:0x5C] - asPDDataS[0].ContractWatt[Hi:Lo]         	(app) PD Contact Watt
 * [0x5E] - asPDDataS[0].FlowVarIndex
 * [0x61:0x5F] - asPDDataS[0].FlowVar[3]
 * [0x62] - asPDDataS[0].get_svid_dly
 * [0x63] - asPDDataS[0].bdbg0
 * [0x64] - asPDDataS[0].bdbg
 * [0x65] - asPDDataS[0].bdbg2
 * [0x67:0x66] - asPDDataS[0].SVID
 * [0x69:0x68] - asPDDataS[0].ContractCurrent
 * [0x6B:0x6A] - asPDDataS[0].ContractVolt
 * [0x6D:0x6C] - asPDDataS[0].ContractWatt
 * ********** Cypress **********
 * [0x6E] - asPDDataS[0].Pd_TypeCStatus
 * [0x6F] - asPDDataS[0].Pd_PdStatus
 * [0x70] - asPDDataS[0].Pd_SwapResult
 * ********** Ti **********
 * [0x6E] - asPDDataS[0].Status2
 * [0x6F] - asPDDataS[0].DataStat
 * [0x70] - asPDDataS[0].FAStat
 * [0x71] - asPDDataS[0].BC12_Status
 * [0x73:0x72] - asPDDataS[0].BC12Current
 * [0x74] - asPDDataS[0].PD_DP_Status
 * [0x78:0x75] - asPDDataS[0].RDO[4]
 * [0x7C:0x79] - asPDDataS[0].PDO[4]
 * [0x7D] - asPDDataS[0].Status4
 * [0x7E] - asPDDataS[0].RSP_STATUS
 * [0x7F] - asPDDataS[0].Debounce
 */
#define PD_EVENT_LENGTH 16

#if (HP_ALT_MODE_SUPPORT)
	#if (TYPEC_PD_TYPE & RTK_PD)
		#define RT_HP_ALT_VDM_BUF		((T_PD_HP_VDM_DATABUF_*)(OEMRAMC+0xB0))
		#define RT_HP_ALT_VDM_BUF_P0	RT_HP_ALT_VDM_BUF[0]
		#define RT_HP_ALT_VDM_BUF_P1	RT_HP_ALT_VDM_BUF[1]
	#endif
#endif	/* end of (HP_ALT_MODE_SUPPORT) */

#if (TYPEC_PD_TYPE & IFX_PD)
/* ### 0x0CD0 ~ 0x0CFF ###
 * CCG PD Device Control Flag
 */
#define u8PD_Intr_Reg		    	ECMEM_U8(OEMRAMC+0xD0)
#define DEV_INTR                	BIT0
#define PORT0_INTR              	BIT1
#define PORT1_INTR              	BIT2
#define UCSI_INTR               	BIT7

#define u8PD_Int_Process			ECMEM_U8(OEMRAMC+0xD1)
#define F_PD_Int_Idle				0x00
#define F_PD_Int_GetResp			0x01
#define F_PD_Int_DeocdeResp			0x02
#define F_PD_Int_WaitClr			0x03

#define u8PD_DoProc					ECMEM_U8(OEMRAMC+0xD2)	/* (app) CCG PD do Procedure */
#define u8PD_ProcMsg_Length			ECMEM_U8(OEMRAMC+0xD3)
#define u8PD_LastProc				ECMEM_U8(OEMRAMC+0xD4)
#define u8PD_DoProc_Step			ECMEM_U8(OEMRAMC+0xD5)	/* (app) CCG PD do Procedure Step */

/* ### 0x0CD6 ~ 0x0CDF ###
 * PD Resp Code
 */
typedef struct _PD_RspCode_Data
{
	UINT8   u8Dev_Buf[2];   		/* [0xD7:0xD6] - PD_RspCode_Dev[2] */
	UINT8   u8P0_Buf[4];    		/* [0xDB:0xD8] - PD_RspCode_P0[4] */
	UINT8   u8P1_Buf[4];    		/* [0xDF:0xDC] - PD_RspCode_P1[4] */
} U_PD_RspCode_Data;
#define uPD_RspCode             	(*((U_PD_RspCode_Data *)(OEMRAMC+0xD6)))
#define PD_RspCode_Dev				uPD_RspCode.u8Dev_Buf
#define PD_RspCode_P0				uPD_RspCode.u8P0_Buf
#define PD_RspCode_P1				uPD_RspCode.u8P1_Buf

#define u8PD_DevMode				ECMEM_U8(OEMRAMC+0xE0)	/* Device Mode		: reg 0x0000 */
#define u8PD_BootModeReason			ECMEM_U8(OEMRAMC+0xE1)	/* Boot Mode reason	: reg 0x0001 */
#define u8PD_FwVersion0				ECMEM_U8(OEMRAMC+0xE2)	/* Fw Version		: reg 0x0010  BYTE 15 */
#define u8PD_FwVersion1				ECMEM_U8(OEMRAMC+0xE3)	/* Fw Version		: reg 0x0020  BYTE 7 */
#define u8PD_Select_Flag1       	ECMEM_U8(OEMRAMC+0xE4)
#define PD_UCSI_handle          	BIT5    /* 1: For PD USCI flowchart */
#define PD_Flash_done           	BIT6    /* 1: For PD FW upgrader */
#define PD_Flash                	BIT7    /* 1: For PD FW upgrader */
//#define u8PD_SWRst_Count			ECMEM_U8(OEMRAMC+0xE5)
/* Free 0x0CE6 - 0x0CE7 */
//#define PdPendingEvt[PD_EVENT_LENGTH][2]	ECMEM_U8(OEMRAMC+0xE8)
/* Free 0x0CE9 - 0x0CEF */

#define u8Ifx_Pwr_State         	ECMEM_U8(OEMRAMC+0xF0)
#define IFX_Is_S0_mode          	BIT0
#define IFX_Is_S3_mode          	BIT1
#define IFX_Is_S4_mode          	BIT2
#define IFX_Is_S5_mode          	BIT3
#define IFX_Is_OS_mode          	BIT6
#define IFX_Is_Unknow_mode      	BIT7

#define u8IFX_Pwr_Request       	ECMEM_U8(OEMRAMC+0xF1)
#define IFX_Is_OS_Req1           	BIT6
#define IFX_Is_OS_Req2          	BIT7

#define u8TypeC_Port_Enable     	ECMEM_U8(OEMRAMC+0xF2)
#define AlreadyEnable1          	BIT0
#define AlreadyEnable2          	BIT1
#define AlreadyEnableReq1       	BIT2
#define AlreadyDisableReq1      	BIT3
#define AlreadyEnableReq2       	BIT4
#define AlreadyDisableReq2      	BIT5
#define SyncAgain_flag1         	BIT6
#define SyncAgain_flag2         	BIT7

#define u8PD_PortEnable_Count		ECMEM_U8(OEMRAMC+0xF3)
#define u8PD_OSNotify_Count			ECMEM_U8(OEMRAMC+0xF4)
#define u8PD_StableCount			ECMEM_U8(OEMRAMC+0xF5)
#define u8PD_WaitResponse			ECMEM_U8(OEMRAMC+0xF6)
#define u8PD_RST_Count2				ECMEM_U8(OEMRAMC+0xF7)
#define PD_MemReserved4				ECMEM_PU8(OEMRAMC+0xF8)	/* [0xFF:0xF8] PD_MemReserved4[8]*/
#endif	/* end of (TYPEC_PD_TYPE & IFX_PD) */
#else	/* else of  ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE == MULTI_PD)) */

#define u8Barrel_Status3			ECMEM_U8(OEMRAMC+0x51)
#define Adp_PowerSource		    	BIT0	/*	1 : Power From this Port */
#define Adp_PowerEnable		    	BIT1	/*	1 : Power From this Port */
#define Adp_PortEnable				BIT5	/*	1 : Enable Port */

#define u8AdpSource_Status			ECMEM_U8(OEMRAMC+0x41)
#define u16PD_SysVoltage			ECMEM_U16(OEMRAMC+0x42) /* unit is 50mV. */
#define u16PD_SysCurrent			ECMEM_U16(OEMRAMC+0x44) /* unit is 10mA. */
#define u16PD_SysWatt				ECMEM_U16(OEMRAMC+0x46) /* unit is 0.5W. */
#define u8AdpSource_Status_Last		ECMEM_U8(OEMRAMC+0x48)
#define u8PD_Init_Timer				ECMEM_U8(OEMRAMC+0x4F)

#endif	/* end of (TYPEC_PD_SUPPORT) */

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
/* OEM RAM D (0008:0D00 ~ 0008:0DFF)                                         */
/* RAM 0xD00 ~ 0xD9F it public for individual PD controller usage such as TI/CYPRESS */
/* RAM 0xDA0 ~ 0xDCF shall reserve for UCSI PPM handler of EC site           */
/* RAM 0xDD0 ~ 0xDFF must reserve and dedicate for BIOS exchange             */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
/*****************************************************************************/
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE == MULTI_PD))
#if (UCSI_SUPPORT)
#define u8UCSI_Tunnel_Proc			ECMEM_U8(OEMRAMD+0x00)
#define u8UCSI_Tunnel_Step			ECMEM_U8(OEMRAMD+0x01)
#define u8UCSI_Int_Status       	ECMEM_U8(OEMRAMD+0x02)
#define Device_Interrup         	BIT0
#define Port0_Interrupt         	BIT1
#define Port1_Interrupt         	BIT2
#define UCSI_Read_Interrupt     	BIT7

#define u8UCSI_OPM_Read_Done    	ECMEM_U8(OEMRAMD+0x03)
#define OPM_Read_Done_Flag      	BIT0
#define HPI_Need_CHK_UCSI       	BIT7

#define u8UCSI_Status_Reg       	ECMEM_U8(OEMRAMD+0x04)
#define B0_UCSI_START           	BIT0
#define B1_CMD_IN_PROCESS       	BIT1
#define B2_EVENT_PENDING        	BIT2

/* Free 0x0D05 - 0x0D0F */

/* ### 0x0D10 ~ 0x0D2D ###
 * UCSI_TUNNEL_Buffer[30]
 */
typedef struct _UCSI_Tunnel_Data
{
	UINT8   u8Data_Buf[30];			/* [2D:10] UCSI Tunnel Data Buffer */
} U_UCSI_Tunnel;
#define uUCSI_Tunnel            	(*((U_UCSI_Tunnel *)(OEMRAMD+0x10)))
#define UCSI_TUNNEL_Buffer			uUCSI_Tunnel.u8Data_Buf

/* Free 0x0D2E - 0x0D2F */

#define U_pPPM						((T_PPM_HANDLE *)(OEMRAMD+0x30))
#define pPPM						(*U_pPPM)

/* Free 0x0D61 - 0x0DCF */

/* ### 0x0DD0 ~ 0x0DFF ###  (It shall be fixed at this address for BIOS/PPM access)
 * Totally 48 bytes (UCSI Data Buffer) for UCSI OPM <--> PPM data exchange
 */
#define uUCSI_EC_Data            	(*((U_UCSI_Data *)(OEMRAMD+0xD0)))
#define UCSI_EC_Ver             	uUCSI_EC_Data.u8Ver_Buf
#define UCSI_EC_Rev             	uUCSI_EC_Data.u8Rev_Buf
#define UCSI_EC_CCI             	uUCSI_EC_Data.u8CCI_Buf
#define UCSI_EC_CTRL            	uUCSI_EC_Data.u8CTRL_Buf
#define UCSI_EC_MGI             	uUCSI_EC_Data.u8MGI_Buf
#define UCSI_EC_MGO             	uUCSI_EC_Data.u8MGO_Buf
#define UCSI_Data					ECMEM_PU8(OEMRAMD+0xD0)

#endif /*(UCSI_SUPPORT)*/
#endif /*((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE == MULTI_PD))*/

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM E (0008:0E00 ~ 0008:0EFF)                                         */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
#define u8PD_FW_Tunnel_Status   	ECMEM_U8(OEMRAME+0x00)
#define PFT_BUSY                	BIT0
#define PFT_ERROR               	BIT1
#define	u8PFT_I2C_Addr		    	ECMEM_U8(OEMRAME+0x01)
#define PFT_I2C_Is_Read         	BIT0    /* 1: I2C read, 0: I2C write */

/* ### 0x0E02 ~ 0x0E87 ###
 * For PD FW Update Used - I2C Tunnel Data Buffer
 */
typedef struct _PFT_Data
{
	UINT8   u8Cmd_Buf[2];			/* [0x03:0x02] - */
	UINT8   u8Byte_Count;			/* [0x04] - */
	UINT8   u8Byte_CRC;				/* [0x05] - */
	UINT8   u8Data_Buf[130];		/* [0x87:0x06] - */
} U_PFT_Data;
#define uPFT_Data               	(*((U_PFT_Data *)(OEMRAME+0x02)))
#define	PFT_I2C_CMD					uPFT_Data.u8Cmd_Buf
#define	PFT_I2C_Byte_Count			uPFT_Data.u8Byte_Count
#define	PFT_I2C_CRC_Check_Byte		uPFT_Data.u8Byte_CRC
#define PFT_I2C_DATA				uPFT_Data.u8Data_Buf
#define PFT_I2C_DATA_SIZE			130
#define	u8PD_FW_Tunnel_Misc			ECMEM_U8(OEMRAME+0x88)
#define PFT_WIP                 	BIT0
#define	u8PFT_I2C_Channel			ECMEM_U8(OEMRAME+0x89)
#define u8I2C_Channel_Use_Status	ECMEM_U8(OEMRAME+0x8A)
#define I2C_Channel_Use_STATUS_NAP      0x00
#define I2C_Channel_Use_STATUS_PD       0x01	/* for IFX FW update tunnel */
#define I2C_Channel_Use_STATUS_Color    0x02	/* for dream color tunnel */
#define I2C_Channel_Use_STATUS_Tool     0x03    /* for PD dump tool tunnel */
/* Free 0x0E8B */
#define u32Adp_Watt					ECMEM_U32(OEMRAME+0x8C)

#if (PLATFORM_ID == INTEL_PLATFORM)
/* ### 0x0E90 ~ 0x0EBF ###
 * PECI PL Data Buffer
 */
typedef struct _PECI_PL_Data
{
	UINT16 u16WPL1_Buf[4];      		/* [0x97:0x90] - PECI_WPL1_Buffer[4] */
	UINT16 u16WPL2_Buf[4];      		/* [0x9F:0x98] - PECI_WPL2_Buffer[4] */
	UINT16 u16WPL4_Buf[4];      		/* [0xA7:0xA0] - PECI_WPL4_Buffer[4] */
} U_PECI_PL_Data;
#define uPECI_PL_Data           	(*((U_PECI_PL_Data *)(OEMRAME+0x90)))
#define PECI_WPL1_Buffer     		uPECI_PL_Data.u16WPL1_Buf
#define PECI_WPL2_Buffer      		uPECI_PL_Data.u16WPL2_Buf
#define PECI_WPL4_Buffer      		uPECI_PL_Data.u16WPL4_Buf
#if (HP_GAMING_MODEL)
	#define PECI_OCP_Buffer_Index           0
	#define VGAtemp_Buffer_Index            1
	#define PECI_NV_Buffer_Index       	    2
	#define PECI_OGH_Buffer_Index   	    3
#else
	#define PECI_OCP_Buffer_Index           0
	#define PECI_ThermistorDPF_Buffer_Index 1
	#define PECI_OMC_Buffer_Index           2
	#define VGAtemp_Buffer_Index            3
#endif
#define u16PECI_PL1Watts        	ECMEM_U16(OEMRAME+0xA8)
#define u16PECI_PL2Watts        	ECMEM_U16(OEMRAME+0xAA)
#define	u16PECI_PL4Watts        	ECMEM_U16(OEMRAME+0xAC)
/* Free 0x0EAE ~ 0x0EAF */
#define	u32PECI_Accumulated_Energy  ECMEM_U32(OEMRAME+0xB0)
#define	u32PECI_Accumulated_Energy_Last  ECMEM_U32(OEMRAME+0xB4)
/* Free 0x0EB8 ~ 0x0EBF */
#else	/* AMD Platform */
#define	APML_PCB_SENSOR_APU 		ECMEM_U16(OEMRAME+0x90)
#define	APML_PCB_SENSOR_REMOTE 		ECMEM_U16(OEMRAME+0x92)
#define	APML_PCB_SENSOR_GPU 		ECMEM_U16(OEMRAME+0x94)
#define	u8APML_Counter 				ECMEM_U8(OEMRAME+0x96)
#define u8MPL_Event					ECMEM_U8(OEMRAME+0x97)
//#define	STT_Thermistor_exist 		ECMEM_U8(OEMRAME+0x98)
/* Free 0x0E99 ~ 0x0E9B */
typedef struct _Msg_Out_Buf
{
	UINT8 u8Msg_Out_Buf[4];			/* [0x9F:0x9C] - */
} U_Msg_Out_Buf;
#define Msg_Out_STT					(*((U_Msg_Out_Buf *)(OEMRAME+0x9C)))

#define	u16APU_Temp 				ECMEM_U16(OEMRAME+0xA0)
#define	u16Remote_Temp 				ECMEM_U16(OEMRAME+0xA2)
#define	u16GPU_Temp 				ECMEM_U16(OEMRAME+0xA4)

//#define	APU_Temp_Int 				ECMEM_U8(OEMRAME+0xA0)
//#define	APU_Temp_Float 				ECMEM_U8(OEMRAME+0xA1)
//#define	Remote_Temp_Int 			ECMEM_U8(OEMRAME+0xA2)
//#define	Remote_Temp_Float 			ECMEM_U8(OEMRAME+0xA3)
//#define	GPU_Temp_Int 				ECMEM_U8(OEMRAME+0xA4)
//#define	GPU_Temp_Float 				ECMEM_U8(OEMRAME+0xA5)
//#define	TM_APU_Temp_Int 			ECMEM_U8(OEMRAME+0xA6)
//#define	TM_APU_Temp_Float 			ECMEM_U8(OEMRAME+0xA7)
//#define	TM_Remote_Temp_Int 			ECMEM_U8(OEMRAME+0xA8)
//#define	TM_Remote_Temp_Float 		ECMEM_U8(OEMRAME+0xA9)
//#define	TM_GPU_Temp_Int 			ECMEM_U8(OEMRAME+0xAA)
//#define	TM_GPU_Temp_Float 			ECMEM_U8(OEMRAME+0xAB)
#define	ThermalIC1_Int 				ECMEM_U8(OEMRAME+0xAC)
#define	ThermalIC1_Float 			ECMEM_U8(OEMRAME+0xAD)
#define	ThermalIC2_Int 				ECMEM_U8(OEMRAME+0xAE)
#define	ThermalIC2_Float 			ECMEM_U8(OEMRAME+0xAF)

#define	ThermalIC3_Int 				ECMEM_U8(OEMRAME+0xB0)
#define	ThermalIC3_Float 			ECMEM_U8(OEMRAME+0xB1)

#define	u16Thermistor1_Temp			ECMEM_U16(OEMRAME+0xB2)
#define	u16Thermistor2_Temp			ECMEM_U16(OEMRAME+0xB4)
#define	u16Thermistor3_Temp			ECMEM_U16(OEMRAME+0xB6)
#define	u16Thermistor4_Temp			ECMEM_U16(OEMRAME+0xB8)

//#define	Thermistor1_Int 			ECMEM_U8(OEMRAME+0xB2)
//#define	Thermistor1_Float 			ECMEM_U8(OEMRAME+0xB3)
//#define	Thermistor2_Int 			ECMEM_U8(OEMRAME+0xB4)
//#define	Thermistor2_Float 			ECMEM_U8(OEMRAME+0xB5)
//#define	Thermistor3_Int 			ECMEM_U8(OEMRAME+0xB6)
//#define	Thermistor3_Float 			ECMEM_U8(OEMRAME+0xB7)
//#define	Thermistor4_Int 			ECMEM_U8(OEMRAME+0xB8)
//#define	Thermistor4_Float 			ECMEM_U8(OEMRAME+0xB9)
/* Free 0x0EB8 ~ 0x0EBF */
#endif

/* Free 0x0EC0 ~ 0x0EC3 */
#define u8FactoryLedTestR_Custom	ECMEM_U8(OEMRAME+0xC4)
#define u8FactoryLedTestG_Custom	ECMEM_U8(OEMRAME+0xC5)
#define u8FactoryLedTestB_Custom	ECMEM_U8(OEMRAME+0xC6)
/* Free 0x0EC7 ~ 0x0ECF */

/* ### 0x0EE0 ~ 0x0EFF ###
 * OGH 4 zone color data (DO NOT add other ECRAM or move these ECRAM)
 */
#define u8Led_WmiCmd             	ECMEM_U8(OEMRAME+0xE0)
#define Led_Bios_OK          		BIT5       // BIOS set BIOS menu ok
#define u8Wmi_Brightness         	ECMEM_U8(OEMRAME+0xE1)
#define u8Wmi_ColorMode          	ECMEM_U8(OEMRAME+0xE2)
#define u8Red_Color0              	ECMEM_U8(OEMRAME+0xE3)
#define u8Green_Color0            	ECMEM_U8(OEMRAME+0xE4)
#define u8Blue_Color0             	ECMEM_U8(OEMRAME+0xE5)
#define u8Red_Color1             	ECMEM_U8(OEMRAME+0xE6)
#define u8Green_Color1           	ECMEM_U8(OEMRAME+0xE7)
#define u8Blue_Color1            	ECMEM_U8(OEMRAME+0xE8)
#define u8Red_Color2            	ECMEM_U8(OEMRAME+0xE9)
#define u8Green_Color2          	ECMEM_U8(OEMRAME+0xEA)
#define u8Blue_Color2            	ECMEM_U8(OEMRAME+0xEB)
#define u8Red_Color3             	ECMEM_U8(OEMRAME+0xEC)
#define u8Green_Color3           	ECMEM_U8(OEMRAME+0xED)
#define u8Blue_Color3            	ECMEM_U8(OEMRAME+0xEE)
/* Free 0x0EEF */

/* 0x0EF0 ~ 0x0EFB (ASL Code: BRGB) DO NOT USE */
#define u8Wmi_Brightness_ON_OFF		ECMEM_U8(OEMRAME+0xFC)
#define OMCC_ON_OFF					BIT7	//0:all off 1:all on bios write
#define u8Wmi_Brightness_ON_OFF_back	ECMEM_U8(OEMRAME+0xFD)
#define OMCC_ON_OFF					BIT7	//0:all off 1:all on ec backup

/* Free 0x0EFF */

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM F (0008:0F00 ~ 0008:0FFF)                                         */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
#define u8OOB_PECI_Flag		        ECMEM_U8(OEMRAMF+0x00)
#define peci_from_oob_enable        BIT0
#define Timeout_Wait_Put_OOB_Msg    BIT1
#define u8OOB_FailedCount		    ECMEM_U8(OEMRAMF+0x01)
#define u8OOB_Timeout			    ECMEM_U8(OEMRAMF+0x02)
#define u8OOB_PECICompletionCodeFail	ECMEM_U8(OEMRAMF+0x03)

/* ### 0x0F04 ~ 0x0F0F ###
 * SPI Data Buffer
 */
typedef struct _eSPI_Data
{
	UINT8   u8Data_Buf[12];			/* [0x0F:0x04] - SPI Data Buffer */
} U_eSPI_Data;
#define uESPI_Data              	(*((U_eSPI_Data *)(OEMRAMF+0x04)))
#define eSPI_RTC_DATA		    	uESPI_Data.u8Data_Buf
/* Free 0x0F10 ~ 0x0F47 */

/* ### 0x0F48 ~ 0x0F68 ###
 * MailBox Data Buffer
 */
typedef struct _MBOX_SMBus
{
	UINT8   u8Data_Buf[32];			/* [0x67:0x48] - Mail-Box Data Buffer */
	UINT8   u8Data_Len;				/* [0x68] - Length of Mail-Box Data Buffer */
} U_MBOX_SMBus;
#define uMBox_Smbus             	(*((U_MBOX_SMBus*)(OEMRAMF+0x48)))
#define MBox_SMBus_BCount       	uMBox_Smbus.u8Data_Len
#define MBox_SMBus_Data         	uMBox_Smbus.u8Data_Buf
/* Free 0x0F69 ~ 0x0F6F */

/* ### 0x0F70 ~ 0x0FA7 ###
 * IR Sensor Configuration / Data Variable
 */
typedef struct _IR_Value
{
	UINT8   u8Version[2];			/* [0x71:0x70] */
	UINT8	u8K_Value[2];			/* [0x73:0x72] */
	UINT8	u8D_Value[2];			/* [0x75:0x74] */
	UINT8	u8O_Value[2];			/* [0x77:0x76] */
	UINT8	u8KL_Value[2];			/* [0x79:0x78] */
	UINT8	u8Temp_Data_BK[6];		/* [0x7F:0x7A] */
} U_IR_Value;
#define uIR_Value					(*((U_IR_Value*)(OEMRAMF+0x70)))
#define IR_Version					uIR_Value.u8Version
#define IR_Kvalue					uIR_Value.u8K_Value
#define IR_Dvalue					uIR_Value.u8D_Value
#define IR_Ovalue					uIR_Value.u8O_Value
#define IR_KLvalue					uIR_Value.u8KL_Value
#define IR_Temp_Data_BK				uIR_Value.u8Temp_Data_BK

#define u16IR_Access_Fail_Cnt		ECMEM_U16(OEMRAMF+0x80)
#define u16IR_K_Value_Fail_Cnt		ECMEM_U16(OEMRAMF+0x82)
#define u16IR_D_Value_Fail_Cnt		ECMEM_U16(OEMRAMF+0x84)
#define u16IR_O_Value_Fail_Cnt		ECMEM_U16(OEMRAMF+0x86)
#define u16IR_KL_Value_Fail_Cnt		ECMEM_U16(OEMRAMF+0x88)
#define u16IR_Rst_Cnt				ECMEM_U16(OEMRAMF+0x8A)
#define u8IR_Fail_Cnt				ECMEM_U8(OEMRAMF+0x8C)
#define u8IR_Lock_Cnt				ECMEM_U8(OEMRAMF+0x8D)
#define u8IR_Error_Status			ECMEM_U8(OEMRAMF+0x8E)
#define IR_FW_VER_ERROR				BIT0
#define WRITE_K_VALUE_FAIL			BIT1
#define WRITE_D_VALUE_FAIL			BIT2
#define WRITE_O_VALUE_FAIL			BIT3
#define WRITE_KL_VALUE_FAIL			BIT4
#define ACCESS_IR_FAIL				BIT5
#define u8IR_Error_Status_1			ECMEM_U8(OEMRAMF+0x8F)
#define IR_SENSOR_LOCKED			BIT0
#define AMBIENT_ABNORMAL			BIT1
#define OBJECT_ABNORMAL				BIT2

typedef struct _IR_DATA
{
	UINT8   u8Data_Buf[8];			/* [0x97:0x90] - */
} U_IR_DATA;
#define uIR_Data                	(*((U_IR_DATA * )(OEMRAMF+0x90)))
#define	IR_8S_TempBuff				uIR_Data.u8Data_Buf

#define	u8IR_8S_Index	    		ECMEM_U8(OEMRAMF+0x98)
#define	u8IR_8S_Temp	        	ECMEM_U8(OEMRAMF+0x99)
#define	u8Ambient_Temp	        	ECMEM_U8(OEMRAMF+0x9A)
#define	u8Object_Temp	        	ECMEM_U8(OEMRAMF+0x9B)
#define	u8IR_Debounce	        	ECMEM_U8(OEMRAMF+0x9C)
#define	u8IR_Debounce2	        	ECMEM_U8(OEMRAMF+0x9D)
#define u8IR_Sensor_Ctrl			ECMEM_U8(OEMRAMF+0x9E)
#define DUMP_IR_RAW_DATA			BIT0
#define IRSleep						BIT1
#define u8IR_Service_Status			ECMEM_U8(OEMRAMF+0x9F)
#define SET_PWR_ON_RESET			0x00
#define READ_FW_VER_STEP1			0x01
#define READ_FW_VER_STEP2			0x02
#define READ_K_VALUE_STEP1			0x03
#define READ_K_VALUE_STEP2			0x04
#define WRITE_K_LSB_STEP1			0x05
#define WRITE_K_LSB_STEP2			0x06
#define WRITE_K_MSB_STEP1			0x07
#define WRITE_K_MSB_STEP2			0x08
#define READ_D_VALUE_STEP1			0x09
#define READ_D_VALUE_STEP2			0x0A
#define WRITE_D_LSB_STEP1			0x0B
#define WRITE_D_LSB_STEP2			0x0C
#define WRITE_D_MSB_STEP1			0x0D
#define WRITE_D_MSB_STEP2			0x0E
#define READ_O_VALUE_STEP1			0x0F
#define READ_O_VALUE_STEP2			0x10
#define WRITE_O_LSB_STEP1			0x11
#define WRITE_O_LSB_STEP2			0x12
#define WRITE_O_MSB_STEP1			0x13
#define WRITE_O_MSB_STEP2			0x14
#define READ_KL_VALUE_STEP1			0x15
#define READ_KL_VALUE_STEP2			0x16
#define WRITE_KL_LSB_STEP1			0x17
#define WRITE_KL_LSB_STEP2			0x18
#define WRITE_KL_MSB_STEP1			0x19
#define WRITE_KL_MSB_STEP2			0x1A
#define CHECK_IR_VALUE_DONE			0x1B
#define READ_IR_SENSOR_TEMP			0x1C
#define READ_IR_SENSOR_Sleep		0x1D
#define READ_IR_SENSOR_WakeUp		0x1E

#define	u8IR_WR_K_Cnt	    		ECMEM_U8(OEMRAMF+0xA0)
#define	u8IR_WR_D_Cnt	    		ECMEM_U8(OEMRAMF+0xA1)
#define	u8IR_WR_O_Cnt	    		ECMEM_U8(OEMRAMF+0xA2)
#define	u8IR_WR_KL_Cnt	    		ECMEM_U8(OEMRAMF+0xA3)
#define	u16Total_IR_WR_Cnt	    	ECMEM_U16(OEMRAMF+0xA4)
#define	u8IR_GPU_OTP_Time       	ECMEM_U8(OEMRAMF+0xA6)
#define	u8IR_Init_Proc				ECMEM_U8(OEMRAMF+0xA7)
#define Init_Start					0x00
#define Init_Done					0x5A
#define Init_Fail					0xFE

#define	u8KBDisable_InitCount   	ECMEM_U8(OEMRAMF+0xA8)
/* Free 0x0FA9 ~ 0x0FC7 */

/* ### 0x0FC8 ~ 0x0FF7 ###
 * Power Limit Control  Variable
 */
#define u8Thm_PL1_SPL_Change   		ECMEM_U8(OEMRAMF+0xC8)
/* Free 0x0FC9 */
#define	u16PL1_HiLimit_Watt 		ECMEM_U16(OEMRAMF+0xCA)
#define	u16PL1_LoLimit_Watt 		ECMEM_U16(OEMRAMF+0xCC)
#define u16DPL1_Offset         		ECMEM_U16(OEMRAMF+0xCE)
#define u16OCP_DPL1_Watts      		ECMEM_U16(OEMRAMF+0xD0)
#define u8DPL1_Debounce_Count   	ECMEM_U8(OEMRAMF+0xD2)
/* Free 0x0FD3 */
#define u16OCP_DPL2_Watts      		ECMEM_U16(OEMRAMF+0xD4)
/* Free 0x0FD6 ~ 0x0FD7 */
#define u16CPU_Watt   				ECMEM_I16(OEMRAMF+0xD8)
#define u16SysI_Watt   				ECMEM_I16(OEMRAMF+0xDA)	/* (app) SYS_I Watt*/
#define u16Other_Watt   			ECMEM_I16(OEMRAMF+0xDC)
#define u16Charge_Watt   			ECMEM_I16(OEMRAMF+0xDE)
#define u16PECI_PL4_wrWatt	    	ECMEM_U16(OEMRAMF+0xE0)
#define u16PECI_RDPL4        	    ECMEM_U16(OEMRAMF+0xE2)
#define u16PECI_Max_PL4		    	ECMEM_U16(OEMRAMF+0xE4)
#define u16PECI_DCMode_PL4	    	ECMEM_U16(OEMRAMF+0xE6)
/* Free 0x0FE8 ~ 0x0FEA */
#define u8MSWake_Code				ECMEM_U8(OEMRAMF+0xEB)
#define u8GPU_Enable_WA_Timer    	ECMEM_U8(OEMRAMF+0xEC)
#define u8Steven_Test0         		ECMEM_U8(OEMRAMF+0xED)
#define u8Steven_Test1         		ECMEM_U8(OEMRAMF+0xEE)
#define u8Steven_Test2         		ECMEM_U8(OEMRAMF+0xEF)

/* ### 0x0FF0 ~ 0x0FFF ###
 * M.S Wake up Source Variable
 */
typedef struct _Wakeup_Reason
{
	UINT8   u8Wake_Readon_Buf[16];	/* [0xFF:0xF0] - */
} U_Wakeup_Reason;
#define u_WakeUpReason_Array		(*((U_Wakeup_Reason *)(OEMRAMF+0xF0)))
#define WakeUpReason_Array			u_WakeUpReason_Array.u8Wake_Readon_Buf

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 10 (0008:1000 ~ 0008:10FF)                                        */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE == MULTI_PD))
#if (TYPEC_PD_TYPE & TI_PD)

//------------------------------------------------
//--- PDx_HAM_FSM definitions [BEGIN]
//------------------------------------------------
#define HPALT_IDLE                  0x00
#define HPALT_DETECTED              0x01
#define HPALT_SET_CONFIG            0x02
#define HPALT_getVWIRE_Response     0x03
#define HPALT_getVWIRE_VDM          0x04
#define HPALT_setVWIRE_PWRSTATE     0x05
#define HPALT_setVWIRE_PWRLED       0x06
#define HPALT_waitSendVDMOK         0x0C
#define HPALT_SEND_MSG_to_HOOK      0x0D
#define HPALT_DISCONNECTED          0x0E
#define HPALT_NOTREADY              0x0F
#define HPALT_WaitStateTime			15	// Timebase : 100ms
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
//--- PDx_HP_HOOK_STATE definitions [BEGIN]
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
#define HOOK_at_S4S5   				0
#define HOOK_at_S3     				1
#define HOOK_at_S0     				2
#define HOOK_at_Reset  				3
#define PD_PBAD_DEBOUNCE_DUR		((T_PSWOFF/10)+1)

typedef struct _PD_FW_VER
{
	UINT8   u8FW_Buf[8];			/* [0x07:0x00] - */
} U_PD_FW_VER;
#define uPD_FW_Ver               	(*((U_PD_FW_VER * )(OEMRAM10+0x00)))
#define PDVerRam					uPD_FW_Ver.u8FW_Buf

#define u8PD_Chip_Version			ECMEM_U8(OEMRAM10+0x08)
#define u8PD_WDT_Timer				ECMEM_U8(OEMRAM10+0x09)
#define u8PD_Init_DelayTimer		ECMEM_U8(OEMRAM10+0x0A)
#define u8PD_Mos_FailCount			ECMEM_U8(OEMRAM10+0x0B)
#define wUCSI_Delay_Ready	    	ECMEM_U16(OEMRAM10+0x0C)
#define u16Event_Mask				ECMEM_U16(OEMRAM10+0x0E)
#define u8Event_Port				ECMEM_U8(OEMRAM10+0x10)
#define u8Error_Port				ECMEM_U8(OEMRAM10+0x11)
#define u8PD_Cmd_RetryTimer			ECMEM_U8(OEMRAM10+0x12)
#define u8PD_Set_PDR_DelayTimer		ECMEM_U8(OEMRAM10+0x13)
#define u8PD_Get_Alt_VDOS_Num		ECMEM_U8(OEMRAM10+0x14)
#define u8PD_Get_Alt_SVID_Num		ECMEM_U8(OEMRAM10+0x15)
#define u8PD_Get_Alt_VDM_Num		ECMEM_U8(OEMRAM10+0x16)
#define u8SVID_Array_Idx			ECMEM_U8(OEMRAM10+0x17)
#define u8MID_Array_Idx				ECMEM_U8(OEMRAM10+0x18)
#define u8PD_ALT_Array_Idx			ECMEM_U8(OEMRAM10+0x19)
#define asPDCntS					((T_PD_RETRY_*)(OEMRAM10+0x1A))
/* [0x1D:0x1A] - asPDCntS[0] */
/* [0x21:0x1E] - asPDCntS[1] */
/* Free 0x1022 ~ 0x102F */

typedef struct _PD_Cmd_Data
{
	UINT8   u8Int_Rd_Buf[16];		/* [0x3F:0x30] - */
	UINT8   u8UCSI_PDOs_Buf[32];	/* [0x5F:0x40] - */
	UINT8   u8ALT_GetBuf[32];		/* [0x7F:0x60] - */
	UINT8   u8SVID[16];				/* [0x8F:0x80] - */
	UINT8   u8SMID[32];				/* [0xAF:0x90] - */
	UINT8   u8ALT_Data[32];			/* [0xCF:0xB0] - */
} U_PD_Cmd_Data;
#define uPD_Cmd_Data            	(*((U_PD_Cmd_Data * )(OEMRAM10+0x30)))
#define PD_IntRBuf					uPD_Cmd_Data.u8Int_Rd_Buf
#define UCSI_PDOs_Buffer			uPD_Cmd_Data.u8UCSI_PDOs_Buf
#define GET_ALT_Buffer				uPD_Cmd_Data.u8ALT_GetBuf
#define SAVE_SVID					uPD_Cmd_Data.u8SVID
#define SAVE_MID					uPD_Cmd_Data.u8SMID
#define ALT_DAT_RET					uPD_Cmd_Data.u8ALT_Data
/* Free 0x10D0 ~ 0x10FF */

#endif /* (TYPEC_PD_TYPE & TI_PD) */
#endif /* ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE == MULTI_PD)) */

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 11 (0008:1100 ~ 0008:11FF)                                        */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
/* ### 0x1100 ~ 0x1183 ###
 * PD SMBUS Data Buffer Variable Location
 */
typedef struct _PD_I2C_DATA_BUF
{
	/*
	 * PD_I2C_Read_Buffer[66] : 0x1100 ~ 0x1141
	 * the data format define by command
	 */
	UINT8   u8Read_Buf[66];			/* [0x41:0x00] -  */
	/*
	 * PD_I2C_Write_Buffer[66] : 0x1142 ~ 0x1183
	 * the data format define by command
	 */
	UINT8   u8Write_Buf[66];		/* [0x83:0x42] -  */
} U_PD_I2C_DATA_BUF;
#define uPD_I2C_Data            	(*((U_PD_I2C_DATA_BUF * )(OEMRAM11+0x00)))
#define PD_I2C_Read_Buffer     		uPD_I2C_Data.u8Read_Buf
#define PD_I2C_Write_Buffer     	uPD_I2C_Data.u8Write_Buf

#define u8DTTStatusBack				ECMEM_U8(OEMRAM11+0x84)
#define u8DFTP_AliveTimer			ECMEM_U8(OEMRAM11+0x85)
/* Free 0x1186 ~ 0x1187 */

/* ### 0x1188:0x118F ###
 * IO Expender (IT8013) Location
 */
#define u8IO_GPIO_Get_Reg0			ECMEM_U8(OEMRAM11+0x88)
//#define IO_IAP_BOOT_STATUS_ON		BIT0
//#define IO_ISP_BOOT_CTRL_ON		BIT3
#define u8IO_GPIO_Get_Reg1			ECMEM_U8(OEMRAM11+0x89)
//#define IO_TP_LED_ON				BIT0
//#define IO_PWM_OUT_EN				BIT2
//#define IO_PANEL_RST_ON			BIT3
//#define IO_KB_GPO1_ON				BIT4
//#define IO_MCU_RST_ON				BIT5
#define u8IO_GPIO_Set_Reg0			ECMEM_U8(OEMRAM11+0x8A)
//#define IO_IAP_BOOT_STATUS_ON   	BIT0
//#define IO_ISP_BOOT_CTRL_ON     	BIT3
#define u8IO_GPIO_Set_Reg1			ECMEM_U8(OEMRAM11+0x8B)
//#define IO_TP_LED_ON				BIT0
//#define IO_PWM_OUT_EN				BIT2
//#define IO_PANEL_RST_ON			BIT3
//#define IO_KB_GPO1_ON				BIT4
//#define IO_MCU_RST_ON				BIT5
#define u8GPI_Pin_Status			ECMEM_U8(OEMRAM11+0x8C)
#define GPI0_WWAN_DET				BIT0
#define GPI5_DISABLE_KB				BIT5
#define u8GPO_Pin_Status			ECMEM_U8(OEMRAM11+0x8D)
#define GPO1_WWAN_PWR_OFF			BIT1
#define GPO2_ISH_PWR_OFF			BIT2
#define GPO3_TP_DISABLE				BIT3
#define GPO4_CAPSLED				BIT4
#define GPO6_TS_OFF					BIT6
#define GPO7_TS_RST					BIT7
#define u8GPO_Pin_Status_Mirror		ECMEM_U8(OEMRAM11+0x8E)
#define u8IO_DBG					ECMEM_U8(OEMRAM11+0x8F)

/* ### 0x1190:0x11AF ###
 * IO Expender (IT830x) Location
 */
typedef struct _IO_Debounce_Buf
{
	UINT8	u8Debounce_Cnt[16]; 	/* [0x9F:0x90] - */
} U_IO_Debounce_Buf;
#define uIO_Debounce_Buf            (*((U_IO_Debounce_Buf * )(OEMRAM11+0x90)))
#define IO_DebounceCnt				uIO_Debounce_Buf.u8Debounce_Cnt

#define u8IO_Status                 ECMEM_U8(OEMRAM11+0xA0)
#define IO_InitOK                   BIT0
#define IO_InitFail                 BIT1
#define IO_Stop                     BIT7
#define u8IO_GPDRA                  ECMEM_U8(OEMRAM11+0xA1)
#define u8IO_GPDRB                  ECMEM_U8(OEMRAM11+0xA2)
#define u8IO_GPDRC                  ECMEM_U8(OEMRAM11+0xA3)
#define u8IO_GPDRD                  ECMEM_U8(OEMRAM11+0xA4)
#define u8IO_GPDRE                  ECMEM_U8(OEMRAM11+0xA5)
#define u8IO_GPDRA_BACKUP           ECMEM_U8(OEMRAM11+0xA6)
#define u8IO_GPDRB_BACKUP           ECMEM_U8(OEMRAM11+0xA7)
#define u8IO_GPDRC_BACKUP           ECMEM_U8(OEMRAM11+0xA8)
#define u8IO_GPDRD_BACKUP           ECMEM_U8(OEMRAM11+0xA9)
#define u8IO_GPDRE_BACKUP           ECMEM_U8(OEMRAM11+0xAA)
#define u8IO_KeyRd                  ECMEM_U8(OEMRAM11+0xAB)
#define u8IO_KeyRdTemp              ECMEM_U8(OEMRAM11+0xAC)
#define u8IO_InitFailCnt            ECMEM_U8(OEMRAM11+0xAD)
#define u16IO_InitDelayCnt          ECMEM_U16(OEMRAM11+0xAE)

/* ### 0x11B0 ~ 0x11EF ###
 * Thermal Counter Variable Location
 */
#define u16CPU_Hot_Time	   	    	ECMEM_U16(OEMRAM11+0xB0)
#define u8CPU_8S_Temp_Index     	ECMEM_U8(OEMRAM11+0xB2)
#define u8CPU_Temp_Index        	ECMEM_U8(OEMRAM11+0xB3)
#define u8CPU_Temp_FailCount    	ECMEM_U8(OEMRAM11+0xB4)

typedef struct _CPU_TEMP_DATA
{
	UINT8   bCPU_16S_Temp;			/* [0xB5] - */
	UINT8   bCPU_32S_Temp;			/* [0xB6] - */
	UINT8   bCPU_64S_Temp;			/* [0xB7] - */
	UINT8   CPU_8S_TempBuf[8];  	/* [0xBF:0xB8] - CPU_8S_TempBuff[8] : CPU 8sec buffer */
	UINT8   CPU_32S_TempBuf[4]; 	/* [0xC3:0xC0] - CPU_32S_TempBuff[4] : CPU 32sec buffer */
	UINT8   CPU_64S_TempBuf[2]; 	/* [0xC5:0xC4] - CPU_64S_TempBuff[2] : CPU 64sec buffer */
	UINT8   CPU_Temp_32s_Index;		/* [0xC6] - */
	UINT8   CPU_Temp_64s_Index;		/* [0xC7] - */
} U_CPU_TEMP_DATA;
#define uCPU_Temp_Data          	(*((U_CPU_TEMP_DATA *)(OEMRAM11+0xB5)))
#define CPU_8S_Temp_Data_Buf		uCPU_Temp_Data.CPU_8S_TempBuf
#define u8Core2_Temp_Index      	ECMEM_U8(OEMRAM11+0xC8)  /* The index of cpu core2 offset */
#define u8CPU_TEMP_Backup           ECMEM_U8(OEMRAM11+0xc9)
#define u16DPT_Off_Time				ECMEM_U16(OEMRAM11+0xCA)

typedef struct _GPU_Data
{
	UINT8 u8Data_Buf[4];        	/* [0xCF:0xCC] - data_Buff[4] : GPU data */
} U_GPU_Data;
#define uGPU_Data               	(*((U_GPU_Data *)(OEMRAM11+0xCC)))
#define	GPU_Dx_Data_Buf				uGPU_Data.u8Data_Buf
#define F_PECI_OCP_Index        	0
#define F_Thermistor_Index 			1
#define F_ACDC_Index           		2
#define F_GPU_Temp_Index        	3

#define u8GPU_Dx_Delay_Time     	ECMEM_U8(OEMRAM11+0xD0)
#define u8GPU_PwrDebounce_Trigger	ECMEM_U8(OEMRAM11+0xD1)
#define u8GPU_PwrDebounce_Release	ECMEM_U8(OEMRAM11+0xD2)
#define u8GPU_PwrStep_BIOS_Last		ECMEM_U8(OEMRAM11+0xD3)
#define u16GPU_OTP_S5_Time      	ECMEM_U16(OEMRAM11+0xD4)
#define	u8GPU_OTP_S4_Time			ECMEM_U8(OEMRAM11+0xD6)
#define u8GPU_Temp_FailCount    	ECMEM_U8(OEMRAM11+0xD7)
#define u16GPU_Pwr_QEvent_Time  	ECMEM_U16(OEMRAM11+0xD8)

typedef struct _GPU_AVG_Temp_Data
{
	UINT8   u8Data_Buf[4];         	/* [0xDD:0xDA] - */
} U_GPU_AVG_Temp_Data;
#define uGPU_AVG_Temp_Data      	(*((U_GPU_AVG_Temp_Data *)(OEMRAM11+0xDA)))
#define GPU_Temp_Buf            	uGPU_AVG_Temp_Data.u8Data_Buf
#define GPU_DNotify_Timer			ECMEM_U8(OEMRAM11+0xDE)
/* Free 0x11DF */

#define u16Throttle_Off_Time		ECMEM_U16(OEMRAM11+0xE0)
#define	u8Throttle_On_Time			ECMEM_U8(OEMRAM11+0xE2)
#define u8DC_Prochot_Time			ECMEM_U8(OEMRAM11+0xE3)
#define u16Sys_Hot_Time				ECMEM_U16(OEMRAM11+0xE4)
#define u8thm_Skip_Time				ECMEM_U8(OEMRAM11+0xE6)
#define u8Thmister_Hot_Time			ECMEM_U8(OEMRAM11+0xE7)
#define	u8Thmister_Hot_Cnt			ECMEM_U8(OEMRAM11+0xE8)
#define u8Thermistor_Temp_Step		ECMEM_U8(OEMRAM11+0xE9)
#define u8CPU_Prochot_Count			ECMEM_U8(OEMRAM11+0xEA)
#define u8NV_data					ECMEM_U8(OEMRAM11+0xEB)
#define	u16FanLock_Time				ECMEM_U16(OEMRAM11+0xEC)
#define u16FanLock_Cnt				ECMEM_U16(OEMRAM11+0xEE)


#define u8LDO_Off_Delay_Time		ECMEM_U8(OEMRAM11+0xF0)
#define	u8MCPP_WA_Time1				ECMEM_U8(OEMRAM11+0xF1)
#define	u8MCPP_WA_Time2				ECMEM_U8(OEMRAM11+0xF2)
#define	u8MCPP_TimeOut_Time			ECMEM_U8(OEMRAM11+0xF3)
#define	u8Check_Resume_Ren1			ECMEM_U8(OEMRAM11+0xF4)
#define	u8Check_Resume_Ren2			ECMEM_U8(OEMRAM11+0xF5)
#define	u8Check_Resume_Ren3			ECMEM_U8(OEMRAM11+0xF6)
#define	u8S3_Resume_WA1				ECMEM_U8(OEMRAM11+0xF7)
#define	u8S3_Resume_WA2				ECMEM_U8(OEMRAM11+0xF8)
#define u8S3_Resume_WA3				ECMEM_U8(OEMRAM11+0xF9)
#define u8AC_Out_Learn_Timer		ECMEM_U8(OEMRAM11+0xFA)
#define u8SHDN_Code_Index			ECMEM_U8(OEMRAM11+0xFB) 	/* Next Shdn cause position index */
#define	bTemp1						ECMEM_U8(OEMRAM11+0xFC)
#define	bTemp2						ECMEM_U8(OEMRAM11+0xFD)
#define wTemp1						ECMEM_U16(OEMRAM11+0xFE)

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 12 (0008:1200 ~ 0008:12FF)                                        */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
/* SMBUS Control Flag Variable location on 1200 - 127F
 * Support 8 chanel of  SMBUS
 */
#define u8SMBus1_InUsing        	ECMEM_U8(OEMRAM12+0x00)
#define u8SMBus2_InUsing        	ECMEM_U8(OEMRAM12+0x01)
#define u8SMBus3_InUsing        	ECMEM_U8(OEMRAM12+0x02)
#define u8SMBus4_InUsing        	ECMEM_U8(OEMRAM12+0x03)
#define u8SMBus5_InUsing       		ECMEM_U8(OEMRAM12+0x04)
#define u8SMBus6_InUsing       		ECMEM_U8(OEMRAM12+0x05)
/* Free 0x1206 ~ 0x1207 */

#define u8SMBus1_Index          	ECMEM_U8(OEMRAM12+0x08)
#define u8SMBus2_Index          	ECMEM_U8(OEMRAM12+0x09)
#define u8SMBus3_Index          	ECMEM_U8(OEMRAM12+0x0A)
#define u8SMBus4_Index				ECMEM_U8(OEMRAM12+0x0B)
#define u8SMBus5_Index          	ECMEM_U8(OEMRAM12+0x0C)
#define u8SMBus6_Index          	ECMEM_U8(OEMRAM12+0x0D)
/* Free 0x120E ~ 0x120F */

#define u8SMBus1_Counter        	ECMEM_U8(OEMRAM12+0x10)
#define u8SMBus2_Counter        	ECMEM_U8(OEMRAM12+0x11)
#define u8SMBus3_Counter        	ECMEM_U8(OEMRAM12+0x12)
#define u8SMBus4_Counter			ECMEM_U8(OEMRAM12+0x13)
#define u8SMBus5_Counter			ECMEM_U8(OEMRAM12+0x14)
#define u8SMBus6_Counter			ECMEM_U8(OEMRAM12+0x15)
/* Free 0x1215 ~ 0x1217 */

#define u8SMBus1_TableSize      	ECMEM_U8(OEMRAM12+0x18)
#define u8SMBus2_TableSize      	ECMEM_U8(OEMRAM12+0x19)
#define u8SMBus3_TableSize      	ECMEM_U8(OEMRAM12+0x1A)
#define u8SMBus4_TableSize      	ECMEM_U8(OEMRAM12+0x1B)
#define u8SMBus5_TableSize      	ECMEM_U8(OEMRAM12+0x1C)
#define u8SMBus6_TableSize      	ECMEM_U8(OEMRAM12+0x1D)
/* Free 0x121D ~ 0x121F */

#define u8Service_SMBus1        	ECMEM_U8(OEMRAM12+0x20)
#define u8Service_SMBus2        	ECMEM_U8(OEMRAM12+0x21)
#define u8Service_SMBus3        	ECMEM_U8(OEMRAM12+0x22)
#define u8Service_SMBus4        	ECMEM_U8(OEMRAM12+0x23)
#define u8Service_SMBus5	    	ECMEM_U8(OEMRAM12+0x24)
#define u8Service_SMBus6	    	ECMEM_U8(OEMRAM12+0x25)
/* Free 0x1225 ~ 0x1227 */

#define u8I2C1_Wr_Len           	ECMEM_U8(OEMRAM12+0x28)
#define u8I2C2_Wr_Len           	ECMEM_U8(OEMRAM12+0x29)
#define u8I2C3_Wr_Len           	ECMEM_U8(OEMRAM12+0x2A)
#define u8I2C4_Wr_Len		    	ECMEM_U8(OEMRAM12+0x2B)
#define u8I2C5_Wr_Len          		ECMEM_U8(OEMRAM12+0x2C)
#define u8I2C6_Wr_Len          		ECMEM_U8(OEMRAM12+0x2D)
/* Free 0x122D ~ 0x122F */

#define u8I2C1_Rd_Len           	ECMEM_U8(OEMRAM12+0x30)
#define u8I2C2_Rd_Len           	ECMEM_U8(OEMRAM12+0x31)
#define u8I2C3_Rd_Len           	ECMEM_U8(OEMRAM12+0x32)
#define u8I2C4_Rd_Len           	ECMEM_U8(OEMRAM12+0x33)
#define u8I2C5_Rd_Len           	ECMEM_U8(OEMRAM12+0x34)
#define u8I2C6_Rd_Len           	ECMEM_U8(OEMRAM12+0x35)
/* Free 0x1235 ~ 0x1237 */

/* Free 0x1238 ~ 0x123F */

#define SMBus1_BlockPtr				ECMEM_PPU8(OEMRAM12+0x40)
#define SMBus2_BlockPtr				ECMEM_PPU8(OEMRAM12+0x44)
#define SMBus3_BlockPtr				ECMEM_PPU8(OEMRAM12+0x48)
#define SMBus4_BlockPtr				ECMEM_PPU8(OEMRAM12+0x4C)
#define SMBus5_BlockPtr				ECMEM_PPU8(OEMRAM12+0x50)
#define SMBus6_BlockPtr				ECMEM_PPU8(OEMRAM12+0x54)
/* Free 0x1254 ~ 0x125F */

#define SMBus1_BlockPtr2        	ECMEM_PPU8(OEMRAM12+0x60)
#define SMBus2_BlockPtr2        	ECMEM_PPU8(OEMRAM12+0x64)
#define SMBus3_BlockPtr2        	ECMEM_PPU8(OEMRAM12+0x68)
#define SMBus4_BlockPtr2        	ECMEM_PPU8(OEMRAM12+0x6C)
#define SMBus5_BlockPtr2        	ECMEM_PPU8(OEMRAM12+0x70)
#define SMBus6_BlockPtr2        	ECMEM_PPU8(OEMRAM12+0x74)
/* Free 0x1274 ~ 0x127F */

#define SMBus1_Center_Quick_idx		ECMEM_U8(OEMRAM12+0x80)
#define SMBus2_Center_Quick_idx		ECMEM_U8(OEMRAM12+0x81)
#define SMBus3_Center_Quick_idx		ECMEM_U8(OEMRAM12+0x82)
#define SMBus4_Center_Quick_idx		ECMEM_U8(OEMRAM12+0x83)
#define SMBus5_Center_Quick_idx		ECMEM_U8(OEMRAM12+0x84)
#define SMBus6_Center_Quick_idx		ECMEM_U8(OEMRAM12+0x85)
#define CenterQuick					BIT7
/* Free 0x1285 ~ 0x1287 */

#define uSmbusX_Status              ECMEM_U8(OEMRAM12+0x88)
#define SMBus1_OK                 	BIT0    /* 1 : SMBUS #1 access success */
#define SMBus1_Fail               	BIT1    /* 1 : SMBUS #1 access fail */
#define SMBus2_OK                 	BIT2    /* 1 : SMBUS #2 access success */
#define SMBus2_Fail               	BIT3    /* 1 : SMBUS #2 access fail */
#define SMBus3_OK                 	BIT4    /* 1 : SMBUS #3 access success */
#define SMBus3_Fail               	BIT5    /* 1 : SMBUS #3 access fail */
#define SMBus4_OK                 	BIT6    /* 1 : SMBUS #4 access success */
#define SMBus4_Fail               	BIT7    /* 1 : SMBUS #4 access fail */

#define uSmbusX2_Status             ECMEM_U8(OEMRAM12+0x89)
#define SMBus5_OK                 	BIT0    /* 1 : SMBUS #5 access success */
#define SMBus5_Fail               	BIT1    /* 1 : SMBUS #5 access fail */
#define SMBus6_OK                 	BIT2    /* 1 : SMBUS #6 access success */
#define SMBus6_Fail               	BIT3    /* 1 : SMBUS #6 access fail */

#define u8SMBus_Select          	ECMEM_U8(OEMRAM12+0x8A)
#define SMBus_CenterI2cBufLock		ECMEM_U8(OEMRAM12+0x8B)
#define CenterBufLock				BIT7
#define u8SMBus_SelectChnALL		ECMEM_U8(OEMRAM12+0x8C)
/* Free 0x128C ~ 0x128F */

/* ### 0x1290 ~ 0x129F ###
 * for SMBus utility
 */
#define u8EC_SMBusFlag1				ECMEM_U8(OEMRAM12+0x90)
#define u8EC_SMBusFlag2				ECMEM_U8(OEMRAM12+0x91)
#define u8EC_SMBusFlag3				ECMEM_U8(OEMRAM12+0x92)
#define u8EC_SMBusFlag4				ECMEM_U8(OEMRAM12+0x93)
#define u8EC_SMBusFlag5				ECMEM_U8(OEMRAM12+0x94)
#define DB_S    BIT0
#define DB_R    BIT1
#define DB_RB   BIT2
#define DB_WB   BIT3
#define DB_RW   BIT4
#define DB_WW   BIT5
#define DB_RBB  BIT6
#define DB_WBB  BIT7
/* Free 0x1295 ~ 0x1297 */

#define u8EC_SMBusAddr				ECMEM_U8(OEMRAM12+0x98)
#define u8EC_SMBusCmd				ECMEM_U8(OEMRAM12+0x99)
#define u8EC_SMBusBCount			ECMEM_U8(OEMRAM12+0x9A)
#define u8EC_SMBusAck1				ECMEM_U8(OEMRAM12+0x9B)
#define u8EC_SMBusACDID				ECMEM_U8(OEMRAM12+0x9C)
#define u8SMbus_Byte_Count			ECMEM_U8(OEMRAM12+0x9D)
/* Free 0x129E ~ 0x129F */

typedef struct _EC_SMBus
{
	UINT8 u8Data_Buf[32];			/* 0x12A0~0x12BF - SMBUS Center Data Buffer for ITE Tool */
} U_EC_SMBus;
#define uEC_SMBus               	(*((U_EC_SMBus *)(OEMRAM12+0xA0)))
#define DB_SMBusData				uEC_SMBus.u8Data_Buf
/* Free 0x12C0 ~ 0x12EE */

#define uServiceIdx					ECMEM_U8(OEMRAM12+0xEF)

typedef struct _SRV_DBG
{
	UINT8 u8Data_Buf[16];			/* 0x12F0~0x12FF - Interrupt Service Debug  */
} U_SRV_DBG;
#define uSRV_DBG					(*((U_SRV_DBG *)(OEMRAM12+0xF0)))
#define uServiceDbg               	uSRV_DBG.u8Data_Buf

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 13 (0008:1300 ~ 0008:13FF)                                        */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
#define	LED_Driver					ECMEM_U8(OEMRAM13+0x00)
#define TLC59116_INIT       		BIT0
#define TLC59116_STOP       		BIT1
#define NXP9955B_INIT       		BIT2
#define NXP9955B_STOP       		BIT3
#define NCT7362Y_INIT       		BIT4
#define NCT7362Y_STOP       		BIT5

#define	LED_Address					ECMEM_U8(OEMRAM13+0x01)
#define TLC59116_Addr       		BIT0    //0 : nck,  1:ack
#define NXP9955B_Addr       		BIT1    //0 : nck,  1:ack
#define NCT7362Y_Addr       		BIT2    //0 : nck,  1:ack

#define	LED_Init					ECMEM_U8(OEMRAM13+0x02)
#define Init_Done					0x5A
#define Init_Fail					0xFE

#define OGH_RGB_Patch_MISC			ECMEM_U8(OEMRAM13+0x03)
#define SkipPatch					BIT0

#define u8ColorMode            		ECMEM_U8(OEMRAM13+0x04)
/* Free 0x1305 ~ 0x130F */

typedef struct _ColorZone
{
	UINT8   u8ColorZoneBuf[17];		/* [0x10 - 0x21] - */
} U_ColorZone;
#define uColorZone            		(*((U_ColorZone *)(OEMRAM13+0x10)))
#define ColorZone					uColorZone.u8ColorZoneBuf
/* Free 0x1322 ~ 0x132F */

#define uPatchColorZone            	(*((U_ColorZone *)(OEMRAM13+0x30)))
#define PatchColorZone				uPatchColorZone.u8ColorZoneBuf
/* Free 0x1330 ~ 0x133B */

/* Free 0x133C ~ 0x135F */

/* ### 0x1360 ~ 0x1387 ###
 * HP 4 Zone Power On Animation
 */
typedef struct _RGB_Data
{
	UINT8 Color[3];
} U_RGB_Data;

typedef struct _Animation_Data
{
	U_RGB_Data Zone[4];
} U_Animation_Data;

#define uLEDSpecialBuf				(*((U_Animation_Data *)(OEMRAM13+0x60)))
#define LEDSpecialBuf				uLEDSpecialBuf.Zone
/* Free 0x136C ~ 0x136F */

#define uLEDSpecialTargetBuf		(*((U_Animation_Data *)(OEMRAM13+0x70)))
#define LEDSpecialTargetBuf			uLEDSpecialTargetBuf.Zone
/* Free 0x137C ~ 0x137F */

#define u8LEDSpecialMode			ECMEM_U8(OEMRAM13+0x80)
#define LedPwrOn_Animation			BIT0
#define LedLoadPwrOnDefault 		BIT1
#define LedPwrOn_DelaySync			BIT2
#define u8LEDSpecialModeDlyCnt		ECMEM_U8(OEMRAM13+0x81)
#define u8LEDSpecialModeIndex		ECMEM_U8(OEMRAM13+0x82)
#define u8LEDSpecialModeStep		ECMEM_U8(OEMRAM13+0x83)
#define u8LEDSpecialModeTableSize	ECMEM_U8(OEMRAM13+0x84)
#define u8LEDSpecialModeRunCnt		ECMEM_U8(OEMRAM13+0x85)
#define u8LEDSpecialModeForce		ECMEM_U8(OEMRAM13+0x86)
/* Free 0x1387 */

/* ### 0x1388 ~ 0x138F ###
 * HP diagnostic 4 Zone keyboard backlight wave test mode
 */
typedef struct Test_Mode_S
{
	UINT8 color[4];
} Diag_Test_Mode;

#define u8Led4ZoneTestMode			ECMEM_U8(OEMRAM13+0x88)
#define WaveTest_Enable				BIT0
#define WaveTest_Init  				BIT1
#define u8Led4ZoneTestDelay			ECMEM_U8(OEMRAM13+0x89)
#define u8Led4ZoneTestDir			ECMEM_U8(OEMRAM13+0x8A)
#define From_Centre_To_Sides		0x00
#define From_Sides_To_Centre		0x01
#define From_Right_To_Left			0x02
#define From_Left_To_Right			0x03
#define u8Led4ZoneTesIndex			ECMEM_U8(OEMRAM13+0x8B)
/* Free 0x138C ~ 0x138F */

/* Free 0x1390 ~ 0x13FF */

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 14 (0008:1400 ~ 0008:14FF)                                        */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
/* ### 0x1400 ~ 0x14FF ###
 * uI2C_Ch_Data_Buf Location OEMRAM14+0x00 - OEMRAM14+0xFF
 */
typedef struct _I2C_CH_DATA_BUF
{
	UINT8   u8I2C_Center_Rd_Buf[64];	/* [0x3F:0x00] - */
	UINT8   u8I2C_Center_Wr_Buf[64];	/* [0x7F:0x40] - */
	UINT8   u8I2C_OneShot_Wr_Buf[64];	/* [0xBF:0x80] - */
	UINT8   u8I2C_OneShot_Rd_Buf[64];	/* [0xFF:0xC0] - */
} U_I2C_CH_DATA_BUF;
#define uI2C_Ch_Data_Buf			(*((U_I2C_CH_DATA_BUF *)(OEMRAM14+0x00)))
#define I2C_CENTER_WR_BUFFER		uI2C_Ch_Data_Buf.u8I2C_Center_Wr_Buf
#define I2C_CENTER_RD_BUFFER		uI2C_Ch_Data_Buf.u8I2C_Center_Rd_Buf
#define I2C_WR_BUFFER				uI2C_Ch_Data_Buf.u8I2C_OneShot_Wr_Buf
#define I2C_RD_BUFFER				uI2C_Ch_Data_Buf.u8I2C_OneShot_Rd_Buf

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 15 (0008:1500 ~ 0008:15FF)                                        */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
/* ### 0x1500 ~ 0x15FF ###
 * Ram_Debug_Buffer Location : 0x1500~0x15FE
 * Index of Ram_Debug_Buffer : 0x15FF
 */
typedef struct _RAM_DBG_Data
{
	UINT8   u8Ram_Buf[255];			/* 0x1500~0x15FE - Ram debug buffer */
} U_RAM_DBG_Data;
#define uRam_Debug_Data				(*((U_RAM_DBG_Data *)(OEMRAM15+0x00)))
#define DEBUG_RAM					uRam_Debug_Data.u8Ram_Buf
#define u8Debug_Ram_Index			ECMEM_U8(OEMRAM15+0xFF)

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 16 (0008:1600 ~ 0008:16FF)                                        */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
/* ### 0x1600 ~ 0x16FF ###
 * SPIBuffer Location : 0x1600~0x16FF
 * SPIBuffer[256]  256 bytes SPI read/write buffer
 */
typedef struct _SPI_Data
{
	UINT8   u8Data_Buf[256];		/* 0x1600~0x16FF - SPI buffer */
} U_SPI_Data;
#define uSPI_Data					(*((U_SPI_Data *)(OEMRAM16+0x00)))
#define SPIBuffer					uSPI_Data.u8Data_Buf

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 17 (0008:1700 ~ 0008:17FF)                                        */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
/* ### 0x1700 ~ 0x178F ###
 * Fan Error Log Location
 */
typedef struct _FAN_ERROR_LOG
{
	UINT8   u8Fan_Sts_Log[16];		/* [0x0F:0x00] - */
	UINT16  u16Fan1_Tach_Set[16];	/* [0x2F:0x10] - */
	UINT16  u16Fan1_Tach_Get[16];	/* [0x4F:0x30] - */
	UINT16  u16Fan2_Tach_Set[16];	/* [0x6F:0x50] - */
	UINT16  u16Fan2_Tach_Get[16];	/* [0x8F:0x70] - */
} U_FAN_ERROR_LOG;
#define uFan_Error_Log				(*((U_FAN_ERROR_LOG *)(OEMRAM17+0x00)))
#define FanStatusLog				uFan_Error_Log.u8Fan_Sts_Log
#define Fan1TachSet					uFan_Error_Log.u16Fan1_Tach_Set
#define Fan1TachRead				uFan_Error_Log.u16Fan1_Tach_Get
#define Fan2TachSet					uFan_Error_Log.u16Fan2_Tach_Set
#define Fan2TachRead				uFan_Error_Log.u16Fan2_Tach_Get

#if (IEC62368_S4_SUPPORT)
	#define	u8StillFan_ErrorCount	ECMEM_U8(OEMRAM17+0x90)
	#define StillFanErrorCNT_MAX	180
#endif
/* Free 0x1791 */
#define u16Fan_Stall_Temp_Count     ECMEM_U16(OEMRAM17+0x92)

/* Free 0x1794 ~ 0x179F */

#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE == MULTI_PD))
#if (TYPEC_PD_TYPE & TI_PD)
#define PD_UpdateTimeout			ECMEM_U8(OEMRAM17+0xA0)
#define PDRomLess_WACnt				ECMEM_U8(OEMRAM17+0xA1)

typedef struct TI_PdBattery
{
	union
	{
		UINT16 Raw;
		struct
		{
			UINT16 DelayCount: 15;		/* BIT0 ~ BIT14 */
			UINT16 ReDetectFlag: 1; 	/* BIT15 */
		} raw[2];						/* [0x17A3:0x17A2]/[0x17A5:0x17A4]	*/
	} Ucsi;

} U_TI_PdBattery;
#define PdBattery					(*((U_TI_PdBattery *)(OEMRAM17+0xA2)))
#define NORMAL_CHARGE_REDET_NEED 1
#define NORMAL_CHARGE_REDET_DONE 0
#define pd_battery_Reboot_delay		ECMEM_U16(OEMRAM17+0xA6)

typedef struct pd_battery_update_done
{
	UINT8 U8_update_done[2];			/* [0x17A8]/[0x17A9]	*/
} U_pd_battery_update_done;
#define pd_battery_update_done		(*((U_pd_battery_update_done * )(OEMRAM17+0xA8)))

#define PDPatchModeReadyCnt			ECMEM_U8(OEMRAM17+0xAA)
/* Free 0x17AB  ~ 0x17AF */

typedef struct _TiPDMisc_Data
{
	UINT8 u8TI_SRDY_Retry_Cnt[2];   /* [0xB1:0xB0] - TI_SRDY_Retry_Cnt[2]	*/
	UINT8 u8TI_SRDY_Retry_Delay[2]; /* [0xB3:0xB2] - TI_SRDY_Retry_Delay[2]	*/
	UINT8 u8TI_PS_Rdy_En_Dly[2];    /* [0xB5:0xB4] - TI_PS_Rdy_En_Dly[2]	*/
	UINT8 u8TI_SetPwrRdy_WA[2];     /* [0xB7:0xB6] - TI_SetPwrRdy_WA[2]		*/
	UINT8 u8TI_SetPwrRdy_Dbg[2];    /* [0xB9:0xB8] - TI_SetPwrRdy_Dbg[2]	*/
} U_TiPDMisc_Data;
#define uTiPDMisc_Data              (*((U_TiPDMisc_Data *)(OEMRAM17+0xB0)))
#define TI_SRDY_Retry_Cnt           uTiPDMisc_Data.u8TI_SRDY_Retry_Cnt		/* PD_SRDY_Retry */
#define Default_SDRY_Retry_Cnt		5
#define TI_SRDY_Retry_Delay         uTiPDMisc_Data.u8TI_SRDY_Retry_Delay	/* PD_SRDY_Wait_Cnt */
#define TI_PS_Rdy_En_Dly            uTiPDMisc_Data.u8TI_PS_Rdy_En_Dly		/* ti_ps_rdy_wait */
#define TI_PS_Rdy_To_Set_Path_Dly	5		/* Delay 50ms */
#define TI_SetPwrRdy_WA             uTiPDMisc_Data.u8TI_SetPwrRdy_WA		/* ti_set_pwr_ready_wa */
#define TI_ReConnect_Retry          1
#define TI_SetPwrRdy_Dbg            uTiPDMisc_Data.u8TI_SetPwrRdy_Dbg		/* ti_set_pwr_ready_debug_log */
#endif /* (TYPEC_PD_TYPE & TI_PD) */
#endif /* ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE == MULTI_PD)) */
/* Free 0x17BA ~ 0x17BF */

/* Free 0x17C0 ~ 0x17FF */

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 18 (0008:1800 ~ 0008:18FF)                                        */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
#define u8IdTune4zStatus			ECMEM_U8(OEMRAM18+0x00)
#define ID_TUNE_4Z_DIS				0x00
#define ID_TUNE_4Z_EN				0x01
#define ID_TUNE_4Z_TUNE_R			0x10
#define ID_TUNE_4Z_TUNE_G			0x20
#define ID_TUNE_4Z_TUNE_B			0x30
#define ID_TUNE_4Z_TUNE_BRIGHTNESS	0x40

#define u8IdTune4zR					ECMEM_U8(OEMRAM18+0x01)
#define u8IdTune4zG					ECMEM_U8(OEMRAM18+0x02)
#define u8IdTune4zB					ECMEM_U8(OEMRAM18+0x03)
#define u8IdTune4zBrightness		ECMEM_U8(OEMRAM18+0x04)
/* Free 0x1805 - 0x1807 */
#define u8IdTune4z1R				ECMEM_U8(OEMRAM18+0x08)
#define u8IdTune4z1G				ECMEM_U8(OEMRAM18+0x09)
#define u8IdTune4z1B				ECMEM_U8(OEMRAM18+0x0A)
/* Free 0x180B */
#define u8IdTune4z11R				ECMEM_U8(OEMRAM18+0x0C)
#define u8IdTune4z11G				ECMEM_U8(OEMRAM18+0x0D)
#define u8IdTune4z11B				ECMEM_U8(OEMRAM18+0x0E)
/* Free 0x180F */
#define u8IdTune4z2R				ECMEM_U8(OEMRAM18+0x10)
#define u8IdTune4z2G				ECMEM_U8(OEMRAM18+0x11)
#define u8IdTune4z2B				ECMEM_U8(OEMRAM18+0x12)
/* Free 0x1813 */
#define u8IdTune4z12R				ECMEM_U8(OEMRAM18+0x14)
#define u8IdTune4z12G				ECMEM_U8(OEMRAM18+0x15)
#define u8IdTune4z12B				ECMEM_U8(OEMRAM18+0x16)
/* Free 0x1817 */
#define u8IdTune4z3R				ECMEM_U8(OEMRAM18+0x18)
#define u8IdTune4z3G				ECMEM_U8(OEMRAM18+0x19)
#define u8IdTune4z3B				ECMEM_U8(OEMRAM18+0x1A)
/* Free 0x181B */
#define u8IdTune4z13R				ECMEM_U8(OEMRAM18+0x1C)
#define u8IdTune4z13G				ECMEM_U8(OEMRAM18+0x1D)
#define u8IdTune4z13B				ECMEM_U8(OEMRAM18+0x1E)
/* Free 0x181F */
#define u8IdTune4z4R				ECMEM_U8(OEMRAM18+0x20)
#define u8IdTune4z4G				ECMEM_U8(OEMRAM18+0x21)
#define u8IdTune4z4B				ECMEM_U8(OEMRAM18+0x22)
/* Free 0x1823 */
#define u8IdTune4z14R				ECMEM_U8(OEMRAM18+0x24)
#define u8IdTune4z14G				ECMEM_U8(OEMRAM18+0x25)
#define u8IdTune4z14B				ECMEM_U8(OEMRAM18+0x26)
/* Free 0x1827 */
#define u8IdTune4z5R				ECMEM_U8(OEMRAM18+0x28)
#define u8IdTune4z5G				ECMEM_U8(OEMRAM18+0x29)
#define u8IdTune4z5B				ECMEM_U8(OEMRAM18+0x2A)
/* Free 0x182B */
#define u8IdTune4z15R				ECMEM_U8(OEMRAM18+0x2C)
#define u8IdTune4z15G				ECMEM_U8(OEMRAM18+0x2D)
#define u8IdTune4z15B				ECMEM_U8(OEMRAM18+0x2E)
/* Free 0x182F */
#define u8IdTune4z6R				ECMEM_U8(OEMRAM18+0x30)
#define u8IdTune4z6G				ECMEM_U8(OEMRAM18+0x31)
#define u8IdTune4z6B				ECMEM_U8(OEMRAM18+0x32)
/* Free 0x1833 */
#define u8IdTune4z16R				ECMEM_U8(OEMRAM18+0x34)
#define u8IdTune4z16G				ECMEM_U8(OEMRAM18+0x35)
#define u8IdTune4z16B				ECMEM_U8(OEMRAM18+0x36)
/* Free 0x1837 */
#define u8IdTune4z7R				ECMEM_U8(OEMRAM18+0x38)
#define u8IdTune4z7G				ECMEM_U8(OEMRAM18+0x39)
#define u8IdTune4z7B				ECMEM_U8(OEMRAM18+0x3A)
/* Free 0x183B */
#define u8IdTune4z17R				ECMEM_U8(OEMRAM18+0x3C)
#define u8IdTune4z17G				ECMEM_U8(OEMRAM18+0x3D)
#define u8IdTune4z17B				ECMEM_U8(OEMRAM18+0x3E)
/* Free 0x183F */
#define u8IdTune4z8R				ECMEM_U8(OEMRAM18+0x40)
#define u8IdTune4z8G				ECMEM_U8(OEMRAM18+0x41)
#define u8IdTune4z8B				ECMEM_U8(OEMRAM18+0x42)
/* Free 0x1843 */
#define u8IdTune4z18R				ECMEM_U8(OEMRAM18+0x44)
#define u8IdTune4z18G				ECMEM_U8(OEMRAM18+0x45)
#define u8IdTune4z18B				ECMEM_U8(OEMRAM18+0x46)
/* Free 0x1847 */
#define u8IdTune4z9R				ECMEM_U8(OEMRAM18+0x48)
#define u8IdTune4z9G				ECMEM_U8(OEMRAM18+0x49)
#define u8IdTune4z9B				ECMEM_U8(OEMRAM18+0x4A)
/* Free 0x184B */
#define u8IdTune4z10R				ECMEM_U8(OEMRAM18+0x4C)
#define u8IdTune4z10G				ECMEM_U8(OEMRAM18+0x4D)
#define u8IdTune4z10B				ECMEM_U8(OEMRAM18+0x4E)
/* Free 0x184F */
/* Free 0x1850 ~ 0x187F */

//#define ITempW01                	ECMEM_U16(OEMRAM18+0x80)
#define ITempW02                	ECMEM_U16(OEMRAM18+0x82)
#define ITempDW1                	ECMEM_U32(OEMRAM18+0x84)
#define ITempDW2                	ECMEM_U32(OEMRAM18+0x88)
/* Free 0x188C ~ 0x18EF */

typedef struct _ITE_SIGN
{
	UINT8   u8Data_Buf[16];
} U_ITE_SIGN;
#define uITE_SIGN               	(*((U_ITE_SIGN *)(OEMRAM18+0xF0)))
#define ITE_SIGN_16B            	uITE_SIGN.u8Data_Buf

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 19 (0008:1900 ~ 0008:19FF)                                        */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
/* Free 0x1900 ~ 0x198F */

/* ### 0x1990 ~ 0x19CF ###
 * AMD APML/STT Function
 */
#define apml_pwr_table_Index		ECMEM_U8(OEMRAM19+0x90)
#define apml_pwr_table_Misc			ECMEM_U8(OEMRAM19+0x91)
#define apml_Dbg_0x98				ECMEM_U8(OEMRAM19+0x92)
#define u8APML_Update_Time			ECMEM_U8(OEMRAM19+0x93)

#define apml_pwr_raw_data_Cmd35_TDC	ECMEM_U32(OEMRAM19+0x94)
#define apml_pwr_raw_data_Cmd36_EDC	ECMEM_U32(OEMRAM19+0x98)
#define apml_pwr_raw_data_Cmd3C_P3T	ECMEM_U32(OEMRAM19+0x9C)
#define apml_pwr_raw_data_Cmd30_SPL	ECMEM_U32(OEMRAM19+0xA0)
#define apml_pwr_raw_data_Cmd31_fPPT	ECMEM_U32(OEMRAM19+0xA4)
#define apml_pwr_raw_data_Cmd32_sPPT	ECMEM_U32(OEMRAM19+0xA8)
#define apml_pwr_raw_data_Cmd3B_APU_Only	ECMEM_U32(OEMRAM19+0xAC)

#define u8Apml_RunTime_Ctrl			ECMEM_U8(OEMRAM19+0xB0)
#define apml_chg_lock				BIT0
#define apml_thermal_lock			BIT1
#define apml_mbox_fail				BIT4
#define apml_LV_bypss				BIT6
#define apml_mbox_wait				BIT7
#define apml_runtime_pwr_tbl_currPS		ECMEM_U8(OEMRAM19+0xB1)
#define apml_runtime_pwr_tbl_cmd_step	ECMEM_U8(OEMRAM19+0xB2)
#define apml_runtime_pwr_tbl_waitPS		ECMEM_U8(OEMRAM19+0xB3)
#define apml_runtime_mbox_timeout	ECMEM_U16(OEMRAM19+0xB4)
#define apml_runtime_service_dly	ECMEM_U8(OEMRAM19+0xB6)
#define apml_runtime_pwr_tbl_No		ECMEM_U8(OEMRAM19+0xB7)
#define apml_step_BK				ECMEM_U8(OEMRAM19+0xB8)
#define apml_runtime_SensorID		ECMEM_U8(OEMRAM19+0xB9)
#define apml_runtime_SensorData		ECMEM_U16(OEMRAM19+0xBA)
#define apml_runtime_step			ECMEM_U8(OEMRAM19+0xBC)
#define apml_runtime_fail_cnt		ECMEM_U8(OEMRAM19+0xBD)

/* Free 0x19BC ~ 0x19BF */

#define apml_sesorbuf_len	4
typedef struct _SENSOR_BUF			/* OEMRAM19+0xC0 : OEMRAM19+0xCB  */
{
	UINT8   u8Sensor_Id[apml_sesorbuf_len];		/* [0xC3:0xC0] - */
	UINT16	u16Sensor_Data[apml_sesorbuf_len];	/* [0xCB:0xC4] - */
} U_SENSOR_BUF;
#define uSensor_Buf					(*((U_SENSOR_BUF *)(OEMRAM19+0xC0)))
#define apml_runtime_SensorWaitID	uSensor_Buf.u8Sensor_Id
#define apml_runtime_SensorWaitData	uSensor_Buf.u16Sensor_Data
/* Free 0x19CC ~ 0x19CF */

/* Free 0x19D0 ~ 0x19FF */

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 1A (0008:1A00 ~ 0008:1AFF)                                        */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
/* ### 0x1A00 ~ 0x1A07 ###
 * UART Address List
 */
typedef struct _UART_Addr_Buffer
{
	UINT8 u8List_Buf[8];       		/* [0x07:0x00] - UartSupportAddrList[8] */
} U_UART_Addr_Buffer;
#define uUART_Addr              	(*((U_UART_Addr_Buffer *)(OEMRAM1A+0x00)))
#define UartSupportAddrList     	uUART_Addr.u8List_Buf
/* Free 0x1A08 ~ 0x1A1F */

/* ### 0x1A20 ~ 0x1AFF ###
 * UART Print Buffer
 */
typedef struct _UART_Data_Buffer
{
	UINT8   u8Print_Buf[192];   	/* [0xFF:0x20] PrintBuf[192]*/
} U_UART_Data_Buffer;
#define uUART_Data              	(*((U_UART_Data_Buffer *)(OEMRAM1A+0x20)))
#define PrintBuf					uUART_Data.u8Print_Buf
#define Print_Buf_Len				192

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 1B (0008:1B00 ~ 0008:1BFF)                                        */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
/* Free 0x1B00 ~ 0x1BFF */


/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 1C (0008:1C00 ~ 0008:1CFF)                                        */
/* OEM RAM 1D (0008:1D00 ~ 0008:1DFF)                                        */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
/* ### 0x1C00 ~ 0x1DFF ###
 * uMsg_Info Location OEMRAM1C+0x00 - OEMRAM1D+0xFF
 */
typedef struct _MSG_INFO
{
	UINT8   u8Msg_Index[256];		/* [0x0FF:0x000] - */
	UINT8   u8Msg_Data[256];		/* [0x1FF:0x100] - */
} U_MSG_INFO;
#define uMsg_Info					(*((U_MSG_INFO *)(OEMRAM1C+0x00)))
#define MSG_INDEX					uMsg_Info.u8Msg_Index
#define MSG_DATA					uMsg_Info.u8Msg_Data
#define MSG_RAM_LEN					256

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 1E (0008:1E00 ~ 0008:1EFF)                                        */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
#if (PMIC_FW_UPDATE_MPS_CPU)
	#define u16MPS_CPU_Device_ID_Tbl		ECMEM_U16(OEMRAM1E+0x00)
	#define u16MPS_CPU_Config_ID_Tbl		ECMEM_U16(OEMRAM1E+0x02)
	#define u16MPS_CPU_Version_ID_Tbl		ECMEM_U16(OEMRAM1E+0x04)
	#define u16MPS_CPU_Checksum_Tbl			ECMEM_U16(OEMRAM1E+0x06)

	#define u16MPS_CPU_Device_ID			ECMEM_U16(OEMRAM1E+0x08)
	#define u16MPS_CPU_Config_ID			ECMEM_U16(OEMRAM1E+0x0A)
	#define u16MPS_CPU_Version_ID			ECMEM_U16(OEMRAM1E+0x0C)
	#define u16MPS_CPU_Checksum				ECMEM_U16(OEMRAM1E+0x0E)

	#define u16MPS_CPU_Device_ID_After		ECMEM_U16(OEMRAM1E+0x10)
	#define u16MPS_CPU_Config_ID_After		ECMEM_U16(OEMRAM1E+0x12)
	#define u16MPS_CPU_Version_ID_After		ECMEM_U16(OEMRAM1E+0x14)
	#define u16MPS_CPU_Checksum_After		ECMEM_U16(OEMRAM1E+0x16)
	/* Free 0x1E18 ~ 0x1E1F */

	#define u8MPS_CPU_Fail_Status			ECMEM_U8(OEMRAM1E+0x20)
	#define u8MPS_CPU_Update_Step			ECMEM_U8(OEMRAM1E+0x21)
	#define u8MPS_CPU_MSIC					ECMEM_U8(OEMRAM1E+0x22)
	#define MPS_CPU_Force_Update			BIT0
	#define u8MPS_CPU_Force_Index			ECMEM_U8(OEMRAM1E+0x23)
	/* Free 0x1E24 ~ 0x1E2F */
#elif (PMIC_FW_UPDATE_AOS)
	#define u8AOSVcore_Vendor_ID_CHIP		ECMEM_U8(OEMRAM1E+0x00)
	#define u8AOSVcore_Product_ID_CHIP		ECMEM_U8(OEMRAM1E+0x01)
	#define u8AOSVcore_Config_ID_CHIP		ECMEM_U8(OEMRAM1E+0x02)
	#define u8AOSVcore_Revision_ID_CHIP		ECMEM_U8(OEMRAM1E+0x03)
	#define u8AOSVcore_Config_ID_TBL		ECMEM_U8(OEMRAM1E+0x04)
	#define u8AOSVcore_Revision_ID_TBL		ECMEM_U8(OEMRAM1E+0x05)
	#define u8AOSVcore_Config_ID_ReadBack	ECMEM_U8(OEMRAM1E+0x06)
	#define u8AOSVcore_Revision_ID_ReadBack	ECMEM_U8(OEMRAM1E+0x07)
	/* Free 0x1E08 ~ 0x1E0F */

	#define u8AOSVcore_CRC_Cnt				ECMEM_U8(OEMRAM1E+0x0E)
	#define u8AOSVcore_Rewrit_Cnt			ECMEM_U8(OEMRAM1E+0x0F)

	#define u8AOS_CPU_Fail_Status			ECMEM_U8(OEMRAM1E+0x10)
	#define u8AOS_CPU_Update_Step			ECMEM_U8(OEMRAM1E+0x11)
	#define u8AOS_CPU_MSIC					ECMEM_U8(OEMRAM1E+0x12)
	#define AOS_CPU_Force_Update			BIT0
	#define u8AOS_CPU_Force_Index			ECMEM_U8(OEMRAM1E+0x13)
	/* Free 0x1E14 ~ 0x1E2F */
#elif (PMIC_FW_UPDATE_AOZ)
	#define u8AOZVcore_Device_ID_CHIP		ECMEM_U8(OEMRAM1E+0x00)
	#define u8AOZVcore_Project_ID_CHIP		ECMEM_U8(OEMRAM1E+0x01)
	#define u8AOZVcore_FW_Rev_ID_CHIP		ECMEM_U8(OEMRAM1E+0x02)
	#define u8AOZVcore_Revision_ID_CHIP		ECMEM_U8(OEMRAM1E+0x03)
	#define u8AOZVcore_Project_ID_TBL		ECMEM_U8(OEMRAM1E+0x04)
	#define u8AOZVcore_Revision_ID_TBL		ECMEM_U8(OEMRAM1E+0x05)
	#define u8AOZVcore_Device_ID_TBL		ECMEM_U8(OEMRAM1E+0x06)
	#define u8AOZVcore_Device_ID_ReadBack	ECMEM_U8(OEMRAM1E+0x07)
	#define u8AOZVcore_Project_ID_ReadBack	ECMEM_U8(OEMRAM1E+0x08)
	#define u8AOZVcore_FW_Rev_ID_ReadBack	ECMEM_U8(OEMRAM1E+0x09)
	#define u8AOZVcore_New_Address_TBL		ECMEM_U8(OEMRAM1E+0x0A)
	/* Free 0x1E0B ~ 0x1E0F */

	#define u8AOZVcore_CRC_Cnt				ECMEM_U8(OEMRAM1E+0x0E)
	#define u8AOZVcore_Rewrit_Cnt			ECMEM_U8(OEMRAM1E+0x0F)

	#define u8AOZ_CPU_Fail_Status			ECMEM_U8(OEMRAM1E+0x10)
	#define u8AOZ_CPU_Update_Step			ECMEM_U8(OEMRAM1E+0x11)
	#define u8AOZ_CPU_MSIC					ECMEM_U8(OEMRAM1E+0x12)
	#define AOZ_CPU_Force_Update			BIT0
	#define u8AOZ_CPU_Force_Index			ECMEM_U8(OEMRAM1E+0x13)
	/* Free 0x1E14 ~ 0x1E2F */
#endif
#define u8_PMIC_Device_Type				ECMEM_U8(OEMRAM1E+0x30)
#define u8_PMIC_Device_Status			ECMEM_U8(OEMRAM1E+0x31)
/* Free 0x1E32 ~ 0x1E37 */

/* ### 0x1E38 ~ 0x1EFF ###
 * TI TPS6699x TFU (2K appconfig) update used
 */
#define u8_TFUCtrl						ECMEM_U8(OEMRAM1E+0x38)
#define u8_TFUStateMachine				SD_Ptr_uchar_8(OEMRAM1E+0x39)
/*reserved 1 byte for 2 pd chip */
#define u8_TFUProcRetry					ECMEM_U8(OEMRAM1E+0x3B)
#define MAX_TFUUPDATE_RETRY				3
#define u8_TFUdebug0					ECMEM_U8(OEMRAM1E+0x3C)
/* Free 0x1E3D ~ 0x1E3F */

#define u8_buf							SD_Ptr_uchar_8(OEMRAM1E+0x40)

/*****************************************************************************/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* OEM RAM 1F (0008:1F00 ~ 0008:1FFF)                                        */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/*****************************************************************************/
#define u8RT_VR_Update_Step			ECMEM_U8(OEMRAM1F+0x00)
#define u8RT_VR_Fail_Status			ECMEM_U8(OEMRAM1F+0x01)
#define u8RT_FW_VERSION				ECMEM_U8(OEMRAM1F+0x02)
#define u8RT_FW_VERSION_MSB			ECMEM_U8(OEMRAM1F+0x03)
#define u8RT_NVM_STATUS				ECMEM_U8(OEMRAM1F+0x04)
#define nvm_checksum				BIT0
#define nvm_program_pass			BIT1
#define nvm_overflow				BIT2
#define nvm_finished				BIT3
#define nvm_reload					BIT4
#define nvm_not_program				BIT5
#define nvm_not_finished			BIT6
#define nvm_not_reload				BIT7
// Bit 0 - 0: NVM checksum check pass
//		   1: NVM checksum check fail
// Bit 1 - 0: NVM programming pass
//		   1: NVM programming fail
// Bit 2 - 0: NVM is NOT overflowed
//		   1: NVM is overflowed
// Bit 3 - 0 : NVM programming finished
//		   1 : NVM programming in progress
// Bit 4 - 0 : NVM reload finished
//         1 : NVM reload in progress
// Bit 5 - 0 : NVM is NOT allowed to be programmed
//         1 : NVM programming is allowed
// Bit 6 - 0 : NVM programming NOT finish
//		   1 : NVM programming finished
// Bit 7 - 0 : NVM reload NOT finish
//		   1 : NVM reload finished
#define u8RT_NVM_ErrorCNT			ECMEM_U8(OEMRAM1F+0x05)
#if (CONFIG_RICHTEK_RT3700)
	#define u16RT_MFR_ID				ECMEM_U16(OEMRAM1F+0x06)
	#define u16RT_MFR_MODEL				ECMEM_U16(OEMRAM1F+0x08)
	#define u16RT_MFR_REVISION			ECMEM_U16(OEMRAM1F+0x0A)
	#define u16RT_MFR_CONFIG_ID			ECMEM_U16(OEMRAM1F+0x0C)
	#define u16RT_NVM_CHECKSUM			ECMEM_U16(OEMRAM1F+0x0E)
	#define u16RT_cmd_cnt_check			ECMEM_U16(OEMRAM1F+0x10)
	#define u16update_cmd_cnt			ECMEM_U16(OEMRAM1F+0x12)
#elif (CONFIG_RICHTEK_RT3638)
	#define u8RT_PRODUCT_ID				ECMEM_U8(OEMRAM1F+0x06)
	#define u8RT_CONFIG_ID				ECMEM_U8(OEMRAM1F+0x07)
	#define u8RT_REVISION_ID			ECMEM_U8(OEMRAM1F+0x08)
	#define u8RT_CRC1					ECMEM_U8(OEMRAM1F+0x09)
	#define u8RT_CRC2					ECMEM_U8(OEMRAM1F+0x0A)
	#define u8RT_CRC1_Tbl				ECMEM_U8(OEMRAM1F+0x0B)
	#define u8RT_CRC2_Tbl				ECMEM_U8(OEMRAM1F+0x0C)
	#define u8RT_FW_VERSION_Tbl			ECMEM_U8(OEMRAM1F+0x0D)
	#define u8RT_FW_VERSION_MSB_Tbl		ECMEM_U8(OEMRAM1F+0x0E)
	#define u8RT_RT3638_MISC			ECMEM_U8(OEMRAM1F+0x0F)
	#define RT3638_Force_Update			BIT0

	#define u16RT_cmd_cnt_check			ECMEM_U16(OEMRAM1F+0x10)
	#define u16update_cmd_cnt			ECMEM_U16(OEMRAM1F+0x12)

	#define u32_PMIC_Flash_Addr			ECMEM_U32(OEMRAM1F+0x20)

#elif (CONFIG_RICHTEK_RT3645)
	#define u8RT_PRODUCT_ID				ECMEM_U8(OEMRAM1F+0x06)
	#define u8RT_CONFIG_ID				ECMEM_U8(OEMRAM1F+0x07)
	#define u8RT_REVISION_ID			ECMEM_U8(OEMRAM1F+0x08)
	#define u8RT_CRC1					ECMEM_U8(OEMRAM1F+0x09)
	#define u8RT_CRC2					ECMEM_U8(OEMRAM1F+0x0A)
	#define u8RT_CRC1_Tbl				ECMEM_U8(OEMRAM1F+0x0B)
	#define u8RT_CRC2_Tbl				ECMEM_U8(OEMRAM1F+0x0C)
	#define u8RT_FW_VERSION_Tbl			ECMEM_U8(OEMRAM1F+0x0D)

	#define u8RT_RT3645_MISC			ECMEM_U8(OEMRAM1F+0x0F)
	#define RT3645_Force_Update 		BIT0

	#define u16RT_cmd_cnt_check			ECMEM_U16(OEMRAM1F+0x10)
	#define u16update_cmd_cnt			ECMEM_U16(OEMRAM1F+0x12)

	#define u32_PMIC_Flash_Addr			ECMEM_U32(OEMRAM1F+0x20)

#elif (CONFIG_RICHTEK_RT3674)
	#define u8RT_PRODUCT_ID				ECMEM_U8(OEMRAM1F+0x06)
	#define u8RT_CONFIG_ID				ECMEM_U8(OEMRAM1F+0x07)
	#define u8RT_REVISION_ID			ECMEM_U8(OEMRAM1F+0x08)
	#define u8RT_CRC1					ECMEM_U8(OEMRAM1F+0x09)
	#define u8RT_CRC2					ECMEM_U8(OEMRAM1F+0x0A)
	#define u16RT_cmd_cnt_check			ECMEM_U16(OEMRAM1F+0x10)
	#define u16update_cmd_cnt			ECMEM_U16(OEMRAM1F+0x12)
	#define u16ReUpdate_count			ECMEM_U8(OEMRAM1F+0x14)
	#define u8RT_PageCount				ECMEM_U8(OEMRAM1F+0x15)
	#define u8RT_PmicAddress			ECMEM_U8(OEMRAM1F+0x16)
	#define u32_PMIC_Flash_Addr			ECMEM_U32(OEMRAM1F+0x20)

#elif (CONFIG_RICHTEK_RT3676)
	#define u16RT_MFR_ID				ECMEM_U16(OEMRAM1F+0x06)
	#define u16RT_MFR_MODEL				ECMEM_U16(OEMRAM1F+0x08)
	#define u16RT_MFR_REVISION			ECMEM_U16(OEMRAM1F+0x0A)
	#define u16RT_REVISION_ID			ECMEM_U16(OEMRAM1F+0x0C)
	#define u8RT_MFR_CONFIG_ID			ECMEM_U8(OEMRAM1F+0x0E)
	#define u32RT_CRC					ECMEM_U32(OEMRAM1F+0x10)
	#define u16RT_FW_VERSION			ECMEM_U16(OEMRAM1F+0x14)

	#define u16RT_cmd_cnt_check			ECMEM_U16(OEMRAM1F+0x16)
	#define u16update_cmd_cnt			ECMEM_U16(OEMRAM1F+0x18)
	#define u16RT_CmdCount				ECMEM_U16(OEMRAM1F+0x1A)
	#define u8RT_PageCount				ECMEM_U8(OEMRAM1F+0x1C)
	#define u8RT_PmicAddress			ECMEM_U8(OEMRAM1F+0x1D)
	#define u16RT_CRC_Value				ECMEM_U16(OEMRAM1F+0x1E)
	#define u32_PMIC_Flash_Addr			ECMEM_U32(OEMRAM1F+0x20)
	#define u16RT_MFR_PROJ_CODE			ECMEM_U16(OEMRAM1F+0x24)
#endif

/* Free 0x1F24 ~ 0x1FFF */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

//*****************************************************************************
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
//  OEM RAM 20 (0008:2000 ~ 0008:20FF)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
//*****************************************************************************
#define LED_Command_ESPI 				ECMEM_U8(OEMRAM20+0x00)
#define LED_Light_Bar 					ECMEM_U8(OEMRAM20+0x01)
#define Led_Main_TimeBase 				ECMEM_U8(OEMRAM20+0x02)
#define Led_Sync_Speed 					ECMEM_U8(OEMRAM20+0x03)
#define LightBrightness 				ECMEM_U8(OEMRAM20+0x04)
#define Led_Max_Brightness 				ECMEM_U8(OEMRAM20+0x05)
#define UnSyncSpeed 					ECMEM_U8(OEMRAM20+0x06)
#define CustomPtnIdx 					ECMEM_U8(OEMRAM20+0x07)
#define LED_Run_Mode 					ECMEM_U8(OEMRAM20+0x08)
#define LED_Mode_Flag	 				ECMEM_U8(OEMRAM20+0x09)


#define LedRainbow              		(*((sLED_ZONE *)(OEMRAM20+0x0A)))		// 0x010A ~ 0x010C, RGB
#define LED_Breath              		(*((sLED_Breath *)(OEMRAM20+0x0D)))	// 0x010D ~ 0x0117
#define LED_Shift     	         		(*((sLED_Wave *)(OEMRAM20+0x18)))		// 0x0118 ~ 0x011F
#define _Shift_To_Right					0x01
#define _Shift_To_Left					0x02
#define _Shift_FadeIn           		0x03
#define _Shift_FadeOut          		0x04
#define _Shift_Up               		0x05
#define _Shift_Down             		0x06
#define _Shift_Center_Out       		0x07    // 4zone used in F2 diag only
#define _Shift_Out_Center       		0x08    // 4zone used in F2 diag only
#define _Shift_Shift					0x00
#define _Shift_Wave						0x80

#define LED_Zoom     	         		(*((sLED_Effect *)(OEMRAM20+0x20)))		// 0x0120 ~ 0x0127
#define _Zoom_Zoom						0x01
#define _Zoom_Hedge						0x02

#define LED_Wave     	         		(*((sLED_Wave *)(OEMRAM20+0x28)))		//  0x0128 ~ 0x012F
#define _RainbowWave_To_Right   		0x01
#define _RainbowWave_To_Left    		0x02
#define _RainbowWave_AllZone    		0x00
#define _RainbowWave_4Zone      		0x80

#define LedZone 						((sLED_ZONE *)(OEMRAM20+0x30))

#define LED_KB_BL	 					ECMEM_U8(OEMRAM20+0x3C)
#define I2CLed_LEDDriverICMode	 		ECMEM_U8(OEMRAM20+0x3D)
#define I2CLed_LEDWrLen	 				ECMEM_U8(OEMRAM20+0x3E)
#define SMB_LedDriver_Service	 		ECMEM_U8(OEMRAM20+0x3F)
#define LEDDriverIC_Update				BIT1

#define LedIcDetCount            		ECMEM_U8(OEMRAM20+0x40)
#define LedIcType                 		ECMEM_U8(OEMRAM20+0x41)
#define Address_LED_DEIVER_IC    		ECMEM_U8(OEMRAM20+0x42)
#define xbBIOS_Speed             		ECMEM_U8(OEMRAM20+0x43)
#define xwBIOS_Step              		ECMEM_U16(OEMRAM20+0x44)
#define bEffect_Speed            		ECMEM_U8(OEMRAM20+0x46)
#define xbBIOS_Direct           		ECMEM_U8(OEMRAM20+0x47)
#define xbLED_Auto_Off_Mode      		ECMEM_U8(OEMRAM20+0x48)
#define KB_BL_AUTO_OFF_EN      			BIT7

#define LED_Star_x     	         		((strStarVar *)(OEMRAM20+0x49))		//  0x0149 ~ 0x014C
//extern BYTE code *Led_Pntr;                 // _at_ (LBar_MemBase + 0x4D);         // 0x014D ~ 0x014E
extern const unsigned char 				*Led_Pntr ;

#define bLoopCnt      					ECMEM_U8(OEMRAM20+0x4F)
#define SMB_LedD_WrDATA      			ECMEM_PU8(OEMRAM20+0x50) 	//// 0x0150~0x016F

#define LedPattern     	         		((sLED_ZONE *)(OEMRAM20+0x80))	  // 15,  0x0180 ~ 0x018E, RGB[5]
#define Last_SMB_LedD_WrDATA      		ECMEM_PU8(OEMRAM20+0x90) 	 // 0x0190~0x01AF
#define wBreathCnt              		ECMEM_U16(OEMRAM20+0xB0)
#define wTotalCnt              			ECMEM_U16(OEMRAM20+0xB2)
#define Last4ZoneBright              	ECMEM_U8(OEMRAM20+0xB4)
#define Previous_LED_Run_Mode           ECMEM_U8(OEMRAM20+0xB5)

#define WmiLightZone 					((sLED_ZONE *)(OEMRAM20+0xB6))	// 678 8Ab CDE F01
#define AudioTreble09_0B				ECMEM_U8(OEMRAM20+0xC2)
#define AudioBase09_0B					ECMEM_U8(OEMRAM20+0xC3)
#define GamingCtrlFlag0					ECMEM_U8(OEMRAM20+0xC4)
#define LightZoneTableUpdate	        BIT0	// 1 : Update / 0 : Update finish
#define PECI_Plx_update		            BIT1	// 1 : PLx update / 0 : PLx not update
#define pre_CleanCreekA_state		    BIT2	// FanA real clean creek state - 1 : enable clean creek, 0 : disable
#define pre_CleanCreekB_state		    BIT3	// FanB real clean creek state - 1 : enable clean creek, 0 : disable
#define GPU_D_state_OGH		            BIT4	// 1 : GPU D state controlled by OGH
#define Fan_Ctrl_by_BIOS		        BIT5	// 1 : BIOS Fan Control status enable
#define Keyboard_Backlight_ON   		BIT7	// 1 : Keyboard backlight on



#define OGH_LightingEffect				ECMEM_U8(OEMRAM20+0xC5)
#define Perkey_Static					1
#define Perkey_Breathing				2
#define Perkey_ColorCycling 			4
#define Perkey_StarLight				7
#define Perkey_Ghosting 				8
#define Perkey_Ripple					9
#define Perkey_Wave 					10
#define Perkey_RainDrop 				12
#define Perkey_OmenX					13
#define Perkey_Audio					14
#define Perkey_Confetti 				15
#define Perkey_SunShine 				16
#define Perkey_Swipe					17

#define OGH_ShowMode					ECMEM_U8(OEMRAM20+0xC6)
#define Perkey_Custom_Single			0  // color for user define the color
#define Perkey_Custom_Mutil 			1  // color for user define the color
#define Perkey_Theme_Voicano			2  // theme for Voicano
#define Perkey_Theme_Jungle 			3  // theme for Junble
#define Perkey_Theme_Ocean				4  // theme for Ocean
#define Perkey_Theme_Galaxxy			5  // theme for Galaxy

#define OGH_ColorNumber					ECMEM_U8(OEMRAM20+0xC7)
#define OGH_Speed						ECMEM_U8(OEMRAM20+0xC8)
#define Perkey_Speed_Low				0		// bit 1,0 = 00 for slow indicator
#define Perkey_Speed_Medium 			1		// bit 1,0 = 01 for medium indicator
#define Perkey_Speed_Fast				2		// bit 1,0 = 10 for medium indicator

#define OGH_Direction					ECMEM_U8(OEMRAM20+0xC9)
#define Perkey_Direct_In				0  // In ward
#define Perkey_Direct_Out				1  // Out Ward
#define Perkey_Direct_Left				2  // right to left
#define Perkey_Direct_Right 			3  // left to right
#define Perkey_Direct_Up				4  // up
#define Perkey_Direct_Down				5  // down

#define uKBLED_Flag           			(*((BITS_16 *)(OEMRAM20+0xCA)))
#define b0AnimationOn          			uKBLED_Flag.fbit.bit0  		// 
#define b1ForceLightBarMount   			uKBLED_Flag.fbit.bit1  		//  for debug used
#define b2Force4ZoneKbdMount   			uKBLED_Flag.fbit.bit2  		//  for debug used
#define b3WaitOne              			uKBLED_Flag.fbit.bit3  		//  for keep one step to extend the animation life for sync with perkey used.
#define b4LedIcUseNXP           		uKBLED_Flag.fbit.bit4  		//  LED driver IC moount 1: NXP9955, 0: TLC59116
#define b5LedIcDetected         		uKBLED_Flag.fbit.bit5  		//  1: indicator the LED driver IC has been detect.
#define b6LedIcNonMount         		uKBLED_Flag.fbit.bit6  		//  1: indicator the LED driver IC non exist.
#define b7LightLedOn           			uKBLED_Flag.fbit.bit7  		//  1: indicator the lighting LED on
#define b8LightBrightChg	          	uKBLED_Flag.fbit.bit8 		//  indicator the lighting brightness changes (100%->50%->0ff)
#define b9UnSyncMatch		          	uKBLED_Flag.fbit.bit9 		//  indicator unsync mode match the perkey animation
#define b10UnSyncMatchRun 	          	uKBLED_Flag.fbit.bit10 		//  indicator unsync mode match the perkey animation going run now.
#define b11LedDriverIniting	          	uKBLED_Flag.fbit.bit11 		//  indicator LED driver IC at init time.
#define b12BootAnimation 	          	uKBLED_Flag.fbit.bit12 		//  inform ec to start boot animation to perkey & lightbar
#define b13OghSetSyncMode 	          	uKBLED_Flag.fbit.bit13 		//  inform the OGH set lightbar as sync mode
#define b14FourZoneOobeRebootOff        uKBLED_Flag.fbit.bit14 		//  auto backlit off on 4zone keyboard after boot animation completed in OOBE 
#define b15FourZoneOobeOffIgnore        uKBLED_Flag.fbit.bit15 		//  ignored ogh off command during oobe, skip once

#define OGH_RippleSize					ECMEM_U8(OEMRAM20+0xCC)

//CC
#define OGH_Color_1						ECMEM_PU8(OEMRAM20+0xCD)
#define OGH_Color_2						ECMEM_PU8(OEMRAM20+0xD0)
#define OGH_Color_3						ECMEM_PU8(OEMRAM20+0xD3)
#define OGH_Color_4						ECMEM_PU8(OEMRAM20+0xD6)

#define AnimationConfig					ECMEM_U8(OEMRAM20+0xD9)
#define OGH_Speed_Low               	0       // bit 1,0 = 00 for slow indicator
#define OGH_Speed_Medium            	1       // bit 1,0 = 01 for medium indicator
#define OGH_Speed_Fast              	2       // bit 1,0 = 10 for medium indicator
#define OGH_Direct_Left             	(1<<2)  // bit 2,3 = 01 direction for left
#define OGH_Direct_Right            	(2<<2)  // bit 2,3 = 10 direction for right
#define OGH_Theme_Galaxxy           	(1<<4)  // bit 4~7 = 1 theme for Galaxy
#define OGH_Theme_Voicano           	(2<<4)  // bit 4~7 = 2 theme for Voicano
#define OGH_Theme_Jungle            	(3<<4)  // bit 4~7 = 3 theme for Junble
#define OGH_Theme_Ocean             	(4<<4)  // bit 4~7 = 4 theme for Ocean
#define OGH_Theme_Custom            	(5<<4)  // bit 4~7 = 5 theme color for user define the color
#define OGH_SpeedConfig             	(AnimationConfig & 0x03)    // only bit 0,1, 0: slow, 1: medium, 2: fast
#define OGH_DirectConfig            	(AnimationConfig & 0x0C)    // only bit 2,3, 1: left, 2: right
#define OGH_ThemeConfig             	(AnimationConfig & 0xF0)    // only bit 4~7, 1: Galaxy, 2: Voicano, 3: Jungle, 4: Ocean, 5: Custom

#define AnimationMode					ECMEM_U8(OEMRAM20+0xDA)
#define b0_OGH_UI_On        			BIT0        // 0x0C9E.0, 1: UI active / 0: UI inactive
#define b1_Animation_On     			BIT1        // 0x0C9E.1, 1: Animation is ON then check UI, 0: Animation is OFF ~as Static mode
#define b2_Animation_Sync   			BIT2        // 0x0C9E.2, 1: Synchronize with per-key, 0: Does not synchronize with per-key 

#define AnimationModeSelect				ECMEM_U8(OEMRAM20+0xDB)
#define OGH_ColorCycling            	4
#define OGH_StarLight               	5
#define OGH_Breathing               	6
#define OGH_Ghosting                	7
#define OGH_Ripple                  	8
#define OGH_Wave                    	9
#define OGH_OmenX                   	10
#define OGH_RainDrop                	11
#define OGH_Audio                   	12
#define OGH_Confetti                	13
#define OGH_SunShine                	14
#define OGH_Swipe                   	15

#define EffectConfig09_0B				ECMEM_U8(OEMRAM20+0xDC)
#define OGH_09_0B_Speed_Low        		0       // bit 1,0 = 00 for slow indicator
#define OGH_09_0B_Speed_Medium     		1       // bit 1,0 = 01 for medium indicator
#define OGH_09_0B_Speed_Fast       		2       // bit 1,0 = 10 for medium indicator
#define OGH_09_0B_Direct_Left      		(1<<2)  // bit 2,3 = 01 direction for left
#define OGH_09_0B_Direct_Right     		(2<<2)  // bit 2,3 = 10 direction for right
#define OGH_09_0B_Theme_Galaxxy    		(1<<4)  // bit 4~7 = 1 theme for Galaxy
#define OGH_09_0B_Theme_Voicano    		(2<<4)  // bit 4~7 = 2 theme for Voicano
#define OGH_09_0B_Theme_Jungle     		(3<<4)  // bit 4~7 = 3 theme for Junble
#define OGH_09_0B_Theme_Ocean      		(4<<4)  // bit 4~7 = 4 theme for Ocean
#define OGH_09_0B_Theme_Custom     		(5<<4)  // bit 4~7 = 5 theme color for user define the color
#define OGH_09_0B_SpeedConfig      		(EffectConfig09_0B & 0x03)    // only bit 0,1, 0: slow, 1: medium, 2: fast
#define OGH_09_0B_DirectConfig     		(EffectConfig09_0B & 0x0C)    // only bit 2,3, 1: left, 2: right
#define OGH_09_0B_ThemeConfig      		(EffectConfig09_0B & 0xF0)    // only bit 4~7, 1: Galaxy, 2: Voicano, 3: Jungle, 4: Ocean, 5: Custom

#define EffectModeSelect09_0B			ECMEM_U8(OEMRAM20+0xDD)
#define OGH_09_0B_Static            	0   // 0: Static (ignore Byte 2, 4, 5), (Note: Custom color setting refer Byte 6 - 18)
#define OGH_09_0B_SyncPerkey        	1   // 1: Sync (ignore Byte 0, 2~12)        
#define OGH_09_0B_ColorCycling      	2   // 2: Color Cycling (Refer to OGH lighting Spec)        
#define OGH_09_0B_StarLight         	3   // 3: Starlight          
#define OGH_09_0B_Breathing         	4   // 4: Breathing       
#define OGH_09_0B_Ripple            	5   // 5: non-defined, Lbar unsync not support          
#define OGH_09_0B_Wave              	6   // 6: Wave       
#define OGH_09_0B_OmenX             	0   // non-defined, Lbar unsync not support     
#define OGH_09_0B_RainDrop          	7   // 7: Raindrop           
#define OGH_09_0B_Audio             	8   // 8: Audio Pulse (Note: Animation Theme Custom, Color count =2, Treble color: Byte 7-9, Bass color: Byte 10-12)
#define OGH_09_0B_Confetti          	9   // 9: Confetti
#define OGH_09_0B_SunShine          	10  // 10: Sun     
#define OGH_09_0B_Swipe             	11  // 11: Swipe

#define EffectModet09_0B				ECMEM_U8(OEMRAM20+0xDE)
#define CustomColorCount09_0B			ECMEM_U8(OEMRAM20+0xDF)
#define QUANTA_LEDBUG0					ECMEM_U8(OEMRAM20+0xF0)
#define QUANTA_LEDBUG1					ECMEM_U8(OEMRAM20+0xF1)
#define QUANTA_LEDBUG2					ECMEM_U8(OEMRAM20+0xF2)
#define QUANTA_LEDBUG3					ECMEM_U8(OEMRAM20+0xF3)
#define QUANTA_LEDBUG4					ECMEM_U8(OEMRAM20+0xF4)
#define QUANTA_LEDBUG5					ECMEM_U8(OEMRAM20+0xF5)

//*****************************************************************************
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
//  OEM RAM 21 (0008:20100 ~ 0008:20FF)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
//*****************************************************************************
#define GamingDataBuffer				ECMEM_PU8(OEMRAM21+0x00) //size = 128
/* Free 0x2180 ~ 0x21FF */
//*****************************************************************************
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
//  OEM RAM 25 (0008:2500 ~ 0008:25FF)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
//*****************************************************************************
/* Free 0x2500 ~ 0x2506 */
#define u8_OOB_center_peci_protocol	ECMEM_U8(OEMRAM25+0x07)

#define u8_OOB_ServiceFlag0			ECMEM_U8(OEMRAM25+0x08)
#define peci_getcpu_temp			BIT0
#define peci_getcpu_TjMax			BIT1
#define peci_getdram_temp			BIT2
#define peci_getpwr_unit			BIT3
#define peci_setPL4					BIT4
#define peci_getPL4					BIT5
#define peci_getEnergyState			BIT6
#define peci_getdefault_PL1			BIT7
#define u8_OOB_ServiceFlag1			ECMEM_U8(OEMRAM25+0x09)
#define peci_get_PL1				BIT0
#define peci_get_PL2				BIT1
#define peci_set_PL1				BIT2
#define peci_set_PL2				BIT3
#define peci_getPkg_temp			BIT4
#define u8_OOB_ServiceFlag2			ECMEM_U8(OEMRAM25+0x0A)
#define u8_OOB_ServiceFlag3			ECMEM_U8(OEMRAM25+0x0B)

/* Free 0x250C ~ 0x250F */
typedef struct _PECI_CENTER_CONTROL
{
	UINT8           index;
	UINT8           timeout;
	UINT8           inusing;
	UINT8           tablesize;
	UINT8           protocol;
} PECI_CENTER_CONTROL;

#define peci_ctrl_status           	(*((PECI_CENTER_CONTROL *)(OEMRAM25+0x10)))

#define u8_OOB_center_wait			ECMEM_U8(OEMRAM25+0x15)
#define u16_OOB_Debug00				ECMEM_U16(OEMRAM25+0x16)

#define u8_OOB_center_fail			ECMEM_U8(OEMRAM25+0x18)
#define u8_OOB_center_fail_index	ECMEM_U8(OEMRAM25+0x19)
#define u8_OOB_service_fail			ECMEM_U8(OEMRAM25+0x1A)
#define u8_OOB_service_fail_index	ECMEM_U8(OEMRAM25+0x1B)
#define u8_OOB_service_ok			ECMEM_U8(OEMRAM25+0x1C)
#define u8_OOB_service_ok_index		ECMEM_U8(OEMRAM25+0x1D)
#define u8_OOB_Debug00				ECMEM_U8(OEMRAM25+0x1E)
#define u8_OOB_Debug01				ECMEM_U8(OEMRAM25+0x1F)

enum peci_response_
{
	peci_cmd_fail = FALSE,
	peci_cmd_sccuess = TRUE,

};

typedef struct _ESPI_OOB
{
	UINT8 u8Data_Buf[80];			/* 0x2520~0x256F - eSPI OOB Data */
	UINT8 u8Data_Buf1[16];			/* 0x2570~0x257F - eSPI OOB Data1 */
	UINT8 u8Data_Buf2[64];			/* 0x2580~0x25BF - eSPI OOB Data2 */
} U_ESPI_OOB;
#define uESPI_OOB					(*((U_ESPI_OOB *)(OEMRAM25+0x20)))

#define eSPI_OOB_Data 				uESPI_OOB.u8Data_Buf
#define eSPI_OOB_Data_1 			uESPI_OOB.u8Data_Buf1
#define eSPI_OOB_Data_2 			uESPI_OOB.u8Data_Buf2
/* Free 0x25C0 ~ 0x25CF */
#define eSPI_PUT_OOB_Length 		ECMEM_U8(OEMRAM25+0xE0)	//eSPI_PUT_OOB_Length
#define eSPI_PUT_OOB_Cycle_IN 		ECMEM_U8(OEMRAM25+0xE1)	//eSPI_PUT_OOB_Cycle_IN
#define eSPI_PUT_OOB_Length_1 		ECMEM_U8(OEMRAM25+0xE2)	//eSPI_PUT_OOB_Length_1
#define eSPI_PUT_OOB_Length_2 		ECMEM_U8(OEMRAM25+0xE3)	//eSPI_PUT_OOB_Length_2
#define u16Debug_Ram_Index2			ECMEM_U16(OEMRAM25+0xF4)

#define Pre_Upstream_Failed			ECMEM_U8(OEMRAM25+0xE8)
#define Pre_Upstream_Timeout		ECMEM_U8(OEMRAM25+0xE9)
#define xOOB_FailedCounter4			ECMEM_U8(OEMRAM25+0xEA)
#define u16_Debug_DelayXms			ECMEM_U16(OEMRAM25+0xFA)
#define u16_service_peci_err_index	ECMEM_U16(OEMRAM25+0xFC)
#define u16Debug_Ram_Index			ECMEM_U16(OEMRAM25+0xFE)
/* Free 0x25EB ~ 0x25FF */
//*****************************************************************************
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
//  OEM RAM 26 (0008:2600 ~ 0008:26FF)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
//*****************************************************************************

#ifdef Support_eRPMC

#define eRPMC_Device 				ECMEM_U8(OEMRAM26+0x00)
#define eRPMC_OpCode 				ECMEM_U8(OEMRAM26+0x01)
#define eRPMC_CmdType 				ECMEM_U8(OEMRAM26+0x02)
#define eRPMC_CounterAddr 			ECMEM_U8(OEMRAM26+0x03)
#define eRPMC_ExtendedStatus 		ECMEM_U8(OEMRAM26+0x04)
#define eRPMC_In_Message_Cnt 		ECMEM_U8(OEMRAM26+0x05)
#define eRPMC_Out_Message_Cnt 		ECMEM_U8(OEMRAM26+0x06)
#define eRPMC_DBG_Message 			ECMEM_U8(OEMRAM26+0x07)

typedef struct _eRPMC
{
	UINT8 u8DBG_Counter[8];			/* eRPMC_DBG_Counter 0x2608~0x260F */
	UINT8 u8In_Message[64];			/* eRPMC_In_Message 0x2610~0x264F */
	UINT8 u8Out_Message[64];		/* eRPMC_Out_Message 0x2650~0x268F */
} U_ERPMC;
#define uERPMC						(*((U_ERPMC *)(OEMRAM26+0x08)))
#define eRPMC_DBG_Counter			uERPMC.u8DBG_Counter
#define eRPMC_In_Message 			uERPMC.u8In_Message
#define eRPMC_Out_Message 			uERPMC.u8Out_Message
/* Free 0x2690 ~ 0x26FF */
//*****************************************************************************
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
//  OEM RAM 27 (0008:2700 ~ 0008:27FF)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
//*****************************************************************************

typedef struct _ERPMC_Data
{
	ERPMC_INFO  Info_Buf[4];		/* 0x2700~0x27FF : eRPMC data */
} U_ERPMC_Data;
#define uERPMC_Data               	(*((U_ERPMC_Data *)(OEMRAM27+0x00)))
#define eRPMC_Data     				uERPMC_Data.Info_Buf
#endif

//*****************************************************************************
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
//  OEM RAM 5C (0008:5C00 ~ 0008:5FFF)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
//*****************************************************************************

#define exDebugRange2		(768)
#define exDEBUG_RAM2 				ECMEM_PU8(OEMRAM5C+0x00)

//*****************************************************************************
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
//  OEM RAM 60 (0008:6000 ~ 0008:63FF)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
//*****************************************************************************
typedef struct _M1K
{
	UINT8 u8Data_Buf[1024];			/* M1K data buffer 0x6000~0x63FF */
} U_M1K;
#define uM1K						(*((U_M1K *)(OEMRAM60+0x00)))
#define M1K_Buffer					uM1K.u8Data_Buf
#define M1K_DLMBase					0x6000


#ifdef Support_eRPMC
//*****************************************************************************
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
//  OEM RAM 64 (0008:6400 ~ 0008:64FF)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
//*****************************************************************************
typedef struct _SHA
{
	UINT8 u8Data_Buf[256];			/* SHA data buffer 0x6400~0x64FF */
} U_SHA;
#define uSHA						(*((U_SHA *)(OEMRAM64+0x00)))
#define SHA_BUFFER					uSHA.u8Data_Buf
#endif
#define exDebugRange		(2048+768)
#define exDEBUG_RAM 				ECMEM_PU8(OEMRAM65+0x00)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
#endif  //OEM_MEMORY_H
/*-----------------------------------------------------------------------------
 * End of OEM_MEMORY.H */

