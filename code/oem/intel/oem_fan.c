/*
 * TITLE: OEM_FAN.C - Fan Device Manager
 *
 * Copyright (c) 2023- , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */
/* Include all header file */
#include "..\include.h"
#include "oem_include.h"
#include "FanTab.h"

/*
 * Local Parameter Process Definition
 */
#define DEBUG_EC_FAN			FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC_FAN)
	#define ECFAN_RamDebug(x)		RamDebug(x)
#else
	#define ECFAN_RamDebug(x)   	{}
#endif


#define NUM_FAN_FAIL_CHECK 15

const UINT8 GSTemp_CoolerTb[5]= {5,5,5,5,5};
const UINT8 GSTemp_CoolerTb_Y63[5]= {3,3,3,3,3};
const UINT8 GSTemp_QuieterTb[5]= {10,10,7,4,1};

/*
 * Smart Fan control table setting
 */
const sthermalVars asthermalVarsTable01[]=
{
	{ &u8CPUTbl_Fan1On_Step1,  &u8CPUTbl_Fan1Off_Step1, &u8VGATbl_Fan1On_Step1, &u8VGATbl_Fan1Off_Step1, &u8CPUTbl_Fan1RPM_Step1, &u8VGATbl_Fan1RPM_Step1   },  // Level 0
	{ &u8CPUTbl_Fan1On_Step2,  &u8CPUTbl_Fan1Off_Step2, &u8VGATbl_Fan1On_Step2, &u8VGATbl_Fan1Off_Step2, &u8CPUTbl_Fan1RPM_Step2, &u8VGATbl_Fan1RPM_Step2   },  // Level 1
	{ &u8CPUTbl_Fan1On_Step3,  &u8CPUTbl_Fan1Off_Step3, &u8VGATbl_Fan1On_Step3, &u8VGATbl_Fan1Off_Step3, &u8CPUTbl_Fan1RPM_Step3, &u8VGATbl_Fan1RPM_Step3   },  // Level 2
	{ &u8CPUTbl_Fan1On_Step4,  &u8CPUTbl_Fan1Off_Step4, &u8VGATbl_Fan1On_Step4, &u8VGATbl_Fan1Off_Step4, &u8CPUTbl_Fan1RPM_Step4, &u8VGATbl_Fan1RPM_Step4   },  // Level 3
	{ &u8CPUTbl_Fan1On_Step5,  &u8CPUTbl_Fan1Off_Step5, &u8VGATbl_Fan1On_Step5, &u8VGATbl_Fan1Off_Step5, &u8CPUTbl_Fan1RPM_Step5, &u8VGATbl_Fan1RPM_Step5   },  // Level 4
	{ &u8CPUTbl_Fan1On_Step6,  &u8CPUTbl_Fan1Off_Step6, &u8VGATbl_Fan1On_Step6, &u8VGATbl_Fan1Off_Step6, &u8CPUTbl_Fan1RPM_Step6, &u8VGATbl_Fan1RPM_Step6   },  // Level 5
	{ &u8CPUTbl_Fan1On_Step7,  &u8CPUTbl_Fan1Off_Step7, &u8VGATbl_Fan1On_Step7, &u8VGATbl_Fan1Off_Step7, &u8CPUTbl_Fan1RPM_Step7, &u8VGATbl_Fan1RPM_Step7   },  // Level 6
	{ &u8CPUTbl_Fan1On_Step8,  &u8CPUTbl_Fan1Off_Step8, &u8VGATbl_Fan1On_Step8, &u8VGATbl_Fan1Off_Step8, &u8CPUTbl_Fan1RPM_Step8, &u8VGATbl_Fan1RPM_Step8   },  // Level 7
	{ &u8CPUTbl_Fan1On_Step9,  &u8CPUTbl_Fan1Off_Step9, &u8VGATbl_Fan1On_Step9, &u8VGATbl_Fan1Off_Step9, &u8CPUTbl_Fan1RPM_Step9, &u8VGATbl_Fan1RPM_Step9   },  // Level 8
	{ &u8CPUTbl_Fan1On_Step10, &u8CPUTbl_Fan1Off_Step10,&u8VGATbl_Fan1On_Step10,&u8VGATbl_Fan1Off_Step10,&u8CPUTbl_Fan1RPM_Step10,&u8VGATbl_Fan1RPM_Step10  },  // Level 9
	{ &u8CPUTbl_Fan1On_Step11, &u8CPUTbl_Fan1Off_Step11,&u8VGATbl_Fan1On_Step11,&u8VGATbl_Fan1Off_Step11,&u8CPUTbl_Fan1RPM_Step11,&u8VGATbl_Fan1RPM_Step11  },  // Level 10
	{ &u8CPUTbl_Fan1On_Step12, &u8CPUTbl_Fan1Off_Step12,&u8VGATbl_Fan1On_Step12,&u8VGATbl_Fan1Off_Step12,&u8CPUTbl_Fan1RPM_Step12,&u8VGATbl_Fan1RPM_Step12  },  // Level 11
};

const sthermalVars asthermalVarsTable02[]=
{
	{ &u8CPUTbl_Fan2On_Step1,  &u8CPUTbl_Fan2Off_Step1, &u8VGATbl_Fan2On_Step1,  &u8VGATbl_Fan2Off_Step1, &u8CPUTbl_Fan2RPM_Step1, &u8VGATbl_Fan2RPM_Step1   },  // Level 0
	{ &u8CPUTbl_Fan2On_Step2,  &u8CPUTbl_Fan2Off_Step2, &u8VGATbl_Fan2On_Step2,  &u8VGATbl_Fan2Off_Step2, &u8CPUTbl_Fan2RPM_Step2, &u8VGATbl_Fan2RPM_Step2   },  // Level 1
	{ &u8CPUTbl_Fan2On_Step3,  &u8CPUTbl_Fan2Off_Step3, &u8VGATbl_Fan2On_Step3,  &u8VGATbl_Fan2Off_Step3, &u8CPUTbl_Fan2RPM_Step3, &u8VGATbl_Fan2RPM_Step3   },  // Level 2
	{ &u8CPUTbl_Fan2On_Step4,  &u8CPUTbl_Fan2Off_Step4, &u8VGATbl_Fan2On_Step4,  &u8VGATbl_Fan2Off_Step4, &u8CPUTbl_Fan2RPM_Step4, &u8VGATbl_Fan2RPM_Step4   },  // Level 3
	{ &u8CPUTbl_Fan2On_Step5,  &u8CPUTbl_Fan2Off_Step5, &u8VGATbl_Fan2On_Step5,  &u8VGATbl_Fan2Off_Step5, &u8CPUTbl_Fan2RPM_Step5, &u8VGATbl_Fan2RPM_Step5   },  // Level 4
	{ &u8CPUTbl_Fan2On_Step6,  &u8CPUTbl_Fan2Off_Step6, &u8VGATbl_Fan2On_Step6,  &u8VGATbl_Fan2Off_Step6, &u8CPUTbl_Fan2RPM_Step6, &u8VGATbl_Fan2RPM_Step6   },  // Level 5
	{ &u8CPUTbl_Fan2On_Step7,  &u8CPUTbl_Fan2Off_Step7, &u8VGATbl_Fan2On_Step7,  &u8VGATbl_Fan2Off_Step7, &u8CPUTbl_Fan2RPM_Step7, &u8VGATbl_Fan2RPM_Step7   },  // Level 6
	{ &u8CPUTbl_Fan2On_Step8,  &u8CPUTbl_Fan2Off_Step8, &u8VGATbl_Fan2On_Step8,  &u8VGATbl_Fan2Off_Step8, &u8CPUTbl_Fan2RPM_Step8, &u8VGATbl_Fan2RPM_Step8   },  // Level 7
	{ &u8CPUTbl_Fan2On_Step9,  &u8CPUTbl_Fan2Off_Step9, &u8VGATbl_Fan2On_Step9,  &u8VGATbl_Fan2Off_Step9, &u8CPUTbl_Fan2RPM_Step9, &u8VGATbl_Fan2RPM_Step9   },  // Level 8
	{ &u8CPUTbl_Fan2On_Step10, &u8CPUTbl_Fan2Off_Step10,&u8VGATbl_Fan2On_Step10, &u8VGATbl_Fan2Off_Step10,&u8CPUTbl_Fan2RPM_Step10,&u8VGATbl_Fan2RPM_Step10  },  // Level 9
	{ &u8CPUTbl_Fan2On_Step11, &u8CPUTbl_Fan2Off_Step11,&u8VGATbl_Fan2On_Step11, &u8VGATbl_Fan2Off_Step11,&u8CPUTbl_Fan2RPM_Step11,&u8VGATbl_Fan2RPM_Step11  },  // Level 10
	{ &u8CPUTbl_Fan2On_Step12, &u8CPUTbl_Fan2Off_Step12,&u8VGATbl_Fan2On_Step12, &u8VGATbl_Fan2Off_Step12,&u8CPUTbl_Fan2RPM_Step12,&u8VGATbl_Fan2RPM_Step12  },  // Level 11
};

#ifdef UART_DEBUG
/*
 * UART Message : Fan1 Speed
 */
void UartMsg_Fan1_RPM(WORD Value)
{
	if ((IS_MASK_SET(u8Uart_Msg_Device,Msg_Fan)) && (SystemNotS5))
	{
		my_print2(0,"Fan1_RPM:  %d \n\r ",Value);
	}
}

/*
 * UART Message : Fan2 Speed
 */
void UartMsg_Fan2_RPM(WORD Value)
{
	if ((IS_MASK_SET(u8Uart_Msg_Device,Msg_Fan)) && (SystemNotS5))
	{
		my_print2(0,"Fan2_RPM:  %d \n\r ",Value);
	}
}
#endif

/*
 * Ajust the PWM output of Fan1 value according to the argument fan_pwm
 */
void SetFan1Value(UINT8 fan_pwm)
{
	u8CPU_Fan_Value = fan_pwm;
	PWM_Fan1Value = fan_pwm;
}

/*
 * Ajust the PWM output of Fan2 value according to the argument fan_pwm
 */
void SetFan2Value(UINT8 fan_pwm)
{
	u8GPU_Fan_Value = fan_pwm;
	PWM_Fan2Value = fan_pwm;
}

/*
 * Setup Fan speed to backward support application and bios
 */
void SetFan1Speed(UINT16 fan1_speed)
{
	u16Fan1_RPM = fan1_speed;
	u8Fan1RPM_L = (UINT8) fan1_speed;
	u8Fan1RPM_H = (UINT8)(fan1_speed >> 8);
}

/*
 * Setup Fan2 speed to backward support application and bios
 */
void SetFan2Speed(UINT16 fan2_speed)
{
	u16Fan2_RPM = fan2_speed;
	u8Fan2RPM_L = (UINT8) fan2_speed;
	u8Fan2RPM_H = (UINT8)(fan2_speed >> 8);
}

#if (FAN_NOISE_SIGNAL_SUPPORT)
/*
 *
 */
void FanNoiseSignal_Init(void)
{
	u8FanLevel_Last = 0xFF;
	u8Fan1_ImpactScore = 0xFF;
	u8Fan1_ImpactScore_Last = 0xFF;
	u8Fan1_ExpSpeed_Time = 0;
	u16Fan1_ExpSpeed = 0;
	u16Fan1_ExpSpeed_Last = 0;
}

/*
 *
 */
void FanNoiseSignal_Handler(void)
{
	if ((u8Fan1_ExpSpeed_Time == EXP_SPEED_CHECK_MAX_TIME)
			&& SystemIsS0
			&& IS_MASK_SET(u8Sys_Ctrl1,acpi_os))
	{
		if (u16Target_RPM1 == 0)
		{
			u8Fan1_ImpactScore = 0xFF;
		}
		else if (u16Target_RPM1 <= 2700)
		{
			u8Fan1_ImpactScore = 0x00;
		}
		else if (u16Target_RPM1 <= 3300)
		{
			u8Fan1_ImpactScore = 0x01;
		}
		else if (u16Target_RPM1 <= 3900)
		{
			u8Fan1_ImpactScore = 0x02;
		}
		else
		{
			u8Fan1_ImpactScore = 0x03;
		}

		u16Fan1_ExpSpeed_Last = u16Target_RPM1;
		u8Fan1_ImpactScore_Last = u8Fan1_ImpactScore;
		ECQEvent(Q_FAN_NOISE_SIGNAL, SCIMODE_NORMAL);
		u8Fan1_ExpSpeed_Time = 0XFF;
	}
}
#endif

/*
 * The function to decide Fan1 rpm according to the Fan_level of thermal table
 */
void Fan1ThermalManager(void)
{
	UINT8 fan_level_t = u8Fan1_Level; /* 0x536 */
	/*
	 * Get temperature of CPU !!
	 */
	u8CPU_Fan_Temp = u8CPU_temp;

	if (u8CPU_Dbg_Temp != 0)  	/* 0x53A */
	{
		u8CPU_Fan_Temp = u8CPU_Dbg_Temp;
	}
	else if (u8CPUFan_PWM_Diag != 0) 		/* 0x3F4 */
	{
		u8CPU_Fan_Temp = u8CPUFan_PWM_Diag;
	}

	/*
	 * Get temperature from thermistor1 !!
	 */
	if (u8Thermistor1_Dbg_Temp != 0) /* 0x3C3 */
	{
		u8Thermistor1_Temp = u8Thermistor1_Dbg_Temp;
	}

	u8Fan1_Thm_Temp = u8Thermistor1_Temp;

	/*
	 * Determine the fan level according to the CPU & thermistor temperature
	 */
	if (fan_level_t < ((sizeof(ThermalTable1_RPL_15W_UMA)/sizeof(thermal))-1))
	{
		/*
		 * check if both CPU Temperature & thermistor1 temperature reach
		 * the upward threshold !!
		 */
		if ((u8CPU_Fan_Temp > *asthermalVarsTable01[fan_level_t].Fan_On) &&
				(u8Fan1_Thm_Temp > *asthermalVarsTable01[fan_level_t].Fan_NTC_On))
		{
			fan_level_t += 1;
		}
		else
		{
			/*
			 * Check if both CPU temperature & thermistor1 temperature
			 * acheive the exception trig point !!
			 */
			if (u8Fan1_ExcepLv != 0)
			{
				if ((u8CPU_Fan_Temp > *asthermalVarsTable01[u8Fan1_ExcepLv].Fan_On)
						&& (*asthermalVarsTable01[fan_level_t].Fan_Off == 99))
				{
					fan_level_t = u8Fan1_ExcepLv + 1;
				}
			}
		}
	}

	if (fan_level_t > 0)
	{
		/*
		 * Check if both CPU temperature & thermistor1 temperature acheive
		 * the downward threshold !!
		 */
		if ((u8CPU_Fan_Temp < *asthermalVarsTable01[fan_level_t].Fan_Off) &&
				(u8Fan1_Thm_Temp < *asthermalVarsTable01[fan_level_t].Fan_NTC_Off))
		{
			fan_level_t -= 1;
		}
	}

	u8Fan1_Level = fan_level_t;

	/*
	 * Determine the target RPM of fan according to the fan level.
	 */
	if (fan_level_t == 0)
	{
		if IS_MASK_SET(u8Rtm_Event,fan_not_always_on)
		{
			u8Fan1_CPUTbl_RPM = 0x00;
			u8Fan2_CPUTbl_RPM = 0x00;    /* for 2nd fan; */
		}
	}
	else
	{
		u8Fan1_CPUTbl_RPM = *asthermalVarsTable01[fan_level_t].Fan1_Tar_RPM;
		u8Fan2_CPUTbl_RPM = *asthermalVarsTable01[fan_level_t].Fan2_Tar_RPM;
	}
}

/*
 * The function to decide Fan2 rpm according to the Fan_level of thermal table
 */
void Fan2ThermalManager(void)
{
	UINT8 fan_level_t = u8Fan2_Level; /* 0x537 */
	/*
	 * Get temperature of VGA !!
	 */
	u8GPU_Fan_Temp = u8GPU_Temp;

	if (u8GPU_Dbg_Temp != 0) /*0x53B*/
	{
		u8GPU_Fan_Temp = u8GPU_Dbg_Temp;
	}
	else if (u8CPUFan_PWM_Diag != 0) 		/*0x3F4*/
	{
		u8GPU_Fan_Temp = u8CPUFan_PWM_Diag;
	}

	/*
	 * Get temperature from thermistor1 !!
	 */

	if (u8Thermistor1_Dbg_Temp != 0)
	{
		u8Thermistor1_Temp = u8Thermistor1_Dbg_Temp;
	}

	/* TMs6 change to TMs6 from TM5 */
	u8GPU_Fan_THM_Temp = u8Thermistor1_Temp;

	/*
	 * Determine the fan level according to the GPU & thermistor temperature
	 */

	if (fan_level_t <
			((sizeof(ThermalTable2_RPL_15W_UMA) / sizeof(thermal)) - 1))
	{
		/*
		 * check if both GPU Temperature & thermistor temperature acheive
		 * the upward threshold !!
		 */
		if ((u8GPU_Fan_Temp > *asthermalVarsTable02[fan_level_t].Fan_On)
				&& (u8GPU_Fan_THM_Temp > *asthermalVarsTable02[fan_level_t].Fan_NTC_On))
		{
			fan_level_t += 1;
		}
		else
		{
			/*
			 * check if both GPU Temperature & thermistor temperature acheive
			 * the exception trig point !!
			 */
			if (u8Fan2_ExcepLv != 0)
			{
				if ((u8GPU_Fan_Temp > *asthermalVarsTable02[u8Fan2_ExcepLv].Fan_On)
						&& (*asthermalVarsTable02[fan_level_t].Fan_Off == 99))
				{
					fan_level_t = u8Fan2_ExcepLv + 1;
				}
			}
		}
	}

	if (fan_level_t > 0)
	{
		/*
		 * check if both GPU Temperature & thermistor temperature acheive
		 * the downward threshold !!
		 */
		if ((u8GPU_Fan_Temp < *asthermalVarsTable02[fan_level_t].Fan_Off)
				&& (u8GPU_Fan_THM_Temp < *asthermalVarsTable02[fan_level_t].Fan_NTC_Off))
		{
			fan_level_t -= 1;
		}
	}

	u8Fan2_Level = fan_level_t;

	/*
	 * Determine the target RPM of fan according to the fan level
	 */
	if (fan_level_t == 0)
	{
		if IS_MASK_SET(u8Rtm_Event,fan_not_always_on)
		{
			u8Fan1_VGATbl_RPM = 0x00;
			u8Fan2_VGATbl_RPM = 0x00;
		}
	}
	else
	{
		u8Fan1_VGATbl_RPM = *asthermalVarsTable02[fan_level_t].Fan1_Tar_RPM;
		u8Fan2_VGATbl_RPM = *asthermalVarsTable02[fan_level_t].Fan2_Tar_RPM;
	}
}

/*
 * For 1st fan contorl
 */

void Fan1MainControl(void)
{
	UINT8 fan_rpm_temp;
#ifdef HP_CONNECTEDSTANDBY

	if (u8Host_CS_Flag || u8Internal_CS_Flag)
	{
		/* system in CS mode */
		SetFan1Value(0);
		return;
	}

#endif	/* (HP_CONNECTEDSTANDBY) */
	/* Select larger one between u8Fan1_CPUTbl_RPM & u8Fan1_VGATbl_RPM */
	fan_rpm_temp = (u8Fan1_CPUTbl_RPM > u8Fan1_VGATbl_RPM) ? u8Fan1_CPUTbl_RPM : u8Fan1_VGATbl_RPM;
	u16Target_RPM1 = fan_rpm_temp * 100;
#if (FAN_NOISE_SIGNAL_SUPPORT)

	if (((fan_rpm_temp*100)-RPMACC)>u16Fan1_Speed)
#else
	if (u16Target_RPM1>u16Fan1_Speed)
#endif
	{
		if (u8CPU_Fan_Value<u8Fan_Max_Value)
		{
			if (u16Fan1_Speed==0x0000)
			{
				SetFan1Value(u8Fan_Init_Value);
			}
			else
			{
				SetFan1Value(++u8CPU_Fan_Value);
			}
		}

#if (FAN_NOISE_SIGNAL_SUPPORT)
		u8Fan1_ExpSpeed_Time = 0;
#endif
	}
	else if ((u16Target_RPM1+RPMACC)<u16Fan1_Speed)
	{
		if (u8CPU_Fan_Value>u8Fan_Min_Value)
		{
			SetFan1Value(--u8CPU_Fan_Value);
		}

#if (FAN_NOISE_SIGNAL_SUPPORT)
		u8Fan1_ExpSpeed_Time = 0;
#endif
	}

#if (FAN_NOISE_SIGNAL_SUPPORT)
	else
	{
		if (u8Fan1_ExpSpeed_Time < EXP_SPEED_CHECK_MAX_TIME)
		{
			u8Fan1_ExpSpeed_Time++;
		}
	}

#endif
}

/*
 * For 2nd fan contorl
 */

void Fan2MainControl(void)
{
	UINT8 fan_rpm_temp;
#ifdef HP_CONNECTEDSTANDBY

	if (u8Host_CS_Flag || u8Internal_CS_Flag)
	{
		/* system in CS mode */
		SetFan2Value(0);
		return;
	}

#endif
	/* Select larger one between u8Fan2_CPUTbl_RPM & u8Fan2_CPUTbl_RPM */
	fan_rpm_temp = (u8Fan2_CPUTbl_RPM > u8Fan2_VGATbl_RPM) ? u8Fan2_CPUTbl_RPM : u8Fan2_VGATbl_RPM;
	u16Target_RPM2 = fan_rpm_temp * 100;

	if (u16Target_RPM2 > u16Fan2_Speed)
	{
		if (u8GPU_Fan_Value < u8Fan_Max_Value)
		{
			if (u16Fan2_Speed == 0x0000)
			{
				SetFan2Value(u8Fan_Init_Value);
			}
			else
			{
				SetFan2Value(++u8GPU_Fan_Value);
			}
		}
	}
	else if ((u16Target_RPM2 + RPMACC) < u16Fan2_Speed)
	{
		if (u8GPU_Fan_Value>u8Fan_Min_Value)
		{
			SetFan2Value(--u8GPU_Fan_Value);
		}
	}
}

/*
 * Init. thermal table 1
 */

void InitThermalTable1(void)
{
	UINT8 index;
	index = 0x00;

	switch (u8Board_Id)
	{
	case RPL_CPU_RTK_PD_DIS:
	case RPL_CPU_CC_LOGIC_DIS:
		/* RPL-U 15W DIS */
		u8Fan1_ExcepLv = 0;
		u8Fan1_Tbl_Max = 60;			/* set Fan 1 Max RPM = 60 * 100 = 6000 */
		u8Fan2_Tbl_Max = 57;			/* set Fan 1 Max RPM = 57 * 100 = 5700 */
		/* if DIS sku!!
		 * N17 did NOT service D-Notify
		 */
		u8Thm_Dx_Threshold_H = 0;
		u8Thm_Dx_Threshold_L = 0;
		u8Local_Hot_Temp = 85;
		/* it's mean disable thermistor hot to hibernation!! */
		/* it's mean disable LID Prochot enable thermistor hot to hibernation!! */
		u8Thm_Lid_Prochot_On = 0;
		u8Thm_Lid_Prochot_Off = 0;
		u16Thm_Lid_Prochot_S4_Time = 0;
		u16Thm_Lid_Prochot_S5_Time = 0;

		while (index<(sizeof(ThermalTable1_RPL_15W_DIS)/sizeof(thermal)))
		{
			*asthermalVarsTable01[index].Fan_On=ThermalTable1_RPL_15W_DIS[index].CFan_On;
			*asthermalVarsTable01[index].Fan_Off=ThermalTable1_RPL_15W_DIS[index].CFan_Off;
			*asthermalVarsTable01[index].Fan_NTC_On=ThermalTable1_RPL_15W_DIS[index].CFan_NTC_On;
			*asthermalVarsTable01[index].Fan_NTC_Off=ThermalTable1_RPL_15W_DIS[index].CFan_NTC_Off;
			*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_RPL_15W_DIS[index].CFan1_Tar_RPM;
			*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_RPL_15W_DIS[index].CFan2_Tar_RPM;
			index++;
		}

		SET_MASK(u8Platform_Ctrl,dual_fan_active);
		break;

	case RPL_CPU_RTK_PD_UMA:
	case RPL_CPU_CC_LOGIC_UMA:
	default:

		/* RPL-P 28W/RPL-U 15W UMA */
		if (u8CPU_ID == 0x02)
		{
			/* RPL-P 28W UMA */
			u8Fan1_ExcepLv = 0;
			u8Fan1_Tbl_Max = 44;			/*	set Fan 1 Max RPM = 44 * 100 = 4400 */
			u8Fan2_Tbl_Max = 44;			/*	set Fan 1 Max RPM = 44 * 100 = 4400 */
			/* if UMA sku please set 0!! */
			u8Thm_Dx_Threshold_H = 0;
			u8Thm_Dx_Threshold_L = 0;
			u8Local_Hot_Temp = 82;
			/* it's mean disable LID Prochot enable thermistor hot to hibernation!! */
			u8Thm_Lid_Prochot_On = 80;
			u8Thm_Lid_Prochot_Off = 65;
			u16Thm_Lid_Prochot_S4_Time = 0;
			u16Thm_Lid_Prochot_S5_Time = 0;

			while (index<(sizeof(ThermalTable1_RPL_28W_UMA)/sizeof(thermal)))
			{
				*asthermalVarsTable01[index].Fan_On=ThermalTable1_RPL_28W_UMA[index].CFan_On;
				*asthermalVarsTable01[index].Fan_Off=ThermalTable1_RPL_28W_UMA[index].CFan_Off;
				*asthermalVarsTable01[index].Fan_NTC_On=ThermalTable1_RPL_28W_UMA[index].CFan_NTC_On;
				*asthermalVarsTable01[index].Fan_NTC_Off=ThermalTable1_RPL_28W_UMA[index].CFan_NTC_Off;
				*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_RPL_28W_UMA[index].CFan1_Tar_RPM;
				*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_RPL_28W_UMA[index].CFan2_Tar_RPM;
				index++;
			}
		}
		else
		{
			/* RPL-U 15W UMA */
			u8Fan1_ExcepLv = 0;
			u8Fan1_Tbl_Max = 44;			/*	set Fan 1 Max RPM = 44 * 100 = 4400 */
			u8Fan2_Tbl_Max = 44;			/*	set Fan 1 Max RPM = 44 * 100 = 4400 */
			/* if UMA sku please set 0!! */
			u8Thm_Dx_Threshold_H = 0;
			u8Thm_Dx_Threshold_L = 0;
			u8Local_Hot_Temp = 82;
			/* it's mean disable LID Prochot enable thermistor hot to hibernation!! */
			u8Thm_Lid_Prochot_On = 80;
			u8Thm_Lid_Prochot_Off = 65;
			u16Thm_Lid_Prochot_S4_Time = 0;
			u16Thm_Lid_Prochot_S5_Time = 0;

			while (index<(sizeof(ThermalTable1_RPL_15W_UMA)/sizeof(thermal)))
			{
				*asthermalVarsTable01[index].Fan_On=ThermalTable1_RPL_15W_UMA[index].CFan_On;
				*asthermalVarsTable01[index].Fan_Off=ThermalTable1_RPL_15W_UMA[index].CFan_Off;
				*asthermalVarsTable01[index].Fan_NTC_On=ThermalTable1_RPL_15W_UMA[index].CFan_NTC_On;
				*asthermalVarsTable01[index].Fan_NTC_Off=ThermalTable1_RPL_15W_UMA[index].CFan_NTC_Off;
				*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_RPL_15W_UMA[index].CFan1_Tar_RPM;
				*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_RPL_15W_UMA[index].CFan2_Tar_RPM;
				index++;
			}
		}

		CLEAR_MASK(u8Platform_Ctrl,dual_fan_active);
		break;

	case ADLN_CPU_6W_RTK_PD_UMA:
	case ADLN_CPU_6W_CC_LOGIC_UMA:
		/* ADL-N 6W */
		u8Fan1_ExcepLv = 0;
		u8Fan1_Tbl_Max = 43;			/*	set Fan 1 Max RPM = 43 * 100 = 4300 */
		u8Fan2_Tbl_Max = 43;			/*	set Fan 2 Max RPM = 43 * 100 = 4300 */
		/* if UMA sku please set 0!! */
		u8Thm_Dx_Threshold_H = 0;
		u8Thm_Dx_Threshold_L = 0;
		u8Local_Hot_Temp = 66;
		/* it's mean disable LID Prochot enable thermistor hot to hibernation!! */
		u8Thm_Lid_Prochot_On = 63;
		u8Thm_Lid_Prochot_Off = 58;
		u16Thm_Lid_Prochot_S4_Time = 0;
		u16Thm_Lid_Prochot_S5_Time = 0;

		while (index<(sizeof(ThermalTable1_ADL_N_6W_UMA)/sizeof(thermal)))
		{
			*asthermalVarsTable01[index].Fan_On=ThermalTable1_ADL_N_6W_UMA[index].CFan_On;
			*asthermalVarsTable01[index].Fan_Off=ThermalTable1_ADL_N_6W_UMA[index].CFan_Off;
			*asthermalVarsTable01[index].Fan_NTC_On=ThermalTable1_ADL_N_6W_UMA[index].CFan_NTC_On;
			*asthermalVarsTable01[index].Fan_NTC_Off=ThermalTable1_ADL_N_6W_UMA[index].CFan_NTC_Off;
			*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_ADL_N_6W_UMA[index].CFan1_Tar_RPM;
			*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_ADL_N_6W_UMA[index].CFan2_Tar_RPM;
			index++;
		}

		CLEAR_MASK(u8Platform_Ctrl,dual_fan_active);
		break;

	case ADLN_CPU_15W_RTK_PD_UMA:
	case ADLN_CPU_15W_CC_LOGIC_UMA:
		/* ADL-N 15W */
		u8Fan1_ExcepLv = 0;
		u8Fan1_Tbl_Max = 43;			/*	set Fan 1 Max RPM = 43 * 100 = 4300 */
		u8Fan2_Tbl_Max = 43;			/*	set Fan 2 Max RPM = 43 * 100 = 4300 */
		/* if UMA sku please set 0!! */
		u8Thm_Dx_Threshold_H = 0;
		u8Thm_Dx_Threshold_L = 0;
		/* it's mean disable LID Prochot enable thermistor hot to hibernation!! */
		u8Local_Hot_Temp = 90;
		u8Thm_Lid_Prochot_On = 78;
		u8Thm_Lid_Prochot_Off = 74;
		u16Thm_Lid_Prochot_S4_Time = 0;
		u16Thm_Lid_Prochot_S5_Time = 0;

		while (index<(sizeof(ThermalTable1_ADL_N_15W_UMA)/sizeof(thermal)))
		{
			*asthermalVarsTable01[index].Fan_On=ThermalTable1_ADL_N_15W_UMA[index].CFan_On;
			*asthermalVarsTable01[index].Fan_Off=ThermalTable1_ADL_N_15W_UMA[index].CFan_Off;
			*asthermalVarsTable01[index].Fan_NTC_On=ThermalTable1_ADL_N_15W_UMA[index].CFan_NTC_On;
			*asthermalVarsTable01[index].Fan_NTC_Off=ThermalTable1_ADL_N_15W_UMA[index].CFan_NTC_Off;
			*asthermalVarsTable01[index].Fan1_Tar_RPM=ThermalTable1_ADL_N_15W_UMA[index].CFan1_Tar_RPM;
			*asthermalVarsTable01[index].Fan2_Tar_RPM=ThermalTable1_ADL_N_15W_UMA[index].CFan2_Tar_RPM;
			index++;
		}

		CLEAR_MASK(u8Platform_Ctrl,dual_fan_active);
		break;
	}
}

/*
 * Init. thermal table 2
 */
void InitThermalTable2(void)
{
	UINT8 index;
	index = 0x00;
	u8Fan2_ExcepLv = 0;

	switch (u8Board_Id)
	{
	case RPL_CPU_RTK_PD_DIS:
	case RPL_CPU_CC_LOGIC_DIS:

		/* RPL-U 15W DIS */
		while (index<(sizeof(ThermalTable2_RPL_15W_DIS)/sizeof(thermal)))
		{
			*asthermalVarsTable02[index].Fan_On=ThermalTable2_RPL_15W_DIS[index].CFan_On;
			*asthermalVarsTable02[index].Fan_Off=ThermalTable2_RPL_15W_DIS[index].CFan_Off;
			*asthermalVarsTable02[index].Fan_NTC_On=ThermalTable2_RPL_15W_DIS[index].CFan_NTC_On;
			*asthermalVarsTable02[index].Fan_NTC_Off=ThermalTable2_RPL_15W_DIS[index].CFan_NTC_Off;
			*asthermalVarsTable02[index].Fan1_Tar_RPM=ThermalTable2_RPL_15W_DIS[index].CFan1_Tar_RPM;
			*asthermalVarsTable02[index].Fan2_Tar_RPM=ThermalTable2_RPL_15W_DIS[index].CFan2_Tar_RPM;
			index++;
		}

		break;

	case RPL_CPU_RTK_PD_UMA:
	case RPL_CPU_CC_LOGIC_UMA:
	default:

		/* RPL-P 28W/RPL-U 15W UMA */
		if (u8CPU_ID == 0x02)
		{
			// RPL-P 28W UMA
			while (index<(sizeof(ThermalTable2_RPL_28W_UMA)/sizeof(thermal)))
			{
				*asthermalVarsTable02[index].Fan_On=ThermalTable2_RPL_28W_UMA[index].CFan_On;
				*asthermalVarsTable02[index].Fan_Off=ThermalTable2_RPL_28W_UMA[index].CFan_Off;
				*asthermalVarsTable02[index].Fan_NTC_On=ThermalTable2_RPL_28W_UMA[index].CFan_NTC_On;
				*asthermalVarsTable02[index].Fan_NTC_Off=ThermalTable2_RPL_28W_UMA[index].CFan_NTC_Off;
				*asthermalVarsTable02[index].Fan1_Tar_RPM=ThermalTable2_RPL_28W_UMA[index].CFan1_Tar_RPM;
				*asthermalVarsTable02[index].Fan2_Tar_RPM=ThermalTable2_RPL_28W_UMA[index].CFan2_Tar_RPM;
				index++;
			}
		}
		else
		{
			/* RPL-U 15W UMA */
			while (index<(sizeof(ThermalTable2_RPL_15W_UMA)/sizeof(thermal)))
			{
				*asthermalVarsTable02[index].Fan_On=ThermalTable2_RPL_15W_UMA[index].CFan_On;
				*asthermalVarsTable02[index].Fan_Off=ThermalTable2_RPL_15W_UMA[index].CFan_Off;
				*asthermalVarsTable02[index].Fan_NTC_On=ThermalTable2_RPL_15W_UMA[index].CFan_NTC_On;
				*asthermalVarsTable02[index].Fan_NTC_Off=ThermalTable2_RPL_15W_UMA[index].CFan_NTC_Off;
				*asthermalVarsTable02[index].Fan1_Tar_RPM=ThermalTable2_RPL_15W_UMA[index].CFan1_Tar_RPM;
				*asthermalVarsTable02[index].Fan2_Tar_RPM=ThermalTable2_RPL_15W_UMA[index].CFan2_Tar_RPM;
				index++;
			}
		}

		break;

	case ADLN_CPU_6W_RTK_PD_UMA:
	case ADLN_CPU_6W_CC_LOGIC_UMA:

		/* ADL-N 6W */
		while (index<(sizeof(ThermalTable2_ADL_N_6W_UMA)/sizeof(thermal)))
		{
			*asthermalVarsTable02[index].Fan_On=ThermalTable2_ADL_N_6W_UMA[index].CFan_On;
			*asthermalVarsTable02[index].Fan_Off=ThermalTable2_ADL_N_6W_UMA[index].CFan_Off;
			*asthermalVarsTable02[index].Fan_NTC_On=ThermalTable2_ADL_N_6W_UMA[index].CFan_NTC_On;
			*asthermalVarsTable02[index].Fan_NTC_Off=ThermalTable2_ADL_N_6W_UMA[index].CFan_NTC_Off;
			*asthermalVarsTable02[index].Fan1_Tar_RPM=ThermalTable2_ADL_N_6W_UMA[index].CFan1_Tar_RPM;
			*asthermalVarsTable02[index].Fan2_Tar_RPM=ThermalTable2_ADL_N_6W_UMA[index].CFan2_Tar_RPM;
			index++;
		}

		break;

	case ADLN_CPU_15W_RTK_PD_UMA:
	case ADLN_CPU_15W_CC_LOGIC_UMA:

		/* ADL-N 15W */
		while (index<(sizeof(ThermalTable2_ADL_N_15W_UMA)/sizeof(thermal)))
		{
			*asthermalVarsTable02[index].Fan_On=ThermalTable2_ADL_N_15W_UMA[index].CFan_On;
			*asthermalVarsTable02[index].Fan_Off=ThermalTable2_ADL_N_15W_UMA[index].CFan_Off;
			*asthermalVarsTable02[index].Fan_NTC_On=ThermalTable2_ADL_N_15W_UMA[index].CFan_NTC_On;
			*asthermalVarsTable02[index].Fan_NTC_Off=ThermalTable2_ADL_N_15W_UMA[index].CFan_NTC_Off;
			*asthermalVarsTable02[index].Fan1_Tar_RPM=ThermalTable2_ADL_N_15W_UMA[index].CFan1_Tar_RPM;
			*asthermalVarsTable02[index].Fan2_Tar_RPM=ThermalTable2_ADL_N_15W_UMA[index].CFan2_Tar_RPM;
			index++;
		}

		break;
	}
}

/*
 * Fan full on control
 */
void Fan1FullOn(void)
{
	SetFan1Value(u8Fan_Max_Value);
	u8Fan1_FullOn_Time = FullOnCounter;
}

void Fan2FullOn(void)
{
	SetFan2Value(u8Fan_Max_Value);
	u8Fan2_FullOn_Time = FullOnCounter;
}

/*
 * Fan full off control
 */
void Fan1FullOff(void)
{
	u16Target_RPM1 = 0x0000;
	u16Fan1_Speed = 0x0000;
	SetFan1Speed(u16Fan1_Speed);
	SetFan1Value(0);
}

void Fan2FullOff(void)
{
	u16Target_RPM2 = 0x0000;
	u16Fan2_Speed = 0x0000;
	SetFan2Speed(u16Fan2_Speed);
	SetFan2Value(0);
}

/*
 * Fan Init on control
 */
void FanInitOn(void)
{
	/*
	 * PWM fan
	 */
	u8Fan_Init_Value = PWM_FanInitValue;
	u8Fan_Max_Value = PWM_MaxOutValue;
#ifdef AMD_MODERNSTANDBY_S3

	if (!u8Host_CS_Flag)
	{
		SetFan1Value(u8Fan_Init_Value);
		SetFan2Value(u8Fan_Init_Value);
	}
	else
	{
		SetFan1Value(0x00);
		SetFan2Value(0x00);
	}

#else
	SetFan1Value(PWM_Fan1Value);
	SetFan2Value(PWM_Fan2Value);
#endif
	u8thm_Skip_Time = SkipCPUTempCnt;
	u8CPU_temp = INIT_CPU_TEMP;
	u8CPU_8S_Temp = INIT_CPU_TEMP;
	u8CPU_8S_Temp_Index = 0x00;
#if (VGA_TEMP_SENSOR_SUPPORT)
	u8GPU_Temp = InitVGATemp;
	u8GPU_AVG_Temp = InitVGATemp;
	u8CPU_Temp_Index = 0x00;
#endif

	if (IS_MASK_SET(u8Thermal_Flag,DaulCoreThermalSensor))
	{
		/*
		 * The ram for CPU core #2 Temperature
		 */
		u8CPU2_temp = INIT_CPU_TEMP;
		u8Core2_AVG_Temp = INIT_CPU_TEMP;
		u8Core2_Temp_Index = 0x00;
	}

	CpuReadPassTask();
	ClearGPUReadFailCounter();
	// CLEAR_MASK(u8Rtm_Event,fan_not_always_on);
	u8GPU_OTP_S4_Time = 0x00;
	u16GPU_OTP_S5_Time = 0x00;
	//FanTestCnt=0;
	u8IR_Fail_Time = 0;
}

/*
 * Fan Init off control
 */
void FanInitOff(void)
{
	u16Target_RPM1 = 0x0000;
	u16Target_RPM2 = 0x0000;
	u16Target_0P8_RPM1 = 0x0000;
	u16Target_0P8_RPM2 = 0x0000;
	u8Fan_QuickStart_Status = 0;
	/* Clear the number of consecutive errors */
	u8Fan_Error_Time = 0;
	/* Reset count of fan error speed status */
	u8FanSpeed_Error_Time = 0;
	SetFan1Value(0);
	SetFan2Value(0);
	u8Fan1_Level=0x00;
	u8Fan2_Level=0x00;
	u8Fan1_CPUTbl_RPM=0x00;
	u8Fan1_VGATbl_RPM=0x00;
	u8Fan2_CPUTbl_RPM=0x00;
	u8Fan2_VGATbl_RPM=0x00;
	u8CPU_temp=0x00;
	u8CPU2_temp=0x00;
	u8CPU_8S_Temp = 0x00;
	u8Core2_AVG_Temp = 0x00;
#if (VGA_TEMP_SENSOR_SUPPORT)
	u8GPU_Temp = 0x00;
	u8GPU_AVG_Temp = 0x00;
#endif
	u8CPU_Temp_Last=0x00;
	u8System_Temp=0x00;
	u8CPU_TjMax = 0x00;
	u8CPU_TjMax_Read_Time = 0x00;
	u8IR_Fail_Time = 0;
	CLEAR_MASK(u8Thermal_Flag,IRSensorInitOK);
	CLEAR_MASK(u8Thermal_Flag,ReadCPUError);
	CLEAR_MASK(u8Thermal_Flag,DaulCoreThermalSensor);
	CLEAR_MASK(u8Rtm_Event,cpu_hot_to_s4);
	CLEAR_MASK(u8Rtm_Event,gpu_hot_to_s4);
	// u8Rtm_Event,Gpu2HotThrot=0;
	CLEAR_MASK(u8Uni_Status,gpu_smbus_fail);
	CLEAR_MASK(u8Uni_Status,local_sensor_fail);
#if (FAN_NOISE_SIGNAL_SUPPORT)
	FanNoiseSignal_Init();
#endif
}

/*
 * The function of get fan RPM
 */
void GetFan1Speed(void)
{
	UINT8 tach_H;
	UINT8 tach_L;
	tach_H = F1TMRR;
	tach_L = F1TLRR;

	if ((Fan1_PWM_TYPE == ALT) && (Fan1_PWM == 0))
	{
		/*
		 * Avoid the Fan tach from keeping non correct (ex: 54xx RPM)
		 * when PWM duty is 0.
		 */
		u16Fan1_Speed = 0;
	}
	else if ((tach_H!=0x00)||(tach_L!=0x00))
	{
		u16Fan1_Speed=(4312500/TACH1P/((tach_H*256) + tach_L));

		if (u16Fan1_Speed > RPM1Max)
		{
			u16Fan1_Speed = RPM1Max;
		}
	}
	else
	{
		u16Fan1_Speed=0;
	}

	if (u8CPU_Fan_Value == 0)
	{
		u16Fan1_Speed = 0;
	}

#ifdef UART_DEBUG
	UartMsg_Fan1_RPM(u16Fan1_Speed);
#endif
	SetFan1Speed(u16Fan1_Speed);
}

void GetFan2Speed(void)
{
	UINT8 tach_H;
	UINT8 tach_L;
	tach_H = F2TMRR;
	tach_L = F2TLRR;

	if ((Fan2_PWM_TYPE == ALT)&&(Fan2_PWM == 0))
	{
		/*
		 * Avoid the Fan tach from keeping non correct (ex: 54xx RPM)
		 * when PWM duty is 0.
		 */
		u16Fan2_Speed = 0;
	}
	else if ((tach_H!=0x00)||(tach_L!=0x00))
	{
		u16Fan2_Speed=(4312500/TACH1P/((tach_H*256) + tach_L));

		if (u16Fan2_Speed > RPM1Max)
		{
			u16Fan2_Speed = RPM1Max;
		}

#ifdef UART_DEBUG
		UartMsg_Fan2_RPM(u16Fan2_Speed);
#endif
	}
	else
	{
		u16Fan2_Speed=0;
	}

	if (u8GPU_Fan_Value == 0)
	{
		u16Fan2_Speed = 0;
	}

	SetFan2Speed(u16Fan2_Speed);
}



void process_fan1(void)
{
	/* for fan1 control method! */
	if (u8Set_CPU_Fan_Percent != 0xFF)
	{
		//GetFan1Speed();
		if (u16Fan1_Speed==0x0000 && u8Set_CPU_Fan_Percent)
		{
			SetFan1Value(u8Fan_Init_Value);
		}
		else
		{
			if (u8Set_CPU_Fan_Percent>100)
			{
				/* great then 100% */
				u8Set_CPU_Fan_Percent = 100;
			}
			else if (u8Set_CPU_Fan_Percent == 0)
			{
				SetFan1Value(0);
			}
			else if ((u8Set_CPU_Fan_Percent*u8Fan1_Tbl_Max)>u16Fan1_Speed)
			{
				if (u8CPU_Fan_Value<u8Fan_Max_Value)
				{
					SetFan1Value(++u8CPU_Fan_Value);
				}
			}
			else if ((u8Set_CPU_Fan_Percent*u8Fan1_Tbl_Max)<u16Fan1_Speed)
			{
				if (u8CPU_Fan_Value>u8Fan_Min_Value)
				{
					SetFan1Value(--u8CPU_Fan_Value);
				}
			}
		}

		u16Target_RPM1 = u8Set_CPU_Fan_Percent * u8Fan1_Tbl_Max;
	}
	else if (u8Fan1_Dbg_RPM==0x00)
	{
		/* In normal control mode */
		//GetFan1Speed();
		if (u8CPU_Dbg_Temp>0x00 && u8CPU_Dbg_Temp<10)
		{
			if (u8CPU_Fan_Value != 0x00)
			{
				Fan1FullOff();
			}
		}
		else if (u8CPUFan_PWM_Diag>0x00 && u8CPUFan_PWM_Diag<10)
		{
			if (u8CPU_Fan_Value != 0x00)
			{
				Fan1FullOff();
			}
		}
		else
		{
			if ((u8Fan1_CPUTbl_RPM!=0x00)||(u8Fan1_VGATbl_RPM!=0x00))
			{
				Fan1MainControl();
			}
			else
			{
				if (u8CPU_Fan_Value != 0x00)
				{
					Fan1FullOff();
				}

#if (FAN_NOISE_SIGNAL_SUPPORT)

				if (u16Fan1_ExpSpeed_Last != 0)
				{
					u8Fan1_ExpSpeed_Time = 0;
					u16Fan1_ExpSpeed_Last = 0;
				}
				else if (u8Fan1_ExpSpeed_Time < EXP_SPEED_CHECK_MAX_TIME)
				{
					u8Fan1_ExpSpeed_Time++;
				}

#endif
			}
		}
	}
	else
	{
		/* In RPM debug mode */
		//GetFan1Speed();
		if (u16Fan1_Speed==0x0000)
		{
			SetFan1Value(u8Fan_Init_Value);
		}
		else
		{
#if (FAN_NOISE_SIGNAL_SUPPORT)

			if (((u8Fan1_Dbg_RPM*100)-RPMACC)>u16Fan1_Speed)
#else
			if ((u8Fan1_Dbg_RPM*100)>u16Fan1_Speed)
#endif
			{
				if (u8CPU_Fan_Value<u8Fan_Max_Value)
				{
					SetFan1Value(++u8CPU_Fan_Value);
				}

#if (FAN_NOISE_SIGNAL_SUPPORT)
				u8Fan1_ExpSpeed_Time = 0;
#endif
			}
			else if (((u8Fan1_Dbg_RPM*100)+RPMACC)<u16Fan1_Speed)
			{
				if (u8CPU_Fan_Value>u8Fan_Min_Value)
				{
					SetFan1Value(--u8CPU_Fan_Value);
				}

#if (FAN_NOISE_SIGNAL_SUPPORT)
				u8Fan1_ExpSpeed_Time = 0;
#endif
			}

#if (FAN_NOISE_SIGNAL_SUPPORT)
			else
			{
				if (u8Fan1_ExpSpeed_Time < EXP_SPEED_CHECK_MAX_TIME)
				{
					u8Fan1_ExpSpeed_Time++;
				}
			}

#endif
		}

		u16Target_RPM1 = u8Fan1_Dbg_RPM * 100;
	}
}


void process_fan2(void)
{
	/* for fan2 control method! */
	if (u8Set_GPU_Fan_Percent != 0xFF)
	{
		//GetFan2Speed();
		if (u16Fan2_Speed==0x0000 && u8Set_GPU_Fan_Percent)
		{
			SetFan2Value(u8Fan_Init_Value);
		}
		else
		{
			if (u8Set_GPU_Fan_Percent>100)
			{
				/* great then 100% */
				u8Set_GPU_Fan_Percent = 100;
			}

			if (u8Set_GPU_Fan_Percent == 0)
			{
				SetFan2Value(0);
			}
			else if ((u8Set_GPU_Fan_Percent*u8Fan2_Tbl_Max)>u16Fan2_Speed)
			{
				if (u8GPU_Fan_Value<u8Fan_Max_Value)
				{
					SetFan2Value(++u8GPU_Fan_Value);
				}
			}
			else if ((u8Set_GPU_Fan_Percent*u8Fan2_Tbl_Max)<u16Fan2_Speed)
			{
				if (u8GPU_Fan_Value>u8Fan_Min_Value)
				{
					SetFan2Value(--u8GPU_Fan_Value);
				}
			}
		}

		u16Target_RPM2 = u8Set_GPU_Fan_Percent * u8Fan2_Tbl_Max;
	}
	else if (u8Fan2_Dbg_RPM==0x00)
	{
		/* In normal control mode */
		//GetFan2Speed();
		if (u8GPU_Dbg_Temp>0x00 && u8GPU_Dbg_Temp<10)
		{
			if (u8GPU_Fan_Value != 0x00)
			{
				Fan2FullOff();
			}
		}
		else if (u8CPUFan_PWM_Diag>0x00 && u8CPUFan_PWM_Diag<10)
		{
			if (u8GPU_Fan_Value != 0x00)
			{
				Fan2FullOff();
			}
		}
		else
		{
			if ((u8Fan2_CPUTbl_RPM!=0x00)||(u8Fan2_VGATbl_RPM!=0x00))
			{
				Fan2MainControl();
			}
			else
			{
				if (u8GPU_Fan_Value != 0x00)
				{
					Fan2FullOff();
				}
			}
		}
	}
	else
	{
		/* In RPM debug mode */
		//GetFan2Speed();
		if (u16Fan2_Speed==0x0000)
		{
			SetFan2Value(u8Fan_Init_Value);
		}
		else
		{
			if ((u8Fan2_Dbg_RPM*100)>u16Fan2_Speed)
			{
				if (u8GPU_Fan_Value<u8Fan_Max_Value)
				{
					SetFan2Value(++u8GPU_Fan_Value);
				}
			}
			else if (((u8Fan2_Dbg_RPM*100)+RPMACC)<u16Fan2_Speed)
			{
				if (u8GPU_Fan_Value>u8Fan_Min_Value)
				{
					SetFan2Value(--u8GPU_Fan_Value);
				}
			}
		}

		u16Target_RPM2 = u8Fan2_Dbg_RPM * 100;
	}

	u8Get_CPU_Fan_Percent = u16Fan1_Speed/u8Fan1_Tbl_Max;

	if (u8Get_CPU_Fan_Percent > 100)
	{
		u8Get_CPU_Fan_Percent = 100;    /* max. 100% */
	}

	u8Get_GPU_Fan_Pwecent = u16Fan2_Speed/u8Fan2_Tbl_Max;

	if (u8Get_GPU_Fan_Pwecent > 100)
	{
		u8Get_GPU_Fan_Pwecent = 100;    /* max. 100% */
	}
}


/*
 * The function of Fan Manager
 * 1. Get fan speed
 * 2. Check if the fan speed sync with the thermal table
 * 3. Adjust fan speed to meet thermal requirement
 */
void FanManager(void)
{
	GetFan1Speed();
	GetFan2Speed();
#if (EC_FAN_ALWAYS_ON_SUPPORT)

	if (u8CPU_Fan_Value != u8Fan_Max_Value)
	{
		/* fan1 one full on */
		Fan1FullOn();
	}

	if (u8GPU_Fan_Value != u8Fan_Max_Value)
	{
		/* fan2 one full on */
		Fan2FullOn();
	}

	return;
#else

	if (IS_MASK_SET(u8Bios_Option_Mode,bios_thm_mpm_mode) || IS_MASK_SET(u8Bios_Option_Mode,bios_fan_fullon))
	{
		if (u8CPU_Fan_Value != u8Fan_Max_Value)
		{
			/* fan1 one full on */
			Fan1FullOn();
		}

		if (u8GPU_Fan_Value != u8Fan_Max_Value)
		{
			/* fan2 one full on */
			Fan2FullOn();
		}
	}

#endif

	if (u8Fan1_FullOn_Time!=0x00)
	{
		u8Fan1_FullOn_Time--;
		//return;
	}
	else
	{
		process_fan1();
	}

	if (u8Fan2_FullOn_Time!=0x00)
	{
		u8Fan2_FullOn_Time--;
		//return;
	}
	else
	{
		process_fan2();
	}

#if (FAN_NOISE_SIGNAL_SUPPORT)
	FanNoiseSignal_Handler();
#endif
}

/*
 * The function of CheckFanError
 * 1. Check if any wrong fan behavior appears.
 * 2. When wrong behavior happened, record the Fan status, target RPM, real RPM.
 */
#if (HP_FAN_RUN_TIME_CHECK)
void CheckFanError(void)
{
	UINT16 Temp_RPM;
	Temp_RPM = u16Target_RPM1;
	u16Target_0P8_RPM1 = ((Temp_RPM * 80) / 100);

	if (u16Target_RPM1 == 0)
	{
		CLEAR_MASK(u8Fan_Status,Fan1_Stall);
		CLEAR_MASK(u8Fan_Status,Fan1_Not_Reach_Target_Speed);
	}
	else
	{
		if (u16Fan1_Speed == 0)
		{
			SET_MASK(u8Fan_Status,Fan1_Stall);
			CLEAR_MASK(u8Fan_Status,Fan1_Not_Reach_Target_Speed);
		}
		else
		{
			CLEAR_MASK(u8Fan_Status,Fan1_Stall);
#if (SUPPORT_FAN_90A)

			if (u16Fan1_Speed < u16Target_0P8_RPM1)
			{
				SET_MASK(u8Fan_Status,Fan1_Not_Reach_Target_Speed);
			}
			else
			{
				CLEAR_MASK(u8Fan_Status,Fan1_Not_Reach_Target_Speed);
			}

#else
			CLEAR_MASK(u8Fan_Status,Fan1_Not_Reach_Target_Speed);
#endif
		}
	}

	if (IS_SUPPORT_FAN2())
	{
		Temp_RPM = u16Target_RPM2;
		u16Target_0P8_RPM2 = ((Temp_RPM * 80)/100);

		if (u16Target_RPM2 == 0)
		{
			CLEAR_MASK(u8Fan_Status,Fan2_Stall);
			CLEAR_MASK(u8Fan_Status,Fan2_Not_Reach_Target_Speed);
		}
		else
		{
			if (u16Fan2_Speed == 0)
			{
				SET_MASK(u8Fan_Status,Fan2_Stall);
				CLEAR_MASK(u8Fan_Status,Fan2_Not_Reach_Target_Speed);
			}
			else
			{
				CLEAR_MASK(u8Fan_Status,Fan2_Stall);
#if (SUPPORT_FAN_90A)

				if (u16Fan2_Speed < u16Target_0P8_RPM2)
				{
					SET_MASK(u8Fan_Status,Fan2_Not_Reach_Target_Speed);
				}
				else
				{
					CLEAR_MASK(u8Fan_Status,Fan2_Not_Reach_Target_Speed);
				}

#else
				CLEAR_MASK(u8Fan_Status,Fan2_Not_Reach_Target_Speed);
#endif
			}
		}
	}
	else
	{
		CLEAR_MASK(u8Fan_Status,Fan2_Stall);
		CLEAR_MASK(u8Fan_Status,Fan2_Not_Reach_Target_Speed);
	}

	/* Check if fan is supposed to be running but has stalled */
	if (((u16Target_RPM1 != 0) || (u16Target_RPM2 != 0)) && (u8Fan_Status != 0))
	{
#if (SUPPORT_FAN_90A)

		/*
		 * Add Fan speed error counts is current error status indicates not
		 * reach target speed
		 */
		if (IS_MASK_SET(u8Fan_Status,Fan1_Not_Reach_Target_Speed) ||
				IS_MASK_SET(u8Fan_Status,Fan2_Not_Reach_Target_Speed))
		{
			u8FanSpeed_Error_Time++;
		}

#endif
#if (SUPPORT_FAN_ERROR_LOG)

		if ((u8Fan_Error_Time < NUM_FAN_FAIL_CHECK) && (!u8Fan_LogLock))
		{
			/*Store real time Fan_status register value*/
			FanStatusLog[u8Fan_Error_Time] = u8Fan_Status;
			Fan1TachSet[u8Fan_Error_Time] = u16Target_RPM1;
			Fan1TachRead[u8Fan_Error_Time] = u16Fan1_Speed;

			if (IS_SUPPORT_FAN2())
			{
				Fan2TachSet[u8Fan_Error_Time] = u16Target_RPM2;
				Fan2TachRead[u8Fan_Error_Time] = u16Fan2_Speed;
			}
		}

#endif

		/* If more than 15 consecutive errors, set flag to indicate fan error */
		if ((++u8Fan_Error_Time) > NUM_FAN_FAIL_CHECK)
		{
#if (SUPPORT_FAN_ERROR_LOG)

			if (!u8Fan_LogLock)
			{
				u8Fan_LogLock = TRUE;
			}

#endif
#if (DISABLE_FAN_ERRORS)
			CLEAR_MASK(u8Fan_AlertMsg,fan_msg_90a);
			CLEAR_MASK(u8Fan_AlertMsg,fan_msg_90b);
#else

			if (IS_MASK_CLEAR(u8Bios_Option_Mode,bios_thm_mpm_mode))
			{
				/* Set diagnostic flag in status byte */
				SET_MASK(u8Fan_AlertMsg,fan_msg_90b);
			}
			else
			{
				/* Clear diagnostic flag in status byte */
				CLEAR_MASK(u8Fan_AlertMsg,fan_msg_90b);
			}

#if (SUPPORT_FAN_90A)

			/* If over half error stuat indicate Fan not reach target speed */
			if (u8FanSpeed_Error_Time > (NUM_FAN_FAIL_CHECK/2))
			{
				/* Set diagnostic flag to notify BIOS */
				SET_MASK(u8Fan_AlertMsg,fan_msg_90a);
			}

#else
			/* Clear diagnostic flag in status byte */
			CLEAR_MASK(u8Fan_AlertMsg,fan_msg_90a);
#endif
#endif	/* (DISABLE_FAN_ERRORS) */
			u8Fan_Error_Time = 0;		/* Reset count of consecutive errors */
			u8FanSpeed_Error_Time = 0;	/* Reset count of fan error speed status */
		}
		else
		{
			/* Fan already stall over 3 seconds */
			if ((u8Fan_Error_Time != 0) && (u8Fan_Error_Time % 3 == 0) &&
					(IS_MASK_SET(u8Fan_Status,Fan1_Stall) || IS_MASK_SET(u8Fan_Status,Fan2_Stall)))
			{
				/* Suppose Fan in lock mode, try enable FanQuickStart function */
				u8Fan_QuickStart_Status = 0;
				SET_MASK(u8Fan_QuickStart_Status,Fan_QuickStart_Enable);
			}
		}
	}
	else
	{
		/* Clear the number of consecutive errors */
		u8Fan_Error_Time = 0;
		/* Reset count of fan error speed status */
		u8FanSpeed_Error_Time = 0;

		if ((u16Target_RPM1 != 0) || (u16Target_RPM2 != 0))
		{
			/* Ensure Fan speed error bit is clear as thermal team request */
			CLEAR_MASK(u8Fan_AlertMsg,fan_msg_90a);
			/* Ensure 90B bit is clear as thermal team request */
			CLEAR_MASK(u8Fan_AlertMsg,fan_msg_90b);
#if (SUPPORT_FAN_ERROR_LOG)

			if (!u8Fan_LogLock)
			{
				/* And Clean up current fan error logs for next logging */
				ResetFanErrorLog();
			}

#endif
		}
	}
}

#if (SUPPORT_FAN_ERROR_LOG)
/*
 * Clear reset fan error log
 */
void ResetFanErrorLog(void)
{
	UINT8 i;
	/* Clean up flags */
	u8Fan_LogLock = FALSE;

	/* Clean up stored log data */
	for (i = 0; i < NUM_FAN_FAIL_CHECK; i++)
	{
		FanStatusLog[i] = 0;
		Fan1TachSet[i] = 0;
		Fan1TachRead[i] = 0;

		if (IS_SUPPORT_FAN2())
		{
			Fan2TachSet[i] = 0;
			Fan2TachRead[i] = 0;
		}
	}

	/* Reset count of consecutive errors */
	u8Fan_Error_Time = 0;
	/* Reset count of fan error speed status */
	u8FanSpeed_Error_Time = 0;
}
#endif

/*
 *
 */
void FanQuickStart(void)
{
	if (IS_MASK_SET(u8Fan_QuickStart_Status,Fan_QuickStart_Enable))
	{
		if ((u8Fan_QuickStart_Status & 0x7F) == 0)
		{
			if (IS_MASK_SET(u8Fan_Status,Fan1_Stall))
			{
				SetFan1Value(0);
			}

			if (IS_SUPPORT_FAN2())
			{
				if (IS_MASK_SET(u8Fan_Status,Fan2_Stall))
				{
					SetFan2Value(0);
				}
			}

			u8Fan_QuickStart_Status++;
		}
		else
		{
			if (IS_MASK_SET(u8Fan_Status,Fan1_Stall))
			{
				SetFan1Value(u8Fan_Init_Value);
			}

			if (IS_SUPPORT_FAN2())
			{
				if (IS_MASK_SET(u8Fan_Status,Fan2_Stall))
				{
					SetFan2Value(u8Fan_Init_Value);
				}
			}

			u8Fan_QuickStart_Status = 0;
		}
	}
}
#endif

/*
 * Monitor local temperature of thermal sensor
 */
void MonitorLocalTemprature(void)
{
	if (u8System_Temp >= SysTooHot)
	{
		if (++u16Sys_Hot_Time > SysTooHotTimer)
		{
			/* 40sec */
			/* Reset counter */
			u16Sys_Hot_Time = 0x00;
			Oem_RequestTriggerS0S5(SC_SystemHot, TurnOffRVCC);
		}
	}
	else
	{
		/* Reset counter */
		u16Sys_Hot_Time = 0x00;
	}
}

/*
 * Monitor CPU temperature of thermal sensor (per 1 second)
 */
void MonitorCPUTemprature(void)
{
	UINT8 CPUTemperature;
	CPUTemperature = u8CPU_temp;

	if (IS_MASK_SET(u8Thermal_Flag,DaulCoreThermalSensor))
	{
		CPUTemperature = (u8CPU_temp > u8CPU2_temp) ? u8CPU_temp : u8CPU2_temp++;
	}

	if (u8CPU_Dbg_Temp)								// debug temp
	{
		/* debug temp */
		CPUTemperature = u8CPU_Dbg_Temp;
	}

	if ((CPUTemperature >= (u8CPU_TjMax - 1)) || (IS_MASK_SET(u8HP_Sys_Flag,SysVeryHot2)))
	{
		u16CPU_Hot_Time++;

		if (u16CPU_Hot_Time >= CpuTooHotTimer_LID)
		{
			/* Reset counter */
			u16CPU_Hot_Time = 0x00;

			if (IS_MASK_SET(u8HP_Sys_Flag,SysVeryHot2))
			{
				Oem_RequestTriggerS0S5(TPT_CPUHOT, TurnOffRVCC);
			}
			else
			{
				Oem_RequestTriggerS0S5(SC_CPUHOT, TurnOffRVCC);
			}
		}
		else if (u16CPU_Hot_Time >= CPUTooHotTimer_HOT)
		{
			/*Set CPU temperature to Tj_max to notify system into S4*/
			u8CPU_temp = u8CPU_TjMax;
			SET_MASK(u8Rtm_Event,cpu_hot_to_s4);;
		}
	}
	else
	{
		/* Reset counter */
		u16CPU_Hot_Time = 0x00;
		CLEAR_MASK(u8Rtm_Event,cpu_hot_to_s4);
	}
}

/*
 * Thermal temperature change Q-event
 */
void TemperaturChangeQevent(void)
{
	UINT8 CPUTemperature;
	CPUTemperature = u8CPU_temp;

	if (IS_MASK_SET(u8Thermal_Flag,DaulCoreThermalSensor))
	{
		CPUTemperature = u8CPU_temp > u8CPU2_temp ? u8CPU_temp : (u8CPU2_temp);
	}

	if (u8CPU_Temp_Last==0x00)
	{
		u8CPU_Temp_Last = CPUTemperature;
	}
	else
	{
		if (CPUTemperature < TemperatureHP)
		{
			/* if Cpu temperature < 75'C */
			if ((CPUTemperature>=(u8CPU_Temp_Last+4))||(CPUTemperature<=(u8CPU_Temp_Last-4)))
			{
				ECQEvent(Q_TEMPERATURE_CHANGE, SCIMODE_NORMAL);
				u8CPU_Temp_Last = CPUTemperature;
			}
		}
		else if (CPUTemperature >= u8CPU_TjMax)
		{
			/* if Cpu temperature >= Tjmax'C */
			ECQEvent(Q_TEMPERATURE_CHANGE, SCIMODE_NORMAL);
		}
		else if (CPUTemperature >= TemperatureTP)
		{
			/* if Cpu temperature > 85'C */
			if ((CPUTemperature>=(u8CPU_Temp_Last+1))||(CPUTemperature<=(u8CPU_Temp_Last-1)))
			{
				ECQEvent(Q_TEMPERATURE_CHANGE, SCIMODE_NORMAL);
				u8CPU_Temp_Last = CPUTemperature;
			}
		}
		else
		{
			/* if Cpu temperature <  85'C */
			if ((CPUTemperature>=(u8CPU_Temp_Last+2))||(CPUTemperature<=(u8CPU_Temp_Last-2)))
			{
				ECQEvent(Q_TEMPERATURE_CHANGE, SCIMODE_NORMAL);
				u8CPU_Temp_Last = CPUTemperature;
			}
		}
	}
}

/*
 * Read thermal IC
 */
void ReadThermalIC(void)
{
	SET_MASK(u8SMBus2_Flag2, F_Poll_Thermal_IC2);
	SET_MASK(u8SMBus2_Flag1, F_Poll_Thermal_IC1);
}

#if (IR_SENSOR_SUPPORT)
/*
 * Average IR Temperature
 */
void IRTemperatureAVGStep(UINT8 TTemp)
{
	UINT8 i;
	IR_8S_TempBuff[u8IR_8S_Index & 0x07] =TTemp;
	u8IR_8S_Index++;

	if (u8IR_8S_Index >= 0x08)
	{
		u8IR_8S_Index=0;
		wTemp1=0;

		for (i = 0; i <= 0x07; i++)
		{
			wTemp1+=IR_8S_TempBuff[i];
		}

		u8IR_8S_Temp=(UINT8)((wTemp1 >> 0x03));
		u8IR_Sensor_Temp = u8IR_8S_Temp;
	}
}
#endif

/*
 * Calculature CPU average Temperature for thermal control
 */
void CPUTemperatureAverage(UINT8 u8cpu_temp)
{
	UINT8 i;
	uCPU_Temp_Data.CPU_8S_TempBuf[u8CPU_8S_Temp_Index & 0x07] = u8cpu_temp;
	u8CPU_8S_Temp_Index = (u8CPU_8S_Temp_Index >= 0x0F)?0x08:(u8CPU_8S_Temp_Index+1);

	if (u8CPU_8S_Temp_Index >= 0x08)
	{
		/* > 8 second */
		wTemp1=0;

		for (i = 0; i <= 0x07; i++)
		{
			wTemp1+=uCPU_Temp_Data.CPU_8S_TempBuf[i];
		}

		/* The 8 second CPU average temperature */
		u8CPU_8S_Temp=(UINT8)((wTemp1 >> 0x03));
		u8CPU_temp=u8CPU_8S_Temp;

		if ((u8CPU_8S_Temp_Index % 8) == 0)
		{
			uCPU_Temp_Data.CPU_32S_TempBuf[uCPU_Temp_Data.CPU_Temp_32s_Index & 0x03] = u8CPU_8S_Temp;

			if (uCPU_Temp_Data.CPU_Temp_32s_Index & 0x01)
			{
				/*
				 * 16s average of cpu temperature
				 */
				wTemp1=0;
				wTemp1 = uCPU_Temp_Data.CPU_32S_TempBuf[uCPU_Temp_Data.CPU_Temp_32s_Index] + uCPU_Temp_Data.CPU_32S_TempBuf[uCPU_Temp_Data.CPU_Temp_32s_Index-1];
				uCPU_Temp_Data.bCPU_16S_Temp=(UINT8)((wTemp1 >> 1));
			}

			uCPU_Temp_Data.CPU_Temp_32s_Index++;

			if (uCPU_Temp_Data.CPU_Temp_32s_Index >= 4)
			{
				uCPU_Temp_Data.CPU_Temp_32s_Index=0;
				wTemp1=0;

				for (i = 0; i <= 0x03; i++)
				{
					wTemp1+=uCPU_Temp_Data.CPU_32S_TempBuf[i];
				}

				uCPU_Temp_Data.bCPU_32S_Temp=(UINT8)((wTemp1 >> 2));
				uCPU_Temp_Data.CPU_64S_TempBuf[uCPU_Temp_Data.CPU_Temp_64s_Index & 0x01] = uCPU_Temp_Data.bCPU_32S_Temp;
				uCPU_Temp_Data.CPU_Temp_64s_Index++;

				if (uCPU_Temp_Data.CPU_Temp_64s_Index >=2)
				{
					uCPU_Temp_Data.CPU_Temp_64s_Index=0;
					wTemp1=0;
					wTemp1 = uCPU_Temp_Data.CPU_64S_TempBuf[0] + uCPU_Temp_Data.CPU_64S_TempBuf[1];
					uCPU_Temp_Data.bCPU_64S_Temp = (UINT8)(wTemp1 >> 1);
				}

				/* compare 32s/8s average temperature!! */
				u8CPU_temp = ((u8CPU_8S_Temp >= uCPU_Temp_Data.bCPU_32S_Temp) ? uCPU_Temp_Data.bCPU_32S_Temp : u8CPU_8S_Temp);
			}
		}
	}
	else
	{
		u8CPU_8S_Temp=u8cpu_temp;
		u8CPU_temp=u8cpu_temp;
	}

	/* process every 1s!! */
	if (IS_MASK_CLEAR(u8Bios_Option_Mode,bios_thm_mpm_mode)) //timebase 1 sec
	{
#if (DYNAMIC_PL1_SUPPORT)
		PeciDynamicPL1Function();
#endif
	}
}

/*
 * Hook at 1 sec routine + SystemIsS0
 */
void CheckCPUTjmaxID(void)
{
	UINT8 CPUTjmaxID;
	CPUTjmaxID = u8Sys_Ctrl5>>1;
	CPUTjmaxID &= 0x03;

	switch ((CPUTjmaxID))
	{
	case CPU_Tjmax_ID_85W:
		u8CPU_TjMax = CPU_Tjmax_85W;
		break;

	case CPU_Tjmax_ID_90W:
		u8CPU_TjMax = CPU_Tjmax_90W;
		break;

	case CPU_Tjmax_ID_100W:
		u8CPU_TjMax = CPU_Tjmax_100W;
		break;

	case CPU_Tjmax_ID_105W:
		u8CPU_TjMax = CPU_Tjmax_105W;
		break;

	default:
		u8CPU_TjMax = CPU_Tjmax_100W;
		break;
	}
}

#if (PECI_RD_CPU_TEMP)
/*
 * 1. Debug use
 * 2. Give dummy value to temperature of CPU & thermistor
 */
void SetDebugModeCPUTemperature(void)
{
	if (u8CPU_Dbg_Temp!=0x00)
	{
		u8CPU_temp = u8CPU_Dbg_Temp;

		if (IS_MASK_SET(u8Thermal_Flag,DaulCoreThermalSensor))
		{
			u8CPU2_temp = u8CPU_Dbg_Temp;
		}
	}
	else if (u8CPUFan_PWM_Diag != 0x00)
	{
		u8CPU_temp = u8CPUFan_PWM_Diag;

		if (IS_MASK_SET(u8Thermal_Flag,DaulCoreThermalSensor))
		{
			u8CPU2_temp = u8CPUFan_PWM_Diag;
		}
	}

#if (EC_CPU_85_SUPPORT)
	u8CPU_temp = FAIL_CPU_TEMP;

	if (IS_MASK_SET(u8Thermal_Flag,DaulCoreThermalSensor))
	{
		u8CPU2_temp = FAIL_CPU_TEMP;
	}

#endif
}
#endif

/*
 * Clear debug flag of temperature
 */
void ResetDebugTemperatureVariable(void)
{
	u8CPU_Dbg_Temp = 0x00;
	u8GPU_Dbg_Temp = 0x00;
	u8Fan1_Dbg_RPM = 0x00;
	u8Fan2_Dbg_RPM = 0x00;
	u8CPUFan_PWM_Diag = 0x00;
	u8GPUFan_PWM_Diag = 0x00;
	u8Set_CPU_Fan_Percent = 0xFF;
	u8Set_GPU_Fan_Percent = 0xFF;
}

/*
 * Get status of NeVida GC6
 */
void Check_GC6_Status(void)
{
	if (IS_MASK_SET(u8Uni_Status,nv_gc6_request))
	{
		/* BIOS request into GC6 status!! */
		if (IS_MASK_SET(u8Uni_Status,nv_gc6_ack))
		{
			/* EC ready into GC6 status!! */
			;
		}
		else
		{
			if (IS_MASK_SET(u8SMBus2_Flag1, F_Poll_GPU))
			{
				/* EC not ready into GC6 */
				;
			}
			else
			{
				/* EC ready into GC6 */
				SET_MASK(u8Uni_Status,nv_gc6_ack);
			}
		}
	}
	else
	{
		/* BIOS request leave GC6 status!! */
		if (IS_MASK_SET(u8Uni_Status,nv_gc6_ack))
		{
			/* EC in GC6 status!! */
			if (IS_MASK_SET(u8SMBus2_Flag1, F_Poll_GPU))
			{
				/* EC not ready leave GC6 */
			}
			else
			{
				/* EC ready leave GC6 */
				CLEAR_MASK(u8Uni_Status,nv_gc6_ack);
			}
		}
		else
		{
			/* EC ready leave GC6 status!! */
			;
		}
	}
}

#ifdef INTEL_DPTF_SUPPORT
/*
 * Check DPTF driver is workable, BIOS will set dptf_ready every 5 mins,
 * EC will inform BIOS into static PL1 mode if DPTF driver is dead.
 * Hook into 1 sec loop.
 */
void CheckDPTFdriver(void)
{
	if (SystemIsS0 && IS_MASK_SET(u8Sys_Ctrl1,acpi_os))
	{
		if (IS_MASK_CLEAR(u8Platform_Ctrl,dptf_ready))
		{
			u16DPT_Off_Time += 1;

			/* We have 5 mins to clean up dptf_off_mode indicate DPTF driver dead */
			if ((u16DPT_Off_Time > 300) && IS_MASK_CLEAR(u8Platform_Ctrl,dptf_off_mode))
			{
				//	ECQEvent(Q_DPTF_CHECK, SCIMODE_NORMAL);      /* Q87 */
				SET_MASK(u8Platform_Ctrl,dptf_off_mode);
			}
		}
		else
		{
			CLEAR_MASK(u8Platform_Ctrl,dptf_ready);
			CLEAR_MASK(u8Platform_Ctrl,dptf_off_mode);
			SET_MASK(u8Platform_Ctrl,dptf_driver_en);
			u16DPT_Off_Time = 0;
		}
	}
	else
	{
		CLEAR_MASK(u8Platform_Ctrl,dptf_ready);
		CLEAR_MASK(u8Platform_Ctrl,dptf_off_mode);
		u16DPT_Off_Time = 0;
	}
}

/*
 * DPTF Interrupt Service Routine
 */
void DoDptfIntEvent(void)
{
	/*    Intel sample code :
	 *    If ( (temp>PAT1) || (temp<PAT0) )
	 *    {
	 *         Send interrupt;
	 *    }
	 */
	if (IS_MASK_SET(u8Platform_Ctrl,dptf_driver_en) && IS_MASK_SET(u8Sys_Ctrl1,acpi_os))
	{
#if (IR_SENSOR_SUPPORT)

		if ((u8IR_Sensor_Temp > u8ThmSensor1_PSV_Trip1 && u8ThmSensor1_PSV_Trip1 != 0)
				|| (u8IR_Sensor_Temp < u8ThmSensor1_PSV_Trip0 && u8ThmSensor1_PSV_Trip0 != 0))
		{
			SET_MASK(u8HP_WMI0,sensor_act1);
			ECQEvent(Q_DPTF_EVENT, SCIMODE_NORMAL);
		}

#endif

		/* Sensor 2 for Charger */
		if ((u8Thermistor1_Temp > u8ThmSensor2_PSV_Trip1 && u8ThmSensor2_PSV_Trip1 != 0)
				|| (u8Thermistor1_Temp < u8ThmSensor2_PSV_Trip0 && u8ThmSensor2_PSV_Trip0 != 0))
		{
			SET_MASK(u8HP_WMI0,sensor_act2);
			ECQEvent(Q_DPTF_EVENT, SCIMODE_NORMAL);
		}
	}
}
#endif

#if (IR_SENSOR_SUPPORT && (IR_SENSOR_TYPE == OST_IR_SENSOR))
/*
 * Initialize OTI IR thermal IC
 */
UINT8 Oem_OtiIRInit(void)
{
	SET_MASK(u8Thermal_Flag,IRSensorInitOK);
	return 1;
}

/*
 * Read OTI IR temperature
 */
void Oem_ReadOtiIRTemperature(void)
{
	UINT8 WRDATA = 0x80;
	UINT8 RDDATA[6];

	if (I2CCompatibleWrite2Read(SMbusCh2,0x20,1,&WRDATA,6,&RDDATA[0]))
	{
		if (RDDATA[2])
		{
			if (RDDATA[2]&0x80)
			{
				u8Ambient_Temp = 0;
			}
			else
			{
				u8Ambient_Temp = 100;
			}
		}
		else
		{
			u8Ambient_Temp = (RDDATA[1]*256 + RDDATA[0]) / 200;
		}

		if (RDDATA[5])
		{
			if (RDDATA[5]&0x80)
			{
				u8Object_Temp = 0;
			}
			else
			{
				u8Object_Temp = 100;
			}
		}
		else
		{
			u8IR_Sensor_Temp = (RDDATA[4]*256 + RDDATA[3]) / 200;
		}

		/* for debug use!! */
		if (u8IR_Dbg_Temp!=0)
		{
			u8IR_Sensor_Temp = u8IR_Dbg_Temp;
		}
	}
}

/*
 * Set enter sleep mode of OTI IR thermal IC
 */
void Oem_SetOtiIRSleep(void)
{
	UINT8 WRDATA[2];
	WRDATA[0]= 0x0E;
	WRDATA[1]= 0xC9;

	if (I2CCompatibleWrite2Read(SMbusCh2,0x20,2,&WRDATA,0,&WRDATA[0]))
	{
		WRDATA[0]= 0x0F;
		WRDATA[1]= 0x99;

		if (I2CCompatibleWrite2Read(SMbusCh2,0x20,2,&WRDATA,0,&WRDATA[0]))
		{
			SET_MASK(u8IR_Sensor_Ctrl,IRSleep);
		}
	}
}

/*
 * Set wakeup sleep mode of OTI IR thermal IC
 */
void Oem_SetOtiIRWakeUp(void)
{
	UINT8 WRDATA[2];
	WRDATA[0]= 0x0E;
	WRDATA[1]= 0x00;

	if (I2CCompatibleWrite2Read(SMbusCh2,0x20,2,&WRDATA,0,&WRDATA[0]))
	{
		CLEAR_MASK(u8IR_Sensor_Ctrl,IRSleep);
	}
}
#endif

//-----------------------------------------------------------------------------
// Initial thermal Chip for H/W function action
//-----------------------------------------------------------------------------
UINT8 InitThermalChip(void)
{
#if (ThermalSensorSupport)
	// Initial thermal IC settings
#endif
#if (IR_SENSOR_SUPPORT)
	Init_OST_IR_Sensor();		// Initial IR sensor related flag
#endif
	return 1;
}

/*
 * End
 */
