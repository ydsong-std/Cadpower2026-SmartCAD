#if !defined(AFX_DLG_STD_H__27BC8BB1_42DB_48D3_9DF7_944A0818C205__INCLUDED_)
#define AFX_DLG_STD_H__27BC8BB1_42DB_48D3_9DF7_944A0818C205__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Dlg_Std.h : header file
//
#include "PreviewCtrl.h"
//#include "ColorBtn.h"
#include "LayerComboBox.h"
#include "ListCtrlEx.h"
#include "StdTree.h"
/////////////////////////////////////////////////////////////////////////////
// Dlg_Std dialog

class Dlg_Std : public CDialog
{
// Construction
public:
	enum S_TYPE{
			S_H=1,
			S_I=2,
			S_C=3,
			S_CT=4,
			S_L=5,			// ㄱ,ㄴ형강
			S_D=6,			// ㄷ형강
			S_M=7,			// 구조용 각형강
	};
	DWORD m_dwType;

	void InitTree();
	void InitHeader();
	void SetColorBtn();
	void GetLayers();
	void UpdateList(LPCTSTR lpClass1, LPCTSTR lpClass2, LPCTSTR lpCompayName);
	void ListToPreview();
	void GetTreePath(CTreeCtrl& rTreeCtrl, HTREEITEM hTarget, CString& rStrPath);
	void ExpandTreePath(CTreeCtrl& rTreeCtrl, HTREEITEM hRoot, CString StrPath);

	Dlg_Std(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(Dlg_Std)
	//}}AFX_DATA
	enum { IDD = IDD_STD };
	PreviewCtrl	m2_ctrlPreview;
	CLayerComboBox	m5_ctrlLayer;
	CButtonColor	m5_ctrlColor;//-- by iknow... 2006.5.22 --// MFC4.2 충돌로 대체 CColorButton->CButtonColor
	CListCtrlEx	m1_ctrlList;
	CStdTree	m1_ctrlTree;
	int		m4_nYPos;
	int		m4_nXPos;
	CString	m5_sColorName;
	CString	m5_sLayer;
	double	m3_dAngle;

	int m_indexColor;
	CImageList m_cImageList;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Dlg_Std)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(Dlg_Std)
	virtual BOOL OnInitDialog();
	afx_msg void On5Color();
	afx_msg void OnSelchanged1Tree(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnItemchanged1List(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void On4Top();
	afx_msg void On4Left();
	afx_msg void OnChange3Angle();
	afx_msg void OnUpdate3Angle();
	afx_msg void On330();
	afx_msg void On345();
	afx_msg void On390();
	afx_msg void On30();
	afx_msg void OnSelchange5Layer();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	virtual void OnOK();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLG_STD_H__27BC8BB1_42DB_48D3_9DF7_944A0818C205__INCLUDED_)
