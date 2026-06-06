#pragma once


// CWizardPage10 대화 상자입니다.

class CWizardPage10 : public CPropertyPage
{
	DECLARE_DYNAMIC(CWizardPage10)

public:
	CWizardPage10();
	virtual ~CWizardPage10();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_PROPPAGE1_0 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	int m_nRadio1;
	virtual BOOL OnSetActive();
	virtual LRESULT OnWizardNext();
	afx_msg void OnBnClickedRadio1();
	afx_msg void OnBnClickedRadio2();
	afx_msg void OnBnClickedRadio3();
};
