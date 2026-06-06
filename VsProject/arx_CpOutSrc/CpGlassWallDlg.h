#if !defined(AFX_CpGlassWallDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_)
#define AFX_CpGlassWallDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpGlassWallDlg.h : header file
//

#include "resource.h"
#include "CpGlassWallDraw.h"
/////////////////////////////////////////////////////////////////////////////
// CpGlassWallDlg dialog

class CpGlassWallDlg : public CDialog
{
// Construction
public:
	CpGlassWallDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CpGlassWallDlg();


	void GetGlassInfo(CpGlassWallData& glassData);
// Dialog Data
	//{{AFX_DATA(CpGlassWallDlg)
	enum { IDD = IDD_GWD_DLG };
	
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpGlassWallDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:	
	int				m_nType;			// 0:커튼월, 1:강화유리벽, 2:칸막이벽
	int				m_nDrawPos;			// 그릴위치(0:왼쪽, 1:가운데, 2:오른쪽)
	int				m_nFrameMode;		// 0: 간격,1:갯수
	int				m_nFrameOffset;		// Frame 간격
	int				m_nFrameNum;		// Frame 갯수
	int				m_nFrameThick;		// Frame 두께
	int				m_nFrameWidth;		// Frame 폭
	int				m_nFrameType;		// 0: 철재,1:목재
	int				m_nWinAlign;		// 창문 위치
	int				m_nDrawType;		// 그리기 방법(0:점선택, 1:객체 선택)
	int				m_nDetail;			// 0: 단순, 1:상세
	int				m_nPanThick;		// 판두께
	BOOL			m_bSill;			// Sill 그리기

	CString			m_strGlassLayer;
	CString			m_strFrameLayer;
	CString			m_strSillLayer;
	int				m_nGlassColor;
	int				m_nFrameColor;
	int				m_nSillColor;	

	CSlideButton		m_btnType;
	CComboLayer			m_cbGlassLayer;
	CComboLayer			m_cbFrameLayer;
	CComboLayer			m_cbSillLayer;

	CAcadColorButton	m_bcGlassColor;
	CAcadColorButton	m_bcFrameColor;
	CAcadColorButton	m_bcSillColor;

	CString			m_strRegPath;

	void			RegRead();
	void			RegWrite();
	
	BOOL			InitImage();		
	void			InitFrameMode();
	void			CurtainMode();
	void			SillMode();
	void			SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor);		

	// Generated message map functions
	//{{AFX_MSG(CpGlassWallDlg)
	virtual BOOL OnInitDialog();	
	virtual void OnOK();	
	afx_msg void OnChangeType(UINT nID);
	afx_msg void OnChangeSide(UINT nID);
	afx_msg void OnChangeFrameMode(int nID);
	afx_msg void OnChangeMethodType();
	afx_msg void OnChangeFrameType();
	afx_msg void OnChangeShowType();
	afx_msg void OnChangePosType();
	afx_msg void OnButtonGlassColor();
	afx_msg void OnButtonFrameColor();
	afx_msg void OnButtonSillColor();

	//}}AFX_MSG
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CpGlassWallDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_)
