#pragma once


#include "resource.h"


// ProcessDlg 대화 상자입니다.

class ProcessDlg : public CDialog
{
	DECLARE_DYNAMIC(ProcessDlg)

public:
	ProcessDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~ProcessDlg();

	static BOOL StartDlg(CPlotItemList* pItemList);
	static BOOL StartDlg(CStringArray& rCmdArray);
	static BOOL StartDlg(CStringArray& rFnameArray, int nChkVal, int nFormat);

	static BOOL EndDlg();
	static ProcessDlg* GetPtr()	{ return m_pDlg; }

	BOOL	PeekAndPump();
	BOOL	Work();


// 대화 상자 데이터입니다.
	enum { IDD = IDD_PROCESS };

protected:
	static int m_nMode;
	static ProcessDlg* m_pDlg;

	static CPlotItemList* m_pItemList;

	static CStringArray m_CmdArray;

	static CStringArray m_FnameArray;
	static int m_nChkVal;
	static int m_nFormat;

	static int m_nTotal, m_nDoneCount, m_nSucessCount;
	static BOOL m_bPause, m_bCanStop;

	CButtonST m_btnStop, m_btnPause, m_btnPlay;
	CProgressCtrl	m_progress;
	CStatic	m_stFile, m_stCount;

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual BOOL OnInitDialog();
	virtual void OnCancel();
	afx_msg LRESULT onAcadKeepFocus(WPARAM wParam,LPARAM lParam);

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnClose();
	afx_msg void OnBnClickedButtonStop();
	afx_msg void OnBnClickedButtonPause();
	afx_msg void OnBnClickedButtonPlay();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	virtual BOOL DestroyWindow();
};
