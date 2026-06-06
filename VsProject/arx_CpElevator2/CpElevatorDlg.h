#if !defined(AFX_CpElevatorDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_)
#define AFX_CpElevatorDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpElevatorDlg.h : header file
//

#include "resource.h"
#include "CpElevatorDraw.h"
/////////////////////////////////////////////////////////////////////////////
// CpElevatorDlg dialog

class CpElevatorDlg : public CDialog
{
// Construction
public:
	CpElevatorDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CpElevatorDlg();
	
	int		m_nMethod;
	int		m_nDist;		//¶³¾îÁø °Å¸®

	int		m_nType;
	int		m_nElevNum;
	int		m_nMan;
	int		m_nWidth;	
	int		m_nOffset;
	int		m_nInWidth;
	int		m_nInDepth;
	int		m_nOutWidth;
	int		m_nOutDepth;

	void	GetElevInfo(CpElevatorData& elevData);
// Dialog Data
	//{{AFX_DATA(CpElevatorDlg)
	enum { IDD = IDD_EVT_DLG };
	
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpElevatorDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:	
	CpListCtrlEx2	m_ListCtrl;
	int				m_nMaker;
	int				m_nProduct;
	int				m_nNum;
	int				m_nPos;
	
	CStringList		m_OffsetList;
	CString			m_strElevLayer;
	CString			m_strWallLayer;
	int				m_nElevColor;
	int				m_nWallColor;

	CSlideButton	m_btnType1;
	CString			m_strRegPath;
	
	
	CComboLayer			m_cbElevLayer;
	CComboLayer			m_cbWallLayer;
	CAcadColorButton	m_bcElevColor;
	CAcadColorButton	m_bcWallColor;

	void			RegRead();
	void			RegWrite();
	
	void			EnDisMode();
	BOOL			InitImage(int nType);
	void			InitListColumn();
	void			InitListData();
	void			InitMaker();
	void			InitProduct();
	void			InitSpeed();
	CString			GetFileName();
	void			GetSize(CString strSize,int& nWidth,int& nDepth);
	void			SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor);

	// Generated message map functions
	//{{AFX_MSG(CpElevatorDlg)
	virtual BOOL OnInitDialog();	
	virtual void OnOK();	
	afx_msg void OnSelchangeEvtMaker();
	afx_msg void OnSelchangeEvtUse();
	afx_msg void OnSelchangeEvtType();
	afx_msg void OnButtonElevColor();
	afx_msg void OnButtonWallColor();
	afx_msg void OnItemchangedList(NMHDR* pNMHDR, LRESULT* pResult) ;
	afx_msg void OnEvtPoint();
	afx_msg void OnEvtOffset();
	//}}AFX_MSG

	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);	
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CpElevatorDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_)
