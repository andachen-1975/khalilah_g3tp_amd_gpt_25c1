/*
 * ****************************************************************************
 * (10XXh) Shared Memory Flash Interface Bridge (SMFI)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{

/* FBIU Configuration */
#define FBCFG ECReg(EC_Register_Base_Address + 0x1000)

/* Flash Programming Configuration Register */
#define FPCFG ECReg(EC_Register_Base_Address + 0x1001)
//----------------------------------------------------------------------------
#define FPCFG_AFSTBY     BIT(6)  /*(R/W) Auto Flash Standby */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Shared Memory EC Control and Status */
#define SMECCS ECReg(EC_Register_Base_Address + 0x1020)
//----------------------------------------------------------------------------
#define SMECCS_HSEMIE    BIT(7)  /*(R/W) Host Semaphore Interrupt Enable */
#define SMECCS_HSEMW     BIT(6)  /*(R/WC) Host Semaphore Write */
#define SMECCS_HOSTWA    BIT(5)  /*(R/W) Host Write Allow*/
#define LKPRR           BIT(2)
#define SMECCS_HERES_Mask  0x18  /*(R) [4-3] Host Error Response */
enum _SMFI_SMECCS_HERES_enum {  
    CnstSMECCS_HERES_ReadBack_FFh = 0x08, //01b
};
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Shared Memory Host Semaphore */
#define SMHSR ECReg(EC_Register_Base_Address + 0x1022)
//----------------------------------------------------------------------------
#define SMHSR_CSEM_Mask  0xF0  /*(R/W) [7-4] EC Semaphore (CSEM3-0) */
#define SMHSR_HSEM_Mask  0x0F  /*(R) [3-0] Host Semaphore (HSEM3-0) */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Flash Control Register 8 */
#define FLHCTRL8R ECReg(EC_Register_Base_Address + 0x1030)
//----------------------------------------------------------------------------
#define FLHCTRL8R_QP_Mask  0x60  /*( ) [6-5] Quad Program (QP[1:0]) */
enum _SMFI_FLHCTRL8R_QP_enum {  
    CnstFLHCTRL8R_QP_02h = 0x00, //00b (Single)
    CnstFLHCTRL8R_QP_32h = 0x20, //01b (quad)
    CnstFLHCTRL8R_QP_38h = 0x40, //10b (quad)
};
#define FLHCTRL8R_SCE1MINHW_Mask 0x07  /*(R/W) [2-0]  FSCE1# Min High Width */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Flash Control Register 1	*/
#define FLHCTRL1R ECReg(EC_Register_Base_Address + 0x1031)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
//#define --		    BIT(7)  /* Reserved */
//#define --		    BIT(6)  /* Reserved */
/*
 * SPI Flash Read Mode
 * 11b: Uses “Fast Read Dual Input/Output (DIOFR)” cycle (instruction = BBh)
 * 10b: Uses “Fast Read Dual Output (DOFR)” cycle (instruction = 3Bh)
 * 01b: Uses “Fast Read (FREAD)” cycle (instruction = 0Bh)
 * 00b: Uses “Read” cycle (instruction = 03h)
 */
#define SPIFR1 BIT(5)
#define SPIFR0 BIT(4)
#define LFSW1T BIT(3) /* Serial Wait 1T */
//#define --		    BIT(2)  /* Reserved */
//#define --		    BIT(1)  /* Reserved */
//#define --		    BIT(0)  /* Reserved */
//----------------------------------------------------------------------------
#define FLHCTRL1R_SPIFR_Mask  0x70  /*(R/W) [6-4] SPI Flash Read Mode */
enum _SMFI_FLHCTRL1R_enum {  
    CnstFLHCTRL1R_Read_Mode_03h = 0x00, //000b
    CnstFLHCTRL1R_Read_Mode_0Bh = 0x10, //001b (def)
    CnstFLHCTRL1R_Read_Mode_3Bh = 0x20, //010b
    CnstFLHCTRL1R_Read_Mode_BBh = 0x30, //011b
    CnstFLHCTRL1R_Read_Mode_EBh = 0x40, //100b
    CnstFLHCTRL1R_Read_Mode_6Bh = 0x50, //101b
	}; 

#define FLHCTRL1R_LFSW1T BIT(3) /*(R/W)  Serial Wait 1T (Always write 1 to it)*/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Flash Control Register 2 */
#define FLHCTRL2R ECReg(EC_Register_Base_Address + 0x1032)
//----------------------------------------------------------------------------
#define FLHCTRL2R_SCEMINRHW_Mask  0x30  /*(R/W) [5-4] FSCE# Min Read High Width */
enum _SMFI_FLHCTRL2R_SCEMINRHW_enum {  
    CnstFLHCTRL2R_SCEMINRHW_Disable = 0x00, //00b (def)
    CnstFLHCTRL2R_SCEMINRHW_1_5T = 0x20, //10b (1.5T)
	}; 

#define FLHCTRL2R_SCEMINHW_Mask 0x07   /*(R/W) [2-0] FSCE# Min High Width */
enum _SMFI_FLHCTRL2R_SCEMINHW_enum {  
    CnstFLHCTRL2R_SCEMINHW_1_5T = 0x01, //001b (1.5T) 
    CnstFLHCTRL2R_SCEMINHW_2_5T = 0x02, //010b (2.5T)
    CnstFLHCTRL2R_SCEMINHW_3_5T = 0x03, //011b (3.5T)(def)
    CnstFLHCTRL2R_SCEMINHW_4_5T = 0x04, //100b (4.5T)
    CnstFLHCTRL2R_SCEMINHW_5_5T = 0x05, //101b (5.5T)
    CnstFLHCTRL2R_SCEMINHW_6_5T = 0x06, //110b (6.5T)
	}; 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Control 2 Register */
#define HCTRL2R ECReg(EC_Register_Base_Address + 0x1036)
//----------------------------------------------------------------------------
#define HCTRL2R_HBREN     BIT(7)  /*(R/W) Host Bridge Enable*/
#define HCTRL2R_HFW1EN    BIT(5)  /*(R/W) HLPC Follow Mode 1 Enable*/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* EC-Indirect Memory Address Register 0 */
#define ECINDAR0 ECReg(EC_Register_Base_Address + 0x103B)

/* EC-Indirect Memory Address Register 1 */
#define ECINDAR1 ECReg(EC_Register_Base_Address + 0x103C)

/* EC-Indirect Memory Address Register 2 */
#define ECINDAR2 ECReg(EC_Register_Base_Address + 0x103D)

/* EC-Indirect Memory Address Register 3 */
#define ECINDAR3 ECReg(EC_Register_Base_Address + 0x103E)

/* EC-Indirect Memory Data Register */
#define ECINDDR ECReg(EC_Register_Base_Address + 0x103F)
//----------------------------------------------------------------------------
//EC-Indirect Memory
// ECINDAR0 : ECINDA7-0
// ECINDAR1 : ECINDA15-8
// ECINDAR2 : ECINDA23-16
// ECINDAR3 : ECINDA29-28 (Read only)
// ECINDDR  : ECINDD7-0
// ECINDAR2
#define ECINDAR3_ECINDA_Mask 0xC0  /*(R/W)  [7-6] Select Interface */
enum _SMFI_ECINDAR3_ECINDA_enum {  
    CnstECINDAR3_ECINDA_SPI = 0x00, //00b 
    CnstECINDAR3_ECINDA_EFlash = 0x40, //01b 
    CnstECINDAR3_ECINDA_SPI_FSCE = 0x80, //10b
    CnstECINDAR3_ECINDA_SPI_ = 0xC0, //11b (the same 00b)
	}; 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Scratch SRAM 0 Address Low Byte Register */
#define SCRA0L ECReg(EC_Register_Base_Address + 0x1040)

/* Scratch SRAM 0 Address Middle Byte Register */
#define SCRA0M ECReg(EC_Register_Base_Address + 0x1041)

/* Scratch SRAM 0 Address High Byte Register */
#define SCRA0H ECReg(EC_Register_Base_Address + 0x1042)
//----------------------------------------------------------------------------
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Protect 0 Base Addr Register 0 */
#define P0BA0R ECReg(EC_Register_Base_Address + 0x104F)

/* Protect 0 Base Addr Register 1 */
#define P0BA1R ECReg(EC_Register_Base_Address + 0x1050)

/* Protect 0 Size Register */
#define P0ZR ECReg(EC_Register_Base_Address + 0x1051)

/* Protect 1 Base Addr Register 0 */
#define P1BA0R ECReg(EC_Register_Base_Address + 0x1052)

/* Protect 1 Base Addr Register 1 */
#define P1BA1R ECReg(EC_Register_Base_Address + 0x1053)

/* Protect 1 Size Register */
#define P1ZR ECReg(EC_Register_Base_Address + 0x1054)
//----------------------------------------------------------------------------
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Deferred SPI Instruction */
#define DSINST ECReg(EC_Register_Base_Address + 0x1055)

/* Deferred SPI Address */
#define DSADR1 ECReg(EC_Register_Base_Address + 0x1056)

/* Deferred SPI Address */
#define DSADR2 ECReg(EC_Register_Base_Address + 0x1057)

/* Host Instruction Control 1 */
#define HINSTC1 ECReg(EC_Register_Base_Address + 0x1058)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
#define SCECB			BIT(6)
#define DISSV 			BIT(3)
#define DISS 			BIT(2)
#define ENDPI 			BIT(1)
#define ENDEI 			BIT(0)
//----------------------------------------------------------------------------
#define HINSTC1_SCECB     BIT(6)  /*(W) Scan EC Base (For E-Flash) */
#define HINSTC1_DISSV     BIT(3)  /*(W) Diss Valid */
#define HINSTC1_DISS      BIT(2)  /*(R/W) Deferred Instruction's Succeeding Step */
#define HINSTC1_ENDI_Mask  0x03   /*(R/W)  [1-0] Enable Deferring WIP Instruction */
enum _SMFI_HINSTC1_ENDI_enum {  
    CnstHINSTC1_ENDI_Disable = 0x00, //00b 
    CnstHINSTC1_ENDI_Enable  = 0x03, //11b 
	}; 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Instruction Control 2 */
#define HINSTC2 ECReg(EC_Register_Base_Address + 0x1059)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
#define DISEID8 BIT(3)
#define DISEID7 BIT(2)
#define DISEI52 BIT(1)
#define DISEI20 BIT(0)
//----------------------------------------------------------------------------
#define HINSTC2_HICTS     BIT(5)  /*(R/W) Host Indirect Cycle Target Select (0b:SPI 1b:E-Flash) */
#define HINSTC2_LMCTS     BIT(4)  /*(R/W) LPC Memory Cycle Target Select (0b:SPI 1b:E-Flash) */
#define HINSTC2_DISEID8   BIT(3)  /*(R/W) Diable Erase Instruciton DBh (SPI Flash only) */
#define HINSTC2_DISEID7   BIT(2)  /*(R/W) Diable Erase Instruciton D7h (SPI Flash only) */
#define HINSTC2_DISEI52   BIT(1)  /*(R/W) Diable Erase Instruciton 52h (SPI Flash only) */
#define HINSTC2_DISEI20   BIT(0)  /*(R/W) Diable Erase Instruciton 20h (SPI Flash only) */ 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host RAM Window Control */
#define HRAMWC ECReg(EC_Register_Base_Address + 0x105A)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
#define Window0En BIT(0) /* Window 0 enabled */
#define Window1En BIT(1) /* Window 1 enabled */
/*
#define H2RAMS   	BIT(4) 
		* 0 : H2RAM-HLPC selected, \
		* 1 : H2RAM-HSPI selected  \
		*/
//----------------------------------------------------------------------------
#define HRAMWC_H2RAMPS    BIT(4)  /*(R/W) H2RAM path Select (0b:LPC memory-FWH cycle 1b:LPC IO cycle) */
#define HRAMWC_H2RAMW3E   BIT(3)  /*(R/W) H2RAM Window 3 Enable */ 
#define HRAMWC_H2RAMW2E   BIT(2)  /*(R/W) H2RAM Window 2 Enable */ 
#define HRAMWC_H2RAMW1E   BIT(1)  /*(R/W) H2RAM Window 1 Enable */ 
#define HRAMWC_H2RAMW0E   BIT(0)  /*(R/W) H2RAM Window 0 Enable */ 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host RAM Winodw 0 Base Address */
#define HRAMW0BA ECReg(EC_Register_Base_Address + 0x105B)

/* Host RAM Window 1 Base Address */
#define HRAMW1BA ECReg(EC_Register_Base_Address + 0x105C)

/* Host RAM Windows 2 Base Address */
#define HRAMW2BA ECReg(EC_Register_Base_Address + 0x1076)

/* Host RAM Windows 3 Base Address */
#define HRAMW3BA ECReg(EC_Register_Base_Address + 0x1077)

/* Host RAM Window 0 Access Allow Size */
#define HRAMW0AAS ECReg(EC_Register_Base_Address + 0x105D)

/* Host RAM Window 1 Access Allow Size */
#define HRAMW1AAS ECReg(EC_Register_Base_Address + 0x105E)

/* Host RAM Windows 2 Access Allow Size */
#define HRAMW2AAS ECReg(EC_Register_Base_Address + 0x1078)

/* Host RAM Windows 3 Access Allow Size */
#define HRAMW3AAS ECReg(EC_Register_Base_Address + 0x1079)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
#define HostRamSize16Byte 0x00
#define HostRamSize32Byte 0x01
#define HostRamSize64Byte 0x02
#define HostRamSize128Byte 0x03
#define HostRamSize256Byte 0x04
#define HostRamSize512Byte 0x05
#define HostRamSize1024Byte 0x06
#define HostRamSize2048Byte 0x07
//----------------------------------------------------------------------------
//HRAMW0BA[11:4] / HRAMW1BA[11:4] 

#define HRAMW0AAS_HRAMW0RPE_Mask 0xC0    /*(R/W) [5-4] Host RAM Window 0 Read Protect Enable  */
#define HRAMW1AAS_HRAMW1RPE_Mask 0xC0    /*(R/W) [5-4] Host RAM Window 1 Read Protect Enable  */
#define HRAMW1AAS_HRAMW2RPE_Mask 0xC0    /*(R/W) [5-4] Host RAM Window 2 Read Protect Enable  */
#define HRAMW1AAS_HRAMW3RPE_Mask 0xC0    /*(R/W) [5-4] Host RAM Window 3 Read Protect Enable  */
enum _SMFI_HRAMWnAAS_HRAMWnRPE_enum {  
    CnstHostRam_RP_Disable   = 0x00, //00b 
    CnstHostRam_RP_LowerHalf = 0x40, //01b 
    CnstHostRam_RP_UpperHalf = 0x80, //10b 
    CnstHostRam_RP_ALL       = 0xC0, //11b 
	}; 

#define HRAMW0AAS_HRAMW0WPE_Mask 0x30    /*(R/W) [5-4] Host RAM Window 0 Write Protect Enable  */
#define HRAMW1AAS_HRAMW1WPE_Mask 0x30    /*(R/W) [5-4] Host RAM Window 1 Write Protect Enable  */
#define HRAMW1AAS_HRAMW2WPE_Mask 0x30    /*(R/W) [5-4] Host RAM Window 2 Write Protect Enable  */
#define HRAMW1AAS_HRAMW3WPE_Mask 0x30    /*(R/W) [5-4] Host RAM Window 3 Write Protect Enable  */
enum _SMFI_HRAMWnAAS_HRAMWnWPE_enum {  
    CnstHostRam_WP_Disable   = 0x00, //00b 
    CnstHostRam_WP_LowerHalf = 0x10, //01b 
    CnstHostRam_WP_UpperHalf = 0x20, //10b 
    CnstHostRam_WP_ALL       = 0x30, //11b 
	}; 

#define HRAMW0AAS_HRAMW0S_Mask 0x07    /*(R/W) [2-0] Host RAM Window 0 SIze  */
#define HRAMW1AAS_HRAMW1S_Mask 0x07    /*(R/W) [2-0] Host RAM Window 1 SIze  */
#define HRAMW1AAS_HRAMW2S_Mask 0x07    /*(R/W) [2-0] Host RAM Window 2 SIze  */
#define HRAMW1AAS_HRAMW3S_Mask 0x07    /*(R/W) [2-0] Host RAM Window 3 SIze  */
enum _SMFI_HRAMWnAAS_HRAMWnS_enum {  
    CnstHostRamSize16Byte   = 0x00, //000b 
    CnstHostRamSize32Byte   = 0x01, //001b 
    CnstHostRamSize64Byte   = 0x02, //010b 
    CnstHostRamSize128Byte  = 0x03, //011b 
    CnstHostRamSize256Byte  = 0x04, //100b 
    CnstHostRamSize512Byte  = 0x05, //101b 
    CnstHostRamSize1024Byte = 0x06, //110b 
    CnstHostRamSize2048Byte = 0x07, //111b 
	}; 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */	
/* CRC-16 byte 1 */
#define CRC16B1R ECReg(EC_Register_Base_Address + 0x1061)

/* CRC-16 byte 0 */
#define CRC16B0R ECReg(EC_Register_Base_Address + 0x1062)

/* Flash Control 3 Register */
#define FLHCTRL3R ECReg(EC_Register_Base_Address + 0x1063)

/* Flash Control 4 Register */
#define FLHCTRL4R ECReg(EC_Register_Base_Address + 0x1064)

/* Security Host View Block Mode Select [15:8] */
#define SHVBMSH ECReg(EC_Register_Base_Address + 0x106B)

/* Security Host View Block Mode Select [7:0] */
#define SHVBMSL ECReg(EC_Register_Base_Address + 0x106C)

/* Protect 2 Base Addr Register 0 */
#define P2BA0R ECReg(EC_Register_Base_Address + 0x1070)

/* Protect 2 Base Addr Register 1 */
#define P2BA1R ECReg(EC_Register_Base_Address + 0x1071)

/* Protect 2 Size Register */
#define P2ZR ECReg(EC_Register_Base_Address + 0x1072)

/* Protect 3 Base Addr Register 0 */
#define P3BA0R ECReg(EC_Register_Base_Address + 0x1073)

/* Protect 3 Base Addr Register 1 */
#define P3BA1R ECReg(EC_Register_Base_Address + 0x1074)

/* Protect 3 Size Register */
#define P3ZR ECReg(EC_Register_Base_Address + 0x1075)

/* H2RAM EC Semaphore Interrupt Enable */
#define H2RAMECSIE ECReg(EC_Register_Base_Address + 0x107A)
//----------------------------------------------------------------------------
#define H2RAMECSIE_H2RAMECS3IE     BIT(3)  /*(R/W) H2RAM EC Semaphore 3 Interrupt Enable */
#define H2RAMECSIE_H2RAMECS2IE     BIT(2)  /*(R/W) H2RAM EC Semaphore 2 Interrupt Enable */
#define H2RAMECSIE_H2RAMECS1IE     BIT(1)  /*(R/W) H2RAM EC Semaphore 1 Interrupt Enable */
#define H2RAMECSIE_H2RAMECS0IE     BIT(0)  /*(R/W) H2RAM EC Semaphore 0 Interrupt Enable */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* H2RAM EC Semaphore Address */
#define H2RAMECSA ECReg(EC_Register_Base_Address + 0x107B)
//----------------------------------------------------------------------------
#define H2RAMECSA_H2RAMEC3SA_Mask  0xC0    /*(R/W) [7-6]  H2RAM EC Semaphore 3 Address */
#define H2RAMECSA_H2RAMEC2SA_Mask  0x30    /*(R/W) [5-4]  H2RAM EC Semaphore 2 Address */
#define H2RAMECSA_H2RAMEC1SA_Mask  0x0C    /*(R/W) [3-2]  H2RAM EC Semaphore 1 Address */
#define H2RAMECSA_H2RAMEC0SA_Mask  0x03    /*(R/W) [1-0]  H2RAM EC Semaphore 0 Address */
enum _SMFI_H2RAMECSA_H2RAMECnSA_enum {  
    CnstH2RAMECSA_0_LocatesAddr_Inc_0   = 0x00, //00b 
    CnstH2RAMECSA_0_LocatesAddr_Inc_1   = 0x01, //01b 
    CnstH2RAMECSA_0_LocatesAddr_Inc_2   = 0x02, //10b 
    CnstH2RAMECSA_0_LocatesAddr_Inc_3   = 0x03, //11b 

    CnstH2RAMECSA_1_LocatesAddr_Inc_0   = 0x00, //00b 
    CnstH2RAMECSA_1_LocatesAddr_Inc_1   = 0x04, //01b 
    CnstH2RAMECSA_1_LocatesAddr_Inc_2   = 0x08, //10b 
    CnstH2RAMECSA_1_LocatesAddr_Inc_3   = 0x0C, //11b 

    CnstH2RAMECSA_2_LocatesAddr_Inc_0   = 0x00, //00b 
    CnstH2RAMECSA_2_LocatesAddr_Inc_1   = 0x10, //01b 
    CnstH2RAMECSA_2_LocatesAddr_Inc_2   = 0x20, //10b 
    CnstH2RAMECSA_2_LocatesAddr_Inc_3   = 0x30, //11b 

    CnstH2RAMECSA_3_LocatesAddr_Inc_0   = 0x00, //00b 
    CnstH2RAMECSA_3_LocatesAddr_Inc_1   = 0x40, //01b 
    CnstH2RAMECSA_3_LocatesAddr_Inc_2   = 0x80, //10b 
    CnstH2RAMECSA_3_LocatesAddr_Inc_3   = 0xC0, //11b 
	}; 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* H2RAM Host Semphore Status */
#define H2RAMHSS ECReg(EC_Register_Base_Address + 0x107C)
//----------------------------------------------------------------------------
#define H2RAMHSS_H2RAMHS3S  BIT(3)    /*(R/WC) H2RAM Host Semaphore 3 Status */
#define H2RAMHSS_H2RAMHS2S  BIT(2)    /*(R/WC) H2RAM Host Semaphore 2 Status */
#define H2RAMHSS_H2RAMHS1S  BIT(1)    /*(R/WC) H2RAM Host Semaphore 1 Status */
#define H2RAMHSS_H2RAMHS0S  BIT(0)    /*(R/WC) H2RAM Host Semaphore 0 Status */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Protect Authentication Data Register */
#define HPADR ECReg(EC_Register_Base_Address + 0x107E)

/* Flash Control 5 Register */
#define FLHCTRL5R ECReg(EC_Register_Base_Address + 0x1080)
//----------------------------------------------------------------------------
#define FLHCTRL5R_FS_Mask  0x0F    /*(R) [3-0]  E-Flash Size */
enum _SMFI_FLHCTRL5R_FS_enum {  
    CnstFLHCTRL5R_EFlash_Size_128K   = 0x01, //0001b 
    CnstFLHCTRL5R_EFlash_Size_256K   = 0x02, //0010b 
    CnstFLHCTRL5R_EFlash_Size_512K   = 0x0E, //1110b 
    CnstFLHCTRL5R_EFlash_Size_1MK    = 0x0F, //1111b 
};
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Flash Control 4 Register */
#define FLHCTRL6R ECReg(EC_Register_Base_Address + 0x1081)
//----------------------------------------------------------------------------
#define FLHCTRL6R_FSPI26AMEN  BIT(4)    /*(R/W) FSPI 26-bit Addressing Mode Enabled 0b:Legacy 24-bit*/
#define FLHCTRL6R_ECINDPP     BIT(3)    /*(R/W) Enable EC-Indirect Page Program */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Scratch SRAM SMBus Address Low Byte Register */
#define SCARSL ECReg(EC_Register_Base_Address + 0x109F)

/* Scratch SRAM SMBus Address Middle Byte Register */
#define SCARSM ECReg(EC_Register_Base_Address + 0x10A0)

/* Scratch SRAM SMBus Address High Byte Register */
#define SCARSH ECReg(EC_Register_Base_Address + 0x10A1)
//----------------------------------------------------------------------------
//SCARSL : SCARS[7-0]
//SCARSM : SCARS[15-8]
#define SCARSH_NSDMA  BIT(7)    /*(R/W) Next Start DMA*/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

//=============================================================================
// Manual Flash 1K Command Control 1
#define M1KFLHCTRL1 ECReg(EC_Register_Base_Address + 0x10A6)
#define W1S_M1K_HP_PE BIT2 // Write-1-Start M1K-HP-PROG/M1K-HP-ERASE
#define W1S_M1K_PE BIT1 // Write-1-Start M1K-PROG/M1K-ERASE
#define W1S_READ BIT0 // Write-1-Start M1K-READ
//----------------------------------------------------------------------------
#define M1KFLHCTRL1_W1S_M1K_HP_PE BIT(2)    /*(W) Write-1-Start M1K-HP-PROG/M1K-HP-ERASE */
#define M1KFLHCTRL1_W1S_M1K_PE    BIT(1)    /*(W) Write-1-Start M1K-PROG/M1K-ERASE */
#define M1KFLHCTRL1_W1S_READ      BIT(0)    /*(W) Write-1-Start M1K-READ */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

//=============================================================================
// Manual Flash 1K Command Control 2
#define M1KFLHCTRL2 ECReg(EC_Register_Base_Address + 0x10A7)
#define M1KFULLCRC BIT0 // The CRC calculation enabled by M1KRDCRC will skip 16-byte signature.
//----------------------------------------------------------------------------
#define M1KFLHCTRL2_M1KFULLCRC      BIT(0)    /*(R/W) M1K Full CRC */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

//=============================================================================
#define M1KFLHCTRL3 ECReg(EC_Register_Base_Address + 0x10A8) // Manual Flash 1K Command Control 3
#define M1KRDX BIT6 // M1K Read XOR
#define M1KPHY BIT5 // M1K Physical Address
#define M1KRXW BIT4 // M1K Read Xor Write
#define M1KRNW BIT3 // M1K Read No Write
#define M1KRDCRC BIT2 // M1K Read CRC-16
#define M1KRDCMP BIT1 // M1K Read Check Equivalence
//----------------------------------------------------------------------------
#define M1KFLHCTRL3_M1KRDX   BIT(6)    /*(R/W) M1K Read XOR */
#define M1KFLHCTRL3_M1KPHY   BIT(5)    /*(R/W) M1K Physical Address */
#define M1KFLHCTRL3_M1KRXW   BIT(4)    /*(R/W) M1K Read Xor Write */
#define M1KFLHCTRL3_M1KRNW   BIT(3)    /*(R/W) M1K Read No Write */
#define M1KFLHCTRL3_M1KRDCRC BIT(2)    /*(R/W) M1K Read CRC-16 */
#define M1KFLHCTRL3_M1KRDCMP BIT(1)    /*(R/W) M1K Read Check Equivalence */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

//=============================================================================
// Manual Flash 1K Command Control 4 / 5
//=============================================================================
#define M1KFLHCTRL4 ECReg(EC_Register_Base_Address + 0x10A9) // M1K_READ_BCNT[7:0]
#define M1KFLHCTRL5 ECReg(EC_Register_Base_Address + 0x10AA) // M1K_READ_BCNT[9:8]
#define M1K_READ_CMD 0x40 // Copy (Read) data from the flash to DLM.
#define M1K_FETCH_CMD 0x80 // Read from the EC code fetch source.
#define M1K_READ_BCNT 0x03FF // M1K-READ Byte Count [9:0]
//----------------------------------------------------------------------------

enum _SMFI_M1KFLHCTRL4_5_enum {  
   CnstM1K_READ_CMD = 0x01,   // 01b (for Reg_M1KFLHCTRL4_5.field.M1kReadCmd)
   CnstM1K_FETCH_CMD = 0x02   // 10b (for Reg_M1KFLHCTRL4_5.field.M1kReadCmd)
	}; 

typedef volatile union _SMFI_M1KFLHCTRL4_5_ {
	unsigned short word;
	struct {
		unsigned short M1kByteCount : 10;   /*[7-0] (R/W) M1KFLHCTRL4[7:0] + [9-8] (R/W) M1KFLHCTRL5[1:0] */     
        unsigned char reserved : 4;     /*(R/W) M1KFLHCTRL5[5:2] */ 
        unsigned char M1kReadCmd  : 2;  /*(R/W) M1KFLHCTRL5[7:6] */ 
	} field;
}_sSMFI_M1KFLHCTRL4_5_;

#define Reg_M1KFLHCTRL4_5 (*((_sSMFI_M1KFLHCTRL4_5_ *)(EC_Register_Base_Address + 0x10A9)))

#define Get_M1k_Read_ByteCount()  Reg_M1KFLHCTRL4_5.field.M1kByteCount     // ITempW01 =((M1KFLHCTRL5&0x03) << 8) + M1KFLHCTRL4;
#define Set_M1k_Read_ByteCount(_BCount)  Reg_M1KFLHCTRL4_5.field.M1kByteCount = _BCount    
#define Get_M1k_Read_Command()  Reg_M1KFLHCTRL4_5.field.M1kReadCmd    
#define Set_M1k_Read_Cmd()  Reg_M1KFLHCTRL4_5.field.M1kReadCmd = CnstM1K_READ_CMD
#define Set_M1k_FETCH_Cmd()  Reg_M1KFLHCTRL4_5.field.M1kReadCmd = CnstM1K_FETCH_CMD 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */


//=============================================================================
// Manual Flash 1K Command Control 6 / 7
//=============================================================================
#define M1KFLHCTRL6 ECReg(EC_Register_Base_Address + 0x10AB) // M1K_PROG_BCNT[7:0]
#define M1KFLHCTRL7 ECReg(EC_Register_Base_Address + 0x10B9) // M1K_PROG_BCNT[9:8]
#define M1K_PROG_CMD 0x40 // Copy 1K data from DLM to the flash.
#define M1K_ERASE_CMD 0x80 // Erase the flash within an address range.
#define M1K_PROG_BCNT 0x03FF // M1K-PROG Byte Count [9:0]
//----------------------------------------------------------------------------
#define Get_M1k_Prog_ByteCount()   ((M1KFLHCTRL7&0x03) << 8) + M1KFLHCTRL6
#define Set_M1k_PROG_Cmd()   M1KFLHCTRL7 = ((M1KFLHCTRL7 & ~(M1K_PROG_CMD + M1K_ERASE_CMD))|(M1K_PROG_CMD)) 
#define Set_M1k_ERASE_Cmd()  M1KFLHCTRL7 = ((M1KFLHCTRL7 & ~(M1K_PROG_CMD + M1K_ERASE_CMD))|(M1K_ERASE_CMD)) 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

//=============================================================================
// Manual Flash 1K Command Control 8
//=============================================================================
#define M1KFLHCTRL8 ECReg(EC_Register_Base_Address + 0x10D4) // Manual Flash 1K Command Control 8
#define M1K_HP_PROG_CMD 0x40 // Single-byte-program
#define M1K_HP_ERASE_CMD 0x80 // Enqueue a 4K-byte erase command
#define M1K_HP_PE_CMD 0xC0 // M1K-HP-PROG then M1K-HP-ERASE
//----------------------------------------------------------------------------
#define Set_M1k_HP_PROG_Cmd()   M1KFLHCTRL8 = ((M1KFLHCTRL8 & ~(M1K_HP_PROG_CMD + M1K_HP_ERASE_CMD))|(M1K_HP_PROG_CMD)) 
#define Set_M1k_HP_ERASE_Cmd()  M1KFLHCTRL8 = ((M1KFLHCTRL8 & ~(M1K_HP_PROG_CMD + M1K_HP_ERASE_CMD))|(M1K_HP_ERASE_CMD)) 

enum _SMFI_M1KFLHCTRL8_RWICFG_enum {  
   CnstM1K_RWICFG_Disable = 0x00,   // 0000b 
   CnstM1K_RWICFG_Enable = 0x0A,    // 1010b 
   CnstM1K_RWICFG_Mask = 0x0F      // 1111b [3:0]
   };

#define M1k_RWICFG_Disalbe()  M1KFLHCTRL8 = (M1KFLHCTRL8 & ~(CnstM1K_RWICFG_Mask))
#define M1k_RWICFG_Enalbe()   M1KFLHCTRL8 = ((M1KFLHCTRL8 & ~(CnstM1K_RWICFG_Mask))|(CnstM1K_RWICFG_Enable)) 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

//=============================================================================
// M1K DLM Base Address - M1K_DLM_BADDR[17:0]
//=============================================================================
#define M1K_DLM_BA0 ECReg(EC_Register_Base_Address + 0x10AC) // M1K DLM Base Address Byte 0 [7:0]
#define M1K_DLM_BA1 ECReg(EC_Register_Base_Address + 0x10AD) // M1K DLM Base Address Byte 1 [15:8]
#define M1K_DLM_BA2 ECReg(EC_Register_Base_Address + 0x10AE) // M1K DLM Base Address Byte 2 [17:16]

//=============================================================================
#define M1KSTS1 ECReg(EC_Register_Base_Address + 0x10AF) // M1K Status Register 1
#define OTPBUSY BIT7 // OTP command is busy
#define M1K_HP_ERASE_CYC BIT5 // The M1K-HP-ERASE is not completed.
#define M1K_HP_PROG_CYC BIT4 // The M1K-HP-PROG is not completed.
//----------------------------------------------------------------------------
#define M1KSTS1_OTPBUSY           BIT(7)  /*(R) OTP command is busy */
#define M1KSTS1_M1K_HP_ERASE_CYC  BIT(5)  /*(R) The M1K-HP-ERASE is not completed. */
#define M1KSTS1M1K_HP_PROG_CYC    BIT(4)  /*(R) The M1K-HP-PROG is not completed. */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

//=============================================================================
#define M1KSTS2 ECReg(EC_Register_Base_Address + 0x10BC) // M1K Status Register 2
#define M1K_PE_CYC BIT6 // M1K-PROG or M1K-ERASE Cycle
#define M1K_READ_DUTY BIT4 // The M1K-READ is not completed.
#define DMA_FETCH_CYC BIT3 // The M1K_FETCH is not completed.
//----------------------------------------------------------------------------
#define M1KSTS2_M1K_PE_CYC     BIT(6)  /*() M1K-PROG or M1K-ERASE Cycle is not completed */
#define M1KSTS2_M1K_READ_DUTY  BIT(4)  /*(R) The M1K-READ is not completed. */
#define M1KSTS2_DMA_FETCH_CYC  BIT(3)  /*(R) The M1K_FETCH is not completed */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

//=============================================================================
#define M1KSTS3 ECReg(EC_Register_Base_Address + 0x10BD) // M1K Status Register 3
#define EFLH_ERASE_SUS BIT7 // The e-flash device is in suspended state.
#define SPI0_ERASE_SUS BIT5 // The SPI flash device on FSCE# is in suspended state.
#define SPI1_ERASE_SUS BIT3 // The SPI flash device on FSCE1# is in suspended state.
//----------------------------------------------------------------------------
#define M1KSTS3_EFLH_ERASE_SUS  BIT(7)  /*(R) The e-flash device is in suspended state. */
#define M1KSTS3_SPI0_ERASE_SUS  BIT(5)  /*(R) The SPI flash device on FSCE# is in suspended state. */
#define M1KSTS3_SPI1_ERASE_SUS  BIT(3)  /*(R) The SPI flash device on FSCE1# is in suspended state. */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

//=============================================================================
//	It indicates how many M1K-HP-ERASE commands are queued internally.
//	The queue is full if it read returns 4.
//=============================================================================
#define M1KSTS4 ECReg(EC_Register_Base_Address + 0x10E2) // M1K Status Register 4
#define M1K_HP_ERASE_QCNT ((M1KSTS4 & 0xE0) >> 5) // M1K-HP-ERASE Queued Count

//=============================================================================
// M1K-PROG/M1K-ERASE Lower Bound Address - M1K_PE_LBA[25:0]
//=============================================================================
#define M1K_PE_LBA0 ECReg(EC_Register_Base_Address + 0x10D0) // M1K-PROG/M1K-ERASE Lower Bound Address Byte 0 [7:0]
#define M1K_PE_LBA1 ECReg(EC_Register_Base_Address + 0x10D1) // M1K-PROG/M1K-ERASE Lower Bound Address Byte 1 [15:8]
#define M1K_PE_LBA2 ECReg(EC_Register_Base_Address + 0x10D2) // M1K-PROG/M1K-ERASE Lower Bound Address Byte 2 [23:16]
#define M1K_PE_LBA3 ECReg(EC_Register_Base_Address + 0x10D3) // M1K-PROG/M1K-ERASE Lower Bound Address Byte 3 [25:24]
//----------------------------------------------------------------------------
#define M1K_PE_LBA3_SEL_FSPI     BIT(7)  /*(R/W) M1K-PROG/ERASE Flash Selection (0b:FSPI 1b:E-Flash) */
#define M1K_PE_LBA3_SEL_FSCE1    BIT(6)  /*(R/W) M1K-PROG/ERASE Flash Selection (0b:FSCE# 1b:FSCE1#) */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

//=============================================================================
// M1K-ERASE Upper Bound Address - M1K_ERASE_UBA[25:10]
//=============================================================================
#define M1K_ERASE_UBA1 ECReg(EC_Register_Base_Address + 0x10D5) // M1K-ERASE Upper Bound Address Byte 1 [15:10], 2'b00
#define M1K_ERASE_UBA2 ECReg(EC_Register_Base_Address + 0x10D6) // M1K-ERASE Upper Bound Address Byte 2 [23:16]
#define M1K_ERASE_UBA3 ECReg(EC_Register_Base_Address + 0x10D7) // M1K-ERASE Upper Bound Address Byte 3 [25:24]

//=============================================================================
// M1K-READ Lower Bound Address - M1K_READ_LBA[25:0]
//=============================================================================
#define M1K_READ_LBA0 ECReg(EC_Register_Base_Address + 0x10D8) // M1K-READ Lower Bound Address Byte 0 [7:0]
#define M1K_READ_LBA1 ECReg(EC_Register_Base_Address + 0x10D9) // M1K-READ Lower Bound Address Byte 1 [15:8]
#define M1K_READ_LBA2 ECReg(EC_Register_Base_Address + 0x10DA) // M1K-READ Lower Bound Address Byte 2 [23:16]
#define M1K_READ_LBA3 ECReg(EC_Register_Base_Address + 0x10DB) // M1K-READ Lower Bound Address Byte 3 [25:24]
//----------------------------------------------------------------------------
#define M1K_READ_LBA3_SEL_FSPI     BIT(7)  /*(R/W) M1K-READ Flash Selection (0b:FSPI 1b:E-Flash) */
#define M1K_READ_LBA3_SEL_FSCE1    BIT(6)  /*(R/W) M1K-READ Flash Selection (0b:FSCE# 1b:FSCE1#) */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

//=============================================================================
// Lookup 0-to-1 Intersection Address Offset - LOOKUP01_OFS[9:0]
//=============================================================================
#define LOOKUP01_OFS0 ECReg(EC_Register_Base_Address + 0x10E0) // Lookup 0-to-1 Intersection Address Byte Offset 0 [7:0]
#define LOOKUP01_OFS1 ECReg(EC_Register_Base_Address + 0x10E1) // Lookup 0-to-1 Intersection Address Byte Offset 1 [9:8]
#define M1KCMPSTS BIT7 // dma_rd_flh_diff_dat
#define M1KFFSTS BIT6 // dma_rd_flh_not_ffh
//#define LOOKUP01_FOUND BIT5 // dma_rd_flh_succ_01_found
//#define LOOKUP01_VIO BIT4 // dma_rd_flh_succ_01_vio
//----------------------------------------------------------------------------
#define LOOKUP01_OFS1_M1KCMPSTS   BIT(7)  /*(R/WC) M1K-READ check Equivalence Status */
#define LOOKUP01_OFS1_M1KFFSTS    BIT(6)  /*(R/WC) M1K-READ Check FFh */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

//=============================================================================
// M1K-HP-ERASE Address - M1K_HP_ERASE_ADR[25:12]
//=============================================================================
#define M1K_HP_ERASE_ADR1 ECReg(EC_Register_Base_Address + 0x10E5) // M1K-HP-ERASE Address Byte 1 [15:12], 4b'0000
#define M1K_HP_ERASE_ADR2 ECReg(EC_Register_Base_Address + 0x10E6) // M1K-HP-ERASE Address Byte 2 [23:16]
//#define M1K_HP_ERASE_ADR3		0x10E7	// M1K-HP-ERASE Address Byte 3 [25:24]

//=============================================================================
// M1K-HP-PROG Address - M1K_HP_PROG_ADR[25:0]
//=============================================================================
#define M1K_HP_PROG_ADR0 ECReg(EC_Register_Base_Address + 0x10E8) // M1K-HP-PROG Address Byte 0 [7:0]
#define M1K_HP_PROG_ADR1 ECReg(EC_Register_Base_Address + 0x10E9) // M1K-HP-PROG Address Byte 1 [15:8]
#define M1K_HP_PROG_ADR2 ECReg(EC_Register_Base_Address + 0x10EA) // M1K-HP-PROG Address Byte 2 [23:16]
//#define M1K_HP_PROG_ADR3		0x10EB	// M1K-HP-PROG Address Byte 3 [25:24]

#define M1K_HP_PROG_DATA ECReg(EC_Register_Base_Address + 0x10E4) // M1K-HP-PROG Data

/* Resume Timer Upper Bound */
#define RSM_TMR_UB ECReg(EC_Register_Base_Address + 0x10BA)

/* Suspend Timer Upper Bound */
#define SUS_TMR_UB ECReg(EC_Register_Base_Address + 0x10BB)

/* 16-Byte Signature Address Byte 2  */
#define X16BSIGADR2 ECReg(EC_Register_Base_Address + 0x10B1)

/* 16-Byte Signature Address Byte 1  */
#define X16BSIGADR1 ECReg(EC_Register_Base_Address + 0x10B2)

/* 16-Byte Signature Address Byte 0  */
#define X16BSIGADR0 ECReg(EC_Register_Base_Address + 0x10B3)
//----------------------------------------------------------------------------
//X16BSIGADR2[5:0] : X16BSIGADR[25:20]
//X16BSIGADR1[7:0] : X16BSIGADR[19:12]
//X16BSIGADR0[7:0] : X16BSIGADR[11:04]
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Flash Control Register 7 */
#define FLHCTRL7R ECReg(EC_Register_Base_Address + 0x10B4)
//----------------------------------------------------------------------------
#define FLHCTRL7R_STRAPFIN   BIT(7)  /*(R/W) Hardware Strapping Finished */

#define FLHCTRL7R_ECFTHSEL_Mask 0x07 /*(R/W) [2:0] Code Fetch Source Selection */
enum _SMFI_FLHCTRL7R_Read_ECFTHSEL_enum {  
   CnstFLHCTRL7R_R_UserCode0_EFlash = 0x00, // 000b 
   CnstFLHCTRL7R_R_UserCode1_EFlash = 0x01, // 001b 
   CnstFLHCTRL7R_R_Root_Rom = 0x02,         // 010b 
   CnstFLHCTRL7R_R_ExSPI_Flash = 0x03,      // 011b 
   CnstFLHCTRL7R_R_MAFS = 0x04,             // 100b 
   };

enum _SMFI_FLHCTRL7R_Write_ECFTHSEL_enum {  
   CnstFLHCTRL7R_W_UserCode0_EFlash = 0x00, // 000b 
   CnstFLHCTRL7R_W_UserCode1_EFlash = 0x01, // 001b 
   };

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
#endif // } EC_Chip_IT513xx