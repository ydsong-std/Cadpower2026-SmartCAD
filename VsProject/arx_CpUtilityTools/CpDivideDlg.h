#if !defined(AFX_CPDIVIDEDLG_H__93966729_99F9_428F_B3EB_C82A7ABEA8BA__INCLUDED_)
#define AFX_CPDIVIDEDLG_H__93966729_99F9_428F_B3EB_C82A7ABEA8BA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpDivideDlg.h : header file
//
#include "resource.h"
//#include "CpImageButton.h"
/////////////////////////////////////////////////////////////////////////////
// CpDivideDlg dialog

class CpDivideDlg : public CDialog
{
// Construction
public:
	CpDivideDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CpDivideDlg)
	enum { IDD = IDD_CP_DIVIDE_DLG };
	CButton	m_btnBrowse;
	CComboBox	m_cbBlockList;	
	BOOL	m_bAlignment;		// 기준객체에 절단	
	int		m_nOffset;
	int		m_nCount;
	CString	m_strEntity;
	//}}AFX_DATA
	CButtonST m_btnSelect;
	
	int		GetDoneMode(){ return m_nDoneMode;};
	int		GetType(){ return m_nType;};
	int		GetObjectType(){ return m_nObjectType;};
	BOOL	IsAlignment(){ return m_bAlignment;};
	int		GetCount(){ return m_nCount;};
	int		GetOffset(){ return m_nOffset;};
	CString GetBlockName(){ return m_strBlockName;};

	void	AddObjectList(AcDbObjectIdArray& idArr){ m_idArr.append(idArr);};
	void	GetObjectList(AcDbObjectIdArray& idArr){ idArr = m_idArr;};
	void	SetBasePoint(AcGePoint3d bpt){m_bpt = bpt;};
	AcGePoint3d GetBasePoint(){ return m_bpt;};

	void	SetEntityInfo(int nCount);
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpDivideDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	int		m_nType;        // 기능설정(0:등분, 1:분할)
	int		m_nObjectType; // 배치객체(0:선택객체, 1:지정블럭, 2:점, 3: 절단)
	BOOL    m_bBlockIcon;
	BOOL	m_nDoneMode;
	CString	m_strBlockName;
	CString	m_strRegPath;
	
	AcDbObjectIdArray m_idArr;
	AcGePoint3d		  m_bpt;

	void	InitTypeMode();
	void	InitObjectType();
	void	GetBlockNameList();
	void	RegRead();
	void	RegWrite();
	
	// Generated message map functions
	//{{AFX_MSG(CpDivideDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnCpDivide();
	afx_msg void OnCpMeasure();
	afx_msg void OnCpSelobj();
	afx_msg void OnCpBlock();
	afx_msg void OnCpPoint();
	afx_msg void OnCpSplit();
	afx_msg void OnCpEntity();
	afx_msg void OnCpBrowse();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPDIVIDEDLG_H__93966729_99F9_428F_B3EB_C82A7ABEA8BA__INCLUDED_)
