#pragma once


#define AcInfoPtr GetAcInformation()

inline CpAcInfo* GetAcInformation()
{
	static CpAcInfo _AcInfo;
	static BOOL _bInitialized = FALSE;

	if (!_bInitialized)
	{
		LPCTSTR pRegKey = NULL;
#if (defined(_ACR19)||defined(_ACR23))
		pRegKey = acdbHostApplicationServices()->getMachineRegistryProductRootKey();
#else
		pRegKey = acrxProductKey();
#endif

		_AcInfo.SetKey(pRegKey); 
		_bInitialized = TRUE;
	}
	return &_AcInfo; 
}

inline CPX::AcMgr AcInfoMgroup()	{ return GetAcInformation()->AcMgroup(); }		// eACAD, eACLT, eAOEM,
inline CPX::AcPrd AcInfoProduct()	{ return GetAcInformation()->AcProduct(); }		// pCAD, pADT, pMAP, pLDT,
inline CPX::AcVer AcInfoVersion()	{ return GetAcInformation()->AcVersion(); }		// v2004, v2005, v2006, 
inline CPX::AcRel AcInfoRelease()	{ return GetAcInformation()->AcRelease(); }		// r15, r16, r17

																					// (ACLT-4001:409)..16.0
inline CString AcInfoReleaseStr()	{ return GetAcInformation()->ReleaseStr(); }	// R11, R16.0.....
inline CString AcInfoMgroupStr()	{ return GetAcInformation()->MgroupStr(); }		// ACAD, ACLT, ACADLT
inline CString AcInfoProductId()	{ return GetAcInformation()->ProductId(); }		// 4001
inline CString AcInfoLocaleId()		{ return GetAcInformation()->LocaleId(); }		// 409

inline CString AcInfoProductName()	{ return GetAcInformation()->ProductName(); }	// AutoCAD LT 2006
inline CString AcInfoProductCode()	{ return GetAcInformation()->ProductCode(); }	// {5783F2D7-0134-0409-0000-0060B0CE6BBA}
inline CString AcInfoSerialNumber()	{ return GetAcInformation()->SerialNumber(); }	// 000-00000000
inline CString AcInfoLocation()		{ return GetAcInformation()->Location(); }		// C:\Program Files\AutoCAD LT 2006



