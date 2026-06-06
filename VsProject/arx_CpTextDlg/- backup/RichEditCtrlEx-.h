#if !defined(AFX_RICHEDITCTRLEX_H__B48B5144_4A1A_11D2_8DD1_0000C05171EC__INCLUDED_)
#define AFX_RICHEDITCTRLEX_H__B48B5144_4A1A_11D2_8DD1_0000C05171EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// RichEditCtrlEx.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CRichEditCtrlEx window

class CRichEditCtrlEx : public CRichEditCtrl
{
// Construction
public:
	CRichEditCtrlEx();

// Attributes
public:
	int m_option; //Edit 박스상에서 추가 여부의 설정
				  //m_option이 1이면 라인추가 불가능..
				  //multi_select의 경우 이값이 1이 된다.
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CRichEditCtrlEx)
	public:
	//}}AFX_VIRTUAL

// Implementation
public:
	bool FileOpen(CString fname);
	bool FileSave(CString fname);
	long m_maxline;
	void SetMaxLine(long count);
	void AddLine(CString str);
	int LineLength(int nLine);
	void Initialize(int option);
	virtual ~CRichEditCtrlEx();

public:
	long GetMaxLine();
	static DWORD CALLBACK EditFileStreamCallBack(DWORD dwCookie, 
										LPBYTE pbBuff, 
										LONG cb, 
										LONG *pcb);
	static DWORD CALLBACK EditStreamCallBack(DWORD dwCookie, 
										LPBYTE pbBuff, 
										LONG cb, 
										LONG *pcb);
	// Generated message map functions
protected:
	//{{AFX_MSG(CRichEditCtrlEx)
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnSetfocus();
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_RICHEDITCTRLEX_H__B48B5144_4A1A_11D2_8DD1_0000C05171EC__INCLUDED_)
