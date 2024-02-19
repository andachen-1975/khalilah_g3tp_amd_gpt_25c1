/*
 * ****************************************************************************
 * (1Cxxh) SMBus Interface (SMB)
 * ****************************************************************************
 */
#if 0
//----------------------------------------------------------------------------
#define     BIT(7)  /*(R/W)  */
#define     BIT(6)  /*(R/W)  */
#define     BIT(5)  /*(R/W)  */
#define     BIT(4)  /*(R/W)  */
#define     BIT(3)  /*(R/W)  */
#define     BIT(2)  /*(R/W)  */
#define     BIT(1)  /*(R/W)  */
#define     BIT(0)  /*(R/W)  */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
#endif

#if EC_Chip_IT513xx //{

/* Host Status A */
#define HOSTA_A ECReg(EC_Register_Base_Address + 0x1C00)

/* Host Status B */
#define HOSTA_B ECReg(EC_Register_Base_Address + 0x1C11)

/* Host Status C */
#define HOSTA_C ECReg(EC_Register_Base_Address + 0x1C29)

/* Host Status D */
#define HOSTA_D ECReg(EC_Register_Base_Address + 0x1C35)

/* Host Status E */
#define HOSTA_E ECReg(EC_Register_Base_Address + 0x1CA0)

/* Host Status F */
#define HOSTA_F ECReg(EC_Register_Base_Address + 0x1CB0)
//----------------------------------------------------------------------------
//[Example]  	SET_MASK(HOSTA_A, HOSTA_TMOE);

#define HOSTA_BDS BIT(7) /*(R/WC)  Byte Done Status */
#define HOSTA_TMOE BIT(6) /*(R/WC)  Time-out Error */
#define HOSTA_NACK BIT(5) /*(R/WC)  Not Response ACK */
#define HOSTA_FAIL BIT(4) /*(R/WC)  Fail */
#define HOSTA_BSER BIT(3) /*(R/WC)  Bus Error */
#define HOSTA_DVER BIT(2) /*(R/WC)  Device Error */
#define HOSTA_FINTR BIT(1) /*(R/WC)  Finish Interrupt */
#define HOSTA_HOBY BIT(0) /*(R)  Host Busy */
#define CnstHOSTA_WClear_STA  0xFC   /* Write Clear State */
#define CnstHOSTA_WClear_Reg  0xFE   /* Write Clear Reg */
//----------------------------------------------------------------------------
//[Example]  Reg_HOSTA_A.field.TMOE = 1;
//           Reg_HOSTA(A).TMOE = 1;

typedef volatile union _SMB_HOSTA_ {
	unsigned char byte;
	struct {
		unsigned char HOBY : 1;  /*Bit0 (R): Host Busy */ 
		unsigned char FINTR : 1; /*Bit1 (R/WC): Finish Interrupt */  
        unsigned char DVER : 1; /*Bit2 (R/WC): Device Error */
        unsigned char BSER : 1; /*Bit3 (R/WC): Bus Error */  
        unsigned char FAIL : 1; /*Bit4 (R/WC): Fail*/  
        unsigned char NACK : 1; /*Bit5 (R/WC): Not Response ACK*/  
        unsigned char TMOE : 1; /*Bit6 (R/WC): Time-out Error*/
        unsigned char BDS : 1; /*Bit7 (R/WC): Byte Done Status*/
	} field;
} _sSMB_HOSTA_;

#define Reg_HOSTA_A (*((_sSMB_HOSTA_ *)(EC_Register_Base_Address + 0x1C00)))
#define Reg_HOSTA_B (*((_sSMB_HOSTA_ *)(EC_Register_Base_Address + 0x1C11)))
#define Reg_HOSTA_C (*((_sSMB_HOSTA_ *)(EC_Register_Base_Address + 0x1C29)))
#define Reg_HOSTA_D (*((_sSMB_HOSTA_ *)(EC_Register_Base_Address + 0x1C35)))
#define Reg_HOSTA_E (*((_sSMB_HOSTA_ *)(EC_Register_Base_Address + 0x1CA0)))
#define Reg_HOSTA_F (*((_sSMB_HOSTA_ *)(EC_Register_Base_Address + 0x1CB0)))

#define Reg_HOSTA(n)   (Reg_HOSTA_##n.field)
//----------------------------------------------------------------------------

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Control A */
#define HOCTL_A ECReg(EC_Register_Base_Address + 0x1C01)

/* Host Control B */
#define HOCTL_B ECReg(EC_Register_Base_Address + 0x1C12)

/* Host Control C */
#define HOCTL_C ECReg(EC_Register_Base_Address + 0x1C2A)

/* Host Control D */
#define HOCTL_D ECReg(EC_Register_Base_Address + 0x1C36)

/* Host Control E */
#define HOCTL_E ECReg(EC_Register_Base_Address + 0x1CA1)

/* Host Control F */
#define HOCTL_F ECReg(EC_Register_Base_Address + 0x1CB1)
//----------------------------------------------------------------------------
//[Example]  	 
#define HOCTL_PEC_EN BIT(7) /*(R/W) PEC Enable */
#define HOCTL_SRT BIT(6) /*(W) Start */
#define HOCTL_LABY BIT(5) /*(W)Last Byte */
#define HOCTL_SMCD2 BIT(4) /*(R/W) SMBus Command */
#define HOCTL_SMCD1 BIT(3) /*(R/W) SMBus Command */
#define HOCTL_SMCD0 BIT(2) /*(R/W) SMBus Command */
#define HOCTL_SMC_Quick(_x_)      _x_ &= ~(BIT2 + BIT3 + BIT4)  
#define HOCTL_SMC_SendByte(_x_)   _x_ = ((_x_ & ~(BIT2 + BIT3 + BIT4))|(BIT2)) 
#define HOCTL_SMC_RWByte(_x_)     _x_ = ((_x_ & ~(BIT2 + BIT3 + BIT4))|(BIT3)) 
#define HOCTL_SMC_RWWord(_x_)     _x_ = ((_x_ & ~(BIT2 + BIT3 + BIT4))|(BIT2 + BIT3)) 
#define HOCTL_SMC_Call(_x_)       _x_ = ((_x_ & ~(BIT2 + BIT3 + BIT4))|(BIT4)) 
#define HOCTL_SMC_RWBlock(_x_)    _x_ = ((_x_ & ~(BIT2 + BIT3 + BIT4))|(BIT2 + BIT4)) 
#define HOCTL_SMC_I2CRead(_x_)    _x_ = ((_x_ & ~(BIT2 + BIT3 + BIT4))|(BIT3 + BIT4)) 
#define HOCTL_SMC_Extend(_x_)     _x_ |= (BIT2 + BIT3 + BIT4) 

#define HOCTL_KILL BIT(1) /*(R/W) Kill */
#define HOCTL_INTREN BIT(0) /*(R/W) Host Interrupt Enable */
//----------------------------------------------------------------------------
//[Example]  Reg_HOCTL_A.field.SMCD = CnstHOCTL_SMC_SendByte;
//           Reg_HOCTL(A).SMCD = CnstHOCTL_SMC_SendByte;

enum _SMB_CnstHOCTL_enum {  
   CnstHOCTL_SMC_Quick = 0x00,
   CnstHOCTL_SMC_SendByte, //0x01
   CnstHOCTL_SMC_RWByte,   //0x02
   CnstHOCTL_SMC_RWWord,   //0x03
   CnstHOCTL_SMC_Call,     //0x04
   CnstHOCTL_SMC_RWBlock,  //0x05
   CnstHOCTL_SMC_I2CRead,  //0x06
   CnstHOCTL_SMC_Extend    //0x07
	}; 


typedef volatile union _SMB_HOCTL_ {
	unsigned char byte;
	struct {
		unsigned char INTREN : 1;  /*Bit0 : (R/W) Host Interrupt Enable */ 
		unsigned char KILL : 1;    /*Bit1 : (R/W) Kill */  
        unsigned char SMCD : 3;    /*Bit[2-4] : (R/W) SMBus Command */
        unsigned char LABY : 1;    /*Bit5 : (W)Last Byte*/  
        unsigned char SRT : 1;     /*Bit6 :(W) Start*/
        unsigned char PEC_EN : 1;  /*Bit7 : (R/W) PEC Enable*/
	} field;
} _sSMB_HOCTL_;

#define Reg_HOCTL_A (*((_sSMB_HOCTL_ *)(EC_Register_Base_Address + 0x1C01)))
#define Reg_HOCTL_B (*((_sSMB_HOCTL_ *)(EC_Register_Base_Address + 0x1C12)))
#define Reg_HOCTL_C (*((_sSMB_HOCTL_ *)(EC_Register_Base_Address + 0x1C2A)))
#define Reg_HOCTL_D (*((_sSMB_HOCTL_ *)(EC_Register_Base_Address + 0x1C36)))
#define Reg_HOCTL_E (*((_sSMB_HOCTL_ *)(EC_Register_Base_Address + 0x1CA1)))
#define Reg_HOCTL_F (*((_sSMB_HOCTL_ *)(EC_Register_Base_Address + 0x1CB1)))

#define Reg_HOCTL(n)   (Reg_HOCTL_##n.field)
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Command A */
#define HOCMD_A ECReg(EC_Register_Base_Address + 0x1C02)

/* Host Command B */
#define HOCMD_B ECReg(EC_Register_Base_Address + 0x1C13)

/* Host Command C */
#define HOCMD_C ECReg(EC_Register_Base_Address + 0x1C2B)

/* Host Command D */
#define HOCMD_D ECReg(EC_Register_Base_Address + 0x1C37)

/* Host Command E */
#define HOCMD_E ECReg(EC_Register_Base_Address + 0x1CA2)

/* Host Command F */
#define HOCMD_F ECReg(EC_Register_Base_Address + 0x1CB2)
//----------------------------------------------------------------------------
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Transmit Slave Address A */
#define TRASLA_A ECReg(EC_Register_Base_Address + 0x1C03)

/* Transmit Slave Address B */
#define TRASLA_B ECReg(EC_Register_Base_Address + 0x1C14)

/* Transmit Slave Address C */
#define TRASLA_C ECReg(EC_Register_Base_Address + 0x1C2C)

/* Transmit Slave Address D */
#define TRASLA_D ECReg(EC_Register_Base_Address + 0x1C38)

/* Transmit Slave Address E */
#define TRASLA_E ECReg(EC_Register_Base_Address + 0x1CA3)

/* Transmit Slave Address F */
#define TRASLA_F ECReg(EC_Register_Base_Address + 0x1CB3)
//----------------------------------------------------------------------------
#define TRASLA_Read   BIT0 /* 1:Read Direction */
#define TRASLA_Write  ~(BIT0) /* 0:Write Direction */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Data 0 A */
#define D0REG_A ECReg(EC_Register_Base_Address + 0x1C04)

/* Host Data 0 B */
#define D0REG_B ECReg(EC_Register_Base_Address + 0x1C15)

/* Host Data 0 C */
#define D0REG_C ECReg(EC_Register_Base_Address + 0x1C2D)

/* Host Data 0 D */
#define D0REG_D ECReg(EC_Register_Base_Address + 0x1C39)

/* Host Data 0 E */
#define D0REG_E ECReg(EC_Register_Base_Address + 0x1CA4)

/* Host Data 0 F */
#define D0REG_F ECReg(EC_Register_Base_Address + 0x1CB4)
//----------------------------------------------------------------------------
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Data 1 A */
#define D1REG_A ECReg(EC_Register_Base_Address + 0x1C05)

/* Host Data 1 B */
#define D1REG_B ECReg(EC_Register_Base_Address + 0x1C16)

/* Host Data 1 C */
#define D1REG_C ECReg(EC_Register_Base_Address + 0x1C2E)

/* Host Data 1 D */
#define D1REG_D ECReg(EC_Register_Base_Address + 0x1C3A)

/* Host Data 1 E */
#define D1REG_E ECReg(EC_Register_Base_Address + 0x1CA6)

/* Host Data 1 F */
#define D1REG_F ECReg(EC_Register_Base_Address + 0x1CB6)
//----------------------------------------------------------------------------
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Block Data Byte A */
#define HOBDB_A ECReg(EC_Register_Base_Address + 0x1C06)

/* Host Block Data Byte B */
#define HOBDB_B ECReg(EC_Register_Base_Address + 0x1C17)

/* Host Block Data Byte C */
#define HOBDB_C ECReg(EC_Register_Base_Address + 0x1C2F)

/* Host Block Data Byte D */
#define HOBDB_D ECReg(EC_Register_Base_Address + 0x1C3B)

/* Host Block Data Byte E */
#define HOBDB_E ECReg(EC_Register_Base_Address + 0x1CA7)

/* Host Block Data Byte F */
#define HOBDB_F ECReg(EC_Register_Base_Address + 0x1CB7)
//----------------------------------------------------------------------------
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Packet Error Check A */
#define PECERC_A ECReg(EC_Register_Base_Address + 0x1C07)

/* Packet Error Check B */
#define PECERC_B ECReg(EC_Register_Base_Address + 0x1C18)

/* Packet Error Check C */
#define PECERC_C ECReg(EC_Register_Base_Address + 0x1C30)

/* Packet Error Check D */
#define PECERC_D ECReg(EC_Register_Base_Address + 0x1C3C)

/* Packet Error Check E */
#define PECERC_E ECReg(EC_Register_Base_Address + 0x1CA8)

/* Packet Error Check F */
#define PECERC_F ECReg(EC_Register_Base_Address + 0x1CB8)
//----------------------------------------------------------------------------
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Receive Slave Adress A */
#define RESLADR_A ECReg(EC_Register_Base_Address + 0x1C08)

/* Receive Slave Adress B */
#define RESLADR_B ECReg(EC_Register_Base_Address + 0x1C19)

/* Receive Slave Adress C */
#define RESLADR_C ECReg(EC_Register_Base_Address + 0x1C5A)
//----------------------------------------------------------------------------
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Receive Slave Adress_2 A */
#define RESLADR_2_A ECReg(EC_Register_Base_Address + 0x1C3F)

/* Receive Slave Adress_2 B */
#define RESLADR_2_B ECReg(EC_Register_Base_Address + 0x1C44)

/* Receive Slave Adress_2 C */
#define RESLADR_2_C ECReg(EC_Register_Base_Address + 0x1C54)
//----------------------------------------------------------------------------
#define RESLADR_2_Enable  BIT(7) /* Slave Address 2 Enable*/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Slave Data A */
#define SLDA_A ECReg(EC_Register_Base_Address + 0x1C09)

/* Slave Data B */
#define SLDA_B ECReg(EC_Register_Base_Address + 0x1C1A)

/* Slave Data C */
#define SLDA_C ECReg(EC_Register_Base_Address + 0x1C5B)
//----------------------------------------------------------------------------
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* SMBUS Pin Control A */
#define SMBPCTL_A ECReg(EC_Register_Base_Address + 0x1C0A)

/* SMBUS Pin Control B */
#define SMBPCTL_B ECReg(EC_Register_Base_Address + 0x1C1B)

/* SMBUS Pin Control C */
#define SMBPCTL_C ECReg(EC_Register_Base_Address + 0x1C31)

/* SMBUS Pin Control D */
#define SMBPCTL_D ECReg(EC_Register_Base_Address + 0x1C3D)

/* SMBUS Pin Control E */
#define SMBPCTL_E ECReg(EC_Register_Base_Address + 0x1CA9)

/* SMBUS Pin Control F */
#define SMBPCTL_F ECReg(EC_Register_Base_Address + 0x1CB9)
//----------------------------------------------------------------------------
#define  SMBPCTL_SSMBDCS BIT(7) /* (R-Only) Slave SMDAT Current State */
#define  SMBPCTL_SSMBCS BIT(6) /* (R-Only) Slave SMCLK Current State */
//#define   BIT(5)  /*  */
#define  SMBPCTL_SDACTLE BIT(4) /* SMDAT control Enable */
#define  SMBPCTL_SDACTL  BIT(3) /* SMDAT control */
#define  SMBPCTL_SCLCTL  BIT(2) /* SMCLK control */
#define  SMBPCTL_HSMBDCS BIT(1) /* (R-Only) Host SMCLK Current State */
#define  SMBPCTL_HSMBCS  BIT(0) /* (R-Only) Host SMCLK Current State */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Slave Status A */
#define SLSTA_A ECReg(EC_Register_Base_Address + 0x1C0B)

/* Slave Status B */
#define SLSTA_B ECReg(EC_Register_Base_Address + 0x1C1C)

/* Slave Status C */
#define SLSTA_C ECReg(EC_Register_Base_Address + 0x1C52)
//----------------------------------------------------------------------------
#define SLSTA_SSSLS  BIT(7)  /*(R/WC) Slave Stretch SMBCLK Low Status */
//#define   BIT(6)  /*  */
#define SLSTA_SPDS   BIT(5)  /*(R/WC) Stop Condition detect status */
#define SLSTA_MSLA2  BIT(4)  /*(R) Match Slave Address 2  */
#define SLSTA_RCS    BIT(3)  /*(R) Read cycle Status */
#define SLSTA_STS    BIT(2)  /*(R/WC) Slave Timeout Status  */
#define SLSTA_SDS    BIT(1)  /*(R/WC) Slave Data Status  */
#define SLSTA_HONOST BIT(0)  /*(R/WC) Host Notify Status  */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Slave Interrupt Control A */
#define SICR_A ECReg(EC_Register_Base_Address + 0x1C0C)

/* Slave Interrupt Control B */
#define SICR_B ECReg(EC_Register_Base_Address + 0x1C1D)

/* Slave Interrupt Control C */
#define SICR_C ECReg(EC_Register_Base_Address + 0x1C53)
//----------------------------------------------------------------------------
#define SICR_SDSEN    BIT(3)  /*(R/W) Slave Detect Stop Condition Interrupt Enable */
#define SICR_SDLTOEN  BIT(2)  /*(R/W) Slave SMDAT Low Timeout Enable  */
#define SICR_SITEN    BIT(1)  /*(R/W) Slave Inpterrupt Enable  */
#define SICR_HONOIN   BIT(0)  /*(R/W) Host Notify Interrupt Enable  */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Notify Device Adress A */
#define NDADR_A ECReg(EC_Register_Base_Address + 0x1C0D)

/* Notify Device Adress B */
#define NDADR_B ECReg(EC_Register_Base_Address + 0x1C1E)

/* Notify Device Adress C */
#define NDADR_C ECReg(EC_Register_Base_Address + 0x1C55)
//----------------------------------------------------------------------------
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Notify Data Low Byte A */
#define NDLB_A ECReg(EC_Register_Base_Address + 0x1C0E)

/* Notify Data Low Byte B */
#define NDLB_B ECReg(EC_Register_Base_Address + 0x1C1F)

/* Notify Data Low Byte C */
#define NDLB_C ECReg(EC_Register_Base_Address + 0x1C56)
//----------------------------------------------------------------------------
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Notify Data High Byte A */
#define NDHB_A ECReg(EC_Register_Base_Address + 0x1C0F)

/* Notify Data High Byte B */
#define NDHB_B ECReg(EC_Register_Base_Address + 0x1C20)

/* Notify Data High Byte C */
#define NDHB_C ECReg(EC_Register_Base_Address + 0x1C57)
//----------------------------------------------------------------------------
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Host Control2 A */
#define HOCTL2_A ECReg(EC_Register_Base_Address + 0x1C10)

/* Host Control2 B */
#define HOCTL2_B ECReg(EC_Register_Base_Address + 0x1C21)

/* Host Control2 C */
#define HOCTL2_C ECReg(EC_Register_Base_Address + 0x1C32)

/* Host Control2 D */
#define HOCTL2_D ECReg(EC_Register_Base_Address + 0x1C3E)

/* Host Control2 E */
#define HOCTL2_E ECReg(EC_Register_Base_Address + 0x1CAA)

/* Host Control2 F */
#define HOCTL2_F ECReg(EC_Register_Base_Address + 0x1CBA)
//----------------------------------------------------------------------------
#define HOCTL2_SSCL           BIT(7)  /*(R/W) Slave Sretch CLock Low */
//#define    BIT(6)  /*(R/W)  */
#define HOCTL2_SLVEN          BIT(5)  /*(R/W) SMBus Slave Enable */
#define HOCTL2_SMD_TO_EN      BIT(4)  /*(R/W)  SMDAT Timeout Enable */
#define HOCTL2_I2C_SW_ENABLE  BIT(3)  /*(R/W) I2C Switch ditection Enable */
#define HOCTL2_I2C_SW_WAIT    BIT(2)  /*(R/W) I2C Switch ditection Wait  */
#define HOCTL2_I2C_EN         BIT(1)  /*(R/W)  I2C Enable */
#define HOCTL2_SMHEN          BIT(0)  /*(R/W) SMBus Host Enable  */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* 4.7 μs Low Register */
#define SMB4P7USL ECReg(EC_Register_Base_Address + 0x1C22)

/* 4.7 μs High Register */
#define SMB4P0USH ECReg(EC_Register_Base_Address + 0x1C23)

/* 300 ns Register */
//#define SMB300NS ECReg(EC_Register_Base_Address + 0x1C24)

/* 250 ns Register */
#define SMB250NS ECReg(EC_Register_Base_Address + 0x1C25)
//----------------------------------------------------------------------------
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* 25 ms Register */
//#define SMB25MS ECReg(EC_Register_Base_Address + 0x1C26)
/* 25 ms Register Slave A*/
#define SMB25MS_SA ECReg(EC_Register_Base_Address + 0x1CC5)

/* 25 ms Register Slave A*/
#define SMB25MS_SB ECReg(EC_Register_Base_Address + 0x1CC6)

/* 25 ms Register Slave A*/
#define SMB25MS_SC ECReg(EC_Register_Base_Address + 0x1CC7)

/* 25 ms Register Slave A*/
#define SMB25MS_A ECReg(EC_Register_Base_Address + 0x1CC8)

/* 25 ms Register Slave A*/
#define SMB25MS_B ECReg(EC_Register_Base_Address + 0x1CC9)

/* 25 ms Register Slave A*/
#define SMB25MS_C ECReg(EC_Register_Base_Address + 0x1CCA)

/* 25 ms Register Slave A*/
#define SMB25MS_D ECReg(EC_Register_Base_Address + 0x1CCB)

/* 25 ms Register Slave A*/
#define SMB25MS_E ECReg(EC_Register_Base_Address + 0x1CCC)

/* 25 ms Register Slave A*/
#define SMB25MS_F ECReg(EC_Register_Base_Address + 0x1CCD)
//----------------------------------------------------------------------------
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* 45.3 μs Low Register */
#define SMB45P3USL ECReg(EC_Register_Base_Address + 0x1C27)

/* 45.3 μs High Register */
#define SMB45P3USH ECReg(EC_Register_Base_Address + 0x1C28)

/* 4.7 μs and 4.0 μs High Register */
#define SMB4P7A4P0H ECReg(EC_Register_Base_Address + 0x1C33)

/* Slave Interface Select */
#define SLVISEL ECReg(EC_Register_Base_Address + 0x1C34)
//----------------------------------------------------------------------------
#define SLVISEL_SBBF       BIT(6)  /*(R/W) SMBus B Bridge Function   */
#define SLVISEL_SABF       BIT(5)  /*(R/W) SMBus A Bridge Function */
#define SLVISEL_OVRSMDBG0  BIT(4)  /*(R/W) Override Debug Mode through SMBus*/
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* SMCLK Timing Setting Register A */
#define SCLKTS_A ECReg(EC_Register_Base_Address + 0x1C40)

/* SMCLK Timing Setting Register B */
#define SCLKTS_B ECReg(EC_Register_Base_Address + 0x1C41)

/* SMCLK Timing Setting Register C */
#define SCLKTS_C ECReg(EC_Register_Base_Address + 0x1C42)

/* SMCLK Timing Setting Register D */
#define SCLKTS_D ECReg(EC_Register_Base_Address + 0x1C43)

/* SMCLK Timing Setting Register E */
#define SCLKTS_E ECReg(EC_Register_Base_Address + 0x1CAB)

/* SMCLK Timing Setting Register F */
#define SCLKTS_F ECReg(EC_Register_Base_Address + 0x1CBB)
//----------------------------------------------------------------------------
// Just only SMBus A/B/C have support.
#define SCLKTS_ABC_SCLKSA1M          BIT(5)  /*(R/W) Slave SMCLK 1Mhz Setting */
#define SCLKTS_ABC_En_Slave1Mhz(_x_)    _x_ |= (BIT5)
#define SCLKTS_ABC_Dis_Slave1Mhz(_x_)    _x_ &= ~(BIT5)
//----------------------------------------------------------------------------
#define SCLKTS_FRSST    BIT(4)  /*(R/W)  Fix Repeat Start Setup Time */
//#define   BIT(3)  /*(R/W)   */
#define SCLKTS_SCLKA1M  BIT(2)  /*(R/W) Host SMCLK 1Mhz Setting */
#define SCLKTS_En_Slave1Mhz(_x_)    _x_ |= (BIT2)
#define SCLKTS_Dis_Slave1Mhz(_x_)    _x_ &= ~(BIT2)

#define SCLKTS_SCLKS1   BIT(1)  /*(R/W) SMCLK Setting */
#define SCLKTS_SCLKS0   BIT(0)  /*(R/W) SMCLK Setting */

#define SCLKTS_SCLKS_Diable(_x_)    _x_ &= ~(BIT0 + BIT1)
#define SCLKTS_SCLKS_50KHz(_x_)     _x_  = ((_x_ & ~(BIT0 + BIT1))|(BIT0)) 
#define SCLKTS_SCLKS_100KHz(_x_)    _x_  = ((_x_ & ~(BIT0 + BIT1))|(BIT1)) 
#define SCLKTS_SCLKS_400KHz(_x_)    _x_ |= (BIT0 + BIT1) 

//----------------------------------------------------------------------------
//[Example]    SMBus_MasterClock_A(CnstSCLKTS_SCLKS_400Khz);
//             SMBus_MasterClock(A,CnstSCLKTS_SCLKS_400Khz);

enum _SMB_SCLKTS_enum {  
   CnstSCLKTS_SCLKS_Disable = 0x00, //0x00
   CnstSCLKTS_SCLKS_50Khz,    //0x01
   CnstSCLKTS_SCLKS_100Khz,   //0x02
   CnstSCLKTS_SCLKS_400Khz,   //0x03
   CnstSCLKTS_SCLKS_1Mhz      //0x04
	}; 

typedef volatile union _SMB_SCLKTS_ABC_ {
	unsigned char byte;
	struct {
		unsigned char SCLKS : 3;            /*[0-1] (R/W)  SMCLK Setting  */  /*[2] SCLK1M (R/W) Host SMCLK 1Mhz Setting   */     
      unsigned char _B3None : 1;    /*[3] Reserved */ 
      unsigned char FRSST  : 1;    /*[4] Fix Repeat Start Setup Time */
      unsigned char SCLKSA1M : 1;  /*[5] Slave SMCLK 1Mhz Setting */        
      unsigned char _B67None : 2  ; /*[6-7] Reserved */ 
	} field;
} _sSMB_SCLKTS_ABC_;

typedef volatile union _SMB_SCLKTS_DEF_ {
	unsigned char byte;
	struct {
		unsigned char SCLKS : 3;          /*[0-1] (R/W)  SMCLK Setting  */ /*[2] SCLK1M (R/W) Host SMCLK 1Mhz Setting   */
      unsigned char _B3None : 1;  /*[3] Reserved */ 
      unsigned char FRSST  : 1;  /*[4] Fix Repeat Start Setup Time */  
      unsigned char _B57None : 3; /*[5-7] Reserved */ 
	} field;
} _sSMB_SCLKTS_EDF_;

#define Reg_SCLKTS_A (*((_sSMB_SCLKTS_ABC_ *)(EC_Register_Base_Address + 0x1C40)))
#define Reg_SCLKTS_B (*((_sSMB_SCLKTS_ABC_ *)(EC_Register_Base_Address + 0x1C41)))
#define Reg_SCLKTS_C (*((_sSMB_SCLKTS_ABC_ *)(EC_Register_Base_Address + 0x1C42)))
#define Reg_SCLKTS_D (*((_sSMB_SCLKTS_EDF_ *)(EC_Register_Base_Address + 0x1C43)))
#define Reg_SCLKTS_E (*((_sSMB_SCLKTS_EDF_ *)(EC_Register_Base_Address + 0x1CAB)))
#define Reg_SCLKTS_F (*((_sSMB_SCLKTS_EDF_ *)(EC_Register_Base_Address + 0x1CBB)))

#define SMBus_MasterClock_A(_CLKHz)  Reg_SCLKTS_A.field.SCLKS = _CLKHz //Master_A
#define SMBus_MasterClock_B(_CLKHz)  Reg_SCLKTS_B.field.SCLKS = _CLKHz //Master_B
#define SMBus_MasterClock_C(_CLKHz)  Reg_SCLKTS_C.field.SCLKS = _CLKHz //Master_C
#define SMBus_MasterClock_D(_CLKHz)  Reg_SCLKTS_D.field.SCLKS = _CLKHz //Master_D
#define SMBus_MasterClock_E(_CLKHz)  Reg_SCLKTS_E.field.SCLKS = _CLKHz //Master_E
#define SMBus_MasterClock_F(_CLKHz)  Reg_SCLKTS_F.field.SCLKS = _CLKHz //Master_F

#define SMBus_MasterClock(n,_CLKHz)   (SMBus_MasterClock_##n(_CLKHz))

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* SMbus FIFO Control 1 Register */
#define SMBFFCTRL1 ECReg(EC_Register_Base_Address + 0x1C45)
//----------------------------------------------------------------------------
#define SMBFFCTRL1_BLKDS1    BIT(4)  /*(R/WC) Block Done Status 1 */
#define SMBFFCTRL1_SFDFSF    BIT(4)  /*(R/WC) Start Fetch Data From Share FIFO */

#define SMBFFCTRL1_FF1EN     BIT(3)  /*(R/W) FIFO 1 Enable */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* SMBus FIFO Control 2 Register */
#define SMBFFCTRL2 ECReg(EC_Register_Base_Address + 0x1C47)
//----------------------------------------------------------------------------
#define SMBFFCTRL2_BLKDS2    BIT(4)  /*(R/WC) Block Done Status 2 */
#define SMBFFCTRL2_SFDFSF    BIT(4)  /*(R/WC) Start Fetch Data From Share FIFO */

#define SMBFFCTRL2_FFEN2     BIT(3)  /*(R/W) FIFO 2 Enable */

#define SMBFFCTRL2_Design_B()    SMBFFCTRL2 &= ~(BIT0 + BIT1 + BIT2)
#define SMBFFCTRL2_Design_C()    SMBFFCTRL2  = ((SMBFFCTRL2 & ~(BIT0 + BIT1 + BIT2))|(BIT0)) 
#define SMBFFCTRL2_Design_D()    SMBFFCTRL2  = ((SMBFFCTRL2 & ~(BIT0 + BIT1 + BIT2))|(BIT1)) 
#define SMBFFCTRL2_Design_E()    SMBFFCTRL2  = ((SMBFFCTRL2 & ~(BIT0 + BIT1 + BIT2))|(BIT0+BIT1)) 
#define SMBFFCTRL2_Design_F()    SMBFFCTRL2  = ((SMBFFCTRL2 & ~(BIT0 + BIT1 + BIT2))|(BIT2)) 

//----------------------------------------------------------------------------
//[Example]    

enum _SMB_SMBFFCTRL2_enum {  
   CnstSMBFFCTRL2_Design_B = 0x00, //0x00
   CnstSMBFFCTRL2_Design_C,        //0x01
   CnstSMBFFCTRL2_Design_D,        //0x02
   CnstSMBFFCTRL2_Design_E,        //0x03
   CnstSMBFFCTRL2_Design_F         //0x04
	}; 

typedef volatile union _SMB_SMBFFCTRL2_ {
	unsigned char byte;
	struct {
		unsigned char FFCHSEL2 : 3;   /*[0-2] (R/W) FIFO 2 Design Select  */     
      unsigned char FFEN2 : 1;    /*[3] FIFO 2 Enable */ 
      unsigned char BLKDS2  : 1;    /*[4] Block Done Status 2 */
      unsigned char _B57None : 3  ; /*[5-7] Reserved */ 
	} field;
} _sSMB_SMBFFCTRL2_;

#define Reg_SMBFFCTRL2 (*((_sSMB_SMBFFCTRL2_ *)(EC_Register_Base_Address + 0x1C47)))

#define SMBus_Master_FIFO2_Select(_FIFOch)  Reg_SMBFFCTRL2.field.FFCHSEL2 = _FIFOch 

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* SMBus FIFO Status 1 Register */
#define SMBFFSTS1 ECReg(EC_Register_Base_Address + 0x1C46)

/* SMBus FIFO Status 2 Register */
#define SMBFFSTS2 ECReg(EC_Register_Base_Address + 0x1C48)
//----------------------------------------------------------------------------
#define SMBFFSTS_Empty    BIT(7)  /*(R)  FIFO Empty */
#define SMBFFSTS_Full     BIT(6)  /*(R)  FIFO Full */
#define SMBFFSTS_ByteCount_Mask  0x3F  /*(R) [5-0] FIFO Byte Count  */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* HOST Nack Source A */
#define HONACKSRC_A ECReg(EC_Register_Base_Address + 0x1C49)

/* HOST Nack Source B */
#define HONACKSRC_B ECReg(EC_Register_Base_Address + 0x1C4A)

/* HOST Nack Source C */
#define HONACKSRC_C ECReg(EC_Register_Base_Address + 0x1C4B)

/* HOST Nack Source D */
#define HONACKSRC_D ECReg(EC_Register_Base_Address + 0x1C4C)

/* HOST Nack Source E */
#define HONACKSRC_E ECReg(EC_Register_Base_Address + 0x1CAC)

/* HOST Nack Source F */
#define HONACKSRC_F ECReg(EC_Register_Base_Address + 0x1CBC)
//----------------------------------------------------------------------------
#define HONACKSRC_SSMCDTD    BIT(5)  /*(R/W) Slaves SMCLK & SMDAT Timeout Disable */
#define HONACKSRC_HSMCDTD    BIT(4)  /*(R/W) Host SMCLK & SMDAT Timeout Disable */

// (HNACKS)[2-0] (R/WC) Host Nack Source 
#define HNACKS_NoNAck  0x00
#define HNACKS_SlaveAddrNack 0x01
#define HNACKS_CmdNack 0x02
#define HNACKS_SlaveAddrReadNack 0x03
#define HNACKS_DataLowByteNack 0x04
#define HNACKS_DataHighByteNack 0x05
#define HNACKS_DataNack 0x06
#define HNACKS_PECNack 0x07
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Slave FIFO Threshold */
#define SLVFTH ECReg(EC_Register_Base_Address + 0x1C4D)
//----------------------------------------------------------------------------
// (SFTH)[1-0] (R/W) Slave Dedicated FIFO Threshold
#define SLVFTH_SFTH_4Byte  0x00
#define SLVFTH_SFTH_8Byte  0x01
#define SLVFTH_SFTH_12Byte 0x02
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* DMA from Flash SMB Dedicated FIFO Selection */
#define DFTSDFSEL ECReg(EC_Register_Base_Address + 0x1C4E)
//----------------------------------------------------------------------------
// (DFTSDFS)[2-0] (R/W) DMA from Flash to SMB Dedicated FIFO Selection
#define DFTSDFSEL_Slave_A  0x00
#define DFTSDFSEL_Slave_B  0x01
#define DFTSDFSEL_Slave_C  0x02
#define DFTSDFSEL_Master_A    0x04
#define DFTSDFSEL_Master_BCD  0x05
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Master FIFO Threshold */
#define MSTHTH ECReg(EC_Register_Base_Address + 0x1C4F)
//----------------------------------------------------------------------------
// (MFTH)[1-0] (R/W) Slave Dedicated FIFO Threshold
#define MLVFTH_MFTH_4Byte  0x00
#define MLVFTH_MFTH_8Byte  0x01
#define MLVFTH_MFTH_12Byte 0x02
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Master FIFO Threshold Enable */
#define MFTHEN ECReg(EC_Register_Base_Address + 0x1C50)
//----------------------------------------------------------------------------
#define MFTHEN_MARDA    BIT(7)  /*(R/W) Master A Receive Data Available Func */
#define MFTHEN_MBRDA    BIT(6)  /*(R/W) Master B Receive Data Available Func */
#define MFTHEN_MCRDA    BIT(5)  /*(R/W) Master C Receive Data Available Func */
#define MFTHEN_MDRDA    BIT(4)  /*(R/W) Master D Receive Data Available Func */
#define MFTHEN_MATDA    BIT(3)  /*(R/W) Master A Transmitter Data Available Func */
#define MFTHEN_MBTDA    BIT(2)  /*(R/W) Master B Transmitter Data Available Func */
#define MFTHEN_MCTDA    BIT(1)  /*(R/W) Master C Transmitter Data Available Func */
#define MFTHEN_MDTDA    BIT(0)  /*(R/W) Master D Transmitter Data Available Func */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Master FIFO Threshold Interrupt Status */
#define MFTISTA ECReg(EC_Register_Base_Address + 0x1C51)
//----------------------------------------------------------------------------
#define MFTISTA_MARID    BIT(7)  /*(R/WC) Master A Rx Interrupt Detected */
#define MFTISTA_MBRID    BIT(6)  /*(R/WC) Master B Rx Interrupt Detected */
#define MFTISTA_MCRID    BIT(5)  /*(R/WC) Master C Rx Interrupt Detected */
#define MFTISTA_MDRID    BIT(4)  /*(R/WC) Master D Rx Interrupt Detected */
#define MFTISTA_MATID    BIT(3)  /*(R/WC) Master A Tx Interrupt Detected */
#define MFTISTA_MBTID    BIT(2)  /*(R/WC) Master B Tx Interrupt Detected */
#define MFTISTA_MCTID    BIT(1)  /*(R/WC) Master C Tx Interrupt Detected */
#define MFTISTA_MDTID    BIT(0)  /*(R/WC) Master D Tx Interrupt Detected */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Slave FIFO Threshold Enable */
#define SFTHEN ECReg(EC_Register_Base_Address + 0x1C58)
//----------------------------------------------------------------------------
//#define     BIT(7)  /*(R/W)  */
//#define     BIT(6)  /*(R/W)  */
#define SFTHEN_SCRDAF    BIT(5)  /*(R/W) Slave C Receive Data Availavle Func */
#define SFTHEN_SCTDAF    BIT(4)  /*(R/W) Slave C Transmitter Data Availavle Func */
#define SFTHEN_SBRDAF    BIT(3)  /*(R/W) Slave B Receive Data Availavle Func */
#define SFTHEN_SBTDAF    BIT(2)  /*(R/W) Slave B Transmitter Data Availavle Func */
#define SFTHEN_SARDAF    BIT(1)  /*(R/W) Slave A Receive Data Availavle Func */
#define SFTHEN_SATDAF    BIT(0)  /*(R/W) Slave A Transmitter Data Availavle Func */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Slave FIFO Threshold Interrupt Status */
#define SFTISTA ECReg(EC_Register_Base_Address + 0x1C59)
//----------------------------------------------------------------------------
//#define     BIT(7)  /*(R/W)  */
//#define     BIT(6)  /*(R/W)  */
#define SFTISTA_SCRXIDSA    BIT(5)  /*(R/W) Slave C RX Interrupt Detected for Slave A */
#define SFTISTA_SCTXIDSA    BIT(4)  /*(R/W) Slave C TX Interrupt Detected for Slave A */
#define SFTISTA_SBRXIDSA    BIT(3)  /*(R/W) Slave B RX Interrupt Detected for Slave A */
#define SFTISTA_SBTXIDSA    BIT(2)  /*(R/W) Slave B TX Interrupt Detected for Slave A */
#define SFTISTA_SARXIDSA    BIT(1)  /*(R/W) Slave A RX Interrupt Detected for Slave A */
#define SFTISTA_SATXIDSA    BIT(0)  /*(R/W) Slave A TX Interrupt Detected for Slave A */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Slave A Dedicated FIFO Pre-defined Control Register */
#define SADFPCTL ECReg(EC_Register_Base_Address + 0x1C5E)
//----------------------------------------------------------------------------
//#define     BIT(7)  /*(R/W)  */
//#define     BIT(6)  /*(R/W)  */
//#define     BIT(5)  /*(R/W)  */
//#define     BIT(4)  /*(R/W)  */
#define SADFPCTL_HSAPFME  BIT(3)   /*(R/W) Hardware Slave A (for Pre-defined) Follow Mode Enable */
#define SADFPCTL_SABBS    BIT(2)   /*(R)   Slave A Bridge Busy Status */
#define SADFPCTL_HSAPE    BIT(1)   /*(R/W) Hardware Slave A (for Pre-defined) Enable */
#define SADFPCTL_SADFE    BIT(0)   /*(R/W) Slave A Dedicated FIFO Enable */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Slave FIFO Status */
#define SFFSTA ECReg(EC_Register_Base_Address + 0x1C5F)
//----------------------------------------------------------------------------
#define SFFSTA_Empty    BIT(7)  /*(R)  FIFO Empty */
#define SFFSTA_Full     BIT(6)  /*(R)  FIFO Full */
#define SFFSTA_ByteCount_Mask  0x1F  /*(R) [4-0] FIFO Byte Count  */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* SMBus Design Switch Interface Control */
#define SDSIC ECReg(EC_Register_Base_Address + 0x1C60)

/* SMBus Design Switch Interface Control 2 */
#define SDSIC2 ECReg(EC_Register_Base_Address + 0x1C61)

/* SMBus Design Switch Interface Control 3 */
#define SDSIC3 ECReg(EC_Register_Base_Address + 0x1C99)

/* SMBus Design Switch Interface Control 4 */
#define SDSIC4 ECReg(EC_Register_Base_Address + 0x1CCE)

/* SMBus Design Switch Interface Control 5 */
#define SDSIC5 ECReg(EC_Register_Base_Address + 0x1CCF)
//----------------------------------------------------------------------------
enum _SMB_SDSICx_enum {  
   CnstSDSIC_Lnibble_Interface0_SMBus0 = 0x01,
   CnstSDSIC_Lnibble_Interface1_SMBus1,   //0x02
   CnstSDSIC_Lnibble_Interface2_SMBus2,   //0x03
   CnstSDSIC_Lnibble_Interface3_SMBus3,   //0x04
   CnstSDSIC_Lnibble_Interface4_SMBus4,   //0x05
   CnstSDSIC_Lnibble_Interface5_SMBus5,   //0x06
   CnstSDSIC_Lnibble_Interface6_SMBus6,   //0x07
   CnstSDSIC_Lnibble_Interface7_SMBus7,   //0x08
   CnstSDSIC_Lnibble_Interface8_SMBus8,   //0x09
   CnstSDSIC_Hnibble_Interface0_SMBus0 = 0x10, //0x10
   CnstSDSIC_Hnibble_Interface1_SMBus1 = 0x20, //0x20
   CnstSDSIC_Hnibble_Interface2_SMBus2 = 0x30, //0x30
   CnstSDSIC_Hnibble_Interface3_SMBus3 = 0x40, //0x40
   CnstSDSIC_Hnibble_Interface4_SMBus4 = 0x50, //0x50
   CnstSDSIC_Hnibble_Interface5_SMBus5 = 0x60, //0x60
   CnstSDSIC_Hnibble_Interface6_SMBus6 = 0x70, //0x70
   CnstSDSIC_Hnibble_Interface7_SMBus7 = 0x80, //0x80
   CnstSDSIC_Hnibble_Interface8_SMBus8 = 0x90, //0x90
	}; 
//----------------------------------------------------------------------------
//[Example]   SMBus_Design_Switch_MA(CnstSDSIC_Interface4_SMBus4);
//            SMBus_Design_Switch(MA,CnstSDSIC_Interface4_SMBus4);

enum _SMB_SDSIC_enum {  
   CnstSDSIC_Interface0_SMBus0 = 0x01,
   CnstSDSIC_Interface1_SMBus1,   //0x02
   CnstSDSIC_Interface2_SMBus2,   //0x03
   CnstSDSIC_Interface3_SMBus3,   //0x04
   CnstSDSIC_Interface4_SMBus4,   //0x05
   CnstSDSIC_Interface5_SMBus5,   //0x06
   CnstSDSIC_Interface6_SMBus6,   //0x07
   CnstSDSIC_Interface7_SMBus7,   //0x08
   CnstSDSIC_Interface8_SMBus8    //0x09
	}; 

typedef volatile union _SMB_SDSIC_ {
	unsigned char byte;
	struct {
		unsigned char Hnibble : 4;  /*[7-4] (R/W) Design X SMbus Switch to Interface  */
		unsigned char Lnibble : 4;  /*[3-0] (R/W) Design Y SMbus Switch to Interface  */
	} field;
} _sSMB_SDSIC_;

#define Reg_SDSIC (*((_sSMB_SDSIC_ *)(EC_Register_Base_Address + 0x1C60)))
#define Reg_SDSIC2 (*((_sSMB_SDSIC_ *)(EC_Register_Base_Address + 0x1C61)))
#define Reg_SDSIC3 (*((_sSMB_SDSIC_ *)(EC_Register_Base_Address + 0x1C99)))
#define Reg_SDSIC4 (*((_sSMB_SDSIC_ *)(EC_Register_Base_Address + 0x1CCE)))
#define Reg_SDSIC5 (*((_sSMB_SDSIC_ *)(EC_Register_Base_Address + 0x1CCF)))

#define SMBus_Design_Switch_MA(_SWChannel)  Reg_SDSIC.field.Lnibble = _SWChannel //Master_A
#define SMBus_Design_Switch_MB(_SWChannel)  Reg_SDSIC.field.Hnibble = _SWChannel //Master_B
#define SMBus_Design_Switch_MC(_SWChannel)  Reg_SDSIC2.field.Lnibble = _SWChannel //Master_C
#define SMBus_Design_Switch_MD(_SWChannel)  Reg_SDSIC2.field.Hnibble = _SWChannel //Master_D
#define SMBus_Design_Switch_ME(_SWChannel)  Reg_SDSIC3.field.Lnibble = _SWChannel //Master_E
#define SMBus_Design_Switch_MF(_SWChannel)  Reg_SDSIC3.field.Hnibble = _SWChannel //Master_F
#define SMBus_Design_Switch_SA(_SWChannel)  Reg_SDSIC4.field.Lnibble = _SWChannel //Slave_A
#define SMBus_Design_Switch_SB(_SWChannel)  Reg_SDSIC4.field.Hnibble = _SWChannel //Slave_B
#define SMBus_Design_Switch_SC(_SWChannel)  Reg_SDSIC5.field.Hnibble = _SWChannel //Slave_C

#define SMBus_Design_Switch(n, _SWChannel)   (SMBus_Design_Switch_##n(_SWChannel))
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Slave B Dedicated FIFO Pre-defined Control Register */
#define SBDFPCTL ECReg(EC_Register_Base_Address + 0x1C62)
//----------------------------------------------------------------------------
//#define     BIT(7)  /*(R/W)  */
//#define     BIT(6)  /*(R/W)  */
//#define     BIT(5)  /*(R/W)  */
//#define     BIT(4)  /*(R/W)  */
#define SBDFPCTL_HSAPFME  BIT(3)   /*(R/W) Hardware Slave B (for Pre-defined) Follow Mode Enable */
#define SBDFPCTL_SABBS    BIT(2)   /*(R)   Slave B Bridge Busy Status */
#define SBDFPCTL_HSAPE    BIT(1)   /*(R/W) Hardware Slave B (for Pre-defined) Enable */
#define SBDFPCTL_SADFE    BIT(0)   /*(R/W) Slave B Dedicated FIFO Enable */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Slave B Dedicated FIFO Status */
#define SBDFFSTA ECReg(EC_Register_Base_Address + 0x1C63)
//----------------------------------------------------------------------------
#define SBDFFSTA_Empty    BIT(7)  /*(R)  FIFO Empty */
#define SBDFFSTA_Full     BIT(6)  /*(R)  FIFO Full */
#define SBDFFSTA_ByteCount_Mask  0x1F  /*(R) [4-0] FIFO Byte Count  */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Slave C Dedicated FIFO Pre-defined Control Register */
#define SCDFPCTL ECReg(EC_Register_Base_Address + 0x1C64)
//----------------------------------------------------------------------------
#define SCDFPCTL_SCDFE     BIT(0)  /*(R/W)  Slave C Dedicated FIFO Enable */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Slave C Dedicated FIFO Status */
#define SCDFFSTA ECReg(EC_Register_Base_Address + 0x1C65)
//----------------------------------------------------------------------------
#define SCDFFSTA_Empty    BIT(7)  /*(R)  FIFO Empty */
#define SCDFFSTA_Full     BIT(6)  /*(R)  FIFO Full */
#define SCDFFSTA_ByteCount_Mask  0x1F  /*(R) [4-0] FIFO Byte Count  */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* I2C Wr to Rd FIFO Register */
#define I2CW2RF ECReg(EC_Register_Base_Address + 0x1C69)
//----------------------------------------------------------------------------
#define I2CW2RF_MAIF     BIT(7)  /*(R/W)  Master A I2C Wr->Rd FIFO Function   */
#define I2CW2RF_MBCDEFIF BIT(6)  /*(R/W)  Master BCDEF I2C Wr->Rd FIFO Function  */
//#define     BIT(5)  /*(R/W)  */
//#define     BIT(4)  /*(R/W)  */
#define I2CW2RF_MDIFI    BIT(3)  /*(R/W) Master D I2C Wr->Rd FIFO Interrupt */
#define I2CW2RF_MCIFI    BIT(2)  /*(R/W) Master C I2C Wr->Rd FIFO Interrupt */
#define I2CW2RF_MBIFI    BIT(1)  /*(R/W) Master B I2C Wr->Rd FIFO Interrupt */
#define I2CW2RF_MAIFI    BIT(0)  /*(R/W) Master A I2C Wr->Rd FIFO Interrupt */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* I2C Wr to Rd FIFO Interrupt Status */
#define IWRFISTA ECReg(EC_Register_Base_Address + 0x1C6A)
//----------------------------------------------------------------------------
#define IWRFISTA_MFIFI    BIT(7)  /*(R/W) Master F I2C Wr->Rd FIFO Interrupt   */
#define IWRFISTA_MEIFI    BIT(6)  /*(R/W) Master E I2C Wr->Rd FIFO Interrupt  */
#define IWRFISTA_MFIFID    BIT(5)  /*(R/WC) Master F I2C Wr->Rd FIFO Interrupt Detected */
#define IWRFISTA_MEIFID    BIT(4)  /*(R/WC) Master E I2C Wr->Rd FIFO Interrupt Detected */
#define IWRFISTA_MDIFID    BIT(3)  /*(R/WC) Master D I2C Wr->Rd FIFO Interrupt Detected */
#define IWRFISTA_MCIFID    BIT(2)  /*(R/WC) Master C I2C Wr->Rd FIFO Interrupt Detected */
#define IWRFISTA_MBIFID    BIT(1)  /*(R/WC) Master B I2C Wr->Rd FIFO Interrupt Detected */
#define IWRFISTA_MAIFID    BIT(0)  /*(R/WC) Master A I2C Wr->Rd FIFO Interrupt Detected */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Shared FIFO Function Enable */
#define SFFE ECReg(EC_Register_Base_Address + 0x1C6F)
//----------------------------------------------------------------------------
//#define     BIT(7)  /*(R/W)  */
#define SFFE_SFSCE     BIT(6)  /*(R/W) Share FIFO For Slave C Enable */
#define SFFE_SFSBE     BIT(5)  /*(R/W) Share FIFO For Slave B Enable */
#define SFFE_SFSAE     BIT(4)  /*(R/W) Share FIFO For Slave A Enable */
//#define     BIT(3)  /*(R/W)  */
//#define     BIT(2)  /*(R/W)  */
#define SFFE_SFMBCDEFE BIT(1)  /*(R/W) Shared FIFO For Master B,C,D,E,F Enable    */
#define SFFE_SFMAE     BIT(0)  /*(R/W) Shared FIFO For Master A Enable  */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* SMBus Interface Switch Pin Control */
#define SISPC ECReg(EC_Register_Base_Address + 0x1C73)
//----------------------------------------------------------------------------
//#define     BIT(7)  /*(R/W)  */
//#define     BIT(6)  /*(R/W)  */
#define SISPC_SMBIF5SC    BIT(5)  /*(W) SMBus Interface 5 Switch Control */
#define SISPC_SMBIF4SC    BIT(4)  /*(W) SMBus Interface 4 Switch Control */
#define SISPC_SMBIF3SC    BIT(3)  /*(W) SMBus Interface 3 Switch Control */
#define SISPC_SMBIF2SC    BIT(2)  /*(W) SMBus Interface 2 Switch Control */
#define SISPC_SMBIF1SC    BIT(1)  /*(W) SMBus Interface 1 Switch Control */
#define SISPC_SMBIF0SC    BIT(0)  /*(W) SMBus Interface 0 Switch Control */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* SMBus Interface Switch Pin Control 2 */
#define SISPC2 ECReg(EC_Register_Base_Address + 0x1CD0)
//----------------------------------------------------------------------------
#define SISPC2_SMBIF8SC    BIT(7)  /*(W) SMBus Interface 8 Switch Control */
#define SISPC2_SMBIF7SC    BIT(6)  /*(W) SMBus Interface 7 Switch Control */
#define SISPC2_SMBIF6SC    BIT(5)  /*(W) SMBus Interface 6 Switch Control */
//#define     BIT(4)  /*(R/W)  */
//#define     BIT(3)  /*(R/W)  */
//#define     BIT(2)  /*(R/W)  */
//#define     BIT(1)  /*(R/W)  */
//#define     BIT(0)  /*(R/W)  */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Master Shared FIFO Size Select */
#define MSFSS ECReg(EC_Register_Base_Address + 0x1C76)
//----------------------------------------------------------------------------
// (SFSFMBCDEF)[6-4] (R/W) Shared FIFO size For Master B,C,D,E,F 
// (SFSFMA)[2-0] (R/W) Slaved FIFO Size For Master A
enum _SMB_MSFSS_enum {  
   CnstMSFSS_A_SharedFIFOSize_def32Byte = 0x00, //0x00
   CnstMSFSS_A_SharedFIFOSize_32Byte = 0x02, //0x02
   CnstMSFSS_A_SharedFIFOSize_64Byte,         //0x03
   CnstMSFSS_A_SharedFIFOSize_128Byte,        //0x04
   CnstMSFSS_A_SharedFIFOSize_256Byte,        //0x05

   CnstMSFSS_BCDEF_SharedFIFOSize_def32Byte = 0x00, //0x00
   CnstMSFSS_BCDEF_SharedFIFOSize_32Byte = 0x20,   //0x20
   CnstMSFSS_BCDEF_SharedFIFOSize_64Byte = 0x30,   //0x30
   CnstMSFSS_BCDEF_SharedFIFOSize_128Byte = 0x40,  //0x40
   CnstMSFSS_BCDEF_SharedFIFOSize_256Byte = 0x50,  //0x50

	}; 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Slave Shared FIFO Size Select 1 */
#define SSFSS1 ECReg(EC_Register_Base_Address + 0x1C77)
//----------------------------------------------------------------------------
// (SFSFSB)[6-4] (R/W) Shared FIFO size For Slave B
// (SFSFSA)[2-0] (R/W) Slaved FIFO Size For Slave A
enum _SMB_SSFSS1_enum {  
   CnstSSFSS1_A_SharedFIFOSize_def32Byte = 0x00, //0x00
   CnstSSFSS1_A_SharedFIFOSize_32Byte = 0x02, //0x02
   CnstSSFSS1_A_SharedFIFOSize_64Byte,         //0x03
   CnstSSFSS1_A_SharedFIFOSize_128Byte,        //0x04
   CnstSSFSS1_A_SharedFIFOSize_256Byte,        //0x05

   CnstSSFSS1_B_SharedFIFOSize_def32Byte = 0x00, //0x00
   CnstSSFSS1_B_SharedFIFOSize_32Byte = 0x20,   //0x20
   CnstSSFSS1_B_SharedFIFOSize_64Byte = 0x30,   //0x30
   CnstSSFSS1_B_SharedFIFOSize_128Byte = 0x40,  //0x40
   CnstSSFSS1_B_SharedFIFOSize_256Byte = 0x50,  //0x50

	}; 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Shared FIFO Base Address for Master A */
#define SFBAMA ECReg(EC_Register_Base_Address + 0x1C78)

/* Shared FIFO Base Address for Master BCD */
#define SFBAMBCD ECReg(EC_Register_Base_Address + 0x1C7E)

/* Shared FIFO Base Address for Slave A */
#define SFBASA ECReg(EC_Register_Base_Address + 0x1C80)

/* Shared FIFO Base Address for Slave B */
#define SFBASB ECReg(EC_Register_Base_Address + 0x1C82)

/* Shared FIFO Base Address for Slave C */
#define SFBASC ECReg(EC_Register_Base_Address + 0x1C84)

/* Slave Shared FIFO Size Select 2 */
#define SSFSS2 ECReg(EC_Register_Base_Address + 0x1C87)
//----------------------------------------------------------------------------
// (SFSFSC)[2-0] (R/W) Slaved FIFO Size For Slave C
enum _SMB_SSFSS2_enum {  
   CnstSSFSS2_C_SharedFIFOSize_def32Byte = 0x00, //0x00
   CnstSSFSS2_C_SharedFIFOSize_32Byte = 0x02, //0x02
   CnstSSFSS2_C_SharedFIFOSize_64Byte,         //0x03
   CnstSSFSS2_C_SharedFIFOSize_128Byte,        //0x04
   CnstSSFSS2_C_SharedFIFOSize_256Byte,        //0x05
	}; 
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Hardwired PEC Register */
#define HWPEC ECReg(EC_Register_Base_Address + 0x1C88)
//----------------------------------------------------------------------------
//#define     BIT(7)  /*(R/W)  */
#define HWPEC_SCHPF     BIT(6)  /*(R/W) Slave C Hardwired PEC Function */
#define HWPEC_SBHPF     BIT(5)  /*(R/W) Slave B Hardwired PEC Function */
#define HWPEC_SAHPF     BIT(4)  /*(R/W) Slave A Hardwired PEC Function */
#define HWPEC_MDHPF     BIT(3)  /*(R/W) Master D Hardwired PEC Function */
#define HWPEC_MCHPF     BIT(2)  /*(R/W) Master C Hardwired PEC Function */
#define HWPEC_MBHPF     BIT(1)  /*(R/W) Master B Hardwired PEC Function */
#define HWPEC_MAHPF     BIT(0)  /*(R/W) Master A Hardwired PEC Function */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Hardwired PEC Error Status */
#define HWPES ECReg(EC_Register_Base_Address + 0x1C89)
//----------------------------------------------------------------------------
//#define     BIT(7)  /*(R/W)  */
#define HWPES_SCHPCE     BIT(6)  /*(R/WC) Slave C Hardwired PEC Check Error */
#define HWPES_SBHPCE     BIT(5)  /*(R/WC) Slave B Hardwired PEC Check Error */
#define HWPES_SAHPCE     BIT(4)  /*(R/WC) Slave A Hardwired PEC Check Error */
#define HWPES_MDHPCE     BIT(3)  /*(R/WC) Master D Hardwired PEC Check Error */
#define HWPES_MCHPCE     BIT(2)  /*(R/WC) Master C Hardwired PEC Check Error */
#define HWPES_MBHPCE     BIT(1)  /*(R/WC) Master B Hardwired PEC Check Error */
#define HWPES_MAHPCE     BIT(0)  /*(R/WC) Master A Hardwired PEC Check Error */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Slave Transaction PEC Control Register */
#define SLVTPECC ECReg(EC_Register_Base_Address + 0x1C8A)
//----------------------------------------------------------------------------
//#define      BIT(7)  /*(R/W)  */
//#define      BIT(6)  /*(R/W)  */
//#define      BIT(5)  /*(R/W)  */
//#define      BIT(4)  /*(R/W)  */
//#define      BIT(3)  /*(R/W)  */
#define SLVTPECC_SLVCTCP     BIT(2)  /*(R/W) Slave C Transaction Contains PEC */
#define SLVTPECC_SLVBTCP     BIT(1)  /*(R/W) Slave B Transaction Contains PEC */
#define SLVTPECC_SLVATCP     BIT(0)  /*(R/W) Slave A Transaction Contains PEC */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Slave Hardwired PEC Value A */
#define SHWPECV_A ECReg(EC_Register_Base_Address + 0x1C8B)

/* Slave Hardwired PEC Value B */
#define SHWPECV_B ECReg(EC_Register_Base_Address + 0x1C8C)

/* Slave Hardwired PEC Value C */
#define SHWPECV_C ECReg(EC_Register_Base_Address + 0x1C8D)
//----------------------------------------------------------------------------
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Bridge Timeout Interrupt Enable Register */
#define BTOIER ECReg(EC_Register_Base_Address + 0x1C8E)
//----------------------------------------------------------------------------
#define BTOIER_MDBTOIE     BIT(7)  /*(R/W) Master D Bridge Timeout Interrupt Enable */
#define BTOIER_SBBTOIE     BIT(6)  /*(R/W) Slave B Bridge Timeout Interrupt Enable */
#define BTOIER_MCBTOIE     BIT(5)  /*(R/W) Master C Bridge Timeout Interrupt Enable */
#define BTOIER_SABTOIE     BIT(4)  /*(R/W) Slave A Bridge Timeout Interrupt Enable */
#define BTOIER_MDBTOS     BIT(3)  /*(R/WC) Master D Bridge Timeout Status */
#define BTOIER_SBBTOS     BIT(2)  /*(R/WC) Slave B Bridge Timeout Status */
#define BTOIER_MCBTOS     BIT(1)  /*(R/WC) Master C Bridge Timeout Status */
#define BTOIER_SABTOS     BIT(0)  /*(R/WC) Slave A Bridge Timeout Status */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* I2C Shared FIFO Byte Count H A */
#define ISFBCH_A ECReg(EC_Register_Base_Address + 0x1C90)

/* I2C Shared FIFO Byte Count H B */
#define ISFBCH_B ECReg(EC_Register_Base_Address + 0x1C91)

/* I2C Shared FIFO Byte Count H C */
#define ISFBCH_C ECReg(EC_Register_Base_Address + 0x1C92)

/* I2C Shared FIFO Byte Count H D */
#define ISFBCH_D ECReg(EC_Register_Base_Address + 0x1C93)

/* I2C Shared FIFO Byte Count H E */
#define ISFBCH_E ECReg(EC_Register_Base_Address + 0x1CA5)

/* I2C Shared FIFO Byte Count H F */
#define ISFBCH_F ECReg(EC_Register_Base_Address + 0x1CB5)
//----------------------------------------------------------------------------
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Master Dedicated FIFO Threshold Enable 2 */
#define MFTHEN2 ECReg(EC_Register_Base_Address + 0x1C9C)
//----------------------------------------------------------------------------
#define MFTHEN2_MERDA    BIT(7)  /*(R/W) Master E Receive Data Available Func */
#define MFTHEN2_MFRDA    BIT(6)  /*(R/W) Master F Receive Data Available Func */
//#define     BIT(5)  /*(R/W)  */
//#define     BIT(4)  /*(R/W)  */
#define MFTHEN2_METDA    BIT(3)  /*(R/W) Master E Transmitter Data Available Func */
#define MFTHEN2_MFTDA    BIT(2)  /*(R/W) Master F Transmitter Data Available Func */
//#define     BIT(1)  /*(R/W)  */
//#define     BIT(0)  /*(R/W)  */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Master Dedicated FIFO Threshold Interrupt Status 2 */
#define MFTISTA2 ECReg(EC_Register_Base_Address + 0x1C9D)
//----------------------------------------------------------------------------
#define MFTISTA_MERID    BIT(7)  /*(R/WC) Master E Rx Interrupt Detected */
#define MFTISTA_MFRID    BIT(6)  /*(R/WC) Master F Rx Interrupt Detected */
//#define     BIT(5)  /*(R/W)  */
//#define     BIT(4)  /*(R/W)  */
#define MFTISTA_METID    BIT(3)  /*(R/WC) Master E Tx Interrupt Detected */
#define MFTISTA_MFTID    BIT(2)  /*(R/WC) Master F Tx Interrupt Detected */
//#define     BIT(1)  /*(R/W)  */
//#define     BIT(0)  /*(R/W)  */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Hardwired PEC Register 2 */
#define HWPEC2 ECReg(EC_Register_Base_Address + 0x1C9E)
//----------------------------------------------------------------------------
//#define      BIT(7)  /*(R/W)  */
//#define      BIT(6)  /*(R/W)  */
//#define      BIT(5)  /*(R/W)  */
//#define      BIT(4)  /*(R/W)  */
//#define      BIT(3)  /*(R/W)  */
//#define      BIT(2)  /*(R/W)  */
#define HWPEC2_MFHPF     BIT(1)  /*(R/W) Master F Hardwired PEC Function */
#define HWPEC2_MEHPF     BIT(0)  /*(R/W) Master E Hardwired PEC Function */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Hardwired PEC Error Status 2 */
#define HWPES2 ECReg(EC_Register_Base_Address + 0x1C9F)
//----------------------------------------------------------------------------
//#define      BIT(7)  /*(R/W)  */
//#define      BIT(6)  /*(R/W)  */
//#define      BIT(5)  /*(R/W)  */
//#define      BIT(4)  /*(R/W)  */
//#define      BIT(3)  /*(R/W)  */
//#define      BIT(2)  /*(R/W)  */
#define HWPES2_MFHPCE     BIT(1)  /*(R/WC) Master F Hardwired PEC Check Error */
#define HWPES2_MEHPCE     BIT(0)  /*(R/WC) Master E Hardwired PEC Check Error */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Shared FIFO Base Address MSB For Slave A */
#define SFBAMS_A ECReg(EC_Register_Base_Address + 0x1CC0)

/* Shared FIFO Base Address MSB For Slave B */
#define SFBAMS_B ECReg(EC_Register_Base_Address + 0x1CC1)

/* Shared FIFO Base Address MSB For Slave C */
#define SFBAMS_C ECReg(EC_Register_Base_Address + 0x1CC2)

/* Shared FIFO Base Address MSB For Master A */
#define SFBAMM_A ECReg(EC_Register_Base_Address + 0x1CC3)

/* Shared FIFO Base Address MSB For Master  B c D*/
#define SFBAMM_BCD ECReg(EC_Register_Base_Address + 0x1CC4)

/* Override Debug Mode Through SMNus */
#define OVRSMDBG ECReg(EC_Register_Base_Address + 0x1CD2)
//----------------------------------------------------------------------------
#define OVRSMDBG_OVERSMDBG8     BIT(7)  /*(R/W) Override Debug Mode through SMBus Channel 8 */
#define OVRSMDBG_OVERSMDBG7     BIT(6)  /*(R/W) Override Debug Mode through SMBus Channel 7 */
#define OVRSMDBG_OVERSMDBG6     BIT(5)  /*(R/W) Override Debug Mode through SMBus Channel 6 */
#define OVRSMDBG_OVERSMDBG5     BIT(4)  /*(R/W) Override Debug Mode through SMBus Channel 5 */
#define OVRSMDBG_OVERSMDBG4     BIT(3)  /*(R/W) Override Debug Mode through SMBus Channel 4 */
#define OVRSMDBG_OVERSMDBG3     BIT(2)  /*(R/W) Override Debug Mode through SMBus Channel 3 */
#define OVRSMDBG_OVERSMDBG2     BIT(1)  /*(R/W) Override Debug Mode through SMBus Channel 2 */
#define OVRSMDBG_OVERSMDBG1     BIT(0)  /*(R/W) Override Debug Mode through SMBus Channel 1 */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

#endif // } EC_Chip_IT513xx
