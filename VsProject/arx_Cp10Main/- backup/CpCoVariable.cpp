/////////////////////////////////////////////////////////////////////////////
//
//	CpCoVariable.cpp - implementation of the 'CpCoVariable' class.
//		- made by lado - 2002/08/02
//		- ASCII version
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "resource.h"
#include "CpCoVariable.h"
//#include "RegIO.h"
//#include "CpReg.h"
//#include "aced.h"
//#include "CpAcVariable.h"
//#include "CpVersion.h"	//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpRegVar.h"


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

bool CpCoVariable::m_bIntoFile = false;
TCHAR CpCoVariable::m_szINIFile[_MAX_PATH] = _T(""); //Unicode 2006.05
//char CpCoVariable::m_szRegPath[_MAX_PATH] = "";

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

CpCoVariable::CpCoVariable(const TCHAR* pszName, bool bInProfile) //Unicode 2006.05
{
	_tcscpy(m_szSubPath, _T("")); //Unicode 2006.05
	if (bInProfile) _tcscpy(m_szProfile, _T("(default)")); //Unicode 2006.05
	else _tcscpy(m_szProfile, _T("")); //Unicode 2006.05

	TCHAR* pos = _tcsrchr(pszName, _T('\\')); //Unicode 2006.05
	if (pos) {
		m_pszName = _tcsdup(pos+1); //Unicode 2006.05
		if (pos != pszName) {
			if (pszName[0] != _T('\\')) _tcscat(m_szSubPath, _T("\\")); //Unicode 2006.05
			_tcsncat(m_szSubPath, pszName, pos-pszName); //Unicode 2006.05
			_tcscat(m_szSubPath, _T("\0")); //Unicode 2006.05
		}
	} else m_pszName = _tcsdup(pszName); //Unicode 2006.05

	m_eType = VTNONE;
	m_pValue = NULL;
	Read();
}

CpCoVariable::CpCoVariable(const TCHAR* pszName, const TCHAR* pszProfile) //Unicode 2006.05
{
	_tcscpy(m_szSubPath, _T("")); //Unicode 2006.05
	_tcscpy(m_szProfile, pszProfile); //Unicode 2006.05

	TCHAR* pos = _tcsrchr(pszName, _T('\\')); //Unicode 2006.05
	if (pos) {
		m_pszName = _tcsdup(pos+1); //Unicode 2006.05
		if (pos != pszName) {
			if (pszName[0] != _T('\\')) _tcscat(m_szSubPath, _T("\\")); //Unicode 2006.05
			_tcsncat(m_szSubPath, pszName, pos-pszName); //Unicode 2006.05
			_tcscat(m_szSubPath, _T("\0")); //Unicode 2006.05
		}
	} else m_pszName = _tcsdup(pszName); //Unicode 2006.05

	m_eType = VTNONE;
	m_pValue = NULL;
	Read();
}

CpCoVariable::CpCoVariable(const CpCoVariable& var)
{
	_tcscpy(m_szSubPath, var.m_szSubPath); //Unicode 2006.05
	_tcscpy(m_szProfile, var.m_szProfile); //Unicode 2006.05

	m_pszName = _tcsdup(var.m_pszName); //Unicode 2006.05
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
		m_pValue = (void*)_tcsdup((TCHAR*)var.m_pValue); //Unicode 2006.05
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

	_tcscpy(m_szSubPath, var.m_szSubPath); //Unicode 2006.05
	_tcscpy(m_szProfile, var.m_szProfile); //Unicode 2006.05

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
		m_pValue = (void*)_tcsdup((TCHAR*)var.m_pValue); //Unicode 2006.05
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

CpCoVariable& CpCoVariable::operator=(const TCHAR* var) //Unicode 2006.05
{
	m_eType = VTSTRING;
	if (m_pValue) free(m_pValue);
	m_pValue = (void*)_tcsdup(var); //Unicode 2006.05
	Write();
	return *this;
}

bool CpCoVariable::Read()
{
	CString temp;
	if (!m_bIntoFile) {
		DWORD var;
		SetProfile(m_szProfile); // 반드시 GetVariable/SetVariable 전에 해줘야 함.
		if (GetVariable(m_pszName, m_szSubPath, var)) {
			m_eType = VTINT;
			if (!m_pValue) m_pValue = malloc(sizeof(int));
			::memcpy(m_pValue, &var, sizeof(int));
			return true;
		}

		double var2;
		SetProfile(m_szProfile); // 반드시 GetVariable/SetVariable 전에 해줘야 함.
		if (GetVariable(m_pszName, m_szSubPath, var2)) {
			m_eType = VTDOUBLE;
			if (!m_pValue) m_pValue = malloc(sizeof(double));
			::memcpy(m_pValue, &var2, sizeof(double));
			return true;
		} else {
			SetProfile(m_szProfile);
			GetVariable(m_pszName, m_szSubPath, temp);
		}
	}
	else {
		TCHAR buf[_MAX_PATH]; //Unicode 2006.05
		CString appName(_T("HKEY_CURRENT_USER\\")), key; //Unicode 2006.05
		appName += GetCadpowerRegPath() + _T("\\Profiles\\") + m_szProfile + _T("\\") + m_szSubPath; //Unicode 2006.05
		key.Format(_T("\"%s\""), m_pszName); //Unicode 2006.05
		::GetPrivateProfileString(appName, key, _T(""), buf, _MAX_PATH, m_szINIFile); //Unicode 2006.05
		temp = buf;
	}

	if (temp.Find(_T("dword:"))==0) { // 이건 registry의 경우 해당사항 없음..   //Unicode 2006.05
		m_eType = VTINT;
		temp = temp.Right(temp.GetLength()-temp.Find(_T(":"))-1);  //Unicode 2006.05
		int var = _ttoi(temp);  //Unicode 2006.05
		if (!m_pValue) m_pValue = malloc(sizeof(int));
		::memcpy(m_pValue, &var, sizeof(int));
	}
	else if (temp.Find(_T("#"))==0) {  //Unicode 2006.05
		m_eType = VTDOUBLE;
		temp = temp.Right(temp.GetLength()-1);
		double var = _tstof(temp); //Unicode 2006.05
		if (!m_pValue) m_pValue = malloc(sizeof(double));
		::memcpy(m_pValue, &var, sizeof(double));
	}
	else if (!temp.IsEmpty()) {
		m_eType = VTSTRING;
		if (m_pValue) free(m_pValue);
		m_pValue = (void*)_tcsdup(temp); //Unicode 2006.05
	}

	return true;
}

bool CpCoVariable::Write()
{
	CString temp;
	switch (m_eType) {
	case VTINT:
		temp.Format(_T("dword:%d"), *(int*)(m_pValue)); break; //Unicode 2006.05
	case VTDOUBLE:
		temp.Format(_T("\"#%.16g\""), *(double*)(m_pValue)); break; //Unicode 2006.05
	case VTSTRING:
		temp.Format(_T("\"%s\""), (char *)m_pValue); break; //Unicode 2006.05
	}

	if (!m_bIntoFile) {
		SetProfile(m_szProfile);
		if (m_eType == VTINT)
			SetVariable(m_pszName, m_szSubPath, *(DWORD*)m_pValue);
		else SetVariable(m_pszName, m_szSubPath, temp.Mid(1, temp.GetLength()-2));
	}
	else {
		CString appName(_T("HKEY_CURRENT_USER\\")), key; //Unicode 2006.05
		appName += GetCadpowerRegPath() + _T("\\Profiles\\") + m_szProfile + _T("\\") + m_szSubPath; //Unicode 2006.05
		key.Format(_T("\"%s\""), m_pszName); //Unicode 2006.05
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