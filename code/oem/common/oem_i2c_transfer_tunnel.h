/*
 * TITLE: OEM_I2C_TRANSFER_TUNNEL.H - OEM_I2C_TRANSFER_TUNNEL.C Function prototype include definition
 *
 * Copyright (c) 2023 , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

#ifndef OEM_I2C_TRANSFER_TUNNEL_H
#define OEM_I2C_TRANSFER_TUNNEL_H

extern void handle_i2c_tunnel(void);


#if (TYPEC_PD_SUPPORT)
	extern void pd_fw_update_start_stop(UINT8 bFSM);
	extern void PDFWupdateReset(void);
	extern void pd_dump_tool_start_stop(UINT8 bFSM);
#endif

#endif  /* OEM_I2C_TRANSFER_TUNNEL_H */
