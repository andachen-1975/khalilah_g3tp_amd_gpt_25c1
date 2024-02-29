#ifndef OEM_LEDDRV_NCT7362_H
#define OEM_LEDDRV_NCT7362_H

#if LIGHTING_CONTROL
	//	#define NCT7362_SMB_CHN		//SMbusCh3
	//	#define NCT7362_SMB_CHN		SMbusCh4	// FOR Demo board TEST only.

	#define SmLed_Ch			SMbusCh3
	//	#define SmLed_Ch			SMbusCh4	// FOR Demo board TEST only.

	#define NCT7362_SMB_ADDR	0x46
	//ADDRESS: AD0 : 0  AD1: 0  AD2: 1

	// D7 D6 D5 D4 D3 D2 D1 D0
	//  0 A2  0  0  0 A1 A0

	#define NCT7362_REG_GPIO0_DIN			0x00		//GPIO0 Input Port Register
	/*
	*This register reflects the respective GPIO0x pin level.
	POR (default: xxxxxxxx)
	*/
	#define NCT7362_REG_GPIO0_DOUT			0x01		//GPIO0 Output Port Register
	/*
	POR (default: 00000000)
	*/

	#define NCT7362_REG_GPIO0_DOUT_POL		0x02		//GPIO0 Polarity Inversion Register
	/*
	POR (default: 00000000)
	*/

	#define NCT7362_REG_GPIO0_DIR			0x03		//GPIO0 Input/Output Configuration Register
	/*
	This register configures the respective GPIO0x pin as input mode (��1��; by default) or output mode (��0��).
	POR (default: 11111111) (all input)
	*/
	#define NCT7362_REG_GPIO0_DOUT_PM		0x04		//GPIO0 Output Style Register
	/*
	*This register configures the respective GPIO0x pins as level (��0��; by default) or pulse (��1��) output style.
	*Set output port register (Register 01h) to ��0�� before switch the output style to pulse mode.
	POR (default: 00000000)
	*/
	#define NCT7362_REG_GPIO0_PP			0x05		//GPIO0 Output Mode Register
	/*
	*This register configures the respective GPIO0x output pads function as Open-drain (��0��; by default) or Push-pull (��1��) mode
	POR (default: 00000000)
	*/
	#define NCT7362_REG_GPIO0_INT_EN		0x06		//GPIO0 Interrupt Control Register
	/*
	*This register configures the respective GPIO0x pin interrupt control as disable (��0��; by default) or enable (��1��).
	*Clear interrupt status register (Register 07h) before set to enable.
	POR (default: 00000000)
	*/

	#define NCT7362_REG_GPIO0_INT_STS		0x07		//GPIO0 Interrupt Status Register
	/*
	*The registers are interrupt status which can be read clear.
	*Refer to Section 6.3.3 for implementation.
	POR (default: 00000000)
	*/

	#define NCT7362_REG_GPIO0_STRAP			0x08		//GPIO0 Input Latch Data Register
	#define NCT7362_REG_LED0_FREQ_SEL		0x09		//GPIO03 GPIO07 PIN LED Output Configuration Register
	/*
	*Reset : power on reset or SW_RST=1
	Bit1-Bit0: GPIO03 pin LED frequency configuration register
	=11, GPIO03 pin LED frequency = 2 Hz; duty-cycle 50%
	=10, GPIO03 pin LED frequency = 1 Hz; duty-cycle 50%
	=01, GPIO03 pin LED frequency = 0.5 Hz; duty-cycle 50%
	=00, GPIO03 pin LED function is disabled (GPIO03 will be GPIO function.)
	Bit3-Bit2: GPIO07 pin LED frequency configuration register
	=11, GPIO07 pin LED frequency = 2 Hz; duty-cycle 50%
	=10, GPIO07 pin LED frequency = 1 Hz; duty-cycle 50%
	=01, GPIO07 pin LED frequency = 0.5 Hz; duty-cycle 50%
	=00, GPIO07 pin LED function is disabled (GPIO07 will be GPIO function.)
	Bit7-Bit4: Reserved
	*/

	#define NCT7362_REG_GPIO1_DIN		0x10		//GPIO1 Input Port Register
	/*
	POR (default: xxxxxxxx)
	*/
	#define NCT7362_REG_GPIO1_DOUT		0x11		//GPIO1 Output Port Register
	/*
	POR (default: 00000000)
	*/

	#define NCT7362_REG_GPIO1_DOUT_POL		0x12		//GPIO1 Polarity Inversion Register
	/*
	POR (default: 00000000)
	*/

	#define NCT7362_REG_GPIO1_DIR			0x13		//GPIO1 Input/Output Configuration Register
	/*
	This register configures the respective GPIO1x pin as input mode (��1��; by default) or output mode (��0��).
	POR (default: 11111111) (all input)
	*/
	#define NCT7362_REG_GPIO1_DOUT_PM		0x14		//GPIO1 Output Style Register
	/*
	*This register configures the respective GPIO1x pins as level (��0��; by default) or pulse (��1��) output style.
	*Set output port register (Register 01h) to ��0�� before switch the output style to pulse mode.
	POR (default: 00000000)
	*/
	#define NCT7362_REG_GPIO1_PP			0x15		//GPIO1 Output Mode Register
	/*
	*This register configures the respective GPIO1x output pads function as Open-drain (��0��; by default) or Push-pull (��1��) mode
	POR (default: 00000000)
	*/
	#define NCT7362_REG_GPIO1_INT_EN		0x16		//GPIO1 Interrupt Control Register
	/*
	*This register configures the respective GPIO1x pin interrupt control as disable (��0��; by default) or enable (��1��).
	*Clear interrupt status register (Register 07h) before set to enable.
	POR (default: 00000000)
	*/

	#define NCT7362_REG_GPIO1_INT_STS		0x17		//GPIO1 Interrupt Status Register
	/*
	*The registers are interrupt status which can be read clear.
	*Refer to Section 6.3.3 for implementation.
	POR (default: 00000000)
	*/

	#define NCT7362_REG_GPIO1_STRAP			0x18		//GPIO03 GPIO07 PIN LED Output Configuration Register
	#define NCT7362_REG_LED1_FREQ_SEL		0x19		//GPIO13 GPIO17 PIN LED/BEEP Output Configuration Register
	/*
	Bit1-Bit0: GPIO13 pin LED frequency configuration register
	=11, GPIO13 pin LED frequency = 2 Hz; duty-cycle 50%
	=10, GPIO13 pin LED frequency = 1 Hz; duty-cycle 50%
	=01, GPIO13 pin LED frequency = 0.5 Hz; duty-cycle 50%
	=00, GPIO13 pin LED function is disabled (GPIO13 will be GPIO function.)
	Bit3-Bit2: GPIO17 pin LED frequency configuration register
	=11, GPIO17 pin LED frequency = 2 Hz; duty-cycle 50%
	=10, GPIO17 pin LED frequency = 1 Hz; duty-cycle 50%
	=01, GPIO17 pin LED frequency = 0.5 Hz; duty-cycle 50%
	=00, GPIO17 pin LED function is disabled (GPIO17 will be GPIO function when GPIO17_BNL_SEL is set to 0)
	Bit5-Bit4: GPIO17 pin BEEP frequency configuration register
	=11, GPIO17 pin BEEP frequency = 4K Hz; tone = 250 Hz
	=10, GPIO17 pin BEEP frequency = 2K Hz; tone = 10 Hz
	=01, GPIO17 pin BEEP frequency = 1K Hz / 500 Hz; tone= 1 Hz
	=00, GPIO17 pin BEEP function is disabled(GPIO17 will be GPIO function when GPIO17_BNL_SEL is set to 1)
	Bit6: Reserved
	Bit7: GPIO17 pin BEEP or LED output configuration register
	=1, GPIO17 pin is BEEP output
	=0, GPIO17 pin is LED output
	POR (default: 00000000)
	*/

	#define NCT7362_REG_OUT_CONFIG0			0x1C		//INT#/LED/BEEP Output Configuration Register
	/*
	Bit1-Bit0: INT#/LED/BEEP pin output multiplexer register
	=11, output signal is logical high
	=10, output signal is BEEP
	=01, output signal is LED
	=00, output signal is INT#
	Bit2: INT# output mode register
	=1, INT# output is pulse mode
	=0, INT# output is level mode
	Bit3: INT# output polarity inversion register
	=1, INT# output is inverted
	=0, INT# output is retained
	Bit5-Bit4: INT#/LED/BEEP pin LED frequency configuration register
	=11, INT#/LED/BEEP pin LED frequency = 2 Hz; duty-cycle 50%
	=10, INT#/LED/BEEP pin LED frequency = 1 Hz; duty-cycle 50%
	=01, INT#/LED/BEEP pin LED frequency = 0.5 Hz; duty-cycle 50%
	=00, INT#/LED/BEEP pin LED function is disabled
	Bit7-Bit6: INT#/LED/BEEP pin BEEP frequency configuration register
	=11, INT#/LED/BEEP pin BEEP frequency = 4K Hz; tone = 250 Hz
	=10, INT#/LED/BEEP pin BEEP frequency = 2K Hz; tone = 10 Hz
	=01, INT#/LED/BEEP pin BEEP frequency = 1K Hz / 500 Hz; tone= 1 Hz
	=00, INT#/LED/BEEP pin BEEP function is disabled
	POR (default: 00000000)
	*/

	#define NCT7362_REG_OUT_CONFIG1			0x1D		//GPIO and INT#/LED/BEEP Miscellaneous Register
	/*
	Bit0: INT# status control register
	=1, ALERT interrupt status will join to OR operation to INT# function
	=0, ALERT interrupt status will not join to OR operation to INT# function
	Bit3-1: Reserved
	Bit5-4: INT# output pulse width register (It is valid when INT# is configured to pulse output)
	=11, 20 ms
	=10, 10 ms
	September, 2020
	- 24 - Revision 1.1
	=01, 1 ms
	=00, 0.1 ms
	Bit7-6: GPIO output pulse width register (It is valid when GPIO is configured to pulse output and this configuration is valid for all GPIO)
	=11, 20 ms
	=10, 10 ms
	=01, 1 ms
	=00, 0.1 ms
	POR (default: 00000000)
	*/

	#define NCT7362_REG_GPIO_SEL0		0x20		//GPIO00~GPIO04 Pin Function Configuration Register
	/*
	Bit1-0: GPIO00 pin function configuration(NCT7362Y)
	=11, Reserved
	=10, FANIN8
	=01, PWM0
	=00, GPIO00
	Bit3-2: GPIO01 pin function configuration(NCT7362Y)
	=11, Reserved
	=10, FANIN9
	=01, PWM1
	=00, GPIO01
	Bit5-4: GPIO02 pin function configuration(NCT7362Y)
	=11, Reserved
	=10, FANIN10
	=01, PWM2
	=00, GPIO02
	Bit7-6: GPIO03 pin function configuration(NCT7362Y)
	=11, ALERT#
	=10, FANIN11
	=01, PWM3
	=00, GPIO03
	POR (default: 00000000)
	*/

	#define NCT7362_REG_GPIO_SEL1		0x21		//GPIO04~GPIO07 Pin Function Configuration Register
	/*
	Bit1-0: GPIO04 pin function configuration(NCT7362Y/7360Y)
	=11, Reserved
	=10, FANIN12
	=01, PWM4
	=00, GPIO04
	Bit3-2: GPIO05 pin function configuration(NCT7362Y/7360Y)
	September, 2020
	- 25 - Revision 1.1
	=11, Reserved
	=10, FANIN13
	=01, PWM5
	=00, GPIO05
	Bit5-4: GPIO06 pin function configuration(NCT7362Y/7360Y)
	=11, Reserved
	=10, FANIN14
	=01, PWM6
	=00, GPIO06
	Bit7-6: GPIO07 pin function configuration(NCT7362Y/7360Y)
	=11, ALERT#
	=10, FANIN15
	=01, PWM7
	=00, GPIO07
	POR (default: 00000000)
	*/

	#define NCT7362_REG_GPIO_SEL2		0x22		//GPIO10~GPIO13 Pin Function Configuration Register
	/*
	Bit1-0: GPIO10 pin function configuration(NCT7362Y/7360Y)
	=11, Reserved
	=10, FANIN0
	=01, PWM8
	=00, GPIO10
	Bit3-2: GPIO11 pin function configuration(NCT7362Y/7360Y)
	=11, Reserved
	=10, FANIN1
	=01, PWM9
	=00, GPIO11
	Bit5-4: GPIO12 pin function configuration(NCT7362Y/7360Y)
	=11, Reserved
	=10, FANIN2
	=01, PWM10
	=00, GPIO12
	Bit7-6: GPIO13 pin function configuration(NCT7362Y/7360Y)
	=11, ALERT#
	=10, FANIN3
	=01, PWM11
	=00, GPIO13
	POR (default: 00000000)
	*/

	#define NCT7362_REG_GPIO_SEL3		0x23		//GPIO14~GPIO17 Pin Function Configuration Register
	/*
	Bit1-0: GPIO14 pin function configuration(NCT7362Y)
	=11, Reserved
	=10, FANIN4
	=01, PWM12
	=00, GPIO14
	Bit3-2: GPIO15 pin function configuration(NCT7362Y)
	=11, Reserved
	=10, FANIN5
	=01, PWM13
	=00, GPIO15
	Bit5-4: GPIO16 pin function configuration(NCT7362Y)
	=11, Reserved
	=10, FANIN6
	=01, PWM14
	=00, GPIO16
	Bit7-6: GPIO17 pin function configuration(NCT7362Y)
	=11, ALERT#
	=10, FANIN7
	=01, PWM15
	=00, GPIO17
	POR (default: 00000000)
	*/

	#define NCT7362_REG_FADING_LED_CTRL		0x2A		//Fading LED Configuration Register
	/*
	This register configures the step time and enable control of the fading LED. Section 6.7 Fading LED Output has more detail description.
	Bit3-0: Reserved
	Bit6-4: Step time control register
	=111, Keep dark state
	=110, 78.08 ms (12.8125 Hz)
	=101, 39.04 ms (25.625 Hz)
	=100, 19.52 ms (51.25 Hz)
	=011, 9.76 ms (102.5 Hz)
	=010, 4.88 ms (205 Hz)
	=001, 2.44 ms (410 Hz)
	=000, Keep bright state
	Bit7: Fading LED enable control register
	=1, Fading LED is enable
	=0, Fading LED is disable
	POR (default: 00000000)
	*/
	#define NCT7362_REG_FADING_DARK_CTRL		0x2B		//Fading LED Dark Cycle Register
	/*
	This register configures the dark cycle control of the fading LED. Section 6.7 Fading LED Output has more detail description.
	Bit7-0: Dark Cycle register
	=00h ~ FFh (0~255)
	POR (default: 00000000)
	*/
	#define NCT7362_REG_FADING_BRIGHT_CTRL		0x2C		//Fading LED Bright Cycle Register
	/*
	This register configures the bright cycle control of the fading LED. Section 6.7 Fading LED Output has more detail description.

	Bit7-0: Bright Cycle register
	=00h ~ FFh (0~255)
	POR (default: 00000000)
	*/

	#define NCT7362_REG_EN_PWM0		0x38		//PWM0~7 Enable Register
	/*
	Bit[7-0]: PWMx enabled/disabled register, where x = 7~0.
	=0, disabled. The PWMx pin will drive low if the pin is selected to be PWM function.
	=1, enabled. The PWMx pin will output duty-cycle based on FSCPxDUTY, FSCPxDIV and FSCPxCFG registers.
	*NCT7362Y supports PWM0~7.
	*NCT7360Y only supports PWM4~7.
	POR (default: 00000000)
	*/
	#define NCT7362_REG_EN_PWM1		0x39		//PWM8~15 Enable Register
	/*
	Bit[7-0]: PWMx enabled/disabled register, where x = 15~8.
	=0, disabled. The PWMx pin will drive low if the pin is selected to be PWM function.
	=1, enabled. The PWMx pin will output duty-cycle based on FSCPxDUTY, FSCPxDIV and FSCPxCFG registers.
	*NCT7362Y supports PWM8~15.
	*NCT7360Y only supports PWM8~11.
	POR (default: 00000000)
	*/
	#define NCT7362_REG_GPIO0_R_ON		0xE0		//GPIO00~GPIO07 Pull-Up Control register
	/*
	This register configures the internal weak pull-up resistor of GPIO00~GPIO07 I/O pins. The weak pull-up resistor typically is 100Kohm.
	If a bit in this register is set (written with ��1��), the weak pull-up resistor is present.
	If a bit in this register is cleared (written with ��0��), the weak pull-up resistor is absent.
	Bit0: GPIO00 weak pull-up control register
	=1, weak pull-up resistor is present
	=0, weak pull-up resistor is absent
	Bit1: GPIO01 weak pull-up control register
	=1, weak pull-up resistor is present
	=0, weak pull-up resistor is absent
	Bit2: GPIO02 weak pull-up control register
	=1, weak pull-up resistor is present
	=0, weak pull-up resistor is absent
	Bit3: GPIO03 weak pull-up control register
	=1, weak pull-up resistor is present
	=0, weak pull-up resistor is absent
	Bit4: GPIO04 weak pull-up control register
	=1, weak pull-up resistor is present
	=0, weak pull-up resistor is absent
	Bit5: GPIO05 weak pull-up control register
	=1, weak pull-up resistor is present
	=0, weak pull-up resistor is absent
	Bit6: GPIO06 weak pull-up control register
	=1, weak pull-up resistor is present
	=0, weak pull-up resistor is absent
	Bit7: GPIO07 weak pull-up control register
	=1, weak pull-up resistor is present
	=0, weak pull-up resistor is absent
	POR (default: 00000000)
	*/
	#define NCT7362_REG_GPIO1_R_ON		0xE1		//GPIO10~GPIO17 Pull-Up Control register
	/*
	This register configures the internal weak pull-up resistor of GPIO10~GPIO17 I/O pins. The weak pull-up resistor typically is 100Kohm.
	If a bit in this register is set (written with ��1��), the weak pull-up resistor is present.
	If a bit in this register is cleared (written with ��0��), the weak pull-up resistor is absent.
	Bit0: GPIO10 weak pull-up control register
	=1, weak pull-up resistor is present
	=0, weak pull-up resistor is absent
	Bit1: GPIO11 weak pull-up control register
	=1, weak pull-up resistor is present
	=0, weak pull-up resistor is absent
	Bit2: GPIO12 weak pull-up control register
	=1, weak pull-up resistor is present
	=0, weak pull-up resistor is absent
	Bit3: GPIO13 weak pull-up control register
	=1, weak pull-up resistor is present
	=0, weak pull-up resistor is absent
	Bit4: GPIO14 weak pull-up control register
	=1, weak pull-up resistor is present
	=0, weak pull-up resistor is absent
	Bit5: GPIO15 weak pull-up control register
	=1, weak pull-up resistor is present
	=0, weak pull-up resistor is absent
	Bit6: GPIO16 weak pull-up control register
	=1, weak pull-up resistor is present
	=0, weak pull-up resistor is absent
	Bit7: GPIO17 weak pull-up control register
	=1, weak pull-up resistor is present
	=0, weak pull-up resistor is absent
	*NCT7362Y supports GPIO10~17.
	*NCT7360Y only supports GPIO10~13.
	POR (default: 00000000)
	*/

	#define NCT7362_REG_GPIO0_DR12_ON		0xE2		//GPIO00~GPIO07 Drive Sink Current Control register
	/*
	This register configures the drive and sink current of GPIO00~GPIO07 I/O pins. Typically, there are two currents, 8mA or 12mA, which can be selected.
	If a bit in this register is set (written with ��1��), the drive and sink current are 12mA.
	If a bit in this register is cleared (written with ��0��), the drive and sink current are 8mA.

	Bit0: GPIO00 drive and sink current control register
	=1, drive and sink are 12mA
	=0, drive and sink are 8mA
	Bit1: GPIO01 drive and sink current control register
	=1, drive and sink are 12mA
	=0, drive and sink are 8mA
	Bit2: GPIO02 drive and sink current control register
	=1, drive and sink are 12mA
	=0, drive and sink are 8mA
	Bit3: GPIO03 drive and sink current control register
	=1, drive and sink are 12mA
	=0, drive and sink are 8mA
	Bit4: GPIO04 drive and sink current control register
	=1, drive and sink are 12mA
	=0, drive and sink are 8mA
	Bit5: GPIO05 drive and sink current control register
	=1, drive and sink are 12mA
	=0, drive and sink are 8mA
	Bit6: GPIO06 drive and sink current control register
	=1, drive and sink are 12mA
	=0, drive and sink are 8mA
	Bit7: GPIO07 drive and sink current control register
	=1, drive and sink are 12mA
	=0, drive and sink are 8mA
	*NCT7362Y supports GPIO00~07.
	*NCT7360Y only supports GPIO04~07.
	POR (default: 00000000)
	*/

	#define NCT7362_REG_GPIO1_DR12_ON		0xE3		//GPIO10~GPIO17 Drive Sink Current Control register
	/*
	This register configures the drive and sink current of GPIO10~GPIO17 I/O pins. Typically, there are two currents, 8mA or 12mA, which can be selected.
	If a bit in this register is set (written with ��1��), the drive and sink current are 12mA.
	If a bit in this register is cleared (written with ��0��), the drive and sink current are 8mA.

	Bit0: GPIO00 drive and sink current control register
	=1, drive and sink are 12mA
	=0, drive and sink are 8mA
	Bit1: GPIO01 drive and sink current control register
	=1, drive and sink are 12mA
	=0, drive and sink are 8mA
	Bit2: GPIO02 drive and sink current control register
	=1, drive and sink are 12mA
	=0, drive and sink are 8mA
	Bit3: GPIO03 drive and sink current control register
	=1, drive and sink are 12mA
	=0, drive and sink are 8mA
	Bit4: GPIO04 drive and sink current control register
	=1, drive and sink are 12mA
	=0, drive and sink are 8mA
	Bit5: GPIO05 drive and sink current control register
	=1, drive and sink are 12mA
	=0, drive and sink are 8mA
	Bit6: GPIO06 drive and sink current control register
	=1, drive and sink are 12mA
	=0, drive and sink are 8mA
	Bit7: GPIO07 drive and sink current control register
	=1, drive and sink are 12mA
	=0, drive and sink are 8mA
	*NCT7362Y supports GPIO10~17.
	*NCT7360Y only supports GPIO10~13.
	POR (default: 00000000)
	*/

	#define NCT7362_REG_SW_RST		0xFB		//Reset Configuration register
	/*
	Bit6-Bit0: Reserved
	Bit7: Software reset configuration register
	=1, all registers will be reset and back to their default value. (This bit will auto clear.)
	=0, all registers will keep their present value.
	POR (default: 00000000)
	*/

	#define Mode0           0x00
	#define Mode1           0x01
	#define Mode2           0x02

	#define NCT_Zone1_Red           0x90
	#define NCT_Zone1_Green         0x92
	#define NCT_Zone1_Blue          0x94

	#define NCT_Zone2_Red           0x96
	#define NCT_Zone2_Green         0x98
	#define NCT_Zone2_Blue          0x9A

	#define NCT_Zone3_Red           0x9C
	#define NCT_Zone3_Green         0x9E
	#define NCT_Zone3_Blue          0xA0

	#define NCT_Zone4_Red           0xA2
	#define NCT_Zone4_Green         0xA4
	#define NCT_Zone4_Blue          0xA6



	extern void NCT7362_OMCC_led_task_reload(void);
	extern void NCT7362_initial_data(void);
	extern void NCT7362_OMCC_led_task_4zoneKBlighting(void);
	extern void NCT7362_led_init(void);
	extern void NCT7362_led_on_off(void);
	extern void NCT7362_LedWmiMode4Pattern(void);
	extern void NCT7362_LedWmiModeReset(void);
	extern void NCT7362_LedenterS3(void);
	extern void NCT7362_Clear_AllLedbuffer(void);
	extern void NCT7362_factory_lighting4Zone_control_zone(UINT8 Red, UINT8 Green, UINT8 Blue);
	extern void NCT7362_New_Factory_4Zone_Control(void);
	extern void NCT7362_Get_4Zone_KBBL_RGB(BYTE ColorMode, BYTE *RedValue, BYTE *GreenValue, BYTE *BlueValue);
#endif
#endif
