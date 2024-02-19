/*
 * TITLE: OEM_6A6E.C - power channel #3 (PORT6A/6E) control function code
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

/*
 * Local Parameter Process Definition
 */
#define DEBUG_EC6A6E            FALSE

/*
 * Depends on parameter definition
 */
#if (DEBUG_EC6A6E)
#define EC6A6E_RamDebug(x)      RamDebug(x)
#else
#define EC6A6E_RamDebug(x)      {}
#endif

/*
 * Send data to host via PMC #3
 */
void PMC3Output(UINT8 value)
{
	PM3DO = value;
}

/*
 * Set data byte count of host command
 */
void PMC3SetDataCounter(UINT8 cunt)
{
	PM3DataCount = cunt;
}

/*
 * Process PMC3 command 60 : Write PECI_Stress_Buf[];
 */
void PMC3_Cmd_60(void)
{
#ifdef PECI_SUPPORT
	PMC3SetDataCounter(BufferLength);
#endif
}

/*
 * Process PMC3 command 61 : Read PECI_Stress_Buf[];
 */
void PMC3_Cmd_61(void)
{
#ifdef PECI_SUPPORT
	PECI_PSTReadBuffer();
#endif
}

/*
 * Process PMC3 command 62 : Execute PECI Stress
 */
void PMC3_Cmd_62(void)
{
#ifdef PECI_SUPPORT
	PECI_PSTIssueCmd();
#endif
}

/*
 * Process PMC3 command 63 : Enable PECI Stress command
 */
void PMC3_Cmd_63(void)
{
#ifdef PECI_SUPPORT
	/*
	 *
	 */
	PECI_PSTEndCmd();
#endif
}

/*
 * Process PMC3 command 64 : Read Status of PECI Stress
 */
void PMC3_Cmd_64(void)
{
#ifdef PECI_SUPPORT
	PECI_PSTReadStatus();
#endif
}

/*
 * Process PMC3 command 65 : Read Error Count of PECI Stress
 */
void PMC3_Cmd_65(void)
{
#ifdef PECI_SUPPORT
	PECI_PSTReadErrorCount();
#endif
}

/*
 * Process PMC3 command 66
 */
void PMC3_Cmd_66(void)
{
}

/*
 * Process PMC3 command 67
 */
void PMC3_Cmd_67(void)
{
}

/*
 * Process PMC3 command 68
 */
void PMC3_Cmd_68(void)
{
}

/*
 * Process PMC3 command 69
 */
void PMC3_Cmd_69(void)
{
}

/*
 * Process PMC3 command 6A
 */
void PMC3_Cmd_6A(void)
{
}

/*
 * Process PMC3 command 6B
 */
void PMC3_Cmd_6B(void)
{
}

/*
 * Process PMC3 command 6C
 */
void PMC3_Cmd_6C(void)
{
}

/*
 * Process PMC3 command 6D
 */
void PMC3_Cmd_6D(void)
{
}

/*
 * Process PMC3 command 6E
 */
void PMC3_Cmd_6E(void)
{
}

/*
 * Process PMC3 command 6F
 */
void PMC3_Cmd_6F(void)
{
}

/*
 * Process PMC3 data 60 : Write data to PECI_PSTWriteBuffer
 */
void PMC3_Data_60(void)
{
#ifdef PECI_SUPPORT
	PECI_PSTWriteBuffer();
#endif
}

/*
 * Process PMC3 data 61
 */
void PMC3_Data_61(void)
{
}

/*
 * Process PMC3 data 62
 */
void PMC3_Data_62(void)
{
}

/*
 * Process PMC3 data 63
 */
void PMC3_Data_63(void)
{
}

/*
 * Process PMC3 data 64
 */
void PMC3_Data_64(void)
{
}

/*
 * Process PMC3 data 65
 */
void PMC3_Data_65(void)
{
}

/*
 * Process PMC3 data 66
 */
void PMC3_Data_66(void)
{
}

/*
 * Process PMC3 data 67
 */
void PMC3_Data_67(void)
{
}

/*
 * Process PMC3 data 68
 */
void PMC3_Data_68(void)
{
}

/*
 * Process PMC3 data 69
 */
void PMC3_Data_69(void)
{
}

/*
 * Process PMC3 data 6A
 */
void PMC3_Data_6A(void)
{
}

/*
 * Process PMC3 data 6B
 */
void PMC3_Data_6B(void)
{
}

/*
 * Process PMC3 data 6C
 */
void PMC3_Data_6C(void)
{
}

/*
 * Process PMC3 data 6D
 */
void PMC3_Data_6D(void)
{
}

/*
 * Process PMC3 data 6E
 */
void PMC3_Data_6E(void)
{
}

/*
 * Process PMC3 data 6F
 */
void PMC3_Data_6F(void)
{
}

/*
 * The function of PMC3 command port
 */
void Hook_PMC3CmdPort(UINT8 PMC3Cmd)
{
	switch (PMC3Cmd)
	{
	case 0x60:
		PMC3_Cmd_60();
		break;

	case 0x61:
		PMC3_Cmd_61();
		break;

	case 0x62:
		PMC3_Cmd_62();
		break;

	case 0x63:
		PMC3_Cmd_63();
		break;

	case 0x64:
		PMC3_Cmd_64();
		break;

	case 0x65:
		PMC3_Cmd_65();
		break;

	case 0x66:
		PMC3_Cmd_66();
		break;

	case 0x67:
		PMC3_Cmd_67();
		break;

	case 0x68:
		PMC3_Cmd_68();
		break;

	case 0x69:
		PMC3_Cmd_69();
		break;

	case 0x6A:
		PMC3_Cmd_6A();
		break;

	case 0x6B:
		PMC3_Cmd_6B();
		break;

	case 0x6C:
		PMC3_Cmd_6C();
		break;

	case 0x6D:
		PMC3_Cmd_6D();
		break;

	case 0x6E:
		PMC3_Cmd_6E();
		break;

	case 0x6F:
		PMC3_Cmd_6F();
		break;

	default:
		break;
	}
}

/*
 * The function of PMC3 data port
 * PM3DataCount !=0x00 is necessary
 */
void Hook_PMC3DatPort(UINT8 pPM3Data)
{
	switch (pPM3Data)
	{
	case 0x60:
		PMC3_Data_60();
		break;

	case 0x61:
		PMC3_Data_61();
		break;

	case 0x62:
		PMC3_Data_62();
		break;

	case 0x63:
		PMC3_Data_63();
		break;

	case 0x64:
		PMC3_Data_64();
		break;

	case 0x65:
		PMC3_Data_65();
		break;

	case 0x66:
		PMC3_Data_66();
		break;

	case 0x67:
		PMC3_Data_67();
		break;

	case 0x68:
		PMC3_Data_68();
		break;

	case 0x69:
		PMC3_Data_69();
		break;

	case 0x6A:
		PMC3_Data_6A();
		break;

	case 0x6B:
		PMC3_Data_6B();
		break;

	case 0x6C:
		PMC3_Data_6C();
		break;

	case 0x6D:
		PMC3_Data_6D();
		break;

	case 0x6E:
		PMC3_Data_6E();
		break;

	case 0x6F:
		PMC3_Data_6F();
		break;

	default:
		break;
	}
}

/*
 * Process Command/Data received from System via PMC3 interface
 */
void service_pci4(void)
{
    if (IS_MASK_CLEAR(PM3STS,P_IBF))
	{
		return;
	}

    if (PM3STS & P_C_D)
	{
		/*
		 * Command port
		 */
		PM3Cmd  = PM3DI;    		/* Load command */
		EnablePMC3IBFInt();
		PMC3SetDataCounter(0x00);
		Hook_PMC3CmdPort(PM3Cmd);   /* Handle command */
	}
	else
	{
		/*
		 * Data port
		 */
		PM3Data = PM3DI;
		EnablePMC3IBFInt();
		if (PM3DataCount!=0x00)
		{
			Hook_PMC3DatPort(PM3Cmd);  	/* Handle command data */
			PM3DataCount--;
		}
	}
}

