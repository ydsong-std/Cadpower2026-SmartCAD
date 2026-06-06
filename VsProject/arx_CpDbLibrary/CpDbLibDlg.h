#if !defined(AFX_CPDBLIBDLG_H__BAC83E5A_BD48_443F_AA5E_513389D3BFC6__INCLUDED_)
#define AFX_CPDBLIBDLG_H__BAC83E5A_BD48_443F_AA5E_513389D3BFC6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpDbLibDlg.h : header file
//

#include "GridCtrl4DbLib.h"

#include "ImgButton.h"
//#include "AcadColorButton.h"

#include "ComboLayer.h"
#include "LibDraw.h"
#include "Picture.h"


/////////////////////////////////////////////////////////////////////////////
// CpDbLibDlg dialog

class CpDbLibDlg : public CDialog
{
// Construction
public:

	BOOL SaveListData(CString strFile);
	void SetColor();
	void SetBmp(const LibData &data);
	void SetImage(const LibData& data);

	void LoadProfile(BOOL bLoad = TRUE);

	void InitListData();
	BOOL LoadListData(const CString& strFile);
	CpDbLibDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CpDbLibDlg)
	enum { IDD = IDD_DIALOG_DBLIB };
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpDbLibDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL
	GridCtrl4DbLib m_GridCtrl;
//-- by iknow... 2007.4.24 --//
	CStatic m_Bmp, m_Img;
	CPicture m_picBmp, m_picImg;
	//CImgButton m_btnImg;
	//CImgButton m_btnBmp;

	CAcadColorButton	m_bcColor;
	CComboLayer			m_cbLayer;
	CString				m_strLayer;
	int					m_nColorIndex;

	BOOL				m_bOpenDraw;
	int					m_nSelection;

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CpDbLibDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnStaticGrid();
	afx_msg void OnButtonExport();
	afx_msg void OnButtonImport();
	afx_msg void OnButtonColor();
	virtual void OnOK();
	afx_msg void OnButtonSave();
	afx_msg void OnButtonAdd();
	//}}AFX_MSG
	afx_msg void OnGridSelChange(NMHDR* pNotifyStruct, LRESULT* result);
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPDBLIBDLG_H__BAC83E5A_BD48_443F_AA5E_513389D3BFC6__INCLUDED_)
