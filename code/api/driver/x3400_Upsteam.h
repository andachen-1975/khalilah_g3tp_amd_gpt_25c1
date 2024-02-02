//-----------------------------------------------------------------------------
// (34xxh) UPSTEAM DATA
//-----------------------------------------------------------------------------

#if EC_Chip_IT513xx //{

#define UPSTREAM_DATA                              \
	SD_Ptr_vuchar_8(EC_Register_Base_Address + \
			0x3400) // 80 bytes UPSTREAM_DATA buffer
#define UPSTREAM_DATA_Size 80

#endif // } EC_Chip_IT513xx