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
 * [Kernel Memory Rang] 0x00080000 ~ 0x000801FF 512 bytes
 *
 * 0x00080000-0x000800FF   Kernel code RAM 0
 * 0x00080100-0x000801FF   Kernel code RAM 1
 *
 * [OEM Memory Rang] 0x00080200 ~ 0x00080FFF 3.5K bytes
 *
 * 0x00080200-0x000802FF   OEM RAM 2
 * 0x00080300-0x000803FF   OEM RAM 3
 * 0x00080400-0x000804FF   OEM RAM 4
 * 0x00080500-0x000805FF   OEM RAM 5
 * 0x00080600-0x000806FF   OEM RAM 6
 * 0x00080700-0x000807FF   OEM RAM 7

 * 0x00080800-0x000808FF   OEM RAM 8
 * 0x00080900-0x000809FF   OEM RAM 9
 * 0x00080A00-0x00080AFF   OEM RAM A
 * 0x00080B00-0x00080BFF   OEM RAM B
 * 0x00080C00-0x00080CFF   OEM RAM C
 * 0x00080D00-0x00080DFF   OEM RAM D
 * 0x00080E00-0x00080EFF   OEM RAM E
 * 0x00080F00-0x00080FFF   OEM RAM F
 *
 *---------------------------------------------------------------------------*/
#ifndef OEM_MEMORY_H
#define OEM_MEMORY_H

//#define EC_RAMBase              0x00080000
#define EC_RAMBase 				SRAM_DATA_CORE_BASE_ADDR

#define ECRAM					EC_RAMBase+0x0300
#define OEMRAM2                 EC_RAMBase+0x0200   // EC_RAMBase+0x0200
#define OEMRAM3                 EC_RAMBase+0x0300   // EC_RAMBase+0x0300
#define OEMRAM4                 EC_RAMBase+0x0400   // EC_RAMBase+0x0400
#define OEMRAM5                 EC_RAMBase+0x0500   // EC_RAMBase+0x0500
#define OEMRAM6                 EC_RAMBase+0x0600   // EC_RAMBase+0x0600
#define OEMRAM7                 EC_RAMBase+0x0700   // EC_RAMBase+0x0700

#define OEMRAM8                 EC_RAMBase+0x0800   // EC_RAMBase+0x0800
#define OEMRAM9                 EC_RAMBase+0x0900   // EC_RAMBase+0x0900
#define OEMRAMA                 EC_RAMBase+0x0A00   // EC_RAMBase+0x0A00
#define OEMRAMB                 EC_RAMBase+0x0B00   // EC_RAMBase+0x0B00
#define OEMRAMC                 EC_RAMBase+0x0C00   // EC_RAMBase+0x0C00
#define OEMRAMD                 EC_RAMBase+0x0D00   // EC_RAMBase+0x0D00
#define OEMRAME                 EC_RAMBase+0x0E00   // EC_RAMBase+0x0E00
#define OEMRAMF                 EC_RAMBase+0x0F00   // EC_RAMBase+0x0F00

#define OEMRAM10			    EC_RAMBase+0x1000	// EC_RAMBase+0x1000
#define OEMRAM11			    EC_RAMBase+0x1100	// EC_RAMBase+0x1100
#define OEMRAM12			    EC_RAMBase+0x1200	// EC_RAMBase+0x1200
#define OEMRAM13			    EC_RAMBase+0x1300	// EC_RAMBase+0x1300
#define OEMRAM14			    EC_RAMBase+0x1400	// EC_RAMBase+0x1400
#define OEMRAM15			    EC_RAMBase+0x1500	// EC_RAMBase+0x1500
#define OEMRAM16			    EC_RAMBase+0x1600	// EC_RAMBase+0x1600
#define OEMRAM17			    EC_RAMBase+0x1700	// EC_RAMBase+0x1700

#define OEMRAM18			    EC_RAMBase+0x1800	// EC_RAMBase+0x1800
#define OEMRAM19			    EC_RAMBase+0x1900	// EC_RAMBase+0x1900
#define OEMRAM1A			    EC_RAMBase+0x1A00	// EC_RAMBase+0x1A00
#define OEMRAM1B			    EC_RAMBase+0x1B00	// EC_RAMBase+0x1B00
#define OEMRAM1C			    EC_RAMBase+0x1C00	// EC_RAMBase+0x1C00
#define OEMRAM1D			    EC_RAMBase+0x1D00	// EC_RAMBase+0x1D00
#define OEMRAM1E			    EC_RAMBase+0x1E00	// EC_RAMBase+0x1E00
#define OEMRAM1F			    EC_RAMBase+0x1F00	// EC_RAMBase+0x1F00

typedef enum
{
	/* Supported CPU type for Fan/OCP/cTDP control, etc. */
	RPL_U = 1,					/* 15W */
	RPL_P = 2,					/* 28W */
	RPL_H = 3,					/* 45W */
} eCPU_ID;

typedef enum
{
	/* Supported GPU type for Fan/OCP control, etc. */
	UMA = 0,					/* UMA always set to "0" */
	/* Nvidia GPUs: 0x01 ~ 0x0F */
	NV_N17S = 0x01,
	NV_N18S = 0x02,				/* Support VGA turbo mode */
	NV_GN18 = 0x03,				/* Support VGA turbo mode */
	NV_GN20 = 0x04,
	NV_GN21 = 0x05,
	NV_GPU_MAX_INDEX = 0x0F,
	/* AMD GPUs: 0x11 ~ 0x1F */
	AMD_R17M_P1_70_40W = 0x11,	/* AMD GPUs: 0x01 ~ 0x0F */
	AMD_R17M_E1_90_85W,
	AMD_GPU_MAX_INDEX = 0x1F,
} eGPU_ID;




//*****************************************************************************
extern UINT8 *Tmp_XPntr;
extern UINT8 *Tmp_XPntr1;
//*****************************************************************************
//-----------------------------------------------------------------------------
//  OEM RAM 2
//-----------------------------------------------------------------------------
//*****************************************************************************
#define u8System_Pwr_State      ECMEM_U8(OEMRAM2+0x00)
#define u8Power_Seq_Step        ECMEM_U8(OEMRAM2+0x01)
#define u8Delay_Slp_Time        ECMEM_U8(OEMRAM2+0x02)
#define u8EC_WDT_Reset          ECMEM_U8(OEMRAM2+0x03)
#define u16Delay_Sys_State      ECMEM_U16(OEMRAM2+0x04)
#define u8System_Sta_Step       ECMEM_U8(OEMRAM2+0x06)
#define u8EC_Auto_Power_On      ECMEM_U8(OEMRAM2+0x07)
#define u16Delay_PwrSeq         ECMEM_U16(OEMRAM2+0x08)
#define u8CS_Bat_Info_Step      ECMEM_U8(OEMRAM2+0x0A)
//#define u8GPU_PWROK_Timer       ECMEM_U8(OEMRAM2+0x0B)
#define u16PSW_Timer            ECMEM_U16(OEMRAM2+0x0C)
#define u16HWPG_Timer           ECMEM_U16(OEMRAM2+0x0E)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _PowerSeq_Flag
{
    UINT8 byte;
    struct
    {
        FIELD F_PCH_Power_On: 	    1;	/* bit0 1 : PCH Powr on */
        FIELD F_slps3_on:  	        1;	/* bit1 1 : On SLP_S3 Status */
        FIELD F_slps5_on:  		    1;	/* bit2 1 : On SLP_S5 Status */
        FIELD F_EC_Request_S0S5: 	1; 	/* bit3 1 : EC request system do s0 to s5 */
        FIELD F_Turn_Off_PCH_Power: 1;	/* bit4 1 : EC turn off PCH power in power off sequence */
        FIELD F_First_Press_PWBut:  1;	/* bit5 1 : Press Power button */
        FIELD F_eLPM_PWRBTN:  	    1;	/* bit6 1 : eLPM PWRBTN wake up */
        FIELD F_DS3_PWRBTN_TRIG:  	1;	/* bit7 1 : DS3  Powr btn trigger */
    } bit;
}U_PowerSeq_Flag;
#define uPowerSeq_Flag				(*((U_PowerSeq_Flag *)(OEMRAM2+0x10)))
#define PowerSeq_Mask               (BIT(2)+BIT(1))    /* Mask SLP_S3# and SLP_S5# */
#define PowerSeq_SlpS5_On           (BIT(2))
#define PowerSeq_Slp3_SlpS5_On      (BIT(2)+BIT(1))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8System_Sta_Last       ECMEM_U8(OEMRAM2+0x11)
//#define u16Power_On_WDT         ECMEM_U16(OEMRAM2+0x12)
#define u16EC_S0_To_S5_WDT      ECMEM_U16(OEMRAM2+0x14)
#define u16Do_PwrSeq_Dbg        ECMEM_U16(OEMRAM2+0x16)
#define u16Dealy_Prime_Off      ECMEM_U16(OEMRAM2+0x18)
//#define u16IMVP_PWRGD_Timer     ECMEM_U16(OEMRAM2+0x1A)
#define u8EC_S0_To_S5_Retry     ECMEM_U8(OEMRAM2+0x1C)
#define u8Thermistor_Val_Last   ECMEM_U8(OEMRAM2+0x1D)
#define u8EC_Wake_DS3_Flag      ECMEM_U8(OEMRAM2+0x1E)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Espi_Status
{
    UINT8 byte;
    struct
    {
        FIELD F_VM_BOOT_DONE: 	    1;	/* bit0 1 : BIOS boot complete */
        FIELD F_VM_SUSACK_DONE:  	1;	/* bit1 1 : SUS_ACK communication complete */
        FIELD F_VM_PLTRST_LOW:  	1;	/* bit2 1 : Platform reset become low */
        FIELD reserved: 	        5; 	/* bit3 - bit7 reserved */
    } bit;
}U_Espi_Status;
#define uEspi_Status			(*((U_Espi_Status *)(OEMRAM2+0x1F)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8PwrBtn_Rel_Time       ECMEM_U8(OEMRAM2+0x20)
#define u8I2C1_Rd_Len           ECMEM_U8(OEMRAM2+0x21)
#define u8I2C2_Rd_Len           ECMEM_U8(OEMRAM2+0x22)
#define u8I2C3_Rd_Len           ECMEM_U8(OEMRAM2+0x23)
#define u8I2C4_Rd_Len           ECMEM_U8(OEMRAM2+0x24)
#define u8Bat1_Id_Rd_Step       ECMEM_U8(OEMRAM2+0x25)
#define BAT_ID_SET_READ         0
#define BAT_ID_READ_COMPLETE    1
#define BAT_ID_READ_VALID       2
#define BAT_ID_READ_DONE        3

#define u8I2C1_Wr_Len           ECMEM_U8(OEMRAM2+0x28)
#define u8I2C2_Wr_Len           ECMEM_U8(OEMRAM2+0x29)
#define u8I2C3_Wr_Len           ECMEM_U8(OEMRAM2+0x2A)
#define u8I2C4_Wr_Len		    ECMEM_U8(OEMRAM2+0x2B)

#define u8IPD_Wake_Status       ECMEM_U8(OEMRAM2+0x2E)
#define u8IPD_Wake_Step         ECMEM_U8(OEMRAM2+0x2F)

/*
 * ADC variable location 0x30 - 0x3F
 */
#define u16Fix_Avg_ADC0         ECMEM_U16(OEMRAM2+0x30)
#define u16Fix_Avg_ADC1         ECMEM_U16(OEMRAM2+0x32)
#define u16Fix_Avg_ADC2         ECMEM_U16(OEMRAM2+0x34)
#define u16Fix_Avg_ADC3         ECMEM_U16(OEMRAM2+0x36)
#define u16Fix_Avg_ADC4         ECMEM_U16(OEMRAM2+0x38)
#define u16Fix_Avg_ADC5         ECMEM_U16(OEMRAM2+0x3A)
#define u16Fix_Avg_ADC6         ECMEM_U16(OEMRAM2+0x3C)
#define u16Fix_Avg_ADC7         ECMEM_U16(OEMRAM2+0x3E)

/*
 * SMBUS ch #1 control flag
 */
#define u8SMBus1_Flag2          ECMEM_U8(OEMRAM2+0x40)
#define F_Bat_Max_Error         BIT0
#define F_Bat_Date			    BIT1
#define F_Bat_Spec              BIT2    /* Specification */
#define F_Bat_Chem              BIT3    /* Chemistry */
#define F_Bat_Dev_Name          BIT4
#define F_Bat_CT_Label          BIT5
#define F_Bat_Mfg_Name          BIT6

#define u8SMBus1_Flag3          ECMEM_U8(OEMRAM2+0x41)
#define F_Bat_Curr	            BIT0    /* Current */
#define F_Bat_Volt		        BIT1    /* Voltage */
#define F_Bat_Temp	            BIT2    /* Termperature */
#define F_Bat_Status	        BIT3
#define F_Bat_Chg_Curr		    BIT4
#define F_Bat_Chg_Volt		    BIT5
#define F_Bat_Dsg_Curr		    BIT6
#define F_Bat_Dsg_Volt		    BIT7

#define u8SMBus1_Flag4          ECMEM_U8(OEMRAM2+0x42)
#define F_Bat_Full_Cap          BIT0
#define F_Bat_RSOC	            BIT1
#define F_Bat_Rem_Cap	        BIT2    /* Remaining Capacity */
#define F_Bat_Cycle_Count	    BIT3
#define F_Bat_Cell1_Volt	    BIT4
#define F_Bat_Cell2_Volt	    BIT5
#define F_Bat_Cell3_Volt	    BIT6
#define F_Bat_Cell4_Volt	    BIT7

#define u8SMBus1_Flag5          ECMEM_U8(OEMRAM2+0x43)
#define F_I2C_Test0             BIT0
#define F_I2C_Test1             BIT1
#define F_I2C_Test2             BIT2
#define F_I2C_Test3	            BIT3
#define F_I2C_Test4             BIT4
#define F_I2C_Test5             BIT5
#define F_I2C_Test6             BIT6
#define F_I2C_Test7	            BIT7

/*
 * SMBUS ch #2 control flag
 */
#define u8SMBus2_Flag1          ECMEM_U8(OEMRAM2+0x44)
#define F_Poll_CPU				BIT0
#define F_Poll_Thermal_IC1		BIT1
#define F_Poll_IR_Sensor        BIT2
#define F_Poll_GPU		        BIT3  /* For VGA temprature */
#define F_Poll_GSensor_X        BIT4
#define F_Poll_GSensor_Y        BIT5
#define F_Poll_GSensor_Z        BIT6
#define F_Poll_GSensor_Int      BIT7

#define u8SMBus2_Flag2          ECMEM_U8(OEMRAM2+0x45)
#define F_Poll_Thermal_IC2      BIT7

#define u8SMBus2_Flag3          ECMEM_U8(OEMRAM2+0x46)
#define u8SMBus2_Flag4          ECMEM_U8(OEMRAM2+0x47)

/*
 * SMBUS ch #3 control flag
 */
//#define u8SMBus3_Flag1           ECMEM_U8(OEMRAM2+0x48)
//#define u8SMBus3_Flag2           ECMEM_U8(OEMRAM2+0x49)
//#define u8SMBus3_Flag3           ECMEM_U8(OEMRAM2+0x4A)

/*
 * SMBUS ch #1 smart charger
 */
#define u8SMBus1_Flag6          ECMEM_U8(OEMRAM2+0x4B)
#define F_SBC_IC_Watt           BIT0
#define F_SBC_Sys_Volt          BIT1
#define F_SBC_Chg_Volt          BIT2
#define F_SBC_Chhg_Curr	        BIT3
#define F_SBC_AC_Prochot        BIT4
#define F_SBC_DC_Prochot        BIT5
#define F_SBC_AC_Lim2           BIT6

#define u8SMBus1_Flag7          ECMEM_U8(OEMRAM2+0x4C)
#define F_SBC_Set_Opt1          BIT0
#define F_SBC_Set_Opt2	        BIT1
#define F_SBC_Set_Opt3           BIT2

#define u8SMBus1_Flag8          ECMEM_U8(OEMRAM2+0x4D)
#define F_SBC_Get_AC_PH         BIT0
#define F_SBC_Get_DC_PH         BIT1
#define F_SBC_Get_SYS_V         BIT2
#define F_SBC_Get_AC_Lim2	    BIT3
#define F_SBC_Get_Opt1	        BIT4
#define F_SBC_Get_Opt2          BIT5
#define F_SBC_Get_Opt3          BIT6

#define u8SMBus1_Flag9          ECMEM_U8(OEMRAM2+0x4E)
#define F_SBC_Get_Inp_Curr      BIT0
#define F_SBC_Get_Chg_Volt      BIT1
#define F_SBC_Get_Chg_Curr	    BIT2

#define u8SMBus_Select          ECMEM_U8(OEMRAM2+0x4F)

typedef struct _SMBus_Data
{
	UINT8   u8Poll_Index[4];
} U_SMBus_Data;
#define uSMBus_Data             (*((U_SMBus_Data *)(OEMRAM2+0x50)))
#define u8SMBus_Poll_Index      uSMBus_Data.u8Poll_Index

#define u8SMBus1_InUsing        ECMEM_U8(OEMRAM2+0x54)
#define u8SMBus2_InUsing        ECMEM_U8(OEMRAM2+0x55)
#define u8SMBus3_InUsing        ECMEM_U8(OEMRAM2+0x56)
#define u8SMBus4_InUsing        ECMEM_U8(OEMRAM2+0x57)

#define u8SMBus1_Counter        ECMEM_U8(OEMRAM2+0x58)
#define u8SMBus2_Counter        ECMEM_U8(OEMRAM2+0x59)
#define u8SMBus3_Counter        ECMEM_U8(OEMRAM2+0x5A)
#define u8SMBus4_Counter		ECMEM_U8(OEMRAM2+0x5B)

#define u8SMBus1_Index          ECMEM_U8(OEMRAM2+0x5C)
#define u8SMBus2_Index          ECMEM_U8(OEMRAM2+0x5D)
#define u8SMBus3_Index          ECMEM_U8(OEMRAM2+0x5E)
#define u8SMBus4_Index			ECMEM_U8(OEMRAM2+0x5F)

#define u8Service_SMBus1        ECMEM_U8(OEMRAM2+0x60)
#define u8Service_SMBus2        ECMEM_U8(OEMRAM2+0x61)
#define u8Service_SMBus3        ECMEM_U8(OEMRAM2+0x62)
#define u8Service_SMBus4        ECMEM_U8(OEMRAM2+0x63)

#define u8SMBus1_TableSize      ECMEM_U8(OEMRAM2+0x64)
#define u8SMBus2_TableSize      ECMEM_U8(OEMRAM2+0x65)
#define u8SMBus3_TableSize      ECMEM_U8(OEMRAM2+0x66)
#define u8SMBus4_TableSize      ECMEM_U8(OEMRAM2+0x67)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _SmbusX_Status
{
    UINT8 byte;
    struct
    {
        FIELD F_SMBus1_OK: 	    1;	/* bit0 1 : SMBUS #1 access success */
        FIELD F_SMBus1_Fail:  	1;	/* bit1 1 : SMBUS #1 access fail */
        FIELD F_SMBus2_OK:  	1;	/* bit2 1 : SMBUS #2 access success */
        FIELD F_SMBus2_Fail: 	1; 	/* bit3 1 : SMBUS #2 access fail */
        FIELD F_SMBus3_OK: 	    1;	/* bit4 1 : SMBUS #3 access success */
        FIELD F_SMBus3_Fail:  	1;	/* bit5 1 : SMBUS #3 access fail */
        FIELD F_SMBus4_OK: 	    1;	/* bit6 1 : SMBUS #4 access success */
        FIELD F_SMBus4_Fail:  	1;	/* bit7 1 : SMBUS #4 access fail */
    } bit;
}U_SmbusX_Status;
#define uSmbusX_Status			(*((U_SmbusX_Status *)(OEMRAM2+0x6F)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u16SBC_Input_Current    ECMEM_U16(OEMRAM2+0x70)
#define u16SBC_Charge_Current   ECMEM_U16(OEMRAM2+0x72)
#define u16SBC_Charge_Voltage   ECMEM_U16(OEMRAM2+0x74)
#define u8SBC_Get_Step          ECMEM_U8(OEMRAM2+0x7A)
#define u8SBC_Set_Step          ECMEM_U8(OEMRAM2+0x7B)
#define u8SBC_Retry_Count       ECMEM_U8(OEMRAM2+0x7C)
#define u16SBC_Chg_Curr_Last    ECMEM_U16(OEMRAM2+0x7E)

/*
 * 0x80-0x8A : thermal control flag
 */
#define u8CPU_8S_Temp           ECMEM_U8(OEMRAM2+0x80)
#define u8GPU_AVG_Temp          ECMEM_U8(OEMRAM2+0x81)
#define u8CPU_8S_Temp_Index     ECMEM_U8(OEMRAM2+0x82)
#define u8CPU_Temp_Index        ECMEM_U8(OEMRAM2+0x83)
#define u8CPU_Temp_FailCount    ECMEM_U8(OEMRAM2+0x84)
#define u8GPU_Temp_FailCount    ECMEM_U8(OEMRAM2+0x85)
#define u8Fan1_Thm_Temp         ECMEM_U8(OEMRAM2+0x86)
#define u8GPU_Rtl_Temp          ECMEM_U8(OEMRAM2+0x87)
//#define u8Core2_Temp            ECMEM_U8(OEMRAM2+0x88)
#define u8Core2_Temp_Index      ECMEM_U8(OEMRAM2+0x89)  /* The index of cpu core2 offset */
#define u8Core2_AVG_Temp        ECMEM_U8(OEMRAM2+0x8A)
#define u8BSHP_WakeS3_Time      ECMEM_U8(OEMRAM2+0x8B)  /* battery wake from S3 when battery will enter ship mode */
#define u8BSFM_EnterS3_Time     ECMEM_U8(OEMRAM2+0x8C)  /* Low battery to S3 when battery will enter ship mode */
#define u8BSHP_Start_Time       ECMEM_U8(OEMRAM2+0x8D)  /* battery ready to enter ship mode */
#define u8bBSTG_WakeS3_Time     ECMEM_U8(OEMRAM2+0x8E)  /* battery wake from S3 when battery will enter storage mode */
#define u8BSTG_EnterS3_Time     ECMEM_U8(OEMRAM2+0x8F)  /* low battery to S3 when battery will enter storage mode */
#define u8BSTG_Start_Time       ECMEM_U8(OEMRAM2+0x90)  /* battery ready to enter storage mode */

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Control_Flag
{
    UINT8 byte;
    struct
    {
        FIELD F_CTRLB_RALT: 	    1;	/* bit0 */
        FIELD F_RALT_7_Make:  	    1;	/* bit1 */
        FIELD F_RALT_8_Make:    	1;	/* bit2 */
        FIELD reserved3: 	        1; 	/* bit3 reserved */
        FIELD F_RALT_BZ_En: 	    1; 	/* bit4 */
        FIELD reserved5: 	        2; 	/* bit5 - bit6 reserved */
        FIELD F_US_KB_Support_BR: 	1; 	/* bit7 */
    } bit;
}U_Control_Flag;
#define uControl_Flag		    (*((U_Control_Flag *)(OEMRAM2+0x91)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef struct _SCI_EVT_BUF
{
	UINT8   PD_SCI_Event_In_Index;      /* 0x292 */
    UINT8   PD_SCI_Event_Out_Index;     /* 0x293 */
    UINT8   SCI_Event_In_Index;         /* 0x294 */
    UINT8   SCI_Event_Out_Index;        /* 0x295 */
    UINT8   SCI_Event;                  /* 0x296 */
    UINT8   SCI_Event_Buffer[9];        /* 0x297-0x29F */
    UINT8   PD_SCI_Event_Buffer[8];     /* 0x2A0-0x2A7 */
}U_SCI_EVT_BUF;
#define uEC_QEvent              (*((U_SCI_EVT_BUF *)(OEMRAM2+0x92)))
/* uEC_QEvent from 0x292-0x2A7 */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8GPU_Fan_THM_Temp      ECMEM_U8(OEMRAM2+0xB4)
#define u8Fan_Init_Value        ECMEM_U8(OEMRAM2+0xB5)
#define u8CPU_Fan_Value         ECMEM_U8(OEMRAM2+0xB6)
#define u8Fan_Max_Value         ECMEM_U8(OEMRAM2+0xB8)
#define u8Fan_Min_Value         ECMEM_U8(OEMRAM2+0xB9)
#define u8GPU_Fan_Value         ECMEM_U8(OEMRAM2+0xBA)

typedef struct _GPU_AVG_Temp_Data
{
	UINT8   u8Data_Buf[4];              /* 0x2BC-0x2BF*/
} U_GPU_AVG_Temp_Data;
#define uGPU_AVG_Temp_Data      (*((U_GPU_AVG_Temp_Data *)(OEMRAM2+0xBC)))
#define GPU_Temp_Buf            uGPU_AVG_Temp_Data.u8Data_Buf

#define u8Bat_Led_Index         ECMEM_U8(OEMRAM2+0xC0)
#define u8Pwr_Led_Index         ECMEM_U8(OEMRAM2+0xC1)
#define u8Skip_LED_GPIO         ECMEM_U8(OEMRAM2+0xC2)
//#define u8LED_Step_Debug        ECMEM_U8(OEMRAM2+0xC3)
#define u16SSD_PLN_Time         ECMEM_U16(OEMRAM2+0xC6)

/*
 * 0xD0-0xFF : Smart charger control variables 2
 */
#define u16SBC_SYS_Voltage   	ECMEM_U16(OEMRAM2+0xD0)
#define u16SBC_T1_T2   		    ECMEM_U16(OEMRAM2+0xD2)
#define u16SBC_AC_Limit2 		ECMEM_U16(OEMRAM2+0xD4)
#define u16SBC_AC_Prochot       ECMEM_U16(OEMRAM2+0xD6)
#define u16SBC_DC_Prochot       ECMEM_U16(OEMRAM2+0xD8)
#define u16SBC_Control0   		ECMEM_U16(OEMRAM2+0xDA)
#define u16SBC_Control1   		ECMEM_U16(OEMRAM2+0xDC)
#define u16SBC_Control2   		ECMEM_U16(OEMRAM2+0xDE)
#define u16SBC_Control3  		ECMEM_U16(OEMRAM2+0xE0)

#define u16SBC_R_IN_Current     ECMEM_U16(OEMRAM2+0xE8)
#define u16SBC_R_Chg_Current    ECMEM_U16(OEMRAM2+0xEA)
#define u16SBC_R_Chg_Voltage    ECMEM_U16(OEMRAM2+0xEC)
#define u16SBC_R_AC_Prochot     ECMEM_U16(OEMRAM2+0xEE)
#define u16SBC_R_DC_Prochot     ECMEM_U16(OEMRAM2+0xFA)
#define u16SBC_R_Control0    	ECMEM_U16(OEMRAM2+0xF2)
#define u16SBC_R_Control1    	ECMEM_U16(OEMRAM2+0xF4)
#define u16SBC_R_Control2    	ECMEM_U16(OEMRAM2+0xF6)
#define u16SBC_R_Control3    	ECMEM_U16(OEMRAM2+0xF8)
#define u16SBC_R_SYS_Voltage   	ECMEM_U16(OEMRAM2+0xFA)
#define u16SBC_R_AC_Limit2 		ECMEM_U16(OEMRAM2+0xFC)

//*****************************************************************************
//-----------------------------------------------------------------------------
//  OEM RAM 3 (ECRAM)
//-----------------------------------------------------------------------------
//*****************************************************************************
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef struct _ACPI_EC_SMBUS
{
	UINT8   SMB_PRTC;               /* EC SMB1 Protocol register */
    UINT8   SMB_STS;                /* EC SMB1 Status register */
    UINT8   SMB_ADDR;               /* EC SMB1 Address register */
    UINT8   SMB_CMD;                /* EC SMB1 Command register */
    UINT8   SMB_DATA[32];           /* EC SMB1 Data register array (32 bytes) */
    UINT8   SMB_BCNT;               /* EC SMB1 Block Count register */
    UINT8   SMB_ALRA;               /* EC SMB1 Alarm Address register */
    UINT8   SMB_ALRD[2];            /* EC SMB1 Alarm Data register */
    UINT8   SMB_Channel;
}U_ACPI_EC_SMBUS;
#define uACPI_EC_SMBus          (*((U_ACPI_EC_SMBUS *)(OEMRAM3+0x00)))
/* ECRAM for ACPI EC SMBus interface*/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8CPU_Fan_Percent       ECMEM_U8(OEMRAM3+0x2C)  /* Set Fan 1 RPM percentage */
#define u8GPU_Fan_Percent       ECMEM_U8(OEMRAM3+0x2D)  /* Set Fan 2 RPM percentage */
#define u8Get_CPU_Fan_Percent   ECMEM_U8(OEMRAM3+0x2E)  /* Get Fan 1 RPM percentage */
#define u8Get_GPU_Fan_Pwecent   ECMEM_U8(OEMRAM3+0x2F)  /* Get Fan 2 RPM percentage */
#define u16BAT1_Trip_Point      ECMEM_U16(OEMRAM3+0x30) /* Battery Trip Point */
#define u16BAT1_Cycle_Count     ECMEM_U16(OEMRAM3+0x32) /* Battery cycle count */

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Max6958_Flag
{
    UINT8 byte;
    struct
    {
        FIELD F_P80_init_sta1: 	    1;	/* bit0 */
        FIELD F_P80_init_sta2:  	1;	/* bit1 */
        FIELD F_P80_init_sta1_err:  1;	/* bit2 */
        FIELD F_P80_init_sta2_err: 	1; 	/* bit3 */
        FIELD reserved: 	        4; 	/* bit4 - bit7 reserved */
    } bit;
}U_Max6958_Flag;
#define uMax6958_Flag		    (*((U_Max6958_Flag *)(OEMRAM3+0x3F)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Power_Flag1
{
    UINT8 byte;
    struct
    {
        FIELD F_adapter_in: 	    1;	/* bit0 1: AC adapter exist */
        FIELD F_power_on:  	        1;	/* bit1 1: system power on */
        FIELD F_enter_SUS:  	    1;	/* bit2 1: host enter suspend to RAM mode */
        FIELD F_AC_Power_In: 	    1; 	/* bit3 1: ACIN Pin status is High */
        FIELD F_ThrmPassiveMode: 	1;	/* bit4 1: Thermal Passive Mode Enable  0:Thermal Active Mode */
#if (HP_NEW_ACIN_FLOW)
        FIELD F_AdpIDUnknow:  	    1;	/* bit5 1: Smart Adpater ID is unknown */
#else
        FIELD reserved:  	        1;	/* bit5 */
#endif
        FIELD F_PdAdp_lower20V: 	1;	/* bit6 1: PD adapter volt is lower 20v by "gaming project" need */
        FIELD F_PdAdp_plugin:  	    1;	/* bit7 1: To nodify BIOS PD adapter plug in to skip smart adapter WMI MSG. */
    } bit;
}U_Power_Flag1;
#define uPower_Flag1	        (*((U_Power_Flag1 *)(OEMRAM3+0x40)))
#define u8Power_Flag1           ECMEM_U8(OEMRAM3+0x40)
#define B_Adapter_In            BIT(0)  /* 1: AC adapter exist */
#define B_AC_Power_In           BIT(3) 	/* 1: ACIN Pin status is High */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Power_Flag2
{
    UINT8 byte;
    struct
    {
        FIELD F_Win7OS: 	    1;	/* bit0 1: Windows 7 OS */
        FIELD F_QuickWebMode:  	1;	/* bit1 1: BIOS boot to QW mode */
        FIELD reserved:  	    1;	/* bit2 1 */
        FIELD F_SUSEOS: 	    1; 	/* bit3 1: SUSE OS & uBuntuOS */
        FIELD F_LinuxOS: 	    1;	/* bit4 1: Linux OS */
        FIELD F_BatLowLED:  	1;	/* bit5 1: turn on/off battery LED */
        FIELD reserved6: 	    1;	/* bit6 1 */
        FIELD F_SmartAdpErr:  	1;	/* bit7 1: Smart Adapter ID pin error */
    } bit;
}U_Power_Flag2;
#define uPower_Flag2	        (*((U_Power_Flag2 *)(OEMRAM3+0x41)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Sys_Flag
{
    UINT8 byte;
    struct
    {
        FIELD reserved: 	    1;	/* bit0 */
        FIELD F_Camers_Status:  1;	/* bit1 1 : CAM OFF	 , 0 : CAM ON */
        FIELD F_SysIOk:  		1;	/* bit2 1: System I averager OK */
        FIELD F_McuNeedupdate: 	1; 	/* bit3 */
        FIELD F_KBDLedSta:  	1;	/* bit4 1: keyboard LED status */
        FIELD F_OOBE_KBDLedSta: 1;	/* bit5 1: F5 not toggle in OOBE */
        FIELD F_McuupdateDone:  1;	/* bit6 update done = 1 , update fail = 0 => update success */
        FIELD F_McuupdateFail:  1;	/* bit7 update done = 1 , update fail = 1 => update fail */
    } bit;
}U_Sys_Flag;
#define uSYS_Flag				(*((U_Sys_Flag *)(OEMRAM3+0x42)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _SYS_MISC
{
    UINT8 byte;
    struct
    {
        FIELD F_InitAMDVGA: 	1;	/* bit0 : */
        FIELD F_AMDInitOK:  	1;	/* bit1 : */
        FIELD F_ACPI_OS:  		1;	/* bit2 1: system in ACPI environment */
        FIELD F_ActionMode: 	1; 	/* bit3 1: Apple mode */
        FIELD F_VGAUMA:  		1;	/* bit4 1: nVidia 0:UMA */
        FIELD F_Thrm_62368:  	1;	/* bit5 1: thermal temp over 62368 trig point!! */
        FIELD F_DPL1_W_FAIL:  	1;	/* bit6 1: DPL1 Write FAIL 0: DPL Write PASS */
        FIELD F_Local2Hot:  	1;	/* bit7 1: Thermister temperature over heart  0: Normal */
    } bit;
}U_SYS_MISC;
#define uSys_Misc1				(*((U_SYS_MISC *)(OEMRAM3+0x43)))
#define u8SYS_MISC1			    ECMEM_U8(OEMRAM3+0x43)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Rtm_Event
{
    UINT8 byte;
    struct
    {
        FIELD F_Thrm_Table: 	1;	/* bit0 1: change to CPU fan table, 0: board sensor fan table */
        FIELD F_Bat2Hot:  	    1;	/* bit1 1: Battery for S4 */
        FIELD F_FanNotAllOn:  	1;	/* bit2 1: Fan don't support fan-always-on */
        FIELD F_Gpu2Hot: 	    1; 	/* bit3 1: GPU for S4 */
        FIELD F_Cpu2Hot:  		1;	/* bit4 1: CPU for S4 */
        FIELD F_Gpu2HotThrot:  	1;	/* bit5 1: GPU too hot throttling */
        FIELD reserved:  	    1;	/* bit6 */
        FIELD F_StopSmBus:  	1;	/* bit7 1:Stop read SM-bus */
    } bit;
}U_Rtm_Event;
#define ubRtm_Event				(*((U_Rtm_Event *)(OEMRAM3+0x44)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Sys_Model       /* machine model ID */
{
    UINT8 byte;
    struct
    {
        FIELD F_OOBE_Sta: 	        1;	/* bit0 */
        FIELD reserved1:  	        1;	/* bit1 - bit2 */
        FIELD F_FnF2_1st_Mk: 	    1; 	/* bit3 */
        FIELD F_EC_USB_CHARGER_En:  1;	/* bit4 1: enable USB charge 0: disable USB charge */
        FIELD reserved5:  	        1;	/* bit5 */
        FIELD F_BBK_WaitUnLock:  	1;	/* bit6 */
        FIELD F_BBK_Lock_en:  	    1;	/* bit7 */
    } bit;
}U_Sys_Model;
#define uSYS_Model				(*((U_Sys_Model *)(OEMRAM3+0x45)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8G753_THM_Temp         ECMEM_U8(OEMRAM3+0x47)  /* G752 thermal IC temp */
#define u8IR_Sensor_Temp        ECMEM_U8(OEMRAM3+0x48)  /* IR sensor temp for tool log data */
#define u8Thermistor2_temp      ECMEM_U8(OEMRAM3+0x49)  /* GPI5 thermistor temp, TM5 */
#define u8Thermistor3_temp      ECMEM_U8(OEMRAM3+0x4A)  /* GPI4 thermistor temp, TM4 */
#define u8G781_THM_Temp         ECMEM_U8(OEMRAM3+0x4B)  /* G781 thermal IC temp */
#define u8BSTG_Step             ECMEM_U8(OEMRAM3+0x4C)  /* for battery storage mode control used, tool write this byte. */

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Wlan_Status
{
    UINT8 byte;
    struct
    {
        FIELD F_wwan_plugin: 	1;	/* bit0 wwan plug in */
        FIELD F_wwan_plugout:  	1;	/* bit1 wwan plug out */
        FIELD F_wwan_Re_plugin: 1;	/* bit2 wwan plug out and plug in again */
        FIELD reserved: 	    5; 	/* bit3-bit7 */
    } bit;
}U_Wlan_Status;
#define uWlan_Status			(*((U_Wlan_Status *)(OEMRAM3+0x4D)))  /* wwan status */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Evt_Pending
{
    UINT8 byte;
    struct
    {
        FIELD F_evt_lid_change: 1;	/* bit0 lid switch is changed */
        FIELD reserved:  	    7;	/* bit1-bit7 */
    } bit;
}U_Evt_Pending;
#define uEvt_Pending		    (*((U_Evt_Pending *)(OEMRAM3+0x4E)))  /* event pending(Legacy mode) */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8PD_Message_ID         ECMEM_U8(OEMRAM3+0x4F)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Platform_Misc
{
    UINT8 byte;
    struct
    {
        FIELD F_Dual_Fan_Active:    1;	/* bit0 1: System has dual fan */
        FIELD F_TS_ON_Sta:          1;	/* bit1 1: TS is ON, TS is OFF. */
        FIELD reserved:             1;	/* bit2 */
        FIELD F_DPTF_DrvInst:       1;	/* bit3 1: DPTF driver has installed. */
        FIELD F_S3CriticalAction:   1;	/* bit4 EC set to BIOS reference */
        FIELD F_dptfIsOk:           1;	/* bit5 BIOS every 5 minutes will write 1 */
        /* if over 5 min + 30 sec, then EC issue SCI to notify BIOS need change to fixed PL1 mode.*/
        FIELD F_Button_DrvInst:     1;	/* bit6 1: Intel HID Event Filter driver has installed. */
        FIELD F_dptf_off:           1;	/* bit7 0: DPTF mode, 1: EC dynamic mode */
    } bit;
}U_Platform_Misc;
#define uPlatform_Misc			(*((U_Platform_Misc *)(OEMRAM3+0x50)))  /* event pending(Legacy mode) */
#define u8Platform_Misc         ECMEM_U8(OEMRAM3+0x50)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _EvtMgr_Status
{
    UINT8 byte;
    struct
    {
        FIELD F_evt_lid:        1;	/* bit0 1: lid switch real status */
        FIELD F_evt_lid_Qk:     1;	/* bit1 1: lid switch real status for quickly */
        FIELD F_adapter_pin_QK: 1;	/* bit2 1: AC adaptor pin QK */
        FIELD F_evt_disableKB:  1;	/* bit3 1: BIOS notify EC disable KB */
        FIELD reserved:         3;	/* bit4-bit6 */
        FIELD F_evt_wwandet:    1;	/* bit7 1: this is wwan in event. */
    } bit;
}U_EvtMgr_Status;
#define uEVT_MGR_Status			(*((U_EvtMgr_Status *)(OEMRAM3+0x52)))  /* event pending(Legacy mode) */
#define u8EVT_Status            ECMEM_U8(OEMRAM3+0x52)

#define B_Evt_Lid               BIT0  	/* lid switch real status */
//#define B_Evt_Lid_Qk          BIT1  	/* lid switch real status for quickly */
#define B_Adapter_Pin_OK	    BIT2	/* AC adaptor pin from charger ACOK */
#define B_Evt_KB_Disable        BIT3  	/* BIOS notify EC disable KB */
#define B_Evt_Wwan              BIT7  	/* this is wwan in event. */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8CPU_ID                ECMEM_U8(OEMRAM3+0x53)
#define u8GPU_ID                ECMEM_U8(OEMRAM3+0x54)
#define u8Sleep_Type            ECMEM_U8(OEMRAM3+0x55)
//define Tml_VGA                ECMEM_U8(OEMRAM3+0x56)  /* Temperature Average, Get VGA temp */
#define u8CPU_RTL_Temp          ECMEM_U8(OEMRAM3+0x57)  /* Real-time CPU Temperature */
#define u8CPU_AVG_Temp          ECMEM_U8(OEMRAM3+0x58)  /* CPU Temperature */
#define u8Thermistor1_Temp      ECMEM_U8(OEMRAM3+0x59)  /* GPI6 (TM6) Thermistor Temp */
//#define u8PCH_Temp            ECMEM_U8(OEMRAM3+0x5B)
#define u8CPU2_RTL_Temp         ECMEM_U8(OEMRAM3+0x5C)  /* CPU Core #2 Temperature */

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _POWER_FLAG3
{
    UINT8 byte;
    struct
    {
        FIELD F_EC_QuickWeb_On: 	1;	/* bit0 1: 1 Power on via quick button*/
        FIELD F_PD_IC_UPDATE:  		1; 	/* bit1 1: PD IC need to update */
        FIELD reserved:  			1;	/* bit2  */
        FIELD F_TPD_Dev_Off: 		1; 	/* bit3 1: touchpad off, 0: touchpad on (default) */
        FIELD F_BIOSTOPSWAP_Flg:	1;	/* bit4 1: BIOS inform Enable TOP SWAP pin */
        FIELD F_RESUME_S3:  		1;	/* bit5 1: resume from S3 */
        FIELD F_SAVEROM_Flag:  		1;	/* bit6 1: SAVE ROM flag */
        FIELD F_TOPSWAP_Flg:  		1;	/* bit7 1: Enable TOP SWAP pin */
    } bit;
}U_POWER_FLAG3;
#define uPower_Flag3		    (*((U_POWER_FLAG3 *)(OEMRAM3+0x5F)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8Reboot_Time           ECMEM_U8(OEMRAM3+0x60)
#define u8BSHP_Step             ECMEM_U8(OEMRAM3+0x61)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _bUni_Status
{
    UINT8 byte;
    struct
    {
        FIELD F_LidSwDbgMode:   1;	/* bit0 1: LID SW debug mode enable */
        FIELD F_PCIE_SSD:       1;	/* bit1 1: PCIE SSD 0: SATA SSD */
        FIELD F_GC6_Ack:        1;	/* bit2 1: notify OS EC ready to enter GC6 0: EC is non-GC6 status */
        FIELD F_GC6_Request:    1;	/* bit3 1: BIOS request EC enter GC6       0: BIOS is non-GC6 status */
        FIELD F_VGASMBFail:     1;	/* bit4 1: VGA read fail, doesn't read */
        FIELD F_LocalFail:      1;	/* bit5 1: Local senser fail, doesn't read again */
        FIELD F_PRIVACY_STATUS: 1;	/* bit6 1: PRIVACY screen on 0:PRIVACY screen off */
        FIELD F_PRIVACY_Sku:    1;	/* bit7 0: Normal Panel 	1: Privicy Panel */
    } bit;
}U_bUni_Status;
#define uUni_Status			    (*((U_bUni_Status *)(OEMRAM3+0x67)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Sys_Misc2
{
    UINT8 byte;
    struct
    {
        FIELD F_ACINAutoPowerOn:    1;	/* bit0 1: Enable 0: Disable (Power on when AC detected for 6U SKU) */
        FIELD reserved:             1;	/* bit1 */
        FIELD F_GPU_OCP_Prochot:    1;	/* bit2 1: GPU_AC_BATT enable */
        FIELD F_PollGS:             1;	/* bit3 1: Need to polling G-sensor */
        FIELD F_Sec4ForceShDn:      1;	/* bit4 1: force shutdow flag for assert RSMRST */
        FIELD F_APU_Prochot:        1;	/* bit5 1: H_Procehot enable */
        FIELD reserved6:            1;	/* bit6 */
        FIELD F_HighResolutionMode: 1;	/* bit7 1: DP alt mode is high resolution mode */
    } bit;
}U_Sys_Misc2;
#define ubSys_Misc2		        (*((U_Sys_Misc2 *)(OEMRAM3+0x68)))
#define u8Sys_Misc2             ECMEM_U8(OEMRAM3+0x68)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Bat_Misc3
{
    UINT8 byte;
    struct
    {
        FIELD F_BAT_OTP:                1;	/* bit0 1: Battery over temperature 65'C */
        FIELD F_Bat_Ship_Mode:          1;	/* bit1 1: F_bat_ship_error */
        FIELD F_BAT_CSP_SCU_EN:         1;	/* bit2 1: Battery CSP mode enable flag */
        FIELD F_BAT_LTemp:              1;	/* bit3 1: BATTERY LOW TEMPERATURE */
        FIELD F_BAT_CT_LABEL:           1;	/* bit4 1: HP CT_Level, 0: none HP */
        FIELD F_BAT_MANUFACTURE_NAME:   1;	/* bit5 1: HP manufacture name 0: none HP */
        FIELD F_BAT_TYPE_Valid:         1;	/* bit6 1: faor battery type valid */
        FIELD F_SCU_mode:               1;	/* bit7 1: F10 bios setup menu. */
    } bit;
}U_Bat_Misc3;
#define uBAT1_Misc3			    (*((U_Bat_Misc3 *)(OEMRAM3+0x69)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8Sys_Err_Led           ECMEM_U8(OEMRAM3+0x6A)
#define u8BAT1_Boot_Cap         ECMEM_U8(OEMRAM3+0x6B)  /* add for block system power on */
#define u8BAT1_Warn_Cap         ECMEM_U8(OEMRAM3+0x6D)  /* battery low threshold(S0~S3) (%) (also pulse batt led) */
#define u8BAT1_Low_Cap          ECMEM_U8(OEMRAM3+0x6E)  /* battery low threshold(S4) (%) */
#define u8BAT1_Fail_Cause       ECMEM_U8(OEMRAM3+0x6F)  /* battery fail ID */
#define u16BAT1_DCap            ECMEM_U16(OEMRAM3+0x70) /* design capacity */
#define u16BAT1_FCC          	ECMEM_U16(OEMRAM3+0x72) /* last full charge capacity */
#define u16BAT1_DVolt           ECMEM_U16(OEMRAM3+0x74) /* design voltage(word) */
#define u8WMI_Charge_Mode       ECMEM_U8(OEMRAM3+0x76)  /* WMICHG */

typedef struct _BAT_Type_Data
{
	UINT8   u8Data_Buf[11];     /* MBAT_TYPE[11] : 11 bytes manufacturer name */
} U_BAT_Type_Data;
#define uBAT_Type_Data         (*((U_BAT_Type_Data *)(OEMRAM3+0x77)))
#define BAT1_Type_Buf           uBAT_Type_Data.u8Data_Buf

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Bat1_State
{
    UINT8 byte;
    struct
    {
        FIELD F_bat_discharging:    1;	/* bit0 1: indicates battery is in discharging */
        FIELD F_bat_charging:       1;	/* bit1 1: indicates battery is in charging */
        FIELD F_bat_critical:       1;	/* bit2 1: indicates battery is in the critical energy state */
        FIELD reserved:             5;	/* bit3-bit7 */
    } bit;
}U_Bat1_State;
#define uBAT1_State			    (*((U_Bat1_State *)(OEMRAM3+0x82)))   /* battery state */
#define u8BAT1_State            ECMEM_U8(OEMRAM3+0x82)
#define B_Bat1_Discharged       BIT(0)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8BAT1_Rate_L           ECMEM_U8(OEMRAM3+0x83) /* battery present rate */
#define u8BAT1_Rate_H           ECMEM_U8(OEMRAM3+0x84)
#define u8BAT1_RmCap_L          ECMEM_U8(OEMRAM3+0x85) /* battery remaining capacity */
#define u8BAT1_RmCap_H          ECMEM_U8(OEMRAM3+0x86)
#define u8BAT1_Volt_L           ECMEM_U8(OEMRAM3+0x87) /* battery present voltage */
#define u8BAT1_Volt_H           ECMEM_U8(OEMRAM3+0x88)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Sys_Misc3
{
    UINT8 byte;
    struct
    {
#ifdef HP_BEEPSOUND_RTK
        FIELD F_RTKAmpInit:     1;	/* bit0 */
        FIELD F_RTKAmpBeep:     1;	/* bit1 */
        FIELD F_RTKAmpBeepOn:   1;	/* bit2 */
        FIELD reserved:         1;	/* bit3 */
#endif /* HP_BEEPSOUND_RTK */
#ifdef HP_SMARTAMP
        FIELD F_Amp1InitOK:     1;	/* bit0 */
        FIELD F_Amp2InitOK:     1;	/* bit1 */
        FIELD F_Amp1InitFail:   1;	/* bit2 */
        FIELD F_Amp2InitFail:   1;	/* bit3 */
#endif /* HP_SMARTAMP */
        FIELD F_AmpDataExist:   1;	/* bit4 */
        FIELD reserved5:        1;	/* bit5 */
        FIELD F_Amp1KDone:      1;	/* bit6 */
        FIELD F_AmpVerbTBOk:    1;	/* bit7 */
    } bit;
}U_Sys_Misc3;
#define uSys_Misc3			    (*((U_Sys_Misc3 *)(OEMRAM3+0x89)))
#define u8Sys_Misc3             ECMEM_U8(OEMRAM3+0x89)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8CPU_Present_Count     ECMEM_U8(OEMRAM3+0x8A)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _SmartAmp_Status
{
    UINT8 byte;
    struct
    {
        FIELD F_SpeakerFG:      1;	/* bit0 */
        FIELD F_SpeakerZylux:   1;	/* bit1 */
        FIELD reserved:         6;	/* bit2-bit7 */
    } bit;
}U_SmartAmp_Status;
#define uSmart_Amp_Status		(*((U_SmartAmp_Status *)(OEMRAM3+0x88)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8Power_Source           ECMEM_U8(OEMRAM3+0x8C)  /* _PSR */
/* 0: Off-line
 * 1: On-line */

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Bat1_Sta_Lo
{
    UINT8 byte;
    struct
    {
        FIELD reserved:         4;	/* bit0-bit3 */
        FIELD F_Fully_dischrg:  1;	/* bit4 */
        FIELD F_Fully_chrg:     1;	/* bit5 */
        FIELD F_Discharging:    1;	/* bit6 */
        FIELD F_Initialized:    1;	/* bit7 */
    } bit;
}U_Bat1_Sta_Lo;
#define uBAT1_Sta_L			(*((U_Bat1_Sta_Lo *)(OEMRAM3+0x8D)))
#define u8BAT1_Sta_L        ECMEM_U8(OEMRAM3+0x8D)  /* _STA */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Bat1_Sta_Hi
{
    UINT8 byte;
    struct
    {
        FIELD F_RemTime_alarm:  1;	/* bit0 */
        FIELD reserved:         7;	/* bit1-bit7 */
    } bit;
}U_Bat1_Sta_Hi;
#define uBAT1_Sta_H			    (*((U_Bat1_Sta_Hi *)(OEMRAM3+0x8E)))
#define u8BAT1_Sta_H            ECMEM_U8(OEMRAM3+0x8E)  /* _STA */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8BAT1_FCC_Chg_Time     ECMEM_U8(OEMRAM3+0x8F)
#define u16BAT1_RmTime          ECMEM_U16(OEMRAM3+0x90) /* battery remaining time to empty */
#define u16BAT1_FCC_Last        ECMEM_U16(OEMRAM3+0x92) /* FCC update by Battery */

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Thermal_Mode
{
    UINT8 byte;
    struct
    {
        FIELD F_NormalMode:         1;	/* bit0 1: if thermal in normal mode */
        FIELD F_CoolerMode:         1;	/* bit1 1: if thermal in cooler mode */
        FIELD F_PerformanceMode:    1;	/* bit2 1: if thermal in Performance mode */
        FIELD F_QuietMode:          1;	/* bit3 1: if thermal in quiet mode */
        FIELD reserved:             4;	/* bit4-bit7 */
    } bit;
}U_Thermal_Mode;
#define uThermal_Mode			(*((U_Thermal_Mode *)(OEMRAM3+0x95)))
#define u8Thermal_Mode			ECMEM_U8(OEMRAM3+0x95)	/* GS support */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8bBAT1_Rsoc 			ECMEM_U8(OEMRAM3+0x96)
#define u8BAT1_Chg_Curr_L 	    ECMEM_U8(OEMRAM3+0x97)
#define u8BAT1_Chg_Curr_H 	    ECMEM_U8(OEMRAM3+0x98)
#define u8BAT1_Chg_Volt_L 		ECMEM_U8(OEMRAM3+0x99)
#define u8BAT1_Chg_Volt_H 		ECMEM_U8(OEMRAM3+0x9A)
//#define u8BAT1_Avg_Curr_L 		ECMEM_U8(OEMRAM3+0x9B)
//#define u8BAT1_Avg_Curr_H 		ECMEM_U8(OEMRAM3+0x9C)
#define u8BAT1_Temp_L 			ECMEM_U8(OEMRAM3+0x9D)
#define u8BAT1_Temp_H 			ECMEM_U8(OEMRAM3+0x9E)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Fan_Flag
{
    UINT8 byte;
    struct
    {
        FIELD reserved:             6;	/* bit0-bit5 */
        FIELD F_FanSpeedNotReach:   1;	/* bit6 */
        FIELD F_FanIsError:         1;	/* bit7 */
    } bit;
}U_Fan_Flag;
#define uFan_Flag			    (*((U_Fan_Flag *)(OEMRAM3+0x9F)))
#define u8Fan_Flag 			    ECMEM_U8(OEMRAM3+0x9F) 	/* FAN self test */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/*
 * HP QLB WMI ECRAM 0xA0 ~ 0xA7
 */
#define u8KBC_Hotkey			ECMEM_U8(OEMRAM3+0xA0)	/* KBC hotkey function query */

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _AT6_Patch
{
    UINT8 byte;
    struct
    {
        FIELD reserved0:        1;	/* bit0 */
        FIELD F_CPU_Type:       2;	/* bit1-bit2 */
        FIELD reserved:         4;	/* bit3-bit6 */
        FIELD F_FullKeys:       1;	/* bit7 1 : 17" keyboard */
    } bit;
}U_AT6_Patch;
#define uAT6_Patch	            (*((U_AT6_Patch *)(OEMRAM3+0xA1)))
#define u8AT6_Patch             ECMEM_U8(OEMRAM3+0xA1)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

//#define u8WMI_Hotkey 			ECMEM_U8(OEMRAM3+0xA2)
/*
 * Below items are only for OMEN API
 */

/* Q-event 60 */
#define WMI_MIC_MUTE_event		0x08
#define WMI_TP_En_event			0x40	/* Touchpad Enable event */
#define WMI_TP_Dis_event		0x41 	/* Touchpad Disable event */
#define WMI_WinKey_En_event		0x42 	/* Window key Enable event */
#define WMI_WinKey_Dis_event	0x43 	/* Window key Disable event */
#define WMI_VoodooKey_event		0x44 	/* Voodoo key event */
#define WMI_HPCC_event		    0x45 	/* HPCC key event */

/* Q-event 61 */
#define WMI_MIPIAPPSwitch_event	0x00 	/* MIPI APP switch key event */
#define WMI_Disbrightness_event	0x01 	/* 2nd Display Brightness key event */
#define WMI_PwrOnoff_event		0x02 	/* 2nd Display Power On/Off */
#define WMI_MIPINubPad_event	0x03 	/* MIPI number pad key event */
#define WMI_Touchstat_event		0x04 	/* MIPI number pad key event */
#define WMI_IRthermalON_event	0x05 	/* Alert of system thermal ON */
#define WMI_IRthermalOFF_event	0x06 	/* Alert of system thermal OFF */
#define WMI_MIPIAPPSwitch_event_LongPress	0x10 	/* MIPI APP switch key event */
#define WMI_FNESC_event		    0x46 	/* FN+ESC key event */

/* Q-event 64 */
#define WMI_HP_HUB_ShortPress	0x00 	/* HP_Hub short press */
#define WMI_HP_HUB_LongPress	0x01 	/* HP_Hub Long press */

#define u8Smart_Adapter_Id 		ECMEM_U8(OEMRAM3+0xA3)	/* smart adapter */

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _EC_Bat1_Status
{
    UINT8 byte;
    struct
    {
        FIELD F_bat_in:                 1;	/* bit0 1: first battery exist */
        FIELD reserved:                 1;	/* bit1 */
        FIELD F_bat_destroy:            1;	/* bit2 1: first battery mulfunction */
        FIELD F_bat_hotkey_shipmode:    1;	/* bit3 1: press hotkey let battery enter ship mode in setupmenu */
        FIELD reserved4:                1;	/* bit4 */
        FIELD F_bat_low:                1;	/* bit5 1: battery low */
        FIELD F_bat_ship_error:         1;	/* bit6 1: ship mode for SMBus error(F8) */
        FIELD F_bat_S3_critical:        1;	/* bit7 1: first battery fully discharged */
    } bit;
}U_EC_Bat1_Status;
#define uBAT1_Status			(*((U_EC_Bat1_Status *)(OEMRAM3+0xA4)))
#define u8BAT1_Status 			ECMEM_U8(OEMRAM3+0xA4)
#define B_Bat1_In          	    BIT(0)
#define B_Bat1_Low         	    BIT(5)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Bat1_Chg_Status
{
    UINT8 byte;
    struct
    {
        FIELD F_BlockBatMChrg: 		1;	/* bit0 1: Block Main battery charge */
        FIELD F_BatShipWake:  		1; 	/* bit1 1: Battery Wake From Ship mode, 0 : battery storage mode or non set */
        FIELD F_bat_overtemp:  		1;	/* bit2 1: first battery over heat */
        FIELD F_bat_fastchg: 	    1; 	/* bit3 1: first battery in fast charge */
        FIELD F_bat_wakeup:		    1;	/* bit4 1: battery gauge working */
        FIELD F_bat_InCharge:  		1;	/* bit5 1: battery in any charge phase */
        FIELD F_bat_WakeChg:        1;	/* bit6 1: battery in wakeup charge phase */
        FIELD F_bat_reCharge:  		1;	/* bit7 1: re-Charge */
    } bit;
}U_Bat1_Chg_Status;
#define uBAT1_Chg_Status		(*((U_Bat1_Chg_Status *)(OEMRAM3+0xA5)))
#define u8BAT1_Chg_Status 		ECMEM_U8(OEMRAM3+0xA5)
#define B_Bat1_InCharged    	BIT(5)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _BAT1_MISC
{
    UINT8 byte;
    struct
    {
        FIELD reserved0: 			1;	/* bit0 */
        FIELD F_force_discA:  		1; 	/* bit1 1: discharge first battery by host request */
        FIELD F_MfgStop:  			1;	/* bit2 1: Mfg utility Stop battery charge */
        FIELD F_Enter_PCU_Mode: 	1; 	/* bit3 1: enter charge/discharge debug mode (from PCU command) */
        FIELD F_Run_PCU_Mode:		1;	/* bit4 1: Run debug mode after get PCU command */
        FIELD F_S3BatLowWake:  		1;	/* bit5 1: Had sent out S3 wake event */
#if (BARREL_RTL_DX_SUPPORT)
        FIELD F_BAT_DxNotifyChange: 1;	/* bit6  1: Dx notify change */
#else
        FIELD reserved6:  			1;	/* bit7  */
#endif
        FIELD reserved7:  			1;	/* bit7  */
    } bit;
}U_BAT1_MISC;
#define uBAT1_Misc				(*((U_BAT1_MISC *)(OEMRAM3+0xA6)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _MPLT_MISC
{
    UINT8 byte;
    struct
    {
        FIELD reserved: 		2;	/* bit0-bit1 */
        FIELD F_ACE_13:  		1; 	/* bit2 1: 13" LCD */
        FIELD F_ACE_14:  		1;	/* bit3 1: 14" LCD */
        FIELD F_ACE_15: 	    1; 	/* bit4 1: 15" LCD */
        FIELD F_ACE_17:		    1;	/* bit5 1: 17" LCD */
        FIELD reserved6:  		1;	/* bit6 */
        FIELD F_SKU_6U:  		1;	/* bit7 1: 6U SKU 0: non-6U SKU */
    } bit;
}U_MPLT_MISC;
#define uMplt_Misc			    (*((U_MPLT_MISC *)(OEMRAM3+0xA7)))
#define u8Mplt_Misc 			ECMEM_U8(OEMRAM3+0xA7)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _MCPP_WA
{
    UINT8 byte;
    struct
    {
        FIELD F_McppEn:  		1; 	/* bit0 1: For SWPE enable this bit. */
        FIELD F_McppBIOSWR:  	1;	/* bit1 1: For BIOS write */
        FIELD F_McppLANBoot: 	1; 	/* bit2 1: For BIOS write if in LAN boot condition */
        FIELD F_S5AutoPoweron:	1;	/* bit3 1: S5 auto power on enable 0:disable */
        FIELD reserved: 		4;	/* bit4-bit7 */
    } bit;
}U_MCPP_WA;
#define uMcpp_Wa			    (*((U_MCPP_WA *)(OEMRAM3+0xA8)))
#define u8Mcpp_Wa 				ECMEM_U8(OEMRAM3+0xA8)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _HP_WMI0
{
    UINT8 byte;
    struct
    {
        FIELD reserved:         2;	/* bit0-bit1 */
        FIELD F_SensorAct1:     1;	/* bit2 Intel DPTF thermal sensor status register, sensor 1 */
        FIELD F_SensorAct2:     1;	/* bit3 Intel DPTF thermal sensor status register, sensor 2 */
        FIELD F_SysScreen:      1;	/* bit4 0: backlight OFF  1: backlight ON notify EC CS or not */
        FIELD reserved5:        4;	/* bit5-bit7 */
    } bit;
}U_HP_WMI0;
#define uHP_WMI0			    (*((U_HP_WMI0 *)(OEMRAM3+0xAA)))
#define u8HP_WMI0 				ECMEM_U8(OEMRAM3+0xAA)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define	u8BAT1_Info_Cmd 		ECMEM_U8(OEMRAM3+0xAB)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _KBTPD_Misc2
{
    UINT8 byte;
    struct
    {
        FIELD F_TPDSendOK:      1;	/* bit0 TP Disable(Pin / Disable Scan code) Send OK */
        FIELD reserved:         1;	/* bit1 */
        FIELD F_KBDisableByUnKnowAngle:   1;	/* bit2 */
        FIELD reserved3:         5;	/* bit3-bit7 */
    } bit;
}U_KBTPD_Misc2;
#define uKBTPD_Misc2			(*((U_KBTPD_Misc2 *)(OEMRAM3+0xAC)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8Smart_Adpater_Status  ECMEM_U8(OEMRAM3+0xAD)
#define u8BIOS_KBLed_Timeout 	ECMEM_U8(OEMRAM3+0xAE)

#define u8GPU_TYPE              ECMEM_U8(OEMRAM3+0xAF)	/* VGA type */
#define F_VGA_UMA				0x00	/* for UMA type */
#define F_VGA_nVidia			0x20	/* GPU type is NVIDIA N16S-GT(25W) */
#define F_VGA_AMD     			0x10	/* AMD Meso XT S3 (25W) */

#define u16Fan1_RPM             ECMEM_U16(OEMRAM3+0xB0)
#define u16Fan2_RPM             ECMEM_U16(OEMRAM3+0xB2)
//#define CPU_Speed_Info 		ECMEM_U8(OEMRAM3+0xB4)  /* write by BIOS */
#define u8BAT1_SN_L 		    ECMEM_U8(OEMRAM3+0xB5)  /* battery serial number low byte */
#define u8BAT1_SN_H 			ECMEM_U8(OEMRAM3+0xB6)  /* battery serial numner high byte */
#define u8GPU_Temp 				ECMEM_U8(OEMRAM3+0xB7)
#define u8PL_Step 				ECMEM_U8(OEMRAM3+0xBA)
#define u8PL_Max_Step 			ECMEM_U8(OEMRAM3+0xBB)  /* ir is relied on individual project requirements */
#define u8KB_Id 				ECMEM_U8(OEMRAM3+0xC0)  /* Keyboard BIOS ID */
#define u8PL_Min_Step 			ECMEM_U8(OEMRAM3+0xC1)
#define u8Thermistor1_Dbg_Temp 	ECMEM_U8(OEMRAM3+0xC3)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _KBTPD_Misc
{
    UINT8 byte;
    struct
    {
        FIELD F_KBDisableByLid:     1;	/* bit0 1: for Lid close, then EC disable KB. */
        FIELD F_KBDisableBySensor:  1;	/* bit1 1: for EC get Sensor fusion notify EC. */
        FIELD reserved:             2;	/* bit2-bit3 */
        FIELD F_TPDisable:          1;	/* bit4 1: for Lid_EC close then disable TP. */
        FIELD reserved4:            4;	/* bit5-bit7 */
    } bit;
}U_KBTPD_Misc;
#define uKBTPD_Misc			    (*((U_KBTPD_Misc *)(OEMRAM3+0xC6)))
//#define KBTPMISC 				ECMEM_U8(OEMRAM3+0xC6)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _bFactory_LED_Flag
{
    UINT8 byte;                         /* For common factory testing */
    struct
    {
        FIELD F_Factory_PWRLED:     1;	/* bit0 1 : power led in factory mode */
        FIELD F_Factory_ACLED:      1;	/* bit1 1 : ac led in factory mode */
        FIELD F_Factory_CHGLED:     1;	/* bit2 1 : charger led in factory mode */
        FIELD F_Factory_CAPSLED:    1;	/* bit3 1 : caps lock led in factory mode */
        FIELD F_Factory_KBLED:      1;	/* bit4 1 : keyboard backlight led in factory mode */
        FIELD reserved4:            2;	/* bit5-bit6 */
        FIELD F_LED_Factory_En:     1;  /* bit7 1 : enter factory led mode */
    } bit;
}U_bFactory_LED_Flag;
#define uFactory_LED_Flag		(*((U_bFactory_LED_Flag *)(OEMRAM3+0xC7)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
/* Reserve for individual project factrory testing */
#define u8Factory_LED_Flag1 	ECMEM_U8(OEMRAM3+0xC8)
#define u8TPD_Vendor			ECMEM_U8(OEMRAM3+0xC9)
#define u8Host_CS_Flag 			ECMEM_U8(OEMRAM3+0xCA)
#define u8Internal_CS_Flag 		ECMEM_U8(OEMRAM3+0xCB)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _xEC_CSWakeSource
{
    UINT16 word;
    struct
    {
        /* Tablet Win Btn */
        FIELD Reserved:		        1;	/* bit0  */
        FIELD F_EvtACChg:  		    1; 	/* bit1  */
        FIELD F_EvtBatFul:	        1;	/* bit2  */
        FIELD F_EvtAnyKey: 	        1; 	/* bit3  */
        FIELD F_EvtLidChg:		    1;	/* bit4  */
        FIELD F_EvtLpcCmd: 		    1;	/* bit5  */
        FIELD F_EvtPwrBtn:		    1;	/* bit6  */
        FIELD F_EvtWinBtn:		    1;	/* bit7  */
        FIELD F_EvtTp:		        1;	/* bit8  */
        FIELD F_EvtVolUp:  		    1; 	/* bit9  1: Tablet VolUp Btn */
        FIELD F_EvtVolDn:	        1;	/* bitA  1: Tablet VolDn Btn */
        FIELD F_EvtDisableKB:       1; 	/* bitB  1: wakeup from Disable KB pin */
        FIELD F_EvtPD1Chg:		    1;	/* bitC  */
        FIELD F_EvtPD2Chg: 		    1;	/* bitD  */
        FIELD F_EvtAbnormal:		1;	/* bitE  */
        FIELD F_EvtExtTmr:		    1;	/* bitF  */
    } bit;
}U_xEC_CSWakeSource;
#define uEC_CS_Wake_Source	    (*((U_xEC_CSWakeSource *)(OEMRAM3+0xCC)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define	u8CS_Absent_Status		ECMEM_U8(OEMRAM3+0xCE)
#define u8Sys_Usb_Mode			ECMEM_U8(OEMRAM3+0xCF)
#define u8BAT1_RSOC_L 			ECMEM_U8(OEMRAM3+0xD0)
#define u8BAT1_RSOC_H 			ECMEM_U8(OEMRAM3+0xD1)
#define u8ThmSensor1_PSV_Trip1	ECMEM_U8(OEMRAM3+0xD2) 	/* Thermal Sensor PSV trip point for CPU thermal sensor */
#define u8ThmSensor2_PSV_Trip1	ECMEM_U8(OEMRAM3+0xD3) 	/* Thermal Sensor PSV trip point for Charger thermal sensor */

#define u16PsTime_Data			ECMEM_U16(OEMRAM3+0xD4)	/* PickShift Data */
#define u8WMI_BSM_Status	    ECMEM_U8(OEMRAM3+0xD7)	/* It is read by BIOS self */
//(bit 0-3 for Primary battery)
//00h = Ship mode
//01h = Storage mode
//02h = Lid power up storage mode
//(bit 4-7 for Secondary battery)
//10h = Ship mode
//20h = Storage mode
//30h = Lid power up storage mode
#define u8BAT1_HP_RSOC_L 		ECMEM_U8(OEMRAM3+0xD8)  /* for SM-Bus Spec */
#define u8BAT1_HP_RSOC_H 		ECMEM_U8(OEMRAM3+0xD9)  /* for SM-Bus Spec */
#define u8PsTime_DataIndex 	    ECMEM_U8(OEMRAM3+0xDA)  /* PeakShift Index */

/* Power Sources which are able to Wakeup system */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _EC_PSW
{
    UINT8 byte;
    struct
    {
        FIELD F_EC_AnyKeyWU:		1;	/* bit0 1: enable 0: disable */
        FIELD F_EC_TPDWU:  		    1; 	/* bit1 1: enable 0: disable */
#if (HP_TWO_RTC_TIMER)
        FIELD F_EC_RtcWU_ACOnly:	1;	/* bit2 1: enable 0: disable */
#else
        FIELD F_EC_BattLoWU:	    1;	/* bit2 1: enable 0: disable */
#endif
        FIELD F_EC_LanWU: 	        1; 	/* bit3 1: enable 0: disable */
        FIELD F_EC_RtcWU:		    1;	/* bit4 1: enable 0: disable */
        FIELD F_EC_BTWU	:  		    1;	/* bit5 1: enable 0: disable */
        FIELD F_EC_AutoMation:		1;	/* bit6 1: enable 0: disable for auto mation protocol */
        FIELD F_EC_IntelDBG:		1;	/* bit7  */
    } bit;
}U_EC_PSW;
#define uEC_Power_State_Wake	    (*((U_EC_PSW *)(OEMRAM3+0xDB)))     /* _EC_PSW */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8ThmSensor1_PSV_Trip0  ECMEM_U8(OEMRAM3+0xDC) 	/* Thermal Sensor PSV trip point for CPU thermal sensor */
#define u8ThmSensor2_PSV_Trip0  ECMEM_U8(OEMRAM3+0xDD) 	/* Thermal Sensor PSV trip point for Charger thermal sensor */
#define u8GPU_Dx_State 			ECMEM_U8(OEMRAM3+0xDE)
#define u8GPU_BIOS_Dx_State 	ECMEM_U8(OEMRAM3+0xDF)
#define u16Sys_Delay_Time 		ECMEM_U16(OEMRAM3+0xE0)
#define u8Brightness 			ECMEM_U8(OEMRAM3+0xE2)	/* brightness */
#define u8Brightness_Adj 		ECMEM_U8(OEMRAM3+0xE3)	/* brightness adjust buffer */
#define u8GPU_BIOS_PwrStep 	    ECMEM_U8(OEMRAM3+0xE4)
#define u8BIOS_Cmd 				ECMEM_U8(OEMRAM3+0xE5)
#define u8ReCharger_Time 		ECMEM_U8(OEMRAM3+0xE6)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _SysWakeSource
{
    UINT8 byte;
    struct
    {
        FIELD F_LID_Wake:		1;	/* bit0 system wake up source is LID event! */
        FIELD F_PWBTN_Wake:  	1; 	/* bit1 system wake up source is Power button event! */
        FIELD F_TP_Wake:	    1;	/* bit2 system wake up source is touchpad  event! */
        FIELD F_KBD_Wake: 	    1; 	/* bit3 system wake up source is keyboard event! */
        FIELD F_WLAN_Wake:		1;	/* bit4 system wake up source is Wlan event! */
        FIELD F_AC_Wake:  		1;	/* bit5 system wake up source is AC event! */
        FIELD F_Bat_Wake:		1;	/* bit6 system wake up source is Battery event! */
        FIELD reserved:		    1;	/* bit7  */
    } bit;
}U_SysWakeSource;
#define uSys_Wake_Source	    (*((U_SysWakeSource *)(OEMRAM3+0xE7)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8CrisisKey_Status 		ECMEM_U8(OEMRAM3+0xE8) 	/* Crisis support in matrix */
#define u8Report_Value 			ECMEM_U8(OEMRAM3+0xE9) 	/* automation protocol */

#if (CATERR_DETECTION)
#define u8CatErr_Assert 		ECMEM_U8(OEMRAM3+0xEA)
#else
//#define   u8OS_SKU 			ECMEM_U8(OEMRAM3+0xEA)
#endif /*(CATERR_DETECTION)*/

#define u8Speaker_Id 			ECMEM_U8(OEMRAM3+0xEB)
#define u8Suitable_Adapter_Id	ECMEM_U8(OEMRAM3+0xEC)
#define u8Bat_Ocp_Peak 			ECMEM_U8(OEMRAM3+0xED)
#define u8WDT_100ms 			ECMEM_U8(OEMRAM3+0xEE)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _DeviceFlag
{
    UINT8 byte;
    struct
    {
        FIELD F_AutoBrightness:		1;	/* bit0 1: auto switch brightness */
        FIELD F_BrightnessDnCnt:  	1; 	/* bit1 1: decrease brightness count */
        FIELD F_WWAN_Status:	    1;	/* bit2 1: Record WWAN power */
        FIELD F_BIOS_enWWAN: 	    1; 	/* bit3 1: Sync with BIOS command */
        FIELD F_ResumeFromS3:		1;	/* bit4 1: Resume from S3 for fan self test */
        FIELD F_WLAN_Status	:  		1;	/* bit5 1: Record WLAN power */
        FIELD F_BIOS_enWLAN:		1;	/* bit6 1: Sync with BIOS command */
        FIELD F_TmlPorcessHot:		1;	/* bit7 1: Notify thermal process hot to BIOS to do S4 */
    } bit;
}U_DeviceFlag;
#define uDevice_Flag		    (*((U_DeviceFlag *)(OEMRAM3+0xF0)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8Bat_Low_Time 			ECMEM_U8(OEMRAM3+0xF1) 	/* battery low delay */

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _DeviceFlag1
{
    UINT8 byte;
    struct
    {
        FIELD reserved:		        2;	/* bit0-bit1 */
        FIELD F_BIOS_UpdMeFw:  	    1; 	/* bit2 1: BIOS Update ME FW */
        FIELD F_UpdMeFwSta:	        1;	/* bit3 1: BIOS Update ME FW Sta */
        FIELD reserved4: 	        1; 	/* bit4 */
        FIELD F_BIOS_WWAN_LED:		1;	/* bit5 1: WWAN Signal Enable */
        FIELD F_Thermister_PL1:		1;	/* bit6 1: thermister temperature over dynamic PL1 point */
        FIELD F_HDMI_Plug_IN:		1;	/* bit7 */
    } bit;
}U_DeviceFlag1;
#define uDevice_Flag1		    (*((U_DeviceFlag1 *)(OEMRAM3+0xF2)))
#define u8Device_Flag1 			ECMEM_U8(OEMRAM3+0xF2)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8Fan1_Pwm_Diag 		ECMEM_U8(OEMRAM3+0xF4)// (ECRAM+0xF4) Fan PWM control buffer Diagnostic mode
#define u8Fan2_Pwm_Diag 		ECMEM_U8(OEMRAM3+0xF5)// (ECRAM+0xF5) Fan2 PWM control buffer Diagnostic mode

#if (HP_BLT_SUPPORT)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _BatAlertMsg
{
    UINT8 byte;
    struct
    {
        FIELD F_BatMSG_601: 	1;	/* bit0 */
        FIELD reserved:  	    3; 	/* bit2-bit3 */
        FIELD F_BatMSG_607:  	1;	/* bit4 */
        FIELD reserved5:		3;	/* bit5-bit7 */
    } bit;
}U_BatAlertMsg;
#define uBAT1_AlertMsg		    (*((U_BatAlertMsg *)(OEMRAM3+0xF6)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
#endif /* (HP_BLT_SUPPORT) */

#if (HP_TWO_STEPS_RESET_TIMER)
#define u8PwrBtn_ReleaseTimer	ECMEM_U8(OEMRAM3+0xF7)
#define PWR_BTN_RELEASE_TIME	50		/* timebase: 10ms */

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _HP_TWO_STEPS_RESET_TIMER_FLAG
{
    UINT8 byte;
    struct
    {
        FIELD FIRST_RESET_TIMER_SET: 		1;	/* bit0 */
        FIELD FIRST_RESET_TIMER_SET_DONE:  	1; 	/* bit1 */
        FIELD SECOND_RESET_TIMER_SET:  		1;	/* bit2 */
        FIELD SECOND_RESET_TIMER_SET_DONE: 	1; 	/* bit3 */
        FIELD reserved:		                4;	/* bit4 - bit7 */
    } bit;
}U_HP_TWO_STEPS_RESET_TIMER_FLAG;
#define uHP_2nd_Reset_Time_Flag		(*((U_HP_TWO_STEPS_RESET_TIMER_FLAG *)(OEMRAM3+0xF8)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define HP_TWO_STEPS_RESET_TIMER_BRAM_ADDR	54
#define DEFAULT_RESET_WDT_TIME				0x07	// set WDT 1 reset counter as 11-second
#define SECOND_SEGMENT_RESET_WDT_TIME		0x02	// set WDT 1 reset counter as 6-second
#define BRAM_SET_SIGNATURE					0x55
#define BRAM_CLR_SIGNATURE					0x00
#endif /* (HP_TWO_STEPS_RESET_TIMER) */

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Bios_Option_Mode
{
    UINT8 byte;
    struct
    {
        FIELD F_BiosFactoryMode: 	1;	/* bit0 1:BIOS factory mode maintain by BIOS */
        FIELD reserved:  	        1; 	/* bit1 */
        FIELD F_BIOSRecoveryMode:  	1;	/* bit2 1:BIOS recovery mode */
        FIELD F_BIOSPwrEscMode:		1;	/* bit3 1:Power+ESC to enter Startup Menu mode */
        FIELD F_Win_V_BIOS: 	    1;	/* bit4 1:notify BIOS preess Win+V to cleas BIOS variable */
        FIELD F_BIOS_Debug:  	    1; 	/* bit5 1:when press Ctrl+F10 then set this flag to notify BIOS enter advance mode!! */
        FIELD F_BIOSFanFullOn:  	1;	/* bit6 1:Y0D thermal Fan full on mode */
        FIELD F_BIOSThrmFAMode:		1;	/* bit7 1:Y0D thermal Factory mode */
    } bit;
}U_Bios_Option_Mode;
#define uBios_Option_Mode       (*((U_Bios_Option_Mode *)(OEMRAM3+0xF9)))
#define u8Bios_Option_Mode 		ECMEM_U8(OEMRAM3+0xF9)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

typedef struct _EC_FW_Ver
{
    UINT8 u8Data_Buf[6];        /* EC_Ver_Ram_Buf[6] */
}U_EC_FW_Ver;
#define uEC_FW_Ver              (*((U_EC_FW_Ver *)(OEMRAM3+0xFA)))
#define	EC_Ver_Ram_Buf			uEC_FW_Ver.u8Data_Buf

//*****************************************************************************
//-----------------------------------------------------------------------------
//  OEM RAM 4
//-----------------------------------------------------------------------------
//*****************************************************************************
#if (HP_NEW_ACIN_FLOW)
#define	u8Redetect_Adp_Id		ECMEM_U8(OEMRAM4+0x03)
#define	u16Barrel_detect_Time 	ECMEM_U16(OEMRAM4+0x04)
#endif

//#define u16ACIcon_Timer     		ECMEM_U16(OEMRAM4+0x06)
#define u8Adapter_Id        	ECMEM_U8(OEMRAM4+0x08)
#define u8AMD_Init_Index    	ECMEM_U8(OEMRAM4+0x09)
#define u8BAT_S3Wake_Cap      	ECMEM_U8(OEMRAM4+0x0A)
#define u8BAT_S3Wake_Time   	ECMEM_U8(OEMRAM4+0x0B)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _System_Status
{
    UINT8 byte;
    struct
    {
        FIELD F_SysTurboOff: 		1;	/* bit0 */
        FIELD F_KBBL_Support:  	    1; 	/* bit1 1 : backlit module, Low: non backlit module */
        FIELD F_AC_Prochot:  		1;	/* bit2 */
        FIELD F_HybridBoostOff: 	1; 	/* bit3 */
        FIELD F_ECRestPD:		    1;	/* bit4 */
        FIELD F_TBTUpdate:		    1;	/* bit5 1 : TBT update flag */
        FIELD F_GS_DebugLED:		1;	/* bit6 */
        FIELD F_GS_Stats_Flag:		1;	/* bit7 */
    } bit;
}U_System_Status;
#define uSystem_Status		    (*((U_System_Status *)(OEMRAM4+0x0C)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8Sys_Err_Led_Step   	ECMEM_U8(OEMRAM4+0x0D)
#define u8System_Temp      	ECMEM_U8(OEMRAM4+0x0E)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _MFP_MOde
{
    UINT8 byte;
    struct
    {
        FIELD F_FnKeyScanCode: 	1;	/* bit0 1: enable test 0: disable test */
        FIELD reserved:  	    7; 	/* bit1 1: */
    } bit;
}U_MFP_MOde;
#define uMFP_Mode		        (*((U_MFP_MOde *)(OEMRAM4+0x0F)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u16PwrLed_Flash_Time    ECMEM_U16(OEMRAM4+0x10)
#define u16BatLed_Flash_Time    ECMEM_U16(OEMRAM4+0x12)
#define u8LED_Task_Time       	ECMEM_U8(OEMRAM4+0x14)
//#define u8PLL_Frequency         ECMEM_U8(OEMRAM4+0x18)
//#define u8FMSSR_Init            ECMEM_U8(OEMRAM4+0x19)
//#define u8SFDP_Init             ECMEM_U8(OEMRAM4+0x1A)
//#define u8SPI_Read_Mode         ECMEM_U8(OEMRAM4+0x1B)
#define u16SYSI_Average			ECMEM_U16(OEMRAM4+0x20)
#define	u8YSI_Index			    ECMEM_U8(OEMRAM4+0x22)
#define	u8ShutDown_Cause1	   	ECMEM_U8(OEMRAM4+0x23)
#define u16SYSI_Debug			ECMEM_U16(OEMRAM4+0x24)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _GSensor_Status
{
    UINT8 byte;
    struct
    {
        FIELD F_GS_Support: 	    1;	/* bit0 1: Platform support G-sensor */
        FIELD F_GS_MotionSta: 	    1;	/* bit1 1: moving */
        FIELD F_CoolSenseSupport: 	1;	/* bit2 1: CoolSense 2.0 Supported */
        FIELD F_SysHotStaStatus: 	1;	/* bit3 1: System Hot Status (1= system hot) */
        FIELD F_GS_Ok: 	            1;	/* bit4 1: F_Poll_GSensor_Y average ok */
        FIELD reserved:  	        3; 	/* bit5-bit7 1: */
    } bit;
}U_GSensor_Status;
#define uGSensor_Status		    (*((U_GSensor_Status *)(OEMRAM4+0x25)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8Board_Id              ECMEM_U8(OEMRAM4+0x27)
#define u8TPD_Mode              ECMEM_U8(OEMRAM4+0x28)
#define F_TP_Enable       		0x00
#define F_TP_Disable      		0x01
//#define F_TP_AutoDisable  		0x02

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Device_Status
{
    UINT8 byte;
    struct
    {
        FIELD reserved0: 	    6;	/* bit0-bit5 */
        FIELD F_TP_ON_Check: 	1;	/* bit6 1:  */
        FIELD reserved7:  	    1; 	/* bit7 1: */
    } bit;
}U_Device_Status;
#define uDevice_Status		    (*((U_Device_Status *)(OEMRAM4+0x29)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8CPU_Temp_Last		    ECMEM_U8(OEMRAM4+0x2A)
#define u8thm_Skip_Time         ECMEM_U8(OEMRAM4+0x2B)
#define	u8ShutDown_Cause        ECMEM_U8(OEMRAM4+0x2C)
#define	bTemp1        			ECMEM_U8(OEMRAM4+0x2D)
#define	bTemp2        			ECMEM_U8(OEMRAM4+0x2E)

#define u8IR_Dbg_Temp  			ECMEM_U8(OEMRAM4+0x2F)
#define wTemp1                	ECMEM_U16(OEMRAM4+0x30)
#define u8PS_Week               ECMEM_U8(OEMRAM4+0x32)
#define u8PS_Day                ECMEM_U8(OEMRAM4+0x33)

#if (BAT_CSP_SUPPORT)           /* Cell Swelling Prevention */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _BAT1_CSP_STA
{
    UINT8 byte;
    struct
    {
        FIELD reserved0: 	            7;	/* bit0-bit6 */
        FIELD F_BCU_BAT_CSP_ACTIVED:    1; 	/* bit7 1: Active   0: not Active */
    } bit;
}U_BAT1_CSP_STA;                /* for BIOS get battery CSP status */
#define uBAT1_CSP_STA	        (*((U_BAT1_CSP_STA *)(OEMRAM4+0x34)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
#endif


#define	u8GPU_Offset_Temp		ECMEM_U8(OEMRAM4+0x38)
#define u16GPU_OTP_S5_Time      ECMEM_U16(OEMRAM4+0x3A)
//#define u16T1ms_Delay_Time	ECMEM_U16(OEMRAM4+0x3C)
#define	u8Throttle_On_Time		ECMEM_U8(OEMRAM4+0x3F)
#define u8BSHP_Control_Hotkey 	ECMEM_U8(OEMRAM4+0x40)
#define	u8Charge_Proc_Step		ECMEM_U8(OEMRAM4+0x42)

#if (BAT_CSP_SUPPORT)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _BAT1_CSP_Status_L
{
    UINT8 byte;
    struct
    {
        FIELD F_bat_csp_enable:         1;  /* bit0*/
        FIELD reserved0: 	            5;	/* bit1-bit5 */
        FIELD F_bat_csp_actived:        1; 	/* bit6 1: Active   0: not Active */
        FIELD reserved7: 	            1;	/* bit7 */
    } bit;
}U_BAT1_CSP_Status_L;
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
#define uBAT1_CSP_Status_L      (*((U_BAT1_CSP_Status_L *)(OEMRAM4+0x43)))
#define	u8BAT1_CSP_Status_L		ECMEM_U8(OEMRAM4+0x43)
#define	u8BAT1_CSP_Status_H		ECMEM_U8(OEMRAM4+0x44)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _BatCSP_MISC
{
    UINT8 byte;
    struct
    {
        FIELD F_GET_CSP_EXT_INFO_EN:    1;	/* bit0 1 : */
        FIELD F_GET_CSP_EXT_INFO_DONE: 	1;	/* bit1 1 : */
        FIELD reserved:                 6;	/* bit[7:2] 1 : */
    } bit;
}U_BatCSP_MISC;
#define uBAT1_CSP_Misc			(*((U_BatCSP_MISC *)(OEMRAM4+0x45)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Bat_CSP_Debug
{
    UINT8 byte;
    struct
    {
        FIELD F_SET_CSP_ENABLE_FAIL:    1;	/* bit0 1 : */
        FIELD F_SET_CSP_DISABLE_FAIL:  	1;	/* bit1 1 : */
        FIELD F_GET_CSP_STATUS_FAIL:  	1;	/* bit2 1 : */
        FIELD F_SET_CSP_EXT_INFO_FAIL: 	1; 	/* bit3 1 : */
        FIELD F_GET_CSP_EXT_INFO_FAIL:  1;	/* bit4 1 : */
        FIELD reserved:                 3;	/* bit[7:5] 1 : */
    } bit;
}U_Bat_CSP_Debug;
#define uBAT1_CSP_Debug			(*((U_Bat_CSP_Debug *)(OEMRAM4+0x46)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define	u8BAT1_CSP_DataStatus	ECMEM_U8(OEMRAM4+0x47)
#define READ_CSP_DATA_IDLE		0x00
#define READ_CSP_DATA_RUNNING	0xA1
#define READ_CSP_DATA_DONE		0xA5
#define READ_CSP_DATA_FAIL		0xAE
#endif

#define	u8Adapter_Id_Last		ECMEM_U8(OEMRAM4+0x49) 	/* add de-bounce time 2.5 second */
#define	u8ACIn_Delay			ECMEM_U8(OEMRAM4+0x4A)	/* add de-bounce time 2.5 second */
#define u16BAT1_Curr_Value 	    ECMEM_U16(OEMRAM4+0x4C)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _HP_Sys_Flag
{
    UINT8 byte;
    struct
    {
        FIELD F_FullyCharged: 	1;	/* bit0 1: false RSOC stop charge//swelling issue */
        FIELD reserved: 	    4;	/* bit1-bit4 */
        FIELD F_SysVeryHot1:    1; 	/* bit5 1: Set CPU LFM */
        FIELD F_SysVeryHot2:    1; 	/* bit6 1: Platform enter S4 */
        FIELD F_Dim_Recover:    1; 	/* bit7 */
    } bit;
}U_HP_Sys_Flag;
#define uHP_Sys_Flag		    (*((U_HP_Sys_Flag *)(OEMRAM4+0x4F)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u16Charge_Time			ECMEM_U16(OEMRAM4+0x50)
#define u16BAT1_OVP			    ECMEM_U16(OEMRAM4+0x52)
#define u16PreCharge_Threshold	ECMEM_U16(OEMRAM4+0x54)
#define	u8BAT1_OVP_Time		    ECMEM_U8(OEMRAM4+0x56)
#define	u8BAT1_Full_Time		ECMEM_U8(OEMRAM4+0x57)
#define u16BAT1_UVP			    ECMEM_U16(OEMRAM4+0x58)
/*
 * The u8BAT1_Id_Task_Flag value
 * 0xFF : Start ID Polling
 * 0xEE : Read battery ID error
 * 0xDD : Read battery ID pass and complete
 */
#define	u8BAT1_Id_Task_Flag		ECMEM_U8(OEMRAM4+0x5A)

#define	u8BAT1_OTP_Time		    ECMEM_U8(OEMRAM4+0x5B)
//#define	Bat1_MaxErr			ECMEM_U16(OEMRAM4+0x5C)
#define u8Hotkey_Delay_Time 	ECMEM_U8(OEMRAM4+0x5E)
#define	u8BAT1_OTP_Off_Time	    ECMEM_U8(OEMRAM4+0x5F)
#define	u8BAT1_OTP_S5_Time	    ECMEM_U8(OEMRAM4+0x60)
//#define	wBatDC				ECMEM_U16(OEMRAM4+0x62)
//#define SysThermalErrCnt		ECMEM_U8(OEMRAM4+0x63)
#define	u16BAT1_OTP				ECMEM_U16(OEMRAM4+0x64)
#define	u16BAT1_Chg_Curr		ECMEM_U16(OEMRAM4+0x66)
#define	u16BAT1_Chg_Volt		ECMEM_U16(OEMRAM4+0x68)
#define	u16BAT1_Current		    ECMEM_U16(OEMRAM4+0x6A)
#define	u16BAT1_Voltage		    ECMEM_U16(OEMRAM4+0x6C)
#define	u16BAT1_Temp		    ECMEM_U16(OEMRAM4+0x6E)
//#define	u8BSHP_Debug 	        ECMEM_U8(OEMRAM4+0x70)

#if (HP_BLTE_BEHAVIOR)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _uBAT1_Misc5
{
    UINT8 byte;
    struct
    {
        FIELD F_BAT_LowTempEnv: 1;	/* bit0 1: Battery Low Temperature environment behaviors */
        FIELD reserved: 	    7;	/* bit1-bit4 */
    } bit;
}U_uBAT1_Misc5;
#define uBAT1_Misc5		        (*((U_uBAT1_Misc5 *)(OEMRAM4+0x72)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
#endif


#define	u8BAT1_Fail_Count       ECMEM_U8(OEMRAM4+0x73)
//#define u8BAT1_Fail_Cause     ECMEM_U8(OEMRAM4+0x74)
#define	u8Mfg_RSOC				ECMEM_U8(OEMRAM4+0x75)
#define	u8Mfg_Charge_Flow		ECMEM_U8(OEMRAM4+0x76)
//#define u8Panel_Debug_PWM	    ECMEM_U8(OEMRAM4+0x77)
//#define u32Panel_PWM         	ECMEM_U32(OEMRAM4+0x78)
#define u16BAT1_Status          ECMEM_U16(OEMRAM4+0x7C)
#define	u16Thm_Lid_Prochot_S5_Time	ECMEM_U16(OEMRAM4+0x7E)

typedef struct _SYS_AVG_I
{
	UINT16   u16Data_Buf[16];   /* u16SYSI_Avg_Buf[16] : 16 words */
} U_SYS_AVG_I;
#define uSYSI_Avg               (*((U_SYS_AVG_I *)(OEMRAM4+0x80)))
#define	u16SYSI_Avg_Buf			uSYSI_Avg.u16Data_Buf

#define	u8BAT1_UVP_Time		    ECMEM_U8(OEMRAM4+0xA0)
#define u8DC_Prochot_Time       ECMEM_U8(OEMRAM4+0xA0)
//#define u16PwrLED_Time          ECMEM_U16(OEMRAM4+0xA2)

#if (HP_BAT_SAFETY_SUPPORT)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _BAT_Safty_Status
{
    UINT8 byte;
    struct
    {
        FIELD F_SafyChgLock:        1;	/* bit0 */
        FIELD reserved: 	        6;	/* bit1-bit6 */
        FIELD F_SaftChgLockatFirst: 1;	/* bit7 */
    } bit;
}U_BAT_Safty_Status;
#define uBAT1_Safty_Status		(*((U_BAT_Safty_Status *)(OEMRAM4+0xA4)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
#endif

#if (HP_BAT_CARE_SUPPORT)
#define	u8RSOC_Chg_High_Limit	ECMEM_U8(OEMRAM4+0xA5)	/* swelling issue */
#define	u8RSOC_Chg_Low_Limit	ECMEM_U8(OEMRAM4+0xA6)	/* swelling issue */
#endif

#define u8Fan1_Tbl_Max          ECMEM_U8(OEMRAM4+0xA7)
#define u8Fan2_Tbl_Max          ECMEM_U8(OEMRAM4+0xA8)
#define	u8GPU_OTP_S4_Time		ECMEM_U8(OEMRAM4+0xA9)
#define u16DisPwrBtn_Time       ECMEM_U16(OEMRAM4+0xAA)
//#define u16Travel_Bag_Hot_Time  ECMEM_U16(OEMRAM4+0xAC)	/* blinking CapsLED during EC in idle */
#define u16CPU_Hot_Time	   	    ECMEM_U16(OEMRAM4+0xAE)
#define u16BAT1_RmCap			ECMEM_U16(OEMRAM4+0xB0)
#define u16Sys_Hot_Time		    ECMEM_U16(OEMRAM4+0xB8)
#define u16Cell_Max_Volt		ECMEM_U16(OEMRAM4+0xBA)

#if 0
typedef volatile union _GPU_Proc_Status
{
    UINT8 byte;
    struct
    {
        FIELD F_CPU2Hot_G:      1;	/* bit0 1: CPU too Hot         0: CPU not too hot */
        FIELD F_Gpu2Hot_G:      1;	/* bit1 1: GPU too Hot         0: GPU not too hot */
        FIELD F_AC2OCP_G:       1;	/* bit2 1: GPU too Hot         0: GPU not too hot */
        FIELD F_DC2OCP_G:       1;	/* bit3 1: GPU too Hot         0: GPU not too hot */
        FIELD F_Batt2OTP_G:     1;	/* bit4 1: GPU too Hot         0: GPU not too hot */
        FIELD reserved: 	    2;	/* bit5-bit6 */
        FIELD F_GpuProHot_En:   1;	/* bit7 1: Enable GPU prohot   0: Disable GPU prohot */
    } bit;
}U_GPU_Proc_Status;
#define uGPU_Prochot_Status	    (*((U_GPU_Proc_Status *)(OEMRAM4+0xBC)))
#endif

//#define u8HotS4_Dbg			ECMEM_U8(OEMRAM4+0xBD)
#define	u8UART_Chg_Delay_Time  	ECMEM_U8(OEMRAM4+0xBE)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Thermal_Flag
{
    UINT8 byte;
    struct
    {
        FIELD ThermalInitOK:            1;	/* bit0 1:IR init OK */
        FIELD ReadCPUError:        		1;	/* bit1 */
        FIELD ThrmPassiveModeBK:        1;	/* bit2 */
        FIELD DaulCoreThermalSensor:    1;	/* bit3 */
        FIELD reserved: 	            1;	/* bit4 */
        FIELD ThermStopService:         1;	/* bit5 */
        FIELD reserved7: 	            2;	/* bit6-bit7 */
    } bit;
}U_Thermal_Flag;
#define uThermal_Flag		    (*((U_Thermal_Flag *)(OEMRAM4+0xBF)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

typedef struct _EVT_DEB_Data
{
    UINT8 u8EVT_PSW;            /* 0x4C0 : Power Button */
    UINT8 u8EVT_ADP;            /* 0x4C1 : AC Power Source */
    UINT8 u8EVT_BAT1;           /* 0x4C2 : Battery 1*/
    UINT8 u8EVT_GSensor;        /* 0x4C3 : G-Sensor */
    UINT8 u8EVT_Lid;            /* 0x4C4 : Lid Switch */
    UINT8 u8EVT_BAR;            /* 0x4C5 : Barrel */
    UINT8 u8EVT_Task6;          /* 0x4C6 : None */
    UINT8 u8EVT_CHGOK;          /* 0x4C7 : Charger ACOK */
    UINT8 u8EVT_RFD;            /* 0x4C8 : WiFi Devices */
    UINT8 u8EVT_HDMI;           /* 0x4C9 : HDMI Display */
    UINT8 u8EVT_Res1;           /* 0x4CA : */
    UINT8 u8EVT_Res2;           /* 0x4CB : */
    UINT8 u8EVT_PDIRQ;          /* 0x4CC : TYPE-C PD IRQ */
    UINT8 u8EVT_BSM_LED;        /* 0x4CD : BAT BSM LED mode */
    UINT8 u8EVT_BSM_AC;         /* 0x4CE : AC debounce in BSM */
    UINT8 u8EVT_BSM_PSW;        /* 0x4CF : Power Button debonce in BSM */
}U_EVT_DEB_Data;
#define uEvt_Debounce           (*((U_EVT_DEB_Data *)(OEMRAM4+0xC0)))
#define	PSW_DEBOUNCE			uEvt_Debounce.u8EVT_PSW
#define	ADP_DEBOUNCE			uEvt_Debounce.u8EVT_ADP
#define	BAT1_DEBOUNCE			uEvt_Debounce.u8EVT_BAT1
#define	GS_DEBOUNCE				uEvt_Debounce.u8EVT_GSensor
#define EVT3_DEBOUNCE			uEvt_Debounce.u8EVT_GSensor
#define	LID_DEBOUNCE			uEvt_Debounce.u8EVT_Lid
#define	BAR_DEBOUNCE			uEvt_Debounce.u8EVT_BAR
#define	EVT6_DEBOUNCE			uEvt_Debounce.u8EVT_Task6
#define	ADPOK_DEBOUNCE			uEvt_Debounce.u8EVT_CHGOK
#define	RFD_DEBOUNE				uEvt_Debounce.u8EVT_RFD
#define	HDMI_DEBOUNCE			uEvt_Debounce.u8EVT_HDMI
#define	DEBOUNCE_CONT11			uEvt_Debounce.u8EVT_Res1
#define	DEBOUNCE_CONT12			uEvt_Debounce.u8EVT_Res2
#define	PD_IRQ_DEBOUNCE			uEvt_Debounce.u8EVT_PDIRQ
#define	BSM_LED_Mode	        uEvt_Debounce.u8EVT_BSM_LED
#define	BSM_AC_DEBOUNCE			uEvt_Debounce.u8EVT_BSM_AC
#define	BSM_PSW_DEBOUNCE		uEvt_Debounce.u8EVT_BSM_PSW

#define	u8BAT1_Id_Time    	    ECMEM_U8(OEMRAM4+0xD0)
#define	u8CPU_TjMax			    ECMEM_U8(OEMRAM4+0xD1)
#define	u8CPU_TjMax_Read_Time   ECMEM_U8(OEMRAM4+0xD2)
#define	u8SYSI_Avg_Debug        ECMEM_U8(OEMRAM4+0xD3)
#define u16Throttle_Off_Time    ECMEM_U16(OEMRAM4+0xD4)
#define u8SIT_Value 			ECMEM_U8(OEMRAM4+0xD7) 	/* for Automation protocol */
#define	u8Thmister_Hot_Time	    ECMEM_U8(OEMRAM4+0xD8)
#define	u8BatLow_LED_Time       ECMEM_U8(OEMRAM4+0xD9)
#define u16SBC_InCurr    	    ECMEM_U16(OEMRAM4+0xDA)
#define u8BAT1_Dead_Time    	ECMEM_U8(OEMRAM4+0xDC)
#define	u8KB_S3_On_Time			ECMEM_U8(OEMRAM4+0xDD)
#define	u8Prochot_Duty			ECMEM_U8(OEMRAM4+0xDE)
#define	u8CPU_Watt_Div			ECMEM_U8(OEMRAM4+0xDF)
#define	u8RTC_30Sec_H2R	       	ECMEM_U8(OEMRAM4+0xE0)
#define	u8RTC_30Sec_HR	       	ECMEM_U8(OEMRAM4+0xE1)
#define	u8RTC_30Sec_LR	        ECMEM_U8(OEMRAM4+0xE2)
#define u8RTC_TimeBase_Changed  ECMEM_U8(OEMRAM4+0xE3)

/* for TPC and TPT */
//#define u8CPU_Hot_Off_Time       ECMEM_U8(OEMRAM4+0xE4)
//#define u8BAT1_Curr                 ECMEM_U8(OEMRAM4+0xE5)
#define u8BAT_Data_Ready_Time   ECMEM_U8(OEMRAM4+0xEE)
#define	u8Thm_Lid_Prochot_On	ECMEM_U8(OEMRAM4+0xF0)
#define u8Thm_Lid_Prochot_Off  	ECMEM_U8(OEMRAM4+0xF1)
#define u16Thm_Lid_Prochot_S4_Time 	ECMEM_U16(OEMRAM4+0xF2)
#define u8BAT1_Id_Data_Index    ECMEM_U8(OEMRAM4+0xF4)
#define u8Thermal_Id            ECMEM_U8(OEMRAM4+0xF5)
#define u8Thermal_Tbl_Index     ECMEM_U8(OEMRAM4+0xF6)

#if (EC_QEVENT_DEBUG)
#define u8QEvent_Debug     		ECMEM_U8(OEMRAM4+0xF7)
#endif

#define u8Thermal_Pid      	    ECMEM_U8(OEMRAM4+0xF8)  /* Thermal IC Product ID */
#define u8Touchpad_Mode_Last    ECMEM_U8(OEMRAM4+0xF9)
#define	u8SBC_ReWrTimer	        ECMEM_U8(OEMRAM4+0xFA)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _EvtMgr_Status1
{
    UINT8 byte;
    struct
    {
        FIELD F_LPCReset:           1;	/* bit0 */
        FIELD F_HDMI_In:            1;	/* bit1 */
        FIELD F_wait_PSW_off:       1;	/* bit2 */
        FIELD F_Barrel_ACPin:       1;	/* bit3 */
        FIELD F_EC_SW_Mirror: 	    1;	/* bit4 */
        FIELD F_LID_QkDet:          1;	/* bit5 */
#if (HP_NEW_ACIN_FLOW)
        FIELD F_GetBarrel_ID: 	    1;	/* bit6 */
#else
        FIELD F_LID_Qevent: 	    1;	/* bit6 */
#endif
        FIELD reserved: 	        1;	/* bit7 */
    } bit;
}U_EvtMgr_Status1;
#define uEvtMgr_Status1		    (*((U_EvtMgr_Status1 *)(OEMRAM4+0xFB)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
#define u8EVT_Status1         	ECMEM_U8(OEMRAM4+0xFB)
#define B_LPCReset           	BIT0
#define B_HDMI_In            	BIT1
#define B_Wait_PSW_Off       	BIT2
#define B_Barrel_In       	    BIT3
#define B_EC_SW_Mirror       	BIT4
//#define B_LID_QkDet       	BIT5

#if (HP_NEW_ACIN_FLOW)
#define B_GetBarrel_ID			BIT6
#else
//#define B_LID_Qevent      	    BIT6
#endif

#define B_DummyFlag        		BIT7

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Disable_ME_Hotkey
{
    UINT8 byte;
    struct
    {
        FIELD F_DME_Hotkey1:    1;	/* bit0 1:IR init OK */
        FIELD F_DME_Hotkey2:    1;	/* bit1 */
        FIELD F_DME_Hotkey3:    1;	/* bit2 */
        FIELD reserved: 	    5;	/* bit3-bit7 */
    } bit;
}U_Disable_ME_Hotkey;
#define uDisable_ME_Hotkey      (*((U_Disable_ME_Hotkey *)(OEMRAM4+0xFC)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _BSOD_Hotkey
{
    UINT8 byte;
    struct
    {
        FIELD F_BSOD_Hotkey1:   1;	/* bit0 1:IR init OK */
        FIELD F_BSOD_Hotkey2:   1;	/* bit1 */
        FIELD F_BSOD_Hotkey3:   1;	/* bit2 */
        FIELD F_BSOD_Hotkey4:   1;	/* bit3 */
        FIELD reserved: 	    4;	/* bit4-bit7 */
    } bit;
}U_BSOD_Hotkey;
#define uBSOD_Hotkey            (*((U_BSOD_Hotkey *)(OEMRAM4+0xFD)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8BAT1_S3Wake_Delay_Time ECMEM_U8(OEMRAM4+0xFE)
#define	u8ROSC_Low				ECMEM_U8(OEMRAM4+0xFF)

//*****************************************************************************
//-----------------------------------------------------------------------------
//  OEM RAM 5
//-----------------------------------------------------------------------------
//*****************************************************************************
#define	u8CPUTbl_Fan1On_Step1   ECMEM_U8(OEMRAM5+0x00)
#define	u8CPUTbl_Fan1On_Step2   ECMEM_U8(OEMRAM5+0x01)
#define	u8CPUTbl_Fan1On_Step3   ECMEM_U8(OEMRAM5+0x02)
#define	u8CPUTbl_Fan1On_Step4  	ECMEM_U8(OEMRAM5+0x03)
#define	u8CPUTbl_Fan1On_Step5   ECMEM_U8(OEMRAM5+0x04)
#define	u8CPUTbl_Fan1On_Step6   ECMEM_U8(OEMRAM5+0x05)
#define	u8CPUTbl_Fan1On_Step7   ECMEM_U8(OEMRAM5+0x06)
#define	u8CPUTbl_Fan1On_Step8   ECMEM_U8(OEMRAM5+0x07)
#define	u8CPUTbl_Fan2On_Step1 	ECMEM_U8(OEMRAM5+0x08)
#define	u8CPUTbl_Fan2On_Step2 	ECMEM_U8(OEMRAM5+0x09)
#define	u8CPUTbl_Fan2On_Step3 	ECMEM_U8(OEMRAM5+0x0A)
#define	u8CPUTbl_Fan2On_Step4 	ECMEM_U8(OEMRAM5+0x0B)
#define	u8CPUTbl_Fan2On_Step5 	ECMEM_U8(OEMRAM5+0x0C)
#define	u8CPUTbl_Fan2On_Step6 	ECMEM_U8(OEMRAM5+0x0D)
#define	u8CPUTbl_Fan2On_Step7 	ECMEM_U8(OEMRAM5+0x0E)
#define	u8CPUTbl_Fan2On_Step8 	ECMEM_U8(OEMRAM5+0x0F)

#define	u8CPUTbl_Fan1Off_Step1  ECMEM_U8(OEMRAM5+0x10)
#define	u8CPUTbl_Fan1Off_Step2  ECMEM_U8(OEMRAM5+0x11)
#define	u8CPUTbl_Fan1Off_Step3  ECMEM_U8(OEMRAM5+0x12)
#define	u8CPUTbl_Fan1Off_Step4  ECMEM_U8(OEMRAM5+0x13)
#define	u8CPUTbl_Fan1Off_Step5  ECMEM_U8(OEMRAM5+0x14)
#define	u8CPUTbl_Fan1Off_Step6  ECMEM_U8(OEMRAM5+0x15)
#define	u8CPUTbl_Fan1Off_Step7  ECMEM_U8(OEMRAM5+0x16)
#define	u8CPUTbl_Fan1Off_Step8  ECMEM_U8(OEMRAM5+0x17)
#define	u8CPUTbl_Fan2Off_Step1 	ECMEM_U8(OEMRAM5+0x18)
#define	u8CPUTbl_Fan2Off_Step2 	ECMEM_U8(OEMRAM5+0x19)
#define	u8CPUTbl_Fan2Off_Step3 	ECMEM_U8(OEMRAM5+0x1A)
#define	u8CPUTbl_Fan2Off_Step4 	ECMEM_U8(OEMRAM5+0x1B)
#define	u8CPUTbl_Fan2Off_Step5	ECMEM_U8(OEMRAM5+0x1C)
#define	u8CPUTbl_Fan2Off_Step6 	ECMEM_U8(OEMRAM5+0x1D)
#define	u8CPUTbl_Fan2Off_Step7 	ECMEM_U8(OEMRAM5+0x1E)
#define	u8CPUTbl_Fan2Off_Step8	ECMEM_U8(OEMRAM5+0x1F)

#define	u8CPUTbl_Fan1RPM_Step1 	ECMEM_U8(OEMRAM5+0x20)
#define	u8CPUTbl_Fan1RPM_Step2 	ECMEM_U8(OEMRAM5+0x21)
#define	u8CPUTbl_Fan1RPM_Step3 	ECMEM_U8(OEMRAM5+0x22)
#define	u8CPUTbl_Fan1RPM_Step4 	ECMEM_U8(OEMRAM5+0x23)
#define	u8CPUTbl_Fan1RPM_Step5 	ECMEM_U8(OEMRAM5+0x24)
#define	u8CPUTbl_Fan1RPM_Step6 	ECMEM_U8(OEMRAM5+0x25)
#define	u8CPUTbl_Fan1RPM_Step7 	ECMEM_U8(OEMRAM5+0x26)
#define	u8CPUTbl_Fan1RPM_Step8 	ECMEM_U8(OEMRAM5+0x27)
#define	u8CPUTbl_Fan2RPM_Step1 	ECMEM_U8(OEMRAM5+0x28)
#define	u8CPUTbl_Fan2RPM_Step2 	ECMEM_U8(OEMRAM5+0x29)
#define	u8CPUTbl_Fan2RPM_Step3 	ECMEM_U8(OEMRAM5+0x2A)
#define	u8CPUTbl_Fan2RPM_Step4 	ECMEM_U8(OEMRAM5+0x2B)
#define	u8CPUTbl_Fan2RPM_Step5 	ECMEM_U8(OEMRAM5+0x2C)
#define	u8CPUTbl_Fan2RPM_Step6 	ECMEM_U8(OEMRAM5+0x2D)
#define	u8CPUTbl_Fan2RPM_Step7 	ECMEM_U8(OEMRAM5+0x2E)
#define	u8CPUTbl_Fan2RPM_Step8 	ECMEM_U8(OEMRAM5+0x2F)

#define	u8Fan1RPM_H 		    ECMEM_U8(OEMRAM5+0x30)
#define	u8Fan1RPM_L 		    ECMEM_U8(OEMRAM5+0x31)
#define	u8Fan2RPM_H				ECMEM_U8(OEMRAM5+0x32)
#define	u8Fan2RPM_L				ECMEM_U8(OEMRAM5+0x33)
#define	u8Fan1_CPUTbl_RPM		ECMEM_U8(OEMRAM5+0x34)
#define	u8Fan1_VGATbl_RPM		ECMEM_U8(OEMRAM5+0x35)
#define	u8Fan1_Level			ECMEM_U8(OEMRAM5+0x36)
#define	u8Fan2_Level			ECMEM_U8(OEMRAM5+0x37)
#define	u8CPU_Fan_Temp	        ECMEM_U8(OEMRAM5+0x38)
#define	u8GPU_Fan_Temp	        ECMEM_U8(OEMRAM5+0x39)
#define	u8CPU_Dbg_Temp	        ECMEM_U8(OEMRAM5+0x3A)	/* for ec monitor tool use adjust CPU temp */
#define	u8GPU_Dbg_Temp	        ECMEM_U8(OEMRAM5+0x3B)
//#define	u8Temperature3			ECMEM_U8(OEMRAM5+0x3C)	/* for ec monitor tool use adjust GPU temp */
#define	u8Fan_FullOn_Time		ECMEM_U8(OEMRAM5+0x3D)
#define	u8Thermistor2_Dbg_Temp	ECMEM_U8(OEMRAM5+0x3E)
#define	u8Fan1_Dbg_RPM			ECMEM_U8(OEMRAM5+0x3F)

typedef struct _PECI_Data
{
    UINT8 u8Read_Buf[16];       /* PECI_ReadBuffer[16] */
    UINT8 u8Write_Buf[16];      /* PECI_WriteBuffer[16] */
    UINT8 u8Byte_CRC;
    UINT8 u8byte_CC;
    UINT8 u8Addr_Buf[4];         /* PECI_PNPCFG_Addr[4] */
}U_PECI_Data;
#define uPECI_Data              (*((U_PECI_Data *)(OEMRAM5+0x40)))
#define PECI_ReadBuffer      	uPECI_Data.u8Read_Buf
#define PECI_WriteBuffer     	uPECI_Data.u8Write_Buf
#define PECI_Crc8               uPECI_Data.u8Byte_CRC
#define PECI_CompleteCode       uPECI_Data.u8byte_CC
#define PECI_PNPCFG_Addr   	    uPECI_Data.u8Addr_Buf

#define u16PECI_RDPL1           ECMEM_U16(OEMRAM5+0x66)
#define u8PECI_RDPL1_Tau        ECMEM_U8(OEMRAM5+0x68)
#define u16PECI_RDPL2           ECMEM_U16(OEMRAM5+0x6A)
#define u16PECI_WRPL2_Watt      ECMEM_U16(OEMRAM5+0x6C)
#define u16PECI_PL2Max          ECMEM_U16(OEMRAM5+0x6E)
#define u16PECI_PL1TDP          ECMEM_U16(OEMRAM5+0x70)
#define u8PECI_PowerUnit        ECMEM_U8(OEMRAM5+0x72)
#define u8PECI_EnergyUnit       ECMEM_U8(OEMRAM5+0x73)
#define u8PECI_TimeUnit         ECMEM_U8(OEMRAM5+0x74)
#define u8PECI_PL1Time          ECMEM_U8(OEMRAM5+0x77)
//#define u8PECI_Ctrl          	ECMEM_U8(OEMRAM5+0x78)
//#define B_SetPL2Request       BIT0

//#define u8PECI_AdaptorWatts   ECMEM_U8(OEMRAM5+0x79)
//#define u8PECI_SystemWatts    ECMEM_U8(OEMRAM5+0x7A)
#define u8PECI_Cal_EnergyTime   ECMEM_U8(OEMRAM5+0x7B)
#define u32PECI_Error_Count     ECMEM_U32(OEMRAM5+0x7C)

typedef struct _PECI_Stress
{
    UINT8 u8Data_Buf[32];       /* PECI_Stress_Buf[32] */
}U_PECI_Stress;
#define uPECI_Stress            (*((U_PECI_Stress *)(OEMRAM5+0x80)))
#define PECI_Stress_Buf		    uPECI_Stress.u8Data_Buf
#define F_PSB_REP_CYCLE0        0
#define F_PSB_REP_CYCLE1        1
#define F_PSB_REP_CYCLE2        2
#define F_PSB_REP_CYCLE3        3
#define F_PSB_REP_INTERVAL      4   /* 10ms timer base */
#define F_PSB_STOP_ON_ERROR     5
#define F_PSB_CLIENT_ADDR       6
#define F_PSB_WRITE_LEN         7
#define F_PSB_READ_LEN          8
#define F_PSB_CMD_SPEC_DATA     9
#define F_PSB_CmdCode           F_PSB_CMD_SPEC_DATA

#define u8PSB_Timer             ECMEM_U8(OEMRAM5+0xA0)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _PSB_CmdStatus
{
    UINT8 byte;
    struct
    {
        FIELD F_SrvPECIStress:  1;	/* bit0 1:IR init OK */
        FIELD reserved: 	    7;	/* bit4-bit7 */
    } bit;
}U_PSB_CmdStatus;
#define uPSB_Cmd_Status          (*((U_PSB_CmdStatus *)(OEMRAM5+0xA1)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u16PECI_Task_Time  	    ECMEM_U16(OEMRAM5+0xA2)
#define u32PSB_Repeat_Cycle   	ECMEM_U32(OEMRAM5+0xA4)
#define u8PSB_Rep_Interval_Time	ECMEM_U8(OEMRAM5+0xA8)
#define u8PSB_RDBuf_Index	    ECMEM_U8(OEMRAM5+0xA9)
#define u16Dynamic_Watts 		ECMEM_I16(OEMRAM5+0xAA)
#define u8PECI_Error_Time	    ECMEM_U8(OEMRAM5+0xAC)
#define u8PECI_Power_Step		ECMEM_U8(OEMRAM5+0xAD)

/* shutdown cause array */
typedef struct _Shutdown_Code
{
    UINT8 u8Data_Buf[8];        /* shutdown code array 0xB0-0xB7*/
}U_Shutdown_Code;
#define uShutdown_Code          (*((U_Shutdown_Code *)(OEMRAM5+0xB0)))
#define	ShutDnArray				uShutdown_Code.u8Data_Buf
#define ShutdownArraySize		8

/*
 *	For 90A & 90B
 */
#define u16Target_RPM1			ECMEM_U16(OEMRAM5+0xC0)
#define u16Target_RPM2			ECMEM_U16(OEMRAM5+0xC2)
#define u16Target_0P8_RPM1	    ECMEM_U16(OEMRAM5+0xC4) /* 80% of target rpm */
#define u16Target_0P8_RPM2	    ECMEM_U16(OEMRAM5+0xC6) /* 80% of target rpm */
#define u8Fan_Error_Time		ECMEM_U8(OEMRAM5+0xC8)
#define u8FanSpeed_Error_Time	ECMEM_U8(OEMRAM5+0xC9)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Fan_Quick_Start_Status
{
    UINT8 byte;
    struct
    {
        FIELD reserved: 	    7;	/* bit0-bit6 */
        FIELD F_Fan_QuickStart_Enable:   1;	/* bit7 */
    } bit;
}U_Fan_Quick_Start_Status;
#define u8Fan_QuickStart_Status (*((U_Fan_Quick_Start_Status *)(OEMRAM5+0xCA)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _Fan_Status
{
    UINT8 byte;
    struct
    {
        FIELD F_Fan1_Stall:                     1;	/* bit0 */
        FIELD F_Fan1_Not_Reach_Target_Speed:    1;	/* bit1 */
        FIELD reserved: 	                    2;	/* bit2-bit3 */
        FIELD F_Fan2_Stall:                     1;	/* bit4 */
        FIELD F_Fan2_Not_Reach_Target_Speed:    1;	/* bit5 */
        FIELD reserved6: 	                    2;	/* bit6-bit7 */
    } bit;
}U_Fan_Status;
#define uFan_Status             (*((U_Fan_Status *)(OEMRAM5+0xCB)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8Fan_LogLock			ECMEM_U8(OEMRAM5+0xCC)

/*
 * G-sensor control memory
 */
#ifdef HP_GSENSOR
// OEMRAM5 Offset 0xD0 ~ 0xDF   For OEM G-Sensor function
#define u8GS_OutX  				ECMEM_I8(OEMRAM5+0xD0)
#define u8GS_OutY  				ECMEM_I8(OEMRAM5+0xD1)
#define u8GS_OutZ  				ECMEM_I8(OEMRAM5+0xD2)
#define u8GS_Move1Dbc           ECMEM_U8(OEMRAM5+0xD3)
#define u8GS_Move2Dbc           ECMEM_U8(OEMRAM5+0xD4)
#define u8GS_OffsetIndex        ECMEM_U8(OEMRAM5+0xD5)
#define u8GS_Bx_Threshold       ECMEM_U8(OEMRAM5+0xD6)
#define u8GS_INT2_SRC           ECMEM_U8(OEMRAM5+0xD7)
#define u8GS_IntDbc             ECMEM_U8(OEMRAM5+0xD8)
#define u8GS_Mobile_Time        ECMEM_U8(OEMRAM5+0xD9)
#define u8GS_Mobile2Desktop_Time    ECMEM_U8(OEMRAM5+0xDA)
#define u8GS_ColBack2Norm_Time  ECMEM_U8(OEMRAM5+0xDB)
#define u8GS_QuiBack2Norm_Time  ECMEM_U8(OEMRAM5+0xDC)
#define u8GS_Col_PSV            ECMEM_U8(OEMRAM5+0xDD)
#define u8GS_Sys_PSV            ECMEM_U8(OEMRAM5+0xDE)
#define u8GS_10M_Avg_Temp       ECMEM_U8(OEMRAM5+0xDF)
#else
#define u8IR_Temp_Last	    	ECMEM_U8(OEMRAM5+0xD0)
#define u8BD_Temp_Last	   	 	ECMEM_U8(OEMRAM5+0xD1)
#define u8IR_Temp_Counter    	ECMEM_U8(OEMRAM5+0xD2)
#define u8BD_Temp_HiLimit    	ECMEM_U8(OEMRAM5+0xD3)
#define u8BD_Temp_LoLimit    	ECMEM_U8(OEMRAM5+0xD4)
#define u8IR_Sensor_W_Step      ECMEM_U8(OEMRAM5+0xD5)
#define u8RTK_PD_HiRes_Time	    ECMEM_U8(OEMRAM5+0xD6)
#define u8RTK_PD_HiRes_Status   ECMEM_U8(OEMRAM5+0xD7)
#define u8RTK_PD_HiRes_Cmd   	ECMEM_U8(OEMRAM5+0xD8)
#define u8RTK_PD_HiRes_Data   	ECMEM_U8(OEMRAM5+0xD9)
#endif

/*
 * 0xE0 ~ 0xEF   For OEM GPU thermal function
 */
#if (AMD_THERMAL_SUPPORT)
#define u16GPU_Process_Time     ECMEM_U16(OEMRAM5+0xE0)
#define u16GPU_HWPG_Fail_Time   ECMEM_U16(OEMRAM5+0xE2)

typedef struct _AMD_GPU_Data
{
    UINT8 u8Data_Buf[4];        /* GPU temperature average 0xE4-0xE7*/
}U_AMD_GPU_Data;
#define uAMD_GPU_Data           (*((U_AMD_GPU_Data *)(OEMRAM5+0xE4)))
#define AMD_GPU_Temp_Buf		uAMD_GPU_Data.u8Data_Buf
//#define u8Cooler_Offset			ECMEM_U8(OEMRAM5+0xE8)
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

/*
 * 0xF0 ~ 0xFF   For OEM G-Sensor function
*/
#ifdef HP_GSENSOR
#define GS_OutX_Buf				ECMEM_PI8(OEMRAM5+0xE8)	/*GS_OutX_Buf[10] : G-sensor data*/
//#define GS_CalX				ECMEM_I8(OEMRAM5+0xFA)
#define u8GS_Min_X				ECMEM_I8(OEMRAM5+0xFB)
#define u8GS_Max_X				ECMEM_I8(OEMRAM5+0xFC)
#define u8GS_Avg_X				ECMEM_I8(OEMRAM5+0xFD)
#define	u8GS_X_Time  			ECMEM_U8(OEMRAM5+0xFE)
//#define 	u8GS_Debug				ECMEM_U8(OEMRAM5+0xFF)
#endif

//*****************************************************************************
//-----------------------------------------------------------------------------
//  OEM RAM 6
//-----------------------------------------------------------------------------
//*****************************************************************************

//*****************************************************************************
//-----------------------------------------------------------------------------
//  OEM RAM 7
//-----------------------------------------------------------------------------
//*****************************************************************************
//-----------------------------------------------------------------------------


//*****************************************************************************
//-----------------------------------------------------------------------------
//  OEM RAM 8
//-----------------------------------------------------------------------------
//*****************************************************************************
#define u8SHDN_Code_Index		ECMEM_U8(OEMRAM8+0x00) 	/* Next Shdn cause position index */
#define Test_RAM1       		ECMEM_U8(OEMRAM8+0x01)
#define Test_RAM2       		ECMEM_U8(OEMRAM8+0x02)
#define Test_RAM3       		ECMEM_U8(OEMRAM8+0x03)
#define Test_RAM4       		ECMEM_U8(OEMRAM8+0x04)
#define Test_RAM5       		ECMEM_U8(OEMRAM8+0x05)
#define Test_RAM6       		ECMEM_U8(OEMRAM8+0x06)
#define Test_RAM7       		ECMEM_U8(OEMRAM8+0x07)
#define Test_RAM8       		ECMEM_U8(OEMRAM8+0x08)
#define Test_RAM9       		ECMEM_U8(OEMRAM8+0x09)
#define Test_RAMA       		ECMEM_U8(OEMRAM8+0x0A)
#define Test_RAMB       		ECMEM_U8(OEMRAM8+0x0B)
#define Test_RAMC       		ECMEM_U16(OEMRAM8+0x0C)
#define Test_RAME       		ECMEM_U16(OEMRAM8+0x0E)

#define u8Throttle_Cause  		ECMEM_U8(OEMRAM8+0x11)
#define F_otp_on				0x01
#define F_ac_ocp_on        		0x02
#define F_bat_ocp_on       		0x03
#define F_bat_ocp_peak_on   	0x04
//#define F_turbo_boost_on   	0x05
#define F_ac_ocp_peak_on    	0x06
#define F_otp_off         		0x10
#define F_ac_otp_off       		0x20
#define F_bat_otp_off      		0x30
//#define F_bat_ocp_peak_off  	0x40
//#define F_turbo_boost_off  	0x50
//#define F_ac_otp_peak_off   	0x60

#define u16OCP_Peak_Value		ECMEM_U16(OEMRAM8+0x12)
#define u8OCP_Peak_Time			ECMEM_U8(OEMRAM8+0x18)

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _CPU_Prochot_Cause
{
    UINT8 byte;
    struct
    {
        FIELD F_CPU_OCP_On:     1;	/* bit0 */
        FIELD F_GPU_OCP_On:     1;	/* bit1 */
        FIELD F_CPU_Temp_On:    1;	/* bit2 */
        FIELD F_Thermistor_ON:  1;	/* bit3 */
        FIELD F_PL1_W_Fail: 	1;	/* bit4 */
        FIELD F_PL2_Write: 	    1;	/* bit5 */
        FIELD F_AC_DC_Event: 	1;	/* bit6 */
        FIELD F_Safety_62368: 	1;	/* bit7 */
    } bit;
}U_CPU_Prochot_Cause;
#define uCPU_Prochot_Cause      (*((U_CPU_Prochot_Cause *)(OEMRAM8+0x19)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

typedef struct _GPU_Data
{
    UINT8 u8Data_Buf[4];        /* data_Buff[4] : VGA data */
}U_GPU_Data;
#define uGPU_Data               (*((U_GPU_Data *)(OEMRAM8+0x1A)))
#define	GPU_Dx_Data_Buf			uGPU_Data.u8Data_Buf
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
#define F_PECI_OCP_Index        0
#define F_Thermistor_Index 		1
#define F_ACDC_Index           	2
#define F_GPU_Temp_Index        3
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define u8SBC_Step_Delay        ECMEM_U8(OEMRAM8+0x1E)
#define u8GPU_Dx_Delay_Time     ECMEM_U8(OEMRAM8+0x1F)
#define u32AC_Limit_Boost_On	ECMEM_U32(OEMRAM8+0x20)
#define u8GPU_PwrDebounce_Trigger	ECMEM_U8(OEMRAM8+0x24)
#define u8GPU_PwrDebounce_Release	ECMEM_U8(OEMRAM8+0x25)
#define u8GPU_PwrStep_BIOS_Last	ECMEM_U8(OEMRAM8+0x26)
#define u8BSHP_WaitFinish		ECMEM_U8(OEMRAM8+0x27)
#define u8BSHP_WaitStopChg_Time	ECMEM_U8(OEMRAM8+0x28)
#define u8BSHP_StopChg_Time		ECMEM_U8(OEMRAM8+0x29)
#define u8BSHP_Wait_Time		ECMEM_U8(OEMRAM8+0x2A)
#define u16BSHP_Complete_Time   ECMEM_U16(OEMRAM8+0x2C)
#define u16BSHP_LED_Time		ECMEM_U16(OEMRAM8+0x2E)
#define u16RTC_Reset_Time		ECMEM_U16(OEMRAM8+0x30)
#define u16GPU_Pwr_QEvent_Time  ECMEM_U16(OEMRAM8+0x32)
#define u8BSHP_Nack_Time		ECMEM_U8(OEMRAM8+0x34)
#define u8NVDC_DisCharge_Time   ECMEM_U8(OEMRAM8+0x35)
#define u8NVDC_EnCharger_Time   ECMEM_U8(OEMRAM8+0x36)
#define u16Ship_LED_Behavior 	ECMEM_U16(OEMRAM8+0x38)

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _Bat_Storage_Misc
{
    UINT8 byte;
    struct
    {
        FIELD F_ModeByBatLow:       1;	/* bit0 */
        FIELD F_ModeByBatS0:        1;	/* bit1 */
        FIELD F_ModeByBatS3Enter:   1;	/* bit2 */
        FIELD F_ModeByBatS3:        1;	/* bit3 */
        FIELD F_Po66Cmd9E: 	        1;	/* bit4 */
        FIELD F_Po68Cmd9E: 	        1;	/* bit5 */
        FIELD reserved: 	        2;	/* bit6-bit7 */
    } bit;
}U_Bat_Storage_Misc;
#define uBSTG_Misc              (*((U_Bat_Storage_Misc *)(OEMRAM8+0x3A)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define	u8S3_Resume_WA1			ECMEM_U8(OEMRAM8+0x3D)
#define	u8S3_Resume_WA2			ECMEM_U8(OEMRAM8+0x3E)
#define u8S3_Resume_WA3			ECMEM_U8(OEMRAM8+0x3F)

#define	u8LidDly_Ctrl_TS		ECMEM_U8(OEMRAM8+0x42)
#define	u8LidDly_Ctrl_TP		ECMEM_U8(OEMRAM8+0x43)
#define u8LDO_Off_Delay_Time   	ECMEM_U8(OEMRAM8+0x44)

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _PD_HiResoultion_Status
{
    UINT8 byte;
    struct
    {
        FIELD NeedSetPD_0x51Reg:    1;	/* bit0 */
        FIELD reserved: 	        7;	/* bit7 */
    } bit;
}U_PD_HiResoultion_Status;
#define uPD_HiRes_Status        (*((U_PD_HiResoultion_Status *)(OEMRAM8+0x45)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define u16DPT_Off_Time			ECMEM_U16(OEMRAM8+0x47)
#define u8Ship_Mode_Index		ECMEM_U8(OEMRAM8+0x49)
#define u8Ship_Mode_HotKey		ECMEM_U8(OEMRAM8+0x4A)
#define	u8Thm_Dx_Threshold_H	ECMEM_U8(OEMRAM8+0x4B)
#define	u8Thm_Dx_Threshold_L	ECMEM_U8(OEMRAM8+0x4C)
#define	u8Check_Resume_Ren1		ECMEM_U8(OEMRAM8+0x4D)
#define	u8Check_Resume_Ren2		ECMEM_U8(OEMRAM8+0x4E)
#define	u8Check_Resume_Ren3		ECMEM_U8(OEMRAM8+0x4F)

typedef struct _PD_Data
{
    UINT8 u8Data_Buf[4];        /* PD_Data_Buf[4] : PD Temp buffer */
}U_PD_Data;
#define uPD_Data                (*((U_PD_Data *)(OEMRAM8+0x50)))
#define	PD_Data_Buf         	uPD_Data.u8Data_Buf
//#define PD1BC12_STS_BK		ECMEM_U8(OEMRAM8+0x50)
//#define PD1BC12_STS			ECMEM_U8(OEMRAM8+0x51)
//#define PD2BC12_STS_BK		ECMEM_U8(OEMRAM8+0x52)
//#define PD2BC12_STS			ECMEM_U8(OEMRAM8+0x53)

typedef struct _CPU_TEMP_DATA
{
	UINT8   bCPU_16S_Temp;
    UINT8   bCPU_32S_Temp;
    UINT8   bCPU_64S_Temp;
    UINT8   CPU_8S_TempBuf[8];  /* CPU_8S_TempBuff[8] : CPU 8sec buffer */
    UINT8   CPU_32S_TempBuf[4]; /* CPU_32S_TempBuff[4] : CPU 32sec buffer */
    UINT8   CPU_64S_TempBuf[2]; /* CPU_64S_TempBuff[2] : CPU 64sec buffer */
    UINT8   CPU_Temp_32s_Index;
    UINT8   CPU_Temp_64s_Index;
}U_CPU_TEMP_DATA;
#define uCPU_Temp_Data          (*((U_CPU_TEMP_DATA *)(OEMRAM8+0x54)))

#define	u8SBC_Step_Last		    ECMEM_U8(OEMRAM8+0x68)
//#define u8Thermister_PL1_Time	    ECMEM_U8(OEMRAM8+0x69)
//#define u8CPU_Temp_PL1_Time	    ECMEM_U8(OEMRAM8+0x6A)
#define	u8CrisisKey_Status_Step	ECMEM_U8(OEMRAM8+0x6B)
#define	u8Local_Hot_Temp		ECMEM_U8(OEMRAM8+0x6C)
#define	u8Local_Prochot_Temp 	ECMEM_U8(OEMRAM8+0x6D)
#define u8SysErr_Led_Step_Time	ECMEM_U8(OEMRAM8+0x6E)
#define u8SysErr_Led_Time		ECMEM_U8(OEMRAM8+0x6F)
//#define u8PwrBtn_Delay_Time		ECMEM_U8(OEMRAM8+0x70)
#define u8Thermistor_Temp_Step	ECMEM_U8(OEMRAM8+0x71)
#define u8Reboot_WDT_Timeout_Time	ECMEM_U8(OEMRAM8+0x72)
#define u8Reboot_WDT_Time       ECMEM_U8(OEMRAM8+0x73)
#define	u8MCPP_WA_Time1			ECMEM_U8(OEMRAM8+0x74)
#define	u8MCPP_WA_Time2			ECMEM_U8(OEMRAM8+0x75)
#define	u8MCPP_TimeOut_Time	    ECMEM_U8(OEMRAM8+0x76)
#define u16ELT_Watt				ECMEM_U16(OEMRAM8+0x77)
#define	u8Amp_delay_Init_Time	ECMEM_U8(OEMRAM8+0x79)
#define	u8IR_Fail_Time			ECMEM_U8(OEMRAM8+0x7A)
#define	u8PD_Reset_Step		    ECMEM_U8(OEMRAM8+0x7B)
#define	u8PD_TBT_Update_RST_Time	ECMEM_U8(OEMRAM8+0x7C)
#define u8BAT_Critical_Time	    ECMEM_U8(OEMRAM8+0x82)

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _BAT_Critical_Action
{
    UINT8 byte;
    struct
    {
        FIELD F_Reach_low_0:    1;	/* bit0 */
        FIELD F_Reach_low_1:    1;	/* bit1 */
        FIELD F_Reach_low_2:    1;	/* bit2 */
        FIELD reserved: 	    5;	/* bit3-bit7 */
    } bit;
}U_BAT_Critical_Action;
#define uBAT_Critical_Action   (*((U_BAT_Critical_Action *)(OEMRAM8+0x83)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define u8BIOS_Menu_HotKey		ECMEM_U8(OEMRAM8+0x84)
//#define u8PD2_Message_ID_New	ECMEM_U8(OEMRAM8+0x85)
//#define u8PD_Message_ID_CNT   ECMEM_U8(OEMRAM8+0x86)
//#define u8PD1_MOSFET_CNT	    ECMEM_U8(OEMRAM8+0x87)
//#define u8PD2_MOSFET_CNT	    ECMEM_U8(OEMRAM8+0x88)
#define u8OCP_Thm_Off_Time		ECMEM_U8(OEMRAM8+0x85)
#define u8OCP_Thm_On_Time		ECMEM_U8(OEMRAM8+0x86)
#define u8OCP_Thm_Abnormal_Time	ECMEM_U8(OEMRAM8+0x87)
#define	u8Factory_LED_Store  	ECMEM_U8(OEMRAM8+0x89)

#if (IEC62368_S4_SUPPORT)
#define	u8StillFan_ErrorCount	ECMEM_U8(OEMRAM8+0x8A)
#define StillFanErrorCNT_MAX	180
#endif

//#define u8PD_Fail_Retry_Time	ECMEM_U8(OEMRAM8+0x8B)
#define u8PdAdp_MSGID_Time		ECMEM_U8(OEMRAM8+0x8D)

#if (HP_LID_BAT_STORAGE_MODE)
#define u16WakeSet_AutoStorage 	ECMEM_U16(OEMRAM8+0x8E)
#define u8AutoStorage_Wake  	ECMEM_U8(OEMRAM8+0x90)
#define u8SKU_ID_From_SPI 		ECMEM_U8(OEMRAM8+0x91)
#endif

#define	u8BSTG_ReEnter		    ECMEM_U8(OEMRAM8+0x92)

//#define u8PMIC_Step			ECMEM_U8(OEMRAM8+0x93)
//#define F_PMIC_Stop			0x00
//#define F_PMIC_Start			0x01
//#define F_PMIC_CTRL1			0x02
//#define F_PMIC_CTRL2			0x03
//#define F_PMIC_CTRL3			0x04
//#define F_PMIC_CTRL4			0x05
//#define F_PMIC_Success		0x10
//#define F_PMIC_Fail			0x20
//#define u8PMIC_Data			ECMEM_U8(OEMRAM8+0x94)
//#define u8PMIC_ErrCNT			ECMEM_U8(OEMRAM8+0x95)
#define u8PDO1_Retry_Time		ECMEM_U8(OEMRAM8+0x96)
#define u8PDO2_Retry_Time		ECMEM_U8(OEMRAM8+0x97)
#define u8PDO1_Retry_Delay		ECMEM_U8(OEMRAM8+0x98)
#define u8PDO2_Retry_Delay		ECMEM_U8(OEMRAM8+0x99)
#define u16IR_Temp			    ECMEM_U16(OEMRAM8+0x9A)
#define u16Ship_T5min_Time	    ECMEM_U16(OEMRAM8+0x9C)

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _AMP_State
{
    UINT8 byte;
    struct
    {
        FIELD F_AMP1_KAlreadyInit:  1;	/* bit0 1: MCLK on and 1K setting already set. */
        FIELD F_AMP_StartupMono:    1;	/* bit1 1: AMP already set startup Mono */
        FIELD reserved: 	        6;	/* bit2-bit7 */
    } bit;
}U_AMP_State;
#define uAMP_State               (*((U_AMP_State *)(OEMRAM8+0x9E)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define u8BIOS_SerrLED		    ECMEM_U8(OEMRAM8+0x9F)
#define u16AC_Ocp_Peak			ECMEM_U16(OEMRAM8+0xA0)
#define u8Ship_T12hr_Time	    ECMEM_U8(OEMRAM8+0xA2)
#define u8ByPass_Step		    ECMEM_U8(OEMRAM8+0xA3)
#define	u16AC_SYSI_HiLimit	    ECMEM_U16(OEMRAM8+0xA4)
#define	u16AC_SYSI_LoLimit	    ECMEM_U16(OEMRAM8+0xA6)
#define	u16Bat_Ocp_HiLimit	    ECMEM_U16(OEMRAM8+0xA8)
#define	u16Bat_Ocp_LoLimit	    ECMEM_U16(OEMRAM8+0xAA)

#define	u8Thermistor_Temp_HiLimit	ECMEM_U8(OEMRAM8+0xAC)
#define	u8Thermistor_Temp_LoLimit	ECMEM_U8(OEMRAM8+0xAD)
#define u8I2C_Channel_Use_Status	ECMEM_U8(OEMRAM8+0xB0)
#define I2C_Channel_Use_STATUS_NAP      0x00
#define I2C_Channel_Use_STATUS_PD       0x01	/* for IFX FW update tunnel */
#define I2C_Channel_Use_STATUS_Color    0x02	/* for dream color tunnel */
#define	u8PD_SrvDone_Time       ECMEM_U8(OEMRAM8+0xB3)
#define u8NVDC_Step             ECMEM_U8(OEMRAM8+0xB4)

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _Not_Send_Bat_Charger_Status
{
    UINT8 byte;
    struct
    {
        FIELD F_PORT1_ADP:      1;	/* bit0 */
        FIELD F_PORT2_ADP:      1;	/* bit1 */
        FIELD reserved: 	    6;	/* bit2-bit7 */
    } bit;
}U_Not_Send_Bat_Charger_Status;
#define uNot_Send_BATCHG_Status    (*((U_Not_Send_Bat_Charger_Status *)(OEMRAM8+0xB5)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#ifdef HP_CONNECTEDSTANDBY
#define	u8Cs_Entry_LedOff	    ECMEM_U8(OEMRAM8+0xB6)
#define	u8Cs_Exit_SyncRTC	    ECMEM_U8(OEMRAM8+0xB7)
#define u16PanelOff_LEDOff_Time	ECMEM_U16(OEMRAM8+0xB8)
#endif /* HP_CONNECTEDSTANDBY */

#define u8Fake_VCMP1DAT_M       ECMEM_U8(OEMRAM8+0xBA)
#define u8Fake_VCMP1DAT_L		ECMEM_U8(OEMRAM8+0xBB)
#define u32ACLimit_BoostOff     ECMEM_U32(OEMRAM8+0xBC)
#define u32ACLimit_S5           ECMEM_U32(OEMRAM8+0xC0)

#define PD_FAStatus             ECMEM_PU8(OEMRAM8+0xC4)
#define PD1_FAStatus            PD_FAStatus[0]
#define PD2_FAStatus           	PD_FAStatus[1]
#define F_PORT_PARTNER_CONN_STATUS	    BIT0    /* 0: Port not connected to partner 1: Port connected to partner */
#define F_CC_POLARITY                   BIT1    /* 0: CC1  1: CC2 */
#define F_DFP_ATTACHED                  BIT2    /* 0: UFP  1: DFP */
#define F_PWR_ATTACHED                  BIT3    /* 0: source  1: sink */

#if (TYPEC_PD_TYPE & TI_PD)
#define AMD_Err_Handle_MuxR  	    BIT4	/* 1: Need Error Handle do MuxR */
#define AMD_Err_Handle_AlExit       BIT5	/* 1: Need Error Handle Exit Alt mode */
#define AMD_Err_Handle_ReEntry	    BIT6	/* 1: Need Error Handle Re entry Alt mode */
#define AMD_Err_Handle_Done         BIT7	/* 1: Error Handle done */
#endif

#define u8PD1_IRQ_Debounce     	ECMEM_U8(OEMRAM8+0xC6)
#define u8PD2_IRQ_Debounce      ECMEM_U8(OEMRAM8+0xC7)
#define u8PL1_SPL_Change        ECMEM_U8(OEMRAM8+0xC8)

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _ECInit_PwrBtn_Status
{
    UINT8 byte;
    struct
    {
        FIELD F_PWRbuttonPressed:     1;	/* bit0 1: power button pressed during EC init AMP */
        FIELD reserved: 	          7;	/* bit[7:1] */
    } bit;
}U_ECInit_PwrBtn_Status;
#define uEC_PwrBtn_Init_Status  (*((U_ECInit_PwrBtn_Status *)(OEMRAM8+0xC9)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define u8Thm_PL1_SPL_Change   	ECMEM_U8(OEMRAM8+0xCA)

/*
 * for second fan table use!!
 */
#define	u8Fan2_Dbg_RPM 		    ECMEM_U8(OEMRAM8+0xCC)
#define	u8Fan2_CPUTbl_RPM 		ECMEM_U8(OEMRAM8+0xCE)
#define	u8Fan2_VGATbl_RPM 		ECMEM_U8(OEMRAM8+0xCF)
#define	u8VGATbl_Fan1RPM_Step1 	ECMEM_U8(OEMRAM8+0xE0)
#define	u8VGATbl_Fan1RPM_Step2 	ECMEM_U8(OEMRAM8+0xE1)
#define	u8VGATbl_Fan1RPM_Step3 	ECMEM_U8(OEMRAM8+0xE2)
#define	u8VGATbl_Fan1RPM_Step4 	ECMEM_U8(OEMRAM8+0xE3)
#define	u8VGATbl_Fan1RPM_Step5 	ECMEM_U8(OEMRAM8+0xE4)
#define	u8VGATbl_Fan1RPM_Step6 	ECMEM_U8(OEMRAM8+0xE5)
#define	u8VGATbl_Fan1RPM_Step7 	ECMEM_U8(OEMRAM8+0xE6)
#define	u8VGATbl_Fan1RPM_Step8 	ECMEM_U8(OEMRAM8+0xE7)
#define	u8VGATbl_Fan2RPM_Step1 	ECMEM_U8(OEMRAM8+0xE8)
#define	u8VGATbl_Fan2RPM_Step2 	ECMEM_U8(OEMRAM8+0xE9)
#define	u8VGATbl_Fan2RPM_Step3 	ECMEM_U8(OEMRAM8+0xEA)
#define	u8VGATbl_Fan2RPM_Step4 	ECMEM_U8(OEMRAM8+0XEB)
#define	u8VGATbl_Fan2RPM_Step5 	ECMEM_U8(OEMRAM8+0xEC)
#define	u8VGATbl_Fan2RPM_Step6 	ECMEM_U8(OEMRAM8+0xED)
#define	u8VGATbl_Fan2RPM_Step7 	ECMEM_U8(OEMRAM8+0xEE)
#define	u8VGATbl_Fan2RPM_Step8 	ECMEM_U8(OEMRAM8+0xEF)
//#define	u16ByPass_Temp 		    ECMEM_U16(OEMRAM8+0xF0)
//#define	u16Nvdc_Temp 		        ECMEM_U16(OEMRAM8+0xF2)

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _Charger_Status
{
    UINT8 byte;
    struct
    {
        FIELD F_ChargerSwModeInprocess:     1;	/* bit0 */
        FIELD F_ChargerIsBypassMode:        1;	/* bit1 */
        FIELD F_TrigerModeChange:           1;	/* bit2 */
        FIELD reserved: 	                3;	/* bit[5:3] */
        FIELD F_NVDC_Disable_Charger:       1;	/* bit6 */
        FIELD Ada135W_In:                   1;	/* bit7 */
    } bit;
}U_Charger_Status;
#define uCharger_Status         (*((U_Charger_Status *)(OEMRAM8+0xF4)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define u8KBLed_Timer           ECMEM_U8(OEMRAM8+0xF7)
#define	u16PL1_HiLimit_Watt 	ECMEM_U16(OEMRAM8+0xF8)
#define	u16PL1_LoLimit_Watt 	ECMEM_U16(OEMRAM8+0xFA)

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _KBLED_Event
{
    UINT8 byte;
    struct
    {
        FIELD F_BL_OFF_flag:            1;	/* bit0 */
        FIELD F_BL_ON_flag:             1;	/* bit1 */
        FIELD F_KB_BL_OFF_BY_Lid:       1;	/* bit2 */
        FIELD F_Tablet_Leave_LED:       1;	/* bit3 */
        FIELD F_KB_Press: 	            1;	/* bit4 */
        FIELD F_TP_work_onoff:          1;	/* bit5 */
        FIELD F_KB_BL_OFF_BY_Timeout:   1;	/* bit6 */
        FIELD F_CS_Leave_LED: 	        1;	/* bit7 */
    } bit;
}U_KBLED_Event;
#define uKBLed_Event             (*((U_KBLED_Event *)(OEMRAM8+0xFC)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define u8KBLed_Status           ECMEM_U8(OEMRAM8+0x0FE)	/* original BL status */
#define u8KBLed_Status_Last      ECMEM_U8(OEMRAM8+0x0FF)	/* save BL status */

//*****************************************************************************
//-----------------------------------------------------------------------------
//  OEM RAM 9
//-----------------------------------------------------------------------------
//*****************************************************************************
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
	U_PeakShift_Hal Hal_buf[7]; /* total 56 bytes End 0x37 */
} U_PeakShift_Cmd;

#define u16PeakShift_Data    	ECMEM_PU16(OEMRAM9+0x00)
#define uPeakShift_Cmd          (*((U_PeakShift_Cmd *)(OEMRAM9+0x00)))
#define PeakShift_Day           uPeakShift_Cmd.Hal_buf
#define u16PsTime_MinuteOfDay   ECMEM_U16(OEMRAM9+0x38)
#define u8PsTime_Second         ECMEM_U8(OEMRAM9+0x3A)
#define u8PsTime_Minute         ECMEM_U8(OEMRAM9+0x3B)
#define u8PsTime_Hour           ECMEM_U8(OEMRAM9+0x3C)
#define u8PsTime_DayOfWeek      ECMEM_U8(OEMRAM9+0x3D)

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _PeakShift_Status
{
    UINT8 byte;
    struct
    {
        FIELD F_GlobalEnable:       1;	/* bit0 1: if Peak Power Shift Feature is enabled */
        FIELD F_DisableAdapter:     1;	/* bit1 1: if Peak Shift (AC dhould be disabled) */
        FIELD F_DisableCharging:    1;	/* bit2 1: if charging should be disabled (if battery has capacity) */
        FIELD F_PowerLoss:          1;	/* bit3 1: if EC Peak Power Shift data erased due to EC reset */
        FIELD F_DisableTimeOfDay:   1;	/* bit4 1: indicates that time should not be updated since it is in the process of being set */
        FIELD reserved: 	        3;	/* bit5-bit7 */
    } bit;
}U_PeakShift_Status;
#define uPsTime_Status          (*((U_PeakShift_Status *)(OEMRAM9+0x3E)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define	u8PsTime_BatCapLimit    ECMEM_U8(OEMRAM9+0x3F)

#define u8VGATbl_Fan1On_Step1   ECMEM_U8(OEMRAM9+0x40)
#define u8VGATbl_Fan1On_Step2   ECMEM_U8(OEMRAM9+0x41)
#define u8VGATbl_Fan1On_Step3   ECMEM_U8(OEMRAM9+0x42)
#define u8VGATbl_Fan1On_Step4   ECMEM_U8(OEMRAM9+0x43)
#define u8VGATbl_Fan1On_Step5   ECMEM_U8(OEMRAM9+0x44)
#define u8VGATbl_Fan1On_Step6   ECMEM_U8(OEMRAM9+0x45)
#define u8VGATbl_Fan1On_Step7   ECMEM_U8(OEMRAM9+0x46)
#define u8VGATbl_Fan1On_Step8   ECMEM_U8(OEMRAM9+0x47)
#define u8VGATbl_Fan2On_Step1   ECMEM_U8(OEMRAM9+0x48)
#define u8VGATbl_Fan2On_Step2   ECMEM_U8(OEMRAM9+0x49)
#define u8VGATbl_Fan2On_Step3   ECMEM_U8(OEMRAM9+0x4A)
#define u8VGATbl_Fan2On_Step4   ECMEM_U8(OEMRAM9+0x4B)
#define u8VGATbl_Fan2On_Step5   ECMEM_U8(OEMRAM9+0x4C)
#define u8VGATbl_Fan2On_Step6   ECMEM_U8(OEMRAM9+0x4D)
#define u8VGATbl_Fan2On_Step7   ECMEM_U8(OEMRAM9+0x4E)
#define u8VGATbl_Fan2On_Step8   ECMEM_U8(OEMRAM9+0x4F)

#define u8VGATbl_Fan1Off_Step1  ECMEM_U8(OEMRAM9+0x50)
#define u8VGATbl_Fan1Off_Step2  ECMEM_U8(OEMRAM9+0x51)
#define u8VGATbl_Fan1Off_Step3  ECMEM_U8(OEMRAM9+0x52)
#define u8VGATbl_Fan1Off_Step4  ECMEM_U8(OEMRAM9+0x53)
#define u8VGATbl_Fan1Off_Step5  ECMEM_U8(OEMRAM9+0x54)
#define u8VGATbl_Fan1Off_Step6  ECMEM_U8(OEMRAM9+0x55)
#define u8VGATbl_Fan1Off_Step7  ECMEM_U8(OEMRAM9+0x56)
#define u8VGATbl_Fan1Off_Step8  ECMEM_U8(OEMRAM9+0x57)
#define u8VGATbl_Fan2Off_Step1  ECMEM_U8(OEMRAM9+0x58)
#define u8VGATbl_Fan2Off_Step2  ECMEM_U8(OEMRAM9+0x59)
#define u8VGATbl_Fan2Off_Step3  ECMEM_U8(OEMRAM9+0x5A)
#define u8VGATbl_Fan2Off_Step4  ECMEM_U8(OEMRAM9+0x5B)
#define u8VGATbl_Fan2Off_Step5  ECMEM_U8(OEMRAM9+0x5C)
#define u8VGATbl_Fan2Off_Step6  ECMEM_U8(OEMRAM9+0x5D)
#define u8VGATbl_Fan2Off_Step7  ECMEM_U8(OEMRAM9+0x5E)
#define u8VGATbl_Fan2Off_Step8  ECMEM_U8(OEMRAM9+0x5F)

#define u8CPUTbl_Fan1On_Step9   ECMEM_U8(OEMRAM9+0x60)
#define u8CPUTbl_Fan2On_Step9   ECMEM_U8(OEMRAM9+0x61)
#define u8VGATbl_Fan1On_Step9   ECMEM_U8(OEMRAM9+0x62)
#define u8VGATbl_Fan2On_Step9   ECMEM_U8(OEMRAM9+0x63)
#define u8CPUTbl_Fan1On_Step10  ECMEM_U8(OEMRAM9+0x64)
#define u8CPUTbl_Fan2On_Step10  ECMEM_U8(OEMRAM9+0x65)
#define u8VGATbl_Fan1On_Step10  ECMEM_U8(OEMRAM9+0x66)
#define u8VGATbl_Fan2On_Step10  ECMEM_U8(OEMRAM9+0x67)
#define u8CPUTbl_Fan1On_Step11  ECMEM_U8(OEMRAM9+0x68)
#define u8CPUTbl_Fan2On_Step11  ECMEM_U8(OEMRAM9+0x69)
#define u8VGATbl_Fan1On_Step11  ECMEM_U8(OEMRAM9+0x6A)
#define u8VGATbl_Fan2On_Step11  ECMEM_U8(OEMRAM9+0x6B)
#define u8CPUTbl_Fan1On_Step12  ECMEM_U8(OEMRAM9+0x6C)
#define u8CPUTbl_Fan2On_Step12  ECMEM_U8(OEMRAM9+0x6D)
#define u8VGATbl_Fan1On_Step12  ECMEM_U8(OEMRAM9+0x6E)
#define u8VGATbl_Fan2On_Step12  ECMEM_U8(OEMRAM9+0x6F)

#define u8CPUTbl_Fan1Off_Step9  ECMEM_U8(OEMRAM9+0x70)
#define u8CPUTbl_Fan2Off_Step9  ECMEM_U8(OEMRAM9+0x71)
#define u8VGATbl_Fan1Off_Step9  ECMEM_U8(OEMRAM9+0x72)
#define u8VGATbl_Fan2Off_Step9  ECMEM_U8(OEMRAM9+0x73)
#define u8CPUTbl_Fan1Off_Step10 ECMEM_U8(OEMRAM9+0x74)
#define u8CPUTbl_Fan2Off_Step10 ECMEM_U8(OEMRAM9+0x75)
#define u8VGATbl_Fan1Off_Step10 ECMEM_U8(OEMRAM9+0x76)
#define u8VGATbl_Fan2Off_Step10 ECMEM_U8(OEMRAM9+0x77)
#define u8CPUTbl_Fan1Off_Step11 ECMEM_U8(OEMRAM9+0x78)
#define u8CPUTbl_Fan2Off_Step11 ECMEM_U8(OEMRAM9+0x79)
#define u8VGATbl_Fan1Off_Step11 ECMEM_U8(OEMRAM9+0x7A)
#define u8VGATbl_Fan2Off_Step11 ECMEM_U8(OEMRAM9+0x7B)
#define u8CPUTbl_Fan1Off_Step12 ECMEM_U8(OEMRAM9+0x7C)
#define u8CPUTbl_Fan2Off_Step12 ECMEM_U8(OEMRAM9+0x7D)
#define u8VGATbl_Fan1Off_Step12 ECMEM_U8(OEMRAM9+0x7E)
#define u8VGATbl_Fan2Off_Step12 ECMEM_U8(OEMRAM9+0x7F)

#define u8CPUTbl_Fan1RPM_Step9  ECMEM_U8(OEMRAM9+0x80)
#define u8VGATbl_Fan1RPM_Step9  ECMEM_U8(OEMRAM9+0x81)
#define u8CPUTbl_Fan2RPM_Step9  ECMEM_U8(OEMRAM9+0x82)
#define u8VGATbl_Fan2RPM_Step9  ECMEM_U8(OEMRAM9+0x83)
#define u8CPUTbl_Fan1RPM_Step10 ECMEM_U8(OEMRAM9+0x84)
#define u8VGATbl_Fan1RPM_Step10 ECMEM_U8(OEMRAM9+0x85)
#define u8CPUTbl_Fan2RPM_Step10 ECMEM_U8(OEMRAM9+0x86)
#define u8VGATbl_Fan2RPM_Step10 ECMEM_U8(OEMRAM9+0x87)
#define u8CPUTbl_Fan1RPM_Step11 ECMEM_U8(OEMRAM9+0x88)
#define u8VGATbl_Fan1RPM_Step11 ECMEM_U8(OEMRAM9+0x89)
#define u8CPUTbl_Fan2RPM_Step11 ECMEM_U8(OEMRAM9+0x8A)
#define u8VGATbl_Fan2RPM_Step11 ECMEM_U8(OEMRAM9+0x8B)
#define u8CPUTbl_Fan1RPM_Step12 ECMEM_U8(OEMRAM9+0x8C)
#define u8VGATbl_Fan1RPM_Step12 ECMEM_U8(OEMRAM9+0x8D)
#define u8CPUTbl_Fan2RPM_Step12 ECMEM_U8(OEMRAM9+0x8E)
#define u8VGATbl_Fan2RPM_Step12 ECMEM_U8(OEMRAM9+0x8F)

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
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

#define uDevice_Info			((T_DEVICE_INFO*)(OEMRAM9+0x90))
#endif
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#ifdef HP_SMARTAMP
#define u8AMP_SPI_POSL			ECMEM_U8(OEMRAM9+0xA2)
#define u8AMP_SPI_POSM			ECMEM_U8(OEMRAM9+0xA3)
#define u8AMP_SPI_POSH			ECMEM_U8(OEMRAM9+0xA4)
#define u8AMP_K_SPI_POSL		ECMEM_U8(OEMRAM9+0xA5)
#define u8AMP_K_SPI_POSM		ECMEM_U8(OEMRAM9+0xA6)
#define u8AMP_K_SPI_POSH		ECMEM_U8(OEMRAM9+0xA7)
#endif

/*
 * 0xC0 ~ 0xEF   For OEM EC RTC (OEM_ECRTC)
 */
#define u8Mins_Calibration   	ECMEM_U8(OEMRAM9+0xC0)
//#define u8RTC_Sec          	ECMEM_U8(OEMRAM9+0xC1)
//#define u8RTC_Min          	ECMEM_U8(OEMRAM9+0xC2)
//#define u8RTC_Hour         	ECMEM_U8(OEMRAM9+0xC3)
//#define u8RTC_Day          	ECMEM_U8(OEMRAM9+0xC4)
//#define u8RTC_Month        	ECMEM_U8(OEMRAM9+0xC5)
//#define u8RTC_Year         	ECMEM_U8(OEMRAM9+0xC6)
//#define u8RTC_Cent         	ECMEM_U8(OEMRAM9+0xC7)
//#define u8Month_day        	ECMEM_U8(OEMRAM9+0xC8)
//#define u8Week_day         	ECMEM_U8(OEMRAM9+0xC9)
#define u8ET2_Reg_H				ECMEM_U8(OEMRAM9+0xCA)
#define u8ET2_Reg_L				ECMEM_U8(OEMRAM9+0xCB)

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _bRTC_Misc
{
    UINT8 byte;
    struct
    {
        FIELD F_EC_RTC_Calibrated:      1;	/* bit0 1: EC RTC was calibrated. */
        FIELD F_EC_RTC_Calibrating:     1;	/* bit1 1: EC RTC is calibrating. */
        FIELD F_EC_RTC_QEventUpdate:    1;	/* bit2 1: EC QEvent to sync RTC */
        FIELD F_EC_RTC_Add:             1;	/* bit3 */
        FIELD F_EC_RTC_Sub:             1;	/* bit4 */
        FIELD reserved: 	            6;	/* bit[7:5] */
    } bit;
}U_bRTC_Misc;
#define uRTC_Misc               (*((U_bRTC_Misc *)(OEMRAM9+0xCC)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define u8RTC_Sec_Calibration   ECMEM_U8(OEMRAM9+0xCD)
#define u8RTC_Min_Calibration   ECMEM_U8(OEMRAM9+0xCE)
#define u8RTC_Hours_Calibration ECMEM_U8(OEMRAM9+0xCF)
#define u32Calibration_Time     ECMEM_U32(OEMRAM9+0xD0)	/* unit sec */
#define u32ExtTimer_Setting   	ECMEM_U32(OEMRAM9+0xD4)
#define u32Reference_Time       ECMEM_U32(OEMRAM9+0xD8) /* unit sec */
#define u8Hours_Calibration    	ECMEM_U8(OEMRAM9+0xDC)
#define u8RTC_Start_Sec_Calibration     ECMEM_U8(OEMRAM9+0xDD)
#define u8RTC_Start_Min_Calibration     ECMEM_U8(OEMRAM9+0xDE)
#define u8RTC_Start_Hours_Calibration   ECMEM_U8(OEMRAM9+0xDF)
#define u8RTC_Cal_Offset        ECMEM_U8(OEMRAM9+0xE0)
#define u8RTC_Cal_Delay_Offset  ECMEM_U8(OEMRAM9+0xE1)

#define ECBTemp1				ECMEM_U8(OEMRAM9+0xF0)
#define ECBTemp2				ECMEM_U8(OEMRAM9+0xF1)
#define ECBTemp3				ECMEM_U8(OEMRAM9+0xF2)
#define ECBTemp4				ECMEM_U8(OEMRAM9+0xF3)
#define ECBTemp5				ECMEM_U8(OEMRAM9+0xF4)
#define ECBTemp6				ECMEM_U8(OEMRAM9+0xF5)
#define ECWTemp0				ECMEM_U16(OEMRAM9+0xF6)
#define ECLTemp0				ECMEM_U32(OEMRAM9+0xF8)
#define ECWTemp1				ECMEM_U16(OEMRAM9+0xFC)
#define ECWTemp2				ECMEM_U16(OEMRAM9+0xFE)

//*******************************************************************************
//-------------------------------------------------------------------------------
//	0xA00-0xAFF   OEM RAM A
//-------------------------------------------------------------------------------
//*******************************************************************************

/*
 * 0x00 ~ 0x07	For Cell voltage function
 */
#define	U16Cell1_Volt			ECMEM_U16(OEMRAMA+0x00)
#define	u16Cell2_Volt			ECMEM_U16(OEMRAMA+0x02)
#define	u16Cell3_Volt			ECMEM_U16(OEMRAMA+0x04)
#define	u16Cell4_Volt			ECMEM_U16(OEMRAMA+0x06)
#define	u16BAT1_Chg_Current		ECMEM_U16(OEMRAMA+0x08)
#define	u8Cell_Count			ECMEM_U8(OEMRAMA+0x0A)
#define u16CellOVP_Curr		    ECMEM_U16(OEMRAMA+0x10)
//#define u16CellTestV				ECMEM_U16(OEMRAMA+0x12)
#define	u8CellOVP_Count			ECMEM_U8(OEMRAMA+0x14)
//#define u8ForFanSelfTest    	ECMEM_U8(OEMRAMA+0x15)
//#define u8FanSelfTestDelayCunt  ECMEM_U8(OEMRAMA+0x16)
#define	u8Fan1_ExcepLv			ECMEM_U8(OEMRAMA+0x17)
#define	u8Fan2_ExcepLv			ECMEM_U8(OEMRAMA+0x18)

/*
 * Battery information : 96 bytes for battery information
 */
typedef struct _BAT_Info_Data_Buffer
{
	UINT8 u8BAT_MaxErr[2];
	UINT8 u8BAT_Cycle_Count[2];
	UINT8 u8BAT_Reserved[2];
	UINT8 u8BAT_Date[2];
	UINT8 u8BAT_Spec[2];
	UINT8 u8BAT_Chem[22];
	UINT8 u8BAT_Device_Name[16];
	UINT8 u8BAT_Label[16];
	UINT8 u8BAT_Manu_Name[32];
    UINT8 u8TI_I2C_Name[32];
} U_BAT_Info_Data_Buffer;
#define uBAT_Info_Data          (*((U_BAT_Info_Data_Buffer *)(OEMRAMA+0x20)))
#define Bat1_MaxErr             uBAT_Info_Data.u8BAT_MaxErr
#define BAT1_Cycle_Count        uBAT_Info_Data.u8BAT_Cycle_Count
#define Bat1_Date               uBAT_Info_Data.u8BAT_Date
#define Bat1_Spec               uBAT_Info_Data.u8BAT_Spec
#define Bat1_Chem               uBAT_Info_Data.u8BAT_Chem
#define Bat1_DName              uBAT_Info_Data.u8BAT_Device_Name
#define Bat1_CTLabel            uBAT_Info_Data.u8BAT_Label
#define Bat1_MName              uBAT_Info_Data.u8BAT_Manu_Name
#define	SMBInfoBuff				ECMEM_PU8(OEMRAMA+0x20)	/* SMBInfoBuff[96] */
/*
 * EC firmware version 0x90 - 0x92
 */
#define	u8PsByte0				ECMEM_U8(OEMRAMA+0x90)
#define	u8PsByte1				ECMEM_U8(OEMRAMA+0x91)
#define	u8PsByte2				ECMEM_U8(OEMRAMA+0x92)

#if (HP_BLT_SUPPORT)
#define	u8LTB_Point_H			ECMEM_U8(OEMRAMA+0x93)
#define	u8LTB_Point_L			ECMEM_U8(OEMRAMA+0x94)
#endif

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _Feature_Flag
{
    UINT8 byte;
    struct
    {
        FIELD F_DisOCP:         1;	/* bit0 1: Disable OCP */
        FIELD F_DisTurboBoost:  1;	/* bit1 1: Disable Turbo boost On/Off */
        FIELD reserved: 	    6;	/* bit[7:2] */
    } bit;
}U_Feature_Flag;
#define uFeature_Flag            (*((U_Feature_Flag *)(OEMRAMA+0x96)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _Display_Debug_Message
{
    UINT8 byte;
    struct
    {
        FIELD F_IKB_60_64:      1;	/* bit0 */
        FIELD F_EC_62_66:       1;	/* bit1 */
        FIELD F_PS2_DATA:       1;	/* bit2 */
        FIELD F_PD_Debug:       1;	/* bit3 */
        FIELD F_SB_68_6C:       1;	/* bit4 */
        FIELD reserved: 	    3;	/* bit[7:5] */
    } bit;
}U_Display_Debug_Message;
#define uDisplay_Debug_Message  (*((U_Display_Debug_Message *)(OEMRAMA+0x9C)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define u16Message_R_Point      ECMEM_U16(OEMRAMA+0x98)
#define u16Message_R_Temp       ECMEM_U16(OEMRAMA+0x9A)
#define u8PDMode_status         ECMEM_U8(OEMRAMA+0x9D)

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _PD_RomLess_Proc
{
    UINT8 byte;
    struct
    {
        FIELD F_PD_HasSPI:      1;	/* bit0 */
        FIELD reserved: 	    4;	/* bit[5:1] */
        FIELD F_PD_PatchOk:     1;	/* bit6 */
        FIELD F_PD_PatchFail:   1;	/* bit7 */
    } bit;
}U_PD_RomLess_Proc;
#define uPD_RomLess_Proc        (*((U_PD_RomLess_Proc *)(OEMRAMA+0x9E)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define	u8BBKVersion		    ECMEM_U8(OEMRAMA+0x9F)

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
/*
 * EC ROM log data : 0xAA0 ~ 0xABF (total 32 byte)
 */
/*
 * EC Battery Rom Log Buffer
 * 0xB00 - 0xB07
 */
typedef struct _EC_Rom_Data
{
	UINT8 u8Log_Buf[32];        /* EC_BatRomLog[32]*/
} U_EC_Rom_Data;
#define uEC_Rom_Data            (*((U_EC_Rom_Data *)(OEMRAMA+0xA0)))
#define EC_BatRomLog			uEC_Rom_Data.u8Log_Buf
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

/*
 * For Memory mapping Read/Write EC RAM use
 */
#define u8MM_CMD                ECMEM_U8(OEMRAMA+0xC0)
#define F_MM_CMD_R        		BIT0
#define F_MM_CMD_W        		BIT4

#define u8MM_Offset             ECMEM_U8(OEMRAMA+0xC1)
#define u8MM_RData              ECMEM_U8(OEMRAMA+0xC2)
#define u8MM_WData              ECMEM_U8(OEMRAMA+0xC3)

//*****************************************************************************
//-----------------------------------------------------------------------------
//  OEM RAM B
//-----------------------------------------------------------------------------
//*****************************************************************************

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
/*
 * UART Address List
 * 0xB00 - 0xB07
 */
typedef struct _UART_Addr_Buffer
{
	UINT8 u8List_Buf[8];       /* UartSupportAddrList[8] */
} U_UART_Addr_Buffer;
#define uUART_Addr              (*((U_UART_Addr_Buffer *)(OEMRAMB+0x00)))
#define UartSupportAddrList     uUART_Addr.u8List_Buf
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define u8Uart_Head 			ECMEM_U8(OEMRAMB+0x10)
#define u8Uart_Tail 			ECMEM_U8(OEMRAMB+0x11)

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _UART_STS
{
    UINT8 byte;
    struct
    {
        FIELD F_UartOutEn:      1;	/* bit0 */
        FIELD F_UartInitDone:   1;	/* bit1 */
        FIELD reserved: 	    4;	/* bit[5:2] */
        FIELD F_UartSmbPrntFlg: 1;	/* bit6 */
        FIELD F_UartOneShotFlg: 1;	/* bit7 */
    } bit;
}U_UART_STS;
#define uUart_Status            (*((U_UART_STS *)(OEMRAMB+0x13)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _UART_MSG_STS
{
    UINT8 byte;
    struct
    {
        FIELD F_Msg_Sts_EC:         1;	/* bit0 */
        FIELD F_Msg_Sts_Seq:        1;	/* bit1 */
        FIELD F_Msg_Sts_Polling:    1;	/* bit2 */
        FIELD reserved: 	        3;	/* bit3-bit7 */
    } bit;
}U_UART_MSG_STS;
#define uUart_Msg_Status         (*((U_UART_MSG_STS *)(OEMRAMB+0x1C)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _UART_MSG_IO
{
    UINT8 byte;
    struct
    {
        FIELD F_Msg_IO_6064:    1;	/* bit0 */
        FIELD F_Msg_IO_6266:    1;	/* bit1 */
        FIELD F_Msg_IO_686C:    1;	/* bit2 */
        FIELD F_Msg_IO_MBOX:    1;	/* bit3 */
        FIELD F_Msg_PS_Chg:     1;	/* bit4 */
        FIELD reserved: 	    2;	/* bit5-bit6 */
        FIELD F_Msg_QEvt:       1;	/* bit7 */
    } bit;
}U_UART_MSG_IO;
#define uUart_Msg_IO_Flag        (*((U_UART_MSG_IO *)(OEMRAMB+0x1D)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _UART_MSG_SMBus
{
    UINT8 byte;
    struct
    {
        FIELD F_Msg_Smb0:       1;	/* bit0 1: channel 0 show msg */
        FIELD F_Msg_Smb1:       1;	/* bit1 */
        FIELD F_Msg_Smb2:       1;	/* bit2 */
        FIELD F_Msg_Smb3:       1;	/* bit3 */
        FIELD F_Msg_Smb4:       1;	/* bit4 */
        FIELD F_Msg_Smb5: 	    1;	/* bit5 */
        FIELD F_Msg_SmbSupportAddr:     1;	/* bit6 1: only UartSupportAddrList show msg */
        FIELD F_Msg_SmbAll:     1;	/* bit7 1: all channel show msg */
    } bit;
}U_UART_MSG_SMBus;
#define uUart_Msg_SMBus         (*((U_UART_MSG_SMBus *)(OEMRAMB+0x1E)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _UART_MSG_Device
{
    UINT8 byte;
    struct
    {
        FIELD F_Msg_Charger:        1;	/* bit0 */
        FIELD F_Msg_PD:             1;	/* bit1 */
        FIELD F_Msg_Temperature:    1;	/* bit2 */
        FIELD F_Msg_Battery:        1;	/* bit3 */
        FIELD F_Msg_Power:          1;	/* bit4 */
        FIELD F_Msg_Fan: 	        1;	/* bit5 */
        FIELD F_Msg_ECInputEvent:   1;	/* bit6 */
        FIELD F_Msg_Adapter:        1;	/* bit7 */
    } bit;
}U_UART_MSG_Device;
#define uUart_Msg_Device         (*((U_UART_MSG_Device *)(OEMRAMB+0x1F)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
/*
 * UART Print Buffer
 * 0xB20 - 0xBFF
 */
typedef struct _UART_Data_Buffer
{
	UINT8   u8Print_Buf[192];   /* PrintBuf[192]*/
} U_UART_Data_Buffer;
#define uUART_Data              (*((U_UART_Data_Buffer *)(OEMRAMB+0x20)))
#define PrintBuf				uUART_Data.u8Print_Buf
#define Print_Buf_Len			192

//*****************************************************************************
//-----------------------------------------------------------------------------
//  OEM RAM C
//-----------------------------------------------------------------------------
//*****************************************************************************
#if (!TYPEC_PD_SUPPORT)
/*
 * 0xC00-0xC7B is reserve for Type-c PD use!!
 */
/* asPDDataS[2] */
#define	asPDDataS				((T_PD_DATA_*)(OEMRAMC+0x00))

/* asPDCntS[2] */
#define asPDCntS				((T_PD_RETRY_*)(OEMRAMC+0x40))

typedef struct _PD_Version
{
    UINT8 u8Data_Buf[8];        /* PDVerRam[8] */
}U_PD_Version;
#define PD_Version              (*((U_PD_Version *)(OEMRAMC+0x48)))
#define PDVerRam				PD_Version.u8Data_Buf

#define u8PD_Chip_Version		ECMEM_U8(OEMRAMC+0x50)
#define u8Barrel_Status3		ECMEM_U8(OEMRAMC+0x51)
#define F_PD_PowerSource		BIT0	/*	1 : Power From this Port */
#define F_PD_PowerEnable		BIT1	/*	1 : Power From this Port */
#define F_PD_PortEnable			BIT5	/*	1 : Enable Port */
//#define u16Barrel_Volt			ECMEM_U16(OEMRAMC+0x5C)
//#define u16Barrel_Curr			ECMEM_U16(OEMRAMC+0x5E)
//#define u16Barrel_Watt			ECMEM_U16(OEMRAMC+0x60)

#elif ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE == MULTI_PD))

#if (TYPEC_PD_TYPE & RTK_PD)
#define u8RtkPD_FW_MainVersion	ECMEM_U8(OEMRAMC+0x00)
#define u8RtkPD_FW_SubVersion0	ECMEM_U8(OEMRAMC+0x01)
#define u8RtkPD_FW_SubVersion1	ECMEM_U8(OEMRAMC+0x02)
#define u8RtkPD_FW_Ready		ECMEM_U8(OEMRAMC+0x03)
#define u8RtkPD_Port_Cfg		ECMEM_U8(OEMRAMC+0x04)
#define F_Rtk_Set_Port_Sink		BIT0
#define F_Rtk_Set_Port_New_Sink	BIT4

#define u8RtkPD_Port_cfg_Dbg_USB_Mode    ECMEM_U8(OEMRAMC+0x05)

typedef struct _PD_INT_STS
{
    UINT8 u8Data_Buf[4];        /* RT_INT_STATUS_MASK[4] */
}U_PD_INT_STS;
#define uPD_Int_Sts             (*((U_PD_INT_STS *)(OEMRAMC+0x06)))
#define RT_INT_STATUS_MASK		uPD_Int_Sts.u8Data_Buf

#define u8RtkPDO_Index			ECMEM_U8(OEMRAMC+0x0A)
#define u8RtkPD_Message_Len		ECMEM_U8(OEMRAMC+0x0B)
#define u8RtkPD_Port_Int		ECMEM_U8(OEMRAMC+0x0D)
//#define F_Rtk_Int_P0	        BIT0
//#define F_Rtk_Int_P1	        BIT1
#endif /*(TYPEC_PD_TYPE & RTK_PD)*/

#if (TYPEC_PD_TYPE & IFX_PD)
#define u8IfxPD_FW1_Ver0		ECMEM_U8(OEMRAMC+0x10)
#define u8IfxPD_FW1_Comma		ECMEM_U8(OEMRAMC+0x11)
#define u8IfxPD_FW1_Ver1		ECMEM_U8(OEMRAMC+0x12)
#define IfxPD_Mem_Reserved1		ECMEM_PU8(OEMRAMC+0x13)	/* IfxPD_Mem_Reserved1[13] */
#endif /*(TYPEC_PD_TYPE & IFX_PD)*/

#if (HP_ALT_MODE_SUPPORT)
#if (TYPEC_PD_TYPE & (RTK_PD | IFX_PD))
#define PD_User_AltMode_Info	ECMEM_PU8(OEMRAMC+0x20)	/* PD_User_AltMode_Info[2]*/
#define F_PD_Type_Of_AltMode	BIT0
#define F_PD_hpAlt_Enter	    BIT1
#define F_PD_hpAlt_DiscoverOk	BIT2
#define F_PD_hpAlt_SetConfigOk	BIT3
#define F_PD_hpAlt_SendSetPBtn	BIT4
#define F_PD_hpAlt_GetVW		BIT5
#define F_PD_hpAlt_GetVWWaitOK	BIT6
#define F_PD_hpAlt_PBtnTrig		BIT7

#define PD_ALTCmdDelay			ECMEM_PU8(OEMRAMC+0x22)	/*PD_ALTCmdDelay[2]*/
#define HP_ALT_PWRState			ECMEM_PU8(OEMRAMC+0x24) /*HP_ALT_PWRState[2]*/
#define HP_ALT_LEDSTEP			ECMEM_PU8(OEMRAMC+0x26) /*HP_ALT_LEDSTEP[2]*/
#endif /*(TYPEC_PD_TYPE & (RTK_PD | IFX_PD))*/

#if (TYPEC_PD_TYPE & RTK_PD)
#define RT_HP_ALT_CmdNo			ECMEM_PU8(OEMRAMC+0x28)	/*RT_HP_ALT_CmdNo[2]*/
#define RT_HP_ALT_DebugLed		ECMEM_PU8(OEMRAMC+0x2A)	/*RT_HP_ALT_DebugLed[2]*/
#endif

#if (TYPEC_PD_TYPE & TI_PD)
#define HPALT_VDMCmdTrig		ECMEM_PU8(OEMRAMC+0x2C)	/*HPALT_VDMCmdTrig[2]*/
#define HPALT_VDMCmdWait		ECMEM_PU8(OEMRAMC+0x2E)	/*HPALT_VDMCmdWait[2]*/
/* asHPALTDataS[2] */
#define asHPALTDataS			((T_HP_ALT_DATA_*)(OEMRAMC+0x30))
#define PD_MemReserved2			ECMEM_PU8(OEMRAMC+0x3E)	/*PD_MemReserved2[2]*/
#endif
#endif

#define u8Barrel_Status3		ECMEM_U8(OEMRAMC+0x40)
#define u8AdpSource_Status		ECMEM_U8(OEMRAMC+0x41)
#define u16PDAdp_SysVolt		ECMEM_U16(OEMRAMC+0x42) /* unit is 50mV. */
#define u16PDAdp_SysCurr		ECMEM_U16(OEMRAMC+0x44) /* unit is 10mA. */
#define u16PDAdp_SysWatt		ECMEM_U16(OEMRAMC+0x46) /* unit is 0.5W. */
#define u8AdpSource_Status_Last	ECMEM_U8(OEMRAMC+0x48)
//#define u8Barrel_Volt_H			ECMEM_U8(OEMRAMC+0x49)  /* unit is 50mV. */
//#define u8Barrel_Volt_L			ECMEM_U8(OEMRAMC+0x4A)
//#define u8Barrel_Curr_H		    ECMEM_U8(OEMRAMC+0x4B)  /* unit is 10mA. */
//#define u8Barrel_Curr_L		    ECMEM_U8(OEMRAMC+0x4C)
//#define u8Barrel_Watt_H			ECMEM_U8(OEMRAMC+0x4D)  /* unit is 0.5W. */
//#define u8Barrel_Watt_L			ECMEM_U8(OEMRAMC+0x4E)
#define u8PD_Init_Timer			ECMEM_U8(OEMRAMC+0x4F)

#define asPDDataS				((T_PD_DATA_ *)(OEMRAMC+0x50))
/* asPDDataS[0] 0xC50 - 0xC7F*/
/* asPDDataS[1] 0xC80 - 0xCAF*/
/*
 * asPDDataS[0].Status0                     0x0C50
 * asPDDataS[0].Status1                     0x0C51
 * asPDDataS[0].Status3                     0x0C52
 * asPDDataS[0].PwrStat                     0x0C53
 * asPDDataS[0].SVIDMsgID                   0x0C54
 * asPDDataS[0].PwrSwitch                   0x0C55
 * asPDDataS[0].SVID[Hi:Lo]                 0x0C57:0x0C56
 * asPDDataS[0].ContractCurrent[Hi:Lo]      0x0C59:0x0C58
 * asPDDataS[0].ContractVolt[Hi:Lo]         0x0C5B:0x0C5A
 * asPDDataS[0].ContractWatt[Hi:Lo]         0x0C5D:0x0C5C
 * asPDDataS[0].FlowVarIndex                0x0C5E
 * asPDDataS[0].FlowVar[3]                  0x0C[61:5F]
 * asPDDataS[0].get_svid_dly                0x0C62
 * asPDDataS[0].bdbg0                       0x0C63
 * asPDDataS[0].bdbg1                       0x0C64
 * asPDDataS[0].bdbg2                       0x0C65
 * asPDDataS[0].SVID                        0x0C[67:66]
 * asPDDataS[0].ContractCurrent             0x0C[69:68]
 * asPDDataS[0].ContractVolt                0x0C[6B:6A]
 * asPDDataS[0].ContractWatt                0x0C[6D:6C]
 * ********** Cypress **********
 * asPDDataS[0].Pd_TypeCStatus              0x0C6E
 * asPDDataS[0].Pd_PdStatus                 0x0C6F
 * asPDDataS[0].Pd_SwapResult               0x0C70
 * ********** Ti **********
 * asPDDataS[0].Status2                     0x0C6E
 * asPDDataS[0].DataStat                    0x0C6F
 * asPDDataS[0].FAStat                      0x0C70
 * asPDDataS[0].BC12_Status                 0x0C71
 * asPDDataS[0].BC12Current                 0x0C[74:73]
 * asPDDataS[0].RDO[4]                      0x0C[78:75]
 * asPDDataS[0].PDO[4]                      0x0C[7C:79]
 * asPDDataS[0].Status4                     0x0C7D
 * asPDDataS[0].RSP_STATUS                  0x0C7E
 * asPDDataS[0].Debounce                    0x0C7F
 */
#define PD_EVENT_LENGTH 16
//reserved T_PD_DATA to 0xCAF

#if (HP_ALT_MODE_SUPPORT)
#if (TYPEC_PD_TYPE & RTK_PD)
#define RT_HP_ALT_VDM_BUF		((T_PD_HP_VDM_DATABUF_*)(OEMRAMC+0xB0))
#define RT_HP_ALT_VDM_BUF_P0	RT_HP_ALT_VDM_BUF[0]
#define RT_HP_ALT_VDM_BUF_P1	RT_HP_ALT_VDM_BUF[1]
#endif
#endif


#if (TYPEC_PD_TYPE & IFX_PD)
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _PD_Intr_Reg
{
    UINT8 byte;
    struct
    {
        FIELD F_DEV_INTR:       1;	/* bit0 */
        FIELD F_PORT0_INTR: 	1;	/* bit1 */
        FIELD F_PORT1_INTR: 	1;	/* bit2 */
        FIELD reserved:         4;	/* bit[6:3] */
        FIELD F_UCSI_INTR:      1;	/* bit7 */
    } bit;
}U_PD_Intr_Reg;
#define PD_Intr_Reg            (*((U_PD_Intr_Reg *)(OEMRAMC+0xD0)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define u8PD_Int_Process		ECMEM_U8(OEMRAMC+0xD1)
#define F_PD_Int_Idle			0x00
#define F_PD_Int_GetResp		0x01
#define F_PD_Int_DeocdeResp		0x02
#define F_PD_Int_WaitClr		0x03
#define u8PD_DoProc				ECMEM_U8(OEMRAMC+0xD2)
#define u8PD_ProcMsg_Length		ECMEM_U8(OEMRAMC+0xD3)
#define u8PD_LastProc			ECMEM_U8(OEMRAMC+0xD4)
#define u8PD_DoProc_Step		ECMEM_U8(OEMRAMC+0xD5)

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
/*
 * PD Resp Code
 * 0xCD6 - 0xCDF
 */
typedef struct _PD_RspCode_Data
{
	UINT8   u8Dev_Buf[2];   /* PD_RspCode_Dev[2] */
	UINT8   u8P0_Buf[4];    /* PD_RspCode_P0[4] */
	UINT8   u8P1_Buf[4];    /* PD_RspCode_P1[4] */
} U_PD_RspCode_Data;
#define uPD_RspCode             (*((U_PD_RspCode_Data *)(OEMRAMC+0xD6)))
#define PD_RspCode_Dev			uPD_RspCode.u8Dev_Buf
#define PD_RspCode_P0			uPD_RspCode.u8P0_Buf
#define PD_RspCode_P1			uPD_RspCode.u8P1_Buf
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define u8PD_DevMode			ECMEM_U8(OEMRAMC+0xE0)	// Device Mode		: reg 0x0000
#define u8PD_BootModeReason		ECMEM_U8(OEMRAMC+0xE1)	// Boot Mode reason	: reg 0x0001
#define u8PD_FwVersion0			ECMEM_U8(OEMRAMC+0xE2)	// Fw Version		: reg 0x0010  BYTE 15
#define u8PD_FwVersion1			ECMEM_U8(OEMRAMC+0xE3)	// Fw Version		: reg 0x0020  BYTE 7

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _PD_SEL_FLAG1
{
    UINT8 byte;
    struct
    {
        FIELD reserved:         5;	/* bit[4:0] */
        FIELD F_PD_UCSI_handle: 1;	/* bit5 For PD USCI flowchart */
        FIELD F_PD_Flash_done: 	1;	/* bit6 For PD FW upgrader */
        FIELD F_PD_Flash:       1;	/* bit7 For PD FW upgrader */
    } bit;
}U_PD_SEL_FLAG1;
#define uPD_Select_Flag1        (*((U_PD_SEL_FLAG1 *)(OEMRAMC+0xE4)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

//#define u8PD_SWRst_Count		ECMEM_U8(OEMRAMC+0xE5)
//#define PdPendingEvt[PD_EVENT_LENGTH][2]	ECMEM_U8(OEMRAMC+0xE8)


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _IFX_PWR_STS
{
    UINT8 byte;
    struct
    {
        FIELD F_IFX_Is_S0_mode: 	    1;	/* bit0 */
        FIELD F_IFX_Is_S3_mode:         1;	/* bit1 */
        FIELD F_IFX_Is_S4_mode: 	    1;	/* bit2 */
        FIELD F_IFX_Is_S5_mode:         1;	/* bit3 */
        FIELD reserved:                 2;	/* bit[5:4] */
        FIELD F_IFX_Is_OS_mode: 	    1;	/* bit6 */
        FIELD F_IFX_Is_Unknow_mode:     1;	/* bit7 */
    } bit;
}U_IFX_PWR_STS;
#define uIfx_Pwr_State          (*((U_IFX_PWR_STS *)(OEMRAMC+0xF0)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _IFX_PWR_REQ
{
    UINT8 byte;
    struct
    {
        FIELD reserved:             6;	/* bit[5:0] */
        FIELD F_IFX_Is_OS_Req: 	1;	/* bit6 */
        FIELD F_IFX_Is_OS_Req2:    1;	/* bit7 */
    } bit;
}U_IFX_PWR_REQ;
#define uIFX_Pwr_Request       (*((U_IFX_PWR_REQ *)(OEMRAMC+0xF1)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
typedef volatile union _TYPEC_PORT_ENABLE
{
    UINT8 byte;
    struct
    {
        FIELD F_AlreadyEnable:          1;	/* bit0 */
        FIELD F_AlreadyEnable2: 	    1;	/* bit1 */
        FIELD F_AlreadyEnableReq:       1;	/* bit2 */
        FIELD F_AlreadyDisableReq: 	    1;	/* bit3 */
        FIELD F_AlreadyEnableReq2:      1;	/* bit4 */
        FIELD F_AlreadyDisableReq2: 	1;	/* bit5 */
        FIELD F_SyncAgain_flag:         1;	/* bit6 */
        FIELD F_SyncAgain_flag2: 	    1;	/* bit7 */
    } bit;
}U_TYPEC_PORT_ENABLE;
#define uTypeC_Port_Enable      (*((U_TYPEC_PORT_ENABLE *)(OEMRAMC+0xF2)))
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define u8PD_PortEnable_Count	ECMEM_U8(OEMRAMC+0xF3)
#define u8PD_OSNotify_Count		ECMEM_U8(OEMRAMC+0xF4)
#define u8PD_StableCount		ECMEM_U8(OEMRAMC+0xF5)
#define u8PD_WaitResponse		ECMEM_U8(OEMRAMC+0xF6)
#define u8PD_RST_Count2			ECMEM_U8(OEMRAMC+0xF7)
#define PD_MemReserved4			ECMEM_PU8(OEMRAMC+0xF8)	/*PD_MemReserved4[8]*/
#endif
#else
#define u8Barrel_Status3		ECMEM_U8(OEMRAMC+0x51)
#define F_PD_PowerSource		BIT0	/*	1 : Power From this Port */
#define F_PD_PowerEnable		BIT1	/*	1 : Power From this Port */
#define F_PD_PortEnable			BIT5	/*	1 : Enable Port */

#define u8AdpSource_Status		ECMEM_U8(OEMRAMC+0x41)
#define u16PDAdp_SysVolt		ECMEM_U16(OEMRAMC+0x42) /* unit is 50mV. */
#define u16PDAdp_SysCurr		ECMEM_U16(OEMRAMC+0x44) /* unit is 10mA. */
#define u16PDAdp_SysWatt		ECMEM_U16(OEMRAMC+0x46) /* unit is 0.5W. */
#define u8AdpSource_Status_Last	ECMEM_U8(OEMRAMC+0x48)
//#define u8Barrel_Volt_H			ECMEM_U8(OEMRAMC+0x49)  /* unit is 50mV. */
//#define u8Barrel_Volt_L			ECMEM_U8(OEMRAMC+0x4A)
//#define u8Barrel_Curr_H		    ECMEM_U8(OEMRAMC+0x4B)  /* unit is 10mA. */
//#define u8Barrel_Curr_L		    ECMEM_U8(OEMRAMC+0x4C)
//#define u8Barrel_Watt_H			ECMEM_U8(OEMRAMC+0x4D)  /* unit is 0.5W. */
//#define u8Barrel_Watt_L			ECMEM_U8(OEMRAMC+0x4E)
#define u8PD_Init_Timer			ECMEM_U8(OEMRAMC+0x4F)

#endif


#define u8Barrel_Volt_H			ECMEM_U8(OEMRAMC+0x49)  /* unit is 50mV. */
#define u8Barrel_Volt_L			ECMEM_U8(OEMRAMC+0x4A)
#define u8Barrel_Curr_H		    ECMEM_U8(OEMRAMC+0x4B)  /* unit is 10mA. */
#define u8Barrel_Curr_L		    ECMEM_U8(OEMRAMC+0x4C)
#define u8Barrel_Watt_H			ECMEM_U8(OEMRAMC+0x4D)  /* unit is 0.5W. */
#define u8Barrel_Watt_L			ECMEM_U8(OEMRAMC+0x4E)


//*****************************************************************************
//-----------------------------------------------------------------------------
//  OEM RAM D
//  ECEAM 0xD00 ~ 0xD9F it public for individual PD controller usage such as TI/CYPRESS
//  ECEAM 0xDA0 ~ 0xDCF shall reserve for UCSI PPM handler of EC site
//  ECRAM 0xDD0 ~ 0xDFF must reserve and dedicate for BIOS exchange
//-----------------------------------------------------------------------------
//*****************************************************************************
#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE == MULTI_PD))
#if (UCSI_SUPPORT)

#define u8UCSI_Tunnel_Proc		ECMEM_U8(OEMRAMD+0x00)
#define u8UCSI_Tunnel_Step		ECMEM_U8(OEMRAMD+0x01)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _UCSI_INT_STS
{
    UINT8 byte;
    struct
    {
        FIELD F_Device_Interrupt:       1;	/* bit0 */
        FIELD F_Port0_Interrupt: 	    1;	/* bit1 */
        FIELD F_Port1_Interrupt: 	    1;	/* bit2 */
        FIELD reserved: 	            4;	/* bit[6:3] */
        FIELD F_UCSI_Read_Interrupt:    1;	/* bit7 */
    } bit;
}U_UCSI_INT_STS;
#define uUCSI_Int_Status         (*((U_UCSI_INT_STS *)(OEMRAMD+0x02)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _UCSI_OPM_READ_DONE
{
    UINT8 byte;
    struct
    {
        FIELD F_OPM_Read_Done_Flag: 1;	/* bit0 */
        FIELD reserved: 	        6;	/* bit[6:1] */
        FIELD F_HPI_Need_CHK_UCSI:  1;	/* bit7 */
    } bit;
}U_UCSI_OPM_READ_DONE;
#define uUCSI_OPM_Read_Done     (*((U_UCSI_OPM_READ_DONE *)(OEMRAMD+0x03)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _UCSI_STS_REG
{
    UINT8 byte;
    struct
    {
        FIELD B0_UCSI_START:        1;	/* bit0 */
        FIELD B1_CMD_IN_PROCESS:    1;	/* bit1 */
        FIELD B2_EVENT_PENDING: 	1;	/* bit2 */
        FIELD reserved: 	        5;	/* bit[7:3] */
    } bit;
}U_UCSI_STS_REG;
#define uUCSI_Status_Reg        (*((U_UCSI_STS_REG *)(OEMRAMD+0x04)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
/*
 * UCSI_TUNNEL_Buffer[30]
 * 0xD10 - 0xD2D
 */
typedef struct _UCSI_Tunnel_Data
{
	UINT8   u8Data_Buf[30];
} U_UCSI_Tunnel;
#define uUCSI_Tunnel            (*((U_UCSI_Tunnel *)(OEMRAMD+0x10)))
#define UCSI_TUNNEL_Buffer		uUCSI_Tunnel.u8Data_Buf
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define U_pPPM					((T_PPM_HANDLE *)(OEMRAMD+0x30))
#define pPPM					(*U_pPPM)

/*
 * 0xD0  (It shall be fixed at this address for BIOS/PPM access)
 * Totally 48 bytes for UCSI OPM <--> PPM data exchange
 */
/*
 * UCSI Data Buffer
 * 0x0DD0 - 0x0DFF
 */
typedef struct _UCSI_Data
{
	UINT8   u8Ver_Buf[2];
	UINT8   u8Rev_Buf[2];
    UINT8   u8CCI_Buf[4];
	UINT8   u8CTRL_Buf[8];
	UINT8   u8MGI_Buf[16];     // 0xE0 (It shall be fixed at this address for BIOS/PPM access)
	UINT8   u8MGO_Buf[16];     // 0xF0 (It shall be fixed at this address for BIOS/PPM access)
} U_UCSI_Data;
#define uUCSI_EC_Data            (*((U_UCSI_Data *)(OEMRAMD+0xD0)))
#define UCSI_EC_Ver             uUCSI_EC_Data.u8Ver_Buf
#define UCSI_EC_Rev             uUCSI_EC_Data.u8Rev_Buf
#define UCSI_EC_CCI             uUCSI_EC_Data.u8CCI_Buf
#define UCSI_EC_CTRL            uUCSI_EC_Data.u8CTRL_Buf
#define UCSI_EC_MGI             uUCSI_EC_Data.u8MGI_Buf
#define UCSI_EC_MGO             uUCSI_EC_Data.u8MGO_Buf
#define UCSI_Data				ECMEM_PU8(OEMRAMD+0xD0)

#endif /*(UCSI_SUPPORT)*/
#endif /*((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE == MULTI_PD))*/
//*****************************************************************************
//-----------------------------------------------------------------------------
//  OEM RAM E
//-----------------------------------------------------------------------------
//*****************************************************************************
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _PD_FW_TUNNEL_STS
{
    UINT8 byte;
    struct
    {
        FIELD PFT_BUSY:         1;	/* bit0 */
        FIELD PFT_ERROR:        1;	/* bit1 */
        FIELD reserved: 	    6;	/* bit2-bit7 */
    } bit;
}U_PD_FW_TUNNEL_STS;
#define uPD_FW_Tunnel_Status    (*((U_PD_FW_TUNNEL_STS *)(OEMRAME+0x00)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _PFT_I2C_ADDR
{
    UINT8 byte;
    struct
    {
        FIELD PFT_I2C_Is_Read:  1;	/* bit0 1: I2C read, 0: I2C write */
        FIELD Addr: 	        7;	/* bit1-bit7 PFT slave address*/
    } bit;
}U_PFT_I2C_ADDR;
#define uPFT_I2C_Addr           (*((U_PFT_I2C_ADDR *)(OEMRAME+0x01)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
/*
 * PECI PL Data Buffer
 * 0x0E02 - 0x0E87
 */
typedef struct _PFT_Data
{
	UINT8   u8Cmd_Buf[2];
	UINT8   u8Byte_Count;
    UINT8   u8Byte_CRC;
	UINT8   u8Data_Buf[130];
} U_PFT_Data;
#define uPFT_Data               (*((U_PFT_Data *)(OEMRAME+0x02)))
#define	PFT_I2C_CMD				uPFT_Data.u8Cmd_Buf
#define	bPFT_I2C_Byte_Count		uPFT_Data.u8Byte_Count
#define	bPFT_I2C_CRC_Check_Byte	uPFT_Data.u8Byte_CRC
#define PFT_I2C_DATA			uPFT_Data.u8Data_Buf
#define PFT_I2C_DATA_SIZE		130
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _PD_FW_TUNNEL_MISC
{
    UINT8 byte;
    struct
    {
        FIELD PFT_WIP:          1;	/* bit0 */
        FIELD reserved: 	    7;	/* bit1-bit7 */
    } bit;
}U_PD_FW_TUNNEL_MISC;
#define uPD_FW_Tunnel_Misc      (*((U_PD_FW_TUNNEL_MISC *)(OEMRAME+0x88)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define	u8PFT_I2C_CHANNEL		ECMEM_U8(OEMRAME+0x89)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
/*
 * PECI PL Data Buffer
 * 0x0E90 - 0x0EA7
 */
typedef struct _PECI_PL_Data
{
	UINT8   u8WPL1_Buf[8];      /* PECI_WPL1_Buffer[4] : 0x90-0x97 */
	UINT8   u8WPL2_Buf[8];      /* PECI_WPL2_Buffer[4] : 0x98-0x9F */
	UINT8   u8WPL4_Buf[8];      /* PECI_WPL4_Buffer[4] : 0xA0-0xA7 */
} U_PECI_PL_Data;
#define uPECI_PL_Data           (*((U_PECI_PL_Data *)(OEMRAME+0x90)))
#define PECI_WPL1_Buffer     	uPECI_PL_Data.u8WPL1_Buf
#define PECI_WPL2_Buffer      	uPECI_PL_Data.u8WPL2_Buf
#define PECI_WPL4_Buffer      	uPECI_PL_Data.u8WPL4_Buf
#define PECI_OCP_Buffer_Index           0
#define PECI_ThermistorDPF_Buffer_Index 1
#define PECI_OMC_Buffer_Index           2
#define VGAtemp_Buffer_Index            3
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u16PECI_PL1Watts        ECMEM_U16(OEMRAME+0xA8)
#define u16PECI_PL2Watts        ECMEM_U16(OEMRAME+0xAA)
#define	u16PECI_PL4Watts        ECMEM_U16(OEMRAME+0xAC)

typedef struct _CPU_ProcHot_Duty_Data
{
	UINT8   u8Duty_Buf[8];      /* CPU_PROCHOT_Duty_Buf[8] : 0xAE-0xB5 */
} U_CPU_ProcHot_Duty_Data;
#define uProchot_Duty_Data      (*((U_CPU_ProcHot_Duty_Data *)(OEMRAMF+0xAE)))
#define CPU_PROCHOT_Duty_Buf  	uProchot_Duty_Data.u8Duty_Buf
#define CPU_OCP_Buffer_Index	0
#define GPU_OCP_Buffer_Index    1
#define CPU_Temp_Buffer_Index 	2
#define Thermistor_Buffer_Index 3
#define PL1_W_Fail_Buffer_Index 4
#define PL2_Write_Buffer_Index  5
#define AC_DC_Buffer_Index      6

#define	u8CPU_Prochot_Duty      ECMEM_U8(OEMRAME+0xB6)
#define u32Adp_Watt				ECMEM_U32(OEMRAME+0xB8)

/* Backward Compatibile to IT5570 */
#define	u16Fan1_Speed    		ECMEM_U16(OEMRAME+0xC0)
#define u16Fan2_Speed           ECMEM_U16(OEMRAME+0xC2)
#define u16Barrel_Volt			ECMEM_U16(OEMRAME+0xC4)
#define u16Barrel_Curr			ECMEM_U16(OEMRAME+0xC6)
#define u16Barrel_Watt			ECMEM_U16(OEMRAME+0xC8)


//*******************************************************************************
//-------------------------------------------------------------------------------
//	0xF00-0xFFF   OEM RAM F
//-------------------------------------------------------------------------------
//*******************************************************************************
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _xOOB_PECI_Flag
{
    UINT8 byte;
    struct
    {
        FIELD F_peci_from_oob_enable:       1;	/* bit0 */
        FIELD F_Timeout_Wait_Put_OOB_Msg:   1;  /* BIT1 */
        FIELD reserved:                     6;	/* bit[6:2] */
    } bit;
}U_xOOB_PECI_Flag;
#define uOOB_PECI_Flag          (*((U_xOOB_PECI_Flag *)(OEMRAMF+0x00)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8OOB_FailedCount		ECMEM_U8(OEMRAMF+0x01)
#define u8OOB_Timeout			ECMEM_U8(OEMRAMF+0x02)
#define u8OOB_PECICompletionCodeFail		ECMEM_U8(OEMRAMF+0x03)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
/*
 * eSPI Data Buffer
 * 0x0F04 - 0x0F0F
 */
typedef struct _eSPI_Data
{
	UINT8   u8Data_Buf[12];
} U_eSPI_Data;
#define uESPI_Data              (*((U_eSPI_Data *)(OEMRAMF+0x04)))
#define eSPI_RTC_DATA		    uESPI_Data.u8Data_Buf
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
/*
 * MailBox Data Buffer
 * 0x0F48 - 0x0F69
 */
typedef struct _MBOX_SMBus
{
	UINT8   u8Data_Buf[32];
	UINT8   u8Data_Len;
} U_MBOX_SMBus;
#define uMBox_Smbus             (*((U_MBOX_SMBus*)(OEMRAMF+0x48)))
#define MBox_SMBus_BCount       uMBox_Smbus.u8Data_Len
#define MBox_SMBus_Data         uMBox_Smbus.u8Data_Buf
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u32PDAdp_Volt       	ECMEM_U32(OEMRAMF+0xA4)
#define u32PDAdp_Curr	    	ECMEM_U32(OEMRAMF+0xA8)
//#define u32Adp_Watt	        ECMEM_U32(OEMRAMF+0xAC)
//#define u16OCP_DPL4_Watts    	    ECMEM_U16(OEMRAMF+0xAC)

typedef struct _IR_DATA
{
	UINT8   u8Data_Buf[8];
} U_IR_DATA;
#define uIR_Data                (*((U_IR_DATA * )(OEMRAMF+0xB0)))
#define	IR_8S_TempBuff			uIR_Data.u8Data_Buf

#define	u8IR_8S_Index	    	ECMEM_U8(OEMRAMF+0xB8)
#define	u8IR_8S_Temp	        ECMEM_U8(OEMRAMF+0xB9)
#define	u8IR_Temp	        	ECMEM_U8(OEMRAMF+0xBA)
#define	u8KBDisable_InitCount   ECMEM_U8(OEMRAMF+0xBB)
#define	u8IR_GPU_OTP_Time       ECMEM_U8(OEMRAMF+0xBC)

#if (EC_ACPI_ERR12_RETRY)
#define u8ACPI_DebugTime_Count	ECMEM_U8(OEMRAMF+0xBD)
#define u8ACPI_DebugTime_Start	ECMEM_U8(OEMRAMF+0xBE)
#define u8ACPI_DebugTimeOut_Flag    ECMEM_U8(OEMRAMF+0xBF)
#endif /* (EC_ACPI_ERR12_RETRY) */

#define u8Ambient_Temp	    	ECMEM_U8(OEMRAMF+0xc0)
#define u8Object_Temp			ECMEM_U8(OEMRAMF+0xc2)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _IR_SENSOR_CTRL
{
    UINT8 byte;
    struct
    {
        FIELD F_IRSleep:     1;	/* bit0 */
        FIELD reserved:      6;	/* bit[6:1] */
        FIELD F_IRIsOTI:     1;	/* bit7 */
    } bit;
}U_IR_SENSOR_CTRL;
#define uIR_Sensor_Ctrl         (*((U_IR_SENSOR_CTRL *)(OEMRAMF+0xC4)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u16OCP_DPL1_Watts      	ECMEM_U16(OEMRAMF+0xC6)
#define u16DPL1_Offset         	ECMEM_U16(OEMRAMF+0xC8)
//#define u8DPL1_ErrorCount        ECMEM_U8(OEMRAMF+0xCA)
#define u8DPL1_Debounce_Count   ECMEM_U8(OEMRAMF+0xCB)
#define u8VGA_Dx_Status        	ECMEM_U8(OEMRAMF+0xCE)
#define u16OCP_DPL2_Watts      	ECMEM_U16(OEMRAMF+0xCC)
#define u8PDSwitch_LED_DelayTimer   ECMEM_U8(OEMRAMF+0xCF)
#define	u32PECI_Accumulated_Energy  ECMEM_U32(OEMRAMF+0xD0)
#define	u32PECI_Accumulated_Energy_Last  ECMEM_U32(OEMRAMF+0xD4)
#define u16CPU_Watt   			ECMEM_I16(OEMRAMF+0xD8)
#define u16SysI_Watt   			ECMEM_I16(OEMRAMF+0xDA)
#define u16Other_Watt   		ECMEM_I16(OEMRAMF+0xDC)
#define u16Charge_Watt   		ECMEM_I16(OEMRAMF+0xDE)
//#define u8Q46_DelayTimer      ECMEM_U8(OEMRAMF+0xF0)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _GPU_EVENT
{
    UINT8 byte;
    struct
    {
        FIELD F_AlreadySendQ75:     1;	/* bit0 */
        FIELD F_AlreadySendQ77:     1;	/* bit1 */
        FIELD F_NeedDelayQ46:       1;  /* bit2 */
        FIELD reserved:             5;	/* bit[7:3] */
    } bit;
}U_GPU_EVENT;
#define uGPU_Event              (*((U_GPU_EVENT *)(OEMRAMF+0xF2)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8CPU_Prochot_Count	    ECMEM_U8(OEMRAMF+0xF3)
#define u16PECI_PL4_wrWatt	    ECMEM_U16(OEMRAMF+0xF4)
#define u16PECI_Read_PL4        ECMEM_U16(OEMRAMF+0xF6)
#define u16PECI_Max_PL4		    ECMEM_U16(OEMRAMF+0xF8)
#define u16PECI_DCMode_PL4	    ECMEM_U16(OEMRAMF+0xFA)
#define u8Host_PD_Ctrl_Debug 	ECMEM_U8(OEMRAMF+0xFC)
//#define ThermistorCnt	    	ECMEM_U8(OEMRAMF+0xFC)
#define u8VGA_WA_Count    	    ECMEM_U8(OEMRAMF+0xFD)
#define u8Steven_Test0         	ECMEM_U8(OEMRAMF+0xFE)
#define u8Steven_Test1         	ECMEM_U8(OEMRAMF+0xFF)


//*******************************************************************************
//-------------------------------------------------------------------------------
//  0x9000-0x90FF   OEM RAM 10
//-------------------------------------------------------------------------------
//*******************************************************************************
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
#define HPALT_WaitStateTime			10	// Timebase : 100ms
//------------------------------------------------
//--- PDx_HP_HOOK_STATE definitions [BEGIN]
//------------------------------------------------
#define HOOK_at_S4S5   			0
#define HOOK_at_S3     			1
#define HOOK_at_S0     			2
#define HOOK_at_Reset  			3
#define PD_PBAD_DEBOUNCE_DUR	((T_PSWOFF/10)+1)

typedef struct _PD_FW_VER
{
	UINT8   u8FW_Buf[8];
} U_PD_FW_VER;
#define uPD_FW_Ver               (*((U_PD_FW_VER * )(OEMRAM10+0x00)))
#define PDVerRam				uPD_FW_Ver.u8FW_Buf

#define u8PD_Chip_Version		ECMEM_U8(OEMRAM10+0x08)
#define u8PD_WDT_Timer			ECMEM_U8(OEMRAM10+0x09)
#define u8PD_Init_DelayTimer	ECMEM_U8(OEMRAM10+0x0A)
#define u8PD_Mos_FailCount		ECMEM_U8(OEMRAM10+0x0B)
#define wUCSI_Delay_Ready	    ECMEM_U16(OEMRAM10+0x0C)
#define u16Event_Mask			ECMEM_U16(OEMRAM10+0x0E)
#define u8Event_Port			ECMEM_U8(OEMRAM10+0x10)
#define u8Error_Port			ECMEM_U8(OEMRAM10+0x11)
#define u8PD_Cmd_RetryTimer		ECMEM_U8(OEMRAM10+0x12)
#define u8PD_Set_PDR_DelayTimer	ECMEM_U8(OEMRAM10+0x13)
#define u8PD_Get_Alt_VDOS_Num	CMEM_U8(OEMRAM10+0x14)
#define u8PD_Get_Alt_SVID_Num	ECMEM_U8(OEMRAM10+0x15)
#define u8PD_Get_Alt_VDM_Num	ECMEM_U8(OEMRAM10+0x16)
#define u8SVID_Array_Idx		ECMEM_U8(OEMRAM10+0x17)
#define u8MID_Array_Idx			ECMEM_U8(OEMRAM10+0x18)
#define u8PD_ALT_Array_Idx		ECMEM_U8(OEMRAM10+0x19)
//extern T_PD_RETRY_ asPDCntS[PD_PortAll]		ECMEM_U8(OEMRAM10+0x1A)// 0x901A
#define asPDCntS				((T_PD_RETRY_*)(OEMRAM10+0x1A))

typedef struct _PD_Cmd_Data
{
	UINT8   u8Int_Rd_Buf[16];
    UINT8   u8UCSI_PDOs_Buf[32];
    UINT8   u8ALT_GetBuf[32];
    UINT8   u8SVID[16];
    UINT8   u8SMID[32];
    UINT8   u8ALT_Data[32];
} U_PD_Cmd_Data;
#define uPD_Cmd_Data            (*((U_PD_Cmd_Data * )(OEMRAM10+0x20)))
#define PD_IntRBuf				uPD_Cmd_Data.u8Int_Rd_Buf
#define UCSI_PDOs_Buffer		uPD_Cmd_Data.u8UCSI_PDOs_Buf
#define GET_ALT_Buffer			uPD_Cmd_Data.u8ALT_GetBuf
#define SAVE_SVID				uPD_Cmd_Data.u8SVID
#define SAVE_MID				uPD_Cmd_Data.u8SMID
#define ALT_DAT_RET				uPD_Cmd_Data.u8ALT_Data

#endif /* (TYPEC_PD_TYPE & TI_PD) */
#endif /* ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE == MULTI_PD)) */

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _BIOS_DBG_FLAG
{
    UINT8 byte;
    struct
    {
        FIELD reserved: 	            4;	/* bit[3:0] */
        FIELD F_BIOS_APU_INIT_Done:     1;	/* bit4 */
        FIELD reserved5: 	            3;	/* bit[7:5] */
    } bit;
}U_BIOS_DBG_FLAG;
#define uBIOS_Dbg_Flag          (*((U_BIOS_DBG_FLAG *)(OEMRAM10+0xC0)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8ESCD_Timer			ECMEM_U8(OEMRAM10+0xC1)
//*******************************************************************************
//-------------------------------------------------------------------------------
//  0x9100-0x91FF   OEM RAM 11
//-------------------------------------------------------------------------------
//*******************************************************************************
typedef struct _PD_I2C_DATA_BUF
{
/*
 * PD_I2C_Read_Buffer[66] : 0x1100 ~ 0x1141
 * the data format define by command
 */
	UINT8   u8Read_Buf[66];
/*
 * PD_I2C_Write_Buffer[66] : 0x1142 ~ 0x1183
 * the data format define by command
 */
    UINT8   u8Write_Buf[66];
} U_PD_I2C_DATA_BUF;
#define uPD_I2C_Data            (*((U_PD_I2C_DATA_BUF * )(OEMRAM11+0x00)))
#define PD_I2C_Read_Buffer     	uPD_I2C_Data.u8Read_Buf
#define PD_I2C_Write_Buffer     uPD_I2C_Data.u8Write_Buf


#if (ITEMCU_UPDATE_SUPPORT)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _MCU_CTRL0
{
    UINT8 byte;
    struct
    {
        FIELD F_MCU_ROM_VER:    1;	/* bit0 */
        FIELD F_MCU_FW_VER:     1;	/* bit1 */
        FIELD F_MCU_INIT_DONE:  1;	/* bit2 */
        FIELD F_MCU_GETR0_DONE: 1;	/* bit3 */
        FIELD F_MCU_UPDATE_R0:  1;	/* bit4 */
        FIELD reserved:         1;	/* bit5 */
        FIELD F_MCU_UPDATE:     1;	/* bit6 */
        FIELD F_MCU_INIT_FAIL:  1;	/* bit7 */
    } bit;
}U_MCU_CTRL0;
#define u8MCU_CTRL0             (*((U_MCU_CTRL0 *)(OEMRAM11+0x84)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _MCU_CTRL1
{
    UINT8 byte;
    struct
    {
        FIELD F_BiosHasR0:      1;	/* bit0 */
        FIELD reserved:         7;	/* bit[7:1] */
    } bit;
}U_MCU_CTRL1;
#define u8MCU_CTRL1              (*((U_MCU_CTRL1 *)(OEMRAM11+0x85)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define	u8MCU_CTRL2 				ECMEM_U8(OEMRAM11+0x86)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _MCU_SYS_MISC4
{
    UINT8 byte;
    struct
    {
        FIELD F_McuHasR0:       1;	/* bit0 */
        FIELD F_McuHasWrongR0:  1;	/* bit1 */
        FIELD reserved:         1;	/* bit[3:2] */
        FIELD F_McuR0InitOK:    1;	/* bit4 */
        FIELD F_McuR0InitFail:  1;	/* bit5 */
        FIELD reserved6:         1;	/* bit[7:6] */
    } bit;
}U_MCU_SYS_MISC4;
#define u8MCU_SYS_Misc4         (*((U_MCU_SYS_MISC4 *)(OEMRAM11+0x87)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define	u8MCU_Pwr_Status 		ECMEM_U8(OEMRAM11+0x88)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _MCU_SYS_MISC3
{
    UINT8 byte;
    struct
    {
        FIELD F_Amp1InitOK:     1;	/* bit0 */
        FIELD F_Amp2InitOK:     1;	/* bit1 */
        FIELD F_Amp1InitFail:   1;	/* bit2 */
        FIELD F_Amp2InitFail:   1;	/* bit3 */
        FIELD F_AmpDataExist:   1;	/* bit4 */
        FIELD F_AmpPwrOn:       1;	/* bit5 */
        FIELD F_Amp1KDone:      1;	/* bit6 */
        FIELD F_AmpVerbTBOk:    1;	/* bit7 */
    } bit;
}U_MCU_SYS_MISC3;
#define u8MCU_SYS_Misc3         (*((U_MCU_SYS_MISC3 *)(OEMRAM11+0x89)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _MCU_AMPID
{
    UINT8 byte;
    struct
    {
        FIELD F_SpeakerFG:      1;	/* bit0 */
        FIELD F_SpeakerZylux:   1;	/* bit1 */
        FIELD Reserved:         6;	/* bit[7:2] */
    } bit;
}U_MCU_AMPID;
#define u8MCU_AmpId               (*((U_MCU_AMPID *)(OEMRAM11+0x8A)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _MCU_SETAMPSTEP
{
    UINT8 byte;
    struct
    {
        FIELD F_AMP1_KAlreadyInit:  1;	/* bit0 */
        FIELD F_AMP_StartupMono:    1;	/* bit1 */
        FIELD Reserved:             6;	/* bit[7:2] */
    } bit;
}U_MCU_SETAMPSTEP;
#define uMCU_Set_AMP_Step         (*((U_MCU_SETAMPSTEP *)(OEMRAM11+0x8B)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _MCU_DBG0
{
    UINT8 byte;
    struct
    {
        FIELD F_FORCE_ROM_CLR:          1;	/* bit0 */
        FIELD F_FORCE_Triger_Flash_Cmd: 1;	/* bit1 */
        FIELD F_FORCE_R0_CLR:           1;	/* bit2 */
        FIELD Reserved:                 5;	/* bit[7:3] */
    } bit;
}U_MCU_DBG0;
#define uMCU_DBG0               (*((U_MCU_DBG0 *)(OEMRAM11+0x8C)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define	u8MCU_DBG1 				ECMEM_U8(OEMRAM11+0x8D)
#define	u8MCU_DBG2 				ECMEM_U8(OEMRAM11+0x8E)
#define	u8MCU_WaitTime 			ECMEM_U8(OEMRAM11+0x8F)
#define	u8MCU_SyncTime 			ECMEM_U8(OEMRAM11+0x90)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _MCU_GPIO_STS
{
    UINT8 byte;
    struct
    {
        FIELD F_GPIO_SPEFAKER_FG:   1;	/* bit0 */
        FIELD F_GPIO_EAPD:          1;	/* bit1 */
        FIELD F_GPIO_5vS5:          1;	/* bit2 */
        FIELD F_GPIO_Pltrst:        1;	/* bit3 */
        FIELD F_GPIO_SusB:          1;	/* bit4 */
        FIELD F_GPIO_SusC:          1;	/* bit5 */
        FIELD F_GPIO_VerbReady:     1;	/* bit6 */
        FIELD F_GPIO_Valid:         1;	/* bit7 */
    } bit;
}U_MCU_GPIO_STS;
#define uMCU_GPIO_State         (*((U_MCU_GPIO_STS *)(OEMRAM11+0x91)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define	u8MCU_RetryCount 		ECMEM_U8(OEMRAM11+0x92)
#define	u8Flash_Part_Id 		ECMEM_U8(OEMRAM11+0x94)
#define	u8Flash_Write_Cmd 		ECMEM_U8(OEMRAM11+0x95)
#define	u8Flash_Read_Cmd 		ECMEM_U8(OEMRAM11+0x96)
#define	u8Flash_Erase_Cmd 		ECMEM_U8(OEMRAM11+0x97)
#define	u16Flash_Erase_Size		ECMEM_U16(OEMRAM11+0x98)
#define	u16Flash_Total_Block	ECMEM_U16(OEMRAM11+0x9A)

typedef struct _MCU_DATA
{
	UINT8   u8BIOS_Checksum;
    UINT8   u8MCU_Checksum;
    UINT16  u16BIOS_FW_Size;
    UINT16  u16MCU_FW_Size;
    UINT8   u8MCU_Rom_Ver[6];
    UINT8   u8MCU_Ver[6];
} U_MCU_DATA;
#define uMCU_Data               (*((U_MCU_DATA * )(OEMRAM11+0x9C)))
#define	bBIOS_R0_ChkSum			uMCU_Data.u8BIOS_Checksum
#define	bMcu_R0_ChkSum 			uMCU_Data.u8MCU_Checksum
#define	wBIOS_R0_Len 			uMCU_Data.u16BIOS_FW_Size
#define	wMcu_R0_Len 			uMCU_Data.u16MCU_FW_Size
#define	MCU_Fw_Rom_Ver 			uMCU_Data.u8MCU_Rom_Ver
#define	MCU_Fw_Ver	 			uMCU_Data.u8MCU_Ver

#define	u8MCU_DBG3 				ECMEM_U8(OEMRAM11+0xAE)
#define	u8MCU_DBG4 				ECMEM_U8(OEMRAM11+0xAF)
#endif //ITEMCU_UPDATE_SUPPORT


#if (IO8013_SUPPORT)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _IO_STATUS0
{
    UINT8 byte;
    struct
    {
        FIELD F_IO_InitOK:      1;	/* bit0 */
        FIELD F_IO_InitFail:    1;	/* bit1 */
        FIELD reserved:         5;	/* bit[6:2] */
        FIELD F_IO_Stop:        1;	/* bit7 */
    } bit;
}U_IO_STATUS0;
#define uIO_Status0             (*((U_IO_STATUS0 *)(OEMRAM11+0xB0)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8IO_KeyRead             ECMEM_U8(OEMRAM11+0xB1)
#define u8IO_Key_Status2          ECMEM_U8(OEMRAM11+0xB2)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _IO_GPIOCTRL0
{
    UINT8 byte;
    struct
    {
        FIELD F_IO_IAP_BOOT_STATUS_ON:  1;	/* bit0 */
        FIELD reserved:                 2;	/* bit[2:1] */
        FIELD F_IO_ISP_BOOT_CTRL_ON:    1;	/* bit3 */
        FIELD reserved4:                4;	/* bit[7:4] */
    } bit;
}U_IO_GPIOCTRL0;
#define uIO_GPIO_Get_Reg0          (*((U_IO_GPIOCTRL0 *)(OEMRAM11+0xB3)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _IO_GPIOCTRL1
{
    UINT8 byte;
    struct
    {
        FIELD F_IO_TP_LED_ON:       1;	/* bit0 */
        FIELD reserved:             1;	/* bit1 */
        FIELD F_IO_PWM_Output_EN:   1;	/* bit2 */
        FIELD F_IO_PANEL_RESET_ON:  1;	/* bit3 */
        FIELD F_IO_KB_GPO1_ON:      1;	/* bit4 */
        FIELD F_IO_MCU_RESET_ON:    1;	/* bit5 */
        FIELD reserved4:            2;	/* bit[7:6] */
    } bit;
}U_IO_GPIOCTRL1;
#define uIO_GPIO_Get_Reg1          (*((U_IO_GPIOCTRL1 *)(OEMRAM11+0xB4)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _IO_GPIOCTRL0WR
{
    UINT8 byte;
    struct
    {
        FIELD F_IO_IAP_BOOT_STATUS_ON:  1;	/* bit0 */
        FIELD reserved:                 2;	/* bit[2:1] */
        FIELD F_IO_ISP_BOOT_CTRL_ON:    1;	/* bit3 */
        FIELD reserved4:                4;	/* bit[7:4] */
    } bit;
}U_IO_GPIOCTRL0WR;
#define uIO_GPIO_Set_Reg0       (*((U_IO_GPIOCTRL0WR *)(OEMRAM11+0xB5)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _IO_GPIOCTRL1WR
{
    UINT8 byte;
    struct
    {
        FIELD F_IO_TP_LED_ON:       1;	/* bit0 */
        FIELD reserved:             1;	/* bit1 */
        FIELD F_IO_PWM_Output_EN:   1;	/* bit2 */
        FIELD F_IO_PANEL_RESET_ON:  1;	/* bit3 */
        FIELD F_IO_KB_GPO1_ON:      1;	/* bit4 */
        FIELD F_IO_MCU_RESET_ON:    1;	/* bit5 */
        FIELD reserved6:            2;	/* bit[7:6] */
    } bit;
}U_IO_GPIOCTRL1WR;
#define uIO_GPIO_Set_Reg1       (*((U_IO_GPIOCTRL1WR *)(OEMRAM11+0xB6)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8IO_delayTimer0          ECMEM_U8(OEMRAM11+0xB7)
#define u8IO_delayTimer1          ECMEM_U16(OEMRAM11+0xB8)

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _GPI_PIN_STATUS
{
    UINT8 byte;
    struct
    {
        FIELD GPI0_WWAN_DET:        1;	/* bit0 */
        FIELD reserved:             4;	/* bit[4:1] */
        FIELD GPI5_DISABLE_KB:      1;	/* bit5 */
        FIELD reserved:             2;	/* bit[7:6] */
    } bit;
}U_GPI_PIN_STATUS;
#define uGPI_PIN_STATUS         (*((U_GPI_PIN_STATUS *)(OEMRAM11+0xBA)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _GPO_PIN_STATUS
{
    UINT8 byte;
    struct
    {
        FIELD reserved:             1;	/* bit0 */
        FIELD GPO1_WWAN_PWR_OFF:    1;	/* bit1 */
        FIELD GPO2_ISH_PWR_OFF:     1;	/* bit2 */
        FIELD GPO3_TP_DISABLE:      1;	/* bit3 */
        FIELD GPO4_CAPSLED:         1;	/* bit4 */
        FIELD reserved5: 	        1;	/* bit5 */
        FIELD GPO6_TS_OFF:          1;	/* bit6 */
        FIELD GPO7_TS_RST:          1;	/* bit7 */
    } bit;
}U_GPO_PIN_STATUS;
#define uGPO_PIN_STATUS         (*((U_GPO_PIN_STATUS *)(OEMRAM11+0xBB)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define u8bGPO_Pin_Status_Mirror  ECMEM_U8(OEMRAM11+0xBC)
#define u8IO_DBG                ECMEM_U8(OEMRAM11+0xBD)
#endif // IO8013_SUPPORT

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
typedef volatile union _SHUTTER_CTRL
{
    UINT8 byte;
    struct
    {
        FIELD F_CamOff:         1;	/* bit0 */
        FIELD F_CamResend: 	    1;	/* bit1 */
        FIELD reserved: 	    6;	/* bit[7:2] PFT slave address*/
    } bit;
}U_SHUTTER_CTRL;
#define uShutter_Ctrl           (*((U_SHUTTER_CTRL *)(OEMRAM11+0xD0)))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

#define	u8Shutter_Gatting_Time	ECMEM_U8(OEMRAM11+0xD1)

//*******************************************************************************
//-------------------------------------------------------------------------------
//  0x9200-0x92FF   OEM RAM 12
//-------------------------------------------------------------------------------
//*******************************************************************************
#if (BAT_CSP_SUPPORT)
/*
 * uBIOS_R0_data Location OEMRAM13+0x00 - OEMRAM13+0xFF
 */
typedef struct _BAT_CSP_ExtInfo
{
	UINT8   u8Data_Buf[28];
} U_BAT_CSP_ExtInfo;
#define uBAT_CSP_ExtInfo        (*((U_BAT_CSP_ExtInfo * )(OEMRAM12+0x00)))
#define	BatCSPExtInfo			uBAT_CSP_ExtInfo.u8Data_Buf
#endif

#ifdef HP_CONNECTEDSTANDBY
#define u8ECPowerDown_CurrentMode		ECMEM_U8(OEMRAM12+0x20)
#define u8KernelDelay_PowerDownMode		ECMEM_U8(OEMRAM12+0x21)
#define u8ECPowerDown_PeriodWakeUpTime	ECMEM_U8(OEMRAM12+0x22)
#define u8EC_CSEntry_Delay 				ECMEM_U8(OEMRAM12+0x23)
#define u8OEMDelay_PowerDownMode		ECMEM_U16(OEMRAM12+0x24)
#endif /*HP_CONNECTEDSTANDBY*/


/*0xB0-0xFF for SMBus utility */
#define u8EC_SMBusFlag1			ECMEM_U8(OEMRAM12+0xB0)
#define u8EC_SMBusFlag2			ECMEM_U8(OEMRAM12+0xB1)
#define u8EC_SMBusFlag3			ECMEM_U8(OEMRAM12+0xB2)
#define u8EC_SMBusFlag4			ECMEM_U8(OEMRAM12+0xB3)
#define DB_S    BIT0
#define DB_R    BIT1
#define DB_RB   BIT2
#define DB_WB   BIT3
#define DB_RW   BIT4
#define DB_WW   BIT5
#define DB_RBB  BIT6
#define DB_WBB  BIT7

#define u8EC_SMBusAddr			ECMEM_U8(OEMRAM12+0xB4)
#define u8EC_SMBusCmd			ECMEM_U8(OEMRAM12+0xB5)
#define u8EC_SMBusBCount		ECMEM_U8(OEMRAM12+0xB6)
#define u8EC_SMBusAck1			ECMEM_U8(OEMRAM12+0xB7)
#define u8EC_SMBusACDID			ECMEM_U8(OEMRAM12+0xB8)
#define u8SMbus_Byte_Count		ECMEM_U8(OEMRAM12+0xB9)

#define SMBus1_BlockPtr2        ECMEM_PU32(OEMRAM12+0xC0)
#define SMBus2_BlockPtr2        ECMEM_PU32(OEMRAM12+0xC4)
#define SMBus3_BlockPtr2        ECMEM_PU32(OEMRAM12+0xC8)
#define SMBus4_BlockPtr2        ECMEM_PU32(OEMRAM12+0xCC)
#define SMBus1_BlockPtr			ECMEM_PU32(OEMRAM12+0xD0)
#define SMBus2_BlockPtr			ECMEM_PU32(OEMRAM12+0xD4)
#define SMBus3_BlockPtr			ECMEM_PU32(OEMRAM12+0xD8)
#define SMBus4_BlockPtr			ECMEM_PU32(OEMRAM12+0xDC)

typedef struct _EC_SMBus
{
    UINT8 u8Data_Buf[32];
}U_EC_SMBus;
#define uEC_SMBus               (*((U_EC_SMBus *)(OEMRAM12+0xE0)))
#define DB_SMBusData			uEC_SMBus.u8Data_Buf

//*******************************************************************************
//-------------------------------------------------------------------------------
//  0x9300-0x93FF   OEM RAM 13
//-------------------------------------------------------------------------------
//*******************************************************************************
#if (ITEMCU_UPDATE_SUPPORT)
/*
 * uBIOS_R0_data Location OEMRAM13+0x00 - OEMRAM13+0xFF
 */
typedef struct _BIOS_R0_Data
{
	UINT8   u8Data_Buf[256];
} U_BIOS_R0_Data;
#define uBIOS_R0_data           (*((U_BIOS_R0_Data *)(OEMRAM13+0x00)))
#define	BIOSR0Data				uBIOS_R0_data.u8Data_Buf
#endif
//*******************************************************************************
//-------------------------------------------------------------------------------
//  0x9400-0x94FF   OEM RAM 14
//-------------------------------------------------------------------------------
//*******************************************************************************
/*
 * uI2C_Ch_Data_Buf Location OEMRAM14+0x00 - OEMRAM14+0xFF
 */
typedef struct _I2C_CH_DATA_BUF
{
	UINT8   u8Ch1_Rd_Buf[32];
	UINT8   u8Ch1_Wr_Buf[32];
	UINT8   u8Ch2_Rd_Buf[32];
	UINT8   u8Ch2_Wr_Buf[32];
	UINT8   u8Ch3_Rd_Buf[32];
	UINT8   u8Ch3_Wr_Buf[32];
	UINT8   u8Ch4_Rd_Buf[32];
	UINT8   u8Ch4_Wr_Buf[32];
} U_I2C_CH_DATA_BUF;
#define uI2C_Ch_Data_Buf        (*((U_I2C_CH_DATA_BUF *)(OEMRAM14+0x00)))
#define i2C_Ch1RdBuf         	uI2C_Ch_Data_Buf.u8Ch1_Rd_Buf
#define i2C_Ch1WrBuf	        uI2C_Ch_Data_Buf.u8Ch1_Wr_Buf
#define i2C_Ch2RdBuf	        uI2C_Ch_Data_Buf.u8Ch2_Rd_Buf
#define i2C_Ch2WrBuf	        uI2C_Ch_Data_Buf.u8Ch2_Wr_Buf
#define i2C_Ch3RdBuf         	uI2C_Ch_Data_Buf.u8Ch3_Rd_Buf
#define i2C_Ch3WrBuf         	uI2C_Ch_Data_Buf.u8Ch3_Wr_Buf
#define i2C_Ch4RdBuf         	uI2C_Ch_Data_Buf.u8Ch4_Rd_Buf
#define i2C_Ch4WrBuf         	uI2C_Ch_Data_Buf.u8Ch4_Wr_Buf

//*******************************************************************************
//-------------------------------------------------------------------------------
//  0x9500-0x95FF   OEM RAM 15
//-------------------------------------------------------------------------------
//*******************************************************************************
/*
 * Ram_Debug_Buffer Location OEMRAM15+0x00 - OEMRAM15+0xEF
 */
typedef struct _RAM_DBG_Data
{
	UINT8   u8Ram_Buf[255];
} U_RAM_DBG_Data;
#define uRam_Debug_Data         (*((U_RAM_DBG_Data *)(OEMRAM15+0x00)))
#define DEBUG_RAM            	uRam_Debug_Data.u8Ram_Buf
#define u8Debug_Ram_Index		ECMEM_U8(OEMRAM15+0xFF)

//*******************************************************************************
//-------------------------------------------------------------------------------
//  0x9600-0x96FF   OEM RAM 16
//-------------------------------------------------------------------------------
//*******************************************************************************
/*
 * SPIBuffer Location OEMRAM16+0x00 - OEMRAM16+0xFF
 * SPIBuffer[256]  256 bytes SPI read/write buffer
 */
typedef struct _SPI_Data
{
	UINT8   u8Data_Buf[256];
} U_SPI_Data;
#define uSPI_Data               (*((U_SPI_Data *)(OEMRAM16+0x00)))
#define SPIBuffer     			uSPI_Data.u8Data_Buf

//*******************************************************************************
//-------------------------------------------------------------------------------
//  0x9700-0x97FF   OEM RAM 17
//-------------------------------------------------------------------------------
//*******************************************************************************
/*
 * uFan_Error_Log Location OEMRAM17+0x00 - OEMRAM17+0x8F
 */
typedef struct _FAN_ERROR_LOG
{
	UINT8   u8Fan_Sts_Log[16];
	UINT16  u16Fan1_Tach_Set[16];
	UINT16  u16Fan1_Tach_Get[16];
	UINT16  u16Fan2_Tach_Set[16];
	UINT16  u16Fan2_Tach_Get[16];
} U_FAN_ERROR_LOG;
#define uFan_Error_Log          (*((U_FAN_ERROR_LOG *)(OEMRAM17+0x00)))
#define FanStatusLog			uFan_Error_Log.u8Fan_Sts_Log
#define Fan1TachSet				uFan_Error_Log.u16Fan1_Tach_Set
#define Fan1TachRead			uFan_Error_Log.u16Fan1_Tach_Get
#define Fan2TachSet				uFan_Error_Log.u16Fan2_Tach_Set
#define Fan2TachRead			uFan_Error_Log.u16Fan2_Tach_Get


#if ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE == MULTI_PD))
#if (TYPEC_PD_TYPE & TI_PD)
#if (HP_ALT_MODE_SUPPORT)

typedef struct _TiPD_Data
{
    UINT8 u8VW_MSG_Count[2];        /* TI_wrVWire_MSG_CNT[2] : 0x17A0-0x17A1 */
    UINT8 u8VW_MSG_Buf[64];         /* TI_wrVWire_MSG[2][32] : 0x17A2-0x17E1 */
    UINT8 u8VDMs_Cmd2_Count[2];     /* TI_VDMs_CMD2_CNT[2]   : 0x17E2-0x17E3 */
    UINT8 u8VDMs_Cmd2[12];          /* TI_VDMs_CMD2[2][6]    : 0x17E4-0x17EF */
}U_TiPD_Data;
#define uTiPD_Data              (*((U_TiPD_Data *)(OEMRAM17+0xA0)))

#define TI_wrVWire_MSG_Len		32
#define TI_VDMs_CMD2_Len		6
#define TI_wrVWire_MSG_CNT 		uTiPD_Data.u8VW_MSG_Count
#define TI_wrVWire_MSG 			uTiPD_Data.u8VW_MSG_Buf
#define TI_VDMs_CMD2_CNT   		uTiPD_Data.u8VDMs_Cmd2_Count
#define TI_VDMs_CMD2    		uTiPD_Data.u8VDMs_Cmd2

#endif /* (HP_ALT_MODE_SUPPORT) */
#endif /* (TYPEC_PD_TYPE & TI_PD) */
#endif /* ((TYPEC_PD_SUPPORT) && (TYPEC_PD_TYPE == MULTI_PD)) */
//*******************************************************************************
//-------------------------------------------------------------------------------
//  0x9800-0x98FF   OEM RAM 18
//-------------------------------------------------------------------------------
//*******************************************************************************
/*
 * uI2C_Data_Buf Location OEMRAM18+0x00 - OEMRAM18+0x3F
 */
typedef struct _I2C_DATA_BUF
{
	UINT8   u8I2C_Wr_Buf[32];
	UINT8   u8I2C_Rd_Buf[32];
} U_I2C_DATA_BUF;
#define uI2C_Data_Buf           (*((U_I2C_DATA_BUF *)(OEMRAM18+0x00)))
#define I2C_WR_BUFFER           uI2C_Data_Buf.u8I2C_Wr_Buf
#define I2C_RD_BUFFER           uI2C_Data_Buf.u8I2C_Rd_Buf

//#define ITempW01                ECMEM_U16(OEMRAM18+0x80)
#define ITempW02                ECMEM_U16(OEMRAM18+0x82)
#define ITempDW1                ECMEM_U32(OEMRAM18+0x84)
#define ITempDW2                ECMEM_U32(OEMRAM18+0x88)






typedef struct _ITE_SIGN
{
	UINT8   u8Data_Buf[16];
} U_ITE_SIGN;
#define uITE_SIGN               (*((U_ITE_SIGN *)(OEMRAM18+0xF0)))
#define ITE_SIGN_16B            uITE_SIGN.u8Data_Buf
//*******************************************************************************
//-------------------------------------------------------------------------------
//  0x9900-0x99FF   OEM RAM 19
//-------------------------------------------------------------------------------
//*******************************************************************************



//*******************************************************************************
//-------------------------------------------------------------------------------
//  0x9A00-0x9AFF   OEM RAM 1A
//-------------------------------------------------------------------------------
//*******************************************************************************


//*****************************************************************************
//-----------------------------------------------------------------------------
//  0x9A00-0x9AFF   OEM RAM 1C
//-----------------------------------------------------------------------------
//*****************************************************************************
/*
 * uMsg_Info Location OEMRAM1C+0x00 - OEMRAM1F+0xFF
 */
typedef struct _MSG_INFO
{
	UINT8   u8Msg_Index[512];
	UINT8   u8Msg_Data[512];
} U_MSG_INFO;
#define uMsg_Info               (*((U_MSG_INFO *)(OEMRAM1C+0x00)))
#define MSG_INDEX               uMsg_Info.u8Msg_Index
#define MSG_DATA                uMsg_Info.u8Msg_Data
#define MSG_RAM_LEN             512



//-----------------------------------------------------------------------------
#endif  //OEM_MEMORY_H
/*-----------------------------------------------------------------------------
 * End of OEM_MEMORY.H */

