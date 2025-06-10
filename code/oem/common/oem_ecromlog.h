/**
 * @copyright Copyright by Quanta Computer Inc.
 *
 * @file
 * @brief Header file for accessing the OEM EC (Embedded Controller) ROM log.
 *
 * This header provides definitions and declarations required to interface with
 * the EC's internal flash memory for logging and diagnostic purposes. It enables
 * OEM-specific access to the EC ROM log, facilitating retrieval and management
 * of log data stored within the embedded controller's internal flash.
 *
 * Usage of this file is restricted to authorized Quanta OEM firmware and tools.
 */

#ifndef OEM_ECROMLOG_H
#define OEM_ECROMLOG_H

//*****************************************************************************

/* The ITE 51366 internal SPI Flash Mapping Table
 * 0000:0000 - 0003:FFFF => EC Bin File
 * 0004:0000 - 0004:0FFF => EC shutdown code
 * 0004:1000 - 0004:1FFF => HP 25C1 battery changed feature
 */

/*-----------------------------------------------------------------------------
 * Parameter & Label Process Definition
 *---------------------------------------------------------------------------*/
#define SPIReadMode_0           0x00    // Read cycle
#define SPIReadMode_1           0x01    // Fast read cycle
#define SPIReadMode_2           0x02    // Fast read dual output
#define SPIReadMode_3           0x03    // Fast read dual input/output
#define SPIReadMode_4           0x04    // Fast read quad output
#define HSPI_RequestSelection_0 0x00    // Setting 0, 1, 2, 3, 4, 8, and 9
#define HSPI_RequestSelection_1 0x01    // Setting 6 and 7
#define HSPI_RequestSelection_2 0x02    // Setting 5
#define HSPI_RequestSelection_3 0x03    // Reserved
#define HSPI_RequestSelection_4 0x04    // Reserved
#define HSPI_RequestSelection_5 0x05    // Setting 10

#define SCEMINHW_01             0x01        // FSCE# Min High Width 1.5T
#define SCEMINHW_02             0x02        // FSCE# Min High Width 2.5T
#define SCEMINHW_03             0x03        // FSCE# Min High Width 3.5T
#define SCEMINHW_04             0x04        // FSCE# Min High Width 4.5T
#define SCEMINHW_05             0x05        // FSCE# Min High Width 5.5T
#define SCEMINHW_06             0x06        // FSCE# Min High Width 6.5T

#define SCEMINRHW_00            0x00        // FSCE# Min Read High Width Disable
#define SCEMINRHW_02            0x20        // FSCE# Min Read High Width 1.5T

#define SFDP_NO_QD              0x00        // SFDP no quad,no dual in out transmission
#define SFDP_QuadEnable         0x02        // SFDP Quad Enable
#define SFDP_DualIOEnable       0x80        // SFDP Dual In Out Enable

#define BatStorgeModeSignature      0xAA

#define StorgeEnterFromBatLow       0x1
#define StorgeEnterFromFACmd        0x2
#define StorgeEnterFromReEnter      0x3
#if (HP_LID_BAT_STORAGE_MODE)
	#define StorgeEnterFromLid    		0x4
#else
	#define StorgeEnterFromBat2ndCmd    0x4
#endif
#define StorgeEnterFromHotkey       0x5
#define ShipModeEnterFromFACmd		0x6
#define ShipModeEnterFromReEnter    0x7
#define StorgeStartFromCmd       	0x8
#define ShipModeEnterFromHotkey     0x9
#define ShipModeEnterFromBatLow    	0xb
//#define StorgeEnterFrom               0x6
//#define StorgeEnterFrom               0x7
//#define StorgeEnterFrom               0x8
//#define StorgeEnterFrom               0x9
//#define StorgeEnterFrom               0xa
//#define StorgeEnterFrom               0xb
//#define StorgeEnterFrom               0xc
//reserve 0x0e
//#define StorgeEnterFrom               0xe


#define StorgeExitFromLid           0x1
#define StorgeExitFromACIn          0x2
//#define StorgeExitFrom                0x3
//#define StorgeExitFrom                0x4
//#define StorgeExitFrom                0x5
//#define StorgeExitFrom                0x6
//#define StorgeExitFrom                0x7
//#define StorgeExitFrom                0x8
//#define StorgeExitFrom                0x9
#define StorgeExitFromRSOC	       	0xa
#define StorgeExitFrom              0xb
#define StorgeStopFromACIn          0xc
#define StorgeStopFromPwrBtn        0xd
#define StorgeExitFromUnknow        0xe
#define ShipStopFromPwrBtn        	0xf



//#if (EC_CODE_SIZE == EC_128KB)
//	#define ECLOG_ADDR                 0x01F800
//#else
#define ECLOG_ADDR                 0x03F000
//#endif



#define ECLOG_STORGEMODE_DATA_SIZE      0x20            //total 32 byte
#define ECLOG_STORGEMODE_START_POS      0x00

#define ECLOG_STORGEMODE_FLG         	ECLOG_STORGEMODE_START_POS+0x00             //AA : enter storge ,
#define ECLOG_STORGEMODE_QUENE_IDX      ECLOG_STORGEMODE_START_POS+0x01             //0 ~ 29
#define ECLOG_STORGEMODE_DATA_IDX       ECLOG_STORGEMODE_START_POS+0x02


#define ECLOG_OSMODE_DATA_SIZE          0x10            //total 16 byte
#define ECLOG_OSMODE_START_POS          0x30
#define ECLOG_OSMODE_FLG                ECLOG_OSMODE_START_POS+0x00             //AA : enter storge ,
#define ECLOG_PD_IC_UPDATE              ECLOG_OSMODE_START_POS+0x01             // 1: PD IC need to update
#define ECLOG_TOPSWAP_FLG               ECLOG_OSMODE_START_POS+0x02             //AA : enter storge ,
#define ECLOG_SKU_ID_FLG                ECLOG_OSMODE_START_POS+0x03				//5A : 6U SKU, 00: Non-6U SKU



//#if (EC_CODE_SIZE == EC_128KB)
//	#define ECSHDNCODE_LOG_ADDRH            0x01	/* 0x1F900 = 126K + 256 */
//	#define ECSHDNCODE_LOG_ADDR				0x01F900
//#else
#define ECSHDNCODE_LOG_ADDRH            0x03	/* 0x3F900 = 254K + 256 */
#define ECSHDNCODE_LOG_ADDR             0x03F900	/* 0x3F900 = 126K + 256 */
//#endif

#define ECSHDNCODE_LOG_ADDRM            0xF9	// Shutdown code range = 0x1F900 ~ 0x1FBFF
#define ECSHDNCODE_LOG_ADDRL            0x00	// Totally, 768-Byte with 32 * 3 per cycle
#define ECSHDNCODE_LOG_SIZE				(0x1FBFF - 0x1F900 + 1)
#define ECSHDNCODE_LOG_BLOCK_SIZE		256

#ifdef HP_25C1_BATTERY_CHANGED
	/*
	* From 25C1, BIOS/EC performs the Battery Changed Check to indicate the
	* original battery was replaced for users. BIOS/EC checks manufacture name
	* and CT label of battery pack.
	*
	* The data format
	* B[15:0] - battery CT Label
	* B[47:16] - battery manufacture
	*/
	//#if (EC_CODE_SIZE == EC_128KB)
	//	#define ECBAT1DATA_LOG_ADDR		0x01FC00	/* 0x01FC00 = 127K */
	//	#define ECBAT1DATA_LOG_SIZE		1024
	//#else
	#define ECBAT1DATA_LOG_ADDR			0x041000	/* 0x041C00 = 260K-264K */
	#define ECBAT1DATA_LOG_SIZE			4096
	//#endif
	#define ECBAT1DATA_LOG_BLOCK_SIZE	256
	#define K_ECBAT1DATA_PAGE			64
	#define K_ECBAT1DATA_SIZE			48
#endif


/*-----------------------------------------------------------------------------
 * Data Structure Prototype
 *---------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------
 * External Calling Prototype
 *---------------------------------------------------------------------------*/
//extern void set_spiflash_read_mode(UINT8 Mode);
extern void OEM_ShutDownCauseUpdate(void);
extern void OEM_ShutDownCauseReadBack(void);
extern void OEM_BatteryStorgeModeLogUpdate(UINT8 EraseAll, UINT8 EnterCause);
extern void CheckWakeFromBatStorageMode(void);
extern void OEM_BatteryStorgeModeLogClr(void);
extern void OEM_Update_PD_Check(void);
extern UINT8 Oem_Search_PD_Header(UINT8 Port_Num);

#if (EC_ROM_LOG_SUPPORT)
	extern void Oem_ReadECRomLog(void);
	extern void Oem_SaveECRomLog(void);
	extern void CheckSystemResumeSource(void);
#endif

#ifdef HP_25C1_BATTERY_CHANGED
	extern UINT8 CheckBatteryChanged(void);
	extern void GetBatteryChangedData(void);
	extern void SetBatteryChangedData(void);
#endif
//-----------------------------------------------------------------------------
#endif  //OEM_ECROMLOG_H
/*-----------------------------------------------------------------------------
 * End of OEM_ECROMLOG.H */
