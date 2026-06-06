#if !defined(AFX_BIZLIBDLG_H__442BB3CE_313B_43EE_B36D_D8366CB2AB99__INCLUDED_)
#define AFX_BIZLIBDLG_H__442BB3CE_313B_43EE_B36D_D8366CB2AB99__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// BizLibDlg.h : header file
//

#include "DirTreeCtrl.h"
//#include "PathDisplay.h"
#include "ImageListCtrl.h"
//#include "AcadColorButton.h"
#include "ComboLayer.h"
//#include "MyHyperLink.h"
#include "HyperlinkStatic.h"

/////////////////////////////////////////////////////////////////////////////
// CBizLibDlg dialog

class CBizLibDlg : public CDialog
{
// Construction
public:
	CBizLibDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CBizLibDlg();

	void DWGSearch(LPCTSTR lpszPath);
	void SetColor();
	CString GetTitleName(CString filename);
	BOOL LoadFileInfo(CString FileName);
	BOOL PutWallOpenData();
	BOOL GetConfigData();
	BOOL SetConfigData();
	BOOL GetLinkAddr(LPCTSTR lpszPath);

// Dialog Data
	//{{AFX_DATA(CBizLibDlg)
	enum { IDD = IDD_DIALOG_BIZLIB };
	CDirTreeCtrl	m_tcExplorer;
	CHyperlinkStatic	m_scHPLink;
	CListCtrl	m_lcXRecord;
	CComboLayer	m_cbLayer;
	CAcadColorButton	m_bcColor;
	BOOL	m_bDirect;
	BOOL	m_bIntoWall;
	BOOL	m_bRelPoint;
	double	m_dAngle;
	CString	m_strRelPoint;
	double	m_dScaleX;
	double	m_dScaleY;
	CString	m_strToName;
	int		m_bDetail;
	//}}AFX_DATA
	CImageListCtrl	m_ImgListCtrl;

	int m_nSelIndex;
	CString m_strSelFileName;
	int m_nColorIndex;
	CString m_strLayer;	// Ãß°¡..

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBizLibDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	//}}AFX_VIRTUAL

// Implementation
protected:
	CString m_strRootPath, m_strLastPath;
	HBITMAP m_hBitmap;

	// Generated message map functions
	//{{AFX_MSG(CBizLibDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnButtonColor();
	afx_msg void OnButtonPath();
	afx_msg void OnCheckIntowall();
	afx_msg void OnSelchangeComboLayer();
	afx_msg void OnSelchangedTreeDir(NMHDR* pNMHDR, LRESULT* pResult);
	virtual void OnOK();
	afx_msg void OnRadioListmode();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BIZLIBDLG_H__442BB3CE_313B_43EE_B36D_D8366CB2AB99__INCLUDED_)
