// IniFile.cpp: implementation of the CIniFile class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "Readini.h"
#include "CpIniUt.h"
#include <afxcoll.h>

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////



// Used to retrieve a value give the section and key
CString CIniFile::GetKeyValue(CString strKey,CString strSection)
{
	TCHAR ac_Result[255]; 

	// Get the info from the .info file	
	m_lRetValue = GetPrivateProfileString((LPCTSTR)strSection,(LPCTSTR)strKey,
		_T(""),ac_Result, 255, (LPCTSTR)m_strFileName);	 

	CString strResult(ac_Result);

	strResult.TrimLeft();
	strResult.TrimRight();

	return strResult;
}

