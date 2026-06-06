#if !defined(AFX_CPAOLEADERDLG_H__C7F1AC66_CBBD_44AD_AE73_A9474DCC522B__INCLUDED_)
#define AFX_CPAOLEADERDLG_H__C7F1AC66_CBBD_44AD_AE73_A9474DCC522B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpAoLeaderDlg.h : header file
//

#include "resource.h"
#include "CBButton.h"
#include "GsPreviewCtrl.h"
#include "AcUiArrowCombo.h"
#include "AcUiColorCombo.h"
//#include "SymbolTableCombo.h"



/////////////////////////////////////////////////////////////////////////////
// CpAoLeaderDlg dialog

class CpAoLeaderDlg : public CDialog
{
// Construction
public:
	CpAoLeaderDlg(CWnd* pParent = NULL);	// standard constructor
	virtual ~CpAoLeaderDlg();				//-- by iknow... 2003.06.24 --//

	void setLeaderId(AcDbObjectId ledId)	{ m_LeaderId = ledId; }

	void loadBitmap();
	void Dimstyle2Dlg();
	void UpdateGsPreview();

	void saveProfile();
	void loadProfile();

	void saveAnnotItem();
	void loadAnnotItem();
	void reloadAnnotItemCmbo(); // 주석 아이템 로드하기.

// Dialog Data
	//{{AFX_DATA(CpAoLeaderDlg)
	enum { IDD = IDD_DIALOG_LED };
	//}}AFX_DATA
	double	m_dimtxt;
	double	m_dimscale;
	double	m_dimgap;
	double	m_dimasz;
//	CStatic				m_GsPreview;
	CGsPreviewCtrl		m_GsPreview;
	AcUiArrowCombo		m_DimldrblkCmbo;
	AcUiColorCombo		m_DimclrdCmbo, m_DimclrtCmbo;
	SymbolTableCombo	m_DimTxstyCmbo, m_DimstyleCmbo, m_LayerCombo;
	AcDbDimStyleTableRecord *m_pDimData;// 변수 임시저장..
	bool			m_bMod;				// 대화상자 변경 체크.
	AcDbObjectId	m_LeaderId;
	int		m_ldrType;   
	CString	m_dimstyle;
	CString	m_layer;
	CString	m_Annot;
	CStringArray	m_AnnotItem;
	CComboBox		m_AnnotCmbo;
	CCBButton		m_TypeButn[4];

	AcDbVoidPtrArray m_TempEnts;	// 프리뷰에 사용된 객체 포인터..


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpAoLeaderDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CpAoLeaderDlg)
	virtual BOOL OnInitDialog();
	virtual void OnCancel();
	virtual void OnOK();
	afx_msg void OnApplyButn();
	afx_msg void OnDimstyleButn();
	afx_msg void OnDimstyleAdd();
	afx_msg void OnDimstyleDel();
	afx_msg void OnDimstyleRen();
	afx_msg void OnDimtxstyButn();
	afx_msg void OnModArrowButn();
	afx_msg void OnAdditemButn();
	afx_msg void OnRemitemButn();
	afx_msg void OnItemupButn();
	afx_msg void OnItemdownButn();
	afx_msg void OnSelchangeAnnotitemCmbo();
	//}}AFX_MSG
	afx_msg void OnRadio();
	afx_msg void OnEditBoxChange();
	afx_msg LRESULT OnSelchangeCmbo(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};


//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPAOLEADERDLG_H__C7F1AC66_CBBD_44AD_AE73_A9474DCC522B__INCLUDED_)
