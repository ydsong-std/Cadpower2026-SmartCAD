#if !defined(AFX_BARTYPEDLG_H__838EA3F2_B976_4F49_AE9F_43135673B430__INCLUDED_)
#define AFX_BARTYPEDLG_H__838EA3F2_B976_4F49_AE9F_43135673B430__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TypeDlg.h : header file
//
#include "resource.h"
/////////////////////////////////////////////////////////////////////////////
// TypeDlg dialog
typedef CArray<int, int> NARRAY;

class TypeDlg : public CDialog
{
// Construction
public:
	TypeDlg(CWnd* pParent = NULL);

	CPoint	m_post;
	int		m_iType;
	int		m_index;
	int		m_type;		

	int				m_CurScrollPos;
	NARRAY	    	m_imageList;
	CStringArray    m_NameList;
	CBitmap			m_Bitmap[3];

	void	setImage();
	void	SetSelect(int index);
	static void LoadBitmap(CBitmap& Bitmap, int image, LPCTSTR simage=NULL);

// Dialog Data
	//{{AFX_DATA(CBarTypeDlg)
	enum { IDD = IDD_TYPE_DLG };
	CScrollBar	m_ScrollBar;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBarTypeDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CBarTypeDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnPaint();
	afx_msg void OnImage1();
	afx_msg void OnImage2();
	afx_msg void OnImage3();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BARTYPEDLG_H__838EA3F2_B976_4F49_AE9F_43135673B430__INCLUDED_)
