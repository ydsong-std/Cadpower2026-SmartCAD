#if !defined(AFX_COMBOLAYER_H__CE37FD24_86A4_11D2_8A3E_0000C0B28FD8__INCLUDED_)
#define AFX_COMBOLAYER_H__CE37FD24_86A4_11D2_8A3E_0000C0B28FD8__INCLUDED_


#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ComboLayer.h : header file
//

/////////////////////////////////////////////////////////////////////////////
/* Dialog.h Header file에 추가.
	//{{AFX_MSG(CTestDlg)
 	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	afx_msg LRESULT OnLayerSelChange(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnColorSelChange(WPARAM wParam, LPARAM lParam);
 	DECLARE_MESSAGE_MAP()

Dialog.cpp file에 추가.-------------------------------------
	BEGIN_MESSAGE_MAP(CTestDlg, CDialog)
		//{{AFX_MSG_MAP(CTestDlg)
	    //}}AFX_MSG_MAP
		ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChange)
        ON_MESSAGE(WM_LAYERCOLOR_SELCHANGE, OnColorSelChange)
	END_MESSAGE_MAP()

Dialog.cpp file에 추가.------------------------------------------

LRESULT CTestDlg::OnLayerSelChange(WPARAM wParam, LPARAM lParam) 
{
	CWnd *pWnd = (CWnd *)wParam;
	CString name = (char *)lParam;
	if (pWnd->GetDlgCtrlID() == IDC_COMBO1_LAYER) m_name1 = name;
	else if (pWnd->GetDlgCtrlID() == IDC_COMBO2_LAYER) m_name2 = name;
	return 0L;
}
LRESULT CTestDlg::OnColorSelChange(WPARAM wParam, LPARAM lParam) 
{
	CWnd *pWnd = (CWnd *)wParam;
	int color = (int)lParam;
	if (pWnd->GetDlgCtrlID() == IDC_COMBO1_LAYER) m_color1 = color;
	else if (pWnd->GetDlgCtrlID() == IDC_COMBO2_LAYER) m_color2 = color;
	return 0L;
}
*///////////////////////////////////////////////////////////////////////


//#include "ButtonColor.h"

#define WM_COMBOLAYER_SELCHANGE   WM_USER+377
#define WM_LAYERCOLOR_SELCHANGE   WM_USER+378

/////////////////////////////////////////////////////////////////////////////
// CComboLayer window

class CComboLayer : public CComboBox
{
// Construction
public:
	CComboLayer();

	void Init(CString csCurLayerName,
			   int  iEntityColor,
			   UINT idBtnColor,
			   UINT idStaticByLayer,
			   CWnd *pParant);

	void    SetColor(int iColor);
	CString	GetName() { return m_csLayerName; };
	int		GetColor() { return m_iColor; };

private:
	void SpliteString(CString csString,
					   CString &csTitle,
					   CString &csLayerName, 
					   int &iColor,
					   CString &csLineType);

// Attributes
private:
	CWnd*          m_pParant;
	CButtonColor*  m_pBtnColor;
	CWnd*		   m_pStatic;
	CString		   m_csLayerName;
	int			   m_iLayerColor;
	int            m_iColor;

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
