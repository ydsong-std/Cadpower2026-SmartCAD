// ComboClass1.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "ComboClass1.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CComboClass1

CComboClass1::CComboClass1()
{
	m_strINIPath = _T(""); 
}

CComboClass1::~CComboClass1()
{
}


BEGIN_MESSAGE_MAP(CComboClass1, CComboBox)
	//{{AFX_MSG_MAP(CComboClass1)
	ON_CONTROL_REFLECT(CBN_SELCHANGE, OnSelchange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CComboClass1 message handlers

void CComboClass1::Init()
{
	m_strINIPath = _T("E:\\My Projects\\CADPOWER R10\\Common\\CpLibDlg\\test.info"); 

	int nCount = ::GetPrivateProfileInt(_T("Library Folder Data"), _T("count"), 0, m_strINIPath); 
	if (nCount < 1) return;
	CString strKey;
	TCHAR buf[32]; 
	for (int i=0; i<nCount; i++) {
		strKey.Format(_T("data&d"), i+1); 
		::GetPrivateProfileString(_T("Library Folder Data"), strKey, _T("none"), buf, 32, m_strINIPath); 
		int nIndex = AddString(buf);
	}
}

void CComboClass1::OnSelchange() 
{
	// TODO: Add your control notification handler code here
	
}
