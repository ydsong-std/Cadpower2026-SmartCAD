#if !defined(AFX_SELECTCOLORDLG_H__1A9AB4F9_B1A0_4ED6_912A_4E85CC5273E0__INCLUDED_)
#define AFX_SELECTCOLORDLG_H__1A9AB4F9_B1A0_4ED6_912A_4E85CC5273E0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SelectColorDlg.h : header file
//

#include "ColorBar.h"
#include "ColorTable.h"

/////////////////////////////////////////////////////////////////////////////
// CSelectColorDlg dialog

class CSelectColorDlg : public CDialog
{
// Construction
public:
	CSelectColorDlg(UINT InitialColorIndex=255
					, BOOL LogicalColor=TRUE
					, UINT LayerColor=255
					, UINT BlockColor=255
					, CWnd* pParent = NULL);   // standard constructor

	int GetColorIndex() { return m_ColorIndex; }
	COLORREF GetColor() { return m_Color; }

// Dialog Data
	//{{AFX_DATA(CSelectColorDlg)
	enum { IDD = IDD_DIALOG_COLOR };
	CString	m_colorvalue;
	//}}AFX_DATA

	CColorBar m_StandardColorBar;
	CColorBar m_GrayColorBar;
	CColorBar m_ViewColorBar;
	CColorTable m_ColorTable;

	UINT m_InitialColor;
	BOOL m_LogicalColor;
	UINT m_LayerColor;
	UINT m_BlockColor;

	int m_ColorIndex; //색상 번호
	COLORREF m_Color; //최종 선택 색상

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
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SELECTCOLORDLG_H__1A9AB4F9_B1A0_4ED6_912A_4E85CC5273E0__INCLUDED_)
