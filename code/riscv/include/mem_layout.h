/*
 * ****************************************************************************
 * mem_layout.h
 * ****************************************************************************
 */

#ifndef __MEM_LAYOUT_H__
#define __MEM_LAYOUT_H__

// **************************************************************************
//  External Symbol
// **************************************************************************
extern char __vma_data_start, _vma_dm_s, _dm_size;

// **************************************************************************
//  Macro define
// **************************************************************************

// **************************************************************************
//  Direct Map Section Define
// **************************************************************************


// Upgrade RAM Code
#define CORE_FLASH_CODE 		__attribute__((section(".core_flash")))
#define CORE_FLASH_CODE2        __attribute__ ((section (".core_flash2")))
#define CORE_FLASH_CODE3        __attribute__ ((section (".core_flash3")))
// HID API Section define


// CheckSum Information define
#define CheckSumInform_RODATA __attribute__((section("._CheckSumInform_RODATA ")))


#define OEM_BOOTBLOCK           __attribute__ ((section ("._oem_bootblock")))
#define OEM_BOOTBLOCK_RODATA 	__attribute__ ((section ("._oem_bootblock_rodata ")))
#define OEM_BBKFLASH1           __attribute__ ((section ("._bbk_flash1")))
#define OEM_BBKFLASH2           __attribute__ ((section ("._bbk_flash2")))

// Upgrade RAM Code
// #define CORE_FLASH_CODE         __attribute__ ((section (".core_flash")))
// #define CORE_FLASH_CODE2        __attribute__ ((section (".core_flash2")))
// #define CORE_FLASH_CODE3        __attribute__ ((section (".core_flash3")))
// #define CORE_FLASH_CODE4        __attribute__ ((section (".core_flash4")))
// #define OEM_VERSION_RODATA __attribute__ ((section ("._OEM_VERSION_RODATA ")))
// #define OEM_CHECKSUM_RODATA __attribute__ ((section ("._code_checksum ")))

 
#define OEM_VERSION_RODATA 
#define OEM_CHECKSUM_RODATA


#endif /* __MEM_LAYOUT_H__ */
