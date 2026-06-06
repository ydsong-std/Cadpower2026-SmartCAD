// ComboClass2.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "ComboClass2.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CComboClass2

CComboClass2::CComboClass2()
{
	m_strINIPath = _T(""); 
}

CComboClass2::~CComboClass2()
{
}


BEGIN_MESSAGE_MAP(CComboClass2, CComboBox)
	//{{AFX_MSG_MAP(CComboClass2)
	ON_CONTROL_REFLECT(CBN_SELCHANGE, OnSelchange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CComboClass2 message handlers

void CComboClass2::Init(TCHAR cTag) 
{
	m_strINIPath = _T("E:\\My Projects\\CADPOWER R10\\Common\\CpLibDlg"); 
}

void CComboClass2::OnSelchange() 
{
	// TODO: Add your control notification handler code here
	
}
