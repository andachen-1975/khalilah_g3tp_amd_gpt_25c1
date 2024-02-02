/*
 * Startup Code for RISC-V Core
 *
 * Copyright (c) 2017 Microsemi Corporation.
 * Copyright (c) 2017 Padmarao Begari <Padmarao.Begari@microsemi.com>
 *
 * SPDX-License-Identifier: GPL-2.0+
 */

#include "../include/config.h"
#include "../../oem/oem_project.h"

##*****************************************************************************
##
##	startup.s
##
##	ITE-51300 startup code
##
##*****************************************************************************

#define bal jal

## ****************************************************************************
##
## ****************************************************************************
    .file   "crt0.S"
    .section .ite51300_init,"ax"
    .globl _code_start
    
    
    
    .align 3

_code_start:
    j handle_reset
    
nmi_vector:
    j nmi_vector

trap_vector:
    j trap_entry

.org 0x40
.balign	16    
signature:
	##.align 4
	## **********************************************************************************
	##       0    1    2    3    4    5    6    			 7
    .byte       0xA5,0xA5,0xA5,0xA5,0xA5,0xA5,EC_Signature_7th,EC_Signature_Flag
    ##       8    9   10   11   12    13               14   15
    .byte       0x85,0x12,0x5A,0x5A,0xAA,EC_Signature_Addr,0x55,0x55

	## **********************************************************************************
	.byte  'I','T','E','5','1','3','0','0','-','S','B','-','V','.','0','0','1'
	
	.byte  '2','0','2','3','0','8','0','0'


.org 0x100
.align 4
##x1~x31 , General Purpose Registers
handle_reset:
    li x1, 0
    li x2, 0
    li x3, 0
    li x4, 0
    li x5, 0
    li x6, 0
    li x7, 0
    li x8, 0
    li x9, 0
    li x10, 0
    li x11, 0
    li x12, 0
    li x13, 0
    li x14, 0
    li x15, 0
    li x16, 0
    li x17, 0
    li x18, 0
    li x19, 0
    li x20, 0
    li x21, 0
    li x22, 0
    li x23, 0
    li x24, 0
    li x25, 0
    li x26, 0
    li x27, 0
    li x28, 0
    li x29, 0
    li x30, 0
    li x31, 0
    

    ## ---------------------------------------------------
    ## Set IVT Base Addr mtvec
    ## ---------------------------------------------------
    
    ##csrr/csrw: r/w CSR reg
    ##csrwi:Write CSR, immediate
    
    la    t0, trap_entry
    
    ##mtvec : Machine Trap-Vector Base-Address Register    
    
    csrw  mtvec, t0
    
#    csrr  t1,mtvec
#    
#tony_debug:
#		nop
#		nop
#		nop
#		j    tony_debug
    
    
    ##mscratch : Machine Scratch Register
    
    csrw  mscratch, x0
    
    ##mstatus : Machine status register
    
    csrwi mstatus, 0
    
    ##Machine Trap Delegation Registers
    ##mideleg : machine interrupt delegation register
    
    csrwi mideleg, 0
    
    ## medeleg : machine exception delegation register
    
    csrwi medeleg, 0
    
    ##Machine Interrupt Registers
    ##mie : Machine interrupt-enable register
        
    csrwi mie, 0
        
    ## ---------------------------------------------------
    ## Set sp, gp
    ## ---------------------------------------------------
    la   sp, _stack_ec  ## init SP
    
    #auipc	sp,0x70c  
    #addi	sp,sp,-350
    	
    addi sp, sp, -8    
    la	 gp, _SDA_BASE_

    ## ---------------------------------------------------
    ## Init clear sram (Core and OEM SRAM) -- [0x00800000 ~ 0x00801FFF]
    ## ---------------------------------------------------	
    lui   t1, %hi(__DLM_SIZE)          ## Check Size != 0
    addi  t1, t1, %lo(__DLM_SIZE)
    beqz  t1, 6f
    lui   t0, %hi(__DLM_BASE_ADDR)     /* To clear SRAM 0x00800000 ~ 0x00803FFF */
    addi  t0, t0, %lo(__DLM_BASE_ADDR)
_clear_sram:
    sb    x0, 0(t0)
    addi  t0, t0, 1
    addi  t1, t1, -1
    bnez  t1, _clear_sram
6:
    ## ---------------------------------------------------
    ## Init DATA Section
    ## ---------------------------------------------------
    lui   t1, %hi(__data_size)          ## Check Size != 0
    addi  t1, t1, %lo(__data_size)
    beqz  t1, 5f
    lui   t0, %hi(__lma_data_start)		/* eFLASH */
	addi  t0, t0, %lo(__lma_data_start)
    lui   t2, %hi(__vma_data_start)		/* SRAM */
	addi  t2, t2, %lo(__vma_data_start)
2:
    lb    t3, 0(t0)
    sb 	  t3, 0(t2)
    addi  t1, t1, -1
    addi  t0, t0, 1
    addi  t2, t2, 1
    bnez  t1, 2b
5:
    ## ---------------------------------------------------
    ## Init BSS Section
    ## ---------------------------------------------------
    lui   t1, %hi(__bss_size)           ## Check Size != 0
    addi  t1, t1, %lo(__bss_size)
    beqz  t1, 4f
    lui   t0, %hi(__vma_bss_start)		/* SRAM */
    addi  t0, t0, %lo(__vma_bss_start)
3:	
    sb    x0, 0(t0)
    addi  t0, t0, 1
    addi  t1, t1, -1
    bnez  t1, 3b
4:
    ## ---------------------------------------------------
    ## For OME EC start up function
    ## ---------------------------------------------------
    ##bnez  $r15, 8f
    ##bal   Oem_StartUp		    ## For OME EC start up function
    ##bal Core_Init_ClearRam
    ##bal Init_ClearRam
    ##bal   CheckResetSource
8:
    ##bal   main	
    bal   bbk_main	
  
1:
	j    1b

    .align 2
	.size _code_start, .-_code_start
    .end
