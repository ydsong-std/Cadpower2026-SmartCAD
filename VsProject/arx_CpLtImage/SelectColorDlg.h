#if !defined(AFX_SELECTCOLORDLG_H__2FF9109B_A01B_11D4_9FE4_004845807D0F__INCLUDED_)
#define AFX_SELECTCOLORDLG_H__2FF9109B_A01B_11D4_9FE4_004845807D0F__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// SelectColorDlg.h : header file
#include "ColorBar.h"
#include "ColorTable.h"
#include "resource.h"
#include <AfxTempl.h>
//#include "ApTabPage.h"	//-- by iknow... 2006.6.9 --// Common의 TabPageSSL.h 로 통합..

/////////////////////////////////////////////////////////////////////////////
// CSelectColorDlg dialog

class CSelectColorDlg : public CTabPageSSL
{
// Construction
public:
	int GetColorIndex();
	COLORREF GetColor();
	CSelectColorDlg(UINT InitialColorIndex=255, BOOL LogicalColor=TRUE, UINT LayerColor=255, UINT BlockColor=255, CWnd* pParent = NULL);   // standard constructor

	CColorBar m_StandardColorBar;
	CColorBar m_GrayColorBar;
	CColorBar m_ViewColorBar;
	CColorTable m_ColorTable;

	UINT m_InitialColor;
	BOOL m_LogicalColor;
	UINT m_LayerColor;
	UINT m_BlockColor;

	INT_PTR m_ColorIndex; //색상 번호  // 2007.1 x64 Migration
	COLORREF m_Color; //최종 선택 색상
// Dialog Data
	//{{AFX_DATA(CSelectColorDlg)
	enum { IDD = IDD_AP_INDEXCOLOR_DLG };
	CString	m_colorvalue;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSelectColorDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CSelectColorDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnByblock();
	afx_msg void OnBylayer();
	afx_msg void OnKillfocusEditColor();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SELECTCOLORDLG_H__2FF9109B_A01B_11D4_9FE4_004845807D0F__INCLUDED_)
