#pragma once

// DlgCompSelect dialog

class DlgCompSelect : public CDialog
{
	DECLARE_DYNAMIC(DlgCompSelect)

public:
	DlgCompSelect(CWnd* pParent = NULL);   // standard constructor
	virtual ~DlgCompSelect();

	void LoadComboData();
	void LoadProfile(BOOL bLoad = TRUE);
	BOOL Explorer(CString& rString);

	CString m_strCombo1; 
	CString m_strCombo2;
	CString m_strExplorerUsed;
	CStringArray m_strArrayDwgPath;


// Dialog Data
	enum { IDD = IDD_COMP_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedCompButton1();
	afx_msg void OnBnClickedCompButton2();
	afx_msg void OnCbnSelendokCompCombo1();
	afx_msg void OnCbnSelendokCompCombo2();

protected:
	virtual void OnOK();
public:
	CComboBox m_Combo1, m_Combo2;
};
