#if !defined(AFX_INPLACEEDIT_H__63900B63_9226_11D1_BF6E_0000C09671EC__INCLUDED_)
#define AFX_INPLACEEDIT_H__63900B63_9226_11D1_BF6E_0000C09671EC__INCLUDED_

/////////////////////////////////////////////////////////////////////////////

// InPlaceEdit.h : header file
//

//편집중 일어나는 상태값
#ifndef ITEM_KILLFOCUS
#define ITEM_KILLFOCUS  0
#define ITEM_ENTER		1
#define ITEM_ESC		2
#endif
/////////////////////////////////////////////////////////////////////////////
// CInPlaceEdit window

class CInPlaceEdit : public CEdit
{
// Construction
public:
	CInPlaceEdit(int iItem, int iSubItem, CString sInitText);

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CInPlaceEdit)
	public:
		virtual BOOL PreTranslateMessage(MSG *pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CInPlaceEdit();

	// Generated message map functions
protected:
	//{{AFX_MSG(CInPlaceEdit)
		afx_msg void OnKillFocus(CWnd *pNewWnd);
		afx_msg void OnNcDestroy();
		afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
		afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
private:
	int m_iItem;
	int m_iSubItem;
	CString m_sInitText;
	UINT m_uCode;
};

/////////////////////////////////////////////////////////////////////////////

#endif // !defined(AFX_INPLACEEDIT_H__63900B63_9226_11D1_BF6E_0000C09671EC__INCLUDED_)
