/*
 * ****************************************************************************
 * (12xxh) EC Access to ost Controlled Modules (EC2I Bridge)
 * ****************************************************************************
 */
#if EC_Chip_IT513xx //{

	/* Indirect Host I/O Address */
	#define IHIOA ECReg(EC_Register_Base_Address + 0x1200)

	/* Indirect Host Data */
	#define IHD ECReg(EC_Register_Base_Address + 0x1201)

	/* Lock Super I/O Host Access */
	//#define LSIOHA ECReg(EC_Register_Base_Address + 0x1202)
	//#define LKCFG BIT(0)
	/* Super I/O Access Lock Violation */
	//#define SIOLV ECReg(EC_Register_Base_Address + 0x1203)

	/* EC to I-Bus Modules Access Enable */
	#define IBMAE ECReg(EC_Register_Base_Address + 0x1204)
	//----------------------------------------------------------------------------
	#define IBMAE_SWUCAE BIT(2) /*(R/W) Mobile System Wake-Up Control Access Enable */
	#define IBMAE_RTCAE BIT(1)  /*(R/W) Real-Time Clock(RTC) EC access Enable*/
	#define IBMAE_CFGAE BIT(0)  /*(R/W) PNPCFG Register EC Access Enable */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* I-Bus Control */
	#define IBCTL ECReg(EC_Register_Base_Address + 0x1205)
	//----------------------------------------------------------------------------
	#define IBCTL_CWIB BIT(2) /*(R) EC Write to I-Bus */
	#define IBCTL_CRIB BIT(1) /*(R/W) EC Read from I-Bus */
	#define IBCTL_CSAE BIT(0) /*(R/W) EC to I-Bus Access Enabled */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
	/* EC to I-Bus Modules Access Enable Register */
	#define SWUCAE BIT(2) /* Mobile System Wake-Up Control Access Enable */
	#define RTCAE BIT(1)  /*Real-Time Clock(RTC) EC access Enable*/
	#define CFGAE BIT(0) /* PNPCFG Register EC Access Enable */

	/* I-Bus Control Register */
	#define CWIB BIT(2) /* EC Write to I-Bus */
	#define CRIB BIT(1) /* EC Read from I-Bus */
	#define CSAE BIT(0) /* EC to I-Bus Access Enabled */
	/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

#endif // } EC_Chip_IT513xx