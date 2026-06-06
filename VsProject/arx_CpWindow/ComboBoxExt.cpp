// ComboBoxEx.cpp : implementation file
//

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "..\stdafx.h"
#include "stdafx.h"
#include "ComboBoxExt.h"

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

/////////////////////////////////////////////////////////////////////////////
// CComboBoxExt

CComboBoxExt::CComboBoxExt()
{
	m_bAutoComplete = true;
}

CComboBoxExt::~CComboBoxExt()
{
}


BEGIN_MESSAGE_MAP(CComboBoxExt, CComboBox)
	//{{AFX_MSG_MAP(CComboBoxExt)
	ON_CONTROL_REFLECT(CBN_EDITUPDATE, OnEditupdate)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CComboBoxExt message handlers
void CComboBoxExt::PreSubclassWindow() 
{
	m_xEdit.SubclassDlgItem(1001, this);	
	CComboBox::PreSubclassWindow();
}

BOOL CComboBoxExt::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message == WM_KEYDOWN)   {
		m_bAutoComplete = true;

		int nVirtKey = (int) pMsg->wParam;
		if(nVirtKey == VK_DELETE || nVirtKey == VK_BACK)
			m_bAutoComplete = false;
	}
	return CComboBox::PreTranslateMessage(pMsg);
}

void CComboBoxExt::OnEditupdate() 
{
	if(!m_bAutoComplete)
		return;

	CString str;
	GetWindowText(str);
	int nLength = str.GetLength();

	DWORD dwCurSel = GetEditSel();
	WORD dStart = LOWORD(dwCurSel);
	WORD dEnd = HIWORD(dwCurSel);

	if(SelectString(-1, str) == CB_ERR)   {
		SetWindowText(str);
		if(dwCurSel != CB_ERR)
			SetEditSel(dStart, dEnd);
	}

	if(dEnd < nLength && dwCurSel != CB_ERR)
		SetEditSel(dStart, dEnd);
	else
		SetEditSel(nLength, -1);
}

