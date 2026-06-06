#ifndef _CAUTOQUITABOUTDLG_H_
#define _CAUTOQUITABOUTDLG_H_

#include "resource.h"
// CAutoQuitAboutDlg 대화 상자입니다.

class CAutoQuitAboutDlg : public CDialog
{
	DECLARE_DYNAMIC(CAutoQuitAboutDlg)

public:
	CAutoQuitAboutDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CAutoQuitAboutDlg();
	
	void	SetTime(int nTime){ m_nTime = nTime;};
// 대화 상자 데이터입니다.
	enum { IDD = IDD_QUIT_ABOUT_DLG };

protected:
	int		m_nTime;
	CString	m_strTime;

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};

#endif