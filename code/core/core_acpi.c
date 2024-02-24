/*
 * ****************************************************************************
 * core_acpi.c
 * ****************************************************************************
 */

/*
 * ****************************************************************************
 * Include all header file
 * ****************************************************************************
 */
#include "..\include.h"

/*-----------------------------------------------------------------------------
 * Local Parameter Process Definition
 *---------------------------------------------------------------------------*/
#define DEBUG_EC6266                FALSE

/*-----------------------------------------------------------------------------
 * Depends on parameter definition
 *---------------------------------------------------------------------------*/
#if (DEBUG_EC6266)
#define EC6266_RamDebug(x)          RamDebug(x)
#else
#define EC6266_RamDebug(x)          {}
#endif
//-----------------------------------------------------------------------------
/*
 * The function capture I/O port 62H  to debuging
 */
void Hook_62PortDebug(void)
{
	EC6266_RamDebug(0x62);
	EC6266_RamDebug(PM1Data);

#ifdef UART_DEBUG
	UartMsg_IO(0x62,PM1Data);
#endif
}

/*
 * The function capture I/O port 66H to debugging
 */
void Hook_66PortDebug(void)
{

	EC6266_RamDebug(0x66);
	EC6266_RamDebug(PM1Cmd);

#ifdef UART_DEBUG
	UartMsg_IO(0x66,PM1Cmd);
#endif
}

/**
 * ****************************************************************************
 * Process Command/Data received from System via the 2nd Host interface
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void service_acpi(void)
{
	if (IS_MASK_CLEAR(PM1STS, P_IBF)) {
		return;
	}
#if (EC_ACPI_ERR12_RETRY)
	u8ACPI_DebugTime_Start = 0;
	u8ACPI_DebugTime_Count = 0;
#endif /* (EC_ACPI_ERR12_RETRY) */

	/* Set Burst mode total time (2ms) */
	SetTotalBurstTime();
    /* Process Command/Data */
 	service_pci2f();
}

/**
 * ****************************************************************************
 * Process Command/Data received from System via the 2nd Host interface
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void service_pci2f(void)
{
	while(1)
	{
        if(IS_MASK_SET(PM1STS,P_IBF) )
        {
			/* Command port */
    		if ( PM1STS & P_C_D )
     		{
#if (EC_ACPI_DEBUG)
			if (PM1Step)
			{
				EC6266_RamDebug(0xBB);
				EC6266_RamDebug(PM1Cmd);
				EC6266_RamDebug(PM1Step);
				EC6266_RamDebug(PM1STS);
				EC6266_RamDebug(0xBB);
			}
#endif /*(EC_ACPI_DEBUG)*/
                /* Load command */
       			PM1Cmd  = PM1DI;
            	PM1Step =0x00;
			    if (PM1Cmd == 0x83)
			    {   /* burst disable */
				    ACPI_Cmd_83();
			    }
			    else if (PM1Cmd == 0x82)
			    {   /* burst enable */
				    ACPI_Cmd_82();
			    }
			    Hook_66PortDebug();
			    if (PM1Cmd == 0x80)
			    {
				    ACPI_Cmd_80();
			    }
			    else if (PM1Cmd == 0x81)
			    {
				    ACPI_Cmd_81();
			    }
			    else if (PM1Cmd == 0x84)
			    {
				    ACPI_Cmd_84();
			    }
			    else
			    {
				    //Core_66Port(PM1Cmd);
				    Hook_66Port(PM1Cmd);        /* Handle OEM command in oem_acpi */
			    }
      		}
      		else    /* Data port */
     		{
                /* Load data */
      			PM1Data = PM1DI;
                Hook_62PortDebug();

    			if (PM1Step!=0x00)
    			{
				    if (PM1Cmd == 0x82)
				    {
					    ACPI_Cmd_82Data();
				    }
				    else if (PM1Cmd == 0x83)
				    {
					    ACPI_Cmd_83Data();
				    }
				    else if (PM1Cmd == 0x80)
				    {
					    ACPI_Cmd_80Data();
				    }
				    else if (PM1Cmd == 0x81)
				    {
					    ACPI_Cmd_81Data();
				    }
				    else if (PM1Cmd == 0x84)
				    {
					    ACPI_Cmd_84Data();
				    }
				    else
				    {
					    // Core_62Port(PM1Cmd);
					    Hook_62Port(PM1Cmd);    /* Handle OEM command data in oem_acpi */
				    }
    				PM1Step--;
    			}
      		}

            if(IS_MASK_SET(PM1STS,BURST))
            {
                /* time-out */
                if(CheckBurstMode()==0x00)
                {
                    break;
                }
            }
            else
            {
                break;
            }
        }
        else
        {
            break;
        }
	}

	EnableAllInterrupt();

    if(IS_MASK_SET(PM1STS,P_IBF))
    {
  	    F_Service_PCI2 = 1;
    }
    else
    {
	    EnablePMCIBFInt();
    }
	Hook_ACPICommand();
}

/*
 * ****************************************************************************
 * Handle ACPI commands.
 * ****************************************************************************
 */
/**
 * ****************************************************************************
 * Handle ACPI command 80h.
 * Read Embedded Controller.
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void ACPI_Cmd_80(void)
{
	ACPI_Gen_Int(ACPI_CMD_SCI);
	PM1Step =0x01;
	if (IS_MASK_SET(u8Sys_Flag2,acpi_os)) // ACPI mode
	{
		if (IS_MASK_CLEAR(PM1STS,BURST)) // Non-burst mode
		{
			ECCheckBurstMode = 1;
		}
	}
}

/**
 * ****************************************************************************
 * Handle ACPI command 81h.
 * Write Embedded Controller.
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void ACPI_Cmd_81(void)
{
 	ACPI_Gen_Int(ACPI_CMD_SCI);
  	PM1Step =0x02;
	if (IS_MASK_SET(u8Sys_Flag2,acpi_os)) // ACPI mode
	{
		if (IS_MASK_CLEAR(PM1STS,BURST)) // Non-burst mode
		{
			ECCheckBurstMode = 1;
		}
	}
}

/**
 * ****************************************************************************
 * Handle ACPI command 82h.
 * Burst Enable Embedded Controller.
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void ACPI_Cmd_82(void)
{
    /* PM1STS.4 Set Burst mode flag */
	SET_MASK(PM1STS,BURST);
    /* Get Burst Acknowledge byte to send to Host. */
 	SendFromAcpi(0x90);
    ECCheckBurstMode = 1;
}

/**
 * ****************************************************************************
 * Handle ACPI command 83h.
 * Burst Disable Embedded Controller.
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void ACPI_Cmd_83(void)
{
 	/* PM1STS.4 Set Burst mode flag */
	CLEAR_MASK(PM1STS,BURST);
    /* Clear Burst bit in secondary Host interface status register. */
 	ACPI_Gen_Int(ACPI_CMD_SCI);
    ECCheckBurstMode = 0;
}

/**
 * ****************************************************************************
 * Handle ACPI command 84h.
 * Query Embedded Controller.
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void ACPI_Cmd_84(void)
{
	if (uEC_QEvent.SCI_Event_Out_Index != uEC_QEvent.SCI_Event_In_Index)
	{
		uEC_QEvent.SCI_Event = uEC_QEvent.SCI_Event_Buffer[uEC_QEvent.SCI_Event_Out_Index];
		uEC_QEvent.SCI_Event_Out_Index++;

		if (uEC_QEvent.SCI_Event_Out_Index >= EVENT_BUFFER_SIZE)
		{
			uEC_QEvent.SCI_Event_Out_Index = 0;
		}

		if (uEC_QEvent.SCI_Event_Out_Index == uEC_QEvent.SCI_Event_In_Index)
		{
			CLEAR_MASK(PM1STS,SCIEVT);
		}
        SendFromAcpi(uEC_QEvent.SCI_Event);
		uEC_QEvent.SCI_Event = 0x00;
    }
    else
    {
        CLEAR_MASK(PM1STS, SCIEVT);
    }
}

/**
 * ****************************************************************************
 * Handle ACPI command 92h.
 * Oem function of reading EC external ram
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void ACPI_Cmd_92(void)

{
	PM1Step = 0x02;
}

/**PM1Step
 * ****************************************************************************
 * Handle ACPI command 93h.
 * Oem function of writing EC external ram
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void ACPI_Cmd_93(void)

{
	PM1Step =0x03;
}

void ACPI_Cmd_BB(void)
{
#ifdef BBK_PROTECT_SUPPORT
	if (IS_MASK_SET(u8Sys_Model,bbk_lock_en))
	{
		CLEAR_MASK(u8Sys_Model,bbk_wait_unlock);
	}
#endif
}
/**
 * ****************************************************************************
 * Handle ACPI command DCh.
 * EC flash utility
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void ACPI_Cmd_DC(void)
{
    HINSTC2 = (BIT4 + BIT5);
	Fan1FullOn();                // for 8500
	Fan2FullOn();
	ITE_Flash_Utility();
}

/**
 * ****************************************************************************
 * Handle ACPI command F0h.
 * Keyboard matrix utility
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void ACPI_Cmd_F0(void)
{
	KeyScanACK = KU_ACK_Start;
}

/**
 * ****************************************************************************
 * Handle ACPI command data.
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void SendFromAcpi(BYTE ecdata)
{
	PM1DO = ecdata;
 	ACPI_Gen_Int(ACPI_CMD_SCI);
    EC6266_RamDebug(0x63);
    EC6266_RamDebug(ecdata);
}

/**
 * ****************************************************************************
 * Handle the data of ACPI command 80
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void ACPI_Cmd_80Data(void)
{
	if (PM1Step == 1)
	{
		SendFromAcpi(Hook_ReadMapECSpace(PM1Data));
	}
}

/**
 * ****************************************************************************
 * Handle the data of ACPI command 81
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void ACPI_Cmd_81Data(void)
{
 	ACPI_Gen_Int(ACPI_CMD_SCI);
  	if (PM1Step == 2)
	{
     	PM1Data1=PM1Data;
	}
	else if(PM1Step == 1)
	{
		Hook_WriteMapECSpace(PM1Data1,PM1Data);
        ECCheckBurstMode = 0;
 	}
}

/**
 * ****************************************************************************
 * Handle the data of ACPI command 82
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void ACPI_Cmd_82Data(void)

{

}

/**
 * ****************************************************************************
 * Handle the data of ACPI command 83
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void ACPI_Cmd_83Data(void)

{

}

/**
 * ****************************************************************************
 * Handle the data of ACPI command 84
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void ACPI_Cmd_84Data(void)

{

}

/**
 * ****************************************************************************
 * Handle the data of ACPI command 92
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void ACPI_Cmd_92Data(void)
{
	switch(PM1Step)
	{
		case 2:
            /* address high */
			PM1Data1=PM1Data;
			break;

		case 1:
			Read_External_Ram();
			break;

		default:
			break;
	}
}

/**
 * ****************************************************************************
 * Handle the data of ACPI command 93
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void ACPI_Cmd_93Data(void)
{
	switch(PM1Step)
    {
    case 0x03 :
        /* address high */
   		PM1Data2=PM1Data;
        break;
    case 0x02 :
        /* address low */
      	PM1Data1=PM1Data;
        break;
    case 0x01 :
		/*
		 * Mask for WPCU can't run by 93h data
		 */
        Write_External_Ram();
        break;
    }
}

void ACPI_Cmd_97Data(void)
{
	if (PM1Step == 1)
	{
		switch (PM1Data)
		{
		case 0x01:
			break;

		case 0x02:
			break;

		case 0x03:
			break;

		case 0x04:
			SET_MASK(u8KBLed_Event,TP_work_onoff);
			CLEAR_MASK(u8KBLed_Event,KB_BL_OFF_BY_Timeout);
			u8KBLed_Timer= 0;
			break;

		case 0x05:
			CLEAR_MASK(u8KBLed_Event,TP_work_onoff);
			break;

		default:
			break;
		}
	}
}

/**
 * ****************************************************************************
 * Read external ram Space
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void Read_External_Ram()
{
    BYTE *Tmp_XPntr;

    if(((PM1Data1<<8)+PM1Data) < 0x1000)
    {
        Tmp_XPntr=(BYTE *)((PM1Data1<<8)+PM1Data+EC_RAMBase);
    }
    else
    {
		Tmp_XPntr=(BYTE *)((PM1Data1<<8)+PM1Data+EC_Register_Base_Address);
	}

    PM1DO = *Tmp_XPntr;
}

/**
 * ****************************************************************************
 * Write external ram Space
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void Write_External_Ram()
{
    BYTE *Tmp_XPntr;

    if(((PM1Data2<<8)+PM1Data1) < 0x1000)
    {
        Tmp_XPntr=(BYTE *)((PM1Data2<<8)+PM1Data1+EC_RAMBase);
    }
    else
    {
		Tmp_XPntr=(BYTE *)((PM1Data2<<8)+PM1Data1+EC_Register_Base_Address);
	}

    *Tmp_XPntr=PM1Data;
}

/**
 * ****************************************************************************
 * Burst mode or normal mode
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
BYTE CheckBurstMode(void)
{
    /* wait input buffer full */
	while(IS_MASK_CLEAR(PM1STS,P_IBF))
	{
        /* time out */
        if(BurstModeInstructionDelay==0)
        {
#if (EC_ACPI_ERR12_RETRY)
			if (IS_MASK_SET(PM1STS,BURST) && (!u8ACPI_DebugTime_Start))
			{
				u8ACPI_DebugTime_Start = TRUE;
				u8ACPI_DebugTime_Count = 0;
			}
#endif /* (EC_ACPI_ERR12_RETRY) */
#if (EC_ACPI_DEBUG)
			if (IS_MASK_SET(PM1STS,BURST))
			{
				EC6266_RamDebug(0xCC);
				EC6266_RamDebug(0x11);
			}
#endif /* (EC_ACPI_DEBUG) */
		    CLEAR_MASK(PM1STS,BURST);
	        ACPI_Gen_Int(ACPI_CMD_SCI);
            ECCheckBurstMode = 0;
			return(0);
        }
        else
        {
            BurstModeInstructionDelay--;
            /* Delay 15.26 us */
            WNCKR = 0x00;
        }
	}
	return(1);
}

/**
 * ****************************************************************************
 * Set Burst mode total time (2ms)
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void SetTotalBurstTime(void)
{
    DisableAllInterrupt();
    BurstModeInstructionDelay = 140;
}

/**
 * ****************************************************************************
 * Generate an SCI interrupt.
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
void ACPI_Gen_Int(BYTE Qevent)
{
	if (Qevent == QeventSCI) {
		DisableAllInterrupt();
	}
	Hook_SCION();
	/* Delay 15.26 us */
	WNCKR = 0x00;
	WNCKR = 0x00;
	Hook_SCIOFF();
	if (Qevent == QeventSCI) {
		EnableAllInterrupt();
	}
}

#if 0 /* use ACPI_Cnd_8x ... */
/**
 * ****************************************************************************
 * The function of processing 62 port data
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
BYTE Core_62Port(BYTE p_PM1Cmd)
{
    if (p_PM1Cmd == 0x80)
    {
         if (PM1Step == 1)
        {
            SendFromAcpi(Hook_ReadMapECSpace(PM1Data));
            ECCheckBurstMode = 0;
        }
        return FALSE;
    }

    if (p_PM1Cmd == 0x81)
    {
        ACPI_Gen_Int(ACPI_CMD_SCI);
        if (PM1Step == 2)
        {
            PM1Data1 = PM1Data;
        }
        else if (PM1Step == 1)
        {
            Hook_WriteMapECSpace(PM1Data1, PM1Data);
            ECCheckBurstMode = 0;
        }
        return FALSE;
    }

    if (p_PM1Cmd == 0x82)
    {
        return FALSE;
    }

    if (p_PM1Cmd == 0x83)
    {
        return FALSE;
    }

    if (p_PM1Cmd == 0x84)
    {
        return FALSE;
    }

    return TRUE;
#if 0
    switch(p_PM1Cmd)
    {
        case 0x80:
        ACPI_Cmd_80Data();
	    break;

		case 0x81:
        ACPI_Cmd_81Data();
	    break;

        case 0x82:
        ACPI_Cmd_82Data();
	    break;

		case 0x83:
        ACPI_Cmd_83Data();
	    break;

        case 0x84:
        ACPI_Cmd_84Data();
	    break;

        case 0x92:
        ACPI_Cmd_92Data();
        break;

        case 0x93:
        ACPI_Cmd_93Data();
        break;

		default:
	    break;
    }
#endif
}
#endif /* use ACPI_Cnd_8x ... */

#if 0 /* use ACPI_Cnd_8x ... */
/**
 * ****************************************************************************
 * The function of processing 66 port command.
 *
 * @return
 *
 * @parameter
 *
 * @note
 *
 * ****************************************************************************
 */
BYTE Core_66Port(BYTE p_PM1Cmd)
{
    if (p_PM1Cmd == 0x80)
    {
        ACPI_Gen_Int(ACPI_CMD_SCI);
        PM1Step = 0x01;
        return FALSE;
    }

    if (p_PM1Cmd == 0x81)
    {
        ACPI_Gen_Int(ACPI_CMD_SCI);
        PM1Step = 0x02;
        return FALSE;
    }

    if (p_PM1Cmd == 0x82)
    {
        /* PM1STS.4 Set Burst mode flag */
        SET_MASK(PM1STS,BURST);
        /* Get Burst Acknowledge byte to send to Host. */
        SendFromAcpi(0x90);
        return FALSE;
    }

    if (p_PM1Cmd == 0x83)
    {
        /* PM1STS.4 Set Burst mode flag */
        CLEAR_MASK(PM1STS,BURST);
        /* Clear Burst bit in secondary Host interface status register. */
        ACPI_Gen_Int(ACPI_CMD_SCI);
        return FALSE;
    }

    if (p_PM1Cmd == 0x84)
    {
        SendFromAcpi(uEC_QEvent.SCI_Event);
        CLEAR_MASK(PM1STS, SCIEVT);
        uEC_QEvent.SCI_Event = 0x00;
        return FALSE;
    }

    if (p_PM1Cmd == 0xDC)
    {
        ITE_Flash_Utility();
        return FALSE;
    }
    return TRUE;
#if 0
    switch(p_PM1Cmd)
    {
        case 0x80:
        ACPI_Cmd_80();
	    break;

		case 0x81:
        ACPI_Cmd_81();
	    break;

        case 0x82:
        ACPI_Cmd_82();
	    break;

		case 0x83:
        ACPI_Cmd_83();
	    break;

        case 0x84:
        ACPI_Cmd_84();
	    break;

        case 0x92:
        ACPI_Cmd_92();
        break;

        case 0x93:
        ACPI_Cmd_93();
        break;

        case 0xDC:
        ACPI_Cmd_DC();
        break;

        case 0xF0:
        ACPI_Cmd_F0();
        break;

		default:
	    break;
    }
#endif
}
#endif /* use ACPI_Cnd_8x ... */


