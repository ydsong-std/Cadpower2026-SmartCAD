#if !defined(AFX_ELDDLG_H__8F700833_4F28_4E15_A4B9_7C785136BC88__INCLUDED_)
#define AFX_ELDDLG_H__8F700833_4F28_4E15_A4B9_7C785136BC88__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// EldDlg.h : header file
//

//#include "colorbtn.h"
#include "listctrlex.h"
//#include "cbbutton.h"	

/////////////////////////////////////////////////////////////////////////////
// CEldDlg dialog

class CEldDlg : public CDialog
{
// Construction
public:
	CEldDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CEldDlg();

	void InitLayerList();
	void DataAppend(CString data);
	void InitList();
	void SaveType();
	void LoadType();
	void SaveProfile();
	void LoadProfile();
	void SetColor();
	COLORREF GetRGBColor(int acadcolor);

// Dialog Data
	//{{AFX_DATA(CEldDlg)
	enum { IDD = IDD_ELD_DLG };
	CListCtrlEx	m_list;
	CComboBox	m_combo;
	int		m_anchor;
	int		m_drawmode;
	int		m_drawtype;
	int		m_type;
	//}}AFX_DATA

	CCBButton m_bmpBtn[2];
	CBitmap m_preview;
	CButtonColor m_colorBtn;	//-- by iknow... 2006.5.22 --// MFC4.2 충돌로 대체 CColorButton->CButtonColor
	int m_color;
	CString m_layer;
	int m_select;
	//Elevator Information
	UINT m_Data[6];

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CEldDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CEldDlg)
	afx_msg void OnSelchangeCombo();
	afx_msg void OnEndlabeleditList(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnColor();
	afx_msg void OnAdd();
	afx_msg void OnDelete();
	afx_msg void OnDrawOption();
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ELDDLG_H__8F700833_4F28_4E15_A4B9_7C785136BC88__INCLUDED_)
