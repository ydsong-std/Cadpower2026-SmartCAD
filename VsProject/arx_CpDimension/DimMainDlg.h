#if !defined(AFX_DIMMAINDLG_H__C11DB4A6_4BEA_42FD_A89A_101FADC32C45__INCLUDED_)
#define AFX_DIMMAINDLG_H__C11DB4A6_4BEA_42FD_A89A_101FADC32C45__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DimMainDlg.h : header file
//

#include "resource.h"
//#include "SymbolTableCombo.h"
//#include "CBButton.h"
//#include "AcadColorButton.h"

#include "IconComboBox.h" //#include "ComboEx.h" //-- by iknow... 2003.08.01 --// 리소스 문제로 교체.


/////////////////////////////////////////////////////////////////////////////
// CDimMainDlg dialog

class CDimMainDlg : public CDialog
{
// Construction
public:
	CDimMainDlg(CWnd* pParent = NULL);   // standard constructor

	void	SaveProfile();
	void	LoadProfile();

	void	UpdateDialog();
	void	SaveDimstyleData(const TCHAR* pszStyle);	

	void	LoadDimstyleData();
	void	LoadDimstyleData(const TCHAR* pszStyle); // 치수유형에 따른 값 로딩.	
	void	LoadDimstyleData(AcDbObjectId idStyle);

	void	InitArrowCombo();
	void	LoadToolTips(bool bInit);
	void	LoadMethodBitmap(bool bInit);
	void	SetColor(CAcadColorButton& rCButn, int nClr);

	AcDbObjectId		GetSelDimstyleId();
	Acad::ErrorStatus	SaveDimstyle2DWT(const TCHAR* pszStyle);	


	bool				m_bMod;			// 대화상자 변경 체크.
	CString				m_strDimSty;	// 선택된 유형을 기록.
	CString				m_strDimtxsty;
	CTabCtrl			m_tabMain;
	SymbolTableCombo	m_cmbDimstyle;
	SymbolTableCombo	m_cmbDimTxsty;
	CAcadColorButton	m_btnTextClr;
	CAcadColorButton	m_btnLineClr;
	CAcadColorButton	m_btnAssistClr;
	CCBButton			m_btnMethod[8];
	CCBButton			m_btnArrow[8];
	IconComboBox		m_cmbArrow1;		//-- by iknow... 2003.08.01 --//
	IconComboBox		m_cmbArrow2;

// Dialog Data
	//{{AFX_DATA(CDimMainDlg)
	enum { IDD = IDD_DIM_MAIN };
	int		m_nSelTab;
	int		m_nMethod;
	BOOL	m_bByCpScale;
	BOOL	m_bExplode;
	BOOL	m_bBaseDraw;
	BOOL	m_bFixMode;
	BOOL	m_bReDef;
	BOOL	m_bSameArrow;
	double	m_dFixLength;
	double	m_dCpScale;
	double	m_dDimtxt;
	double	m_dDimgap;
	double	m_dDimdli;
	double	m_dDimexo;
	double	m_dDimscale;
	double	m_dBlockHeight;
	double	m_dBlockWidth;
	int		m_nUseDec;
	int		m_nUpDraw;
	int		m_nUseComma;
	int		m_nUseMiter;
	int		m_nOptHVA;
	int		m_nOptUpDn;
	int		m_nOptMaAt;
	int		m_nDimdec;
	int		m_nTextClr;
	int		m_nLineClr;
	int		m_nAssistClr;
	CString	m_strArrow1;
	CString	m_strArrow2;
	//}}AFX_DATA
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDimMainDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL
// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDimMainDlg)
	afx_msg void OnSelchangeTabMain(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnCommaCheck();
	afx_msg void OnMiterCheck();
	afx_msg void OnUpCheck();
	afx_msg void OnSosuCheck();
	afx_msg void OnTextColor();
	afx_msg void OnLineColor();
	afx_msg void OnAssistColor();
	afx_msg void OnDimstyleDdim();
	afx_msg void OnTextstyle();
	afx_msg void OnDimstyleAdd();
	afx_msg void OnDimstyleDel();
	afx_msg void OnDimstyleRen();
	afx_msg void OnSameArrowCheck();	
	afx_msg void OnApplyBtn();
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeComboArrow1();
	afx_msg void OnSelchangeComboArrow2();
	afx_msg void OnCloseupComboArrow1();
	afx_msg void OnCloseupComboArrow2();
	//}}AFX_MSG
	afx_msg void OnBtnClicked();
	afx_msg void OnEditBoxChange();
	afx_msg LRESULT OnSelchangeCmbo(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//	afx_msg void OnNewArrowCheck();

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIMMAINDLG_H__C11DB4A6_4BEA_42FD_A89A_101FADC32C45__INCLUDED_)
