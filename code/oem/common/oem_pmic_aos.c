/*
 * TITLE: OEM_PMIC_UPDATE.C - charger ic control routine
 *
 * Copyright (c) 2023- , Quanta Computer Inc. All Rights Reserved.
 *
 * You may not reproduce, distribute, publish, display, perform, modify, adapt,
 * transmit, broadcast, present, recite, release, license or otherwise exploit
 * any part of this publication in any form, by any means, without the prior
 * written permission of Quanta Computer Inc.
 */

/* Include all header file */
#include "..\include.h"
#include "oem_include.h"
#if (PMIC_FW_UPDATE_AOS)
const AOSVcore_update AOZ71137_Default_Table[] =
{
	/*AOZ71149QI_A3_211_04_0_0_11172025_SI_Quanta HP OP3 H404 20W 2+1+1+1_05h.csv - 2025/11/21 */
	//		reg    	Data
	{	0x10	,	0xC3	},
	{	0x11	,	0x05	},
	{	0x12	,	0x04	},
	{	0x13	,	0x00	},
	{	0x14	,	0x30	},
	{	0x15	,	0x31	},
	{	0x16	,	0x32	},
	{	0x17	,	0x33	},
	{	0x18	,	0xE8	},
	{	0x19	,	0x31	},
	{	0x1A	,	0xC0	},
	{	0x1B	,	0x0D	},
	{	0x1C	,	0x7F	},
	{	0x1D	,	0x64	},
	{	0x1E	,	0x64	},
	{	0x1F	,	0x0A	},
	{	0x20	,	0x00	},
	{	0x21	,	0x21	},
	{	0x22	,	0x50	},
	{	0x23	,	0xFF	},
	{	0x24	,	0xF9	},
	{	0x25	,	0x43	},
	{	0x26	,	0x2D	},
	{	0x27	,	0x41	},
	{	0x28	,	0x00	},
	{	0x29	,	0x9C	},
	{	0x2A	,	0x92	},
	{	0x2B	,	0x12	},
	{	0x2C	,	0xCF	},
	{	0x2D	,	0xEB	},
	{	0x2E	,	0x4F	},
	{	0x2F	,	0x11	},
	{	0x30	,	0x24	},
	{	0x31	,	0xC3	},
	{	0x32	,	0x43	},
	{	0x33	,	0x59	},
	{	0x34	,	0x93	},
	{	0x35	,	0x6F	},
	{	0x36	,	0xF5	},
	{	0x37	,	0x0F	},
	{	0x38	,	0x88	},
	{	0x39	,	0xE5	},
	{	0x3A	,	0x80	},
	{	0x3B	,	0xAA	},
	{	0x3C	,	0x93	},
	{	0x3D	,	0x21	},
	{	0x3E	,	0xBA	},
	{	0x3F	,	0xF0	},
	{	0x40	,	0xC3	},
	{	0x41	,	0xAC	},
	{	0x42	,	0x29	},
	{	0x43	,	0xC5	},
	{	0x44	,	0x80	},
	{	0x45	,	0x6A	},
	{	0x46	,	0x00	},
	{	0x47	,	0x00	},
	{	0x48	,	0x03	},
	{	0x49	,	0x8C	},
	{	0x4A	,	0x85	},
	{	0x4B	,	0x30	},
	{	0x4C	,	0x21	},
	{	0x4D	,	0x14	},
	{	0x4E	,	0x77	},
	{	0x4F	,	0x00	},
	{	0x50	,	0x00	},
	{	0x51	,	0x51	},
	{	0x52	,	0x0E	},
	{	0x53	,	0x00	},
	{	0x54	,	0x00	},
	{	0x55	,	0x00	},
	{	0x56	,	0xFF	},
	{	0x57	,	0xFF	},
	{	0x58	,	0x00	},
	{	0x59	,	0x00	},
	{	0x5A	,	0x00	},
	{	0x5B	,	0x00	},
	{	0x5C	,	0x08	},
	{	0x5D	,	0x00	},
	{	0x5E	,	0x00	},
	{	0x5F	,	0x20	},
	{	0x60	,	0x00	},
	{	0x61	,	0x00	},
	{	0x62	,	0x38	},
	{	0x63	,	0xFF	},
	{	0x64	,	0xB9	},
	{	0x65	,	0x52	},
	{	0x66	,	0x50	},
	{	0x67	,	0x86	},
	{	0x68	,	0x00	},
	{	0x69	,	0xD5	},
	{	0x6A	,	0x3B	},
	{	0x6B	,	0x24	},
	{	0x6C	,	0x34	},
	{	0x6D	,	0xF6	},
	{	0x6E	,	0x0F	},
	{	0x6F	,	0x83	},
	{	0x70	,	0x2C	},
	{	0x71	,	0xD3	},
	{	0x72	,	0xC3	},
	{	0x73	,	0x6A	},
	{	0x74	,	0xFF	},
	{	0x75	,	0x6F	},
	{	0x76	,	0xF7	},
	{	0x77	,	0x84	},
	{	0x78	,	0xAC	},
	{	0x79	,	0xF0	},
	{	0x7A	,	0x00	},
	{	0x7B	,	0xCA	},
	{	0x7C	,	0xC1	},
	{	0x7D	,	0x00	},
	{	0x7E	,	0xBA	},
	{	0x7F	,	0xF0	},
	{	0x80	,	0x94	},
	{	0x81	,	0x10	},
	{	0x82	,	0x03	},
	{	0x83	,	0xC4	},
	{	0x84	,	0x00	},
	{	0x85	,	0x0A	},
	{	0x86	,	0x00	},
	{	0x87	,	0x00	},
	{	0x88	,	0x03	},
	{	0x89	,	0x80	},
	{	0x8A	,	0x80	},
	{	0x8B	,	0x3F	},
	{	0x8C	,	0xF0	},
	{	0x8D	,	0x06	},
	{	0x8E	,	0x48	},
	{	0x8F	,	0x00	},
	{	0x90	,	0x00	},
	{	0x91	,	0x37	},
	{	0x92	,	0x38	},
	{	0x93	,	0xFF	},
	{	0x94	,	0xF9	},
	{	0x95	,	0x73	},
	{	0x96	,	0x58	},
	{	0x97	,	0x56	},
	{	0x98	,	0x00	},
	{	0x99	,	0x80	},
	{	0x9A	,	0xE7	},
	{	0x9B	,	0xA4	},
	{	0x9C	,	0xD2	},
	{	0x9D	,	0xEC	},
	{	0x9E	,	0x2F	},
	{	0x9F	,	0x25	},
	{	0xA0	,	0x1C	},
	{	0xA1	,	0xD4	},
	{	0xA2	,	0xC1	},
	{	0xA3	,	0x35	},
	{	0xA4	,	0xFC	},
	{	0xA5	,	0xB7	},
	{	0xA6	,	0xF2	},
	{	0xA7	,	0x85	},
	{	0xA8	,	0x69	},
	{	0xA9	,	0xE0	},
	{	0xAA	,	0x00	},
	{	0xAB	,	0xAA	},
	{	0xAC	,	0xC1	},
	{	0xAD	,	0x20	},
	{	0xAE	,	0xBA	},
	{	0xAF	,	0xF0	},
	{	0xB0	,	0xE6	},
	{	0xB1	,	0x10	},
	{	0xB2	,	0x27	},
	{	0xB3	,	0xC4	},
	{	0xB4	,	0x00	},
	{	0xB5	,	0x02	},
	{	0xB6	,	0x00	},
	{	0xB7	,	0x00	},
	{	0xB8	,	0x04	},
	{	0xB9	,	0x0C	},
	{	0xBA	,	0x80	},
	{	0xBB	,	0x5F	},
	{	0xBC	,	0x00	},
	{	0xBD	,	0x00	},
	{	0xBE	,	0x46	},
	{	0xBF	,	0x00	},
	{	0xC0	,	0x00	},
	{	0xC1	,	0x3A	},
	{	0xC2	,	0x1E	},
	{	0xC3	,	0xFF	},
	{	0xC4	,	0xF9	},
	{	0xC5	,	0x70	},
	{	0xC6	,	0x33	},
	{	0xC7	,	0x5C	},
	{	0xC8	,	0x00	},
	{	0xC9	,	0x00	},
	{	0xCA	,	0xE2	},
	{	0xCB	,	0x25	},
	{	0xCC	,	0x2D	},
	{	0xCD	,	0x8B	},
	{	0xCE	,	0x3E	},
	{	0xCF	,	0x31	},
	{	0xD0	,	0x25	},
	{	0xD1	,	0xD3	},
	{	0xD2	,	0xCE	},
	{	0xD3	,	0x13	},
	{	0xD4	,	0x48	},
	{	0xD5	,	0xB7	},
	{	0xD6	,	0xB5	},
	{	0xD7	,	0x96	},
	{	0xD8	,	0xE9	},
	{	0xD9	,	0xE0	},
	{	0xDA	,	0x10	},
	{	0xDB	,	0xCA	},
	{	0xDC	,	0xD1	},
	{	0xDD	,	0x20	},
	{	0xDE	,	0xBA	},
	{	0xDF	,	0xF0	},
	{	0xE0	,	0x60	},
	{	0xE1	,	0x28	},
	{	0xE2	,	0x0B	},
	{	0xE3	,	0xC4	},
	{	0xE4	,	0x00	},
	{	0xE5	,	0xF2	},
	{	0xE6	,	0x5A	},
	{	0xE7	,	0xA0	},
	{	0xE8	,	0x03	},
	{	0xE9	,	0x0F	},
	{	0xEA	,	0x80	},
	{	0xEB	,	0x20	},
	{	0xEC	,	0xF0	},
	{	0xED	,	0x00	},
	{	0xEE	,	0x40	},
	{	0xEF	,	0x00	},


};

const AOSVcore_update AOZ71137_WCL_Table[] =
{
	//		reg    	Data
	/*AOZ71149QI_A3_291_03_0_0_01152026_Quanta HP OB3 WCL15W 1+1+1+1_17h.csv*/
	{	0x10	,	0xC3	},
	{	0x11	,	0x17	},
	{	0x12	,	0x03	},
	{	0x13	,	0x00	},
	{	0x14	,	0x30	},
	{	0x15	,	0x31	},
	{	0x16	,	0x32	},
	{	0x17	,	0x33	},
	{	0x18	,	0xE8	},
	{	0x19	,	0x31	},
	{	0x1A	,	0xC0	},
	{	0x1B	,	0x0D	},
	{	0x1C	,	0x7F	},
	{	0x1D	,	0x64	},
	{	0x1E	,	0x64	},
	{	0x1F	,	0x0A	},
	{	0x20	,	0x00	},
	{	0x21	,	0x34	},
	{	0x22	,	0x32	},
	{	0x23	,	0xFF	},
	{	0x24	,	0xF9	},
	{	0x25	,	0x43	},
	{	0x26	,	0x62	},
	{	0x27	,	0x93	},
	{	0x28	,	0x01	},
	{	0x29	,	0xCC	},
	{	0x2A	,	0xD2	},
	{	0x2B	,	0x03	},
	{	0x2C	,	0xCB	},
	{	0x2D	,	0x72	},
	{	0x2E	,	0x0C	},
	{	0x2F	,	0x03	},
	{	0x30	,	0x1C	},
	{	0x31	,	0xC4	},
	{	0x32	,	0x4C	},
	{	0x33	,	0x43	},
	{	0x34	,	0x93	},
	{	0x35	,	0xF7	},
	{	0x36	,	0xF5	},
	{	0x37	,	0x0F	},
	{	0x38	,	0x88	},
	{	0x39	,	0xE8	},
	{	0x3A	,	0x00	},
	{	0x3B	,	0xAA	},
	{	0x3C	,	0x92	},
	{	0x3D	,	0x21	},
	{	0x3E	,	0xBA	},
	{	0x3F	,	0xF0	},
	{	0x40	,	0x93	},
	{	0x41	,	0xAC	},
	{	0x42	,	0x29	},
	{	0x43	,	0xC5	},
	{	0x44	,	0x80	},
	{	0x45	,	0x8A	},
	{	0x46	,	0x33	},
	{	0x47	,	0x85	},
	{	0x48	,	0x04	},
	{	0x49	,	0x83	},
	{	0x4A	,	0x80	},
	{	0x4B	,	0x38	},
	{	0x4C	,	0x22	},
	{	0x4D	,	0x09	},
	{	0x4E	,	0xAA	},
	{	0x4F	,	0x00	},
	{	0x50	,	0x00	},
	{	0x51	,	0x4C	},
	{	0x52	,	0x0E	},
	{	0x53	,	0x00	},
	{	0x54	,	0x00	},
	{	0x55	,	0x00	},
	{	0x56	,	0xFF	},
	{	0x57	,	0xFF	},
	{	0x58	,	0x00	},
	{	0x59	,	0x00	},
	{	0x5A	,	0x00	},
	{	0x5B	,	0x00	},
	{	0x5C	,	0x08	},
	{	0x5D	,	0x00	},
	{	0x5E	,	0x00	},
	{	0x5F	,	0x20	},
	{	0x60	,	0x00	},
	{	0x61	,	0x00	},
	{	0x62	,	0x24	},
	{	0x63	,	0xFF	},
	{	0x64	,	0xB9	},
	{	0x65	,	0x52	},
	{	0x66	,	0x1E	},
	{	0x67	,	0xCE	},
	{	0x68	,	0x0F	},
	{	0x69	,	0xCE	},
	{	0x6A	,	0x3B	},
	{	0x6B	,	0x24	},
	{	0x6C	,	0xB4	},
	{	0x6D	,	0xEF	},
	{	0x6E	,	0x8F	},
	{	0x6F	,	0x21	},
	{	0x70	,	0x2C	},
	{	0x71	,	0xD4	},
	{	0x72	,	0xC3	},
	{	0x73	,	0x7A	},
	{	0x74	,	0xFF	},
	{	0x75	,	0x6F	},
	{	0x76	,	0xF7	},
	{	0x77	,	0x84	},
	{	0x78	,	0xAC	},
	{	0x79	,	0xF0	},
	{	0x7A	,	0x00	},
	{	0x7B	,	0xCA	},
	{	0x7C	,	0xC2	},
	{	0x7D	,	0x01	},
	{	0x7E	,	0xBA	},
	{	0x7F	,	0xF0	},
	{	0x80	,	0x94	},
	{	0x81	,	0x10	},
	{	0x82	,	0x03	},
	{	0x83	,	0xC4	},
	{	0x84	,	0x00	},
	{	0x85	,	0x0A	},
	{	0x86	,	0x00	},
	{	0x87	,	0x00	},
	{	0x88	,	0x04	},
	{	0x89	,	0x80	},
	{	0x8A	,	0x80	},
	{	0x8B	,	0x3E	},
	{	0x8C	,	0x00	},
	{	0x8D	,	0x02	},
	{	0x8E	,	0x4C	},
	{	0x8F	,	0x00	},
	{	0x90	,	0x00	},
	{	0x91	,	0x4B	},
	{	0x92	,	0x23	},
	{	0x93	,	0xFF	},
	{	0x94	,	0xF9	},
	{	0x95	,	0x73	},
	{	0x96	,	0x47	},
	{	0x97	,	0x48	},
	{	0x98	,	0x00	},
	{	0x99	,	0x00	},
	{	0x9A	,	0xD4	},
	{	0x9B	,	0x24	},
	{	0x9C	,	0x92	},
	{	0x9D	,	0xED	},
	{	0x9E	,	0xEF	},
	{	0x9F	,	0x11	},
	{	0xA0	,	0x1C	},
	{	0xA1	,	0x54	},
	{	0xA2	,	0xC1	},
	{	0xA3	,	0x28	},
	{	0xA4	,	0xFF	},
	{	0xA5	,	0xB7	},
	{	0xA6	,	0xF2	},
	{	0xA7	,	0x85	},
	{	0xA8	,	0x69	},
	{	0xA9	,	0xE0	},
	{	0xAA	,	0x00	},
	{	0xAB	,	0xAA	},
	{	0xAC	,	0xC2	},
	{	0xAD	,	0x21	},
	{	0xAE	,	0xBA	},
	{	0xAF	,	0xF0	},
	{	0xB0	,	0xA6	},
	{	0xB1	,	0x10	},
	{	0xB2	,	0x27	},
	{	0xB3	,	0xC4	},
	{	0xB4	,	0x00	},
	{	0xB5	,	0x02	},
	{	0xB6	,	0x00	},
	{	0xB7	,	0x00	},
	{	0xB8	,	0x04	},
	{	0xB9	,	0x0C	},
	{	0xBA	,	0x80	},
	{	0xBB	,	0x5E	},
	{	0xBC	,	0x00	},
	{	0xBD	,	0x00	},
	{	0xBE	,	0x40	},
	{	0xBF	,	0x00	},
	{	0xC0	,	0x00	},
	{	0xC1	,	0x4B	},
	{	0xC2	,	0x1C	},
	{	0xC3	,	0xFF	},
	{	0xC4	,	0xF9	},
	{	0xC5	,	0x70	},
	{	0xC6	,	0x46	},
	{	0xC7	,	0x74	},
	{	0xC8	,	0x00	},
	{	0xC9	,	0x00	},
	{	0xCA	,	0xE2	},
	{	0xCB	,	0x55	},
	{	0xCC	,	0xCD	},
	{	0xCD	,	0x8B	},
	{	0xCE	,	0x7C	},
	{	0xCF	,	0x44	},
	{	0xD0	,	0x25	},
	{	0xD1	,	0xD3	},
	{	0xD2	,	0xCE	},
	{	0xD3	,	0x23	},
	{	0xD4	,	0x4B	},
	{	0xD5	,	0xB7	},
	{	0xD6	,	0xB5	},
	{	0xD7	,	0x96	},
	{	0xD8	,	0xE9	},
	{	0xD9	,	0xE0	},
	{	0xDA	,	0x10	},
	{	0xDB	,	0xCA	},
	{	0xDC	,	0xD2	},
	{	0xDD	,	0x20	},
	{	0xDE	,	0xBA	},
	{	0xDF	,	0xF0	},
	{	0xE0	,	0x60	},
	{	0xE1	,	0x28	},
	{	0xE2	,	0x0B	},
	{	0xE3	,	0xC4	},
	{	0xE4	,	0x00	},
	{	0xE5	,	0xF2	},
	{	0xE6	,	0x5A	},
	{	0xE7	,	0xA0	},
	{	0xE8	,	0x03	},
	{	0xE9	,	0x0F	},
	{	0xEA	,	0x80	},
	{	0xEB	,	0x22	},
	{	0xEC	,	0x00	},
	{	0xED	,	0x00	},
	{	0xEE	,	0x40	},
	{	0xEF	,	0x00	},



};


const UINT8 *AOSVcore_All_Table[] =
{
	(UINT8 *) AOZ71137_Default_Table,			// 0
	(UINT8 *) AOZ71137_WCL_Table,			// 1
};
const UINT16 AOSVcore_All_Table_Size[] =
{
	sizeof(AOZ71137_Default_Table)/sizeof(AOSVcore_update),				// 0
	sizeof(AOZ71137_WCL_Table)/sizeof(AOSVcore_update),			// 1
};

void AOSVcore_Power_On(void)
{
	SET_MASK(u8RTM_EVENT, stop_smbus);	/* Avoid SMbus cmd overlap */
	GPU_FW_ON();
}

void AOSVcore_Power_Off(void)
{
	GPU_FW_OFF();
	CLEAR_MASK(u8RTM_EVENT, stop_smbus);
}


/*
return 1 : get table index success
return 0 : get table index fail , not support
*/
UINT8 Get_AOSVcore_Table_Index(void)
{
	UINT8 index;

	switch (u8Board_Id)
	{
	case PTL_H_15W_TI_UMA:
	case PTL_H_15W_RTK_UMA:
	case PTL_H_45W_TI_UMA:
	case PTL_H_45W_RTK_UMA:
		index = 0;
		break;

	case WCL_U_15W_TI_UMA:
	case WCL_U_15W_RTK_UMA:
	case WCL_U_45W_TI_UMA:
	case WCL_U_45W_RTK_UMA:
		index = 1;
		break;

	default:
		index = 0xFF;	/* No support */
		break;
	}

	if ((u8AOS_CPU_Force_Index & 0xA0) == 0xA0)
	{
		index = (u8AOS_CPU_Force_Index & 0x0F);
	}

	return index;
}

UINT8 Get_AOSVcore_Table_Info(UINT8 *buf)
{
	UINT8 i = 0;
	UINT8 count = 0;
	UINT8 u8Table_Size, u8Table_Index;
	u8Table_Index = Get_AOSVcore_Table_Index();
	AOSVcore_update *Update_Table;
	Update_Table = (AOSVcore_update *)AOSVcore_All_Table[u8Table_Index];
	u8Table_Size = AOSVcore_All_Table_Size[u8Table_Index];

	for (i = 0 ; i < u8Table_Size ; i++)
	{
		if (Update_Table[i].reg == 0x11)
		{
			buf[0] = Update_Table[i].val;
			count++;
		}
		else if (Update_Table[i].reg == 0x12)
		{
			buf[1] = Update_Table[i].val;
			count++;
		}
	}

	if (count == 2)
	{
		return 1;
	}

	return 0;
}


UINT8 AOSVcore_Write(void)
{
	UINT8 i = 0;
	UINT8 reg = 0;
	UINT8 buf = 0;
	UINT8 u8Table_Size, u8Table_Index;
	u8Table_Index = Get_AOSVcore_Table_Index();
	AOSVcore_update *Update_Table;
	Update_Table = (AOSVcore_update *)AOSVcore_All_Table[u8Table_Index];
	u8Table_Size = AOSVcore_All_Table_Size[u8Table_Index];

	for (i = 0 ; i < u8Table_Size ; i++)
	{
		reg = Update_Table[i].reg;
		buf = Update_Table[i].val;

		if (!bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_SMBusAddr, reg, &buf, 0))
		{
			return 0;
		}
	}

	return 1;
}

UINT8 AOSVcore_Read_Verify(void)
{
	UINT8 i = 0;
	UINT8 reg = 0;
	UINT8 buf[2];
	UINT8 u8Table_Size, u8Table_Index;
	u8Table_Index = Get_AOSVcore_Table_Index();
	AOSVcore_update *Update_Table;
	Update_Table = (AOSVcore_update *)AOSVcore_All_Table[u8Table_Index];
	u8Table_Size = AOSVcore_All_Table_Size[u8Table_Index];

	for (i = 0 ; i < u8Table_Size ; i++)
	{
		reg = Update_Table[i].reg;
		buf[0] = Update_Table[i].val;
		buf[1] = 0xFF;

		if (!bRWSMBus(AOSVcore_SMBusCh, SMbusRB, AOSVcore_SMBusAddr, reg, &buf[1], 0))
		{
			return 0;
		}
		else
		{
			if (reg == 0x11)
			{
				u8AOSVcore_Config_ID_ReadBack = buf[1];
			}
			else if (reg == 0x12)
			{
				u8AOSVcore_Revision_ID_ReadBack = buf[1];
			}
		}

		if (buf[0] != buf[1])
		{
			return 0xEE;
		}
	}

	return 1;
}

UINT8 AOSVcore_Switch_Page(UINT8 PageNo)
{
	I2C_WR_BUFFER[0] = PageNo;

	if (bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_SMBusAddr, 0x00, I2C_WR_BUFFER, 0))
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

UINT8 AOSVcore_Clear_Fault(void)
{
	I2C_WR_BUFFER[0] = 0;

	if (bRWSMBus(AOSVcore_SMBusCh, SMbusSBC, AOSVcore_SMBusAddr, 0x04, I2C_WR_BUFFER, 0))
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

void AOSVcore_Update_Process(void)
{
	UINT16 u16MEM_CRC_Sts = 0;
	UINT8 u8Result, buf[2];
	UINT8 u8Force_Update = FALSE;

	//do
	//{
	//#if (ECRealTimeExternalWDT)
	//		ResetExternalWDT();
	//#endif
	if (Get_AOSVcore_Table_Index() == 0xFF)
	{
		u8AOS_CPU_Fail_Status = Err_AOS_No_Table_To_Update;
		return;
	}

	if (!Get_AOSVcore_Table_Info(&buf[0]))
	{
		u8AOS_CPU_Fail_Status = Err_AOS_No_Found_Table_Index;
		return;
	}

	u8AOSVcore_Config_ID_TBL = buf[0];			/* 0x11 */
	u8AOSVcore_Revision_ID_TBL = buf[1];		/* 0x12 */
	u8AOS_CPU_Update_Step = AOS_Get_Vendor_ID;
	u8AOSVcore_CRC_Cnt = 0;
	u8AOSVcore_Rewrit_Cnt = 0;

	if (IS_MASK_SET(u8AOS_CPU_MSIC, AOS_CPU_Force_Update))
	{
		CLEAR_MASK(u8AOS_CPU_MSIC, AOS_CPU_Force_Update);
		u8Force_Update = TRUE;
	}

	while (u8AOS_CPU_Update_Step != AOS_Update_Done)
	{
		switch (u8AOS_CPU_Update_Step)
		{
		case AOS_Get_Vendor_ID:
			/*****************************************************************************************
			Power up to VCC=5V with EN=0V and EN_SMB tied to VCC or driven by GPIO to high
			*****************************************************************************************/
			AOSVcore_Power_On();
			/*****************************************************************************************
			Wait for 1ms
			*****************************************************************************************/
			Delay1MS(3);
			/*****************************************************************************************
			Read Vendor_ID: Read slave addr 0x31, register 0x99
			Vendor ID not match => abort
			SMBus fail			=> abort
			*****************************************************************************************/
			u8Result = FALSE;

			/* Switch to page 0 */
			if (AOSVcore_Switch_Page(0))
			{
				if (bRSMBusBlock(AOSVcore_SMBusCh, SMbusRBK, AOSVcore_SMBusAddr, 0x99, I2C_RD_BUFFER, 0))
				{
					u8Result = TRUE;
					u8AOSVcore_Vendor_ID_CHIP = I2C_RD_BUFFER[0];
				}
			}

			if (u8Result == FALSE)
			{
				u8AOS_CPU_Fail_Status = Err_AOS_SMBUS_Fail_0;
				u8AOS_CPU_Update_Step = AOS_Update_Done;
			}
			else
			{
				/* Check Vendor ID is match 0x2D? */
				if (u8AOSVcore_Vendor_ID_CHIP != 0x2D)
				{
					u8AOS_CPU_Fail_Status = Err_AOS_VendorID_Not_Match;
					u8AOS_CPU_Update_Step = AOS_Update_Done;
				}
				else
				{
					u8AOS_CPU_Update_Step = AOS_Enter_Access_Mode;
				}
			}

			break;

		case AOS_Enter_Access_Mode:
			/*****************************************************************************************
			Enter Access Mode: Write slave addr 0x31, write 0x91 to register 0xF4 then write 0x05 to register 0xF4.
			SMBus fail			=> abort
			*****************************************************************************************/
			u8Result = FALSE;
			I2C_WR_BUFFER[0] = 0x91;

			if (bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_SMBusAddr, 0xF4, I2C_WR_BUFFER, 0))
			{
				I2C_WR_BUFFER[0] = 0x05;

				if (bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_SMBusAddr, 0xF4, I2C_WR_BUFFER, 0))
				{
					u8Result = TRUE;
				}
			}

			if (u8Result == FALSE)
			{
				u8AOS_CPU_Fail_Status = Err_AOS_SMBUS_Fail_1;
				u8AOS_CPU_Update_Step = AOS_Update_Done;
			}
			else
			{
				u8AOS_CPU_Update_Step = AOS_Check_Fused;
			}

			break;

		case AOS_Check_Fused:
			/*****************************************************************************************
			Enter Access Mode: read slave addr 0x05, register 0xE2.
			SMBus fail			=> abort
			*****************************************************************************************/
			u8Result = FALSE;

			if (bRWSMBus(AOSVcore_SMBusCh, SMbusRB, AOSVcore_Fuse_Addr, 0xE2, I2C_RD_BUFFER, 0))
			{
				u8Result = TRUE;
			}

			if (u8Result == FALSE)
			{
				u8AOS_CPU_Fail_Status = Err_AOS_SMBUS_Fail_2;
				u8AOS_CPU_Update_Step = AOS_Update_Done;
			}
			else
			{
				if ((I2C_RD_BUFFER[0] == 0xF0))
				{
					u8AOS_CPU_Update_Step = AOS_Exit_Access_Mode;
				}
				else
				{
					u8AOS_CPU_Update_Step = AOS_Write_Correct_Value;
				}
			}

			break;

		case AOS_Write_Correct_Value:
			/*****************************************************************************************
			AOS_Write_Correct_Value: Write slave addr 0x05, write 0xF0 to register 0xE2 then write 0x01 to register 0xC0.
			SMBus fail			=> abort
			*****************************************************************************************/
			u8Result = FALSE;
			I2C_WR_BUFFER[0] = 0xF0;

			if (bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_Fuse_Addr, 0xE2, I2C_WR_BUFFER, 0))
			{
				I2C_WR_BUFFER[0] = 0x01;

				if (bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_Fuse_Addr, 0xC0, I2C_WR_BUFFER, 0))
				{
					u8Result = TRUE;
				}
			}

			if (u8Result == FALSE)
			{
				u8AOS_CPU_Fail_Status = Err_AOS_SMBUS_Fail_3;
				u8AOS_CPU_Update_Step = AOS_Update_Done;
			}
			else
			{
				u8AOS_CPU_Update_Step = AOS_Check_Trim_Finish;
			}

			break;

		case AOS_Check_Trim_Finish:
			/*****************************************************************************************
			AOS_Check_Trim_Finish: Check slave addr 0x05, register 0xC8 bit6.
			SMBus fail			=> abort
			*****************************************************************************************/
			u8Result = FALSE;
			Delay1MS(80);

			if (bRWSMBus(AOSVcore_SMBusCh, SMbusRB, AOSVcore_Fuse_Addr, 0xC8, I2C_RD_BUFFER, 0))
			{
				u8Result = TRUE;
			}

			if (u8Result == FALSE)
			{
				u8AOS_CPU_Fail_Status = Err_AOS_SMBUS_Fail_4;
				u8AOS_CPU_Update_Step = AOS_Update_Done;
			}
			else
			{
				if (IS_MASK_SET(I2C_RD_BUFFER[0],BIT6))
				{
					u8AOS_CPU_Update_Step = AOS_Write_Recall_Verify;
				}
				else
				{
					u8AOS_CPU_Fail_Status = Err_AOS_IC_Fuse_Failure;
					u8AOS_CPU_Update_Step = AOS_Update_Done;
				}
			}

			break;

		case AOS_Write_Recall_Verify:
			/*****************************************************************************************
			AOS_Check_Trim_Finish: Write slave addr 0x05, Write 0x00 to register 0xE2
			Recall: Write slave addr 0x05, Write 0x02 to register 0xC0
			Verify:	Read slave addr 0x05,read 0xE2 == 0xF0?
			SMBus fail			=> abort
			*****************************************************************************************/
			u8Result = FALSE;
			I2C_WR_BUFFER[0] = 0x00;

			if (bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_Fuse_Addr, 0xE2, I2C_WR_BUFFER, 0))
			{
				I2C_WR_BUFFER[0] = 0x02;

				if (bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_Fuse_Addr, 0xC0, I2C_WR_BUFFER, 0))
				{
					Delay1MS(15);

					if (bRWSMBus(AOSVcore_SMBusCh, SMbusRB, AOSVcore_Fuse_Addr, 0xE2, I2C_RD_BUFFER, 0))
					{
						u8Result = TRUE;
					}
				}
			}

			if (u8Result == FALSE)
			{
				u8AOS_CPU_Fail_Status = Err_AOS_SMBUS_Fail_5;
				u8AOS_CPU_Update_Step = AOS_Update_Done;
			}
			else
			{
				if (I2C_RD_BUFFER[0] == 0xF0)
				{
					u8AOS_CPU_Update_Step = AOS_Exit_Access_Mode;
				}
				else
				{
					u8AOS_CPU_Fail_Status = Err_AOS_Access_Mode_Error;
					u8AOS_CPU_Update_Step = AOS_Update_Done;
				}
			}

			break;

		case AOS_Exit_Access_Mode:
			/*****************************************************************************************
			AOS_Exit_Access_Mode: Write slave addr 0x32, Write 0x80 to register 0xF4
			SMBus fail			=> abort
			*****************************************************************************************/
			u8Result = FALSE;
			I2C_WR_BUFFER[0] = 0x91;

			if (bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_SMBusAddr, 0xF4, I2C_WR_BUFFER, 0))
			{
				u8Result = TRUE;
			}

			if (u8Result == FALSE)
			{
				u8AOS_CPU_Fail_Status = Err_AOS_SMBUS_Fail_6;
				u8AOS_CPU_Update_Step = AOS_Update_Done;
			}
			else
			{
				u8AOS_CPU_Update_Step = AOS_Get_Product_ID;
			}

			break;

		case AOS_Get_Product_ID:
			/*****************************************************************************************
			Read Product_ID: Read slave addr 0x31, register 0x9A
			Vendor ID not match => abort
			SMBus fail			=> abort
			*****************************************************************************************/
			u8Result = FALSE;

			if (bRSMBusBlock(AOSVcore_SMBusCh, SMbusRBK, AOSVcore_SMBusAddr, 0x9A, I2C_RD_BUFFER, 0))
			{
				u8Result = TRUE;
				u8AOSVcore_Product_ID_CHIP = I2C_RD_BUFFER[0];
			}

			if (u8Result == FALSE)
			{
				u8AOS_CPU_Fail_Status = Err_AOS_SMBUS_Fail_1;
				u8AOS_CPU_Update_Step = AOS_Update_Done;
			}
			else
			{
				/* Check Product ID is 0xC3? */
				if (u8AOSVcore_Product_ID_CHIP != 0xC3)
				{
					u8AOS_CPU_Fail_Status = Err_AOS_ProductID_Not_Match;
					u8AOS_CPU_Update_Step = AOS_Update_Done;
				}
				else
				{
					u8AOS_CPU_Update_Step = AOS_Check_MEM_CRC;
				}
			}

			break;

		case AOS_Check_MEM_CRC:
			/*****************************************************************************************
			Check MEM CRC: Read slave addr 0x31, register 0x05 BIT3
			Vendor ID not match => abort
			SMBus fail			=> abort
			*****************************************************************************************/
			u8Result = FALSE;

			if (bRWSMBus(AOSVcore_SMBusCh, SMbusRW, AOSVcore_SMBusAddr, 0x05, I2C_RD_BUFFER, 0))
			{
				u8Result = TRUE;
				u16MEM_CRC_Sts = ((I2C_RD_BUFFER[1] << 8) + I2C_RD_BUFFER[0]);
			}

			if (u8Result == FALSE)
			{
				u8AOS_CPU_Fail_Status = Err_AOS_SMBUS_Fail_2;
				u8AOS_CPU_Update_Step = AOS_Update_Done;
			}
			else
			{
				if (IS_MASK_SET(u16MEM_CRC_Sts, BIT3))
				{
					/* clear fault */
					if (!AOSVcore_Clear_Fault())
					{
						u8AOS_CPU_Fail_Status = Err_AOS_SMBUS_Fail_3;
						u8AOS_CPU_Update_Step = AOS_Update_Done;
						break;
					}
					else
					{
						/* Need 15ms delay time after clear fault command */
						Delay1MS(15);
					}
				}

				u8AOS_CPU_Update_Step = AOS_Get_Config_ID;
			}

			break;

		case AOS_Get_Config_ID:
			/*****************************************************************************************
			Read Config_ID: Read slave addr 0x31, page 1, register 0x11
			Config ID not match => write proess
			SMBus fail			=> abort
			*****************************************************************************************/
			u8Result = FALSE;

			/* Switch to page 1 */
			if (AOSVcore_Switch_Page(1))
			{
				if (bRWSMBus(AOSVcore_SMBusCh, SMbusRB, AOSVcore_SMBusAddr, 0x11, I2C_RD_BUFFER, 0))
				{
					u8Result = TRUE;
					u8AOSVcore_Config_ID_CHIP = I2C_RD_BUFFER[0];
				}
			}

			if (u8Result == FALSE)
			{
				u8AOS_CPU_Fail_Status = Err_AOS_SMBUS_Fail_4;
				u8AOS_CPU_Update_Step = AOS_Update_Done;
			}
			else
			{
				if (u8AOSVcore_Config_ID_TBL != u8AOSVcore_Config_ID_CHIP)
				{
					u8AOS_CPU_Update_Step = AOS_Write_Data;
				}
				else
				{
					u8AOS_CPU_Update_Step = AOS_Get_Revision_ID;
				}
			}

			break;

		case AOS_Get_Revision_ID:
			/*****************************************************************************************
			Read Revision_ID: Read slave addr 0x31, page 1, register 0x12
			Revision ID not match => write proess
			SMBus fail			=> abort
			*****************************************************************************************/
			u8Result = FALSE;

			if (bRWSMBus(AOSVcore_SMBusCh, SMbusRB, AOSVcore_SMBusAddr, 0x12, I2C_RD_BUFFER, 0))
			{
				u8Result = TRUE;
				u8AOSVcore_Revision_ID_CHIP = I2C_RD_BUFFER[0];
			}

			if (u8Result == FALSE)
			{
				u8AOS_CPU_Fail_Status = Err_AOS_SMBUS_Fail_5;
				u8AOS_CPU_Update_Step = AOS_Update_Done;
			}
			else
			{
				if (u8AOSVcore_Revision_ID_TBL != u8AOSVcore_Revision_ID_CHIP)
				{
					u8AOS_CPU_Update_Step = AOS_Write_Data;
				}
				else
				{
					if (u8Force_Update == TRUE)
					{
						u8AOS_CPU_Update_Step = AOS_Write_Data;
					}
					else
					{
						u8AOS_CPU_Update_Step = AOS_Update_Done;
					}
				}
			}

			break;

		case AOS_Write_Data:
			/*****************************************************************************************
			Write intended configuration parameters to all other configuration registers
			(slave addr 0x31, registers 0x10~0xEF)
			*****************************************************************************************/
			u8Result = FALSE;

			if (AOSVcore_Switch_Page(1))
			{
				if (AOSVcore_Write())
				{
					u8Result = TRUE;
				}
			}

			if (u8Result == FALSE)
			{
				u8AOS_CPU_Fail_Status = Err_AOS_SMBUS_Fail_6;
				u8AOS_CPU_Update_Step = AOS_Update_Done;
			}
			else
			{
				u8AOS_CPU_Update_Step = AOS_Store_Command;
			}

			break;

		case AOS_Store_Command:
			u8Result = FALSE;

			if (AOSVcore_Switch_Page(0))
			{
				I2C_WR_BUFFER[0] = 0xD2;	/* PASSWORD = 0xD2 */

				if (bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_SMBusAddr, 0x15, I2C_WR_BUFFER, 0))
				{
					u8Result = TRUE;
				}
			}

			if (u8Result == FALSE)
			{
				u8AOS_CPU_Fail_Status = Err_AOS_SMBUS_Fail_7;
				u8AOS_CPU_Update_Step = AOS_Update_Done;
			}
			else
			{
				Delay1MS(280);
				u8AOS_CPU_Update_Step = AOS_Restore_Command;
			}

			break;

		case AOS_Restore_Command:
			u8Result = FALSE;
			I2C_WR_BUFFER[0] = 0xD2;	/* PASSWORD = 0xD2 */

			if (bRWSMBus(AOSVcore_SMBusCh, SMbusWB, AOSVcore_SMBusAddr, 0x16, I2C_WR_BUFFER, 0))
			{
				u8Result = TRUE;
			}

			if (u8Result == FALSE)
			{
				u8AOS_CPU_Fail_Status = Err_AOS_SMBUS_Fail_8;
				u8AOS_CPU_Update_Step = AOS_Update_Done;
			}
			else
			{
				Delay1MS(3);
				u8AOS_CPU_Update_Step = AOS_Check_MEM_CRC_1;
			}

			break;

		case AOS_Check_MEM_CRC_1:
			u8Result = FALSE;

			if (bRWSMBus(AOSVcore_SMBusCh, SMbusRW, AOSVcore_SMBusAddr, 0x05, I2C_RD_BUFFER, 0))
			{
				u8Result = TRUE;
				u16MEM_CRC_Sts = ((I2C_RD_BUFFER[1] << 8) + I2C_RD_BUFFER[0]);
			}

			if (u8Result == FALSE)
			{
				u8AOS_CPU_Fail_Status = Err_AOS_SMBUS_Fail_9;
				u8AOS_CPU_Update_Step = AOS_Update_Done;
			}
			else
			{
				if (IS_MASK_SET(u16MEM_CRC_Sts, BIT3))
				{
					/* clear fault */
					if (!AOSVcore_Clear_Fault())
					{
						u8AOS_CPU_Fail_Status = Err_AOS_SMBUS_Fail_10;
						u8AOS_CPU_Update_Step = AOS_Update_Done;
					}
					else
					{
						/* Need 15ms delay time after clear fault command */
						Delay1MS(15);

						if (u8AOSVcore_CRC_Cnt > 1)
						{
							u8AOSVcore_CRC_Cnt = 0;
							u8AOS_CPU_Fail_Status = Err_AOS_CRC_Cnt_Over;
							u8AOS_CPU_Update_Step = AOS_Update_Done;
						}
						else
						{
							u8AOSVcore_CRC_Cnt++;
							u8AOS_CPU_Update_Step = AOS_Write_Data;
						}
					}
				}
				else
				{
					u8AOS_CPU_Update_Step = AOS_Data_Verify;
				}
			}

			break;

		case AOS_Data_Verify:
			u8Result = FALSE;

			if (AOSVcore_Switch_Page(1))
			{
				u8Result = AOSVcore_Read_Verify();
			}

			if (u8Result == FALSE)
			{
				/* SMBUS Error */
				u8AOS_CPU_Fail_Status = Err_AOS_SMBUS_Fail_11;
				u8AOS_CPU_Update_Step = AOS_Update_Done;
			}
			else if (u8Result == 0xEE)
			{
				/* Data is not match */
				if (u8AOSVcore_Rewrit_Cnt > 0)
				{
					u8AOSVcore_Rewrit_Cnt = 0;
					u8AOS_CPU_Fail_Status = Err_AOS_Rewrite_Cnt_Over;
					u8AOS_CPU_Update_Step = AOS_Update_Done;
				}
				else
				{
					u8AOSVcore_Rewrit_Cnt++;
					u8AOS_CPU_Update_Step = AOS_Write_Data;
				}
			}
			else
			{
				/* Data is match */
				u8AOSVcore_CRC_Cnt = 0;
				u8AOSVcore_Rewrit_Cnt = 0;
				u8AOS_CPU_Update_Step = AOS_Update_Done;
			}

			break;

		case AOS_Update_Done:
			u8Force_Update = FALSE;
			break;
		}
	}

	AOSVcore_Power_Off();
}

void AOS_Sx_to_S0_init(void)
{
	AOSVcore_Update_Process();
}
#endif


