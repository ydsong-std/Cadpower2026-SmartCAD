#pragma once

#include "ComboLayer2.h"
// AreaDlg2 dialog

class AreaDlg2 : public CDialog
{
	DECLARE_DYNAMIC(AreaDlg2)

public:
	AreaDlg2(CWnd* pParent = NULL);   // standard constructor
	virtual ~AreaDlg2();

	static BOOL StartDlg();
	static BOOL EndDlg();
	static AreaDlg2* GetPtr()	{ return m_pDlg; }
	static AreaDlg2* m_pDlg;

	void InitListCtrl(CXListCtrl& list);

	void LoadProfile(BOOL bLoad);
	void SetColor(CComboLayer2& cbLayer, CAcadColorButton& bcColor, int nColor);
	void ResizeContol(int cx, int cy);

	int	InputArea(CString& rStrResult);									// 실패0, 산식1, 구적치2...
	BOOL Calc(LPCTSTR lpszFormula, int nPrec, CString& rStrResult);		// 실패0, 
	void UpdateList();

	void LoadListData(LPCTSTR lpszSectionName = NULL);
	void SaveListData(LPCTSTR lpszSectionName = NULL);

	CXListCtrl	m_List;
	int			m_nEdt0, m_nEdt1, m_nEdt2;

	SymbolTableCombo m_cmboText;

	CString		m_strTextStyle;
	double		m_dTextSize;

	CComboLayer2 m_cmboLayer0, m_cmboLayer1;
	CString		m_strLayer0, m_strLayer1;

	CAcadColorButton	m_btnClr0, m_btnClr1;
	int					m_nClr0, m_nClr1;

	UINT	m_nDefWidth, m_nDefHeight;

// Dialog Data
	enum { IDD = IDD_AREA2_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnOK();
	virtual void OnCancel();
	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnBnClickedAcaButtonIns();
	afx_msg void OnBnClickedAcaButtonTbl();
	afx_msg void OnBnClickedAcaButtonAdd();
	afx_msg void OnBnClickedAcaButtonDel();
	afx_msg void OnBnClickedAcaButtonCls();
	afx_msg void OnBnClickedAcaButtonCal();
	afx_msg void OnBnClickedTcrButton0();
	afx_msg void OnBnClickedTcrButton1();
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);
	afx_msg void OnGetMinMaxInfo(MINMAXINFO FAR* lpMMI);
	afx_msg void OnSize(UINT nType, int cx, int cy);

	afx_msg inline LRESULT onAcadKeepFocus(UINT_PTR, LONG_PTR) { return TRUE; }
};

inline AreaDlg2* AreaDlg2Ptr()	{ return AreaDlg2::GetPtr(); }