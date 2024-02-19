/*-----------------------------------------------------------------------------
 * TITLE: OEM_Charger.H
 *
 * ISL9238C v0.0.0.1
 *
 * Copyright (c) 1983-2019, Quanta Computer Corporation. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Insyde Software Corporation.
 *---------------------------------------------------------------------------*/

#ifndef OEM_CHARGER_H
#define OEM_CHARGER_H

/*
 * Define SMBus device address
 */
#define Charger_Addr                0x12        /* charger address */
#define Charger_SMBusCh             SMbusCh1    /* smart charger smbus channel */

/*
 * Define smart charger command (ISL9238)
 */
#define C_T1T2Duration      	    0x38    /* T1 and T2 configure two-level adapter current limit duration */
#define C_ChargeControl0      	    0x39    /* CTRL0 (Control 0) */
#define C_CHG_OPT1      	        0x3C    /* CTRL1 (Control 1) */
#define C_CHG_OPT2      	        0x3D    /* CTRL2 (Control 2) */
#define C_CHG_OPT3      	        0x4C    /* CTRL3 (Control 3) */
#define C_SYS_VOLT                  0x3E    /* Set Min charge voltage (MinSystemVoltage for Intersil Charger) */
#define C_AC_PHOT                   0x47    /* Set AC Prochot current limit */
#define C_DC_PHOT                   0x48    /* Set DC Prochot current limit */
#define C_ChargeCurrent             0x14    /* Set charge current */
#define C_ChargeVoltage             0x15    /* Set charge voltage */
#define C_AC_LIM2                   0x3B    /* Set AC LIMIT2 */
#define C_INPUT_C                   0x3F    /* Set input current */
#define C_MFID                      0xFE    /* Get Manufacturer ID */
#define C_DeviceID                  0xFF    /* Get device ID */

/*
 * Function Select/Define/Setting Table
 */
#define CHARGER_NVDC_SUPPORT		FALSE//TRUE
#define VOLT_WUCHG 				    VOLT_WUCHG_3S

/*
 * Charger register Table
 */
/* smart charging control step */
#define SCSTEP_CHG_RD_REG           0x00
#define SCSTEP_CHG_WR_REG           0x01
#define SCSTEP_CHG_WR_REG_COMPLETE  0x02
#define SCSTEP_FAIL                 0x03
#define SCSTEP_IDLE				    0x04

/*
 * 0x38 Charger T1 and T2
 */
/*
 * T1
 * Bit<2:0>
 *  000 = 10ms (default)
 *  001 = 20ms
 *  010 = 15ms
 *  011 = 5ms
 *  100 = 1ms
 *  101 = 0.5ms
 *  110 = 0.1ms
 *  111 = 0ms
 */
#define  BIT_T1	                    0   /* Offset */
#define  VAL_T1                     0x1   /* value */


/*
 * T2
 * Bit<10:8>
 *  000 = 10us (default)
 *  001 = 100us
 *  010 = 500us
 *  011 = 1ms
 *  100 = 300us
 *  101 = 750us
 *  110 = 2ms
 *  111 = 10ms
 */
#define  BIT_T2	                    8   /* Offset */
#define  VAL_T2                     0x2   /* value */


#define DEFAULT_T1_T2               ((VAL_T1   <<  BIT_T1 )  | \
                                     (VAL_T2   <<  BIT_T2 ))


/*
 * 0x39 Charger Control2 ISL9238C
 */

/* Input Voltage Regulation Loop
 * Bit<2> disables or enables the input voltage regulation loop.
 *  0 = Enable (default)
 *  1 = Disable
*/
#define  BIT_Input_Volt_Regulation	2   /* Offset */
#define  VAL_Input_Volt_Regulation  0   /* value */


/* DCProchot# Threshold in Battery Only Low Power Mode
 * Bit<4:3> only configures the battery discharging current DCProchot# threshold in battery only Low Power
 * mode indicated by the Information1 register 0x3A Bit<15>. If PSYS is enabled, battery discharge current
 * DCProchot# threshold is set by the DCProchot# register 0x48 setting.
 */
#define  BIT_DCPorchot_Threshold    3
#define  VAL_DCPorchot_Threshold    0


/* High-Side FET Short Detection Threshold
 * Bit<6:5> configures the high-side FET short detection PHASE node voltage threshold during low-side FET turning on.
 *  00 = 400mV (default)
 *  01 = 500mV
 *  10 = 600mV
 *  11 = 800mV
 */
#define  BIT_HSideFET_Threshold		5
#define  VAL_HSideFET_Threshold     0


/* SMBus Timeout
 * The ISL9238 and ISL9238A includes a timer to insure the SMBus master is active and to prevent
 * overcharging the battery. If the adapter is present and if the ISL9238 and ISL9238A does not receive a write
 * to the MaxChargeVoltage or ChargeCurrentLimit register within 175s, ISL9238 and ISL9238A will terminate
 * charging. If a timeout occurs, writing the MaxChargeVoltage or ChargeCurrentLimit register will re-enable
 * charging.
 *  0 = Enable the SMBus timeout function.
 *  1 = Disable the SMBus timeout function.
 */
#define  BIT_SMBus_TimeOut			7
#define  VAL_SMBus_TimeOut      	0


/* Reverse Buck and Buck-Boost Phase Comparator Threshold Offset
 * Bit<9:8> adjusts phase comparator threshold offset for forward and reverse boost
 *  00 = 0mV
 *  01 = 1mV
 *  10 = -2mV
 *  11 = -1mV
 */
#define  BIT_RBBP_Threshold			8
#define  VAL_RBBP_Threshold      	0



/* Forward and Reverse Boost Phase Comparator Threshold Offset
 * Bit<12:10> adjusts phase comparator threshold offset for forward and reverse boost
 *  000 = 0mV
 *  001 = 0.5mV
 *  010 = 1mV
 *  011 = 1.5mV
 *  100 = -2mV
 *  101 = -1.5mV
 *  110 = -1mV
 *  111 = -0.5mV
 */
#define  BIT_FRBP_Threshold			10
#define  VAL_FRBP_Threshold      	0


/* Forward Buck and Buck-Boost Phase Comparator Threshold Offset
 * Bit<15:13> adjusts phase comparator threshold offset for forward buck and buck-boost
 *  000 = 0mV
 *  001 = 0.5mV
 *  010 = 1mV
 *  011 = 1.5mV
 *  100 = -2mV
 *  101 = -1.5mV
 *  110 = -1mV
 *  111 = -0.5mV
 */
#define  BIT_FBBP_Threshold			13
#define  VAL_FBBP_Threshold      	6


/* Value to write to options register to disable charging (inhibit bit set) */

#define DEFAULT_CHARGE_CTRL0     ((VAL_Input_Volt_Regulation	<<  BIT_Input_Volt_Regulation )  | \
                                 (VAL_DCPorchot_Threshold       <<  BIT_DCPorchot_Threshold   )  | \
                                 (VAL_HSideFET_Threshold        <<  BIT_HSideFET_Threshold    )  | \
                                 (VAL_SMBus_TimeOut         	<<  BIT_SMBus_TimeOut         )  | \
                                 (VAL_RBBP_Threshold    		<<  BIT_RBBP_Threshold    	)  | \
                                 (VAL_FRBP_Threshold          	<<  BIT_FRBP_Threshold        )  | \
                                 (VAL_FBBP_Threshold           	<<  BIT_FBBP_Threshold        ))


/*
 * 0x3C Charger Control2 ISL9238C
 */

/* Low_VSYS_Prochot# Reference
 * Bit<1:0> configures the Low_VSYS_Prochot# assertion threshold.
 *  00 = 6.0V (Default)
 *  01 = 6.3V
 *  10 = 6.6V
 *  11 = 6.9V
 * For 1-cell configuration, the Low_VSYS_Prochot# assertion threshold is fixed 2.4V.
 */
#define  BIT_LowVProchot            0
#define  VAL_LowVProchot            0


/* VSYS
 * Bit<2> enables or disable the buck-boost charger switching VSYS output. When disabled, ISL9538 stops
 * switching and forces BGATE FET on.
 *  0 = Enable (Default)
 *  1 = Disable
 */
#define  BIT_VSYS                   2
#define  VAL_VSYS                   0


/* PSYS
 * Bit<3> enables or disable system power monitor PSYS function.
 *  0 = Disable (Default)
 *  1 = Enable
 */
#define  BIT_PSYS                   3
#define  VAL_PSYS                   1


/* AMON or BMON
 * Bit<4> selects AMON or BMON as the output of AMON/BMON pin.
 *  0 = AMON (Default)
 *  1 = BMON
 */
#define  BIT_AMON_BMON              4
#define  VAL_AMON_BMON              0


/* AMON/BMON Function
 * Bit<5> enables or disable the current monitor function AMON and BMON.
 *  0 = Enable AMON/BMON (Default)
 *  1 = Disable AMON/BMON
 * Bit<5> is only valid in battery only mode. When adapter is present, AMON/BMON is automatically enabled
 * and bit<5> becomes invalid.
 */
#define  BIT_AMON_BMON_Func         5
#define  VAL_AMON_BMON_Func         0


/* Turbo
 * Bit<6> enables or disable turbo mode. When the turbo function is enabled, BGATE FET turns on in turbo
 * mode. Refer to Table 21 on page 36 for BGATE ON/OFF truth table.
 *  0 = Enable (Default)
 *  1 = Disable
 */
#define  BIT_Turbo                  6
#define  VAL_Turbo                  0


/* Bit<7> Not used, When writing, write 0. */


/* Switching Frequency
 * Bit<9:8> configures the switching frequency and overrides the switching frequency set by PROG pin.
 *  00 = Switching frequency set by PROG pin (Default)
 *  01 = 839kHz
 *  10 = 723kHz
 *  11 = 635kHz
 * To keep the switching frequency set by PROG pin resistor, leave Bit<9:8> as it is or write code 00, which
 * sets the same frequency as the PROG pin resistor does.
 */
#define  BIT_Switch_Freq            7
#define  VAL_Switch_Freq            0


/* Audio Filter
 * Bit<10> enables or disables the audio filter function.
 * 0 = Disable (Default)
 * 1 = Enable
 */
#define  BIT_Audio_Filter           10
#define  VAL_Audio_Filter           0


/* OTG Function
 * Bit<11> enable or disable OTG Function
 * 0 = Disable (Default)
 * 1 = Enable
 */
#define  BIT_OTG_Func               11
#define  VAL_OTG_Func               0


/* Learn Mode
 * Bit<12> enables or disables the Battery Learn mode.
 *  0 = Disable (default)
 *  1 = Enable
 * To enter Learn mode, BATGONE pin needs to be low, that is, a battery must be present.
 */
#define  BIT_Learn_Mode             12
#define  VAL_Learn_Mode             0

/* Exit Learn Mode Option
 * Bit<13> provides the option to Exit Learn mode when battery voltage is lower than
 * MinSystemVoltage register setting.
 *  0 = Stay in Learn mode even if VBAT < MinSystemVoltage register setting (default)
 *  1 = Exit Learn mode if VBAT < MinSystemVoltage register setting
 */
#define  BIT_Exit_Learn_Mode        13
#define  VAL_Exit_Learn_Mode        0


/* General Purpose Comparator Assertion Debounce Time
 * Bit<15:14> configures the general purpose comparator assertion debounce time.
 *  00 = 2μs (Default)
 *  01 = 12μs
 *  10 = 2ms
 *  11 = 5s
 */
#define  BIT_GPCA_DT                14
#define  VAL_GPCA_DT                0


/* Value to write to options register to disable charging (inhibit bit set) */

#define DEFAULT_CHARGE_CTRL1    ((VAL_LowVProchot     <<  BIT_LowVProchot       )  | \
                                 (VAL_VSYS              <<  BIT_VSYS              )  | \
                                 (VAL_PSYS              <<  BIT_PSYS              )  | \
                                 (VAL_AMON_BMON         <<  BIT_AMON_BMON         )  | \
                                 (VAL_AMON_BMON_Func    <<  BIT_AMON_BMON_Func    )  | \
                                 (VAL_Turbo             <<  BIT_Turbo             )  | \
                                 (VAL_Switch_Freq       <<  BIT_Switch_Freq       )  | \
                                 (VAL_Audio_Filter      <<  BIT_Audio_Filter      )  | \
                                 (VAL_OTG_Func          <<  BIT_OTG_Func          )  | \
                                 (VAL_Learn_Mode        <<  BIT_Learn_Mode        )  | \
                                 (VAL_Exit_Learn_Mode   <<  BIT_Exit_Learn_Mode   )  | \
                                 (VAL_GPCA_DT           <<  BIT_GPCA_DT           ))

/*
 * 0x3D Charger Control2 ISL9238C
 */

/* Battery OVP Function
 * Bit<0> enables or disables the Battery OV (Overvoltage) fault protection function.
 *  0 = Disable Battery OVP (default)
 *  1 = Enable Battery OVP
 */
#define  BIT_BATT_OVP_Func          0
#define  VAL_BATT_OVP_Func          0


/* WOCP Function
 * Bit<1> enables or disables the WOC (Way Overcurrent) fault protection function.
 *  0 = Enable WOCP (default)
 *  1 = Disable WOCP
 */
#define  BIT_WOCP_Func              1
#define  VAL_WOCP_Func              1


/* CMOUT Polarity
 * Bit<2> configures the general purpose comparator output polarity when asserted. The comparator reference
 * voltage is connected at the inverting input node.
 *  0 = CMOUT is High when CMIN is higher than reference (default)
 *  1 = CMOUT is Low when CMIN is higher than reference
 */
#define  BIT_CMOUT                  2
#define  VAL_CMOUT                  0


/* General Purpose Comparator
 * Bit<3> enables or disables the general purpose comparator.
 *  0 = Enable (default)
 *  1 = Disable (Interrupt Enabled - Allows interrupt functionality on pin)
 */
#define  BIT_GPC                    3
#define  VAL_GPC                    0


/* CMIN Reference
 * Bit<4> configures the general purpose comparator reference voltage.
 *  0 = 1.2V (default)
 *  1 = 2V
 */
#define  BIT_CMIN_Ref               4
#define  VAL_CMIN_Ref               0


/* ASGATE in OTG Mode
 * Bit<5> turn on or off the ASGATE FET in OTG mode
 * 0 = Turn ON ASGATE in OTG mode(default)
 * 1 = Turn OFF ASGATE in OTG mode
 */
#define  BIT_ASGATE                 5
#define  VAL_ASGATE                 0


/* Prochot# Duration
 * Bit<8:6> configures the minimum duration of the PROCHOT# signal when asserted.
 *  000 = 10ms (default)
 *  001 = 20ms
 *  010 = 15ms
 *  011 = 5ms
 *  100 = 1ms
 *  101 = 500μs
 *  110 = 100μs
 *  111 = 0s
 */
#define  BIT_Prochot_Duration       6
#define  VAL_Prochot_Duration       0


/* Prochot# Debounce
 * Bit<10:9> configures the Prochot# debounce time before its assertion for ACProchot# and DCProchot#.
 *  00: 7μs (default)
 *  01: 100μs
 *  10: 500μs
 *  11: 1ms
 * The Low_VSYS_Prochot# has fixed 10μs debounce time.
 */
#define  BIT_Prochot_Debounce       9
#define  VAL_Prochot_Debounce       3


/* Adapter Insertion to Switching Debounce
 * Bit<11> configures the debounce time from adapter insertion to ACOK asserted high.
 *  0 = 1.3s (default)
 *  1 = 150ms
 */
#define  BIT_AISDebounce            11
#define  VAL_AISDebounce            0

/* Two-Level Adapter Current Limit Function
 * Bit<12> enables or disables the two-level adapter current limit function.
 *  0 = Disable (default)
 *  1 = Enable
 */
#define  BIT_TLACLF                 12
#define  VAL_TLACLF                 1


/* OTG Function Enable Debounce time
 * Bit<13> congiures the OTG function debounce time form when ISL9238 and ISL9238A receives the OTG enable command
 * 0 = 1.3s(default)
 * 1 = 150ms
 */
#define  BIT_OTG_Enable_DT          13
#define  VAL_OTG_Enable_DT          0

/* Trickle Charging Current
 * Bit<15:14> configures the charging current in Trickle Charging mode.
 *  00 = 256mA (default)
 *  01 = 128mA
 *  10 = 64mA
 *  11 = 512mA
 */
#define  BIT_Trickle_CC             14
#define  VAL_Trickle_CC             0


/* Value to write to options register to disable charging (inhibit bit set) */
#define DEFAULT_CHARGE_CTRL2      ((VAL_BATT_OVP_Func   <<  BIT_BATT_OVP_Func     )  | \
                                 (VAL_WOCP_Func         <<  BIT_WOCP_Func         )  | \
                                 (VAL_CMOUT             <<  BIT_CMOUT             )  | \
                                 (VAL_GPC               <<  BIT_GPC               )  | \
                                 (VAL_CMIN_Ref          <<  BIT_CMIN_Ref          )  | \
                                 (VAL_ASGATE            <<  BIT_ASGATE            )  | \
                                 (VAL_Prochot_Duration  <<  BIT_Prochot_Duration  )  | \
                                 (VAL_Prochot_Debounce  <<  BIT_Prochot_Debounce  )  | \
                                 (VAL_AISDebounce       <<  BIT_AISDebounce       )  | \
                                 (VAL_TLACLF            <<  BIT_TLACLF            )  | \
                                 (VAL_OTG_Enable_DT     <<  BIT_OTG_Enable_DT     )  | \
                                 (VAL_Trickle_CC        <<  BIT_Trickle_CC        ))


/*
 * 0x3E Charger Minimum System Voltage ISL9238C
 */
#define DEFAULT_CHARGE_AC_SYS_VOLTAGE   0x3390  /* 0x3390 = 13200mV, Valid 0x3380 = 13184mV */
#define DEFAULT_CHARGE_DC_SYS_VOLTAGE   0x2300  /* 0x2300 = 8960mV for 3-cell battery */


/*
 * 0x4C Charger Control3 ISL9238C
 */

/* OTG Start-Up Delay
 * Bit<0> shorts OTG start-up time
 *	0 = Idle
 *	1 = Short OTG start-up time from 150ms to 1ms when Control2 register Bit<13> = 1 for 150ms
 */
#define  BIT_StartUp_Delay   	    0
#define  VAL_StartUp_Delay  	    0


/* Buck-Boost Switching Period
 * Bit<1> configures switching period in Buck-Boost mode
 *	0 = x1
 *	1 = x2 (half switching frequency)
 */
#define  BIT_BBS_Period   	        1
#define  VAL_BBS_Period  		    0


/* Digital Reset
 * Bit<2> reset all SMBus register value to POR default value.
 * 	0 = Idle
 * 	1 = Reset
 */
#define  BIT_Digital_Reset   	    2
#define  VAL_Digital_Reset  	    0


/* AMON/BMON Direction
 * Bit<3> configures AMON/BMON direction.
 *  0 = Adapter current monitor/battery charging current monitor
 *  1 = OTG output current monitor/battery discharging current monitor
 */
#define  BIT_AMONBOM_Direction	    3
#define  VAL_AMONBOM_Direction  	0


/* Input Current Limit Loop when BATGONE = 1
 * Bit<4> disables input current limit loop when BATGONE = 1.
 *  0 = Enable ACLIM when BATGONE = 1
 *  1 = Disable ACLIM when BATGONE = 1
 */
#define  BIT_ICLimit_Loop_B   	    4
#define  VAL_ICLimit_Loop_B  		0


/* Input Current Limit Loop
 * Bit<5> disables input current limit loop.
 *  0 = Enable input current limit loop
 *  1 = Disable input current limit loop
 */
#define  BIT_ICLimit_Loop   	    5
#define  VAL_ICLimit_Loop  		    0


/* AC and CC Feedback Gain
 * Bit<6> configures AC and CC feedback gain for high current.
 *  0 = Idle
 *  1 = x0.5
 */
#define  BIT_AC_CC_Gain   	        6
#define  VAL_AC_CC_Gain  		    0


/* Autonomous Charging Mode
 * Bit<7> enables Autonomous Charging mode.
 *  0 = Enable Autonomous Charging mode
 *  1 = Battery charging current control through SMBus
 */
#define  BIT_Auto_Charge_Mode       7
#define  VAL_Auto_Charge_Mode  	    1


/* Exit IDM Timer
 * Bit<8> configures Ideal Diode mode exit timer when battery discharge current is less than 300mA.
 *  0 = 40ms (default)
 *  1 = 80ms
 */
#define  BIT_Exit_IDM_Timer         8
#define  VAL_Exit_IDM_Timer		    0


/* PSYS Gain
 * Bit<9> configures the system power monitor PSYS output gain.
 *  0 = 1.44μA/W (default)
 *  1 = 0.723μA/W
 */
#define  BIT_PSYS_Gain   		    9
#define  VAL_PSYS_Gain  		    0


/* BGATE OFF
 * Bit<10> enables or disables Battery Ship mode.
 *  0 = Idle
 *  1 = Force BGATE MOSFET OFF (enable Battery Ship mode)
 */
#define  BIT_BGATE_OFF 		        10
#define  VAL_BGATE_OFF  		    0


/* Charger Timeout
 * Bit<12:11> configures SMBus charger timeout time.
 *  00 = 175s (default)
 *  01 = 87.5s
 *  10 = 43.75s
 *  11 = 5s
 */
#define  BIT_Charger_Timerout	    11
#define  VAL_Charger_Timerout  	    0


/* Autonomous Charging Termination Time
 * Bit<13> configures autonomous charging termination time.
 *  0 = 20ms
 *  1 = 200ms
 */
#define  BIT_Auto_Charge_Ttime	    13
#define  VAL_Auto_Charge_Ttime  	0


/* Reload ACLIM When Adapter Is Plugged In
 * Bit<14> reload AdapterCurrentLimit1 register set by PROG pin resistor.
 *  0 = Reload AdapterCurrentLimit1 register
 *  1 = Do not reload
 */
#define  BIT_ReLoad_ACLIM			14
#define  VAL_ReLoad_ACLIM  			1


/* Reread PROG Pin Resistor
 * Bit<15> reread PROG pin resistor or not.
 *  0 = Reread PROG pin resistor
 *  1 = Do not reread PROG pin resistor
 */
#define  BIT_ReRead_PROG			15
#define  VAL_ReRead_PROG  			1


/* Value to write to options register to disable charging (inhibit bit set) */
#define DEFAULT_CHARGE_CTRL3    ((VAL_StartUp_Delay   	<<  BIT_StartUp_Delay    	)  | \
                                 (VAL_BBS_Period        <<  BIT_BBS_Period        )  | \
                                 (VAL_Digital_Reset     <<  BIT_Digital_Reset     )  | \
                                 (VAL_AMONBOM_Direction <<  BIT_AMONBOM_Direction )  | \
                                 (VAL_ICLimit_Loop_B    <<  BIT_ICLimit_Loop_B    )  | \
                                 (VAL_ICLimit_Loop      <<  BIT_ICLimit_Loop      )  | \
                                 (VAL_AC_CC_Gain  		<<  BIT_AC_CC_Gain  		)  | \
                                 (VAL_Auto_Charge_Mode  <<  BIT_Auto_Charge_Mode  )  | \
                                 (VAL_Exit_IDM_Timer    <<  BIT_Exit_IDM_Timer    )  | \
                                 (VAL_PSYS_Gain         <<  BIT_PSYS_Gain         )  | \
                                 (VAL_BGATE_OFF     	<<  BIT_BGATE_OFF     	)  | \
                                 (VAL_Charger_Timerout  <<  BIT_Charger_Timerout  )  | \
                                 (VAL_Auto_Charge_Ttime <<  BIT_Auto_Charge_Ttime )  | \
                                 (VAL_ReLoad_ACLIM      <<  BIT_ReLoad_ACLIM     	)  | \
                                 (VAL_ReRead_PROG       <<  BIT_ReRead_PROG       ))


/*
 * 0x4E Charger Control2 ISL9238C
 */

/* PROCHOT# Latch
 * Bit<0> manually reset PROCHOT#
 *  0 = PROCHOT# signal auto-clear
 *  1 = Hold PROCHOT# low once tripped
 */
#define  BIT_Prochot_latch   	    0
#define  VAL_Prochot_latch  	    0


/* PROCHOT# Clear
 * Bit<1> clear PROCHOT#
 *  0 = Idle
 *  1 = clear PROCHOT#
 */
#define  BIT_Prochot_clear   	    1
#define  VAL_Prochot_clear  	    0


/* ACOK falling or BATGONE Rising Debounce
 * Bit<3:2> configures debounce time form ACOK falling or BATGONE rising to PROCHOT# trip
 *  00 = 2us
 *  01 = 25us
 *  10 = 125us
 *  11 = 250us
 */
#define  BIT_BATGONE_Debounce	    2
#define  VAL_BATGONE_Debounce  	    0


/* Copmarator PROCHOT#
 * Bit<4> enables or disables trigger PROCHOT# with General Purpose Comparator rising.
 *  0 = Disable
 *  1 = Enable
 */
#define  BIT_Compartor_PROHOT       4
#define  VAL_Compartor_PROHOT  	    0


/* ACOK PROCHOT#
 * Bit<5> enables or disables trigger PROCHOT# with ACOK
 *	0 = Disable
 *	1 = Enable
 */
#define  BIT_ACOK_PROHOT   	        5
#define  VAL_ACOK_PROHOT  		    0


/* BATGONE PROCHOT#
 * Bit<6> enables or disables trigger PROCHOT# with BATGONE
 *	0 = Disable
 *	1 = Enable
 */
#define  BIT_BATGONE_PROHOT 	    6
#define  VAL_BATGONE_PROHOT  	    0

/* OTGCURRENT PROCHOT#
 * Bit<7> enables or disables trigger PROCHOT# with OTGCURRENT
 *	0 = Disable
 *	1 = Enable
 */
#define  BIT_OTGCURRENT_PROHOT   	7
#define  VAL_OTGCURRENT_PROHOT  	0

/* Value to write to options register to disable charging (inhibit bit set) */
#define DEFAULT_CHARGE_CTRL4    ((VAL_Prochot_latch       <<  BIT_Prochot_latch         )  | \
                                 (VAL_Prochot_clear       <<  BIT_Prochot_clear         )  | \
                                 (VAL_BATGONE_Debounce    <<  BIT_BATGONE_Debounce      )  | \
                                 (VAL_Compartor_PROHOT    <<  BIT_Compartor_PROHOT      )  | \
                                 (VAL_ACOK_PROHOT         <<  BIT_ACOK_PROHOT           )  | \
                                 (VAL_BATGONE_PROHOT      <<  BIT_BATGONE_PROHOT        )  | \
                                 (VAL_OTGCURRENT_PROHOT   <<  BIT_OTGCURRENT_PROHOT     ))



/*
 * 0x47 AC Prochot# ISL9238C
 */
#define  SC_AC45_Prochot_L   	    0x80
#define  SC_AC45_Prochot_H   	    0x06
#define  SC_AC65_Prochot_L   	    0x80
#define  SC_AC65_Prochot_H   	    0x09
#define  SC_AC90_Prochot_L   	    0x80
#define  SC_AC90_Prochot_H   	    0x0C
#define  SC_AC120_Prochot_L   	    0x80
#define  SC_AC120_Prochot_H   	    0x0F
#define  SC_AC135_Prochot_L   	    0x80
#define  SC_AC135_Prochot_H   	    0x13
#define  SC_AC150_Prochot_L   	    0x80
#define  SC_AC150_Prochot_H   	    0x13
//-----------------------------------
#define  SC_AC180_Prochot_L   	    0x80
#define  SC_AC180_Prochot_H   	    0x13
#define  SC_AC200_Prochot_L   	    0x80
#define  SC_AC200_Prochot_H   	    0x13
#define  SC_AC230_Prochot_L   	    0x80
#define  SC_AC230_Prochot_H   	    0x13
#define  SC_AC330_Prochot_L   	    0x80
#define  SC_AC330_Prochot_H   	    0x13

/* OPP */
//#define DEFAULT_CHARGE_AC_PROCHOT   (6912 * ( AC_CURRENT_SENSE/AC_SENSE_BASE))
/* G7HG */
#define DEFAULT_CHARGE_AC_PROCHOT   0xD80

/*
 * 0x3B AC AC Limit2 ISL9238C
 */
#define  SC_AC45_Limit2_L   	    0x68
#define  SC_AC45_Limit2_H   	    0x05
#define  SC_AC65_Limit2_L   	    0xD0
#define  SC_AC65_Limit2_H   	    0x07
#define  SC_AC90_Limit2_L   	    0x28
#define  SC_AC90_Limit2_H   	    0x0A
#define  SC_AC120_Limit2_L   	    0x80
#define  SC_AC120_Limit2_H   	    0x0C
#define  SC_AC135_Limit2_L   	    0xA0
#define  SC_AC135_Limit2_H   	    0x0F
#define  SC_AC150_Limit2_L   	    0xA0
#define  SC_AC150_Limit2_H   	    0x0F
//------------------------------------
#define  SC_AC180_Limit2_L   	    0x80
#define  SC_AC180_Limit2_H   	    0x0C
#define  SC_AC200_Limit2_L   	    0xA0
#define  SC_AC200_Limit2_H   	    0x0F
#define  SC_AC230_Limit2_L   	    0xA0
#define  SC_AC230_Limit2_H   	    0x0F
#define  SC_AC330_Limit2_L   	    0xA0
#define  SC_AC330_Limit2_H   	    0x0F

/* OPP */
//#define DEFAULT_CHARGE_DC_PROCHOT   (8192 * ( DC_CURRENT_SENSE/DC_SENSE_BASE))
/* G7HG */
#define DEFAULT_CHARGE_DC_PROCHOT   0x1000

//#define BOOST_INPUT_CURRENT_RATIO			9000 // 90%
#define BOOST_INPUT_CURRENT_RATIO			9300 // 93%

#define SCStep_FailCounter          3       // Re-Try times of setting charger

/*
 * OTP setting , battery temperature definition
 */
#define T_SMB_ZeroConst             2732
#define T_SMB_N10                   T_SMB_ZeroConst-100
#define T_SMB_N5                    T_SMB_ZeroConst-50
#define T_SMB_0                     T_SMB_ZeroConst
#define T_SMB_5                     T_SMB_ZeroConst+50
#define T_SMB_10                    T_SMB_ZeroConst+100
#define T_SMB_15                    T_SMB_ZeroConst+150
#define T_SMB_40                    T_SMB_ZeroConst+400
#define T_SMB_44                    T_SMB_ZeroConst+440
#define T_SMB_45                    T_SMB_ZeroConst+450
#define T_SMB_46                    T_SMB_ZeroConst+460
#define T_SMB_48                    T_SMB_ZeroConst+480
#define T_SMB_49                    T_SMB_ZeroConst+490
#define T_SMB_495                   T_SMB_ZeroConst+495
#define T_SMB_50                    T_SMB_ZeroConst+500
#define T_SMB_51                    T_SMB_ZeroConst+510
#define T_SMB_52                    T_SMB_ZeroConst+520
#define T_SMB_53                    T_SMB_ZeroConst+530
#define T_SMB_535                   T_SMB_ZeroConst+535
#define T_SMB_54                    T_SMB_ZeroConst+540
#define T_SMB_55                    T_SMB_ZeroConst+550
#define T_SMB_56                    T_SMB_ZeroConst+560
#define T_SMB_57                    T_SMB_ZeroConst+570
#define T_SMB_58                    T_SMB_ZeroConst+580
#define T_SMB_59                    T_SMB_ZeroConst+590
#define T_SMB_594                   T_SMB_ZeroConst+594
#define T_SMB_60                    T_SMB_ZeroConst+600
#define T_SMB_605                   T_SMB_ZeroConst+605
#define T_SMB_61                    T_SMB_ZeroConst+610
#define T_SMB_615                   T_SMB_ZeroConst+615
#define T_SMB_62                    T_SMB_ZeroConst+620
#define T_SMB_63                    T_SMB_ZeroConst+630
#define T_SMB_65                    T_SMB_ZeroConst+650
#define T_SMB_66                    T_SMB_ZeroConst+660
#define T_SMB_67                    T_SMB_ZeroConst+670
#define T_SMB_68                    T_SMB_ZeroConst+680

/*
 * Battery Cell Selections for charging
 */
// [TODO]: 3 cells (0x3390, 13.2V) or 4 cells (0x44C0, 17.6V)
#define BatteryChargeVoltage_for_3Cell			0x3390		// Using 3-cell battery (13.2V)
#define BatteryChargeVoltage_for_4Cell			0x44C0		// Using 4-cell battery	(17.6V)
#define BatteryChargeVoltage_for_3Cell_FULL		0x32F8		// Using 3-cell battery (13.048V)

//#define DefaultSupportedBattery	BatteryChargeVoltage_for_3Cell	// [TODO] It is relied on battery cell choose
#define DefaultSupportedBattery	BatteryChargeVoltage_for_3Cell	// [TODO] It is relied on battery cell choose

#define T_PRECHG_OVP_LIMIT          15
#define T_FASTCHG_OVP_LIMIT         15
#define T_FASTCHG_UVP_LIMIT         15

#define AC_CURRENT_SENSE        10      /* The project AC current sense is 10mOhm */
#define DC_CURRENT_SENSE  	    5       /* The project DC current sense is 5mOhm */
#define CHG_CURRENT_SENSE       10      /* The Project CHG current sense is 10mOhm */

/*
 * The datasheet RS1 define sense is 20mOhm
 * Use in Input Current, AC Protect, AC Current Limit 2
 */
#define AC_SENSE_BASE           20
/*
 * The datasheet RS2 define sense is 10mOhm
 * Use in Charging Current, DC Protect
 */
#define DC_SENSE_BASE           10
#define AC_GAIN             	18      /* for define AC GAIN */
#define DC_GAIN             	18      /* for define DC GAIN */

#define VOLT_WUCHG_4S 	 		17400
#define VOLT_WUCHG_3S 	 		13050
#define VOLT_WUCHG_2S 	 		8700
#define VOLT_WUCHG_Intersil		9000	/* Wake up charge voltage for Intersil NVDC chargers with 2S battery */

#define CURR_WUCHG				((128  * (DC_CURRENT_SENSE))/DC_SENSE_BASE)
#define CURR_O2WUCHG			((2048 * (DC_CURRENT_SENSE))/DC_SENSE_BASE)
#define CURR_PRECHG  			((256  * (DC_CURRENT_SENSE))/DC_SENSE_BASE)
#define CURR_PRECHG_128     	((128  * (DC_CURRENT_SENSE))/DC_SENSE_BASE)
#define CURR_PRECHG_192     	((192  * (DC_CURRENT_SENSE))/DC_SENSE_BASE)
#define CURR_CHG_128        	((128  * (DC_CURRENT_SENSE))/DC_SENSE_BASE)
#define CURR_CHG_384     		((384  * (DC_CURRENT_SENSE))/DC_SENSE_BASE)
#define CURR_MAXCHG         	((6000 * (DC_CURRENT_SENSE))/DC_SENSE_BASE)


extern void InitCharger(void);
extern void EnableConfigSmartCharger(void);
extern void DisableCharger(void);
extern void SetBarrelAdpOCP(void);
extern void ChargerMethod(void);
extern UINT8 RetryToSetCharger(void);
extern void ChargerManager(void);
extern void SetChargerFlowState(UINT8 charge_step);
extern void WakeUpChargeBattery(void);
extern void CheckTimerProtect(void);
extern void CheckFastChrgVoltage(void);
#endif /* OEM_CHARGER_H */
