/* -----------------------------------------------*/
/* ROM code linker script, for normal executables */
/* -----------------------------------------------*/

OUTPUT_FORMAT("elf32-littleriscv", "elf32-littleriscv", "elf32-littleriscv")
OUTPUT_ARCH("riscv")


/* -----------------------------------------------*/
/*                                                */
/*                                                */
/*                                                */
/*                                                */
/*                                                */
/*                                                */
/*                                                */
/*                                                */
/*                                                */
/*                                                */
/* -----------------------------------------------*/
MEMORY
{
	ILM_BASE_ISR_IVT (RX)   : ORIGIN = 0x00000000, LENGTH = 1k
	ILM_BBK_RAM_CODE1 (RX)  : ORIGIN = 0x00000400, LENGTH = 1K
	ILM_BBK_RAM_CODE2 (RX)  : ORIGIN = 0x00000800, LENGTH = 1K
	ILM_BASE_BBK (RX)       : ORIGIN = 0x00000C00, LENGTH = 5K	
	
	ILM_BASE_ISR (RX)       : ORIGIN = 0x00002000, LENGTH = 512
	ILM_BASE_OEM_VER (RX) 	: ORIGIN = 0x00002200, LENGTH = 512
	ILM_BASE_TEXT_ISR (RX)  : ORIGIN = 0x00002400, LENGTH = 1k   
	ILM_BASE_MAIN (RX)      : ORIGIN = 0x00002800, LENGTH = 1K
	
	/* -------------------------------------------------------------*/
	/* for 128K e-flash                                             */
	/* -------------------------------------------------------------*/
	/* ILM_BASE_TEXT (RX)      : ORIGIN = 0x00001000, LENGTH = 124K */
	/* ILM_BASE_TEXT (RX)      : ORIGIN = 0x00002C00, LENGTH = 117K */

	/* -------------------------------------------------------------*/
	/* for 192K e-flash                                             */
	/* -------------------------------------------------------------*/
	/* ILM_BASE_TEXT (RX) 	: ORIGIN = 0x00001000, LENGTH = 188K	*/
	/*   ILM_BASE_TEXT (RX) 	: ORIGIN = 0x00002C00, LENGTH = 181244 */	 /* reserve 4K size for special used */

	/* -------------------------------------------------------------*/
	/* for 256k e-flash                                             */
	/* -------------------------------------------------------------*/     
	/*   ILM_BASE_TEXT (RX) 	: ORIGIN = 0x00002C00, LENGTH = 246780	*/   /* reserve 4K size for special used */
	
	ILM_BASE_TEXT (RX) 	: ORIGIN = 0x00002C00, LENGTH = 0x3A400          /* reserve 4K size for special used */
	ILM_BASE_RICHTEK_TEXT (RX) : ORIGIN = 0x0003D000, LENGTH = 0x1000
    ILM_BASE_TFU_TEXT (RX) : ORIGIN = 0x0003E000, LENGTH = 0x0FFC     
    ILM_BASE_CHKSUM (RX) : ORIGIN = 0x0003EFFC, LENGTH = 4100            /* check sum + 4k rom log */

  /* -------------------------------------------------------------*/
  /* 0x000800000 ~ 0x0008001FF, 512 bytes for CORE feature        */
  /* 0x000800200 ~ 0x0008003FF, 512 bytes                         */
  /* 0x000800400 ~ 0x0008016FF, 4864 bytes for OEM                */
  /* 0x000801700 ~ 0x0008017FF, 256 bytes for RAM Debug           */
  /* 0x000801800 ~ 0x000801FFF, 2048 bytes for linker and stack   */
  /* 0x000802000 ~            , reserve / M1k Buffer              */
  /* 0x000803000              ,Stack area : start point           */
  /*                          ,(0x000803000 for original ,        */ 
  /*                                         change by project)   */
  /* -------------------------------------------------------------*/ 
  /* DLM_BASE   (ARW)       : ORIGIN = 0x000801800, LENGTH = 2k   */
	
  /*-------------------------------------------------------------*/
  /* 0x000800000 ~ 0x000801FFF, OEM                              */ 
  /* 0x000802000 ~ 0x0008024FF, OEM                              */ 
  /* 0x000802500 ~ 0x0008027FF, PECI/OOB/ERPMC reserved          */ 
  /* 0x000802800 ~            , 2048 bytes for linker            */ 
  /* 0x000803000 ~            ,                                  */   
  /* 0x000805C00              ,Stack area : start point          */
  /* 0x000806000 ~ 0x0008063ff, M1K_Buffer                       */
  /* 0x000806400 ~ 0x0008067ff, SHA_BUFFER                       */                 	
  /*-------------------------------------------------------------*/	
	DLM_BASE   (ARW)          : ORIGIN = 0x000802800, LENGTH = 2k
}

/* -----------------------------------------------*/
/* define entry point of the program              */
/* -----------------------------------------------*/
ENTRY(_code_start)

SECTIONS
{
	/* -----------------------------------------------*/
	/* 000000h ~ 0003FFh (1k)                        */
	/* -----------------------------------------------*/
	._isr_ivt ORIGIN(ILM_BASE_ISR_IVT) :
	{
		PROVIDE (__isr_ivt_begin = .);
		*(.ite51300_init)
		PROVIDE (__isr_ivt_end = .);
	} > ILM_BASE_ISR_IVT

	/* -----------------------------------------------*/
	/* 000400h ~ 0007FFh							  */
	/* -----------------------------------------------*/
	._bbk_ramcode1 ORIGIN(ILM_BBK_RAM_CODE1) :
	{
		PROVIDE (__bbk_ramcode_begin1 = .);
		KEEP(*(._bbk_flash1))
	} > ILM_BBK_RAM_CODE1

	/* -----------------------------------------------*/
	/* 000800h ~ 000BFFh							  */
	/* -----------------------------------------------*/
	._bbk_ramcode2 ORIGIN(ILM_BBK_RAM_CODE2) :
	{
		PROVIDE (__bbk_ramcode_begin2 = .);
		KEEP(*(._bbk_flash2))
	} > ILM_BBK_RAM_CODE2

	/* -----------------------------------------------*/
	/* 000C00h ~ 001FFFh							  */
	/* -----------------------------------------------*/
	._bbk ORIGIN(ILM_BASE_BBK) :
	{
		PROVIDE (__text_begin = .);
		KEEP(*(._code_start))					/* code start fix address */
		PROVIDE (__text_end = .);

		. = ALIGN(0x200);
		PROVIDE (__bbk_begin = .);
		KEEP(*(._oem_bootblock))
		KEEP(*(._oem_bootblock_rodata))
		PROVIDE (__bbk_end = .);

	} > ILM_BASE_BBK	
		
	
	/* -----------------------------------------------*/
	/* 002000h ~ 0021FFh (512)                        */
	/* -----------------------------------------------*/
	._isr ORIGIN(ILM_BASE_ISR) :
	{
		PROVIDE (__isr_begin = .);
		*(.ite51300_isr)
		*(._Interrupt_HW0)
		*(._Interrupt_HW1)		
		PROVIDE (__isr_end = .);
	} > ILM_BASE_ISR

	/* -----------------------------------------------*/
	/* 002200h ~ 0023FFh (512)                        */
	/* -----------------------------------------------*/
	._oem_version ORIGIN(ILM_BASE_OEM_VER) :
	{
		PROVIDE (__OemVersion_func_begin = .);		
		*(._OEM_VERSION_RODATA)	
		PROVIDE (__OemVersion_func_end = .);
	} > ILM_BASE_OEM_VER

	/* -----------------------------------------------*/
	/* 002400h ~ 0027FFh (1K)                        */
	/* -----------------------------------------------*/
	._text_isr ORIGIN(ILM_BASE_TEXT_ISR):
	{
		PROVIDE (__text_isr_begin = .);
		*(._Isr_Int1)
		*(._General_Exception)
		PROVIDE (__text_isr_end = .);
	} > ILM_BASE_TEXT_ISR
	
	
	/* -----------------------------------------------*/
	/* 002800h ~ 002BFFh (1K)                         */
	/* -----------------------------------------------*/
	._main ORIGIN(ILM_BASE_MAIN) :
	{
		PROVIDE (__main_func_begin = .);
		*(.func__main)		/* main function fix address */
		PROVIDE (__main_func_end = .);
	} > ILM_BASE_MAIN


	/* -----------------------------------------------*/
	/* 002C00h ~                                      */
	/* -----------------------------------------------*/
	.text ORIGIN(ILM_BASE_TEXT):
	{
		PROVIDE (__Flash_begin = .);
		*(.core_flash)
		*(.core_flash_reset_immu)
		PROVIDE (__Flash_end = .);
		
		. = ALIGN(0x400);        
		PROVIDE (__Flash_begin2 = .);
		*(.core_flash2)
		PROVIDE (__Flash_end2 = .);   
      
		. = ALIGN(0x400);        
		PROVIDE (__Flash_begin3 = .);
		*(.core_flash3)
		PROVIDE (__Flash_end3 = .);

		. = ALIGN(0x100);        

		*( ._ISR_RODATA )
		*( ._ISR_CODE )
		*( ._ISR_CODE_OEM )
		*core_smbus.o (.text .text.* .rodata .rodata.*)
		*core_acpi.o (.text .text.* .rodata .rodata.*)
		*core_hostif.o (.text .text.* .rodata .rodata.*)
		*core_main.o (.text .text.* .rodata .rodata.*)
		*core_port6064.o (.text .text.* .rodata .rodata.*)
		*core_power.o (.text .text.* .rodata .rodata.*)
		*core_ps2.o (.text .text.* .rodata .rodata.*)
		*core_scan.o (.text .text.* .rodata .rodata.*)
		*core_timer.o (.text .text.* .rodata .rodata.*)
		*core_xlt.o (.text .text.* .rodata .rodata.*)

		*libc.a:*memcpy.o (.text .text.*)
		*libc.a:*memset.o (.text .text.*)
		*libc.a:*memcmp.o (.text .text.*)
		*libc.a:*abs.o (.text .text.*)
		*libc.a:*strncpy.o (.text .text.*)

		PROVIDE (_text_s = .);
		*(.text .text.*)
	} > ILM_BASE_TEXT

	._oem_checksum ORIGIN(ILM_BASE_CHKSUM) :
	{
		KEEP(*(._code_checksum))
	} > ILM_BASE_CHKSUM

	._oem_richtek_data ORIGIN(ILM_BASE_RICHTEK_TEXT) :
	{
   		FILL(0xFFFFFFFF);
   		. = ORIGIN(ILM_BASE_RICHTEK_TEXT) + LENGTH(ILM_BASE_RICHTEK_TEXT) - 4;
   		BYTE(0xDD)
    	BYTE(0xEE)
    	BYTE(0xAA)
   		BYTE(0xDD)
	} > ILM_BASE_RICHTEK_TEXT

	._oem_ti_tfu ORIGIN(ILM_BASE_TFU_TEXT) :
	{ 
		KEEP(*(._code_tfu))      
   		FILL(0xFFFFFFFF);
   		. = ORIGIN(ILM_BASE_TFU_TEXT) + LENGTH(ILM_BASE_TFU_TEXT) - 4;
   		BYTE(0xDD)
    	BYTE(0xEE)
    	BYTE(0xAA)
   		BYTE(0xDD)
	} > ILM_BASE_TFU_TEXT    
	
	/* -----------------------------------------------*/
	/* -----------------------------------------------*/
	.rodata :
	{    
	    . = ALIGN(8);	
		_rodata_s = .;
	    *(.srodata .srodata.* )
		. = ALIGN(8);

		PROVIDE (__rodata_begin = .);

		*(.rodata .rodata.* .gnu.linkonce.r.*)
		PROVIDE (__rodata_end = .);
	} > ILM_BASE_TEXT

	   
	/* -----------------------------------------------*/
	/* -----------------------------------------------*/
	.data ORIGIN(DLM_BASE) :
	{
		*os_cpu_a.o (.data .data.* .sdata .sdata.* )
		. = ALIGN(4);
		_data_s = .;
		*( .sdata .sdata.* )	
		. = ALIGN(4);
		*( .data .data.* .gnu.linkonce.d.* )
		. = ALIGN(4);
	} > DLM_BASE AT>ILM_BASE_TEXT
	PROVIDE (__lma_data_start = LOADADDR(.data));
	PROVIDE (__vma_data_start = ADDR(.data));
	PROVIDE (__data_size = SIZEOF(.data));
	. = ALIGN(4);

	.bss (NOLOAD):
	{	
		. = ALIGN(4);
		_bss_s = .;
		*( .sbss .sbss.* .gnu.linkonce.sb.*)
		. = ALIGN(4);
		*( .bss .bss.* .scommon .scommon.* COMMON .gnu.linkonce.b.* )
		. = ALIGN(4);
		/* Align here to ensure that the .bss section occupies space up to
		_end.  Align after .bss to ensure correct alignment even if the
		.bss section disappears because there are no input sections.  */
	} > DLM_BASE
	PROVIDE (__vma_bss_end = .);
	PROVIDE (__vma_bss_start = ADDR(.bss));
	PROVIDE (__bss_size = SIZEOF(.bss));
	PROVIDE (_end = .);

  .fill :
  {
  FILL(0xFFFFFFFF);
  . = ORIGIN(ILM_BASE_TEXT) + LENGTH(ILM_BASE_TEXT) - 4;
  BYTE(0xDD)
  BYTE(0xEE)
  BYTE(0xAA)
  BYTE(0xDD)
   ___rom_at = .;
  } > ILM_BASE_TEXT


	/* ----------------------------------------------- */
	/* ----------------------------------------------- */
	/DISCARD/ (NOLOAD):
	{
		
	}

	/* -----------------------------------------------*/
	/* Symbol Address                                */
	/* -----------------------------------------------*/
	PROVIDE (_stack_ec = 0x000805C00);
	PROVIDE (_SDA_BASE_ = 0x000800000);     
	PROVIDE (_FP_BASE_  = 0x000800000);

	/* -----------------------------------------------*/
	/* For init. clear sram                           */
	/* -----------------------------------------------*/
	PROVIDE (__DLM_BASE_ADDR = 0x000800000);	
	PROVIDE (__DLM_SIZE = 0x00008000);

}

