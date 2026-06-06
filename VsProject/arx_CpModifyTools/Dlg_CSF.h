#if !defined(AFX_DLG_CSF_H__2083308B_16C3_11D5_ADBA_00A024288064__INCLUDED_)
#define AFX_DLG_CSF_H__2083308B_16C3_11D5_ADBA_00A024288064__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Dlg_CSF.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// Dlg_CSF dialog


#include "resource.h"
#include "ListCtrlEx.h"
#include "maEraseList.h"


class Dlg_CSF : public CDialog
{
// Construction
public:

	maEraseList m_pList;	// added by iknow
	int *m_pColor;
	int m_nColNum;
	int m_nSelectColor;

	void SetColorPtr(int *pColor);
	void SetColorNum(int nNum);
	int GetSelectColor();
	void InitMatListHeader();
	void InitMatList();


	Dlg_CSF(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(Dlg_CSF)
	enum { IDD = IDD_CSF };
	CListCtrlEx	m_ctrlEraseList;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Dlg_CSF)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(Dlg_CSF)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLG_CSF_H__2083308B_16C3_11D5_ADBA_00A024288064__INCLUDED_)
