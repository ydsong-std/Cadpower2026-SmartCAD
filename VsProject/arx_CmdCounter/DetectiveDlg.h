#pragma once

#include "resource.h"

class DetectiveDlg : public CDialog
{
	DECLARE_DYNAMIC(DetectiveDlg)

public:
	DetectiveDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~DetectiveDlg();

	BOOL Create(CWnd* pParent = NULL);

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DETECTIVE_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

	afx_msg LRESULT OnDetectiveMessage(WPARAM wParam, LPARAM lParam);
};
