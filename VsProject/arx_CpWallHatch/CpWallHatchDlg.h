#if !defined(AFX_CpWallHatchDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_)
#define AFX_CpWallHatchDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpWallHatchDlg.h : header file
//

#include "resource.h"
#include "CpHatchListCtrl.h"
#include "CpWallHatchInfo.h"
#include "CpWallHatchDraw.h"
/////////////////////////////////////////////////////////////////////////////
// CpWallHatchDlg dialog

class CpWallHatchDlg : public CDialog
{
// Construction
public:
	CpWallHatchDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CpWallHatchDlg();	
	
	void	GetWallHatchInfo(CpWallHatchData& whdData);
// Dialog Data
	//{{AFX_DATA(CpWallHatchDlg)
	enum { IDD = IDD_WHD_DLG };
	
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpWallHatchDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL
private:
	CListBox			m_wallList;
	CHatchListCtrl		m_hatchList;
	CWallHatchInfoList	m_whdInfo;
	CStringList			m_hpatList;
	CSlideButton		m_hImage;	
	
	CString				m_strRegPath;
	int					m_nWallIndex;

	void		InitWallListData();
	void		InitHatchListData();
	void		ReadHatchPattern();
	CString		GetHatchName(TCHAR* buffer); 
	void		AddHatchInfo(CString strHatch,CString strLayer,int nColor,double scale);
	void		InitImage(CString strName);
	BOOL		ReadWallHatchInfo();
	void		RegRead();
	void		RegWrite();
// Implementation
protected:	
	
	// Generated message map functions
	//{{AFX_MSG(CpWallHatchDlg)
	virtual BOOL OnInitDialog();	
	virtual void OnOK();		
	afx_msg void OnWallTypeAdd();
	afx_msg void OnWallTypeDelete();
	afx_msg void OnWallTypeCopy();
	afx_msg void OnHatchTypeAdd();
	afx_msg void OnHatchTypeDelete();
	afx_msg void OnHatchTypeCopy();
	afx_msg void OnClickWhdHlist(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDblclkWhdHlist(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDblclkWhdWlist();
	afx_msg void OnSelchangeWhdWlist();
	//}}AFX_MSG
	
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CpWallHatchDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_)
