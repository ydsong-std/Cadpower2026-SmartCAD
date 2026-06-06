#if !defined(AFX_COLUMNDLG_H__17053FB8_C25E_11D2_9096_0060B0B5648C__INCLUDED_)
#define AFX_COLUMNDLG_H__17053FB8_C25E_11D2_9096_0060B0B5648C__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ColumnDlg.h : header file
//

#include "resource.h"
#include "jcombobox.h"
//#include "cbbutton.h"	//-- by iknow... 2006.5.15 --//

/////////////////////////////////////////////////////////////////////////////
// CColumnDlg dialog

class CColumnDlg : public CDialog
{
// Construction
public:
	void SetPreview();
	CColumnDlg(CWnd* pParent = NULL);   // standard constructor
	CCBButton m_preview;
	int m_nColType;

// Dialog Data
	//{{AFX_DATA(CColumnDlg)
	enum { IDD = IDD_COLUMN_DLG };
	CJComboBox	m_StlList;
	int		m_nHorSize;
	int		m_nHorPos;
	int		m_nVerSize;
	int		m_nVerPos;
	BOOL	m_bFinChk;
	int		m_nFinThk;
	BOOL	m_bHatchChk;
	int		m_nHatchThk;
	BOOL	m_bColRotateChk;
	int		m_nColRotateAng;
	BOOL	m_bStlRotateChk;
	int		m_nStlRotateAng;
	BOOL	m_bAutoBreak;
	int		m_nMethod;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CColumnDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL						InitType();
	BOOL						InitStlList();
	BOOL						InitFinish();
	BOOL						InitHatch();
	BOOL						InitColRotate();
	BOOL						InitStlRotate();

	void							DataParsing(CString info, CString& szHeight, CString& szWidth, CString& szWeb, CString& szFlange);
	void							SetSteelList(CString szDatFile);

	// Generated message map functions
	//{{AFX_MSG(CColumnDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnColumnType();
	afx_msg void OnColumnDetail();
	afx_msg void OnColumnLayer();
	afx_msg void OnColumnUndo();
	afx_msg void OnColumnHelp();
	afx_msg void OnChangeColumnHorsize();
	afx_msg void OnChangeColumnVersize();
	afx_msg void OnChangeColumnHorpos();
	afx_msg void OnChangeColumnVerpos();
	afx_msg void OnSelchangeColumnStlsizeList();
	afx_msg void OnColumnFinchk();
	afx_msg void OnChangeColumnFinthk();
	afx_msg void OnColumnHatchchk();
	afx_msg void OnChangeColumnHatchthk();
	afx_msg void OnColumnColrotChk();
	afx_msg void OnChangeColumnColrotAng();
	afx_msg void OnColumnStlrotChk();
	afx_msg void OnChangeColumnStlrotAng();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COLUMNDLG_H__17053FB8_C25E_11D2_9096_0060B0B5648C__INCLUDED_)
