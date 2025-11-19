#//****************************************************************************
#
#//****************************************************************************

COMPLIER_PREFIX_PATH=$(TOOLCHAIN_PREFIX_PATH)
COMPLIER_PREFIX=$(TOOLCHAIN_PREFIX)
COMPLIER_GCC_VERSION=$(TOOLCHAIN_GCC_VERSION)

#
# Compiler
#
CC=$(COMPLIER_PREFIX)-gcc

#
# Assembler
#
AS=$(COMPLIER_PREFIX)-as

#
# Linker
#
Linker=$(COMPLIER_PREFIX)-ld

AR=$(COMPLIER_PREFIX)-ar
NM=$(COMPLIER_PREFIX)-nm
OBJDUMP=$(COMPLIER_PREFIX)-objdump
OBJCOPY=$(COMPLIER_PREFIX)-objcopy
READELF=$(COMPLIER_PREFIX)-readelf

#
# Parameter of compiler
#
LIBRARY_ARCHITECTURE=rv32imac
COMPILER_ABI=ilp32
CDirectives=-g -Os -Wall -Wno-strict-aliasing -Wno-uninitialized -Werror -c -fmessage-length=0\
            -fgnu89-inline -Wno-unused-but-set-variable -Wno-switch-unreachable \
            -march=$(LIBRARY_ARCHITECTURE) -mabi=$(COMPILER_ABI) -mcmodel=medlow -msmall-data-limit=8 -fomit-frame-pointer

LIBRARY_PATH=\
		-L$(COMPLIER_PREFIX_PATH)/$(COMPLIER_PREFIX)/lib/$(LIBRARY_ARCHITECTURE)/$(COMPILER_ABI)\
		-L$(COMPLIER_PREFIX_PATH)/lib/gcc/$(COMPLIER_PREFIX)\$(COMPLIER_GCC_VERSION)/$(LIBRARY_ARCHITECTURE)/$(COMPILER_ABI)\
		-L$(COMPLIER_PREFIX_PATH)/$(COMPLIER_PREFIX)/lib

STD_LIBRARY= -lm -lc -lgcc
INC_STD_LIBRARY=$(LIBRARY_PATH) $(STD_LIBRARY)

#
# Parameter of linker
#
LDirectives=-nostartfiles -static -T LDS/it51300.lds -Map Misc/Map/map.txt -Os -o

#
# LDS file
#
LDS_File=LDS/it51300.lds

comma:= ,
empty:=
slash:=/
space:= $(empty) $(empty)

VPATH = .\code\bbk:\
		.\code\api:\
		.\code\api\debug:\
		.\code\api\direct_map:\
		.\code\api\driver:\
		.\code\chip:\
		.\code\core:\
		.\code\oem:\
		.\code\riscv\boot

#
# path of all header files
#
all_includes=\
	.\code\
	.\code\chip\
	.\code\core\
	.\code\riscv\include\
	.\code\bbk\
	.\code\oem\
	.\code\api\
	.\code\api\debug\
	.\code\api\direct_map

#
# path of all obj files
#
OBJ_PATH = Misc/Obj

#
# all oem obj files
#
OEMFiles=\
	$(OBJ_PATH)/oem_6064.o\
	$(OBJ_PATH)/oem_acpi.o\
	$(OBJ_PATH)/oem_adc.o\
	$(OBJ_PATH)/oem_asm.o\
	$(OBJ_PATH)/oem_adapter.o\
	$(OBJ_PATH)/oem_battery.o\
	$(OBJ_PATH)/oem_cir.o\
	$(OBJ_PATH)/oem_debug.o\
	$(OBJ_PATH)/oem_hp_pln.o\
	$(OBJ_PATH)/oem_ecromlog.o\
	$(OBJ_PATH)/oem_event.o\
	$(OBJ_PATH)/oem_fan.o\
	$(OBJ_PATH)/oem_flash.o\
	$(OBJ_PATH)/oem_gpio.o\
	$(OBJ_PATH)/oem_hostif.o\
	$(OBJ_PATH)/oem_i2c_transfer_tunnel.o\
	$(OBJ_PATH)/oem_init.o\
	$(OBJ_PATH)/oem_irq.o\
	$(OBJ_PATH)/oem_lcd.o\
	$(OBJ_PATH)/oem_led.o\
	$(OBJ_PATH)/oem_lpc.o\
	$(OBJ_PATH)/oem_mailbox.o\
	$(OBJ_PATH)/oem_memory.o\
	$(OBJ_PATH)/oem_ir_sensor.o\
	$(OBJ_PATH)/oem_peci.o\
	$(OBJ_PATH)/oem_686C.o\
	$(OBJ_PATH)/oem_6A6E.o\
	$(OBJ_PATH)/oem_gpu.o\
	$(OBJ_PATH)/oem_ps2.o\
	$(OBJ_PATH)/oem_scantabs.o\
	$(OBJ_PATH)/oem_smbus.o\
	$(OBJ_PATH)/oem_spi.o\
	$(OBJ_PATH)/oem_timer.o\
	$(OBJ_PATH)/oem_barrel.o\
	$(OBJ_PATH)/oem_peakshift.o\
	$(OBJ_PATH)/oem_charger.o\
	$(OBJ_PATH)/oem_charger_isl9241.o\
	$(OBJ_PATH)/oem_charger_isl9238.o\
	$(OBJ_PATH)/oem_charger_isl95522.o\
	$(OBJ_PATH)/oem_charger_bq24800.o\
	$(OBJ_PATH)/oem_charger_bq25728.o\
	$(OBJ_PATH)/oem_pd_ti.o\
	$(OBJ_PATH)/oem_pd_rtk.o\
	$(OBJ_PATH)/oem_pd_hal.o\
	$(OBJ_PATH)/LED_Effect_Audio.o\
	$(OBJ_PATH)/LED_Effect_Boot.o\
	$(OBJ_PATH)/LED_Effect_Boot_Kbd.o\
	$(OBJ_PATH)/LED_Effect_Breathing.o\
	$(OBJ_PATH)/LED_Effect_ColorCycle.o\
	$(OBJ_PATH)/LED_Effect_Confetti.o\
	$(OBJ_PATH)/LED_Effect_Ghosting.o\
	$(OBJ_PATH)/LED_Effect_OMENX.o\
	$(OBJ_PATH)/LED_Effect_Raining.o\
	$(OBJ_PATH)/LED_Effect_Ripple.o\
	$(OBJ_PATH)/LED_Effect_Shift.o\
	$(OBJ_PATH)/LED_Effect_StarLight.o\
	$(OBJ_PATH)/LED_Effect_Static.o\
	$(OBJ_PATH)/LED_Effect_Sun.o\
	$(OBJ_PATH)/LED_Effect_WarmUp.o\
	$(OBJ_PATH)/LED_Effect_WAVE.o\
	$(OBJ_PATH)/LED_Effect_Zoom.o\
	$(OBJ_PATH)/LED_OGH_WMI_CMD.o\
	$(OBJ_PATH)/LED_Perkey_Sync.o\
	$(OBJ_PATH)/OEM_LED_CTRL.o\
	$(OBJ_PATH)/oem_ucsi_ti.o\
	$(OBJ_PATH)/oem_pd_ti_hp_alt_mode.o\
	$(OBJ_PATH)/oem_pd_rtk_hp_alt_mode.o\
	$(OBJ_PATH)/oem_ucsi_rtk.o\
	$(OBJ_PATH)/oem_csmode.o\
	$(OBJ_PATH)/oem_checksum.o\
	$(OBJ_PATH)/oem_power.o\
	$(OBJ_PATH)/oem_uartlib.o\
	$(OBJ_PATH)/oem_uartmsg.o\
	$(OBJ_PATH)/oem_pd_mult.o\
	$(OBJ_PATH)/oem_espi_if.o\
	$(OBJ_PATH)/oem_espi_amd.o\
	$(OBJ_PATH)/oem_espi_intel.o\
	$(OBJ_PATH)/oem_ocp.o\
	$(OBJ_PATH)/oem_swpe.o\
	$(OBJ_PATH)/oem_main.o\
	$(OBJ_PATH)/oem_keyboard.o\
	$(OBJ_PATH)/oem_apml.o\
	$(OBJ_PATH)/oem_rtc.o\
	$(OBJ_PATH)/oem_io830x.o\
	$(OBJ_PATH)/oem_io8013.o\
	$(OBJ_PATH)/oem_leddrv_tlc59116.o\
	$(OBJ_PATH)/oem_leddrv_nct7362.o\
	$(OBJ_PATH)/oem_leddrv_nxp9955b.o\
	$(OBJ_PATH)/oem_leddrv_hal.o\
	$(OBJ_PATH)/oem_pmic_mps_cpu.o\
	$(OBJ_PATH)/oem_pmic_mps_gpu.o\
	$(OBJ_PATH)/oem_pmic_aos.o\
	$(OBJ_PATH)/oem_pmic_richtek.o\
	$(OBJ_PATH)/oem_pmic_upi.o\
	$(OBJ_PATH)/oem_pmic_rt3700.o\
	$(OBJ_PATH)/oem_pmic_rt3638.o\
	$(OBJ_PATH)/oem_pmic_rt3645.o\
	$(OBJ_PATH)/oem_anx74xx.o\
	$(OBJ_PATH)/oem_anx7494.o\
	$(OBJ_PATH)/oem_pmic_hal.o\
	$(OBJ_PATH)/oem_board.o\
	$(OBJ_PATH)/oem_hp_ogh.o\
	$(OBJ_PATH)/com_espi.o\
	$(OBJ_PATH)/com_counter.o\
	$(OBJ_PATH)/com_erpmc.o\
	$(OBJ_PATH)/com_hmac.o\
	$(OBJ_PATH)/com_sha.o\
	$(OBJ_PATH)/oem_max6958.o\
	$(OBJ_PATH)/oem_sw_watchdog.o\
	$(OBJ_PATH)/oem_powerlimit.o\
	$(OBJ_PATH)/oem_5vstb.o\
	$(OBJ_PATH)/oem_thermal_sensor.o\
	$(OBJ_PATH)/oem_thermal_sensor_nct.o\
	$(OBJ_PATH)/oem_thermal_sensor_gmt.o\
	$(OBJ_PATH)/oem_mcu_keyboard.o\
	$(OBJ_PATH)/ti_tps6699x.o\
	$(OBJ_PATH)/tfu.o\
	$(OBJ_PATH)/oem_ver.o

#
# ec api obj files
#
OBJ_API_EC=\
	$(OBJ_PATH)/direct_map.o\
	$(OBJ_PATH)/api_pwm.o\
	$(OBJ_PATH)/api_m1k.o\
#  $(OBJ_PATH)/api_adc.o\
#	$(OBJ_PATH)/api_dac.o\
#	$(OBJ_PATH)/api_etwd.o\
#	$(OBJ_PATH)/api_gpio.o\
#	$(OBJ_PATH)/api_i2c_slave.o\
#	$(OBJ_PATH)/api_intc.o\
#	$(OBJ_PATH)/api_ow.o\
#	$(OBJ_PATH)/api_peci.o\
#	$(OBJ_PATH)/api_sha1.o\
#	$(OBJ_PATH)/api_sspi.o\
#	$(OBJ_PATH)/api_wuc.o


#
# To link [api_xxx.o] if related api function be used.
#
OBJ_API_EC_Link=\
	$(OBJ_PATH)/direct_map.o\
  $(OBJ_PATH)/api_pwm.o\
  $(OBJ_PATH)/api_m1k.o\
#  $(OBJ_PATH)/api_adc.o\
#	$(OBJ_PATH)/api_dac.o\
#	$(OBJ_PATH)/api_etwd.o\
#	$(OBJ_PATH)/api_gpio.o\
#	$(OBJ_PATH)/api_i2c_slave.o\
#	$(OBJ_PATH)/api_intc.o\
#	$(OBJ_PATH)/api_ow.o\
#	$(OBJ_PATH)/api_peci.o\
#	$(OBJ_PATH)/api_sha1.o\
#	$(OBJ_PATH)/api_sspi.o\
#	$(OBJ_PATH)/api_wuc.o

#
# all core obj files
#
COREFiles=\
	$(OBJ_PATH)/core_acpi.o\
	$(OBJ_PATH)/core_asm.o\
	$(OBJ_PATH)/core_flash.o\
	$(OBJ_PATH)/core_flash_m1k.o\
	$(OBJ_PATH)/core_gpio.o\
	$(OBJ_PATH)/core_hostif.o\
	$(OBJ_PATH)/core_init.o\
	$(OBJ_PATH)/core_irq.o\
	$(OBJ_PATH)/core_main.o\
	$(OBJ_PATH)/core_memory.o\
	$(OBJ_PATH)/core_port6064.o\
	$(OBJ_PATH)/core_ps2.o\
	$(OBJ_PATH)/core_scan.o\
	$(OBJ_PATH)/core_smbus.o\
	$(OBJ_PATH)/core_timer.o\
	$(OBJ_PATH)/core_xlt.o\
	$(OBJ_PATH)/core_power.o
#       $(OBJ_PATH)/core_i2c.o\
#        $(OBJ_PATH)/core_espi.o

#
# all common obj files
#
CommonFiles=\

#
# all riscv obj files
#
RISCVFiles=\
	$(OBJ_PATH)/crt0.o\
	$(OBJ_PATH)/os_cpu_a.o

#
# debug obj files
#
APIFiles_Debug=\
	$(OBJ_PATH)/debug_print.o\
	$(OBJ_PATH)/debug_ns16550.o

BBKFiles=\
	$(OBJ_PATH)/bbk_main.o\
	$(OBJ_PATH)/bbk_gpio.o\
	$(OBJ_PATH)/bbk_service.o\
	$(OBJ_PATH)/bbk_spi.o\
	$(OBJ_PATH)/bbk_api_m1k.o\
	$(OBJ_PATH)/bbk_table1.o\
	$(OBJ_PATH)/bbk_table2.o

#
# all obj files
#
OBJS=\
	$(BBKFiles)\
	$(OEMFiles)\
	$(COREFiles)\
	$(RISCVFiles)\
	$(APIFiles_Debug)\
	$(CommonFiles)

#//****************************************************************************
# LIB setting for linker
#//****************************************************************************
LIB_DIR=-Lcode\lib

LIB_NAME=
ifeq	($(BUILD_SRC),0)
	-lUSB
endif

#//****************************************************************************
#
#//****************************************************************************
ITE_DEFS=-D__DISABLE_UART_AUTO_CLK_GATING__\
		-DENABLE_IVT_MAP_TO_FLASH\

#//****************************************************************************
#
#//****************************************************************************

CFLAGS += -fpack-struct=1

#//****************************************************************************
# Target :
#//****************************************************************************
ALL:iteec.bin

#//****************************************************************************
# Hex file to bin file and obj dump.
# Syntax :
#//****************************************************************************
iteec.bin:iteec.adx
		$(OBJCOPY) -S -O binary iteec.adx iteec.bin
		$(NM) -n -S -l -C iteec.adx > misc/map/symbol.txt
		$(READELF) -a iteec.adx > misc/map/readelf.txt
		$(OBJDUMP) -S -l -x -d -C iteec.adx > misc/map/objdump.txt

#//****************************************************************************
# Link all obj fils and lib
#//****************************************************************************
iteec.adx:$(OBJS)$(OBJ_API_EC)
	$(Linker) $(LDirectives) iteec.adx $(OBJS) $(OBJ_API_EC_Link) $(INC_STD_LIBRARY) $(LIB_DIR)

#//****************************************************************************
#
#//****************************************************************************

#//****************************************************************************
# Compile oem file
#//****************************************************************************
$(OBJ_PATH)/%.o:%.c $(subst $(space),/*.h ,$(all_includes))/*.h
		$(CC) $(CDirectives) $(ITE_DEFS) $(CFLAGS) $(subst .\code, -I.\code,$(all_includes)) -o $(OBJ_PATH)\$*.o $<

$(OBJ_PATH)/crt0.o:code\riscv\boot\crt0.s $(subst $(space),/*.h ,$(all_includes))/*.h
		$(CC) $(CDirectives) $(ITE_DEFS) $(CFLAGS) $(subst .\code, -I.\code,$(all_includes)) -o $(OBJ_PATH)\crt0.o code\riscv\boot\crt0.S

$(OBJ_PATH)/os_cpu_a.o:code\riscv\boot\os_cpu_a.s $(All_Include)
		$(CC) $(CDirectives) $(ITE_DEFS) $(CFLAGS) $(subst .\code, -I.\code,$(all_includes)) -o $(OBJ_PATH)\os_cpu_a.o code\riscv\boot\os_cpu_a.S