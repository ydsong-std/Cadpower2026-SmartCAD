/////////////////////////////////////////////////////////////////////////////
//
//	ComboStyle.h - interface of class 'CComboStyle'
//		- made by lado - 2002/10/07
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_COMBOLAYER_H__CE37FD24_86A4_11D2_8A3E_0000C0B28FD8__INCLUDED_)
#define AFX_COMBOLAYER_H__CE37FD24_86A4_11D2_8A3E_0000C0B28FD8__INCLUDED_


#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ComboLayer.h : header file
//

/////////////////////////////////////////////////////////////////////////////
//* Dialog.h Header file에 추가.
//*		//{{AFX_MSG(CTestDlg)
//* 	virtual BOOL OnInitDialog();
//* 	//}}AFX_MSG
//* 	afx_msg LRESULT OnLayerSelChange(WPARAM wParam, LPARAM lParam);
//* 	DECLARE_MESSAGE_MAP()

//* Dialog.cpp file에 추가.
//*		BEGIN_MESSAGE_MAP(CTestDlg, CDialog)
//*			//{{AFX_MSG_MAP(CTestDlg)
//*		    //}}AFX_MSG_MAP
//* 		ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChange)
//*		END_MESSAGE_MAP()

//* Dialog.cpp file에 추가.
/*
LRESULT CTestDlg::OnLayerSelChange(WPARAM wParam, LPARAM lParam) 
{
	CWnd *pCombo = (CWnd *)wParam;
	CString name = (char *)lParam;

	if (pCombo->GetDlgCtrlID()  == IDC_COMBO1_UNIFONT) {
		m_name = name;
	}
	else if (pCombo->GetDlgCtrlID()  == IDC_COMBO2_UNIFONT) {
		m_name = name;
	}
	return 0L;
}
*///////////////////////////////////////////////////////////////////////


#define WM_COMBOLAYER_SELCHANGE   WM_USER+377

/////////////////////////////////////////////////////////////////////////////
// CComboLayer window

class CComboLayer : public CComboBox
{
// Construction
public:
	CComboLayer();

	void Init(CString strCurLayerName = _T(""));  
	BOOL SetCurrentSelect(AcDbObjectId layerId);
	BOOL SetCurrentSelect(CString strLayer);
	BOOL SetCurrentSelect(int nIndex);

	CString	GetName() { return m_strLayerName; };
	int		GetSelLayerColor();

// Attributes
private:
	CString		   m_strLayerName;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CComboLayer)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CComboLayer();

	// Generated message map functions
protected:
	//{{AFX_MSG(CComboLayer)
	afx_msg void OnSelchange();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COMBOLAYER_H__CE37FD24_86A4_11D2_8A3E_0000C0B28FD8__INCLUDED_)
