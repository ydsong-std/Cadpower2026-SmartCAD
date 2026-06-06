#if !defined(AFX_TABLEDLG_H__86F462C1_5DC1_11D2_8DD1_0000C05171EC__INCLUDED_)
#define AFX_TABLEDLG_H__86F462C1_5DC1_11D2_8DD1_0000C05171EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// TableDlg.h : header file
//
#include "editex.h"
#include "afxtempl.h"

struct _NumBuf {
	int type; //0 : 숫자   1 : 연산자
	double data;
};
/////////////////////////////////////////////////////////////////////////////
// CTableDlg dialog

class CTableDlg : public CDialog
{
// Construction
public:
	void LoadProfile();
	void SaveProfile();
	void ColumnErrorMsg();
	void RowErrorMsg();
	BOOL StrFilter(CString _STR, double &data, CList<_NumBuf *, _NumBuf *> &DL);
	BOOL SumRow();
	BOOL SumColumn();
	void BtnStatus();
	CTableDlg(CWnd* pParent = NULL);   // standard constructor
	~CTableDlg();

	CList<_NumBuf *, _NumBuf *> m_column_list;
	CList<_NumBuf *, _NumBuf *> m_row_list;

// Dialog Data
	//{{AFX_DATA(CTableDlg)
	enum { IDD = IDD_TABLE_DLG };
	CEditEx	m_rowctrl;
	CEditEx	m_columnctrl;
	CString	m_column_array;
	int		m_column_count;
	double	m_column_height;
	BOOL	m_count_check;
	double	m_inner_line_width;
	int		m_insert_method;
	double	m_insert_x;
	double	m_insert_y;
	BOOL	m_outer_line_width_check;
	double	m_outer_line_width;
	CString	m_row_array;
	int		m_row_count;
	double	m_row_width;
	BOOL	m_space_check;
	int		m_draw_base;
	int		m_draw_align;
	BOOL	m_inner_line_width_check;
	double	m_column_array_sum;
	double	m_row_array_sum;
	int		m_draw_align2;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTableDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CTableDlg)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnDrawBaseR1();
	afx_msg void OnDrawBaseR2();
	afx_msg void OnInsertMethodRadio1();
	afx_msg void OnInsertMethodRadio2();
	afx_msg void OnKillfocusColumnArrayE();
	afx_msg void OnKillfocusRowArrayE();
	afx_msg void OnCountCheck();
	afx_msg void OnSpaceCheck();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

extern CTableDlg _TableDlg;

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TABLEDLG_H__86F462C1_5DC1_11D2_8DD1_0000C05171EC__INCLUDED_)
