/////////////////////////////////////////////////////////////////////////////
//
//	CpCoMenuGroup.cpp - implementation of the 'CpCoMenuGroup' class.
//		- made by lado - 2003/02/14
//		- for managing(load, unload, etc...) '.mnu' file.
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "stdarx.h"
#include "resource.h"
#include "CpCoMenuGroup.h"

#ifdef _ACR15
#include "acad15_i.c"
#else
#include "acadi_i.c"
#endif //_ACR15


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpCoMenuGroup::CpCoMenuGroup()
{
	m_pMenuGroup = NULL;
}

CpCoMenuGroup::CpCoMenuGroup(const TCHAR* pszMenuGroup, bool bCreate) 
{
	m_pMenuGroup = NULL;
	GetMenuGroup(pszMenuGroup, bCreate);
}

CpCoMenuGroup::~CpCoMenuGroup()
{
	if (m_pMenuGroup) {
		m_pMenuGroup->Release();
		m_pMenuGroup = NULL;
	}
}

bool CpCoMenuGroup::GetMenuGroup(const TCHAR* pszMenuGroup, bool bCreate) 
{
	LPDISPATCH pDispatch = acedGetAcadWinApp()->GetIDispatch(TRUE);
	
	HRESULT hr = S_OK;
	IAcadApplication *pAcadApp = NULL;
	hr = pDispatch->QueryInterface(IID_IAcadApplication, (LPVOID*)&pAcadApp);
	if (FAILED(hr)) return false;

	IAcadMenuGroups *pMenuGrps = NULL;
	hr = pAcadApp->get_MenuGroups(&pMenuGrps);
	pAcadApp->Release();
	if (FAILED(hr)) return false;

	long lCount = 0l;
	hr = pMenuGrps->get_Count(&lCount);
	if (FAILED(hr)) { pMenuGrps->Release(); return false; }

	//LPWSTR pBuf = (LPWSTR)malloc((strlen(pszMenuGroup)+1)*sizeof(WCHAR));
	//mbstowcs(pBuf, pszMenuGroup, strlen(pszMenuGroup)+1);
	CString buf(pszMenuGroup);
	BSTR bstrMenuGroup = NULL;
	bstrMenuGroup = buf.AllocSysString();

	VARIANT vI;
	vI.vt = VT_I4;
	IAcadMenuGroup* pMenuGroup = NULL;
	for (vI.lVal=0l; vI.lVal<lCount; vI.lVal++) {
		hr = pMenuGrps->Item(vI, &pMenuGroup);
		if (FAILED(hr)) continue;

		BSTR bstrName;
		hr = pMenuGroup->get_Name(&bstrName);
		if (SUCCEEDED(hr)) {
			//int ret = _wcsicmp((LPCWSTR)bstrName, pBuf);
			int ret = _wcsicmp((LPCWSTR)bstrName, (LPCWSTR)bstrMenuGroup);
			::SysFreeString(bstrName);
			if (ret==0) break;
		}

		pMenuGroup->Release();
		pMenuGroup = NULL;
	}

	if (pMenuGroup == NULL && bCreate) {
		VARIANT vTemp;
		::VariantInit(&vTemp);
		//hr = pMenuGrps->Load((LPOLESTR)pBuf, vTemp, &pMenuGroup);
		hr = pMenuGrps->Load(bstrMenuGroup, vTemp, &pMenuGroup);
	}

	//free(pBuf);
	::SysFreeString(bstrMenuGroup);
	pMenuGrps->Release();
	if (FAILED(hr) || pMenuGroup == NULL) return false;

	m_pMenuGroup = pMenuGroup;
	return true;
}

bool CpCoMenuGroup::UnloadMenuGroup()
{
	if (m_pMenuGroup == NULL) return false;

	HRESULT hr = S_OK;
	hr = m_pMenuGroup->Unload();
	if (FAILED(hr)) return false;

	return true;
}

bool CpCoMenuGroup::InsertMenuInMenuBar(const TCHAR* pszMenu, int nIndex) 
{
	if (m_pMenuGroup == NULL) return false;

	HRESULT hr = S_OK;
	IAcadPopupMenus *pPopupMenus = NULL;
	hr = m_pMenuGroup->get_Menus(&pPopupMenus);
	m_pMenuGroup->Release();
	if (FAILED(hr)) return false;

	//LPWSTR pBuf = (LPWSTR)malloc((strlen(pszMenu)+1)*sizeof(WCHAR));
	//mbstowcs(pBuf, pszMenu, strlen(pszMenu)+1);
	CString buf(pszMenu);
	BSTR bstrMenu = NULL;
	bstrMenu = buf.AllocSysString();

	VARIANT vIndex;
	V_VT(&vIndex) = VT_I4;
	V_I4(&vIndex) = (long)nIndex;
	//hr = pPopupMenus->InsertMenuInMenuBar((LPOLESTR)pBuf, vIndex);
	hr = pPopupMenus->InsertMenuInMenuBar(bstrMenu, vIndex);
	//free(pBuf);
	::SysFreeString(bstrMenu);
	pPopupMenus->Release();
	if (FAILED(hr)) return false;

	return true;
}

int CpCoMenuGroup::InsertAllMenuInMenuBar(int nIndex)
{
	int nCount = 0;
	if (m_pMenuGroup == NULL) return nCount;

	HRESULT hr = S_OK;
	IAcadPopupMenus *pPopupMenus = NULL;
	hr = m_pMenuGroup->get_Menus(&pPopupMenus);
	m_pMenuGroup->Release();
	if (FAILED(hr)) return false;

	long lCount = 0l;
	hr = pPopupMenus->get_Count(&lCount);
	if (FAILED(hr)) return false;

	VARIANT vI, vIndex;
	vI.vt = VT_I4; vIndex.vt = VT_I4;
	vIndex.lVal = (long)nIndex;
	IAcadPopupMenu *pPopupMenu = NULL;
	for (vI.lVal=0l; vI.lVal<lCount; vI.lVal++) {
		hr = pPopupMenus->Item(vI, &pPopupMenu);
		if (FAILED(hr)) continue;

		hr = pPopupMenu->InsertInMenuBar(vIndex);
		if (SUCCEEDED(hr)) {
			vIndex.lVal++;
			nCount++;
		}
		pPopupMenu->Release();
		pPopupMenu = NULL;
	}

	pPopupMenus->Release();
	return nCount;
}

bool CpCoMenuGroup::RemoveMenuFromMenuBar(int nIndex)
{
	if (m_pMenuGroup == NULL) return false;

	HRESULT hr = S_OK;
	IAcadPopupMenus *pPopupMenus = NULL;
	hr = m_pMenuGroup->get_Menus(&pPopupMenus);
	m_pMenuGroup->Release();
	if (FAILED(hr)) return false;

	VARIANT vIndex;
	V_VT(&vIndex) = VT_I4;
	V_I4(&vIndex) = (long)nIndex;
	hr = pPopupMenus->RemoveMenuFromMenuBar(vIndex);
	pPopupMenus->Release();
	if (FAILED(hr)) return false;

	return true;
}
