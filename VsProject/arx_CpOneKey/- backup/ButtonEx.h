#if !defined(AFX_BUTTONEX_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_)
#define AFX_BUTTONEX_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// CButtonEx.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CButtonEx window

class CButtonEx : public CButton
{
// Construction
public:
	CButtonEx();
	~CButtonEx();

// Attributes
public:
	CBitmap m_bitmap;
	CToolTipCtrl *m_ToolTip;
	UINT m_ID;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CButtonEx)
	protected:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
public:
	bool SetBitmap(HBITMAP hbmp, bool stretch);
	void UpdateToolTip(CString tooltip);
	void SetToolTip(CString tooltip);
	void DeleteObject();
	bool SetInfo(UINT btnID, CWnd * pParent, UINT resourceID, bool stretch);
	bool Attach(UINT btnID, CWnd *pParent);
	bool LoadBitmap(UINT resourceID, bool stretch);
	bool LoadBitmap(CString filename, bool stretch);

	// Generated message map functions
protected:
	//{{AFX_MSG(CButtonEx)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BUTTONEX_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_)
