#ifndef _CAUTOQUIT_DLG_H_
#define _CAUTOQUIT_DLG_H_

#include "resource.h"
// CAutoQuitDlg 대화 상자입니다.

class CAutoQuitDlg : public CDialog
{
	DECLARE_DYNAMIC(CAutoQuitDlg)

public:
	CAutoQuitDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CAutoQuitDlg();
	
	int		GetTime(){ return m_nTime;};
	BOOL	IsUseAutoQuit(){ return m_bUseAutoQuit;};
	int		GetMode(){ return m_nUse;};

// 대화 상자 데이터입니다.
	enum { IDD = IDD_AUTOQUIT_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	CEdit	m_editTime;
	int		m_nTime;
	BOOL	m_bUseAutoQuit;
	int		m_nUse;

	CSpinButtonCtrl m_ctrlSpin;
	CButton	m_btnOneUse;
	CButton m_btnConUse;

	DECLARE_MESSAGE_MAP()
public:
	
	void	WriteProfile();
	void	ReadProfile();
	void	InitSetting();
	void	InitRadioButton();

	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedUseAutoquit();
	afx_msg void OnBnClickedOneUse();
	afx_msg void OnBnClickedContUse();
	afx_msg void OnBnClickedOk();
};

#endif