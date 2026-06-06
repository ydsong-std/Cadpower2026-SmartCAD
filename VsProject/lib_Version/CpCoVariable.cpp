/////////////////////////////////////////////////////////////////////////////
//
//	CpCoVariable.cpp - implementation of the 'CpCoVariable' class.
//		- made by lado - 2002/08/02
//		- ASCII version
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CpCoVariable.h"
#include "CpRegVar.h"



#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

bool CpCoVariable::m_bIntoFile = false;
TCHAR CpCoVariable::m_szINIFile[_MAX_PATH] = {0};



//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpCoVariable::CpCoVariable()
{
//	strcpy(m_szTempRegPath, m_szRegPath);

	m_pszName = NULL;
	m_eType = VTNONE;
	m_pValue = NULL;
}

CpCoVariable::CpCoVariable(const TCHAR* pszName, bool bInProfile)
{
//-- by iknow... 2005.7.5 --//
	memset(m_szSubPath, 0, sizeof(m_szSubPath));
	//strcpy(m_szSubPath, "");
	//if (bInProfile)
	//	strcpy(m_szProfile, "(default)");
	//else 
	//	strcpy(m_szProfile, "");

	const TCHAR* pos = _tcsrchr(pszName, _T('\\'));		//-- by iknow... 2006.4.3 --//
	if (pos) {
		m_pszName = _tcsdup(pos+1);
		if (pos != pszName) {
			if (pszName[0] != _T('\\')) _tcscat(m_szSubPath, _T("\\"));
			_tcsncat(m_szSubPath, pszName, pos-pszName);
			_tcscat(m_szSubPath, _T("\0"));
		}
	} else m_pszName = _tcsdup(pszName);

	m_eType = VTNONE;
	m_pValue = NULL;
	Read();
}

CpCoVariable::CpCoVariable(const TCHAR* pszName, const TCHAR* pszProfile)
{
//-- by iknow... 2005.7.5 --//
	memset(m_szSubPath, 0, sizeof(m_szSubPath));
//	strcpy(m_szSubPath, "");
//	strcpy(m_szProfile, pszProfile);

	const TCHAR* pos = _tcsrchr(pszName, _T('\\'));		//-- by iknow... 2006.4.3 --//
	if (pos) {
		m_pszName = _tcsdup(pos+1);
		if (pos != pszName) {
			if (pszName[0] != _T('\\')) _tcscat(m_szSubPath, _T("\\"));
			_tcsncat(m_szSubPath, pszName, pos-pszName);
			_tcscat(m_szSubPath, _T("\0"));
		}
	} else m_pszName = _tcsdup(pszName);

	m_eType = VTNONE;
	m_pValue = NULL;
	Read();
}

CpCoVariable::CpCoVariable(const CpCoVariable& var)
{
	_tcscpy(m_szSubPath, var.m_szSubPath);
//	strcpy(m_szProfile, var.m_szProfile);

	m_pszName = _tcsdup(var.m_pszName);
	m_eType = var.m_eType;
	switch (var.m_eType) {
	case VTINT:
		m_pValue = malloc(sizeof(int));
		::memcpy(m_pValue, var.m_pValue, sizeof(int));
	//	*m_pValue = *(var.m_pValue);
		break;
	case VTDOUBLE:
		m_pValue = malloc(sizeof(double));
		::memcpy(m_pValue, var.m_pValue, sizeof(double));
	//	*m_pValue = *(var.m_pValue);
		break;
	case VTSTRING:
		m_pValue = (void*)_tcsdup((TCHAR*)var.m_pValue);
		break;
	}
	Read();
}

CpCoVariable::~CpCoVariable()
{
	if (m_pszName) free(m_pszName);
	if (m_pValue) free(m_pValue);
}

CpCoVariable& CpCoVariable::operator=(const CpCoVariable& var)
{
	if (&var == this) return *this;
	if (m_pValue) free(m_pValue);

	_tcscpy(m_szSubPath, var.m_szSubPath);
//	strcpy(m_szProfile, var.m_szProfile);

	m_eType = var.m_eType;
	switch (var.m_eType) {
	case VTINT:
		m_pValue = malloc(sizeof(int));
		::memcpy(m_pValue, var.m_pValue, sizeof(int));
	//	*m_pValue = *(var.m_pValue);
		break;
	case VTDOUBLE:
		m_pValue = malloc(sizeof(double));
		::memcpy(m_pValue, var.m_pValue, sizeof(double));
	//	*m_pValue = *(var.m_pValue);
		break;
	case VTSTRING:
		m_pValue = (void*)_tcsdup((TCHAR*)var.m_pValue);
		break;
	}
	Read();

	return *this;
}

CpCoVariable& CpCoVariable::operator=(const int& var)
{
	m_eType = VTINT;
	if (!m_pValue) m_pValue = malloc(sizeof(int));
//	*m_pValue = var;
	::memcpy(m_pValue, &var, sizeof(int));
	Write();
	return *this;
}

CpCoVariable& CpCoVariable::operator=(const double& var)
{
	m_eType = VTDOUBLE;
	if (!m_pValue) m_pValue = malloc(sizeof(double));
//	*m_pValue = var;
	::memcpy(m_pValue, &var, sizeof(double));
	Write();
	return *this;
}


CpCoVariable& CpCoVariable::operator=(const TCHAR* var)
{
	m_eType = VTSTRING;
	if (m_pValue) free(m_pValue);
	m_pValue = (void*)_tcsdup(var);
	Write();
	return *this;
}

bool CpCoVariable::Read()
{
	CString temp;
	if (!m_bIntoFile) 
	{
		DWORD var;
//-- by iknow... 2005.7.5 --//
//		SetProfile(m_szProfile); // 반드시 GetVariable/SetVariable 전에 해줘야 함.
		if (GetVariable(m_pszName, m_szSubPath, var)) 
		{
			m_eType = VTINT;
			if (!m_pValue) m_pValue = malloc(sizeof(int));
			::memcpy(m_pValue, &var, sizeof(int));
			return true;
		}
		double var2;
//-- by iknow... 2005.7.5 --//
//		SetProfile(m_szProfile); // 반드시 GetVariable/SetVariable 전에 해줘야 함.
		if (GetVariable(m_pszName, m_szSubPath, var2))
		{
			m_eType = VTDOUBLE;
			if (!m_pValue) m_pValue = malloc(sizeof(double));
			::memcpy(m_pValue, &var2, sizeof(double));
			return true;
		} else 
		{
//-- by iknow... 2005.7.5 --//
//			SetProfile(m_szProfile);
			GetVariable(m_pszName, m_szSubPath, temp);
		}
	}
	else
	{
		TCHAR buf[_MAX_PATH];
		CString appName(_T("HKEY_CURRENT_USER\\")), key;
//-- by iknow... 2005.7.6 --//
		appName += acpxProductKey() + _T("\\Profiles\\") + m_szSubPath;
//		appName += acpxProductKey() + "\\Profiles\\" + m_szProfile + "\\" + m_szSubPath;
		key.Format(_T("\"%s\""), m_pszName);
		::GetPrivateProfileString(appName, key, _T(""), buf, _MAX_PATH, m_szINIFile);
		temp = buf;
	}
	if (temp.Find(_T("dword:"))==0) { // 이건 registry의 경우 해당사항 없음..
		m_eType = VTINT;
		temp = temp.Right(temp.GetLength()-temp.Find(_T(":"))-1);
		int var = _ttoi(temp);
		if (!m_pValue) m_pValue = malloc(sizeof(int));
		::memcpy(m_pValue, &var, sizeof(int));
	}
	else if (temp.Find(_T("#"))==0) {
		m_eType = VTDOUBLE;
		temp = temp.Right(temp.GetLength()-1);
		double var = _tstof(temp);
		if (!m_pValue) m_pValue = malloc(sizeof(double));
		::memcpy(m_pValue, &var, sizeof(double));
	}
	else if (!temp.IsEmpty()) {
		m_eType = VTSTRING;
		if (m_pValue) free(m_pValue);
		m_pValue = (void*)_tcsdup(temp);
	}

	return true;
}


bool CpCoVariable::Write()
{
	CString temp;
	switch (m_eType) {
	case VTINT:
		temp.Format(_T("dword:%d"), *(int*)(m_pValue)); break;
	case VTDOUBLE:
		temp.Format(_T("\"#%.16g\""), *(double*)(m_pValue)); break;
	case VTSTRING:
		temp.Format(_T("\"%s\""), (TCHAR *)m_pValue); break;
	}

	if (!m_bIntoFile) {
//-- by iknow... 2005.7.5 --//
//		SetProfile(m_szProfile);

		if (m_eType == VTINT)
			SetVariable(m_pszName, m_szSubPath, *(DWORD*)m_pValue);
		else 
		{
			SetVariable(m_pszName, m_szSubPath, temp.Mid(1, temp.GetLength()-2));
		}
	}
	else {
		CString appName(_T("HKEY_CURRENT_USER\\")), key;
//-- by iknow... 2005.7.6 --//
		appName += acpxProductKey() + _T("\\Profiles\\") + m_szSubPath;
//		appName += acpxProductKey() + "\\Profiles\\" + m_szProfile + "\\" + m_szSubPath;
		key.Format(_T("\"%s\""), m_pszName);

		::WritePrivateProfileString(appName, key, temp, m_szINIFile);
	}

	return true;
}


/*
bool CpCoVariable::GenRegPath(bool bInProfile, const char* pszProfile)
{
	CPReg cpReg;
	if (!cpReg.IsOpen()) return false;

	if (!bInProfile) {
		strcpy(m_szRegPath, cpReg.GetDefaultReg());
		return true;
	}

	RegKey rProfile(cpReg.GetDefaultReg() + "\\Profiles", HKEY_CURRENT_USER, FALSE);
	if (!HKEY(rProfile)) return false;

	CString strProfile;
	if (strlen(pszProfile) < 1) {
		strProfile = rProfile.GetString("");
	}
	else {
		strProfile = pszProfile;
		rProfile.SetValue("", pszProfile);
	}
	
	rProfile.Close();

	sprintf(m_szRegPath, "%s\\Profiles\\%s", cpReg.GetDefaultReg(), strProfile);

	return true;
}
*/