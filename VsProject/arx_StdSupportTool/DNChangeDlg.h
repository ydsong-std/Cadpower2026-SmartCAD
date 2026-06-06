#pragma once

#include "resource.h"

class DNChangeDlg : public CDialog
{
	DECLARE_DYNAMIC(DNChangeDlg)

public:
	DNChangeDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~DNChangeDlg();
	
	CPoint m_post;
	CString m_sDwgOrg;
	CString m_sDwgNew;

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DWGNAME_CHANGE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
protected:
	virtual void OnOK();
};
