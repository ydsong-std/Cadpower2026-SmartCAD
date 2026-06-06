
#include "stdafx.h"
#include "CpAcInfo.h"
#include "RegIo.h"

#pragma comment(lib, "Version.lib")


//////////////////////////////////////////////////////////////////////////

//Autodesk Inventor Professional 11 - AutoCAD Mechanical 2007
//HKEY_LOCAL_MACHINE\SOFTWARE\Autodesk\AutoCAD\R17.0\ACAD-5013:409
//
//Autodesk Inventor Professional 11 - for Routed Systems - AutoCAD Mechanical 2007
//HKEY_LOCAL_MACHINE\SOFTWARE\Autodesk\AutoCAD\R17.0\ACAD-5014:409
//
//Autodesk Inventor Professional 11 - for Simulation - AutoCAD Mechanical 2007
//HKEY_LOCAL_MACHINE\SOFTWARE\Autodesk\AutoCAD\R17.0\ACAD-5015:409
//
//AutoCAD Mechanical 2007
//HKEY_LOCAL_MACHINE\SOFTWARE\Autodesk\AutoCAD\R17.0\ACAD-5005:409
//
//AutoCAD Mechanical 2006
//HKEY_LOCAL_MACHINE\SOFTWARE\Autodesk\AutoCAD\R16.2\ACAD-4005:409
//
//AutoCAD Mechanical 2005
//HKEY_LOCAL_MACHINE\SOFTWARE\Autodesk\AutoCAD\R16.1\ACAD-305:409
//
//Autodesk Building Systems 2007
//HKEY_LOCAL_MACHINE\SOFTWARE\Autodesk\AutoCAD\R17.0\ACAD-5006:409
//
//Autodesk Building Systems 2006
//HKEY_LOCAL_MACHINE\SOFTWARE\Autodesk\AutoCAD\R16.2\ACAD-4006:409
//
//Autodesk Building Systems 2005
//HKEY_LOCAL_MACHINE\SOFTWARE\Autodesk\AutoCAD\R16.1\ACAD-306:409
//
//Autodesk Civil 3D - Land Desktop Companion 2007
//HKEY_LOCAL_MACHINE\SOFTWARE\Autodesk\AutoCAD\R17.0\ACAD-5008:409
//
//Autodesk Civil 3D - Land Desktop Companion 2006
//HKEY_LOCAL_MACHINE\SOFTWARE\Autodesk\AutoCAD\R16.2\ACAD-4008:409
//
//Autodesk Civil 3D 2007
//HKEY_LOCAL_MACHINE\SOFTWARE\Autodesk\AutoCAD\R17.0\ACAD-5000:409
//
//Autodesk Civil 3D 2006
//HKEY_LOCAL_MACHINE\SOFTWARE\Autodesk\AutoCAD\R16.2\ACAD-4000:409
//
//Autodesk Civil Design 2005
//HKEY_LOCAL_MACHINE\SOFTWARE\Autodesk\AutoCAD\R16.1\ACAD-308:409\Add-Ons\Design
//
//AutoCAD Electrical 2007
//HKEY_LOCAL_MACHINE\SOFTWARE\Autodesk\AutoCAD\R17.0\ACAD-5007:409
//
//AutoCAD Electrical 2006
//HKEY_LOCAL_MACHINE\SOFTWARE\Autodesk\AutoCAD\R16.2\ACAD-4007:409
//
//AutoCAD Electrical 2005
//HKEY_LOCAL_MACHINE\SOFTWARE\Autodesk\AutoCAD\R16.1\ACAD-307:409

//////////////////////////////////////////////////////////////////////////




CpAcInfo::CpAcInfo()
{
	Init();
}

CpAcInfo::~CpAcInfo()
{
}

CpAcInfo::CpAcInfo(LPCTSTR lpszKey)				// SOFTWARE\Autodesk\AutoCAD LT\R11\ACLT-4001:409 
{
	Init();
	SetKey(lpszKey);
}

void CpAcInfo::Init()
{
	m_acMgr = CPX::eUnknown;
	m_acVer = CPX::vUnknown;
	m_acRel = CPX::rUnknown;
	m_acPrd = CPX::pUnknown;

	memset(m_szKey, 0, sizeof(m_szKey));
	memset(m_szRelease, 0, sizeof(m_szRelease));
	memset(m_szMgroup, 0, sizeof(m_szMgroup));
	memset(m_szProductId, 0, sizeof(m_szProductId));
	memset(m_szLocaleId, 0, sizeof(m_szLocaleId));
	memset(m_szProductName, 0, sizeof(m_szProductName));
	memset(m_szProductCode, 0, sizeof(m_szProductCode));
	memset(m_szSerialNumber, 0, sizeof(m_szSerialNumber));
	memset(m_szLocation, 0, sizeof(m_szLocation));
}

void CpAcInfo::Copy(const CpAcInfo& val)
{
	m_acMgr = val.m_acMgr;
	m_acVer = val.m_acVer;
	m_acRel = val.m_acRel;
	m_acPrd = val.m_acPrd;

	memcpy(m_szKey, val.m_szKey, sizeof(m_szKey));
	memcpy(m_szRelease, val.m_szRelease, sizeof(m_szRelease));
	memcpy(m_szMgroup, val.m_szMgroup, sizeof(m_szMgroup));
	memcpy(m_szProductId, val.m_szProductId, sizeof(m_szProductId));
	memcpy(m_szLocaleId, val.m_szLocaleId, sizeof(m_szLocaleId));
	memcpy(m_szProductName, val.m_szProductName, sizeof(m_szProductName));
	memcpy(m_szProductCode, val.m_szProductCode, sizeof(m_szProductCode));
	memcpy(m_szSerialNumber, val.m_szSerialNumber, sizeof(m_szSerialNumber));
	memcpy(m_szLocation, val.m_szLocation, sizeof(m_szLocation));
}

CpAcInfo& CpAcInfo::operator=(const CpAcInfo& val)
{
	Copy(val);
	return *this;
}

void CpAcInfo::SetKey(LPCTSTR lpszKey)
{
	// "\SOFTWARE\ITCKR\SmartCAD 13.0 Professional x64\13.0"
	if (lpszKey==NULL)	return;

	TCHAR *pRelease = NULL;			// SmartCAD 13.0 Professional x64
	TCHAR *pMgroup = NULL;			// 13.0

	// 레지스트리...
	TCHAR szTemp[_MAX_PATH] = {0};
	_tcscpy(m_szKey, lpszKey);	
	

	pMgroup = _tcsrchr(m_szKey, _T('\\'));		// "\13.0" 
	if (pMgroup)								// 
	{
		_tcsncpy(szTemp, m_szKey, pMgroup-m_szKey);		// sztemp = \SOFTWARE\ITCKR\SmartCAD 13.0 Professional x64
		pRelease = _tcsrchr(szTemp, _T('\\'));					// \SmartCAD 13.0 Professional x64
		if (pRelease)
			_tcscpy(m_szRelease, pRelease+1);					// R11

			//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
		RegKey rKey(lpszKey, HKEY_LOCAL_MACHINE, TRUE);
		if (HKEY(rKey)) {
			_tcscpy( m_szProductName, rKey.GetString(_T("Product")) );
			_tcscpy( m_szLocation, rKey.GetString(_T("InstallDir")) );
		}
	}

	FillAcInfo();
}

void CpAcInfo::FillAcInfo()
{
	m_acMgr = CPX::eACAD;
	m_acPrd = CPX::pCAD;	// AutoCAD Genereal...
	m_acVer = CPX::v2026;
	m_acRel = CPX::r26;
}


// AutoCAD 2000, 2000i, 2002 구분을 위한 함수...
bool CpAcInfo::GetExeVersion(LPCTSTR lpszFileName, LPTSTR lpszResult)
{
	TCHAR buf[_MAX_PATH] = {0};
	_tcscpy(buf, lpszFileName);

	LPVOID pvResourceData = NULL; // Allocate language structure
	DWORD dwHandle = 0;
	DWORD dwResourceSize = ::GetFileVersionInfoSize(buf, &dwHandle);
	VS_FIXEDFILEINFO *pFileinfo = NULL;
	if (dwResourceSize) 
	{
		pvResourceData = malloc(dwResourceSize * sizeof(TCHAR));	//-- by iknow... 2006.5.10 --//
		if (pvResourceData)
			if (::GetFileVersionInfo(buf, 0, dwResourceSize, pvResourceData) != FALSE) {
				UINT uiSize = 0;
				//	pFileinfo = new VS_FIXEDFILEINFO;
				VS_FIXEDFILEINFO temp;
				pFileinfo = &temp;
				if(::VerQueryValue(pvResourceData, _T("\\"), (LPVOID *)(&pFileinfo), &uiSize) != FALSE) {
					DWORD dwMS = pFileinfo->dwProductVersionMS;
					DWORD dwLS = pFileinfo->dwProductVersionLS;
					_stprintf(lpszResult, _T("%d.%d.%d.%d"), HIWORD(dwMS), LOWORD(dwMS), HIWORD(dwLS), LOWORD(dwLS));
					return true; 
				}
			}
			free(pvResourceData);
	}
	return false;
}
