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
#if (PMIC_FW_UPDATE_AOZ)
const AOZVcore_update AOZ71138_ARL_15W_Table[] =
{
	/* AOZ71138QI_B4_2F1_00_0_0_10012025_Quanta OPP 15W B-EC try.csv*/
	//		reg    	Data
	{	0x00	,	0x00	},
	{	0x01	,	0x00	},
	{	0x02	,	0x00	},
	{	0x03	,	0x00	},
	{	0x04	,	0x00	},
	{	0x05	,	0x1B	},
	{	0x06	,	0x1B	},
	{	0x07	,	0x1B	},
	{	0x08	,	0x00	},
	{	0x09	,	0x00	},
	{	0x0A	,	0x00	},
	{	0x0B	,	0x00	},
	{	0x0C	,	0x00	},
	{	0x0D	,	0x00	},
	{	0x0E	,	0x00	},
	{	0x0F	,	0x00	},
	{	0x10	,	0x04	},
	{	0x11	,	0x44	},
	{	0x12	,	0x00	},
	{	0x13	,	0x00	},
	{	0x14	,	0x00	},
	{	0x15	,	0x00	},
	{	0x16	,	0x00	},
	{	0x17	,	0x00	},
	{	0x18	,	0x00	},
	{	0x19	,	0x00	},
	{	0x1A	,	0x00	},
	{	0x1B	,	0x00	},
	{	0x1C	,	0x00	},
	{	0x1D	,	0x00	},
	{	0x1E	,	0x00	},
	{	0x1F	,	0x00	},
	{	0x20	,	0x30	},
	{	0x21	,	0x31	},
	{	0x22	,	0x32	},
	{	0x23	,	0xD0	},
	{	0x24	,	0xC1	},
	{	0x25	,	0xB0	},
	{	0x26	,	0x30	},
	{	0x27	,	0x03	},
	{	0x28	,	0x7F	},
	{	0x29	,	0x64	},
	{	0x2A	,	0x00	},
	{	0x2B	,	0x00	},
	{	0x2C	,	0x00	},
	{	0x2D	,	0x00	},
	{	0x2E	,	0x00	},
	{	0x2F	,	0x00	},
	{	0x30	,	0x31	},
	{	0x31	,	0xC0	},
	{	0x32	,	0x23	},
	{	0x33	,	0xFF	},
	{	0x34	,	0xF9	},
	{	0x35	,	0x7A	},
	{	0x36	,	0x3D	},
	{	0x37	,	0xDE	},
	{	0x38	,	0x00	},
	{	0x39	,	0xAA	},
	{	0x3A	,	0xA6	},
	{	0x3B	,	0x6A	},
	{	0x3C	,	0x97	},
	{	0x3D	,	0x92	},
	{	0x3E	,	0x04	},
	{	0x3F	,	0x32	},
	{	0x40	,	0x9D	},
	{	0x41	,	0x53	},
	{	0x42	,	0x14	},
	{	0x43	,	0x17	},
	{	0x44	,	0xEF	},
	{	0x45	,	0x00	},
	{	0x46	,	0x36	},
	{	0x47	,	0x82	},
	{	0x48	,	0x08	},
	{	0x49	,	0xFF	},
	{	0x4A	,	0x28	},
	{	0x4B	,	0xAA	},
	{	0x4C	,	0x80	},
	{	0x4D	,	0x05	},
	{	0x4E	,	0xB8	},
	{	0x4F	,	0xE0	},
	{	0x50	,	0x1F	},
	{	0x51	,	0x01	},
	{	0x52	,	0x28	},
	{	0x53	,	0xFF	},
	{	0x54	,	0xF9	},
	{	0x55	,	0x78	},
	{	0x56	,	0x25	},
	{	0x57	,	0x72	},
	{	0x58	,	0x00	},
	{	0x59	,	0xAA	},
	{	0x5A	,	0xA2	},
	{	0x5B	,	0x74	},
	{	0x5C	,	0xB4	},
	{	0x5D	,	0x54	},
	{	0x5E	,	0x2C	},
	{	0x5F	,	0x53	},
	{	0x60	,	0x2B	},
	{	0x61	,	0x92	},
	{	0x62	,	0x0C	},
	{	0x63	,	0x26	},
	{	0x64	,	0xF3	},
	{	0x65	,	0xDA	},
	{	0x66	,	0xA2	},
	{	0x67	,	0x82	},
	{	0x68	,	0xAA	},
	{	0x69	,	0xC0	},
	{	0x6A	,	0x08	},
	{	0x6B	,	0x0A	},
	{	0x6C	,	0xC0	},
	{	0x6D	,	0x23	},
	{	0x6E	,	0xB8	},
	{	0x6F	,	0xE0	},
	{	0x70	,	0x13	},
	{	0x71	,	0x00	},
	{	0x72	,	0x48	},
	{	0x73	,	0xFF	},
	{	0x74	,	0xB9	},
	{	0x75	,	0x6A	},
	{	0x76	,	0x18	},
	{	0x77	,	0x16	},
	{	0x78	,	0x00	},
	{	0x79	,	0xA0	},
	{	0x7A	,	0xA2	},
	{	0x7B	,	0x33	},
	{	0x7C	,	0xB8	},
	{	0x7D	,	0x58	},
	{	0x7E	,	0xFC	},
	{	0x7F	,	0x72	},
	{	0x80	,	0x1B	},
	{	0x81	,	0x75	},
	{	0x82	,	0x00	},
	{	0x83	,	0x54	},
	{	0x84	,	0xF3	},
	{	0x85	,	0x6F	},
	{	0x86	,	0xFB	},
	{	0x87	,	0xAC	},
	{	0x88	,	0x0A	},
	{	0x89	,	0x10	},
	{	0x8A	,	0x0E	},
	{	0x8B	,	0xCA	},
	{	0x8C	,	0xE0	},
	{	0x8D	,	0x20	},
	{	0x8E	,	0xB8	},
	{	0x8F	,	0xE0	},
	{	0x90	,	0x03	},
	{	0x91	,	0x0E	},
	{	0x92	,	0x00	},
	{	0x93	,	0x10	},
	{	0x94	,	0x00	},
	{	0x95	,	0x65	},
	{	0x96	,	0x06	},
	{	0x97	,	0x30	},
	{	0x98	,	0x00	},
	{	0x99	,	0x00	},
	{	0x9A	,	0x00	},
	{	0x9B	,	0x00	},
	{	0x9C	,	0x00	},
	{	0x9D	,	0x00	},
	{	0x9E	,	0x00	},
	{	0x9F	,	0x00	},
	{	0xA0	,	0x10	},
	{	0xA1	,	0x20	},
	{	0xA2	,	0x20	},
	{	0xA3	,	0x20	},
	{	0xA4	,	0x04	},
	{	0xA5	,	0x04	},
	{	0xA6	,	0x20	},
	{	0xA7	,	0x04	},
	{	0xA8	,	0x20	},
	{	0xA9	,	0x04	},
	{	0xAA	,	0x20	},
	{	0xAB	,	0x21	},
	{	0xAC	,	0x08	},
	{	0xAD	,	0x00	},
	{	0xAE	,	0x00	},
	{	0xAF	,	0x00	},
	{	0xB0	,	0x10	},
	{	0xB1	,	0x20	},
	{	0xB2	,	0x20	},
	{	0xB3	,	0x20	},
	{	0xB4	,	0x04	},
	{	0xB5	,	0x04	},
	{	0xB6	,	0x20	},
	{	0xB7	,	0x21	},
	{	0xB8	,	0x08	},
	{	0xB9	,	0x00	},
	{	0xBA	,	0x00	},
	{	0xBB	,	0x00	},
	{	0xBC	,	0x00	},
	{	0xBD	,	0x00	},
	{	0xBE	,	0x00	},
	{	0xBF	,	0x00	},
	{	0xC0	,	0x10	},
	{	0xC1	,	0x20	},
	{	0xC2	,	0x20	},
	{	0xC3	,	0x20	},
	{	0xC4	,	0x04	},
	{	0xC5	,	0x04	},
	{	0xC6	,	0x20	},
	{	0xC7	,	0x21	},
	{	0xC8	,	0x00	},
	{	0xC9	,	0x00	},
	{	0xCA	,	0x00	},
	{	0xCB	,	0x00	},
	{	0xCC	,	0x00	},
	{	0xCD	,	0x00	},
	{	0xCE	,	0x00	},
	{	0xCF	,	0x00	},
	{	0xD0	,	0x03	},
	{	0xD1	,	0x20	},
	{	0xD2	,	0x09	},
	{	0xD3	,	0x60	},
	{	0xD4	,	0xA0	},
	{	0xD5	,	0xE0	},
	{	0xD6	,	0xE0	},
	{	0xD7	,	0xE0	},
	{	0xD8	,	0x60	},
	{	0xD9	,	0x20	},
	{	0xDA	,	0x20	},
	{	0xDB	,	0x20	},
	{	0xDC	,	0x20	},
	{	0xDD	,	0x33	},
	{	0xDE	,	0x00	},
	{	0xDF	,	0x00	},
	{	0xE0	,	0x0A	},
	{	0xE1	,	0x00	},
	{	0xE2	,	0x00	},
	{	0xE3	,	0x00	},
	{	0xE4	,	0x00	},
	{	0xE5	,	0x00	},
	{	0xE6	,	0x00	},
	{	0xE7	,	0x00	},
	{	0xE8	,	0x00	},
	{	0xE9	,	0x00	},
	{	0xEA	,	0x00	},
	{	0xEB	,	0x00	},
	{	0xEC	,	0x00	},
	{	0xED	,	0x00	},
	{	0xEE	,	0x00	},
	{	0xEF	,	0x00	},
	{	0xF0	,	0x00	},
	{	0xF1	,	0xFF	},
	{	0xF2	,	0xFF	},
	{	0xF3	,	0x00	},
	{	0xF4	,	0x00	},
	{	0xF5	,	0x00	},
	{	0xF6	,	0x00	},
	{	0xF7	,	0x00	},
	{	0xF8	,	0x00	},
	{	0xF9	,	0x00	},
	{	0xFA	,	0x00	},
	{	0xFB	,	0x03	},
	{	0xFC	,	0x00	},
	{	0xFD	,	0x00	},
	{	0xFE	,	0x00	},
	{	0xFF	,	0x00	},


};

/* AOZ71138QI_B4_2L1_00_0_0_10032025_Quanta OPP-ARL 45WB_try EC.csv*/
const AOZVcore_update AOZ71138_ARL_45W_Table[] =
{
	{	0x00	,	0x00	},
	{	0x01	,	0x00	},
	{	0x02	,	0x00	},
	{	0x03	,	0x00	},
	{	0x04	,	0x00	},
	{	0x05	,	0x1B	},
	{	0x06	,	0x1B	},
	{	0x07	,	0x1B	},
	{	0x08	,	0x00	},
	{	0x09	,	0x00	},
	{	0x0A	,	0x00	},
	{	0x0B	,	0x00	},
	{	0x0C	,	0x00	},
	{	0x0D	,	0x00	},
	{	0x0E	,	0x00	},
	{	0x0F	,	0x00	},
	{	0x10	,	0x04	},
	{	0x11	,	0x44	},
	{	0x12	,	0x00	},
	{	0x13	,	0x00	},
	{	0x14	,	0x00	},
	{	0x15	,	0x00	},
	{	0x16	,	0x00	},
	{	0x17	,	0x00	},
	{	0x18	,	0x00	},
	{	0x19	,	0x00	},
	{	0x1A	,	0x00	},
	{	0x1B	,	0x00	},
	{	0x1C	,	0x00	},
	{	0x1D	,	0x00	},
	{	0x1E	,	0x00	},
	{	0x1F	,	0x00	},
	{	0x20	,	0x30	},
	{	0x21	,	0x31	},
	{	0x22	,	0x32	},
	{	0x23	,	0xD0	},
	{	0x24	,	0xD3	},
	{	0x25	,	0xB0	},
	{	0x26	,	0x30	},
	{	0x27	,	0x03	},
	{	0x28	,	0x7F	},
	{	0x29	,	0x78	},
	{	0x2A	,	0x00	},
	{	0x2B	,	0x00	},
	{	0x2C	,	0x00	},
	{	0x2D	,	0x00	},
	{	0x2E	,	0x00	},
	{	0x2F	,	0x00	},
	{	0x30	,	0x31	},
	{	0x31	,	0x40	},
	{	0x32	,	0x28	},
	{	0x33	,	0xFF	},
	{	0x34	,	0xF9	},
	{	0x35	,	0x71	},
	{	0x36	,	0x7B	},
	{	0x37	,	0x83	},
	{	0x38	,	0x00	},
	{	0x39	,	0xAF	},
	{	0x3A	,	0x66	},
	{	0x3B	,	0x6A	},
	{	0x3C	,	0x97	},
	{	0x3D	,	0x92	},
	{	0x3E	,	0x04	},
	{	0x3F	,	0x32	},
	{	0x40	,	0x9D	},
	{	0x41	,	0x53	},
	{	0x42	,	0x14	},
	{	0x43	,	0x17	},
	{	0x44	,	0xEF	},
	{	0x45	,	0x00	},
	{	0x46	,	0x36	},
	{	0x47	,	0x86	},
	{	0x48	,	0x08	},
	{	0x49	,	0xFF	},
	{	0x4A	,	0x1A	},
	{	0x4B	,	0xAA	},
	{	0x4C	,	0x80	},
	{	0x4D	,	0x05	},
	{	0x4E	,	0xB8	},
	{	0x4F	,	0xE0	},
	{	0x50	,	0x1F	},
	{	0x51	,	0x01	},
	{	0x52	,	0x64	},
	{	0x53	,	0xFF	},
	{	0x54	,	0xF9	},
	{	0x55	,	0x78	},
	{	0x56	,	0x6D	},
	{	0x57	,	0xCB	},
	{	0x58	,	0x00	},
	{	0x59	,	0xE8	},
	{	0x5A	,	0xA2	},
	{	0x5B	,	0x5A	},
	{	0x5C	,	0xB6	},
	{	0x5D	,	0x6C	},
	{	0x5E	,	0xAC	},
	{	0x5F	,	0x31	},
	{	0x60	,	0x2A	},
	{	0x61	,	0x93	},
	{	0x62	,	0x00	},
	{	0x63	,	0x48	},
	{	0x64	,	0xF3	},
	{	0x65	,	0xDA	},
	{	0x66	,	0xA4	},
	{	0x67	,	0xEE	},
	{	0x68	,	0xAA	},
	{	0x69	,	0xC0	},
	{	0x6A	,	0x08	},
	{	0x6B	,	0x0A	},
	{	0x6C	,	0x80	},
	{	0x6D	,	0x23	},
	{	0x6E	,	0xB8	},
	{	0x6F	,	0xE0	},
	{	0x70	,	0x13	},
	{	0x71	,	0x00	},
	{	0x72	,	0x8E	},
	{	0x73	,	0xFF	},
	{	0x74	,	0xF9	},
	{	0x75	,	0x7C	},
	{	0x76	,	0x16	},
	{	0x77	,	0x25	},
	{	0x78	,	0x00	},
	{	0x79	,	0xA0	},
	{	0x7A	,	0xB8	},
	{	0x7B	,	0x38	},
	{	0x7C	,	0x9E	},
	{	0x7D	,	0xAE	},
	{	0x7E	,	0x5C	},
	{	0x7F	,	0x60	},
	{	0x80	,	0x2C	},
	{	0x81	,	0x93	},
	{	0x82	,	0x00	},
	{	0x83	,	0x47	},
	{	0x84	,	0xF3	},
	{	0x85	,	0xB7	},
	{	0x86	,	0xF4	},
	{	0x87	,	0xB6	},
	{	0x88	,	0x0A	},
	{	0x89	,	0xE0	},
	{	0x8A	,	0x09	},
	{	0x8B	,	0x6A	},
	{	0x8C	,	0x80	},
	{	0x8D	,	0x20	},
	{	0x8E	,	0xB8	},
	{	0x8F	,	0xE0	},
	{	0x90	,	0xE3	},
	{	0x91	,	0x0A	},
	{	0x92	,	0x00	},
	{	0x93	,	0xF0	},
	{	0x94	,	0x00	},
	{	0x95	,	0x65	},
	{	0x96	,	0x06	},
	{	0x97	,	0x30	},
	{	0x98	,	0x00	},
	{	0x99	,	0x00	},
	{	0x9A	,	0x00	},
	{	0x9B	,	0x00	},
	{	0x9C	,	0x00	},
	{	0x9D	,	0x00	},
	{	0x9E	,	0x00	},
	{	0x9F	,	0x00	},
	{	0xA0	,	0x10	},
	{	0xA1	,	0x20	},
	{	0xA2	,	0x20	},
	{	0xA3	,	0x20	},
	{	0xA4	,	0x04	},
	{	0xA5	,	0x04	},
	{	0xA6	,	0x20	},
	{	0xA7	,	0x04	},
	{	0xA8	,	0x20	},
	{	0xA9	,	0x04	},
	{	0xAA	,	0x20	},
	{	0xAB	,	0x21	},
	{	0xAC	,	0x08	},
	{	0xAD	,	0x00	},
	{	0xAE	,	0x00	},
	{	0xAF	,	0x00	},
	{	0xB0	,	0x10	},
	{	0xB1	,	0x20	},
	{	0xB2	,	0x20	},
	{	0xB3	,	0x20	},
	{	0xB4	,	0x04	},
	{	0xB5	,	0x04	},
	{	0xB6	,	0x20	},
	{	0xB7	,	0x21	},
	{	0xB8	,	0x08	},
	{	0xB9	,	0x00	},
	{	0xBA	,	0x00	},
	{	0xBB	,	0x00	},
	{	0xBC	,	0x00	},
	{	0xBD	,	0x00	},
	{	0xBE	,	0x00	},
	{	0xBF	,	0x00	},
	{	0xC0	,	0x10	},
	{	0xC1	,	0x20	},
	{	0xC2	,	0x20	},
	{	0xC3	,	0x20	},
	{	0xC4	,	0x04	},
	{	0xC5	,	0x04	},
	{	0xC6	,	0x20	},
	{	0xC7	,	0x21	},
	{	0xC8	,	0x00	},
	{	0xC9	,	0x00	},
	{	0xCA	,	0x00	},
	{	0xCB	,	0x00	},
	{	0xCC	,	0x00	},
	{	0xCD	,	0x00	},
	{	0xCE	,	0x00	},
	{	0xCF	,	0x00	},
	{	0xD0	,	0x03	},
	{	0xD1	,	0x20	},
	{	0xD2	,	0x09	},
	{	0xD3	,	0x60	},
	{	0xD4	,	0xA0	},
	{	0xD5	,	0xE0	},
	{	0xD6	,	0xE0	},
	{	0xD7	,	0xE0	},
	{	0xD8	,	0x60	},
	{	0xD9	,	0x20	},
	{	0xDA	,	0x20	},
	{	0xDB	,	0x20	},
	{	0xDC	,	0x20	},
	{	0xDD	,	0x33	},
	{	0xDE	,	0x00	},
	{	0xDF	,	0x00	},
	{	0xE0	,	0x0A	},
	{	0xE1	,	0x00	},
	{	0xE2	,	0x00	},
	{	0xE3	,	0x00	},
	{	0xE4	,	0x00	},
	{	0xE5	,	0x00	},
	{	0xE6	,	0x00	},
	{	0xE7	,	0x00	},
	{	0xE8	,	0x00	},
	{	0xE9	,	0x00	},
	{	0xEA	,	0x00	},
	{	0xEB	,	0x00	},
	{	0xEC	,	0x00	},
	{	0xED	,	0x00	},
	{	0xEE	,	0x00	},
	{	0xEF	,	0x00	},
	{	0xF0	,	0x00	},
	{	0xF1	,	0xFF	},
	{	0xF2	,	0xFF	},
	{	0xF3	,	0x00	},
	{	0xF4	,	0x00	},
	{	0xF5	,	0x00	},
	{	0xF6	,	0x00	},
	{	0xF7	,	0x00	},
	{	0xF8	,	0x00	},
	{	0xF9	,	0x00	},
	{	0xFA	,	0x00	},
	{	0xFB	,	0x03	},
	{	0xFC	,	0x00	},
	{	0xFD	,	0x00	},
	{	0xFE	,	0x00	},
	{	0xFF	,	0x00	},


};


const UINT8 *AOZVcore_All_Table[] =
{
	(UINT8 *) AOZ71138_ARL_15W_Table,			// 0
	(UINT8 *) AOZ71138_ARL_45W_Table,			// 1
};
const UINT16 AOZVcore_All_Table_Size[] =
{
	sizeof(AOZ71138_ARL_15W_Table)/sizeof(AOZVcore_update),				// 0
	sizeof(AOZ71138_ARL_45W_Table)/sizeof(AOZVcore_update),			// 1
};

void AOZVcore_Power_On(void)
{
	SET_MASK(u8RTM_EVENT, stop_smbus);	/* Avoid SMbus cmd overlap */
	GPU_FW_ON();
}

void AOZVcore_Power_Off(void)
{
	GPU_FW_OFF();
	CLEAR_MASK(u8RTM_EVENT, stop_smbus);
}


/*
return 1 : get table index success
return 0 : get table index fail , not support
*/
UINT8 Get_AOZVcore_Table_Index(void)
{
	UINT8 index;

	switch (u8Board_Id)
	{
	case ARL_U_15W_TI_UMA:
	case ARL_U_15W_RTK_UMA:
		index = 0;
		break;

	case ARL_H_45W_TI_UMA:
	case ARL_H_45W_RTK_UMA:
		index = 1;
		break;

	default:
		index = 0xFF;	/* No support */
		break;
	}

	if ((u8AOZ_CPU_Force_Index & 0xA0) == 0xA0)
	{
		index = (u8AOZ_CPU_Force_Index & 0x0F);
	}

	return index;
}

UINT8 Get_AOZVcore_Table_Info(UINT8 *buf)
{
	UINT8 i = 0;
	UINT8 count = 0;
	UINT8 u8Table_Size, u8Table_Index;
	u8Table_Index = Get_AOZVcore_Table_Index();
	AOZVcore_update *Update_Table;
	Update_Table = (AOZVcore_update *)AOZVcore_All_Table[u8Table_Index];
	u8Table_Size = AOZVcore_All_Table_Size[u8Table_Index];

	for (i = 0 ; i < u8Table_Size ; i++)
	{
		if (Update_Table[i].reg == 0x71)
		{
			buf[0] = Update_Table[i].val;
			count++;
		}
		else if (Update_Table[i].reg == 0x51)
		{
			buf[1] = Update_Table[i].val;
			count++;
		}
		else if (Update_Table[i].reg == 0xE1)
		{
			buf[2] = Update_Table[i].val;
			count++;
		}
	}

	if (count == 3)
	{
		return 1;
	}

	return 0;
}


UINT8 AOZVcore_Write(void)
{
	UINT8 i = 0;
	UINT8 reg = 0;
	UINT8 buf = 0;
	UINT8 u8Table_Size, u8Table_Index;
	u8Table_Index = Get_AOZVcore_Table_Index();
	AOZVcore_update *Update_Table;
	Update_Table = (AOZVcore_update *)AOZVcore_All_Table[u8Table_Index];
	u8Table_Size = AOZVcore_All_Table_Size[u8Table_Index];

	for (i = 0 ; i < u8Table_Size ; i++)
	{
		reg = Update_Table[i].reg;
		buf = Update_Table[i].val;

		if (reg >= 0x20 && reg <= 0x2C)
		{
			if (!bRWSMBus(AOZVcore_SMBusCh, SMbusWB, AOZVcore_SMBusAddr, reg, &buf, 0))
			{
				return 0;
			}
		}
		else if (reg >= 0x30 && reg <= 0x50)
		{
			if (!bRWSMBus(AOZVcore_SMBusCh, SMbusWB, AOZVcore_SMBusAddr, reg, &buf, 0))
			{
				return 0;
			}
		}
		else if (reg >= 0x52 && reg <= 0x70)
		{
			if (!bRWSMBus(AOZVcore_SMBusCh, SMbusWB, AOZVcore_SMBusAddr, reg, &buf, 0))
			{
				return 0;
			}
		}
		else if (reg >= 0x72 && reg <= 0x97)
		{
			if (!bRWSMBus(AOZVcore_SMBusCh, SMbusWB, AOZVcore_SMBusAddr, reg, &buf, 0))
			{
				return 0;
			}
		}
	}

	return 1;
}

UINT8 AOZVcore_Read_Verify(void)
{
	UINT8 i = 0;
	UINT8 reg = 0;
	UINT8 buf[2];
	UINT8 u8Table_Size, u8Table_Index;
	u8Table_Index = Get_AOZVcore_Table_Index();
	AOZVcore_update *Update_Table;
	Update_Table = (AOZVcore_update *)AOZVcore_All_Table[u8Table_Index];
	u8Table_Size = AOZVcore_All_Table_Size[u8Table_Index];

	for (i = 0 ; i < u8Table_Size ; i++)
	{
		reg = Update_Table[i].reg;
		buf[0] = Update_Table[i].val;
		buf[1] = 0xFF;

		if (!bRWSMBus(AOZVcore_SMBusCh, SMbusRB, AOZVcore_SMBusAddr, reg, &buf[1], 0))
		{
			return FALSE;
		}
		else
		{
			if (reg == 0xE1)
			{
				u8AOZVcore_Device_ID_ReadBack = buf[1];
			}
			else if (reg == 0x71)
			{
				u8AOZVcore_Project_ID_ReadBack = buf[1];
			}
			else if (reg == 0x51)
			{
				u8AOZVcore_FW_Rev_ID_ReadBack = buf[1];
			}
		}

		if ((reg >= 0x20 && reg <= 0x2C) || (reg >= 0x30 && reg <= 0x97))
		{
			if (buf[0] != buf[1])
			{
				return FALSE;
			}
		}
	}

	return TRUE;
}


UINT8 AOZ_Write_ProjectID(void)
{
	UINT8 i = 0;
	UINT8 reg = 0;
	UINT8 buf = 0;
	UINT8 u8Table_Size, u8Table_Index;
	u8Table_Index = Get_AOZVcore_Table_Index();
	AOZVcore_update *Update_Table;
	Update_Table = (AOZVcore_update *)AOZVcore_All_Table[u8Table_Index];
	u8Table_Size = AOZVcore_All_Table_Size[u8Table_Index];

	for (i = 0 ; i < u8Table_Size ; i++)
	{
		reg = Update_Table[i].reg;
		buf = Update_Table[i].val;

		if (reg == 0x71)
		{
			if (!bRWSMBus(AOZVcore_SMBusCh, SMbusWB, AOZVcore_SMBusAddr, reg, &buf, 0))
			{
				return 0;
			}
		}
	}

	return 1;
}

UINT8 AOZ_Write_FWRevID(void)
{
	UINT8 i = 0;
	UINT8 reg = 0;
	UINT8 buf = 0;
	UINT8 u8Table_Size, u8Table_Index;
	u8Table_Index = Get_AOZVcore_Table_Index();
	AOZVcore_update *Update_Table;
	Update_Table = (AOZVcore_update *)AOZVcore_All_Table[u8Table_Index];
	u8Table_Size = AOZVcore_All_Table_Size[u8Table_Index];

	for (i = 0 ; i < u8Table_Size ; i++)
	{
		reg = Update_Table[i].reg;
		buf = Update_Table[i].val;

		if (reg == 0x51)
		{
			if (!bRWSMBus(AOZVcore_SMBusCh, SMbusWB, AOZVcore_SMBusAddr, reg, &buf, 0))
			{
				return 0;
			}
		}
	}

	return 1;
}

UINT8 DoCapacityCalcSequence(UINT8 Step)
{
	if (Step == 1)
	{
		I2C_WR_BUFFER[0] = 0x47;

		if (bRWSMBus(AOZVcore_SMBusCh, SMbusWB, AOZVcore_SMBusAddr, 0xF2, I2C_WR_BUFFER, 0))
		{
			I2C_WR_BUFFER[0] = 0x74;

			if (bRWSMBus(AOZVcore_SMBusCh, SMbusWB, AOZVcore_SMBusAddr, 0xF2, I2C_WR_BUFFER, 0))
			{
				I2C_WR_BUFFER[0] = 0x3E;

				if (bRWSMBus(AOZVcore_SMBusCh, SMbusWB, AOZVcore_SMBusAddr, 0xF0, I2C_WR_BUFFER, 0))
				{
					Delay1MS(5);	// Wait T_Cal required wait time (> 3.5 ms)
					return TRUE;
				}
			}
		}

		return FALSE;
	}
	else if (Step == 2)
	{
		I2C_WR_BUFFER[0] = 0x47;

		if (bRWSMBus(AOZVcore_SMBusCh, SMbusWB, AOZVcore_SMBusAddr, 0xF2, I2C_WR_BUFFER, 0))
		{
			I2C_WR_BUFFER[0] = 0x74;

			if (bRWSMBus(AOZVcore_SMBusCh, SMbusWB, AOZVcore_SMBusAddr, 0xF2, I2C_WR_BUFFER, 0))
			{
				I2C_WR_BUFFER[0] = 0x3D;

				if (bRWSMBus(AOZVcore_SMBusCh, SMbusWB, AOZVcore_SMBusAddr, 0xF0, I2C_WR_BUFFER, 0))
				{
					Delay1MS(120);	//Wait T_write required wait time (> 100 ms)
					return TRUE;
				}
			}
		}

		return FALSE;
	}

	return FALSE;
}

void AOZVcore_Update_Process(void)
{
	UINT8 u8Result, buf[3];
	UINT8 u8Force_Update = FALSE;
	UINT8 Data7 = 0;
	UINT8 Data8 = 0;

	if (Get_AOZVcore_Table_Index() == 0xFF)
	{
		u8AOZ_CPU_Fail_Status = Err_AOZ_No_Table_To_Update;
		return;
	}

	if (!Get_AOZVcore_Table_Info(&buf[0]))
	{
		u8AOZ_CPU_Fail_Status = Err_AOZ_No_Found_Table_Index;
		return;
	}

	u8AOZVcore_Project_ID_TBL = buf[0];			/* 0x71 */
	u8AOZVcore_Revision_ID_TBL = buf[1];		/* 0x51 */
	u8AOZVcore_Device_ID_TBL = buf[2];			/* 0xE1 */
	u8AOZ_CPU_Update_Step = AOZ_Get_Device_ID;
	u8AOZVcore_CRC_Cnt = 0;
	u8AOZVcore_Rewrit_Cnt = 0;

	if (IS_MASK_SET(u8AOZ_CPU_MSIC, AOZ_CPU_Force_Update))
	{
		CLEAR_MASK(u8AOZ_CPU_MSIC, AOZ_CPU_Force_Update);
		u8Force_Update = TRUE;
	}

	while (u8AOZ_CPU_Update_Step != AOZ_Update_Done)
	{
		switch (u8AOZ_CPU_Update_Step)
		{
		case AOZ_Get_Device_ID:
			/*****************************************************************************************
			Power up to VCC=5V with EN=0V and EN_SMB tied to VCC or driven by GPIO to high
			*****************************************************************************************/
			AOZVcore_Power_On();
			/*****************************************************************************************
			Wait for 1ms
			*****************************************************************************************/
			Delay1MS(3);
			/*****************************************************************************************
			Read Device_ID: Read slave addr 0x31, register 0xE1
			Vendor ID not match => abort
			SMBus fail			=> abort
			*****************************************************************************************/
			u8Result = FALSE;

			if (bRWSMBus(AOZVcore_SMBusCh, SMbusRB, AOZVcore_SMBusAddr, 0xE1, I2C_RD_BUFFER, 0))
			{
				u8Result = TRUE;
				u8AOZVcore_Device_ID_CHIP = I2C_RD_BUFFER[0];
			}

			if (u8Result == FALSE)
			{
				u8AOZ_CPU_Fail_Status = Err_AOZ_SMBUS_Fail_0;
				u8AOZ_CPU_Update_Step = AOZ_Update_Done;
			}
			else
			{
				/* Check Device ID is match 0x00? */
				if (u8AOZVcore_Device_ID_CHIP != u8AOZVcore_Device_ID_TBL)
				{
					u8AOZ_CPU_Fail_Status = Err_AOZ_Device_ID_Not_Match;
					u8AOZ_CPU_Update_Step = AOZ_Update_Done;
				}
				else
				{
					u8AOZ_CPU_Update_Step = AOZ_Get_Project_ID;
				}
			}

			break;

		case AOZ_Get_Project_ID:
			/*****************************************************************************************
			Read Project_ID: Read slave addr 0x31, register 0x71
			SMBus fail			=> abort
			*****************************************************************************************/
			u8Result = FALSE;

			if (bRWSMBus(AOZVcore_SMBusCh, SMbusRB, AOZVcore_SMBusAddr, 0x71, I2C_RD_BUFFER, 0))
			{
				u8Result = TRUE;
				u8AOZVcore_Project_ID_CHIP = I2C_RD_BUFFER[0];
			}

			if (u8Result == FALSE)
			{
				u8AOZ_CPU_Fail_Status = Err_AOZ_SMBUS_Fail_1;
				u8AOZ_CPU_Update_Step = AOZ_Update_Done;
			}
			else
			{
				u8AOZ_CPU_Update_Step = AOZ_Get_FW_Rev_ID;
			}

			break;

		case AOZ_Get_FW_Rev_ID:
			/*****************************************************************************************
			Read FW_Rev_ID: Read slave addr 0x31, register 0x51
			FW_Rev_ID & Project_ID match => abort
			SMBus fail					 => abort
			*****************************************************************************************/
			u8Result = FALSE;

			if (bRWSMBus(AOZVcore_SMBusCh, SMbusRB, AOZVcore_SMBusAddr, 0x51, I2C_RD_BUFFER, 0))
			{
				u8Result = TRUE;
				u8AOZVcore_FW_Rev_ID_CHIP = I2C_RD_BUFFER[0];
			}

			if (u8Result == FALSE)
			{
				u8AOZ_CPU_Fail_Status = Err_AOZ_SMBUS_Fail_2;
				u8AOZ_CPU_Update_Step = AOZ_Update_Done;
			}
			else
			{
				/* Check Project_ID FW_Rev_ID ? */
				if (u8AOZVcore_Project_ID_CHIP == u8AOZVcore_Project_ID_TBL && u8AOZVcore_FW_Rev_ID_CHIP == u8AOZVcore_Revision_ID_TBL)
				{
					u8AOZ_CPU_Fail_Status = Err_AOZ_ProjectID_FW_Rev_Match;
					u8AOZ_CPU_Update_Step = AOZ_Update_Done;
				}
				else
				{
					if (u8AOZVcore_Project_ID_CHIP != u8AOZVcore_Project_ID_TBL)
					{
						u8AOZ_CPU_Update_Step = AOZ_Write_Project_ID;
					}
					else
					{
						u8AOZ_CPU_Update_Step = AOZ_Write_FW_Rev_ID;
					}
				}
			}

			break;

		case AOZ_Write_Project_ID:
			/*****************************************************************************************
			AOZ_Write_Project_ID: Write slave addr 0x31, register 0x71
			*****************************************************************************************/
			u8Result = FALSE;

			if (AOZ_Write_ProjectID()) //check Project_ID Correct
			{
				u8Result = TRUE;
				u8AOZ_CPU_Update_Step = AOZ_Write_FW_Rev_ID;
			}
			else
			{
				u8AOZ_CPU_Fail_Status = Err_AOZ_SMBUS_Fail_3;
				u8AOZ_CPU_Update_Step = AOZ_Update_Done;
			}

			break;

		case AOZ_Write_FW_Rev_ID:
			/*****************************************************************************************
			AOZ_Write_FW_Rev_ID: Write slave addr 0x31, register 0x51
			Config ID not match => write proess
			SMBus fail			=> abort
			*****************************************************************************************/
			u8Result = FALSE;

			if (AOZ_Write_FWRevID()) //check FW_Rev_ID Correct
			{
				u8Result = TRUE;
				u8AOZ_CPU_Update_Step = AOZ_Write_Data;
			}
			else
			{
				u8AOZ_CPU_Fail_Status = Err_AOZ_SMBUS_Fail_4;
				u8AOZ_CPU_Update_Step = AOZ_Update_Done;
			}

			break;

		case AOZ_Write_Data:
			/*****************************************************************************************
			Write intended configuration parameters to all other configuration registers
			(slave addr 0x31, registers 0x20~0x2C,0x30~0x50,0x52~0x70,0x72~0x97)
			*****************************************************************************************/
			u8Result = FALSE;

			if (AOZVcore_Write())
			{
				u8Result = TRUE;
			}

			if (u8Result == FALSE)
			{
				u8AOZ_CPU_Fail_Status = Err_AOZ_SMBUS_Fail_5;
				u8AOZ_CPU_Update_Step = AOZ_Update_Done;
			}
			else
			{
				u8AOZ_CPU_Update_Step = AOZ_Check_IC_Ready_for_update;
			}

			break;

		case AOZ_Check_IC_Ready_for_update:
			u8Result = FALSE;

			if (bRWSMBus(AOZVcore_SMBusCh, SMbusRB, AOZVcore_SMBusAddr, 0xF0, I2C_RD_BUFFER, 0))
			{
				if ((I2C_RD_BUFFER[0] & 0x40) != 0)
				{
					u8Result = TRUE;
					u8AOZ_CPU_Update_Step = AOZ_Execute_Calculate;
				}
				else
				{
					u8AOZ_CPU_Fail_Status = Err_AOZ_IC_Locked_out;
					u8AOZ_CPU_Update_Step = AOZ_Update_Done;
				}
			}
			else
			{
				u8AOZ_CPU_Fail_Status = Err_AOZ_SMBUS_Fail_6;
				u8AOZ_CPU_Update_Step = AOZ_Update_Done;
			}

			break;

		case AOZ_Execute_Calculate:
			u8Result = FALSE;

			if (!DoCapacityCalcSequence(1))
			{
				u8AOZ_CPU_Fail_Status = Err_AOZ_SMBUS_Fail_7;
				u8AOZ_CPU_Update_Step = AOZ_Update_Done;
				break;
			}

			if (bRWSMBus(AOZVcore_SMBusCh, SMbusRB, AOZVcore_SMBusAddr, 0xF1, I2C_RD_BUFFER, 0))
			{
				Data7 =	I2C_RD_BUFFER[0];
			}
			else
			{
				u8AOZ_CPU_Fail_Status = Err_AOZ_SMBUS_Fail_8;
				u8AOZ_CPU_Update_Step = AOZ_Update_Done;
				break;
			}

			if (bRWSMBus(AOZVcore_SMBusCh, SMbusRB, AOZVcore_SMBusAddr, 0xF2, I2C_RD_BUFFER, 0))
			{
				Data8 =	I2C_RD_BUFFER[0];
			}
			else
			{
				u8AOZ_CPU_Fail_Status = Err_AOZ_SMBUS_Fail_9;
				u8AOZ_CPU_Update_Step = AOZ_Update_Done;
				break;
			}

			if (Data7>Data8)
			{
				if (!DoCapacityCalcSequence(2))
				{
					u8AOZ_CPU_Fail_Status = Err_AOZ_SMBUS_Fail_10;
					u8AOZ_CPU_Update_Step = AOZ_Update_Done;
					break;
				}
				else
				{
					u8Result = TRUE;
					u8AOZ_CPU_Update_Step = AOZ_Check_Write_Success;
				}
			}
			else
			{
				u8AOZ_CPU_Fail_Status = Err_AOZ_Requested_update_Fail;
				u8AOZ_CPU_Update_Step = AOZ_Update_Done;
			}

			break;

		case AOZ_Check_Write_Success:
			u8Result = FALSE;

			if (bRWSMBus(AOZVcore_SMBusCh, SMbusRB, AOZVcore_SMBusAddr, 0xF0, I2C_RD_BUFFER, 0))
			{
				if ((I2C_RD_BUFFER[0] & 0x80) != 0)
				{
					u8Result = TRUE;
					u8AOZ_CPU_Update_Step = AOZ_Data_Verify;
				}
				else
				{
					u8AOZ_CPU_Fail_Status = Err_AOZ_Update_Fail;
					u8AOZ_CPU_Update_Step = AOZ_Update_Done;
				}
			}
			else
			{
				u8AOZ_CPU_Fail_Status = Err_AOZ_SMBUS_Fail_11;
				u8AOZ_CPU_Update_Step = AOZ_Update_Done;
			}

			break;

		case AOZ_Data_Verify:
			u8Result = FALSE;
			I2C_WR_BUFFER[0] = 0x3B;

			if (bRWSMBus(AOZVcore_SMBusCh, SMbusWB, AOZVcore_SMBusAddr, 0xF0, I2C_WR_BUFFER, 0))
			{
				Delay1MS(3);
			}
			else
			{
				u8AOZ_CPU_Fail_Status = Err_AOZ_SMBUS_Fail_12;
				u8AOZ_CPU_Update_Step = AOZ_Update_Done;
				break;
			}

			if (AOZVcore_Read_Verify())
			{
				u8Result = TRUE;
				u8AOZ_CPU_Fail_Status = AOZ_Update_Success;
				u8AOZ_CPU_Update_Step = AOZ_Update_Done;
			}
			else
			{
				u8AOZ_CPU_Fail_Status = Err_AOZ_Update_Fail;
				u8AOZ_CPU_Update_Step = AOZ_Update_Done;
			}

			break;

		case AOZ_Update_Done:
			u8Force_Update = FALSE;
			break;
		}
	}

	AOZVcore_Power_Off();
}

void AOZ_Sx_to_S0_init(void)
{
	AOZVcore_Update_Process();
}
#endif


