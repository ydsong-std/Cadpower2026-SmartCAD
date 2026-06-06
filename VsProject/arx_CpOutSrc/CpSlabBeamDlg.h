#if !defined(AFX_CpSlabBeamDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_)
#define AFX_CpSlabBeamDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpSlabBeamDlg.h : header file
//

#include "resource.h"
/////////////////////////////////////////////////////////////////////////////
// CpSlabBeamDlg dialog

class CpSlabBeamDlg : public CDialog
{
// Construction
public:
	CpSlabBeamDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CpSlabBeamDlg();

// Dialog Data
	//{{AFX_DATA(CpSlabBeamDlg)
	enum { IDD = IDD_SLB_DLG };
	
	//}}AFX_DATA

	int				GetSlabThick() const
	{ return m_nSlabThick; }
	void			SetSlabThick(const int nSlabThick)
	{ m_nSlabThick = nSlabThick; }

	int				GetSlabPos() const
	{ return m_nSlabPos; }
	void			SetSlabPos(const int nSlabPos)
	{ m_nSlabPos = nSlabPos; }


	int				GetOBeamThick() const
	{ return m_nOBeamThick; }
	void			SetOBeamThick(const int nOBeamThick)
	{ m_nOBeamThick = nOBeamThick; }

	int				GetOBeamHeight() const
	{ return m_nOBeamHeight; }
	void			SetOBeamHeight(const int nOBeamHeight)
	{ m_nOBeamHeight = nOBeamHeight; }

	int				GetOBeamOffset() const
	{ return m_nOBeamOffset; }
	void			SetOBeamOffset(const int nOBeamOffset)
	{ m_nOBeamOffset = nOBeamOffset; }

	BOOL			GetIsCBeam() const
	{ return m_bCBeam; }
	void			SetIsCBeam(const BOOL bCBeam)
	{ m_bCBeam = bCBeam; }

	int				GetCBeamThick() const
	{ return m_nCBeamThick; }
	void			SetCBeamThick(const int nCBeamThick)
	{ m_nCBeamThick = nCBeamThick; }

	int				GetCBeamHeight() const
	{ return m_nCBeamHeight; }
	void			SetCBeamHeight(const int nCBeamHeight)
	{ m_nCBeamHeight = nCBeamHeight; }

	int				GetCBeamOffset() const
	{ return m_nCBeamOffset; }
	void			SetCBeamOffset(const int nCBeamOffset)
	{ m_nCBeamOffset = nCBeamOffset; }

	int				GetIBeamThick() const
	{ return m_nIBeamThick; }
	void			SetIBeamThick(const int nIBeamThick)
	{ m_nIBeamThick = nIBeamThick; }

	int				GetIBeamHeight() const
	{ return m_nIBeamHeight; }
	void			SetIBeamHeight(const int nIBeamHeight)
	{ m_nIBeamHeight = nIBeamHeight; }

	int				GetIBeamOffset() const
	{ return m_nIBeamOffset; }
	void			SetIBeamOffset(const int nIBeamOffset)
	{ m_nIBeamOffset = nIBeamOffset; }


	CString			GetLayer() const
	{ return m_szLayer; }
	void			SetLayer(const CString szLayer)
	{ m_szLayer = szLayer; }

	int				GetColor() const
	{ return m_nColor; }
	void			SetColor(const int nColor)
	{ m_nColor = nColor; }

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpSlabBeamDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	int				m_nSlabThick;
	int				m_nSlabPos;
	int				m_nOBeamThick;
	int				m_nOBeamHeight;
	int				m_nOBeamOffset;
	BOOL			m_bCBeam;
	int				m_nCBeamThick;
	int				m_nCBeamHeight;
	int				m_nCBeamOffset;
	int				m_nIBeamThick;
	int				m_nIBeamHeight;
	int				m_nIBeamOffset;

	CString			m_szLayer;
	int				m_nColor;

	CComboLayer			m_cbLayer;
	CAcadColorButton	m_bcColor;


	CSlideButton	m_btnType;
	CString			m_strRegPath;

	void			RegRead();
	void			RegWrite();
	
	BOOL			InitImage();	
	void			ResetCenBeamData();
	void			SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor);
	

	// Generated message map functions
	//{{AFX_MSG(CpSlabBeamDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnChangeSlbSlabThick();
	afx_msg void OnChangeSlbBeamThick();
	afx_msg void OnChangeSlbBeamHeight();
	afx_msg void OnChangeSlbBeamOffset();
	afx_msg void OnSlbCbeamExist();
	afx_msg void OnChangeSlbCbeamThick();
	afx_msg void OnChangeSlbCbeamHeight();
	afx_msg void OnChangeSlbCbeamOffset();	
	virtual void OnOK();
	afx_msg void OnButtonColor();	
	//}}AFX_MSG
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CpSlabBeamDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_)
