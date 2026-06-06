#if !defined(AFX_PLOTSETTINGDLG_H__19ACC791_690B_4C71_9653_4AE89C139E20__INCLUDED_)
#define AFX_PLOTSETTINGDLG_H__19ACC791_690B_4C71_9653_4AE89C139E20__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PlotSettingDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPlotSettingDlg dialog

static const UINT WM_POWERPLOT_MSG= RegisterWindowMessage( _T("PowerPlotMsg") );

class CPlotSettingDlg : public CDialog
{
// Construction
public:
	CPlotSettingDlg(CWnd* pParent = NULL);   // standard constructor


// Dialog Data
	//{{AFX_DATA(CPlotSettingDlg)
	enum { IDD = IDD_PLOTSET_DLG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPlotSettingDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HWND m_hAcadWnd;
	// Generated message map functions
	//{{AFX_MSG(CPlotSettingDlg)
	virtual BOOL OnInitDialog();

	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
//	CString m_strDevice;
//	CStringArray m_arrMediaName;
//	CString m_strMedia, m_strMediaTemp;

	CString m_strMediaTemp;
//	CString m_strCTB, m_strSTB;
//	int m_nUnits;
//	int m_nType;
//	int m_nRotation;
//	int m_nScale;



	BOOL m_bCenter;
	CString m_strOffsetX;
	CString m_strOffsetY;

	BOOL m_bSc2Fit;
	BOOL m_bLWeight;

	CComboBox m_comboDevice, m_comboMedia;
	CComboBox m_comboCTB, m_comboSTB;

	CComboBox m_comboRotation, m_comboScale;

	CComboBox m_comboType;
	CString m_strTypeDetail;

	CString m_strScUnits;
	CString m_strScMUnits;

	CString m_strCopies;

	CPlotItemList* m_pItemList;

	AcDbObjectId GetLayoutId(void);

	bool UpdateProfile(bool bGet);
	bool UpdateDlg(bool bGet);

	bool FillDevice(void);
	bool FillMedia(void);
	bool FillCtbStb(void);

	afx_msg void OnCbnSelchangeComboDevice();
	afx_msg void OnCbnSelchangeComboMedia();
	afx_msg void OnBnClickedButtonPc3();
	afx_msg void OnBnClickedButtonCtb();
	afx_msg void OnBnClickedButtonStb();

	void SetPlotItemList(CPlotItemList* pItemList);
	void LoadPlotItemData();
	void SavePlotItemData();

	afx_msg void OnBnClickedOk();
	afx_msg void OnDestroy();

	afx_msg void OnBnClickedCheckSc2fit();
	afx_msg void OnBnClickedCheckPlot2cen();
	afx_msg void OnCbnSelchangeComboRotation();
	afx_msg void OnCbnSelchangeComboType();
	afx_msg void OnEnKillfocusEditScMunits();
	afx_msg void OnEnKillfocusEditScUnits();
	afx_msg void OnCbnSelchangeComboScale();
	afx_msg void OnBnClickedButtonAddpc3();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PLOTSETTINGDLG_H__19ACC791_690B_4C71_9653_4AE89C139E20__INCLUDED_)
