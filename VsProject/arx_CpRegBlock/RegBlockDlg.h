#if !defined(AFX_REGBLOCKDLG_H__536BBF03_6C67_4E09_928A_3AC7F564F74D__INCLUDED_)
#define AFX_REGBLOCKDLG_H__536BBF03_6C67_4E09_928A_3AC7F564F74D__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// RegBlockDlg.h : header file
//

#include "PathDisplay.h"
#include "ListCtrlEX.h"
//#include "ComboStyle.h"
#include "DataNaming.h"

/////////////////////////////////////////////////////////////////////////////
// CRegBlockDlg dialog

typedef struct tagATTDATA {
	AcDbObjectId idStyle;
	enum AcDb::TextHorzMode eHorzMode;
	enum AcDb::TextVertMode eVertMode;
	double dSize;
	double dRotate;
	AcDbObjectId idAtt;
} ATTDATA;

class CRegBlockDlg : public CDialog
{
// Construction
public:
	CRegBlockDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CRegBlockDlg();

	BOOL HandleAttribute(int nPos, const AcGePoint3d& ptBase);

// Dialog Data
	//{{AFX_DATA(CRegBlockDlg)
	enum { IDD = IDD_DIALOG_REGBLOCK };
	CComboBox	m_cbDetail;
	CComboBox	m_cbView;
	CListCtrlEx	m_lcXRecord;
	CListCtrlEx	m_lcAttribute;
	CComboStyle	m_cbAttStyle;
	CComboBox	m_cbClass2;
	CComboBox	m_cbClass1;
	BOOL	m_bSelHeight;
	CString	m_strAttJustify;
	double	m_dAttRotate;
	double	m_dAttSize;
	CString	m_strBasePt;
	double	m_dDiameter;
	double	m_dHeight;
	CString	m_strName;
	double	m_dWidth;
	int		m_nSelWD;
	//}}AFX_DATA
	CPathDisplay m_scPath;

	CString m_strINIPath; // path of ini file...
	CString m_strBasePath; // path to save as (register)..
	CString m_strOpenPath; // path to open at..
	CRect m_rectDlg;
	BOOL m_bShowAtt;
	AcGePoint3d m_ptBase;

protected:
	static const TCHAR m_szRegApp[]; 
	static const TCHAR m_szXRecKey[]; 
	CDataNaming m_dataNaming;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CRegBlockDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL ChangeWindowSize(BOOL bShowAtt = TRUE);
	void InitDialog();
	void InitView();
	void InitDetail();
	void InitClass1();
	void InitClass2();
	void GetXRecord();
	void GetAttribute();

//	BOOL PickSize();
//	BOOL PickBasePt();
//	BOOL PickAttPos(AcGePoint3d& ptResult);
	BOOL GetFromFileName(CString strFileName);
	CString GenFileName();
	BOOL SaveXRecord();
	BOOL SetCPFormTag();
	BOOL CompareFilename4Modify(CString strNewName, CString strOldName);
//	BOOL SaveAttribute();
	BOOL CreateFolder(LPCTSTR lpszPath);

	// Generated message map functions
	//{{AFX_MSG(CRegBlockDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnButtonBrowse();
	afx_msg void OnSelchangeComboClass1();
	afx_msg void OnRadioDiameter();
	afx_msg void OnRadioWidth();
	afx_msg void OnCheckHeight();
	afx_msg void OnButtonPick();
	afx_msg void OnButtonPickbase();
	afx_msg void OnButtonAdd1();
	afx_msg void OnButtonDel1();
	afx_msg void OnButtonAdd2();
	afx_msg void OnButtonDel2();
	afx_msg void OnButtonRefresh();
	afx_msg void OnEndlabeleditListAttribute(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEndlabeleditListXrecord(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnButtonInsert();
	afx_msg void OnItemchangedListAttribute(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnButtonModify();
	afx_msg void OnSelchangeComboView();
	afx_msg void OnSelchangeComboClass2();
	//}}AFX_MSG
	afx_msg LRESULT OnStyleSelChanged(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnDocBecameCurrent(WPARAM wParam, LPARAM lParam); // for R15
	afx_msg inline LRESULT onAcadKeepFocus(UINT_PTR, LONG_PTR) { return TRUE; } 	//-- by iknow... 2007.5.3 --//	x64 Migration
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_REGBLOCKDLG_H__536BBF03_6C67_4E09_928A_3AC7F564F74D__INCLUDED_)
