/*
 * ****************************************************************************
 * core_acpi.h
 * ****************************************************************************
 */

#ifndef CORE_ACPI_H
#define CORE_ACPI_H

/*
 * ****************************************************************************
 * definition
 * ****************************************************************************
 */
#define ACPICmdSCI 0x00
#define QeventSCI 0x01

#define EVENT_BUFFER_SIZE   9
#define PENDING_BUFFER      8

/*
 * ****************************************************************************
 * function prototype
 * ****************************************************************************
 */
extern void service_acpi(void);
extern void service_pci2f(void);
extern void Read_External_Ram(void);
extern void Write_External_Ram(void);
extern void SendFromAcpi(BYTE ecdata);
extern BYTE CheckBurstMode(void);
extern void SetTotalBurstTime(void);
extern void ACPI_Gen_Int(BYTE Qevent);
extern void Core_62Port(BYTE p_PM1Data);
extern void Core_66Port(BYTE p_PM1Cmd);

extern void ACPI_Cmd_80(void);
extern void ACPI_Cmd_81(void);
extern void ACPI_Cmd_82(void);
extern void ACPI_Cmd_83(void);
extern void ACPI_Cmd_84(void);
extern void ACPI_Cmd_92(void);
extern void ACPI_Cmd_93(void);
extern void ACPI_Cmd_DC(void);
extern void ACPI_Cmd_F0(void);
extern void ACPI_Cmd_BB(void);
extern void ACPI_Cmd_92Data(void);
extern void ACPI_Cmd_93Data(void);
extern void ACPI_Cmd_97Data(void);
extern void ACPI_Cmd_80Data(void);
extern void ACPI_Cmd_81Data(void);
extern void ACPI_Cmd_82Data(void);
extern void ACPI_Cmd_83Data(void);
extern void ACPI_Cmd_84Data(void);


#endif
