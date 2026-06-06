/////////////////////////////////////////////////////////////////////////////
//
//	CpAcVariable.cpp - implementation of the CpAcVariable class.
//		- made by lado - 2002/08/02
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "aced.h"
#include "adslib.h"
//#include "resource.h"
#include "CpAcVariable.h"
#include "rxregsvc.h"

//-- by iknow... 2006.4.11 --//
//#include "RegIO.h"


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpAcVariable::CpAcVariable()
{
	m_pszName = NULL;
	m_rbValue.restype = RTNONE;
	m_rbValue.rbnext = NULL;
}

CpAcVariable::CpAcVariable(const TCHAR* pszName)
{
	m_pszName = _tcsdup(pszName);
	m_rbValue.restype = RTNONE;
	m_rbValue.rbnext = NULL;
	readVar();
}

CpAcVariable::CpAcVariable(const CpAcVariable& var)
{
	m_pszName = _tcsdup(var.m_pszName);
	m_rbValue.restype = var.m_rbValue.restype;
	switch (var.m_rbValue.restype) {
	case RTNONE:
		break;
	case RTSTR:
		m_rbValue.resval.rstring = _tcsdup(var.m_rbValue.resval.rstring); break;
	case RTPOINT:
	case RT3DPOINT:
		ads_point_set(var.m_rbValue.resval.rpoint, m_rbValue.resval.rpoint); break;
	case RTENAME:
		ads_name_set(var.m_rbValue.resval.rlname, m_rbValue.resval.rlname); break;
	default:
		m_rbValue.resval = var.m_rbValue.resval;
	}
	m_rbValue.rbnext = var.m_rbValue.rbnext;
	readVar();
}

CpAcVariable::~CpAcVariable()
{
	if (m_pszName) free(m_pszName);
	if (m_rbValue.restype == RTSTR) free(m_rbValue.resval.rstring);
}

CpAcVariable& CpAcVariable::operator=(const CpAcVariable& var)
{
	if (&var == this) return *this;
	if (m_rbValue.restype == RTSTR) free(m_rbValue.resval.rstring);

	m_rbValue.restype = var.m_rbValue.restype;
	switch (var.m_rbValue.restype) {
	case RTNONE:
		break;
	case RTSTR:
		m_rbValue.resval.rstring = _tcsdup(var.m_rbValue.resval.rstring); break;
	case RTPOINT:
	case RT3DPOINT:
		ads_point_set(var.m_rbValue.resval.rpoint, m_rbValue.resval.rpoint); break;
	case RTENAME:
		ads_name_set(var.m_rbValue.resval.rlname, m_rbValue.resval.rlname); break;
	default:
		m_rbValue.resval = var.m_rbValue.resval;
	}
	m_rbValue.rbnext = var.m_rbValue.rbnext;
	readVar();

	return *this;
}

bool CpAcVariable::readVar()
{
	if (_tcsicmp(m_pszName, _T("CPROFILE"))==0) { // for R14, LT..
		TCHAR regpath[1024] = _T("");

		LPCTSTR pRegKey = NULL;
#if (defined(_ACR19)||defined(_ACR23))
		pRegKey = acdbHostApplicationServices()->getMachineRegistryProductRootKey();
#else
		pRegKey = acrxProductKey();
#endif
		_stprintf(regpath, _T("%s\\Profiles"), pRegKey);

		//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
		RegKey rAcadProfile(regpath, HKEY_CURRENT_USER, TRUE);
		if (HKEY(rAcadProfile)) {
			m_rbValue.restype = RTSTR;
			m_rbValue.resval.rstring = _tcsdup(rAcadProfile.GetString(_T("")));
			return true;
		} else return false;
	}
	return (ads_getvar(m_pszName, &m_rbValue) == RTNORM);
}

bool CpAcVariable::writeVar()
{
	return (ads_setvar(m_pszName, &m_rbValue) == RTNORM);
}

CpAcVariable& CpAcVariable::operator=(const int& var)
{
	m_rbValue.restype = RTSHORT;
	m_rbValue.resval.rint = (short)var;
	writeVar();
	return *this;
}

CpAcVariable& CpAcVariable::operator=(const double& var)
{
	m_rbValue.restype = RTREAL;
	m_rbValue.resval.rreal = var;
	writeVar();
	return *this;
}

CpAcVariable& CpAcVariable::operator=(const TCHAR* var)
{
	if (m_rbValue.restype == RTSTR) free(m_rbValue.resval.rstring);
	m_rbValue.restype = RTSTR;
	m_rbValue.resval.rstring = _tcsdup(var);
	writeVar();
	return *this;
}

CpAcVariable& CpAcVariable::operator=(const double* var)
{
	m_rbValue.restype = RTPOINT;
	ads_point_set(var, m_rbValue.resval.rpoint);
	writeVar();
	return *this;
}

CpAcVariable& CpAcVariable::operator=(const long* var)
{
	m_rbValue.restype = RTENAME;
	ads_name_set(var, m_rbValue.resval.rlname);
	writeVar();
	return *this;
}