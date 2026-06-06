#pragma once


// DlgNotice 대화 상자입니다.

class DlgNotice : public CDialog
{
	DECLARE_DYNAMIC(DlgNotice)

public:
	DlgNotice(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~DlgNotice();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_NOTICE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();

	CXHyperLink m_link1;
	CXHyperLink m_link2;
	afx_msg void OnStnClickedDownLink1();
};
