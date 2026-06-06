// CpKeyMakerDlg.h : 헤더 파일
//

#pragma once


// CCpKeyMakerDlg 대화 상자
class CCpKeyMakerDlg : public CDialog
{
// 생성
public:
	CCpKeyMakerDlg(CWnd* pParent = NULL);	// 표준 생성자

// 대화 상자 데이터
	enum { IDD = IDD_CPKEYMAKER_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원


	CString GetHardDiskID();
	CString DiskIDNumber(CString DN);
	CString GetOnlyNumber(CString str);
	CString GenerateAppKey1(int nPCODE, TCHAR chAuhto); // Unicode 2006.05
	CString GenerateAppKey2(LPCTSTR lpszSn);



// 구현
protected:
	HICON m_hIcon;

	// 메시지 맵 함수를 생성했습니다.
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedButton2();
	afx_msg void OnBnClickedButton3();
	afx_msg void OnBnClickedButton4();
};
