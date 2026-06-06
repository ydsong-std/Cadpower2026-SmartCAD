/////////////////////////////////////////////////////////////////////////////
//
//	CpCoMenuGroup.h - interface for the 'CpCoMenuGroup' class.
//		- made by lado - 2003/02/14
//		- for managing(load, unload, etc...) '.mnu' file.
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPCOMENUGROUP_H__702C56B4_1CEC_4D39_8194_2F4CA7C5DF5E__INCLUDED_)
#define AFX_CPCOMENUGROUP_H__702C56B4_1CEC_4D39_8194_2F4CA7C5DF5E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef _ACR15
#include "acad15.h"
#else
#include "acadi.h"
#endif //_ACR15

class CpCoMenuGroup  
{
public:
	CpCoMenuGroup();
	CpCoMenuGroup(const TCHAR* pszMenuGroup, bool bCreate = true); 
	virtual ~CpCoMenuGroup();

	bool IsLoaded() { return bool(m_pMenuGroup != NULL); }
	bool UnloadMenuGroup();
	bool InsertMenuInMenuBar(const TCHAR* pszMenu, int nIndex); 
	int InsertAllMenuInMenuBar(int nIndex);
	bool RemoveMenuFromMenuBar(int nIndex);

private:
	bool GetMenuGroup(const TCHAR* pszMenuGroup, bool bCreate); 

	IAcadMenuGroup* m_pMenuGroup;
};

#endif // !defined(AFX_CPCOMENUGROUP_H__702C56B4_1CEC_4D39_8194_2F4CA7C5DF5E__INCLUDED_)
