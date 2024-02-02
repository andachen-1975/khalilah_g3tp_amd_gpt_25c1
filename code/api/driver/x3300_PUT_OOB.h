//-----------------------------------------------------------------------------
// (33xxh) PUT_PC DATA , PUT_OOB DATA
//-----------------------------------------------------------------------------

#if EC_Chip_IT513xx //{


#define PUT_PC_DATA                                \
	SD_Ptr_vuchar_8(EC_Register_Base_Address + \
			0x3300) // 64 bytes PUT_PC_DATA buffer
#define PUT_PC_DATA_Size 64

#define PUT_OOB_DATA                               \
	SD_Ptr_vuchar_8(EC_Register_Base_Address + \
			0x3380) // 80 bytes PUT_OOB_DATA buffer
#define PUT_OOB_DATA_Size 80

#endif // } EC_Chip_IT513xx
///////////////////////////////////////////////////////////////////////////////