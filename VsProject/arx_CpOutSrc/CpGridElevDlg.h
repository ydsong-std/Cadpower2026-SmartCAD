#if !defined(AFX_CpGridElevDlg_H__15D1C4A1_7A69_11D3_B7AE_52544C0A88B5__INCLUDED_)
#define AFX_CpGridElevDlg_H__15D1C4A1_7A69_11D3_B7AE_52544C0A88B5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpGridElevDlg.h : header file
//

#include "Resource.h"
#include "CpGridElevDraw.h"

/////////////////////////////////////////////////////////////////////////////
// CpGridElevDlg dialog

class CpGridElevDlg : public CDialog
{
// Construction
public:
	CpGridElevDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CpGridElevDlg();

	void GetGridInfo(CpGridElevData& gridData);

// Dialog Data
	//{{AFX_DATA(CpGridElevDlg)
	enum { IDD = IDD_DSE_DLG };
	
	//}}AFX_DATA

	
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpGridElevDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

private:
	CString		m_strUpperLevel;		// 지상층
	CString		m_strBottomLevel;		// 지하층
	CString		m_strBubble;			// 주열
	BOOL		m_bBubbleDraw;			// 주열 그리기
	int			m_nSymType;				// 심볼유형
	int			m_nSymPos;				// 심볼위치
	//int			m_nLevelPos;			// 층고위치
	CString		m_strSymTextStyle;		// 심볼 문자 유형
	double		m_dSymTextHeight;		// 심볼 문자 크기
	double		m_dGlPos;				// GL.위치
	//int			m_nDimPos;				// 치수위치
	
	BOOL		m_bDimLeft;
	BOOL		m_bDimRight;
	BOOL		m_bDimTop;
	BOOL	    m_bDimBottom;

	CString		m_strDimStyle;			// 치수유형
	double		m_dBubDia;				// 주열 지름
	double		m_dBubLen;				// 주열 길이
	double		m_dBubTextHeight;		// 주열 문자 크기
	int			m_nBubType;				// 주열 유형
	CString		m_strCenLayer;			// 중심선 레이어
	CString		m_strSymLayer;			// 심볼 레이어
	CString		m_strTxtLayer;			// 문자 레이어
	CString		m_strDimLayer;			// 치수 레이어
	int			m_nCenColor;			// 중심선 색상
	int			m_nSymColor;			// 심볼 색상
	int			m_nTxtColor;			// 문자 색상
	int			m_nDimColor;			// 치수 색상

	CSlideButton		m_btnType;
	CComboLayer			m_cbCenLayer;
	CComboLayer			m_cbSymLayer;
	CComboLayer			m_cbTxtLayer;
	CComboLayer			m_cbDimLayer;
	CAcadColorButton	m_bcCenColor;
	CAcadColorButton	m_bcSymColor;
	CAcadColorButton	m_bcTxtColor;
	CAcadColorButton	m_bcDimColor;

	CString		m_strRegPath;
	void		RegRead();
	void		RegWrite();
	void		SetSumData(int nId,CString strTemp1,CString strTemp2);
	int			CalSum(CString strTemp);
	int			CalOneSum(CString strTemp);
	void		InitSymType();
	void		SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor);

// Implementation
protected:


	// Generated message map functions
	//{{AFX_MSG(CpGridElevDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeDsdFrameAlign();
	afx_msg void OnSelchangeSymbolType();
	afx_msg void OnSelchangeSymbolPos();
	afx_msg void OnSelchangeLevelPos();
	afx_msg void OnSelchangeSymbolTextStyle();	
	afx_msg void OnSelchangeDimStyle();
	afx_msg void OnSelchangeBubbleType();
	afx_msg void OnKillfocusUpperLevel();
	afx_msg void OnKillfocusBottomLevel();
	virtual void OnOK();
	afx_msg void OnButtonCenColor();
	afx_msg void OnButtonSymColor();
	afx_msg void OnButtonTxtColor();
	afx_msg void OnButtonDimColor();
	//}}AFX_MSG
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CpGridElevDlg_H__15D1C4A1_7A69_11D3_B7AE_52544C0A88B5__INCLUDED_)
