
//-- by iknow... 2006.5.15 --//	중복되어 이름 변경..
#pragma once
//#if !defined(AFX_CBBUTTON_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_)
//#define AFX_CBBUTTON_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_



#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// CBButton.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CCBButton2 window

class CCBButton2 : public CButton
{
// Construction
public:
	CCBButton2();
	~CCBButton2();
// Attributes
public:
	CBitmap m_bitmap;
	CToolTipCtrl m_ToolTip;
	bool m_isToolTip;
	UINT m_ID;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCBButton2)
	protected:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
public:
	void UpdateToolTip(CString tooltip);
	void SetToolTip(CString tooltip);
	void DeleteObject();
	bool SetInfo(UINT btnID, CWnd * pParent, UINT resourceID, bool stretch);
	bool Attach(UINT btnID, CWnd *pParent);
	bool LoadBitmap(UINT resourceID, bool stretch);

	// Generated message map functions
protected:
	//{{AFX_MSG(CCBButton2)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.


//-- by iknow... 2006.5.15 --//
//#endif // !defined(AFX_CBBUTTON_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_)
