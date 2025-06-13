/*
 * TITLE: OEM_MAILBOX.H - OEM_MAILBOX.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_MailBox_H
#define OEM_MailBox_H

/*
 * The BRAM define for 380/381 Mailbox commands
 */

#define MBoxBufferSize          48              /* 48 bytes */

#define MBox_Reserved_05        BRAM[5]
#define MBox_Reserved_06        BRAM[6]
#define MBox_Reserved_07        BRAM[7]
#define MBox_Reserved_08        BRAM[8]
#define MBox_Reserved_09        BRAM[9]
#define MBox_Reserved_10        BRAM[10]
#define MBox_Reserved_11        BRAM[11]
#define MBox_Reserved_12        BRAM[12]
#define MBox_Reserved_13        BRAM[13]
#define MBox_Reserved_14        BRAM[14]
#define MBox_Reserved_15        BRAM[15]
#define MBox_Reserved_16        BRAM[16]
#define MBox_Reserved_17        BRAM[17]
#define MBox_Reserved_18        BRAM[18]
#define MBox_Reserved_19        BRAM[19]
#define MBox_Reserved_20        BRAM[20]
#define MBox_Reserved_21        BRAM[21]
#define MBox_Reserved_22        BRAM[22]
#define MBox_Reserved_23        BRAM[23]
#define MBox_Reserved_24        BRAM[24]
#define MBox_Reserved_25        BRAM[25]
#define MBox_Reserved_26        BRAM[26]
#define MBox_Reserved_27        BRAM[27]
#define MBox_Reserved_28        BRAM[28]
#define MBox_Reserved_29        BRAM[29]
#define MBox_Reserved_30        BRAM[30]
#define MBox_Reserved_31        BRAM[31]
#define MBox_Reserved_32        BRAM[32]
#define MBox_Reserved_33        BRAM[33]
#define MBox_Reserved_34        BRAM[34]
#define MBox_Reserved_35        BRAM[35]
#define MBox_Reserved_36        BRAM[36]
#define MBox_Reserved_37        BRAM[37]
#define MBox_Reserved_38        BRAM[38]
#define MBox_Reserved_39        BRAM[39]
#define MBox_Reserved_40        BRAM[40]
#define MBox_Reserved_41        BRAM[41]
#define MBox_Reserved_42        BRAM[42]
#define MBox_Reserved_43        BRAM[43]
#define MBox_Reserved_44        BRAM[44]
#define MBox_Reserved_45        BRAM[45]
#define MBox_Reserved_46        BRAM[46]
#define MBox_Handshake          BRAM[47]

/*
 * MailBox commands
 */
#define MBox_Cmd                BRAM[0]
#define MBox_Cmd80_RdByte       0x01
#define MBox_Cmd81_WrByte       0x02
#define MBox_Cmd08_GetECChip    0x08
#define MBox_Cmd10_RW_SMBus     0x10
#define MBox_Cmd11_RdBlkData    0x11
#define MBox_Cmd12_WrBlkData    0x12
#define MBox_Cmd20_PCU_Cmd      0x20
#define MBox_Cmd21_ISMBusCmd   0x22

/*
 * Command MBox_Cmd80_RdByte and MBox_Cmd81_WrByte index
 */
#define bMBox_ECRam_HAddr       BRAM[1]
#define bMBox_ECRam_LAddr       BRAM[2]
#define bMBox_ECRam_Data1       BRAM[3]
#define bMBox_ECRam_Data2       BRAM[4]

/*
 * Command MBox_Cmd11_RdBlkData and MBox_Cmd12_WrBlkData index
 */
#define MBox_ECRdWrLen          BRAM[3]
#define MBox_ECRdWr_DATA_Base   0x04
#define MBox_ECRdWrDATA0        BRAM[MBox_ECRdWr_DATA_Base]
#define MBox_ECRdWrDATA1        BRAM[5]
#define MBox_ECRdWrDATA2        BRAM[6]
#define MBox_ECRdWrDATA3        BRAM[7]
#define MBox_ECRdWrDATA4        BRAM[8]
#define MBox_ECRdWrDATA5        BRAM[9]
#define MBox_ECRdWrDATA6        BRAM[10]
#define MBox_ECRdWrDATA7        BRAM[11]
#define MBox_ECRdWrDATA8        BRAM[12]
#define MBox_ECRdWrDATA9        BRAM[13]
#define MBox_ECRdWrDATA10       BRAM[14]
#define MBox_ECRdWrDATA11       BRAM[15]
#define MBox_ECRdWrDATA12       BRAM[16]
#define MBox_ECRdWrDATA13       BRAM[17]
#define MBox_ECRdWrDATA14       BRAM[18]
#define MBox_ECRdWrDATA15       BRAM[19]
#define MBox_ECRdWrDATA16       BRAM[20]
#define MBox_ECRdWrDATA17       BRAM[21]
#define MBox_ECRdWrDATA18       BRAM[22]
#define MBox_ECRdWrDATA19       BRAM[23]
#define MBox_ECRdWrDATA20       BRAM[24]
#define MBox_ECRdWrDATA21       BRAM[25]
#define MBox_ECRdWrDATA22       BRAM[26]
#define MBox_ECRdWrDATA23       BRAM[27]
#define MBox_ECRdWrDATA24       BRAM[28]
#define MBox_ECRdWrDATA25       BRAM[29]
#define MBox_ECRdWrDATA26       BRAM[30]
#define MBox_ECRdWrDATA27       BRAM[31]
#define MBox_ECRdWrDATA28       BRAM[32]
#define MBox_ECRdWrDATA29       BRAM[33]
#define MBox_ECRdWrDATA30       BRAM[34]
#define MBox_ECRdWrDATA31       BRAM[35]
#define MBox_ECRdWrDATA32       BRAM[36]

/*
 * Command MBox_Cmd10_RW_SMBus index
 */
#define MBox_SMB_PRTC           BRAM[1]
#define MBox_SMB_PRTC_SendByte      0x04
#define MBox_SMB_PRTC_ReceiveByte   0x05
#define MBox_SMB_PRTC_WriteByte     0x06
#define MBox_SMB_PRTC_ReadByte      0x07
#define MBox_SMB_PRTC_WriteWord     0x08
#define MBox_SMB_PRTC_ReadWord      0x09
#define MBox_SMB_PRTC_WriteBlock    0x0A    // ENE-HomeIC 0x03
#define MBox_SMB_PRTC_ReadBlock     0x0B    // ENE-HomeIC 0x8?(? BYTE COUNT)
#define MBox_I2C_PRTC_UserDefine    0x0C

#define MBox_SMB_STS            BRAM[2]
#define MBox_SMB_STS_OK         0xFA
#define MBox_SMB_STS_Fail       0xFC

#define MBox_SMB_ADDR           BRAM[3]
#define MBox_SMB_CMD            BRAM[4]
#define MBox_SMB_BCNT           BRAM[5]
#define MBox_SMB_Channel        BRAM[6]

#define MBox_I2C_WR_HLEN        BRAM[7]
#define MBox_I2C_WR_LLEN        BRAM[8]
#define MBox_I2C_RD_HLEN        BRAM[9]
#define MBox_I2C_RD_LLEN        BRAM[10]

#define MBox_I2C_WR_HADR       	BRAM[11]
#define MBox_I2C_WR_LADR       	BRAM[12]
#define MBox_I2C_RD_HADR       	BRAM[13]
#define MBox_I2C_RD_LADR       	BRAM[14]

#define MBox_SMB_DATA_BaseAddr  0x07
#define MBox_SMB_DATA0          BRAM[MBox_SMB_DATA_BaseAddr+0]
#define MBox_SMB_DATA1          BRAM[MBox_SMB_DATA_BaseAddr+1]
#define MBox_SMB_DATA2          BRAM[MBox_SMB_DATA_BaseAddr+2]
#define MBox_SMB_DATA3          BRAM[MBox_SMB_DATA_BaseAddr+3]
#define MBox_SMB_DATA4          BRAM[MBox_SMB_DATA_BaseAddr+4]
#define MBox_SMB_DATA5          BRAM[MBox_SMB_DATA_BaseAddr+5]
#define MBox_SMB_DATA6          BRAM[MBox_SMB_DATA_BaseAddr+6]
#define MBox_SMB_DATA7          BRAM[MBox_SMB_DATA_BaseAddr+7]
#define MBox_SMB_DATA8          BRAM[MBox_SMB_DATA_BaseAddr+8]
#define MBox_SMB_DATA9          BRAM[MBox_SMB_DATA_BaseAddr+9]
#define MBox_SMB_DATA10         BRAM[MBox_SMB_DATA_BaseAddr+10]
#define MBox_SMB_DATA11         BRAM[MBox_SMB_DATA_BaseAddr+11]
#define MBox_SMB_DATA12         BRAM[MBox_SMB_DATA_BaseAddr+12]
#define MBox_SMB_DATA13         BRAM[MBox_SMB_DATA_BaseAddr+13]
#define MBox_SMB_DATA14         BRAM[MBox_SMB_DATA_BaseAddr+14]
#define MBox_SMB_DATA15         BRAM[MBox_SMB_DATA_BaseAddr+15]
#define MBox_SMB_DATA16         BRAM[MBox_SMB_DATA_BaseAddr+16]
#define MBox_SMB_DATA17         BRAM[MBox_SMB_DATA_BaseAddr+17]
#define MBox_SMB_DATA18         BRAM[MBox_SMB_DATA_BaseAddr+18]
#define MBox_SMB_DATA19         BRAM[MBox_SMB_DATA_BaseAddr+19]
#define MBox_SMB_DATA20         BRAM[MBox_SMB_DATA_BaseAddr+20]
#define MBox_SMB_DATA21         BRAM[MBox_SMB_DATA_BaseAddr+21]
#define MBox_SMB_DATA22         BRAM[MBox_SMB_DATA_BaseAddr+22]
#define MBox_SMB_DATA23         BRAM[MBox_SMB_DATA_BaseAddr+23]
#define MBox_SMB_DATA24         BRAM[MBox_SMB_DATA_BaseAddr+24]
#define MBox_SMB_DATA25         BRAM[MBox_SMB_DATA_BaseAddr+25]
#define MBox_SMB_DATA26         BRAM[MBox_SMB_DATA_BaseAddr+26]
#define MBox_SMB_DATA27         BRAM[MBox_SMB_DATA_BaseAddr+27]
#define MBox_SMB_DATA28         BRAM[MBox_SMB_DATA_BaseAddr+28]
#define MBox_SMB_DATA29         BRAM[MBox_SMB_DATA_BaseAddr+29]
#define MBox_SMB_DATA30         BRAM[MBox_SMB_DATA_BaseAddr+30]
#define MBox_SMB_DATA31         BRAM[MBox_SMB_DATA_BaseAddr+31]

/*
 * Command MBox_Cmd08_GetECChip index
 */
#define MBox_EC_Chip_Buffer_0   BRAM[MBox_SMB_DATA_BaseAddr+0]
#define MBox_EC_Chip_Buffer_1   BRAM[MBox_SMB_DATA_BaseAddr+1]

/*
 * Command MBox_Cmd20_PCU_Cmd index
 */
#define MBox_Selector_Cmd       BRAM[1]
#define MBox_S5_Reboot          0x01
#define MBox_S5_Coldboot        0x02

/*
 * Command MBox_Cmd21 ISMBus Command
 */
#define SMB_HomekeyChannel      2
#define ISMB_Base               1
#define ISMB_Protocol           BRAM[ISMB_Base+0]
#define ISMB_STS                BRAM[ISMB_Base+1]
#define ISMB_Address            BRAM[ISMB_Base+2]
#define ISMB_Command            BRAM[ISMB_Base+3]
#define ISMB_length             BRAM[ISMB_Base+4]
#define ISMB_Channel            BRAM[ISMB_Base+5]
#define ISMB_Bufferidx          (ISMB_Base+6)
#define ISMB_Bufferidx_Ret      (ISMB_Base+6)

#define MBOX_WByte      		0x06
#define MBOX_RByte      		0x07
#define MBOX_WWord      		0x08
#define MBOX_RWord      		0x09
#define MBOX_WBlock     		0x0A
#define MBOX_RBlock     		0x0B

extern void HandleMailBox_1ms(void);
extern void ClearMBoxBuffer(void);

#endif
