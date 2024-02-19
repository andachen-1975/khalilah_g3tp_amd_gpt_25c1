/*
 * ****************************************************************************
 * Copyright (c) ITE INC. All rights reserved.
 * core_i2c.h
 * Created on: 2017/5/2
 * ****************************************************************************
 */

#ifndef __CORE_I2C_H__
#define __CORE_I2C_H__

/*
 * ****************************************************************************
 * definition
 * ****************************************************************************
 */
enum _I2C_CHANNEL_ { I2C_A = 0,
		     I2C_B,
		     I2C_C,
		     I2C_D,
			 I2C_E,
			 I2C_F
			  };

/*
 * ****************************************************************************
 * Function prototype
 * ****************************************************************************
 */
extern void i2c_drv_init(BYTE p_channel, BOOL b_400K);
extern BYTE I2C_Read(BYTE p_channel, BYTE p_address, WORD p_length,
		     BYTE *p_data_buffer, BYTE P_first_word_is_read_length);
extern BYTE I2C_Write(BYTE p_channel, BYTE p_address, BYTE p_length,
		      BYTE *p_data_buffer);
extern BYTE I2C_Write_to_Read(BYTE p_channel, BYTE p_address, BYTE p_wlength,
			      BYTE *p_wdata_buffer, WORD p_rlength,
			      BYTE *p_rdata_buffer,
			      BYTE P_first_word_is_read_length);
extern BYTE i2c_read_fifo_mode(BYTE p_channel, BYTE p_address, BYTE p_length,
			       BYTE *p_data_buffer);
extern BYTE i2c_read_fifo_mode_channel_a(BYTE p_address, BYTE p_length,
					 BYTE *p_data_buffer);
extern BYTE i2c_read_fifo_mode_channel_b(BYTE p_address, BYTE p_length,
					 BYTE *p_data_buffer);
extern BYTE i2c_read_fifo_mode_channel_d(BYTE p_address, BYTE p_length,
					 BYTE *p_data_buffer);
// Hank 20170515 +
extern BYTE I2C_FIFO_Write(BYTE Channel, BYTE SlaveAddr, BYTE *Var, BYTE Bcnt);
extern BYTE I2C_FIFO_Read(BYTE Channel, BYTE SlaveAddr, BYTE *Var, BYTE Bcnt);
extern BYTE I2C_FIFO_WtoR(BYTE Channel, BYTE SlaveAddr, BYTE *Wdata, BYTE WdCnt,
			  BYTE *Rdata, BYTE RdCnt);

#endif /* __CORE_I2C_H__ */
