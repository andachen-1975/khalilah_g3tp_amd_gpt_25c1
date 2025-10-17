/*----------------------------------------------------------------------------
 * Filename: BBK_GPIO.C  For Chipset: ITE.IT85XX
 *
 * Function: Boot block power sequence function
 *
 * Copyright (c) 2012 - , ITE Tech. Inc. All Rights Reserved.
 *
 * You may not present,reproduce,distribute,publish,display,modify,adapt,
 * perform,transmit,broadcast,recite,release,license or otherwise exploit
 * any part of this publication in any form,by any means,without the prior
 * written permission of ITE Tech. Inc.
 *---------------------------------------------------------------------------*/

#include "..\include.h"
#include "oem_include.h"
#include "BBK_INCLUDE.H"

//-----------------------------------------------------------------
// External ram GPIO Registers
//-----------------------------------------------------------------

//#define OEM_BBK_RODATA __attribute__ ((section ("._OEM_BBK_RODATA ")))

const OEM_BOOTBLOCK_RODATA sInitGPIOReg bbk_asInitGPIOReg[] =
{
	{ &GCR, 	GCR_INIT		},
	{ &GCR2,	GCR2_INIT		},
#ifdef GPIO_VOLT_SEL_SUPPORT
	{ &GCR19,	GCR19_INIT		},
	{ &GCR20,	GCR20_INIT		},
	{ &GCR21,	GCR21_INIT		},
	{ &GCR22,	GCR22_INIT		},
	{ &GPAVSR,	GPAVSR_INIT 	},
	{ &GPBVSR,	GPBVSR_INIT 	},
	{ &GPCVSR,	GPCVSR_INIT 	},
	{ &GPDVSR,	GPDVSR_INIT 	},
	{ &GPEVSR,	GPEVSR_INIT 	},
	{ &GPFVSR,	GPFVSR_INIT 	},
	{ &GPGVSR,	GPGVSR_INIT 	},
	{ &GPHVSR,	GPHVSR_INIT 	},
	{ &GPIVSR,	GPIVSR_INIT 	},
	{ &GPJVSR,	GPJVSR_INIT 	},
#endif

	{ &GPDRA,	PORTA_INIT		},	/* Port A Data port Init */
	{ &GPDRB,	PORTB_INIT		},	/* Port B Data port Init */
	{ &GPDRC,	PORTC_INIT		},	/* Port C Data port Init */
	{ &GPDRD,	PORTD_INIT		},	/* Port D Data port Init */
	{ &GPDRE,	PORTE_INIT		},	/* Port E Data port Init */
	{ &GPDRF,	PORTF_INIT		},	/* Port F Data port Init */
	{ &GPDRG,	PORTG_INIT		},	/* Port G Data port Init */
	{ &GPDRH,	PORTH_INIT		},	/* Port H Data port Init */
	{ &GPDRI,	PORTI_INIT		},	/* Port I Data port Init */
	{ &GPDRJ,	PORTJ_INIT		},	/* Port J Data port Init */

	{ &GPOTA,	GPOTA_INIT		},
	{ &GPOTB,	GPOTB_INIT		},
	{ &GPOTC,	GPOTC_INIT		},
	{ &GPOTD,	GPOTD_INIT		},
	{ &GPOTE,	GPOTE_INIT		},
	{ &GPOTF,	GPOTF_INIT		},
	{ &GPOTG,	GPOTG_INIT		},
	{ &GPOTH,	GPOTH_INIT		},
	{ &GPOTI,	GPOTI_INIT		},
	{ &GPOTJ,	GPOTJ_INIT		},

	{ &GPCRA0,	PORTA0_CTRL 	},
	{ &GPCRA1,	PORTA1_CTRL 	},
	{ &GPCRA2,	PORTA2_CTRL 	},
	{ &GPCRA3,	PORTA3_CTRL 	},
	{ &GPCRA4,	PORTA4_CTRL 	},
	{ &GPCRA5,	PORTA5_CTRL 	},
	{ &GPCRA6,	PORTA6_CTRL 	},
	{ &GPCRA7,	PORTA7_CTRL 	},

	{ &GPCRB0,	PORTB0_CTRL 	},
	{ &GPCRB1,	PORTB1_CTRL 	},
	{ &GPCRB2,	PORTB2_CTRL 	},
	{ &GPCRB3,	PORTB3_CTRL 	},
	//{ &GPCRB4,  PORTB4_CTRL	  },
	{ &GPCRB5,	PORTB5_CTRL 	},
	{ &GPCRB6,	PORTB6_CTRL 	},
	//{ &GPCRB7,  PORTB7_CTRL	  },

	{ &GPCRC0,	PORTC0_CTRL 	},
	{ &GPCRC1,	PORTC1_CTRL 	},
	{ &GPCRC2,	PORTC2_CTRL 	},
	{ &GPCRC3,	PORTC3_CTRL 	},
	{ &GPCRC4,	PORTC4_CTRL 	},
	{ &GPCRC5,	PORTC5_CTRL 	},
	{ &GPCRC6,	PORTC6_CTRL 	},
	{ &GPCRC7,	PORTC7_CTRL 	},

	{ &GPCRD0,	PORTD0_CTRL 	},
	{ &GPCRD1,	PORTD1_CTRL 	},
	{ &GPCRD2,	PORTD2_CTRL 	},
	{ &GPCRD3,	PORTD3_CTRL 	},
	{ &GPCRD4,	PORTD4_CTRL 	},
	{ &GPCRD5,	PORTD5_CTRL 	},
	{ &GPCRD6,	PORTD6_CTRL 	},
	{ &GPCRD7,	PORTD7_CTRL 	},

	{ &GPCRE0,	PORTE0_CTRL 	},
	{ &GPCRE1,	PORTE1_CTRL 	},
	{ &GPCRE2,	PORTE2_CTRL 	},
	{ &GPCRE3,	PORTE3_CTRL 	},
	{ &GPCRE4,	PORTE4_CTRL 	},
	{ &GPCRE5,	PORTE5_CTRL 	},
	{ &GPCRE6,	PORTE6_CTRL 	},
	{ &GPCRE7,	PORTE7_CTRL 	},

	{ &GPCRF0,	PORTF0_CTRL 	},
	{ &GPCRF1,	PORTF1_CTRL 	},
	{ &GPCRF2,	PORTF2_CTRL 	},
	{ &GPCRF3,	PORTF3_CTRL 	},
	{ &GPCRF4,	PORTF4_CTRL 	},
	{ &GPCRF5,	PORTF5_CTRL 	},
	{ &GPCRF6,	PORTF6_CTRL 	},
	{ &GPCRF7,	PORTF7_CTRL 	},

	{ &GPCRG0,	PORTG0_CTRL 	},
	{ &GPCRG1,	PORTG1_CTRL 	},
	{ &GPCRG2,	PORTG2_CTRL 	},
	//{ &GPCRG3,  PORTG3_CTRL	  },
	//{ &GPCRG4,  PORTG4_CTRL	  },
	//{ &GPCRG5,  PORTG5_CTRL	  },
	{ &GPCRG6,	PORTG6_CTRL 	},
	//{ &GPCRG7,  PORTG7_CTRL	  },

	{ &GPCRH0,	PORTH0_CTRL 	},
	{ &GPCRH1,	PORTH1_CTRL 	},
	{ &GPCRH2,	PORTH2_CTRL 	},
	{ &GPCRH3,	PORTH3_CTRL 	},
	{ &GPCRH4,	PORTH4_CTRL 	},
	{ &GPCRH5,	PORTH5_CTRL 	},
	{ &GPCRH6,	PORTH6_CTRL 	},
	{ &GPCRH7,	PORTH7_CTRL 	},

	{ &GPCRI0,	PORTI0_CTRL 	},
	{ &GPCRI1,	PORTI1_CTRL 	},
	{ &GPCRI2,	PORTI2_CTRL 	},
	{ &GPCRI3,	PORTI3_CTRL 	},
	{ &GPCRI4,	PORTI4_CTRL 	},
	{ &GPCRI5,	PORTI5_CTRL 	},
	{ &GPCRI6,	PORTI6_CTRL 	},
	{ &GPCRI7,	PORTI7_CTRL 	},

	{ &GPCRJ0,	PORTJ0_CTRL 	},
	{ &GPCRJ1,	PORTJ1_CTRL 	},
	//{ &GPCRJ2,  PORTJ2_CTRL	  },
	{ &GPCRJ3,	PORTJ3_CTRL 	},
	{ &GPCRJ4,	PORTJ4_CTRL 	},
	{ &GPCRJ5,	PORTJ5_CTRL 	},
	{ &GPCRJ6,	PORTJ6_CTRL 	},
	{ &GPCRJ7,	PORTJ7_CTRL 	},

	//{ &GPDRM,   PORTM_INIT	  },
	//{ &GPCRM0,  PORTM0_CTRL	  },
	//{ &GPCRM1,  PORTM1_CTRL	  },
	//{ &GPCRM2,  PORTM2_CTRL	  },
	//{ &GPCRM3,  PORTM3_CTRL	  },
	//{ &GPCRM4,  PORTM4_CTRL	  },
	//{ &GPCRM5,  PORTM5_CTRL	  },
	{ &GPCRM6,	PORTM6_CTRL 	},

#ifdef DEF_NO_INTERNAL_KEY_SCAN_FUNC
	{ &KSIFSELR, KSI_GPIO_MODE  },
	{ &KSOLFSELR,KSOL_GPIO_MODE },
	{ &KSOHFSELR,KSOH_GPIO_MODE },

	{ &GPDRK,   PORTK_INIT      },	/* Port K Data port Init */
	{ &GPDRL,   PORTL_INIT      },	/* Port L Data port Init */
	{ &GPDRN,   PORTN_INIT      },	/* Port N Data port Init */

	{ &GPCRK0,  PORTK0_CTRL     },
	{ &GPCRK1,  PORTK1_CTRL     },
	{ &GPCRK2,  PORTK2_CTRL     },
	{ &GPCRK3,  PORTK3_CTRL     },
	{ &GPCRK4,  PORTK4_CTRL     },
	{ &GPCRK5,  PORTK5_CTRL     },
	{ &GPCRK6,  PORTK6_CTRL     },
	{ &GPCRK7,  PORTK7_CTRL     },

	{ &GPCRL0,  PORTL0_CTRL     },
	{ &GPCRL1,  PORTL1_CTRL     },
	{ &GPCRL2,  PORTL2_CTRL     },
	{ &GPCRL3,  PORTL3_CTRL     },
	{ &GPCRL4,  PORTL4_CTRL     },
	{ &GPCRL5,  PORTL5_CTRL     },
	{ &GPCRL6,  PORTL6_CTRL     },
	{ &GPCRL7,  PORTL7_CTRL     },

	{ &GPCRN0,  PORTN0_CTRL     },
	{ &GPCRN1,  PORTN1_CTRL     },
	{ &GPCRN2,  PORTN2_CTRL     },
	{ &GPCRN3,  PORTN3_CTRL     },
	{ &GPCRN4,  PORTN4_CTRL     },
	//{ &GPCRN5,  PORTN5_CTRL     },	/* MX5 keep KBS mode for debug use */
	//{ &GPCRN6,  PORTN6_CTRL     },	/* MX6 keep KBS mode for debug use */
	//{ &GPCRN7,  PORTN7_CTRL     },	/* MX7 keep KBS mode for debug use */
#endif
};


void OEM_BOOTBLOCK BBK_InitGPIO(void)
{
	BYTE index;
	//	BYTE temp;
	//#ifdef GPIOVoltSelect_Support
	//	GCR19 = GCR19_Init;
	//	GCR20 = GCR20_Init;
	//	GCR21 = GCR21_Init;
	//	temp = GCR22;
	//	CLEAR_MASK(temp,BIT2+BIT3+BIT7);
	//	temp |= GCR22_Init;
	//	GCR22 = temp;     //Bit 0, Bit 1 and bit 4 ~ bit 6 reserve
	//#endif
	SET_MASK(GPOTD,BIT1);   //POWER BTN SET OPEN DRAIN OUT
	index=0x00;

	while (index<(sizeof(bbk_asInitGPIOReg)/sizeof(sInitGPIOReg)))
	{
		*bbk_asInitGPIOReg[index].reg=bbk_asInitGPIOReg[index].value;
		index++;
	}
}



