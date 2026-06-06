#if !defined(AFX_EDITEX_H__86F462C4_5DC1_11D2_8DD1_0000C05171EC__INCLUDED_)
#define AFX_EDITEX_H__86F462C4_5DC1_11D2_8DD1_0000C05171EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// EditEx.h : header file
//



/////////////////////////////////////////////////////////////////////////////
// CEditEx window

class CEditEx : public CEdit
{
// Construction
public:
	CEditEx();

// Attributes
public:
	enum eFilterType {
		FT_DIGIT=1,
		FT_ALPHA=2,
		FT_UNDER=4,
		FT_PUNCT=8,
		FT_SPACE=16,
		FT_OTHER=32
	};

// Operations
public:
	DWORD GetFilterType() { return m_dwType; }
	void SetFilterType(DWORD dwType) { m_dwType = dwType; }

	void SetOtherFilter(LPCTSTR lpszFilter);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CEditEx)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CEditEx();

	// Generated message map functions
protected:
	DWORD m_dwType;
	LPTSTR m_lpszFilter;

	//{{AFX_MSG(CEditEx)
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_EDITEX_H__86F462C4_5DC1_11D2_8DD1_0000C05171EC__INCLUDED_)
