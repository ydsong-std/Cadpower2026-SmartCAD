// ListBoxEx.cpp : implementation file
//

#include "stdafx.h"
#include "ListBoxEx.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CListBoxEx

CListBoxEx::CListBoxEx()
{
	EnableAutomation();
	m_multiExist = true;
}

CListBoxEx::~CListBoxEx()
{
}

void CListBoxEx::OnFinalRelease()
{
	// When the last reference for an automation object is released
	// OnFinalRelease is called.  The base class will automatically
	// deletes the object.  Add additional cleanup required for your
	// object before calling the base class.

	CListBox::OnFinalRelease();
}


BEGIN_MESSAGE_MAP(CListBoxEx, CListBox)
	//{{AFX_MSG_MAP(CListBoxEx)
	ON_WM_LBUTTONDBLCLK()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BEGIN_DISPATCH_MAP(CListBoxEx, CListBox)
	//{{AFX_DISPATCH_MAP(CListBoxEx)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_DISPATCH_MAP
END_DISPATCH_MAP()

// Note: we add support for IID_IListBoxEx to support typesafe binding
//  from VBA.  This IID must match the GUID that is attached to the 
//  dispinterface in the .ODL file.

// {A6EEDFE6-E748-11D2-BD6D-004845807D0F}
static const IID IID_IListBoxEx =
{ 0xa6eedfe6, 0xe748, 0x11d2, { 0xbd, 0x6d, 0x0, 0x48, 0x45, 0x80, 0x7d, 0xf } };

BEGIN_INTERFACE_MAP(CListBoxEx, CListBox)
	INTERFACE_PART(CListBoxEx, IID_IListBoxEx, Dispatch)
END_INTERFACE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CListBoxEx message handlers

int CListBoxEx::HitTest(CPoint point)
{
	int count = GetCount();
	if (!count) return -1;
	int top = GetTopIndex();
	int height = GetItemHeight(top);
	CRect rect;
	//CalcWindowRect(&rect, 1); //scrollbar size 제외
	GetClientRect(&rect);
	//현 화면의 보이는 아이템의 마지막 인덱스 산출
	int bottom = rect.Height() / height; 
	//if (rect.Height % height) 
	bottom++;
	if (count < bottom+top) 
		bottom = count - top - 1;

	for (int i=top; i<=bottom; i++) {
		GetItemRect(i, &rect);
		if (rect.PtInRect(point)) return i;
	}
	return -1;
}

void CListBoxEx::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	int column = HitTest(point);

	CListBox::OnLButtonDblClk(nFlags, point);
	
	if (column != -1) {
		Edit(column);		
	}
}

void CListBoxEx::SetMulti(bool multi)
{
	m_multiExist = multi;
}

void CListBoxEx::Edit(int column)
{
	DWORD dwStyle = ES_LEFT | WS_BORDER | WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL;
	CString data;
	CRect rect;
	GetText(column, data);
	GetItemRect(column, &rect);
	CEdit *pEdit = new CListBoxEdit(column, data);
	pEdit->Create(dwStyle, rect, this, 101);
}

/////////////////////////////////////////////////////////////////////////////
// CListBoxEdit

CListBoxEdit::CListBoxEdit(int iItem, CString sInitText) : m_sInitText(sInitText)
{
	m_iItem = iItem;
	m_uCode = VK_RETURN;
}

CListBoxEdit::~CListBoxEdit()
{
}


BEGIN_MESSAGE_MAP(CListBoxEdit, CEdit)
	//{{AFX_MSG_MAP(CListBoxEdit)
		ON_WM_KILLFOCUS()
		ON_WM_NCDESTROY()
		ON_WM_CHAR()
		ON_WM_CREATE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CListBoxEdit message handlers
BOOL CListBoxEdit::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN)   {
		if(pMsg->wParam == VK_RETURN 
			|| pMsg->wParam == VK_DELETE
			|| pMsg->wParam == VK_ESCAPE
			|| GetKeyState(VK_CONTROL))   {
			::TranslateMessage(pMsg);
			::DispatchMessage(pMsg);
			return true;
		}
	} 
	if (pMsg->message == WM_SIZE) return TRUE;
	return CEdit::PreTranslateMessage(pMsg);
}

void CListBoxEdit::OnKillFocus(CWnd *pNewWnd)
{
	CEdit::OnKillFocus(pNewWnd);

	CString str, fstr;
	GetWindowText(str);
	if (!str.IsEmpty()) { //앞 뒤 공백 걸러 내는 작업
		TCHAR *text=NULL; 
		text = str.GetBuffer(0);
		while (*text == _T(' ')) text++; 
		int len = _tcslen(text) - 1; 
		while (*(text+len) == _T(' ')) len--; 
		*(text+len+1) = _T('\0'); 
		str =  text; // x64...
	}

	bool UNDO = false;
	CListBoxEx *pList = ((CListBoxEx *)GetParent());
	if (!pList->m_multiExist) {
		int count = pList->GetCount();
		int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
		for (i=0; i<count; i++) {
			if (i == m_iItem) continue;
			pList->GetText(i, fstr);
			if (!str.CompareNoCase(fstr)) break;
		}
		if (i!=count) {
			AfxMessageBox(_T("이미 리스트에 등록이 되어 있습니다."), MB_ICONSTOP); 
			Undo();
			UNDO = true;
		}
	}

	if (!UNDO) {
		pList->DeleteString(m_iItem);
		if (!str.IsEmpty()) {
			pList->InsertString(m_iItem, str);
			pList->SetCurSel(m_iItem);
		} else {
			int i = m_iItem - 1;
			if (i == -1 && pList->GetCount()) i = 0;
			if (i != -1) pList->SetCurSel(i);
		}
	}

	GetParent()->EnableWindow(false);
	GetParent()->EnableWindow(true);
	GetParent()->SetFocus();
	DestroyWindow();
}

void CListBoxEdit::OnNcDestroy()
{
	CEdit::OnNcDestroy();
	delete this;
}

void CListBoxEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if(nChar == VK_ESCAPE || nChar == VK_RETURN)   {
		switch (nChar) {
		case VK_ESCAPE : m_uCode = VK_ESCAPE; break;
		case VK_RETURN : m_uCode = VK_RETURN; break;
		}
			
		GetParent()->SetFocus();
		return;
	}

	CEdit::OnChar(nChar, nRepCnt, nFlags);
}

int CListBoxEdit::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if(CEdit::OnCreate(lpCreateStruct) == -1)
		return -1;

	CFont *font = GetParent()->GetFont();
	SetFont(font);

	SetWindowText(m_sInitText);
	SetFocus();
	SetSel(0, -1);
	return 0;
}
