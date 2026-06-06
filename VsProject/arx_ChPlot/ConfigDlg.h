#pragma once


// ConfigDlg 대화 상자입니다.

class ConfigDlg : public CDialog
{
	DECLARE_DYNAMIC(ConfigDlg)

public:
	ConfigDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~ConfigDlg();

	int LoadProfile(void);
	int SaveProfile(void);


// 대화 상자 데이터입니다.
	enum { IDD = IDD_CONFIG_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
public:
	int m_nPlotOut, m_nBkgOut, m_nCmdOut;
	BOOL m_bPlotDef, m_bBkgDef, m_bCmdDef;
	CString m_strPlotDir, m_strBkgDir, m_strCmdDir;
	CString m_strPlotName, m_strBkgName, m_strCmdName;

	afx_msg void OnClose();
	afx_msg void OnBnClickedOk();
	afx_msg void UpdateDialog();
	afx_msg void OnBnClickedButtonPlot();
	afx_msg void OnBnClickedButtonBkg();
	afx_msg void OnBnClickedButtonCmd();
};
